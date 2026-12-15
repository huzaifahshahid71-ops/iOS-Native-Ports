/* Flip to 3D's flip as Super Paper Mario plays it (port/include/port/flip3d.h), drawn from the player's linked disc.
 *
 * Super Paper Mario's flip, as the code below plays it:
 *
 * - Mario's flip, a few steps: on the first frame, measure a box around Mario on screen, copy the picture in it
 *   to an offscreen texture and lay it on a frame drawn with the model a/OFF_rot, animation A_1 (A_3 the other
 *   way); start the ring effect (effdata.dat's group "3D_switch", entry "B", in screen space at the box's middle)
 *   and play SFX_P_MARIO_3D2D_EFFECT1 and SFX_P_MARIO_3D2D_CURSOR1.
 * - A_1 is the card turning 0 to 90 degrees about its upright in 30 frames, the black of its "bg" behind it: the box.
 *   When it is edge-on (state 1, the frame's animation done) SFX_P_MARIO_3D2D_CHANGE1 (into 3D) or ..._CHANGE2 (back)
 *   plays and the dimension changes behind it; state 2 turns it on with A_5 (A_6), 90 to 180 degrees in 30 frames,
 *   its other face showing the picture as it is now, and plays SFX_P_MARIO_3D1 (into 3D) or SFX_P_MARIO_2D1.
 * - "3D_switch" B: a ring (effdata mesh 1: sixteen quads, texture 1, a soft quarter circle) that spins 6 degrees a
 *   frame, grows from 2x to 118x over 40 frames (scaled 2x more by the effect's root) and fades out over frames
 *   46..60 of its 91.
 * All of it is read here from the disc at run time: the model and its animation through the game's own animation
 * driver (spm_models_pc.c), the ring's node tree, tracks, mesh and texture from eff/effdata.dat and eff/effdata.tpl.
 * Nothing of the disc is kept past the run or written anywhere. If something can't be read, the box is skipped and
 * Flip to 3D turns as it always did.
 *
 * Timing: game frames (60 a second), the draw between two of them (a higher frame rate) blended by the game clock. */
#include "port/flip3d.h"
#include "port/pixl.h"
#include "port/platform.h"
#include "port/spm.h"
#include "port/costume.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "system.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>

void portTexCopySrcGame(u16 left, u16 top, u16 wd, u16 ht); /* (widescreen_aurora.c, headless.c) */

#define CARD_FRAMES 30 /* each of the card's two turns (OFF_rot's A_1 and A_5: 0..30) */
#define BOX_HALF_H 80.0f /* the box's half height on the game's 608x480 picture; 4:3 like OFF_rot's 64x48 card */
#define EYE_D 900.0f   /* the card's turn seen from this far (2D camera units) */

static int sActive;       /* the flip box running */
static int sFrames;       /* game frames since it started */
static s64 sFrameClock;   /* the game clock at the last game frame */
static int sInto;         /* 1: into 3D */
static int sLeft;         /* turning the other way (A_3, A_6) */
static float sCx, sCy;    /* the box's middle (2D camera: x right, y up, from the picture's middle) */
static int sPose = -1;
static char sPoseName[64];
static int sGroupFront = -1, sGroupBg = -1;
static char sMap[16];     /* the room it started in */

/* ---------------------------------------------------------------- effdata.dat (the ring) ---- */
/* read once a run (kept outside the save states' sections, PORT_HOST_DATA: made from the linked game, not game state; the second screen's menu puts this file's statics back after each of its frames, and a save state or rewind would too, so a cache in them was made again and its last allocation lost) */
static unsigned char* sEff PORT_HOST_DATA;  /* eff/effdata.dat */
static size_t sEffSize PORT_HOST_DATA;
static unsigned char* sTpl PORT_HOST_DATA;  /* eff/effdata.tpl */
static size_t sTplSize PORT_HOST_DATA;
static int sEffFailed PORT_HOST_DATA;
static unsigned sSec[16] PORT_HOST_DATA;    /* its sections */
static int sRingRoot PORT_HOST_DATA = -1;   /* "3D_switch" B's first node (with the group's base) */
static int sRingBase PORT_HOST_DATA;
static int sRingFrames PORT_HOST_DATA;

static unsigned be32(const unsigned char* p) {
    return ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16) | ((unsigned)p[2] << 8) | p[3];
}
static int be16s(const unsigned char* p) {
    return (short)(((unsigned)p[0] << 8) | p[1]);
}
static unsigned be16(const unsigned char* p) {
    return ((unsigned)p[0] << 8) | p[1];
}
static float bef(const unsigned char* p) {
    union {
        unsigned u;
        float f;
    } v;
    v.u = be32(p);
    return v.f;
}
/* a byte range inside the file */
static int effHas(unsigned off, unsigned n) {
    return sEff != NULL && off <= sEffSize && n <= sEffSize - off;
}

static void effLog(const char* fmt, const char* a) {
    printf("[flip3d] spm box: ");
    printf(fmt, a);
    printf("\n");
    fflush(stdout);
}

/* effdata.dat read and "3D_switch" B found (once a run) */
static int effLoad(void) {
    unsigned g, i;
    if (sRingRoot >= 0) {
        return 1;
    }
    if (sEffFailed) {
        return 0;
    }
    sEffFailed = 1;
    sEff = (unsigned char*)portSpmLoad("eff/effdata.dat", 8u << 20, &sEffSize);
    sTpl = (unsigned char*)portSpmLoad("eff/effdata.tpl", 16u << 20, &sTplSize);
    if (sEff == NULL || sTpl == NULL || sEffSize < 64) {
        effLog("%s", "no eff/effdata.dat or .tpl on the disc: no ring");
        return 0;
    }
    for (i = 0; i < 16; i++) {
        sSec[i] = be32(sEff + 4 * i);
        if (sSec[i] > sEffSize) {
            effLog("%s", "effdata.dat's sections don't fit: no ring");
            return 0;
        }
    }
    /* groups: 44 bytes (a 32-byte name, its first entry, its entry count, its node base); the first is the file's
       own stamp */
    for (g = sSec[0] + 44; g + 44 <= sSec[1]; g += 44) {
        if (sEff[g] == 0) {
            break;
        }
        if (strncmp((const char*)sEff + g, "3D_switch", 32) == 0) {
            const unsigned first = be32(sEff + g + 32), count = be32(sEff + g + 36);
            for (i = 0; i < count; i++) {
                const unsigned e = sSec[1] + 20 * (first + i);
                if (effHas(e, 20) && strncmp((const char*)sEff + e, "B", 16) == 0) {
                    sRingBase = (int)be32(sEff + g + 40);
                    sRingRoot = (int)be16(sEff + e + 16);
                    sRingFrames = (int)be16(sEff + e + 18);
                }
            }
            break;
        }
    }
    if (sRingRoot < 0) {
        effLog("%s", "no \"3D_switch\" B in effdata.dat: no ring");
        return 0;
    }
    sEffFailed = 0;
    printf("[flip3d] spm box: ring \"3D_switch\" B, node %d, %d frames (eff/effdata.dat)\n", sRingBase + sRingRoot,
           sRingFrames);
    fflush(stdout);
    return 1;
}

/* a track's value at frame f (curves: a u32 length, u16 first and last frame, u16 loop, u16 bytes (else floats));
   0 before its first frame */
static int trackValue(unsigned track, float f, float* out) {
    unsigned t = sSec[10] + 8 * track, c;
    int first, last, isByte, n;
    float k, a, b;
    int i0, i1;
    if (!effHas(t, 8)) {
        return 0;
    }
    c = sSec[2] + be32(sEff + t + 4);
    if (!effHas(c, 12)) {
        return 0;
    }
    first = (int)be16(sEff + c + 4);
    last = (int)be16(sEff + c + 6);
    isByte = be16(sEff + c + 10) != 0;
    if (f < (float)first || last < first) {
        return 0;
    }
    if (f > (float)last) {
        f = (float)last;
    }
    n = last - first + 1;
    k = f - (float)first;
    i0 = (int)k;
    i1 = i0 + 1 < n ? i0 + 1 : i0;
    if (!effHas(c + 12, (unsigned)(isByte ? n : 4 * n))) {
        return 0;
    }
    a = isByte ? (float)sEff[c + 12 + i0] : bef(sEff + c + 12 + 4 * i0);
    b = isByte ? (float)sEff[c + 12 + i1] : bef(sEff + c + 12 + 4 * i1);
    /* (the game takes each whole frame's value; between game frames, blended) */
    *out = a + (b - a) * (k - (float)i0);
    return 1;
}

static GXTexObj sRingTex;
static int sRingTexIdx = -1;

/* image idx of effdata.tpl as a texture object */
static int tplTex(int idx, GXTexObj* obj) {
    unsigned n, h;
    if (sTpl == NULL || sTplSize < 12 || be32(sTpl) != 0x0020AF30u) {
        return 0;
    }
    n = be32(sTpl + 4);
    if (idx < 0 || (unsigned)idx >= n || 12 + 8 * (unsigned)idx + 8 > sTplSize) {
        return 0;
    }
    h = be32(sTpl + be32(sTpl + 8) + 8 * (unsigned)idx);
    if (h + 36 > sTplSize) {
        return 0;
    }
    {
        const unsigned hgt = be16(sTpl + h), wid = be16(sTpl + h + 2), fmt = be32(sTpl + h + 4),
                       data = be32(sTpl + h + 8);
        if (data >= sTplSize || wid == 0 || hgt == 0 || fmt > 14) {
            return 0;
        }
        GXInitTexObj(obj, sTpl + data, (u16)wid, (u16)hgt, (GXTexFmt)fmt, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
    return 1;
}

/* one mesh's draws (meshes: 6 bytes, the first material and their count; materials: 8 bytes, a colour record, the
   vertex attributes (1 position, 2 normal, 4 colour, 8 texture), the display list's place) */
static void meshDraw(int mesh, const Mtx m, float alpha) {
    unsigned me = sSec[7] + 6 * (unsigned)mesh, k;
    if (mesh < 0 || !effHas(me, 6)) {
        return;
    }
    for (k = 0; k < be16(sEff + me + 2); k++) {
        const unsigned mat = sSec[8] + 8 * (be16(sEff + me) + k);
        unsigned col, flags, dl, size, p, end;
        GXColor c;
        int tex = -1;
        if (!effHas(mat, 8)) {
            return;
        }
        col = sSec[5] + 16 * be16(sEff + mat);
        flags = be16(sEff + mat + 2);
        dl = sSec[3] + be32(sEff + mat + 4);
        if (!effHas(col, 16) || !effHas(dl, 32)) {
            return;
        }
        c.r = sEff[col];
        c.g = sEff[col + 1];
        c.b = sEff[col + 2];
        c.a = (u8)(sEff[col + 3] * alpha);
        if (sEff[col + 10] != 0 && be16s(sEff + col + 12) >= 0 && effHas(sSec[4] + 28 * be16(sEff + col + 12), 2)) {
            tex = be16s(sEff + sSec[4] + 28 * be16(sEff + col + 12));
        }
        if (tex >= 0 && tex != sRingTexIdx) {
            sRingTexIdx = tplTex(tex, &sRingTex) ? tex : -1;
        }
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        {
            GXColor white = {255, 255, 255, c.a};
            GXSetChanMatColor(GX_COLOR0A0, white);
        }
        GXSetTevColor(GX_TEVREG0, c);
        if (tex >= 0 && sRingTexIdx == tex) {
            /* (effdata's look: the texture's intensity from the material colour up to the white konst, its alpha
               by the material's) */
            GXLoadTexObj(&sRingTex, GX_TEXMAP0);
            GXSetNumTexGens(1);
            GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
            GXSetNumTevStages(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ONE, GX_CC_TEXC, GX_CC_ZERO);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
        } else {
            GXSetNumTexGens(0);
            GXSetNumTevStages(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXLoadPosMtxImm((MtxPtr)m, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        /* the display list: a 32-byte head (the list's size after it first, a multiple of 32), then GX draws with
           16-bit indices per attribute */
        size = be32(sEff + dl);
        p = dl + 32;
        end = dl + 32 + size;
        if (!effHas(dl, 32 + size)) {
            return;
        }
        while (p + 3 <= end) {
            const unsigned cmd = sEff[p], n = be16(sEff + p + 1);
            const unsigned stride = 2 * (1 + ((flags & 2) != 0) + ((flags & 4) != 0) + ((flags & 8) != 0));
            unsigned v;
            GXPrimitive prim;
            if (cmd == 0) {
                p++;
                continue;
            }
            switch (cmd & 0xF8) {
                case 0x80: prim = GX_QUADS; break;
                case 0x90: prim = GX_TRIANGLES; break;
                case 0x98: prim = GX_TRIANGLESTRIP; break;
                case 0xA0: prim = GX_TRIANGLEFAN; break;
                default: return; /* (anything else: not this ring's; stop) */
            }
            p += 3;
            if (p + n * stride > end) {
                return;
            }
            GXBegin(prim, GX_VTXFMT0, (u16)n);
            for (v = 0; v < n; v++, p += stride) {
                const unsigned pi = sSec[13] + 6 * be16(sEff + p);
                const unsigned ti = (flags & 8) ? sSec[11] + 8 * be16(sEff + p + stride - 2) : 0;
                float x = 0.0f, y = 0.0f, z = 0.0f, s = 0.0f, t = 0.0f;
                if (effHas(pi, 6)) {
                    x = be16s(sEff + pi) / 64.0f;
                    y = be16s(sEff + pi + 2) / 64.0f;
                    z = be16s(sEff + pi + 4) / 64.0f;
                }
                if ((flags & 8) && effHas(ti, 8)) {
                    s = bef(sEff + ti);
                    t = bef(sEff + ti + 4);
                }
                GXPosition3f32(x, y, z);
                GXTexCoord2f32(s, t);
            }
            GXEnd();
        }
    }
}

/* node i (20 bytes: brother, child, mesh, base matrix, its translation, rotation and scale vectors, alpha, billboard,
   its first track and their count) and those after it, under parent at frame f */
static void nodeDraw(int i, const Mtx parent, float parentAlpha, float f, int depth) {
    while (i >= 0 && depth < 16) {
        const unsigned o = sSec[9] + 20 * (unsigned)(sRingBase + i);
        float v[10];
        int k, nt;
        Mtx m, r, s;
        float alpha;
        if (!effHas(o, 20)) {
            return;
        }
        for (k = 0; k < 3; k++) {
            const unsigned vt = sSec[12] + 12 * be16(sEff + o + 8 + 2 * k);
            if (!effHas(vt, 12)) {
                return;
            }
            v[3 * k] = bef(sEff + vt);
            v[3 * k + 1] = bef(sEff + vt + 4);
            v[3 * k + 2] = bef(sEff + vt + 8);
        }
        v[9] = (float)sEff[o + 14];
        nt = be16s(sEff + o + 18);
        for (k = 0; k < nt; k++) {
            const unsigned tr = (unsigned)(be16s(sEff + o + 16) + k);
            const unsigned comp = effHas(sSec[10] + 8 * tr, 4) ? be32(sEff + sSec[10] + 8 * tr) : 99;
            float val;
            if (comp < 10 && trackValue(tr, f, &val)) {
                v[comp] = val;
            }
        }
        /* translation x rotation (z, then y, then x) x scale, as the game's */
        PSMTXTrans(m, v[0], v[1], v[2]);
        PSMTXRotRad(r, 'z', v[5] * 0.017453292f);
        PSMTXConcat(m, r, m);
        PSMTXRotRad(r, 'y', v[4] * 0.017453292f);
        PSMTXConcat(m, r, m);
        PSMTXRotRad(r, 'x', v[3] * 0.017453292f);
        PSMTXConcat(m, r, m);
        PSMTXScale(s, v[6], v[7], v[8]);
        PSMTXConcat(m, s, m);
        PSMTXConcat(parent, m, m);
        alpha = parentAlpha * (v[9] / 255.0f);
        if (alpha > 0.0f) {
            meshDraw(be16s(sEff + o + 4), m, alpha);
            nodeDraw(be16s(sEff + o + 2), m, alpha, f, depth + 1);
        }
        i = be16s(sEff + o);
        if (depth == 0) {
            return; /* (the entry's root alone: its brothers are other entries') */
        }
    }
}

/* ---------------------------------------------------------------- the card (a/OFF_rot) ---- */

static void poseDrop(void) {
    if (sPose >= 0) {
        AnimationPose* p = animPoseGetAnimPosePtr(sPose);
        if (p != NULL && (p->flags & ANIM_POSE_FLAG_USED) &&
            strcmp(animPoseGetAnimBaseDataPtr(sPose)->fileName, sPoseName) == 0) {
            animPoseRelease(sPose);
        }
    }
    sPose = -1;
}

static int poseOk(void) {
    AnimationPose* p;
    if (sPose < 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(sPose);
    return p != NULL && (p->flags & ANIM_POSE_FLAG_USED) &&
           strcmp(animPoseGetAnimBaseDataPtr(sPose)->fileName, sPoseName) == 0;
}

/* the card's turn now (degrees) and whether the black behind it shows, at local frame f of its animation */
static int cardAt(float f, float* deg, int* bg) {
    AnimationPose* p;
    AnimationPoseData* d;
    if (!poseOk()) {
        return 0;
    }
    animPoseSetLocalTime(sPose, f);
    animPoseMain(sPose);
    p = animPoseGetAnimPosePtr(sPose);
    d = animPoseGetAnimBaseDataPtr(sPose);
    if (p == NULL || d == NULL || sGroupFront < 0 || p->nodes == NULL) {
        return 0;
    }
    {
        const AnimPoseGroup* g = &d->groups[sGroupFront];
        const AnimPoseNode* n = (const AnimPoseNode*)((u32*)p->nodes + g->nodeId);
        *deg = n->rot1.y + n->rot2.y;
    }
    *bg = 1;
    if (sGroupBg >= 0 && p->groupVisibility != NULL) {
        *bg = p->groupVisibility[d->groups[sGroupBg].visibilityId] != 0;
    }
    return 1;
}

/* the picture as drawn so far this frame (the game's 4:3, 608x480), for the card's faces */
/* (its buffer: kept, sized again only when the picture's size changes; PORT_HOST_DATA, as sEff) */
static void* sCopy PORT_HOST_DATA;
static GXTexObj sCopyObj;
static u16 sCopyW PORT_HOST_DATA, sCopyH PORT_HOST_DATA;

static int copyPicture(void) {
    const u16 w = gp->fbWidth, h = gp->efbHeight;
    if (w == 0 || h == 0) {
        return 0;
    }
    if (sCopy == NULL || sCopyW != w || sCopyH != h) {
        free(sCopy);
        sCopy = malloc(GXGetTexBufferSize(w, h, GX_TF_RGBA8, GX_FALSE, 0));
        sCopyW = w;
        sCopyH = h;
        if (sCopy == NULL) {
            return 0;
        }
    }
    portTexCopySrcGame(0, 0, w, h);
    GXSetTexCopyDst(w, h, GX_TF_RGBA8, GX_FALSE);
    GXCopyTex(sCopy, GX_FALSE);
    GXPixModeSync();
    GXTexModeSync();
    GXInitTexObj(&sCopyObj, sCopy, w, h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&sCopyObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return 1;
}

/* the frames since the start, between game frames blended by the game clock */
static float nowFrames(void) {
    float k = (float)OSTicksToMilliseconds((OSTime)(portGameClockPeek() - sFrameClock)) / (1000.0f / 60.0f);
    if (k < 0.0f || !portInterpInBetween()) {
        k = 0.0f;
    }
    if (k > 1.0f) {
        k = 1.0f;
    }
    return (float)sFrames + k;
}

static void quad2d(float x0, float y0, float x1, float y1, GXColor c) {
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y1, 0.0f);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXPosition3f32(x1, y1, 0.0f);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXPosition3f32(x1, y0, 0.0f);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXPosition3f32(x0, y0, 0.0f);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXEnd();
}

static void boxDisp(CameraId camId, void* param) {
    CameraEntry* cam = camGetPtr(camId);
    const float f = nowFrames();
    const float hh = BOX_HALF_H, hw = BOX_HALF_H * 4.0f / 3.0f;
    float deg = 0.0f, local;
    int bg = 1;
    (void)param;
    if (!sActive || cam == NULL) {
        return;
    }
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumIndStages(0);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0, 0, 0, 0});
    GXLoadPosMtxImm(cam->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    /* the card: the first turn's animation, then the second's, each through the game's animation driver */
    local = f < CARD_FRAMES ? f : f - CARD_FRAMES;
    if (f < 2.0f * CARD_FRAMES && cardAt(local, &deg, &bg) && copyPicture()) {
        const float a = deg * 0.017453292f, ca = cosf(a), sa = sinf(a);
        float px[2], py[2][2];
        int k;
        if (bg) {
            const GXColor black = {0, 0, 0, 255};
            quad2d(sCx - hw, sCy - hh, sCx + hw, sCy + hh, black);
        }
        /* its two upright edges, turned about the middle and seen from EYE_D (the near one larger) */
        for (k = 0; k < 2; k++) {
            const float x = k == 0 ? -hw : hw;
            const float z = -x * sa; /* (toward the eye: +) */
            const float sc = EYE_D / (EYE_D - z);
            px[k] = sCx + x * ca * sc;
            py[k][0] = sCy - hh * sc;
            py[k][1] = sCy + hh * sc;
        }
        if (fabsf(ca) > 0.002f) {
            /* the face toward the eye shows the region as it is drawn now, never mirrored (the back face's texture
               coordinates run the other way, as OFF_rot's "ura") */
            const float u0 = (sCx - hw + 304.0f) / 608.0f, u1 = (sCx + hw + 304.0f) / 608.0f;
            const float v0 = (240.0f - (sCy + hh)) / 480.0f, v1 = (240.0f - (sCy - hh)) / 480.0f;
            const int back = ca < 0.0f;
            /* (opaque: the copy's alpha is the frame buffer's, which most of the scene leaves at 0) */
            GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
            GXLoadTexObj(&sCopyObj, GX_TEXMAP0);
            GXSetNumChans(0);
            GXSetNumTexGens(1);
            GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
            GXSetNumTevStages(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
            GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
            GXClearVtxDesc();
            GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(px[0], py[0][1], 0.0f);
            GXTexCoord2f32(back ? u1 : u0, v0);
            GXPosition3f32(px[1], py[1][1], 0.0f);
            GXTexCoord2f32(back ? u0 : u1, v0);
            GXPosition3f32(px[1], py[1][0], 0.0f);
            GXTexCoord2f32(back ? u0 : u1, v1);
            GXPosition3f32(px[0], py[0][0], 0.0f);
            GXTexCoord2f32(back ? u1 : u0, v1);
            GXEnd();
        }
    }

    /* the ring, in screen space at the box's middle, the effect's root at twice its size */
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    if (sRingRoot >= 0 && f < (float)sRingFrames) {
        Mtx m, s;
        PSMTXTrans(m, sCx, sCy, 0.0f);
        PSMTXScale(s, 2.0f, 2.0f, 2.0f);
        PSMTXConcat(m, s, m);
        PSMTXConcat(cam->view, m, m);
        /* (the effect's counter is 1 at its first draw, which draws its frame 0: it is drawn at the counter less one) */
        nodeDraw(sRingRoot, m, 1.0f, f, 0);
    }
}

/* ---------------------------------------------------------------- the flip's run ---- */

int portFlip3dSpmBusy(void) {
    return sActive;
}

void portFlip3dSpmStop(const char* why) {
    if (sActive) {
        effLog("stopped (%s)", why);
    }
    sActive = 0;
    sFrames = 0;
    poseDrop();
}

int portFlip3dSpmStart(int into) {
    MarioWork* mario = marioGetPtr();
    char why[200];
    Vec at, scr;
    if (mario == NULL || !portSpmLinked()) {
        return 0;
    }
    portFlip3dSpmStop("a new flip");
    effLoad(); /* (the ring: skipped quietly if it can't be read) */
    if (!portSpmModelInstall("OFF_rot", sPoseName, sizeof(sPoseName), why, sizeof(why))) {
        effLog("no card: %s", why);
        return 0;
    }
    if (!portCosmeticPoolRoom() || (sPose = animPoseEntry(sPoseName, 2)) < 0) {
        sPose = -1;
        effLog("%s", "no card: no room for its pose");
        return 0;
    }
    /* (its back, "|ura", turns through both animations: 0..90 in A_1, 90..180 in A_5; the fronts "|omote" and
       "|omote1" each through one) */
    sGroupFront = animPoseGetGroupIdx(sPose, "|ura");
    sGroupBg = animPoseGetGroupIdx(sPose, "|bg");
    if (sGroupFront < 0) {
        effLog("%s", "no card: OFF_rot has no |ura");
        poseDrop();
        return 0;
    }
    /* the card turns away on Mario's facing side (SPM: A_1, or A_3 the other way) */
    sLeft = mario->displayDirection > 180.0f;
    animPoseSetAnim(sPose, sLeft ? "A_3" : "A_1", TRUE);
    /* the box round Mario's middle, where it stays (SPM measures it once, at the start) */
    at.x = mario->position.x;
    at.y = mario->position.y + 24.0f;
    at.z = mario->position.z;
    getScreenPoint(&at, &scr);
    sCx = scr.x;
    sCy = scr.y;
    sInto = into;
    snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
    sActive = 1;
    sFrames = 0;
    sFrameClock = portGameClockPeek();
    pixlSfx("SFX_P_MARIO_3D2D_EFFECT1", "SFX_MARIO_HAMMER_SWING1");
    pixlSfx("SFX_P_MARIO_3D2D_CURSOR1", NULL);
    printf("[flip3d] spm box: %s, the card turning %s (a/OFF_rot %s)\n", into ? "into 3D" : "back to 2D",
           sLeft ? "left" : "right", sLeft ? "A_3" : "A_1");
    fflush(stdout);
    return 1;
}

/* each game frame: 1 on the frame the card stands edge-on (the dimension changes then), else 0 */
int portFlip3dSpmFrame(void) {
    int edge = 0;
    if (!sActive) {
        return 0;
    }
    if (strcmp(sMap, gp->currentMapName) != 0) {
        portFlip3dSpmStop("a room change");
        return 0;
    }
    if (!poseOk() && sFrames < 2 * CARD_FRAMES) {
        portFlip3dSpmStop("its pose gone");
        return sFrames < CARD_FRAMES; /* (still to change: change now) */
    }
    sFrames++;
    sFrameClock = portGameClockPeek();
    if (sFrames == CARD_FRAMES) {
        edge = 1;
        if (poseOk()) {
            animPoseSetAnim(sPose, sLeft ? "A_6" : "A_5", TRUE);
        }
        pixlSfx(sInto ? "SFX_P_MARIO_3D2D_CHANGE1" : "SFX_P_MARIO_3D2D_CHANGE2", "SFX_MARIO_HAMMER_SWING1");
        pixlSfx(sInto ? "SFX_P_MARIO_3D1" : "SFX_P_MARIO_2D1", NULL);
        printf("[flip3d] spm box: edge-on, %s (a/OFF_rot %s)\n", sInto ? "into 3D" : "back to 2D",
               sLeft ? "A_6" : "A_5");
        fflush(stdout);
    }
    if (sFrames >= 2 * CARD_FRAMES) {
        poseDrop();
    }
    if (sFrames >= 2 * CARD_FRAMES && (sRingRoot < 0 || sFrames >= sRingFrames)) {
        sActive = 0;
        effLog("%s", "done");
        return edge;
    }
    dispEntry(CAMERA_2D, 0.0f, 3, boxDisp, NULL);
    return edge;
}
