@echo off
rem Launch the Mediaroom desktop experiment in an interactive window with keyboard + mouse
cd /d "%~dp0"
subst M: "%~dp0drive" >nul 2>&1
if exist mock-stop.flag del mock-stop.flag
start "" /min MrMockServer.exe auth 18080
timeout /t 2 /nobreak >nul
set MR_INTERACTIVE=1
set MR_WORKDIR=M:\
cd /d M:\
"%~dp0MrDesktopLauncher.exe" interactive
