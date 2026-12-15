/* patch_apply_test: the translation patches' applier (port/include/port/patch_apply.h) and the
 * translations' core (port/include/port/translations.h), from files made up here: random "discs", tiny
 * GameCube images with a file table, and patches written by small encoders in this file (VCDIFF with and
 * without its LZMA secondary compression, BPS, IPS, PPF). No game data and no real translation. */
#include "port/patch_apply.h"
#include "port/translations.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int sFailed;
#define CHECK(c)                                                                                                 \
    do {                                                                                                         \
        if (!(c)) {                                                                                              \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c);                                                  \
            sFailed++;                                                                                           \
        }                                                                                                        \
    } while (0)

/* ---- memory files ---- */

typedef struct Buf {
    uint8_t* p;
    size_t len, cap;
} Buf;

static void put(Buf* b, const void* d, size_t n) {
    if (b->len + n > b->cap) {
        b->cap = (b->len + n) * 2 + 64;
        b->p = (uint8_t*)realloc(b->p, b->cap);
    }
    memcpy(b->p + b->len, d, n);
    b->len += n;
}
static void put1(Buf* b, int v) {
    uint8_t c = (uint8_t)v;
    put(b, &c, 1);
}
static void putBe32(Buf* b, uint32_t v) {
    put1(b, (int)(v >> 24));
    put1(b, (int)(v >> 16));
    put1(b, (int)(v >> 8));
    put1(b, (int)v);
}
static void putLe32(Buf* b, uint32_t v) {
    put1(b, (int)v);
    put1(b, (int)(v >> 8));
    put1(b, (int)(v >> 16));
    put1(b, (int)(v >> 24));
}

static int64_t memRead(void* user, uint64_t at, void* out, size_t len) {
    Buf* b = (Buf*)user;
    if (at >= b->len) {
        return 0;
    }
    if (len > b->len - at) {
        len = (size_t)(b->len - at);
    }
    memcpy(out, b->p + at, len);
    return (int64_t)len;
}
static int memWrite(void* user, uint64_t at, const void* d, size_t len) {
    Buf* b = (Buf*)user;
    if (at + len > b->cap) {
        b->cap = (size_t)(at + len) * 2;
        b->p = (uint8_t*)realloc(b->p, b->cap);
    }
    if (at > b->len) {
        memset(b->p + b->len, 0, (size_t)(at - b->len));
    }
    memcpy(b->p + at, d, len);
    if (at + len > b->len) {
        b->len = (size_t)(at + len);
    }
    return 1;
}
static PortPatchReader reader(Buf* b) {
    PortPatchReader r;
    r.user = b;
    r.read = memRead;
    r.size = b->len;
    return r;
}

static uint32_t sRand = 12345;
static uint8_t rnd(void) {
    sRand = sRand * 1103515245u + 12345u;
    return (uint8_t)(sRand >> 16);
}

/* applies patch to source; 1 if the result equals want */
static int applyEq(Buf* patch, Buf* source, const Buf* want, char* why) {
    Buf out = {0};
    PortPatchReader p = reader(patch), s = reader(source);
    PortPatchWriter w;
    uint64_t size = 0;
    int r, eq;
    w.user = &out;
    w.write = memWrite;
    w.read = memRead;
    r = portPatchApply(&p, &s, &w, &size, NULL, NULL, why, 256);
    eq = r == PORT_PATCH_OK && want != NULL && size == want->len && memcmp(out.p, want->p, want->len) == 0;
    if (r != PORT_PATCH_OK && want != NULL) {
        printf("  apply failed: %s\n", why);
    }
    free(out.p);
    return want == NULL ? r : eq;
}

/* ---- VCDIFF, written by hand: explicit instructions, the default code table ---- */

static void vcVarint(Buf* b, uint64_t v) {
    uint8_t t[10];
    int n = 0, i;
    do {
        t[n++] = (uint8_t)(v & 0x7F);
        v >>= 7;
    } while (v != 0);
    for (i = n - 1; i >= 0; i--) {
        put1(b, t[i] | (i > 0 ? 0x80 : 0));
    }
}

typedef struct VcWin {
    Buf data, inst, addr;
    uint64_t segLen, here; /* here: segLen + bytes made */
    uint8_t* made;          /* the window's bytes, for its checksum */
    size_t madeLen;
} VcWin;

static void wMade(VcWin* w, const uint8_t* d, size_t n) {
    w->made = (uint8_t*)realloc(w->made, w->madeLen + n);
    memcpy(w->made + w->madeLen, d, n);
    w->madeLen += n;
    w->here += n;
}
static void vcAdd(VcWin* w, const uint8_t* d, size_t n) {
    put1(&w->inst, 1); /* ADD size 0: the size follows */
    vcVarint(&w->inst, n);
    put(&w->data, d, n);
    wMade(w, d, n);
}
static void vcRun(VcWin* w, uint8_t b, size_t n) {
    uint8_t* t = (uint8_t*)malloc(n);
    put1(&w->inst, 0);
    vcVarint(&w->inst, n);
    put1(&w->data, b);
    memset(t, b, n);
    wMade(w, t, n);
    free(t);
}
/* mode 0 (the address itself) or 1 (back from here); bytes: what the copy makes (for the checksum) */
static void vcCopy(VcWin* w, uint64_t addr, size_t n, int mode, const uint8_t* bytes) {
    put1(&w->inst, 19 + mode * 16);
    vcVarint(&w->inst, n);
    vcVarint(&w->addr, mode == 0 ? addr : w->here - addr);
    wMade(w, bytes, n);
}

static uint32_t adler(const uint8_t* p, size_t n) {
    uint32_t a = 1, b = 0;
    size_t i;
    for (i = 0; i < n; i++) {
        a = (a + p[i]) % 65521u;
        b = (b + a) % 65521u;
    }
    return (b << 16) | a;
}

/* a window: ind 1 source segment, 2 target segment, 0 none; sections compressed per secMask (with LZMA bytes
 * given) */
static void vcWindow(Buf* out, VcWin* w, int ind, uint64_t segPos, int checksum, int secMask, Buf* secData) {
    Buf body = {0};
    const int winInd = ind | (checksum ? 4 : 0);
    Buf* sections[3] = {&w->data, &w->inst, &w->addr};
    Buf encoded[3] = {{0}, {0}, {0}};
    int k;
    for (k = 0; k < 3; k++) {
        if (secMask & (1 << k)) {
            vcVarint(&encoded[k], sections[k]->len); /* the decoded size, then the compressed bytes */
            put(&encoded[k], secData[k].p, secData[k].len);
        } else {
            put(&encoded[k], sections[k]->p, sections[k]->len);
        }
    }
    put1(out, winInd);
    if (ind) {
        vcVarint(out, w->segLen);
        vcVarint(out, segPos);
    }
    vcVarint(&body, w->madeLen);
    put1(&body, secMask);
    vcVarint(&body, encoded[0].len);
    vcVarint(&body, encoded[1].len);
    vcVarint(&body, encoded[2].len);
    if (checksum) {
        putBe32(&body, adler(w->made, w->madeLen));
    }
    for (k = 0; k < 3; k++) {
        put(&body, encoded[k].p, encoded[k].len);
        free(encoded[k].p);
    }
    vcVarint(out, body.len);
    put(out, body.p, body.len);
    free(body.p);
}

static void vcFree(VcWin* w) {
    free(w->data.p);
    free(w->inst.p);
    free(w->addr.p);
    free(w->made);
    memset(w, 0, sizeof(*w));
}

static void vcHeader(Buf* out, int secondary) {
    put(out, "\xD6\xC3\xC4\x00", 4);
    put1(out, (secondary ? 1 : 0) | 4);
    if (secondary) {
        put1(out, secondary);
    }
    vcVarint(out, 9);
    put(out, "src//tgt/", 9);
}

/* ---- LZMA (literals and short reps only) and LZMA2 in .xz, for the secondary sections ---- */

typedef struct Enc {
    uint64_t low;
    uint32_t range;
    uint8_t cache;
    uint64_t cacheSize;
    Buf* out;
} Enc;

static void encShift(Enc* e) {
    if ((uint32_t)e->low < 0xFF000000u || (e->low >> 32) != 0) {
        uint8_t temp = e->cache;
        do {
            put1(e->out, (uint8_t)(temp + (uint8_t)(e->low >> 32)));
            temp = 0xFF;
        } while (--e->cacheSize != 0);
        e->cache = (uint8_t)(e->low >> 24);
    }
    e->cacheSize++;
    e->low = (e->low & 0x00FFFFFFu) << 8;
}
static void encBit(Enc* e, uint16_t* p, int bit) {
    const uint32_t bound = (e->range >> 11) * *p;
    if (!bit) {
        e->range = bound;
        *p += (2048 - *p) >> 5;
    } else {
        e->low += bound;
        e->range -= bound;
        *p -= *p >> 5;
    }
    while (e->range < (1u << 24)) {
        e->range <<= 8;
        encShift(e);
    }
}

typedef struct Lz {
    uint16_t probs[0x736 + 0x300 * 8];
    uint32_t state, total;
    uint8_t prev;
} Lz;

static void lzReset(Lz* z) {
    size_t i;
    for (i = 0; i < sizeof(z->probs) / sizeof(z->probs[0]); i++) {
        z->probs[i] = 1024;
    }
    z->state = 0;
}

/* lc 3, lp 0, pb 2: props byte 93. ops: a literal for each byte; 0x100 = a short rep (the last byte again) */
static void lzChunk(Lz* z, const int* ops, size_t n, Buf* packed, Buf* plain) {
    Enc e;
    size_t i;
    e.low = 0;
    e.range = 0xFFFFFFFFu;
    e.cache = 0;
    e.cacheSize = 1;
    e.out = packed;
    for (i = 0; i < n; i++) {
        const uint32_t posState = z->total & 3;
        if (ops[i] == 0x100) {
            encBit(&e, &z->probs[0 + (z->state << 4) + posState], 1);              /* IsMatch */
            encBit(&e, &z->probs[192 + z->state], 1);                              /* IsRep */
            encBit(&e, &z->probs[204 + z->state], 0);                              /* IsRepG0 */
            encBit(&e, &z->probs[240 + (z->state << 4) + posState], 0);            /* IsRep0Long: short */
            z->state = z->state < 7 ? 9 : 11;
            put1(plain, z->prev);
        } else {
            uint16_t* probs;
            uint32_t sym = 1;
            int b;
            if (z->state >= 7) {
                /* (a literal right after a rep needs the matched coding: not made here) */
                fprintf(stderr, "test encoder: literal after a rep\n");
                exit(2);
            }
            encBit(&e, &z->probs[0 + (z->state << 4) + posState], 0);
            probs = &z->probs[0x736 + 0x300 * (z->prev >> 5)];
            for (b = 7; b >= 0; b--) {
                const int bit = (ops[i] >> b) & 1;
                encBit(&e, &probs[sym], bit);
                sym = (sym << 1) | (uint32_t)bit;
            }
            z->state = z->state < 4 ? 0 : z->state < 10 ? z->state - 3 : z->state - 6;
            z->prev = (uint8_t)ops[i];
            put1(plain, ops[i]);
        }
        z->total++;
    }
    for (i = 0; i < 5; i++) {
        encShift(&e);
    }
}

static void xzHeaders(Buf* out) {
    static const uint8_t flags[2] = {0, 0};
    uint8_t block[12] = {2, 0, 0x21, 1, 16, 0, 0, 0};
    uint32_t crc;
    put(out, "\xFD" "7zXZ\0", 6);
    put(out, flags, 2);
    crc = portPatchCrc32(0, flags, 2);
    putLe32(out, crc);
    crc = portPatchCrc32(0, block, 8);
    block[8] = (uint8_t)crc;
    block[9] = (uint8_t)(crc >> 8);
    block[10] = (uint8_t)(crc >> 16);
    block[11] = (uint8_t)(crc >> 24);
    put(out, block, 12);
}

static void lzma2Chunk(Buf* out, int reset, const Buf* packed, size_t unpacked, int props) {
    put1(out, 0x80 | (reset << 5) | (int)((unpacked - 1) >> 16));
    put1(out, (int)((unpacked - 1) >> 8));
    put1(out, (int)(unpacked - 1));
    put1(out, (int)((packed->len - 1) >> 8));
    put1(out, (int)(packed->len - 1));
    if (reset >= 2) {
        put1(out, props);
    }
    put(out, packed->p, packed->len);
}

static void lzma2Stored(Buf* out, int dictReset, const uint8_t* d, size_t n) {
    put1(out, dictReset ? 1 : 2);
    put1(out, (int)((n - 1) >> 8));
    put1(out, (int)(n - 1));
    put(out, d, n);
}

/* ---- tests ---- */

static void testCrc(void) {
    CHECK(portPatchCrc32(0, "123456789", 9) == 0xCBF43926u);
}

static void makeDisc(Buf* b, size_t n) {
    size_t i;
    b->len = 0;
    for (i = 0; i < n; i++) {
        put1(b, rnd());
    }
}

static void testVcdiff(void) {
    Buf src = {0}, tgt = {0}, patch = {0}, other = {0};
    VcWin w = {0};
    char why[256];
    uint8_t add[100];
    size_t i;
    makeDisc(&src, 50000);
    /* window 1: a source segment [1000, 21000): ADD 100, COPY 5000 from source 0, RUN 300 x 'Z', COPY 64 from
       within this window (overlapping: a repeat of the run's tail), COPY 4 via mode 1 */
    for (i = 0; i < 100; i++) {
        add[i] = rnd();
    }
    w.segLen = 20000;
    w.here = w.segLen;
    vcAdd(&w, add, 100);
    vcCopy(&w, 0, 5000, 0, src.p + 1000);
    vcRun(&w, 'Z', 300);
    {
        /* copy from the window itself: from its byte 5300 (the run), 64 of them */
        uint8_t z[64];
        memset(z, 'Z', 64);
        vcCopy(&w, w.segLen + 5300, 64, 1, z);
    }
    vcCopy(&w, 7, 4, 0, src.p + 1007);
    put(&tgt, w.made, w.madeLen);
    vcHeader(&patch, 0);
    vcWindow(&patch, &w, 1, 1000, 1, 0, NULL);
    vcFree(&w);
    /* window 2: from the target made so far (VCD_TARGET): 2000 bytes from its start, with a checksum */
    w.segLen = 2000;
    w.here = w.segLen;
    vcCopy(&w, 0, 2000, 0, tgt.p);
    put(&tgt, w.made, w.madeLen);
    vcWindow(&patch, &w, 2, 0, 1, 0, NULL);
    vcFree(&w);
    /* window 3: no segment, adds only, no checksum */
    w.here = 0;
    vcAdd(&w, add, 50);
    put(&tgt, w.made, w.madeLen);
    vcWindow(&patch, &w, 0, 0, 0, 0, NULL);
    vcFree(&w);

    CHECK(applyEq(&patch, &src, &tgt, why));
    {
        PortPatchReader p = reader(&patch);
        PortPatchInfo info;
        CHECK(portPatchProbe(&p, &info, why, sizeof(why)) && info.format == PORT_PATCH_VCDIFF &&
              info.windowChecksums && info.secondary == 0 && strcmp(info.name, "src//tgt/") == 0);
    }
    /* another disc: the checksum of window 1 differs, refused */
    makeDisc(&other, 50000);
    CHECK(applyEq(&patch, &other, NULL, why) == PORT_PATCH_FAILED && strstr(why, "isn't for this disc") != NULL);
    /* a disc too small for the segment */
    other.len = 5000;
    CHECK(applyEq(&patch, &other, NULL, why) == PORT_PATCH_FAILED);
    /* a truncated patch */
    patch.len -= 10;
    CHECK(applyEq(&patch, &src, NULL, why) == PORT_PATCH_FAILED);
    free(src.p);
    free(tgt.p);
    free(patch.p);
    free(other.p);
}

static void testVcdiffLzma(void) {
    Buf src = {0}, tgt = {0}, patch = {0};
    Lz z;
    char why[256];
    int ops[600];
    size_t i, n = 0;
    makeDisc(&src, 4096);
    lzReset(&z);
    z.total = 0;
    z.prev = 0;
    /* window 1: its data section compressed (the xz headers, then an LZMA chunk: literals then short reps) */
    {
        VcWin w = {0};
        Buf packed = {0}, plain = {0}, sec[3] = {{0}, {0}, {0}};
        for (i = 0; i < 500; i++) {
            ops[n++] = "Paper Cut: a test of the decoder. "[i % 34];
        }
        for (i = 0; i < 20; i++) {
            ops[n++] = 0x100;
        }
        lzChunk(&z, ops, n, &packed, &plain);
        xzHeaders(&sec[0]);
        lzma2Chunk(&sec[0], 3, &packed, plain.len, 93);
        w.here = 0;
        vcAdd(&w, plain.p, plain.len); /* (data: the plain bytes; the window carries them compressed) */
        put(&tgt, w.made, w.madeLen);
        vcHeader(&patch, 2);
        vcWindow(&patch, &w, 0, 0, 1, 1, sec);
        vcFree(&w);
        free(packed.p);
        free(plain.p);
        free(sec[0].p);
    }
    /* window 2: the stream runs on: a stored chunk (no dictionary reset), and a source copy */
    {
        VcWin w = {0};
        Buf sec[3] = {{0}, {0}, {0}};
        uint8_t stored[300];
        for (i = 0; i < sizeof(stored); i++) {
            stored[i] = rnd();
        }
        lzma2Stored(&sec[0], 0, stored, sizeof(stored));
        w.segLen = 4096;
        w.here = w.segLen;
        vcAdd(&w, stored, sizeof(stored));
        vcCopy(&w, 100, 1000, 0, src.p + 100);
        put(&tgt, w.made, w.madeLen);
        vcWindow(&patch, &w, 1, 0, 1, 1, sec);
        z.total += sizeof(stored);
        z.prev = stored[sizeof(stored) - 1];
        vcFree(&w);
        free(sec[0].p);
    }
    /* window 3: an LZMA chunk with a state reset (props kept), its context from the dictionary so far */
    {
        VcWin w = {0};
        Buf packed = {0}, plain = {0}, sec[3] = {{0}, {0}, {0}};
        lzReset(&z);
        n = 0;
        for (i = 0; i < 200; i++) {
            ops[n++] = "Mario "[i % 6];
        }
        ops[n++] = 0x100;
        lzChunk(&z, ops, n, &packed, &plain);
        lzma2Chunk(&sec[0], 1, &packed, plain.len, 93);
        w.here = 0;
        vcAdd(&w, plain.p, plain.len);
        put(&tgt, w.made, w.madeLen);
        vcWindow(&patch, &w, 0, 0, 1, 1, sec);
        vcFree(&w);
        free(packed.p);
        free(plain.p);
        free(sec[0].p);
    }
    CHECK(applyEq(&patch, &src, &tgt, why));
    /* a damaged byte in the compressed data: refused (the checksum, or the decoder) */
    {
        Buf bad = {0};
        put(&bad, patch.p, patch.len);
        bad.p[60] ^= 0x55;
        CHECK(applyEq(&bad, &src, NULL, why) == PORT_PATCH_FAILED);
        free(bad.p);
    }
    /* DJW secondary compression: said, not applied */
    {
        Buf djw = {0};
        put(&djw, "\xD6\xC3\xC4\x00\x01\x01", 6);
        CHECK(applyEq(&djw, &src, NULL, why) == PORT_PATCH_FAILED && strstr(why, "DJW") != NULL);
        free(djw.p);
    }
    free(src.p);
    free(tgt.p);
    free(patch.p);
}

static void bpsNum(Buf* b, uint64_t v) {
    for (;;) {
        const uint8_t x = (uint8_t)(v & 0x7F);
        v >>= 7;
        if (v == 0) {
            put1(b, 0x80 | x);
            break;
        }
        put1(b, x);
        v--;
    }
}

static void testBps(void) {
    Buf src = {0}, tgt = {0}, patch = {0}, other = {0};
    char why[256];
    uint8_t add[40];
    size_t i;
    makeDisc(&src, 10000);
    for (i = 0; i < sizeof(add); i++) {
        add[i] = rnd();
    }
    /* target: SourceRead 1000 | TargetRead 40 | SourceCopy 500 from 5000 | TargetCopy 300 from 1030 (overlaps) */
    put(&tgt, src.p, 1000);
    put(&tgt, add, 40);
    put(&tgt, src.p + 5000, 500);
    for (i = 0; i < 300; i++) {
        const uint8_t b = tgt.p[1030 + i];
        put1(&tgt, b);
    }
    put(&patch, "BPS1", 4);
    bpsNum(&patch, src.len);
    bpsNum(&patch, tgt.len);
    bpsNum(&patch, 0);
    bpsNum(&patch, ((1000 - 1) << 2) | 0);
    bpsNum(&patch, ((40 - 1) << 2) | 1);
    put(&patch, add, 40);
    bpsNum(&patch, ((500 - 1) << 2) | 2);
    bpsNum(&patch, (uint64_t)5000 << 1);
    bpsNum(&patch, ((300 - 1) << 2) | 3);
    bpsNum(&patch, (uint64_t)1030 << 1);
    putLe32(&patch, portPatchCrc32(0, src.p, src.len));
    putLe32(&patch, portPatchCrc32(0, tgt.p, tgt.len));
    putLe32(&patch, portPatchCrc32(0, patch.p, patch.len));
    CHECK(applyEq(&patch, &src, &tgt, why));
    makeDisc(&other, 10000);
    CHECK(applyEq(&patch, &other, NULL, why) == PORT_PATCH_FAILED && strstr(why, "CRC-32") != NULL);
    free(src.p);
    free(tgt.p);
    free(patch.p);
    free(other.p);
}

static void testIps(void) {
    Buf src = {0}, tgt = {0}, patch = {0};
    char why[256];
    makeDisc(&src, 5000);
    put(&tgt, src.p, src.len);
    put(&patch, "PATCH", 5);
    /* 3 bytes at 0x100 */
    put(&patch, "\x00\x01\x00\x00\x03" "abc", 8);
    memcpy(tgt.p + 0x100, "abc", 3);
    /* RLE: 20 x 0x7E at 0x200 */
    put(&patch, "\x00\x02\x00\x00\x00\x00\x14\x7E", 8);
    memset(tgt.p + 0x200, 0x7E, 20);
    /* past the end: grows the image */
    put(&patch, "\x00\x13\x90\x00\x02" "xy", 7);
    while (tgt.len < 0x1390) {
        put1(&tgt, 0);
    }
    put(&tgt, "xy", 2);
    put(&patch, "EOF", 3);
    CHECK(applyEq(&patch, &src, &tgt, why));
    free(src.p);
    free(tgt.p);
    free(patch.p);
}

static void testPpf(void) {
    Buf src = {0}, tgt = {0}, patch = {0}, other = {0};
    char why[256];
    char desc[50];
    makeDisc(&src, 0x9320 + 4096);
    put(&tgt, src.p, src.len);
    put(&patch, "PPF30", 5);
    put1(&patch, 2);
    memset(desc, ' ', sizeof(desc));
    memcpy(desc, "A test patch", 12);
    put(&patch, desc, 50);
    put1(&patch, 0); /* BIN */
    put1(&patch, 1); /* block check */
    put1(&patch, 0); /* no undo */
    put1(&patch, 0);
    put(&patch, src.p + 0x9320, 1024);
    /* 8-byte offset, length, data */
    putLe32(&patch, 0x40);
    putLe32(&patch, 0);
    put1(&patch, 5);
    put(&patch, "HELLO", 5);
    memcpy(tgt.p + 0x40, "HELLO", 5);
    CHECK(applyEq(&patch, &src, &tgt, why));
    {
        PortPatchReader p = reader(&patch);
        PortPatchInfo info;
        CHECK(portPatchProbe(&p, &info, why, sizeof(why)) && info.format == PORT_PATCH_PPF &&
              strcmp(info.name, "A test patch") == 0 && info.blockCheck);
    }
    makeDisc(&other, src.len);
    CHECK(applyEq(&patch, &other, NULL, why) == PORT_PATCH_FAILED && strstr(why, "check") != NULL);
    free(src.p);
    free(tgt.p);
    free(patch.p);
    free(other.p);
}

/* ---- a tiny GameCube image: a header, an apploader, a DOL, a file table, files ---- */

typedef struct FakeFile {
    const char* dir; /* NULL: at the root */
    const char* name;
    const char* text; /* (no NULs: its length is strlen's) */
} FakeFile;

static void putBe32At(Buf* b, size_t at, uint32_t v) {
    b->p[at] = (uint8_t)(v >> 24);
    b->p[at + 1] = (uint8_t)(v >> 16);
    b->p[at + 2] = (uint8_t)(v >> 8);
    b->p[at + 3] = (uint8_t)v;
}

/* files: those in "msg" first (one directory), then the root's */
static void makeImage(Buf* img, const FakeFile* files, int count, uint32_t dataAt) {
    Buf names = {0}, fst = {0};
    int i, inMsg = 0, entries;
    size_t fileAt = dataAt;
    uint32_t nameMsg;
    img->len = 0;
    while (img->len < 0x8000) {
        put1(img, 0);
    }
    memcpy(img->p, "GTEST1", 6);
    putBe32At(img, 0x1C, 0xC2339F3D);
    memcpy(img->p + 0x20, "Fake game", 9);
    putBe32At(img, 0x420, 0x2600);
    putBe32At(img, 0x2440 + 0x14, 0x40);
    putBe32At(img, 0x2600 + 0x00, 0x100); /* text0 at 0x100 in the DOL */
    putBe32At(img, 0x2600 + 0x90, 0x40);  /* 0x40 long */
    memset(img->p + 0x2700, 0x60, 0x40);
    for (i = 0; i < count; i++) {
        inMsg += files[i].dir != NULL;
    }
    entries = 1 + (inMsg > 0) + count;
    put1(&names, 0);
    nameMsg = (uint32_t)names.len;
    put(&names, "msg", 4);
    /* root */
    putBe32(&fst, 0x01000000);
    putBe32(&fst, 0);
    putBe32(&fst, (uint32_t)entries);
    if (inMsg > 0) {
        putBe32(&fst, 0x01000000 | nameMsg);
        putBe32(&fst, 0);
        putBe32(&fst, (uint32_t)(2 + inMsg));
    }
    for (i = 0; i < count; i++) {
        const size_t len = strlen(files[i].text);
        putBe32(&fst, (uint32_t)names.len);
        put(&names, files[i].name, strlen(files[i].name) + 1);
        putBe32(&fst, (uint32_t)fileAt);
        putBe32(&fst, (uint32_t)len);
        if (img->len < fileAt + len) {
            while (img->len < fileAt + len) {
                put1(img, 0);
            }
        }
        memcpy(img->p + fileAt, files[i].text, len);
        fileAt += (len + 31) & ~31u;
    }
    put(&fst, names.p, names.len);
    putBe32At(img, 0x424, 0x3000);
    putBe32At(img, 0x428, (uint32_t)fst.len);
    memcpy(img->p + 0x3000, fst.p, fst.len);
    free(names.p);
    free(fst.p);
}

typedef struct Changed {
    char paths[8][64];
    uint32_t sizes[8];
    int n;
} Changed;

static int onChanged(void* user, const char* path, uint64_t at, uint32_t size) {
    Changed* c = (Changed*)user;
    (void)at;
    if (c->n < 8) {
        snprintf(c->paths[c->n], sizeof(c->paths[0]), "%s", path);
        c->sizes[c->n++] = size;
    }
    return 0;
}

/* A patch made from two images: per 4 KB block, a copy from the disc where the block is the same, else an add. */
static void diffPatch(Buf* patch, const Buf* src, const Buf* tgt) {
    size_t at = 0;
    vcHeader(patch, 0);
    while (at < tgt->len) {
        VcWin w = {0};
        const size_t n = tgt->len - at < 4096 ? tgt->len - at : 4096;
        if (at + n <= src->len && memcmp(src->p + at, tgt->p + at, n) == 0) {
            w.segLen = n;
            w.here = n;
            vcCopy(&w, 0, n, 0, tgt->p + at);
            vcWindow(patch, &w, 1, at, 1, 0, NULL);
        } else {
            vcAdd(&w, tgt->p + at, n);
            vcWindow(patch, &w, 0, 0, 1, 0, NULL);
        }
        vcFree(&w);
        at += n;
    }
}

/* The scenario: a translation patch for a tiny disc image applied, the changed files found (an overlay), and
 * what the translations' core makes of it (the known table, the description file, the language slot). */
static void testDiscScenario(void) {
    static const FakeFile kSource[] = {
        {"msg", "global.txt", "greeting|Hello!|"},
        {"msg", "tik.txt", "door|A door.|"},
        {NULL, "map.dat", "COLLISION DATA"},
        {NULL, "title.tpl", "TPL-ENGLISH"},
    };
    static const FakeFile kTarget[] = {
        {"msg", "global.txt", "greeting|Ol\xC3\xA1, tudo bem? Uma tradu\xC3\xA7\xC3\xA3o maior.|"},
        {"msg", "tik.txt", "door|A door.|"},
        {NULL, "map.dat", "COLLISION DATA"},
        {NULL, "title.tpl", "TPL-PORTUGUES"},
    };
    Buf src = {0}, tgt = {0}, patch = {0}, out = {0};
    PortPatchReader s, p, o;
    PortPatchWriter w;
    Changed changed;
    unsigned system = 0;
    int removed = 0, i, kind = PORT_TRANSLATION_COSMETIC, text = 0;
    uint64_t size = 0;
    char why[256];
    makeImage(&src, kSource, 4, 0x4000);
    makeImage(&tgt, kTarget, 4, 0x5000); /* (the files moved: the file table changed) */
    diffPatch(&patch, &src, &tgt);
    s = reader(&src);
    p = reader(&patch);
    w.user = &out;
    w.write = memWrite;
    w.read = memRead;
    CHECK(portPatchApply(&p, &s, &w, &size, NULL, NULL, why, sizeof(why)) == PORT_PATCH_OK);
    CHECK(size == tgt.len && memcmp(out.p, tgt.p, tgt.len) == 0);
    o = reader(&out);
    memset(&changed, 0, sizeof(changed));
    CHECK(portDiscDiff(&s, &o, onChanged, &changed, &system, &removed, NULL, NULL, why, sizeof(why)) ==
          PORT_PATCH_OK);
    CHECK(system == 0 && removed == 0);
    CHECK(changed.n == 2);
    CHECK(strcmp(changed.paths[0], "/msg/global.txt") == 0);
    CHECK(strcmp(changed.paths[1], "/title.tpl") == 0);
    for (i = 0; i < changed.n; i++) {
        kind |= portTranslationFileKind(changed.paths[i]);
        text |= portTranslationIsText(changed.paths[i]);
    }
    CHECK(kind == PORT_TRANSLATION_COSMETIC && text);
    CHECK(portTranslationFileKind("/map.dat") == PORT_TRANSLATION_DATA);
    /* the header's code changed (main.dol): said */
    out.p[0x2700] ^= 1;
    CHECK(portDiscDiff(&s, &o, onChanged, &changed, &system, &removed, NULL, NULL, why, sizeof(why)) ==
              PORT_PATCH_OK &&
          (system & PORT_DISC_DOL) != 0);
    /* not a GameCube image */
    {
        Buf junk = {0};
        PortPatchReader j;
        makeDisc(&junk, 0x3000);
        j = reader(&junk);
        CHECK(portDiscDiff(&s, &j, onChanged, &changed, &system, &removed, NULL, NULL, why, sizeof(why)) ==
              PORT_PATCH_FAILED);
        free(junk.p);
    }
    free(src.p);
    free(tgt.p);
    free(patch.p);
    free(out.p);
}

static void testCore(void) {
    PortTranslationInfo a, b;
    char text[1024], id[64];
    size_t n;
    const PortKnownTranslation* k;
    /* the known table: the European pt-BR by its disc and its Spanish text changed */
    k = portTranslationKnown(0xA624277Bu, 0x12345678u, 1);
    CHECK(k != NULL && strcmp(k->gameId, "G8MP01") == 0 && strcmp(k->slot, "es") == 0 &&
          strcmp(k->lang, "pt-br") == 0 && strstr(k->credits, "SBraz Gamer") != NULL);
    CHECK(portTranslationKnown(0xA624277Bu, 0x12345678u, 0) == NULL); /* (no text changed: not it) */
    k = portTranslationKnown(0x5A682160u, 0, 1);
    CHECK(k != NULL && strcmp(k->gameId, "G8ME01") == 0 && k->slot == NULL && strstr(k->credits, "angel333119"));
    CHECK(portTranslationKnown(0xDEADBEEFu, 0, 1) == NULL);
    /* its language's mark in the changed text: "ã" or "ç", as the game's Latin-1 byte or as UTF-8 */
    CHECK(portTranslationTextMarked(k, (const uint8_t*)"n\xE3o", 3));
    CHECK(portTranslationTextMarked(k, (const uint8_t*)"voc\xC3\xAA fa\xC3\xA7\x61", 10));
    CHECK(!portTranslationTextMarked(k, (const uint8_t*)"A door. \xBFQu\xE9?", 13));
    CHECK(portTranslationKnownForDisc(0xA624277Bu, 0) != NULL && portTranslationKnownForDisc(0xA624277Bu, 1) == NULL);
    CHECK(portTranslationSlotIndex("es") == 3 && portTranslationSlotIndex("pt") == -1);
    CHECK(strcmp(portTranslationSlotCode(3), "es") == 0 && portTranslationSlotCode(7) == NULL);
    /* the description file, both ways */
    memset(&a, 0, sizeof(a));
    snprintf(a.name, sizeof(a.name), "Portugu\xC3\xAAs (BR)");
    snprintf(a.lang, sizeof(a.lang), "pt-br");
    snprintf(a.gameId, sizeof(a.gameId), "G8MP01");
    snprintf(a.slot, sizeof(a.slot), "es");
    a.sourceCrc = 0xA624277Bu;
    a.targetCrc = 0x0BADF00Du;
    snprintf(a.credits, sizeof(a.credits), "Tradu\xC3\xA7\xC3\xA3o: someone\nwith a line break");
    snprintf(a.known, sizeof(a.known), "ptbr-sbraz-eu");
    a.files = 321;
    a.bytes = 5000000000ull;
    a.kind = PORT_TRANSLATION_DATA;
    a.removed = 2;
    n = portTranslationFormat(&a, text, sizeof(text));
    CHECK(n > 0);
    memset(&b, 0, sizeof(b));
    snprintf(b.id, sizeof(b.id), "kept");
    CHECK(portTranslationParse(text, n, &b));
    CHECK(strcmp(b.id, "kept") == 0 && strcmp(b.name, a.name) == 0 && strcmp(b.slot, "es") == 0 &&
          b.sourceCrc == a.sourceCrc && b.targetCrc == a.targetCrc && b.files == 321 && b.bytes == a.bytes &&
          b.kind == PORT_TRANSLATION_DATA && b.removed == 2 && strchr(b.credits, '\n') == NULL);
    CHECK(!portTranslationParse("name=x\n", 7, &b)); /* (no disc named) */
    CHECK(portTranslationParse("name=x\r\ngame=G8ME01\r\nsource_crc=1\r\nslot=zz\r\n", 44, &b) && b.slot[0] == '\0');
    portTranslationMakeId("Portugu\xC3\xAAs (BR)", id, sizeof(id));
    CHECK(strcmp(id, "portugues-br") == 0);
    portTranslationMakeId("!!!", id, sizeof(id));
    CHECK(strcmp(id, "translation") == 0);
    /* the language row: the active translation's slot, menus' language and tokens */
    portTranslationSetActive(NULL);
    CHECK(portTranslationSlot() == -1 && portTranslationMenuLanguage() == NULL && portTranslationReplayToken()[0] == 0);
    portTranslationSetActive(&b);
    snprintf(b.slot, sizeof(b.slot), "es");
    portTranslationSetActive(&b);
    CHECK(portTranslationSlot() == 3);
    a.kind = PORT_TRANSLATION_COSMETIC;
    portTranslationSetActive(&a);
    CHECK(strcmp(portTranslationMenuLanguage(), "pt-br") == 0);
    CHECK(portTranslationOnlineToken()[0] == '\0' && strcmp(portTranslationReplayToken(), "tr-0BADF00D") == 0);
    a.kind = PORT_TRANSLATION_DATA;
    portTranslationSetActive(&a);
    CHECK(strcmp(portTranslationOnlineToken(), "tr-0BADF00D") == 0);
    portTranslationSetActive(NULL);
}

int main(void) {
    testCrc();
    testVcdiff();
    testVcdiffLzma();
    testBps();
    testIps();
    testPpf();
    testDiscScenario();
    testCore();
    if (sFailed) {
        printf("patch_apply_test: %d failed\n", sFailed);
        return 1;
    }
    printf("patch_apply_test: all passed\n");
    return 0;
}
