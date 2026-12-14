/* CGFX (BCRES) decoded (port/include/port/ctr_cgfx.h): the first model's bones, meshes and materials, the textures,
 * and the skeletal, material and visibility animations. Written from the format's public descriptions and checked
 * against the player's own files (a bone's stored local matrix against its scale, rotation and translation; a
 * texture coordinator's stored matrix against its values). Paper Cut's own code.
 *
 * Layouts used (offsets from each object's start; "rel": a self-relative offset, 0 none):
 *   file   "CGFX", +6 header size (u16), +0xC file size; then "DATA": +8 sixteen (count, rel DICT) pairs: models,
 *          textures, LUTs, materials, shaders, cameras, lights, fogs, environments, skeletal, material and
 *          visibility animations, camera, light and fog animations, emitters.
 *   DICT   +8 count, entries from +0x1C, 16 bytes each: +8 rel name, +0xC rel data.
 *   CMDL   +0 flags (0x80: skeletal), +0xB4 meshes (count, rel list of rel), +0xBC materials (count, rel DICT),
 *          +0xC4 shapes (count, rel list), +0xE0 rel skeleton (skeletal models).
 *   mesh   +0xC rel name, +0x18 shape, +0x1C material, +0x24 visible (u8), +0x25 render priority (u8).
 *   shape  +0x20 position offset (3 f), +0x2C sub-meshes (count, rel list), +0x38 vertex buffers (count, rel list).
 *   sub-mesh  +0 bones (count, rel u32 list), +8 skinning (0 none, 1 rigid, 2 smooth), +0xC faces (count, rel list).
 *   face   +0 descriptors (count, rel list); descriptor +0 index format (0x1401 u8, 0x1403 u16), +4 primitive mode
 *          (u8, 0 triangles), +8 index bytes, +0xC rel indices.
 *   vertex buffer  +0 type: 0x40000002 interleaved (+0x14 bytes, +0x18 rel data, +0x24 stride, +0x28 attributes
 *          (count, rel list): each +4 usage, +0x24 format, +0x28 elements, +0x2C scale, +0x30 offset in the vertex);
 *          0x40000001 one attribute alone (the same fields, its stride its own); 0x80000000 a fixed value (+4 usage,
 *          +0x18 count, +0x1C rel floats). Usage: 0 position, 1 normal, 2 tangent, 3 colour, 4-6 texture
 *          coordinates, 7 bone index, 8 bone weight. Format: 0x1400 s8, 0x1401 u8, 0x1402 s16, 0x1406 f32.
 *   skeleton  +0x18 bones (count, rel DICT), +0x24 scaling rule (1 Maya; each bone says itself whether it
 *          compensates: its flag 0x20).
 *   bone   +0 rel name, +4 flags (0x20 segment scale compensation), +8 index, +0xC parent (s32), +0x20 scale,
 *          +0x2C rotation (radians, Rz Ry Rx), +0x38 translation, +0x44 local matrix, +0xA4 inverse bind matrix (3x4 each), +0xD8 billboard mode.
 *   MTOB   +0xC rel name, +0x168 coordinators used, +0x16C three texture coordinators of 0x58 (+0 source, +4 mapping,
 *          +0xC matrix mode, +0x10 scale (2 f), +0x18 rotate, +0x1C translate (2 f), +0x28 matrix 3x4), +0x274 three
 *          rel texture mappers (+8 rel texture reference: +0x18 rel the texture's name).
 *   TXOB   +0x18 height, +0x1C width, +0x28 levels, +0x34 PICA format, +0x44 bytes, +0x48 rel data.
 *   CANM   +0x10 loop (1), +0x14 frames, +0x18 members (count, rel DICT). A member: +0 flags, +4 rel target,
 *          +8 type (5 bone transform: 10 slots scale xyz, rotate xyzw (w unused), translate xyz from +0xC, slot i
 *          constant when flag bit 6+i, absent when bit 16+i; 3 a 2-vector, 0 a float, 6 a colour: slot i constant when flag
 *          bit i; 2 a bool: a bit per frame). A float curve: +0 start, +4 end, +0xC rel its segment list (a count,
 *          then a rel to each segment, inline: +0x10 and +0x14 on in every file so far); a segment: +0 start,
 *          +4 end, +8 flags (bit 0 constant: its value at +0xC; bits 2-4 interpolation 0 step 1 linear 2 Hermite;
 *          bits 5-7 the keys' form), +0xC key count, +0x10 1/duration, the keys (the quantised forms after a scale,
 *          an offset and a frame scale). */
#include "port/ctr_cgfx.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BONES 512
#define MAX_MESHES 4096
#define MAX_VERTS 65536

typedef struct Curve {
    uint32_t at; /* the curve's offset in the file, 0 none */
    float value; /* a constant's value */
    int kind;    /* 0 absent, 1 constant, 2 curve */
} Curve;

typedef struct BoneTrack {
    int bone;
    Curve c[9];
} BoneTrack;

typedef struct MatTrack {
    int material;
    int what;    /* 0 coordinator 0 translate, 1 its rotate, 2 its scale, 3 the diffuse colour */
    Curve c[4];
} MatTrack;

typedef struct VisTrack {
    int mesh;
    int constant; /* -1 a curve, else its value */
    uint32_t at;  /* the bool curve */
} VisTrack;

typedef struct Anim {
    char name[64];
    float frames;
    int loops;
    int count;
    void* tracks; /* BoneTrack / MatTrack / VisTrack */
} Anim;

typedef struct Texture {
    char name[64];
    int w, h, format, levels;
    uint32_t data, bytes;
} Texture;

struct CtrCgfx {
    uint8_t* d;
    size_t size;
    int hasModel;
    int boneCount;
    CtrBone* bones;
    int meshCount;
    CtrMesh* meshes;
    int matCount;
    CtrMaterial* mats;
    int texCount;
    Texture* tex;
    int animCount[CTR_ANIM_KINDS];
    Anim* anims[CTR_ANIM_KINDS];
};

/* ---- Bytes ---- */

static uint32_t u32at(const CtrCgfx* c, uint32_t o) {
    if ((size_t)o + 4 > c->size) {
        return 0;
    }
    return (uint32_t)c->d[o] | ((uint32_t)c->d[o + 1] << 8) | ((uint32_t)c->d[o + 2] << 16) |
           ((uint32_t)c->d[o + 3] << 24);
}

static float f32at(const CtrCgfx* c, uint32_t o) {
    const uint32_t w = u32at(c, o);
    float f;
    memcpy(&f, &w, 4);
    return f;
}

static uint16_t u16at(const CtrCgfx* c, uint32_t o) {
    if ((size_t)o + 2 > c->size) {
        return 0;
    }
    return (uint16_t)(c->d[o] | (c->d[o + 1] << 8));
}

static uint8_t u8at(const CtrCgfx* c, uint32_t o) {
    return (size_t)o < c->size ? c->d[o] : 0;
}

/* the self-relative offset at o: its target, 0 none (or out of the file) */
static uint32_t rel(const CtrCgfx* c, uint32_t o) {
    const uint32_t v = u32at(c, o);
    uint64_t t;
    if (v == 0) {
        return 0;
    }
    t = (uint64_t)o + (uint64_t)(int64_t)(int32_t)v;
    return t < c->size ? (uint32_t)t : 0;
}

static void cstr(const CtrCgfx* c, uint32_t o, char* out, size_t n) {
    size_t k = 0;
    if (o != 0) {
        while (k + 1 < n && (size_t)o + k < c->size && c->d[o + k] != '\0') {
            out[k] = (char)c->d[o + k];
            k++;
        }
    }
    out[k] = '\0';
}

/* a list of count self-relative offsets at rel(o): entry k's target */
static uint32_t listAt(const CtrCgfx* c, uint32_t listOff, int k) {
    const uint32_t base = rel(c, listOff);
    return base != 0 ? rel(c, base + 4u * (uint32_t)k) : 0;
}

/* a DICT at o: its count, entry k's name and data */
static int dictCount(const CtrCgfx* c, uint32_t o) {
    uint32_t count;
    if (o == 0 || (size_t)o + 0x1C > c->size || memcmp(c->d + o, "DICT", 4) != 0) {
        return 0;
    }
    count = u32at(c, o + 8);
    if ((uint64_t)o + 0x1C + 16ull * count > c->size) {
        return 0;
    }
    return (int)count;
}

static uint32_t dictName(const CtrCgfx* c, uint32_t o, int k) {
    return rel(c, o + 0x1C + 16u * (uint32_t)k + 8);
}

static uint32_t dictData(const CtrCgfx* c, uint32_t o, int k) {
    return rel(c, o + 0x1C + 16u * (uint32_t)k + 12);
}

static void say(char* why, size_t n, const char* text) {
    if (why != NULL && n > 0) {
        snprintf(why, n, "%s", text);
    }
}

/* ---- Matrices (row-major 3x4) ---- */

static void srtMatrix(const float* s, const float* r, const float* t, float m[3][4]) {
    const float cx = cosf(r[0]), sx = sinf(r[0]), cy = cosf(r[1]), sy = sinf(r[1]), cz = cosf(r[2]),
                sz = sinf(r[2]);
    const float R[3][3] = {{cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx},
                           {sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx},
                           {-sy, cy * sx, cy * cx}};
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m[i][j] = R[i][j] * s[j];
        }
        m[i][3] = t[i];
    }
}

static void mul34(const float a[3][4], const float b[3][4], float out[3][4]) {
    float m[3][4];
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            m[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + (j == 3 ? a[i][3] : 0.0f);
        }
    }
    memcpy(out, m, sizeof(m));
}

static void apply34(const float m[3][4], const float* v, float* out) {
    const float x = v[0], y = v[1], z = v[2];
    out[0] = m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3];
    out[1] = m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3];
    out[2] = m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3];
}

static void rotate34(const float m[3][4], const float* v, float* out) {
    const float x = v[0], y = v[1], z = v[2];
    out[0] = m[0][0] * x + m[0][1] * y + m[0][2] * z;
    out[1] = m[1][0] * x + m[1][1] * y + m[1][2] * z;
    out[2] = m[2][0] * x + m[2][1] * y + m[2][2] * z;
}

/* the inverse of an affine 3x4: 0 if singular */
static int invert34(const float m[3][4], float out[3][4]) {
    const float a = m[0][0], b = m[0][1], cc = m[0][2], d = m[1][0], e = m[1][1], f = m[1][2], g = m[2][0],
                h = m[2][1], k = m[2][2];
    const float det = a * (e * k - f * h) - b * (d * k - f * g) + cc * (d * h - e * g);
    float r[3][4];
    int i;
    if (fabsf(det) < 1e-20f) {
        return 0;
    }
    r[0][0] = (e * k - f * h) / det;
    r[0][1] = (cc * h - b * k) / det;
    r[0][2] = (b * f - cc * e) / det;
    r[1][0] = (f * g - d * k) / det;
    r[1][1] = (a * k - cc * g) / det;
    r[1][2] = (cc * d - a * f) / det;
    r[2][0] = (d * h - e * g) / det;
    r[2][1] = (b * g - a * h) / det;
    r[2][2] = (a * e - b * d) / det;
    for (i = 0; i < 3; i++) {
        r[i][3] = -(r[i][0] * m[0][3] + r[i][1] * m[1][3] + r[i][2] * m[2][3]);
    }
    memcpy(out, r, sizeof(r));
    return 1;
}

void ctrCgfxUvMatrix(int mode, const float* uv, float m[2][3]) {
    const float ts = uv[0], tt = uv[1], r = uv[2], ss = uv[3], st = uv[4];
    const float c = cosf(r), s = sinf(r);
    if (mode == 1) { /* Softimage */
        m[0][0] = ss * c;
        m[0][1] = ss * s;
        m[0][2] = -ss * (c * ts + s * tt);
        m[1][0] = -st * s;
        m[1][1] = st * c;
        m[1][2] = st * (s * ts - c * tt) + 1.0f - st;
    } else if (mode == 2) { /* 3ds Max */
        m[0][0] = ss * c;
        m[0][1] = -ss * s;
        m[0][2] = ss * (-c * (ts + 0.5f) + s * (tt - 0.5f)) + 0.5f;
        m[1][0] = st * s;
        m[1][1] = st * c;
        m[1][2] = st * (-s * (ts + 0.5f) - c * (tt - 0.5f)) + 0.5f;
    } else { /* Maya (checked against the files' own stored matrices) */
        m[0][0] = ss * c;
        m[0][1] = -st * s;
        m[0][2] = ss * (0.5f * s - 0.5f * c + 0.5f - ts);
        m[1][0] = ss * s;
        m[1][1] = st * c;
        m[1][2] = st * (-0.5f * s - 0.5f * c + 0.5f - tt);
    }
}

/* ---- Textures ---- */

static const int kBits[14] = {32, 24, 16, 16, 16, 16, 16, 8, 8, 8, 4, 4, 4, 8};

static int etcClamp(int v) {
    return v < 0 ? 0 : v > 255 ? 255 : v;
}

/* one ETC1 4x4 block (its 64-bit word) into px (RGB, alpha left as it is), the block's pixel (x, y) at
   px[(y * stride + x) * 4] */
static void etc1Block(uint64_t w, uint8_t* px, int stride) {
    static const int kTable[8][4] = {{2, 8, -2, -8},       {5, 17, -5, -17},    {9, 29, -9, -29},
                                     {13, 42, -13, -42},   {18, 60, -18, -60},  {24, 80, -24, -80},
                                     {33, 106, -33, -106}, {47, 183, -47, -183}};
    const uint32_t hi = (uint32_t)(w >> 32), lo = (uint32_t)w;
    const int diff = (hi >> 1) & 1, flip = hi & 1;
    const int t1 = (hi >> 5) & 7, t2 = (hi >> 2) & 7;
    int c1[3], c2[3], x, y, k;
    if (diff) {
        for (k = 0; k < 3; k++) {
            const int base = (hi >> (27 - 8 * k)) & 31;
            int dd = (hi >> (24 - 8 * k)) & 7;
            dd = dd >= 4 ? dd - 8 : dd;
            c1[k] = (base << 3) | (base >> 2);
            c2[k] = ((base + dd) & 31) << 3 | (((base + dd) & 31) >> 2);
        }
    } else {
        for (k = 0; k < 3; k++) {
            const int a = (hi >> (28 - 8 * k)) & 15, b = (hi >> (24 - 8 * k)) & 15;
            c1[k] = a * 17;
            c2[k] = b * 17;
        }
    }
    for (x = 0; x < 4; x++) {
        for (y = 0; y < 4; y++) {
            const int i = x * 4 + y;
            const int second = flip ? y >= 2 : x >= 2;
            const int idx = ((lo >> i) & 1) | (((lo >> (i + 16)) & 1) << 1);
            const int* c = second ? c2 : c1;
            const int m = kTable[second ? t2 : t1][idx];
            uint8_t* p = px + ((size_t)y * stride + x) * 4;
            p[0] = (uint8_t)etcClamp(c[0] + m);
            p[1] = (uint8_t)etcClamp(c[1] + m);
            p[2] = (uint8_t)etcClamp(c[2] + m);
        }
    }
}

static uint64_t le64(const uint8_t* p) {
    uint64_t v = 0;
    int k;
    for (k = 7; k >= 0; k--) {
        v = (v << 8) | p[k];
    }
    return v;
}

unsigned char* ctrPicaDecode(const uint8_t* data, size_t size, int format, int w, int h) {
    unsigned char* out;
    size_t need;
    int tx, ty;
    if (data == NULL || format < 0 || format > 13 || w <= 0 || h <= 0 || w > 4096 || h > 4096 || (w & 7) ||
        (h & 7)) {
        return NULL;
    }
    need = (size_t)w * h * kBits[format] / 8;
    if (size < need) {
        return NULL;
    }
    out = (unsigned char*)malloc((size_t)w * h * 4);
    if (out == NULL) {
        return NULL;
    }
    if (format == 12 || format == 13) {
        const size_t block = format == 13 ? 16 : 8;
        size_t at = 0;
        for (ty = 0; ty < h; ty += 8) {
            for (tx = 0; tx < w; tx += 8) {
                int b;
                for (b = 0; b < 4; b++) {
                    const int bx = tx + (b & 1) * 4, by = ty + (b >> 1) * 4;
                    uint8_t* px = out + ((size_t)by * w + bx) * 4;
                    uint64_t alpha = 0xFFFFFFFFFFFFFFFFull;
                    int x, y;
                    if (format == 13) {
                        alpha = le64(data + at);
                        at += 8;
                    }
                    etc1Block(le64(data + at), px, w);
                    at += 8;
                    for (x = 0; x < 4; x++) {
                        for (y = 0; y < 4; y++) {
                            const int a = (int)((alpha >> (4 * (x * 4 + y))) & 15);
                            px[((size_t)y * w + x) * 4 + 3] = (uint8_t)(a * 17);
                        }
                    }
                    (void)block;
                }
            }
        }
    } else {
        size_t bit = 0;
        for (ty = 0; ty < h; ty += 8) {
            for (tx = 0; tx < w; tx += 8) {
                int i;
                for (i = 0; i < 64; i++) {
                    const int x = tx + ((i & 1) | ((i >> 1) & 2) | ((i >> 2) & 4));
                    const int y = ty + (((i >> 1) & 1) | ((i >> 2) & 2) | ((i >> 3) & 4));
                    const uint8_t* p = data + bit / 8;
                    uint8_t* q = out + ((size_t)y * w + x) * 4;
                    unsigned v;
                    switch (format) {
                    case 0: /* RGBA8: A B G R */
                        q[0] = p[3], q[1] = p[2], q[2] = p[1], q[3] = p[0];
                        break;
                    case 1: /* RGB8: B G R */
                        q[0] = p[2], q[1] = p[1], q[2] = p[0], q[3] = 255;
                        break;
                    case 2: /* RGBA5551 */
                        v = p[0] | (p[1] << 8);
                        q[0] = (uint8_t)(((v >> 11) & 31) * 255 / 31), q[1] = (uint8_t)(((v >> 6) & 31) * 255 / 31);
                        q[2] = (uint8_t)(((v >> 1) & 31) * 255 / 31), q[3] = (v & 1) ? 255 : 0;
                        break;
                    case 3: /* RGB565 */
                        v = p[0] | (p[1] << 8);
                        q[0] = (uint8_t)(((v >> 11) & 31) * 255 / 31), q[1] = (uint8_t)(((v >> 5) & 63) * 255 / 63);
                        q[2] = (uint8_t)((v & 31) * 255 / 31), q[3] = 255;
                        break;
                    case 4: /* RGBA4 */
                        v = p[0] | (p[1] << 8);
                        q[0] = (uint8_t)(((v >> 12) & 15) * 17), q[1] = (uint8_t)(((v >> 8) & 15) * 17);
                        q[2] = (uint8_t)(((v >> 4) & 15) * 17), q[3] = (uint8_t)((v & 15) * 17);
                        break;
                    case 5: /* LA8: A L */
                        q[0] = q[1] = q[2] = p[1], q[3] = p[0];
                        break;
                    case 6: /* HILO8: two channels, as red and green */
                        q[0] = p[1], q[1] = p[0], q[2] = 0, q[3] = 255;
                        break;
                    case 7: /* L8 */
                        q[0] = q[1] = q[2] = p[0], q[3] = 255;
                        break;
                    case 8: /* A8 */
                        q[0] = q[1] = q[2] = 255, q[3] = p[0];
                        break;
                    case 9: /* LA4 */
                        q[0] = q[1] = q[2] = (uint8_t)((p[0] >> 4) * 17), q[3] = (uint8_t)((p[0] & 15) * 17);
                        break;
                    case 10: /* L4: low nibble first */
                        v = (bit & 4) ? (p[0] >> 4) : (p[0] & 15);
                        q[0] = q[1] = q[2] = (uint8_t)(v * 17), q[3] = 255;
                        break;
                    default: /* 11 A4 */
                        v = (bit & 4) ? (p[0] >> 4) : (p[0] & 15);
                        q[0] = q[1] = q[2] = 255, q[3] = (uint8_t)(v * 17);
                        break;
                    }
                    bit += (size_t)kBits[format];
                }
            }
        }
    }
    /* (the first row decoded is the image's top: V up, a texture coordinate v samples row (1 - v) * h from the top;
       checked against the atlases' cells the files' own texture coordinators pick) */
    return out;
}

static void readTextures(CtrCgfx* c, uint32_t dict) {
    const int n = dictCount(c, dict);
    int k;
    c->tex = (Texture*)calloc((size_t)(n > 0 ? n : 1), sizeof(Texture));
    if (c->tex == NULL) {
        return;
    }
    for (k = 0; k < n; k++) {
        const uint32_t t = dictData(c, dict, k);
        Texture* x = &c->tex[c->texCount];
        if (t == 0 || (size_t)t + 8 > c->size || memcmp(c->d + t + 4, "TXOB", 4) != 0) {
            continue;
        }
        cstr(c, dictName(c, dict, k), x->name, sizeof(x->name));
        x->h = (int)u32at(c, t + 0x18);
        x->w = (int)u32at(c, t + 0x1C);
        x->levels = (int)u32at(c, t + 0x28);
        x->format = (int)u32at(c, t + 0x34);
        x->bytes = u32at(c, t + 0x44);
        x->data = rel(c, t + 0x48);
        if (u32at(c, t) != 0x20000011u || x->data == 0 || (size_t)x->data + x->bytes > c->size) {
            x->data = 0; /* (a cube or a reference: no image of its own) */
        }
        c->texCount++;
    }
}

int ctrCgfxTextureCount(const CtrCgfx* c) {
    return c != NULL ? c->texCount : 0;
}

const char* ctrCgfxTextureName(const CtrCgfx* c, int i) {
    return c != NULL && i >= 0 && i < c->texCount ? c->tex[i].name : "";
}

int ctrCgfxTextureFind(const CtrCgfx* c, const char* name) {
    int i;
    for (i = 0; c != NULL && name != NULL && i < c->texCount; i++) {
        if (strcmp(c->tex[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int ctrCgfxTextureFormat(const CtrCgfx* c, int i, int* w, int* h) {
    if (c == NULL || i < 0 || i >= c->texCount) {
        return -1;
    }
    if (w != NULL) {
        *w = c->tex[i].w;
    }
    if (h != NULL) {
        *h = c->tex[i].h;
    }
    return c->tex[i].format;
}

unsigned char* ctrCgfxTextureDecode(const CtrCgfx* c, int i, int* w, int* h) {
    const Texture* t;
    if (c == NULL || i < 0 || i >= c->texCount || c->tex[i].data == 0) {
        return NULL;
    }
    t = &c->tex[i];
    if (w != NULL) {
        *w = t->w;
    }
    if (h != NULL) {
        *h = t->h;
    }
    return ctrPicaDecode(c->d + t->data, t->bytes, t->format, t->w, t->h);
}

/* ---- The model ---- */

static void readBones(CtrCgfx* c, uint32_t skel) {
    const uint32_t dict = rel(c, skel + 0x1C);
    const int n = dictCount(c, dict);
    int k;
    if (n <= 0 || n > MAX_BONES) {
        return;
    }
    c->bones = (CtrBone*)calloc((size_t)n, sizeof(CtrBone));
    if (c->bones == NULL) {
        return;
    }
    c->boneCount = n;
    for (k = 0; k < n; k++) {
        const uint32_t b = dictData(c, dict, k);
        int idx = (int)u32at(c, b + 8), j, r;
        CtrBone* x;
        if (idx < 0 || idx >= n) {
            idx = k;
        }
        x = &c->bones[idx];
        cstr(c, rel(c, b), x->name, sizeof(x->name));
        x->parent = (int32_t)u32at(c, b + 0xC);
        if (x->parent < -1 || x->parent >= n) {
            x->parent = -1;
        }
        for (j = 0; j < 3; j++) {
            x->scale[j] = f32at(c, b + 0x20 + 4 * j);
            x->rotate[j] = f32at(c, b + 0x2C + 4 * j);
            x->translate[j] = f32at(c, b + 0x38 + 4 * j);
        }
        (void)r;
        x->billboard = (int)u32at(c, b + 0xD8);
        x->segmentScale = (u32at(c, b + 4) & 0x20) != 0; /* (its own flag: the scaling rule's Maya alone isn't it) */
    }
    /* the rest pose's world matrices: made from the hierarchy (the file's own world matrix at +0x74 is left at
       identity by its tools; +0xA4 is the inverse of the one made here) */
    {
        CtrSrt* local = (CtrSrt*)calloc((size_t)n, sizeof(CtrSrt));
        float (*world)[3][4] = (float (*)[3][4])calloc((size_t)n, sizeof(*world));
        if (local != NULL && world != NULL) {
            for (k = 0; k < n; k++) {
                memcpy(local[k].scale, c->bones[k].scale, sizeof(local[k].scale));
                memcpy(local[k].rotate, c->bones[k].rotate, sizeof(local[k].rotate));
                memcpy(local[k].translate, c->bones[k].translate, sizeof(local[k].translate));
            }
            ctrCgfxWorld(c, local, world);
            for (k = 0; k < n; k++) {
                memcpy(c->bones[k].world, world[k], sizeof(world[k]));
            }
        }
        free(local);
        free(world);
    }
}

typedef struct Attr {
    int usage, format, elements;
    float scale;
    uint32_t data; /* its first vertex's (stream), or the fixed values' */
    uint32_t stride;
    int fixed;
    float value[4];
} Attr;

static float attrValue(const CtrCgfx* c, const Attr* a, int v, int e) {
    uint32_t o;
    float x;
    if (e >= a->elements) {
        return e == 3 ? 1.0f : 0.0f;
    }
    if (a->fixed) {
        return a->value[e];
    }
    o = a->data + (uint32_t)v * a->stride;
    switch (a->format) {
    case 0x1400:
        x = (float)(int8_t)u8at(c, o + (uint32_t)e);
        break;
    case 0x1401:
        x = (float)u8at(c, o + (uint32_t)e);
        break;
    case 0x1402:
        x = (float)(int16_t)u16at(c, o + 2u * (uint32_t)e);
        break;
    case 0x1403:
        x = (float)u16at(c, o + 2u * (uint32_t)e);
        break;
    default:
        x = f32at(c, o + 4u * (uint32_t)e);
        break;
    }
    return x * (a->scale != 0.0f ? a->scale : 1.0f);
}

static int formatSize(int f) {
    return f == 0x1400 || f == 0x1401 ? 1 : f == 0x1402 || f == 0x1403 ? 2 : 4;
}

/* a shape's attributes into attrs (at most 12); their vertex count */
static int readAttrs(const CtrCgfx* c, uint32_t shape, Attr* attrs, int* count) {
    const int nb = (int)u32at(c, shape + 0x38);
    int k, verts = -1;
    *count = 0;
    for (k = 0; k < nb && k < 16; k++) {
        const uint32_t vb = listAt(c, shape + 0x3C, k);
        const uint32_t type = u32at(c, vb);
        if (vb == 0) {
            continue;
        }
        if (type == 0x40000002u) {
            const uint32_t data = rel(c, vb + 0x18), bytes = u32at(c, vb + 0x14), stride = u32at(c, vb + 0x24);
            const int na = (int)u32at(c, vb + 0x28);
            int j;
            if (data == 0 || stride == 0 || (size_t)data + bytes > c->size) {
                continue;
            }
            if (verts < 0 || (int)(bytes / stride) < verts) {
                verts = (int)(bytes / stride);
            }
            for (j = 0; j < na && *count < 12; j++) {
                const uint32_t a = listAt(c, vb + 0x2C, j);
                Attr* x = &attrs[*count];
                if (a == 0) {
                    continue;
                }
                memset(x, 0, sizeof(*x));
                x->usage = (int)u32at(c, a + 4);
                x->format = (int)u32at(c, a + 0x24);
                x->elements = (int)u32at(c, a + 0x28);
                x->scale = f32at(c, a + 0x2C);
                x->data = data + u32at(c, a + 0x30);
                x->stride = stride;
                if (x->elements > 0 && x->elements <= 4) {
                    (*count)++;
                }
            }
        } else if (type == 0x40000001u && *count < 12) {
            Attr* x = &attrs[*count];
            const uint32_t data = rel(c, vb + 0x18), bytes = u32at(c, vb + 0x14);
            memset(x, 0, sizeof(*x));
            x->usage = (int)u32at(c, vb + 4);
            x->format = (int)u32at(c, vb + 0x24);
            x->elements = (int)u32at(c, vb + 0x28);
            x->scale = f32at(c, vb + 0x2C);
            x->data = data;
            x->stride = (uint32_t)(formatSize(x->format) * (x->elements > 0 ? x->elements : 1));
            if (data != 0 && x->elements > 0 && x->elements <= 4 && (size_t)data + bytes <= c->size) {
                if (verts < 0 || (int)(bytes / x->stride) < verts) {
                    verts = (int)(bytes / x->stride);
                }
                (*count)++;
            }
        } else if (type == 0x80000000u && *count < 12) {
            Attr* x = &attrs[*count];
            const uint32_t vals = rel(c, vb + 0x1C);
            const int n = (int)u32at(c, vb + 0x18);
            int j;
            memset(x, 0, sizeof(*x));
            x->usage = (int)u32at(c, vb + 4);
            x->elements = n > 4 ? 4 : n;
            x->fixed = 1;
            x->scale = 1.0f;
            for (j = 0; j < x->elements && vals != 0; j++) {
                x->value[j] = f32at(c, vals + 4u * (uint32_t)j);
            }
            (*count)++;
        }
    }
    return verts < 0 ? 0 : verts;
}

static const Attr* attrOf(const Attr* a, int n, int usage) {
    int k;
    for (k = 0; k < n; k++) {
        if (a[k].usage == usage) {
            return &a[k];
        }
    }
    return NULL;
}

/* a mesh's vertices and triangles, from its shape (every sub-mesh, its bones) */
static int readMesh(CtrCgfx* c, uint32_t shape, CtrMesh* m) {
    Attr attrs[12];
    int na = 0, verts, ns, s;
    const Attr *pos, *nrm, *uv, *col, *bi, *bw;
    float off[3];
    int* boneOf;     /* the vertex's bone */
    uint8_t* used;   /* a vertex taken in by a sub-mesh */
    int triCap = 0;
    verts = readAttrs(c, shape, attrs, &na);
    pos = attrOf(attrs, na, 0);
    if (verts <= 0 || verts > MAX_VERTS || pos == NULL) {
        return 0;
    }
    nrm = attrOf(attrs, na, 1);
    col = attrOf(attrs, na, 3);
    uv = attrOf(attrs, na, 4);
    bi = attrOf(attrs, na, 7);
    bw = attrOf(attrs, na, 8);
    off[0] = f32at(c, shape + 0x20);
    off[1] = f32at(c, shape + 0x24);
    off[2] = f32at(c, shape + 0x28);
    m->vertices = (CtrVertex*)calloc((size_t)verts, sizeof(CtrVertex));
    boneOf = (int*)calloc((size_t)verts, sizeof(int));
    used = (uint8_t*)calloc((size_t)verts, 1);
    if (m->vertices == NULL || boneOf == NULL || used == NULL) {
        free(boneOf);
        free(used);
        return 0;
    }
    m->vertexCount = verts;
    ns = (int)u32at(c, shape + 0x2C);
    for (s = 0; s < ns && s < 256; s++) {
        const uint32_t sm = listAt(c, shape + 0x30, s);
        const int nbones = (int)u32at(c, sm);
        const uint32_t boneList = rel(c, sm + 4);
        const int skin = (int)u32at(c, sm + 8);
        const int nf = (int)u32at(c, sm + 0xC);
        int f;
        if (sm == 0) {
            continue;
        }
        if (skin > m->skinning) {
            m->skinning = skin;
        }
        for (f = 0; f < nf && f < 256; f++) {
            const uint32_t face = listAt(c, sm + 0x10, f);
            const int nd = face != 0 ? (int)u32at(c, face) : 0;
            int dI;
            for (dI = 0; dI < nd && dI < 64; dI++) {
                const uint32_t fd = listAt(c, face + 4, dI);
                const uint32_t fmt = u32at(c, fd), bytes = u32at(c, fd + 8), idx = rel(c, fd + 0xC);
                const int mode = u8at(c, fd + 4);
                const int isize = fmt == 0x1403 ? 2 : 1;
                const int n = (int)(bytes / (uint32_t)isize);
                int t;
                if (fd == 0 || idx == 0 || (size_t)idx + bytes > c->size || mode != 0) {
                    continue; /* (triangles only: every file read so far) */
                }
                if (m->triangleCount + n / 3 > triCap) {
                    const int cap = (m->triangleCount + n / 3) * 2 + 64;
                    uint16_t* g = (uint16_t*)realloc(m->triangles, (size_t)cap * 3 * sizeof(uint16_t));
                    if (g == NULL) {
                        break;
                    }
                    m->triangles = g;
                    triCap = cap;
                }
                for (t = 0; t + 2 < n; t += 3) {
                    int q, ok = 1;
                    uint16_t tri[3];
                    for (q = 0; q < 3; q++) {
                        tri[q] = isize == 2 ? u16at(c, idx + 2u * (uint32_t)(t + q)) : u8at(c, idx + (uint32_t)(t + q));
                        ok = ok && tri[q] < verts;
                    }
                    if (!ok) {
                        continue;
                    }
                    memcpy(m->triangles + 3 * m->triangleCount, tri, sizeof(tri));
                    m->triangleCount++;
                    for (q = 0; q < 3; q++) {
                        const int v = tri[q];
                        int bone = nbones > 0 ? (int)u32at(c, boneList) : 0;
                        if (used[v]) {
                            continue;
                        }
                        used[v] = 1;
                        if (skin != 0 && bi != NULL && nbones > 0) {
                            /* rigid: its one index; smooth: the heaviest */
                            int best = 0, e;
                            float most = -1.0f;
                            for (e = 0; e < bi->elements; e++) {
                                const float wgt = skin == 2 && bw != NULL ? attrValue(c, bw, v, e) : (e == 0 ? 1.0f : 0.0f);
                                if (wgt > most) {
                                    most = wgt;
                                    best = e;
                                }
                            }
                            {
                                const int li = (int)attrValue(c, bi, v, best);
                                if (li >= 0 && li < nbones) {
                                    bone = (int)u32at(c, boneList + 4u * (uint32_t)li);
                                }
                            }
                            if (skin == 2 && bw != NULL) {
                                /* every bone it's weighted to, for the blend (ss_model_make_pc.c) */
                                CtrVertex* x = &m->vertices[v];
                                float sum = 0.0f;
                                x->skinCount = 0;
                                for (e = 0; e < bi->elements && x->skinCount < 4; e++) {
                                    const float wgt = attrValue(c, bw, v, e);
                                    const int li = (int)attrValue(c, bi, v, e);
                                    if (wgt > 0.0f && li >= 0 && li < nbones) {
                                        const int bb = (int)u32at(c, boneList + 4u * (uint32_t)li);
                                        if (bb >= 0 && bb < c->boneCount) {
                                            x->skinBone[x->skinCount] = bb;
                                            x->skinWeight[x->skinCount++] = wgt;
                                            sum += wgt;
                                        }
                                    }
                                }
                                for (e = 0; e < x->skinCount; e++) {
                                    x->skinWeight[e] = sum > 0.0f ? x->skinWeight[e] / sum : 0.0f;
                                }
                                if (x->skinCount < 2) {
                                    x->skinCount = 0; /* (one bone: rigid on it) */
                                }
                            }
                        }
                        boneOf[v] = bone >= 0 && bone < c->boneCount ? bone : 0;
                        m->vertices[v].bone = boneOf[v];
                        (void)skin;
                    }
                }
            }
        }
        /* where the vertices are: a smooth-skinned sub-mesh's in model space; the others' in their bone's */
        {
            int v;
            for (v = 0; v < verts; v++) {
                if (used[v] == 1) {
                    used[v] = (uint8_t)(skin == 2 ? 3 : 2);
                }
            }
        }
    }
    {
        int v;
        for (v = 0; v < verts; v++) {
            CtrVertex* x = &m->vertices[v];
            float p[3], n3[3];
            int e;
            for (e = 0; e < 3; e++) {
                p[e] = attrValue(c, pos, v, e) + off[e];
                n3[e] = nrm != NULL ? attrValue(c, nrm, v, e) : 0.0f;
            }
            x->uv[0] = uv != NULL ? attrValue(c, uv, v, 0) : 0.0f;
            x->uv[1] = uv != NULL ? attrValue(c, uv, v, 1) : 0.0f;
            for (e = 0; e < 4; e++) {
                const float cv = col != NULL ? attrValue(c, col, v, e) : 1.0f;
                x->color[e] = (uint8_t)(cv <= 0.0f ? 0 : cv >= 1.0f ? 255 : (int)(cv * 255.0f + 0.5f));
            }
            x->bone = boneOf[v];
            if (c->boneCount > 0 && used[v] == 3) {
                /* model space: into the bone's */
                float inv[3][4];
                memcpy(x->pos, p, sizeof(p));
                memcpy(x->nrm, n3, sizeof(n3));
                if (invert34(c->bones[x->bone].world, inv)) {
                    apply34(inv, p, x->local);
                } else {
                    memcpy(x->local, p, sizeof(p));
                }
            } else if (c->boneCount > 0) {
                /* the bone's space: into model space */
                memcpy(x->local, p, sizeof(p));
                apply34(c->bones[x->bone].world, p, x->pos);
                rotate34(c->bones[x->bone].world, n3, x->nrm);
            } else {
                memcpy(x->local, p, sizeof(p));
                memcpy(x->pos, p, sizeof(p));
                memcpy(x->nrm, n3, sizeof(n3));
            }
        }
    }
    free(boneOf);
    free(used);
    return 1;
}

static void readMaterials(CtrCgfx* c, uint32_t dict) {
    const int n = dictCount(c, dict);
    int k;
    c->mats = (CtrMaterial*)calloc((size_t)(n > 0 ? n : 1), sizeof(CtrMaterial));
    if (c->mats == NULL) {
        return;
    }
    c->matCount = n;
    for (k = 0; k < n; k++) {
        const uint32_t m = dictData(c, dict, k);
        CtrMaterial* x = &c->mats[k];
        const uint32_t co = m + 0x16C;
        uint32_t mapper, ref;
        float uv[5];
        cstr(c, dictName(c, dict, k), x->name, sizeof(x->name));
        x->texture = -1;
        x->wrapS = x->wrapT = 1;
        if (m == 0 || (size_t)m + 8 > c->size || memcmp(c->d + m + 4, "MTOB", 4) != 0) {
            x->uvScale[0] = x->uvScale[1] = 1.0f;
            continue;
        }
        x->uvSource = (int)u32at(c, co);
        x->matrixMode = (int)u32at(c, co + 0xC);
        x->uvScale[0] = f32at(c, co + 0x10);
        x->uvScale[1] = f32at(c, co + 0x14);
        x->uvRotate = f32at(c, co + 0x18);
        x->uvTranslate[0] = f32at(c, co + 0x1C);
        x->uvTranslate[1] = f32at(c, co + 0x20);
        uv[0] = x->uvTranslate[0];
        uv[1] = x->uvTranslate[1];
        uv[2] = x->uvRotate;
        uv[3] = x->uvScale[0];
        uv[4] = x->uvScale[1];
        if (u32at(c, m + 0x168) == 0) {
            uv[0] = uv[1] = uv[2] = 0.0f;
            uv[3] = uv[4] = 1.0f;
            x->uvScale[0] = x->uvScale[1] = 1.0f;
            x->uvTranslate[0] = x->uvTranslate[1] = x->uvRotate = 0.0f;
        }
        ctrCgfxUvMatrix(x->matrixMode, uv, x->uvMatrix);
        /* (the diffuse colour: the material colour block's, RGBA floats at +0x44) */
        {
            int e;
            for (e = 0; e < 4; e++) {
                const float v = f32at(c, m + 0x44 + 4u * (uint32_t)e);
                x->diffuse[e] = (uint8_t)(v <= 0.0f ? 0 : v >= 1.0f ? 255 : (int)(v * 255.0f + 0.5f));
            }
        }
        {
            /* the fragment operation's blend mode: +0x... is not read; alpha from the texture decides */
            x->translucent = 0;
        }
        /* its face culling: the rasterization block's command pair (+0x110: the value, +0x114: the header for
           register 0x40, GPUREG_FACECULLING_CONFIG: 0 none, 1 counter-clockwise faces culled, 2 clockwise ones);
           none when it isn't there */
        x->cull = 0;
        if ((size_t)m + 0x118 <= c->size && (u32at(c, m + 0x114) & 0xFFFF) == 0x40) {
            const uint32_t mode = u32at(c, m + 0x110) & 3;
            x->cull = mode == 1 || mode == 2 ? (int)mode : 0;
        }
        mapper = rel(c, m + 0x274);
        ref = mapper != 0 ? rel(c, mapper + 8) : 0;
        if (ref != 0) {
            char name[64];
            cstr(c, rel(c, ref + 0x18), name, sizeof(name));
            x->texture = ctrCgfxTextureFind(c, name);
            /* its sampler's wrap: the PICA command for the texture unit's parameters (register 0x83: wrap T bits
               8-10, wrap S bits 12-14; 0 clamp, 1 border, 2 repeat, 3 mirror) among the mapper's commands */
            {
                int w;
                for (w = 0; w < 12; w++) {
                    const uint32_t hdr = u32at(c, mapper + 0x1C + 4u * (uint32_t)w);
                    const uint32_t reg = hdr & 0xFFFF, extra = (hdr >> 20) & 0xFF;
                    if (reg == 0x81 && (hdr >> 31) && extra >= 2) {
                        const uint32_t param = u32at(c, mapper + 0x1C + 4u * (uint32_t)w + 8);
                        const int ws = (int)((param >> 12) & 7), wt = (int)((param >> 8) & 7);
                        x->wrapS = ws == 2 ? 1 : ws == 3 ? 2 : 0;
                        x->wrapT = wt == 2 ? 1 : wt == 3 ? 2 : 0;
                        break;
                    }
                }
            }
        }
    }
}

static void readModel(CtrCgfx* c, uint32_t o) {
    const int nm = (int)u32at(c, o + 0xB4);
    int k;
    c->hasModel = 1;
    if (u32at(c, o) & 0x80) {
        const uint32_t skel = rel(c, o + 0xE0);
        if (skel != 0 && (size_t)skel + 8 <= c->size && memcmp(c->d + skel + 4, "SOBJ", 4) == 0) {
            readBones(c, skel);
        }
    }
    readMaterials(c, rel(c, o + 0xC0));
    if (nm <= 0 || nm > MAX_MESHES) {
        return;
    }
    c->meshes = (CtrMesh*)calloc((size_t)nm, sizeof(CtrMesh));
    if (c->meshes == NULL) {
        return;
    }
    for (k = 0; k < nm; k++) {
        const uint32_t mesh = listAt(c, o + 0xB8, k);
        CtrMesh* x = &c->meshes[c->meshCount];
        int shapeIdx;
        uint32_t shape;
        memset(x, 0, sizeof(*x));
        if (mesh == 0) {
            c->meshCount++; /* (kept in its place: visibility animations name meshes by index) */
            continue;
        }
        cstr(c, rel(c, mesh + 0xC), x->name, sizeof(x->name));
        shapeIdx = (int)u32at(c, mesh + 0x18);
        x->material = (int)u32at(c, mesh + 0x1C);
        if (x->material < 0 || x->material >= c->matCount) {
            x->material = -1;
        }
        x->visible = u8at(c, mesh + 0x24) != 0;
        x->priority = u8at(c, mesh + 0x25);
        shape = shapeIdx >= 0 && shapeIdx < (int)u32at(c, o + 0xC4) ? listAt(c, o + 0xC8, shapeIdx) : 0;
        if (shape != 0) {
            readMesh(c, shape, x);
        }
        c->meshCount++;
    }
}

/* ---- Animations ---- */

static void readCurveSlot(const CtrCgfx* c, uint32_t slot, int constant, int absent, Curve* out) {
    out->kind = absent ? 0 : constant ? 1 : 2;
    out->at = 0;
    out->value = 0.0f;
    if (constant) {
        out->value = f32at(c, slot);
    } else if (!absent) {
        out->at = rel(c, slot);
        if (out->at == 0) {
            out->kind = 0;
        }
    }
}

/* a material's index by its name in a target "Materials[\"name\"]..." */
static int targetMaterial(const CtrCgfx* c, const char* target, const char** rest) {
    const char* q;
    char name[64];
    size_t n;
    int k;
    if (strncmp(target, "Materials[\"", 11) != 0) {
        return -1;
    }
    q = strchr(target + 11, '"');
    if (q == NULL) {
        return -1;
    }
    n = (size_t)(q - (target + 11));
    if (n >= sizeof(name)) {
        return -1;
    }
    memcpy(name, target + 11, n);
    name[n] = '\0';
    if (q[1] == ']' && q[2] == '.') {
        *rest = q + 3; /* (past `"].`: "TextureCoordinators[0].Scale") */
    } else if (q[1] != '\0') {
        *rest = q + 2;
    } else {
        *rest = q + 1;
    }
    for (k = 0; k < c->matCount; k++) {
        if (strcmp(c->mats[k].name, name) == 0) {
            return k;
        }
    }
    return -1;
}

static void readAnims(CtrCgfx* c, int kind, uint32_t dict) {
    const int n = dictCount(c, dict);
    int k;
    c->anims[kind] = (Anim*)calloc((size_t)(n > 0 ? n : 1), sizeof(Anim));
    if (c->anims[kind] == NULL) {
        return;
    }
    for (k = 0; k < n; k++) {
        const uint32_t a = dictData(c, dict, k);
        Anim* x = &c->anims[kind][c->animCount[kind]];
        const uint32_t members = rel(c, a + 0x1C);
        const int nmem = u32at(c, a + 0x18) != 0 ? dictCount(c, members) : 0;
        int j, used = 0;
        if (a == 0 || (size_t)a + 4 > c->size || memcmp(c->d + a, "CANM", 4) != 0) {
            continue;
        }
        cstr(c, dictName(c, dict, k), x->name, sizeof(x->name));
        x->loops = u32at(c, a + 0x10) == 1;
        x->frames = f32at(c, a + 0x14);
        if (kind == CTR_ANIM_SKELETAL) {
            x->tracks = calloc((size_t)(nmem > 0 ? nmem : 1), sizeof(BoneTrack));
        } else if (kind == CTR_ANIM_MATERIAL) {
            x->tracks = calloc((size_t)(nmem > 0 ? nmem : 1), sizeof(MatTrack));
        } else {
            x->tracks = calloc((size_t)(nmem > 0 ? nmem : 1), sizeof(VisTrack));
        }
        if (x->tracks == NULL) {
            continue;
        }
        for (j = 0; j < nmem; j++) {
            const uint32_t m = dictData(c, members, j);
            const uint32_t flags = u32at(c, m), type = u32at(c, m + 8);
            char target[160];
            int i;
            if (m == 0) {
                continue;
            }
            cstr(c, rel(c, m + 4), target, sizeof(target));
            if (kind == CTR_ANIM_SKELETAL && type == 5) {
                BoneTrack* t = &((BoneTrack*)x->tracks)[used];
                int bone = -1;
                for (i = 0; i < c->boneCount; i++) {
                    if (strcmp(c->bones[i].name, target) == 0) {
                        bone = i;
                        break;
                    }
                }
                if (bone < 0) {
                    continue;
                }
                t->bone = bone;
                for (i = 0; i < 9; i++) {
                    /* (ten slots in the file: the rotation's unused W at 6, so the translation is at 7-9) */
                    const int s = i < 6 ? i : i + 1;
                    readCurveSlot(c, m + 0xC + 4u * (uint32_t)s, (flags >> (6 + s)) & 1, (flags >> (16 + s)) & 1,
                                  &t->c[i]);
                }
                used++;
            } else if (kind == CTR_ANIM_MATERIAL) {
                MatTrack* t = &((MatTrack*)x->tracks)[used];
                const char* rest = "";
                const int mat = targetMaterial(c, target, &rest);
                int what = -1, comps = 0;
                if (mat < 0) {
                    continue;
                }
                if (strcmp(rest, "TextureCoordinators[0].Translate") == 0 && type == 3) {
                    what = 0, comps = 2;
                } else if (strcmp(rest, "TextureCoordinators[0].Rotate") == 0 && type == 0) {
                    what = 1, comps = 1;
                } else if (strcmp(rest, "TextureCoordinators[0].Scale") == 0 && type == 3) {
                    what = 2, comps = 2;
                } else if (strcmp(rest, "MaterialColor.Diffuse") == 0 && type == 6) {
                    what = 3, comps = 4;
                }
                if (what < 0) {
                    continue;
                }
                t->material = mat;
                t->what = what;
                for (i = 0; i < comps; i++) {
                    readCurveSlot(c, m + 0xC + 4u * (uint32_t)i, (flags >> i) & 1, 0, &t->c[i]);
                }
                used++;
            } else if (kind == CTR_ANIM_VISIBILITY && type == 2) {
                VisTrack* t = &((VisTrack*)x->tracks)[used];
                int mesh = -1;
                if (sscanf(target, "Meshes[%d].IsVisible", &mesh) != 1) {
                    /* (MeshNodeVisibilities["name"]: by the mesh's name) */
                    const char* q = strchr(target, '"');
                    if (q != NULL) {
                        for (i = 0; i < c->meshCount; i++) {
                            const size_t ln = strlen(c->meshes[i].name);
                            if (ln > 0 && strncmp(q + 1, c->meshes[i].name, ln) == 0 && q[1 + ln] == '"') {
                                mesh = i;
                                break;
                            }
                        }
                    }
                }
                if (mesh < 0 || mesh >= c->meshCount) {
                    continue;
                }
                t->mesh = mesh;
                if (flags & 1) {
                    t->constant = u32at(c, m + 0xC) != 0;
                    t->at = 0;
                } else {
                    t->constant = -1;
                    t->at = rel(c, m + 0xC);
                    if (t->at == 0) {
                        t->constant = 1;
                    }
                }
                used++;
            }
        }
        x->count = used;
        c->animCount[kind]++;
    }
}

static int s12(uint32_t v) {
    return (v & 0x800) ? (int)v - 0x1000 : (int)v;
}

typedef struct Key {
    float f, v, in, out;
} Key;

/* key k of a segment (its form q, the keys from at, its scale, offset and frame scale) */
static Key segKey(const CtrCgfx* c, int q, uint32_t at, int k, float vs, float vo, float fs) {
    Key key = {0, 0, 0, 0};
    uint32_t o;
    switch (q) {
    case 0:
        o = at + 16u * (uint32_t)k;
        key.f = f32at(c, o), key.v = f32at(c, o + 4), key.in = f32at(c, o + 8), key.out = f32at(c, o + 12);
        return key;
    case 3:
        o = at + 12u * (uint32_t)k;
        key.f = f32at(c, o), key.v = f32at(c, o + 4), key.in = key.out = f32at(c, o + 8);
        return key;
    case 1: {
        const uint32_t w = u32at(c, at + 8u * (uint32_t)k);
        key.f = (float)(w & 0xFFF), key.v = (float)(w >> 12);
        key.in = (float)(int16_t)u16at(c, at + 8u * (uint32_t)k + 4) / 256.0f;
        key.out = (float)(int16_t)u16at(c, at + 8u * (uint32_t)k + 6) / 256.0f;
        break;
    }
    case 2: {
        const uint32_t base = at + 6u * (uint32_t)k;
        const uint64_t w = (uint64_t)u32at(c, base) | ((uint64_t)u16at(c, base + 4) << 32);
        key.f = (float)(w & 0xFF), key.v = (float)((w >> 8) & 0xFFFF);
        key.in = (float)s12((uint32_t)((w >> 24) & 0xFFF)) / 32.0f;
        key.out = (float)s12((uint32_t)((w >> 36) & 0xFFF)) / 32.0f;
        break;
    }
    case 4: {
        const uint32_t base = at + 6u * (uint32_t)k;
        key.f = (float)u16at(c, base) / 32.0f, key.v = (float)u16at(c, base + 2);
        key.in = key.out = (float)(int16_t)u16at(c, base + 4) / 256.0f;
        break;
    }
    default: { /* 5 */
        const uint32_t w = u32at(c, at + 4u * (uint32_t)k);
        key.f = (float)(w & 0xFF), key.v = (float)((w >> 8) & 0xFFF);
        key.in = key.out = (float)s12(w >> 20) / 32.0f;
        break;
    }
    }
    key.f *= fs;
    key.v = key.v * vs + vo;
    key.in *= vs;
    key.out *= vs;
    return key;
}

static float segmentAt(const CtrCgfx* c, uint32_t s, float frame) {
    const uint32_t flags = u32at(c, s + 8);
    const int q = (int)((flags >> 5) & 7), interp = (int)((flags >> 2) & 7);
    const int n = (int)u32at(c, s + 0xC);
    uint32_t at;
    float vs = 1.0f, vo = 0.0f, fs = 1.0f, t, d;
    Key a, b;
    int lo, hi;
    if (flags & 1) {
        return f32at(c, s + 0xC);
    }
    if (n <= 0 || q > 5) {
        return 0.0f;
    }
    if (q == 0 || q == 3) {
        at = s + 0x14;
    } else {
        vs = f32at(c, s + 0x14);
        vo = f32at(c, s + 0x18);
        fs = f32at(c, s + 0x1C);
        at = s + 0x20;
    }
    a = segKey(c, q, at, 0, vs, vo, fs);
    if (n == 1 || frame <= a.f) {
        return a.v;
    }
    b = segKey(c, q, at, n - 1, vs, vo, fs);
    if (frame >= b.f) {
        return b.v;
    }
    /* the last key at or before frame (binary search) */
    lo = 0, hi = n - 1;
    while (hi - lo > 1) {
        const int mid = (lo + hi) / 2;
        if (segKey(c, q, at, mid, vs, vo, fs).f <= frame) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    a = segKey(c, q, at, lo, vs, vo, fs);
    b = segKey(c, q, at, hi, vs, vo, fs);
    d = b.f - a.f;
    if (d <= 0.0f) {
        return b.v;
    }
    t = (frame - a.f) / d;
    if (interp == 0) {
        return a.v;
    }
    if (interp == 1) {
        return a.v + (b.v - a.v) * t;
    }
    {
        const float t2 = t * t, t3 = t2 * t;
        return (2 * t3 - 3 * t2 + 1) * a.v + (t3 - 2 * t2 + t) * d * a.out + (-2 * t3 + 3 * t2) * b.v +
               (t3 - t2) * d * b.in;
    }
}

static float curveAt(const CtrCgfx* c, const Curve* cv, float frame, float rest) {
    uint32_t list;
    int n, k;
    if (cv->kind == 0) {
        return rest;
    }
    if (cv->kind == 1) {
        return cv->value;
    }
    /* its segments: a list (rel at +0xC; in every file read so far right after it, at +0x10) of a count, then a rel
       to each segment, inline (the word at +0x14 points to the first segment itself, not to another table: read as
       one, every curve came out as its rest value, so a lattice-built face such as Kersti's eyes never took shape) */
    list = rel(c, cv->at + 0xC);
    n = list != 0 ? (int)u32at(c, list) : 0;
    if (n <= 0 || n > 4096) {
        return rest;
    }
    {
        const float start = f32at(c, cv->at), end = f32at(c, cv->at + 4);
        if (frame < start) {
            frame = start;
        }
        if (frame > end) {
            frame = end;
        }
    }
    for (k = 0; k < n; k++) {
        const uint32_t s = rel(c, list + 4u + 4u * (uint32_t)k);
        if (s == 0) {
            continue;
        }
        if (k == n - 1 || frame < f32at(c, s + 4)) {
            return segmentAt(c, s, frame);
        }
    }
    return rest;
}

void ctrCgfxSampleSkeleton(const CtrCgfx* c, int i, float frame, CtrSrt* out) {
    int b, k;
    if (c == NULL || out == NULL) {
        return;
    }
    for (b = 0; b < c->boneCount; b++) {
        memcpy(out[b].scale, c->bones[b].scale, sizeof(out[b].scale));
        memcpy(out[b].rotate, c->bones[b].rotate, sizeof(out[b].rotate));
        memcpy(out[b].translate, c->bones[b].translate, sizeof(out[b].translate));
    }
    if (i < 0 || i >= c->animCount[CTR_ANIM_SKELETAL]) {
        return;
    }
    {
        const Anim* a = &c->anims[CTR_ANIM_SKELETAL][i];
        for (k = 0; k < a->count; k++) {
            const BoneTrack* t = &((const BoneTrack*)a->tracks)[k];
            CtrSrt* s = &out[t->bone];
            int j;
            for (j = 0; j < 3; j++) {
                s->scale[j] = curveAt(c, &t->c[j], frame, s->scale[j]);
                s->rotate[j] = curveAt(c, &t->c[3 + j], frame, s->rotate[j]);
                s->translate[j] = curveAt(c, &t->c[6 + j], frame, s->translate[j]);
            }
        }
    }
}

void ctrCgfxWorld(const CtrCgfx* c, const CtrSrt* local, float (*world)[3][4]) {
    int b, guard;
    uint8_t* done;
    if (c == NULL || local == NULL || world == NULL || c->boneCount == 0) {
        return;
    }
    done = (uint8_t*)calloc((size_t)c->boneCount, 1);
    if (done == NULL) {
        return;
    }
    /* parents first (indices aren't promised to be in order) */
    for (guard = 0; guard < c->boneCount; guard++) {
        int any = 0;
        for (b = 0; b < c->boneCount; b++) {
            const int p = c->bones[b].parent;
            float m[3][4];
            if (done[b] || (p >= 0 && !done[p])) {
                continue;
            }
            if (p >= 0 && c->bones[b].segmentScale) {
                /* segment scale compensation: T * S(parent)^-1 * R * S, the parent's own scale taken back off */
                float inv[3][4] = {{0}}, r[3][4];
                const float zero[3] = {0, 0, 0};
                int j;
                for (j = 0; j < 3; j++) {
                    inv[j][j] = local[p].scale[j] != 0.0f ? 1.0f / local[p].scale[j] : 1.0f;
                }
                srtMatrix(local[b].scale, local[b].rotate, zero, r);
                mul34(inv, r, m);
                for (j = 0; j < 3; j++) {
                    m[j][3] = local[b].translate[j];
                }
            } else {
                srtMatrix(local[b].scale, local[b].rotate, local[b].translate, m);
            }
            if (p >= 0) {
                mul34(world[p], m, world[b]);
            } else {
                memcpy(world[b], m, sizeof(m));
            }
            done[b] = 1;
            any = 1;
        }
        if (!any) {
            break;
        }
    }
    free(done);
}

void ctrCgfxSampleMaterials(const CtrCgfx* c, int i, float frame, float* uv, uint8_t* color) {
    int m, k;
    if (c == NULL) {
        return;
    }
    for (m = 0; m < c->matCount; m++) {
        if (uv != NULL) {
            uv[5 * m + 0] = c->mats[m].uvTranslate[0];
            uv[5 * m + 1] = c->mats[m].uvTranslate[1];
            uv[5 * m + 2] = c->mats[m].uvRotate;
            uv[5 * m + 3] = c->mats[m].uvScale[0];
            uv[5 * m + 4] = c->mats[m].uvScale[1];
        }
        if (color != NULL) {
            memcpy(color + 4 * m, c->mats[m].diffuse, 4);
        }
    }
    if (i < 0 || i >= c->animCount[CTR_ANIM_MATERIAL]) {
        return;
    }
    {
        const Anim* a = &c->anims[CTR_ANIM_MATERIAL][i];
        for (k = 0; k < a->count; k++) {
            const MatTrack* t = &((const MatTrack*)a->tracks)[k];
            float* u = uv != NULL ? uv + 5 * t->material : NULL;
            switch (t->what) {
            case 0:
                if (u != NULL) {
                    u[0] = curveAt(c, &t->c[0], frame, u[0]);
                    u[1] = curveAt(c, &t->c[1], frame, u[1]);
                }
                break;
            case 1:
                if (u != NULL) {
                    u[2] = curveAt(c, &t->c[0], frame, u[2]);
                }
                break;
            case 2:
                if (u != NULL) {
                    u[3] = curveAt(c, &t->c[0], frame, u[3]);
                    u[4] = curveAt(c, &t->c[1], frame, u[4]);
                }
                break;
            default:
                if (color != NULL) {
                    int e;
                    for (e = 0; e < 4; e++) {
                        const float v =
                            curveAt(c, &t->c[e], frame, (float)color[4 * t->material + e] / 255.0f);
                        color[4 * t->material + e] = (uint8_t)(v <= 0 ? 0 : v >= 1 ? 255 : (int)(v * 255.0f + 0.5f));
                    }
                }
                break;
            }
        }
    }
}

void ctrCgfxSampleVisibility(const CtrCgfx* c, int i, float frame, uint8_t* visible) {
    int m, k;
    if (c == NULL || visible == NULL) {
        return;
    }
    for (m = 0; m < c->meshCount; m++) {
        visible[m] = (uint8_t)c->meshes[m].visible;
    }
    if (i < 0 || i >= c->animCount[CTR_ANIM_VISIBILITY]) {
        return;
    }
    {
        const Anim* a = &c->anims[CTR_ANIM_VISIBILITY][i];
        for (k = 0; k < a->count; k++) {
            const VisTrack* t = &((const VisTrack*)a->tracks)[k];
            if (t->constant >= 0) {
                visible[t->mesh] = (uint8_t)t->constant;
            } else {
                /* a bit a frame from its start (low bit first), the bits after its curve's rel at +0xC */
                const float start = f32at(c, t->at), end = f32at(c, t->at + 4);
                const uint32_t bits = rel(c, t->at + 0xC);
                int f = (int)floorf((frame < start ? start : frame > end ? end : frame) - start);
                if (f < 0) {
                    f = 0;
                }
                visible[t->mesh] = bits != 0 ? (uint8_t)((u32at(c, bits + 4u * (uint32_t)(f / 32)) >> (f % 32)) & 1) : 1;
            }
        }
    }
}

int ctrCgfxAnimCount(const CtrCgfx* c, int kind) {
    return c != NULL && kind >= 0 && kind < CTR_ANIM_KINDS ? c->animCount[kind] : 0;
}

const char* ctrCgfxAnimName(const CtrCgfx* c, int kind, int i) {
    return i >= 0 && i < ctrCgfxAnimCount(c, kind) ? c->anims[kind][i].name : "";
}

int ctrCgfxAnimFind(const CtrCgfx* c, int kind, const char* name) {
    int i;
    for (i = 0; name != NULL && i < ctrCgfxAnimCount(c, kind); i++) {
        if (strcmp(c->anims[kind][i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

float ctrCgfxAnimFrames(const CtrCgfx* c, int kind, int i) {
    return i >= 0 && i < ctrCgfxAnimCount(c, kind) ? c->anims[kind][i].frames : 0.0f;
}

int ctrCgfxAnimLoops(const CtrCgfx* c, int kind, int i) {
    return i >= 0 && i < ctrCgfxAnimCount(c, kind) ? c->anims[kind][i].loops : 0;
}

/* ---- The file ---- */

/* a visibility track's mesh shown at some frame */
static int trackEverShows(const CtrCgfx* c, const VisTrack* t) {
    float start, end;
    uint32_t bits;
    int f, n;
    if (t->constant >= 0) {
        return t->constant != 0;
    }
    start = f32at(c, t->at), end = f32at(c, t->at + 4);
    bits = rel(c, t->at + 0xC);
    if (bits == 0) {
        return 1;
    }
    n = (int)floorf(end - start) + 1;
    for (f = 0; f < n && f < 65536; f++) {
        if ((u32at(c, bits + 4u * (uint32_t)(f / 32)) >> (f % 32)) & 1) {
            return 1;
        }
    }
    return 0;
}

/* a model with no mesh shown at rest (Tower Power Pokey's whole stack, e_dekasanbo_all: its stand and every move
   hide each part) is one its game shows by its own code: every textured mesh shown at rest, and the visibility
   tracks that only ever hide a mesh left out (the ones that show one some time stay). An untextured mesh is a
   marker: left hidden. */
static void shownByCode(CtrCgfx* c) {
    int m, a;
    for (m = 0; m < c->meshCount; m++) {
        if (c->meshes[m].visible) {
            return;
        }
    }
    for (m = 0; m < c->meshCount; m++) {
        const int mat = c->meshes[m].material;
        c->meshes[m].visible = mat >= 0 && mat < c->matCount && c->mats[mat].texture >= 0;
    }
    for (a = 0; a < c->animCount[CTR_ANIM_VISIBILITY]; a++) {
        Anim* x = &c->anims[CTR_ANIM_VISIBILITY][a];
        VisTrack* t = (VisTrack*)x->tracks;
        int k, kept = 0;
        for (k = 0; k < x->count; k++) {
            if (trackEverShows(c, &t[k])) {
                t[kept++] = t[k];
            }
        }
        x->count = kept;
    }
}

CtrCgfx* ctrCgfxOpen(uint8_t* data, size_t size, char* why, size_t whySize) {
    CtrCgfx* c;
    uint32_t dataBlock;
    int k;
    if (data == NULL || size < 0x40 || memcmp(data, "CGFX", 4) != 0) {
        say(why, whySize, "it isn't a CGFX file");
        free(data);
        return NULL;
    }
    c = (CtrCgfx*)calloc(1, sizeof(CtrCgfx));
    if (c == NULL) {
        free(data);
        say(why, whySize, "out of memory");
        return NULL;
    }
    c->d = data;
    c->size = size;
    dataBlock = u16at(c, 6);
    if ((size_t)dataBlock + 8 + 16 * 8 > size || memcmp(data + dataBlock, "DATA", 4) != 0) {
        say(why, whySize, "its DATA block isn't where its header says");
        ctrCgfxClose(c);
        return NULL;
    }
    readTextures(c, u32at(c, dataBlock + 8 + 8) != 0 ? rel(c, dataBlock + 12 + 8) : 0);
    if (u32at(c, dataBlock + 8) != 0) {
        const uint32_t models = rel(c, dataBlock + 12);
        if (dictCount(c, models) > 0) {
            const uint32_t m = dictData(c, models, 0);
            if (m != 0 && (size_t)m + 8 <= size && memcmp(data + m + 4, "CMDL", 4) == 0) {
                readModel(c, m);
            }
        }
    }
    for (k = 0; k < CTR_ANIM_KINDS; k++) {
        const uint32_t slot = dataBlock + 8 + 8u * (uint32_t)(9 + k);
        readAnims(c, k, u32at(c, slot) != 0 ? rel(c, slot + 4) : 0);
    }
    shownByCode(c);
    return c;
}

void ctrCgfxClose(CtrCgfx* c) {
    int k;
    if (c == NULL) {
        return;
    }
    for (k = 0; k < c->meshCount; k++) {
        free(c->meshes[k].vertices);
        free(c->meshes[k].triangles);
    }
    for (k = 0; k < CTR_ANIM_KINDS; k++) {
        int i;
        for (i = 0; i < c->animCount[k]; i++) {
            free(c->anims[k][i].tracks);
        }
        free(c->anims[k]);
    }
    free(c->meshes);
    free(c->bones);
    free(c->mats);
    free(c->tex);
    free(c->d);
    free(c);
}

int ctrCgfxHasModel(const CtrCgfx* c) {
    return c != NULL && c->hasModel;
}

int ctrCgfxBoneCount(const CtrCgfx* c) {
    return c != NULL ? c->boneCount : 0;
}

const CtrBone* ctrCgfxBone(const CtrCgfx* c, int i) {
    return c != NULL && i >= 0 && i < c->boneCount ? &c->bones[i] : NULL;
}

int ctrCgfxBoneFind(const CtrCgfx* c, const char* name) {
    int i;
    for (i = 0; c != NULL && name != NULL && i < c->boneCount; i++) {
        if (strcmp(c->bones[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int ctrCgfxMeshCount(const CtrCgfx* c) {
    return c != NULL ? c->meshCount : 0;
}

const CtrMesh* ctrCgfxMesh(const CtrCgfx* c, int i) {
    return c != NULL && i >= 0 && i < c->meshCount ? &c->meshes[i] : NULL;
}

int ctrCgfxMaterialCount(const CtrCgfx* c) {
    return c != NULL ? c->matCount : 0;
}

const CtrMaterial* ctrCgfxMaterial(const CtrCgfx* c, int i) {
    return c != NULL && i >= 0 && i < c->matCount ? &c->mats[i] : NULL;
}

int ctrCgfxBounds(const CtrCgfx* c, float bbox[6]) {
    int m, v, any = 0;
    if (c == NULL || bbox == NULL) {
        return 0;
    }
    for (m = 0; m < c->meshCount; m++) {
        const CtrMesh* x = &c->meshes[m];
        for (v = 0; v < x->vertexCount; v++) {
            int e;
            for (e = 0; e < 3; e++) {
                const float p = x->vertices[v].pos[e];
                if (!any || p < bbox[e]) {
                    bbox[e] = p;
                }
                if (!any || p > bbox[3 + e]) {
                    bbox[3 + e] = p;
                }
            }
            any = 1;
        }
    }
    return any;
}
