@echo off
echo ================================
echo  Multi-Client Injector Builder
echo ================================
echo.

REM Detect Visual Studio
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -property installationPath`) do set "VSPATH=%%i"

if not exist "%VSPATH%" (
    echo [!] Visual Studio not found
    pause
    exit /b 1
)

REM Use x64 instead of x86
set "VCVARS=%VSPATH%\VC\Auxiliary\Build\vcvars64.bat"

echo [*] Initializing MSVC environment (x64)...
call "%VCVARS%"

echo.
echo [*] Configuring CMake (x64)...
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release

if %errorlevel% neq 0 (
    echo [!] CMake configuration failed
    pause
    exit /b 1
)

echo.
echo [*] Building...
cmake --build build

if %errorlevel% neq 0 (
    echo [!] Build failed
    pause
    exit /b 1
)

echo.
echo [+] Build successful!
echo [*] Output files:
echo     - build\injector.exe
echo     - build\auto_injector.exe  
echo     - build\client.dll
echo.
echo [!] IMPORTANT: Run injector.exe as Administrator!
echo.
pause
