/* Remake menus and windows: the Start menu's help box as the remake's explain window (port/include/port/
 * remake_explain.h). Paper Cut keeps none of the remake's numbers here: each place, box and motion is asked of the
 * player's own explain window and menus' common layouts by bone and animation name (port/include/port/
 * remake_layout.h); the pictures are the set's (remake_ui_table.inc "explain / Paper Cut pages" rows, made at Prepare
 * from the player's files). Layouts are in the remake's 1920 x 1080 units from the screen's middle, y up; drawn as the
 * Start menu's pages are (portRemakeMenuK units a remake unit, hanging from the frame's top). */
#include "port/remake_explain.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "driver/camdrv.h"

#include <dolphin/gx.h>
#include <stdlib.h>

#define L_EXPLAIN "ui/cmn/#hbfad772696dce93b.bfres.zst"
#define L_COMMON "ui/menu/#ha170f356dee125c9.bfres.zst"
#define L_SETTING "ui/menu/#h94fd109a99e82d5c.bfres.zst"

/* a corner of the window's picture kept whole when it is stretched: this share of its width and of its height (Paper
 * Cut's pick: past the picture's rounding and its shadow) */
#define EXPLAIN_END_X 0.06f
#define EXPLAIN_END_Y 0.3f

/* how far (2D camera units) the window's top may come over the page drawn under it before it is moved down to hang
 * EXPLAIN_PAGE_OVERLAP over the page's bottom edge (Paper Cut's picks: the remake's own sheets' feet are ~23 under it) */
#define EXPLAIN_PAGE_OVERLAP_MAX 40.0f
#define EXPLAIN_PAGE_OVERLAP 6.0f

/* ---- the set's pictures (kUiOwn rows), each asked of the set at the size given (whole 4 x 4 blocks) ---- */
typedef struct {
    const char* name;
    int w, h;
    u8* tex; /* GX RGBA8 (32-aligned in mem) */
    void* mem;
    GXTexObj obj;
    int state; /* 0 not looked for yet, 1 ready, -1 none */
    int generation;
} ExplainPic;

enum { P_WDW, P_RAIL, P_KNOB, P_RAIL_SDW, P_COUNT };
static ExplainPic sPic[P_COUNT] = {
    [P_WDW] = {"exp_wdw", 1040, 240},
    [P_RAIL] = {"exp_scroll", 108, 208}, /* (at most the made picture's size: whole blocks under it) */
    [P_KNOB] = {"exp_nob", 80, 80},
    [P_RAIL_SDW] = {"exp_scroll_sdw", 140, 240},
};

static void toRgba8(const unsigned char* rgba, int w, int h, u8* out) {
    int px, py;
    for (py = 0; py < h; py++) {
        for (px = 0; px < w; px++) {
            const unsigned char* p = rgba + ((size_t)py * (size_t)w + (size_t)px) * 4;
            u8* tile = out + ((size_t)(py / 4) * (size_t)(w / 4) + (size_t)(px / 4)) * 64;
            const int at = ((py & 3) * 4 + (px & 3)) * 2;
            tile[at] = p[3];
            tile[at + 1] = p[0];
            tile[32 + at] = p[1];
            tile[32 + at + 1] = p[2];
        }
    }
}

static int picReady(int i) {
    ExplainPic* pw = &sPic[i];
    if (pw->generation != portRemakeUiGeneration()) {
        pw->generation = portRemakeUiGeneration();
        if (pw->state == 1) {
            GXInvalidateTexAll();
        }
        pw->state = 0;
    }
    if (pw->state == 0) {
        const size_t bytes = (size_t)pw->w * (size_t)pw->h * 4;
        unsigned char* rgba = (unsigned char*)malloc(bytes);
        pw->state = -1;
        if (pw->mem == NULL) {
            pw->mem = malloc(bytes + 32);
            pw->tex = pw->mem != NULL ? (u8*)(((size_t)pw->mem + 31) & ~(size_t)31) : NULL;
        }
        if (rgba != NULL && pw->tex != NULL && portRemakeUiOwn(pw->name, pw->w, pw->h, rgba)) {
            toRgba8(rgba, pw->w, pw->h, pw->tex);
            GXInitTexObj(&pw->obj, pw->tex, (u16)pw->w, (u16)pw->h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&pw->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            pw->state = 1;
        }
        free(rgba);
    }
    return pw->state == 1;
}

/* the picture as it is, on the 2D camera, no depth */
static void picState(int i) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&sPic[i].obj, GX_TEXMAP0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
}

/* (x0, y0) lower left, (x1, y1) upper right; u, v of the picture (v 0 its top) */
static void quad(f32 x0, f32 y0, f32 x1, f32 y1, f32 u0, f32 u1, f32 v0, f32 v1) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(u0, v0);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(u0, v1);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(u1, v1);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(u1, v0);
}

/* ---- the layouts ---- */
static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

/* a bone's picture box in the layout's units, at rest (its place, scale and first shape's box); 0 when not there */
static int restBox(const PortRemakeLayout* l, const char* bone, f32* b) {
    float x, y, x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f, sx = 1.0f, sy = 1.0f;
    if (l == NULL || !portRemakeLayoutBone(l, bone, &x, &y) || !portRemakeLayoutBox(l, bone, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    portRemakeLayoutScale(l, bone, &sx, &sy);
    b[0] = x + x0 * sx;
    b[1] = y + y0 * sy;
    b[2] = x + x1 * sx;
    b[3] = y + y1 * sy;
    return 1;
}

/* one value of a bone in an animation at frame (fallback when there is none) */
static f32 animAt(const PortRemakeLayout* l, const char* anim, const char* bone, int value, f32 frame, f32 fallback) {
    float v;
    if (l == NULL || !portRemakeLayoutAnim(l, anim, bone, value, frame, &v)) {
        return fallback;
    }
    return v;
}

static f32 animLen(const PortRemakeLayout* l, const char* anim) {
    const int n = l != NULL ? portRemakeLayoutAnimFrames(l, anim) : -1;
    return n > 0 ? (f32)n : 0.0f;
}

int portRemakeExplainOn(void) {
    int i;
    if (gcLook("TTYD_REMAKE_GC_EXPLAIN") || !portRemakeTabsOn() || portRemakeLayout(L_EXPLAIN) == NULL) {
        return 0;
    }
    for (i = 0; i < P_COUNT; i++) {
        if (!picReady(i)) {
            return 0;
        }
    }
    return 1;
}

/* a layout point (x, y) to the 2D camera: the pages' scale, hanging from the frame's top */
static void to2d(f32 x, f32 y, f32* ox, f32* oy) {
    const f32 k = portRemakeMenuK();
    *ox = x * k;
    *oy = 240.0f - (540.0f - y) * k;
}

/* the last place asked for: IO's turn (radians, counter-clockwise) and IO's place from the box's middle (2D units) */
static f32 sTilt, sTiltX, sTiltY;

float portRemakeExplainTilt(float* dx, float* dy) {
    *dx = sTiltX;
    *dy = sTiltY;
    return sTilt;
}

int portRemakeExplainPlace(int phase, float t, float* box, float* text) {
    const PortRemakeLayout* l = portRemakeLayout(L_EXPLAIN);
    const PortRemakeLayout* c = portRemakeLayout(L_COMMON);
    float lx = 0.0f, ly = 0.0f, ex = 0.0f, ey = 0.0f, ix = 0.0f, iy = 0.0f;
    const char* anim = phase == 2 ? "#h4803ebe830d6bbb0" : "Wdw_Explain_In";
    f32 frames, f, dx, dy, w[4], tx[4], px, py;
    sTilt = 0.0f;
    if (!portRemakeExplainOn() || !restBox(l, "Wdw", w) || !restBox(l, "#h5114c5bef9fa5817", tx)) {
        return 0;
    }
    /* the window's root (IO) moved by its In / Out animation: still is In's last frame */
    frames = animLen(l, anim);
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    f = phase == 1 ? animLen(l, "Wdw_Explain_In") : t * frames;
    if (phase == 1) {
        anim = "Wdw_Explain_In";
    }
    portRemakeLayoutBone(l, "Export", &ex, &ey);
    portRemakeLayoutBone(l, "IO", &ix, &iy);
    dx = animAt(l, anim, "IO", 7, f, ix - ex) - (ix - ex);
    dy = animAt(l, anim, "IO", 8, f, iy - ey) - (iy - ey);
    /* where the Start menu puts the window */
    if (c != NULL) {
        portRemakeLayoutBone(c, "#hc79f726d236fa007", &lx, &ly);
    }
    dx += lx;
    dy += ly;
    to2d(w[0] + dx, w[1] + dy, &box[0], &box[1]);
    to2d(w[2] + dx, w[3] + dy, &box[2], &box[3]);
    to2d(tx[0] + dx, tx[1] + dy, &text[0], &text[1]);
    to2d(tx[2] + dx, tx[3] + dy, &text[2], &text[3]);
    /* as wide as the game's help box (500 units: the remake's window was much smaller beside it), its words with
       it; grown about its foot's middle, so it rises toward the page as the box did */
    {
        const f32 k = 500.0f / (box[2] - box[0]);
        if (k > 1.0f) {
            const f32 cx = 0.5f * (box[0] + box[2]), by = box[1];
            int i;
            for (i = 0; i < 4; i += 2) {
                box[i] = cx + (box[i] - cx) * k;
                text[i] = cx + (text[i] - cx) * k;
            }
            for (i = 1; i < 4; i += 2) {
                box[i] = by + (box[i] - by) * k;
                text[i] = by + (text[i] - by) * k;
            }
        }
    }
    /* The remake's own sheets end above its place and the window covers only their empty foot. The game's and
       Paper Cut's pages (Journal pages, Settings, Wardrobe, Multiplayer) reach lower, and their rows went under the
       window: there it hangs just over the page's bottom edge instead (as the game's box sits under its page),
       never off the screen's foot */
    f32 pageShift = 0.0f;
    {
        float pageBottom;
        if (portRemakePageBottom(&pageBottom) && box[3] - pageBottom > EXPLAIN_PAGE_OVERLAP_MAX) {
            f32 down = box[3] - pageBottom - EXPLAIN_PAGE_OVERLAP;
            if (box[1] - down < -236.0f) {
                down = box[1] + 236.0f;
            }
            if (down > 0.0f) {
                box[1] -= down;
                box[3] -= down;
                text[1] -= down;
                text[3] -= down;
                pageShift = down;
            }
        }
    }
    /* the In motion's wobble: IO turned about itself (its rotation's z: Euler, as the rest pose keeps w at 1), the
       window, words, icon and plate with it */
    sTilt = animAt(l, anim, "IO", 5, f, 0.0f);
    if (sTilt > -1e-4f && sTilt < 1e-4f) {
        sTilt = 0.0f; /* (at rest: the camera and the words' cut left alone) */
    }
    to2d(ix + dx, iy + dy, &px, &py);
    sTiltX = px - 0.5f * (box[0] + box[2]);
    sTiltY = (py - pageShift) - 0.5f * (box[1] + box[3]); /* (the pivot moves with the window) */
    return 1;
}

static void barPiece(const PortRemakeLayout* l, int pic, const char* bone, const f32* w, const float* box, f32 dy);

void portRemakeExplainDisp(const float* box, int pages) {
    const PortRemakeLayout* l = portRemakeLayout(L_EXPLAIN);
    const f32 k = portRemakeMenuK();
    f32 w[4], ex, ey, xs[4], ys[4];
    static const f32 us[4] = {0.0f, EXPLAIN_END_X, 1.0f - EXPLAIN_END_X, 1.0f};
    static const f32 vs[4] = {1.0f, 1.0f - EXPLAIN_END_Y, EXPLAIN_END_Y, 0.0f};
    int i, j;
    if (!portRemakeExplainOn() || !restBox(l, "Wdw", w)) {
        return;
    }
    /* the corners at the window's own size, the middle stretched to the box */
    ex = EXPLAIN_END_X * (w[2] - w[0]) * k;
    ey = EXPLAIN_END_Y * (w[3] - w[1]) * k;
    if (2.0f * ex > box[2] - box[0]) {
        ex = 0.5f * (box[2] - box[0]);
    }
    if (2.0f * ey > box[3] - box[1]) {
        ey = 0.5f * (box[3] - box[1]);
    }
    /* the scroll bar's shadow lies under the window (its depth in the layout) */
    if (pages > 1) {
        barPiece(l, P_RAIL_SDW, "Sdw", w, box, 0.0f);
    }
    xs[0] = box[0];
    xs[1] = box[0] + ex;
    xs[2] = box[2] - ex;
    xs[3] = box[2];
    ys[0] = box[1];
    ys[1] = box[1] + ey;
    ys[2] = box[3] - ey;
    ys[3] = box[3];
    picState(P_WDW);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            quad(xs[i], ys[j], xs[i + 1], ys[j + 1], us[i], us[i + 1], vs[j + 1], vs[j]);
        }
    }
}

/* a piece of the scroll bar: its rest box placed against the window's right edge and middle (the layout's), moved
 * (dx, dy) more in the layout's units */
static void barPiece(const PortRemakeLayout* l, int pic, const char* bone, const f32* w, const float* box, f32 dy) {
    const f32 k = portRemakeMenuK();
    f32 b[4];
    const f32 right = w[2], mid = 0.5f * (w[1] + w[3]);
    const f32 bx = box[2], by = 0.5f * (box[1] + box[3]);
    if (!restBox(l, bone, b)) {
        return;
    }
    picState(pic);
    quad(bx + (b[0] - right) * k, by + (b[1] + dy - mid) * k, bx + (b[2] - right) * k, by + (b[3] + dy - mid) * k,
         0.0f, 1.0f, 0.0f, 1.0f);
}

void portRemakeExplainScroll(const float* box, int page, int pages) {
    const PortRemakeLayout* l = portRemakeLayout(L_EXPLAIN);
    f32 w[4], sx = 0.0f, sy = 0.0f, nx = 0.0f, ny = 0.0f, move, f;
    (void)nx;
    if (pages < 2 || !portRemakeExplainOn() || !restBox(l, "Wdw", w)) {
        return;
    }
    page = page < 0 ? 0 : page >= pages ? pages - 1 : page;
    /* the knob down the rail: the scroll motion's frames spread over the pages */
    move = animLen(l, "#ha37f27afb92f3c9b");
    f = move * (f32)page / (f32)(pages - 1);
    portRemakeLayoutBone(l, "#h52f8f40858a2009d", &sx, &sy);
    portRemakeLayoutBone(l, "Nob", &nx, &ny);
    barPiece(l, P_RAIL, "Scroll", w, box, 0.0f);
    barPiece(l, P_KNOB, "Nob", w, box, animAt(l, "#ha37f27afb92f3c9b", "Nob", 8, f, ny - sy) - (ny - sy));
}

/* ---- Paper Cut's own pages on the remake's page ---- */
int portRemakePaperPageBox(float x, float y, float* box) {
    const PortRemakeLayout* l = portRemakeLayout(L_SETTING);
    f32 b[4];
    if (gcLook("TTYD_REMAKE_GC_PCPAGES") || !portRemakeTabsOn() || !restBox(l, "#h60f5d41369f5f6db", b)) {
        return 0;
    }
    to2d(b[0], b[1], &box[0], &box[1]);
    to2d(b[2], b[3], &box[2], &box[3]);
    box[0] += x;
    box[2] += x;
    box[1] += y;
    box[3] += y;
    /* (the game's page inside it: Paper Cut's rows are laid out on that) */
    box[0] = box[0] < x - 285.0f ? box[0] : x - 285.0f;
    box[2] = box[2] > x + 285.0f ? box[2] : x + 285.0f;
    box[1] = box[1] < y + 18.0f - 160.0f ? box[1] : y + 18.0f - 160.0f;
    box[3] = box[3] > y + 18.0f + 160.0f ? box[3] : y + 18.0f + 160.0f;
    return 1;
}
