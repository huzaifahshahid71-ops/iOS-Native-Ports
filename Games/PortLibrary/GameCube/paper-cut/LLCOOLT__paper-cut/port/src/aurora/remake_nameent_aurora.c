/* Remake menus and windows: the name entry in the remake's keyboard (port/include/port/remake_nameent.h). Paper Cut
 * keeps none of the remake's numbers here: each place, box, colour and motion is asked of the player's own
 * keyboard window (the sheet, its keyboard's ground, the name's field and title, the End question's screen), key
 * (a key) and button (a button) layouts by bone, material and animation name
 * (port/include/port/remake_layout.h); the pictures are the set's (remake_ui_table.inc "name entry" rows, made at
 * Prepare from the player's files). The keys stand as the remake's keyboard places them: three blocks of five
 * columns from each block's first key place, a column and a row as far apart as the first block's next column and
 * next row places are from its first, its Decide button on the window's button place. Layouts are in the remake's 1920 x 1080 units from the screen's middle, y up;
 * drawn at the Start menu pages' scale (portRemakeMenuK) about the name entry's middle. */
#include "port/remake_nameent.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "driver/camdrv.h"

#include <dolphin/gx.h>
#include <dolphin/vi.h>
#include <stdlib.h>
#include <string.h>

#define L_KB "ui/cmn/#h204a79e8a1363e99.bfres.zst"
#define L_KEY "ui/cmn/#hbeec19afe89cb715.bfres.zst"
#define L_BTN "ui/cmn/#hf499c1ed06ed243f.bfres.zst"

/* Paper Cut's picks where the game has more than the remake's keyboard: the side buttons (the kana's two, Back and
 * Done: the remake has one Decide button at its full size, as big as two rows) as near that size as four still fit a
 * row apart: the button's face (82 high) at this share stays clear of the next row's (77 apart), its
 * shadow tucked under the button below, and the stack lowered by SIDE_DROP so the top button clears the keys above
 * it (its last one ends where the remake's Decide button does); the End question's Yes and No (the remake asks with its A / B key hint) as
 * buttons this big, this far under the screen's key hint and each other (remake units) */
#define SIDE_SCALE 0.8f
#define SIDE_DROP 25.0f
#define ANSWER_SCALE 0.7f
#define ANSWER_DROP 45.0f
#define ANSWER_STEP 105.0f
/* the name's letters (the field's text material is white) in the
 * shops' brown, as the remake's other cream fields */
static const unsigned char kInk[4] = {0x46, 0x32, 0x22, 0xFF};

/* ---- the set's pictures (kUiOwn rows), each asked of the set at the size given (whole 4 x 4 blocks) ---- */
typedef struct {
    const char* name;
    int w, h;
    u8* tex; /* GX RGBA8 (32-aligned in mem) */
    void* mem;
    GXTexObj obj;
    int state; /* 0 not looked for yet, 1 ready, -1 none */
    int generation;
} KbPic;

enum {
    P_SHEET,
    P_BG,
    P_SCREEN,
    P_INPUT,
    P_INPUT_GLOW,
    P_TITLE,
    P_CURSOR,
    P_KEY,
    P_KEY_LIGHT,
    P_KEY_PUSH,
    P_BTN,
    P_BTN_LIGHT,
    P_BTN_PUSH,
    P_COUNT
};
static KbPic sPic[P_COUNT] = {
    [P_SHEET] = {"kb_sheet", 880, 512},
    [P_BG] = {"kb_bg", 752, 368},
    [P_SCREEN] = {"kb_screen", 780, 772},
    [P_INPUT] = {"kb_input", 480, 132},
    [P_INPUT_GLOW] = {"kb_input_glow", 480, 132},
    [P_TITLE] = {"kb_title", 388, 72},
    [P_CURSOR] = {"kb_cursor", 48, 32},
    [P_KEY] = {"kb_key", 56, 56},
    [P_KEY_LIGHT] = {"kb_key_light", 56, 60},
    [P_KEY_PUSH] = {"kb_key_push", 56, 56},
    [P_BTN] = {"kb_btn", 200, 132},
    [P_BTN_LIGHT] = {"kb_btn_light", 200, 52},
    [P_BTN_PUSH] = {"kb_btn_push", 192, 44},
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
    KbPic* pw = &sPic[i];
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

/* the picture times a share of it (alpha 0-1), on the 2D camera, no depth; add: lit onto what is under it */
static void picState(int i, f32 alpha, int add) {
    const u8 a = (u8)(alpha <= 0.0f ? 0.0f : alpha >= 1.0f ? 255.0f : alpha * 255.0f);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, add ? GX_BL_ONE : GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumIndStages(0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&sPic[i].obj, GX_TEXMAP0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, (GXColor){0xFF, 0xFF, 0xFF, a});
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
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

/* a bone's first shape's box in the layout's units about the bone (its scale applied); 0 when not there */
static int shapeBox(const PortRemakeLayout* l, const char* bone, f32* b) {
    float x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f, sx = 1.0f, sy = 1.0f;
    if (l == NULL || !portRemakeLayoutBox(l, bone, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    portRemakeLayoutScale(l, bone, &sx, &sy);
    b[0] = x0 * sx;
    b[1] = y0 * sy;
    b[2] = x1 * sx;
    b[3] = y1 * sy;
    return 1;
}

/* a bone's place at rest ((0, 0) when not there) */
static void bonePt(const PortRemakeLayout* l, const char* bone, f32* x, f32* y) {
    float bx = 0.0f, by = 0.0f;
    if (l != NULL) {
        portRemakeLayoutBone(l, bone, &bx, &by);
    }
    *x = bx;
    *y = by;
}

/* a bone's picture box at rest, moved (dx, dy), in the layout's units */
static int restBox(const PortRemakeLayout* l, const char* bone, f32 dx, f32 dy, f32* b) {
    f32 x, y;
    if (!shapeBox(l, bone, b)) {
        return 0;
    }
    bonePt(l, bone, &x, &y);
    b[0] += x + dx;
    b[2] += x + dx;
    b[1] += y + dy;
    b[3] += y + dy;
    return 1;
}

static f32 animAt(const PortRemakeLayout* l, const char* anim, const char* bone, int value, f32 frame, f32 fallback) {
    float v;
    if (l == NULL || !portRemakeLayoutAnim(l, anim, bone, value, frame, &v)) {
        return fallback;
    }
    return v;
}

static f32 matAt(const PortRemakeLayout* l, const char* anim, const char* material, const char* param, f32 frame,
                 f32 fallback) {
    float v;
    if (l == NULL || !portRemakeLayoutMatAnim(l, anim, material, param, 0, frame, &v)) {
        return fallback;
    }
    return v;
}

static f32 animLen(const PortRemakeLayout* l, const char* anim) {
    const int n = l != NULL ? portRemakeLayoutAnimFrames(l, anim) : -1;
    return n > 0 ? (f32)n : 0.0f;
}

/* a material's text colour (its diffuse times its opacity), else c as given */
static void inkOf(const PortRemakeLayout* l, const char* material, unsigned char* c) {
    float d[4] = {1.0f, 1.0f, 1.0f, 1.0f}, o[3] = {1.0f, 1.0f, 1.0f};
    int i;
    if (l == NULL || portRemakeLayoutParam(l, material, "diffuse", d, 4) < 3) {
        return;
    }
    portRemakeLayoutParam(l, material, "opacity", o, 3);
    for (i = 0; i < 3; i++) {
        c[i] = (u8)(d[i] * 255.0f + 0.5f);
    }
    c[3] = (u8)(o[0] * 255.0f + 0.5f);
}

int portRemakeNameEntOn(void) {
    int i;
    if (gcLook("TTYD_REMAKE_GC_NAMEENT") || portRemakeLayout(L_KB) == NULL || portRemakeLayout(L_KEY) == NULL ||
        portRemakeLayout(L_BTN) == NULL) {
        return 0;
    }
    for (i = 0; i < P_COUNT; i++) {
        if (!picReady(i)) {
            return 0;
        }
    }
    return 1;
}

static f32 kOf(void) {
    return portRemakeMenuK();
}

/* ---- where the keys stand (layout units) ---- */
typedef struct {
    f32 org[3][2]; /* each block's first key */
    f32 dx, dy;    /* a column, a row */
    f32 dec[2];    /* the Decide button */
} Grid;

static int gridOf(Grid* g) {
    const PortRemakeLayout* l = portRemakeLayout(L_KB);
    f32 x12, y12, x13, y13;
    if (l == NULL) {
        return 0;
    }
    bonePt(l, "#h2e0dd752a4f006e4", &g->org[0][0], &g->org[0][1]);
    bonePt(l, "#h214122bae1a6d1a9", &g->org[1][0], &g->org[1][1]);
    bonePt(l, "#h214121bae1a6cff6", &g->org[2][0], &g->org[2][1]);
    bonePt(l, "#h2e0dda52a4f00bfd", &x12, &y12);
    bonePt(l, "#h2e0dd952a4f00a4a", &x13, &y13);
    bonePt(l, "#h94565801d379ce12", &g->dec[0], &g->dec[1]);
    g->dx = x12 - g->org[0][0];
    g->dy = y13 - g->org[0][1];
    return g->dx > 1.0f && g->dy < -1.0f;
}

/* the key unit's origin (its Lct on the keyboard) for the game's cell */
static void keyOrigin(const Grid* g, int col, int row, f32* x, f32* y) {
    int b = col / 5;
    b = b > 2 ? 2 : b;
    *x = g->org[b][0] + g->dx * (f32)(col - b * 5);
    *y = g->org[b][1] + g->dy * (f32)row;
}

/* a side button's origin (its Ctrl): the Decide button's column, the row's height */
static void sideOrigin(const Grid* g, int row, f32* x, f32* y) {
    *x = g->dec[0];
    *y = g->org[2][1] + g->dy * (f32)row - SIDE_DROP;
}

static void answerOrigin(int i, f32* x, f32* y) {
    const PortRemakeLayout* l = portRemakeLayout(L_KB);
    f32 hx, hy;
    bonePt(l, "#h18ee31b52f94c509", &hx, &hy);
    *x = 0.0f;
    *y = hy - ANSWER_DROP - ANSWER_STEP * (f32)i;
}

int portRemakeNameEntCell(int col, int row, int side, float* x, float* y, float* hw, float* hh) {
    Grid g;
    f32 ox, oy, b[4], s = 1.0f;
    const PortRemakeLayout* l = portRemakeLayout(side ? L_BTN : L_KEY);
    const f32 k = kOf();
    if (!portRemakeNameEntOn() || !gridOf(&g) || !restBox(l, side ? "Btn" : "#h3e66b953daed81cb", 0.0f, 0.0f, b)) {
        return 0;
    }
    if (side) {
        sideOrigin(&g, row, &ox, &oy);
        s = SIDE_SCALE;
        /* (the button's picture holds its shadow under it: the button is its face's box) */
        restBox(l, "#h5c347daa91ffe20c", 0.0f, 0.0f, b);
    } else {
        keyOrigin(&g, col, row, &ox, &oy);
    }
    *x = (ox + s * 0.5f * (b[0] + b[2])) * k;
    *y = (oy + s * 0.5f * (b[1] + b[3])) * k;
    if (hw != NULL) {
        *hw = s * 0.5f * (b[2] - b[0]) * k;
    }
    if (hh != NULL) {
        *hh = s * 0.5f * (b[3] - b[1]) * k;
    }
    return 1;
}

int portRemakeNameEntAnswer(int i, float* x, float* y, float* hw, float* hh) {
    f32 ox, oy, b[4];
    const f32 k = kOf();
    if (!portRemakeNameEntOn() || !restBox(portRemakeLayout(L_BTN), "#h5c347daa91ffe20c", 0.0f, 0.0f, b)) {
        return 0;
    }
    answerOrigin(i, &ox, &oy);
    *x = (ox + ANSWER_SCALE * 0.5f * (b[0] + b[2])) * k;
    *y = (oy + ANSWER_SCALE * 0.5f * (b[1] + b[3])) * k;
    if (hw != NULL) {
        *hw = ANSWER_SCALE * 0.5f * (b[2] - b[0]) * k;
    }
    if (hh != NULL) {
        *hh = ANSWER_SCALE * 0.5f * (b[3] - b[1]) * k;
    }
    return 1;
}

int portRemakeNameEntBounds(float* x0, float* y0, float* x1, float* y1) {
    f32 b[4];
    const f32 k = kOf();
    if (!portRemakeNameEntOn() || !restBox(portRemakeLayout(L_KB), "BG", 0.0f, 0.0f, b)) {
        return 0;
    }
    *x0 = b[0] * k;
    *y0 = b[1] * k;
    *x1 = b[2] * k;
    *y1 = b[3] * k;
    return 1;
}

/* the last press: which, and when (retrace count) */
static int sPressCol = -1, sPressRow = -1, sPressSide;
static u32 sPressAt;

void portRemakeNameEntPress(int col, int row, int side) {
    sPressCol = col;
    sPressRow = row;
    sPressSide = side;
    sPressAt = VIGetRetraceCount();
}

/* frames into the press motion of this cell (-1: none running) */
static f32 pressFrame(int col, int row, int side, const char* anim) {
    const PortRemakeLayout* l = portRemakeLayout(side ? L_BTN : L_KEY);
    const f32 n = animLen(l, anim) > 0.0f ? animLen(l, anim) : (f32)portRemakeLayoutMatAnimFrames(l, anim);
    const f32 f = (f32)(VIGetRetraceCount() - sPressAt);
    if (col != sPressCol || row != sPressRow || side != sPressSide || n <= 0.0f || f > n) {
        return -1.0f;
    }
    return f;
}

/* a layout box (units, about (0, 0)) at origin (ox, oy) times s, to the 2D camera, as a picture's quad */
static void boxQuad(const f32* b, f32 ox, f32 oy, f32 s, f32 v0, f32 v1) {
    const f32 k = kOf();
    quad((ox + s * b[0]) * k, (oy + s * b[1]) * k, (ox + s * b[2]) * k, (oy + s * b[3]) * k, 0.0f, 1.0f, v0, v1);
}

static void boxText(const f32* b, f32 ox, f32 oy, f32 s, f32 h, int sdw, const unsigned char* c, f32 alpha,
                    const char* str) {
    const f32 k = kOf();
    unsigned char ca[4];
    ca[0] = c[0];
    ca[1] = c[1];
    ca[2] = c[2];
    ca[3] = (u8)((f32)c[3] * (alpha < 0.0f ? 0.0f : alpha > 1.0f ? 1.0f : alpha));
    portRemakeMenuBoxText((ox + s * b[0]) * k, (oy + s * b[1]) * k, (ox + s * b[2]) * k, (oy + s * b[3]) * k, 0,
                          h * s, sdw, ca, str);
}

/* one key: the unit at (ox, oy), chosen or not, its word */
static void keyDraw(f32 ox, f32 oy, int sel, f32 press, const char* word) {
    const PortRemakeLayout* l = portRemakeLayout(L_KEY);
    f32 b[4], s = 1.0f, push = 0.0f, light;
    unsigned char ink[4] = {0x00, 0x00, 0x00, 0xB3};
    if (press >= 0.0f) {
        s = animAt(l, "#h0c5699e644fee856", "Btn", 0, press, 1.0f);
        push = matAt(l, "#h0c5699e644fee856", "#h963a1fe4a28ba65e", "opacity", press, 0.0f);
    }
    light = matAt(l, sel ? "#ha9ad5c474939ba66" : "#h561056618fd4d803", "#h4fbd747980f15b8b", "opacity", 0.0f,
                  sel ? 1.0f : 0.0f);
    if (restBox(l, "#h3e66b953daed81cb", 0.0f, 0.0f, b)) {
        picState(P_KEY, 1.0f, 0);
        boxQuad(b, ox, oy, s, 0.0f, 1.0f);
        if (push > 0.0f) {
            picState(P_KEY_PUSH, push, 0);
            boxQuad(b, ox, oy, s, 0.0f, 1.0f);
        }
    }
    if (light > 0.0f && restBox(l, "Light", 0.0f, 0.0f, b)) {
        picState(P_KEY_LIGHT, light, 0);
        boxQuad(b, ox, oy, s, 0.0f, 1.0f);
    }
    if (word != NULL && word[0] != '\0' && restBox(l, "#h90e0f7042ec88099", 0.0f, 0.0f, b)) {
        inkOf(l, "#h37dc9709d9bf15ec", ink);
        boxText(b, ox, oy, s, 0.9f * (b[3] - b[1]), 0, ink, 1.0f, word);
    }
}

/* one button: the button layout at (ox, oy) times scale, chosen or not, its word, alpha */
static void buttonDraw(f32 ox, f32 oy, f32 scale, int sel, f32 press, const char* word, f32 alpha) {
    const PortRemakeLayout* l = portRemakeLayout(L_BTN);
    f32 b[4], s = scale, push = 0.0f, light;
    unsigned char ink[4] = {0xEB, 0xEB, 0xEB, 0xFF};
    light = matAt(l, sel ? "#h3debf34162783728" : "#h1cbf8ba615f88e9d", "#h72dc8ed8be444250", "opacity",
                  0.0f, sel ? 1.0f : 0.0f);
    if (press >= 0.0f) {
        s = scale * animAt(l, "#h02e2d8d315a48dc4", "Ctrl", 0, press, 1.0f);
        push = matAt(l, "#h02e2d8d315a48dc4", "#hc050b5e670611338", "opacity", press, 0.0f);
        light = matAt(l, "#h02e2d8d315a48dc4", "#h72dc8ed8be444250", "opacity", press, light);
    }
    /* the picture's two faces, one over the other: the plain one on top, the chosen one under it */
    if (restBox(l, "Btn", 0.0f, 0.0f, b)) {
        picState(P_BTN, alpha, 0);
        boxQuad(b, ox, oy, s, sel ? 0.5f : 0.0f, sel ? 1.0f : 0.5f);
    }
    if (light > 0.0f && restBox(l, "#h2a1ac50b153aab0c", 0.0f, 0.0f, b)) {
        picState(P_BTN_LIGHT, light * alpha, 1);
        boxQuad(b, ox, oy, s, 0.0f, 1.0f);
    }
    if (push > 0.0f && restBox(l, "#h5c347daa91ffe20c", 0.0f, 0.0f, b)) {
        picState(P_BTN_PUSH, push * alpha, 0);
        boxQuad(b, ox, oy, s, 0.0f, 1.0f);
    }
    if (word != NULL && word[0] != '\0' && restBox(l, "#h0eeff8395f744358", 0.0f, 0.0f, b)) {
        inkOf(l, "#h21686546fc315f74", ink);
        boxText(b, ox, oy, s, 0.9f * (b[3] - b[1]), 1, ink, alpha, word);
    }
}

/* a picture over a keyboard window bone's box, moved (dx, dy) */
static void sheetPic(int pic, const char* bone, f32 dx, f32 dy, f32 alpha, int add, f32 v0, f32 v1) {
    f32 b[4];
    if (alpha > 0.0f && restBox(portRemakeLayout(L_KB), bone, dx, dy, b)) {
        picState(pic, alpha, add);
        boxQuad(b, 0.0f, 0.0f, 1.0f, v0, v1);
    }
}

void portRemakeNameEntDisp(const PortRemakeNameEnt* d) {
    const PortRemakeLayout* l = portRemakeLayout(L_KB);
    const u32 now = VIGetRetraceCount();
    Grid g;
    f32 m, inF, b[4], fx[4], ox, oy, iy, ix, scx, scy, glow, pulse, loop;
    unsigned char white[4] = {0xFF, 0xFF, 0xFF, 0xFF};
    char buf[4];
    int col, row, i, sideSel;
    if (d == NULL || !portRemakeNameEntOn() || !gridOf(&g)) {
        return;
    }
    m = d->mask < 0.0f ? 0.0f : d->mask > 1.0f ? 1.0f : d->mask;
    inF = m * animLen(l, "#h343e45e17c193210");
    sideSel = d->state == 0 && d->cursorX >= 10 && d->cursorY >= d->sideRow0;
    /* the keyboard's ground, its keys, the side buttons */
    sheetPic(P_BG, "BG", 0.0f, 0.0f, 1.0f, 0, 0.0f, 1.0f);
    for (row = 0; row < 9; row++) {
        for (col = 0; col < d->cols && col < 15; col++) {
            const char* c = d->table != NULL ? d->table[row * d->cols + col] : NULL;
            if (c == NULL || (col >= 10 && row >= d->sideRow0)) {
                continue;
            }
            keyOrigin(&g, col, row, &ox, &oy);
            keyDraw(ox, oy, d->state == 0 && !sideSel && col == d->cursorX && row == d->cursorY,
                    pressFrame(col, row, 0, "#h0c5699e644fee856"), c);
        }
    }
    for (row = d->sideRow0; row < 8; row++) {
        sideOrigin(&g, row, &ox, &oy);
        buttonDraw(ox, oy, SIDE_SCALE, sideSel && d->cursorY == row, pressFrame(10, row, 1, "#h02e2d8d315a48dc4"),
                   d->sideWords != NULL ? d->sideWords[row - 4] : NULL, 1.0f);
    }
    /* the End question's screen over the keyboard: its picture's dark half wiped in as the screen's way in
     * scrolls it (its lower half is clear) */
    if (m > 0.0f) {
        sheetPic(P_SCREEN, "#hc8432562e89177c1", 0.0f, 0.0f, 1.0f, 0, 0.5f * (1.0f - m), 1.0f - 0.5f * m);
    }
    /* the sheet round it all */
    sheetPic(P_SHEET, "Sheet", 0.0f, 0.0f, 1.0f, 0, 0.0f, 1.0f);
    /* the title: its plate, under the name's field (Paper Cut's pick: at rest the remake's plate reaches under the
     * field's left end; the field is kept whole), its words in the part showing */
    sheetPic(P_TITLE, "#h3586d5bc4ffedc49", 0.0f, 0.0f, 1.0f - m, 0, 0.0f, 1.0f);
    if (d->prompt != NULL && restBox(l, "Txt_Title", 0.0f, 0.0f, b) && restBox(l, "#h2ab662e6ea8fff19", 0.0f, 0.0f, fx)) {
        f32 tb[4];
        tb[0] = b[0];
        tb[1] = b[1];
        tb[2] = b[2] < fx[0] - 20.0f ? b[2] : fx[0] - 20.0f;
        tb[3] = b[3];
        inkOf(l, "#hb6281fbaeaf969d2", white);
        boxText(tb, 0.0f, 0.0f, 1.0f, 0.9f * (b[3] - b[1]), 0, white, 1.0f - m, d->prompt);
        white[0] = white[1] = white[2] = white[3] = 0xFF;
    }
    /* the name's field: moved down onto the screen by Screen_In, breathing by Select_Loop while typing */
    iy = animAt(l, "#h343e45e17c193210", "#hf83dd2b809be3eb0", 8, inF, 0.0f);
    ix = animAt(l, "#h343e45e17c193210", "#hf83dd2b809be3eb0", 7, inF, 0.0f);
    loop = (f32)(now % 100u);
    pulse = d->state == 0 ? animAt(l, "#hcc383bc5ec21a145", "Input", 0, loop, 1.0f) : 1.0f;
    glow = d->state == 0 ? matAt(l, "#hcc383bc5ec21a145", "#h6bad9d1d19819723", "opacity", loop, 0.0f) : 0.0f;
    bonePt(l, "Input", &scx, &scy);
    if (restBox(l, "#h2ab662e6ea8fff19", ix - scx, iy - scy, b)) {
        picState(P_INPUT, 1.0f, 0);
        boxQuad(b, scx, scy, pulse, 0.0f, 1.0f);
        if (glow > 0.0f) {
            picState(P_INPUT_GLOW, glow, 0);
            boxQuad(b, scx, scy, pulse, 0.0f, 1.0f);
        }
    }
    for (i = 0; i < 8 && d->name != NULL; i++) {
        static const char* const kWord[8] = {"#h67177a82ccdc7838", "#h67177d82ccdc7d51", "#h67177c82ccdc7b9e",
                                             "#h67177f82ccdc80b7", "#h67177e82ccdc7f04", "#h67178182ccdc841d",
                                             "#h67178082ccdc826a", "#h67177382ccdc6c53"};
        const int n = d->wide ? 2 : 1;
        if ((int)strlen(d->name) < (i + 1) * n) {
            break;
        }
        memcpy(buf, d->name + i * n, (size_t)n);
        buf[n] = '\0';
        if (restBox(l, kWord[i], ix - scx, iy - scy, b)) {
            boxText(b, scx, scy, pulse, 0.9f * (b[3] - b[1]), 0, kInk, 1.0f, buf);
        }
    }
    /* the letter's arrow under the place the next letter goes, bobbing as its cursor animation */
    if (d->state == 0 && m <= 0.0f) {
        static const char* const kWord[8] = {"#h67177a82ccdc7838", "#h67177d82ccdc7d51", "#h67177c82ccdc7b9e",
                                             "#h67177f82ccdc80b7", "#h67177e82ccdc7f04", "#h67178182ccdc841d",
                                             "#h67178082ccdc826a", "#h67177382ccdc6c53"};
        const int at = d->nameLen < 0 ? 0 : d->nameLen > 7 ? 7 : d->nameLen;
        f32 wx, wy, cx, cy, bob;
        /* (the arrow stands under the first letter; its parent rests at no offset) */
        bonePt(l, kWord[at], &wx, &wy);
        bonePt(l, "#h67177a82ccdc7838", &cx, &cy);
        bob = animAt(l, "#h44b3d2f25ae75bea", "#had31a4e80d976335", 8, (f32)(now % 40u), 0.0f);
        sheetPic(P_CURSOR, "#h2ea6999629b58c94", wx - cx, bob, 1.0f, 0, 0.0f, 1.0f);
    }
    /* the End question: its words over the field (the question pane moved by Screen_In), Yes and No under it */
    if (m > 0.0f) {
        f32 sx0, sy0, qy;
        bonePt(l, "Screen", &sx0, &sy0);
        qy = animAt(l, "#h343e45e17c193210", "#h77246477abb6b44d", 8, inF, 0.0f);
        if (d->question != NULL && shapeBox(l, "#h77246477abb6b44d", b)) {
            inkOf(l, "#hf43867f9a08f9629", white);
            boxText(b, sx0, sy0 + qy, 1.0f, 0.9f * (b[3] - b[1]), 0, white, m, d->question);
        }
        for (i = 0; i < 2; i++) {
            answerOrigin(i, &ox, &oy);
            buttonDraw(ox, oy, ANSWER_SCALE, d->state == 100 && d->confirmSel == i,
                       pressFrame(i, 100, 1, "#h02e2d8d315a48dc4"), i == 0 ? d->yes : d->no, m);
        }
    }
}
