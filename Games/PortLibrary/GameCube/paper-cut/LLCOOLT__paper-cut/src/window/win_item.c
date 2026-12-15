// Pause menu: the item window (items, important items, mail and the Koopa book).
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
#include "pc_call.h"
#ifdef TARGET_PC
#include "port/ui_kit.h" /* the page arrows moved in off the touch controls */
#define WIN_ARROWS_X(x, top, bottom) portUiTouchColumnX(x, top, bottom)
#else
#define WIN_ARROWS_X(x, top, bottom) x
#endif
#include "win/win_main.h"
#include "win/win_party.h"
#include "driver/msgdrv.h"
#include "manager/fontmgr.h"
#include "manager/winmgr.h"
#include "mario/mario_pouch.h"
#include "system.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "data/item_data.h"
#include <dolphin/gx.h>
#include "mario/mariost.h"
#include "driver/swdrv.h"
#include "manager/filemgr.h"
#include "data/mail_data.h"
#include "mot/mot_roll.h"
#include "mot/mot_slit.h"
#include "win/win_item.h"
#include "icon_ids.h"
#include "pmario_sound.h"
#include "evt/evt_story.h"
#include <dolphin/pad.h>
#include <demo/DEMOPad.h>
#ifdef PORT_MODS
#include "port/hooks/src_window_win_item.h"
#endif
#ifdef TARGET_PC
#include "port/companion.h"
#include "port/statesync.h" /* a co-op guest playing Mario: the item used in the host's game too */
#include <stdio.h>
#include "port/gameplus.h"
#include "port/menu_tap.h"
#include "port/qol.h"
#include "port/look_hp.h"
#include "port/members.h"
#include "port/pm64.h"
#include "port/spm.h"
#include "port/superluigi.h" /* a Luigi's partner's row: his own picture (portSlFriendIconForce) */
/* The item's target list (state 300, itemUseDisp): Mario, then every partner the party holds, each its own, by
 * member (port/members.h): the TTYD partners, the Paper Mario 64 partners and the Pixls, each with its own name,
 * face and HP (port/look_hp.h). The game listed the seven TTYD places, as their TTYD partners, the HP of whoever
 * was worn there, and no one put away (playtest: "Partners from PM64 and SPM aren't able to be healed on the
 * overworld"). Its count came from the Party tab's page (w->party.count: a Paper Mario 64 or Pixl page's count
 * with one of theirs out), not the list. Up to WIN_ITEM_TARGET_ROWS rows show; the rest scroll. */
#define WIN_ITEM_TARGET_ROWS 7
/* its scroll arrows (icon middles), centred on the list clear of the names and HP: up in the gap between the first
 * partner row and the rest (the line under the partner out, which a scrolled list doesn't draw), down on the
 * window's bottom edge below the last row */
#define WIN_ITEM_TARGET_ARROW_X(e) ((f32)(e)->x + (f32)(e)->width / 2.0f)
#define WIN_ITEM_TARGET_UP_Y(e) ((f32)(e)->y - 84.0f)
#define WIN_ITEM_TARGET_DOWN_Y(e) ((f32)((e)->y - (e)->height) + 2.0f)
static int sItemTargets[PORT_MEMBER_COUNT];
static int sItemTargetN;   /* (the list's partners) */
static int sItemTargetTop; /* (the first one shown) */

static void winItemTargetsMake(void) {
    int k;
    sItemTargetN = portMemberItemTargets(sItemTargets);
    sItemTargetTop = 0;
    /* (the list, for the test pass: tests/port/testpass/item_target_members.json) */
    for (k = 0; k < sItemTargetN; k++) {
        int hp = 0, maxHp = 0;
        portMemberHp(sItemTargets[k], &hp, &maxHp);
        printf("[item] target row %d: %s (member %d, place %d), HP %d/%d\n", k + 1, portMemberName(sItemTargets[k]),
               sItemTargets[k], portMemberEngine(sItemTargets[k]), hp, maxHp);
        /* (the picture its row is drawn with, winItemTargetRowDisp: its own, never the one worn in its place) */
        {
            const int m = sItemTargets[k];
            printf("[partner icons] item target row %d: %s (member %d), picture: %s %d's own\n", k + 1, portMemberName(m),
                   m,
                   portMemberLuigi(m) > 0  ? "Luigi's partner"
                   : portMemberPixl(m) > 0 ? "Pixl"
                   : portMemberPm64(m) > 0 ? "Paper Mario 64 partner"
                                           : "partner",
                   portMemberLuigi(m) > 0  ? portMemberLuigi(m)
                   : portMemberPixl(m) > 0 ? portMemberPixl(m)
                   : portMemberPm64(m) > 0 ? portMemberPm64(m)
                                           : m);
        }
    }
    fflush(stdout);
}

static s32 winItemTargetsShown(void) {
    return sItemTargetN < WIN_ITEM_TARGET_ROWS ? sItemTargetN : WIN_ITEM_TARGET_ROWS;
}

/* the chosen one in view (t: 0 Mario, 1.. the partners) */
static void winItemTargetsFollow(s32 t) {
    if (t < 1) {
        sItemTargetTop = 0;
    } else if (t - 1 < sItemTargetTop) {
        sItemTargetTop = t - 1;
    } else if (t - 1 >= sItemTargetTop + WIN_ITEM_TARGET_ROWS) {
        sItemTargetTop = t - WIN_ITEM_TARGET_ROWS;
    }
}

/* target t's row on the window (0 Mario, 1.. the partners shown) */
static s32 winItemTargetSlot(s32 t) {
    return t < 1 ? 0 : t - sItemTargetTop;
}

/* target t's member (0 Mario, or none) */
static int winItemTargetMember(s32 t) {
    return t >= 1 && t <= sItemTargetN ? sItemTargets[t - 1] : 0;
}

/* the hand's height at row slot (the game's: Mario's two lines, then a gap) */
static f32 winItemTargetHandY(s32 slot) {
    return (130.0f - 28.0f * slot) + (slot == 0 ? 0.0f : slot == 1 ? -16.0f : -28.0f);
}
#ifdef TTYD_BACKEND_AURORA
#include "port/menu_search.h" /* Y: find an item */
#include "port/pause_forms.h"
#include "port/letters.h" /* the Mailbox SP: letters from friends first */
/* the "{Y} Find" hint's place on the page: left of the Z sort hint */
#define WIN_ITEM_FIND_X (-140.0f)
#define WIN_ITEM_FIND_Y (-82.0f)
/* Paper Cut's key on the page, "Item wheel..." (port/include/port/gametabs3.h; the plan's "meet it there": the
 * wheel is made of this tab's items): A, a click or a tap opens the wheel's Options window (port/include/port/
 * pou.h: its switch first, its options, All settings). Nothing of the page's own moves for it.
 * The game's page: in the left column under Important Things (whose button ends at y + 57; the list's window
 * starts at x - 150), like a third, smaller button. The remake's page: on the column's third plate (Base_lock: the
 * remake's mail, empty here), centred. Up from Items or down from Important Things puts the hand on it. */
#include "port/gametabs3.h"
#include "port/pou.h"
#include "port/settings.h"
#define WIN_ITEM_S3_X (-282.0f)   /* the game's page: its left */
#define WIN_ITEM_S3_TOP 40.0f     /* its top */
#define WIN_ITEM_S3_LEAST 96.0f   /* its width: its words', from this ... */
#define WIN_ITEM_S3_MOST 126.0f   /* ... to this (the list's window, less a gap) */
#define WIN_ITEM_S3_RM_H 19.0f    /* the remake's page: its height on the plate */
static s32 sItemS3Chosen; /* the hand on it (state 0), not on a category */
static s32 sItemS3PouWas; /* its Options window was up last frame: the press that closed it is not the page's */
#endif
#endif
// FAKE: win_item.c calls pouchSetHP through this prototype (the types it was compiled with) instead of the one in mario/mario_pouch.h; same registers, behaviour-identical.
typedef void (*PouchSetHPS32Fn)(s32);
// FAKE: win_item.c calls pouchSetFP through this prototype (the types it was compiled with) instead of the one in mario/mario_pouch.h; same registers, behaviour-identical.
typedef void (*PouchSetFPS32Fn)(s32);
// FAKE: win_item.c calls pouchSetAP through this prototype (the types it was compiled with) instead of the one in mario/mario_pouch.h; same registers, behaviour-identical.
typedef void (*PouchSetAPS32Fn)(s32);
// FAKE: win_item.c calls pouchGetMaxHP through this prototype (the types it was compiled with) instead of the one in mario/mario_pouch.h; same registers, behaviour-identical.
typedef s32 (*PouchGetMaxHPRetS32Fn)(void);
// FAKE: win_item.c calls pouchGetMaxFP through this prototype (the types it was compiled with) instead of the one in mario/mario_pouch.h; same registers, behaviour-identical.
typedef s32 (*PouchGetMaxFPRetS32Fn)(void);

static void itemUseDisp(WinMgrEntry* entry);
static void itemUseDisp2(WinMgrEntry* entry);
static void itemUseDisp(WinMgrEntry* entry);
static void itemUseDisp2(WinMgrEntry* entry);
static void item_disp(WindowWork* w, f32 xo, f32 yo);

/** Pages of Super Luigi volume 1 for the book reader in the item menu, ending with NULL. */
static const char* luigi_book_1[] = {
    "msg_luigi_book1_txt1",
    "msg_luigi_book1_txt2",
    "msg_luigi_book1_txt3",
    "msg_luigi_book1_txt4",
    "msg_luigi_book1_txt5",
    "msg_luigi_book1_txt6",
    "msg_luigi_book1_txt7",
    "msg_luigi_book1_txt8",
    "msg_luigi_book1_txt9",
    "msg_luigi_book1_txt10",
    "msg_luigi_book1_txt11",
    "msg_luigi_book1_txt12",
    NULL,
};

/** Pages of Super Luigi volume 2 ("Allies in Adventure"). */
static const char* luigi_book_2[] = {
    "msg_luigi_book2_txt1",
    "msg_luigi_book2_txt2",
    "msg_luigi_book2_txt3",
    "msg_luigi_book2_txt4",
    "msg_luigi_book2_txt5",
    "msg_luigi_book2_txt6",
    "msg_luigi_book2_txt7",
    "msg_luigi_book2_txt8",
    "msg_luigi_book2_txt9",
    "msg_luigi_book2_txt10",
    "msg_luigi_book2_txt11",
    "msg_luigi_book2_txt12",
    NULL,
};

/** Pages of Super Luigi volume 3 ("The Voice of a Princess"). */
static const char* luigi_book_3[] = {
    "msg_luigi_book3_txt1",
    "msg_luigi_book3_txt2",
    "msg_luigi_book3_txt3",
    "msg_luigi_book3_txt4",
    "msg_luigi_book3_txt5",
    "msg_luigi_book3_txt6",
    "msg_luigi_book3_txt7",
    "msg_luigi_book3_txt8",
    "msg_luigi_book3_txt9",
    "msg_luigi_book3_txt10",
    "msg_luigi_book3_txt11",
    "msg_luigi_book3_txt12",
    NULL,
};

/** Pages of Super Luigi volume 4 ("The Shards of Truth"). */
static const char* luigi_book_4[] = {
    "msg_luigi_book4_txt1",
    "msg_luigi_book4_txt2",
    "msg_luigi_book4_txt3",
    "msg_luigi_book4_txt4",
    "msg_luigi_book4_txt5",
    "msg_luigi_book4_txt6",
    "msg_luigi_book4_txt7",
    "msg_luigi_book4_txt8",
    "msg_luigi_book4_txt9",
    "msg_luigi_book4_txt10",
    "msg_luigi_book4_txt11",
    "msg_luigi_book4_txt12",
    NULL,
};

/** Pages of Super Luigi volume 5 ("Journey's End"). */
static const char* luigi_book_5[] = {
    "msg_luigi_book5_txt1",
    "msg_luigi_book5_txt2",
    "msg_luigi_book5_txt3",
    "msg_luigi_book5_txt4",
    "msg_luigi_book5_txt5",
    "msg_luigi_book5_txt6",
    "msg_luigi_book5_txt7",
    "msg_luigi_book5_txt8",
    "msg_luigi_book5_txt9",
    "msg_luigi_book5_txt10",
    "msg_luigi_book5_txt11",
    "msg_luigi_book5_txt12",
    NULL,
};

/**
 * The five Super Luigi books, indexed by item id minus ITEM_SUPER_LUIGI1;
 * using one in the item menu opens the book reader.
 */
const char** luigi_book_list[] = {luigi_book_1, luigi_book_2, luigi_book_3, luigi_book_4, luigi_book_5};

#if VERSION <= VERSION_DEMO_JP
/**
 * Demo: key items left out of the Important Items list (as below, plus the Strange Sack);
 * winMakeSkipList reads it.
 */
u16 menu_skip_list[] = {1, 9, 10, 11, 6, 7, 8, 5, 3, 2, 4, 0x32, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78};
#else
/**
 * Key items left out of the Important Items list because other menu screens show them: the curses, boots,
 * hammers, Magical Map and the seven Crystal Stars. winMakeSkipList reads it.
 */
u16 menu_skip_list[] = {9, 10, 11, 6, 7, 8, 5, 3, 2, 4, 0x32, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78};
#endif
#define MENU_SKIP_NUM (sizeof(menu_skip_list) / sizeof(menu_skip_list[0]))
#if VERSION <= VERSION_DEMO_JP
#define WI_MAIL_TPL "%s/window/jp/mail.tpl" // the demo keeps the menu files in window/
#else
#define WI_MAIL_TPL "%s/w/jp/mail.tpl"
#endif

/**
 * Windows opened when an item is used from the menu: the target list of Mario and his partners, and the
 * small orange "Use it on whom?" title above it.
 */
static WinMgrDesc window_desc[2] = {
    {0, 0, 8, -70, 150, 350, 264, {0xF0, 0xF0, 0xF0, 0xFF}, 0, itemUseDisp},
    {2, 0, 8, -280, 145, 200, 50, {0xFF, 0x99, 0x00, 0xFF}, 0, itemUseDisp2},
};
#if VERSION >= VERSION_US
#define WI_SLASH ((u32)gp->language != 0 ? "/" : "／")
#else
#define WI_SLASH "／"
#endif

/**
 * Builds the Important Items list: every key item in the pouch except those in menu_skip_list (the curses,
 * boots, hammers, Magical Map and Crystal Stars, which other menu screens show;
 * the demos also hide the Strange Sack).
 */
void PORT_HOOKABLE(winMakeSkipList)(WindowWork* w) {
    s32 i;
    u32 j;
    u16 id;
    w->item.skipCount = 0;
    for (i = 0; i < 0x79; i++) {
        id = pouchKeyItem(i);
        if (id) {
            for (j = 0; j < MENU_SKIP_NUM; j++) {
                if (id == menu_skip_list[j]) {
                    break;
                }
            }
            if (j >= MENU_SKIP_NUM) {
                w->item.skip[w->item.skipCount] = id;
                w->item.skipCount++;
            }
        }
    }
}

/**
 * Resets the Items window when the pause menu opens:
 * cursors, book and mail panels off screen, gives Mario the Mailbox SP if he lacks it,
 * copies the received mail list (newest first), builds the Important Items list,
 * creates the two item-use windows and starts loading mail.tpl.
 */
void PORT_HOOKABLE(winItemInit)(WindowWork* w) {
    s32 i;
    w->item.state = 0;
    w->item.mode = 0;
    w->item.cursor[0] = 0;
    w->item.page[0] = 0;
    w->item.cursor[1] = 0;
    w->item.page[1] = 0;
    w->item.bookX = w->item.bookTgtX = 320.0f;
    w->item.bookY = w->item.bookTgtY = -240.0f;
    w->item.mailX = w->item.mailTgtX = 320.0f;
    w->item.mailY = w->item.mailTgtY = -240.0f;
#ifdef TARGET_PC
    if (gPortCompanionMenu) {
        /* the second screen's menu leaves the pouch as it is: the game adds it, at the point its own Start
           menu could open (companion_pc.c) */
        const int have = pouchCheckItem(ITEM_MAILBOX_SP) != 0;
        if (!have) {
            portCompanionTap(PORT_COMPANION_TAP_ASK, PORT_COMPANION_ASK_MAILBOX, 0);
        }
        printf("[companion] menu: the Mailbox SP %s\n", have ? "in the pouch" : "asked for");
        fflush(stdout);
    } else
#endif
    if (!pouchCheckItem(ITEM_MAILBOX_SP)) {
        pouchGetItem(ITEM_MAILBOX_SP);
    }
    w->item.mailNum = pouchReceiveMailCount();
    w->item.mailSel = 0;
    w->item.mailPage = 0;
    w->item.mailScroll = w->item.mailScrollTgt = 0.0f;
    for (i = 0; i < w->item.mailNum; i++) {
        w->item.mail[i].kind = w->item.mailNum - i - 1;
        w->item.mail[i].id = pouchGetPtr()->emailIds[w->item.mailNum - i - 1];
    }
    w->item.useItem = 0;
    winMakeSkipList(w);
    w->useWin[0] = winMgrEntry(&window_desc[0]);
    w->useWin[1] = winMgrEntry(&window_desc[1]);
    winMgrSetPriority(w->useWin[0], -200);
    winMgrSetPriority(w->useWin[1], -100);
#if VERSION >= VERSION_US
    fileAsyncf(4, 0, "%s/w/%s/mail.tpl", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us");
#else
    fileAsyncf(4, 0, WI_MAIL_TPL, getMarioStDvdRoot());
#endif
}

#ifdef TTYD_BACKEND_AURORA
#include "port/remake_icons.h"
#include "port/tr.h"
/* Remake menus and windows: the Gear page in the remake's own layout (ui/menu/MainMenu_Item, read at run time:
   port/src/aurora/remake_labels_aurora.c portRemakeMenuBox, page 2) with Btn_Select_Item rows. The categories in
   their column at the left (the game's two; the remake's third place, its mail, under its lock), the list's panel,
   its rows two to a row on Lct_Item00 / 01 / 02's places (Lct_KeyItem* for the Important Things), the count and the
   sort hint on the foot bar. The game's cursor, pages and scroll stay; only the places are the remake's, and the
   hand, the pointer and the touch rows follow them. */
#define WIN_ITEM_ROW "ui/cmn/Btn_Select_Item.bfres.zst"
#define WIN_ITEM_PAGE_ROWS 5 /* (the game's page: ten items, two to a row) */

/* the list's grid for mode (the page unslid): the first row's left item's origin (its Ctrl), the step to the right
   item and the step down a row; 0 none */
static int winItemRemakeGrid(s32 mode, f32* x, f32* y, f32* dx, f32* dy) {
    f32 a0, b0, a1, b1, c0, d0, c1, d1, e0, f0, e1, f1;
    if (!portRemakeItemPageOn() || !portRemakeMenuBox(2, mode ? "Lct_KeyItem00" : "Lct_Item00", 0.0f, &a0, &b0, &a1, &b1) ||
        !portRemakeMenuBox(2, mode ? "Lct_KeyItem01" : "Lct_Item01", 0.0f, &c0, &d0, &c1, &d1) ||
        !portRemakeMenuBox(2, mode ? "Lct_KeyItem02" : "Lct_Item02", 0.0f, &e0, &f0, &e1, &f1)) {
        return 0;
    }
    *x = a0;
    *y = b0;
    *dx = c0 - a0;
    *dy = b0 - f0;
    return 1;
}

/* a row's button box (Btn_Default) for a row whose origin is (x, y) */
static int winItemRemakeButton(f32 x, f32 y, f32* x0, f32* y0, f32* x1, f32* y1) {
    return portRemakeUnitBox(WIN_ITEM_ROW, "Btn_Default", x, y, x0, y0, x1, y1);
}

/* the hand on the list's item i (on its page; the page unslid): Btn_Select_Item's Lct_C_ */
static int winItemRemakeHand(s32 mode, s32 i, f32* hx, f32* hy) {
    f32 x, y, dx, dy, x0, y0, x1, y1;
    if (!winItemRemakeGrid(mode, &x, &y, &dx, &dy)) {
        return 0;
    }
    x += (f32)(i % 10 % 2) * dx;
    y -= (f32)(i % 10 / 2) * dy;
    if (!portRemakeUnitBox(WIN_ITEM_ROW, "Lct_C_", x, y, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    *hx = x0;
    *hy = y0;
    return 1;
}

/* a category's box (0 Items, 1 Important Things: Txt_Item / Txt_KeyItem; the page unslid by px) */
static int winItemRemakeCat(s32 mode, f32 px, f32* x0, f32* y0, f32* x1, f32* y1) {
    return portRemakeMenuBox(2, mode ? "Txt_KeyItem" : "Txt_Item", px, x0, y0, x1, y1);
}

/* the hand on category mode: Lct_C_Category, moved from the Items' place (Select's) to mode's */
static int winItemRemakeCatHand(s32 mode, f32* hx, f32* hy) {
    f32 a0, b0, a1, b1, c0, d0, c1, d1, s0, t0, s1, t1;
    if (!portRemakeItemPageOn() || !portRemakeMenuBox(2, "Lct_C_Category", 0.0f, &a0, &b0, &a1, &b1) ||
        !winItemRemakeCat(0, 0.0f, &c0, &d0, &c1, &d1) || !winItemRemakeCat(mode, 0.0f, &s0, &t0, &s1, &t1)) {
        return 0;
    }
    *hx = a0;
    *hy = b0 + ((t0 + t1) - (d0 + d1)) / 2.0f;
    return 1;
}

/* the pointer on the remake's page (state 0 the categories, 10 the list); 1 when it took the mouse (the game's
   rows are not asked then) */
static int winItemRemakeMouse(WindowWork* w) {
    f32 x, y, dx, dy, x0, y0, x1, y1, c0, d0, c1, d1, e0, f0, e1, f1;
    s32 cnt;
    if (!winItemRemakeGrid(w->item.mode, &x, &y, &dx, &dy) || !winItemRemakeButton(x, y, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    if (w->item.state == 0) {
        if (winItemRemakeCat(0, 0.0f, &c0, &d0, &c1, &d1) && winItemRemakeCat(1, 0.0f, &e0, &f0, &e1, &f1)) {
            if (portWinMouse(&w->item.mode, 0, 2, c0, (d0 + d1) / 2.0f, 0.0f, (d0 + d1) / 2.0f - (f0 + f1) / 2.0f, 1,
                             c1 - c0, d1 - d0, SFX_NAME_WORD(0x20005))) {
                w->buttonTrg |= PAD_BUTTON_A;
            } else if (portRemakeMenuBox(2, w->item.mode ? "Bg_KeyItem" : "Bg_Item", 0.0f, &c0, &d0, &c1, &d1) &&
                       portWinMouseIn(c0, d0 < d1 ? d0 : d1, c1, d0 < d1 ? d1 : d0)) {
                w->buttonTrg |= PAD_BUTTON_A; /* (a click on the list: into it, as A on its button) */
            }
        }
    } else if (w->item.state == 10) {
        cnt = (w->item.mode == 0 ? pouchGetHaveItemCnt() : w->item.skipCount) - w->item.page[w->item.mode] * 10;
        if (portWinMouse(&w->item.cursor[w->item.mode], w->item.page[w->item.mode] * 10, cnt < 10 ? cnt : 10, x0,
                         (y0 + y1) / 2.0f, dx, dy, 2, x1 - x0, y1 - y0, SFX_NAME_WORD(0x20035))) {
            w->buttonTrg |= PAD_BUTTON_A;
        }
    }
    /* a click on the sort hint (the foot bar's key words): Z */
    if ((w->item.state == 0 || w->item.state == 10) &&
        portRemakeMenuBox(2, w->item.mode ? "Txt_Key_KeyItem" : "Txt_Key_Item", 0.0f, &c0, &d0, &c1, &d1) &&
        portWinClickIn(c1 - 220.0f * portRemakeMenuK(), d0 < d1 ? d0 : d1, c1, d0 < d1 ? d1 : d0)) {
        w->buttonTrg |= PAD_TRIGGER_Z;
    }
    return 1;
}

static void winItemDispRemake(WindowWork* w, s32 n) {
    static const GXColor kW = {0xFF, 0xFF, 0xFF, 0xFF};
    const f32 px = w->menu[n].x, k = portRemakeMenuK();
    const s32 mode = w->item.mode;
    const s32 cnt = mode == 0 ? pouchGetHaveItemCnt() : w->item.skipCount;
    const BOOL inPage = w->item.state != 2001 && w->item.state != 2002;
    unsigned char ink[4] = {0x00, 0x00, 0x00, 0xFF}, grey[4] = {0x80, 0x80, 0x80, 0xFF}, word[4];
    f32 gx, gy, dx, dy, x0, y0, x1, y1, a0, b0, a1, b1, top, bottom, scrollRows, shift = 0.0f;
    char buf[16];
    s32 i;

    /* in the layout's depth order: the list's panel and its rows, the panel's top shadow, the foot bar, the
       categories' column with the chosen card and the words, the lock, the sheet (its openings over them all), the
       chosen category's nob over the sheet */
    portRemakeMenuPic(2, mode ? 29 : 28, mode ? "Bg_KeyItem" : "Bg_Item", px);
    /* the rows, scrolled as the game's list (its pages 190 apart, five rows each), between the scissor's top and
       the foot bar */
    if (winItemRemakeGrid(mode, &gx, &gy, &dx, &dy) && inPage) {
        top = 240.0f;
        bottom = -240.0f;
        if (portRemakeMenuBox(2, "Lct_ScissorTop", px, &a0, &b0, &a1, &b1)) {
            top = b0;
        }
        if (portRemakeMenuBox(2, mode ? "BaseKey_KeyItem" : "BaseKey_Item", px, &a0, &b0, &a1, &b1)) {
            bottom = b0 > b1 ? b0 : b1;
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
        portRemakeUnitColour(WIN_ITEM_ROW, "Mt_Txt_", ink);
        scrollRows = w->item.scroll[mode] / 190.0f * (f32)WIN_ITEM_PAGE_ROWS;
        for (i = 0; i < cnt; i++) {
            const s32 id = mode == 0 ? pouchHaveItem(i) : w->item.skip[i];
            const BOOL off = mode == 0 && !(itemDataTable[id].usable_locations & 4);
            const BOOL chosen = w->item.state == 10 && i == w->item.cursor[mode];
            const f32 rx = px + gx + (f32)(i % 2) * dx, ry = gy - ((f32)(i / 2) - scrollRows) * dy;
            if (ry - dy > top || ry + dy < bottom) {
                continue;
            }
            if (portRemakeUnitBox(WIN_ITEM_ROW, chosen ? "Btn_Select" : "Btn_Default", rx, ry, &x0, &y0, &x1, &y1)) {
                portRemakeMenuPicture3(chosen ? (off ? 39 : 37) : (off ? 38 : 36), x0, y0, x1, y1, 0.1f);
            }
            if (portRemakeUnitBox(WIN_ITEM_ROW, "Icon", rx, ry, &x0, &y0, &x1, &y1)) {
                const f32 s = (x1 - x0) / 40.0f * (mode == 0 ? 1.0f : 0.83f);
                if (off) {
                    winIconGrayInit();
                } else {
                    winIconInit();
                }
                winIconSet(itemDataTable[id].icon_id, (Vec){(x0 + x1) / 2.0f, (y0 + y1) / 2.0f, 0.0f}, (Vec){s, s, s}, kW);
            }
            if (portRemakeUnitBox(WIN_ITEM_ROW, "Txt_", rx, ry, &x0, &y0, &x1, &y1)) {
                portRemakeMenuBoxText(x0, y0, x1, y1, -1, 42.0f, 0, off ? grey : ink, msgSearch(itemDataTable[id].name));
            }
        }
        GXSetScissor(0, 0, 0x260, 0x1E0);
    }
    portRemakeMenuPic(2, 40, mode ? "Sheet_Sdw_KeyItem" : "Sheet_Sdw_Item", px);
    /* the foot bar: the count (Items: of the bag's room) and the sort hint */
    portRemakeMenuPic(2, mode ? 35 : 34, mode ? "BaseKey_KeyItem" : "BaseKey_Item", px);
    if (mode == 0) {
        sprintf(buf, "%d", (int)cnt);
        portRemakeMenuText(2, "Txt_ItemNum_00", "Mt_Txt_ItemNum_00", px, 1, 50.0f, 1, buf);
        sprintf(buf, "/%d", pouchCheckItem(ITEM_STRANGE_SACK) ? 20 : portHeldItemBase());
        portRemakeMenuText(2, "Txt_ItemNum_01", "Mt_Txt_ItemNum_01", px, 1, 40.0f, 1, buf);
    }
    if (portRemakeMenuBox(2, mode ? "Txt_Key_KeyItem" : "Txt_Key_Item", px, &x0, &y0, &x1, &y1)) {
        const char* msg = msgSearch("msg_menu_sort_narabikae");
        f32 ww;
        word[0] = word[1] = word[2] = word[3] = 0xFF;
        portRemakeMenuColour(2, mode ? "Mt_Txt_Key_KeyItem" : "Mt_Txt_Key_Item", word);
        portRemakeMenuBoxText(x0, y0, x1, y1, 1, 34.0f, 0, word, msg);
        ww = (f32)FontGetMessageWidth(msg) * 0.8f * 34.0f * k / 24.0f;
        winIconInit();
        winIconSet(ICON_217, (Vec){x1 - ww - 16.0f, (y0 + y1) / 2.0f - 6.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, kW);
    }
    /* the categories: their column, the chosen one's card, their words, the lock on the mail's place */
    portRemakeMenuPic(2, 30, "Bg_Common", px);
    if (inPage && winItemRemakeCat(0, px, &a0, &b0, &a1, &b1) && winItemRemakeCat(mode, px, &x0, &y0, &x1, &y1)) {
        shift = ((y0 + y1) - (b0 + b1)) / 2.0f;
        if (portRemakeMenuBox(2, "Select_Film", px, &a0, &b0, &a1, &b1)) {
            portRemakeMenuPicture(31, a0, b0 + shift, a1, b1 + shift);
        }
    }
    portRemakeMenuText(2, "Txt_Item", "Mt_Txt_Item", px, 0, 44.0f, 0, portTrGame("Items"));
    portRemakeMenuText(2, "Txt_KeyItem", "Mt_Txt_KeyItem", px, 0, 44.0f, 0, portTrGame("Important Things"));
    portRemakeMenuPic(2, 33, "Base_lock", px);
    portRemakeMenuPic(2, 27, "Sheet_Item", px);
    if (inPage && portRemakeMenuBox(2, "Select_Nob", px, &a0, &b0, &a1, &b1)) {
        portRemakeMenuPicture(32, a0, b0 + shift, a1, b1 + shift);
    }
    /* the game's page arrows at the panel's right edge */
    if (portRemakeMenuBox(2, mode ? "Bg_KeyItem" : "Bg_Item", px, &x0, &y0, &x1, &y1)) {
        const f32 ax = x1 - 14.0f, hi = y0 > y1 ? y0 : y1, lo = y0 > y1 ? y1 : y0;
        if (w->item.page[mode] > 0) {
            winTexInit(*w->res->data);
            winTexSet(0x17, (Vec){ax, hi + 4.0f, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, kW);
            winIconInit();
            winIconSet(ICON_07E, (Vec){ax, hi - 12.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, kW);
        }
        if (cnt > w->item.page[mode] * 10 + 10) {
            winTexInit(*w->res->data);
            winTexSet(0x17, (Vec){ax, lo + 8.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, kW);
            winIconInit();
            winIconSet(ICON_080, (Vec){ax, lo + 24.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, kW);
        }
    }
    /* Mr. L's books over it all, as the game's */
    if (w->item.bookX < 320.0f && w->item.bookY > -240.0f) {
        winBookGX(w, 0, w->item.bookX, w->item.bookY);
    }
}

/* the "{Y} Find" hint's place (its left and top, the page unslid): on the remake's page on the foot bar, left of
   the sort hint (Txt_Key_Item / _KeyItem: its word right-aligned, the button's picture 16 left of it), in white as
   it, clear of the rows scrolling by; else the game's page's place. 1 on the remake's foot bar */
static int winItemFindPlace(s32 mode, f32* dx, f32* dy) {
    f32 x0, y0, x1, y1, ww, fw;
    *dx = WIN_ITEM_FIND_X;
    *dy = WIN_ITEM_FIND_Y;
    if (!portRemakeItemPageOn() || !portRemakeMenuBox(2, mode ? "Txt_Key_KeyItem" : "Txt_Key_Item", 0.0f, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    ww = (f32)FontGetMessageWidth(msgSearch("msg_menu_sort_narabikae")) * 0.8f * 34.0f * portRemakeMenuK() / 24.0f;
    fw = (f32)FontGetMessageWidth(portTrGame("{Y} Find")) * 0.7f;
    *dx = (x0 > x1 ? x0 : x1) - ww - 16.0f - 44.0f - fw;
    *dy = (y0 + y1) / 2.0f + 9.0f;
    return 1;
}

/* the Item wheel key's box (the page unslid: left, top, width, height) and its words; 0 while Settings shows no
 * Item wheel row (its feature hidden) */
static int winItemS3Key(f32* x, f32* top, f32* kw, f32* kh, const char** t) {
    /* (asked a few times a frame: looked up once a frame) */
    static u32 sAt = 0xFFFFFFFFu;
    static s32 sShown;
    f32 x0, y0, x1, y1;
    if (gp->retraceCount != sAt) {
        PortSettingsPlaceInfo place;
        sAt = gp->retraceCount;
        const int* wheel = portSettingsFind("item_wheel");
        /* (and the wheel itself on: off, as in Classic, the game's page as it was) */
        sShown = !(portSettingsPlace("Controls", "Item wheel", &place) && portSettingsPlaceHidden(&place)) &&
                 (wheel == NULL || *wheel != 0);
    }
    if (!sShown) {
        return 0;
    }
    *t = portTrGame("Item wheel...");
    *kw = portTab3KeyWidth(*t, WIN_ITEM_S3_LEAST, WIN_ITEM_S3_MOST);
    *kh = PORT_TAB3_KEY_H;
    *x = WIN_ITEM_S3_X;
    *top = WIN_ITEM_S3_TOP;
    if (portRemakeItemPageOn() && portRemakeMenuBox(2, "Base_lock", 0.0f, &x0, &y0, &x1, &y1)) {
        *kh = WIN_ITEM_S3_RM_H;
        *x = (x0 + x1) / 2.0f - *kw / 2.0f;
        *top = (y0 + y1) / 2.0f + *kh / 2.0f;
    }
    return 1;
}

static void winItemS3Disp(WindowWork* w, f32 xo, f32 yo) {
    f32 x, top, kw, kh;
    const char* t;
    if (w->item.state != 2001 && w->item.state != 2002 && winItemS3Key(&x, &top, &kw, &kh, &t)) {
        portTab3KeyDraw(xo, yo, x, top, kw, kh, t, sItemS3Chosen && w->item.state == 0, 0, "gear_wheel");
    }
}

/* each frame the page has the pad (the categories, state 0, or the list, 10): 1 when the key took the frame (*ret:
 * what winItemMain returns), 0: the page's own. The pointer over it chooses it (on the categories), a click or a
 * tap opens it from either; A with the hand on it opens it; the stick goes back to the categories. */
static s32 winItemS3Main(WindowWork* w, s32* ret) {
    static const char kNote[] = "The item wheel: items picked in play without this menu. {A} opens its switch and "
                                "its options.";
    f32 x, top, kw, kh, gx, gy;
    const char* t;
    s32 point;
    *ret = 0;
    if (!(w->item.state == 0 || w->item.state == 10) || !winItemS3Key(&x, &top, &kw, &kh, &t)) {
        sItemS3Chosen = 0;
        return 0;
    }
    point = portTab3KeyPoint(x, top, kw, kh);
    if (point == 0 && sItemS3Chosen && portMenuPoint(&gx, &gy) != 0) {
        sItemS3Chosen = 0; /* (the pointer went elsewhere: the categories and the list are the mouse's code's) */
    }
    if (point == 1 && w->item.state == 0 && !sItemS3Chosen) {
        sItemS3Chosen = 1;
        psndSFXOn(SFX_NAME_WORD(0x20005));
    }
    if (point == 2 || (w->item.state == 0 && sItemS3Chosen && (w->buttonTrg & PAD_BUTTON_A))) {
        const int opened = portPouOpenFor("item_wheel");
        if (w->item.state == 0) {
            sItemS3Chosen = 1;
        }
        if (opened) {
            psndSFXOn(SFX_NAME_WORD(0x20012));
        } else {
            psndSFXOn(SFX_NAME_WORD(0x20014));
        }
        printf("[s3] gear tab: item wheel options%s\n", opened ? "" : " (not opened)");
        fflush(stdout);
        return 1;
    }
    if (w->item.state == 0 && sItemS3Chosen) {
        if (w->buttonTrg & PAD_BUTTON_B) {
            psndSFXOn(SFX_NAME_WORD(0x20013));
            *ret = -1;
            return 1;
        }
        if (w->buttonTrg & PAD_BUTTON_START) {
            *ret = -2;
            return 1;
        }
        if (w->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
            sItemS3Chosen = 0;
            w->item.mode = (w->dirRep & DEMO_STICK_UP) ? 1 : 0;
            psndSFXOn(SFX_NAME_WORD(0x20005));
            w->helpTgtX = -275.0f;
            w->helpTgtY = (f32)(125 - w->item.mode * VERSION_PICK(40, 50));
            winItemRemakeCatHand(w->item.mode, &w->helpTgtX, &w->helpTgtY);
            winMsgEntry(w, 0, w->item.mode == 0 ? "msg_menu_mochi_item" : "msg_menu_mochi_daiji", 0);
            return 1;
        }
        portTab3KeyHand(x, top, kh, &w->helpTgtX, &w->helpTgtY);
        winMsgEntry(w, 0, portTab3Msg(NULL, kNote), 0);
        return 1;
    }
    /* up from Items, down from Important Things: onto the key */
    if (w->item.state == 0 &&
        (((w->dirRep & DEMO_STICK_UP) && w->item.mode == 0) || ((w->dirRep & DEMO_STICK_DOWN) && w->item.mode == 1))) {
        sItemS3Chosen = 1;
        psndSFXOn(SFX_NAME_WORD(0x20005));
        portTab3KeyHand(x, top, kh, &w->helpTgtX, &w->helpTgtY);
        winMsgEntry(w, 0, portTab3Msg(NULL, kNote), 0);
        return 1;
    }
    return 0;
}
#endif

/**
 * Run from win_root.c each time the Items window comes to the front:
 * snaps scrolls to the saved pages, hides the book and mail panels and sets the help text for the current tab.
 */
void PORT_HOOKABLE(winItemInit2)(WindowWork* w) {
    w->helpTgtX = -275.0f;
    w->helpTgtY = (f32)(125 - w->item.mode * 40);
#ifdef TTYD_BACKEND_AURORA
    winItemRemakeCatHand(w->item.mode, &w->helpTgtX, &w->helpTgtY);
    sItemS3Chosen = 0;
    sItemS3PouWas = 0;
#endif
    w->item.scroll[0] = w->item.scrollTgt[0] = 190.0f * (f32)w->item.page[0];
    w->item.scroll[1] = w->item.scrollTgt[1] = 190.0f * (f32)w->item.page[1];
    w->item.bookX = w->item.bookTgtX = 320.0f;
    w->item.bookY = w->item.bookTgtY = -240.0f;
    w->item.mailX = w->item.mailTgtX = 320.0f;
    w->item.mailY = w->item.mailTgtY = -240.0f;
    w->item.mailScroll = w->item.mailScrollTgt = (f32)(w->item.mailSel * 200);
    winMsgEntry(w, 0, w->item.mode == 0 ? "msg_menu_mochi_item" : "msg_menu_mochi_daiji", 0);
    w->item.useItem = 0;
}

/** Frees the two item-use windows created by winItemInit. */
void PORT_HOOKABLE(winItemExit)(WindowWork* w) {
    winMgrDelete(w->useWin[0]);
    winMgrDelete(w->useWin[1]);
}

/**
 * Items window input.
 * State 0 picks the Items / Important Items tab; 10 moves through the two-column list;
 * 100 pages through one of Luigi's books; 200-202 pick and read mail (Mailbox SP);
 * 300 picks who gets a field-usable item and 301 blinks while it is applied in the menu;
 * 1000 is the Z sort menu.
 * Returns -1 on B, -2 to close the menu (also to use an item or read the Ragged Diary in the field), else 0.
 * Luigi's books are the Super Luigi key items.
 */
s32 PORT_HOOKABLE(winItemMain)(WindowWork* w) {
    s32 cnt;
    s32 col;
    f32 width;

    f32 scroll;
    s32 mode;
    s32 pages;
    s32 id;
    ItemData* item;
    s32 c;
    s32 old;
    s32 ok;
    s32 gray;
    const char** book;
    WinMgrEntry* entry;
    MarioWork* mp;
    MailData* mail;
    WindowPartyDt* list[10];
    s32 party;
    s32 n;
    s32 i;
    f32 yoff;
    s32 k;

#ifdef TTYD_BACKEND_AURORA
    /* the item wheel's Options window (port/include/port/pou.h), opened from the page's Item wheel key: it has the
       pad while it is up, and the press that closes it is its own (never the page's B, which would leave the tab) */
    if (portPouShowing()) {
        sItemS3PouWas = 1;
        return 0;
    }
    if (sItemS3PouWas) {
        sItemS3PouWas = 0;
        return 0;
    }
    /* find an item (port/include/port/menu_search.h): Y, or a tap on its hint; back on the list at the match */
    if (w->item.state == 2001) {
        portPausePageMain(w);
        if (portPausePage() == NULL) {
            const s32 at = portMenuSearchTake();
            const s32 n = w->item.mode == 0 ? pouchGetHaveItemCnt() : w->item.skipCount;
            w->item.state = 0;
            if (at >= 0 && at < n) {
                w->item.cursor[w->item.mode] = at;
                w->item.page[w->item.mode] = at / 10;
                w->item.state = 10;
            } else {
                winMsgEntry(w, 0, w->item.mode == 0 ? "msg_menu_mochi_item" : "msg_menu_mochi_daiji", 0);
            }
        }
        return 0;
    }
    /* letters from friends (port/letters.h), opened at the Mailbox SP: back on the list, or on to the game's mail */
    if (w->item.state == 2002) {
        portPausePageMain(w);
        if (portPausePage() == NULL) {
            w->item.state = 10;
            if (portLettersPageToMail() && pouchReceiveMailCount()) {
                w->item.state = 200;
                w->item.mailTgtX = -144.0f;
                w->item.mailTgtY = 180.0f;
            }
        }
        return 0;
    }
    {
        f32 fx, fy;
        winItemFindPlace(w->item.mode, &fx, &fy);
        if ((w->item.state == 0 || w->item.state == 10) &&
            (w->item.mode == 0 ? pouchGetHaveItemCnt() : w->item.skipCount) > 0 && portLabOn("menu_search") &&
            ((w->buttonTrg & PAD_BUTTON_Y) || portMenuSearchHintTapped(fx, fy))) {
            psndSFXOn(SFX_NAME_WORD(0x20012));
            portMenuSearchKeys(w->item.skip, w->item.skipCount);
            portPauseOpenPage(&gPortMenuSearch, w->item.mode == 0 ? PORT_SEARCH_ITEMS : PORT_SEARCH_KEY_ITEMS);
            w->item.state = 2001;
            return 0;
        }
    }
    {
        /* Paper Cut's Item wheel key (winItemS3Main): the hand on it, or a click or tap on it */
        s32 keyRet;
        if (winItemS3Main(w, &keyRet)) {
            return keyRet;
        }
    }
#endif
#ifdef TARGET_PC
    /* the mouse on the item's target list (state 300): a row points (the hand to it), a click uses the item on it;
       a click on a scroll arrow moves one up or down (it scrolls) */
    if (w->item.state == 300 && !w->item.blink) {
        s32 slot = winItemTargetSlot(w->item.useTarget);
        const s32 was = slot, shown = winItemTargetsShown();
        s32 click = portWinMouse(&slot, 0, 1, -80.0f, winItemTargetHandY(0), 0.0f, 0.0f, 1, 360.0f, 40.0f,
                                 SFX_NAME_WORD(0x20005));
        if (shown >= 1) {
            click |= portWinMouse(&slot, 1, 1, -80.0f, winItemTargetHandY(1), 0.0f, 0.0f, 1, 360.0f, 28.0f,
                                  SFX_NAME_WORD(0x20005));
        }
        if (shown >= 2) {
            click |= portWinMouse(&slot, 2, shown - 1, -80.0f, winItemTargetHandY(2), 0.0f, 28.0f, 1, 360.0f, 28.0f,
                                  SFX_NAME_WORD(0x20005));
        }
        if (slot != was) {
            w->item.useTarget = slot < 1 ? 0 : sItemTargetTop + slot;
        }
        if (click) {
            w->buttonTrg |= PAD_BUTTON_A;
        } else if (sItemTargetN > WIN_ITEM_TARGET_ROWS) {
            WinMgrEntry* e = winMgrGetPtr(w->useWin[0]);
            const f32 ax = WIN_ITEM_TARGET_ARROW_X(e) - 24.0f; /* (the arrows' places: itemUseDisp) */
            if (sItemTargetTop > 0 && portWinClickIn(ax, WIN_ITEM_TARGET_UP_Y(e) - 6.0f, ax + 48.0f, WIN_ITEM_TARGET_UP_Y(e) + 6.0f)) {
                w->dirRep |= DEMO_STICK_UP;
                if (w->item.useTarget > 1) {
                    w->item.useTarget = sItemTargetTop + 1; /* (one up from the top row shown: it scrolls) */
                }
            } else if (sItemTargetTop + WIN_ITEM_TARGET_ROWS < sItemTargetN &&
                       portWinClickIn(ax, WIN_ITEM_TARGET_DOWN_Y(e) - 12.0f, ax + 48.0f, WIN_ITEM_TARGET_DOWN_Y(e) + 6.0f)) {
                w->dirRep |= DEMO_STICK_DOWN;
                if (w->item.useTarget < sItemTargetTop + WIN_ITEM_TARGET_ROWS) {
                    w->item.useTarget = sItemTargetTop + WIN_ITEM_TARGET_ROWS; /* (one past the last shown) */
                }
            }
        }
    }
    /* the mouse (portWinMouse): the two lists' buttons, then the page's items, two to a row */
#ifdef TTYD_BACKEND_AURORA
    if (winItemRemakeMouse(w)) {
        /* (the remake's page: its places, winItemRemakeMouse) */
    } else
#endif
    if (w->item.state == 0) {
        if (portWinMouse(&w->item.mode, 0, 2, -275.0f, 125.0f, 0.0f, VERSION_PICK(40, 50), 1, 160.0f, 36.0f, SFX_NAME_WORD(0x20005))) {
            w->buttonTrg |= PAD_BUTTON_A;
        } else if (portWinMouseIn(-130.0f, 110.0f - 4 * 38.0f - 19.0f, 244.0f, 110.0f + 19.0f)) {
            w->buttonTrg |= PAD_BUTTON_A; /* (a click on the list: into it, as A on its button) */
        }
    } else if (w->item.state == 10) {
        cnt = (w->item.mode == 0 ? pouchGetHaveItemCnt() : w->item.skipCount) - w->item.page[w->item.mode] * 10;
        if (portWinMouse(&w->item.cursor[w->item.mode], w->item.page[w->item.mode] * 10, cnt < 10 ? cnt : 10, -155.0f, 110.0f, 204.0f, 38.0f, 2, 195.0f, 38.0f, SFX_NAME_WORD(0x20035))) {
            w->buttonTrg |= PAD_BUTTON_A;
        }
    }
    /* a click on the "{Z} Sort" hint: Z */
#ifdef TTYD_BACKEND_AURORA
    if (!portRemakeItemPageOn())
#endif
    if ((w->item.state == 0 || w->item.state == 10) && portWinClickIn(70.0f, -112.0f, 236.0f, -74.0f)) {
        w->buttonTrg |= PAD_TRIGGER_Z;
    }
#endif
    switch (w->item.state) {
        case 0:
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                return -1;
            }
            if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            if (w->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
                w->item.mode = 1 - w->item.mode;
                psndSFXOn(SFX_NAME_WORD(0x20005));
            } else if (w->buttonTrg & PAD_BUTTON_A) {
                if (w->item.mode == 0 && pouchGetHaveItemCnt() == 0) {
                    break;
                }
                if (w->item.mode == 1 && w->item.skipCount == 0) {
                    break;
                }
                w->item.state = 10;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                break;
            } else if (w->buttonTrg & PAD_TRIGGER_Z) {
                winSortEntry(w, w->item.mode != 0, -310.0f, 150.0f);
                w->savedState = w->item.state;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->item.state = 1000;
            }
            w->helpTgtX = -275.0f;
            w->helpTgtY = (f32)(125 - w->item.mode * VERSION_PICK(40, 50));
#ifdef TTYD_BACKEND_AURORA
            winItemRemakeCatHand(w->item.mode, &w->helpTgtX, &w->helpTgtY);
#endif
            winMsgEntry(w, 0, w->item.mode == 0 ? "msg_menu_mochi_item" : "msg_menu_mochi_daiji", 0);
            break;
        case 10:
            if (w->item.mode == 0) {
                cnt = pouchGetHaveItemCnt();
            } else {
                cnt = w->item.skipCount;
            }
            mode = w->item.mode;
            pages = (cnt + 9) / 10;
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                w->item.state = 0;
            }
            if (w->buttonTrg & PAD_BUTTON_A) {
                if (w->item.mode == 0) {
                    id = pouchHaveItem(w->item.cursor[mode]);
                    if (itemDataTable[id].usable_locations & 4) {
                        w->item.useItem = id;
                        w->item.useIdx = w->item.cursor[mode];
                        w->item.state = 300;
                        w->item.useTarget = 0;
                        w->item.blink = 0;
                        psndSFXOn(SFX_NAME_WORD(0x20012));
                        entry = winMgrGetPtr(w->useWin[0]);
#ifdef TARGET_PC
                        winItemTargetsMake(); /* (every partner, each its own: above) */
                        winMgrSetSize(w->useWin[0], entry->x, entry->y, entry->width, winItemTargetsShown() * 28 + 68);
#else
                        winMgrSetSize(w->useWin[0], entry->x, entry->y, entry->width, w->party.count * 28 + 68);
#endif
                        winMgrOpen(w->useWin[0]);
                        winMgrOpen(w->useWin[1]);
                    }
                } else {
                    c = w->item.skip[w->item.cursor[mode]];
                    if ((u32)(c - ITEM_SUPER_LUIGI1) <= 3 || c == ITEM_SUPER_LUIGI5) {
                        w->item.state = 100;
                        w->item.bookTgtX = -170.0f;
                        w->item.bookTgtY = 160.0f;
#if VERSION >= VERSION_JP
                        w->flags |= WIN_FLAG_BOOK_OPEN;
#endif
                        book = luigi_book_list[c - ITEM_SUPER_LUIGI1];
                        w->item.bookIdx = c - ITEM_SUPER_LUIGI1;
                        w->item.bookPage = 0;
                        for (w->item.bookPages = 0; book[w->item.bookPages] != NULL; w->item.bookPages++) {
                        }
                        w->item.bookPages = (w->item.bookPages + 1) / 2;
                        psndSFXOn(SFX_NAME_WORD(0x20012));
#ifdef TTYD_BACKEND_AURORA
                    } else if (c == ITEM_MAILBOX_SP && portLettersAtMailbox()) {
                        /* letters from friends kept: their page (its last row the game's mail) */
                        psndSFXOn(SFX_NAME_WORD(0x20012));
                        portPauseOpenPage(&gPortLettersPage, 0);
                        w->item.state = 2002;
#endif
                    } else if (c == ITEM_MAILBOX_SP && pouchReceiveMailCount()) {
                        w->item.state = 200;
                        w->item.mailTgtX = -144.0f;
                        w->item.mailTgtY = 180.0f;
                        psndSFXOn(SFX_NAME_WORD(0x20012));
                    } else if (c == ITEM_RAGGED_DIARY) {
                        w->item.useItem = c;
                        psndSFXOn(SFX_NAME_WORD(0x20012));
                        return -2;
                    }
                }
            } else if (w->buttonRep & PAD_TRIGGER_L) {
                w->item.page[mode]--;
                if (w->item.page[mode] < 0) {
                    w->item.page[mode] = 0;
                }
                w->item.cursor[mode] = w->item.page[mode] * 10;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonRep & PAD_TRIGGER_R) {
                w->item.page[mode]++;
                if (w->item.page[mode] >= pages) {
                    w->item.page[mode] = pages - 1;
                }
                w->item.cursor[mode] = w->item.page[mode] * 10;
                psndSFXOn(SFX_NAME_WORD(0x20035));
#ifdef TARGET_PC
            } else if (portListPageRows() &&
                       (((w->dirRep & DEMO_STICK_LEFT) && !(w->item.cursor[mode] % 2) && w->item.page[mode] > 0) ||
                        ((w->dirRep & DEMO_STICK_RIGHT) && (w->item.cursor[mode] % 2) && w->item.page[mode] < pages - 1))) {
                /* Left past the left column, Right past the right one: the page before or after (qol.h) */
                c = w->item.cursor[mode] % 10;
                if (w->dirRep & DEMO_STICK_LEFT) {
                    w->item.page[mode]--;
                    c++;
                } else {
                    w->item.page[mode]++;
                    c--;
                }
                n = w->item.page[mode] * 10 + c;
                w->item.cursor[mode] = n < cnt ? n : cnt - 1;
                psndSFXOn(SFX_NAME_WORD(0x20035));
#endif
            } else if (w->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
                if (w->item.cursor[mode] % 2) {
                    if ((n = w->item.cursor[mode] - 1) >= 0 && n < cnt) {
                        w->item.cursor[mode]--;
                    }
                } else {
                    if ((n = w->item.cursor[mode] + 1) >= 0 && n < cnt) {
                        w->item.cursor[mode]++;
                    }
                }
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_UP) {
                c = w->item.cursor[mode];
                if ((n = c - 2) >= 0 && n < cnt) {
                    w->item.cursor[mode] = c - 2;
                }
                w->item.page[mode] = w->item.cursor[mode] / 10;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_DOWN) {
                c = w->item.cursor[mode];
                if ((n = c + 2) >= 0 && n < cnt) {
                    w->item.cursor[mode] = c + 2;
                } else if (c + (c & 1) < cnt) {
                    w->item.cursor[mode] = cnt - 1;
                }
                w->item.page[mode] = w->item.cursor[mode] / 10;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonTrg & PAD_TRIGGER_Z) {
                winSortEntry(w, w->item.mode != 0, -310.0f, 150.0f);
                w->savedState = w->item.state;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->item.state = 1000;
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            w->helpTgtX = (f32)(w->item.cursor[mode] % 10 % 2 * 204 - 155);
            w->helpTgtY = (f32)(110 - w->item.cursor[mode] % 10 / 2 * 38);
#ifdef TTYD_BACKEND_AURORA
            winItemRemakeHand(mode, w->item.cursor[mode], &w->helpTgtX, &w->helpTgtY);
#endif
            if (w->item.mode == 0) {
                id = pouchHaveItem(w->item.cursor[mode]);
            } else {
                id = w->item.skip[w->item.cursor[mode]];
            }
            winMsgEntry(w, id, itemDataTable[id].description, 0);
            break;
        case 100:
            if (w->buttonTrg & PAD_BUTTON_A) {
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->item.bookPage++;
                if (w->item.bookPage >= w->item.bookPages) {
                    w->item.bookPage = w->item.bookPages - 1;
                    w->item.state = 10;
                    w->item.bookTgtX = 320.0f;
                    w->item.bookTgtY = -240.0f;
#if VERSION >= VERSION_JP
                    w->flags &= ~WIN_FLAG_BOOK_OPEN;
                    w->helpX = w->helpTgtX;
                    w->helpY = w->helpTgtY;
#endif
                }
            } else if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                w->item.bookPage--;
                if (w->item.bookPage < 0) {
                    w->item.bookPage = 0;
                    w->item.state = 10;
                    w->item.bookTgtX = 320.0f;
                    w->item.bookTgtY = -240.0f;
#if VERSION >= VERSION_JP
                    w->flags &= ~WIN_FLAG_BOOK_OPEN;
                    w->helpX = w->helpTgtX;
                    w->helpY = w->helpTgtY;
#endif
                }
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                w->item.bookTgtX = 320.0f;
                w->item.bookTgtY = -240.0f;
#if VERSION >= VERSION_JP
                w->flags &= ~WIN_FLAG_BOOK_OPEN;
                w->helpX = w->helpTgtX;
                w->helpY = w->helpTgtY;
#endif
                return -2;
            }
            w->helpTgtX = -170.0f;
            w->helpTgtY = 150.0f;
            break;
        case 200:
            if (w->buttonTrg & PAD_BUTTON_A) {
#ifdef TARGET_PC
                /* the second screen's menu reads it; the game marks it read, at the point its own Start menu
                   could open (companion_pc.c) */
                if (gPortCompanionMenu) {
                    if ((s32)pouchCheckMail(w->item.mail[w->item.mailSel].id) == 1 || !swGet(GSWF_MAIL_OPENED_ONCE)) {
                        portCompanionTap(PORT_COMPANION_TAP_MAIL, w->item.mail[w->item.mailSel].id, 0);
                    }
                } else
#endif
                {
                    if ((s32)pouchCheckMail(w->item.mail[w->item.mailSel].id) == 1) {
                        pouchOpenMail(w->item.mail[w->item.mailSel].id);
                    }
                    swSet(GSWF_MAIL_OPENED_ONCE);
                }
                psndSFXOn(SFX_NAME_WORD(0x20036));
                w->item.state = 201;
                mail = mailGetPtr(w->item.mail[w->item.mailSel].id);
                FontGetMessageWidthLine(msgSearch(mail->body), &w->item.mailLines);
                w->item.mailLines++;
#if VERSION <= VERSION_DEMO_JP
                w->item.mailLines += 7;
                w->item.mailLine = 0;
                if (mail->flags & MAIL_FLAG_PICTURE) {
                    w->item.mailLines += 7;
                }
#else
                w->item.mailLine = 0;
                if (mail->flags & MAIL_FLAG_PICTURE) {
                    w->item.mailLines += 10;
                }
#endif
            } else if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                w->item.state = 10;
                w->item.mailTgtX = 320.0f;
                w->item.mailTgtY = -240.0f;
            } else if (w->dirRep & DEMO_STICK_UP) {
                old = w->item.mailSel;
                w->item.mailSel--;
                if (w->item.mailSel < 0) {
                    w->item.mailSel = 0;
                }
                w->item.mailPage = w->item.mailSel / 5;
                w->item.mailLine = 0;
                if (old != w->item.mailSel) {
                    psndSFXOn(SFX_NAME_WORD(0x20036));
                }
            } else if (w->dirRep & DEMO_STICK_DOWN) {
                old = w->item.mailSel;
                w->item.mailSel++;
                if (w->item.mailSel >= w->item.mailNum) {
                    w->item.mailSel = w->item.mailNum - 1;
                }
                w->item.mailPage = w->item.mailSel / 5;
                w->item.mailLine = 0;
                if (old != w->item.mailSel) {
                    psndSFXOn(SFX_NAME_WORD(0x20036));
                }
            } else if (w->buttonRep & PAD_TRIGGER_L) {
                old = w->item.mailPage;
                w->item.mailPage--;
                if (w->item.mailPage < 0) {
                    w->item.mailPage = 0;
                }
                w->item.mailSel = w->item.mailPage * 5;
                if (old != w->item.mailPage) {
                    psndSFXOn(SFX_NAME_WORD(0x20036));
                }
            } else if (w->buttonRep & PAD_TRIGGER_R) {
                pages = (w->item.mailNum + 4) / 5;
                old = w->item.mailPage;
                w->item.mailPage++;
                if (w->item.mailPage >= pages) {
                    w->item.mailPage = pages - 1;
                }
                w->item.mailSel = w->item.mailPage * 5;
                if (old != w->item.mailPage) {
                    psndSFXOn(SFX_NAME_WORD(0x20036));
                }
            } else if (w->buttonTrg & PAD_TRIGGER_Z) {
                winSortEntry(w, 7, w->item.mailTgtX, w->item.mailTgtY - 60.0f);
                w->savedState = w->item.state;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->item.state = 1000;
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                w->item.mailTgtX = 320.0f;
                w->item.mailTgtY = -240.0f;
                return -2;
            }
            w->helpTgtX = -96.0f;
            w->helpTgtY = 120.0f - (f32)(w->item.mailSel % 5 * 40);
            break;
        case 201:
            mail = mailGetPtr(w->item.mail[w->item.mailSel].id);
            if (mail->flags & MAIL_FLAG_PICTURE) {
#if VERSION >= VERSION_US
                w->mailRes = fileAsyncf(4, 0, "%s/w/%s/mail.tpl", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us");
#else
                w->mailRes = fileAsyncf(4, 0, WI_MAIL_TPL, getMarioStDvdRoot());
#endif
                if (w->mailRes) {
#if VERSION >= VERSION_US
                    w->mailRes = fileAllocf(4, "%s/w/%s/mail.tpl", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us");
#else
                    w->mailRes = fileAllocf(4, WI_MAIL_TPL, getMarioStDvdRoot());
#endif
                    w->item.state++;
                }
            } else {
                w->mailRes = NULL;
                w->item.state++;
            }
            break;
        case 202:
            if (w->item.mailLines > 8) {
                if (keyGetDirRep(0) & DEMO_SUBSTICK_UP) {
                    if (w->item.mailLine > 0) {
                        w->item.mailLine--;
                    }
                } else if (keyGetDirRep(0) & DEMO_SUBSTICK_DOWN) {
#if VERSION <= VERSION_DEMO_JP
                    if (w->item.mailLine + 8 < w->item.mailLines) {
#else
                    if (w->item.mailLine + 6 < w->item.mailLines) {
#endif
                        w->item.mailLine++;
                    }
                }
            }
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20036));
                if (w->mailRes) {
                    fileFree(w->mailRes);
                }
                w->item.state = 200;
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                if (w->mailRes) {
                    fileFree(w->mailRes);
                }
                w->item.mailTgtX = 320.0f;
                w->item.mailTgtY = -240.0f;
                return -2;
            }
            w->helpTgtX = -96.0f;
            w->helpTgtY = 120.0f;
            break;
        case 300:
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                w->item.state = 10;
                w->item.useItem = 0;
                winMgrClose(w->useWin[0]);
                winMgrClose(w->useWin[1]);
            } else if (w->buttonTrg & PAD_BUTTON_A) {
                mp = marioGetPtr();
#if VERSION <= VERSION_DEMO_JP
                psndSFXOn(SFX_NAME_WORD(0x20012));
                if (mp->currMotionId != MARIO_MOTION_SHIP && mp->currMotionId != MARIO_MOTION_PLANE &&
                    ((w->item.useTarget < 2 && !marioBgmodeChk()) || (w->item.useTarget < 1 && marioBgmodeChk()))) {
                    winMgrClose(w->useWin[0]);
                    winMgrClose(w->useWin[1]);
                    return -2;
                }
#else
                ok = 0;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                if (mp->currMotionId == MARIO_MOTION_SHIP || mp->currMotionId == MARIO_MOTION_PLANE) {
                    ok = 1;
                }
                if (marioRollCancelDisable() || U_marioSlitContinueChk()) {
                    ok = 1;
                }
                if (w->item.useTarget > 0 && marioBgmodeChk()) {
                    ok = 1;
                }
                if (w->item.useTarget > 1 && !marioBgmodeChk()) {
                    ok = 1;
                }
#ifdef TARGET_PC
                /* no partner out: the first row is a partner who isn't, used here as the others are (the scene's
                   item use is the partner out's) */
                if (w->item.useTarget == 1 && !marioBgmodeChk() && (marioGetParty() < 1 || marioGetParty() > 7)) {
                    ok = 1;
                }
                /* the second screen's menu: any target as the menu closes (the game uses it, as a tap) */
                if (gPortCompanionMenu) {
                    ok = 0;
                }
#endif
                if (!ok) {
                    winMgrClose(w->useWin[0]);
                    winMgrClose(w->useWin[1]);
                    return -2;
                }
#endif
#ifdef TARGET_PC
                /* every partner, each its own (sItemTargets, above): the item on that one's own HP */
                if (w->item.useTarget < 1) {
                    party = 0;
                    pouchSetHP(pouchGetHP() + itemDataTable[w->item.useItem].hp_restored);
                } else {
                    const int m = winItemTargetMember(w->item.useTarget);
                    int hp = 0, maxHp = 0;
                    party = m;
                    portMemberAddHp(m, itemDataTable[w->item.useItem].hp_restored);
                    portHealOtherMembers(m, itemDataTable[w->item.useItem].hp_restored); // Enhancements
                    portMemberHp(m, &hp, &maxHp);
                    /* (the target picked, for the test pass: tests/port/testpass/item_target_out_of_order.json,
                       item_target_members.json) */
                    printf("[item] field item %d on row %d: partner %d, HP %d/%d\n", (int)w->item.useItem,
                           (int)w->item.useTarget, m, hp, maxHp);
                    printf("[item] field item %d on %s (member %d, place %d): HP %d/%d\n", (int)w->item.useItem,
                           portMemberName(m), m, portMemberEngine(m), hp, maxHp);
                    fflush(stdout);
                }
                pouchSetFP(pouchGetFP() + itemDataTable[w->item.useItem].fp_restored);
                pouchSetAP(pouchGetAP() + itemDataTable[w->item.useItem].sp_restored);
#else
                party = !marioBgmodeChk() ? marioGetParty() : marioGetPtr()->prevPartyMemberId[0];
                k = 0;
                for (i = 0; i < 7; i++) {
                    if (party == winPartyDt[i].partyId) {
                        list[k++] = &winPartyDt[i];
                    }
                }
                for (i = 0; i < 7; i++) {
#if VERSION >= VERSION_DEMO_EU || defined(TARGET_PC) /* PC: joined, not away, any version: out-of-order partners */
                    // PAL lists only the other partners that have joined (flag 1) and are not away (flag 2)
                    if (party != winPartyDt[i].partyId && (pouchGetPtr()->partyData[winPartyDt[i].partyId].flags & POUCH_PARTY_FLAG_JOINED) &&
                        !(pouchGetPtr()->partyData[winPartyDt[i].partyId].flags & POUCH_PARTY_FLAG_AWAY)) {
#else
                    if (party != winPartyDt[i].partyId) {
#endif
                        list[k++] = &winPartyDt[i];
                    }
                }
                if (w->item.useTarget < 1) {
                    PCCALL(((PouchSetHPS32Fn)pouchSetHP)(pouchGetHP() + itemDataTable[w->item.useItem].hp_restored), pouchSetHP(pouchGetHP() + itemDataTable[w->item.useItem].hp_restored));
#if VERSION >= VERSION_JP
                    PCCALL(((PouchSetFPS32Fn)pouchSetFP)(pouchGetFP() + itemDataTable[w->item.useItem].fp_restored), pouchSetFP(pouchGetFP() + itemDataTable[w->item.useItem].fp_restored));
                    PCCALL(((PouchSetAPS32Fn)pouchSetAP)(pouchGetAP() + itemDataTable[w->item.useItem].sp_restored), pouchSetAP(pouchGetAP() + itemDataTable[w->item.useItem].sp_restored));
#endif
                } else {
                    party = list[w->item.useTarget - 1]->partyId;
                    pouchSetPartyHP(party, pouchGetPartyHP(party) + itemDataTable[w->item.useItem].hp_restored);
#if VERSION >= VERSION_JP
                    PCCALL(((PouchSetFPS32Fn)pouchSetFP)(pouchGetFP() + itemDataTable[w->item.useItem].fp_restored), pouchSetFP(pouchGetFP() + itemDataTable[w->item.useItem].fp_restored));
                    PCCALL(((PouchSetAPS32Fn)pouchSetAP)(pouchGetAP() + itemDataTable[w->item.useItem].sp_restored), pouchSetAP(pouchGetAP() + itemDataTable[w->item.useItem].sp_restored));
#endif
                }
#endif
#ifdef TARGET_PC
                /* a co-op guest playing Mario: the same HP, FP and SP in the host's game, the shared one, and the item
                   gone from its pouch (I_ITEM_USE, as win_main.c's item use); the target by member (0 Mario) */
                portStateSyncCoopItemUsed(w->item.useItem, w->item.useTarget < 1 ? 0 : party);
#endif
                w->item.blink = 0;
                w->item.state = 301;
                break;
            } else if (w->dirRep & DEMO_STICK_UP) {
                old = w->item.useTarget;
                w->item.useTarget--;
                if (w->item.useTarget < 0) {
#ifdef TARGET_PC
                    w->item.useTarget = sItemTargetN;
#else
                    w->item.useTarget = w->party.count;
#endif
                }
                if (old != w->item.useTarget) {
                    psndSFXOn(SFX_NAME_WORD(0x20005));
                }
            } else if (w->dirRep & DEMO_STICK_DOWN) {
                old = w->item.useTarget;
                w->item.useTarget++;
#ifdef TARGET_PC
                if (w->item.useTarget >= sItemTargetN + 1) {
#else
                if (w->item.useTarget >= w->party.count + 1) {
#endif
                    w->item.useTarget = 0;
                }
                if (old != w->item.useTarget) {
                    psndSFXOn(SFX_NAME_WORD(0x20005));
                }
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                w->item.useItem = 0;
                winMgrClose(w->useWin[0]);
                winMgrClose(w->useWin[1]);
                return -2;
            }
            w->helpTgtX = -80.0f;
#ifdef TARGET_PC
            /* (the list scrolled to the one chosen; the hand on its row) */
            winItemTargetsFollow(w->item.useTarget);
            w->helpTgtY = winItemTargetHandY(winItemTargetSlot(w->item.useTarget));
            break;
#endif
            old = w->item.useTarget;
            if (old == 0) {
                yoff = 0.0f;
            } else if (old == 1) {
                yoff = -16.0f;
            } else {
                yoff = -28.0f;
            }
            w->helpTgtY = (130.0f - 28.0f * old) + yoff;
            break;
        case 301:
            w->item.blink++;
            if (w->item.blink > gp->framerate * 2) {
                w->item.blink = 0;
                pouchRemoveItemIndex(w->item.useItem, w->item.useIdx);
                w->item.state = 10;
                w->item.useItem = 0;
                if (pouchGetHaveItemCnt() == 0) {
                    w->item.state = 0;
                } else if (w->item.cursor[0] >= pouchGetHaveItemCnt()) {
                    w->item.cursor[0] = pouchGetHaveItemCnt() - 1;
                }
                winMgrClose(w->useWin[0]);
                winMgrClose(w->useWin[1]);
            }
            break;
        case 1000:
            if (!winSortWait(w)) {
                w->item.state = w->savedState;
            }
            if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            break;
    }
    return 0;
}

/** Every frame: eases the list scrolls toward their pages, and the book and mail panels toward their targets. */
void PORT_HOOKABLE(winItemMain2)(WindowWork* w) {
    w->item.scrollTgt[0] = 190.0f * (f32)w->item.page[0];
    w->item.scroll[0] += (w->item.scrollTgt[0] - w->item.scroll[0]) / 4.0f;
    w->item.scrollTgt[1] = 190.0f * (f32)w->item.page[1];
    w->item.scroll[1] += (w->item.scrollTgt[1] - w->item.scroll[1]) / 4.0f;
    w->item.bookX += (w->item.bookTgtX - w->item.bookX) / 6.0f;
    w->item.bookY += (w->item.bookTgtY - w->item.bookY) / 6.0f;
    w->item.mailX += (w->item.mailTgtX - w->item.mailX) / 6.0f;
    w->item.mailY += (w->item.mailTgtY - w->item.mailY) / 6.0f;
    w->item.mailScrollTgt = (f32)(w->item.mailPage * 200);
    w->item.mailScroll += (w->item.mailScrollTgt - w->item.mailScroll) / 4.0f;
}

/** Draws the Items window (menu slot n): background, the two tab labels, then the item list via item_disp. */
void PORT_HOOKABLE(winItemDisp)(s32 camId, void* param, s32 n) {
    GXColor white = {255, 255, 255, 255};
    f32 c;
    f32 b;
    f32 a;
    f32 x;
    f32 y;
    s32 off;
    WindowWork* w = param;
    s32 i;

    x = w->menu[n].x;
    y = w->menu[n].y;

#ifdef TTYD_BACKEND_AURORA
    if (portRemakeItemPageOn()) {
        /* remake menus: the remake's Gear page (winItemDispRemake), then Paper Cut's Y hint and pages over it */
        f32 fx, fy;
        winItemDispRemake(w, n);
        if ((w->item.mode == 0 ? pouchGetHaveItemCnt() : w->item.skipCount) > 0) {
            if (winItemFindPlace(w->item.mode, &fx, &fy)) {
                portMenuSearchHintLight(x, y, fx, fy); /* (white on the foot bar, as the sort hint) */
            } else {
                portMenuSearchHint(x, y, fx, fy);
            }
        }
        winItemS3Disp(w, x, 0.0f); /* (Paper Cut's Item wheel key, on the column's third plate) */
        if (w->item.state == 2001 || w->item.state == 2002) {
            portPausePageDisp(w, x, y);
        }
        return;
    }
#endif
    winBgGX(w, 2, x, y);
    winKirinukiGX(w, 0, x - 150.0f, 20.0f + (120.0f + y), 415.0f, 210.0f);
    a = 105.0f + y;
    c = (x - 215.0f) - 4.0f;
    b = 4.0f + a;
#ifdef TTYD_BACKEND_AURORA
    /* (not under the find page: the Items tab peeked above its panel) */
    for (i = 0, off = 0; i < 2 && w->item.state != 2001 && w->item.state != 2002; i++, off += VERSION_PICK(40, 50)) {
#else
    for (i = 0, off = 0; i < 2; i++, off += VERSION_PICK(40, 50)) {
#endif
        if (i == w->item.mode) {
            winTexInit(*w->res->data);
            winTexSet(0xB3, (Vec){x - 215.0f, 20.0f + (a - off), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0, 0, 0, 0x80});
            winTexInit_x2(*w->res->data);
            winTexSet_x2(i + 0x18, 0xB3, (Vec){c, 20.0f + (b - off), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        } else {
            winTexInit_x2(*w->res->data);
            winTexSet_x2(i + 0x18, 0xB3, (Vec){x - 215.0f, 20.0f + (a - off), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0x80, 0x80, 0x80, 0xFF});
        }
    }
    item_disp(w, x, y);
#ifdef TTYD_BACKEND_AURORA
    if ((w->item.mode == 0 ? pouchGetHaveItemCnt() : w->item.skipCount) > 0) {
        portMenuSearchHint(x, y, WIN_ITEM_FIND_X, WIN_ITEM_FIND_Y); /* (an empty list: Y finds nothing, no hint) */
    }
    winItemS3Disp(w, x, y); /* (Paper Cut's Item wheel key, under Important Things) */
    if (w->item.state == 2001 || w->item.state == 2002) {
        portPausePageDisp(w, x, y); /* (the find page, or the letters, over the list) */
    }
#endif
}

/**
 * Draws the scrolling two-column item list (items not usable in the field are grayed on the Items tab),
 * the page arrows, the Z sort hint, and the open book panel.
 */
static void item_disp(WindowWork* w, f32 xo, f32 yo) {
    GXColor white = {255, 255, 255, 255};
    GXColor white2;
    GXColor black = {0, 0, 0, 255};
    GXColor grayc = {0x80, 0x80, 0x80, 255};
    GXColor white3;
    GXColor white4;
    f32 yBase;
    ItemData* item;
    s32 row;
    WindowWork* p;
    s32 col;
    s32 cx;
    f32 y;
    s32 i;
    s32 ok;
    s32 id;
    s32 cnt;
    s32 gray;
    f32 scroll;
    f32 width;
    f32 w2;
    f32 w3;
    f32 w4;
    f32 w5;

    white4 = white;
    white2 = white4;
    white3 = white2;
    if (w->item.mode == 0) {
        cnt = pouchGetHaveItemCnt();
    } else {
        cnt = w->item.skipCount;
    }
#ifdef TARGET_PC
    winPageScissor(0, 0x6D, 0x260, 0xC0); /* (fitted with the menu over the help box) */
#else
    GXSetScissor(0, 0x6D, 0x260, 0xC0);
#endif
    p = w;
    // FAKE: p is the work stepped one s16 at a time, so p->item.skip[0] reads skip[i] with 0x2E8 kept in the load displacement (w->item.skip[i]: r25/r26 swap; an s16* walk: base precomputed with addi)
    for (i = 0; i < cnt; p = (WindowWork*)((s16*)p + 1), ++i) {
        col = i % 2;
        row = i / 2;
        if (w->item.mode == 0) {
            id = pouchHaveItem(i);
        } else {
            id = p->item.skip[0];
        }
        scroll = w->item.scroll[w->item.mode];
        ok = (w->item.mode != 0 || (itemDataTable[id].usable_locations & 4)) == 0;
        y = scroll + (20.0f + ((yBase = (100.0f + yo) - row * 38) - 10.0f));
        if (y > 240.0f) {
            continue;
        }
        if (y < -240.0f) {
            break;
        }
        if (ok) {
            winIconGrayInit();
        } else {
            winIconInit();
        }
        winIconSet(itemDataTable[id].icon_id, (Vec){(xo - 125.0f) + (cx = col * 204), y, 0.0f}, w->item.mode == 0 ? (Vec){0.8f, 0.8f, 0.8f} : (Vec){0.6666667f, 0.6666667f, 0.6666667f}, white3);
        winFontInit();
#if VERSION >= VERSION_US
        winFontSetWidth((Vec){(xo - 105.0f) + cx, scroll + (20.0f + yBase), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, ok ? grayc : black, 155.0f, msgSearch(itemDataTable[id].name));
#else
        winFontSetPitch(20.0f, (Vec){(xo - 105.0f) + cx, scroll + (20.0f + yBase), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, ok ? grayc : black, msgSearch(itemDataTable[id].name));
#endif
    }
    GXSetScissor(0, 0, 0x260, 0x1E0);
    if (w->item.page[w->item.mode] > 0) {
        winTexInit(*w->res->data);
        width = WIN_ARROWS_X(250.0f + xo, 158.0f + yo, yo - 95.0f);
        winTexSet(0x17, (Vec){width, 20.0f + (18.0f + (110.0f + yo)), 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, white2);
        winIconInit();
        winIconSet(ICON_07E, (Vec){width, 20.0f + (113.0f + yo), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white2);
    }
    if (cnt > w->item.page[w->item.mode] * 10 + 10) {
        winTexInit(*w->res->data);
        w3 = WIN_ARROWS_X(250.0f + xo, 158.0f + yo, yo - 95.0f);
        winTexSet(0x17, (Vec){w3, 20.0f + ((yo - 90.0f) - 15.0f), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white2);
        winIconInit();
        winIconSet(ICON_080, (Vec){w3, 20.0f + (yo - 90.0f), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white2);
    }
    w2 = 0.7f * (f32)(u32)FontGetMessageWidth(msgSearch("msg_menu_sort_narabikae"));
    winFontInit();
    w4 = xo + (220.0f - w2);
    winFontSet((Vec){w4, 20.0f + ((yo - 92.0f) - 10.0f), 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, black, msgSearch("msg_menu_sort_narabikae"));
    winIconInit();
    winIconSet(ICON_217, (Vec){w4 - 30.0f, 20.0f + ((yo - 100.0f) - 10.0f), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white2);
    if (w->item.bookX < 320.0f && w->item.bookY > -240.0f) {
        winBookGX(w, 0, w->item.bookX, w->item.bookY);
    }
}

#if VERSION >= VERSION_US
/**
 * HP and FP labels by game language: Japanese (full-width), English, German, French, Spanish, Italian,
 * and an unused seventh row.
 */
static const char* hpfp_name_table[7][2] = {
    {"ＨＰ", "ＦＰ"},
    {"HP", "FP"},
    {"KP", "BP"},
    {"PC", "PF"},
    {"PC", "PF"},
    {"PV", "PF"},
    {"HP", "FP"},
};
// The HP/FP labels in the menu language (JP: full-width only). Kept as macros: the same lookup through an
// inline function changes register allocation in itemUseDisp (US).
#define WI_HP_NAME hpfp_name_table[gp->language][0]
#define WI_FP_NAME hpfp_name_table[gp->language][1]
#else
#define WI_HP_NAME "ＨＰ"
#define WI_FP_NAME "ＦＰ"
#endif

#ifdef TARGET_PC
/* itemUseDisp's partner row i, target t (sItemTargets, above): the member's own name, face and HP, laid out as the
 * game's rows (its HP bar, the name squeezed to fit, HP now / most) */
static void winItemTargetRowDisp(WinMgrEntry* entry, WindowWork* w, s32 i, s32 t, f32 yoff, s32 gray, GXColor black,
                                 GXColor white3) {
    const int m = winItemTargetMember(t);
    const int eng = portMemberEngine(m);
    const f32 rowY = yoff + (f32)(entry->y - 8 - i * 28);
    const char* name = NULL;
    s32 icon = ICON_155, k;
    int hp = 0, maxHp = 0;
    if (m <= 0 || (w->item.blink % 20 > 15 && t == w->item.useTarget)) {
        return;
    }
    for (k = 0; k < 7; k++) {
        if (winPartyDt[k].partyId == eng) {
            icon = winPartyDt[k].nameMsgId;
            if (m <= 7) {
                name = eng != 4 ? msgSearch(winPartyDt[k].name) : pouchGetYoshiName();
            }
        }
    }
    if (name == NULL) {
        name = portMemberGameName(m);
    }
    portMemberHp(m, &hp, &maxHp);
    winTexInit(*w->res->data);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    winTexSet(0xAF, (Vec){entry->x + 220 + 0.9f * FontGetMessageWidth(WI_HP_NAME) / 2, rowY - 14.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xCB, 0x8C, 0xA2, 0xF4});
    if (gray) {
        winIconGrayInit();
    } else {
        winIconInit();
    }
    /* (its face: a Paper Mario 64 partner's from the ROM, a Pixl's from the disc, a TTYD partner's own whatever is
       worn in its place, as the battle's partner list draws them) */
    portPm64IconFace(portMemberPm64(m));
    /* (a Luigi's partner's row his own; every other row never the friend worn in its place: 0.7.0 playtest 3) */
    portSpmPixlIconForce(portMemberPixl(m) > 0 ? portMemberPixl(m) : -1);
    portSlFriendIconForce(portMemberLuigi(m) > 0 ? portMemberLuigi(m) : -1);
    winIconSet(icon, (Vec){entry->x + 30, rowY - 12.0f, 0.0f}, (Vec){0.65f, 0.65f, 0.65f}, white3);
    portPm64IconFace(0);
    portSpmPixlIconForce(0);
    portSlFriendIconForce(0);
    winFontInit();
    winFontSet((Vec){entry->x + 50, rowY, 0.0f}, (Vec){FontGetMessageWidth(name) < 160.0f ? 1.0f : 160.0f / FontGetMessageWidth(name), 1.0f, 1.0f}, black, name);
    winFontSet((Vec){entry->x + 220, rowY, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, WI_HP_NAME);
#if VERSION >= VERSION_DEMO_EU
    winFontSetRWidth((Vec){entry->x + 245, rowY, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, 30.0f, "%d", hp);
#else
    winFontSetR((Vec){entry->x + 245, rowY, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%d", hp);
#endif
    winFontSetR((Vec){entry->x + 267, rowY, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, WI_SLASH);
#if VERSION >= VERSION_DEMO_EU
    winFontSetWidth((Vec){entry->x + 310, rowY - 2.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, 30.0f, "%d", maxHp);
#else
    winFontSet((Vec){entry->x + 310, rowY - 2.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, "%d", maxHp);
#endif
}
#endif

/**
 * winMgr draw callback for the item target window: Mario with his HP and FP, then each partner with HP;
 * the chosen target blinks while the item takes effect and the others gray out. Also draws the hand cursor.
 */
static void itemUseDisp(WinMgrEntry* entry) {
    WindowWork* w = winGetPtr();
    GXColor black = {0, 0, 0, 255};
    GXColor white2;
    GXColor white3;
    GXColor white = {255, 255, 255, 255};
#if VERSION >= VERSION_JP
    WindowPartyDt* list[11];
#else
    WindowPartyDt* list[9];
#endif
    const char* name;
    s32 party;
    s32 n;
    s32 i;
    s32 off;
    s32 off3;
    s32 gray;
    f32 yoff;

    white2 = white;
    white3 = white2;
    if (!winMgrAction(w->useWin[0])) {
        party = !marioBgmodeChk() ? marioGetParty() : marioGetPtr()->prevPartyMemberId[0];
        n = 0;
        for (i = 0; i < 7; i++) {
            if (party == winPartyDt[i].partyId) {
                list[n++] = &winPartyDt[i];
            }
        }
        for (i = 0; i < 7; i++) {
#if VERSION >= VERSION_DEMO_EU || defined(TARGET_PC) /* PC: joined, not away, any version: out-of-order partners */
            // PAL lists only the other partners that have joined (flag 1) and are not away (flag 2)
            if (party != winPartyDt[i].partyId && (pouchGetPtr()->partyData[winPartyDt[i].partyId].flags & POUCH_PARTY_FLAG_JOINED) &&
                !(pouchGetPtr()->partyData[winPartyDt[i].partyId].flags & POUCH_PARTY_FLAG_AWAY)) {
#else
            if (party != winPartyDt[i].partyId) {
#endif
                list[n++] = &winPartyDt[i];
            }
        }
#ifdef TARGET_PC
        for (i = 0; i < winItemTargetsShown() + 1; i++) {
            const s32 t = i == 0 ? 0 : sItemTargetTop + i; /* (the target on row i: the list scrolls) */
#else
        for (i = 0; i < w->party.count + 1; i++) {
            const s32 t = i;
#endif
            off = i * 22;
            if (i == 0) {
                yoff = 0.0f;
            } else if (i == 1) {
                yoff = -16.0f;
            } else {
                yoff = -28.0f;
            }
            gray = 0;
            if (w->item.blink) {
                if (t == w->item.useTarget) {
                    black = (GXColor){0, 0, 0, 255};
                } else {
                    black = (GXColor){0x80, 0x80, 0x80, 255};
                    gray = 1;
                }
            }
            if (i == 0) {
                if (w->item.blink % 20 > 15 && t == w->item.useTarget) {
                    continue;
                }
                if (gray) {
                    winIconGrayInit();
                } else {
                    winIconInit();
                }
                winIconSet(ICON_19E, (Vec){entry->x + 30, entry->y - 20 - off, 0.0f}, (Vec){0.65f, 0.65f, 0.65f}, white3);
                winTexInit(*w->res->data);
                GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
                GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
                winTexSet(0xAF, (Vec){entry->x + 220 + 0.9f * FontGetMessageWidth(WI_HP_NAME) / 2, entry->y - 19 - off, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xCB, 0x8C, 0xA2, 0xFE});
                winTexSet(0xAF, (Vec){entry->x + 220 + 0.9f * FontGetMessageWidth(WI_HP_NAME) / 2, entry->y - 19 - (off3 = (i + 1) * 22), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xCB, 0xBE, 0x89, 0xFE});
                winFontInit();
                winFontSet((Vec){entry->x + 50, entry->y - 8 - off, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, msgSearch("name_mario"));
                winFontSet((Vec){entry->x + 220, entry->y - 8 - off, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, WI_HP_NAME);
#if VERSION >= VERSION_DEMO_EU
                winFontSetRWidth((Vec){entry->x + 245, entry->y - 8 - off, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, 30.0f, "%d", pouchGetHP());
#else
                winFontSetR((Vec){entry->x + 245, entry->y - 8 - off, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%d", pouchGetHP());
#endif
                winFontSetR((Vec){entry->x + 267, entry->y - 8 - off, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, WI_SLASH);
#if VERSION >= VERSION_DEMO_EU
                winFontSetWidth((Vec){entry->x + 310, entry->y - 10 - off, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, 30.0f, "%d", ((PouchGetMaxHPRetS32Fn)pouchGetMaxHP)());
#else
                winFontSet((Vec){entry->x + 310, entry->y - 10 - off, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, "%d", ((PouchGetMaxHPRetS32Fn)pouchGetMaxHP)());
#endif
#if VERSION >= VERSION_JP
                if (itemDataTable[w->item.useItem].fp_restored) {
                    if (w->item.blink % 20 > 15) {
                        continue;
                    }
                    black = (GXColor){0, 0, 0, 255};
                }
#endif
                winFontInit();
                winFontSet((Vec){entry->x + 220, entry->y - 8 - off3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, WI_FP_NAME);
#if VERSION >= VERSION_DEMO_EU
                winFontSetRWidth((Vec){entry->x + 245, entry->y - 8 - off3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, 30.0f, "%d", pouchGetFP());
#else
                winFontSetR((Vec){entry->x + 245, entry->y - 8 - off3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%d", pouchGetFP());
#endif
                winFontSetR((Vec){entry->x + 267, entry->y - 8 - off3, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, WI_SLASH);
#if VERSION >= VERSION_DEMO_EU
                winFontSetWidth((Vec){entry->x + 310, entry->y - 10 - off3, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, 30.0f, "%d", ((PouchGetMaxFPRetS32Fn)pouchGetMaxFP)());
#else
                winFontSet((Vec){entry->x + 310, entry->y - 10 - off3, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, "%d", ((PouchGetMaxFPRetS32Fn)pouchGetMaxFP)());
#endif
            } else {
#ifdef TARGET_PC
                winItemTargetRowDisp(entry, w, i, t, yoff, gray, black, white3); /* (the member's own: above) */
                continue;
#endif
                name = list[i - 1]->partyId != 4 ? msgSearch(list[i - 1]->name) : pouchGetYoshiName();
                if (w->item.blink % 20 > 15 && t == w->item.useTarget) {
                    continue;
                }
                winTexInit(*w->res->data);
                GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
                GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
                winTexSet(0xAF, (Vec){entry->x + 220 + 0.9f * FontGetMessageWidth(WI_HP_NAME) / 2, (yoff + (entry->y - 8 - i * 28)) - 14.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xCB, 0x8C, 0xA2, 0xF4});
                if (gray) {
                    winIconGrayInit();
                } else {
                    winIconInit();
                }
                winIconSet(list[i - 1]->nameMsgId, (Vec){entry->x + 30, yoff + (entry->y - 20 - i * 28), 0.0f}, (Vec){0.65f, 0.65f, 0.65f}, white3);
                winFontInit();
#if VERSION >= VERSION_JP
                winFontSet((Vec){entry->x + 50, yoff + (entry->y - 8 - i * 28), 0.0f}, (Vec){FontGetMessageWidth(name) < 160.0f ? 1.0f : 160.0f / FontGetMessageWidth(name), 1.0f, 1.0f}, black, name);
#else
                winFontSet((Vec){entry->x + 50, yoff + (entry->y - 8 - i * 28), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, name);
#endif
                winFontSet((Vec){entry->x + 220, yoff + (entry->y - 8 - i * 28), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, WI_HP_NAME);
#if VERSION >= VERSION_DEMO_EU
                winFontSetRWidth((Vec){entry->x + 245, yoff + (entry->y - 8 - i * 28), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, 30.0f, "%d", pouchGetPtr()->partyData[list[i - 1]->partyId].currentHP);
#else
                winFontSetR((Vec){entry->x + 245, yoff + (entry->y - 8 - i * 28), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%d", pouchGetPtr()->partyData[list[i - 1]->partyId].currentHP);
#endif
                winFontSetR((Vec){entry->x + 267, yoff + (entry->y - 8 - i * 28), 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, WI_SLASH);
#if VERSION >= VERSION_DEMO_EU
                winFontSetWidth((Vec){entry->x + 310, (yoff + (entry->y - 8 - i * 28)) - 2.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, 30.0f, "%d", pouchGetPtr()->partyData[list[i - 1]->partyId].maximumHP);
#else
                winFontSet((Vec){entry->x + 310, (yoff + (entry->y - 8 - i * 28)) - 2.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, "%d", pouchGetPtr()->partyData[list[i - 1]->partyId].maximumHP);
#endif
            }
        }
#ifdef TARGET_PC
        /* (the line under the partner out: while the list's top is shown; the scroll arrows when there are more) */
        if (sItemTargetN > 1 && sItemTargetTop == 0) {
#else
        if (w->party.count > 1) {
#endif
            winIconInit();
            for (i = 2; i < 30; i++) {
                winIconSet(ICON_1B7, (Vec){entry->x + (entry->width / 31) * i, entry->y - 84, 0.0f}, (Vec){0.15f, 0.15f, 0.15f}, black);
            }
        }
#ifdef TARGET_PC
        if (sItemTargetN > WIN_ITEM_TARGET_ROWS) {
            /* (centred on the list, clear of the names and HP: the up one in the gap over the scrolled rows, where
               the line under the partner out sits unscrolled; the down one on the window's bottom edge) */
            winIconInit();
            if (sItemTargetTop > 0) {
                winIconSet(ICON_1B5, (Vec){WIN_ITEM_TARGET_ARROW_X(entry), WIN_ITEM_TARGET_UP_Y(entry), 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, white);
            }
            if (sItemTargetTop + WIN_ITEM_TARGET_ROWS < sItemTargetN) {
                winIconSet(ICON_1B6, (Vec){WIN_ITEM_TARGET_ARROW_X(entry), WIN_ITEM_TARGET_DOWN_Y(entry), 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, white);
            }
        }
#endif
    }
    winTexInit(*w->res->data);
    winTexSet(0, (Vec){2.0f + w->helpX, w->helpY - 2.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0, 0, 0, 0x80});
    winTexSet(0, (Vec){w->helpX, w->helpY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
}

/**
 * winMgr draw callback for the small orange title window over the target list:
 * centres msg_window_select_5 in it (the US and later releases resize it to the text's line count and squeeze
 * long text).
 */
static void itemUseDisp2(WinMgrEntry* entry) {
    WindowWork* wp = winGetPtr();
    GXColor color = {0, 0, 0, 255};
    if (!winMgrAction(wp->useWin[1])) {
#if VERSION >= VERSION_US
        const char* msg = msgSearch("msg_window_select_5");
        u16 lines;
        f32 w = (f32)FontGetMessageWidthLine(msg, &lines);
        winMgrSetSize(wp->useWin[1], entry->x, entry->y, entry->width, entry->description->height + lines * 22);
        winFontInit();
        if (w > entry->width - 20) {
            w = entry->width - 20;
        }
        winFontSetWidth((Vec){(f32)entry->x + ((f32)entry->width - w) / 2.0f, 134.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, color, entry->width - 20, msg);
#else
        const char* msg = msgSearch("msg_window_select_5");
        f32 w = (f32)FontGetMessageWidth(msg);
        winFontInit();
        winFontSet((Vec){(f32)entry->x + ((f32)entry->width - w) / 2.0f, 134.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, color, msg);
#endif
    }
}

#ifdef PORT_MODS
#include "port/hooks/src_window_win_item.inc"

#endif

#ifdef TARGET_PC
void portStartMenuFitScissor(float* x, float* y, float* w, float* h); /* win_root.c */
/* a scissor on this page: fitted with the Start menu while it is fitted over its help box (a short screen) */
static void winPageScissor(float x, float y, float w, float h) {
    portStartMenuFitScissor(&x, &y, &w, &h);
    GXSetScissor((u32)x, (u32)y, (u32)(w + 0.5f), (u32)(h + 0.5f));
}
#endif
