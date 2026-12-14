/* Players 3 and 4's own fighters in battle: the battle's table and its rules (port/include/port/coop_extras.h,
 * docs/PLAYERS.md "Players 3 and 4 in battle"). The game hooks that use it are port/src/aurora/coop_extras_aurora.c;
 * the battle code's few calls (the menus, the battle's end, the star powers) come here too.
 *
 * The table is the battle's alone: decided before any unit exists (Btl_UnitSetup, before it), filled as the extras
 * enter, followed through their partner changes, written back and emptied at the battle's end. It is valid only for
 * the BattleWork it was made for, so a battle that ends another way (a game over) leaves nothing behind. Its state is
 * in the save-state section (a state taken mid-battle carries it; the units are the game's). */
#include "port/coop_extras.h"
#include "port/brothers.h"
#include "port/coop_partners.h"
#include "port/dungeon_master.h"
#include "port/members.h"
#include "port/player_menu.h" /* portCoopLookOf */
#include "port/players.h"
#include "port/spm.h" /* PORT_LOOK_PIXL */
#include "port/pm64.h"
#include "port/raid.h"
#include "port/run_rules.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/superluigi.h" /* PORT_LOOK_LUIGI: a seat's Luigi's partner */
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_database_common.h"
#include "battle/battle_unit.h"
#include "driver/npcdrv.h"
#include "eff/eff_recovery.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "unit/party/unit_party_nokotarou.h"
#include "version.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern BattleWeapon partyWeapon_VivianShadowGuard;  /* Vivian's Veil */
extern BattleWeapon partyWeapon_NokotarouKouraGuard; /* Koops' Shell Shield */

#define EXTRA_HP_PERCENT 35 /* each standing extra: every enemy's max HP +35 % */

static struct {
    BattleWork* wp; /* the battle the table is for (NULL: none) */
    int count;      /* rows used (a row whose unit never came has seat 0) */
    PortExtra row[PORT_EXTRAS_MAX];
    int startMember[PORT_EXTRAS_MAX]; /* the partner each row stood as when the battle began */
    int strike;                       /* the seat whose field strike began the battle (3, 4), 0 none */
    int hpPercent;                    /* the enemies' max HP, x100 */
    int actingSeat;                   /* (the log: whose turn was said last) */
} sX;

static int valid(void) {
    return sX.wp != NULL && _battleWorkPointer == sX.wp;
}

static int partnerKind(const BattleUnit* u) {
    return u != NULL && u->alliance == 0 && u->currentKind >= TYPE_PARTNER_MIN && u->currentKind < TYPE_PARTNER_MAX;
}

static int engineOf(const BattleUnit* u) {
    return partnerKind(u) ? (int)BattleTransPartyId(u->currentKind) : 0;
}

static BattleUnit* rowUnit(int i) {
    BattleUnit* u;
    if (!valid() || i < 0 || i >= sX.count || sX.row[i].seat == 0 || sX.row[i].unitId < 0 ||
        sX.row[i].unitId >= BATTLE_UNIT_MAX) {
        return NULL;
    }
    u = BattleGetUnitPtr(sX.wp, sX.row[i].unitId);
    return partnerKind(u) ? u : NULL;
}

/* the game's own partner: the partner-kind unit of Mario's side that BattleGetPartyPtr finds unhooked */
static BattleUnit* mainPartner(BattleWork* wp) {
    int i;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (partnerKind(u) && !(u->flags & UNIT_FLAG_NOT_ACTIVE_PARTNER)) {
            return u;
        }
    }
    return NULL;
}

static const char* nameOf(int worn, int member) {
    const char* n = portMemberName(worn > 0 ? worn : member);
    return n != NULL ? n : "a partner";
}

/* ---- the setting ---- */

int portCoopExtrasOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("four_fighters", 1, 0, 1); /* (also declared with its row: coop_more.cpp) */
    }
    return sOn != NULL && *sOn != 0 && !portVersusOn();
}

/* ---- which battles (D1) ---- */

/* scripted fights whose scripts name the party (or teach it): no extras, whatever their flags say. The boss sweep
   (the test pass's p34u_boss_sweep) adds what it finds */
static const BattleUnitType kDeny[] = {
    UNIT_LORD_CRUMP_PROLOGUE,      UNIT_PROLOGUE_GOOMBELLA,         UNIT_TUTORIAL_GOOMBELLA,
    UNIT_TUTORIAL_FRANKLY_B2,      UNIT_TUTORIAL_FRANKLY_B3,        UNIT_TUTORIAL_FRANKLY_B4,
    UNIT_DOOPLISS_CHAPTER4_FIGHT1, UNIT_DOOPLISS_CHAPTER4_INVINCIBLE, UNIT_DOOPLISS_CHAPTER4_FIGHT2,
    UNIT_GOOMBELLA_CHAPTER4,       UNIT_KOOPS_CHAPTER4,             UNIT_YOSHI_CHAPTER4,
    UNIT_FLURRIE_CHAPTER4,         UNIT_DOOPLISS_CHAPTER8,          UNIT_DOOPLISS_CHAPTER8_MARIO,
    UNIT_SHADOW_QUEEN_PEACH,       UNIT_SHADOW_QUEEN_INVINCIBLE,    UNIT_SHADOW_QUEEN_DEMON,
    UNIT_SHADOW_QUEEN_LEFT_RIGHT_HAND, UNIT_SHADOW_QUEEN_DEAD_HANDS,
};

/* the battle lets extras in (else why not, for the log) */
static const char* battleRefusal(const FieldBattleInfo* info) {
    const NpcBattleInfo* setup;
    int i, k;
    if (info == NULL || (setup = info->setup) == NULL) {
        return "no battle setup";
    }
    if (setup->battleFlags & (NPC_BATTLE_NO_PARTY_CHANGE | NPC_BATTLE_NO_PLAYER_ENTRY | NPC_BATTLE_LOSS_OK)) {
        return "a story battle keeps the party as it is";
    }
    if (setup->groupSetup != NULL && setup->groupSetup->enemyData != NULL) {
        for (i = 0; i < setup->groupSetup->numEnemies; i++) {
            const BattleUnitKind* kind = setup->groupSetup->enemyData[i].unitKindParams;
            for (k = 0; kind != NULL && k < (int)(sizeof(kDeny) / sizeof(kDeny[0])); k++) {
                if (kind->unitType == kDeny[k]) {
                    return "a scripted boss or a lesson";
                }
            }
        }
    }
    return NULL;
}

int portCoopExtrasPlan(const void* fbatInfo, int member[PORT_EXTRAS_MAX], int worn[PORT_EXTRAS_MAX]) {
    const FieldBattleInfo* info = (const FieldBattleInfo*)fbatInfo;
    const int shared = portStateSyncSharedBattle();
    const char* why;
    int k, bits = 0, mainEngine;
    for (k = 0; k < PORT_EXTRAS_MAX; k++) {
        member[k] = worn[k] = 0;
    }
    if (!portCoopExtrasOn() || info == NULL) {
        return 0;
    }
    if ((why = battleRefusal(info)) != NULL) {
        printf("[extras] none in this battle: %s\n", why);
        fflush(stdout);
        return 0;
    }
    mainEngine = info->party != 0 ? (int)BattleTransPartyId((BattleUnitType)PM64_BTL_KIND_OF((int)info->party)) : 0;
    for (k = 0; k < PORT_EXTRAS_MAX; k++) {
        const int seat = k + 3, player = k + 2;
        int m, w, hp = 0, maxHp = 0;
        if (shared ? portStateSyncBattlePlaceOf(player) < 0 : !portCoopPlayerHere(player)) {
            continue; /* (nobody plays the seat) */
        }
        if (portDmPlaysEnemies(player)) {
            continue; /* (the dungeon master plays the enemies) */
        }
        if (seat == 3 && portBrothersOn()) {
            printf("[extras] P3 plays Mario's partner (Brothers mode): no fighter of their own\n");
            fflush(stdout);
            continue;
        }
        m = portCoopExtraSeatMember(seat);
        if (m < 1 || m > 7) {
            continue;
        }
        if (!partyChkJoin((PartyId)m) || !portMemberAvailable(m) || !portRunRulesPartnerMayFight(m)) {
            printf("[extras] P%d's partner %d can't fight (not joined, lent or benched): P%d sits out\n", seat, m,
                   seat);
            fflush(stdout);
            continue;
        }
        if (m == mainEngine || (k > 0 && member[0] == m)) {
            printf("[extras] P%d's partner %d is out already: P%d sits out\n", seat, m, seat);
            fflush(stdout);
            continue;
        }
        w = portMemberWorn(m);
        if (w <= 0) {
            w = m;
        }
        {
            /* (the seat's own look on its companion: a Paper Mario 64 partner, a Pixl or one of Luigi's partners picked
               on the card, which
               the party's own record for that engine doesn't carry: the fighter is that member, as it walked) */
            const int look = portCoopLookOf(seat - 1);
            const int lm = look > PORT_LOOK_LUIGI ? portMemberOfLuigi(look - PORT_LOOK_LUIGI)
                           : look > PORT_LOOK_PIXL ? portMemberOfPixl(look - PORT_LOOK_PIXL)
                           : look > 0              ? portMemberOfPm64(look)
                                                   : 0;
            if (lm > 0 && portMemberEngine(lm) == m && portMemberAvailable(lm) && portMemberUnitSetup(lm) != NULL) {
                w = lm;
            }
        }
        portMemberHp(w, &hp, &maxHp);
        if (hp <= 0) {
            printf("[extras] P%d's %s is down: P%d sits out\n", seat, nameOf(w, m), seat);
            fflush(stdout);
            continue;
        }
        member[k] = m;
        worn[k] = w;
        bits |= 1 << k;
    }
    return bits;
}

/* this battle had an extra enter (kept past the table's end at the write-back, till the battle is over) */
static int sStood;

int portCoopExtrasBegin(void* wpv) {
    BattleWork* wp = (BattleWork*)wpv;
    int member[PORT_EXTRAS_MAX], worn[PORT_EXTRAS_MAX];
    int bits, k;
    memset(&sX, 0, sizeof(sX));
    sStood = 0;
    sX.hpPercent = 100;
    if (wp == NULL) {
        return 0;
    }
    sX.wp = wp;
    bits = portStateSyncBattleExtras(member, worn);
    if (bits >= 0) {
        /* an online battle: player 1's game's word (its Go), the same in every game, player 1's too; it says who
           could stand, and the battle's own rules (the setting, its flags, the scripted bosses) apply here alike */
        const char* why = !portCoopExtrasOn() ? "the setting is off" : battleRefusal(wp->fbatInfo);
        bits &= (1 << PORT_EXTRAS_MAX) - 1;
        if (portBrothersOn()) {
            bits &= ~1; /* (Brothers mode: player 3 plays Mario's partner, every game alike: four allies at most) */
        }
        for (k = 0; k < PORT_EXTRAS_MAX; k++) {
            if ((bits & (1 << k)) && (member[k] < 1 || member[k] > 7 || (k > 0 && member[0] == member[k]))) {
                bits &= ~(1 << k);
            }
        }
        if (bits != 0 && why != NULL) {
            printf("[extras] none in this battle: %s\n", why);
            bits = 0;
        }
        printf("[extras] the shared battle's word: extras %d\n", bits);
        fflush(stdout);
    } else {
        bits = portCoopExtrasPlan(wp->fbatInfo, member, worn);
    }
    for (k = 0; k < PORT_EXTRAS_MAX; k++) {
        if (bits & (1 << k)) {
            PortExtra* r = &sX.row[sX.count];
            r->seat = k + 3;
            r->unitId = -1;
            r->member = member[k];
            r->worn = worn[k] > 0 ? worn[k] : member[k];
            sX.startMember[sX.count] = member[k];
            sX.count++;
        }
    }
#ifdef TTYD_BACKEND_AURORA
    if (sX.count > 0 && !portRaidActive()) {
#else
    if (sX.count > 0) { /* (raids are Aurora-only) */
#endif
        sX.hpPercent = 100 + EXTRA_HP_PERCENT * sX.count;
    }
    sX.actingSeat = 0;
    return sX.count > 0;
}

void portCoopExtrasSetUnit(int i, int unitId) {
    if (!valid() || i < 0 || i >= sX.count) {
        return;
    }
    sX.row[i].unitId = unitId;
    if (unitId >= 0) {
        sStood = 1;
    }
    if (unitId < 0) {
        printf("[extras] P%d's unit could not enter: P%d sits out\n", sX.row[i].seat, sX.row[i].seat);
        fflush(stdout);
        sX.row[i].seat = 0;
    }
}

void portCoopExtrasSetStrike(int seat) {
    sX.strike = valid() ? seat : 0;
}

int portCoopExtrasStrike(void) {
    return valid() ? sX.strike : 0;
}

void portCoopExtrasChanged(int i, int unitId, int member, int worn) {
    if (!valid() || i < 0 || i >= sX.count || sX.row[i].seat == 0) {
        return;
    }
    printf("[extras] P%d changes partner: %s (unit %d) for %s (unit %d)\n", sX.row[i].seat,
           nameOf(sX.row[i].worn, sX.row[i].member), sX.row[i].unitId, nameOf(worn, member), unitId);
    fflush(stdout);
    sX.row[i].unitId = unitId;
    sX.row[i].member = member;
    sX.row[i].worn = worn > 0 ? worn : member;
}

int portCoopExtrasRow(const void* unit) {
    const BattleUnit* u = (const BattleUnit*)unit;
    int i;
    if (u == NULL || !valid()) {
        return -1;
    }
    for (i = 0; i < sX.count; i++) {
        if (sX.row[i].seat != 0 && sX.row[i].unitId == u->unitId && rowUnit(i) == u) {
            return i;
        }
    }
    return -1;
}

int portCoopExtrasStartMember(int i) {
    return valid() && i >= 0 && i < sX.count ? sX.startMember[i] : 0;
}

void portCoopExtrasClear(void) {
    memset(&sX, 0, sizeof(sX));
    sX.hpPercent = 100;
}

int portCoopExtrasEnemyHpPercent(void) {
    return valid() && sX.count > 0 ? sX.hpPercent : 100;
}

/* ---- queries ---- */

int portCoopExtrasStanding(void) {
    int i, n = 0;
    if (!valid()) {
        return 0;
    }
    for (i = 0; i < sX.count; i++) {
        n += sX.row[i].seat != 0;
    }
    return n;
}

int portCoopExtrasStoodThisBattle(void) {
    if (gp == NULL || !gp->inBattle) {
        sStood = 0;
        return 0;
    }
    return sStood || portCoopExtrasStanding() > 0;
}

const PortExtra* portCoopExtraAt(int i) {
    return valid() && i >= 0 && i < sX.count && sX.row[i].seat != 0 ? &sX.row[i] : NULL;
}

void* portCoopExtraUnitPtr(int i) {
    return rowUnit(i);
}

int portCoopExtraUnit(const void* unit) {
    const int i = portCoopExtrasRow(unit);
    return i >= 0 ? sX.row[i].seat : 0;
}

void* portCoopExtraActing(void) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (sX.count == 0 || !valid() || wp->activeUnitId < 0) {
        return NULL;
    }
    for (i = 0; i < sX.count; i++) {
        if (sX.row[i].seat != 0 && sX.row[i].unitId == wp->activeUnitId) {
            /* its act in the player phase, the battle's turns running (not its end, nor the first strike's act:
               the battle's end still names it the active unit when its move won). 0x5000008 too: an act again
               (Quick Change's free one after Change Partner) keeps it the active unit there, where its next
               command menu is made, and the menu's move list asked the game's partner instead (a crash: none) */
            if (BattleGetSeq(wp, SEQ_UNKNOWN) == 2 && BattleGetSeq(wp, SEQ_PHASE) == BATTLE_PHASE_PLAYER &&
                (BattleGetSeq(wp, SEQ_MOVE) == 0x5000009 ||
                 (BattleGetSeq(wp, SEQ_MOVE) == 0x5000008 && rowUnit(i) != NULL && rowUnit(i)->movesRemaining > 0))) {
                return rowUnit(i);
            }
            return NULL;
        }
    }
    return NULL;
}

int portCoopExtraSeatHas(int seat) {
    int i;
    if (!valid()) {
        return 0;
    }
    for (i = 0; i < sX.count; i++) {
        if (sX.row[i].seat == seat && rowUnit(i) != NULL) {
            return 1;
        }
    }
    return 0;
}

void* portCoopExtrasHudParty(void* wpv, void* party) {
    BattleWork* wp = (BattleWork*)(wpv != NULL ? wpv : (void*)_battleWorkPointer);
    if (party != NULL && portCoopExtraUnit(party) == 0) {
        return party; /* (the game's own answer: not an extra's) */
    }
    return mainPartner(wp);
}

int portCoopExtrasEngineTaken(int engine) {
    BattleUnit* acting;
    int i;
    if (engine <= 0 || !valid() || sX.count == 0) {
        return 0;
    }
    acting = (BattleUnit*)portCoopExtraActing();
    for (i = 0; i < sX.count; i++) {
        BattleUnit* u = rowUnit(i);
        if (u != NULL && u != acting && engineOf(u) == engine) {
            return 1; /* (another extra stands as it) */
        }
    }
    if (acting != NULL) {
        const BattleUnit* party = mainPartner(sX.wp);
        if (party != NULL && engineOf(party) == engine) {
            return 1; /* (Mario's partner is out as it) */
        }
    }
    return 0;
}

/* a move that guards or hides Mario: its targets are on its own side, never itself, Mario or his side's others */
static int guardsMario(const BattleWeapon* w) {
    return !(w->targetClassFlags & TARGET_CLASS_ONLY_SELF) && (w->targetPropertyFlags & TARGET_PROP_START_OWN_SIDE) &&
           (w->targetClassFlags & (TARGET_CLASS_ONLY_MARIO | TARGET_CLASS_NO_OPPOSING_ALLIANCE));
}

int portCoopExtrasWeaponAllowed(const void* unit, const void* weapon) {
    const BattleWeapon* w = (const BattleWeapon*)weapon;
    int engine;
    if (w == NULL || portCoopExtraUnit(unit) == 0) {
        return 1;
    }
    /* Vivian's Veil and Koops' Shell Shield: their scripts and the battle's end (the veil's release) take the one
       who used it for the game's partner. Their copies (a Legend move, a Paper Mario 64 partner's in that slot:
       Bow's Outta Sight) are the same move on those two engines: one that guards or hides Mario */
    if (w == &partyWeapon_VivianShadowGuard || w == &partyWeapon_NokotarouKouraGuard ||
        (w->attackEvtScript != NULL && (w->attackEvtScript == partyWeapon_VivianShadowGuard.attackEvtScript ||
                                        w->attackEvtScript == partyWeapon_NokotarouKouraGuard.attackEvtScript))) {
        return 0;
    }
    engine = engineOf((const BattleUnit*)unit);
    return !((engine == PARTNER_VIVIAN || engine == PARTNER_KOOPS) && guardsMario(w));
}

void portCoopExtrasEach(void (*fn)(void* unit, void* ctx), void* ctx) {
    int i;
    for (i = 0; fn != NULL && i < sX.count; i++) {
        BattleUnit* u = rowUnit(i);
        if (u != NULL) {
            fn(u, ctx);
        }
    }
}

/* ---- the battle's end (battle_seq_end.c) ---- */

static void endStatuses(void* unit, void* ctx) {
    BattleUnit* u = (BattleUnit*)unit;
    s32 i;
    (void)ctx;
    if (BtlUnit_CheckStatusFlag(u, STATUS_FLAG_FLIPPED)) {
        /* (Koops on his back: up again, as the partner) */
        u->flippedTurns = 0;
        BtlUnit_OffStatusFlag(u, STATUS_FLAG_FLIPPED);
        BtlUnit_GetPartsPtr(u, BtlUnit_GetBodyPartsId(u))->poseTable = pose_table_nokotarou_stay;
    }
    for (i = 0; i < STATUS_FRIGHT; i++) {
        BtlUnit_SetStatus(u, (StatusEffectType)i, 0, 0);
    }
}

void portCoopExtrasEndStatuses(void) {
    portCoopExtrasEach(endStatuses, NULL);
}

static void levelUp(void* unit, void* ctx) {
    BattleUnit* u = (BattleUnit*)unit;
    (void)ctx;
    BtlUnit_SetParamFromPouch(u); /* (the new maximums; the pouch was healed: portLevelUpHealParty) */
    u->currentHp = u->maxHp;
    printf("[extras] level up: P%d's unit full (HP %d/%d)\n", portCoopExtraUnit(u), u->currentHp, u->maxHp);
    fflush(stdout);
}

void portCoopExtrasLevelUp(void) {
    portCoopExtrasEach(levelUp, NULL);
}

static void victoryEvent(void* unit, void* ctx) {
    BattleUnit* u = (BattleUnit*)unit;
    void* code = BtlUnit_GetData(u, 0x40);
    EventEntry* e;
    (void)ctx;
    if (code != NULL && (e = evtEntry(code, 10, 0)) != NULL) {
        e->unitId = u->unitId;
        u->attackEventId = e->eventId;
    }
}

void portCoopExtrasVictoryEvents(void) {
    portCoopExtrasEach(victoryEvent, NULL);
}

static void levelUpEffect(void* unit, void* ctx) {
    BattleUnit* u = (BattleUnit*)unit;
    (void)ctx;
    effRecoveryEntry(4, 0, u->position.x, 40.0f + u->position.y, u->position.z);
}

void portCoopExtrasLevelUpEffects(void) {
    portCoopExtrasEach(levelUpEffect, NULL);
}

static void victoryPose(void* unit, void* ctx) {
    BattleUnit* u = (BattleUnit*)unit;
    (void)ctx;
    if ((s32)u->currentKind != UNIT_KOOPS || u->flippedTurns < 1) {
        BtlUnit_SetBodyAnimType(u, 0x2A);
    }
}

void portCoopExtrasVictoryPose(void) {
    portCoopExtrasEach(victoryPose, NULL);
}

/* ---- the star powers (sac_genki.c, sac_muki.c) ---- */

int portEvtCoopExtraNext(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    int i = (int)evtGetValue(event, args[0]);
    (void)isFirstCall;
    for (; i >= 0 && i < sX.count; i++) {
        BattleUnit* u = rowUnit(i);
        if (u != NULL && u->currentHp > 0 && !BtlUnit_CheckStatus(u, STATUS_INSTANT_KILL)) {
            evtSetValue(event, args[0], i + 1);
            evtSetValue(event, args[1], u->unitId);
            return EVT_RETURN_DONE;
        }
    }
    evtSetValue(event, args[0], PORT_EXTRAS_MAX);
    evtSetValue(event, args[1], -1);
    return EVT_RETURN_DONE;
}

static void commandBlocksOff(void* unit, void* ctx) {
#if VERSION >= VERSION_US
    BattleUnit* u = (BattleUnit*)unit;
    u->usCommandDisabled[0] = 0;
    u->usCommandDisabled[1] = 0;
#else
    (void)unit;
#endif
    (void)ctx;
}

void portCoopExtrasCommandBlocksOff(void) {
    portCoopExtrasEach(commandBlocksOff, NULL);
}

/* ---- each battle frame (coop_extras_aurora.c's battleMain) ---- */

void portCoopExtrasBattleFrame(void) {
    BattleUnit* acting;
    int i, seat = 0;
    if (!valid() || sX.count == 0) {
        return;
    }
    for (i = 0; i < sX.count; i++) {
        BattleUnit* u;
        int player;
        if (sX.row[i].seat == 0 || sX.row[i].unitId < 0) {
            continue;
        }
        if ((u = rowUnit(i)) == NULL) {
            /* (a script took the unit away: the seat is out of this battle, back in the crowd) */
            printf("[extras] P%d's unit %d is gone: out of the battle\n", sX.row[i].seat, sX.row[i].unitId);
            fflush(stdout);
            sX.row[i].seat = 0;
            continue;
        }
        if (u->currentHp > 0 && (player = portCoopPartnersUnitOwn(u)) != 0) {
            portCoopPartnersJoined(player); /* (Own partners: their player fought, their Star Points) */
        }
    }
    acting = (BattleUnit*)portCoopExtraActing();
    if (acting != NULL) {
        seat = portCoopExtraUnit(acting);
    }
    if (seat != sX.actingSeat) {
        sX.actingSeat = seat;
        if (seat != 0) {
            printf("[extras] P%d's turn: %s acts (unit %d, HP %d/%d)\n", seat,
                   nameOf(sX.row[portCoopExtrasRow(acting)].worn, sX.row[portCoopExtrasRow(acting)].member),
                   acting->unitId, acting->currentHp, acting->maxHp);
            fflush(stdout);
        }
    }
}

/* ---- the battle's end: the extras' HP to their partners, the seats' companions (coop_extras_aurora.c) ---- */

void portCoopExtrasWriteBack(void) {
    int i;
    if (!valid()) {
        portCoopExtrasClear();
        return;
    }
    for (i = 0; i < sX.count; i++) {
        BattleUnit* u = rowUnit(i);
        const int seat = sX.row[i].seat;
        if (u == NULL) {
            continue;
        }
        /* (its HP and statuses to that partner's own, as a partner swapped out's; Own partners' hooks put a
           player's own there instead) */
        BtlUnit_SetParamToPouch(u);
        printf("[extras] after the battle: P%d's %s HP %d/%d to the pouch\n", seat,
               nameOf(sX.row[i].worn, sX.row[i].member), u->currentHp, u->maxHp);
        fflush(stdout);
        if (sX.row[i].member != sX.startMember[i] && sX.row[i].member >= 1 && sX.row[i].member <= 7) {
            printf("[extras] P%d's companion is now partner %d (they fought with it last)\n", seat,
                   sX.row[i].member);
            fflush(stdout);
            portCoopCompanionAfterBattle(seat, sX.row[i].member);
        }
    }
    portCoopExtrasClear();
}
