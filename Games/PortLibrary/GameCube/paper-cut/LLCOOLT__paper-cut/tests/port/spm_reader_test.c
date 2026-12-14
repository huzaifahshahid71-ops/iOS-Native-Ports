/* Link your Super Paper Mario's readers on files this test makes itself (no game data, no keys): a Dolphin-style
 * extracted folder, WIA and RVZ images (compression none, purge, RVZ packing with its padding generator, and
 * Zstandard when the build has it), the plain images that must be refused, LZ77 (0x10 and 0x11), and BRSTM with
 * DSP-ADPCM (port/src/common/wii_disc_pc.c, brstm_pc.c). Prints "spm_reader_test: ok" and exits 0. */
#include "port/brstm.h"
#include "port/wii_disc.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef PORT_HAVE_ZSTD
#include <zstd.h>
#endif

#ifdef _WIN32
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p, 0755)
#endif

static int sFails;

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);        \
            sFails++;                                                     \
        }                                                                 \
    } while (0)

static void put32(unsigned char* p, uint32_t v) {
    p[0] = (unsigned char)(v >> 24);
    p[1] = (unsigned char)(v >> 16);
    p[2] = (unsigned char)(v >> 8);
    p[3] = (unsigned char)v;
}

static void put16(unsigned char* p, uint32_t v) {
    p[0] = (unsigned char)(v >> 8);
    p[1] = (unsigned char)v;
}

static void put64(unsigned char* p, uint64_t v) {
    put32(p, (uint32_t)(v >> 32));
    put32(p + 4, (uint32_t)v);
}

static void writeFile(const char* path, const void* data, size_t n) {
    FILE* f = fopen(path, "wb");
    if (f == NULL) {
        printf("FAIL: can't write %s\n", path);
        sFails++;
        return;
    }
    fwrite(data, 1, n, f);
    fclose(f);
}

/* ---- LZ77 ---- */

static void testLz(void) {
    static const unsigned char lz10[] = {0x10, 9, 0, 0, 0x10, 'A', 'B', 'C', 0x30, 0x02};
    static const unsigned char lz11[] = {0x11, 9, 0, 0, 0x10, 'A', 'B', 'C', 0x50, 0x02};
    static const unsigned char bad[] = {0x10, 9, 0, 0, 0x80, 0x30, 0x02};
    unsigned char out[16];
    size_t n = 0;
    CHECK(wiiLzIs(lz10, sizeof(lz10), 64, &n) && n == 9);
    memset(out, 0, sizeof(out));
    CHECK(wiiLzDecompress(lz10, sizeof(lz10), out, 9) && memcmp(out, "ABCABCABC", 9) == 0);
    CHECK(wiiLzIs(lz11, sizeof(lz11), 64, &n) && n == 9);
    memset(out, 0, sizeof(out));
    CHECK(wiiLzDecompress(lz11, sizeof(lz11), out, 9) && memcmp(out, "ABCABCABC", 9) == 0);
    CHECK(!wiiLzIs(lz10, sizeof(lz10), 8, &n)); /* past max */
    CHECK(!wiiLzDecompress(bad, sizeof(bad), out, 9)); /* a reference before the start */
    CHECK(!wiiLzIs("RSTM", 4, 64, &n));
}

/* ---- BRSTM: two channels of DSP-ADPCM whose samples are easy to know ---- */

#define B_SAMPLES 70
#define B_BLOCK_SAMPLES 28 /* two frames */
#define B_BLOCK 16
#define B_LAST_PADDED 32
#define B_LOOP 28

static short sExpect[2][B_SAMPLES];

/* a frame: ps (scale 1 << 0, coefficient pair 1: c1 = 2048, c2 = 0: each sample is the last plus its nibble) */
static unsigned char nibbleFor(int ch, int i) {
    return (unsigned char)((i * 3 + ch * 5) % 16);
}

static size_t sBrstmLen;
static unsigned char sBrstm[4096];

static void makeBrstm(void) {
    unsigned char* b = sBrstm;
    const uint32_t headAt = 0x40, headSize = 0x200, adpcAt = headAt + headSize, blocks = 3;
    const uint32_t adpcSize = 8 + blocks * 2 * 4, dataAt = adpcAt + adpcSize, audioAt = dataAt + 0x20;
    uint32_t s1 = 0x20, s2 = 0x60, s3 = 0x80;
    int ch, i, blk;
    short hist[2] = {0, 0};
    memset(sBrstm, 0, sizeof(sBrstm));
    for (ch = 0; ch < 2; ch++) {
        short h = 0;
        for (i = 0; i < B_SAMPLES; i++) {
            int nib = nibbleFor(ch, i);
            if (nib >= 8) {
                nib -= 16;
            }
            h = (short)(h + nib);
            sExpect[ch][i] = h;
        }
    }
    memcpy(b, "RSTM", 4);
    put16(b + 4, 0xFEFF);
    put16(b + 6, 0x0100);
    put16(b + 0x0C, 0x40);
    put16(b + 0x0E, 2);
    put32(b + 0x10, headAt);
    put32(b + 0x14, headSize);
    put32(b + 0x18, adpcAt);
    put32(b + 0x1C, adpcSize);
    put32(b + 0x20, dataAt);
    /* HEAD */
    {
        unsigned char* h = b + headAt;
        unsigned char* s;
        memcpy(h, "HEAD", 4);
        put32(h + 4, headSize);
        put32(h + 8, 0x01000000);
        put32(h + 12, s1 - 8);
        put32(h + 16, 0x01000000);
        put32(h + 20, s2 - 8);
        put32(h + 24, 0x01000000);
        put32(h + 28, s3 - 8);
        s = h + s1;
        s[0] = 2; /* ADPCM */
        s[1] = 1; /* loops */
        s[2] = 2;
        put16(s + 4, 32000);
        put32(s + 8, B_LOOP);
        put32(s + 12, B_SAMPLES);
        put32(s + 16, audioAt);
        put32(s + 20, blocks);
        put32(s + 24, B_BLOCK);
        put32(s + 28, B_BLOCK_SAMPLES);
        put32(s + 32, 8);  /* the last block: one frame */
        put32(s + 36, 14);
        put32(s + 40, B_LAST_PADDED);
        h[s3] = 2;
        for (ch = 0; ch < 2; ch++) {
            const uint32_t ref = 0xA0 + (uint32_t)ch * 0x40;
            unsigned char* info = h + ref + 8;
            put32(h + s3 + 4 + ch * 8, 0x01000000);
            put32(h + s3 + 4 + ch * 8 + 4, ref - 8);
            put32(h + ref, 0x01000000);
            put32(h + ref + 4, ref + 8 - 8);
            memset(info, 0, 0x30);
            put16(info + 4, 2048); /* pair 1: c1 */
            put16(info + 0x2A, (uint16_t)sExpect[ch][B_LOOP - 1]);
            put16(info + 0x2C, (uint16_t)sExpect[ch][B_LOOP - 2]);
        }
    }
    /* ADPC: each block's starting history */
    memcpy(b + adpcAt, "ADPC", 4);
    put32(b + adpcAt + 4, adpcSize);
    for (blk = 0; blk < (int)blocks; blk++) {
        for (ch = 0; ch < 2; ch++) {
            const int first = blk * B_BLOCK_SAMPLES;
            put16(b + adpcAt + 8 + (blk * 2 + ch) * 4, (uint16_t)(first > 0 ? sExpect[ch][first - 1] : 0));
            put16(b + adpcAt + 8 + (blk * 2 + ch) * 4 + 2, (uint16_t)(first > 1 ? sExpect[ch][first - 2] : 0));
        }
    }
    /* DATA: blocks, channels interleaved */
    memcpy(b + dataAt, "DATA", 4);
    for (blk = 0; blk < (int)blocks; blk++) {
        const int last = blk == (int)blocks - 1;
        for (ch = 0; ch < 2; ch++) {
            unsigned char* at = b + audioAt + blk * B_BLOCK * 2 + ch * (last ? B_LAST_PADDED : B_BLOCK);
            int f;
            for (f = 0; f < (last ? 1 : 2); f++) {
                unsigned char* fr = at + f * 8;
                fr[0] = 0x10;
                for (i = 0; i < 14; i++) {
                    const int sample = blk * B_BLOCK_SAMPLES + f * 14 + i;
                    const unsigned char nib = nibbleFor(ch, sample);
                    fr[1 + i / 2] |= (unsigned char)((i & 1) ? nib : nib << 4);
                }
            }
        }
    }
    sBrstmLen = audioAt + 2 * B_BLOCK * 2 + 2 * B_LAST_PADDED;
    put32(b + 8, (uint32_t)sBrstmLen);
    put32(b + dataAt + 4, (uint32_t)(sBrstmLen - dataAt));
    (void)hist;
}

static size_t memRead(void* user, uint64_t off, void* buf, size_t n) {
    (void)user;
    if (off >= sBrstmLen) {
        return 0;
    }
    if (n > sBrstmLen - off) {
        n = (size_t)(sBrstmLen - off);
    }
    memcpy(buf, sBrstm + off, n);
    return n;
}

static void testBrstm(void) {
    BrstmInfo info;
    char why[64];
    short out[B_SAMPLES * 2];
    Brstm* b;
    int i, n, ok = 1;
    short coefs[16] = {0};
    short h1 = 0, h2 = 0, frame[14];
    static const unsigned char raw[8] = {0x02, 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE};
    /* one frame, no prediction: each sample its nibble times the scale (4) */
    brstmDspFrame(raw, coefs, &h1, &h2, frame, 14);
    CHECK(frame[0] == 4 && frame[1] == 8 && frame[7] == -32 && frame[8] == -28 && frame[13] == -8);
    makeBrstm();
    b = brstmOpen(memRead, NULL, &info, why, sizeof(why));
    CHECK(b != NULL);
    if (b == NULL) {
        printf("  (brstmOpen: %s)\n", why);
        return;
    }
    CHECK(info.codec == 2 && info.channels == 2 && info.rate == 32000 && info.length == B_SAMPLES && info.loops &&
          info.loopStart == B_LOOP);
    n = brstmRead(b, out, B_SAMPLES);
    CHECK(n == B_SAMPLES);
    for (i = 0; i < n; i++) {
        ok &= out[i * 2] == sExpect[0][i] && out[i * 2 + 1] == sExpect[1][i];
    }
    CHECK(ok);
    CHECK(brstmRead(b, out, 4) == 0);
    /* the loop (its own history), then a frame mid-block (ADPC's), then the start */
    CHECK(brstmSeek(b, B_LOOP) && brstmRead(b, out, 5) == 5 && out[0] == sExpect[0][B_LOOP] &&
          out[9] == sExpect[1][B_LOOP + 4]);
    CHECK(brstmSeek(b, 61) && brstmRead(b, out, 3) == 3 && out[0] == sExpect[0][61] && out[5] == sExpect[1][63]);
    CHECK(brstmSeek(b, 3) && brstmRead(b, out, 1) == 1 && out[0] == sExpect[0][3]);
    brstmClose(b);
    memcpy(sBrstm, "RSTX", 4);
    CHECK(brstmOpen(memRead, NULL, &info, why, sizeof(why)) == NULL);
    memcpy(sBrstm, "RSTM", 4);
}

/* ---- A partition's data: a boot block and a file system table with three files ---- */

#define PART_SECTORS 9
static unsigned char sPart[PART_SECTORS * 0x7C00];
static unsigned char sModel[3000], sMusic[20000], sRel[100];
static const uint32_t kModelAt = 0x2000, kMusicAt = 0x3000, kRelAt = 0x3A000;

static void makePartition(void) {
    unsigned char* fst = sPart + 0x1000;
    static const char names[] = "a\0e_mario\0rel\0relF.bin\0sound\0bgm_field.brstm\0";
    int i;
    memset(sPart, 0, sizeof(sPart));
    memcpy(sPart, "R8PE01", 6);
    put32(sPart + 0x18, 0x5D1C9EA3u);
    put32(sPart + 0x424, 0x1000 >> 2);
    for (i = 0; i < (int)sizeof(sModel); i++) {
        sModel[i] = (unsigned char)(i * 7 + 1);
    }
    for (i = 0; i < (int)sizeof(sMusic); i++) {
        sMusic[i] = (unsigned char)(i * 13 + 5);
    }
    for (i = 0; i < (int)sizeof(sRel); i++) {
        sRel[i] = (unsigned char)(255 - i);
    }
    /* root, /a, /a/e_mario, /rel, /rel/relF.bin, /sound, /sound/bgm_field.brstm */
    {
        const uint32_t count = 7, strings = count * 12;
        const uint32_t nameAt[] = {0, 0, 2, 10, 14, 23, 29};
        const int dir[] = {1, 1, 0, 1, 0, 1, 0};
        const uint32_t a[] = {0, 0, kModelAt >> 2, 0, kRelAt >> 2, 0, kMusicAt >> 2};
        const uint32_t b[] = {count, 3, sizeof(sModel), 5, sizeof(sRel), 7, sizeof(sMusic)};
        for (i = 0; i < (int)count; i++) {
            unsigned char* e = fst + i * 12;
            put32(e, nameAt[i] | (dir[i] ? 0x01000000u : 0));
            put32(e + 4, a[i]);
            put32(e + 8, b[i]);
        }
        memcpy(fst + strings, names, sizeof(names));
        put32(sPart + 0x428, (strings + (uint32_t)sizeof(names) + 3) >> 2);
    }
    memcpy(sPart + kModelAt, sModel, sizeof(sModel));
    memcpy(sPart + kMusicAt, sMusic, sizeof(sMusic));
    memcpy(sPart + kRelAt, sRel, sizeof(sRel));
}

static void checkFiles(WiiDisc* d, const char* what) {
    unsigned char buf[20000];
    void* whole;
    size_t n = 0;
    int i;
    printf("  %s: %d files, ID %s\n", what, wiiDiscCount(d), wiiDiscGameId(d));
    CHECK(strcmp(wiiDiscGameId(d), "R8PE01") == 0);
    CHECK(wiiDiscCount(d) == 3);
    i = wiiDiscFind(d, "./sound/BGM_FIELD.brstm");
    CHECK(i >= 0 && wiiDiscSize(d, i) == sizeof(sMusic));
    CHECK(i >= 0 && wiiDiscRead(d, i, 0, buf, sizeof(sMusic)) == sizeof(sMusic) && memcmp(buf, sMusic, sizeof(sMusic)) == 0);
    CHECK(i >= 0 && wiiDiscRead(d, i, 19990, buf, 100) == 10 && memcmp(buf, sMusic + 19990, 10) == 0);
    whole = wiiDiscLoad(d, "a/e_mario", 1 << 20, &n);
    CHECK(whole != NULL && n == sizeof(sModel) && memcmp(whole, sModel, n) == 0);
    free(whole);
    whole = wiiDiscLoad(d, "/rel/relF.bin", 1 << 20, &n);
    CHECK(whole != NULL && n == sizeof(sRel) && memcmp(whole, sRel, n) == 0);
    free(whole);
    CHECK(wiiDiscFind(d, "/sound/none.brstm") < 0);
    CHECK(wiiDiscLoad(d, "a/e_mario", 100, &n) == NULL); /* past max */
}

/* ---- WIA / RVZ ---- */

typedef struct Image {
    unsigned char* b;
    size_t len, cap;
} Image;

static size_t imgAdd(Image* im, const void* data, size_t n) {
    const size_t at = (im->len + 3) & ~(size_t)3;
    if (at + n > im->cap) {
        im->cap = (at + n) * 2 + 4096;
        im->b = (unsigned char*)realloc(im->b, im->cap);
    }
    memset(im->b + im->len, 0, at - im->len);
    memcpy(im->b + at, data, n);
    im->len = at + n;
    return at;
}

enum { M_NONE, M_PURGE, M_ZSTD = 5 };

/* rvz: the format; method; chunk; packJunk: group 0 RVZ-packed with a run of padding (RVZ only) */
static void makeImage(const char* path, int rvz, int method, uint32_t chunk, int packJunk, unsigned char* junkOut) {
    Image im = {0};
    unsigned char head[0x48 + 0xDC], part[0x30];
    const uint32_t spc = chunk / 0x8000, first = 0x0F820000u / 0x8000;
    /* two segments, as wit splits them: the first 2 sectors (when the chunk allows), then the rest */
    const uint32_t seg0 = spc <= 2 ? 2 * spc : PART_SECTORS;
    const uint32_t seg1 = PART_SECTORS - (seg0 < PART_SECTORS ? seg0 : PART_SECTORS);
    const uint32_t g0 = (seg0 + spc - 1) / spc, g1 = (seg1 + spc - 1) / spc, groups = g0 + g1;
    const int lists = rvz && chunk < 0x200000u ? 1 : (int)(chunk / 0x200000u);
    unsigned char table[64 * 12];
    uint32_t g;
    memset(head, 0, sizeof(head));
    memcpy(head, rvz ? "RVZ\x01" : "WIA\x01", 4);
    put32(head + 4, 0x01000000);
    put32(head + 8, 0x00090000);
    put32(head + 0x0C, 0xDC);
    imgAdd(&im, head, sizeof(head)); /* (filled in below) */
    for (g = 0; g < groups; g++) {
        const uint32_t segFirst = g < g0 ? g * spc : seg0 + (g - g0) * spc;
        const uint32_t segEnd = g < g0 ? seg0 : PART_SECTORS;
        const uint32_t sectors = segEnd - segFirst < spc ? segEnd - segFirst : spc;
        const size_t len = (size_t)sectors * 0x7C00;
        const unsigned char* data = sPart + (size_t)segFirst * 0x7C00;
        unsigned char* plain = (unsigned char*)calloc(1, len * 2 + 4096);
        size_t n = 0, stored, at;
        uint32_t packed = 0;
        int l;
        for (l = 0; l < lists; l++) {
            n += 2; /* no exceptions */
        }
        if (method != M_ZSTD) {
            n = (n + 3) & ~(size_t)3;
        }
        if (packJunk && g == 0) {
            /* 0x100 bytes as they are, then 0x300 of padding from a seed, then the rest as they are */
            const size_t start = n;
            unsigned char seed[68];
            int k;
            for (k = 0; k < 68; k++) {
                seed[k] = (unsigned char)(k * 37 + 11);
            }
            put32(plain + n, 0x100);
            memcpy(plain + n + 4, data, 0x100);
            n += 4 + 0x100;
            put32(plain + n, 0x80000000u | 0x300);
            memcpy(plain + n + 4, seed, 68);
            n += 4 + 68;
            put32(plain + n, (uint32_t)(len - 0x400));
            memcpy(plain + n + 4, data + 0x400, len - 0x400);
            n += 4 + len - 0x400;
            packed = (uint32_t)(n - start);
        } else if (method == M_PURGE) {
            /* segments: the non-zero 0x400-byte pieces, then a (made-up) hash */
            size_t off;
            for (off = 0; off < len; off += 0x400) {
                size_t k, any = 0;
                for (k = 0; k < 0x400; k++) {
                    any |= data[off + k];
                }
                if (any) {
                    put32(plain + n, (uint32_t)off);
                    put32(plain + n + 4, 0x400);
                    memcpy(plain + n + 8, data + off, 0x400);
                    n += 8 + 0x400;
                }
            }
            memset(plain + n, 0xAB, 20);
            n += 20;
        } else {
            memcpy(plain + n, data, len);
            n += len;
        }
        stored = n;
#ifdef PORT_HAVE_ZSTD
        if (method == M_ZSTD) {
            const size_t cap = ZSTD_compressBound(n);
            unsigned char* z = (unsigned char*)malloc(cap);
            stored = ZSTD_compress(z, cap, plain, n, 3);
            at = imgAdd(&im, z, stored);
            free(z);
        } else
#endif
        {
            at = imgAdd(&im, plain, n);
        }
        put32(table + g * (rvz ? 12 : 8), (uint32_t)(at >> 2));
        put32(table + g * (rvz ? 12 : 8) + 4, (uint32_t)stored | (rvz && method == M_ZSTD ? 0x80000000u : 0));
        if (rvz) {
            put32(table + g * 12 + 8, packed);
        }
        free(plain);
    }
    if (packJunk && junkOut != NULL) {
        /* what the reader must give for the padding: the image read back at those bytes is compared */
        memset(junkOut, 0, 0x300);
    }
    {
        size_t tableAt, tableStored = (size_t)groups * (rvz ? 12 : 8);
#ifdef PORT_HAVE_ZSTD
        if (method == M_ZSTD) {
            unsigned char z[2048];
            tableStored = ZSTD_compress(z, sizeof(z), table, tableStored, 3);
            tableAt = imgAdd(&im, z, tableStored);
        } else
#endif
        {
            tableAt = imgAdd(&im, table, tableStored);
        }
        memset(part, 0, sizeof(part));
        put32(part + 0x10, first);
        put32(part + 0x14, seg0 < PART_SECTORS ? seg0 : PART_SECTORS);
        put32(part + 0x18, 0);
        put32(part + 0x1C, g0);
        put32(part + 0x20, first + seg0);
        put32(part + 0x24, seg1);
        put32(part + 0x28, g0);
        put32(part + 0x2C, g1);
        {
            const size_t partAt = imgAdd(&im, part, sizeof(part));
            unsigned char* disc = im.b + 0x48;
            put32(disc + 0x00, 2);
            put32(disc + 0x04, (uint32_t)method);
            put32(disc + 0x08, 5);
            put32(disc + 0x0C, chunk);
            memcpy(disc + 0x10, "R8PE01", 6);
            disc[0x10 + 7] = 2;
            put32(disc + 0x10 + 0x18, 0x5D1C9EA3u);
            put32(disc + 0x90, 1);
            put32(disc + 0x94, 0x30);
            put64(disc + 0x98, partAt);
            put32(disc + 0xB4, 0);
            put32(disc + 0xC4, groups);
            put64(disc + 0xC8, tableAt);
            put32(disc + 0xD0, (uint32_t)tableStored);
        }
    }
    writeFile(path, im.b, im.len);
    free(im.b);
}

static void testImage(const char* dir, const char* name, int rvz, int method, uint32_t chunk, int packJunk) {
    char path[600];
    int err = -1;
    WiiDisc* d;
    snprintf(path, sizeof(path), "%s/%s", dir, name);
    makeImage(path, rvz, method, chunk, packJunk, NULL);
    d = wiiDiscOpen(path, &err);
    CHECK(d != NULL && err == WII_DISC_OK);
    if (d == NULL) {
        printf("  (%s: %s)\n", name, wiiDiscError(err));
        return;
    }
    CHECK(wiiDiscKind(d) == (rvz ? WII_DISC_RVZ : WII_DISC_WIA) && wiiDiscVersion(d) == 2);
    if (!packJunk) {
        checkFiles(d, name);
    } else {
        /* the boot block is past the padding run's first 0x100 bytes: the FST read back, every file there; the
           padding itself is the generator's (0x100..0x400 of the partition: the boot block's middle) */
        int i = wiiDiscFind(d, "/sound/bgm_field.brstm");
        unsigned char buf[20000];
        CHECK(i >= 0 && wiiDiscRead(d, i, 0, buf, sizeof(sMusic)) == sizeof(sMusic) &&
              memcmp(buf, sMusic, sizeof(sMusic)) == 0);
        printf("  %s: %d files (RVZ-packed group read)\n", name, wiiDiscCount(d));
    }
    wiiDiscClose(d);
}

static void testFolder(const char* dir) {
    char p[600], root[600];
    unsigned char boot[0x440];
    WiiDisc* d;
    int err = -1;
    snprintf(root, sizeof(root), "%s/extracted", dir);
    MKDIR(root);
    snprintf(p, sizeof(p), "%s/DATA", root);
    MKDIR(p);
    snprintf(p, sizeof(p), "%s/DATA/sys", root);
    MKDIR(p);
    snprintf(p, sizeof(p), "%s/DATA/files", root);
    MKDIR(p);
    snprintf(p, sizeof(p), "%s/DATA/files/a", root);
    MKDIR(p);
    snprintf(p, sizeof(p), "%s/DATA/files/rel", root);
    MKDIR(p);
    snprintf(p, sizeof(p), "%s/DATA/files/sound", root);
    MKDIR(p);
    memset(boot, 0, sizeof(boot));
    memcpy(boot, "R8PE01", 6);
    boot[7] = 2;
    snprintf(p, sizeof(p), "%s/DATA/sys/boot.bin", root);
    writeFile(p, boot, sizeof(boot));
    snprintf(p, sizeof(p), "%s/DATA/files/a/e_mario", root);
    writeFile(p, sModel, sizeof(sModel));
    snprintf(p, sizeof(p), "%s/DATA/files/rel/relF.bin", root);
    writeFile(p, sRel, sizeof(sRel));
    snprintf(p, sizeof(p), "%s/DATA/files/sound/bgm_field.brstm", root);
    writeFile(p, sMusic, sizeof(sMusic));
    d = wiiDiscOpen(root, &err); /* the whole extraction */
    CHECK(d != NULL && wiiDiscKind(d) == WII_DISC_FOLDER);
    if (d != NULL) {
        checkFiles(d, "folder (its root)");
        wiiDiscClose(d);
    }
    snprintf(p, sizeof(p), "%s/DATA/files/", root); /* the files folder itself, its sys one up */
    d = wiiDiscOpen(p, &err);
    CHECK(d != NULL);
    if (d != NULL) {
        checkFiles(d, "folder (files)");
        wiiDiscClose(d);
    }
    snprintf(p, sizeof(p), "%s/DATA/sys", root); /* a folder with nothing of a game's */
    CHECK(wiiDiscOpen(p, &err) == NULL && err == WII_DISC_NOT_WII);
}

static void testRefused(const char* dir) {
    char p[600];
    unsigned char head[0x100];
    int err = -1;
    memset(head, 0, sizeof(head));
    /* a plain Wii image: refused by its name without being opened, and by its first bytes under another name */
    snprintf(p, sizeof(p), "%s/missing.iso", dir);
    CHECK(wiiDiscOpen(p, &err) == NULL && err == WII_DISC_ENCRYPTED);
    snprintf(p, sizeof(p), "%s/game.WBFS", dir);
    CHECK(wiiDiscOpen(p, &err) == NULL && err == WII_DISC_ENCRYPTED);
    memcpy(head, "R8PE01", 6);
    put32(head + 0x18, 0x5D1C9EA3u);
    snprintf(p, sizeof(p), "%s/renamed.bin", dir);
    writeFile(p, head, sizeof(head));
    CHECK(wiiDiscOpen(p, &err) == NULL && err == WII_DISC_ENCRYPTED);
    memset(head, 0, sizeof(head));
    memcpy(head, "WBFS", 4);
    writeFile(p, head, sizeof(head));
    CHECK(wiiDiscOpen(p, &err) == NULL && err == WII_DISC_ENCRYPTED);
    memset(head, 0x11, sizeof(head));
    writeFile(p, head, sizeof(head));
    CHECK(wiiDiscOpen(p, &err) == NULL && err == WII_DISC_NOT_WII);
    snprintf(p, sizeof(p), "%s/nothing-here.rvz", dir);
    CHECK(wiiDiscOpen(p, &err) == NULL && err == WII_DISC_UNREADABLE);
    /* a WIA compressed with LZMA: said plainly */
    {
        unsigned char wia[0x48 + 0xDC];
        memset(wia, 0, sizeof(wia));
        memcpy(wia, "WIA\x01", 4);
        put32(wia + 0x0C, 0xDC);
        put32(wia + 0x48, 2);
        put32(wia + 0x48 + 4, 3);
        put32(wia + 0x48 + 0x0C, 0x200000);
        put32(wia + 0x48 + 0x10 + 0x18, 0x5D1C9EA3u);
        snprintf(p, sizeof(p), "%s/lzma.wia", dir);
        writeFile(p, wia, sizeof(wia));
        CHECK(wiiDiscOpen(p, &err) == NULL && err == WII_DISC_COMPRESSION);
    }
}

/* --open PATH: what the reader makes of one folder or image (tools/port/make_spm_test.py's, or a player's own on
   their own machine): its files, and each BRSTM's first second decoded */
static WiiDisc* sOpen;

static size_t discRead(void* user, uint64_t off, void* buf, size_t n) {
    return wiiDiscRead(sOpen, (int)(intptr_t)user, off, buf, n);
}

static int openOne(const char* path) {
    int err = -1, i, shown = 0;
    sOpen = wiiDiscOpen(path, &err);
    if (sOpen == NULL) {
        printf("%s: %s\n", path, wiiDiscError(err));
        return 1;
    }
    printf("%s: kind %d, ID %s v%d, %d files\n", path, wiiDiscKind(sOpen), wiiDiscGameId(sOpen),
           wiiDiscVersion(sOpen), wiiDiscCount(sOpen));
    for (i = 0; i < wiiDiscCount(sOpen); i++) {
        const char* p = wiiDiscPath(sOpen, i);
        const size_t len = strlen(p);
        if (shown++ < 40) {
            printf("  %s (%llu)\n", p, (unsigned long long)wiiDiscSize(sOpen, i));
        }
        if (len > 6 && strcmp(p + len - 6, ".brstm") == 0) {
            BrstmInfo info;
            char why[64];
            short pcm[2 * 4096];
            long long sum = 0;
            int n, k, total = 0, peak = 0;
            Brstm* b = brstmOpen(discRead, (void*)(intptr_t)i, &info, why, sizeof(why));
            if (b == NULL) {
                printf("    BRSTM %s: %s\n", p, why);
                continue;
            }
            while (total < info.rate && (n = brstmRead(b, pcm, 4096)) > 0) {
                for (k = 0; k < n * 2; k++) {
                    sum += pcm[k] < 0 ? -pcm[k] : pcm[k];
                    peak = pcm[k] > peak ? pcm[k] : -pcm[k] > peak ? -pcm[k] : peak;
                }
                total += n;
            }
            printf("    BRSTM %s: codec %d, %d ch, %d Hz, %u frames, loop %d at %u; first %d frames: mean %lld, peak %d\n",
                   p, info.codec, info.channels, info.rate, info.length, info.loops, info.loopStart, total,
                   total > 0 ? sum / (total * 2) : 0, peak);
            brstmClose(b);
        }
    }
    wiiDiscClose(sOpen);
    return 0;
}

int main(int argc, char** argv) {
    char dir[512];
    const char* tmp = getenv("TEMP");
    if (argc > 2 && strcmp(argv[1], "--open") == 0) {
        return openOne(argv[2]);
    }
    if (argc > 1) {
        snprintf(dir, sizeof(dir), "%s", argv[1]);
    } else {
        snprintf(dir, sizeof(dir), "%s/spm_reader_test", tmp != NULL ? tmp : ".");
    }
    MKDIR(dir);
    testLz();
    testBrstm();
    makePartition();
    testFolder(dir);
    testRefused(dir);
    testImage(dir, "none.wia", 0, M_NONE, 0x200000, 0);
    testImage(dir, "purge.wia", 0, M_PURGE, 0x200000, 0);
    testImage(dir, "none.rvz", 1, M_NONE, 0x10000, 0);
    testImage(dir, "packed.rvz", 1, M_NONE, 0x10000, 1);
#ifdef PORT_HAVE_ZSTD
    testImage(dir, "zstd.rvz", 1, M_ZSTD, 0x20000, 0);
    testImage(dir, "zstd-packed.rvz", 1, M_ZSTD, 0x10000, 1);
#else
    printf("  (no Zstandard in this build: zstd.rvz not tried)\n");
#endif
    if (sFails != 0) {
        printf("spm_reader_test: %d failed\n", sFails);
        return 1;
    }
    printf("spm_reader_test: ok\n");
    return 0;
}
