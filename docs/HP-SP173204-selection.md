# HP SP173204 — proposed driver selection (not validated for RC1)

Source: https://ftp.ext.hp.com/pub/softpaq/sp173001-173500/sp173204.exe
SHA-256: `66bad758aeb46c72ed1a4a4de3244d635169771dd4705b9c230e2b4a42afcd66`
Authenticode: Valid, HP Inc. Inventory: 195 INF records, no dedicated Synaptics/ELAN/ALPS/HIDClass/Mouse INF observed.

## Review candidates for early enumeration
These 69 INF records are candidates, not an approved install list. Check each catalog, decorated target OS sections, package dependencies, redistribution terms and size. Do not force unsigned packages or assume a 2025/2026 driver supports PE 22000.434. Keep coupled AMD RAID packages intact. Network drivers should be selected separately for runtime, with no remote management/filter drivers unless required and reviewed.

```
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.1914.3\iaLPSS2_GPIO2_SKL.inf | System | 04/02/2019,30.100.1914.3 | catalog=iaLPSS2_GPIO2_SKL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.1914.3\iaLPSS2_I2C_SKL.inf | System | 04/02/2019,30.100.1914.3 | catalog=iaLPSS2_I2C_SKL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.1914.3\iaLPSS2_SPI_SKL.inf | System | 04/02/2019,30.100.1914.3 | catalog=iaLPSS2_SPI_SKL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.1914.3\iaLPSS2_UART2_SKL.inf | System | 04/02/2019,30.100.1914.3 | catalog=iaLPSS2_UART2_SKL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2020.7\iaLPSS2_GPIO2_CNL.inf | System | 05/12/2020,30.100.2020.7 | catalog=iaLPSS2_GPIO2_CNL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2020.7\iaLPSS2_I2C_CNL.inf | System | 05/12/2020,30.100.2020.7 | catalog=iaLPSS2_I2C_CNL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2020.7\iaLPSS2_SPI_CNL.inf | System | 05/12/2020,30.100.2020.7 | catalog=iaLPSS2_SPI_CNL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2020.7\iaLPSS2_UART2_CNL.inf | System | 05/12/2020,30.100.2020.7 | catalog=iaLPSS2_UART2_CNL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2129.1\iaLPSS2_GPIO2_TGL.inf | System | 07/13/2021,30.100.2129.8 | catalog=iaLPSS2_GPIO2_TGL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2129.1\iaLPSS2_I2C_TGL.inf | System | 07/13/2021,30.100.2129.8 | catalog=iaLPSS2_I2C_TGL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2129.1\iaLPSS2_SPI_TGL.inf | System | 07/13/2021,30.100.2129.8 | catalog=iaLPSS2_SPI_TGL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2129.1\iaLPSS2_UART2_TGL.inf | System | 07/13/2021,30.100.2129.8 | catalog=iaLPSS2_UART2_TGL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2133.4\iaLPSS2_GPIO2_JSL.inf | System | 08/09/2021,30.100.2133.4 | catalog=iaLPSS2_GPIO2_JSL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2133.4\iaLPSS2_I2C_JSL.inf | System | 08/09/2021,30.100.2133.4 | catalog=iaLPSS2_I2C_JSL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2133.4\iaLPSS2_SPI_JSL.inf | System | 08/09/2021,30.100.2133.4 | catalog=iaLPSS2_SPI_JSL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2133.4\iaLPSS2_UART2_JSL.inf | System | 08/09/2021,30.100.2133.4 | catalog=iaLPSS2_UART2_JSL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2229.4\iaLPSS2_GPIO2_ADL_N.inf | System | 07/11/2022,30.100.2229.4 | catalog=iaLPSS2_GPIO2_ADL_N.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2229.4\iaLPSS2_I2C_ADL_N.inf | System | 07/11/2022,30.100.2229.4 | catalog=iaLPSS2_I2C_ADL_N.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2229.4\iaLPSS2_SPI_ADL_N.inf | System | 07/11/2022,30.100.2229.4 | catalog=iaLPSS2_SPI_ADL_N.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2229.4\iaLPSS2_UART2_ADL_N.inf | System | 07/11/2022,30.100.2229.4 | catalog=iaLPSS2_UART2_ADL_N.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2417.30\iaLPSS2_GPIO2_ADL.inf | System | 04/24/2024,30.100.2417.30 | catalog=iaLPSS2_GPIO2_ADL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2417.30\iaLPSS2_I2C_ADL.inf | System | 04/24/2024,30.100.2417.30 | catalog=iaLPSS2_I2C_ADL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2417.30\iaLPSS2_SPI_ADL.inf | System | 04/24/2024,30.100.2417.30 | catalog=iaLPSS2_SPI_ADL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2417.30\iaLPSS2_UART2_ADL.inf | System | 04/24/2024,30.100.2417.30 | catalog=iaLPSS2_UART2_ADL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2418.12\iaLPSS2_GPIO2_MTL.inf | System | 04/29/2024,30.100.2418.12 | catalog=iaLPSS2_GPIO2_MTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2418.12\iaLPSS2_I2C_MTL.inf | System | 04/29/2024,30.100.2418.12 | catalog=iaLPSS2_I2C_MTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2418.12\iaLPSS2_I3C_MTL.inf | System | 04/29/2024,30.100.2418.12 | catalog=iaLPSS2_I3C_MTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2418.12\iaLPSS2_SPI_MTL.inf | System | 04/29/2024,30.100.2418.12 | catalog=iaLPSS2_SPI_MTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2418.12\iaLPSS2_UART2_MTL.inf | System | 04/29/2024,30.100.2418.12 | catalog=iaLPSS2_UART2_MTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2524.32\iaLPSS2_GPIO2_LNL.inf | System | 06/11/2025,30.100.2524.32 | catalog=iaLPSS2_GPIO2_LNL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2524.32\iaLPSS2_I2C_LNL.inf | System | 06/11/2025,30.100.2524.32 | catalog=iaLPSS2_I2C_LNL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2524.32\iaLPSS2_I3C_LNL.inf | System | 06/11/2025,30.100.2524.32 | catalog=iaLPSS2_I3C_LNL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2524.32\iaLPSS2_SPI_LNL.inf | System | 06/11/2025,30.100.2524.32 | catalog=iaLPSS2_SPI_LNL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2524.32\iaLPSS2_UART2_LNL.inf | System | 06/11/2025,30.100.2524.32 | catalog=iaLPSS2_UART2_LNL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2529.2\iaLPSS2_GPIO2_MTL_S.inf | System | 07/13/2025,30.100.2529.2 | catalog=iaLPSS2_GPIO2_MTL_S.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2529.2\iaLPSS2_I2C_MTL_S.inf | System | 07/13/2025,30.100.2529.2 | catalog=iaLPSS2_I2C_MTL_S.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2529.2\iaLPSS2_I3C_MTL_S.inf | System | 07/13/2025,30.100.2529.2 | catalog=iaLPSS2_I3C_MTL_S.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2529.2\iaLPSS2_SPI_MTL_S.inf | System | 07/13/2025,30.100.2529.2 | catalog=iaLPSS2_SPI_MTL_S.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2529.2\iaLPSS2_UART2_MTL_S.inf | System | 07/13/2025,30.100.2529.2 | catalog=iaLPSS2_UART2_MTL_S.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.18\iaLPSS2_GPIO2_PTL.inf | System | 08/18/2025,30.100.2534.18 | catalog=iaLPSS2_GPIO2_PTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.18\iaLPSS2_I2C_PTL.inf | System | 08/18/2025,30.100.2534.18 | catalog=iaLPSS2_I2C_PTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.18\iaLPSS2_I3C_PTL.inf | System | 08/18/2025,30.100.2534.18 | catalog=iaLPSS2_I3C_PTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.18\iaLPSS2_SPI_PTL.inf | System | 08/18/2025,30.100.2534.18 | catalog=iaLPSS2_SPI_PTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.18\iaLPSS2_UART2_PTL.inf | System | 08/18/2025,30.100.2534.18 | catalog=iaLPSS2_UART2_PTL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.35\iaLPSS2_GPIO2_WCL.inf | System | 08/20/2025,30.100.2534.35 | catalog=iaLPSS2_GPIO2_WCL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.35\iaLPSS2_I2C_WCL.inf | System | 08/20/2025,30.100.2534.35 | catalog=iaLPSS2_I2C_WCL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.35\iaLPSS2_I3C_WCL.inf | System | 08/20/2025,30.100.2534.35 | catalog=iaLPSS2_I3C_WCL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.35\iaLPSS2_SPI_WCL.inf | System | 08/20/2025,30.100.2534.35 | catalog=iaLPSS2_SPI_WCL.cat
WinPE10_3.40\x64_winpe10\00 - Intel Serial IO 30.100.2534.35\iaLPSS2_UART2_WCL.inf | System | 08/20/2025,30.100.2534.35 | catalog=iaLPSS2_UART2_WCL.cat
WinPE10_3.40\x64_winpe10\05 - AMD_Chipset_8.03.26.2244\GPIO\amdgpio2.inf | System | 11/10/2025,2.2.0.136 | catalog=amdgpio2.cat
WinPE10_3.40\x64_winpe10\05 - AMD_Chipset_8.03.26.2244\I2C\amdi2c.inf | System | 09/09/2025,1.2.0.126 | catalog=amdi2c.cat
WinPE10_3.40\x64_winpe10\20 - RSTe_f6_iaStorS_win8_win10_64 4.5.0.1234\iaStorS.inf | SCSIAdapter | 11/20/2015,4.5.0.1234 | catalog=iaStorS.cat
WinPE10_3.40\x64_winpe10\21 - RST 14.8.2.1044\iaAHCIC.inf | HDC | 12/08/2015,14.8.2.1044 | catalog=iaAHCIC.cat
WinPE10_3.40\x64_winpe10\21 - RST 14.8.2.1044\iaStorAC.inf | SCSIAdapter | 12/08/2015,14.8.2.1044 | catalog=iaStorAC.cat
WinPE10_3.40\x64_winpe10\25 - RST 17.9.0.1007\iaAHCIC.inf | HDC | 04/23/2020,17.9.0.1007 | catalog=iaAHCIC.cat
WinPE10_3.40\x64_winpe10\25 - RST 17.9.0.1007\iaStorAC.inf | SCSIAdapter | 04/23/2020,17.9.0.1007 | catalog=iaStorAC.cat
WinPE10_3.40\x64_winpe10\25 - RST 17.9.0.1007\iaStorPinningComponent.inf | SoftwareComponent | 04/23/2020,17.9.0.1007 | catalog=iaStorPinningComponent.cat
WinPE10_3.40\x64_winpe10\27 - RST 18.36.2.1023\iaAHCIC.inf | HDC | 09/14/2021,18.36.2.1023 | catalog=iaAHCIC.cat
WinPE10_3.40\x64_winpe10\27 - RST 18.36.2.1023\iaStorAC.inf | SCSIAdapter | 09/14/2021,18.36.2.1023 | catalog=iaStorAC.cat
WinPE10_3.40\x64_winpe10\27 - RST 18.36.2.1023\iaStorPinningComponent.inf | SoftwareComponent | 09/14/2021,18.6.2.1023 | catalog=iaStorPinningComponent.cat
WinPE10_3.40\x64_winpe10\28 - RSTVMD 20.2.4.1019\iaStorHsaComponent.inf | SoftwareComponent | 12/06/2024,20.2.4.1019 | catalog=iaStorHsaComponent.cat
WinPE10_3.40\x64_winpe10\28 - RSTVMD 20.2.4.1019\iaStorHsa_Ext.inf | Extension | 12/06/2024,20.2.4.1019 | catalog=iaStorHsa_Ext.cat
WinPE10_3.40\x64_winpe10\28 - RSTVMD 20.2.4.1019\iaStorVD.inf | SCSIAdapter | 12/06/2024,20.2.4.1019 | catalog=iaStorVD.cat
WinPE10_3.40\x64_winpe10\28 - RSTVMD 21.0.0.1030\iaStorHsaComponent21.inf | SoftwareComponent | 09/15/2025,21.0.0.1030 | catalog=iaStorHsaComponent21.cat
WinPE10_3.40\x64_winpe10\28 - RSTVMD 21.0.0.1030\iaStorHsa_Ext21.inf | Extension | 09/15/2025,21.0.0.1030 | catalog=iaStorHsa_Ext21.cat
WinPE10_3.40\x64_winpe10\28 - RSTVMD 21.0.0.1030\iaStorVD21.inf | SCSIAdapter | 09/15/2025,21.0.0.1030 | catalog=iaStorVD21.cat
WinPE10_3.40\x64_winpe10\85 - AMD_RAID_9.3.3.00329\rcbottom.inf | SCSIAdapter | 03/16/2026,9.3.3.00329 | catalog=rcbottom.cat
WinPE10_3.40\x64_winpe10\85 - AMD_RAID_9.3.3.00329\rccfg.inf | System | 03/16/2026,9.3.3.00329 | catalog=rccfg.cat
WinPE10_3.40\x64_winpe10\85 - AMD_RAID_9.3.3.00329\rcraid.inf | SCSIAdapter | 03/16/2026,9.3.3.00329 | catalog=rcraid.cat
```

No proprietary driver binaries committed. Source data: [successful Windows inventory](https://github.com/aYmAn-Helmy/aYmAn-Rescue-Boot/actions/runs/51449511415).
