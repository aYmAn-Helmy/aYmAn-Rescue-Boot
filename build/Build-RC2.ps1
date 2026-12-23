#Requires -RunAsAdministrator
[CmdletBinding()]
param(
 [Parameter(Mandatory)][string]$RC1Iso,
 [Parameter(Mandatory)][string]$DriverPack,
 [Parameter(Mandatory)][string]$Oscdimg,
 [Parameter(Mandatory)][string]$WorkDir,
 [Parameter(Mandatory)][string]$OutputDir
)
$ErrorActionPreference='Stop'
Set-StrictMode -Version Latest
function Run([string]$Exe,[string[]]$ArgsList) {
 & $Exe @ArgsList
 if($LASTEXITCODE -ne 0){throw "$Exe failed: $LASTEXITCODE"}
}
$RC1Iso=(Resolve-Path -LiteralPath $RC1Iso).Path
$DriverPack=(Resolve-Path -LiteralPath $DriverPack).Path
$Oscdimg=(Resolve-Path -LiteralPath $Oscdimg).Path
$WorkDir=[IO.Path]::GetFullPath($WorkDir)
$OutputDir=[IO.Path]::GetFullPath($OutputDir)
if((Get-FileHash -LiteralPath $RC1Iso -Algorithm SHA256).Hash -ne 'c6767aa2ad6971ffd725907fa0cd8709eb2ac72b2cc21e121eac0f646c7ca3e5'){throw 'RC1 input SHA-256 mismatch'}
if(Test-Path -LiteralPath $WorkDir){throw 'WorkDir must not exist'}
if($WorkDir.Contains(',') -or $WorkDir.Contains('#')){throw 'WorkDir cannot contain comma or #'}
if($OutputDir.StartsWith($WorkDir.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase) -or $OutputDir -eq $WorkDir){throw 'OutputDir must be outside WorkDir'}
$manifest=Import-Csv -LiteralPath (Join-Path $DriverPack 'manifest.csv')
$expected=@{}
foreach($item in $manifest){
 if($item.Path -notmatch '^(boot|runtime)/[a-zA-Z0-9_./ -]+$' -or $item.Path.Split('/') -contains '..' -or $item.Path.Split('/') -contains '.' -or $item.SHA256 -notmatch '^[a-fA-F0-9]{64}$' -or $item.Source -notmatch '^https://' -or [string]::IsNullOrWhiteSpace($item.License)){throw 'Invalid driver manifest row'}
 if($expected.ContainsKey($item.Path)){throw 'Duplicate manifest path'}
 $expected[$item.Path]=$item.SHA256
}
if(!$expected.Count){throw 'Driver pack manifest is empty'}
$actual=@{}
foreach($folder in 'boot','runtime'){
 $root=Join-Path $DriverPack $folder
 if(!(Test-Path -LiteralPath $root -PathType Container)){throw "Missing driver folder: $folder"}
 if((Get-Item -LiteralPath $root).Attributes -band [IO.FileAttributes]::ReparsePoint){throw 'Reparse point in driver pack'}
 $entries=@(Get-ChildItem -LiteralPath $root -Recurse -Force)
 foreach($e in $entries){
  if($e.Attributes -band [IO.FileAttributes]::ReparsePoint){throw 'Reparse point in driver pack'}
  if($e.PSIsContainer){continue}
  $rel=$e.FullName.Substring($DriverPack.TrimEnd('\').Length+1).Replace('\','/')
  if(!$expected.ContainsKey($rel)){throw "Unmanifested file: $rel"}
  if((Get-FileHash -LiteralPath $e.FullName -Algorithm SHA256).Hash -ne $expected[$rel]){throw "Hash mismatch: $rel"}
  if($e.Extension -in '.exe','.msi','.bat','.cmd','.ps1','.vbs','.js','.scr'){throw "Driver pack executable installer or script not allowed: $rel"}
  $actual[$rel]=$true
 }
 if(!(@($entries|Where-Object {$_.Extension -eq '.inf'}).Count)){throw "No INF in $folder"}
}
if($actual.Count -ne $expected.Count){throw 'Manifest references missing files'}
# All input driver files require provenance/license review before build.
$media=Join-Path $WorkDir 'media'
$mount=Join-Path $WorkDir 'mount'
New-Item -ItemType Directory -Path $media,$mount,$OutputDir -Force|Out-Null
$isoMounted=$false
$wimMounted=$false
try{
 $disk=Mount-DiskImage -ImagePath $RC1Iso -PassThru
 $isoMounted=$true
 $vol=@($disk|Get-Volume|Where-Object DriveLetter)
 if($vol.Count -ne 1){throw 'Could not identify mounted RC1 volume'}
 $src=$vol[0].DriveLetter+':\'
 & robocopy.exe $src $media /E /COPY:DAT /DCOPY:DAT /R:1 /W:1 /XF boot.catalog
 if($LASTEXITCODE -ge 8){throw 'RC1 copy failed'}
 Dismount-DiskImage -ImagePath $RC1Iso
 $isoMounted=$false
 Get-ChildItem -LiteralPath $media -Recurse -Force -File|ForEach-Object {$_.IsReadOnly=$false}
 $wim=Join-Path $media 'Mr_Virus\MrVirus11ram.wim'
 if(!(Test-Path -LiteralPath $wim)){throw 'RC1 WIM path missing'}
 $info=Get-WindowsImage -ImagePath $wim -Index 1
 $info|Format-List|Out-File (Join-Path $OutputDir 'RC1-WIM-info.txt')
 Run dism.exe @('/Mount-Image',"/ImageFile:$wim",'/Index:1',"/MountDir:$mount",'/CheckIntegrity')
 $wimMounted=$true
 $rescue=Join-Path $mount 'Rescue'
 $center=Join-Path $rescue 'Center.cmd'
 if(!(Test-Path -LiteralPath $center)){throw 'Original RC1 menu missing'}
 foreach($file in 'pnputil.exe','choice.exe','setupapi.dll','cfgmgr32.dll'){
  if(!(Test-Path -LiteralPath (Join-Path $mount "Windows\System32\$file"))){throw "Required WinPE component missing: $file"}
 }
 # Do not silently remove existing utilities or bypass signatures.
 Run dism.exe @("/Image:$mount",'/Add-Driver',"/Driver:$(Join-Path $DriverPack 'boot')",'/Recurse')
 Run dism.exe @("/Image:$mount",'/Get-Drivers','/Format:Table')
 $source=Join-Path $PSScriptRoot 'AutoDriver.cpp'
 $exe=Join-Path $rescue 'AutoDriver.exe'
 Push-Location $WorkDir
 try{Run cl.exe @('/nologo','/std:c++17','/O2','/MT','/EHsc','/W4',$source,"/Fe:$exe",'/link','setupapi.lib','cfgmgr32.lib','advapi32.lib','ole32.lib','/MACHINE:X64')}
 finally{Pop-Location}
 if(!(Test-Path -LiteralPath $exe)){throw 'AutoDriver compilation output missing'}
 # Check for known remote-access files, do not silently delete uncertain files.
 $bad=@(Get-ChildItem -LiteralPath $mount -Recurse -Force -File -ErrorAction Stop|Where-Object {$_.Name -match '^(AnyDesk|TeamViewer|RustDesk|UltraVNC|winvnc|tvnserver|AeroAdmin|Ammyy).*\.exe$'})
 if($bad.Count){$bad.FullName|Out-File (Join-Path $OutputDir 'remote-access-findings.txt');throw 'Remote access candidates need manual review'}
 Rename-Item -LiteralPath $center -NewName 'Center-RC1.cmd'
 Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'DriverCenter.cmd') -Destination $center
 Run dism.exe @('/Unmount-Image',"/MountDir:$mount",'/Commit','/CheckIntegrity')
 $wimMounted=$false
 $target=Join-Path $media 'aYmAn\Drivers'
 if(Test-Path -LiteralPath $target){throw 'Unexpected pre-existing external Drivers folder'}
 Copy-Item -LiteralPath (Join-Path $DriverPack 'runtime') -Destination $target -Recurse
 Copy-Item -LiteralPath (Join-Path $DriverPack 'manifest.csv') -Destination (Join-Path $media 'aYmAn\DriverManifest.csv')
 Set-Content -LiteralPath (Join-Path $media 'aYmAn\RC2-MEDIA.TAG') -Value 'aYmAn RC2 development media' -Encoding Ascii
 $bios=Join-Path $media 'boot\etfsboot.com'
 $efi=Join-Path $media 'efi\microsoft\boot\efisys.bin'
 if(!(Test-Path $bios) -or !(Test-Path $efi)){throw 'Missing original boot images'}
 $out=Join-Path $OutputDir 'aYmAn-Rescue-Boot-Lite-1.0-RC2-UNTESTED.iso'
 if(Test-Path -LiteralPath $out){throw 'Output ISO already exists'}
 Run $Oscdimg @("-bootdata:2#p0,e,b$bios#pEF,e,b$efi",'-u1','-udfver102','-h','-m','-lAYMAN_LITE',$media,$out)
 $hash=(Get-FileHash -LiteralPath $out -Algorithm SHA256).Hash.ToLowerInvariant()
 Set-Content -LiteralPath "$out.sha256" -Encoding Ascii -Value "$hash  $([IO.Path]::GetFileName($out))"
 $size=(Get-Item -LiteralPath $out).Length/1MB
 Write-Host "UNTESTED candidate: $size MiB | $hash"
 if($size -gt 750){Write-Warning 'Size exceeds 750 MiB goal; review driver selection, do not remove tools automatically.'}
}
finally{
 if($wimMounted){& dism.exe /Unmount-Image "/MountDir:$mount" /Discard}
 if($isoMounted){Dismount-DiskImage -ImagePath $RC1Iso}
}
