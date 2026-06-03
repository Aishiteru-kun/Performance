@echo off
setlocal
pushd "%~dp0.."

python --version >nul 2>&1
if errorlevel 1 (
    echo Python is not installed. Please install Python to continue.
    popd & endlocal & exit /b 1
)

if "%~1"=="" (
    echo Usage: build.bat clean^|generate^|build^|clang_format^|test^|run [Debug^|Release]
    popd & endlocal & exit /b 1
)

if "%~2"=="" (
    python Automation\automation.py %~1
) else (
    python Automation\automation.py %~1 --configuration %~2
)

set "RC=%errorlevel%"
popd & endlocal & exit /b %RC%
