/* Remake hybrid collision (port/include/port/remake_collision.h): a remake room's static walls and floors from the
 * remake's own collision mesh, the GameCube's hit objects wherever the game needs them.
 *
 * At the room's load (after hitEntry built the GameCube's objects):
 * 1. the remake's .csb is read (the scene's node tree, one triangle mesh; port/remake_3d.cpp hands it over with the
 *    room's place) and placed as the room is drawn: gc = T + RotY(s * remake). Nodes Mario never meets are left out:
 *    enemy/partner-only, jump and camera helpers, fall planes, story states (the remake's own
 *    state, which we do not run), the placed objects' sync nodes, water and needle surfaces and
 *    any node named for water (mri_01's shore water stopped Mario at the shore: the GameCube's water and spike objects
 *    do those). The remake's placed objects drawn as they stand (placed records: aji_10's dais, crates, fences)
 *    add their own .csb, placed as drawn (portRemake3dPlacedCollision; rcolParsePlaced).
 * 2. the GameCube's objects the game needs stay: names its scripts or data use (remake_collision_rooms.inc, made
 *    from the decomp's room sources) and everything under them, names the map's own animations move (and their
 *    children), and any object with an attribute other than its footstep sound. Remake triangles whose middle lies
 *    in such an object's box (6 units around, a moving one's too) are left out: the GameCube wins there.
 * 3. every other GameCube triangle goes where the remake's remaining surfaces cover all of it: a floor's every point
 *    has a remake floor within 4-8 across and about 12 up or down; anything else's a remake surface within 12 across
 *    and 40 up or down. An object left with none is switched off (HIT_FLAG_PORT_REMAKE_OFF). A house the remake
 *    makes as a placed object of its own (its records are left out of 1b.) is not covered, so it stays; so do the
 *    GameCube's floors at the edge of a hole the cuts in 2. leave.
 * 4. the remake's triangles become hit objects of their own (128-unit cells, floors and ceilings one-sided, walls
 *    two-sided), linked after the GameCube's live ones in hitPreCheck. A remake floor takes the footstep bits of the
 *    switched-off GameCube floor under it.
 * Script names, door and exit objects, binds and attributes are untouched, so scripts, saves and online state
 * keep working; the GameCube room (remake off, or $TTYD_REMAKE_HYBRID_COL unset) never gets here.
 * The same rules, offline: the remake collision tools' hyb.py. */
#include "port/remake_collision.h"
#include "port/remake_names.h" // the skip words and stop records below may be keys: rtNameOf at each use
#include "driver/mapdrv.h"
#include "driver/mapfile.h"
#include "port/map_pc.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define nullptr NULL
typedef struct RcolRoom {
    const char* map;
    const char* const* names; /* the hit-joint names the room's scripts use, nullptr-ended */
} RcolRoom;
#include "remake_collision_rooms.inc"
#undef nullptr

extern HitEntry* hitActiveListTop; /* driver/hitdrv.c */
extern MapWork* mapWork;           /* driver/mapdrv.c: [0] the field, [1] a battle's stage */

#define RCOL_SOUND_ONLY (0x1000 | 0x100000 | 0x200000 | 0x400000) /* grass dust and footstep bits */
#define RCOL_CUT_PAD 6.0f
#define RCOL_TRIGGER_PAD 26.0f /* more around exits, doors and pipes: Mario must touch them */
#define RCOL_CELL 128.0f
#define RCOL_CHUNK_MAX 4000

/* the trial rooms ($TTYD_REMAKE_HYBRID_COL=1) */
static const char* const kRcolTrial[] = {"eki_02", "gor_01", "aji_10", "aji_04", "mri_01", NULL};

static int sActive;
static char sMap[16];
static HitEntry* sEntries;
static s32 sEntryCount;
static HitVector* sVectors;
static MapFileJoint* sJoints;
static MapJointDrawMode sModeOne = {0, 1, 0, 0, 0, 0, {0}};  /* cullMode 1: one-sided (floors, ceilings) */
static MapJointDrawMode sModeBoth = {0, 0, 0, 0, 0, 0, {0}}; /* two-sided (walls) */

int portRemakeColActive(void) {
    return sActive == 1;
}

int portRemake3dRoomActive(void); /* remake_3d.cpp: the remake's room (or stage) is drawn now */

int portRemakeColOwns(const HitEntry* hit) {
    return sEntries != NULL && hit >= sEntries && hit < sEntries + sEntryCount;
}

/* ---------------------------------------------------------------------------------------------- the .csb --- */

typedef struct RcolTri {
    Vec v[3];
    Vec n;     /* unit normal */
    Vec c;     /* middle */
    s32 attr;  /* footstep bits taken from the GameCube floor it replaces */
    u8 cut;    /* in a box the GameCube wins */
    u8 kind;   /* 0 floor/ceiling, 1 wall */
} RcolTri;

static u32 rd32(const u8* p) {
    u32 v;
    memcpy(&v, p, 4);
    return v;
}
static f32 rdf(const u8* p) {
    f32 v;
    memcpy(&v, p, 4);
    return v;
}

/* a remake node Mario never stands on or bumps into, or whose state we do not know. A placed object's (placed) are
 * nearly all "Sync_" (each follows a bone of the object's model; its rest pose is what is drawn), so Sync stays
 * there, and its doors are left to the GameCube's */
static int rcolSkipNode(const char* n, int placed) {
    static const char* const kSkip[] = {"_Enemy", "Enemy_", "#h2664d1be327ed529", "#hade01267b7b295af", "#hb337c7d22f3d753a", "Camera", "#h7f27343de3b0ea47",
                                        "Outline", "Evt_", "_Before", "_After", "#hbd8cbc569c2add91", "Emergency", "Water", NULL};
    s32 i;
    for (i = 0; kSkip[i] != NULL; i++) {
        if (strstr(n, rtNameOf(kSkip[i])) != NULL) {
            return 1;
        }
    }
    return placed ? strstr(n, "Door") != NULL || strstr(n, "Party") != NULL || strstr(n, "Enemy") != NULL
                  : strstr(n, "Sync") != NULL;
}

/* one .csb face (3 vertex indices, then its normal) placed by m (3x4: the GameCube room's place of the remake's
 * units); 0 when it is broken or has no area */
static int rcolTri(RcolTri* r, const u8* verts, u32 vcount, const u8* f, const f32 m[3][4]) {
    Vec e0, e1, fn, rn, fv;
    f32 len;
    s32 k;
    for (k = 0; k < 3; k++) {
        const u32 vi = rd32(f + 4 * k);
        f32 x, y, z;
        if (vi >= vcount) {
            return 0;
        }
        x = rdf(verts + vi * 12);
        y = rdf(verts + vi * 12 + 4);
        z = rdf(verts + vi * 12 + 8);
        r->v[k].x = m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3];
        r->v[k].y = m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3];
        r->v[k].z = m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3];
    }
    PSVECSubtract(&r->v[1], &r->v[0], &e0);
    PSVECSubtract(&r->v[2], &r->v[0], &e1);
    PSVECCrossProduct(&e0, &e1, &fn);
    len = PSVECMag(&fn);
    if (len < 1e-6f) {
        return 0;
    }
    /* the file's normal says which side is the front: the hit driver's normal is (v1 - v0) x (v2 - v0) (the
       places are a turn and one scale for all three axes, so the normal turns as a point does) */
    fv.x = rdf(f + 12);
    fv.y = rdf(f + 16);
    fv.z = rdf(f + 20);
    rn.x = m[0][0] * fv.x + m[0][1] * fv.y + m[0][2] * fv.z;
    rn.y = m[1][0] * fv.x + m[1][1] * fv.y + m[1][2] * fv.z;
    rn.z = m[2][0] * fv.x + m[2][1] * fv.y + m[2][2] * fv.z;
    if (PSVECDotProduct(&fn, &rn) < 0.0f) {
        Vec s = r->v[1];
        r->v[1] = r->v[2];
        r->v[2] = s;
        PSVECScale(&fn, &fn, -1.0f);
    }
    PSVECScale(&fn, &r->n, 1.0f / len);
    r->c.x = (r->v[0].x + r->v[1].x + r->v[2].x) / 3.0f;
    r->c.y = (r->v[0].y + r->v[1].y + r->v[2].y) / 3.0f;
    r->c.z = (r->v[0].z + r->v[1].z + r->v[2].z) / 3.0f;
    r->attr = 0;
    r->cut = 0;
    r->kind = fabsf(r->n.y) < 0.5f ? 1 : 0;
    return 1;
}

/* a placed object's .csb (Mobj_*.csb): an empty "Collision" record, then a list of sub-scenes, one per bone, each
 * (u32 3, its number, flags, flags2, kind, 0) + a record: name[64] .. +0x44 vertex count, +0x48 face count, +0x70
 * box, +0x88 vertices (3 floats), then faces (3 indices, normal). Checked against every Mobj .csb of the remake
 * (1066 files, every byte accounted for). Flags (Mobj files only; the field's flag words differ): 0x80000000
 * water, 0x8 enemies only, 0x10 partners only, 0x100 slits, 0x200 tube mode, 0x400 outlines, 0x8000 emergency
 * (a fall net), 0x400000 a scene's; kinds 10/99 water and 84 needles, as the field's. A "Sync_<N>_*" sub-scene
 * follows the model's bone Sync_<N>: one whose bit is set in moving (the model's moves take that bone off its rest
 * pose; bit 63: N >= 63) is left out and counted in *movedOut. only (not NULL): just the sub-scenes whose names
 * start with it. The faces kept are appended to *t (count *n, room *cap) */
#define RCOL_MOBJ_SKIP (0x80000000u | 0x8u | 0x10u | 0x100u | 0x200u | 0x400u | 0x8000u | 0x400000u)
static s32 rcolParsePlaced(const u8* d, size_t size, const f32 m[3][4], unsigned long long moving, const char* only,
                           RcolTri** t, s32* n, s32* cap, s32* movedOut) {
    static const char kMark[] = "DEADBEEF";
    size_t o = 0, p;
    u32 subs, s, vcount, fcount, i;
    s32 added = 0;
    while (o + 8 <= size && memcmp(d + o, kMark, 8) != 0) {
        o++;
    }
    if (o + 0x88 > size) {
        return 0;
    }
    vcount = rd32(d + o + 0x44);
    fcount = rd32(d + o + 0x48);
    p = o + 0x88 + (size_t)vcount * 12 + (size_t)fcount * 24;
    if (p + 36 > size) {
        return 0;
    }
    subs = rd32(d + p + 8);
    p += 36;
    for (s = 0; s < subs; s++) {
        const u8 *rec, *verts, *faces;
        u32 flags, kind;
        char name[65];
        if (p + 24 + 0x88 > size) {
            break;
        }
        flags = rd32(d + p + 8);
        kind = rd32(d + p + 16);
        rec = d + p + 24;
        vcount = rd32(rec + 0x44);
        fcount = rd32(rec + 0x48);
        if ((uint64_t)vcount * 12ULL > size - (p + 24 + 0x88) ||
            (uint64_t)fcount * 24ULL > size - (p + 24 + 0x88) - (uint64_t)vcount * 12ULL) {
            break;
        }
        verts = rec + 0x88;
        faces = verts + (size_t)vcount * 12;
        p = (size_t)(faces - d) + (size_t)fcount * 24;
        memcpy(name, rec, 64);
        name[64] = '\0';
        if ((flags & RCOL_MOBJ_SKIP) != 0 || kind == 10 || kind == 99 || kind == 84 || rcolSkipNode(name, 1)) {
            continue;
        }
        if (only != NULL && strncmp(name, only, strlen(only)) != 0) {
            continue;
        }
        if (moving != 0 && strncmp(name, "Sync_", 5) == 0) {
            unsigned int num = 0;
            if (sscanf(name + 5, "%u", &num) == 1 && ((moving >> (num < 63 ? num : 63)) & 1) != 0) {
                (*movedOut)++;
                continue;
            }
        }
        for (i = 0; i < fcount; i++) {
            if (*n >= *cap) {
                RcolTri* g = realloc(*t, sizeof(RcolTri) * (size_t)(*cap * 2 + 256));
                if (g == NULL) {
                    return added;
                }
                *t = g;
                *cap = *cap * 2 + 256;
            }
            if (rcolTri(&(*t)[*n], verts, vcount, faces + (size_t)i * 24, m)) {
                (*n)++;
                added++;
            }
        }
    }
    return added;
}

/* the .csb's triangles Mario meets, placed in the GameCube room (csb.py's layout); returns the count, *out malloc'd */
static s32 rcolParse(const u8* d, size_t size, const float fit[5], RcolTri** out) {
    size_t h = 0, at;
    u32 n = 0, i, vcount, fcount, ssz;
    const u8 *names, *verts, *faces;
    s32 count = 0;
    RcolTri* t;
    f32 cs, sn, m[3][4];
    u8* keepNode;
    u32* nodeOf;
    for (h = 0; h + 16 <= size; h++) {
        if (d[h] == 2 && d[h + 1] == 0 && d[h + 2] == 1 && d[h + 3] == 0) {
            n = rd32(d + h + 4);
            if (rd32(d + h + 8) == 0 && rd32(d + h + 12) == 10 && n > 0 && n < 100000) {
                break;
            }
        }
    }
    if (h + 16 > size) {
        return 0;
    }
    at = h + 8 + 7 * 4 * (size_t)n + 2 * (size_t)n; /* the name-offset array starts at h + 8 */
    if (at + 4 > size) {
        return 0;
    }
    ssz = rd32(d + at);
    if ((uint64_t)ssz > size - (at + 4)) {
        return 0;
    }
    names = d + at + 4;
    {
        static const char kMark[] = "DEADBEEF";
        size_t m = at + 4 + (size_t)ssz;
        while (m + 8 <= size && memcmp(d + m, kMark, 8) != 0) {
            m++;
        }
        if (m + 0x88 > size) {
            return 0;
        }
        vcount = rd32(d + m + 0x44);
        fcount = rd32(d + m + 0x48);
        if ((uint64_t)vcount * 12ULL > size - (m + 0x88) ||
            (uint64_t)fcount * 24ULL > size - (m + 0x88) - (uint64_t)vcount * 12ULL) {
            return 0;
        }
        verts = d + m + 0x88;
        faces = verts + (size_t)vcount * 12;
    }
    keepNode = calloc(n, 1);
    nodeOf = calloc(fcount ? fcount : 1, sizeof(u32));
    t = malloc(sizeof(RcolTri) * (fcount ? fcount : 1));
    if (keepNode == NULL || nodeOf == NULL || t == NULL) {
        free(keepNode);
        free(nodeOf);
        free(t);
        return 0;
    }
    for (i = 0; i < n; i++) {
        const u32 nameOff = rd32(d + h + 8 + 4 * i);
        const u32 f0 = rd32(d + h + 8 + 4 * (n + i));
        const u32 kind = rd32(d + h + 8 + 4 * (5 * n + i));
        const u32 f1 = i + 1 < n ? rd32(d + h + 8 + 4 * (n + i + 1)) : fcount;
        const char* nm = (nameOff < ssz && memchr(names + nameOff, '\0', ssz - nameOff) != NULL)
                             ? (const char*)names + nameOff
                             : "";
        u32 f;
        keepNode[i] = !rcolSkipNode(nm, 0) && kind != 10 && kind != 99 && kind != 84;
        for (f = f0; f < f1 && f < fcount; f++) {
            nodeOf[f] = i;
        }
    }
    /* gc = T + RotY(s * remake), as roomDraw places the room */
    cs = cosf(fit[4] * 3.14159265f / 180.0f);
    sn = sinf(fit[4] * 3.14159265f / 180.0f);
    m[0][0] = fit[0] * cs, m[0][1] = 0.0f, m[0][2] = fit[0] * sn, m[0][3] = fit[1];
    m[1][0] = 0.0f, m[1][1] = fit[0], m[1][2] = 0.0f, m[1][3] = fit[2];
    m[2][0] = -fit[0] * sn, m[2][1] = 0.0f, m[2][2] = fit[0] * cs, m[2][3] = fit[3];
    for (i = 0; i < fcount; i++) {
        if (keepNode[nodeOf[i]] && rcolTri(&t[count], verts, vcount, faces + (size_t)i * 24, m)) {
            count++;
        }
    }
    free(keepNode);
    free(nodeOf);
    *out = t;
    return count;
}

int portRemakeColFloors(const unsigned char* data, size_t size, const float fit[5], float** out) {
    RcolTri* t = NULL;
    const s32 n = rcolParse(data, size, fit, &t);
    s32 i, k = 0;
    float* f;
    *out = NULL;
    if (n <= 0 || t == NULL) {
        free(t);
        return 0;
    }
    f = malloc(sizeof(float) * 9 * (size_t)n);
    if (f == NULL) {
        free(t);
        return 0;
    }
    for (i = 0; i < n; i++) {
        s32 c;
        if (t[i].n.y < 0.5f) {
            continue;
        }
        for (c = 0; c < 3; c++) {
            f[k * 9 + c * 3] = t[i].v[c].x;
            f[k * 9 + c * 3 + 1] = t[i].v[c].y;
            f[k * 9 + c * 3 + 2] = t[i].v[c].z;
        }
        k++;
    }
    free(t);
    *out = f;
    return k;
}

/* -------------------------------------------------------------------------------------------- voxel sets --- */

/* 4 x 20 x 4 unit cells, packed (21 bits each, offset) */
typedef struct RcolSet {
    u64* keys;
    s32* vals;
    u32 cap;
    u32 used;
} RcolSet;

static s32 rcolBuild(RcolTri* t, s32 nt, RcolSet* attrs, s32 group);
static void rcolStops(const char* map, s32 group);

static u64 rcolKey(s32 x, s32 y, s32 z) {
    return (((u64)(u32)(x + (1 << 20)) & 0x1FFFFF) << 42) | (((u64)(u32)(y + (1 << 20)) & 0x1FFFFF) << 21) |
           ((u64)(u32)(z + (1 << 20)) & 0x1FFFFF);
}
static u32 rcolHash(u64 k) {
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdULL;
    k ^= k >> 33;
    return (u32)k;
}
static void rcolSetPut(RcolSet* s, u64 key, s32 val);
static void rcolSetGrow(RcolSet* s) {
    RcolSet o = *s;
    u32 i;
    s->cap = o.cap ? o.cap * 2 : 4096;
    s->keys = calloc(s->cap, sizeof(u64));
    s->vals = calloc(s->cap, sizeof(s32));
    if (s->keys == NULL || s->vals == NULL) {
        free(s->keys);
        free(s->vals);
        *s = o;
        return;
    }
    s->used = 0;
    for (i = 0; i < o.cap; i++) {
        if (o.keys[i]) {
            rcolSetPut(s, o.keys[i] - 1, o.vals[i]);
        }
    }
    free(o.keys);
    free(o.vals);
}
static void rcolSetPut(RcolSet* s, u64 key, s32 val) {
    u32 i;
    if ((s->used + 1) * 2 > s->cap) {
        rcolSetGrow(s);
    }
    for (i = rcolHash(key) & (s->cap - 1);; i = (i + 1) & (s->cap - 1)) {
        if (s->keys[i] == 0) {
            s->keys[i] = key + 1;
            s->vals[i] = val;
            s->used++;
            return;
        }
        if (s->keys[i] == key + 1) {
            s->vals[i] |= val;
            return;
        }
    }
}
static int rcolSetGet(const RcolSet* s, u64 key, s32* val) {
    u32 i;
    if (s->cap == 0) {
        return 0;
    }
    for (i = rcolHash(key) & (s->cap - 1);; i = (i + 1) & (s->cap - 1)) {
        if (s->keys[i] == 0) {
            return 0;
        }
        if (s->keys[i] == key + 1) {
            if (val != NULL) {
                *val = s->vals[i];
            }
            return 1;
        }
    }
}
static void rcolSetFree(RcolSet* s) {
    free(s->keys);
    free(s->vals);
    memset(s, 0, sizeof(*s));
}
/* floors: 4-unit layers (a GameCube floor is covered by a remake floor within about 12 up or down: a remake floor
 * further off is often under a placed object of the remake's own, a dais or a stage, that this mesh does not hold);
 * the rest: 20-unit layers */
static void rcolCell(const Vec* p, f32 ycell, s32* x, s32* y, s32* z) {
    *x = (s32)floorf(p->x / 4.0f);
    *y = (s32)floorf(p->y / ycell);
    *z = (s32)floorf(p->z / 4.0f);
}

/* points over a triangle about step apart (plus its corners when corners): calls fn for each, with its share of
 * the area */
typedef void (*RcolPointFn)(void* ctx, const Vec* p, f32 w);
static void rcolSample(const Vec* a, const Vec* b, const Vec* c, f32 step, int corners, RcolPointFn fn, void* ctx) {
    Vec e0, e1, x;
    f32 area;
    s32 k, i, j, cnt;
    PSVECSubtract(b, a, &e0);
    PSVECSubtract(c, a, &e1);
    PSVECCrossProduct(&e0, &e1, &x);
    area = 0.5f * PSVECMag(&x);
    k = (s32)ceilf(sqrtf(area / (step * step)));
    if (k < 1) {
        k = 1;
    }
    if (k > 24) {
        k = 24;
    }
    cnt = k * (k + 1) / 2;
    for (i = 0; i < k; i++) {
        for (j = 0; j < k - i; j++) {
            const f32 u = (i + 1.0f / 3.0f) / k, v = (j + 1.0f / 3.0f) / k;
            Vec p;
            p.x = a->x + u * e0.x + v * e1.x;
            p.y = a->y + u * e0.y + v * e1.y;
            p.z = a->z + u * e0.z + v * e1.z;
            fn(ctx, &p, area / cnt);
        }
    }
    if (corners) {
        fn(ctx, a, 0.0f);
        fn(ctx, b, 0.0f);
        fn(ctx, c, 0.0f);
    }
}

typedef struct RcolPutCtx {
    RcolSet* set;
    s32 val;
    f32 ycell;
} RcolPutCtx;
static void rcolPutPoint(void* ctx, const Vec* p, f32 w) {
    RcolPutCtx* c = ctx;
    s32 x, y, z;
    (void)w;
    rcolCell(p, c->ycell, &x, &y, &z);
    rcolSetPut(c->set, rcolKey(x, y, z), c->val);
}

typedef struct RcolCoverCtx {
    const RcolSet* floors;
    const RcolSet* all;
    int isFloor;
    f32 total;
    f32 covered;
} RcolCoverCtx;
static void rcolCoverPoint(void* ctx, const Vec* p, f32 w) {
    RcolCoverCtx* c = ctx;
    const RcolSet* s = c->isFloor ? c->floors : c->all;
    const s32 rx = c->isFloor ? 1 : 3, ry = c->isFloor ? 3 : 2;
    s32 x, y, z, dx, dy, dz;
    rcolCell(p, c->isFloor ? 4.0f : 20.0f, &x, &y, &z);
    w = w > 0.0f ? w : 0.01f; /* (a corner counts too) */
    c->total += w;
    for (dx = -rx; dx <= rx; dx++) {
        for (dz = -rx; dz <= rx; dz++) {
            for (dy = -ry; dy <= ry; dy++) {
                if (rcolSetGet(s, rcolKey(x + dx, y + dy, z + dz), NULL)) {
                    c->covered += w;
                    return;
                }
            }
        }
    }
}

/* the footstep bits of the switched-off GameCube floors, per 8-unit column (y ignored) */
typedef struct RcolAttrCtx {
    RcolSet* set;
    s32 attr;
} RcolAttrCtx;
static void rcolAttrPoint(void* ctx, const Vec* p, f32 w) {
    RcolAttrCtx* c = ctx;
    (void)w;
    rcolSetPut(c->set, rcolKey((s32)floorf(p->x / 8.0f), 0, (s32)floorf(p->z / 8.0f)), c->attr);
}

/* ------------------------------------------------------------------------------------------ the room's load --- */

static void rcolFree(void) {
    free(sEntries);
    free(sVectors);
    free(sJoints);
    sEntries = NULL;
    sVectors = NULL;
    sJoints = NULL;
    sEntryCount = 0;
    sActive = 0;
    sMap[0] = '\0';
}

/* $TTYD_REMAKE_HYBRID_COL_LOG=1: every GameCube object kept or replaced, logged at the room's load */
static int rcolLog(void) {
    static int on = -1;
    if (on < 0) {
        const char* e = getenv("TTYD_REMAKE_HYBRID_COL_LOG");
        on = e != NULL && e[0] == '1';
    }
    return on;
}

static const RcolRoom* rcolRoom(const char* map) {
    static int mode = -1; /* 0 off, 1 trial rooms, 2 every room */
    u32 i;
    if (mode < 0) {
        const char* e = getenv("TTYD_REMAKE_HYBRID_COL");
        mode = e == NULL || e[0] == '\0' || e[0] == '0' ? 0 : strcmp(e, "all") == 0 ? 2 : 1;
    }
    if (mode == 0 || map == NULL) {
        return NULL;
    }
    /* the Pianta Parlor's game rooms (yuu_*) keep the GameCube's: their games are timed and placed on its floors,
       and the remake's own surfaces there are the games' (FallOtoto: where a player falls) */
    if (strncmp(map, "yuu_", 4) == 0) {
        return NULL;
    }
    /* rooms whose remake collision floor is not where the remake draws its floor (the drawn floor meets the
       GameCube's, the .csb's does not: las_25 4.6 above everywhere, gon_07 36% and the train's cars 17% of the
       floor over 2 off, against 0-4% drawn; mapping's floorbones.py vs floorfit.py, 11-18): the GameCube's stays,
       or Mario would stand above or in the floor he is drawn on. win_04: the remake's .csb has
       no face under the step up to the raised floor where the GameCube's step walls switch off, so Mario walks
       under that floor and falls out of the room, and neither exit is reached (11-19, run63/run64) */
    {
        static const char* const kKeepGc[] = {"las_25",   "gon_07",   "rsh_00_a", "rsh_00_b", "rsh_00_c",
                                              "rsh_07_a", "rsh_07_b", "rsh_07_c", "win_04",   NULL};
        for (i = 0; kKeepGc[i] != NULL; i++) {
            if (strcmp(kKeepGc[i], map) == 0) {
                return NULL;
            }
        }
    }
    if (mode == 1) {
        for (i = 0; kRcolTrial[i] != NULL; i++) {
            if (strcmp(kRcolTrial[i], map) == 0) {
                break;
            }
        }
        if (kRcolTrial[i] == NULL) {
            return NULL;
        }
    }
    for (i = 0; i < sizeof(kRcolRooms) / sizeof(kRcolRooms[0]); i++) {
        if (strcmp(kRcolRooms[i].map, map) == 0) {
            return &kRcolRooms[i];
        }
    }
    return NULL;
}

static int rcolNamed(const RcolRoom* room, const MapAnimTable* anims, const char* name) {
    s32 i, k;
    for (i = 0; room->names[i] != NULL; i++) {
        if (strcmp(room->names[i], name) == 0) {
            return 1;
        }
    }
    if (anims != NULL) {
        for (i = 0; i < anims->count; i++) {
            const MapAnimJointList* jl = (const MapAnimJointList*)anims->anims[i]->jointAnims;
            if (jl == NULL) {
                continue;
            }
            for (k = 0; k < jl->count; k++) {
                if (jl->items[k]->nameRef != NULL && strcmp(jl->items[k]->nameRef, name) == 0) {
                    return 2;
                }
            }
        }
    }
    return 0;
}

/* $TTYD_REMAKE_HYBRID_COL_DUMP=<dir>: the room's collision as the hybrid leaves it, for the offline checks
 * (connectivity from every entry, step heights): <dir>/<map>.rcol, little-endian: "RCOL" u32 version 1, then u32 n
 * remake triangles x (9 f32, u32 attributes), then u32 n GameCube objects x (char name[32], u32 flags, u32
 * attributes, u32 n x 9 f32: its triangles as built at the load, the place of a moving one then) */
static void rcolDump(const MapEntry* me, const char* map) {
    const char* dir = getenv("TTYD_REMAKE_HYBRID_COL_DUMP");
    char path[512];
    FILE* f;
    s32 i, j;
    u32 n;
    if (dir == NULL || dir[0] == '\0') {
        return;
    }
    snprintf(path, sizeof(path), "%s/%s.rcol", dir, map);
    f = fopen(path, "wb");
    if (f == NULL) {
        return;
    }
    fwrite("RCOL", 1, 4, f);
    n = 1;
    fwrite(&n, 4, 1, f);
    n = 0;
    for (i = 0; i < sEntryCount; i++) {
        n += (u32)sEntries[i].vectorCount;
    }
    fwrite(&n, 4, 1, f);
    for (i = 0; i < sEntryCount; i++) {
        const u32 a = (u32)sEntries[i].attributes;
        for (j = 0; j < sEntries[i].vectorCount; j++) {
            const HitVector* v = &sEntries[i].vectors[j];
            fwrite(&v->v0, 4, 3, f);
            fwrite(&v->v1, 4, 3, f);
            fwrite(&v->v2, 4, 3, f);
            fwrite(&a, 4, 1, f);
        }
    }
    n = (u32)me->hitNumJoints;
    fwrite(&n, 4, 1, f);
    for (i = 0; i < me->hitNumJoints; i++) {
        const HitEntry* h = &me->hitEntries[i];
        char name[32] = {0};
        const u32 fl = (u32)h->flags, at = (u32)h->attributes, c = h->joint != NULL && h->vectorCount > 0 ? (u32)h->vectorCount : 0;
        if (h->joint != NULL && h->joint->name != NULL) {
            strncpy(name, h->joint->name, sizeof(name) - 1);
        }
        fwrite(name, 1, sizeof(name), f);
        fwrite(&fl, 4, 1, f);
        fwrite(&at, 4, 1, f);
        fwrite(&c, 4, 1, f);
        for (j = 0; j < (s32)c; j++) {
            const HitVector* v = &h->vectors[j];
            fwrite(&v->v0, 4, 3, f);
            fwrite(&v->v1, 4, 3, f);
            fwrite(&v->v2, 4, 3, f);
        }
    }
    fclose(f);
}

static int rcolChunkCmp(const void* a, const void* b) {
    const s64 ka = *(const s64*)a, kb = *(const s64*)b;
    return ka < kb ? -1 : ka > kb ? 1 : 0;
}

void portRemakeColMapLoaded(MapWork* wp, const char* map, s32 group) {
    MapEntry* me = &wp->entries[group];
    const RcolRoom* room;
    const char* gcMap = NULL;
    float fit[5];
    u8* data = NULL;
    size_t size = 0;
    s32 nt, i, j, nGc, dropped = 0, authCount = 0, cutCount = 0, res, placedTris = 0, placedCount = 0;
    RcolTri* t = NULL;
    u8* auth;
    const MapAnimTable* anims;
    RcolSet floors = {0}, all = {0}, attrs = {0};

    /* only the field's own room (the first map work, its first map): a battle stage loads into the second work and
       a room's second map into group 1; freeing the room's remake surfaces then left Mario's hit pointers (stood on,
       in front) on freed objects: hitGetName gave NULL and caseCheckHitObj crashed in strcmp after a battle in
       dou_13 (the all-room sweep) */
    if (wp != &mapWork[0] || group != 0) {
        return;
    }
    rcolFree();
    room = rcolRoom(map);
    if (room == NULL) {
        rcolStops(map, group); /* (the hybrid off: only the stops around a few placed objects, below) */
        return;
    }
    res = portRemake3dRoomCollision(&gcMap, fit, &data, &size);
    if (res == 0 || gcMap == NULL || strcmp(gcMap, map) != 0) {
        free(data);
        return;
    }
    nt = rcolParse(data, size, fit, &t);
    free(data);
    if (nt <= 0) {
        free(t);
        printf("[rcol] %s: the remake's collision could not be read; the GameCube's stays\n", map);
        return;
    }
    /* 1b. the remake's placed objects as drawn (a dais, crates, fences, trees: data_Mobj records), each from its
       own .csb (aji_10's dais: Mario sank to the field mesh's floor under it) */
    {
        s32 cap = nt, idx, r;
        for (idx = 0; idx < 4096; idx++) {
            f32 pm[3][4];
            const char* rec = NULL;
            u8* pd = NULL;
            size_t ps = 0;
            unsigned long long movingSync = 0;
            r = portRemake3dPlacedCollision(idx, pm, &pd, &ps, &rec, &movingSync);
            if (r < 0) {
                break;
            }
            if (r > 0) {
                s32 movedOut = 0;
                const s32 got =
                    rcolParsePlaced(pd, ps, (const f32(*)[4])pm, movingSync, NULL, &t, &nt, &cap, &movedOut);
                placedTris += got;
                placedCount += got > 0;
                if (rcolLog() && (got > 0 || movedOut > 0)) {
                    printf("[rcol] %s: placed %s: %d remake triangles%s\n", map, rec != NULL ? rec : "?", (int)got,
                           movedOut > 0 ? " (its moving parts left to the GameCube's)" : "");
                }
            }
            free(pd);
        }
    }
    nGc = me->hitNumJoints;
    auth = calloc(nGc > 0 ? nGc : 1, 1);
    if (auth == NULL) {
        free(t);
        return;
    }
    anims = me->pcMap != NULL ? (const MapAnimTable*)portMapChunk(me->pcMap, "animation_table") : NULL;

    /* 2. the GameCube objects the game needs: named (or under a named or moving one), or with an attribute */
    for (i = 0; i < nGc; i++) {
        HitEntry* hit = &me->hitEntries[i];
        HitEntry* up;
        if (hit->joint == NULL) {
            continue;
        }
        for (up = hit; up != NULL; up = up->parent) {
            if (up->joint == NULL) {
                continue;
            }
            const int k = rcolNamed(room, anims, up->joint->name);
            if (k) {
                auth[i] = (u8)k; /* 2: moved by an animation */
                break;
            }
        }
        if (!auth[i] && (hit->attributes & ~RCOL_SOUND_ONLY) != 0) {
            auth[i] = 1;
        }
        if (auth[i] && hit->vectorCount > 0) {
            Vec lo, hi;
            authCount++;
            {
                /* (its box as built: a moving one's too, as hyb.py; its sphere took half of gor_01) */
                lo = hi = hit->vectors[0].v0;
                for (j = 0; j < hit->vectorCount; j++) {
                    const Vec* v[3] = {&hit->vectors[j].v0, &hit->vectors[j].v1, &hit->vectors[j].v2};
                    s32 q;
                    for (q = 0; q < 3; q++) {
                        lo.x = v[q]->x < lo.x ? v[q]->x : lo.x;
                        lo.y = v[q]->y < lo.y ? v[q]->y : lo.y;
                        lo.z = v[q]->z < lo.z ? v[q]->z : lo.z;
                        hi.x = v[q]->x > hi.x ? v[q]->x : hi.x;
                        hi.y = v[q]->y > hi.y ? v[q]->y : hi.y;
                        hi.z = v[q]->z > hi.z ? v[q]->z : hi.z;
                    }
                }
                lo.x -= RCOL_CUT_PAD;
                lo.y -= RCOL_CUT_PAD;
                lo.z -= RCOL_CUT_PAD;
                hi.x += RCOL_CUT_PAD;
                hi.y += RCOL_CUT_PAD;
                hi.z += RCOL_CUT_PAD;
            }
            {
                const s32 before = cutCount;
                for (j = 0; j < nt; j++) {
                    const Vec* c = &t[j].c;
                    int in = c->x >= lo.x && c->x <= hi.x && c->y >= lo.y && c->y <= hi.y && c->z >= lo.z &&
                             c->z <= hi.z;
                    if (!in && t[j].kind == 1) {
                        /* a wall goes when any of it reaches into the box and it stands like one of the kept
                           object's own walls (normals within about 35 degrees): eki_02's remake wall (one triangle
                           from x -672 to -493) stood 5 units in front of the GameCube's s_bero, parallel to it, its
                           middle far outside s_bero's box, so Mario's front hit was the remake wall and the exit
                           never fired. A wall across the box's side stays (aji_04: the drawn wall beside the kept
                           door is what stops Mario at the room's edge, where the GameCube has none). Floors keep
                           the middle test; what a cut leaves uncovered keeps the GameCube's (3. runs after this) */
                        /* an exit, door or pipe the player walks or presses into (its case needs it as Mario's
                           front hit) reaches further: mri_01's drawn east door stood 25 units before the GameCube's
                           e_bero door plane and Mario stopped there, so its case could not see him */
                        const char* hn = hit->joint->name;
                        const f32 tp = hn != NULL && (strstr(hn, "bero") != NULL || strstr(hn, "door") != NULL ||
                                                      strstr(hn, "doa") != NULL || strstr(hn, "dokan") != NULL)
                                           ? RCOL_TRIGGER_PAD
                                           : 0.0f;
                        const Vec* v = t[j].v;
                        /* (only a wall about the trigger's own size: a room's long edge wall stays, else Mario walks
                           off where the GameCube has no wall either, as aji_04's west edge) */
                        const f32 span = fmaxf(fmaxf(fmaxf(v[0].x, v[1].x), v[2].x) - fminf(fminf(v[0].x, v[1].x), v[2].x),
                                               fmaxf(fmaxf(v[0].z, v[1].z), v[2].z) - fminf(fminf(v[0].z, v[1].z), v[2].z));
                        const f32 tpu = span <= fmaxf(hi.x - lo.x, hi.z - lo.z) + 2.0f * RCOL_TRIGGER_PAD ? tp : 0.0f;
                        in = !(fminf(fminf(v[0].x, v[1].x), v[2].x) > hi.x + tpu || fmaxf(fmaxf(v[0].x, v[1].x), v[2].x) < lo.x - tpu ||
                               fminf(fminf(v[0].y, v[1].y), v[2].y) > hi.y || fmaxf(fmaxf(v[0].y, v[1].y), v[2].y) < lo.y ||
                               fminf(fminf(v[0].z, v[1].z), v[2].z) > hi.z + tpu || fmaxf(fmaxf(v[0].z, v[1].z), v[2].z) < lo.z - tpu);
                        if (in) {
                            s32 q;
                            int par = 0;
                            for (q = 0; q < hit->vectorCount && !par; q++) {
                                const Vec* gn = &hit->vectors[q].normal;
                                const f32 gm = PSVECMag(gn);
                                if (gm > 0.0f && fabsf(gn->y) < 0.5f * gm) {
                                    par = fabsf(PSVECDotProduct(gn, &t[j].n)) > 0.82f * gm;
                                }
                            }
                            in = par;
                        }
                    }
                    if (!t[j].cut && in) {
                        t[j].cut = 1;
                        cutCount++;
                    }
                }
                if (rcolLog()) {
                    printf("[rcol] %s: GameCube %s kept (%s, attributes 0x%x): %d remake triangles left out around it\n",
                           map, hit->joint->name, auth[i] == 2 ? "moved by an animation" : "named or attributes",
                           (unsigned)hit->attributes, (int)(cutCount - before));
                }
            }
        }
    }

    /* 3. the rest goes where the remake's remaining surfaces cover it */
    for (j = 0; j < nt; j++) {
        if (!t[j].cut) {
            RcolPutCtx c = {&all, 1, 20.0f};
            rcolSample(&t[j].v[0], &t[j].v[1], &t[j].v[2], 3.0f, 1, rcolPutPoint, &c);
            if (t[j].n.y > 0.5f) {
                c.set = &floors;
                c.ycell = 4.0f;
                rcolSample(&t[j].v[0], &t[j].v[1], &t[j].v[2], 3.0f, 1, rcolPutPoint, &c);
            }
        }
    }
    for (i = 0; i < nGc; i++) {
        HitEntry* hit = &me->hitEntries[i];
        RcolCoverCtx fc = {&floors, &all, 1, 0.0f, 0.0f}, wc = {&floors, &all, 0, 0.0f, 0.0f};
        if (hit->joint == NULL || auth[i] || hit->vectorCount <= 0 || hit->joint->partCount == 0 ||
            (hit->flags & HIT_FLAG_DELETED)) {
            continue;
        }
        /* triangle by triangle (eki_02: a whole object switched off at 85% left holes by the GameCube's kept exit,
           and Mario fell through): a triangle goes only when every point of it is covered; the rest stay, moved
           to the front of the object's list (static objects: hitCalcVtxPosition never runs on them again) */
        {
            s32 keep = 0, n0 = hit->vectorCount;
            for (j = 0; j < n0; j++) {
                HitVector v = hit->vectors[j];
                const f32 m = PSVECMag(&v.normal);
                RcolCoverCtx* c = m > 0.0f && v.normal.y > 0.5f * m ? &fc : &wc;
                const f32 t0 = c->total, c0 = c->covered;
                rcolSample(&v.v0, &v.v1, &v.v2, 6.0f, 1, rcolCoverPoint, c);
                if (c->covered - c0 < (c->total - t0) - 1e-5f || c->total - t0 <= 0.0f) {
                    hit->vectors[keep++] = v; /* (some point uncovered: the GameCube's stays) */
                } else if ((hit->attributes & RCOL_SOUND_ONLY) && v.normal.y > 0.0f) {
                    RcolAttrCtx ac = {&attrs, hit->attributes & RCOL_SOUND_ONLY};
                    rcolSample(&v.v0, &v.v1, &v.v2, 6.0f, 1, rcolAttrPoint, &ac);
                }
            }
            if (keep == n0) {
                continue;
            }
            dropped++;
            if (rcolLog()) {
                printf("[rcol] %s: GameCube %s: %d of %d triangles replaced\n", map, hit->joint->name,
                       (int)(n0 - keep), (int)n0);
            }
            if (keep == 0) {
                hit->flags |= HIT_FLAG_PORT_REMAKE_OFF;
            } else {
                hit->vectorCount = (s16)keep;
            }
        }
    }
    free(auth);
    rcolSetFree(&floors);
    rcolSetFree(&all);

    /* 4. the remake's triangles as hit objects */
    {
        const s32 kept = rcolBuild(t, nt, &attrs, group);
        rcolSetFree(&attrs);
        if (kept < 0) {
            free(t);
            rcolFree();
            return;
        }
        strncpy(sMap, map, sizeof(sMap) - 1);
        sMap[sizeof(sMap) - 1] = '\0';
        sActive = 1;
        printf("[rcol] %s: hybrid collision: %d remake triangles in %d objects (%d of them from %d placed objects; "
               "%d left out around %d GameCube objects the game needs); %d of %d GameCube objects replaced%s\n",
               map, (int)kept, (int)sEntryCount, (int)placedTris, (int)placedCount, (int)cutCount, (int)authCount,
               (int)dropped, (int)nGc,
               (res & 2) ? " (the row hides remake bones: check for invisible walls)" : "");
        rcolDump(me, map);
    }
    free(t);
}

/* the remake's triangles not cut (t[].cut) as hit objects of their own (sEntries, sVectors, sJoints): 128-unit cells
 * x kind x footstep bits (a floor's from attrs, the switched-off GameCube floor's under it). The count kept, -1 when
 * out of memory */
static s32 rcolBuild(RcolTri* t, s32 nt, RcolSet* attrs, s32 group) {
    s32 i, j;
    {
        s64* order = malloc(sizeof(s64) * 2 * (size_t)(nt > 0 ? nt : 1));
        s32 kept = 0, chunks = 0, start;
        if (order == NULL) {
            return -1;
        }
        for (j = 0; j < nt; j++) {
            s64 key;
            s32 a = 0;
            if (t[j].cut) {
                continue;
            }
            if (t[j].kind == 0 && t[j].n.y > 0.0f) {
                s32 dx, dz, v;
                const s32 cx = (s32)floorf(t[j].c.x / 8.0f), cz = (s32)floorf(t[j].c.z / 8.0f);
                for (dx = -1; dx <= 1 && a == 0; dx++) {
                    for (dz = -1; dz <= 1 && a == 0; dz++) {
                        if (rcolSetGet(attrs, rcolKey(cx + dx, 0, cz + dz), &v)) {
                            a = v;
                        }
                    }
                }
            }
            t[j].attr = a;
            key = ((s64)((s32)floorf(t[j].c.x / RCOL_CELL) + 512) << 40) |
                  ((s64)((s32)floorf(t[j].c.z / RCOL_CELL) + 512) << 28) | ((s64)t[j].kind << 24) |
                  ((s64)((u32)a >> 12) & 0xFFF);
            order[2 * kept] = key;
            order[2 * kept + 1] = j;
            kept++;
        }
        qsort(order, kept, sizeof(s64) * 2, rcolChunkCmp);
        for (start = 0, i = 0; i < kept; i++) {
            if (i + 1 == kept || order[2 * (i + 1)] != order[2 * start] || i + 1 - start >= RCOL_CHUNK_MAX) {
                chunks++;
                start = i + 1;
            }
        }
        sEntries = calloc(chunks > 0 ? chunks : 1, sizeof(HitEntry));
        sJoints = calloc(chunks > 0 ? chunks : 1, sizeof(MapFileJoint) + sizeof(MapFileJointPart));
        sVectors = calloc(kept > 0 ? kept : 1, sizeof(HitVector));
        if (sEntries == NULL || sJoints == NULL || sVectors == NULL) {
            free(order);
            return -1;
        }
        for (start = 0, i = 0; i < kept; i++) {
            if (i + 1 == kept || order[2 * (i + 1)] != order[2 * start] || i + 1 - start >= RCOL_CHUNK_MAX) {
                HitEntry* e = &sEntries[sEntryCount];
                MapFileJoint* jt =
                    (MapFileJoint*)((u8*)sJoints + (size_t)sEntryCount * (sizeof(MapFileJoint) + sizeof(MapFileJointPart)));
                const RcolTri* first = &t[order[2 * start + 1]];
                Vec lo = first->v[0], hi = first->v[0];
                s32 q;
                jt->name = first->kind ? "rcol_wall" : "rcol_floor";
                jt->type = "rcol";
                jt->scale.x = jt->scale.y = jt->scale.z = 1.0f;
                jt->drawMode = first->kind ? &sModeBoth : &sModeOne;
                jt->partCount = 1;
                e->joint = jt;
                e->attributes = first->attr;
                e->mapIndex = (s16)group;
                PSMTXIdentity(e->worldMtx);
                PSMTXIdentity(e->localMtx);
                PSMTXIdentity(e->animMtx);
                e->vectors = &sVectors[start];
                e->vectorCount = (s16)(i + 1 - start);
                for (q = start; q <= i; q++) {
                    const RcolTri* r = &t[order[2 * q + 1]];
                    HitVector* v = &sVectors[q];
                    s32 k;
                    v->v0 = r->v[0];
                    v->v1 = r->v[1];
                    v->v2 = r->v[2];
                    PSVECSubtract(&v->v2, &v->v0, &v->edge0);
                    PSVECSubtract(&v->v0, &v->v1, &v->edge1);
                    PSVECSubtract(&v->v1, &v->v2, &v->edge2);
                    PSVECCrossProduct(&v->edge0, &v->edge1, &v->normal);
                    for (k = 0; k < 3; k++) {
                        lo.x = r->v[k].x < lo.x ? r->v[k].x : lo.x;
                        lo.y = r->v[k].y < lo.y ? r->v[k].y : lo.y;
                        lo.z = r->v[k].z < lo.z ? r->v[k].z : lo.z;
                        hi.x = r->v[k].x > hi.x ? r->v[k].x : hi.x;
                        hi.y = r->v[k].y > hi.y ? r->v[k].y : hi.y;
                        hi.z = r->v[k].z > hi.z ? r->v[k].z : hi.z;
                    }
                }
                e->centerLocal.x = (lo.x + hi.x) * 0.5f;
                e->centerLocal.y = (lo.y + hi.y) * 0.5f;
                e->centerLocal.z = (lo.z + hi.z) * 0.5f;
                e->centerWorld = e->centerLocal;
                e->radius = PSVECDistance(&hi, &e->centerWorld) + 0.1f;
                jt->bboxMin = lo;
                jt->bboxMax = hi;
                jt->translation = e->centerLocal;
                sEntryCount++;
                start = i + 1;
            }
        }
        free(order);
        return kept;
    }
}

/* Remake mode without the hybrid (the default): the GameCube's collision everywhere, but for a few placed objects
 * the remake draws wider than the GameCube's object there, so Mario walked into their drawn sides (aji_10's console:
 * drawn to +-103, the GameCube's stops him 13 short). Their own .csb's walls (as the hybrid's 1b.,
 * at run time from the player's remake files; only the sub-scenes named with the prefix: the console's own
 * parts, not the dais' steps and edges that record holds too) are added as a stop around them; floors stay the
 * GameCube's. Only while the remake's room is drawn (portRemakeColLink); GameCube mode never gets them */
static const char* const kRcolStops[][3] = {
    {"aji_10", "#hd26facdc259075c1", "Sync_5_Compute"},
    {NULL, NULL, NULL},
};

static void rcolStops(const char* map, s32 group) {
    RcolTri* t = NULL;
    RcolSet none = {0};
    s32 nt = 0, cap = 0, idx, r, s, j, walls = 0, kept;
    for (s = 0; kRcolStops[s][0] != NULL && strcmp(kRcolStops[s][0], map) != 0; s++) {
    }
    if (kRcolStops[s][0] == NULL) {
        return;
    }
    {
        /* (the remake's room drawn is this map's: its placed records are) */
        const char* gcMap = NULL;
        float fit[5];
        u8* data = NULL;
        size_t size = 0;
        r = portRemake3dRoomCollision(&gcMap, fit, &data, &size);
        free(data);
        if (r == 0 || gcMap == NULL || strcmp(gcMap, map) != 0) {
            return;
        }
    }
    for (idx = 0; idx < 4096; idx++) {
        f32 pm[3][4];
        const char* rec = NULL;
        u8* pd = NULL;
        size_t ps = 0;
        unsigned long long movingSync = 0;
        s32 k;
        r = portRemake3dPlacedCollision(idx, pm, &pd, &ps, &rec, &movingSync);
        if (r < 0) {
            break;
        }
        for (k = s; r > 0 && rec != NULL && kRcolStops[k][0] != NULL; k++) {
            if (strcmp(kRcolStops[k][0], map) == 0 && rtNameEq(kRcolStops[k][1], rec)) {
                s32 movedOut = 0;
                rcolParsePlaced(pd, ps, (const f32(*)[4])pm, movingSync, kRcolStops[k][2], &t, &nt, &cap, &movedOut);
                break;
            }
        }
        free(pd);
    }
    {
        Vec lo = {1e9f, 1e9f, 1e9f}, hi = {-1e9f, -1e9f, -1e9f};
        for (j = 0; j < nt; j++) {
            s32 k;
            t[j].cut = t[j].kind != 1; /* (walls only) */
            if (t[j].kind != 1) {
                continue;
            }
            walls++;
            for (k = 0; k < 3; k++) {
                lo.x = fminf(lo.x, t[j].v[k].x), lo.y = fminf(lo.y, t[j].v[k].y), lo.z = fminf(lo.z, t[j].v[k].z);
                hi.x = fmaxf(hi.x, t[j].v[k].x), hi.y = fmaxf(hi.y, t[j].v[k].y), hi.z = fmaxf(hi.z, t[j].v[k].z);
            }
        }
        kept = walls > 0 ? rcolBuild(t, nt, &none, group) : 0;
        free(t);
        if (kept <= 0) {
            rcolFree();
            return;
        }
        strncpy(sMap, map, sizeof(sMap) - 1);
        sMap[sizeof(sMap) - 1] = '\0';
        sActive = 2;
        printf("[rcol] %s: remake stops: %d walls of the remake's placed objects drawn wider than the GameCube's, "
               "x %.0f..%.0f y %.0f..%.0f z %.0f..%.0f\n",
               map, (int)kept, lo.x, hi.x, lo.y, hi.y, lo.z, hi.z);
    }
}

HitEntry* portRemakeColLink(MapWork* wp, HitEntry* prev) {
    s32 i;
    if (!sActive || wp == NULL || strncmp(wp->entries[0].name, sMap, sizeof(sMap)) != 0) {
        return prev;
    }
    if (sActive == 2 && !portRemake3dRoomActive()) {
        return prev; /* (the stops follow the drawn remake room: the live toggle's GameCube look has none) */
    }
    for (i = 0; i < sEntryCount; i++) {
        HitEntry* e = &sEntries[i];
        if (prev == NULL) {
            hitActiveListTop = e;
        } else {
            prev->nextActive = e;
        }
        prev = e;
    }
    return prev;
}
