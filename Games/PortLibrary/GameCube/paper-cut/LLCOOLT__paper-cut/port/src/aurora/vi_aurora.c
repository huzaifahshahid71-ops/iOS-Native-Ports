/* VI functions Aurora leaves to the application. VIWaitForRetrace is the
 * frame boundary: the game calls it once per frame after GXCopyDisp. */
#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/dvd.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <SDL3/SDL_timer.h>
#include <stdlib.h>
#include "port/aurora_pc.h"
#include "port/handheld.h"
#include "port/hd_textures.h"
#include "port/resume.h"
#include "port/os_pc.h"
#include "port/paper.h"
#include "port/dtk_pc.h"
#include "port/platform.h"
#include "port/speed.h"
#include "port/layout.h"
#include "port/savestate.h"
#include "port/rewind.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/ui_kit.h"
#include "port/menu_tap.h"
#include "port/practice.h"
#include "port/display.h"
#include "port/online.h"
#include "port/replay.h"
#include "port/companion_menu.h"
#include "port/companion.h"
#include "port/p2_window.h"
#include "port/toggles.h"
#include "port/stereo.h"
#include "port/interp_replay.h"
#include "port/ui_shot.h"
#include "port/players.h"
#include "port/launcher_back.h"
#include "port/pad_keyboard.h"
#include "port/playmodes.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/quit.h"
#include "port/gpu_start.h"
#include "port/gpu_start.h"
#include <stdio.h>
#ifdef PORT_TOUCH_OVERLAY
#include "port/touch_overlay.h"
#endif
#ifdef __EMSCRIPTEN__
#include "port/web.h"
#endif

void salPcAuroraPump(double seconds); /* hw_pc.c: MusyX null sink without a device */
void portShotInbetween(u32 frame, int k); /* shot_aurora.c */
void portShotHeld(void);                  /* shot_aurora.c */

static u32 sRetraceCount;
static VIRetraceCallback sPreCallback;
static VIRetraceCallback sPostCallback;

/* 60 Hz pacing, as headless (vi_pc.c): the game counts time in frames, and
 * Aurora presents without waiting for vsync (mailbox). Each frame is
 * presented at its field's start, and the in-between frames of a higher
 * $TTYD_FRAMERATE (interp_aurora.c) evenly through the field. $TTYD_FAST:
 * no waits. */
#define FIELD_TICKS (OS_TIMER_CLOCK / portFieldRate()) /* 60, or 50: PAL in 50 Hz */
static OSTime sNextRetrace; /* when the next game frame is due on screen */
static OSTime sSlept;       /* game time spent waiting here since the last frame shown (catch-up's measure) */

/* The game clock moved back under the frames' schedule: a shared battle online starts on the host's clock
 * (portLockstepBegin), a save state or a rewind puts its own clock back. The next frame was then due that far
 * ahead, and as both move a field a frame, every frame waited all of it: a shared battle where this game's
 * clock ran ahead of the host's (faster battles, a skipped scene's speed, another computer's clock) stood
 * 12 s on each frame after the curtain (#112), and a gate's 0.2 s moved back stood 0.2 s on each. paceFrame
 * schedules the frames from the clock as it is now when the next one is due further ahead than a frame can be
 * (clockBackLimit); and no wait here is ever longer than this (in-between frames' too): none is taken. */
#define CLOCK_BACK_TICKS (OS_TIMER_CLOCK / 4) /* (the most a frame waits: slow speed's 50 % is 2 fields) */
static int sClockBack;

static void clockBackNote(OSTime ahead) {
    if (!sClockBack) {
        printf("[vi] the game clock moved back %lld ms under the frames' schedule: paced from now\n",
               (long long)OSTicksToMilliseconds(ahead));
        fflush(stdout);
    }
    sClockBack = 1;
}

/* the furthest the next frame can be due ahead of the clock: a field, and at slow speed's p % a field's 100/p (the
   clock runs slower than the sleep waiting for it); and half a field more */
static OSTime clockBackLimit(void) {
    const int pct = portSpeedPercent();
    return FIELD_TICKS * 100 / (pct > 0 && pct < 100 ? pct : 100) + FIELD_TICKS / 2;
}

/* Tests ($TTYD_PACE_TEST=1, #112): the frames' schedule kept under $TTYD_FAST, each wait measured, not slept; a
 * frame that would wait over 2 fields is logged ("[vi] pace test: a frame would wait"), and the longest every 600
 * frames. $TTYD_PACE_TEST_AHEAD_MS=N: at game frame $TTYD_PACE_TEST_AT (default 600) this game's clock is put N ms
 * ahead, as a game whose clock ran ahead of the host's: a shared battle's start (the host's clock) then moves it
 * back under the schedule. */
static int paceTest(void) {
    static int sOn = -1;
    if (sOn < 0) {
        const char* v = getenv("TTYD_PACE_TEST");
        sOn = v != NULL && v[0] != '0';
    }
    return sOn;
}

static OSTime sPaceLongest;

static void paceTestWait(OSTime wait) {
    if (wait > sPaceLongest) {
        sPaceLongest = wait;
    }
    if (wait > 2 * FIELD_TICKS) {
        printf("[vi] pace test: a frame would wait %.2f ms (frame %u)\n",
               (double)OSTicksToMicroseconds(wait) / 1000.0, (unsigned)sRetraceCount);
        fflush(stdout);
    }
}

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

static void waitUntil(OSTime when) {
    static int sFast = -1;
    OSTime now = OSGetTime();
    if (sFast < 0) {
        sFast = getenv("TTYD_FAST") != NULL;
    }
    if (now < when && when - now > CLOCK_BACK_TICKS) {
        clockBackNote(when - now);
        return;
    }
    if (sFast && now < when && paceTest()) {
        paceTestWait(when - now); /* (measured, not slept) */
    }
#ifdef __EMSCRIPTEN__
    /* the browser: no sleeping here; the frame's start waits for the screen (web_pc.c) */
    portWebPaceTo(!sFast ? when : 0);
    (void)now;
    return;
#endif
    if (!sFast && now < when) {
        SDL_DelayPrecise((Uint64)OSTicksToMicroseconds(when - now) * 1000);
        sSlept += OSGetTime() - now;
    }
}

/* --- Keep game speed when the GPU falls behind ("keep_game_speed", port/include/port/toggles.h) ---
 * The game's logic is a step per field (60 a second), and each is shown with the in-between frames
 * of a higher frame rate after it. When drawing them takes longer than a field (ray-traced lighting at
 * 120, a slow GPU), every field came later and the whole game played slower (90 shown of 120: 75 %).
 * Now, while the frames shown cost more than the fields give them (sOverloaded: the work of one,
 * averaged, times the frames a field asks for), a game that is behind its clock first leaves out the
 * in-between frames that come too late, then runs its next game frames undrawn (battery_aurora.c's
 * undrawn frames, portPacingBehind) until it is on time again, at most CATCHUP_MAX in a row so a long
 * stall doesn't fast-forward (paceFrame's resynchronizing after 4 fields does the rest). Smoothness
 * drops; the game keeps its real speed, and the audio (on its own clock) stays with it. A small drift
 * (a 59.94 Hz display's vsync) is no overload: such a game still runs as before.
 * Never with $TTYD_FAST, in lockstep (replays, shared online battles), a ghost race, console-accurate
 * mode, fast-forward or frame advance: there every frame is drawn, exactly as before. */
#define CATCHUP_MAX 3 /* undrawn game frames in a row at most (50 ms at 60: 15 shown a second at the least, a slow
                         phone's; 2 let a GPU under 20 a second slow the game) */
static OSTime sLastShown;    /* game time a frame was last shown (0: start again) */
static OSTime sWorkPerShown; /* the work for each frame shown, averaged (game ticks) */
static int sOverloaded;
/* a frame shown costs more than a whole field (on above 102 %, off below 100 %, as sOverloaded): then no in-between
 * frame fits at all. Each one cost as much as a game frame's own and showed nothing new; while paceFrame's
 * resynchronizing after 4 fields kept their slots "on time", they were still drawn, and the game ran at half speed
 * (a Thor in gor_01 with the remake rooms: 50 ms a frame shown, 11 game frames drawn and 8 in-between a second, the
 * game at 28 frames a second). Now they are all left out and the game frames run undrawn between as keep game speed
 * means them to */
static int sHeavy;
static int sStalls; /* frames shown in a row that each took over 4 fields (catchUpMeasure) */
static int sHitches; /* frames shown in a row that each took over twice their share of a field (catchUpMeasure) */
#define HITCH_MAX 8  /* (more in a row: a GPU that slow, measured) */
static unsigned sCaughtUp, sDropped; /* since the last [pacing] line */
static BOOL sWindowPaused;
static BOOL sDrawAgainLog; /* the first frame begun after a pause, logged (a phone back from a picker or home) */

static int catchUpAllowed(void) {
    static int* sSetting;
    static int sFast = -1;
    if (sSetting == NULL) {
        sSetting = portSettingsDeclare("keep_game_speed", 1, 0, 1);
        sFast = getenv("TTYD_FAST") != NULL;
    }
    return *sSetting && !sFast && !portLockstep() && !portReplayActive() && !portGhostRacing() &&
           !portConsoleAccurate() && !portSpeedActive() && !portFrameAdvanceHeld() && !sWindowPaused;
}

/* a frame was just shown: its work (since the one before, less the waits) into the average, and
 * whether the frames a field asks for still fit in it (on above 102 %, off again below 100 %: between 100 and 105 %
 * the game played up to 5 % slower) */
static void catchUpMeasure(void) {
    const OSTime now = OSGetTime();
    const OSTime field = FIELD_TICKS;
    if (portSpeedActive()) {
        /* fast-forward (and the intro's): the game clock runs faster than the drawing, no measure;
         * after it, measured again from nothing */
        sWorkPerShown = 0;
        sOverloaded = 0;
        sHeavy = 0;
        sLastShown = 0;
        sSlept = 0;
        return;
    }
    if (sLastShown != 0 && now > sLastShown) {
        OSTime work = now - sLastShown - sSlept;
        OSTime wanted;
        if (work < 0) {
            work = 0;
        }
        if (work > field * 4 && ++sStalls < 3) {
            /* a stall (a map's load, a hitch): no measure of the drawing; paceFrame starts the clock
             * again after one rather than catching up. Three in a row are no stall but a GPU that slow
             * (a phone's under 15 a second): measured as 4 fields' work, so it catches up as well (before,
             * every frame was a stall, never overloaded, and the game ran at the drawing's pace) */
            sLastShown = now;
            sSlept = 0;
            return;
        }
        if (work > field * 4) {
            work = field * 4;
        } else {
            sStalls = 0;
        }
        /* Above the game's frame rate a frame shown has a share of a field (144 Hz: 6.9 ms), and the average is
         * read as that many a field: a hitch of a room's load (a 40 ms frame) counted 2.4 times over at 144 Hz, and
         * two or three of them in a row, as a room change has, flagged a GPU that keeps up as overloaded. Its
         * in-between frames were left out and game frames run undrawn for a fifth of a second after each warp pipe
         * or door (a Discord report, 144 Hz, 12-07); at 60 Hz the same frames never did. A frame shown that took
         * over twice its share is a hitch, not measured, unless HITCH_MAX come in a row (a GPU that slow). */
        if (portInterpActive() && !portBatterySaving()) {
            const OSTime share = field * portFieldRate() / portInterpRate();
            if (work <= share * 2) {
                sHitches = 0;
            } else if (sHitches < HITCH_MAX) {
                sHitches++;
                sLastShown = now;
                sSlept = 0;
                return;
            }
        } else {
            sHitches = 0;
        }
        /* (from 0: a sustained load is seen within half a second, a few slow first frames aren't) */
        sWorkPerShown += (work - sWorkPerShown) / 16;
        /* the frames shown a field, on average (144 Hz: 2.4; none in between with battery saver) */
        wanted = portBatterySaving() ? sWorkPerShown : sWorkPerShown * portInterpRate() / portFieldRate();
        if (wanted > field * 51 / 50) {
            sOverloaded = 1;
        } else if (wanted < field) {
            sOverloaded = 0;
        }
        if (sWorkPerShown > field * 51 / 50) {
            sHeavy = 1;
        } else if (sWorkPerShown < field) {
            sHeavy = 0;
        }
    }
    sLastShown = now;
    sSlept = 0;
}

/* a hold (frame advance, a lost controller): the time in it isn't work */
static void catchUpForget(void) {
    sLastShown = 0;
    sStalls = 0;
    sHitches = 0;
    sSlept = 0;
}

/* $TTYD_TEST_BEHIND=N (tests): a GPU behind, as keep game speed meets it, in $TTYD_FAST's runs too: every Nth game
 * frame drawn has its in-between frames left out (too late) and the game frame after it runs undrawn, so the next
 * picture comes two game frames on with none between (an iPhone at 120 fps with the remake rooms, 11-30: the remake's
 * "drawn in the frame before" windows lapsed there, a flash every few frames) */
static int sTestBehind = -1;
static unsigned sTestBehindCount;
static int sTestBehindNow; /* this drawn frame is late: its in-between frames left out, the next game frame undrawn */

static int testBehind(void) {
    if (sTestBehind < 0) {
        const char* v = getenv("TTYD_TEST_BEHIND");
        sTestBehind = v != NULL && atoi(v) > 1 ? atoi(v) : 0;
        if (sTestBehind > 0) {
            printf("[pacing] test: behind every %d drawn frames (in-between frames left out, the next undrawn)\n",
                   sTestBehind);
            fflush(stdout);
        }
    }
    return sTestBehind;
}

/* battery_aurora.c, at a game frame's start: 1 when it is due on screen already (a field or more
 * behind) and may go undrawn; sinceDrawn: the game frames since the last one drawn (1: none undrawn) */
int portPacingBehind(int sinceDrawn) {
    const int cap = portStateSyncLinked() ? 1 : CATCHUP_MAX; /* online: gentler */
    if (testBehind() > 0) {
        const int behind = sTestBehindNow && sinceDrawn <= cap;
        sTestBehindNow = 0;
        return behind;
    }
    if (!sOverloaded || sinceDrawn > cap || !catchUpAllowed()) {
        return 0;
    }
    return OSGetTime() >= sNextRetrace;
}

/* it went undrawn (battery_aurora.c: not when a new draw pass made it drawn) */
void portPacingCaughtUp(void) {
    sCaughtUp++;
}

/* --- Fast-forward's frames when the screen holds them back (GitHub #63) ---
 * Fast-forward and faster battles (speed_aurora.c) run the game clock at a multiple of real time, and the
 * frames, paced on that clock, are to come that much sooner: vsync goes off for it. A screen that still shows
 * a frame only at its refresh (the Steam Deck's compositor, a driver's forced vsync, a phone's display link, a
 * GPU at its limit) held every frame to the display's rate. The clock-timed things (the characters'
 * animations, effects, timers) still sped up, but all that steps once a frame (Mario's and the partners'
 * walking and running, most NPCs' moves, the scripts) stayed at 1x, or a little slower with keep game speed's
 * catch-up off. Now, while the clock runs fast, a game frame already due when it starts runs undrawn
 * (battery_aurora.c), at most the speed's multiple less one in a row: the game's frames keep the clock's pace
 * and the screen shows what it can. A screen that keeps up is never behind, so nothing changes there.
 * Not in lockstep (replays, shared battles: no fast-forward there but a replay's own pacing), not in frame
 * advance or while paused.
 * $TTYD_FF_TEST_DRAW=N (tests, where $TTYD_FAST's virtual clock has no fast-forward): a frame shown of every N
 * game frames, the others undrawn, as a held-back screen at N x would; the game's frames are the same. */
int portPacingFastBehind(int sinceDrawn) {
    static int sTestDraw = -1;
    int speed;
    if (sTestDraw < 0) {
        const char* v = getenv("TTYD_FF_TEST_DRAW");
        sTestDraw = v != NULL && atoi(v) > 1 ? atoi(v) : 0;
        if (sTestDraw > 0) {
            printf("[speed] test: a frame shown of every %d game frames\n", sTestDraw);
            fflush(stdout);
        }
    }
    if (sWindowPaused || portFrameAdvanceHeld()) {
        return 0;
    }
    if (sTestDraw > 0) {
        return sinceDrawn < sTestDraw;
    }
    speed = portClockSpeed();
    if (speed <= 1 || sinceDrawn >= speed || portLockstep() || portReplayActive()) {
        return 0;
    }
    return OSGetTime() >= sNextRetrace;
}

/* an in-between frame t (0..1) of the way through the field, the frames shown a field apart: left out when it
 * comes a frame or more late */
static int catchUpDropAt(f32 t, OSTime apart) {
    const OSTime slot = sNextRetrace - FIELD_TICKS + (OSTime)((f64)FIELD_TICKS * t);
    if (testBehind() > 0) {
        sDropped += sTestBehindNow ? 1u : 0u;
        return sTestBehindNow;
    }
    if (!sOverloaded || !catchUpAllowed() || (!sHeavy && OSGetTime() - slot < apart)) {
        return 0;
    }
    sDropped++;
    return 1;
}

/* in-between frame k of frames (the replay path's) */
static int catchUpDropInBetween(int k, int frames) {
    return catchUpDropAt((f32)k / (f32)frames, FIELD_TICKS / frames);
}

/* "[pacing] caught up N frames", at most every 5 seconds (and a line a second of the game's own rate,
 * with $TTYD_FPS_LOG: game frames run, drawn and in-between frames shown, for the tests) */
static void pacingLog(int drawn, int inBetween) {
    static Uint64 sToldAt, sFrom;
    static unsigned sGame, sDrawn, sBetween;
    static int sFpsLog = -1;
    const Uint64 now = SDL_GetTicksNS();
    if ((sCaughtUp != 0 || sDropped != 0) && (sToldAt == 0 || now - sToldAt >= 5000000000ull)) {
        printf("[pacing] caught up %u frames (%u in-between frames left out); %.1f ms of work a frame shown, "
               "%d a field, at retrace %u\n",
               sCaughtUp, sDropped, (double)OSTicksToMicroseconds(sWorkPerShown) / 1000.0, portInterpFrames(),
               (unsigned)sRetraceCount);
        fflush(stdout);
        sToldAt = now;
        sCaughtUp = sDropped = 0;
    }
    if (sFpsLog < 0) {
        const char* v = getenv("TTYD_FPS_LOG");
        sFpsLog = v != NULL && v[0] != '\0' && v[0] != '0';
        sFrom = now;
    }
    if (!sFpsLog) {
        return;
    }
    sGame++;
    sDrawn += drawn;
    sBetween += inBetween;
    {
        /* and every 10 seconds, the game frames run in them: 60 a second when it keeps its speed */
        static Uint64 sWinFrom;
        static unsigned sWinGame, sWinShown;
        if (sWinFrom == 0) {
            sWinFrom = now;
        }
        sWinGame++;
        sWinShown += drawn + inBetween;
        if (now - sWinFrom >= 10000000000ull) {
            const double s = (double)(now - sWinFrom) / 1e9;
            printf("[pacing] game %.1f frames/s over 10 s, %.1f shown/s\n", sWinGame / s, sWinShown / s);
            fflush(stdout);
            sWinFrom = now;
            sWinGame = sWinShown = 0;
        }
    }
    if (now - sFrom >= 1000000000ull) {
        const double s = (double)(now - sFrom) / 1e9;
        printf("[pacing] game %.1f frames/s, drawn %.1f/s, in-between %.1f/s, retrace %u%s\n", sGame / s,
               sDrawn / s, sBetween / s, (unsigned)sRetraceCount,
               sHeavy && sOverloaded ? ", behind (no in-between frames)" : sOverloaded ? ", behind" : "");
        fflush(stdout);
        sFrom = now;
        sGame = sDrawn = sBetween = 0;
    }
}

/* $TTYD_PRESENT_TRACE=N (tests): the first N frames shown after frame 300, each with its place in its game frame
 * (t; 1: the game's own) and the time it is due on the game clock, so the pace of a frame rate (90 Hz: every
 * 11.1 ms) can be read off a run whose clock isn't the wall's ($TTYD_FAST) */
static void presentTrace(f32 t) {
    static int sLeft = -1;
    if (sLeft < 0) {
        const char* v = getenv("TTYD_PRESENT_TRACE");
        sLeft = v != NULL ? atoi(v) : 0;
    }
    if (sLeft <= 0 || sRetraceCount < 300) {
        return;
    }
    sLeft--;
    printf("[present] retrace %u t %.4f due %.3f ms\n", (unsigned)sRetraceCount, (double)t,
           (double)OSTicksToMicroseconds(sNextRetrace - FIELD_TICKS + (t >= 1.f ? 0 : (OSTime)((f64)FIELD_TICKS * t))) /
               1000.0);
    fflush(stdout);
}

/* $TTYD_TEST_RENDER_DELAY_MS (tests): a slow GPU, that long more for every frame shown */
static void testRenderDelay(void) {
    static int sMs = -1;
    if (sMs < 0) {
        const char* v = getenv("TTYD_TEST_RENDER_DELAY_MS");
        sMs = v != NULL ? atoi(v) : 0;
        if (sMs > 0) {
            printf("[pacing] test: %d ms more for every frame shown\n", sMs);
            fflush(stdout);
        }
    }
    if (sMs > 0) {
        SDL_DelayPrecise((Uint64)sMs * 1000000ull);
    }
}

/* Lockstep without $TTYD_FAST (shared online battles, replays): the game clock is
 * virtual, a field per frame, so waiting on it never waits; the frames keep
 * to the real clock instead (portRealTime), a replay's playback faster with
 * fast-forward (portReplaySpeed). */
static OSTime sRealNext; /* the next frame's due time on the real clock while paced on it (0: not) */

static void paceReal(void) {
    static int sFast = -1;
    OSTime now, field;
    if (sFast < 0) {
        sFast = getenv("TTYD_FAST") != NULL;
    }
    if (sFast || !portLockstep()) {
        sRealNext = 0;
        return;
    }
    field = FIELD_TICKS / portReplaySpeed();
    now = portRealTime();
    if (sRealNext == 0 || now - sRealNext > field * 4 || sRealNext - now > field * 4) {
        sRealNext = now; /* the start, after a stall, or the real clock set back (no frame waits for it) */
    }
    if (now < sRealNext) {
        SDL_DelayPrecise((Uint64)OSTicksToMicroseconds(sRealNext - now) * 1000);
    }
    sRealNext += field;
}

/* An in-between frame k of frames waits for its slot in the field. Paced on the real clock (paceReal: a shared
 * battle online, a replay), on that clock: the virtual game clock moves a field a frame, so a wait on it never
 * waited, every in-between frame went out at once after the game's own and the mailbox present kept only the
 * last. A 120/144 Hz screen showed 60 in every online battle, then 144 again back in the field. */
static void waitInBetweenAt(f32 t) {
    if (sRealNext != 0) {
        const OSTime field = FIELD_TICKS / portReplaySpeed();
        const OSTime slot = sRealNext - field + (OSTime)((f64)field * t);
        const OSTime now = portRealTime();
        if (now < slot && slot - now <= field) {
            SDL_DelayPrecise((Uint64)OSTicksToMicroseconds(slot - now) * 1000);
        }
        return;
    }
    waitUntil(sNextRetrace - FIELD_TICKS + (OSTime)((f64)FIELD_TICKS * t));
}

static void waitInBetween(int k, int frames) {
    waitInBetweenAt((f32)k / (f32)frames);
}

/* Slow speed with $TTYD_FAST's virtual clock (tests; speed_aurora.c): the
 * game time stays one field a frame, the frames kept to the wall clock at
 * that pace instead. */
static void paceSlowFast(void) {
    static Uint64 sNextWall;
    const int percent = portSpeedPercent();
    Uint64 now = SDL_GetTicksNS();
    if (percent >= 100 || !portLockstep()) {
        sNextWall = 0;
        return;
    }
    if (sNextWall != 0 && now < sNextWall) {
        SDL_DelayPrecise(sNextWall - now);
        now = SDL_GetTicksNS();
    }
    if (sNextWall == 0 || (now > sNextWall && now - sNextWall > 100000000ull)) {
        sNextWall = now; /* the first frame, or after a stall: from now */
    }
    sNextWall += 1000000000ull * 100 / ((Uint64)portFieldRate() * (Uint64)percent);
}

/* Above the game's frame rate, a game frame over a field late with the GPU keeping up (not sOverloaded): a hitch (a
 * room's load, a battle's set-up), started again from now as a stall over 4 fields is. Caught up instead, the game
 * frames after it ran back to back with their in-between frames all past their slots, sent at once (a burst, then the
 * motion jumping ahead); with vsync's queue full they stayed late for good, each frame shown then measured at the
 * whole refresh (the time blocked in the present), a game a hair from flagged overloaded and its frames left out
 * (catchUpMeasure). At 60 Hz, on the virtual clocks ($TTYD_FAST, lockstep) and while fast-forwarding: as before. */
static int hitchLate(OSTime late) {
    static int sFast = -1;
    if (sFast < 0) {
        sFast = getenv("TTYD_FAST") != NULL;
    }
    return late > FIELD_TICKS && portInterpActive() && !sOverloaded && !sFast && !portLockstep() &&
           !portSpeedActive() && portClockSpeed() <= 1;
}

/* Waits for this field's start; the next one is FIELD_TICKS later (in game
 * time: slow speed's slower clock makes it later). */
static void paceFrame(void) {
    paceTestFrame();
    paceReal();
    paceSlowFast();
    if (sNextRetrace == 0) {
        sNextRetrace = OSGetTime();
    } else {
        /* (read without moving it: a read moves the virtual clock, and this is one game's of a shared battle) */
        const OSTime ahead = sNextRetrace - (OSTime)portGameClockPeek();
        if (ahead > clockBackLimit()) {
            clockBackNote(ahead);
            sNextRetrace = (OSTime)portGameClockPeek(); /* (and waitUntil, below, waits for nothing) */
        }
    }
    waitUntil(sNextRetrace);
    /* After a stall, resynchronize instead of running frames back to back. While the clock runs fast, a
     * frame shown at the screen's refresh is that many fields of game time: no stall, and the undrawn
     * frames after it catch up (portPacingFastBehind) */
    if (OSGetTime() - sNextRetrace > FIELD_TICKS * 4 * (OSTime)(portClockSpeed() > 1 ? portClockSpeed() : 1)) {
        sNextRetrace = OSGetTime();
    } else if (hitchLate(OSGetTime() - sNextRetrace)) {
        sNextRetrace = OSGetTime();
    } else if (sClockBack) {
        /* the clock moved back (waitUntil, above): from now, read without moving it (a read moves the virtual
           clock, and this happens on one game of a shared battle only: its clock would leave the others') */
        sNextRetrace = (OSTime)portGameClockPeek();
    }
    sClockBack = 0;
    sNextRetrace += FIELD_TICKS;
}

static void endFrame(void) {
    portStereoCompose(); /* stereoscopic 3D: the two eyes into the frame, under what follows (stereo_aurora.c) */
    portDisplayFrame(); /* the display options, and the frame's timing */
    portPaperFrame();   /* paper looks: edges, and the frame's paper shadows */
    portLayoutFrame(); /* the picture's place (portrait: at the top) */
    portModeHudPass(); /* the modes' boxes: this pass posts them anew (port/mode_hud.h) */
    portUiPassBegin(); /* the kit's posts from here on are kept until the next pass (port/ui_kit.h) */
    portModsDraw();    /* code mods' drawing, over the picture */
#ifdef PORT_TOUCH_OVERLAY
    portTouchDraw(); /* on-screen controls, over the game's frame */
#endif
    portSettingsDraw(); /* the settings page, when open */
    portUiPassEnd(); /* (the frame-time graph is the kit's: port/settings/features/perf_overlay.cpp) */
    portPadKeyboardDraw(); /* a controller's on-screen keyboard over a text field being typed in (pad_keyboard.cpp) */
    portCompanionDraw();   /* the second screen's window, when on (its own renderer) */
    portP2WindowDraw();    /* player 2's own window, when on (its own renderer) */
    testRenderDelay();
    {
        extern void portWorkerPipelinesPump(void); /* custom draws' new pipelines, built here (port/worker_pipelines.h) */
        extern void portRemakeTargetsTick(void);   /* the remake rooms' full-screen targets let go when unused
                                                      (room_deferred.cpp) */
        portWorkerPipelinesPump();
        portRemakeTargetsTick();
    }
    aurora_end_frame();
    portGpuStartFrame(); /* the first frame drawn: the graphics API started (port/include/port/gpu_start.h) */
    catchUpMeasure();
    portUiShotFrame(); /* tests: captures with the ImGui layer (port/ui_shot.h) */
}

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_video.h>
#include <stdio.h>
#include <string.h>
void portOnlineInviteEvent(const void* sdlEvent); /* invite.cpp */
int portOneSwitchEvent(const void* sdlEvent);    /* port/settings/features/one_switch.cpp */

/* Aurora reports a change of its paused state (window minimized or hidden,
 * app in the background, or unfocused with $TTYD_PAUSE_UNFOCUSED): the game
 * waits here, paused (portPause), until it can draw again (sWindowPaused, above). */

/* Aurora's events since the last look: SDL's to everyone, the window's pause */
static void handleEvents(const AuroraEvent* event) {
    for (; event != NULL && event->type != AURORA_NONE; event++) {
        if (event->type == AURORA_EXIT) {
            /* the window's close (its X, Alt+F4), the system's quit, the launcher's and the Start menu's Quit: a
               clean exit, its records written before the teardown, which can fault or hang (port/quit.h) */
            portQuitNow("the window closed");
        }
        if (event->type == AURORA_SDL_EVENT && event->sdl.type == SDL_EVENT_TERMINATING) {
            portCrashQuitStarted(); /* the system ending the app (a phone's): no crash report from here */
            portGpuStartQuit();     /* (asked to end while the graphics API starts: not the driver's doing) */
        }
        if (event->type == AURORA_SDL_EVENT && portCompanionEvent(&event->sdl)) {
            continue; /* the second screen's window's (its clicks are not the game's) */
        }
        if (event->type == AURORA_SDL_EVENT && portP2WindowEvent(&event->sdl)) {
            continue; /* player 2's window's */
        }
        if (event->type == AURORA_SDL_EVENT) {
            /* one-switch play's switch (port/include/port/one_switch.h): 2 a Dear ImGui page's, nothing else
               has it; 1 a click or touch in the game, not the game's mouse or touch controls */
            const int oneSwitch = portOneSwitchEvent(&event->sdl);
            if (oneSwitch == 2) {
                continue;
            }
            portOnlineInviteEvent(&event->sdl); /* an invite link given to the running game */
            if (event->sdl.type == SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED ||
                event->sdl.type == SDL_EVENT_WINDOW_DISPLAY_CHANGED) {
                portInterpDisplayChanged(); /* Frame rate "The display's rate": its rate now (#117) */
            }
            portSettingsEvent(&event->sdl);
            portHandheldEvent(&event->sdl); /* a handheld's Select + Start and power key (handheld_aurora.c) */
            if (oneSwitch == 0) {
                portMenuMouseEvent(&event->sdl); /* the mouse in the game's lists */
#ifdef PORT_TOUCH_OVERLAY
                portTouchEvent(&event->sdl);
#endif
            }
        }
        if (event->type == AURORA_PAUSED && !sWindowPaused) {
            sWindowPaused = TRUE;
#ifdef PORT_TOUCH_OVERLAY
            portTouchReleaseAll();
#endif
            portPause();
        } else if (event->type == AURORA_UNPAUSED && sWindowPaused) {
            sWindowPaused = FALSE;
            sDrawAgainLog = TRUE;
            portResume();
            catchUpForget();
        }
    }
}

/* $TTYD_TEST_F1_AT=<frame>[:<ms>] (tests): the full settings page opened at that retrace, as F1
 * does, once; with ms, closed again that much later (input scripts drive the pad only) */
void portSettingsToggle(void); /* port/settings/settings_ui.cpp */
static Uint64 sTestF1CloseAt;
static void testF1(void) {
    static int sDone;
    static const char* at = (const char*)1; /* (read once: this runs every frame) */
    if (at == (const char*)1) {
        at = getenv("TTYD_TEST_F1_AT");
    }
    if (!sDone && at != NULL && sRetraceCount == (u32)atoi(at)) {
        const char* ms = strchr(at, ':');
        sDone = 1;
        sTestF1CloseAt = ms != NULL ? SDL_GetTicks() + (Uint64)atoi(ms + 1) : 0;
        printf("[test] the settings page opened at frame %u\n", (unsigned)sRetraceCount);
        fflush(stdout);
        portSettingsToggle();
    }
    if (sTestF1CloseAt != 0 && SDL_GetTicks() >= sTestF1CloseAt) {
        sTestF1CloseAt = 0;
        printf("[test] the settings page closed at frame %u\n", (unsigned)sRetraceCount);
        fflush(stdout);
        portSettingsToggle();
    }
}

/* tests: $TTYD_HARD_KILL_AT=<frame>: the process ends there at once, as Android's low-memory kill does (no quit
   path, no settings write): what was written before it is all the next start finds (settings_hardkill) */
static void testHardKill(void) {
    static long sAt = -2;
    if (sAt == -2) {
        const char* v = getenv("TTYD_HARD_KILL_AT");
        sAt = v != NULL && v[0] != '\0' ? strtol(v, NULL, 10) : -1;
    }
    if (sAt >= 0 && (long)sRetraceCount >= sAt) {
        printf("[test] hard kill at frame %u: no quit path, no save\n", (unsigned)sRetraceCount);
        fflush(stdout);
        _Exit(0);
    }
}

void portAuroraBeginFrame(void) {
    for (;;) {
        testHardKill();
#ifdef __EMSCRIPTEN__
        portWebYield(); /* the last frame to the browser, and its input in */
#endif
        testF1();
        handleEvents(aurora_update());
        portQuitFrame(); /* the Start menu's Quit once the card is idle; $TTYD_QUIT_AT (port/quit.h) */
        portSettingsAutoSaveTick(); /* settings.txt kept as the settings are, once a second (settings_aurora.c) */
        {
            void portUiFontsFrame(void); /* launcher_style.cpp: the pages' fonts made again, between frames */
            portUiFontsFrame();
        }
        portGpuStartFrameBegin(); /* the first frame: its graphics API "starting" again until drawn (gpu_start.h) */
        if (!sWindowPaused && aurora_begin_frame()) {
            static int sBegun;
            if (sBegun < 2 && ++sBegun == 2) {
                /* a frame shown: a restart's old window can go now (restart.cpp) */
                void portRestartHandoffReady(void);
                portRestartHandoffReady();
            }
            if (sDrawAgainLog) {
                sDrawAgainLog = FALSE;
                printf("[aurora] drawing again after the pause\n");
                fflush(stdout);
            }
            portDisplayFrameStart();
            {
                /* the links a page asked for (a folder picked...), behind their stage, between frames: the
                   window keeps drawing while they read (port/include/port/link_wait.h) */
                void portLinkUiFrame(void);
                portLinkUiFrame();
            }
            return;
        }
        if (aurora_device_lost()) {
            /* (no frame begins on a lost device: the loss taken here, not in a frame that never comes) */
            portHdDeviceLostFrame();
        }
    }
}

/* $TTYD_LATENCY_LOG (tests): from the end of a game frame's logic (its input read, its state computed) to the
 * frame showing it presented, and to the first in-between frame showing part of it, averaged every 5 s */
static Uint64 sLogicDoneAt, sFirstPartAt;
static void latencyNote(int what) {
    static int sOn = -1;
    static double sShown, sPart;
    static unsigned sN, sNPart;
    static Uint64 sAt;
    const Uint64 now = SDL_GetTicksNS();
    if (sOn < 0) {
        const char* v = getenv("TTYD_LATENCY_LOG");
        sOn = v != NULL && v[0] != '0';
    }
    if (!sOn) {
        return;
    }
    if (what == 0) { /* the logic done */
        sLogicDoneAt = now;
        sFirstPartAt = 0;
        return;
    }
    if (sLogicDoneAt == 0) {
        return;
    }
    if (what == 1) { /* an in-between frame presented */
        if (sFirstPartAt == 0) {
            sFirstPartAt = now;
            sPart += (double)(now - sLogicDoneAt) / 1e6;
            sNPart++;
        }
        return;
    }
    sShown += (double)(now - sLogicDoneAt) / 1e6; /* the game's frame presented */
    sN++;
    sLogicDoneAt = 0;
    if (sAt == 0) {
        sAt = now;
    }
    if (now - sAt >= 5000000000ull && sN > 0) {
        printf("[latency] logic to its frame shown %.2f ms, to its first in-between frame %.2f ms (%u frames)\n",
               sShown / sN, sNPart ? sPart / sNPart : 0.0, sN);
        fflush(stdout);
        sShown = sPart = 0.0;
        sN = sNPart = 0;
        sAt = now;
    }
}

/* Frame interpolation by replay (interp_replay_aurora.c): an in-between frame k of frames, before the game's own,
 * at its time; frames < 0 asks whether it is still to be drawn (keep game speed) */
static int replayPresent(int k, int frames) {
    if (frames < 0) {
        return !catchUpDropInBetween(k, -frames);
    }
    portStereoCompose(); /* (before the capture) */
    portShotInbetween(sRetraceCount - 1, k);
    portDisplayWorkDone();
    waitInBetween(k, frames);
    endFrame();
    latencyNote(1);
    return 1;
}

/* A frame's end. drawn: as the GameCube's, the frame shown and the next one
 * begun; 0, battery saver's frame that wasn't drawn (port/toggles.h): paced
 * and everything else done once a frame, but Aurora's frame stays open for
 * the next game frame to draw into, and the screen keeps the last one. */
static void retrace(int drawn) {
    int frames, k, shown, replayed = 0, gridUndrawn;
    const int replay = portInterpReplayOn();
    /* $TTYD_FAST and lockstep (replays, shared online battles): the disc reads queued this frame complete
     * before the next one (Aurora runs them on a worker thread, in wall time),
     * so a run takes the same frames however busy the machine is, as headless,
     * and two computers' games stay in step. */
    if (portLockstep()) {
        aurora_dvd_wait_idle();
    }
    /* (this game frame's frames shown: 2 or 3 in turn at 144 Hz; an undrawn one's too: the display's pace runs on) */
    portInterpFieldBegin(drawn);
    portInterpRecordStop(drawn); /* (replay: the game's frame recorded; and the draw-once check) */
    if (drawn) {
        portDisplayWorkDone();
    }
    shown = 0;
    if (replay && drawn) {
        /* the in-between frames from the frame shown to this one, replayed before it; then it, at its time */
        frames = portSpeedActive() ? 1 : portInterpFrames();
        if (sNextRetrace == 0) {
            frames = 1; /* (the first frame: no time to put them in) */
        }
        {
            const s64 fastClock = portFastClockGet();
            shown = portInterpReplayFrames(frames, replayPresent, portAuroraBeginFrame);
            portFastClockSet(fastClock);
        }
        replayed = 1;
    }
    paceFrame();
    if (drawn) {
        endFrame();
        latencyNote(2);
        presentTrace(1.f);
    }
    if (sPreCallback != NULL) {
        sPreCallback(sRetraceCount);
    }
    sRetraceCount++;
    /* Game threads (DVD manager, disc check) run while the GameCube's main
     * thread would be blocked here. */
    portThreadsRunSlice();
    portDTKPump();
    portARQPoll();
    portShotFrame();
    portFastClockFrame();
    salPcAuroraPump(1.0 / portFieldRate());
    portTraceFrame(sRetraceCount); /* $TTYD_TRACE / $TTYD_WARP, as headless */
    portWarpFrame();               /* the settings page's save warps */
    portResumeFrame();             /* quick resume's save, made while playing */
    portCrashTestFrame();          /* tests: $TTYD_CRASH_TEST, a crash on purpose (crash_pc.c) */
    portAutosaveFrame();           /* autosave at room changes (autosave_pc.c) */
    portFingerprintFrame();        /* tests: the fingerprint file (fingerprint_pc.c) */
    portCompanionFrame();          /* the second screen's snapshot (companion_pc.c) */
    if (sPostCallback != NULL) {
        sPostCallback(sRetraceCount);
    }
    latencyNote(0); /* (the game's next frame computed: its input read) */
    /* The game's next frame is now computed (and its render clocks advanced):
     * the frames between the one just shown and that one. */
    /* (an undrawn one's too when it was left undrawn for them: a frame rate not a multiple of the game's, #117) */
    if (testBehind() > 0) {
        sTestBehindNow = drawn && ++sTestBehindCount % (unsigned)testBehind() == 0;
    }
    gridUndrawn = !drawn && portBatteryGridUndrawn();
    frames = (drawn || gridUndrawn) && !replay ? portInterpBetween() : 0;
    if (portSpeedActive() && frames > 0) {
        /* no in-between frames while fast-forwarding; the snapshot stays
         * current for when it ends (below) */
        frames = 0;
    }
    portSpeedFrame();
    if (frames > 0) {
        s64 fastClock = portFastClockGet();
        int open = gridUndrawn; /* (an undrawn frame's: Aurora's frame still open, nothing in it) */
        const OSTime apart = FIELD_TICKS * portFieldRate() / portInterpRate();
        /* an undrawn game frame's first in-between frame stands in for its draw (interp_aurora.c) */
        portInterpCommitNext(gridUndrawn);
        /* nothing to blend (a map or battle change): the shown frame stays */
        for (k = 1; k <= frames && portInterpReady(); k++) {
            /* each at its place in the field, at the display's even pace (2/3 and then 1/3 at 90 Hz) */
            const f32 t = portInterpBetweenT(k);
            if (!gridUndrawn && catchUpDropAt(t, apart)) {
                continue; /* behind: this one too late to show (keep game speed) */
            }
            shown++;
            if (!open) {
                portAuroraBeginFrame();
            }
            open = 0;
            portInterpDraw(t);
            portStereoCompose(); /* (before the capture) */
            portShotInbetween(sRetraceCount - 1, k);
            portDisplayWorkDone();
            waitInBetweenAt(t);
            endFrame();
            latencyNote(1);
            presentTrace(t);
        }
        if (gridUndrawn && !open) {
            portAuroraBeginFrame(); /* (open again for the next game frame, as an undrawn frame leaves it) */
        }
        portInterpFrameDone();
        portFastClockSet(fastClock);
    } else if (!replay && portInterpActive()) {
        /* no in-between frames this game frame (fast-forward, one of 75 Hz's, an undrawn one: caught up, a
         * scene skipped): the snapshot moves on with the game all the same, so the next drawn frame's in-between
         * frames blend from the state it shows, never from an older one */
        portInterpFrameDone();
    }
    (void)replayed;
    pacingLog(drawn, shown);
    portSaveStateFrame(); /* between frames: a save state asked for */
    portRewindFrame();    /* rewind's state, or a step back (rewind_aurora.c) */
    if (!drawn) {
        handleEvents(aurora_update()); /* (input as every frame; the frame begun stays the next one's) */
        portInterpRecordStart();
        return;
    }
    /* Back to the launcher's steps (launcher_back_aurora.c): between frames, the one shown ended and the
     * next not begun, as the launcher at start runs (a phone's runs here, with frames of its own) */
    portLauncherBackFrame();
    if (portFrameAdvanceWait()) {
        /* frame advance: the game held here, its last frame drawn again (and
         * the settings page over it) until a step or the end of the hold */
        portPause();
        do {
            portAuroraBeginFrame();
            if (!replay || !portInterpReplayRedraw()) {
                portInterpDrawOnceHold(); /* (a held frame drawn again by its game code: no new game frame) */
                portInterpRedraw();
            }
            portUiHeldPass(); /* what shows while held (frame advance's hint), in the game's look (port/ui_kit.h) */
            portInterpDrawOnceHold(); /* (its pass is no game frame's draw either) */
            portStereoCompose(); /* (before the capture) */
            portShotHeld(); /* a picture taken now (F12, photo mode) is of this one */
            endFrame();
            portShotFrame(); /* and written when its readback comes */
            portSaveStateFrame();
        } while (portFrameAdvanceWait());
        portInterpDrawOnceHold(); /* (the held frame's last redraw isn't the next game frame's draw) */
        portResume();
        catchUpForget();
    }
    if (portCoopPadLost()) {
        /* player 1's controller disconnected (second_player_pc.c): the game held here as frame advance
         * holds it, this frame (with its note, player_menu_pc.c) drawn again until a Start on any controller */
        portPause();
        while (portCoopPadLostWait()) {
            portAuroraBeginFrame();
            if (!replay || !portInterpReplayRedraw()) {
                portInterpDrawOnceHold(); /* (a held frame drawn again by its game code: no new game frame) */
                portInterpRedraw();
            }
            portUiHeldPass();
            portInterpDrawOnceHold();
            portStereoCompose();
            portShotHeld();
            endFrame();
            portShotFrame();
            SDL_Delay(8); /* (no game frame to pace it) */
        }
        portInterpDrawOnceHold(); /* (the held frame's last redraw isn't the next game frame's draw) */
        portResume();
        catchUpForget();
    }
    portAuroraBeginFrame();
    portCompanionMenuFrame(); /* the second screen's Start menu, drawn before the game's frame (companion_menu_aurora.c) */
    portInterpRecordStart(); /* replay: the game's next frame recorded (interp_replay_aurora.c) */
}

void VIWaitForRetrace(void) {
    retrace(1);
}

void portBatteryFrameUndrawn(void) {
    retrace(0);
}

void VISetNextFrameBuffer(void* fb) {}
void VISetBlack(BOOL black) {}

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

u32 VIGetDTVStatus(void) {
    return 1;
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
