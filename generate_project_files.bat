@echo off
pushd "%~dp0"
call Automation\build.bat generate Release
popd
