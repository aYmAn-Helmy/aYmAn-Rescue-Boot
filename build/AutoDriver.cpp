// RC2 development source. Build x64 with MSVC /MT. Not yet validated in WinPE.
#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <setupapi.h>
#include <cfgmgr32.h>
#include <cfg.h>
#include <objbase.h>
#include <conio.h>
#include <filesystem>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <cstdio>
#include <cwchar>
#include <cwctype>
#include <iostream>
namespace fs = std::filesystem;
static FILE* report = nullptr;
static const wchar_t* reportPath = L"X:\\Rescue\\DriverReport.txt";
static void log(const std::wstring& line) {
    std::wcout << line << L"\n";
    if (report) { fwprintf(report, L"%ls\n", line.c_str()); fflush(report); }
}
static bool inPE() {
    HKEY k;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,L"SYSTEM\\CurrentControlSet\\Control\\MiniNT",0,KEY_READ,&k)!=ERROR_SUCCESS) return false;
    RegCloseKey(k);
    wchar_t win[MAX_PATH]{};
    UINT n=GetWindowsDirectoryW(win,MAX_PATH);
    return n>0 && n<MAX_PATH && _wcsicmp(win,L"X:\\Windows")==0;
}
static bool safeDir(const fs::path& p) {
    DWORD a=GetFileAttributesW(p.c_str());
    return a!=INVALID_FILE_ATTRIBUTES && (a&FILE_ATTRIBUTE_DIRECTORY) && !(a&FILE_ATTRIBUTE_REPARSE_POINT);
}
static bool safeTree(const fs::path& p) {
    fs::path a=p.root_path();
    if (!safeDir(a)) return false;
    for (const auto& part:p.relative_path()) { a/=part; if (!safeDir(a)) return false; }
    return true;
}
static bool allowedClass(const std::wstring& inf) {
    GUID g{}; wchar_t name[256]{}, guid[64]{};
    if (!SetupDiGetINFClassW(inf.c_str(),&g,name,256,nullptr)) return false;
    if (!StringFromGUID2(g,guid,64)) return false;
    const wchar_t* allowed[]={
        L"{4D36E97D-E325-11CE-BFC1-08002BE10318}", // System (I2C, GPIO)
        L"{4D36E972-E325-11CE-BFC1-08002BE10318}", // Net
        L"{4D36E96F-E325-11CE-BFC1-08002BE10318}", // Mouse
        L"{745A17A0-74D3-11D0-B6FE-00A0C90F57DA}", // HIDClass
        L"{4D36E97B-E325-11CE-BFC1-08002BE10318}", // SCSIAdapter
        L"{4D36E96A-E325-11CE-BFC1-08002BE10318}", // HDC
        L"{36FC9E60-C465-11CF-8056-444553540000}", // USB
        L"{4D36E96B-E325-11CE-BFC1-08002BE10318}"  // Keyboard
    };
    for (auto x:allowed) if (_wcsicmp(guid,x)==0) return true;
    return false;
}
static std::vector<std::wstring> collect(const fs::path& root) {
    std::vector<std::wstring> files;
    if (!safeTree(root)) { log(L"Missing or unsafe driver root: "+root.wstring()); return files; }
    std::error_code ec;
    fs::recursive_directory_iterator it(root,fs::directory_options::skip_permission_denied,ec), end;
    while (it!=end && !ec) {
        auto p=it->path(); DWORD a=GetFileAttributesW(p.c_str());
        if (a==INVALID_FILE_ATTRIBUTES || (a&FILE_ATTRIBUTE_REPARSE_POINT)) {
            it.disable_recursion_pending();
        } else if (!(a&FILE_ATTRIBUTE_DIRECTORY) && _wcsicmp(p.extension().c_str(),L".inf")==0 &&
                   p.wstring().size()<MAX_PATH && allowedClass(p.wstring())) {
            files.push_back(p.wstring());
        }
        it.increment(ec);
    }
    if (ec) log(L"Driver root enumeration incomplete.");
    log(L"Candidate INF count: "+std::to_wstring(files.size()));
    return files;
}
static bool verified(const std::wstring& inf) {
    SP_INF_SIGNER_INFO_W s{}; s.cbSize=sizeof(s);
    if (!SetupVerifyInfFileW(inf.c_str(),nullptr,&s)) {
        log(L"Signature rejected / unavailable ("+std::to_wstring(GetLastError())+L"): "+inf);
        return false;
    }
    return true;
}
struct Candidate {
    std::wstring inf; DWORD rank=MAXDWORD; FILETIME date{}; ULONGLONG version=0;
};
static bool better(const Candidate& a,const Candidate& b) {
    if (b.inf.empty()) return true;
    if (a.rank!=b.rank) return a.rank<b.rank;
    LONG d=CompareFileTime(&a.date,&b.date);
    if (d) return d>0;
    return a.version>b.version;
}
static Candidate match(HDEVINFO h,SP_DEVINFO_DATA& dev,const std::wstring& inf) {
    Candidate best;
    SP_DEVINSTALL_PARAMS_W original{}; original.cbSize=sizeof(original);
    if (!SetupDiGetDeviceInstallParamsW(h,&dev,&original)) return best;
    auto p=original;
    p.Flags|=DI_ENUMSINGLEINF;
    p.FlagsEx|=DI_FLAGSEX_ALLOWEXCLUDEDDRVS;
    if (inf.size()>=_countof(p.DriverPath)) return best;
    wcscpy_s(p.DriverPath,inf.c_str());
    if (!SetupDiSetDeviceInstallParamsW(h,&dev,&p)) return best;
    if (SetupDiBuildDriverInfoList(h,&dev,SPDIT_COMPATDRIVER)) {
        for (DWORD j=0;;j++) {
            SP_DRVINFO_DATA_W d{}; d.cbSize=sizeof(d);
            if (!SetupDiEnumDriverInfoW(h,&dev,SPDIT_COMPATDRIVER,j,&d)) break;
            SP_DRVINSTALL_PARAMS v{}; v.cbSize=sizeof(v);
            if (!SetupDiGetDriverInstallParamsW(h,&dev,&d,&v)) continue;
            if (v.Flags & DNF_BAD_DRIVER) continue;
            Candidate c{inf,v.Rank,d.DriverDate,d.DriverVersion};
            if (better(c,best)) best=c;
        }
    }
    SetupDiDestroyDriverInfoList(h,&dev,SPDIT_COMPATDRIVER);
    SetupDiSetDeviceInstallParamsW(h,&dev,&original);
    return best;
}
static void ids(HDEVINFO h,SP_DEVINFO_DATA& d,DWORD property,const wchar_t* label) {
    DWORD type=0,size=0;
    SetupDiGetDeviceRegistryPropertyW(h,&d,property,&type,nullptr,0,&size);
    if (!size || size>65536) return;
    std::vector<wchar_t> b(size/sizeof(wchar_t)+2,0);
    if (!SetupDiGetDeviceRegistryPropertyW(h,&d,property,&type,reinterpret_cast<PBYTE>(b.data()),size,nullptr) || type!=REG_MULTI_SZ) return;
    for (const wchar_t* p=b.data();*p;p+=wcslen(p)+1) log(std::wstring(label)+p);
}
static std::set<std::wstring> scan(const std::vector<std::wstring>& files,const std::set<std::wstring>& attempted) {
    std::set<std::wstring> selected;
    std::map<std::wstring,bool> trust;
    HDEVINFO h=SetupDiGetClassDevsW(nullptr,nullptr,nullptr,DIGCF_ALLCLASSES|DIGCF_PRESENT);
    if (h==INVALID_HANDLE_VALUE) { log(L"Device enumeration failed."); return selected; }
    unsigned problems=0;
    for (DWORD i=0;;i++) {
        SP_DEVINFO_DATA d{}; d.cbSize=sizeof(d);
        if (!SetupDiEnumDeviceInfo(h,i,&d)) { if(GetLastError()!=ERROR_NO_MORE_ITEMS) log(L"Device scan incomplete."); break; }
        ULONG status=0,problem=0;
        if (CM_Get_DevNode_Status(&status,&problem,d.DevInst,0)!=CR_SUCCESS || !(status&DN_HAS_PROBLEM)) continue;
        problems++;
        wchar_t instance[4096]{};
        SetupDiGetDeviceInstanceIdW(h,&d,instance,_countof(instance),nullptr);
        log(L"Problem "+std::to_wstring(problem)+L" | "+instance);
        ids(h,d,SPDRP_HARDWAREID,L"  Hardware ID: ");
        ids(h,d,SPDRP_COMPATIBLEIDS,L"  Compatible ID: ");
        // Only automatic installation for missing-driver problem 28. Other faults need diagnosis.
        if (problem!=CM_PROB_FAILED_INSTALL || files.empty()) continue;
        Candidate best;
        for (const auto& inf:files) {
            if (attempted.count(inf)) continue;
            Candidate c=match(h,d,inf);
            if (c.inf.empty() || !better(c,best)) continue;
            auto t=trust.find(inf);
            if (t==trust.end()) t=trust.emplace(inf,verified(inf)).first;
            if (t->second) best=c;
        }
        if (!best.inf.empty()) { log(L"  Selected: "+best.inf+L" rank="+std::to_wstring(best.rank)); selected.insert(best.inf); }
        else log(L"  No additional trusted matching INF.");
    }
    SetupDiDestroyDeviceInfoList(h);
    log(L"Present devices reporting problems: "+std::to_wstring(problems));
    return selected;
}
static DWORD pnp(const std::wstring& args) {
    const wchar_t* exe=L"X:\\Windows\\System32\\pnputil.exe";
    std::wstring cmd=std::wstring(L"\"")+exe+L"\" "+args;
    STARTUPINFOW si{}; si.cb=sizeof(si); PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe,cmd.data(),nullptr,nullptr,FALSE,0,nullptr,L"X:\\Rescue",&si,&pi)) return GetLastError();
    CloseHandle(pi.hThread);
    WaitForSingleObject(pi.hProcess,INFINITE);
    DWORD rc=1; GetExitCodeProcess(pi.hProcess,&rc); CloseHandle(pi.hProcess);
    return rc;
}
static fs::path mediaRoot() {
    std::vector<fs::path> roots;
    DWORD mask=GetLogicalDrives();
    for (wchar_t c=L'A';c<=L'Z';c++) {
        if(c==L'X'||!(mask&(1u<<(c-L'A')))) continue;
        std::wstring root{c,L':',L'\\'};
        UINT type=GetDriveTypeW(root.c_str());
        if(type!=DRIVE_CDROM && type!=DRIVE_REMOVABLE && type!=DRIVE_FIXED) continue;
        fs::path base=fs::path(root)/L"aYmAn";
        DWORD marker=GetFileAttributesW((base/L"RC2-MEDIA.TAG").c_str());
        if (safeTree(base) && marker!=INVALID_FILE_ATTRIBUTES && !(marker&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)) &&
            safeTree(base/L"Drivers")) roots.push_back(base/L"Drivers");
    }
    if (roots.size()!=1) { log(L"Expected exactly one RC2 driver media root; found "+std::to_wstring(roots.size())); return {}; }
    return roots.front();
}
static fs::path offlineRoot() {
    std::wcout << L"Select the trusted offline Windows volume letter (Esc cancels): ";
    int c=towupper(_getwch()); std::wcout<<L"\n";
    if (c<L'A'||c>L'Z'||c==L'X'||!(GetLogicalDrives()&(1u<<(c-L'A')))) return {};
    std::wstring root{static_cast<wchar_t>(c),L':',L'\\'};
    if (GetDriveTypeW(root.c_str())!=DRIVE_FIXED) return {};
    fs::path p=fs::path(root)/L"Windows"/L"System32"/L"DriverStore"/L"FileRepository";
    if (!safeTree(p)) return {};
    return p;
}
int wmain(int argc,wchar_t** argv) {
    if (!inPE()) { std::wcerr<<L"Refusing to run outside X: WinPE.\n"; return 10; }
    if(argc!=2) return 11;
    std::wstring mode=argv[1];
    if(mode!=L"--report" && mode!=L"--bundled" && mode!=L"--offline") return 11;
    _wfopen_s(&report,reportPath,L"wt, ccs=UTF-8");
    if (!report) return 12;
    log(L"aYmAn RC2 driver diagnosis | Windows PE RAM disk only");
    std::vector<std::wstring> files;
    if(mode!=L"--report") {
        auto root=mode==L"--bundled"?mediaRoot():offlineRoot();
        if (!root.empty()) files=collect(root);
    }
    std::set<std::wstring> attempted;
    for(int pass=0;pass<3 && !files.empty();pass++) {
        log(L"Pass "+std::to_wstring(pass+1));
        auto selected=scan(files,attempted);
        if (selected.empty()) break;
        for(const auto& inf:selected) {
            attempted.insert(inf);
            DWORD rc=pnp(L"/add-driver \""+inf+L"\" /install");
            log(L"PnPUtil exit "+std::to_wstring(rc)+L" | "+inf);
        }
        log(L"Rescan exit "+std::to_wstring(pnp(L"/scan-devices")));
    }
    log(L"FINAL unresolved devices:");
    scan({},attempted);
    fclose(report); report=nullptr;
    std::wcout<<L"Report saved in RAM: "<<reportPath<<L"\n";
    return 0;
}
