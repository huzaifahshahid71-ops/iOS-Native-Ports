/* Super Paper Mario's sound effects from the linked disc (port/include/port/spm_sound.h): RSAR 1.1, RWSD 1.2 and
 * DSP-ADPCM, read where they are and played through the port's mixer. Written from the public format notes only. */
#include "port/spm_sound.h"

#include "port/audio_mix.h"
#include "port/brstm.h"
#include "port/music.h"
#include "port/settings.h"
#include "port/spm.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BRSAR "/sound/wiimario_snd.brsar"
#define RATE 32000                  /* the mixer's */
#define VOICES 24
#define WAVES 96
#define CACHE_BYTES (24u << 20)
#define MAX_SAMPLES (48000u * 30u)  /* (a wave longer than 30 s isn't a sound effect) */
#define MAX_RWSD (1u << 20)
#define FADE_FRAMES 320             /* 10 ms out on a stop */
#define LEVEL 0.9f                  /* beside the game's own effects */

static char sLock;
#define LOCK() while (__atomic_test_and_set(&sLock, __ATOMIC_ACQUIRE))
#define UNLOCK() __atomic_clear(&sLock, __ATOMIC_RELEASE)

typedef struct Wave {
    int sound;
    short* pcm; /* stereo frames */
    unsigned frames;
    unsigned loopStart; /* loop: from here back at the end */
    int loop;
    int stereo; /* two channels (else one, copied to both sides) */
    unsigned rate;
    float pitch; /* the note's and the sound's */
    float gain;  /* the sound's and the note's volume */
    int users;   /* voices on it (under the lock) */
    unsigned lastUse;
} Wave;

typedef struct Voice {
    Wave* wave;
    int handle;
    double pos, step;
    int vol, pan;
    int fade, fadeLen; /* frames of the fade-out left, and its whole length */
    int cap;           /* tests: its capture (sCap index + 1), 0 none */
    int game;          /* played by the game's own name: Super Paper Mario's pan curve (panGains) */
} Voice;

static int sTried;   /* 1 read (sInfo != NULL), -1 failed */
static unsigned char* sSymb;
static size_t sSymbSize;
static unsigned char* sInfo;
static size_t sInfoSize;
static int sSounds;
static int* sSorted; /* sound indices by label */
static Wave sWave[WAVES];
static size_t sCacheBytes;
static unsigned sUse;
static Voice sVoice[VOICES];
static int sNextHandle = 1;
static int* sVol;
static int* sMute;

static unsigned rd32(const unsigned char* p) {
    return ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16) | ((unsigned)p[2] << 8) | p[3];
}

static unsigned rd16(const unsigned char* p) {
    return ((unsigned)p[0] << 8) | p[1];
}

static float rdf(const unsigned char* p) {
    unsigned u = rd32(p);
    float f;
    memcpy(&f, &u, 4);
    return f;
}

static int inside(size_t size, unsigned long at, unsigned long len) {
    return at <= size && len <= size - at;
}

static size_t readAt(unsigned long long off, void* buf, size_t n) {
    size_t got = portSpmReadAt(BRSAR, off, buf, n);
    if (got == 0) {
        got = portSpmReadAt(BRSAR + 1, off, buf, n);
    }
    return got;
}

/* ---- The archive ---- */

/* INFO's offsets count from its body (+8) */
static unsigned infoU32(unsigned at) {
    return inside(sInfoSize, 8ul + at, 4) ? rd32(sInfo + 8 + at) : 0xFFFFFFFFu;
}

/* the k-th entry of the table at at (count, then 8-byte references): its offset, or ~0 */
static unsigned tableEntry(unsigned at, unsigned k) {
    unsigned n = infoU32(at);
    if (n == 0xFFFFFFFFu || k >= n) {
        return 0xFFFFFFFFu;
    }
    return infoU32(at + 4 + 8 * k + 4);
}

static unsigned topTable(int which) { /* 0 sounds, 1 banks, 2 players, 3 files, 4 groups */
    return infoU32(8u * which + 4);
}

static const char* symbString(unsigned id) {
    unsigned table, off;
    if (!inside(sSymbSize, 8, 4)) {
        return NULL;
    }
    table = 8 + rd32(sSymb + 8);
    if (!inside(sSymbSize, table, 4) || id >= rd32(sSymb + table) || !inside(sSymbSize, table + 4 + 4ul * id, 4)) {
        return NULL;
    }
    off = 8 + rd32(sSymb + table + 4 + 4 * id);
    if (off >= sSymbSize || memchr(sSymb + off, 0, sSymbSize - off) == NULL) {
        return NULL;
    }
    return (const char*)sSymb + off;
}

static unsigned soundAt(int i) {
    return i >= 0 && i < sSounds ? tableEntry(topTable(0), (unsigned)i) : 0xFFFFFFFFu;
}

const char* portSpmSfxName(int i) {
    unsigned o = soundAt(i);
    return o == 0xFFFFFFFFu ? NULL : symbString(infoU32(o));
}

static int byLabel(const void* a, const void* b) {
    const char* x = portSpmSfxName(*(const int*)a);
    const char* y = portSpmSfxName(*(const int*)b);
    return strcmp(x != NULL ? x : "", y != NULL ? y : "");
}

static void dropArchive(void) {
    free(sSymb);
    free(sInfo);
    free(sSorted);
    sSymb = sInfo = NULL;
    sSorted = NULL;
    sSymbSize = sInfoSize = 0;
    sSounds = 0;
}

int portSpmSfxReady(void) {
    unsigned char h[0x28];
    unsigned symbOff, symbSize, infoOff, infoSize;
    int i;
    if (sTried != 0) {
        return sTried > 0 && portSpmLinked();
    }
    if (!portSpmLinked()) {
        return 0; /* (looked at again once linked) */
    }
    sTried = -1;
    if (sVol == NULL) {
        sVol = portSettingsDeclare("sfx_volume", 100, 0, 100);
        sMute = portSettingsDeclare("sfx_mute", 0, 0, 1);
    }
    if (readAt(0, h, sizeof(h)) != sizeof(h) || memcmp(h, "RSAR", 4) != 0 || rd16(h + 4) != 0xFEFF) {
        printf("[spm-sound] no sound archive (%s)\n", BRSAR);
        return 0;
    }
    symbOff = rd32(h + 0x10);
    symbSize = rd32(h + 0x14);
    infoOff = rd32(h + 0x18);
    infoSize = rd32(h + 0x1C);
    if (symbSize < 16 || symbSize > (8u << 20) || infoSize < 48 || infoSize > (8u << 20)) {
        return 0;
    }
    sSymb = (unsigned char*)malloc(symbSize);
    sInfo = (unsigned char*)malloc(infoSize);
    if (sSymb == NULL || sInfo == NULL || readAt(symbOff, sSymb, symbSize) != symbSize ||
        readAt(infoOff, sInfo, infoSize) != infoSize || memcmp(sSymb, "SYMB", 4) != 0 ||
        memcmp(sInfo, "INFO", 4) != 0) {
        dropArchive();
        return 0;
    }
    sSymbSize = symbSize;
    sInfoSize = infoSize;
    sSounds = (int)infoU32(topTable(0));
    if (sSounds <= 0 || sSounds > 0x10000) {
        dropArchive();
        return 0;
    }
    sSorted = (int*)malloc(sizeof(int) * (size_t)sSounds);
    if (sSorted == NULL) {
        dropArchive();
        return 0;
    }
    for (i = 0; i < sSounds; i++) {
        sSorted[i] = i;
    }
    qsort(sSorted, (size_t)sSounds, sizeof(int), byLabel);
    sTried = 1;
    printf("[spm-sound] archive read: %d sounds (RSAR %x.%x)\n", sSounds, h[6], h[7]);
    return 1;
}

int portSpmSfxCount(void) {
    return portSpmSfxReady() ? sSounds : 0;
}

/* The game's own names (SFX_*: what its code asks for) to the archive's sounds: sound/wiimario_snd.dat, lines of a
 * name and its numbers; for SFX_ ones: flags, volume, pan, the sound's index (0 with flags 8: none). The volume
 * (0-127) is the game's own level for that name, applied on top of the archive's (as TTYD's sound table's volume is
 * on its effects): Super Paper Mario plays SFX_BS_ZNB_LR_ATTACK1 at 60, SFX_BS_MONELA_STEP1 at 75, most at 90-127.
 * *vol gets it (127 when the line has none). */
static char* sDat;
static size_t sDatSize;
static int sDatTried;

static int datFind(const char* name, int* vol) {
    size_t at = 0, nl = strlen(name);
    if (!sDatTried) {
        sDatTried = 1;
        sDat = (char*)portSpmLoad("/sound/wiimario_snd.dat", 4u << 20, &sDatSize);
    }
    while (sDat != NULL && at < sDatSize) {
        size_t e = at;
        while (e < sDatSize && sDat[e] != '\r' && sDat[e] != '\n') {
            e++;
        }
        if (e - at == nl && memcmp(sDat + at, name, nl) == 0) {
            long v[4] = {0, 0, 0, 0};
            int k;
            for (k = 0; k < 4; k++) { /* the next four lines' numbers */
                while (e < sDatSize && (sDat[e] == '\r' || sDat[e] == '\n' || sDat[e] == ' ')) {
                    e++;
                }
                v[k] = strtol(sDat + e, NULL, 10);
                while (e < sDatSize && sDat[e] != '\r' && sDat[e] != '\n') {
                    e++;
                }
            }
            if (vol != NULL) {
                *vol = v[1] >= 0 && v[1] <= 127 ? (int)v[1] : 127;
            }
            return v[0] == 8 || v[3] <= 0 ? -1 : (int)v[3];
        }
        at = e + 1;
    }
    return -1;
}

int portSpmSfxFind(const char* label) {
    int lo = 0, hi;
    if (label == NULL || !portSpmSfxReady()) {
        return -1;
    }
    if (strncmp(label, "SFX_", 4) == 0) {
        const int i = datFind(label, NULL);
        return i < sSounds ? i : -1;
    }
    hi = sSounds - 1;
    while (lo <= hi) {
        const int mid = (lo + hi) / 2;
        const char* n = portSpmSfxName(sSorted[mid]);
        const int c = strcmp(n != NULL ? n : "", label);
        if (c == 0) {
            return sSorted[mid];
        }
        if (c < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

int portSpmSfxKind(int i) {
    unsigned o = soundAt(i);
    return o == 0xFFFFFFFFu || !inside(sInfoSize, 8ul + o, 0x20) ? 0 : sInfo[8 + o + 0x16];
}

/* ---- One wave sound's wave ---- */

/* sample index of a DSP nibble address (two header nibbles per 8-byte frame of 14 samples) */
static unsigned sampleOf(unsigned nibble) {
    return nibble / 16 * 14 + (nibble % 16 > 2 ? nibble % 16 - 2 : 0);
}

/* the file fid (an RWSD, RSEQ or RBNK: magic) and where its waves start, from its first group */
static unsigned char* loadFileAs(unsigned fid, const char* magic, size_t* size, unsigned long long* waveBase) {
    unsigned fo = tableEntry(topTable(3), fid), pos, g, idx, go, it, off, sz, woff;
    unsigned char* buf;
    if (fo == 0xFFFFFFFFu) {
        return NULL;
    }
    pos = tableEntry(infoU32(fo + 0x18), 0);
    if (pos == 0xFFFFFFFFu) {
        return NULL; /* (an external file) */
    }
    g = infoU32(pos);
    idx = infoU32(pos + 4);
    go = tableEntry(topTable(4), g);
    if (go == 0xFFFFFFFFu) {
        return NULL;
    }
    it = tableEntry(infoU32(go + 0x24), idx);
    if (it == 0xFFFFFFFFu) {
        return NULL;
    }
    off = infoU32(go + 0x10) + infoU32(it + 4);
    sz = infoU32(it + 8);
    woff = infoU32(go + 0x18) + infoU32(it + 12);
    if (sz < 0x20 || sz > MAX_RWSD || (buf = (unsigned char*)malloc(sz)) == NULL) {
        return NULL;
    }
    if (readAt(off, buf, sz) != sz || memcmp(buf, magic, 4) != 0) {
        free(buf);
        return NULL;
    }
    *size = sz;
    *waveBase = woff;
    return buf;
}

static unsigned char* loadFile(unsigned fid, size_t* size, unsigned long long* waveBase) {
    return loadFileAs(fid, "RWSD", size, waveBase);
}

static void decodeChannel(const unsigned char* src, size_t srcSize, const short* coefs, unsigned samples, short* out,
                          int stride) {
    short h1 = 0, h2 = 0, frame[14];
    unsigned done = 0;
    size_t at = 0;
    while (done < samples && at + 8 <= srcSize) {
        const unsigned n = samples - done < 14 ? samples - done : 14;
        unsigned k;
        brstmDspFrame(src + at, coefs, &h1, &h2, frame, (int)n);
        for (k = 0; k < n; k++) {
            out[(size_t)(done + k) * 2] = frame[k]; /* (out: this channel's side of the stereo frames) */
        }
        if (stride == 1) { /* (mono: the right side the same) */
            for (k = 0; k < n; k++) {
                out[(size_t)(done + k) * 2 + 1] = frame[k];
            }
        }
        done += n;
        at += 8;
    }
}

/* a wave's info at wo (RWSD/RBNK WAVE block) decoded to stereo frames; NULL if it can't */
static short* decodeWave(const unsigned char* f, size_t fs, unsigned wo, unsigned long long waveBase,
                         unsigned* frames, unsigned* loopStart, int* loop, unsigned* rateOut, int* stereo) {
    unsigned cto, ch, c, rate, ls, le, dl, n;
    short* pcm;
    unsigned char* src;
    size_t bytes;
    int ok = 1;
    if (!inside(fs, wo, 0x20) || f[wo] != 2) {
        return NULL; /* (DSP-ADPCM only: every SPM effect wave is) */
    }
    ch = f[wo + 2];
    rate = ((unsigned)f[wo + 3] << 16) | rd16(f + wo + 4);
    ls = rd32(f + wo + 8);
    le = rd32(f + wo + 12);
    cto = rd32(f + wo + 16);
    dl = rd32(f + wo + 20);
    if (ch < 1 || ch > 2 || rate < 1000 || rate > 96000 || le < 2 || sampleOf(le) + 1 > MAX_SAMPLES ||
        !inside(fs, wo + cto, 4ul * ch)) {
        return NULL;
    }
    n = sampleOf(le) + 1;
    *loop = f[wo + 1] != 0;
    *loopStart = *loop ? sampleOf(ls) : 0;
    if (*loopStart >= n) {
        *loop = 0;
        *loopStart = 0;
    }
    *rateOut = rate;
    *frames = n;
    *stereo = ch == 2;
    pcm = (short*)calloc((size_t)n * 2, sizeof(short));
    bytes = ((size_t)le / 16 + 1) * 8;
    src = (unsigned char*)malloc(bytes);
    if (pcm == NULL || src == NULL) {
        free(pcm);
        free(src);
        return NULL;
    }
    for (c = 0; c < ch; c++) {
        const unsigned ci = wo + rd32(f + wo + cto + 4 * c);
        unsigned ad, k;
        short coefs[16];
        if (!inside(fs, ci, 8) || !inside(fs, (ad = wo + rd32(f + ci + 4)), 32)) {
            ok = 0;
            break;
        }
        for (k = 0; k < 16; k++) {
            coefs[k] = (short)rd16(f + ad + 2 * k);
        }
        if (readAt(waveBase + dl + rd32(f + ci), src, bytes) != bytes) {
            ok = 0;
            break;
        }
        decodeChannel(src, bytes, coefs, n, pcm + c, ch == 2 ? 2 : 1);
    }
    free(src);
    if (!ok) {
        free(pcm);
        return NULL;
    }
    return pcm;
}

/* decodes sound i into w; 1 if it plays */
static int buildWave(int i, Wave* w) {
    const unsigned o = soundAt(i);
    unsigned fid, sub, data, wave, e, nt, note, wi, wo;
    unsigned char* f;
    size_t fs = 0;
    unsigned long long waveBase = 0;
    float notePitch, infoPitch;
    int noteVol, ok = 0;
    if (o == 0xFFFFFFFFu || portSpmSfxKind(i) != 3) {
        return 0;
    }
    fid = infoU32(o + 4);
    sub = infoU32(infoU32(o + 0x1C));
    f = loadFile(fid, &fs, &waveBase);
    if (f == NULL) {
        return 0;
    }
    data = rd32(f + 0x10);
    wave = rd32(f + 0x18);
    if (!inside(fs, data, 12) || !inside(fs, wave, 12) || sub >= rd32(f + data + 8) ||
        !inside(fs, data + 12 + 8ul * sub, 8)) {
        goto done;
    }
#define D(x) (data + 8 + (x)) /* DATA's offsets count from its body */
    e = D(rd32(f + data + 12 + 8 * sub + 4));
    if (!inside(fs, e, 24)) {
        goto done;
    }
    infoPitch = inside(fs, D(rd32(f + e + 4)), 8) ? rdf(f + D(rd32(f + e + 4))) : 1.0f;
    nt = D(rd32(f + e + 20));
    if (!inside(fs, nt, 12) || rd32(f + nt) == 0) {
        goto done;
    }
    note = D(rd32(f + nt + 8));
    if (!inside(fs, note, 20)) {
        goto done;
    }
#undef D
    wi = rd32(f + note);
    noteVol = f[note + 13];
    notePitch = rdf(f + note + 16);
    if (wi >= rd32(f + wave + 8) || !inside(fs, wave + 12 + 4ul * wi, 4)) {
        goto done;
    }
    wo = wave + rd32(f + wave + 12 + 4 * wi);
    if (!inside(fs, wo, 0x20)) {
        goto done;
    }
    w->pcm = decodeWave(f, fs, wo, waveBase, &w->frames, &w->loopStart, &w->loop, &w->rate, &w->stereo);
    if (w->pcm == NULL) {
        goto done;
    }
    w->pitch = (notePitch > 0.01f && notePitch < 100.0f ? notePitch : 1.0f) *
               (infoPitch > 0.01f && infoPitch < 100.0f ? infoPitch : 1.0f);
    w->gain = (float)sInfo[8 + o + 0x14] / 127.0f * (float)noteVol / 127.0f;
    ok = 1;
done:
    free(f);
    return ok;
}

/* the wave of sound i, decoded or from the cache (main thread) */
static Wave* waveFor(int i) {
    int k, freeSlot = -1, oldest = -1;
    for (k = 0; k < WAVES; k++) {
        if (sWave[k].pcm != NULL && sWave[k].sound == i) {
            sWave[k].lastUse = ++sUse;
            return &sWave[k];
        }
    }
    /* room: drop the least recently used waves no voice plays */
    LOCK();
    for (k = 0; k < WAVES; k++) {
        if (sWave[k].pcm == NULL) {
            if (freeSlot < 0) {
                freeSlot = k;
            }
        } else if (sWave[k].users == 0 && (oldest < 0 || sWave[k].lastUse < sWave[oldest].lastUse)) {
            oldest = k;
        }
    }
    while ((freeSlot < 0 || sCacheBytes > CACHE_BYTES) && oldest >= 0) {
        sCacheBytes -= (size_t)sWave[oldest].frames * 4;
        free(sWave[oldest].pcm);
        sWave[oldest].pcm = NULL;
        if (freeSlot < 0) {
            freeSlot = oldest;
        }
        oldest = -1;
        for (k = 0; k < WAVES; k++) {
            if (sWave[k].pcm != NULL && sWave[k].users == 0 &&
                (oldest < 0 || sWave[k].lastUse < sWave[oldest].lastUse)) {
                oldest = k;
            }
        }
    }
    UNLOCK();
    if (freeSlot < 0) {
        return NULL;
    }
    {
        Wave w;
        memset(&w, 0, sizeof(w));
        if (!buildWave(i, &w)) {
            return NULL;
        }
        w.sound = i;
        w.lastUse = ++sUse;
        LOCK();
        sWave[freeSlot] = w;
        sCacheBytes += (size_t)w.frames * 4;
        UNLOCK();
    }
    return &sWave[freeSlot];
}

static int clamp127(int v) {
    return v < 0 ? 0 : v > 127 ? 127 : v;
}

/* The gains of a one-channel sound at pan p (-1 left, 0 centre, 1 right) into the left and right sides. game: the
 * sound was asked for by the game's own name (SFX_*), so it is levelled as Super Paper Mario levels it: NW4R's
 * square-root pan curve, under which a centred one-channel sound is sqrt(1/2) (-3 dB) on each side and the power is
 * the same anywhere across. Sounds asked for by the archive's own names (the Pixls', and Luigi's voice clips, those
 * matched to TTYD's level by measurement) keep the port's law: full on the near side, the far side falling. */
static void panGains(float p, int game, float* gl, float* gr) {
    p = p < -1.0f ? -1.0f : p > 1.0f ? 1.0f : p;
    if (game) {
        *gl = sqrtf((1.0f - p) * 0.5f);
        *gr = sqrtf((1.0f + p) * 0.5f);
    } else {
        *gl = p <= 0.0f ? 1.0f : 1.0f - p;
        *gr = p >= 0.0f ? 1.0f : 1.0f + p;
    }
}

/* ---- Tests ($TTYD_SPM_SFX_DUMP=<folder>): each sound's own part of the mix ----
 * A sound's first CAP_FRAMES as the mixer made them (its volumes, pitch and pan, before the bus's clamp), written
 * for each play as <folder>/spm_<label>#<n>.wav (n counts that label's plays from 0, as the log's lines do; a
 * sequence's random notes differ each play): the audio oracle looks for each play's own render in the mix where
 * the log says it started (a sound at half pitch rising under another's tail leaves no onset an ear-less check can
 * see). Nothing else keeps it. */
#define CAPS 8
#define CAP_FRAMES (RATE * 3 / 4)
#define DUMPED_MAX 256
#define DUMPS_EACH 16 /* plays of one label dumped (a sequence's random notes differ each play) */

typedef struct Cap {
    float* pcm; /* stereo frames; NULL free */
    unsigned n; /* frames mixed into it so far */
    int handle; /* the sound's */
    int play;   /* its label's play number */
    char name[64];
} Cap;

static Cap sCap[CAPS];
static int sDumpOn = -1;
static char sDumpDir[512];
static char sDumped[DUMPED_MAX][64];
static int sDumpedPlays[DUMPED_MAX];
static int sDumpedN;

/* a capture for label's new sound (main thread, before it's handed to the mixer): its index + 1, 0 none */
static int capNew(const char* label) {
    int k, slot = -1, play;
    float* pcm;
    if (sDumpOn < 0) {
        const char* e = getenv("TTYD_SPM_SFX_DUMP");
        sDumpOn = e != NULL && e[0] != '\0';
        if (sDumpOn) {
            snprintf(sDumpDir, sizeof(sDumpDir), "%s", e);
        }
    }
    if (!sDumpOn || label == NULL) {
        return 0;
    }
    for (k = 0; k < sDumpedN && strncmp(sDumped[k], label, sizeof(sDumped[k])) != 0; k++) {
    }
    if (k == sDumpedN) {
        if (sDumpedN >= DUMPED_MAX) {
            return 0;
        }
        snprintf(sDumped[sDumpedN], sizeof(sDumped[0]), "%s", label);
        sDumpedPlays[sDumpedN++] = 0;
    }
    play = sDumpedPlays[k]++; /* (every play counted, dumped or not: the numbers stay the log's) */
    if (play >= DUMPS_EACH) {
        return 0;
    }
    LOCK();
    for (k = 0; k < CAPS && slot < 0; k++) {
        if (sCap[k].pcm == NULL && sCap[k].name[0] == '\0') {
            slot = k;
            sCap[k].name[0] = '?'; /* (taken) */
        }
    }
    UNLOCK();
    if (slot < 0) {
        return 0;
    }
    pcm = (float*)calloc((size_t)CAP_FRAMES * 2, sizeof(float));
    if (pcm == NULL) {
        sCap[slot].name[0] = '\0';
        return 0;
    }
    LOCK();
    sCap[slot].pcm = pcm;
    sCap[slot].n = 0;
    sCap[slot].handle = 0;
    sCap[slot].play = play;
    snprintf(sCap[slot].name, sizeof(sCap[slot].name), "%s", label);
    UNLOCK();
    return slot + 1;
}

/* adds one frame of a sound's own output at its capture's frame `at` from this mix's start (audio thread) */
static void capAdd(int c, unsigned at, float l, float r) {
    Cap* k;
    if (c <= 0 || c > CAPS || (k = &sCap[c - 1])->pcm == NULL || k->n + at >= CAP_FRAMES) {
        return;
    }
    k->pcm[(size_t)(k->n + at) * 2] += l;
    k->pcm[(size_t)(k->n + at) * 2 + 1] += r;
}

static void put32le(unsigned char* p, unsigned v) {
    p[0] = (unsigned char)v, p[1] = (unsigned char)(v >> 8), p[2] = (unsigned char)(v >> 16);
    p[3] = (unsigned char)(v >> 24);
}

/* a finished capture to its file (any thread, outside the lock) */
static void capWrite(const char* name, int play, const float* pcm, unsigned frames) {
    char path[700];
    unsigned char h[44];
    unsigned k;
    FILE* f;
    snprintf(path, sizeof(path), "%s/spm_%s#%d.wav", sDumpDir, name, play);
    f = fopen(path, "wb");
    if (f == NULL) {
        return;
    }
    memcpy(h, "RIFF", 4);
    put32le(h + 4, 36 + frames * 4u);
    memcpy(h + 8, "WAVEfmt ", 8);
    put32le(h + 16, 16);
    h[20] = 1, h[21] = 0, h[22] = 2, h[23] = 0;
    put32le(h + 24, RATE);
    put32le(h + 28, RATE * 4u);
    h[32] = 4, h[33] = 0, h[34] = 16, h[35] = 0;
    memcpy(h + 36, "data", 4);
    put32le(h + 40, frames * 4u);
    fwrite(h, 1, sizeof(h), f);
    for (k = 0; k < frames * 2; k++) {
        const float y = pcm[k];
        const short v = (short)(y > 32767.0f ? 32767 : y < -32768.0f ? -32768 : (int)y);
        unsigned char b[2];
        b[0] = (unsigned char)(v & 0xFF), b[1] = (unsigned char)((unsigned short)v >> 8);
        fwrite(b, 1, 2, f);
    }
    fclose(f);
    if (play == 0) {
        printf("[spm-sound] %s: its own render dumped (%u frames)\n", name, frames);
        fflush(stdout);
    }
    { /* its balance, left over right (tests: a voice heard on one side only shows as tens of dB) */
        double el = 1e-9, er = 1e-9;
        for (k = 0; k < frames; k++) {
            el += (double)pcm[k * 2] * pcm[k * 2];
            er += (double)pcm[k * 2 + 1] * pcm[k * 2 + 1];
        }
        if (el + er > 1.0) { /* (silent: no line) */
            printf("[spm-sound] %s#%d: left/right %+.1f dB\n", name, play, 10.0 * log10(el / er));
            fflush(stdout);
        }
    }
}

/* ---- SEQ sounds: an RSEQ sequence (NW4R's MML commands) on an RBNK bank's instruments ----
 * The sequence runs in the mixer (ticks of 60 / (tempo x timebase) s, envelopes and gains per 1 ms chunk). Every
 * wave the sequence can reach (its programs' instruments, at any key and velocity) is decoded on the main thread at
 * play; the audio thread only reads. A sequence that idles in a loop (Tippi's search loops) plays until stopped. */

#define SEQS 8
#define TRACKS 16
#define SEQ_VOICES 32
#define SEQ_STACK 4
#define SEQ_STEPS 256          /* commands one track may run in one tick (a loop without a wait stops it) */
#define BANK_WAVES 160         /* decoded bank waves kept */
#define MAX_SEQFILE (1u << 20) /* RSEQ / RBNK */
#define CHUNK 32               /* frames per sequencer step: 1 ms */
#define ENV_MIN (-90.4f)       /* dB: silent */

typedef struct BankWave {
    unsigned fid; /* the bank's file */
    unsigned index;
    short* pcm; /* stereo frames; NULL free */
    unsigned frames, loopStart, rate;
    int loop;
    int stereo;
    int users; /* sequences holding it (main thread) */
    unsigned lastUse;
} BankWave;

typedef struct Track {
    unsigned pos;
    int wait;
    unsigned char on, noteWait, prg, vol, vol2, pan, bendRange, cmp;
    signed char bend, transpose;
    short adsr[4]; /* -1: the instrument's */
    unsigned stack[SEQ_STACK];
    short loops[SEQ_STACK]; /* -1 a call, else a loop's passes left (0: forever) */
    int sp;
} Track;

typedef struct Seq {
    int handle;  /* 0 free */
    int state;   /* 1 playing, 2 over (the main thread frees it) */
    int started; /* its tracks ran their first commands */
    int sound;
    unsigned char* code; /* the RSEQ's sequence data */
    size_t codeSize;
    unsigned char* bank; /* the RBNK */
    size_t bankSize;
    unsigned bankData; /* its DATA block */
    BankWave** waves;  /* by the bank's wave index (NULL: not reachable) */
    unsigned nWaves;
    Track tr[TRACKS];
    int tempo, timebase, mainVol;
    double acc; /* frames toward the next tick */
    short vars[16];
    int vol, pan;
    float pitch, gain; /* the play call's pitch; the sound's volume */
    int fade;
    int cap;  /* tests: its capture (sCap index + 1), 0 none */
    int game; /* played by the game's own name: Super Paper Mario's pan curve (panGains) */
} Seq;

typedef struct SeqVoice {
    Seq* seq; /* NULL free */
    int track;
    BankWave* w;
    double pos;
    float base; /* rate step at the note's key, before bend and the play pitch */
    int vel, left, stage; /* stage 0 attack, 1 decay, 2 sustain, 3 release */
    float env;            /* dB */
    unsigned char a, d, s, r, ivol, ipan;
    unsigned age;
} SeqVoice;

static Seq sSeq[SEQS];
static SeqVoice sSeqVoice[SEQ_VOICES];
static BankWave sBankWave[BANK_WAVES];
static short sGlobalVar[16];
static unsigned sSeqAge, sRand = 0x2545F491u;

/* wave wi of the bank file f (fid), decoded or from the cache; its user count raised (main thread) */
static BankWave* bankWave(unsigned fid, const unsigned char* f, size_t fs, unsigned long long waveBase, unsigned wi) {
    unsigned wb, wo;
    int k, slot = -1;
    BankWave w;
    for (k = 0; k < BANK_WAVES; k++) {
        if (sBankWave[k].pcm != NULL && sBankWave[k].fid == fid && sBankWave[k].index == wi) {
            sBankWave[k].users++;
            sBankWave[k].lastUse = ++sUse;
            return &sBankWave[k];
        }
    }
    wb = rd32(f + 0x18);
    if (!inside(fs, wb, 12) || wi >= rd32(f + wb + 8) || !inside(fs, wb + 12 + 8ul * wi, 8)) {
        return NULL;
    }
    wo = wb + 8 + rd32(f + wb + 12 + 8 * wi + 4); /* (the WAVE block's references count from its body) */
    memset(&w, 0, sizeof(w));
    w.pcm = decodeWave(f, fs, wo, waveBase, &w.frames, &w.loopStart, &w.loop, &w.rate, &w.stereo);
    if (w.pcm == NULL) {
        return NULL;
    }
    for (k = 0; k < BANK_WAVES; k++) { /* a free slot, else the least recently used one no sequence holds */
        if (sBankWave[k].pcm == NULL) {
            slot = k;
            break;
        }
        if (sBankWave[k].users == 0 && (slot < 0 || sBankWave[k].lastUse < sBankWave[slot].lastUse)) {
            slot = k;
        }
    }
    if (slot < 0) {
        free(w.pcm);
        return NULL;
    }
    LOCK();
    free(sBankWave[slot].pcm);
    w.fid = fid;
    w.index = wi;
    w.users = 1;
    w.lastUse = ++sUse;
    sBankWave[slot] = w;
    UNLOCK();
    return &sBankWave[slot];
}

static unsigned seqRandom(void) {
    sRand = sRand * 1103515245u + 12345u;
    return sRand >> 8;
}

static int seqVar(const Seq* q, int i) {
    if (q == NULL) {
        return 0;
    }
    return i < 16 ? q->vars[i] : i < 32 ? sGlobalVar[i - 16] : -1; /* (track variables: none) */
}

static void seqSetVar(Seq* q, int i, int v) {
    v = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
    if (i < 16) {
        q->vars[i] = (short)v;
    } else if (i < 32) {
        sGlobalVar[i - 16] = (short)v;
    }
}

/* One command. op: 0x00-0x7F a note (a key, b velocity, c length), else the command byte (0xF000 | sub for the
 * 0xF0 ones); a, b its arguments; iff: run only if the track's last compare held; lit: its argument was literal. */
typedef struct SeqCmd {
    int op, a, b, c, iff, lit;
    unsigned next;
} SeqCmd;

static int seqVlq(const unsigned char* p, size_t n, unsigned* at, int* out) {
    int v = 0, k;
    for (k = 0; k < 4 && *at < n; k++) {
        const unsigned char c = p[(*at)++];
        v = (v << 7) | (c & 0x7F);
        if (!(c & 0x80)) {
            *out = v;
            return 1;
        }
    }
    return 0;
}

/* an argument: kind 1 u8, 2 s16, 3 variable-length; prefix 1 random (s16 min, s16 max), 2 variable (u8) */
static int seqArg(const Seq* q, const unsigned char* p, size_t n, unsigned* at, int kind, int prefix, int* out) {
    if (prefix == 1) {
        int lo, hi;
        if (!inside(n, *at, 4)) {
            return 0;
        }
        lo = (short)rd16(p + *at);
        hi = (short)rd16(p + *at + 2);
        *at += 4;
        *out = q != NULL && hi > lo ? lo + (int)(seqRandom() % (unsigned)(hi - lo + 1)) : lo;
        return 1;
    }
    if (prefix == 2) {
        if (*at >= n) {
            return 0;
        }
        *out = seqVar(q, p[(*at)++]);
        return 1;
    }
    if (kind == 3) {
        return seqVlq(p, n, at, out);
    }
    if (!inside(n, *at, (unsigned long)kind)) {
        return 0;
    }
    *out = kind == 1 ? p[*at] : (short)rd16(p + *at);
    *at += (unsigned)kind;
    return 1;
}

static int seqDecode(const Seq* q, const unsigned char* p, size_t n, unsigned at, SeqCmd* c) {
    int op, prefix = 0;
    memset(c, 0, sizeof(*c));
    for (;;) {
        if (at >= n) {
            return 0;
        }
        op = p[at++];
        if (op == 0xA0) {
            prefix = 1;
        } else if (op == 0xA1) {
            prefix = 2;
        } else if (op == 0xA2) {
            c->iff = 1;
        } else if (op >= 0xA3 && op <= 0xA5) {
            return 0; /* (time prefixes: SPM's sequences use none) */
        } else {
            break;
        }
    }
    c->op = op;
    c->lit = prefix == 0;
    if (op < 0x80) {
        if (at >= n) {
            return 0;
        }
        c->a = op;
        c->b = p[at++];
        if (!seqArg(q, p, n, &at, 3, prefix, &c->c)) {
            return 0;
        }
    } else if (op == 0x80 || op == 0x81) {
        if (!seqArg(q, p, n, &at, 3, prefix, &c->a)) {
            return 0;
        }
    } else if (op == 0x88) {
        if (!inside(n, at, 4)) {
            return 0;
        }
        c->a = p[at];
        c->b = (int)(rd32(p + at) & 0xFFFFFFu);
        at += 4;
    } else if (op == 0x89 || op == 0x8A) {
        if (!inside(n, at, 3)) {
            return 0;
        }
        c->a = (int)(((unsigned)p[at] << 16) | rd16(p + at + 1));
        at += 3;
    } else if (op >= 0xB0 && op <= 0xDF) {
        if (!seqArg(q, p, n, &at, 1, prefix, &c->a)) {
            return 0;
        }
    } else if (op >= 0xE0 && op <= 0xE3) {
        if (!seqArg(q, p, n, &at, 2, prefix, &c->a)) {
            return 0;
        }
    } else if (op == 0xF0) {
        int sub;
        if (at >= n) {
            return 0;
        }
        sub = p[at++];
        c->op = 0xF000 | sub;
        if (sub >= 0x80 && sub <= 0x95) {
            if (at >= n) {
                return 0;
            }
            c->a = p[at++];
            if (!seqArg(q, p, n, &at, 2, prefix, &c->b)) {
                return 0;
            }
        } else if (sub == 0xE0) { /* (a user callback: nothing here) */
            if (!inside(n, at, 2)) {
                return 0;
            }
            at += 2;
        } else {
            return 0;
        }
    } else if (op == 0xFE) {
        if (!inside(n, at, 2)) {
            return 0;
        }
        c->a = (int)rd16(p + at);
        at += 2;
    } else if (op != 0xFC && op != 0xFD && op != 0xFF) {
        return 0;
    }
    c->next = at;
    return 1;
}

/* the bank's instrument (InstParam offset) for program prg at key and velocity, or 0 */
static unsigned seqInst(const unsigned char* f, size_t n, unsigned data, int prg, int key, int vel) {
    unsigned r, typ, off;
    int lvl;
    if (!inside(n, data + 8, 4) || prg < 0 || (unsigned)prg >= rd32(f + data + 8) ||
        !inside(n, data + 12 + 8ul * (unsigned)prg, 8)) {
        return 0;
    }
    r = data + 12 + 8 * (unsigned)prg;
    for (lvl = 0; lvl < 4; lvl++) { /* program -> key region -> velocity region -> instrument */
        const int x = lvl == 0 ? key : vel;
        unsigned o;
        typ = f[r + 1];
        off = rd32(f + r + 4);
        o = data + 8 + off; /* (DATA's references count from its body) */
        if (typ == 1) {
            return inside(n, o, 20) ? o : 0;
        }
        if (typ == 2) { /* u8 count, u8 top keys[count], references from the next 4-byte boundary */
            unsigned cnt, i = 0;
            if (!inside(n, o, 1) || (cnt = f[o]) == 0 || !inside(n, o + 1, cnt)) {
                return 0;
            }
            while (i + 1 < cnt && x > f[o + 1 + i]) {
                i++;
            }
            r = o + ((1 + cnt + 3) & ~3u) + 8 * i;
        } else if (typ == 3) { /* u8 min, u8 max, 2 pad, a reference per value */
            if (!inside(n, o, 4) || x < f[o] || x > f[o + 1]) {
                return 0;
            }
            r = o + 4 + 8 * (unsigned)(x - f[o]);
        } else {
            return 0;
        }
        if (!inside(n, r, 8)) {
            return 0;
        }
    }
    return 0;
}

/* marks every wave index the reference at r reaches (main thread) */
static void seqMarkWaves(const unsigned char* f, size_t n, unsigned data, unsigned r, int depth, unsigned char* mark,
                         unsigned nWaves) {
    unsigned typ, o, k, cnt;
    if (depth > 3 || !inside(n, r, 8)) {
        return;
    }
    typ = f[r + 1];
    o = data + 8 + rd32(f + r + 4);
    if (typ == 1) {
        if (inside(n, o, 20) && rd32(f + o) < nWaves) {
            mark[rd32(f + o)] = 1;
        }
    } else if (typ == 2 && inside(n, o, 1) && (cnt = f[o]) > 0) {
        for (k = 0; k < cnt; k++) {
            seqMarkWaves(f, n, data, o + ((1 + cnt + 3) & ~3u) + 8 * k, depth + 1, mark, nWaves);
        }
    } else if (typ == 3 && inside(n, o, 4) && f[o] <= f[o + 1]) {
        for (k = 0; k <= (unsigned)(f[o + 1] - f[o]); k++) {
            seqMarkWaves(f, n, data, o + 4 + 8 * k, depth + 1, mark, nWaves);
        }
    }
}

/* the programs the sequence from start can select (prg[128]; all = 1 if one is chosen at run time) */
static void seqPrograms(const unsigned char* p, size_t n, unsigned start, unsigned char* prg, int* all) {
    unsigned todo[64];
    int nt = 0, steps = 0;
    unsigned char* seen = (unsigned char*)calloc(n + 1, 1);
    if (seen == NULL) {
        *all = 1;
        return;
    }
    todo[nt++] = start;
    while (nt > 0 && steps < 65536) {
        unsigned at = todo[--nt];
        SeqCmd c;
        while (at < n && !seen[at] && steps++ < 65536) {
            seen[at] = 1;
            if (!seqDecode(NULL, p, n, at, &c)) {
                break;
            }
            if (c.op == 0x81) {
                if (c.lit && c.a < 128) {
                    prg[c.a] = 1;
                } else {
                    *all = 1;
                }
            }
            if ((c.op == 0x88 || c.op == 0x8A || c.op == 0x89) && nt < 64) {
                todo[nt++] = (unsigned)(c.op == 0x88 ? c.b : c.a);
            }
            if ((c.op == 0x89 || c.op == 0xFD || c.op == 0xFF) && !c.iff) {
                break;
            }
            at = c.next;
        }
    }
    free(seen);
}

static void seqTrackInit(Track* t, unsigned pos) {
    memset(t, 0, sizeof(*t));
    t->on = 1;
    t->pos = pos;
    t->noteWait = 1;
    t->vol = t->vol2 = 127;
    t->pan = 64;
    t->bendRange = 2;
    t->cmp = 1;
    t->adsr[0] = t->adsr[1] = t->adsr[2] = t->adsr[3] = -1;
}

/* frees a sequence slot that is over (main thread) */
static void seqFree(Seq* q) {
    unsigned k;
    for (k = 0; q->waves != NULL && k < q->nWaves; k++) {
        if (q->waves[k] != NULL) {
            q->waves[k]->users--;
        }
    }
    free(q->waves);
    free(q->code);
    free(q->bank);
    memset(q, 0, sizeof(*q));
}

/* loads SEQ sound i and every wave it can reach into q (main thread); 1 if it plays */
static int seqLoad(int i, Seq* q) {
    const unsigned o = soundAt(i);
    unsigned det, start, bo, fid, data, body, end, wb, k;
    size_t fs = 0, bs = 0;
    unsigned long long wbase = 0, bwave = 0;
    unsigned char* f;
    unsigned char prg[128];
    unsigned char* mark;
    int all = 0, p, any = 0;
    memset(q, 0, sizeof(*q));
    if (o == 0xFFFFFFFFu || portSpmSfxKind(i) != 1) {
        return 0;
    }
    det = infoU32(o + 0x1C);
    start = infoU32(det);
    bo = tableEntry(topTable(1), infoU32(det + 4));
    if (det == 0xFFFFFFFFu || bo == 0xFFFFFFFFu) {
        return 0;
    }
    f = loadFileAs(infoU32(o + 4), "RSEQ", &fs, &wbase);
    if (f == NULL) {
        return 0;
    }
    data = rd32(f + 0x10);
    if (!inside(fs, data, 12) || (body = data + rd32(f + data + 8)) > fs ||
        (end = data + rd32(f + data + 4)) > fs || end <= body || start >= end - body) {
        free(f);
        return 0;
    }
    memmove(f, f + body, end - body);
    q->code = f;
    q->codeSize = end - body;
    fid = infoU32(bo + 4);
    q->bank = loadFileAs(fid, "RBNK", &bs, &bwave);
    q->bankSize = bs;
    if (q->bank == NULL || !inside(bs, 0x18, 4) || !inside(bs, (q->bankData = rd32(q->bank + 0x10)), 12) ||
        !inside(bs, (wb = rd32(q->bank + 0x18)), 12) || (q->nWaves = rd32(q->bank + wb + 8)) == 0 ||
        q->nWaves > 4096) {
        seqFree(q);
        return 0;
    }
    memset(prg, 0, sizeof(prg));
    prg[0] = 1; /* (a track starts on program 0) */
    seqPrograms(q->code, q->codeSize, start, prg, &all);
    mark = (unsigned char*)calloc(q->nWaves, 1);
    q->waves = (BankWave**)calloc(q->nWaves, sizeof(BankWave*));
    if (mark == NULL || q->waves == NULL) {
        free(mark);
        seqFree(q);
        return 0;
    }
    for (p = 0; p < 128; p++) {
        if ((all || prg[p]) && (unsigned)p < rd32(q->bank + q->bankData + 8)) {
            seqMarkWaves(q->bank, bs, q->bankData, q->bankData + 12 + 8 * (unsigned)p, 0, mark, q->nWaves);
        }
    }
    for (k = 0; k < q->nWaves; k++) {
        if (mark[k] && (q->waves[k] = bankWave(fid, q->bank, bs, bwave, k)) != NULL) {
            any = 1;
        }
    }
    free(mark);
    if (!any) {
        seqFree(q);
        return 0;
    }
    q->sound = i;
    q->tempo = 120;
    q->timebase = 48;
    q->mainVol = 127;
    for (k = 0; k < 16; k++) {
        q->vars[k] = -1;
    }
    seqTrackInit(&q->tr[0], start);
    q->gain = (float)sInfo[8 + o + 0x14] / 127.0f;
    return 1;
}

static float seqSq(int v) {
    return (float)v * (float)v / (127.0f * 127.0f);
}

static void seqNoteOn(Seq* q, int ti, int key, int vel, int len) {
    const Track* t = &q->tr[ti];
    const unsigned ip = seqInst(q->bank, q->bankSize, q->bankData, t->prg, key, vel);
    const unsigned char* f = q->bank;
    SeqVoice* v = NULL;
    unsigned wi;
    float tune;
    int k;
    if (ip == 0 || (wi = rd32(f + ip)) >= q->nWaves || q->waves[wi] == NULL) {
        return;
    }
    for (k = 0; k < SEQ_VOICES && v == NULL; k++) {
        if (sSeqVoice[k].seq == NULL) {
            v = &sSeqVoice[k];
        }
    }
    for (k = 0; k < SEQ_VOICES && v == NULL; k++) { /* all busy: the oldest releasing one, else the oldest */
        if (sSeqVoice[k].stage == 3 && (v == NULL || sSeqVoice[k].age < v->age)) {
            v = &sSeqVoice[k];
        }
    }
    for (k = 0; k < SEQ_VOICES && v == NULL; k++) {
        if (v == NULL || sSeqVoice[k].age < v->age) {
            v = &sSeqVoice[k];
        }
    }
    tune = rdf(f + ip + 16);
    if (!(tune > 0.01f && tune < 100.0f)) {
        tune = 1.0f;
    }
    v->seq = q;
    v->track = ti;
    v->w = q->waves[wi];
    v->pos = 0.0;
    v->base = (float)v->w->rate / RATE * tune * powf(2.0f, (float)(key - f[ip + 12]) / 12.0f);
    v->vel = vel;
    v->left = len > 0 ? len : -1; /* (length 0: held; a one-shot wave ends by itself, a loop plays until the sound stops) */
    v->a = (unsigned char)(t->adsr[0] >= 0 ? t->adsr[0] : f[ip + 4]);
    v->d = (unsigned char)(t->adsr[1] >= 0 ? t->adsr[1] : f[ip + 5]);
    v->s = (unsigned char)(t->adsr[2] >= 0 ? t->adsr[2] : f[ip + 6]);
    v->r = (unsigned char)(t->adsr[3] >= 0 ? t->adsr[3] : f[ip + 7]);
    v->ivol = f[ip + 13];
    v->ipan = f[ip + 14];
    v->stage = v->a >= 127 ? 1 : 0;
    v->env = v->a >= 127 ? 0.0f : ENV_MIN;
    v->age = ++sSeqAge;
}

/* runs track ti until it waits (audio thread) */
static void seqRun(Seq* q, int ti) {
    Track* t = &q->tr[ti];
    int steps = 0;
    while (t->on && t->wait <= 0) {
        SeqCmd c;
        if (++steps > SEQ_STEPS || !seqDecode(q, q->code, q->codeSize, t->pos, &c)) {
            t->on = 0;
            break;
        }
        t->pos = c.next;
        if (c.iff && !t->cmp) {
            continue;
        }
        if (c.op < 0x80) {
            const int key = c.a + t->transpose;
            if (key >= 0 && key < 128) {
                seqNoteOn(q, ti, key, c.b, c.c);
            }
            if (t->noteWait) {
                t->wait = c.c;
            }
            continue;
        }
        switch (c.op) {
        case 0x80: t->wait = c.a; break;
        case 0x81: t->prg = (unsigned char)c.a; break;
        case 0x88:
            if (c.a < TRACKS && c.a != ti && (unsigned)c.b < q->codeSize) {
                seqTrackInit(&q->tr[c.a], (unsigned)c.b);
            }
            break;
        case 0x89: t->pos = (unsigned)c.a; break;
        case 0x8A:
            if (t->sp < SEQ_STACK) {
                t->stack[t->sp] = t->pos;
                t->loops[t->sp++] = -1;
                t->pos = (unsigned)c.a;
            }
            break;
        case 0xFD:
            while (t->sp > 0 && t->loops[t->sp - 1] >= 0) {
                t->sp--; /* (a loop left by a return) */
            }
            if (t->sp > 0) {
                t->pos = t->stack[--t->sp];
            } else {
                t->on = 0;
            }
            break;
        case 0xD4:
            if (t->sp < SEQ_STACK) {
                t->stack[t->sp] = t->pos;
                t->loops[t->sp++] = (short)c.a;
            }
            break;
        case 0xFC:
            if (t->sp > 0 && t->loops[t->sp - 1] >= 0) {
                short* left = &t->loops[t->sp - 1];
                if (*left == 0 || --*left > 0) {
                    t->pos = t->stack[t->sp - 1];
                } else {
                    t->sp--;
                }
            }
            break;
        case 0xFF: t->on = 0; break;
        case 0xB0: q->timebase = c.a > 0 ? c.a : 48; break;
        case 0xC0: t->pan = (unsigned char)c.a; break;
        case 0xC1: t->vol = (unsigned char)c.a; break;
        case 0xC2: q->mainVol = c.a; break;
        case 0xC3: t->transpose = (signed char)c.a; break;
        case 0xC4: t->bend = (signed char)c.a; break;
        case 0xC5: t->bendRange = (unsigned char)c.a; break;
        case 0xC7: t->noteWait = c.a != 0; break;
        case 0xD0: case 0xD1: case 0xD2: case 0xD3:
            t->adsr[c.op - 0xD0] = (short)(c.a == 255 ? -1 : c.a);
            break;
        case 0xD5: t->vol2 = (unsigned char)c.a; break;
        case 0xE1: q->tempo = c.a > 0 ? c.a : 120; break;
        default:
            if (c.op >= 0xF080 && c.op <= 0xF08B) {
                const int x = seqVar(q, c.a), y = c.b;
                int r = x;
                switch (c.op & 0xFF) {
                case 0x80: r = y; break;
                case 0x81: r = x + y; break;
                case 0x82: r = x - y; break;
                case 0x83: r = x * y; break;
                case 0x84: r = y != 0 ? x / y : x; break;
                case 0x85: r = y >= 0 ? x << (y & 15) : x >> ((-y) & 15); break;
                case 0x86: r = y > 0 ? (int)(seqRandom() % (unsigned)(y + 1)) : y < 0 ? -(int)(seqRandom() % (unsigned)(1 - y)) : 0; break;
                case 0x87: r = x & y; break;
                case 0x88: r = x | y; break;
                case 0x89: r = x ^ y; break;
                case 0x8A: r = ~y; break;
                case 0x8B: r = y != 0 ? x % y : x; break;
                }
                seqSetVar(q, c.a, r);
            } else if (c.op >= 0xF090 && c.op <= 0xF095) {
                const int x = seqVar(q, c.a), y = c.b;
                switch (c.op & 0xFF) {
                case 0x90: t->cmp = x == y; break;
                case 0x91: t->cmp = x >= y; break;
                case 0x92: t->cmp = x > y; break;
                case 0x93: t->cmp = x <= y; break;
                case 0x94: t->cmp = x < y; break;
                default: t->cmp = x != y; break;
                }
            }
            /* (fx sends, modulation, portamento, surround pan, priority, mute: no audible part here) */
            break;
        }
    }
}

static void seqTick(Seq* q) {
    int ti, k;
    for (ti = 0; ti < TRACKS; ti++) {
        Track* t = &q->tr[ti];
        if (t->on) {
            if (t->wait > 0) {
                t->wait--;
            }
            seqRun(q, ti);
        }
    }
    for (k = 0; k < SEQ_VOICES; k++) {
        SeqVoice* v = &sSeqVoice[k];
        if (v->seq == q && v->stage != 3 && v->left > 0 && --v->left == 0) {
            v->stage = 3; /* the note's length is over: its release */
        }
    }
}

/* dB per ms for a decay/release value (NW4R's curve) */
static float seqEnvRate(int x) {
    if (x >= 127) {
        return 65535.0f;
    }
    if (x == 126) {
        return 24.0f;
    }
    if (x < 50) {
        return (float)(x * 2 + 1) / 640.0f;
    }
    return 12.0f / (float)(126 - x);
}

static void seqEnvStep(SeqVoice* v, float ms) {
    if (v->stage == 0) { /* attack: the dB level shrinks toward 0 */
        const float m = v->a >= 109 ? 0.9f - 0.05f * (float)(v->a - 109) : 1.0f - (float)(v->a + 1) / 2200.0f;
        v->env *= powf(m > 0.0f ? m : 0.0f, ms);
        if (v->env > -1.0f / 32.0f) {
            v->env = 0.0f;
            v->stage = 1;
        }
    } else if (v->stage == 1 || v->stage == 2) {
        const float sus = v->s == 0 ? ENV_MIN : 40.0f * log10f((float)v->s / 127.0f);
        if (v->stage == 1) {
            v->env -= seqEnvRate(v->d) * ms;
            if (v->env <= sus) {
                v->env = sus;
                v->stage = 2;
            }
        }
        if (v->env <= ENV_MIN) {
            v->seq = NULL;
        }
    } else {
        v->env -= seqEnvRate(v->r) * ms;
        if (v->env <= ENV_MIN) {
            v->seq = NULL;
        }
    }
}

/* adds the playing sequences to frames of the sounds' own bus (audio thread, under the lock) */
static void seqMix(float* out, unsigned frames, float gain) {
    unsigned done = 0;
    int k, any = 0;
    for (k = 0; k < SEQS; k++) {
        any |= sSeq[k].state == 1;
    }
    if (!any) {
        return;
    }
    while (done < frames) {
        const unsigned n = frames - done < CHUNK ? frames - done : CHUNK;
        for (k = 0; k < SEQS; k++) {
            Seq* q = &sSeq[k];
            int ti, live = 0, j;
            if (q->state != 1) {
                continue;
            }
            if (!q->started) {
                q->started = 1;
                seqRun(q, 0);
                for (ti = 1; ti < TRACKS; ti++) { /* (tracks opened by track 0's first commands) */
                    if (q->tr[ti].on) {
                        seqRun(q, ti);
                    }
                }
            }
            q->acc += n;
            for (;;) {
                const double perTick = (double)RATE * 60.0 / ((double)q->tempo * q->timebase);
                if (q->acc < perTick) {
                    break;
                }
                q->acc -= perTick;
                seqTick(q);
            }
            if (q->fade > 0 && (q->fade -= (int)n) <= 0) {
                for (ti = 0; ti < TRACKS; ti++) {
                    q->tr[ti].on = 0;
                }
                for (j = 0; j < SEQ_VOICES; j++) {
                    if (sSeqVoice[j].seq == q) {
                        sSeqVoice[j].seq = NULL;
                    }
                }
            }
            for (ti = 0; ti < TRACKS; ti++) {
                live |= q->tr[ti].on;
            }
            for (j = 0; j < SEQ_VOICES && !live; j++) {
                live = sSeqVoice[j].seq == q;
            }
            if (!live) {
                q->state = 2;
            }
        }
        for (k = 0; k < SEQ_VOICES; k++) {
            SeqVoice* v = &sSeqVoice[k];
            const BankWave* w = v->w;
            const Seq* q = v->seq;
            const Track* t;
            float g, gl, gr, pan, fd;
            double step;
            unsigned m;
            if (q == NULL) {
                continue;
            }
            t = &q->tr[v->track];
            fd = q->fade > 0 ? (float)q->fade / FADE_FRAMES : 1.0f;
            g = gain * q->gain * powf(10.0f, v->env / 20.0f) * seqSq(v->vel) * seqSq(t->vol) * seqSq(t->vol2) *
                seqSq(v->ivol) * seqSq(q->mainVol) * (float)q->vol / 127.0f * fd;
            pan = (float)((t->pan - 64) + (v->ipan - 64) + (q->pan - 64)) / 63.0f;
            panGains(pan, q->game && !w->stereo, &gl, &gr);
            gl *= g;
            gr *= g;
            step = (double)v->base * q->pitch * pow(2.0, (double)t->bend * t->bendRange / (128.0 * 12.0));
            for (m = 0; m < n; m++) {
                const unsigned p = (unsigned)v->pos;
                const float fr = (float)(v->pos - p);
                unsigned nx = p + 1;
                float l, r;
                if (p >= w->frames) {
                    v->seq = NULL;
                    break;
                }
                if (nx >= w->frames) {
                    nx = w->loop ? w->loopStart : p;
                }
                l = w->pcm[p * 2] + (w->pcm[nx * 2] - w->pcm[p * 2]) * fr;
                r = w->pcm[p * 2 + 1] + (w->pcm[nx * 2 + 1] - w->pcm[p * 2 + 1]) * fr;
                capAdd(q->cap, done + m, l * gl, r * gr);
                out[(done + m) * 2] += l * gl;
                out[(done + m) * 2 + 1] += r * gr;
                v->pos += step;
                if (w->loop && v->pos >= w->frames) {
                    v->pos -= (double)(w->frames - w->loopStart);
                }
            }
            if (v->seq != NULL) {
                seqEnvStep(v, (float)n * 1000.0f / RATE);
            }
        }
        done += n;
    }
}

/* starts SEQ sound i: a handle, or 0 (main thread) */
static int seqPlay(int i, int vol, int pan, float pitch, int game) {
    Seq q;
    int k, pick = -1, handle;
    LOCK();
    for (k = 0; k < SEQS; k++) { /* (finished ones are freed here, off the audio thread) */
        if (sSeq[k].state == 2) {
            Seq old = sSeq[k];
            memset(&sSeq[k], 0, sizeof(Seq));
            UNLOCK();
            seqFree(&old);
            LOCK();
        }
    }
    for (k = 0; k < SEQS && pick < 0; k++) {
        if (sSeq[k].state == 0) {
            pick = k;
        }
    }
    UNLOCK();
    if (pick < 0) {
        return 0; /* (eight at once: the TTYD fallback plays) */
    }
    if (!seqLoad(i, &q)) {
        return 0;
    }
    q.vol = clamp127(vol);
    q.pan = clamp127(pan);
    q.pitch = pitch > 0.0f ? pitch : 1.0f;
    q.game = game;
    LOCK();
    handle = sNextHandle++;
    if (sNextHandle <= 0) {
        sNextHandle = 1;
    }
    q.handle = handle;
    q.state = 1;
    sSeq[pick] = q;
    UNLOCK();
    return handle;
}

int portSpmSfxPlayable(const char* label) {
    const int i = portSpmSfxFind(label);
    if (i >= 0 && portSpmSfxKind(i) == 1) {
        Seq q;
        if (!seqLoad(i, &q)) {
            return 0;
        }
        seqFree(&q); /* (its waves stay cached) */
        return 1;
    }
    return i >= 0 && portSpmSfxKind(i) == 3 && waveFor(i) != NULL;
}

/* ---- Voices ---- */

/* the game's own volume for label (its sound table's: datFind), 127 for the archive's own names */
static int gameVolume(const char* label) {
    int v = 127;
    if (label != NULL && strncmp(label, "SFX_", 4) == 0) {
        datFind(label, &v);
    }
    return v;
}

/* One sound asked for again within SAME_RETRACES of its last start plays once: two copies a frame apart sum to
 * twice its level (Count Bleck's and Dimentio's blasts on Mario and his partner, one call each, clipped the mix).
 * TTYD's own sound driver does the same for its effects (one started again in its first frame waits). */
#define SAME_RETRACES 2
#define RECENT 8
extern unsigned int VIGetRetraceCount(void);
static struct {
    int sound, handle;
    unsigned at;
} sRecent[RECENT];
static int sRecentAt;

static int recentHandle(int i) {
    const unsigned now = VIGetRetraceCount();
    int k;
    for (k = 0; k < RECENT; k++) {
        if (sRecent[k].handle != 0 && sRecent[k].sound == i && now - sRecent[k].at <= SAME_RETRACES &&
            portSpmSfxPlaying(sRecent[k].handle)) {
            return sRecent[k].handle;
        }
    }
    return 0;
}

static void recentAdd(int i, int handle) {
    sRecent[sRecentAt].sound = i;
    sRecent[sRecentAt].handle = handle;
    sRecent[sRecentAt].at = VIGetRetraceCount();
    sRecentAt = (sRecentAt + 1) % RECENT;
}

int portSpmSfxLoops(int handle) {
    int k, loops = 0;
    if (handle <= 0) {
        return 0;
    }
    LOCK();
    for (k = 0; k < VOICES; k++) {
        loops |= sVoice[k].wave != NULL && sVoice[k].handle == handle && sVoice[k].wave->loop;
    }
    for (k = 0; k < SEQS; k++) {
        loops |= sSeq[k].state == 1 && sSeq[k].handle == handle; /* (a sequence still going: it idles in a loop) */
    }
    UNLOCK();
    return loops;
}

int portSpmSfxPlay(const char* label, int vol, int pan, float pitch) {
    static const char* sSaid[64];
    static int sSaidN;
    const int i = portSpmSfxFind(label);
    Wave* w;
    int k, pick = -1, handle, cap, game;
    if (i >= 0 && (handle = recentHandle(i)) != 0) {
        return handle;
    }
    game = label != NULL && strncmp(label, "SFX_", 4) == 0;
    vol = vol * gameVolume(label) / 127;
    if (i >= 0 && portSpmSfxKind(i) == 1) {
        handle = seqPlay(i, vol, pan, pitch, game);
        if (handle != 0) {
            recentAdd(i, handle);
            if ((cap = capNew(label)) != 0) {
                LOCK();
                for (k = 0; k < SEQS; k++) {
                    if (sSeq[k].state == 1 && sSeq[k].handle == handle) {
                        sSeq[k].cap = cap;
                        sCap[cap - 1].handle = handle;
                    }
                }
                if (sCap[cap - 1].handle == 0) { /* (it ended already) */
                    free(sCap[cap - 1].pcm);
                    memset(&sCap[cap - 1], 0, sizeof(Cap));
                }
                UNLOCK();
            }
        }
        for (k = 0; k < sSaidN && sSaid[k] != label; k++) {
        }
        if (k == sSaidN && sSaidN < 64) {
            sSaid[sSaidN++] = label;
            printf("[spm-sound] %s: sequence%s\n", label, handle != 0 ? "" : " (did not load)");
            fflush(stdout);
        }
        if (handle != 0) {
            portMusicSfxLog(label, 0); /* (tests, $TTYD_SFX_LOG: the audio oracle looks for it in the mix) */
        }
        return handle;
    }
    if (i < 0 || portSpmSfxKind(i) != 3 || (w = waveFor(i)) == NULL) {
        return 0;
    }
    for (k = 0; k < sSaidN && sSaid[k] != label; k++) {
    }
    if (k == sSaidN && sSaidN < 64) {
        sSaid[sSaidN++] = label;
        printf("[spm-sound] %s: %u frames at %u Hz%s\n", label, w->frames, w->rate, w->loop ? ", loops" : "");
        fflush(stdout);
    }
    if (pitch <= 0.0f) {
        pitch = 1.0f;
    }
    cap = capNew(label);
    LOCK();
    for (k = 0; k < VOICES; k++) {
        if (sVoice[k].wave == NULL) {
            pick = k;
            break;
        }
    }
    if (pick < 0) { /* all busy: the oldest */
        pick = 0;
        for (k = 1; k < VOICES; k++) {
            if (sVoice[k].handle < sVoice[pick].handle) {
                pick = k;
            }
        }
        sVoice[pick].wave->users--;
    }
    handle = sNextHandle++;
    if (sNextHandle <= 0) {
        sNextHandle = 1;
    }
    sVoice[pick].wave = w;
    sVoice[pick].handle = handle;
    sVoice[pick].pos = 0.0;
    sVoice[pick].step = (double)w->rate * w->pitch * pitch / RATE;
    sVoice[pick].vol = clamp127(vol);
    sVoice[pick].pan = clamp127(pan);
    sVoice[pick].fade = 0;
    sVoice[pick].fadeLen = FADE_FRAMES;
    sVoice[pick].cap = cap;
    sVoice[pick].game = game;
    if (cap != 0) {
        sCap[cap - 1].handle = handle;
    }
    w->users++;
    UNLOCK();
    recentAdd(i, handle);
    portMusicSfxLog(label, 0); /* (tests, $TTYD_SFX_LOG: the audio oracle looks for it in the mix) */
    return handle;
}

void portSpmSfxSet(int handle, int vol, int pan) {
    int k;
    LOCK();
    for (k = 0; k < VOICES; k++) {
        if (sVoice[k].wave != NULL && sVoice[k].handle == handle) {
            sVoice[k].vol = clamp127(vol);
            sVoice[k].pan = clamp127(pan);
        }
    }
    for (k = 0; k < SEQS; k++) {
        if (sSeq[k].state == 1 && sSeq[k].handle == handle) {
            sSeq[k].vol = clamp127(vol);
            sSeq[k].pan = clamp127(pan);
        }
    }
    UNLOCK();
}

void portSpmSfxStop(int handle) {
    int k;
    LOCK();
    for (k = 0; k < VOICES; k++) {
        if (sVoice[k].wave != NULL && (handle == 0 || sVoice[k].handle == handle) && sVoice[k].fade == 0) {
            sVoice[k].fade = sVoice[k].fadeLen = FADE_FRAMES;
        }
    }
    for (k = 0; k < SEQS; k++) {
        if (sSeq[k].state == 1 && (handle == 0 || sSeq[k].handle == handle) && sSeq[k].fade == 0) {
            sSeq[k].fade = FADE_FRAMES;
        }
    }
    UNLOCK();
}

void portSpmSfxFadeOut(int handle, int ms) {
    int k;
    const int len = ms * (RATE / 1000) > FADE_FRAMES ? ms * (RATE / 1000) : FADE_FRAMES;
    LOCK();
    for (k = 0; k < VOICES; k++) {
        if (sVoice[k].wave != NULL && sVoice[k].handle == handle && sVoice[k].fade == 0) {
            sVoice[k].fade = sVoice[k].fadeLen = len;
        }
    }
    UNLOCK();
}

int portSpmSfxPlaying(int handle) {
    int k, on = 0;
    LOCK();
    for (k = 0; k < VOICES; k++) {
        on |= sVoice[k].wave != NULL && sVoice[k].handle == handle;
    }
    for (k = 0; k < SEQS; k++) {
        on |= sSeq[k].state == 1 && sSeq[k].handle == handle;
    }
    UNLOCK();
    return on;
}

void portSpmSfxReset(void) {
    int k;
    LOCK();
    for (k = 0; k < VOICES; k++) {
        sVoice[k].wave = NULL;
        sVoice[k].cap = 0;
    }
    for (k = 0; k < CAPS; k++) {
        free(sCap[k].pcm);
        memset(&sCap[k], 0, sizeof(Cap));
    }
    for (k = 0; k < RECENT; k++) {
        sRecent[k].handle = 0;
    }
    for (k = 0; k < WAVES; k++) {
        free(sWave[k].pcm);
        sWave[k].pcm = NULL;
        sWave[k].users = 0;
    }
    sCacheBytes = 0;
    for (k = 0; k < SEQ_VOICES; k++) {
        sSeqVoice[k].seq = NULL;
    }
    for (k = 0; k < SEQS; k++) {
        sSeq[k].state = 0;
    }
    UNLOCK();
    for (k = 0; k < SEQS; k++) {
        if (sSeq[k].code != NULL || sSeq[k].bank != NULL || sSeq[k].waves != NULL) {
            seqFree(&sSeq[k]);
        }
        memset(&sSeq[k], 0, sizeof(Seq));
    }
    for (k = 0; k < BANK_WAVES; k++) {
        free(sBankWave[k].pcm);
        memset(&sBankWave[k], 0, sizeof(BankWave));
    }
    dropArchive();
    free(sDat);
    sDat = NULL;
    sDatTried = 0;
    sTried = 0;
}

/* ---- The mix (audio thread) ---- */

/* tests: each capture a mix on; one whose sound ended or that is full is moved to done[] (written off the lock) */
static void capStep(unsigned frames, Cap* done, int* nDone) {
    int c, k, alive;
    for (c = 0; c < CAPS; c++) {
        Cap* p = &sCap[c];
        if (p->pcm == NULL || p->handle == 0) {
            continue;
        }
        p->n += frames;
        alive = 0;
        for (k = 0; k < VOICES; k++) {
            alive |= sVoice[k].wave != NULL && sVoice[k].cap == c + 1 && sVoice[k].handle == p->handle;
        }
        for (k = 0; k < SEQS; k++) {
            alive |= sSeq[k].state == 1 && sSeq[k].cap == c + 1 && sSeq[k].handle == p->handle;
        }
        if (!alive || p->n >= CAP_FRAMES) {
            if (p->n > CAP_FRAMES) {
                p->n = CAP_FRAMES;
            }
            for (k = 0; k < VOICES; k++) {
                if (sVoice[k].cap == c + 1) {
                    sVoice[k].cap = 0;
                }
            }
            for (k = 0; k < SEQS; k++) {
                if (sSeq[k].cap == c + 1) {
                    sSeq[k].cap = 0;
                }
            }
            done[(*nDone)++] = *p;
            memset(p, 0, sizeof(*p));
        }
    }
}

/* The sounds are mixed on a bus of their own (floats), then added to the game's mix through BUS_CEIL's headroom:
 * where the sum would pass it, this bus alone is turned down at once for those frames and comes back over about
 * 30 ms (BUS_RELEASE). The game's own mix is never touched. A boss's blast landing on the game's own guard and
 * "Nice" (SFX_MARIO_GUARD1 and SFX_SYSTEM_NICE1, twice when the blow hits Mario and his partner) summed past full
 * scale and was cut flat (the audio oracle's clip check, every aoracle_sfx_spm_* row). */
#define MIX_CHUNK 1024
#define BUS_CEIL 32000.0f
#define BUS_RELEASE (1.0f / (0.03f * RATE))
static float sBus[MIX_CHUNK * 2];
static float sBusGain = 1.0f; /* (audio thread) */

/* this bus's frames added to out through the headroom (audio thread) */
static void busAdd(short* out, const float* bus, unsigned frames) {
    unsigned n;
    int c;
    for (n = 0; n < frames; n++) {
        float need = 1.0f;
        for (c = 0; c < 2; c++) {
            const float o = out[n * 2 + c], b = bus[n * 2 + c];
            if ((o + b > BUS_CEIL || o + b < -BUS_CEIL) && (b > 0.0f) == (o + b > 0.0f)) {
                float g = ((b > 0.0f ? BUS_CEIL : -BUS_CEIL) - o) / b;
                g = g < 0.0f ? 0.0f : g;
                need = g < need ? g : need;
            }
        }
        if (need < sBusGain) {
            sBusGain = need;
        } else {
            sBusGain += (1.0f - sBusGain) * BUS_RELEASE;
        }
        for (c = 0; c < 2; c++) {
            const float y = out[n * 2 + c] + bus[n * 2 + c] * sBusGain;
            out[n * 2 + c] = (short)(y > 32767.0f ? 32767 : y < -32768.0f ? -32768 : (int)y);
        }
    }
}

static void mixChunk(float* out, unsigned frames, float gain, Cap* done, int* nDone);

void portSpmSfxMix(short* out, unsigned frames) {
    float gain;
    int i, mono, nDone = 0;
    Cap done[CAPS];
    unsigned at, n;
    if (sVol == NULL) {
        return;
    }
    gain = LEVEL * portVolumeGain(*sMute ? 0 : *sVol);
    mono = salPcMono();
    LOCK();
    for (at = 0; at < frames; at += n) {
        n = frames - at < MIX_CHUNK ? frames - at : MIX_CHUNK;
        memset(sBus, 0, sizeof(float) * 2 * n);
        mixChunk(sBus, n, gain, done, &nDone);
        if (mono) { /* (the game's Mono: one channel, as MusyX mixes its own; no pan heard) */
            for (i = 0; i < (int)n; i++) {
                sBus[i * 2] = sBus[i * 2 + 1] = (sBus[i * 2] + sBus[i * 2 + 1]) * 0.5f;
            }
        }
        busAdd(out + at * 2, sBus, n);
    }
    UNLOCK();
    for (i = 0; i < nDone; i++) { /* (tests: the finished captures written, off the lock) */
        capWrite(done[i].name, done[i].play, done[i].pcm, done[i].n);
        free(done[i].pcm);
    }
}

/* the playing sounds' next frames onto the bus (audio thread, under the lock) */
static void mixChunk(float* out, unsigned frames, float gain, Cap* done, int* nDone) {
    int i, any = 0;
    unsigned n;
    seqMix(out, frames, gain);
    for (i = 0; i < VOICES; i++) {
        any |= sVoice[i].wave != NULL;
    }
    for (i = 0; i < VOICES && any; i++) {
        Voice* v = &sVoice[i];
        Wave* w = v->wave;
        float g, gl, gr;
        if (w == NULL) {
            continue;
        }
        g = gain * w->gain * (float)v->vol / 127.0f;
        if (v->game && !w->stereo) {
            panGains((float)(v->pan - 64) / 63.0f, 1, &gl, &gr);
            gl *= g;
            gr *= g;
        } else {
            gl = g * (v->pan <= 64 ? 1.0f : (float)(127 - v->pan) / 63.0f);
            gr = g * (v->pan >= 64 ? 1.0f : (float)v->pan / 64.0f);
        }
        for (n = 0; n < frames; n++) {
            const unsigned p = (unsigned)v->pos;
            const float t = (float)(v->pos - p);
            unsigned q = p + 1;
            float l, r, fd = 1.0f;
            if (p >= w->frames) {
                v->wave = NULL;
                break;
            }
            if (q >= w->frames) {
                q = w->loop ? w->loopStart : p;
            }
            l = w->pcm[p * 2] + (w->pcm[q * 2] - w->pcm[p * 2]) * t;
            r = w->pcm[p * 2 + 1] + (w->pcm[q * 2 + 1] - w->pcm[p * 2 + 1]) * t;
            if (v->fade > 0) {
                fd = (float)v->fade / (float)v->fadeLen;
                if (--v->fade == 0) {
                    v->wave = NULL;
                }
            }
            capAdd(v->cap, n, l * gl * fd, r * gr * fd);
            out[n * 2] += l * gl * fd;
            out[n * 2 + 1] += r * gr * fd;
            if (v->wave == NULL) {
                break;
            }
            v->pos += v->step;
            if (w->loop && v->pos >= w->frames) {
                v->pos -= (double)(w->frames - w->loopStart);
            }
        }
        if (v->wave == NULL) {
            w->users--;
        }
    }
    capStep(frames, done, nDone);
}
