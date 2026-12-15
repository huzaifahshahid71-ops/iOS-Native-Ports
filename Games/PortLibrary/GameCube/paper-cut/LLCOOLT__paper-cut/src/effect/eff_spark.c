// Spark: five electric sparks burst outward in a ring around a point, repeating; type 0/1 set the sequence length.
// Used for the electrified status in battle.
#include "eff/eff_spark.h"
#include "driver/dispdrv.h"
#include "memory.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "libc_decls.h"

static void effSparkDisp(CameraId cameraId, EffectEntry* effect);
static void effSparkMain(EffectEntry* effect);

typedef struct EffSparkParticle {
    s32 type;    // 0x0
    f32 x;       // 0x4
    f32 y;       // 0x8
    f32 z;       // 0xC
    f32 velX;    // 0x10
    f32 velY;    // 0x14
    f32 destX;   // 0x18
    f32 destY;   // 0x1C
    s32 seq;     // 0x20
    f32 angle;   // 0x24
    s32 life;    // 0x28
    s32 counter; // 0x2C
    s32 alpha;   // 0x30
    f32 scale;   // 0x34
} EffSparkParticle;

typedef struct EffSparkWork {
    s32 type;                 // 0x0
    f32 x;                    // 0x4
    f32 y;                    // 0x8
    f32 z;                    // 0xC
    f32 velX;                 // 0x10, header mirrors EffSparkParticle
    f32 velY;                 // 0x14
    f32 destX;                // 0x18
    f32 destY;                // 0x1C
    s32 seq;                  // 0x20
    f32 angle;                // 0x24
    s32 life;                 // 0x28
    s32 counter;              // 0x2C
    s32 alpha;                // 0x30
    f32 scale;                // 0x34
    EffSparkParticle part[5]; // 0x38
} EffSparkWork;

/** Length in frames of one spark cycle: 24 for type 0, 12 for type 1. */
static s32 max_seq_num[2] = {24, 12};
/** Spark size per frame of a type 0 cycle: full size briefly, then shrinking away. */
static f32 scale_data[24] = {
    0.9f, 1.0f, 1.0f, 0.9f, 0.85f, 0.8f, 0.75f, 0.7f, 0.65f, 0.6f, 0.55f, 0.5f,
    0.45f, 0.4f, 0.35f, 0.3f, 0.25f, 0.2f, 0.15f, 0.1f, 0.05f, 0.03f, 0.02f, 0.01f,
};
/** Spark alpha per frame of a type 0 cycle, fully opaque after the first frame. */
static u8 a_data[24] = { 0xFA, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                         0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
/** Spark size per frame of the shorter type 1 cycle. */
static f32 scale_data2[12] = {0.9f, 1.0f, 1.0f, 0.9f, 0.8f, 0.7f, 0.6f, 0.5f, 0.4f, 0.3f, 0.2f, 0.1f};
/** Spark alpha per frame of the type 1 cycle. */
static u8 a_data2[12] = {0xFA, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

/**
 * Spawns the spark ring at (x, y, z).
 * `type` 0 or 1 picks the sequence length (24 or 12 frames);
 * the five sparks start with staggered sequence counters. The battle status code shows it for electrified units.
 */
EffectEntry* effSparkEntry(s32 type, f32 x, f32 y, f32 z) {
    EffectEntry* effect;
    EffSparkWork* work;
    s32 i;
    f32 f;

    effect = effEntry();
    PORT_REMAKE_FX(type, x, y, z, 1.0f, effect);
    effect->type = "Spark";
    effect->count = 6;
    work = __memAlloc(HEAP_EFFECT, 0x150);
    effect->userdata = work;
    effect->callback = effSparkMain;
    effect->flags |= EFFECT_FLAG_SOFT_DELETE;
    work->type = type;
    work->counter = 0;
    work->life = 1000;
    work->alpha = 255;
    work->x = x;
    work->y = y;
    work->z = z;
    work->scale = 0.9f;
    {
        EffSparkParticle* p = work->part;
        f = max_seq_num[type] / 2.0f;
        for (i = 1; i < 6; i++, p++) {
            p->seq = -1.0f - f * (i & 1);
        }
    }
    return effect;
}

/**
 * Advances each spark's sequence: at frame 0 it starts 16 units from the centre on its own angle,
 * moves outward with decaying velocity and follows the scale/alpha tables. Soft delete fades the whole effect.
 */
static void effSparkMain(EffectEntry* effect) {
    EffSparkParticle* p = effect->userdata;
    s32 i;
    s32 type;
    u8 alpha;
    s32 counter;
    s32 prio;
    Vec position;
    f32 a, b, rad, ang;

    position = (Vec){p->x, p->y, p->z};
    type = p->type;
    alpha = p->alpha;
    if (effect->flags & EFFECT_FLAG_DELETE_REQUESTED) {
        effect->flags &= ~EFFECT_FLAG_DELETE_REQUESTED;
        p->life = 16;
    }
    if (p->life < 1000) {
        p->life--;
    }
    if (p->life < 0) {
        effDelete(effect);
        return;
    }
    if (p->life < 16) {
        p->alpha = p->life * 16;
    }
    p->counter++;
    counter = p->counter;
    p++;
    switch (type) {
        case 0:
            a = 0.1f;
            b = 0.2f;
            break;
        default:
            a = 0.2f;
            b = a;
            break;
    }
    for (i = 1; i < effect->count; i++, p++) {
        p->seq++;
        if (p->seq >= max_seq_num[type]) {
            p->seq = 0;
        }
        if (p->seq < 0) {
            continue;
        }
        if (p->seq == 0) {
            ang = 360.0f * i / (effect->count - 1);
            rad = 6.2831855f * ang / 360.0f;
            p->x = 16.0f * (f32)sin(rad);
            p->y = 16.0f * (f32)cos(rad);
            p->velX = p->x * a;
            p->velY = p->y * a;
            p->destX = 0.0f;
            p->destY = 0.0f;
            p->angle = -ang;
            p->scale = 1.0f;
        }
        switch (type) {
            case 0:
                p->alpha = a_data[p->seq];
                p->scale = scale_data[p->seq];
                break;
            default:
                p->alpha = a_data2[p->seq];
                p->scale = scale_data2[p->seq];
                break;
        }
        if ((counter & 1) == (i & 1)) {
            p->x += p->velX;
            p->y += p->velY;
        } else {
            p->x += 0.2f * p->velX;
            p->y += 0.2f * p->velY;
        }
        p->velX += b * (p->destX - p->velX);
        p->velY += b * (p->destY - p->velY);
    }
    prio = 1;
    if (alpha != 255) {
        prio = 2;
    }
    dispEntry(CAMERA_3D, dispCalcZ(&position), prio, (DispCallback)effSparkDisp, effect);
}

/** Draws each active spark as a camera-facing textured quad rotated to its angle. */
static void effSparkDisp(CameraId cameraId, EffectEntry* effect) {
    EffSparkParticle* p = effect->userdata;
    CameraEntry* camera;
    GXTexObj texObj;
    Mtx mtx2;
    Mtx mtx;
    Mtx rot;
    Mtx scale;
    Mtx base;
    s32 i;
    s32 alpha;
    f32 size;

    camera = camGetPtr(cameraId);
    alpha = p->alpha;
    effGetTexObj(0x1C, &texObj);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    PSMTXTrans(mtx, p->x, p->y, p->z);
    PSMTXScale(scale, p->scale, p->scale, p->scale);
    PSMTXRotRad(rot, 'y', MTXDegToRad(-camGetPtr(cameraId)->viewYaw));
    PSMTXConcat(mtx, rot, base);
    PSMTXConcat(base, scale, base);

    size = 16.0f;

    for (i = 1, p++; i < effect->count; i++, p++) {
        if (p->seq < 0) {
            continue;
        }
        PSMTXRotRad(rot, 'z', MTXDegToRad(p->angle));
        PSMTXScale(scale, p->scale, p->scale, p->scale);
        PSMTXTrans(mtx, p->x, p->y, 0.0f);
        PSMTXConcat(mtx, rot, mtx2);
        PSMTXConcat(mtx2, scale, mtx2);
        PSMTXConcat(base, mtx2, mtx2);
        PSMTXConcat(camera->view, mtx2, mtx2);
        GXLoadPosMtxImm(mtx2, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXSetChanMatColor(GX_COLOR0A0, (GXColor){0xFF, 0xFF, 0xFF, (alpha * p->alpha) >> 8});
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-size / 2, size / 2, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(size / 2, size / 2, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(size / 2, -size / 2, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-size / 2, -size / 2, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXEnd();
    }
}

#ifdef TARGET_PC
/* (eff_spark.h) each spark's sequence runs once: the even ones start at once, the odd ones half a cycle later, so
   1.5 cycles; the last 16 frames fade (effSparkMain's life < 16), then effSparkMain deletes it */
EffectEntry* portSparkOnceEntry(s32 type, f32 x, f32 y, f32 z) {
    EffectEntry* effect = effSparkEntry(type, x, y, z);
    EffSparkWork* work = effect->userdata;
    work->life = max_seq_num[type] + max_seq_num[type] / 2;
    return effect;
}

/* (eff_spark.h) the ring kept going at (x, y, z), `scale` its size (effSparkEntry's 0.9): a soft delete or its
   fade called off, as a holder that draws it again each frame wants */
void portSparkHold(EffectEntry* effect, f32 x, f32 y, f32 z, f32 scale) {
    EffSparkWork* work = effect->userdata;
    if (work == NULL || effect->callback != effSparkMain) {
        return;
    }
    effect->flags &= ~EFFECT_FLAG_DELETE_REQUESTED;
    work->life = 1000;
    work->alpha = 255;
    work->x = x;
    work->y = y;
    work->z = z;
    work->scale = scale;
}
#endif

/* gen_eff_layouts.py: begin */
#ifdef TARGET_PC
/* The f32 words of this file's effect data: the only words the in-between frames above 60 Hz blend
 * (port/src/aurora/interp_regions_aurora.c). Written by tools/port/gen_eff_layouts.py from the structs. */
#include "port/eff_layout.h"
static const PortEffRun sEffRuns_EffSparkWork[] = {
    {offsetof(EffSparkWork, x), PORT_EFF_WORDS(EffSparkWork, x), 1, 0},
    {offsetof(EffSparkWork, y), PORT_EFF_WORDS(EffSparkWork, y), 1, 0},
    {offsetof(EffSparkWork, z), PORT_EFF_WORDS(EffSparkWork, z), 1, 0},
    {offsetof(EffSparkWork, velX), PORT_EFF_WORDS(EffSparkWork, velX), 1, 0},
    {offsetof(EffSparkWork, velY), PORT_EFF_WORDS(EffSparkWork, velY), 1, 0},
    {offsetof(EffSparkWork, destX), PORT_EFF_WORDS(EffSparkWork, destX), 1, 0},
    {offsetof(EffSparkWork, destY), PORT_EFF_WORDS(EffSparkWork, destY), 1, 0},
    {offsetof(EffSparkWork, angle), PORT_EFF_WORDS(EffSparkWork, angle), 1, 0},
    {offsetof(EffSparkWork, scale), PORT_EFF_WORDS(EffSparkWork, scale), 1, 0},
    {offsetof(EffSparkWork, part[0].x), PORT_EFF_WORDS(EffSparkWork, part[0].x), PORT_EFF_REPS(EffSparkWork, part, EffSparkParticle), sizeof(EffSparkParticle)},
    {offsetof(EffSparkWork, part[0].y), PORT_EFF_WORDS(EffSparkWork, part[0].y), PORT_EFF_REPS(EffSparkWork, part, EffSparkParticle), sizeof(EffSparkParticle)},
    {offsetof(EffSparkWork, part[0].z), PORT_EFF_WORDS(EffSparkWork, part[0].z), PORT_EFF_REPS(EffSparkWork, part, EffSparkParticle), sizeof(EffSparkParticle)},
    {offsetof(EffSparkWork, part[0].velX), PORT_EFF_WORDS(EffSparkWork, part[0].velX), PORT_EFF_REPS(EffSparkWork, part, EffSparkParticle), sizeof(EffSparkParticle)},
    {offsetof(EffSparkWork, part[0].velY), PORT_EFF_WORDS(EffSparkWork, part[0].velY), PORT_EFF_REPS(EffSparkWork, part, EffSparkParticle), sizeof(EffSparkParticle)},
    {offsetof(EffSparkWork, part[0].destX), PORT_EFF_WORDS(EffSparkWork, part[0].destX), PORT_EFF_REPS(EffSparkWork, part, EffSparkParticle), sizeof(EffSparkParticle)},
    {offsetof(EffSparkWork, part[0].destY), PORT_EFF_WORDS(EffSparkWork, part[0].destY), PORT_EFF_REPS(EffSparkWork, part, EffSparkParticle), sizeof(EffSparkParticle)},
    {offsetof(EffSparkWork, part[0].angle), PORT_EFF_WORDS(EffSparkWork, part[0].angle), PORT_EFF_REPS(EffSparkWork, part, EffSparkParticle), sizeof(EffSparkParticle)},
    {offsetof(EffSparkWork, part[0].scale), PORT_EFF_WORDS(EffSparkWork, part[0].scale), PORT_EFF_REPS(EffSparkWork, part, EffSparkParticle), sizeof(EffSparkParticle)},
    {0, 0, 0, 0},
};
static const PortEffLayout sEffLayouts[] = {
    {effSparkMain, sizeof(EffSparkWork), PORT_EFF_ELEMS_ONE, sEffRuns_EffSparkWork},
};
PORT_EFF_LAYOUTS(sEffLayouts)
#endif
/* gen_eff_layouts.py: end */
