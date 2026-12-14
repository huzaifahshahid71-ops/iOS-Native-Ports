/* The theatre frame (port/include/port/theatre_frame.h): its pictures, the pieces' places on a side, and the
 * frame's own bars drawn in the 2D camera (widescreen_aurora.c's mattes). The window's bars are drawn by
 * port/settings/features/theatre_frame.cpp with the same pieces (portTheatreFrameSide). */
#include "port/theatre_frame.h"
#include "port/art_recipe.h"
#include "port/labs.h"
#include "port/settings.h"
#include "driver/camdrv.h"
#include <dolphin/gx.h>
#include <SDL3/SDL.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int portTheatreFrameOn(void) {
    static int* sKey;
    if (sKey == NULL) {
        sKey = portSettingsDeclare("theatre_frame", 0, 0, 1);
    }
    return portLabOn("theatre_frame") && sKey != NULL && *sKey != 0;
}

/* --- the pictures (theatre_frame.recipe): each PNG as straight RGBA and as a GX RGBA8 texture, once --- */

static const char* const kPaths[3] = {"art/theatre/curtain.png", "art/theatre/valance.png", "art/theatre/trim.png"};

static struct {
    unsigned char* rgba; /* straight, top row first */
    void* gx;            /* GX_TF_RGBA8, 4x4 tiles */
    int w, h;
    int tried;
} sPic[3];

/* rgba as GX RGBA8: each 4x4 tile 32 bytes of alpha-red pairs, then 32 of green-blue */
static void* toGx(const unsigned char* rgba, int w, int h) {
    const int tw = (w + 3) / 4, th = (h + 3) / 4;
    unsigned char* out = (unsigned char*)calloc((size_t)tw * th, 64);
    int tx, ty, x, y;
    if (out == NULL) {
        return NULL;
    }
    for (ty = 0; ty < th; ty++) {
        for (tx = 0; tx < tw; tx++) {
            unsigned char* tile = out + ((size_t)ty * tw + tx) * 64;
            for (y = 0; y < 4; y++) {
                for (x = 0; x < 4; x++) {
                    const int px = tx * 4 + x, py = ty * 4 + y, k = y * 4 + x;
                    const unsigned char* p = px < w && py < h ? rgba + ((size_t)py * w + px) * 4 : NULL;
                    tile[k * 2] = p != NULL ? p[3] : 0;
                    tile[k * 2 + 1] = p != NULL ? p[0] : 0;
                    tile[32 + k * 2] = p != NULL ? p[1] : 0;
                    tile[32 + k * 2 + 1] = p != NULL ? p[2] : 0;
                }
            }
        }
    }
    return out;
}

static void load(int k) {
    unsigned int size = 0;
    const void* png;
    SDL_Surface* s;
    SDL_Surface* c;
    int y;
    sPic[k].tried = 1;
    if ((png = portArtAssetData(kPaths[k], &size)) == NULL) {
        return;
    }
    s = SDL_LoadPNG_IO(SDL_IOFromConstMem(png, size), true);
    if (s == NULL) {
        return;
    }
    c = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(s);
    if (c == NULL) {
        return;
    }
    sPic[k].rgba = (unsigned char*)malloc((size_t)c->w * c->h * 4);
    if (sPic[k].rgba != NULL) {
        for (y = 0; y < c->h; y++) {
            memcpy(sPic[k].rgba + (size_t)y * c->w * 4, (const unsigned char*)c->pixels + (size_t)y * c->pitch,
                   (size_t)c->w * 4);
        }
        sPic[k].w = c->w;
        sPic[k].h = c->h;
        sPic[k].gx = toGx(sPic[k].rgba, c->w, c->h);
    }
    SDL_DestroySurface(c);
}

const unsigned char* portTheatreFramePicture(int k, int* w, int* h) {
    if (k < 0 || k > 2) {
        return NULL;
    }
    if (!sPic[k].tried) {
        load(k);
    }
    *w = sPic[k].w;
    *h = sPic[k].h;
    return sPic[k].rgba;
}

static int havePictures(void) {
    int k, w, h;
    for (k = 0; k < 3; k++) {
        if (portTheatreFramePicture(k, &w, &h) == NULL || sPic[k].gx == NULL) {
            return 0;
        }
    }
    return 1;
}

/* --- the pieces on one side --- */

/* the swag's height and the trim's width on a side w wide and height high (the caller's units) */
static void pieceSizes(float w, float height, float unit, float* valanceOut, float* trimOut) {
    float valance = w * 0.8f, trim = w * 0.1f;
    if (valance < 36.0f * unit) {
        valance = 36.0f * unit;
    }
    if (valance > 110.0f * unit) {
        valance = 110.0f * unit;
    }
    if (valance > height * 0.3f) {
        valance = height * 0.3f;
    }
    if (trim < 5.0f * unit) {
        trim = 5.0f * unit;
    }
    if (trim > 12.0f * unit) {
        trim = 12.0f * unit;
    }
    if (trim > w * 0.5f) {
        trim = w * 0.5f;
    }
    *valanceOut = valance;
    *trimOut = trim;
}

void portTheatreFrameInsets(float w, float height, float unit, float* top, float* inner) {
    float valance = 0.0f, trim = 0.0f;
    if (w >= 1.0f && height >= 1.0f) {
        pieceSizes(w, height, unit, &valance, &trim);
    }
    *top = valance;
    *inner = trim;
}

void portTheatreFrameSide(float inner, float outer, float top, float bottom, float unit, PortTheatreQuad fn,
                          void* user) {
    const float dir = outer >= inner ? 1.0f : -1.0f;  /* outwards */
    const float down = bottom >= top ? 1.0f : -1.0f;  /* (the caller's y: up in the 2D camera, down in a window) */
    const float w = fabsf(outer - inner), height = fabsf(bottom - top);
    float valance, trim, len, at;
    if (w < 1.0f || height < 1.0f) {
        return;
    }
    pieceSizes(w, height, unit, &valance, &trim);
    {
        /* the curtain: lit from the stage (lighter at the inner edge), the footlights warm at its foot */
        const float xy[8] = {inner, top, outer, top, outer, bottom, inner, bottom};
        const float uv[8] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f};
        const unsigned col[4] = {0xE6E6E6FFu, 0x8C8C8CFFu, 0xA48A6CFFu, 0xFFE2AEFFu};
        fn(user, 0, xy, uv, col);
    }
    {
        /* the footlights' glow up from the foot (no picture: shading only) */
        const float glow = height * 0.18f;
        const float xy[8] = {inner, bottom - down * glow, outer, bottom - down * glow, outer, bottom, inner, bottom};
        const float uv[8] = {0};
        const unsigned col[4] = {0xFFD27800u, 0xFFD27800u, 0xFFD27838u, 0xFFD27870u};
        fn(user, -1, xy, uv, col);
    }
    /* the trim down the inner edge: the fringe band turned upright, its tassels toward the picture, tiled */
    len = trim * 120.0f / 28.0f;
    for (at = 0.0f; at < height - 0.01f; at += len) {
        const float end = at + len < height ? at + len : height;
        const float u1 = (end - at) / len;
        const float y0 = top + down * at, y1 = top + down * end;
        const float xo = inner + dir * trim;
        const float xy[8] = {inner, y0, xo, y0, xo, y1, inner, y1};
        const float uv[8] = {0.0f, 1.0f, 0.0f, 0.0f, u1, 0.0f, u1, 1.0f};
        const unsigned col[4] = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
        fn(user, 2, xy, uv, col);
    }
    {
        /* the swag over the top, a little past the trim */
        const float xy[8] = {inner - dir * trim * 0.2f, top, outer, top, outer, top + down * valance,
                             inner - dir * trim * 0.2f, top + down * valance};
        const float uv[8] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f};
        const unsigned col[4] = {0xFFFFFFFFu, 0xD0D0D0FFu, 0xD0D0D0FFu, 0xFFFFFFFFu};
        fn(user, 1, xy, uv, col);
    }
}

/* --- the frame's own bars, in the 2D camera --- */

static void gxQuad(void* user, int tex, const float xy[8], const float uv[8], const unsigned col[4]) {
    int i;
    (void)user;
    if (tex >= 0) {
        GXTexObj obj;
        GXInitTexObj(&obj, sPic[tex].gx, (u16)sPic[tex].w, (u16)sPic[tex].h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP,
                     GX_FALSE);
        GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&obj, GX_TEXMAP0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    } else {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(xy[i * 2], xy[i * 2 + 1], 0.0f);
        GXColor1u32(col[i]);
        GXTexCoord2f32(uv[i * 2], uv[i * 2 + 1]);
    }
    GXEnd();
}

int portTheatreFrameMattes(const float in[2], const float out[2], const int on[2]) {
    const GXColor black = {0, 0, 0, 255};
    int s;
    static int sLogged;
    if (!portTheatreFrameOn() || !havePictures()) {
        return 0;
    }
    if (!sLogged) {
        sLogged = 1;
        printf("[theatre] the frame in the picture's own bars (%s)\n", on[0] && on[1] ? "both sides" : "one side");
        fflush(stdout);
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, black);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (s = 0; s < 2; s++) {
        if (on[s]) {
            /* (black first under it all: the trim's gaps and the swag's clear foot show black, as the bars) */
            const float xy[8] = {in[s], 260.0f, out[s], 260.0f, out[s], -260.0f, in[s], -260.0f};
            const float uv[8] = {0};
            const unsigned col[4] = {0x000000FFu, 0x000000FFu, 0x000000FFu, 0x000000FFu};
            gxQuad(NULL, -1, xy, uv, col);
            portTheatreFrameSide(in[s], out[s], 240.0f, -240.0f, 1.0f, gxQuad, NULL);
        }
    }
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    return 1;
}

/* --- the screening room's curtains, over the whole picture --- */

/* (no pictures: the cloth plain, the picture's own pieces' places kept) */
static void plainQuad(void* user, int tex, const float xy[8], const float uv[8], const unsigned col[4]) {
    unsigned c[4];
    int i;
    (void)uv;
    for (i = 0; i < 4; i++) {
        const unsigned a = col[i] & 0xFFu;
        const unsigned shade = (col[i] >> 24) & 0xFFu; /* (the lighting's red: how lit the corner is) */
        c[i] = tex == 0   ? (((0x70u * shade / 255u) << 24) | ((0x10u * shade / 255u) << 16) |
                           ((0x14u * shade / 255u) << 8) | a)
               : tex == 1 ? (0x5A0C10u << 8) | a
               : tex == 2 ? (0xB08A3Cu << 8) | a
                          : col[i];
    }
    gxQuad(user, -1, xy, uv, c);
}

void portTheatreFrameCurtains(float shut, float half) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    const GXColor black = {0, 0, 0, 255};
    const float s = shut <= 0.0f ? 0.0f : shut >= 1.0f ? 1.0f : shut * shut * (3.0f - 2.0f * shut); /* eased */
    const float outer = half + 8.0f;
    const float meet = (half + 6.0f) * (1.0f - s); /* (each side's inner edge: past the middle a little when shut) */
    const PortTheatreQuad fn = havePictures() ? gxQuad : plainQuad;
    int side;
    if (s <= 0.0f || cam == NULL) {
        return;
    }
    GXLoadPosMtxImm(cam->view, 0);
    GXSetCurrentMtx(0);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, black);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    {
        /* the house lights down behind them: the picture dims as they close, black once they meet */
        const unsigned a = (unsigned)(s * 255.0f);
        const float xy[8] = {-outer, 260.0f, outer, 260.0f, outer, -260.0f, -outer, -260.0f};
        const float uv[8] = {0};
        const unsigned col[4] = {a, a, a, a};
        gxQuad(NULL, -1, xy, uv, col);
    }
    for (side = 0; side < 2; side++) {
        const float x = side == 0 ? -1.0f : 1.0f;
        portTheatreFrameSide(x * meet, x * outer, 240.0f, -240.0f, 1.0f, fn, NULL);
    }
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
}
