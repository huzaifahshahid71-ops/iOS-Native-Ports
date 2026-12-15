// Coin speech bubble (CoinFukidashi, fukidashi: speech balloon) showing a number; bobs up and down and fades in and out.
#include "eff/eff_batfukidashi.h"
#include "driver/dispdrv.h"
#include "manager/fontmgr.h"
#include "memory.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <stdio.h>
#ifdef TARGET_PC
#include "wide_x.h" /* mirror mode: the count reads as it is */
#include "port/remake_icons.h" /* portRemakeHealBlockDisp: the remake's Info_HealBlock balloon */
#endif
#ifdef TARGET_PC /* PC port: the header's prototypes are skipped on PC (these are static here) */
static void effCoinFukidashiMain(EffectEntry* effect);
static void effCoinFukidashiDisp(CameraId cameraId, EffectEntry* effect);
#endif

typedef struct EffCoinFukidashiWork {
    s32 type;     // 0x0
    Vec position; // 0x4
    f32 offsetY;  // 0x10, bounce
    s32 number;   // 0x14
    f32 scale;    // 0x18
    s32 alpha;    // 0x1C
    s32 timer;    // 0x20, counts down while fading out
    u32 frame;    // 0x24
#ifdef TARGET_PC
    s32 age; // frames since it appeared (the remake balloon's In animation)
#endif
} EffCoinFukidashiWork;

// bounce offsets (hundredths of a unit), one per frame
static u8 offset_tbl[] = {
    0x28, 0x23, 0x1E, 0x19, 0x14, 0x0F, 0x0A, 0x06, 0x02, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x04,
    0x06, 0x08, 0x0A, 0x0C, 0x0F, 0x11, 0x14, 0x16, 0x19, 0x1C, 0x1E, 0x21, 0x23, 0x25, 0x28, 0x28,
    0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28,
    0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28
};

/**
 * Spawns the coin price bubble at (x, y, z) showing `number`; duration <= 0 keeps it until soft-deleted.
 * Spawned by coin blocks (evt_mobj.c).
 */
EffectEntry* effCoinFukidashiEntry(s32 type, s32 number, s32 duration, f32 x, f32 y, f32 z) {
    EffectEntry* effect;
    EffCoinFukidashiWork* work;

    effect = effEntry();
    PORT_REMAKE_FX(type, x, y, z, 1.0f, effect);
    effect->type = "CoinFukidashi";
    effect->count = 1;
    work = __memAlloc(HEAP_EFFECT, sizeof(EffCoinFukidashiWork) * effect->count);
    effect->userdata = work;
    effect->callback = effCoinFukidashiMain;
    effect->flags |= EFFECT_FLAG_SOFT_DELETE;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->offsetY = 0.0f;
    work->scale = 1.0f;
    work->number = number;
    if (duration <= 0) {
        work->timer = 1000;
    } else {
        work->timer = duration;
    }
    work->frame = 0;
    work->alpha = 0;
#ifdef TARGET_PC
    work->age = 0;
#endif
    return effect;
}

/**
 * Per frame: fades in (+16 alpha), bobs along offset_tbl (61-frame loop),
 * and fades out over 16 frames once the duration runs out or a soft delete was requested.
 */
static void effCoinFukidashiMain(EffectEntry* effect) {
    EffCoinFukidashiWork* work = effect->userdata;
    Vec position;

    position = (Vec){work->position.x, work->position.y, work->position.z};

    // soft delete: start fading out
    if (effect->flags & EFFECT_FLAG_DELETE_REQUESTED) {
        effect->flags &= ~EFFECT_FLAG_DELETE_REQUESTED;
        work->timer = 16;
    }
    if (work->timer < 1000) {
        work->timer--;
    }
    if (work->timer < 16) {
        work->alpha = work->timer * 16;
    } else {
        work->alpha += 16;
        if (work->alpha > 255) {
            work->alpha = 255;
        }
    }
    if (work->timer < 0) {
        effDelete(effect);
        return;
    }
#ifdef TARGET_PC
    if (work->age < 1000) {
        work->age++;
    }
#endif
    work->offsetY = offset_tbl[work->frame] / 100.0f;
    work->frame++;
    if (work->frame >= 61) {
        work->frame = 0;
    }
    dispEntry(CAMERA_3D, dispCalcZ(&position), 2, (DispCallback)effCoinFukidashiDisp, effect);
}

/** Draws the camera-facing bubble sprite (texture 0x25) and then the number printed inside it. */
static void effCoinFukidashiDisp(CameraId cameraId, EffectEntry* effect) {
    CameraEntry* camera;
    EffCoinFukidashiWork* work;
    s32 alpha;
    f32 width, height, textWidth;
    Mtx mtx;
    Mtx scale;
    Mtx rot;
    char text[64];
    GXTexObj texObj;
#ifdef TARGET_PC
    int readable;
#endif

    camera = camGetPtr(cameraId);
    work = effect->userdata;
    alpha = work->alpha;
#ifdef TARGET_PC
    /* the remake's own balloon (Info_HealBlock) with the remake menus on: its In animation as it appears, its Out (the
     * In backwards) over the first 8 of the game's 16 fading frames; it keeps the game's bob. Mirror mode turns it
     * whole, so the coin and the price read as they are */
    {
        const s32 inFrame = work->age < 8 ? work->age : 8;
        const s32 outFrame = work->timer < 16 ? (work->timer > 8 ? work->timer - 8 : 0) : 8;
        Mtx model;
        int mirror;
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXRotRad(rot, 'y', MTXDegToRad(-camera->viewYaw));
        PSMTXConcat(mtx, rot, model);
        mirror = portMirrorReadable(model);
        PSMTXTrans(mtx, 0.0f, work->offsetY, 0.0f);
        PSMTXConcat(model, mtx, model);
        PSMTXScale(scale, work->scale, work->scale, work->scale);
        PSMTXConcat(model, scale, model);
        PSMTXConcat(camera->view, model, mtx);
        if (portRemakeHealBlockDisp(mtx, work->number, inFrame < outFrame ? inFrame : outFrame, 0xFF)) {
            portMirrorReadableEnd(mirror);
            return;
        }
        portMirrorReadableEnd(mirror);
    }
#endif

    // bubble
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    effGetTexObj(0x25, &texObj);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetChanMatColor(GX_COLOR0A0, (GXColor){0xFF, 0xFF, 0xFF, alpha});
    PSMTXTrans(mtx, work->position.x, work->position.y + work->offsetY, work->position.z);
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXRotRad(rot, 'y', MTXDegToRad(-camGetPtr(cameraId)->viewYaw));
    PSMTXConcat(mtx, scale, mtx);
    PSMTXConcat(mtx, rot, mtx);
    PSMTXConcat(camera->view, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    width = 0.4f * GXGetTexObjWidth(&texObj);
    height = 0.4f * GXGetTexObjHeight(&texObj);
    GXPosition3f32(-width / 2, height, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(width / 2, height, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(width / 2, 0.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-width / 2, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();

    // number text, centered in the bubble
    sprintf(text, "%d", work->number);
    textWidth = work->scale * FontGetMessageWidth(text) / 3.0f;
    PSMTXTrans(mtx, -textWidth / 2, -28.0f, 0.0f);
    PSMTXScale(scale, work->scale / 3.0f, work->scale / 3.0f, work->scale / 3.0f);
    PSMTXConcat(mtx, scale, scale);
    PSMTXTrans(mtx, textWidth / 2, 28.0f, 0.0f);
    PSMTXConcat(scale, mtx, scale);
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(rot, 'y', MTXDegToRad(-camGetPtr(cameraId)->viewYaw));
    PSMTXConcat(mtx, rot, rot);
#ifdef TARGET_PC
    readable = portMirrorReadable(rot); /* mirror mode: the count reads as it is (include/wide_x.h) */
#endif
    PSMTXTrans(mtx, 3.0f, 34.0f + work->offsetY, 0.0f);
    PSMTXConcat(rot, mtx, mtx);
    PSMTXConcat(mtx, scale, mtx);
    FontDrawStart_alpha(alpha);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    FontDrawStringMtx(mtx, text);
#ifdef TARGET_PC
    portMirrorReadableEnd(readable);
#endif
}

/* gen_eff_layouts.py: begin */
#ifdef TARGET_PC
/* The f32 words of this file's effect data: the only words the in-between frames above 60 Hz blend
 * (port/src/aurora/interp_regions_aurora.c). Written by tools/port/gen_eff_layouts.py from the structs. */
#include "port/eff_layout.h"
static const PortEffRun sEffRuns_EffCoinFukidashiWork[] = {
    {offsetof(EffCoinFukidashiWork, position), PORT_EFF_WORDS(EffCoinFukidashiWork, position), 1, 0},
    {offsetof(EffCoinFukidashiWork, offsetY), PORT_EFF_WORDS(EffCoinFukidashiWork, offsetY), 1, 0},
    {offsetof(EffCoinFukidashiWork, scale), PORT_EFF_WORDS(EffCoinFukidashiWork, scale), 1, 0},
#ifdef TARGET_PC
#endif
    {0, 0, 0, 0},
};
static const PortEffLayout sEffLayouts[] = {
    {effCoinFukidashiMain, sizeof(EffCoinFukidashiWork), PORT_EFF_ELEMS_COUNT, sEffRuns_EffCoinFukidashiWork},
};
PORT_EFF_LAYOUTS(sEffLayouts)
#endif
/* gen_eff_layouts.py: end */
