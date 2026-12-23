# Changelog
## 1.0 RC2 — development source, not released
- Recovered RC1 from Library; recorded SHA-256 and static boot/WIM metadata.
- Added draft x64 SetupAPI driver matcher, RAM-only report and keyboard entry menu.
- Added manifest-pinned Windows build script preserving RC1 tools and boot entries.
- No RC2 ISO, curated vendor driver pack or VM/physical tests completed. No Secure Boot validation. No existing RC1 tool version changes.
- Fixed Visual Studio discovery in CI. Windows x64 compilation, exit code 10 outside WinPE, and PowerShell parser check passed in [run 51449279922](https://github.com/aYmAn-Helmy/aYmAn-Rescue-Boot/actions/runs/51449279922).
- HP SP173204 inventory passed: valid HP Inc. Authenticode, SHA-256 66bad758aeb46c72ed1a4a4de3244d635169771dd4705b9c230e2b4a42afcd66; 195 INF records. Saved inventory and 69 proposed early-enumeration candidates (not compatibility-tested). No OEM binaries published.
- RC1 local SHA-256 and ISO9660 file paths rechecked. Existing boot images and WIM located.
- Windows Runner lacks Oscdimg at the expected ADK path. Added official ADK deployment-tool installation and data ISO round-trip workflow; result pending.
- RC1 remains in Library, not available to GitHub-hosted runners; private input transfer remains a build prerequisite.
