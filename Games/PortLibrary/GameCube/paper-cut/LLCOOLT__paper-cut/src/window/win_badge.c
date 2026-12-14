// Pause menu: the badge window (equip and unequip badges).
#ifdef TARGET_PC
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#ifdef TARGET_PC
static void winPageScissor(float x, float y, float w, float h); /* (below) */
#endif
#include "port/labs.h"
#include "port/companion_menu.h"
#endif
#include "port_hook.h"
#include "version.h"
#ifdef TARGET_PC
#include "port/ui_kit.h" /* the page arrows moved in off the touch controls */
#define WIN_ARROWS_X(x, top, bottom) portUiTouchColumnX(x, top, bottom)
#else
#define WIN_ARROWS_X(x, top, bottom) x
#endif
#include "win/win_main.h"
#include "data/item_data.h"
#include "driver/animdrv.h"
#include "driver/msgdrv.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include <dolphin/gx.h>
#include "mario/mariost.h"
#include "win/win_badge.h"
#include "win/win_mario.h"
#include "icon_ids.h"
#include "libc_decls.h"
#include "pmario_sound.h"
#include <dolphin/pad.h>
#include <demo/DEMOPad.h>
#ifdef PORT_MODS
#include "port/hooks/src_window_win_badge.h"
#endif
#ifdef TARGET_PC
#include "port/badge_builder.h" /* the combined badges' limits on what's worn */
#include "port/statesync.h"      /* a co-op guest playing Mario: the host's Mario wears it too */
#include "port/companion.h"
#include "port/menu_tap.h"
#include "port/qol.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/badge_loadouts.h" /* the Loadouts button (X its shortcut): the loadouts page */
#include "port/menu_search.h"    /* Y: find a badge */
#endif
/* Play as Luigi: the badge page's figures have Luigi's stand-in, which goes with them (port/include/port/luigi.h) */
#include "port/luigi.h"
#define animPoseRelease portLuigiRelease
/* Badge totals (port/include/port/badge_numbers.h): the tabs' help with what the worn badges add after it */
#include "port/badge_numbers.h"
#define WIN_BADGE_TAB_HELP(tab) portBadgeTotalsTag(tab)
#else
#define WIN_BADGE_TAB_HELP(tab) ((tab) == 0 ? "msg_menu_badge_all" : "msg_menu_badge_equip")
#endif

#ifdef TTYD_BACKEND_AURORA
/* the "{Y} Find" hint's place on the page, beside the loadouts' (badge_loadouts_aurora.c) */
#define WIN_BADGE_FIND_X (-70.0f)
#define WIN_BADGE_FIND_Y (-82.0f)
/* the hand on the page's own Loadouts button (badge_loadouts_aurora.c), not on a tab: up from All Badges or down
 * from Equipped Badges; A there opens the loadouts page, and back from it the hand is on the button again */
static s32 sLoadoutsChosen;
#endif

/** Builds the "Equipped" tab's list from the pouch: one entry (slot index, badge id, equipped) per equipped badge. */
void PORT_HOOKABLE(winMakeEquipList)(WindowWork* w) {
    s32 n = 0;
    s32 i;
    PouchData* pouch = pouchGetPtr();

    for (i = 0; i < 200; i++) {
        if (pouch->equippedBadges[i] != 0) {
            w->badge.list[n].equipped = 1;
            w->badge.list[n].idx = i;
            w->badge.list[n].id = pouch->equippedBadges[i];
            n++;
        }
    }
    w->badge.count = n;
}

/** Resets the Badges window when the pause menu opens: "All Badges" tab, cursors and pages at the top. */
void PORT_HOOKABLE(winBadgeInit)(WindowWork* w) {
    w->badge.state = 0;
    w->badge.tab = 0;
    w->badge.sel[0] = 0;
    w->badge.page[0] = 0;
    w->badge.sel[1] = 0;
    w->badge.page[1] = 0;
    winMakeEquipList(w);
}

#ifdef TTYD_BACKEND_AURORA
#include "port/remake_icons.h"
#include "port/tr.h"
/* Remake menus and windows: the Badges page in the remake's own layout (ui/menu/MainMenu_Badge, read at run time:
   port/src/aurora/remake_labels_aurora.c portRemakeMenuBox, page 3) with Btn_Select_Badge rows. The BP panel at the
   left (its title, BP left of the most, a pip per BP point on the Lct_BPOn rows' Badge_BP_On places), the list's
   panel with its rows on Lct_Badge00 / 01's places, each with its badge, name, BP cost and cost pips (worn rows lit,
   ones Mario can't afford greyed), the sort hint on the foot bar. The game's two lists stay: their words on the
   panel's top strip (Sheet_Sdw), the chosen one lit; its cursor, pages and scroll stay too, and the hand, the
   pointer and the touch rows follow the remake's places. */
#define WIN_BADGE_ROW "ui/cmn/Btn_Select_Badge.bfres.zst"
#define WIN_BADGE_PIPS "ui/menu/Badge_BP_On.bfres.zst"

/* the list's first row's origin (its Ctrl) and the step down a row (the page unslid by px); 0 none */
static int winBadgeRemakeGrid(f32 px, f32* x, f32* y, f32* dy) {
    f32 a0, b0, a1, b1, c0, d0, c1, d1;
    if (!portRemakeBadgePageOn() || !portRemakeMenuBox(3, "Lct_Badge00", px, &a0, &b0, &a1, &b1) ||
        !portRemakeMenuBox(3, "Lct_Badge01", px, &c0, &d0, &c1, &d1)) {
        return 0;
    }
    *x = a0;
    *y = b0;
    *dy = b0 - d0;
    return 1;
}

/* the two lists' words' boxes (tab 0 All Badges, 1 Equipped Badges; the remake has no such buttons: Paper Cut's
   place for them) side by side on the list's foot bar (BaseKey) from its left end, each as wide as its word at
   the words' size (36), the bar's height; the Find and sort hints are at the bar's right end. (Under the BP panel
   the explain window's picture disc covered them.) The page unslid by px */
#define WIN_BADGE_TAB_SIZE 36.0f
static int winBadgeRemakeTab(s32 tab, f32 px, f32* x0, f32* y0, f32* x1, f32* y1) {
    f32 a0, b0, a1, b1, s, left;
    s32 i;
    if (!portRemakeBadgePageOn() || !portRemakeMenuBox(3, "BaseKey", px, &a0, &b0, &a1, &b1)) {
        return 0;
    }
    s = 0.8f * WIN_BADGE_TAB_SIZE * portRemakeMenuK() / 24.0f;
    left = (a0 < a1 ? a0 : a1) + 14.0f;
    for (i = 0;; i++) {
        const f32 w = (f32)FontGetMessageWidth(portTrGame(i == 0 ? "All Badges" : "Equipped Badges")) * s + 8.0f;
        if (i == tab) {
            *x0 = left;
            *x1 = left + w;
            break;
        }
        left += w + 18.0f; /* (room for the hand left of the next word) */
    }
    *y0 = b0 < b1 ? b0 : b1;
    *y1 = b0 < b1 ? b1 : b0;
    return 1;
}

/* Paper Cut's Loadouts key on the remake's page: on the strip over the list (the sheet's opening above BG), from
   the list's left edge, on the line of the cost column's tab (Txt_BPRemain), clear of the rows; the game's place
   off the remake's page; its top kept under the chosen Badges tab's drop (at +10.5 the tab hid the word's top,
   J3 remake2d_menu_on menu_badges). Its drawing, hand and pointer all follow (portBadgeLoadoutsButtonPlace) */
static void winBadgeRemakeLoadoutsPlace(void) {
    f32 a0, b0, a1, b1, c0, d0, c1, d1;
    if (portRemakeBadgePageOn() && portRemakeMenuBox(3, "BG", 0.0f, &a0, &b0, &a1, &b1) &&
        portRemakeMenuBox(3, "Txt_BPRemain", 0.0f, &c0, &d0, &c1, &d1)) {
        portBadgeLoadoutsButtonPlace(1, (a0 < a1 ? a0 : a1) + 4.0f, (d0 + d1) / 2.0f + 4.5f);
    } else {
        portBadgeLoadoutsButtonPlace(0, 0.0f, 0.0f);
    }
}

/* the "{Y} Find" hint's place (its left and top, the page unslid): on the remake's page on the strip over the
   list beside the Loadouts key (12 right of it, or where it would start), on the cost column's tab's line, in ink
   (the foot bar holds the lists' words and the sort hint); else the game's page's place */
static void winBadgeFindPlace(f32* dx, f32* dy) {
    f32 a0, b0, a1, b1, c0, d0, c1, d1, gx, gy;
    *dx = WIN_BADGE_FIND_X;
    *dy = WIN_BADGE_FIND_Y;
    if (!portRemakeBadgePageOn() || !portRemakeMenuBox(3, "BG", 0.0f, &a0, &b0, &a1, &b1) ||
        !portRemakeMenuBox(3, "Txt_BPRemain", 0.0f, &c0, &d0, &c1, &d1)) {
        return;
    }
    winBadgeRemakeLoadoutsPlace();
    *dx = (a0 < a1 ? a0 : a1) + 4.0f;
    if (portBadgeLoadoutsButtonAt(&gx, &gy)) {
        *dx += 2.0f * (gx - *dx) + 12.0f; /* (the key's middle is gx: its right edge, then a gap) */
    }
    *dy = (d0 + d1) / 2.0f + 12.0f;
}

/* the hand: on the chosen list's word (state 0) or the list's row i's Lct_C_ (on its page; state 10) */
static int winBadgeRemakeHand(WindowWork* w, s32 inList, f32* hx, f32* hy) {
    f32 x, y, dy, x0, y0, x1, y1;
    if (!inList) {
        if (!winBadgeRemakeTab(w->badge.tab, 0.0f, &x0, &y0, &x1, &y1)) {
            return 0;
        }
        *hx = x0 - 6.0f;
        *hy = (y0 + y1) / 2.0f;
        return 1;
    }
    if (!winBadgeRemakeGrid(0.0f, &x, &y, &dy) ||
        !portRemakeUnitBox(WIN_BADGE_ROW, "Lct_C_", x, y - (f32)(w->badge.sel[w->badge.tab] % 8) * dy, &x0, &y0, &x1,
                           &y1)) {
        return 0;
    }
    *hx = x0;
    *hy = y0;
    return 1;
}

/* the pointer on the remake's page (state 0 the lists' words, 10 the rows); 1 when it took the mouse */
static int winBadgeRemakeMouse(WindowWork* w) {
    f32 x, y, dy, x0, y0, x1, y1, a0, b0, a1, b1, c0, d0, c1, d1;
    s32 tab, cnt;
    if (!winBadgeRemakeGrid(0.0f, &x, &y, &dy) ||
        !portRemakeUnitBox(WIN_BADGE_ROW, "Btn_Default", x, y, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    if (w->badge.state == 0) {
        tab = w->badge.tab;
        /* (the two words side by side on the foot bar, each its own width: one list of one each) */
        if (winBadgeRemakeTab(0, 0.0f, &a0, &b0, &a1, &b1) && winBadgeRemakeTab(1, 0.0f, &c0, &d0, &c1, &d1) &&
            (portWinMouse(&tab, 0, 1, a0, (b0 + b1) / 2.0f, 0.0f, 0.0f, 1, a1 - a0, b1 > b0 ? b1 - b0 : b0 - b1,
                          NULL) ||
             portWinMouse(&tab, 1, 1, c0, (d0 + d1) / 2.0f, 0.0f, 0.0f, 1, c1 - c0, d1 > d0 ? d1 - d0 : d0 - d1,
                          NULL))) {
            w->buttonTrg |= PAD_BUTTON_A;
        } else if (tab == w->badge.tab && portRemakeMenuBox(3, "BG", 0.0f, &a0, &b0, &a1, &b1) &&
                   portWinMouseIn(a0, b0 < b1 ? b0 : b1, a1, b0 < b1 ? b1 : b0)) {
            w->buttonTrg |= PAD_BUTTON_A; /* (a click on the list: into it, as A on its word) */
        }
        if (tab != w->badge.tab) {
            w->dirRep |= DEMO_STICK_DOWN; /* (a step of the stick, which builds the equipped list) */
        }
    } else if (w->badge.state == 10) {
        tab = w->badge.tab;
        cnt = (tab == 0 ? pouchGetHaveBadgeCnt() : w->badge.count) - w->badge.page[tab] * 8;
        if (portWinMouse(&w->badge.sel[tab], w->badge.page[tab] * 8, cnt < 8 ? cnt : 8, x0, (y0 + y1) / 2.0f, 0.0f, dy,
                         1, x1 - x0, y0 < y1 ? y1 - y0 : y0 - y1, SFX_NAME_WORD(0x20035))) {
            w->buttonTrg |= PAD_BUTTON_A;
        }
    }
    /* a click on the sort hint (the foot bar's key words): Z */
    if ((w->badge.state == 0 || w->badge.state == 10) &&
        portRemakeMenuBox(3, "Txt_KeyAssign", 0.0f, &a0, &b0, &a1, &b1) &&
        portWinClickIn(a1 - 220.0f * portRemakeMenuK(), b0 < b1 ? b0 : b1, a1, b0 < b1 ? b1 : b0)) {
        w->buttonTrg |= PAD_TRIGGER_Z;
    }
    return 1;
}
#endif

/**
 * Run from win_root.c each time the Badges window comes to the front:
 * snaps the list scroll to the saved pages, sets the help text for the current tab
 * and rebuilds the equipped list.
 */
void PORT_HOOKABLE(winBadgeInit2)(WindowWork* w) {
    w->helpTgtX = -270.0f;
    w->helpTgtY = 125 - w->badge.tab * 40;
#ifdef TTYD_BACKEND_AURORA
    sLoadoutsChosen = 0;
    winBadgeRemakeHand(w, 0, &w->helpTgtX, &w->helpTgtY);
#endif
    w->badge.scroll[0] = w->badge.scrollTgt[0] = 184.0f * w->badge.page[0];
    w->badge.scroll[1] = w->badge.scrollTgt[1] = 184.0f * w->badge.page[1];
    winMsgEntry(w, 0, WIN_BADGE_TAB_HELP(w->badge.tab), 0);
    winMakeEquipList(w);
}

/** Closing hook for the Badges window; empty. */
void PORT_HOOKABLE(winBadgeExit)(WindowWork* w) {
}

/**
 * After a badge change, reloads the menu's Mario models
 * so they show the L Emblem / W Emblem outfits (a_mario_l, a_mario_w, a_mario_wl),
 * or the matching 8-bit Mario animations when Mario is in 8-bit form.
 */
static void mario_change(WindowWork* w, s32 unused) {
    s32 hasLeft = pouchEquipCheckBadge(ITEM_L_EMBLEM);
    s32 hasRight = pouchEquipCheckBadge(ITEM_W_EMBLEM);
    const char* model;
    const char* animL;
    const char* animR;

    if (w->flags & WIN_FLAG_8BIT_MARIO) {
        if (hasLeft && !hasRight) {
            animL = "S_2";
            animR = "W_15";
        } else if (!hasLeft && hasRight) {
            animL = "S_3";
            animR = "W_17";
        } else if (hasLeft && hasRight) {
            animL = "S_4";
            animR = "W_18";
        } else {
            animL = "S_1";
            animR = "W_1";
        }
        if (w->mario.poseId != -1) {
            animPoseRelease(w->mario.poseId);
            w->mario.poseId = animPoseEntry("d_mario", 0);
            animPoseSetAnim(w->mario.poseId, animL, 1);
            animPoseSetMaterialFlagOn(w->mario.poseId, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
        }
        if (w->log.pose != -1) {
            animPoseRelease(w->log.pose);
            w->log.pose = animPoseEntry("d_mario", 0);
            animPoseSetAnim(w->log.pose, animR, 1);
            animPoseSetMaterialFlagOn(w->log.pose, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
        }
    } else {
        if (hasLeft && !hasRight) {
            model = "a_mario_l";
        } else if (!hasLeft && hasRight) {
            model = "a_mario_w";
        } else if (hasLeft && hasRight) {
            model = "a_mario_wl";
        } else {
            model = "a_mario";
        }
        if (w->mario.poseId != -1) {
            animPoseRelease(w->mario.poseId);
            w->mario.poseId = animPoseEntry(model, 0);
            animPoseSetAnim(w->mario.poseId, "M_S_1", 1);
            animPoseSetMaterialFlagOn(w->mario.poseId, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
        }
        if (w->log.pose != -1) {
            animPoseRelease(w->log.pose);
            w->log.pose = animPoseEntry(model, 0);
            animPoseSetAnim(w->log.pose, "M_W_1", 1);
            animPoseSetMaterialFlagOn(w->log.pose, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
        }
    }
}

/* sort_data tables for the badge list (winSortEntry type) */
enum { WIN_SORT_BADGE_ALL = 2,
       WIN_SORT_BADGE_EQUIP = 3 };

/**
 * Badges window input.
 * State 0 picks the "All Badges" / "Equipped" tab,
 * state 10 moves through the list (L/R page) and equips or removes the badge on A if BP allows,
 * state 1000 runs the Z sort menu. Returns -1 on B (back), -2 on Start (close the menu), else 0.
 */
s32 PORT_HOOKABLE(winBadgeMain)(WindowWork* w) {
    PouchData* pouch = pouchGetPtr();
    s32 tab;
    s32 cnt;
    s32 pages;
    s32 mode;

#ifdef TARGET_PC
#ifdef TTYD_BACKEND_AURORA
    /* Frankly's badge lesson has the menu (port/include/port/menu_tap.h: winLectureOn): none of Paper Cut's pages
     * opens over the list meanwhile (the lesson lets through A, Right and Start alone, and every page's way out is
     * B). One open under it all the same: B for it, its own way out, until it has closed */
    const int lesson = portWinLectureOn();
    if (lesson && (w->badge.state == 2000 || w->badge.state == 2001)) {
        w->buttonTrg = PAD_BUTTON_B;
        w->buttonRep = 0;
        w->dirTrg = 0;
        w->dirRep = 0;
    }
    /* the loadouts page (port/include/port/badge_loadouts.h) over the list: the page's Loadouts button (A on
     * it, a click or a tap) or X opens it from the tabs or the list; back on the tabs (or the button) when it
     * closes, the badges worn as it left them */
    if (w->badge.state == 2000) {
        portPausePageMain(w);
        if (portPausePage() == NULL) {
            w->badge.state = 0;
            winMakeEquipList(w);
            mario_change(w, 0);
            winMsgEntry(w, 0,
                        sLoadoutsChosen ? portBadgeLoadoutsButtonMsg() : WIN_BADGE_TAB_HELP(w->badge.tab), 0);
        }
        return 0;
    }
    /* the badge folder's stall's fold (port/include/port/badge_builder.h): the builder over the list as the tab
     * opens, back on the tabs when it closes (the loadouts page's state) */
    if ((w->badge.state == 0 || w->badge.state == 10) && !lesson && portBadgeStallOpen()) {
        w->badge.state = 2000;
        return 0;
    }
    /* find a badge (port/include/port/menu_search.h): Y, or a tap on its hint; back on the list at the match */
    if (w->badge.state == 2001) {
        portPausePageMain(w);
        if (portPausePage() == NULL) {
            const s32 at = portMenuSearchTake();
            w->badge.state = 0;
            winMakeEquipList(w);
            mario_change(w, 0);
            if (at >= 0 && at < pouchGetHaveBadgeCnt()) {
                w->badge.tab = 0;
                w->badge.sel[0] = at;
                w->badge.page[0] = at / 8;
                w->badge.state = 10;
            } else {
                winMsgEntry(w, 0, WIN_BADGE_TAB_HELP(w->badge.tab), 0);
            }
        }
        return 0;
    }
    {
        f32 fx, fy;
        winBadgeFindPlace(&fx, &fy);
        /* (the lesson last: the hint's tap is still asked, which keeps its place for the tests' "hint:find"; the
           pointer gives it nothing in the lesson) */
        if ((w->badge.state == 0 || w->badge.state == 10) && pouchGetHaveBadgeCnt() > 0 && portLabOn("menu_search") &&
            ((w->buttonTrg & PAD_BUTTON_Y) || portMenuSearchHintTapped(fx, fy)) && !lesson) {
            psndSFXOn(SFX_NAME_WORD(0x20012));
            portPauseOpenPage(&gPortMenuSearch, PORT_SEARCH_BADGES);
            w->badge.state = 2001;
            return 0;
        }
    }
    winBadgeRemakeLoadoutsPlace(); /* (the Loadouts key's place on this page, for the pointer and the hand below) */
    if (!portBadgeLoadoutsPageOn() || lesson) {
        sLoadoutsChosen = 0;
    }
    /* the page's own Loadouts button: the pointer over it chooses it (on the tabs), a click or a tap opens it; A
     * with the hand on it opens it; X anywhere on the page is its shortcut (none of it in the lesson) */
    if ((w->badge.state == 0 || w->badge.state == 10) && !lesson) {
        f32 gx, gy;
        const s32 point = portBadgeLoadoutsButtonPoint();
        if (point == 0 && sLoadoutsChosen && portMenuPoint(&gx, &gy) != 0) {
            sLoadoutsChosen = 0; /* (the pointer went elsewhere: the tabs and the list are the mouse's code below) */
        }
        if (point == 1 && w->badge.state == 0 && !sLoadoutsChosen) {
            sLoadoutsChosen = 1;
            psndSFXOn(SFX_NAME_WORD(0x20005));
        }
        if (point == 2 || (w->buttonTrg & PAD_BUTTON_X) ||
            (w->badge.state == 0 && sLoadoutsChosen && (w->buttonTrg & PAD_BUTTON_A))) {
            if (point == 2) {
                sLoadoutsChosen = 1;
            } else if (w->badge.state != 0) {
                sLoadoutsChosen = 0; /* (X from the list: back on the tabs as before) */
            }
            psndSFXOn(SFX_NAME_WORD(0x20012));
            portPauseOpenPage(&gPortBadgeLoadouts, 0);
            w->badge.state = 2000;
            return 0;
        }
    }
    /* the hand on the button: the stick back onto the tabs, B and Start as on them, the help its own */
    if (w->badge.state == 0 && sLoadoutsChosen) {
        if (w->buttonTrg & PAD_BUTTON_B) {
            psndSFXOn(SFX_NAME_WORD(0x20013));
            return -1;
        }
        if (w->buttonTrg & PAD_BUTTON_START) {
            return -2;
        }
        if (w->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
            sLoadoutsChosen = 0;
            w->badge.tab = (w->dirRep & DEMO_STICK_UP) ? 1 : 0;
            psndSFXOn(SFX_NAME_WORD(0x20005));
            if (w->badge.tab) {
                winMakeEquipList(w);
            }
            w->helpTgtX = -270.0f;
            w->helpTgtY = VERSION_PICK(125, 130) - w->badge.tab * VERSION_PICK(40, 45);
#ifdef TTYD_BACKEND_AURORA
            winBadgeRemakeHand(w, 0, &w->helpTgtX, &w->helpTgtY);
#endif
            winMsgEntry(w, 0, WIN_BADGE_TAB_HELP(w->badge.tab), 0);
            return 0;
        }
        portBadgeLoadoutsButtonHand(&w->helpTgtX, &w->helpTgtY);
        winMsgEntry(w, 0, portBadgeLoadoutsButtonMsg(), 0);
        return 0;
    }
    /* up from All Badges, down from Equipped Badges: onto the button */
    if (w->badge.state == 0 && portBadgeLoadoutsPageOn() && !lesson &&
        (((w->dirRep & DEMO_STICK_UP) && w->badge.tab == 0) || ((w->dirRep & DEMO_STICK_DOWN) && w->badge.tab == 1))) {
        sLoadoutsChosen = 1;
        psndSFXOn(SFX_NAME_WORD(0x20005));
        portBadgeLoadoutsButtonHand(&w->helpTgtX, &w->helpTgtY);
        winMsgEntry(w, 0, portBadgeLoadoutsButtonMsg(), 0);
        return 0;
    }
#endif
    /* the mouse (portWinMouse): the two lists' buttons (a step of the stick, which builds the equipped
     * list), then the page's badges */
#ifdef TTYD_BACKEND_AURORA
    if (winBadgeRemakeMouse(w)) {
        /* (the remake's page: its places, winBadgeRemakeMouse; its sort hint's click there too) */
        goto remake_mouse;
    }
#endif
    if (w->badge.state == 0) {
        tab = w->badge.tab;
        if (portWinMouse(&tab, 0, 2, -270.0f, VERSION_PICK(125, 130), 0.0f, VERSION_PICK(40, 45), 1, 160.0f, 36.0f, NULL)) {
            w->buttonTrg |= PAD_BUTTON_A;
        } else if (tab == w->badge.tab && portWinMouseIn(-100.0f, 110.0f - 7 * 23.0f - 12.0f, 150.0f, 110.0f + 12.0f)) {
            w->buttonTrg |= PAD_BUTTON_A; /* (a click on the list: into it, as A on its button) */
        }
        if (tab != w->badge.tab) {
            w->dirRep |= DEMO_STICK_DOWN;
        }
    } else if (w->badge.state == 10) {
        tab = w->badge.tab;
        cnt = (tab == 0 ? pouchGetHaveBadgeCnt() : w->badge.count) - w->badge.page[tab] * 8;
        if (portWinMouse(&w->badge.sel[tab], w->badge.page[tab] * 8, cnt < 8 ? cnt : 8, -110.0f, 110.0f, 0.0f, 23.0f, 1, 260.0f, 23.0f, SFX_NAME_WORD(0x20035))) {
            w->buttonTrg |= PAD_BUTTON_A;
        }
    }
    /* a click on the "{Z} Sort" hint: Z */
    if ((w->badge.state == 0 || w->badge.state == 10) && portWinClickIn(70.0f, -112.0f, 236.0f, -74.0f)) {
        w->buttonTrg |= PAD_TRIGGER_Z;
    }
#ifdef TTYD_BACKEND_AURORA
remake_mouse:
#endif
#endif
    switch (w->badge.state) {
        case 0:
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                return -1;
            }
            if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            if (w->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
                w->badge.tab = 1 - w->badge.tab;
                psndSFXOn(SFX_NAME_WORD(0x20005));
                if (w->badge.tab) {
                    winMakeEquipList(w);
                }
            } else if (w->buttonTrg & PAD_BUTTON_A) {
                if (w->badge.tab == 0 && !pouchGetHaveBadgeCnt()) {
                    break;
                }
                if (w->badge.tab == 1 && w->badge.count == 0) {
                    break;
                }
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->badge.state = 10;
                break;
            } else if (w->buttonTrg & PAD_TRIGGER_Z) {
                winSortEntry(w, w->badge.tab == 0 ? WIN_SORT_BADGE_ALL : WIN_SORT_BADGE_EQUIP, -310.0f, 150.0f);
                w->savedState = w->badge.state;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->badge.state = 1000;
            }
            w->helpTgtX = -270.0f;
            w->helpTgtY = VERSION_PICK(125, 130) - w->badge.tab * VERSION_PICK(40, 45);
#ifdef TTYD_BACKEND_AURORA
            winBadgeRemakeHand(w, 0, &w->helpTgtX, &w->helpTgtY);
#endif
            winMsgEntry(w, 0, WIN_BADGE_TAB_HELP(w->badge.tab), 0);
            break;
        case 10:
            if (w->badge.tab == 0) {
                cnt = pouchGetHaveBadgeCnt();
            } else {
                cnt = w->badge.count;
            }
            pages = (cnt + 7) / 8;
            tab = w->badge.tab;
#ifdef TARGET_PC
            /* the second screen's menu: the game wears the badge or takes it off, from a tap
               (port/companion.h); the equipped list's mark changes here at once */
            if (gPortCompanionMenu && (w->buttonTrg & PAD_BUTTON_A)) {
                const s32 at = tab == 0 ? w->badge.sel[0] : w->badge.sel[1];
                const s32 idx = tab == 0 ? at : w->badge.list[at].idx;
                if (idx >= 0 && idx < pouchGetHaveBadgeCnt()) {
                    portCompanionTap(PORT_COMPANION_TAP_BADGE, idx, 0);
                    if (tab != 0 && (w->badge.list[at].equipped ||
                                     pouch->availableBP >= itemDataTable[pouchHaveBadge(idx)].bp_cost)) {
                        w->badge.list[at].equipped = !w->badge.list[at].equipped;
                    }
                }
            } else
#endif
            if (w->buttonTrg & PAD_BUTTON_A) {
                if (tab == 0) {
                    s32 idx = w->badge.sel[tab];
                    if (pouchEquipCheckBadgeIndex(idx)) {
                        psndSFXOn(SFX_NAME_WORD(0x20039));
                        pouchUnEquipBadgeIndex(idx);
#ifdef TARGET_PC
                        portStateSyncCoopBadgeWorn(pouchHaveBadge(idx), 0);
                    } else if (portBadgeComboWearRefused(pouchHaveBadge(idx))) {
                        psndSFXOn(SFX_NAME_WORD(0x20014)); /* (why: the help box, below) */
#endif
                    } else if (pouch->availableBP >= itemDataTable[pouchHaveBadge(idx)].bp_cost) {
                        psndSFXOn(SFX_NAME_WORD(0x20038));
                        pouchEquipBadgeIndex(idx);
#ifdef TARGET_PC
                        portStateSyncCoopBadgeWorn(pouchHaveBadge(idx), 1);
#endif
                    } else {
                        psndSFXOn(SFX_NAME_WORD(0x20014));
                    }
                    pouchReviseMarioParam();
                    pouchRevisePartyParam();
                    mario_change(w, pouchHaveBadge(idx));
                } else {
                    // FAKE: the selection is read through w advanced by tab words (sel[0] of the shifted work); w->badge.sel[tab] swaps r27/r28, an s32* &w->badge.sel[tab] folds 0x3E4 into an addi + lwzx
                    WindowWork* wt = (WindowWork*)((s32*)w + tab);
                    s32 idx = w->badge.list[wt->badge.sel[0]].idx;
                    if (w->badge.list[wt->badge.sel[0]].equipped) {
                        psndSFXOn(SFX_NAME_WORD(0x20039));
                        pouchUnEquipBadgeIndex(idx);
                        w->badge.list[wt->badge.sel[0]].equipped = 0;
#ifdef TARGET_PC
                        portStateSyncCoopBadgeWorn(pouchHaveBadge(idx), 0);
                    } else if (portBadgeComboWearRefused(pouchHaveBadge(idx))) {
                        psndSFXOn(SFX_NAME_WORD(0x20014));
#endif
                    } else if (pouch->availableBP >= itemDataTable[pouchHaveBadge(idx)].bp_cost) {
                        psndSFXOn(SFX_NAME_WORD(0x20038));
                        pouchEquipBadgeIndex(idx);
                        w->badge.list[wt->badge.sel[0]].equipped = 1;
#ifdef TARGET_PC
                        portStateSyncCoopBadgeWorn(pouchHaveBadge(idx), 1);
#endif
                    }
                    pouchReviseMarioParam();
                    pouchRevisePartyParam();
                    mario_change(w, pouchHaveBadge(idx));
                }
            } else if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                w->badge.state = 0;
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            } else if (w->buttonRep & PAD_TRIGGER_L) {
                w->badge.page[tab]--;
                if (w->badge.page[tab] < 0) {
                    w->badge.page[tab] = 0;
                }
                w->badge.sel[tab] = w->badge.page[tab] * 8;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonRep & PAD_TRIGGER_R) {
                w->badge.page[tab]++;
                if (w->badge.page[tab] >= pages) {
                    w->badge.page[tab] = pages - 1;
                }
                w->badge.sel[tab] = w->badge.page[tab] * 8;
                psndSFXOn(SFX_NAME_WORD(0x20035));
#ifdef TARGET_PC
            } else if (portListPageRows() && (w->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT))) {
                /* Left and Right page through the list, as L and R (port/include/port/qol.h) */
                w->badge.page[tab] += (w->dirRep & DEMO_STICK_LEFT) ? -1 : 1;
                if (w->badge.page[tab] < 0) {
                    w->badge.page[tab] = 0;
                }
                if (w->badge.page[tab] >= pages) {
                    w->badge.page[tab] = pages - 1;
                }
                w->badge.sel[tab] = w->badge.page[tab] * 8;
                psndSFXOn(SFX_NAME_WORD(0x20035));
#endif
            } else if (w->dirRep & DEMO_STICK_UP) {
                w->badge.sel[tab]--;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_DOWN) {
                w->badge.sel[tab]++;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonTrg & PAD_TRIGGER_Z) {
                winSortEntry(w, tab == 0 ? WIN_SORT_BADGE_ALL : WIN_SORT_BADGE_EQUIP, -310.0f, 150.0f);
                w->savedState = w->badge.state;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->badge.state = 1000;
            }
            if (w->badge.sel[tab] < 0) {
                w->badge.sel[tab] = cnt - 1;
            }
            if (w->badge.sel[tab] >= cnt) {
                w->badge.sel[tab] = 0;
            }
            w->badge.page[tab] = w->badge.sel[tab] / 8;
            w->helpTgtX = -110.0f;
            w->helpTgtY = 110 - (w->badge.sel[tab] % 8) * 23;
#ifdef TTYD_BACKEND_AURORA
            winBadgeRemakeHand(w, 1, &w->helpTgtX, &w->helpTgtY);
#endif
            if (w->badge.tab == 0) {
                mode = pouchHaveBadge(w->badge.sel[tab]);
            } else {
                mode = w->badge.list[w->badge.sel[tab]].id;
            }
#ifdef TTYD_BACKEND_AURORA
            {
                /* a combined badge's limit just refused it: why, for a moment (badge_builder_aurora.c's text) */
                const char* why = portBadgeComboWearMsg(mode);
                if (why != NULL) {
                    winMsgEntry(w, mode, why, 0);
                    break;
                }
            }
#endif
            winMsgEntry(w, mode, itemDataTable[mode].menu_description, 0);
            break;
        case 1000:
            if (!winSortWait(w)) {
                w->badge.state = w->savedState;
            }
            if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            break;
    }
    return 0;
}

/**
 * Every frame: eases each tab's list scroll a quarter of the way toward its current page (184 units per 8-row
 * page).
 */
void PORT_HOOKABLE(winBadgeMain2)(WindowWork* w) {
    s32 i;
    for (i = 0; i < 2; i++) {
        w->badge.scrollTgt[i] = 184.0f * w->badge.page[i];
        w->badge.scroll[i] += (w->badge.scrollTgt[i] - w->badge.scroll[i]) / 4.0f;
    }
}

static void badge_disp(WindowWork* w, f32 xo, f32 yo);

#ifdef TARGET_PC
/* Higher stat caps (port/include/port/gameplus.h): past 100 BP each pip stands for a few, so the panel keeps
 * its ten rows of ten; a third digit drawn smaller */
#define BP_PER_PIP ((pouch->maximumBP + 99) / 100 > 1 ? (pouch->maximumBP + 99) / 100 : 1)
#define BP_PIPS (((s32)pouch->maximumBP + BP_PER_PIP - 1) / BP_PER_PIP)
#define BP_AVAIL_PIPS ((s32)pouch->availableBP / BP_PER_PIP)
#define BP_NUM_SCALE(v) ((v) > 99 ? 0.6f : 0.8f)
#else
#define BP_PIPS pouch->maximumBP
#define BP_AVAIL_PIPS pouch->availableBP
#define BP_NUM_SCALE(v) 0.8f
#endif
#define Q ((BP_PIPS + 9) / 10)

#ifdef TTYD_BACKEND_AURORA
/* pip i's box (0 the first) on the BP panel: row i / 10 on Lct_BPOn<row>'s place, Badge_BP_On's BP<i % 10 + 1>'s box
   in it */
static int winBadgeRemakePip(s32 i, f32 px, f32* x0, f32* y0, f32* x1, f32* y1) {
    char bone[24];
    f32 a0, b0, a1, b1;
    snprintf(bone, sizeof(bone), "Lct_BPOn%02d", (int)(i / 10));
    if (!portRemakeMenuBox(3, bone, px, &a0, &b0, &a1, &b1)) {
        return 0;
    }
    snprintf(bone, sizeof(bone), "BP%d", (int)(i % 10 + 1));
    return portRemakeUnitBox(WIN_BADGE_PIPS, bone, a0, b0, x0, y0, x1, y1);
}

static void winBadgeDispRemake(WindowWork* w, s32 n) {
    static const GXColor kW = {0xFF, 0xFF, 0xFF, 0xFF};
    PouchData* pouch = pouchGetPtr();
    const f32 px = w->menu[n].x, k = portRemakeMenuK();
    const s32 tab = w->badge.tab;
    const s32 cnt = tab == 0 ? pouchGetHaveBadgeCnt() : w->badge.count;
    unsigned char ink[4] = {0x00, 0x00, 0x00, 0xFF}, grey[4] = {0x7F, 0x7F, 0x7F, 0xFF};
    unsigned char lit[4] = {0xFF, 0xFF, 0xFF, 0xFF}, dim[4] = {0xB4, 0xB4, 0xB4, 0xFF}, word[4];
    f32 gx, gy, dy, x0, y0, x1, y1, top, bottom, scrollRows;
    char buf[16];
    s32 i, j;

    /* in the layout's depth order: the list's panel and its rows (under the sheet's opening), the panel's top
       shadow, the foot bar, the sheet, then the BP panel's words and pips over the sheet */
    portRemakeMenuPic(3, 42, "BG", px);
    /* the rows, scrolled as the game's list (its pages 184 apart, eight rows each), between the layout's scissor
       top and the foot bar */
    if (winBadgeRemakeGrid(px, &gx, &gy, &dy)) {
        top = 240.0f;
        bottom = -240.0f;
        if (portRemakeMenuBox(3, "Lct_ScissorTop", px, &x0, &y0, &x1, &y1)) {
            top = y0;
        }
        if (portRemakeMenuBox(3, "BaseKey", px, &x0, &y0, &x1, &y1)) {
            bottom = y0 > y1 ? y0 : y1;
        }
        top = top > 240.0f ? 240.0f : top;
        bottom = bottom < -240.0f ? -240.0f : bottom;
        if (top > bottom) {
#ifdef TARGET_PC
            winPageScissor(0, (u32)(240.0f - top), 0x260, (u32)(top - bottom)); /* (fitted with the menu over the help box) */
#else
            GXSetScissor(0, (u32)(240.0f - top), 0x260, (u32)(top - bottom));
#endif
        }
        portRemakeUnitColour(WIN_BADGE_ROW, "Mt_Txt_Name", ink);
        scrollRows = w->badge.scroll[tab] / 184.0f * 8.0f;
        for (i = 0; i < cnt; i++) {
            const s32 badge = tab == 0 ? pouchHaveBadge(i) : w->badge.list[i].id;
            const s32 worn = tab == 0 ? pouchEquipCheckBadgeIndex(i) : w->badge.list[i].equipped;
            const BOOL off = !worn && itemDataTable[badge].bp_cost > pouch->availableBP;
            const BOOL chosen = w->badge.state == 10 && i == w->badge.sel[tab];
            const f32 ry = gy - ((f32)i - scrollRows) * dy;
            const s32 cost = itemDataTable[badge].bp_cost;
            if (ry - dy > top || ry + dy < bottom) {
                continue;
            }
            if (portRemakeUnitBox(WIN_BADGE_ROW, chosen ? "Btn_Select" : "Btn_Default", gx, ry, &x0, &y0, &x1, &y1)) {
                portRemakeMenuPicture(chosen ? (off ? 49 : worn ? 48 : 47) : (off ? 46 : worn ? 45 : 44), x0, y0, x1, y1);
            }
            if (portRemakeUnitBox(WIN_BADGE_ROW, "Icon", gx, ry, &x0, &y0, &x1, &y1)) {
                const f32 s = (x1 - x0) / 40.0f;
                if (off) {
                    winIconGrayInit();
                } else {
                    winIconInit();
                }
                winIconSet(itemDataTable[badge].icon_id, (Vec){(x0 + x1) / 2.0f, (y0 + y1) / 2.0f, 0.0f},
                           (Vec){s, s, s}, kW);
            }
            if (portRemakeUnitBox(WIN_BADGE_ROW, "Txt_Name", gx, ry, &x0, &y0, &x1, &y1)) {
                portRemakeMenuBoxText(x0, y0, x1, y1, -1, 42.0f, 0, off ? grey : ink, msgSearch(itemDataTable[badge].name));
            }
            if (portRemakeUnitBox(WIN_BADGE_ROW, "Txt_BP", gx, ry, &x0, &y0, &x1, &y1)) {
                word[0] = word[1] = word[2] = word[3] = 0xFF;
                portRemakeUnitColour(WIN_BADGE_ROW, "Mt_Txt_BP", word);
                sprintf(buf, "%d", (int)cost);
                portRemakeMenuBoxText(x0, y0, x1, y1, 0, 50.0f, 0, word, buf);
            }
            /* its cost's pips from Lct_BP_On / _Off (Badge_BP_On's places): lit when worn */
            if (portRemakeUnitBox(WIN_BADGE_ROW, worn ? "Lct_BP_On" : "Lct_BP_Off", gx, ry, &x0, &y0, &x1, &y1)) {
                for (j = 0; j < cost && j < 10; j++) {
                    char bone[8];
                    f32 p0, q0, p1, q1;
                    snprintf(bone, sizeof(bone), "BP%d", (int)(j + 1));
                    if (portRemakeUnitBox(WIN_BADGE_PIPS, bone, x0, y0, &p0, &q0, &p1, &q1)) {
                        portRemakeMenuPicture(worn ? 50 : 51, p0, q0, p1, q1);
                    }
                }
            }
        }
        GXSetScissor(0, 0, 0x260, 0x1E0);
    }
    portRemakeMenuPic(3, 40, "Sheet_Sdw", px);
    /* the foot bar and its sort hint */
    portRemakeMenuPic(3, 43, "BaseKey", px);
    if (portRemakeMenuBox(3, "Txt_KeyAssign", px, &x0, &y0, &x1, &y1)) {
        const char* msg = msgSearch("msg_menu_sort_narabikae");
        f32 ww;
        word[0] = word[1] = word[2] = word[3] = 0xFF;
        portRemakeMenuColour(3, "Mt_Txt_KeyAssign", word);
        portRemakeMenuBoxText(x0, y0, x1, y1, 1, 34.0f, 0, word, msg);
        ww = (f32)FontGetMessageWidth(msg) * 0.8f * 34.0f * k / 24.0f;
        winIconInit();
        winIconSet(ICON_217, (Vec){x1 - ww - 16.0f, (y0 + y1) / 2.0f - 6.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, kW);
    }
    portRemakeMenuPic(3, 41, "Sheet_Badge", px);
    /* over the sheet: the BP panel's title (BP left), BP left of the most, a pip per point (lit while left, spent
       once worn); the cost column's word on the sheet's top right tab (Txt_BPRemain) */
    portRemakeMenuText(3, "Txt_BPTitle", "Mt_Txt_BP_Title", px, 0, 40.0f, 0, msgSearch("msg_menu_badge_nokori"));
    sprintf(buf, "%d", (int)pouch->availableBP);
    portRemakeMenuText(3, "Txt_BPUnused", "Txt_BPUnused1", px, 1, 60.0f, 1, buf);
    sprintf(buf, "/%d", (int)pouch->maximumBP);
    portRemakeMenuText(3, "Txt_BP", "Txt_BP1", px, -1, 50.0f, 1, buf);
    for (i = 0; i < BP_PIPS && i < 100; i++) {
        if (winBadgeRemakePip(i, px, &x0, &y0, &x1, &y1)) {
            portRemakeMenuPicture(i < BP_AVAIL_PIPS ? 50 : 51, x0, y0, x1, y1);
        }
    }
    portRemakeMenuText(3, "Txt_BPRemain", "Mt_Txt_BPRemain", px, 0, 34.0f, 0, msgSearch("msg_menu_badge_hituyou"));
    /* the game's two lists' words (Paper Cut's place, winBadgeRemakeTab), the chosen one lit */
    for (i = 0; i < 2; i++) {
        if (winBadgeRemakeTab(i, px, &x0, &y0, &x1, &y1)) {
            portRemakeMenuBoxText(x0, y0, x1, y1, 0, 36.0f, 1, i == tab ? lit : dim,
                                  portTrGame(i == 0 ? "All Badges" : "Equipped Badges"));
        }
    }
    /* the game's page arrows at the panel's right edge, in its margin right of the rows: between the rows' top
       (Lct_ScissorTop; over it the strip holds the cost column's tab) and the foot bar's top (BaseKey; under it the
       sort hint) */
    if (portRemakeMenuBox(3, "BG", px, &x0, &y0, &x1, &y1)) {
        const f32 ax = x1 - 14.0f;
        f32 hi = y0 > y1 ? y0 : y1, lo = y0 > y1 ? y1 : y0;
        if (portRemakeMenuBox(3, "Lct_ScissorTop", px, &x0, &y0, &x1, &y1)) {
            hi = y0 - 16.0f;
        }
        if (portRemakeMenuBox(3, "BaseKey", px, &x0, &y0, &x1, &y1)) {
            lo = y0 > y1 ? y0 : y1;
        }
        if (w->badge.page[tab] > 0) {
            winTexInit((TEXPalette*)*w->res->data);
            winTexSet(0x17, (Vec){ax, hi + 4.0f, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, kW);
            winIconInit();
            winIconSet(ICON_07E, (Vec){ax, hi - 12.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, kW);
        }
        if (cnt > w->badge.page[tab] * 8 + 8) {
            winTexInit((TEXPalette*)*w->res->data);
            winTexSet(0x17, (Vec){ax, lo + 8.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, kW);
            winIconInit();
            winIconSet(ICON_080, (Vec){ax, lo + 24.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, kW);
        }
    }
}
#endif

/**
 * Draws the Badges window (menu slot n): the two tabs,
 * the BP panel with total and remaining BP and a pip per BP point, then the badge list via badge_disp.
 */
void PORT_HOOKABLE(winBadgeDisp)(s32 camId, void* param, s32 n) {
    WindowWork* w = param;
    GXColor white = {255, 255, 255, 255};
    GXColor black = {0, 0, 0, 255};
    s32 i;
    s32 off;
    PouchData* pouch = pouchGetPtr();
    f32 c;
    f32 b;
    f32 a;
    f32 yy;
    f32 d;
    f32 x = w->menu[n].x;
    f32 y = w->menu[n].y;
#if VERSION >= VERSION_US
    f32 tw;
#endif

#ifdef TTYD_BACKEND_AURORA
    if (portRemakeBadgePageOn()) {
        /* remake menus: the remake's Badges page (winBadgeDispRemake); Paper Cut's pages over the list alone, its
           Loadouts key on the strip over the list and the Y hint on the foot bar (clear of the rows) */
        f32 fx, fy;
        if ((w->badge.state == 2000 || w->badge.state == 2001) && portPausePage() != NULL) {
            portRemakeMenuPic(3, 41, "Sheet_Badge", x);
            portPausePageDisp(w, x, y);
            return;
        }
        winBadgeDispRemake(w, n);
        winBadgeRemakeLoadoutsPlace();
        portBadgeLoadoutsButton(x, y, sLoadoutsChosen && w->badge.state == 0);
        if (pouchGetHaveBadgeCnt() > 0) {
            winBadgeFindPlace(&fx, &fy);
            portMenuSearchHint(x, y, fx, fy);
        }
        return;
    }
    portBadgeLoadoutsButtonPlace(0, 0.0f, 0.0f); /* (the game's page: the key at its own place) */
#endif
    winBgGX(w, 3, x, y);
#ifdef TTYD_BACKEND_AURORA
    /* a page of Paper Cut's over the list (loadouts, the builder, Find): its own panel alone on the sheet, so
       the list's windows are not drawn under it (they showed round its edges) */
    if ((w->badge.state == 2000 || w->badge.state == 2001) && portPausePage() != NULL) {
        portPausePageDisp(w, x, y);
        return;
    }
#endif
    winKirinukiGX(w, 0, x - 100.0f, 20.0f + (120.0f + y), 365.0f, 210.0f);
    a = 105.0f + y;
    c = (x - 190.0f) - 4.0f;
    b = 4.0f + a;
    for (i = 0; i < 2; i++) {
        off = i * VERSION_PICK(40, 45);
        if (i == w->badge.tab) {
            winTexInit((TEXPalette*)*w->res->data);
            winTexSet(0xB4, (Vec){x - 190.0f, VERSION_PICK(20.0f, 25.0f) + (a - off), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0, 0, 0, 0x80});
            winTexInit_x2((TEXPalette*)*w->res->data);
            winTexSet_x2(i + 0x1A, 0xB4, (Vec){c, VERSION_PICK(20.0f, 25.0f) + (b - off), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        } else {
            winTexInit_x2((TEXPalette*)*w->res->data);
            winTexSet_x2(i + 0x1A, 0xB4, (Vec){x - 190.0f, VERSION_PICK(20.0f, 25.0f) + (a - off), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0x80, 0x80, 0x80, 0xFF});
        }
    }
    winKirinukiGX(w, 1, x - 260.0f, yy = 20.0f + (40.0f + y), 150.0f, 158 - (10 - Q) * 13);
    winFontInit();
#if VERSION >= VERSION_US
    {
        // US: BP label per language (indexed by gp->language)
        const char* bpLabel[7] = {"ＢＰ", "BP", "OP", "PB", "PM", "PT", "BP"};
        winFontSet((Vec){x - 220.0f, yy = yy - 4.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, bpLabel[gp->language]);
    }
#else
    winFontSet((Vec){x - 220.0f, yy = yy - 4.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, "ＢＰ");
#endif
#if VERSION <= VERSION_DEMO_JP
    winFontSet((Vec){x - 175.0f, yy, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, "%d", pouch->maximumBP);
#else
    winFontSetR((Vec){(x - 175.0f) - 18.0f, yy, 0.0f}, (Vec){BP_NUM_SCALE(pouch->maximumBP), BP_NUM_SCALE(pouch->maximumBP), BP_NUM_SCALE(pouch->maximumBP)}, black, "%s", winZenkakuStr(pouch->maximumBP));
#endif
#if VERSION >= VERSION_US
    tw = FontGetMessageWidth(msgSearch("msg_menu_badge_nokori")) * 0.5f + 60.0f;
    winFontSet((Vec){4.0f + (16.0f + ((x - 260.0f) + (150.0f - tw))), ((20.0f + (y - 108.0f)) - 18.0f) + (10 - Q) * 13, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, black, msgSearch("msg_menu_badge_nokori"));
#else
    winFontSet((Vec){x - 180.0f, ((20.0f + (y - 108.0f)) - 18.0f) + (10 - Q) * 13, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, black, msgSearch("msg_menu_badge_nokori"));
#endif
#if VERSION <= VERSION_DEMO_JP
    winFontSet((Vec){x - 145.0f, ((20.0f + (y - 102.0f)) - 18.0f) + (10 - Q) * 13, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, "%d", pouch->availableBP);
#else
    winFontSetR((Vec){VERSION_PICK((x - 145.0f) - 16.0f, 4.0f + ((x - 145.0f) - 16.0f)), ((20.0f + (y - 102.0f)) - 18.0f) + (10 - Q) * 13, 0.0f}, (Vec){BP_NUM_SCALE(pouch->availableBP), BP_NUM_SCALE(pouch->availableBP), BP_NUM_SCALE(pouch->availableBP)}, black, "%s", winZenkakuStr(pouch->availableBP));
#endif
    winTexInit((TEXPalette*)*w->res->data);
    d = 28.0f + y;
    for (i = 0; i < BP_AVAIL_PIPS; i++) {
        winTexSet(0x1C, (Vec){(x - 242.0f) + (i % 10) * 13, (20.0f + (d - (i / 10) * 13)) - 18.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    }
    for (i = BP_AVAIL_PIPS; i < BP_PIPS; i++) {
        winTexSet(0x1D, (Vec){(x - 242.0f) + (i % 10) * 13, (20.0f + (d - (i / 10) * 13)) - 18.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    }
    badge_disp(w, x, y);
#ifdef TTYD_BACKEND_AURORA
    if (w->badge.state != 2000 && w->badge.state != 2001) {
        portBadgeLoadoutsButton(x, y, sLoadoutsChosen && w->badge.state == 0);
    }
    if (pouchGetHaveBadgeCnt() > 0) {
        portMenuSearchHint(x, y, WIN_BADGE_FIND_X, WIN_BADGE_FIND_Y); /* (no badges: Y finds nothing, no hint) */
    }
    if (w->badge.state == 2000 || w->badge.state == 2001) {
        portPausePageDisp(w, x, y); /* (the loadouts page over the list) */
    }
#endif
}

/**
 * Draws the scrolling badge list for the current tab:
 * equipped highlight, icon, name, BP cost and cost pips, plus the page arrows and the Z sort hint.
 * The JP and later releases gray out badges Mario cannot afford.
 */
static void badge_disp(WindowWork* w, f32 xo, f32 yo) {
    ItemData* item;
    s8* cost;
    s32 j;
#if VERSION <= VERSION_DEMO_JP
    GXColor colA;
    GXColor colB;
    GXColor colU;
    GXColor colD;
#else
    GXColor colA = {255, 255, 255, 255};
    GXColor colB;
    GXColor colU;
    GXColor colD;
#endif
    char buf[64];
    s32 cnt;
    s32 i;
    s32 badge;
    s32 equipped;
    s32 gray;
    f32 scroll;
    f32 width;
    s32 tw;

#if VERSION <= VERSION_DEMO_JP
    colA = (GXColor){255, 255, 255, 255};
    colB = (GXColor){0, 0, 0, 255};
    colU = colA;
    colD = colB;
#endif
    if (w->badge.tab == 0) {
        cnt = pouchGetHaveBadgeCnt();
    } else {
        cnt = w->badge.count;
    }
#ifdef TARGET_PC
    winPageScissor(0, 0x77, 0x260, 0xB8); /* (fitted with the menu over the help box) */
#else
    GXSetScissor(0, 0x77, 0x260, 0xB8);
#endif
    for (i = 0; i < cnt; i++) {
        if (w->badge.tab == 0) {
            badge = pouchHaveBadge(i);
        } else {
            badge = w->badge.list[i].id;
        }
        scroll = w->badge.scroll[w->badge.tab];
        if (w->badge.tab == 0) {
            equipped = pouchEquipCheckBadgeIndex(i);
        } else {
            equipped = w->badge.list[i].equipped;
        }
        if ((scroll + ((yo + 110.0f) - (f32)(i * 23))) > 240.0f) {
            continue;
        }
        if ((scroll + ((yo + 110.0f) - (f32)(i * 23))) < -240.0f) {
            break;
        }
        if (equipped) {
            winTexInit((TEXPalette*)*w->res->data);
#if VERSION <= VERSION_DEMO_JP
            winTexSet(0x1E, (Vec){82.0f + xo, (scroll + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){44.0f, 1.0f, 1.0f}, colA);
#else
            winTexSet(0x1E, (Vec){82.0f + xo, (scroll + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){44.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#endif
        }
#if VERSION <= VERSION_DEMO_JP
        // The demo draws every badge in black, with a plain "%d" cost.
        winIconInit();
        winIconSet(itemDataTable[badge].icon_id, (Vec){xo - 75.0f, (scroll + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){0.54f, 0.54f, 0.54f}, colA);
        item = &itemDataTable[badge];
        winFontInit();
        winFontSet((Vec){xo - 55.0f, scroll + (12.0f + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, colB, item->id);
        cost = &item->bp_cost;
        winFontSet((Vec){130.0f + xo, scroll + (12.0f + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, colB, "%d", *cost);
#else
        if (!equipped && itemDataTable[badge].bp_cost > pouchGetPtr()->availableBP) {
            colB = (GXColor){0x7F, 0x7F, 0x7F, 0xFF};
            gray = 1;
        } else {
            colB = (GXColor){0, 0, 0, 0xFF};
            gray = 0;
        }
        if (!gray) {
            winIconInit();
        } else {
            winIconGrayInit();
        }
        winIconSet(itemDataTable[badge].icon_id, (Vec){xo - 75.0f, (scroll + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){0.54f, 0.54f, 0.54f}, colA);
        item = &itemDataTable[badge];
        winFontInit();
#if VERSION >= VERSION_US
        winFontSetWidth((Vec){xo - 55.0f, scroll + (12.0f + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, colB, 170.0f, msgSearch(item->name));
#else
        winFontSet((Vec){xo - 55.0f, scroll + (12.0f + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, colB, item->id);
#endif
        cost = &item->bp_cost;
        sprintf(buf, "%s", winZenkakuStr(*cost));
        winFontSet((Vec){(142.0f + xo) - (f32)(FontGetMessageWidth(buf) / 2), scroll + (12.0f + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, colB, buf);
#endif
        winTexInit((TEXPalette*)*w->res->data);
        for (j = 0; j < *cost; j++) {
            {
                s32 t;
                winTexSet((t = 0x1D, equipped ? t = 0x1C : 0, t), (Vec){(160.0f + xo) + j * 13, (scroll + ((yo + 110.0f) - (f32)(i * 23))), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, colA);
            }
        }
    }
    GXSetScissor(0, 0, 0x260, 0x1E0);
    {
        f32 ax;
#if VERSION >= VERSION_JP
        colU = (GXColor){255, 255, 255, 255};
        colD = (GXColor){0, 0, 0, 255};
#endif

        if (w->badge.page[w->badge.tab] > 0) {
            winTexInit((TEXPalette*)*w->res->data);
            ax = WIN_ARROWS_X(250.0f + xo, 158.0f + yo, yo - 95.0f);
            winTexSet(0x17, (Vec){ax, 20.0f + (18.0f + (110.0f + yo)), 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, colU);
            winIconInit();
            winIconSet(ICON_07E, (Vec){ax, 20.0f + (113.0f + yo), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, colU);
        }
        if (cnt > w->badge.page[w->badge.tab] * 8 + 8) {
            winTexInit((TEXPalette*)*w->res->data);
            ax = WIN_ARROWS_X(250.0f + xo, 158.0f + yo, yo - 95.0f);
            winTexSet(0x17, (Vec){ax, 20.0f + ((yo - 90.0f) - 15.0f), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, colU);
            winIconInit();
            winIconSet(ICON_080, (Vec){ax, 20.0f + (yo - 90.0f), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, colU);
        }
        width = 0.7f * (f32)(u32)FontGetMessageWidth(msgSearch("msg_menu_sort_narabikae"));
        winFontInit();
        width = xo + (220.0f - width);
        winFontSet((Vec){width, 20.0f + ((yo - 92.0f) - 10.0f), 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, colD, msgSearch("msg_menu_sort_narabikae"));
        winIconInit();
        winIconSet(ICON_217, (Vec){width - 30.0f, 20.0f + ((yo - 100.0f) - 10.0f), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, colU);
        winFontInit();
#ifdef TTYD_BACKEND_AURORA
        if (portPausePage() == NULL) /* (a page of Paper Cut's over the list: its panel starts under this line) */
#endif
        winFontSet((Vec){120.0f + xo, 135.0f + yo, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, colD, msgSearch("msg_menu_badge_hituyou"));
    }
}

#ifdef PORT_MODS
#include "port/hooks/src_window_win_badge.inc"

#endif

#ifdef TARGET_PC
void portStartMenuFitScissor(float* x, float* y, float* w, float* h); /* win_root.c */
/* a scissor on this page: fitted with the Start menu while it is fitted over its help box (a short screen) */
static void winPageScissor(float x, float y, float w, float h) {
    portStartMenuFitScissor(&x, &y, &w, &h);
    GXSetScissor((u32)x, (u32)y, (u32)(w + 0.5f), (u32)(h + 0.5f));
}
#endif
