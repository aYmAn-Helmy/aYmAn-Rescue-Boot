@echo off
setlocal
:menu
cls
echo ============================================================
echo          aYmAn RESCUE BOOT Lite - RC2 Driver Center
echo ============================================================
echo [1] Detect and install missing drivers from RC2 media
echo [2] Detect from trusted offline Windows DriverStore
echo [3] Generate missing-device diagnostic report
echo [4] Open last report (keyboard navigation)
echo [5] Continue to original maintenance center
echo.
choice /c 12345 /n /m "Choose [1-5]: "
if errorlevel 255 goto original
if errorlevel 5 goto original
if errorlevel 4 goto report
if errorlevel 3 goto diagnose
if errorlevel 2 goto offline
if errorlevel 1 goto bundled
goto original
:bundled
echo Use only your trusted RC2 media. Driver installation affects WinPE only.
choice /c YN /n /m "Continue [Y/N]? "
if errorlevel 2 goto menu
"%~dp0AutoDriver.exe" --bundled
pause
goto menu
:offline
echo Use only a trusted Windows installation. No offline image servicing.
choice /c YN /n /m "Continue [Y/N]? "
if errorlevel 2 goto menu
"%~dp0AutoDriver.exe" --offline
pause
goto menu
:diagnose
"%~dp0AutoDriver.exe" --report
pause
goto menu
:report
if exist X:\Rescue\DriverReport.txt (
  if exist X:\Windows\System32\notepad.exe (
    start "" X:\Windows\System32\notepad.exe X:\Rescue\DriverReport.txt
  ) else (
    more X:\Rescue\DriverReport.txt
    pause
  )
) else (
  echo Run diagnosis first.
  pause
)
goto menu
:original
endlocal
call "%~dp0Center-RC1.cmd"
