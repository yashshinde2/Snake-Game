@echo off
REM Snake Game - Windows Build Script

setlocal enabledelayedexpansion

echo.
echo ╔════════════════════════════════════════╗
echo ║   Snake Game - C++ with Raylib        ║
echo ║   Windows Build Script                ║
echo ╚════════════════════════════════════════╝
echo.

REM Check if MinGW is installed
where g++ >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] g++ not found in PATH
    echo.
    echo Please install MinGW-w64 or ensure it's in your PATH:
    echo   - Download from: https://www.mingw-w64.org/
    echo   - Or use: https://www.msys2.org/ (recommended)
    echo.
    pause
    exit /b 1
)

echo [INFO] Found g++ compiler
echo.

REM Check for Raylib
echo [INFO] Checking for Raylib...
setlocal
REM Try common install locations
set RAYLIB_FOUND=0
if exist "C:\raylib" (
    set RAYLIB_PATH=C:\raylib
    set RAYLIB_FOUND=1
    goto raylib_found
)
if exist "%PROGRAMFILES%\raylib" (
    set RAYLIB_PATH=%PROGRAMFILES%\raylib
    set RAYLIB_FOUND=1
    goto raylib_found
)
if exist "%PROGRAMFILES(X86)%\raylib" (
    set RAYLIB_PATH=%PROGRAMFILES(X86)%\raylib
    set RAYLIB_FOUND=1
    goto raylib_found
)

:raylib_found
if %RAYLIB_FOUND% equ 1 (
    echo [OK] Raylib found at: !RAYLIB_PATH!
    set RAYLIB_INCLUDE=!RAYLIB_PATH!\include
    set RAYLIB_LIB=!RAYLIB_PATH!\lib
) else (
    echo [WARNING] Raylib not found in standard locations
    echo [INFO] Assuming Raylib is in system PATH or using default locations
    set RAYLIB_INCLUDE=
    set RAYLIB_LIB=
)

echo.
echo [INFO] Building Snake Game...
echo.

REM Create output directory
if not exist bin mkdir bin

REM Compile with g++
if "%RAYLIB_INCLUDE%"=="" (
    REM Use system include paths
    g++ -o bin\snake_game.exe snake_game.cpp -lraylib -lwinmm -lgdi32 -lws2_32 -std=c++17 -O2
) else (
    REM Use custom Raylib path
    g++ -o bin\snake_game.exe snake_game.cpp ^
        -I"%RAYLIB_INCLUDE%" -L"%RAYLIB_LIB%" ^
        -lraylib -lwinmm -lgdi32 -lws2_32 -std=c++17 -O2
)

if %ERRORLEVEL% equ 0 (
    echo.
    echo ╔════════════════════════════════════════╗
    echo ║   BUILD SUCCESSFUL!                   ║
    echo ╚════════════════════════════════════════╝
    echo.
    echo [INFO] Executable created: bin\snake_game.exe
    echo.
    echo Running game...
    echo.
    cd bin
    snake_game.exe
    cd ..
) else (
    echo.
    echo ╔════════════════════════════════════════╗
    echo ║   BUILD FAILED!                       ║
    echo ╚════════════════════════════════════════╝
    echo.
    echo [ERROR] Compilation error occurred
    echo.
    echo Troubleshooting:
    echo   1. Ensure MinGW-w64 is properly installed
    echo   2. Verify Raylib is installed and in PATH
    echo   3. Check environment variables are set correctly
    echo.
    echo Installation Instructions:
    echo   1. Install MSYS2: https://www.msys2.org/
    echo   2. Open MSYS2 terminal and run:
    echo      pacman -S mingw-w64-x86_64-gcc
    echo      pacman -S mingw-w64-x86_64-raylib
    echo   3. Add MSYS2 bin to Windows PATH
    echo.
    pause
    exit /b 1
)

endlocal
