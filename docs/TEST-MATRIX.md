# RC2 release gates
| Gate | Status | Acceptance |
|---|---|---|
| RC1 SHA-256 | PASS (static) | Exact known input |
| RC1 El Torito BIOS/UEFI entries | PASS (static) | Both platforms and valid catalog checksum |
| RC1 WIM metadata | PASS (static) | x64, index 1, 22000.434 |
| RC2 native build and DISM | NOT RUN | Compile x64, mount/commit with integrity check, signed driver injection |
| RC2 BIOS and UEFI | NOT RUN | VM cold boot, original menu and desktop accessible |
| Secure Boot | NOT RUN | OVMF/real firmware with current trusted keys and revocation database; no bypass |
| Driver Center keyboard | NOT RUN | All keys, cancel, report read, original menu return |
| Runtime guard | NOT RUN | Refuse full Windows; no offline modification; compare offline file/registry hashes |
| Driver match/signature | NOT RUN | Correct match, incompatible/unsigned rejection, ranking, duplicate package, missing catalog |
| Hardware touchpad | NOT RUN | Intel/AMD laptops across HP, Dell, Lenovo, Acer, ASUS, Surface, Toshiba, MSI; PS/2 and I2C; SPI where supported |
| Network/storage | NOT RUN | Ethernet, Wi-Fi if supported, NVMe/VMD/RAID; no data disk writes |
| Remote access review | NOT RUN | Audit PE files, startup entries, services and original tools; filename check alone insufficient |
| Regression | NOT RUN | Inventory, backup, DiskPart, TestDisk/PhotoRec, WIM capture, SMART, 7-Zip, boot repair, USB center |
| Distribution | NOT RUN | Rights review, ISO hash, size, release notes and reproducible source |
