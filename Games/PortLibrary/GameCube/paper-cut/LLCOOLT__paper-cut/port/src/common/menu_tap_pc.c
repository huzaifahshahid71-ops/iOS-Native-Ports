/* Tapping a row of the game's selection lists (port/include/port/menu_tap.h):
 * item lists, key items at a door, shops, partners. A tap on the picture,
 * handed over by the touch overlay, is taken by the next frame of an open
 * list (winMgrSelect): it selects the row under it, or confirms the row
 * already selected, as A would.
 *
 * Geometry (winmgr.c select_disp*): the game's 2D units, 608 x 480 from the
 * frame's centre, y up (in widescreen the 2D keeps its 4:3 shape, centred,
 * port/include/port/widescreen.h); row i is drawn about (list y - 44 - 24 i +
 * the list's scroll), rows 24 apart, between the list's x and x + width, and
 * shown from 34 below its top to 16 above its bottom (its scissor box). */
#include "manager/winmgr.h"
#include "driver/camdrv.h"
#include "driver/npcdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "party.h"
#include "port/view.h"
#include "port/menu_tap.h"
#include "port/menu_buttons.h"
#include "port/speech.h"
#include "port/statesync.h"
#include "port/replay.h"
#include "port/companion_menu.h"
#include "port/ss_kersti.h"
#include "wide_x.h"
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int portMenuConfirm = 0;

/* the pointer, in the game's 2D units (608 x 480 from the centre, y up) */
static volatile float sTapX, sTapY;
static int sTapPending;          /* 1 a tap, 2 the pointer moved over a row */
static volatile u32 sOpenFrame; /* last retrace a list was up */
static u32 sTapFrame;

/* A replay: the pointer chooses nothing (a row chosen outside the pad's input
 * wouldn't be in the recording). A battle shared online: nor there (its games
 * play the battle's controllers frame for frame, and a row chosen here alone
 * would move this game's cursor and not the other's). The mouse's B (a right
 * click) and wheel are controller 1's presses already (portMenuApplyPad). */
static void pointerAt(float nx, float ny, float* gx, float* gy) {
    /* (this game's widescreen: the 4:3 units are the same in every game) */
    *gx = (nx - 0.5f) * 608.0f * portWidescreenEdgeScale();
    *gy = (0.5f - ny) * 480.0f;
}

static volatile int sTapMouse; /* the click waiting is the mouse's (portMenuClick), not a finger's */

static void pointer(int kind, float nx, float ny, int mouse) {
    float gx, gy;
    if (portReplayActive() || portStateSyncSharedBattle()) {
        return;
    }
    pointerAt(nx, ny, &gx, &gy);
    if (kind >= 2 && sTapPending == 1) {
        return; /* (a hover or a drag never takes a click's place before it is read) */
    }
    sTapX = gx;
    sTapY = gy;
    sTapMouse = mouse;
    sTapFrame = VIGetRetraceCount();
    __atomic_store_n(&sTapPending, kind, __ATOMIC_RELEASE); /* (after the place and frame: a reader on another thread sees them) */
}

void portMenuTap(float nx, float ny) {
    pointer(1, nx, ny, 0);
}

void portMenuClick(float nx, float ny) {
    pointer(1, nx, ny, 1);
}

void portMenuHover(float nx, float ny) {
    pointer(2, nx, ny, 1);
}

void portMenuDrag(float nx, float ny) {
    pointer(3, nx, ny, 1);
}

int portMenuOpen(void) {
    return VIGetRetraceCount() - sOpenFrame < 3;
}


int portMsgWaiting(int* sel, int* numSel, const char** tag); /* msgdrv.c */

int portMenuBackOpen(void) {
    int sel = 0, num = 0;
    const char* tag = NULL;
    /* (a talk's message or choice up: Esc and a right click were nothing there, and a keyboard or mouse player
     * who took them for the game's B, as in its lists, was left in the talk for good) */
    return portMenuOpen() || portMsgWaiting(&sel, &num, &tag) != 0 || portMenuLayerOn(0);
}

/* The menu layer's frames (port/include/port/menu_buttons.h): a menu's mark this frame turns it on for its
 * ports from the next pad read until two reads after the last mark */
static u32 sLayerClock = 1;
static u32 sMarkAt[4]; /* the clock at a port's last mark (0 none) */
static u32 sTextAt[4]; /* and at its last message's */
static u32 sKeepAt[4], sKeepMarked[4]; /* the last keep mark (portMenuMarkKeep) and its buttons */
static u32 sFieldPicAt[4];             /* the last field pictures' mark */
static unsigned sKeep[4];              /* the buttons kept now */
static int sLayerOn[4];
static int sPictures[4]; /* on for a menu (not a message alone): the button pictures follow it */

static void mark(u32* at, unsigned ports) {
    int p;
    if (gPortCompanionMenu) { /* the second screen's menu: its presenter's keys, not this game's pads */
        return;
    }
    for (p = 0; p < 4; p++) {
        if (ports & (1u << p)) {
            at[p] = sLayerClock;
        }
    }
}

void portMenuMark(unsigned ports) {
    mark(sMarkAt, ports);
}

void portMenuMarkText(unsigned ports) {
    mark(sTextAt, ports);
}

/* a message window seen this frame (port/speech.h) */
static u32 sSpeechAt;

void portSpeechWindowSeen(void) {
    sSpeechAt = sLayerClock;
}

int portSpeechWindowUp(void) {
    return sSpeechAt != 0 && sLayerClock - sSpeechAt <= 2;
}

void portMenuMarkKeep(unsigned ports, unsigned buttons) {
    int p;
    if (gPortCompanionMenu) {
        return;
    }
    for (p = 0; p < 4; p++) {
        if (ports & (1u << p)) {
            sKeepMarked[p] = sKeepAt[p] == sLayerClock ? sKeepMarked[p] | buttons : buttons;
            sKeepAt[p] = sLayerClock;
        }
    }
}

unsigned portMenuLayerKeep(int port) {
    return port >= 0 && port < 4 ? sKeep[port] : 0u;
}

void portMenuMarkFieldPictures(unsigned ports) {
    mark(sFieldPicAt, ports);
}

int portMenuLayerPictures(int port) {
    return port >= 0 && port < 4 && sPictures[port];
}

int portMenuLayerPlace(int confirm, int back, unsigned keep, int to[4]) {
    static const unsigned kFaces[4] = {PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_X, PAD_BUTTON_Y};
    int srcUsed[4] = {0, 0, 0, 0}, dstUsed[4] = {0, 0, 0, 0};
    int i, j;
#define PUT(src, dst) (to[src] = (dst), srcUsed[src] = dstUsed[dst] = 1)
    for (i = 0; i < 4; i++) { /* (an action read in the menu: where the field has it) */
        to[i] = i;
        if (keep & kFaces[i]) {
            PUT(i, i);
        }
    }
    if (confirm >= 0 && confirm < 4 && !srcUsed[confirm] && !dstUsed[0]) {
        PUT(confirm, 0);
    }
    if (back >= 0 && back < 4 && back != confirm && !srcUsed[back] && !dstUsed[1]) {
        PUT(back, 1);
    }
    for (i = 0; i < 4; i++) { /* the rest where they are, if they can be */
        if (!srcUsed[i] && !dstUsed[i]) {
            PUT(i, i);
        }
    }
    for (i = 0; i < 4; i++) { /* then a button displaced takes the one confirm or back left free */
        for (j = 0; j < 4 && !srcUsed[i]; j++) {
            if (!dstUsed[j]) {
                PUT(i, j);
            }
        }
    }
#undef PUT
    for (i = 0; i < 4; i++) {
        if (to[i] != i) {
            return 1;
        }
    }
    return 0;
}

/* $TTYD_MENU_LAYER_TEST (tests): the layer's places for the controllers' own buttons, by their bindings (the game's
 * face button each of the controller's confirm and back gives out of the menus), printed once */
static void layerSelfTest(void) {
    static const struct {
        const char* what;
        int confirm, back;
        unsigned keep;
    } kCases[] = {
        {"Xbox, its own bindings (A bottom, B left, X right, Y top)", 0, 2, 0},
        {"Xbox, its own bindings, an audience member winding up a throw (X kept)", 0, 2, PAD_BUTTON_X},
        {"PlayStation, its own bindings", 0, 1, 0},
        {"Switch Pro, its own bindings (by place: A bottom, B right)", 1, 0, 0},
        {"Switch Pro bound by its labels (A right, B bottom, X top, Y left)", 0, 1, 0},
        {"Xbox, Swap confirm and back", 2, 0, 0},
        {"Xbox, X and Y bound to its X and Y (A bottom, B right)", 0, 1, 0},
        {"Xbox, Y bound to its left button and X to its top (B right)", 0, 1, 0},
    };
    static const char kName[4] = {'A', 'B', 'X', 'Y'};
    size_t c;
    for (c = 0; c < sizeof(kCases) / sizeof(kCases[0]); c++) {
        int to[4], i;
        char line[64];
        size_t n = 0;
        const int moved = portMenuLayerPlace(kCases[c].confirm, kCases[c].back, kCases[c].keep, to);
        for (i = 0; i < 4; i++) {
            n += (size_t)snprintf(line + n, sizeof(line) - n, "%s%c->%c", i ? " " : "", kName[i], kName[to[i]]);
        }
        printf("[menulayer] %s: %s (%s)\n", kCases[c].what, line, moved ? "moved" : "as they are");
    }
    fflush(stdout);
}

void portMenuLayerFrame(void) {
    static int sOff = -1, sTest = -1;
    int p;
    if (sOff < 0) {
        sOff = getenv("TTYD_MENU_LAYER_OFF") != NULL; /* tests: the game's buttons as 0.5.0 had them, before */
    }
    if (sTest < 0) {
        sTest = getenv("TTYD_MENU_LAYER_TEST") != NULL;
        if (sTest) {
            layerSelfTest();
        }
    }
    sLayerClock++;
    for (p = 0; p < 4; p++) {
        const int menu = !sOff && sMarkAt[p] != 0 && sLayerClock - sMarkAt[p] <= 2;
        const int text = !sOff && sTextAt[p] != 0 && sLayerClock - sTextAt[p] <= 2;
        const int on = menu || text;
        const unsigned keep = sKeepAt[p] != 0 && sLayerClock - sKeepAt[p] <= 2 ? sKeepMarked[p] : 0u;
        /* (a help showing the field's buttons over the menu: its pictures the field's) */
        sPictures[p] = menu && !(sFieldPicAt[p] != 0 && sLayerClock - sFieldPicAt[p] <= 2);
        if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
            if (on != sLayerOn[p]) {
                printf("[menuback] port %d: menu layer %s\n", p + 1, !on ? "off" : menu ? "on (a menu)" : "on (a message)");
                fflush(stdout);
            }
            if (keep != sKeep[p]) {
                printf("[menuback] port %d: the menu layer keeps%s%s%s\n", p + 1, keep == 0 ? " nothing in place" : "",
                       (keep & PAD_BUTTON_X) ? " X where the field has it" : "",
                       (keep & PAD_BUTTON_Y) ? " Y where the field has it" : "");
                fflush(stdout);
            }
        }
        sLayerOn[p] = on;
        sKeep[p] = keep;
    }
}

int portMenuLayerOn(int port) {
    return port >= 0 && port < 4 && sLayerOn[port];
}

int portMenuUpAny(void) {
    int p;
    for (p = 0; p < 4; p++) {
        if (sMarkAt[p] != 0 && sLayerClock - sMarkAt[p] <= 2) {
            return 1;
        }
    }
    return 0;
}

static int sScriptKeysHeld;

void portScriptKeysHold(int on) {
    sScriptKeysHeld = on;
}

int portScriptKeysHeld(void) {
    return sScriptKeysHeld;
}

void portMenuScriptKeys(unsigned keys) {
    /* (several scripts read the pad in a frame, each its own buttons: a held button's value comes back between
       the others' every frame. So a line per value and layer state not said among the last few, not per change.) */
    enum { SAID = 8 };
    static unsigned sSaid[SAID];
    static int sSaidNext;
    static int sLog = -1;
    const unsigned faces = keys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y);
    if (sLog < 0) {
        sLog = getenv("TTYD_INPUT") != NULL;
    }
    if (sLog && faces != 0) {
        const unsigned key = faces | (sLayerOn[0] ? 0x80000000u : 0u);
        int i, said = 0;
        for (i = 0; i < SAID; i++) {
            said |= sSaid[i] == key;
        }
        if (!said) {
            sSaid[sSaidNext] = key;
            sSaidNext = (sSaidNext + 1) % SAID;
            printf("[menuback] a script read the buttons 0x%x, the menu layer %s\n", faces, sLayerOn[0] ? "on" : "off");
            fflush(stdout);
        }
    }
}

/* a click or tap carried into the Start menu tab it entered (portMenuCarry) */
static struct {
    int frames; /* hover frames still to give */
    int click;  /* then a click (the mouse's) */
    float x, y;
    u32 at, len; /* the retrace it began and how long it may last (its frames and a few more) */
} sCarry;
static int sPointMouse;   /* this frame's click is the mouse's */
static int sPointCarried; /* this frame's point is a carried one (portMenuCarried) */

void portMenuCarry(float gx, float gy, int frames, int click) {
    sCarry.frames = frames;
    sCarry.click = click;
    sCarry.x = gx;
    sCarry.y = gy;
    sCarry.at = VIGetRetraceCount();
    sCarry.len = (u32)frames * 3u + 30u;
}

void portMenuCarryStop(void) {
    sCarry.frames = 0;
    sCarry.click = 0;
}

/* this frame's point (portMenuPoint reads the pending tap once a frame; portMenuTapPeek still sees it after) */
static u32 sPointFrame = ~0u;
static int sKind;
static float sX, sY;
static int sLectureClick; /* this frame: a click or tap while the badge lesson has the menu (portMenuLectureClick) */

void portStartMenuFitIn(float* gx, float* gy); /* src/window/win_root.c */

int portMenuPoint(float* gx, float* gy) {
    const u32 now = VIGetRetraceCount();
    if (gPortCompanionMenu) { /* the second screen's menu: its own taps, the game's left alone */
        return portCompanionMenuPoint(gx, gy);
    }
    sOpenFrame = now;
    if (sPointFrame != now) {
        sPointFrame = now;
        const int kind = __atomic_exchange_n(&sTapPending, 0, __ATOMIC_ACQUIRE);
        sKind = kind != 0 && now - sTapFrame <= 10 ? kind : 0;
        sX = sTapX;
        sY = sTapY;
        sPointMouse = sKind == 1 && sTapMouse;
        sPointCarried = 0;
        if ((sCarry.frames > 0 || sCarry.click) && now - sCarry.at > sCarry.len) {
            portMenuCarryStop(); /* (a carry no menu read in time: never a click in a menu up later) */
        }
        sLectureClick = 0;
        if (portWinLectureOn()) {
            /* the badge lesson has the Start menu (port/include/port/menu_tap.h): its steps take their presses
               alone; a click or a tap went where no press got out of (a page over the Badges list). The click
               stands for the step's press instead (portMenuLectureClick: win_main.c, msgdrv.c) */
            sLectureClick = sKind == 1;
            if (sKind == 1 && getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
                printf("[menu] a tap or click left alone: the badge lesson has the menu\n");
                fflush(stdout);
            }
            sKind = 0;
            sPointMouse = 0;
            portMenuCarryStop();
        }
        if (sKind == 2 && sCarry.click) {
            /* (the mouse moved on a little while its click is carried in: the click where the mouse is now) */
            sCarry.x = sX;
            sCarry.y = sY;
            if (sCarry.frames > 0) {
                sCarry.frames--;
            }
        } else if (sKind != 0) {
            portMenuCarryStop(); /* (the pointer's own press or a finger's move: the carried one is over) */
        } else if (sCarry.frames > 0 || sCarry.click) {
            /* the click or tap that entered the tab, on its row: over it a few frames (selected, as the mouse
               held there), then the mouse's click (pressed) */
            sKind = sCarry.frames > 0 ? 2 : 1;
            if (sCarry.frames > 0) {
                sCarry.frames--;
            } else {
                sCarry.click = 0;
                sPointMouse = 1;
            }
            sX = sCarry.x;
            sY = sCarry.y;
            sPointCarried = 1;
            if (sKind == 1 && getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
                printf("[menu] the click that entered the tab, carried in: at %.0f, %.0f\n", sX, sY);
                fflush(stdout);
            }
        }
        if (sKind == 1 && !sPointCarried && getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
            printf("[menu] tap at %.0f, %.0f\n", sX, sY);
            fflush(stdout);
        }
    }
    *gx = sX;
    *gy = sY;
    portStartMenuFitIn(gx, gy); /* (the Start menu drawn smaller over its help box: its own units) */
    return sKind;
}

int portMenuPointMouse(void) {
    return !gPortCompanionMenu && sPointMouse;
}

int portMenuCarried(void) {
    return !gPortCompanionMenu && sPointCarried;
}

int portMenuCarryingTap(void) {
    return !gPortCompanionMenu && sPointCarried && !sCarry.click && !sPointMouse;
}

int portMenuLectureClick(void) {
    float gx, gy;
    (void)portMenuPoint(&gx, &gy); /* (this frame's pointer read: sLectureClick) */
    return sLectureClick && sPointFrame == VIGetRetraceCount(); /* (the companion menu's frames: none) */
}

int portMenuClicked(void) {
    float gx, gy;
    if (portWinLectureOn()) {
        /* the badge lesson: a click is its text's A while A is what it asks for (as a pad's A reaches both) */
        return portMenuLectureClick() && portWinLectureClickIsA();
    }
    return portMenuPoint(&gx, &gy) == 1;
}

int portMenuPickRow(int n, const float* rowY, float x0, float x1, float y0, float y1, int cur, int* confirm,
                    const char* what) {
    float gx, gy, best = 0.0f;
    int kind, i, row = -1;
    *confirm = 0;
    portMenuTapZone(x0, y0, x1, y1); /* (a finger's tap there is the window's, even on the touch stick's side) */
    kind = portMenuPoint(&gx, &gy);
    if (kind == 0 || n <= 0 || gx < x0 || gx > x1 || gy < y0 || gy > y1) {
        return -1; /* (a click off the window: nothing, as a controller's A is nothing there) */
    }
    for (i = 0; i < n; i++) { /* the row whose middle is nearest */
        const float d = fabsf(gy - rowY[i]);
        if (row < 0 || d < best) {
            row = i;
            best = d;
        }
    }
    if (kind == 1 && row == cur) {
        *confirm = 1;
    }
    if (kind == 1 && getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
        printf("[menu] %s: tap on row %d (selected: %d)%s\n", what != NULL ? what : "list", row, cur,
               *confirm ? ", chosen" : "");
        fflush(stdout);
    } else if (kind >= 2 && row != cur && getenv("TTYD_INPUT") != NULL) {
        printf("[menu] %s: the pointer over row %d\n", what != NULL ? what : "list", row);
        fflush(stdout);
    }
    return row;
}

int portMenuTapPeek(float* gx, float* gy) {
    if (gPortCompanionMenu || portWinLectureOn()) { /* (the badge lesson: portMenuPoint) */
        return 0;
    }
    if (__atomic_load_n(&sTapPending, __ATOMIC_ACQUIRE) != 1 || VIGetRetraceCount() - sTapFrame > 10) {
        /* (a tap a portMenuPoint read already this frame, earlier in the menu's code: still this frame's to
           take, or the Progress book's tabs never saw a click on them: progress_hub_es / _mouse43) */
        if (sPointFrame == VIGetRetraceCount() && sKind == 1 && !sPointCarried) {
            *gx = sX;
            *gy = sY;
            return 1;
        }
        return 0;
    }
    *gx = sTapX;
    *gy = sTapY;
    return 1;
}

void portMenuTapTake(void) {
    __atomic_store_n(&sTapPending, 0, __ATOMIC_RELEASE);
    if (sPointFrame == VIGetRetraceCount() && sKind == 1) {
        sKind = 0; /* (and the rest of this frame's code doesn't see it either) */
    }
    if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
        printf("[menu] tap taken by the players' bars\n");
        fflush(stdout);
    }
}

/* the places a tap is wanted on with no list up (portMenuTapZone): the frame each was last asked for */
#define TAP_ZONES 24
static struct {
    float x0, y0, x1, y1;
    u32 frame;
    int key; /* (a key's: portMenuKeyZone) */
} sZones[TAP_ZONES];
static int sZoneNext;

static void zoneAsk(float x0, float y0, float x1, float y1, int key) {
    const u32 now = VIGetRetraceCount();
    int i, slot = -1;
    if (x1 <= x0 || y1 <= y0) {
        return;
    }
    for (i = 0; i < TAP_ZONES && slot < 0; i++) { /* (the same place again, else an old one's slot) */
        if (sZones[i].x0 == x0 && sZones[i].y0 == y0 && sZones[i].x1 == x1 && sZones[i].y1 == y1) {
            slot = i;
        }
    }
    for (i = 0; i < TAP_ZONES && slot < 0; i++) {
        if (now - sZones[i].frame >= 3) {
            slot = i;
        }
    }
    if (slot < 0) {
        slot = sZoneNext;
        sZoneNext = (sZoneNext + 1) % TAP_ZONES;
    }
    sZones[slot].x0 = x0;
    sZones[slot].y0 = y0;
    sZones[slot].x1 = x1;
    sZones[slot].y1 = y1;
    sZones[slot].frame = now;
    sZones[slot].key = key;
}

void portMenuTapZone(float x0, float y0, float x1, float y1) {
    zoneAsk(x0, y0, x1, y1, 0);
}

void portMenuKeyZone(float x0, float y0, float x1, float y1) {
    zoneAsk(x0, y0, x1, y1, 1);
}

static int inZone(float nx, float ny, int key) {
    const u32 now = VIGetRetraceCount();
    float gx, gy;
    int i;
    if (gPortCompanionMenu || portReplayActive() || portStateSyncSharedBattle()) {
        return 0;
    }
    pointerAt(nx, ny, &gx, &gy);
    for (i = 0; i < TAP_ZONES; i++) {
        if (now - sZones[i].frame < 3 && (!key || sZones[i].key) && sZones[i].x1 > sZones[i].x0 &&
            gx >= sZones[i].x0 && gx <= sZones[i].x1 && gy >= sZones[i].y0 && gy <= sZones[i].y1) {
            return 1;
        }
    }
    return 0;
}

int portMenuKeyInZone(float nx, float ny) {
    return inZone(nx, ny, 1);
}

int portMenuTapInZone(float nx, float ny) {
    return inZone(nx, ny, 0);
}

/* the presses asked for, applied over the pad's read: B held 2 frames, or
 * the stick tilted 2 frames, then 2 frames of nothing, so each is a new press */
static volatile int sBackPending, sWheelPending, sStartPending, sAbilityPending, sTalkPending, sFieldClickPending;
static volatile int sSwipePending, sDragTaken; /* (a panel's sideways swipe: portMenuSwipe) */
static volatile float sFieldClickX, sFieldClickY; /* (the click on the picture, 0-1: portMenuFieldClick) */
static int sHold, sStick, sStickX;
static unsigned sHoldButton = PAD_BUTTON_B; /* the button the hold presses: B, or Start (portMenuStart) */
static unsigned sInjected;                 /* the B held by the last read (portMenuApplyPad), port 0's */
static volatile unsigned sVirtualHeld[4]; /* the touch controls', by port */

unsigned portMenuVirtualHeld(int port) {
    if (port < 0 || port >= 4) {
        return 0;
    }
    return sVirtualHeld[port] | (port == 0 ? sInjected : 0u);
}

void portMenuSetVirtualHeld(int port, unsigned buttons) {
    int i;
    for (i = 0; i < 4; i++) {
        sVirtualHeld[i] = i == port ? buttons : 0u;
    }
}

void portMenuBack(void) {
    if (portMenuBackOpen()) {
        sBackPending = 1;
    }
}

void portMenuStart(void) {
    if (!portMenuBackOpen() && !portMenuOpen()) {
        sStartPending = 1;
        if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
            printf("[menu] right click in the field: Start\n");
            fflush(stdout);
        }
    }
}

/* --- The partner's field ability by mouse (input parity: every action by controller, keyboard, mouse and touch):
 * a left click on the partner out with Mario (or the Pixl, a PM64 partner drawn in its
 * place: the same party member) and the mouse's side button (X1) in the field press the game's X for port 0, as a
 * controller's X does. A left click anywhere else stays the co-op ping's (ping_pc.c asks portFieldPartnerAt first,
 * so a click on the partner never pings too), a right click Start. */

/* the world point w through the 3D camera: the game's 2D units (608 x 480 about the middle, y up); 0 behind it */
static int fieldProject(const Vec* w, float* gx, float* gy) {
    CameraEntry* camera = camGetPtr(CAMERA_3D);
    float xc, yc, zc;
    if (camera == NULL || camera->projType != GX_PERSPECTIVE || camera->projection[0][0] == 0.0f ||
        camera->projection[1][1] == 0.0f) {
        return 0;
    }
    xc = camera->view[0][0] * w->x + camera->view[0][1] * w->y + camera->view[0][2] * w->z + camera->view[0][3];
    yc = camera->view[1][0] * w->x + camera->view[1][1] * w->y + camera->view[1][2] * w->z + camera->view[1][3];
    zc = camera->view[2][0] * w->x + camera->view[2][1] * w->y + camera->view[2][2] * w->z + camera->view[2][3];
    if (zc > -1.0f) {
        return 0;
    }
    /* (ping_pc.c's unproject, the other way) */
    *gx = ((camera->projection[0][0] * xc + camera->projection[0][2] * zc) / -zc + camera->projection[0][3]) * 304.0f;
    *gy = ((camera->projection[1][1] * yc + camera->projection[1][2] * zc) / -zc + camera->projection[1][3]) * 240.0f;
    if (portViewMirrored()) {
        *gx = -*gx;
    }
    return 1;
}

/* the field partner out with Mario on the picture: its middle's x, its feet's and top's y (the game's 2D units) */
static int fieldPartnerBox(float* x, float* feet, float* top) {
    const PartyEntry* party;
    Vec at;
    float tx;
    if (gp == NULL || gp->inBattle || gp->currentMapName[0] == '\0' || marioGetPtr() == NULL ||
        portMenuOpen() || portMenuBackOpen() || (party = partyGetPtr(marioGetPartyId())) == NULL ||
        party->currentMemberId < 1 || party->currentMemberId > 7) {
        return 0;
    }
    at.x = party->position.x + party->dispOfs.x;
    at.y = party->position.y + party->dispOfs.y;
    at.z = party->position.z + party->dispOfs.z;
    if (!fieldProject(&at, x, feet)) {
        return 0;
    }
    at.y += (party->height > 20.0f ? party->height : 20.0f) * 1.2f;
    return fieldProject(&at, &tx, top);
}

int portFieldPartnerScreen(float* gx, float* gy) {
    float x, feet, top;
    if (!fieldPartnerBox(&x, &feet, &top)) {
        return 0;
    }
    *gx = x;
    *gy = (feet + top) * 0.5f;
    return 1;
}

static int inFieldBox(float nx, float ny, float x, float feet, float top) {
    const float gx = (nx - 0.5f) * 608.0f * portWidescreenEdgeScale();
    const float gy = (0.5f - ny) * 480.0f;
    float half = (top - feet) * 0.5f;
    if (half < 22.0f) {
        half = 22.0f;
    }
    return fabsf(gx - x) <= half && gy >= feet - 10.0f && gy <= top + 10.0f;
}

int portFieldPartnerAt(float nx, float ny) {
    float x, feet, top;
    if (!fieldPartnerBox(&x, &feet, &top)) {
        return 0;
    }
    return inFieldBox(nx, ny, x, feet, top);
}

/* the friendly NPC Mario can talk to now on the picture: its middle's x, its feet's and top's y (the game's 2D units) */
static int fieldTalkNpcBox(float* x, float* feet, float* top) {
    const NpcEntry* npc;
    Vec at;
    float tx;
    if (gp == NULL || gp->inBattle || gp->currentMapName[0] == '\0' || marioGetPtr() == NULL ||
        portMenuOpen() || portMenuBackOpen() || (npc = fbatNpcTalkCheck()) == NULL ||
        (npc->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_NO_DISPLAY))) {
        return 0;
    }
    at = npc->position;
    if (!fieldProject(&at, x, feet)) {
        return 0;
    }
    at.y += (npc->height > 20.0f ? npc->height : 20.0f) * 1.2f;
    return fieldProject(&at, &tx, top);
}

int portFieldTalkNpcAt(float nx, float ny) {
    float x, feet, top;
    if (!fieldTalkNpcBox(&x, &feet, &top)) {
        return 0;
    }
    return inFieldBox(nx, ny, x, feet, top);
}

void portMenuFieldClick(float nx, float ny) {
    sFieldClickX = nx;
    sFieldClickY = ny;
    sFieldClickPending = 1;
}

void portMenuPartnerAbility(void) {
    if (!portMenuBackOpen() && !portMenuOpen()) {
        sAbilityPending = 1;
        if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
            printf("[menu] the mouse's side button in the field: the partner's ability (X)\n");
            fflush(stdout);
        }
    }
}

static int sRightClicks; /* __atomic: every right click so far (portMenuRightClicks) */

int portMenuRightClicks(void) {
    return __atomic_load_n(&sRightClicks, __ATOMIC_SEQ_CST);
}

void portMenuRightClick(void) {
    __atomic_add_fetch(&sRightClicks, 1, __ATOMIC_SEQ_CST);
    if (portMenuBackOpen()) {
        portMenuBack();
    } else {
        portMenuStart();
    }
}

static volatile float sZoneX0, sZoneY0, sZoneX1, sZoneY1;
static volatile u32 sZoneFrame = 0x80000000u;
static volatile int sZoneWheel;

void portMenuWheelZone(float x0, float y0, float x1, float y1) {
    sZoneX0 = x0;
    sZoneY0 = y0;
    sZoneX1 = x1;
    sZoneY1 = y1;
    sZoneFrame = VIGetRetraceCount();
}

int portMenuWheelZoneTake(void) {
    return __atomic_exchange_n(&sZoneWheel, 0, __ATOMIC_SEQ_CST);
}

void portMenuWheel(int notches) {
    if (portMenuOpen() && VIGetRetraceCount() - sZoneFrame < 3 && sTapX >= sZoneX0 && sTapX <= sZoneX1 &&
        sTapY >= sZoneY0 && sTapY <= sZoneY1) {
        /* (the pointer over a place that takes the wheel itself: its notches, not the stick's) */
        __atomic_add_fetch(&sZoneWheel, notches, __ATOMIC_SEQ_CST);
        return;
    }
    if (portMenuOpen()) {
        __atomic_add_fetch(&sWheelPending, notches, __ATOMIC_SEQ_CST);
    }
}

void portMenuSwipeArm(void) {
    sDragTaken = 0;
}

void portMenuDragTake(void) {
    sDragTaken = 1;
}

void portMenuSwipe(int dir) {
    const int log = getenv("TTYD_INPUT") != NULL; /* scripted runs (tests) */
    if (dir == 0 || !portMenuOpen()) {
        return;
    }
    if (sDragTaken) {
        if (log) {
            printf("[menu] a sideways swipe on the panel: its drag was the page's (a bar followed it), no step\n");
            fflush(stdout);
        }
        return;
    }
    sSwipePending = dir < 0 ? -1 : 1;
    if (log) {
        printf("[menu] a sideways swipe on the panel: one step %s\n", dir < 0 ? "left" : "right");
        fflush(stdout);
    }
}

/* A DualSense's or DualShock 4's touchpad (port/settings/features/
 * controller_light.cpp): a finger's move (0-1 across the pad) while a menu is
 * up, the stick tilted against it the next frame, as a phone's list follows
 * the finger: the map pans and the Journal and lists scroll under it. */
static float sPadDX, sPadDY;

void portMenuTouchpad(float dx, float dy) {
    if (portMenuOpen()) {
        sPadDX += dx;
        sPadDY += dy;
    }
}

static s8 touchStick(float d) {
    const float v = d * 1400.0f; /* a tenth of the pad in a frame: the stick all the way */
    return (s8)(v > 127.0f ? 127 : v < -127.0f ? -127 : v);
}

void portMenuApplyPad(PADStatus* pad) {
    if (sHold == 0 && (sPadDX != 0.0f || sPadDY != 0.0f)) {
        const s8 x = touchStick(-sPadDX), y = touchStick(sPadDY); /* (the pad's y grows down, the stick's up) */
        sPadDX = sPadDY = 0.0f;
        if (portMenuOpen() && (x != 0 || y != 0)) {
            pad[0].err = PAD_ERR_NONE;
            pad[0].stickX = x;
            pad[0].stickY = y;
        }
    }
    if (sFieldClickPending) {
        /* (here, on the game's thread: where the partner and talkable NPC are drawn now) */
        sFieldClickPending = 0;
        if (portFieldPartnerAt(sFieldClickX, sFieldClickY)) {
            sAbilityPending = 1;
            if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
                printf("[menu] a click on the partner in the field: its ability (X)\n");
                fflush(stdout);
            }
        } else if (portFieldTalkNpcAt(sFieldClickX, sFieldClickY)) {
            sTalkPending = 1;
            if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
                printf("[menu] a click on a talkable NPC in the field: talk (A)\n");
                fflush(stdout);
            }
        } else if (portSsKerstiAt(sFieldClickX, sFieldClickY)) {
            portSsKerstiAsk(PORT_KERSTI_BY_MOUSE); /* (a click on Kersti: her question, ss_kersti_pc.c) */
        }
    }
    if (sHold == 0) {
        sStickX = 0;
        if (sAbilityPending) {
            sAbilityPending = 0;
            sStick = 0;
            sHold = 8; /* (X held 6 reads: a press every partner's ability takes, Yoshi's mount too) */
            sHoldButton = PAD_BUTTON_X;
        } else if (sTalkPending) {
            sTalkPending = 0;
            sStick = 0;
            sHold = 4; /* (A held 2 reads: a single press, as a controller's A) */
            sHoldButton = PAD_BUTTON_A;
        } else if (sBackPending) {
            sBackPending = 0;
            sWheelPending = 0;
            sSwipePending = 0;
            sStick = 0;
            sHold = 4;
            sHoldButton = PAD_BUTTON_B;
        } else if (sStartPending) {
            sStartPending = 0;
            sStick = 0;
            sHold = 4;
            sHoldButton = PAD_BUTTON_START;
        } else if (sWheelPending != 0) {
            sStick = sWheelPending > 0 ? 127 : -127; /* the wheel up: the stick up */
            __atomic_add_fetch(&sWheelPending, sStick > 0 ? -1 : 1, __ATOMIC_SEQ_CST);
            sHold = 4;
        } else if (sSwipePending != 0) {
            /* a panel's sideways swipe: the stick tilted that way once (a step left or right, as the wheel's up
               or down) */
            sStick = 0;
            sStickX = sSwipePending > 0 ? 127 : -127;
            sSwipePending = 0;
            sHold = 4;
        }
    }
    sInjected = 0;
    if (sHold == 0) {
        return;
    }
    if (sHold-- > 2) {
        pad[0].err = PAD_ERR_NONE;
        if (sStick != 0) {
            pad[0].stickX = 0;
            pad[0].stickY = (s8)sStick;
        } else if (sStickX != 0) {
            pad[0].stickX = (s8)sStickX;
            pad[0].stickY = 0;
        } else if (sHoldButton == PAD_BUTTON_START) {
            pad[0].button |= PAD_BUTTON_START; /* (the mouse's Start: the Start menu, as the game's Start opens it) */
            sInjected = PAD_BUTTON_START;
        } else if (sHoldButton == PAD_BUTTON_X) {
            pad[0].button |= PAD_BUTTON_X; /* (the mouse's partner ability: the game's X) */
            sInjected = PAD_BUTTON_X;
        } else if (sHoldButton == PAD_BUTTON_A) {
            pad[0].button |= PAD_BUTTON_A; /* (the mouse's NPC talk: the game's A) */
            pad[0].analogA = 255;
            sInjected = PAD_BUTTON_A;
        } else {
            pad[0].button |= PAD_BUTTON_B;
            pad[0].analogB = 255;
            sInjected = PAD_BUTTON_B; /* (the game's B, never a controller's moved: portMenuButtons) */
        }
    }
}

/* the list up now, as portMenuTapRow last saw it (tests: portMenuListRowAt) */
static struct {
    u32 frame;
    f32 x, y, width, height, scrollY;
    s32 numItems;
} sList;

int portMenuListRowAt(int k, float* gx, float* gy) {
    if (VIGetRetraceCount() - sList.frame >= 3 || sList.numItems <= 0) {
        return 0;
    }
    if (k < 0) {
        k = sList.numItems - 1;
    }
    if (k >= sList.numItems) {
        return 0;
    }
    *gx = sList.x + 0.5f * sList.width;
    *gy = sList.scrollY + (sList.y - 44.0f - 24.0f * (f32)k);
    /* (a row scrolled out of the list's box: not on the screen) */
    return *gy <= sList.y - 34.0f && *gy >= sList.y - sList.height + 16.0f;
}

int portMenuTapRow(struct WinMgrSelect* sel, struct WinMgrEntry* list) {
    f32 gx, gy;
    s32 i;
    int hover;
    sOpenFrame = VIGetRetraceCount();
    sList.frame = sOpenFrame;
    sList.x = (f32)list->x;
    sList.y = (f32)list->y;
    sList.width = (f32)list->width;
    sList.height = (f32)list->height;
    sList.scrollY = sel->scrollY;
    sList.numItems = sel->numItems;
    /* (a finger's tap on the list is the list's, even on the touch stick's side of the screen) */
    portMenuTapZone((f32)list->x, (f32)(list->y - list->height), (f32)(list->x + list->width), (f32)list->y);
    if (!__atomic_load_n(&sTapPending, __ATOMIC_RELAXED)) {
        return -1;
    }
    hover = __atomic_exchange_n(&sTapPending, 0, __ATOMIC_ACQUIRE) >= 2; /* (a drag points, as a hover) */
    if (VIGetRetraceCount() - sTapFrame > 10) {
        return -1; /* stale */
    }
    gx = sTapX;
    gy = sTapY;
    if (gx < list->x || gx > list->x + list->width || gy > list->y - 34 || gy < list->y - list->height + 16) {
        return -1;
    }
    for (i = 0; i < sel->numItems; i++) {
        const f32 row = sel->scrollY + (f32)(list->y - 44 - i * 24);
        if (gy <= row + 12.0f && gy > row - 12.0f) {
            if (hover && i == sel->cursor) {
                return -1; /* already there: not a confirm */
            }
            if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
                printf("[menu] tap on row %d (selected: %d)\n", (int)i, (int)sel->cursor);
                fflush(stdout);
            }
            return i;
        }
    }
    return -1;
}
