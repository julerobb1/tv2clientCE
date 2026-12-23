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

echo All C# executables built cleanly.
