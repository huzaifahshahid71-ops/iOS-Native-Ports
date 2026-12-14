/* A small PNG reader (port/include/port/png_read.h): zlib's inflate (stored, fixed and dynamic Huffman blocks,
 * RFC 1951) and PNG's five row filters. Only for the small images built into the game, on every backend. */
#include "port/png_read.h"

#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- inflate */

typedef struct {
    const uint8_t* in;
    size_t inSize, at;
    uint32_t bits;
    int nBits;
    uint8_t* out;
    size_t outSize, n;
    int bad;
} Inflate;

typedef struct {
    uint16_t count[16];  /* codes of each length */
    uint16_t symbol[320]; /* the symbols, by code */
} Huff;

static int bitsGet(Inflate* s, int need) {
    int v;
    while (s->nBits < need) {
        if (s->at >= s->inSize) {
            s->bad = 1;
            return 0;
        }
        s->bits |= (uint32_t)s->in[s->at++] << s->nBits;
        s->nBits += 8;
    }
    v = (int)(s->bits & ((1u << need) - 1u));
    s->bits >>= need;
    s->nBits -= need;
    return v;
}

static int huffBuild(Huff* h, const uint8_t* lengths, int n) {
    uint16_t offs[16];
    int i, left = 1;
    memset(h->count, 0, sizeof(h->count));
    for (i = 0; i < n; i++) {
        h->count[lengths[i]]++;
    }
    h->count[0] = 0;
    for (i = 1; i < 16; i++) {
        left = (left << 1) - h->count[i];
        if (left < 0) {
            return 0;
        }
    }
    offs[1] = 0;
    for (i = 1; i < 15; i++) {
        offs[i + 1] = (uint16_t)(offs[i] + h->count[i]);
    }
    for (i = 0; i < n; i++) {
        if (lengths[i] != 0) {
            h->symbol[offs[lengths[i]]++] = (uint16_t)i;
        }
    }
    return 1;
}

static int huffDecode(Inflate* s, const Huff* h) {
    int code = 0, first = 0, index = 0, len;
    for (len = 1; len < 16; len++) {
        int count;
        code |= bitsGet(s, 1);
        if (s->bad) {
            return -1;
        }
        count = h->count[len];
        if (code - count < first) {
            return h->symbol[index + (code - first)];
        }
        index += count;
        first += count;
        first <<= 1;
        code <<= 1;
    }
    s->bad = 1;
    return -1;
}

static const uint16_t kLenBase[29] = {3,  4,  5,  6,  7,  8,  9,  10, 11,  13,  15,  17,  19,  23, 27,
                                      31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
static const uint8_t kLenExtra[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
static const uint16_t kDistBase[30] = {1,   2,   3,   4,   5,   7,    9,    13,   17,   25,   33,   49,   65,    97,    129,
                                       193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
static const uint8_t kDistExtra[30] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

static int codes(Inflate* s, const Huff* lit, const Huff* dist) {
    for (;;) {
        int sym = huffDecode(s, lit);
        if (sym < 0) {
            return 0;
        }
        if (sym < 256) {
            if (s->n >= s->outSize) {
                return 0;
            }
            s->out[s->n++] = (uint8_t)sym;
        } else if (sym == 256) {
            return 1;
        } else {
            int len, d;
            size_t back;
            sym -= 257;
            if (sym >= 29) {
                return 0;
            }
            len = kLenBase[sym] + bitsGet(s, kLenExtra[sym]);
            d = huffDecode(s, dist);
            if (d < 0 || d >= 30) {
                return 0;
            }
            back = (size_t)kDistBase[d] + (size_t)bitsGet(s, kDistExtra[d]);
            if (s->bad || back > s->n || s->n + (size_t)len > s->outSize) {
                return 0;
            }
            while (len-- > 0) {
                s->out[s->n] = s->out[s->n - back];
                s->n++;
            }
        }
    }
}

static int blockDynamic(Inflate* s) {
    static const uint8_t kOrder[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
    uint8_t lengths[320];
    Huff lit, dist, cl;
    int nLen = bitsGet(s, 5) + 257, nDist = bitsGet(s, 5) + 1, nCode = bitsGet(s, 4) + 4, i;
    if (s->bad || nLen > 286 || nDist > 30) {
        return 0;
    }
    memset(lengths, 0, sizeof(lengths));
    for (i = 0; i < nCode; i++) {
        lengths[kOrder[i]] = (uint8_t)bitsGet(s, 3);
    }
    if (s->bad || !huffBuild(&cl, lengths, 19)) {
        return 0;
    }
    for (i = 0; i < nLen + nDist;) {
        int sym = huffDecode(s, &cl), rep, val = 0;
        if (sym < 0) {
            return 0;
        }
        if (sym < 16) {
            lengths[i++] = (uint8_t)sym;
            continue;
        }
        if (sym == 16) {
            if (i == 0) {
                return 0;
            }
            val = lengths[i - 1];
            rep = 3 + bitsGet(s, 2);
        } else if (sym == 17) {
            rep = 3 + bitsGet(s, 3);
        } else {
            rep = 11 + bitsGet(s, 7);
        }
        if (s->bad || i + rep > nLen + nDist) {
            return 0;
        }
        while (rep-- > 0) {
            lengths[i++] = (uint8_t)val;
        }
    }
    if (lengths[256] == 0 || !huffBuild(&lit, lengths, nLen) || !huffBuild(&dist, lengths + nLen, nDist)) {
        return 0;
    }
    return codes(s, &lit, &dist);
}

static int blockFixed(Inflate* s) {
    uint8_t lengths[320];
    Huff lit, dist;
    int i;
    for (i = 0; i < 144; i++) lengths[i] = 8;
    for (; i < 256; i++) lengths[i] = 9;
    for (; i < 280; i++) lengths[i] = 7;
    for (; i < 288; i++) lengths[i] = 8;
    huffBuild(&lit, lengths, 288);
    for (i = 0; i < 30; i++) lengths[i] = 5;
    huffBuild(&dist, lengths, 30);
    return codes(s, &lit, &dist);
}

static int blockStored(Inflate* s) {
    size_t len;
    s->bits = 0;
    s->nBits = 0;
    if (s->at + 4 > s->inSize) {
        return 0;
    }
    len = (size_t)s->in[s->at] | (size_t)s->in[s->at + 1] << 8;
    if ((len ^ 0xFFFFu) != ((size_t)s->in[s->at + 2] | (size_t)s->in[s->at + 3] << 8)) {
        return 0;
    }
    s->at += 4;
    if (s->at + len > s->inSize || s->n + len > s->outSize) {
        return 0;
    }
    memcpy(s->out + s->n, s->in + s->at, len);
    s->at += len;
    s->n += len;
    return 1;
}

/* a zlib stream into out (outSize bytes exactly) */
static int inflateZlib(const uint8_t* in, size_t inSize, uint8_t* out, size_t outSize) {
    Inflate s;
    int last;
    if (inSize < 2 || (in[0] & 0x0F) != 8 || ((in[0] << 8) | in[1]) % 31 != 0 || (in[1] & 0x20) != 0) {
        return 0;
    }
    memset(&s, 0, sizeof(s));
    s.in = in, s.inSize = inSize, s.at = 2, s.out = out, s.outSize = outSize;
    do {
        int type, ok;
        last = bitsGet(&s, 1);
        type = bitsGet(&s, 2);
        if (s.bad) {
            return 0;
        }
        ok = type == 0 ? blockStored(&s) : type == 1 ? blockFixed(&s) : type == 2 ? blockDynamic(&s) : 0;
        if (!ok) {
            return 0;
        }
    } while (!last);
    return s.n == outSize;
}

/* ---------------------------------------------------------------- PNG */

static uint32_t be32(const uint8_t* p) {
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

static int paeth(int a, int b, int c) {
    int p = a + b - c, pa = abs(p - a), pb = abs(p - b), pc = abs(p - c);
    return pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
}

int portPngRead(const void* data, size_t size, int* w, int* h, uint8_t** px) {
    static const uint8_t kSig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    const uint8_t* p = (const uint8_t*)data;
    uint8_t pal[256][4];
    uint8_t *idat = NULL, *raw = NULL, *out = NULL;
    size_t at = 8, nIdat = 0, stride, rawSize;
    uint32_t W = 0, H = 0, x, y;
    int type = -1, ch, nPal = 0, ok = 0;
    if (p == NULL || size < 8 || memcmp(p, kSig, 8) != 0) {
        return 0;
    }
    memset(pal, 0xFF, sizeof(pal));
    while (at + 12 <= size) {
        const uint32_t len = be32(p + at);
        const uint8_t* t = p + at + 4;
        const uint8_t* c = p + at + 8;
        if (len > size - at - 12) {
            goto done;
        }
        if (!memcmp(t, "IHDR", 4) && len >= 13) {
            W = be32(c), H = be32(c + 4), type = c[9];
            if (c[8] != 8 || c[10] != 0 || c[11] != 0 || c[12] != 0 || W == 0 || H == 0 || W > 4096 || H > 4096) {
                goto done; /* (8 bits a channel, not interlaced) */
            }
        } else if (!memcmp(t, "PLTE", 4)) {
            uint32_t i;
            nPal = (int)(len / 3 > 256 ? 256 : len / 3);
            for (i = 0; i < (uint32_t)nPal; i++) {
                pal[i][0] = c[3 * i], pal[i][1] = c[3 * i + 1], pal[i][2] = c[3 * i + 2];
            }
        } else if (!memcmp(t, "tRNS", 4) && type == 3) {
            uint32_t i;
            for (i = 0; i < len && i < 256; i++) {
                pal[i][3] = c[i];
            }
        } else if (!memcmp(t, "IDAT", 4)) {
            uint8_t* more = (uint8_t*)realloc(idat, nIdat + len + 1);
            if (more == NULL) {
                goto done;
            }
            idat = more;
            memcpy(idat + nIdat, c, len);
            nIdat += len;
        } else if (!memcmp(t, "IEND", 4)) {
            break;
        }
        at += 12 + len;
    }
    ch = type == 0 ? 1 : type == 2 ? 3 : type == 3 ? 1 : type == 4 ? 2 : type == 6 ? 4 : 0;
    if (ch == 0 || idat == NULL || (type == 3 && nPal == 0)) {
        goto done;
    }
    stride = (size_t)W * (size_t)ch;
    rawSize = (stride + 1) * H;
    raw = (uint8_t*)malloc(rawSize);
    out = (uint8_t*)malloc((size_t)W * H * 4);
    if (raw == NULL || out == NULL || !inflateZlib(idat, nIdat, raw, rawSize)) {
        goto done;
    }
    for (y = 0; y < H; y++) {
        uint8_t* row = raw + y * (stride + 1) + 1;
        const uint8_t* up = y > 0 ? raw + (y - 1) * (stride + 1) + 1 : NULL;
        const int f = row[-1];
        size_t i;
        for (i = 0; i < stride; i++) {
            const int a = i >= (size_t)ch ? row[i - ch] : 0, b = up ? up[i] : 0,
                      c = up && i >= (size_t)ch ? up[i - ch] : 0;
            switch (f) {
                case 0: break;
                case 1: row[i] = (uint8_t)(row[i] + a); break;
                case 2: row[i] = (uint8_t)(row[i] + b); break;
                case 3: row[i] = (uint8_t)(row[i] + ((a + b) >> 1)); break;
                case 4: row[i] = (uint8_t)(row[i] + paeth(a, b, c)); break;
                default: goto done;
            }
        }
        for (x = 0; x < W; x++) {
            uint8_t* o = out + ((size_t)y * W + x) * 4;
            const uint8_t* s = row + (size_t)x * ch;
            switch (type) {
                case 0: o[0] = o[1] = o[2] = s[0], o[3] = 255; break;
                case 2: o[0] = s[0], o[1] = s[1], o[2] = s[2], o[3] = 255; break;
                case 3: memcpy(o, pal[s[0]], 4); break;
                case 4: o[0] = o[1] = o[2] = s[0], o[3] = s[1]; break;
                default: memcpy(o, s, 4); break;
            }
        }
    }
    *w = (int)W;
    *h = (int)H;
    *px = out;
    out = NULL;
    ok = 1;
done:
    free(idat);
    free(raw);
    free(out);
    return ok;
}
