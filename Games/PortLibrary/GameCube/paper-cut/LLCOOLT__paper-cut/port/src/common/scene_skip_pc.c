/* Skip any scene, and fly through text (port/include/port/scene_skip.h).
 *
 * A scene, here: the field (SEQ_GAME, a file loaded) with Mario held by an
 * event (marioChkKey off), and nothing on the screen that waits for the
 * player's choice: no choice window (msgdrv.c portMsgChoiceOpen), no name
 * entry, no pause menu, and no script or minigame that read the pad in the
 * last half second (portSceneSkipListening: evt_key_get_*, the winMgr lists,
 * the unit windows, the shop's prize list, the Trouble Center's board, the
 * rankings, the slots, Peach's dance). The Pianta Parlor's game rooms (yuu_)
 * never count.
 *
 * START pressed in a scene and held for HOLD_FRAMES fills the ring; full, the
 * skip runs. With the setting at Automatic (skip_any_scene 2), no button: a
 * scene skips itself once it has been one for AUTO_AFTER frames running (the same frame every time,
 * from the game's own state alone, so a speedrun or a tool-assisted run plays
 * it the same each time); B stopping it leaves that scene alone until it ends.
 * The skip itself is the hold's: the player's own input is held back (the skip's presses only),
 * each waiting message gets A (a page turned, a printing one printed at once),
 * the few "press A" waits outside messages press on (portSceneSkipAdvance:
 * the item and coin boxes, the mail notice, the opening's logo), and the
 * Aurora side runs the frames at SKIP_SPEED, undrawn but one in DRAW_EVERY,
 * silent (a frame with a draw pass the frame before hadn't is drawn all the
 * same: a pass made once, as the X-Naut crowd's sprite textures, would
 * otherwise never be made: battery_aurora.c newDrawPass), under a black shade with the ring over it (faded in over
 * SHADE_IN_FRAMES at the scene's own speed before the fast part, out over SHADE_OUT_FRAMES after the skip: ui_kit_pc.c
 * portUiShadePass). It ends when Mario has control again (a few frames running; after a
 * map change, a moment more), and stops early, back to normal, at a choice, a
 * list, a name entry, a battle (which starts as ever), a script that reads
 * the pad, or after CAP_FRAMES. START stays held back until it is let go (so
 * the pause menu doesn't open as control comes back).
 *
 * B pressed during a skip (a fresh press on any of the four pads, read before
 * the hold-back: a controller's B, the keyboard's key for it, the on-screen B)
 * stops it the same way, the scene playing on as ever from there; that B is
 * held back from the game until it is let go (it doesn't also cancel or close
 * anything, nor start Fly through text). Online and in replays no skip runs,
 * so there is nothing to stop.
 *
 * B held in a conversation (text_hold_skip): after a moment, B pressed for the
 * player every other frame while a message is up, up to a choice. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port/achievements.h"
#include "port/menu_tap.h" /* (portWinLectureOn: the badge lesson is no scene) */
#include "port/scene_skip.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/replay.h"
#include "port/practice.h"
#include "port/tips.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <dolphin/pad.h>
#ifdef TTYD_BACKEND_AURORA
#include "port/platform.h" /* (portInputApplyPresses, portInputVirtualAt: the held pause's pads) */
#endif

#define HOLD_FRAMES 45      /* START held this long fills the ring (3/4 s) */
#define SKIP_SPEED 6400     /* the game's clock while skipping, % (Aurora) */
#define DRAW_EVERY 16       /* while skipping, one frame in this many is drawn (the ring keeps turning) */
#define SHADE_IN_FRAMES 8   /* a skip's shade: black over the picture in this many frames, before the fast part */
#define SHADE_OUT_FRAMES 15 /* and gone again in this many once the skip ends */
#define LISTEN_FRAMES 30    /* a pad read this recent: the scene listens to the player */
#define KEY_BACK_FRAMES 3   /* Mario in control this many frames running: the scene is over */
#define MAP_GRACE_FRAMES 30 /* after a map change, control may come and go while the next map starts */
#define CAP_FRAMES (60 * 60 * 5) /* the longest skip: five minutes of the scene's frames */
#define HINT_AFTER 40       /* the first skippable scene (once per install): its ring hint after this long */
#define AUTO_AFTER 10       /* Automatic: a scene this many frames running skips itself (not a map's first frame or two
                             * of Mario held, which ends at once: a game-frame count, the same every run) */
#define HINT_FRAMES 300    /* and for this long, or until the scene ends or START is held */

int portMsgWaiting(int* sel, int* numSel, const char** tag); /* msgdrv.c */
int portMsgChoiceOpen(void);                                  /* msgdrv.c */
int portNameEntryOpen(void);                                  /* nameent.c */

static u32 sFrame;          /* makeKey's frames */
static u32 sListenFrame;    /* the frame of the last pad read by a script or minigame (0 none) */
static int sHold;           /* frames START held in a scene (0: not holding) */
static int sStartLatch;     /* START held back until it is let go */
static int sSkipping;       /* a skip under way */
static int sSkipFrames;     /* its frames so far */
static int sKeyBack;        /* frames running Mario has had control */
static int sGrace;          /* frames of a new map's start to wait out */
static int sTextHold;       /* frames B held in a conversation */
static int sFlyTold;        /* this hold's "[sceneskip] flying through text" said */
static int sSceneFor;       /* frames this scene has been skippable, nothing held */
static int sHint;           /* frames the first-time hint has been up (0 none) */
static u32 sBDown;          /* the pads (bit i: pad i) with B down last frame, as read before the hold-back */
static int sBLatch;         /* B held back from the game until every pad lets it go (it stopped a skip) */

static float sShade;        /* the skip's shade over the picture, 0..1 (portSceneSkipShade) */
static int sAutoBlock;      /* Automatic: B stopped this scene's skip, so it isn't skipped again until it ends */
static int sAutoFor;        /* Automatic: frames running this has been a scene (AUTO_AFTER: it skips) */

static int settingMax(const char* key, int max, int** cache) {
    if (*cache == NULL) {
        *cache = portSettingsDeclare(key, 0, 0, max);
    }
    return *cache != NULL ? **cache : 0;
}

static int setting(const char* key, int** cache) {
    return settingMax(key, 1, cache) != 0;
}

/* skip_any_scene: 0 off, 1 Hold Start (the switch's on before 0.6.0: the same), 2 Automatic */
static int skipMode(void) {
    static int* sOn;
    return settingMax("skip_any_scene", 2, &sOn);
}

static int skipOn(void) {
    return skipMode() != 0;
}

int portSceneSkipAuto(void) {
    return skipMode() == 2;
}

static int textOn(void) {
    static int* sOn;
    return setting("text_hold_skip", &sOn);
}

/* never online (each player's game would be at a different place), nor in a replay (its frames are the
 * recording's) */
static int allowed(void) {
    return gp != NULL && !portStateSyncOn() && !portReplayActive();
}

static int listening(u32 frames) {
    return sListenFrame != 0 && sFrame - sListenFrame <= frames;
}

static int partyRoom(void) {
    return strncmp(gp->currentMapName, "yuu_", 4) == 0; /* the Pianta Parlor's games */
}

/* nothing on the screen waits for the player's say. Frankly's badge lesson is no scene either: its Start menu
 * (winCheck says no menu while it runs) waits for A, Right and Start (port/include/port/menu_tap.h); taken for a
 * scene, its last step's Start went to the skip's ring and was held back from the game, so the lesson never
 * closed (the badges menu's softlock, 0.6.0: Skip any scene on Hold Start by default; Automatic skipped it, the
 * player's keys held back) */
static int nothingAsked(u32 listenFrames) {
    return !portMsgChoiceOpen() && !portNameEntryOpen() && !winCheck() && !portWinLectureOn() &&
           !listening(listenFrames);
}

/* a scene, whatever the settings (Pause during scenes holds one as Skip any scene skips one) */
static int sceneHere(void) {
    return allowed() && seqGetSeq() == SEQ_GAME && pouchGetPtr() != NULL && !marioChkKey() && !partyRoom() &&
           nothingAsked(LISTEN_FRAMES);
}

static int sceneNow(void) {
    return skipOn() && sceneHere();
}

void portSceneSkipListening(void) {
    sListenFrame = sFrame != 0 ? sFrame : 1;
}

int portSceneSkipHeardPad(unsigned frames) {
    return listening(frames);
}

int portSceneSkipAdvance(void) {
    return sSkipping && (sSkipFrames & 1);
}

/* The fast part waits for the shade to be whole: the frames it shows (one in DRAW_EVERY, and those with a new draw
 * pass) are pictures far apart, message windows and faces popping in and out between them, and a screen capture
 * (Discord's, OBS's), which takes every frame shown, showed the picture flashing (playtest1). Under the shade
 * nothing of them shows, nor the black frame a change of present mode can show (vsync off for the fast part:
 * speed_aurora.c). */
static int fastPart(void) {
    return sSkipping && sShade >= 1.0f;
}

int portSceneSkipSpeedPct(void) {
    return fastPart() ? SKIP_SPEED : 100;
}

int portSceneSkipUndrawn(void) {
    return fastPart() && sFrame % DRAW_EVERY != 0;
}

float portSceneSkipShade(void) {
    return sShade;
}

/* once a frame: the shade toward black while a skip runs, back to clear after it (game frames: the same every run) */
static void shadeStep(void) {
    if (sSkipping) {
        sShade = sShade + 1.0f / SHADE_IN_FRAMES >= 1.0f ? 1.0f : sShade + 1.0f / SHADE_IN_FRAMES;
    } else {
        sShade = sShade - 1.0f / SHADE_OUT_FRAMES <= 0.0f ? 0.0f : sShade - 1.0f / SHADE_OUT_FRAMES;
    }
}

int portSceneSkipMuted(void) {
    return sSkipping;
}

int portSceneSkipRing(float* fill) {
    if (sHint > 0 && !sSkipping && sHold == 0) {
        *fill = (float)sHint; /* (the hint's frames so far: its fade) */
        return 3;
    }
    if (sSkipping) {
        *fill = 1.0f;
        return 2;
    }
    if (sHold > 0) {
        *fill = (float)sHold / (float)HOLD_FRAMES;
        return 1;
    }
    *fill = 0.0f;
    return 0;
}

static void stopSkip(const char* why) {
    printf("[sceneskip] %s after %d frames (map '%s', Mario %s)\n", why, sSkipFrames, gp->currentMapName,
           marioChkKey() ? "in control" : "held");
    fflush(stdout);
    sSkipping = 0;
    sSkipFrames = 0;
    sStartLatch = 1; /* (START still down: the pause menu waits for it to be let go) */
}

/* the reason to stop the skip under way now, or NULL to go on */
static const char* stopReason(void) {
    const s32 seq = (s32)seqGetSeq();
    if (!skipOn() || !allowed()) {
        return "stopped: off here";
    }
    if (seq == SEQ_MAP_CHANGE) {
        sGrace = MAP_GRACE_FRAMES;
        return NULL;
    }
    if (seq != SEQ_GAME || pouchGetPtr() == NULL) {
        return seq == SEQ_BATTLE ? "stopped: a battle" : "stopped: left the field";
    }
    if (portMsgChoiceOpen()) {
        return "stopped: a choice";
    }
    if (portNameEntryOpen()) {
        return "stopped: a name entry";
    }
    if (winCheck() || portWinLectureOn()) {
        return "stopped: a menu";
    }
    if (listening(1) || partyRoom()) {
        return "stopped: the scene listens to the player";
    }
    if (marioChkKey()) {
        if (sGrace > 0) {
            sGrace--;
        } else if (++sKeyBack >= KEY_BACK_FRAMES) {
            return "done: control back";
        }
    } else {
        sKeyBack = 0;
    }
    if (sSkipFrames >= CAP_FRAMES) {
        return "stopped: too long";
    }
    return NULL;
}

/* the player's own input this frame held back (the skip's presses alone) */
static void quietPad(void) {
    gp->button[0] = 0;
    gp->buttonNew[0] = 0;
    gp->buttonRepeat[0] = 0;
    gp->dirs[0] = 0;
    gp->dirsNew[0] = 0;
    gp->dirsRepeat[0] = 0;
    gp->stickX[0] = 0;
    gp->stickY[0] = 0;
    gp->substickX[0] = 0;
    gp->substickY[0] = 0;
    gp->triggerLeft[0] = 0;
    gp->triggerRight[0] = 0;
}

static void skipStep(void) {
    int sel = 0, num = 0, kind;
    const char* tag = NULL;
    const char* why = stopReason();
    if (why != NULL) {
        if (strcmp(why, "stopped: too long") == 0) {
            sAutoBlock = 1; /* (Automatic: a scene that outlasts the cap isn't skipped again and again) */
        }
        stopSkip(why);
        return;
    }
    sSkipFrames++;
    quietPad();
    kind = portMsgWaiting(&sel, &num, &tag);
    if ((kind == 1 || kind == 3) && (sSkipFrames & 1)) {
        /* a page waiting turns; one printing prints at once (A on a message, as a player's) */
        gp->button[0] |= PAD_BUTTON_A;
        gp->buttonNew[0] |= PAD_BUTTON_A;
    }
}

/* the first scene that can be skipped while the setting is on, once per install (port/include/port/tips.h):
 * the ring's hint, "Hold {START} to skip", a few seconds */
static void hintStep(int scene) {
    if (!scene || sHold > 0 || sSkipping) {
        sSceneFor = 0;
        sHint = 0;
        return;
    }
    if (sHint > 0) {
        sHint = sHint >= HINT_FRAMES ? 0 : sHint + 1;
        return;
    }
    if (++sSceneFor == HINT_AFTER && !portTipSeen(PORT_TIP_SCENE_SKIP) && portTipsAllowed() &&
        portTipOffer(PORT_TIP_SCENE_SKIP)) {
        sHint = 1;
    }
}

static void startSkip(void) {
    sHold = 0;
    sSkipping = 1;
    sSkipFrames = 0;
    sKeyBack = 0;
    sGrace = 0;
    printf("[sceneskip] skipping from map '%s'%s\n", gp->currentMapName, portSceneSkipAuto() ? " (automatic)" : "");
    fflush(stdout);
    portAchievementCounterAdd("scene_skips", 1); /* (port/include/port/achievements.h) */
}

static void holdStep(u32 held, u32 trg) {
    const int scene = sceneNow();
    if (!scene) {
        sAutoBlock = 0; /* (the scene B kept is over: the next one skips itself again) */
    }
    if (portSceneSkipAuto()) {
        /* no button and no hint: the frame a scene becomes one (sceneNow, the hold's own guard: never a choice,
         * a list, a name entry, a minigame or a script reading the pad, never online or in a replay) it skips,
         * unless B stopped its skip */
        sHold = 0;
        sSceneFor = 0;
        sHint = 0;
        sAutoFor = scene ? sAutoFor + 1 : 0;
        if (sAutoFor >= AUTO_AFTER && !sAutoBlock) {
            sAutoFor = 0;
            startSkip();
        }
        return;
    }
    hintStep(scene);
    if (!scene) {
        sHold = 0;
        return;
    }
    if (sHold == 0) {
        if (trg & PAD_BUTTON_START) {
            sHold = 1; /* (a fresh press: START already down as a scene began doesn't count) */
            sStartLatch = 1;
        }
        return;
    }
    if (!(held & PAD_BUTTON_START)) {
        sHold = 0;
        return;
    }
    if (++sHold >= HOLD_FRAMES) {
        startSkip();
    }
}

static void textStep(u32 held) {
    int sel = 0, num = 0, kind;
    const char* tag = NULL;
    if (!textOn() || !allowed() || sSkipping || seqGetSeq() != SEQ_GAME || !(held & PAD_BUTTON_B) ||
        marioChkKey() || portMsgChoiceOpen()) {
        sTextHold = 0;
        sFlyTold = 0;
        return;
    }
    /* a moment first, so a tap of B is the original's; then a press every other frame while a message is up
     * (between two, B still held, it goes on at the next at once) */
    sTextHold++;
    kind = portMsgWaiting(&sel, &num, &tag);
    if ((kind == 1 || kind == 3) && sTextHold > 12 && (sTextHold & 1)) {
        if (!sFlyTold) {
            sFlyTold = 1;
            printf("[sceneskip] flying through text (B held, map '%s')\n", gp->currentMapName);
            fflush(stdout);
        }
        gp->buttonNew[0] |= PAD_BUTTON_B;
    }
}

/* the pads with B down now, and those whose B went down this frame (from the pads as read, not
 * gp->buttonNew: during a skip the hold-back zeroes port 0 each frame, so a held B would look new) */
static u32 readB(u32* fresh) {
    u32 down = 0;
    int i;
    for (i = 0; i < 4; i++) {
        if (gp->button[i] & PAD_BUTTON_B) {
            down |= 1u << i;
        }
    }
    *fresh = down & ~sBDown;
    sBDown = down;
    return down;
}

/* B kept from the game on every pad until it is let go */
static void bLatchStep(u32 down) {
    int i;
    if (!sBLatch) {
        return;
    }
    if (down == 0) {
        sBLatch = 0;
        return;
    }
    for (i = 0; i < 4; i++) {
        gp->button[i] &= ~PAD_BUTTON_B;
        gp->buttonNew[i] &= ~PAD_BUTTON_B;
        gp->buttonRepeat[i] &= ~PAD_BUTTON_B;
    }
}

/* --- Pause during scenes ("scene_pause") ---
 *
 * START pressed and let go in a scene (sceneHere: never online, in a replay, at a choice, a list or a script
 * reading the pad) holds the game after this frame, as the message log does (frame advance's hold: the game
 * clock and the sound stopped with it, so the scene's music waits too). With Skip any scene on Hold Start, a
 * START let go before the ring is full pauses and one held on skips; with it on Automatic the scene skips
 * itself, so there is little to hold. While held, START on any controller or the keyboard (its key for the
 * game's START, the on-screen START), or a click or a tap (scene_pause.cpp), lets it go on, the START held
 * back from the game until it is let go. */

static int sPauseHold;  /* frames START has been down in a scene, for the pause (0: not down) */
static int sPaused;     /* the scene held */
static int sPauseWas;   /* portFrameAdvanceHeld() before the hold (given back) */
static int sPauseFrames; /* the hold's redraws */

static int pauseOn(void) {
    static int* sOn;
    return setting("scene_pause", &sOn);
}

int portScenePaused(void) {
    return sPaused;
}

static void pauseStart(void) {
    sPaused = 1;
    sPauseFrames = 0;
    sPauseWas = portFrameAdvanceHeld();
    portFrameAdvanceHold(PORT_FRAME_HOLD_FEATURE);
    printf("[scenepause] held on map '%s'\n", gp->currentMapName);
    fflush(stdout);
}

void portScenePauseEnd(const char* why) {
    if (!sPaused) {
        return;
    }
    sPaused = 0;
    portFrameAdvanceHold(sPauseWas);
    sStartLatch = 1; /* (a START still down: the game doesn't see it, nor opens its menu, until it is let go) */
    printf("[scenepause] goes on (%s, %d redraws held)\n", why, sPauseFrames);
    fflush(stdout);
}

static void pauseStep(u32 held, u32 trg) {
    if (!pauseOn() || sSkipping || sPaused || !sceneHere()) {
        sPauseHold = 0;
        return;
    }
    if (sPauseHold == 0) {
        if (trg & PAD_BUTTON_START) {
            sPauseHold = 1; /* (a fresh press: START already down as a scene began doesn't count) */
            sStartLatch = 1;
        }
        return;
    }
    if (held & PAD_BUTTON_START) {
        sPauseHold++;
        return;
    }
    sPauseHold = 0;
    pauseStart(); /* (let go before a skip began: a skip under way never gets here) */
}

/* each redraw while held (scene_pause.cpp's overlay): a START pressed and let go on any controller there (or
 * the keyboard's, the on-screen one, a test's scripted one) lets the scene go on; $TTYD_SCENE_PAUSE_TEST=<n>
 * (tests): the picture "scene_paused" at n / 2 redraws and the scene let go at n */
void portScenePauseHeldFrame(void) {
#ifdef TTYD_BACKEND_AURORA
    static u16 sLast[PAD_MAX_CONTROLLERS];
    static int sDown = -1;
    PADStatus st[PAD_MAX_CONTROLLERS];
    const char* test;
    int p;
    if (!sPaused) {
        return;
    }
    if (sPauseFrames++ == 0) {
        memset(sLast, 0xFF, sizeof(sLast)); /* (a START down as it began: let go first) */
        sDown = -1;
        return; /* (the frame it began on is still the game's own: its pads are read from the next, held) */
    }
    test = getenv("TTYD_SCENE_PAUSE_TEST");
    if (test != NULL && atoi(test) > 0) {
        if (sPauseFrames == atoi(test) / 2) {
            portShotRequest("scene_paused");
        } else if (sPauseFrames >= atoi(test)) {
            portScenePauseEnd("test");
            return;
        }
    }
    PADRead(st);
    portInputApplyPresses(st);
    for (p = 0; p < PAD_MAX_CONTROLLERS; p++) {
        const u16 now = st[p].err == PAD_ERR_NONE || p == 0 || portInputVirtualAt(p) ? st[p].button : 0;
        if (sDown < 0 && (now & PAD_BUTTON_START) && !(sLast[p] & PAD_BUTTON_START)) {
            sDown = p;
        }
        sLast[p] = now;
    }
    if (sDown >= 0 && !(sLast[sDown] & PAD_BUTTON_START)) {
        sDown = -1;
        portScenePauseEnd("START");
    }
#endif
}

void portSceneSkipFrame(void) {
    u32 held, trg, bDown, bFresh;
    sFrame++;
    if (gp == NULL) {
        return;
    }
    held = gp->button[0];
    trg = gp->buttonNew[0];
    bDown = readB(&bFresh);
    if (sSkipping && bFresh != 0) {
        stopSkip("stopped by B"); /* (the player's way out: the scene plays on from here) */
        sBLatch = 1;
        sAutoBlock = 1; /* (Automatic: not skipped again until this scene is over) */
        printf("[sceneskip] back to normal: speed %d%%, %s, sound %s\n", portSceneSkipSpeedPct(),
               portSceneSkipUndrawn() ? "frames undrawn" : "every frame drawn", portSceneSkipMuted() ? "off" : "on");
        fflush(stdout);
    } else if (sSkipping) {
        skipStep();
    } else {
        holdStep(held, trg);
    }
    pauseStep(held, trg);
    bLatchStep(bDown);
    if (sStartLatch) {
        if (!(held & PAD_BUTTON_START)) {
            sStartLatch = 0;
        } else {
            gp->button[0] &= ~PAD_BUTTON_START;
            gp->buttonNew[0] &= ~PAD_BUTTON_START;
            gp->buttonRepeat[0] &= ~PAD_BUTTON_START;
        }
    }
    textStep(gp->button[0]);
    shadeStep();
}
