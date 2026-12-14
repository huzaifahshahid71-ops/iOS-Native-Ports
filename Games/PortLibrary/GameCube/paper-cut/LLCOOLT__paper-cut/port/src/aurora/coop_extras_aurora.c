/* Players 3 and 4's own fighters in battle: the game hooks (port/include/port/coop_extras.h, docs/PLAYERS.md
 * "Players 3 and 4 in battle"; the table and its rules are port/src/common/coop_extras_pc.c).
 *
 * Brothers mode's technique for Luigi, for the partner's kind: each extra is a partner-kind unit entered after the
 * game's own (Btl_UnitSetup), flagged UNIT_FLAG_NOT_ACTIVE_PARTNER from its entry so the game's BattleGetPartyPtr
 * never takes it for the partner, except while it acts: then BattleGetPartyPtr gives it (its menu, its moves, its
 * partner change, its FP and action commands). Its turns are the game's (every unit of the phase is queued), its
 * controller its seat's (second_player_pc.c's partnerOwner). Registered after Brothers mode's and Own partners'
 * hooks, so the partner and Luigi already stand where they will when the extras come in. Nothing here acts in a
 * battle without extras. */
#include "port/coop_extras.h"
#include "port/brothers.h"
#include "port/coop_partners.h"
#include "port/hook_list.h"
#include "port/members.h"
#include "port/mod_host.h"
#include "port/statesync.h"
#include "port/tips.h"
#include "battle/battle.h"
#include "battle/battle_party.h"
#include "battle/battle_unit.h"
#include "driver/npcdrv.h"
#include "manager/evtmgr.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"


#include <stdio.h>
#include <stdlib.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* BtlUnit_Entry keeps the setup's pointer: one kept setup per row, as Luigi's */
static BattleUnitSetup sExtraSetup[PORT_EXTRAS_MAX];
static int sChanging = -1;    /* the row whose acting extra changes partner (BattleChangeParty, before -> after) */
static u32 sFirstActStep;     /* SEQ_FIRST_ACT before btlseqFirstAct ran this frame */
static int sStrikeConverted;  /* the first strike made the extra's own (Koops' shell, Bobbery's bomb) */
static int sHpLogged;         /* the enemies' HP scaling said once this battle */

/* ---- Btl_UnitSetup ---- */

/* before it: who brings an extra (no unit exists yet; the enemies' HP scaling is known as they enter) */
static int unitSetupPre(BOOL* r, BattleWork** wpp) {
    const int strikeSeat = portCoopFirstStrikeSeat(); /* (its touch's: the battle starting now) */
    int i;
    (void)r;
    sChanging = -1;
    sStrikeConverted = 0;
    sHpLogged = 0;
    if (!portCoopExtrasBegin(*wpp)) {
        return 0;
    }
    for (i = 0; strikeSeat != 0 && i < PORT_EXTRAS_MAX; i++) {
        const PortExtra* x = portCoopExtraAt(i);
        if (x != NULL && x->seat == strikeSeat) {
            portCoopExtrasSetStrike(strikeSeat);
        }
    }
    return 0;
}

/* Where they stand: a back row (z -40 or less) behind Mario and his partner, inside the stage at 4:3 (whose curtain
 * hides x below about -175; no unit's feet past x -172). Mario's home is x -100, the partner's -140 z 5; with Luigi
 * (Brothers mode) Mario is at -88, Luigi -124 z -14, the partner -160. With no partner out, the first extra takes the
 * partner's own place. By row: the first extra in the battle, then the second. */
static void placeOf(int row, int luigi, int partner, f32* x, f32* z) {
    static const f32 kBrothers[PORT_EXTRAS_MAX][2] = {{-106.0f, -48.0f}, {-146.0f, -48.0f}};
    static const f32 kPartner[PORT_EXTRAS_MAX][2] = {{-118.0f, -40.0f}, {-158.0f, -40.0f}};
    static const f32 kAlone[PORT_EXTRAS_MAX][2] = {{-140.0f, 5.0f}, {-118.0f, -40.0f}};
    const f32(*t)[2] = luigi ? kBrothers : partner ? kPartner : kAlone;
    *x = t[row][0];
    *z = t[row][1];
}

static int luigiStands(BattleWork* wp) {
    int i;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        if (portBrothersLuigiUnit(BattleGetUnitPtr(wp, i))) {
            return 1;
        }
    }
    return 0;
}

/* The hero side in one row from the stage's left, which has room to spare: with extras the game's own places (Mario
 * -100, the partner -140) put the allies in one heap. Every ally is a player's, so at most four stand (Mario, Luigi
 * or the partner, the partner or player 3's fighter, player 4's). The row is anchored at the left: the last ally on
 * the back row at MOST_BACK (short of the front-left bush, which covers feet past about -150 at 4:3 and 16:9), each
 * neighbour ALLY_STEP to the right, a few units of depth between them (6 and -16 in turn) so no two papers lie in
 * one plane, Mario at the front (the right) at MOST_BACK + ALLY_STEP * (n - 1): four allies at -51, -84, -117, -150,
 * three at -84, -117, -150. Their homes: every move's approach and way back, and the enemies' aim, go by them. Two
 * allies keep the game's own places (Mario never left of its -100). */
#define MOST_BACK -150.0f /* (the stage's left, short of the front bush) */
#define ALLY_STEP 33.0f   /* (an ally's paper is about 20-30 wide) */
#define ALLIES_MAX 4      /* (four players, four allies) */
static void arrange(BattleWork* wp, int luigi) {
    static const f32 kDepth[2] = {-16.0f, 6.0f};
    BattleUnit* who[ALLIES_MAX];
    int n = 0, i, k;
    who[n++] = BattleGetMarioPtr(wp);
    if (luigi) {
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            BattleUnit* u = BattleGetUnitPtr(wp, i);
            if (portBrothersLuigiUnit(u)) {
                who[n++] = u;
                break;
            }
        }
    }
    who[n] = BattleGetPartyPtr(wp); /* (the game's partner: no extra acts yet) */
    n += who[n] != NULL && !portBrothersLuigiUnit(who[n]);
    for (k = 0; k < PORT_EXTRAS_MAX && n < ALLIES_MAX; k++) {
        BattleUnit* u = (BattleUnit*)portCoopExtraUnitPtr(k);
        if (u != NULL) {
            who[n++] = u;
        }
    }
    if (who[0] == NULL || n <= 2) {
        return;
    }
    printf("[extras] formation: %d allies:", n);
    for (i = 0; i < n; i++) {
        /* (the last on the back row) */
        f32 x = MOST_BACK + ALLY_STEP * (f32)(n - 1 - i), y, z = kDepth[(n - 1 - i) & 1], hx, hz;
        if (who[i] == NULL) {
            continue;
        }
        BtlUnit_GetHomePos(who[i], &hx, &y, &hz); /* (its height kept: the stage's floor where it stood) */
        BtlUnit_SetHomePos(who[i], x, y, z);
        BtlUnit_SetPos(who[i], x, y, z);
        printf(" unit %d at %.0f,%.0f", (int)who[i]->unitId, (double)x, (double)z);
    }
    printf("\n");
    fflush(stdout);
}

/* after it: each extra enters, as Btl_UnitSetup enters the partner */
static void unitSetupPost(BOOL* r, BattleWork* wp) {
    int i, luigi, partner, n = 0;
    (void)r;
    if (portCoopExtrasStanding() == 0 || wp == NULL) {
        return;
    }
    luigi = luigiStands(wp);
    partner = BattleGetPartyPtr(wp) != NULL; /* (the game's partner: no extra acts yet) */
    for (i = 0; i < PORT_EXTRAS_MAX; i++) {
        const PortExtra* x = portCoopExtraAt(i);
        const BattleUnitSetup* member;
        BattleUnit* u;
        BattleUnitType kind;
        f32 px, pz, hx, hy, hz;
        if (x == NULL) {
            continue;
        }
        kind = BattleTransPartyIdToUnitKind(x->member);
        if (kind < TYPE_PARTNER_MIN || kind >= TYPE_PARTNER_MAX) {
            portCoopExtrasSetUnit(i, -1);
            continue;
        }
        /* (the party's worn member of that partner: a Paper Mario 64 partner's or a Pixl's own unit, as the
           partner's; none made here, a ROM unlinked: the partner's own) */
        member = x->worn > 7 ? portMemberUnitSetup(x->worn) : NULL;
        sExtraSetup[i] = *(member != NULL ? member : &entryunit_party[kind - UNIT_GOOMBELLA]);
        placeOf(n, luigi, partner, &px, &pz);
        sExtraSetup[i].position.x = px;
        sExtraSetup[i].position.z = pz;
        u = BtlUnit_Entry(&sExtraSetup[i]);
        if (u == NULL) {
            portCoopExtrasSetUnit(i, -1);
            continue;
        }
        /* (never the game's partner, and its seat's from here on: the badges' and stats' hooks below ask whose
           it is) */
        u->flags |= UNIT_FLAG_NOT_ACTIVE_PARTNER;
        portCoopExtrasSetUnit(i, u->unitId);
        BtlUnit_GetHomePos(u, &hx, &hy, &hz);
        hy += BattleGetFloorHeight(wp, px, hy, pz);
        BtlUnit_SetHomePos(u, px, hy, pz);
        BtlUnit_SetPos(u, px, hy, pz);
        BtlUnit_EquipItem(u, EQUIP_PARTNER | EQUIP_RESET, ITEM_NULL); /* (the P badges, as the partner wears them) */
        BtlUnit_SetParamFromPouch(u); /* (that partner's own HP and statuses; Own partners: its player's) */
        n++;
        printf("[extras] P%d's %s in the battle (unit %d, HP %d/%d) at %.0f,%.0f\n", x->seat,
               portMemberName(x->worn) != NULL ? portMemberName(x->worn) : "partner", (int)u->unitId,
               (int)u->currentHp, (int)u->maxHp, (double)px, (double)pz);
        fflush(stdout);
    }
    if (n > 0) {
        arrange(wp, luigi);
        printf("[extras] %d extra%s fight%s; enemies' HP x%d%%\n", n, n > 1 ? "s" : "", n > 1 ? "" : "s",
               portCoopExtrasEnemyHpPercent());
        fflush(stdout);
        portTipOffer(PORT_TIP_FOUR_FIGHTERS); /* (the first time on this install: what this is) */
    }
}

/* ---- the acting extra is "the partner" ---- */

static int partyPre(BattleUnit** r, BattleWork** wp) {
    BattleUnit* u;
    (void)wp;
    if ((u = (BattleUnit*)portCoopExtraActing()) == NULL) {
        return 0;
    }
    *r = u;
    return 1;
}

/* the menu's change of position: Mario and the game's partner; never while an extra acts (it would take the
   extra for the partner) */
static int changePositionPre(BOOL* r, BattleWork** wp) {
    static const void* sSaid; /* (the acting extra it was last said for: once a turn in the log) */
    const void* acting = portCoopExtraActing();
    (void)wp;
    if (acting == NULL) {
        sSaid = NULL;
        return 0;
    }
    if (acting != sSaid) {
        sSaid = acting;
        printf("[extras] change position off while P%d acts\n", portCoopExtraUnit(acting));
        fflush(stdout);
    }
    *r = FALSE;
    return 1;
}

/* an extra's Change Partner: the new unit is its row's (never the game's partner), the old one goes (its event) */
static int changePartyPre(BattleUnit** r, BattleWork** wp) {
    (void)r;
    (void)wp;
    sChanging = portCoopExtrasRow(portCoopExtraActing());
    return 0;
}

static void changePartyPost(BattleUnit** r, BattleWork* wp) {
    const int row = sChanging;
    BattleUnit* u = r != NULL ? *r : NULL;
    int engine;
    (void)wp;
    sChanging = -1;
    if (row < 0 || u == NULL) {
        return;
    }
    u->flags |= UNIT_FLAG_NOT_ACTIVE_PARTNER;
    engine = (int)BattleTransPartyId(u->currentKind);
    portCoopExtrasChanged(row, (int)u->unitId, engine, portMemberWorn(engine));
    if (portCoopOwnPartnersOn()) {
        /* (Own partners: its stats are its player's; the game's badge pass asked before the row knew the unit) */
        BtlUnit_EquipItem(u, EQUIP_PARTNER | EQUIP_RESET, ITEM_NULL);
    }
}

/* ---- the first strike ---- */

/* before the battle's opening: player 3's or 4's own strike in the field (B on an enemy) with Koops or Bobbery
   fighting as their extra opens with that extra's own first strike (his shell, his bomb) in place of Mario's
   hammer's. Not online: the strike is the host's game's alone, and the opening must be every game's alike */
static int firstActPre(BattleWork** wpp) {
    BattleWork* wp = *wpp;
    int seat, i;
    sFirstActStep = wp != NULL ? (u32)BattleGetSeq(wp, SEQ_FIRST_ACT) : 0;
    if (sFirstActStep != 0x2000000 || (seat = portCoopExtrasStrike()) == 0 || wp->fbatInfo == NULL ||
        wp->fbatInfo->partyId < 1 || wp->fbatInfo->partyId > 6 || portStateSyncSharedBattle()) {
        return 0;
    }
    for (i = 0; i < PORT_EXTRAS_MAX; i++) {
        const PortExtra* x = portCoopExtraAt(i);
        const BattleUnit* u = (const BattleUnit*)portCoopExtraUnitPtr(i);
        if (x == NULL || u == NULL || x->seat != seat || x->worn != x->member) {
            continue; /* (a look on it has no field strike of its own) */
        }
        if (u->currentKind == UNIT_KOOPS || u->currentKind == UNIT_BOBBERY) {
            wp->fbatInfo->partyId = u->currentKind == UNIT_KOOPS ? 7 : 8;
            sStrikeConverted = 1;
            printf("[extras] P%d's %s strikes first (the field strike was theirs)\n", seat,
                   u->currentKind == UNIT_KOOPS ? "Koops" : "Bobbery");
            fflush(stdout);
        }
    }
    return 0;
}

/* the opening's attacker: that extra (the game picked the partner for a partner's strike) */
static void firstAttackPost(BattleWork* wp, BattleUnit** a, BattleUnit** b) {
    int i;
    (void)wp;
    (void)b;
    if (!sStrikeConverted || a == NULL) {
        return;
    }
    for (i = 0; i < PORT_EXTRAS_MAX; i++) {
        const PortExtra* x = portCoopExtraAt(i);
        BattleUnit* u = (BattleUnit*)portCoopExtraUnitPtr(i);
        if (x != NULL && u != NULL && x->seat == portCoopExtrasStrike()) {
            *a = u;
            return;
        }
    }
}

static void runEntry(BattleUnit* u) {
    EventEntry* evt;
    if (u == NULL || u->entryEventCode == NULL || (evt = evtEntry(u->entryEventCode, 10, 0)) == NULL) {
        return;
    }
    u->entryEventId = evt->eventId;
    evt->unitId = u->unitId;
}

/* after the opening's first step on a first strike: the entry events the game left out. It runs only the partner's
   (Mario's strike) or Mario's (the partner's): each extra's too, except the striker's, and the game's partner's when
   an extra struck in its place. An enemy's strike (9) runs nobody's, as for the partner */
static void firstActPost(BattleWork* wp) {
    BattleUnit* active;
    int i, type;
    if (sFirstActStep != 0x2000000 || wp == NULL || portCoopExtrasStanding() == 0 ||
        BattleGetSeq(wp, SEQ_FIRST_ACT) != 0x2000001 || !(wp->flags & BATTLE_FLAG_FIRST_ATTACK) ||
        wp->fbatInfo == NULL) {
        return;
    }
    type = (int)wp->fbatInfo->partyId;
    if (type < 1 || type > 8) {
        return;
    }
    active = BattleGetUnitPtr(wp, wp->activeUnitId);
    for (i = 0; i < PORT_EXTRAS_MAX; i++) {
        BattleUnit* u = (BattleUnit*)portCoopExtraUnitPtr(i);
        if (u != NULL && u != active) {
            runEntry(u);
        }
    }
    if (sStrikeConverted) {
        BattleUnit* party = (BattleUnit*)portCoopExtrasHudParty(wp, NULL);
        if (party != NULL && party != active) {
            runEntry(party);
        }
    }
}

/* ---- the enemies' HP (D4) ---- */

static void entryPost(BattleUnit** r, BattleUnitSetup* setup) {
    BattleUnit* u = r != NULL ? *r : NULL;
    const int pct = portCoopExtrasEnemyHpPercent();
    int hp, was;
    (void)setup;
    if (u == NULL || pct <= 100 || u->alliance != 1 || u->maxHp <= 1 ||
        (u->currentKind >= UNIT_UNUSED_TREE && u->currentKind < UNIT_UNUSED_TESTNPC)) {
        return;
    }
    was = u->maxHp;
    hp = (was * pct + 99) / 100;
    hp = hp > 999 ? 999 : hp;
    u->baseMaxHp = (s16)((u->baseMaxHp * pct + 99) / 100 > 999 ? 999 : (u->baseMaxHp * pct + 99) / 100);
    u->maxHp = (s16)hp;
    u->currentHp = (s16)hp;
    if (!sHpLogged) {
        sHpLogged = 1;
        printf("[extras] enemies tougher x%d%%: unit kind %d HP %d -> %d\n", pct, (int)u->currentKind, was, hp);
        fflush(stdout);
    }
}

/* ---- every battle frame, and its end ---- */

static void battleMainPost(void) {
    portCoopExtrasBattleFrame();
}

/* the extras' HP to their partners', the seats' companions (D2, D7); the table emptied */
static void paramPost(BattleWork* wp) {
    (void)wp;
    portCoopExtrasWriteBack();
}

/* tests ($TTYD_EXTRA_TARGET=3 or 4): an enemy's pick of whom to hit among Mario's side lands on that player's
   fighter whenever it is one it could hit (a guard by that player's controller, looked at without the dice) */
static void choiceSamplingPost(BattleWorkWeaponTargets* d, u32 flags, s32* unitOut, s32* partOut) {
    static int sSeat = -1;
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* attacker;
    int i;
    (void)flags;
    if (sSeat < 0) {
        const char* v = getenv("TTYD_EXTRA_TARGET");
        sSeat = v != NULL ? (int)strtol(v, NULL, 10) : 0;
    }
    if ((sSeat != 3 && sSeat != 4) || d == NULL || wp == NULL || unitOut == NULL || *unitOut < 0 ||
        (attacker = BattleGetUnitPtr(wp, d->unitId)) == NULL || attacker->alliance != 1) {
        return;
    }
    for (i = 0; i < d->numTargets; i++) {
        const int id = d->targetIndices[i];
        BattleUnit* u = BattleGetUnitPtr(wp, d->targets[id].unitIdx);
        if (u != NULL && portCoopExtraUnit(u) == sSeat && u->currentHp > 0) {
            if (*unitOut != d->targets[id].unitIdx) {
                printf("[extras] test: the enemy's target is P%d's fighter (unit %d)\n", sSeat, (int)u->unitId);
                fflush(stdout);
            }
            *unitOut = d->targets[id].unitIdx;
            if (partOut != NULL) {
                *partOut = d->targets[id].partIdx;
            }
            return;
        }
    }
}

void portCoopExtrasRegister(void) {
    portModHostAddHook(1, kSlot_BattleChoiceSamplingEnemy, (void*)choiceSamplingPost);
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
    portModHostAddHook(1, kSlot_Btl_UnitSetup, (void*)unitSetupPost);
    portModHostAddHook(0, kSlot_BattleGetPartyPtr, (void*)partyPre);
    portModHostAddHook(0, kSlot_BattleCommandCheckChangePositionEnable, (void*)changePositionPre);
    portModHostAddHook(0, kSlot_BattleChangeParty, (void*)changePartyPre);
    portModHostAddHook(1, kSlot_BattleChangeParty, (void*)changePartyPost);
    portModHostAddHook(0, kSlot_btlseqFirstAct, (void*)firstActPre);
    portModHostAddHook(1, kSlot_btlseqFirstAct, (void*)firstActPost);
    portModHostAddHook(1, kSlot_BattleGetFirstAttackUnit, (void*)firstAttackPost);
    portModHostAddHook(1, kSlot_BtlUnit_Entry, (void*)entryPost);
    portModHostAddHook(1, kSlot_battleMain, (void*)battleMainPost);
    portModHostAddHook(1, kSlot_BattleSetMarioParamToFieldBattle, (void*)paramPost);
}
