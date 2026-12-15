/* One-switch play, the game's side (port/include/port/one_switch.h): on player 1's controller, after the
 * assists and before online's exchange (DEMOPad.c), the face buttons and the D-pad are the switch, and the
 * game is given what the switch means: a press let go is A (two frames), a press held past ONE_SWITCH_HOLD_MS
 * is B in a menu, a message or a battle, Start in the field (the Start menu), and the name entry's Start there
 * (the name ended). While a menu that takes the stick is up, the stick is tilted one step its way every scan
 * period (the game's own cursor moves, with its own sounds and Read text aloud), never while the switch is
 * held, and a full period after a pick or a new menu. The game's frames, not the wall clock.
 *
 * Which menu, and its way:
 *   a choice (msgdrv.c's selection list)            down (it wraps)
 *   the battle command menu (battle_seq_command.c)  the wheel (state 2) and the target (11): right; its lists
 *                                                   (weapons 7, items 16, Double Dip 13, tactics 21, partners
 *                                                   26): down; its error messages: none
 *   the Start menu (win_root.c)                     its tabs (active 10): right; in a page: down
 *   the file select (seq_load.c)                    right and down in turn (its cursor's graph: every file
 *                                                   and button within 16 steps)
 *   the name entry (nameent.c)                      right, along the cursor's row
 *   any other menu marked up (menu_buttons.h's      down (the game's lists, shops, the level-up choice,
 *   layer)                                          Paper Cut's Start-menu pages)
 * $TTYD_SET_one_switch=1 for tests; each step, pick and back is logged ("[one switch] ..."). */
#include "port/one_switch.h"
#include "port/labs.h"
#include "port/gameplus.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/story_test.h"
#include "port/toggles.h"
#include "battle/battle.h"
#include "battle/battle_menu_disp.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <stdio.h>

int portMsgWaiting(int* sel, int* numSel, const char** tag); /* msgdrv.c */
int portNameEntryOpen(void);                                 /* nameent.c */

int gPortOneSwitchHeld;
unsigned gPortOneSwitchUiAt = 0xFFFFFFF0u;

#define FACE (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)
#define DPAD (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT | PAD_BUTTON_UP | PAD_BUTTON_DOWN)
#define PULSE 2    /* frames a made press is held */
#define TILT 72    /* the stick's step (the game's menus take 30 and up) */

enum { WAY_NONE = 0, WAY_DOWN = 1, WAY_RIGHT = 2, WAY_RIGHT_DOWN = 3 };

static int* sOn;
static int* sScanMs;
static int sHeld;          /* frames the switch has been held, 0 up */
static int sBackDone;      /* this hold already went back */
static unsigned sPulse;    /* the button being pressed for the player */
static int sPulseLeft;
static int sTimer;         /* frames since the last step (or pick, or the menu's change) */
static int sStepLeft;      /* frames the step's tilt is still held */
static int sStepWay;       /* its way: WAY_DOWN or WAY_RIGHT */
static int sAlternate;     /* WAY_RIGHT_DOWN: the next step goes down */
static int sMenuKey = -1;  /* the menu last scanned (a change restarts the period) */
static int sPeriod = 72;
static int sCueWay;
static int sPickWait;      /* frames a pick has waited for the battle menu to take it, 0 none (menuReady) */
#define PICK_WAIT_MAX 90   /* (then it is given anyway, as before) */

static void declare(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("one_switch", 0, 0, 1);
        sScanMs = portSettingsDeclare("one_switch_scan_ms", 1200, 400, 4000);
    }
}

int portOneSwitchOn(void) {
    declare();
    return *sOn != 0 && portLabOn("one_switch");
}

int portOneSwitchAutoCommands(void) {
    return portOneSwitchOn() && gp != NULL && gp->inBattle && !portConsoleAccurate() && !portStateSyncOn();
}

static const char* wayName(int way) {
    return way == WAY_DOWN ? "down" : way == WAY_RIGHT ? "right" : way == WAY_RIGHT_DOWN ? "right and down" : "none";
}

/* whether the menu up takes a press now: the battle command ring at rest (not spreading out or turning), a battle
 * list shown, the target choice or a message up; never the battle command menu's steps between them (setting up
 * the next one). A press then was lost: battleui_one_switch_battle's first pick came as the ring spread out, its
 * second as the Jump went on to its target. Any other menu always. */
static int menuReady(int key) {
    BattleWork* wp = _battleWorkPointer;
    if (key < 100 || wp == NULL) {
        return 1;
    }
    switch (key - 100) {
        case 2:
            return portBattleCommandCursor() >= 0;
        case 7: /* (the lists, as menuWay's: each waits for its sub-menu shown) */
        case 13:
        case 16:
        case 21:
        case 26:
            return wp->commandMenu.subMenu != NULL && BattleMenuKeyOKInACT(wp) != 0;
        case 11: /* (the target choice, its error messages and the partner-protect question: they read A at once) */
        case 18:
        case 23:
        case 28:
            return 1;
        default:
            return 0;
    }
}

/* the menu up now and the way its cursor moves; *key names it (and its state) */
static int menuWay(int* key, const char** what) {
    int sel = 0, num = 0;
    const char* tag = NULL;
    WindowWork* win;
    if (portMsgWaiting(&sel, &num, &tag) == 2) {
        *key = 1;
        *what = "choice";
        return num > 1 ? WAY_DOWN : WAY_NONE;
    }
    if (gp != NULL && gp->inBattle && _battleWorkPointer != NULL && portBattleCommandMenuUp() >= 0) {
        const BattleWork* wp = _battleWorkPointer;
        const int state = wp->commandMenu.state;
        *key = 100 + state;
        *what = "battle command";
        switch (state) {
            case 2:
                return WAY_RIGHT;
            case 11:
                return wp->weaponTargets.numTargets > 1 ? WAY_RIGHT : WAY_NONE;
            case 7:
            case 13:
            case 16:
            case 21:
            case 26:
                return WAY_DOWN;
            default:
                return WAY_NONE;
        }
    }
    if (portNameEntryOpen()) {
        *key = 2;
        *what = "name entry";
        return WAY_RIGHT;
    }
    win = winGetPtr();
    if (win != NULL && win->menuState != 0 && winCheck()) {
        *key = win->active == 10 ? 3 : 4;
        *what = win->active == 10 ? "Start menu tabs" : "Start menu page";
        return win->active == 10 ? WAY_RIGHT : WAY_DOWN;
    }
    if (portMsgWaiting(&sel, &num, &tag) != 0) {
        *key = 7; /* a talk's message (it marks the menu layer too): the switch pages it, nothing to scan */
        *what = "message";
        return WAY_NONE;
    }
    if (seqGetSeq() == SEQ_LOAD && portMenuLayerOn(0)) {
        *key = 5;
        *what = "file select";
        return WAY_RIGHT_DOWN;
    }
    if (portMenuLayerOn(0) || portMenuOpen()) {
        *key = 6;
        *what = "menu";
        return WAY_DOWN;
    }
    *key = 0;
    *what = "field";
    return WAY_NONE;
}

/* the button a long hold gives here: the field's Start (the Start menu), the name entry's Start (End), else B */
static unsigned backButton(int key) {
    int sel = 0, num = 0;
    const char* tag = NULL;
    if (key == 2) {
        return PAD_BUTTON_START;
    }
    if (key == 0 && (gp == NULL || !gp->inBattle) && portMsgWaiting(&sel, &num, &tag) == 0 && seqGetSeq() == SEQ_GAME) {
        return PAD_BUTTON_START;
    }
    return PAD_BUTTON_B;
}

static void reset(void) {
    sHeld = 0;
    sBackDone = 0;
    sPulseLeft = 0;
    sTimer = 0;
    sStepLeft = 0;
    sMenuKey = -1;
    sCueWay = WAY_NONE;
    sPickWait = 0;
}

void portOneSwitchPad(PADStatus* pads) {
    PADStatus* p = &pads[0];
    int held, way, key = 0;
    const char* what = "";
    if (!portOneSwitchOn()) {
        if (sMenuKey != -1 || sHeld) {
            reset();
        }
        return;
    }
    if (VIGetRetraceCount() - gPortOneSwitchUiAt <= 2u) {
        reset(); /* Paper Cut's own page has the controls (one_switch.cpp scans it) */
        return;
    }
    sPeriod = *sScanMs * 60 / 1000;
    if (sPeriod < 12) {
        sPeriod = 12;
    }
    held = gPortOneSwitchHeld || (p->button & FACE) != 0;
    /* the switch's keys are the game's keys too (Enter is the keyboard's Start): while a key, the mouse or a
       finger is the switch held, its Start is not the game's (a long hold makes Start itself, below) */
    p->button &= (u16)~(FACE | DPAD | (gPortOneSwitchHeld ? PAD_BUTTON_START : 0));
    way = menuWay(&key, &what);
    if (key != sMenuKey) {
        if (way != WAY_NONE) {
            printf("[one switch] %s: scanning %s every %d frames\n", what, wayName(way), sPeriod);
            fflush(stdout);
        }
        sMenuKey = key;
        sTimer = 0;
        sAlternate = 0;
    }
    if (sPickWait > 0 && (gp == NULL || !gp->inBattle)) {
        sPickWait = 0; /* (a pick waiting for the battle command menu: the battle is over) */
    }
    /* the switch: a press let go picks (A); held long, back once */
    if (held) {
        sHeld++;
        if (!sBackDone && sHeld * 1000 >= ONE_SWITCH_HOLD_MS * 60) {
            sBackDone = 1;
            sPulse = backButton(key);
            sPulseLeft = PULSE;
            printf("[one switch] held: %s (%s)\n", sPulse == PAD_BUTTON_START ? "Start" : "B", what);
            fflush(stdout);
        }
        sTimer = 0;
    } else if (sHeld > 0) {
        if (!sBackDone) {
            /* (the battle menu still opening or turning: the A waits until it takes it, below) */
            sPickWait = menuReady(key) ? 0 : 1;
            if (sPickWait == 0) {
                sPulse = PAD_BUTTON_A;
                sPulseLeft = PULSE;
            }
            printf("[one switch] pick: A (%s)%s\n", what, sPickWait ? ", given once the menu takes it" : "");
            fflush(stdout);
        }
        sHeld = 0;
        sBackDone = 0;
        sTimer = -sPeriod / 2; /* (a pick: the next menu shown a little longer before its first step) */
    }
    /* (given to the battle command menu once it takes it: not to the moment between its steps when it is not up at
       all, as the ring spreads out, where it was lost too) */
    if (sPickWait > 0 && ((key >= 100 && menuReady(key)) || ++sPickWait > PICK_WAIT_MAX)) {
        sPickWait = 0;
        sPulse = PAD_BUTTON_A;
        sPulseLeft = PULSE;
    }
    if (sPulseLeft > 0) {
        p->button |= (u16)sPulse;
        sPulseLeft--;
    }
    /* the scan: a step the menu's way each period */
    sCueWay = way == WAY_RIGHT_DOWN ? (sAlternate ? WAY_DOWN : WAY_RIGHT) : way;
    if (sStepLeft > 0) {
        if (sStepWay == WAY_DOWN) {
            p->stickY = -TILT;
            p->stickX = 0;
        } else {
            p->stickX = TILT;
            p->stickY = 0;
        }
        sStepLeft--;
        return;
    }
    if (way == WAY_NONE || held || sPulseLeft > 0 || sPickWait > 0) {
        return;
    }
    {
        /* (a step while the ring still spreads out or turns was lost too: the period waits, at most a while) */
        static int sNotReady;
        if (!menuReady(key) && ++sNotReady <= PICK_WAIT_MAX) {
            return;
        }
        sNotReady = 0;
    }
    p->stickX = 0; /* (a menu being scanned: the stick is the scan's) */
    p->stickY = 0;
    if (++sTimer >= sPeriod) {
        sTimer = 0;
        sStepWay = sCueWay;
        sStepLeft = PULSE;
        if (way == WAY_RIGHT_DOWN) {
            sAlternate = !sAlternate;
        }
        if (sStepWay == WAY_DOWN) {
            p->stickY = -TILT;
        } else {
            p->stickX = TILT;
        }
        sStepLeft--;
        printf("[one switch] step %s (%s)\n", wayName(sStepWay), what);
        fflush(stdout);
    }
}

int portOneSwitchCue(float* step, float* hold) {
    *hold = sHeld > 0 ? (float)sHeld * 1000.0f / (float)(ONE_SWITCH_HOLD_MS * 60) : 0.0f;
    if (*hold > 1.0f) {
        *hold = 1.0f;
    }
    *step = sPeriod > 0 && sTimer > 0 ? (float)sTimer / (float)sPeriod : 0.0f;
    if (!portOneSwitchOn() || VIGetRetraceCount() - gPortOneSwitchUiAt <= 2u) {
        return 0;
    }
    return sCueWay != WAY_NONE || sHeld > 0 ? (sCueWay == WAY_NONE ? WAY_DOWN : sCueWay) : 0;
}
