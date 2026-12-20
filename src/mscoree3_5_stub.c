#include <windows.h>
#include <stdint.h>
__declspec(dllexport) uint32_t palMemory_GetHeapSize(int which) { return 64u * 1024u * 1024u; }
__declspec(dllexport) int palBoundedHeap_Initialize(uint32_t a, uint32_t b, uint32_t c, uint32_t d) { return 1; }
__declspec(dllexport) const wchar_t* EE_GetCallStack(uint32_t a, void* b, uint32_t c) { return L""; }
__declspec(dllexport) void GC_ReleaseMemory(int a) { }
__declspec(dllexport) void GC_ReleaseMemoryEx(int a, const wchar_t* b) { }
__declspec(dllexport) void GC_SetCustomTriggerValues(uint32_t a, int b) { }
__declspec(dllexport) void PerfMonitor_ExitModule(void) { }
__declspec(dllexport) void PerfMonitor_SetEnabledFlags(uint32_t a) { }
__declspec(dllexport) void PerfMonitor_SetLogFileName(const wchar_t* a) { }
__declspec(dllexport) int PALTime_GetTicks(void) { return (int)GetTickCount(); }
__declspec(dllexport) void PALThread_Sleep(int ms) { Sleep(ms < 0 ? 0 : ms); }
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID v) { return TRUE; }
