/* Patches the player supplies for their own disc image, applied on their device (port/include/port/
 * patch_apply.h). VCDIFF (RFC 3284) with the common delta tool's per-window Adler-32 and its LZMA secondary
 * compression (an .xz stream per section that runs on from window to window; the LZMA2 and LZMA decoding
 * below is our own), BPS, IPS and PPF 1.0/2.0/3.0. Everything streams through callbacks: a disc-sized
 * image needs only a window's worth of memory.
 *
 * Then portDiscDiff: a GameCube image's file system (the FST) against another's, so the port can keep only
 * the files a patch changed (an overlay over the player's own disc) rather than a second whole image. */
#include "port/patch_apply.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* (the port's own state, outside the game's memory that save states keep: port_prefix.h) */
#ifndef PORT_HOST_DATA
#define PORT_HOST_DATA
#endif

#define WHY(...) (why != NULL && whySize > 0 ? (void)snprintf(why, whySize, __VA_ARGS__) : (void)0)

/* --- checksums --- */

static uint32_t sCrcTable[256] PORT_HOST_DATA;

static void crcInit(void) {
    uint32_t i, j;
    if (sCrcTable[1] != 0) {
        return;
    }
    for (i = 0; i < 256; i++) {
        uint32_t c = i;
        for (j = 0; j < 8; j++) {
            c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        }
        sCrcTable[i] = c;
    }
}

uint32_t portPatchCrc32(uint32_t crc, const void* data, size_t len) {
    const uint8_t* p = (const uint8_t*)data;
    crcInit();
    crc = ~crc;
    while (len--) {
        crc = sCrcTable[(crc ^ *p++) & 0xFF] ^ (crc >> 8);
    }
    return ~crc;
}

#define CHUNK (1u << 20)

uint32_t portPatchCrc32File(const PortPatchReader* file, PortPatchProgress progress, void* user, int* ok) {
    uint8_t* buf = (uint8_t*)malloc(CHUNK);
    uint64_t at = 0;
    uint32_t crc = 0;
    *ok = 0;
    if (buf == NULL) {
        return 0;
    }
    while (at < file->size) {
        const size_t want = file->size - at < CHUNK ? (size_t)(file->size - at) : CHUNK;
        if (file->read(file->user, at, buf, want) != (int64_t)want) {
            free(buf);
            return 0;
        }
        crc = portPatchCrc32(crc, buf, want);
        at += want;
        if (progress != NULL && progress(user, at, file->size)) {
            free(buf);
            return 0;
        }
    }
    free(buf);
    *ok = 1;
    return crc;
}

static uint32_t adler32(const uint8_t* p, size_t len) {
    uint32_t a = 1, b = 0;
    while (len > 0) {
        size_t n = len < 5552 ? len : 5552;
        len -= n;
        while (n--) {
            a += *p++;
            b += a;
        }
        a %= 65521u;
        b %= 65521u;
    }
    return (b << 16) | a;
}

/* --- reading the patch: a buffered cursor --- */

typedef struct Cursor {
    const PortPatchReader* r;
    uint64_t pos;   /* the next byte's offset */
    uint64_t end;   /* where reading stops (the file's size, or less: PPF's trailing description) */
    uint8_t* buf;
    uint64_t bufAt; /* the buffer's offset in the file */
    size_t bufLen;
    int err;
} Cursor;

static int curOpen(Cursor* c, const PortPatchReader* r, uint64_t at) {
    memset(c, 0, sizeof(*c));
    c->r = r;
    c->pos = at;
    c->end = r->size;
    c->buf = (uint8_t*)malloc(CHUNK);
    return c->buf != NULL;
}

static void curClose(Cursor* c) {
    free(c->buf);
    c->buf = NULL;
}

static int curFill(Cursor* c) {
    size_t want;
    int64_t got;
    if (c->pos >= c->end) {
        return 0;
    }
    want = c->end - c->pos < CHUNK ? (size_t)(c->end - c->pos) : CHUNK;
    got = c->r->read(c->r->user, c->pos, c->buf, want);
    if (got <= 0) {
        c->err = 1;
        return 0;
    }
    c->bufAt = c->pos;
    c->bufLen = (size_t)got;
    return 1;
}

/* the next byte, or -1 at the end (c->err if it couldn't be read) */
static int curByte(Cursor* c) {
    uint8_t b;
    if (c->pos < c->bufAt || c->pos >= c->bufAt + c->bufLen) {
        if (!curFill(c)) {
            if (c->pos >= c->end) {
                c->err = 1; /* (a patch that ends early) */
            }
            return -1;
        }
    }
    b = c->buf[c->pos - c->bufAt];
    c->pos++;
    return b;
}

static int curRead(Cursor* c, void* out, size_t len) {
    uint8_t* o = (uint8_t*)out;
    while (len > 0) {
        size_t have;
        if (c->pos < c->bufAt || c->pos >= c->bufAt + c->bufLen) {
            if (!curFill(c)) {
                c->err = 1;
                return 0;
            }
        }
        have = (size_t)(c->bufAt + c->bufLen - c->pos);
        if (have > len) {
            have = len;
        }
        memcpy(o, c->buf + (c->pos - c->bufAt), have);
        o += have;
        len -= have;
        c->pos += have;
    }
    return 1;
}

/* --- writing the target: buffered, and read back (from the buffer while it's there) --- */

typedef struct Out {
    const PortPatchWriter* w;
    uint8_t* buf;
    uint64_t bufAt;
    size_t bufLen;
    uint64_t size; /* the largest end written */
    int err;
} Out;

static int outFlush(Out* o) {
    if (o->bufLen > 0 && !o->w->write(o->w->user, o->bufAt, o->buf, o->bufLen)) {
        o->err = 1;
        return 0;
    }
    o->bufAt += o->bufLen;
    o->bufLen = 0;
    return 1;
}

/* appends at the target's end (sequential formats: VCDIFF, BPS) */
static int outPut(Out* o, const void* data, size_t len) {
    const uint8_t* p = (const uint8_t*)data;
    while (len > 0) {
        size_t room = CHUNK - o->bufLen;
        if (room == 0) {
            if (!outFlush(o)) {
                return 0;
            }
            room = CHUNK;
        }
        if (room > len) {
            room = len;
        }
        memcpy(o->buf + o->bufLen, p, room);
        o->bufLen += room;
        p += room;
        len -= room;
    }
    if (o->bufAt + o->bufLen > o->size) {
        o->size = o->bufAt + o->bufLen;
    }
    return 1;
}

/* reads back target bytes already put */
static int outGet(Out* o, uint64_t at, uint8_t* dst, size_t len) {
    while (len > 0) {
        size_t n;
        if (at >= o->bufAt && at < o->bufAt + o->bufLen) {
            n = (size_t)(o->bufAt + o->bufLen - at);
            if (n > len) {
                n = len;
            }
            memcpy(dst, o->buf + (at - o->bufAt), n);
        } else {
            n = at < o->bufAt && o->bufAt - at < len ? (size_t)(o->bufAt - at) : len;
            if (o->w->read == NULL || o->w->read(o->w->user, at, dst, n) != (int64_t)n) {
                o->err = 1;
                return 0;
            }
        }
        at += n;
        dst += n;
        len -= n;
    }
    return 1;
}

/* copies source bytes [at, at+len) to the target's end */
static int copySource(Out* o, const PortPatchReader* src, uint64_t at, uint64_t len, uint8_t* tmp) {
    while (len > 0) {
        const size_t n = len < CHUNK ? (size_t)len : CHUNK;
        if (at + n > src->size || src->read(src->user, at, tmp, n) != (int64_t)n) {
            return 0;
        }
        if (!outPut(o, tmp, n)) {
            return 0;
        }
        at += n;
        len -= n;
    }
    return 1;
}

/* ===================== LZMA2 in .xz (VCDIFF's secondary compression) ===================== */

#define LZMA_PROBS 0x1F36 /* (enough for lc + lp <= 4, as LZMA2 allows) */
#define kNumStates 12
#define kTopValue (1u << 24)

typedef struct Lzma {
    /* the .xz stream: 0 its header, 1 a block's header, 2 LZMA2 chunks, 3 ended */
    int phase;
    uint8_t* in; /* input not used yet (a chunk waits until all of it is here) */
    size_t inLen, inCap;
    uint8_t* pend; /* output made beyond what was asked (kept for the next ask) */
    size_t pendLen, pendCap;
    /* the dictionary: the output so far, the last dictSize bytes of it */
    uint8_t* dict;
    uint32_t dictSize, dictPos, dictFull;
    uint32_t total; /* bytes since the dictionary's last reset (the position bits' context) */
    int needDictReset, needProps;
    /* the LZMA state */
    uint32_t lc, lp, pb;
    uint16_t probs[LZMA_PROBS + 0x300 * 16];
    uint32_t state, rep0, rep1, rep2, rep3;
    /* the range decoder over a chunk */
    const uint8_t* rc;
    const uint8_t* rcEnd;
    uint32_t range, code;
    int rcErr;
} Lzma;

static void lzmaFree(Lzma* z) {
    if (z == NULL) {
        return;
    }
    free(z->in);
    free(z->pend);
    free(z->dict);
    free(z);
}

static int grow(uint8_t** p, size_t* cap, size_t want) {
    if (want > *cap) {
        size_t n = *cap ? *cap : 4096;
        uint8_t* q;
        while (n < want) {
            n *= 2;
        }
        q = (uint8_t*)realloc(*p, n);
        if (q == NULL) {
            return 0;
        }
        *p = q;
        *cap = n;
    }
    return 1;
}

static void lzmaResetState(Lzma* z) {
    size_t i, n = 0x736 + (0x300u << (z->lc + z->lp));
    for (i = 0; i < n && i < sizeof(z->probs) / sizeof(z->probs[0]); i++) {
        z->probs[i] = 1024;
    }
    z->state = 0;
    z->rep0 = z->rep1 = z->rep2 = z->rep3 = 0;
}

/* the probability layout (LzmaDec's) */
#define P_IsMatch 0
#define P_IsRep (P_IsMatch + (kNumStates << 4))
#define P_IsRepG0 (P_IsRep + kNumStates)
#define P_IsRepG1 (P_IsRepG0 + kNumStates)
#define P_IsRepG2 (P_IsRepG1 + kNumStates)
#define P_IsRep0Long (P_IsRepG2 + kNumStates)
#define P_PosSlot (P_IsRep0Long + (kNumStates << 4))
#define P_SpecPos (P_PosSlot + (4 << 6))
#define P_Align (P_SpecPos + 114)
#define P_LenCoder (P_Align + 16)
#define P_RepLenCoder (P_LenCoder + 514)
#define P_Literal (P_RepLenCoder + 514)

static void rcNormalize(Lzma* z) {
    if (z->range < kTopValue) {
        z->range <<= 8;
        if (z->rc >= z->rcEnd) {
            z->rcErr = 1;
            z->code <<= 8;
        } else {
            z->code = (z->code << 8) | *z->rc++;
        }
    }
}

static int rcBit(Lzma* z, uint16_t* p) {
    uint32_t bound;
    rcNormalize(z);
    bound = (z->range >> 11) * *p;
    if (z->code < bound) {
        z->range = bound;
        *p += (2048 - *p) >> 5;
        return 0;
    }
    z->range -= bound;
    z->code -= bound;
    *p -= *p >> 5;
    return 1;
}

static uint32_t rcDirect(Lzma* z, int bits) {
    uint32_t r = 0;
    while (bits--) {
        rcNormalize(z);
        z->range >>= 1;
        if (z->code >= z->range) {
            z->code -= z->range;
            r = (r << 1) | 1;
        } else {
            r <<= 1;
        }
    }
    return r;
}

static uint32_t rcTree(Lzma* z, uint16_t* probs, int bits) {
    uint32_t m = 1;
    int i;
    for (i = 0; i < bits; i++) {
        m = (m << 1) | (uint32_t)rcBit(z, probs + m);
    }
    return m - (1u << bits);
}

static uint32_t rcReverse(Lzma* z, uint16_t* probs, int bits) {
    uint32_t m = 1, r = 0;
    int i;
    for (i = 0; i < bits; i++) {
        const uint32_t b = (uint32_t)rcBit(z, probs + m);
        m = (m << 1) | b;
        r |= b << i;
    }
    return r;
}

static uint32_t lzmaLen(Lzma* z, uint16_t* p, uint32_t posState) {
    /* choice, choice2, low[16][8], mid[16][8], high[256] */
    if (!rcBit(z, p + 0)) {
        return rcTree(z, p + 2 + (posState << 3), 3);
    }
    if (!rcBit(z, p + 1)) {
        return 8 + rcTree(z, p + 2 + 128 + (posState << 3), 3);
    }
    return 16 + rcTree(z, p + 2 + 256, 8);
}

static uint8_t dictGet(const Lzma* z, uint32_t dist) { /* dist 0: the last byte */
    uint32_t at = z->dictPos >= dist + 1 ? z->dictPos - dist - 1 : z->dictSize + z->dictPos - dist - 1;
    return z->dict[at];
}

static void dictPut(Lzma* z, uint8_t b, uint8_t* out) {
    z->dict[z->dictPos++] = b;
    if (z->dictPos == z->dictSize) {
        z->dictPos = 0;
    }
    if (z->dictFull < z->dictSize) {
        z->dictFull++;
    }
    z->total++;
    *out = b;
}

/* one LZMA chunk: packed bytes in, exactly outLen bytes out */
static int lzmaChunk(Lzma* z, const uint8_t* in, size_t inLen, uint8_t* out, uint32_t outLen) {
    uint32_t done = 0;
    const uint32_t pbMask = (1u << z->pb) - 1, lpMask = (1u << z->lp) - 1;
    if (inLen < 5 || in[0] != 0) {
        return 0;
    }
    z->rc = in + 5;
    z->rcEnd = in + inLen;
    z->range = 0xFFFFFFFFu;
    z->code = ((uint32_t)in[1] << 24) | ((uint32_t)in[2] << 16) | ((uint32_t)in[3] << 8) | in[4];
    z->rcErr = 0;
    while (done < outLen) {
        const uint32_t posState = z->total & pbMask;
        if (!rcBit(z, &z->probs[P_IsMatch + (z->state << 4) + posState])) {
            /* a literal */
            const uint32_t pos = z->total;
            const uint8_t prev = z->dictFull > 0 ? dictGet(z, 0) : 0;
            uint16_t* probs =
                &z->probs[P_Literal + 0x300 * ((((pos) & lpMask) << z->lc) + (prev >> (8 - z->lc)))];
            uint32_t sym = 1;
            if (z->state >= 7) {
                uint32_t match = dictGet(z, z->rep0);
                do {
                    const uint32_t mbit = (match >> 7) & 1;
                    const uint32_t bit = (uint32_t)rcBit(z, probs + 0x100 + (mbit << 8) + sym);
                    match <<= 1;
                    sym = (sym << 1) | bit;
                    if (mbit != bit) {
                        break;
                    }
                } while (sym < 0x100);
            }
            while (sym < 0x100) {
                sym = (sym << 1) | (uint32_t)rcBit(z, probs + sym);
            }
            dictPut(z, (uint8_t)sym, out + done++);
            z->state = z->state < 4 ? 0 : z->state < 10 ? z->state - 3 : z->state - 6;
            continue;
        }
        {
            uint32_t len;
            if (rcBit(z, &z->probs[P_IsRep + z->state])) {
                if (z->dictFull == 0) {
                    return 0;
                }
                if (!rcBit(z, &z->probs[P_IsRepG0 + z->state])) {
                    if (!rcBit(z, &z->probs[P_IsRep0Long + (z->state << 4) + posState])) {
                        /* a short rep: one byte from rep0 */
                        z->state = z->state < 7 ? 9 : 11;
                        dictPut(z, dictGet(z, z->rep0), out + done++);
                        continue;
                    }
                } else {
                    uint32_t dist;
                    if (!rcBit(z, &z->probs[P_IsRepG1 + z->state])) {
                        dist = z->rep1;
                    } else {
                        if (!rcBit(z, &z->probs[P_IsRepG2 + z->state])) {
                            dist = z->rep2;
                        } else {
                            dist = z->rep3;
                            z->rep3 = z->rep2;
                        }
                        z->rep2 = z->rep1;
                    }
                    z->rep1 = z->rep0;
                    z->rep0 = dist;
                }
                len = lzmaLen(z, &z->probs[P_RepLenCoder], posState);
                z->state = z->state < 7 ? 8 : 11;
            } else {
                uint32_t slot, dist;
                z->rep3 = z->rep2;
                z->rep2 = z->rep1;
                z->rep1 = z->rep0;
                len = lzmaLen(z, &z->probs[P_LenCoder], posState);
                z->state = z->state < 7 ? 7 : 10;
                slot = rcTree(z, &z->probs[P_PosSlot + ((len < 3 ? len : 3) << 6)], 6);
                if (slot < 4) {
                    dist = slot;
                } else {
                    const int direct = (int)(slot >> 1) - 1;
                    dist = (2 | (slot & 1)) << direct;
                    if (slot < 14) {
                        dist += rcReverse(z, &z->probs[P_SpecPos + dist - slot - 1], direct);
                    } else {
                        dist += rcDirect(z, direct - 4) << 4;
                        dist += rcReverse(z, &z->probs[P_Align], 4);
                    }
                }
                if (dist == 0xFFFFFFFFu) {
                    break; /* the end marker (LZMA2 chunks don't have one) */
                }
                z->rep0 = dist;
            }
            len += 2;
            if (z->rep0 >= z->dictFull || len > outLen - done) {
                return 0; /* past what's been decoded, or past the chunk */
            }
            while (len--) {
                dictPut(z, dictGet(z, z->rep0), out + done++);
            }
        }
        if (z->rcErr) {
            return 0;
        }
    }
    return done == outLen && !z->rcErr;
}

/* xz's variable-length integers */
static int xzVli(const uint8_t* p, size_t len, size_t* at, uint64_t* out) {
    uint64_t v = 0;
    int i;
    for (i = 0; i < 9; i++) {
        uint8_t b;
        if (*at >= len) {
            return 0;
        }
        b = p[(*at)++];
        v |= (uint64_t)(b & 0x7F) << (7 * i);
        if (!(b & 0x80)) {
            *out = v;
            return 1;
        }
    }
    return 0;
}

static int lzmaSetDict(Lzma* z, uint8_t prop) {
    uint32_t size;
    if (prop > 40) {
        return 0;
    }
    size = prop == 40 ? 0xFFFFFFFFu : (2u | (prop & 1)) << (prop / 2 + 11);
    if (size > (256u << 20)) {
        return 0; /* (more than any delta tool preset uses) */
    }
    if (size < 4096) {
        size = 4096;
    }
    z->dict = (uint8_t*)malloc(size);
    z->dictSize = size;
    return z->dict != NULL;
}

/* Works through z->in as far as whole pieces go, putting output into z->pend. 0: damaged. */
static int lzmaRun(Lzma* z) {
    size_t at = 0;
    for (;;) {
        const uint8_t* p = z->in + at;
        const size_t left = z->inLen - at;
        if (z->phase == 0) {
            if (left < 12) {
                break;
            }
            if (memcmp(p, "\xFD" "7zXZ\0", 6) != 0) {
                return 0;
            }
            at += 12;
            z->phase = 1;
        } else if (z->phase == 1) {
            size_t hsize, i = 2;
            uint64_t v, id, psize;
            uint8_t flags;
            if (left < 1) {
                break;
            }
            if (p[0] == 0) {
                return 0; /* the index: no block (an empty stream) */
            }
            hsize = ((size_t)p[0] + 1) * 4;
            if (left < hsize) {
                break;
            }
            flags = p[1];
            if ((flags & 3) != 0) {
                return 0; /* more than one filter: only LZMA2 alone is made by the delta tool */
            }
            if ((flags & 0x40) && !xzVli(p, hsize, &i, &v)) {
                return 0;
            }
            if ((flags & 0x80) && !xzVli(p, hsize, &i, &v)) {
                return 0;
            }
            if (!xzVli(p, hsize, &i, &id) || id != 0x21 || !xzVli(p, hsize, &i, &psize) || psize != 1 ||
                i >= hsize) {
                return 0;
            }
            if (z->dict == NULL && !lzmaSetDict(z, p[i])) {
                return 0;
            }
            at += hsize;
            z->phase = 2;
            z->needDictReset = 1;
            z->needProps = 1;
        } else if (z->phase == 2) {
            uint8_t control;
            if (left < 1) {
                break;
            }
            control = p[0];
            if (control == 0) {
                at += 1;
                z->phase = 3;
                continue;
            }
            if (control == 1 || control == 2) {
                size_t n;
                uint8_t* out;
                size_t k;
                if (left < 3) {
                    break;
                }
                n = (((size_t)p[1] << 8) | p[2]) + 1;
                if (left < 3 + n) {
                    break;
                }
                if (control == 1) {
                    z->dictPos = z->dictFull = z->total = 0;
                    z->needDictReset = 0;
                } else if (z->needDictReset) {
                    return 0;
                }
                if (!grow(&z->pend, &z->pendCap, z->pendLen + n)) {
                    return 0;
                }
                out = z->pend + z->pendLen;
                for (k = 0; k < n; k++) {
                    dictPut(z, p[3 + k], out + k);
                }
                z->pendLen += n;
                at += 3 + n;
                continue;
            }
            if (control >= 0x80) {
                const int reset = (control >> 5) & 3;
                const uint32_t unpacked = (((uint32_t)(control & 0x1F) << 16) | ((uint32_t)p[1] << 8) | p[2]) + 1;
                size_t packed, head = reset >= 2 ? 6 : 5;
                if (left < 5) {
                    break;
                }
                packed = (((size_t)p[3] << 8) | p[4]) + 1;
                if (left < head + packed) {
                    break;
                }
                if (reset == 3) {
                    z->dictPos = z->dictFull = z->total = 0;
                    z->needDictReset = 0;
                } else if (z->needDictReset) {
                    return 0;
                }
                if (reset >= 2) {
                    const uint8_t props = p[5];
                    if (props >= 9 * 5 * 5) {
                        return 0;
                    }
                    z->lc = props % 9;
                    z->lp = (props / 9) % 5;
                    z->pb = props / 45;
                    if (z->lc + z->lp > 4) {
                        return 0;
                    }
                    z->needProps = 0;
                } else if (z->needProps) {
                    return 0;
                }
                if (reset >= 1) {
                    lzmaResetState(z);
                }
                if (!grow(&z->pend, &z->pendCap, z->pendLen + unpacked)) {
                    return 0;
                }
                if (!lzmaChunk(z, p + head, packed, z->pend + z->pendLen, unpacked)) {
                    return 0;
                }
                z->pendLen += unpacked;
                at += head + packed;
                continue;
            }
            return 0;
        } else {
            break; /* ended: the rest (the index, the footer) isn't needed */
        }
    }
    if (at > 0) {
        memmove(z->in, z->in + at, z->inLen - at);
        z->inLen -= at;
    }
    return 1;
}

/* A section's bytes in, exactly outLen bytes out (more may be kept for the next window). */
static int lzmaDecode(Lzma* z, const uint8_t* in, size_t inLen, uint8_t* out, size_t outLen) {
    if (!grow(&z->in, &z->inCap, z->inLen + inLen)) {
        return 0;
    }
    memcpy(z->in + z->inLen, in, inLen);
    z->inLen += inLen;
    if (!lzmaRun(z) || z->pendLen < outLen) {
        return 0;
    }
    memcpy(out, z->pend, outLen);
    memmove(z->pend, z->pend + outLen, z->pendLen - outLen);
    z->pendLen -= outLen;
    return 1;
}

int portLzmaDecodeRaw(int lzma2, const uint8_t* props, size_t propsLen, const uint8_t* in, size_t inLen, uint8_t* out,
                      size_t outLen) {
    Lzma* z = (Lzma*)calloc(1, sizeof(Lzma));
    int ok = 0;
    if (z == NULL) {
        return 0;
    }
    if (outLen == 0) {
        ok = 1;
    } else if (!lzma2) {
        /* one LZMA stream: lc/lp/pb, then the dictionary's size (a ring no bigger than the output needs) */
        uint32_t dict;
        if (propsLen < 5 || props[0] >= 9 * 5 * 5 || outLen > 0xFFFFFFFFu) {
            goto end;
        }
        z->lc = props[0] % 9;
        z->lp = (props[0] / 9) % 5;
        z->pb = props[0] / 45;
        if (z->lc + z->lp > 4) {
            goto end;
        }
        dict = (uint32_t)props[1] | ((uint32_t)props[2] << 8) | ((uint32_t)props[3] << 16) | ((uint32_t)props[4] << 24);
        if (dict > outLen) {
            dict = (uint32_t)outLen;
        }
        if (dict < 4096) {
            dict = 4096;
        }
        z->dict = (uint8_t*)malloc(dict);
        z->dictSize = dict;
        if (z->dict == NULL) {
            goto end;
        }
        lzmaResetState(z);
        ok = lzmaChunk(z, in, inLen, out, (uint32_t)outLen);
    } else {
        /* LZMA2's chunks, as in an .xz block */
        if (propsLen < 1 || !lzmaSetDict(z, props[0])) {
            goto end;
        }
        z->phase = 2;
        z->needDictReset = 1;
        z->needProps = 1;
        ok = lzmaDecode(z, in, inLen, out, outLen);
    }
end:
    lzmaFree(z);
    return ok;
}

/* ===================== VCDIFF ===================== */

enum { VC_NOOP = 0, VC_ADD = 1, VC_RUN = 2, VC_COPY = 3 };

typedef struct VcInst {
    uint8_t type1, size1, mode1, type2, size2, mode2;
} VcInst;

static VcInst sCodeTable[256] PORT_HOST_DATA;

static void vcTable(void) {
    int i = 0, mode, size, addSize, copySize;
    if (sCodeTable[1].type1 != 0) {
        return;
    }
    memset(sCodeTable, 0, sizeof(sCodeTable));
    sCodeTable[i++].type1 = VC_RUN; /* size 0 */
    for (size = 0; size <= 17; size++, i++) {
        sCodeTable[i].type1 = VC_ADD;
        sCodeTable[i].size1 = (uint8_t)size;
    }
    for (mode = 0; mode <= 8; mode++) {
        sCodeTable[i].type1 = VC_COPY;
        sCodeTable[i].size1 = 0;
        sCodeTable[i++].mode1 = (uint8_t)mode;
        for (size = 4; size <= 18; size++, i++) {
            sCodeTable[i].type1 = VC_COPY;
            sCodeTable[i].size1 = (uint8_t)size;
            sCodeTable[i].mode1 = (uint8_t)mode;
        }
    }
    for (mode = 0; mode <= 5; mode++) {
        for (addSize = 1; addSize <= 4; addSize++) {
            for (copySize = 4; copySize <= 6; copySize++, i++) {
                sCodeTable[i].type1 = VC_ADD;
                sCodeTable[i].size1 = (uint8_t)addSize;
                sCodeTable[i].type2 = VC_COPY;
                sCodeTable[i].size2 = (uint8_t)copySize;
                sCodeTable[i].mode2 = (uint8_t)mode;
            }
        }
    }
    for (mode = 6; mode <= 8; mode++) {
        for (addSize = 1; addSize <= 4; addSize++, i++) {
            sCodeTable[i].type1 = VC_ADD;
            sCodeTable[i].size1 = (uint8_t)addSize;
            sCodeTable[i].type2 = VC_COPY;
            sCodeTable[i].size2 = 4;
            sCodeTable[i].mode2 = (uint8_t)mode;
        }
    }
    for (mode = 0; mode <= 8; mode++, i++) {
        sCodeTable[i].type1 = VC_COPY;
        sCodeTable[i].size1 = 4;
        sCodeTable[i].mode1 = (uint8_t)mode;
        sCodeTable[i].type2 = VC_ADD;
        sCodeTable[i].size2 = 1;
    }
}

static int vcVarint(Cursor* c, uint64_t* out) {
    uint64_t v = 0;
    int i;
    for (i = 0; i < 10; i++) {
        const int b = curByte(c);
        if (b < 0) {
            return 0;
        }
        v = (v << 7) | (uint64_t)(b & 0x7F);
        if (!(b & 0x80)) {
            *out = v;
            return 1;
        }
    }
    return 0;
}

/* a varint inside a decoded section */
typedef struct Sect {
    const uint8_t* p;
    size_t len, at;
} Sect;

static int sectVarint(Sect* s, uint64_t* out) {
    uint64_t v = 0;
    int i;
    for (i = 0; i < 10; i++) {
        uint8_t b;
        if (s->at >= s->len) {
            return 0;
        }
        b = s->p[s->at++];
        v = (v << 7) | (uint64_t)(b & 0x7F);
        if (!(b & 0x80)) {
            *out = v;
            return 1;
        }
    }
    return 0;
}

static int vcProbe(const PortPatchReader* patch, PortPatchInfo* info, Cursor* c, char* why, size_t whySize) {
    uint8_t head[5];
    int ind;
    if (!curRead(c, head, 4) || memcmp(head, "\xD6\xC3\xC4", 3) != 0) {
        WHY("This isn't a patch file Paper Cut can read.");
        return 0;
    }
    (void)patch;
    if (head[3] != 0 && head[3] != 'S') {
        WHY("This patch was made in a newer format than Paper Cut reads.");
        return 0;
    }
    ind = curByte(c);
    if (ind < 0 || (ind & ~7)) {
        WHY("This patch is damaged (its header).");
        return 0;
    }
    if (ind & 1) {
        info->secondary = curByte(c);
    }
    if (ind & 2) {
        WHY("This patch uses its own instruction table, which Paper Cut doesn't read.");
        return 0;
    }
    if (ind & 4) {
        uint64_t n, k;
        if (!vcVarint(c, &n) || n > (1u << 20)) {
            WHY("This patch is damaged (its header).");
            return 0;
        }
        for (k = 0; k < n; k++) {
            const int b = curByte(c);
            if (b < 0) {
                WHY("This patch is damaged (its header).");
                return 0;
            }
            if (k + 1 < sizeof(info->name)) {
                info->name[k] = (char)(b >= 0x20 && b < 0x7F ? b : '/');
                info->name[k + 1] = '\0';
            }
        }
    }
    if (info->secondary != 0 && info->secondary != 2) {
        WHY("This patch was made with a compression Paper Cut doesn't read (%s). Ask for a copy made with the "
            "standard settings, or with no secondary compression.",
            info->secondary == 1 ? "DJW" : info->secondary == 16 ? "FGK" : "unknown");
        return 0;
    }
    /* the first window: does it carry a checksum? (read, then the cursor back on it) */
    {
        const uint64_t at = c->pos;
        const int win = curByte(c);
        info->windowChecksums = win >= 0 && (win & 4) != 0;
        c->pos = at;
        c->err = 0;
    }
    return 1;
}

typedef struct VcAddr {
    uint64_t near[4];
    int nextNear;
    uint64_t same[3 * 256];
} VcAddr;

static int vcAddr(VcAddr* a, Sect* addr, int mode, uint64_t here, uint64_t* out) {
    uint64_t v = 0;
    if (mode == 0) {
        if (!sectVarint(addr, &v)) {
            return 0;
        }
    } else if (mode == 1) {
        uint64_t d;
        if (!sectVarint(addr, &d) || d > here) {
            return 0;
        }
        v = here - d;
    } else if (mode < 6) {
        uint64_t d;
        if (!sectVarint(addr, &d)) {
            return 0;
        }
        v = a->near[mode - 2] + d;
    } else {
        if (addr->at >= addr->len) {
            return 0;
        }
        v = a->same[(mode - 6) * 256 + addr->p[addr->at++]];
    }
    a->near[a->nextNear] = v;
    a->nextNear = (a->nextNear + 1) % 4;
    a->same[v % (3 * 256)] = v;
    *out = v;
    return 1;
}

static int vcApply(const PortPatchReader* patch, const PortPatchReader* source, Out* o, PortPatchProgress progress,
                   void* user, char* why, size_t whySize) {
    PortPatchInfo info;
    Cursor c;
    Lzma* sec[3] = {NULL, NULL, NULL};
    uint8_t* win = NULL; /* the target window */
    uint8_t* sections = NULL;
    size_t sectionsCap = 0;
    uint8_t* decoded[3] = {NULL, NULL, NULL};
    size_t decodedCap[3] = {0, 0, 0};
    uint8_t* tmp = (uint8_t*)malloc(CHUNK);
    int ok = PORT_PATCH_FAILED, w;
    uint64_t windows = 0;

    memset(&info, 0, sizeof(info));
    vcTable();
    if (tmp == NULL || !curOpen(&c, patch, 0)) {
        WHY("Out of memory.");
        free(tmp);
        return PORT_PATCH_FAILED;
    }
    if (!vcProbe(patch, &info, &c, why, whySize)) {
        goto done;
    }
    for (w = 0; w < 3 && info.secondary == 2; w++) {
        sec[w] = (Lzma*)calloc(1, sizeof(Lzma));
        if (sec[w] == NULL) {
            WHY("Out of memory.");
            goto done;
        }
    }
    while (c.pos < c.end) {
        uint64_t segLen = 0, segPos = 0, encLen, tgtLen, lens[3];
        uint32_t want = 0;
        int ind, delta, k;
        Sect data, inst, addr;
        VcAddr cache;
        uint64_t made = 0;

        ind = curByte(&c);
        if (ind < 0 || (ind & ~7) || (ind & 3) == 3) {
            WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
            goto done;
        }
        if (ind & 3) {
            if (!vcVarint(&c, &segLen) || !vcVarint(&c, &segPos)) {
                WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
                goto done;
            }
            if (ind & 1) {
                if (segPos + segLen > source->size) {
                    WHY("This patch is for a bigger disc image than yours: it doesn't match your disc.");
                    goto done;
                }
            } else if (segPos + segLen > o->size) {
                WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
                goto done;
            }
        }
        if (!vcVarint(&c, &encLen) || !vcVarint(&c, &tgtLen) || tgtLen > (256u << 20)) {
            WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
            goto done;
        }
        delta = curByte(&c);
        if (delta < 0 || !vcVarint(&c, &lens[0]) || !vcVarint(&c, &lens[1]) || !vcVarint(&c, &lens[2])) {
            WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
            goto done;
        }
        if (ind & 4) {
            uint8_t b[4];
            if (!curRead(&c, b, 4)) {
                WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
                goto done;
            }
            want = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) | ((uint32_t)b[2] << 8) | b[3];
        }
        if (lens[0] + lens[1] + lens[2] > (512u << 20)) {
            WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
            goto done;
        }
        if (!grow(&sections, &sectionsCap, (size_t)(lens[0] + lens[1] + lens[2] + 1)) ||
            !curRead(&c, sections, (size_t)(lens[0] + lens[1] + lens[2]))) {
            WHY(c.err ? "This patch ends too soon: it's incomplete." : "Out of memory.");
            goto done;
        }
        {
            Sect* s[3] = {&data, &inst, &addr};
            size_t off = 0;
            for (k = 0; k < 3; k++) {
                s[k]->p = sections + off;
                s[k]->len = (size_t)lens[k];
                s[k]->at = 0;
                off += (size_t)lens[k];
                if (delta & (1 << k)) {
                    /* compressed: its decoded size, then the compressed bytes */
                    uint64_t size;
                    if (sec[k] == NULL || !sectVarint(s[k], &size) || size > (512u << 20) ||
                        !grow(&decoded[k], &decodedCap[k], (size_t)size + 1) ||
                        !lzmaDecode(sec[k], s[k]->p + s[k]->at, s[k]->len - s[k]->at, decoded[k], (size_t)size)) {
                        WHY("This patch is damaged (its compressed data, window %llu).", (unsigned long long)windows);
                        goto done;
                    }
                    s[k]->p = decoded[k];
                    s[k]->len = (size_t)size;
                    s[k]->at = 0;
                }
            }
        }
        free(win);
        win = (uint8_t*)malloc((size_t)tgtLen + 1);
        if (win == NULL) {
            WHY("Out of memory.");
            goto done;
        }
        memset(&cache, 0, sizeof(cache));
        while (inst.at < inst.len) {
            const VcInst* e = &sCodeTable[inst.p[inst.at++]];
            int half;
            for (half = 0; half < 2; half++) {
                const int type = half ? e->type2 : e->type1;
                uint64_t size = half ? e->size2 : e->size1;
                const int mode = half ? e->mode2 : e->mode1;
                if (type == VC_NOOP) {
                    continue;
                }
                if (size == 0 && !sectVarint(&inst, &size)) {
                    WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
                    goto done;
                }
                if (made + size > tgtLen) {
                    WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
                    goto done;
                }
                if (type == VC_ADD) {
                    if (data.at + size > data.len) {
                        WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
                        goto done;
                    }
                    memcpy(win + made, data.p + data.at, (size_t)size);
                    data.at += (size_t)size;
                    made += size;
                } else if (type == VC_RUN) {
                    if (data.at >= data.len) {
                        WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
                        goto done;
                    }
                    memset(win + made, data.p[data.at++], (size_t)size);
                    made += size;
                } else {
                    uint64_t a;
                    if (!vcAddr(&cache, &addr, mode, segLen + made, &a) || a >= segLen + made) {
                        WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
                        goto done;
                    }
                    while (size > 0) {
                        if (a < segLen) {
                            /* from the source segment (the disc, or the target made so far) */
                            uint64_t n = segLen - a < size ? segLen - a : size;
                            int got;
                            if (ind & 1) {
                                got = source->read(source->user, segPos + a, win + made, (size_t)n) == (int64_t)n;
                            } else {
                                got = outGet(o, segPos + a, win + made, (size_t)n);
                            }
                            if (!got) {
                                WHY("Your disc image couldn't be read.");
                                goto done;
                            }
                            made += n;
                            a += n;
                            size -= n;
                        } else {
                            /* from this window, maybe overlapping what it makes (a run) */
                            const uint64_t from = a - segLen;
                            uint64_t i;
                            for (i = 0; i < size; i++) {
                                win[made + i] = win[from + i];
                            }
                            made += size;
                            size = 0;
                        }
                    }
                }
            }
        }
        if (made != tgtLen) {
            WHY("This patch is damaged (window %llu).", (unsigned long long)windows);
            goto done;
        }
        if ((ind & 4) && adler32(win, (size_t)tgtLen) != want) {
            WHY(windows == 0 ? "This patch isn't for this disc image: what it makes doesn't match its checksum."
                             : "This patch doesn't match this disc image (a checksum differs partway).");
            goto done;
        }
        if (!outPut(o, win, (size_t)tgtLen)) {
            WHY("The new image couldn't be written (is the storage full?).");
            goto done;
        }
        windows++;
        if (progress != NULL && progress(user, c.pos, c.end)) {
            ok = PORT_PATCH_CANCELLED;
            goto done;
        }
    }
    ok = PORT_PATCH_OK;
done:
    for (w = 0; w < 3; w++) {
        lzmaFree(sec[w]);
        free(decoded[w]);
    }
    free(win);
    free(sections);
    free(tmp);
    curClose(&c);
    return ok;
}

/* ===================== BPS ===================== */

static int bpsNumber(Cursor* c, uint64_t* out) {
    uint64_t data = 0, shift = 1;
    int i;
    for (i = 0; i < 10; i++) {
        const int x = curByte(c);
        if (x < 0) {
            return 0;
        }
        data += (uint64_t)(x & 0x7F) * shift;
        if (x & 0x80) {
            *out = data;
            return 1;
        }
        shift <<= 7;
        data += shift;
    }
    return 0;
}

static uint32_t le32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static int bpsProbe(const PortPatchReader* patch, PortPatchInfo* info, char* why, size_t whySize) {
    Cursor c;
    uint64_t s, t;
    uint8_t foot[12];
    if (patch->size < 4 + 3 + 12 || !curOpen(&c, patch, 4)) {
        WHY("This patch is damaged (too short).");
        return 0;
    }
    if (!bpsNumber(&c, &s) || !bpsNumber(&c, &t)) {
        curClose(&c);
        WHY("This patch is damaged (its header).");
        return 0;
    }
    curClose(&c);
    if (patch->read(patch->user, patch->size - 12, foot, 12) != 12) {
        WHY("The patch file couldn't be read.");
        return 0;
    }
    info->sourceSize = (int64_t)s;
    info->targetSize = (int64_t)t;
    info->sourceCrc = le32(foot);
    info->targetCrc = le32(foot + 4);
    info->hasCrcs = 1;
    return 1;
}

static int bpsApply(const PortPatchReader* patch, const PortPatchReader* source, Out* o, PortPatchProgress progress,
                    void* user, char* why, size_t whySize) {
    PortPatchInfo info;
    Cursor c;
    uint64_t s, t, meta, srcRel = 0, tgtRel = 0;
    uint8_t* tmp;
    int ok = PORT_PATCH_FAILED;
    uint64_t steps = 0;
    memset(&info, 0, sizeof(info));
    if (!bpsProbe(patch, &info, why, whySize)) {
        return PORT_PATCH_FAILED;
    }
    if ((uint64_t)info.sourceSize != source->size) {
        WHY("This patch is for a disc image of another size: it doesn't match your disc.");
        return PORT_PATCH_FAILED;
    }
    tmp = (uint8_t*)malloc(CHUNK);
    if (tmp == NULL || !curOpen(&c, patch, 4)) {
        free(tmp);
        WHY("Out of memory.");
        return PORT_PATCH_FAILED;
    }
    c.end = patch->size - 12;
    if (!bpsNumber(&c, &s) || !bpsNumber(&c, &t) || !bpsNumber(&c, &meta) || meta > c.end - c.pos) {
        WHY("This patch is damaged (its header).");
        goto done;
    }
    c.pos += meta;
    while (c.pos < c.end) {
        uint64_t action, len;
        if (!bpsNumber(&c, &action)) {
            WHY("This patch is damaged.");
            goto done;
        }
        len = (action >> 2) + 1;
        if (o->size + len > t) {
            WHY("This patch is damaged (it makes more than it says).");
            goto done;
        }
        switch (action & 3) {
        case 0: /* SourceRead */
            if (!copySource(o, source, o->size, len, tmp)) {
                WHY("Your disc image couldn't be read, or the image couldn't be written.");
                goto done;
            }
            break;
        case 1: /* TargetRead */
            while (len > 0) {
                const size_t n = len < CHUNK ? (size_t)len : CHUNK;
                if (!curRead(&c, tmp, n) || !outPut(o, tmp, n)) {
                    WHY("This patch is damaged, or the image couldn't be written.");
                    goto done;
                }
                len -= n;
            }
            break;
        case 2: { /* SourceCopy */
            uint64_t d;
            if (!bpsNumber(&c, &d)) {
                WHY("This patch is damaged.");
                goto done;
            }
            if (d & 1) {
                if ((d >> 1) > srcRel) {
                    WHY("This patch is damaged.");
                    goto done;
                }
                srcRel -= d >> 1;
            } else {
                srcRel += d >> 1;
            }
            if (!copySource(o, source, srcRel, len, tmp)) {
                WHY("This patch is damaged, or your disc image couldn't be read.");
                goto done;
            }
            srcRel += len;
            break;
        }
        default: { /* TargetCopy: byte by byte, it may overlap what it makes */
            uint64_t d, i;
            if (!bpsNumber(&c, &d)) {
                WHY("This patch is damaged.");
                goto done;
            }
            if (d & 1) {
                if ((d >> 1) > tgtRel) {
                    WHY("This patch is damaged.");
                    goto done;
                }
                tgtRel -= d >> 1;
            } else {
                tgtRel += d >> 1;
            }
            if (tgtRel >= o->size) {
                WHY("This patch is damaged.");
                goto done;
            }
            /* in pieces no longer than the distance (so each read is of bytes already made) */
            i = 0;
            while (i < len) {
                const uint64_t dist = o->size - tgtRel;
                uint64_t n = len - i < dist ? len - i : dist;
                if (n > CHUNK) {
                    n = CHUNK;
                }
                if (!outGet(o, tgtRel, tmp, (size_t)n) || !outPut(o, tmp, (size_t)n)) {
                    WHY("The image couldn't be written or read back.");
                    goto done;
                }
                tgtRel += n;
                i += n;
            }
            break;
        }
        }
        if ((++steps & 0xFFF) == 0 && progress != NULL && progress(user, c.pos, c.end)) {
            ok = PORT_PATCH_CANCELLED;
            goto done;
        }
    }
    if (o->size != t) {
        WHY("This patch is damaged (it makes less than it says).");
        goto done;
    }
    ok = PORT_PATCH_OK;
done:
    free(tmp);
    curClose(&c);
    return ok;
}

/* ===================== IPS and PPF: the source copied, then bytes put over it ===================== */

static int copyWhole(const PortPatchReader* source, Out* o, PortPatchProgress progress, void* user, uint64_t total) {
    uint8_t* tmp = (uint8_t*)malloc(CHUNK);
    uint64_t at = 0;
    int ok = PORT_PATCH_OK;
    if (tmp == NULL) {
        return PORT_PATCH_FAILED;
    }
    while (at < source->size) {
        const uint64_t n = source->size - at < CHUNK ? source->size - at : CHUNK;
        if (!copySource(o, source, at, n, tmp)) {
            ok = PORT_PATCH_FAILED;
            break;
        }
        at += n;
        if (progress != NULL && progress(user, at, total)) {
            ok = PORT_PATCH_CANCELLED;
            break;
        }
    }
    free(tmp);
    return ok == PORT_PATCH_OK && outFlush(o) ? ok : ok == PORT_PATCH_OK ? PORT_PATCH_FAILED : ok;
}

/* writes bytes over the copy (after outFlush: straight to the writer) */
static int putAt(Out* o, uint64_t at, const void* data, size_t len) {
    if (!o->w->write(o->w->user, at, data, len)) {
        return 0;
    }
    if (at + len > o->size) {
        o->size = at + len;
    }
    return 1;
}

static int ipsApply(const PortPatchReader* patch, const PortPatchReader* source, Out* o, PortPatchProgress progress,
                    void* user, char* why, size_t whySize) {
    Cursor c;
    uint8_t* tmp;
    int r = copyWhole(source, o, progress, user, source->size + patch->size);
    if (r != PORT_PATCH_OK) {
        WHY(r == PORT_PATCH_FAILED ? "Your disc image couldn't be read, or the image couldn't be written." : "");
        return r;
    }
    tmp = (uint8_t*)malloc(0x10000);
    if (tmp == NULL || !curOpen(&c, patch, 5)) {
        free(tmp);
        WHY("Out of memory.");
        return PORT_PATCH_FAILED;
    }
    r = PORT_PATCH_FAILED;
    for (;;) {
        uint8_t h[5];
        uint32_t at, len;
        if (!curRead(&c, h, 3)) {
            WHY("This patch ends too soon: it's incomplete.");
            break;
        }
        if (memcmp(h, "EOF", 3) == 0) {
            uint8_t t[3];
            if (c.end - c.pos == 3 && curRead(&c, t, 3)) {
                const uint64_t newSize = ((uint64_t)t[0] << 16) | ((uint32_t)t[1] << 8) | t[2];
                o->size = newSize; /* (a truncation: the caller cuts the file there) */
            }
            r = PORT_PATCH_OK;
            break;
        }
        at = ((uint32_t)h[0] << 16) | ((uint32_t)h[1] << 8) | h[2];
        if (!curRead(&c, h, 2)) {
            WHY("This patch is damaged.");
            break;
        }
        len = ((uint32_t)h[0] << 8) | h[1];
        if (len == 0) {
            if (!curRead(&c, h, 3)) {
                WHY("This patch is damaged.");
                break;
            }
            len = ((uint32_t)h[0] << 8) | h[1];
            memset(tmp, h[2], len);
        } else if (!curRead(&c, tmp, len)) {
            WHY("This patch is damaged.");
            break;
        }
        if (!putAt(o, at, tmp, len)) {
            WHY("The new image couldn't be written (is the storage full?).");
            break;
        }
        if (progress != NULL && progress(user, source->size + c.pos, source->size + patch->size)) {
            r = PORT_PATCH_CANCELLED;
            break;
        }
    }
    free(tmp);
    curClose(&c);
    return r;
}

static int ppfProbe(const PortPatchReader* patch, PortPatchInfo* info, uint64_t* recordsAt, uint64_t* recordsEnd,
                    int* version, int* undo, int* imageType, char* why, size_t whySize) {
    uint8_t h[64];
    int i;
    if (patch->size < 60 || patch->read(patch->user, 0, h, 60) != 60 || memcmp(h, "PPF", 3) != 0) {
        WHY("This patch is damaged (its header).");
        return 0;
    }
    *version = h[3] - '0';
    for (i = 0; i < 50 && i + 1 < (int)sizeof(info->name); i++) {
        info->name[i] = (char)(h[6 + i] >= 0x20 && h[6 + i] < 0x7F ? h[6 + i] : ' ');
    }
    info->name[i] = '\0';
    while (i > 0 && info->name[i - 1] == ' ') {
        info->name[--i] = '\0';
    }
    *undo = 0;
    *imageType = 0;
    *recordsEnd = patch->size;
    if (*version == 1) {
        *recordsAt = 56;
    } else if (*version == 2) {
        info->sourceSize = le32(h + 56);
        info->blockCheck = 1;
        *recordsAt = 60 + 1024;
        if (patch->size >= 8) {
            uint8_t t[8];
            if (patch->read(patch->user, patch->size - 8, t, 8) == 8 && memcmp(t, ".DIZ", 4) == 0) {
                *recordsEnd = patch->size - (le32(t + 4) + 38);
            }
        }
    } else if (*version == 3) {
        *imageType = h[56];
        info->blockCheck = h[57] != 0;
        *undo = h[58] != 0;
        *recordsAt = 60 + (info->blockCheck ? 1024 : 0);
        if (patch->size >= 6) {
            uint8_t t[6];
            if (patch->read(patch->user, patch->size - 6, t, 6) == 6 && memcmp(t, ".DIZ", 4) == 0) {
                *recordsEnd = patch->size - (((uint32_t)t[4] | ((uint32_t)t[5] << 8)) + 18 + 16 + 2);
            }
        }
    } else {
        WHY("This patch was made in a newer format than Paper Cut reads.");
        return 0;
    }
    if (*recordsAt > *recordsEnd || *recordsEnd > patch->size) {
        WHY("This patch is damaged (its header).");
        return 0;
    }
    return 1;
}

static int ppfApply(const PortPatchReader* patch, const PortPatchReader* source, Out* o, PortPatchProgress progress,
                    void* user, char* why, size_t whySize) {
    PortPatchInfo info;
    uint64_t at, end;
    int version, undo, imageType, r;
    Cursor c;
    uint8_t buf[256];
    memset(&info, 0, sizeof(info));
    if (!ppfProbe(patch, &info, &at, &end, &version, &undo, &imageType, why, whySize)) {
        return PORT_PATCH_FAILED;
    }
    if (version == 2 && info.sourceSize > 0 && (uint64_t)info.sourceSize != source->size) {
        WHY("This patch is for a disc image of another size: it doesn't match your disc.");
        return PORT_PATCH_FAILED;
    }
    if (info.blockCheck) {
        uint8_t want[1024], have[1024];
        const uint64_t from = imageType == 1 ? 0x80A0 : 0x9320;
        if (patch->read(patch->user, 60, want, 1024) != 1024 ||
            source->read(source->user, from, have, 1024) != 1024 || memcmp(want, have, 1024) != 0) {
            WHY("This patch isn't for this disc image (its check of the disc doesn't match).");
            return PORT_PATCH_FAILED;
        }
    }
    r = copyWhole(source, o, progress, user, source->size + patch->size);
    if (r != PORT_PATCH_OK) {
        WHY(r == PORT_PATCH_FAILED ? "Your disc image couldn't be read, or the image couldn't be written." : "");
        return r;
    }
    if (!curOpen(&c, patch, at)) {
        WHY("Out of memory.");
        return PORT_PATCH_FAILED;
    }
    c.end = end;
    r = PORT_PATCH_OK;
    while (c.pos < c.end) {
        uint8_t h[8];
        uint64_t off;
        int len;
        const int width = version == 3 ? 8 : 4;
        if (!curRead(&c, h, (size_t)width)) {
            r = PORT_PATCH_FAILED;
            break;
        }
        off = le32(h);
        if (width == 8) {
            off |= (uint64_t)le32(h + 4) << 32;
        }
        len = curByte(&c);
        if (len < 0 || !curRead(&c, buf, (size_t)len)) {
            r = PORT_PATCH_FAILED;
            break;
        }
        if (undo) {
            c.pos += (uint64_t)len;
        }
        if (!putAt(o, off, buf, (size_t)len)) {
            WHY("The new image couldn't be written (is the storage full?).");
            r = PORT_PATCH_FAILED;
            curClose(&c);
            return r;
        }
    }
    if (r == PORT_PATCH_FAILED) {
        WHY("This patch is damaged.");
    }
    if (progress != NULL && r == PORT_PATCH_OK && progress(user, source->size + patch->size, source->size + patch->size)) {
        r = PORT_PATCH_CANCELLED;
    }
    curClose(&c);
    return r;
}

/* ===================== the entry points ===================== */

int portPatchDetect(const uint8_t* head, size_t len) {
    if (len >= 4 && head[0] == 0xD6 && head[1] == 0xC3 && head[2] == 0xC4) {
        return PORT_PATCH_VCDIFF;
    }
    if (len >= 4 && memcmp(head, "BPS1", 4) == 0) {
        return PORT_PATCH_BPS;
    }
    if (len >= 5 && memcmp(head, "PATCH", 5) == 0) {
        return PORT_PATCH_IPS;
    }
    if (len >= 5 && memcmp(head, "PPF", 3) == 0 && head[4] == '0' && head[3] >= '1' && head[3] <= '3') {
        return PORT_PATCH_PPF;
    }
    return PORT_PATCH_UNKNOWN;
}

int portPatchProbe(const PortPatchReader* patch, PortPatchInfo* info, char* why, size_t whySize) {
    uint8_t head[8] = {0};
    const int64_t got = patch->read(patch->user, 0, head, sizeof(head));
    memset(info, 0, sizeof(*info));
    info->sourceSize = info->targetSize = -1;
    if (got < 4) {
        WHY("The patch file couldn't be read, or it's empty.");
        return 0;
    }
    info->format = portPatchDetect(head, (size_t)got);
    switch (info->format) {
    case PORT_PATCH_VCDIFF: {
        Cursor c;
        int ok;
        if (!curOpen(&c, patch, 0)) {
            WHY("Out of memory.");
            return 0;
        }
        ok = vcProbe(patch, info, &c, why, whySize);
        curClose(&c);
        info->format = PORT_PATCH_VCDIFF;
        return ok;
    }
    case PORT_PATCH_BPS:
        return bpsProbe(patch, info, why, whySize);
    case PORT_PATCH_IPS:
        return 1;
    case PORT_PATCH_PPF: {
        uint64_t a, b;
        int v, u, t;
        return ppfProbe(patch, info, &a, &b, &v, &u, &t, why, whySize);
    }
    default:
        WHY("This isn't a patch file Paper Cut can read.");
        return 0;
    }
}

int portPatchApply(const PortPatchReader* patch, const PortPatchReader* source, const PortPatchWriter* target,
                   uint64_t* targetSize, PortPatchProgress progress, void* user, char* why, size_t whySize) {
    PortPatchInfo info;
    Out o;
    int r;
    if (why != NULL && whySize > 0) {
        why[0] = '\0';
    }
    if (!portPatchProbe(patch, &info, why, whySize)) {
        return PORT_PATCH_FAILED;
    }
    if (info.format == PORT_PATCH_BPS) {
        /* the source's CRC first: a wrong disc is said before anything is written */
        int ok = 0;
        const uint32_t crc = portPatchCrc32File(source, NULL, NULL, &ok);
        if (!ok) {
            WHY("Your disc image couldn't be read.");
            return PORT_PATCH_FAILED;
        }
        if (crc != info.sourceCrc) {
            WHY("This patch isn't for this disc image (it wants CRC-32 %08X, yours is %08X).", info.sourceCrc, crc);
            return PORT_PATCH_FAILED;
        }
    }
    memset(&o, 0, sizeof(o));
    o.w = target;
    o.buf = (uint8_t*)malloc(CHUNK);
    if (o.buf == NULL) {
        WHY("Out of memory.");
        return PORT_PATCH_FAILED;
    }
    switch (info.format) {
    case PORT_PATCH_VCDIFF:
        r = vcApply(patch, source, &o, progress, user, why, whySize);
        break;
    case PORT_PATCH_BPS:
        r = bpsApply(patch, source, &o, progress, user, why, whySize);
        break;
    case PORT_PATCH_IPS:
        r = ipsApply(patch, source, &o, progress, user, why, whySize);
        break;
    default:
        r = ppfApply(patch, source, &o, progress, user, why, whySize);
        break;
    }
    if (r == PORT_PATCH_OK && !outFlush(&o)) {
        WHY("The new image couldn't be written (is the storage full?).");
        r = PORT_PATCH_FAILED;
    }
    if (r == PORT_PATCH_OK && info.format == PORT_PATCH_BPS) {
        PortPatchReader back;
        int ok = 0;
        uint32_t crc;
        back.user = target->user;
        back.read = target->read;
        back.size = o.size;
        crc = portPatchCrc32File(&back, NULL, NULL, &ok);
        if (!ok || crc != info.targetCrc) {
            WHY("The patched image doesn't match the patch's checksum: the patch may be damaged.");
            r = PORT_PATCH_FAILED;
        }
    }
    free(o.buf);
    if (targetSize != NULL) {
        *targetSize = o.size;
    }
    return r;
}

/* ===================== GameCube images, file by file ===================== */

static uint32_t be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

typedef struct Fst {
    uint8_t* raw;   /* the FST: entries then names */
    uint32_t size;
    uint32_t count; /* entries */
    uint32_t dolAt, fstAt;
} Fst;

static int readFst(const PortPatchReader* img, Fst* f, char* why, size_t whySize) {
    uint8_t h[0x440];
    memset(f, 0, sizeof(*f));
    if (img->size < 0x2440 || img->read(img->user, 0, h, sizeof(h)) != (int64_t)sizeof(h) ||
        be32(h + 0x1C) != 0xC2339F3D) {
        WHY("This isn't a GameCube disc image.");
        return 0;
    }
    f->dolAt = be32(h + 0x420);
    f->fstAt = be32(h + 0x424);
    f->size = be32(h + 0x428);
    if (f->size < 12 || f->size > (64u << 20) || (uint64_t)f->fstAt + f->size > img->size) {
        WHY("This GameCube disc image's file table is damaged.");
        return 0;
    }
    f->raw = (uint8_t*)malloc(f->size + 1);
    if (f->raw == NULL || img->read(img->user, f->fstAt, f->raw, f->size) != (int64_t)f->size) {
        free(f->raw);
        f->raw = NULL;
        WHY("The disc image couldn't be read.");
        return 0;
    }
    f->raw[f->size] = 0;
    f->count = be32(f->raw + 8);
    if (f->count == 0 || (uint64_t)f->count * 12 > f->size) {
        free(f->raw);
        f->raw = NULL;
        WHY("This GameCube disc image's file table is damaged.");
        return 0;
    }
    return 1;
}

/* every file's full path, by entry ("" for directories); NULL if out of memory or damaged */
static char** fstPaths(const Fst* f) {
    char** paths = (char**)calloc(f->count, sizeof(char*));
    uint32_t* dirEnd = (uint32_t*)calloc(f->count + 1, sizeof(uint32_t));
    char** dirName = (char**)calloc(f->count + 1, sizeof(char*));
    int depth = 0;
    uint32_t i;
    const char* names = (const char*)f->raw + f->count * 12;
    const uint32_t namesLen = f->size - f->count * 12;
    if (paths == NULL || dirEnd == NULL || dirName == NULL) {
        free(paths);
        free(dirEnd);
        free(dirName);
        return NULL;
    }
    dirEnd[0] = f->count;
    dirName[0] = (char*)"";
    for (i = 1; i < f->count; i++) {
        const uint8_t* e = f->raw + i * 12;
        const uint32_t nameOff = be32(e) & 0xFFFFFF;
        const char* name = nameOff < namesLen ? names + nameOff : "";
        char* full;
        size_t len;
        while (depth > 0 && i >= dirEnd[depth]) {
            free(dirName[depth]);
            depth--;
        }
        len = strlen(dirName[depth]) + 1 + strlen(name) + 1;
        full = (char*)malloc(len);
        if (full == NULL) {
            break;
        }
        snprintf(full, len, "%s/%s", dirName[depth], name);
        if (e[0] != 0) {
            const uint32_t next = be32(e + 8);
            if (next <= i || next > f->count || depth + 1 > (int)f->count) {
                free(full);
                break;
            }
            depth++;
            dirEnd[depth] = next;
            dirName[depth] = full;
            paths[i] = NULL;
        } else {
            paths[i] = full;
        }
    }
    while (depth > 0) {
        free(dirName[depth--]);
    }
    free(dirEnd);
    free(dirName);
    return paths;
}

static void freePaths(char** p, uint32_t n) {
    uint32_t i;
    for (i = 0; p != NULL && i < n; i++) {
        free(p[i]);
    }
    free(p);
}

static int lowerEq(const char* a, const char* b) {
    for (; *a != '\0' && *b != '\0'; a++, b++) {
        const char x = (char)(*a >= 'A' && *a <= 'Z' ? *a + 32 : *a);
        const char y = (char)(*b >= 'A' && *b <= 'Z' ? *b + 32 : *b);
        if (x != y) {
            return 0;
        }
    }
    return *a == *b;
}

/* two ranges of two images equal? (-1: a read failed) */
static int sameBytes(const PortPatchReader* a, uint64_t aAt, const PortPatchReader* b, uint64_t bAt, uint64_t len,
                     uint8_t* bufA, uint8_t* bufB) {
    while (len > 0) {
        const size_t n = len < CHUNK ? (size_t)len : CHUNK;
        if (a->read(a->user, aAt, bufA, n) != (int64_t)n || b->read(b->user, bAt, bufB, n) != (int64_t)n) {
            return -1;
        }
        if (memcmp(bufA, bufB, n) != 0) {
            return 0;
        }
        aAt += n;
        bAt += n;
        len -= n;
    }
    return 1;
}

int portDiscListFiles(const PortPatchReader* image, PortDiscFileFn onFile, void* user, char* why, size_t whySize) {
    Fst f;
    char** paths;
    uint32_t i;
    int r = PORT_PATCH_OK;
    if (!readFst(image, &f, why, whySize)) {
        return PORT_PATCH_FAILED;
    }
    paths = fstPaths(&f);
    if (paths == NULL) {
        free(f.raw);
        WHY("Out of memory.");
        return PORT_PATCH_FAILED;
    }
    for (i = 1; i < f.count; i++) {
        const uint8_t* e = f.raw + i * 12;
        if (paths[i] != NULL && onFile(user, paths[i], be32(e + 4), be32(e + 8)) != 0) {
            r = PORT_PATCH_CANCELLED;
            break;
        }
    }
    freePaths(paths, f.count);
    free(f.raw);
    return r;
}

int portDiscReadId(const PortPatchReader* image, char out[7]) {
    memset(out, 0, 7);
    return image->size >= 6 && image->read(image->user, 0, out, 6) == 6;
}

int portDiscDiff(const PortPatchReader* source, const PortPatchReader* target, PortDiscFileFn onFile, void* user,
                 unsigned* system, int* removed, PortPatchProgress progress, void* progressUser, char* why,
                 size_t whySize) {
    Fst s, t;
    char** sp = NULL;
    char** tp = NULL;
    uint8_t* a = NULL;
    uint8_t* b = NULL;
    uint32_t i, j;
    int r = PORT_PATCH_FAILED;
    uint64_t total = 0, done = 0;
    *system = 0;
    *removed = 0;
    if (!readFst(source, &s, why, whySize)) {
        return PORT_PATCH_FAILED;
    }
    if (!readFst(target, &t, why, whySize)) {
        free(s.raw);
        return PORT_PATCH_FAILED;
    }
    a = (uint8_t*)malloc(CHUNK);
    b = (uint8_t*)malloc(CHUNK);
    sp = fstPaths(&s);
    tp = fstPaths(&t);
    if (a == NULL || b == NULL || sp == NULL || tp == NULL) {
        WHY("Out of memory.");
        goto done;
    }
    /* the parts outside the file system: the header (its ID apart), bi2, the apploader, main.dol */
    {
        uint8_t ha[0x440], hb[0x440];
        if (source->read(source->user, 0, ha, sizeof(ha)) != (int64_t)sizeof(ha) ||
            target->read(target->user, 0, hb, sizeof(hb)) != (int64_t)sizeof(hb)) {
            WHY("The disc image couldn't be read.");
            goto done;
        }
        if (memcmp(ha, hb, 6) != 0) {
            *system |= PORT_DISC_ID;
        }
        /* (the FST's place and size are expected to move) */
        if (memcmp(ha + 6, hb + 6, 0x424 - 6) != 0 || memcmp(ha + 0x42C, hb + 0x42C, sizeof(ha) - 0x42C) != 0) {
            *system |= PORT_DISC_HEADER;
        }
        if (sameBytes(source, 0x440, target, 0x440, 0x2000, a, b) == 0) {
            *system |= PORT_DISC_BI2;
        }
        {
            /* the apploader: a 0x20-byte header (its code's and trailer's sizes at 0x14 and 0x18), then them */
            uint8_t la[0x20], lb[0x20];
            if (source->read(source->user, 0x2440, la, 0x20) != 0x20 ||
                target->read(target->user, 0x2440, lb, 0x20) != 0x20) {
                WHY("The disc image couldn't be read.");
                goto done;
            }
            {
                const uint64_t len = 0x20 + (uint64_t)be32(la + 0x14) + be32(la + 0x18);
                if (memcmp(la, lb, 0x20) != 0 || 0x2440 + len > source->size || 0x2440 + len > target->size ||
                    sameBytes(source, 0x2440, target, 0x2440, len, a, b) != 1) {
                    *system |= PORT_DISC_APPLOADER;
                }
            }
        }
        {
            /* main.dol: its size from its header's sections */
            uint8_t da[0x100], db[0x100];
            if (source->read(source->user, s.dolAt, da, sizeof(da)) == (int64_t)sizeof(da) &&
                target->read(target->user, t.dolAt, db, sizeof(db)) == (int64_t)sizeof(db)) {
                uint32_t sizeA = 0x100, sizeB = 0x100, k;
                for (k = 0; k < 18; k++) {
                    const uint32_t ea = be32(da + k * 4) + be32(da + 0x90 + k * 4);
                    const uint32_t eb = be32(db + k * 4) + be32(db + 0x90 + k * 4);
                    if (ea > sizeA && be32(da + 0x90 + k * 4) != 0) {
                        sizeA = ea;
                    }
                    if (eb > sizeB && be32(db + 0x90 + k * 4) != 0) {
                        sizeB = eb;
                    }
                }
                if (sizeA != sizeB || (uint64_t)s.dolAt + sizeA > source->size ||
                    (uint64_t)t.dolAt + sizeB > target->size ||
                    sameBytes(source, s.dolAt, target, t.dolAt, sizeA, a, b) != 1) {
                    *system |= PORT_DISC_DOL;
                }
            }
        }
    }
    for (i = 1; i < t.count; i++) {
        if (tp[i] != NULL) {
            total += be32(t.raw + i * 12 + 8);
        }
    }
    for (i = 1; i < t.count; i++) {
        const uint8_t* te = t.raw + i * 12;
        uint32_t tAt, tLen;
        int same = 0;
        if (tp[i] == NULL) {
            continue;
        }
        tAt = be32(te + 4);
        tLen = be32(te + 8);
        if ((uint64_t)tAt + tLen > target->size) {
            WHY("The patched image's file table is damaged.");
            goto done;
        }
        for (j = 1; j < s.count; j++) {
            if (sp[j] != NULL && lowerEq(sp[j], tp[i])) {
                const uint8_t* se = s.raw + j * 12;
                if (be32(se + 8) == tLen) {
                    same = sameBytes(source, be32(se + 4), target, tAt, tLen, a, b);
                    if (same < 0) {
                        WHY("The disc image couldn't be read.");
                        goto done;
                    }
                }
                break;
            }
        }
        if (!same && onFile(user, tp[i], tAt, tLen)) {
            r = PORT_PATCH_CANCELLED;
            WHY("Stopped.");
            goto done;
        }
        done += tLen;
        if (progress != NULL && progress(progressUser, done, total)) {
            r = PORT_PATCH_CANCELLED;
            goto done;
        }
    }
    for (j = 1; j < s.count; j++) {
        int found = 0;
        if (sp[j] == NULL) {
            continue;
        }
        for (i = 1; i < t.count && !found; i++) {
            found = tp[i] != NULL && lowerEq(sp[j], tp[i]);
        }
        if (!found) {
            (*removed)++;
        }
    }
    r = PORT_PATCH_OK;
done:
    freePaths(sp, s.count);
    freePaths(tp, t.count);
    free(s.raw);
    free(t.raw);
    free(a);
    free(b);
    return r;
}
