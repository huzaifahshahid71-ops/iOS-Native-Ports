/* Quick states (port/include/port/quick_states.h): the Start menu's Save state and Load state, three quick slots
 * that are the save states' first three (savestate_aurora.c), and the bindings' save and load of the slot used last.
 *
 * The page (port/include/port/pause_forms.h's PortPausePage, over the Settings tab, as the presets' page): the slots
 * one under another, each with its number, the time it was saved and the room; the stick or the D-pad move, A saves
 * or loads (A twice over a full slot, and for every load), B goes back. A tap or a click on a slot is its A. Its
 * statics are plain ones, not the Start menu's own block (port/companion_section.h): the keys are never on the
 * second screen's menu, and what was asked must outlive a load (the state's own Start menu shut).
 *
 * A save or load asked here waits for the Start menu to close and the field to come back (a state taken with the
 * menu open would bring the menu back with it), then goes to the save states as F5 and F8 do. */
#include "port/quick_states.h"
#include "port/ap_native.h"
#include "port/area_maps.h"
#include "port/boards.h"
#include "port/button_markup.h"
#include "port/companion_menu.h"
#include "port/courses.h"
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/mode_leave.h"
#include "port/mode_lending.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/playmodes.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/special_places.h"
#include "port/statesync.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/title_menu.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "driver/seqdrv.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>

/* about 10 s with the menu not yet closed or the field not back (a scene the menu's closing started): given up */
#define ASK_TIMEOUT 600

static int sLast;              /* the slot saved to or loaded last: the bindings' */
static int sAskSlot = -1;      /* the Start menu's save or load, waiting for the menu to close */
static int sAskLoad, sAskWait, sAskCalm;
static int sIssuedSlot = -1;   /* the one asked of the save states, until they say it's done */
static int sIssuedLoad;

static int settingOn(void) {
    const int* v = portSettingsFind("quick_states");
    return v != NULL && *v != 0 && portLabOn("quick_states");
}

int portQuickStatesShown(void) {
    /* (online and in replays the Start menu is the same in every game, and save states never work there: no keys) */
    return settingOn() && portSaveStateSupported() && !portReplayActive() && !portStateSyncOn() &&
           !portStateSyncHostWorld() && !gPortCompanionMenu && portTitleScope() == PORT_TITLE_NONE;
}

const char* portQuickStatesRefusal(int load) {
    int run;
    if (portStateSyncOn() || portStateSyncHostWorld()) {
        return "Not while playing online.";
    }
    if (portReplayActive()) {
        return "Not in a replay.";
    }
    if (!portSaveStateSupported()) {
        return "Save states aren't available here.";
    }
    if (portApSessionOn()) {
        /* (the server keeps what was sent and received: a state put back would give or lose items; the game's side
           built in, the TTYD AP mod's or a Paper Cut slot's alike) */
        return "Not in an Archipelago game: items sent and received can't go back.";
    }
    if (portCourseActive() >= 0) {
        return "Not during a time trial."; /* (its own two states: Try again, Leave) */
    }
    run = portBoardRunState();
    if (run == PORT_BOARD_RUN_ARMED || run == PORT_BOARD_RUN_RUNNING) {
        return "Not in a run for the leaderboards.";
    }
    if (portModeLeaveName() != NULL || portModeLending() || portSpecialLending()) {
        /* (a mode's lent loadout, its map, its run live outside the state: a state across it would strand them) */
        return "Not while a mode runs: leave it first.";
    }
    if (load && portHardcoreActive()) {
        return "Not on a hardcore file"; /* (savestate_aurora.c's own words) */
    }
    return NULL;
}

int portQuickStateSlot(int slot, char* place, int placeSize, char* when, int whenSize) {
    const char* info = slot >= 0 && slot < PORT_QUICK_STATE_SLOTS ? portSaveStateInfo(slot) : NULL;
    const char* map;
    char text[160];
    int battle;
    if (info == NULL) {
        return 0;
    }
    /* savestate_aurora.c's "HH:MM:SS  battle, <map>" or "HH:MM:SS  <map>" */
    snprintf(when, (size_t)whenSize, "%.5s", info);
    map = strstr(info, "  ");
    map = map != NULL ? map + 2 : info;
    battle = strncmp(map, "battle, ", 8) == 0;
    if (battle) {
        map += 8;
    }
    if (battle) {
        snprintf(text, sizeof(text), "%s (%s), %s", portAreaPlaceName(map), map, portTr("in a battle"));
    } else {
        snprintf(text, sizeof(text), "%s (%s)", portAreaPlaceName(map), map);
    }
    portTextForGame(text, place, (size_t)placeSize);
    return 1;
}

int portQuickStateLast(void) {
    return sLast;
}

void portQuickStateAsk(int slot, int load) {
    if (slot < 0 || slot >= PORT_QUICK_STATE_SLOTS) {
        return;
    }
    sAskSlot = slot;
    sAskLoad = load;
    sAskWait = 0;
    sAskCalm = 0;
    printf("[qstates] %s slot %d asked: once the Start menu has closed\n", load ? "load" : "save", slot + 1);
    fflush(stdout);
}

void portQuickStateNow(int slot, int load) {
    const char* why = portQuickStatesRefusal(load);
    if (slot < 0 || slot >= PORT_QUICK_STATE_SLOTS) {
        return;
    }
    if (why != NULL) {
        portSaveStateNoticeMade(portTr(why), why);
        printf("[qstates] %s slot %d refused: %s\n", load ? "load" : "save", slot + 1, why);
        fflush(stdout);
        return;
    }
    sIssuedSlot = slot;
    sIssuedLoad = load;
    portSaveStateRequest(slot, load);
    if (!portSaveStatePending()) {
        sIssuedSlot = -1; /* (refused at once: the save states said why) */
    }
}

void portQuickStatesFrame(void) {
    int slot;
    if (sAskSlot < 0) {
        return;
    }
    if (winCheck() || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp == NULL || gp->inBattle) {
        sAskCalm = 0;
        if (++sAskWait > ASK_TIMEOUT) {
            printf("[qstates] %s slot %d given up: the field never came back\n", sAskLoad ? "load" : "save",
                   sAskSlot + 1);
            fflush(stdout);
            sAskSlot = -1;
            portSaveStateNoticeMade(portTr("The game was busy: the state wasn't taken. Try again."),
                                    "The game was busy: the state wasn't taken. Try again.");
        }
        return;
    }
    if (++sAskCalm < 2) {
        return; /* (the menu shut a frame ago: the field's own frame first) */
    }
    slot = sAskSlot;
    sAskSlot = -1;
    portQuickStateNow(slot, sAskLoad);
}

void portQuickStateDone(int slot, int load, int ok) {
    if (slot != sIssuedSlot || load != sIssuedLoad) {
        return;
    }
    sIssuedSlot = -1;
    if (!ok) {
        return; /* (the save states said why) */
    }
    sLast = slot;
    if (load) {
        portPracticeTaint(); /* (no achievements, autosave or quick resume until a file is loaded) */
    }
    printf("[qstates] %s slot %d: %s\n", load ? "loaded" : "saved", slot + 1, gp != NULL ? gp->currentMapName : "?");
    fflush(stdout);
}

/* --- The page --- */

#define PANEL_X (-270.0f)
#define PANEL_TOP 144.0f
#define PANEL_W 540.0f
#define PANEL_H 270.0f
#define GROW portUiPageGrow()
#define CELL_W 500.0f
#define CELL_H (54.0f * GROW)
#define LIST_X (PANEL_X + 20.0f)
#define LIST_TOP (PANEL_TOP - 62.0f)

static const GXColor kBlack = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kGrey = {0x60, 0x60, 0x60, 0xFF};
static const GXColor kHeading = {0x5A, 0x46, 0x9C, 0xFF};
static const GXColor kSub = {0x48, 0x40, 0x38, 0xFF};

static int sPageLoad;    /* the page loads (1) or saves (0) */
static int sAt;          /* the slot the cursor is on */
static int sArmed = -1;  /* the slot A was pressed on once: the next A saves over it or loads it */
static const char* sSaid; /* an answer for the help box (English), until the cursor moves */
static char sHelp[512];

static f32 slotTop(int k) {
    return LIST_TOP - (f32)k * (CELL_H + 6.0f);
}

/* text at (x, y) no wider than w: scaled down from s to fit (the presets page's) */
static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t) {
    const f32 textWas = portButtonsGameTextScale(s);
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("quick-states-page", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)}, c, "%s", t);
    portButtonsGameTextScale(textWas);
}

/* the mouse and touch: the slot under the pointer chosen; a click or tap on the chosen one is its A */
static int pointer(void) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int k;
    if (kind == 0) {
        return 0;
    }
    for (k = 0; k < PORT_QUICK_STATE_SLOTS; k++) {
        const f32 top = slotTop(k);
        if (gx >= LIST_X && gx < LIST_X + CELL_W && gy <= top && gy > top - CELL_H) {
            if (k == sAt) {
                return kind == 1;
            }
            sAt = k;
            return 0;
        }
    }
    return 0;
}

int portQuickStatesRowAt(const char* want, float* gx, float* gy) {
    int k;
    if (portPausePage() != &gPortQuickStatesPage) {
        return 0;
    }
    for (k = 0; k < PORT_QUICK_STATE_SLOTS; k++) {
        char name[16];
        snprintf(name, sizeof(name), "Slot %d", k + 1);
        if (strcmp(want, name) == 0) {
            *gx = LIST_X + CELL_W / 2.0f;
            *gy = slotTop(k) - CELL_H / 2.0f;
            return 1;
        }
    }
    return 0;
}

static void pageOpen(int load) {
    int k;
    sPageLoad = load;
    sArmed = -1;
    sSaid = NULL;
    sAt = sLast;
    if (load && !portSaveStateHas(sAt)) {
        for (k = 0; k < PORT_QUICK_STATE_SLOTS; k++) {
            if (portSaveStateHas(k)) {
                sAt = k; /* (a load: on a full slot) */
                break;
            }
        }
    }
    printf("[qstates] page: %s (on slot %d)\n", load ? "Load state" : "Save state", sAt + 1);
    fflush(stdout);
}

static int pageMain(WindowWork* wp) {
    const int was = sAt;
    const int click = pointer();
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        return -1;
    }
    if (click || (wp->buttonTrg & PAD_BUTTON_A)) {
        const char* why = portQuickStatesRefusal(sPageLoad);
        const int full = portSaveStateHas(sAt);
        if (why != NULL) {
            psndSFXOn((const char*)0x20014);
            sSaid = why;
        } else if (sPageLoad && !full) {
            psndSFXOn((const char*)0x20014);
            sSaid = "This slot is empty: save a state in it first.";
        } else if ((full || sPageLoad) && sArmed != sAt) {
            psndSFXOn((const char*)0x20012); /* (asks first: over a full slot, and every load) */
            sArmed = sAt;
            sSaid = NULL;
            printf("[qstates] page: slot %d %s: asks first\n", sAt + 1, sPageLoad ? "to load" : "full");
            fflush(stdout);
        } else {
            psndSFXOn((const char*)0x20012);
            sArmed = -1;
            printf("[qstates] page: %s slot %d (by %s)\n", sPageLoad ? "load" : "save", sAt + 1,
                   !click ? "pad" : portMenuPointMouse() ? "click" : "tap");
            fflush(stdout);
            portQuickStateAsk(sAt, sPageLoad);
            return -2; /* the whole menu closed: the state once the field is back */
        }
    } else if (wp->dirRep & DEMO_STICK_UP) {
        sAt = (sAt + PORT_QUICK_STATE_SLOTS - 1) % PORT_QUICK_STATE_SLOTS;
    } else if (wp->dirRep & DEMO_STICK_DOWN) {
        sAt = (sAt + 1) % PORT_QUICK_STATE_SLOTS;
    }
    if (sAt != was) {
        psndSFXOn((const char*)0x20005);
        sArmed = -1;
        sSaid = NULL;
    }
    wp->helpTgtX = LIST_X - 4.0f;
    wp->helpTgtY = slotTop(sAt) - CELL_H / 2.0f + 10.0f;
    return 0;
}

static const char* pageHelp(void) {
    const char* why = portQuickStatesRefusal(sPageLoad);
    const int full = portSaveStateHas(sAt);
    const char* say;
    if (sSaid != NULL) {
        say = sSaid;
    } else if (why != NULL) {
        say = why;
    } else if (sPageLoad) {
        say = !full ? "This slot is empty: save a state in it first."
              : sArmed == sAt ? "{A} again: load it. What you played since is lost."
                              : "{A}: load this state. {B}: back.";
    } else {
        say = !full ? "{A}: save the game here. {B}: back."
              : sArmed == sAt ? "{A} again: save over this state."
                              : "{A}: save here instead of this state. {B}: back.";
    }
    portPauseWrap(portTrGame(say), sHelp, sizeof(sHelp));
    return sHelp;
}

static void pageDisp(WindowWork* wp, float x, float y) {
    const char* why = portQuickStatesRefusal(sPageLoad);
    int k;
    winKirinukiGX(wp, 0, x + PANEL_X, y + PANEL_TOP, PANEL_W, PANEL_H);
    text(x + PANEL_X + 20.0f, y + PANEL_TOP - 10.0f, 300.0f, portUiGameScale(0.75f, 0.95f), kHeading,
         portTrGame(sPageLoad ? "Load state" : "Save state"));
    if (why != NULL) { /* (why the slots are greyed, in one short line under the heading) */
        text(x + PANEL_X + 20.0f, y + PANEL_TOP - 36.0f, PANEL_W - 40.0f, portUiGameScale(0.55f, 0.7f), kGrey,
             portTrGame(why));
    }
    for (k = 0; k < PORT_QUICK_STATE_SLOTS; k++) {
        char place[192], when[16], head[96];
        const int full = portQuickStateSlot(k, place, sizeof(place), when, sizeof(when));
        const int can = why == NULL && (full || !sPageLoad);
        const f32 tx = x + LIST_X, top = y + slotTop(k);
        if (k == sAt && sArmed == sAt) { /* asked once (A again does it): a warmer orange */
            portUiWindow(tx, top, CELL_W, CELL_H - 4.0f, 0xF8B070FFu, 1.0f, 0.0f);
        } else {
            portUiKey(tx, top, CELL_W, CELL_H - 4.0f, k == sAt, 0xFF);
        }
        snprintf(head, sizeof(head), portTrGame("Slot %d"), k + 1);
        if (full) {
            const size_t n = strlen(head);
            snprintf(head + n, sizeof(head) - n, "   %s", when);
        }
        text(tx + 16.0f, top - 3.0f, CELL_W - 32.0f, 0.62f * GROW, can ? kBlack : kGrey, head);
        text(tx + 16.0f, top - 3.0f - 22.0f * GROW, CELL_W - 32.0f, 0.5f * GROW, can ? kSub : kGrey,
             full ? place : portTrGame("Empty"));
    }
}

const PortPausePage gPortQuickStatesPage = {pageOpen, pageMain, pageDisp, pageHelp};

void portQuickStatesPageOpen(int load) {
    portPauseOpenPage(&gPortQuickStatesPage, load);
}
