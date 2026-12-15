/* High-contrast hazards (Accessibility > Finding your way, "Hazard outlines", hazard_outline; off by default, in
 * Things to try): what hurts Mario in the field drawn over in one bright colour, so it stands out from TTYD's busy
 * backgrounds for a player who sees little.
 *
 * What counts is read from the game itself, never listed by hand per room:
 *  - the room's collision that hurts, by the attributes Mario's own checks test (mario_hit.c, mario_motion.c):
 *    spikes and the floors rooms electrify or arm (HIT_ATTR_SPIKES, MARIO_MOTION_DAMAGE_TOGE: from the map data, or
 *    turned on and off by the room's script: the X-Naut Fortress floors aji_02/05/12, dou_02, tik_21), harmful
 *    liquid (HIT_ATTR_DAMAGE_LIQUID) and the water Mario sinks in and is hurt by (HIT_ATTR_DEEP_WATER,
 *    MARIO_MOTION_DAMAGE: Hooktail Castle's moat, the sewers' and the Grotto's water). Never HIT_ATTR_DAMAGE_RETURN:
 *    rooms set it on the floors whose return point a fall uses, safe planks as often as pits (gon_01's planks,
 *    las_04's pits). Each is shaded in the colour, softly pulsing, with its outer edge drawn as a solid line (the
 *    edges two of its triangles share are left out: the shape, not its mesh);
 *  - enemy projectiles in the field, by their kind (the NPC's model): Bullet Bills and Bombshell Bills, with a
 *    ring round each;
 *  - hazards a room's own code moves and checks by hand, ringed where it says they are each frame
 *    (portHazardSpot, port/hazard_view.h): the Palace of Shadow's fire bars (las_04).
 * Not covered: enemies themselves (touching one starts a battle) and set pieces that only play in a cutscene.
 * It is drawn in the game's own 3D pass, after the map, with the depth test on (a wall hides what is behind it, as
 * it does the hazard), nudged a little toward the camera so it lies over the surface it marks. Drawn only: nothing
 * the game reads changes, so it is the player's own online and in replays. Collision switched off by a script (a
 * lowered spike trap) is left out with it.
 *
 * Tests: "[hazards] N triangles, M edges, P projectiles (map ...)" when what is drawn changes. */
#include "port/settings.h"
#include "port/hazard_view.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/mapdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "system.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FAR_AWAY 1800.0f  /* hazards past this far from Mario aren't drawn */
#define MAX_TRIS 6000     /* a frame's shaded triangles at most */
#define MAX_EDGES 12000   /* ... and outline edges */
#define MAX_SHOTS 128     /* ... and projectiles and spots */
#define NUDGE 2.5f        /* toward the camera, so the marks lie over the surface */
#define QUANT 0.25f       /* edges meet when their ends are this close */

#define HAZARD_ATTRS (HIT_ATTR_SPIKES | HIT_ATTR_DAMAGE_LIQUID | HIT_ATTR_DEEP_WATER)

typedef struct Edge {
    int a[3], b[3]; /* quantized ends, a <= b */
    Vec p, q;
} Edge;

static Vec sTris[MAX_TRIS][3];
static int sTriCount;
static Edge sEdges[MAX_EDGES];
static int sEdgeCount;
static Vec sShots[MAX_SHOTS];
static float sShotSize[MAX_SHOTS][2]; /* radius, height */
static int sShotCount;
static Vec sSpots[MAX_SHOTS]; /* portHazardSpot's this frame (a room's own hazards: fire bars) */
static float sSpotSize[MAX_SHOTS][2];
static int sSpotCount;
static u32 sSpotAt;
static int sLastSpots = -1;
static Vec sEye;
static int sLastTris = -1, sLastEdges = -1, sLastShots = -1;

static int hazardOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("hazard_outline", 0, 0, 1);
    }
    return sOn != NULL && *sOn != 0;
}

/* a model of an enemy's projectile in the field (Bullet Bill, Bombshell Bill: c_kilr, c_kilr_g) */
static int isShot(const NpcEntry* npc) {
    const char* model = npc->tribe != NULL ? npc->tribe->modelName : NULL;
    return model != NULL && strncmp(model, "c_kilr", 6) == 0;
}

void portHazardSpot(float x, float y, float z, float radius, float height) {
    const u32 now = VIGetRetraceCount();
    if (!hazardOn()) {
        return;
    }
    if (now != sSpotAt) { /* (a new frame's spots) */
        sSpotAt = now;
        sSpotCount = 0;
    }
    if (sSpotCount < MAX_SHOTS) {
        sSpots[sSpotCount].x = x;
        sSpots[sSpotCount].y = y;
        sSpots[sSpotCount].z = z;
        sSpotSize[sSpotCount][0] = radius;
        sSpotSize[sSpotCount][1] = height;
        sSpotCount++;
    }
}

static void quant(const Vec* v, int* out) {
    out[0] = (int)floorf(v->x / QUANT + 0.5f);
    out[1] = (int)floorf(v->y / QUANT + 0.5f);
    out[2] = (int)floorf(v->z / QUANT + 0.5f);
}

static int cmp3(const int* a, const int* b) {
    int i;
    for (i = 0; i < 3; i++) {
        if (a[i] != b[i]) {
            return a[i] < b[i] ? -1 : 1;
        }
    }
    return 0;
}

static int edgeCmp(const void* l, const void* r) {
    const Edge* a = (const Edge*)l;
    const Edge* b = (const Edge*)r;
    const int c = cmp3(a->a, b->a);
    return c != 0 ? c : cmp3(a->b, b->b);
}

static void addEdge(const Vec* p, const Vec* q) {
    Edge* e;
    int qa[3], qb[3];
    if (sEdgeCount >= MAX_EDGES) {
        return;
    }
    quant(p, qa);
    quant(q, qb);
    e = &sEdges[sEdgeCount++];
    if (cmp3(qa, qb) <= 0) {
        memcpy(e->a, qa, sizeof(qa));
        memcpy(e->b, qb, sizeof(qb));
    } else {
        memcpy(e->a, qb, sizeof(qb));
        memcpy(e->b, qa, sizeof(qa));
    }
    e->p = *p;
    e->q = *q;
}

/* the edges two triangles share go (both copies): what's left is each hazard's outline */
static void outlineOnly(void) {
    int i = 0, out = 0;
    qsort(sEdges, (size_t)sEdgeCount, sizeof(Edge), edgeCmp);
    while (i < sEdgeCount) {
        int j = i + 1;
        while (j < sEdgeCount && edgeCmp(&sEdges[i], &sEdges[j]) == 0) {
            j++;
        }
        if (j - i == 1) {
            sEdges[out++] = sEdges[i];
        }
        i = j;
    }
    sEdgeCount = out;
}

static void gather(void) {
    MapWork* wp = mapGetWork();
    MapEntry* entry = wp != NULL ? wp->entries : NULL;
    NpcWork* npcs = npcGetWorkPtr();
    const Vec around = marioGetPtr()->position;
    s32 i, j, k;
    sTriCount = sEdgeCount = sShotCount = 0;
    for (i = 0; entry != NULL && i < 2; entry++, i++) { /* (the room's map, and a second some rooms load) */
        HitEntry* hit = entry->hitEntries;
        for (j = 0; hit != NULL && j < entry->hitNumJoints; j++, hit++) {
            float dx, dz;
            if (!(hit->attributes & HAZARD_ATTRS) || hit->joint == NULL || hit->joint->partCount == 0 ||
                (hit->flags & (HIT_FLAG_OFF | HIT_FLAG_DELETED)) || hit->vectors == NULL) {
                continue;
            }
            dx = hit->centerWorld.x - around.x;
            dz = hit->centerWorld.z - around.z;
            if (sqrtf(dx * dx + dz * dz) - hit->radius > FAR_AWAY) {
                continue;
            }
            for (k = 0; k < hit->vectorCount && sTriCount < MAX_TRIS; k++) {
                const HitVector* v = &hit->vectors[k];
                sTris[sTriCount][0] = v->v0;
                sTris[sTriCount][1] = v->v1;
                sTris[sTriCount][2] = v->v2;
                sTriCount++;
                addEdge(&v->v0, &v->v1);
                addEdge(&v->v1, &v->v2);
                addEdge(&v->v2, &v->v0);
            }
        }
    }
    outlineOnly();
    for (i = 0; npcs != NULL && npcs->entries != NULL && i < npcs->total && sShotCount < MAX_SHOTS; i++) {
        const NpcEntry* npc = &npcs->entries[i];
        if ((npc->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE)) != (NPC_FLAG_USED | NPC_FLAG_ACTIVE) || !isShot(npc)) {
            continue;
        }
        sShots[sShotCount] = npc->position;
        sShotSize[sShotCount][0] = (npc->width > 4.0f ? npc->width : 24.0f) * 0.5f + 4.0f;
        sShotSize[sShotCount][1] = npc->height > 4.0f ? npc->height : 24.0f;
        sShotCount++;
    }
    {
        /* the room's own hazards, said in the last two frames (the game draws them before or after this) */
        const int spots = VIGetRetraceCount() - sSpotAt <= 2u ? sSpotCount : 0;
        const int shots = sShotCount;
        for (i = 0; i < spots && sShotCount < MAX_SHOTS; i++) {
            sShots[sShotCount] = sSpots[i];
            sShotSize[sShotCount][0] = sSpotSize[i][0];
            sShotSize[sShotCount][1] = sSpotSize[i][1];
            sShotCount++;
        }
        /* (spots said again only when they come or go: a fire bar's balls are said a frame early or late now and
           then, and would fill the log) */
        if (sTriCount != sLastTris || sEdgeCount != sLastEdges || shots != sLastShots ||
            (spots > 0) != (sLastSpots > 0)) {
            sLastTris = sTriCount;
            sLastEdges = sEdgeCount;
            sLastShots = shots;
            sLastSpots = spots;
            printf("[hazards] %d triangles, %d edges, %d projectiles, %d spots (map %s)\n", sTriCount, sEdgeCount,
                   shots, spots, gp != NULL ? gp->currentMapName : "-");
            fflush(stdout);
        }
    }
}

/* a point nudged toward the camera */
static void put(const Vec* v, u8 r, u8 g, u8 b, u8 a) {
    float dx = sEye.x - v->x, dy = sEye.y - v->y, dz = sEye.z - v->z;
    const float d = sqrtf(dx * dx + dy * dy + dz * dz);
    const float s = d > NUDGE ? NUDGE / d : 0.0f;
    GXPosition3f32(v->x + dx * s, v->y + dy * s, v->z + dz * s);
    GXColor4u8(r, g, b, a);
}

static void drawState(void) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE); /* hidden behind walls, as the hazard is */
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0, 0, 0, 0});
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}

/* the colour: a hot magenta, a hue TTYD's rooms hardly use (not lava's orange, grass, water or stone) */
#define HR 0xFF
#define HG 0x1E
#define HB 0xD2

static void hazardDisp(CameraId camId, void* param) {
    const CameraEntry* cam = camGetPtr(camId);
    const float pulse = 0.5f + 0.5f * sinf((float)(VIGetRetraceCount() % 120u) * (6.2831853f / 120.0f));
    const u8 fill = (u8)(70.0f + 60.0f * pulse);
    int i, n;
    (void)param;
    if (sTriCount == 0 && sEdgeCount == 0 && sShotCount == 0) {
        return;
    }
    sEye = cam->cameraPos;
    drawState();
    GXLoadPosMtxImm((MtxPtr)cam->view, 0);
    for (i = 0; i < sTriCount; i += n) {
        int t;
        n = sTriCount - i > 20000 ? 20000 : sTriCount - i;
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16)(n * 3));
        for (t = i; t < i + n; t++) {
            put(&sTris[t][0], HR, HG, HB, fill);
            put(&sTris[t][1], HR, HG, HB, fill);
            put(&sTris[t][2], HR, HG, HB, fill);
        }
    }
    GXSetLineWidth(18, GX_TO_ZERO); /* (3 pixels where the backend draws wide lines) */
    for (i = 0; i < sEdgeCount; i += n) {
        int t;
        n = sEdgeCount - i > 30000 ? 30000 : sEdgeCount - i;
        GXBegin(GX_LINES, GX_VTXFMT0, (u16)(n * 2));
        for (t = i; t < i + n; t++) {
            put(&sEdges[t].p, HR, 0xF0, 0xFF, 0xFF);
            put(&sEdges[t].q, HR, 0xF0, 0xFF, 0xFF);
        }
    }
    /* each projectile: two rings and four uprights, 16 segments a ring */
    if (sShotCount > 0) {
        GXBegin(GX_LINES, GX_VTXFMT0, (u16)(sShotCount * (16 * 2 * 2 + 4 * 2)));
        for (i = 0; i < sShotCount; i++) {
            const Vec* at = &sShots[i];
            const float r = sShotSize[i][0], h = sShotSize[i][1];
            int s;
            for (s = 0; s < 16; s++) {
                const float a0 = (float)s * (6.2831853f / 16.0f), a1 = (float)(s + 1) * (6.2831853f / 16.0f);
                Vec p0 = {at->x + cosf(a0) * r, at->y, at->z + sinf(a0) * r};
                Vec p1 = {at->x + cosf(a1) * r, at->y, at->z + sinf(a1) * r};
                Vec q0 = p0, q1 = p1;
                q0.y += h;
                q1.y += h;
                put(&p0, HR, HG, HB, 0xFF);
                put(&p1, HR, HG, HB, 0xFF);
                put(&q0, HR, HG, HB, 0xFF);
                put(&q1, HR, HG, HB, 0xFF);
            }
            for (s = 0; s < 4; s++) {
                const float a = (float)s * (6.2831853f / 4.0f);
                Vec p = {at->x + cosf(a) * r, at->y, at->z + sinf(a) * r};
                Vec q = p;
                q.y += h;
                put(&p, HR, HG, HB, 0xFF);
                put(&q, HR, HG, HB, 0xFF);
            }
        }
    }
    GXSetLineWidth(6, GX_TO_ZERO);
}

/* each game frame (src/system.c, after the developer view) */
void portHazardViewFrame(void) {
    if (!hazardOn() || gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        if (sLastTris >= 0) {
            sLastTris = sLastEdges = sLastShots = sLastSpots = -1;
        }
        return;
    }
    gather();
    dispEntry(CAMERA_3D, 1.0e7f - 1.0f, 2, hazardDisp, NULL); /* (translucent, after the map) */
}
