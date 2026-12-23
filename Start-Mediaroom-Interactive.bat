@echo off
rem Launch the Mediaroom desktop client (auto-generates local auth keys on first run)
rem No subst drive letter: MrPathRedirect.dll inside MrDesktopLauncher maps \Hard Disk, \Hard Disk2, \Temp to .\drive\...
cd /d "%~dp0"
rem Release zips carry these two DLLs in bin\; put them next to the launcher
if not exist "%~dp0MrPathRedirect.dll" if exist "%~dp0bin\MrPathRedirect.dll" copy /y "%~dp0bin\MrPathRedirect.dll" "%~dp0" >nul
if not exist "%~dp0MrD3D9Presenter.dll" if exist "%~dp0bin\MrD3D9Presenter.dll" copy /y "%~dp0bin\MrD3D9Presenter.dll" "%~dp0" >nul
if not exist auth\client_priv.blob "%~dp0SetupMediaroom.exe" --keys-only
if not exist auth\server_priv.blob "%~dp0SetupMediaroom.exe" --keys-only
if not exist auth\client_serialized.cert "%~dp0SetupMediaroom.exe" --keys-only
if not exist feeds\lineup.txt (
  if exist RefreshLiveFeeds.exe "%~dp0RefreshLiveFeeds.exe"
)
if exist mock-stop.flag del mock-stop.flag
start "" /min MrMockServer.exe auth 18080
timeout /t 2 /nobreak >nul
set MR_INTERACTIVE=1
set MR_WORKDIR=%~dp0drive
cd /d "%~dp0drive"
"%~dp0MrDesktopLauncher.exe" interactive
