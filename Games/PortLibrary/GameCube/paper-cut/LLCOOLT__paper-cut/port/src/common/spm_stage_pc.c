/* Super Paper Mario's Pixls posed on the CPU for the launcher's stage (port/include/port/spm_stage.h). The model is
 * the linked disc's a/FRY_* (Super Paper Mario's AnimPose files are TTYD's format: spm_models_pc.c), decoded as the
 * game decodes its own (port/include/port/anim_pc.h) and posed by animdrv.c's own rules, kept to the parts a Pixl
 * uses: animPoseMain's keyframe deltas (vertices, nodes, visibility, texture animation) and its Hermite in-betweens
 * of the nodes, dispProc's walk of the group tree with pushGXModelMtx's transform and joint matrices, renderProc's
 * fans, animSetMaterial_Texture's texture choice and matrix, and animSetCullMode's culling. Normals, lighting, the
 * paper turn, Vivian's hair and the paper overlays are left out (a Pixl has none of them on the stage). */
#include "port/spm_stage.h"
#include "port/anim_check.h"
#include "port/anim_pc.h"
#include "port/bedecode.h"
#include "port/pm64.h" /* portPm64DecodeTexture */
#include "port/spm.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "driver/animdrv.h"

#define MODEL_MAX (8u << 20)
#define TEX_SIDE_MAX 1024
#define TREE_DEPTH_MAX 64

/* the Pixls' models on the disc, spm.h's order (spm_pixl_party_pc.c's kPixls) */
static const char* const kFile[PORT_SPM_PIXLS] = {"FRY_infom", "FRY_throw", "FRY_bakudan", "FRY_slit", "FRY_hipat",
                                                  "FRY_move",  "FRY_mekri", "FRY_hummr",   "FRY_mini", "FRY_count",
                                                  "FRY_dash",  "FRY_pkyrn", "FRY_info2"};

static uint32_t rd32(const unsigned char* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

void portSpmStageRawFree(PortSpmStageRaw* raw) {
    int i;
    if (raw == NULL) {
        return;
    }
    free(raw->model);
    raw->model = NULL;
    for (i = 0; i < PORT_SPM_STAGE_TEX_MAX; i++) {
        free(raw->texRgba[i]);
        raw->texRgba[i] = NULL;
    }
    raw->texCount = 0;
}

/* the texture file (a TPL: 0x0020AF30, its count, its table of image and palette headers) decoded into raw */
static void readTextures(const unsigned char* t, size_t size, PortSpmStageRaw* raw) {
    uint32_t count, table, i;
    if (t == NULL || size < 12 || rd32(t) != 0x0020AF30u) {
        return;
    }
    count = rd32(t + 4);
    table = rd32(t + 8);
    if (count > PORT_SPM_STAGE_TEX_MAX) {
        count = PORT_SPM_STAGE_TEX_MAX;
    }
    for (i = 0; i < count && table + i * 8 + 8 <= size; i++) {
        const uint32_t img = rd32(t + table + i * 8);
        uint32_t fmt, data;
        int w, h;
        raw->texCount = (int)i + 1;
        if (img + 12 > size) {
            continue;
        }
        h = (int)(((uint32_t)t[img] << 8) | t[img + 1]);
        w = (int)(((uint32_t)t[img + 2] << 8) | t[img + 3]);
        fmt = rd32(t + img + 4);
        data = rd32(t + img + 8);
        if (w <= 0 || h <= 0 || w > TEX_SIDE_MAX || h > TEX_SIDE_MAX || data >= size) {
            continue;
        }
        {
            /* (the decoder reads whole blocks: 8 x 8 for CMPR, 4 x 4 or 8 x 4 for the rest, at most 4 bytes a texel) */
            const size_t need = (size_t)((w + 7) / 8 * 8) * (size_t)((h + 7) / 8 * 8) * 4;
            unsigned char* rgba;
            if (size - data < (fmt == 14 ? need / 8 : fmt == 6 ? need : need / 2)) {
                continue;
            }
            rgba = (unsigned char*)calloc((size_t)w * (size_t)h, 4);
            if (rgba == NULL) {
                continue;
            }
            if (!portPm64DecodeTexture(t + data, (int)fmt, w, h, rgba)) {
                free(rgba);
                continue;
            }
            raw->texW[i] = w;
            raw->texH[i] = h;
            raw->texRgba[i] = rgba;
        }
    }
}

int portSpmStageRead(int which, PortSpmStageRaw* raw) {
    char path[128], tex[80], why[160];
    unsigned char* m;
    unsigned char* t;
    size_t mSize = 0, tSize = 0;
    memset(raw, 0, sizeof(*raw));
    if (which < 1 || which > PORT_SPM_PIXLS || !portSpmLinked()) {
        return 0;
    }
    snprintf(path, sizeof(path), "a/%s", kFile[which - 1]);
    m = (unsigned char*)portSpmLoad(path, MODEL_MAX, &mSize);
    if (m == NULL || mSize < 0x1B0 || !portAnimCheckModel(m, (uint32_t)mSize, NULL, NULL, why, sizeof(why))) {
        printf("[launcher] Pixl %s: not read (%s)\n", kFile[which - 1], m == NULL ? "not on the disc" : why);
        fflush(stdout);
        free(m);
        return 0;
    }
    portSpmModelHideGear(m, mSize); /* (as the game is given it: Boomer's body shown) */
    snprintf(tex, sizeof(tex), "%.63s", (const char*)m + 0x44);
    snprintf(path, sizeof(path), "a/%s-", tex);
    t = (unsigned char*)portSpmLoad(path, MODEL_MAX, &tSize);
    if (t == NULL) {
        snprintf(path, sizeof(path), "a/%s", tex);
        t = (unsigned char*)portSpmLoad(path, MODEL_MAX, &tSize);
    }
    readTextures(t, tSize, raw);
    free(t);
    raw->model = m;
    raw->modelSize = mSize;
    return 1;
}

/* ---- the model ---- */

struct PortSpmStageModel {
    unsigned char* blob;
    AnimationPoseData* d;
    Vec* bufPos;    /* the keyframe's vertices (pose->bufferVtxPos) */
    Vec* pos;       /* in between (pose->vtxArrayPos) */
    s8* vis;        /* pose->bufferGroupVisibility */
    float* bufNode; /* pose->bufferNode */
    float* node;    /* pose->nodes */
    AnimTexMtx* texAnim;
    int anim;
    int lastFrameZero;
    /* this draw's output */
    const float (*place)[4];
    PortSpmStageVtx* out;
    int* outTex;
    int count, max;
};

static float sTan[0xB2];

static void decodeError(struct PortDecodeCtx* ctx, const char* msg) {
    (void)ctx;
    printf("[launcher] Pixl model: %s\n", msg);
    fflush(stdout);
}

PortSpmStageModel* portSpmStageOpen(PortSpmStageRaw* raw, const char* name) {
    PortSpmStageModel* m;
    AnimationPoseData* d;
    void (*hook)(struct PortDecodeCtx*, const char*);
    int i;
    if (raw == NULL || raw->model == NULL) {
        return NULL;
    }
    if (sTan[0] == 0.0f) {
        for (i = 0; i < 0xB2; i++) {
            sTan[i] = (float)tan((i - 0x59) * 0.017453289f);
        }
    }
    hook = portAnimErrorHook; /* (a bad file is said and left out, not the game's panic) */
    portAnimErrorHook = decodeError;
    d = portAnimDecode(raw->model, (uint32_t)raw->modelSize, name);
    portAnimErrorHook = hook;
    if (d == NULL) {
        return NULL;
    }
    m = (PortSpmStageModel*)calloc(1, sizeof(*m));
    if (m == NULL) {
        return NULL;
    }
    m->d = d;
    m->bufPos = (Vec*)calloc((size_t)d->bufferPosNum + 1, sizeof(Vec));
    m->pos = (Vec*)calloc((size_t)d->bufferPosNum + 1, sizeof(Vec));
    m->vis = (s8*)calloc((size_t)d->bufferVisibilityNum + 1, 1);
    m->bufNode = (float*)calloc((size_t)d->bufferNodeNum + 24, sizeof(float));
    m->node = (float*)calloc((size_t)d->bufferNodeNum + 24, sizeof(float));
    m->texAnim = (AnimTexMtx*)calloc((size_t)d->bufferTexAnimNum + 1, sizeof(AnimTexMtx));
    if (m->bufPos == NULL || m->pos == NULL || m->vis == NULL ||
        m->bufNode == NULL || m->node == NULL || m->texAnim == NULL) {
        free(m->bufPos);
        free(m->pos);
        free(m->vis);
        free(m->bufNode);
        free(m->node);
        free(m->texAnim);
        free(m);
        return NULL;
    }
    m->blob = raw->model;
    raw->model = NULL;
    m->anim = -1;
    m->lastFrameZero = -1;
    return m;
}

int portSpmStageAnim(const PortSpmStageModel* m, const char* name) {
    int i;
    for (i = 0; m != NULL && i < m->d->animCount; i++) {
        if (strncmp(m->d->anims[i].name, name, sizeof(m->d->anims[i].name)) == 0 && m->d->anims[i].data != NULL) {
            return i;
        }
    }
    return -1;
}

float portSpmStageAnimRate(const PortSpmStageModel* m, int anim, float* loopLen) {
    const AnimData* a;
    int loops;
    *loopLen = 0.0f;
    if (m == NULL || anim < 0 || anim >= m->d->animCount || (a = m->d->anims[anim].data) == NULL || a->loopInfo == NULL) {
        return 1.0f;
    }
    loops = *(const s32*)a->loopInfo != 0;
    if (loops) {
        *loopLen = a->loopInfo[2] - a->loopInfo[1];
    }
    return portSpmPixlLoopRate(m->d, anim);
}

void portSpmStageBounds(const PortSpmStageModel* m, float lo[3], float hi[3]) {
    lo[0] = m->d->bboxMin.x;
    lo[1] = m->d->bboxMin.y;
    lo[2] = m->d->bboxMin.z;
    hi[0] = m->d->bboxMax.x;
    hi[1] = m->d->bboxMax.y;
    hi[2] = m->d->bboxMax.z;
}

/* one keyframe's deltas onto the buffers (animPoseMain's loop body) */
static void applyKey(PortSpmStageModel* m, const AnimData* a, const AnimKeyframe* kf) {
    const AnimationPoseData* d = m->d;
    const u8* p;
    const u8* e;
    long at;
    for (p = a->vtxPosDeltas + kf->vtxPosStart * 4, e = p + kf->vtxPosCount * 4, at = 0; p < e; p += 4) {
        at += p[0];
        if (at < (long)d->bufferPosNum) {
            m->bufPos[at].x += 0.0625f * (float)(s8)p[1];
            m->bufPos[at].y += 0.0625f * (float)(s8)p[2];
            m->bufPos[at].z += 0.0625f * (float)(s8)p[3];
        }
    }
    for (p = a->visDeltas + kf->visStart * 2, e = p + kf->visCount * 2, at = 0; p < e; p += 2) {
        at += p[0];
        if (at < (long)d->bufferVisibilityNum) {
            m->vis[at] = (s8)(m->vis[at] + (s8)p[1]);
        }
    }
    for (p = a->nodeDeltas + kf->nodeStart * 4, e = p + kf->nodeCount * 4, at = 0; p < e; p += 4) {
        at += p[0];
        if (at < (long)d->bufferNodeNum) {
            m->bufNode[at] += 0.0625f * (float)(s8)p[1];
        }
    }
    {
        const AnimTexDelta* t = &a->texDeltas[kf->texStart];
        const AnimTexDelta* te = t + kf->texCount;
        for (at = 0; t < te; t++) {
            at += t->step;
            if (at < (long)d->bufferTexAnimNum) {
                m->texAnim[at].texBindIdx = (u8)(m->texAnim[at].texBindIdx + t->bindAdd);
                m->texAnim[at].transS += t->transS;
                m->texAnim[at].transT += t->transT;
            }
        }
    }
}

static float outTangent(int idx) {
    return sTan[idx < 0 ? 0 : idx >= 0xB2 ? 0xB2 - 1 : idx];
}

/* animPoseMain for the frame cur (frames from the animation's start) */
static void pose(PortSpmStageModel* m, int anim, float cur) {
    const AnimationPoseData* d = m->d;
    const AnimData* a = d->anims[anim].data;
    const int loop = *(const s32*)a->loopInfo;
    float start = a->loopInfo[1], f = a->loopInfo[2], len = f - start, local, tm, t;
    int i, frame, next;
    if (m->anim != anim) {
        m->anim = anim;
        m->lastFrameZero = -1;
    }
    if (len == 0.0f) {
        local = start;
    } else if (loop != 0) {
        tm = cur - start;
        local = tm < 0.0f ? start : cur - (float)(int)(tm / len) * len;
    } else {
        local = cur < start ? start : cur > f ? f : cur;
    }
    for (i = 0; i < a->keyframeCount; i++) {
        if (a->keyframes[i].time > local) {
            break;
        }
    }
    frame = i - 1 < 0 ? 0 : i - 1;
    next = frame + 1;
    if (loop == 0 && next >= a->keyframeCount) {
        next = frame;
    }
    if (loop != 0 && next >= a->keyframeCount) {
        next = 0;
        len = a->loopInfo[2] - a->keyframes[frame].time;
    } else {
        len = a->keyframes[next].time - a->keyframes[frame].time;
    }
    t = len == 0.0f ? 0.0f : (local - a->keyframes[frame].time) / len;
    if (m->lastFrameZero != frame) {
        int k = 0;
        if (m->lastFrameZero == -1 || m->lastFrameZero > frame) {
            memcpy(m->bufPos, d->bufferVtxPos, sizeof(Vec) * d->bufferPosNum);
            memcpy(m->vis, d->groupVisibility, d->bufferVisibilityNum);
            memcpy(m->bufNode, d->nodeData, sizeof(float) * d->bufferNodeNum);
            memcpy(m->texAnim, d->texAnimEntries, sizeof(AnimTexMtx) * d->bufferTexAnimNum);
        } else {
            k = m->lastFrameZero + 1;
        }
        for (; k <= frame; k++) {
            applyKey(m, a, &a->keyframes[k]);
        }
        m->lastFrameZero = frame;
    }
    memcpy(m->pos, m->bufPos, sizeof(Vec) * d->bufferPosNum);
    memcpy(m->node, m->bufNode, sizeof(float) * d->bufferNodeNum);
    if (frame != next && frame <= next) {
        const AnimKeyframe* nk = &a->keyframes[next];
        const float dt = a->keyframes[next].time - a->keyframes[frame].time;
        const float s = 0.0625f * t, t2 = t * t, t3 = t * t2, h = -2.0f * t3 + 3.0f * t2;
        const u8* p;
        const u8* e;
        long at;
        for (p = a->vtxPosDeltas + nk->vtxPosStart * 4, e = p + nk->vtxPosCount * 4, at = 0; p < e; p += 4) {
            at += p[0];
            if (at < (long)d->bufferPosNum) {
                m->pos[at].x += (float)(s8)p[1] * s;
                m->pos[at].y += (float)(s8)p[2] * s;
                m->pos[at].z += (float)(s8)p[3] * s;
            }
        }
        for (p = a->nodeDeltas + nk->nodeStart * 4, e = p + nk->nodeCount * 4, at = 0; p < e; p += 4) {
            const int b = (s8)p[3];
            at += p[0];
            if (at < (long)d->bufferNodeNum && b < 0x59 && b > -0x59) {
                m->node[at] += (t + (t3 - 2.0f * t2)) * (dt * outTangent((s8)p[2] + 0x59)) +
                               h * (0.0625f * (float)(s8)p[1]) + (t3 - t2) * (dt * sTan[b + 0x59]);
            }
        }
    }
}

/* ---- the group tree's matrices (3 x 4, row-major, as Mtx) ---- */

typedef float M34[3][4];

static void mIdent(M34 m) {
    memset(m, 0, sizeof(M34));
    m[0][0] = m[1][1] = m[2][2] = 1.0f;
}
static void mMul(M34 a, M34 b, M34 out) {
    M34 r;
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            r[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + (j == 3 ? a[i][3] : 0.0f);
        }
    }
    memcpy(out, r, sizeof(M34));
}
static void mTrans(M34 m, float x, float y, float z) {
    mIdent(m);
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}
static void mScale(M34 m, float x, float y, float z) {
    mIdent(m);
    m[0][0] = x;
    m[1][1] = y;
    m[2][2] = z;
}
/* PSMTXRotRad's */
static void mRot(M34 m, char axis, float deg) {
    const float r = 0.017453292f * deg, s = sinf(r), c = cosf(r);
    mIdent(m);
    if (axis == 'x') {
        m[1][1] = c;
        m[1][2] = -s;
        m[2][1] = s;
        m[2][2] = c;
    } else if (axis == 'y') {
        m[0][0] = c;
        m[0][2] = s;
        m[2][0] = -s;
        m[2][2] = c;
    } else {
        m[0][0] = c;
        m[0][1] = -s;
        m[1][0] = s;
        m[1][1] = c;
    }
}
static void mRotBy(M34 m, char axis, float deg) {
    M34 r;
    if (deg != 0.0f) {
        mRot(r, axis, deg);
        mMul(m, r, m);
    }
}

/* pushGXModelMtx_TransformNode__'s matrix */
static void transformNode(const AnimPoseNode* n, M34 out) {
    M34 trans, scale, rot, tmp;
    const float sx = n->scale.x, sy = n->scale.y, sz = n->scale.z;
    int flags = 0;
    mIdent(trans);
    mIdent(scale);
    if (n->translation.x != 0.0f || n->translation.y != 0.0f || n->translation.z != 0.0f) {
        mTrans(trans, n->translation.x, n->translation.y, n->translation.z);
        flags |= 1;
    }
    if (sx != 1.0f || sy != 1.0f || sz != 1.0f) {
        mScale(scale, sx, sy, sz);
        flags |= 2;
    }
    if (n->scaleCenter.x != 0.0f || n->scaleCenter.y != 0.0f || n->scaleCenter.z != 0.0f) {
        if (flags & 2) {
            mTrans(tmp, n->scaleTranslation.x + n->scaleCenter.x, n->scaleTranslation.y + n->scaleCenter.y,
                   n->scaleTranslation.z + n->scaleCenter.z);
            mMul(tmp, scale, scale);
            mTrans(tmp, -n->scaleCenter.x, -n->scaleCenter.y, -n->scaleCenter.z);
            mMul(scale, tmp, scale);
        } else if (n->scaleTranslation.x != 0.0f || n->scaleTranslation.y != 0.0f || n->scaleTranslation.z != 0.0f) {
            mTrans(scale, n->scaleTranslation.x, n->scaleTranslation.y, n->scaleTranslation.z);
            flags |= 2;
        }
    }
    mIdent(rot);
    if (n->rot1.z != 0.0f || n->rot1.y != 0.0f || n->rot1.x != 0.0f) {
        mRotBy(rot, 'z', 2.0f * n->rot1.z);
        mRotBy(rot, 'y', 2.0f * n->rot1.y);
        mRotBy(rot, 'x', 2.0f * n->rot1.x);
        flags |= 4;
    }
    if (n->rotationCenter.x != 0.0f || n->rotationCenter.y != 0.0f || n->rotationCenter.z != 0.0f) {
        if (flags & 4) {
            mTrans(tmp, n->rotationTranslation.x + n->rotationCenter.x, n->rotationTranslation.y + n->rotationCenter.y,
                   n->rotationTranslation.z + n->rotationCenter.z);
            mMul(tmp, rot, rot);
            mTrans(tmp, -n->rotationCenter.x, -n->rotationCenter.y, -n->rotationCenter.z);
            mMul(rot, tmp, rot);
        } else if (n->rotationTranslation.x != 0.0f || n->rotationTranslation.y != 0.0f ||
                   n->rotationTranslation.z != 0.0f) {
            mTrans(rot, n->rotationTranslation.x, n->rotationTranslation.y, n->rotationTranslation.z);
            flags |= 4;
        }
    }
    mIdent(out);
    if (flags & 1) {
        mMul(out, trans, out);
    }
    if (flags & 4) {
        mMul(out, rot, out);
    }
    if (flags & 2) {
        mMul(out, scale, out);
    }
}

/* pushGXModelMtx_JointNode__'s (its parent's scale sx, sy, sz undone; the conditions as the game has them) */
static void jointNode(const AnimPoseNode* n, float sx, float sy, float sz, M34 out) {
    M34 trans, iscale, scale, rot;
    int flags = 0;
    mIdent(trans);
    mIdent(iscale);
    mIdent(scale);
    if (n->translation.x != 0.0f || n->translation.y != 0.0f || n->translation.z != 0.0f) {
        mTrans(trans, n->translation.x, n->translation.y, n->translation.z);
        flags |= 1;
    }
    if (1.0f != sx || 1.0f != sy || 1.0f == sz) {
        if (sx != 0.0f && sy != 0.0f && sz != 0.0f) {
            mScale(iscale, 1.0f / sx, 1.0f / sy, 1.0f / sz);
        }
        flags |= 2;
    }
    if (1.0f != n->scale.x || 1.0f != n->scale.y || 1.0f == n->scale.z) {
        mScale(scale, n->scale.x, n->scale.y, n->scale.z);
        flags |= 4;
    }
    mIdent(rot);
    mRotBy(rot, 'z', n->rot2.z);
    mRotBy(rot, 'y', n->rot2.y);
    mRotBy(rot, 'x', n->rot2.x);
    mRotBy(rot, 'z', 2.0f * n->rot1.z);
    mRotBy(rot, 'y', 2.0f * n->rot1.y);
    mRotBy(rot, 'x', 2.0f * n->rot1.x);
    mIdent(out);
    if (flags & 1) {
        mMul(out, trans, out);
    }
    if (flags & 2) {
        mMul(out, iscale, out);
    }
    mMul(out, rot, out);
    if (flags & 4) {
        mMul(out, scale, out);
    }
}

static uint32_t idx16(const u32* p) {
    return portBE32((const unsigned char*)p) & 0xFFFFu;
}
static float beF32(const float* p) {
    union {
        uint32_t u;
        float f;
    } v;
    v.u = portBE32((const unsigned char*)p);
    return v.f;
}

/* renderProc's fans of shape shapeId under model matrix mtx */
static void shapeTris(PortSpmStageModel* m, int shapeId, M34 mtx) {
    const AnimationPoseData* d = m->d;
    const AnimPoseShape* shape;
    M34 full;
    int i, j, k;
    static const int kCull[4] = {2, 1, 3, 0}; /* animSetCullMode: GX_CULL_BACK, _FRONT, _ALL, _NONE */
    int cull;
    if (shapeId < 0 || shapeId >= d->shapeCount) {
        return;
    }
    shape = &d->shapes[shapeId];
    cull = kCull[shape->cullMode & 3];
    if (cull == 3) {
        return;
    }
    mMul((float(*)[4])m->place, mtx, full);
    for (i = 0; i < shape->shapeDrawCount; i++) {
        const AnimPoseShapeDraw* draw = &d->draws[shape->shapeDrawStart + i];
        int texImg = -1, arr = -1;
        float tm[2][3] = {{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}};
        if (shape->shapeDrawStart + i >= d->drawCount) {
            break;
        }
        if (draw->texCount > 0) {
            const s32 id = draw->texDataIds[draw->texCount - 1];
            arr = draw->texArrayIds[draw->texCount - 1];
            if (arr >= 8) {
                arr = -1;
            }
            if (id >= 0 && id < d->texDataCount && (u32)id < d->bufferTexAnimNum) {
                const AnimTexMtx* a = &m->texAnim[id];
                s32 bind = d->texData[id].bindId + a->texBindIdx;
                M34 r, tr, sc, all;
                int flags = 0;
                if (bind < 0 || bind >= d->texBindCount) {
                    bind = 0;
                }
                if (d->texBinds[bind].texType != 0) {
                    continue; /* (a paper overlay's: none on the stage) */
                }
                texImg = (int)d->texBinds[bind].texId;
                /* animSetMaterial_Texture's matrix */
                mIdent(r);
                mIdent(tr);
                mIdent(sc);
                if (a->rotate != 0.0f) {
                    M34 t1, t2;
                    flags |= 1;
                    mTrans(t1, 0.5f, 0.5f, 0.0f);
                    mRot(t2, 'z', -a->rotate);
                    mMul(t1, t2, r);
                    mTrans(t1, -0.5f, -0.5f, 0.0f);
                    mMul(r, t1, r);
                }
                if (a->transS != 0.0f || a->transT != 0.0f || a->scaleT != 0.0f) {
                    flags |= 2;
                    mTrans(tr, a->transS, (1.0f - a->transT) - a->scaleT, 0.0f);
                }
                if (a->scaleS != 1.0f || a->scaleT != 1.0f) {
                    flags |= 4;
                    mScale(sc, a->scaleS, a->scaleT, 1.0f);
                }
                mIdent(all);
                if (flags & 1) {
                    mMul(all, r, all);
                }
                if (flags & 2) {
                    mMul(all, tr, all);
                }
                if (flags & 4) {
                    mMul(all, sc, all);
                }
                tm[0][0] = all[0][0];
                tm[0][1] = all[0][1];
                tm[0][2] = all[0][3];
                tm[1][0] = all[1][0];
                tm[1][1] = all[1][1];
                tm[1][2] = all[1][3];
            }
        }
        for (j = 0; j < draw->drawCallCount; j++) {
            const AnimDrawCallEntry* call;
            PortSpmStageVtx fan[3];
            if (draw->firstDrawCall + j >= d->drawCallCount) {
                break;
            }
            call = &d->drawCalls[draw->firstDrawCall + j];
            for (k = 0; k < call->count; k++) {
                PortSpmStageVtx v;
                const uint32_t pi = (uint32_t)shape->vtxPos.first + idx16(d->posIndex + call->first + draw->firstIdPos + k);
                const uint32_t ci =
                    (uint32_t)shape->vtxClr0.first + idx16(d->clr0Index + call->first + draw->firstIdClr0 + k);
                Vec p = {0.0f, 0.0f, 0.0f};
                if (pi < d->bufferPosNum) {
                    p = m->pos[pi];
                }
                v.x = full[0][0] * p.x + full[0][1] * p.y + full[0][2] * p.z + full[0][3];
                v.y = full[1][0] * p.x + full[1][1] * p.y + full[1][2] * p.z + full[1][3];
                v.z = full[2][0] * p.x + full[2][1] * p.y + full[2][2] * p.z + full[2][3];
                if (ci < d->clr0Num) {
                    memcpy(v.rgba, &d->clr0VtxBuffer[ci], 4);
                } else {
                    v.rgba[0] = v.rgba[1] = v.rgba[2] = v.rgba[3] = 255;
                }
                v.u = v.v = 0.0f;
                if (arr >= 0) {
                    const uint32_t ti =
                        (uint32_t)shape->vtxTex[arr].first + idx16(d->texIndex[arr] + call->first + draw->firstIdTex[arr] + k);
                    if (ti < d->texVtxNum) {
                        const float s = beF32(&d->texVtxBuffer[2 * ti]), t = beF32(&d->texVtxBuffer[2 * ti + 1]);
                        v.u = tm[0][0] * s + tm[0][1] * t + tm[0][2];
                        v.v = tm[1][0] * s + tm[1][1] * t + tm[1][2];
                    }
                }
                if (k == 0) {
                    fan[0] = v;
                    continue;
                }
                if (k >= 2) {
                    /* the fan's triangle (0, k - 1, k), culled by its turn on screen (y down: clockwise is the
                       GameCube's front) */
                    const PortSpmStageVtx* a = &fan[0];
                    const PortSpmStageVtx* b = &fan[1];
                    const float area = (b->x - a->x) * (v.y - a->y) - (b->y - a->y) * (v.x - a->x);
                    const int front = area > 0.0f;
                    if (!((cull == 2 && !front) || (cull == 1 && front)) && m->count < m->max) {
                        m->out[m->count * 3] = fan[0];
                        m->out[m->count * 3 + 1] = fan[1];
                        m->out[m->count * 3 + 2] = v;
                        m->outTex[m->count] = texImg;
                        m->count++;
                    }
                }
                fan[1] = v;
            }
        }
    }
}

/* dispProc's walk: the group, its children under it, then its brothers */
static void walk(PortSpmStageModel* m, int parent, int group, M34 mtx, int depth) {
    const AnimationPoseData* d = m->d;
    int steps = 0;
    while (group >= 0 && group < d->groupCount && depth < TREE_DEPTH_MAX && steps++ < d->groupCount) {
        const AnimPoseGroup* g = &d->groups[group];
        if (g->visibilityId >= 0 && (u32)g->visibilityId < d->bufferVisibilityNum && m->vis[g->visibilityId] &&
            g->nodeId >= 0 && (u32)g->nodeId + 24 <= d->bufferNodeNum + 24) {
            const AnimPoseNode* n = (const AnimPoseNode*)(m->node + g->nodeId);
            M34 local, here;
            if (g->useSSC) {
                float sx = 1.0f, sy = 1.0f, sz = 1.0f;
                if (parent >= 0 && d->groups[parent].useSSC) {
                    const AnimPoseNode* pn = (const AnimPoseNode*)(m->node + d->groups[parent].nodeId);
                    sx = pn->scale.x;
                    sy = pn->scale.y;
                    sz = pn->scale.z;
                }
                jointNode(n, sx, sy, sz, local);
            } else {
                transformNode(n, local);
            }
            mMul(mtx, local, here);
            shapeTris(m, g->shapeId, here);
            walk(m, group, g->childGroupId, here, depth + 1);
        }
        group = g->brotherGroupId; /* (the brothers share the parent: the loop for dispProc's tail call) */
    }
}

int portSpmStageTris(PortSpmStageModel* m, int anim, float frame, const float place[3][4], PortSpmStageVtx* vtx,
                     int* tex, int max) {
    M34 id;
    if (m == NULL || anim < 0 || anim >= m->d->animCount || m->d->anims[anim].data == NULL ||
        m->d->anims[anim].data->keyframeCount <= 0) {
        return 0;
    }
    pose(m, anim, frame);
    m->place = place;
    m->out = vtx;
    m->outTex = tex;
    m->count = 0;
    m->max = max;
    mIdent(id);
    walk(m, -1, m->d->groupCount - 1, id, 0);
    return m->count;
}
