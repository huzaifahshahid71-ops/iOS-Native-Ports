/* High refresh rates: frames drawn between the game's 60 Hz frames
 * (docs/FRAME_INTERPOLATION.md, steps 1 and 2). $TTYD_FRAMERATE: 120, 144,
 * 240 or "display" (the monitor's rate); unset or 60: off.
 *
 * The game draws (marioStDisp -> camDraw) and then runs its logic, so at the
 * retrace (vi_aurora.c) the port holds the state it just showed (n, kept in
 * a snapshot) and the next one (n+1, live). An in-between frame draws the
 * live scene with, blended between the two:
 * - the render clocks: animation poses are computed from them, not stepped
 *   (animPoseMain), so models are posed at the in-between moment;
 * - every camera's view and projection matrices (and eye/target, which the
 *   billboarded NPCs face);
 * - the positions of Mario, the partners and the NPCs;
 * then puts everything back. Anything that jumped (a camera cut, a teleport,
 * a map change) is drawn as it is now. It repeats camDraw without its
 * letterbox step (which advances the cutscene bars) and without dispReInit
 * (the next real frame draws the same list); the bars, which that step
 * queues, it queues itself, between the two frames' (camdrv.c:
 * portCamLetterBoxInBetween). The logic never runs for these
 * frames, and the next real frame recomputes every pose from the real clocks:
 * runs, sweeps and audio are the same with the setting on. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>
#include <dolphin/mtx.h>
#include <SDL3/SDL.h>
#include <aurora/aurora.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "memory.h"
#include "party.h"
#include "sdk/DEMOInit.h"
#include "system.h"
#include "port/aurora_pc.h"
#include "port/platform.h"
#include "port/view.h"
#include "port/widescreen.h"
#include "port/stereo.h"
#include "port/interp_replay.h"
#include "port/p2_window.h"
#include "port/split_screen.h"
#include "port/ui_kit.h" /* portUiShadePass */
#include "port/toggles.h" /* portBatteryCommit */

#undef bool

void portCamEvalNearFar(CameraEntry* camera); /* camdrv.c (camEvalNearFar is static) */
void portCamLetterBoxInBetween(f32 t);       /* camdrv.c: the cutscene bars, t between two frames' */
void portCamLetterBoxInBetweenDone(void);
extern s32 entry_n;           /* dispdrv.c: the draw list */
extern DispEntry** pSortWork;
extern DispCallback portExtMakeTexture; /* extdrv.c: its static extMakeTexture */

#define CAM_JUMP 250.0f   /* a camera moving more in one frame cut */
#define BODY_JUMP 150.0f  /* an actor moving more in one frame teleported */
#define MAX_NPCS 128

void portInterpAuditBegin(void); /* interp_audit.c: $TTYD_INTERP_AUDIT */
void portInterpAuditEnd(void);
void portInterpAuditSettle(void); /* (what is still changed once all is put back: the net check) */
void animPoseInterpBegin(void); /* animdrv.c */
void animPoseInterpEnd(void);
void portInterpRegionsSnapshot(void); /* interp_regions_aurora.c: effects, items, map objects, units, HUD */
void portInterpRegionsBlend(f32 t);
void portInterpRegionsRestore(void);
void portInterpRegionsForget(void);
void portBloomApply(void); /* bloom_aurora.c */
void portRtLightingApply(void); /* rt_lighting_aurora.c */
void portRemasterApply(void);   /* remaster_aurora.c */

typedef struct {
    BOOL valid;
    char map[sizeof(gp->currentMapName)];
    BOOL inBattle;
    OSTime clocks[6];
    struct {
        Mtx view;
        Mtx44 projection;
        Vec pos, at;
        f32 fovY;
    } cam[CAMERA_MAX];
    Vec mario;
    PartyEntry* party[2];
    Vec partyPos[2];
    NpcEntry* npcs;
    s32 npcCount;
    BOOL npcLive[MAX_NPCS];
    Vec npcPos[MAX_NPCS];
} Snapshot;

static Snapshot sPrev;
static BOOL sSceneDrawn;
static BOOL sInBetween;
static BOOL sStepsKept; /* stereo's first eye of a game frame: counters step, and are put back (portInterpStepsHere) */
static BOOL sCommit, sCommitNext; /* this in-between frame stands in for an undrawn game frame's draw (below) */
static DispEntry* sSorted[1024]; /* dispdrv.c's DISP_MAX_ENTRIES */

static int sRate = 60;       /* frames a second shown; 60 or less: off */
static int sFieldFrames = 1; /* the replay path's, this game frame's: the one shown and the in-between ones */
static int sReplayPhase;
static int sFieldPhase;      /* where the next game frame starts on the display's frames (0: on one; see below) */
static int sBetween;         /* this game frame's in-between frames, and where each falls in it (0..1) */
static f32 sBetweenT[8];
static BOOL sBetweenDrew, sBetweenOk; /* one drawn this game frame; the last game frame with any drew one */

/* The setting (settings_aurora.c: framerate= in settings.txt, or
 * $TTYD_FRAMERATE): 60 (off), 120, 144, 165, 240, ... or "display", the
 * rate of the display the window is on; at most 8 frames a game frame.
 * Shown at that rate: one that isn't a multiple of the game's (144 Hz: 2.4
 * a game frame) gets 2 or 3 in turn (portInterpFieldBegin). Until 0.6.0 it
 * was the nearest multiple of 60, so 144 and 165 Hz screens got 120.
 * "display" is read again when the display's mode changes or the window moves to another (portInterpDisplayChanged:
 * the Steam Deck's refresh rate, 45 to 90 Hz, set while playing). $TTYD_TEST_DISPLAY_HZ (tests): the display's
 * rate read as that. */
static BOOL sDisplayRate; /* the setting is "display" */

void portInterpSetRate(const char* v) {
    int rate = 60;
    sDisplayRate = v != NULL && strcmp(v, "display") == 0;
    if (sDisplayRate) {
        SDL_Window* w = aurora_get_window();
        const SDL_DisplayID d = w != NULL ? SDL_GetDisplayForWindow(w) : 0;
        const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(d != 0 ? d : SDL_GetPrimaryDisplay());
        const char* test = getenv("TTYD_TEST_DISPLAY_HZ");
        rate = mode != NULL && mode->refresh_rate > 0 ? (int)(mode->refresh_rate + 0.5f) : 60;
        if (test != NULL && atoi(test) > 0) {
            rate = atoi(test);
        }
    } else if (v != NULL) {
        rate = atoi(v);
    }
    /* a display's 119.88 / 239.76 (and 121): the multiple of 60 */
    if (rate > 60 && (rate + 2) % 60 <= 4) {
        rate = (rate + 2) / 60 * 60;
    }
    rate = rate < 60 ? 60 : rate > 480 ? 480 : rate;
    if (rate != sRate) {
        if (rate > 60 && rate % 60 == 0) {
            printf("[interp] %d frames per game frame (%d Hz)\n", rate / 60, rate);
        } else if (rate > 60) {
            printf("[interp] %.2f frames per game frame (%d Hz)\n", (double)rate / 60.0, rate);
        }
        sFieldPhase = sReplayPhase = 0;
    }
    sRate = rate;
}

void portInterpDisplayChanged(void) {
    if (sDisplayRate) {
        portInterpSetRate("display");
    }
}

int portInterpActive(void) {
    return sRate > 60 && sRate > portFieldRate();
}

int portInterpRate(void) {
    return portInterpActive() ? sRate : portFieldRate();
}

/* Each game frame's retrace (vi_aurora.c): the frames shown in it. A rate that isn't a multiple of the game's
 * (90 Hz: 1.5 a game frame, 144 Hz: 2.4) shows its frames evenly, each 1/rate after the one before, and each
 * in-between frame shows the moment it is shown at: t is its place in the game frame, not k / frames. In units of
 * 1 / (field x rate) seconds a game frame is sRate long and a frame shown field long; sFieldPhase is how far the
 * game frame starts past the display's last frame (0: its own frame is one of them). Until 0.6.0 (GitHub #117)
 * each game frame's 1 or 2 frames (90 Hz) were spread over it alone, so a 90 Hz screen got frames 16.7, 8.3 and
 * 8.3 ms apart, and with vsync each waited for the screen's next refresh: 90 a second that jittered. A game frame
 * that starts between two of the display's (portInterpOffGrid) runs undrawn (battery_aurora.c), its place on
 * screen taken by the in-between frames around it. 120 and 240 Hz: every game frame on one, as before. */
void portInterpFieldBegin(int drawn) {
    const int field = portFieldRate();
    int at, onGrid;
    if (sBetween > 0) {
        sBetweenOk = sBetweenDrew; /* (none drawn: a map change, a list drawn once, behind; the next drawn whole) */
    }
    sBetweenDrew = FALSE;
    sBetween = 0;
    if (!portInterpActive()) {
        sFieldFrames = 1;
        sFieldPhase = sReplayPhase = 0;
        return;
    }
    /* the replay path's (interp_replay_aurora.c: it replays the game's own draw, so every game frame is drawn
     * and shown): the rate's share of a game frame, what is left carried to the next (144 Hz: 2, 2, 3, ...) */
    sReplayPhase += sRate;
    sFieldFrames = sReplayPhase / field;
    sReplayPhase -= sFieldFrames * field;
    sFieldFrames = sFieldFrames < 1 ? 1 : sFieldFrames > 8 ? 8 : sFieldFrames;
    sFieldPhase %= field;
    onGrid = sFieldPhase == 0;
    if (drawn && !onGrid) {
        /* drawn all the same (online, a replay, frame advance, $TTYD_FAST, a pass made once): its own frame
         * isn't on the display's pace, so as before, the game frame's share spread over it */
        for (at = 1; at < sFieldFrames; at++) {
            sBetweenT[sBetween++] = (f32)at / (f32)sFieldFrames;
        }
    } else {
        for (at = onGrid ? field : field - sFieldPhase; at < sRate && sBetween < 8; at += field) {
            sBetweenT[sBetween++] = (f32)at / (f32)sRate;
        }
    }
    sFieldPhase = (sFieldPhase + sRate) % field;
}

int portInterpFrames(void) {
    return portInterpActive() ? sFieldFrames : 1;
}

int portInterpBetween(void) {
    return portInterpActive() ? sBetween : 0;
}

float portInterpBetweenT(int k) {
    return k >= 1 && k <= sBetween ? sBetweenT[k - 1] : 1.f;
}

int portInterpOffGrid(void) {
    return portInterpActive() && !portInterpReplayOn() && sBetweenOk && sFieldPhase % portFieldRate() != 0;
}

void portInterpSceneDrawn(void) {
    sSceneDrawn = TRUE;
}

BOOL portInterpInBetween(void) {
    return sInBetween;
}

BOOL portInterpStepsHere(void) {
    return !sInBetween || sStepsKept || sCommit;
}

BOOL portInterpPlaysHere(void) {
    return !sInBetween || sCommit;
}

/* A frame rate not a multiple of the game's (144 Hz: 2.4 frames shown a game frame) runs four game frames in five
 * undrawn (portInterpOffGrid, #117): their in-between frames are shown in their place. Draw code that steps the
 * game's state (the battle menus' ring and lists, the arrows' bob, the glyphs' pop, a message window's scroll, the
 * HUD's blink, an action command's icon slide, the coin windows' count, the blur trails...) ran only in the drawn
 * game frames then, a fifth of them: at 144 Hz the battle menu's ring turned at a fifth of its speed in steps a
 * twelfth of a second apart (a Discord report, 0.6.0 on a 144 Hz handheld). So the first in-between frame after an
 * undrawn game frame stands in for its draw: what its draw code keeps (portInterpKeep) stays as it stepped it, the
 * counters that step only in the game's frames step there (portInterpStepsHere), its sounds play
 * (portInterpPlaysHere), and the draw-time steps that take the frames since the last draw count from it
 * (portBatteryCommit). The poses, the blended positions and what the frame shown holds (portInterpHold) are put
 * back as in any in-between frame; a held region keeps the words its draw stepped (keptMerge). The step comes after
 * that game frame's logic, not before it: what the logic reads of it, it reads a game frame late, only on such
 * frames. $TTYD_INTERP_144_FIX=0 (tests): no such frame, no holdsAhead, and interp_regions_aurora.c blends none of
 * what it added with them (Mario's spin, the fades, the message windows' pop): 0.6.0's 144 Hz. */
int portInterp144Fix(void) {
    static int sOn = -1;
    if (sOn < 0) {
        const char* v = getenv("TTYD_INTERP_144_FIX");
        sOn = !(v != NULL && strcmp(v, "0") == 0);
        if (!sOn) {
            puts("[interp] the 144 Hz fixes off ($TTYD_INTERP_144_FIX=0)");
            fflush(stdout);
        }
    }
    return sOn;
}

static int commitOn(void) {
    return portInterp144Fix();
}

void portInterpCommitNext(int on) {
    sCommitNext = on && commitOn();
}

/* (address, size, bytes)... kept by portInterpKeep during an in-between draw */
static u8* sKept;
static size_t sKeptUsed, sKeptCap;

#define KEEP_ALWAYS 0x80000000u /* (a record put back even in a frame that stands in for a game frame's draw) */

static void keepRecord(void* p, unsigned int n) {
    size_t need;
    const unsigned int flagged = n;
    n &= ~KEEP_ALWAYS;
    if (!sInBetween || p == NULL || n == 0) {
        return;
    }
    need = sizeof(void*) + sizeof(unsigned int) + n;
    if (sKeptUsed + need > sKeptCap) {
        size_t nextCap = (sKeptUsed + need) * 2;
        unsigned char* next = (unsigned char*)realloc(sKept, nextCap);
        if (next == NULL) { /* (what the in-between draw changes couldn't be put back) */
            fprintf(stdout, "[interp] out of memory\n");
            abort();
        }
        sKept = next;
        sKeptCap = nextCap;
    }
    memcpy(sKept + sKeptUsed, &p, sizeof(void*));
    memcpy(sKept + sKeptUsed + sizeof(void*), &flagged, sizeof(unsigned int));
    memcpy(sKept + sKeptUsed + sizeof(void*) + sizeof(unsigned int), p, n);
    sKeptUsed += need;
}

void portInterpKeep(void* p, unsigned int n) {
    keepRecord(p, n & ~KEEP_ALWAYS);
}

/* Timed play drawn as the game frame shown (portInterpHold, port/include/port/platform.h). An in-between frame
 * draws the game frame computed next with the positions and cameras blended back toward the one shown; what isn't
 * blended (an action command's gauge and arrow, a Star Special's cursor, the slot reels) was drawn as that next
 * frame, up to a frame early, so the cue a player times a press by came early and moved in uneven steps by the
 * frame rate. A region held is copied as the game's own draw found it (the frame shown) and drawn so in every
 * in-between frame: it moves on the game's frames only, as at 60 Hz. Applied by the draw that holds it, so a
 * region the logic has since freed (its draw no longer queued) is never written. */
#define HOLD_MAX 16
static struct {
    void* p;
    unsigned int n;
    unsigned int gen;  /* the game frame it was copied in (sHoldGen) */
    unsigned int pass; /* the in-between pass it was last put in (sHoldPass) */
    u8* bytes;
    unsigned int cap;
    BOOL ahead;        /* copied at the game frame's end for the next one (holdsAhead): the game's draw copies again */
    BOOL drawn;        /* a draw asked for it in this game frame (its own, or an in-between frame's) */
    u8* post;          /* (a frame standing in for a game frame's draw: the region as its draw left it, keptMerge) */
    unsigned int postCap;
} sHolds[HOLD_MAX];
static unsigned int sHoldGen = 1;  /* steps at each game frame's end (portInterpFrameDone) */
static unsigned int sHoldPass = 1; /* steps at each in-between draw's start (and stereo's second eye) */
static BOOL sHoldApplying;         /* an in-between frame's draw (portInterpDraw), not the game's own */

void portInterpHold(void* p, unsigned int n) {
    int i, slot = -1;
    if (p == NULL || n == 0 || !portInterpActive()) {
        return;
    }
    for (i = 0; i < HOLD_MAX; i++) {
        if (sHolds[i].p == p) {
            slot = i;
            break;
        }
    }
    if (slot >= 0) {
        sHolds[slot].drawn = TRUE;
    }
    if (sHoldApplying) {
        /* an in-between frame: the region as the frame shown had it, once a pass (put back by restoreKept) */
        if (slot < 0 || sHolds[slot].gen != sHoldGen || sHolds[slot].n != n || sHolds[slot].pass == sHoldPass) {
            return; /* (not drawn by the frame shown, or already in) */
        }
        sHolds[slot].pass = sHoldPass;
        keepRecord(p, n | KEEP_ALWAYS);
        memcpy(p, sHolds[slot].bytes, n);
        return;
    }
    /* the game's own draw (or stereo's first eye, split screen's second view: the same moment): its first look */
    if (slot >= 0 && sHolds[slot].gen == sHoldGen && sHolds[slot].n == n && !sHolds[slot].ahead) {
        return;
    }
    if (slot < 0) {
        for (i = 0; i < HOLD_MAX && slot < 0; i++) {
            if (sHolds[i].p == NULL || sHolds[i].gen != sHoldGen) {
                slot = i; /* free, or not drawn this frame */
            }
        }
        if (slot < 0) {
            return; /* (more than HOLD_MAX this frame: drawn live) */
        }
    }
    if (sHolds[slot].cap < n) {
        u8* b = realloc(sHolds[slot].bytes, n);
        if (b == NULL) {
            sHolds[slot].p = NULL;
            return;
        }
        sHolds[slot].bytes = b;
        sHolds[slot].cap = n;
    }
    sHolds[slot].p = p;
    sHolds[slot].n = n;
    sHolds[slot].gen = sHoldGen;
    sHolds[slot].pass = 0;
    sHolds[slot].ahead = FALSE;
    sHolds[slot].drawn = TRUE;
    memcpy(sHolds[slot].bytes, p, n);
}

/* At a game frame's end (portInterpFrameDone), in a battle: each region held in this game frame copied again as it
 * is now, as the next game frame's draw will find it. A frame rate not a multiple of the game's runs that game frame
 * undrawn more often than not (four in five at 144 Hz), and with no draw to copy them, its in-between frames drew the
 * action command's gauge, the Star Specials' cues and the aiming reticle live: up to a frame early, in uneven steps
 * (the cue a press is timed by). When the next game frame is drawn, its draw copies them again. (In a battle only:
 * the held regions are the battle's work, there while it lasts; and only those a draw still asked for in this game
 * frame.) */
static void holdsAhead(unsigned int prevGen) {
    int i;
    if (gp == NULL || !gp->inBattle || !portInterp144Fix()) {
        for (i = 0; i < HOLD_MAX; i++) {
            sHolds[i].drawn = FALSE;
        }
        return;
    }
    for (i = 0; i < HOLD_MAX; i++) {
        const BOOL drawn = sHolds[i].drawn;
        sHolds[i].drawn = FALSE;
        if (sHolds[i].p != NULL && sHolds[i].gen == prevGen && drawn && sHolds[i].cap >= sHolds[i].n) {
            memcpy(sHolds[i].bytes, sHolds[i].p, sHolds[i].n);
            sHolds[i].gen = sHoldGen;
            sHolds[i].pass = 0;
            sHolds[i].ahead = TRUE;
        }
    }
}

/* A frame standing in for a game frame's draw (sCommit): each held region as its draw left it, before it is put back
 * (the frame computed next's); after, the words its draw changed from what was held written into it (the draw's
 * steps: an action command's icon slide). */
static void keptMergeTake(void) {
    int i;
    for (i = 0; i < HOLD_MAX; i++) {
        if (sHolds[i].p == NULL || sHolds[i].gen != sHoldGen || sHolds[i].pass != sHoldPass) {
            continue;
        }
        if (sHolds[i].postCap < sHolds[i].n) {
            u8* b = realloc(sHolds[i].post, sHolds[i].n);
            if (b == NULL) {
                continue;
            }
            sHolds[i].post = b;
            sHolds[i].postCap = sHolds[i].n;
        }
        memcpy(sHolds[i].post, sHolds[i].p, sHolds[i].n);
        sHolds[i].pass = ~0u; /* (taken: put in below) */
    }
}

static void keptMergePut(void) {
    int i;
    unsigned int w;
    for (i = 0; i < HOLD_MAX; i++) {
        if (sHolds[i].p == NULL || sHolds[i].gen != sHoldGen || sHolds[i].pass != ~0u) {
            continue;
        }
        sHolds[i].pass = sHoldPass;
        for (w = 0; w + 4 <= sHolds[i].n; w += 4) {
            if (memcmp(sHolds[i].post + w, sHolds[i].bytes + w, 4) != 0) {
                memcpy((u8*)sHolds[i].p + w, sHolds[i].post + w, 4);
            }
        }
    }
}

/* In an in-between frame: the bytes portInterpHold holds for p (the frame shown's), else NULL; for a caller that
 * holds only while they are still the same thing (another action command set up since: drawn live). */
const void* portInterpHeld(const void* p) {
    int i;
    if (!sHoldApplying || p == NULL) {
        return NULL;
    }
    for (i = 0; i < HOLD_MAX; i++) {
        if (sHolds[i].p == p && sHolds[i].gen == sHoldGen) {
            return sHolds[i].bytes;
        }
    }
    return NULL;
}

/* smartAlloc's frame-temporary blocks during an in-between draw (memory.c):
 * a scratch arena, reset for each in-between frame. */
#define SCRATCH_BYTES (16 << 20)
#define SCRATCH_BLOCKS 512
static u8* sScratch;
static size_t sScratchUsed;
static smartEntry sScratchBlocks[SCRATCH_BLOCKS];
static int sScratchCount;

BOOL portInterpScratchOwns(const void* entry) {
    return (const u8*)entry >= (const u8*)&sScratchBlocks[0] && (const u8*)entry < (const u8*)&sScratchBlocks[SCRATCH_BLOCKS];
}

void* portInterpScratchAlloc(u32 size) {
    smartEntry* e;
    size_t n = ((size_t)size + 31) & ~(size_t)31;
    if (sScratch == NULL) {
        sScratch = malloc(SCRATCH_BYTES + 32);
    }
    if (sScratch == NULL || sScratchCount == SCRATCH_BLOCKS || sScratchUsed + n > SCRATCH_BYTES) {
        return NULL; /* the real heap, then */
    }
    e = &sScratchBlocks[sScratchCount++];
    memset(e, 0, sizeof(*e));
    e->address = (u8*)(((uintptr_t)sScratch + 31) & ~(uintptr_t)31) + sScratchUsed;
    e->size = size;
    e->type = 3;
    sScratchUsed += n;
    return e;
}

/* Puts back what was kept, the latest first: a place kept twice ends as it
 * was before the first. */
static void restoreKept(BOOL commit) {
    while (sKeptUsed > 0) {
        size_t at = 0, last = 0;
        void* p;
        unsigned int n, flagged;
        while (at < sKeptUsed) { /* find the last record */
            last = at;
            memcpy(&n, sKept + at + sizeof(void*), sizeof(unsigned int));
            at += sizeof(void*) + sizeof(unsigned int) + (n & ~KEEP_ALWAYS);
        }
        memcpy(&p, sKept + last, sizeof(void*));
        memcpy(&flagged, sKept + last + sizeof(void*), sizeof(unsigned int));
        n = flagged & ~KEEP_ALWAYS;
        if (!commit || (flagged & KEEP_ALWAYS)) { /* (standing in for a draw: what it stepped stays) */
            memcpy(p, sKept + last + sizeof(void*) + sizeof(unsigned int), n);
        }
        sKeptUsed = last;
    }
}

static OSTime* renderClock(int i) {
    switch (i) {
    case 0: return &gp->renderTime;
    case 1: return &gp->renderFieldTime;
    case 2: return &gp->systemLv0Time;
    case 3: return &gp->systemLv1Time;
    case 4: return &gp->systemLv2Time;
    default: return &gp->systemLv3Time;
    }
}

static PartyEntry* partyMember(int slot) {
    s32 id = slot == 0 ? marioGetPartyId() : marioGetExtraPartyId();
    return id >= 0 ? partyGetPtr(id) : NULL;
}

static void snapshot(void) {
    NpcWork* npcs = npcGetWorkPtr();
    int i;
    sPrev.valid = TRUE;
    memcpy(sPrev.map, gp->currentMapName, sizeof(sPrev.map));
    sPrev.inBattle = gp->inBattle;
    for (i = 0; i < 6; i++) {
        sPrev.clocks[i] = *renderClock(i);
    }
    for (i = 0; i < CAMERA_MAX; i++) {
        CameraEntry* c = camGetPtr((CameraId)i);
        MTXCopy(c->view, sPrev.cam[i].view);
        memcpy(sPrev.cam[i].projection, c->projection, sizeof(Mtx44));
        sPrev.cam[i].pos = c->cameraPos;
        sPrev.cam[i].at = c->cameraAt;
        sPrev.cam[i].fovY = c->fovY;
    }
    sPrev.mario = marioGetPtr()->position;
    for (i = 0; i < 2; i++) {
        sPrev.party[i] = partyMember(i);
        if (sPrev.party[i] != NULL) {
            sPrev.partyPos[i] = sPrev.party[i]->position;
        }
    }
    sPrev.npcs = npcs->entries;
    sPrev.npcCount = npcs->total < MAX_NPCS ? npcs->total : MAX_NPCS;
    for (i = 0; i < sPrev.npcCount; i++) {
        sPrev.npcLive[i] = (npcs->entries[i].flags & 1) != 0;
        sPrev.npcPos[i] = npcs->entries[i].position;
    }
    portInterpRegionsSnapshot();
}

static f32 lerpf(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

static f32 dist(const Vec* a, const Vec* b) {
    f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    return x * x + y * y + z * z;
}

/* b moved to its blend with a, unless it jumped. */
static void lerpPos(Vec* b, const Vec* a, f32 t, f32 jump) {
    if (dist(a, b) < jump * jump) {
        b->x = lerpf(a->x, b->x, t);
        b->y = lerpf(a->y, b->y, t);
        b->z = lerpf(a->z, b->z, t);
    }
}

/* $TTYD_NAN_CHECK (gx_compat_aurora.c): the blended state checked for NaN and
 * infinity before an in-between frame draws with it ("[nan] interp ..."). */
static void checkFloats(const char* what, int index, const f32* f, int n, f32 t) {
    int i;
    for (i = 0; i < n; i++) {
        if (f[i] - f[i] != 0.0f) {
            printf("[nan] interp %s %d [%d] = %g at t %.3f\n", what, index, i, f[i], t);
            fflush(stdout);
            return;
        }
    }
}

static void checkBlend(f32 t) {
    NpcWork* npcs = npcGetWorkPtr();
    int i;
    for (i = 0; i < CAMERA_MAX; i++) {
        CameraEntry* c = camGetPtr((CameraId)i);
        checkFloats("camera view", i, &c->view[0][0], 12, t);
        checkFloats("camera projection", i, &c->projection[0][0], 16, t);
        checkFloats("camera eye", i, &c->cameraPos.x, 3, t);
        checkFloats("camera target", i, &c->cameraAt.x, 3, t);
        checkFloats("camera fov", i, &c->fovY, 1, t);
    }
    checkFloats("mario", 0, &marioGetPtr()->position.x, 3, t);
    for (i = 0; i < 2; i++) {
        PartyEntry* p = partyMember(i);
        if (p != NULL) {
            checkFloats("partner", i, &p->position.x, 3, t);
        }
    }
    for (i = 0; i < sPrev.npcCount; i++) {
        if (npcs->entries[i].flags & 1) {
            checkFloats("npc", i, &npcs->entries[i].position.x, 3, t);
        }
    }
}

/* The live scene, drawn as camDraw does, minus the letterbox step and the
 * draw list's reset, between DEMOBeforeRender's and DEMODoneRender's state;
 * t of the way from the frame shown to the next. */
static void drawScene(f32 t) {
    GXRenderModeObj* rmode = DEMOGetRenderModeObj();
    s32 count = entry_n;
    int id, eye, eyes;
    memcpy(sSorted, pSortWork, count * sizeof(DispEntry*));
    sInBetween = TRUE;
    GXSetViewport(0.0f, 0.0f, (f32)rmode->fbWidth, (f32)rmode->efbHeight, 0.0f, 1.0f);
    GXInvalidateVtxCache();
    /* (not GXInvalidateTexAll, as DEMOBeforeRender: no texture memory changed since the frame drawn, and Aurora
     * makes it drop every object's texture (0027), so each in-between frame would hash all it draws again; the
     * draws that do change texture memory say so themselves again, shadowBegin's and extLoadTexture's) */
    /* the cutscene bars: camDraw queues them itself (its letterbox step), so
     * the list the logic left doesn't have them */
    portCamLetterBoxInBetween(t);
    dispSort();
    portViewBegin(); /* as camDraw */
    portP2WindowCapture(); /* as camDraw: Player 2 in their own window */
    portSplitScreenFrameBegin(); /* as camDraw (split_aurora.c) */
    eyes = portStereoEyes(); /* Graphics > Stereoscopic 3D: the cameras once an eye (stereo_aurora.c) */
    for (eye = 0; eye < eyes; eye++) {
    portStereoEyeBegin(eye, eyes);
    for (id = 0; id < CAMERA_MAX; id++) {
        CameraEntry* camera = camGetPtr((CameraId)id);
        if (id == CAMERA_2D) {
            portSplitScreenSecondView(); /* as camDraw: split screen's second view */
            portScenePasses(); /* as camDraw (dispdrv.h) */
            portDispDrawAfterPost(); /* as camDraw */
            portSplitScreenDivider(); /* as camDraw */
        }
        if (camera->flags & 1 ||(id == CAMERA_2D && portPhotoHideHud())) { /* (photo mode: no HUD) */
            continue;
        }
        camSetCurNo((CameraId)id);
        GXSetViewport(camera->viewport[0], camera->viewport[1], camera->viewport[2], camera->viewport[3],
                      camera->viewport[4], camera->viewport[5]);
        GXSetScissor(camera->scissor[0], camera->scissor[1], camera->scissor[2], camera->scissor[3]);
        if (camera->flags & 0x40 && camera->projType == GX_PERSPECTIVE) {
            portCamEvalNearFar(camera);
            MTXPerspective(camera->projection, camera->fovY, camera->aspect, camera->near, camera->far);
        }
        portWidescreenCamera((CameraId)id); /* as camDraw */
        portStereoCamera(id);
        portSplitScreenCamera(id);
        GXSetProjection(camera->projection, camera->projType);
        dispDraw((CameraId)id);
        sysDummyDraw(camera->view);
    }
    portUiShadePass(); /* as camDraw: Skip any scene's shade, the ring over it */
    portStereoEyeEnd(eye, eyes);
    }
    portSplitScreenFrameEnd();
    portViewEnd();
    portWidescreenCameraDone();
    portCamLetterBoxInBetweenDone();
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetAlphaUpdate(GX_TRUE);
    sInBetween = FALSE;
    /* the list as the game left it: its own frame sorts it (qqsort is not
     * stable) and draws it, as without these frames */
    entry_n = count;
    memcpy(pSortWork, sSorted, count * sizeof(DispEntry*));
}

/* What every frame drawn outside the game's own keeps as it was: the random numbers, the frame-temporary
 * heap (a scratch arena), the poses, what draw code kept (portInterpKeep). */
static u32 sPureSeed;

static void pureBegin(void) {
    sPureSeed = portRandState(); /* text shakes its glyphs with irand while drawing */
    sScratchUsed = 0;
    sScratchCount = 0;
    sHoldPass++; /* (held regions put in again: stereo's second eye after a rewind) */
    animPoseInterpBegin();
    portInterpAuditBegin();
}

/* Aurora's FIFO thread behind the game (#118). Aurora processes the GX commands on a thread of its own and reads
 * what an indexed draw uses (vertex arrays: the posed models' vertices; matrix arrays, textures, display lists) from
 * game memory when it gets to that draw, not when the draw is sent. The game's own frame waits for it before its
 * logic writes that memory again (DEMODoneRender's GXDrawDone); a frame drawn outside it (an in-between frame, a
 * second eye, split screen's second view) puts back what it changed (pureEnd: the poses' vertex buffers, then the
 * effects', items' and others' blended regions) right after its last draw is sent, so the thread could still be
 * drawing from them: a draw read the frame shown's vertices instead, or, for a pose made since (the footsteps'
 * wheat and petal puffs, a new one every few frames, first posed by the in-between frame), the vertex buffers as
 * allocated, whatever the heap held, the puff's triangles jutting about for that frame. So it waits too.
 * $TTYD_INTERP_FIFO_SYNC=0 (tests): it doesn't (the bug). $TTYD_INTERP_FIFO_CHECK=1 (tests): each frame put back
 * checked: whether the thread still drew after the putting back began (AuroraProcessorBusyNs moved on), and how
 * many pose buffers it changed back and how many poses it posed first (a new puff's); "[interp-fifo] ..." every
 * 240 such frames and on the first late one. */
extern BOOL gAnimPoseInterpCount; /* animdrv.c */
extern u32 gAnimPoseInterpChanged;
extern u32 gAnimPoseInterpFresh;
static int sFifoSync = -1, sFifoCheck;
static u64 sFifoBusy;
static u32 sFifoFrames, sFifoLate, sFifoLateChanged, sFifoChanged, sFifoFresh, sFifoLateFresh;
static u64 sFifoLateMaxNs;

static void fifoSettle(void) {
    if (sFifoSync < 0) {
        const char* v = getenv("TTYD_INTERP_FIFO_SYNC");
        const char* c = getenv("TTYD_INTERP_FIFO_CHECK");
        sFifoSync = !(v != NULL && strcmp(v, "0") == 0);
        sFifoCheck = c != NULL && c[0] != 0 && c[0] != '0';
        gAnimPoseInterpCount = sFifoCheck;
        if (sFifoCheck) {
            printf("[interp-fifo] check on, %s\n", sFifoSync ? "waiting for Aurora" : "not waiting ($TTYD_INTERP_FIFO_SYNC=0)");
            fflush(stdout);
        }
    }
    if (sFifoSync) {
        AuroraGXSync(); /* every draw sent processed: nothing reads what is put back now */
    }
    if (sFifoCheck) {
        sFifoBusy = AuroraProcessorBusyNs();
    }
}

/* after everything is put back (the regions too) */
static void fifoCheck(void) {
    u64 late;
    if (!sFifoCheck) {
        return;
    }
    AuroraGXSync();
    late = AuroraProcessorBusyNs() - sFifoBusy;
    sFifoFrames++;
    sFifoChanged += gAnimPoseInterpChanged;
    sFifoFresh += gAnimPoseInterpFresh;
    if (late > 0) {
        sFifoLate++;
        sFifoLateChanged += gAnimPoseInterpChanged;
        sFifoLateFresh += gAnimPoseInterpFresh;
        if (late > sFifoLateMaxNs) {
            sFifoLateMaxNs = late;
        }
    }
    if (sFifoFrames % 240 == 0 || (late > 0 && sFifoLate == 1)) {
        printf("[interp-fifo] %u frames put back (%u pose buffers, %u new poses): %u with Aurora still drawing "
               "(%u pose buffers, %u new poses, longest %.0f us)%s\n",
               sFifoFrames, sFifoChanged, sFifoFresh, sFifoLate, sFifoLateChanged, sFifoLateFresh,
               (double)sFifoLateMaxNs / 1000.0, sFifoLate > 0 ? " FAIL" : "");
        fflush(stdout);
    }
}

static void pureEnd(void) {
    const BOOL commit = sCommit;
    portInterpAuditEnd();
    fifoSettle(); /* (before anything is put back) */
    animPoseInterpEnd(); /* the poses as the game left them */
    if (!commit) {
        portRandSetState(sPureSeed); /* (standing in for a draw: its random numbers taken, as the draw's) */
    }
    if (commit) {
        keptMergeTake();
    }
    restoreKept(commit); /* what draw code kept (portInterpKeep) */
    if (commit) {
        keptMergePut();
        sCommit = FALSE; /* (once: stereo's second eye, after a rewind, puts back) */
        portBatteryCommit(0);
    }
    portInterpAuditSettle(); /* what is still changed (before the blend is undone: the state the draw found) */
}

/* Stereoscopic 3D (stereo_aurora.c): the game's frame drawn once more first, for the other eye, as an in-between
 * frame is (nothing it changes stays changed), but with the per-draw counters stepped as the game's own draw is
 * about to step them (and put back after), so both eyes show the same moment. The lockstep clock too: it moves a
 * little with every read (os_time_aurora.c), and draw code reads it (the in-between frames' own is put back in
 * vi_aurora.c). */
static s64 sPureClock;

void portInterpPureBegin(void) {
    sInBetween = TRUE;
    sStepsKept = TRUE;
    sPureClock = portFastClockGet();
    pureBegin();
}

void portInterpPureEnd(void) {
    pureEnd();
    fifoCheck();
    portFastClockSet(sPureClock);
    sStepsKept = FALSE;
    sInBetween = FALSE;
}

/* Split screen's second view (split_aurora.c): the game's frame drawn once more after its own draw, as an
 * in-between frame is (nothing it changes stays changed, the per-draw counters not stepped again: both views
 * show the same moment); ended by portInterpPureEnd. */
void portInterpPureBeginAfter(void) {
    sInBetween = TRUE;
    sStepsKept = FALSE;
    sPureClock = portFastClockGet();
    pureBegin();
}

/* Between the two eyes of an in-between frame: what the first changed put back, for the second. */
void portInterpPureRewind(void) {
    pureEnd();
    fifoCheck();
    pureBegin();
}

/* Other draws that make textures once (portInterpOneShotDraw: the Punies' puniMakeTexture, from a REL) */
static void* sOneShot[4];

void portInterpOneShotDraw(void* callback) {
    int i;
    for (i = 0; i < 4 && sOneShot[i] != NULL && sOneShot[i] != callback; i++) {
    }
    if (i < 4) {
        sOneShot[i] = callback;
    }
}

static BOOL oneShot(DispCallback cb) {
    int i;
    for (i = 0; i < 4 && sOneShot[i] != NULL; i++) {
        if ((void*)cb == sOneShot[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

/* The draw list can be drawn more than once (extdrv's and the Punies' textures are made by the first draw that has
 * them: a second made them again, allocating twice). */
int portInterpListRedrawable(void) {
    s32 i;
    for (i = 0; i < entry_n; i++) {
        if (pSortWork[i]->callback == portExtMakeTexture || oneShot(pSortWork[i]->callback)) {
            return FALSE;
        }
    }
    return TRUE;
}

int portInterpReady(void) {
    /* the game drew its scene this frame, on the map and side it drew last */
    if (!sSceneDrawn || !sPrev.valid || gp == NULL || gp->inBattle != sPrev.inBattle ||
        memcmp(gp->currentMapName, sPrev.map, sizeof(sPrev.map)) != 0) {
        return FALSE;
    }
    /* extdrv's textures are made (smartAlloc'd) by the next draw, once, and
     * the draws after it use them: that frame is the game's own */
    return portInterpListRedrawable();
}

int portInterpDraw(float t) {
    static CameraEntry sCams[CAMERA_MAX];
    static Vec sNpcPos[MAX_NPCS];
    NpcWork* npcs;
    OSTime clocks[6];
    Vec mario, partyPos[2];
    CameraId curCam;
    int i;
    if (!portInterpReady()) {
        return FALSE; /* nothing drawn this frame, or a map or battle change */
    }
    npcs = npcGetWorkPtr();
    if (npcs->entries != sPrev.npcs || npcs->total < sPrev.npcCount) {
        sPrev.npcCount = 0; /* the NPCs were set up again */
    }
    curCam = camGetCurNo();
    /* keep the live state */
    for (i = 0; i < 6; i++) {
        clocks[i] = *renderClock(i);
    }
    for (i = 0; i < CAMERA_MAX; i++) {
        sCams[i] = *camGetPtr((CameraId)i);
    }
    mario = marioGetPtr()->position;
    for (i = 0; i < 2; i++) {
        PartyEntry* p = partyMember(i);
        partyPos[i] = p != NULL ? p->position : (Vec){0.0f, 0.0f, 0.0f};
    }
    for (i = 0; i < sPrev.npcCount; i++) {
        sNpcPos[i] = npcs->entries[i].position;
    }

    /* blend toward the previous frame */
    for (i = 0; i < 6; i++) {
        *renderClock(i) = sPrev.clocks[i] + (OSTime)((f64)(clocks[i] - sPrev.clocks[i]) * t);
    }
    for (i = 0; i < CAMERA_MAX; i++) {
        CameraEntry* c = camGetPtr((CameraId)i);
        int r, k;
        if (dist(&sPrev.cam[i].pos, &c->cameraPos) >= CAM_JUMP * CAM_JUMP) {
            continue; /* a cut */
        }
        for (r = 0; r < 3; r++) {
            for (k = 0; k < 4; k++) {
                c->view[r][k] = lerpf(sPrev.cam[i].view[r][k], c->view[r][k], t);
            }
        }
        for (r = 0; r < 4; r++) {
            for (k = 0; k < 4; k++) {
                c->projection[r][k] = lerpf(sPrev.cam[i].projection[r][k], c->projection[r][k], t);
            }
        }
        lerpPos(&c->cameraPos, &sPrev.cam[i].pos, t, CAM_JUMP);
        lerpPos(&c->cameraAt, &sPrev.cam[i].at, t, CAM_JUMP);
        c->fovY = lerpf(sPrev.cam[i].fovY, c->fovY, t);
    }
    lerpPos(&marioGetPtr()->position, &sPrev.mario, t, BODY_JUMP);
    for (i = 0; i < 2; i++) {
        PartyEntry* p = partyMember(i);
        if (p != NULL && p == sPrev.party[i]) {
            lerpPos(&p->position, &sPrev.partyPos[i], t, BODY_JUMP);
        }
    }
    for (i = 0; i < sPrev.npcCount; i++) {
        if ((npcs->entries[i].flags & 1) && sPrev.npcLive[i]) {
            lerpPos(&npcs->entries[i].position, &sPrev.npcPos[i], t, BODY_JUMP);
        }
    }

    portInterpRegionsBlend(t); /* step 3: effects, items, map objects, battle units, HUD slides and fades */
    if (portNanCheckOn) {
        checkBlend(t);
    }

    sCommit = sCommitNext;
    sCommitNext = FALSE;
    if (sCommit) {
        portBatteryCommit(1);
    }
    pureBegin();
    sHoldApplying = TRUE; /* (timed play as the frame shown: portInterpHold) */
    sBetweenDrew = TRUE;
    drawScene(t);
    sHoldApplying = FALSE;
    pureEnd();
    portInterpRegionsRestore();
    fifoCheck();

    /* and back */
    for (i = 0; i < 6; i++) {
        *renderClock(i) = clocks[i];
    }
    for (i = 0; i < CAMERA_MAX; i++) {
        *camGetPtr((CameraId)i) = sCams[i];
    }
    camSetCurNo(curCam);
    marioGetPtr()->position = mario;
    for (i = 0; i < 2; i++) {
        PartyEntry* p = partyMember(i);
        if (p != NULL) {
            p->position = partyPos[i];
        }
    }
    for (i = 0; i < sPrev.npcCount; i++) {
        npcs->entries[i].position = sNpcPos[i];
    }
    return TRUE;
}

/* Frame advance (vi_aurora.c): the frame just computed drawn again, as it is,
 * while the game is held. FALSE when there is no scene to draw (a map change). */
int portInterpRedraw(void) {
    const BOOL drawn = sSceneDrawn;
    int ok;
    if (gp == NULL || (!drawn && !sPrev.valid) || seqGetSeq() == SEQ_MAP_CHANGE) {
        return FALSE;
    }
    snapshot(); /* from this frame to itself */
    sSceneDrawn = TRUE;
    ok = portInterpDraw(1.f);
    sSceneDrawn = drawn;
    return ok;
}

/* Save states: the scene changed under it, nothing to blend from. */
void portInterpInvalidate(void) {
    portInterpReplayForget(); /* (the replay path's recordings too: interp_replay_aurora.c) */
    sPrev.valid = FALSE;
    sSceneDrawn = FALSE;
    sHoldGen++;
    portInterpRegionsForget();
}

void portInterpFrameDone(void) {
    sCommitNext = FALSE;
    sHoldGen++; /* (the regions held were the frame shown's: the next game frame's draw copies them anew) */
    holdsAhead(sHoldGen - 1);
    if (sSceneDrawn) { /* the game is running (its cameras exist) */
        snapshot();
    } else {
        sPrev.valid = FALSE;
    }
    sSceneDrawn = FALSE;
}
