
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
    int used, type, hasRect;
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
