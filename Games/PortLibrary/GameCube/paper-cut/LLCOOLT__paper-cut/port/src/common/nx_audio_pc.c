/* BFSTM, BWAV and BARS (port/include/port/nx_audio.h): the Switch remake's music in the containers other than
 * Switch Opus, from the player's own extracted folder (docs/REMAKE_MUSIC.md). Written from the public format notes
 * alone; nothing here decrypts or fetches anything. */
#include "port/nx_audio.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE (256u << 20) /* (a stream bigger than this isn't music) */
#define DSP_FRAME_BYTES 8
#define DSP_FRAME_SAMPLES 14

typedef struct Chan {
    const unsigned char* base; /* its first block's samples */
    short coef[16];
    short h1, h2;              /* the decoder's history now */
    short startH1, startH2;    /* at frame 0 */
    short loopH1, loopH2;      /* at the loop start, once played through it */
} Chan;

struct NxAudio {
    unsigned char* data;
    size_t size;
    NxAudioInfo info;
    int be;
    int used;                  /* channels decoded: 1 or 2 */
    Chan ch[2];
    unsigned blockSamples;     /* frames in a block (BWAV: all of them in one) */
    unsigned blockStride;      /* bytes from one block of a channel to its next */
    unsigned blockCount;
    unsigned lastStride;       /* the last block's bytes between channels (BFSTM's padded size) */
    unsigned blockSize;        /* bytes between channels in the other blocks */
    unsigned pos;              /* the next frame */
    int loopSaved;
};

/* ---- Bytes ---- */

static unsigned rd16(const unsigned char* p, int be) {
    return be ? (unsigned)((p[0] << 8) | p[1]) : (unsigned)(p[0] | (p[1] << 8));
}

static unsigned rd32(const unsigned char* p, int be) {
    return be ? ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16) | ((unsigned)p[2] << 8) | p[3]
              : (unsigned)p[0] | ((unsigned)p[1] << 8) | ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
}

static short rds16(const unsigned char* p, int be) {
    return (short)rd16(p, be);
}

/* byte order from a mark: FE FF big-endian, FF FE little-endian; -1 neither */
static int byteOrder(const unsigned char* p) {
    if (p[0] == 0xFE && p[1] == 0xFF) {
        return 1;
    }
    if (p[0] == 0xFF && p[1] == 0xFE) {
        return 0;
    }
    return -1;
}

static void say(char* why, size_t whySize, const char* text) {
    if (why != NULL && whySize > 0) {
        snprintf(why, whySize, "%s", text);
    }
}

static int inside(size_t size, uint64_t at, uint64_t len) {
    return at <= size && len <= size - at;
}

unsigned portNxCrc32(const unsigned char* data, size_t size) {
    unsigned crc = 0xFFFFFFFFu;
    size_t i;
    int k;
    for (i = 0; i < size; i++) {
        crc ^= data[i];
        for (k = 0; k < 8; k++) {
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
        }
    }
    return ~crc;
}

int portNxAudioProbe(const unsigned char* head, size_t size) {
    if (head == NULL || size < 4) {
        return NX_AUDIO_NONE;
    }
    if (memcmp(head, "FSTM", 4) == 0 || memcmp(head, "CSTM", 4) == 0) {
        /* (CSTM: the 3DS's BCSTM, the layout BFSTM came from: the same blocks and stream info) */
        return NX_AUDIO_BFSTM;
    }
    if (memcmp(head, "BWAV", 4) == 0) {
        return NX_AUDIO_BWAV;
    }
    if (memcmp(head, "BARS", 4) == 0) {
        return NX_AUDIO_BARS;
    }
    if (memcmp(head, "FWAV", 4) == 0) {
        return NX_AUDIO_BFWAV;
    }
    return NX_AUDIO_NONE;
}

/* ---- Headers ---- */

static int finishInfo(NxAudio* a, char* why, size_t whySize) {
    NxAudioInfo* in = &a->info;
    if (in->codec == NX_CODEC_OTHER) {
        say(why, whySize, "its sound is in a codec Paper Cut doesn't read");
        return 0;
    }
    if (in->channels < 1 || in->rate < 4000 || in->rate > 192000 || in->length == 0) {
        say(why, whySize, "its header doesn't describe a sound");
        return 0;
    }
    if (in->hasLoop) {
        if (in->loopEnd == 0 || in->loopEnd > in->length) {
            in->loopEnd = in->length;
        }
        if (in->loopStart >= in->loopEnd) {
            in->hasLoop = 0;
            in->loopStart = in->loopEnd = 0;
        }
    }
    a->used = in->channels >= 2 ? 2 : 1;
    return 1;
}

/* bytes a channel's samples take from frame 0 to frame n, the way the codec packs them */
static uint64_t codecBytes(int codec, uint64_t n) {
    switch (codec) {
    case NX_CODEC_PCM8:
        return n;
    case NX_CODEC_PCM16:
        return n * 2;
    default:
        return (n + DSP_FRAME_SAMPLES - 1) / DSP_FRAME_SAMPLES * DSP_FRAME_BYTES;
    }
}

static int parseBwav(NxAudio* a, const unsigned char* d, size_t size, char* why, size_t whySize) {
    int be, c, chans;
    if (size < 0x10 || (be = byteOrder(d + 4)) < 0) {
        say(why, whySize, "its BWAV header is cut short");
        return 0;
    }
    a->be = be;
    chans = (int)rd16(d + 0x0E, be);
    if (chans < 1 || chans > 64 || !inside(size, 0x10, (unsigned long)chans * 0x4C)) {
        say(why, whySize, "its BWAV header is cut short");
        return 0;
    }
    a->info.kind = NX_AUDIO_BWAV;
    a->info.channels = chans;
    a->info.prefetch = rd16(d + 0x0C, be) != 0;
    for (c = 0; c < chans; c++) {
        const unsigned char* ci = d + 0x10 + c * 0x4C;
        const unsigned codec = rd16(ci, be);
        const unsigned frames = rd32(ci + 0x0C, be);
        const unsigned at = rd32(ci + 0x34, be);
        const int mine = codec == 0 ? NX_CODEC_PCM16 : codec == 1 ? NX_CODEC_DSP_ADPCM : NX_CODEC_OTHER;
        int k;
        if (c == 0) {
            a->info.codec = mine;
            a->info.rate = (int)rd32(ci + 0x04, be);
            a->info.length = frames;
            a->info.hasLoop = rd32(ci + 0x38, be) != 0;
            a->info.loopEnd = rd32(ci + 0x3C, be);
            a->info.loopStart = rd32(ci + 0x40, be);
        } else if (mine != a->info.codec) {
            say(why, whySize, "its channels are in different codecs");
            return 0;
        }
        if (c >= 2) {
            continue;
        }
        if (mine != NX_CODEC_OTHER && !inside(a->size, at, codecBytes(mine, frames))) {
            say(why, whySize, "its samples run past the end of the file");
            return 0;
        }
        a->ch[c].base = d + at;
        for (k = 0; k < 16; k++) {
            a->ch[c].coef[k] = rds16(ci + 0x10 + k * 2, be);
        }
        a->ch[c].startH1 = rds16(ci + 0x46, be);
        a->ch[c].startH2 = rds16(ci + 0x48, be);
    }
    if (a->info.length == 0) {
        say(why, whySize, "it has no samples");
        return 0;
    }
    a->blockSamples = a->info.length;
    a->blockCount = 1;
    a->blockStride = 0;
    a->blockSize = a->lastStride = 0;
    return finishInfo(a, why, whySize);
}

static int parseBfstm(NxAudio* a, const unsigned char* d, size_t size, char* why, size_t whySize) {
    int be, chans, c;
    unsigned sections, i, infoAt = 0, dataAt = 0, infoLen = 0, dataLen = 0, base, si, ct, codec, dataStart;
    if (size < 0x14 || (be = byteOrder(d + 4)) < 0) {
        say(why, whySize, "its BFSTM header is cut short");
        return 0;
    }
    a->be = be;
    sections = rd16(d + 0x10, be);
    for (i = 0; i < sections && i < 16 && inside(size, 0x14 + i * 12, 12); i++) {
        const unsigned char* r = d + 0x14 + i * 12;
        const unsigned id = rd16(r, be);
        if (id == 0x4000) {
            infoAt = rd32(r + 4, be);
            infoLen = rd32(r + 8, be);
        } else if (id == 0x4002) {
            dataAt = rd32(r + 4, be);
            dataLen = rd32(r + 8, be);
        }
    }
    if (infoAt == 0 || dataAt == 0 || !inside(size, infoAt, 0x20) || memcmp(d + infoAt, "INFO", 4) != 0 ||
        !inside(size, dataAt, 0x20) || memcmp(d + dataAt, "DATA", 4) != 0) {
        say(why, whySize, "its BFSTM has no INFO or DATA block");
        return 0;
    }
    (void)infoLen;
    (void)dataLen;
    base = infoAt + 8;
    si = base + rd32(d + base + 4, be);
    if (!inside(size, si, 0x38)) {
        say(why, whySize, "its BFSTM stream info is cut short");
        return 0;
    }
    codec = d[si];
    chans = d[si + 2];
    a->info.kind = NX_AUDIO_BFSTM;
    a->info.codec = codec == 0 ? NX_CODEC_PCM8 : codec == 1 ? NX_CODEC_PCM16 : codec == 2 ? NX_CODEC_DSP_ADPCM
                                                                                          : NX_CODEC_OTHER;
    a->info.channels = chans;
    a->info.hasLoop = d[si + 1] != 0;
    a->info.rate = (int)rd32(d + si + 0x04, be);
    a->info.loopStart = rd32(d + si + 0x08, be);
    a->info.length = rd32(d + si + 0x0C, be);
    a->info.loopEnd = a->info.length;
    a->blockCount = rd32(d + si + 0x10, be);
    a->blockSize = rd32(d + si + 0x14, be);
    a->blockSamples = rd32(d + si + 0x18, be);
    a->lastStride = rd32(d + si + 0x24, be);
    dataStart = dataAt + 8 + rd32(d + si + 0x34, be);
    if (chans < 1 || a->blockCount == 0 || a->blockSamples == 0 || a->blockSize == 0) {
        say(why, whySize, "its BFSTM stream info doesn't describe a sound");
        return 0;
    }
    if (a->info.codec == NX_CODEC_OTHER) {
        return finishInfo(a, why, whySize);
    }
    if (a->lastStride == 0) {
        a->lastStride = a->blockSize;
    }
    a->blockStride = a->blockSize * (unsigned)chans;
    if (!inside(a->size, dataStart, (uint64_t)a->blockStride * (a->blockCount - 1) +
                                     (uint64_t)a->lastStride * (uint64_t)chans)) {
        say(why, whySize, "its samples run past the end of the file");
        return 0;
    }
    /* the channels' DSP-ADPCM info (a reference table at INFO+8+its offset, each entry's offset from the table) */
    ct = base + rd32(d + base + 0x14, be);
    for (c = 0; c < chans && c < 2; c++) {
        a->ch[c].base = d + dataStart + (unsigned)c * a->blockSize;
        if (a->info.codec == NX_CODEC_DSP_ADPCM) {
            unsigned ci, dsp;
            int k;
            if (!inside(size, ct, 4) || rd32(d + ct, be) < (unsigned)chans || !inside(size, ct + 4 + c * 8, 8)) {
                say(why, whySize, "its BFSTM channel info is cut short");
                return 0;
            }
            ci = ct + rd32(d + ct + 4 + c * 8 + 4, be);
            if (!inside(size, ci, 8)) {
                say(why, whySize, "its BFSTM channel info is cut short");
                return 0;
            }
            dsp = ci + rd32(d + ci + 4, be);
            if (!inside(size, dsp, 0x2E)) {
                say(why, whySize, "its BFSTM channel info is cut short");
                return 0;
            }
            for (k = 0; k < 16; k++) {
                a->ch[c].coef[k] = rds16(d + dsp + k * 2, be);
            }
            a->ch[c].startH1 = rds16(d + dsp + 0x22, be);
            a->ch[c].startH2 = rds16(d + dsp + 0x24, be);
        }
    }
    return finishInfo(a, why, whySize);
}

/* BFWAV ("FWAV"): a sound archive's wave. Blocks as BFSTM's (0x7000 INFO, 0x7001 DATA); INFO: codec, loop, rate,
 * loop start, frames, then the channels' reference table (its offsets from the channel count's field); each
 * channel: its samples' reference (from DATA's body) and its DSP-ADPCM info's (from the channel's own entry). Each
 * channel's samples whole, one after another (one block, as a BWAV). */
static int parseBfwav(NxAudio* a, const unsigned char* d, size_t size, char* why, size_t whySize) {
    int be, chans, c;
    unsigned blocks, i, infoAt = 0, dataAt = 0, codec, table;
    if (size < 0x14 || (be = byteOrder(d + 4)) < 0) {
        say(why, whySize, "its BFWAV header is cut short");
        return 0;
    }
    a->be = be;
    blocks = rd16(d + 0x10, be);
    for (i = 0; i < blocks && i < 8 && inside(size, 0x14 + i * 12, 12); i++) {
        const unsigned char* r = d + 0x14 + i * 12;
        const unsigned id = rd16(r, be);
        if (id == 0x7000) {
            infoAt = rd32(r + 4, be);
        } else if (id == 0x7001) {
            dataAt = rd32(r + 4, be);
        }
    }
    if (infoAt == 0 || dataAt == 0 || !inside(size, infoAt, 0x20) || memcmp(d + infoAt, "INFO", 4) != 0 ||
        !inside(size, dataAt, 8) || memcmp(d + dataAt, "DATA", 4) != 0) {
        say(why, whySize, "its BFWAV has no INFO or DATA block");
        return 0;
    }
    codec = d[infoAt + 8];
    table = infoAt + 0x1C;
    chans = (int)rd32(d + table, be);
    a->info.kind = NX_AUDIO_BFWAV;
    a->info.codec = codec == 0 ? NX_CODEC_PCM8 : codec == 1 ? NX_CODEC_PCM16 : codec == 2 ? NX_CODEC_DSP_ADPCM
                                                                                          : NX_CODEC_OTHER;
    a->info.channels = chans;
    a->info.hasLoop = d[infoAt + 9] != 0;
    a->info.rate = (int)rd32(d + infoAt + 0x0C, be);
    a->info.loopStart = rd32(d + infoAt + 0x10, be);
    a->info.length = rd32(d + infoAt + 0x14, be);
    a->info.loopEnd = a->info.length;
    if (chans < 1 || chans > 16 || !inside(size, table + 4, (unsigned long)chans * 8)) {
        say(why, whySize, "its BFWAV channel table is cut short");
        return 0;
    }
    if (a->info.codec == NX_CODEC_OTHER) {
        return finishInfo(a, why, whySize);
    }
    for (c = 0; c < chans && c < 2; c++) {
        const unsigned ci = table + rd32(d + table + 4 + c * 8 + 4, be);
        unsigned at;
        if (!inside(size, ci, 0x10)) {
            say(why, whySize, "its BFWAV channel info is cut short");
            return 0;
        }
        at = dataAt + 8 + rd32(d + ci + 4, be);
        if (!inside(a->size, at, codecBytes(a->info.codec, a->info.length))) {
            say(why, whySize, "its samples run past the end of the file");
            return 0;
        }
        a->ch[c].base = d + at;
        if (a->info.codec == NX_CODEC_DSP_ADPCM) {
            const unsigned dsp = ci + rd32(d + ci + 8 + 4, be);
            int k;
            if (!inside(size, dsp, 0x26)) {
                say(why, whySize, "its BFWAV channel info is cut short");
                return 0;
            }
            for (k = 0; k < 16; k++) {
                a->ch[c].coef[k] = rds16(d + dsp + k * 2, be);
            }
            a->ch[c].startH1 = rds16(d + dsp + 0x22, be);
            a->ch[c].startH2 = rds16(d + dsp + 0x24, be);
        }
    }
    a->blockSamples = a->info.length;
    a->blockCount = 1;
    a->blockStride = 0;
    a->blockSize = a->lastStride = 0;
    return finishInfo(a, why, whySize);
}

/* ---- Samples ---- */

static short clamp16(int v) {
    return (short)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
}

/* channel c's next sample at frame pos (DSP-ADPCM in order: the history carries over) */
static short sampleAt(NxAudio* a, Chan* c, unsigned pos) {
    const unsigned b = pos / a->blockSamples;
    const unsigned i = pos % a->blockSamples;
    const unsigned char* blk = c->base + (unsigned long)b * a->blockStride;
    if (b + 1 == a->blockCount && a->lastStride != 0) {
        /* the last block: its channels a padded size apart, not a block apart */
        const ptrdiff_t chan = (c - a->ch);
        blk = a->ch[0].base + (unsigned long)b * a->blockStride + (unsigned long)chan * a->lastStride;
    }
    switch (a->info.codec) {
    case NX_CODEC_PCM8:
        return (short)((signed char)blk[i] * 256);
    case NX_CODEC_PCM16:
        return rds16(blk + i * 2, a->be);
    default: {
        const unsigned char* f = blk + (i / DSP_FRAME_SAMPLES) * DSP_FRAME_BYTES;
        const unsigned j = i % DSP_FRAME_SAMPLES;
        const int scale = 1 << (f[0] & 0xF);
        const int idx = (f[0] >> 4) & 7;
        const unsigned char byte = f[1 + j / 2];
        int nib = (j & 1) ? (byte & 0xF) : (byte >> 4);
        int v;
        if (nib >= 8) {
            nib -= 16;
        }
        v = (nib * scale * 2048 + 1024 + c->coef[idx * 2] * c->h1 + c->coef[idx * 2 + 1] * c->h2) >> 11;
        c->h2 = c->h1;
        c->h1 = clamp16(v);
        return c->h1;
    }
    }
}

static void rewind0(NxAudio* a) {
    int c;
    for (c = 0; c < a->used; c++) {
        a->ch[c].h1 = a->ch[c].startH1;
        a->ch[c].h2 = a->ch[c].startH2;
    }
    a->pos = 0;
}

static void saveLoop(NxAudio* a) {
    int c;
    if (a->loopSaved || !a->info.hasLoop || a->pos != a->info.loopStart) {
        return;
    }
    for (c = 0; c < a->used; c++) {
        a->ch[c].loopH1 = a->ch[c].h1;
        a->ch[c].loopH2 = a->ch[c].h2;
    }
    a->loopSaved = 1;
}

int portNxAudioRead(NxAudio* a, short* out, int frames) {
    int n = 0;
    if (a == NULL || out == NULL) {
        return 0;
    }
    while (n < frames && a->pos < a->info.length) {
        short l, r;
        saveLoop(a);
        l = sampleAt(a, &a->ch[0], a->pos);
        r = a->used > 1 ? sampleAt(a, &a->ch[1], a->pos) : l;
        out[n * 2] = l;
        out[n * 2 + 1] = r;
        a->pos++;
        n++;
    }
    return n;
}

int portNxAudioSeek(NxAudio* a, unsigned frame) {
    int c;
    if (a == NULL) {
        return 0;
    }
    if (frame > a->info.length) {
        frame = a->info.length;
    }
    if (a->info.codec != NX_CODEC_DSP_ADPCM) {
        a->pos = frame; /* (PCM: any frame at once) */
        return 1;
    }
    if (a->loopSaved && frame == a->info.loopStart) {
        for (c = 0; c < a->used; c++) {
            a->ch[c].h1 = a->ch[c].loopH1;
            a->ch[c].h2 = a->ch[c].loopH2;
        }
        a->pos = frame;
        return 1;
    }
    if (frame < a->pos) {
        rewind0(a);
    }
    while (a->pos < frame) {
        saveLoop(a);
        for (c = 0; c < a->used; c++) {
            (void)sampleAt(a, &a->ch[c], a->pos);
        }
        a->pos++;
    }
    return 1;
}

/* ---- Opening ---- */

/* size: the bytes in data (the header's reads); total: the file's (its samples' reach) */
static NxAudio* parse(unsigned char* data, size_t size, size_t total, NxAudioInfo* info, char* why, size_t whySize) {
    NxAudio* a = calloc(1, sizeof(NxAudio));
    int ok = 0;
    if (a == NULL) {
        say(why, whySize, "out of memory");
        return NULL;
    }
    a->data = data;
    a->size = total;
    switch (portNxAudioProbe(data, size)) {
    case NX_AUDIO_BFSTM:
        ok = parseBfstm(a, data, size, why, whySize);
        break;
    case NX_AUDIO_BWAV:
        ok = parseBwav(a, data, size, why, whySize);
        break;
    case NX_AUDIO_BFWAV:
        ok = parseBfwav(a, data, size, why, whySize);
        break;
    case NX_AUDIO_BARS:
        say(why, whySize, "it is a BARS archive: its sounds are read one by one");
        break;
    default:
        say(why, whySize, "it isn't a BFSTM or BWAV file");
        break;
    }
    if (!ok) {
        free(a);
        return NULL;
    }
    if (info != NULL) {
        *info = a->info;
    }
    rewind0(a);
    return a;
}

int portNxAudioInspect(const unsigned char* data, size_t size, size_t total, NxAudioInfo* info, char* why,
                       size_t whySize) {
    NxAudio* a;
    say(why, whySize, "");
    a = parse((unsigned char*)data, size, total < size ? size : total, info, why, whySize);
    if (a == NULL) {
        return 0;
    }
    free(a); /* (the data stays the caller's) */
    return 1;
}

NxAudio* portNxAudioOpenMem(unsigned char* data, size_t size, NxAudioInfo* info, char* why, size_t whySize) {
    NxAudio* a;
    say(why, whySize, "");
    if (data == NULL) {
        say(why, whySize, "it can't be read");
        return NULL;
    }
    a = parse(data, size, size, info, why, whySize);
    if (a == NULL) {
        free(data);
    }
    return a;
}

NxAudio* portNxAudioOpen(FILE* f, unsigned long offset, unsigned long size, NxAudioInfo* info, char* why,
                         size_t whySize) {
    unsigned char* data;
    long end;
    say(why, whySize, "");
    if (f == NULL) {
        say(why, whySize, "it can't be opened");
        return NULL;
    }
    if (size == 0) {
        if (fseek(f, 0, SEEK_END) != 0 || (end = ftell(f)) < 0 || (unsigned long)end < offset) {
            fclose(f);
            say(why, whySize, "it can't be read");
            return NULL;
        }
        size = (unsigned long)end - offset;
    }
    if (size < 0x10 || size > MAX_FILE || fseek(f, (long)offset, SEEK_SET) != 0 ||
        (data = malloc((size_t)size)) == NULL) {
        fclose(f);
        say(why, whySize, "it is too small or too large to be music, or can't be read");
        return NULL;
    }
    if (fread(data, 1, (size_t)size, f) != (size_t)size) {
        fclose(f);
        free(data);
        say(why, whySize, "it can't be read whole");
        return NULL;
    }
    fclose(f);
    return portNxAudioOpenMem(data, (size_t)size, info, why, whySize);
}

void portNxAudioClose(NxAudio* a) {
    if (a != NULL) {
        free(a->data);
        free(a);
    }
}

/* ---- BARS ---- */

/* the name in an AMTA whose CRC-32 is one of the archive's hashes (any NUL-ended text in it) */
static void barsName(const unsigned char* d, size_t size, unsigned amta, const unsigned char* hashes, unsigned count,
                     int be, char* out, size_t outSize) {
    unsigned long len = 0x1000, i;
    if (!inside(size, amta, 0x10) || memcmp(d + amta, "AMTA", 4) != 0) {
        return;
    }
    {
        const int abe = byteOrder(d + amta + 4);
        const unsigned own = rd32(d + amta + 8, abe >= 0 ? abe : be);
        if (own >= 0x10 && own < len) {
            len = own;
        }
    }
    if (len > size - amta) {
        len = size - amta;
    }
    for (i = 0; i < len;) {
        unsigned long j = i;
        while (j < len && d[amta + j] >= 0x20 && d[amta + j] < 0x7F) {
            j++;
        }
        if (j < len && d[amta + j] == 0 && j > i && j - i < outSize) {
            const unsigned crc = portNxCrc32(d + amta + i, j - i);
            unsigned k;
            for (k = 0; k < count; k++) {
                if (rd32(hashes + k * 4, be) == crc) {
                    memcpy(out, d + amta + i, j - i);
                    out[j - i] = '\0';
                    return;
                }
            }
        }
        i = j + 1;
    }
}

int portNxBarsList(const unsigned char* d, size_t size, NxBarsEntry* out, int max) {
    int be, n = 0;
    unsigned count, k, table;
    if (d == NULL || size < 0x10 || memcmp(d, "BARS", 4) != 0 || (be = byteOrder(d + 8)) < 0) {
        return -1;
    }
    count = rd32(d + 0x0C, be);
    if (count > 0x10000 || !inside(size, 0x10, (unsigned long)count * 12)) {
        return -1;
    }
    table = 0x10 + count * 4;
    for (k = 0; k < count; k++) {
        const unsigned amta = rd32(d + table + k * 8, be);
        const unsigned bwav = rd32(d + table + k * 8 + 4, be);
        unsigned long next = size, q;
        if (!inside(size, bwav, 0x10) || memcmp(d + bwav, "BWAV", 4) != 0) {
            continue; /* (no wave here: a stream kept elsewhere, or a sound with none) */
        }
        /* its bytes: to the next part of the archive after it */
        for (q = 0; q < count; q++) {
            const unsigned a2 = rd32(d + table + q * 8, be), b2 = rd32(d + table + q * 8 + 4, be);
            if (a2 > bwav && a2 < next) {
                next = a2;
            }
            if (b2 > bwav && b2 < next) {
                next = b2;
            }
        }
        if (out != NULL && n < max) {
            NxBarsEntry* e = &out[n];
            memset(e, 0, sizeof(*e));
            snprintf(e->name, sizeof(e->name), "%u", k);
            barsName(d, size, amta, d + 0x10, count, be, e->name, sizeof(e->name));
            e->offset = bwav;
            e->size = (unsigned)(next - bwav);
        }
        n++;
    }
    return n;
}
