@echo off
rem Launch the Mediaroom desktop client (auto-generates local auth keys on first run)
cd /d "%~dp0"
if not exist auth\client_priv.blob "%~dp0SetupMediaroom.exe" --keys-only
if not exist auth\server_priv.blob "%~dp0SetupMediaroom.exe" --keys-only
if not exist auth\client_serialized.cert "%~dp0SetupMediaroom.exe" --keys-only
if not exist feeds\lineup.txt (
  if exist RefreshLiveFeeds.exe "%~dp0RefreshLiveFeeds.exe"
)
subst M: "%~dp0drive" >nul 2>&1
if exist mock-stop.flag del mock-stop.flag
start "" /min MrMockServer.exe auth 18080
timeout /t 2 /nobreak >nul
set MR_INTERACTIVE=1
set MR_WORKDIR=M:\
cd /d M:\
"%~dp0MrDesktopLauncher.exe" interactive
