/* Players 3 and 4's own fighters in battle ("Four fighters", port/include/port/coop_extras.h, docs/PLAYERS.md): each
 * one's HP at the bottom of the screen, in the game's own status bar style (statuswindow.c portStatusWinDispBar: its
 * HP banner, the partner's face on it, its numbers), with the seat's tag ("3P", "4P") in the players' colour before
 * it. The bars stand side by side after Brothers mode's Luigi's or an own partner's bar (the same row, the same
 * slide in and out with the game's bar), and a bar that would pass the screen's right edge goes on a row above, so
 * no two ever overlap at 4:3, 16:9 or a phone's wider screen. FP only for a fighter that has its own (Own partners):
 * otherwise it is Mario's, already on his row. Grey at 0 HP. Not under the battle's recap card. Online, this
 * screen's own player's fighter comes first. Draw-only: nothing here takes a random number or changes the battle.
 * Nothing here acts unless an extra stands (portCoopExtrasStanding), never in a versus fight. */
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "port/brothers.h"
#include "port/coop_extras.h"
#include "port/coop_partners.h"
#include "port/members.h"
#include "port/players.h"
#include "port/statesync.h"
#include "port/stats.h" /* portRecapRect: the battle's recap card */
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/dispdrv.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include "system.h"
#include "wide_x.h"

#include <stdio.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* ---- statuswindow.c's bar (the same layout there) ---- */
typedef struct PortHudBar {
    StatusValue v;
    s32 face;
    f32 openY;
    f32 x;
    u8 hpFpOnly;
    u8 grey;
    u8 pad[2];
} PortHudBar;
void portStatusWinDispBar(CameraId camId, void* param);
StatusWindowWork* portStatusWinWork(void);

/* The bars' places, in the 2D camera's units (x centred on 0, y up). The status window's own x is -304 (the 4:3
 * frame's left edge), and its parts are drawn right of it: the HP heart's left edge about 20 in, the HP numbers'
 * right end about 178, the FP's about 360. A slot is the tag's room, the bar and a gap. */
#define BAR_X0 -304.0f    /* the status window's x (statuswindow.c statusWinInit) */
#define BAR_ROW_Y -176.0f /* the bottom row's top, open (Luigi's and an own partner's: brothers_aurora.c) */
#define BAR_ROW_STEP 46.0f /* a row above: its parts' foot 6 over the lower row's heads */
#define BAR_TAG_ROOM 32.0f /* the "3P" tag, before the bar's heart */
#define BAR_HEART_IN 20.0f /* the heart's left edge from the bar's x */
#define BAR_HP_W 178.0f    /* the bar's right end from its x: the HP banner alone */
#define BAR_HPFP_W 360.0f  /* ... the HP and FP banners */
#define BAR_GAP 10.0f
#define TAG_SCALE 0.7f

typedef struct ExtraBar {
    PortHudBar bar; /* (first: portStatusWinDispBar takes it) */
    int seat;
    f32 tagRight; /* the tag's right end, the screen's units */
} ExtraBar;

static ExtraBar sBars[PORT_EXTRAS_MAX];

static BattleUnit* luigiUnit(BattleWork* wp) {
    int i;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u != NULL && portBrothersLuigiUnit(u)) {
            return u;
        }
    }
    return NULL;
}

/* the game's bar at the bottom already: Brothers mode's Luigi's (always HP and FP), or the main partner's when it is
   a player's own (Own partners), as their files draw them */
static int otherBarShown(BattleWork* wp) {
    BattleUnit* party;
    if (portBrothersOn()) {
        return luigiUnit(wp) != NULL;
    }
    party = (BattleUnit*)portCoopExtrasHudParty(wp, BattleGetPartyPtr(wp));
    return party != NULL && portCoopPartnersUnitOwn(party) != 0;
}

static void extraHud(CameraId camId, void* param) {
    ExtraBar* b = (ExtraBar*)param;
    StatusWindowWork* sw = portStatusWinWork();
    char tag[4];
    f32 y, w;
    unsigned c;
    u8 a;
    if (b == NULL || sw == NULL || (sw->flags & STATUSWIN_FLAG_DISP_OFF)) {
        return;
    }
    portStatusWinDispBar(camId, &b->bar);
    /* the seat's tag, in the players' colour with the game's edge, beside the heart (its middle at the bar's top - 40,
       where the game's banners stand), right-aligned to the room left for it */
    snprintf(tag, sizeof(tag), "%dP", b->seat);
    y = b->bar.openY - (sw->y - sw->openY);
    c = portPlayerColour(b->seat - 1);
    a = b->bar.grey ? 0x90 : 0xFF;
    w = (f32)FontGetMessageWidth(tag) * TAG_SCALE;
    FontDrawStart_alpha(a);
    FontDrawEdge();
    FontDrawColor((GXColor){(u8)(c >> 24), (u8)(c >> 16), (u8)(c >> 8), a});
    FontDrawScale(TAG_SCALE);
    FontDrawString(b->tagRight - w, y - 40.0f + 9.0f, tag);
}

/* each change, in the log (tests): who stands and their HP */
static void hudLog(const BattleUnit* const units[PORT_EXTRAS_MAX], const PortExtra* const rows[PORT_EXTRAS_MAX]) {
    static int sSaid[PORT_EXTRAS_MAX][3] = {{-1, -1, -1}, {-1, -1, -1}};
    int now[PORT_EXTRAS_MAX][3], k;
    const char* name[PORT_EXTRAS_MAX];
    int hp[PORT_EXTRAS_MAX], maxHp[PORT_EXTRAS_MAX];
    for (k = 0; k < PORT_EXTRAS_MAX; k++) {
        /* (by seat: P3's first, P4's second) */
        const int s = k + 3;
        int i;
        now[k][0] = now[k][1] = now[k][2] = -1;
        name[k] = "-";
        hp[k] = maxHp[k] = 0;
        for (i = 0; i < PORT_EXTRAS_MAX; i++) {
            if (rows[i] != NULL && units[i] != NULL && rows[i]->seat == s) {
                const int m = rows[i]->worn > 0 ? rows[i]->worn : rows[i]->member;
                const char* n = portMemberName(m);
                name[k] = n != NULL && n[0] != '\0' ? n : "?";
                hp[k] = units[i]->currentHp;
                maxHp[k] = units[i]->maxHp;
                now[k][0] = m;
                now[k][1] = hp[k];
                now[k][2] = maxHp[k];
            }
        }
    }
    if (memcmp(now, sSaid, sizeof(now)) != 0) {
        memcpy(sSaid, now, sizeof(now));
        printf("[extras] battle HUD: P3 %s HP %d/%d, P4 %s HP %d/%d\n", name[0], hp[0], maxHp[0], name[1], hp[1],
               maxHp[1]);
        fflush(stdout);
    }
}

static void statusWinPost(void) {
    BattleWork* wp = _battleWorkPointer;
    const PortExtra* rows[PORT_EXTRAS_MAX] = {NULL, NULL};
    const BattleUnit* units[PORT_EXTRAS_MAX] = {NULL, NULL};
    int order[PORT_EXTRAS_MAX], n = 0, i, k, row, mine = 0;
    f32 dx, left, right, at;
    float rx, ry, rw, rh;
    if (gp == NULL || !gp->inBattle || wp == NULL || portVersusOn() || portCoopExtrasStanding() <= 0) {
        return;
    }
    for (i = 0; i < PORT_EXTRAS_MAX; i++) {
        const PortExtra* e = portCoopExtraAt(i);
        BattleUnit* u = e != NULL && e->unitId >= 0 && e->unitId < BATTLE_UNIT_MAX ? BattleGetUnitPtr(wp, e->unitId)
                                                                                    : NULL;
        if (u != NULL && (e->seat == 3 || e->seat == 4)) {
            rows[i] = e;
            units[i] = u;
        }
    }
    hudLog(units, rows);
    if (portRecapRect(&rx, &ry, &rw, &rh)) {
        return; /* (not under the battle's recap card, as Luigi's) */
    }
    {
        /* online: this screen's own player's fighter first (its character: 2 seat 3's, 3 seat 4's) */
        const int self = portStateSyncBattleSelf();
        const int ch = self >= 0 ? portStateSyncBattleCharacterOf(self) : -1;
        mine = ch == 2 || ch == 3 ? ch + 1 : 0;
    }
    for (k = 0; k < 2; k++) {
        for (i = 0; i < PORT_EXTRAS_MAX; i++) {
            if (units[i] != NULL && ((k == 0) == (rows[i]->seat == mine))) {
                order[n++] = i;
            }
        }
    }
    /* in the screen's units: the status window's parts move by dx (the widescreen HUD's spread to the left edge),
       and the screen's right edge is WIDE_X(304) (304 at 4:3) */
    dx = WIDE_HUD_DX(0.0f);
    left = BAR_X0 + dx;
    if (left < -WIDE_X(304.0f)) {
        left = -WIDE_X(304.0f); /* (a status bar pushed past the edge: ours on the screen) */
    }
    right = WIDE_X(304.0f) - 4.0f;
    at = otherBarShown(wp) ? BAR_X0 + dx + BAR_HPFP_W + BAR_GAP : left;
    row = 0;
    for (k = 0; k < n; k++) {
        ExtraBar* b = &sBars[k];
        const BattleUnit* u = units[order[k]];
        const PortExtra* e = rows[order[k]];
        const int fp = portCoopPartnersUnitOwn(u) != 0; /* (its own FP: Own partners) */
        const f32 w = BAR_TAG_ROOM + (fp ? BAR_HPFP_W : BAR_HP_W) - BAR_HEART_IN;
        if (at + w > right && at > left) {
            row++;
            at = left;
        }
        memset(b, 0, sizeof(*b));
        b->seat = e->seat;
        b->bar.v.hp = u->currentHp > 0 ? u->currentHp : 0;
        b->bar.v.maxHp = u->maxHp;
        b->bar.v.fp = fp ? u->currentFp : 0;
        b->bar.v.maxFp = fp ? u->maxFp : 0;
        b->bar.face = (s32)BattleTransPartyId(u->currentKind); /* (a look's face: the icon's own, as the party row) */
        b->bar.openY = BAR_ROW_Y + BAR_ROW_STEP * (f32)row;
        b->bar.x = at + BAR_TAG_ROOM - BAR_HEART_IN - dx; /* (the window's x: its parts moved by dx again) */
        b->bar.hpFpOnly = fp ? 1 : 2;
        b->bar.grey = u->currentHp <= 0;
        b->tagRight = at + BAR_TAG_ROOM - 4.0f;
        at += w + BAR_GAP;
        dispEntry(CAMERA_2D, 500.0f, 0, extraHud, b);
    }
}

/* port/mods/mods.cpp, after portCoopExtrasRegister */
void portCoopExtrasHudRegister(void) {
    portModHostAddHook(1, kSlot_statusWinMain, (void*)statusWinPost);
}
