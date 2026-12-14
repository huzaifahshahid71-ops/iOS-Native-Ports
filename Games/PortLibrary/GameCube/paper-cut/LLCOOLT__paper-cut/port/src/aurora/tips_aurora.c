/* First-time tips (port/include/port/tips.h): one at a time, low on the picture in the game's font with
 * its edge, as the first start's settings notice (settings_hint_aurora.c), each once per install. */
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "port/brothers.h"
#include "port/discover.h"
#include "port/notes.h"
#include "port/story_recap.h"
#include "port/platform.h"
#include "port/text_scale.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/text_fit.h"
#include "port/tips.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/whats_new.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int portSettingsHintShowing(void); /* settings_hint_aurora.c */

/* the rest of the game's notices, for the ready notice to wait for (port/include/port/discover.h) */
int portDiscoverOthersUp(void) {
    return portTipShowing() || portSettingsHintShowing() || portWhatsNewShowing() || portStoryRecapShowing();
}

#define TIP_FRAMES 390 /* six and a half seconds, the last half second fading */
#define TIP_WAIT_FRAMES 300 /* a tip asked for and not shown in this long is let go (its moment passed) */

static const struct {
    const char* key;
    const char* text; /* English (portTrGame as it is drawn); NULL: drawn by its feature */
    int where;        /* 0 the field, 1 a battle, 2 the file menu */
} kTips[PORT_TIP_COUNT] = {
    {"tip_lent", "Borrowed partner: just for fun: no field ability, no battle turns.", 0},
    {"tip_audience", "In the audience: {A} cheer, {B} boo, {X} clap, {Y} jump. Hold {L} to throw a gift, {R} a rock.",
     1},
    /* (the file menu's New Game window says what each way in gives, each time: new_file_pick_pc.c; a bar of
       its own here ran over the menu's bottom buttons) */
    {"tip_rogueport", NULL, 2},
    {"tip_scene_skip", NULL, 0},
    {"tip_notes", "Notes from other players: face one and press {A} to read it. Turn them off in Settings: Multiplayer.", 0},
    {"tip_four_fighters", "Players 3 and 4 fight too: each plays their own partner's turn. Turn it off in Settings: Multiplayer.",
     1},
    {"tip_moves_for_all", "3P and 4P: {X} uses your partner's own move. Turn it off in Settings: Multiplayer.", 0},
};

/* the tip's English text: the paper notes' as they open now (by default the notes' button, 0.5.1's way; with "Read
   paper notes with A" on, A facing one: port/include/port/notes.h) */
static const char* tipText(int tip) {
    if (tip == PORT_TIP_NOTES && !portNotesReadByA()) {
        return "Notes from other players: {NOTE} reads one. Turn them off in Settings: Multiplayer.";
    }
    if (tip == PORT_TIP_FOUR_FIGHTERS && portBrothersOn()) {
        /* (Brothers mode: player 2 is Luigi, player 3 plays Mario's partner, only player 4 brings their own) */
        return "4P fights too, with their own partner; 3P plays Mario's partner. Turn it off in Settings: Multiplayer.";
    }
    return kTips[tip].text;
}

static int* sSeen[PORT_TIP_COUNT];
static int sWaiting[PORT_TIP_COUNT]; /* frames since it was asked for (0: not asked) */
static int sShown = -1;              /* the tip up, -1 none */
static int sAge;

static int* seen(int tip) {
    if (sSeen[tip] == NULL) {
        sSeen[tip] = portSettingsDeclare(kTips[tip].key, 0, 0, 1);
    }
    return sSeen[tip];
}

int portTipsAllowed(void) {
    static int sRule = -1; /* 1 tests that warp to a map: none, unless $TTYD_TIPS=1 */
    if (sRule < 0) {
        const char* force = getenv("TTYD_TIPS");
        sRule = force != NULL ? atoi(force) == 0 : getenv("TTYD_MAP") != NULL || portCleanFrame();
    }
    return !sRule && !portStateSyncOn() && !portReplayActive();
}

int portTipSeen(int tip) {
    return tip >= 0 && tip < PORT_TIP_COUNT && *seen(tip) != 0;
}

int portTipOffer(int tip) {
    if (tip < 0 || tip >= PORT_TIP_COUNT || *seen(tip) || !portTipsAllowed()) {
        return 0;
    }
    if (kTips[tip].text == NULL) {
        *seen(tip) = 1; /* (its feature draws it now) */
        portSettingsSave();
        printf("[tips] %s\n", kTips[tip].key);
        fflush(stdout);
        return 1;
    }
    if (sWaiting[tip] == 0 && sShown != tip) {
        sWaiting[tip] = 1;
    }
    return 1;
}

void portTipsReset(void) {
    int i;
    for (i = 0; i < PORT_TIP_COUNT; i++) {
        *seen(i) = 0;
        sWaiting[i] = 0;
    }
    {
        int* hint = portSettingsFind("settings_hint_shown");
        if (hint != NULL) {
            *hint = 0;
        }
    }
    portSettingsSave();
    printf("[tips] shown again from now\n");
    fflush(stdout);
}

int portTipShowing(void) {
    return sShown >= 0;
}

/* the tip's place is up now: the field with Mario's controls, a battle, the file menu */
static int placeUp(int where) {
    const SequenceType seq = seqGetSeq();
    if (where == 2) {
        return seq == SEQ_LOAD;
    }
    if (where == 1) {
        /* (a battle runs in its own sequence: SEQ_GAME alone never let the battle's tip show, Four fighters') */
        return gp != NULL && gp->inBattle && (seq == SEQ_BATTLE || seq == SEQ_GAME);
    }
    if (gp == NULL || seq != SEQ_GAME) {
        return 0;
    }
    return !gp->inBattle && marioStGetSystemLevel() == 0;
}

void portTipsFrame(void) {
    int i;
    if (sShown >= 0) {
        if (++sAge >= TIP_FRAMES || !placeUp(kTips[sShown].where) || !portTipsAllowed()) {
            sShown = -1;
        } else {
            /* low on the screen, in the game's window and font (port/ui_kit.h) */
            portUiPostNotice("tip", PORT_UI_AT_BOTTOM, PORT_UI_ENGLISH, tipText(sShown));
        }
        return;
    }
    for (i = 0; i < PORT_TIP_COUNT; i++) {
        if (sWaiting[i] == 0) {
            continue;
        }
        if (++sWaiting[i] > TIP_WAIT_FRAMES || *seen(i) || !portTipsAllowed()) {
            sWaiting[i] = 0;
            continue;
        }
        if (placeUp(kTips[i].where) && !portSettingsHintShowing() && !portWhatsNewShowing() &&
            !portDiscoverShowing()) {
            sWaiting[i] = 0;
            sShown = i;
            sAge = 0;
            *seen(i) = 1;
            portSettingsSave(); /* once: a crash or a closed window doesn't bring it back */
            printf("[tips] %s: %s\n", kTips[i].key, tipText(i));
            fflush(stdout);
            return;
        }
    }
}
