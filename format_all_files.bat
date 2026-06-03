@echo off
pushd "%~dp0"
call Automation\build.bat clang_format
popd
