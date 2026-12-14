/* Video interface: frame pacing at 60 Hz and the frame boundary.
 *
 * VIWaitForRetrace does what Aurora's does (port/src/aurora/vi_aurora.c), in
 * the same order and with the same reads of the game clock, so a run from
 * the same input ($TTYD_FAST: the virtual clock) plays out frame for frame
 * as on Aurora, with the same fingerprints ($TTYD_FINGERPRINT): the
 * headless build is the fast backend for scripted test runs. */
#include <dolphin.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "port/os_pc.h"
#include "port/platform.h"
#include "port/dtk_pc.h"
#include "port/online.h"
#include "port/resume.h"
#include <stdio.h>
#include <string.h>

void salPcHeadlessPump(double seconds);
void portCompanionFrame(void); /* companion_pc.c */

#define FIELD_TICKS (OS_TIMER_CLOCK / portFieldRate()) /* 60, or 50: PAL in 50 Hz */

static u32 sRetraceCount;
static OSTime sNextRetrace;
static BOOL sBlack = TRUE;
static VIRetraceCallback sPreCallback;
static VIRetraceCallback sPostCallback;

static void sleepTicks(OSTime ticks) {
    s64 us = OSTicksToMicroseconds(ticks);
#ifdef _WIN32
    Sleep((DWORD)(us / 1000));
#else
    struct timespec ts;
    ts.tv_sec = (time_t)(us / 1000000);
    ts.tv_nsec = (long)(us % 1000000) * 1000;
    nanosleep(&ts, NULL);
#endif
}

void VIInit(void) {}

/* $TTYD_FAST: no waits (one read of the clock, as Aurora's waitUntil) */
/* (and a clock moved back under the schedule, as Aurora's: a shared battle on the host's clock, a save state,
 * #112: no wait, the frames scheduled from now) */
static int sClockBack;

/* Tests: $TTYD_PACE_TEST, $TTYD_PACE_TEST_AT and $TTYD_PACE_TEST_AHEAD_MS as Aurora's (vi_aurora.c): the waits
 * measured under $TTYD_FAST, not slept, a frame that would wait over 2 fields logged; the clock put ahead */
static int paceTest(void) {
    static int sOn = -1;
    if (sOn < 0) {
        const char* v = getenv("TTYD_PACE_TEST");
        sOn = v != NULL && v[0] != '0';
    }
    return sOn;
}

static OSTime sPaceLongest;

static void paceTestFrame(void) {
    static int sAt = -1;
    static long long sAheadMs;
    if (!paceTest()) {
        return;
    }
    if (sAt < 0) {
        const char* at = getenv("TTYD_PACE_TEST_AT");
        const char* ahead = getenv("TTYD_PACE_TEST_AHEAD_MS");
        sAt = at != NULL ? atoi(at) : 600;
        sAheadMs = ahead != NULL ? atoll(ahead) : 0;
    }
    if (sAheadMs != 0 && sRetraceCount == (u32)sAt) {
        portLockstepBegin(portLockstepClock() + (s64)OSMillisecondsToTicks((OSTime)sAheadMs));
        printf("[vi] pace test: this game's clock put %lld ms ahead (frame %u)\n", sAheadMs, (unsigned)sRetraceCount);
        fflush(stdout);
    }
    if (sRetraceCount % 600 == 599) {
        printf("[vi] pace test: longest wait %.2f ms (frame %u)\n",
               (double)OSTicksToMicroseconds(sPaceLongest) / 1000.0, (unsigned)sRetraceCount);
        fflush(stdout);
        sPaceLongest = 0;
    }
}

static void clockBackNote(OSTime ahead) {
    if (!sClockBack) {
        printf("[vi] the game clock moved back %lld ms under the frames' schedule: paced from now\n",
               (long long)OSTicksToMilliseconds(ahead));
        fflush(stdout);
    }
    sClockBack = 1;
}

static void waitUntil(OSTime when) {
    static int sFast = -1;
    OSTime now = OSGetTime();
    if (sFast < 0) {
        sFast = getenv("TTYD_FAST") != NULL;
    }
    if (now < when && when - now > OS_TIMER_CLOCK / 4) {
        clockBackNote(when - now);
        return;
    }
    if (sFast && now < when && paceTest()) {
        const OSTime wait = when - now; /* (measured, not slept) */
        if (wait > sPaceLongest) {
            sPaceLongest = wait;
        }
        if (wait > 2 * FIELD_TICKS) {
            printf("[vi] pace test: a frame would wait %.2f ms (frame %u)\n",
                   (double)OSTicksToMicroseconds(wait) / 1000.0, (unsigned)sRetraceCount);
            fflush(stdout);
        }
    }
    if (!sFast && now < when) {
        sleepTicks(when - now);
    }
}

static void paceFrame(void) {
    paceTestFrame();
    if (sNextRetrace == 0) {
        sNextRetrace = OSGetTime();
    } else {
        /* the next frame due further ahead than a field and a half (no slow speed here): the clock moved back, as
           Aurora's paceFrame (read without moving it: one game's of a shared battle) */
        const OSTime ahead = sNextRetrace - (OSTime)portGameClockPeek();
        if (ahead > FIELD_TICKS + FIELD_TICKS / 2) {
            clockBackNote(ahead);
            sNextRetrace = (OSTime)portGameClockPeek();
        }
    }
    waitUntil(sNextRetrace);
    /* After a stall, resynchronize instead of running frames back to back. */
    if (OSGetTime() - sNextRetrace > FIELD_TICKS * 4) {
        sNextRetrace = OSGetTime();
    } else if (sClockBack) {
        sNextRetrace = (OSTime)portGameClockPeek(); /* (read without moving the virtual clock: one game's only) */
    }
    sClockBack = 0;
    sNextRetrace += FIELD_TICKS;
}

void VIWaitForRetrace(void) {
    paceFrame();
    if (!portPlatformPoll()) {
        exit(0);
    }
    if (!sBlack) {
        portPlatformPresent();
    }
    if (sPreCallback != NULL) {
        sPreCallback(sRetraceCount);
    }
    sRetraceCount++;
    /* Other game threads run while the main thread would be blocked. */
    portThreadsRunSlice();
    portDTKPump();
    portARQPoll();
    portShotFrame();
    portFastClockFrame();
    /* MusyX: render the audio of one video frame (null sink). */
    salPcHeadlessPump(1.0 / portFieldRate());
    portTraceFrame(sRetraceCount);
    portWarpFrame();      /* save warps ($TTYD_LOAD_SAVE) */
    portAutosaveFrame();  /* autosave at room changes (autosave_pc.c) */
    portFingerprintFrame(); /* the fingerprint file ($TTYD_FINGERPRINT) */
    portCompanionFrame();
    if (sPostCallback != NULL) {
        sPostCallback(sRetraceCount);
    }
}

void VIConfigure(const GXRenderModeObj* rm) {}
void VIConfigurePan(u16 xOrg, u16 yOrg, u16 width, u16 height) {}

void VIFlush(void) {}

void VISetNextFrameBuffer(void* fb) {}

void VISetBlack(BOOL black) {
    sBlack = black;
}

u32 VIGetRetraceCount(void) {
    return sRetraceCount;
}

/* the retrace count a save state put back had (the console's own, which the
 * game reads each frame as gp->retraceCount: savestate_aurora.c) */
void portVISetRetraceCount(u32 count) {
    sRetraceCount = count;
}

u32 VIGetNextField(void) {
    return 1;
}

u32 VIGetTvFormat(void) {
    return VI_NTSC;
}

u32 VIGetDTVStatus(void) {
    return 1; /* progressive-capable, so the game offers 480p */
}

VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback cb) {
    VIRetraceCallback old = sPreCallback;
    sPreCallback = cb;
    return old;
}

VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback cb) {
    VIRetraceCallback old = sPostCallback;
    sPostCallback = cb;
    return old;
}
