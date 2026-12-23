# tv2clientCE

Runs Microsoft Mediaroom TV2ClientCE (AT&T U-verse 2.6 client) on desktop Windows against a local mock server with live IPTV channels and EPG.

## Download (Windows x64)

Latest build: [tv2clientCE-win-x64.zip](https://github.com/julerobb1/tv2clientCE/releases/latest/download/tv2clientCE-win-x64.zip)

Unzip anywhere on Windows, then run `Start-Mediaroom-Interactive.bat`. Pushes to `dev` / `main` publish a fresh zip automatically via GitHub Actions. First launch generates `auth\` keys via `SetupMediaroom.exe` if needed.

## Quick Start

1. Clone the repo (or download it) on Windows.
2. Make sure `ffmpeg.exe` is installed and in `PATH` (needed for in-window live video and DVR):
   ```
   winget install Gyan.FFmpeg
   ```
3. Run `Setup.bat` (or `SetupMediaroom.exe`). This generates your local RSA keys/certificates in `auth\` and pulls a fresh live channel lineup + EPG.
4. Run `Start-Mediaroom-Interactive.bat`.

If you skip step 3, `Start-Mediaroom-Interactive.bat` automatically runs `SetupMediaroom.exe --keys-only` on first launch so `auth\` is created for you.

## Controls

- **G** — Guide
- **M** — Main Menu
- **I** — Program Info
- **Arrow keys / Enter / Esc** — Navigate, select, back
- **PgUp / PgDn** — Channel Up / Down
- **P / Space** — Pause / Resume
- **F8 or - / F9 or + / F10** — Volume Down / Up / Mute
- **R** — Start / Stop DVR recording (`recordings\`)
- **D** — Recorded TV list
- **, / Ctrl+Left** — Rewind 10 seconds
- **. / Ctrl+Right** — Forward 10 seconds
- **E** — Exit to live TV

## Live Channels & EPG

`RefreshLiveFeeds.exe` downloads Samsung TV Plus US and Pluto TV US lineups + EPG into `feeds\lineup.txt` and `feeds\epg.json`. Run it anytime to refresh the schedule.

## Setup & Keys

`SetupMediaroom.exe` is a standalone .NET Framework 4.x executable (no PowerShell or OpenSSL required). It generates fresh local 1024-bit RSA keypairs, BCrypt key blobs, MRPK certs, and a Win32-serialized self-signed X.509 client certificate in `auth\`.

Options:
- `SetupMediaroom.exe --force` — regenerate all local keys/certs
- `SetupMediaroom.exe --keys-only` — generate missing keys only
- `SetupMediaroom.exe --no-feeds` — skip feed download

`auth\` is git-ignored so private keys are never committed.

## Building from Source

Run `build.bat` to rebuild all C# executables using Windows' built-in `.NET Framework 4.x` `csc.exe`:
- `SetupMediaroom.exe` (`src\SetupMediaroom.cs`)
- `RefreshLiveFeeds.exe` (`src\RefreshLiveFeeds.cs`)
- `MrMockServer.exe` (`src\MrMockServer.cs`, `src\MrListings.cs`)
- `MrDesktopLauncher.exe` (`src\MrDesktopLauncher.cs`, `src\MrVideo.cs`)

Native Windows stub DLLs (`TV2Engine.dll`, `coredll.dll`, `uspce.dll`, `xdrm.dll`, `MSCOREE3_5.dll`) are built from `src\*_stub.c` with MinGW-w64 `gcc -shared -O2`.

`MrD3D9Presenter.dll` (Direct3D 9 video presenter, `src\mr_d3d9.c`) and `MrPathRedirect.dll` (path redirector, `src\mr_pathredir.c`, uses MinHook in `src\minhook`) are built the same way, and `build.bat` builds them too when `gcc` is on `PATH`. Set `MR_NO_D3D9=1` to fall back to GDI+ drawing.

## Project Layout

- `Start-Mediaroom-Interactive.bat` — Starts `MrMockServer.exe` and launches `MrDesktopLauncher.exe`. No drive letter is mapped; `MrPathRedirect.dll` sends `\Hard Disk`, `\Hard Disk2` and `\Temp` to `drive\`
- `Setup.bat` / `SetupMediaroom.exe` — First-run setup and local RSA key generator
- `RefreshLiveFeeds.exe` — Live lineup + EPG updater
- `MrMockServer.exe` — Local Mediaroom SOAP/auth/EPG server (`127.0.0.1:18080`)
- `MrDesktopLauncher.exe` — Desktop host window, input router, in-window video compositor, and DVR recorder
- `bin\` — Mediaroom client binaries (`tv2clientce.exe`, `tv2clientcorece.dll`, bridges)
- `drive\` — Client virtual hard disk (UI assets, fonts, sounds, `BOOT.PRF`)
- `feeds\` — Channel lineup and guide header
- `src\` — C# and C source code