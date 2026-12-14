/* The game's own sound effects measured once on the device (port/include/port/sfx_levels.h). */
#include "port/sfx_levels.h"

#include "port/audio_mix.h"
#include "port/file_pc.h"
#include "port/link_wait.h"
#include "port/platform.h"
#include "port/practice.h"
#include "port/remake_sfx.h"
#include "port/sound_shuffle.h"

#include "musyx/musyx.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define LIST 0x2000
#define RATE 32000
#define SUB 32                          /* (the mixer's sub-frame: salPcScanTake's) */
#define SUBS_PER_QUANTUM 5
#define WINDOW_SUBS (SFX_LEVELS_WINDOW_MS * RATE / 1000 / SUB)
#define MAX_SUBS (SFX_LEVELS_MAX_MS * RATE / 1000 / SUB)
#define TAIL_QUANTA 200                 /* (a key-off's release let ring at most 1 s more, not counted) */
#define SCAN_TAG 63                     /* (the slots are 1..40) */
#define SLICE 32                        /* (sounds measured per hold of the mix: the device's callback runs between) */
#define FILE_NAME "sfx_levels_game.txt"
#define FILE_HEAD "# Paper Cut: the game's sound effects' loudness, measured on this device; v1 "

static float sLevel[LIST];
static int sReady;

float portSfxGameLevel(int i) {
    return sReady && i >= 0 && i < LIST ? sLevel[i] : 0.f;
}

/* the largest sum of w values in a row over e[0..n) (fewer than w: all of them), over w */
static double loudestWindow(const double* e, unsigned n, unsigned w) {
    double sum = 0.0, best = 0.0;
    unsigned i;
    for (i = 0; i < n; i++) {
        sum += e[i];
        if (i >= w) {
            sum -= e[i - w];
        }
        best = sum > best ? sum : best;
    }
    return best;
}

float portSfxLevelOf(const short* pcm, unsigned n, unsigned loopStart, unsigned loopEnd, double framesPerSecond) {
    const unsigned w = (unsigned)(SFX_LEVELS_WINDOW_MS * framesPerSecond / 1000.0);
    const unsigned most = (unsigned)(SFX_LEVELS_MAX_MS * framesPerSecond / 1000.0);
    double* e;
    unsigned k, p, len;
    double best;
    if (pcm == NULL || n == 0 || w == 0) {
        return 0.f;
    }
    len = loopEnd > loopStart && loopEnd <= n ? most : (n < most ? n : most);
    e = (double*)malloc(sizeof(double) * len);
    if (e == NULL) {
        return 0.f;
    }
    for (k = 0, p = 0; k < len; k++, p++) {
        double a, b;
        if (loopEnd > loopStart && loopEnd <= n && p >= loopEnd) {
            p = loopStart;
        }
        a = pcm[p * 2];
        b = pcm[p * 2 + 1];
        e[k] = a * a > b * b ? a * a : b * b;
    }
    best = loudestWindow(e, len, w);
    free(e);
    return (float)sqrt(best / w);
}

/* the sound table as it is (names, ids, volumes, pitches): the file is for this table only */
static unsigned long long tableHash(void) {
    unsigned long long h = 1469598103934665603ull;
    int i, n = portPsndSfxCount();
    for (i = 0; i < n && i < LIST; i++) {
        unsigned fx;
        int vol, pitch;
        const char* name = portPsndSfxName(i);
        char buf[160];
        size_t k, len;
        if (!portPsndSfxInfo(i, &fx, &vol, &pitch)) {
            continue;
        }
        len = (size_t)snprintf(buf, sizeof(buf), "%d %s %08X %d %d;", i, name, fx, vol, pitch);
        for (k = 0; k < len && k < sizeof(buf); k++) {
            h = (h ^ (unsigned char)buf[k]) * 1099511628211ull;
        }
    }
    return h;
}

static void filePath(char* out, size_t size) {
    snprintf(out, size, "%s/%s", portPracticeUserDir(), FILE_NAME);
}

static int readFile(unsigned long long hash) {
    char path[1200], line[160], head[160];
    FILE* f;
    int n = 0;
    filePath(path, sizeof(path));
    f = portFopen(path, "r");
    if (f == NULL) {
        return 0;
    }
    snprintf(head, sizeof(head), "%s%016llx\n", FILE_HEAD, hash);
    if (fgets(line, sizeof(line), f) == NULL || strcmp(line, head) != 0) {
        fclose(f);
        return 0; /* (another table, or an older file: measured again) */
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        int i;
        float lv;
        if (sscanf(line, "%d %f", &i, &lv) == 2 && i >= 0 && i < LIST) {
            sLevel[i] = lv;
            n++;
        }
    }
    fclose(f);
    return n > 0;
}

static void writeFile(unsigned long long hash) {
    char path[1200], tmp[1210];
    FILE* f;
    int i;
    filePath(path, sizeof(path));
    snprintf(tmp, sizeof(tmp), "%s.tmp", path);
    f = portFopen(tmp, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "%s%016llx\n", FILE_HEAD, hash);
    for (i = 0; i < LIST; i++) {
        if (sLevel[i] != 0.f) {
            fprintf(f, "%d %.1f\n", i, sLevel[i]);
        }
    }
    if (portCloseWritten(f)) {
        portRename(tmp, path);
    } else {
        portRemove(tmp);
    }
}

/* one sound played into the unheard mix and measured; its level (-1 silent) */
static float measure(int i, double* e) {
    unsigned fx;
    int vol, pitch, prev, q, alive = 1;
    unsigned n = 0;
    double sub[SUBS_PER_QUANTUM];
    SND_VOICEID vid;
    if (!portPsndSfxInfo(i, &fx, &vol, &pitch) || (fx & 0xC0000000u) != 0 || vol == 0) {
        return 0.f; /* (streams and songs aren't effects; a silent entry has no level to match) */
    }
    prev = salPcTag(SCAN_TAG);
    vid = sndFXStart((SND_FXID)(fx & 0xFFFF), 127, 64); /* (as SoundEfxPlayEx: full, then the volume) */
    if (vid != SND_ID_ERROR) {
        sndFXVolume(vid, (u8)vol);
        sndFXPitchBend(vid, (u16)(pitch + 0x2000));
    }
    salPcTag(prev);
    if (vid == SND_ID_ERROR) {
        return 0.f;
    }
    salPcScanTag(SCAN_TAG);
    for (q = 0; n + SUBS_PER_QUANTUM <= MAX_SUBS; q++) {
        int k;
        salPcScanQuantum();
        salPcScanTake(sub);
        for (k = 0; k < SUBS_PER_QUANTUM; k++) {
            e[n++] = sub[k];
        }
        if (sndFXCheck(vid) == SND_ID_ERROR) {
            alive = 0;
            break;
        }
    }
    if (alive) { /* a loop, or longer than the window: let go, its release rung out unheard */
        sndFXKeyOff(vid);
        for (q = 0; q < TAIL_QUANTA && sndFXCheck(vid) != SND_ID_ERROR; q++) {
            salPcScanQuantum();
            salPcScanTake(sub);
        }
        if (sndFXCheck(vid) != SND_ID_ERROR) {
            sndSilence();
            salPcScanQuantum();
        }
    }
    salPcScanTag(0);
    {
        const double best = loudestWindow(e, n, WINDOW_SUBS);
        const float lv = (float)sqrt(best / ((double)WINDOW_SUBS * SUB));
        return lv >= 1.f ? lv : -1.f;
    }
}

/* this machine's clock in seconds (the wall's: clock() is the process's CPU time on Android and Linux) */
static double nowSeconds(void) {
    struct timespec ts;
#ifdef _WIN32
    timespec_get(&ts, TIME_UTC);
#else
    clock_gettime(CLOCK_MONOTONIC, &ts); /* Android before API 29 has no timespec_get */
#endif
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

/* nothing the measures started plays on (a loop's chained voices, a release that rings): all stopped, and a few
   quanta made so their stops are done, the de-pop's leftovers cleared, before the mix is let go */
static void sliceEnd(int quanta) {
    int q;
    sndSilence();
    for (q = 0; q < quanta; q++) {
        salPcScanQuantum();
    }
    salPcClearDepop();
    salPcScanQuantum();
    salPcScanEnd();
}

/* tests: $TTYD_SFX_LEVELS_SLOW=<n> makes the scan n times as slow (each slice's own time slept n - 1 times more,
 * the mix held), as a phone's CPU would, to time the first start's stage (sfx_levels_scan_slow_touch) */
static void slowDown(double since) {
    static int factor = -1;
    double ms;
    if (factor < 0) {
        const char* s = getenv("TTYD_SFX_LEVELS_SLOW");
        factor = s != NULL && atoi(s) > 1 ? atoi(s) : 0;
    }
    if (factor == 0) {
        return;
    }
    ms = (nowSeconds() - since) * 1000.0 * (factor - 1);
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    {
        struct timespec t;
        t.tv_sec = (time_t)(ms / 1000.0);
        t.tv_nsec = (long)((ms - (double)t.tv_sec * 1000.0) * 1e6);
        nanosleep(&t, NULL);
    }
#endif
}

typedef struct ScanJob {
    int n, measured, done, silent, stopped;
} ScanJob;

/* The scan, behind the stage (portLinkRun: on a thread of its own while the window draws it, the game's thread
 * waiting in it, so nothing else plays or touches MusyX; inline without a window). The mix is held a slice at a
 * time, so the audio device's callback runs between them (it gives nothing new while one is held). */
static void scanWork(void* user) {
    static double e[MAX_SUBS + SUBS_PER_QUANTUM];
    ScanJob* j = (ScanJob*)user;
    double t0;
    int i;
    portLinkSetLook("Preparing: %d of %d", "Only the first time. Press any button to start now.", 1);
    for (i = 0; i < j->n; i += SLICE) {
        int k;
        if (portLinkCancelled()) {
            j->stopped = 1;
            break;
        }
        portLinkProgress(i, j->n);
        t0 = nowSeconds();
        salPcScanBegin();
        for (k = i; k < i + SLICE && k < j->n; k++) {
            sLevel[k] = measure(k, e);
            j->done += sLevel[k] > 0.f;
            j->silent += sLevel[k] < 0.f;
            j->measured = k + 1;
        }
        slowDown(t0);
        sliceEnd(4);
    }
    portLinkProgress(j->measured, j->n);
    /* (the last slice's stops given time to finish, as the whole scan's were) */
    salPcScanBegin();
    sliceEnd(40);
}

static ScanJob sJob;
static unsigned long long sHash;
static double sStart;

/* after the scan (the frame's start, its stage gone; or at once without a window) */
static void scanDone(void* user, int ok) {
    ScanJob* j = (ScanJob*)user;
    (void)ok;
    salPcMixReserve(0); /* (the holds' 30 ms queued ahead no longer needed: no lag added for the rest of the run) */
    sReady = 1; /* (stopped: the sounds measured so far used, the rest learnt as they play, as before the scan) */
    if (j->stopped) {
        printf("[sfx levels] the scan stopped by a press after %d of %d sounds in %.1f s: measured again at the "
               "next start\n",
               j->measured, j->n, nowSeconds() - sStart);
    } else {
        writeFile(sHash);
        printf("[sfx levels] the game's sounds measured: %d, %d silent, in %.1f s (%s)\n", j->done, j->silent,
               nowSeconds() - sStart, FILE_NAME);
    }
    fflush(stdout);
}

void portSfxLevelsScan(void) {
    if (sReady || sJob.n > 0 || !portRemakeSfxWanted()) {
        return;
    }
    sHash = tableHash();
    memset(sLevel, 0, sizeof(sLevel));
    if (readFile(sHash)) {
        sReady = 1;
        printf("[sfx levels] the game's sound levels read (%s)\n", FILE_NAME);
        fflush(stdout);
        return;
    }
    memset(&sJob, 0, sizeof(sJob));
    sJob.n = portPsndSfxCount() < LIST ? portPsndSfxCount() : LIST;
    sStart = nowSeconds();
    /* (asked here from the disc's thread, which runs after the frame was shown: the scan runs at the next frame's
       start, between frames, before the game's next frame plays anything) */
    portLinkLater("Remake sound effects", scanWork, scanDone, &sJob, 1);
}
