/* The Play as characters' models (port/include/port/luigi.h,
 * docs/LUIGI_ANIMS.md, docs/PLAY_AS.md): at startup, a/c_luigi_pc and
 * a/c_luigi_pc- made from the user's own disc (c_luigi, c_luigi-, a_mario-)
 * and the pack of our own animations and hammer built in
 * (port/assets/luigi/luigi_anims.bin), as disc files the game loads like any
 * other (portModsSetHostFile); likewise Peach's c_peach_pc and c_peach_r_pc
 * and Bowser's c_koopa_pc and c_koopa_r_pc (his back view, made over
 * c_koopa: tools/port/bowser_back.py) from their packs. His back view's own
 * drawings (his shell whole, and its rim to bend round it) are made here from
 * the disc by their recipe (port/assets/luigi/art/recipes/bowser_back.recipe,
 * port/src/common/art_recipe.c) and follow the hammer's in c_koopa_r_pc-.
 * Peach's parasol cards take the hammer drawings' places later
 * (portPlayAsHammerCards). Byte for byte what tools/port/luigi_pack.py's
 * merge() makes (before the cards). On every backend: headless serves the
 * files from port/src/headless/sdk/dvd_pc.c. */
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "port/file_pc.h"
#include "port/anim_check.h"
#include "port/anim_recipe.h"
#include "port/art_recipe.h"
#include "port/luigi.h"
#include "port/superluigi.h"
#include "port/char_pack.h"
#include "port/mods.h"

#include <dolphin/dvd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* (both backends: on headless too, so the tests play the same animations) */
#define LOG(...) (printf(__VA_ARGS__), putchar('\n'), portLogFlushSoon())

extern const unsigned char portLuigiPack[];
extern const unsigned int portLuigiPack_size;
extern const unsigned char portFriendsPack[];
extern const unsigned int portFriendsPack_size;
extern const unsigned char portPeachPack[];
extern const unsigned int portPeachPack_size;
extern const unsigned char portPeachRPack[];
extern const unsigned int portPeachRPack_size;
extern const unsigned char portBowserPack[];
extern const unsigned int portBowserPack_size;
extern const unsigned char portBowserRPack[];
extern const unsigned int portBowserRPack_size;
extern const unsigned char portBowserBackRecipe[];
extern const unsigned int portBowserBackRecipe_size;

/* Bowser's back view's drawings, in the order its cards use them (bowser_back.py ART) */
static const char* const kBowserBackArt[] = {
    "art/models/c_koopa_r_pc/shell.png",
    "art/models/c_koopa_r_pc/rim.png",
};

static uint32_t be32(const uint8_t* p) {
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

static void put32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static uint32_t crc32(const uint8_t* p, size_t n) {
    uint32_t c = 0xFFFFFFFFu;
    size_t i;
    int k;
    for (i = 0; i < n; i++) {
        c ^= p[i];
        for (k = 0; k < 8; k++) {
            c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1)));
        }
    }
    return ~c;
}

static uint8_t* readDisc(const char* path, uint32_t* size) {
    DVDFileInfo info;
    uint8_t* data;
    uint32_t len;
    if (!DVDOpen(path, &info)) {
        return NULL;
    }
    *size = info.length;
    len = (*size + 31) & ~31u;
    data = malloc(len);
    if (data != NULL && DVDReadPrio(&info, data, (s32)len, 0, 2) < 0) {
        free(data);
        data = NULL;
    }
    DVDClose(&info);
    return data;
}

/* a growing output buffer */
typedef struct Out {
    uint8_t* p;
    size_t n, cap;
} Out;

static int grow(Out* o, size_t n) {
    if (o->n + n > o->cap) {
        size_t cap = o->cap ? o->cap : 4096;
        uint8_t* q;
        while (cap < o->n + n) {
            cap *= 2;
        }
        q = realloc(o->p, cap);
        if (q == NULL) {
            return 0;
        }
        o->p = q;
        o->cap = cap;
    }
    return 1;
}

static int put(Out* o, const void* src, size_t n) {
    if (!grow(o, n)) {
        return 0;
    }
    if (src != NULL) {
        memcpy(o->p + o->n, src, n);
    } else {
        memset(o->p + o->n, 0, n);
    }
    o->n += n;
    return 1;
}

static int align(Out* o, size_t a) {
    return put(o, NULL, (a - o->n % a) % a);
}

/* the model's tables: record size and header count word (ttyd_anim.TABLES) */
static const struct {
    uint32_t size, count;
} kTables[24] = {
    {0xA8, 0}, {8, 1}, {12, 2}, {4, 3}, {12, 4}, {4, 5}, {4, 6}, {4, 7},
    {4, 8}, {4, 9}, {4, 10}, {4, 11}, {4, 12}, {4, 13}, {4, 14}, {4, 15},
    {8, 16}, {0x18, 17}, {8, 18}, {0x40, 19}, {0x6C, 20}, {1, 21}, {4, 22}, {0x58, 23},
};
#define GROUP_TABLE 23
#define COUNT_ANIMS 24
#define HEADER_SIZE 0x1B0

/* the disc's model plus the pack: ours, named `name` (luigi_pack.merge) */
static int mergeModel(const uint8_t* lu, uint32_t luSize, const uint8_t* pk, const char* name, Out* o) {
    uint32_t counts[25], ptrs[25];
    uint32_t i, j, nAnim, nPack, nOut, tableAt;
    const uint8_t* names[256];
    const uint8_t* blobs[256];
    uint32_t sizes[256];
    for (i = 0; i < 25; i++) {
        counts[i] = be32(lu + 0xE8 + 4 * i);
        ptrs[i] = be32(lu + 0x14C + 4 * i);
    }
    if (!put(o, lu, HEADER_SIZE)) {
        return 0;
    }
    for (i = 0; i < 24; i++) {
        uint32_t sz = kTables[i].size, n = counts[kTables[i].count];
        uint32_t addOff = be32(pk + 0x10 + 8 * i), addN = be32(pk + 0x10 + 8 * i + 4);
        if (ptrs[i] + (uint64_t)n * sz > luSize) {
            return 0;
        }
        if (!align(o, 4)) {
            return 0;
        }
        ptrs[i] = (uint32_t)o->n;
        if (i == GROUP_TABLE) {
            /* the hammer's group before the root, the root keeping the last
             * index */
            if (n == 0 || !put(o, lu + be32(lu + 0x14C + 4 * i), (size_t)(n - 1) * sz) ||
                !put(o, pk + addOff, (size_t)addN * sz) || !put(o, lu + be32(lu + 0x14C + 4 * i) + (n - 1) * sz, sz)) {
                return 0;
            }
        } else if (!put(o, lu + be32(lu + 0x14C + 4 * i), (size_t)n * sz) || !put(o, pk + addOff, (size_t)addN * sz)) {
            return 0;
        }
        counts[kTables[i].count] = n + addN;
    }
    /* the pack's fields: groups' (the front glove's child: the hammer), or in
     * the top byte another table plus 1 (a back view's node values) */
    {
        uint32_t np = be32(pk + 0xD0), po = be32(pk + 0xD4), k;
        for (k = 0; k < np; k++) {
            uint32_t g = be32(pk + po + 12 * k), off = be32(pk + po + 12 * k + 4);
            uint32_t t = g >> 24 == 0 ? GROUP_TABLE : (g >> 24) - 1, r = g & 0xFFFFFF;
            if (t >= 24 || r >= counts[kTables[t].count] || off + 4 > kTables[t].size) {
                return 0;
            }
            memcpy(o->p + ptrs[t] + r * kTables[t].size + off, pk + po + 12 * k + 8, 4);
        }
    }
    /* animations: c_luigi's, one of the pack's replacing one of the same name, the rest after */
    nAnim = counts[COUNT_ANIMS];
    nPack = be32(pk + 0xE0);
    if (nAnim + nPack > 256) {
        return 0;
    }
    for (i = 0; i < nAnim; i++) {
        const uint8_t* e = lu + be32(lu + 0x14C + 4 * 24) + 0x40 * i;
        names[i] = e;
        blobs[i] = lu + be32(e + 0x3C);
        sizes[i] = be32(blobs[i]);
    }
    nOut = nAnim;
    for (j = 0; j < nPack; j++) {
        const uint8_t* e = pk + be32(pk + 0xE4) + 0x48 * j;
        for (i = 0; i < nOut; i++) {
            if (strncmp((const char*)names[i], (const char*)e, 60) == 0) {
                break;
            }
        }
        names[i] = e;
        blobs[i] = pk + be32(e + 60);
        sizes[i] = be32(e + 64);
        if (i == nOut) {
            nOut++;
        }
    }
    if (!align(o, 4)) {
        return 0;
    }
    ptrs[24] = (uint32_t)o->n;
    counts[COUNT_ANIMS] = nOut;
    tableAt = (uint32_t)o->n;
    if (!put(o, NULL, 0x40 * (size_t)nOut) || !align(o, 4)) {
        return 0;
    }
    put32(o->p, (uint32_t)o->n); /* the model's size: up to the first animation */
    for (i = 0; i < nOut; i++) {
        uint8_t* rec;
        size_t len;
        uint32_t k;
        if (!align(o, 4)) {
            return 0;
        }
        rec = o->p + tableAt + 0x40 * i;
        len = strnlen((const char*)names[i], 59);
        memcpy(rec, names[i], len);
        /* two entries pointing at one animation (a pack's W_1 and W_2): one copy, as the disc's own models share
           animations (filemgr relocates a shared one once, the decoder decodes it once) */
        for (k = 0; k < i && !(blobs[k] == blobs[i] && sizes[k] == sizes[i]); k++) {
        }
        if (k < i) {
            memcpy(rec + 0x3C, o->p + tableAt + 0x40 * k + 0x3C, 4);
            continue;
        }
        put32(rec + 0x3C, (uint32_t)o->n);
        if (!put(o, blobs[i], sizes[i])) {
            return 0;
        }
    }
    for (i = 0; i < 25; i++) {
        put32(o->p + 0xE8 + 4 * i, counts[i]);
        put32(o->p + 0x14C + 4 * i, ptrs[i]);
    }
    memset(o->p + 0x4, 0, 128);
    memcpy(o->p + 0x4, name, strnlen(name, 63));
    memcpy(o->p + 0x44, name, strnlen(name, 63));
    return align(o, 32);
}

static uint32_t texSize(uint32_t w, uint32_t h, uint32_t fmt) {
    uint32_t bw, bh, bpp;
    switch (fmt) {
        case 0:
        case 14: bw = 8, bh = 8, bpp = 4; break;
        case 1:
        case 2: bw = 8, bh = 4, bpp = 8; break;
        case 3:
        case 4:
        case 5: bw = 4, bh = 4, bpp = 16; break;
        case 6: bw = 4, bh = 4, bpp = 32; break;
        default: return 0;
    }
    return ((w + bw - 1) / bw) * ((h + bh - 1) / bh) * bw * bh * bpp / 8;
}

/* a texture of a TPL: its header and data */
static int tplEntry(const uint8_t* t, uint32_t size, uint32_t i, const uint8_t** hdr, const uint8_t** data,
                    uint32_t* len) {
    uint32_t n = be32(t + 4), tab = be32(t + 8), th, off;
    if (be32(t) != 0x0020AF30u || i >= n || tab + 8 * (i + 1) > size) {
        return 0;
    }
    th = be32(t + tab + 8 * i);
    if (be32(t + tab + 8 * i + 4) != 0 || th + 0x24 > size) {
        return 0; /* (no palettes in these) */
    }
    *hdr = t + th;
    off = be32(t + th + 8);
    *len = texSize((uint32_t)(t[th + 2] << 8 | t[th + 3]), (uint32_t)(t[th] << 8 | t[th + 1]), be32(t + th + 4));
    if (*len == 0 || off + *len > size) {
        return 0;
    }
    *data = t + off;
    return 1;
}

/* an image's texels as RGBA8 (format 6) in 4x4 blocks, each its 16 texels' alpha and red, then their
 * green and blue (luigi_pack.rgba8): texSize(w, h, 6) bytes at data */
static void rgba8Data(const PortArtImage* im, uint8_t* data) {
    int bx, by, i;
    uint8_t* p = data;
    for (by = 0; by < im->h; by += 4) {
        for (bx = 0; bx < im->w; bx += 4) {
            for (i = 0; i < 16; i++) {
                int x = bx + i % 4, y = by + i / 4;
                const uint8_t* t = x < im->w && y < im->h ? im->px + ((size_t)y * im->w + x) * 4 : NULL;
                p[2 * i] = t ? t[3] : 0;
                p[2 * i + 1] = t ? t[0] : 0;
                p[32 + 2 * i] = t ? t[1] : 0;
                p[33 + 2 * i] = t ? t[2] : 0;
            }
            p += 64;
        }
    }
}

/* a recipe's image as a TPL texture: its header (RGBA8, linear filters) and its texels */
static void rgba8(const PortArtImage* im, uint8_t* hdr, uint8_t* data) {
    memset(hdr, 0, 0x24);
    hdr[0] = (uint8_t)(im->h >> 8), hdr[1] = (uint8_t)im->h;
    hdr[2] = (uint8_t)(im->w >> 8), hdr[3] = (uint8_t)im->w;
    put32(hdr + 4, 6);
    put32(hdr + 0x14, 1); /* min and mag filter linear, as the disc's */
    put32(hdr + 0x18, 1);
    rgba8Data(im, data);
}

/* c_luigi-'s textures, then a_mario-'s hammer drawings (luigi_pack.merge_tpl), then `art`; with cards
 * (ncards of them, Peach's parasol), the hammer drawings' places hold those instead, as RGBA8 with the
 * drawings' own sampler settings */
static int mergeTpl(const uint8_t* a, uint32_t aSize, const uint8_t* b, uint32_t bSize, const uint8_t* pk,
                    const PortArtImage* cards, int ncards, const PortArtImage* art, uint32_t nArt, Out* o) {
    uint32_t na = be32(a + 4), nb = be32(pk + 0xD8), toff = be32(pk + 0xDC), n = na + nb + nArt, i;
    uint8_t head[12];
    if (!put(o, NULL, 0xC + 8 * (size_t)n + 0x24 * (size_t)n) || !align(o, 32)) {
        return 0;
    }
    put32(head, 0x0020AF30u);
    put32(head + 4, n);
    put32(head + 8, 0xC);
    memcpy(o->p, head, 12);
    for (i = 0; i < n; i++) {
        const uint8_t *hdr, *data;
        uint32_t len, hoff = 0xC + 8 * n + 0x24 * i;
        put32(o->p + 0xC + 8 * i, hoff);
        put32(o->p + 0xC + 8 * i + 4, 0);
        if (i >= na + nb) { /* a recipe's drawing */
            const PortArtImage* im = &art[i - na - nb];
            len = texSize((uint32_t)im->w, (uint32_t)im->h, 6);
            if (!align(o, 32) || !put(o, NULL, len)) {
                return 0;
            }
            rgba8(im, o->p + hoff, o->p + o->n - len);
            put32(o->p + hoff + 8, (uint32_t)(o->n - len));
            continue;
        }
        if (!(i < na ? tplEntry(a, aSize, i, &hdr, &data, &len)
                     : tplEntry(b, bSize, be32(pk + toff + 4 * (i - na)), &hdr, &data, &len))) {
            return 0;
        }
        memcpy(o->p + hoff, hdr, 0x24);
        if (!align(o, 32)) {
            return 0;
        }
        put32(o->p + hoff + 8, (uint32_t)o->n);
        if (i >= na && (int)(i - na) < ncards && cards[i - na].px != NULL) {
            const PortArtImage* c = &cards[i - na];
            o->p[hoff] = (uint8_t)(c->h >> 8);
            o->p[hoff + 1] = (uint8_t)c->h;
            o->p[hoff + 2] = (uint8_t)(c->w >> 8);
            o->p[hoff + 3] = (uint8_t)c->w;
            put32(o->p + hoff + 4, 6); /* GX_TF_RGBA8 */
            o->p[hoff + 0x21] = 0; /* (one level) */
            o->p[hoff + 0x22] = 0;
            len = texSize((uint32_t)c->w, (uint32_t)c->h, 6);
            if (!put(o, NULL, len)) {
                return 0;
            }
            rgba8Data(c, o->p + o->n - len);
        } else if (!put(o, data, len)) {
            return 0;
        }
    }
    return align(o, 32);
}

static void dump(const char* path, const Out* o) {
    FILE* f = portFopen(path, "wb");
    if (f != NULL) {
        fwrite(o->p, 1, o->n, f);
        fclose(f);
    }
}

/* each pack: the disc's model it fits, ours, whose it is (back: her back-facing one), and the
 * drawings of its own a recipe makes (the recipe's text, their paths) */
#define MAX_ART 8
static const struct {
    const char *base, *name;
    const unsigned char* pack;
    const unsigned int* size;
    int chr, back;
    const unsigned char* recipe;
    const unsigned int* recipeSize;
    const char* const* art;
    uint32_t nArt;
} kPacks[] = {
    {"c_luigi", "c_luigi_pc", portLuigiPack, &portLuigiPack_size, PORT_PLAY_AS_LUIGI, 0, NULL, NULL, NULL, 0},
    {"c_peach", "c_peach_pc", portPeachPack, &portPeachPack_size, PORT_PLAY_AS_PEACH, 0, NULL, NULL, NULL, 0},
    {"c_peach_r", "c_peach_r_pc", portPeachRPack, &portPeachRPack_size, PORT_PLAY_AS_PEACH, 1, NULL, NULL, NULL, 0},
    {"c_koopa", "c_koopa_pc", portBowserPack, &portBowserPack_size, PORT_PLAY_AS_BOWSER, 0, NULL, NULL, NULL, 0},
    {"c_koopa", "c_koopa_r_pc", portBowserRPack, &portBowserRPack_size, PORT_PLAY_AS_BOWSER, 1,
     portBowserBackRecipe, &portBowserBackRecipe_size, kBowserBackArt,
     sizeof(kBowserBackArt) / sizeof(kBowserBackArt[0])},
};

/* an animation of the pack's (ours, so checked strictly: anim_check.h) */
static int packAnim(const char* name, void* user) {
    const uint8_t* pk = user;
    uint32_t j, n = be32(pk + 0xE0);
    for (j = 0; j < n; j++) {
        if (strncmp((const char*)pk + be32(pk + 0xE4) + 0x48 * j, name, 60) == 0) {
            return 1;
        }
    }
    return 0;
}

/* the model made: every table and animation inside it (anim_check.h); logged if not */
static int modelChecked(size_t k, const Out* model) {
    char why[160];
    if (portAnimCheckModel(model->p, (uint32_t)model->n, packAnim, (void*)kPacks[k].pack, why, sizeof(why))) {
        return 1;
    }
    LOG("play as: %s fails its check (%s)", kPacks[k].name, why);
    return 0;
}

static uint8_t* readArt(void* user, const char* path, uint32_t* size) {
    (void)user;
    return readDisc(path, size);
}

/* pack k's recipe drawings made from the disc into art[]: 1, or 0 (logged) if one can't be */
static int makeArt(size_t k, PortArtImage* art) {
    char* text;
    PortArtDisc* disc;
    uint32_t i;
    int ok = 1;
    if (kPacks[k].nArt == 0) {
        return 1;
    }
    if (kPacks[k].nArt > MAX_ART) {
        return 0;
    }
    text = malloc(*kPacks[k].recipeSize + 1);
    disc = portArtDiscOpen(readArt, NULL, NULL);
    if (text == NULL || disc == NULL) {
        free(text);
        portArtDiscClose(disc);
        return 0;
    }
    memcpy(text, kPacks[k].recipe, *kPacks[k].recipeSize);
    text[*kPacks[k].recipeSize] = 0;
    for (i = 0; i < kPacks[k].nArt && ok; i++) {
        char err[256];
        if (portArtMake(text, kPacks[k].art[i], disc, &art[i], err, sizeof(err)) != 1) {
            LOG("play as: %s can't be made from this disc (%s)", kPacks[k].art[i], err);
            art[i].px = NULL;
            ok = 0;
        }
    }
    free(text);
    portArtDiscClose(disc);
    return ok;
}

/* ---- textures made at startup from the disc's (luigi_pack.apply_tx: the
 * LUTX recipe; integers only, so the same bytes as the Python) ---- */

static void expand565(uint32_t v, int c[3]) {
    int r = (int)(v >> 11) & 31, g = (int)(v >> 5) & 63, b = (int)v & 31;
    c[0] = (r << 3) | (r >> 2);
    c[1] = (g << 2) | (g >> 4);
    c[2] = (b << 3) | (b >> 2);
}

/* CMPR to RGBA (alpha 0 or 255) */
static void cmprDecode(const uint8_t* d, uint32_t w, uint32_t h, uint8_t* px) {
    uint32_t bx, by, sub, j, off = 0;
    memset(px, 0, (size_t)w * h * 4);
    for (by = 0; by < h; by += 8) {
        for (bx = 0; bx < w; bx += 8) {
            for (sub = 0; sub < 4; sub++) {
                uint32_t sx = bx + (sub & 1) * 4, sy = by + (sub >> 1) * 4;
                uint32_t c0 = (uint32_t)(d[off] << 8 | d[off + 1]), c1 = (uint32_t)(d[off + 2] << 8 | d[off + 3]);
                uint32_t bits = be32(d + off + 4);
                int p[4][4], a[3], b[3], k;
                off += 8;
                expand565(c0, a);
                expand565(c1, b);
                for (k = 0; k < 3; k++) {
                    p[0][k] = a[k];
                    p[1][k] = b[k];
                    if (c0 > c1) {
                        p[2][k] = (2 * a[k] + b[k]) / 3;
                        p[3][k] = (a[k] + 2 * b[k]) / 3;
                    } else {
                        p[2][k] = (a[k] + b[k]) / 2;
                        p[3][k] = 0;
                    }
                }
                p[0][3] = p[1][3] = p[2][3] = 255;
                p[3][3] = c0 > c1 ? 255 : 0;
                for (j = 0; j < 16; j++) {
                    uint32_t x = sx + (j & 3), y = sy + (j >> 2), sel = (bits >> (30 - 2 * j)) & 3;
                    if (x < w && y < h) {
                        uint8_t* q = px + 4 * ((size_t)y * w + x);
                        for (k = 0; k < 4; k++) {
                            q[k] = (uint8_t)p[sel][k];
                        }
                    }
                }
            }
        }
    }
}

static uint32_t to565(const int* c) {
    return (uint32_t)(((c[0] >> 3) << 11) | ((c[1] >> 2) << 5) | (c[2] >> 3));
}

/* RGBA to CMPR, as luigi_pack.cmpr_encode */
static void cmprEncode(const uint8_t* px, uint32_t w, uint32_t h, uint8_t* d) {
    uint32_t bx, by, sub, j, off = 0;
    for (by = 0; by < h; by += 8) {
        for (bx = 0; bx < w; bx += 8) {
            for (sub = 0; sub < 4; sub++) {
                uint32_t sx = bx + (sub & 1) * 4, sy = by + (sub >> 1) * 4, c0, c1, bits = 0;
                int blk[16][4], nOpaque = 0, lo = -1, hi = -1, k, np, pal[4][3], ea[3], eb[3];
                long loL = 0, hiL = 0;
                for (j = 0; j < 16; j++) {
                    uint32_t x = sx + (j & 3), y = sy + (j >> 2);
                    for (k = 0; k < 4; k++) {
                        blk[j][k] = (x < w && y < h) ? px[4 * ((size_t)y * w + x) + k] : 0;
                    }
                    if (blk[j][3] >= 128) {
                        long L = 299L * blk[j][0] + 587L * blk[j][1] + 114L * blk[j][2];
                        if (lo < 0 || L < loL) {
                            lo = (int)j;
                            loL = L;
                        }
                        if (hi < 0 || L > hiL) {
                            hi = (int)j;
                            hiL = L;
                        }
                        nOpaque++;
                    }
                }
                if (nOpaque == 0) {
                    memset(d + off, 0, 4);
                    put32(d + off + 4, 0xFFFFFFFFu);
                    off += 8;
                    continue;
                }
                c0 = to565(blk[hi]);
                c1 = to565(blk[lo]);
                if (nOpaque < 16) {
                    if (c0 > c1) {
                        uint32_t t = c0;
                        c0 = c1;
                        c1 = t;
                    }
                    np = 3;
                } else {
                    if (c0 == c1) {
                        d[off] = (uint8_t)(c0 >> 8);
                        d[off + 1] = (uint8_t)c0;
                        d[off + 2] = (uint8_t)(c1 >> 8);
                        d[off + 3] = (uint8_t)c1;
                        put32(d + off + 4, 0);
                        off += 8;
                        continue;
                    }
                    if (c0 < c1) {
                        uint32_t t = c0;
                        c0 = c1;
                        c1 = t;
                    }
                    np = 4;
                }
                expand565(c0, ea);
                expand565(c1, eb);
                for (k = 0; k < 3; k++) {
                    pal[0][k] = ea[k];
                    pal[1][k] = eb[k];
                    if (np == 3) {
                        pal[2][k] = (ea[k] + eb[k]) / 2;
                    } else {
                        pal[2][k] = (2 * ea[k] + eb[k]) / 3;
                        pal[3][k] = (ea[k] + 2 * eb[k]) / 3;
                    }
                }
                for (j = 0; j < 16; j++) {
                    int sel = 0;
                    if (np == 3 && blk[j][3] < 128) {
                        sel = 3;
                    } else {
                        long best = -1;
                        for (k = 0; k < np; k++) {
                            long dr = pal[k][0] - blk[j][0], dg = pal[k][1] - blk[j][1], db = pal[k][2] - blk[j][2];
                            long dd = dr * dr + dg * dg + db * db;
                            if (best < 0 || dd < best) {
                                best = dd;
                                sel = k;
                            }
                        }
                    }
                    bits |= (uint32_t)sel << (30 - 2 * j);
                }
                d[off] = (uint8_t)(c0 >> 8);
                d[off + 1] = (uint8_t)c0;
                d[off + 2] = (uint8_t)(c1 >> 8);
                d[off + 3] = (uint8_t)c1;
                put32(d + off + 4, bits);
                off += 8;
            }
        }
    }
}

/* the drawing burnt black (luigi_pack.soot): soot from each texel's
 * brightness, ember spots (x, y, radius) glowing on it */
static void sootPixels(uint8_t* px, uint32_t w, uint32_t h, const uint8_t* spots, uint32_t nSpots) {
    static const int ember[2][3] = {{255, 140, 40}, {255, 214, 120}};
    uint32_t x, y, s;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            uint8_t* q = px + 4 * ((size_t)y * w + x);
            int c[3], k, so;
            if (q[3] < 128) {
                continue;
            }
            so = 16 + (299 * q[0] + 587 * q[1] + 114 * q[2]) / 1000 * 28 / 100;
            c[0] = so + 8;
            c[1] = so + 3;
            c[2] = so;
            for (s = 0; s < nSpots; s++) {
                int sx = (int)be32(spots + 12 * s), sy = (int)be32(spots + 12 * s + 4), r = (int)be32(spots + 12 * s + 8);
                int dx = (int)x - sx, dy = (int)y - sy, d2 = dx * dx + dy * dy;
                if (d2 < r * r) {
                    int t = 255 - d2 * 255 / (r * r);
                    const int* tg = ember[t > 190 ? 1 : 0];
                    for (k = 0; k < 3; k++) {
                        int diff = (tg[k] - c[k]) * t;
                        /* Python's // floors; C's / truncates: the same for these (non-negative) */
                        c[k] += diff >= 0 ? diff / 255 : -((-diff + 254) / 255);
                    }
                }
            }
            q[0] = (uint8_t)c[0];
            q[1] = (uint8_t)c[1];
            q[2] = (uint8_t)c[2];
            q[3] = 255;
        }
    }
}

/* a disc TPL and a LUTX recipe: the TPL with the recipe's textures after its own */
static int applyTx(const uint8_t* base, uint32_t baseSize, const uint8_t* tx, uint32_t txSize, Out* o) {
    uint32_t na, nOps, n, i, at = 20;
    const uint8_t* hdrs[64];
    const uint8_t* datas[64];
    uint8_t* made[64];
    uint32_t lens[64];
    uint8_t madeHdr[64][0x24];
    int ok = 1;
    if (txSize < 20 || be32(base) != 0x0020AF30u || baseSize != be32(tx + 8) || crc32(base, baseSize) != be32(tx + 12)) {
        return 0;
    }
    na = be32(base + 4);
    nOps = be32(tx + 16);
    n = na + nOps;
    if (n > 64) {
        return 0;
    }
    memset(made, 0, sizeof(made));
    for (i = 0; i < na; i++) {
        if (!tplEntry(base, baseSize, i, &hdrs[i], &datas[i], &lens[i])) {
            return 0;
        }
    }
    for (i = na; i < n && ok; i++) {
        uint32_t kind, len;
        const uint8_t* p;
        if (at + 8 > txSize) {
            ok = 0;
            break;
        }
        kind = be32(tx + at);
        len = be32(tx + at + 4);
        p = tx + at + 8;
        if (at + 8 + len > txSize) {
            ok = 0;
            break;
        }
        at += 8 + len + ((4 - len % 4) % 4);
        memset(madeHdr[i], 0, 0x24);
        if (kind == 1 && len >= 8) { /* soot */
            uint32_t src = be32(p), nSpots = be32(p + 4), w, h;
            uint8_t* px;
            if (src >= na || 8 + 12 * nSpots > len || be32(hdrs[src] + 4) != 14) {
                ok = 0;
                break;
            }
            h = (uint32_t)(hdrs[src][0] << 8 | hdrs[src][1]);
            w = (uint32_t)(hdrs[src][2] << 8 | hdrs[src][3]);
            px = malloc((size_t)w * h * 4);
            made[i] = malloc(lens[src]);
            if (px == NULL || made[i] == NULL) {
                free(px);
                ok = 0;
                break;
            }
            cmprDecode(datas[src], w, h, px);
            sootPixels(px, w, h, p + 8, nSpots);
            cmprEncode(px, w, h, made[i]);
            free(px);
            memcpy(madeHdr[i], hdrs[src], 0x24);
            hdrs[i] = madeHdr[i];
            datas[i] = made[i];
            lens[i] = lens[src];
        } else if (kind == 2 && len >= 8) { /* a texture of our own */
            uint32_t h = (uint32_t)(p[0] << 8 | p[1]), w = (uint32_t)(p[2] << 8 | p[3]), fmt = be32(p + 4);
            uint32_t size = texSize(w, h, fmt);
            if (size == 0 || 8 + size > len) {
                ok = 0;
                break;
            }
            memcpy(madeHdr[i], p, 8);
            put32(madeHdr[i] + 0x14, 1); /* min and mag filter: linear, as the disc's */
            put32(madeHdr[i] + 0x18, 1);
            hdrs[i] = madeHdr[i];
            datas[i] = p + 8;
            lens[i] = size;
        } else {
            ok = 0;
        }
    }
    if (ok) {
        uint8_t head[12];
        ok = put(o, NULL, 0xC + 8 * (size_t)n + 0x24 * (size_t)n) && align(o, 32);
        put32(head, 0x0020AF30u);
        put32(head + 4, n);
        put32(head + 8, 0xC);
        if (ok) {
            memcpy(o->p, head, 12);
        }
        for (i = 0; i < n && ok; i++) {
            uint32_t hoff = 0xC + 8 * n + 0x24 * i;
            put32(o->p + 0xC + 8 * i, hoff);
            put32(o->p + 0xC + 8 * i + 4, 0);
            memcpy(o->p + hoff, hdrs[i], 0x24);
            ok = align(o, 32);
            if (ok) {
                put32(o->p + hoff + 8, (uint32_t)o->n);
                ok = put(o, datas[i], lens[i]);
            }
        }
        ok = ok && align(o, 32);
    }
    for (i = 0; i < 64; i++) {
        free(made[i]);
    }
    return ok;
}

/* Luigi's partners' models (port/assets/luigi/friend_anims.bin): merge each LUPK into the disc's c_lp_*. Only once
 * the setting is on (portLuigiFriendsModels, superluigi.h): until then Rogueport's own Luigi's-partner NPCs keep the
 * disc's models as they are. At startup each disc file is only checked against the one its animations fit (size and
 * CRC): a release whose files differ has no Luigi's partners (portLuigiFriendsFit 0, the setting greyed) rather than
 * friends with no animations. */
/* The disc files the friends' packs and recipes fit, per release (the spec's sec. 2.2): {file, size, CRC32, the
 * releases it was measured on}. All three TTYD discs (US G8ME01, JP G8MJ01, EU G8MP01) hold byte-identical copies
 * today, so one pack delta serves them all. The pack entry's own (size, crc) stays what decides the fit; this table
 * is where a release that ever differs gets its own row (and its own pack delta), and it names the release a disc
 * matched in the log ("luigi: c_lp_met fits (US/JP/EU)"). */
enum { REL_US = 1, REL_JP = 2, REL_EU = 4, REL_ALL = 7 };
static const struct {
    const char* file;
    uint32_t size, crc;
    int releases;
} kFitTable[] = {
    {"c_lp_gesso", 3948, 0xe4861136u, REL_ALL},   {"c_lp_gesso-", 18560, 0xfa06db48u, REL_ALL},
    {"c_lp_bom", 6396, 0x1ff2f6c3u, REL_ALL},     {"c_lp_met", 8952, 0x8cd0692fu, REL_ALL},
    {"c_lp_pansy", 7872, 0x973ca436u, REL_ALL},   {"c_lp_moa", 9344, 0xdbd5fe83u, REL_ALL},
    {"c_lp_hannya", 15388, 0x2e2d5d55u, REL_ALL}, {"c_lp_hannya-", 63360, 0xc29949d4u, REL_ALL},
    {"c_hannya", 21832, 0xc24b3fe9u, REL_ALL},    {"c_hannya-", 19712, 0x4c31209du, REL_ALL},
    {"c_luigi", 49096, 0x08191bbau, REL_ALL},     {"c_luigi-", 42464, 0xd6c48068u, REL_ALL},
};

/* this build's release, for the log */
static const char* thisRelease(void) {
    if (strcmp(PORT_GAME_ID, "G8MJ01") == 0) {
        return "JP";
    }
    if (strcmp(PORT_GAME_ID, "G8MP01") == 0) {
        return "EU";
    }
    return "US";
}

/* which releases a disc file (size, crc) was measured on: "US/JP/EU", or NULL if it isn't in the table */
static const char* fitReleases(const char* file, uint32_t size, uint32_t crc) {
    size_t i;
    for (i = 0; i < sizeof(kFitTable) / sizeof(kFitTable[0]); i++) {
        if (strcmp(kFitTable[i].file, file) == 0 && kFitTable[i].size == size && kFitTable[i].crc == crc) {
            switch (kFitTable[i].releases) {
                case REL_ALL: return "US/JP/EU";
                case REL_US: return "US";
                case REL_JP: return "JP";
                case REL_EU: return "EU";
                default: return "some releases";
            }
        }
    }
    return NULL;
}

static int sFriendsFit = -1; /* -1 not checked, 0 a file differs (or none packed), 1 every file fits */
static int sFriendsMerged;
static int sDiscReady; /* portLuigiModelInit has run: the disc can be read */

static int friendsPass(int apply) {
    const uint8_t* fr = portFriendsPack;
    uint32_t n, i;
    int fit = 1, entries = 0;
    if (portFriendsPack_size < 12 || memcmp(fr, "LUFR", 4) != 0 || getenv("TTYD_FRIENDS_DISC") != NULL) {
        return 0;
    }
    n = be32(fr + 8);
    for (i = 0; i < n && 12 + 0x28 * (i + 1) <= portFriendsPack_size; i++) {
        const uint8_t* e = fr + 12 + 0x28 * i;
        uint32_t off = be32(e + 32), size = be32(e + 36), baseSize = 0;
        char name[33], path[48];
        uint8_t* base;
        Out model = {0};
        memcpy(name, e, 32);
        name[32] = 0;
        if (off + (uint64_t)size > portFriendsPack_size) {
            fit = 0;
            continue;
        }
        if (size >= 20 && memcmp(fr + off, "LUTX", 4) == 0) {
            /* a texture recipe (Blooey's soot, SOOT_*): the disc's TPL with textures made from it after its own,
               which his merged model draws with; a TPL that isn't the one the recipe was made from doesn't fit */
            snprintf(path, sizeof(path), "a/%s", name);
            base = readDisc(path, &baseSize);
            if (base == NULL || baseSize != be32(fr + off + 8) || crc32(base, baseSize) != be32(fr + off + 12)) {
                LOG("luigi: %s isn't the texture file its recipe fits (this release's differs): no Luigi's partners",
                    name);
                fit = 0;
            } else if (!apply) {
                const char* rel = fitReleases(name, baseSize, crc32(base, baseSize));
                LOG("luigi: %s fits (%s), release %s", name, rel != NULL ? rel : "not in the fit table", thisRelease());
                entries++;
            } else {
                if (!applyTx(base, baseSize, fr + off, size, &model)) {
                    LOG("luigi: couldn't make %s's textures", name);
                    fit = 0;
                } else {
                    snprintf(path, sizeof(path), "/a/%s", name);
                    portModsSetHostFile(path, model.p, model.n);
                    LOG("luigi: %s's textures made (%u bytes)", name, (unsigned)model.n);
                }
            }
            free(model.p);
            free(base);
            continue;
        }
        if (size < 0xE8 || memcmp(fr + off, "LUPK", 4) != 0) {
            /* (not an animation pack: a new model's own file, the Super Luigi rooms' (c_lp_statue, our own work: its model and TPL share no 1 KB run with any disc a/ file,
               checked on the US disc 12-08): nothing here
               uses them, and they don't decide the fit) */
            continue;
        }
        snprintf(path, sizeof(path), "a/%s", name);
        base = readDisc(path, &baseSize);
        if (base == NULL || baseSize != be32(fr + off + 8) || crc32(base, baseSize) != be32(fr + off + 12)) {
            LOG("luigi: %s isn't the model its animations fit (this release's differs): no Luigi's partners", name);
            fit = 0;
        } else if (!apply) {
            const char* rel = fitReleases(name, baseSize, crc32(base, baseSize));
            LOG("luigi: %s fits (%s), release %s", name, rel != NULL ? rel : "not in the fit table", thisRelease());
            entries++;
        } else if (!mergeModel(base, baseSize, fr + off, name, &model)) {
            LOG("luigi: couldn't add %s's animations", name);
            fit = 0;
        } else {
            snprintf(path, sizeof(path), "/a/%s", name);
            portModsSetHostFile(path, model.p, model.n);
            LOG("luigi: %s's animations added (%u bytes)", name, (unsigned)model.n);
        }
        free(model.p);
        free(base);
    }
    if (!apply) {
        LOG("luigi: fit %s: %s (%d entries)", thisRelease(), fit && n > 0 ? "every entry fits" : "an entry does not fit",
            entries);
    }
    return fit && n > 0;
}

/* a friend's group grown at draw time: none now (Screamy's O_2 eye grow was a scale of the drawn part, retired:
   his O_2 is an authored clip in the friends' pack, the eyes reshaped by their own corners) */
int portLuigiGroupScale(const void* poseData, const void* posNow, int animId, int groupId, float* scale,
                        float pivot[3]) {
    (void)poseData, (void)posNow, (void)animId, (void)groupId, (void)scale, (void)pivot;
    return 0;
}

int portLuigiFriendsFit(void) {
    if (!sDiscReady) {
        return 1; /* (the launcher, before a disc: not known yet, nothing greyed) */
    }
    if (sFriendsFit < 0) {
        sFriendsFit = friendsPass(0);
        LOG("luigi: Luigi's partners' models %s", sFriendsFit ? "fit this disc" : "don't fit this disc (setting greyed)");
    }
    return sFriendsFit;
}

void portLuigiFriendsModels(void) {
    if (sFriendsMerged || !portLuigiFriendsFit()) {
        return;
    }
    sFriendsMerged = 1;
    if (!friendsPass(1)) {
        sFriendsFit = 0;
    }
    portModsHostFilesApply(); /* (handed over after startup: the overlay made again, as spm_models_pc.c does) */
}

/* Patty, Luigi's sixth partner (the disc's unused c_lp_hannya, a Spania stacked like a burger). The disc's model has only stand, talk and idle; every other move a partner needs
 * is made here at startup from it and the enemy Spania's c_hannya (the same rig) by a recipe of ours
 * (port/assets/luigi/art/recipes/patty.anim, made by tools/port/patty_motions.py; anim_recipe.h: our numbers only,
 * the animations come from the player's disc), checked (anim_check.h) and served as the disc's a/c_lp_hannya. Nothing
 * of the game loads that file but Patty, so it is made whatever the setting. Each file it is made from is first
 * checked against the one the recipe was made on (size and CRC; the same on US, JP and EU): one that differs (a
 * modded disc) leaves Patty out, not the five. */
#include "luigi_patty_recipe.inc"

/* the files Patty is made from, each checked against kFitTable (above): his model first */
static const char* const kPattyFrom[] = {
    "c_lp_hannya",
    "c_lp_hannya-", /* (his textures: the recipe maps the Spania's switches onto their names) */
    "c_hannya",     /* (the Spania: the walk, run, attacks, hurt, sleep, dizzy and cheer) */
};
static int sPattyMade;

static uint8_t* pattyLoad(const char* model, uint32_t* size) {
    char path[48];
    snprintf(path, sizeof(path), "a/%s", model);
    return readDisc(path, size);
}

static int pattyAnim(const char* name, void* user) {
    return portAnimRecipeHas((const PortRecipe*)user, name); /* (ours: checked strictly) */
}

static void pattyMake(void) {
    uint8_t* base = NULL;
    uint8_t* out = NULL;
    uint32_t baseSize = 0, outSize = 0;
    size_t k;
    char why[200];
    sPattyMade = 0;
    for (k = 0; k < sizeof(kPattyFrom) / sizeof(kPattyFrom[0]); k++) {
        uint32_t size = 0;
        char path[48];
        uint8_t* d;
        snprintf(path, sizeof(path), "a/%s", kPattyFrom[k]);
        d = readDisc(path, &size);
        if (d == NULL || fitReleases(kPattyFrom[k], size, crc32(d, size)) == NULL) {
            LOG("luigi: %s isn't the file Patty's recipe fits (this release's differs): Patty stays out",
                kPattyFrom[k]);
            free(d);
            free(base);
            return;
        }
        if (k == 0) {
            base = d, baseSize = size;
        } else {
            free(d);
        }
    }
    portAnimRecipeSetLoader(pattyLoad); /* (the recipe's from_model: the Spania's c_hannya) */
    if (!portAnimRecipeMake(base, baseSize, &kLuigiPattyRecipe, "c_lp_hannya", &out, &outSize, why, sizeof(why))) {
        LOG("luigi: couldn't make Patty's model (%s): Patty stays out", why);
    } else if (!portAnimCheckModel(out, outSize, pattyAnim, (void*)&kLuigiPattyRecipe, why, sizeof(why))) {
        LOG("luigi: Patty's model fails its check (%s): Patty stays out", why);
    } else {
        portModsSetHostFile("/a/c_lp_hannya", out, outSize);
        sPattyMade = 1;
        LOG("luigi: Patty's model made from the disc: %d animations, every one checked", kLuigiPattyRecipe.nAnims);
        if (getenv("TTYD_PATTY_DUMP") != NULL) {
            /* (the made model, for tests/port/anim_recipe_check.py's byte check against anim_recipe.py) */
            Out o = {out, outSize, outSize};
            dump(getenv("TTYD_PATTY_DUMP"), &o);
        }
    }
    free(out);
    free(base);
}

/* Patty's model was made from the disc at startup (his moves' poses are there); 0: he stays out (his files differ) */
int portLuigiPattyModel(void) {
    return sPattyMade;
}

void portLuigiModelInit(void) {
    uint32_t mtSize = 0;
    uint8_t* mt;
    size_t k, made = 0;

    sDiscReady = 1;
    (void)portLuigiFriendsFit(); /* (merged only once Luigi's partners is on: portLuigiFriendsModels) */

    for (k = 0; k < sizeof(kPacks) / sizeof(kPacks[0]); k++) {
        portPlayAsSetModelReady(kPacks[k].chr, kPacks[k].back, 0);
    }
    /* $TTYD_LUIGI_DISC: the disc's models as they are (side-by-side checks) */
    if (getenv("TTYD_LUIGI_DISC") != NULL) {
        portCharPacksInit();
        return;
    }
    mt = readDisc("a/a_mario-", &mtSize);
    for (k = 0; k < sizeof(kPacks) / sizeof(kPacks[0]); k++) {
        const uint8_t* pk = kPacks[k].pack;
        uint32_t luSize = 0, ltSize = 0;
        uint8_t *lu, *lt;
        char path[96];
        Out model = {0}, tex = {0};
        PortArtImage art[MAX_ART];
        uint32_t i;
        memset(art, 0, sizeof(art));
        if (*kPacks[k].size < 0xE8 || memcmp(pk, "LUPK", 4) != 0) {
            continue;
        }
        snprintf(path, sizeof(path), "a/%s", kPacks[k].base);
        lu = readDisc(path, &luSize);
        snprintf(path, sizeof(path), "a/%s-", kPacks[k].base);
        lt = readDisc(path, &ltSize);
        if (lu == NULL || lt == NULL || mt == NULL) {
            LOG("play as: the disc's %s, its textures or a_mario- is missing; the disc's model stays",
                kPacks[k].base);
        } else if (luSize != be32(pk + 8) || crc32(lu, luSize) != be32(pk + 12)) {
            LOG("play as: %s isn't the model the animation pack fits; the disc's model stays", kPacks[k].base);
        } else if (!makeArt(k, art) || !mergeModel(lu, luSize, pk, kPacks[k].name, &model) ||
                   !modelChecked(k, &model) ||
                   !mergeTpl(lt, ltSize, mt, mtSize, pk, NULL, 0, art, kPacks[k].nArt, &tex)) {
            LOG("play as: couldn't make %s; the disc's model stays", kPacks[k].name);
        } else {
            snprintf(path, sizeof(path), "/a/%s", kPacks[k].name);
            portModsSetHostFile(path, model.p, model.n);
            snprintf(path, sizeof(path), "/a/%s-", kPacks[k].name);
            portModsSetHostFile(path, tex.p, tex.n);
            portPlayAsSetModelReady(kPacks[k].chr, kPacks[k].back, 1);
            made++;
            /* the checks against luigi_pack.py merge: $TTYD_LUIGI_DUMP (Luigi's
             * model, a file), $TTYD_PLAY_AS_DUMP (every one, a folder) */
            if (kPacks[k].chr == PORT_PLAY_AS_LUIGI && getenv("TTYD_LUIGI_DUMP") != NULL) {
                dump(getenv("TTYD_LUIGI_DUMP"), &model);
            }
            if (getenv("TTYD_PLAY_AS_DUMP") != NULL) {
                char out[512];
                snprintf(out, sizeof(out), "%s/%s", getenv("TTYD_PLAY_AS_DUMP"), kPacks[k].name);
                dump(out, &model);
                snprintf(out, sizeof(out), "%s/%s-", getenv("TTYD_PLAY_AS_DUMP"), kPacks[k].name);
                dump(out, &tex);
            }
        }
        for (i = 0; i < MAX_ART; i++) {
            free(art[i].px);
        }
        free(model.p);
        free(tex.p);
        free(lu);
        free(lt);
    }
    free(mt);
    LOG("play as: %u of %u models made from the disc, every animation checked", (unsigned)made,
        (unsigned)(sizeof(kPacks) / sizeof(kPacks[0])));
    pattyMake(); /* (Luigi's sixth partner: his own model, made from the disc whatever the setting) */
    /* the player's character packs, after the built-in picks (docs/CHARACTER_PACKS.md) */
    portCharPacksInit();
}

int portPlayAsPackMerge(const unsigned char* model, unsigned int modelSize, const unsigned char* tex,
                        unsigned int texSize, const unsigned char* pack, unsigned int packSize, const char* name,
                        unsigned char** outModel, unsigned int* outModelSize, unsigned char** outTex,
                        unsigned int* outTexSize, char* why, int whySize) {
    uint32_t mtSize = 0;
    uint8_t* mt;
    Out m = {0}, t = {0};
    char check[160];
    *outModel = *outTex = NULL;
    if (packSize < 0xE8 || memcmp(pack, "LUPK", 4) != 0) {
        snprintf(why, (size_t)whySize, "not an animation pack");
        return 0;
    }
    if (modelSize != be32(pack + 8) || crc32(model, modelSize) != be32(pack + 12)) {
        snprintf(why, (size_t)whySize, "the model isn't the one the pack fits (%u bytes)", modelSize);
        return 0;
    }
    if ((mt = readDisc("a/a_mario-", &mtSize)) == NULL) {
        snprintf(why, (size_t)whySize, "no a/a_mario- for the hammer's drawings");
        return 0;
    }
    if (!mergeModel(model, modelSize, pack, name, &m)) {
        snprintf(why, (size_t)whySize, "the model couldn't be made");
    } else if (!portAnimCheckModel(m.p, (uint32_t)m.n, packAnim, (void*)pack, check, sizeof(check))) {
        snprintf(why, (size_t)whySize, "it fails its check (%s)", check);
    } else if (!mergeTpl(tex, texSize, mt, mtSize, pack, NULL, 0, NULL, 0, &t)) {
        snprintf(why, (size_t)whySize, "its textures couldn't be made");
    } else {
        free(mt);
        *outModel = m.p;
        *outModelSize = (unsigned int)m.n;
        *outTex = t.p;
        *outTexSize = (unsigned int)t.n;
        return 1;
    }
    free(mt);
    free(m.p);
    free(t.p);
    return 0;
}

/* Peach's parasol (art/recipes/peach_parasol.recipe, docs/PLAY_AS.md): her two models' textures made
 * again with the cards in the hammer drawings' places (luigi_pack.PARASOL_TEXTURES: the twelve closed,
 * then the three open) */
static int sParasol;

int portPlayAsHammerCards(int chr, const PortArtImage* cards, int ncards) {
    uint32_t mtSize = 0;
    uint8_t* mt;
    size_t k;
    int made = 0, want = 0;
    sParasol = 0;
    if (getenv("TTYD_LUIGI_DISC") != NULL || (mt = readDisc("a/a_mario-", &mtSize)) == NULL) {
        return 0;
    }
    for (k = 0; k < sizeof(kPacks) / sizeof(kPacks[0]); k++) {
        const uint8_t* pk = kPacks[k].pack;
        uint32_t ltSize = 0;
        uint8_t* lt;
        char path[96];
        Out tex = {0};
        PortArtImage art[MAX_ART];
        uint32_t i;
        if (kPacks[k].chr != chr || *kPacks[k].size < 0xE8 || memcmp(pk, "LUPK", 4) != 0 ||
            (int)be32(pk + 0xD8) != ncards) {
            continue;
        }
        want++;
        memset(art, 0, sizeof(art));
        snprintf(path, sizeof(path), "a/%s-", kPacks[k].base);
        lt = readDisc(path, &ltSize);
        if (lt != NULL && makeArt(k, art) && mergeTpl(lt, ltSize, mt, mtSize, pk, cards, ncards, art, kPacks[k].nArt, &tex)) {
            snprintf(path, sizeof(path), "/a/%s-", kPacks[k].name);
            portModsSetHostFile(path, tex.p, tex.n);
            made++;
        }
        for (i = 0; i < MAX_ART; i++) {
            free(art[i].px);
        }
        free(tex.p);
        free(lt);
    }
    free(mt);
    sParasol = want > 0 && made == want;
    if (!sParasol && want > 0) {
        LOG("play as: the parasol couldn't be put on %d of %d models; the hammer stays", want - made, want);
    }
    return sParasol;
}

int portPlayAsParasol(void) {
    return sParasol;
}
