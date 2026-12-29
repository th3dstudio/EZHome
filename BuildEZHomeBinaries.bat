@echo off
setlocal

echo ========================================================
echo  TH3D EZHome Unified Firmware Builder (Tasmota v16.1.0)
echo ========================================================

cd /d "%~dp0"

set "PIO=pio"
where pio >nul 2>nul
if errorlevel 1 (
    if exist "%USERPROFILE%\.platformio\penv\Scripts\pio.exe" (
        set "PIO=%USERPROFILE%\.platformio\penv\Scripts\pio.exe"
    ) else if exist "%LOCALAPPDATA%\Programs\Python\Python313\Scripts\pio.exe" (
        set "PIO=%LOCALAPPDATA%\Programs\Python\Python313\Scripts\pio.exe"
    ) else (
        echo ERROR: PlatformIO CLI (pio) not found.
        exit /b 1
    )
)

echo Using PlatformIO: %PIO%
"%PIO%" run
if errorlevel 1 (
    echo ERROR: Build failed.
    exit /b 1
)

if not exist "Binaries" mkdir "Binaries"
copy /Y "build_output\firmware\EZPlug.bin.gz" "Binaries\EZPlug.bin.gz"
copy /Y "build_output\firmware\EZPlugPlus.bin.gz" "Binaries\EZPlugPlus.bin.gz"
copy /Y "build_output\firmware\EZBulb.bin.gz" "Binaries\EZBulb.bin.gz"
copy /Y "build_output\firmware\EZHome-minimal.bin.gz" "Binaries\EZHome-minimal.bin.gz"
copy /Y "build_output\firmware\EZPlugV2.bin" "Binaries\EZPlugV2.bin"
copy /Y "build_output\firmware\EZPlugV2.factory.bin" "Binaries\EZPlugV2.factory.bin"
if exist "variants\tasmota\tasmota32c3-safeboot.bin" copy /Y "variants\tasmota\tasmota32c3-safeboot.bin" "Binaries\EZPlugV2-safeboot.bin"

echo.
echo Build complete. Release binaries copied to Binaries\
dir /b "Binaries"
endlocal
