// Pause menu root: the tabs, help text, sort menu and shared window frames, and the sort functions for every list.
#ifdef TARGET_PC
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/results.h"
#include "port/world_entrances.h"
#include "port/labs.h"
#include "port/presets.h"
#include "port/companion_menu.h"
#include "port/badge_numbers.h" /* (Exact numbers, Badge totals: the help turns to their page by itself) */
#include "port/speech.h"
#include "port/tr.h"
#include "port/text_fit.h"
#include "port/ui_boxes.h"
#include "port/ui_kit.h" /* the help box off the touch controls */
#include "port/menu_speed.h"
#include "port/statesync.h"
#include "port/large_text.h"
#include "port/port_text.h"
#include "port/pou.h" /* the Options window over the menu: nothing under it takes input */
#include "port/remake_icons.h" /* the remake's page (Remake menus and windows) */
#include "port/remake_explain.h" /* the help box as the remake's explain window */
#include "port/battlex.h"
#include "wide_x.h"
#endif
#include "version.h"
#include "port_hook.h"

#ifdef TARGET_PC
/* a slide's length in frames, at the player's menu speed (port/include/port/menu_speed.h) */
#define WIN_SLIDE(n) portMenuFrames(FPS_FRAMES(n))
/* and an easing's, the cursor hand's (it trailed the tabs at Instant) */
#define WIN_EASE(n) portMenuEase(FPS_EASE(n))
#else
#define WIN_SLIDE(n) FPS_FRAMES(n)
#define WIN_EASE(n) FPS_EASE(n)
#endif
#ifdef TARGET_PC
#include "port/ui_kit.h" /* the page arrows moved in off the touch controls */
#define WIN_ARROWS_X(x, top, bottom) portUiTouchColumnX(x, top, bottom)
#else
#define WIN_ARROWS_X(x, top, bottom) x
#endif
#include "win/win_main.h"
#include "battle/battle_monosiri.h"
#include "data/item_data.h"
#include "data/mail_data.h"
#include "driver/camdrv.h"
#include "driver/mapdrv.h"
#include "driver/msgdrv.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "system.h"
#include <dolphin/gx.h>
#include "win/win_badge.h"
#include "win/win_item.h"
#include "win/win_log.h"
#include "win/win_mario.h"
#include "win/win_party.h"
#include "libc_decls.h"
#include "addr_word.h"
#include "win/win_root.h"
#include "evt/evt_story.h"
#include <dolphin/pad.h>
#include <demo/DEMOPad.h>

typedef struct WinSortData {
    const char* name;
    void (*func)(WindowWork* wp);
} WinSortData;

static void winMailDisp(WindowWork* wp);
static void winMsgDisp(WindowWork* wp, f32 x, f32 y);
static void winSortGX(WindowWork* wp);

static void sort_1_1_func(WindowWork* wp);
static void sort_1_2_func(WindowWork* wp);
static void sort_2_1_func(WindowWork* wp);
static void sort_2_2_func(WindowWork* wp);
static void sort_3_1_func(WindowWork* wp);
static void sort_3_2_func(WindowWork* wp);
static void sort_3_3_func(WindowWork* wp);
static void sort_4_1_func(WindowWork* wp);
static void sort_4_2_func(WindowWork* wp);
static void sort_4_3_func(WindowWork* wp);
static void sort_5_1_func(WindowWork* wp);
static void sort_5_2_func(WindowWork* wp);
static void sort_5_3_func(WindowWork* wp);
static void sort_6_1_func(WindowWork* wp);
static void sort_6_2_func(WindowWork* wp);
static void sort_7_1_func(WindowWork* wp);
static void sort_7_2_func(WindowWork* wp);
static void sort_7_3_func(WindowWork* wp);
static void sort_8_1_func(WindowWork* wp);
static void sort_8_2_func(WindowWork* wp);

#include "driver/dispdrv.h"
#include "driver/swdrv.h"
#include "mario/mario_party.h"
#include "memory.h"

#if VERSION >= VERSION_JP
void winRootBgDrawDisp(CameraId camId, void* param);
void winRootBgCaptureDisp(CameraId camId, void* param);
#endif

#define WIN_ROOT_ADD_TAB(n)             \
    {                                   \
        WinTab* t = &w->tab[w->tabNum]; \
        t->id = n;                      \
        t->state = 0;                   \
        t->x = t->y = 1000.0f;          \
        t->msg = msg_help[n];           \
        w->tabNum++;                    \
    }

#ifdef TTYD_BACKEND_AURORA
#include "port/menu_buttons.h"
#include "port/player_menu.h"
#include "port/replay.h"
#include "port/cosmetics.h"
#include "port/pause_settings.h"
#include "port/pause_forms.h"
#include "port/versus.h"
#include "port/platform.h"
#include "port/title_menu.h"
#include "port/warp_map.h"
#include "port/menu3.h"
#include "port/gametabs3.h"
/* four more tabs, Paper Cut's Modes (where its Wardrobe was until 0.6.0: port/include/port/menu3.h), Online, Settings
   and Quit's small X: the row a little closer together.
   (The last's slide out keeps the eight-tab row's timing: Quit's X, the ninth, goes with the first frame of it.) */
#define WIN_ROOT_TABS 9

/* The Wardrobe, no longer a tab: its page over the page that asked for it (the Mario tab's Wardrobe..., the Party
   tab's Looks..., a Settings row: portMenu3OpenWardrobe). While it is up winRootMain runs its main and winRootDisp
   draws it in that page's place; B on it comes back to that page, its hand and help as they were. */
static struct {
    int ask;          /* asked for by the page running this frame: opened once that page's main is back */
    char section[48]; /* the section asked for ("": the top) */
    int over;         /* up: the page it is over (WindowWork.active, 11 on), else 0 */
    int ready;        /* this menu took the Wardrobe's models (a row with the Mario tab: portPauseWardrobeInit) */
    f32 helpX, helpY; /* that page's hand, */
    s32 msgItem;      /* and its help, put back as the Wardrobe closes */
    const char* msg;
    const char* msgName;
    int hook;      /* tests (portMenu3TestWardrobe, $TTYD_S3_WARDROBE): asked for the next time the Mario page runs */
    char hookSection[48];
} sWardrobe;

int winMarioS3WardrobeAt(f32 gx, f32 gy); /* (win_mario.c: the point on the Mario page's Wardrobe... key) */

/* A Modes page asked for (portMenu3OpenModes): taken as the menu opens (winRootMain's case 0) or, with the menu
   open, once the page running is back */
static struct {
    int ask;
    int placed; /* this opening: a host's pick in the world put the Settings tab on its row itself (not a Modes page) */
    u32 at; /* the retrace it was asked on (kept ten seconds for a menu that can't open yet) */
    char page[32];
    char row[96];
} sModes;
#define WIN_MODES_KEEP 600u

static const char* winTabName(s32 id) {
    static const char* const kNames[PORT_PAUSE_QUIT_TAB + 1] = {"Mario",    "Party", "Gear",        "Badges", "Journal",
                                                                "Settings", "Modes", "Multiplayer", "Quit"};
    return id >= 0 && id <= PORT_PAUSE_QUIT_TAB ? kNames[id] : "?";
}

void portMenu3OpenWardrobe(const char* section) {
    snprintf(sWardrobe.section, sizeof(sWardrobe.section), "%s", section != NULL ? section : "");
    sWardrobe.ask = 1;
}

int portMenu3WardrobeUp(void) {
    return sWardrobe.over != 0;
}

void portMenu3TestWardrobe(const char* section) {
    snprintf(sWardrobe.hookSection, sizeof(sWardrobe.hookSection), "%s",
             section != NULL && strcmp(section, "top") != 0 ? section : "");
    sWardrobe.hook = 1;
}

int portMenu3ModesTabShown(void) {
    /* (as winRootMain builds the row: not the title's two menus, not a guest's) */
    return portTitleScope() == PORT_TITLE_NONE && (gPortCompanionMenu || !portPlayerMenuGuestTabsOnly());
}

int portMenu3ModesPoll(void) {
    if (sModes.ask && gp->retraceCount - sModes.at > WIN_MODES_KEEP) {
        printf("[s3] modes not opened: the menu could not open in time\n");
        fflush(stdout);
        sModes.ask = 0;
    }
    return sModes.ask;
}

int portMenu3OpenModes(const char* page, const char* row) {
    if (!portMenu3ModesTabShown()) {
        printf("[s3] modes not opened: this menu has no Modes tab\n");
        fflush(stdout);
        return 0;
    }
    snprintf(sModes.page, sizeof(sModes.page), "%s", page != NULL ? page : "");
    snprintf(sModes.row, sizeof(sModes.row), "%s", row != NULL ? row : "");
    sModes.at = gp->retraceCount;
    sModes.ask = 1;
    return 1;
}

/* the Modes tab about to be entered (after portPauseSettingsAsModes(1), before portPauseSettingsInit2, which leaves
   the cursor where this puts it), or its page open already: on the page and row asked for */
static void winModesPut(const char* how) {
    const char* page = sModes.ask && sModes.page[0] != '\0' ? sModes.page : NULL;
    const char* row = sModes.ask && sModes.row[0] != '\0' ? sModes.row : NULL;
    int found = 1;
    if (page != NULL || row != NULL) {
        found = portPauseSettingsModesAt(page, row); /* (a row alone: on its own page) */
    }
    /* ("[s3] modes opened (its tab entered)": the page it had; "... at Battles, Boss rush": the one asked for) */
    printf("[s3] modes opened (%s)%s%s%s%s%s\n", how, page != NULL || row != NULL ? " at " : "",
           page != NULL ? page : "", page != NULL && row != NULL ? ", " : "", row != NULL ? row : "",
           found ? "" : ": not found");
    fflush(stdout);
    sModes.ask = 0;
    sModes.page[0] = '\0';
    sModes.row[0] = '\0';
}
#define WIN_ROOT_TAB_LAST 7
#define WIN_ROOT_TAB_X(w, i) portPauseRowTabX((w), (i))
/* the help box's hand under the selected tab (eight: a small hand below the tab's lower left, off the
   neighbour's word; Quit's small X: just left of it) */
#define WIN_ROOT_HELP_X(w) (WIN_ROOT_TAB_X(w, (w)->tabSel) - winRootHandGap(w))

/* Remake menus and windows: the tabs in the remake's layout (port/include/port/remake_icons.h portRemakeTabsDisp):
   the row's kinds and the game's tab heights; n, or 0 for the game's tabs (not on, or a row without the game's Mario
   tab: the title's lone Settings tab) */
static int winRemakeTabKinds(WindowWork* w, int* kinds, float* ys) {
    s32 i;
    int mario = 0;
    if (w->tabNum <= 0 || w->tabNum > WIN_ROOT_TABS || !portRemakeTabsOn()) {
        return 0;
    }
    for (i = 0; i < w->tabNum; i++) {
        const s32 id = w->tab[i].id;
        kinds[i] = id <= 4                       ? id
                   : id == PORT_PAUSE_SETTINGS_TAB ? 5
                   : id == PORT_PAUSE_MODES_TAB    ? 6 /* (the teal card the Wardrobe's tab had: a word alone) */
                   : id == PORT_PAUSE_QUIT_TAB     ? 8 /* (Quit's small card, its X) */
                                                   : 7;
        ys[i] = w->tab[i].y;
        mario |= id == 0;
    }
    return mario ? w->tabNum : 0;
}

/* tab i's card in the remake's row (2D units: its middle x, half width, top, bottom); 0 the game's tabs */
static int winRemakeTabBox(WindowWork* w, s32 i, float* x, float* hw, float* top, float* bottom) {
    int kinds[WIN_ROOT_TABS];
    float ys[WIN_ROOT_TABS];
    const int n = winRemakeTabKinds(w, kinds, ys);
    return n > 0 && portRemakeTabPlace(n, kinds, i, ys[i], i == w->tabSel, x, hw, top, bottom);
}

/* a tab's word on the remake's card: the game's own tabs' from the remake set's label for their picture (the
   player's language), Paper Cut's as their own tabs say them; the gear card has none */
static const char* winRemakeTabWord(WindowWork* w, s32 id) {
    static const char* const kGame[5] = {"Mario", "Party", "Gear", "Badges", "Journal"};
    if (id >= 0 && id <= 4) {
        TEXDescriptor* pic = TEXGet((TEXPalette*)*w->res->data, id + 1);
        const char* word = pic != NULL && pic->textureHeader != NULL
                               ? portRemakeUiLabel(pic->textureHeader->data, pic->textureHeader->width,
                                                   pic->textureHeader->height, pic->textureHeader->format, NULL)
                               : NULL;
        return word != NULL ? word : portTrGame(kGame[id]);
    }
    if (id == PORT_PAUSE_MODES_TAB) {
        /* (a tab-only word where a language's "Modes" squeezes on the card, as the Multiplayer tab's below) */
        const char* t = portTrGame("Modes tab");
        return strcmp(t, "Modes tab") == 0 ? portTrGame("Modes") : t;
    }
    if (id == PORT_PAUSE_ONLINE_TAB) {
        const char* t = portTrGame("Multiplayer tab");
        return strcmp(t, "Multiplayer tab") == 0 ? portTrGame("Multiplayer") : t;
    }
    if (id == PORT_PAUSE_QUIT_TAB) {
        return "X";
    }
    return NULL;
}
#elif defined(TARGET_PC)
/* The PC headless build: the same tab row as Aurora's (Paper Cut's three tabs there, as places only:
   nothing drawn, not entered), so the menu opens, moves and closes in the same frames on both
   backends (test runs, port/src/headless) */
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/menu3.h"
#define WIN_ROOT_PC_TABS_ONLY 1
/* (port/include/port/menu3.h here: the Modes tab is a place in the row only, nothing opens) */
void portMenu3OpenWardrobe(const char* section) {
    (void)section;
}
int portMenu3WardrobeUp(void) {
    return 0;
}
void portMenu3TestWardrobe(const char* section) {
    (void)section;
}
int portMenu3OpenModes(const char* page, const char* row) {
    (void)page;
    (void)row;
    return 0;
}
int portMenu3ModesPoll(void) {
    return 0;
}
int portMenu3ModesTabShown(void) {
    return 1;
}
#define WIN_ROOT_TABS 9
#define WIN_ROOT_TAB_LAST 7
#define WIN_ROOT_TAB_X(w, i) portPauseRowTabX((w), (i))
#define WIN_ROOT_HELP_X(w) (WIN_ROOT_TAB_X(w, (w)->tabSel) - winRootHandGap(w))
#else
#define WIN_ROOT_TABS 5
#define WIN_ROOT_TAB_LAST 4
#define WIN_ROOT_TAB_X(w, i) ((i) * 105 - 205)
#define WIN_ROOT_HELP_X(w) ((w)->tabSel * 105 - 270)
#endif

#if defined(TTYD_BACKEND_AURORA) || defined(WIN_ROOT_PC_TABS_ONLY)
/* the hand left of the chosen tab, at its middle (winRootDisp), its fingertip on the tab's painted left edge as the
   game's own five tabs have it: from that tab's drawn size (its painted part about 47 of its 108 either side of its
   middle, at the row's scale; Quit's X half of it), the small hand's finger reaching 15 of its size from its middle.
   A row of eight or more: before, a small hand below the tab's lower left pointing at nothing (the owner on an
   iPhone, 11-21: "The hand does not line up with what is selected"); a shorter row: its gap as before */
#define WIN_ROOT_TAB_HAND 0.6f
static f32 winRootHandGap(WindowWork* w) {
    if (w->tabNum >= 8 || w->tab[w->tabSel].id == PORT_PAUSE_QUIT_TAB) {
        return 47.0f * portPauseRowTabScale(w, w->tabSel) - 3.0f + 15.0f * WIN_ROOT_TAB_HAND;
    }
    return w->tabNum >= 7 ? 52.0f : w->tabNum >= 6 ? 60.0f : 65.0f;
}
#endif

#ifdef TARGET_PC
/* on the tab row, L and R step through the tabs as left and right do */
#define WIN_ROOT_TAB_PREV(w) (((w)->dirRep & DEMO_STICK_LEFT) || ((w)->buttonTrg & PAD_TRIGGER_L))
#define WIN_ROOT_TAB_NEXT(w) (((w)->dirRep & DEMO_STICK_RIGHT) || ((w)->buttonTrg & PAD_TRIGGER_R))
#else
#define WIN_ROOT_TAB_PREV(w) ((w)->dirRep & DEMO_STICK_LEFT)
#define WIN_ROOT_TAB_NEXT(w) ((w)->dirRep & DEMO_STICK_RIGHT)
#endif

static void winBgMain(WindowWork* wp);
static void winMsgMain(WindowWork* wp);
static void winSortMain(WindowWork* wp);

#ifdef TARGET_PC
#include "port/menu_tap.h"
#include "port/companion_menu.h"
#include <dolphin/vi.h>

/* the list the mouse was last read on (tests: portWinRowAt) */
static struct {
    s32 n, cols;
    f32 x, y, dx, dy, w;
    u32 frame;
} sWinList;

int portWinMouse(int* cur, int first, int n, float x, float y, float dx, float dy, int cols, float w, float h,
                 const char* sfx) {
    f32 gx;
    f32 gy;
    f32 hx;
    f32 hy;
    s32 k;
    const int kind = portMenuPoint(&gx, &gy);

    sWinList.n = n;
    sWinList.cols = cols > 0 ? cols : 1;
    sWinList.x = x;
    sWinList.y = y;
    sWinList.dx = dx;
    sWinList.dy = dy;
    sWinList.w = w;
    sWinList.frame = VIGetRetraceCount();

    for (k = 0; kind != 0 && k < n; k++) {
        hx = x + (f32)(k % cols) * dx;
        hy = y - (f32)(k / cols) * dy;
        if (gx >= hx && gx <= hx + w && gy <= hy + h / 2.0f && gy > hy - h / 2.0f) {
            if (first + k == *cur) {
                return kind == 1;
            }
            *cur = first + k;
            if (sfx != NULL) {
                psndSFXOn(sfx);
            }
            return 0;
        }
    }
    return 0;
}

/* tests (an input script's "dev click lrow:K", port/src/common/flows_pc.c): row K (from 0) of the list the mouse
   was last read on, in the game's 2D units, while that list still reads it (K below 0 from the end: -1 the last);
   0 otherwise */
int portWinRowAt(int k, float* gx, float* gy) {
    if (k < 0) {
        k += sWinList.n;
    }
    if (VIGetRetraceCount() - sWinList.frame > 2 || k < 0 || k >= sWinList.n) {
        return 0;
    }
    *gx = sWinList.x + (f32)(k % sWinList.cols) * sWinList.dx + sWinList.w / 2.0f;
    *gy = sWinList.y - (f32)(k / sWinList.cols) * sWinList.dy;
    return 1;
}

int portWinMouseIn(float x0, float y0, float x1, float y1) {
    f32 gx;
    f32 gy;
    const int kind = portMenuPoint(&gx, &gy);

    /* (a finger's tap carried in from the tabs goes in too, here and on the second screen: winRootMouse) */
    if ((kind == 1 || (kind == 2 && (portCompanionMenuCarrying() || portMenuCarryingTap()))) && gx >= x0 && gx <= x1 &&
        gy >= y0 && gy <= y1) {
        portCompanionMenuDrilled();
        return 1;
    }
    return 0;
}

int portWinClickIn(float x0, float y0, float x1, float y1) {
    f32 gx;
    f32 gy;

    return portMenuPoint(&gx, &gy) == 1 && gx >= x0 && gx <= x1 && gy >= y0 && gy <= y1;
}

/**
 * The mouse (port/src/common/menu_tap_pc.c) on the tabs, while they have the cursor: the tab under the
 * pointer (100 x 40 about its point) is reached a step of the stick at a time, a click on the cursor's
 * one is A.
 */
static struct {
    s32 count;
    s32 id[WIN_ROOT_TABS];
    f32 x[WIN_ROOT_TABS], y[WIN_ROOT_TABS];
    u32 frame;
} sTabsAt; /* the tabs' places while they have the cursor (tests: portPauseTabAt) */

/* tests (an input script's "dev click tab:ID", port/src/common/flows_pc.c): the Start menu's tab ID's place, in
   the game's 2D units, while its tabs have the cursor; 0 when they don't or it has no such tab */
int portPauseTabAt(int id, float* gx, float* gy) {
    s32 i;
    if (VIGetRetraceCount() - sTabsAt.frame > 2) {
        return 0;
    }
    for (i = 0; i < sTabsAt.count; i++) {
        if (sTabsAt.id[i] == id) {
            *gx = sTabsAt.x[i];
            *gy = sTabsAt.y[i];
            return 1;
        }
    }
    return 0;
}

static struct {
    s32 cursor; /* the tab under the cursor while the tabs have it, else -1 */
    s32 open;   /* the tab whose page is open (its id), else -1 */
    u32 frame;
} sTabState = {-1, -1, 0};

/* tests (the flows' "tab=ID" and "page=ID" checks, port/src/common/flows_pc.c): the Start menu's tab under the
   cursor while the tabs have it, and the tab whose page is open, by id (-1: none); 0 when the menu isn't up */
int portPauseTabState(int* cursor, int* open) {
    if (VIGetRetraceCount() - sTabState.frame > 2) {
        return 0;
    }
    *cursor = sTabState.cursor;
    *open = sTabState.open;
    return 1;
}

#define TAB_PAGE_TOP 160.0f  /* the page below the tabs' row (185 +- 20, the menu's units): the second screen's too */
#define TAB_CARRY_FRAMES 20  /* a click or tap carried into the tab it entered: frames over its row (the page in) */

static void winRootMouse(WindowWork* w) {
    static s32 sTarget = -1;
    f32 gx;
    f32 gy;
    s32 i;
    const int kind = portMenuPoint(&gx, &gy);

    if (!gPortCompanionMenu) {
        sTabState.cursor = w->active == 10 && w->tabSel >= 0 && w->tabSel < w->tabNum ? w->tab[w->tabSel].id : -1;
        sTabState.open = w->active >= 11 && w->active <= PORT_PAUSE_QUIT_TAB + 11 ? w->active - 11 : -1;
        sTabState.frame = VIGetRetraceCount();
    }
    if (w->active == 10 && !gPortCompanionMenu) {
        sTabsAt.count = w->tabNum < WIN_ROOT_TABS ? w->tabNum : WIN_ROOT_TABS;
        for (i = 0; i < sTabsAt.count; i++) {
            sTabsAt.id[i] = w->tab[i].id;
            sTabsAt.x[i] = w->tab[i].x;
            sTabsAt.y[i] = w->tab[i].y;
#ifdef TTYD_BACKEND_AURORA
            {
                /* (the remake's card: its middle) */
                float rx, rw, rt, rb;
                if (winRemakeTabBox(w, i, &rx, &rw, &rt, &rb)) {
                    sTabsAt.x[i] = rx;
                    sTabsAt.y[i] = (rt + rb) / 2.0f;
                }
            }
#endif
        }
        sTabsAt.frame = VIGetRetraceCount();
    }
    if (!gPortCompanionMenu && (w->active == 10 || w->active >= 20)) {
        portMenuCarryStop(); /* (the tabs have the cursor again, or the menu closes: a click carried in is over) */
    } else if (!gPortCompanionMenu && (w->buttonTrg | w->dirTrg) != 0) {
        portMenuCarryStop(); /* (a button or the stick in the tab: the player's own way on) */
    }
    if (w->active != 10) {
        sTarget = -1;
        return;
    }
    for (i = 0; kind != 0 && i < w->tabNum; i++) {
        /* (Quit's small X: its own width; a row of eight or more, each tab half the way to its neighbours, so
           Settings' no longer covers the X's left half: a finger on a phone found it hard to hit) */
        const f32 half = w->tab[i].id == PORT_PAUSE_QUIT_TAB ? 31.0f : w->tabNum >= 8 ? 35.0f : 50.0f;
        int hit = gx >= w->tab[i].x - half && gx <= w->tab[i].x + half && gy <= w->tab[i].y + 20.0f &&
                  gy > w->tab[i].y - 20.0f;
#ifdef TTYD_BACKEND_AURORA
        {
            /* (the remake's cards: the whole card) */
            float rx, rw, rt, rb;
            if (winRemakeTabBox(w, i, &rx, &rw, &rt, &rb)) {
                hit = gx >= rx - rw && gx <= rx + rw && gy <= rt && gy > rb;
            }
        }
#endif
        if (hit) {
            if (i == w->tabSel && sTarget < 0 && kind == 1) {
                w->buttonTrg |= PAD_BUTTON_A;
            }
            sTarget = i;
            break;
        }
    }
    /* a click or tap on the page below the tabs (input parity: as a controller enters it with A, the mouse and a
       finger go straight to the row they point at): the tab entered (A), and the point carried in. The mouse's:
       over the row a few frames (selected, as the mouse held there), then its click (pressed). A finger's: over it
       only (selected; a second tap presses, as on any page's front buttons). Not on the second screen's menu (its
       own carry: companion_menu_aurora.c), nor a click carried in already, nor a page still sliding in, nor a tab
       that A doesn't enter (the Party's with no partner) */
    if (!gPortCompanionMenu && kind == 1 && i >= w->tabNum && !portMenuCarried() && gy < TAB_PAGE_TOP &&
        w->menu[0].state == 100 && !(w->buttonTrg & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START)) &&
        w->tabSel >= 0 && w->tabSel < w->tabNum && !(w->tab[w->tabSel].id == 1 && !w->party.count)
#ifdef WIN_ROOT_PC_TABS_ONLY
        && w->tab[w->tabSel].id < PORT_PAUSE_SETTINGS_TAB
#endif
    ) {
        const int mouse = portMenuPointMouse();
        w->buttonTrg |= PAD_BUTTON_A;
        sTarget = -1;
#ifdef TTYD_BACKEND_AURORA
        if (!mouse && w->tab[w->tabSel].id == 0 && sWardrobe.ready && winMarioS3WardrobeAt(gx, gy)) {
            /* a finger on the Mario page's Wardrobe... key: the tab entered and the Wardrobe opened by the one tap
               (as the mouse's click carried in presses it, and Y on the tab row below: the Wardrobe was a tab of
               its own until 0.6.0, one tap from the menu's opening) */
            portMenu3TestWardrobe("Mario");
            printf("[s3] tabs: wardrobe (by tap)\n");
            fflush(stdout);
            return;
        }
#endif
        portMenuCarry(gx, gy, TAB_CARRY_FRAMES, mouse);
        if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
            printf("[menu] tabs: a %s on the page at %.0f, %.0f enters tab %d, carried in\n", mouse ? "click" : "tap",
                   gx, gy, w->tab[w->tabSel].id);
            fflush(stdout);
        }
        return;
    }
    if (sTarget == w->tabSel) {
        sTarget = -1;
    } else if (sTarget >= 0 && !(w->buttonTrg & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START))) {
        w->dirRep |= (sTarget - w->tabSel + w->tabNum) % w->tabNum * 2 <= w->tabNum ? DEMO_STICK_RIGHT : DEMO_STICK_LEFT;
    }
}
#endif

/**
 * Animates the five tab labels at the top of the menu each frame:
 * on open they drop in one by one (4 frames apart) from y 300 to 185 over 10 frames;
 * states 10-13 (set when the menu closes) slide them back up, rightmost first.
 */
/* (the tabs' one row at 185 everywhere: the touch controls' icon row is at the bottom of the screen, on every phone
   and every orientation ("The start buttons and that panel should always be on the bottom"), so
   nothing at the top for the tabs to give way to; before, on a phone held sideways, the tabs under that row came down
   into a second, staggered row over the pages' headers) */
#define WIN_ROOT_TAB_Y(w) 185.0f

static inline void winRootTabMain(WindowWork* w) {
    s32 i;

    for (i = 0; i < WIN_ROOT_TABS; i++) {
        switch (w->tab[i].state) {
            case 0:
                w->tab[i].x = WIN_ROOT_TAB_X(w, i);
                w->tab[i].y = 300.0f;
                w->tab[i].timer = WIN_SLIDE(i << 2);
                w->tab[i].state++;
                break;
            case 1:
            case 11:
                if (--w->tab[i].timer < 0) {
                    w->tab[i].timer = 0;
                    w->tab[i].state++;
                }
                break;
            case 2:
                w->tab[i].y = intplGetValue(11, 300.0f, WIN_ROOT_TAB_Y(w), w->tab[i].timer++, WIN_SLIDE(10));
                if (w->tab[i].timer > WIN_SLIDE(10)) {
                    w->tab[i].state++;
                }
                break;
#ifdef TARGET_PC
            case 3: /* (in place: following the row's height, touch controls shown or hidden while it is open) */
                w->tab[i].y = WIN_ROOT_TAB_Y(w);
                break;
#endif
            case 10:
                w->tab[i].timer = WIN_SLIDE((WIN_ROOT_TAB_LAST - i) * 4);
                w->tab[i].state++;
                break;
            case 12:
                w->tab[i].y = intplGetValue(11, 180.0f, 300.0f, w->tab[i].timer++, WIN_SLIDE(10));
                if (w->tab[i].timer > WIN_SLIDE(10)) {
                    w->tab[i].state++;
                }
                break;
            case 13:
                break;
        }
    }
}

/**
 * Pause menu state machine, run each frame by winMain (win_main.c).
 * On open it builds the tabs (Mario, Party once Goombella joined, Items,
 * Badges once the badge tutorial is past or a badge is owned, Journal),
 * inits every page and can jump straight into the page in menuSel;
 * then L/R stick switches tabs, A enters the tab's own Main, B/Start closes.
 * Returns 0 while open, then -1 closed, -2 a partner switch was picked, -3 an item was picked to use.
 * The kiosk demo opens straight into Party; from JP on the game frame is captured as the menu's background
 * (texBuf).
 */
#ifdef TARGET_PC
/** Every page's exit, as the menu closing runs them: the one list for the close below and for whoever else shuts a
 * menu it opened (the second screen's, opening again when the pouch or map changed: companion_menu_aurora.c). A page
 * whose exit was missed keeps its models: the Wardrobe's leaked 7 poses a reopen until the pool ran out (GitHub #83). */
void portWinRootExit(WindowWork* w) {
#ifdef TTYD_BACKEND_AURORA
    if (!portTitleOnPages())
#endif
    {
        winMarioExit(w);
        winPartyExit(w);
        winItemExit(w);
        winBadgeExit(w);
        winLogExit(w);
    }
#ifdef TTYD_BACKEND_AURORA
    portPauseWardrobeExit(w);
    portPauseOnlineExit(w);
#endif
}
#endif

#ifdef TTYD_BACKEND_AURORA
/* The page running (w->active, 11 on) asked for the Wardrobe over it this frame (portMenu3OpenWardrobe, from its own
   main, which is back now): opened at the section named, that page's hand and help kept for B. Tests:
   $TTYD_S3_WARDROBE=<section> ("top": none) or portMenu3TestWardrobe ask for it once, the next time the Mario tab's
   page runs (a test that names no row of the Mario tab: the old rows' "wardrobe" tab). */
static void winWardrobeTake(WindowWork* w) {
    static int sEnvRead;
    int found;
    if (!sEnvRead) {
        const char* want = getenv("TTYD_S3_WARDROBE");
        sEnvRead = 1;
        if (want != NULL && want[0] != '\0') {
            portMenu3TestWardrobe(want);
        }
    }
    if (sWardrobe.hook && w->active == 11 && !sWardrobe.over && !gPortCompanionMenu) {
        sWardrobe.hook = 0;
        portMenu3OpenWardrobe(sWardrobe.hookSection[0] != '\0' ? sWardrobe.hookSection : NULL);
    }
    if (!sWardrobe.ask) {
        return;
    }
    sWardrobe.ask = 0;
    if (sWardrobe.over) {
        return; /* (up already) */
    }
    if (!sWardrobe.ready) {
        /* (the title's menu, a guest's: no Mario tab, so no models taken for the Wardrobe's stage) */
        printf("[s3] wardrobe not opened: this menu has no Mario tab\n");
        fflush(stdout);
        return;
    }
    sWardrobe.helpX = w->helpTgtX;
    sWardrobe.helpY = w->helpTgtY;
    sWardrobe.msgItem = w->msgItem;
    sWardrobe.msg = w->msg;
    sWardrobe.msgName = w->msgName;
    sWardrobe.over = w->active; /* (before its help is entered: read aloud by its own rows, not the box's: portSpeakRow) */
    found = portWardrobeAtSection(sWardrobe.section[0] != '\0' ? sWardrobe.section : NULL);
    portPauseWardrobeInit2(w);
    psndSFXOn((const char*)0x20012);
    printf("[s3] wardrobe opened from %s at %s%s\n", winTabName(w->active - 11),
           sWardrobe.section[0] != '\0' ? sWardrobe.section : "its top", found ? "" : " (no such section: its top)");
    fflush(stdout);
}

/* A Modes page asked for with the menu open (portMenu3OpenModes: Settings' Modes link, a Journal page): the Modes
   tab chosen as a step of the stick chooses it (its page in from the right over the one left) and entered, on the
   page and row named. With the Modes tab's page open already: that page and row alone. */
static void winModesGo(WindowWork* w) {
    s32 i, at = -1;
    for (i = 0; i < w->tabNum; i++) {
        if (w->tab[i].id == PORT_PAUSE_MODES_TAB) {
            at = i;
        }
    }
    if (at < 0) {
        printf("[s3] modes not opened: this menu has no Modes tab\n");
        fflush(stdout);
        sModes.ask = 0;
        return;
    }
    sWardrobe.over = 0;
    sWardrobe.ask = 0;
    if (w->active == PORT_PAUSE_MODES_TAB + 11) {
        winModesPut("its page open");
    } else {
        if (w->tabSel != at) {
            psndSFXOn((const char*)0x20032);
            psndSFXOn((const char*)0x20031);
            for (i = 4; i > 0; i--) {
                w->menu[i] = w->menu[i - 1];
            }
            w->menu[0].x = w->menu[0].y = 1000.0f;
            w->menu[0].state = 20;
            w->menu[0].id = PORT_PAUSE_MODES_TAB;
            w->tabSel = at;
        }
        w->active = PORT_PAUSE_MODES_TAB + 11;
        w->flags |= WIN_FLAG_SUBMENU;
        portPauseSettingsAsModes(1);
        winModesPut("the menu open");
        portPauseSettingsInit2(w);
    }
}
#endif

s32 PORT_HOOKABLE(winRootMain)(WindowWork* w) {
    static char* msg_help[] = {
        "msg_menu_mario",
        "msg_menu_nakama",
        "msg_menu_mochimono",
        "msg_menu_badge",
#if defined(TTYD_BACKEND_AURORA) || defined(WIN_ROOT_PC_TABS_ONLY)
        "pc_menu_kiroku",   /* the Journal's, with Y for a hint (port/src/aurora/journal_hint_aurora.c) */
        "pc_menu_settings", /* Paper Cut's Settings (port/src/aurora/pause_settings_aurora.c) */
        "pc_menu_wardrobe", /* Paper Cut's Modes, in the place the Wardrobe's tab had: its tag kept, its words
                               Modes' (port/src/aurora/wardrobe_aurora.c portPauseWardrobeMsg) */
        "pc_menu_online",   /* Paper Cut's Online (port/src/aurora/pause_online_aurora.c) */
        "pc_menu_quit",     /* Paper Cut's Quit (port/src/aurora/pause_quit_aurora.c) */
#else
        "msg_menu_kiroku",
#endif
    };
    s32 x;
    s32 i;
    s32 ret;

#ifdef TARGET_PC
    /* the Options window up over the menu (port/include/port/pou.h: the Gear tab's Item wheel...): the tabs and the
       page under it take no pad, mouse or touch (their mains are not run; the slides and the hand go on below), and
       go on from where they were once it closes */
    const int pou = portPouShowing() && w->active >= 10 && w->active < 20 && !gPortCompanionMenu;
    if (!pou) {
        winRootMouse(w);
    }
    portMenuMark(1); /* the Start menu up: B backs out on every controller (port/include/port/menu_buttons.h) */
    if (pou) {
        /* (held) */
    } else
#endif
    switch (w->active) {
        case 0:
            psndSFXOn((const char*)0x2002A);
            w->tabNum = 0;
#ifdef TTYD_BACKEND_AURORA
            sWardrobe.ask = 0;
            sWardrobe.over = 0;
            sWardrobe.ready = 0;
            sModes.placed = 0;
            portPauseSettingsAsModes(0);
            /* the title menu's (port/include/port/title_menu.h): over the title, no file, Online and
               Settings only; on its temporary file, Settings only (opened on the Modes hub: the title's Modes keeps
               that route, the page and row a mode was picked on and a refusal's words are kept by it,
               pause_settings_aurora.c portPauseSettingsOpenModes; no Modes tab in these rows, as no Wardrobe's) */
            if (portTitleScope() != PORT_TITLE_NONE) {
                if (portTitleScope() == PORT_TITLE_NO_FILE) {
                    WIN_ROOT_ADD_TAB(PORT_PAUSE_ONLINE_TAB);
                    portPauseOnlineInit(w);
                }
                WIN_ROOT_ADD_TAB(PORT_PAUSE_SETTINGS_TAB);
                portPauseSettingsInit(w);
            } else if (!gPortCompanionMenu && portPlayerMenuGuestTabsOnly()) {
                /* a co-op guest's game not playing Mario (its card's Multiplayer..., port/player_menu.h): the bag,
                   the party and the badges are the host's player 1's, so Multiplayer and Settings only */
                WIN_ROOT_ADD_TAB(PORT_PAUSE_ONLINE_TAB);
                portPauseOnlineInit(w);
                WIN_ROOT_ADD_TAB(PORT_PAUSE_SETTINGS_TAB);
                portPauseSettingsInit(w);
                if (portPauseQuitShown()) {
                    WIN_ROOT_ADD_TAB(PORT_PAUSE_QUIT_TAB); /* (Quit: a small X at the row's end) */
                }
            } else
#endif
            {
            WIN_ROOT_ADD_TAB(0);
            if (swByteGet(GSW_STORY_PROGRESS) >= STORY_STG0_07_GOOMBELLA_JOINS || partyChkJoin(1)) {
                WIN_ROOT_ADD_TAB(1);
            }
            WIN_ROOT_ADD_TAB(2);
            if (swByteGet(GSW_STORY_PROGRESS) >= STORY_STG0_17_BADGE_TUTORIAL || pouchGetHaveBadgeCnt()) {
                WIN_ROOT_ADD_TAB(3);
            }
            WIN_ROOT_ADD_TAB(4);
#ifdef TTYD_BACKEND_AURORA
            /* Paper Cut's Modes, Online and Settings, on the second screen's menu too: the same code, with
               its state in the second screen's own block (port/companion_section.h). Modes stands where the
               Wardrobe's tab stood; the Wardrobe's models are still taken here, as the menu opens (its page opens
               over the Mario and Party tabs' and Settings': portMenu3OpenWardrobe). Modes and Multiplayer only while
               something in them is on (port/include/port/presets.h: a Classic setup has the game's own tabs) */
            if (portSetupModesTabShown()) {
                WIN_ROOT_ADD_TAB(PORT_PAUSE_MODES_TAB);
            }
            portPauseWardrobeInit(w);
            sWardrobe.ready = 1;
            if (portSetupMultiplayerTabShown()) {
                WIN_ROOT_ADD_TAB(PORT_PAUSE_ONLINE_TAB);
            }
            portPauseOnlineInit(w);
            WIN_ROOT_ADD_TAB(PORT_PAUSE_SETTINGS_TAB);
            portPauseSettingsInit(w);
            /* Quit: a small X at the row's end, after Settings (a desktop's; port/include/port/pause_settings.h) */
            if (portPauseQuitShown()) {
                WIN_ROOT_ADD_TAB(PORT_PAUSE_QUIT_TAB);
            }
#elif defined(WIN_ROOT_PC_TABS_ONLY)
            WIN_ROOT_ADD_TAB(PORT_PAUSE_MODES_TAB);
            WIN_ROOT_ADD_TAB(PORT_PAUSE_ONLINE_TAB);
            WIN_ROOT_ADD_TAB(PORT_PAUSE_SETTINGS_TAB);
            if (portPauseQuitShown()) {
                WIN_ROOT_ADD_TAB(PORT_PAUSE_QUIT_TAB);
            }
#endif
            }
#ifdef TTYD_BACKEND_AURORA
            {
                /* A menu opening for Modes (a host's pick in the world, a results screen's Back to Modes,
                   portMenu3OpenModes; src/window/win_main.c opens these on the Settings tab's number, or on Modes'
                   own): on its Modes tab, entered below. Not a row asked of the Settings tab, nor a row without the
                   Modes tab (the title's, a guest's: the Settings tab's case below, as before 0.6.0), nor a host's
                   pick that is a Settings row (Remix, the editors: the host put Settings on it itself) */
                int tab = 0;
                for (i = 0; i < w->tabNum; i++) {
                    tab |= w->tab[i].id == PORT_PAUSE_MODES_TAB;
                }
                if (!tab) {
                    if (sModes.ask) {
                        printf("[s3] modes not opened: this menu has no Modes tab\n");
                        fflush(stdout);
                    }
                    sModes.ask = 0;
                } else if (sModes.ask) {
                    w->menuSel = PORT_PAUSE_MODES_TAB;
                } else if (w->menuSel == PORT_PAUSE_MODES_TAB) {
                    /* (opened on the tab's own number: a host's pick or a results screen's, if that is what asked,
                       is taken with it) */
                    (void)portWorldEntranceTakeModes();
                    (void)portResultsModesTake();
                } else if (w->menuSel == PORT_PAUSE_SETTINGS_TAB && !portPauseSettingsOpenAtPoll()) {
                    /* (a host's pick names its page and row with portMenu3OpenModes, port/world_entrances.h) */
                    const int took = portWorldEntranceTakeModes();
                    sModes.placed = took && !sModes.ask;
                    if (sModes.ask || (!took && portResultsModesTake())) {
                        w->menuSel = PORT_PAUSE_MODES_TAB;
                    }
                }
            }
#endif
#if VERSION <= VERSION_DEMO_JP
            {
                s32 j;
                for (j = 0; j < w->tabNum; j++) {
                    if (w->tab[j].id == w->menuSel) {
                        w->tabSel = j;
                    }
                }
            }
#else
            for (i = 0; i < w->tabNum; i++) {
                if (w->tab[i].id == w->menuSel) {
                    w->tabSel = i;
                }
            }
#endif
            for (i = 0; i < 5; i++) {
                w->menu[i].state = -1;
                w->menu[i].x = w->menu[i].y = 1000.0f;
                w->menu[i].id = -1;
            }
            w->menu[0].x = w->menu[0].y = 1000.0f;
            w->menu[0].state = 0;
            w->menu[0].id = w->tab[w->tabSel].id;
            w->msgState = 0;
            w->msgOfsX = w->msgOfsY = 1000.0f;
            w->msg = NULL;
            w->msgName = 0;
            w->lastMsg = NULL;
#ifdef TTYD_BACKEND_AURORA
            if (!portTitleOnPages()) /* (over the title: no file for the game's tabs, its Modes hub's in memory either) */
#endif
            {
            winMarioInit(w);
            winPartyInit(w);
            winItemInit(w);
            winBadgeInit(w);
            winLogInit(w);
            }
            w->helpX = w->helpTgtX = WIN_ROOT_HELP_X(w);
            w->helpY = 300.0f;
            w->helpTgtY = 185.0f;
            w->sortPosX = w->sortTgtX = -1000.0f;
            w->sortPosY = w->sortTgtY = -1000.0f;
            winMsgEntry(w, 0, w->tab[w->tabSel].msg, 0);
            w->active = 10;
            switch (w->menuSel) {
                case 1:
                    winPartyInit2(w);
                    w->active = 12;
                    w->flags |= WIN_FLAG_SUBMENU;
                    break;
                case 2:
                    winItemInit2(w);
                    w->active = 13;
                    w->flags |= WIN_FLAG_SUBMENU;
                    break;
                case 3:
                    winBadgeInit2(w);
                    w->active = 14;
                    w->flags |= WIN_FLAG_SUBMENU;
                    break;
                case 4:
#ifdef TTYD_BACKEND_AURORA
                    portWorldEntranceJournal(w); /* (Frankly's notes: the cursor on the Progress book) */
#endif
                    winLogInit2(w);
                    w->active = 15;
                    w->flags |= WIN_FLAG_SUBMENU;
                    break;
#ifdef TTYD_BACKEND_AURORA
                case PORT_PAUSE_SETTINGS_TAB: { /* an online versus room's start (winMain): straight to the set-up */
                    const int openAt = portPauseSettingsOpenAtPoll(); /* (a row asked for from the field) */
                    portPauseSettingsInit2(w);
                    w->active = PORT_PAUSE_SETTINGS_TAB + 11;
                    w->flags |= WIN_FLAG_SUBMENU;
                    if (openAt) {
                        /* (Init2 opened it on that row: the Pianta Parlor's usher's Box Office) */
                    } else if (portWarpMapOpenIfRequested()) {
                        /* (the full settings page's warp map: port/warp_map.h) */
                    } else if (sModes.placed || portWorldEntranceTakeModes()) {
                        /* (a host's pick in the world that is a Settings row, or in a row without the Modes tab: on
                           its row, port/world_entrances.h. With the tab, a mode's pick was taken above and the menu
                           opens on its Modes tab, the case below) */
                        sModes.placed = 0;
                    } else if (portTitleScope() == PORT_TITLE_TEMP_FILE || portResultsModesTake()) {
                        /* (the title menu's Modes, and a results screen's in a row without the Modes tab: on the
                           Settings tab's Modes hub, as before 0.6.0) */
                        portPauseSettingsOpenModes();
                    } else if (portTitleScope() == PORT_TITLE_NONE) {
                        portPauseOpenPage(&gPortVersusSetupPage, 0);
                    }
                    break;
                }
                case PORT_PAUSE_MODES_TAB: /* Modes asked for (above): its tab entered, on the page and row named */
                    if (w->tab[w->tabSel].id != PORT_PAUSE_MODES_TAB) {
                        break; /* (a row without it) */
                    }
                    portPauseSettingsAsModes(1);
                    winModesPut("the menu opening");
                    portPauseSettingsInit2(w);
                    w->active = PORT_PAUSE_MODES_TAB + 11;
                    w->flags |= WIN_FLAG_SUBMENU;
                    break;
                case PORT_PAUSE_ONLINE_TAB: /* a Start-menu lobby under way (winMain), or the title menu's Online (port/include/port/title_menu.h): on its page */
                    portPauseOnlineInit2(w);
                    w->active = PORT_PAUSE_ONLINE_TAB + 11;
                    w->flags |= WIN_FLAG_SUBMENU;
                    break;
#endif
            }
            if (gp->flags & GLOBAL_FLAG_KIOSK) {
                w->tabNum = 0;
                WIN_ROOT_ADD_TAB(1);
                winPartyInit2(w);
                w->active = 12;
                w->tabSel = 0;
            }
#if VERSION >= VERSION_JP
#ifdef TARGET_PC
            /* the second screen's menu: its picture has a background of its own, the field stays on */
            if (gPortCompanionMenu) {
                w->texBuf = NULL;
                w->texBufValid = 0;
                break;
            }
#endif
            w->texBuf = smartAlloc(GXGetTexBufferSize(gp->fbWidth, gp->efbHeight, GX_TF_RGB565, GX_FALSE, 0), 1);
            w->texBufValid = 0;
#ifdef TARGET_PC
            if (w->texBuf) {
                dispEntry(CAMERA_2D, 1000.0f, 0, winRootBgCaptureDisp, w);
            }
#else
            dispEntry(CAMERA_2D, 1000.0f, 0, winRootBgCaptureDisp, w);
#endif
#endif
            break;
        case 10:
#ifdef TARGET_PC
            /* an online guest joined with this menu up: it closes, as B here does (port/statesync.h) */
            if (!gPortCompanionMenu && portStateSyncMenuCloseWanted() && w->menu[0].state == 100) {
                w->active = 20;
                break;
            }
#endif
#ifdef TTYD_BACKEND_AURORA
            if (sModes.ask && w->menu[0].state == 100) {
                winModesGo(w); /* (a Modes page asked for with the tabs up: portMenu3OpenModes) */
                break;
            }
            if ((w->buttonTrg & PAD_BUTTON_Y) && !(w->buttonTrg & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START)) &&
                w->tab[w->tabSel].id == 0 && w->menu[0].state == 100 && sWardrobe.ready && !gPortCompanionMenu &&
                portDressUpOn()) {
                /* the Mario tab under the hand: Y is its page's "{Y} Wardrobe..." key from here (win_mario.c): the
                   tab entered as A enters it, the Wardrobe over it the next frame (winWardrobeTake) */
                portMenu3TestWardrobe("Mario");
                printf("[s3] tabs: wardrobe (by Y)\n");
                fflush(stdout);
                w->buttonTrg |= PAD_BUTTON_A;
            }
#endif
            if (w->buttonTrg & (PAD_BUTTON_B | PAD_BUTTON_START)) {
                if (w->menu[0].state == 100) {
                    w->active = 20;
                }
#ifdef TTYD_BACKEND_AURORA
            } else if ((w->buttonTrg & PAD_BUTTON_Y) && w->tab[w->tabSel].id == 4) {
                /* the Journal: where the story goes next (port/src/aurora/journal_hint_aurora.c) */
                psndSFXOn((const char*)0x20012);
                winMsgEntry(w, 0, "pc_menu_hint", 0);
#endif
            } else if (w->buttonTrg & PAD_BUTTON_A) {
                if (w->tab[w->tabSel].id == 1 && !w->party.count) {
                    break;
                }
#ifdef WIN_ROOT_PC_TABS_ONLY
                if (w->tab[w->tabSel].id >= PORT_PAUSE_SETTINGS_TAB) {
                    break; /* (Paper Cut's tabs: Aurora's) */
                }
#endif
                psndSFXOn((const char*)0x20012);
                w->active = w->tab[w->tabSel].id + 11;
                switch (w->tab[w->tabSel].id) {
                    case 0:
                        winMarioInit2(w);
                        break;
                    case 1:
                        winPartyInit2(w);
                        break;
                    case 2:
                        winItemInit2(w);
                        break;
                    case 3:
                        winBadgeInit2(w);
                        break;
                    case 4:
                        winLogInit2(w);
                        break;
#ifdef TTYD_BACKEND_AURORA
                    case PORT_PAUSE_SETTINGS_TAB:
                        portPauseSettingsAsModes(0);
                        portPauseSettingsInit2(w);
                        break;
                    case PORT_PAUSE_MODES_TAB: /* (the Settings tab's page machinery, on the Modes pages) */
                        portPauseSettingsAsModes(1);
                        winModesPut("its tab entered");
                        portPauseSettingsInit2(w);
                        break;
                    case PORT_PAUSE_ONLINE_TAB:
                        portPauseOnlineInit2(w);
                        break;
                    case PORT_PAUSE_QUIT_TAB:
                        portPauseQuitInit2(w);
                        break;
#endif
                }
#if VERSION >= VERSION_US
            } else if (WIN_ROOT_TAB_PREV(w) && w->menu[0].state == 100) {
#else
            } else if (WIN_ROOT_TAB_PREV(w)) {
#endif
                psndSFXOn((const char*)0x20032);
                psndSFXOn((const char*)0x20031);
                w->tabSel--;
                if (w->tabSel < 0) {
                    w->tabSel = w->tabNum - 1;
                }
                for (i = 4; i > 0; i--) {
                    w->menu[i] = w->menu[i - 1];
                }
                w->menu[0].x = w->menu[0].y = 1000.0f;
                w->menu[0].state = 30;
                w->menu[0].id = w->tab[w->tabSel].id;
                w->helpTgtX = WIN_ROOT_HELP_X(w);
                winMsgEntry(w, 0, w->tab[w->tabSel].msg, 0);
#if VERSION >= VERSION_US
            } else if (WIN_ROOT_TAB_NEXT(w) && w->menu[0].state == 100) {
#else
            } else if (WIN_ROOT_TAB_NEXT(w)) {
#endif
                psndSFXOn((const char*)0x20032);
                psndSFXOn((const char*)0x20031);
                w->tabSel++;
                if (w->tabSel >= w->tabNum) {
                    w->tabSel = 0;
                }
                for (i = 4; i > 0; i--) {
                    w->menu[i] = w->menu[i - 1];
                }
                w->menu[0].x = w->menu[0].y = 1000.0f;
                w->menu[0].state = 20;
                w->menu[0].id = w->tab[w->tabSel].id;
                w->helpTgtX = WIN_ROOT_HELP_X(w);
                winMsgEntry(w, 0, w->tab[w->tabSel].msg, 0);
            }
            break;
        case 100:
#if VERSION >= VERSION_US
            if (w->menu[0].state == 100) {
#elif defined(TARGET_PC)
            /* PC port: JP's menu[tabSel] fit its five tabs, but menu has five slots and Paper Cut adds tabs 5-7
             * (Settings, Wardrobe, Online). Past the fifth, read the entry that just slid in, as US does. */
            if (w->menu[w->tabSel < (s32)(sizeof(w->menu) / sizeof(w->menu[0])) ? w->tabSel : 0].state == 100) {
#else
            if (w->menu[w->tabSel].state == 100) {
#endif
                w->active = 10;
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
#ifdef TTYD_BACKEND_AURORA
        case PORT_PAUSE_SETTINGS_TAB + 11:
        case PORT_PAUSE_MODES_TAB + 11:
        case PORT_PAUSE_ONLINE_TAB + 11:
        case PORT_PAUSE_QUIT_TAB + 11:
#endif
#ifdef TTYD_BACKEND_AURORA
            if (sWardrobe.over) {
                /* the Wardrobe over this page (port/include/port/menu3.h): its main in the page's place, with Paper
                   Cut's buttons and Start as its tab had them (below); B: back to the page, its hand and help as
                   they were, the page's own main again from the next frame */
                const s32 trg = w->buttonTrg, rep = w->buttonRep;
                if ((trg & PAD_BUTTON_START) && !portPauseStartTaken()) {
                    ret = -2;
                } else {
                    w->buttonTrg = (s32)portMenuButtons(0, (unsigned)trg);
                    w->buttonRep = (s32)portMenuButtons(0, (unsigned)rep);
                    ret = portPauseWardrobeMain(w);
                    w->buttonTrg = trg;
                    w->buttonRep = rep;
                }
                if (ret == -1) {
                    printf("[s3] wardrobe closed: back to %s\n", winTabName(sWardrobe.over - 11));
                    fflush(stdout);
                    sWardrobe.over = 0;
                    w->helpTgtX = sWardrobe.helpX;
                    w->helpTgtY = sWardrobe.helpY;
                    winMsgEntry(w, sWardrobe.msgItem, sWardrobe.msg, sWardrobe.msgName);
                    ret = 0;
                } else if (ret == -2) {
                    sWardrobe.over = 0;
                }
            } else
#endif
            switch (w->active) {
#ifdef TTYD_BACKEND_AURORA
                /* Paper Cut's tabs: A, B, X and Y as the controller's own confirm, back and third
                 * (port/include/port/menu_buttons.h); the game's tabs keep the game's */
                case PORT_PAUSE_SETTINGS_TAB + 11:
                case PORT_PAUSE_MODES_TAB + 11:
                case PORT_PAUSE_ONLINE_TAB + 11:
                case PORT_PAUSE_QUIT_TAB + 11: {
                    const s32 trg = w->buttonTrg, rep = w->buttonRep;
                    if ((trg & PAD_BUTTON_START) && !portPauseStartTaken()) {
                        /* Start closes the Start menu from here too, as from the game's tabs (not a text
                         * field's OK, a row's question, a key being asked for: port/pause_settings.h) */
                        ret = -2;
                        break;
                    }
                    w->buttonTrg = (s32)portMenuButtons(0, (unsigned)trg);
                    w->buttonRep = (s32)portMenuButtons(0, (unsigned)rep);
                    /* (the Modes tab: the Settings tab's page machinery, portPauseSettingsAsModes(1) while it is
                       the tab chosen) */
                    ret = w->active == PORT_PAUSE_SETTINGS_TAB + 11 || w->active == PORT_PAUSE_MODES_TAB + 11
                              ? portPauseSettingsMain(w)
                          : w->active == PORT_PAUSE_QUIT_TAB + 11 ? portPauseQuitMain(w)
                                                                  : portPauseOnlineMain(w);
                    w->buttonTrg = trg;
                    w->buttonRep = rep;
                    break;
                }
#endif
                case 11:
                    ret = winMarioMain(w);
                    break;
                case 12:
                    ret = winPartyMain(w);
                    break;
                case 13:
                    ret = winItemMain(w);
                    break;
                case 14:
                    ret = winBadgeMain(w);
                    break;
                case 15:
                    ret = winLogMain(w);
                    break;
            }
#ifdef TTYD_BACKEND_AURORA
            if (ret == -1 && w->active == PORT_PAUSE_MODES_TAB + 11) {
                printf("[s3] modes left: back to the tabs\n");
                fflush(stdout);
            }
            if (ret == 0) {
                winWardrobeTake(w); /* (the page asked for the Wardrobe over it: portMenu3OpenWardrobe) */
                if (sModes.ask) {
                    winModesGo(w); /* (or for a Modes page: portMenu3OpenModes) */
                } else if (w->active == PORT_PAUSE_SETTINGS_TAB + 11 && portPauseSettingsOnModes()) {
                    /* the Settings tab's page went to a Modes page by itself (the search's Go there on a mode's
                       row, a path asked from the field): the Modes tab is the one lit from here, as wherever the
                       Modes pages show; the page, its row and its panel stay as they are (no second entering) */
                    s32 at = -1;
                    for (i = 0; i < w->tabNum; i++) {
                        if (w->tab[i].id == PORT_PAUSE_MODES_TAB) {
                            at = i;
                        }
                    }
                    if (at >= 0) {
                        for (i = 4; i > 0; i--) {
                            w->menu[i] = w->menu[i - 1];
                        }
                        w->menu[0].x = w->menu[0].y = 1000.0f;
                        w->menu[0].state = at > w->tabSel ? 20 : 30;
                        w->menu[0].id = PORT_PAUSE_MODES_TAB;
                        w->tabSel = at;
                        w->active = PORT_PAUSE_MODES_TAB + 11;
                        portPauseSettingsTakeAsModes();
                    }
                }
            } else {
                sWardrobe.ask = 0; /* (the page left in the same frame: nothing opens over it) */
            }
#endif
            if ((gp->flags & GLOBAL_FLAG_KIOSK) && ret == -1) {
                ret = -2;
            }
            if (ret == -1) {
                w->helpTgtX = WIN_ROOT_HELP_X(w);
                w->helpTgtY = 185.0f;
                w->active = 10;
                winMsgEntry(w, 0, w->tab[w->tabSel].msg, 0);
                w->flags &= ~WIN_FLAG_SUBMENU;
            } else if (ret == -2) {
                w->active = 20;
                w->flags &= ~WIN_FLAG_SUBMENU;
            }
            break;
        case 20:
            psndSFXOn((const char*)0x2002B);
            for (i = 0; i < w->tabNum; i++) {
                w->tab[i].state = 10;
            }
            for (i = 0; i < 5; i++) {
                w->menu[i].state = 10;
            }
            w->msgState = 10;
#if VERSION >= VERSION_JP
#ifdef TARGET_PC
            if (!gPortCompanionMenu)
#endif
            {
                N_mapDispOn();
                camDispOn(CAMERA_3D);
            }
#endif
            w->active++;
            break;
        default:
#if VERSION >= VERSION_JP
            if (w->texBuf) {
                smartFree(w->texBuf);
                w->texBuf = NULL;
                w->texBufValid = 0;
            }
#endif
            w->active++;
            if (w->active > 50) {
#ifdef TARGET_PC
                portWinRootExit(w);
#else
                winMarioExit(w);
                winPartyExit(w);
                winItemExit(w);
                winBadgeExit(w);
                winLogExit(w);
#endif
                if (w->party.switchRequested && w->party.cursor != w->party.openCursor) {
                    return -2;
                }
                if (w->item.useItem) {
                    return -3;
                }
                return -1;
            }
            break;
    }

#ifdef TTYD_BACKEND_AURORA
    /* the Settings tab's page machinery serves two tabs (port/include/port/menu3.h): the Modes pages while the Modes
       tab is the one chosen (its page shown under the tabs, or entered), Settings' own while any other is. And
       while the Modes page is still in view under the next tab's page sliding in over it (never Settings': a tab
       stands between them), so it is drawn as itself until it is covered */
    if (w->active >= 10 && w->active < 20 && w->tabSel >= 0 && w->tabSel < w->tabNum) {
        portPauseSettingsAsModes(w->tab[w->tabSel].id == PORT_PAUSE_MODES_TAB ||
                                 (w->tab[w->tabSel].id != PORT_PAUSE_SETTINGS_TAB && w->menu[0].state != 100 &&
                                  w->menu[1].state == 100 && w->menu[1].id == PORT_PAUSE_MODES_TAB));
    }
#endif
    winRootTabMain(w);

    winBgMain(w);
    winMsgMain(w);
#ifdef TTYD_BACKEND_AURORA
    if (!portTitleOnPages())
#endif
    {
    winMarioMain2(w);
    winPartyMain2(w);
    winItemMain2(w);
    winBadgeMain2(w);
    winLogMain2(w);
    }
    winSortMain(w);

    if (w->active < 20) {
        if (w->flags & WIN_FLAG_SUBMENU) {
            w->helpX += (w->helpTgtX - w->helpX) / WIN_EASE(4.0f);
            w->helpY += (w->helpTgtY - w->helpY) / WIN_EASE(4.0f);
        } else {
            w->helpX += (w->helpTgtX - w->helpX) / WIN_EASE(4.0f);
            w->helpY += ((w->helpTgtY + (w->tab[w->tabSel].y - 185.0f)) - w->helpY) / WIN_EASE(4.0f);
        }
    } else if (w->helpY > 180.0f) {
#ifdef TTYD_BACKEND_AURORA
        /* a Paper Cut page opened straight from the field (a guest's card's Multiplayer..., the title's pages):
           the hand rides in on its page; eased to the row's place alone it stood over the field a few frames
           before the page slid in */
        if (w->active >= PORT_PAUSE_SETTINGS_TAB + 11 && (u32)w->menu[0].state <= 1) {
            w->helpX = w->helpTgtX + w->menu[0].x;
        } else
#endif
        w->helpX += (w->helpTgtX - w->helpX) / WIN_EASE(4.0f);
        w->helpY += ((w->helpTgtY + (w->tab[w->tabSel].y - 185.0f)) - w->helpY) / WIN_EASE(4.0f);
    } else {
        w->helpX += ((w->helpTgtX + w->menu[0].x) - w->helpX) / WIN_EASE(4.0f);
        w->helpY += (w->helpTgtY - w->helpY) / WIN_EASE(4.0f);
    }
    w->helpX += __fabs(2.0f * (f32)sin(gp->retraceCount / 8.0f));
    w->sortPosX += (w->sortTgtX - w->sortPosX) / WIN_EASE(4.0f);
    w->sortPosY += (w->sortTgtY - w->sortPosY) / WIN_EASE(4.0f);
#if VERSION >= VERSION_JP
#ifdef TARGET_PC
    if (!gPortCompanionMenu)
#endif
    dispEntry(CAMERA_2D, 1000.0f, 0, winRootBgDrawDisp, w);
#endif
    return 0;
}

#if VERSION <= VERSION_DEMO_JP
// FAKE: stand-in for a function the linker stripped; codegen runs bottom-up, so
// its 185.0f and 180.0f land in .sdata2 ahead of winRootMain's 1000.0f, as in the demo.
void winRootStrippedPool(f32* f) {
    f[0] = 185.0f;
    f[1] = 180.0f;
}
#else
// FAKE: the same stripped-function stand-in for the retail builds, where the pooled pair is 185.0f and 1000.0f.
void winRootStrippedPool(f32* f) {
    f[0] = 185.0f;
    f[1] = 1000.0f;
}
#endif

static inline void winTabDisp(WindowWork* wp);

#ifdef TARGET_PC
/* The Start menu fitted over the help box on a short screen (a phone held sideways): the touch
 * controls' icon row stays along the bottom middle and the help box stands up off it (winMsgDisp,
 * portPauseHelpLift), and the tabs and the pages above it are drawn a little smaller and higher, so the box never
 * covers a page (the Mario page's stats, the Party page's moves) and the page's bottom sits just over it, as at
 * 16:9. The box itself keeps its size. The tabs' top (215) goes up to just under the picture's top; the rest
 * scales about it. Pointing (portMenuPoint) and the tests' taps (portFlowsGameToWindow) go through the same fit
 * over the box's top. */
extern float portPauseHelpLift;
extern u32 portPauseHelpLiftAt;
#define WIN_FIT_TOP 215.0f    /* the tabs' top */
#define WIN_FIT_BOTTOM -130.0f /* the help box's top at 100 %, where the pages end */
static f32 sWinFitS = 1.0f, sWinFitT = WIN_FIT_TOP, sWinFitAbove = 1000.0f;
static u32 sWinFitAt;

static int winFitCompute(void) {
    /* (never fitted: the help box is not lifted for the touch controls any more) */
    const f32 lift = 0.0f;
    f32 top;
    if (lift <= 0.0f || gPortCompanionMenu) {
        return 0;
    }
    top = portUiSafeTop() - 6.0f;
    top = top > WIN_FIT_TOP + 20.0f ? WIN_FIT_TOP + 20.0f : top < WIN_FIT_TOP ? WIN_FIT_TOP : top;
    sWinFitT = top;
    sWinFitS = (top - (WIN_FIT_BOTTOM + lift + 2.0f)) / (WIN_FIT_TOP - WIN_FIT_BOTTOM);
    sWinFitAbove = WIN_FIT_BOTTOM + lift;
    if (sWinFitS >= 1.0f) {
        return 0;
    }
    sWinFitAt = gp->retraceCount;
    return 1;
}

int portStartMenuFitOn(void) {
    (void)sWinFitAt; /* (no fitted Start menu: content never moves for the touch controls) */
    return 0;
}

/* a point on the picture (2D units) to the fitted menu's own, or back; only over the help box's top (identities
   now: the menu is never fitted) */
void portStartMenuFitIn(float* gx, float* gy) {
    if (portStartMenuFitOn() && *gy > sWinFitAbove) {
        *gx = *gx / sWinFitS;
        *gy = WIN_FIT_TOP + (*gy - sWinFitT) / sWinFitS;
    }
}

void portStartMenuFitOut(float* gx, float* gy) {
    if (portStartMenuFitOn()) {
        const f32 x = *gx * sWinFitS, y = sWinFitT + (*gy - WIN_FIT_TOP) * sWinFitS;
        if (y > sWinFitAbove) {
            *gx = x;
            *gy = y;
        }
    }
}

static Mtx sWinFitSaved;
static int sWinFitSet;
static void winFitBegin(int on) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    Mtx m, t;
    if (!on || sWinFitSet) {
        return;
    }
    PSMTXCopy(cam->view, sWinFitSaved);
    sWinFitSet = 1;
    PSMTXTrans(m, 0.0f, sWinFitT, 0.0f);
    PSMTXScale(t, sWinFitS, sWinFitS, 1.0f);
    PSMTXConcat(m, t, m);
    PSMTXTrans(t, 0.0f, -WIN_FIT_TOP, 0.0f);
    PSMTXConcat(m, t, m);
    PSMTXConcat(sWinFitSaved, m, cam->view);
}
static void winFitEnd(void) {
    if (sWinFitSet) {
        PSMTXCopy(sWinFitSaved, camGetPtr(CAMERA_2D)->view);
        sWinFitSet = 0;
    }
}

/* the same for a page's own drawing outside winRootDisp (the Tattle log's card, win_log.c's monosiri_disp): fitted
   with the menu while it is, put back after */
void portStartMenuFitBegin(void) {
    winFitBegin(portStartMenuFitOn());
}

void portStartMenuFitEnd(void) {
    winFitEnd();
}

/* a scissor box set on the screen's 608 x 480 (x, y its top left) for a page drawn fitted: fitted with it (the
   scissor is the screen's, which the menu's view does not move: winHakoGX's cells showed past their box) */
void portStartMenuFitScissor(float* x, float* y, float* w, float* h) {
    if (sWinFitSet) {
        const f32 top = sWinFitT + ((240.0f - *y) - WIN_FIT_TOP) * sWinFitS;
        *x = 304.0f + (*x - 304.0f) * sWinFitS;
        *y = 240.0f - top;
        *w *= sWinFitS;
        *h *= sWinFitS;
    }
}

/* the help box's top (2D units, as last drawn) in the pages' own units (the fitted menu's when it is fitted); 0
   when no help box is up */
static f32 sPortHelpTop;
static u32 sPortHelpTopAt;
int portPauseHelpTopPage(float* y) {
    if (gp->retraceCount - sPortHelpTopAt > 2u) {
        return 0;
    }
    *y = sPortHelpTop;
    if (portStartMenuFitOn()) {
        *y = WIN_FIT_TOP + (*y - sWinFitT) / sWinFitS;
    }
    return 1;
}
#endif

/**
 * Draws the whole pause menu for winDisp (win_main.c):
 * the open pages back to front (menu slots 4..0, skipping ones covered by a fully slid-in page or sliding out),
 * then the tabs, mail window, help box, sort menu and the bobbing cursor hand with its shadow.
 * From JP on the hand is hidden while a book is open (flags 0x8000).
 */
void PORT_HOOKABLE(winRootDisp)(s32 camId, WindowWork* wp) {
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    s32 i;
    s32 state;
#ifdef TTYD_BACKEND_AURORA
    /* A replay (recording and playing): the game's font takes two of the game's random numbers a
       letter (fontmgr.c), and the port's tabs show what differs between the machines (the
       settings only one has, each one's menu language): the random numbers put back as they were
       once the menu is drawn */
    /* and in lockstep (test runs, $TTYD_FAST): the menu's pages and help differ between the backends
       (Paper Cut's tabs are Aurora's), so a run plays the same on both */
    const int keepRand = portReplayActive() || portTitleScope() != PORT_TITLE_NONE || portLockstep();
    const u32 rand = keepRand ? portRandState() : 0;
#elif defined(WIN_ROOT_PC_TABS_ONLY)
    const int keepRand = portLockstep();
    const u32 rand = keepRand ? portRandState() : 0;
#endif

    if (wp->active) {
#ifdef TARGET_PC
        const int fit = winFitCompute(); /* (the tabs and pages over the help box on a short screen) */
#endif
#ifdef TTYD_BACKEND_AURORA
        {
            /* Remake menus and windows: the field dimmed behind the remake's pages, coming in with the tabs */
            int kinds[WIN_ROOT_TABS];
            float ys[WIN_ROOT_TABS];
            if (winRemakeTabKinds(wp, kinds, ys) > 0) {
                portRemakeMenuDim((300.0f - ys[0]) / 115.0f);
            }
        }
#endif
#ifdef TARGET_PC
        winFitBegin(fit);
#endif
        for (i = 4; i >= 0; i--) {
            state = wp->menu[i].state;
            if (state == -1) {
                continue;
            }
            if (i > 0 && wp->menu[i - 1].state == 100) {
                continue;
            }
            if (i > 0 && (u32)(state - 10) <= 1) {
                continue;
            }
#ifdef TTYD_BACKEND_AURORA
            if (i == 0 && sWardrobe.over) {
                /* the Wardrobe over the chosen tab's page (port/include/port/menu3.h): drawn in its place */
                portPauseWardrobeDisp(camId, wp, i);
                continue;
            }
#endif
            switch (wp->menu[i].id) {
                case 0:
                    winMarioDisp(camId, wp, i);
                    break;
                case 1:
                    winPartyDisp(camId, wp, i);
                    break;
                case 2:
                    winItemDisp(camId, wp, i);
                    break;
                case 3:
                    winBadgeDisp(camId, wp, i);
                    break;
                case 4:
                    winLogDisp(camId, wp, i);
                    break;
#ifdef TTYD_BACKEND_AURORA
                case PORT_PAUSE_SETTINGS_TAB:
                case PORT_PAUSE_MODES_TAB:
                    /* one page machinery for both (port/include/port/menu3.h), serving one tab's pages at a time
                       (winRootMain keeps it on Modes' while that page is under the next tab's sliding in): a page
                       left under another that the machinery is not serving now (Settings' under Modes', opened from
                       its Modes key) is not drawn as the other's pages, it goes at once */
                    if (i > 0 && portPauseSettingsIsModes() != (wp->menu[i].id == PORT_PAUSE_MODES_TAB)) {
                        break;
                    }
                    portPauseSettingsDisp(camId, wp, i);
                    break;
                case PORT_PAUSE_ONLINE_TAB:
                    portPauseOnlineDisp(camId, wp, i);
                    break;
                case PORT_PAUSE_QUIT_TAB:
                    portPauseQuitDisp(camId, wp, i);
                    break;
#endif
            }
        }
        winTabDisp(wp);
        winMailDisp(wp);
#ifdef TARGET_PC
        winFitEnd(); /* (the help box at its own size and place) */
#endif
        winMsgDisp(wp, wp->msgOfsX, wp->msgOfsY);
#ifdef TARGET_PC
        winFitBegin(fit); /* (the sort list and the hand with the pages) */
#endif
        winSortGX(wp);
#if VERSION >= VERSION_JP
        if (!(wp->flags & WIN_FLAG_BOOK_OPEN))
#endif
        {
            f32 handX = wp->helpX;
#ifdef TTYD_BACKEND_AURORA
            /* a Paper Cut page opened straight from the field (a guest's card's Multiplayer..., the title's
               pages): the hand only on its page, riding in with it; before, it dropped onto the row's place over
               the bare field for a few frames while the page was still to come (r21, r25 online_diag_page) */
            if (wp->menuSel >= PORT_PAUSE_SETTINGS_TAB && wp->menu[0].id == wp->menuSel &&
                (u32)(wp->menu[0].state + 1) <= 2) {
                if (wp->menu[0].state == -1 || wp->menu[0].x >= 1000.0f) {
                    handX = 10000.0f; /* (no page yet: off the picture) */
                } else if (handX < wp->helpTgtX + wp->menu[0].x) {
                    handX = wp->helpTgtX + wp->menu[0].x;
                }
            }
#endif
#ifdef TTYD_BACKEND_AURORA
            {
                /* (on a row of eight tabs: a small hand under the chosen tab's lower left, pointing at it, on
                   no label: between the tabs, 74 apart, it still touched both words; a page's own size else,
                   the keyboards' small one at the key) */
                const f32 page = portPauseHandScaleTake();
                const f32 turn = portPauseHandTurnTake(); /* (a page's hand turned: the Settings strip's, pointing up) */
                /* (the tabs with the cursor, or the hand still at their height: a tab dropped under a phone's touch
                   controls sits below 180, and its hand was the page's full one, over its word) */
                const int row8 = wp->tabNum >= 8 && (wp->active == 10 || wp->helpY > 180.0f);
                /* (the remake's tabs: none on the tab row, the chosen card hangs lower instead) */
                int kinds[WIN_ROOT_TABS];
                float ys[WIN_ROOT_TABS];
                const int remakeRow = wp->active == 10 && winRemakeTabKinds(wp, kinds, ys) > 0;
                const f32 hs = remakeRow ? 0.0f : row8 ? WIN_ROOT_TAB_HAND : page;
                /* (at the tab's middle, which hangs a little below its label's line: helpY follows the tab drawn,
                   wherever it is drawn) */
                const f32 hy = row8 ? wp->helpY - 3.0f : wp->helpY;
                if (hs > 0.0f && turn != 0.0f && !row8) {
                    winTexInit((TEXPalette*)*wp->res->data);
                    winTexSetRot(0, (Vec){2.0f * hs + handX, hy - 2.0f * hs, 0.0f}, (Vec){hs, hs, 1.0f}, (GXColor){0x00, 0x00, 0x00, 0x80}, turn);
                    winTexSetRot(0, (Vec){handX, hy, 0.0f}, (Vec){hs, hs, 1.0f}, white, turn);
                } else if (hs > 0.0f) { /* (0: a page with nothing to point at, the lines pages: no hand) */
                    winTexInit((TEXPalette*)*wp->res->data);
                    winTexSet(0, (Vec){2.0f * hs + handX, hy - 2.0f * hs, 0.0f}, (Vec){hs, hs, 1.0f}, (GXColor){0x00, 0x00, 0x00, 0x80});
                    winTexSet(0, (Vec){handX, hy, 0.0f}, (Vec){hs, hs, 1.0f}, white);
                }
            }
#else
            winTexInit((TEXPalette*)*wp->res->data);
            winTexSet(0, (Vec){2.0f + handX, wp->helpY - 2.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0x00, 0x00, 0x00, 0x80});
            winTexSet(0, (Vec){handX, wp->helpY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
#endif
        }
#ifdef TARGET_PC
        winFitEnd();
#endif
    }
#if defined(TTYD_BACKEND_AURORA) || defined(WIN_ROOT_PC_TABS_ONLY)
    if (keepRand) {
        portRandSetState(rand);
    }
#endif
}

/** Draws the tab labels at their animated positions; the selected tab is white, the others grey. */
static inline void winTabDisp(WindowWork* wp) {
    s32 i;

#ifdef TTYD_BACKEND_AURORA
    {
        /* Remake menus and windows: the remake's cards (port/src/aurora/remake_labels_aurora.c) */
        int kinds[WIN_ROOT_TABS];
        float ys[WIN_ROOT_TABS];
        const char* words[WIN_ROOT_TABS];
        const int n = winRemakeTabKinds(wp, kinds, ys);
        if (n > 0) {
            for (i = 0; i < n; i++) {
                words[i] = winRemakeTabWord(wp, wp->tab[i].id);
            }
            portRemakeTabsDisp(n, kinds, words, ys, wp->tabSel);
            return;
        }
    }
#endif
    for (i = 0; i < wp->tabNum; i++) {
        GXColor c;
        if (wp->tabSel == i) {
            c = (GXColor){0xFF, 0xFF, 0xFF, 0xFE};
        } else {
            c = (GXColor){0x80, 0x80, 0x80, 0xFE};
        }
#ifdef TTYD_BACKEND_AURORA
        {
            const f32 s = portPauseRowTabScale(wp, i);
            if (wp->tab[i].id == PORT_PAUSE_QUIT_TAB) {
                portPauseQuitTabDisp(wp, wp->tab[i].x, wp->tab[i].y, s, c);
                continue;
            }
            if (wp->tab[i].id == PORT_PAUSE_SETTINGS_TAB) {
                portPauseSettingsTabDisp(wp, wp->tab[i].x, wp->tab[i].y, s, c);
                continue;
            }
            if (wp->tab[i].id == PORT_PAUSE_MODES_TAB) {
                /* (the Modes tab, painted teal where the Wardrobe's was: pause_settings_aurora.c paints the tab the
                   Wardrobe had, with its word) */
                portPauseWardrobeTabDisp(wp, wp->tab[i].x, wp->tab[i].y, s, c);
                continue;
            }
            if (wp->tab[i].id == PORT_PAUSE_ONLINE_TAB) {
                portPauseOnlineTabDisp(wp, wp->tab[i].x, wp->tab[i].y, s, c);
                continue;
            }
            winTexInit_x2((TEXPalette*)*wp->res->data);
            winTexSet_x2(wp->tab[i].id + 1, 0xB2, (Vec){wp->tab[i].x, wp->tab[i].y, 0.0f}, (Vec){s, s, 1.0f}, c);
        }
#else
#ifdef WIN_ROOT_PC_TABS_ONLY
        if (wp->tab[i].id >= PORT_PAUSE_SETTINGS_TAB) {
            continue; /* (Paper Cut's: drawn on Aurora) */
        }
#endif
        winTexInit_x2((TEXPalette*)*wp->res->data);
        winTexSet_x2(wp->tab[i].id + 1, 0xB2, (Vec){wp->tab[i].x, wp->tab[i].y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, c);
#endif
    }
}

/**
 * Slides each open page (menu[0..4]) per frame:
 * 0/1 in from the right on open (16 frames), 10/11 out on close,
 * 20/21 and 30/31 in from the right or left on a tab change (24 frames), 40/41 out to the left.
 * 100 = settled, -1 = off.
 */
static void winBgMain(WindowWork* wp) {

    s32 i;

    for (i = 0; i < 5; i++) {
        switch (wp->menu[i].state) {
            case 0:
                wp->menu[i].x = 800.0f;
                wp->menu[i].y = 0.0f;
                wp->menu[i].timer = 0;
                wp->menu[i].state++;
                break;
            case 1:
                wp->menu[i].x = intplGetValue(11, 800.0f, 0.0f, wp->menu[i].timer++, WIN_SLIDE(16));
                if (wp->menu[i].timer > WIN_SLIDE(16)) {
                    wp->menu[i].state = 100;
                }
                break;
            case 10:
                wp->menu[i].y = 0.0f;
                wp->menu[i].timer = 0;
                wp->menu[i].state++;
                break;
            case 11:
                wp->menu[i].x = intplGetValue(11, 0.0f, 800.0f, wp->menu[i].timer++, WIN_SLIDE(16));
                if (wp->menu[i].timer > WIN_SLIDE(16)) {
                    wp->menu[i].state = -1;
                }
                break;
            case 20:
                wp->menu[i].y = 0.0f;
                wp->menu[i].timer = 0;
                wp->menu[i].state++;
                break;
            case 21:
                wp->menu[i].x = intplGetValue(11, 640.0f, 0.0f, wp->menu[i].timer++, WIN_SLIDE(24));
                if (wp->menu[i].timer > WIN_SLIDE(24)) {
                    wp->menu[i].state = 100;
                }
                break;
            case 30:
                wp->menu[i].y = 0.0f;
                wp->menu[i].timer = 0;
                wp->menu[i].state++;
                break;
            case 31:
                wp->menu[i].x = intplGetValue(11, -640.0f, 0.0f, wp->menu[i].timer++, WIN_SLIDE(24));
                if (wp->menu[i].timer > WIN_SLIDE(24)) {
                    wp->menu[i].state = 100;
                }
                break;
            case 40:
                wp->menu[i].y = 0.0f;
                wp->menu[i].timer = 0;
                wp->menu[i].state++;
                break;
            case 41:
                wp->menu[i].x = intplGetValue(11, 0.0f, -640.0f, wp->menu[i].timer++, WIN_SLIDE(24));
                if (wp->menu[i].timer > WIN_SLIDE(24)) {
                    wp->menu[i].state = -1;
                }
                break;
            case -1:
            case 100:
                break;
        }
    }
}

#ifdef TTYD_BACKEND_AURORA
/* a page's shade set, and kept for the remake's boxes drawn on it next (port/include/port/remake_icons.h) */
static void winBgShade(GXTevRegID reg, GXColor c) {
    GXSetTevColor(reg, c);
    portRemakePageShade((int)reg - (int)GX_TEVREG0, ((unsigned)c.r << 16) | ((unsigned)c.g << 8) | (unsigned)c.b);
}
#define WIN_BG_SHADE winBgShade
#else
#define WIN_BG_SHADE GXSetTevColor
#endif

/**
 * Draws a tab page's 570x320 background panel at (x, y), tinted per tab:
 * type 0 Mario (red), 1 Party (pink), 2 Items (yellow), 3 Badges (green), 4 Journal (blue).
 * Texture 7 is the panel shape, texture 6 the pattern on it.
 */
void PORT_HOOKABLE(winBgGX)(WindowWork* wp, s32 type, f32 x, f32 y) {
    Mtx m;
    GXTexObj obj;
    f32 sy;

    switch (type) {
        case 0:
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){0xC8, 0x66, 0x60, 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){0xE1, 0xA5, 0xA1, 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){0xF0, 0xCD, 0xCB, 0xFF});
            break;
        case 1:
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){0xC8, 0x6B, 0x96, 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){0xDB, 0xAB, 0xC6, 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){0xEC, 0xD1, 0xE1, 0xFF});
            break;
        case 2:
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){0xBB, 0x9C, 0x21, 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){0xD7, 0xCD, 0x76, 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){0xEA, 0xE5, 0xAD, 0xFF});
            break;
        case 3:
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){0x2F, 0xA5, 0x30, 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){0xA2, 0xD2, 0x6E, 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){0xCB, 0xE7, 0xA7, 0xFF});
            break;
        case 4:
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){0x28, 0x7E, 0xC5, 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){0x78, 0xB3, 0xD6, 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){0xAF, 0xD6, 0xEA, 0xFF});
            break;
#ifdef TTYD_BACKEND_AURORA
        case PORT_PAUSE_SETTINGS_TAB: /* Paper Cut's Settings: violet */
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){0x6E, 0x5A, 0xB4, 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){0xAC, 0xA0, 0xD8, 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){0xD4, 0xCE, 0xEC, 0xFF});
            break;
        case PORT_PAUSE_WARDROBE_TAB: /* Paper Cut's Wardrobe: teal */
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){0x2A, 0x9A, 0x8E, 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){0x86, 0xCB, 0xC2, 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){0xC2, 0xE6, 0xE0, 0xFF});
            break;
        case PORT_PAUSE_ONLINE_TAB: /* Paper Cut's Online: orange */
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){0xCE, 0x76, 0x2C, 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){0xE6, 0xB2, 0x7E, 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){0xF4, 0xD8, 0xB8, 0xFF});
            break;
        case PORT_PAUSE_QUIT_TAB: /* Paper Cut's Quit: red */
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){0xC0, 0x3A, 0x3A, 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){0xDE, 0x96, 0x92, 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){0xF0, 0xCE, 0xCA, 0xFF});
            break;
#endif
    }
#ifdef TTYD_BACKEND_AURORA
    { /* the Wardrobe's menus colour or theme: every page in its shades (port/include/port/cosmetics.h) */
        unsigned shade[3];
        if (portCosmeticsMenuShades(shade)) {
            WIN_BG_SHADE(GX_TEVREG0, (GXColor){(u8)(shade[0] >> 16), (u8)(shade[0] >> 8), (u8)shade[0], 0xFF});
            WIN_BG_SHADE(GX_TEVREG1, (GXColor){(u8)(shade[1] >> 16), (u8)(shade[1] >> 8), (u8)shade[1], 0xFF});
            WIN_BG_SHADE(GX_TEVREG2, (GXColor){(u8)(shade[2] >> 16), (u8)(shade[2] >> 8), (u8)shade[2], 0xFF});
        }
    }
    /* Remake menus and windows: the remake's page in these shades (port/src/aurora/remake_labels_aurora.c); Paper
       Cut's own tabs' pages at the remake's pages' place and size (their rows stay on it) */
    if (type == PORT_PAUSE_SETTINGS_TAB || type == PORT_PAUSE_WARDROBE_TAB || type == PORT_PAUSE_ONLINE_TAB) {
        float box[4];
        if (portRemakePaperPageBox(x, y, box)) {
            portRemakePageNextBox(box);
        }
    }
    if (portRemakePageDisp(x, y)) {
        return;
    }
#endif
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    PSMTXTrans(m, x, 18.0f + y, 0.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    TEXGetGXTexObjFromPalette((TEXPalette*)*wp->res->data, &obj, 7);
    GXInitTexObjLOD(&obj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    sy = 320.0f / GXGetTexObjHeight(&obj);
    PSMTXScale(m, 570.0f / GXGetTexObjWidth(&obj), sy, 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-285.0f, 160.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-285.0f, -160.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.0f, -160.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.0f, 160.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 160.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(0.0f, -160.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(285.0f, -160.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(285.0f, 160.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);

    TEXGetGXTexObjFromPalette((TEXPalette*)*wp->res->data, &obj, 6);
    GXInitTexObjLOD(&obj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    sy = 288.0f / GXGetTexObjHeight(&obj);
    PSMTXScale(m, 570.0f / GXGetTexObjWidth(&obj), sy, 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C1, GX_CC_C2, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A2);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-285.0f, 144.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-285.0f, -144.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(285.0f, -144.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(285.0f, 144.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/**
 * Per-frame logic of the help box at the bottom of the menu:
 * slides it in on open (16 frames) and out on close (state 10),
 * and scrolls its text two lines per C-stick up/down with a sound.
 * The US release freezes the scrolling while a letter is being read (item.state 202).
 */
static void winMsgMain(WindowWork* wp) {
    switch (wp->msgState) {
        case 0:
            wp->msgOfsX = -800.0f;
            wp->msgOfsY = -170.0f;
            wp->msgTimer = 0;
            wp->msgState++;
            break;
        case 1:
            wp->msgOfsX = intplGetValue(11, -800.0f, 0.0f, wp->msgTimer++, FPS_FRAMES(16));
            if (wp->msgTimer > FPS_FRAMES(16)) {
                wp->msgState++;
            }
            break;
        case 2:
#if VERSION >= VERSION_US
            if (wp->item.state == 202) {
                break;
            }
#endif
            if (keyGetDirTrg(0) & DEMO_SUBSTICK_UP) {
                wp->msgLine -= 2;
                if (wp->msgLine < 0) {
                    wp->msgLine = 0;
                } else {
                    psndSFXOn(SFX_NAME_WORD(0x20006));
                }
            } else if (keyGetDirTrg(0) & DEMO_SUBSTICK_DOWN) {
                if (wp->msgLine / 2 < (wp->msgLines + 1) / 2 - 1) {
                    wp->msgLine += 2;
                    psndSFXOn(SFX_NAME_WORD(0x20006));
                }
            }
#ifdef TTYD_BACKEND_AURORA
            /* the port's tabs: a long note turns its page by itself too */
            /* (and the Badges tab with the Lab badge_stall: a new badge's help ends with where it came from, on its
               second page) */
            if (wp->active == PORT_PAUSE_SETTINGS_TAB + 11 || wp->active == PORT_PAUSE_MODES_TAB + 11 ||
                wp->active == PORT_PAUSE_ONLINE_TAB + 11 || wp->active == PORT_PAUSE_QUIT_TAB + 11 ||
                (sWardrobe.over && wp->active >= 11 && wp->active < 20) || /* (the Wardrobe over a game's tab) */
                (wp->active == 14 && portLabOn("badge_stall")) ||
                /* (the Party tab: a partner's, a PM64 partner's or a Pixl's long note, a move's, never cut off
                   mid-sentence on its first page with the C-stick its only way on, playtest 12-06 "partner menu") */
                wp->active == 12 ||
                /* (and the Items and Badges tabs' help with Exact numbers' line or Badge totals on its next page:
                   port/include/port/badge_numbers.h) */
                ((wp->active == 13 || wp->active == 14) && wp->msg != NULL &&
                 portItemNumbersText(msgSearch(wp->msg)))) {
                portPauseHelpTurn(wp);
            }
#endif
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        case 10:
            wp->msgTimer = 0;
            wp->msgState++;
            break;
        case 11:
            wp->msgOfsX = intplGetValue(11, 0.0f, -800.0f, wp->msgTimer++, FPS_FRAMES(16));
            if (wp->msgTimer > FPS_FRAMES(16)) {
                wp->msgState++;
            }
            break;
        case 12:
            break;
    }
}

#include "evt/evt_lottery.h"
#include "icon_ids.h"
#include "driver/windowdrv.h"

#if VERSION >= VERSION_US
#endif
#ifdef TARGET_PC
/* Large text (port/include/port/large_text.h): a letter's advance as FontDrawMessageMtx draws it */
static int portHelpLead(unsigned char c) {
    return _ismbblead(c);
}

static float portHelpWidth(const char* p) {
    char one[3];
    const int len = _ismbblead((u8)*p) && p[1] != '\0' ? 2 : 1;
    memcpy(one, p, (size_t)len);
    one[len] = '\0';
    return (f32)FontGetMessageWidth(one) + ((u32)gp->language == 0 ? 4.0f : 2.0f); /* (and its spacing) */
}

/* a line of the help's (to its break) wider than room at scale k: as winFontSet lays it out, tags as nothing */
static int portHelpOver(const char* p, f32 room, f32 k) {
    f32 w = 0.0f;
    while (*p != '\0' && *p != '\n') {
        if (*p == '<') { /* (a tag: <icon ...> is a picture, about a letter's room; the rest draw nothing) */
            const char* e = strchr(p, '>');
            if (e == NULL) {
                break;
            }
            w += strncmp(p, "<icon", 5) == 0 ? 32.0f : 0.0f;
            p = e + 1;
            continue;
        }
        w += portHelpWidth(p);
        p += _ismbblead((u8)*p) && p[1] != '\0' ? 2 : 1;
    }
    return w * k > room;
}

/* a help text rewrapped, kept while its text, scale and room stay the same (one per box drawing it) */
typedef struct PortHelpCache {
    char src[1024];
    char out[2048];
    f32 k, room, over;
    s32 most;
    s32 lines; /* -1: shown as it is */
} PortHelpCache;

/* the help text rewrapped for scale k at room across, or NULL (as it is); its lines into *lines. At scale 1
   or less only when a line is wider than over: its own breaks then are the game's two-lines-a-page ones,
   joined first (a space between words; none between two Japanese letters) and broken again; also when it has
   more lines than most (0: any number). Paper Cut's own
   lines with no breaks of their own (a Pixl move's, a translation's) ran off the box's edge before (tester,
   11-24: Rainbow Flutter's "It may ge" cut at the Party tab's box) */
static const char* portHelpFit(PortHelpCache* c, const char* text, f32 k, f32 room, f32 over, s32 most,
                               s32* lines) {
    static const PortTextMeasure kMeasure = {portHelpLead, portHelpWidth, NULL};
    static char sJoin[1024];
    if (text == NULL || strlen(text) >= sizeof(c->src)) {
        return NULL;
    }
    if (c->k != k || c->room != room || c->over != over || c->most != most || strcmp(c->src, text) != 0) {
        const char* src = text;
        strcpy(c->src, text);
        c->k = k;
        c->room = room;
        c->over = over;
        c->most = most;
        if (k <= 1.0f) {
            const char* p = text;
            int wide = 0;
            size_t i, n = 0;
            if (most > 0) {
                s32 count = 1;
                const char* end = text + strlen(text);
                while (end > text && end[-1] == '\n') {
                    end--; /* (a trailing break draws no line) */
                }
                for (p = text; p < end; p++) {
                    count += *p == '\n';
                }
                wide = count > most;
                p = text;
            }
            while (!wide) {
                wide = portHelpOver(p, over, k); /* (k 1, or the remake's explain window's smaller words) */
                p = strchr(p, '\n');
                if (p == NULL) {
                    break;
                }
                p++;
            }
            if (!wide) {
                c->lines = -1;
                return NULL;
            }
            for (i = 0; text[i] != '\0'; i++) {
                if (text[i] != '\n') {
                    sJoin[n++] = text[i];
                } else if (n > 0 && sJoin[n - 1] != ' ' && text[i + 1] != '\0' && !_ismbblead((u8)text[i + 1])) {
                    sJoin[n++] = ' ';
                }
            }
            sJoin[n] = '\0';
            src = sJoin;
        }
        c->lines = portLargeTextWrap(src, c->out, (int)sizeof(c->out), room, k, 0, 0, &kMeasure);
        if (strlen(c->out) >= 1000) {
            c->lines = -1; /* (past what winFontSet formats into on every release) */
        } else {
            portTextCopied(c->out, text, NULL); /* (Paper Cut's when the text was: port/port_text.h) */
        }
    }
    if (c->lines < 0) {
        return NULL;
    }
    *lines = c->lines;
    return c->out;
}

/* the Start menu's help box (and the remake's explain window). At 100 % in the whole box a line is rewrapped
   only when it runs past the box's own text room (room + 30: to its arrows; the game's own lines all fit it,
   so they stay as written); narrowed off the touch controls, at room */
static const char* portHelpLarge(const char* text, f32 k, f32 room, s32* lines) {
    static PortHelpCache sCache;
    return portHelpFit(&sCache, text, k, room, k <= 1.0f && room >= 430.0f ? room + 30.0f : room, 0, lines);
}

const char* portHelpBoxWrap(int box, const char* text, float room, float over, int most, int* lines) {
    static PortHelpCache sCache[PORT_HELP_BOXES];
    s32 n = 0;
    const char* out;
    if (box < 0 || box >= PORT_HELP_BOXES) {
        return NULL;
    }
    out = portHelpFit(&sCache[box], text, 1.0f, room, over, most, &n);
    if (out != NULL && lines != NULL) {
        *lines = (int)n;
    }
    return out;
}
#endif
/**
 * Draws the help box at offset (x, y): the frame, the item icon when msgItem > 0,
 * the title plate when msgName is set (shifted left for msgItem -2;
 * the US release squeezes titles over 210 wide), the text scrolled by msgLine,
 * and blinking scroll arrows when it has more than two lines.
 * "msg_lottery_number" gets the Lottery Pick number filled in.
 */
#ifdef TARGET_PC
/* how far the help box was last moved up into the menu's room off a row of touch controls (0: not), and the
   retrace it was drawn at: a page whose rows reach the menu's bottom (pause_online_aurora.c) ends them above it
   (review: the Online page's last row and its 1/15 under the help box on a phone held sideways) */
float portPauseHelpLift;
u32 portPauseHelpLiftAt; /* (gp->retraceCount) */
/* how far the help box's top stands above where it does at 100 % with no touch controls: Large text's taller box
   (winMsgDisp's portGrow) and the touch lift above; the Settings tab's front page and book end their rows above it
   (pause_settings_aurora.c: review's front page at Large text, review's 4th row at 200 % on 4:3) */
float portPauseHelpRise(void) {
    const f32 k = portLargeTextScale();
    f32 rise = k > 1.0f ? 56.0f * (k - 1.0f) : 0.0f;
    if (portPauseHelpLift > 0.0f && gp->retraceCount - portPauseHelpLiftAt <= 2u && !portStartMenuFitOn()) {
        rise += portPauseHelpLift; /* (none while the menu is fitted over the box: its pages end over it already) */
    }
    return rise;
}
/* the help's text start and its arrows' x: in the box as narrowed off the touch controls */
#define WIN_HELP_TX (portBoxL + 30.0f)
#define WIN_HELP_AX (portTextW < portBoxW - 70.0f ? portBoxL + portTextW + 50.0f : portBoxL + portBoxW - 10.0f)
#else
#define WIN_HELP_TX (40.0f + (x - 250.0f)) - 10.0f
#define WIN_HELP_AX (250.0f + x) - 10.0f
#endif
#ifdef TTYD_BACKEND_AURORA
/* the remake's explain window: the 2D camera turned with its In wobble about (px, py) by tilt radians, and scaled s
 * about (cx, cy) on top (its icon and title plate at the words' size), for what is drawn next; portExViewDone puts
 * the camera back. Everything the window draws reads the camera's view, so all of it turns as one */
static Mtx sPortExSaved;
static int sPortExSet;
static void portExView(f32 tilt, f32 px, f32 py, f32 s, f32 cx, f32 cy) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    Mtx m, t;
    if (!sPortExSet) {
        PSMTXCopy(cam->view, sPortExSaved);
        sPortExSet = 1;
    }
    PSMTXTrans(m, px, py, 0.0f);
    PSMTXRotRad(t, 'z', tilt);
    PSMTXConcat(m, t, m);
    PSMTXTrans(t, cx - px, cy - py, 0.0f);
    PSMTXConcat(m, t, m);
    PSMTXScale(t, s, s, 1.0f);
    PSMTXConcat(m, t, m);
    PSMTXTrans(t, -cx, -cy, 0.0f);
    PSMTXConcat(m, t, m);
    PSMTXConcat(sPortExSaved, m, cam->view);
}
static void portExViewDone(void) {
    if (sPortExSet) {
        PSMTXCopy(sPortExSaved, camGetPtr(CAMERA_2D)->view);
        sPortExSet = 0;
    }
}
#endif
static void winMsgDisp(WindowWork* wp, f32 x, f32 y) {
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    GXColor black = {0x00, 0x00, 0x00, 0xFF};
    GXColor waku = {0xFF, 0xFF, 0xFF, 0xFF};
    char buf[1024];
    f32 ofs;
    f32 bx;
    f32 by;
    f32 ny;
    f32 ix;
    f32 fw;
    const char* m;
    s32 n;
#ifdef TARGET_PC
    /* Large text: the letters k times, the box grown upward to keep two lines of them */
    const f32 portK = portLargeTextScale();
    f32 portGrow = portK > 1.0f ? 56.0f * (portK - 1.0f) : 0.0f;
    const char* portText = NULL;
    s32 portLines = 0;
    f32 portBoxL, portBoxW; /* the box's left and width (narrowed off the touch controls) */
    f32 portW0 = 500.0f, portH0 = 80.0f; /* the box's size before that (the game's; the remake window's) */
#ifdef TTYD_BACKEND_AURORA
    /* Remake menus and windows: the help box as the remake's explain window (port/include/port/remake_explain.h):
       placed, sized and slid in and out (Wdw_Explain_In / _Out over the game's 16 frames) as the player's layout
       says; the game's words in its text box at its size (sBase: two of the game's lines fill it), the item icon and
       title plate kept where they stand to the words; the scroll bar for the arrows. TTYD_REMAKE_GC_EXPLAIN keeps
       the game's box */
    float portEx[4], portExText[4];
    const int portExplain =
        wp->msgState >= 1 && wp->msgState <= 12 &&
        portRemakeExplainPlace(wp->msgState == 1 ? 0 : wp->msgState >= 11 ? 2 : 1,
                               wp->msgState == 12 ? 1.0f : (f32)wp->msgTimer / (f32)FPS_FRAMES(16), portEx, portExText);
    const f32 portExBase = portExplain ? (portExText[3] - portExText[1]) / 56.0f : 1.0f;
    const f32 portExS = portK * portExBase; /* the words' scale */
    f32 portExTop = 0.0f, portExLeft = 0.0f, portExRoom = 0.0f;
    float portExBox[4];
    f32 portExTilt = 0.0f, portExPx = 0.0f, portExPy = 0.0f; /* the In wobble (portExView) */
    f32 portPlateS = 1.0f; /* the icon and title plate at the words' size in the remake's window */
#endif
    f32 portTextW = 1000.0f; /* the room its words may take: short of a touch control over the box kept in place */
#endif

    bx = (10.0f + (x - 250.0f)) - 10.0f;
    by = 40.0f + y;
#ifdef TTYD_BACKEND_AURORA
    if (wp->msgState == 0 && portRemakeExplainOn()) {
        return; /* (not placed yet: the game's is off the screen) */
    }
    if (portExplain) {
        portW0 = portEx[2] - portEx[0];
        portH0 = portEx[3] - portEx[1];
        portGrow *= portExBase;
        bx = portEx[0];
        by = portEx[3];
    }
#endif
#ifdef TARGET_PC
    by += portGrow;
    {
        /* the touch-safe area (port/include/port/ui_kit.h): the box narrowed off the on-screen controls (they
           never move), its lines wrapped to what is left, its arrows at its new right end; then, over a row of
           them across its middle (a phone held sideways at 16:9 and wider), moved up into the menu's room with
           its arrows, and narrowed again there */
        int pass;
#ifdef TTYD_BACKEND_AURORA
        /* the Settings tab's help box where it stood in 0.5.1, whole and at the bottom, on every screen (on
           an iPhone: lifted and narrowed off the touch controls it covered the tab's rows). The touch controls
           stay over the Start menu on a phone held sideways, as in 0.5.1 (they had gone from it); only
           Large text's taller box and the icon row along the bottom still stand it higher (its rows end above
           it: portPauseHelpRise) */
        const int portKeepPlace = wp->active == PORT_PAUSE_SETTINGS_TAB + 11;
#else
        const int portKeepPlace = 0;
#endif
        portPauseHelpLift = 0.0f;
        portPauseHelpLiftAt = gp->retraceCount;
        portBoxL = bx;
        portBoxW = portW0;
        for (pass = 0; pass < 2 && !portKeepPlace; pass++) {
            const f32 l = portUiTouchLeftFrom(bx, by, portW0, portH0 + portGrow, bx + 0.3f * portW0);
            const f32 r = portUiTouchRightFrom(bx, by, portW0, portH0 + portGrow, bx + 0.7f * portW0);
            f32 lift;
            portBoxL = l;
            portBoxW = r - l < 260.0f ? 260.0f : r - l; /* (a phone at 16:9: the D-pad to the C-stick) */
            if (portBoxW > portW0) {
                portBoxW = portW0;
            }
            if (portBoxL + portBoxW > bx + portW0) {
                portBoxL = bx + portW0 - portBoxW;
            }
            lift = pass == 0 ? portUiTouchLift(portBoxL, by, portBoxW, portH0 + portGrow) : 0.0f;
            if (lift <= 0.0f) {
                break;
            }
            y += lift;
            by += lift;
            portPauseHelpLift += lift;
        }
        if (portKeepPlace) {
            /* (the box stays whole; up only off the touch controls' icon row along the screen's bottom middle,
               which sat on its words (that row always at the bottom), the book's pages and the
               Back ending above it (portPauseHelpRise); its words wrap short of a control over its right end, the
               C disc on a phone held sideways, paged two lines at a time as ever, its arrows at their end: they ran
               under it, J2 lab_playbill_touch_landscape "shown on th[e]") */
            const f32 lift = portUiTouchLift(bx + 0.3f * portW0, by, 0.4f * portW0, portH0 + portGrow);
            f32 r;
            if (lift > 0.0f) {
                y += lift;
                by += lift;
                portPauseHelpLift += lift;
            }
            r = portUiTouchRightFrom(bx, by, 500.0f, 80.0f + portGrow, bx + 350.0f);
            if (r < bx + 500.0f - 10.0f) {
                portTextW = r - bx - 60.0f;
            }
        }
        /* (the help box stays where it is with no touch controls: never lifted for them) */
        portPauseHelpLift = 0.0f;
    }
    sPortHelpTop = by; /* (portPauseHelpTopPage) */
    sPortHelpTopAt = gp->retraceCount;
#ifdef TTYD_BACKEND_AURORA
    if (portExplain) {
        /* the remake's window over the box as narrowed and raised; its text box kept as far in from its sides;
           the icon and title plate where the game's stand to the words (30 left of them, 14 over them) */
        portExBox[0] = portBoxL;
        portExBox[1] = by - portH0 - portGrow;
        portExBox[2] = portBoxL + portBoxW;
        portExBox[3] = by;
        portExTilt = portRemakeExplainTilt(&portExPx, &portExPy);
        portExPx += 0.5f * (portExBox[0] + portExBox[2]);
        portExPy += 0.5f * (portExBox[1] + portExBox[3]);
        if (portExTilt != 0.0f) {
            portExView(portExTilt, portExPx, portExPy, 1.0f, 0.0f, 0.0f);
        }
        portRemakeExplainDisp(portExBox, (wp->msgLines + 1) / 2);
        portExLeft = portBoxL + (portExText[0] - portEx[0]);
        portExRoom = portBoxW - (portExText[0] - portEx[0]) - (portEx[2] - portExText[2]);
        portExTop = 0.5f * (portExText[1] + portExText[3]) + portPauseHelpLift + 0.5f * portGrow + 28.0f * portExS;
        portUiBox("pause:help", portExBox[0], portExBox[1], portExBox[2], portExBox[3]);
        bx = portExLeft - 30.0f * portExBase;
        by = portExTop + 14.0f * portExBase;
        x = 0.5f * (portEx[0] + portEx[2]);
    } else
#endif
    {
        windowDispGX_Waku_col(0, waku, portBoxL, by, portBoxW, 80.0f + portGrow, 20.0f);
        portUiBox("pause:help", portBoxL, by - 80.0f - portGrow, portBoxL + portBoxW, by); /* (tests: nothing of the port's over it) */
    }
#else
    windowDispGX_Waku_col(0, waku, bx, by, 500.0f, 80.0f, 20.0f);
#endif
#ifdef TTYD_BACKEND_AURORA
    if (portExplain) {
        /* the icon at the words' size about its middle (the game's draws it at 1 for its 56-high lines) */
        portPlateS = portExBase;
        portExView(portExTilt, portExPx, portExPy, portPlateS, bx, by);
    }
#endif
    if (wp->msgItem != 0 && wp->msgItem > 0) {
        winTexInit((TEXPalette*)*wp->res->data);
        winTexSet(0x25, (Vec){bx, by, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winIconInit();
        winIconSet(itemDataTable[wp->msgItem].icon_id, (Vec){bx, by, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    }
    if (wp->msgName != NULL) {
        if (wp->msgItem == -2) {
            ofs = -130.0f;
        } else {
            ofs = 0.0f;
        }
        m = msgSearch(wp->msgName);
        fw = FontGetMessageWidth(m);
#ifdef TTYD_BACKEND_AURORA
        if (portExplain) {
            /* the title plate and its name at the words' size, about the plate's middle at the icon's height */
            portExView(portExTilt, portExPx, portExPy, portPlateS, x + ofs, by);
        }
#endif
        winNameGX(wp, 1, (x - 120.0f) + ofs, ny = 8.0f + (16.0f + by), 240.0f, 32.0f);
#ifdef TTYD_BACKEND_AURORA
        {
            /* Remake menus and windows: on the remake's pale name pill, the name plain in the remake's own colour */
            unsigned rgb;
            if (portRemakeNameText(&rgb)) {
                const GXColor ink = {(u8)(rgb >> 16), (u8)(rgb >> 8), (u8)rgb, 0xFF};
                if (fw > 210.0f) {
                    fw = 210.0f;
                }
                winFontInit();
#if VERSION >= VERSION_US
                winFontSetWidth((Vec){ofs + ((x - 120.0f) + (240.0f - fw) / 2.0f), ny - 4.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, ink, 210.0f, m);
#else /* JP has no winFontSetWidth: narrow a long name by its x scale instead */
                winFontSet((Vec){ofs + ((x - 120.0f) + (240.0f - fw) / 2.0f), ny - 4.0f, 0.0f},
                           (Vec){FontGetMessageWidth(m) > 210.0f ? 210.0f / FontGetMessageWidth(m) : 1.0f, 1.0f, 1.0f}, ink, m);
#endif
                goto name_done;
            }
        }
#endif
#if VERSION >= VERSION_US
        // US: long names are squeezed to 210 wide
        if (fw > 210.0f) {
            fw = 210.0f;
        }
        winFontInit();
        winFontSetEdgeWidth((Vec){ofs + ((x - 120.0f) + (240.0f - fw) / 2.0f), ny - 4.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, 210.0f, m);
#else
        winFontInit();
        winFontSetEdge((Vec){ofs + ((x - 120.0f) + (240.0f - fw) / 2.0f), ny - 4.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, m);
#endif
#ifdef TTYD_BACKEND_AURORA
    name_done:;
#endif
    }
#ifdef TTYD_BACKEND_AURORA
    if (portExplain) {
        /* the remake's window: the note in its text box at its size, rewrapped when a line is wider than the box,
           two lines a page as ever */
        const char* src = NULL;
        if (portExTilt != 0.0f) {
            portExView(portExTilt, portExPx, portExPy, 1.0f, 0.0f, 0.0f); /* (the words turn with the window) */
        } else {
            portExViewDone();
        }
        if (wp->msg != NULL && strcmp(wp->msg, "msg_lottery_number") == 0) {
            sprintf(buf, msgSearch(wp->msg), lotteryGetPtr()->number);
            src = buf;
        } else if (wp->msg != NULL) {
            src = msgSearch(wp->msg);
        }
        portText = src != NULL ? portHelpLarge(src, portExS, portExRoom, &portLines) : NULL;
        if (portText != NULL) {
            wp->msgLines = portLines;
            if (wp->msgLine > 0 && wp->msgLine / 2 > (wp->msgLines + 1) / 2 - 1) {
                wp->msgLine = 0;
            }
        }
        if (src != NULL) {
            const f32 top = portExTop > 239.0f ? 239.0f : portExTop;
            /* (turning in the wobble, the lines' ends rise and fall past the page's two: the cut opened that far
               while there is no next page to show through) */
            f32 open = portExTilt != 0.0f && wp->msgLines <= 2
                           ? (f32)sin((double)(portExTilt < 0.0f ? -portExTilt : portExTilt)) * 0.5f *
                                     (portExBox[2] - portExBox[0]) + 4.0f
                           : 0.0f;
            if (open > 240.0f - top) {
                open = 240.0f - top;
            }
            GXSetScissor(0, (u32)(240.0f - top - open), 0x260, (u32)(0x38 * portExS + 2.0f * open + 0.5f));
            winFontInit();
            if (portText != NULL || src == buf) {
                winFontSet((Vec){portExLeft, portExTop + (f32)wp->msgLine * 28.0f * portExS, 0.0f},
                           (Vec){portExS, portExS, 1.0f}, black, "%s", portText != NULL ? portText : src);
            } else {
                winFontSetLabel((Vec){portExLeft, portExTop + (f32)wp->msgLine * 28.0f * portExS, 0.0f},
                                (Vec){portExS, portExS, 1.0f}, black, wp->msg);
            }
            GXSetScissor(0, 0, 0x260, 0x1E0);
        }
#if VERSION >= VERSION_US
        if (wp->item.state != 202 && wp->msgLines > 2) {
#else
        if (wp->msgLines > 2) {
#endif
            portRemakeExplainScroll(portExBox, wp->msgLine / 2, (wp->msgLines + 1) / 2);
        }
        portExViewDone();
        return;
    }
#endif
#ifdef TARGET_PC
    if (wp->msg != NULL) {
        /* Large text: the note rewrapped at the box's width for the bigger letters, two lines a page as ever
           (the C-stick and the port's tabs turn them by msgLine); the same for a box narrowed off the touch
           controls, or its words kept short of one; and at 100 % a line of Paper Cut's that runs past the box */
        const f32 room = portTextW < portBoxW - 70.0f ? portTextW : portBoxW - 70.0f;
        if (strcmp(wp->msg, "msg_lottery_number") == 0) {
            sprintf(buf, msgSearch(wp->msg), lotteryGetPtr()->number);
            portText = portHelpLarge(buf, portK, room, &portLines);
        } else {
            portText = portHelpLarge(msgSearch(wp->msg), portK, room, &portLines);
        }
    }
    if (portText != NULL) {
        wp->msgLines = portLines;
        if (wp->msgLine > 0 && wp->msgLine / 2 > (wp->msgLines + 1) / 2 - 1) {
            wp->msgLine = 0;
        }
        GXSetScissor(0, (u32)(240.0f - (by -= 14.0f)), 0x260, (u32)(0x38 * portK + 0.5f));
        winFontInit();
        winFontSet((Vec){portBoxL + 30.0f, by + (f32)wp->msgLine * 28.0f * portK, 0.0f},
                   (Vec){portK, portK, 1.0f}, black, "%s", portText);
        GXSetScissor(0, 0, 0x260, 0x1E0);
    } else
#endif
    if (wp->msg != NULL) {
        GXSetScissor(0, (u32)(240.0f - (by -= 14.0f)), 0x260, 0x38);
        if (strcmp(wp->msg, "msg_lottery_number") == 0) {
            n = lotteryGetPtr()->number;
            sprintf(buf, msgSearch(wp->msg), n);
            winFontInit();
            winFontSet((Vec){WIN_HELP_TX, by + (f32)(wp->msgLine * 28), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, buf);
        } else {
            winFontInit();
            winFontSetLabel((Vec){WIN_HELP_TX, by + (f32)(wp->msgLine * 28), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, wp->msg);
        }
        GXSetScissor(0, 0, 0x260, 0x1E0);
    }
#if VERSION >= VERSION_US
    if (wp->item.state != 202 && wp->msgLines > 2) {
#else
    if (wp->msgLines > 2) {
#endif
#ifdef TTYD_BACKEND_AURORA
        /* the port's tabs: the more-arrow steady, not blinking (their notes are longer and turn by themselves;
           off 12 frames in 32, a note looked cut mid-sentence with nothing saying there was more) */
        const BOOL portSteady = wp->active == PORT_PAUSE_SETTINGS_TAB + 11 ||
                                wp->active == PORT_PAUSE_MODES_TAB + 11 || wp->active == PORT_PAUSE_ONLINE_TAB + 11 ||
                                wp->active == PORT_PAUSE_QUIT_TAB + 11 ||
                                (sWardrobe.over && wp->active >= 11 && wp->active < 20) ||
                                wp->active == 12; /* (the Party tab's, which turn by themselves too) */
#define PORT_ARROW_ON (portSteady || (gp->retraceCount & 0x1F) < 0x14)
#else
#define PORT_ARROW_ON ((gp->retraceCount & 0x1F) < 0x14)
#endif
        winIconInit();
        if (wp->msgLine == 0) {
            if (PORT_ARROW_ON) {
                winIconSet(ICON_1B6, (Vec){WIN_HELP_AX, (40.0f + (y - 40.0f)) - 24.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            }
        } else if (wp->msgLine / 2 == (wp->msgLines + 1) / 2 - 1) {
            if (PORT_ARROW_ON) {
                winIconSet(ICON_1B5, (Vec){WIN_HELP_AX, 24.0f + (40.0f + (y - 40.0f)), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            }
        } else {
            if (PORT_ARROW_ON) {
                ix = WIN_HELP_AX;
                winIconSet(ICON_1B5, (Vec){ix, 24.0f + (by = 40.0f + (y - 40.0f)), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                winIconSet(ICON_1B6, (Vec){ix, by - 24.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            }
        }
        winIconSet(ICON_070, (Vec){WIN_HELP_AX, 40.0f + (y - 40.0f), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#undef PORT_ARROW_ON
    }
}

#ifdef TARGET_PC
/* Read text aloud's "Messages and menus" (port/include/port/speech.h): the row under the cursor whole, not only
 * its help: an item's or a badge's name (a badge's BP cost too), else the box's title, then the help */
static void portSpeakHelp(s32 item, const char* msg, const char* name) {
    char line[0x400];
    const char* help = msgSearch(msg);
    const char* title = NULL;
    s32 bp = 0;
    if (!portLabOn("read_aloud")) { /* (a Lab off: the help alone, as before it: port/include/port/labs.h) */
        portSpeechMenu(help);
        return;
    }
    if ((item > 0 && item < BADGE_MAX) || portItemIsBadge(item)) {
        title = msgSearch(itemDataTable[item].name);
        bp = (item >= BADGE_MIN || portItemIsBadge(item)) ? itemDataTable[item].bp_cost : 0;
    } else if (name != NULL) {
        title = msgSearch(name);
    }
    if (title == NULL || *title == 0) {
        portSpeechMenu(help);
    } else if (bp > 0) {
        snprintf(line, sizeof(line), portTrGame("%s, %d BP. %s"), title, (int)bp, help != NULL ? help : "");
        portSpeechMenu(line);
    } else {
        snprintf(line, sizeof(line), "%s. %s", title, help != NULL ? help : "");
        portSpeechMenu(line);
    }
}

/* the row last said (rows sharing a help tag, the same help on another item: its name is said too) */
static s32 sSpokeItem;
static const char* sSpokeName;

static int portSpeakSameRow(s32 item, const char* name) {
    if (item != sSpokeItem) {
        return 0;
    }
    if (name == NULL || sSpokeName == NULL) {
        return name == sSpokeName;
    }
    return name == sSpokeName || strcmp(name, sSpokeName) == 0;
}

/* read aloud (port/include/port/speech.h); not the second screen's copy of the menu, nor the Settings or
   Wardrobe tab's notes (they read their rows whole) */
static void portSpeakRow(WindowWork* wp, s32 item, const char* msg, const char* name) {
    sSpokeItem = item;
    sSpokeName = name;
#ifdef TTYD_BACKEND_AURORA
    if (!gPortCompanionMenu && wp->active != PORT_PAUSE_SETTINGS_TAB + 11 &&
        wp->active != PORT_PAUSE_MODES_TAB + 11 && wp->active != PORT_PAUSE_ONLINE_TAB + 11 &&
        wp->active != PORT_PAUSE_QUIT_TAB + 11 && !(sWardrobe.over && wp->active >= 11 && wp->active < 20))
#else
    (void)wp;
    if (!gPortCompanionMenu)
#endif
    {
        portSpeakHelp(item, msg, name);
    }
}
#endif

/**
 * Sets the help box text, called by every page as the cursor moves:
 * msg is the message tag, item the item whose icon is shown (0 none, -1/-2 a titled box), name the title tag.
 * Only a new tag takes effect: it counts the lines and scrolls back to the top. A NULL msg is ignored.
 */
void PORT_HOOKABLE(winMsgEntry)(WindowWork* wp, s32 item, const char* msg, const char* name) {
    static char _tmp[0x40];
    BOOL changed;
    u16 lines;

    changed = FALSE;
    if (msg) {
        if (wp->lastMsg != msg) {
            changed = TRUE;
        } else if (strcmp(_tmp, msg)) {
            changed = TRUE;
        }
        if (changed) {
            wp->msgItem = item;
            wp->msg = msg;
            wp->msgName = name;
            FontGetMessageWidthLine(msgSearch(wp->msg), &lines);
            wp->msgLine = 0;
            wp->msgLines = lines + 1;
            wp->lastMsg = msg;
            strncpy(_tmp, msg, 60);
#ifdef TARGET_PC
            portTextFitHelp(msg, msgSearch(msg)); /* tests: $TTYD_TEXT_FIT (port/include/port/text_fit.h) */
            portSpeakRow(wp, item, msg, name);
#endif
        }
#ifdef TARGET_PC
        else if (!portSpeakSameRow(item, name) && portLabOn("read_aloud")) {
            /* the same help on another row (the box as it was): its name said */
            portSpeakRow(wp, item, msg, name);
        }
#endif
    }
}

#ifdef TTYD_BACKEND_AURORA
/* winKirinukiGX is drawing the remake's box: its pieces go to portRemakeBoxQuad */
static BOOL sKirinukiRemake;
#endif

/** Draws win.tpl texture id stretched over a w x h quad with its top-left at (x, y); the caller sets up GX first. */
static inline void winRootTexQuad(WindowWork* wp, s32 id, f32 x, f32 y, f32 w, f32 h) {
    GXTexObj obj;
    Mtx m;
    f32 sy;
    double aw;
    double ah;

    TEXGetGXTexObjFromPalette((TEXPalette*)*wp->res->data, &obj, id);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
#ifdef TTYD_BACKEND_AURORA
    if (sKirinukiRemake) {
        portRemakeBoxQuad(&obj, x, y, w, h);
        return;
    }
#endif
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    ah = __fabs(h);
    aw = __fabs(w);
    PSMTXScale(m, (f32)aw / GXGetTexObjWidth(&obj), (f32)ah / GXGetTexObjHeight(&obj), 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/**
 * Draws a "kirinuki" (cut-out) inset panel of w x h at (x, y) from 8-pixel corner and edge pieces,
 * used for the boxes inside the pages.
 * Type 1 adds a tab under the bottom-right edge for the Badges page's remaining-BP label;
 * the US release sizes that tab to the "msg_menu_badge_nokori" text instead of a fixed 90.
 */
void PORT_HOOKABLE(winKirinukiGX)(WindowWork* wp, s32 type, f32 x, f32 y, f32 w, f32 h) {
#if VERSION <= VERSION_JP
    f32 w74 = 74.0f;
    f32 w66 = 66.0f;
#endif
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
#ifdef TTYD_BACKEND_AURORA
    /* Remake menus and windows: the same pieces' shapes, in the remake's inset panel's light on a pale shade of the
     * page (port/src/aurora/remake_labels_aurora.c) */
    sKirinukiRemake = portRemakeBoxBegin(x, y);
#endif
    if (type == 0) {
        winRootTexQuad(wp, 0xB, x, y, 8, 8);
        winRootTexQuad(wp, 0x9, x + 8, y, w - 8 - 8, 8);
        winRootTexQuad(wp, 0xD, x + w - 8, y, 8, 8);
        winRootTexQuad(wp, 0xA, x, y - 8, 8, h - 8 - 8);
        winRootTexQuad(wp, 0x8, x + 8, y - 8, w - 8, h - 8 - 8);
        winRootTexQuad(wp, 0xC, x, y - (h - 8), 8, 8);
        winRootTexQuad(wp, 0x8, x + 8, y - (h - 8), w - 8 - 8, 8);
        winRootTexQuad(wp, 0xE, x + w - 8, y - (h - 8), 8, 8);
    } else {
#if VERSION >= VERSION_US
        // US: the tab under the frame is sized to the "remaining" label
        f32 nk = 0.5f * FontGetMessageWidth(msgSearch("msg_menu_badge_nokori")) + 60.0f;

        winRootTexQuad(wp, 0xB, x, y, 8, 8);
        winRootTexQuad(wp, 0x9, x + 8, y, w - 8 - 8, 8);
        winRootTexQuad(wp, 0xD, x + w - 8, y, 8, 8);
        winRootTexQuad(wp, 0xA, x, y - 8, 8, h - 8 - 8);
        winRootTexQuad(wp, 0x8, x + 8, y - 8, w - 8, h - 8 - 8);
        winRootTexQuad(wp, 0xC, x, y - (h - 8), 8, 8);
        winRootTexQuad(wp, 0x8, x + 8, y - (h - 8), w - 8, 8);
        winRootTexQuad(wp, 0xF, x + (w - nk), y - h, 16, 8);
        winRootTexQuad(wp, 0x8, x + (w - nk) + 16, y - h, nk - 16, 8);
        winRootTexQuad(wp, 0xA, x + (w - nk) + 8, y - h - 8, 8, 8);
        winRootTexQuad(wp, 0x8, x + (w - nk) + 16, y - h - 8, nk - 16, 8);
        winRootTexQuad(wp, 0xC, x + (w - nk) + 8, y - h - 16, 8, 8);
        winRootTexQuad(wp, 0x8, x + (w - nk) + 16, y - h - 16, nk - 16 - 8, 8);
        winRootTexQuad(wp, 0xE, x + w - 8, y - h - 16, 8, 8);
#else
        winRootTexQuad(wp, 0xB, x, y, 8, 8);
        winRootTexQuad(wp, 0x9, x + 8, y, w - 8 - 8, 8);
        winRootTexQuad(wp, 0xD, x + w - 8, y, 8, 8);
        winRootTexQuad(wp, 0xA, x, y - 8, 8, h - 8 - 8);
        winRootTexQuad(wp, 0x8, x + 8, y - 8, w - 8, h - 8 - 8);
        winRootTexQuad(wp, 0xC, x, y - (h - 8), 8, 8);
        winRootTexQuad(wp, 0x8, x + 8, y - (h - 8), w - 8, 8);
        winRootTexQuad(wp, 0xF, x + (w - 90), y - h, 16, 8);
        winRootTexQuad(wp, 0x8, x + (w - 90) + 16, y - h, w74, 8);
        winRootTexQuad(wp, 0xA, x + (w - 90) + 8, y - h - 8, 8, 8);
        winRootTexQuad(wp, 0x8, x + (w - 90) + 16, y - h - 8, w74, 8);
        winRootTexQuad(wp, 0xC, x + (w - 90) + 8, y - h - 16, 8, 8);
        winRootTexQuad(wp, 0x8, x + (w - 90) + 16, y - h - 16, w66, 8);
        winRootTexQuad(wp, 0xE, x + w - 8, y - h - 16, 8, 8);
#endif
    }
#ifdef TTYD_BACKEND_AURORA
    if (sKirinukiRemake) {
        sKirinukiRemake = FALSE;
        portRemakeBoxEnd();
    }
#endif
}

/** Absolute value in double precision, for NAME_TEX below. */
static inline double fabs_d(double x) {
    return __fabs(x);
}
/** Float absolute value that goes through fabs_d (double), for NAME_TEX below. */
static inline float fabsf_(float x) {
    return (float)fabs_d((double)x);
}
#define NAME_QUAD(x0, y0, x1, y1)     \
    GXBegin(GX_QUADS, GX_VTXFMT0, 4); \
    GXPosition3f32(x0, y0, 0.0f);     \
    GXTexCoord2f32(0.0f, 0.0f);       \
    GXPosition3f32(x0, y1, 0.0f);     \
    GXTexCoord2f32(0.0f, 1.0f);       \
    GXPosition3f32(x1, y1, 0.0f);     \
    GXTexCoord2f32(1.0f, 1.0f);       \
    GXPosition3f32(x1, y0, 0.0f);     \
    GXTexCoord2f32(1.0f, 0.0f)

#define NAME_TEX(obj, id, mtx, tw, th)                                                                        \
    TEXGetGXTexObjFromPalette((TEXPalette*)*wp->res->data, &obj, id);                                         \
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);            \
    GXLoadTexObj(&obj, GX_TEXMAP0);                                                                           \
    GXSetNumTexGens(1);                                                                                       \
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);           \
    MTXScale(mtx, fabsf_(tw) / (f32)GXGetTexObjWidth(&obj), fabsf_(th) / (f32)GXGetTexObjHeight(&obj), 1.0f); \
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX2x4)

/** Emits one qw x qh textured quad with its top-left at (x0, y0) for winNameGX, using the texture NAME_TEX loaded. */
static inline void nameQuad(f32 x0, f32 y0, f32 qw, f32 qh) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x0, y0 - qh, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x0 + qw, y0 - qh, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x0 + qw, y0, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/**
 * Draws a name plate w wide at (x, y): a stretched body plus a rounded right end.
 * Type 0 is the Party page's partner name (32 high), 1 the help box title (32 high),
 * 2 the 24-high plate on Mario's page. h is not used.
 */
void PORT_HOOKABLE(winNameGX)(WindowWork* wp, s32 type, f32 x, f32 y, f32 w, f32 h) {
    Mtx m0a;
    Mtx m0b;
    Mtx m1a;
    Mtx m1b;
    Mtx m2a;
    Mtx m2b;
    GXTexObj t0a;
    GXTexObj t0b;
    GXTexObj t1a;
    GXTexObj t1b;
    GXTexObj t2a;
    GXTexObj t2b;

    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);

    if (type == 0) {
        NAME_TEX(t0a, 0x13, m0a, w - 16.0f, 32.0f);
        nameQuad(x, y, w - 16.0f, 32.0f);
        NAME_TEX(t0b, 0x14, m0b, 16.0f, 32.0f);

        nameQuad((x + w) - 16.0f, y, 16.0f, 32.0f);
    } else if (type == 1) {
#ifdef TTYD_BACKEND_AURORA
        /* Remake menus and windows: the remake's name pill (port/src/aurora/remake_labels_aurora.c) */
        if (portRemakeNameDisp(x, y, w, 32.0f)) {
            return;
        }
#endif
        NAME_TEX(t1a, 0x15, m1a, w - 16.0f, 32.0f);
        nameQuad(x, y, w - 16.0f, 32.0f);
        NAME_TEX(t1b, 0x16, m1b, 16.0f, 32.0f);

        nameQuad((x + w) - 16.0f, y, 16.0f, 32.0f);
    } else if (type == 2) {
        NAME_TEX(t2a, 0x78, m2a, w - 8.0f, 24.0f);
        nameQuad(x, y, w - 8.0f, 24.0f);
        NAME_TEX(t2b, 0x79, m2b, 8.0f, 24.0f);

        nameQuad((x + w) - 8.0f, y, 8.0f, 24.0f);
    }
}

#include "driver/animdrv.h"
#ifdef PORT_MODS
#include "port/hooks/src_window_win_root.h"
#endif

/** Draws win.tpl texture id stretched over a width x height quad at (x, y), for the book and journal grid frames. */
static inline void winBookTex(WindowWork* w, s32 id, f32 x, f32 y, f32 width, f32 height) {
    GXTexObj obj;
    Mtx m;
    f64 aw;
    f64 ah;

    TEXGetGXTexObjFromPalette((TEXPalette*)*w->res->data, &obj, id);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    ah = __fabs(height);
    aw = __fabs(width);
    PSMTXScale(m, (f32)aw / GXGetTexObjWidth(&obj), (f32)ah / GXGetTexObjHeight(&obj), 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - height, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/**
 * Draws an open two-page book at (x, y).
 * a == 0 is a Super Luigi book read from the Items page:
 * the two current pages of luigi_book_list text and, from JP on,
 * an animated page-turn prompt (more pages or the end).
 * a == 1 is the Journal's Tattle Log book, 32 shorter, with eight entry slots in two columns.
 */
void PORT_HOOKABLE(winBookGX)(WindowWork* w, s32 a, f32 x, f32 y) {
    f32 off;
    s32 i;

    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    if (a == 0) {
        off = 0.0f;
    } else {
        off = 32.0f;
    }

    winBookTex(w, 0x33, 8.0f + x, y - 8.0f, 432.0f, 256.0f - off);
    winBookTex(w, 0x28, x, y, 16.0f, 8.0f);
    winBookTex(w, 0x2C, (16.0f + x), y, 184.0f, 8.0f);
    winBookTex(w, 0x26, (184.0f + (16.0f + x)), y, 48.0f, 16.0f);
    winBookTex(w, 0x2D, (48.0f + (184.0f + (16.0f + x))), y, 184.0f, 8.0f);
    winBookTex(w, 0x2A, (184.0f + (48.0f + (184.0f + (16.0f + x)))), y, 16.0f, 8.0f);
    winBookTex(w, 0x30, x, y - 8.0f, 8.0f, 256.0f - off);
    winBookTex(w, 0x32, 8.0f + (184.0f + (16.0f + x)), y - 16.0f, 16.0f, 248.0f - off);
    winBookTex(w, 0x31, 8.0f + (184.0f + (48.0f + (184.0f + (16.0f + x)))), y - 8.0f, 8.0f, 256.0f - off);
    winBookTex(w, 0x29, x, y - 8.0f - 256.0f + off, 16.0f, 16.0f);
    winBookTex(w, 0x2E, (16.0f + x), y - 8.0f - 256.0f + off, 184.0f, 16.0f);
    winBookTex(w, 0x27, (184.0f + (16.0f + x)), y - 8.0f - 256.0f + off, 48.0f, 24.0f);
    winBookTex(w, 0x2F, (48.0f + (184.0f + (16.0f + x))), y - 8.0f - 256.0f + off, 184.0f, 16.0f);
    winBookTex(w, 0x2B, (184.0f + (48.0f + (184.0f + (16.0f + x)))), y - 8.0f - 256.0f + off, 16.0f, 16.0f);

    if (a == 1) {
        for (i = 0; i < 8; i++) {
            winBookTex(w, 0x34, (16.0f + x) + (i % 2) * 216, y - 32.0f - (i / 2) * 48, 192.0f, 32.0f);
        }
    }

    if (a == 0) {
        s32 pose;
        AnimData* anim;
        f32 lx;

        winFontInit();
        lx = 20.0f + x;
        winFontSetLabel((Vec){lx, y - 14.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, (GXColor){0x00, 0x00, 0x00, 0xFF},
                        luigi_book_list[w->item.bookIdx][w->item.bookPage * 2]);
        winFontSetLabel((Vec){220.0f + lx, y - 14.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, (GXColor){0x00, 0x00, 0x00, 0xFF},
                        luigi_book_list[w->item.bookIdx][w->item.bookPage * 2 + 1]);
#if VERSION >= VERSION_JP
        pose = L_msgGetWork()->poseId;
        anim = animPoseGetAnimDataPtr(pose);
        if (w->item.bookPage < w->item.bookPages - 1) {
            animPoseSetAnim(pose, "HOS_C_1", 0);
        } else {
            animPoseSetAnim(pose, "HOS_E_1", 0);
        }
        animPoseSetLocalTime(pose, gp->retraceCount % (s32)anim->loopInfo[2]);
        animPoseMain(pose);
        animPoseDraw(pose, 425.0f + x, y - 275.0f, 0.0f, 180.0f, 5.0f, 2);
#endif
    }
}

/** Draws texture id of the given TPL stretched over a w x h quad at (x, y), for winHalfBookGX. */
static inline void winHalfBookQuad(TEXPalette* tpl, s32 id, f32 x, f32 y, f32 w, f32 h) {
    GXTexObj obj;
    Mtx m;
    f64 aw;
    f64 ah;

    TEXGetGXTexObjFromPalette(tpl, &obj, id);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    ah = __fabs(h);
    aw = __fabs(w);
    MTXScale(m, (f32)aw / (f32)GXGetTexObjWidth(&obj), (f32)ah / (f32)GXGetTexObjHeight(&obj), 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/**
 * Draws a single-page book frame at (x, y) from the given TPL,
 * first as a half-transparent black shadow offset by (8, -8), then in full colour.
 * Used by the Tattle card display in win_log.c (monosiri_disp). a is not used.
 */
void PORT_HOOKABLE(winHalfBookGX)(TEXPalette* tpl, s32 a, f32 x, f32 y) {
    s32 i;
    Mtx m;

    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            GXSetChanMatColor(GX_COLOR0A0, (GXColor){0x00, 0x00, 0x00, 0x80});
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            GXSetZCompLoc(GX_TRUE);
            GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
            GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
            MTXTrans(m, 8.0f, -8.0f, 0.0f);
            MTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
            GXLoadPosMtxImm(m, 0);
            GXSetCurrentMtx(0);
        } else {
            GXSetChanMatColor(GX_COLOR0A0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
            GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
            GXSetCurrentMtx(0);
        }
        winHalfBookQuad(tpl, 0x33, x + 8.0f, y - 8.0f, 320.0f, 248.0f);
        winHalfBookQuad(tpl, 0x28, x, y, 16.0f, 8.0f);
        winHalfBookQuad(tpl, 0x35, x + 16.0f, y, 248.0f, 8.0f);
        winHalfBookQuad(tpl, 0x26, x + 16.0f + 248.0f, y, 48.0f, 16.0f);
        winHalfBookQuad(tpl, 0x3B, x + 16.0f + 248.0f + 48.0f, y, 24.0f, 16.0f);
        winHalfBookQuad(tpl, 0x30, x, y - 8.0f, 8.0f, 248.0f);
        winHalfBookQuad(tpl, 0x32, x + 16.0f + 248.0f + 8.0f, y - 16.0f, 16.0f, 240.0f);
        winHalfBookQuad(tpl, 0x36, x + 16.0f, y - 200.0f, 248.0f, 40.0f);
        winHalfBookQuad(tpl, 0x3A, x, y - 256.0f, 16.0f, 8.0f);
        winHalfBookQuad(tpl, 0x38, x + 32.0f, y - 256.0f, -16.0f, 8.0f);
        winHalfBookQuad(tpl, 0x38, x + 32.0f, y - 256.0f, 240.0f, 8.0f);
        winHalfBookQuad(tpl, 0x39, x + 272.0f, y - 256.0f, 16.0f, 8.0f);
        winHalfBookQuad(tpl, 0x38, x + 288.0f, y - 256.0f, 16.0f, 8.0f);
        winHalfBookQuad(tpl, 0x38, x + 320.0f, y - 256.0f, -16.0f, 8.0f);
        winHalfBookQuad(tpl, 0x38, x + 320.0f, y - 256.0f, 16.0f, 8.0f);
        winHalfBookQuad(tpl, 0x3C, x + 328.0f, y - 16.0f, 8.0f, 240.0f);
    }
}

/**
 * Draws the mail window's frame at (x, y) for winMailDisp,
 * then leaves the scissor clipped to the letter list area (winMailDisp restores it).
 */
void PORT_HOOKABLE(winMailGX)(WindowWork* wp, f32 x, f32 y) {
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    winRootTexQuad(wp, 0x4D, x, y, 32, 24);
    winRootTexQuad(wp, 0x63, x + 32, y, 344, 24);
    winRootTexQuad(wp, 0x64, x + 200, y, 16, 24);
    winRootTexQuad(wp, 0x55, x + 32, y - 24, 344, 8);
    winRootTexQuad(wp, 0x4E, x + 32 + 72 + 40 + 48 + 16 + 112 + 40 + 16, y, 40, 24);
    winRootTexQuad(wp, 0x51, x, y - 24, 16, 248);
    winRootTexQuad(wp, 0x55, x + 16, y - 24, 16, 248);
    winRootTexQuad(wp, 0x55, x + 16 + 16 + 72 + 8 + 248 + 16, y - 24, 16, 248);
    winRootTexQuad(wp, 0x51, x + 16 + 16 + 72 + 8 + 248 + 16 + 16, y - 24, 16, 248);
    winRootTexQuad(wp, 0x52, x + 16 + 16 + 72 + 8 + 248 + 16 + 16 + 16, y - 24, 8, 248);
    winRootTexQuad(wp, 0x5C, x + 32, y - 32, 344, 240);
    winRootTexQuad(wp, 0x55, x + 32, y - 248, 344, 24);
    winRootTexQuad(wp, 0x4F, x, y - 272, 32, 32);
    winRootTexQuad(wp, 0x53, x + 32, y - 272, 344, 32);
    winRootTexQuad(wp, 0x50, x + 32 + 344, y - 272, 40, 32);
    winRootTexQuad(wp, 0x54, x + 16, y - 24 - 8, 8, -8);
    winRootTexQuad(wp, 0x54, x + 384 + 8, y - 24 - 8, -8, -8);
    winRootTexQuad(wp, 0x54, x + 16, y - 264, 8, 8);
    winRootTexQuad(wp, 0x54, x + 384 + 8, y - 264, -8, 8);
    GXSetScissor(x + 304 + 32, 240 - y + 32 + 1, 344, 200);
}

/**
 * Draws a Journal collection grid ("hako" = box) at (x, y): a == 0 the badge log, 1 the recipe log.
 * Pages of 7x4 cells scroll vertically; found badges (GSWF_BADGE_FOUND_BASE) and cooked recipes show their icon,
 * the rest a blank mark. Adds page-up/down arrows and the "msg_menu_sort_narabikae" sort hint.
 */
void PORT_HOOKABLE(winHakoGX)(WindowWork* w, s32 a, f32 x, f32 y) {
    u32 c0;
    u32 c1;
    f32 scroll;
    s32 ofs;
    s32 j;
    s32 i;
    s32 py;
    s32 k;
    s32 idx;
    s32 id;
    f32 yy;
    const char* msg;
    f32 mw;
    f32 fx;
    s32 npages;
    s32 p;
    s32 page;
    s32 num;

    if (a == 0) {
        scroll = w->log.badge.scroll;
        num = w->log.badge.num;
        page = w->log.badge.idx;
    } else {
        scroll = w->log.recipe.scroll;
        num = w->log.recipe.num;
        page = w->log.recipe.idx;
    }

    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
#ifdef TARGET_PC
    {
        /* (the Start menu fitted over the help box on a short screen: the box's scissor with it) */
        float sx = 304.0f + x, sy = 240.0f - y, sw = 400.0f, sh = 228.0f;
        portStartMenuFitScissor(&sx, &sy, &sw, &sh);
        GXSetScissor((u32)sx, (u32)sy, (u32)(sw + 0.5f), (u32)(sh + 0.5f));
    }
#else
    GXSetScissor(304.0f + x, 240.0f - y, 400, 228);
#endif

    ofs = a * 13;
#ifdef TARGET_PC
    j = 0; /* the page cull test reads j before the row loop first sets it */
#endif
    for (p = 0; p < (num + 27) / 28; p++) {
        py = p * 232;
        if (scroll + (y - j * 56) - py > 400.0f || scroll + (y - j * 56) - py < -400.0f) {
            continue;
        }
        if ((ofs != 0 && p == 2) || (ofs != 1 && p == 3)) {
            winBookTex(w, (a * 13 + 0x7B), x, y + scroll - p * 232, 56.0f, 56.0f);
            winBookTex(w, (a * 13 + 0x7D), x, y - 56.0f + scroll - p * 232, 8.0f, 8.0f);
            winBookTex(w, (a * 13 + 0x7E), 8.0f + x, y - 56.0f + scroll - p * 232, 48.0f, 8.0f);
            winBookTex(w, (a * 13 + 0x85), 56.0f + x, y + scroll - p * 232, 8.0f, 8.0f);
            winBookTex(w, (a * 13 + 0x84), 56.0f + x, y - 8.0f + scroll - p * 232, 8.0f, 48.0f);
            winBookTex(w, (a * 13 + 0x81), 56.0f + x, y - 56.0f + scroll - p * 232, 8.0f, 8.0f);
            break;
        }
        for (i = 0; i < 7; i++) {
            for (j = 0; j < 4; j++) {
                winBookTex(w, (a * 13 + 0x7B) + ((i + j * 7) & 1), x + i * 56, scroll + (y - j * 56) - py, 56.0f, 56.0f);
            }
        }
        c0 = (a * 13 + 0x7D);
        c1 = (a * 13 + 0x7E);
        for (i = 0; i < 7; i++) {
            if (i == 0) {
                id = c0;
            } else if (i & 1) {
                id = (a * 13 + 0x7F);
            } else {
                id = (a * 13 + 0x86);
            }
            winBookTex(w, id, x + i * 56, y - 224.0f + scroll - py, 8.0f, 8.0f);
            if ((i & 1) == 0) {
                id = c1;
            } else {
                id = (a * 13 + 0x80);
            }
            winBookTex(w, id, 8.0f + (x + i * 56), y - 224.0f + scroll - py, 48.0f, 8.0f);
        }
        c0 = (a * 13 + 0x85);
        c1 = (a * 13 + 0x84);
        for (i = 0; i < 4; i++) {
            if (i == 0) {
                id = c0;
            } else if (i & 1) {
                id = (a * 13 + 0x83);
            } else {
                id = (a * 13 + 0x87);
            }
            winBookTex(w, id, 392.0f + x, scroll + (y - i * 56) - py, 8.0f, 8.0f);
            if ((i & 1) == 0) {
                id = c1;
            } else {
                id = (a * 13 + 0x82);
            }
            winBookTex(w, id, 392.0f + x, scroll + (y - i * 56 - 8.0f) - py, 8.0f, 48.0f);
        }
        winBookTex(w, (a * 13 + 0x81), 392.0f + x, y - 224.0f + scroll - py, 8.0f, 8.0f);
    }

    npages = (num + 27) / 28;
    winTexInit((TEXPalette*)*w->res->data);
    for (p = 0; p < npages; p++) {
        if (scroll + (y - j * 56) - p * 232 > 400.0f || scroll + (y - j * 56) - p * 232 < -400.0f) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 7; i++) {
                s32 n = p * 28 + j * 7 + i;
                if (n >= num) {
                    continue;
                }
                yy = scroll + (y - j * 56) - p * 232 - 28.0f;
                if (ofs == 0) {
                    if (swGet(w->log.badgeIds[n] + GSWF_BADGE_FOUND_BASE)) {
                        continue;
                    }
                } else {
                    if (swGet(WIN_RECIPE_COOKED_SW(w->log.recipeIds[n]))) {
                        continue;
                    }
                }
                winTexSet(0x97, (Vec){4.0f + (24.0f + (x + i * 56)), yy, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                          (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            }
        }
    }

    winIconInit();
    for (p = 0; p < npages; p++) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 7; i++) {
                s32 n = p * 28 + j * 7 + i;
                s32 icon;
                if (n >= num) {
                    continue;
                }
                yy = scroll + (y - j * 56) - p * 232 - 28.0f;
                if (ofs == 0) {
                    if (!swGet(w->log.badgeIds[n] + GSWF_BADGE_FOUND_BASE)) {
                        continue;
                    }
                    icon = itemDataTable[w->log.badgeIds[n] + BADGE_MIN].icon_id;
                } else {
                    if (!swGet(WIN_RECIPE_COOKED_SW(w->log.recipeIds[n]))) {
                        continue;
                    }
                    icon = itemDataTable[w->log.recipeIds[n] + WIN_RECIPE_MIN].icon_id;
                }
                winIconSet(icon, (Vec){4.0f + (24.0f + (x + i * 56)), yy, 0.0f}, (Vec){0.8f, 0.8f, 0.8f},
                           (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            }
        }
    }

    GXSetScissor(0, 0, 608, 480);
    if (page > 0) {
        winTexInit((TEXPalette*)*w->res->data);
        fx = WIN_ARROWS_X(395.0f + x, 40.0f + y, y - 250.0f);
        winTexSet(0x17, (Vec){fx, 15.0f + y, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        winIconInit();
        winIconSet(ICON_07E, (Vec){fx, y, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    }
    if (num > page * 28 + 28) {
        winTexInit((TEXPalette*)*w->res->data);
        fx = WIN_ARROWS_X(395.0f + x, 40.0f + y, y - 250.0f);
        winTexSet(0x17, (Vec){fx, y - 235.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        winIconInit();
        winIconSet(ICON_080, (Vec){fx, y - 220.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    }

    msg = msgSearch("msg_menu_sort_narabikae");
    mw = 0.7f * FontGetMessageWidth(msg);
    winFontInit();
    fx = x + (380.0f - mw);
    winFontSet((Vec){fx, y - 228.0f, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, (GXColor){0x00, 0x00, 0x00, 0xFF}, msg);
    winIconInit();
    winIconSet(ICON_217, (Vec){fx - 30.0f, y - 237.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
}

/** Draws win.tpl texture id stretched over a w x h quad at (x, y), for winWazaGX. */
static inline void winWazaQuad(WindowWork* wp, s32 id, f32 x, f32 y, f32 w, f32 h) {
    GXTexObj obj;
    Mtx m;
    f64 aw;
    f64 ah;

    TEXGetGXTexObjFromPalette((TEXPalette*)*wp->res->data, &obj, id);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    ah = __fabs(h);
    aw = __fabs(w);
    MTXScale(m, (f32)aw / (f32)GXGetTexObjWidth(&obj), (f32)ah / (f32)GXGetTexObjHeight(&obj), 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/**
 * Draws the w x h panel behind a move list ("waza" = moves) at (x, y), with a 32-high header strip;
 * used on Mario's and the Party page. a is not used.
 */
void PORT_HOOKABLE(winWazaGX)(WindowWork* wp, s32 a, f32 x, f32 y, f32 w, f32 h) {
    f32 w1;

#ifdef TTYD_BACKEND_AURORA
    /* Remake menus and windows: the remake's moves window in the page's colour (port/src/aurora/remake_labels_aurora.c) */
    if (portRemakeWazaDisp(x, y, w, h)) {
        return;
    }
#endif
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);

#ifdef TARGET_PC
    if (a == 2) {
        /* (one column, no FP's: Sticker Star's Ask Kersti list, whose rows ran through the FP column's dotted
           divider, playtest 12-06 "partner menu error") */
        winWazaQuad(wp, 0x98, x, y, w - 16.0f, 32.0f);
        winWazaQuad(wp, 0x9B, x + (w - 16.0f), y, 16.0f, 32.0f);
        winWazaQuad(wp, 0xA2, x, y - 32.0f, w - 8.0f, h - 32.0f - 16.0f);
        winWazaQuad(wp, 0xA1, x + (w - 8.0f), y - 32.0f, 8.0f, h - 32.0f - 16.0f);
        winWazaQuad(wp, 0x9C, x, y - (h - 16.0f), w - 16.0f, 16.0f);
        winWazaQuad(wp, 0x9D, x + (w - 16.0f), y - (h - 16.0f), 16.0f, 16.0f);
        return;
    }
#endif
    w1 = 0.75f * w;
    winWazaQuad(wp, 0x98, x, y, w1, 32.0f);
    winWazaQuad(wp, 0x9A, x + w1, y, w - w1 - 16.0f, 32.0f);
    winWazaQuad(wp, 0x9B, x + (w - 16.0f), y, 16.0f, 32.0f);
    winWazaQuad(wp, 0xA2, x, y - 32.0f, w1, h - 32.0f - 16.0f);
    winWazaQuad(wp, 0x9E, x + w1, y - 32.0f, w - w1 - 8.0f, h - 32.0f - 16.0f);
    winWazaQuad(wp, 0xA1, x + (w - 8.0f), y - 32.0f, 8.0f, h - 32.0f - 16.0f);
    winWazaQuad(wp, 0x9E, x + w1, y - (h - 16.0f), w - w1 - 8.0f, 8.0f);
    winWazaQuad(wp, 0xA1, x + (w - 8.0f), y - (h - 16.0f), 8.0f, 8.0f);
    winWazaQuad(wp, 0x9C, x, y - (h - 16.0f), w1, 16.0f);
    winWazaQuad(wp, 0x9F, x + w1, y - (h - 8.0f), w - w1 - 16.0f, 8.0f);
    winWazaQuad(wp, 0x9D, x + (w - 16.0f), y - (h - 16.0f), 16.0f, 16.0f);
}

/** Sort options (Z) of the Items list: by name or by type. */
WinSortData sort_1[] = {
    {"msg_menu_sort_aiueo", sort_1_1_func},
    {"msg_menu_sort_kind", sort_1_2_func},
    {NULL, NULL},
};
/** Sort options of the Important Items list: by name or by type. */
WinSortData sort_2[] = {
    {"msg_menu_sort_aiueo", sort_2_1_func},
    {"msg_menu_sort_kind", sort_2_2_func},
    {NULL, NULL},
};
/** Sort options of the full badge list: by name, by type or by BP cost. */
WinSortData sort_3[] = {
    {"msg_menu_sort_aiueo", sort_3_1_func},
    {"msg_menu_sort_kind", sort_3_2_func},
    {"msg_menu_sort_bp", sort_3_3_func},
    {NULL, NULL},
};
/** Sort options of the equipped badge list: by name, by type or by BP cost. */
WinSortData sort_4[] = {
    {"msg_menu_sort_aiueo", sort_4_1_func},
    {"msg_menu_sort_kind", sort_4_2_func},
    {"msg_menu_sort_bp", sort_4_3_func},
    {NULL, NULL},
};
/** Sort options of the Journal's badge log: by name, by type or by BP cost. */
WinSortData sort_5[] = {
    {"msg_menu_sort_aiueo", sort_5_1_func},
    {"msg_menu_sort_kind", sort_5_2_func},
    {"msg_menu_sort_bp", sort_5_3_func},
    {NULL, NULL},
};
/** Sort options of the Journal's recipe log: by name or by type. */
WinSortData sort_6[] = {
    {"msg_menu_sort_aiueo", sort_6_1_func},
    {"msg_menu_sort_kind", sort_6_2_func},
    {NULL, NULL},
};
// The demo still gives every listed enemy its own number; retail later merged
// variants that share an entry.
#if VERSION <= VERSION_DEMO_JP
/** Demo: the Tattle Log number of each enemy, by tattle entry; the Journal shows and sorts by it. */
u8 enemy_monoshiri_sort_table[] = {
    0x00, 0x01, 0x02, 0x03, 0x2F, 0x30, 0x94, 0x2A, 0x62, 0x95, 0x96, 0x12, 0x24, 0x97, 0x0A, 0x0B,
    0x32, 0x14, 0x4D, 0x54, 0x33, 0x98, 0x15, 0x63, 0x43, 0x38, 0x4F, 0x3E, 0x6B, 0x6E, 0x6F, 0x79,
    0x7A, 0x7B, 0x75, 0x99, 0x7D, 0x0C, 0x0D, 0x36, 0x1B, 0x1D, 0x4E, 0x56, 0x2C, 0x2D, 0x23, 0x0E,
    0x0F, 0x25, 0x7E, 0x26, 0x7F, 0x27, 0x80, 0x2B, 0x18, 0x19, 0x1A, 0x5A, 0x13, 0x50, 0x51, 0x29,
    0x66, 0x67, 0x04, 0x05, 0x06, 0x3C, 0x3D, 0x52, 0x1F, 0x20, 0x40, 0x47, 0x48, 0x68, 0x9A, 0x9B,
    0x9C, 0x9D, 0x9E, 0x9F, 0x4A, 0x4B, 0x34, 0x35, 0x39, 0x21, 0x5B, 0x5C, 0x57, 0x69, 0xA0, 0xA1,
    0xA2, 0xA3, 0xA4, 0x76, 0x81, 0x82, 0x83, 0x44, 0x37, 0x22, 0x49, 0x6A, 0xA5, 0xA6, 0xA7, 0xA8,
    0x45, 0x3A, 0x53, 0x70, 0x71, 0x72, 0x73, 0x6C, 0x6D, 0x76, 0xA9, 0x41, 0x4C, 0x5D, 0x5E, 0x59,
    0x5F, 0x84, 0x16, 0x17, 0x64, 0x79, 0x7A, 0x68, 0x8C, 0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93,
    0x29, 0x28, 0x78, 0x74, 0x7C, 0x7C, 0x7C, 0x7C, 0x7C, 0x07, 0x08, 0x09, 0x10, 0x11, 0x2E, 0x1C,
    0x1E, 0x60, 0x3B, 0x31, 0x3F, 0x55, 0x46, 0x42, 0x58, 0x61, 0x8B, 0x65, 0xAC, 0xAD, 0xAE, 0xAF,
    0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF,
    0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF,
    0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6,
};
#else
/**
 * The Tattle Log number of each enemy, by tattle entry; variants that share a log entry share its number.
 * The Journal's Tattle Log shows it before each name and sorts by it.
 */
u8 enemy_monoshiri_sort_table[] = {
    0x00, 0x01, 0x02, 0x03, 0x2F, 0x30, 0x94, 0x2A, 0x62, 0x95, 0x96, 0x12, 0x24, 0x24, 0x0A, 0x0B,
    0x32, 0x14, 0x4D, 0x54, 0x33, 0x32, 0x15, 0x63, 0x43, 0x38, 0x4F, 0x3E, 0x6B, 0x6E, 0x6F, 0x79,
    0x7A, 0x7B, 0x75, 0x99, 0x01, 0x0C, 0x0D, 0x36, 0x1B, 0x1D, 0x4E, 0x56, 0x2C, 0x2D, 0x23, 0x0E,
    0x0F, 0x25, 0x25, 0x26, 0x26, 0x27, 0x27, 0x2B, 0x18, 0x19, 0x1A, 0x5A, 0x13, 0x50, 0x51, 0x29,
    0x66, 0x67, 0x04, 0x05, 0x06, 0x3C, 0x3D, 0x52, 0x1F, 0x20, 0x40, 0x47, 0x48, 0x68, 0x9A, 0x9B,
    0x9C, 0x9D, 0x9E, 0x9F, 0x4A, 0x4B, 0x34, 0x35, 0x39, 0x21, 0x5B, 0x5C, 0x57, 0x69, 0xA0, 0xA1,
    0xA2, 0xA3, 0xA4, 0x77, 0x6B, 0x6B, 0x6B, 0x44, 0x37, 0x22, 0x49, 0x6A, 0xA5, 0xA6, 0xA7, 0xA8,
    0x45, 0x3A, 0x53, 0x70, 0x71, 0x72, 0x73, 0x6C, 0x6D, 0x76, 0xA9, 0x41, 0x4C, 0x5D, 0x5E, 0x59,
    0x5F, 0x5F, 0x16, 0x17, 0x64, 0x79, 0x7A, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68, 0x68,
    0x29, 0x28, 0x78, 0x74, 0x7C, 0x7C, 0x7C, 0x7C, 0x7C, 0x07, 0x08, 0x09, 0x10, 0x11, 0x2E, 0x1C,
    0x1E, 0x60, 0x3B, 0x31, 0x3F, 0x55, 0x46, 0x42, 0x58, 0x61, 0x61, 0x65, 0xAC, 0xAD, 0xAE, 0xAF,
    0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF,
    0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF,
    0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6,
};
#endif

// Sort menu entries (sort_data[type]) and their handlers: 0 items, 1 important items, 2 all badges, 3 equipped badges,
// 4 Journal badge log, 5 recipe log, 6 Tattle Log, 7 mail. Each handler flips sortRev, so picking the same option again
// reverses the order, and puts the list cursor back at the top.

/** Items list by name (pouchSortItem 0, reversed 7), then rebuilds the page list. */
static void sort_1_1_func(WindowWork* wp) {
    s32 sel = wp->item.cursor[0];
    s32 mode;

    pouchGetHaveItemCnt();
    pouchHaveItem(sel);
    mode = 7;
    if (!wp->sortRev) {
        mode = 0;
    }
    pouchSortItem(mode);
    wp->sortRev = 1 - wp->sortRev;
    winMakeSkipList(wp);
    wp->item.cursor[0] = 0;
    wp->item.page[0] = wp->item.cursor[0] / 10;
}

/** Items list by type (pouchSortItem 1, reversed 8). */
static void sort_1_2_func(WindowWork* wp) {
    s32 sel = wp->item.cursor[0];

    pouchGetHaveItemCnt();
    pouchHaveItem(sel);
    pouchSortItem(!wp->sortRev ? 1 : 8);
    wp->sortRev = 1 - wp->sortRev;
    winMakeSkipList(wp);
    wp->item.cursor[0] = 0;
    wp->item.page[0] = wp->item.cursor[0] / 10;
}

/** Important items list by name (pouchSortItem 2, reversed 9). */
static void sort_2_1_func(WindowWork* wp) {
    pouchSortItem(!wp->sortRev ? 2 : 9);
    wp->sortRev = 1 - wp->sortRev;
    winMakeSkipList(wp);
    wp->item.cursor[1] = 0;
    wp->item.page[1] = wp->item.cursor[1] / 10;
}

/** Important items list by type (pouchSortItem 3, reversed 10). */
static void sort_2_2_func(WindowWork* wp) {
    pouchSortItem(!wp->sortRev ? 3 : 10);
    wp->sortRev = 1 - wp->sortRev;
    winMakeSkipList(wp);
    wp->item.cursor[1] = 0;
    wp->item.page[1] = wp->item.cursor[1] / 10;
}

/** Badges page, all badges by name (pouchSortItem 4, reversed 11), then rebuilds the equipped list. */
static void sort_3_1_func(WindowWork* wp) {
    s32 sel = wp->badge.sel[0];

    pouchGetHaveBadgeCnt();
    pouchHaveBadge(sel);
    pouchSortItem(!wp->sortRev ? 4 : 11);
    wp->sortRev = 1 - wp->sortRev;
    winMakeEquipList(wp);
    wp->badge.sel[0] = 0;
    wp->badge.page[0] = wp->badge.sel[0] / 8;
}

/** All badges by type (pouchSortItem 5, reversed 12). */
static void sort_3_2_func(WindowWork* wp) {
    s32 sel = wp->badge.sel[0];

    pouchGetHaveBadgeCnt();
    pouchHaveBadge(sel);
    pouchSortItem(!wp->sortRev ? 5 : 12);
    wp->sortRev = 1 - wp->sortRev;
    winMakeEquipList(wp);
    wp->badge.sel[0] = 0;
    wp->badge.page[0] = wp->badge.sel[0] / 8;
}

/**
 * All badges by BP cost (pouchSortItem 6, reversed 13).
 * The demo sorts by name first; retail just repeats the BP sort.
 */
static void sort_3_3_func(WindowWork* wp) {
    s32 sel = wp->badge.sel[0];

    pouchGetHaveBadgeCnt();
    pouchHaveBadge(sel);
#if VERSION <= VERSION_DEMO_JP
    pouchSortItem(!wp->sortRev ? 4 : 11);
#else
    pouchSortItem(!wp->sortRev ? 6 : 13);
#endif
    pouchSortItem(!wp->sortRev ? 6 : 13);
    wp->sortRev = 1 - wp->sortRev;
    winMakeEquipList(wp);
    wp->badge.sel[0] = 0;
    wp->badge.page[0] = wp->badge.sel[0] / 8;
}

#if VERSION <= VERSION_DEMO_JP
/** The demo sorts the equipped list through the pouch, like the owned list. */
static void sort_4_1_func(WindowWork* wp) {
    pouchSortItem(!wp->sortRev ? 4 : 11);
    wp->sortRev = 1 - wp->sortRev;
    winMakeEquipList(wp);
    wp->badge.sel[1] = 0;
    wp->badge.page[1] = wp->badge.sel[1] / 8;
}

/** Demo: equipped badges by type, through the pouch (modes 5/12). */
static void sort_4_2_func(WindowWork* wp) {
    pouchSortItem(!wp->sortRev ? 5 : 12);
    wp->sortRev = 1 - wp->sortRev;
    winMakeEquipList(wp);
    wp->badge.sel[1] = 0;
    wp->badge.page[1] = wp->badge.sel[1] / 8;
}

/** Demo: equipped badges by name, then by BP cost, through the pouch. */
static void sort_4_3_func(WindowWork* wp) {
    pouchSortItem(!wp->sortRev ? 4 : 11);
    pouchSortItem(!wp->sortRev ? 6 : 13);
    wp->sortRev = 1 - wp->sortRev;
    winMakeEquipList(wp);
    wp->badge.sel[1] = 0;
    wp->badge.page[1] = wp->badge.sel[1] / 8;
}
#else
/**
 * qqsort compare for the equipped badge list (WinBadgeEnt) by name;
 * names go through pouchHiraToKata so hiragana and katakana sort together.
 */
s32 N_compare_func4_1(const void* a, const void* b) {
    const WinBadgeEnt* ea = a;
    const WinBadgeEnt* eb = b;
    char buf1[128];
    char buf2[128];
    s16 ia = ea->id;
    s16 ib = eb->id;

    pouchHiraToKata(msgSearch(itemDataTable[ia].name), buf1);
    pouchHiraToKata(msgSearch(itemDataTable[ib].name), buf2);
    return strcmp(buf1, buf2);
}

/** Reverse of N_compare_func4_1. */
s32 N_compare_func4_1_r(const void* a, const void* b) {
    const WinBadgeEnt* ea = a;
    const WinBadgeEnt* eb = b;
    char buf1[128];
    char buf2[128];
    s16 ia = ea->id;
    s16 ib = eb->id;

    pouchHiraToKata(msgSearch(itemDataTable[ia].name), buf1);
    pouchHiraToKata(msgSearch(itemDataTable[ib].name), buf2);
    return strcmp(buf2, buf1);
}

/** qqsort compare for the equipped badge list by the item table's type_sort_order. */
s32 N_compare_func4_2(const void* a, const void* b) {
    const WinBadgeEnt* ea = a;
    const WinBadgeEnt* eb = b;
    s16 ia = itemDataTable[(s16)ea->id].type_sort_order;
    s16 ib = itemDataTable[(s16)eb->id].type_sort_order;

    if (ia > ib) {
        return 1;
    } else if (ia < ib) {
        return -1;
    }
    return 0;
}

/** Reverse of N_compare_func4_2. */
s32 N_compare_func4_2_r(const void* a, const void* b) {
    const WinBadgeEnt* ea = a;
    const WinBadgeEnt* eb = b;
    s16 ia = itemDataTable[(s16)ea->id].type_sort_order;
    s16 ib = itemDataTable[(s16)eb->id].type_sort_order;

    if (ia < ib) {
        return 1;
    } else if (ia > ib) {
        return -1;
    }
    return 0;
}

/** Equipped badges by name, sorting the page's own list (badge.list) rather than the pouch. */
static void sort_4_1_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->badge.list, wp->badge.count, sizeof(WinBadgeEnt), N_compare_func4_1);
    } else {
        qqsort(wp->badge.list, wp->badge.count, sizeof(WinBadgeEnt), N_compare_func4_1_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->badge.sel[1] = 0;
    wp->badge.page[1] = wp->badge.sel[1] / 8;
}

/** Equipped badges by type (badge.list). */
static void sort_4_2_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->badge.list, wp->badge.count, sizeof(WinBadgeEnt), N_compare_func4_2);
    } else {
        qqsort(wp->badge.list, wp->badge.count, sizeof(WinBadgeEnt), N_compare_func4_2_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->badge.sel[1] = 0;
    wp->badge.page[1] = wp->badge.sel[1] / 8;
}

/** Equipped badges by BP cost, ties by type, with an in-place exchange sort of badge.list. */
static void sort_4_3_func(WindowWork* wp) {
    ItemData* db;
    ItemData* da;
    WinBadgeEnt tmp;
    s32 i;
    BOOL swap;
    s32 j;

    if (!wp->sortRev) {
        for (i = 0; i < wp->badge.count - 1; i++) {
            for (j = i + 1; j < wp->badge.count; j++) {
                da = &itemDataTable[(s16)wp->badge.list[i].id];
                db = &itemDataTable[(s16)wp->badge.list[j].id];
                swap = FALSE;

                if (da->bp_cost > db->bp_cost) {
                    swap = TRUE;
                } else if (da->bp_cost == db->bp_cost) {
                    if (da->type_sort_order > db->type_sort_order) {
                        swap = TRUE;
                    }
                }
                if (swap) {
                    tmp = wp->badge.list[i];
                    wp->badge.list[i] = wp->badge.list[j];
                    wp->badge.list[j] = tmp;
                }
            }
        }
    } else {
        for (i = 0; i < wp->badge.count - 1; i++) {
            for (j = i + 1; j < wp->badge.count; j++) {
                da = &itemDataTable[(s16)wp->badge.list[i].id];
                db = &itemDataTable[(s16)wp->badge.list[j].id];
                swap = FALSE;

                if (da->bp_cost < (&itemDataTable[(s16)wp->badge.list[j].id])->bp_cost) {
                    swap = TRUE;
                } else if (da->bp_cost == (&itemDataTable[(s16)wp->badge.list[j].id])->bp_cost) {
                    if (da->type_sort_order < (&itemDataTable[(s16)wp->badge.list[j].id])->type_sort_order) {
                        swap = TRUE;
                    }
                }
                if (swap) {
                    tmp = wp->badge.list[i];
                    wp->badge.list[i] = wp->badge.list[j];
                    wp->badge.list[j] = tmp;
                }
            }
        }
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->badge.sel[1] = 0;
    wp->badge.page[1] = wp->badge.sel[1] / 8;
}
#endif

/**
 * qqsort compare for the Journal badge log (badge ids from BADGE_MIN) by name.
 * The demo compares the names as they are; retail first folds hiragana to katakana (pouchHiraToKata).
 */
#if VERSION <= VERSION_DEMO_JP
static s32 compare_func5_1(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    s16 ia = *ea + BADGE_MIN;
    s16 ib = *eb + BADGE_MIN;
    s32 r = strcmp(msgSearch(itemDataTable[ia].name), msgSearch(itemDataTable[ib].name));

    if (r > 0) {
        return 1;
    } else if (r < 0) {
        return -1;
    }
    return 0;
}

/** Reverse of compare_func5_1 (demo). */
static s32 compare_func5_1_r(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    s16 ia = *ea + BADGE_MIN;
    s16 ib = *eb + BADGE_MIN;
    s32 r = strcmp(msgSearch(itemDataTable[ia].name), msgSearch(itemDataTable[ib].name));

    if (r < 0) {
        return 1;
    } else if (r > 0) {
        return -1;
    }
    return 0;
}
#else
/** Journal badge log by name, retail: names folded to katakana first. */
static s32 compare_func5_1(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    char buf1[128];
    char buf2[128];
    s16 ia = *ea + BADGE_MIN;
    s16 ib = *eb + BADGE_MIN;

    pouchHiraToKata(msgSearch(itemDataTable[ia].name), buf1);
    pouchHiraToKata(msgSearch(itemDataTable[ib].name), buf2);
    return strcmp(buf1, buf2);
}

/** Reverse of compare_func5_1 (retail). */
static s32 compare_func5_1_r(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    char buf1[128];
    char buf2[128];
    s16 ia = *ea + BADGE_MIN;
    s16 ib = *eb + BADGE_MIN;

    pouchHiraToKata(msgSearch(itemDataTable[ia].name), buf1);
    pouchHiraToKata(msgSearch(itemDataTable[ib].name), buf2);
    return strcmp(buf2, buf1);
}
#endif

/** qqsort compare for the Journal badge log by type_sort_order. */
s32 PORT_HOOKABLE(compare_func5_2)(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    s16 ia = itemDataTable[(s16)(*ea + BADGE_MIN)].type_sort_order;
    s16 ib = itemDataTable[(s16)(*eb + BADGE_MIN)].type_sort_order;

    if (ia > ib) {
        return 1;
    } else if (ia < ib) {
        return -1;
    }
    return 0;
}

/** Reverse of compare_func5_2. */
static s32 compare_func5_2_r(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    s16 ia = itemDataTable[(s16)(*ea + BADGE_MIN)].type_sort_order;
    s16 ib = itemDataTable[(s16)(*eb + BADGE_MIN)].type_sort_order;

    if (ia < ib) {
        return 1;
    } else if (ia > ib) {
        return -1;
    }
    return 0;
}

/** Journal badge log (log.badgeIds) by name. */
static void sort_5_1_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->log.badgeIds, wp->log.badge.num, sizeof(s16), compare_func5_1);
    } else {
        qqsort(wp->log.badgeIds, wp->log.badge.num, sizeof(s16), compare_func5_1_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->log.badge.cursor = 0;
    wp->log.badge.idx = wp->log.badge.cursor / 28;
}

/** Journal badge log by type. */
static void sort_5_2_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->log.badgeIds, wp->log.badge.num, sizeof(s16), compare_func5_2);
    } else {
        qqsort(wp->log.badgeIds, wp->log.badge.num, sizeof(s16), compare_func5_2_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->log.badge.cursor = 0;
    wp->log.badge.idx = wp->log.badge.cursor / 28;
}

#if VERSION <= VERSION_DEMO_JP
/**
 * Journal badge log by BP cost.
 * The demo sorts by name first, then bubbles by BP cost only; its first press puts the highest cost first.
 */
static void sort_5_3_func(WindowWork* wp) {
    if (!wp->sortRev) {
        s16 a;
        s16 b;
        s32 i;
        s32 j;
        qqsort(wp->log.badgeIds, wp->log.badge.num, sizeof(s16), compare_func5_1);
        for (i = 0; i < wp->log.badge.num - 1; i++) {
            for (j = i + 1; j < wp->log.badge.num; j++) {
                a = wp->log.badgeIds[i];
                b = wp->log.badgeIds[j];
                if (itemDataTable[a + BADGE_MIN].bp_cost < itemDataTable[b + BADGE_MIN].bp_cost) {
                    wp->log.badgeIds[i] = b;
                    wp->log.badgeIds[j] = a;
                }
            }
        }
    } else {
        s16 a;
        s16 b;
        s32 i;
        s32 j;
        qqsort(wp->log.badgeIds, wp->log.badge.num, sizeof(s16), compare_func5_1_r);
        for (i = 0; i < wp->log.badge.num - 1; i++) {
            for (j = i + 1; j < wp->log.badge.num; j++) {
                a = wp->log.badgeIds[i];
                b = wp->log.badgeIds[j];
                if (itemDataTable[a + BADGE_MIN].bp_cost > itemDataTable[b + BADGE_MIN].bp_cost) {
                    wp->log.badgeIds[i] = b;
                    wp->log.badgeIds[j] = a;
                }
            }
        }
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->log.badge.cursor = 0;
    wp->log.badge.idx = wp->log.badge.cursor / 28;
}
#else
/** Journal badge log by BP cost, lowest first, ties by type, with an in-place exchange sort. */
static void sort_5_3_func(WindowWork* wp) {

    if (!wp->sortRev) {
        ItemData* db;
        ItemData* da;
        s16 a;
        s16 b;
        s32 i;
        s32 j;
        s32 swap;
        for (i = 0; i < wp->log.badge.num - 1; ++i) {
            for (j = i + 1; j < wp->log.badge.num; ++j) {
                a = wp->log.badgeIds[i];
                b = wp->log.badgeIds[j];
                da = &itemDataTable[(s16)(a + BADGE_MIN)];
                db = &itemDataTable[(s16)(b + BADGE_MIN)];
                swap = FALSE;

                if (da->bp_cost > db->bp_cost) {
                    swap = TRUE;
                } else if (da->bp_cost == db->bp_cost) {
                    if (da->type_sort_order > db->type_sort_order) {
                        swap = TRUE;
                    }
                }
                if (swap) {
                    wp->log.badgeIds[i] = b;
                    wp->log.badgeIds[j] = a;
                }
            }
        }
    } else {
        ItemData* db;
        ItemData* da;
        s16 a;
        s16 b;
        s32 i;
        s32 swap;
        s32 j;
        for (i = 0; i < wp->log.badge.num - 1; ++i) {
            for (j = i + 1; j < wp->log.badge.num; ++j) {
                a = wp->log.badgeIds[i];
                b = wp->log.badgeIds[j];
                da = &itemDataTable[(s16)(a + BADGE_MIN)];
                db = &itemDataTable[(s16)(b + BADGE_MIN)];
                swap = FALSE;

                if (da->bp_cost < db->bp_cost) {
                    swap = TRUE;
                } else if (da->bp_cost == db->bp_cost) {
                    if (da->type_sort_order < db->type_sort_order) {
                        swap = TRUE;
                    }
                }
                if (swap) {
                    wp->log.badgeIds[i] = b;
                    wp->log.badgeIds[j] = a;
                }
            }
        }
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->log.badge.cursor = 0;
    wp->log.badge.idx = wp->log.badge.cursor / 28;
}
#endif

/**
 * qqsort compare for the Journal recipe log (ids from WIN_RECIPE_MIN) by name;
 * retail folds hiragana to katakana first.
 */
#if VERSION <= VERSION_DEMO_JP
static s32 compare_func6_1(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    s16 ia = *ea + WIN_RECIPE_MIN;
    s16 ib = *eb + WIN_RECIPE_MIN;
    s32 r = strcmp(msgSearch(itemDataTable[ia].name), msgSearch(itemDataTable[ib].name));

    if (r > 0) {
        return 1;
    } else if (r < 0) {
        return -1;
    }
    return 0;
}

/** Reverse of compare_func6_1 (demo). */
static s32 compare_func6_1_r(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    s16 ia = *ea + WIN_RECIPE_MIN;
    s16 ib = *eb + WIN_RECIPE_MIN;
    s32 r = strcmp(msgSearch(itemDataTable[ia].name), msgSearch(itemDataTable[ib].name));

    if (r < 0) {
        return 1;
    } else if (r > 0) {
        return -1;
    }
    return 0;
}
#else
/** Journal recipe log by name, retail: names folded to katakana first. */
static s32 compare_func6_1(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    char buf1[128];
    char buf2[128];
    s16 ia = *ea + WIN_RECIPE_MIN;
    s16 ib = *eb + WIN_RECIPE_MIN;

    pouchHiraToKata(msgSearch(itemDataTable[ia].name), buf1);
    pouchHiraToKata(msgSearch(itemDataTable[ib].name), buf2);
    return strcmp(buf1, buf2);
}

/** Reverse of compare_func6_1 (retail). */
static s32 compare_func6_1_r(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    char buf1[128];
    char buf2[128];
    s16 ia = *ea + WIN_RECIPE_MIN;
    s16 ib = *eb + WIN_RECIPE_MIN;

    pouchHiraToKata(msgSearch(itemDataTable[ia].name), buf1);
    pouchHiraToKata(msgSearch(itemDataTable[ib].name), buf2);
    return strcmp(buf2, buf1);
}
#endif

/** qqsort compare for the Journal recipe log by type_sort_order. */
s32 PORT_HOOKABLE(compare_func6_2)(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    s16 ia = itemDataTable[(s16)(*ea + WIN_RECIPE_MIN)].type_sort_order;
    s16 ib = itemDataTable[(s16)(*eb + WIN_RECIPE_MIN)].type_sort_order;

    if (ia > ib) {
        return 1;
    } else if (ia < ib) {
        return -1;
    }
    return 0;
}

/** Reverse of compare_func6_2. */
static s32 compare_func6_2_r(const void* a, const void* b) {
    const s16* ea = a;
    const s16* eb = b;
    s16 ia = itemDataTable[(s16)(*ea + WIN_RECIPE_MIN)].type_sort_order;
    s16 ib = itemDataTable[(s16)(*eb + WIN_RECIPE_MIN)].type_sort_order;

    if (ia < ib) {
        return 1;
    } else if (ia > ib) {
        return -1;
    }
    return 0;
}

/** Journal recipe log (log.recipeIds) by name. */
static void sort_6_1_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->log.recipeIds, wp->log.recipe.num, sizeof(s16), compare_func6_1);
    } else {
        qqsort(wp->log.recipeIds, wp->log.recipe.num, sizeof(s16), compare_func6_1_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->log.recipe.cursor = 0;
    wp->log.recipe.idx = wp->log.recipe.cursor / 28;
}

/** Journal recipe log by type. */
static void sort_6_2_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->log.recipeIds, wp->log.recipe.num, sizeof(s16), compare_func6_2);
    } else {
        qqsort(wp->log.recipeIds, wp->log.recipe.num, sizeof(s16), compare_func6_2_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->log.recipe.cursor = 0;
    wp->log.recipe.idx = wp->log.recipe.cursor / 28;
}

/** qqsort compare for the Tattle Log (WinSortEnt) by its log number (kind, from enemy_monoshiri_sort_table). */
static s32 compare_func1(const void* a, const void* b) {
    const u8* ea = a;
    const u8* eb = b;
    if (*ea > *eb) {
        return 1;
    } else if (*ea < *eb) {
        return -1;
    }
    return 0;
}

/** Reverse of compare_func1. */
static s32 compare_func1_r(const void* a, const void* b) {
    const u8* ea = a;
    const u8* eb = b;
    if (*ea < *eb) {
        return 1;
    } else if (*ea > *eb) {
        return -1;
    }
    return 0;
}

/** Tattle Log by log number. */
static void sort_7_1_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func1);
    } else {
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func1_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->log.enemySel = 0;
    wp->log.enemyPage = wp->log.enemySel / 16;
}

/**
 * Returns the place-sort rank of a tattle entry's location tag ("menu_monosiri_<area>"):
 * its index in tbl, or 0 if unknown. Retail moves the Excess Express (rsh) after the hom and eki maps.
 */
static inline u32 getMonosiriPlace(const char* place) {
    static char* tbl[] = {
        "nara",
        "gor",
        "tik",
        "shiga",
        "hei",
        "nok",
        "stn",
        "gon",
        "win",
        "hou",
        "mri",
        "tou",
        "usu",
#if VERSION <= VERSION_DEMO_JP
        "gra",
        "jin",
        "muj",
        "dou",
        "rsh",
        "hom",
        "eki",
        "pik",
        "sin",
        "bom",
        "moo",
        "aji",
        "las",
#else
        "gra",
        "jin",
        "muj",
        "dou",
        "hom",
        "eki",
        "rsh",
        "pik",
        "sin",
        "bom",
        "moo",
        "aji",
        "las",
#endif
    };
    char buf[64];
    u32 i;

    for (i = 0; i < 26; i++) {
        sprintf(buf, "menu_monosiri_%s", tbl[i]);
        if (!strcmp(buf, place)) {
            break;
        }
    }
    if (i >= 26) {
        i = 0;
    }
    return i;
}

/** Sort options of the Tattle Log: by number, by where the enemy appears most, or by name. */
WinSortData sort_7[] = {
    {"msg_menu_sort_number", sort_7_1_func},
    {"msg_menu_sort_place", sort_7_2_func},
    {"msg_menu_sort_aiueo", sort_7_3_func},
    {NULL, NULL},
};
/** Sort options of the mail list: by name or by number. */
WinSortData sort_8[] = {
    {"msg_menu_sort_aiueo", sort_8_1_func},
    {"msg_menu_sort_number", sort_8_2_func},
    {NULL, NULL},
};
WinSortData* sort_data[] = {sort_1, sort_2, sort_3, sort_4, sort_5, sort_6, sort_7, sort_8};

/** qqsort compare for the Tattle Log by where the enemy is found (getMonosiriPlace of its locationTag). */
static s32 compare_func2(const void* a, const void* b) {
    const WinSortEnt* ea = a;
    const WinSortEnt* eb = b;
    TattleEntry* ta = battleGetUnitMonosiriPtr(ea->id);
    TattleEntry* tb = battleGetUnitMonosiriPtr(eb->id);
    s32 ia = getMonosiriPlace(ta->locationTag);
    s32 ib = getMonosiriPlace(tb->locationTag);

    if (ia > ib) {
        return 1;
    } else if (ia < ib) {
        return -1;
    }
    return 0;
}

/** Reverse of compare_func2. */
static s32 compare_func2_r(const void* a, const void* b) {
    const WinSortEnt* ea = a;
    const WinSortEnt* eb = b;
    TattleEntry* ta = battleGetUnitMonosiriPtr(ea->id);
    TattleEntry* tb = battleGetUnitMonosiriPtr(eb->id);
    s32 ia = getMonosiriPlace(ta->locationTag);
    s32 ib = getMonosiriPlace(tb->locationTag);

    if (ia < ib) {
        return 1;
    } else if (ia > ib) {
        return -1;
    }
    return 0;
}

/** Tattle Log by place: sorts by number first, then by place. */
static void sort_7_2_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func1);
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func2);
    } else {
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func1_r);
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func2_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->log.enemySel = 0;
    wp->log.enemyPage = wp->log.enemySel / 16;
}

/**
 * qqsort compare for the Tattle Log by enemy name.
 * Retail folds hiragana to katakana and names the Doopliss entries "?" (btl_un_hatena)
 * until his name is guessed in chapter 4 (STORY_STG4_14_NAME_GUESSING), as the log shows them.
 */
#if VERSION <= VERSION_DEMO_JP
static s32 compare_func3(const void* a, const void* b) {
    const WinSortEnt* ea = a;
    const WinSortEnt* eb = b;
    TattleEntry* ta = battleGetUnitMonosiriPtr(ea->id);
    TattleEntry* tb = battleGetUnitMonosiriPtr(eb->id);
    const char* sa = msgSearch(ta->enemyTag);
    const char* sb = msgSearch(tb->enemyTag);

    return strcmp(sa, sb);
}

/** Reverse of compare_func3 (demo). */
static s32 compare_func3_r(const void* a, const void* b) {
    const WinSortEnt* ea = a;
    const WinSortEnt* eb = b;
    TattleEntry* ta = battleGetUnitMonosiriPtr(ea->id);
    TattleEntry* tb = battleGetUnitMonosiriPtr(eb->id);
    const char* sa = msgSearch(ta->enemyTag);
    const char* sb = msgSearch(tb->enemyTag);

    return strcmp(sb, sa);
}
#else
/** Tattle Log by name, retail: katakana-folded, with Doopliss's entries under his current name. */
static s32 compare_func3(const void* a, const void* b) {
    const WinSortEnt* ea = a;
    const WinSortEnt* eb = b;
    char buf1[128];
    char buf2[128];
    TattleEntry* ta = battleGetUnitMonosiriPtr(ea->id);
    TattleEntry* tb = battleGetUnitMonosiriPtr(eb->id);

    pouchHiraToKata(msgSearch(ta->enemyTag), buf1);
    pouchHiraToKata(msgSearch(tb->enemyTag), buf2);
    if (ea->id == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || ea->id == UNIT_DOOPLISS_CHAPTER8) {
        if (evtGetValue(NULL, GSW(GSW_STORY_PROGRESS)) < STORY_STG4_14_NAME_GUESSING) {
            pouchHiraToKata(msgSearch("btl_un_hatena"), buf1);
        } else {
            pouchHiraToKata(msgSearch("btl_un_rampell"), buf1);
        }
    }
    if (eb->id == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || eb->id == UNIT_DOOPLISS_CHAPTER8) {
        if (evtGetValue(NULL, GSW(GSW_STORY_PROGRESS)) < STORY_STG4_14_NAME_GUESSING) {
            pouchHiraToKata(msgSearch("btl_un_hatena"), buf2);
        } else {
            pouchHiraToKata(msgSearch("btl_un_rampell"), buf2);
        }
    }
    return strcmp(buf1, buf2);
}

/** Reverse of compare_func3 (retail). */
static s32 compare_func3_r(const void* a, const void* b) {
    const WinSortEnt* ea = a;
    const WinSortEnt* eb = b;
    char buf1[128];
    char buf2[128];
    TattleEntry* ta = battleGetUnitMonosiriPtr(ea->id);
    TattleEntry* tb = battleGetUnitMonosiriPtr(eb->id);

    pouchHiraToKata(msgSearch(ta->enemyTag), buf1);
    pouchHiraToKata(msgSearch(tb->enemyTag), buf2);
    if (ea->id == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || ea->id == UNIT_DOOPLISS_CHAPTER8) {
        if (evtGetValue(NULL, GSW(GSW_STORY_PROGRESS)) < STORY_STG4_14_NAME_GUESSING) {
            pouchHiraToKata(msgSearch("btl_un_hatena"), buf1);
        } else {
            pouchHiraToKata(msgSearch("btl_un_rampell"), buf1);
        }
    }
    if (eb->id == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || eb->id == UNIT_DOOPLISS_CHAPTER8) {
        if (evtGetValue(NULL, GSW(GSW_STORY_PROGRESS)) < STORY_STG4_14_NAME_GUESSING) {
            pouchHiraToKata(msgSearch("btl_un_hatena"), buf2);
        } else {
            pouchHiraToKata(msgSearch("btl_un_rampell"), buf2);
        }
    }
    return strcmp(buf2, buf1);
}
#endif

/** Tattle Log by name (by number first, then by name). */
static void sort_7_3_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func1);
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func3);
    } else {
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func1_r);
        qqsort(wp->log.enemy, wp->log.enemyNum, sizeof(WinSortEnt), compare_func3_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->log.enemySel = 0;
    wp->log.enemyPage = wp->log.enemySel / 16;
}

/** qqsort compare for the mail list by letter title (MailData name). */
static s32 compare_func4(const void* a, const void* b) {
    const WinSortEnt* ea = a;
    const WinSortEnt* eb = b;
    MailData* ma = mailGetPtr(ea->id);
    MailData* mb = mailGetPtr(eb->id);
    const char* sa = msgSearch(ma->name);
    const char* sb = msgSearch(mb->name);

    return strcmp(sa, sb);
}

/** Reverse of compare_func4. */
static s32 compare_func4_r(const void* a, const void* b) {
    const WinSortEnt* ea = a;
    const WinSortEnt* eb = b;
    MailData* ma = mailGetPtr(ea->id);
    MailData* mb = mailGetPtr(eb->id);
    const char* sa = msgSearch(ma->name);
    const char* sb = msgSearch(mb->name);

    return strcmp(sb, sa);
}

/** Mail list (item.mail) by title. */
static void sort_8_1_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->item.mail, wp->item.mailNum, sizeof(WinSortEnt), compare_func4);
    } else {
        qqsort(wp->item.mail, wp->item.mailNum, sizeof(WinSortEnt), compare_func4_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->item.mailSel = 0;
    wp->item.mailPage = wp->item.mailSel / 5;
}

/** qqsort compare for the mail list by letter number (kind, the order the letters arrived in). */
static s32 compare_func5(const void* a, const void* b) {
    const u8* ea = a;
    const u8* eb = b;
    if (*ea > *eb) {
        return 1;
    } else if (*ea < *eb) {
        return -1;
    }
    return 0;
}

/** Reverse of compare_func5. */
static s32 compare_func5_r(const void* a, const void* b) {
    const u8* ea = a;
    const u8* eb = b;
    if (*ea < *eb) {
        return 1;
    } else if (*ea > *eb) {
        return -1;
    }
    return 0;
}

/** Mail list by letter number. */
static void sort_8_2_func(WindowWork* wp) {
    if (!wp->sortRev) {
        qqsort(wp->item.mail, wp->item.mailNum, sizeof(WinSortEnt), compare_func5);
    } else {
        qqsort(wp->item.mail, wp->item.mailNum, sizeof(WinSortEnt), compare_func5_r);
    }
    wp->sortRev = 1 - wp->sortRev;
    wp->item.mailSel = 0;
    wp->item.mailPage = wp->item.mailSel / 5;
}

/**
 * Per-frame input for the sort menu while it is open (sortActive):
 * up/down picks an option, A runs its sort, B closes with a sound,
 * Start closes silently (the US release checks Start first).
 * The EU release clears sortRev whenever the cursor moves.
 * While open it points the cursor hand at the option and shows the option's help text.
 */
static void winSortMain(WindowWork* wp) {
    u32 trg = wp->buttonTrg;
    u32 rep = wp->dirRep;
    const char* msg;

    if (!wp->sortActive) {
        trg = 0;
        rep = 0;
    }
#ifdef TARGET_PC
    /* the mouse and touch (portWinMouse): its rows, 40 apart below its top; a click on the chosen one is A */
    else {
        int sel = (int)wp->sortSel;
        if (portWinMouse(&sel, 0, wp->sortNum, wp->sortPosX, wp->sortPosY - 44.0f, 0.0f, 40.0f, 1, 152.0f, 40.0f,
                         SFX_NAME_WORD(0x20005))) {
            trg |= PAD_BUTTON_A;
        }
        if (sel != wp->sortSel) {
#if VERSION >= VERSION_DEMO_EU
            wp->sortRev = 0;
#endif
            wp->sortSel = sel;
        }
    }
#endif
#if VERSION >= VERSION_US
    // US: Start closes the sort menu first, without a sound
    if (trg & PAD_BUTTON_START) {
        wp->sortActive = 0;
        wp->sortTgtX = -600.0f;
    } else
#endif
        if (trg & PAD_BUTTON_B) {
        psndSFXOn(SFX_NAME_WORD(0x20013));
        wp->sortActive = 0;
        wp->sortTgtX = -600.0f;
    } else if (rep & DEMO_STICK_UP) {
        psndSFXOn(SFX_NAME_WORD(0x20005));
#if VERSION >= VERSION_DEMO_EU
        wp->sortRev = 0;
#endif
        wp->sortSel--;
        if (wp->sortSel < 0) {
            wp->sortSel = wp->sortNum - 1;
        }
    } else if (rep & DEMO_STICK_DOWN) {
        psndSFXOn(SFX_NAME_WORD(0x20005));
#if VERSION >= VERSION_DEMO_EU
        wp->sortRev = 0;
#endif
        wp->sortSel++;
        if (wp->sortSel >= wp->sortNum) {
            wp->sortSel = 0;
        }
    } else if (trg & PAD_BUTTON_A) {
        psndSFXOn(SFX_NAME_WORD(0x20012));
        sort_data[wp->sortType][wp->sortSel].func(wp);
    }
#if VERSION <= VERSION_JP
    else if (trg & PAD_BUTTON_START) {
        wp->sortActive = 0;
        wp->sortTgtX = -600.0f;
    }
#endif
    if (wp->sortActive) {
        wp->helpTgtX = 30.0f + wp->sortTgtX;
        wp->helpTgtY = (wp->sortTgtY - 40.0f) - (f32)(wp->sortSel * 40);
        winMsgEntry(wp, 0, sort_data[wp->sortType][wp->sortSel].name, 0);
    }
    wp->sortPosX += (wp->sortTgtX - wp->sortPosX) / 8.0f;
    wp->sortPosY += (wp->sortTgtY - wp->sortPosY) / 8.0f;
}

/** Absolute value in double precision, for winSortTex. */
static inline double winSortFabs(double x) {
    return __fabs(x);
}

/** Draws win.tpl texture id stretched over a w x h quad at (x, y), for the sort menu panel. */
static inline void winSortTex(WindowWork* wp, s32 id, f32 x, f32 y, f32 w, f32 h) {
    GXTexObj obj;
    Mtx m;

    TEXGetGXTexObjFromPalette((TEXPalette*)*wp->res->data, &obj, id);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x1E, GX_FALSE, 0x7D);
    PSMTXScale(m, (f32)winSortFabs(w) / (f32)GXGetTexObjWidth(&obj), (f32)winSortFabs(h) / (f32)GXGetTexObjHeight(&obj),
               1.0f);
    GXLoadTexMtxImm(m, 0x1E, GX_MTX2x4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/**
 * Draws the sort menu panel at sortPosX/Y with one 40-high row per option,
 * each showing its label texture (chosen from the option's message tag);
 * the selected row is lit with a shadow, the rest grey. The mail sort is clipped to the mail window.
 */
static void winSortGX(WindowWork* wp) {
    f32 x = wp->sortPosX;
    f32 y = wp->sortPosY;
    s32 i;
    f32 w = 128.0f;
    f32 w2 = 136.0f;
    f32 yy;
    u32 kind;

    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);

    if (wp->sortType == 7) {
        GXSetScissor((u32)(16.0f + (16.0f + (304.0f + wp->item.mailX))),
                     (u32)(40.0f + (240.0f - wp->item.mailY)), 0x200, 0xC0);
    }

#ifdef TTYD_BACKEND_AURORA
    /* Remake menus and windows: the remake's sort window over the same 152 x (48 + 40 per choice)
     * (port/src/aurora/remake_labels_aurora.c) */
    if (!portRemakeSortDisp(x, y, w + 24.0f, 48.0f + (f32)(wp->sortNum * 40)))
#endif
    {
        winSortTex(wp, 0xA5, x, y, w, 24.0f);
        winSortTex(wp, 0xA3, x + w, y, 24.0f, 24.0f);
        for (i = 0; i < wp->sortNum; i++) {
            winSortTex(wp, 0xA6, 8.0f + (x + 128.0f), (y - 24.0f) - (f32)(i * 40), 16.0f, 40.0f);
        }
        winSortTex(wp, 0xA4, x + w, (y - 24.0f) - (f32)(wp->sortNum * 40), 24.0f, 24.0f);
        winSortTex(wp, 0xA7, x, (y - 24.0f) - (f32)(wp->sortNum * 40), w, 24.0f);
        winSortTex(wp, 0xA8, x, y - 24.0f, w2, wp->sortNum * 40);
    }

    for (i = 0; i < wp->sortNum; i++) {
        WinSortData* sd = sort_data[wp->sortType];
        if (strcmp(sd[i].name, "msg_menu_sort_aiueo") == 0) {
            kind = 0xA9;
        } else if (strcmp(sd[i].name, "msg_menu_sort_kind") == 0) {
            kind = 0xAC;
        } else if (strcmp(sd[i].name, "msg_menu_sort_bp") == 0) {
            kind = 0xAA;
        } else if (strcmp(sd[i].name, "msg_menu_sort_number") == 0) {
            kind = 0xAD;
        } else if (strcmp(sd[i].name, "msg_menu_sort_place") == 0) {
            kind = 0xAE;
        } else {
            kind = 0xAA;
        }
        if (i == wp->sortSel) {
            winTexInit((TEXPalette*)*wp->res->data);
            yy = (y - 20.0f) - (f32)(i * 40) - 16.0f - 8.0f;
            winTexSet(0xB6, (Vec){16.0f + (3.0f + (64.0f + x)), yy, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                      (GXColor){0x00, 0x00, 0x00, 0x80});
            winTexInit_x2((TEXPalette*)*wp->res->data);
            winTexSet_x2(kind, 0xB6, (Vec){4.0f + (16.0f + (64.0f + x)) - 6.0f, 6.0f + yy, 0.0f},
                         (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        } else {
            winTexInit_x2((TEXPalette*)*wp->res->data);
            winTexSet_x2(kind, 0xB6,
                         (Vec){4.0f + (16.0f + (64.0f + x)), (y - 20.0f) - (f32)(i * 40) - 16.0f - 8.0f, 0.0f},
                         (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0x80, 0x80, 0x80, 0xFF});
        }
    }

    if (wp->sortType == 7) {
        GXSetScissor(0, 0, 0x260, 0x1E0);
    }
}

/**
 * Opens the sort menu (Z on the Items, Badges and Journal pages and in the mail list) with sort_data[type]'s
 * options, sliding in from the left to (x, y), first option selected and not reversed.
 */
void PORT_HOOKABLE(winSortEntry)(WindowWork* wp, s32 type, f32 x, f32 y) {
    WinSortData* sd = sort_data[type];
    s32 n;

    n = 0;
    while (sd->name != NULL) {
        sd++;
        n++;
    }
    wp->sortType = type;
    wp->sortNum = n;
    wp->sortSel = 0;
    wp->sortRev = 0;
    wp->sortPosX = -1000.0f;
    wp->sortTgtX = x;
    wp->sortPosY = y;
    wp->sortTgtY = y;
    wp->sortActive = 1;
}

/** TRUE while the sort menu is open; the pages hold their own input until it closes. */
BOOL PORT_HOOKABLE(winSortWait)(WindowWork* wp) {
    return wp->sortActive != 0;
}

/**
 * Draws a round drop shadow ("kage") in color at (x, y, z),
 * scaled by s and tilted 80 degrees back so it lies flat,
 * under the figures shown in the menu (Mario, partners, the Journal's Crystal Stars).
 */
void PORT_HOOKABLE(winKageGX)(WindowWork* wp, GXColor color, f32 x, f32 y, f32 z, f32 s) {
    Mtx out;
    Mtx trans;
    Mtx scale;
    Mtx rot;
    GXTexObj obj;
    f32 sy;

    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    TEXGetGXTexObjFromPalette((TEXPalette*)*wp->res->data, &obj, 0x7A);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetTevColor(GX_TEVREG0, color);
    PSMTXTrans(trans, x, y, z);
    sy = s * (2.0f * GXGetTexObjHeight(&obj));
    PSMTXScale(scale, s * (2.0f * GXGetTexObjWidth(&obj)), sy, 1.0f);
    PSMTXRotRad(rot, 'x', -1.3962634f);
    PSMTXConcat(trans, rot, out);
    PSMTXConcat(out, scale, out);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, out, out);
    GXLoadPosMtxImm(out, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/**
 * Resets the depth buffer over the left part of the screen by drawing an invisible quad at z -1000 with depth
 * writes on and colour writes off, so the 3D Mario or partner drawn next on the Mario
 * and Party pages is not hidden.
 */
void PORT_HOOKABLE(winZClear)(void) {
    Mtx mtx;

    PSMTXTrans(mtx, 0.0f, 0.0f, -1000.0f);
    PSMTXConcat(camGetCurPtr()->view, mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetColorUpdate(GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetNumTexGens(0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-500.0f, 300.0f, 0.0f);
    GXPosition3f32(0.0f, 300.0f, 0.0f);
    GXPosition3f32(0.0f, -100.0f, 0.0f);
    GXPosition3f32(-500.0f, -100.0f, 0.0f);
    GXSetColorUpdate(GX_TRUE);
}

#if VERSION >= VERSION_US
#endif
/**
 * Draws the mail window opened from the Items page while it is on screen.
 * As a list: one row per letter with a sender colour (MailData flags 1/2/4), an opened/unopened envelope,
 * its two-digit number and title.
 * While a letter is read (item.state 202): its header, the body scrolled by mailLine,
 * its picture (flags 0x1000) and scroll arrows.
 */
static void winMailDisp(WindowWork* wp) {
    s32 i;
    s32 id;
    s32 kind;
    GXColor col;
    MailData* mail;

    if (wp->item.mailX < 320.0f && wp->item.mailY > -240.0f) {
        winMailGX(wp, wp->item.mailX, wp->item.mailY);
        if (wp->item.state != 0xCA) {
            for (i = 0; i < wp->item.mailNum; i++) {
                GXColor white;

                id = wp->item.mail[i].id;
                kind = wp->item.mail[i].kind;
                mail = mailGetPtr(id);
                {
                    GXColor black = {0x00, 0x00, 0x00, 0xFF};
                    if (mail->flags & MAIL_FLAG_PEACH) {
                        col = (GXColor){0xD7, 0xAC, 0xBC, 0xFF};
                    } else if (mail->flags & MAIL_FLAG_TROUBLE) {
                        col = (GXColor){0xD3, 0xD7, 0xAC, 0xFF};
                    } else if (mail->flags & MAIL_FLAG_NEWS) {
                        col = (GXColor){0xAC, 0xC2, 0xD7, 0xFF};
                    } else {
                        col = (GXColor){0xE1, 0xE1, 0xE1, 0xFF};
                    }
                    winTexInit((TEXPalette*)*wp->res->data);
                    winTexSet(0x77, (Vec){4.0f + (208.0f + wp->item.mailX), wp->item.mailScroll + ((wp->item.mailY - 56.0f) - (f32)(i * 40)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, col);
                    white = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
                    winTexSet((u32)(AddrWord)((s32)pouchCheckMail(id) == 2 ? (void*)0x5E : (void*)0x5D), (Vec){72.0f + wp->item.mailX, wp->item.mailScroll + (((wp->item.mailY - 56.0f) - (f32)(i * 40)) - 3.0f), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
                    winTexSet(0x65 + (kind + 1) / 10, (Vec){2.0f + (88.0f + wp->item.mailX), wp->item.mailScroll + (((wp->item.mailY - 56.0f) - (f32)(i * 40)) - 3.0f), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
                    winTexSet(0x65 + (kind + 1) % 10, (Vec){2.0f + (104.0f + wp->item.mailX), wp->item.mailScroll + (((wp->item.mailY - 56.0f) - (f32)(i * 40)) - 3.0f), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
                    winFontInit();
#if VERSION >= VERSION_US
                    winFontSetWidth((Vec){120.0f + wp->item.mailX, wp->item.mailScroll + (8.0f + ((wp->item.mailY - 56.0f) - (f32)(i * 40))), 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, black, 230.0f, msgSearch(mail->name));
#else
                    winFontSetLabel((Vec){120.0f + wp->item.mailX, wp->item.mailScroll + (8.0f + ((wp->item.mailY - 56.0f) - (f32)(i * 40))), 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, black, mail->name);
#endif
                }
            }
            GXSetScissor(0, 0, 0x260, 0x1E0);
        } else {
            s32 kind2 = wp->item.mail[wp->item.mailSel].kind;
            GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
            GXColor black = {0x00, 0x00, 0x00, 0xFF};
            GXColor col;

            mail = mailGetPtr(wp->item.mail[wp->item.mailSel].id);
            if (mail->flags & MAIL_FLAG_PEACH) {
                col = (GXColor){0xD7, 0xAC, 0xBC, 0xFF};
            } else if (mail->flags & MAIL_FLAG_TROUBLE) {
                col = (GXColor){0xD3, 0xD7, 0xAC, 0xFF};
            } else if (mail->flags & MAIL_FLAG_NEWS) {
                col = (GXColor){0xAC, 0xC2, 0xD7, 0xFF};
            } else {
                col = (GXColor){0xE1, 0xE1, 0xE1, 0xFF};
            }
            winTexInit((TEXPalette*)*wp->res->data);
            winTexSet(0x77, (Vec){4.0f + (208.0f + wp->item.mailX), wp->item.mailY - 56.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, col);
            winTexSet(0x5E, (Vec){72.0f + wp->item.mailX, wp->item.mailY - 56.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
            winTexSet(0x65 + (kind2 + 1) / 10, (Vec){2.0f + (88.0f + wp->item.mailX), (wp->item.mailY - 56.0f) - 3.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
            winTexSet(0x65 + (kind2 + 1) % 10, (Vec){2.0f + (104.0f + wp->item.mailX), (wp->item.mailY - 56.0f) - 3.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
            winFontInit();
#if VERSION >= VERSION_US
            winFontSetWidth((Vec){120.0f + wp->item.mailX, 8.0f + (wp->item.mailY - 56.0f), 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, black, 230.0f, msgSearch(mail->name));
#else
            winFontSetLabel((Vec){120.0f + wp->item.mailX, 8.0f + (wp->item.mailY - 56.0f), 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, black, mail->name);
#endif
#if VERSION <= VERSION_DEMO_JP
            GXSetScissor((u32)(32.0f + (304.0f + wp->item.mailX)), (u32)(72.0f + (240.0f - wp->item.mailY)), 0x158, 0xAE);
#else
            GXSetScissor((u32)(32.0f + (304.0f + wp->item.mailX)), (u32)(72.0f + (240.0f - wp->item.mailY)), 0x158, 0xB1);
#endif
            winTexInit((TEXPalette*)*wp->res->data);
            winTexSet(0x77, (Vec){4.0f + (208.0f + wp->item.mailX), (wp->item.mailY - 56.0f) - 80.0f, 0.0f}, (Vec){1.0f, 7.5f, 1.0f}, col);
            winFontInit();
#if VERSION >= VERSION_US
            winFontSetWidth((Vec){80.0f + wp->item.mailX, (wp->item.mailY - 80.0f) + (f32)(wp->item.mailLine * 21), 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, (GXColor){0x00, 0x00, 0x00, 0xFF}, 280.0f, msgSearch(mail->body));
#else
            winFontSetLabel((Vec){80.0f + wp->item.mailX, (wp->item.mailY - 80.0f) + (f32)(wp->item.mailLine * 21), 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, (GXColor){0x00, 0x00, 0x00, 0xFF}, mail->body);
#endif
            if (mail->flags & MAIL_FLAG_PICTURE) {
                winTexInit((TEXPalette*)*wp->mailRes->data);
#if VERSION <= VERSION_DEMO_JP
                winTexSet(mail->icon, (Vec){210.0f + wp->item.mailX, (wp->item.mailY - (f32)((wp->item.mailLines - 3) * 21)) + (f32)(wp->item.mailLine * 21), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#else
                winTexSet(mail->icon, (Vec){210.0f + wp->item.mailX, 7.0f + ((wp->item.mailY - (f32)((wp->item.mailLines - 1) * 21)) + (f32)(wp->item.mailLine * 21)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#endif
            }
            GXSetScissor(0, 0, 0x260, 0x1E0);
#if VERSION >= VERSION_JP
            if (wp->item.mailLines > 8)
#endif
            {
                winIconInit();
                if (wp->item.mailLine == 0) {
                    if ((gp->retraceCount & 0x1F) < 0x14) {
                        winIconSet(ICON_1B6, (Vec){360.0f + wp->item.mailX, (20.0f + (wp->item.mailY - 230.0f)) - 24.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                    }
#if VERSION <= VERSION_DEMO_JP
                } else if (wp->item.mailLine + 8 == wp->item.mailLines) {
#else
                } else if (wp->item.mailLine + 6 == wp->item.mailLines) {
#endif
                    if ((gp->retraceCount & 0x1F) < 0x14) {
                        winIconSet(ICON_1B5, (Vec){360.0f + wp->item.mailX, 24.0f + (20.0f + (wp->item.mailY - 230.0f)), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                    }
                } else {
                    if ((gp->retraceCount & 0x1F) < 0x14) {
                        winIconSet(ICON_1B5, (Vec){360.0f + wp->item.mailX, 24.0f + (20.0f + (wp->item.mailY - 230.0f)), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                        winIconSet(ICON_1B6, (Vec){360.0f + wp->item.mailX, (20.0f + (wp->item.mailY - 230.0f)) - 24.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                    }
                }
                winIconSet(ICON_070, (Vec){360.0f + wp->item.mailX, 20.0f + (wp->item.mailY - 230.0f), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            }
        }
    }
}

/** The demo has no captured-frame menu background. */
#if VERSION >= VERSION_JP
void winRootBgCaptureDisp(CameraId camId, void* param) {
    WindowWork* bg = param;

    GXSetTexCopySrc(0, 0, gp->fbWidth, gp->efbHeight);
    GXSetTexCopyDst(gp->fbWidth, gp->efbHeight, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(bg->texBuf->address, GX_FALSE);
#if VERSION >= VERSION_DEMO_EU
    GXPixModeSync();
    DCFlushRange(bg->texBuf->address, GXGetTexBufferSize(gp->fbWidth, gp->efbHeight, GX_TF_RGB565, GX_FALSE, 0));
    GXInvalidateTexAll();
#else
    GXTexModeSync();
#endif
    bg->texBufValid = 1;
    N_mapDispOff();
    camDispOff(CAMERA_3D);
}

/**
 * Draws the frame captured by winRootBgCaptureDisp full screen as the menu's backdrop,
 * queued each frame by winRootMain, so the field can stay switched off while the menu is open.
 */
void winRootBgDrawDisp(CameraId camId, void* param) {
    WindowWork* bg = param;
    GXTexObj obj;
    f32 w;
    f32 h;

    if (bg->texBufValid) {
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        GXSetNumChans(0);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
#if VERSION >= VERSION_DEMO_EU
        GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_OR);
#else
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
#endif
        GXSetZCompLoc(GX_TRUE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
#if VERSION >= VERSION_DEMO_EU
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
#else
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
#endif
        GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
        GXSetCurrentMtx(0);
        GXInitTexObj(&obj, bg->texBuf->address, gp->fbWidth, gp->efbHeight, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXLoadTexObj(&obj, GX_TEXMAP0);
        GXSetCullMode(GX_CULL_NONE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        w = gp->fbWidth;
        h = gp->efbHeight;
#ifdef TARGET_PC
        /* widescreen: the copy holds the widened frame, so the quad spans its
         * edges (include/wide_x.h), not the 4:3 middle */
        GXPosition3f32(WIDE_X(-w / 2.0f), -h / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(WIDE_X(w / 2.0f), -h / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(WIDE_X(w / 2.0f), h / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(WIDE_X(-w / 2.0f), h / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
#else
        GXPosition3f32(-w / 2.0f, -h / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(w / 2.0f, -h / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(w / 2.0f, h / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(-w / 2.0f, h / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
#endif
    }
}
#endif

#ifdef PORT_MODS
#include "port/hooks/src_window_win_root.inc"
#endif
