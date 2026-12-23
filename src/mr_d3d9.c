/* mr_d3d9.c - native 64-bit Direct3D 9 hardware presenter for Mediaroom Desktop.
   Composites decoded video (BGRA, 960x540) into the video rect, then the
   Local\MrUiFrame UI layer (1280x720, premultiplied BGRA) on top, with VSync.
   All D3D9 calls happen on one internal render thread; callers only copy pixels
   into staging buffers, so the WinForms UI thread never blocks on VSync. */
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define API __declspec(dllexport)

typedef struct { float x, y, z, rhw, u, v; } VTX;
#define FVF_VTX (D3DFVF_XYZRHW | D3DFVF_TEX1)

static CRITICAL_SECTION g_cs;
static int g_cs_init = 0;
static HWND g_hwnd = NULL;
static HANDLE g_thread = NULL, g_evt = NULL;
static volatile LONG g_quit = 0, g_ready = 0, g_failed = 0, g_initDone = 0;
static int g_initW = 0, g_initH = 0;

static IDirect3D9 *g_d3d = NULL;
static IDirect3DDevice9 *g_dev = NULL;
static IDirect3DTexture9 *g_texV = NULL, *g_texU = NULL;
static D3DPRESENT_PARAMETERS g_pp;
static int g_texVW = 0, g_texVH = 0, g_texUW = 0, g_texUH = 0;
static int g_lost = 0;
static char g_info[512] = "D3D9 not initialized";

/* staging (protected by g_cs) */
static BYTE *g_vbuf = NULL; static int g_vw = 0, g_vh = 0, g_vcap = 0; static unsigned g_vgen = 0;
static BYTE *g_ubuf = NULL; static int g_uw = 0, g_uh = 0, g_ucap = 0; static unsigned g_ugen = 0;
static int g_hasV = 0, g_hasU = 0, g_rx = 0, g_ry = 0, g_rw = 0, g_rh = 0;
static volatile LONG g_frames = 0, g_vuploads = 0, g_uuploads = 0;
static unsigned g_vseen = 0, g_useen = 0;

static void logf_(const char *fmt, ...) {
    char path[MAX_PATH]; char *p;
    FILE *f; va_list ap; SYSTEMTIME st;
    GetModuleFileNameA(GetModuleHandleA("MrD3D9Presenter.dll"), path, MAX_PATH);
    p = strrchr(path, '\\'); if (p) *(p + 1) = 0; else path[0] = 0;
    strncat(path, "mr-d3d9.log", MAX_PATH - strlen(path) - 1);
    f = fopen(path, "a"); if (!f) return;
    GetLocalTime(&st);
    fprintf(f, "%02d:%02d:%02d.%03d ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    va_start(ap, fmt); vfprintf(f, fmt, ap); va_end(ap);
    fputc('\n', f); fclose(f);
}

static void release_textures(void) {
    if (g_texV) { IDirect3DTexture9_Release(g_texV); g_texV = NULL; }
    if (g_texU) { IDirect3DTexture9_Release(g_texU); g_texU = NULL; }
    g_texVW = g_texVH = g_texUW = g_texUH = 0;
    g_vseen = g_useen = 0; /* force re-upload after recreate */
}

static int make_texture(IDirect3DTexture9 **t, int w, int h, D3DFORMAT fmt) {
    HRESULT hr = IDirect3DDevice9_CreateTexture(g_dev, w, h, 1, D3DUSAGE_DYNAMIC, fmt, D3DPOOL_DEFAULT, t, NULL);
    if (FAILED(hr)) { logf_("CreateTexture %dx%d fmt=%d failed hr=0x%08lx", w, h, (int)fmt, (unsigned long)hr); *t = NULL; return 0; }
    return 1;
}

static int upload(IDirect3DTexture9 *t, const BYTE *src, int w, int h, int stride) {
    D3DLOCKED_RECT lr; int y;
    if (!t) return 0;
    if (FAILED(IDirect3DTexture9_LockRect(t, 0, &lr, NULL, D3DLOCK_DISCARD))) {
        if (FAILED(IDirect3DTexture9_LockRect(t, 0, &lr, NULL, 0))) return 0;
    }
    for (y = 0; y < h; y++) memcpy((BYTE *)lr.pBits + y * lr.Pitch, src + (size_t)y * stride, (size_t)w * 4);
    IDirect3DTexture9_UnlockRect(t, 0);
    return 1;
}

static void setup_states(void) {
    IDirect3DDevice9_SetRenderState(g_dev, D3DRS_LIGHTING, FALSE);
    IDirect3DDevice9_SetRenderState(g_dev, D3DRS_CULLMODE, D3DCULL_NONE);
    IDirect3DDevice9_SetRenderState(g_dev, D3DRS_ZENABLE, D3DZB_FALSE);
    IDirect3DDevice9_SetRenderState(g_dev, D3DRS_ALPHATESTENABLE, FALSE);
    IDirect3DDevice9_SetSamplerState(g_dev, 0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    IDirect3DDevice9_SetSamplerState(g_dev, 0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    IDirect3DDevice9_SetSamplerState(g_dev, 0, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
    IDirect3DDevice9_SetSamplerState(g_dev, 0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    IDirect3DDevice9_SetSamplerState(g_dev, 0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    IDirect3DDevice9_SetTextureStageState(g_dev, 0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    IDirect3DDevice9_SetTextureStageState(g_dev, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    IDirect3DDevice9_SetTextureStageState(g_dev, 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    IDirect3DDevice9_SetTextureStageState(g_dev, 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    IDirect3DDevice9_SetFVF(g_dev, FVF_VTX);
}

static void fill_pp(int w, int h) {
    ZeroMemory(&g_pp, sizeof(g_pp));
    g_pp.Windowed = TRUE;
    g_pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    g_pp.BackBufferFormat = D3DFMT_UNKNOWN;
    g_pp.BackBufferWidth = w > 0 ? w : 1;
    g_pp.BackBufferHeight = h > 0 ? h : 1;
    g_pp.BackBufferCount = 1;
    g_pp.hDeviceWindow = g_hwnd;
    g_pp.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
}

static int create_device(int w, int h) {
    HRESULT hr; D3DADAPTER_IDENTIFIER9 id; D3DCAPS9 caps; DWORD vp;
    UINT adapter = D3DADAPTER_DEFAULT;
    g_d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!g_d3d) { snprintf(g_info, sizeof(g_info), "Direct3DCreate9 failed"); logf_("%s", g_info); return 0; }
    /* pick the adapter that owns the window's monitor */
    {
        HMONITOR mon = MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTONEAREST);
        UINT n = IDirect3D9_GetAdapterCount(g_d3d), i;
        for (i = 0; i < n; i++) if (IDirect3D9_GetAdapterMonitor(g_d3d, i) == mon) { adapter = i; break; }
    }
    fill_pp(w, h);
    ZeroMemory(&caps, sizeof(caps));
    IDirect3D9_GetDeviceCaps(g_d3d, adapter, D3DDEVTYPE_HAL, &caps);
    vp = (caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) ? D3DCREATE_HARDWARE_VERTEXPROCESSING : D3DCREATE_SOFTWARE_VERTEXPROCESSING;
    hr = IDirect3D9_CreateDevice(g_d3d, adapter, D3DDEVTYPE_HAL, g_hwnd,
        vp | D3DCREATE_FPU_PRESERVE | D3DCREATE_MULTITHREADED, &g_pp, &g_dev);
    if (FAILED(hr)) {
        logf_("CreateDevice HAL hr=0x%08lx, retrying software vertex processing", (unsigned long)hr);
        hr = IDirect3D9_CreateDevice(g_d3d, adapter, D3DDEVTYPE_HAL, g_hwnd,
            D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_FPU_PRESERVE | D3DCREATE_MULTITHREADED, &g_pp, &g_dev);
        vp = D3DCREATE_SOFTWARE_VERTEXPROCESSING;
    }
    if (FAILED(hr)) {
        snprintf(g_info, sizeof(g_info), "D3D9 CreateDevice failed hr=0x%08lx", (unsigned long)hr);
        logf_("%s", g_info);
        IDirect3D9_Release(g_d3d); g_d3d = NULL; g_dev = NULL; return 0;
    }
    ZeroMemory(&id, sizeof(id));
    IDirect3D9_GetAdapterIdentifier(g_d3d, adapter, 0, &id);
    snprintf(g_info, sizeof(g_info), "D3D9 presenter initialized: adapter %u '%s' HAL, %s vertex processing, VSync on, backbuffer %dx%d",
        adapter, id.Description, vp == D3DCREATE_HARDWARE_VERTEXPROCESSING ? "hardware" : "software", (int)g_pp.BackBufferWidth, (int)g_pp.BackBufferHeight);
    logf_("%s", g_info);
    setup_states();
    return 1;
}

static int reset_device(int w, int h) {
    HRESULT hr;
    release_textures();
    fill_pp(w, h);
    hr = IDirect3DDevice9_Reset(g_dev, &g_pp);
    if (FAILED(hr)) { logf_("Reset %dx%d hr=0x%08lx", w, h, (unsigned long)hr); return 0; }
    logf_("device reset, backbuffer %dx%d", w, h);
    setup_states();
    return 1;
}

static void quad(float x, float y, float w, float h, VTX *v) {
    float x0 = x - 0.5f, y0 = y - 0.5f, x1 = x + w - 0.5f, y1 = y + h - 0.5f;
    v[0].x = x0; v[0].y = y0; v[0].u = 0; v[0].v = 0;
    v[1].x = x1; v[1].y = y0; v[1].u = 1; v[1].v = 0;
    v[2].x = x0; v[2].y = y1; v[2].u = 0; v[2].v = 1;
    v[3].x = x1; v[3].y = y1; v[3].u = 1; v[3].v = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0; v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1;
}

/* returns 0 if frame skipped (lost/occluded) */
static int render_once(void) {
    RECT rc; int cw, ch; HRESULT hr;
    static BYTE *lv = NULL, *lu = NULL; static int lvcap = 0, lucap = 0;
    int vw, vh, uw, uh, hasV, hasU, rx, ry, rw, rh; unsigned vg, ug;
    VTX q[4];

    if (!g_dev || !IsWindow(g_hwnd)) return 0;
    GetClientRect(g_hwnd, &rc); cw = rc.right - rc.left; ch = rc.bottom - rc.top;
    if (cw <= 0 || ch <= 0 || IsIconic(g_hwnd)) return 0;

    if (g_lost) {
        hr = IDirect3DDevice9_TestCooperativeLevel(g_dev);
        if (hr == D3DERR_DEVICELOST) return 0;
        if (hr == D3DERR_DEVICENOTRESET) { if (!reset_device(cw, ch)) return 0; }
        else if (FAILED(hr)) return 0;
        g_lost = 0; logf_("device restored");
    }
    if ((int)g_pp.BackBufferWidth != cw || (int)g_pp.BackBufferHeight != ch) {
        if (!reset_device(cw, ch)) { g_lost = 1; return 0; }
    }

    /* snapshot staging under lock */
    EnterCriticalSection(&g_cs);
    vw = g_vw; vh = g_vh; uw = g_uw; uh = g_uh; vg = g_vgen; ug = g_ugen;
    hasV = g_hasV; hasU = g_hasU; rx = g_rx; ry = g_ry; rw = g_rw; rh = g_rh;
    if (vg != g_vseen && g_vbuf) {
        int need = vw * vh * 4;
        if (need > lvcap) { free(lv); lv = (BYTE *)malloc(need); lvcap = lv ? need : 0; }
        if (lv) memcpy(lv, g_vbuf, need);
    }
    if (ug != g_useen && g_ubuf) {
        int need = uw * uh * 4;
        if (need > lucap) { free(lu); lu = (BYTE *)malloc(need); lucap = lu ? need : 0; }
        if (lu) memcpy(lu, g_ubuf, need);
    }
    LeaveCriticalSection(&g_cs);

    if (hasV && vw > 0 && vh > 0 && lv) {
        if (!g_texV || g_texVW != vw || g_texVH != vh) {
            if (g_texV) IDirect3DTexture9_Release(g_texV);
            g_texV = NULL; make_texture(&g_texV, vw, vh, D3DFMT_X8R8G8B8); g_texVW = vw; g_texVH = vh; g_vseen = 0;
        }
        if (g_texV && vg != g_vseen && upload(g_texV, lv, vw, vh, vw * 4)) { g_vseen = vg; InterlockedIncrement(&g_vuploads); }
    }
    if (hasU && uw > 0 && uh > 0 && lu) {
        if (!g_texU || g_texUW != uw || g_texUH != uh) {
            if (g_texU) IDirect3DTexture9_Release(g_texU);
            g_texU = NULL; make_texture(&g_texU, uw, uh, D3DFMT_A8R8G8B8); g_texUW = uw; g_texUH = uh; g_useen = 0;
        }
        if (g_texU && ug != g_useen && upload(g_texU, lu, uw, uh, uw * 4)) { g_useen = ug; InterlockedIncrement(&g_uuploads); }
    }

    IDirect3DDevice9_Clear(g_dev, 0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);
    if (SUCCEEDED(IDirect3DDevice9_BeginScene(g_dev))) {
        if (hasV && g_texV && g_vseen && rw > 0 && rh > 0) {
            IDirect3DDevice9_SetRenderState(g_dev, D3DRS_ALPHABLENDENABLE, FALSE);
            IDirect3DDevice9_SetTexture(g_dev, 0, (IDirect3DBaseTexture9 *)g_texV);
            quad((float)rx, (float)ry, (float)rw, (float)rh, q);
            IDirect3DDevice9_DrawPrimitiveUP(g_dev, D3DPT_TRIANGLESTRIP, 2, q, sizeof(VTX));
        }
        if (hasU && g_texU && g_useen) {
            /* UI is premultiplied BGRA: out = src + dst * (1 - srcA) */
            IDirect3DDevice9_SetRenderState(g_dev, D3DRS_ALPHABLENDENABLE, TRUE);
            IDirect3DDevice9_SetRenderState(g_dev, D3DRS_SRCBLEND, D3DBLEND_ONE);
            IDirect3DDevice9_SetRenderState(g_dev, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            IDirect3DDevice9_SetRenderState(g_dev, D3DRS_BLENDOP, D3DBLENDOP_ADD);
            IDirect3DDevice9_SetTexture(g_dev, 0, (IDirect3DBaseTexture9 *)g_texU);
            quad(0, 0, (float)cw, (float)ch, q);
            IDirect3DDevice9_DrawPrimitiveUP(g_dev, D3DPT_TRIANGLESTRIP, 2, q, sizeof(VTX));
            IDirect3DDevice9_SetRenderState(g_dev, D3DRS_ALPHABLENDENABLE, FALSE);
        }
        IDirect3DDevice9_EndScene(g_dev);
    }
    hr = IDirect3DDevice9_Present(g_dev, NULL, NULL, NULL, NULL);
    if (hr == D3DERR_DEVICELOST) { g_lost = 1; logf_("Present: D3DERR_DEVICELOST"); return 0; }
    if (FAILED(hr) && hr != D3DERR_WASSTILLDRAWING) { logf_("Present hr=0x%08lx", (unsigned long)hr); return 0; }
    InterlockedIncrement(&g_frames);
    return 1;
}

static DWORD WINAPI render_thread(LPVOID p) {
    (void)p;
    if (!create_device(g_initW, g_initH)) { InterlockedExchange(&g_failed, 1); InterlockedExchange(&g_initDone, 1); return 0; }
    InterlockedExchange(&g_ready, 1); InterlockedExchange(&g_initDone, 1);
    while (!g_quit) {
        WaitForSingleObject(g_evt, g_lost ? 200 : 100);
        if (g_quit) break;
        render_once();
    }
    release_textures();
    if (g_dev) { IDirect3DDevice9_Release(g_dev); g_dev = NULL; }
    if (g_d3d) { IDirect3D9_Release(g_d3d); g_d3d = NULL; }
    logf_("render thread exit, frames=%ld", (long)g_frames);
    return 0;
}

API int mr_d3d9_init(HWND hwnd, int w, int h) {
    int i;
    if (!g_cs_init) { InitializeCriticalSection(&g_cs); g_cs_init = 1; }
    if (g_thread) return g_ready ? 1 : 0;
    g_hwnd = hwnd; g_initW = w; g_initH = h; g_quit = 0; g_ready = 0; g_failed = 0; g_initDone = 0;
    g_evt = CreateEventA(NULL, FALSE, FALSE, NULL);
    g_thread = CreateThread(NULL, 0, render_thread, NULL, 0, NULL);
    if (!g_thread) return 0;
    for (i = 0; i < 500 && !g_initDone; i++) Sleep(10);
    return g_ready ? 1 : 0;
}

API const char *mr_d3d9_info(void) { return g_info; }

API void mr_d3d9_resize(int w, int h) { (void)w; (void)h; if (g_evt) SetEvent(g_evt); }

static void stage(BYTE **buf, int *cap, int *bw, int *bh, unsigned *gen, const void *data, int w, int h, int stride) {
    int y, need;
    if (!data || w <= 0 || h <= 0) return;
    if (stride <= 0) stride = w * 4;
    need = w * h * 4;
    EnterCriticalSection(&g_cs);
    if (need > *cap) { free(*buf); *buf = (BYTE *)malloc(need); *cap = *buf ? need : 0; }
    if (*buf) {
        for (y = 0; y < h; y++) memcpy(*buf + (size_t)y * w * 4, (const BYTE *)data + (size_t)y * stride, (size_t)w * 4);
        *bw = w; *bh = h; (*gen)++;
    }
    LeaveCriticalSection(&g_cs);
}

API void mr_d3d9_upload_video(const void *data, int w, int h, int stride) {
    if (!g_cs_init) return;
    stage(&g_vbuf, &g_vcap, &g_vw, &g_vh, &g_vgen, data, w, h, stride);
}
API void mr_d3d9_upload_ui(const void *data, int w, int h, int stride) {
    if (!g_cs_init) return;
    stage(&g_ubuf, &g_ucap, &g_uw, &g_uh, &g_ugen, data, w, h, stride);
}

API void mr_d3d9_present(int hasVideo, int hasUi, int vidX, int vidY, int vidW, int vidH) {
    if (!g_cs_init || !g_ready) return;
    EnterCriticalSection(&g_cs);
    g_hasV = hasVideo; g_hasU = hasUi; g_rx = vidX; g_ry = vidY; g_rw = vidW; g_rh = vidH;
    LeaveCriticalSection(&g_cs);
    SetEvent(g_evt);
}

API void mr_d3d9_stats(int *frames, int *vup, int *uup) {
    if (frames) *frames = (int)g_frames; if (vup) *vup = (int)g_vuploads; if (uup) *uup = (int)g_uuploads;
}

API void mr_d3d9_shutdown(void) {
    if (!g_thread) return;
    InterlockedExchange(&g_quit, 1); SetEvent(g_evt);
    WaitForSingleObject(g_thread, 3000);
    CloseHandle(g_thread); g_thread = NULL;
    if (g_evt) { CloseHandle(g_evt); g_evt = NULL; }
    InterlockedExchange(&g_ready, 0);
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID v) { (void)h; (void)v; if (r == DLL_PROCESS_DETACH) { InterlockedExchange(&g_quit, 1); } return TRUE; }
