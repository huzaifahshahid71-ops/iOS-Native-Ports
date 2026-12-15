/* The remake's movies' player (port/include/port/remake_movie.h).
 *
 * One movie at a time. Starting one reads its file whole (the largest, the opening, is 15 MB), lists its frames
 * (port/src/common/webm_pc.c) and starts the decoding thread: the sound decoded ahead into one buffer (sized from
 * the movie's length; never moved, as the mixer reads it), the pictures by libvpx (its own threads, row
 * multithreading) into SLOTS frames of RGBA, which wait there with their times. Each game frame
 * (portRemakeMovieFrame) the newest frame whose time has come is shown; one shown and then replaced waits RETIRE
 * retraces before the thread may write it again (Aurora reads a texture's pixels when it draws, a frame or two on).
 * The clock is the sound the mixer has played (48 kHz frames), carried on by the wall clock between the mixer's
 * blocks and when it stops; with no sound track, the wall clock. A thread that falls behind skips the loop filter
 * until it catches up (a little softer, never late). */
#include "port/remake_movie.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL_atomic.h>
#include <SDL3/SDL_cpuinfo.h>
#include <SDL3/SDL_mutex.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_thread.h>
#include <SDL3/SDL_timer.h>

#include <dolphin/gx.h>
#include <dolphin/vi.h>

#include "port/audio_mix.h"
#include "port/platform.h" /* portShotRequest ($TTYD_MOVIE_SHOTS) */
#include "port/remake_elf.h" /* rtRemakeVersion: another remake release plays no movies */
#include "port/remake_music.h"
#include "port/remake_toggle.h"
#include "port/scene_skip.h"
#include "port/settings.h"
#include "port/webm.h"
#include "port/widescreen.h"

#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"

#include "../../../libs/libvpx/vpx/vp8dx.h"
#include "../../../libs/libvpx/vpx/vpx_decoder.h"
#include "../../../libs/opus_rfc6716/include/opus.h"
#define STB_VORBIS_HEADER_ONLY
#include "../../../libs/audio_decoders/stb_vorbis.c" /* (its code is music_pc.c's) */

#define SLOTS 8
#define RETIRE 8        /* retraces a replaced frame's pixels are kept for the draws still to read them */
#define RATE 48000      /* the movies' sound (Opus always decodes at 48 kHz) */
#define MIX_RATE 32000  /* the mixer's */
#define AHEAD_NS 1000000000LL /* sound decoded this far past the picture being decoded */
#define LATE_NS 120000000LL   /* the picture this late: the loop filter skipped until it catches up */
#define FADE_NS 500000000LL   /* PORT_MOVIE_FADE_OUT's length */

enum { SLOT_FREE, SLOT_READY, SLOT_SHOWN, SLOT_RETIRED };

typedef struct Slot {
    unsigned char* px; /* width * height * 4 */
    int state;
    long long timeNs;
    unsigned retiredAt;
} Slot;

typedef struct Movie {
    char name[64];
    char map[16];
    int flags;
    Webm* webm;
    int width, height;
    long long durationNs;
    SDL_Thread* thread;
    SDL_Mutex* lock; /* the slots */
    SDL_AtomicInt stop;
    SDL_AtomicInt done;     /* the thread has decoded everything (or failed) */
    SDL_AtomicInt clockMs;
    Slot slots[SLOTS];
    int shown;              /* the slot on screen, -1 none yet */
    int held;               /* PORT_MOVIE_HOLD: ended, its last picture still up */
    int shotMid, shotEnd;   /* $TTYD_MOVIE_SHOTS: taken */
    GXTexObj obj;
    /* sound: pcm (stereo s16, 48 kHz) written by the thread up to pcmFrames, read by the mixer */
    short* pcm;
    int pcmCap;
    SDL_AtomicInt pcmFrames;
    int hasSound;
    /* the clock */
    Uint64 startNs;
    int lastMixed;
    Uint64 lastMixedAt;
} Movie;

static Movie* sMovie;           /* the one playing (game thread) */
static Movie* volatile sMixing; /* the one the mixer reads (under sMixLock) */
static SDL_Mutex* sMixLock;
static double sMixPos;          /* the mixer's place in sMixing's pcm (48 kHz frames) */
static PortResampler sMixRs;    /* its frames to the mixer's rate (port/audio_mix.h) */
static int sMixFed;             /* the frames of it pushed there */
static SDL_AtomicInt sMixed;    /* its whole frames, for the clock */
static int* sMusicVolume;
static int* sMusicMute;

static void logLine(const char* name, const char* what) {
    printf("[movie] %s: %s\n", name, what);
    fflush(stdout);
}

/* ---- $TTYD_MOVIE_SHOTS=1 (tests): named captures of each movie: <name>_mid at half its length, <name>_end at its
 * last second, <name>_after SHOT_AFTER frames after it stops (or ends): the scene it leaves. Taken now, through
 * portShotRequest (so $TTYD_SHOT_FINAL's full-size picture too), never queued ---- */
#define SHOT_AFTER 120

static int shotsOn(void) {
    static int on = -1;
    if (on < 0) {
        const char* e = getenv("TTYD_MOVIE_SHOTS");
        on = e != NULL && e[0] == '1';
    }
    return on;
}

static char sAfterName[80];
static int sAfterIn; /* frames to go, 0 none */

static void shotNamed(const char* name, const char* what) {
    char shot[80];
    snprintf(shot, sizeof(shot), "%s_%s", name, what);
    printf("[movie] %s: shot %s\n", name, shot);
    fflush(stdout);
    portShotRequest(shot);
}

/* ---- Where the movies are, and whether they play ---- */

static int heldByEnv(void) {
    static int held = -1;
    if (held < 0) {
        const char* e = getenv("TTYD_REMAKE_MOVIES");
        held = e != NULL && e[0] == '0';
    }
    return held;
}

static int filePath(const char* name, char* out, size_t size) {
    char rel[96];
    const char* root = getenv("TTYD_REMAKE_ROOT"); /* the remake's extracted folder, as remake_3d.cpp's root() */
    if (rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
        return 0;
    }
    snprintf(rel, sizeof(rel), "movie/%s.webm", name);
    if (root != NULL && root[0] != '\0') {
        static const char* const kInner[] = {"", "romfs/"};
        size_t k;
        for (k = 0; k < sizeof(kInner) / sizeof(kInner[0]); k++) {
            FILE* f;
            snprintf(out, size, "%s/%s%s", root, kInner[k], rel);
            f = portRemakeOpenRead(out);
            if (f != NULL) {
                fclose(f);
                return 1;
            }
        }
    }
    return portRemakeFolderFile(rel, out, size);
}

int portRemakeMovieAvailable(const char* name) {
    char path[1100];
    if (name == NULL || heldByEnv() || portRemakeLookHeld() || !portRemakeLookAvailable()) {
        return 0;
    }
    return filePath(name, path, sizeof(path));
}

/* ---- Sound ---- */

/* An Ogg stream made of the WebM's Vorbis packets, for stb_vorbis (which reads Ogg, not bare packets): the
 * three headers (CodecPrivate, Xiph-laced), then a page a packet. No page says it is the last, and none carries
 * a granule position (-1), so stb_vorbis cuts nothing off the end. */
static unsigned sCrc[256];

static void crcInit(void) {
    unsigned i, j;
    if (sCrc[1] != 0) {
        return;
    }
    for (i = 0; i < 256; i++) {
        unsigned r = i << 24;
        for (j = 0; j < 8; j++) {
            r = (r & 0x80000000u) ? (r << 1) ^ 0x04C11DB7u : r << 1;
        }
        sCrc[i] = r;
    }
}

typedef struct Buf {
    unsigned char* p;
    size_t n, cap;
} Buf;

static int bufGrow(Buf* b, size_t more) {
    if (b->n + more > b->cap) {
        size_t cap = b->cap ? b->cap : 65536;
        unsigned char* p;
        while (cap < b->n + more) {
            cap *= 2;
        }
        p = (unsigned char*)realloc(b->p, cap);
        if (p == NULL) {
            return 0;
        }
        b->p = p;
        b->cap = cap;
    }
    return 1;
}

/* one page holding the packets given (each under 255 * 255 bytes in all) */
static int oggPage(Buf* b, int type, unsigned seq, const unsigned char* const* pk, const unsigned* sizes, int count) {
    unsigned char segs[255];
    int nsegs = 0, i;
    size_t body = 0, at, k;
    unsigned crc = 0;
    for (i = 0; i < count; i++) {
        unsigned s = sizes[i];
        while (s >= 255) {
            if (nsegs >= 255) {
                return 0;
            }
            segs[nsegs++] = 255;
            s -= 255;
        }
        if (nsegs >= 255) {
            return 0;
        }
        segs[nsegs++] = (unsigned char)s;
        body += sizes[i];
    }
    if (!bufGrow(b, 27 + (size_t)nsegs + body)) {
        return 0;
    }
    at = b->n;
    memcpy(b->p + at, "OggS", 4);
    b->p[at + 4] = 0;
    b->p[at + 5] = (unsigned char)type;
    memset(b->p + at + 6, type & 2 ? 0x00 : 0xFF, 8); /* the granule: 0 for the headers, -1 after */
    b->p[at + 14] = 1; /* the serial number */
    b->p[at + 15] = b->p[at + 16] = b->p[at + 17] = 0;
    b->p[at + 18] = (unsigned char)seq;
    b->p[at + 19] = (unsigned char)(seq >> 8);
    b->p[at + 20] = (unsigned char)(seq >> 16);
    b->p[at + 21] = (unsigned char)(seq >> 24);
    memset(b->p + at + 22, 0, 4);
    b->p[at + 26] = (unsigned char)nsegs;
    memcpy(b->p + at + 27, segs, (size_t)nsegs);
    b->n = at + 27 + (size_t)nsegs;
    for (i = 0; i < count; i++) {
        memcpy(b->p + b->n, pk[i], sizes[i]);
        b->n += sizes[i];
    }
    for (k = at; k < b->n; k++) {
        crc = (crc << 8) ^ sCrc[((crc >> 24) & 0xFF) ^ b->p[k]];
    }
    b->p[at + 22] = (unsigned char)crc;
    b->p[at + 23] = (unsigned char)(crc >> 8);
    b->p[at + 24] = (unsigned char)(crc >> 16);
    b->p[at + 25] = (unsigned char)(crc >> 24);
    return 1;
}

static unsigned char* vorbisOgg(const Webm* w, int* size) {
    const unsigned char* priv = w->audio.priv;
    size_t left = w->audio.privSize, sz[3];
    const unsigned char* pk[3];
    unsigned sizes[3];
    Buf b = {NULL, 0, 0};
    unsigned seq = 0;
    int i;
    crcInit();
    if (priv == NULL || left < 3 || priv[0] != 2) {
        return NULL;
    }
    priv++;
    left--;
    for (i = 0; i < 2; i++) { /* the first two headers' sizes, Xiph-laced */
        size_t s = 0;
        unsigned char c;
        do {
            if (left == 0) {
                return NULL;
            }
            c = *priv++;
            left--;
            s += c;
        } while (c == 255);
        sz[i] = s;
    }
    if (sz[0] + sz[1] > left) {
        return NULL;
    }
    sz[2] = left - sz[0] - sz[1];
    pk[0] = priv;
    pk[1] = priv + sz[0];
    pk[2] = priv + sz[0] + sz[1];
    for (i = 0; i < 3; i++) {
        sizes[i] = (unsigned)sz[i];
    }
    if (!oggPage(&b, 2, seq++, pk, sizes, 1) || !oggPage(&b, 0, seq++, pk + 1, sizes + 1, 2)) {
        free(b.p);
        return NULL;
    }
    for (i = 0; i < w->frameCount; i++) {
        const WebmFrame* f = &w->frames[i];
        if (!f->video && f->size < 255u * 255u && !oggPage(&b, 0, seq++, &f->data, &f->size, 1)) {
            free(b.p);
            return NULL;
        }
    }
    *size = (int)b.n;
    return b.p;
}

typedef struct Sound {
    int codec;
    OpusDecoder* opus;
    int opusSkip;    /* the pre-skip's frames still to drop */
    int nextPacket;  /* the next audio frame (index into the frames) */
    stb_vorbis* vorbis;
    unsigned char* ogg;
    int ended;
    short buf[5760 * 2 * 2]; /* one Opus packet's frames (120 ms at most), or a block of Vorbis' */
} Sound;

static void pcmPut(Movie* m, const short* in, int frames, int channels) {
    int have = SDL_GetAtomicInt(&m->pcmFrames), i;
    if (frames > m->pcmCap - have) {
        frames = m->pcmCap - have;
    }
    for (i = 0; i < frames; i++) {
        m->pcm[(have + i) * 2] = in[i * channels];
        m->pcm[(have + i) * 2 + 1] = in[i * channels + (channels > 1 ? 1 : 0)];
    }
    SDL_SetAtomicInt(&m->pcmFrames, have + frames);
}

static int soundOpen(Movie* m, Sound* s) {
    const Webm* w = m->webm;
    memset(s, 0, sizeof(*s));
    s->codec = w->audio.codec;
    if (w->audio.number == 0 || w->audioFrames == 0) {
        return 0;
    }
    if (s->codec == WEBM_CODEC_OPUS) {
        int err = 0;
        const int ch = w->audio.channels >= 2 ? 2 : 1;
        s->opus = opus_decoder_create(RATE, ch, &err);
        if (s->opus == NULL || err != OPUS_OK) {
            return 0;
        }
        if (w->audio.priv != NULL && w->audio.privSize >= 12 && memcmp(w->audio.priv, "OpusHead", 8) == 0) {
            s->opusSkip = w->audio.priv[10] | (w->audio.priv[11] << 8);
        } else {
            s->opusSkip = (int)(w->audio.codecDelayNs * RATE / 1000000000LL);
        }
        return 1;
    }
    if (s->codec == WEBM_CODEC_VORBIS) {
        int size = 0, err = 0;
        s->ogg = vorbisOgg(w, &size);
        if (s->ogg == NULL) {
            return 0;
        }
        s->vorbis = stb_vorbis_open_memory(s->ogg, size, &err, NULL);
        return s->vorbis != NULL;
    }
    return 0;
}

static void soundClose(Sound* s) {
    if (s->opus != NULL) {
        opus_decoder_destroy(s->opus);
    }
    if (s->vorbis != NULL) {
        stb_vorbis_close(s->vorbis);
    }
    free(s->ogg);
    memset(s, 0, sizeof(*s));
}

/* decodes until the sound reaches untilNs (or its end) */
static void soundUntil(Movie* m, Sound* s, long long untilNs) {
    const long long want = untilNs * RATE / 1000000000LL;
    short* const buf = s->buf;
    while (!s->ended && SDL_GetAtomicInt(&m->pcmFrames) < want && !SDL_GetAtomicInt(&m->stop)) {
        if (s->opus != NULL) {
            const Webm* w = m->webm;
            int n, ch = w->audio.channels >= 2 ? 2 : 1;
            while (s->nextPacket < w->frameCount && w->frames[s->nextPacket].video) {
                s->nextPacket++;
            }
            if (s->nextPacket >= w->frameCount) {
                s->ended = 1;
                break;
            }
            n = opus_decode(s->opus, w->frames[s->nextPacket].data, (opus_int32)w->frames[s->nextPacket].size,
                            buf, 5760, 0);
            s->nextPacket++;
            if (n > 0) {
                int skip = s->opusSkip < n ? s->opusSkip : n;
                s->opusSkip -= skip;
                pcmPut(m, buf + skip * ch, n - skip, ch);
            }
        } else if (s->vorbis != NULL) {
            int n = stb_vorbis_get_samples_short_interleaved(s->vorbis, 2, buf, 4096 * 2);
            if (n <= 0) {
                s->ended = 1;
                break;
            }
            pcmPut(m, buf, n, 2);
        } else {
            s->ended = 1;
        }
    }
}

/* ---- Pictures ---- */

static int clampByte(int v) {
    return v < 0 ? 0 : v > 255 ? 255 : v;
}

/* I420 (BT.709, studio range: what the remake's movies are) to RGBA; PORT_MOVIE_KEY_BLUE: the blue keyed out */
static void toRgba(const vpx_image_t* img, unsigned char* out, int width, int height, int key) {
    int y, x;
    for (y = 0; y < height; y++) {
        const unsigned char* py = img->planes[0] + (size_t)y * img->stride[0];
        const unsigned char* pu = img->planes[1] + (size_t)(y >> 1) * img->stride[1];
        const unsigned char* pv = img->planes[2] + (size_t)(y >> 1) * img->stride[2];
        unsigned char* o = out + (size_t)y * width * 4;
        for (x = 0; x < width; x++) {
            const int c = 298 * (py[x] - 16);
            const int u = pu[x >> 1] - 128;
            const int v = pv[x >> 1] - 128;
            int r = clampByte((c + 459 * v + 128) >> 8);
            int g = clampByte((c - 55 * u - 136 * v + 128) >> 8);
            int b = clampByte((c + 541 * u + 128) >> 8);
            int a = 255;
            if (key) {
                const int other = r > g ? r : g;
                const int blue = b - other; /* how much bluer than the rest: the key's backdrop is pure blue */
                a = blue <= 60 ? 255 : blue >= 160 ? 0 : 255 - (blue - 60) * 255 / 100;
                if (b > other) {
                    b = other + (b - other) * a / 255; /* the blue spilled on the petals' edges taken out */
                }
            }
            o[x * 4] = (unsigned char)r;
            o[x * 4 + 1] = (unsigned char)g;
            o[x * 4 + 2] = (unsigned char)b;
            o[x * 4 + 3] = (unsigned char)a;
        }
    }
}

static int freeSlot(Movie* m) {
    int i, found = -1;
    const unsigned now = VIGetRetraceCount();
    SDL_LockMutex(m->lock);
    for (i = 0; i < SLOTS && found < 0; i++) {
        Slot* s = &m->slots[i];
        if (s->state == SLOT_RETIRED && now - s->retiredAt >= RETIRE) {
            s->state = SLOT_FREE;
        }
        if (s->state == SLOT_FREE) {
            found = i;
        }
    }
    SDL_UnlockMutex(m->lock);
    return found;
}

static int SDLCALL decodeThread(void* data) {
    Movie* m = (Movie*)data;
    const Webm* w = m->webm;
    vpx_codec_ctx_t vpx;
    vpx_codec_dec_cfg_t cfg;
    Sound* sound = (Sound*)calloc(1, sizeof(Sound)); /* (46 KB: off the thread's stack) */
    int i, skipping = 0, cores = SDL_GetNumLogicalCPUCores();
    memset(&cfg, 0, sizeof(cfg));
    cfg.threads = (unsigned)(cores > 5 ? 4 : cores > 2 ? cores - 1 : 1);
    if (vpx_codec_dec_init(&vpx, vpx_codec_vp9_dx(), &cfg, 0) != VPX_CODEC_OK) {
        logLine(m->name, "the VP9 decoder didn't start");
        free(sound);
        SDL_SetAtomicInt(&m->done, 2);
        return 0;
    }
    vpx_codec_control(&vpx, VP9D_SET_ROW_MT, 1);
    m->hasSound = m->pcm != NULL && sound != NULL && soundOpen(m, sound);
    if (!m->hasSound && sound != NULL) {
        soundClose(sound); /* (what it opened before it failed) */
    }
    for (i = 0; i < w->frameCount && !SDL_GetAtomicInt(&m->stop); i++) {
        const WebmFrame* f = &w->frames[i];
        vpx_codec_iter_t it = NULL;
        vpx_image_t* img;
        int slot;
        if (!f->video) {
            continue;
        }
        if (m->hasSound) {
            soundUntil(m, sound, f->timeNs + AHEAD_NS);
        }
        /* behind the clock: the loop filter left out until the pictures catch up */
        {
            const long long late = (long long)SDL_GetAtomicInt(&m->clockMs) * 1000000LL - f->timeNs;
            const int skip = late > LATE_NS ? 1 : late < LATE_NS / 4 ? 0 : skipping;
            if (skip != skipping) {
                skipping = skip;
                vpx_codec_control(&vpx, VP9_SET_SKIP_LOOP_FILTER, skip);
            }
        }
        if (vpx_codec_decode(&vpx, f->data, f->size, NULL, 0) != VPX_CODEC_OK) {
            continue; /* a damaged frame: the next key frame puts it right */
        }
        while ((img = vpx_codec_get_frame(&vpx, &it)) != NULL) {
            if (img->fmt != VPX_IMG_FMT_I420 || (int)img->d_w != m->width || (int)img->d_h != m->height) {
                continue;
            }
            while ((slot = freeSlot(m)) < 0 && !SDL_GetAtomicInt(&m->stop)) {
                if (m->hasSound) {
                    soundUntil(m, sound, f->timeNs + AHEAD_NS); /* (the mixer must never wait on a picture) */
                }
                SDL_Delay(2);
            }
            if (slot < 0) {
                break;
            }
            toRgba(img, m->slots[slot].px, m->width, m->height, (m->flags & PORT_MOVIE_KEY_BLUE) != 0);
            SDL_LockMutex(m->lock);
            m->slots[slot].timeNs = f->timeNs;
            m->slots[slot].state = SLOT_READY;
            SDL_UnlockMutex(m->lock);
        }
    }
    if (m->hasSound) {
        soundUntil(m, sound, m->durationNs + AHEAD_NS);
        soundClose(sound);
    }
    free(sound);
    vpx_codec_destroy(&vpx);
    SDL_SetAtomicInt(&m->done, 1);
    return 0;
}

/* ---- Starting and stopping ---- */

static void movieFree(Movie* m) {
    int i;
    if (m == NULL) {
        return;
    }
    SDL_SetAtomicInt(&m->stop, 1);
    if (m->thread != NULL) {
        SDL_WaitThread(m->thread, NULL);
    }
    if (sMixLock != NULL) {
        SDL_LockMutex(sMixLock);
    }
    if (sMixing == m) {
        sMixing = NULL;
    }
    if (sMixLock != NULL) {
        SDL_UnlockMutex(sMixLock);
    }
    for (i = 0; i < SLOTS; i++) {
        SDL_aligned_free(m->slots[i].px);
    }
    if (m->lock != NULL) {
        SDL_DestroyMutex(m->lock);
    }
    free(m->pcm);
    webmClose(m->webm);
    free(m);
}

/* the pixels a draw this frame or the next may still read: kept a moment past the stop */
static Movie* sRetired;
static unsigned sRetiredAt;

static void stopWith(const char* why) {
    Movie* m = sMovie;
    if (m == NULL) {
        return;
    }
    logLine(m->name, why);
    if (shotsOn()) {
        if (sAfterIn > 0) { /* (the last movie's still not taken yet, as c01 hands over to c02: taken now) */
            shotNamed(sAfterName, "after");
        }
        snprintf(sAfterName, sizeof(sAfterName), "%s", m->name);
        sAfterIn = SHOT_AFTER;
    }
    sMovie = NULL;
    SDL_SetAtomicInt(&m->stop, 1);
    if (sMixLock != NULL) {
        SDL_LockMutex(sMixLock);
    }
    if (sMixing == m) {
        sMixing = NULL;
    }
    if (sMixLock != NULL) {
        SDL_UnlockMutex(sMixLock);
    }
    movieFree(sRetired);
    sRetired = m;
    sRetiredAt = VIGetRetraceCount();
}

void portRemakeMovieStop(void) {
    stopWith("stopped");
}

static unsigned char* readAll(const char* path, size_t* size) {
    FILE* f = portRemakeOpenRead(path);
    unsigned char* data = NULL;
    size_t cap = 0, n = 0;
    if (f == NULL) {
        return NULL;
    }
    for (;;) {
        size_t got;
        if (n == cap) {
            unsigned char* more;
            cap = cap ? cap * 2 : (1u << 20);
            if (cap > (64u << 20)) { /* the remake's largest is 15 MB */
                free(data);
                fclose(f);
                return NULL;
            }
            more = (unsigned char*)realloc(data, cap);
            if (more == NULL) {
                free(data);
                fclose(f);
                return NULL;
            }
            data = more;
        }
        got = fread(data + n, 1, cap - n, f);
        n += got;
        if (got == 0) {
            break;
        }
    }
    fclose(f);
    *size = n;
    return data;
}

int portRemakeMovieStart(const char* name, int flags) {
    char path[1100], why[96], line[160];
    unsigned char* data;
    size_t size = 0;
    Movie* m;
    int i;
    if (sMovie != NULL) {
        stopWith("stopped (another movie)");
    }
    if (name == NULL || heldByEnv() || portRemakeLookHeld() || !portRemakeLookAvailable()) {
        return 0;
    }
    if (!filePath(name, path, sizeof(path))) {
        logLine(name, "not in the dump (the GameCube scene)");
        return 0;
    }
    data = readAll(path, &size);
    if (data == NULL) {
        logLine(name, "couldn't be read (the GameCube scene)");
        return 0;
    }
    m = (Movie*)calloc(1, sizeof(Movie));
    if (m == NULL) {
        free(data);
        return 0;
    }
    snprintf(m->name, sizeof(m->name), "%s", name);
    m->webm = webmOpen(data, size, why, sizeof(why));
    if (m->webm == NULL || (m->webm->video.codec != WEBM_CODEC_VP9) || m->webm->video.width <= 0 ||
        m->webm->video.height <= 0 || m->webm->video.width > 4096 || m->webm->video.height > 4096) {
        snprintf(line, sizeof(line), "not a VP9 WebM this plays (%s): the GameCube scene",
                 m->webm == NULL ? why : "its video");
        logLine(name, line);
        movieFree(m);
        return 0;
    }
    m->flags = flags;
    m->width = m->webm->video.width;
    m->height = m->webm->video.height;
    m->durationNs = m->webm->durationNs;
    m->shown = -1;
    snprintf(m->map, sizeof(m->map), "%s", gp != NULL ? gp->currentMapName : "");
    m->lock = SDL_CreateMutex();
    for (i = 0; i < SLOTS; i++) {
        m->slots[i].px = (unsigned char*)SDL_aligned_alloc(64, (size_t)m->width * m->height * 4);
        if (m->slots[i].px == NULL) {
            logLine(name, "out of memory (the GameCube scene)");
            movieFree(m);
            return 0;
        }
    }
    if (m->webm->audio.number != 0 && m->webm->audioFrames > 0) {
        m->pcmCap = (int)((m->durationNs + AHEAD_NS * 2) * RATE / 1000000000LL);
        m->pcm = (short*)malloc((size_t)m->pcmCap * 2 * sizeof(short));
        if (m->pcm == NULL) {
            m->pcmCap = 0;
        }
    }
    if (sMusicVolume == NULL) {
        sMusicVolume = portSettingsDeclare("music_volume", 100, 0, 100);
        sMusicMute = portSettingsDeclare("music_mute", 0, 0, 1);
    }
    if (sMixLock == NULL) {
        sMixLock = SDL_CreateMutex();
    }
    m->startNs = SDL_GetTicksNS();
    m->lastMixedAt = m->startNs;
    m->thread = SDL_CreateThread(decodeThread, "movie", m);
    if (m->thread == NULL || m->lock == NULL || sMixLock == NULL) {
        logLine(name, "no thread (the GameCube scene)");
        movieFree(m);
        return 0;
    }
    if (m->pcm != NULL) {
        SDL_LockMutex(sMixLock);
        sMixPos = 0.0;
        portResamplerInit(&sMixRs, (double)RATE / (double)MIX_RATE);
        sMixFed = 0;
        SDL_SetAtomicInt(&sMixed, 0);
        sMixing = m;
        SDL_UnlockMutex(sMixLock);
    }
    sMovie = m;
    snprintf(line, sizeof(line), "playing (%dx%d, %.1f s, %s)", m->width, m->height, (double)m->durationNs / 1e9,
             m->webm->audio.codec == WEBM_CODEC_OPUS     ? "Opus"
             : m->webm->audio.codec == WEBM_CODEC_VORBIS ? "Vorbis"
                                                          : "no sound");
    logLine(name, line);
    return 1;
}

int portRemakeMoviePlaying(void) {
    return sMovie != NULL && !sMovie->held;
}

int portRemakeMovieTimeMs(void) {
    return sMovie != NULL ? SDL_GetAtomicInt(&sMovie->clockMs) : -1;
}

/* ---- The mixer (audio thread) ---- */

void portRemakeMovieMix(short* out, unsigned frames) {
    Movie* m;
    float gain;
    unsigned i;
    int have;
    const double step = (double)RATE / (double)MIX_RATE;
    if (sMixLock == NULL || sMixing == NULL) {
        return;
    }
    SDL_LockMutex(sMixLock);
    m = sMixing;
    if (m == NULL || sMusicVolume == NULL) {
        SDL_UnlockMutex(sMixLock);
        return;
    }
    gain = *sMusicMute ? 0.f : portVolumeGain(*sMusicVolume);
    have = SDL_GetAtomicInt(&m->pcmFrames);
    for (i = 0; i < frames; i++) {
        const int at = (int)sMixPos;
        short f[2];
        int k;
        if (at + 1 >= have) {
            break; /* not decoded yet (or the end): the clock waits */
        }
        while (sMixFed < at + 2) { /* (the frames up to at + 1 pushed: f is frac of the way from at to at + 1) */
            portResamplerPush(&sMixRs, &m->pcm[sMixFed * 2]);
            sMixFed++;
        }
        portResamplerOut(&sMixRs, sMixPos - at, f);
        for (k = 0; k < 2; k++) {
            const int v = out[i * 2 + k] + (int)((float)f[k] * gain);
            out[i * 2 + k] = (short)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
        }
        sMixPos += step;
    }
    SDL_SetAtomicInt(&sMixed, (int)sMixPos);
    SDL_UnlockMutex(sMixLock);
}

/* ---- Each game frame ---- */

static long long clockNs(Movie* m) {
    const Uint64 now = SDL_GetTicksNS();
    if (m->pcm != NULL && sMixing == m) {
        const int mixed = SDL_GetAtomicInt(&sMixed);
        if (mixed != m->lastMixed) {
            m->lastMixed = mixed;
            m->lastMixedAt = now;
        }
        /* the mixer's place, carried on by the clock since its last block (and when it stops) */
        return (long long)m->lastMixed * 1000000000LL / RATE + (long long)(now - m->lastMixedAt);
    }
    return (long long)(now - m->startNs);
}

static int sCovers; /* this frame's picture, queued, covers the whole frame (portRemakeMovieCoversFrame) */

static void disp(CameraId cameraId, void* param) {
    Movie* m = sMovie;
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    const float aspect = portWidescreenWide() ? portWidescreenAspect() : 608.0f / 480.0f;
    const float halfW = 240.0f * aspect, halfH = 240.0f;
    float w, h, alpha = 1.0f;
    (void)cameraId;
    (void)param;
    if (m == NULL) {
        return;
    }
    if ((m->flags & PORT_MOVIE_FADE_OUT) && m->durationNs > FADE_NS) {
        const long long left = m->durationNs - (long long)SDL_GetAtomicInt(&m->clockMs) * 1000000LL;
        if (left < FADE_NS) {
            alpha = left <= 0 ? 0.0f : (float)left / (float)FADE_NS;
        }
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0, 0, 0, 0});
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXLoadPosMtxImm(cam->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    if (!(m->flags & PORT_MOVIE_NO_BLACK)) { /* black over the whole frame, under the picture */
        GXSetTevColor(GX_TEVREG0, (GXColor){0, 0, 0, (u8)(255.0f * alpha)});
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetNumTexGens(0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-halfW - 16.0f, halfH + 16.0f, 0.0f);
        GXPosition3f32(halfW + 16.0f, halfH + 16.0f, 0.0f);
        GXPosition3f32(halfW + 16.0f, -halfH - 16.0f, 0.0f);
        GXPosition3f32(-halfW - 16.0f, -halfH - 16.0f, 0.0f);
        GXEnd();
    }
    if (m->shown < 0) {
        return; /* the first picture still on its way: black meanwhile */
    }
    /* the picture fitted to the frame */
    if ((float)m->width / (float)m->height > halfW / halfH) {
        w = halfW;
        h = halfW * (float)m->height / (float)m->width;
    } else {
        h = halfH;
        w = halfH * (float)m->width / (float)m->height;
    }
    GXSetTevColor(GX_TEVREG0, (GXColor){255, 255, 255, (u8)(255.0f * alpha)});
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadTexObj(&m->obj, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w, h, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(w, h, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(w, -h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-w, -h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
}

void portRemakeMovieFrame(void) {
    Movie* m;
    long long now;
    int i, pick = -1;
    const unsigned retrace = VIGetRetraceCount();
    if (sRetired != NULL && retrace - sRetiredAt >= RETIRE) {
        movieFree(sRetired);
        sRetired = NULL;
    }
    if (sAfterIn > 0 && --sAfterIn == 0) {
        shotNamed(sAfterName, "after");
    }
    m = sMovie;
    if (m == NULL) {
        return;
    }
    if (portSceneSkipSpeedPct() > 100) {
        stopWith("skipped (Skip any scene)");
        return;
    }
    if (seqCheckSeq() || gp == NULL || strcmp(gp->currentMapName, m->map) != 0) {
        stopWith("stopped (the room changes)");
        return;
    }
    if (portRemakeLookHeld()) {
        stopWith("stopped (the GameCube look)");
        return;
    }
    if (SDL_GetAtomicInt(&m->done) == 2) {
        stopWith("stopped (the decoder failed)");
        return;
    }
    now = clockNs(m);
    SDL_SetAtomicInt(&m->clockMs, (int)(now / 1000000LL));
    if (shotsOn() && m->shown >= 0) {
        if (!m->shotMid && now >= m->durationNs / 2) {
            m->shotMid = 1;
            shotNamed(m->name, "mid");
        } else if (!m->shotEnd && m->durationNs > 2000000000LL && now >= m->durationNs - 1000000000LL) {
            m->shotEnd = 1;
            shotNamed(m->name, "end");
        }
    }
    SDL_LockMutex(m->lock);
    for (i = 0; i < SLOTS; i++) {
        const Slot* s = &m->slots[i];
        if (s->state == SLOT_READY && s->timeNs <= now && (pick < 0 || s->timeNs > m->slots[pick].timeNs)) {
            pick = i;
        }
    }
    if (pick < 0 && m->shown < 0) {
        /* nothing due yet: the first picture shows as soon as it is here (the clock may start a little early) */
        for (i = 0; i < SLOTS; i++) {
            if (m->slots[i].state == SLOT_READY && (pick < 0 || m->slots[i].timeNs < m->slots[pick].timeNs)) {
                pick = i;
            }
        }
    }
    if (pick >= 0) {
        for (i = 0; i < SLOTS; i++) {
            Slot* s = &m->slots[i];
            if (i == m->shown) {
                s->state = SLOT_RETIRED;
                s->retiredAt = retrace;
            } else if (i != pick && s->state == SLOT_READY && s->timeNs < m->slots[pick].timeNs) {
                s->state = SLOT_FREE; /* passed over, never drawn */
            }
        }
        m->slots[pick].state = SLOT_SHOWN;
        m->shown = pick;
        GXInitTexObj(&m->obj, m->slots[pick].px, (u16)m->width, (u16)m->height, (GXTexFmt)GX_TF_RGBA8_PC, GX_CLAMP,
                     GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&m->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
    {
        int waiting = 0;
        for (i = 0; i < SLOTS; i++) {
            waiting |= m->slots[i].state == SLOT_READY;
        }
        SDL_UnlockMutex(m->lock);
        if (SDL_GetAtomicInt(&m->done) == 1 && !waiting && now >= m->durationNs && !m->held) {
            if (!(m->flags & PORT_MOVIE_HOLD) || m->shown < 0) {
                stopWith("ended");
                return;
            }
            m->held = 1; /* its last picture stays up until it is stopped */
            logLine(m->name, "ended (its last picture held)");
        }
    }
    /* over the scene and its HUD, under the message windows (msgdrv.c: 400 - priority) */
    dispEntry(CAMERA_2D, 450.0f, 0, disp, NULL);
    /* opaque over the whole frame: black around the picture, nothing keyed out, not in its fade (disp's alpha 1) */
    sCovers = !(m->flags & (PORT_MOVIE_KEY_BLUE | PORT_MOVIE_NO_BLACK)) &&
              (!(m->flags & PORT_MOVIE_FADE_OUT) || m->durationNs <= FADE_NS ||
               m->durationNs - (long long)SDL_GetAtomicInt(&m->clockMs) * 1000000LL >= FADE_NS);
}

int portRemakeMovieCoversFrame(void) {
    /* (taken once: a frame whose movie draw wasn't queued, its end or stop included, draws the room) */
    const int covers = sCovers;
    sCovers = 0;
    return covers;
}
