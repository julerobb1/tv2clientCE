@echo off
rem Rebuild all C# executables using built-in Windows .NET Framework 4.x csc.exe
setlocal
cd /d "%~dp0"
set CSC=C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe
if not exist "%CSC%" set CSC=C:\Windows\Microsoft.NET\Framework\v4.0.30319\csc.exe
if not exist "%CSC%" (
  echo ERROR: csc.exe not found.
  exit /b 1
)

echo Building SetupMediaroom.exe ...
"%CSC%" /nologo /optimize+ /out:SetupMediaroom.exe src\SetupMediaroom.cs || exit /b 1

echo Building RefreshLiveFeeds.exe ...
"%CSC%" /nologo /optimize+ /r:System.Xml.dll /r:System.IO.Compression.dll /out:RefreshLiveFeeds.exe src\RefreshLiveFeeds.cs || exit /b 1

echo Building MrMockServer.exe ...
"%CSC%" /nologo /optimize+ /r:System.Numerics.dll /out:MrMockServer.exe src\MrMockServer.cs src\MrListings.cs || exit /b 1

echo Building MrDesktopLauncher.exe ...
"%CSC%" /nologo /optimize+ /target:winexe /r:System.Windows.Forms.dll /r:System.Drawing.dll /out:MrDesktopLauncher.exe src\MrDesktopLauncher.cs src\MrVideo.cs || exit /b 1

where gcc >nul 2>&1
if errorlevel 1 (
  echo gcc not found on PATH; keeping the existing MrD3D9Presenter.dll and MrPathRedirect.dll.
  goto :done
)
echo Building MrD3D9Presenter.dll ...
gcc -shared -O2 -o MrD3D9Presenter.dll src\mr_d3d9.c -ld3d9 || exit /b 1
echo Building MrPathRedirect.dll ...
gcc -shared -O2 -static-libgcc -o MrPathRedirect.dll src\mr_pathredir.c src\minhook\src\buffer.c src\minhook\src\hook.c src\minhook\src\trampoline.c src\minhook\src\hde\hde64.c -Isrc\minhook\include -Isrc\minhook\src -Isrc || exit /b 1
:done
echo All executables built cleanly.
