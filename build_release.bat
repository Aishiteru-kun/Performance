@echo off
pushd "%~dp0"
call Automation\build.bat generate Release
call Automation\build.bat build Release
popd
