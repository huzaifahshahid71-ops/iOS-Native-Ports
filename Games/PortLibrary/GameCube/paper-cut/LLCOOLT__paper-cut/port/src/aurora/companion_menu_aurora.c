/* The second screen's Start menu: its frame (port/include/port/companion_menu.h,
 * docs/SECOND_SCREEN_MENU.md).
 *
 * Once per game frame, after the game's frame is out and the next one has
 * begun (vi_aurora.c), and while the game's own Start menu is closed, the
 * game's menu code runs once more on a WindowWork of this file's:
 * winRootMain with the second screen's input, then its draws (winRootDisp,
 * the window manager's windows) through a display list of its own, into the
 * frame buffer, which is copied out (GXCopyTex, clearing it as it was) and
 * read back a frame or two later for the presenter.
 *
 * Around it, the game is put back exactly as it was:
 * - its data and bss (the save states' sections, a couple of MB) copied
 *   before and after; the Start menu's own statics are the block swapped for
 *   the second screen's copy (port/companion_section.h), the decoders' kept
 *   (they know the second screen's files from then on);
 * - the audio thread held, the random numbers put back;
 * - its allocations, files, effects, window slots and animation work its own
 *   (the gPortCompanionMenu hooks, port/src/common/companion_menu_pc.c);
 * - nothing reaches the sound (pmario_sound.c) or the game's pad (system.c).
 * $TTYD_COMPANION_AUDIT (Windows) lists what still changes (interp_audit.c).
 *
 * What the menu would change becomes a tap of the second screen
 * (port/companion.h), which the game acts on as input: an item chosen for
 * Mario or a partner, a partner switch. */
#include "port/companion_menu.h"
#include "port/companion.h"
#include "port/companion_dash.h" /* its other view: the dashboard */
#include "port/launcher_back.h"
#include "port/look_hp.h" /* the item menu's targets: every partner, each its own */
#include "port/members.h"
#include "port/mode_leave.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/title_menu.h"
#include "port/together.h"
#include "port/warp_map.h"
#include "port/widescreen.h"
void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (keeps the pointer) */
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>
#include <dolphin/mtx.h>
#include <demo/DEMOPad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "battle/battle.h"
#include "data/item_data.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "driver/windowdrv.h"
#include "manager/filemgr.h"
#include "manager/winmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "sdk/DEMOInit.h"
#include "system.h"
#include "version.h"
#include "win/win_main.h"
#include "win/win_party.h"
#include "win/win_root.h"
#include "win/win_badge.h"
#include "win/win_item.h"
#include "win/win_log.h"
#include "win/win_mario.h"
#include "port/luigi.h" /* the menus' stand-ins: slots of its own (GitHub #87) */
#include "port/spm.h"   /* the Party tab's Pixls: slots of its own too */

size_t portSnapSection(int which, char** start);    /* snapshot_bounds_pc.c */
size_t portCompanionBlock(int which, char** start); /* snapshot_bounds_pc.c */
void portWinSetPtr(WindowWork* w);                  /* win_main.c */
void portAnimWorkInit(AnimationWork* w);            /* animdrv.c */
AnimationWork* portAnimSwapWork(AnimationWork* w);
void portWinMgrWorkInit(WinMgrWork* w);             /* winmgr.c */
WinMgrWork* portWinMgrSwapWork(WinMgrWork* w);
void portCompanionAuditBegin(void);                 /* interp_audit.c: $TTYD_COMPANION_AUDIT */
void portCompanionAuditEnd(void);
void portShotWriteNamed(const char* name, const u8* rgb, u32 w, u32 h); /* shot_aurora.c */
extern s32 entry_n; /* dispdrv.c: the draw list */
extern DispEntry** pSortWork;
extern DispEntry* pDispWork;

#define W PORT_COMPANION_MENU_WIDTH
#define H PORT_COMPANION_MENU_HEIGHT
#define PICTURE_BYTES (W * H * 4)
#define DISP_ENTRIES 256

/* --- the lock: the game thread draws, a presenter's thread reads and taps --- */

static volatile char sLock;

static void lock(void) {
    while (__atomic_test_and_set(&sLock, __ATOMIC_ACQUIRE)) {
    }
}

static void unlock(void) {
    __atomic_clear(&sLock, __ATOMIC_RELEASE);
}

static unsigned char* sPicture; /* RGBA, under the lock (PORT_COMPANION_PICTURE_MAX_BYTES) */
static unsigned sSerial;        /* under the lock */
static int sPicW = W, sPicH = H, sPicDash; /* its size, and whose (under the lock) */
static volatile int sReady;     /* a picture can come (readback works) */
static volatile int sFailed;    /* readback unavailable: the presenter's own panels */

/* the presenter's input, queued */
#define QUEUE 16
#define TOUCH_EVENT (-1) /* a finger's (portCompanionMenuTouch): -1 - its phase */
typedef struct Input {
    int button; /* 0: a tap; TOUCH_EVENT - phase: a finger down, moved, lifted */
    float x, y;
} Input;
static Input sQueue[QUEUE];
static int sQueueHead, sQueueCount;

void portCompanionMenuTouch(int phase, float nx, float ny) {
    lock();
    if (phase == PORT_COMPANION_TOUCH_MOVE && sQueueCount > 0 &&
        sQueue[(sQueueHead + sQueueCount - 1) % QUEUE].button == TOUCH_EVENT - PORT_COMPANION_TOUCH_MOVE) {
        Input* last = &sQueue[(sQueueHead + sQueueCount - 1) % QUEUE]; /* (moves in a row: the last one) */
        last->x = nx;
        last->y = ny;
    } else if (sQueueCount < QUEUE - (phase == PORT_COMPANION_TOUCH_MOVE ? 2 : 0)) {
        /* (a move never takes the last places: a lift always gets in) */
        Input* in = &sQueue[(sQueueHead + sQueueCount++) % QUEUE];
        in->button = TOUCH_EVENT - phase;
        in->x = nx;
        in->y = ny;
    }
    unlock();
}

void portCompanionMenuTap(float nx, float ny) {
    lock();
    if (sQueueCount < QUEUE) {
        Input* in = &sQueue[(sQueueHead + sQueueCount++) % QUEUE];
        in->button = 0;
        in->x = nx;
        in->y = ny;
    }
    unlock();
}

void portCompanionMenuButton(int button) {
    lock();
    if (sQueueCount < QUEUE && button > 0) {
        Input* in = &sQueue[(sQueueHead + sQueueCount++) % QUEUE];
        in->button = button;
        in->x = in->y = 0.0f;
    }
    unlock();
}

static int nextInput(Input* out) {
    int got = 0;
    lock();
    if (sQueueCount > 0) {
        *out = sQueue[sQueueHead];
        sQueueHead = (sQueueHead + 1) % QUEUE;
        sQueueCount--;
        got = 1;
    }
    unlock();
    return got;
}

unsigned portCompanionMenuPictureEx(unsigned char* rgba, int cap, int* width, int* height, int* dash, unsigned* seen) {
    unsigned serial;
    lock();
    serial = sSerial;
    if (width != NULL) {
        *width = sPicW;
    }
    if (height != NULL) {
        *height = sPicH;
    }
    if (dash != NULL) {
        *dash = sPicDash;
    }
    if (serial != 0 && serial != *seen && rgba != NULL && sPicW * sPicH * 4 <= cap) {
        memcpy(rgba, sPicture, (size_t)sPicW * sPicH * 4);
        *seen = serial;
    }
    unlock();
    return serial;
}

unsigned portCompanionMenuPicture(unsigned char* rgba, unsigned* seen) {
    return portCompanionMenuPictureEx(rgba, PICTURE_BYTES, NULL, NULL, NULL, seen);
}

static volatile int sSuspended; /* the graphics guard's watchdog held it (port/gfx_guard.h) */

int portCompanionMenuReady(void) {
    return !sFailed && !sSuspended && sReady;
}

int portCompanionMenuSuspend(int suspend) {
    const int was = sSuspended;
    sSuspended = suspend != 0;
    /* something changed only when it was running (shown, with readback) */
    return sSuspended != was && sSuspended && sReady && !sFailed && portCompanionShowing();
}

/* --- the second screen's menu's own state --- */

typedef struct Block {
    char* at;   /* the game's block */
    size_t size;
    unsigned char* mine;  /* the second screen's copy */
    unsigned char* saved; /* the game's, during a frame (or the sections' copy) */
} Block;

static int sSetUp;      /* 1 set up, -1 can't be */
static Block sSnap[2];  /* data, bss */
static Block sMenu[2];  /* the menu's statics: data, bss */
static Block sKeep[2];  /* the decoders' */
static WindowWork sWork;
static AnimationWork sAnim;
static WinMgrWork sWinMgr;
static DispEntry sDisp[DISP_ENTRIES];
static DispEntry* sSort[DISP_ENTRIES];
static int sOpen;       /* the menu is open (else it opens at the next frame) */
static int sTabSel;     /* the tab it opens at */
static int sBusyFrames; /* frames since the game's own menu closed */
static int sDump;       /* $TTYD_COMPANION_DUMP: its input in the log */
static unsigned sSig;   /* signature() when it opened */
static unsigned sSigSeen; /* signature() last frame, and the frames it has held */
static int sSigSteady;
#define SIG_SETTLE 30   /* frames a changed pouch or map holds before the menu opens again on it */
#define POSES_SPARE 16  /* poses its pool may hold with the menu shut (none, its pages' exits run) */
static int sOpenedOnce;
/* its own menu and journal stand-in slots (luigi_pc.c's state is put back after each frame: GitHub #87) */
static void* sLuigiSlots;
static void* sPixlSlots; /* (its Party tab's Pixls, spm_pixl_party_pc.c's, likewise) */
/* (both with its pose pool, outside the save states: a state loaded keeps the menu's poses and its slots together) */

/* the input this frame */
static unsigned sKeys[8];

/* the poses its own pool holds (its pages' models) */
static int posesUsed(void) {
    int i, n = 0;
    for (i = 0; sAnim.poses != NULL && i < sAnim.totalPoses; i++) {
        n += (sAnim.poses[i].flags & ANIM_POSE_FLAG_USED) != 0;
    }
    return n;
}

static int blockSetUp(Block* b, int which, int menu) {
    b->size = menu ? portCompanionBlock(which, &b->at) : portSnapSection(which, &b->at);
    if (b->size == 0) {
        return 0;
    }
    b->mine = (unsigned char*)malloc(b->size);
    b->saved = (unsigned char*)malloc(b->size);
    return b->mine != NULL && b->saved != NULL;
}

/* The menu's statics as the program started (its first frame starts from
 * them): its data as the image holds it, copied before main; its bss zero. */
static unsigned char* sMenuPristine;
static size_t sMenuPristineSize;

/* Before main: the menu's data as the image holds it. */
__attribute__((constructor)) static void portCompanionMenuEarly(void) {
    char* at;
    const size_t size = portCompanionBlock(0, &at);
    if (size > 0 && sMenuPristine == NULL) {
        sMenuPristine = (unsigned char*)malloc(size);
        if (sMenuPristine != NULL) {
            memcpy(sMenuPristine, at, size);
            sMenuPristineSize = size;
        }
    }
}

static int setUp(void) {
    int i;
    if (sSetUp != 0) {
        return sSetUp > 0;
    }
    sSetUp = -1;
    for (i = 0; i < 2; i++) {
        if (!blockSetUp(&sSnap[i], i, 0) || !blockSetUp(&sMenu[i], i, 1)) {
            printf("[companion] menu: no sections to run it in (off)\n");
            fflush(stdout);
            return 0;
        }
        blockSetUp(&sKeep[i], i + 2, 1);
    }
    if (sMenuPristine == NULL || sMenuPristineSize != sMenu[0].size) {
        printf("[companion] menu: its statics were not kept at start (off)\n");
        fflush(stdout);
        return 0;
    }
    memcpy(sMenu[0].mine, sMenuPristine, sMenu[0].size);
    memset(sMenu[1].mine, 0, sMenu[1].size);
    sLuigiSlots = malloc(portLuigiCompanionSlotsSize());
    sPixlSlots = malloc(portSpmPixlMenuSlotsSize());
    if (sLuigiSlots == NULL || sPixlSlots == NULL) {
        printf("[companion] menu: no room for its stand-ins' slots (off)\n");
        fflush(stdout);
        return 0;
    }
    portLuigiCompanionSlots(sLuigiSlots, -1);
    portSpmPixlMenuSlots(sPixlSlots, -1);
    sSetUp = 1;
    return 1;
}

/* --- entering and leaving its frame --- */

static u32 sRand;
/* the virtual clock ($TTYD_FAST, online): the menu's code reads it (the log's map capture, the
   paper poses' draws: sysWaitDrawSync), each read 1 us on, and the second screen is one player's
   alone; os_time_aurora.c is outside the sections, so put back here */
static s64 sClock;

/* What the menu's code writes in the game's heaps, put back after (each one
 * found with $TTYD_COMPANION_AUDIT): the pouch (its getters cache the boots'
 * and hammer's levels, which battles read), the message windows' textures
 * (GXLoadTexObj notes the texture map in them). */
#define KEEP_MAX 8
static struct {
    void* at;
    size_t size;
    unsigned char* copy;
    size_t cap;
} sKept[KEEP_MAX];
static int sKeptCount;

static void keep(void* at, size_t size) {
    if (at == NULL || size == 0 || sKeptCount == KEEP_MAX) {
        return;
    }
    if (sKept[sKeptCount].cap < size) {
        free(sKept[sKeptCount].copy);
        sKept[sKeptCount].copy = (unsigned char*)malloc(size);
        sKept[sKeptCount].cap = sKept[sKeptCount].copy != NULL ? size : 0;
        if (sKept[sKeptCount].copy == NULL) {
            return;
        }
    }
    sKept[sKeptCount].at = at;
    sKept[sKeptCount].size = size;
    memcpy(sKept[sKeptCount].copy, at, size);
    sKeptCount++;
}

static void keptBack(void) {
    while (sKeptCount > 0) {
        sKeptCount--;
        memcpy(sKept[sKeptCount].at, sKept[sKeptCount].copy, sKept[sKeptCount].size);
    }
}

static void enter(void) {
    int i;
    /* (the mix held, not the device: holding the stream's lock through the whole window, every frame,
       ran the device dry and crackled) */
    salPcMixHold();
    sRand = portRandState();
    sClock = portFastClockGet();
    keep(pouchGetPtr(), sizeof(PouchData));
    if (wakuTexObj != NULL && winTpl != NULL) {
        keep(wakuTexObj, sizeof(GXTexObj) * winTpl->numDescriptors);
    }
    for (i = 0; i < 2; i++) {
        memcpy(sSnap[i].saved, sSnap[i].at, sSnap[i].size);
#if !defined(_WIN32)
        /* elsewhere the menu's block is outside the sections */
        memcpy(sMenu[i].saved, sMenu[i].at, sMenu[i].size);
#endif
        memcpy(sMenu[i].at, sMenu[i].mine, sMenu[i].size);
    }
    gPortCompanionMenu = 1;
    portLuigiCompanionSlots(sLuigiSlots, 1); /* (the game's own are in the copy put back at leave) */
    portSpmPixlMenuSlots(sPixlSlots, 1);
    portWinSetPtr(&sWork);
    portAnimSwapWork(&sAnim);
    portWinMgrSwapWork(&sWinMgr);
    pDispWork = sDisp;
    pSortWork = sSort;
    entry_n = 0;
}

static void leave(void) {
    int i;
    portCompanionFrameEnd();
    gPortCompanionMenu = 0;
    portLuigiCompanionSlots(sLuigiSlots, 0); /* (kept before the game's state is put back over them) */
    portSpmPixlMenuSlots(sPixlSlots, 0);
    for (i = 0; i < 2; i++) {
        memcpy(sMenu[i].mine, sMenu[i].at, sMenu[i].size);
#if defined(_WIN32)
        /* the decoders' block is inside the sections: kept through the copy back */
        if (sKeep[i].size > 0) {
            memcpy(sKeep[i].saved, sKeep[i].at, sKeep[i].size);
        }
        memcpy(sSnap[i].at, sSnap[i].saved, sSnap[i].size);
        if (sKeep[i].size > 0) {
            memcpy(sKeep[i].at, sKeep[i].saved, sKeep[i].size);
        }
#else
        memcpy(sSnap[i].at, sSnap[i].saved, sSnap[i].size);
        memcpy(sMenu[i].at, sMenu[i].saved, sMenu[i].size);
#endif
    }
    keptBack();
    portRandSetState(sRand);
    portFastClockSet(sClock);
    salPcMixRelease();
}

/* --- the menu --- */

/* the item menu's target list (win_item.c state 300, port/look_hp.h's portMemberItemTargets): the partner out
 * first, then every other partner the party holds, each its own (TTYD's, Paper Mario 64's, the Pixls): the
 * target's member (port/members.h), 0 Mario, -1 none now */
static int targetParty(int useTarget) {
    int list[PORT_MEMBER_COUNT];
    int n;
    if (useTarget <= 0) {
        return 0;
    }
    n = portMemberItemTargets(list);
    return useTarget - 1 < n ? list[useTarget - 1] : -1;
}

static void open(int page) {
#if VERSION >= VERSION_US
    static const char* const kLang[] = {"jp", "us", "ge", "fr", "sp", "it"};
#else
    static const char* const kLang[] = {"jp", "us"};
#endif
    const u32 lang = (u32)gp->language < sizeof(kLang) / sizeof(kLang[0]) ? (u32)gp->language : 1;
    memset(&sWork, 0, sizeof(sWork));
    sWork.res = fileAllocf(4, WIN_DIR "%s/win.tpl", getMarioStDvdRoot(), kLang[lang]);
    if (sWork.res == NULL) {
        return;
    }
    if (marioGetPtr()->flags & MARIO_FLAG_IS_8_BIT) {
        sWork.flags |= WIN_FLAG_8BIT_MARIO;
    }
    sWork.menuSel = page; /* -1: at the tab row; 1-4 in that page (a D-pad shortcut handed over) */
    sWork.tabSel = sTabSel;
    sOpen = 1;
}

/* The menu closed (winRootMain's answer): what it chose becomes a tap. */
static void closed(int ret) {
    printf("[companion] menu closed (%d): partner %d (%d of %d), item %d (slot %d, target %d)\n", ret,
           sWork.party.switchRequested, sWork.party.cursor, sWork.party.openCursor, sWork.item.useItem,
           sWork.item.useIdx, sWork.item.useTarget);
    fflush(stdout);
    if (ret == -2 && sWork.party.switchRequested && sWork.party.cursor != sWork.party.openCursor) {
        portCompanionTap(PORT_COMPANION_TAP_PARTNER, sWork.party.partyIds[sWork.party.cursor], 0);
    } else if (ret == -3 && sWork.item.useItem != ITEM_NULL && sWork.item.useItem != ITEM_RAGGED_DIARY) {
        const int party = targetParty(sWork.item.useTarget);
        if (party >= 0) {
            portCompanionTap(PORT_COMPANION_TAP_ITEM_ON, sWork.item.useIdx, party);
        } else {
            portCoopNotice("Not now."); /* (the one it was for isn't in the party now: said, not dropped) */
        }
    } else if (ret == -3 && sWork.item.useItem == ITEM_RAGGED_DIARY) {
        /* the Ragged Diary: the game reads it, as its own menu's -3 starts it (win_main.c) */
        portCompanionTap(PORT_COMPANION_TAP_ASK, PORT_COMPANION_ASK_DIARY, 0);
    }
    /* a choice closes the Start menu: the controller back to the game, as from its own menu */
    portCompanionFocusLeave();
    portLuigiCompanionSlotsFree(); /* (its pages' stand-ins, should a page's exit have left one) */
    portSpmPixlMenuSlotsFree();
    sOpen = 0;
}

/* What the menu's lists are made from: the pouch, the map. */
static unsigned signature(void) {
    const unsigned char* p = (const unsigned char*)pouchGetPtr();
    unsigned h = 2166136261u;
    size_t i;
    for (i = 0; i < sizeof(PouchData); i++) {
        h = (h ^ p[i]) * 16777619u;
    }
    for (i = 0; i < sizeof(gp->currentMapName) && gp->currentMapName[i] != 0; i++) {
        h = (h ^ (unsigned char)gp->currentMapName[i]) * 16777619u;
    }
    return h;
}

/* Opened again: its opening (the tabs dropping in, the page sliding)
 * run through at once, without input, so it looks as it was. */
static void settle(void) {
    static const unsigned kNone[8];
    int i;
    portCompanionMenuSetKeys(kNone);
    portCompanionMenuSetPoint(0, 0.0f, 0.0f);
    for (i = 0; i < 48 && sOpen; i++) {
        sWork.buttonTrg = sWork.buttonRep = sWork.dirTrg = sWork.dirRep = 0;
        if (winRootMain(&sWork) < 0) {
            sOpen = 0;
        }
        entry_n = 0; /* its draw requests (none are drawn) */
    }
}

/* --- touch (the Lab "second_screen_controls": port/companion_menu.h's portCompanionMenuTouch) --- */

#define TAB_ROW_Y 160.0f   /* the tabs' row: above it (185 +- 20, the menu's units) */
#define DRAG_START 14.0f   /* a finger moved this far is a drag, not a tap */
#define DRAG_STEP_Y 34.0f  /* a row's step (the item list's are 38 apart, the badges' 23) */
#define DRAG_STEP_X 110.0f /* a page, a tab or a partner across */
#define CARRY_FRAMES 20    /* a tap carried into the page it opened (its opening slides in meanwhile) */

static struct {
    int down, drag, vertical;
    float sx, sy, lx, ly, acc;
} sTouch;
static int sCarry, sBackCarry;
static float sCarryX, sCarryY;

/* A finger's event, in the menu's units: 1 for a lift without a drag (a tap there). */
static int touchEvent(int phase, float nx, float ny) {
    const float x = (nx - 0.5f) * 608.0f, y = (0.5f - ny) * 480.0f;
    if (phase == PORT_COMPANION_TOUCH_DOWN) {
        memset(&sTouch, 0, sizeof(sTouch));
        sTouch.down = 1;
        sTouch.sx = sTouch.lx = x;
        sTouch.sy = sTouch.ly = y;
        sCarry = sBackCarry = 0; /* (a new finger: what the last tap carried is over) */
        return 0;
    }
    if (!sTouch.down) {
        return 0;
    }
    if (!sTouch.drag && ((x - sTouch.sx) * (x - sTouch.sx) + (y - sTouch.sy) * (y - sTouch.sy)) > DRAG_START * DRAG_START) {
        sTouch.drag = 1;
        sTouch.vertical = (y - sTouch.sy) * (y - sTouch.sy) >= (x - sTouch.sx) * (x - sTouch.sx);
        sTouch.lx = sTouch.sx;
        sTouch.ly = sTouch.sy;
    }
    if (sTouch.drag) {
        sTouch.acc += sTouch.vertical ? y - sTouch.ly : x - sTouch.lx;
        sTouch.lx = x;
        sTouch.ly = y;
    }
    if (phase == PORT_COMPANION_TOUCH_UP) {
        sTouch.down = 0;
        if (sDump) { /* tests */
            printf("[companion] touch: %s at %.0f, %.0f\n", sTouch.drag ? "a drag lifted" : "a tap", x, y);
            fflush(stdout);
        }
        return !sTouch.drag;
    }
    return 0;
}

/* The drag's next step, a frame at a time (1 down the list, 2 up, 3 on, 4 back; 0 none): the list follows the
 * finger, so a finger going up moves on down the list, and one going left turns to the next page. */
static int dragStep(void) {
    const float step = sTouch.vertical ? DRAG_STEP_Y : DRAG_STEP_X;
    if (!sTouch.drag || (sTouch.acc < step && sTouch.acc > -step)) {
        return 0;
    }
    if (sTouch.acc > 0.0f) {
        sTouch.acc -= step;
        return sTouch.vertical ? 1 : 4;
    }
    sTouch.acc += step;
    return sTouch.vertical ? 2 : 3;
}

static void stepKeys(int step) {
    unsigned button = 0, dir = 0;
    /* across: the partners' wheel turns with the stick; elsewhere L and R (the tabs, a list's pages) */
    const int wheel = sWork.active == 12 && sWork.party.mode == 0;
    switch (step) {
    case 1: button = PAD_BUTTON_DOWN, dir = DEMO_STICK_DOWN; break;
    case 2: button = PAD_BUTTON_UP, dir = DEMO_STICK_UP; break;
    case 3: wheel ? (void)(dir = DEMO_STICK_RIGHT) : (void)(button = PAD_TRIGGER_R); break;
    default: wheel ? (void)(dir = DEMO_STICK_LEFT) : (void)(button = PAD_TRIGGER_L); break;
    }
    sKeys[0] |= button;
    sKeys[1] |= button;
    sKeys[2] |= button;
    sKeys[3] |= dir;
    sKeys[4] |= dir;
    sKeys[5] |= dir;
    if (sDump) { /* tests */
        printf("[companion] touch: a drag step (%d)\n", step);
        fflush(stdout);
    }
}

/* A tap's way in (touch mode): on the tab row, a tap on the page below enters it (A) and is carried in (a
 * move at its place, a few frames: the row under it selected, never confirmed); from a page, a tap on the
 * tabs backs out to them (B until the tab row) and then selects the tab under it. Any other press ends it. */
static void carry(int* kind, float* gx, float* gy) {
    if (*kind == 1) {
        sCarry = sBackCarry = 0;
        portCompanionMenuSetCarrying(0);
        if (sWork.active == 10 && *gy < TAB_ROW_Y) {
            sKeys[1] |= PAD_BUTTON_A;
            sCarry = CARRY_FRAMES;
        } else if (sWork.active > 10 && sWork.active < 20 && *gy >= TAB_ROW_Y) {
            sKeys[1] |= PAD_BUTTON_B; /* (the sort menu, if it's up, closes first) */
            sBackCarry = 20;
            *kind = 0;
        } else if (sWork.sortActive &&
                   (*gx < sWork.sortPosX || *gx > sWork.sortPosX + 152.0f || *gy > sWork.sortPosY ||
                    *gy < sWork.sortPosY - 48.0f - 40.0f * sWork.sortNum)) {
            sKeys[1] |= PAD_BUTTON_B; /* a tap beside the sort menu closes it */
            *kind = 0;
        }
        sCarryX = *gx;
        sCarryY = *gy;
        return;
    }
    if (sKeys[1] | sKeys[2] | sKeys[4] | sKeys[5]) {
        sCarry = sBackCarry = 0; /* (another press: the tap's way in is over) */
    }
    portCompanionMenuSetCarrying(0);
    if (sBackCarry > 0) {
        sBackCarry--;
        if (sWork.active != 10) {
            sKeys[1] |= PAD_BUTTON_B;
            return;
        }
        sBackCarry = 0;
        *kind = 2; /* (on the tab row: the tab under it chosen, a step at a time) */
        *gx = sCarryX;
        *gy = sCarryY;
        return;
    }
    if (sCarry > 0) {
        sCarry--;
        *kind = 2;
        *gx = sCarryX;
        *gy = sCarryY;
        portCompanionMenuSetCarrying(1);
    }
}

/* The dashboard's Tattle log (port/companion_dash.h): on the Journal's page, its entries' list up (state 0), the
 * hand put on the Tattle Log's entry (id 4) and A, a few times while the page slides in, until it is open */
#define TATTLE_FRAMES 90
static int sWantTattle;

static void tattleStep(void) {
    int k;
    if (sWantTattle <= 0) {
        return;
    }
    sWantTattle--;
    if (sWork.active != 15) { /* (the Journal's page: its tab id 4 + 11) */
        return;
    }
    if (sWork.log.state != 0) {
        sWantTattle = 0; /* (an entry open: the Tattle Log's, 14) */
        return;
    }
    for (k = 0; k < sWork.log.count; k++) {
        if (sWork.log.menu[k].id == 4) {
            sWork.log.cursor = k;
            sKeys[1] |= PAD_BUTTON_A;
            sKeys[0] |= PAD_BUTTON_A;
            if (sDump) {
                printf("[companion] the Journal's Tattle Log asked for (entry %d)\n", k);
                fflush(stdout);
            }
            return;
        }
    }
}

/* This frame's input for the menu: one of the presenter's at a time, as a
 * press (and its repeat), the way winMain fills them from the pad. */
static void input(void) {
    static const unsigned kPad[] = {0, PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_UP, PAD_BUTTON_DOWN,
                                    PAD_BUTTON_LEFT, PAD_BUTTON_RIGHT, PAD_TRIGGER_L, PAD_TRIGGER_R, PAD_BUTTON_X,
                                    PAD_BUTTON_Y, PAD_TRIGGER_Z};
    static const unsigned kDir[] = {0, 0, 0, DEMO_STICK_UP, DEMO_STICK_DOWN, DEMO_STICK_LEFT, DEMO_STICK_RIGHT,
                                    0, 0, 0, 0, 0};
    Input in;
    float gx = 0.0f, gy = 0.0f;
    int kind = 0, step = 0, i;
    const int touchMode = portCompanionTouchMode();
    unsigned pad[8];
    memset(sKeys, 0, sizeof(sKeys));
    while (nextInput(&in)) {
        if (in.button <= TOUCH_EVENT) {
            /* a finger: a lift without a drag is a tap, a drag steps (dragStep, a step a frame) */
            if (touchEvent(TOUCH_EVENT - in.button, in.x, in.y)) {
                kind = 1;
                gx = (in.x - 0.5f) * 608.0f;
                gy = (0.5f - in.y) * 480.0f;
                break;
            }
            continue;
        }
        if (in.button == 0) {
            kind = 1;
            gx = (in.x - 0.5f) * 608.0f;
            gy = (0.5f - in.y) * 480.0f;
        } else if (in.button < (int)(sizeof(kPad) / sizeof(kPad[0]))) {
            sKeys[0] = sKeys[1] = sKeys[2] = kPad[in.button];
            sKeys[3] = sKeys[4] = sKeys[5] = kDir[in.button];
        }
        break; /* (one press or tap a frame) */
    }
    if (kind == 1 && portCompanionDashBackAt(gx, gy)) {
        /* the plate over the top left: back to the dashboard (port/companion_dash.h) */
        portCompanionDashSetView(1, -1);
        kind = 0;
    }
    step = dragStep();
    if (step != 0) {
        stepKeys(step);
    }
    /* the controller, when it is handed over (port/companion.h): its buttons too */
    if (portCompanionFocusKeys(pad)) {
        for (i = 0; i < 6; i++) {
            sKeys[i] |= pad[i];
        }
        sKeys[6] = pad[6];
        sKeys[7] = pad[7];
        if (sWork.active == 10 && (pad[1] & PAD_BUTTON_B)) {
            portCompanionFocusLeave(); /* B on the tab row: the controller back to the game */
        }
    }
    /* the presenter's B on the tab row too, when it has the controller */
    if (portCompanionFocused() && sWork.active == 10 && (sKeys[1] & PAD_BUTTON_B)) {
        portCompanionFocusLeave();
    }
    /* (with the presenter's buttons too: a click or tap on the page below the tabs enters it and lands on its row,
       as on the game's own Start menu, win_root.c's winRootMouse; the tabs from a page stay touch mode's) */
    if (touchMode || sCarry > 0 || (kind == 1 && sWork.active == 10 && gy < TAB_ROW_Y)) {
        carry(&kind, &gx, &gy);
    }
    tattleStep();
    /* B on the tab row would close it: the second screen's menu stays open; Start never closes it. The presenter's
       B there (not the controller's: that gives the controller back) goes back to the dashboard */
    if (sWork.active == 10 && (sKeys[1] & PAD_BUTTON_B) && !portCompanionFocused()) {
        portCompanionDashSetView(1, -1);
    }
    if (sWork.active == 10) {
        sKeys[1] &= ~(PAD_BUTTON_B | PAD_BUTTON_START);
    }
    sKeys[1] &= ~PAD_BUTTON_START;
    sKeys[2] &= ~PAD_BUTTON_START;
    sWork.buttonTrg = (s32)sKeys[1];
    sWork.buttonRep = (s32)sKeys[2];
    sWork.dirTrg = (s32)sKeys[4];
    sWork.dirRep = (s32)sKeys[5];
    portCompanionMenuSetKeys(sKeys);
    portCompanionMenuSetPoint(kind, gx, gy);
}

static void winDisp(CameraId camId, void* param) {
    (void)param;
    winRootDisp(camId, &sWork);
}

/* the way back to the dashboard, over the menu */
static void backDisp(CameraId camId, void* param) {
    (void)camId;
    (void)param;
    portCompanionDashBackDisp();
}

/* the dashboard (param: nonzero in a battle) */
static void dashDisp(CameraId camId, void* param) {
    (void)camId;
    portCompanionDashDisp(param != NULL);
}

/* --- the picture --- */

static AuroraReadbackStream sStream;
static u8 sCopyId; /* GXCopyTex's dest: only an identifier for Aurora */
/* Every frame the menu draws is copied out and asked for (GitHub #67): readback takes two or three game
 * frames to come back, and asking again only once the last had come (one in flight) held the second
 * screen to a picture every two to three frames, 20-30 a second. Now several are on their way at once,
 * each frame's under its own key, and collect() takes the newest come back (the stream keeps only its
 * latest packet): a picture every game frame. */
static u64 sKey;      /* the last copy asked for */
/* each copy's size and whose (by its key, KEYS_BACK of them): the dashboard's is its own shape */
static struct {
    u16 w, h;
    u8 dash;
} sCopySize[64];
static u64 sGotKey;   /* the last one read back (those before it never come now) */
#define KEYS_BACK 32  /* keys looked for back from the newest (a readback later than this: lost) */
static u8* sTiles;
static char sShotName[64];
/* tests ($TTYD_COMPANION_DUMP): the pictures a second, logged every 5 seconds of game frames */
static unsigned sRateFrames, sRatePictures;

void portCompanionMenuShot(const char* name) {
    snprintf(sShotName, sizeof(sShotName), "%s", name);
}

static void untile(const u8* tex, u8* rgba, u32 w, u32 h) {
    u32 tx, ty, i;
    for (ty = 0; ty < h / 4; ty++) {
        for (tx = 0; tx < w / 4; tx++) {
            const u8* t = tex + (ty * (w / 4) + tx) * 64;
            for (i = 0; i < 16; i++) {
                const u32 x = tx * 4 + (i & 3), y = ty * 4 + (i >> 2);
                u8* o = rgba + (y * w + x) * 4;
                o[0] = t[i * 2 + 1];
                o[1] = t[32 + i * 2];
                o[2] = t[32 + i * 2 + 1];
                o[3] = 0xFF;
            }
        }
    }
}

/* the newest copy come back, read */
static void collect(void) {
    AuroraReadbackDest dest;
    u64 key;
    int found = 0;
    if (sKey == sGotKey) {
        return;
    }
    if (sTiles == NULL) {
        sTiles = (u8*)malloc(PORT_COMPANION_PICTURE_MAX_BYTES);
        if (sTiles == NULL) {
            return;
        }
    }
    for (key = sKey; key > sGotKey && sKey - key < KEYS_BACK && !found; key--) {
        dest.key = key;
        dest.dest = sTiles;
        dest.size = (u32)sCopySize[key % 64].w * sCopySize[key % 64].h * 4;
        dest.found = GX_FALSE;
        found = AuroraReadbackGet(sStream, &dest, 1) && dest.found;
        if (found) {
            sGotKey = key;
        }
    }
    if (found) {
        const u32 w = sCopySize[sGotKey % 64].w, h = sCopySize[sGotKey % 64].h;
        lock();
        if (sPicture == NULL) {
            sPicture = (unsigned char*)malloc(PORT_COMPANION_PICTURE_MAX_BYTES);
        }
        if (sPicture != NULL) {
            untile(sTiles, sPicture, w, h);
            sPicW = (int)w;
            sPicH = (int)h;
            sPicDash = sCopySize[sGotKey % 64].dash;
            sSerial++;
        }
        unlock();
        sRatePictures++;
        if (sShotName[0] != 0 && sPicture != NULL) { /* tests: the picture as a file */
            u8* rgb = (u8*)malloc(w * h * 3);
            u32 i;
            for (i = 0; rgb != NULL && i < w * h; i++) {
                memcpy(rgb + i * 3, sPicture + i * 4, 3);
            }
            if (rgb != NULL) {
                portShotWriteNamed(sShotName, rgb, w, h);
            }
            free(rgb);
            sShotName[0] = 0;
        }
    } else if (sKey - sGotKey >= KEYS_BACK) {
        sGotKey = sKey - KEYS_BACK / 2; /* (lost a while: looked for from the newer ones on) */
    }
}

/* A plain background for the menu: the game draws its own over a capture of
 * the field, which the second screen does without. The purple, or black (the
 * setting "second_screen_bg": an OLED screen, the DS's look, GitHub #67). */
static void background(void) {
    Mtx m;
    const int black = portCompanionBlackBackground();
    const GXColor top = black ? (GXColor){0, 0, 0, 0xFF} : (GXColor){0x3A, 0x2C, 0x5C, 0xFF};
    const GXColor bottom = black ? (GXColor){0, 0, 0, 0xFF} : (GXColor){0x16, 0x12, 0x2A, 0xFF};
    static int sSaid = -1;
    if (sDump && sSaid != black) { /* tests */
        sSaid = black;
        printf("[companion] menu background: %s\n", black ? "black" : "purple");
        fflush(stdout);
    }
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0, 0, 0, 0});
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    PSMTXCopy(camGetPtr(CAMERA_2D)->view, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-400.0f, 300.0f, 0.0f);
    GXColor4u8(top.r, top.g, top.b, top.a);
    GXPosition3f32(400.0f, 300.0f, 0.0f);
    GXColor4u8(top.r, top.g, top.b, top.a);
    GXPosition3f32(400.0f, -300.0f, 0.0f);
    GXColor4u8(bottom.r, bottom.g, bottom.b, bottom.a);
    GXPosition3f32(-400.0f, -300.0f, 0.0f);
    GXColor4u8(bottom.r, bottom.g, bottom.b, bottom.a);
    GXEnd();
}

/* The menu's draws, as camDraw does for each camera (no widescreen: the
 * picture is the game's 4:3), then copied out, the frame buffer cleared as
 * the frame began. */
static void draw(int dash, int battle) {
    GXRenderModeObj* rmode = DEMOGetRenderModeObj();
    AuroraReadbackCopySrc src;
    /* the cameras' widescreen squeeze, left loaded by the game's frame: not
       here (the picture is 4:3), and the game's again after */
    const f32 scaleX = portWidescreenScaleX();
    int id;
    GXSetProjectionScaleX(1.0f);
    if (dash) {
        dispEntry(CAMERA_2D, 250.0f, 0, dashDisp, battle ? (void*)&sWork : NULL);
    } else {
        dispEntry(CAMERA_2D, 250.0f, 0, winDisp, NULL);
        dispEntry(CAMERA_2D, 200.0f, 0, backDisp, NULL); /* (a smaller order: drawn after) */
        winMgrMain(); /* the item list's target windows (its own slots) */
    }
    dispSort();
    GXSetViewport(0.0f, 0.0f, (f32)rmode->fbWidth, (f32)rmode->efbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    {
        CameraEntry* cam = camGetPtr(CAMERA_2D);
        GXSetProjection(cam->projection, cam->projType);
        background();
    }
    for (id = 0; id < CAMERA_MAX; id++) {
        CameraEntry* camera = camGetPtr((CameraId)id);
        int k, any = 0;
        for (k = 0; k < entry_n && !any; k++) {
            any = pSortWork[k]->cameraId == id;
        }
        if (!any) {
            continue;
        }
        camSetCurNo((CameraId)id);
        GXSetViewport(camera->viewport[0], camera->viewport[1], camera->viewport[2], camera->viewport[3],
                      camera->viewport[4], camera->viewport[5]);
        GXSetScissor(camera->scissor[0], camera->scissor[1], camera->scissor[2], camera->scissor[3]);
        GXSetProjection(camera->projection, camera->projType);
        dispDraw((CameraId)id);
    }
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetViewport(0.0f, 0.0f, (f32)rmode->fbWidth, (f32)rmode->efbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetProjectionScaleX(scaleX);
    if (sStream == 0) {
        sStream = AuroraReadbackCreateStream();
    }
    {
        /* the Start menu's 640 x 480; the dashboard's its own shape (port/companion_dash.h: the frame buffer's top
           left, PORT_COMPANION_DASH_PX x _PY, copied at its scale) */
        const u16 sw = dash ? PORT_COMPANION_DASH_PX : W, sh = dash ? PORT_COMPANION_DASH_PY : H;
        const int k = dash ? portCompanionDashCopyScale() : 1;
        GXSetTexCopySrc(0, 0, sw, sh);
        GXSetTexCopyDst((u16)(sw * k), (u16)(sh * k), GX_TF_RGBA8, GX_FALSE);
        GXCopyTex(&sCopyId, GX_TRUE);
        sCopySize[(sKey + 1) % 64].w = (u16)(sw * k);
        sCopySize[(sKey + 1) % 64].h = (u16)(sh * k);
        sCopySize[(sKey + 1) % 64].dash = (u8)(dash != 0);
    }
    {
        /* tests: $TTYD_COMPANION_ONE_IN_FLIGHT=1, as before GitHub #67 (a copy asked for only once the last came
           back), for the before-and-after of the menu fps line */
        static int sOne = -1;
        if (sOne < 0) {
            sOne = getenv("TTYD_COMPANION_ONE_IN_FLIGHT") != NULL && atoi(getenv("TTYD_COMPANION_ONE_IN_FLIGHT")) != 0;
        }
        if (sOne && sKey != sGotKey && sKey - sGotKey < 30) {
            return;
        }
    }
    src.key = ++sKey; /* (every frame: several on their way at once, collect() takes the newest) */
    src.src = &sCopyId;
    if (!AuroraReadbackCaptureCopies(sStream, &src, 1)) {
        if (!sFailed) {
            printf("[companion] menu: no readback on this GPU: the panels instead\n");
            fflush(stdout);
        }
        sFailed = 1;
        sGotKey = sKey;
        return;
    }
}

/* --- the frame --- */

static int wanted(void) {
    static int sForced = -1;
    if (sForced < 0) {
        sForced = getenv("TTYD_COMPANION_MENU") != NULL ? atoi(getenv("TTYD_COMPANION_MENU")) : -1;
    }
    if (sForced == 0 || sFailed || sSuspended) {
        return 0;
    }
    return portCompanionShowing();
}

/* The game lets it run now: the field (Mario himself), the game's own menu
 * closed (and closed a moment: their pictures never mix), no map change. */
static int allowed(void) {
    WindowWork* game;
    MarioWork* mario;
    if (gp == NULL || pouchGetPtr() == NULL || (mario = marioGetPtr()) == NULL || seqCheckSeq()) {
        return 0;
    }
    if (seqGetSeq() != SEQ_GAME || mario->characterId != 0 || portTitleModesHidden()) {
        /* (the title's Modes' hold room, hidden: its menu would be a file nobody sees; it keeps its last
           picture until the mode's own room, port/include/port/title_menu.h) */
        return 0;
    }
    game = winGetPtr();
    if (game != NULL && game->menuState == PORT_WIN_SECOND_SCREEN && portCompanionFocused()) {
        return 1; /* the controller handed to it (port/companion.h): the field held for it */
    }
    if (game == NULL || game->menuState != 0) {
        sBusyFrames = 0;
        return 0;
    }
    return ++sBusyFrames > 2;
}

/* The dashboard's (port/companion_dash.h): the field as the menu's, and a battle too (*battle set), Mario's or
 * not (its page reads the battle's units and the pouch, never the field's Mario). */
static int dashAllowed(int* battle) {
    *battle = 0;
    if (gp == NULL || pouchGetPtr() == NULL || seqCheckSeq()) {
        return 0;
    }
    if (seqGetSeq() == SEQ_BATTLE) {
        sBusyFrames = 0;
        *battle = _battleWorkPointer != NULL;
        return *battle;
    }
    return allowed();
}

/* The dashboard's frame: the presenter's input (a tap, a finger lifted without a drag, a button), then its page
 * drawn. The menu stays as it was meanwhile (its state kept for its own view). */
static void dashFrame(int battle) {
    Input in;
    int tap = 0, button = 0;
    float gx = 0.0f, gy = 0.0f;
    while (nextInput(&in)) {
        if (in.button <= TOUCH_EVENT) {
            if (touchEvent(TOUCH_EVENT - in.button, in.x, in.y)) {
                tap = 1;
                gx = (in.x - 0.5f) * PORT_COMPANION_DASH_UNITS_W;
                gy = (0.5f - in.y) * PORT_COMPANION_DASH_UNITS_H;
                break;
            }
            continue;
        }
        if (in.button == 0) {
            tap = 1;
            gx = (in.x - 0.5f) * PORT_COMPANION_DASH_UNITS_W;
            gy = (0.5f - in.y) * PORT_COMPANION_DASH_UNITS_H;
        } else {
            button = in.button;
        }
        break; /* (one a frame, as the menu's) */
    }
    portCompanionDashMain(battle, tap, gx, gy, button);
    draw(1, battle);
}

static unsigned sFrames, sRanAt; /* its frames counted; the last one it ran */

int portCompanionMenuLive(void) {
    return sRanAt != 0 && sFrames - sRanAt <= 2 && sOpen;
}

void portCompanionMenuFrame(void) {
    static int sTabEnv = -2;
    int ret;
    static int sReserve = -1;
    int want, dash, battle = 0;
    sFrames++;
    collect();
    want = wanted();
    if (want != sReserve) { /* (the audio reserve the menu's holds play from: there before the first) */
        sReserve = want;
        salPcMixReserve(want);
    }
    dash = want && portCompanionDashView();
    if (!want || !(dash ? dashAllowed(&battle) : allowed()) || !setUp()) {
        return;
    }
    if (sTabEnv == -2) { /* tests: the tab it opens at; its input in the log */
        sDump = getenv("TTYD_COMPANION_DUMP") != NULL;
        const char* v = getenv("TTYD_COMPANION_TAB");
        sTabEnv = v != NULL ? atoi(v) : -1;
        if (sTabEnv >= 0) {
            sTabSel = sTabEnv;
        }
    }
    portCompanionAuditBegin();
    enter();
    if (sAnim.poses == NULL) {
        portAnimWorkInit(&sAnim);
        portWinMgrWorkInit(&sWinMgr);
    }
    if (dash) {
        /* the dashboard (port/companion_dash.h): its own page, the menu left as it is */
        dashFrame(battle);
        leave();
        portCompanionAuditEnd();
        sReady = 1;
        return;
    }
    portCompanionDashPicturesFree(); /* (the dashboard's battle pictures: their poses are this pool's too) */
    {
        /* the game's pouch or map changed: the menu's lists are made when it
         * opens, so it opens again (at the tab row, where nothing is lost), once the change has settled (an item
         * got, a battle's coins, a map's first frames: the pouch moves for a while; until then the menu, and its
         * picture, stay as they were) */
        const unsigned sig = signature();
        /* a D-pad shortcut handed the controller over: the menu opened again in its page (from the tab row,
           where nothing is lost; in a page it stays where it is) */
        /* (or the dashboard's Journal or Settings: the menu opened again on that tab, the same way) */
        int asked = portCompanionDashTakePage();
        if (asked == PORT_COMPANION_DASH_PAGE_TATTLE) {
            asked = 4; /* the Journal, then its Tattle Log (input(): its entry chosen, A) */
            sWantTattle = TATTLE_FRAMES;
        }
        const int page = asked >= 1 ? asked : portCompanionFocusPage();
        const int reopen = page >= 1 && page <= (asked >= 1 ? PORT_PAUSE_SETTINGS_TAB : 4);
        if (sig != sSigSeen) {
            sSigSeen = sig;
            sSigSteady = 0;
        } else if (sSigSteady < SIG_SETTLE) {
            sSigSteady++;
        }
        if (sOpen && ((sig != sSig && sSigSteady >= SIG_SETTLE) || reopen) && sWork.active == 10 &&
            sWork.menu[0].state == 100) {
            /* every page's exit, as the menu's own close runs them (win_root.c): the Wardrobe's and Online's
               too (the Wardrobe's 7 partner models were missed here, leaked each time until the menu's pose
               pool ran out and winPartyInit read through NULL: GitHub #83) */
            portWinRootExit(&sWork);
            portLuigiCompanionSlotsFree(); /* (the pick's stand-ins too: GitHub #87) */
            portSpmPixlMenuSlotsFree();    /* (and its Party tab's Pixls) */
            sTabSel = sWork.tabSel;
            sOpen = 0;
            if (sDump) { /* tests: the pool stays as it was each time */
                printf("[companion] menu reopened: poses in use %d of %d\n", posesUsed(), (int)sAnim.totalPoses);
                fflush(stdout);
            }
        }
        if (!sOpen && posesUsed() > POSES_SPARE) {
            /* (never expected now: a page that kept its models; the menu stays shut, its last picture shown,
               rather than open short of models) */
            static int sSaid;
            if (!sSaid) {
                sSaid = 1;
                printf("[companion] menu: its pose pool holds %d after a close (a page kept its models): not opened\n",
                       posesUsed());
                fflush(stdout);
            }
            leave();
            portCompanionAuditEnd();
            return;
        }
        if (!sOpen) {
            open(reopen ? page : -1);
            sSig = sig;
            if (sOpen && sOpenedOnce) {
                settle();
            }
            sOpenedOnce = 1;
        }
    }
    if (sOpen) {
        input();
        ret = winRootMain(&sWork);
        if (sDump && (sKeys[1] != 0 || sWork.buttonTrg != 0)) { /* tests */
            printf("[companion] menu input %x: active %d tab %d, partner %d/%d mode %d\n", sKeys[1], sWork.active,
                   sWork.tabSel, sWork.party.cursor, sWork.party.count, sWork.party.mode);
            fflush(stdout);
        }
        if (portCompanionMenuTakeDrilled() && ret >= 0) {
            /* a page went a level in for the tap (into a list): carried on into it */
            float gx, gy;
            portCompanionMenuPoint(&gx, &gy);
            sCarry = CARRY_FRAMES;
            sCarryX = gx;
            sCarryY = gy;
        }
        if (ret < 0) {
            sTabSel = sWork.tabSel;
            closed(ret);
        }
        sRanAt = sFrames;
        draw(0, 0);
        if (sDump && ++sRateFrames >= 300) {
            /* tests: the second screen's pictures over the last 300 frames the menu ran (60 a second) */
            printf("[companion] menu fps: %.1f pictures a second (%u in %u game frames)\n",
                   sRatePictures * 60.0f / (float)sRateFrames, sRatePictures, sRateFrames);
            fflush(stdout);
            sRateFrames = sRatePictures = 0;
        }
    }
    leave();
    portCompanionAuditEnd();
    sReady = 1;
}

/* --- What the second screen's menu asks for, done by the game (companion_pc.c's portCompanionFieldMore) ---
 *
 * In the game's own frame, at the point its Start menu could open (win_main.c), never in the second
 * screen's: the same calls the Start menu makes, with the same rules (online, replays, modes), a refusal
 * said over the picture. */

static void refused(const char* why) {
    if (why != NULL) {
        printf("[companion] refused: %s\n", why);
        fflush(stdout);
        portCoopNotice(why);
    }
}

int portCompanionPortTap(int kind, unsigned value) {
    switch (kind) {
    case PORT_COMPANION_TAP_FORM:
        portPauseFormTapped(value);
        return 1;
    case PORT_COMPANION_TAP_PICK: {
        const char* why = NULL;
        if (!portTogetherChoose((int)(value >> 16), (int)(value & 0xFFFF), &why)) {
            refused(why);
        }
        return 1;
    }
    case PORT_COMPANION_TAP_YOSHI:
        portWardrobeYoshiSet((int)value);
        return 1;
    case PORT_COMPANION_TAP_ASK:
        if (value == PORT_COMPANION_ASK_LAUNCHER) {
            portLauncherBackSecondScreen();
            return 1;
        }
        if (value == PORT_COMPANION_ASK_LEAVE) {
            /* as the Settings tab's "Leave <mode>" (pause_settings_aurora.c): asked, done once the menu is shut */
            const char* why = portModeLeaveRefusal();
            if (why == NULL) {
                printf("[companion] the mode left\n");
                fflush(stdout);
                portModeLeaveAsk(NULL, 0, NULL);
            }
            refused(why);
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}
