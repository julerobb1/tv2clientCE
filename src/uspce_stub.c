/* x64 stand-in for uspce.dll (Windows CE Uniscribe): forwards ScriptIsComplex to Windows usp10.dll */
#include <windows.h>
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID p) { return TRUE; }

