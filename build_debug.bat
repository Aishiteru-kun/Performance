@echo off
pushd "%~dp0"
call Automation\build.bat generate Debug
call Automation\build.bat build Debug
popd
