/* The Switch remake's camera roads (port/include/port/remake_cam.h): map/field/<room>.cam.zst, a Zstandard frame
 * around a little-endian AArch64 ELF object whose data symbols are the road's tables. Written from the public
 * format notes only (ELF64, Zstandard); every read is bounds-checked and a bad file only gives NULL. */
#include "port/remake_cam.h"
#include "port/remake_music.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef PORT_HAVE_ZSTD
#include <zstd.h>
#endif

#define MAX_FILE (8u << 20)   /* (the largest unpacked road is about 80 KB) */
#define MAX_PLAIN (32u << 20)
#define CURVE_SIZE 0x10C
#define SHAPE_SIZE 0x68
#define PLAY_SIZE 0x70
#define ANIM_SIZE 32
#define HDR_SIZE 0x140

/* ---- Bytes ---- */

static unsigned rd32(const unsigned char* p) {
    return (unsigned)p[0] | ((unsigned)p[1] << 8) | ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
}

static unsigned rd16(const unsigned char* p) {
    return (unsigned)(p[0] | (p[1] << 8));
}

static unsigned long long rd64(const unsigned char* p) {
    return (unsigned long long)rd32(p) | ((unsigned long long)rd32(p + 4) << 32);
}

static float rdf(const unsigned char* p) {
    unsigned u = rd32(p);
    float f;
    memcpy(&f, &u, sizeof(f));
    return f;
}

static int inside(size_t size, unsigned long long at, unsigned long long len) {
    return at <= size && len <= size - at;
}

static void copyName(char* out, size_t outSize, const unsigned char* in, size_t inSize) {
    size_t i;
    for (i = 0; i + 1 < outSize && i < inSize && in[i]; i++) {
        out[i] = (char)in[i];
    }
    out[i] = 0;
}

/* ---- ELF: one data symbol's bytes ---- */

typedef struct Elf {
    const unsigned char* d;
    size_t size;
    unsigned long long shoff;
    unsigned shnum, shentsize;
    const unsigned char* sym; /* the symbol table */
    size_t symCount;
    const unsigned char* str; /* its names */
    size_t strSize;
} Elf;

static const unsigned char* section(const Elf* e, unsigned i) {
    if (i >= e->shnum) {
        return NULL;
    }
    return e->d + e->shoff + (unsigned long long)i * e->shentsize;
}

static int elfOpen(Elf* e, const unsigned char* d, size_t size) {
    unsigned i;
    memset(e, 0, sizeof(*e));
    e->d = d;
    e->size = size;
    /* ELF, 64-bit, little-endian, relocatable, AArch64 */
    if (size < 0x40 || memcmp(d, "\177ELF", 4) != 0 || d[4] != 2 || d[5] != 1 || rd16(d + 0x12) != 0xB7) {
        return 0;
    }
    e->shoff = rd64(d + 0x28);
    e->shentsize = rd16(d + 0x3A);
    e->shnum = rd16(d + 0x3C);
    if (e->shentsize < 0x40 || e->shnum == 0 || !inside(size, e->shoff, (unsigned long long)e->shnum * e->shentsize)) {
        return 0;
    }
    for (i = 0; i < e->shnum; i++) {
        const unsigned char* sh = section(e, i);
        if (rd32(sh + 4) == 2) { /* SHT_SYMTAB */
            const unsigned char* strSh = section(e, rd32(sh + 0x28));
            unsigned long long off = rd64(sh + 0x18), sz = rd64(sh + 0x20);
            if (strSh == NULL || !inside(size, off, sz) || !inside(size, rd64(strSh + 0x18), rd64(strSh + 0x20))) {
                return 0;
            }
            e->sym = d + off;
            e->symCount = (size_t)(sz / 24);
            e->str = d + rd64(strSh + 0x18);
            e->strSize = (size_t)rd64(strSh + 0x20);
            return 1;
        }
    }
    return 0;
}

/* The data of the symbol whose name ends in suffix ("L5curveE", "4dataE"): its bytes and size; *len 0 (and a
 * non-NULL return) for a symbol in .bss (an empty table), NULL when there is no such symbol or it is out of the
 * file. */
static const unsigned char* elfSymbol(const Elf* e, const char* suffix, size_t* len) {
    size_t i, sl = strlen(suffix);
    static const unsigned char kEmpty[1] = {0};
    for (i = 0; i < e->symCount; i++) {
        const unsigned char* s = e->sym + i * 24;
        unsigned nameOff = rd32(s);
        unsigned shndx = rd16(s + 6);
        const char* name;
        size_t nl;
        const unsigned char* sh;
        unsigned long long val = rd64(s + 8), sz = rd64(s + 16), off;
        if (nameOff >= e->strSize) {
            continue;
        }
        name = (const char*)e->str + nameOff;
        for (nl = 0; nameOff + nl < e->strSize && name[nl]; nl++) {
        }
        if (nameOff + nl >= e->strSize) { /* not terminated inside the table */
            continue;
        }
        if (nl < sl || memcmp(name + nl - sl, suffix, sl) != 0 || strstr(name, "roadcam") == NULL) {
            continue;
        }
        sh = section(e, shndx);
        if (sh == NULL) {
            return NULL;
        }
        if (rd32(sh + 4) == 8) { /* SHT_NOBITS: an empty table */
            *len = 0;
            return kEmpty;
        }
        off = rd64(sh + 0x18);
        if (!inside(e->size, off, rd64(sh + 0x20)) || val > rd64(sh + 0x20) || sz > rd64(sh + 0x20) - val) {
            return NULL;
        }
        *len = (size_t)sz;
        return e->d + off + val;
    }
    return NULL;
}

/* where 8-byte word `at` (an offset into section sec) points after relocation: the target's bytes and how many
 * of them are left in its section; NULL when no R_AARCH64_ABS64 relocation fills that word */
static const unsigned char* elfRelocated(const Elf* e, unsigned sec, unsigned long long at, size_t* avail) {
    unsigned i;
    for (i = 0; i < e->shnum; i++) {
        const unsigned char* sh = section(e, i);
        unsigned long long off, sz, k;
        if (rd32(sh + 4) != 4 || rd32(sh + 0x2C) != sec) { /* SHT_RELA for this section */
            continue;
        }
        off = rd64(sh + 0x18);
        sz = rd64(sh + 0x20);
        if (!inside(e->size, off, sz)) {
            continue;
        }
        for (k = 0; k + 24 <= sz; k += 24) {
            const unsigned char* r = e->d + off + k;
            const unsigned long long info = rd64(r + 8);
            const unsigned symIdx = (unsigned)(info >> 32);
            const unsigned char *s, *tsh;
            unsigned long long tOff, tSz, where;
            long long add;
            if (rd64(r) != at || (info & 0xffffffffu) != 257 || symIdx >= e->symCount) {
                continue;
            }
            s = e->sym + (size_t)symIdx * 24;
            tsh = section(e, rd16(s + 6));
            if (tsh == NULL || rd32(tsh + 4) == 8) {
                return NULL;
            }
            tOff = rd64(tsh + 0x18);
            tSz = rd64(tsh + 0x20);
            add = (long long)rd64(r + 16);
            where = rd64(s + 8) + (unsigned long long)add;
            if (!inside(e->size, tOff, tSz) || where > tSz) {
                return NULL;
            }
            *avail = (size_t)(tSz - where);
            return e->d + tOff + where;
        }
    }
    return NULL;
}

/* the section and in-section offset of the symbol ending in suffix; 0 none */
static int elfSymbolAt(const Elf* e, const char* suffix, unsigned* sec, unsigned long long* val) {
    size_t i, sl = strlen(suffix);
    for (i = 0; i < e->symCount; i++) {
        const unsigned char* s = e->sym + i * 24;
        const unsigned nameOff = rd32(s);
        const char* name;
        size_t nl;
        if (nameOff >= e->strSize) {
            continue;
        }
        name = (const char*)e->str + nameOff;
        for (nl = 0; nameOff + nl < e->strSize && name[nl]; nl++) {
        }
        if (nameOff + nl >= e->strSize || nl < sl || memcmp(name + nl - sl, suffix, sl) != 0 ||
            strstr(name, "roadcam") == NULL) {
            continue;
        }
        *sec = rd16(s + 6);
        *val = rd64(s + 8);
        return 1;
    }
    return 0;
}

/* ---- Records ---- */

static void readCurve(PortRemakeCamCurve* c, const unsigned char* p) {
    int k;
    memset(c, 0, sizeof(*c));
    memcpy(c->raw, p, CURVE_SIZE);
    copyName(c->name, sizeof(c->name), p, 0x20);
    memcpy(c->flagsA, p + 0x40, 4);
    c->unk44 = rdf(p + 0x44);
    c->unk48 = rdf(p + 0x48);
    c->typeA = (int)rd32(p + 0x54);
    c->typeB = (int)rd32(p + 0x58);
    c->limA = rdf(p + 0x5C);
    c->limB = rdf(p + 0x60);
    c->fracA = rdf(p + 0x64);
    c->fracB = rdf(p + 0x68);
    c->dist = rdf(p + 0x6C);
    c->distKey = (int)rd32(p + 0x70);
    c->angle = rdf(p + 0x78);
    c->angleKey = (int)rd32(p + 0x7C);
    c->rot = rdf(p + 0x84);
    c->rotKey = (int)rd32(p + 0x88);
    c->shiftXRate = rdf(p + 0x90);
    memcpy(c->flagsB, p + 0x94, 4);
    for (k = 0; k < 3; k++) {
        c->boxMin[k] = rdf(p + 0x98 + 4 * k);
        c->boxMax[k] = rdf(p + 0xA4 + 4 * k);
    }
    c->vtxOfs = (int)rd32(p + 0xB0);
    c->vtxNum = (int)rd32(p + 0xB4);
    c->shapeOfs = (int)rd32(p + 0xB8);
    c->shapeNum = (int)rd32(p + 0xBC);
    c->areaOfs = (int)rd32(p + 0xC0);
    c->areaNum = (int)rd32(p + 0xC4);
    c->yaw = rdf(p + 0xCC);
    c->unkE8 = rdf(p + 0xE8);
    c->unkEC = rdf(p + 0xEC);
}

/* kind 0 shape, 1 area, 2 playShape */
static void readShape(PortRemakeCamShape* s, const unsigned char* p, size_t stride, int kind) {
    int k;
    memset(s, 0, sizeof(*s));
    memcpy(s->raw, p, stride);
    copyName(s->name, sizeof(s->name), p, 0x40);
    if (kind == 1) {
        s->segments = (int)rd32(p + 0x44);
        s->areaWidth = rdf(p + 0x5C);
        s->vtxOfs = (int)rd32(p + 0x60);
        s->vtxNum = (int)rd32(p + 0x64);
        return;
    }
    for (k = 0; k < 3; k++) {
        s->boxMin[k] = rdf(p + 0x40 + 4 * k);
        s->boxMax[k] = rdf(p + 0x4C + 4 * k);
    }
    s->vtxOfs = (int)rd32(p + 0x58);
    s->vtxNum = (int)rd32(p + 0x5C);
    s->faceOfs = (int)rd32(p + 0x60);
    s->faceNum = (int)rd32(p + 0x64);
    if (kind == 2) {
        s->extra[0] = (int)rd32(p + 0x68);
        s->extra[1] = (int)rd32(p + 0x6C);
    }
}

/* A table: the header's count, held to what the symbol has; NULL with *n 0 when empty or missing */
static const unsigned char* table(const Elf* e, const char* suffix, int want, size_t stride, int* n) {
    size_t len = 0;
    const unsigned char* p = elfSymbol(e, suffix, &len);
    *n = 0;
    if (p == NULL || want <= 0) {
        return NULL;
    }
    if ((size_t)want > len / stride) {
        want = (int)(len / stride);
    }
    *n = want;
    return want > 0 ? p : NULL;
}

static void* allocN(int n, size_t each, int* fail) {
    void* p;
    if (n <= 0) {
        return NULL;
    }
    p = calloc((size_t)n, each);
    if (p == NULL) {
        *fail = 1;
    }
    return p;
}

PortRemakeCam* portRemakeCamParse(const void* elf, size_t size, const char* room) {
    Elf e;
    PortRemakeCam* cam;
    const unsigned char *hdr, *p;
    size_t len = 0;
    int cnt[9], i, fail = 0;
    if (elf == NULL || !elfOpen(&e, (const unsigned char*)elf, size)) {
        return NULL;
    }
    hdr = elfSymbol(&e, "4dataE", &len);
    if (hdr == NULL || len < HDR_SIZE) {
        return NULL;
    }
    cam = (PortRemakeCam*)calloc(1, sizeof(*cam));
    if (cam == NULL) {
        return NULL;
    }
    if (room != NULL) {
        copyName(cam->room, sizeof(cam->room), (const unsigned char*)room, strlen(room));
    }
    copyName(cam->version, sizeof(cam->version), hdr + 0x44, 4);
    for (i = 0; i < 9; i++) {
        cnt[i] = (int)rd32(hdr + 0xC8 + 4 * i);
    }
    p = elfSymbol(&e, "L6cameraE", &len);
    if (p != NULL && len >= 12) {
        cam->fovY = rdf(p);
        cam->nearZ = rdf(p + 4);
        cam->farZ = rdf(p + 8);
    }

    p = table(&e, "L5curveE", cnt[0], CURVE_SIZE, &cam->curveNum);
    cam->curves = (PortRemakeCamCurve*)allocN(cam->curveNum, sizeof(*cam->curves), &fail);
    for (i = 0; cam->curves && i < cam->curveNum; i++) {
        readCurve(&cam->curves[i], p + (size_t)i * CURVE_SIZE);
    }
    p = table(&e, "L5shapeE", cnt[1], SHAPE_SIZE, &cam->shapeNum);
    cam->shapes = (PortRemakeCamShape*)allocN(cam->shapeNum, sizeof(*cam->shapes), &fail);
    for (i = 0; cam->shapes && i < cam->shapeNum; i++) {
        readShape(&cam->shapes[i], p + (size_t)i * SHAPE_SIZE, SHAPE_SIZE, 0);
    }
    p = table(&e, "L4faceE", cnt[2], 8, &cam->faceNum);
    cam->faces = (PortRemakeCamFace*)allocN(cam->faceNum, sizeof(*cam->faces), &fail);
    for (i = 0; cam->faces && i < cam->faceNum; i++) {
        cam->faces[i].idxOfs = (int)rd32(p + (size_t)i * 8);
        cam->faces[i].num = (int)rd32(p + (size_t)i * 8 + 4);
    }
    p = table(&e, "L5pointE", cnt[3], 12, &cam->pointNum);
    cam->points = (float(*)[3])allocN(cam->pointNum, sizeof(*cam->points), &fail);
    for (i = 0; cam->points && i < cam->pointNum * 3; i++) {
        cam->points[i / 3][i % 3] = rdf(p + (size_t)i * 4);
    }
    p = table(&e, "L3vtxE", cnt[4], 12, &cam->vtxNum);
    cam->vtx = (float(*)[3])allocN(cam->vtxNum, sizeof(*cam->vtx), &fail);
    for (i = 0; cam->vtx && i < cam->vtxNum * 3; i++) {
        cam->vtx[i / 3][i % 3] = rdf(p + (size_t)i * 4);
    }
    p = table(&e, "L6vtxIdxE", cnt[5], 4, &cam->vtxIdxNum);
    cam->vtxIdx = (int*)allocN(cam->vtxIdxNum, sizeof(*cam->vtxIdx), &fail);
    for (i = 0; cam->vtxIdx && i < cam->vtxIdxNum; i++) {
        cam->vtxIdx[i] = (int)rd32(p + (size_t)i * 4);
    }
    p = table(&e, "L4areaE", cnt[6], SHAPE_SIZE, &cam->areaNum);
    cam->areas = (PortRemakeCamShape*)allocN(cam->areaNum, sizeof(*cam->areas), &fail);
    for (i = 0; cam->areas && i < cam->areaNum; i++) {
        readShape(&cam->areas[i], p + (size_t)i * SHAPE_SIZE, SHAPE_SIZE, 1);
    }
    p = table(&e, "L9animCurveE", cnt[7], ANIM_SIZE, &cam->animNum);
    cam->anims = (float(*)[8])allocN(cam->animNum, sizeof(*cam->anims), &fail);
    for (i = 0; cam->anims && i < cam->animNum * 8; i++) {
        cam->anims[i / 8][i % 8] = rdf(p + (size_t)i * 4);
    }
    if (cam->animNum > 0 && p != NULL) {
        unsigned sec = 0;
        unsigned long long base = 0;
        const int haveAt = elfSymbolAt(&e, "L9animCurveE", &sec, &base);
        cam->animCurves = (PortRemakeCamAnim*)allocN(cam->animNum, sizeof(*cam->animCurves), &fail);
        for (i = 0; cam->animCurves && i < cam->animNum; i++) {
            PortRemakeCamAnim* a = &cam->animCurves[i];
            const unsigned char* rec = p + (size_t)i * ANIM_SIZE;
            size_t avail = 0;
            const unsigned char* q;
            a->n = (int)rd32(rec + 8);
            a->t0 = rdf(rec + 0xC);
            a->t1 = rdf(rec + 0x10);
            if (!haveAt || a->n <= 0 || a->n > 4096) {
                continue;
            }
            q = elfRelocated(&e, sec, base + (unsigned long long)i * ANIM_SIZE, &avail);
            a->type = (q != NULL && avail > 0) ? (char)q[0] : 0;
            q = elfRelocated(&e, sec, base + (unsigned long long)i * ANIM_SIZE + 0x18, &avail);
            if (q != NULL && (a->type == 'd' || a->type == 's')) {
                int k, want = a->type == 's' ? 2 * a->n : a->n;
                if ((size_t)want * 4 > avail) {
                    continue;
                }
                a->v = (float*)allocN(want, sizeof(float), &fail);
                for (k = 0; a->v && k < want; k++) {
                    a->v[k] = rdf(q + (size_t)k * 4);
                }
                a->vCount = a->v ? want : 0;
            }
        }
    }
    p = table(&e, "L9playShapeE", cnt[8], PLAY_SIZE, &cam->playNum);
    cam->plays = (PortRemakeCamShape*)allocN(cam->playNum, sizeof(*cam->plays), &fail);
    for (i = 0; cam->plays && i < cam->playNum; i++) {
        readShape(&cam->plays[i], p + (size_t)i * PLAY_SIZE, PLAY_SIZE, 2);
    }
    if (fail) {
        portRemakeCamFree(cam);
        return NULL;
    }
    return cam;
}

void portRemakeCamFree(PortRemakeCam* cam) {
    if (cam == NULL) {
        return;
    }
    free(cam->curves);
    free(cam->shapes);
    free(cam->faces);
    free(cam->points);
    free(cam->vtx);
    free(cam->vtxIdx);
    free(cam->areas);
    free(cam->anims);
    free(cam->plays);
    if (cam->animCurves != NULL) {
        int i;
        for (i = 0; i < cam->animNum; i++) {
            free(cam->animCurves[i].v);
        }
        free(cam->animCurves);
    }
    free(cam);
}

/* ---- The file ---- */

static unsigned char* readAll(const char* dir, const char* rel, size_t* size) {
    char path[1024];
    FILE* f;
    unsigned char* buf;
    long len;
    *size = 0;
    if (dir != NULL) {
        snprintf(path, sizeof(path), "%s/%s", dir, rel);
        f = fopen(path, "rb");
    } else {
        f = portRemakeFolderFile(rel, path, sizeof(path)) ? portRemakeOpenRead(path) : NULL;
    }
    if (f == NULL) {
        return NULL;
    }
    buf = NULL;
    if (fseek(f, 0, SEEK_END) == 0 && (len = ftell(f)) > 0 && (unsigned long)len <= MAX_FILE &&
        fseek(f, 0, SEEK_SET) == 0 && (buf = (unsigned char*)malloc((size_t)len)) != NULL) {
        if (fread(buf, 1, (size_t)len, f) == (size_t)len) {
            *size = (size_t)len;
        } else {
            free(buf);
            buf = NULL;
        }
    }
    fclose(f);
    return buf;
}

PortRemakeCam* portRemakeCamLoadIn(const char* dir, const char* room) {
    char rel[96];
    unsigned char *raw, *plain = NULL;
    size_t rawSize, plainSize = 0;
    PortRemakeCam* cam;
    size_t i;
    if (room == NULL || room[0] == 0 || strlen(room) > 32) {
        return NULL;
    }
    for (i = 0; room[i]; i++) { /* a room name only, no path */
        if (room[i] == '/' || room[i] == '\\' || room[i] == '.') {
            return NULL;
        }
    }
    snprintf(rel, sizeof(rel), "map/field/%s.cam", room);
    raw = readAll(dir, rel, &rawSize); /* an unpacked copy, if the player made one */
    if (raw != NULL) {
        cam = portRemakeCamParse(raw, rawSize, room);
        free(raw);
        return cam;
    }
#ifdef PORT_HAVE_ZSTD
    snprintf(rel, sizeof(rel), "map/field/%s.cam.zst", room);
    raw = readAll(dir, rel, &rawSize);
    if (raw == NULL) {
        return NULL;
    }
    {
        const unsigned long long known = ZSTD_getFrameContentSize(raw, rawSize);
        const size_t cap = known != ZSTD_CONTENTSIZE_UNKNOWN && known != ZSTD_CONTENTSIZE_ERROR && known <= MAX_PLAIN
                               ? (size_t)known
                               : (known == ZSTD_CONTENTSIZE_UNKNOWN ? (size_t)MAX_FILE : 0);
        if (cap > 0 && (plain = (unsigned char*)malloc(cap)) != NULL) {
            plainSize = ZSTD_decompress(plain, cap, raw, rawSize);
            if (ZSTD_isError(plainSize)) {
                plainSize = 0;
            }
        }
    }
    free(raw);
    cam = plainSize > 0 ? portRemakeCamParse(plain, plainSize, room) : NULL;
    free(plain);
    return cam;
#else
    (void)plain;
    (void)plainSize;
    return NULL;
#endif
}

/* ---- Lookups ---- */

const PortRemakeCamCurve* portRemakeCamCurveFind(const PortRemakeCam* cam, const char* name) {
    int i;
    if (cam == NULL || name == NULL) {
        return NULL;
    }
    for (i = 0; i < cam->curveNum; i++) {
        if (strcmp(cam->curves[i].name, name) == 0) {
            return &cam->curves[i];
        }
    }
    return NULL;
}

int portRemakeCamCurvePoint(const PortRemakeCam* cam, const PortRemakeCamCurve* c, int i, float pos[3], float dir[3]) {
    int half, k;
    if (cam == NULL || c == NULL || cam->points == NULL || c->vtxOfs < 0 || c->vtxNum < 2) {
        return 0;
    }
    half = c->vtxNum / 2;
    if (i < 0 || i >= half || c->vtxOfs > cam->pointNum - c->vtxNum) {
        return 0;
    }
    for (k = 0; k < 3; k++) {
        if (pos != NULL) {
            pos[k] = cam->points[c->vtxOfs + i][k];
        }
        if (dir != NULL) {
            dir[k] = cam->points[c->vtxOfs + half + i][k];
        }
    }
    return 1;
}

int portRemakeCamCurveAt(const PortRemakeCam* cam, float x, float y, float z) {
    const float slack = 20.0f; /* the floor shapes are flat: a body's height above them */
    int i, j;
    if (cam == NULL) {
        return -1;
    }
    for (i = 0; i < cam->curveNum; i++) {
        const PortRemakeCamCurve* c = &cam->curves[i];
        for (j = 0; j < c->shapeNum; j++) {
            const PortRemakeCamShape* s;
            if (c->shapeOfs < 0 || c->shapeOfs + j >= cam->shapeNum) {
                break;
            }
            s = &cam->shapes[c->shapeOfs + j];
            if (x >= s->boxMin[0] && x <= s->boxMax[0] && z >= s->boxMin[2] && z <= s->boxMax[2] &&
                y >= s->boxMin[1] - slack && y <= s->boxMax[1] + slack) {
                return i;
            }
        }
    }
    return -1;
}

float portRemakeCamAnimAt(const PortRemakeCam* cam, int i, float t, float def) {
    const PortRemakeCamAnim* a;
    float u;
    int k;
    if (cam == NULL || cam->animCurves == NULL || i < 0 || i >= cam->animNum) {
        return def;
    }
    a = &cam->animCurves[i];
    if (a->v == NULL || a->n <= 0) {
        return def;
    }
    u = a->t1 != a->t0 ? (t - a->t0) / (a->t1 - a->t0) * (float)(a->n - 1) : 0.0f;
    if (u <= 0.0f || a->n == 1) {
        return a->v[0];
    }
    if (u >= (float)(a->n - 1)) {
        return a->type == 's' ? a->v[2 * (a->n - 1)] : a->v[a->n - 1];
    }
    k = (int)u;
    u -= (float)k;
    if (a->type == 's') {
        /* (value, step): on to the next value only where step is 0, else held */
        if (a->v[2 * k + 1] != 0.0f) {
            return a->v[2 * k];
        }
        return a->v[2 * k] + u * (a->v[2 * k + 2] - a->v[2 * k]);
    }
    return a->v[k] + u * (a->v[k + 1] - a->v[k]);
}

PortRemakeCam* portRemakeCamLoad(const char* room) {
    return portRemakeCamLoadIn(NULL, room);
}
