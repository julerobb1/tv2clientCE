/* logging stand-in for TV2Engine.dll, generated on G15 from the client's DllImport table */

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
static void mr_logstr(const char* tag, uint64_t a, uint64_t b);
static int g_rblog = 0, g_saveframes = 0; static void mr_publish(void); static int mr_compositor_alive(void);
static void rb_endbatch(uint64_t a, uint64_t b, LONG batch);
__declspec(dllexport) uint64_t CloseThreadHandle(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!CloseThreadHandle a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t GetCurrentThreadHandle(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!GetCurrentThreadHandle a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AVDiag_GetDiagnosticEvent(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { Sleep(1000); LONG s = InterlockedIncrement(&g_seq); static LONG dn; if (InterlockedIncrement(&dn) > 3) return 0; logf_("#%ld TV2Engine.dll!TV2AVEngine_AVDiag_GetDiagnosticEvent a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AVDiag_RegisterFilters(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_AVDiag_RegisterFilters a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AccountAuthProtectData(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_AccountAuthProtectData a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AccountAuthVerifyData(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_AccountAuthVerifyData a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AddAccountSessionKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_AddAccountSessionKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_ClearKaraokeTune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_ClearKaraokeTune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_ClearSimpleDefinitionOnlyTune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_ClearSimpleDefinitionOnlyTune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Command(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { mr_logstr("AVCOMMAND", b, c); LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Command a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_CreateTunerSession(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_CreateTunerSession a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Delete(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Delete a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_DeleteTunerSession(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_DeleteTunerSession a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Detune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Detune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_DumpAttribute(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_DumpAttribute a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_EIT_ClearSectionVersionTable(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_EIT_ClearSectionVersionTable a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_EIT_Command(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_EIT_Command a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_EIT_LastEITReceived(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_EIT_LastEITReceived a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_EdgeMapUpdateAddEntry(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_EdgeMapUpdateAddEntry a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_EdgeMapUpdateDone(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_EdgeMapUpdateDone a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_EdgeMapUpdatePurgeStale(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_EdgeMapUpdatePurgeStale a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_EdgeMapUpdateStart(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_EdgeMapUpdateStart a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetBufferingTime(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetBufferingTime a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetCCLanguage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetCCLanguage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetCurrentMediaTime(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetCurrentMediaTime a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetDvrDiskSpaceUsage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetDvrDiskSpaceUsage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetGroupValue(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetGroupValue a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetHDCPState(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetHDCPState a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetManifest(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetManifest a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetRecordingList(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetRecordingList a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetThumbnailByIndex(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetThumbnailByIndex a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetThumbnailByTimestamp(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetThumbnailByTimestamp a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetThumbnailQualityLevel(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetThumbnailQualityLevel a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_GetValue(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_GetValue a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_HandleCommand(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { mr_logstr("AVCMD", a, b); LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_HandleCommand a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_InsertStream(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_InsertStream a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_IsStreamActive(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_IsStreamActive a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_KaraokeInit(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_KaraokeInit a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_KaraokeQuerySupportMode(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_KaraokeQuerySupportMode a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_KaraokeSelectInputChannel(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_KaraokeSelectInputChannel a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_KaraokeSetAccompVolume(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_KaraokeSetAccompVolume a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_KaraokeSetMicEcho(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_KaraokeSetMicEcho a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_KaraokeSetMicVolume(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_KaraokeSetMicVolume a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_KaraokeSetMode(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_KaraokeSetMode a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_KaraokeShiftAccompKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_KaraokeShiftAccompKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_KeyDown(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_KeyDown a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_NativeSocket_Acquire(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_NativeSocket_Acquire a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_NativeSocket_CancelPrepare(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_NativeSocket_CancelPrepare a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_NativeSocket_Dispose(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_NativeSocket_Dispose a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_NativeSocket_Prepare(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_NativeSocket_Prepare a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_NativeSocket_SetValue(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_NativeSocket_SetValue a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_NetworkProfile_AddSession(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_NetworkProfile_AddSession a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_NetworkProfile_RemoveSession(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_NetworkProfile_RemoveSession a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_NetworkProfile_SetOption(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_NetworkProfile_SetOption a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_NodeStatus_Command(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_NodeStatus_Command a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Pause(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Pause a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_PauseLive(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_PauseLive a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_PipeOwnsAudio(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_PipeOwnsAudio a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Play(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Play a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_PlayUISound(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_PlayUISound a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_PreInitDecoders(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_PreInitDecoders a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_PrepareToTune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_PrepareToTune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
static volatile LONG g_status = 0;
__declspec(dllexport) uint64_t TV2AVEngine_ProcessCommand(uint64_t a, uint64_t b, uint64_t c, uint64_t d, int timeout) { LONG s = InterlockedIncrement(&g_seq); int isStatus = (b == 6 && a && memcmp((void*)a, "status", 6) == 0); if (isStatus) { LONG n = InterlockedIncrement(&g_status); DWORD ms = (timeout > 0 && timeout <= 5000) ? (DWORD)timeout : 100; Sleep(ms); if (n <= 3 || n % 50 == 0) logf_("#%ld TV2Engine.dll!TV2AVEngine_ProcessCommand status poll #%ld timeout=%d slept=%lu -> 0", s, n, timeout, ms); return 0; } char cmd[128]; unsigned len = (unsigned)(b < 120 ? b : 120); if (a) { memcpy(cmd, (void*)a, len); cmd[len] = 0; } else cmd[0] = 0; logf_("#%ld TV2Engine.dll!TV2AVEngine_ProcessCommand cmd='%s' len=%llu outlen=%llu timeout=%d -> 0", s, cmd, (unsigned long long)b, (unsigned long long)d, timeout); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_RecordingManager_RefreshTuneUrl(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_RecordingManager_RefreshTuneUrl a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_RecordingManager_StartRecording(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_RecordingManager_StartRecording a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_RecordingManager_StopRecording(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_RecordingManager_StopRecording a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_RecordingManager_UpdateRecordTimes(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_RecordingManager_UpdateRecordTimes a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_RecordingStoreMount(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_RecordingStoreMount a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_RecordingStoreUnmount(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_RecordingStoreUnmount a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_RetrieveDiagnostics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_RetrieveDiagnostics a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_RetrieveOnscreenDiagnostics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_RetrieveOnscreenDiagnostics a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_RetrieveTunerDiagnostics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_RetrieveTunerDiagnostics a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetAccessControl(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetAccessControl a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetAccountSessionKeyV1(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetAccountSessionKeyV1 a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetAudioDescriptionLanguage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetAudioDescriptionLanguage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetAudioDescriptionLanguages(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetAudioDescriptionLanguages a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetAudioDescriptionVolume(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetAudioDescriptionVolume a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetAudioLanguage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetAudioLanguage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetAudioLanguages(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetAudioLanguages a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetAudioLineState(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetAudioLineState a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetAudioOutputFormat(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetAudioOutputFormat a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetBufferLength(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetBufferLength a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetBufferingTime(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetBufferingTime a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetCCAttributes(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetCCAttributes a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetCCChannel(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetCCChannel a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetCCFont(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetCCFont a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetCCLanguage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetCCLanguage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetCCTextLeadingPaddings(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetCCTextLeadingPaddings a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetClipPlay(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetClipPlay a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetDolbyTB11(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetDolbyTB11 a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetHDCPState(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetHDCPState a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetKaraokeTune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetKaraokeTune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetSecondaryAudioPreference(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetSecondaryAudioPreference a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetSimpleDefinitionOnlyTune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetSimpleDefinitionOnlyTune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetSubtitleLanguage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetSubtitleLanguage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetSubtitleLanguages(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetSubtitleLanguages a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetThumbnailQualityLevel(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetThumbnailQualityLevel a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetValue(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { mr_logstr("AVSET", a, b); LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetValue a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetVolume(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetVolume a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Start(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Start a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Step(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Step a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Stop(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Stop a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Thumbnail_Close(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Thumbnail_Close a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Thumbnail_Length(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Thumbnail_Length a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Thumbnail_Open(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Thumbnail_Open a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Thumbnail_Read(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Thumbnail_Read a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Tune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { mr_logstr("TUNE", b, 0); LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Tune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_TuneDone(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_TuneDone a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_TuneRefresh(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { mr_logstr("TUNEREFRESH", b, 0); LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_TuneRefresh a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_UpdateNativeCCTicket(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_UpdateNativeCCTicket a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Cardea_DeregisterFromService(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Cardea_DeregisterFromService a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Cardea_GetRegistrationRequest(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Cardea_GetRegistrationRequest a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Cardea_Init(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Cardea_Init a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Cardea_ProcessRegistrationResponse(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Cardea_ProcessRegistrationResponse a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_AddReleaseTracingData(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_AddReleaseTracingData a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_BatchBypass(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_BatchBypass a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ClientUpgradeRemoveFile(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ClientUpgradeRemoveFile a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_CloseHandle(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_CloseHandle a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_CodePitchCount(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_CodePitchCount a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Crash(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Crash a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Create(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Create a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_CreateDiagnostics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_CreateDiagnostics a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_CreateEventDispatcher(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_CreateEventDispatcher a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_CreateFile(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_CreateFile a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_CreatePipeManager(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_CreatePipeManager a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_DVRInitialize(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_DVRInitialize a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Destroy(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Destroy a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_DestroyDiagnostics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_DestroyDiagnostics a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_DestroyEventDispatcher(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_DestroyEventDispatcher a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_DestroyGraphics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_DestroyGraphics a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_DestroyNTP(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_DestroyNTP a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_DestroyPipeManager(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_DestroyPipeManager a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_DispatchEvent(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); { char ev[512]; ev[0]=0; if (a) WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)a, -1, ev, 500, NULL, NULL); logf_("#%ld TV2Engine.dll!TV2Engine_DispatchEvent text=%s", s, ev); } logf_("#%ld TV2Engine.dll!TV2Engine_DispatchEvent a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_AddSession(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_AddSession a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_AddTrigger(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_AddTrigger a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_EnableSession(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_EnableSession a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_GetValue(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_GetValue a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_GetValueCount(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_GetValueCount a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_Provision(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_Provision a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_RemoveTrigger(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_RemoveTrigger a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_SetGlobalState(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_SetGlobalState a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_Start(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_Start a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ETV_Unprovision(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ETV_Unprovision a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
static volatile LONG g_batch = 0;
__declspec(dllexport) uint64_t TV2Engine_EndBatch(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); LONG n = InterlockedIncrement(&g_batch); unsigned len = (unsigned)b; char path[MAX_PATH]; strcpy(path, g_log); char* q = strrchr(path, '\\'); if (q) q[1] = 0; char sub[64]; sprintf(sub, "batches\\batch-%02ld-%u.bin", n, len); strcat(path, sub); int saved = 0; if (a && len < 4000000) { FILE* bf = fopen(path, "wb"); if (bf) { saved = (int)fwrite((void*)a, 1, len, bf); fclose(bf); } } logf_("#%ld TV2Engine.dll!TV2Engine_EndBatch batch=%ld buf=%llx len=%u saved=%d -> 0", s, n, (unsigned long long)a, len, saved); rb_endbatch(a, b, n); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Ethernet_UpgradeFirmware(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Ethernet_UpgradeFirmware a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_FlushFileBuffers(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_FlushFileBuffers a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetAdapterInfo(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetAdapterInfo a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetBoxSerialNumber(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetBoxSerialNumber a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetBoxVendor(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetBoxVendor a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetCPUSpeed(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetCPUSpeed a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetCapabilities(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetCapabilities a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetCpuUsage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetCpuUsage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetDHCPAddress(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetDHCPAddress a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetDNSServerAddress(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetDNSServerAddress a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetDiscoveryServiceAddress(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetDiscoveryServiceAddress a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetDiskSpaceInfo(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetDiskSpaceInfo a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetDisplayDiags(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetDisplayDiags a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetDisplayEDID(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetDisplayEDID a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetEthernetDriverInfo(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetEthernetDriverInfo a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetEthernet_Device_Version(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetEthernet_Device_Version a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetEthernet_WIFI_CurrentSSID(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetEthernet_WIFI_CurrentSSID a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetEthernet_WIFI_LinkStatus(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetEthernet_WIFI_LinkStatus a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetEthernet_WIFI_SSID_List(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetEthernet_WIFI_SSID_List a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetEthernet_Wireless_Diagnostics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetEthernet_Wireless_Diagnostics a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetFileSize(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetFileSize a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetFileVersion(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetFileVersion a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetFlashBlockStats(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetFlashBlockStats a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetGatewayAddress(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetGatewayAddress a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetGrabMetrics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetGrabMetrics a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetHeapInfo(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetHeapInfo a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetMacAddress(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetMacAddress a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetManagedHeapSize(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetManagedHeapSize a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
/* NTP stand-in: report synced, time = PC clock as NTP 64-bit timestamp (seconds since 1900 << 32 | fraction). struct alx { long a = time; ... long e = error; } */
__declspec(dllexport) uint64_t TV2Engine_GetNTPTimeEx(void* p) {
    LONG s = InterlockedIncrement(&g_seq);
    FILETIME ft; GetSystemTimeAsFileTime(&ft);
    uint64_t ft64 = ((uint64_t)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
    uint64_t secs = ft64 / 10000000ULL - 9435484800ULL; /* 1601->1970 is 11644473600, +2208988800 to 1900 */
    uint64_t frac = ((ft64 % 10000000ULL) << 32) / 10000000ULL;
    if (p) { memset(p, 0, 9 * 8 + 4); *(uint64_t*)p = (secs << 32) | frac; }
    logf_("#%ld TV2Engine.dll!TV2Engine_GetNTPTimeEx -> synced (stand-in uses PC clock) ntp=%llx", s, (unsigned long long)((secs << 32) | frac));
    return 1;
}
__declspec(dllexport) uint64_t TV2Engine_GetNetworkAccessRequest(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetNetworkAccessRequest a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetNetworkLinkState(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetNetworkLinkState a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetPlatformCrashData(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetPlatformCrashData a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetProcessHeap(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetProcessHeap a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetReleaseTracingData(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetReleaseTracingData a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetReleaseTracingMaximumCharacterCount(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetReleaseTracingMaximumCharacterCount a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetSTBType(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetSTBType a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetSoCInfo(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetSoCInfo a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetSysMem(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetSysMem a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetThreadTimes(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetThreadTimes a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetTime(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetTime a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GetVidMemEx(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetVidMemEx a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GrabCurrentScreen(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GrabCurrentScreen a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_GrabScreenSlice(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GrabScreenSlice a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Graphics_EnableOutputs(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Graphics_EnableOutputs a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Hpna_DeviceFound(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Hpna_DeviceFound a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Hpna_QualityTest(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Hpna_QualityTest a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Hpna_QualityTestSupported(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Hpna_QualityTestSupported a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Hpna_QueryDeviceMac(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Hpna_QueryDeviceMac a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Hpna_QueryStationList(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Hpna_QueryStationList a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Hpna_QueryVersionId(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Hpna_QueryVersionId a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_InitGraphics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); if (a) { int* f = (int*)a; uint64_t* p = (uint64_t*)a; logf_("#%ld TV2Engine.dll!TV2Engine_InitGraphics struct=%llx f0=%d f1=%d f2=%d f3=%d f4=%d f5=%d f6=%d f7=%d ptr8=%llx ptr9=%llx -> 0", s, (unsigned long long)a, f[0],f[1],f[2],f[3],f[4],f[5],f[6],f[7], (unsigned long long)p[4], (unsigned long long)p[5]); } else logf_("#%ld TV2Engine.dll!TV2Engine_InitGraphics null -> 0", s); return 0; }
__declspec(dllexport) uint64_t TV2Engine_InitNetwork(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_InitNetwork a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_InitializeNTP(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_InitializeNTP a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_InternetCheckConnection(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_InternetCheckConnection a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_IsInUpgradeMode(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_IsInUpgradeMode a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_LaunchApp(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_LaunchApp a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_LoadHal(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_LoadHal a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ManagedOOMCrash(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ManagedOOMCrash a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_PhysicsGetValue(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_PhysicsGetValue a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_PhysicsSendEvent(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_PhysicsSendEvent a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Ping(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Ping a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_PowerController_GetMaxWakeupDelayMs(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_PowerController_GetMaxWakeupDelayMs a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_PowerController_SetWakeupDelayAndPowerOff(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_PowerController_SetWakeupDelayAndPowerOff a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_PowerController_Supported(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_PowerController_Supported a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_PowerController_WokeUpFromPowerController(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_PowerController_WokeUpFromPowerController a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_PowerManagement_SetState(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_PowerManagement_SetState a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_RFMod_Disable(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_RFMod_Disable a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_RFMod_Enable(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_RFMod_Enable a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_RFMod_GetInfo(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_RFMod_GetInfo a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_RFMod_GetNumberOfModulators(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_RFMod_GetNumberOfModulators a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_RFMod_SetChannel(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_RFMod_SetChannel a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ReadFile(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ReadFile a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_RegisterForGCStats(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_RegisterForGCStats a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ResetNTPServers(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ResetNTPServers a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_RestartBox(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_RestartBox a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_RestartBoxDismountAllPartitions(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_RestartBoxDismountAllPartitions a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SCART_DisableVCRLoopThru(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SCART_DisableVCRLoopThru a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ScanVolume(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ScanVolume a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ScreenPowerOnState(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ScreenPowerOnState a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Script_Execute(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); static LONG hostSeq = 0x1000; uint64_t hv = 0; if (a == 1 && b) { hv = (uint64_t)InterlockedIncrement(&hostSeq); *(uint64_t*)b = hv; } logf_("#%ld TV2Engine.dll!TV2Engine_Script_Execute op=%llu hostptr=%llx -> host %llx", s, (unsigned long long)a, (unsigned long long)b, (unsigned long long)hv); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Script_GetRequest(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Script_GetRequest a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Script_GetResult(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Script_GetResult a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Script_Initialize(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Script_Initialize a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Script_ReturnResult(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Script_ReturnResult a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_Script_WaitForRequest(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Script_WaitForRequest a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetEndOfFile(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetEndOfFile a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetEthernet_WIFI_LED_Signal_Strength_Info(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetEthernet_WIFI_LED_Signal_Strength_Info a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetEthernet_WIFI_Radio_Info(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetEthernet_WIFI_Radio_Info a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetEthernet_WIFI_SSID(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetEthernet_WIFI_SSID a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetFileAttributes(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetFileAttributes a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetFilePointer(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetFilePointer a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetHighlightColorMarkers(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetHighlightColorMarkers a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetLED(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetLED a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetRadioFrequencyRemoteHomeId(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetRadioFrequencyRemoteHomeId a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetScreenMode(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetScreenMode a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetSoCHalConfig(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetSoCHalConfig a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetThreadPriority(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetThreadPriority a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetTime(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetTime a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetTimeZone(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetTimeZone a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SetVFDText(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SetVFDText a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ShutdownGraphics(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ShutdownGraphics a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ShutdownNTP(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ShutdownNTP a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_ShutdownPipeNanager(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_ShutdownPipeNanager a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_StartCELogFlush(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_StartCELogFlush a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_StartMonitorHardDisk(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_StartMonitorHardDisk a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_StopCELogFlush(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_StopCELogFlush a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_SupportsScreenMode(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_SupportsScreenMode a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_TVEnable(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_TVEnable a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_TickleWatchdog(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_TickleWatchdog a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_TimelineGetValue(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_TimelineGetValue a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_TriggerHardDR(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_TriggerHardDR a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_TriggerOemOperation(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_TriggerOemOperation a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Engine_WriteFile(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_WriteFile a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Playready_InitDirs(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Playready_InitDirs a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_CreateBoxUniqueData(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_CreateBoxUniqueData a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }


__declspec(dllexport) uint64_t TV2SecureCore_CreateOMAC1SignatureKeyProvided_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_CreateOMAC1SignatureKeyProvided a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMAddSessionKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMAddSessionKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMForceAVSessionKeyInvalid(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMForceAVSessionKeyInvalid a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMGetAVTicketFromAVSessionKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMGetAVTicketFromAVSessionKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMGetPublicCert(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMGetPublicCert a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMGetReffedCurrentAVSessionKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMGetReffedCurrentAVSessionKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMGetReffedLocalKeyGenSessionKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMGetReffedLocalKeyGenSessionKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyQueue_AddBoundaryKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyQueue_AddBoundaryKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyQueue_CoverageEnd_get(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyQueue_CoverageEnd_get a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyQueue_CreatePauseBufRef(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyQueue_CreatePauseBufRef a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyQueue_DestroyPauseBufRef(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyQueue_DestroyPauseBufRef a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyQueue_GetWithRef(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyQueue_GetWithRef a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyQueue_ReleaseRef(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyQueue_ReleaseRef a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyQueue_RightsFlags_set(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyQueue_RightsFlags_set a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyQueue_SetPastKeysKeepAround(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyQueue_SetPastKeysKeepAround a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyRing_AddBoundaryKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyRing_AddBoundaryKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyRing_Create(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyRing_Create a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMKeyRing_Destroy(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMKeyRing_Destroy a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMLoadGRCMembershipToken(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMLoadGRCMembershipToken a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMPrepareSessionKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMPrepareSessionKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMReleaseAVSessionKeyRef(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMReleaseAVSessionKeyRef a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMTrimBoundaryKeys(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMTrimBoundaryKeys a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMTrimSessionKeys(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMTrimSessionKeys a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DRMVerifyOMAC1Signature(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DRMVerifyOMAC1Signature a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_DecryptMessage_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DecryptMessage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }

__declspec(dllexport) uint64_t TV2SecureCore_EncryptMessage_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_EncryptMessage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }



__declspec(dllexport) uint64_t TV2SecureCore_GetLiveServiceCount(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_GetLiveServiceCount a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_GetLiveServices(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_GetLiveServices a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }




__declspec(dllexport) uint64_t TV2SecureCore_Init(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_Init a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_IsDevelopmentPlatform(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_IsDevelopmentPlatform a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_LoadPublicKey_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_LoadPublicKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_LoadPublicKeyWithoutChainBlob_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_LoadPublicKeyWithoutChainBlob a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_RSADecryptMessage_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_RSADecryptMessage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_RSAEncryptMessage_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_RSAEncryptMessage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_TryGetGrcForGrcSet(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_TryGetGrcForGrcSet a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_UnloadPublicKey_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_UnloadPublicKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_VerifyMessageSignature_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_VerifyMessageSignature a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_VerifyOMAC1SignatureKeyProvided_generic_unused(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_VerifyOMAC1SignatureKeyProvided a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Uniscribe_Create(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Uniscribe_Create a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Uniscribe_Delete(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Uniscribe_Delete a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Uniscribe_GetGlyphs(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Uniscribe_GetGlyphs a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2Uniscribe_IsRTL(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Uniscribe_IsRTL a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }

__declspec(dllexport) void TV2Engine_QueryPerformanceCounter(int64_t* p) {
    LONG s = InterlockedIncrement(&g_seq); LARGE_INTEGER li; QueryPerformanceCounter(&li); if (p) *p = li.QuadPart;
    logf_("#%ld TV2Engine.dll!TV2Engine_QueryPerformanceCounter -> %lld", s, (long long)li.QuadPart);
}
__declspec(dllexport) void TV2Engine_QueryPerformanceFrequency(int64_t* p) {
    LONG s = InterlockedIncrement(&g_seq); LARGE_INTEGER li; QueryPerformanceFrequency(&li); if (p) *p = li.QuadPart;
    logf_("#%ld TV2Engine.dll!TV2Engine_QueryPerformanceFrequency -> %lld", s, (long long)li.QuadPart);
}
__declspec(dllexport) int TV2Engine_GetStoragePaths(wchar_t* p0, uint32_t n0, wchar_t* p1, uint32_t n1, wchar_t* p2, uint32_t n2) {
    LONG s = InterlockedIncrement(&g_seq);
    if (p0 && n0) lstrcpynW(p0, L"Hard Disk", n0);
    if (p1 && n1) lstrcpynW(p1, L"Hard Disk", n1);
    if (p2 && n2) lstrcpynW(p2, L"Hard Disk", n2);
    logf_("#%ld TV2Engine.dll!TV2Engine_GetStoragePaths -> filled 'Hard Disk', TRUE", s);
    return 1;
}

/* ---- batch renderer: decodes TV2Engine_EndBatch compositor stream and paints it into TV2Client ---- */
#include <wchar.h>
typedef int GpStatus;
typedef void GpImage; typedef void GpGraphics; typedef void GpBitmap;
typedef struct { UINT32 GdiplusVersion; void* DebugEventCallback; BOOL SuppressBackgroundThread; BOOL SuppressExternalCodecs; } GdiplusStartupInput_;
typedef struct { GUID Guid; ULONG NumberOfValues; ULONG Type; VOID* Value; } EncoderParameter_;
typedef struct { UINT Count; EncoderParameter_ Parameter[1]; } EncoderParameters_;
typedef struct { CLSID Clsid; GUID FormatID; const WCHAR* CodecName; const WCHAR* DllName; const WCHAR* FormatDescription; const WCHAR* FilenameExtension; const WCHAR* MimeType; DWORD Flags; DWORD Version; DWORD SigCount; DWORD SigSize; const BYTE* SigPattern; const BYTE* SigMask; } ImageCodecInfo_;
extern GpStatus WINAPI GdiplusStartup(ULONG_PTR*, const GdiplusStartupInput_*, void*);
extern GpStatus WINAPI GdipCreateBitmapFromStream(IStream*, GpBitmap**);
extern GpStatus WINAPI GdipCreateBitmapFromScan0(INT, INT, INT, INT, BYTE*, GpBitmap**);
extern GpStatus WINAPI GdipGetImageGraphicsContext(GpImage*, GpGraphics**);
extern GpStatus WINAPI GdipDrawImageRectRectI(GpGraphics*, GpImage*, INT, INT, INT, INT, INT, INT, INT, INT, INT, const void*, void*, void*);
extern GpStatus WINAPI GdipGraphicsClear(GpGraphics*, DWORD);
extern GpStatus WINAPI GdipCreateFromHDC(HDC, GpGraphics**);
extern GpStatus WINAPI GdipSetInterpolationMode(GpGraphics*, INT);
extern GpStatus WINAPI GdipDeleteGraphics(GpGraphics*);
extern GpStatus WINAPI GdipDisposeImage(GpImage*);
extern GpStatus WINAPI GdipGetImageWidth(GpImage*, UINT*);
extern GpStatus WINAPI GdipGetImageHeight(GpImage*, UINT*);
extern GpStatus WINAPI GdipSaveImageToFile(GpImage*, const WCHAR*, const CLSID*, const EncoderParameters_*);
extern GpStatus WINAPI GdipGetImageEncodersSize(UINT*, UINT*);
extern GpStatus WINAPI GdipGetImageEncoders(UINT, UINT, ImageCodecInfo_*);

#define RB_MAXOBJ 8192
#define RB_MAXKID 96
static void* g_rbpath[64];
typedef struct { uint32_t id, z; } rb_kid;
typedef struct {
    uint32_t id; int used, type, hasRect;
    int x, y, w, h; uint32_t color;
    int hasTex; uint32_t tex;
    float alpha;
    int nk; rb_kid kids[RB_MAXKID];
    uint32_t flags; int hasTf; float tf[6];
    int sprFW, sprFH; /* sprite sheet (spinner) frame size from attr sub 28; 0 = not a sheet */
} rb_obj;
typedef struct { int used; uint32_t id; BYTE* data; unsigned len, cap; GpBitmap* img; int dirty; unsigned iw, ih; } rb_tex;
static rb_obj g_obj[RB_MAXOBJ];
static rb_tex g_tex[512];
static CRITICAL_SECTION g_rbcs;
static int g_rbinit = 0;
static ULONG_PTR g_gdip = 0;
static GpBitmap* g_frame = NULL;
static volatile LONG g_frames = 0;
static char g_root[MAX_PATH];

static rb_obj* rb_get(uint32_t id) {
    unsigned h = (id * 2654435761u) % RB_MAXOBJ;
    for (unsigned i = 0; i < RB_MAXOBJ; i++) { rb_obj* o = &g_obj[(h + i) % RB_MAXOBJ]; if (o->used && o->id == id) return o; if (!o->used) { memset(o, 0, sizeof(*o)); o->used = 1; o->id = id; o->alpha = 1.0f; return o; } }
    return &g_obj[0];
}
static rb_tex* rb_tex_get(uint32_t id, int create) {
    for (int i = 0; i < 512; i++) if (g_tex[i].used && g_tex[i].id == id) return &g_tex[i];
    if (!create) return NULL;
    for (int i = 0; i < 512; i++) if (!g_tex[i].used) { memset(&g_tex[i], 0, sizeof(rb_tex)); g_tex[i].used = 1; g_tex[i].id = id; return &g_tex[i]; }
    return NULL;
}
static void rb_tex_append(rb_tex* t, const BYTE* p, unsigned n) {
    if (t->len + n > t->cap) { unsigned c = (t->len + n) * 2 + 64; t->data = (BYTE*)realloc(t->data, c); t->cap = c; }
    memcpy(t->data + t->len, p, n); t->len += n; t->dirty = 1;
}
static uint32_t rd32(const BYTE* b, unsigned o) { uint32_t v; memcpy(&v, b + o, 4); return v; }
static float rdf(const BYTE* b, unsigned o) { float v; memcpy(&v, b + o, 4); return v; }

static void rb_delkid(rb_obj* p, uint32_t c);
static void rb_addkid(rb_obj* p, uint32_t c, uint32_t z) {
    for (int i = 0; i < p->nk; i++) if (p->kids[i].id == c) { p->kids[i].z = z; return; }
    /* a visual has one parent: re-adding it elsewhere moves it (otherwise stale links keep e.g. the
       channel-info progress bar on screen after the banner is dismissed) */
    for (int i = 0; i < RB_MAXOBJ; i++) if (g_obj[i].used && &g_obj[i] != p) rb_delkid(&g_obj[i], c);
    if (p->nk < RB_MAXKID) { p->kids[p->nk].id = c; p->kids[p->nk].z = z; p->nk++; }
}
static void rb_delkid(rb_obj* p, uint32_t c) {
    for (int i = 0; i < p->nk; i++) if (p->kids[i].id == c) { memmove(&p->kids[i], &p->kids[i+1], sizeof(rb_kid) * (p->nk - i - 1)); p->nk--; return; }
}
static void rb_detach_all(uint32_t c) { for (int i = 0; i < RB_MAXOBJ; i++) if (g_obj[i].used) rb_delkid(&g_obj[i], c); }

static void rb_root_dir(char* out) { strcpy(out, g_log); char* q = strrchr(out, '\\'); if (q) q[1] = 0; }

typedef void GpBrush; typedef void GpFont; typedef void GpFontFamily; typedef void GpFontCollection;
extern GpStatus WINAPI GdipCreateSolidFill(DWORD, GpBrush**);
extern GpStatus WINAPI GdipDeleteBrush(GpBrush*);
extern GpStatus WINAPI GdipFillRectangleI(GpGraphics*, GpBrush*, INT, INT, INT, INT);
extern GpStatus WINAPI GdipDrawString(GpGraphics*, const WCHAR*, INT, const GpFont*, const void*, const void*, GpBrush*);
extern GpStatus WINAPI GdipStringFormatGetGenericTypographic(void**);
extern GpStatus WINAPI GdipMeasureString(GpGraphics*, const WCHAR*, INT, const GpFont*, const void*, const void*, void*, INT*, INT*);
extern GpStatus WINAPI GdipCreateFontFamilyFromName(const WCHAR*, GpFontCollection*, GpFontFamily**);
extern GpStatus WINAPI GdipCreateFont(GpFontFamily*, float, INT, INT, GpFont**);
extern GpStatus WINAPI GdipDeleteFont(GpFont*);
extern GpStatus WINAPI GdipDeleteFontFamily(GpFontFamily*);
extern GpStatus WINAPI GdipNewPrivateFontCollection(GpFontCollection**);
extern GpStatus WINAPI GdipPrivateAddFontFile(GpFontCollection*, const WCHAR*);
extern GpStatus WINAPI GdipGetFontCollectionFamilyList(GpFontCollection*, INT, GpFontFamily**, INT*);
extern GpStatus WINAPI GdipSetTextRenderingHint(GpGraphics*, INT);
extern GpStatus WINAPI GdipSetCompositingMode(GpGraphics*, INT);
typedef struct { float X, Y, Width, Height; } RectF_;
static uint32_t g_canvas_tex[64][2]; static int g_ncanvas = 0;
static struct { uint32_t id; float size; } g_fonts[64]; static int g_nfonts = 0;
static GpFontCollection* g_fontcoll = NULL; static GpFontFamily* g_family = NULL; static int g_fonttried = 0;
static void rb_font_init(void) {
    if (g_fonttried) return; g_fonttried = 1;
    char dir[MAX_PATH]; rb_root_dir(dir);
    char path[MAX_PATH]; WCHAR wp[MAX_PATH];
    sprintf(path, "%sdrive\\Hard Disk\\TV2ClientCE\\Content\\fonts\\OmnesATT2_Medium.ttf", dir);
    MultiByteToWideChar(CP_ACP, 0, path, -1, wp, MAX_PATH);
    if (GdipNewPrivateFontCollection(&g_fontcoll) == 0 && GdipPrivateAddFontFile(g_fontcoll, wp) == 0) {
        GpFontFamily* fams[4]; INT found = 0;
        if (GdipGetFontCollectionFamilyList(g_fontcoll, 4, fams, &found) == 0 && found > 0) g_family = fams[0];
    }
    if (!g_family) GdipCreateFontFamilyFromName(L"Segoe UI", NULL, &g_family);
    logf_("   RENDER font family ready=%d (private=%d)", g_family != NULL, g_fontcoll != NULL);
}
static float rb_fontsize(uint32_t id) { for (int i = 0; i < g_nfonts; i++) if (g_fonts[i].id == id) return g_fonts[i].size; return 20.0f; }
static rb_tex* rb_canvas_tex(uint32_t canvas) { for (int i = 0; i < g_ncanvas; i++) if (g_canvas_tex[i][0] == canvas) return rb_tex_get(g_canvas_tex[i][1], 1); return NULL; }
static unsigned rb_utf8(const BYTE* b, unsigned p, unsigned end, WCHAR* out, int maxc) {
    unsigned len = 0; int sh = 0;
    while (p < end) { BYTE x = b[p++]; len |= (unsigned)(x & 0x7f) << sh; if (!(x & 0x80)) break; sh += 7; }
    if (p + len > end) len = end - p;
    int n = MultiByteToWideChar(CP_UTF8, 0, (LPCCH)(b + p), (int)len, out, maxc - 1); if (n < 0) n = 0; out[n] = 0;
    return (unsigned)n;
}
static void rb_canvas_text(uint32_t canvas, uint32_t font, float x, float y, uint32_t color, const BYTE* b, unsigned sp, unsigned end) {
    rb_tex* t = rb_canvas_tex(canvas);
    WCHAR txt[1024]; rb_utf8(b, sp, end, txt, 1024);
    char u8[1024]; WideCharToMultiByte(CP_UTF8, 0, txt, -1, u8, sizeof(u8), NULL, NULL);
    if (!t || !t->img) { logf_("   RENDER text '%s' on canvas %u (no canvas texture)", u8, canvas); return; }
    rb_font_init();
    GpGraphics* g = NULL; GpFont* f = NULL; GpBrush* br = NULL;
    float sz = rb_fontsize(font);
    if (GdipGetImageGraphicsContext(t->img, &g) == 0) {
        GdipSetTextRenderingHint(g, 4);
        if (g_family) GdipCreateFont(g_family, sz, 0, 2 /*UnitPixel*/, &f);
        GdipCreateSolidFill(color ? color : 0xFFFFFFFF, &br);
        if (f && br) { uint32_t col2 = color; if ((col2 >> 24) == 0) col2 |= 0xFF000000; GdipDeleteBrush(br); br = NULL; GdipCreateSolidFill(col2, &br); void* sf = NULL; GdipStringFormatGetGenericTypographic(&sf); float use = sz; RectF_ bb = {0,0,0,0}; unsigned cw = t->iw; if (sf && cw > 0 && GdipMeasureString(g, txt, -1, f, &(RectF_){ 0, 0, 10000.0f, sz * 3.0f }, sf, &bb, NULL, NULL) == 0 && bb.Width + x > (float)cw && bb.Width > 0) { use = sz * ((float)cw - x) / bb.Width * 0.99f; GdipDeleteFont(f); f = NULL; GdipCreateFont(g_family, use, 0, 2, &f); logf_("   RENDER text shrink %.1f -> %.1f (measured %.0f, canvas %u)", sz, use, bb.Width, cw); } if (f) GdipDrawString(g, txt, -1, f, &(RectF_){ x, y - sz, 4000.0f, sz * 1.6f }, sf, br); }
        if (br) GdipDeleteBrush(br); if (f) GdipDeleteFont(f);
        GdipDeleteGraphics(g);
    }
    logf_("   RENDER text '%s' canvas %u -> tex %u at %.0f,%.0f size %.0f color %08x", u8, canvas, t->id, x, y, sz, color);
}
static void rb_canvas_fill(uint32_t canvas, const BYTE* b, unsigned p, unsigned size) {
    rb_tex* t = rb_canvas_tex(canvas);
    logf_("   RENDER canvas fill on %u size %u tex=%u", canvas, size, t ? t->id : 0);
}
static int rb_is_canvas_tex(uint32_t tex) { for (int i = 0; i < g_ncanvas; i++) if (g_canvas_tex[i][1] == tex) return 1; return 0; }
static void rb_decode(const BYTE* b, unsigned n, LONG batch) {
    unsigned o = 0; int cmds = 0, unknown = 0;
    while (o + 4 <= n) {
        uint32_t h = rd32(b, o); int op = h & 0xff, sub = h >> 8;
        if (op == 1) {
            if (o + 12 > n) break;
            uint32_t id = rd32(b, o + 4), ps = rd32(b, o + 8);
            rb_obj* ob = rb_get(id); ob->type = sub; if (sub == 8 && ps >= 8 && g_nfonts < 64) { g_fonts[g_nfonts].id = id; g_fonts[g_nfonts].size = rdf(b, o + 16); g_nfonts++; }
            if (sub == 7 && !rb_tex_get(id, 0)) rb_tex_get(id, 1);
            o += 12 + ps; cmds++; continue;
        }
        if (op == 2 || op == 5 || op == 11) {
            if (o + 8 > n) break;
            uint32_t id = rd32(b, o + 4);
            if (op == 2) { rb_obj* ob = rb_get(id); ob->used = 0; rb_detach_all(id); rb_tex* dt = rb_tex_get(id, 0); if (dt) { if (dt->img) GdipDisposeImage(dt->img); free(dt->data); memset(dt, 0, sizeof(*dt)); for (int ci = 0; ci < g_ncanvas; ci++) if (g_canvas_tex[ci][1] == id) g_canvas_tex[ci][1] = 0; } }
            if (op == 11) rb_get(id)->nk = 0; /* remove all children */
            o += 8; cmds++; continue;
        }
        if (op == 3) { if (o + 16 > n) break; rb_addkid(rb_get(rd32(b, o + 4)), rd32(b, o + 8), rd32(b, o + 12)); o += 16; cmds++; continue; }
        if (op == 4) { if (o + 12 > n) break; rb_delkid(rb_get(rd32(b, o + 4)), rd32(b, o + 8)); o += 12; cmds++; continue; }
        if (op == 7) {
            if (o + 12 > n) break;
            uint32_t id = rd32(b, o + 4); unsigned size = rd32(b, o + 8); unsigned p = o + 12;
            if (p + size > n) break;
            rb_obj* ob = rb_get(id);
            switch (sub) {
            case 18: ob->hasRect = 1; ob->x = (int)rd32(b, p); ob->y = (int)rd32(b, p + 4); ob->w = (int)rd32(b, p + 8); ob->h = (int)rd32(b, p + 12); ob->color = rd32(b, p + 16); break;
            case 17: ob->hasTex = 1; ob->tex = rd32(b, p); break;
            case 16: ob->alpha = rdf(b, p); break;
            case 21: ob->flags = rd32(b, p); break;
            case 28: if (size >= 20) { ob->sprFW = (int)rd32(b, p + 12); ob->sprFH = (int)rd32(b, p + 16); logf_("   RENDER spritesheet visual %u sheet %ux%u frame %dx%d", id, rd32(b, p + 4), rd32(b, p + 8), ob->sprFW, ob->sprFH); } break;
            case 20: {
                ob->hasTf = 0;
                for (unsigned q2 = p; q2 + 4 <= p + size; q2 += 4) {
                    rb_obj* t = rb_get(rd32(b, q2));
                    logf_("   RENDER visual %u uses transform %u (known=%d)", id, rd32(b, q2), t->hasTf);
                    if (t->hasTf == 2) { memcpy(ob->tf, t->tf, sizeof(float) * 6); ob->hasTf = 1; }
                }
                break; }
            case 33: {
                logf_("   RENDER transform %u field size %u", id, size);
                break; }
            case 81: {
                rb_tex* t = rb_tex_get(id, 1);
                int fw = (int)rd32(b, p + 8), fh = (int)rd32(b, p + 12);
                if (t && size >= 24) { if (fw || fh) t->len = 0; rb_tex_append(t, b + p + 24, size - 24); }
                break; }
            case 112: case 119: case 120: case 121: case 122: {
                uint32_t font = rd32(b, p); float tx = rdf(b, p + 4), ty = rdf(b, p + 8); uint32_t col = rd32(b, p + 16);
                unsigned sp = p + (sub == 112 ? 24 : sub == 119 ? 28 : sub == 120 ? 28 : sub == 121 ? 32 : 40);
                rb_canvas_text(id, font, tx, ty, col, b, sp, p + size);
                break; }
            case 113: rb_canvas_fill(id, b, p, size); break;
            case 118: {
                uint32_t tex = rd32(b, p); int cw = (int)rd32(b, p + 4), ch = (int)rd32(b, p + 8);
                int found = 0; for (int i = 0; i < g_ncanvas; i++) if (g_canvas_tex[i][0] == id) { g_canvas_tex[i][1] = tex; found = 1; }
                if (!found && g_ncanvas < 64) { g_canvas_tex[g_ncanvas][0] = id; g_canvas_tex[g_ncanvas][1] = tex; g_ncanvas++; }
                rb_tex* t = rb_tex_get(tex, 1);
                if (t && cw > 0 && ch > 0) { if (t->img) GdipDisposeImage(t->img); t->img = NULL; GdipCreateBitmapFromScan0(cw, ch, 0, 0x26200A, NULL, &t->img); t->iw = cw; t->ih = ch; t->dirty = 0; t->len = 0;
                    GpGraphics* cg = NULL; if (t->img && GdipGetImageGraphicsContext(t->img, &cg) == 0) { GdipGraphicsClear(cg, 0x00000000); GdipDeleteGraphics(cg); } }
                logf_("   RENDER canvas %u new texture %u %dx%d created=%d", id, tex, cw, ch, t && t->img);
                break; }
            case 64: case 80: { unsigned q = p; unsigned len = 0; int sh = 0; while (q < p + size) { BYTE x = b[q++]; len |= (unsigned)(x & 0x7f) << sh; if (!(x & 0x80)) break; sh += 7; } char url[300]; unsigned cl = len < 299 ? len : 299; memcpy(url, b + q, cl); url[cl] = 0; logf_("   RENDER %s id %u url %s", sub == 64 ? "fontfile" : "texture url", id, url); break; }
            default: if (sub != 81) logf_("   RENDER unhandled attr sub=%d id=%u size=%u", sub, id, size); break;
            }
            o = p + ((size + 3) & ~3u); cmds++; continue;
        }
        logf_("   RENDER unknown op=%d sub=%d at %u", op, sub, o); unknown++; break;
    }
    logf_("   RENDER batch %ld decoded cmds=%d unknown=%d end=%u of %u", batch, cmds, unknown, o, n);
}

static void rb_load_tex(rb_tex* t) {
    if (!t->dirty) return;
    t->dirty = 0;
    if (t->img) { GdipDisposeImage(t->img); t->img = NULL; }
    unsigned len = t->len;
    while (len > 0 && t->data[len - 1] == 0) len--;
    if (len < 4) return;
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, len);
    void* p = GlobalLock(hg); memcpy(p, t->data, len); GlobalUnlock(hg);
    IStream* st = NULL;
    if (CreateStreamOnHGlobal(hg, TRUE, &st) == S_OK) {
        GpBitmap* img = NULL;
        if (GdipCreateBitmapFromStream(st, &img) == 0) { t->img = img; GdipGetImageWidth(img, &t->iw); GdipGetImageHeight(img, &t->ih); }
        st->lpVtbl->Release(st);
    }
    logf_("   RENDER texture %u loaded=%d %ux%u bytes=%u", t->id, t->img != NULL, t->iw, t->ih, len);
}

static int rb_depth_guard = 0;
extern GpStatus WINAPI GdipSetWorldTransform(GpGraphics*, const void*);
extern GpStatus WINAPI GdipGetWorldTransform(GpGraphics*, void*);
extern GpStatus WINAPI GdipCreateImageAttributes(void**);
extern GpStatus WINAPI GdipSetImageAttributesColorMatrix(void*, INT, BOOL, const float*, const float*, INT);
extern GpStatus WINAPI GdipDisposeImageAttributes(void*);
extern GpStatus WINAPI GdipDrawImageRectRect(GpGraphics*, GpImage*, float, float, float, float, float, float, float, float, INT, const void*, void*, void*);
typedef struct { float m[6]; } MX_;
static void mx_mul(MX_* r, const MX_* a, const MX_* b) { MX_ t; t.m[0]=a->m[0]*b->m[0]+a->m[1]*b->m[2]; t.m[1]=a->m[0]*b->m[1]+a->m[1]*b->m[3]; t.m[2]=a->m[2]*b->m[0]+a->m[3]*b->m[2]; t.m[3]=a->m[2]*b->m[1]+a->m[3]*b->m[3]; t.m[4]=a->m[4]*b->m[0]+a->m[5]*b->m[2]+b->m[4]; t.m[5]=a->m[4]*b->m[1]+a->m[5]*b->m[3]+b->m[5]; *r = t; }
static void rb_blit(GpGraphics* g, GpImage* img, float dx, float dy, float dw, float dh, float sx, float sy, float sw, float sh, float alpha) {
    if (alpha >= 0.999f) { GdipDrawImageRectRect(g, img, dx, dy, dw, dh, sx, sy, sw, sh, 2, NULL, NULL, NULL); return; }
    if (alpha <= 0.001f) return;
    void* ia = NULL;
    float cm[5][5] = { {1,0,0,0,0},{0,1,0,0,0},{0,0,1,0,0},{0,0,0,0,0},{0,0,0,0,1} };
    cm[3][3] = alpha;
    if (GdipCreateImageAttributes(&ia) == 0) {
        GdipSetImageAttributesColorMatrix(ia, 0, TRUE, &cm[0][0], NULL, 0);
        GdipDrawImageRectRect(g, img, dx, dy, dw, dh, sx, sy, sw, sh, 2, ia, NULL, NULL);
        GdipDisposeImageAttributes(ia);
    }
}
static int g_anim_seen = 0;
static void rb_draw(GpGraphics* g, rb_obj* o, int depth, float palpha) {
    if (!o || depth > 40) return;
    for (int pi = 0; pi < depth && pi < 64; pi++) if (g_rbpath[pi] == o) { static LONG cyc; if (InterlockedIncrement(&cyc) < 20) logf_("   RENDER cycle skipped obj %u at depth %d", o->id, depth); return; }
    if (depth < 64) g_rbpath[depth] = o;
    float alpha = palpha * o->alpha;
    if (alpha <= 0.001f) return;
    MX_ saved; int pushed = 0;
    if (o->hasTf) {
        MX_ local; memcpy(local.m, o->tf, sizeof(local.m));
        GdipGetWorldTransform(g, &saved);
        MX_ cur = saved, nw; mx_mul(&nw, &local, &cur);
        GdipSetWorldTransform(g, &nw);
        pushed = 1;
    }
    if (o->hasRect && o->w > 0 && o->h > 0) {
        if (o->hasTex && ((o->color >> 24) != 0 || !o->hasRect)) {
            rb_tex* t = rb_tex_get(o->tex, 0);
            if (t) {
                rb_load_tex(t);
                if (t->img) {
                    int sw = t->iw, sh = t->ih, sx = 0, sy = 0;
                    if (t->ih > 0 && t->iw >= t->ih * 4 && t->iw % t->ih == 0) { sw = t->ih; }  /* sprite strip (spinner): first frame */
                    if (o->sprFW > 0 && o->sprFH > 0 && (int)t->iw >= o->sprFW && (int)t->ih >= o->sprFH) {
                        /* sprite sheet: the client never sends frame updates, the engine animates it on a timer */
                        int cols = (int)t->iw / o->sprFW, rows = (int)t->ih / o->sprFH; int nf = cols * rows;
                        if (nf > 1) {
                            int fi = (int)((GetTickCount() / 80) % (DWORD)nf); /* ~12.5 fps */
                            sx = (fi % cols) * o->sprFW; sy = (fi / cols) * o->sprFH; sw = o->sprFW; sh = o->sprFH;
                            g_anim_seen = 1;
                        }
                    }
                    rb_blit(g, t->img, (float)o->x, (float)o->y, (float)o->w, (float)o->h, (float)sx, (float)sy, (float)sw, (float)sh, alpha);
                    if (g_rblog) logf_("   RENDER draw tex %u at %d,%d %dx%d", t->id, o->x, o->y, o->w, o->h);
                }
            }
        } else if ((o->color >> 24) != 0) {
            /* solid fill via GDI+ solid brush: use a 1x1 bitmap of the color */
            static GpBitmap* solid = NULL; static DWORD solidColor = 0;
            DWORD c = o->color;
            if (!solid || solidColor != c) {
                if (solid) GdipDisposeImage(solid);
                static DWORD px; px = c;
                GdipCreateBitmapFromScan0(1, 1, 4, 0x26200A, (BYTE*)&px, &solid); solidColor = c;
            }
            if (solid) { rb_blit(g, solid, (float)o->x, (float)o->y, (float)o->w, (float)o->h, 0, 0, 1, 1, alpha * ((c >> 24) / 255.0f)); if (g_rblog) logf_("   RENDER fill %08x at %d,%d %dx%d", c, o->x, o->y, o->w, o->h); }
        }
    }
    int idx[RB_MAXKID]; for (int i = 0; i < o->nk; i++) idx[i] = i;
    for (int i = 1; i < o->nk; i++) { int k = idx[i], j = i - 1; while (j >= 0 && o->kids[idx[j]].z > o->kids[k].z) { idx[j+1] = idx[j]; j--; } idx[j+1] = k; }
    for (int i = 0; i < o->nk; i++) rb_draw(g, rb_get(o->kids[idx[i]].id), depth + 1, alpha);
    if (pushed) GdipSetWorldTransform(g, &saved);
}

static HWND g_rbview = NULL; static HWND g_rbclient = NULL;
static BOOL CALLBACK rb_find_wnd(HWND h, LPARAM lp) {
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId()) { char t[64]; GetWindowTextA(h, t, 64); if (strcmp(t, "Mediaroom Desktop") == 0) { HWND c = FindWindowExA(h, NULL, NULL, "MediaroomCanvas"); g_rbview = c ? c : h; } else if (strcmp(t, "TV2Client") == 0 && g_rbclient == NULL) { g_rbclient = h; } }
    return TRUE;
}
static void rb_present_window(void); static void mr_publish(void);
static void rb_present(void) { mr_publish(); if (mr_compositor_alive()) return; rb_present_window(); }
static void rb_present_window(void) {
    HWND w = NULL; g_rbview = NULL; g_rbclient = NULL; EnumWindows(rb_find_wnd, (LPARAM)&w); w = g_rbview ? g_rbview : g_rbclient; { static int lg; if (lg < 6) { lg++; RECT rr; GetClientRect(w, &rr); logf_("   RENDER present target=%p view=%p client=%p size=%ldx%ld", w, g_rbview, g_rbclient, rr.right, rr.bottom); } }
    if (!w || !g_frame) return;
    RECT rc; GetClientRect(w, &rc);
    HDC dc = GetDC(w);
    GpGraphics* g = NULL;
    if (GdipCreateFromHDC(dc, &g) == 0) {
        GdipSetInterpolationMode(g, 7);
        GdipDrawImageRectRectI(g, g_frame, 0, 0, rc.right, rc.bottom, 0, 0, 1280, 720, 2, NULL, NULL, NULL);
        GdipDeleteGraphics(g);
    }
    ReleaseDC(w, dc);
}
static int g_anim_active = 0; static void rb_redraw(void);
static DWORD WINAPI rb_present_thread(LPVOID p) { for (;;) { Sleep(g_anim_active ? 80 : (mr_compositor_alive() ? 1000 : 250)); EnterCriticalSection(&g_rbcs); if (g_anim_active) rb_redraw(); else rb_present(); LeaveCriticalSection(&g_rbcs); } return 0; }

static int rb_png_clsid(CLSID* c) {
    UINT n = 0, sz = 0; GdipGetImageEncodersSize(&n, &sz); if (!sz) return 0;
    ImageCodecInfo_* info = (ImageCodecInfo_*)malloc(sz); GdipGetImageEncoders(n, sz, info);
    int ok = 0; for (UINT i = 0; i < n; i++) if (wcscmp(info[i].MimeType, L"image/png") == 0) { *c = info[i].Clsid; ok = 1; break; }
    free(info); return ok;
}
static void rb_save(LONG frame) {
    char dir[MAX_PATH]; rb_root_dir(dir);
    char path[MAX_PATH]; WCHAR wp[MAX_PATH]; CLSID c;
    if (!rb_png_clsid(&c)) return;
    sprintf(path, "%srendered-frame.png", dir); MultiByteToWideChar(CP_ACP, 0, path, -1, wp, MAX_PATH);
    GdipSaveImageToFile(g_frame, wp, &c, NULL);
    char sub[MAX_PATH]; sprintf(sub, "%sframes", dir); CreateDirectoryA(sub, NULL);
    sprintf(path, "%sframes\\frame-%02ld.png", dir, frame); MultiByteToWideChar(CP_ACP, 0, path, -1, wp, MAX_PATH);
    GdipSaveImageToFile(g_frame, wp, &c, NULL);
}

static void rb_init(void) {
    if (g_rbinit) return;
    InitializeCriticalSection(&g_rbcs);
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    GdiplusStartupInput_ si; memset(&si, 0, sizeof(si)); si.GdiplusVersion = 1;
    GdiplusStartup(&g_gdip, &si, NULL);
    g_rbinit = 1;
    CreateThread(NULL, 0, rb_present_thread, NULL, 0, NULL);
}
/* re-render the current scene (no new batch) so timer-driven sprite sheets advance */
static void rb_redraw(void) {
    if (!g_rbinit) return;
    g_anim_seen = 0;
    if (!g_frame) GdipCreateBitmapFromScan0(1280, 720, 0, 0x26200A, NULL, &g_frame); /* reuse: no alloc/free per tick */
    GpGraphics* g = NULL;
    if (g_frame && GdipGetImageGraphicsContext(g_frame, &g) == 0) {
        GdipGraphicsClear(g, 0x00000000);
        rb_draw(g, rb_get(1), 0, 1.0f);
        GdipDeleteGraphics(g);
    }
    g_anim_active = g_anim_seen;
    rb_present();
}

static void rb_endbatch(uint64_t a, uint64_t b, LONG batch) {
    rb_init();
    EnterCriticalSection(&g_rbcs);
    g_anim_seen = 0;
    if (a && b < 8000000) rb_decode((const BYTE*)a, (unsigned)b, batch);
    if (g_frame) GdipDisposeImage(g_frame);
    g_frame = NULL;
    GdipCreateBitmapFromScan0(1280, 720, 0, 0x26200A, NULL, &g_frame);
    GpGraphics* g = NULL;
    if (g_frame && GdipGetImageGraphicsContext(g_frame, &g) == 0) {
        GdipGraphicsClear(g, 0x00000000);
        rb_draw(g, rb_get(1), 0, 1.0f);
        GdipDeleteGraphics(g);
    }
    LONG f = InterlockedIncrement(&g_frames);
    if (g_saveframes) rb_save(f);
    g_anim_active = g_anim_seen;
    rb_present();
    if (g_rblog) logf_("   RENDER frame %ld", f);
    LeaveCriticalSection(&g_rbcs);
}


/* ---- desktop video bridge: publish the UI layer (with alpha) to shared memory for MrDesktopLauncher ---- */
typedef struct { UINT Width; UINT Height; INT Stride; INT PixelFormat; void* Scan0; UINT_PTR Reserved; } MRBD;
extern GpStatus WINAPI GdipBitmapLockBits(GpBitmap*, const void*, UINT, INT, MRBD*);
extern GpStatus WINAPI GdipBitmapUnlockBits(GpBitmap*, MRBD*);

typedef struct { volatile LONG seq; LONG w; LONG h; volatile LONG tuneSeq; volatile LONG aliveTick; char tune[1024]; char cmd[256]; BYTE px[1280*720*4]; } MrShare;
static MrShare* g_share = NULL;
static void mr_share_init(void) {
    if (g_share) return;
    HANDLE m = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(MrShare), "Local\\MrUiFrame");
    if (m) g_share = (MrShare*)MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(MrShare));
}
static int mr_compositor_alive(void) {
    if (!g_share || !g_share->aliveTick) return 0;
    DWORD now = GetTickCount(); DWORD t = (DWORD)g_share->aliveTick;
    return (now - t) < 3000;
}
static void mr_publish(void) {
    mr_share_init();
    if (!g_share || !g_frame) return;
    MRBD bd; memset(&bd, 0, sizeof(bd));
    RECT rc = { 0, 0, 1280, 720 };
    if (GdipBitmapLockBits(g_frame, &rc, 1, 0x26200A, &bd) == 0) {
        InterlockedIncrement(&g_share->seq);
        for (int y = 0; y < 720; y++) memcpy(g_share->px + y * 1280 * 4, (BYTE*)bd.Scan0 + y * bd.Stride, 1280 * 4);
        g_share->w = 1280; g_share->h = 720;
        GdipBitmapUnlockBits(g_frame, &bd);
        InterlockedIncrement(&g_share->seq);
    }
}
static int mr_readable(const void* p) { if (!p || (uintptr_t)p < 0x10000) return 0; MEMORY_BASIC_INFORMATION mbi; if (!VirtualQuery(p, &mbi, sizeof(mbi))) return 0; if (mbi.State != MEM_COMMIT) return 0; return !(mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)); }
static void mr_logstr(const char* tag, uint64_t a, uint64_t b) {
    char sa[300] = "", sb[300] = "";
    if (mr_readable((void*)(uintptr_t)a)) { const char* p = (const char*)(uintptr_t)a; int i = 0; for (; i < 299 && p[i] && p[i] >= 9; i++) sa[i] = p[i]; sa[i] = 0; }
    if (b && mr_readable((void*)(uintptr_t)b)) { const char* p = (const char*)(uintptr_t)b; int i = 0; for (; i < 299 && p[i] && p[i] >= 9; i++) sb[i] = p[i]; sb[i] = 0; }
    logf_("   %s cmd='%s' arg='%s'", tag, sa, sb);
    int isTune = strcmp(tag, "TUNE") == 0 || strcmp(tag, "TUNEREFRESH") == 0;
    const char* url = isTune ? sa : (strstr(sb, "://") ? sb : (strstr(sa, "://") ? sa : NULL));
    if (url && strstr(url, "://")) { mr_share_init(); if (g_share) { strncpy(g_share->tune, url, 1023); g_share->tune[1023] = 0; InterlockedIncrement(&g_share->tuneSeq); } }
    if (!isTune && sa[0]) { mr_share_init(); if (g_share) { strncpy(g_share->cmd, sa, 200); strncat(g_share->cmd, "|", 2); strncat(g_share->cmd, sb, 50); } }
}
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID v) {
    if (r == DLL_PROCESS_ATTACH) { init_log(h, "tv2engine-calls.log"); g_rblog = getenv("MR_RENDER_LOG") != NULL; g_saveframes = getenv("MR_SAVE_FRAMES") != NULL; logf_("=== stand-in TV2Engine.dll loaded (pid %lu) ===", GetCurrentProcessId()); }
    return TRUE;
}

/* ---- iteration 2 specializations (desktop stand-ins, NOT real crypto) ---- */
__declspec(dllexport) uint32_t TV2SecureCore_GetNonAVModulusLengthInBytes(uint32_t* p) {
    LONG s = InterlockedIncrement(&g_seq); if (p) *p = 128;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_GetNonAVModulusLengthInBytes -> 128 (stand-in)", s); return 0;
}
__declspec(dllexport) uint32_t TV2SecureCore_GetDeviceId(uint8_t* buf, uint32_t* len) {
    LONG s = InterlockedIncrement(&g_seq);
    const char* id = "00000000-0000-0000-0000-00000000D35C";
    uint32_t n = (uint32_t)strlen(id) + 1;
    if (buf && len && *len >= n) { memcpy(buf, id, n); *len = n; }
    logf_("#%ld TV2Engine.dll!TV2SecureCore_GetDeviceId -> stand-in id", s); return 0;
}
__declspec(dllexport) uint32_t TV2SecureCore_CreateMessageSignature_old_unused(uint8_t* msg, uint32_t msglen, uint8_t* sig, uint32_t* siglen, uint32_t hash, uint32_t scheme) {
    LONG s = InterlockedIncrement(&g_seq);
    if (sig && siglen && *siglen >= 128) { memset(sig, 0x5A, 128); *siglen = 128; }
    logf_("#%ld TV2Engine.dll!TV2SecureCore_CreateMessageSignature msglen=%lu -> stand-in 128-byte sig", s, (unsigned long)msglen); return 0;
}
__declspec(dllexport) uint32_t TV2SecureCore_GetRandomNumber(uint8_t* buf, uint32_t len) {
    LONG s = InterlockedIncrement(&g_seq);
    for (uint32_t i = 0; buf && i < len; i++) buf[i] = (uint8_t)(rand() & 0xff);
    logf_("#%ld TV2Engine.dll!TV2SecureCore_GetRandomNumber len=%lu -> filled", s, (unsigned long)len); return 0;
}
static LONG g_hashnext = 0;



#include <bcrypt.h>
typedef struct { BCRYPT_ALG_HANDLE alg; BCRYPT_HASH_HANDLE h; DWORD len; } hashobj;
__declspec(dllexport) uint32_t TV2SecureCore_CreateHashObject(uint32_t type, void** out) {
    LONG s = InterlockedIncrement(&g_seq); hashobj* o = (hashobj*)calloc(1, sizeof(hashobj));
    LPCWSTR alg = type == 1 ? BCRYPT_SHA256_ALGORITHM : BCRYPT_SHA1_ALGORITHM;
    if (!o || BCryptOpenAlgorithmProvider(&o->alg, alg, NULL, 0) != 0) { logf_("#%ld TV2Engine.dll!TV2SecureCore_CreateHashObject type=%lu FAILED", s, (unsigned long)type); return 1; }
    DWORD cb = 0; BCryptGetProperty(o->alg, BCRYPT_HASH_LENGTH, (PUCHAR)&o->len, sizeof(DWORD), &cb, 0);
    BCryptCreateHash(o->alg, &o->h, NULL, 0, NULL, 0, 0);
    if (out) *out = o;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_CreateHashObject type=%lu -> real %s", s, (unsigned long)type, type == 1 ? "SHA256" : "SHA1"); return 0;
}
__declspec(dllexport) uint32_t TV2SecureCore_HashData(void* h, uint8_t* data, uint32_t off, uint32_t len) {
    LONG s = InterlockedIncrement(&g_seq); hashobj* o = (hashobj*)h;
    if (o && data) BCryptHashData(o->h, data + off, len, 0);
    logf_("#%ld TV2Engine.dll!TV2SecureCore_HashData off=%lu len=%lu", s, (unsigned long)off, (unsigned long)len); return 0;
}
__declspec(dllexport) uint32_t TV2SecureCore_FinishHash(void* h, uint8_t* out, uint32_t* len) {
    LONG s = InterlockedIncrement(&g_seq); hashobj* o = (hashobj*)h;
    if (!len) return 1;
    if (!out) { *len = o ? o->len : 20; logf_("#%ld TV2Engine.dll!TV2SecureCore_FinishHash query -> %lu", s, (unsigned long)*len); return 0; }
    if (o) BCryptFinishHash(o->h, out, *len < o->len ? *len : o->len, 0);
    logf_("#%ld TV2Engine.dll!TV2SecureCore_FinishHash -> real digest (%lu bytes)", s, (unsigned long)*len); return 0;
}
__declspec(dllexport) uint32_t TV2SecureCore_DestroyHashObject(void* h) {
    LONG s = InterlockedIncrement(&g_seq); hashobj* o = (hashobj*)h;
    if (o) { if (o->h) BCryptDestroyHash(o->h); if (o->alg) BCryptCloseAlgorithmProvider(o->alg, 0); free(o); }
    logf_("#%ld TV2Engine.dll!TV2SecureCore_DestroyHashObject", s); return 0;
}
__declspec(dllexport) uint32_t TV2SecureCore_GetNonAVCert_old_unused(uint8_t* buf, uint32_t* len) {
    LONG s = InterlockedIncrement(&g_seq);
    if (!buf) { if (len) *len = 256; logf_("#%ld TV2Engine.dll!TV2SecureCore_GetNonAVCert size query -> 256, BufferTooSmall", s); return 11; }
    if (len) { memset(buf, 0, *len); }
    logf_("#%ld TV2Engine.dll!TV2SecureCore_GetNonAVCert -> stand-in zero cert", s); return 0;
}
__declspec(dllexport) uint32_t TV2SecureCore_GetAVCert(uint8_t* buf, uint32_t* len) {
    LONG s = InterlockedIncrement(&g_seq);
    if (!buf) { if (len) *len = 256; logf_("#%ld TV2Engine.dll!TV2SecureCore_GetAVCert size query -> 256, BufferTooSmall", s); return 11; }
    if (len) { memset(buf, 0, *len); }
    logf_("#%ld TV2Engine.dll!TV2SecureCore_GetAVCert -> stand-in zero cert", s); return 0;
}




/* ---- local test-keypair auth crypto (experiment only) ----
   Key files live in auth\ under the experiment root (MR_AUTH_DIR overrides):
   client_priv.blob / client_pub.blob / server_pub.blob (BCrypt RSA blobs), client.cert ("MRPK"+modulus+exp). */
static char g_authdir[MAX_PATH];
static BCRYPT_ALG_HANDLE g_rsa = NULL;
static BCRYPT_KEY_HANDLE g_clientpriv = NULL, g_clientpub = NULL;
static void authdir_init(void) {
    if (g_authdir[0]) return;
    const char* e = getenv("MR_AUTH_DIR");
    if (e) { strncpy(g_authdir, e, MAX_PATH - 1); return; }
    GetModuleFileNameA(NULL, g_authdir, MAX_PATH);
    char* s = strrchr(g_authdir, '\\'); if (s) *s = 0;
    strncat(g_authdir, "\\auth", MAX_PATH - strlen(g_authdir) - 1);
}
static uint8_t* readfile_(const char* name, DWORD* len) {
    char p[MAX_PATH]; authdir_init(); snprintf(p, MAX_PATH, "%s\\%s", g_authdir, name);
    FILE* f = fopen(p, "rb"); if (!f) return NULL;
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t* b = (uint8_t*)malloc(n); if (fread(b, 1, n, f) != (size_t)n) { fclose(f); free(b); return NULL; }
    fclose(f); *len = (DWORD)n; return b;
}
static BCRYPT_KEY_HANDLE loadkey_(const char* name, LPCWSTR type) {
    DWORD n = 0; uint8_t* b = readfile_(name, &n); if (!b) return NULL;
    if (!g_rsa) BCryptOpenAlgorithmProvider(&g_rsa, BCRYPT_RSA_ALGORITHM, NULL, 0);
    BCRYPT_KEY_HANDLE k = NULL;
    NTSTATUS st = BCryptImportKeyPair(g_rsa, NULL, type, &k, b, n, 0);
    free(b); return st == 0 ? k : NULL;
}
static void sha1_(const uint8_t* m, uint32_t n, uint8_t out[20]) {
    BCRYPT_ALG_HANDLE a = NULL;
    BCRYPT_HASH_HANDLE h = NULL;
    BCryptOpenAlgorithmProvider(&a, BCRYPT_SHA1_ALGORITHM, NULL, 0);
    BCryptCreateHash(a, &h, NULL, 0, NULL, 0, 0);
    BCryptHashData(h, (PUCHAR)m, n, 0);
    BCryptFinishHash(h, out, 20, 0);
    if (h) BCryptDestroyHash(h);
    if (a) BCryptCloseAlgorithmProvider(a, 0);
}
static int aes_ecb_block(const uint8_t* key, uint32_t klen, const uint8_t in[16], uint8_t out[16]) {
    BCRYPT_ALG_HANDLE a; BCRYPT_KEY_HANDLE k; DWORD cb = 0;
    if (BCryptOpenAlgorithmProvider(&a, BCRYPT_AES_ALGORITHM, NULL, 0) != 0) return 0;
    BCryptSetProperty(a, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_ECB, sizeof(BCRYPT_CHAIN_MODE_ECB), 0);
    if (BCryptGenerateSymmetricKey(a, &k, NULL, 0, (PUCHAR)key, klen, 0) != 0) { BCryptCloseAlgorithmProvider(a, 0); return 0; }
    int ok = BCryptEncrypt(k, (PUCHAR)in, 16, NULL, NULL, 0, out, 16, &cb, 0) == 0;
    BCryptDestroyKey(k); BCryptCloseAlgorithmProvider(a, 0); return ok;
}
static void cmac_shift(uint8_t b[16]) {
    int carry = b[0] >> 7;
    for (int i = 0; i < 15; i++) b[i] = (uint8_t)((b[i] << 1) | (b[i + 1] >> 7));
    b[15] = (uint8_t)(b[15] << 1);
    if (carry) b[15] ^= 0x87;
}
/* AES-CMAC (OMAC1) */
static int cmac_(const uint8_t* key, uint32_t klen, const uint8_t* m, uint32_t n, uint8_t out[16]) {
    uint8_t L[16] = {0}, K1[16], K2[16], X[16] = {0}, Y[16];
    if (!aes_ecb_block(key, klen, L, L)) return 0;
    memcpy(K1, L, 16); cmac_shift(K1); memcpy(K2, K1, 16); cmac_shift(K2);
    uint32_t blocks = (n + 15) / 16; int complete = (n != 0) && (n % 16 == 0);
    if (blocks == 0) { blocks = 1; complete = 0; }
    for (uint32_t i = 0; i < blocks - 1; i++) {
        for (int j = 0; j < 16; j++) Y[j] = X[j] ^ m[i * 16 + j];
        aes_ecb_block(key, klen, Y, X);
    }
    uint8_t last[16]; uint32_t off = (blocks - 1) * 16;
    if (complete) { for (int j = 0; j < 16; j++) last[j] = m[off + j] ^ K1[j]; }
    else { uint32_t rem = n - off; memset(last, 0, 16); if (rem) memcpy(last, m + off, rem); last[rem] = 0x80; for (int j = 0; j < 16; j++) last[j] ^= K2[j]; }
    for (int j = 0; j < 16; j++) Y[j] = X[j] ^ last[j];
    aes_ecb_block(key, klen, Y, out); return 1;
}
static int aes_cbc_(int enc, const uint8_t* key, uint32_t klen, const uint8_t* iv, uint32_t ivlen, const uint8_t* in, uint32_t n, uint8_t* out) {
    BCRYPT_ALG_HANDLE a; BCRYPT_KEY_HANDLE k; DWORD cb = 0; uint8_t ivc[16] = {0};
    if (iv && ivlen) memcpy(ivc, iv, ivlen < 16 ? ivlen : 16);
    if (BCryptOpenAlgorithmProvider(&a, BCRYPT_AES_ALGORITHM, NULL, 0) != 0) return 0;
    BCryptSetProperty(a, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_CBC, sizeof(BCRYPT_CHAIN_MODE_CBC), 0);
    if (BCryptGenerateSymmetricKey(a, &k, NULL, 0, (PUCHAR)key, klen, 0) != 0) { BCryptCloseAlgorithmProvider(a, 0); return 0; }
    NTSTATUS st = enc ? BCryptEncrypt(k, (PUCHAR)in, n, NULL, ivc, 16, out, n, &cb, 0) : BCryptDecrypt(k, (PUCHAR)in, n, NULL, ivc, 16, out, n, &cb, 0);
    BCryptDestroyKey(k); BCryptCloseAlgorithmProvider(a, 0); return st == 0;
}

__declspec(dllexport) uint32_t TV2SecureCore_GetNonAVCert(uint8_t* buf, uint32_t* len) {
    LONG s = InterlockedIncrement(&g_seq); DWORD n = 0; uint8_t* c = readfile_("client_serialized.cert", &n); if (!c) c = readfile_("client.cert", &n);
    if (!c) { if (!buf) { if (len) *len = 256; return 11; } if (len) memset(buf, 0, *len); logf_("#%ld TV2Engine.dll!TV2SecureCore_GetNonAVCert -> stand-in zero cert (no auth\\client.cert)", s); return 0; }
    uint32_t rc;
    if (!buf || !len || *len < n) { if (len) *len = n; rc = 11; logf_("#%ld TV2Engine.dll!TV2SecureCore_GetNonAVCert size query -> %lu, BufferTooSmall", s, (unsigned long)n); }
    else { memcpy(buf, c, n); *len = n; rc = 0; logf_("#%ld TV2Engine.dll!TV2SecureCore_GetNonAVCert -> local test client cert (%lu bytes)", s, (unsigned long)n); }
    free(c); return rc;
}
__declspec(dllexport) uint32_t TV2SecureCore_CreateMessageSignature(uint8_t* msg, uint32_t msglen, uint8_t* sig, uint32_t* siglen, uint32_t hash, uint32_t scheme) {
    LONG s = InterlockedIncrement(&g_seq);
    if (!g_clientpriv) g_clientpriv = loadkey_("client_priv.blob", BCRYPT_RSAPRIVATE_BLOB);
    if (!g_clientpriv) { if (sig && siglen && *siglen >= 128) { memset(sig, 0x5A, 128); *siglen = 128; } logf_("#%ld TV2Engine.dll!TV2SecureCore_CreateMessageSignature -> stand-in (no client key)", s); return 0; }
    uint8_t h[20]; sha1_(msg, msglen, h);
    BCRYPT_PKCS1_PADDING_INFO pi; pi.pszAlgId = BCRYPT_SHA1_ALGORITHM; DWORD cb = 0;
    if (!sig) { if (siglen) *siglen = 128; return 0; }
    NTSTATUS st = BCryptSignHash(g_clientpriv, &pi, h, 20, sig, *siglen, &cb, BCRYPT_PAD_PKCS1);
    if (st == 0 && siglen) *siglen = cb;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_CreateMessageSignature msglen=%lu -> local RSA-SHA1 sig status=0x%lx len=%lu", s, (unsigned long)msglen, (unsigned long)st, (unsigned long)cb);
    return st == 0 ? 0 : 1;
}
__declspec(dllexport) uint32_t TV2SecureCore_LoadPublicKey(uint8_t* cert, uint32_t certlen, uint8_t* chain, uint32_t chainlen, void** out) {
    LONG s = InterlockedIncrement(&g_seq);
    if (!cert || certlen < 135 || memcmp(cert, "MRPK", 4) != 0) {
        /* server message v1 path passes cert=NULL: use local test server public key */
        BCRYPT_KEY_HANDLE k = (cert == NULL) ? loadkey_("server_pub.blob", BCRYPT_RSAPUBLIC_BLOB) : NULL;
        if (out) *out = k;
        logf_("#%ld TV2Engine.dll!TV2SecureCore_LoadPublicKey certlen=%lu chainlen=%lu -> %s", s, (unsigned long)certlen, (unsigned long)chainlen, k ? "local server key (null cert)" : "FAILED to load peer certificate");
        return k ? 0 : 1;
    }
    if (!g_rsa) BCryptOpenAlgorithmProvider(&g_rsa, BCRYPT_RSA_ALGORITHM, NULL, 0);
    uint8_t blob[24 + 3 + 128];
    uint32_t hdr[6] = { 0x31415352, 1024, 3, 128, 0, 0 }; memcpy(blob, hdr, 24);
    memcpy(blob + 24, cert + 132, 3); memcpy(blob + 27, cert + 4, 128);
    BCRYPT_KEY_HANDLE k = NULL; NTSTATUS st = BCryptImportKeyPair(g_rsa, NULL, BCRYPT_RSAPUBLIC_BLOB, &k, blob, sizeof(blob), 0);
    if (out) *out = st == 0 ? k : NULL;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_LoadPublicKey certlen=%lu chainlen=%lu -> %s", s, (unsigned long)certlen, (unsigned long)chainlen, st == 0 ? "loaded local test peer key" : "import failed");
    return st == 0 ? 0 : 1;
}
__declspec(dllexport) uint32_t TV2SecureCore_LoadPublicKeyWithoutChainBlob(uint8_t* cert, uint32_t certlen, void** out) {
    return TV2SecureCore_LoadPublicKey(cert, certlen, NULL, 0, out);
}
__declspec(dllexport) uint32_t TV2SecureCore_UnloadPublicKey(void* k) {
    LONG s = InterlockedIncrement(&g_seq); if (k) BCryptDestroyKey((BCRYPT_KEY_HANDLE)k);
    logf_("#%ld TV2Engine.dll!TV2SecureCore_UnloadPublicKey", s); return 0;
}
__declspec(dllexport) uint32_t TV2SecureCore_VerifyMessageSignature(uint8_t* msg, uint32_t msglen, uint8_t* sig, uint32_t siglen, uint32_t hash, uint32_t scheme, void* key) {
    LONG s = InterlockedIncrement(&g_seq);
    if (!key || !msg || !sig) { logf_("#%ld TV2Engine.dll!TV2SecureCore_VerifyMessageSignature -> no key", s); return 27; }
    uint8_t h[20]; sha1_(msg, msglen, h);
    BCRYPT_PKCS1_PADDING_INFO pi; pi.pszAlgId = BCRYPT_SHA1_ALGORITHM;
    NTSTATUS st = BCryptVerifySignature((BCRYPT_KEY_HANDLE)key, &pi, h, 20, sig, siglen, BCRYPT_PAD_PKCS1);
    logf_("#%ld TV2Engine.dll!TV2SecureCore_VerifyMessageSignature msglen=%lu siglen=%lu -> %s (0x%lx)", s, (unsigned long)msglen, (unsigned long)siglen, st == 0 ? "VALID" : "INVALID", (unsigned long)st);
    return st == 0 ? 0 : 27;
}
__declspec(dllexport) uint32_t TV2SecureCore_RSAEncryptMessage(uint8_t* in, uint32_t inlen, uint8_t* out, uint32_t* outlen, void* key) {
    LONG s = InterlockedIncrement(&g_seq);
    if (!out) { if (outlen) *outlen = 128; logf_("#%ld TV2Engine.dll!TV2SecureCore_RSAEncryptMessage length query -> 128", s); return 0; }
    DWORD cb = 0; NTSTATUS st = key ? BCryptEncrypt((BCRYPT_KEY_HANDLE)key, in, inlen, NULL, NULL, 0, out, *outlen, &cb, BCRYPT_PAD_PKCS1) : (NTSTATUS)-1;
    if (st == 0 && outlen) *outlen = cb;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_RSAEncryptMessage inlen=%lu -> 0x%lx", s, (unsigned long)inlen, (unsigned long)st); return st == 0 ? 0 : 1;
}
__declspec(dllexport) uint32_t TV2SecureCore_RSADecryptMessage(uint8_t* in, uint32_t inlen, uint8_t* out, uint32_t* outlen, void* key) {
    LONG s = InterlockedIncrement(&g_seq);
    if (!g_clientpriv) g_clientpriv = loadkey_("client_priv.blob", BCRYPT_RSAPRIVATE_BLOB);
    if (!out) { if (outlen) *outlen = 128; return 0; }
    uint8_t* tmp = (uint8_t*)malloc(inlen); memcpy(tmp, in, inlen);
    DWORD cb = 0; NTSTATUS st = g_clientpriv ? BCryptDecrypt(g_clientpriv, tmp, inlen, NULL, NULL, 0, out, *outlen, &cb, BCRYPT_PAD_PKCS1) : (NTSTATUS)-1;
    free(tmp);
    if (st == 0 && outlen) *outlen = cb;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_RSADecryptMessage inlen=%lu -> %s 0x%lx outlen=%lu", s, (unsigned long)inlen, st == 0 ? "decrypted with local client key" : "FAILED", (unsigned long)st, (unsigned long)cb);
    return st == 0 ? 0 : 1;
}
__declspec(dllexport) uint32_t TV2SecureCore_EncryptMessage(uint8_t* in, uint32_t off, uint32_t len, uint8_t* key, uint32_t klen, uint8_t* out, uint32_t mode, uint8_t* iv, uint32_t ivlen, uint32_t* outlen) {
    LONG s = InterlockedIncrement(&g_seq); int ok = 0;
    /* CBC is in place on the input buffer; arg6 (out) is the 16-byte IV, arg8/arg9 repeat the buffer/offset */ if (mode == 1) ok = aes_cbc_(1, key, klen, out, 16, in + off, len, in + off);
    if (outlen) *outlen = len;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_EncryptMessage len=%lu klen=%lu mode=%lu -> %s", s, (unsigned long)len, (unsigned long)klen, (unsigned long)mode, ok ? "ok" : "FAILED"); return ok ? 0 : 1;
}
__declspec(dllexport) uint32_t TV2SecureCore_DecryptMessage(uint8_t* in, uint32_t off, uint32_t len, uint8_t* key, uint32_t klen, uint8_t* out, uint32_t mode, uint8_t* iv, uint32_t ivlen, uint32_t* outlen) {
    LONG s = InterlockedIncrement(&g_seq); int ok = 0;
    /* CBC decrypt in place on input; arg6 (out) is the 16-byte IV */ if (mode == 1) ok = aes_cbc_(0, key, klen, out, 16, in + off, len, in + off);
    else if (mode == 2) { /* CTR: keystream = AES(iv counter), big-endian increment */
        uint8_t ctr[16] = {0}, ks[16]; if (iv && ivlen) memcpy(ctr + (16 - (ivlen < 16 ? ivlen : 16)), iv, ivlen < 16 ? ivlen : 16);
        ok = 1;
        for (uint32_t i = 0; i < len && ok; i += 16) { ok = aes_ecb_block(key, klen, ctr, ks); uint32_t n = len - i < 16 ? len - i : 16; for (uint32_t j = 0; j < n; j++) out[off + i + j] = in[off + i + j] ^ ks[j]; for (int j = 15; j >= 0; j--) { if (++ctr[j]) break; } }
    }
    if (outlen) *outlen = len;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_DecryptMessage len=%lu klen=%lu mode=%lu -> %s", s, (unsigned long)len, (unsigned long)klen, (unsigned long)mode, ok ? "ok" : "FAILED"); return ok ? 0 : 1;
}
__declspec(dllexport) uint32_t TV2SecureCore_CreateOMAC1SignatureKeyProvided(uint8_t* in, uint32_t off, uint32_t len, uint8_t* out, uint32_t* outlen, uint8_t* key, uint32_t klen) {
    LONG s = InterlockedIncrement(&g_seq); uint8_t mac[16];
    int ok = key && in && cmac_(key, klen, in + off, len, mac);
    if (ok && out) memcpy(out, mac, outlen && *outlen < 16 ? *outlen : 16);
    if (outlen) *outlen = 16;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_CreateOMAC1SignatureKeyProvided len=%lu klen=%lu -> %s", s, (unsigned long)len, (unsigned long)klen, ok ? "AES-CMAC" : "FAILED"); return ok ? 0 : 1;
}
__declspec(dllexport) uint32_t TV2SecureCore_VerifyOMAC1SignatureKeyProvided(uint8_t* in, uint32_t off, uint32_t len, uint8_t* sig, uint32_t siglen, uint8_t* key, uint32_t klen) {
    LONG s = InterlockedIncrement(&g_seq); uint8_t mac[16];
    int ok = key && in && sig && cmac_(key, klen, in + off, len, mac) && memcmp(mac, sig, siglen < 16 ? siglen : 16) == 0;
    logf_("#%ld TV2Engine.dll!TV2SecureCore_VerifyOMAC1SignatureKeyProvided len=%lu -> %s", s, (unsigned long)len, ok ? "VALID" : "INVALID"); return ok ? 0 : 27;
}


__declspec(dllexport) void MrPresentNow(void) { if (!g_rbinit) return; EnterCriticalSection(&g_rbcs); rb_present(); LeaveCriticalSection(&g_rbcs); }
