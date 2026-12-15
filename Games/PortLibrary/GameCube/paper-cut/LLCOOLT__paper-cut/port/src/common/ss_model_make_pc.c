/* A CGFX model made into the game's own model and texture files (port/include/port/ss_model_make.h).
 *
 * The model file (include/driver/animdrv.h AnimationPoseData; tools/port/ttyd_anim.py reads and writes the same):
 *  - a group for each bone, its node the bone's rest scale, rotation and translation (a transform node:
 *    T * R * S with R = Rz Ry Rx, the rotation stored as half degrees, as the game keeps rot1; a joint node,
 *    T * S(parent)^-1 * R * S, for segment scale compensation: useSSC 2 + the parent's group), its children the
 *    bone's; then a group under a bone for each part of a mesh drawn on that bone (a shape of its own, its node
 *    the identity, its visibility the mesh's), and a root group last (the game draws from the last group);
 *  - each part's vertices in its bone's space (a triangle whose corners sit on other bones goes with its first
 *    corner's, the others brought into that bone's space at rest), one fan of three a triangle, culled as its
 *    material is (PORT_ANIM_CULL_OWN);
 *  - each material's draw: its texture (texData / texAnim / texBinds, wrap from the sampler), its texture
 *    coordinator's rest transform folded into the coordinates (s = u', t = 1 - v': the texture's top row first),
 *    its diffuse colour folded into the vertex colours; a white texture for one with none;
 *  - each animation (the names of the three kinds together) sampled every keyStep Sticker Star frames: node
 *    deltas in 1/16 with the curve's slopes as the game's tangent angles (cubic Hermite between keys, as
 *    animPoseMain blends), texture-coordinate translations as the slots' offsets, mesh visibility as the
 *    groups'. A looping one ends on a key equal to its first.
 * The texture file: every texture RGBA8 (GX_TF_RGBA8 4x4 blocks), linear filtering. */
#include "port/ss_model_make.h"

#include "port/anim_pc.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NODE_FLOATS 24
#define MAX_FAN_VERTS 60000 /* (16-bit indices a shape) */

/* ---- A growing big-endian buffer ---- */

typedef struct Buf {
    uint8_t* p;
    size_t n, cap;
    int fail;
} Buf;

static void bput(Buf* b, const void* d, size_t n) {
    if (b->fail) {
        return;
    }
    if (b->n + n > b->cap) {
        size_t cap = b->cap ? b->cap : 4096;
        uint8_t* q;
        while (cap < b->n + n) {
            cap *= 2;
        }
        q = (uint8_t*)realloc(b->p, cap);
        if (q == NULL) {
            b->fail = 1;
            return;
        }
        b->p = q;
        b->cap = cap;
    }
    if (d != NULL) {
        memcpy(b->p + b->n, d, n);
    } else {
        memset(b->p + b->n, 0, n);
    }
    b->n += n;
}

static void wr32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v;
}

static void wrf(uint8_t* p, float f) {
    uint32_t v;
    memcpy(&v, &f, 4);
    wr32(p, v);
}

static void bu32(Buf* b, uint32_t v) {
    uint8_t q[4];
    wr32(q, v);
    bput(b, q, 4);
}

static void bf(Buf* b, float f) {
    uint8_t q[4];
    wrf(q, f);
    bput(b, q, 4);
}

static void bu8(Buf* b, uint8_t v) {
    bput(b, &v, 1);
}

static void balign(Buf* b, size_t a) {
    while (b->n % a != 0) {
        bu8(b, 0);
    }
}

/* ---- Matrices (row-major 3x4) ---- */

static void invert34(const float m[3][4], float o[3][4]) {
    const float a = m[0][0], b = m[0][1], c = m[0][2], d = m[1][0], e = m[1][1], f = m[1][2], g = m[2][0],
                h = m[2][1], i = m[2][2];
    const float A = e * i - f * h, B = -(d * i - f * g), C = d * h - e * g;
    float det = a * A + b * B + c * C;
    int r;
    if (fabsf(det) < 1e-12f) {
        memset(o, 0, sizeof(float) * 12);
        o[0][0] = o[1][1] = o[2][2] = 1.0f;
        return;
    }
    det = 1.0f / det;
    o[0][0] = A * det, o[0][1] = -(b * i - c * h) * det, o[0][2] = (b * f - c * e) * det;
    o[1][0] = B * det, o[1][1] = (a * i - c * g) * det, o[1][2] = -(a * f - c * d) * det;
    o[2][0] = C * det, o[2][1] = -(a * h - b * g) * det, o[2][2] = (a * e - b * d) * det;
    for (r = 0; r < 3; r++) {
        o[r][3] = -(o[r][0] * m[0][3] + o[r][1] * m[1][3] + o[r][2] * m[2][3]);
    }
}

static void xform(const float m[3][4], const float* v, float w, float* out) {
    int r;
    for (r = 0; r < 3; r++) {
        out[r] = m[r][0] * v[0] + m[r][1] * v[1] + m[r][2] * v[2] + m[r][3] * w;
    }
}

static void mul34(const float a[3][4], const float b[3][4], float o[3][4]) {
    int r, k;
    for (r = 0; r < 3; r++) {
        for (k = 0; k < 4; k++) {
            o[r][k] = a[r][0] * b[0][k] + a[r][1] * b[1][k] + a[r][2] * b[2][k] + (k == 3 ? a[r][3] : 0.0f);
        }
    }
}

/* ---- Parts: a mesh's triangles on one bone ---- */

typedef struct Part {
    int mesh, bone;
    int first, count; /* its triangles in the part order list */
    char name[64];
} Part;

/* A position that doesn't move with its part's bone alone: a smooth-skinned vertex (several bones blended), or a
 * corner of a triangle on another bone. The game moves a part rigidly with its group, so each animation key also
 * carries this position's own move (vertex deltas, in the part's space): where the blend puts it, as the 3DS skins
 * it, less where its group's matrix alone would. Without it a skinned strip, Gooper Blooper's tentacles, bends
 * only at the parts' seams: straight poles where Sticker Star has curls. */
typedef struct SkinPos {
    int pos;             /* its index in the model's positions */
    int bone;            /* its part's bone */
    const CtrVertex* v;
    float l[3];          /* where it is at rest in that bone's space (Sticker Star units) */
} SkinPos;

#define SKIN_STEP 2 /* (1/16 units: a position's move is written once it's off by this much, 1/8 of a unit) */

/* one position's delta at step `step` from the last: entries of at most 127 a component, the first with the step */
static void vtxChunks(Buf* out, int step, const int d[3]) {
    int r[3] = {d[0], d[1], d[2]}, first = 1, e;
    while (step > 255) {
        bu8(out, 255), bu8(out, 0), bu8(out, 0), bu8(out, 0);
        step -= 255;
    }
    do {
        bu8(out, (uint8_t)(first ? step : 0));
        for (e = 0; e < 3; e++) {
            const int v = r[e] > 127 ? 127 : r[e] < -128 ? -128 : r[e];
            bu8(out, (uint8_t)(int8_t)v);
            r[e] -= v;
        }
        first = 0;
    } while (r[0] != 0 || r[1] != 0 || r[2] != 0);
}

/* ---- Animation encoding ---- */

static int clampAngle(double deg) {
    int a = (int)floor(deg + 0.5);
    return a > 88 ? 88 : a < -88 ? -88 : a;
}

/* a node delta n (1/16) with slopes sa, sb (value units a game frame) as its chunks into out (index step on the
   first); the slopes shared out by each chunk's part of n, the last chunk taking the rounding */
static void nodeChunks(Buf* out, int step, int n, double sa, double sb) {
    int vals[64], count = 0, k;
    int rest = n;
    double usedA = 0.0, usedB = 0.0;
    while (rest > 127 && count < 63) {
        vals[count++] = 127;
        rest -= 127;
    }
    while (rest < -128 && count < 63) {
        vals[count++] = -128;
        rest += 128;
    }
    if (rest != 0 || count == 0) {
        vals[count++] = rest;
    }
    for (k = 0; k < count; k++) {
        int a, b;
        if (k == count - 1) {
            a = clampAngle(atan(sa - usedA) * 57.29577951308232);
            b = clampAngle(atan(sb - usedB) * 57.29577951308232);
        } else {
            const double f = n != 0 ? (double)vals[k] / n : 0.0;
            a = clampAngle(atan(sa * f) * 57.29577951308232);
            b = clampAngle(atan(sb * f) * 57.29577951308232);
        }
        usedA += tan(a / 57.29577951308232);
        usedB += tan(b / 57.29577951308232);
        bu8(out, (uint8_t)(k == 0 ? step : 0));
        bu8(out, (uint8_t)(int8_t)vals[k]);
        bu8(out, (uint8_t)(int8_t)a);
        bu8(out, (uint8_t)(int8_t)b);
    }
}

/* index steps over 255: filler entries (step 255, nothing added) first; the step left */
static int fill4(Buf* out, int step) {
    while (step > 255) {
        bu8(out, 255), bu8(out, 0), bu8(out, 0), bu8(out, 0);
        step -= 255;
    }
    return step;
}

static int fill2(Buf* out, int step) {
    while (step > 255) {
        bu8(out, 255), bu8(out, 0);
        step -= 255;
    }
    return step;
}

static int listed(const char* list, const char* name) {
    const size_t n = strlen(name);
    if (list == NULL || list[0] == '\0') {
        return 1;
    }
    while (*list != '\0') {
        const size_t k = strcspn(list, ",");
        if (k == n && strncmp(list, name, n) == 0) {
            return 1;
        }
        list += k;
        list += *list == ',';
        while (*list == ' ') {
            list++;
        }
    }
    return 0;
}

/* One animation's AnimData into out */
static int makeAnim(const CtrCgfx* c, const SsMakeOptions* o, const char* name, int nb, const float* rest,
                    int groupOfBone0, int meshes, int mats, const float (*restUv)[2], const SkinPos* skin, int S,
                    Buf* out, float bbox[6]) {
    const int kinds[3] = {ctrCgfxAnimFind(c, CTR_ANIM_SKELETAL, name), ctrCgfxAnimFind(c, CTR_ANIM_MATERIAL, name),
                          ctrCgfxAnimFind(c, CTR_ANIM_VISIBILITY, name)};
    float frames = 0.0f;
    int loops = -1, k, K, j, m;
    float* vals;
    double* times;
    uint8_t* vis;
    float* uv;
    CtrSrt* loc;
    Buf keys = {0}, tex = {0}, visd = {0}, node = {0}, vtx = {0};
    const int nv = nb * 9;
    int* sq = NULL;               /* each key's skinned positions' offsets (1/16 units, x y z) */
    int* sent = NULL;             /* what the keys so far have moved each */
    float (*pw)[3][4] = NULL;     /* the key's bone matrices */
    float (*bind)[3][4] = NULL;   /* the rest's inverses */
    for (k = 0; k < 3; k++) {
        if (kinds[k] >= 0) {
            const float f = ctrCgfxAnimFrames(c, k, kinds[k]);
            frames = f > frames ? f : frames;
            if (loops < 0) {
                loops = ctrCgfxAnimLoops(c, k, kinds[k]);
            }
        }
    }
    if (frames < 1.0f) {
        frames = 1.0f;
    }
    K = (int)ceil(frames / (float)o->keyStep) + 1;
    vals = (float*)calloc((size_t)K * (nv > 0 ? nv : 1), sizeof(float));
    times = (double*)calloc((size_t)K, sizeof(double));
    vis = (uint8_t*)calloc((size_t)K * (meshes > 0 ? meshes : 1), 1);
    uv = (float*)calloc((size_t)K * (mats > 0 ? mats : 1) * 2, sizeof(float));
    loc = (CtrSrt*)calloc((size_t)(nb > 0 ? nb : 1), sizeof(CtrSrt));
    if (S > 0 && nb > 0) {
        sq = (int*)calloc((size_t)K * (size_t)S * 3, sizeof(int));
        sent = (int*)calloc((size_t)S * 3, sizeof(int));
        pw = calloc((size_t)nb, sizeof(*pw));
        bind = calloc((size_t)nb, sizeof(*bind));
    }
    if (vals == NULL || times == NULL || vis == NULL || uv == NULL || loc == NULL ||
        (S > 0 && nb > 0 && (sq == NULL || sent == NULL || pw == NULL || bind == NULL))) {
        free(vals), free(times), free(vis), free(uv), free(loc), free(sq), free(sent), free(pw), free(bind);
        return 0;
    }
    for (j = 0; bind != NULL && j < nb; j++) {
        invert34(ctrCgfxBone(c, j)->world, bind[j]);
    }
    /* the samples */
    for (k = 0; k < K; k++) {
        float f = (float)(k * o->keyStep);
        float* v = vals + (size_t)k * nv;
        if (f > frames) {
            f = frames;
        }
        times[k] = (double)f * o->frameRate;
        if (nb > 0 && ctrCgfxBoneCount(c) > 0) {
            ctrCgfxSampleSkeleton(c, kinds[0], loops == 1 && f >= frames ? 0.0f : f, loc);
        }
        for (j = 0; j < nb && ctrCgfxBoneCount(c) > 0; j++) {
            v[j * 9 + 0] = loc[j].translate[0] * o->scale;
            v[j * 9 + 1] = loc[j].translate[1] * o->scale;
            v[j * 9 + 2] = loc[j].translate[2] * o->scale;
            v[j * 9 + 3] = loc[j].scale[0];
            v[j * 9 + 4] = loc[j].scale[1];
            v[j * 9 + 5] = loc[j].scale[2];
            for (m = 0; m < 3; m++) {
                double d = loc[j].rotate[m] * 28.64788975654116; /* (half degrees) */
                if (k > 0) { /* (unwrapped against the last key: a turn through 180 stays a turn) */
                    const double prev = vals[(size_t)(k - 1) * nv + j * 9 + 6 + m];
                    while (d - prev > 90.0) {
                        d -= 180.0;
                    }
                    while (d - prev < -90.0) {
                        d += 180.0;
                    }
                }
                v[j * 9 + 6 + m] = (float)d;
            }
        }
        if (sq != NULL) {
            /* the skinned positions: the blend of their bones (as the 3DS skins), into their part's space */
            int si;
            ctrCgfxWorld(c, loc, pw);
            for (si = 0; si < S; si++) {
                const SkinPos* sp = &skin[si];
                const CtrVertex* x = sp->v;
                const int one = x->bone >= 0 && x->bone < nb ? x->bone : 0;
                const int n = x->skinCount > 0 ? x->skinCount : 1;
                float at[3] = {0, 0, 0}, l[3], back[3][4];
                int q, e;
                for (q = 0; q < n; q++) {
                    const int b = x->skinCount > 0 ? x->skinBone[q] : one;
                    const float w = x->skinCount > 0 ? x->skinWeight[q] : 1.0f;
                    float sk[3][4], r[3];
                    if (b < 0 || b >= nb) {
                        continue;
                    }
                    mul34(pw[b], bind[b], sk);
                    xform(sk, x->pos, 1.0f, r);
                    for (e = 0; e < 3; e++) {
                        at[e] += w * r[e];
                    }
                }
                invert34(pw[sp->bone], back);
                xform(back, at, 1.0f, l);
                for (e = 0; e < 3; e++) {
                    sq[((size_t)k * S + si) * 3 + e] = (int)floor((l[e] - sp->l[e]) * o->scale * 16.0 + 0.5);
                }
            }
        }
        if (meshes > 0) {
            ctrCgfxSampleVisibility(c, kinds[2], loops == 1 && f >= frames ? 0.0f : f, vis + (size_t)k * meshes);
        }
        if (mats > 0 && !o->noAnimTex && kinds[1] >= 0) {
            float* five = (float*)calloc((size_t)mats * 5, sizeof(float));
            if (five != NULL) {
                ctrCgfxSampleMaterials(c, kinds[1], loops == 1 && f >= frames ? 0.0f : f, five, NULL);
                for (m = 0; m < mats; m++) {
                    float mt[2][3];
                    ctrCgfxUvMatrix(ctrCgfxMaterial(c, m)->matrixMode, five + m * 5, mt);
                    uv[((size_t)k * mats + m) * 2 + 0] = mt[0][2] - restUv[m][0];
                    uv[((size_t)k * mats + m) * 2 + 1] = mt[1][2] - restUv[m][1];
                }
                free(five);
            }
        }
    }
    /* the keys: deltas from the key before (the first's from the rest) */
    for (k = 0; k < K; k++) {
        uint8_t rec[0x2C];
        const size_t nodeStart = node.n / 4, visStart = visd.n / 2, texStart = tex.n / 12;
        int last = 0, lastSlot = 0;
        const float* v = vals + (size_t)k * nv;
        for (j = 0; j < nv; j++) {
            const int g = j / 9, ch = j % 9;
            const int idx = (groupOfBone0 + g) * NODE_FLOATS + ch;
            const int q = (int)floor((v[j] - rest[j]) * 16.0 + 0.5);
            const int qp = k > 0 ? (int)floor((vals[(size_t)(k - 1) * nv + j] - rest[j]) * 16.0 + 0.5) : 0;
            double sa = 0.0, sb = 0.0;
            if (k > 0) {
                /* the slopes at the segment's two ends, value units a game frame (one-sided at the ends) */
                const int a0 = k - 2 >= 0 ? k - 2 : k - 1, a1 = k;
                const int b0 = k - 1, b1 = k + 1 < K ? k + 1 : k;
                const double ta = times[a1] - times[a0], tb = times[b1] - times[b0];
                sa = ta > 0 ? (vals[(size_t)a1 * nv + j] - vals[(size_t)a0 * nv + j]) / ta : 0.0;
                sb = tb > 0 ? (vals[(size_t)b1 * nv + j] - vals[(size_t)b0 * nv + j]) / tb : 0.0;
                if (fabs(sa) < 0.004 && fabs(sb) < 0.004 && q == qp) {
                    continue;
                }
            } else if (q == 0) {
                continue;
            }
            nodeChunks(&node, fill4(&node, idx - last), q - qp, sa, sb);
            last = idx;
        }
        last = 0;
        for (m = 0; m < meshes; m++) {
            const int now = vis[(size_t)k * meshes + m] != 0;
            const int before = k > 0 ? vis[(size_t)(k - 1) * meshes + m] != 0 : ctrCgfxMesh(c, m)->visible != 0;
            if (now != before) {
                const int idx = 1 + m;
                bu8(&visd, (uint8_t)fill2(&visd, idx - last));
                bu8(&visd, (uint8_t)(int8_t)(now - before));
                last = idx;
            }
        }
        for (m = 0; m < mats; m++) {
            const float* now = uv + ((size_t)k * mats + m) * 2;
            const float s0 = k > 0 ? uv[((size_t)(k - 1) * mats + m) * 2] : 0.0f;
            const float t0 = k > 0 ? uv[((size_t)(k - 1) * mats + m) * 2 + 1] : 0.0f;
            if (now[0] != s0 || now[1] != t0) {
                int step = m - lastSlot;
                while (step > 255) { /* (a slot step past 255: empty entries) */
                    bu8(&tex, 255), bu8(&tex, 0), bu8(&tex, 0), bu8(&tex, 0), bf(&tex, 0.0f), bf(&tex, 0.0f);
                    step -= 255;
                }
                bu8(&tex, (uint8_t)step), bu8(&tex, 0), bu8(&tex, 0), bu8(&tex, 0);
                bf(&tex, now[0] - s0); /* transS: u' */
                bf(&tex, now[1] - t0); /* transT: v' (t = 1 - v', and the game's matrix takes t - transT) */
                lastSlot = m;
            }
        }
        {
            const size_t vtxStart = vtx.n / 4;
            int si, lastPos = 0;
            for (si = 0; sq != NULL && si < S; si++) {
                const int* now = sq + ((size_t)k * S + si) * 3;
                int* was = sent + (size_t)si * 3;
                int d[3], e, big = 0;
                for (e = 0; e < 3; e++) {
                    d[e] = now[e] - was[e];
                    big |= d[e] >= SKIN_STEP || d[e] <= -SKIN_STEP;
                }
                /* (a looping one's last key back where its first is, exactly) */
                if (!big && !(k == K - 1 && loops == 1 && (d[0] != 0 || d[1] != 0 || d[2] != 0))) {
                    continue;
                }
                vtxChunks(&vtx, skin[si].pos - lastPos, d);
                lastPos = skin[si].pos;
                memcpy(was, now, sizeof(int) * 3);
            }
            wr32(rec + 0x4, (uint32_t)vtxStart), wr32(rec + 0x8, (uint32_t)(vtx.n / 4 - vtxStart));
        }
        wrf(rec, (float)times[k]);
        wr32(rec + 0xC, 0), wr32(rec + 0x10, 0);
        wr32(rec + 0x14, (uint32_t)texStart), wr32(rec + 0x18, (uint32_t)(tex.n / 12 - texStart));
        wr32(rec + 0x1C, (uint32_t)visStart), wr32(rec + 0x20, (uint32_t)(visd.n / 2 - visStart));
        wr32(rec + 0x24, (uint32_t)nodeStart), wr32(rec + 0x28, (uint32_t)(node.n / 4 - nodeStart));
        bput(&keys, rec, sizeof(rec));
    }
    /* the AnimData: header, loop info, keys, vertex deltas (no normals'), texture, visibility and node deltas, value
       keys */
    {
        const size_t at = out->n;
        uint32_t offs[8], counts[8];
        int i;
        uint8_t* h;
        bput(out, NULL, 0x5C);
        offs[0] = (uint32_t)(out->n - at);
        bu32(out, loops == 1 ? 1u : 0u), bf(out, 0.0f), bf(out, (float)(frames * o->frameRate));
        offs[1] = (uint32_t)(out->n - at);
        bput(out, keys.p, keys.n);
        balign(out, 4);
        offs[2] = (uint32_t)(out->n - at);
        bput(out, vtx.p, vtx.n);
        balign(out, 4);
        offs[3] = (uint32_t)(out->n - at); /* (normals: none) */
        offs[4] = (uint32_t)(out->n - at);
        bput(out, tex.p, tex.n);
        balign(out, 4);
        offs[5] = (uint32_t)(out->n - at);
        bput(out, visd.p, visd.n);
        balign(out, 4);
        offs[6] = (uint32_t)(out->n - at);
        bput(out, node.p, node.n);
        balign(out, 4);
        offs[7] = (uint32_t)(out->n - at);
        bf(out, 0.0f), bu32(out, 0);
        counts[0] = 1, counts[1] = (uint32_t)K, counts[2] = (uint32_t)(vtx.n / 4), counts[3] = 0, counts[4] = (uint32_t)(tex.n / 12);
        counts[5] = (uint32_t)(visd.n / 2), counts[6] = (uint32_t)(node.n / 4), counts[7] = 1;
        if (!out->fail) {
            h = out->p + at;
            wr32(h, (uint32_t)(out->n - at));
            for (i = 0; i < 8; i++) {
                wr32(h + 4 + 4 * i, counts[i]);
                wr32(h + 0x24 + 4 * i, offs[i]);
            }
            for (i = 0; i < 6; i++) {
                wrf(h + 0x44 + 4 * i, bbox[i]);
            }
        }
    }
    free(keys.p), free(tex.p), free(visd.p), free(node.p), free(vtx.p);
    free(vals), free(times), free(vis), free(uv), free(loc), free(sq), free(sent), free(pw), free(bind);
    return !out->fail;
}

/* ---- The texture file ---- */

static uint8_t* makeTpl(const CtrCgfx* c, const int* texOf, int count, int white, uint32_t* size) {
    Buf b = {0};
    int i;
    const size_t table = 12, headers = table + 8 * (size_t)count;
    bu32(&b, 0x0020AF30u), bu32(&b, (uint32_t)count), bu32(&b, 12);
    bput(&b, NULL, 8 * (size_t)count + 0x24 * (size_t)count);
    for (i = 0; i < count; i++) {
        int w = 4, h = 4, x, y, bx, by;
        unsigned char* px = NULL;
        uint8_t* hdr;
        if (i != white) {
            px = ctrCgfxTextureDecode(c, texOf[i], &w, &h);
            if (px != NULL && getenv("TTYD_SS_TEX_DUMP") != NULL) {
                /* (tests: each texture as straight RGBA, to look at its alpha: <dir>/<name>_<w>x<h>.rgba) */
                char fn[512];
                FILE* f;
                snprintf(fn, sizeof(fn), "%s/%s_%dx%d.rgba", getenv("TTYD_SS_TEX_DUMP"), ctrCgfxTextureName(c, texOf[i]),
                         w, h);
                if ((f = fopen(fn, "wb")) != NULL) {
                    fwrite(px, 4, (size_t)w * (size_t)h, f);
                    fclose(f);
                }
            }
        }
        if (px == NULL) {
            w = h = 4; /* (white, or one that couldn't be read) */
        }
        balign(&b, 32);
        if (b.fail) {
            free(px);
            break;
        }
        wr32(b.p + table + 8 * i, (uint32_t)(headers + 0x24 * (size_t)i));
        wr32(b.p + table + 8 * i + 4, 0);
        hdr = b.p + headers + 0x24 * (size_t)i;
        hdr[0] = (uint8_t)(h >> 8), hdr[1] = (uint8_t)h, hdr[2] = (uint8_t)(w >> 8), hdr[3] = (uint8_t)w;
        wr32(hdr + 4, 6); /* GX_TF_RGBA8 */
        wr32(hdr + 8, (uint32_t)b.n);
        wr32(hdr + 0xC, 1), wr32(hdr + 0x10, 1); /* (repeat; each draw's wrap is its own: texData) */
        wr32(hdr + 0x14, 1), wr32(hdr + 0x18, 1); /* (linear) */
        for (by = 0; by < h; by += 4) {
            for (bx = 0; bx < w; bx += 4) {
                uint8_t blk[64];
                int k;
                for (k = 0; k < 16; k++) {
                    x = bx + k % 4, y = by + k / 4;
                    {
                        const unsigned char* t = px != NULL && x < w && y < h ? px + ((size_t)y * w + x) * 4 : NULL;
                        static const unsigned char kWhite[4] = {255, 255, 255, 255};
                        if (t == NULL) {
                            t = kWhite;
                        }
                        blk[2 * k] = t[3];
                        blk[2 * k + 1] = t[0];
                        blk[32 + 2 * k] = t[1];
                        blk[33 + 2 * k] = t[2];
                    }
                }
                bput(&b, blk, 64);
            }
        }
        free(px);
    }
    balign(&b, 32);
    if (b.fail) {
        free(b.p);
        return NULL;
    }
    *size = (uint32_t)b.n;
    return b.p;
}

/* ---- The model ---- */

static int cmpPartTri(const void* a, const void* b) {
    const int* x = (const int*)a;
    const int* y = (const int*)b;
    return x[0] != y[0] ? x[0] - y[0] : x[1] != y[1] ? x[1] - y[1] : x[2] - y[2];
}

int ssModelMake(const CtrCgfx* c, const SsMakeOptions* opt, const char* name, uint8_t** model, uint32_t* modelSize,
                uint8_t** texture, uint32_t* textureSize, char* why, size_t whySize) {
    SsMakeOptions o = *opt;
    const int B = ctrCgfxBoneCount(c), nb = B > 0 ? B : 1;
    const int M = ctrCgfxMeshCount(c), mats = ctrCgfxMaterialCount(c);
    float (*world)[3][4] = NULL;
    float (*inv)[3][4] = NULL;
    float (*restUv)[2] = NULL;
    float (*uvm)[2][3] = NULL;
    int* tris = NULL; /* (mesh, bone, triangle) a triangle */
    int triCount = 0, i, m, t, P = 0;
    Part* parts = NULL;
    SkinPos* skin = NULL;
    int S = 0, skinCap = 0;
    int* slot = NULL;
    int *texOf = NULL, *tplOfTex = NULL, tplCount = 0, white = -1;
    float* rest = NULL;
    float bbox[6] = {1e30f, 1e30f, 1e30f, -1e30f, -1e30f, -1e30f};
    Buf f = {0};
    Buf shapes = {0}, drawCalls = {0}, pos = {0}, posIdx = {0}, nrm = {0}, nrmIdx = {0}, clr = {0}, clrIdx = {0},
        texIdx = {0}, texVtx = {0}, texAnim = {0}, texData = {0}, texBinds = {0}, draws = {0}, vis = {0}, nodes = {0},
        groups = {0}, anims = {0};
    char** animNames = NULL;
    int animCount = 0, ok = 0;
    *model = *texture = NULL;
    if (o.scale <= 0.0f) {
        o.scale = 1.0f;
    }
    if (o.frameRate <= 0.0f) {
        o.frameRate = 1.0f;
    }
    if (o.keyStep <= 0) {
        o.keyStep = 1;
    }
    if (!ctrCgfxHasModel(c) || M == 0) {
        snprintf(why, whySize, "no model in it");
        return 0;
    }
    world = calloc((size_t)nb, sizeof(*world));
    inv = calloc((size_t)nb, sizeof(*inv));
    restUv = calloc((size_t)(mats > 0 ? mats : 1), sizeof(*restUv));
    uvm = calloc((size_t)(mats > 0 ? mats : 1), sizeof(*uvm));
    texOf = calloc((size_t)(mats + 1), sizeof(int));
    tplOfTex = calloc((size_t)(ctrCgfxTextureCount(c) + 1), sizeof(int));
    rest = calloc((size_t)nb * 9, sizeof(float));
    if (world == NULL || inv == NULL || restUv == NULL || uvm == NULL || texOf == NULL || tplOfTex == NULL ||
        rest == NULL) {
        snprintf(why, whySize, "out of memory");
        goto done;
    }
    for (i = 0; i < nb; i++) {
        if (B > 0) {
            memcpy(world[i], ctrCgfxBone(c, i)->world, sizeof(world[i]));
        } else {
            memset(world[i], 0, sizeof(world[i]));
            world[i][0][0] = world[i][1][1] = world[i][2][2] = 1.0f;
        }
        invert34(world[i], inv[i]);
        if (B > 0) {
            const CtrBone* bn = ctrCgfxBone(c, i);
            int k;
            for (k = 0; k < 3; k++) {
                rest[i * 9 + k] = bn->translate[k] * o.scale;
                rest[i * 9 + 3 + k] = bn->scale[k];
                rest[i * 9 + 6 + k] = (float)(bn->rotate[k] * 28.64788975654116);
            }
        } else {
            rest[3] = rest[4] = rest[5] = 1.0f;
        }
    }
    /* the textures: each one a material draws (in material order), and a white one for a material without */
    for (i = 0; i <= ctrCgfxTextureCount(c); i++) {
        tplOfTex[i] = -1;
    }
    /* each material's coordinator scale and rotation as its animations hold them (the game's animations only move a
       texture, never size or turn it): some files' rest values are left from another cell (Bowser's: at the rest
       every part drew a piece of another), while their animations all agree. The first included animation with
       material tracks gives them; the translation stays the rest's, the animations' moves deltas from it. */
    {
        float* held = mats > 0 ? (float*)calloc((size_t)mats * 5, sizeof(float)) : NULL;
        int a, found = 0;
        for (a = 0; held != NULL && a < ctrCgfxAnimCount(c, CTR_ANIM_MATERIAL) && !found; a++) {
            if (listed(o.anims, ctrCgfxAnimName(c, CTR_ANIM_MATERIAL, a))) {
                ctrCgfxSampleMaterials(c, a, 0.0f, held, NULL);
                found = 1;
            }
        }
        for (m = 0; m < mats; m++) {
            const CtrMaterial* mt = ctrCgfxMaterial(c, m);
            float five[5] = {mt->uvTranslate[0], mt->uvTranslate[1], mt->uvRotate, mt->uvScale[0], mt->uvScale[1]};
            if (found) {
                five[2] = held[m * 5 + 2], five[3] = held[m * 5 + 3], five[4] = held[m * 5 + 4];
                ctrCgfxUvMatrix(mt->matrixMode, five, uvm[m]);
            } else {
                memcpy(uvm[m], mt->uvMatrix, sizeof(uvm[m]));
            }
            restUv[m][0] = uvm[m][0][2];
            restUv[m][1] = uvm[m][1][2];
        }
        free(held);
    }
    for (m = 0; m < mats; m++) {
        const CtrMaterial* mt = ctrCgfxMaterial(c, m);
        if (mt->texture >= 0 && mt->texture < ctrCgfxTextureCount(c)) {
            if (tplOfTex[mt->texture] < 0) {
                tplOfTex[mt->texture] = tplCount;
                texOf[tplCount++] = mt->texture;
            }
        } else if (white < 0) {
            white = tplCount++;
        }
    }
    if (white < 0) {
        white = tplCount++; /* (a mesh with no material at all draws with it too) */
    }
    /* the parts: each mesh's triangles by the bone of their first corner */
    for (m = 0; m < M; m++) {
        triCount += ctrCgfxMesh(c, m)->triangleCount;
    }
    tris = (int*)malloc(sizeof(int) * 3 * (size_t)(triCount > 0 ? triCount : 1));
    if (tris == NULL) {
        snprintf(why, whySize, "out of memory");
        goto done;
    }
    triCount = 0;
    for (m = 0; m < M; m++) {
        const CtrMesh* x = ctrCgfxMesh(c, m);
        if (getenv("TTYD_SS_MODEL_LOG") != NULL) {
            /* (tests: each mesh's material and triangles, to pick a model's materials to leave out) */
            const CtrMaterial* xm = x->material >= 0 && x->material < mats ? ctrCgfxMaterial(c, x->material) : NULL;
            printf("[ss] mesh %d %s: material %s, %d triangles, texture %s, translucent %d, cull %d, diffuse %d %d %d "
                   "%d, shown at rest %d\n",
                   m, x->name[0] != '\0' ? x->name : "-", xm != NULL ? xm->name : "-", x->triangleCount,
                   xm != NULL && xm->texture >= 0 && xm->texture < ctrCgfxTextureCount(c)
                       ? ctrCgfxTextureName(c, xm->texture)
                       : "-",
                   xm != NULL ? xm->translucent : -1, xm != NULL ? xm->cull : -1, xm != NULL ? xm->diffuse[0] : 0,
                   xm != NULL ? xm->diffuse[1] : 0, xm != NULL ? xm->diffuse[2] : 0, xm != NULL ? xm->diffuse[3] : 0,
                   x->visible != 0);
            if (x->vertexCount > 0) {
                float u0 = 9e9f, u1 = -9e9f, v0 = 9e9f, v1 = -9e9f;
                int q;
                for (q = 0; q < x->vertexCount; q++) {
                    const float* uv = x->vertices[q].uv;
                    u0 = uv[0] < u0 ? uv[0] : u0, u1 = uv[0] > u1 ? uv[0] : u1;
                    v0 = uv[1] < v0 ? uv[1] : v0, v1 = uv[1] > v1 ? uv[1] : v1;
                }
                printf("[ss] mesh %d: texture coordinates %.4f..%.4f by %.4f..%.4f, uv matrix %.4f %.4f %.4f / %.4f %.4f "
                       "%.4f\n",
                       m, u0, u1, v0, v1, xm != NULL ? xm->uvMatrix[0][0] : 0.0f, xm != NULL ? xm->uvMatrix[0][1] : 0.0f,
                       xm != NULL ? xm->uvMatrix[0][2] : 0.0f, xm != NULL ? xm->uvMatrix[1][0] : 0.0f,
                       xm != NULL ? xm->uvMatrix[1][1] : 0.0f, xm != NULL ? xm->uvMatrix[1][2] : 0.0f);
            }
        }
        if (o.hide != NULL && o.hide[0] != '\0' && x->material >= 0 && x->material < mats &&
            listed(o.hide, ctrCgfxMaterial(c, x->material)->name)) {
            continue; /* (left out: its group stays, empty) */
        }
        for (t = 0; t < x->triangleCount; t++) {
            const int b = x->vertices[x->triangles[t * 3]].bone;
            tris[triCount * 3] = m;
            tris[triCount * 3 + 1] = b >= 0 && b < nb ? b : 0;
            tris[triCount * 3 + 2] = t;
            triCount++;
        }
    }
    qsort(tris, (size_t)triCount, sizeof(int) * 3, cmpPartTri);
    parts = (Part*)calloc((size_t)(triCount > 0 ? triCount : 1), sizeof(Part));
    if (parts == NULL) {
        snprintf(why, whySize, "out of memory");
        goto done;
    }
    for (t = 0; t < triCount; t++) {
        if (P == 0 || parts[P - 1].mesh != tris[t * 3] || parts[P - 1].bone != tris[t * 3 + 1] ||
            parts[P - 1].count * 3 >= MAX_FAN_VERTS) {
            Part* p = &parts[P++];
            const CtrMesh* x = ctrCgfxMesh(c, tris[t * 3]);
            int same = 0, k;
            p->mesh = tris[t * 3];
            p->bone = tris[t * 3 + 1];
            p->first = t;
            for (k = 0; k < P - 1; k++) {
                same += parts[k].mesh == p->mesh;
            }
            if (x->name[0] != '\0') {
                snprintf(p->name, sizeof(p->name), same ? "%.50s.%d" : "%.60s", x->name, same);
            } else {
                snprintf(p->name, sizeof(p->name), same ? "mesh%d.%d" : "mesh%d", p->mesh, same);
            }
        }
        parts[P - 1].count++;
    }
    /* the shapes, their draws and vertices */
    for (i = 0; i < P; i++) {
        const Part* p = &parts[i];
        const CtrMesh* x = ctrCgfxMesh(c, p->mesh);
        const int mi = x->material >= 0 && x->material < mats ? x->material : -1;
        const CtrMaterial* mt = mi >= 0 ? ctrCgfxMaterial(c, mi) : NULL;
        const size_t posFirst = pos.n / 12, nrmFirst = nrm.n / 12, clrFirst = clr.n / 4, texFirst = texVtx.n / 8;
        const size_t idxFirst = posIdx.n / 4, callFirst = drawCalls.n / 8;
        const int n = p->count * 3;
        uint8_t rec[0xA8] = {0}, dr[0x6C];
        int k, corner, np = 0;
        /* (one position a vertex of the part, its corners sharing it: the skinned ones' deltas once each) */
        free(slot);
        slot = (int*)malloc(sizeof(int) * (size_t)(x->vertexCount > 0 ? x->vertexCount : 1));
        if (slot == NULL) {
            snprintf(why, whySize, "out of memory");
            goto done;
        }
        for (k = 0; k < x->vertexCount; k++) {
            slot[k] = -1;
        }
        for (k = 0; k < p->count; k++) {
            const int tri = tris[(p->first + k) * 3 + 2];
            for (corner = 0; corner < 3; corner++) {
                const int vi0 = x->triangles[tri * 3 + corner];
                const CtrVertex* v = &x->vertices[vi0];
                float l[3], nl[3], q;
                uint8_t col[4];
                int a;
                if (v->bone == p->bone) {
                    memcpy(l, v->local, sizeof(l));
                } else {
                    xform(inv[p->bone], v->pos, 1.0f, l);
                }
                if (slot[vi0] < 0) {
                    slot[vi0] = np++;
                    bf(&pos, l[0] * o.scale), bf(&pos, l[1] * o.scale), bf(&pos, l[2] * o.scale);
                    if (B > 0 && (v->skinCount > 0 || v->bone != p->bone)) {
                        if (S == skinCap) {
                            SkinPos* g;
                            skinCap = skinCap * 2 + 256;
                            g = (SkinPos*)realloc(skin, sizeof(SkinPos) * (size_t)skinCap);
                            if (g == NULL) {
                                snprintf(why, whySize, "out of memory");
                                goto done;
                            }
                            skin = g;
                        }
                        skin[S].pos = (int)posFirst + slot[vi0];
                        skin[S].bone = p->bone;
                        skin[S].v = v;
                        memcpy(skin[S].l, l, sizeof(l));
                        S++;
                    }
                }
                xform(inv[p->bone], v->nrm, 0.0f, nl);
                q = sqrtf(nl[0] * nl[0] + nl[1] * nl[1] + nl[2] * nl[2]);
                if (q < 1e-6f) {
                    nl[0] = 0.0f, nl[1] = 0.0f, nl[2] = 1.0f, q = 1.0f;
                }
                bf(&nrm, nl[0] / q), bf(&nrm, nl[1] / q), bf(&nrm, nl[2] / q);
                for (a = 0; a < 4; a++) {
                    col[a] = (uint8_t)((v->color[a] * (mt != NULL ? mt->diffuse[a] : 255) + 127) / 255);
                }
                bput(&clr, col, 4);
                {
                    float s = v->uv[0], tt = v->uv[1];
                    if (mi >= 0) {
                        s = uvm[mi][0][0] * v->uv[0] + uvm[mi][0][1] * v->uv[1] + uvm[mi][0][2];
                        tt = uvm[mi][1][0] * v->uv[0] + uvm[mi][1][1] * v->uv[1] + uvm[mi][1][2];
                    }
                    bf(&texVtx, s), bf(&texVtx, 1.0f - tt);
                }
                {
                    const int vi = k * 3 + corner;
                    bu32(&posIdx, (uint32_t)slot[vi0]), bu32(&nrmIdx, (uint32_t)vi), bu32(&clrIdx, (uint32_t)vi);
                    bu32(&texIdx, (uint32_t)vi);
                }
                if (x->visible) {
                    for (a = 0; a < 3; a++) {
                        const float w = v->pos[a] * o.scale;
                        bbox[a] = w < bbox[a] ? w : bbox[a];
                        bbox[3 + a] = w > bbox[3 + a] ? w : bbox[3 + a];
                    }
                }
            }
            bu32(&drawCalls, (uint32_t)(k * 3)), bu32(&drawCalls, 3);
        }
        /* the shape */
        snprintf((char*)rec, 64, "%s", p->name);
        wr32(rec + 0x40, (uint32_t)posFirst), wr32(rec + 0x44, (uint32_t)np);
        wr32(rec + 0x48, (uint32_t)nrmFirst), wr32(rec + 0x4C, (uint32_t)n);
        wr32(rec + 0x50, (uint32_t)clrFirst), wr32(rec + 0x54, (uint32_t)n);
        wr32(rec + 0x58, (uint32_t)texFirst), wr32(rec + 0x5C, (uint32_t)n);
        wr32(rec + 0x98, (uint32_t)i), wr32(rec + 0x9C, 1);
        wr32(rec + 0xA0, 0); /* dispMode: drawn with the opaque pass, alpha tested */
        /* cullMode: its material's, as Sticker Star draws it. Its paper is often two sheets, the front and a back a
           hair behind it (Kersti's: 0.3 of her units), each culled from the other side; drawn both ways, the back
           one won the depth test through the front wherever an animation bent her (patches of her plain grey back
           over her crown). The 3DS keeps counter-clockwise faces as its front, the GameCube clockwise ones: its back
           culled is the game's front (1), its front the game's back (0), each by the model's own winding when drawn
           mirrored. (Mapped straight across, every culled sheet vanished from the front: Kersti, the big Goomba.) */
        wr32(rec + 0xA4, mt == NULL || mt->cull == 0 ? 3u : (uint32_t)PORT_ANIM_CULL_OWN + (mt->cull == 2 ? 1u : 0u));
        bput(&shapes, rec, sizeof(rec));
        /* its draw: one texture, its material's slot */
        memset(dr, 0, sizeof(dr));
        wr32(dr, 1);
        wr32(dr + 0x8, 0);
        for (k = 0; k < 8; k++) {
            wr32(dr + 0x10 + 4 * k, k == 0 ? (uint32_t)(mi >= 0 ? mi : mats) : 0xFFFFFFFFu);
            dr[0x30 + k] = k == 0 ? 0 : 0xFF;
        }
        wr32(dr + 0x38, (uint32_t)callFirst), wr32(dr + 0x3C, (uint32_t)p->count);
        wr32(dr + 0x40, (uint32_t)idxFirst), wr32(dr + 0x44, (uint32_t)idxFirst), wr32(dr + 0x48, (uint32_t)idxFirst);
        wr32(dr + 0x4C, (uint32_t)idxFirst);
        bput(&draws, dr, sizeof(dr));
    }
    if (bbox[0] > bbox[3]) {
        memset(bbox, 0, sizeof(bbox));
    }
    /* texture slots: one a material (and one for no material), their binds one a texture */
    for (m = 0; m <= mats; m++) {
        const CtrMaterial* mt = m < mats ? ctrCgfxMaterial(c, m) : NULL;
        const int tpl = mt != NULL && mt->texture >= 0 && mt->texture < ctrCgfxTextureCount(c) ? tplOfTex[mt->texture]
                                                                                                : white;
        uint32_t wrap = 0;
        if (mt != NULL) {
            wrap |= mt->wrapS == 1 ? 1u : mt->wrapS == 2 ? 4u : 0u;
            wrap |= mt->wrapT == 1 ? 2u : mt->wrapT == 2 ? 8u : 0u;
        } else {
            wrap = 3;
        }
        bu32(&texData, (uint32_t)tpl), bu32(&texData, wrap);
        bu8(&texAnim, 0), bu8(&texAnim, 0), bu8(&texAnim, 0), bu8(&texAnim, 0);
        bf(&texAnim, 0.0f), bf(&texAnim, 0.0f), bf(&texAnim, 1.0f), bf(&texAnim, 1.0f), bf(&texAnim, 0.0f);
    }
    for (i = 0; i < tplCount; i++) {
        uint8_t rec[0x40] = {0};
        wr32(rec + 4, (uint32_t)i);
        wr32(rec + 8, 0);
        snprintf((char*)rec + 0xC, 0x34, "%s", i == white ? "white" : ctrCgfxTextureName(c, texOf[i]));
        bput(&texBinds, rec, sizeof(rec));
    }
    /* visibility: 0 always shown (the bones, the root), 1 + mesh each mesh's */
    bu8(&vis, 1);
    for (m = 0; m < M; m++) {
        bu8(&vis, ctrCgfxMesh(c, m)->visible ? 1 : 0);
    }
    /* groups: the bones (0..nb-1), the parts (nb..nb+P-1), the root (last); nodes one a group */
    {
        const int G = nb + P + 1;
        int* child = (int*)malloc(sizeof(int) * (size_t)G);
        int* brother = (int*)malloc(sizeof(int) * (size_t)G);
        int* lastChild = (int*)malloc(sizeof(int) * (size_t)G);
        if (child == NULL || brother == NULL || lastChild == NULL) {
            free(child), free(brother), free(lastChild);
            snprintf(why, whySize, "out of memory");
            goto done;
        }
        for (i = 0; i < G; i++) {
            child[i] = brother[i] = lastChild[i] = -1;
        }
#define LINK(parent, g)                                                                                               \
    do {                                                                                                              \
        if (lastChild[parent] < 0) {                                                                                  \
            child[parent] = (g);                                                                                      \
        } else {                                                                                                      \
            brother[lastChild[parent]] = (g);                                                                         \
        }                                                                                                             \
        lastChild[parent] = (g);                                                                                      \
    } while (0)
        for (i = 0; i < nb; i++) {
            const int parent = B > 0 ? ctrCgfxBone(c, i)->parent : -1;
            LINK(parent >= 0 && parent < nb ? parent : G - 1, i);
        }
        for (i = 0; i < P; i++) {
            LINK(parts[i].bone, nb + i);
        }
#undef LINK
        for (i = 0; i < G; i++) {
            uint8_t rec[0x58] = {0};
            float nd[NODE_FLOATS] = {0};
            const char* gname = i < nb ? (B > 0 ? ctrCgfxBone(c, i)->name : "bone") : i < nb + P ? parts[i - nb].name
                                                                                              : "root";
            int k;
            snprintf((char*)rec, 64, "%s", gname);
            wr32(rec + 0x40, (uint32_t)brother[i]);
            wr32(rec + 0x44, (uint32_t)child[i]);
            wr32(rec + 0x48, i >= nb && i < nb + P ? (uint32_t)(i - nb) : 0xFFFFFFFFu);
            wr32(rec + 0x4C, i >= nb && i < nb + P ? (uint32_t)(1 + parts[i - nb].mesh) : 0u);
            wr32(rec + 0x50, (uint32_t)(i * NODE_FLOATS));
            /* segment scale compensation: 2 + the parent's group (animdrv.c draws it as a joint node, the parent's
             * scale taken off, as ctrCgfxWorld does; a plain 1 would take the scale of the brother drawn before) */
            {
                const int up = i < nb && B > 0 && ctrCgfxBone(c, i)->segmentScale ? ctrCgfxBone(c, i)->parent : -1;
                wr32(rec + 0x54, up >= 0 && up < nb ? (uint32_t)(2 + up) : 0u);
            }
            bput(&groups, rec, sizeof(rec));
            nd[3] = nd[4] = nd[5] = 1.0f;
            if (i < nb) {
                for (k = 0; k < 9; k++) {
                    nd[k] = rest[i * 9 + k];
                }
            }
            for (k = 0; k < NODE_FLOATS; k++) {
                bf(&nodes, nd[k]);
            }
        }
        free(child), free(brother), free(lastChild);
    }
    /* the animations: the names of the three kinds together, each once */
    {
        int k, total = 0;
        for (k = 0; k < CTR_ANIM_KINDS; k++) {
            total += ctrCgfxAnimCount(c, k);
        }
        animNames = (char**)calloc((size_t)(total > 0 ? total : 1), sizeof(char*));
        for (k = 0; animNames != NULL && k < CTR_ANIM_KINDS; k++) {
            int a;
            for (a = 0; a < ctrCgfxAnimCount(c, k); a++) {
                const char* an = ctrCgfxAnimName(c, k, a);
                int seen = 0, q;
                for (q = 0; q < animCount; q++) {
                    seen |= strcmp(animNames[q], an) == 0;
                }
                if (!seen && strlen(an) < 60 && listed(o.anims, an)) {
                    animNames[animCount++] = (char*)an;
                }
            }
        }
    }
    /* the file: header, tables, the animation table, then each AnimData */
    {
        Buf* tables[24] = {&shapes, &drawCalls, &pos, &posIdx, &nrm, &nrmIdx, &clr, &clrIdx, &texIdx, NULL, NULL,
                           NULL, NULL, NULL, NULL, NULL, &texVtx, &texAnim, &texData, &texBinds, &draws, &vis,
                           &nodes, &groups};
        static const uint32_t kRec[24] = {0xA8, 8, 12, 4, 12, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
                                          8,    0x18, 8, 0x40, 0x6C, 1, 4, 0x58};
        uint32_t ptrs[25], counts[25];
        size_t tableAt;
        uint8_t* h;
        bput(&f, NULL, 0x1B0);
        for (i = 0; i < 24; i++) {
            balign(&f, 4);
            ptrs[i] = (uint32_t)f.n;
            counts[i] = tables[i] != NULL ? (uint32_t)(tables[i]->n / kRec[i]) : 0;
            if (tables[i] != NULL) {
                bput(&f, tables[i]->p, tables[i]->n);
            }
        }
        balign(&f, 4);
        ptrs[24] = (uint32_t)f.n;
        counts[24] = (uint32_t)animCount;
        tableAt = f.n;
        bput(&f, NULL, 0x40 * (size_t)animCount);
        balign(&f, 4);
        if (!f.fail) {
            wr32(f.p, (uint32_t)f.n); /* (the model's part, up to the first AnimData) */
        }
        for (i = 0; i < animCount && !f.fail; i++) {
            size_t at;
            balign(&f, 4);
            at = f.n;
            if (!makeAnim(c, &o, animNames[i], B > 0 ? nb : 0, rest, 0, M, mats, (const float(*)[2])restUv, skin, S,
                          &f, bbox)) {
                f.fail = 1;
                break;
            }
            snprintf((char*)f.p + tableAt + 0x40 * (size_t)i, 0x3C, "%s", animNames[i]);
            wr32(f.p + tableAt + 0x40 * (size_t)i + 0x3C, (uint32_t)at);
        }
        balign(&f, 32);
        if (f.fail) {
            snprintf(why, whySize, "out of memory");
            goto done;
        }
        h = f.p;
        snprintf((char*)h + 0x4, 64, "%s", name);
        snprintf((char*)h + 0x44, 64, "%s", name);
        snprintf((char*)h + 0x84, 64, "Paper Cut (Sticker Star)");
        wr32(h + 0xC4, 1);
        wr32(h + 0xC8, 5);
        wr32(h + 0xCC, 5);
        for (i = 0; i < 6; i++) {
            wrf(h + 0xD0 + 4 * i, bbox[i]);
        }
        for (i = 0; i < 25; i++) {
            wr32(h + 0xE8 + 4 * i, counts[i]);
            wr32(h + 0x14C + 4 * i, ptrs[i]);
        }
    }
    *texture = makeTpl(c, texOf, tplCount, white, textureSize);
    if (*texture == NULL) {
        snprintf(why, whySize, "its textures couldn't be made");
        goto done;
    }
    *model = f.p;
    *modelSize = (uint32_t)f.n;
    f.p = NULL;
    ok = 1;
done:
    free(f.p);
    free(shapes.p), free(drawCalls.p), free(pos.p), free(posIdx.p), free(nrm.p), free(nrmIdx.p), free(clr.p);
    free(clrIdx.p), free(texIdx.p), free(texVtx.p), free(texAnim.p), free(texData.p), free(texBinds.p);
    free(draws.p), free(vis.p), free(nodes.p), free(groups.p), free(anims.p);
    free(world), free(inv), free(restUv), free(uvm), free(texOf), free(tplOfTex), free(rest), free(tris);
    free(parts), free(animNames), free(skin), free(slot);
    return ok;
}
