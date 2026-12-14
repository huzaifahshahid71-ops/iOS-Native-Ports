// Battle menu drawing: the action, weapon-select and operation menus and the pieces they are built from.
#pragma optimize_for_size on
// FAKE: inlining off for the whole file (FAKES.md); without it 11 functions change length, e.g. DrawChangePartyWin 98 -> 259 instructions
#pragma dont_inline on
#ifdef TARGET_PC
#include "port/gameplus.h"
#endif
#ifdef TARGET_PC
#include "port/large_text.h" /* portHelpBoxWrap */
#include "port/badge_numbers.h" /* Exact numbers: an item's numbers under its help */
#include "port/platform.h"
#include "port/port_text.h"
#include "port/view.h"
#endif
#ifdef TTYD_BACKEND_AURORA
/* Remake mode: the command ring, the list rows, the help balloon and the scroll arrows in the remake's layouts
 * (port/src/aurora/remake_battle2d_aurora.c); each falls back to the game's drawing when it returns 0 */
#include "port/remake_icons.h"
#define REMAKE_ROW_X(what, gcX) portRemakeCmdRowX((what), (gcX))
#else
#define REMAKE_ROW_X(what, gcX) (gcX)
#endif
#include "port_hook.h"
#include "version.h"
#include "battle/battle_menu_disp.h"
#include "pc_call.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_unit.h"
#include "system.h"
#include "battle/battle_database_common.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "battle/battle.h"
#include "battle/battle_disp.h"
#include "battle/battle_item_data.h"
#include "libc_decls.h"
// FAKE: battle_menu_disp.c calls FontDrawStringCenterMtx through this prototype (the types it was compiled with) instead of the one in manager/fontmgr.h; same registers, behaviour-identical.
typedef void (*FontDrawStringCenterMtxLocalFn)(Mtx, const char*);

#define WP_SUBMENU(wp) ((wp)->commandMenu.subMenu)

#ifdef TARGET_PC
#include "port/pm64.h"
#include "port/spm.h" /* a Pixl row's picture (portSpmPixlIconForce) */
#include "port/superluigi.h" /* a Luigi's partner's row: his picture (portSlFriendIconForce), his look */
#include "port/members.h"
#include "port/look_hp.h" /* each look's own HP ($TTYD_PARTY_HP_LOG) */
#include "port/speech.h"
/* Read text aloud's "Messages and menus" (port/include/port/speech.h): the ring's command and each list's row
 * under the cursor, its cost and its help, each read when it changes (the ring is drawn under an open list
 * too: each keeps its own last line). name: the row's text as drawn; help: its message's name; cost -1 for
 * the ring. */
static char sLastBattleRing[128], sLastBattleRow[600];

/* the Change Partner list's row of kind rowKind (battle_seq_command.c _btlcmd_MakePartyTable: the engine's kind, its
 * look and Luigi's partner's bits): its member's own picture, whoever is worn in its place now. pixl: a Pixl row's
 * Pixl, -1 for every other row (a TTYD partner's own, never the Pixl worn on her); luigi: a Luigi's partner's row's
 * friend, -1 for every other row (never the friend worn on that engine: 0.7.0 playtest 3, every row wore Blooey's
 * picture while he was out) */
static void btlPartyRowFaces(s32 rowKind, s32* pixl, s32* luigi) {
    const s32 look = PM64_BTL_LOOK_OF(rowKind);
    *luigi = PM64_BTL_LUIGI_OF(rowKind) > 0 ? PM64_BTL_LUIGI_OF(rowKind) : -1;
    *pixl = *luigi < 0 && look > PM64_LOOK_PIXL && look != PM64_LOOK_TTYD
                ? portSpmPixlNthOn(BattleTransPartyId((BattleUnitType)PM64_BTL_KIND_OF(rowKind)), look - PM64_LOOK_PIXL)
                : -1;
}

/* "[partner icons] Change Partner row 2 of 6: Koops (member 2), icon 0x156, picture: own": each row's member and the
 * picture it is drawn with, once each time the list opens (testpass rows: no row wears another member's) */
static void btlPartyIconLog(const BattleCommandParty* items, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        const s32 kind = items[i].kind, look = PM64_BTL_LOOK_OF(kind);
        const s32 eng = BattleTransPartyId((BattleUnitType)PM64_BTL_KIND_OF(kind));
        s32 pixl, luigi, m;
        char pic[64];
        btlPartyRowFaces(kind, &pixl, &luigi);
        if (luigi > 0) {
            m = portMemberOfLuigi(luigi);
            snprintf(pic, sizeof(pic), "Luigi's partner %d's own", (int)luigi);
        } else if (pixl > 0) {
            m = portMemberOfPixl(pixl);
            snprintf(pic, sizeof(pic), "Pixl %d's own", (int)pixl);
        } else if (look >= 1 && look < PM64_LOOK_PIXL) {
            m = portMemberOfPm64(look);
            snprintf(pic, sizeof(pic), "Paper Mario 64 partner %d's own", (int)look);
        } else {
            m = eng;
            snprintf(pic, sizeof(pic), "own");
        }
        printf("[partner icons] Change Partner row %d of %d: %s (member %d), icon 0x%x, picture: %s%s\n", (int)i + 1,
               (int)count, items[i].name != NULL ? items[i].name : "?", (int)m, (unsigned)items[i].icon, pic,
               items[i].enabled ? "" : " (greyed)");
    }
    fflush(stdout);
}

static void portSpeakBattleRingReset(void) {
    sLastBattleRing[0] = '\0';
    sLastBattleRow[0] = '\0';
    portSpeechMenuAgain();
}

static void portSpeakBattleRow(const char* name, s32 cost, const char* help) {
    char line[600];
    const char* text = help != NULL ? msgSearch(help) : NULL;
    if (cost < 0) { /* the ring */
        if (name == NULL || strcmp(name, sLastBattleRing) == 0) {
            return;
        }
        snprintf(sLastBattleRing, sizeof(sLastBattleRing), "%s", name);
        sLastBattleRow[0] = '\0'; /* a list opened from it is read from its first row again */
        portSpeechMenu(name);
        return;
    }
    if (cost > 0) {
        snprintf(line, sizeof(line), "%s, %d %s. %s", name != NULL ? name : "", (int)cost,
                 msgSearch("btl_cost_disp_FP"), text != NULL ? text : "");
    } else {
        snprintf(line, sizeof(line), "%s. %s", name != NULL ? name : "", text != NULL ? text : "");
    }
    if (strcmp(line, sLastBattleRow) == 0) {
        return;
    }
    snprintf(sLastBattleRow, sizeof(sLastBattleRow), "%s", line);
    portSpeechMenu(line);
}

#include "mario/mario_pouch.h"
/* $TTYD_PARTY_HP_LOG (tests, GitHub #42): the Change Partner list's HP as each row draws it, against the
 * partner's own: the one out (a battle unit of that kind on Mario's side) its unit's HP, the others the
 * pouch's. 0.4.1 read the rows at the disc's 32-bit stride (0x18 bytes, HP at 0x14) and drew other bytes. */
static void portPartyRowHpCheck(s32 row, s32 kind, s32 hp, s32 maxHp) {
    static s32 sLast[16][3];
    static s32 sOn = -1;
    BattleWork* wp = _battleWorkPointer;
    const s32 base = PM64_BTL_KIND_OF(kind);
    s32 realHp;
    s32 realMax;
    const char* from = "pouch";
    s32 i;

    if (sOn < 0) {
        sOn = getenv("TTYD_PARTY_HP_LOG") != NULL;
    }
    if (!sOn || row < 0 || row >= 16 || base < TYPE_PARTNER_MIN || base >= TYPE_PARTNER_MAX) {
        return;
    }
    realHp = pouchGetPtr()->partyData[BattleTransPartyId(base)].currentHP;
    realMax = pouchGetPtr()->partyData[BattleTransPartyId(base)].maximumHP;
    {
        /* a look put away (port/look_hp.h): its own HP, not the place's */
        const s32 host = BattleTransPartyId(base), rowLook = PM64_BTL_LOOK_OF(kind);
        const s32 look = PM64_BTL_LUIGI_OF(kind) > 0 ? PORT_LOOK_LUIGI + PM64_BTL_LUIGI_OF(kind)
                         : rowLook == 0              ? portPartnerLookNow(host)
                         : rowLook == PM64_LOOK_TTYD ? 0
                         : rowLook > PM64_LOOK_PIXL ? PORT_LOOK_PIXL + portSpmPixlNthOn(host, rowLook - PM64_LOOK_PIXL)
                                                    : rowLook;
        int keptHp, keptMax;
        if (portLookHpOf(host, look, &keptHp, &keptMax)) {
            realHp = keptHp;
            realMax = keptMax;
            from = "kept";
            i = BATTLE_UNIT_MAX; /* (not the unit out's) */
        } else if (PM64_BTL_LUIGI_OF(kind) > 0 && portMemberWorn(host) != portMemberOfLuigi(PM64_BTL_LUIGI_OF(kind))) {
            /* (a friend of Luigi's not on his place yet, his host not joined: nobody's HP is in the pouch there) */
            portMemberHp(portMemberOfLuigi(PM64_BTL_LUIGI_OF(kind)), &keptHp, &keptMax);
            realHp = keptHp;
            realMax = keptMax;
            from = "his own";
            i = BATTLE_UNIT_MAX;
        } else {
            i = 0;
        }
    }
    for (; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u != NULL && u->alliance == 0 && u->currentKind == base && !(u->flags & UNIT_FLAG_NOT_ACTIVE_PARTNER)) {
            realHp = u->currentHp;
            realMax = u->maxHp;
            from = "out";
            break;
        }
    }
    /* (once per row until its kind, numbers or source change: out to the pouch on a swap) */
    if (sLast[row][0] == (kind + 1) * 2 + (from[0] == 'o') && sLast[row][1] == hp && sLast[row][2] == maxHp) {
        return;
    }
    sLast[row][0] = (kind + 1) * 2 + (from[0] == 'o');
    sLast[row][1] = hp;
    sLast[row][2] = maxHp;
    printf("[partyhp] row %d kind 0x%x: drawn %d/%d, real %d/%d (%s)%s\n", (int)row, (unsigned)kind, (int)hp,
           (int)maxHp, (int)realHp, (int)realMax, from, hp == realHp && maxHp == realMax ? "" : " MISMATCH");
    fflush(stdout);
}
#endif

#ifdef TARGET_PC
#include "port/menu_tap.h"
#include "port/crowd.h"
#include "battle/battle_pad.h" /* (portBattleMenuMouse: a key's move takes the ring's turn back) */
#include "pmario_sound.h"
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <string.h>
#include "port/story_test.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/hud.h"
#endif
/* The mouse in the battle menus (port/src/common/menu_tap_pc.c): where the last frame put the ring's
 * settled icons (drawn about 27 above that point; the front one's bubble from 76 left to 62 right of it,
 * 20 to 65 above) and the list's rows (a bar 304 x 24 from x -52, its bottom at y), in the 2D units. */
static Vec sPickIcon[BTL_MENU_RING_MAX];
static s32 sPickIconOn[BTL_MENU_RING_MAX];
static u32 sPickIconFrame;
static f32 sPickRowY[7];
static s32 sPickRowIdx[7];
static u32 sPickRowFrame;
/* the rows' sides and height (the game's bar; remake mode: the remake's rows, port/include/port/remake_icons.h) */
static f32 sPickRowX0 = -52.0f;
static f32 sPickRowX1 = 252.0f;
static f32 sPickRowH = 24.0f;
#ifdef TTYD_BACKEND_AURORA
/* the frame a list sub-menu last laid out its icons (DrawSubMenuCommonProcess): its iconStates are the list's */
static u32 sPortSubMenuFrame = ~0u;
#endif

int portBattleMenuPick(int list, int* click) {
    f32 gx;
    f32 gy;
    f32 d;
    f32 best = 28.0f * 28.0f;
    s32 hit = -1;
    s32 i;

    *click = portMenuPoint(&gx, &gy);
    if (*click == 0) {
        return -1;
    }
#ifdef TTYD_BACKEND_AURORA
    portHudBattleMenuPoint(list != 0, &gx, &gy); /* HUD size: the menus as drawn (port/hud.h) */
#endif
    if (list == 0) {
        if (VIGetRetraceCount() - sPickIconFrame > 2) {
            return -1;
        }
#ifdef TTYD_BACKEND_AURORA
        {
            /* remake mode: the chosen one's balloon, the others' discs (their sizes the remake's) */
            f32 bw, bh, by, cw, ch, cy;
            if (portRemakeCmdButtonRect(1, &bw, &bh, &by) && portRemakeCmdButtonRect(0, &cw, &ch, &cy)) {
                best = cw * cw;
                for (i = 0; i < BTL_MENU_RING_MAX; i++) {
                    if (sPickIconOn[i] == 2 && gx >= sPickIcon[i].x - bw && gx <= sPickIcon[i].x + bw &&
                        gy >= sPickIcon[i].y + by - bh && gy <= sPickIcon[i].y + by + bh) {
                        return i;
                    }
                    d = (gx - sPickIcon[i].x) * (gx - sPickIcon[i].x) +
                        (gy - sPickIcon[i].y - cy) * (gy - sPickIcon[i].y - cy);
                    if (sPickIconOn[i] == 1 && d < best) {
                        best = d;
                        hit = i;
                    }
                }
                return hit;
            }
        }
#endif
        for (i = 0; i < BTL_MENU_RING_MAX; i++) {
            if (sPickIconOn[i] == 2 && gx >= sPickIcon[i].x - 76.0f && gx <= sPickIcon[i].x + 62.0f &&
                gy >= sPickIcon[i].y + 20.0f && gy <= sPickIcon[i].y + 65.0f) {
                return i; /* the front one's bubble */
            }
            d = (gx - sPickIcon[i].x) * (gx - sPickIcon[i].x) + (gy - sPickIcon[i].y - 27.0f) * (gy - sPickIcon[i].y - 27.0f);
            if (sPickIconOn[i] == 1 && d < best) {
                best = d;
                hit = i;
            }
        }
        return hit;
    }
    if (VIGetRetraceCount() - sPickRowFrame > 2 || gx < sPickRowX0 || gx > sPickRowX1) {
        return -1;
    }
    for (i = 0; i < 7; i++) {
        if (sPickRowIdx[i] >= 0 && gy >= sPickRowY[i] && gy < sPickRowY[i] + sPickRowH) {
            return sPickRowIdx[i];
        }
    }
    return -1;
}

/**
 * The mouse on the command ring (list 0) or a sub-menu's list (1), each frame the menu takes input:
 * the row under the pointer gets the cursor; the icon under it is turned to the front a step at a time,
 * as the stick does. Returns TRUE when a click chose the cursor's one (A).
 */
int portBattleMenuMouse(int list) {
    static s32 sTarget = -1; /* the ring icon being turned to */
    BattleWork* wp = _battleWorkPointer;
    BattleSubMenu* menu = WP_SUBMENU(wp);
    BattleCursor* cursor;
    int click;
    s32 hit;
    s32 fwd;

    /* a battle menu up: B backs out on every controller, everyone's (a second player's partner turn reads
     * its own); the actions after it keep the bindings (port/include/port/menu_buttons.h) */
    portMenuMark(0xF);
    if (portAudienceThrowPending()) {
        /* an audience member winds up a throw: X goes for them (BattleCommandAttackAudienceCheck) from the
         * button the field has X on, as the game's own and Frankly's lesson have it, not backing out instead */
        portMenuMarkKeep(0xF, PAD_BUTTON_X);
    }
    if (menu == NULL || menu->cursor == NULL) {
        return FALSE;
    }
    cursor = menu->cursor;
    {
        /* the ring's turn toward a pointed-at entry is the pointer's until it gets there: a key, the stick or the
         * D-pad moving the ring (or A, B) meanwhile takes it back, and so does the menu going away (sTarget kept,
         * the next menu turned by itself toward an entry pointed at in an earlier one, and kept turning back to it
         * after each key's move: a keyboard player's choice stuck) */
        static u32 sLastFrame;
        const u32 now = VIGetRetraceCount();
        if (now - sLastFrame > 30u || /* (a ring's turn skips this for a few frames; a menu gone, far more) */
            BattlePadCheckTrigger(BTL_PAD_STICK_UP | BTL_PAD_STICK_DOWN | BTL_PAD_STICK_LEFT | BTL_PAD_STICK_RIGHT |
                                  PAD_BUTTON_UP | PAD_BUTTON_DOWN | PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT | PAD_BUTTON_A |
                                  PAD_BUTTON_B)) {
            sTarget = -1;
        }
        sLastFrame = now;
    }
    hit = portBattleMenuPick(list, &click);
    if (list != 0) {
        sTarget = -1;
        if (hit < 0 || hit >= cursor->count) {
            return FALSE;
        }
        if (hit == cursor->absPos) {
            return click == 1;
        }
        cursor->absPos = hit;
        psndSFXOn("SFX_BTL_CURSOR_MOVE2");
        return FALSE;
    }
    if (hit >= 0 && hit < cursor->count) {
        if (hit == cursor->absPos && sTarget < 0 && click == 1) {
            return TRUE;
        }
        sTarget = hit;
    }
    if (sTarget == cursor->absPos || sTarget >= cursor->count) {
        sTarget = -1;
    } else if (sTarget >= 0 && menu->scrollState == 1) {
        fwd = (sTarget - cursor->absPos + cursor->count) % cursor->count;
        cursor->absPos = fwd * 2 <= cursor->count ? (cursor->absPos + 1) % cursor->count
                                                  : (cursor->absPos + cursor->count - 1) % cursor->count;
        psndSFXOn("SFX_BTL_CURSOR_MOVE1");
    }
    return FALSE;
}

/* tests (flows_pc.c's "bact:TYPE" and "brow:KEY", a click or a finger there): where on the screen, in the 2D units
 * the pointer comes in, the command ring's entry of act type `type` is (its bubble, or its disc), and the open list's
 * row whose move's name tag ends in `key`; 0 when not drawn last frame */
int portBattleMenuActPlace(int type, float* gx, float* gy) {
    BattleWork* wp = _battleWorkPointer;
    s32 i;
    if (wp == NULL || VIGetRetraceCount() - sPickIconFrame > 2) {
        return 0;
    }
    for (i = 0; i < BTL_MENU_RING_MAX; i++) {
        if (sPickIconOn[i] != 0 && wp->commandMenu.act[i].type == type) {
            f32 dy = sPickIconOn[i] == 2 ? 42.0f : 27.0f;
#ifdef TTYD_BACKEND_AURORA
            f32 bw, bh, by, cw, ch, cy;
            if (portRemakeCmdButtonRect(1, &bw, &bh, &by) && portRemakeCmdButtonRect(0, &cw, &ch, &cy)) {
                dy = sPickIconOn[i] == 2 ? by : cy;
            }
#endif
            *gx = sPickIcon[i].x - (sPickIconOn[i] == 2 ? 7.0f : 0.0f);
            *gy = sPickIcon[i].y + dy;
#ifdef TTYD_BACKEND_AURORA
            portHudBattleMenuUnpoint(0, gx, gy);
#endif
            return 1;
        }
    }
    return 0;
}

int portBattleMenuRowPlace(const char* key, float* gx, float* gy) {
    BattleWork* wp = _battleWorkPointer;
    BattleSubMenu* menu;
    s32 i;
    const size_t k = strlen(key);
    if (wp == NULL || (menu = WP_SUBMENU(wp)) == NULL || menu->weapons == NULL ||
        VIGetRetraceCount() - sPickRowFrame > 2) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        const BattleWeapon* w = sPickRowIdx[i] >= 0 && sPickRowIdx[i] < 21 ? menu->weapons[sPickRowIdx[i]].weapon : NULL;
        const size_t n = w != NULL && w->name != NULL ? strlen(w->name) : 0;
        if (n >= k && strcmp(w->name + n - k, key) == 0) {
            *gx = (sPickRowX0 + sPickRowX1) * 0.5f;
            *gy = sPickRowY[i] + sPickRowH * 0.5f;
#ifdef TTYD_BACKEND_AURORA
            portHudBattleMenuUnpoint(1, gx, gy);
#endif
            return 1;
        }
    }
    return 0;
}
#endif

void DrawMultiItemWin(void);
static void DrawSubMenuCommonProcess(f32* x, f32* y, Mtx* a, Vec* b, f32* c, Mtx* d);
static void DrawMainIcon(BattleSubMenu* menu, BattleCommandAct* acts, Mtx* a, Vec* b, f32* c);
#if VERSION <= VERSION_DEMO_JP
static void DrawSubIcon(BattleSubMenu* menu, Mtx* a, s32* enabled, u16* icons, const char** names, s32* costs, s32* p34, void* party);
#else
static void DrawSubIcon(BattleSubMenu* menu, Mtx* a, s32* enabled, u16* icons, const char** names, s32* costs, s32* p34, void* party, s32 y);
#endif
static void DrawMenuCursorAndScrollArrow(const Vec* v);
static void DrawMenuHelpWin(const char* help, f32 x, f32 y);
void DrawChangePartyWin(void);
void DrawOperationWin(void);
void DrawWeaponWin(void);
void DrawMainMenu(BattleWork* wp);
static void DrawMenuPinchMark(void);
#include "battle/battle_audience.h"
#include "driver/camdrv.h"
#include "driver/icondrv.h"
#include "pmario_sound.h"
#if VERSION <= VERSION_DEMO_JP
static void DrawSubIconSub(BattleSubMenu* menu, s32 i, Mtx m, s32 enabled, u16 icon, const char* name, s32 cost, s32 p34, void* party);
#else
static void DrawSubIconSub(BattleSubMenu* menu, s32 i, Mtx m, s32 enabled, u16 icon, const char* name, s32 cost, s32 p34, void* party, s32 y);
#endif
static void DrawMainIconCircle(BattleSubMenu* menu, BattleCommandAct* act, Mtx m, Vec v, f32 s);
static void DrawMainIconHukidasi(BattleSubMenu* menu, BattleCommandAct* act, Mtx m, f32 s);
static void DrawMenuPartyChangeButton_Sub(u32 id, f32 x, f32 y, f32 angle);
static void DrawMenuPartyChangeButton(void);
static void DrawSubMenuCommonProcessSub1(BattleSubMenu* menu, BattleCursor* cursor, s32 prev, s32 key);
#include "mario/mariost.h"
#include "sdk/texPalette.h"
#include "icon_ids.h"
#ifdef PORT_MODS
#include "port/hooks/src_battle_battle_menu_disp.h"
#endif
static void GetRingCenter(Vec* out);
static void GetRingOffset(f32 angle, f32* x, f32* y);
/**
 * Angles in degrees of the command icons around the battle menu's ring, one row each for 3, 4 and 5 commands
 * (indexed by the icon's slot); used to place and turn the icons when the ring spins.
 */
#ifdef TARGET_PC
/* (and for six: Brothers mode's Bros. entry, port/include/port/bros_attacks.h) */
f32 kakutable[4][6] = {{240.0f, 120.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                       {270.0f, 180.0f, 90.0f, 0.0f, 0.0f, 0.0f},
                       {270.0f, 203.0f, 157.0f, 90.0f, 0.0f, 0.0f},
                       {270.0f, 222.0f, 180.0f, 138.0f, 90.0f, 0.0f}};
#else
f32 kakutable[3][5] = {{240.0f, 120.0f, 0.0f, 0.0f, 0.0f}, {270.0f, 180.0f, 90.0f, 0.0f, 0.0f}, {270.0f, 203.0f, 157.0f, 90.0f, 0.0f}};
#endif

//.sdata
GXColor seleItemCoordCol = {0xFF, 0xC0, 0xC0, 0xCF};

/**
 * Cycles seleItemCoordCol, the highlight colour of the selected list row, one step per frame through pale red,
 * yellow, green, cyan, blue and magenta (each channel between 0xC0 and 0xFF).
 * Called every frame from BattleCommandDisplay.
 */
void PORT_HOOKABLE(SelectedItemCoordinateColorUpDate)(void) {
    static s8 seq;
    switch (seq) {
        case 0:
            if (++seleItemCoordCol.g == 0xFF) {
                seq = 1;
            }
            break;
        case 1:
            if (--seleItemCoordCol.r == 0xC0) {
                seq = 2;
            }
            break;
        case 2:
            if (++seleItemCoordCol.b == 0xFF) {
                seq = 3;
            }
            break;
        case 3:
            if (--seleItemCoordCol.g == 0xC0) {
                seq = 4;
            }
            break;
        case 4:
            if (++seleItemCoordCol.r == 0xFF) {
                seq = 5;
            }
            break;
        case 5:
            if (--seleItemCoordCol.b == 0xC0) {
                seq = 0;
            }
            break;
    }
}

/**
 * TRUE when the command menu may take input: the current sub-menu has finished opening (shown),
 * or an audience attack check has fired (commandMenu.attackAudience).
 * Polled by the battle_seq_command.c menu loops.
 */
BOOL PORT_HOOKABLE(BattleMenuKeyOKInACT)(BattleWork* wp) {
    if (!wp->commandMenu.attackAudience && !WP_SUBMENU(wp)->shown) {
        return FALSE;
    }
    return TRUE;
}

/**
 * Loads battle/common/battle_common.tpl, the textures for the command ring, list rows and DANGER/PERIL marks,
 * into wp->menuTex; called from btlDispInit.
 */
void PORT_HOOKABLE(battleMenuDispInit)(void) {
    BattleWork* wp = _battleWorkPointer;
    char path[256];

    sprintf(path, "%s/battle/common/battle_common.tpl", getMarioStDvdRoot());
    wp->menuTex = fileAlloc(path, 4);
}

/** Frees the battle menu textures loaded by battleMenuDispInit; called at battle end. */
void PORT_HOOKABLE(battleMenuDispEnd)(void) {
    fileFree(_battleWorkPointer->menuTex);
}

/**
 * Screen-space centre of the command ring: the acting unit's screen position moved 22.5 right and 105 up,
 * with x kept at -180 or more so the ring stays on screen.
 */
static void GetRingCenter(Vec* out) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* unit = BattleGetUnitPtr(wp, wp->activeUnitId);

    btlGetScreenPoint(&unit->position, out);
#ifdef TARGET_PC
    if (portViewMirrored()) {
        /* mirror mode: the ring beside the unit on the flipped side, kept on screen there */
        out->x -= 22.5f;
        out->y += 105.0f;
        out->z = 0.0f;
        if (out->x >= 180.0f) {
            out->x = 180.0f;
        }
        return;
    }
#endif
    out->x += 22.5f;
    out->y += 105.0f;
    out->z = 0.0f;
    if (out->x <= -180.0f) {
        out->x = -180.0f;
    }
}

/**
 * Offset of a ring icon at angle (radians, 0 = front/bottom of the ring) on the 80 x 35 ellipse of the command
 * ring.
 */
static void GetRingOffset(f32 angle, f32* x, f32* y) {
    f32 t = 4.712389f - angle;
    *x = 80.0f * (f32)cos(t);
#ifdef TTYD_BACKEND_AURORA
    *y = portRemakeCmdRingHeight(35.0f) * (f32)sin(t); /* (the remake's ring is taller) */
#else
    *y = 35.0f * (f32)sin(t);
#endif
}

/**
 * Draws the command-ring icons back to front (sorted by y, so the far side of the ring goes first):
 * the selected one as a speech-bubble label (iconFlags bit 1), the rest as round icons.
 * Only icons with iconFlags bit 0 are drawn.
 */
#ifdef TARGET_PC
/* PC port (port/src/common/ui_kit_pc.c): where the command ring's icons were last drawn, 2D units, y up (left,
 * bottom, right, top), so the port's notices at the top stand clear of it (drawn after them, its icons lay over
 * a roguelike's "Revived!") */
static f32 sPortRingRect[4];
static u32 sPortRingFrame;
static s32 sPortRingAny;
static void portRingRectBegin(void) {
    sPortRingAny = 0;
    sPortRingFrame = gp != NULL ? gp->retraceCount : 0;
}
static void portRingRectAdd(f32 x0, f32 y0, f32 x1, f32 y1) {
    if (!sPortRingAny) {
        sPortRingRect[0] = x0;
        sPortRingRect[1] = y0;
        sPortRingRect[2] = x1;
        sPortRingRect[3] = y1;
        sPortRingAny = 1;
        return;
    }
    sPortRingRect[0] = x0 < sPortRingRect[0] ? x0 : sPortRingRect[0];
    sPortRingRect[1] = y0 < sPortRingRect[1] ? y0 : sPortRingRect[1];
    sPortRingRect[2] = x1 > sPortRingRect[2] ? x1 : sPortRingRect[2];
    sPortRingRect[3] = y1 > sPortRingRect[3] ? y1 : sPortRingRect[3];
}
int portBattleRingRect(float out[4]);
int portBattleRingRect(float out[4]) {
    if (!sPortRingAny || gp == NULL || gp->retraceCount - sPortRingFrame > 2) {
        return 0;
    }
    out[0] = sPortRingRect[0];
    out[1] = sPortRingRect[1];
    out[2] = sPortRingRect[2];
    out[3] = sPortRingRect[3];
    return 1;
}
#endif

static void DrawMainIcon(BattleSubMenu* menu, BattleCommandAct* acts, Mtx* a, Vec* b, f32* c) {
    s32 order[BTL_MENU_RING_MAX];
    f32 z[BTL_MENU_RING_MAX + 1];
    BattleWork* wp = _battleWorkPointer;
    BattleCursor* cursor;
    f32 tf;
    s32 ti;
    s32 i;
    s32 j;
    s32 k;

    if (BattleGetUnitPtr(wp, wp->activeUnitId)->currentKind == UNIT_MARIO) {
        cursor = &wp->commandMenu.cursor[0];
    } else {
        cursor = &wp->commandMenu.cursor[1];
    }
    for (i = 0; i < cursor->count; i++) {
        order[i] = i;
        z[i] = b[i].y;
    }
    for (i = 0; i < cursor->count - 1; i++) {
        for (j = i + 1; j < cursor->count; j++) {
            if (z[i] < z[j]) {
                tf = z[i];
                ti = order[i];
                z[i] = z[j];
                order[i] = order[j];
                z[j] = tf;
                order[j] = ti;
            }
        }
    }
#ifdef TARGET_PC
    portRingRectBegin();
#endif
    for (i = 0; i < cursor->count; i++) {
        k = order[i];
#ifdef TARGET_PC
        if (menu->iconFlags[k] & 1) {
            /* (an icon about 32 round; the chosen one's bubble 20 right of it, with its name) */
            portRingRectAdd(b[k].x - 24.0f, b[k].y - 24.0f, b[k].x + ((menu->iconFlags[k] & 2) ? 130.0f : 24.0f),
                            b[k].y + 24.0f);
        }
#endif
#ifdef TTYD_BACKEND_AURORA
        if ((menu->iconFlags[k] & 1) && portRemakeCmdOn()) {
            /* the remake's button: its depth round the ring from its height over the ring's middle */
            Vec ctr;
            const f32 ry = portRemakeCmdRingHeight(35.0f);
            const BOOL chosen = (menu->iconFlags[k] & 2) != 0;
            f32 depth;
            GetRingCenter(&ctr);
            depth = ry > 0.0f ? (b[k].y - ctr.y + ry) / (2.0f * ry) : 0.0f;
            /* (on its way to where it waits while its list is up: iconState 0, DrawSubMenuCommonProcess) */
            const BOOL subMenu = sPortSubMenuFrame == VIGetRetraceCount();
            const f32 move01 = subMenu && menu->iconState[k] == 0   ? (f32)menu->iconTimer[k] / (f32)FPS_FRAMES(12)
                               : subMenu && menu->iconState[k] == 1 ? 1.0f
                                                                    : -1.0f;
            if (portRemakeCmdButtonDisp(a[k], c[k], depth, chosen, acts[k].enabled == 1,
                                        acts[k].icon ? acts[k].icon : ICON_18B, acts[k].name, move01)) {
                /* (its disc about 90 round on (0, 20); the chosen one's balloon 160 x 100) */
                portRingRectAdd(b[k].x - (chosen ? 80.0f : 45.0f), b[k].y - 30.0f, b[k].x + (chosen ? 80.0f : 45.0f),
                                b[k].y + 70.0f);
                if (chosen) {
                    portSpeakBattleRow(acts[k].name, -1, NULL); /* the ring's command in front */
                }
                continue;
            }
        }
#endif
        if (menu->iconFlags[k] & 1) {
            if (menu->iconFlags[k] & 2) {
                DrawMainIconHukidasi(menu, &acts[k], a[k], c[k]);
            } else {
                DrawMainIconCircle(menu, &acts[k], a[k], b[k], c[k]);
            }
        }
    }
}

#ifdef TTYD_BACKEND_AURORA
#include "port/remake_icons.h"
/* Remake menus and windows (port/settings/hd/remake_ui_table.inc): with the remake's ring disc or command balloon in
 * place of picture id, it is drawn in its own light (its colour times the vertex colour and TEV colour 0) instead of
 * as a shape only (the game's pictures are white masks) */
static void portRemakeRingLight(TEXPalette* tpl, u32 id) {
    if (!portRemakeUiHasTex(tpl, id)) {
        return;
    }
    GXSetNumTevStages(2);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
}
#endif

/**
 * Hukidasi = speech bubble.
 * Draws the selected command as a bubble with its icon and name,
 * with a drop shadow that shifts as the bubble turns about y by s degrees; disabled commands are greyed.
 * The US release squeezes names wider than 90 units.
 */
static void DrawMainIconHukidasi(BattleSubMenu* menu, BattleCommandAct* act, Mtx m, f32 s) {
    GXColor tev;
    GXColor col;
    Mtx rot;
    Mtx scl;
    Mtx trn;
    Mtx out;
    GXTexObj texobj;
    BattleWork* wp = _battleWorkPointer;
    CameraEntry* cam;
    const char* name;
    u16 icon;
    f32 rad;
    f32 ofs;

    cam = camGetPtr(CAMERA_2D);
    btlDispGXInit2D();
    tev = (GXColor){0xE1, 0xE1, 0xE1, 0xFF};
    GXSetTevColor(GX_TEVREG0, tev);
    GXSetNumTevStages(1);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    PSMTXScale(scl, 1.0f, 1.0f, 1.0f);
    PSMTXTrans(trn, 0.0f, -5.0f, 0.0f);
    rad = 0.017453292f * s;
    PSMTXRotRad(rot, 'y', rad);
    PSMTXConcat(m, rot, out);
    PSMTXConcat(out, scl, out);
    PSMTXConcat(out, trn, out);
    PSMTXConcat(cam->view, out, out);
    GXLoadPosMtxImm(out, 0);
    TEXGetGXTexObjFromPalette(*wp->menuTex->data, &texobj, 1);
    GXLoadTexObj(&texobj, GX_TEXMAP0);
#ifdef TTYD_BACKEND_AURORA
    portRemakeRingLight(*wp->menuTex->data, 1);
#endif
    if (s >= 0.0f && s <= 180.0f) {
        ofs = 4.0f - 8.0f * s / 180.0f;
    }
    if (s >= 180.0f && s <= 360.0f) {
        ofs = -4.0f + 8.0f * (s - 180.0f) / 180.0f;
    }
    if (menu->iconsArrived == 0) {
        btlDispGXQuads2D(64.0f + ofs, 76.0f, -64.0f + ofs, -4.0f, 0, 0, 0, 0x80);
        btlDispGXQuads2D(64.0f, 80.0f, -64.0f, 0.0f, 0xFF, 0xFF, 0xFF, 0xFF);
    } else {
        btlDispGXQuads2D(-64.0f + ofs, 76.0f, 64.0f + ofs, -4.0f, 0, 0, 0, 0x80);
        btlDispGXQuads2D(-64.0f, 80.0f, 64.0f, 0.0f, 0xFF, 0xFF, 0xFF, 0xFF);
    }
    PSMTXTrans(trn, -67.0f, 20.0f, 0.0f);
    PSMTXScale(scl, 1.0f, 1.0f, 1.0f);
    PSMTXRotRad(rot, 'y', rad);
    PSMTXConcat(m, rot, out);
    PSMTXConcat(out, trn, out);
    PSMTXConcat(out, scl, out);
    icon = act->icon;
    if (!icon) {
        icon = ICON_18B;
    }
    if (act->enabled == 1) {
        iconDispGx2(out, ICON_DISP_2D, icon);
    } else {
        iconDispGx2(out, ICON_DISP_2D | ICON_FLAG_GRAYSCALE, icon);
    }
    name = act->name;
#ifdef TARGET_PC
    portSpeakBattleRow(name, -1, NULL); /* the ring's command in front */
#endif
    PSMTXTrans(trn, 0.0f, 52.5f, 0.0f);
#if VERSION >= VERSION_US
    {
        // US: long command names are squeezed to 90 units wide
        f32 w = FontGetMessageWidth(name);
        PSMTXScale(scl, w > 90.0f ? 0.9f * (90.0f / w) : 0.9f, 0.9f, 0.9f);
    }
#else
    PSMTXScale(scl, 0.9f, 0.9f, 0.9f);
#endif
    PSMTXRotRad(rot, 'y', rad);
    PSMTXConcat(m, rot, out);
    PSMTXConcat(out, trn, out);
    PSMTXConcat(out, scl, out);
    FontDrawStart();
    if (act->enabled == 1) {
        col = (GXColor){0x00, 0x00, 0x00, 0xFF};
    } else {
        col = (GXColor){0x80, 0x80, 0x80, 0xFF};
    }
    FontDrawColor(col);
    ((FontDrawStringCenterMtxLocalFn)FontDrawStringCenterMtx)(out, name);
}

/**
 * Draws one round command icon on the ring, turned about y by s degrees,
 * scaled and darkened by its depth v.z so the far side of the ring looks smaller and dimmer;
 * disabled commands are greyed.
 */
static void DrawMainIconCircle(BattleSubMenu* menu, BattleCommandAct* act, Mtx m, Vec v, f32 s) {
    GXColor tev;
    Mtx rot;
    Mtx scl;
    Mtx trn;
    Mtx out;
    GXTexObj texobj;
    BattleWork* wp = _battleWorkPointer;
    CameraEntry* cam;
    u8 c;
    u16 icon;
    f32 rad;
    f32 ofs;
    f32 sc;
    s32 i;
    s32 j;

    cam = camGetPtr(CAMERA_2D);
    c = 0xC0 - (s32)(1.5f * v.z);
    btlDispGXInit2D();
    tev = (GXColor){0xE1, 0xE1, 0xE1, 0xFF};
    GXSetTevColor(GX_TEVREG0, tev);
    GXSetNumTevStages(1);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    sc = 1.3f - 0.005f * v.z;
    PSMTXScale(scl, sc, sc, 1.0f);
    rad = 0.017453292f * s;
    PSMTXRotRad(rot, 'y', rad);
    PSMTXConcat(m, rot, out);
    PSMTXConcat(out, scl, out);
    PSMTXConcat(cam->view, out, out);
    GXLoadPosMtxImm(out, 0);
    TEXGetGXTexObjFromPalette(*wp->menuTex->data, &texobj, 0);
    GXLoadTexObj(&texobj, GX_TEXMAP0);
#ifdef TTYD_BACKEND_AURORA
    portRemakeRingLight(*wp->menuTex->data, 0);
#endif
    if (s >= 0.0f && s <= 180.0f) {
        ofs = (4.0f - 8.0f * s / 180.0f) / 1.3f;
    }
    if (s >= 180.0f && s <= 360.0f) {
        ofs = (-4.0f + 8.0f * (s - 180.0f) / 180.0f) / 1.3f;
    }
    {
        f32 pos[4][8] = {{-20.0f, 40.0f, 0.0f, 40.0f, 0.0f, 20.0f, -20.0f, 20.0f}, {20.0f, 40.0f, 20.0f, 20.0f, 0.0f, 20.0f, 0.0f, 40.0f}, {-20.0f, 20.0f, 0.0f, 20.0f, 0.0f, 0.0f, -20.0f, 0.0f}, {0.0f, 20.0f, 20.0f, 20.0f, 20.0f, 0.0f, 0.0f, 0.0f}};
        f32 uv[4][8] = {{0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f}};
        for (i = 0; i < 4; i++) {
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (j = 0; j < 7; j += 2) {
                btlDispGXPoint2D(ofs + pos[i][j], -4.0f / 1.3f + pos[i][j + 1], 0, 0, 0, 0x80, uv[i][j], uv[i][j + 1]);
            }
        }
        for (i = 0; i < 4; i++) {
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (j = 0; j < 7; j += 2) {
                btlDispGXPoint2D(pos[i][j], pos[i][j + 1], c, c, c, 0xFF, uv[i][j], uv[i][j + 1]);
            }
        }
    }
    PSMTXTrans(trn, 0.0f, 7.5f, 0.0f);
    sc = 0.66f * (1.3f - 0.005f * v.z);
    PSMTXScale(scl, sc, sc, 1.0f);
    PSMTXRotRad(rot, 'y', rad);
    PSMTXIdentity(rot);
    PSMTXConcat(m, rot, out);
    PSMTXConcat(out, scl, out);
    PSMTXConcat(out, trn, out);
    icon = act->icon;
    if (!icon) {
        icon = ICON_18B;
    }
    if (act->enabled == 1) {
        iconDispGxCol(out, ICON_DISP_2D, icon, (GXColor){c, c, c, 0xFF});

    } else {
        iconDispGxCol(out, ICON_DISP_2D | ICON_FLAG_GRAYSCALE, icon, (GXColor){c, c, c, 0xFF});
    }
}

/**
 * Draws the visible rows (up to 7) of a sub-menu list,
 * 24 units apart and shifted by the fractional part of scrollPos, through DrawSubIconSub.
 * The retail versions pass y on: in the US it is 1 to squeeze long party names,
 * in PAL it is the name width that labels are scaled down to fit.
 */
#if VERSION <= VERSION_DEMO_JP
static void DrawSubIcon(BattleSubMenu* menu, Mtx* a, s32* enabled, u16* icons, const char** names, s32* costs, s32* p34, void* party) {
#else
/** Retail signature: y is the name-width setting described above. */
static void DrawSubIcon(BattleSubMenu* menu, Mtx* a, s32* enabled, u16* icons, const char** names, s32* costs, s32* p34, void* party, s32 y) {
#endif
    Mtx out[7];
    Mtx m;
    BattleWork* wp = _battleWorkPointer;
    BattleCursor* cursor;
    f32 ofs;
    s32 i;

    BattleGetUnitPtr(wp, wp->activeUnitId);
    cursor = menu->cursor;
    ofs = menu->scrollPos - (f32)(s32)menu->scrollPos;
    ofs = 24.0f * ofs;
#ifdef TARGET_PC
    sPickRowFrame = VIGetRetraceCount(); /* the mouse: the rows drawn (portBattleMenuPick) */
    sPickRowX0 = -52.0f;
    sPickRowX1 = 252.0f;
    sPickRowH = 24.0f;
#endif
    for (i = 0; i < 7; i++) {
#ifdef TTYD_BACKEND_AURORA
        /* remake mode: the remake's rows at its list's place (Command_Layout Lct_Btn_Sub1, its pitch), each growing
         * in (Btn_Sub_In) where the game's flips in; the mouse and touch follow them */
        f32 rect[4];
        const f32 in01 = menu->rowState[i] == 1 ? (f32)menu->rowTimer[i] / (f32)FPS_FRAMES(12) : 1.0f;
        const BOOL remakeRow = portRemakeCmdRowPlace(i, ofs / 24.0f, in01, out[i], rect);
        if (remakeRow) {
            sPickRowX0 = rect[0];
            sPickRowX1 = rect[2];
            sPickRowH = rect[3] - rect[1];
        }
#endif
#ifdef TARGET_PC
        sPickRowIdx[i] = (s32)menu->scrollPos + i < cursor->count && (menu->rowFlags[i] & 1) ? (s32)menu->scrollPos + i : -1;
        sPickRowY[i] = 35.0f - 24.0f * i + ofs;
#endif
#ifdef TTYD_BACKEND_AURORA
        if (remakeRow) {
            sPickRowY[i] = rect[1];
        }
#endif
        if ((s32)menu->scrollPos + i < cursor->count && (menu->rowFlags[i] & 1)) {
#ifdef TTYD_BACKEND_AURORA
            if (!remakeRow)
#endif
            {
                PSMTXTrans(m, 100.0f, 35.0f - 24.0f * i + ofs, 0.0f);
                PSMTXConcat(m, a[i], out[i]);
            }
#if VERSION <= VERSION_DEMO_JP
            DrawSubIconSub(menu, i, out[i], enabled[i], icons[i], names[i], costs[i], p34[i], party);
#else
            DrawSubIconSub(menu, i, out[i], enabled[i], icons[i], names[i], costs[i], p34[i], party, y);
#endif
        }
    }
}

/**
 * Draws one sub-menu row: the row bar, icon (greyed when disabled), name, FP cost,
 * Star Power cost (btl_cost_disp_AP) and, for the partner list, HP/max HP.
 * The cursor row uses the cycling seleItemCoordCol; the top and bottom rows fade as the list scrolls.
 * The demos place the HP numbers differently; the US release squeezes party names over 150 units
 * and PAL scales names to the width y.
 */
#if VERSION <= VERSION_DEMO_JP
static void DrawSubIconSub(BattleSubMenu* menu, s32 i, Mtx m, s32 enabled, u16 icon, const char* name, s32 cost, s32 p34, void* party) {
#else
/** Retail signature: y selects the name squeezing described above. */
static void DrawSubIconSub(BattleSubMenu* menu, s32 i, Mtx m, s32 enabled, u16 icon, const char* name, s32 cost, s32 p34, void* party, s32 y) {
#endif
    BattleWork* wp = _battleWorkPointer;
    CameraEntry* cam;
    BattleCursor* cursor = menu->cursor;
    f32 frac;
    u8 alpha;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    Mtx scl;
    Mtx trn;
    Mtx out;
    GXTexObj texobj;
    s32 d1[3];
    s32 o1[3];
    s32 d2[3];
    s32 o2[3];
    s32 d3[3];
    s32 o3[3];
    char buf1[2];
    char buf2[2];
    char buf3[2];
    s32 j;
    s32 n;

    cam = camGetPtr(CAMERA_2D);
    frac = menu->scrollPos - ((s32)menu->scrollPos);
    alpha = 0xFF;
    if (i == 0) {
        alpha = 255.0f * (1.0f - frac);
    }
    if (i == 6) {
        alpha = 255.0f * frac;
    }
    j = ((s32)menu->scrollPos) + i;
    if (j == cursor->absPos) {
        r = seleItemCoordCol.r;
        g = seleItemCoordCol.g;
        b = seleItemCoordCol.b;
        a = alpha;
    } else {
        b = 0xFF;
        g = 0xFF;
        r = 0xFF;
        a = (144.0f * ((u8)alpha)) / 255.0f;
    }
#ifdef TTYD_BACKEND_AURORA
    /* the remake's row (an FP cost's orange end, a Star Power cost's blue one; the chosen row lifted and glowing) */
    if (!portRemakeCmdRowDisp(m, cost != 0 ? 1 : p34 != 0 ? 2 : 0, j == cursor->absPos, enabled == 1, alpha))
#endif
    {
        btlDispGXInit2D();
        PSMTXConcat(cam->view, m, out);
        GXLoadPosMtxImm(out, 0);
        TEXGetGXTexObjFromPalette(*wp->menuTex->data, &texobj, 2);
        GXLoadTexObj(&texobj, GX_TEXMAP0);
        btlDispGXQuads2D(-152.0f, 24.0f, -136.0f, 0.0f, r, g, b, a);
        btlDispGXQuads2D(152.0f, 24.0f, 136.0f, 0.0f, r, g, b, a);
        TEXGetGXTexObjFromPalette(*wp->menuTex->data, &texobj, 3);
        GXLoadTexObj(&texobj, GX_TEXMAP0);
        btlDispGXQuads2D(-136.0f, 24.0f, 136.0f, 0.0f, r, g, b, a);
    }
    PSMTXTrans(trn, REMAKE_ROW_X(0, -119.0f), 2.0f, 0.0f);
    PSMTXScale(scl, 0.5f, 0.5f, 1.0f);
    PSMTXConcat(m, trn, out);
    PSMTXConcat(out, scl, out);
    if (!((u16)icon)) {
        icon = ICON_18B;
    }
#ifdef TARGET_PC
    if (party != NULL) {
        /* (the partner list: a Paper Mario 64 row's icon as his face, port/pm64.h) */
        portPm64IconFace(PM64_BTL_LOOK_OF(((BattleCommandParty*)party)[j].kind) != PM64_LOOK_TTYD
                             ? PM64_BTL_LOOK_OF(((BattleCommandParty*)party)[j].kind)
                             : 0);
        {
            /* (each row its own member's picture: btlPartyRowFaces) */
            s32 pixl, luigi;
            btlPartyRowFaces(((BattleCommandParty*)party)[j].kind, &pixl, &luigi);
            portSpmPixlIconForce(pixl);
            portSlFriendIconForce(luigi);
        }
    }
#endif
    if (enabled == 1) {
        iconDispGxCol(out, ICON_DISP_2D, icon, (GXColor){0xFF, 0xFF, 0xFF, alpha});
    } else {
        iconDispGxCol(out, ICON_DISP_2D | ICON_FLAG_GRAYSCALE, icon, (GXColor){0xFF, 0xFF, 0xFF, alpha});
    }
#ifdef TARGET_PC
    if (party != NULL) {
        /* (a partner list's row's own; another list keeps its caller's: the Tactics list's Change Partner row,
           DrawOperationWin) */
        portPm64IconFace(0);
        portSpmPixlIconForce(0);
        portSlFriendIconForce(0);
    }
#endif
    FontDrawStart();
    {
        GXColor fc;
        if (enabled == 1) {
            fc = (GXColor){0x00, 0x00, 0x00, alpha};
        } else {
            fc = (GXColor){0x40, 0x40, 0x40, alpha};
        }
        FontDrawColor(fc);
    }
    PSMTXTrans(trn, REMAKE_ROW_X(1, -104.0f), 22.0f, 0.0f);
#if VERSION <= VERSION_DEMO_JP
    PSMTXScale(scl, 0.8f, 0.8f, 0.8f);
#else
#if VERSION >= VERSION_DEMO_EU
    if (y != 0) {
        PSMTXScale(scl, (FontGetMessageWidth(name) > y) ? (0.8f * y / FontGetMessageWidth(name)) : (0.8f), 0.8f, 0.8f);
    } else {
#else
    if (y == 1) {
        PSMTXScale(scl, (FontGetMessageWidth(name) > 150) ? (120.0f / FontGetMessageWidth(name)) : (0.8f), 0.8f, 0.8f);
    } else {
#endif
        PSMTXScale(scl, 0.8f, 0.8f, 0.8f);
    }
#endif
    PSMTXConcat(m, trn, out);
    PSMTXConcat(out, scl, out);
    FontDrawStringMtx(out, name);
    if (cost != 0) {
        d1[2] = cost / 100;
        d1[1] = (cost - (d1[2] * 100)) / 10;
        d1[0] = (cost - (d1[2] * 100)) - (d1[1] * 10);
        if (d1[2] > 0) {
            o1[0] = 28;
            o1[1] = 14;
            o1[2] = 0;
            n = 3;
        } else if (d1[1] > 0) {
            o1[0] = 21;
            o1[1] = 7;
            o1[2] = 0;
            n = 2;
        } else {
            o1[0] = 14;
            o1[1] = 0;
            o1[2] = 0;
            n = 1;
        }
        PSMTXScale(scl, 1.0f, 1.0f, 1.0f);
        for (j = 0; j < n; j++) {
            buf1[0] = d1[j] + '0';
            buf1[1] = 0;
            PSMTXTrans(trn, 4.0f + (72.0f + o1[j]), 25.0f, 0.0f);
            PSMTXConcat(m, trn, out);
            PSMTXConcat(out, scl, out);
            FontDrawStringMtx(out, buf1);
        }
        PSMTXTrans(trn, 120.0f, 22.0f, 0.0f);
        PSMTXScale(scl, 0.8f, 0.8f, 0.8f);
        PSMTXConcat(m, trn, out);
        PSMTXConcat(out, scl, out);
        FontDrawStringMtx(out, msgSearch("btl_cost_disp_FP"));
    }
    if (p34 != 0) {
        s32 n;
        d2[2] = p34 / 100;
        d2[1] = (p34 - (d2[2] * 100)) / 10;
        d2[0] = (p34 - (d2[2] * 100)) - (d2[1] * 10);
        if (d2[2] > 0) {
            o2[0] = 28;
            o2[1] = 14;
            o2[2] = 0;
            n = 3;
        } else if (d2[1] > 0) {
            o2[0] = 21;
            o2[1] = 7;
            o2[2] = 0;
            n = 2;
        } else {
            o2[0] = 14;
            o2[1] = 0;
            o2[2] = 0;
            n = 1;
        }
        PSMTXScale(scl, 1.0f, 1.0f, 1.0f);
        for (j = 0; j < n; j++) {
            buf2[0] = d2[j] + '0';
            buf2[1] = 0;
            PSMTXTrans(trn, 4.0f + (72.0f + o2[j]), 25.0f, 0.0f);
            PSMTXConcat(m, trn, out);
            PSMTXConcat(out, scl, out);
            FontDrawStringMtx(out, buf2);
        }
        PSMTXTrans(trn, 120.0f, 22.0f, 0.0f);
        PSMTXScale(scl, 0.8f, 0.8f, 0.8f);
        PSMTXConcat(m, trn, out);
        PSMTXConcat(out, scl, out);
        FontDrawStringMtx(out, msgSearch("btl_cost_disp_AP"));
    }
    // Two copies: the demos place the HP numbers from a running x; the releases use fixed spots per language.
#if VERSION <= VERSION_DEMO_JP
    if (party != NULL) {
        /* (the row's BattleCommandParty: the disc read hp at 0x14 of 0x18-byte rows, its 32-bit layout) */
        const BattleCommandParty* p = &((const BattleCommandParty*)party)[i + ((s32)menu->scrollPos)];
        s32 n;
        s32 hp;
        s32 maxhp;
        f32 x;
        hp = p->hp;
        maxhp = p->maxHp;
        x = 30.0f;
        PSMTXTrans(trn, x, 22.0f, 0.0f);
        PSMTXScale(scl, 0.8f, 0.8f, 0.8f);
        PSMTXConcat(m, trn, out);
        PSMTXConcat(out, scl, out);
        FontDrawStringMtx(out, msgSearch("btl_disp_HP"));
        d3[2] = hp / 100;
        d3[1] = (hp - (d3[2] * 100)) / 10;
        d3[0] = (hp - (d3[2] * 100)) - (d3[1] * 10);
        if (d3[2] > 0) {
            o3[0] = 28;
            o3[1] = 14;
            o3[2] = 0;
            n = 3;
        } else if (d3[1] > 0) {
            o3[0] = 21;
            o3[1] = 7;
            o3[2] = 0;
            n = 2;
        } else {
            o3[0] = 14;
            o3[1] = 0;
            o3[2] = 0;
            n = 1;
        }
        PSMTXScale(scl, 1.0f, 1.0f, 1.0f);
        for (j = 0; j < n; j++) {
            buf3[0] = d3[j] + '0';
            buf3[1] = 0;
            PSMTXTrans(trn, 32.0f + (30.0f + o3[j]), 25.0f, 0.0f);
            PSMTXConcat(m, trn, out);
            PSMTXConcat(out, scl, out);
            FontDrawStringMtx(out, buf3);
        }
        if (((u32)gp->language) == 1) {
            x += 10.0f;
        }
        PSMTXTrans(trn, 64.0f + x, 22.0f, 0.0f);
        PSMTXScale(scl, 0.8f, 0.8f, 0.8f);
        PSMTXConcat(m, trn, out);
        PSMTXConcat(out, scl, out);
        FontDrawStringMtx(out, msgSearch("btl_disp_slash"));
        d3[2] = maxhp / 100;
        d3[1] = (maxhp - (d3[2] * 100)) / 10;
        d3[0] = (maxhp - (d3[2] * 100)) - (d3[1] * 10);
        if (d3[2] > 0) {
            o3[0] = 28;
            o3[1] = 14;
            o3[2] = 0;
            n = 3;
        } else if (d3[1] > 0) {
            o3[0] = 21;
            o3[1] = 7;
            o3[2] = 0;
            n = 2;
        } else {
            o3[0] = 14;
            o3[1] = 0;
            o3[2] = 0;
            n = 1;
        }
        PSMTXScale(scl, 1.0f, 1.0f, 1.0f);
        for (j = 0; j < n; j++) {
            buf3[0] = d3[j] + '0';
            buf3[1] = 0;
            PSMTXTrans(trn, 72.0f + (x + o3[j]), 25.0f, 0.0f);
            PSMTXConcat(m, trn, out);
            PSMTXConcat(out, scl, out);
            FontDrawStringMtx(out, buf3);
        }
    }
#else
    if (party != NULL) {
        /* (the row's BattleCommandParty: the disc read hp at 0x14 of 0x18-byte rows, its 32-bit layout) */
        const BattleCommandParty* p = &((const BattleCommandParty*)party)[i + ((s32)menu->scrollPos)];
        s32 n;
        s32 hp;
        s32 maxhp;
        hp = p->hp;
        maxhp = p->maxHp;
#ifdef TARGET_PC
        portPartyRowHpCheck(i + ((s32)menu->scrollPos), p->kind, hp, maxhp);
#endif
        PSMTXTrans(trn, 30.0f, 22.0f, 0.0f);
        PSMTXScale(scl, 0.8f, 0.8f, 0.8f);
        PSMTXConcat(m, trn, out);
        PSMTXConcat(out, scl, out);
        FontDrawStringMtx(out, msgSearch("btl_disp_HP"));
        d3[2] = hp / 100;
        d3[1] = (hp - (d3[2] * 100)) / 10;
        d3[0] = (hp - (d3[2] * 100)) - (d3[1] * 10);
        if (d3[2] > 0) {
            o3[0] = 28;
            o3[1] = 14;
            o3[2] = 0;
            n = 3;
        } else if (d3[1] > 0) {
            o3[0] = 21;
            o3[1] = 7;
            o3[2] = 0;
            n = 2;
        } else {
            o3[0] = 14;
            o3[1] = 0;
            o3[2] = 0;
            n = 1;
        }
        PSMTXScale(scl, 1.0f, 1.0f, 1.0f);
        for (j = 0; j < n; j++) {
            buf3[0] = d3[j] + '0';
            buf3[1] = 0;
            if (((u32)gp->language) == 0) {
                PSMTXTrans(trn, 26.0f + (30.0f + o3[j]), 25.0f, 0.0f);
            } else {
                PSMTXTrans(trn, 28.0f + (30.0f + o3[j]), 25.0f, 0.0f);
            }
            PSMTXConcat(m, trn, out);
            PSMTXConcat(out, scl, out);
            FontDrawStringMtx(out, buf3);
        }
        if (((u32)gp->language) == 0) {
            PSMTXTrans(trn, 92.0f, 22.0f, 0.0f);
        } else {
            PSMTXTrans(trn, 100.0f, 22.0f, 0.0f);
        }
        PSMTXScale(scl, 0.8f, 0.8f, 0.8f);
        PSMTXConcat(m, trn, out);
        PSMTXConcat(out, scl, out);
        FontDrawStringMtx(out, msgSearch("btl_disp_slash"));
        d3[2] = maxhp / 100;
        d3[1] = (maxhp - (d3[2] * 100)) / 10;
        d3[0] = (maxhp - (d3[2] * 100)) - (d3[1] * 10);
        if (d3[2] > 0) {
            o3[0] = 28;
            o3[1] = 14;
            o3[2] = 0;
            n = 3;
        } else if (d3[1] > 0) {
            o3[0] = 21;
            o3[1] = 7;
            o3[2] = 0;
            n = 2;
        } else {
            o3[0] = 14;
            o3[1] = 0;
            o3[2] = 0;
            n = 1;
        }
        PSMTXScale(scl, 1.0f, 1.0f, 1.0f);
        for (j = 0; j < n; j++) {
            buf3[0] = d3[j] + '0';
            buf3[1] = 0;
            if (((u32)gp->language) == 0) {
                PSMTXTrans(trn, 76.0f + (30.0f + o3[j]), 25.0f, 0.0f);
            } else {
                PSMTXTrans(trn, 78.0f + (30.0f + o3[j]), 25.0f, 0.0f);
            }
            PSMTXConcat(m, trn, out);
            PSMTXConcat(out, scl, out);
            FontDrawStringMtx(out, buf3);
        }
    }
#endif
}

/**
 * Draws the switch-places button between Mario and his partner
 * when BattleCommandCheckChangePositionEnable allows it.
 * While an audience item throw is pending (BattleAudience_GetItemOn), flips in texture 5 instead,
 * the throw warning:
 * between the two with the SFX_BTL_SYS_CAUTION_THROW1 sound as it starts,
 * or above Mario without a sound if he has no partner.
 */
static void DrawMenuPartyChangeButton(void) {
    Vec p;
    Vec q;
    s32 id;
    f32 ix;
    f32 iy;
    f32 iz;
    BattleUnit* party;
    BattleUnit* mario;
    BattleWork* wp;
    BattleSubMenu* menu;
    f32 x;
    f32 y;

    wp = _battleWorkPointer;
    menu = WP_SUBMENU(wp);
#ifdef TARGET_PC
    portInterpKeep(&menu->partyBtnAngle, sizeof(menu->partyBtnAngle)); /* steps in this draw */
#endif
    camGetPtr(CAMERA_2D);
    mario = BattleGetMarioPtr(wp);
    party = BattleGetPartyPtr(wp);
    if (!party) {
        BattleAudience_GetItemOn(&id, &ix, &iy, &iz, NULL);
        if (id != -1) {
            if (menu->partyBtnAngle > 0.0f) {
                menu->partyBtnAngle -= 5.0f;
            } else {
                menu->partyBtnAngle = 0.0f;
            }
            btlGetScreenPoint(&mario->position, &p);
            DrawMenuPartyChangeButton_Sub(5, p.x, p.y - 20.0f, menu->partyBtnAngle);
        } else {
            menu->partyBtnAngle = 90.0f;
        }
    } else {
        btlGetScreenPoint(&mario->position, &p);
        btlGetScreenPoint(&party->position, &q);
        x = (p.x + q.x) / 2.0f;
        y = p.y;
        BattleAudience_GetItemOn(&id, &ix, &iy, &iz, NULL);
        if (id != -1) {
            if (menu->partyBtnAngle == 90.0f) {
#ifdef TARGET_PC
                if (portInterpPlaysHere()) /* (a frame drawn between the game's: the game's own frame plays it) */
#endif
                psndSFXOn("SFX_BTL_SYS_CAUTION_THROW1");
            }
            if (menu->partyBtnAngle > 0.0f) {
                menu->partyBtnAngle -= 5.0f;
            } else {
                menu->partyBtnAngle = 0.0f;
            }
            DrawMenuPartyChangeButton_Sub(5, x, y - 20.0f, menu->partyBtnAngle);
        } else {
            menu->partyBtnAngle = 90.0f;
            if (BattleCommandCheckChangePositionEnable(wp)) {
                DrawMenuPartyChangeButton_Sub(4, x, y - 20.0f, 0.0f);
            }
        }
    }
}

/** Draws battle texture plane id at screen x, y, turned about y by angle degrees (used to flip the button in). */
#ifdef TARGET_PC
/* PC port: where the partner-swap button (the picture under Mario and the partner) was last drawn, 2D units,
 * y up (left, bottom, right, top), so the crowd-control notices stand clear of it (drawn after them, it hid a
 * notice's last word, u13_d) */
static f32 sPortSwapRect[4];
static u32 sPortSwapFrame;
static s32 sPortSwapDrawn;
int portBattleSwapRect(float out[4]);
int portBattleSwapRect(float out[4]) {
    if (!sPortSwapDrawn || gp == NULL || gp->retraceCount - sPortSwapFrame > 2) {
        return 0;
    }
    out[0] = sPortSwapRect[0];
    out[1] = sPortSwapRect[1];
    out[2] = sPortSwapRect[2];
    out[3] = sPortSwapRect[3];
    return 1;
}
#endif

static void DrawMenuPartyChangeButton_Sub(u32 id, f32 x, f32 y, f32 angle) {
    Mtx mtx;
#ifdef TARGET_PC
    sPortSwapRect[0] = x - 42.0f; /* (the picture about 78 by 30, about its middle) */
    sPortSwapRect[1] = y - 18.0f;
    sPortSwapRect[2] = x + 42.0f;
    sPortSwapRect[3] = y + 18.0f;
    sPortSwapFrame = gp != NULL ? gp->retraceCount : 0;
    sPortSwapDrawn = 1;
#endif

    PSMTXRotRad(mtx, 'y', 0.017453292f * angle);
    PSMTXTransApply(mtx, mtx, x, y, 0.0f);
    btlDispTexPlane2(mtx, id, (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, 0);
}

#if VERSION >= VERSION_US
// US: per-language "DANGER"/"PERIL" textures, the marks drawn larger outside Japanese, and the
// Mario and partner marks split into two functions drawn in an order that keeps the front one on top.
u16 danger_icon_tbl[6] = {6, 7, 8, 7, 9, 10};
u16 peril_icon_tbl[6] = {11, 12, 13, 14, 15, 16};

/**
 * Draws Mario's DANGER mark when his HP is 5 or less (and below max),
 * or the PERIL mark flashing yellow/red every 25 frames at 1 HP, using the texture for the current language,
 * 1.5x larger outside Japanese.
 */
void N_DrawMenuMarioPinchMark(void) {
    Mtx m;
    Mtx out;
    Mtx s;
    GXTexObj texobj;
    Vec p;
    BattleWork* wp = _battleWorkPointer;
    CameraEntry* cam;
    BattleUnit* unit;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u32 id;

    cam = camGetPtr(CAMERA_2D);
    unit = BattleGetMarioPtr(wp);
    if (unit->currentHp > 0 && unit->currentHp < unit->maxHp && unit->currentHp <= 5) {
        if (unit->currentHp == 1) {
            id = peril_icon_tbl[gp->language];
            if (gp->retraceCount % 50 <= 24) {
                r = 0xFF;
                g = 0xE9;
                b = 0x40;
                a = 0xFF;
            } else {
                r = 0xE9;
                g = 0x52;
                b = 0x2F;
                a = 0xFF;
            }
        } else {
            r = 0xFF;
            g = 0xE9;
            b = 0x40;
            a = 0xFF;
            id = danger_icon_tbl[gp->language];
        }
        TEXGetGXTexObjFromPalette(*wp->menuTex->data, &texobj, id);
        GXLoadTexObj(&texobj, GX_TEXMAP0);
        btlGetScreenPoint(&unit->position, &p);
        if (unit->position.x > -120.0f) {
            PSMTXTrans(m, p.x - 20.0f, 60.0f + p.y, 20.0f);
        } else {
            PSMTXTrans(m, p.x - 20.0f, 60.0f + p.y, 0.0f);
        }
        PSMTXConcat(cam->view, m, out);
        if ((u32)gp->language != 0) {
            PSMTXScale(s, 1.5f, 1.5f, 1.5f);
            PSMTXConcat(out, s, out);
        }
        GXLoadPosMtxImm(out, 0);
        btlDispGXQuads2D(-28.0f, 12.0f, 28.0f, -12.0f, r, g, b, a);
    }
}

/**
 * Draws the partner's DANGER or PERIL mark, the same as N_DrawMenuMarioPinchMark,
 * slightly further back than Mario's.
 */
void N_DrawMenuPartyPinchMark(void) {
    Mtx m;
    Mtx out;
    Mtx s;
    GXTexObj texobj;
    Vec p;
    BattleWork* wp = _battleWorkPointer;
    CameraEntry* cam;
    BattleUnit* unit;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u32 id;

    cam = camGetPtr(CAMERA_2D);
    unit = BattleGetPartyPtr(wp);
    if (unit && unit->currentHp > 0 && unit->currentHp < unit->maxHp && unit->currentHp <= 5) {
        if (unit->currentHp == 1) {
            id = peril_icon_tbl[gp->language];
            if (gp->retraceCount % 50 <= 24) {
                r = 0xFF;
                g = 0xE9;
                b = 0x40;
                a = 0xFF;
            } else {
                r = 0xE9;
                g = 0x52;
                b = 0x2F;
                a = 0xFF;
            }
        } else {
            r = 0xFF;
            g = 0xE9;
            b = 0x40;
            a = 0xFF;
            id = danger_icon_tbl[gp->language];
        }
        TEXGetGXTexObjFromPalette(*wp->menuTex->data, &texobj, id);
        GXLoadTexObj(&texobj, GX_TEXMAP0);
        btlGetScreenPoint(&unit->position, &p);
        if (unit->position.x > -120.0f) {
            PSMTXTrans(m, p.x - 20.0f, 60.0f + p.y, 10.0f);
        } else {
            PSMTXTrans(m, p.x - 20.0f, 60.0f + p.y, 0.0f);
        }
        PSMTXConcat(cam->view, m, out);
        if ((u32)gp->language != 0) {
            PSMTXScale(s, 1.5f, 1.5f, 1.5f);
            PSMTXConcat(out, s, out);
        }
        GXLoadPosMtxImm(out, 0);
        btlDispGXQuads2D(-28.0f, 12.0f, 28.0f, -12.0f, r, g, b, a);
    }
}

/**
 * Draws the DANGER/PERIL marks for Mario and his partner,
 * drawing first whichever stands behind (from Mario's x position) so the front one stays on top.
 */
static void DrawMenuPinchMark(void) {
    BattleUnit* unit = BattleGetMarioPtr(_battleWorkPointer);
    btlDispGXInit2D();
    if (unit->position.x > -120.0f) {
        N_DrawMenuPartyPinchMark();
        N_DrawMenuMarioPinchMark();
    } else {
        N_DrawMenuMarioPinchMark();
        N_DrawMenuPartyPinchMark();
    }
}
#else
/**
 * Draws the DANGER mark (HP 5 or less and below max) or flashing PERIL mark (1 HP) above Mario and his partner,
 * with Japanese or English textures by language.
 */
static void DrawMenuPinchMark(void) {
    Mtx m;
    Mtx out;
    GXTexObj texobj;
    Vec p;
    Vec q;
    BattleWork* wp = _battleWorkPointer;
    CameraEntry* cam;
    BattleUnit* unit;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u32 id;

    cam = camGetPtr(CAMERA_2D);
    btlDispGXInit2D();
    unit = BattleGetMarioPtr(wp);
    if (unit->currentHp > 0 && unit->currentHp < unit->maxHp && unit->currentHp <= 5) {
        if (unit->currentHp == 1) {
            id = (gp->language ? 0 : -1) + 9;
            if (gp->retraceCount % 50 <= 24) {
                r = 0xFF;
                g = 0xE9;
                b = 0x40;
                a = 0xFF;
            } else {
                r = 0xE9;
                g = 0x52;
                b = 0x2F;
                a = 0xFF;
            }
        } else {
            id = gp->language == 0 ? 6 : 7;
            r = 0xFF;
            g = 0xE9;
            b = 0x40;
            a = 0xFF;
        }
        TEXGetGXTexObjFromPalette(*wp->menuTex->data, &texobj, id);
        GXLoadTexObj(&texobj, GX_TEXMAP0);
        btlGetScreenPoint(&unit->position, &p);
        PSMTXTrans(m, p.x - 20.0f, 60.0f + p.y, 0.0f);
        PSMTXConcat(cam->view, m, out);
        GXLoadPosMtxImm(out, 0);
        btlDispGXQuads2D(-28.0f, 12.0f, 28.0f, -12.0f, r, g, b, a);
    }
    unit = BattleGetPartyPtr(wp);
    if (unit && unit->currentHp > 0 && unit->currentHp < unit->maxHp && unit->currentHp <= 5) {
        if (unit->currentHp == 1) {
            id = (gp->language ? 0 : -1) + 9;
            if (gp->retraceCount % 50 <= 24) {
                r = 0xFF;
                g = 0xE9;
                b = 0x40;
                a = 0xFF;
            } else {
                r = 0xE9;
                g = 0x52;
                b = 0x2F;
                a = 0xFF;
            }
        } else {
            r = 0xFF;
            g = 0xE9;
            b = 0x40;
            a = 0xFF;
            id = (gp->language ? 0 : -1) + 7;
        }
        TEXGetGXTexObjFromPalette(*wp->menuTex->data, &texobj, id);
        GXLoadTexObj(&texobj, GX_TEXMAP0);
        btlGetScreenPoint(&unit->position, &q);
        PSMTXTrans(m, q.x - 20.0f, 60.0f + q.y, 0.0f);
        PSMTXConcat(cam->view, m, out);
        GXLoadPosMtxImm(out, 0);
        btlDispGXQuads2D(-28.0f, 12.0f, 28.0f, -12.0f, r, g, b, a);
    }
}
#endif

/**
 * Draws a sub-menu help window at x, y: looks up the message,
 * strips its <tags> and draws its first three lines at 0.8 scale.
 * With no message it shows a Japanese placeholder (there is no description!!).
 */
static void DrawMenuHelpWin(const char* msg, f32 x, f32 y) {
    f32 tx;
#ifdef TARGET_PC
    /* (a line's room: the game's 0x30 bytes held a line of its own help; a translation's or a Japanese line
       rewrapped to the window's width takes more bytes, its letters no wider) */
#define HELP_LINE 0x80
#else
#define HELP_LINE 0x30
#endif
    s8 lines[4][HELP_LINE];
    s32 line;
    const s8* p;
    s8* dst;
    s32 i;
#ifdef TARGET_PC
    /* Exact numbers (port/include/port/badge_numbers.h): an item's or badge's numbers on a line of their own under
       its help (looked up without them), the window a line taller when the help fills its two */
    char numbers[256];
    f32 grow = 0.0f;
    const int hasNumbers = msg != NULL && portItemNumbersForTag(msg, numbers, sizeof(numbers));
#endif

#ifdef TTYD_BACKEND_AURORA
    /* remake mode: the remake's help balloon at its place, the lines in its text box */
    const BOOL remakeHelp = portRemakeCmdHelpPlace(&x, &y);
    portHudBattleHelpWin(1, x, y, 400.0f, 80.0f); /* HUD size: about its own middle, on screen (port/hud.h) */
#endif
#ifdef TARGET_PC
    if (hasNumbers) {
        portItemNumbersHold(1);
    }
    msg = msgSearch(msg);
    if (hasNumbers) {
        portItemNumbersHold(0);
    }
    {
        /* Paper Cut's help (a Pixl move's, a translation's) with a line wider than the window, or more lines than
           its two (the third was drawn under it): rewrapped to its text room (360 at 0.8) with the game's font, or
           a little wider for two lines (squeezed below, no thinner than 0.8); the game's own lines, a little
           over, are squeezed as before (port/large_text.h; tools/port/help_box_lint.py) */
        int n = 0;
        const char* wrapped = portHelpBoxWrap(PORT_HELP_BOX_BATTLE, msg, 450.0f, 470.0f, 2, &n);
        if (wrapped != NULL && n > 2) {
            int wide = 0;
            const char* two = portHelpBoxWrap(PORT_HELP_BOX_BATTLE_WIDE, msg, 562.0f, 470.0f, 2, &wide);
            if (two != NULL && wide <= 2) {
                wrapped = two;
            }
        }
        if (wrapped != NULL) {
            msg = wrapped;
        }
    }
    if (hasNumbers && msg != NULL) {
        /* (the help's lines: two or more, the numbers' line goes under them in a taller window) */
        const char* q;
        int helpLines = msg[0] != '\0';
        for (q = msg; *q != '\0'; q++) {
            if (*q == '\n' && q[1] != '\0') {
                helpLines++;
            }
        }
        if (helpLines >= 2) {
            grow = 24.0f;
        }
    }
#endif
#ifdef TTYD_BACKEND_AURORA
    portRemakeCmdHelpGrow(grow);
    if (remakeHelp && portRemakeCmdHelpDisp()) {
        y += grow; /* (the remake balloon sits near the screen's bottom: it grows upward, the lines start higher) */
    } else
#endif
#ifdef TARGET_PC
    windowDispGX_Waku_col(0, (GXColor){0xFF, 0xFF, 0xFF, 0xCF}, x, y, 400.0f, 50.0f + grow, 10.0f);
#else
    windowDispGX_Waku_col(0, (GXColor){0xFF, 0xFF, 0xFF, 0xCF}, x, y, 400.0f, 50.0f, 10.0f);
#endif
    FontDrawStart();
    FontDrawColorIDX(0);
    FontDrawScale(0.8f);
#ifndef TARGET_PC
    msg = msgSearch(msg);
#endif
    if (msg) {
        for (i = 0; i < 4; i++) {
            lines[i][0] = 0;
        }
        p = (const s8*)msg;
        line = 0;
        dst = lines[0];
        while (1) {
            if (*p == '<') {
                while (*++p != '>') {
                }
                p++;
            }
            if (*p == 0) {
                *dst = 0;
                break;
            }
            if (*p == '\n') {
                *dst = 0;
#ifdef TARGET_PC
                /* (a translated or modded help can run past the four lines: the rest is dropped) */
                if (line == 3) {
                    break;
                }
#endif
                dst = lines[++line];
                p++;
                continue;
            }
#ifdef TARGET_PC
            /* (and past a line's HELP_LINE bytes: the line stops there, never mid-letter: Shift-JIS's, or Paper Cut's
               own letters', port/include/port/font_ext.h, as the font reads them) */
            if (dst - lines[line] >= HELP_LINE - 1 || (dst - lines[line] == HELP_LINE - 2 && _ismbblead((u8)*p))) {
                dst = lines[line] + HELP_LINE - 1; /* full: everything up to the next line break is dropped */
                *dst = 0;
                p++;
                continue;
            }
#endif
            *dst = *p;
            p++;
            dst++;
        }
#ifdef TARGET_PC
        for (i = 0; i < 4; i++) {
            lines[i][HELP_LINE - 1] = 0;
        }
#endif
        if (lines[0][0]) {
            FontDrawScale(0.8f);
        }
        tx = 20.0f + x;
#ifdef TARGET_PC
        /* Paper Cut's help (a duo move's, a badge's...), copied a line at a time: drawn with the
         * game's random numbers put back (port/include/port/port_text.h) */
        for (i = 0; i < 3; i++) {
            portTextCopied((const char*)lines[i], msg, NULL);
        }
#endif
#ifdef TARGET_PC
        /* a line wider than the window's text room (its 400 less 20 each side, at 0.8) is squeezed across to fit:
           English and translated helps alike ("keep the chain going!" ran past the edge, J1 lgb_bros_attacks) */
        for (i = 0; i < 3; i++) {
            const f32 w = 0.8f * FontGetMessageWidth((const char*)lines[i]);
            FontDrawScaleVec((Vec){w > 360.0f ? 0.8f * 360.0f / w : 0.8f, 0.8f, 0.8f});
            FontDrawString(tx, y - 4.0f - 24.0f * i, (char*)lines[i]);
        }
        if (hasNumbers) {
            /* the numbers' line under the help's (squeezed across as the lines above, no thinner than 0.5) */
            s32 used = 0;
            for (i = 0; i < 3; i++) {
                if (lines[i][0]) {
                    used = i + 1;
                }
            }
            if (used < 3) {
                const f32 w = 0.8f * FontGetMessageWidth(numbers);
                f32 sx = w > 360.0f ? 0.8f * 360.0f / w : 0.8f;
                FontDrawScaleVec((Vec){sx < 0.5f ? 0.5f : sx, 0.8f, 0.8f});
                FontDrawString(tx, y - 4.0f - 24.0f * used, numbers);
            }
        }
        FontDrawScale(0.8f);
#else
        FontDrawString(tx, y - 4.0f, (char*)lines[0]);
        if (lines[1][0]) {
            FontDrawScale(0.8f);
        }
        FontDrawString(tx, y - 28.0f, (char*)lines[1]);
        if (lines[2][0]) {
            FontDrawScale(0.8f);
        }
        FontDrawString(tx, y - 52.0f, (char*)lines[2]);
#endif
    } else {
        FontDrawString(10.0f + x, y - 4.0f, "せつめいは　ないのだ！！");
    }
#ifdef TTYD_BACKEND_AURORA
    portHudBattleHelpWin(0, x, y, 400.0f, 80.0f);
#endif
}
#undef HELP_LINE

/**
 * Draws the sub-menu cursor icon on the selected visible row and the bobbing up/down arrows
 * when the list can scroll further.
 */
static void DrawMenuCursorAndScrollArrow(const Vec* v) {
    Vec pos;
    BattleWork* wp = _battleWorkPointer;
    BattleSubMenu* menu = WP_SUBMENU(wp);
    BattleCursor* cursor = menu->cursor;
    f32 bob;
    s32 n;

#ifdef TARGET_PC
    portInterpKeep(&menu->bobTimer, sizeof(menu->bobTimer)); /* the arrows' bob steps in this draw */
#endif
    bob = intplGetValue(4, 0.0f, 10.0f, menu->bobTimer, 6);
    menu->bobTimer++;
#if VERSION >= VERSION_US
    if (menu->bobTimer >= gp->framerate * 12 / 60) {
#else
    if (menu->bobTimer >= 12) {
#endif
        menu->bobTimer = 0;
    }
    if (cursor->relPos > 0) {
        pos.x = 155.0f + v->x;
        pos.y = 15.0f + v->y + bob;
        pos.z = 0.0f;
#ifdef TTYD_BACKEND_AURORA
        if (!portRemakeCmdScrollDisp(1))
#endif
        iconDispGx(&pos, ICON_DISP_2D, ICON_1B5, 0.75f);
    }
    if (cursor->relPos < cursor->count - 6) {
        pos.x = 155.0f + v->x;
        pos.y = 20.0f + v->y - 164.0f - bob;
        pos.z = 0.0f;
#ifdef TTYD_BACKEND_AURORA
        if (!portRemakeCmdScrollDisp(0))
#endif
        iconDispGx(&pos, ICON_DISP_2D, ICON_1B6, 0.75f);
    }
    n = cursor->absPos - cursor->relPos;
    if (n < 0) {
        n = 0;
    }
    if (n >= 6) {
        n = 5;
    }
    pos.x = v->x;
    pos.y = v->y - (f32)n * 24.0f;
    pos.z = 0.0f;
#ifdef TTYD_BACKEND_AURORA
    /* remake mode: the remake's finger on the row, sliding in from the left as the list opens */
    if (!portRemakeCmdFingerDisp(menu, n))
#endif
    iconDispGx(&pos, ICON_DISP_2D | ICON_DISP_FLIP_X, ICON_1F0, 1.0f);
}

/**
 * Allocates a fresh BattleSubMenu (freeing the old one) for the list cursor,
 * sets every row to flip in one frame after the row above,
 * and returns the acting unit's command-ring cursor (Mario's or the partner's) through mainCursor.
 */
static void InitSubMenuCommonProcess(BattleSubMenu** out, BattleCursor** mainCursor, BattleCursor* cursor) {
    BattleWork* wp = _battleWorkPointer;
    s32 i;

    if (WP_SUBMENU(wp)) {
        BattleFree(WP_SUBMENU(wp));
    }
    WP_SUBMENU(wp) = BattleAlloc(sizeof(BattleSubMenu));
    *out = WP_SUBMENU(wp);
    (*out)->cursor = cursor;
    (*out)->scrollState = 0;
    (*out)->scrollTimer = 0;
    (*out)->shown = 0;
    (*out)->prevAbsPos = cursor->absPos;
    if (BattleGetUnitPtr(wp, wp->activeUnitId)->currentKind == UNIT_MARIO) {
        *mainCursor = &wp->commandMenu.cursor[0];
    } else {
        *mainCursor = &wp->commandMenu.cursor[1];
    }
    (*out)->scrollPos = 0.0f;
    for (i = 0; i < 7; i++) {
        (*out)->rowFlags[i] = 0;
        (*out)->rowState[i] = 1;
        (*out)->rowTimer[i] = -i;
        (*out)->reserved_F8[i] = 0;
    }
#ifdef TARGET_PC
    sLastBattleRow[0] = '\0';
    portSpeechMenuAgain();
#endif
}

/**
 * Sets up the command-ring icons for a sub-menu that opens from the ring:
 * the selected command flies to the bubble at the upper left (iconState 0), the others shrink away (10).
 */
static void InitSubMenuCommonProcess2(BattleSubMenu* menu, BattleCursor* cursor) {
    s32 i;
    s32 idx = cursor->absPos;

    for (i = 0; i < cursor->count; i++) {
        if (++idx >= cursor->count) {
            idx = 0;
        }
        menu->iconTimer[idx] = 0;
        menu->iconSlot[idx] = i;
        menu->iconFlags[idx] = 0;
        menu->iconFlags[idx] |= 1;
        if (i == cursor->count - 1) {
            menu->iconState[idx] = 0;
        } else {
            menu->iconState[idx] = 10;
        }
    }
}

/**
 * Sets up the command-ring icons for a sub-menu shown without the ring animation:
 * the selected command already sits in the bubble (iconState 1) and the others are hidden (11).
 */
static void InitSubMenuCommonProcess3(BattleSubMenu* menu, BattleCursor* cursor) {
    s32 i;
    s32 idx = cursor->absPos;

    for (i = 0; i < cursor->count; i++) {
        if (++idx >= cursor->count) {
            idx = 0;
        }
        menu->iconTimer[idx] = 0;
        menu->iconSlot[idx] = i;
        menu->iconFlags[idx] = 0;
        menu->iconFlags[idx] |= 1;
        if (i == cursor->count - 1) {
            menu->iconState[idx] = 1;
        } else {
            menu->iconState[idx] = 11;
        }
    }
}

/**
 * Starts a list scroll animation when the first visible row (relPos) has moved:
 * one row down (10) or up (20), or the wrap-around jumps from bottom to top (30) and top to bottom (40).
 * key is the number of visible rows.
 */
static void DrawSubMenuCommonProcessSub1(BattleSubMenu* menu, BattleCursor* cursor, s32 prev, s32 key) {
    s32 i;

    if (key == 6 && cursor->count > 6 && prev == cursor->count - 6 && cursor->relPos == 0 && cursor->absPos != 1) {
        menu->scrollState = 30;
        menu->scrollTimer = 0;
        menu->scrollFrom = cursor->count - 6;
        menu->scrollTo = 0.0f;
        for (i = 0; i < 7; i++) {
            menu->rowState[i] = 30;
            menu->rowTimer[i] = 0;
        }
    } else if (key == 6 && cursor->count > 6 && prev == 0 && cursor->relPos == cursor->count - 6 && cursor->absPos != 5) {
        menu->scrollState = 40;
        menu->scrollTimer = 0;
        menu->scrollFrom = 0.0f;
        menu->scrollTo = cursor->count - 6;
        for (i = 0; i < 7; i++) {
            menu->rowState[i] = 40;
            menu->rowTimer[i] = 0;
        }
    } else if (cursor->relPos == prev + 1) {
        menu->scrollState = 10;
        menu->scrollTimer = 0;
        menu->scrollFrom = prev;
        menu->scrollTo = prev + 1;
        for (i = 0; i < 7; i++) {
            menu->rowState[i] = 10;
            menu->rowTimer[i] = 0;
        }
    } else if (cursor->relPos == prev - 1) {
        menu->scrollState = 20;
        menu->scrollTimer = 0;
        menu->scrollFrom = prev;
        menu->scrollTo = prev - 1;
        for (i = 0; i < 7; i++) {
            menu->rowState[i] = 20;
            menu->rowTimer[i] = 0;
        }
    }
}

/**
 * Per-frame animation shared by the list sub-menus:
 * keeps the cursor row on screen, steps the scroll,
 * the ring icons leaving for the bubble (filling a, b and c with their matrices, positions and angles)
 * and the rows flipping in (d). Returns the help window position in x, y.
 */
static void DrawSubMenuCommonProcess(f32* x, f32* y, Mtx* a, Vec* b, f32* c, Mtx* d) {
    Mtx tm;
    Mtx sm;
    f32 ox;
    f32 oy;
    BattleWork* wp = _battleWorkPointer;
    BattleSubMenu* menu = WP_SUBMENU(wp);
    BattleCursor* cursor = menu->cursor;
    BattleCursor* mainCursor;
    s32 steps;
    s32 prev;
    s32 n;
    s32 cnt;
    s32 cnt2;
    s32 i;
    f32 ang;
    f32 s;
    s32 sw;

#ifdef TARGET_PC
    /* the list's scroll, its rows flipping in, the icons leaving for the bubble and the cursor's row step in this
     * draw (as the main ring's, DrawMainMenu): as they were after a frame drawn between the game's */
    portInterpKeep(menu, sizeof(*menu));
    portInterpKeep(cursor, sizeof(*cursor));
#endif
#ifdef TTYD_BACKEND_AURORA
    sPortSubMenuFrame = VIGetRetraceCount();
#endif
    if (BattleGetUnitPtr(wp, wp->activeUnitId)->currentKind == UNIT_MARIO) {
        mainCursor = &wp->commandMenu.cursor[0];
    } else {
        mainCursor = &wp->commandMenu.cursor[1];
    }
    n = (6 <= cursor->count) ? 6 : cursor->count;
    prev = cursor->relPos;
    if (cursor->absPos <= cursor->relPos) {
        cursor->relPos = cursor->absPos - 1;
    } else if (cursor->absPos >= cursor->relPos + n - 1) {
        cursor->relPos = cursor->absPos - n + 2;
    }
    if (cursor->relPos < 0) {
        cursor->relPos = 0;
    }
    if (cursor->relPos >= cursor->count - n) {
        cursor->relPos = cursor->count - n;
    }
    *x = -200.0f;
    *y = -100.0f;
    switch (sw = menu->scrollState) {
        case 0:
            menu->shown = 1;
            menu->scrollPos = cursor->relPos;
            cnt = 0;
            for (i = 0; i < mainCursor->count; i++) {
                if (menu->iconState[i] == 1 || menu->iconState[i] == 11) {
                    cnt++;
                }
            }
            for (i = 0, cnt2 = 0; i < 7; i++) {
                if (menu->rowState[i] == 2) {
                    cnt2++;
                }
            }
            if (cnt == mainCursor->count && cnt2 == 7) {
                menu->scrollState = 2;
            }
            DrawSubMenuCommonProcessSub1(menu, cursor, prev, n);
            break;
        case 2:
            menu->shown = 1;
            menu->scrollPos = cursor->relPos;
            DrawSubMenuCommonProcessSub1(menu, cursor, prev, n);
            break;
        case 10:
        case 20:
        case 30:
        case 40:
            if (sw == 10 || sw == 20) {
                menu->shown = 1;
            }
            cnt = 0;
            for (i = 0; i < 7; i++) {
                if (menu->rowState[i] == 2) {
                    cnt++;
                }
            }
            if (cnt == 7) {
                menu->scrollState = 2;
                menu->scrollPos = cursor->relPos;
            }
            DrawSubMenuCommonProcessSub1(menu, cursor, prev, n);
            break;
    }
    menu->iconsArrived = 0;
    for (i = 0; i < mainCursor->count; i++) {
        switch (menu->iconState[i]) {
            case 0:
                menu->iconFlags[i] |= 1;
                menu->iconFlags[i] |= 2;
                GetRingCenter(&b[i]);
                {
                    f32 px = b[i].x;
                    f32 py;
                    f32 tx = -60.0f;
                    f32 ty = 55.0f;
#ifdef TTYD_BACKEND_AURORA
                    /* remake mode: it eases to the remake's Lct_Btn_Main_Moved (its middle there; the button's
                     * middle is 20 right and 20 up of b) without the game's spin */
                    f32 mx, my;
                    if (portRemakeCmdMovedPlace(&mx, &my)) {
                        tx = mx - 20.0f;
                        ty = my - 20.0f;
                    }
#endif
                    b[i].x = intplGetValue(4, px, tx, menu->iconTimer[i], FPS_FRAMES(12));
                    py = b[i].y;
                    b[i].y = intplGetValue(4, py, ty, menu->iconTimer[i], FPS_FRAMES(12));
                }
                PSMTXTrans(a[i], 20.0f + b[i].x, b[i].y, b[i].z);
                c[i] = intplGetValue(0, 0.0f, 360.0f, menu->iconTimer[i], FPS_FRAMES(12));
#ifdef TTYD_BACKEND_AURORA
                if (portRemakeCmdOn()) {
                    c[i] = 0.0f;
                }
#endif
                if (c[i] > 360.0f) {
                    c[i] -= 360.0f;
                }
                if (menu->iconTimer[i] >= 3) {
                    menu->iconsArrived = 1;
                }
                menu->iconTimer[i]++;
                if (menu->iconTimer[i] > FPS_FRAMES(12)) {
                    menu->iconState[i] = 1;
                }
                break;
            case 1:
                menu->iconFlags[i] |= 1;
                menu->iconFlags[i] |= 2;
                PSMTXTrans(a[i], -40.0f, 55.0f, 0.0f);
#ifdef TTYD_BACKEND_AURORA
                {
                    f32 mx, my;
                    if (portRemakeCmdMovedPlace(&mx, &my)) {
                        PSMTXTrans(a[i], mx, my - 20.0f, 0.0f); /* (the button's middle on the remake's place) */
                    }
                }
#endif
                c[i] = 360.0f;
                menu->iconsArrived = 1;
                break;
            case 10:
                menu->iconFlags[i] |= 1;
                menu->iconFlags[i] &= ~2;
                ang = 3.1415927f * kakutable[mainCursor->count - 3][menu->iconSlot[i]] / 180.0f;
                GetRingCenter(&b[i]);
                GetRingOffset(ang, &ox, &oy);
                b[i].x += ox;
                b[i].y += oy;
                b[i].z = oy;
                s = 1.0f - 0.1f * menu->iconTimer[i];
                if (s <= 0.0f) {
                    menu->iconState[i] = 11;
                }
                PSMTXScale(sm, s, s, 1.0f);
                PSMTXTrans(tm, b[i].x, b[i].y, b[i].z);
                PSMTXConcat(tm, sm, a[i]);
                c[i] = 0.0f;
                menu->iconTimer[i]++;
                break;
            case 11:
                menu->iconFlags[i] &= ~1;
                break;
        }
    }
    for (i = 0; i < 7; i++) {
        switch (sw = menu->rowState[i]) {
            case 0:
                menu->rowFlags[i] &= ~1;
                menu->reserved_114[i] = 0xFF;
                break;
            case 1:
                menu->rowFlags[i] &= ~1;
                menu->reserved_114[i] = 0xFF;
                if (menu->rowTimer[i] >= 0 && i != 6) {
                    s = intplGetValue(0, 90.0f, 0.0f, menu->rowTimer[i], FPS_FRAMES(12));
                    menu->rowFlags[i] |= 1;
                    PSMTXRotRad(d[i], 'y', 0.017453292f * s);
                }
                menu->rowTimer[i]++;
                if (menu->rowTimer[i] > FPS_FRAMES(12)) {
                    menu->rowState[i] = 2;
                }
                break;
            case 2:
                menu->reserved_114[i] = 0xFF;
                if (i != 6) {
                    menu->rowFlags[i] |= 1;
                    PSMTXIdentity(d[i]);
                } else {
                    menu->rowFlags[i] &= ~1;
                }
                break;
            case 10:
            case 20:
            case 30:
            case 40:
                if (sw == 10 || sw == 20) {
                    steps = 12;
                }
                if (sw == 30 || sw == 40) {
                    steps = (cursor->count - 6) / 2 + 12;
                }
                menu->rowFlags[i] |= 1;
                PSMTXIdentity(d[i]);
                menu->scrollPos = intplGetValue(4, menu->scrollFrom, menu->scrollTo, menu->rowTimer[i], steps);
                menu->rowTimer[i]++;
                if (menu->rowTimer[i] > steps) {
                    menu->rowState[i] = 2;
                    menu->rowTimer[i] = 0;
                }
                break;
        }
    }
}

/**
 * Sets up the main command ring.
 * With flag bit 0, the selected command flies back from the bubble and the others grow in;
 * otherwise all icons spread out around the ring one after another (the menu opening fresh).
 */
void PORT_HOOKABLE(BattleMenuDisp_ActSelect_Init)(BattleWork* wp, BattleCursor* cursor, BattleCommandAct* acts, BOOL flag) {
    s32 i;
    s32 idx;
    BattleSubMenu* menu;

    if (WP_SUBMENU(wp)) {
        BattleFree(WP_SUBMENU(wp));
    }
    WP_SUBMENU(wp) = BattleAlloc(sizeof(BattleSubMenu));
#ifdef TARGET_PC
    portSpeakBattleRingReset();
#endif
    if (flag & 1) {
        menu = WP_SUBMENU(wp);
        menu->cursor = cursor;
        menu->acts = acts;
        menu->scrollState = 10;
        menu->shown = 0;
        menu->prevAbsPos = cursor->absPos;
        idx = cursor->absPos;
        for (i = 0; i < cursor->count; i++) {
            if (idx == cursor->absPos) {
                menu->iconState[idx] = 10;
            } else {
                menu->iconState[idx] = 11;
            }
            menu->iconTimer[idx] = 0;
            menu->iconSlot[idx] = cursor->count - 1 + i;
            if (menu->iconSlot[idx] >= cursor->count) {
                menu->iconSlot[idx] -= cursor->count;
            }
            menu->iconFlags[idx] = 0;
            if (++idx >= cursor->count) {
                idx = 0;
            }
        }
    } else {
        menu = WP_SUBMENU(wp);
        menu->cursor = cursor;
        menu->acts = acts;
        menu->scrollState = 0;
        menu->shown = 0;
        menu->prevAbsPos = cursor->absPos;
        idx = cursor->absPos;
        for (i = 0; i < cursor->count; i++) {
            if (++idx >= cursor->count) {
                idx = 0;
            }
            menu->iconState[idx] = 0;
#if VERSION >= VERSION_US
            menu->iconTimer[idx] = (i * (gp->framerate * 10 / 60)) / 2;
#else
            menu->iconTimer[idx] = (i * 10) / 2;
#endif
            menu->iconSlot[idx] = i;
            menu->iconFlags[idx] = 0;
        }
    }
}

/** Per-frame update of the command ring; empty, as the animation runs in DrawMainMenu. */
void PORT_HOOKABLE(BattleMenuDisp_ActSelect_Main)(BattleWork* wp) {
}

/** Draw callback of the command ring. */
void PORT_HOOKABLE(BattleMenuDisp_ActSelect_Disp)(BattleWork* wp) {
    DrawMainMenu(wp);
}

/** Closes the command ring and frees its BattleSubMenu. */
void PORT_HOOKABLE(BattleMenuDisp_ActSelect_End)(BattleWork* wp) {
    if (WP_SUBMENU(wp)) {
        BattleFree(WP_SUBMENU(wp));
        WP_SUBMENU(wp) = NULL;
    }
}

/**
 * Animates and draws the main command ring: icons spread out around the ring,
 * rotate one slot left or right when the cursor moves, and the selected one becomes a bubble;
 * then draws the switch-places button and the DANGER/PERIL marks.
 * kakutable holds the slot angles for 3, 4 and 5 commands.
 */
void DrawMainMenu(BattleWork* wp_) {
    Mtx mtx[BTL_MENU_RING_MAX];
    Vec pos[BTL_MENU_RING_MAX];
    Mtx trans;
    Mtx rot;
    Mtx scale;
    f32 z[BTL_MENU_RING_MAX];
    f32 a;
    s32 i;
    BattleWork* wp = _battleWorkPointer;
    BattleSubMenu* menu = WP_SUBMENU(wp);
    BattleCursor* cursor = menu->cursor;
    f32 c;
    f32 ox;
    f32 oy;
    f32 b;
    s32 n;
    s32 diff;
    BattleCursor* mc;

#ifdef TARGET_PC
    /* the ring's scroll and icon animation step in this draw */
    portInterpKeep(menu, sizeof(*menu));
    portInterpKeep(cursor, sizeof(*cursor));
#endif
    camGetPtr(CAMERA_2D);
    switch (menu->scrollState) {
        case 0:
            n = 0;
            for (i = 0; i < cursor->count; i++) {
                if (menu->iconState[i] == 3) {
                    n++;
                }
            }
            if (n == cursor->count) {
                menu->scrollState = 1;
            }
            break;
        case 1:
            menu->shown = 1;
            mc = menu->cursor;
            diff = mc->absPos - menu->prevAbsPos;
            if (diff == 1 || -(mc->count - 1) == diff) {
                menu->scrollState = 2;
                menu->shown = 0;
                menu->prevAbsPos = menu->cursor->absPos;
                for (i = 0; i < cursor->count; i++) {
                    menu->iconState[i] = 4;
                    menu->iconTimer[i] = 0;
                    menu->iconTimer[i + 10] = menu->iconSlot[i];
                    menu->iconSlot[i]--;
                    if (menu->iconSlot[i] == -1) {
                        menu->iconSlot[i] = cursor->count - 1;
                    }
                }
            } else if (diff == -1 || mc->count - 1 == diff) {

                menu->scrollState = 2;
                menu->shown = 0;
                menu->prevAbsPos = menu->cursor->absPos;
                for (i = 0; i < cursor->count; i++) {
                    menu->iconState[i] = 5;
                    menu->iconTimer[i] = 0;
                    menu->iconTimer[i + 10] = menu->iconSlot[i];
                    menu->iconSlot[i]++;
                    if (menu->iconSlot[i] == cursor->count) {
                        menu->iconSlot[i] = 0;
                    }
                }
            }
            break;
        case 2:
            n = 0;
            for (i = 0; i < cursor->count; i++) {
                if (menu->iconState[i] == 3) {
                    n++;
                }
            }
            if (n == cursor->count) {
                menu->scrollState = 1;
            }
            break;
        case 10:
            menu->scrollState = 1;
            menu->shown = 1;
            break;
    }

    menu->iconsArrived = 0;
    for (i = 0; i < cursor->count; i++) {
        switch (menu->iconState[i]) {
            case 0:
                #ifdef TARGET_PC
                menu->iconTimer[i] -= portBattleMenuStep(); // Enhancements faster battle menus
                #else
                menu->iconTimer[i]--;
                #endif
                if (menu->iconTimer[i] <= 0) {
                    menu->iconState[i] = 1;
                    menu->iconTimer[i] = 0;
                }
                break;
            case 1:
                menu->iconFlags[i] |= 1;
                c = 0.0f;
#if VERSION >= VERSION_US
                a = c + menu->iconTimer[i] * (12.0f / gp->framerate);
#else
                a = c + 0.2f * menu->iconTimer[i];
#endif
                b = 3.1415927f * kakutable[cursor->count - 3][menu->iconSlot[i]] / 180.0f;
                if (a >= b) {
                    a = b;
                }
                GetRingCenter(&pos[i]);
                GetRingOffset(a, &ox, &oy);
                pos[i].x += ox;
                pos[i].y += oy;
                pos[i].z = oy;
                if (i == cursor->absPos) {
                    c = 270.0f + 90.0f * menu->iconTimer[i] / (f32)FPS_FRAMES(10);
                    if (c >= 360.0f) {
                        c = 0.0f;
                    }
                    PSMTXRotRad(rot, 'x', 0.017453292f * c);
                    PSMTXTrans(trans, 20.0f + pos[i].x, pos[i].y, pos[i].z);
                    PSMTXConcat(trans, rot, mtx[i]);
                    menu->iconFlags[i] |= 2;
                } else {
                    c = 270.0f + 90.0f * menu->iconTimer[i] / (f32)FPS_FRAMES(10);
                    if (c >= 360.0f) {
                        c = 0.0f;
                    }
                    PSMTXRotRad(rot, 'x', 0.017453292f * c);
                    PSMTXTrans(trans, pos[i].x, pos[i].y, pos[i].z);
                    PSMTXConcat(trans, rot, mtx[i]);
                }
                z[i] = 0.0f;
                if (a >= b && menu->iconTimer[i] >= FPS_FRAMES(10)) {
                    menu->iconState[i] = 3;
                    menu->iconTimer[i] = -1;
                }
                #ifdef TARGET_PC
                menu->iconTimer[i] += portBattleMenuStep(); // Enhancements faster battle menus
                #else
                menu->iconTimer[i]++;
                #endif
                break;
            case 3:
                a = 3.1415927f * kakutable[cursor->count - 3][menu->iconSlot[i]] / 180.0f;
                GetRingCenter(&pos[i]);
                GetRingOffset(a, &ox, &oy);
                pos[i].x += ox;
                pos[i].y += oy;
                pos[i].z = oy;
                if (i == cursor->absPos) {
                    PSMTXTrans(mtx[i], 20.0f + pos[i].x, pos[i].y, pos[i].z);
                    menu->iconFlags[i] |= 2;
                } else {
                    PSMTXTrans(mtx[i], pos[i].x, pos[i].y, pos[i].z);
                }
                z[i] = 0.0f;
                break;
            case 4:
                c = kakutable[cursor->count - 3][menu->iconTimer[i + 10]];
                b = kakutable[cursor->count - 3][menu->iconSlot[i]];
                if (0.0f == b) {
                    b = 360.0f;
                }
#if VERSION >= VERSION_US
                a = 3.1415927f * c / 180.0f + menu->iconTimer[i] * (12.0f / gp->framerate);
#else
                a = 3.1415927f * c / 180.0f + 0.2f * menu->iconTimer[i];
#endif
                b = 3.1415927f * b / 180.0f;
                if (a >= b) {
                    a = b;
                    menu->iconState[i] = 3;
                    menu->iconTimer[i] = -1;
                }
                GetRingCenter(&pos[i]);
                GetRingOffset(a, &ox, &oy);
                pos[i].x += ox;
                pos[i].y += oy;
                pos[i].z = oy;
                PSMTXTrans(mtx[i], pos[i].x, pos[i].y, pos[i].z);
                z[i] = 0.0f;
                menu->iconFlags[i] &= ~2;
                #ifdef TARGET_PC
                menu->iconTimer[i] += portBattleMenuStep(); // Enhancements faster battle menus
                #else
                menu->iconTimer[i]++;
                #endif
                break;
            case 5:
                c = kakutable[cursor->count - 3][menu->iconTimer[i + 10]];
                if (0.0f == c) {
                    c = 360.0f;
                }
#if VERSION >= VERSION_US
                a = 3.1415927f * c / 180.0f - menu->iconTimer[i] * (12.0f / gp->framerate);
#else
                a = 3.1415927f * c / 180.0f - 0.2f * menu->iconTimer[i];
#endif
                b = 3.1415927f * kakutable[cursor->count - 3][menu->iconSlot[i]] / 180.0f;
                if (a <= b) {
                    a = b;
                    menu->iconState[i] = 3;
                    menu->iconTimer[i] = -1;
                }
                GetRingCenter(&pos[i]);
                GetRingOffset(a, &ox, &oy);
                pos[i].x += ox;
                pos[i].y += oy;
                pos[i].z = oy;
                PSMTXTrans(mtx[i], pos[i].x, pos[i].y, pos[i].z);
                z[i] = 0.0f;
                menu->iconFlags[i] &= ~2;
                #ifdef TARGET_PC
                menu->iconTimer[i] += portBattleMenuStep(); // Enhancements faster battle menus
                #else
                menu->iconTimer[i]++;
                #endif
                break;
            case 10:
                menu->iconFlags[i] |= 1;
                menu->iconFlags[i] |= 2;
                GetRingCenter(&pos[i]);
                GetRingOffset(0.0f, &ox, &oy);
                pos[i].x += ox;
                pos[i].y += oy;
                pos[i].z = oy;
                pos[i].x = intplGetValue(4, -60.0f, pos[i].x, menu->iconTimer[i], FPS_FRAMES(12));
                pos[i].y = intplGetValue(4, 55.0f, pos[i].y, menu->iconTimer[i], FPS_FRAMES(12));
                PSMTXTrans(mtx[i], 20.0f + pos[i].x, pos[i].y, pos[i].z);
                z[i] = intplGetValue(0, 360.0f, 0.0f, menu->iconTimer[i], FPS_FRAMES(12));
                menu->iconTimer[i]++;
                if (menu->iconTimer[i] > FPS_FRAMES(12)) {
                    menu->iconState[i] = 3;
                }
                break;
            case 11:
                menu->iconFlags[i] |= 1;
                menu->iconFlags[i] &= ~2;
                a = 3.1415927f * kakutable[cursor->count - 3][menu->iconSlot[i]] / 180.0f;
                GetRingCenter(&pos[i]);
                GetRingOffset(a, &ox, &oy);
                pos[i].x += ox;
                pos[i].y += oy;
                pos[i].z = oy;
                a = 0.1f * menu->iconTimer[i];
                if (a >= 1.0f) {
                    menu->iconState[i] = 3;
                }
                PSMTXScale(scale, a, a, 1.0f);
                PSMTXTrans(trans, pos[i].x, pos[i].y, pos[i].z);
                PSMTXConcat(trans, scale, mtx[i]);
                z[i] = 0.0f;
                menu->iconTimer[i]++;
                break;
        }
    }
#ifdef TARGET_PC
    for (i = 0; i < BTL_MENU_RING_MAX; i++) { /* the mouse: the settled icons, 2 the front one (portBattleMenuPick) */
        sPickIconOn[i] = i < cursor->count && menu->iconState[i] == 3 ? (i == cursor->absPos ? 2 : 1) : 0;
        sPickIcon[i] = pos[i];
    }
    sPickIconFrame = VIGetRetraceCount();
#endif
    DrawMainIcon(menu, menu->acts, mtx, pos, z);
    DrawMenuPartyChangeButton();
    DrawMenuPinchMark();
}

/**
 * Sets up the move list (jumps, hammers, items, special moves or partner moves) for the given weapon table;
 * flag bit 0 plays the ring icons' leaving animation.
 */
void PORT_HOOKABLE(BattleMenuDisp_WeaponSelect_Init)(BattleWork* wp, BattleCursor* cursor, BattleCommandWeapon* weapons, BOOL flag) {
    BattleSubMenu* menu = NULL;
    BattleCursor* mainCursor = NULL;

    InitSubMenuCommonProcess(&menu, &mainCursor, cursor);
    menu->weapons = weapons;
    if (flag & 1) {
        InitSubMenuCommonProcess2(menu, mainCursor);
    } else {
        InitSubMenuCommonProcess3(menu, mainCursor);
    }
}

/** Per-frame update of the move list; empty. */
void PORT_HOOKABLE(BattleMenuDisp_WeaponSelect_Main)(BattleWork* wp) {
}

/** Draw callback of the move list. */
void PORT_HOOKABLE(BattleMenuDisp_WeaponSelect_Disp)(BattleWork* wp) {
    DrawWeaponWin();
}

/** Closes the move list and frees its BattleSubMenu. */
void PORT_HOOKABLE(BattleMenuDisp_WeaponSelect_End)(BattleWork* wp) {
    if (WP_SUBMENU(wp)) {
        BattleFree(WP_SUBMENU(wp));
        WP_SUBMENU(wp) = NULL;
    }
}

/**
 * Draws the move list: the ring icons, rows with each move's FP and Star Power costs,
 * the cursor and the help window (the item description for items and cooked dishes,
 * otherwise the move's description).
 */
void PORT_HOOKABLE(DrawWeaponWin)(void) {
    Mtx rowMtx[7];
    Mtx iconMtx[BTL_MENU_RING_MAX];
    Vec iconPos[BTL_MENU_RING_MAX];
    f32 iconAngle[BTL_MENU_RING_MAX];
    s32 enabled[7];
    const char* names[7];
    s32 costs[7];
    s32 p34[7];
    u16 icons[8];
    Vec v;
    f32 x;
    f32 y;
    BattleWork* wp = _battleWorkPointer;
    BattleCommand* cmd;
    BattleSubMenu* menu;
    BattleCursor* cursor;
    BattleUnit* unit;
    BattleWeapon* weapon;
    const char* help;
    s32 i;
    s32 idx;

    cmd = &wp->commandMenu;
    menu = cmd->subMenu;
    cursor = menu->cursor;
    unit = BattleGetUnitPtr(wp, wp->activeUnitId);
    weapon = menu->weapons[cursor->absPos].weapon;
    DrawSubMenuCommonProcess(&x, &y, iconMtx, iconPos, iconAngle, rowMtx);
    for (i = 0; i < 7; i++) {
        idx = (s32)menu->scrollPos + i;
        if (idx < cursor->count) {
            enabled[i] = menu->weapons[idx].enabled;
            icons[i] = cmd->weapon[idx].icon;
            names[i] = menu->weapons[idx].name;
            if (menu->weapons[idx].weapon) {
                costs[i] = BtlUnit_GetWeaponCost(unit, menu->weapons[idx].weapon);
            } else {
                costs[i] = 0;
            }
            if (menu->weapons[idx].weapon) {
                p34[i] = (u8)menu->weapons[idx].weapon->baseSpCost;
            } else {
                p34[i] = 0;
            }
        }
    }
    DrawMainIcon(menu, wp->commandMenu.act, iconMtx, iconPos, iconAngle);
#if VERSION >= VERSION_DEMO_EU
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, NULL, 220); // name width that the label is scaled down to fit
#else
#if VERSION <= VERSION_DEMO_JP
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, NULL);
#else
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, NULL, 0);
#endif
#endif
    v = (Vec){-60.0f, 35.0f, 0.0f};
    DrawMenuCursorAndScrollArrow(&v);
    if (weapon) {
        if (weapon->itemId) {
            help = itemDataTable[weapon->itemId].description;
        } else if (weapon == &ItemWeaponData_CookingItem) {
            help = itemDataTable[menu->weapons[cursor->absPos].itemId].description;
        } else {
            help = weapon->description;
        }
    } else {
        help = itemDataTable[menu->weapons[cursor->absPos].itemId].description;
    }
#ifdef TARGET_PC
    portSpeakBattleRow(menu->weapons[cursor->absPos].name,
                       weapon != NULL ? BtlUnit_GetWeaponCost(unit, weapon) : 0, help);
#endif
    if (help) {
        DrawMenuHelpWin(help, x, y);
    }
}

/** Sets up the Tactics list on Mario's or the partner's cursor; flag bit 0 plays the ring icons' leaving animation. */
void PORT_HOOKABLE(BattleMenuDisp_Operation_Init)(BattleWork* wp, BOOL flag) {
    BattleSubMenu* menu;
    BattleCursor* mainCursor;
    BattleCursor* cursor;

    if (BattleGetUnitPtr(wp, wp->activeUnitId)->currentKind == UNIT_MARIO) {
        cursor = &wp->commandMenu.cursor[8];
    } else {
        cursor = &wp->commandMenu.cursor[9];
    }
    InitSubMenuCommonProcess(&menu, &mainCursor, cursor);
    if (flag & 1) {
        InitSubMenuCommonProcess2(menu, mainCursor);
    } else {
        InitSubMenuCommonProcess3(menu, mainCursor);
    }
}

/** Per-frame update of the Tactics list; empty. */
void PORT_HOOKABLE(BattleMenuDisp_Operation_Main)(BattleWork* wp) {
}

/** Draw callback of the Tactics list. */
void PORT_HOOKABLE(BattleMenuDisp_Operation_Disp)(BattleWork* wp) {
    DrawOperationWin();
}

/** Closes the Tactics list and frees its BattleSubMenu. */
void PORT_HOOKABLE(BattleMenuDisp_Operation_End)(BattleWork* wp) {
    if (WP_SUBMENU(wp)) {
        BattleFree(WP_SUBMENU(wp));
        WP_SUBMENU(wp) = NULL;
    }
}

/**
 * Draws the Tactics list (Change Partner, Defend, Run Away, ...) with its FP costs, cursor and help window.
 * In the demos every row shows the first row's cost.
 */
void DrawOperationWin(void) {
    Mtx rowMtx[7];
    Mtx iconMtx[BTL_MENU_RING_MAX];
    Vec iconPos[BTL_MENU_RING_MAX];
    f32 iconAngle[BTL_MENU_RING_MAX];
    s32 enabled[7];
    const char* names[7];
    s32 costs[7];
    s32 p34[7];
    u16 icons[8];
    Vec v;
    f32 x;
    f32 y;
    BattleWork* wp = _battleWorkPointer;
    BattleSubMenu* menu = WP_SUBMENU(wp);
    BattleCursor* cursor = menu->cursor;
    BattleCommandOperation* items;
    s32 i;
    s32 idx;

    BattleGetUnitPtr(wp, wp->activeUnitId);
    items = wp->commandMenu.operation;
    DrawSubMenuCommonProcess(&x, &y, iconMtx, iconPos, iconAngle, rowMtx);
    for (i = 0; i < 7; i++) {
        idx = (s32)menu->scrollPos + i;
        if (idx < cursor->count) {
            enabled[i] = items[idx].enabled;
            if (items[i].icon) {
                icons[i] = items[idx].icon;
            } else {
                icons[i] = ICON_18B;
            }
            names[i] = items[idx].name;
#if VERSION <= VERSION_DEMO_JP
            costs[i] = items->cost; // the demo reads the first row's cost for every row
#else
            costs[i] = items[idx].cost;
#endif
            p34[i] = 0;
        }
    }
    DrawMainIcon(menu, wp->commandMenu.act, iconMtx, iconPos, iconAngle);
#ifdef TARGET_PC
    {
        /* (Change Partner's row: the one out, as the game's: one of Luigi's partners worn there, his own picture;
           a list picture is otherwise its partner's own, luigi_faces_aurora.c portSlFriendIconOverride) */
        BattleUnit* unit = BattleGetUnitPtr(wp, wp->activeUnitId);
        const BattleUnit* out = unit == NULL ? NULL
                                : unit->currentKind >= TYPE_PARTNER_MIN && unit->currentKind < TYPE_PARTNER_MAX
                                    ? unit
                                    : BattleGetPartnerPtr(wp, unit);
        const s32 worn = out != NULL ? portMemberWorn(BattleTransPartyId(out->currentKind)) : 0;
        /* (and a Pixl or a Paper Mario 64 partner out: his; every list picture is its partner's own otherwise,
           spm_pixl_party_pc.c portSpmPixlIcon, pm64_partner_pc.c portPm64HudFace) */
        portSlFriendIconForce(portMemberLuigi(worn) > 0 ? portMemberLuigi(worn) : 0);
        portSpmPixlIconForce(portMemberPixl(worn) > 0 ? portMemberPixl(worn) : 0);
        portPm64IconFace(portMemberPm64(worn));
        {
            static s32 sSaid = -1; /* (once each time it changes) */
            if (sSaid != worn) {
                sSaid = worn;
                printf("[partner icons] Tactics Change Partner row: member %d's picture\n", (int)worn);
                fflush(stdout);
            }
        }
    }
#endif
#if VERSION <= VERSION_DEMO_JP
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, NULL);
#else
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, NULL, 0);
#endif
#ifdef TARGET_PC
    portSlFriendIconForce(0);
    portSpmPixlIconForce(0);
    portPm64IconFace(0);
#endif
    v = (Vec){-60.0f, 35.0f, 0.0f};
    DrawMenuCursorAndScrollArrow(&v);
#ifdef TARGET_PC
    portSpeakBattleRow(items[cursor->absPos].name, items[cursor->absPos].cost, items[cursor->absPos].help);
#endif
    if (items[cursor->absPos].help) {
        DrawMenuHelpWin(items[cursor->absPos].help, x, y);
    }
}

/**
 * Sets up the Change Partner list; here flag bit 0 skips the ring icons' leaving animation (the reverse of the
 * other lists).
 */
void PORT_HOOKABLE(BattleMenuDisp_ChangePartySelect_Init)(BattleWork* wp, BOOL flag) {
    BattleSubMenu* menu;
    BattleCursor* mainCursor;

    InitSubMenuCommonProcess(&menu, &mainCursor, &wp->commandMenu.cursor[10]);
    if (flag & 1) {
        InitSubMenuCommonProcess3(menu, mainCursor);
    } else {
        InitSubMenuCommonProcess2(menu, mainCursor);
    }
#ifdef TARGET_PC
    btlPartyIconLog(wp->commandMenu.party, wp->commandMenu.cursor[10].count);
#endif
}

/** Per-frame update of the Change Partner list; empty. */
void PORT_HOOKABLE(BattleMenuDisp_ChangePartySelect_Main)(BattleWork* wp) {
}

/** Draw callback of the Change Partner list. */
void PORT_HOOKABLE(BattleMenuDisp_ChangePartySelect_Disp)(BattleWork* wp) {
    DrawChangePartyWin();
}

/** Closes the Change Partner list and frees its BattleSubMenu. */
void PORT_HOOKABLE(BattleMenuDisp_ChangePartySelect_End)(BattleWork* wp) {
    if (WP_SUBMENU(wp)) {
        BattleFree(WP_SUBMENU(wp));
        WP_SUBMENU(wp) = NULL;
    }
}

/** Draws the Change Partner list with each partner's HP, the cursor and the help window. */
void DrawChangePartyWin(void) {
    Mtx rowMtx[7];
    Mtx iconMtx[BTL_MENU_RING_MAX];
    Vec iconPos[BTL_MENU_RING_MAX];
    f32 iconAngle[BTL_MENU_RING_MAX];
    s32 enabled[7];
    const char* names[7];
    s32 costs[7];
    s32 p34[7];
    u16 icons[8];
    Vec v;
    f32 x;
    f32 y;
    BattleWork* wp = _battleWorkPointer;
    BattleSubMenu* menu = WP_SUBMENU(wp);
    BattleCursor* cursor = menu->cursor;
    BattleCommandParty* items;
    s32 i;
    s32 idx;

    BattleGetUnitPtr(wp, wp->activeUnitId);
    items = wp->commandMenu.party;
    DrawSubMenuCommonProcess(&x, &y, iconMtx, iconPos, iconAngle, rowMtx);
    for (i = 0; i < 7; i++) {
        idx = (s32)menu->scrollPos + i;
        if (idx < cursor->count) {
            enabled[i] = items[idx].enabled;
            if (items[idx].icon) {
                icons[i] = items[idx].icon;
            } else {
                icons[i] = ICON_18B;
            }
            names[i] = items[idx].name;
            costs[i] = 0;
            p34[i] = 0;
        }
    }
    DrawMainIcon(menu, wp->commandMenu.act, iconMtx, iconPos, iconAngle);
#if VERSION >= VERSION_DEMO_EU
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, items, 150); // name width that the label is scaled down to fit
#else
#if VERSION <= VERSION_DEMO_JP
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, items);
#else
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, items, 1);
#endif
#endif
    v = (Vec){-60.0f, 35.0f, 0.0f};
    DrawMenuCursorAndScrollArrow(&v);
#ifdef TARGET_PC
    portSpeakBattleRow(items[cursor->absPos].name, 0, items[cursor->absPos].help);
#endif
    if (items[cursor->absPos].help) {
        DrawMenuHelpWin(items[cursor->absPos].help, x, y);
    }
}

/** Sets up the Double/Triple Dip choice list; flag bit 0 plays the ring icons' leaving animation. */
void PORT_HOOKABLE(BattleMenuDisp_MultiItem_Init)(BattleWork* wp, BOOL flag) {
    BattleSubMenu* menu;
    BattleCursor* mainCursor;

    InitSubMenuCommonProcess(&menu, &mainCursor, &wp->commandMenu.cursor[12]);
    if (flag & 1) {
        InitSubMenuCommonProcess2(menu, mainCursor);
    } else {
        InitSubMenuCommonProcess3(menu, mainCursor);
    }
}

/** Per-frame update of the Double/Triple Dip list; empty. */
void PORT_HOOKABLE(BattleMenuDisp_MultiItem_Main)(BattleWork* wp) {
}

/** Draw callback of the Double/Triple Dip list. */
void PORT_HOOKABLE(BattleMenuDisp_MultiItem_Disp)(BattleWork* wp) {
    DrawMultiItemWin();
}

/** Closes the Double/Triple Dip list and frees its BattleSubMenu. */
void PORT_HOOKABLE(BattleMenuDisp_MultiItem_End)(BattleWork* wp) {
    if (WP_SUBMENU(wp)) {
        BattleFree(WP_SUBMENU(wp));
        WP_SUBMENU(wp) = NULL;
    }
}

/**
 * Draws the Double/Triple Dip list (one, two or three items this turn) with each option's FP cost,
 * the cursor and the help window.
 */
void DrawMultiItemWin(void) {
    Mtx rowMtx[7];
    Mtx iconMtx[BTL_MENU_RING_MAX];
    Vec iconPos[BTL_MENU_RING_MAX];
    f32 iconAngle[BTL_MENU_RING_MAX];
    s32 enabled[7];
    const char* names[7];
    s32 costs[7];
    s32 p34[7];
    u16 icons[8];
    Vec v;
    f32 x;
    f32 y;
    BattleWork* wp = _battleWorkPointer;
    BattleSubMenu* menu = WP_SUBMENU(wp);
    BattleCursor* cursor = menu->cursor;
    BattleCommandMultiItem* items;
    s32 i;
    s32 idx;

    BattleGetUnitPtr(wp, wp->activeUnitId);
    items = wp->commandMenu.multiItem;
    DrawSubMenuCommonProcess(&x, &y, iconMtx, iconPos, iconAngle, rowMtx);
    for (i = 0; i < 7; i++) {
        idx = (s32)menu->scrollPos + i;
        if (idx < cursor->count) {
            enabled[i] = items[idx].enabled;
            if (items[idx].icon) {
                icons[i] = items[idx].icon;
            } else {
                icons[i] = ICON_18B;
            }
            names[i] = items[idx].name;
            costs[i] = items[idx].cost;
            p34[i] = 0;
        }
    }
    DrawMainIcon(menu, wp->commandMenu.act, iconMtx, iconPos, iconAngle);
#if VERSION <= VERSION_DEMO_JP
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, NULL);
#else
    DrawSubIcon(menu, rowMtx, enabled, icons, names, costs, p34, NULL, 0);
#endif
    v = (Vec){-60.0f, 35.0f, 0.0f};
    DrawMenuCursorAndScrollArrow(&v);
#ifdef TARGET_PC
    portSpeakBattleRow(items[cursor->absPos].name, items[cursor->absPos].cost, items[cursor->absPos].help);
#endif
    if (items[cursor->absPos].help) {
        DrawMenuHelpWin(items[cursor->absPos].help, x, y);
    }
}

#ifdef PORT_MODS
#include "port/hooks/src_battle_battle_menu_disp.inc"
#endif
