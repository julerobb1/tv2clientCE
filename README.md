# tv2clientCE - Mediaroom desktop experiment

Runs Microsoft Mediaroom TV2ClientCE (U-verse client 2.6) on a Windows desktop against a local mock server.

## Start
Run Start-Mediaroom-Interactive.bat. It maps M: to drive, starts MrMockServer.exe on 127.0.0.1:18080, and opens the Mediaroom Desktop window.
Keys: G guide, M menu, arrows, Enter, Esc back, I info, PgUp/PgDn channel up/down, digits tune, E exit to TV.

## Live channels
feeds/lineup.txt holds 20 Samsung TV Plus US channels with EPG. MrMockServer serves their real channel numbers and names.
The launcher plays the tuned channel in an ffplay window and follows channel up/down, digit entry, and Guide selection.
Refresh: powershell -ExecutionPolicy Bypass -File Refresh-LiveFeeds.ps1

## Build
C#: C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe (MrMockServer needs /r:System.Numerics.dll)
Native stubs: C:\Users\juler\mingw64\bin\gcc.exe -shared -O2

The local test RSA keys in auth/ are not included. Regenerate them before running the mock server.
