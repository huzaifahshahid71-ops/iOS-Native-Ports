/* Exploring the world (port/include/port/explore_aids.h): what lies on the floor. The landing marker under Mario in
 * the air, and the partner aids (Bobbery's fuse, Yoshi's flutter, Flurrie's gust, Koops's shell), drawn in the room's
 * own camera as flat paper shapes a little over the floor: the depth tested (a wall in front hides them) but not
 * written, so nothing of the room's drawing changes. Worked out by explore_aids_pc.c each game frame; drawn only. */
#include "port/explore_aids.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <math.h>
#include <stdio.h>

#define TWO_PI 6.2831853f
#define LIFT 0.8f /* over the floor: no fighting with it for the depth */

/* paper, ink, the warning's red */
#define PAPER_R 0xFF
#define PAPER_G 0xFC
#define PAPER_B 0xF0
#define INK_R 0x50
#define INK_G 0x38
#define INK_B 0x22
#define WARN_R 0xD6
#define WARN_G 0x2C
#define WARN_B 0x34

static void flatState(void) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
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

static u8 a8(float a) {
    return (u8)(a <= 0.0f ? 0.0f : a >= 1.0f ? 255.0f : a * 255.0f);
}

/* a flat ring on the floor about (x, y, z) from r0 to r1, from turn t0 to t1 (0-1 of a turn, the game's move
   directions: 0 away from the camera's usual side, then clockwise), each edge's own alpha (a soft shadow: the outer
   edge 0) */
static void ring(float x, float y, float z, float r0, float r1, float t0, float t1, u8 r, u8 g, u8 b, u8 aIn, u8 aOut) {
    const int seg = 1 + (int)(40.0f * (t1 - t0));
    int i;
    if (t1 <= t0 || r1 <= r0) {
        return;
    }
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (u16)((seg + 1) * 2));
    for (i = 0; i <= seg; i++) {
        const float t = (t0 + (t1 - t0) * (float)i / (float)seg) * TWO_PI;
        const float s = sinf(t), c = cosf(t);
        GXPosition3f32(x + s * r0, y, z - c * r0);
        GXColor4u8(r, g, b, aIn);
        GXPosition3f32(x + s * r1, y, z - c * r1);
        GXColor4u8(r, g, b, aOut);
    }
}

/* a filled disc (a fan from its middle) */
static void disc(float x, float y, float z, float rad, u8 r, u8 g, u8 b, u8 a) {
    const int seg = 24;
    int i;
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, (u16)(seg + 2));
    GXPosition3f32(x, y, z);
    GXColor4u8(r, g, b, a);
    for (i = 0; i <= seg; i++) {
        const float t = (float)i * TWO_PI / (float)seg;
        GXPosition3f32(x + sinf(t) * rad, y, z - cosf(t) * rad);
        GXColor4u8(r, g, b, a);
    }
}

/* the landing marker: a small paper dot with an ink edge, on a soft shadow; it breathes a little */
static void landingDraw(const PortLandingMark* m) {
    const float pulse = 1.0f + 0.06f * sinf((float)gp->retraceCount * 0.15f);
    const float y = m->y + LIFT;
    const float rad = 7.0f * pulse;
    ring(m->x, y, m->z, rad, rad + 5.0f, 0.0f, 1.0f, 0x10, 0x0C, 0x08, a8(0.35f * m->alpha), 0);
    disc(m->x, y + 0.05f, m->z, rad, PAPER_R, PAPER_G, PAPER_B, a8(0.95f * m->alpha));
    ring(m->x, y + 0.1f, m->z, rad - 1.3f, rad, 0.0f, 1.0f, INK_R, INK_G, INK_B, a8(0.9f * m->alpha),
         a8(0.9f * m->alpha));
    disc(m->x, y + 0.15f, m->z, 1.8f * pulse, INK_R, INK_G, INK_B, a8(0.55f * m->alpha));
}

/* an aid's ring: the share left in paper over a faint track, edged in ink (red at the end) */
static void aidRing(const PortPartnerAid* a) {
    const float y = a->y + LIFT;
    const u8 r = a->warn ? WARN_R : INK_R, g = a->warn ? WARN_G : INK_G, b = a->warn ? WARN_B : INK_B;
    ring(a->x, y, a->z, a->r - 3.0f, a->r + 3.0f, 0.0f, 1.0f, 0x10, 0x0C, 0x08, 0x40, 0x40); /* the track */
    ring(a->x, y + 0.05f, a->z, a->r - 2.4f, a->r + 2.4f, 0.0f, a->fill, PAPER_R, PAPER_G, PAPER_B, 0xF0, 0xF0);
    ring(a->x, y + 0.1f, a->z, a->r + 2.4f, a->r + 3.4f, 0.0f, a->fill, r, g, b, 0xE0, 0xE0);
    ring(a->x, y + 0.1f, a->z, a->r - 3.4f, a->r - 2.4f, 0.0f, a->fill, r, g, b, 0xE0, 0xE0);
}

/* Flurrie's gust: the fan of floor it reaches now, a faint edge where it will reach at most */
static void aidFan(const PortPartnerAid* a) {
    const float y = a->y + LIFT;
    const float t0 = (a->dir - a->spread) / 360.0f, t1 = (a->dir + a->spread) / 360.0f;
    const int seg = 16;
    int i;
    if (a->r > 2.0f) {
        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, (u16)(seg + 2));
        GXPosition3f32(a->x, y, a->z);
        GXColor4u8(PAPER_R, PAPER_G, PAPER_B, 0x70);
        for (i = 0; i <= seg; i++) {
            const float t = (t0 + (t1 - t0) * (float)i / (float)seg) * TWO_PI;
            GXPosition3f32(a->x + sinf(t) * a->r, y, a->z - cosf(t) * a->r);
            GXColor4u8(PAPER_R, PAPER_G, PAPER_B, 0x30);
        }
        ring(a->x, y + 0.05f, a->z, a->r - 1.5f, a->r, t0, t1, INK_R, INK_G, INK_B, 0xC0, 0xC0);
    }
    ring(a->x, y + 0.05f, a->z, a->rMax - 1.0f, a->rMax, t0, t1, INK_R, INK_G, INK_B, 0x50, 0x50);
}

/* a dash's piece from (x0, z0) to (x1, z1) on the floor at y: paper, or a soft shadow where the shell flies over */
static void dashPiece(float x0, float z0, float x1, float z1, float y, int air) {
    const float dx = x1 - x0, dz = z1 - z0, len = sqrtf(dx * dx + dz * dz), w = 1.6f;
    const u8 r = air ? 0x10 : PAPER_R, g = air ? 0x0C : PAPER_G, b = air ? 0x08 : PAPER_B, al = air ? 0x70 : 0xE0;
    float ux, uz;
    if (len < 0.05f) {
        return;
    }
    ux = dx / len;
    uz = dz / len;
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    GXPosition3f32(x0 - uz * w, y, z0 + ux * w);
    GXColor4u8(r, g, b, al);
    GXPosition3f32(x0 + uz * w, y, z0 - ux * w);
    GXColor4u8(r, g, b, al);
    GXPosition3f32(x1 - uz * w, y, z1 + ux * w);
    GXColor4u8(r, g, b, al);
    GXPosition3f32(x1 + uz * w, y, z1 - ux * w);
    GXColor4u8(r, g, b, al);
}

/* Koops's shell: its way out as dashes on the floor along its path (explore_aids_pc.c portKoopsShellPath: each
   piece at the floor under it, paper where the shell rides that floor, shadow where it flies on over a drop, none
   over no floor), its far end ringed the same way */
static void aidLine(const PortPartnerAid* a) {
    const PortAimPoint* p = a->path;
    const PortAimPoint* e;
    float cum = 0.0f, total = 0.0f;
    int i;
    if (p == NULL || a->count < 2) {
        return;
    }
    e = &p[a->count - 1];
    for (i = 1; i < a->count; i++) {
        total += sqrtf((p[i].x - p[i - 1].x) * (p[i].x - p[i - 1].x) + (p[i].z - p[i - 1].z) * (p[i].z - p[i - 1].z));
    }
    /* each segment of the path holds the parts of the dashes (6 on, 6 off from 14 out, short of the ring) inside it,
       drawn at its first point's floor */
    for (i = 1; i < a->count; i++) {
        const PortAimPoint* q = &p[i - 1];
        const float sx = p[i].x - q->x, sz = p[i].z - q->z, seg = sqrtf(sx * sx + sz * sz);
        float t;
        if (seg < 0.001f || q->air == 2) {
            cum += seg;
            continue;
        }
        t = cum <= 14.0f ? 14.0f : 14.0f + 12.0f * floorf((cum - 14.0f) / 12.0f);
        for (; t < cum + seg && t + 6.0f < total - a->r; t += 12.0f) {
            float t0 = t < cum ? cum : t, t1 = t + 6.0f > cum + seg ? cum + seg : t + 6.0f;
            if (t1 <= t0) {
                continue;
            }
            t0 = (t0 - cum) / seg;
            t1 = (t1 - cum) / seg;
            dashPiece(q->x + sx * t0, q->z + sz * t0, q->x + sx * t1, q->z + sz * t1, q->y + LIFT, q->air);
        }
        cum += seg;
    }
    if (e->air == 1) {
        ring(e->x, e->y + LIFT, e->z, a->r - 1.5f, a->r + 1.5f, 0.0f, 1.0f, 0x10, 0x0C, 0x08, 0x90, 0x90);
        /* and where the shell itself stops, at its height (what it hits there: a switch on a post): a paper ring
           edged in ink over a paper dot, in the air over its shadow */
        ring(e->x, a->y + LIFT, e->z, a->r - 2.4f, a->r + 2.4f, 0.0f, 1.0f, PAPER_R, PAPER_G, PAPER_B, 0xF0, 0xF0);
        ring(e->x, a->y + LIFT + 0.05f, e->z, a->r + 2.4f, a->r + 3.4f, 0.0f, 1.0f, INK_R, INK_G, INK_B, 0xE0, 0xE0);
        ring(e->x, a->y + LIFT + 0.05f, e->z, a->r - 3.4f, a->r - 2.4f, 0.0f, 1.0f, INK_R, INK_G, INK_B, 0xE0, 0xE0);
        disc(e->x, a->y + LIFT + 0.1f, e->z, 2.2f, PAPER_R, PAPER_G, PAPER_B, 0xE0);
    } else {
        ring(e->x, e->y + LIFT, e->z, a->r - 1.5f, a->r + 1.5f, 0.0f, 1.0f, INK_R, INK_G, INK_B, 0xB0, 0xB0);
    }
}

static void floorDisp(CameraId camId, void* param) {
    const CameraEntry* cam = camGetPtr(camId);
    const PortLandingMark* m = portLandingMark();
    const PortPartnerAid* aids;
    const int n = portPartnerAidsNow(&aids);
    int i;
    (void)param;
    flatState();
    GXLoadPosMtxImm((MtxPtr)cam->view, 0);
    for (i = 0; i < n; i++) {
        if (aids[i].kind == PORT_AID_RING) {
            aidRing(&aids[i]);
        } else if (aids[i].kind == PORT_AID_FAN) {
            aidFan(&aids[i]);
        } else if (aids[i].kind == PORT_AID_LINE) {
            aidLine(&aids[i]);
        }
    }
    if (m->shown && m->alpha > 0.01f) {
        landingDraw(m);
    }
}

void portExploreAidsDraw(void) {
    static int sTold;
    const PortPartnerAid* aids;
    const int n = portPartnerAidsNow(&aids);
    const PortLandingMark* m = portLandingMark();
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle || (!(m->shown && m->alpha > 0.01f) && n == 0)) {
        return;
    }
    if (!sTold) {
        sTold = 1;
        printf("[explore] floor marks drawn\n");
        fflush(stdout);
    }
    /* (translucent, after the room: the room's depth is there to test against) */
    dispEntry(CAMERA_3D, 1.0e6f, 2, floorDisp, NULL);
}
