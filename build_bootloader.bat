@echo off
REM ============================================================================
REM Build GDS T200 R4 Custom Bootloader
REM ============================================================================

set BOARD=gds_t200_r4
set CROSS_COMPILE=C:/Users/t3ea/.platformio/packages/toolchain-gccarmnoneeabi/bin/arm-none-eabi-

echo ============================================================================
echo Building bootloader for %BOARD%
echo ============================================================================

"C:\Program Files (x86)\GnuWin32\bin\make.exe" BOARD=%BOARD% "CROSS_COMPILE=%CROSS_COMPILE%" all

echo.
echo Exit code: %ERRORLEVEL%
echo.
echo Output files:
dir /b "_build\build-%BOARD%\*.hex" "_build\build-%BOARD%\*.uf2" 2>nul
echo.
echo Note: An error about adafruit-nrfutil at the end is OK.
echo The .hex files are still created and can be flashed via J-Link.
pause
