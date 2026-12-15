/* Remake menus and windows: Peach's dance button bubbles (port/include/port/remake_peachfuki.h). The sizes are the
 * player's own dance layout's boxes (the bubble's, its base's and the letter's), the letter's colour its button's
 * material in the layout's default state; the pictures are the set's tec_* (remake_ui_table_w3b.inc). */
#include "port/remake_peachfuki.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "driver/camdrv.h"

#include <dolphin/gx.h>
#include <stdlib.h>

#define L_TEC "ui/event/#h3a2af46e01ddb76e.bfres.zst"
/* the remake's pixels to the game icon's units (its 40-unit button): Paper Cut's pick, so the ring is a little wider
 * than the game's bubble (64 units) and the disc a little smaller than the game's button */
#define TEC_K 0.3f
/* the game's button icon's middle above its origin (a 40 x 40 icon stands on it) */
#define ICON_MID_Y 20.0f

enum { P_FRAME, P_BASE_A, P_BASE_A_OFF, P_A, P_BASE_B, P_BASE_B_OFF, P_B, P_BASE_X, P_BASE_X_OFF, P_X, P_COUNT };
typedef struct {
    const char* name;
    int w, h;
    u8* tex;
    void* mem;
    GXTexObj obj;
    int state; /* 0 not looked for yet, 1 ready, -1 none */
    int generation;
} TecPic;
static TecPic sPic[P_COUNT] = {
    [P_FRAME] = {"tec_frame", 120, 120},
    [P_BASE_A] = {"tec_base_a", 60, 60},
    [P_BASE_A_OFF] = {"tec_base_a_off", 60, 60},
    [P_A] = {"tec_a", 32, 32},
    [P_BASE_B] = {"tec_base_b", 60, 60},
    [P_BASE_B_OFF] = {"tec_base_b_off", 60, 60},
    [P_B] = {"tec_b", 32, 32},
    [P_BASE_X] = {"tec_base_x", 60, 60},
    [P_BASE_X_OFF] = {"tec_base_x_off", 60, 60},
    [P_X] = {"tec_x", 32, 32},
};

/* the layout's sizes (remake pixels) and the letters' colours, read once */
static f32 sRing, sBase, sLetter;
static GXColor sInk[3]; /* X, A, B as the game's types */
static int sLayState;    /* 0 not read, 1 ready, -1 none */

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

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
    TecPic* p = &sPic[i];
    if (p->generation != portRemakeUiGeneration()) {
        p->generation = portRemakeUiGeneration();
        if (p->state == 1) {
            GXInvalidateTexAll();
        }
        p->state = 0;
    }
    if (p->state == 0) {
        const size_t bytes = (size_t)p->w * (size_t)p->h * 4;
        unsigned char* rgba = (unsigned char*)malloc(bytes);
        p->state = -1;
        if (p->mem == NULL) {
            p->mem = malloc(bytes + 32);
            p->tex = p->mem != NULL ? (u8*)(((size_t)p->mem + 31) & ~(size_t)31) : NULL;
        }
        if (rgba != NULL && p->tex != NULL && portRemakeUiOwn(p->name, p->w, p->h, rgba)) {
            toRgba8(rgba, p->w, p->h, p->tex);
            GXInitTexObj(&p->obj, p->tex, (u16)p->w, (u16)p->h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&p->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            p->state = 1;
        }
        free(rgba);
    }
    return p->state == 1;
}

static GXColor matInk(const PortRemakeLayout* l, const char* material) {
    f32 v[3] = {1.0f, 1.0f, 1.0f};
    int c;
    for (c = 0; c < 3; c++) {
        if (!portRemakeLayoutMatAnim(l, "#h06c2420fad90b1a2", material, "diffuse", c, 0.0f, &v[c])) {
            v[c] = 1.0f;
        }
        v[c] = v[c] < 0.0f ? 0.0f : v[c] > 1.0f ? 1.0f : v[c];
    }
    return (GXColor){(u8)(v[0] * 255.0f + 0.5f), (u8)(v[1] * 255.0f + 0.5f), (u8)(v[2] * 255.0f + 0.5f), 0xFF};
}

static int tecLayout(void) {
    if (sLayState == 0) {
        const PortRemakeLayout* l = portRemakeLayout(L_TEC);
        f32 a0 = 0, a1 = 0, b0 = 0, b1 = 0, c0 = 0, c1 = 0;
        sLayState = -1;
        if (l != NULL && portRemakeLayoutBox(l, "#h32f3f90d2b20d013", &a0, NULL, &a1, NULL) &&
            portRemakeLayoutBox(l, "#h35f7d25e97cedcac", &b0, NULL, &b1, NULL) && portRemakeLayoutBox(l, "A_1", &c0, NULL, &c1, NULL) &&
            a1 > a0 && b1 > b0 && c1 > c0) {
            sRing = a1 - a0;
            sBase = b1 - b0;
            sLetter = c1 - c0;
            sInk[0] = matInk(l, "#hda261aae90fa1bbb");
            sInk[1] = matInk(l, "#hda2601ae90f9f140");
            sInk[2] = matInk(l, "#hda2604ae90f9f659");
            sLayState = 1;
        }
    }
    return sLayState == 1;
}

int portRemakePeachBubbleOn(void) {
    int i;
    if (gcLook("TTYD_REMAKE_GC_DANCE") || !tecLayout()) {
        return 0;
    }
    for (i = 0; i < P_COUNT; i++) {
        if (!picReady(i)) {
            return 0;
        }
    }
    return 1;
}

/* a picture over the square of side s about (0, ICON_MID_Y), times c, depth tested (not written) */
static void tecQuad(int i, f32 s, GXColor c) {
    const f32 h = s / 2.0f;
    GXSetTevKColor(GX_KCOLOR0, c);
    GXLoadTexObj(&sPic[i].obj, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-h, ICON_MID_Y + h, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-h, ICON_MID_Y - h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(h, ICON_MID_Y - h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(h, ICON_MID_Y + h, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXEnd();
}

int portRemakePeachBubbleDisp(int cameraId, Mtx m, int type, int missed) {
    static const int kBase[3] = {P_BASE_X, P_BASE_A, P_BASE_B};
    static const int kLetter[3] = {P_X, P_A, P_B};
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    Mtx v;
    int t = type < 0 || type > 2 ? 2 : type;
    if (!portRemakePeachBubbleOn()) {
        return 0;
    }
    PSMTXConcat(camGetPtr((CameraId)cameraId)->view, m, v);
    GXLoadPosMtxImm(v, 0);
    GXSetCurrentMtx(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, white);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    /* the ring, the disc (lit, or out on a missed step), the letter in its colour */
    tecQuad(P_FRAME, sRing * TEC_K, white);
    tecQuad(kBase[t] + (missed ? 1 : 0), sBase * TEC_K, white);
    tecQuad(kLetter[t], sLetter * TEC_K, sInk[t]);
    return 1;
}
