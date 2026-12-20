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
static void rb_endbatch(uint64_t a, uint64_t b, LONG batch);
__declspec(dllexport) uint64_t CloseThreadHandle(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!CloseThreadHandle a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t GetCurrentThreadHandle(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!GetCurrentThreadHandle a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AVDiag_GetDiagnosticEvent(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_AVDiag_GetDiagnosticEvent a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AVDiag_RegisterFilters(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_AVDiag_RegisterFilters a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AccountAuthProtectData(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_AccountAuthProtectData a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AccountAuthVerifyData(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_AccountAuthVerifyData a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_AddAccountSessionKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_AddAccountSessionKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_ClearKaraokeTune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_ClearKaraokeTune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_ClearSimpleDefinitionOnlyTune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_ClearSimpleDefinitionOnlyTune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Command(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Command a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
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
__declspec(dllexport) uint64_t TV2AVEngine_HandleCommand(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_HandleCommand a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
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
__declspec(dllexport) uint64_t TV2AVEngine_SetValue(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetValue a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_SetVolume(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_SetVolume a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Start(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Start a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Step(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Step a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Stop(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Stop a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Thumbnail_Close(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Thumbnail_Close a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Thumbnail_Length(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Thumbnail_Length a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Thumbnail_Open(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Thumbnail_Open a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Thumbnail_Read(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Thumbnail_Read a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_Tune(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_Tune a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_TuneDone(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_TuneDone a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2AVEngine_TuneRefresh(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2AVEngine_TuneRefresh a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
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
__declspec(dllexport) uint64_t TV2Engine_GetNTPTimeEx(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_GetNTPTimeEx a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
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
__declspec(dllexport) uint64_t TV2Engine_Script_Execute(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2Engine_Script_Execute a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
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


__declspec(dllexport) uint64_t TV2SecureCore_CreateOMAC1SignatureKeyProvided(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_CreateOMAC1SignatureKeyProvided a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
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
__declspec(dllexport) uint64_t TV2SecureCore_DecryptMessage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_DecryptMessage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }

__declspec(dllexport) uint64_t TV2SecureCore_EncryptMessage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_EncryptMessage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }



__declspec(dllexport) uint64_t TV2SecureCore_GetLiveServiceCount(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_GetLiveServiceCount a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_GetLiveServices(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_GetLiveServices a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }




__declspec(dllexport) uint64_t TV2SecureCore_Init(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_Init a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_IsDevelopmentPlatform(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_IsDevelopmentPlatform a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_LoadPublicKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_LoadPublicKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_LoadPublicKeyWithoutChainBlob(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_LoadPublicKeyWithoutChainBlob a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_RSADecryptMessage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_RSADecryptMessage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_RSAEncryptMessage(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_RSAEncryptMessage a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_TryGetGrcForGrcSet(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_TryGetGrcForGrcSet a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_UnloadPublicKey(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_UnloadPublicKey a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_VerifyMessageSignature(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_VerifyMessageSignature a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
__declspec(dllexport) uint64_t TV2SecureCore_VerifyOMAC1SignatureKeyProvided(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_("#%ld TV2Engine.dll!TV2SecureCore_VerifyOMAC1SignatureKeyProvided a=%llx b=%llx c=%llx d=%llx -> 0", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }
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
typedef struct { uint32_t id, z; } rb_kid;
typedef struct {
    uint32_t id; int used, type, hasRect;
    int x, y, w, h; uint32_t color;
    int hasTex; uint32_t tex;
    float alpha;
    int nk; rb_kid kids[RB_MAXKID];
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

static void rb_addkid(rb_obj* p, uint32_t c, uint32_t z) {
    for (int i = 0; i < p->nk; i++) if (p->kids[i].id == c) { p->kids[i].z = z; return; }
    if (p->nk < RB_MAXKID) { p->kids[p->nk].id = c; p->kids[p->nk].z = z; p->nk++; }
}
static void rb_delkid(rb_obj* p, uint32_t c) {
    for (int i = 0; i < p->nk; i++) if (p->kids[i].id == c) { memmove(&p->kids[i], &p->kids[i+1], sizeof(rb_kid) * (p->nk - i - 1)); p->nk--; return; }
}
static void rb_detach_all(uint32_t c) { for (int i = 0; i < RB_MAXOBJ; i++) if (g_obj[i].used) rb_delkid(&g_obj[i], c); }

static void rb_root_dir(char* out) { strcpy(out, g_log); char* q = strrchr(out, '\\'); if (q) q[1] = 0; }

static void rb_decode(const BYTE* b, unsigned n, LONG batch) {
    unsigned o = 0; int cmds = 0, unknown = 0;
    while (o + 4 <= n) {
        uint32_t h = rd32(b, o); int op = h & 0xff, sub = h >> 8;
        if (op == 1) {
            if (o + 12 > n) break;
            uint32_t id = rd32(b, o + 4), ps = rd32(b, o + 8);
            rb_obj* ob = rb_get(id); ob->type = sub;
            if (sub == 7 && !rb_tex_get(id, 0)) rb_tex_get(id, 1);
            o += 12 + ps; cmds++; continue;
        }
        if (op == 2 || op == 5 || op == 11) {
            if (o + 8 > n) break;
            uint32_t id = rd32(b, o + 4);
            if (op == 2) { rb_obj* ob = rb_get(id); ob->used = 0; rb_detach_all(id); }
            if (op == 11) rb_detach_all(id);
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
            case 81: {
                rb_tex* t = rb_tex_get(id, 1);
                int fw = (int)rd32(b, p + 8), fh = (int)rd32(b, p + 12);
                if (t && size >= 24) { if (fw || fh) t->len = 0; rb_tex_append(t, b + p + 24, size - 24); }
                break; }
            case 112: case 119: case 120: case 122: logf_("   RENDER text draw on canvas %u (not rendered)", id); break;
            default: break;
            }
            o = p + size; cmds++; continue;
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
static void rb_draw(GpGraphics* g, rb_obj* o, int depth) {
    if (!o || depth > 40) return;
    if (o->hasRect && o->w > 0 && o->h > 0) {
        if (o->hasTex) {
            rb_tex* t = rb_tex_get(o->tex, 0);
            if (t) {
                rb_load_tex(t);
                if (t->img) {
                    int sw = t->iw, sh = t->ih, sx = 0, sy = 0;
                    if (t->ih > 0 && t->iw >= t->ih * 4 && t->iw % t->ih == 0) { sw = t->ih; }  /* sprite strip (spinner): first frame */
                    GdipDrawImageRectRectI(g, t->img, o->x, o->y, o->w, o->h, sx, sy, sw, sh, 2, NULL, NULL, NULL);
                    logf_("   RENDER draw tex %u at %d,%d %dx%d", t->id, o->x, o->y, o->w, o->h);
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
            if (solid) { GdipDrawImageRectRectI(g, solid, o->x, o->y, o->w, o->h, 0, 0, 1, 1, 2, NULL, NULL, NULL); logf_("   RENDER fill %08x at %d,%d %dx%d", c, o->x, o->y, o->w, o->h); }
        }
    }
    int idx[RB_MAXKID]; for (int i = 0; i < o->nk; i++) idx[i] = i;
    for (int i = 1; i < o->nk; i++) { int k = idx[i], j = i - 1; while (j >= 0 && o->kids[idx[j]].z > o->kids[k].z) { idx[j+1] = idx[j]; j--; } idx[j+1] = k; }
    for (int i = 0; i < o->nk; i++) rb_draw(g, rb_get(o->kids[idx[i]].id), depth + 1);
}

static BOOL CALLBACK rb_find_wnd(HWND h, LPARAM lp) {
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId()) { char t[64]; GetWindowTextA(h, t, 64); if (strcmp(t, "TV2Client") == 0) { *(HWND*)lp = h; return FALSE; } }
    return TRUE;
}
static void rb_present(void) {
    HWND w = NULL; EnumWindows(rb_find_wnd, (LPARAM)&w);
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
static DWORD WINAPI rb_present_thread(LPVOID p) { for (;;) { Sleep(250); EnterCriticalSection(&g_rbcs); rb_present(); LeaveCriticalSection(&g_rbcs); } return 0; }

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
static void rb_endbatch(uint64_t a, uint64_t b, LONG batch) {
    rb_init();
    EnterCriticalSection(&g_rbcs);
    if (a && b < 8000000) rb_decode((const BYTE*)a, (unsigned)b, batch);
    if (g_frame) GdipDisposeImage(g_frame);
    g_frame = NULL;
    GdipCreateBitmapFromScan0(1280, 720, 0, 0x26200A, NULL, &g_frame);
    GpGraphics* g = NULL;
    if (g_frame && GdipGetImageGraphicsContext(g_frame, &g) == 0) {
        GdipGraphicsClear(g, 0xFF000000);
        rb_draw(g, rb_get(1), 0);
        GdipDeleteGraphics(g);
    }
    LONG f = InterlockedIncrement(&g_frames);
    rb_save(f);
    rb_present();
    logf_("   RENDER frame %ld saved", f);
    LeaveCriticalSection(&g_rbcs);
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID v) {
    if (r == DLL_PROCESS_ATTACH) { init_log(h, "tv2engine-calls.log"); logf_("=== stand-in TV2Engine.dll loaded (pid %lu) ===", GetCurrentProcessId()); }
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
__declspec(dllexport) uint32_t TV2SecureCore_CreateMessageSignature(uint8_t* msg, uint32_t msglen, uint8_t* sig, uint32_t* siglen, uint32_t hash, uint32_t scheme) {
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
__declspec(dllexport) uint32_t TV2SecureCore_GetNonAVCert(uint8_t* buf, uint32_t* len) {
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


