@echo off
setlocal
pushd "%~dp0"
call ufbt %*
set "result=%errorlevel%"
popd
exit /b %result%
