/* The music, sound effect and ambience volumes (port/include/port/audio_mix.h;
 * their sliders: port/settings/features/volume.cpp). The master volume is
 * the device's gain (settings_aurora.c); these scale each voice before the
 * mix, read before every 5 ms quantum so a slider is heard as it moves. Each
 * has a mute of its own, and all are on the same audio taper as the master
 * (portVolumeGain). */
#include "port/audio_mix.h"
#include "port/bg_write.h" /* (portLogFlushSoon: the log's lines out at most every 50 ms) */
#include "port/settings.h"
#include "port/sdl_thread_shim.h" /* (headless: no SDL, the resample done here) */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

float portVolumeGain(int percent) {
    const float v = (percent < 0 ? 0 : percent > 100 ? 100 : percent) / 100.0f;
    return v * v;
}

/* ---- Music dips under voices (port/include/port/audio_mix.h, portMusicDuckHold) ----
 * The game thread asks for the dip (a page read aloud, each frame the voice speaks; a partner voice's sound); the
 * audio thread counts it down a quantum (5 ms) at a time and eases the music's gain toward kDuckLevel and back:
 * down in about 150 ms, up again over about 600 ms once the voice has stopped for a moment, never a jump. */
#define DUCK_LEVEL 0.35f   /* the music's gain while a voice speaks (about -9 dB) */
#define DUCK_DOWN (0.65f / 30.0f)  /* per quantum: 30 quanta (150 ms) all the way down */
#define DUCK_UP (0.65f / 120.0f)   /* 120 quanta (600 ms) back up */
static volatile int sDuckAsk;      /* ms asked for by the game thread (the latest, at most) */
static int sDuckLeft;              /* quanta still held down (the audio thread's) */
static float sDuck = 1.0f;         /* the dip now: 1 none .. DUCK_LEVEL */
static int* sDuckOn;

void portMusicDuckHold(int ms) {
    if (sDuckOn == NULL) {
        sDuckOn = portSettingsDeclare("music_duck", 1, 0, 1);
    }
    if (!*sDuckOn || ms <= 0) {
        return;
    }
    if (ms > sDuckAsk) {
        sDuckAsk = ms; /* (read and cleared by the next quantum: a race loses one ask, the next frame's repeats it) */
    }
}

float portMusicDuckGain(void) {
    return sDuck;
}

static void duckStep(void) {
    const int ask = sDuckAsk;
    if (ask > 0) {
        sDuckAsk = 0;
        if (ask / 5 > sDuckLeft) {
            sDuckLeft = ask / 5;
        }
    }
    if (sDuckOn != NULL && !*sDuckOn) {
        sDuckLeft = 0;
    }
    if (sDuckLeft > 0) {
        sDuckLeft--;
        sDuck = sDuck - DUCK_DOWN < DUCK_LEVEL ? DUCK_LEVEL : sDuck - DUCK_DOWN;
    } else if (sDuck < 1.0f) {
        sDuck = sDuck + DUCK_UP > 1.0f ? 1.0f : sDuck + DUCK_UP;
    }
}

void portAudioMixUpdate(void) {
    static int* sVolumes[3];
    static float sLastDuck = -1.0f;
    static int* sMutes[3];
    static int sLast[3] = {-1, -1, -1};
    int i;
    if (sVolumes[0] == NULL) {
        sVolumes[PORT_MIX_MUSIC] = portSettingsDeclare("music_volume", 100, 0, 100);
        sVolumes[PORT_MIX_SFX] = portSettingsDeclare("sfx_volume", 100, 0, 100);
        sVolumes[PORT_MIX_AMBIENCE] = portSettingsDeclare("ambience_volume", 100, 0, 100);
        sMutes[PORT_MIX_MUSIC] = portSettingsDeclare("music_mute", 0, 0, 1);
        sMutes[PORT_MIX_SFX] = portSettingsDeclare("sfx_mute", 0, 0, 1);
        sMutes[PORT_MIX_AMBIENCE] = portSettingsDeclare("ambience_mute", 0, 0, 1);
        if (sDuckOn == NULL) {
            sDuckOn = portSettingsDeclare("music_duck", 1, 0, 1);
        }
    }
    duckStep();
    for (i = 0; i < 3; i++) {
        /* a muted category reads as 0; its slider keeps its place for unmuting */
        const int now = *sMutes[i] ? 0 : *sVolumes[i];
        if (now != sLast[i] || (i == PORT_MIX_MUSIC && sDuck != sLastDuck)) {
            sLast[i] = now;
            if (i == PORT_MIX_MUSIC) {
                sLastDuck = sDuck;
            }
            salPcSetCategoryGain(i, portVolumeGain(now) * (i == PORT_MIX_MUSIC ? sDuck : 1.0f));
        }
    }
}

/* ---- Tests: each bus's left/right balance ($TTYD_BUS_BALANCE, port/audio_mix.h portBusBalanceRun) ----
 * The audio thread's (one quantum at a time). A bus is heard in a block when what it added is over about -60 dBFS;
 * its heard blocks add up until it is quiet for 100 ms (or a second has gone by), then one line. */
#define BAL_BUSES 16
#define BAL_FRAMES_MAX 1024
#define BAL_RATE 32000
typedef struct BusBalance {
    const char* name;
    double el, er;
    unsigned heard, quiet;
    int n;
} BusBalance;
static BusBalance sBal[BAL_BUSES];
extern void (*salPcBalanceHook)(const char* bus, const short* before, const short* after, unsigned frames, int channels,
                                int rate);

int portBusBalanceOn(void) {
    static int on = -1;
    if (on < 0) {
        on = getenv("TTYD_BUS_BALANCE") != NULL;
        if (on) {
            salPcBalanceHook = portBusBalanceAddAt; /* (the whole mix's too: hw_pc.c, after the game's Mono) */
        }
    }
    return on;
}

void portBusBalanceAdd(const char* bus, const short* before, const short* after, unsigned frames) {
    portBusBalanceAddAt(bus, before, after, frames, 2, BAL_RATE);
}

void portBusBalanceAddAt(const char* bus, const short* before, const short* after, unsigned frames, int channels,
                         int rate) {
    BusBalance* b = NULL;
    double el = 0.0, er = 0.0;
    unsigned i;
    for (i = 0; i < BAL_BUSES && sBal[i].name != NULL; i++) {
        if (strcmp(sBal[i].name, bus) == 0) {
            break;
        }
    }
    if (i == BAL_BUSES) {
        return;
    }
    b = &sBal[i];
    b->name = bus;
    for (i = 0; i < frames; i++) {
        const unsigned at = i * (unsigned)channels; /* (the front pair) */
        const double l = (double)after[at] - (before != NULL ? before[at] : 0);
        const double r = (double)after[at + 1] - (before != NULL ? before[at + 1] : 0);
        el += l * l;
        er += r * r;
    }
    if (el + er > (double)frames * 2.0 * 30.0 * 30.0) {
        b->el += el;
        b->er += er;
        b->heard += (unsigned)((unsigned long long)frames * BAL_RATE / (unsigned)rate); /* (counted at 32 kHz) */
        b->quiet = 0;
    } else if (b->heard != 0) {
        b->quiet += (unsigned)((unsigned long long)frames * BAL_RATE / (unsigned)rate);
    }
    if (b->heard != 0 && (b->quiet >= BAL_RATE / 10 || b->heard >= BAL_RATE)) {
        printf("[bus-balance] %s#%d: left/right %+.1f dB (%u ms)\n", b->name, ++b->n,
               10.0 * log10((b->el + 1e-9) / (b->er + 1e-9)), b->heard * 1000u / BAL_RATE);
        fflush(stdout);
        b->el = b->er = 0.0;
        b->heard = b->quiet = 0;
    }
}

void portBusBalanceRun(const char* bus, void (*mix)(short* out, unsigned frames), short* out, unsigned frames) {
    short before[BAL_FRAMES_MAX * 2];
    if (!portBusBalanceOn() || frames > BAL_FRAMES_MAX) {
        mix(out, frames);
        return;
    }
    memcpy(before, out, (size_t)frames * 2 * sizeof(short));
    mix(out, frames);
    portBusBalanceAdd(bus, before, out, frames);
}

/* ---- Rate conversion to the mixer's 32 kHz (port/audio_mix.h) ---- */

#define RS_PHASES 256 /* (the kernel's table: steps between two source frames, read with a straight line between) */
#define RS_DESIGNS 64
#define RS_GRID 32.0 /* (the kernel is keyed to the cutoff, on a grid of 1/32: well under a quarter tone) */

typedef struct RsDesign {
    double speed;
    int half;
    float* table; /* (RS_PHASES + 1) rows of 2 * half weights */
} RsDesign;

static RsDesign sDesigns[RS_DESIGNS];
static int sDesignCount;
static char sDesignLock;

/* (tests: $TTYD_AUDIO_LINEAR=1 steps through every source with a straight line between frames, as before, for an
   A/B) */
static int rsLinear(void) {
    static int on = -1;
    if (on < 0) {
        const char* e = getenv("TTYD_AUDIO_LINEAR");
        on = e != NULL && e[0] == '1';
    }
    return on;
}

static double rsBesselI0(double x) {
    double sum = 1.0, term = 1.0;
    int k;
    for (k = 1; k < 30; k++) {
        term *= (x / (2.0 * k)) * (x / (2.0 * k));
        sum += term;
    }
    return sum;
}

/* The kernel for speed: a Kaiser-windowed sinc (beta 9.5) cut a little under the lower of the two rates' Nyquist.
   Going down from 48 kHz (126 taps): flat to 14.5 kHz (-0.1 dB), and what would fold back is 95 dB down. The
   Blackman kernel of half the length before it was already 1.4 dB down at 14 kHz and 5 at 14.5 (a tester report:
   "the music is muffled"). Row p, weight j: window frame j (0..2 half - 1) for an output p / RS_PHASES of the way
   from frame half - 1 to frame half; each row sums to 1. */
/* The kernel depends only on how far down it goes (speed above 1), so every speed up to 1 shares one design and the
   rest are keyed on a fine grid. A design is built before the lock is taken and published once (never freed: resamplers
   keep the pointer), so the lock is held for a few loads only; a full table hands back the nearest design. */
static const RsDesign* rsNearest(double down, int* exact) {
    const RsDesign* best = NULL;
    double gap = 1e30;
    int i;
    while (__atomic_test_and_set(&sDesignLock, __ATOMIC_ACQUIRE)) {
    }
    for (i = 0; i < sDesignCount; i++) {
        const double g = fabs(sDesigns[i].speed - down);
        if (g < gap) {
            gap = g;
            best = &sDesigns[i];
        }
    }
    *exact = best != NULL && gap == 0.0;
    if (best != NULL && sDesignCount >= RS_DESIGNS) {
        *exact = 1;
    }
    __atomic_clear(&sDesignLock, __ATOMIC_RELEASE);
    return best;
}

static const RsDesign* rsDesign(double speed) {
    const double pi = 3.14159265358979323846;
    const double down = floor((speed > 1.0 ? speed : 1.0) * RS_GRID + 0.5) / RS_GRID;
    const double fc = 0.5 / down * 0.955; /* (cycles a source frame) */
    const double beta = 9.5;
    const double i0beta = rsBesselI0(beta);
    const RsDesign* found;
    RsDesign* d;
    float* table;
    int exact = 0, p, j, half, n;
    found = rsNearest(down, &exact);
    if (exact) {
        return found;
    }
    half = (int)ceil(42.0 * down);
    half = half < 24 ? 24 : half > PORT_RS_HALF ? PORT_RS_HALF : half;
    n = 2 * half;
    table = malloc(sizeof(float) * (size_t)(RS_PHASES + 1) * (size_t)n);
    if (table == NULL) {
        return found;
    }
    for (p = 0; p <= RS_PHASES; p++) {
        float* row = table + (size_t)p * (size_t)n;
        double sum = 0.0;
        for (j = 0; j < n; j++) {
            const double t = (double)(j - (half - 1)) - (double)p / RS_PHASES; /* (frames from the output) */
            const double x = 2.0 * fc * t;
            const double s = fabs(x) < 1e-9 ? 1.0 : sin(pi * x) / (pi * x);
            const double u = t / half;
            const double w = fabs(u) >= 1.0 ? 0.0 : rsBesselI0(beta * sqrt(1.0 - u * u)) / i0beta;
            row[j] = (float)(s * w);
            sum += row[j];
        }
        for (j = 0; j < n; j++) {
            row[j] = (float)(row[j] / sum);
        }
    }
    while (__atomic_test_and_set(&sDesignLock, __ATOMIC_ACQUIRE)) {
    }
    for (j = 0; j < sDesignCount; j++) {
        if (sDesigns[j].speed == down) { /* (another thread published it first) */
            d = &sDesigns[j];
            __atomic_clear(&sDesignLock, __ATOMIC_RELEASE);
            free(table);
            return d;
        }
    }
    if (sDesignCount >= RS_DESIGNS) {
        __atomic_clear(&sDesignLock, __ATOMIC_RELEASE);
        free(table);
        return found;
    }
    d = &sDesigns[sDesignCount];
    d->speed = down;
    d->half = half;
    d->table = table;
    sDesignCount++;
    __atomic_clear(&sDesignLock, __ATOMIC_RELEASE);
    {
        /* (logged once: where the kernel as built is 1 dB down, in the source's Hz, and how far down what would fold
           back below that is) */
        double flat = 0.0, fold = -400.0, hz;
        const double srcRate = 32000.0 * down;
        for (hz = 100.0; hz < srcRate / 2.0; hz += 50.0) {
            double re = 0.0, im = 0.0, db;
            for (j = 0; j < n; j++) {
                const double ph = 2.0 * pi * hz / srcRate * (double)(j - (half - 1));
                re += d->table[j] * cos(ph);
                im -= d->table[j] * sin(ph);
            }
            db = 10.0 * log10(re * re + im * im + 1e-30);
            if (flat == 0.0 && db < -1.0) {
                flat = hz - 50.0;
            }
            if (flat > 0.0 && hz >= 32000.0 - flat && db > fold) {
                fold = db; /* (at 32 kHz it lands below the flat edge) */
            }
        }
        printf("[audio] rate conversion x%.3f: %d taps, flat to %.1f kHz (-1 dB)", down, n,
               (flat > 0.0 ? flat : srcRate / 2.0) / 1000.0);
        if (fold > -400.0) {
            printf(", folding %.0f dB down", -fold);
        }
        printf("\n");
        portLogFlushSoon();
    }
    return d;
}

/* one channel's output from window x (2 half frames, oldest first) at frac */
static float rsDot(const RsDesign* d, const float* x, double frac) {
    const int n = 2 * d->half;
    const double ph = frac * RS_PHASES;
    int p = (int)ph, j;
    float t, y = 0.f;
    const float *r0, *r1;
    if (p >= RS_PHASES) {
        p = RS_PHASES - 1;
    }
    t = (float)(ph - p);
    r0 = d->table + (size_t)p * (size_t)n;
    r1 = r0 + n;
    for (j = 0; j < n; j++) {
        y += x[j] * (r0[j] + (r1[j] - r0[j]) * t);
    }
    return y;
}

static short rsClip(float y) {
    return (short)(y > 32767.f ? 32767 : y < -32768.f ? -32768 : (int)lrintf(y));
}

void portResamplerInit(PortResampler* r, double speed) {
    memset(r, 0, sizeof(*r));
    r->design = (speed > 0.999 && speed < 1.001) || rsLinear() ? NULL : rsDesign(speed);
}

void portResamplerPush(PortResampler* r, const short* frame) {
    const RsDesign* d = (const RsDesign*)r->design;
    int c, n;
    r->prev[0] = r->cur[0];
    r->prev[1] = r->cur[1];
    r->cur[0] = frame[0];
    r->cur[1] = frame[1];
    if (d == NULL) {
        return;
    }
    n = 2 * d->half;
    /* (each frame twice in the ring, n apart: the window is always one straight run) */
    for (c = 0; c < 2; c++) {
        r->ring[c][r->at] = r->ring[c][r->at + n] = (float)frame[c];
    }
    r->at = r->at + 1 == n ? 0 : r->at + 1;
}

void portResamplerOut(const PortResampler* r, double frac, short* out) {
    const RsDesign* d = (const RsDesign*)r->design;
    int c;
    if (d == NULL) { /* (the same rate, or the straight line asked for) */
        for (c = 0; c < 2; c++) {
            out[c] = rsClip((float)r->prev[c] + (float)(r->cur[c] - r->prev[c]) * (float)frac);
        }
        return;
    }
    for (c = 0; c < 2; c++) {
        out[c] = rsClip(rsDot(d, &r->ring[c][r->at], frac));
    }
}

/* a wave's frame idx of channel c: its loop followed past loopEnd, silence outside it */
static float rsAt(const short* pcm, unsigned frames, unsigned ls, unsigned le, long idx, int c) {
    if (idx < 0) {
        return 0.f;
    }
    if (le != 0 && (unsigned long)idx >= le) {
        idx = (long)ls + (long)(((unsigned long)idx - le) % (le - ls));
    } else if ((unsigned long)idx >= frames) {
        return 0.f;
    }
    return (float)pcm[(size_t)idx * 2u + (size_t)c];
}

/* one stretch [n0, n1) of portResampleWave's output (the frames are independent of each other: a long wave's are
   shared out among threads) */
typedef struct RsJob {
    const RsDesign* d;
    const short* pcm;
    unsigned frames, loopStart, loopEnd, ls2, le2, n0, n1;
    double loopStep, introStep;
    short* out;
    double diff, total; /* (the straight line's comparison, when asked) */
    int linear;
} RsJob;

static void rsRange(RsJob* jb) {
    const RsDesign* d = jb->d;
    const int nt = 2 * d->half;
    const long end = (long)(jb->loopEnd != 0 ? jb->loopEnd : jb->frames);
    float win[2 * PORT_RS_HALF], kern[2 * PORT_RS_HALF];
    unsigned n;
    int c, j;
    for (n = jb->n0; n < jb->n1; n++) {
        const double x = jb->le2 != 0 && n >= jb->ls2 ? jb->loopStart + (n - jb->ls2) * jb->loopStep
                                                      : n * jb->introStep;
        const long base = (long)floor(x);
        const double frac = x - (double)base;
        const int inside = base - (d->half - 1) >= 0 && base + d->half < end;
        /* the frame's weights once for both channels (rsDot's, the same sums: a wave cached as a room's sounds first
           play was a tenth of the room change's game thread, half of it the weights worked out twice, 12-05) */
        {
            const double ph = frac * RS_PHASES;
            int p = (int)ph;
            float t;
            const float *r0, *r1;
            if (p >= RS_PHASES) {
                p = RS_PHASES - 1;
            }
            t = (float)(ph - p);
            r0 = d->table + (size_t)p * (size_t)nt;
            r1 = r0 + nt;
            for (j = 0; j < nt; j++) {
                kern[j] = r0[j] + (r1[j] - r0[j]) * t;
            }
        }
        if (inside && !jb->linear) {
            /* (both channels in one pass over the interleaved frames, no copy: the same sums in the same order) */
            const short* s = jb->pcm + (size_t)(base - (d->half - 1)) * 2u;
            float y0 = 0.f, y1 = 0.f;
            for (j = 0; j < nt; j++) {
                y0 += (float)s[(size_t)j * 2u] * kern[j];
                y1 += (float)s[(size_t)j * 2u + 1u] * kern[j];
            }
            jb->out[(size_t)n * 2u] = rsClip(y0);
            jb->out[(size_t)n * 2u + 1u] = rsClip(y1);
            continue;
        }
        for (c = 0; c < 2; c++) {
            float y = 0.f;
            if (inside) {
                const short* s = jb->pcm + ((size_t)(base - (d->half - 1)) * 2u + (size_t)c);
                for (j = 0; j < nt; j++) {
                    win[j] = (float)s[(size_t)j * 2u];
                }
            } else {
                for (j = 0; j < nt; j++) {
                    win[j] = rsAt(jb->pcm, jb->frames, jb->loopStart, jb->loopEnd, base - (d->half - 1) + j, c);
                }
            }
            for (j = 0; j < nt; j++) {
                y += win[j] * kern[j];
            }
            jb->out[(size_t)n * 2u + (size_t)c] = rsClip(y);
            if (jb->linear) { /* (against what a straight line between the two frames gives) */
                const float a = win[d->half - 1], b = win[d->half];
                const float l = a + (b - a) * (float)frac;
                jb->diff += (double)(l - y) * (l - y);
                jb->total += (double)y * y;
            }
        }
    }
}

static int SDLCALL rsThread(void* job) {
    rsRange((RsJob*)job);
    return 0;
}

short* portResampleWave(const short* pcm, unsigned frames, unsigned loopStart, unsigned loopEnd, double speed,
                        unsigned* outFrames, unsigned* outLoopStart, unsigned* outLoopEnd, float* linearDb) {
    const RsDesign* d;
    unsigned m, ls2 = 0, le2 = 0;
    double loopStep = speed, introStep = speed;
    short* out;
    RsJob jobs[4];
    SDL_Thread* threads[4] = {NULL, NULL, NULL, NULL};
    int parts, i;
    if (linearDb != NULL) {
        *linearDb = 0.f;
    }
    if (frames == 0 || (speed > 0.999 && speed < 1.001) || rsLinear() || (d = rsDesign(speed)) == NULL) {
        return NULL;
    }
    if (loopEnd != 0 && loopStart < loopEnd && loopEnd <= frames) {
        /* the loop a whole number of frames at the new rate, stepped evenly through: its seam stays seamless */
        ls2 = (unsigned)(loopStart / speed + 0.5);
        le2 = ls2 + (unsigned)((loopEnd - loopStart) / speed + 0.5);
        if (le2 == ls2) {
            le2 = ls2 + 1;
        }
        introStep = ls2 > 0 ? (double)loopStart / ls2 : speed;
        loopStep = (double)(loopEnd - loopStart) / (le2 - ls2);
        m = le2;
    } else {
        loopStart = loopEnd = 0;
        m = (unsigned)(frames / speed);
        if (m == 0) {
            m = 1;
        }
    }
    out = malloc((size_t)m * 4u);
    if (out == NULL) {
        return NULL;
    }
    /* a long wave's frames shared out among up to 3 more threads (12-05: a room's ambience cached as it first
       played was 0.5 to 1.9 s of one frame of the game thread on a PC); a short one, or the comparison asked for,
       on this thread alone */
    parts = linearDb == NULL && m >= 96000u ? 4 : 1;
    for (i = 0; i < parts; i++) {
        RsJob* jb = &jobs[i];
        jb->d = d;
        jb->pcm = pcm;
        jb->frames = frames;
        jb->loopStart = loopStart;
        jb->loopEnd = loopEnd;
        jb->ls2 = ls2;
        jb->le2 = le2;
        jb->loopStep = loopStep;
        jb->introStep = introStep;
        jb->out = out;
        jb->diff = jb->total = 0.0;
        jb->linear = linearDb != NULL;
        jb->n0 = (unsigned)((unsigned long long)m * (unsigned)i / (unsigned)parts);
        jb->n1 = (unsigned)((unsigned long long)m * (unsigned)(i + 1) / (unsigned)parts);
    }
    for (i = 1; i < parts; i++) {
        threads[i] = SDL_CreateThread(rsThread, "Resample", &jobs[i]);
        if (threads[i] == NULL) {
            rsRange(&jobs[i]); /* (no thread: here) */
        }
    }
    rsRange(&jobs[0]);
    for (i = 1; i < parts; i++) {
        if (threads[i] != NULL) {
            SDL_WaitThread(threads[i], NULL);
        }
    }
    if (linearDb != NULL && jobs[0].total > 0.0) {
        *linearDb = jobs[0].diff > 0.0 ? (float)(10.0 * log10(jobs[0].diff / jobs[0].total)) : -120.f;
    }
    *outFrames = m;
    *outLoopStart = ls2;
    *outLoopEnd = le2;
    return out;
}
