/* Remake menus and windows: the action commands' light track (port/include/port/remake_actrack.h). The picture is
 * the set's "ac_track" (remake_ui_table.inc, action command track row: the player's own gauge meter's
 * frame cut to its frame, its channel filled with the meter's back), made at Prepare. */
#include "port/remake_actrack.h"
#include "port/remake_icons.h"
#include "driver/camdrv.h"

#include <dolphin/gx.h>
#include <stdlib.h>

/* the picture as the set makes it: the cut (598 x 129 of the remake's pixels) at half size, whole 4 x 4 blocks */
#define TRACK_W 300
#define TRACK_H 64
/* its rounded ends: half its height (the cut's 129) of its width (598), kept as they are */
#define TRACK_END_U (64.5f / 598.0f)
/* drawn this tall over the game's 24-unit pieces (its channel then holds the game's 24-unit lights), and this far past
 * the end pieces' outer edges (the rounded ends round the first and last lights) */
#define TRACK_DRAW_H 36.0f
#define TRACK_PAST 4.0f

static u8* sTex;
static void* sMem;
static GXTexObj sObj;
static int sState; /* 0 not looked for yet, 1 ready, -1 none */
static int sGeneration = -1;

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

static int trackReady(void) {
    if (sGeneration != portRemakeUiGeneration()) {
        sGeneration = portRemakeUiGeneration();
        if (sState == 1) {
            GXInvalidateTexAll();
        }
        sState = 0;
    }
    if (sState == 0) {
        const size_t bytes = (size_t)TRACK_W * (size_t)TRACK_H * 4;
        unsigned char* rgba = (unsigned char*)malloc(bytes);
        sState = -1;
        if (sMem == NULL) {
            sMem = malloc(bytes + 32);
            sTex = sMem != NULL ? (u8*)(((size_t)sMem + 31) & ~(size_t)31) : NULL;
        }
        if (rgba != NULL && sTex != NULL && portRemakeUiOwn("ac_track", TRACK_W, TRACK_H, rgba)) {
            toRgba8(rgba, TRACK_W, TRACK_H, sTex);
            GXInitTexObj(&sObj, sTex, TRACK_W, TRACK_H, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&sObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            sState = 1;
        }
        free(rgba);
    }
    return sState == 1;
}

/* the picture as it is, on the 2D camera, no depth */
static void trackState(void) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&sObj, GX_TEXMAP0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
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

int portRemakeAcTrackDisp(float x0, float x1, float y) {
    const f32 mid = y + 12.0f, top = mid + TRACK_DRAW_H / 2.0f, bottom = mid - TRACK_DRAW_H / 2.0f;
    const f32 left = x0 - 8.0f - TRACK_PAST, right = x1 + 8.0f + TRACK_PAST;
    f32 end = TRACK_DRAW_H * 0.5f; /* (the ends are half the cut's height wide) */
    f32 px[4], tu[4];
    int i;
    if (gcLook("TTYD_REMAKE_GC_ACTRACK") || x1 < x0 || !trackReady()) {
        return 0;
    }
    if (end > (right - left) / 2.0f) {
        end = (right - left) / 2.0f;
    }
    px[0] = left;
    px[1] = left + end;
    px[2] = right - end;
    px[3] = right;
    tu[0] = 0.0f;
    tu[1] = TRACK_END_U;
    tu[2] = 1.0f - TRACK_END_U;
    tu[3] = 1.0f;
    trackState();
    GXBegin(GX_QUADS, GX_VTXFMT0, 4 * 3);
    for (i = 0; i < 3; i++) {
        GXPosition3f32(px[i], top, 0.0f);
        GXTexCoord2f32(tu[i], 0.0f);
        GXPosition3f32(px[i], bottom, 0.0f);
        GXTexCoord2f32(tu[i], 1.0f);
        GXPosition3f32(px[i + 1], bottom, 0.0f);
        GXTexCoord2f32(tu[i + 1], 1.0f);
        GXPosition3f32(px[i + 1], top, 0.0f);
        GXTexCoord2f32(tu[i + 1], 0.0f);
    }
    GXEnd();
    return 1;
}
