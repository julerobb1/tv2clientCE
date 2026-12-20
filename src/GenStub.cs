using System;
using System.Collections.Generic;
using System.IO;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text;

static class GenStub
{
    static string hdr = @"
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
static CRITICAL_SECTION g_cs;
static char g_log[MAX_PATH];
static void logf_(const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    EnterCriticalSection(&g_cs);
    FILE* f = fopen(g_log, ""a"");
    if (f) {
        SYSTEMTIME st; GetLocalTime(&st);
        fprintf(f, ""%02d:%02d:%02d.%03d tid=%lu "", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, GetCurrentThreadId());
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
";

    static int Main(string[] a)
    {
        string bin = a[0], src = a[1];
        var names = new Dictionary<string, SortedSet<string>>(StringComparer.OrdinalIgnoreCase);
        foreach (string f in Directory.GetFiles(bin))
        {
            if (!f.EndsWith(".dll") && !f.EndsWith(".exe")) continue;
            Assembly asm;
            try { asm = Assembly.LoadFrom(f); } catch { continue; }
            Type[] ts;
            try { ts = asm.GetTypes(); } catch (ReflectionTypeLoadException e) { ts = e.Types; }
            foreach (Type t in ts)
            {
                if (t == null) continue;
                foreach (MethodInfo m in t.GetMethods(BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Static | BindingFlags.Instance | BindingFlags.DeclaredOnly))
                {
                    foreach (object o in m.GetCustomAttributes(typeof(DllImportAttribute), false))
                    {
                        DllImportAttribute d = (DllImportAttribute)o;
                        string n = string.IsNullOrEmpty(d.EntryPoint) ? m.Name : d.EntryPoint;
                        if (!names.ContainsKey(d.Value)) names[d.Value] = new SortedSet<string>(StringComparer.Ordinal);
                        names[d.Value].Add(n);
                    }
                }
            }
        }
        foreach (var kv in names) Console.WriteLine(kv.Key + " " + kv.Value.Count);

        var special = new HashSet<string> { "TV2Engine_QueryPerformanceCounter", "TV2Engine_QueryPerformanceFrequency", "TV2Engine_GetStoragePaths" };
        var sb = new StringBuilder("/* logging stand-in for TV2Engine.dll, generated on G15 from the client's DllImport table */\n" + hdr);
        foreach (string n in names["TV2Engine.dll"])
        {
            if (special.Contains(n)) continue;
            sb.Append("__declspec(dllexport) uint64_t " + n + "(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { LONG s = InterlockedIncrement(&g_seq); logf_(\"#%ld TV2Engine.dll!" + n + " a=%llx b=%llx c=%llx d=%llx -> 0\", s, (unsigned long long)a,(unsigned long long)b,(unsigned long long)c,(unsigned long long)d); return 0; }\n");
        }
        sb.Append(@"
__declspec(dllexport) void TV2Engine_QueryPerformanceCounter(int64_t* p) {
    LONG s = InterlockedIncrement(&g_seq); LARGE_INTEGER li; QueryPerformanceCounter(&li); if (p) *p = li.QuadPart;
    logf_(""#%ld TV2Engine.dll!TV2Engine_QueryPerformanceCounter -> %lld"", s, (long long)li.QuadPart);
}
__declspec(dllexport) void TV2Engine_QueryPerformanceFrequency(int64_t* p) {
    LONG s = InterlockedIncrement(&g_seq); LARGE_INTEGER li; QueryPerformanceFrequency(&li); if (p) *p = li.QuadPart;
    logf_(""#%ld TV2Engine.dll!TV2Engine_QueryPerformanceFrequency -> %lld"", s, (long long)li.QuadPart);
}
__declspec(dllexport) int TV2Engine_GetStoragePaths(wchar_t* p0, uint32_t n0, wchar_t* p1, uint32_t n1, wchar_t* p2, uint32_t n2) {
    LONG s = InterlockedIncrement(&g_seq);
    if (p0 && n0) lstrcpynW(p0, L""Hard Disk"", n0);
    if (p1 && n1) lstrcpynW(p1, L""Hard Disk"", n1);
    if (p2 && n2) lstrcpynW(p2, L""Hard Disk"", n2);
    logf_(""#%ld TV2Engine.dll!TV2Engine_GetStoragePaths -> filled 'Hard Disk', TRUE"", s);
    return 1;
}
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID v) {
    if (r == DLL_PROCESS_ATTACH) { init_log(h, ""tv2engine-calls.log""); logf_(""=== stand-in TV2Engine.dll loaded (pid %lu) ==="", GetCurrentProcessId()); }
    return TRUE;
}
");
        File.WriteAllText(Path.Combine(src, "tv2engine_stub.c"), sb.ToString());

        var x = new StringBuilder("/* logging stand-in for xdrm.dll */\n" + hdr);
        if (names.ContainsKey("xdrm.dll"))
            foreach (string n in names["xdrm.dll"])
                x.Append("__declspec(dllexport) uint64_t " + n + "(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { logf_(\"xdrm.dll!" + n + " a=%llx b=%llx -> 0\", (unsigned long long)a,(unsigned long long)b); return 0; }\n");
        x.Append("BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID v) { if (r == DLL_PROCESS_ATTACH) { init_log(h, \"xdrm-calls.log\"); logf_(\"=== xdrm stand-in loaded ===\"); } return TRUE; }\n");
        File.WriteAllText(Path.Combine(src, "xdrm_stub.c"), x.ToString());

        var fwd = new Dictionary<string, string>(StringComparer.Ordinal) {
            {"LocalAlloc","kernel32.LocalAlloc"},{"LocalFree","kernel32.LocalFree"},{"GetLastError","kernel32.GetLastError"},{"CreateEvent","kernel32.CreateEventW"},{"LoadLibrary","kernel32.LoadLibraryW"},{"FreeLibrary","kernel32.FreeLibrary"},{"VirtualQuery","kernel32.VirtualQuery"},{"GetThreadTimes","kernel32.GetThreadTimes"},{"GlobalMemoryStatus","kernel32.GlobalMemoryStatus"},
            {"CryptAcquireContextW","advapi32.CryptAcquireContextW"},{"CryptReleaseContext","advapi32.CryptReleaseContext"},{"CryptGenRandom","advapi32.CryptGenRandom"},{"CryptGenKey","advapi32.CryptGenKey"},{"CryptGetUserKey","advapi32.CryptGetUserKey"},{"CryptDestroyKey","advapi32.CryptDestroyKey"},{"CryptExportKey","advapi32.CryptExportKey"},{"CryptImportKey","advapi32.CryptImportKey"},
            {"BitBlt","gdi32.BitBlt"},{"CreateCompatibleDC","gdi32.CreateCompatibleDC"},{"CreateDIBSection","gdi32.CreateDIBSection"},{"DeleteDC","gdi32.DeleteDC"},{"DeleteObject","gdi32.DeleteObject"},{"SelectObject","gdi32.SelectObject"},{"AddFontResource","gdi32.AddFontResourceW"},{"RemoveFontResource","gdi32.RemoveFontResourceW"},
            {"GetDC","user32.GetDC"},{"ReleaseDC","user32.ReleaseDC"},{"PostMessage","user32.PostMessageW"},{"MessageBeep","user32.MessageBeep"},
            {"waveOutClose","winmm.waveOutClose"},{"waveOutGetErrorText","winmm.waveOutGetErrorTextW"},{"waveOutOpen","winmm.waveOutOpen"},{"waveOutPrepareHeader","winmm.waveOutPrepareHeader"},{"waveOutReset","winmm.waveOutReset"},{"waveOutUnprepareHeader","winmm.waveOutUnprepareHeader"},{"waveOutWrite","winmm.waveOutWrite"}
        };
        var core = new SortedSet<string>(StringComparer.Ordinal);
        foreach (var kv in names) if (string.Equals(kv.Key, "coredll.dll", StringComparison.OrdinalIgnoreCase)) foreach (string n in kv.Value) core.Add(n);
        var def = new StringBuilder("LIBRARY coredll\nEXPORTS\n");
        var cc = new StringBuilder("/* stand-in for CE-only coredll exports */\n" + hdr);
        foreach (string n in core)
        {
            if (fwd.ContainsKey(n)) def.Append("    " + n + " = " + fwd[n] + "\n");
            else
            {
                def.Append("    " + n + "\n");
                cc.Append("__declspec(dllexport) uint64_t " + n + "(uint64_t a, uint64_t b, uint64_t c, uint64_t d) { logf_(\"coredll.dll!" + n + " (CE-only stand-in) a=%llx b=%llx -> 0\", (unsigned long long)a,(unsigned long long)b); return 0; }\n");
                Console.WriteLine("  coredll CE-only stand-in: " + n);
            }
        }
        cc.Append("BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID v) { if (r == DLL_PROCESS_ATTACH) { init_log(h, \"coredll-calls.log\"); logf_(\"=== coredll stand-in loaded ===\"); } return TRUE; }\n");
        File.WriteAllText(Path.Combine(src, "coredll.def"), def.ToString());
        File.WriteAllText(Path.Combine(src, "coredll_stub.c"), cc.ToString());
        return 0;
    }
}
