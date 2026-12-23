# aYmAn RESCUE BOOT Lite — RC2 development
**Status: source draft only; RC2 ISO not recovered, built or validated.**
The RC1 ISO was recovered from the owner's Library. Verified SHA-256: `c6767aa2ad6971ffd725907fa0cd8709eb2ac72b2cc21e121eac0f646c7ca3e5` (412385280 bytes). The embedded WIM reports x64 Windows PE 10.0.22000.434; El Torito contains BIOS and UEFI entries. These are static checks, not a new boot test.

## Build
Use an elevated **x64 Native Tools Command Prompt for Visual Studio** on Windows, with the Windows ADK Deployment Tools installed (DISM and Oscdimg). Supply the recovered RC1 ISO and a locally prepared, trusted, manifest-pinned driver pack. Run Windows PowerShell with `build/Build-RC2.ps1` and its five explicit parameters. See [driver pack requirements](docs/DRIVERS.md). The script copies RC1, services its WIM, compiles the native x64 driver utility, preserves the original maintenance center and writes a dual-boot candidate ISO plus SHA-256. The candidate is deliberately marked UNTESTED. No automated publishing.

The new keyboard menu opens the original RC1 center, bundled matching, offline DriverStore matching or a RAM-only diagnostic report. Matching uses SetupAPI's compatible-driver list and rank; signature precheck and PnPUtil enforce Windows driver installation policies. No offline Windows servicing during runtime. Offline fallback is opt-in and limited to a selected trusted Windows volume. Only missing-driver problem 28 is automatically targeted; other problems are reported.

## Release gates
See [test matrix](docs/TEST-MATRIX.md) and [changelog](CHANGELOG.md). Windows PE redistribution rights and OEM driver redistribution licenses must be reviewed before publishing any ISO or OEM binaries publicly. The original developers' attributions and licenses must be preserved. No driver binaries or Microsoft binaries are committed here.
