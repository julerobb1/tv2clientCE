/* MrPathRedirect.dll - in-process WinCE-style root path redirector for Mediaroom Desktop.
 * Maps root-relative paths (\Hard Disk\..., \Hard Disk2\..., \Temp\...) and
 * <letter>:\Hard Disk\... onto <root>\drive\..., so no subst drive letter is needed.
 * Hooks kernelbase (and kernel32 if separate) Unicode file APIs via MinHook.
 */
#include <windows.h>
#include <wchar.h>
#include <stdio.h>
#include <stdarg.h>
#include "MinHook.h"

#define MAXR 32
static wchar_t g_drive[MAX_PATH];      /* <root>\drive, no trailing slash */
static wchar_t g_roots[MAXR][64];
static int g_nroots = 0;
static int g_pfIndex = -1;            /* index of "Program Files" root if present */
static volatile LONG g_redirects = 0;
static volatile LONG g_logged = 0;
static char g_status[1024] = "not initialized";
static char g_log[MAX_PATH];
static CRITICAL_SECTION g_logcs;
static volatile LONG g_ready = 0;
static __thread int t_busy = 0;

static void logf_(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    EnterCriticalSection(&g_logcs);
    FILE *f = fopen(g_log, "a");
    if (f) {
        SYSTEMTIME st; GetLocalTime(&st);
        fprintf(f, "%02d:%02d:%02d.%03d ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
        vfprintf(f, fmt, ap); fputc('\n', f); fclose(f);
    }
    LeaveCriticalSection(&g_logcs);
    va_end(ap);
}

static int ci_eq(wchar_t a, wchar_t b) {
    if (a == L'/') a = L'\\'; if (b == L'/') b = L'\\';
    if (a >= L'A' && a <= L'Z') a += 32; if (b >= L'A' && b <= L'Z') b += 32;
    return a == b;
}
static int ci_prefix(const wchar_t *s, const wchar_t *pre) {
    while (*pre) { if (!ci_eq(*s, *pre)) return 0; s++; pre++; }
    return 1;
}
static int is_sep(wchar_t c) { return c == L'\\' || c == L'/'; }
static int is_end_comp(wchar_t c) { return c == 0 || is_sep(c) || c == L'*' || c == L'?'; }

/* returns rewritten path (thread-local) or p unchanged */
static const wchar_t *redir(const wchar_t *p) {
    static __thread wchar_t buf[4][2048];
    static __thread int bi = 0;
    if (!g_ready || !p || t_busy) return p;
    const wchar_t *s = p;
    int longpfx = 0;
    if (s[0] == L'\\' && s[1] == L'\\' && (s[2] == L'?' || s[2] == L'.') && s[3] == L'\\') {
        if (ci_prefix(s + 4, L"UNC\\")) return p;
        s += 4; longpfx = 1;
    } else if (s[0] == L'\\' && s[1] == L'?' && s[2] == L'?' && s[3] == L'\\') {
        s += 4; longpfx = 1;
    }
    const wchar_t *rest = NULL;
    if (((s[0] >= L'A' && s[0] <= L'Z') || (s[0] >= L'a' && s[0] <= L'z')) && s[1] == L':' && is_sep(s[2])) {
        rest = s + 3;
    } else if (!longpfx && is_sep(s[0]) && !is_sep(s[1])) {
        rest = s + 1;   /* root-relative to current drive */
    } else if (s[0] && !is_sep(s[0]) && !(s[1] == L':')) {
        rest = s;       /* relative to cwd */
    } else {
        return p;       /* UNC or drive-relative C:foo */
    }
    int relative = !(is_sep(s[0]) || (s[1] == L':'));
    if (relative) {
        static __thread wchar_t cwd[MAX_PATH + 2];
        DWORD n = GetCurrentDirectoryW(MAX_PATH, cwd);
        if (n == 0 || n >= MAX_PATH) return p;
        size_t dl = wcslen(g_drive);
        /* cwd must be g_drive or inside it */
        size_t i = 0; int same = 1;
        for (; i < dl; i++) if (!ci_eq(cwd[i], g_drive[i])) { same = 0; break; }
        if (!same || !(cwd[dl] == 0 || is_sep(cwd[dl]))) {
            /* also accept cwd == M:\ when M: is mapped to g_drive (legacy) */
            return p;
        }
    }
    for (int r = 0; r < g_nroots; r++) {
        size_t rl = wcslen(g_roots[r]);
        if (!ci_prefix(rest, g_roots[r]) || !is_end_comp(rest[rl])) continue;
        const wchar_t *after = rest + rl;
        if (r == g_pfIndex) {
            /* Program Files: only redirect specific Mediaroom subfolders that exist in <drive>\Program Files */
            if (!is_sep(*after) || !after[1]) return p;
            const wchar_t *sub = after + 1; size_t sl = 0;
            while (sub[sl] && !is_end_comp(sub[sl])) sl++;
            if (sl == 0 || sl > 200) return p;
            wchar_t chk[MAX_PATH + 256];
            _snwprintf(chk, MAX_PATH + 250, L"%s\\Program Files\\%.*s", g_drive, (int)sl, sub);
            chk[MAX_PATH + 249] = 0;
            t_busy = 1; DWORD a = GetFileAttributesW(chk); t_busy = 0;
            if (a == INVALID_FILE_ATTRIBUTES) return p;
        }
        wchar_t *o = buf[bi]; bi = (bi + 1) & 3;
        int n = _snwprintf(o, 2040, L"%s\\%s", g_drive, rest);
        if (n < 0) return p;
        o[2040] = 0;
        for (wchar_t *q = o; *q; q++) if (*q == L'/') *q = L'\\';
        InterlockedIncrement(&g_redirects);
        if (g_logged < 60) {
            InterlockedIncrement(&g_logged);
            t_busy = 1; logf_("redirect [%ls] -> [%ls]", p, o); t_busy = 0;
        }
        return o;
    }
    return p;
}

/* ---------------- originals ---------------- */
typedef HANDLE (WINAPI *PFN_CreateFileW)(LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
typedef DWORD (WINAPI *PFN_GetFileAttributesW)(LPCWSTR);
typedef BOOL (WINAPI *PFN_GetFileAttributesExW)(LPCWSTR, GET_FILEEX_INFO_LEVELS, LPVOID);
typedef HANDLE (WINAPI *PFN_FindFirstFileW)(LPCWSTR, LPWIN32_FIND_DATAW);
typedef HANDLE (WINAPI *PFN_FindFirstFileExW)(LPCWSTR, FINDEX_INFO_LEVELS, LPVOID, FINDEX_SEARCH_OPS, LPVOID, DWORD);
typedef BOOL (WINAPI *PFN_CreateDirectoryW)(LPCWSTR, LPSECURITY_ATTRIBUTES);
typedef BOOL (WINAPI *PFN_RemoveDirectoryW)(LPCWSTR);
typedef BOOL (WINAPI *PFN_DeleteFileW)(LPCWSTR);
typedef BOOL (WINAPI *PFN_MoveFileW)(LPCWSTR, LPCWSTR);
typedef BOOL (WINAPI *PFN_MoveFileExW)(LPCWSTR, LPCWSTR, DWORD);
typedef BOOL (WINAPI *PFN_CopyFileW)(LPCWSTR, LPCWSTR, BOOL);
typedef BOOL (WINAPI *PFN_SetFileAttributesW)(LPCWSTR, DWORD);
typedef BOOL (WINAPI *PFN_GetDiskFreeSpaceExW)(LPCWSTR, PULARGE_INTEGER, PULARGE_INTEGER, PULARGE_INTEGER);

#define MAXH 4
static PFN_CreateFileW o_CreateFileW[MAXH]; static int n_CreateFileW;
static PFN_GetFileAttributesW o_GetFileAttributesW[MAXH]; static int n_GetFileAttributesW;
static PFN_GetFileAttributesExW o_GetFileAttributesExW[MAXH]; static int n_GetFileAttributesExW;
static PFN_FindFirstFileW o_FindFirstFileW[MAXH]; static int n_FindFirstFileW;
static PFN_FindFirstFileExW o_FindFirstFileExW[MAXH]; static int n_FindFirstFileExW;
static PFN_CreateDirectoryW o_CreateDirectoryW[MAXH]; static int n_CreateDirectoryW;
static PFN_RemoveDirectoryW o_RemoveDirectoryW[MAXH]; static int n_RemoveDirectoryW;
static PFN_DeleteFileW o_DeleteFileW[MAXH]; static int n_DeleteFileW;
static PFN_MoveFileW o_MoveFileW[MAXH]; static int n_MoveFileW;
static PFN_MoveFileExW o_MoveFileExW[MAXH]; static int n_MoveFileExW;
static PFN_CopyFileW o_CopyFileW[MAXH]; static int n_CopyFileW;
static PFN_SetFileAttributesW o_SetFileAttributesW[MAXH]; static int n_SetFileAttributesW;
static PFN_GetDiskFreeSpaceExW o_GetDiskFreeSpaceExW[MAXH]; static int n_GetDiskFreeSpaceExW;

/* detours: slot k calls o_X[k] */
#define D1(name, ret, a1t, call) \
  static ret WINAPI d_##name##_0(a1t a) { return o_##name[0](call); } \
  static ret WINAPI d_##name##_1(a1t a) { return o_##name[1](call); }

static HANDLE WINAPI d_CreateFileW_0(LPCWSTR p, DWORD a, DWORD b, LPSECURITY_ATTRIBUTES c, DWORD d, DWORD e, HANDLE f) { return o_CreateFileW[0](redir(p), a, b, c, d, e, f); }
static HANDLE WINAPI d_CreateFileW_1(LPCWSTR p, DWORD a, DWORD b, LPSECURITY_ATTRIBUTES c, DWORD d, DWORD e, HANDLE f) { return o_CreateFileW[1](redir(p), a, b, c, d, e, f); }
static DWORD WINAPI d_GetFileAttributesW_0(LPCWSTR p) { return o_GetFileAttributesW[0](redir(p)); }
static DWORD WINAPI d_GetFileAttributesW_1(LPCWSTR p) { return o_GetFileAttributesW[1](redir(p)); }
static BOOL WINAPI d_GetFileAttributesExW_0(LPCWSTR p, GET_FILEEX_INFO_LEVELS l, LPVOID i) { return o_GetFileAttributesExW[0](redir(p), l, i); }
static BOOL WINAPI d_GetFileAttributesExW_1(LPCWSTR p, GET_FILEEX_INFO_LEVELS l, LPVOID i) { return o_GetFileAttributesExW[1](redir(p), l, i); }
static HANDLE WINAPI d_FindFirstFileW_0(LPCWSTR p, LPWIN32_FIND_DATAW fd) { return o_FindFirstFileW[0](redir(p), fd); }
static HANDLE WINAPI d_FindFirstFileW_1(LPCWSTR p, LPWIN32_FIND_DATAW fd) { return o_FindFirstFileW[1](redir(p), fd); }
static HANDLE WINAPI d_FindFirstFileExW_0(LPCWSTR p, FINDEX_INFO_LEVELS l, LPVOID fd, FINDEX_SEARCH_OPS s, LPVOID f, DWORD fl) { return o_FindFirstFileExW[0](redir(p), l, fd, s, f, fl); }
static HANDLE WINAPI d_FindFirstFileExW_1(LPCWSTR p, FINDEX_INFO_LEVELS l, LPVOID fd, FINDEX_SEARCH_OPS s, LPVOID f, DWORD fl) { return o_FindFirstFileExW[1](redir(p), l, fd, s, f, fl); }
static BOOL WINAPI d_CreateDirectoryW_0(LPCWSTR p, LPSECURITY_ATTRIBUTES sa) { return o_CreateDirectoryW[0](redir(p), sa); }
static BOOL WINAPI d_CreateDirectoryW_1(LPCWSTR p, LPSECURITY_ATTRIBUTES sa) { return o_CreateDirectoryW[1](redir(p), sa); }
static BOOL WINAPI d_RemoveDirectoryW_0(LPCWSTR p) { return o_RemoveDirectoryW[0](redir(p)); }
static BOOL WINAPI d_RemoveDirectoryW_1(LPCWSTR p) { return o_RemoveDirectoryW[1](redir(p)); }
static BOOL WINAPI d_DeleteFileW_0(LPCWSTR p) { return o_DeleteFileW[0](redir(p)); }
static BOOL WINAPI d_DeleteFileW_1(LPCWSTR p) { return o_DeleteFileW[1](redir(p)); }
static BOOL WINAPI d_SetFileAttributesW_0(LPCWSTR p, DWORD a) { return o_SetFileAttributesW[0](redir(p), a); }
static BOOL WINAPI d_SetFileAttributesW_1(LPCWSTR p, DWORD a) { return o_SetFileAttributesW[1](redir(p), a); }
static BOOL WINAPI d_GetDiskFreeSpaceExW_0(LPCWSTR p, PULARGE_INTEGER a, PULARGE_INTEGER b, PULARGE_INTEGER c) { return o_GetDiskFreeSpaceExW[0](p ? redir(p) : p, a, b, c); }
static BOOL WINAPI d_GetDiskFreeSpaceExW_1(LPCWSTR p, PULARGE_INTEGER a, PULARGE_INTEGER b, PULARGE_INTEGER c) { return o_GetDiskFreeSpaceExW[1](p ? redir(p) : p, a, b, c); }
static BOOL WINAPI d_MoveFileW_0(LPCWSTR a, LPCWSTR b) { const wchar_t *x = redir(a); const wchar_t *y = redir(b); return o_MoveFileW[0](x, y); }
static BOOL WINAPI d_MoveFileW_1(LPCWSTR a, LPCWSTR b) { const wchar_t *x = redir(a); const wchar_t *y = redir(b); return o_MoveFileW[1](x, y); }
static BOOL WINAPI d_MoveFileExW_0(LPCWSTR a, LPCWSTR b, DWORD f) { const wchar_t *x = redir(a); const wchar_t *y = b ? redir(b) : b; return o_MoveFileExW[0](x, y, f); }
static BOOL WINAPI d_MoveFileExW_1(LPCWSTR a, LPCWSTR b, DWORD f) { const wchar_t *x = redir(a); const wchar_t *y = b ? redir(b) : b; return o_MoveFileExW[1](x, y, f); }
static BOOL WINAPI d_CopyFileW_0(LPCWSTR a, LPCWSTR b, BOOL f) { const wchar_t *x = redir(a); const wchar_t *y = redir(b); return o_CopyFileW[0](x, y, f); }
static BOOL WINAPI d_CopyFileW_1(LPCWSTR a, LPCWSTR b, BOOL f) { const wchar_t *x = redir(a); const wchar_t *y = redir(b); return o_CopyFileW[1](x, y, f); }

static int g_hooked = 0;
static void hook_one(const char *name, void *d0, void *d1, void **origArr, int *cnt) {
    HMODULE mods[2] = { GetModuleHandleW(L"kernelbase.dll"), GetModuleHandleW(L"kernel32.dll") };
    void *seen[2] = { NULL, NULL }; int ns = 0;
    for (int m = 0; m < 2; m++) {
        if (!mods[m]) continue;
        void *t = (void *)GetProcAddress(mods[m], name);
        if (!t) continue;
        int dup = 0; for (int k = 0; k < ns; k++) if (seen[k] == t) dup = 1;
        if (dup) continue;
        if (*cnt >= 2) break;
        int slot = *cnt;
        void *orig = NULL;
        MH_STATUS s = MH_CreateHook(t, slot == 0 ? d0 : d1, &orig);
        if (s == MH_OK) s = MH_EnableHook(t);
        if (s == MH_OK) {
            origArr[slot] = orig; (*cnt)++; g_hooked++;
            seen[ns++] = t;
        } else {
            t_busy = 1; logf_("hook %s failed in %s: %s", name, m == 0 ? "kernelbase" : "kernel32", MH_StatusToString(s)); t_busy = 0;
        }
    }
}

static void load_roots(void) {
    wchar_t pat[MAX_PATH + 4];
    _snwprintf(pat, MAX_PATH + 3, L"%s\\*", g_drive);
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
        if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
        if (g_nroots < MAXR && wcslen(fd.cFileName) < 63) {
            wcscpy(g_roots[g_nroots], fd.cFileName);
            if (!_wcsicmp(fd.cFileName, L"Program Files")) g_pfIndex = g_nroots;
            g_nroots++;
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

__declspec(dllexport) int mr_pathredir_init(const wchar_t *driveDir) {
    if (g_ready) return 1;
    InitializeCriticalSection(&g_logcs);
    if (!driveDir || !*driveDir) return 0;
    wcsncpy(g_drive, driveDir, MAX_PATH - 1);
    size_t l = wcslen(g_drive);
    while (l > 3 && is_sep(g_drive[l - 1])) g_drive[--l] = 0;
    for (wchar_t *q = g_drive; *q; q++) if (*q == L'/') *q = L'\\';
    /* log next to drive dir's parent */
    {
        wchar_t w[MAX_PATH]; wcsncpy(w, g_drive, MAX_PATH - 1); w[MAX_PATH - 1] = 0;
        wchar_t *bs = wcsrchr(w, L'\\'); if (bs) bs[1] = 0;
        wcscat(w, L"mr-pathredir.log");
        WideCharToMultiByte(CP_ACP, 0, w, -1, g_log, MAX_PATH, NULL, NULL);
    }
    DWORD a = GetFileAttributesW(g_drive);
    if (a == INVALID_FILE_ATTRIBUTES || !(a & FILE_ATTRIBUTE_DIRECTORY)) {
        snprintf(g_status, sizeof g_status, "drive dir missing: %ls", g_drive); return 0;
    }
    load_roots();
    if (g_nroots == 0) { snprintf(g_status, sizeof g_status, "no virtual roots in %ls", g_drive); return 0; }
    MH_STATUS s = MH_Initialize();
    if (s != MH_OK && s != MH_ERROR_ALREADY_INITIALIZED) { snprintf(g_status, sizeof g_status, "MH_Initialize %s", MH_StatusToString(s)); return 0; }
    g_ready = 0;
    hook_one("CreateFileW", d_CreateFileW_0, d_CreateFileW_1, (void **)o_CreateFileW, &n_CreateFileW);
    hook_one("GetFileAttributesW", d_GetFileAttributesW_0, d_GetFileAttributesW_1, (void **)o_GetFileAttributesW, &n_GetFileAttributesW);
    hook_one("GetFileAttributesExW", d_GetFileAttributesExW_0, d_GetFileAttributesExW_1, (void **)o_GetFileAttributesExW, &n_GetFileAttributesExW);
    hook_one("FindFirstFileW", d_FindFirstFileW_0, d_FindFirstFileW_1, (void **)o_FindFirstFileW, &n_FindFirstFileW);
    hook_one("FindFirstFileExW", d_FindFirstFileExW_0, d_FindFirstFileExW_1, (void **)o_FindFirstFileExW, &n_FindFirstFileExW);
    hook_one("CreateDirectoryW", d_CreateDirectoryW_0, d_CreateDirectoryW_1, (void **)o_CreateDirectoryW, &n_CreateDirectoryW);
    hook_one("RemoveDirectoryW", d_RemoveDirectoryW_0, d_RemoveDirectoryW_1, (void **)o_RemoveDirectoryW, &n_RemoveDirectoryW);
    hook_one("DeleteFileW", d_DeleteFileW_0, d_DeleteFileW_1, (void **)o_DeleteFileW, &n_DeleteFileW);
    hook_one("MoveFileW", d_MoveFileW_0, d_MoveFileW_1, (void **)o_MoveFileW, &n_MoveFileW);
    hook_one("MoveFileExW", d_MoveFileExW_0, d_MoveFileExW_1, (void **)o_MoveFileExW, &n_MoveFileExW);
    hook_one("CopyFileW", d_CopyFileW_0, d_CopyFileW_1, (void **)o_CopyFileW, &n_CopyFileW);
    hook_one("SetFileAttributesW", d_SetFileAttributesW_0, d_SetFileAttributesW_1, (void **)o_SetFileAttributesW, &n_SetFileAttributesW);
    hook_one("GetDiskFreeSpaceExW", d_GetDiskFreeSpaceExW_0, d_GetDiskFreeSpaceExW_1, (void **)o_GetDiskFreeSpaceExW, &n_GetDiskFreeSpaceExW);
    if (n_CreateFileW == 0 || n_GetFileAttributesExW == 0) {
        snprintf(g_status, sizeof g_status, "essential hooks missing (CreateFileW=%d GetFileAttributesExW=%d)", n_CreateFileW, n_GetFileAttributesExW);
        return 0;
    }
    char roots[512] = "";
    for (int r = 0; r < g_nroots; r++) { char t[80]; WideCharToMultiByte(CP_ACP, 0, g_roots[r], -1, t, 80, NULL, NULL); strcat(roots, "["); strcat(roots, t); strcat(roots, "] "); }
    snprintf(g_status, sizeof g_status, "active drive=%ls roots=%s hooks=%d", g_drive, roots, g_hooked);
    InterlockedExchange(&g_ready, 1);
    t_busy = 1; logf_("=== MrPathRedirect %s ===", g_status); t_busy = 0;
    return 1;
}

__declspec(dllexport) const char *mr_pathredir_status(void) {
    static char b[1200];
    snprintf(b, sizeof b, "%s redirects=%ld", g_status, (long)g_redirects);
    return b;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID v) { (void)h; (void)v; if (r == DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(h); return TRUE; }
