# Changelog
## 1.0 RC2 — development source, not released
- Recovered RC1 from Library; recorded SHA-256 and static boot/WIM metadata.
- Added draft x64 SetupAPI driver matcher, RAM-only report and keyboard entry menu.
- Added manifest-pinned Windows build script preserving RC1 tools and boot entries.
- No RC2 ISO, curated vendor driver pack or VM/physical tests completed. No Secure Boot validation. No existing RC1 tool version changes.
- Fixed Visual Studio discovery in CI. Windows x64 compilation, exit code 10 outside WinPE, and PowerShell parser check passed in [run 51449279922](https://github.com/aYmAn-Helmy/aYmAn-Rescue-Boot/actions/runs/51449279922).
- Added official HP SoftPaq SP173204 signature and INF inventory workflow; results pending. No OEM binaries published.
- RC1 remains in Library, not available to GitHub-hosted runners; private input transfer remains a build prerequisite.
