/* BRSTM streams (port/include/port/brstm.h): parsed and decoded from the format's public description (WiiBrew,
 * "BRSTM file"). Paper Cut's own code. Big-endian throughout; DSP-ADPCM is the GameCube's and the Wii's. */
#include "port/brstm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCK 0x40000u

typedef struct Chan {
    short coefs[16];
    short hist1, hist2;
    short init1, init2; /* the history before the first sample */
    short loop1, loop2; /* the history just before the loop's first sample */
    unsigned char* block;
    short* blockHist; /* each block's starting history (two per block) as decoded, where known (Brstm.known) */
} Chan;

struct Brstm {
    BrstmReadFn read;
    void* user;
    BrstmInfo info;
    int used; /* channels decoded: 1 or 2 */
    uint32_t dataAt, blocks, blockSize, blockSamples, lastSize, lastSamples, lastPadded;
    unsigned char* known; /* per block: its starting history is in each Chan's blockHist */
    Chan ch[2];
    uint32_t block;     /* the block loaded, or ~0 */
    uint32_t pos;       /* the next frame */
};

static uint32_t be32(const unsigned char* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

static uint16_t be16(const unsigned char* p) {
    return (uint16_t)((p[0] << 8) | p[1]);
}

static int readAll(Brstm* b, uint64_t off, void* buf, size_t n) {
    return b->read(b->user, off, buf, n) == n;
}

void brstmDspFrame(const unsigned char* in, const short* coefs, short* hist1, short* hist2, short* out, int count) {
    const int scale = 1 << (in[0] & 0xF);
    const int ci = (in[0] >> 4) & 7;
    const int c1 = coefs[ci * 2], c2 = coefs[ci * 2 + 1];
    int i;
    for (i = 0; i < count && i < 14; i++) {
        int nib = (i & 1) ? in[1 + i / 2] & 0xF : in[1 + i / 2] >> 4;
        int v;
        if (nib >= 8) {
            nib -= 16;
        }
        v = ((nib * scale) << 11) + 1024 + c1 * *hist1 + c2 * *hist2;
        v >>= 11;
        v = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
        *hist2 = *hist1;
        *hist1 = (short)v;
        out[i] = (short)v;
    }
}

Brstm* brstmOpen(BrstmReadFn read, void* user, BrstmInfo* info, char* why, size_t whySize) {
    unsigned char h[0x40], head[0x2000];
    Brstm* b;
    uint32_t headAt, headSize, s1, s3, i;
#define FAIL(msg)                                   \
    do {                                            \
        if (why != NULL && whySize > 0) {           \
            snprintf(why, whySize, "%s", msg);      \
        }                                           \
        free(b);                                    \
        return NULL;                                \
    } while (0)
    b = (Brstm*)calloc(1, sizeof(Brstm));
    if (b == NULL) {
        return NULL;
    }
    b->read = read;
    b->user = user;
    b->block = ~0u;
    if (!readAll(b, 0, h, sizeof(h))) {
        FAIL("too short");
    }
    if (memcmp(h, "RSTM", 4) != 0 || be16(h + 4) != 0xFEFF) {
        FAIL("not a BRSTM");
    }
    headAt = be32(h + 0x10);
    headSize = be32(h + 0x14);
    if (headSize < 0x40 || headSize > sizeof(head) || !readAll(b, headAt, head, headSize) || memcmp(head, "HEAD", 4) != 0) {
        FAIL("no HEAD");
    }
    /* three references (marker, offset from HEAD+8): the stream, its tracks, its channels */
    if (be32(head + 8 + 4) > headSize - 8 || be32(head + 8 + 20) > headSize - 8) {
        FAIL("HEAD too short");
    }
    s1 = 8 + be32(head + 8 + 4);
    s3 = 8 + be32(head + 8 + 20);
    if (s1 > headSize - 0x34 || s3 > headSize - 4) {
        FAIL("HEAD too short");
    }
    {
        const unsigned char* s = head + s1;
        b->info.codec = s[0];
        b->info.loops = s[1];
        b->info.channels = s[2];
        b->info.rate = be16(s + 4);
        b->info.loopStart = be32(s + 8);
        b->info.length = be32(s + 12);
        b->dataAt = be32(s + 16);
        b->blocks = be32(s + 20);
        b->blockSize = be32(s + 24);
        b->blockSamples = be32(s + 28);
        b->lastSize = be32(s + 32);
        b->lastSamples = be32(s + 36);
        b->lastPadded = be32(s + 40);
    }
    if (b->info.codec > 2) {
        FAIL("an unknown codec");
    }
    if (b->info.channels < 1 || b->info.channels > 16 || b->blocks == 0 || b->blocks > 0x100000u ||
        b->blockSize == 0 || b->blockSize > MAX_BLOCK || b->lastPadded > MAX_BLOCK || b->blockSamples == 0 ||
        b->info.rate == 0) {
        FAIL("a stream with no data");
    }
    {
        const uint32_t maxAlloc = b->blockSize > b->lastPadded ? b->blockSize : b->lastPadded;
        const uint64_t needBytes = b->info.codec == 2   ? (((uint64_t)b->blockSamples + 13) / 14) * 8
                                   : b->info.codec == 1 ? (uint64_t)b->blockSamples * 2
                                                        : (uint64_t)b->blockSamples;
        if (needBytes > b->blockSize || needBytes > maxAlloc) {
            FAIL("bad block sample count");
        }
    }
    if (b->info.loopStart >= b->info.length) {
        b->info.loops = 0;
    }
    b->used = b->info.channels >= 2 ? 2 : 1;
    if (head[s3] < b->used || (uint64_t)s3 + 4 + (uint64_t)b->used * 8 > headSize) {
        FAIL("fewer channels than it says");
    }
    for (i = 0; i < (uint32_t)b->used; i++) {
        const uint32_t refOff = be32(head + s3 + 4 + i * 8 + 4);
        uint32_t ref;
        uint32_t atOff;
        uint32_t at;
        int k;
        b->ch[i].block = (unsigned char*)malloc(b->blockSize > b->lastPadded ? b->blockSize : b->lastPadded);
        if (b->ch[i].block == NULL) {
            free(b->ch[0].block);
            FAIL("out of memory");
        }
        if (b->info.codec != 2) {
            continue;
        }
        if (refOff > headSize - 8) {
            free(b->ch[0].block);
            free(b->ch[1].block);
            FAIL("a channel past HEAD");
        }
        ref = 8 + refOff;
        if (ref > headSize - 8) {
            free(b->ch[0].block);
            free(b->ch[1].block);
            FAIL("a channel past HEAD");
        }
        atOff = be32(head + ref + 4);
        if (atOff > headSize - 8) {
            free(b->ch[0].block);
            free(b->ch[1].block);
            FAIL("a channel past HEAD");
        }
        at = 8 + atOff;
        if (at > headSize - 0x2E) {
            free(b->ch[0].block);
            free(b->ch[1].block);
            FAIL("a channel past HEAD");
        }
        for (k = 0; k < 16; k++) {
            b->ch[i].coefs[k] = (short)be16(head + at + k * 2);
        }
        b->ch[i].hist1 = (short)be16(head + at + 0x24);
        b->ch[i].hist2 = (short)be16(head + at + 0x26);
        b->ch[i].init1 = b->ch[i].hist1;
        b->ch[i].init2 = b->ch[i].hist2;
        b->ch[i].loop1 = (short)be16(head + at + 0x2A);
        b->ch[i].loop2 = (short)be16(head + at + 0x2C);
    }
    if (b->info.codec == 2) {
        /* The seek history. ADPC is no help: its entries are one every 1024 samples (not a block's), and even there
           they are the encoder's samples, not the decode's (btl_boss_stg1_22k_lp: entry 1 is 15001, 10568 where the
           decode has 15202, 10857), so a seek from it opened on wrong history: a transient for the first
           milliseconds. Each block's starting history is kept as decoded instead (block 0's is the header's), and
           a seek decodes on from the nearest one known (or the loop start's) to its frame. */
        b->known = (unsigned char*)calloc(b->blocks, 1);
        for (i = 0; i < (uint32_t)b->used; i++) {
            b->ch[i].blockHist = (short*)calloc((size_t)b->blocks * 2, sizeof(short));
        }
        if (b->known == NULL || b->ch[0].blockHist == NULL || (b->used == 2 && b->ch[1].blockHist == NULL)) {
            free(b->known);
            for (i = 0; i < (uint32_t)b->used; i++) {
                free(b->ch[i].block);
                free(b->ch[i].blockHist);
            }
            FAIL("out of memory");
        }
        for (i = 0; i < (uint32_t)b->used; i++) {
            b->ch[i].blockHist[0] = b->ch[i].init1;
            b->ch[i].blockHist[1] = b->ch[i].init2;
        }
        b->known[0] = 1;
    }
    if (info != NULL) {
        *info = b->info;
    }
    return b;
#undef FAIL
}

static int loadBlock(Brstm* b, uint32_t block) {
    const int last = block + 1 == b->blocks;
    const uint32_t size = last ? b->lastPadded : b->blockSize;
    const uint64_t base = (uint64_t)b->dataAt + (uint64_t)block * b->blockSize * (uint32_t)b->info.channels;
    int c;
    for (c = 0; c < b->used; c++) {
        if (!readAll(b, base + (uint64_t)c * size, b->ch[c].block, last ? (b->lastSize < size ? b->lastSize : size) : size)) {
            return 0;
        }
    }
    b->block = block;
    return 1;
}

/* the next frame of each channel used into out (one per channel) */
static int decodeOne(Brstm* b, short* out) {
    const uint32_t block = b->pos / b->blockSamples;
    const uint32_t s = b->pos % b->blockSamples;
    int c;
    if (b->pos >= b->info.length || block >= b->blocks) {
        return 0;
    }
    if (block != b->block && !loadBlock(b, block)) {
        return 0;
    }
    if (s == 0 && b->known != NULL && !b->known[block]) {
        for (c = 0; c < b->used; c++) {
            b->ch[c].blockHist[block * 2] = b->ch[c].hist1;
            b->ch[c].blockHist[block * 2 + 1] = b->ch[c].hist2;
        }
        b->known[block] = 1;
    }
    for (c = 0; c < b->used; c++) {
        Chan* ch = &b->ch[c];
        if (b->info.codec == 2) {
            unsigned char frame[8];
            memcpy(frame, ch->block + (s / 14) * 8, 8);
            /* one sample: its nibble moved to the frame's first place */
            {
                const int i = (int)(s % 14);
                const unsigned char byte = frame[1 + i / 2];
                frame[1] = (unsigned char)(((i & 1) ? byte & 0xF : byte >> 4) << 4);
            }
            brstmDspFrame(frame, ch->coefs, &ch->hist1, &ch->hist2, &out[c], 1);
        } else if (b->info.codec == 1) {
            out[c] = (short)be16(ch->block + s * 2);
        } else {
            out[c] = (short)((signed char)ch->block[s] * 256);
        }
    }
    b->pos++;
    return 1;
}

int brstmRead(Brstm* b, short* out, int frames) {
    int n = 0;
    short one[2];
    while (n < frames && decodeOne(b, one)) {
        out[n * 2] = one[0];
        out[n * 2 + 1] = b->used == 2 ? one[1] : one[0];
        n++;
    }
    return n;
}

/* on to frame from pos (the history right for pos): whole 14-sample frames where it can, each block's starting
   history kept on the way (decodeOne) */
static int skipTo(Brstm* b, uint32_t frame) {
    short drop[2];
    while (b->pos < frame) {
        const uint32_t block = b->pos / b->blockSamples;
        const uint32_t s = b->pos % b->blockSamples;
        const uint32_t inBlock = block + 1 == b->blocks ? b->lastSamples : b->blockSamples;
        if (s != 0 && s % 14 == 0 && b->pos + 14 <= frame && s + 14 <= inBlock && block == b->block) {
            int c;
            for (c = 0; c < b->used; c++) {
                short out[14];
                brstmDspFrame(b->ch[c].block + (s / 14) * 8, b->ch[c].coefs, &b->ch[c].hist1, &b->ch[c].hist2, out,
                              14);
            }
            b->pos += 14;
        } else if (!decodeOne(b, drop)) {
            return 0;
        }
    }
    return 1;
}

int brstmSeek(Brstm* b, unsigned frame) {
    uint32_t block, from;
    int c;
    if (frame > b->info.length) {
        return 0;
    }
    if (b->info.codec != 2) {
        b->pos = frame;
        return 1;
    }
    if (b->info.loops && frame == b->info.loopStart) {
        for (c = 0; c < b->used; c++) {
            b->ch[c].hist1 = b->ch[c].loop1;
            b->ch[c].hist2 = b->ch[c].loop2;
        }
        b->pos = frame;
        return 1;
    }
    /* the nearest place before frame whose history is the decode's: a block's start already decoded through, the
       loop start (its history is the header's, the decode's own there), or where it is now */
    block = frame / b->blockSamples;
    if (block >= b->blocks) {
        block = b->blocks - 1;
    }
    while (block > 0 && !b->known[block]) {
        block--;
    }
    from = block * b->blockSamples;
    if (b->pos <= frame && b->pos >= from) {
        from = b->pos; /* (on from here: its history is right) */
    } else if (b->info.loops && b->info.loopStart <= frame && b->info.loopStart > from) {
        for (c = 0; c < b->used; c++) {
            b->ch[c].hist1 = b->ch[c].loop1;
            b->ch[c].hist2 = b->ch[c].loop2;
        }
        b->pos = from = b->info.loopStart;
    } else {
        for (c = 0; c < b->used; c++) {
            b->ch[c].hist1 = b->ch[c].blockHist[block * 2];
            b->ch[c].hist2 = b->ch[c].blockHist[block * 2 + 1];
        }
        b->pos = from;
    }
    return skipTo(b, frame) && b->pos == frame;
}

void brstmClose(Brstm* b) {
    if (b != NULL) {
        free(b->ch[0].block);
        free(b->ch[1].block);
        free(b->ch[0].blockHist);
        free(b->ch[1].blockHist);
        free(b->known);
        free(b);
    }
}
