/* Host unit test for the Switch remake's music containers (port/include/port/nx_audio.h) and its track map
 * (port/include/port/remake_tracks.h), with no remake data: every file here is made up in memory from the public
 * format notes (BFSTM in both byte orders, BWAV, BARS with AMTA names and CRC-32 hashes), its samples a pattern
 * this test knows (PCM16 counters, DSP-ADPCM frames with zero or unit coefficients), so what decodes can be checked
 * sample by sample, block by block, across the last (padded) block and through a loop. Nothing of the remake's
 * is in it. */
#include "port/nx_audio.h"
#include "port/remake_tracks.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int sFailures, sChecks;
#define CHECK(c)                                                                  \
    do {                                                                          \
        sChecks++;                                                                \
        if (!(c)) {                                                               \
            sFailures++;                                                          \
            fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #c); \
        }                                                                         \
    } while (0)

/* ---- Writing bytes ---- */

typedef struct Buf {
    unsigned char* p;
    size_t size, cap;
    int be;
} Buf;

static void need(Buf* b, size_t at) {
    if (at > b->cap) {
        size_t cap = b->cap ? b->cap : 256;
        while (cap < at) {
            cap *= 2;
        }
        b->p = realloc(b->p, cap);
        memset(b->p + b->cap, 0, cap - b->cap);
        b->cap = cap;
    }
    if (at > b->size) {
        b->size = at;
    }
}

static void w8(Buf* b, size_t at, unsigned v) {
    need(b, at + 1);
    b->p[at] = (unsigned char)v;
}

static void w16(Buf* b, size_t at, unsigned v) {
    need(b, at + 2);
    if (b->be) {
        b->p[at] = (unsigned char)(v >> 8);
        b->p[at + 1] = (unsigned char)v;
    } else {
        b->p[at] = (unsigned char)v;
        b->p[at + 1] = (unsigned char)(v >> 8);
    }
}

static void w32(Buf* b, size_t at, unsigned v) {
    if (b->be) {
        w16(b, at, v >> 16);
        w16(b, at + 2, v & 0xFFFF);
    } else {
        w16(b, at, v & 0xFFFF);
        w16(b, at + 2, v >> 16);
    }
}

static void wtag(Buf* b, size_t at, const char* tag) {
    need(b, at + 4);
    memcpy(b->p + at, tag, 4);
}

static void wbom(Buf* b, size_t at) {
    need(b, at + 2);
    b->p[at] = b->be ? 0xFE : 0xFF;
    b->p[at + 1] = b->be ? 0xFF : 0xFE;
}

/* ---- The patterns ---- */

/* PCM16: channel c's sample at frame i */
static short pcmAt(int c, unsigned i) {
    return (short)(c == 0 ? (int)(i % 30000) : -(int)(i % 30000) - 1);
}

/* DSP-ADPCM, channel c: frame f's header (predictor 0 with zero coefficients, or predictor 1 = (2048, 0), a unit
   step from the last sample, every third frame) and nibble j */
static unsigned dspHeader(int c, unsigned f) {
    return ((f % 3 == 2) ? 0x10u : 0x00u) | (unsigned)(c + 2);
}

static int dspNibble(int c, unsigned f, unsigned j) {
    return (int)((f * 5 + j * 3 + (unsigned)c) % 16) - 8;
}

/* what a DSP-ADPCM decoder must give for channel c, frames 0..n (the reference: the format's own equation) */
static void dspExpect(int c, unsigned n, short* out) {
    int h1 = 0, h2 = 0;
    unsigned i;
    for (i = 0; i < n; i++) {
        const unsigned f = i / 14, j = i % 14;
        const unsigned h = dspHeader(c, f);
        const int scale = 1 << (h & 0xF);
        const int c1 = (h >> 4) == 1 ? 2048 : 0;
        int v = (dspNibble(c, f, j) * scale * 2048 + 1024 + c1 * h1) >> 11;
        v = v > 32767 ? 32767 : v < -32768 ? -32768 : v;
        h2 = h1;
        h1 = v;
        out[i] = (short)v;
    }
    (void)h2;
}

/* channel c's samples i0.. (n of them) of a stream, packed at b->p + at */
static void packChannel(Buf* b, size_t at, int codec, int c, unsigned i0, unsigned n) {
    unsigned i;
    if (codec == NX_CODEC_PCM16) {
        for (i = 0; i < n; i++) {
            w16(b, at + i * 2, (unsigned short)pcmAt(c, i0 + i));
        }
        return;
    }
    /* DSP-ADPCM: i0 is a frame boundary (blocks hold whole frames) */
    for (i = 0; i < n; i += 14) {
        const unsigned f = (i0 + i) / 14, off = (unsigned)at + i / 14 * 8;
        unsigned j;
        w8(b, off, dspHeader(c, f));
        for (j = 0; j < 14; j += 2) {
            w8(b, off + 1 + j / 2, (unsigned)(((dspNibble(c, f, j) & 0xF) << 4) | (dspNibble(c, f, j + 1) & 0xF)));
        }
    }
}

static unsigned packedBytes(int codec, unsigned n) {
    return codec == NX_CODEC_PCM16 ? n * 2 : (n + 13) / 14 * 8;
}

/* coefficients: predictor 1 = (2048, 0), the rest 0 */
static void writeCoefs(Buf* b, size_t at) {
    int k;
    for (k = 0; k < 16; k++) {
        w16(b, at + k * 2, k == 2 ? 2048 : 0);
    }
}

/* ---- The files ---- */

/* a BWAV: chans channels of frames, the codec's (0 PCM16, 1 DSP-ADPCM in its own numbering), a loop */
static Buf makeBwav(int codec, int chans, unsigned frames, unsigned loopStart, unsigned loopEnd, int prefetch) {
    Buf b = {0};
    size_t at;
    int c;
    b.be = 0;
    wtag(&b, 0, "BWAV");
    wbom(&b, 4);
    w16(&b, 6, 1);
    w32(&b, 8, 0x12345678u);
    w16(&b, 0x0C, (unsigned)prefetch);
    w16(&b, 0x0E, (unsigned)chans);
    at = 0x10 + (size_t)chans * 0x4C;
    at = (at + 0x3F) & ~(size_t)0x3F;
    for (c = 0; c < chans; c++) {
        const size_t ci = 0x10 + (size_t)c * 0x4C;
        w16(&b, ci, codec == NX_CODEC_PCM16 ? 0 : 1);
        w16(&b, ci + 2, 0);
        w32(&b, ci + 4, 48000);
        w32(&b, ci + 8, prefetch ? frames * 10 : frames);
        w32(&b, ci + 0x0C, frames);
        writeCoefs(&b, ci + 0x10);
        w32(&b, ci + 0x30, (unsigned)at);
        w32(&b, ci + 0x34, (unsigned)at);
        w32(&b, ci + 0x38, loopEnd > loopStart ? 1 : 0);
        w32(&b, ci + 0x3C, loopEnd);
        w32(&b, ci + 0x40, loopStart);
        packChannel(&b, at, codec, c, 0, frames);
        at += (packedBytes(codec, frames) + 0x3F) & ~0x3Fu;
    }
    need(&b, at);
    return b;
}

/* a BFSTM: blocks of blockFrames (DSP: a multiple of 14), the last one padded to 0x20 */
static Buf makeBfstm(int be, int codec, int chans, unsigned frames, unsigned blockFrames, int loop,
                     unsigned loopStart) {
    Buf b = {0};
    const unsigned blockSize = packedBytes(codec, blockFrames);
    const unsigned blocks = (frames + blockFrames - 1) / blockFrames;
    const unsigned lastFrames = frames - (blocks - 1) * blockFrames;
    const unsigned lastSize = packedBytes(codec, lastFrames);
    const unsigned lastPadded = (lastSize + 0x1F) & ~0x1Fu;
    const size_t info = 0x40, base = info + 8;
    const size_t si = base + 0x18;            /* stream info */
    const size_t ct = si + 0x40;              /* channel table */
    const size_t cinfo = ct + 4 + 8 * (size_t)chans;
    const size_t dsp = cinfo + 8 * (size_t)chans;
    const size_t infoEnd = (dsp + 0x30 * (size_t)chans + 0x1F) & ~(size_t)0x1F;
    const size_t data = infoEnd, samples = data + 0x20;
    unsigned k;
    int c;
    b.be = be;
    wtag(&b, 0, "FSTM");
    wbom(&b, 4);
    w16(&b, 6, 0x40);
    w32(&b, 8, 0x00060100);
    w16(&b, 0x10, 2);
    w16(&b, 0x14, 0x4000);
    w32(&b, 0x18, (unsigned)info);
    w32(&b, 0x1C, (unsigned)(infoEnd - info));
    w16(&b, 0x20, 0x4002);
    w32(&b, 0x24, (unsigned)data);
    wtag(&b, info, "INFO");
    w32(&b, info + 4, (unsigned)(infoEnd - info));
    w16(&b, base, 0x4100);
    w32(&b, base + 4, (unsigned)(si - base));
    w16(&b, base + 8, 0); /* (no track info) */
    w32(&b, base + 0x0C, 0xFFFFFFFFu);
    w16(&b, base + 0x10, 0x0101);
    w32(&b, base + 0x14, (unsigned)(ct - base));
    w8(&b, si, codec == NX_CODEC_PCM16 ? 1 : 2);
    w8(&b, si + 1, (unsigned)loop);
    w8(&b, si + 2, (unsigned)chans);
    w32(&b, si + 4, 32000);
    w32(&b, si + 8, loopStart);
    w32(&b, si + 0x0C, frames);
    w32(&b, si + 0x10, blocks);
    w32(&b, si + 0x14, blockSize);
    w32(&b, si + 0x18, blockFrames);
    w32(&b, si + 0x1C, lastSize);
    w32(&b, si + 0x20, lastFrames);
    w32(&b, si + 0x24, lastPadded);
    w16(&b, si + 0x30, 0x1F00);
    w32(&b, si + 0x34, 0x18);
    w32(&b, ct, (unsigned)chans);
    for (c = 0; c < chans; c++) {
        w16(&b, ct + 4 + c * 8, 0x4102);
        w32(&b, ct + 4 + c * 8 + 4, (unsigned)(cinfo + c * 8 - ct));
        w16(&b, cinfo + c * 8, 0x0300);
        w32(&b, cinfo + c * 8 + 4, (unsigned)(dsp + c * 0x30 - (cinfo + c * 8)));
        writeCoefs(&b, dsp + c * 0x30);
    }
    wtag(&b, data, "DATA");
    for (k = 0; k < blocks; k++) {
        const size_t blk = samples + (size_t)k * blockSize * (unsigned)chans;
        const unsigned n = k + 1 == blocks ? lastFrames : blockFrames;
        const unsigned stride = k + 1 == blocks ? lastPadded : blockSize;
        for (c = 0; c < chans; c++) {
            packChannel(&b, blk + (size_t)c * stride, codec, c, k * blockFrames, n);
        }
    }
    need(&b, samples + (size_t)(blocks - 1) * blockSize * (unsigned)chans + (size_t)lastPadded * (unsigned)chans);
    w32(&b, data + 4, (unsigned)(b.size - data));
    w32(&b, 0x0C, (unsigned)b.size);
    return b;
}

/* a BARS of named BWAVs (an AMTA each, its name inside after some other text) */
static Buf makeBars(const char* const* names, Buf* waves, int count) {
    Buf b = {0};
    size_t at;
    int k;
    unsigned* hashes = calloc((size_t)count, sizeof(unsigned));
    b.be = 0;
    wtag(&b, 0, "BARS");
    wbom(&b, 8);
    w16(&b, 0x0A, 0x0102);
    w32(&b, 0x0C, (unsigned)count);
    for (k = 0; k < count; k++) {
        hashes[k] = portNxCrc32((const unsigned char*)names[k], strlen(names[k]));
        w32(&b, 0x10 + k * 4, hashes[k]);
    }
    at = 0x10 + (size_t)count * 12;
    at = (at + 0x3F) & ~(size_t)0x3F;
    for (k = 0; k < count; k++) {
        const size_t amta = at;
        const size_t len = strlen(names[k]);
        wtag(&b, amta, "AMTA");
        wbom(&b, amta + 4);
        w16(&b, amta + 6, 0x0500);
        w32(&b, amta + 8, (unsigned)(0x40 + len + 1));
        need(&b, amta + 0x40 + len + 1);
        memcpy(b.p + amta + 0x20, "TAG", 4); /* (other text first: not a name, its hash isn't the table's) */
        memcpy(b.p + amta + 0x40, names[k], len + 1);
        at = (amta + 0x40 + len + 1 + 0x3F) & ~(size_t)0x3F;
        w32(&b, 0x10 + (size_t)count * 4 + k * 8, (unsigned)amta);
        if (waves[k].size == 0) {
            w32(&b, 0x10 + (size_t)count * 4 + k * 8 + 4, 0xFFFFFFFFu); /* (a sound with no wave) */
            continue;
        }
        w32(&b, 0x10 + (size_t)count * 4 + k * 8 + 4, (unsigned)at);
        need(&b, at + waves[k].size);
        memcpy(b.p + at, waves[k].p, waves[k].size);
        at = (at + waves[k].size + 0x3F) & ~(size_t)0x3F;
    }
    need(&b, at);
    w32(&b, 4, (unsigned)b.size);
    free(hashes);
    return b;
}

static unsigned char* copyOf(const Buf* b) {
    unsigned char* p = malloc(b->size);
    memcpy(p, b->p, b->size);
    return p;
}

/* ---- Checks ---- */

/* the whole stream read in odd-sized pieces against the pattern, then a seek to the loop and the same again */
static void checkStream(const Buf* file, int codec, int chans, unsigned frames, unsigned loopStart, unsigned loopEnd) {
    NxAudioInfo info;
    char why[96];
    NxAudio* a = portNxAudioOpenMem(copyOf(file), file->size, &info, why, sizeof(why));
    short* l = malloc(sizeof(short) * frames);
    short* r = malloc(sizeof(short) * frames);
    short* got = malloc(sizeof(short) * 2 * frames);
    unsigned i, n = 0;
    int bad = 0;
    CHECK(a != NULL);
    if (a == NULL) {
        fprintf(stderr, "  why: %s\n", why);
        free(l);
        free(r);
        free(got);
        return;
    }
    CHECK(info.codec == codec);
    CHECK(info.channels == chans);
    CHECK(info.length == frames);
    CHECK(info.hasLoop == (loopEnd > loopStart));
    if (loopEnd > loopStart) {
        CHECK(info.loopStart == loopStart);
        CHECK(info.loopEnd == loopEnd);
    }
    if (codec == NX_CODEC_PCM16) {
        for (i = 0; i < frames; i++) {
            l[i] = pcmAt(0, i);
            r[i] = pcmAt(chans > 1 ? 1 : 0, i);
        }
    } else {
        dspExpect(0, frames, l);
        dspExpect(chans > 1 ? 1 : 0, frames, r);
    }
    while (n < frames) {
        const int want = 1 + (int)((n * 7) % 997);
        const int got1 = portNxAudioRead(a, got + n * 2, want);
        if (got1 <= 0) {
            break;
        }
        n += (unsigned)got1;
    }
    CHECK(n == frames);
    CHECK(portNxAudioRead(a, got, 16) == 0); /* (the end) */
    for (i = 0; i < n && !bad; i++) {
        if (got[i * 2] != l[i] || got[i * 2 + 1] != r[i]) {
            fprintf(stderr, "  frame %u: %d %d, want %d %d\n", i, got[i * 2], got[i * 2 + 1], l[i], r[i]);
            bad = 1;
        }
    }
    CHECK(!bad);
    /* the loop: from its start again, the same samples */
    if (loopEnd > loopStart) {
        short piece[64];
        CHECK(portNxAudioSeek(a, loopStart) == 1);
        CHECK(portNxAudioRead(a, piece, 32) == 32);
        for (i = 0; i < 32; i++) {
            CHECK(piece[i * 2] == l[loopStart + i] && piece[i * 2 + 1] == r[loopStart + i]);
        }
    }
    /* back to the start, and somewhere in the middle */
    {
        short piece[8];
        const unsigned mid = frames / 2 + 3;
        CHECK(portNxAudioSeek(a, 0) == 1);
        CHECK(portNxAudioRead(a, piece, 4) == 4 && piece[0] == l[0] && piece[6] == l[3]);
        CHECK(portNxAudioSeek(a, mid) == 1);
        CHECK(portNxAudioRead(a, piece, 4) == 4 && piece[0] == l[mid] && piece[1] == r[mid]);
    }
    portNxAudioClose(a);
    free(l);
    free(r);
    free(got);
}

static void testBfstm(void) {
    int be, codec, chans;
    for (be = 0; be <= 1; be++) {
        for (codec = NX_CODEC_PCM16; codec <= NX_CODEC_DSP_ADPCM; codec++) {
            for (chans = 1; chans <= 4; chans += (chans == 2 ? 2 : 1)) {
                /* 3 whole blocks and a short last one; a loop that starts in the second */
                const unsigned blockFrames = 14 * 40, frames = blockFrames * 3 + 14 * 7 + 5;
                Buf f = makeBfstm(be, codec, chans, frames, blockFrames, 1, blockFrames + 28);
                CHECK(portNxAudioProbe(f.p, f.size) == NX_AUDIO_BFSTM);
                checkStream(&f, codec, chans, frames, blockFrames + 28, frames);
                free(f.p);
            }
        }
    }
    {
        /* one block only (the last block is the first), no loop */
        Buf f = makeBfstm(0, NX_CODEC_DSP_ADPCM, 2, 14 * 9, 14 * 40, 0, 0);
        checkStream(&f, NX_CODEC_DSP_ADPCM, 2, 14 * 9, 0, 0);
        free(f.p);
    }
}

static void testBwav(void) {
    int codec, chans;
    for (codec = NX_CODEC_PCM16; codec <= NX_CODEC_DSP_ADPCM; codec++) {
        for (chans = 1; chans <= 3; chans++) {
            const unsigned frames = 14 * 300 + 9;
            Buf f = makeBwav(codec, chans, frames, 14 * 20, frames - 100, 0);
            CHECK(portNxAudioProbe(f.p, f.size) == NX_AUDIO_BWAV);
            checkStream(&f, codec, chans, frames, 14 * 20, frames - 100);
            free(f.p);
        }
    }
}

/* what a broken or other file says (never a crash, never a sound) */
static void testRefusals(void) {
    NxAudioInfo info;
    char why[96];
    Buf f = makeBfstm(1, NX_CODEC_DSP_ADPCM, 2, 14 * 100, 14 * 40, 1, 0);
    size_t cut;
    /* every cut short version: refused (or, cut inside the samples, refused for them) */
    for (cut = 0; cut < f.size; cut += 7) {
        NxAudio* a = portNxAudioOpenMem(copyOf(&f), cut, &info, why, sizeof(why));
        CHECK(a == NULL);
        portNxAudioClose(a);
    }
    /* the header alone is enough for the folder check */
    CHECK(portNxAudioInspect(f.p, 0x200, f.size, &info, why, sizeof(why)) == 1);
    CHECK(info.length == 14 * 100);
    /* a codec it doesn't read: said so */
    f.p[0x40 + 8 + 0x18] = 3;
    CHECK(portNxAudioInspect(f.p, f.size, f.size, &info, why, sizeof(why)) == 0);
    CHECK(strstr(why, "codec") != NULL);
    free(f.p);
    /* a prefetch BWAV: read, and marked */
    f = makeBwav(NX_CODEC_DSP_ADPCM, 2, 14 * 50, 0, 0, 1);
    CHECK(portNxAudioInspect(f.p, f.size, f.size, &info, why, sizeof(why)) == 1 && info.prefetch == 1);
    free(f.p);
    /* not these at all */
    CHECK(portNxAudioProbe((const unsigned char*)"OggS....", 8) == NX_AUDIO_NONE);
    CHECK(portNxAudioOpenMem(NULL, 0, &info, why, sizeof(why)) == NULL);
    {
        unsigned char* junk = calloc(1, 64);
        memcpy(junk, "BWAV", 4); /* (no byte order mark) */
        CHECK(portNxAudioOpenMem(junk, 64, &info, why, sizeof(why)) == NULL);
    }
}

static void testBars(void) {
    static const char* const kNames[] = {"BGM_STG1_NOK1", "Field - Area 1", "SE_NO_WAVE", "Rogueport"};
    Buf waves[4];
    Buf bars;
    NxBarsEntry list[8];
    int n, k;
    waves[0] = makeBwav(NX_CODEC_DSP_ADPCM, 2, 14 * 60, 14, 14 * 50, 0);
    waves[1] = makeBwav(NX_CODEC_PCM16, 1, 2000, 0, 0, 0);
    memset(&waves[2], 0, sizeof(Buf));
    waves[3] = makeBwav(NX_CODEC_PCM16, 2, 700, 100, 600, 0);
    bars = makeBars(kNames, waves, 4);
    CHECK(portNxAudioProbe(bars.p, bars.size) == NX_AUDIO_BARS);
    CHECK(portNxBarsList(bars.p, bars.size, NULL, 0) == 3);
    n = portNxBarsList(bars.p, bars.size, list, 8);
    CHECK(n == 3);
    CHECK(n >= 3 && strcmp(list[0].name, "BGM_STG1_NOK1") == 0);
    CHECK(n >= 3 && strcmp(list[1].name, "Field - Area 1") == 0);
    CHECK(n >= 3 && strcmp(list[2].name, "Rogueport") == 0);
    /* each sound plays from where the list says */
    for (k = 0; k < n && k < 3; k++) {
        const int w = k == 2 ? 3 : k;
        Buf one = {0};
        one.p = bars.p + list[k].offset;
        one.size = list[k].size;
        CHECK(list[k].size >= waves[w].size);
        checkStream(&one, w == 1 ? NX_CODEC_PCM16 : w == 0 ? NX_CODEC_DSP_ADPCM : NX_CODEC_PCM16, w == 1 ? 1 : 2,
                    w == 0 ? 14 * 60 : w == 1 ? 2000 : 700, w == 0 ? 14 : w == 3 ? 100 : 0,
                    w == 0 ? 14 * 50 : w == 3 ? 600 : 0);
    }
    /* no name matching a hash: its number */
    {
        const unsigned at = list[0].offset;
        size_t i;
        unsigned amta = 0;
        for (i = 0x10; i + 4 <= at; i++) {
            if (memcmp(bars.p + i, "AMTA", 4) == 0) {
                amta = (unsigned)i;
                break;
            }
        }
        CHECK(amta != 0);
        bars.p[amta + 0x40] = 'X';
        CHECK(portNxBarsList(bars.p, bars.size, list, 8) == 3 && strcmp(list[0].name, "0") == 0);
    }
    CHECK(portNxBarsList(bars.p, 12, list, 8) == -1);
    CHECK(portNxCrc32((const unsigned char*)"123456789", 9) == 0xCBF43926u); /* (the CRC-32 check value) */
    for (k = 0; k < 4; k++) {
        free(waves[k].p);
    }
    free(bars.p);
}

/* the test's title source: made-up titles from the file names (the real ones are the player's remake files') */
static const char* madeUpTitle(const char* file) {
    static char t[128];
    snprintf(t, sizeof(t), "Made Up %s", file);
    return t;
}

/* the test's names for the rows' keys ("#h" + 16 hex -> "Made_Up_" + the hex; the real ones come from the player's
   remake files): the by-name lookups run with no remake names */
static const char* madeUpName(const char* s) {
    static char names[64][32];
    static int next;
    char* n;
    if (s == NULL || s[0] != '#' || s[1] != 'h' || strlen(s) != 18) {
        return s;
    }
    n = names[next++ % 64];
    snprintf(n, 32, "Made_Up_%s", s + 2);
    return n;
}

static void testTrackMap(void) {
    char key[96];
    int i, k;
    portRemakeTitleKey("047 Field - Area 1", key, sizeof(key));
    CHECK(strcmp(key, "fieldarea1") == 0);
    portRemakeTitleKey("field_area_1", key, sizeof(key));
    CHECK(strcmp(key, "fieldarea1") == 0);
    portRemakeTitleKey("1Up", key, sizeof(key)); /* (a number that is part of the name: kept) */
    CHECK(strcmp(key, "1up") == 0);
    CHECK(portRemakeAreaHas("hei,tik", "tik_01") && portRemakeAreaHas("hei,tik", "hei_00"));
    CHECK(!portRemakeAreaHas("hei,tik", "gor_01") && !portRemakeAreaHas("hei", "he"));
    CHECK(portRemakeAreaHas(NULL, "gor_01"));
    /* a room by its whole name (or more than three letters of it) */
    CHECK(portRemakeAreaHas("las_09,las_17", "las_17") && !portRemakeAreaHas("las_09,las_17", "las_10"));
    CHECK(portRemakeAreaHas("tik,las_09", "las_09") && !portRemakeAreaHas("las_09", "las"));
    {
        const PortRemakeTrack* e = portRemakeEntryFor("BGM_ZAKO_BATTLE1", "las_09", 1);
        CHECK(e != NULL && strcmp(e->file, "#h8271208f6fc5929f") == 0);
        e = portRemakeEntryFor("BGM_ZAKO_BATTLE1", "las_05", 1);
        CHECK(e != NULL && strcmp(e->file, "#h70e8ed1748415b47") == 0);
        e = portRemakeEntryFor("BGM_ZAKO_BATTLE1", "pik_01", 1);
        CHECK(e != NULL && strcmp(e->file, "#h8271208f6fc5929f") == 0);
        /* the remake's own tables: night and evening, endings 3 and 5, the quiz, the Punies */
        e = portRemakeEntryFor("BGM_STG6_RSH2", "rsh_02", 0);
        CHECK(e != NULL && strcmp(e->file, "#hbaa5d4499d42ce3c") == 0);
        e = portRemakeEntryFor("BGM_STG6_RSH3", "rsh_02", 0);
        CHECK(e != NULL && strcmp(e->file, "#h621504281ec60102") == 0);
        e = portRemakeEntryFor("BGM_ENDING3", NULL, 0);
        CHECK(e != NULL && strcmp(e->file, "#h68a1d7e1c179d50b") == 0);
        e = portRemakeEntryFor("BGM_EVT_QUIZ1", NULL, 0);
        CHECK(e != NULL && strcmp(e->file, "#h9c109fc5ff1a0914") == 0);
        e = portRemakeEntryFor("BGM_STG2_MRI2", NULL, 0);
        CHECK(e != NULL && strcmp(e->file, "#h6bfd56afc0ff043f") == 0);
        e = portRemakeEntryFor("BGM_BOSS_STG8_LAST_BOSS2", NULL, 0);
        CHECK(e != NULL && strcmp(e->file, "#h8df2c492a6c7a72f") == 0);
    }
    /* titles come only from the player's remake files: none before a source is set; then the made-up source's,
       by the file each entry names for its title (its own, or a sibling file's) */
    CHECK(portRemakeTitleFor("BGM_ZAKO_BATTLE1", "hei_01", 1) == NULL);
    portRemakeTrackSetTitleSource(madeUpTitle);
    /* the usual battles: the chapter's theme by area, none elsewhere */
    CHECK(strcmp(portRemakeTitleFor("BGM_ZAKO_BATTLE1", "hei_01", 1), "Made Up #h70e8ed1748415b47") == 0);
    CHECK(strcmp(portRemakeTitleFor("BGM_ZAKO_BATTLE1", "tik_03", 1), "Made Up #h70e8ed1748415b47") == 0);
    CHECK(strcmp(portRemakeTitleFor("BGM_ZAKO_BATTLE1", "mri_10", 1), "Made Up #h70e8ee1748415cfa") == 0);
    CHECK(strcmp(portRemakeTitleFor("BGM_ZAKO_BATTLE1", "aji_05", 1), "Made Up #h28d390303b09c9f3") == 0);
    CHECK(strcmp(portRemakeTitleFor("BGM_ZAKO_BATTLE1", "jon_01", 1), "Made Up #h8271208f6fc5929f") == 0);
    CHECK(portRemakeTitleFor("BGM_ZAKO_BATTLE1", "gor_01", 1) == NULL);
    CHECK(portRemakeTitleFor("BGM_ZAKO_BATTLE1", "gor_01", 0) == NULL);
    /* a boss by area, and plain */
    CHECK(strcmp(portRemakeTitleFor("BGM_BOSS_STG1_GONBABA1", "las_26", 1), "Made Up #hbbac65bc7655869e") == 0);
    CHECK(strcmp(portRemakeTitleFor("BGM_BOSS_STG1_GONBABA1", "gon_11", 0), "Made Up #h2ff0db2e2530a60d") == 0);
    CHECK(portRemakeTitleFor("BGM_BOSS_STG1_GONBABA1", "gon_11", 1) == NULL);
    CHECK(strcmp(portRemakeTitleFor("BGM_STG1_NOK1", NULL, 0), "Made Up #h8b03a30ee0a6b628") == 0);
    /* a title from a sibling file (endings 3 and 5 cross) and none where the map isn't sure */
    CHECK(strcmp(portRemakeTitleFor("BGM_ENDING3", NULL, 0), "Made Up #h68a1dde1c179df3d") == 0);
    CHECK(portRemakeTitleFor("BGM_STAFF_ROLL1", NULL, 0) == NULL);
    /* the credits: the remake's staff roll; the mail jingle's third; the file menu stays the game's */
    CHECK(portRemakeEntryFor("BGM_STAFF_ROLL1", "end_00", 0) != NULL &&
          strcmp(portRemakeEntryFor("BGM_STAFF_ROLL1", "end_00", 0)->file, "#he9db94bba10f8983") == 0);
    CHECK(portRemakeEntryFor("BGM_FF_MAIL_RECEPTION3", "aaa_00", 0) != NULL);
    CHECK(portRemakeEntryFor("BGM_FILE_MENU1", NULL, 0) == NULL);
    /* by a title as a file names it */
    CHECK(portRemakeTrackTitled("made_up_h6c344810aa3acbff") != NULL &&
          strcmp(portRemakeTrackTitled("made_up_h6c344810aa3acbff")->bgm, "BGM_STG0_TIK1") == 0);
    CHECK(portRemakeTrackTitled("Made Up #he033ea74a9026bba") != NULL &&
          portRemakeTrackTitled("Made Up #he033ea74a9026bba")->bgm == NULL);
    /* the map itself: every entry's game track a BGM name, a title twice only for the same file, every area
       list of three-letter areas or longer room names ("las_09") */
    for (i = 0; i < portRemakeTrackCount(); i++) {
        const PortRemakeTrack* t = portRemakeTrackAt(i);
        CHECK(t->title != NULL || t->file != NULL);
        CHECK(t->bgm == NULL || strncmp(t->bgm, "BGM_", 4) == 0);
        if (t->areas != NULL) {
            const char* p = t->areas;
            while (*p != '\0') {
                const size_t len = strcspn(p, ",");
                CHECK(len == 3 || (len > 4 && p[3] == '_'));
                p += len + (p[len] == ',');
            }
        }
        for (k = i + 1; k < portRemakeTrackCount(); k++) {
            const PortRemakeTrack* u = portRemakeTrackAt(k);
            if (t->title != NULL && u->title != NULL && strcmp(t->title, u->title) == 0) {
                CHECK(t->file != NULL && u->file != NULL && strcmp(t->file, u->file) == 0);
            }
            if (t->bgm != NULL && u->bgm != NULL && strcmp(t->bgm, u->bgm) == 0 && t->areas == NULL) {
                CHECK(u->areas != NULL); /* (one plain title per track) */
            }
        }
    }
    CHECK(portRemakeTrackAt(-1) == NULL && portRemakeTrackAt(portRemakeTrackCount()) == NULL);
    /* by a file's name, any case, "_opus" or not: the rows hold keys, so the names here are made up for them
       (madeUpName: what the game's rtNameOf gives once the player's files are read) */
    {
        const PortRemakeTrack* e = portRemakeEntryFor("BGM_ZAKO_BATTLE1", "hei_02", 1);
        CHECK(e != NULL && e->file != NULL && strcmp(e->file, "#h70e8ed1748415b47") == 0);
        /* (no names known: a file named by its key, as the logs name it) */
        CHECK(portRemakeNameIs(e, "#h5509776e6b2dc627"));
        CHECK(!portRemakeNameIs(e, "#hf94e7f25596ffbd2"));
        portRemakeTrackSetNameOf(madeUpName);
        CHECK(portRemakeNameIs(e, "Made_Up_70e8ed1748415b47_opus"));
        CHECK(portRemakeNameIs(e, "made_up_70e8ed1748415b47"));
        CHECK(portRemakeNameIs(e, "Made Up #h70e8ed1748415b47"));
        CHECK(!portRemakeNameIs(e, "Made_Up_70e8ed1748415b47_Think_opus"));
        CHECK(!portRemakeNameIs(e, "Made_Up_70e8ed1748415b47_Win_opus"));
        e = portRemakeEntryFor("BGM_STG1_NOK1", "nok_00", 0);
        CHECK(e != NULL && portRemakeNameIs(e, "Made_Up_8b03a30ee0a6b628_opus"));
        CHECK(portRemakeEntryFor("BGM_STG1_NOK1", "nok_00", 1) == NULL);
        CHECK(portRemakeTrackTitled("Made_Up_2b760fe276e3b214_opus") != NULL &&
              strcmp(portRemakeTrackTitled("Made_Up_2b760fe276e3b214_opus")->bgm, "BGM_STG1_HEI1") == 0);
        /* the remake's copies of the GameCube's tracks aren't in the map */
        CHECK(portRemakeTrackTitled("Made_Up_2252232bffb0502e_opus") == NULL);
        portRemakeTrackSetNameOf(NULL);
    }
}

/* files named on the command line (tools/port/make_nx_audio_test.py's): each opened and read through */
static void testFile(const char* path) {
    FILE* f = fopen(path, "rb");
    unsigned char head[16];
    NxAudioInfo info;
    char why[96];
    size_t n = f != NULL ? fread(head, 1, sizeof(head), f) : 0;
    CHECK(f != NULL);
    if (f == NULL) {
        return;
    }
    if (portNxAudioProbe(head, n) == NX_AUDIO_BARS) {
        long size;
        unsigned char* data;
        NxBarsEntry list[16];
        int count, k;
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        fseek(f, 0, SEEK_SET);
        data = malloc((size_t)size);
        CHECK(fread(data, 1, (size_t)size, f) == (size_t)size);
        fclose(f);
        count = portNxBarsList(data, (size_t)size, list, 16);
        CHECK(count > 0);
        for (k = 0; k < count && k < 16; k++) {
            const int ok = portNxAudioInspect(data + list[k].offset, list[k].size, list[k].size, &info, why, sizeof(why));
            CHECK(ok);
            printf("%s: %s: %d Hz, %u frames%s\n", path, list[k].name, info.rate, info.length, ok ? "" : why);
        }
        free(data);
        return;
    }
    {
        NxAudio* a = portNxAudioOpen(f, 0, 0, &info, why, sizeof(why));
        short buf[2048];
        unsigned total = 0;
        int got;
        CHECK(a != NULL);
        if (a == NULL) {
            printf("%s: %s\n", path, why);
            return;
        }
        while ((got = portNxAudioRead(a, buf, 1024)) > 0) {
            total += (unsigned)got;
        }
        CHECK(total == info.length);
        printf("%s: %d Hz, %u frames, loop %u-%u\n", path, info.rate, info.length, info.loopStart, info.loopEnd);
        portNxAudioClose(a);
    }
}

int main(int argc, char** argv) {
    int i;
    for (i = 1; i < argc; i++) {
        testFile(argv[i]);
    }
    testBfstm();
    testBwav();
    testRefusals();
    testBars();
    testTrackMap();
    printf("nx_audio_test: %d checks, %d failed\n", sChecks, sFailures);
    return sFailures != 0;
}
