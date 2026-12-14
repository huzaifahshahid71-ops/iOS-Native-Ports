/* Remake look, live (port/include/port/remake_toggle.h): the held state, the safe frame a flip waits for, and the
 * notice. The parts read portRemakeLookHeld themselves (remake_3d.cpp, remake_fx_pc.c, remake_icons.cpp,
 * remake_ui.cpp, remake_music_pc.c); the settings side (port/settings/features/remake_toggle.cpp) says which parts
 * are chosen and registers the 2D sets again after a flip. */
#include "port/remake_toggle.h"
#include "port/bg_write.h" /* (portLogFlushSoon: the log's lines out at most every 50 ms) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/menu_tap.h"
#include "port/toggles.h"
#include "port/ui_kit.h"

#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

extern SequenceWork seqWork; /* (seqdrv.c: the sequence running and its step) */

#define NOTICE_FRAMES 120  /* the notice's time up, in game frames (two seconds) */
#define AVAILABLE_EVERY 60 /* the parts looked at again every so many frames */

static PortRemakeLookHooks sHooks;
static int sHeld = -1;   /* -1: $TTYD_REMAKE_LOOK_HELD not read yet */
static int sPending;     /* a flip asked, not done yet */
static int sWaitSaid;    /* the wait's reason logged (once a flip) */
static int sNotice;      /* frames the notice has left */
static int sNoticeMusic; /* the notice says the music follows at the next track */
static int sNoticeRefused; /* the notice says Console-accurate mode holds the GameCube look (a refused ask) */
static int sParts;       /* the hooks' parts, as last looked at */
static int sPartsAge = AVAILABLE_EVERY;
static unsigned sFrame;
static unsigned sAskedAt; /* the frame of the last ask taken (0: none yet) */
#define ASK_GAP 8         /* asks closer than this many frames are one press */

static void heldInit(void) {
    if (sHeld < 0) {
        const char* e = getenv("TTYD_REMAKE_LOOK_HELD");
        sHeld = e != NULL && e[0] == '1';
    }
}

/* Console-accurate mode (port/include/port/toggles.h) holds the GameCube look too, the whole time it is on, without
 * touching a setting: the remake parts' rows are locked meanwhile (console_accurate.cpp) and the player's own
 * choices show again once it is off. The toggle has nothing to switch then. */
int portRemakeLookHeld(void) {
    heldInit();
    return sHeld || portConsoleAccurate();
}

void portRemakeLookSetHooks(const PortRemakeLookHooks* hooks) {
    if (hooks != NULL) {
        sHooks = *hooks;
    }
    sPartsAge = AVAILABLE_EVERY; /* (looked at on the next ask) */
}

static int partsNow(void) {
    if (sPartsAge >= AVAILABLE_EVERY) {
        sPartsAge = 0;
        sParts = sHooks.parts != NULL ? sHooks.parts() : 0;
    }
    return sParts;
}

int portRemakeLookAvailable(void) {
    /* (a look part: the soundtrack alone is the Soundtrack row's; none with Console-accurate mode on) */
    return !portConsoleAccurate() && (partsNow() & 7) != 0;
}

/* the game somewhere a flip may be done: a field or a battle running, no sequence change asked for (a room change,
 * a battle's start or end), past the sequence's first steps (the room's or stage's load, the curtain). NULL: now */
static const char* waitReason(void) {
    const SequenceType seq = seqGetSeq();
    if (seqCheckSeq()) {
        return "a room change or a battle starting or ending";
    }
    if (seq == SEQ_GAME) {
        return seqWork.state >= 1 ? NULL : "the room still coming in";
    }
    if (seq == SEQ_BATTLE) {
#if VERSION <= VERSION_DEMO_JP
        const int running = 3;
#else
        const int running = 5; /* (seq_battleMain: the battle under way, after battle_init) */
#endif
        return seqWork.state == running ? NULL : "the battle starting or ending";
    }
    return "not in a room or a battle";
}

/* tests: what play holds at a flip, one line, the same before and after it when nothing but the look changed
 * (the map, the story, Mario's place, HP, FP, coins; a battle's units' count) */
static void stateLog(void) {
    const MarioWork* m = marioGetPtr();
    const PouchData* p = pouchGetPtr();
    printf("[remake look] state: map %s story %d mario %.1f %.1f %.1f hp %d fp %d coins %d battle %d\n",
           gp != NULL ? gp->currentMapName : "-", (int)swByteGet(0), m != NULL ? m->position.x : 0.0f,
           m != NULL ? m->position.y : 0.0f, m != NULL ? m->position.z : 0.0f, p != NULL ? (int)p->currentHP : -1,
           p != NULL ? (int)p->currentFP : -1, p != NULL ? (int)p->coins : -1,
           gp != NULL ? (int)gp->inBattle : -1);
}

int portRemakeLookQuietFrame(void) {
    const SequenceType seq = seqGetSeq();
    if (seq == SEQ_LOGO || seq == SEQ_TITLE) {
        /* (the title too: sets made while the game started, or a folder linked late, come in on the title itself,
           not only once a room is up, as the Settings switch already brings them in there) */
        return !seqCheckSeq();
    }
    return seq == SEQ_GAME && waitReason() == NULL && !portMenuOpen();
}

int portRemakeLookRequest(void) {
    const SequenceType seq = seqGetSeq();
    if (!portRemakeLookAvailable() || seq == SEQ_LOGO || seq == SEQ_TITLE || seq == SEQ_GAME_OVER ||
        seq == SEQ_UNDEFINED) {
        printf("[remake look] not now: %s\n",
               portConsoleAccurate()        ? "console-accurate mode is on"
               : !portRemakeLookAvailable() ? "no remake look part is on"
                                            : "not in a game");
        portLogFlushSoon();
        if (portConsoleAccurate() && (seq == SEQ_GAME || seq == SEQ_BATTLE)) {
            /* (on screen too, as a flip's notice: the key did nothing visible before, review) */
            sNotice = NOTICE_FRAMES;
            sNoticeRefused = 1;
        }
        return 0;
    }
    if (sAskedAt != 0 && sFrame - sAskedAt < ASK_GAP) {
        /* (one press seen twice: a Start menu button's tap and its A in the same moment, a key's event and the
           menu's) */
        printf("[remake look] asked again at frame %u: the same press, ignored\n", sFrame);
        portLogFlushSoon();
        return 1;
    }
    sAskedAt = sFrame != 0 ? sFrame : 1;
    sPending = !sPending; /* (asked twice before it was done: nothing to do) */
    sWaitSaid = 0;
    printf("[remake look] asked at frame %u (seq %d): %s\n", sFrame, (int)seq,
           sPending ? "a flip waits" : "the flip asked before is called off");
    portLogFlushSoon();
    return 1;
}

void portRemakeLookFrame(void) {
    heldInit();
    sFrame++;
    sPartsAge++;
    {
        /* Console-accurate mode turned on or off: the GameCube look held or let go at once (the 3D parts, effects
           and music read portRemakeLookHeld; the 2D sets are registered again), the toggle's own hold dropped so
           leaving it shows the player's choices, the state logged for the tests */
        static int sCaWas = -1;
        const int ca = portConsoleAccurate();
        if (ca != sCaWas) {
            const int first = sCaWas < 0;
            sCaWas = ca;
            if (ca) {
                sHeld = 0;
                sPending = 0;
            }
            sNotice = 0; /* (a flip's notice, or a refused ask's, no longer true either way) */
            if (!first || ca) {
                if (sHooks.applied != NULL) {
                    sHooks.applied(portRemakeLookHeld());
                }
                /* (parts: the player's choices, the same on as off: 1 models, 2 maps, 4 the 2D sets, 8 the music) */
                printf("[remake look] console-accurate %s: %s (frame %u, seq %d, map %s, parts %d)\n",
                       ca ? "on" : "off", ca ? "the GameCube look held" : "the player's remake choices back", sFrame,
                       (int)seqGetSeq(), gp != NULL ? gp->currentMapName : "-",
                       sHooks.parts != NULL ? sHooks.parts() : 0);
                if (gp != NULL) {
                    stateLog();
                }
                portLogFlushSoon();
            }
        }
    }
    if (sHeld && (partsNow() & 7) == 0) {
        /* every look part turned off meanwhile: nothing to hold, and a part turned on again shows at once */
        sHeld = 0;
        sPending = 0;
        printf("[remake look] released: no remake look part is on\n");
        portLogFlushSoon();
    }
    if (sPending) {
        const char* why = waitReason();
        if (why != NULL) {
            if (!sWaitSaid) {
                sWaitSaid = 1;
                printf("[remake look] waiting: %s\n", why);
                portLogFlushSoon();
            }
        } else {
            sPending = 0;
            sHeld = !sHeld;
            if (sHooks.applied != NULL) {
                sHooks.applied(sHeld);
            }
            sNotice = NOTICE_FRAMES;
            sNoticeRefused = 0;
            sNoticeMusic = (partsNow() & 8) != 0;
            printf("[remake look] %s (frame %u, seq %d, map %s)\n", sHeld ? "gamecube" : "remake", sFrame,
                   (int)seqGetSeq(), gp != NULL ? gp->currentMapName : "-");
            stateLog();
            portLogFlushSoon();
        }
    }
    if (sNotice > 0) {
        sNotice--;
    }
    /* (not while a menu is up: at the top it covered the Start menu's tabs, review; the menu's own window and
       its button's label show the flip there) */
    if (sNotice > 0 && !portMenuOpen()) {
        portUiPostNotice("remake-look", PORT_UI_AT_TOP, PORT_UI_ENGLISH,
                         sNoticeRefused ? "Console-accurate mode is on: the GameCube's look and sound, no remake."
                         : sHeld        ? (sNoticeMusic ? "GameCube look (the game's music from the next track)" : "GameCube look")
                               : (sNoticeMusic ? "Remake look (the remake's music from the next track)" : "Remake look"));
    }
}
