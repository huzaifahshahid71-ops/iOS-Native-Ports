// Pause menu: the partner window (choose a partner, partner stats and moves).
#ifdef TARGET_PC
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#endif
#include "port_hook.h"
#include "version.h"
#include "pc_call.h"
#include "win/win_main.h"
#include "win/win_party.h"
#include "battle/battle_database_common.h"
#include "driver/animdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "pmario_sound.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "sdk/texPalette.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "icon_ids.h"
#include "unit/party/unit_party_christine.h"
#include "unit/party/unit_party_nokotarou.h"
#include "unit/party/unit_party_clauda.h"
#include "unit/party/unit_party_yoshi.h"
#include "unit/party/unit_party_vivian.h"
#include "unit/party/unit_party_sanders.h"
#include "unit/party/unit_party_chuchurina.h"
#include "win/win_mario.h"
#include "win/win_root.h"
#include "libc_decls.h"
#include <dolphin/pad.h>
#include <demo/DEMOPad.h>
#ifdef PORT_MODS
#include "port/hooks/src_window_win_party.h"
#endif
#ifdef TARGET_PC
#include "port/menu_tap.h"
#include "port/members.h"
#include "port/alone.h" /* Mario alone: the partner out rests (A, the plate reading Go Alone) */
#include "port/pm64.h"
#include "port/spm.h"
#include "port/sticker_star.h" /* the Sticker Star tab: Kersti */
#include "port/ss_kersti.h"
#include "port/costume.h" /* a partner's character pack worn: its name */
#include "port/tr.h"
#include <stdio.h>
#include "port/legend_rank.h"
#include "port/move_items.h"
#include "port/superluigi.h" /* Luigi's partners: a page of their own */
#include "port/luigi_join.h"   /* their card: where the next waits, Show me */
#ifdef PORT_MODS
#include "port/mod_host.h" /* (portModsSetMessage: a partner's own words under a tag of the page's) */
#endif
#include <string.h>
/* the figures here drawn as the field draws poses (port/include/port/luigi.h), each stand-in released with its pose */
#include "port/luigi.h"
#define animPoseDrawMtx portLuigiDrawMtx
#define animPoseRelease portLuigiRelease
/* Legend rank (port/include/port/legend_rank.h): the partner's Legend move as a fifth row, the rows a little
 * closer so the five fit the box (a Paper Mario 64 partner in its place has none) */
/* (a Pixl in its place: its own moves, port/spm.h) */
#define WAZA_AT0(dt, i) ((i) >= 4 ? portLegendWeapon((dt)->partyId) : portSpmPixlMenuWeapon((dt)->partyId, (i), (dt)->waza[(i)]))
/* (partner moves as items, port/include/port/move_items.h: the rows are the learned moves) */
#define WAZA_AT(dt, i) WAZA_AT0((dt), portMoveItemsSlot((dt)->partyId, (i)))
#define WAZA_ROWS(wp) \
    portMoveItemsRows(winPartyDt[(wp)->party.dtIdx].partyId, (wp)->party.wazaCount, WAZA_LEGEND(&winPartyDt[(wp)->party.dtIdx]))
/* (20 for five: at 22 Bonk Parade sat on the box's bottom edge) */
#define WAZA_ROW_H(wp) (WAZA_ROWS(wp) > 4 ? 20.0f : 26.0f)
/* (none on Luigi's partners' page: the Legend move is their host's) */
#define WAZA_LEGEND(dt)                                                                                               \
    (portLegendRank((dt)->partyId) && portPm64PartnerOn((dt)->partyId) == 0 &&                                        \
     portSpmPixlMenuName((dt)->partyId) == NULL && !winPartyLuigiPage())
static s32 winPartyLuigiPage(void);
static const PortSlFriend* winPartyLuigiOf(s32 m);
static const PortSlFriend* winPartyFriendOf(s32 partyId);
/* the rank's rows: attack level + 2; on Luigi's partners' page (port/superluigi.h) each one's moves the rank has
 * unlocked (PortSlFriend.menuRanks, else the same + 2 rule), up to his list's end (a NULL) or a repeat. The
 * Thousand-Year Door's page shows the host's own rows */
static s32 winPartyRankRows(const WindowPartyDt* dt) {
    const s32 lv = pouchGetPartyAttackLv(dt->partyId);
    const PortSlFriend* f = winPartyLuigiPage() ? winPartyFriendOf(dt->partyId) : NULL; /* (the row's engine's friend) */
    s32 n, k;
    if (f == NULL) {
        return lv + 2 + WAZA_LEGEND(dt);
    }
    for (n = 0; n < 4 && dt->waza[n] != NULL; n++) {
        for (k = 0; k < n && dt->waza[k] != dt->waza[n]; k++) {
        }
        if (k < n || (f->menuRanks != NULL ? f->menuRanks[n] : (n < 2 ? 0 : n - 1)) > lv) {
            break;
        }
    }
    return n;
}
#define WAZA_COUNT(dt) winPartyRankRows(dt)
#else
#define WAZA_AT(dt, i) ((dt)->waza[(i)])
#define WAZA_ROWS(wp) ((wp)->party.wazaCount)
#define WAZA_ROW_H(wp) 26.0f
#define WAZA_LEGEND(dt) 0
#define WAZA_COUNT(dt) (pouchGetPartyAttackLv((dt)->partyId) + 2 + WAZA_LEGEND(dt))
#endif

/**
 * The four battle moves the party menu lists for each partner, used by party_list below:
 * Goombella, Koops, Flurrie, Yoshi, Vivian, Bobbery and Ms. Mowz.
 */
BattleWeapon* chri_waza[4] = {
    &partyWeapon_ChristineNormalAttack,
    &partyWeapon_ChristineMonosiri,
    &partyWeapon_ChristineRenzokuAttack,
    &partyWeapon_ChristineKiss,
};
BattleWeapon* noko_waza[4] = {
    &partyWeapon_NokotarouKouraAttack,
    &partyWeapon_NokotarouSyubibinKoura,
    &partyWeapon_NokotarouKouraGuard,
    &partyWeapon_NokotarouTsuranukiKoura,
};
BattleWeapon* cloud_waza[4] = {
    &partyWeapon_ClaudaNormalAttack,
    &partyWeapon_ClaudaBreathAttack,
    &partyWeapon_ClaudaPredationAttack,
    &partyWeapon_ClaudaKumogakureAttack,
};
BattleWeapon* yoshi_waza[4] = {
    &partyWeapon_YoshiNormalAttack,
    &partyWeapon_YoshiNomikomi_Shot,
    &partyWeapon_YoshiEggAttack_Minimini,
    &partyWeapon_YoshiCallGuard,
};
BattleWeapon* vivi_waza[4] = {
    &partyWeapon_VivianNormalAttack,
    &partyWeapon_VivianShadowGuard,
    &partyWeapon_VivianMagicalPowder,
    &partyWeapon_VivianCharmKissAttack,
};
BattleWeapon* sand_waza[4] = {
    &partyWeapon_SandersNormalAttack,
    &partyWeapon_SandersTimeBombSet,
    &partyWeapon_SandersCounterSet,
    &partyWeapon_SandersSuperBombAttack,
};
BattleWeapon* chu_waza[4] = {
    &partyWeapon_ChuchurinaNormalAttackLeft,
    &partyWeapon_ChuchurinaItemSteal,
    &partyWeapon_ChuchurinaMadowaseAttack,
    &partyWeapon_ChuchurinaKiss,
};

/**
 * The seven partners in Party screen order (Goombella, Koops, Flurrie, Yoshi, Vivian, Bobbery, Ms. Mowz):
 * partner id, name icon and name, help text, menu model, its poses and move list.
 * The Party screen's setup and drawing read it; Yoshi's name icon is switched to match his colour.
 */
WindowPartyDt winPartyDt[7] = {
    {1, ICON_155, "name_party0", "msg_menu_party_kuri", "EFF_m_kuriko", "W_1", "d_mario", "R_2", chri_waza},
    {2, ICON_156, "name_party1", "msg_menu_party_noko", "EFF_m_noko", "W_1", "d_mario", "R_3", noko_waza},
    {5, ICON_15F, "name_party4", "msg_menu_party_cloud", "EFF_m_cloud", "W_1", "d_mario", "R_4", cloud_waza},
    {4, ICON_158, "name_party3", "msg_menu_party_yoshi", "EFF_m_yoshi", "W_1", "d_mario", "R_5", yoshi_waza},
    {6, ICON_160, "name_party5", "msg_menu_party_vivi", "c_vivian", "PTR_S_1", "d_mario", "R_12", vivi_waza},
    {3, ICON_157, "name_party2", "msg_menu_party_bom", "EFF_m_bomb", "W_1", "d_mario", "R_13", sand_waza},
    {7, ICON_161, "name_party6", "msg_menu_party_chu", "EFF_m_chu", "W_1", "d_mario", "R_14", chu_waza},
};

#ifdef TARGET_PC
/* The partner lookups below looped to 8 over these 7 entries. When the cursor's partner isn't in the table (no
   partner listed, count 0) the console read winPartyDt[7].partyId: the next .data object, a switch jump table
   (0x801667F0 on US; code addresses on JP and EU too), never a partner id, so nothing matched and dtIdx kept its
   value. Stopping at 7 does the same without reading past the table. */
#define WIN_PARTY_DT_SCAN 7
#else
#define WIN_PARTY_DT_SCAN 8
#endif

/**
 * Sets up the Party window when the pause menu opens:
 * loads a model for every partner who has joined and is not away (Yoshi in his color;
 * 8-bit models in Mario's 8-bit form), puts the cursor on the current partner,
 * counts their moves (rank + 2) and picks Yoshi's icon for his color.
 */
enum {
    WIN_PARTY_PAGE_TTYD = 0,
    WIN_PARTY_PAGE_PM64 = 1,
    WIN_PARTY_PAGE_PIXL1 = 2,
    WIN_PARTY_PAGE_PIXL2 = 3,
    WIN_PARTY_PAGE_SS = 4, /* Sticker Star's: Kersti and her switch (no partners of its own: the wheel's stay loaded) */
    WIN_PARTY_PAGE_LUIGI = 5, /* Luigi's partners (port/include/port/superluigi.h), with their setting on */
    WIN_PARTY_PAGE_COUNT = 6,
};

static s32 sPartyPage;
static s32 sSsUnder = WIN_PARTY_PAGE_TTYD; /* the page loaded under Sticker Star's (its partners stay loaded) */

/* Luigi's partners' page is up (or Sticker Star's over it) */
static s32 winPartyLuigiPage(void) {
    return sPartyPage == WIN_PARTY_PAGE_LUIGI || (sPartyPage == WIN_PARTY_PAGE_SS && sSsUnder == WIN_PARTY_PAGE_LUIGI);
}
static s32 sPageMembers[8];
/* Luigi's partners' card (nobody joined yet): up in the moves window's place, with Show me (winPartyLuigiCardMain) */
static s32 sLuigiCard;
static s32 sVisiblePages[WIN_PARTY_PAGE_COUNT];
static s32 sVisiblePageCount;
static f32 sPageTabY0, sPageTabY1; /* the games' strip's top and bottom (winPartyStripDisp) */
static f32 sStripRight; /* where the strip's last drawn thing (R's picture, the page count) ends */
static s32 sSwapBtnValid;
static f32 sSwapBtnX0, sSwapBtnY0, sSwapBtnX1, sSwapBtnY1;
static s32 sYHintValid; /* the "{Y} Next Look" hint drawn: its box (a click or a tap on it is Y) */
static f32 sYHintX0, sYHintY0, sYHintX1, sYHintY1;
/* the partners' wheel this much lower than the game's on the PC (its far partners' heads clear of Paper Cut's key
   under the games' strip: Koops' poked up behind it) */
#ifdef TARGET_PC
#define WIN_PARTY_WHEEL_DY (-10.0f)
/* the wheel's width against the game's (its radius 80) and the size of the ones behind the one picked: the
   Thousand-Year Door's page as the game has it; another game's with seven or eight (Paper Mario 64's eight, the
   Pixls' first seven, wider than the partners) wider, the ones behind a little smaller, each one clear of its
   neighbours (playtest 12-06, "partner menu error": the eight piled up round the one picked) */
#define WIN_PARTY_WHEEL_WIDE(n) (sPartyPage != 0 && (n) > 6)
#define WIN_PARTY_WHEEL_RX(n) (WIN_PARTY_WHEEL_WIDE(n) ? ((n) > 7 ? 1.3f : 1.18f) : 1.0f)
#define WIN_PARTY_WHEEL_BACK(n) (WIN_PARTY_WHEEL_WIDE(n) ? 0.68f : 0.8f)
/* (and deeper: the ones behind higher, clear of those at its sides, the one in front a little lower) */
#define WIN_PARTY_WHEEL_RY(n) (WIN_PARTY_WHEEL_WIDE(n) ? 1.35f : 1.0f)
#define WIN_PARTY_WHEEL_UP(n) (WIN_PARTY_WHEEL_WIDE(n) ? 10.0f : 0.0f)
#else
#define WIN_PARTY_WHEEL_DY 0.0f
#define WIN_PARTY_WHEEL_RX(n) 1.0f
#define WIN_PARTY_WHEEL_BACK(n) 0.8f
#define WIN_PARTY_WHEEL_RY(n) 1.0f
#define WIN_PARTY_WHEEL_UP(n) 0.0f
#endif

/* the page's name in the log (English) */
static const char* winPartyPageTitle(s32 page) {
    switch (page) {
        case WIN_PARTY_PAGE_TTYD: return "Thousand-Year Door";
        case WIN_PARTY_PAGE_PM64: return "Paper Mario 64";
        case WIN_PARTY_PAGE_PIXL1: return "Super Paper Mario 1";
        case WIN_PARTY_PAGE_PIXL2: return "Super Paper Mario 2";
        case WIN_PARTY_PAGE_SS: return "Sticker Star";
        case WIN_PARTY_PAGE_LUIGI: return "Luigi's partners";
        default: return "";
    }
}

/* The page's games: a strip of tabs over the page as Settings' sub-tabs (the same painted tab, the same keys), one
 * tab a game in the partner wheel's order and names: Thousand-Year Door, Paper Mario 64, Super Paper Mario, then
 * Sticker Star (Kersti). Only the games linked now have a tab (the Thousand-Year Door always): with none linked there
 * is no strip at all and the page is the game's own. A linked game with nobody on the page now (its partners off,
 * nobody met yet) is greyer and shows its card, its switch, in the moves window's place. The Pixls fill two pages of
 * the wheel: one tab, "1/2" and "2/2" at the strip's right end (never in the tab's name). L and R, the keyboard's Page Up and Page Down or Shift with Left and
 * Right, and the mouse wheel over the strip turn the pages and cards; a click or a tap on a tab goes to it. Y is the
 * next look on the partner in front (its hint by Check Moves), never a page. */
enum { WIN_PARTY_GAME_TTYD, WIN_PARTY_GAME_PM64, WIN_PARTY_GAME_SPM, WIN_PARTY_GAME_SS, WIN_PARTY_GAME_LUIGI, WIN_PARTY_GAME_COUNT };
/* the strip's order (the partner wheel's: Luigi's partners after Super Paper Mario's), Sticker Star's last */
static const s32 kWinPartyGameOrder[WIN_PARTY_GAME_COUNT] = {WIN_PARTY_GAME_TTYD, WIN_PARTY_GAME_PM64, WIN_PARTY_GAME_SPM,
                                                             WIN_PARTY_GAME_LUIGI, WIN_PARTY_GAME_SS};
static f32 sGameTabX0[WIN_PARTY_GAME_COUNT], sGameTabX1[WIN_PARTY_GAME_COUNT]; /* each tab's left and right, drawn */
static s32 sGameTabGame[WIN_PARTY_GAME_COUNT];                                  /* each tab's game, drawn */
static s32 sGameTabCount;                                                      /* tabs drawn */
static s32 sGameTabsUp;                                                        /* the strip drawn: its boxes good */
static s32 sKerstiPose = -1; /* the Sticker Star tab's Kersti (portSsKerstiMenuOpen), -1 none */

static s32 winPartyPageGame(s32 page) {
    return page == WIN_PARTY_PAGE_TTYD    ? WIN_PARTY_GAME_TTYD
           : page == WIN_PARTY_PAGE_PM64  ? WIN_PARTY_GAME_PM64
           : page == WIN_PARTY_PAGE_SS    ? WIN_PARTY_GAME_SS
           : page == WIN_PARTY_PAGE_LUIGI ? WIN_PARTY_GAME_LUIGI
                                          : WIN_PARTY_GAME_SPM;
}

/* a game's name (English: portTrGame's) */
static const char* winPartyGameName(s32 game) {
    return game == WIN_PARTY_GAME_TTYD    ? "Thousand-Year Door"
           : game == WIN_PARTY_GAME_PM64  ? "Paper Mario 64"
           : game == WIN_PARTY_GAME_SS    ? "Sticker Star"
           : game == WIN_PARTY_GAME_LUIGI ? "Luigi's partners"
                                          : "Super Paper Mario";
}

/* its short name, for a strip too narrow for the full ones (English: portTrGame's) */
static const char* winPartyGameShort(s32 game) {
    return game == WIN_PARTY_GAME_TTYD    ? "TTYD"
           : game == WIN_PARTY_GAME_PM64  ? "PM64"
           : game == WIN_PARTY_GAME_SS    ? "Sticker Star"
           : game == WIN_PARTY_GAME_LUIGI ? "Luigi"
                                          : "SPM";
}

/* 1: the game has a tab now (linked; the Thousand-Year Door always). Read each time: a game linked or unlinked
 * with the menu shut shows or loses its tab the next time it opens */
static s32 winPartyGameLinked(s32 game) {
    switch (game) {
        case WIN_PARTY_GAME_TTYD: return 1;
        case WIN_PARTY_GAME_PM64: return portPm64Linked() != PM64_NONE;
        case WIN_PARTY_GAME_SPM: return portSpmLinked();
        case WIN_PARTY_GAME_LUIGI: return portLuigiPartnersSetting() > 0; /* (their setting on: no game to link) */
#ifdef TTYD_BACKEND_AURORA
        case WIN_PARTY_GAME_SS: return portSsOn(); /* (its page is Paper Cut's keys: Aurora's) */
#endif
        default: return 0;
    }
}

static s32 winPartyMemberAt(const WindowWork* wp, s32 i) {
    if (i >= 0 && i < wp->party.count && sPageMembers[i] > 0) {
        return sPageMembers[i];
    }
    return i >= 0 && i < wp->party.count ? wp->party.partyIds[i] : 0;
}

static s32 winPartyCurMember(const WindowWork* wp) {
    return winPartyMemberAt(wp, wp->party.cursor);
}

/* the member as shown is the one worn in its place: Luigi's partner on his page, the partner herself on the others
 * (Blooey worn in Goombella's place: he is the one out, not she) */
static s32 winPartyWornOn(s32 engine) {
    const int ownWas = portMemberOwnLooks(0); /* (who is really out there, not the page's own looks) */
    const s32 worn = portMemberWorn(engine);
    portMemberOwnLooks(ownWas);
    return worn;
}

static s32 winPartyShownWorn(s32 m) {
    if (m >= PORT_MEMBER_LUIGI_FIRST) {
        return winPartyWornOn(portMemberEngine(m)) == m; /* (his own page: he is the one out in his engine's place) */
    }
    /* (another game's page: the partner in front is out unless one of Luigi's partners is in her place) */
    return !(m >= 1 && m <= 7 && winPartyWornOn(m) >= PORT_MEMBER_LUIGI_FIRST);
}

/* Mario alone (port/alone.h): the partner in front is the one out, as worn, and may rest now (A sends them) */
static s32 winPartyRestsHere(const WindowWork* wp) {
    const s32 m = winPartyCurMember(wp), eng = portMemberEngine(m);
    /* the look really worn: the Thousand-Year Door page reads every place as its own partner (portMemberOwnLooks),
       so Goombella's row there was "the one out" while Goombario was, and A rested him instead of swapping her in
       (winPartyWornOn reads it with the page's own looks off) */
    return wp->party.count > 0 && portAloneOffered() && !portAloneOn() && eng >= 1 && winPartyWornOn(eng) == m &&
           winPartyShownWorn(m) &&
           eng == (!marioBgmodeChk() ? marioGetParty() : marioGetPtr()->prevPartyMemberId[0]);
}

/* the swap plate's word: "Go Alone" on the one out who may rest, else the game's Swap Partners */
static const char* winPartySwapWord(const WindowWork* wp) {
    return winPartyRestsHere(wp) ? portTrGame("Go Alone") : msgSearch("msg_menu_party_henkou");
}

#ifdef TARGET_PC
/* Each game's partners on its own page only (the owner, 0.7.0): the Thousand-Year Door's page (and Sticker Star's over
 * it) shows its partners as themselves, whoever is out in the field: no "Vivian - Bow", no Paper Mario 64 partner or
 * Pixl drawn, named or listing moves in a TTYD partner's place (portMemberOwnLooks, around the page's input and
 * drawing). The Paper Mario 64 partners are on their page, the Pixls on theirs. */
static s32 winPartyOwnPage(void) {
    /* (Luigi's partners' page too: each of them as himself, no Pixl or Paper Mario 64 partner over his host) */
    return sPartyPage == WIN_PARTY_PAGE_TTYD || (sPartyPage == WIN_PARTY_PAGE_SS && sSsUnder == WIN_PARTY_PAGE_TTYD) ||
           winPartyLuigiPage();
}

/* Luigi's partners (port/include/port/superluigi.h) wear a TTYD partner's place: worn, his model, words and moves are
 * written over that partner's row of winPartyDt (luigi_partners_pc.c's PortSlFriend). Each on his own page: the Thousand-Year
 * Door's shows the partner herself (her row's own model and moves here; her name and words through msgSearch's
 * own-looks check), Luigi's partners' page each of them, worn or not (his own name and words under tags of this
 * page's). The rows are the page's only while the page runs (winPartyDtIn / winPartyDtOut around its setup, input and
 * drawing); between, they are the game's again, as the battle and the item menus read them. */
static const struct {
    const char* poseName;
    const char* animName;
    BattleWeapon** waza;
} kWinPartyHostDt[7] = {
    {"EFF_m_kuriko", "W_1", chri_waza}, {"EFF_m_noko", "W_1", noko_waza}, {"EFF_m_cloud", "W_1", cloud_waza},
    {"EFF_m_yoshi", "W_1", yoshi_waza}, {"c_vivian", "PTR_S_1", vivi_waza}, {"EFF_m_bomb", "W_1", sand_waza},
    {"EFF_m_chu", "W_1", chu_waza},
};
static const char* const kWinPartyLuigiName[PORT_SL_FRIENDS] = {
    NULL,
    "pc_lp_party_name1",
    "pc_lp_party_name2",
    "pc_lp_party_name3",
    "pc_lp_party_name4",
    "pc_lp_party_name5",
    "pc_lp_party_name6"};
static const char* const kWinPartyLuigiHelp[PORT_SL_FRIENDS] = {
    NULL,
    "pc_lp_party_help1",
    "pc_lp_party_help2",
    "pc_lp_party_help3",
    "pc_lp_party_help4",
    "pc_lp_party_help5",
    "pc_lp_party_help6"};
static WindowPartyDt sWinPartyDtLive[7];
static s32 sWinPartyDtDepth;
#ifdef TTYD_BACKEND_AURORA
void portSlSetMessage(const char* tag, const char* text); /* luigi_partners_pc.c */
#endif

/* the Luigi's partner whose host is partyId (worn or not), else NULL */
static const PortSlFriend* winPartyFriendOf(s32 partyId) {
    s32 id;
    for (id = 1; id < PORT_SL_FRIENDS; id++) {
        const PortSlFriend* f = portSlGetFriend(id);
        if (f != NULL && f->partyId == partyId) {
            return f;
        }
    }
    return NULL;
}

/* the member's Luigi's partner (his members.h id 29..34) when Luigi's partners' page is up, else NULL (Patty: NULL
 * until his own code registers him; his model and moves come with it) */
static const PortSlFriend* winPartyLuigiOf(s32 m) {
    return winPartyLuigiPage() && portMemberLuigi(m) > 0 ? portSlGetFriend(portMemberLuigi(m)) : NULL;
}

/* the rows as the page shows them (from the game's, kept at winPartyDtIn) */
static void winPartyDtApply(void) {
    static s32 sTagsSet;
    s32 i;
    if (sWinPartyDtDepth <= 0) {
        return;
    }
    for (i = 0; i < 7; i++) {
        const PortSlFriend* f = winPartyFriendOf(sWinPartyDtLive[i].partyId);
        if (f == NULL || f->id <= 0 || f->id >= PORT_SL_FRIENDS) {
            continue;
        }
        winPartyDt[i] = sWinPartyDtLive[i];
        if (winPartyLuigiPage()) {
#ifdef TTYD_BACKEND_AURORA
            if (!(sTagsSet & PORT_SL_BIT(f->id))) {
                sTagsSet |= PORT_SL_BIT(f->id);
                portSlSetMessage(kWinPartyLuigiName[f->id], f->name);
                if (f->menuText != NULL) {
                    portSlSetMessage(kWinPartyLuigiHelp[f->id], f->menuText);
                }
            }
#endif
            winPartyDt[i].name = kWinPartyLuigiName[f->id];
            winPartyDt[i].msg = f->menuText != NULL ? kWinPartyLuigiHelp[f->id] : winPartyDt[i].msg;
            winPartyDt[i].poseName = f->model;
            winPartyDt[i].animName = f->menuPose != NULL ? f->menuPose : "S_1";
            if (f->menuMoves != NULL) {
                winPartyDt[i].waza = f->menuMoves;
            }
        } else if (portSlFriendInSlot(f->partyId) != NULL) {
            winPartyDt[i].poseName = kWinPartyHostDt[i].poseName;
            winPartyDt[i].animName = kWinPartyHostDt[i].animName;
            winPartyDt[i].waza = kWinPartyHostDt[i].waza;
#ifdef PORT_MODS
            {
                /* (her words under a tag of the page's: the help box looks its tag up as it draws, after the page's
                   own-looks have ended) */
                static const char* sHostText[7];
                static const char* const kOwnHelp[7] = {"pc_party_own_help1", "pc_party_own_help2", "pc_party_own_help3",
                                                        "pc_party_own_help4", "pc_party_own_help5", "pc_party_own_help6",
                                                        "pc_party_own_help7"};
                const int was = portMemberOwnLooks(1);
                const char* text = msgSearch(sWinPartyDtLive[i].msg);
                portMemberOwnLooks(was);
                if (text != NULL && text != sHostText[i] && portModsSetMessage(kOwnHelp[i], text)) {
                    sHostText[i] = text;
                }
                if (sHostText[i] != NULL) {
                    winPartyDt[i].msg = kOwnHelp[i];
                }
            }
#endif
        }
    }
}

static void winPartyDtIn(void) {
    if (sWinPartyDtDepth++ == 0) {
        memcpy(sWinPartyDtLive, winPartyDt, sizeof(sWinPartyDtLive));
    }
    winPartyDtApply();
}

static void winPartyDtOut(void) {
    s32 i;
    if (--sWinPartyDtDepth > 0) {
        return;
    }
    sWinPartyDtDepth = 0;
    for (i = 0; i < 7; i++) {
        if (winPartyFriendOf(sWinPartyDtLive[i].partyId) != NULL) {
            winPartyDt[i] = sWinPartyDtLive[i]; /* (the others' as the page left them: Yoshi's name icon) */
        }
    }
}

/* Y's next look on the partner in front: none on any page. Each game's partners are on their own page and picked
 * there with A (Swap Partners): a look worn in a TTYD partner's place was another game's partner (the Thousand-Year
 * Door's page), and on Paper Mario 64's or a Pixls page it was another partner sharing the engine (Y on Bow put
 * Sushie on). The partners' own looks (colours, character packs) are the Wardrobe's, the Thousand-Year Door page's
 * Looks key. So Y's hint is never drawn, and Y says no. -1 none */
static int winPartyLookNext(const WindowWork* wp) {
    (void)wp;
    return -1;
}
#endif

static s32 winPartyPageMembers(s32 page, s32 out[8]) {
    const PouchData* pouch = pouchGetPtr();
    s32 n = 0, i;
    if (pouch == NULL) {
        return 0;
    }
    if (page == WIN_PARTY_PAGE_TTYD) {
        for (i = 0; i < 7; i++) {
            s32 id = winPartyDt[i].partyId;
            if ((pouch->partyData[id].flags & POUCH_PARTY_FLAG_JOINED) && !portMemberStandIn(id)) {
                out[n++] = id;
            }
        }
    } else if (page == WIN_PARTY_PAGE_LUIGI && portLuigiPartnersSetting() > 0) {
        /* Luigi's partners who have joined (members 29..34, in the table's order; their own HP and rank) */
        for (i = PORT_MEMBER_LUIGI_FIRST; i < PORT_MEMBER_COUNT && n < 8; i++) {
            if (portMemberJoined(i)) {
                out[n++] = i;
            }
        }
    } else if (page == WIN_PARTY_PAGE_PM64 && portPm64PartnersActive()) {
        for (i = PORT_MEMBER_PM64_FIRST; i < PORT_MEMBER_PIXL_FIRST && n < 8; i++) {
            if (portMemberJoined(i)) {
                out[n++] = i;
            }
        }
    } else if (page == WIN_PARTY_PAGE_PIXL1 && portSpmPixlPartyOn()) {
        for (i = PORT_MEMBER_PIXL_FIRST; i < PORT_MEMBER_PIXL_FIRST + 7 && n < 8; i++) {
            if (portMemberJoined(i)) {
                out[n++] = i;
            }
        }
    } else if (page == WIN_PARTY_PAGE_PIXL2 && portSpmPixlPartyOn()) {
        for (i = PORT_MEMBER_PIXL_FIRST + 7; i < PORT_MEMBER_LUIGI_FIRST && n < 8; i++) {
            if (portMemberJoined(i)) {
                out[n++] = i;
            }
        }
    }
    return n;
}

static void winPartyRefreshVisiblePages(void) {
    s32 p, tmp[8];
    sVisiblePageCount = 0;
    for (p = 0; p < WIN_PARTY_PAGE_COUNT; p++) {
        if (winPartyGameLinked(winPartyPageGame(p)) && winPartyPageMembers(p, tmp) > 0) {
            sVisiblePages[sVisiblePageCount++] = p;
        }
    }
}

static void winPartyLoadPage(WindowWork* wp, s32 page) {
    s32 members[8], count, i, j, k;
#ifdef TARGET_PC
    /* (who is out in the field, whichever page this is called from: the cursor starts on them) */
    const int ownWas = portMemberOwnLooks(0);
    s32 outMember = portMemberOut();
#else
    s32 outMember = portMemberOut();
#endif
    const char* poseName;
    const char* animName;
#ifdef TARGET_PC
    portMemberOwnLooks(ownWas);
#endif

    if (sKerstiPose >= 0) {
        portSsKerstiMenuClose(sKerstiPose);
        sKerstiPose = -1;
    }
    if (page == WIN_PARTY_PAGE_SS) {
        /* Sticker Star's: Kersti alone; a page with someone on it stays loaded under it (the one shown before, else
           the first: the Thousand-Year Door's may have nobody yet while another game's partners are shown). The
           page and its window keep their partners: B, Start and the strip as on any page */
        s32 under = sPartyPage != WIN_PARTY_PAGE_SS ? sPartyPage : sSsUnder, v;
        for (v = 0; v < sVisiblePageCount && sVisiblePages[v] != under; v++) {
        }
        if (v >= sVisiblePageCount) {
            under = sVisiblePageCount > 0 ? sVisiblePages[0] : WIN_PARTY_PAGE_TTYD;
        }
        winPartyLoadPage(wp, under);
        sSsUnder = under;
        sPartyPage = WIN_PARTY_PAGE_SS;
        sKerstiPose = portSsKerstiMenuOpen();
        return;
    }
    for (i = 0; i < wp->party.count; i++) {
        if (wp->party.poseIds[i] != -1) {
            portSpmPixlMenuClose(wp->party.poseIds[i]);
            animPoseRelease(wp->party.poseIds[i]);
            wp->party.poseIds[i] = -1;
        }
    }
    wp->party.count = 0;
    sPartyPage = page;
#ifdef TARGET_PC
    winPartyDtApply(); /* (the page's models in the rows: Luigi's partners on theirs, the partners themselves here) */
#endif
    count = winPartyPageMembers(page, members);
    for (k = 0; k < count; k++) {
        const s32 m = members[k];
        const s32 eng = portMemberEngine(m);
        for (i = 0; i < 7; i++) {
            if (winPartyDt[i].partyId == eng) {
                break;
            }
        }
        if (i >= 7) {
            continue;
        }
        if (wp->flags & WIN_FLAG_8BIT_MARIO) {
            poseName = winPartyDt[i].poseName2;
            switch (pouchGetPartyColor(4)) {
                case 0: animName = "R_5"; break;
                case 1: animName = "R_6"; break;
                case 2: animName = "R_7"; break;
                case 3: animName = "R_8"; break;
                case 4: animName = "R_9"; break;
                case 5: animName = "R_10"; break;
                case 6:
                default: animName = "R_11"; break;
            }
        } else if (eng == 4 && m < PORT_MEMBER_LUIGI_FIRST) {
            switch (pouchGetPartyColor(4)) {
                case 0: poseName = "EFF_m_yoshi"; break;
                case 1: poseName = "EFF_m_yoshi2"; break;
                case 2: poseName = "EFF_m_yoshi3"; break;
                case 3: poseName = "EFF_m_yoshi4"; break;
                case 4: poseName = "EFF_m_yoshi5"; break;
                case 5: poseName = "EFF_m_yoshi6"; break;
                case 6:
                default: poseName = "EFF_m_yoshi7"; break;
            }
            animName = "W_1";
        } else {
            poseName = winPartyDt[i].poseName;
            animName = winPartyDt[i].animName;
        }
        wp->party.poseIds[wp->party.count] = animPoseEntry(poseName, 0);
        animPoseSetAnim(wp->party.poseIds[wp->party.count], animName, 1);
        animPoseSetMaterialFlagOn(wp->party.poseIds[wp->party.count],
                                  ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
        wp->party.partyIds[wp->party.count] = eng;
        sPageMembers[wp->party.count] = m;
        if (m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_LUIGI_FIRST) {
            portSpmPixlMenuOpenFor(wp->party.poseIds[wp->party.count], portMemberPixl(m));
        }
        wp->party.count++;
    }

    wp->party.cursor = 0;
    for (j = 0; j < wp->party.count; j++) {
        if (sPageMembers[j] == outMember && winPartyShownWorn(outMember)) {
            wp->party.cursor = j;
            break;
        }
    }
    for (i = 0; i < WIN_PARTY_DT_SCAN; i++) {
        if (wp->party.count > 0 && wp->party.partyIds[wp->party.cursor] == winPartyDt[i].partyId) {
            wp->party.dtIdx = i;
            break;
        }
    }
    wp->party.openCursor = (wp->party.count > 0 && winPartyShownWorn(sPageMembers[wp->party.cursor]) &&
                            portMemberEngine(sPageMembers[wp->party.cursor]) ==
                                portAloneCurrent(!marioBgmodeChk() ? marioGetParty() : marioGetPtr()->prevPartyMemberId[0]))
                               ? wp->party.cursor
                               : -1;
    if (wp->party.count > 0) {
        wp->party.angle = wp->party.angleTarget = 360.0f / wp->party.count * wp->party.cursor;
    } else {
        wp->party.angle = wp->party.angleTarget = 0.0f;
    }
}

/* a member's own moves (0: none of its own, e.g. a Pixl with "Pixl moves" TTYD: its host partner's list, as in
   battle, battle_seq_command.c) */
static s32 winPartyMemberMoveCount(const WindowWork* wp) {
    const s32 m = winPartyCurMember(wp);
    struct BattleWeapon* w[8];
    return m > 7 ? portMemberMoves(m, portMemberRank(m), w, NULL, 8) : 0;
}

static s32 winPartyWazaCount(const WindowWork* wp) {
    const s32 n = winPartyMemberMoveCount(wp);
    return n > 0 ? n : WAZA_ROWS(wp);
}

static BattleWeapon* winPartyWazaAt(const WindowWork* wp, s32 i, const char** outName) {
    const s32 m = winPartyCurMember(wp);
    if (m > 7 && winPartyMemberMoveCount(wp) > 0) {
        struct BattleWeapon* w[8];
        const char* names[8];
        int n = portMemberMoves(m, portMemberRank(m), w, names, 8);
        if (i >= 0 && i < n) {
            if (outName != NULL) {
                *outName = (names[i] != NULL && names[i][0] != '\0') ? names[i] : msgSearch(w[i]->name);
            }
            return w[i];
        }
        if (outName != NULL) {
            *outName = "";
        }
        return NULL;
    }
    {
        BattleWeapon* w = WAZA_AT(&winPartyDt[wp->party.dtIdx], i);
        if (outName != NULL) {
            *outName = msgSearch(w->name);
        }
        return w;
    }
}

void PORT_HOOKABLE(winPartyInit)(WindowWork* wp) {
    s32 i, outMember, initPage;
#ifdef TARGET_PC
    winPartyDtIn();
#endif
    sGameTabsUp = 0;
    winPartyRefreshVisiblePages();
    outMember = portMemberOut();
    initPage = sVisiblePageCount > 0 ? sVisiblePages[0] : WIN_PARTY_PAGE_TTYD;
    sLuigiCard = 0;
    if (outMember >= PORT_MEMBER_LUIGI_FIRST) {
        initPage = WIN_PARTY_PAGE_LUIGI; /* (Luigi's partner out: his page) */
    } else if (outMember >= PORT_MEMBER_PM64_FIRST && outMember < PORT_MEMBER_PIXL_FIRST) {
        initPage = WIN_PARTY_PAGE_PM64;
    } else if (outMember >= PORT_MEMBER_PIXL_FIRST + 7) {
        initPage = WIN_PARTY_PAGE_PIXL2;
    } else if (outMember >= PORT_MEMBER_PIXL_FIRST) {
        initPage = WIN_PARTY_PAGE_PIXL1;
    }
    for (i = 0; i < sVisiblePageCount; i++) {
        if (sVisiblePages[i] == initPage) {
            break;
        }
    }
    if (i >= sVisiblePageCount && sVisiblePageCount > 0) {
        initPage = sVisiblePages[0];
    }
    wp->party.count = 0;
    for (i = 0; i < 8; i++) {
        wp->party.poseIds[i] = -1;
    }
    winPartyLoadPage(wp, initPage);
    wp->party.mode = 0;
    wp->party.wazaCount = WAZA_COUNT(&winPartyDt[wp->party.dtIdx]);
    switch (pouchGetPartyColor(4)) {
        case 0:
            winPartyDt[3].nameMsgId = ICON_158;
            break;
        case 1:
            winPartyDt[3].nameMsgId = ICON_159;
            break;
        case 2:
            winPartyDt[3].nameMsgId = ICON_15A;
            break;
        case 3:
            winPartyDt[3].nameMsgId = ICON_15B;
            break;
        case 4:
            winPartyDt[3].nameMsgId = ICON_15C;
            break;
        case 5:
            winPartyDt[3].nameMsgId = ICON_15D;
            break;
        case 6:
        default:
            winPartyDt[3].nameMsgId = ICON_15E;
            break;
    }
#ifdef TARGET_PC
    winPartyDtOut();
#endif
}

#ifdef TARGET_PC
static const char* winPartyHelpMsg(WindowWork* wp) {
    const s32 m = winPartyCurMember(wp);
    const char* own = NULL;
    /* the member on the page's own (a partner browsed, whoever is worn in its place: the worn one's read Ms. Mowz's
       bio on Goombario's page); on the Thousand-Year Door's page the TTYD partner's own, whoever is worn in that
       place (each game's partners on its own page) */
    if (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_PIXL_FIRST) {
        own = portPm64PartyHelpFor(portMemberPm64(m));
    } else if (m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_LUIGI_FIRST) {
        own = portSpmPixlPartyHelpFor(portMemberPixl(m));
    } else if (m >= PORT_MEMBER_LUIGI_FIRST) {
        own = portLuigiPartyHelpFor(portMemberLuigi(m)); /* (his own, translated; NULL: the row's help tag) */
    }
    return own != NULL ? own : winPartyDt[wp->party.dtIdx].msg;
}

/* the name bar's name: the member's (a character pack's); on the Thousand-Year Door's page the TTYD partner's alone
 * (no "Vivian - Bow": another game's partner worn in the place is on its own page) */
static const char* winPartyNameOf(s32 m) {
    const PortSlFriend* f = winPartyLuigiOf(m);
    const char* name = portMemberGameName(m);
    if (f != NULL) {
        return msgSearch(kWinPartyLuigiName[f->id]); /* (Luigi's partner on his page: his own name) */
    }
    if (m >= PORT_MEMBER_LUIGI_FIRST) {
        return name; /* (Patty before his own code: the member's name) */
    }
    if (m >= 1 && m <= 7 && portSkinMenuName(m) != NULL) {
        name = portSkinMenuName(m);
    }
    return name;
}
#else
#define winPartyHelpMsg(wp) (winPartyDt[(wp)->party.dtIdx].msg)
#endif

#ifdef TTYD_BACKEND_AURORA
/* Remake menus and windows: the Party page in the remake's layout (below, winPartyDispRemake) */
static int winPartyRemakeWaza(f32* y, f32* step, f32* x, f32* width);
static int winPartyRemakeHand(f32* x, f32* y);
/* the page's two keys of Paper Cut's, the game's switch and "Looks..." (below, with winPartyS3Key) */
static void winPartyS3Reset(void);
#endif
/**
 * Run from win_root.c each time the Party window comes to the front:
 * snaps the partner carousel to the cursor and shows the partner's help text.
 */
void PORT_HOOKABLE(winPartyInit2)(WindowWork* wp) {
#ifdef TARGET_PC
    const int ownWas = portMemberOwnLooks(winPartyOwnPage()); /* (the page's words for its partner: winPartyMain's) */
    winPartyDtIn();
#endif
    wp->party.angle = wp->party.angleTarget =
        wp->party.count > 0 ? 360.0f / wp->party.count * wp->party.cursor : 0.0f; /* (nobody loaded: no wheel) */
    wp->party.mode = 0;
    wp->helpTgtX = -200.0f;
    wp->helpTgtY = 20.0f + WIN_PARTY_WHEEL_DY;
#ifdef TTYD_BACKEND_AURORA
    winPartyRemakeHand(&wp->helpTgtX, &wp->helpTgtY);
    winPartyS3Reset();
#endif
    winMsgEntry(wp, 0, winPartyHelpMsg(wp), 0);
#ifdef TARGET_PC
    winPartyDtOut();
    portMemberOwnLooks(ownWas);
#endif
}

/** Frees the partner models loaded by winPartyInit. */
void PORT_HOOKABLE(winPartyExit)(WindowWork* wp) {
    s32 i;
#ifdef TARGET_PC
    if (sKerstiPose >= 0) {
        portSsKerstiMenuClose(sKerstiPose);
        sKerstiPose = -1;
    }
#endif

    for (i = 0; i < wp->party.count; i++) {
        if (wp->party.poseIds[i] != -1) {
#ifdef TARGET_PC
            portSpmPixlMenuClose(wp->party.poseIds[i]);
#endif
            animPoseRelease(wp->party.poseIds[i]);
        }
    }
}

#ifdef TARGET_PC
#include "port/companion_menu.h"
#include "port/ui_kit.h" /* portUiTouchOn: the touch row's words */
#include <math.h>
#include <stdlib.h>

/* The looks row ("How do I get Pixl partners? Why is it so hard to figure out?"): under Swap
 * Partners, every look the chosen partner's place has (portPartnerLooks: the partner itself, the Paper Mario 64
 * partners met on it, its Pixls), each by name, the one worn in red; with a Pixl in it, "Pixls:" before them. Y
 * puts on the next, as before; a click or tap on a name puts that one on, on the row's label the next
 * (winPartyMouse). Each name's box is kept from the drawing for the mouse's next frame. */
/* Its text never shrinks: what doesn't fit is paged, an arrow at the row's end
 * to the next page (round to the first), and every tap target (a name, the arrow; the label is words only) is a slot
 * at least the screen's 9 mm wide (PORT_UI_TOUCH_MM, measured through portUiHitRect), so a phone gets fewer names a
 * page, never smaller ones. The page follows the look worn (Y, a tap) until the arrow turns it. */
#define WIN_PARTY_LOOKS 12
enum { LOOK_ITEM_NAME, LOOK_ITEM_LABEL, LOOK_ITEM_NEXT };
static s32 sLooksRowCount; /* items on the row as drawn last (0: no row) */
static s32 sLooksRowKind[WIN_PARTY_LOOKS + 2], sLooksRowLook[WIN_PARTY_LOOKS + 2], sLooksRowAt[WIN_PARTY_LOOKS + 2];
static f32 sLooksRowX0[WIN_PARTY_LOOKS + 2], sLooksRowX1[WIN_PARTY_LOOKS + 2];
static f32 sLooksRowMid, sLooksRowHalf; /* the row's middle (y) and its targets' half height */
static s32 sLooksPageHost, sLooksPageWorn, sLooksPage, sLooksPages;

#if 0
/* 9 mm of the screen in the game's 2D units (0 before a window) */
static f32 winPartyTapUnits(void) {
    float big[4], small[4];
    f32 perUnit, u;
    if (!portUiHitRect(0.0f, 0.0f, 200.0f, 200.0f, big) || !portUiHitRect(0.0f, 0.0f, 1.0f, 1.0f, small) ||
        big[2] <= big[0]) {
        return 0.0f;
    }
    perUnit = (big[2] - big[0]) / 200.0f;
    u = (small[2] - small[0]) / perUnit;
    u = u > 120.0f ? 120.0f : u;
    {
        static s32 sSaid = -1;
        if (sSaid != (s32)u) {
            sSaid = (s32)u;
            /* (not "[pixl]": the row is there for the Paper Mario 64 partners too, with the Pixls off) */
            printf("[party] the looks row's tap targets at least %d units (9 mm)\n", (int)u);
            fflush(stdout);
        }
    }
    return u;
}

/* The row, its text at scale s from its left edge left (room wide), its letters' top at top */
static void winPartyLooksRow(WindowWork* wp, f32 left, f32 top, f32 room, f32 s, GXColor black, GXColor kWorn) {
    const s32 id = wp->party.partyIds[wp->party.cursor];
    const int now = portPartnerLookNow(id), touch = portUiTouchOn();
    int looks[PORT_LOOKS_MAX], n = portPartnerLooks(id, looks, PORT_LOOKS_MAX), k, pixls = 0, worn = 0;
    s32 first[WIN_PARTY_LOOKS + 1], pages = 0, p, items = 0;
    const char* head;
    const f32 gap = 12.0f * s, tap = winPartyTapUnits(), arrow = tap > 22.0f ? tap : 22.0f;
    f32 slot[WIN_PARTY_LOOKS], headW, at, used;
    sLooksRowCount = 0;
    if (n > WIN_PARTY_LOOKS) {
        n = WIN_PARTY_LOOKS;
    }
    for (k = 0; k < n; k++) {
        pixls |= looks[k] > PORT_LOOK_PIXL;
        worn = looks[k] == now ? k : worn;
    }
    /* the row's label: the button (none by touch: the names are what's tapped) and, with Pixls, the set's name */
    head = touch ? (pixls ? portTrGame("Pixls:") : "") : (pixls ? portTrGame("{Y} Pixls:") : "{Y}");
    winFontInit();
    headW = head[0] != '\0' ? FontGetMessageWidth(head) * s + gap : 0.0f; /* (words only: Y is the button) */
    for (k = 0; k < n; k++) {
        slot[k] = FontGetMessageWidth(portPartnerLookName(id, looks[k])) * s + gap;
        slot[k] = slot[k] < tap ? tap : slot[k];
    }
    /* the pages: as many whole names as fit, with the arrow's slot when there is more than one page */
    used = 0.0f;
    for (k = 0; k < n; k++) {
        used += slot[k];
    }
    first[pages++] = 0;
    if (headW + used > room) {
        used = 0.0f;
        for (k = 0; k < n; k++) {
            if (used > 0.0f && headW + used + slot[k] + arrow > room) {
                first[pages++] = k;
                used = 0.0f;
            }
            used += slot[k];
        }
    }
    first[pages] = n;
    /* the page: the worn look's, until the arrow turns it (a new partner or another look worn: the worn's again) */
    if (sLooksPageHost != id || sLooksPageWorn != now || sLooksPage >= pages || sLooksPages != pages) {
        sLooksPageHost = id;
        sLooksPageWorn = now;
        sLooksPages = pages;
        for (p = 0; p < pages; p++) {
            if (worn >= first[p] && worn < first[p + 1]) {
                sLooksPage = p;
            }
        }
    }
    p = sLooksPage;
    used = headW + (pages > 1 ? arrow : 0.0f);
    for (k = first[p]; k < first[p + 1]; k++) {
        used += slot[k];
    }
    at = left + (room - used) * 0.5f; /* (centred in its room) */
    sLooksRowMid = top - 24.0f * s * 0.5f;
    sLooksRowHalf = (tap > 26.0f ? tap : 26.0f) * 0.5f;
    if (head[0] != '\0') {
        winFontSet((Vec){at, top, 0.0f}, (Vec){s, s, s}, black, "%s", head);
        at += headW;
    }
    for (k = first[p]; k < first[p + 1]; k++) {
        const char* name = portPartnerLookName(id, looks[k]);
        const f32 w = FontGetMessageWidth(name) * s;
        winFontSet((Vec){at + (slot[k] - w) * 0.5f, top, 0.0f}, (Vec){s, s, s}, looks[k] == now ? kWorn : black, "%s",
                   name);
        sLooksRowKind[items] = LOOK_ITEM_NAME;
        sLooksRowLook[items] = looks[k];
        sLooksRowAt[items] = k;
        sLooksRowX0[items] = at;
        sLooksRowX1[items] = at + slot[k];
        items++;
        at += slot[k];
    }
    if (pages > 1) {
        /* the menu's own pink arrow (the wheel's), pointing on */
        winTexInit(*wp->res->data);
        winTexSet(0xC0, (Vec){at + arrow * 0.5f, sLooksRowMid, 0.0f}, (Vec){0.5f, 0.5f, 0.5f},
                  (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        sLooksRowKind[items] = LOOK_ITEM_NEXT;
        sLooksRowX0[items] = at;
        sLooksRowX1[items] = at + arrow;
        items++;
    }
    sLooksRowCount = items;
}
#endif

/* tests (flows_pc.c "hint:swap"): the swap plate's middle while it shows (Swap Partners, or Go Alone) */
int portPartySwapAt(float* gx, float* gy) {
    if (!sSwapBtnValid) {
        return 0;
    }
    *gx = (sSwapBtnX0 + sSwapBtnX1) * 0.5f;
    *gy = (sSwapBtnY0 + sSwapBtnY1) * 0.5f;
    return 1;
}

/* k: look k (from 0, its place in the whole row, on the page shown), -1 the label, -2 the next page's arrow */
int portPartyLookAt(int k, float* gx, float* gy) {
    s32 i;
    for (i = 0; i < sLooksRowCount; i++) {
        if ((k >= 0 && sLooksRowKind[i] == LOOK_ITEM_NAME && sLooksRowAt[i] == k) ||
            (k == -1 && sLooksRowKind[i] == LOOK_ITEM_LABEL) || (k == -2 && sLooksRowKind[i] == LOOK_ITEM_NEXT)) {
            *gx = (sLooksRowX0[i] + sLooksRowX1[i]) * 0.5f;
            *gy = sLooksRowMid;
            return 1;
        }
    }
    return 0; /* (no row up, or not on the page shown) */
}

/* a click or tap on the looks row: the look under it put on, the arrow's next page, the label's next look (Y);
   1 if it was on the row */
static int winPartyLooksTap(WindowWork* wp, f32 gx, f32 gy) {
    const s32 id = wp->party.partyIds[wp->party.cursor];
    s32 k;
    if (sLooksRowCount <= 0 || gy > sLooksRowMid + sLooksRowHalf || gy < sLooksRowMid - sLooksRowHalf) {
        return 0;
    }
    for (k = 0; k < sLooksRowCount; k++) {
        if (gx < sLooksRowX0[k] || gx >= sLooksRowX1[k]) {
            continue;
        }
        if (sLooksRowKind[k] == LOOK_ITEM_LABEL) {
            wp->buttonTrg |= PAD_BUTTON_Y; /* (the label: the next, as Y) */
        } else if (sLooksRowKind[k] == LOOK_ITEM_NEXT) {
            sLooksPage = (sLooksPage + 1) % (sLooksPages > 0 ? sLooksPages : 1);
            printf("[pixl] Party tab: the looks row's page %d of %d\n", (int)sLooksPage + 1, (int)sLooksPages);
            fflush(stdout);
            psndSFXOn((const char*)0x209D6);
        } else if (sLooksRowLook[k] != portPartnerLookNow(id)) {
            portPartnerLookWear(id, sLooksRowLook[k]);
            portSpmPixlMenuOpen(wp->party.poseIds[wp->party.cursor], id);
            sLooksPageWorn = portPartnerLookNow(id); /* (the page stays where the tap was) */
            /* (tagged by the look: a Pixl's line [pixl], a PM64 partner's [pm64], as the tests read them) */
            printf("[%s] Party tab: %s in %d's place (the looks row)\n",
                   sLooksRowLook[k] > PORT_LOOK_PIXL ? "pixl" : "pm64", portPartnerLookName(id, sLooksRowLook[k]),
                   (int)id);
            fflush(stdout);
            psndSFXOn((const char*)0x209D6);
        }
        return 1;
    }
    return 0;
}
/**
 * The mouse and touch on the partners' wheel (winPartyDisp's ring: 80 about (x - 140, y + 20), the cursor's
 * partner in front): a click on a partner turns the wheel to it (where the wheel is going: a click while it
 * turns), a click on the one in front is A. (Not the second screen's tap carried into the page: the wheel
 * turns under it.)
 */
static void winPartyMouse(WindowWork* wp) {
    f32 gx;
    f32 gy;
    f32 cx;
    f32 cy;
    f32 best = 1.0e9f;
    s32 i;
    s32 pick = -1;
    const int kind = portMenuPoint(&gx, &gy);
    /* a finger's tap on the wheel carried in from the tabs (win_root.c's winRootMouse): its first frame only (the
       wheel then turns under it), and only a turn to its partner, never A (a second tap chooses, as on any page) */
    static int sTookCarry;
    const int carried = kind == 2 && portMenuCarryingTap();

    if (!carried) {
        sTookCarry = 0;
    } else if (sTookCarry) {
        return;
    } else {
        sTookCarry = 1;
    }
    if ((kind != 1 && !carried) || wp->menu[0].id != 1 || wp->party.count <= 0) {
        return;
    }
    if (kind == 1 && !carried && winPartyLooksTap(wp, gx, gy)) {
        return; /* (the looks row under Swap Partners: a look's name, or its label for the next) */
    }
    if (kind == 1 && !carried && sSwapBtnValid && gx >= sSwapBtnX0 && gx <= sSwapBtnX1 && gy >= sSwapBtnY0 &&
        gy <= sSwapBtnY1) {
        wp->buttonTrg |= PAD_BUTTON_A;
        return;
    }
    if (kind == 1 && !carried && sYHintValid && gx >= sYHintX0 && gx <= sYHintX1 && gy >= sYHintY0 &&
        gy <= sYHintY1) {
        wp->buttonTrg |= PAD_BUTTON_Y; /* (the "{Y} Next Look" hint) */
        return;
    }
    cx = wp->menu[0].x - 140.0f;
    cy = wp->menu[0].y + 20.0f + WIN_PARTY_WHEEL_DY;
    if (gx < cx - 130.0f || gx > cx + 130.0f || gy < cy - 60.0f || gy > cy + 100.0f) {
        return;
    }
    for (i = 0; i < wp->party.count; i++) {
        const f32 a = 0.017453292f * ((360.0f / wp->party.count) * (i - wp->party.cursor));
        const f32 front = (f32)cos(a);
        const f32 d = (f32)fabs(gx - (cx + 80.0f * WIN_PARTY_WHEEL_RX(wp->party.count) * (f32)sin(a))) -
                      12.0f * front; /* (the nearer one first) */
        if (front > -0.6f && d < best) {
            best = d;
            pick = i;
        }
    }
    if (pick < 0) {
        return;
    }
    if (pick == wp->party.cursor) {
        if (!carried) {
            wp->buttonTrg |= PAD_BUTTON_A;
        }
        return;
    }
    wp->party.cursor = pick;
    wp->party.angleTarget = 360.0f / wp->party.count * pick;
    while (wp->party.angle - wp->party.angleTarget > 180.0f) { /* (the short way round) */
        wp->party.angle -= 360.0f;
    }
    while (wp->party.angleTarget - wp->party.angle > 180.0f) {
        wp->party.angle += 360.0f;
    }
    psndSFXOn((const char*)0x209D6);
    for (i = 0; i < WIN_PARTY_DT_SCAN; i++) {
        if (wp->party.partyIds[pick] == winPartyDt[i].partyId) {
            wp->party.dtIdx = i;
            break;
        }
    }
    if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests) */
        printf("[menu] the partners' wheel turned to %d (partner %d)\n", (int)pick, (int)wp->party.partyIds[pick]);
        fflush(stdout);
    }
}
#endif

#ifdef TARGET_PC
/* --- the games' strip's stops and moves ---
 * Its stops in order: each game's pages, and a game with nobody on the page (its switch off, its game not linked,
 * nobody met yet) as its card (WIN_PARTY_CARD + the game: its switch over the page, the game's name over it;
 * port/include/port/gametabs3.h). So L and R, the keys and the wheel reach every game's switch, as a click or a tap on
 * its tab does. */
#ifdef TTYD_BACKEND_AURORA
#include "port/gametabs3.h"
#include "port/menu3.h"
#endif
#define WIN_PARTY_CARD 100

static s32 winPartyStops(s32 out[8]) {
    s32 n = 0, g, o, i, any;
    for (o = 0; o < WIN_PARTY_GAME_COUNT; o++) {
        g = kWinPartyGameOrder[o];
        if (!winPartyGameLinked(g)) {
            continue; /* (no tab: nothing of it to turn to) */
        }
        if (g == WIN_PARTY_GAME_SS) {
            if (n < 8) {
                out[n++] = WIN_PARTY_PAGE_SS; /* (Kersti's page: always a page, her switch on it) */
            }
            continue;
        }
        any = 0;
        for (i = 0; i < sVisiblePageCount && n < 8; i++) {
            if (winPartyPageGame(sVisiblePages[i]) == g) {
                out[n++] = sVisiblePages[i];
                any = 1;
            }
        }
        /* (Luigi's partners, nobody joined: their own card, with Show me; shown with their setting on) */
        if (!any && g == WIN_PARTY_GAME_LUIGI && n < 8) {
            out[n++] = WIN_PARTY_CARD + g;
        }
#ifdef TTYD_BACKEND_AURORA
        if (!any && g != WIN_PARTY_GAME_TTYD && g != WIN_PARTY_GAME_LUIGI && n < 8) {
            out[n++] = WIN_PARTY_CARD + g;
        }
#else
        (void)any;
#endif
    }
    return n;
}

/* the game whose card is up, else -1 */
static s32 winPartyCardGame(void) {
    if (sLuigiCard) {
        return WIN_PARTY_GAME_LUIGI;
    }
#ifdef TTYD_BACKEND_AURORA
    const int up = portTab3ListUp();
    if (up >= PORT_TAB3_LIST_GAME_TTYD && up <= PORT_TAB3_LIST_GAME_SPM) {
        return up - PORT_TAB3_LIST_GAME_TTYD;
    }
#endif
    return -1;
}

/* the game the strip shows chosen: the card's, else the page's */
static s32 winPartyShownGame(void) {
    const s32 card = winPartyCardGame();
    return card >= 0 ? card : winPartyPageGame(sPartyPage);
}

/* to a stop: a page (a card put away) or a game's card */
static void winPartyGo(WindowWork* wp, s32 stop, const char* how) {
    const s32 card = winPartyCardGame();
    if (stop - WIN_PARTY_CARD == WIN_PARTY_GAME_LUIGI) {
        /* Luigi's partners' card (nobody of them has joined): over the page shown, as the other games' */
        if (card != WIN_PARTY_GAME_LUIGI) {
#ifdef TTYD_BACKEND_AURORA
            if (sPartyPage == WIN_PARTY_PAGE_SS) {
                if (sKerstiPose >= 0) {
                    portSsKerstiMenuClose(sKerstiPose);
                    sKerstiPose = -1;
                }
                sPartyPage = sSsUnder;
            }
            portTab3ListOpen(PORT_TAB3_LIST_NONE);
#endif
            sLuigiCard = 1;
            printf("[member] Party tab: %s card (%s)\n", winPartyGameName(WIN_PARTY_GAME_LUIGI), how);
            fflush(stdout);
            psndSFXOn((const char*)0x209D6);
        }
        return;
    }
    if (stop >= WIN_PARTY_CARD) {
#ifdef TTYD_BACKEND_AURORA
        if (card != stop - WIN_PARTY_CARD) {
            if (sPartyPage == WIN_PARTY_PAGE_SS) {
                /* (from Sticker Star's page: the card over the page under it, Kersti put away, so the card's own
                   keys run and B puts the card away, not the Party tab) */
                if (sKerstiPose >= 0) {
                    portSsKerstiMenuClose(sKerstiPose);
                    sKerstiPose = -1;
                }
                sPartyPage = sSsUnder;
            }
            portTab3ListOpen(PORT_TAB3_LIST_GAME_TTYD + (stop - WIN_PARTY_CARD));
            printf("[member] Party tab: %s's card (%s)\n", winPartyGameName(stop - WIN_PARTY_CARD), how);
            fflush(stdout);
            psndSFXOn((const char*)0x209D6);
        }
#endif
        return;
    }
#ifdef TTYD_BACKEND_AURORA
    if (card >= 0) {
        portTab3ListOpen(PORT_TAB3_LIST_NONE);
    }
#endif
    sLuigiCard = 0;
    if (stop == sPartyPage && card < 0) {
        return;
    }
    if (stop != sPartyPage) {
        winPartyLoadPage(wp, stop);
    }
    printf("[member] Party tab: page %s (%s)\n", winPartyPageTitle(stop), how);
    fflush(stdout);
    psndSFXOn((const char*)0x209D6);
}

/* the stop dir (-1, 1) from this one; 1 when it moved */
static s32 winPartyPageStep(WindowWork* wp, s32 dir, const char* how) {
    s32 stops[8], i, at = -1, next;
    const s32 n = winPartyStops(stops), card = winPartyCardGame();
    const s32 now = card >= 0 ? WIN_PARTY_CARD + card : sPartyPage;
    if (n <= 1) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (stops[i] == now) {
            at = i;
        }
    }
    next = at < 0 ? stops[0] : stops[(at + n + dir) % n];
    if (next == now) {
        return 0;
    }
    winPartyGo(wp, next, how);
    return 1;
}

/* a game's tab clicked or tapped: its first page (on it already: its other page, the Pixls' second); with nobody
 * of it on the page, its card */
static void winPartyGameChosen(WindowWork* wp, s32 game) {
    s32 first = -1, second = -1, i;
    if (game == WIN_PARTY_GAME_SS) {
        winPartyGo(wp, WIN_PARTY_PAGE_SS, "tab");
        return;
    }
    for (i = 0; i < sVisiblePageCount; i++) {
        if (winPartyPageGame(sVisiblePages[i]) == game) {
            if (first < 0) {
                first = sVisiblePages[i];
            } else if (second < 0) {
                second = sVisiblePages[i];
            }
        }
    }
    if (first < 0) {
        if (game == WIN_PARTY_GAME_LUIGI) {
            winPartyGo(wp, WIN_PARTY_CARD + game, "tab"); /* (nobody joined: their card) */
            return;
        }
#ifdef TTYD_BACKEND_AURORA
        if (game != WIN_PARTY_GAME_TTYD && game != WIN_PARTY_GAME_LUIGI) {
            winPartyGo(wp, WIN_PARTY_CARD + game, "tab");
            return;
        }
#endif
        psndSFXOn((const char*)0x20014);
        return;
    }
    winPartyGo(wp,
               winPartyShownGame() != game                                         ? first
               : winPartyCardGame() < 0 && sPartyPage == first && second >= 0 ? second
                                                                                    : first,
               "tab");
}

/* the pages again after a game's switch changed (game: its game): that game's first page when it has one now;
 * else, turned off, its card (the player stays on its tab) over the page shown, or the first page with someone on
 * it (an empty page shut the Party tab) */
static void winPartyReload(WindowWork* wp, s32 game) {
    s32 page, j, mine = -1;
    if (game == WIN_PARTY_GAME_SS) {
        return; /* (Kersti's switch: her page stays, drawn on or off as the setting is) */
    }
    winPartyRefreshVisiblePages();
    page = sVisiblePageCount > 0 ? sVisiblePages[0] : WIN_PARTY_PAGE_TTYD;
    for (j = 0; j < sVisiblePageCount; j++) {
        if (sVisiblePages[j] == sPartyPage) {
            page = sPartyPage;
        }
        if (mine < 0 && winPartyPageGame(sVisiblePages[j]) == game) {
            mine = sVisiblePages[j];
        }
    }
    if (mine >= 0) {
#ifdef TTYD_BACKEND_AURORA
        portTab3ListOpen(PORT_TAB3_LIST_NONE);
#endif
        winPartyLoadPage(wp, mine);
        return;
    }
    winPartyLoadPage(wp, page);
#ifdef TTYD_BACKEND_AURORA
    if (game != WIN_PARTY_GAME_TTYD && winPartyCardGame() != game) {
        portTab3ListOpen(PORT_TAB3_LIST_GAME_TTYD + game);
    }
#endif
}

/* The strip's turns: L and R, the keyboard's Page Up and Page Down or Shift with Left and Right
 * (port/settings/features/pause_subtabs.cpp), the mouse wheel over the strip; 1 when it moved. (Y is the next look
 * on the partner in front: its own button.) */
static s32 winPartyStripTurn(WindowWork* wp) {
    s32 dir = 0;
    const char* how = "pad";
#ifdef TTYD_BACKEND_AURORA
    s32 k;
    portPauseStripHold();
    if (sGameTabsUp && sGameTabCount > 0) {
        portMenuWheelZone(sGameTabX0[0], sPageTabY1 - 5.0f, sGameTabX1[sGameTabCount - 1], sPageTabY0 + 5.0f);
    }
#endif
    if (wp->buttonTrg & PAD_TRIGGER_L) {
        dir = -1;
    } else if (wp->buttonTrg & PAD_TRIGGER_R) {
        dir = 1;
    }
#ifdef TTYD_BACKEND_AURORA
    else if ((k = portPauseSubtabKeyTake()) != 0) {
        dir = k;
        how = "keys";
    } else if ((k = portMenuWheelZoneTake()) != 0) {
        dir = k > 0 ? -1 : 1; /* (the wheel up: the one before) */
        how = "wheel";
    }
    if (portPauseSubtabShiftHeld()) {
        wp->dirRep &= ~(DEMO_STICK_LEFT | DEMO_STICK_RIGHT); /* (Shift with an arrow: the strip's) */
    }
#endif
    return dir != 0 && winPartyPageStep(wp, dir, how);
}
#endif

#ifdef TTYD_BACKEND_AURORA
/* --- Paper Cut's key on the Party page (port/include/port/gametabs3.h; the plan's "meet it there"), one a page:
 * the Thousand-Year Door's "Looks..." (the Wardrobe at the chosen partner's rows; its partners are always here, so
 * no switch), and every other game's switch ("Partners: On", "Pixls: Off", "Kersti: On"; A, a click or a tap turns
 * it, the Settings row's own setter). No "Looks..." there: the Wardrobe has rows for the Thousand-Year Door's
 * partners only (a Pixl's or a Paper Mario 64 partner's looks are the Y's, in their place). Y puts the next look on.
 * Nothing of the page's own moves for it.
 *
 * The game's page: under the games' strip, over the partners' wheel (lowered for it, WIN_PARTY_WHEEL_DY), from the
 * page's left edge toward the HP box (which starts at x - 10). The remake's page: in the strip between the stage and
 * the name bar, from the name's left (the moves' window starts right of the name bar).
 *
 * The hand: up from the wheel onto it (the page had no use for up or down), down back to the wheel; B, Start, X and
 * Y do there what they do on the wheel. */
#include "port/menu3.h"
#include "port/remake_icons.h"
/* the game's page (the page's own units, from its middle) */
#define WIN_PARTY_S3_X (-268.0f)        /* the key's left */
#define WIN_PARTY_S3_TOP 139.0f         /* its top: under the games' strip (162 to 142), over the wheel's far
                                           partners */
#define WIN_PARTY_S3_W 250.0f           /* its most: to the HP box's left edge */
#define WIN_PARTY_S3_SWITCH_LEAST 110.0f /* the game's switch */
#define WIN_PARTY_S3_LOOKS_LEAST 84.0f  /* "Looks..." */
#define WIN_PARTY_S3_LOOKS_MOST 104.0f
/* the remake's page */
#define WIN_PARTY_S3_RM_RISE 9.0f /* the key's foot: this far over the name's box's top (Txt_Name), 2D units */
#define WIN_PARTY_S3_RM_H 19.0f   /* its height */
#define WIN_PARTY_S3_RM_W 226.0f  /* its most: the name bar's width */

static s32 sPartyS3Sel = -1; /* 0: the hand on the page's key; -1 the wheel */

static void winPartyS3Reset(void) {
    sPartyS3Sel = -1;
    portTab3ListOpen(PORT_TAB3_LIST_NONE);
}

/* the page's key: 0 its game's switch, 1 "Looks..." (the Thousand-Year Door's page) */
static s32 winPartyS3Kind(void) {
    return sPartyPage == WIN_PARTY_PAGE_TTYD && !sLuigiCard ? 1 : 0;
}

/* the page has its key: a game's switch, or Looks... while Dress-up is on (off: the game's page as it was) */
static s32 winPartyS3Shown(void) {
    if (sLuigiCard) {
        return 1; /* (Luigi's partners' card: its Show me key) */
    }
    if (sPartyPage == WIN_PARTY_PAGE_LUIGI) {
        return 0; /* (Luigi's partners: no game's switch of theirs here, their setting is the page's way in) */
    }
    return winPartyS3Kind() == 0 || portDressUpOn();
}

/* the key's box (the page unslid: left, top, width, height), its words and (the switch) grey */
static void winPartyS3Key(f32* x, f32* top, f32* kw, f32* kh, const char** t, s32* grey) {
    int g = 0;
    const s32 kind = winPartyS3Kind();
    const char* words = sLuigiCard ? portTrGame("Show me")
                        : kind == 0   ? portTab3GameKey(winPartyPageGame(sPartyPage), NULL, &g)
                                      : portTrGame("Looks...");
    f32 x0, y0, x1, y1, left = WIN_PARTY_S3_X, most = WIN_PARTY_S3_W;
    *top = WIN_PARTY_S3_TOP;
    *kh = PORT_TAB3_KEY_H;
    if (portRemakePartyPageOn() && portRemakeMenuBox(1, "Txt_Name", 0.0f, &x0, &y0, &x1, &y1)) {
        left = x0 < x1 ? x0 : x1;
        most = WIN_PARTY_S3_RM_W;
        *kh = WIN_PARTY_S3_RM_H;
        *top = (y0 > y1 ? y0 : y1) + WIN_PARTY_S3_RM_RISE + WIN_PARTY_S3_RM_H;
    }
    *x = left;
    *kw = kind == 0 ? portTab3KeyWidth(words, WIN_PARTY_S3_SWITCH_LEAST, most)
                    : portTab3KeyWidth(words, WIN_PARTY_S3_LOOKS_LEAST, WIN_PARTY_S3_LOOKS_MOST);
    *t = words;
    if (grey != NULL) {
        *grey = kind == 0 && g;
    }
}

static void winPartyS3Press(WindowWork* wp) {
    /* (the Wardrobe's sections' names, by partner id: port/src/aurora/wardrobe_aurora.c) */
    static const char* const kPartner[8] = {NULL, "Goombella", "Koops", "Bobbery", "Yoshi", "Flurrie", "Vivian", "Ms. Mowz"};
    if (winPartyS3Kind() == 0) {
        /* (its own sound: the setting turned, or why not) */
        const s32 game = winPartyPageGame(sPartyPage);
        if (portTab3GamePress(game)) {
            winPartyReload(wp, game);
        }
    } else {
        const s32 id = wp->party.partyIds[wp->party.cursor];
        const char* name = id >= 1 && id <= 7 ? kPartner[id] : NULL;
        psndSFXOn((const char*)0x20012);
        printf("[s3] party tab: looks -> %s\n", name != NULL ? name : "the Wardrobe");
        fflush(stdout);
        portMenu3OpenWardrobe(name);
    }
}

/* each frame the wheel has the pad: 1 when the key took the frame (the hand on it, a game's card up, a click or
 * tap on it); 0: the wheel's own */
static s32 winPartyS3Main(WindowWork* wp) {
    static const char kLooksNote[] = "Colours and looks for this partner, in the Wardrobe.";
    f32 x, top, kw, kh, gx, gy;
    const char* t;
    const char* help = NULL;
    const s32 card = winPartyCardGame();
    static s32 sSelPage = -1;

    if (sSelPage != sPartyPage) {
        sSelPage = sPartyPage; /* (another page: the hand back on the wheel; Kersti's page had it on her switch) */
        sPartyS3Sel = -1;
    }
    if (portTab3ListMain(wp)) {
        if (portTab3ListChanged() && card >= 0) {
            winPartyReload(wp, card);
        }
        return 1;
    }
    if (!winPartyS3Shown()) {
        sPartyS3Sel = -1;
        return 0;
    }
    if (!portMenuCarryingTap()) { /* (never a tap carried in from the tabs: a second tap chooses, as on any page) */
        s32 point;
        winPartyS3Key(&x, &top, &kw, &kh, &t, NULL);
        point = portTab3KeyPoint(x, top, kw, kh);
        if (point == 2) {
            sPartyS3Sel = 0;
            winPartyS3Press(wp);
            return 1;
        }
        if (point == 1 && sPartyS3Sel != 0) {
            sPartyS3Sel = 0;
            psndSFXOn((const char*)0x20005);
        }
        if (sPartyS3Sel >= 0 && point == 0 && portMenuPoint(&gx, &gy) == 1) {
            sPartyS3Sel = -1; /* (a click elsewhere: the wheel's, a hint's) */
            return 0;
        }
    }
    if (sPartyS3Sel < 0) {
        if (!(wp->dirRep & DEMO_STICK_UP)) {
            return 0;
        }
        sPartyS3Sel = 0;
        psndSFXOn((const char*)0x20005);
    } else if (wp->buttonTrg & (PAD_BUTTON_B | PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_Y | PAD_TRIGGER_L | PAD_TRIGGER_R)) {
        sPartyS3Sel = -1;
        return 0;
    } else if (wp->buttonTrg & PAD_BUTTON_A) {
        winPartyS3Press(wp);
    } else if (wp->dirRep & DEMO_STICK_DOWN) {
        sPartyS3Sel = -1;
        psndSFXOn((const char*)0x20005);
        return 1;
    }
    if (sPartyS3Sel < 0 || portTab3ListUp() != PORT_TAB3_LIST_NONE) {
        return 1; /* (A on Looks...: the Wardrobe up from the next frame) */
    }
    winPartyS3Key(&x, &top, &kw, &kh, &t, NULL);
    portTab3KeyHand(x, top, kh, &wp->helpTgtX, &wp->helpTgtY);
    if (winPartyS3Kind() == 0) {
        (void)portTab3GameKey(winPartyPageGame(sPartyPage), &help, NULL);
    }
    winMsgEntry(wp, 0, portTab3Msg(NULL, help != NULL ? help : kLooksNote), 0);
    return 1;
}

/* Sticker Star's page: its one key, Kersti's switch, has the hand (nothing else on the page to choose): A, a click
 * or a tap turns it; B goes back, Start shuts the menu, L and R (before this) turn the strip. Returns as winPartyMain */
static s32 winPartySsMain(WindowWork* wp) {
    f32 x, top, kw, kh;
    const char* t;
    const char* help = NULL;
    sPartyS3Sel = 0;
    winPartyS3Key(&x, &top, &kw, &kh, &t, NULL);
    if ((!portMenuCarryingTap() && portTab3KeyPoint(x, top, kw, kh) == 2) || (wp->buttonTrg & PAD_BUTTON_A)) {
        winPartyS3Press(wp);
    } else if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        wp->party.switchRequested = 0;
        return -1;
    } else if (wp->buttonTrg & PAD_BUTTON_START) {
        wp->party.switchRequested = 0;
        return -2;
    }
    portTab3KeyHand(x, top, kh, &wp->helpTgtX, &wp->helpTgtY);
    (void)portTab3GameKey(WIN_PARTY_GAME_SS, &help, NULL);
    winMsgEntry(wp, 0, portTab3Msg(NULL, help != NULL ? help : ""), 0);
    return 0;
}

static void winPartyLuigiCardDisp(WindowWork* wp, f32 xo, f32 yo, f32 x, f32 top, f32 kw, f32 kh, const char* t);

/* the key, and a game's card while it is up (xo, yo: the page's slide) */
static void winPartyS3Disp(WindowWork* wp, f32 xo, f32 yo) {
    f32 x, top, kw, kh;
    const char* t;
    s32 grey;
    if (!winPartyS3Shown()) {
        return;
    }
    winPartyS3Key(&x, &top, &kw, &kh, &t, &grey);
    if (sLuigiCard) {
        winPartyLuigiCardDisp(wp, xo, yo, x, top, kw, kh, t);
        return;
    }
    portTab3KeyDraw(xo, yo, x, top, kw, kh, t, sPartyS3Sel == 0 && portTab3ListUp() == PORT_TAB3_LIST_NONE, grey,
                    winPartyS3Kind() == 0 ? "party_switch" : "party_looks");
    if (portTab3ListUp() != PORT_TAB3_LIST_NONE) {
        portTab3ListDisp(wp, xo, yo);
    }
}
#endif

#ifdef TARGET_PC
/* --- Luigi's partners' card (nobody of them has joined yet): the page's moves window with what to do ---
 * Their tab is there with their setting on; the game they come from is Luigi's own stories, so there is no game to
 * link: the card says where they wait and offers Show me (the Journal's Things to try row, which marks the room of
 * the next one who can join on the map). The room's name and Show me are luigi_join_pc.c's (port/luigi_join.h). */

/* the next of them who can join now (his place on the card), 0 none */
static s32 winPartyLuigiNext(void) {
    s32 f;
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        if (portLuigiCanJoin(f)) {
            return f;
        }
    }
    return 0;
}

static const char* winPartyLuigiPlace(s32 f) {
    const char* place = portLuigiJoinPlace(f);
    return place != NULL ? place : "Rogueport";
}

/* the card's two lines (English, through portTrGame) and the next friend's line (a buffer of the caller's) */
#define WIN_PARTY_LUIGI_CARD_1 "Luigi's friends are waiting in Rogueport."
#define WIN_PARTY_LUIGI_CARD_2 "Talk to them to bring them along."
#define WIN_PARTY_LUIGI_CARD_NONE "Meet more of your partners first."
static const char* winPartyLuigiNextLine(char* buf, size_t size) {
    const s32 f = winPartyLuigiNext();
    if (f == 0) {
        return portTrGame(WIN_PARTY_LUIGI_CARD_NONE);
    }
    snprintf(buf, size, "%s: %s, %s", portTrGame("Next"), portMemberGameName(portMemberOfLuigi(f)),
             portTrGame(winPartyLuigiPlace(f)));
    return buf;
}

/* the card's input each frame the page has the pad: 1 when it took the frame. B or Start puts it away; A, a click or
 * a tap on Show me asks the Journal to mark the room (the key is dim, and says no, while none can join now) */
static s32 winPartyLuigiCardMain(WindowWork* wp) {
    s32 press = 0;
    if (!sLuigiCard) {
        return 0;
    }
#ifdef TTYD_BACKEND_AURORA
    {
        f32 x, top, kw, kh;
        const char* t;
        winPartyS3Key(&x, &top, &kw, &kh, &t, NULL);
        if (!portMenuCarryingTap() && portTab3KeyPoint(x, top, kw, kh) == 2) {
            press = 1;
        }
        portTab3KeyHand(x, top, kh, &wp->helpTgtX, &wp->helpTgtY);
    }
#endif
    if (wp->buttonTrg & (PAD_BUTTON_B | PAD_BUTTON_START)) {
        psndSFXOn((const char*)0x20013);
        sLuigiCard = 0;
        printf("[member] Party tab: Luigi's partners' card put away\n");
        fflush(stdout);
        return 1;
    }
    if (wp->buttonTrg & PAD_BUTTON_A) {
        press = 1;
    }
    if (press) {
        const s32 f = winPartyLuigiNext();
        if (f == 0) {
            psndSFXOn((const char*)0x20014);
        } else {
            psndSFXOn((const char*)0x20012);
            printf("[member] Party tab: Luigi's card: Show me (%s)\n", portMemberName(portMemberOfLuigi(f)));
            fflush(stdout);
            portLuigiShowMe();
        }
    }
#ifdef TTYD_BACKEND_AURORA
    {
        char buf[96];
        char all[240];
        snprintf(all, sizeof(all), "%s %s %s", portTrGame(WIN_PARTY_LUIGI_CARD_1), portTrGame(WIN_PARTY_LUIGI_CARD_2),
                 winPartyLuigiNextLine(buf, sizeof(buf)));
        winMsgEntry(wp, 0, portTab3Msg(NULL, all), 0);
    }
#endif
    return 1;
}

#ifdef TTYD_BACKEND_AURORA
static void winPartyLuigiCardDisp(WindowWork* wp, f32 xo, f32 yo, f32 x, f32 top, f32 kw, f32 kh, const char* t) {
    static const GXColor kWhite = {0xFF, 0xFF, 0xFF, 0xFF};
    static const GXColor kInk = {0x20, 0x20, 0x20, 0xFF};
    const f32 left = xo - 5.0f, wide = 260.0f, ytop = yo + 50.0f;
    char buf[96];
    const char* lines[3];
    const char* title = portTrGame("Luigi's partners");
    s32 i;
    winWazaGX(wp, 0, left, ytop, wide, 110.0f);
    winFontInit();
    winFontSetEdge((Vec){left + (0.75f * wide - 0.8f * (f32)FontGetMessageWidth(title)) / 2.0f, ytop - 5.0f, 0.0f},
                   (Vec){0.8f, 0.8f, 0.8f}, kWhite, "%s", title);
    lines[0] = portTrGame(WIN_PARTY_LUIGI_CARD_1);
    lines[1] = portTrGame(WIN_PARTY_LUIGI_CARD_2);
    lines[2] = winPartyLuigiNextLine(buf, sizeof(buf));
    for (i = 0; i < 3; i++) {
        const f32 w = (f32)FontGetMessageWidth(lines[i]) * 0.62f;
        const f32 sc = w > wide - 40.0f ? 0.62f * (wide - 40.0f) / w : 0.62f;
        winFontInit();
        winFontSet((Vec){left + 14.0f, ytop - 40.0f - 22.0f * (f32)i, 0.0f}, (Vec){sc, sc, sc}, kInk, "%s", lines[i]);
    }
    portTab3KeyDraw(xo, yo, x, top, kw, kh, t, 1, winPartyLuigiNext() == 0, "party_luigi_showme");
}
#endif
#endif

#ifdef TARGET_PC
#ifdef TTYD_BACKEND_AURORA
#include "port/button_markup.h"
#endif
/* A button's picture ({L}, {R}, {Y}...) as the game's own pictures are drawn by its words ("SPC Swap Partners"): the
 * pad's button, the keyboard's key cap or the touch control's, whichever is in use (portButtonsGame, through the
 * game's font's message path: winFontSetEdge's string path draws the braces), its left at x and its line's top at
 * top, at scale s; its width. draw 0: measured only. (Aurora: the pictures are Aurora's; else no picture, width 0) */
static f32 winPartyGlyph(const char* token, f32 x, f32 top, f32 s, GXColor ink, s32 draw) {
#ifdef TTYD_BACKEND_AURORA
    const f32 textWas = portButtonsGameTextScale(s), iconWas = portButtonsGameIconScale(PORT_UI_KEY_ICON);
    const f32 w = (f32)FontGetMessageWidth(token) * s;
    if (draw) {
        winFontInit();
        FontDrawEdge(); /* (a key with no picture: its name in outlined letters, as the strip's) */
        winFontSet((Vec){x, top, 0.0f}, (Vec){s, s, s}, ink, "%s", token);
        FontDrawEdgeOff();
    }
    portButtonsGameIconScale(iconWas);
    portButtonsGameTextScale(textWas);
    return w;
#else
    (void)token;
    (void)x;
    (void)top;
    (void)s;
    (void)ink;
    (void)draw;
    return 0.0f;
#endif
}

/* The games' strip: from left across room (the page's x in left), its tabs' top at top and kh tall, one tab a game
 * linked now (winPartyGameLinked); none with only the Thousand-Year Door's (the game's own page). ink: L's and R's
 * pictures at its ends (not by touch: the tabs are what's tapped; only with a page to turn to). The names in full,
 * a little narrower at most; too long for the window together (four games, a narrow screen, a long translation):
 * the short ones */
static void winPartyStripDisp(WindowWork* wp, f32 left, f32 top, f32 room, f32 kh, GXColor ink) {
    static char sWords[WIN_PARTY_GAME_COUNT][80];
    static char sCount[16];
    s32 stops[8], games[WIN_PARTY_GAME_COUNT], n = 0, hints, shortNames, t;
    f32 countW = 0.0f;
    const s32 cur = winPartyShownGame();
    const f32 gap = 4.0f, pad = 14.0f, letters = 0.62f, hintS = 0.62f;
    f32 want[WIN_PARTY_GAME_COUNT], sum = 0.0f, k = 1.0f, at, hintW = 0.0f;
    s32 pages[WIN_PARTY_GAME_COUNT] = {0, 0, 0, 1, 0}, g, i;
    sGameTabsUp = 0;
    sGameTabCount = 0;
    for (i = 0; i < WIN_PARTY_GAME_COUNT; i++) {
        if (winPartyGameLinked(kWinPartyGameOrder[i])) {
            games[n++] = kWinPartyGameOrder[i];
        }
    }
    sStripRight = left;
    if (n < 2) {
#ifndef TTYD_BACKEND_AURORA
        (void)wp;
#endif
        return;
    }
    hints = winPartyStops(stops) > 1 && !portUiTouchOn();
    for (i = 0; i < sVisiblePageCount; i++) {
        pages[winPartyPageGame(sVisiblePages[i])]++;
    }
    winFontInit();
    if (hints) {
        hintW = winPartyGlyph("{L}", 0.0f, 0.0f, hintS, ink, 0) + 6.0f;
    }
    room -= 2.0f * hintW;
    if (pages[cur] > 1) {
        /* the game's pages (the Pixls' two): "1/2" at the strip's right end, past R, its room kept */
        snprintf(sCount, sizeof(sCount), "%d/%d", sPartyPage == WIN_PARTY_PAGE_PIXL2 ? 2 : 1, (int)pages[cur]);
        countW = (f32)FontGetMessageWidth(sCount) * letters + 8.0f;
        room -= countW;
    }
    for (shortNames = 0; shortNames < 2; shortNames++) {
        sum = 0.0f;
        for (t = 0; t < n; t++) {
            const s32 gg = games[t];
            const char* name = portTrGame(shortNames ? winPartyGameShort(gg) : winPartyGameName(gg));
            snprintf(sWords[t], sizeof(sWords[t]), "%s", name); /* (the name only: a page count is never in it) */
            want[t] = (f32)FontGetMessageWidth(sWords[t]) * letters;
            sum += want[t];
        }
        k = 1.0f;
        if (sum > 0.0f && sum + (pad + gap) * n > room) {
            /* (narrower letters for all: a long name never squeezes its neighbours alone) */
            k = (room - (pad + gap) * n) / sum;
        }
        if (k >= 0.8f) {
            break;
        }
    }
    k = k < 0.5f ? 0.5f : k > 1.0f ? 1.0f : k;
    sPageTabY0 = top;
    sPageTabY1 = top - kh;
    at = left + hintW;
    for (t = 0; t < n; t++) {
        const f32 w = want[t] * k + pad;
        g = games[t];
        sGameTabX0[t] = at;
        sGameTabX1[t] = at + w;
        sGameTabGame[t] = g;
#ifdef TTYD_BACKEND_AURORA
        portPauseStripTab(wp, at + w / 2.0f, top - kh / 2.0f + (g == cur ? 1.0f : 0.0f), w,
                          kh + (g == cur ? 2.0f : 0.0f), g == cur, pages[g] == 0, letters * k,
                          letters + (g == cur ? 0.04f : 0.0f), sWords[t]);
        {
            static const char* const kTarget[WIN_PARTY_GAME_COUNT] = {"party_game_0", "party_game_1", "party_game_2",
                                                                      "party_game_3", "party_game_4"};
            portTab3TargetSet(kTarget[g], at + w / 2.0f, top - kh / 2.0f);
        }
#else
        {
            const GXColor col = g == cur ? (GXColor){0xFF, 0xE0, 0x30, 0xFF}
                                : pages[g] == 0 ? (GXColor){0x90, 0x90, 0x90, 0xFF}
                                                : (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
            winFontInit();
            winFontSetEdge((Vec){at + pad / 2.0f, top - 3.0f, 0.0f}, (Vec){letters * k, letters, letters}, col, "%s",
                           sWords[t]);
        }
#endif
        at += w + gap;
    }
    sGameTabCount = n;
    sGameTabsUp = 1;
    sStripRight = at - gap + (hints ? hintW + 6.0f : 0.0f) + countW;
    if (hints) {
        /* (the game's pictures of L and R, the strip's middle on theirs) */
        winPartyGlyph("{L}", left, top - (kh - 24.0f * hintS) / 2.0f, hintS, ink, 1);
        winPartyGlyph("{R}", at - gap + 6.0f, top - (kh - 24.0f * hintS) / 2.0f, hintS, ink, 1);
    }
    if (countW > 0.0f) {
        winFontInit();
        winFontSetEdge((Vec){at - gap + hintW + 6.0f, top - (kh - 24.0f * letters) / 2.0f, 0.0f},
                       (Vec){letters, letters, letters}, ink, "%s", sCount);
    }
#ifndef TTYD_BACKEND_AURORA
    (void)wp;
#endif
}

/* The Ultra Stone's line on Paper Mario 64's page (found: gold; still wanted, a partner waits at Super for it:
 * grey): on the strip's row, after its last tab (or R, or the page count), right-aligned at right, in the strip's
 * outlined letters; a long translation narrower, never over the strip. It stood over the HP card's "Heart Pts."
 * (playtest 12-06, "partner menu error") */
static void winPartyUltraLine(f32 right, f32 top, f32 kh) {
    const f32 s = 0.62f, left = sStripRight + 12.0f;
    const char* text;
    f32 w, sx = s;
    int found;
    if (sPartyPage != WIN_PARTY_PAGE_PM64 || (!portMemberUltraStoneFound() && !portMemberUltraStoneWanted())) {
        return;
    }
    found = portMemberUltraStoneFound();
    text = portTrGame(found ? "Ultra Stone: found" : "Needs an Ultra Stone");
    w = (f32)FontGetMessageWidth(text) * s;
    if (w > right - left && w > 0.0f) {
        sx = s * (right - left) / w;
        sx = sx < 0.4f ? 0.4f : sx;
        w = (f32)FontGetMessageWidth(text) * sx;
    }
    winFontInit();
    winFontSetEdge((Vec){right - w, top - (kh - 24.0f * s) / 2.0f, 0.0f}, (Vec){sx, s, s},
                   found ? (GXColor){0xFF, 0xE0, 0x30, 0xFF} : (GXColor){0xC8, 0xC8, 0xC8, 0xFF}, "%s", text);
}
#endif

/**
 * Party window input.
 * Left/Right turn the partner carousel; A asks to switch to the selected partner
 * and closes the menu (winMain then swaps partners);
 * X opens the move list, where Up/Down show each move's description.
 * Returns -1 on B or with no partners, -2 to close the menu, else 0.
 */
#ifdef TARGET_PC
static s32 winPartyMainPage(WindowWork* wp);

/* the page's input; on the Thousand-Year Door's page its partners as themselves (winPartyOwnPage) */
s32 PORT_HOOKABLE(winPartyMain)(WindowWork* wp) {
    const int was = portMemberOwnLooks(winPartyOwnPage());
    s32 ret;
    winPartyDtIn();
    ret = winPartyMainPage(wp);
    winPartyDtOut();
    portMemberOwnLooks(was);
    return ret;
}

static s32 winPartyMainPage(WindowWork* wp) {
#else
s32 PORT_HOOKABLE(winPartyMain)(WindowWork* wp) {
#endif
    s32 i;
    s32 prev;

    if (wp->party.count == 0) {
        wp->party.mode = 0; /* (nobody loaded: no moves list to be in) */
        if (!sLuigiCard
#ifdef TTYD_BACKEND_AURORA
            && sPartyPage != WIN_PARTY_PAGE_SS && winPartyCardGame() < 0 /* (Kersti's page, a card: their own keys) */
#endif
        ) {
            return -1;
        }
    }

    switch (wp->party.mode) {
        case 0:
#ifdef TARGET_PC
            if (sGameTabsUp && !portMenuCarryingTap()) {
                for (i = 0; i < sGameTabCount; i++) {
                    if (portWinClickIn(sGameTabX0[i], sPageTabY1 - 5.0f, sGameTabX1[i], sPageTabY0 + 5.0f)) {
                        winPartyGameChosen(wp, sGameTabGame[i]);
                        return 0;
                    }
                }
            }
            /* the strip's turns (L, R, the keys, the wheel): before the keys and a game's card, which they put away */
            if (winPartyStripTurn(wp)) {
                return 0;
            }
            if (winPartyLuigiCardMain(wp)) {
                return 0; /* (Luigi's partners' card: Show me, B puts it away) */
            }
#endif
#ifdef TTYD_BACKEND_AURORA
            if (sPartyPage == WIN_PARTY_PAGE_SS && winPartyCardGame() < 0) {
                return winPartySsMain(wp); /* (Kersti's page: her switch, no wheel) */
            }
            /* Paper Cut's key (winPartyS3Main): the hand on it, a card open, or a click or tap on it; before the
               wheel's pointer and its A, which swaps and closes the menu */
            if (winPartyS3Main(wp)) {
                return 0;
            }
            if (wp->party.count == 0) {
                return 0; /* (a card just put away over a page with nobody: the next frame backs out) */
            }
#endif
#ifdef TARGET_PC
            winPartyMouse(wp);
#endif
            if (wp->buttonTrg & PAD_BUTTON_A) {
#ifdef TARGET_PC
                const s32 m = winPartyCurMember(wp);
                if (!portMemberAvailable(m)) {
                    psndSFXOn((const char*)0x20014);
                    break;
                }
                if (winPartyRestsHere(wp)) {
                    /* Mario alone (port/alone.h): A on the one out (as they are worn) sends them to rest */
                    printf("[alone] Party tab: %s rests (A)\n", portMemberName(m));
                    fflush(stdout);
                    portAloneAsk();
                    wp->party.openCursor = -1;
                    wp->party.switchRequested = 1;
                    return -2;
                }
                portMemberWear(m);
                printf("[member] Party tab: %s out (engine %d)\n", portMemberName(m), portMemberEngine(m));
                fflush(stdout);
                if (portMemberEngine(m) == portAloneCurrent(!marioBgmodeChk() ? marioGetParty() : marioGetPtr()->prevPartyMemberId[0])) {
                    psndSFXOn((const char*)0x20012);
                    wp->party.switchRequested = 0;
                    return -2;
                }
                wp->party.openCursor = -1;
#endif
                wp->party.switchRequested = 1;
                return -2;
            }
#ifdef TARGET_PC
            if (wp->buttonTrg & PAD_BUTTON_Y) {
                /* the next look on the partner in front, of the page's own game (a Paper Mario 64 partner met on
                   that place on its page, a Pixl on theirs; none on the Thousand-Year Door's); the pages are L and
                   R's */
                const s32 host = wp->party.partyIds[wp->party.cursor];
                const int look = winPartyLookNext(wp);
                if (look < 0) {
                    psndSFXOn((const char*)0x20014);
                    printf("[member] Party tab: no next look on %s's page (Y)\n", winPartyPageTitle(sPartyPage));
                    fflush(stdout);
                } else {
                    portPartnerLookWear(host, look);
                    portSpmPixlMenuOpen(wp->party.poseIds[wp->party.cursor], host);
                    printf("[%s] Party tab: %s in %d's place (Y)\n", look > PORT_LOOK_PIXL ? "pixl" : "pm64",
                           portPartnerLookName(host, look), (int)host);
                    fflush(stdout);
                    psndSFXOn((const char*)0x209D6);
                }
                break;
            }
#endif
            if (wp->buttonTrg & PAD_BUTTON_X) {
                wp->party.mode = 1;
                wp->party.wazaCursor = 0;
                psndSFXOn((const char*)0x20012);
            } else if (wp->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn((const char*)0x20013);
                wp->party.switchRequested = 0;
                return -1;
            } else if (wp->buttonTrg & PAD_BUTTON_START) {
                wp->party.switchRequested = 0;
                return -2;
            } else if (wp->dirRep & DEMO_STICK_LEFT) {
                prev = wp->party.cursor;
                wp->party.cursor = prev - 1;
                while (wp->party.cursor < 0) {
                    wp->party.cursor += wp->party.count;
                }
                wp->party.angleTarget = 360.0f / wp->party.count * wp->party.cursor;
                while (wp->party.angle < wp->party.angleTarget) {
                    wp->party.angle += 360.0f;
                }
                if (prev != wp->party.cursor) {
                    psndSFXOn((const char*)0x209D6);
                }
                for (i = 0; i < WIN_PARTY_DT_SCAN; i++) {
                    if (wp->party.partyIds[wp->party.cursor] == winPartyDt[i].partyId) {
                        wp->party.dtIdx = i;
                        break;
                    }
                }
            } else if (wp->dirRep & DEMO_STICK_RIGHT) {
                prev = wp->party.cursor;
                wp->party.cursor = prev + 1;
                while (wp->party.cursor > wp->party.count - 1) {
                    wp->party.cursor -= wp->party.count;
                }
                wp->party.angleTarget = 360.0f / wp->party.count * wp->party.cursor;
                while (wp->party.angle > wp->party.angleTarget) {
                    wp->party.angle -= 360.0f;
                }
                if (prev != wp->party.cursor) {
                    psndSFXOn((const char*)0x209D6);
                }
                for (i = 0; i < WIN_PARTY_DT_SCAN; i++) {
                    if (wp->party.partyIds[wp->party.cursor] == winPartyDt[i].partyId) {
                        wp->party.dtIdx = i;
                        break;
                    }
                }
            }
            wp->helpTgtX = -200.0f;
            wp->helpTgtY = 20.0f + WIN_PARTY_WHEEL_DY;
#ifdef TTYD_BACKEND_AURORA
            winPartyRemakeHand(&wp->helpTgtX, &wp->helpTgtY);
#endif
            wp->party.wazaCount = winPartyMemberMoveCount(wp) > 0
                                      ? winPartyMemberMoveCount(wp)
                                      : WAZA_COUNT(&winPartyDt[wp->party.dtIdx]);
            winMsgEntry(wp, 0, winPartyHelpMsg(wp), 0);
            break;
        case 1:
#ifdef TARGET_PC
            /* the mouse (portWinMouse): the moves' rows */
#ifdef TTYD_BACKEND_AURORA
            {
                /* (the remake's page: its moves' rows) */
                f32 ry, rs, rx, rw;
                const s32 rows = winPartyWazaCount(wp);
                if (winPartyRemakeWaza(&ry, &rs, &rx, &rw)) {
                    portWinMouse(&wp->party.wazaCursor, 0, rows, rx, ry, 0.0f, rs, 1, rw, rs,
                                 (const char*)0x20005);
                } else {
                    portWinMouse(&wp->party.wazaCursor, 0, rows, -10.0f, 5.0f, 0.0f, WAZA_ROW_H(wp), 1,
                                 260.0f, WAZA_ROW_H(wp), (const char*)0x20005);
                }
            }
#else
            portWinMouse(&wp->party.wazaCursor, 0, winPartyWazaCount(wp), -10.0f, 5.0f, 0.0f, WAZA_ROW_H(wp), 1, 260.0f, WAZA_ROW_H(wp), (const char*)0x20005);
#endif
#endif
            if (wp->dirRep & DEMO_STICK_UP) {
                const s32 rows = winPartyWazaCount(wp);
                wp->party.wazaCursor--;
                if (wp->party.wazaCursor < 0) {
                    wp->party.wazaCursor = rows - 1;
                }
                psndSFXOn((const char*)0x20005);
            } else if (wp->dirRep & DEMO_STICK_DOWN) {
                const s32 rows = winPartyWazaCount(wp);
                wp->party.wazaCursor++;
                if (wp->party.wazaCursor >= rows) {
                    wp->party.wazaCursor = 0;
                }
                psndSFXOn((const char*)0x20005);
            } else if (wp->buttonTrg & PAD_BUTTON_B) {
                wp->party.mode = 0;
                psndSFXOn((const char*)0x20013);
            } else if (wp->buttonTrg & PAD_BUTTON_START) {
                wp->party.switchRequested = 0;
                return -2;
            }
            wp->helpTgtX = -10.0f;
#ifdef TARGET_PC
            wp->helpTgtY = -WAZA_ROW_H(wp) * wp->party.wazaCursor + 5.0f;
#ifdef TTYD_BACKEND_AURORA
            {
                f32 ry, rs, rx, rw;
                if (winPartyRemakeWaza(&ry, &rs, &rx, &rw)) {
                    wp->helpTgtX = rx;
                    wp->helpTgtY = ry - rs * (f32)wp->party.wazaCursor;
                }
            }
#endif
            {
                BattleWeapon* w = winPartyWazaAt(wp, wp->party.wazaCursor, NULL);
                winMsgEntry(wp, 0, w != NULL ? w->description : "", 0);
            }
#else
            wp->helpTgtY = -26.0f * wp->party.wazaCursor + 5.0f;
            winMsgEntry(wp, 0, winPartyDt[wp->party.dtIdx].waza[wp->party.wazaCursor]->description, 0);
#endif
            break;
    }
    return 0;
}

/** Every frame: eases the carousel angle a quarter of the way toward the selected partner. */
void PORT_HOOKABLE(winPartyMain2)(WindowWork* wp) {
    wp->party.angle += (wp->party.angleTarget - wp->party.angle) / 4.0f;
}

/**
 * White (icons, textures, edged text) and black (HP numbers and plain text) used
 * when drawing the Party screen.
 */
static const GXColor winPartyWhiteC = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor winPartyBlackC = {0x00, 0x00, 0x00, 0xFF};
#ifdef TTYD_BACKEND_AURORA
#include "port/remake_icons.h"
/* Remake menus and windows: the Party page in the remake's own layout (ui/menu/MainMenu_Party, read at run time:
   port/src/aurora/remake_labels_aurora.c portRemakeMenuBox, page 1). The chosen partner stands on the sheet's
   stage under its spotlight (Chara), the arrows either side; the name on its bar, HP and rank in the panel below,
   the moves in the window right; the game's words in the game's font. */

/* the partner's size against the game's page */
#define WIN_PARTY_REMAKE_SCALE (1.8f * portRemakeMenuK())

/* the moves list's rows on the remake's page (unslid): the first row's middle, the step down, the rows' left and
   width; 0 none */
static int winPartyRemakeWaza(f32* y, f32* step, f32* x, f32* width) {
    f32 a0, a1, b0, b1, c0, c1, d0, d1;
    const f32 k = portRemakeMenuK();
    if (!portRemakePartyPageOn() || !portRemakeMenuBox(1, "Lct_Skill1", 0.0f, &a0, &b0, &a1, &b1) ||
        !portRemakeMenuBox(1, "Lct_Skill2", 0.0f, &c0, &d0, &c1, &d1)) {
        return 0;
    }
    *y = (b0 + b1) / 2.0f;
    *step = (b0 + b1) / 2.0f - (d0 + d1) / 2.0f;
    *x = a0 - 300.0f * k;
    *width = 600.0f * k;
    return 1;
}

/* the hand's place on the partner (the page unslid); 0 none */
static int winPartyRemakeHand(f32* x, f32* y) {
    f32 x0, y0, x1, y1;
    if (!portRemakePartyPageOn() || !portRemakeMenuBox(1, "Chara", 0.0f, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    *x = x0 - 110.0f * portRemakeMenuK();
    *y = y0 + 60.0f * portRemakeMenuK();
    return 1;
}

static void winPartyDispRemake(WindowWork* wp, s32 idx) {
    const f32 px = wp->menu[idx].x, k = portRemakeMenuK(), ms = WIN_PARTY_REMAKE_SCALE;
    PouchPartyData* pd = &pouchGetPtr()->partyData[winPartyDt[wp->party.dtIdx].partyId];
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    f32 cx, cy, x0, y0, x1, y1, ry, rs, rx, rw;
    char buf[0x40], bone[24];
    const char* name = NULL;
    s32 i, j, pose, id;

    /* the stage's backdrop through the sheet's opening, the sheet, the spotlight */
    portRemakeMenuPic(1, 21, "BG_1", px);
    portRemakeMenuPic(1, 20, "Sheet_Party", px);
    portRemakeMenuPic(1, 22, "Spotlight", px);

    /* the chosen partner on the stage */
    cx = px;
    cy = 0.0f;
    if (portRemakeMenuBox(1, "Chara", px, &x0, &y0, &x1, &y1)) {
        cx = x0;
        cy = y0;
    }
    winKageGX(wp, (GXColor){0x00, 0x00, 0x00, 0x80}, cx, cy, 0.0f, 0.8f * ms);
    winZClear();
    i = wp->party.cursor;
    pose = i >= 0 && i < wp->party.count ? wp->party.poseIds[i] : -1;
    if (pose != -1) {
        AnimData* anim = animPoseGetAnimDataPtr(pose);
        const char* animName;
        Mtx m, s, r;
        PSMTXTrans(m, cx, cy, 0.0f);
        PSMTXScale(s, ms, ms, -ms);
        PSMTXRotRad(r, 'y', 3.1415927f);
        PSMTXConcat(m, s, m);
        PSMTXConcat(m, r, m);
        animPoseSetMaterialFlagOff(pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
        for (j = 0; j < 7; j++) {
            if (wp->party.partyIds[i] == winPartyDt[j].partyId) {
                break;
            }
        }
        animName = winPartyDt[j].animName;
        if (wp->flags & WIN_FLAG_8BIT_MARIO) {
            static const char* const kYoshi8[7] = {"R_5", "R_6", "R_7", "R_8", "R_9", "R_10", "R_11"};
            const s32 col = pouchGetPartyColor(4);
            animName = winPartyDt[j].partyId == 4 ? kYoshi8[col >= 0 && col < 7 ? col : 6] : winPartyDt[j].animName2;
        }
        animPoseSetAnim(pose, animName, 0);
        animPoseSetLocalTime(pose, (f32)(gp->retraceCount % (s32)anim->loopInfo[2]));
        animPoseMain(pose);
        if (wp->party.partyIds[i] == 6) {
            Vec vp = {cx, cy, 0.0f};
            animPoseVivianMain(pose, &vp);
        }
        const s32 mem = winPartyMemberAt(wp, i);
        const s32 pm64 = portMemberPm64(mem);
        if (pm64 > 0) {
            (void)portPm64PartyMenuDrawMember(pose, pm64, m, 1, 3.0f); /* (itself or nothing, never its host) */
        } else if (mem >= PORT_MEMBER_PIXL_FIRST && mem < PORT_MEMBER_LUIGI_FIRST) {
            (void)portSpmPixlMenuDraw(pose, m, 1); /* (likewise) */
        } else {
            animPoseDrawMtx(pose, m, 2, 0.0f, 5.0f);
        }
    }
    /* the arrows to the others */
    if (wp->party.count > 1) {
        if (portRemakeMenuBox(1, "Arrow_L", px, &x0, &y0, &x1, &y1)) {
            portRemakeMenuPicture(26, x1, y0, x0, y1); /* (mirrored) */
        }
        portRemakeMenuPic(1, 26, "Arrow_R", px);
    }
    /* the name on its bar */
    name = winPartyNameOf(winPartyCurMember(wp));
    portRemakeMenuText(1, "Txt_Name", "Mt_Txt_Name", px, 0, 56.0f, 0, name);
    /* HP: the icon, the word, now / most */
    {
        int hp = 0, maxHp = 0;
        const s32 curM = winPartyCurMember(wp);
        portMemberHp(curM, &hp, &maxHp);
        portRemakeMenuPic(1, 23, "Icon_HP", px);
        portRemakeMenuText(1, "Txt_HP", "Mt_Txt_HP", px, 0, 50.0f, 0, msgSearch("msg_menu_party_hp"));
        sprintf(buf, "%d", hp);
        portRemakeMenuText(1, "Txt_HP_Num1", "Mt_Txt_HP_Num1", px, 1, 50.0f, 1, buf);
        portRemakeMenuText(1, "Txt_HP_Num0", "Mt_Txt_HP_Num0", px, 0, 50.0f, 1, "/");
        sprintf(buf, "%d", maxHp);
        portRemakeMenuText(1, "Txt_HP_Num2", "Mt_Txt_HP_Num1", px, -1, 50.0f, 1, buf);
        /* the rank: the word, a mark a rank up */
        portRemakeMenuText(1, "Txt_Rank", "Mt_Txt_Rank", px, -1, 50.0f, 0, msgSearch("msg_menu_party_rank"));
        {
            const int stars = portMemberRank(curM) + (curM <= 7 && portLegendRank(curM) ? 1 : 0);
            for (i = 0; i < stars && i < 3; i++) {
                f32 a0, b0, a1, b1;
                sprintf(bone, "Icon_Shine%d", (int)(i < 2 ? i + 1 : 2));
                if (portRemakeMenuBox(1, bone, px, &a0, &b0, &a1, &b1)) {
                    const f32 step = i < 2 ? 0.0f : (a1 - a0) * 2.0f;
                    portRemakeMenuPicture(24, a0 + step, b0, a1 + step, b1);
                }
            }
        }
    }
    /* the swap plate (two or more partners) */
    sSwapBtnValid = 0;
    if (wp->party.count > 1 || (wp->party.count > 0 && portAloneOffered())) { /* (Mario alone: one partner can rest) */
        portRemakeMenuPic(1, 25, "Base_PartyChange", px);
        portRemakeMenuText(1, "Txt_Perty_Change", "Mt_Txt_Perty_Change", px, -1, 30.0f, 0, winPartySwapWord(wp));
        if (portRemakeMenuBox(1, "Base_PartyChange", px, &x0, &y0, &x1, &y1)) {
            sSwapBtnValid = 1;
            sSwapBtnX0 = x0 < x1 ? x0 : x1;
            sSwapBtnX1 = x0 < x1 ? x1 : x0;
            sSwapBtnY0 = y0 < y1 ? y0 : y1;
            sSwapBtnY1 = y0 < y1 ? y1 : y0;
        }
        if (portRemakeMenuBox(1, "Txt_Perty_Change", px, &x0, &y0, &x1, &y1)) {
            if (!sSwapBtnValid) {
                sSwapBtnValid = 1;
                sSwapBtnX0 = (x0 < x1 ? x0 : x1) - 20.0f;
                sSwapBtnX1 = (x0 < x1 ? x1 : x0) + 20.0f;
                sSwapBtnY0 = (y0 < y1 ? y0 : y1) - 12.0f;
                sSwapBtnY1 = (y0 < y1 ? y1 : y0) + 12.0f;
            }
            winIconInit();
            winIconSet(ICON_064, (Vec){x0 - 16.0f, (y0 + y1) / 2.0f, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, white);
        }
    }
    /* the games' strip (winPartyStripDisp) across the page's top, the Ultra Stone's status under its right end */
    winPartyStripDisp(wp, px - 268.0f, 156.0f, 500.0f, 22.0f, white);
    winPartyUltraLine(px + 270.0f, 156.0f, 22.0f);
    if (!portMemberAvailable(winPartyCurMember(wp))) {
        const char* why = portTrGame(portMemberUnavailableReason(winPartyCurMember(wp)));
        if (why != NULL) {
            winFontInit();
            winFontSetEdge((Vec){cx - 60.0f, cy - 30.0f, 0.0f}, (Vec){0.75f, 0.75f, 0.75f},
                           (GXColor){0xC0, 0xC0, 0xC0, 0xFF}, "%s", why);
        }
    }
    /* the moves: the title, each row's name and FP cost */
    portRemakeMenuText(1, "Txt_Skill_Title", "Mt_Txt_Skill_Title", px, 0, 50.0f, 0, msgSearch("msg_menu_party_waza"));
    if (winPartyRemakeWaza(&ry, &rs, &rx, &rw)) {
        const f32 sy = 0.8f * 46.0f * k / 24.0f;
        const s32 rows = winPartyWazaCount(wp);
        for (i = 0; i < rows; i++) {
            const f32 y = ry - rs * (f32)i;
            const char* nm = NULL;
            BattleWeapon* w = winPartyWazaAt(wp, i, &nm);
            if (w == NULL) continue;
            sprintf(buf, "%d %s", (int)(u8)w->baseFpCost, msgSearch("btl_cost_disp_FP"));
            winFontInit();
            {
                const f32 room = rw - 200.0f * k, full = (f32)FontGetMessageWidth(nm) * sy;
                const f32 sx = full > room && full > 0.0f ? sy * room / full : sy;
                winFontSet((Vec){px + rx + 30.0f * k, y + 12.0f * sy, 0.0f}, (Vec){sx, sy, sy},
                           (GXColor){0x46, 0x2D, 0x28, 0xFF}, "%s", nm);
            }
            winFontSet((Vec){px + rx + rw - 20.0f * k - (f32)FontGetMessageWidth(buf) * sy, y + 12.0f * sy, 0.0f},
                       (Vec){sy, sy, sy}, (GXColor){0x46, 0x2D, 0x28, 0xFF}, "%s", buf);
        }
    }
    /* Check Moves's key and word */
    portRemakeMenuText(1, "Txt_Key", "Mt_Txt_Key", px, 1, 30.0f, 0, msgSearch("msg_menu_party_waza_kakunin"));
    /* Y's hint, as on the game's page: "{Y} Next Look" left of Check Moves while there is another look to put on;
       a click or a tap on it is Y (winPartyMouse) */
    sYHintValid = 0;
    if (wp->party.count > 0 && winPartyLookNext(wp) >= 0 &&
        portRemakeMenuBox(1, "Txt_Key", px, &x0, &y0, &x1, &y1)) {
        const char* word = portTrGame("Next Look");
        const f32 s = 0.7f, mid = (y0 + y1) / 2.0f, top = mid + 12.0f * s;
        const f32 right = (x0 < x1 ? x0 : x1) - 40.0f * k; /* (clear of Check Moves' key picture) */
        const f32 gw = winPartyGlyph("{Y}", 0.0f, 0.0f, s, white, 0) + 4.0f;
        const f32 ww = s * (f32)FontGetMessageWidth(word);
        const f32 left = right - gw - ww;
        winPartyGlyph("{Y}", left, top, s, white, 1);
        winFontInit();
        winFontSetEdge((Vec){left + gw, top, 0.0f}, (Vec){s, s, s}, white, "%s", word);
        sYHintValid = 1;
        sYHintX0 = left - 6.0f;
        sYHintX1 = right + 6.0f;
        sYHintY0 = mid - 15.0f;
        sYHintY1 = mid + 15.0f;
    }
}
#endif

#ifdef TTYD_BACKEND_AURORA
/* Sticker Star's page: how to ask her, one line with her button's picture ({KERSTI}: the game's Y, or Ask Kersti's
 * own binding, as the player's buttons show now), "or tap her" while the touch controls show. On the game's page
 * under the three things she's asked about, in the moves window (black, grey while she's off); on the remake's page
 * at the foot of her stage, in outlined white. Squeezed to its room. (x, y: winPartyDispSs's) */
static void winPartySsHow(f32 x, f32 y, s32 on) {
    const char* how =
        portUiTouchOn() ? portTrGame("Press {KERSTI} or tap her to ask") : portTrGame("Press {KERSTI} to ask");
    const f32 K = portRemakeMenuK();
    f32 ry = 0.0f, rs = 0.0f, rx = 0.0f, rw = 0.0f;
    /* (the remake's: the moves window's fourth row, in the rows' size; none without its rows) */
    const s32 remake = portRemakePartyPageOn() && winPartyRemakeWaza(&ry, &rs, &rx, &rw);
    const f32 room = remake ? rw - 60.0f * K : 240.0f, s0 = remake ? 0.8f * 46.0f * K / 24.0f : 0.85f;
    const f32 textWas = portButtonsGameTextScale(s0), iconWas = portButtonsGameIconScale(PORT_UI_KEY_ICON);
    f32 w, s = s0;
    static s32 sLogged = -1;
    if (portRemakePartyPageOn() && !remake) {
        return;
    }
    if (sLogged != (portUiTouchOn() != 0)) { /* (tests: the line shown, once a change) */
        sLogged = portUiTouchOn() != 0;
        printf("[kersti] the Party tab: how to ask: %s\n", sLogged ? "with her button or a tap" : "with her button");
        fflush(stdout);
    }
    winFontInit();
    w = (f32)FontGetMessageWidth(how) * s0;
    if (w > room) {
        s = s0 * room / w;
        w = room;
        portButtonsGameTextScale(s);
    }
    if (remake) {
        /* (was white at the foot of her stage, y -150: under the help window, never seen) */
        winFontSet((Vec){x + rx + 30.0f * K, ry - rs * 3.0f + 12.0f * s0, 0.0f}, (Vec){s, s, s},
                   on ? (GXColor){0x46, 0x2D, 0x28, 0xFF} : (GXColor){0x90, 0x88, 0x84, 0xFF}, "%s", how);
    } else {
        winFontSet((Vec){10.0f + x, (50.0f + y) - 30.0f - 26.0f * 3.0f - 4.0f, 0.0f}, (Vec){s, s, s},
                   on ? (GXColor){0x00, 0x00, 0x00, 0xFF} : (GXColor){0x80, 0x80, 0x80, 0xFF}, "%s", how);
    }
    portButtonsGameIconScale(iconWas);
    portButtonsGameTextScale(textWas);
}

/* Sticker Star's page (winPartySsMain): Kersti from the player's own linked Sticker Star in the partners' place (her
 * own model, portSsKerstiMenuDraw: flying in colour while she's on, still in the menu's grey while off), her name on
 * the name bar and, in the moves window's place, what she is asked about; her switch is the page's key. The remake's
 * page: on its stage under its spotlight, her name on its bar. Nothing of the page overlaps: the key under the
 * strip, she under it (her top under y + 70), the window right of her. */
static void winPartyDispSs(WindowWork* wp, f32 x, f32 y) {
    static const char* const kAsk[3] = {"This room", "The people here", "The foes here"};
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF}, black = {0x00, 0x00, 0x00, 0xFF};
    const s32 on = portSsKerstiOn();
    const char* name = portTrGame("Kersti");
    f32 cx = x - 140.0f, cy = y + 20.0f + WIN_PARTY_WHEEL_DY, k = 1.0f, x0, y0, x1, y1, w;
    Mtx m, s, r;
    s32 i;
    sLooksRowCount = 0;
    sSwapBtnValid = 0;
    sYHintValid = 0;
    if (portRemakePartyPageOn()) {
        k = WIN_PARTY_REMAKE_SCALE;
        portRemakeMenuPic(1, 21, "BG_1", x);
        portRemakeMenuPic(1, 20, "Sheet_Party", x);
        portRemakeMenuPic(1, 22, "Spotlight", x);
        cx = x;
        cy = 0.0f;
        if (portRemakeMenuBox(1, "Chara", x, &x0, &y0, &x1, &y1)) {
            cx = x0;
            cy = y0;
        }
        winKageGX(wp, (GXColor){0x00, 0x00, 0x00, 0x80}, cx, cy, 0.0f, 0.8f * k);
        cy += 36.0f * k; /* (her middle: she floats, as at Mario's shoulder) */
    } else {
        winBgGX(wp, 1, x, y);
        /* her shadow where the front partner's stands, she floating over it */
        winKageGX(wp, (GXColor){0x00, 0x00, 0x00, 0x80}, cx, cy - 40.0f, 69.0f, 0.6f);
    }
    winZClear();
    if (sKerstiPose >= 0) {
        PSMTXTrans(m, cx, cy, 0.0f);
        PSMTXScale(s, k, k, -k);
        PSMTXRotRad(r, 'y', 3.1415927f);
        PSMTXConcat(m, s, m);
        PSMTXConcat(m, r, m);
        (void)portSsKerstiMenuDraw(sKerstiPose, m, on);
    }
    if (portRemakePartyPageOn()) {
        f32 ry, rs, rx, rw;
        portRemakeMenuText(1, "Txt_Name", "Mt_Txt_Name", x, 0, 56.0f, 0, name);
        /* what she's asked about, in the moves window as on the game's page: its title, the three rows (the moves'
           brown and size, grey while she's off) and, fourth, how to ask (winPartySsHow) */
        portRemakeMenuText(1, "Txt_Skill_Title", "Mt_Txt_Skill_Title", x, 0, 50.0f, 0, portTrGame("Ask Kersti"));
        if (winPartyRemakeWaza(&ry, &rs, &rx, &rw)) {
            const f32 K = portRemakeMenuK(), sy = 0.8f * 46.0f * K / 24.0f;
            static s32 sLogged;
            for (i = 0; i < 3; i++) {
                winFontInit();
                winFontSet((Vec){x + rx + 30.0f * K, ry - rs * (f32)i + 12.0f * sy, 0.0f}, (Vec){sy, sy, sy},
                           on ? (GXColor){0x46, 0x2D, 0x28, 0xFF} : (GXColor){0x90, 0x88, 0x84, 0xFF}, "%s",
                           portTrGame(kAsk[i]));
            }
            if (!sLogged) { /* (tests: the remake's list drawn) */
                sLogged = 1;
                printf("[kersti] the Party tab: Ask Kersti's list (remake look)\n");
                fflush(stdout);
            }
        }
    } else {
        winNameGX(wp, 0, x - 230.0f, (20.0f + (y - 50.0f)) - 10.0f, 200.0f, 32.0f);
        winFontInit();
        w = (f32)FontGetMessageWidth(name);
        winFontSetEdge((Vec){((200.0f - w) / 2.0f) + (x - 230.0f), (20.0f + ((y - 50.0f) - 4.0f)) - 10.0f, 0.0f},
                       (Vec){1.0f, 1.0f, 1.0f}, white, "%s", name);
        /* what she's asked about, in the moves window's place and look */
        winWazaGX(wp, 2, /* (one column: no FP divider) */ x - 5.0f, 50.0f + y, 260.0f, 144.0f);
        winFontInit();
        {
            const char* head = portTrGame("Ask Kersti");
            const f32 hw = 0.8f * (f32)FontGetMessageWidth(head);
            winFontSetEdge((Vec){((260.0f - hw) / 2.0f) + (x - 5.0f), 45.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white,
                           "%s", head);
        }
        for (i = 0; i < 3; i++) {
            winFontSet((Vec){10.0f + x, (50.0f + y) - 30.0f - 26.0f * (f32)i, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                       on ? black : (GXColor){0x80, 0x80, 0x80, 0xFF}, "%s", portTrGame(kAsk[i]));
        }
    }
    winPartySsHow(x, y, on);
}
#endif

/**
 * Draws the Party window (menu slot idx): the selected partner's HP
 * and rank (one Shine Sprite icon per rank-up), the partner carousel with shadows (others shrunk and grayed),
 * the partner's name, the switch and move-list hints, and the move list with FP costs.
 */
#ifdef TARGET_PC
static void winPartyDispPage(s32 camId, void* param, s32 idx);

/* the page's drawing; on the Thousand-Year Door's page its partners as themselves (winPartyOwnPage): Vivian's menu
 * model is her field model (c_vivian), which the field's look drew as the Paper Mario 64 partner worn in her place, at
 * the field's size (Bow huge over the wheel) */
void PORT_HOOKABLE(winPartyDisp)(s32 camId, void* param, s32 idx) {
    const int was = portMemberOwnLooks(winPartyOwnPage());
    winPartyDtIn();
    winPartyDispPage(camId, param, idx);
    winPartyDtOut();
    portMemberOwnLooks(was);
}

static void winPartyDispPage(s32 camId, void* param, s32 idx) {
#else
void PORT_HOOKABLE(winPartyDisp)(s32 camId, void* param, s32 idx) {
#endif
    WindowWork* wp = param;
    GXColor white2;
    GXColor black2;
    GXColor red[1];
    GXColor white;
    GXColor black;
    GXColor white0;
    GXColor black0;
    GXColor* kp;
    f32 scale;
#if VERSION <= VERSION_DEMO_JP
    f32 costX; // x of the FP cost column
#endif
    f32 tx;
    f32 bx;
    f32 fy;
    f32 by;
    f32 wy;
    f32 x;
    f32 y;
    f32 w1;
    f32 w2;
    f32 iy;
    s32 i;
    s32 pose;
    s32 j;
    AnimData* anim;
    const char* animName;
    s32 id;
    const char* name;
    PouchPartyData* pd;
    white0 = winPartyWhiteC;
    white = winPartyWhiteC;
    white2 = winPartyWhiteC;
    black0 = winPartyBlackC;
    black = winPartyBlackC;
    black2 = winPartyBlackC;
    x = wp->menu[idx].x;
    y = wp->menu[idx].y;
#ifdef TTYD_BACKEND_AURORA
    if (sPartyPage == WIN_PARTY_PAGE_SS && winPartyCardGame() < 0) {
        /* (Sticker Star's page: Kersti, the strip and her switch) */
        winPartyDispSs(wp, x, y);
        if (portRemakePartyPageOn()) {
            winPartyStripDisp(wp, x - 268.0f, 156.0f, 500.0f, 22.0f, winPartyWhiteC);
            winPartyS3Disp(wp, x, 0.0f);
        } else {
            winPartyStripDisp(wp, x - 268.0f, y + 162.0f, 508.0f, 20.0f, winPartyWhiteC);
            winPartyS3Disp(wp, x, y);
        }
        return;
    }
    if (wp->party.count != 0 && portRemakePartyPageOn()) {
        sLooksRowCount = 0; /* (its own looks row, under its swap plate: winPartyDispRemake) */
        sYHintValid = 0;    /* (the game's page's Y hint) */
        winPartyDispRemake(wp, idx);
        winPartyS3Disp(wp, x, 0.0f); /* (Paper Cut's key, and a game's card in the moves window's place) */
        return;
    }
#endif
    winBgGX(wp, 1, x, y);
    if (wp->party.count == 0) {
#ifdef TTYD_BACKEND_AURORA
        /* (nobody on the page: the strip and a game's card, still its way out) */
        sSwapBtnValid = 0;
        sYHintValid = 0;
        sLooksRowCount = 0;
        winPartyStripDisp(wp, x - 268.0f, y + 162.0f, 508.0f, 20.0f, winPartyWhiteC);
        winPartyS3Disp(wp, x, y);
#endif
        return;
    }

    pd = &pouchGetPtr()->partyData[winPartyDt[wp->party.dtIdx].partyId];
    fy = 20.0f;
    winKirinukiGX(wp, 0, x - 10.0f, fy + (116.0f + y), 240.0f, 76.0f);

    bx = 45.0f + (x - 10.0f);
    tx = bx - 2.0f;
    by = 110.0f + y;
    for (i = 0; i < 2; i++) {
        GXColor cols[2] = {{0xCB, 0x8C, 0xA2, 0xFE}, {0x9C, 0xC3, 0x81, 0xFE}};
        red[0] = (GXColor){0xA7, 0x3C, 0x3C, 0xFF};
        {
            const char* msgs[2] = {"msg_menu_party_hp", "msg_menu_party_rank"};
            const char* msgs2[2] = {"msg_menu_mario_ruby_hp", "msg_menu_mario_ruby_hp"};

            if (i == 0) {
                scale = 1.0f;
            } else {
                scale = 0.9f;
            }
            w1 = scale * FontGetMessageWidth(msgSearch(msgs[i]));
            w2 = 0.5f * FontGetMessageWidth(msgSearch(msgs2[i]));
            winTexInit(*wp->res->data);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
            winTexSet(0xAF, (Vec){tx, (fy = by - ((f32)(i * 32))) - 4.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, cols[i]);
            winFontInit();
            winFontSet((Vec){bx - (w1 / 2.0f), 12.0f + fy, 0.0f}, (Vec){scale, scale, scale}, black2, msgSearch(msgs[i]));
            if (i < 1) {
                winFontSet((Vec){bx - (w2 / 2.0f), 21.0f + fy, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, red[i], msgSearch(msgs2[i]));
            }
        }
    }

    winIconInit();
    bx = 60.0f + bx;
#if VERSION <= VERSION_DEMO_JP
    tx = 4.0f + by;
    winIconSet(ICON_19F, (Vec){bx, tx, 0.0f}, (Vec){0.82f, 0.82f, 0.82f}, white);
#else
    fy = 4.0f + by;
    winIconSet(ICON_19F, (Vec){bx, fy, 0.0f}, (Vec){0.82f, 0.82f, 0.82f}, white);
#endif
    {
        const s32 curM = winPartyCurMember(wp);
        const s32 stars = portMemberRank(curM) + (curM <= 7 && portLegendRank(curM) ? 1 : 0);
        int hp = 0, maxHp = 0;
        portMemberHp(curM, &hp, &maxHp);
        for (i = 0; i < stars; i++) {
#ifdef TARGET_PC
            if (i >= 2) {
                GXColor legend = white2;
                portLegendColor(&legend.r, &legend.g, &legend.b);
                winIconSet(itemDataTable[0x57].icon_id, (Vec){bx + ((f32)(i * 34)), iy = 4.0f + (by - 32.0f), 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, legend);
                continue;
            }
#endif
            winIconSet(itemDataTable[0x57].icon_id, (Vec){bx + ((f32)(i * 34)), iy = 4.0f + (by - 32.0f), 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white2);
        }

        winTexInit(*wp->res->data);
#if VERSION <= VERSION_DEMO_JP
        winTexSet(0x10, (Vec){170.0f + (x - 10.0f), tx, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winFontInit();
        winFontSetR((Vec){110.0f + (x - 10.0f), fy = 4.0f + (12.0f + by), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr((s16)hp));
        winFontSet((Vec){180.0f + (x - 10.0f), fy, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr((s16)maxHp));
#else
        winTexSet(0x10, (Vec){8.0f + (170.0f + (x - 10.0f)), fy, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winFontInit();
        winFontSetR((Vec){10.0f + (110.0f + (x - 10.0f)), fy = 4.0f + (12.0f + by), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr((s16)hp));
        winFontSet((Vec){8.0f + (180.0f + (x - 10.0f)), fy, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr((s16)maxHp));
#endif
    }
    winZClear();

    for (i = 0; i < wp->party.count; i++) {
        Vec v = {0.0f, 0.0f, 80.0f};
        Mtx rx;
        Mtx ry;
        PSMTXRotRad(rx, 'x', 0.5235988f);
        PSMTXRotRad(ry, 'y', 0.017453292f * (((360.0f / wp->party.count) * i) - wp->party.angle));
        PSMTXMultVec(ry, &v, &v);
        PSMTXMultVec(rx, &v, &v);
        v.x *= WIN_PARTY_WHEEL_RX(wp->party.count);
        v.y = v.y * WIN_PARTY_WHEEL_RY(wp->party.count) + WIN_PARTY_WHEEL_UP(wp->party.count);
        kp = &(GXColor){0x00, 0x00, 0x00, 0x80};
        // FAKE: the colour goes by address with the floats first (the by-value call rebuilds the literal each pass and evaluates the scale first)
        PCCALL(((void (*)(WindowWork*, f32, f32, f32, f32, GXColor*))winKageGX)(wp, (x - 140.0f) + v.x, 20.0f + (y + v.y) + WIN_PARTY_WHEEL_DY, v.z, (i == wp->party.cursor) ? ( 0.8f ) : ( 0.6f) , kp), winKageGX(wp, *(kp), (x - 140.0f) + v.x, 20.0f + (y + v.y) + WIN_PARTY_WHEEL_DY, v.z, (i == wp->party.cursor) ? ( 0.8f ) : ( 0.6f)));
    }

    for (i = 0; i < wp->party.count; i++) {
        Vec v = {0.0f, 0.0f, 80.0f};
        Mtx m;
        Mtx s;
        Mtx rx;
        Vec vp;
        Mtx ry;
        pose = wp->party.poseIds[i];
        if (pose == (-1)) {
            continue;
        }
        anim = animPoseGetAnimDataPtr(pose);
        PSMTXRotRad(rx, 'x', 0.5235988f);
        PSMTXRotRad(ry, 'y', 0.017453292f * (((360.0f / wp->party.count) * i) - wp->party.angle));
        PSMTXMultVec(ry, &v, &v);
        PSMTXMultVec(rx, &v, &v);
        v.x *= WIN_PARTY_WHEEL_RX(wp->party.count);
        v.y = v.y * WIN_PARTY_WHEEL_RY(wp->party.count) + WIN_PARTY_WHEEL_UP(wp->party.count);
        if (i == wp->party.cursor) {
            PSMTXTrans(m, (x - 140.0f) + v.x, 20.0f + (y + v.y) + WIN_PARTY_WHEEL_DY, v.z);
            PSMTXScale(s, 1.0f, 1.0f, -1.0f);
            PSMTXRotRad(ry, 'y', 3.1415927f);
            PSMTXConcat(m, s, m);
            PSMTXConcat(m, ry, m);
            animPoseSetMaterialFlagOff(pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
            for (j = 0; j < 7; j++) {
                if (wp->party.partyIds[i] == winPartyDt[j].partyId) {
                    break;
                }
            }
            if (wp->flags & WIN_FLAG_8BIT_MARIO) {
                animName = winPartyDt[j].animName2;
                if (winPartyDt[j].partyId == 4) {
                    switch (pouchGetPartyColor(4)) {
                        case 0:
                            animName = "R_5";
                            break;
                        case 1:
                            animName = "R_6";
                            break;
                        case 2:
                            animName = "R_7";
                            break;
                        case 3:
                            animName = "R_8";
                            break;
                        case 4:
                            animName = "R_9";
                            break;
                        case 5:
                            animName = "R_10";
                            break;
                        case 6:
                        default:
                            animName = "R_11";
                            break;
                    }
                }
            } else {
                animName = winPartyDt[j].animName;
            }
            animPoseSetAnim(pose, animName, 0);
            animPoseSetLocalTime(pose, (f32)(gp->retraceCount % (s32)anim->loopInfo[2]));
        } else {
            PSMTXTrans(m, (x - 140.0f) + v.x, 20.0f + (y + v.y) + WIN_PARTY_WHEEL_DY, v.z);
            PSMTXScale(s, WIN_PARTY_WHEEL_BACK(wp->party.count), WIN_PARTY_WHEEL_BACK(wp->party.count),
                       -WIN_PARTY_WHEEL_BACK(wp->party.count));
            PSMTXRotRad(ry, 'y', 3.1415927f);
            PSMTXConcat(m, s, m);
            PSMTXConcat(m, ry, m);
            animPoseSetMaterialFlagOn(pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
            animPoseSetMaterialEvtColor(pose, (GXColor){0x80, 0x80, 0x80, 0xFF});
            for (j = 0; j < 7; j++) {
                if (wp->party.partyIds[i] == winPartyDt[j].partyId) {
                    break;
                }
            }
            if (wp->flags & WIN_FLAG_8BIT_MARIO) {
                animName = winPartyDt[j].animName2;
                if (winPartyDt[j].partyId == 4) {
                    switch (pouchGetPartyColor(4)) {
                        case 0:
                            animName = "Z_5";
                            break;
                        case 1:
                            animName = "Z_6";
                            break;
                        case 2:
                            animName = "Z_7";
                            break;
                        case 3:
                            animName = "Z_8";
                            break;
                        case 4:
                            animName = "Z_9";
                            break;
                        case 5:
                            animName = "Z_10";
                            break;
                        case 6:
                        default:
                            animName = "Z_11";
                            break;
                    }
                }
            } else {
                animName = winPartyDt[j].animName;
            }
            animPoseSetAnim(pose, animName, 0);
            animPoseSetLocalTime(pose, 0.0f);
        }
        animPoseMain(pose);
        if (wp->party.partyIds[i] == 6) {
            vp = (Vec){(x - 140.0f) + v.x, 20.0f + (y + v.y) + WIN_PARTY_WHEEL_DY, v.z};
            animPoseVivianMain(pose, &vp);
        }
#ifdef TARGET_PC
        {
            const s32 mem = winPartyMemberAt(wp, i);
            const s32 pm64 = portMemberPm64(mem);
            if (!portMemberAvailable(mem)) {
                animPoseSetMaterialFlagOn(pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
                animPoseSetMaterialEvtColor(pose, (GXColor){0x70, 0x70, 0x70, 0xFF});
            }
            /* another game's member: itself or nothing, never the TTYD partner it rides on (playtest 1: the Pixls'
               page drew Bobbery, Vivian, Flurrie and Yoshi in their places) */
            if (pm64 > 0) {
                (void)portPm64PartyMenuDrawMember(pose, pm64, m, i == wp->party.cursor, 3.0f);
                continue;
            }
            if (mem >= PORT_MEMBER_PIXL_FIRST && mem < PORT_MEMBER_LUIGI_FIRST) {
                (void)portSpmPixlMenuDraw(pose, m, i == wp->party.cursor);
                continue;
            }
        }
#endif
        animPoseDrawMtx(pose, m, 2, 0.0f, 5.0f);
    }

    if (wp->party.count != 0) {
        winNameGX(wp, 0, x - 230.0f, (20.0f + (y - 50.0f)) - 10.0f, 200.0f, 32.0f);
        winFontInit();
        fy = (20.0f + ((y - 50.0f) - 4.0f)) - 10.0f;
#ifdef TARGET_PC
        {
            const s32 curM = winPartyCurMember(wp);
            name = winPartyNameOf(curM);
            w2 = FontGetMessageWidth(name);
            {
                /* (two names: squeezed into the bar) */
                const f32 sx = w2 > 188.0f ? 188.0f / w2 : 1.0f;
                w2 *= sx;
                winFontSetEdge((Vec){((200.0f - w2) / 2.0f) + (x - 230.0f), fy, 0.0f}, (Vec){sx, 1.0f, 1.0f}, white2,
                               "%s", name);
            }
            if (!portMemberAvailable(curM)) {
                const char* why = portTrGame(portMemberUnavailableReason(curM));
                if (why != NULL) {
                    winFontSetEdge((Vec){x - 190.0f, fy - 24.0f, 0.0f}, (Vec){0.7f, 0.7f, 0.7f},
                                   (GXColor){0xD0, 0x40, 0x40, 0xFF}, "%s", why);
                }
            }
        }
#else
        for (i = 0; i < 7; i++) {
            id = winPartyDt[i].partyId;
            if (wp->party.partyIds[wp->party.cursor] == id) {
                if (id != 4) {
                    name = msgSearch(winPartyDt[i].name);
                } else {
                    name = pouchGetYoshiName();
                }
                w2 = FontGetMessageWidth(name);
                winFontSetEdge((Vec){((200.0f - w2) / 2.0f) + (x - 230.0f), fy, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white2, name);
            }
        }
#endif
    }

#ifdef TARGET_PC
    /* the games' strip (winPartyStripDisp) across the page's top, over Paper Cut's key and the HP box */
    winPartyStripDisp(wp, x - 268.0f, y + 162.0f, 508.0f, 20.0f, white2);
    winPartyUltraLine(x + 270.0f, y + 162.0f, 20.0f); /* (the window's right edge, past the HP card's) */
#define WIN_PARTY_SWAP_Y(fy) (fy)
#else
#define WIN_PARTY_SWAP_Y(fy) (fy)
#endif
    sSwapBtnValid = 0;
#ifdef TARGET_PC
    if (wp->party.count > 1 || (wp->party.count > 0 && portAloneOffered())) { /* (Mario alone: one partner can rest) */
        winFontInit();
        w1 = 0.8f * FontGetMessageWidth(winPartySwapWord(wp));
        fy = ((-230.0f - w1) / 2.0f) + x;
        winFontSet((Vec){fy, WIN_PARTY_SWAP_Y(y - 90.0f), 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, "%s", winPartySwapWord(wp));
#else
    if (wp->party.count > 1) {
        winFontInit();
        w1 = 0.8f * FontGetMessageWidth(msgSearch("msg_menu_party_henkou"));
        fy = ((-230.0f - w1) / 2.0f) + x;
        winFontSet((Vec){fy, WIN_PARTY_SWAP_Y(y - 90.0f), 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, black, msgSearch("msg_menu_party_henkou"));
#endif
        winIconInit();
        winIconSet(ICON_064, (Vec){fy - 30.0f, WIN_PARTY_SWAP_Y(y - 100.0f), 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white);
        sSwapBtnValid = 1;
        sSwapBtnX0 = fy - 48.0f;
        sSwapBtnX1 = fy + w1 + 14.0f;
        sSwapBtnY0 = y - 122.0f;
        sSwapBtnY1 = y - 78.0f;
        winTexInit(*wp->res->data);
        winTexSet(0xC0, (Vec){(x - 150.0f) - 50.0f, y - 16.0f + WIN_PARTY_WHEEL_DY, 0.0f}, (Vec){-0.6f, 0.6f, 0.6f}, white);
        winTexSet(0xC0, (Vec){50.0f + (x - 150.0f), y - 16.0f + WIN_PARTY_WHEEL_DY, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
#ifdef TARGET_PC
    sLooksRowCount = 0;
#endif

    winFontInit();
    w1 = 0.7f * FontGetMessageWidth(msgSearch("msg_menu_party_waza_kakunin"));
    fy = x + (250.0f - w1);
    winFontSet((Vec){fy, y - 100.0f, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, black, msgSearch("msg_menu_party_waza_kakunin"));
    winIconInit();
    winIconSet(ICON_1F5, (Vec){fy - 20.0f, y - 110.0f, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, white);
#ifdef TTYD_BACKEND_AURORA
    /* Y's hint, as Check Moves' and Swap Partners' are drawn: "{Y} Next Look" left of Check Moves (Y puts the next
       look on the partner in front: a Paper Mario 64 partner or a Pixl in its place, or itself again), only while
       there is another look to put on; a click or a tap on it is Y (winPartyMouse) */
    sYHintValid = 0;
    if (wp->party.count > 0 && winPartyLookNext(wp) >= 0) {
        const char* word = portTrGame("Next Look");
        const f32 s = 0.7f, right = fy - 20.0f - 12.0f - 10.0f, least = x - 30.0f; /* (Swap Partners ends there) */
        const f32 gw = winPartyGlyph("{Y}", 0.0f, 0.0f, s, white, 0) + 4.0f;
        f32 ww = s * (f32)FontGetMessageWidth(word), sx = s, left;
        if (right - least < gw + ww && ww > 0.0f) {
            sx = s * (right - least - gw) / ww; /* (a long translation: narrower letters, never over Swap Partners) */
            ww = right - least - gw;
        }
        left = right - gw - ww;
        winPartyGlyph("{Y}", left, y - 100.0f, s, white, 1);
        winFontInit();
        winFontSet((Vec){left + gw, y - 100.0f, 0.0f}, (Vec){sx, s, s}, black, "%s", word);
        sYHintValid = 1;
        sYHintX0 = left - 6.0f;
        sYHintX1 = right + 6.0f;
        sYHintY0 = y - 122.0f;
        sYHintY1 = y - 92.0f;
    }
#endif
#if VERSION <= VERSION_DEMO_JP
    winWazaGX(wp, 0, x - 5.0f, wy = 50.0f + y, 260.0f, 140.0f);
#else
    winWazaGX(wp, 0, x - 5.0f, wy = 50.0f + y, 260.0f, 144.0f);
#endif
    winFontInit();
    w1 = 0.8f * FontGetMessageWidth(msgSearch("msg_menu_party_waza"));
    fy = 45.0f + y;
    winFontSetEdge((Vec){((200.0f - w1) / 2.0f) + x, fy, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, msgSearch("msg_menu_party_waza"));
    bx = 230.0f + x;
#if VERSION <= VERSION_DEMO_JP
    winFontSetEdge((Vec){costX = bx - 20.0f, fy, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, VERSION_PICK("\x82\x65\x82\x6F", msgSearch("btl_cost_disp_FP")));
#else
    winFontSetEdge((Vec){bx - 20.0f, fy, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, VERSION_PICK("\x82\x65\x82\x6F", msgSearch("btl_cost_disp_FP")));
#endif
#ifdef TARGET_PC
    {
        const s32 rows = winPartyWazaCount(wp);
        const f32 rowH = rows > 4 ? 20.0f : 26.0f;
        for (i = 0; i < rows; i++) {
            char buf[0x40];
            const char* nm = NULL;
            BattleWeapon* w = winPartyWazaAt(wp, i, &nm);
            if (w == NULL) continue;
#if VERSION >= VERSION_US
            winFontSetWidth((Vec){10.0f + x, fy = (wy - ((f32)i * rowH)) - 30.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, 165.0f, nm);
#else
            winFontSetLabel((Vec){10.0f + x, fy = (wy - ((f32)i * rowH)) - 30.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, w->name);
#endif
            sprintf(buf, "%s", winZenkakuStr((u8)w->baseFpCost));
            winFontSet((Vec){(((238.0f + x) - 20.0f) - ((f32)(FontGetMessageWidth(buf) / 2))) - 2.0f, fy, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, buf);
            winFontSet((Vec){2.0f + (2.0f + ((17.0f + bx) - 20.0f)), fy - 10.0f, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, black2, VERSION_PICK("\x82\x65\x82\x6F", msgSearch("btl_cost_disp_FP")));
        }
    }
#else
    for (i = 0; i < WAZA_ROWS(wp); i++) {
        char buf[0x40];
#if VERSION <= VERSION_DEMO_JP
        // The demo prints the FP cost with %d at a fixed column.
        winFontSetLabel((Vec){10.0f + x, iy = (wy - ((f32)(i * 26))) - 30.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, winPartyDt[wp->party.dtIdx].waza[i]->name);
        sprintf(buf, "%d", (u8)winPartyDt[wp->party.dtIdx].waza[i]->baseFpCost);
        winFontSet((Vec){costX, iy, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, buf);
        winFontSet((Vec){(17.0f + bx) - 20.0f, iy, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, black2, VERSION_PICK("\x82\x65\x82\x6F", msgSearch("btl_cost_disp_FP")));
#else
#ifdef TARGET_PC
        /* (Legend rank: a fifth row, the rows closer: WAZA_AT, WAZA_ROW_H above. A long name squeezed to 165, not 175:
           at 175 it ran to the FP column's dotted divider, "Stachelsturm", "Embestida punzante", J2 11-20) */
#if VERSION >= VERSION_US
        winFontSetWidth((Vec){10.0f + x, fy = (wy - ((f32)i * WAZA_ROW_H(wp))) - 30.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, 165.0f, msgSearch(WAZA_AT(&winPartyDt[wp->party.dtIdx], i)->name));
#else
        winFontSetLabel((Vec){10.0f + x, fy = (wy - ((f32)i * WAZA_ROW_H(wp))) - 30.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, WAZA_AT(&winPartyDt[wp->party.dtIdx], i)->name);
#endif
        sprintf(buf, "%s", winZenkakuStr((u8)WAZA_AT(&winPartyDt[wp->party.dtIdx], i)->baseFpCost));
#else
#if VERSION >= VERSION_US
        winFontSetWidth((Vec){10.0f + x, fy = (wy - ((f32)(i * 26))) - 30.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, 175.0f, msgSearch(winPartyDt[wp->party.dtIdx].waza[i]->name));
#else
        winFontSetLabel((Vec){10.0f + x, fy = (wy - ((f32)(i * 26))) - 30.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, winPartyDt[wp->party.dtIdx].waza[i]->name);
#endif
        sprintf(buf, "%s", winZenkakuStr((u8)winPartyDt[wp->party.dtIdx].waza[i]->baseFpCost));
#endif
        winFontSet((Vec){(((238.0f + x) - 20.0f) - ((f32)(FontGetMessageWidth(buf) / 2))) - 2.0f, fy, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black2, buf);
        winFontSet((Vec){2.0f + (2.0f + ((17.0f + bx) - 20.0f)), fy - 10.0f, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, black2, VERSION_PICK("\x82\x65\x82\x6F", msgSearch("btl_cost_disp_FP")));
#endif
    }
#endif
#ifdef TTYD_BACKEND_AURORA
    winPartyS3Disp(wp, x, y); /* (Paper Cut's key, and a game's card in the moves window's place) */
#endif
}

#ifdef PORT_MODS
#include "port/hooks/src_window_win_party.inc"
#endif
