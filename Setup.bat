@echo off
setlocal
cd /d "%~dp0"
"%~dp0SetupMediaroom.exe" %*
set RC=%ERRORLEVEL%
if "%~1"=="" pause
exit /b %RC%
