/* stand-in for CE-only coredll exports */

#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
static CRITICAL_SECTION g_cs;
static char g_log[MAX_PATH];
static void logf_(const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    EnterCriticalSection(&g_cs);
    FILE* f = fopen(g_log, "a");
    if (f) {
        SYSTEMTIME st; GetLocalTime(&st);
        fprintf(f, "%02d:%02d:%02d.%03d tid=%lu ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, GetCurrentThreadId());
        vfprintf(f, fmt, ap); fputc('\n', f); fclose(f);
    }
    LeaveCriticalSection(&g_cs);
    va_end(ap);
}
static void init_log(HMODULE h, const char* fname) {
    InitializeCriticalSection(&g_cs);
    GetModuleFileNameA(h, g_log, MAX_PATH);
    char* p = strrchr(g_log, '\\'); if (p) p[1] = 0;
    strcat(g_log, fname);
}
static volatile LONG g_seq = 0;
__declspec(dllexport) uint64_t GetIdleTime(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { logf_("coredll.dll!GetIdleTime (CE-only stand-in) a=%llx b=%llx -> 0", (unsigned long long)a,(unsigned long long)b); return 0; }
__declspec(dllexport) uint64_t stub_GetTimeZoneInformation(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { logf_("coredll.dll!GetTimeZoneInformation (CE-only stand-in) a=%llx b=%llx -> 0", (unsigned long long)a,(unsigned long long)b); return 0; }
__declspec(dllexport) uint64_t ProfileStart(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { logf_("coredll.dll!ProfileStart (CE-only stand-in) a=%llx b=%llx -> 0", (unsigned long long)a,(unsigned long long)b); return 0; }
__declspec(dllexport) uint64_t ProfileStop(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { logf_("coredll.dll!ProfileStop (CE-only stand-in) a=%llx b=%llx -> 0", (unsigned long long)a,(unsigned long long)b); return 0; }
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID v) { if (r == DLL_PROCESS_ATTACH) { init_log(h, "coredll-calls.log"); logf_("=== coredll stand-in loaded ==="); } return TRUE; }

