@echo off
echo ================================
echo  Lunar Client Detection Test
echo ================================
echo.
echo [*] This will test if the injector can detect Lunar Client
echo [!] Make sure Lunar Client is RUNNING before continuing
echo.
pause

cd build

if not exist "injector.exe" (
    echo [!] injector.exe not found!
    echo [*] Please compile first using build.bat
    pause
    exit /b 1
)

echo.
echo [*] Running injector (detection only)...
echo [*] Check the output below:
echo.
echo ================================
echo.

injector.exe

echo.
echo ================================
echo.
echo [*] Check injector.log for detailed information
echo.

if exist "injector.log" (
    echo [*] Last 20 lines of log:
    echo.
    powershell -Command "Get-Content injector.log -Tail 20"
)

echo.
pause
