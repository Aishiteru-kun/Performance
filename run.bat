@echo off
pushd "%~dp0"
if "%~1"=="" (
    call Automation\build.bat run Release
) else (
    call Automation\build.bat run %~1
)
popd
