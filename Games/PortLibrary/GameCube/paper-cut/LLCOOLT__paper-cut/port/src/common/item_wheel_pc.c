/* The item wheel's game side (port/include/port/item_wheel.h): when it opens, what is in it, where the stick
 * points, and the choice, which goes into the controller's input as the second screen's item tap
 * (port/include/port/companion.h); the field applies it where the Start menu could open, as it applies the
 * Start menu's own (win_item.c, state 300). The ring is drawn by port/settings/features/item_wheel.cpp. Read
 * once a game frame, from player 1's pad, before it is recorded or sent (DEMOPad.c): what goes out is what this
 * game plays. */
#include "port/item_wheel.h"
#include "port/labs.h"
#include "port/companion.h"
#include "port/gameplus.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/pou.h"
#include "port/wheel_options.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/tr.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/bindings.h"
#endif
#include "version.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "mot/mot_slit.h"
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portSaveStateNotice(const char* text); /* port/include/port/savestate.h (a weak no-op on headless) */

#define HOLD_FRAMES 15 /* held this long: the ring (a quarter of a second) */
#define DEAD_ZONE 40   /* the stick past this points */

static struct {
    int down;   /* the control held */
    int byR;    /* this hold is R itself (the game's own button), not another key bound to the wheel */
    int frames; /* held for */
    int open;
    int choice; /* the slot pointed at (-1 none) */
    int told;   /* this hold's "can't open" said */
    int used;   /* chosen this hold (A, a click): letting go does nothing more */
    int spent;  /* the ring was open and is done (chosen, or B) while the control is still held: R, Z, A, B and the stick
                   stay the wheel's till it is let go, so Mario does not take the held R (Paper Mode) and shut the
                   menu gate the chosen item's tap waits at (a click with R held: "tap refused", 11-21) */
    int test;   /* $TTYD_ITEM_WHEEL_TEST: the slot to choose (-1 none), frames left */
    int testFrames;
    int keepY;  /* Y opened the wheel's Options: kept from the game until it is let go */
} sW = {.choice = -1, .test = -2};

/* Options on the wheel (port/include/port/wheel_options.h): the game's Y while the ring is open, or a click or a
 * tap on its prompt (item_wheel.cpp), closes the ring, choosing nothing, and opens the wheel's Options window */
#define OPTIONS_BUTTON PAD_BUTTON_Y
static volatile int sOptionsAsk; /* a click or a tap on the prompt, for the next pad read */

void portItemWheelOptions(void) {
    sOptionsAsk = 1;
}

/* the Options window is up (the game beneath takes no input: the wheel neither) */
static int optionsUp(void) {
#ifdef TTYD_BACKEND_AURORA
    return portPouShowing();
#else
    return 0;
#endif
}

static int* setting(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("item_wheel", 1, 0, 1);
    }
    return sOn;
}

/* the field could use an item now: Mario himself in the field, under the player's control, no menu, scene or
 * message up (as the partner wheel's, plus Mario's own control) */
static int fieldFree(void) {
    const MarioWork* mario = marioGetPtr();
    return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && mario != NULL &&
           mario->characterId == 0 && pouchGetPtr() != NULL && portPartnerWheelFieldFree() && marioChkCtrl() &&
           !portMenuBackOpen();
}

static int list(PortItemWheelEntry* out, int max) {
    const PouchData* pouch = pouchGetPtr();
    int i, k, n = 0;
    if (pouch == NULL) {
        return 0;
    }
    for (i = 0; i < MAX_HELD_ITEMS; i++) {
        const int id = pouch->heldItems[i];
        if (id <= 0 || !(itemDataTable[id].usable_locations & 4)) {
            continue;
        }
        for (k = 0; k < n && out[k].id != id; k++) {
        }
        if (k < n) {
            out[k].count++;
        } else if (n < max) {
            out[n].id = id;
            out[n].index = i;
            out[n].count = 1;
            n++;
        }
    }
    return n;
}

/* the partner out (0 none) */
static int partnerOut(void) {
    const MarioWork* mario = marioGetPtr();
    if (mario == NULL) {
        return 0;
    }
    return !marioBgmodeChk() ? marioGetParty() : 0;
}

/* who the item goes to: Mario, unless his HP is full and the partner out's isn't (an item that heals HP) */
static int targetFor(int id) {
    const int party = partnerOut();
    const PouchData* pouch = pouchGetPtr();
    if (party <= 0 || party > 7 || pouch == NULL || itemDataTable[id].hp_restored == 0) {
        return 0;
    }
    if (pouchGetHP() >= pouchGetMaxHP() && pouch->partyData[party].currentHP < pouch->partyData[party].maximumHP) {
        return 1;
    }
    return 0;
}

/* R is Mario's own in the field: Paper Mode (with the Paper Curse R turns him sideways at once: mot_slit.c
 * marioSlitButton, from stand or walk) and its Tube Mode, and while he is paper, a tube, a plane or a boat. A hold
 * of R there was the transform's, not the wheel's: it popped "no item in the bag can be used here", and with usable
 * items the ring could open mid-Paper Mode (test infra #3c). Another key bound to the wheel still opens it. */
static int marioTakesR(void) {
    const MarioWork* m = marioGetPtr();
    if (m == NULL) {
        return 0;
    }
    if (m->currMotionId == MARIO_MOTION_SLIT || m->currMotionId == MARIO_MOTION_ROLL ||
        m->currMotionId == MARIO_MOTION_PLANE || m->currMotionId == MARIO_MOTION_SHIP ||
        (m->dispFlags & MARIO_DISP_FLAG_SLIT)) {
        return 1;
    }
    return marioSlitAbilityChk() && marioSlitButton() != 0; /* (turning paper this frame) */
}

/* R is someone else's now: a battle's, a menu's or a choice's (the Start menu's pages, the Quests book, a
 * search), or not the game at all. A hold there was never meant for the wheel. */
static int rTaken(void) {
    return gp == NULL || gp->inBattle || seqGetSeq() != SEQ_GAME || portMenuUpAny() || portMenuOpen() ||
           optionsUp() || (sW.byR && marioTakesR());
}

const char* portItemWheelWhyNot(void) {
    PortItemWheelEntry e[PORT_ITEM_WHEEL_MAX];
    if (rTaken() || marioGetPtr() == NULL) {
        return NULL; /* (nothing said: R did its own thing there) */
    }
    if (marioGetPtr()->characterId != 0) {
        return "Item wheel: only Mario uses items in the field.";
    }
    if (!fieldFree()) {
        return "Item wheel: not right now.";
    }
    if (list(e, PORT_ITEM_WHEEL_MAX) == 0) {
        return "Item wheel: no item in the bag can be used here.";
    }
    return NULL;
}

static void wheelClose(void) {
    sW.open = 0;
    sW.choice = -1;
}

static void use(void) {
    PortItemWheelEntry e[PORT_ITEM_WHEEL_MAX];
    const int n = list(e, PORT_ITEM_WHEEL_MAX);
    if (sW.choice >= 0 && sW.choice < n) {
        const int target = targetFor(e[sW.choice].id);
        portCompanionTap(PORT_COMPANION_TAP_ITEM, e[sW.choice].index, target);
        printf("[itemwheel] item %d (bag place %d) chosen, on %s\n", e[sW.choice].id, e[sW.choice].index,
               target ? "the partner" : "Mario");
        fflush(stdout);
    }
    sW.used = 1;
    sW.spent = sW.open && sW.down; /* (a click with R still held: see spent) */
    wheelClose();
}

/* the wheel's Options: the ring closed with nothing chosen, the hold spent, the window opened */
static void options(void) {
    sOptionsAsk = 0;
    sW.used = 1;
    sW.spent = sW.down;
    sW.keepY = 1;
    wheelClose();
    printf("[s3] wheel: options\n");
    fflush(stdout);
#ifdef TTYD_BACKEND_AURORA
    portPouOpenFor("item_wheel");
#endif
}

/* the stick's slot of n (0 at the top, round to the right), -1 at rest */
static int stickSlot(int x, int y, int n) {
    float a;
    if (n <= 0 || x * x + y * y < DEAD_ZONE * DEAD_ZONE) {
        return -1;
    }
    a = atan2f((float)x, (float)y); /* (0 up, clockwise) */
    if (a < 0.0f) {
        a += 6.28318531f;
    }
    return (int)floorf(a / (6.28318531f / (float)n) + 0.5f) % n;
}

/* tests: $TTYD_ITEM_WHEEL_TEST=<slot>[,<frames>] holds the wheel open that many frames (default 90) once the
 * field is free, pointing at that slot, then lets go; the ring's items are logged as it opens */
static int testHeld(void) {
    if (sW.test == -2) {
        const char* t = getenv("TTYD_ITEM_WHEEL_TEST");
        sW.test = -1;
        sW.testFrames = 90;
        if (t != NULL && sscanf(t, "%d,%d", &sW.test, &sW.testFrames) < 1) {
            sW.test = -1;
        }
    }
    if (sW.test < 0) {
        return 0;
    }
    if (!sW.down && !fieldFree()) {
        return 0;
    }
    if (sW.testFrames-- > 0) {
        return 1;
    }
    sW.test = -1; /* (once) */
    return 0;
}

void portItemWheelPad(PADStatus* pads) {
    PortItemWheelEntry e[PORT_ITEM_WHEEL_MAX];
    PADStatus* pad = &pads[0];
    const int test = testHeld();
    int held, n;
    /* the partner wheel's Options press (its pad read is gameplus_pc.c's, just before this one: wheel_options.h) */
    portPartnerWheelOptionsPad(pads);
    if (sW.keepY) { /* (the Y that opened Options: not the game's until it is let go) */
        if (pad->button & OPTIONS_BUTTON) {
            pad->button &= (u16)~OPTIONS_BUTTON;
        } else {
            sW.keepY = 0;
        }
    }
    if (*setting() == 0 || !portLabOn("item_wheel") || portReplayPlaying()) {
        sW.down = 0;
        sOptionsAsk = 0;
        wheelClose();
        return;
    }
    /* the game's Z: a controller's way that stays the wheel's once R is Paper Mode's (with the Paper Curse R turns
       Mario sideways at once: marioTakesR). Z does nothing in the field (mario_motion.c reads it only while the wind
       spins Mario), so Paper, Tube, Plane, Boat, the Pixls, the Spin Dash (L), the notes (L) and the partners'
       moves (X) never meet it. Input parity: a controller opens the wheel after chapter 1 too */
    {
        int other = (pad->button & PAD_TRIGGER_Z) != 0;
#ifdef TTYD_BACKEND_AURORA
        other = other || portBindingsHeldOn(PORT_BIND_ITEM_WHEEL, 0);
#endif
        held = test || other || (pad->button & PAD_TRIGGER_R) != 0;
        if (held && !sW.down) {
            sW.byR = !other && (pad->button & PAD_TRIGGER_R) != 0;
        }
    }
    if (held && !sW.down) {
        sW.down = 1;
        sW.frames = 0;
        sW.told = 0;
        sW.used = 0;
        sW.spent = 0;
    }
    if (!held && sW.down) {
        sW.down = 0;
        sW.spent = 0;
        if (sW.open && !sW.used && sW.choice >= 0) {
            use();
        }
        wheelClose();
        return;
    }
    if (!sW.down) {
        return;
    }
    sW.frames++;
    if (!sW.open && !test && rTaken()) {
        sW.used = 1; /* a hold that paged a menu or fought: spent, so it doesn't open the ring as the menu goes */
        sW.told = 1;
    }
    n = list(e, PORT_ITEM_WHEEL_MAX);
    if (!sW.open && !sW.used && sW.frames >= HOLD_FRAMES && !optionsUp()) {
        if (n > 0 && fieldFree()) {
            int i;
            sW.open = 1;
            sW.choice = -1;
            printf("[itemwheel] open: %d items:", n);
            for (i = 0; i < n; i++) {
                printf(" %d(x%d)", e[i].id, e[i].count);
            }
            printf("\n");
            fflush(stdout);
        } else if (!sW.told) {
            const char* why = portItemWheelWhyNot();
            sW.told = 1;
            if (why != NULL) {
                portSaveStateNotice(portTr(why));
            }
        }
    }
    if (!sW.open) {
        sOptionsAsk = 0; /* (a click on a prompt that is gone) */
        /* (not while the Options window is up: its own A, B and stick are not the spent wheel's) */
        if (sW.spent && !optionsUp()) {
            pad->stickX = 0;
            pad->stickY = 0;
            pad->button &= (u16)~(PAD_TRIGGER_R | PAD_TRIGGER_Z | PAD_BUTTON_A | PAD_BUTTON_B);
            pad->triggerRight = 0;
        }
        return;
    }
    if (n == 0 || !fieldFree()) {
        wheelClose(); /* a scene began: the ring goes, and letting go does nothing */
        sW.used = 1;
        return;
    }
    {
        const int slot = stickSlot(pad->stickX, pad->stickY, n);
        if (slot >= 0) {
            sW.choice = slot;
        }
    }
    if (test) {
        sW.choice = sW.test < n ? sW.test : n - 1;
    }
    if ((pad->button & OPTIONS_BUTTON) || sOptionsAsk) {
        options(); /* (Y, or a click or a tap on the prompt: the wheel's Options, nothing chosen) */
    } else if (pad->button & PAD_BUTTON_A) {
        if (sW.choice >= 0) {
            use();
        }
    } else if (pad->button & PAD_BUTTON_B) {
        sW.used = 1;
        sW.spent = 1;
        wheelClose();
    }
    /* the stick, R, Z, A, B and Y are the wheel's while it is open: Mario stands still and doesn't jump */
    pad->stickX = 0;
    pad->stickY = 0;
    pad->button &= (u16)~(PAD_TRIGGER_R | PAD_TRIGGER_Z | PAD_BUTTON_A | PAD_BUTTON_B | OPTIONS_BUTTON);
    pad->triggerRight = 0;
}

int portItemWheelState(PortItemWheelEntry* out, int max, int* count, int* choice, int* target) {
    PortItemWheelEntry e[PORT_ITEM_WHEEL_MAX];
    int n, i;
    if (!sW.open) {
        return 0;
    }
    n = list(e, PORT_ITEM_WHEEL_MAX);
    for (i = 0; i < n && i < max; i++) {
        out[i] = e[i];
    }
    *count = n < max ? n : max;
    *choice = sW.choice < n ? sW.choice : -1;
    *target = *choice >= 0 ? targetFor(e[*choice].id) : 0;
    return 1;
}

void portItemWheelName(int id, char* out, int size) {
    if (size <= 0) {
        return;
    }
    out[0] = '\0';
    if (id > 0) {
        portCompanionUtf8(portItemNameText(id), out, size, 0);
    }
}

/* an item's name in the game's text: the JP release's table has it in place, the others by its tag */
const char* portItemNameText(int id) {
#if VERSION <= VERSION_JP
    return itemDataTable[id].id;
#else
    return msgSearch(itemDataTable[id].name);
#endif
}

int portItemIcon(int id) {
    return id > 0 ? (int)itemDataTable[id].icon_id : -1;
}

void portItemWheelPartnerName(char* out, int size) {
    const int party = partnerOut();
    char tag[24];
    if (size <= 0) {
        return;
    }
    out[0] = '\0';
    if (party >= 1 && party <= 7) {
        snprintf(tag, sizeof(tag), "name_party%d", party - 1);
        portCompanionUtf8(msgSearch(tag), out, size, 0);
    }
}

void portItemWheelPoint(int slot, int click) {
    PortItemWheelEntry e[PORT_ITEM_WHEEL_MAX];
    if (!sW.open) {
        return;
    }
    if (slot >= 0 && slot < list(e, PORT_ITEM_WHEEL_MAX)) {
        sW.choice = slot;
        if (click) {
            use();
        }
    }
}
