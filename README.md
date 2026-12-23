# tv2clientCE - Mediaroom desktop experiment

Runs Microsoft Mediaroom TV2ClientCE (U-verse client 2.6) on a Windows desktop against a local mock server.

## Download (Windows x64)

Latest build: [tv2clientCE-win-x64.zip](https://github.com/julerobb1/tv2clientCE/releases/latest/download/tv2clientCE-win-x64.zip)

Unzip anywhere on Windows, then run `Start-Mediaroom-Interactive.bat`. Pushes to `dev` / `main` publish a fresh zip automatically via GitHub Actions.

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

`auth/` ships public blobs and certs only (`server_priv.blob` is gitignored). Generate a matching RSA keypair and place `client_priv.blob`, `client_pub.blob`, `server_priv.blob`, `server_pub.blob`, and `server.cert` under `auth/` before the mock server can sign tickets (see experiment notes in-tree). GitHub Release builds include whatever is in `auth/` at build time.
