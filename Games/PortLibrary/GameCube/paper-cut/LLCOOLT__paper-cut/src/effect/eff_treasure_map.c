// Treasure map: plays the EFF_treasure_map model animation at a point and fades out when removed.
#include "eff/eff_treasure_map.h"
#include "driver/animdrv.h"
#include "driver/dispdrv.h"
#include "mario/mariost.h"
#include "memory.h"
#include <dolphin/mtx.h>

static void effTreasureMapDisp(CameraId cameraId, EffectEntry* effect);
static void effTreasureMapMain(EffectEntry* effect);

/**
 * Spawns the treasure map at (x, y, z); the map model is shown until the effect is removed.
 * Caller: evt_eff "treasure_map".
 */
EffectEntry* effTreasureMapEntry(s32 type, f32 x, f32 y, f32 z) {
    EffectEntry* effect;
    EffTreasureMapWork* work;

    effect = effEntry();
    PORT_REMAKE_FX(type, x, y, z, 1.0f, effect);
    effect->type = "Treasure_Map";
    effect->count = 1;
    work = __memAlloc(HEAP_EFFECT, sizeof(EffTreasureMapWork));
    effect->userdata = work;
    effect->callback = effTreasureMapMain;
    effect->flags |= EFFECT_FLAG_SOFT_DELETE;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->timer = 1000;
    work->alpha = 255;
    work->scale = 1.0f;
    work->rotY = 0.0f;
    work->poseId = -1;
    work->cameraId = CAMERA_3D;
    return effect;
}

/** Waits for the EFF_treasure_map group, starts its animation, and on soft delete fades alpha out over 16 frames. */
static void effTreasureMapMain(EffectEntry* effect) {
    EffTreasureMapWork* work = effect->userdata;
    Vec position;
    BOOL inBattle;

    position = (Vec){work->position.x, work->position.y, work->position.z};
    inBattle = gp->inBattle != 0;

    if (work->poseId == -1) {
        if (!animGroupBaseAsync("EFF_treasure_map", inBattle, NULL)) {
            return;
        }
        work->poseId = animPoseEntry("EFF_treasure_map", (u32)inBattle);
        animPoseSetAnim(work->poseId, "Z_1", TRUE);
    }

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
    }
    if (work->timer < 0) {
        if (work->poseId != -1) {
            animPoseRelease(work->poseId);
        }
        effDelete(effect);
        return;
    }
    work->frame++;
    dispEntry(work->cameraId, dispCalcZ(&position), 2, (DispCallback)effTreasureMapDisp, effect);
}

/** Draws the map twice: first a larger brown copy as an outline, then the normal one on top. */
static void effTreasureMapDisp(CameraId cameraId, EffectEntry* effect) {
    EffTreasureMapWork* work = effect->userdata;
    Mtx trans;
    Mtx scale;
    Mtx rot;
    Mtx mtx;
    f32 s;
    s32 i;

    camGetPtr(cameraId);
    if (work->poseId != -1) {
        // draw a brown, slightly larger outline first, then the map itself
        for (i = 0; i < 2; i++) {
            s = 1.1f * work->scale;
            if (i == 0) {
                PSMTXTrans(trans, work->position.x, work->position.y, work->position.z);
                PSMTXScale(scale, 1.06f * s, 1.06f * s, 1.06f * s);
                PSMTXRotRad(rot, 'y', MTXDegToRad(work->rotY));
                PSMTXConcat(trans, scale, mtx);
                PSMTXConcat(mtx, rot, mtx);
                animPoseSetMaterialFlagOn(work->poseId, ANIM_MATERIAL_FLAG_EVT_COLOR);
                animPoseSetMaterialEvtColor(work->poseId, (GXColor){0x2E, 0x1B, 0x08, work->alpha});
            } else {
                PSMTXTrans(trans, work->position.x, work->position.y, work->position.z);
                PSMTXScale(scale, s, s, s);
                PSMTXRotRad(rot, 'y', MTXDegToRad(work->rotY));
                PSMTXConcat(trans, scale, mtx);
                PSMTXConcat(mtx, rot, mtx);
                animPoseSetMaterialFlagOn(work->poseId, ANIM_MATERIAL_FLAG_EVT_COLOR);
                animPoseSetMaterialEvtColor(work->poseId, (GXColor){0xFF, 0xFF, 0xFF, work->alpha});
            }
            animPoseMain(work->poseId);
            animPoseDrawMtx(work->poseId, mtx, 1, 0.0f, 10.0f);
            animPoseDrawMtx(work->poseId, mtx, 2, 0.0f, 10.0f);
            animPoseDrawMtx(work->poseId, mtx, 3, 0.0f, 10.0f);
        }
    }
}

/* gen_eff_layouts.py: begin */
#ifdef TARGET_PC
/* The f32 words of this file's effect data: the only words the in-between frames above 60 Hz blend
 * (port/src/aurora/interp_regions_aurora.c). Written by tools/port/gen_eff_layouts.py from the structs. */
#include "port/eff_layout.h"
static const PortEffRun sEffRuns_EffTreasureMapWork[] = {
    {offsetof(EffTreasureMapWork, position), PORT_EFF_WORDS(EffTreasureMapWork, position), 1, 0},
    {offsetof(EffTreasureMapWork, scale), PORT_EFF_WORDS(EffTreasureMapWork, scale), 1, 0},
    {offsetof(EffTreasureMapWork, rotY), PORT_EFF_WORDS(EffTreasureMapWork, rotY), 1, 0},
    {0, 0, 0, 0},
};
static const PortEffLayout sEffLayouts[] = {
    {effTreasureMapMain, sizeof(EffTreasureMapWork), PORT_EFF_ELEMS_ONE, sEffRuns_EffTreasureMapWork},
};
PORT_EFF_LAYOUTS(sEffLayouts)
#endif
/* gen_eff_layouts.py: end */
