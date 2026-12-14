// Status window: the field HUD (HP, FP, star power gauge, coins, star points) and its show/hide logic.
#include "port_hook.h"
#include "icon_ids.h"
#include "statuswindow.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "memory.h"
#include "pmario_sound.h"
#include <string.h>
#ifdef PORT_MODS
#include "port/hooks/src_statuswindow.h"
#endif
#ifdef TARGET_PC
#include "port/brothers.h"
#include "port/platform.h"
#include "port/hud.h"
#include "port/qol.h"
#include "port/split_screen.h"
#include "port/remake_icons.h" /* remake mode: the bar in the remake's layout */
#include "port/battle_aids.h"   /* Danger lines */
int portStateSyncSceneShown(void); /* port/statesync.h */
int portStateSyncCoopGuest(void);
int portStateSyncWatcher(void);
int portStateSyncCoopPart(int player);
int portStateSyncMe(void);
int portOnlineNoticeUp(void); /* port/online_status.h */
int portOnlineEndUp(void);    /* port/online_end.h */
#ifdef TTYD_BACKEND_AURORA
int portSettingsIsOpen(void); /* port/settings/settings_ui.cpp: the settings page (F1) is up */
#endif
BOOL winCheck(void); /* win/win_main.h */
#endif
#include "version.h"
#include "evt/evt_story.h"
#include <dolphin/pad.h>
#include "libc_decls.h"

typedef StatusValue SVal;

typedef StatusWindowWork SWork;

typedef struct alwaysDtEntry {
    s16 xpos;   // 0x0
    s16 ypos;   // 0x2
    u16 iconId; // 0x4
    f32 scale;  // 0x8
} alwaysDtEntry;

#ifdef TARGET_PC
#include "wide_x.h"
/* PC port, widescreen HUD: a part's x (left-based xpos) moved to its edge; HUD_SP_X the Star Power row's
 * (its star, banner and gauge: with the right group when spread) */
#define HUD_X(x, xpos) ((x) + WIDE_HUD_DX(xpos))
#define HUD_ABS(v) ((v) + WIDE_HUD_DX(0))
#define HUD_SP_X(x) ((x) + WIDE_HUD_SP_DX())
#define HUD_SP_PART(e) ((e)->iconId == ICON_1D2 || (e)->iconId == ICON_1B2)
#else
#define HUD_X(x, xpos) (x)
#define HUD_ABS(v) (v)
#define HUD_SP_X(x) (x)
#endif

//.data
alwaysDtEntry alwaysDt[] = {
    { 108, 40, ICON_1D0, 1.0f }, // red hp banner
    { 38, 40, ICON_1A3, 1.0f },  // mario hp icon
    { 124, 34, ICON_1D8, 1.0f }, // division sign
    { 288, 40, ICON_1D1, 1.0f }, // orange fp banner
    { 220, 40, ICON_1B1, 1.0f }, // fp icon
    { 305, 34, ICON_1D8, 1.0f }, // division sign
    { 492, 40, ICON_1D3, 1.0f }, // green item banner
    { 400, 40, ICON_1B3, 1.0f }, // star points
    { 490, 40, ICON_1B4, 1.0f }, // coin icon
    { 422, 34, ICON_1D6, 1.0f }, // "x"
    { 512, 34, ICON_1D6, 1.0f }, // "x"
    { 360, 76, ICON_1D2, 1.0f }, // blue sp banner
    { 220, 80, ICON_1B2, 0.9f }  // star
};

//.sdata
alwaysDtEntry partysDt[] = {
    { 108, 76, ICON_1D0, 1.0f },
    { 38, 80, ICON_1A4, 1.0f },
    { 124, 70, ICON_1D8, 1.0f },
};
u16 party_icon[8] = {ICON_1A4, ICON_1A4, ICON_1A5, ICON_1A6, ICON_1A7, ICON_1AE, ICON_1AF, ICON_1B0};
u16 gauge_back[8] = {ICON_1B7, ICON_1B8, ICON_1B9, ICON_1BA, ICON_1BB, ICON_1BC, ICON_1BD, ICON_1BE};
u16 gauge_wakka[16] = { ICON_1C0, ICON_1C1, ICON_1C2, ICON_1C3, ICON_1C4, ICON_1C5, ICON_1C6, ICON_1C7,
                        ICON_1C8, ICON_1C9, ICON_1CA, ICON_1CB, ICON_1CC, ICON_1CD, ICON_1CE, ICON_1CF };
#if VERSION == VERSION_US || VERSION == VERSION_EU
// US and PAL: pause-menu icons per language (the 2004-09 demos draw no menu hints, so they lack these)
s16 party_icon_tbl[6] = {0x215, 0x22B, 0x22C, 0x22D, 0x22E, 0x22F};
s16 gear_icon_tbl[6] = {0x216, 0x230, 0x231, 0x232, 0x233, 0x234};
s16 badge_icon_tbl[6] = {0x217, 0x235, 0x236, 0x235, 0x237, 0x238};
s16 journal_icon_tbl[6] = {0x218, 0x239, 0x239, 0x239, 0x23A, 0x23B};
#endif

//.sbss
static SWork* wp;

// The demo draws the status window icons with icon flag 0x4, retail with 0x10.
#if VERSION <= VERSION_DEMO_JP
#define SW_ICON_FLAGS 0x4
#else
#define SW_ICON_FLAGS 0x10
#endif

static void statusWinDisp(CameraId camId, void* param);
#ifdef TARGET_PC
static BOOL portOtherHpFpOnly(void);
void portStatusWinDispSplit(CameraId camId, void* param);
/* split screen's other bar, while it draws (portStatusWinDispSplit): the top row's face and the partner row's (0
   the game's), and its rows' face hook (port/hud.h PortHudSplitBar) */
static u16 sSplitTopFace, sSplitPartyFace;
static void (*sSplitRowFace)(int row);
static BOOL sDrawingTurned; /* a turned bar's draw is under way (portTurnedDisp) */
static BOOL portViewTurned(CameraId camId, void* param);
static u16 portPartyFace(s32 party);
static BOOL portOtherHpOnly(void);
/* the colour the bar's banners, faces and numbers are drawn in: white, a fallen fighter's bar grey
   (portStatusWinDispBar) */
static GXColor sBarTint = {0xFF, 0xFF, 0xFF, 0xFF};
/* port/coop_extras.h: the partner the HUD's partner row shows in battle: the main partner, never an extra (players 3
   and 4's own fighters) while it acts and BattleGetPartyPtr answers with it */
void* portCoopExtrasHudParty(void* wp, void* party);
#endif
static void gaugeDisp(s32 sp, f32 x, f32 y);
static void statusGetValue(SVal* values);
static BOOL valueCheck(void);
static void valueUpdate(void);

#ifdef TARGET_PC
/* PC port: a partner new to the HUD's row (one just joined, the first after a room's start, another swapped
 * in): its HP and max shown as they are, never counted up from the last one's (or from 0) with the change's
 * blink after, which left the row reading "/10", the face and the number blinked away, for seconds after a
 * join. TRUE when it was new (cur.party set here too).
 * The count-up it skips still runs unseen (sPartyRowCounting: the game's numbers, stepped as valueUpdate stepped
 * them): until it ends the row counts as a change, as it did, so the HUD comes down and stays when and as long
 * as the game's did (at a room's start, a join or a swap; one seen while Mario had no keys opens it once he
 * has them). */
static BOOL sPartyRowCounting;
static s32 sPartyRowHp, sPartyRowMaxHp;

static BOOL portPartyRowNew(const SVal* v) {
    if (!v->party || (wp->cur.party == v->party && wp->cur.partyMaxHp != 0)) {
        return FALSE;
    }
    sPartyRowHp = wp->cur.partyHp;
    sPartyRowMaxHp = wp->cur.partyMaxHp;
    sPartyRowCounting = sPartyRowHp != v->partyHp || sPartyRowMaxHp != v->partyMaxHp;
    wp->cur.party = v->party;
    wp->cur.partyHp = v->partyHp;
    wp->cur.partyMaxHp = v->partyMaxHp;
    wp->pendingBlink &= ~8;
    wp->blink &= ~8;
    return TRUE;
}

/* PC port: while the screen is split (port/hud.h portHudSplitPlace) the bar is scaled into player 1's half about its
   top, and the hints, low on the screen in the game's layout, would float in the middle of that view: left out */
static BOOL portHudSplitHintsAway(void) {
    f32 tx, ty, edge;
    return portHudSplitPlace(&tx, &ty, &edge);
}

/* PC port: the D-pad's menu shortcuts (Party, Gear, Badges, Journal) under the HUD are Mario's player's: never on
 * the screen of an online game whose player isn't Mario (a co-op guest playing the partner or a companion, whose
 * menu is its own on Start; a watcher), where its HUD opens with the host's idle Mario */
static BOOL portMenuHintsNotOurs(void) {
    if (portStateSyncWatcher()) {
        return TRUE;
    }
    /* (nor under an online window over the field: the wait for a host who left, the room's end; the shortcuts
       don't work while it's up, and the ring sat over its bottom edge) */
    if (portOnlineNoticeUp() || portOnlineEndUp()) {
        return TRUE;
    }
#ifdef TTYD_BACKEND_AURORA
    /* (nor under the settings page over the game: the shortcuts don't work while it's up, and on a phone, whose
       page stops short of the screen's bottom for its home bar, the idle HUD's hints slid in and "Gear" peeked out
       under the page's bottom edge, r63_yourgames2) */
    if (portSettingsIsOpen()) {
        return TRUE;
    }
#endif
    return portStateSyncCoopGuest() && portStateSyncCoopPart(portStateSyncMe()) != 1 /* PORT_COOP_PART_MARIO */;
}

/* PC port: how far down the screen the HUD's rows reach (port/hud.h portHudStatusRowsBottom): each draw of the
 * bar in the top half (the game's, Brothers mode's Luigi row under it; not versus' at the bottom) notes its
 * lowest row's bottom edge (the 2D units, y up: a row's parts sit on their anchor, y - ypos), in units below the
 * screen's top; statusWinMain hands the last frame's on. */
static f32 sRowsAcc, sRowsShown;
static u32 sRowsAt;
/* the same with the bar where it stands open (its slide in and out left out): the room the modes' boxes keep
   free under it, so they never move with the slide (port/overlay_place.h); kept from the last bar drawn */
static f32 sRowsOpenAcc, sRowsOpenShown;
/* the battle's BINGO cards' small row (battle_break_slot.c), moved under the Star Power gauge when the widescreen
 * HUD spreads it over them: its bottom, in units below the screen's top (not the HUD's size: the game's own) */
static f32 sCardsAcc, sCardsShown;

static void portRowsPublish(void) {
    sRowsShown = sRowsAcc;
    sRowsAcc = 0.0f;
    if (sRowsOpenAcc > 0.0f) {
        sRowsOpenShown = sRowsOpenAcc;
    }
    sRowsOpenAcc = 0.0f;
    sCardsShown = sCardsAcc;
    sCardsAcc = 0.0f;
    sRowsAt = gp != NULL ? (u32)gp->retraceCount : 0u;
}

void portHudCardsDrawn(float below) {
    if (below > sCardsAcc) {
        sCardsAcc = below;
    }
}

/* the D-pad's menu hints (Party, Gear, Badges, Journal, low on the left) as last drawn: their right end and top in
   2D units (port/hud.h portHudMenuHints; a mode's hint box low in the middle steps right of them) */
static u32 sHintsAt;
static f32 sHintsRight, sHintsTop;

int portHudMenuHints(float* right, float* top) {
    if (gp == NULL || sHintsAt == 0 || (u32)gp->retraceCount - sHintsAt > 3u) {
        return 0;
    }
    *right = sHintsRight;
    *top = sHintsTop;
    return 1;
}

/* the HUD's bars are up or still sliding (a card that waits for them to go, story_recap_aurora.c: its see-through
   opening frames showed the bars sliding off under it) */
int portHudShowing(void);
int portHudShowing(void) {
    if (wp == NULL || (wp->flags & STATUSWIN_FLAG_DISP_OFF)) {
        return 0;
    }
    return wp->y < wp->closeY - 0.5f || wp->y > wp->closeY + 0.5f;
}

/* the change blink's hidden half drawn this frame (Mario's face and HP, the partner's, FP or coins left out after
   a change: a battle's damage healed, a pouch given back); port/hud.h portStatusWinBlinkOff */
static u32 sBlinkOffAt;
static int sBlinkOffSeen;

int portStatusWinBlinkOff(void) {
    return gp != NULL && sBlinkOffSeen && sBlinkOffAt == (u32)gp->retraceCount;
}

void statusWinForceUpdate(void);
/* a mode's end gives the file's own pouch back (HP, FP, coins, Star Power: modes_aurora.c restorePouch, the
   raid's): the bar shows them as they are, not counted down on screen from the loadout's, nor blinking as a
   change (port/src/aurora/modes_aurora.c, raid_aurora.c) */
void portStatusWinSnap(void) {
    if (wp == NULL) {
        return;
    }
    statusWinForceUpdate();
    wp->blink = 0;
    wp->pendingBlink = 0;
    wp->blinkTimer = 0;
}

/* the BINGO cards' small row's bottom as last drawn, in units below the screen's top; 0 with no card up
   (port/src/aurora/mode_hud_aurora.c: a mode's box at the top right stands under the row, not on it) */
float portHudCardsBottom(void) {
    if (gp == NULL || (u32)gp->retraceCount - sRowsAt > 3u) {
        return 0.0f;
    }
    return sCardsShown > sCardsAcc ? sCardsShown : sCardsAcc;
}

/* the bar's rows alone (no cards), in units below the screen's top at the HUD's size; 0 with no bar */
float portHudStatusBarBottom(void) {
    f32 below;
    if (gp == NULL || (u32)gp->retraceCount - sRowsAt > 3u) {
        return 0.0f;
    }
    below = sRowsShown > sRowsAcc ? sRowsShown : sRowsAcc;
    return below > 0.0f ? below * gPortHudStatusScale : 0.0f;
}

/* the rows' bottom edge at low (2D units) noted, the bar at y (its slide: wp->y) */
static void portRowsNote(f32 y, f32 low) {
    if (240.0f - low > sRowsAcc) {
        sRowsAcc = 240.0f - low;
    }
    low += wp->openY - y; /* (the rows as they stand with the bar open) */
    if (240.0f - low > sRowsOpenAcc) {
        sRowsOpenAcc = 240.0f - low;
    }
}

static void portRowsDrawn(f32 y) {
    f32 low;
    if (y <= 0.0f || (wp->flags & STATUSWIN_FLAG_DISP_OFF)) {
        return; /* (the bottom half's: versus' other side) */
    }
    if (portOtherHpFpOnly()) {
        low = y - 44.0f; /* the HP and FP banners' row alone */
    } else {
        low = y - 44.0f;
        if (wp->cur.party) {
            low = y - 84.0f; /* the partner's row */
        }
        if (pouchGetPtr()->starPowersObtained && low > y - 96.0f) {
            low = y - 96.0f; /* the Star Power gauge, under the FP banner */
        }
    }
    portRowsNote(y, low);
}

/* Remake mode (port/remake_icons.h portRemakeHudDisp): the bar in the remake's own layout, one row along the top,
 * when the remake set has its pieces (TTYD_REMAKE_GC_HUD keeps the game's). Not for split screen's or Brothers
 * mode's other bars (their faces and rows are the game's layout's). The faces are the game's face icons (the
 * remake's own already, Play-as's and Yoshi's colour kept), centred where the remake puts them. TRUE when drawn */
static BOOL portRemakeStatusDisp(f32 y, s32 blinkOn) {
    PortRemakeHud h;
    s32 i, stars;
    u16 faces[2];
    if (sSplitRowFace != NULL || sSplitTopFace || sSplitPartyFace || portOtherHpFpOnly() || !portRemakeHudOn()) {
        return FALSE;
    }
    memset(&h, 0, sizeof(h));
    h.hp = wp->cur.hp;
    h.maxHp = wp->cur.maxHp;
    h.fp = wp->cur.fp;
    h.maxFp = wp->cur.maxFp;
    h.party = wp->cur.party;
    h.partyHp = wp->cur.partyHp;
    h.partyMaxHp = wp->cur.partyMaxHp;
    h.starPoints = wp->cur.starPoints;
    h.coins = wp->cur.coins;
    h.ap = wp->cur.ap;
    stars = 0; /* (as gaugeDisp: the crystal stars' slots up to the first not obtained) */
    for (i = 0; i < (s32)(sizeof(gauge_back) / sizeof(gauge_back[0])); i++) {
        if (!(pouchGetPtr()->starPowersObtained & (1 << i))) {
            break;
        }
        stars++;
    }
    h.stars = stars;
    h.hide = blinkOn ? 0 : wp->blink;
    if (!portRemakeHudDisp(&h, y - wp->openY)) {
        return FALSE;
    }
    if (y > 0.0f && !(wp->flags & STATUSWIN_FLAG_DISP_OFF)) {
        portRowsNote(y, h.low); /* (its lowest drawn edge: the plates, band and orbs) */
    }
    faces[0] = alwaysDt[1].iconId;
    faces[1] = h.party ? portPartyFace(h.party) : 0;
    for (i = 0; i < 2; i++) {
        Mtx m, s;
        u16 w = 0, ht = 0;
        if (faces[i] == 0 || (h.hide & (i == 0 ? 1 : 8))) {
            continue;
        }
        iconGetWidthHight(&w, &ht, faces[i]);
        if (w == 0 || ht == 0) {
            continue;
        }
        /* (an icon's quad stands on its matrix's origin, centred across: the middle moved down half its size) */
        MTXTrans(m, h.faceX[i], h.faceY[i] - 0.5f * h.faceSize, 0.0f);
        MTXScale(s, h.faceSize / (f32)w, h.faceSize / (f32)ht, 1.0f);
        MTXConcat(m, s, m);
        iconDispGxCol(m, SW_ICON_FLAGS, faces[i], (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    }
    return TRUE;
}

/* port/hud.h: the rows' bottom with the bar open, at the HUD's size, as a share of the picture's height; the last
   bar drawn's (0 before any) */
float portHudStatusRowsBottomOpen(void) {
    f32 below = sRowsOpenShown > sRowsOpenAcc ? sRowsOpenShown : sRowsOpenAcc;
    below = below > 0.0f ? below * gPortHudStatusScale : 0.0f;
    return below >= 480.0f ? 1.0f : below / 480.0f;
}

float portHudStatusRowsBottom(void) {
    f32 below, cards;
    if (gp == NULL || (u32)gp->retraceCount - sRowsAt > 3u) {
        return 0.0f; /* (no field or battle frame just now: no bar) */
    }
    below = sRowsShown > sRowsAcc ? sRowsShown : sRowsAcc;
    below = below > 0.0f ? below * gPortHudStatusScale : 0.0f; /* (the HUD size: about the screen's top) */
    cards = sCardsShown > sCardsAcc ? sCardsShown : sCardsAcc;
    below = cards > below ? cards : below; /* (the BINGO cards' row, the bar out or not) */
    if (below <= 0.0f) {
        return 0.0f;
    }
    return below >= 480.0f ? 1.0f : below / 480.0f;
}
#endif

/**
 * Allocates the field HUD state at boot and sets its open
 * and closed positions (it slides down from above the screen), starting open.
 */
void PORT_HOOKABLE(statusWinInit)(void) {
    wp = __memAlloc(HEAP_DEFAULT, sizeof(SWork));
    memset(wp, 0, sizeof(SWork));
    if (!wp) {
    }
    wp->speed = 1.0f;
    wp->openX = -304.0f;
    wp->openY = 208.0f;
    wp->closeX = -304.0f;
    wp->closeY = 334.0f;
    wp->idle = 0;
    wp->forceTimer = 0;
    wp->flags &= ~(STATUSWIN_FLAG_CLOSED | STATUSWIN_FLAG_CLOSE_REQ);
    wp->flags |= STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_OPEN_REQ;
}

/** Resets the HUD's idle timers on a map change and turns a pending forced open/close into a normal open/close. */
void PORT_HOOKABLE(statusWinReInit)(void) {
    wp->idle = 0;
    wp->forceTimer = 0;
    if (wp->flags & STATUSWIN_FLAG_FORCE_OPEN) {
        wp->flags &= ~STATUSWIN_FLAG_FORCE_OPEN;
        wp->flags &= ~(STATUSWIN_FLAG_CLOSED | STATUSWIN_FLAG_CLOSE_REQ);
        wp->flags |= STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_OPEN_REQ;
    } else if (wp->flags & STATUSWIN_FLAG_OPEN) {
        wp->flags &= ~(STATUSWIN_FLAG_CLOSED | STATUSWIN_FLAG_CLOSE_REQ);
        wp->flags |= STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_OPEN_REQ;
    }
    if (wp->flags & STATUSWIN_FLAG_FORCE_CLOSE) {
        wp->flags &= ~STATUSWIN_FLAG_FORCE_CLOSE;
        wp->flags |= STATUSWIN_FLAG_CLOSED | STATUSWIN_FLAG_CLOSE_REQ;
        wp->flags &= ~(STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_OPEN_REQ);
    } else if (wp->flags & STATUSWIN_FLAG_CLOSED) {
        wp->flags |= STATUSWIN_FLAG_CLOSED | STATUSWIN_FLAG_CLOSE_REQ;
        wp->flags &= ~(STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_OPEN_REQ);
    }
}

/**
 * Per-frame HUD logic in the field: hidden when Mario is not himself (a transformation or another character)
 * and left alone in the Pit of 100 Trials ("yuu").
 * While Mario can move it opens after he stands still for 10 seconds, closes when he walks,
 * toggles with Z (held for 10 seconds, with a sound) and pops open for 2 seconds when a value changes.
 * Then starts and runs the slide animation (16 frames in, 28 out).
 */
#ifdef TARGET_PC
static int sPartyQuiet; /* portStatusWinPartyQuiet: frames left */

void portStatusWinPartyQuiet(int frames) {
    sPartyQuiet = frames;
}
#endif

void PORT_HOOKABLE(statusWinMain)(void) {
    MarioWork* mario;
    f32 inv;
    f32 one;
    f32 t;

#ifdef TARGET_PC
    portRowsPublish();
    if (sPartyQuiet > 0) {
        sPartyQuiet--;
        wp->pendingBlink &= ~8;
        wp->blink &= ~8;
    }
#endif
    one = 1.0f;
    mario = marioGetPtr();
    if (mario->characterId) {
        wp->flags = STATUSWIN_FLAG_CLOSED;
        wp->duration = one;
        wp->timer = one;
        wp->tEnd = 0.0f;
        wp->t = 0.0f;
        return;
    }
    if (!strcmp(gp->currentAreaName, "yuu")) {
        return;
    }
    switch (seqGetSeq()) {
        case SEQ_GAME:
        case SEQ_MAP_CHANGE:
#ifdef TARGET_PC
            /* (online, a co-op guest's Mario has no keys all along: its HUD, the shared party's HP, FP, coins and
               Star Points, closes for the host's scenes only; port/statesync.h. And for its own Start menu, as
               anyone's: a guest's Multiplayer page had the HUD over its tabs) */
            if (portStateSyncSceneShown() || winCheck() || !(mario->flags & MARIO_FLAG_ACTIVE)) {
#else
            if ((marioChkCtrl() ? FALSE : TRUE) || (marioChkKey() ? FALSE : TRUE) || !(mario->flags & MARIO_FLAG_ACTIVE)) {
#endif
                if (statusWinCheck()) {
                    statusWinClose();
                }
                valueCheck();
                wp->idle = 0;
                wp->forceTimer = 0;
            } else {
                if (VECDistance(&wp->prevPos, &mario->position) < 1.0f) {
                    wp->idle++;
                    if (wp->idle > gp->framerate * 10) {
                        wp->idle = gp->framerate * 10;
                        if (!wp->forcedClose && !wp->forceTimer && !statusWinCheck()) {
                            statusWinOpen();
#if VERSION >= VERSION_JP
                            wp->flags |= STATUSWIN_FLAG_MENU_HINTS;
#endif
                        }
                    }
                } else {
                    wp->idle = 0;
                    wp->forcedClose = 0;
                    if (!wp->forceTimer && statusWinCheck()) {
                        statusWinClose();
                    }
                }
                if (mario->buttonTrg & PAD_TRIGGER_Z) {
                    if (!statusWinCheck()) {
                        statusWinOpen();
                        wp->forceTimer = gp->framerate * 10;
                        psndSFXOn((const char*)0x2A);
                        wp->flags |= STATUSWIN_FLAG_MENU_HINTS;
                    } else {
                        statusWinClose();
                        wp->forceTimer = gp->framerate * 10;
                        wp->forcedClose = 1;
                        psndSFXOn((const char*)0x2B);
                    }
                }
                if (valueCheck()) {
                    wp->forceTimer = gp->framerate * 2;
                    if (!statusWinCheck()) {
                        statusWinOpen();
                    }
                }
            }
            if (wp->forceTimer) {
                wp->forceTimer--;
            }
            wp->prevPos = mario->position;
            if (wp->flags & STATUSWIN_FLAG_FORCE_OPEN) {
                wp->flags &= ~(STATUSWIN_FLAG_CLOSED | STATUSWIN_FLAG_CLOSE_REQ);
            }
            if (wp->flags & STATUSWIN_FLAG_FORCE_CLOSE) {
                wp->flags &= ~(STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_OPEN_REQ);
            }
            break;
        case SEQ_BATTLE:
            break;
        default:
            if (statusWinCheck()) {
                statusWinClose();
            }
            break;
    }
    if (wp->flags & STATUSWIN_FLAG_OPEN_REQ || wp->flags & STATUSWIN_FLAG_CLOSE_REQ || wp->flags & STATUSWIN_FLAG_FORCE_OPEN_REQ || wp->flags & STATUSWIN_FLAG_FORCE_CLOSE_REQ) {
        wp->tStart = wp->t;
        wp->tEnd = (wp->flags & (STATUSWIN_FLAG_OPEN_REQ | STATUSWIN_FLAG_FORCE_OPEN_REQ)) ? 1.0f : 0.0f;
        wp->timer = 0.0f;
        wp->duration = (wp->flags & (STATUSWIN_FLAG_OPEN_REQ | STATUSWIN_FLAG_FORCE_OPEN_REQ)) ? 16.0f / wp->speed : 28.0f / wp->speed;
        wp->flags &= ~STATUSWIN_FLAG_OPEN_REQ;
        wp->flags &= ~STATUSWIN_FLAG_CLOSE_REQ;
        wp->flags &= ~STATUSWIN_FLAG_FORCE_OPEN_REQ;
        wp->flags &= ~STATUSWIN_FLAG_FORCE_CLOSE_REQ;
    }
#if VERSION >= VERSION_US
    wp->timer += 60.0f / gp->framerate;
#else
    wp->timer += one;
#endif
    if (wp->timer >= wp->duration) {
        wp->timer = wp->duration;
        wp->t = wp->tEnd;
        if (wp->t == 0.0f) {
            wp->flags &= ~STATUSWIN_FLAG_MENU_HINTS;
        }
    } else {
        inv = (f32)cos(3.1415927f * wp->timer / wp->duration);
        wp->t = wp->tStart + (wp->tEnd - wp->tStart) * (one - inv) / 2.0f;
    }
    t = wp->t;
    inv = 1.0f - t;
    wp->x = wp->openX * t + wp->closeX * inv;
    wp->y = wp->openY * t + wp->closeY * inv;
    valueUpdate();
    if (!(wp->flags & STATUSWIN_FLAG_DISP_OFF)) {
        dispEntry(CAMERA_2D, 500.0f, 0, statusWinDisp, NULL);
#ifdef TARGET_PC
        /* split screen: the other view's bar, the same in its half (draws only while split: port/hud.h) */
        dispEntry(CAMERA_2D, 500.0f, 0, portStatusWinDispSplit, NULL);
#endif
    }
}

// iconDispGx's original prototype takes the scale first (f1 either way); calling it in that
// order gives the target's argument evaluation order.
#ifdef TARGET_PC /* Win64 assigns int/float registers by position: call with the real argument order */
static inline void iconDispGxScaleFirst(f32 scale, Vec* pos, s16 flags, u16 icon) {
    iconDispGx(pos, flags, icon, scale);
}
#else
#define iconDispGxScaleFirst ((void (*)(f32, Vec*, s16, u16))iconDispGx)
#endif

/**
 * Draws the Star Power gauge at (x, y): one 32-pixel slot per crystal star obtained,
 * full slots for each 100 of sp and the partly filled slot in 15 steps.
 */
static void gaugeDisp(s32 sp, f32 x, f32 y) {
    s32 i;
    s32 max;
    s32 full;
    s32 part;

    max = 0;
    for (i = 0; i < sizeof(gauge_back) / sizeof(gauge_back[0]); i++) {
        if (pouchGetPtr()->starPowersObtained & (1 << i)) {
            max += 100;
        }
    }
    if (sp > max) {
        sp = max;
    }
    if (sp < 0) {
        sp = 0;
    }
    full = sp / 100;
    part = sp % 100;
    part = part * 15 / 99;
    if (sp % 100 && sp && !part) {
        part = 1;
    }
    if (part) {
        Vec pos;
        pos.x = x + (f32)(full * 32);
        pos.y = y;
        pos.z = 0.0f;
        iconDispGxScaleFirst(1.0f, &pos, SW_ICON_FLAGS, gauge_wakka[part]);
    }
    for (i = 0; i < sizeof(gauge_back) / sizeof(gauge_back[0]); i++) {
        Vec pos2;
        if (!(pouchGetPtr()->starPowersObtained & (1 << i))) {
            break;
        }
        pos2.x = x + (f32)(i * 32);
        pos2.y = 12.0f + y;
        pos2.z = 0.0f;
        iconDispGxScaleFirst(1.0f, &pos2, SW_ICON_FLAGS, i < full ? gauge_back[i] : ICON_1BF);
    }
}

static inline void
numDisp(f32 x, f32 y, s32 value, BOOL small) {
    Mtx m;
    MTXTrans(m, x, y, 0.0f);
#ifdef TARGET_PC
    iconNumberDispGx(m, value, small, sBarTint);
#else
    iconNumberDispGx(m, value, small, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#endif
}

/**
 * Draws the HUD: the HP, FP, Star Power and coin/Star Point banners with their icons and numbers,
 * Mario's and the partner's HP, and the gauge, blinking any value flagged by the stat blink functions.
 */
static void PORT_HOOKABLE(statusWinDisp)(CameraId camId, void* param) {
    alwaysDtEntry* e;
    s32 i;
    s32 blinkOn;
    s32 blink;
    f32 x, y, y2;
    Mtx m, s;
    Mtx m2, s2;

#ifdef TARGET_PC
    if (portViewTurned(camId, param)) {
        return; /* (online: this screen's player on top, port/hud.h portCoopViewBar) */
    }
#endif
    x = wp->x;
    y = wp->y;
    blinkOn = 1;
    if (wp->blinkTimer > 0) {
#ifdef TARGET_PC
        if (portInterpStepsHere()) { /* a frame between the game's: the same blink */
        portInterpKeep(&wp->blinkTimer, sizeof(wp->blinkTimer)); /* (stereo's first eye: put back after) */
#endif
        wp->blinkTimer--;
#ifdef TARGET_PC
        }
#endif
        blinkOn = (wp->blinkTimer % 16) >= 6;
    }
#ifdef TARGET_PC
    if (!blinkOn && wp->blink != 0) {
        sBlinkOffAt = (u32)gp->retraceCount; /* (portStatusWinBlinkOff: a test's named shot waits this out) */
        sBlinkOffSeen = 1;
    }
    {
        /* (tests: the partner row's face and HP blinked away, said once a blink) */
        static BOOL sPartyBlinkSaid;
        if (!blinkOn && (wp->blink & 8) && !sPartyBlinkSaid) {
            printf("[hud] the partner row blinks (HP %d/%d)\n", wp->cur.partyHp, wp->cur.partyMaxHp);
            fflush(stdout);
            sPartyBlinkSaid = TRUE;
        } else if (!(wp->blink & 8)) {
            sPartyBlinkSaid = FALSE;
        }
    }
    {
        /* (tests: Mario's face and HP blinked away after a change, said once a blink: a shot of "  /200" with no
           face is this blink's hidden half, the game's own, never a number left undrawn; playtest 3) */
        static BOOL sMarioBlinkSaid;
        if (!blinkOn && (wp->blink & 1) && !sMarioBlinkSaid) {
            printf("[hud] Mario's HP blinks (HP %d/%d)\n", wp->cur.hp, wp->cur.maxHp);
            fflush(stdout);
            sMarioBlinkSaid = TRUE;
        } else if (!(wp->blink & 1)) {
            sMarioBlinkSaid = FALSE;
        }
    }
#endif
#ifdef TARGET_PC
    {
        /* (tests: which numbers blink, said once a change: "[hud] blink: fp" for an FP cost preview; the bits
           only count while the timer runs) */
        static s32 sBlinkSaid = -1;
        s32 live = wp->blinkTimer > 0 ? wp->blink : 0;
        if (live != sBlinkSaid && !sDrawingTurned && sSplitRowFace == NULL) {
            printf("[hud] blink:%s%s%s%s%s%s\n", live == 0 ? " none" : "", (live & 1) ? " hp" : "",
                   (live & 2) ? " fp" : "", (live & 8) ? " partner" : "", (live & 0x10) ? " coins" : "",
                   (live & 4) ? " sp" : "");
            fflush(stdout);
            sBlinkSaid = live;
        }
    }
    if (portRemakeStatusDisp(y, blinkOn)) {
        goto menuHints; /* (its row's bottom noted there; the D-pad's menu hints as ever) */
    }
    portRowsDrawn(y);
#endif

    e = alwaysDt;
    for (i = 0; i < sizeof(alwaysDt) / sizeof(alwaysDt[0]); i++, e++) {
        if (e->iconId == ICON_1D2 && !pouchGetPtr()->starPowersObtained) {
            break;
        }
#ifdef TARGET_PC
        if (i >= 6 && portOtherHpFpOnly()) { /* (the HP and FP banners alone: Brothers mode's Luigi) */
            break;
        }
        if (i >= 3 && portOtherHpOnly()) { /* (the HP banner alone: players 3 and 4's own fighters) */
            break;
        }
#endif
        if (!blinkOn) {
            blink = wp->blink;
            if (blink & 1 && i == 1) {
                continue;
            }
            if (blink & 2 && i == 4) {
                continue;
            }
            if (blink & 0x10 && i == 8) {
                continue;
            }
            if (blink & 4 && i == 12) {
                continue;
            }
        }
#ifdef TARGET_PC
        if (i == 10 && wp->cur.coins > 999) { /* Coins up to 9,999: the fourth digit stands where the "x" was */
            continue;
        }
#endif
#ifdef TARGET_PC
        MTXTrans(m, (HUD_SP_PART(e) ? HUD_SP_X(x) : HUD_X(x, e->xpos)) + (f32)e->xpos, y - (f32)e->ypos, 0.0f);
#else
        MTXTrans(m, HUD_X(x, e->xpos) + (f32)e->xpos, y - (f32)e->ypos, 0.0f);
#endif
        MTXScale(s, e->scale, e->scale, e->scale);
        MTXConcat(m, s, m);
#ifdef TARGET_PC
        if (i == 1 && sSplitRowFace != NULL) {
            sSplitRowFace(0); /* (split screen's other bar: the top row's face is its player's) */
        }
        if (i == 1 && sSplitTopFace) {
            m[1][3] -= 4.0f; /* (a partner's face sits 4 lower on its banner than Mario's: partysDt) */
        }
        iconDispGxCol(m, SW_ICON_FLAGS, i == 1 && sSplitTopFace ? sSplitTopFace : e->iconId, sBarTint);
#else
        iconDispGxCol(m, SW_ICON_FLAGS, e->iconId, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#endif
    }

    if (!(wp->blink & 1) || blinkOn) {
        numDisp(120.0f + HUD_X(x, 120) - 6.0f - 10.0f, 2.0f + (y - 38.0f), wp->cur.hp, 0);
    }
    numDisp(186.0f + HUD_X(x, 186) - 6.0f - 10.0f, 3.0f + (y - 38.0f), wp->cur.maxHp, 1);
#ifdef TARGET_PC
    if (portOtherHpOnly()) {
        return;
    }
#endif
    if (!(wp->blink & 2) || blinkOn) {
        numDisp(292.0f + HUD_X(x, 292) - 6.0f, 2.0f + (y - 38.0f), wp->cur.fp, 0);
    }
    numDisp(358.0f + HUD_X(x, 358) - 6.0f, 3.0f + (y - 38.0f), wp->cur.maxFp, 1);
#ifdef TARGET_PC
    if (portOtherHpFpOnly()) {
        return;
    }
    /* Danger lines (port/include/port/battle_aids.h): under the HP banner, with a Danger or Peril badge worn */
    portDangerLinesDraw(0, HUD_X(x, alwaysDt[0].xpos) + (f32)alwaysDt[0].xpos, y - (f32)alwaysDt[0].ypos, wp->cur.hp,
                        wp->cur.maxHp);
#endif
    numDisp(462.0f + HUD_X(x, 462), 2.0f + (y - 38.0f), wp->cur.starPoints, 0);
    if (!(wp->blink & 0x10) || blinkOn) {
        numDisp(572.0f + HUD_X(x, 572), 2.0f + (y - 38.0f), wp->cur.coins, 0);
    }
    if (!(wp->blink & 4) || blinkOn) {
        gaugeDisp(wp->cur.ap, 260.0f + HUD_SP_X(x), 4.0f + (y - 87.0f));
    }

    if (wp->cur.party) {
        partysDt[1].iconId = party_icon[wp->cur.party];
        if (wp->cur.party == PARTNER_YOSHI) {
            switch (pouchGetPartyColor(PARTNER_YOSHI)) {
                case 0:
                    partysDt[1].iconId = ICON_1A7;
                    break;
                case 1:
                    partysDt[1].iconId = ICON_1A8;
                    break;
                case 2:
                    partysDt[1].iconId = ICON_1A9;
                    break;
                case 3:
                    partysDt[1].iconId = ICON_1AA;
                    break;
                case 4:
                    partysDt[1].iconId = ICON_1AB;
                    break;
                case 5:
                    partysDt[1].iconId = ICON_1AC;
                    break;
                case 6:
                default:
                    partysDt[1].iconId = ICON_1AD;
                    break;
            }
        }
#ifdef TARGET_PC
        if (sSplitPartyFace) {
            partysDt[1].iconId = sSplitPartyFace; /* (split screen's other bar: Mario's face on its second row) */
        }
        if (sSplitRowFace != NULL) {
            sSplitRowFace(1);
        }
#endif
        e = partysDt;
        for (i = 0; i < sizeof(partysDt) / sizeof(partysDt[0]); i++, e++) {
            if (wp->blink & 8 && !blinkOn && i == 1) {
                continue;
            }
            MTXTrans(m, HUD_X(x, e->xpos) + (f32)e->xpos, y - (f32)e->ypos, 0.0f);
            MTXScale(s, e->scale, e->scale, e->scale);
            MTXConcat(m, s, m);
#ifdef TARGET_PC
            if (i == 1 && sSplitPartyFace) {
                m[1][3] += 4.0f; /* (Mario's face on this row: as high on its banner as on his own row) */
            }
#endif
            iconDispGxCol(m, SW_ICON_FLAGS, e->iconId, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        }
        if (!(wp->blink & 8) || blinkOn) {
            numDisp(120.0f + HUD_X(x, 120) - 6.0f - 10.0f, 4.0f + (2.0f + (y - 78.0f)), wp->cur.partyHp, 0);
        }
        numDisp(186.0f + HUD_X(x, 186) - 6.0f - 10.0f, 4.0f + (2.0f + (y - 78.0f)), wp->cur.partyMaxHp, 1);
#ifdef TARGET_PC
        portDangerLinesDraw(1, HUD_X(x, partysDt[0].xpos) + (f32)partysDt[0].xpos, y - (f32)partysDt[0].ypos,
                            wp->cur.partyHp, wp->cur.partyMaxHp);
#endif
    }

#ifdef TARGET_PC
menuHints:;
#endif
#if VERSION == VERSION_JP || VERSION == VERSION_US || VERSION == VERSION_EU
    // Only the releases draw the menu hints; no demo has them (the 2004-09 demos still set the flag).
    if (wp->flags & STATUSWIN_FLAG_MENU_HINTS && !gp->inBattle
#ifdef TARGET_PC
        && !portMenuHintsNotOurs() && !portHudSplitHintsAway()
#endif
    ) {
        y2 = -180.0f + (wp->openY - wp->y);
        MTXTrans(m2, HUD_ABS(-190.0f), y2, 0.0f);
        MTXScale(s2, 0.75f, 0.75f, 0.75f);
        MTXConcat(m2, s2, m2);
#ifdef TARGET_PC
        sHintsAt = (u32)gp->retraceCount;
        sHintsRight = HUD_ABS(-130.0f) + 64.0f; /* (the Badges label's right end, the furthest) */
        sHintsTop = 50.0f + y2 + 16.0f;          /* (the Gear label's top) */
#endif
        // US and PAL pick the menu icons (and the badge icon's offset) per language; JP uses fixed icons
#if VERSION >= VERSION_US
        iconDispGxCol(m2, 0x10, ICON_212, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        if (swByteGet(GSW_STORY_PROGRESS) >= STORY_STG0_07_GOOMBELLA_JOINS || partyChkJoin(PARTNER_GOOMBELLA)) {
            MTXTrans(m2, HUD_ABS(-250.0f), 16.0f + y2, 0.0f);
            MTXScale(s2, 0.75f, 0.75f, 0.75f);
            MTXConcat(m2, s2, m2);
            iconDispGxCol(m2, 0x10, (u16)party_icon_tbl[gp->language], (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        }
        MTXTrans(m2, HUD_ABS(-190.0f), 50.0f + y2, 0.0f);
        MTXScale(s2, 0.75f, 0.75f, 0.75f);
        MTXConcat(m2, s2, m2);
        iconDispGxCol(m2, 0x10, (u16)gear_icon_tbl[gp->language], (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        if (swByteGet(GSW_STORY_PROGRESS) >= STORY_STG0_17_BADGE_TUTORIAL || pouchGetHaveBadgeCnt()) {
            f32 xoff[6] = {0.0f, 10.0f, 3.0f, 8.0f, 8.0f, 0.0f};
            MTXTrans(m2, HUD_ABS(-130.0f) + xoff[gp->language], 16.0f + y2, 0.0f);
            MTXScale(s2, 0.75f, 0.75f, 0.75f);
            MTXConcat(m2, s2, m2);
            iconDispGxCol(m2, 0x10, (u16)badge_icon_tbl[gp->language], (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        }
        MTXTrans(m2, HUD_ABS(-190.0f), y2 - 25.0f, 0.0f);
        MTXScale(s2, 0.75f, 0.75f, 0.75f);
        MTXConcat(m2, s2, m2);
        iconDispGxCol(m2, 0x10, (u16)journal_icon_tbl[gp->language], (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#else
        iconDispGxCol(m2, 0x10, 0x212, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        if (swByteGet(GSW_STORY_PROGRESS) >= STORY_STG0_07_GOOMBELLA_JOINS || partyChkJoin(PARTNER_GOOMBELLA)) {
            MTXTrans(m2, HUD_ABS(-250.0f), 16.0f + y2, 0.0f);
            MTXScale(s2, 0.75f, 0.75f, 0.75f);
            MTXConcat(m2, s2, m2);
            iconDispGxCol(m2, 0x10, 0x213, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        }
        MTXTrans(m2, HUD_ABS(-190.0f), 50.0f + y2, 0.0f);
        MTXScale(s2, 0.75f, 0.75f, 0.75f);
        MTXConcat(m2, s2, m2);
        iconDispGxCol(m2, 0x10, 0x214, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        if (swByteGet(GSW_STORY_PROGRESS) >= STORY_STG0_17_BADGE_TUTORIAL || pouchGetHaveBadgeCnt()) {
            MTXTrans(m2, HUD_ABS(-130.0f), 16.0f + y2, 0.0f);
            MTXScale(s2, 0.75f, 0.75f, 0.75f);
            MTXConcat(m2, s2, m2);
            iconDispGxCol(m2, 0x10, 0x215, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        }
        MTXTrans(m2, HUD_ABS(-190.0f), y2 - 25.0f, 0.0f);
        MTXScale(s2, 0.75f, 0.75f, 0.75f);
        MTXConcat(m2, s2, m2);
        iconDispGxCol(m2, 0x10, 0x216, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#endif
    }
#endif
}

/**
 * Reads the values the HUD shows: from the pouch in the field (the partner from the party),
 * from Mario's and the partner's battle units in battle.
 */
static void statusGetValue(SVal* values) {
    BattleWork* bw;
    BattleUnit* mario;
    BattleUnit* party;

    if (!gp->inBattle) {
        values->hp = pouchGetHP();
        values->maxHp = pouchGetMaxHP();
        values->fp = pouchGetFP();
        values->maxFp = pouchGetMaxFP();
        values->ap = pouchGetAP();
        values->maxAp = pouchGetMaxAP();
        values->starPoints = pouchGetStarPoint();
        values->coins = pouchGetCoin();
#if VERSION <= VERSION_DEMO_JP
        // the demo remembers the last partner in cur.lastParty and shows it while in bg mode
        if (!marioBgmodeChk()) {
            values->party = marioGetParty();
            values->partyHp = pouchGetPtr()->partyData[values->party].currentHP;
            values->partyMaxHp = pouchGetPtr()->partyData[values->party].maximumHP;
            if (values->party) {
                wp->cur.lastParty = values->party;
            }
        } else {
            values->party = wp->cur.lastParty;
            values->partyHp = pouchGetPtr()->partyData[values->party].currentHP;
            values->partyMaxHp = pouchGetPtr()->partyData[values->party].maximumHP;
        }
#else
        values->party = !marioBgmodeChk() ? (s16)marioGetParty() : marioGetPtr()->prevPartyMemberId[0];
        values->partyHp = pouchGetPtr()->partyData[values->party].currentHP;
        values->partyMaxHp = pouchGetPtr()->partyData[values->party].maximumHP;
#endif
    } else {
        bw = _battleWorkPointer;
        mario = BattleGetMarioPtr(bw);
#ifdef TARGET_PC
        /* Brothers mode: Mario's numbers by his face while Luigi acts too (Luigi's have their own HUD) */
        mario = (BattleUnit*)portBrothersHudMario(bw, mario);
#endif
#ifdef TARGET_PC
        /* (players 3 and 4's own fighters: the partner row stays the main partner's while one of them acts; their
           HP is on their own bars, coop_extras_hud_aurora.c) */
        party = (BattleUnit*)portCoopExtrasHudParty(bw, BattleGetPartyPtr(bw));
#else
        party = BattleGetPartyPtr(bw);
#endif
        values->hp = mario->currentHp;
        values->maxHp = mario->maxHp;
        values->fp = mario->currentFp;
        values->maxFp = mario->maxFp;
        values->ap = pouchGetAP();
        values->maxAp = pouchGetMaxAP();
        values->starPoints = pouchGetStarPoint();
        values->coins = pouchGetCoin();
        if (party) {
            values->party = BattleTransPartyId(party->currentKind);
            values->partyHp = party->currentHp;
            values->partyMaxHp = party->maxHp;
        } else {
            values->party = 0;
            values->partyHp = 0;
            values->partyMaxHp = 0;
        }
    }
}

/**
 * Returns TRUE when any shown value differs from what the HUD last displayed, and marks HP,
 * FP or Star Power changes for a blink.
 */
static BOOL valueCheck(void) {
    SVal v;
    BOOL changed = FALSE;

    statusGetValue(&v);
    if (wp->cur.hp != v.hp) {
        changed = TRUE;
        wp->pendingBlink |= 1;
    }
    if (wp->cur.maxHp != v.maxHp) {
        changed = TRUE;
    }
    if (wp->cur.fp != v.fp) {
        changed = TRUE;
        wp->pendingBlink |= 2;
    }
    if (wp->cur.maxFp != v.maxFp) {
        changed = TRUE;
    }
    if (wp->cur.ap != v.ap) {
        changed = TRUE;
    }
    if (wp->cur.maxAp != v.maxAp) {
        changed = TRUE;
    }
#ifdef TARGET_PC
    if (portPartyRowNew(&v)) {
        /* (a partner new to the row: its HP shown as it is; as in the game, the swap's own frame is no change) */
    } else if (sPartyRowCounting && wp->cur.party == v.party) {
        /* (the unseen count-up: a change while the game's numbers still counted) */
        if (sPartyRowHp != v.partyHp || sPartyRowMaxHp != v.partyMaxHp) {
            changed = TRUE;
        }
    } else
#endif
    if (wp->cur.party != v.party) {
        wp->cur.party = v.party;
    } else if (wp->cur.party) {
        if (wp->cur.partyHp != v.partyHp) {
            changed = TRUE;
            wp->pendingBlink |= 8;
        }
        if (wp->cur.partyMaxHp != v.partyMaxHp) {
            changed = TRUE;
        }
    }
    if (wp->cur.starPoints != v.starPoints) {
        changed = TRUE;
    }
    if (wp->cur.coins != v.coins) {
        changed = TRUE;
        wp->pendingBlink |= 0x10;
    }
    if (!changed) {
        if (wp->pendingBlink != 0U) {
            wp->blink = wp->pendingBlink;
            wp->pendingBlink = 0;
            wp->blinkTimer = gp->framerate * 2;
        }
    } else {
        wp->blink = 0;
    }
    return changed;
}

/**
 * Step for the counting-number animation: a tenth of the remaining difference, at least 1 toward the target,
 * 0 when equal.
 */
static inline s32 calcStep(s32 target, s32 cur) {
    s32 d = target - cur;
    if (d) {
        d /= 10;
        if (!d) {
            d = -1;
            if (target > cur) {
                d = 1;
            }
        }
    }
    return d;
}

/**
 * Counts the displayed HUD numbers toward the real values every other frame while the window is open,
 * with the coin counting sound every 8th frame (6th in the demos).
 */
static void valueUpdate(void) {
    static s32 count;
    SVal v;
    s32 d;

    statusGetValue(&v);
    count++;
    count %= 1200;
    if (count & 1) {
        return;
    }
    if (!statusWinCheck()) {
        return;
    }
    d = calcStep(v.coins, wp->cur.coins);
#if VERSION <= VERSION_DEMO_JP
    if (d && !(count % 6)) {
#else
    if (d && !(count % 8)) {
#endif
        psndSFXOn("SFX_COUNT_COIN1");
    }
    wp->cur.hp += calcStep(v.hp, wp->cur.hp);
    wp->cur.maxHp += calcStep(v.maxHp, wp->cur.maxHp);
    wp->cur.fp += calcStep(v.fp, wp->cur.fp);
    wp->cur.maxFp += calcStep(v.maxFp, wp->cur.maxFp);
    wp->cur.ap += calcStep(v.ap, wp->cur.ap);
    wp->cur.maxAp += calcStep(v.maxAp, wp->cur.maxAp);
    wp->cur.starPoints += calcStep(v.starPoints, wp->cur.starPoints);
    wp->cur.coins += calcStep(v.coins, wp->cur.coins);
#ifdef TARGET_PC
    portPartyRowNew(&v);
    if (sPartyRowCounting) {
        /* (the game's count-up, unseen: portPartyRowNew) */
        sPartyRowHp += calcStep(v.partyHp, sPartyRowHp);
        sPartyRowMaxHp += calcStep(v.partyMaxHp, sPartyRowMaxHp);
        if (wp->cur.party != v.party || (sPartyRowHp == v.partyHp && sPartyRowMaxHp == v.partyMaxHp)) {
            sPartyRowCounting = FALSE;
        }
    }
#endif
    wp->cur.party = v.party;
    if (wp->cur.party) {
        wp->cur.partyHp += calcStep(v.partyHp, wp->cur.partyHp);
        wp->cur.partyMaxHp += calcStep(v.partyMaxHp, wp->cur.partyMaxHp);
    }
    if (wp->cur.starPoints > 99) {
        wp->cur.starPoints = 99;
    }
#ifdef TARGET_PC
    if (wp->cur.coins > portCoinCap()) {
        wp->cur.coins = portCoinCap();
    }
#else
    if (wp->cur.coins > 999) {
        wp->cur.coins = 999;
    }
#endif
}

/** Requests the HUD to slide in. */
void PORT_HOOKABLE(statusWinOpen)(void) {
    wp->flags &= ~(STATUSWIN_FLAG_CLOSED | STATUSWIN_FLAG_CLOSE_REQ);
    wp->flags |= STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_OPEN_REQ;
}

/** Requests the HUD to slide out. */
void PORT_HOOKABLE(statusWinClose)(void) {
    wp->flags |= STATUSWIN_FLAG_CLOSED | STATUSWIN_FLAG_CLOSE_REQ;
    wp->flags &= ~(STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_OPEN_REQ);
}

/** Slides the HUD in and pins it open regardless of Mario's movement, until statusWinForceOff. */
void PORT_HOOKABLE(statusWinForceOpen)(void) {
    wp->flags &= ~(STATUSWIN_FLAG_CLOSED | STATUSWIN_FLAG_CLOSE_REQ);
    wp->flags &= ~(STATUSWIN_FLAG_FORCE_CLOSE | STATUSWIN_FLAG_FORCE_CLOSE_REQ);
    wp->flags |= STATUSWIN_FLAG_FORCE_OPEN | STATUSWIN_FLAG_FORCE_OPEN_REQ;
}

/** Slides the HUD out and keeps it closed, until statusWinForceOff or statusWinForceCloseClear. */
void PORT_HOOKABLE(statusWinForceClose)(void) {
    wp->flags &= ~(STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_OPEN_REQ);
    wp->flags &= ~(STATUSWIN_FLAG_FORCE_OPEN | STATUSWIN_FLAG_FORCE_OPEN_REQ);
    wp->flags |= STATUSWIN_FLAG_FORCE_CLOSE | STATUSWIN_FLAG_FORCE_CLOSE_REQ;
}

/** Drops a forced close without reopening the HUD. */
void PORT_HOOKABLE(statusWinForceCloseClear)(void) {
    wp->flags &= ~(STATUSWIN_FLAG_FORCE_CLOSE | STATUSWIN_FLAG_FORCE_CLOSE_REQ);
}

/** Ends a forced open or close, leaving the HUD in the matching normal state; called when message windows close. */
void PORT_HOOKABLE(statusWinForceOff)(void) {
    if (wp->flags & STATUSWIN_FLAG_FORCE_OPEN) {
        wp->flags &= ~STATUSWIN_FLAG_FORCE_OPEN;
        statusWinOpen();
    } else if (wp->flags & STATUSWIN_FLAG_OPEN) {
        statusWinOpen();
    }
    if (wp->flags & STATUSWIN_FLAG_FORCE_CLOSE) {
        wp->flags &= ~STATUSWIN_FLAG_FORCE_CLOSE;
        statusWinClose();
    } else if (wp->flags & STATUSWIN_FLAG_CLOSED) {
        statusWinClose();
    }
}

/** Lets the HUD draw again after statusWinDispOff. */
void PORT_HOOKABLE(statusWinDispOn)(void) {
    wp->flags &= ~STATUSWIN_FLAG_DISP_OFF;
}

/** Stops drawing the HUD without changing whether it is open. */
void PORT_HOOKABLE(statusWinDispOff)(void) {
    wp->flags |= STATUSWIN_FLAG_DISP_OFF;
}

/** Returns TRUE when the HUD is open or forced open. */
BOOL PORT_HOOKABLE(statusWinCheck)(void) {
    return (wp->flags & (STATUSWIN_FLAG_OPEN | STATUSWIN_FLAG_FORCE_OPEN)) ? TRUE : FALSE;
}

/** Returns TRUE when a shown value changed since the last display (see valueCheck). */
BOOL PORT_HOOKABLE(statusWinCheckUpdate)(void) {
    return valueCheck() != 0;
}

/** Snaps every displayed HUD value to the current one without the counting animation. */
void PORT_HOOKABLE(statusWinForceUpdate)(void) {
    SVal v;

    statusGetValue(&v);
    wp->cur.hp = v.hp;
    wp->cur.maxHp = v.maxHp;
    wp->cur.fp = v.fp;
    wp->cur.maxFp = v.maxFp;
    wp->cur.ap = v.ap;
    wp->cur.maxAp = v.maxAp;
    wp->cur.starPoints = v.starPoints;
    wp->cur.coins = v.coins;
    wp->cur.party = v.party;
    if (wp->cur.party) {
        wp->cur.partyHp = v.partyHp;
        wp->cur.partyMaxHp = v.partyMaxHp;
    }
}

/** Snaps the displayed coin count to the current one. */
void PORT_HOOKABLE(statusWinForceUpdateCoin)(void) {
    SVal v;

    statusGetValue(&v);
    wp->cur.coins = v.coins;
}

/** Returns the screen position of the Star Power gauge, where the audience's Star Power sparkles fly to. */
Vec PORT_HOOKABLE(statusGetApPos)(void) {
    Vec pos;
    pos.x = wp->x + (f32)alwaysDt[12].xpos;
    pos.y = wp->y - (f32)alwaysDt[12].ypos;
    pos.z = 0.0f;
    return pos;
}

/** Makes the Star Power number blink for frames, replacing any other blink. */
void PORT_HOOKABLE(statusAPBlink)(s32 frames) {
    wp->blink = 0;
    wp->blink |= 4;
    wp->blinkTimer = frames;
}

/** The demo has no N_statusClearBlink. */
#if VERSION >= VERSION_JP
void PORT_HOOKABLE(N_statusClearBlink)(void) {
    wp->blink = 0;
}
#endif

#ifdef TARGET_PC
/* PC port: a blink that ran out leaves its bits in wp->blink (the draw only looks at them while the timer runs);
   a new blink ORed in brought them back, so a battle's FP cost preview (rules_pc.c battle_fp_preview) hid
   Mario's HP and face, the partner's row and the coins with the FP (playtest 3): only bits still
   blinking are kept */
#define PORT_BLINK_STALE_DROP() \
    do { \
        if (wp->blinkTimer <= 0) { \
            wp->blink = 0; \
        } \
    } while (0)
#else
#define PORT_BLINK_STALE_DROP() ((void)0)
#endif

/** Makes the FP number blink for frames. */
void PORT_HOOKABLE(statusFPBlink)(s32 frames) {
    PORT_BLINK_STALE_DROP();
    wp->blink |= 2;
    wp->blinkTimer = frames;
}

/** Makes Mario's HP number blink for frames. */
void PORT_HOOKABLE(statusMarioHPBlink)(s32 frames) {
    PORT_BLINK_STALE_DROP();
    wp->blink |= 1;
    wp->blinkTimer = frames;
}

/** Makes the partner's HP number blink for frames. */
void PORT_HOOKABLE(statusPartyHPBlink)(s32 frames) {
    wp->blink |= 8;
    wp->blinkTimer = frames;
}

#ifdef TARGET_PC
/* port/hud.h: the FP cost preview, each frame the battle cursor rests on a move that costs FP: the FP number
   alone blinks (a change's blink still running keeps its own bits), its timer kept cycling so it shows and hides
   as the game's blink does rather than held in its hidden half; it stops within a cycle once the cursor moves */
void portStatusWinFpPreview(void) {
    if (wp == NULL) {
        return;
    }
    PORT_BLINK_STALE_DROP();
    wp->blink |= 2;
    if (wp->blinkTimer <= 1) {
        wp->blinkTimer = 16;
    }
}
#endif

/**
 * Stand-in for a stripped function: it is in no version's symbols and nothing calls it, so the link drops it.
 * It fills f with 0, 1, pi and 0.5 (and 60 in US and PAL), the float constants the file uses,
 * in the order the original keeps them.
 */
// FAKE: uncalled stand-in for a stripped function; orders 0, 1, pi, 0.5 (and US/PAL 60) in .sdata2
void statusWinEase(f32* f) {
    f[0] = 0.0f;
#if VERSION >= VERSION_US
    // US pool order: 0, 60 (framerate step), pi, 1, 0.5
    f[4] = 60.0f;
    f[2] = 3.1415927f;
    f[1] = 1.0f;
#else
    f[1] = 1.0f;
    f[2] = 3.1415927f;
#endif
    f[3] = 0.5f;
}

#ifdef TARGET_PC
/* PC port: the values the HUD shows now (counted up to, not the targets), for the test scripts' practice show
 * (port/include/port/practice_tools.h): HP, max HP, FP, max FP, the partner's HP and max HP */
void portStatusWinShown(int out[6]);
void portStatusWinShown(int out[6]) {
    out[0] = wp != NULL ? wp->cur.hp : -1;
    out[1] = wp != NULL ? wp->cur.maxHp : -1;
    out[2] = wp != NULL ? wp->cur.fp : -1;
    out[3] = wp != NULL ? wp->cur.maxFp : -1;
    out[4] = wp != NULL ? wp->cur.partyHp : -1;
    out[5] = wp != NULL ? wp->cur.partyMaxHp : -1;
}

/* PC port: HUD scale (port/hud.h) tells the status bar's draw apart */
int portHudIsStatusBar(DispCallback callback) {
    return callback == statusWinDisp || callback == portStatusWinDispOther;
}

/* A versus battle (port/include/port/versus.h): the HUD drawn again at the
 * bottom of the screen (its top at openY) with the other side's values (as
 * shown, without the counting or blinks), sliding in and out with the
 * game's own: down off the screen as the game's goes up. Brothers mode's
 * Luigi (port/include/port/brothers.h): his HP and FP banners alone, under
 * the game's (an openY in the top half), sliding up with it. */
static SVal sOther;
static f32 sOtherY;
static BOOL sOtherHpFpOnly; /* portStatusWinSetOtherHpFpOnly */
static BOOL sDrawingOther;
static s32 sOtherFace; /* portStatusWinSetOtherFace: a partner's face on its HP banner, 0 Mario's */
static s32 sBarRows;   /* a PortHudBar drawing (portStatusWinDispBar): 1 its HP and FP banners, 2 its HP banner alone */

static BOOL portOtherHpFpOnly(void) {
    return sDrawingOther && (sOtherHpFpOnly || sBarRows != 0);
}

static BOOL portOtherHpOnly(void) {
    return sDrawingOther && sBarRows == 2;
}

void portStatusWinSetOther(const StatusValue* v, f32 openY) {
    sOther = *v;
    sOtherY = openY;
    sOtherHpFpOnly = FALSE;
    sOtherFace = 0;
}

void portStatusWinSetOtherHpFpOnly(void) {
    sOtherHpFpOnly = TRUE;
}

void portStatusWinSetOtherFace(s32 party) {
    sOtherFace = party > 0 && party < 8 ? party : 0;
}

void portStatusWinDispOther(CameraId camId, void* param) {
    const SVal keep = wp->cur;
    const f32 y = wp->y;
    const s32 blink = wp->blink, timer = wp->blinkTimer;
    if (wp->flags & STATUSWIN_FLAG_DISP_OFF) {
        return;
    }
    wp->cur = sOther;
    if (sOtherY >= 0.0f) {
        /* in the top half: up off the screen with the game's, to where it closes */
        wp->y = sOtherY + (y - wp->openY) * (wp->closeY - sOtherY) / (wp->closeY - wp->openY);
    } else {
        wp->y = sOtherY - (y - wp->openY);
    }
    wp->blink = 0;
    wp->blinkTimer = 0;
    sDrawingOther = TRUE;
    if (sOtherFace != 0) {
        sSplitTopFace = portPartyFace(sOtherFace); /* (a partner's face on the HP banner, as split screen's) */
    }
    statusWinDisp(camId, param);
    if (sOtherFace != 0) {
        sSplitTopFace = 0;
    }
    sDrawingOther = FALSE;
    wp->cur = keep;
    wp->y = y;
    wp->blink = blink;
    wp->blinkTimer = timer;
}

/* Players 3 and 4's own fighters in battle (coop_extras_hud_aurora.c): one bar each at the bottom of the screen,
 * side by side with Brothers mode's Luigi's or an own partner's (the "other" bar above, which keeps its single set):
 * the game's own banners, face and numbers (its HP banner alone, or HP and FP), at x (the status window's x: the
 * HUD's widescreen spread moves it as it moves the game's) with its top at openY in the bottom half, sliding in and
 * out with the game's bar. A fallen fighter's is grey. The bar is the caller's, kept until it is drawn (dispEntry's
 * param). The same layout in coop_extras_hud_aurora.c. */
typedef struct PortHudBar {
    StatusValue v;
    s32 face;   /* the partner's face on its HP banner (1-7), 0 Mario's */
    f32 openY;  /* its top with the bar open (the bottom half: below 0) */
    f32 x;      /* its x, as the status window's */
    u8 hpFpOnly; /* 1: the HP and FP banners; 2: the HP banner alone */
    u8 grey;     /* 1: drawn grey (0 HP) */
    u8 pad[2];
} PortHudBar;

void portStatusWinDispBar(CameraId camId, void* param);
void portStatusWinDispBar(CameraId camId, void* param) {
    const PortHudBar* bar = (const PortHudBar*)param;
    SVal keep;
    f32 x, y;
    s32 blink, timer;
    if (wp == NULL || bar == NULL || (wp->flags & STATUSWIN_FLAG_DISP_OFF) || sDrawingOther || sDrawingTurned) {
        return;
    }
    keep = wp->cur;
    x = wp->x;
    y = wp->y;
    blink = wp->blink;
    timer = wp->blinkTimer;
    wp->cur = bar->v;
    wp->x = bar->x;
    /* (down off the screen as the game's goes up, as versus' and Luigi's bars at the bottom) */
    wp->y = bar->openY - (y - wp->openY);
    wp->blink = 0;
    wp->blinkTimer = 0;
    sDrawingOther = TRUE;
    sBarRows = bar->hpFpOnly == 2 ? 2 : 1;
    if (bar->grey) {
        sBarTint = (GXColor){0x80, 0x80, 0x80, 0xFF};
    }
    if (bar->face > 0 && bar->face < 8) {
        sSplitTopFace = portPartyFace(bar->face);
    }
    statusWinDisp(camId, NULL);
    sSplitTopFace = 0;
    sBarTint = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    sBarRows = 0;
    sDrawingOther = FALSE;
    wp->cur = keep;
    wp->x = x;
    wp->y = y;
    wp->blink = blink;
    wp->blinkTimer = timer;
}

/* Split screen (port/hud.h portHudIsSplitBar): the other view's bar. The game's bar drawn again, as player 1's
 * shows it (the numbers as counted, the slide, the blinks), with its rows turned about for the other view's player:
 * their face and HP on top, Mario's face and HP on the partner's row under them, FP, Star Points, coins and Star
 * Power the party's as on player 1's. hud_aurora.c puts it in its half as player 1's is in theirs, kept inside
 * the half; as the screen splits it slides in from the half's top (with the split's ease). It had a "2P HP 10/10"
 * line in its place (the HUD did not match for player 2). */
int portHudIsSplitBar(DispCallback callback) {
    return callback == portStatusWinDispSplit;
}

/* a partner's HUD face (Yoshi's in the colour he hatched with), as the partner row has it */
static u16 portPartyFace(s32 party) {
    if (party == PARTNER_YOSHI) {
        const s32 colour = pouchGetPartyColor(PARTNER_YOSHI);
        return (u16)(colour >= 0 && colour <= 5 ? ICON_1A7 + colour : ICON_1AD);
    }
    return party_icon[party > 0 && party < 8 ? party : 0];
}

/* The bar drawn turned about for bar's player (split: split screen's other view, in from its half's top as the
 * screen splits, its blink counted by player 1's; else this screen's own bar online, the game's draw itself) */
static void portTurnedDisp(CameraId camId, void* param, const PortHudSplitBar* barIn, BOOL split) {
    PortHudSplitBar bar = *barIn;
    SVal keep;
    f32 y, a;
    s32 blink, timer, own;
    keep = wp->cur;
    y = wp->y;
    blink = wp->blink;
    timer = wp->blinkTimer;
    /* the top row: the player's own HP (the partner row's numbers as counted and its blink, while it is the
       partner on player 1's bar) */
    own = bar.party != 0 && bar.party == keep.party;
    wp->cur.hp = (s16)(own ? keep.partyHp : bar.hp);
    wp->cur.maxHp = (s16)(own ? keep.partyMaxHp : bar.maxHp);
    /* the second row: Mario's (a party number that isn't Yoshi's, for the row; its face set below) */
    wp->cur.party = PARTNER_GOOMBELLA;
    wp->cur.partyHp = keep.hp;
    wp->cur.partyMaxHp = keep.maxHp;
    wp->blink = (blink & ~(1 | 8)) | (own && (blink & 8) ? 1 : 0) | ((blink & 1) ? 8 : 0);
    /* (as the screen splits: in from above its half, eased with the split; then the game's slide alone) */
    a = split ? portSplitScreenAmount() : 1.0f;
    a = a < 0.0f ? 0.0f : a > 1.0f ? 1.0f : a;
    wp->y = y + (wp->closeY - y) * (1.0f - a);
    sSplitTopFace = bar.party != 0 ? portPartyFace(bar.party) : 0;
    sSplitPartyFace = ICON_1A3; /* (Mario's face: the pick's, as on player 1's bar, luigi_faces_aurora.c) */
    sSplitRowFace = bar.rowFace;
    sDrawingTurned = TRUE;
    portCoopSplitBarShown(split, wp->cur.hp, wp->cur.maxHp, wp->cur.partyHp, wp->cur.partyMaxHp);
    statusWinDisp(camId, param);
    sDrawingTurned = FALSE;
    if (bar.rowFace != NULL) {
        bar.rowFace(-1);
    }
    sSplitTopFace = 0;
    sSplitPartyFace = 0;
    sSplitRowFace = NULL;
    wp->cur = keep;
    wp->y = y;
    wp->blink = blink;
    if (split) {
        wp->blinkTimer = timer; /* (counted down once a frame, by player 1's) */
    }
}

void portStatusWinDispSplit(CameraId camId, void* param) {
    PortHudSplitBar bar;
    if (wp == NULL || (wp->flags & STATUSWIN_FLAG_DISP_OFF) || !portSplitScreenShown() || sDrawingOther) {
        return;
    }
    memset(&bar, 0, sizeof(bar));
    if (portCoopSplitBar(&bar)) {
        portTurnedDisp(camId, param, &bar, TRUE);
    }
}

/* statusWinDisp, first: online, this screen's own bar turned for its player when that isn't Mario (port/hud.h
 * portCoopViewBar: a co-op guest playing the partner, Luigi or a companion; a watcher following such a player), as
 * split screen's other view has it; TRUE when drawn so */
static BOOL portViewTurned(CameraId camId, void* param) {
    PortHudSplitBar bar;
    if (sDrawingTurned || sDrawingOther) {
        return FALSE;
    }
    memset(&bar, 0, sizeof(bar));
    if (!portCoopViewBar(&bar)) {
        return FALSE;
    }
    portTurnedDisp(camId, param, &bar, FALSE);
    return TRUE;
}
#endif

#ifdef PORT_MODS
#include "port/hooks/src_statuswindow.inc"
#endif

#ifdef TARGET_PC
/* frame interpolation (port/src/aurora/interp_aurora.c): the HUD's slide in and out */
StatusWindowWork* portStatusWinWork(void) {
    return wp;
}
#endif
