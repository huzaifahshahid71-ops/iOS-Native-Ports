/* Co-op players' own partners in battle (port/include/port/coop_partners.h, docs/PLAYERS.md "Own partners").
 *
 * The partner's slot, not a third actor: the game addresses "the partner" as its one partner unit everywhere
 * (BattleGetPartyPtr: its turn, its moves' scripts, enemies aiming at it, the partner swap, Quick Change, the HUD's
 * partner row, the battle's end). Brothers mode's Luigi stands beside Mario only because he is a second Mario-kind
 * unit, with BattleGetMarioPtr his while he acts; a second partner has no such seam, so player 2's own partner
 * takes the partner's slot instead:
 *   - Btl_UnitSetup, before it: the battle's partner kind is player 2's own partner when the battle lets partners
 *     change (not a boss's or the story's: no escape, no partner change, may be lost, no player entry) and doesn't
 *     open with a partner's first strike (Koops' shell, Bobbery's bomb: their own partner's script). Mario's own
 *     partner is remembered, and the battle's end gives it back to the field (battle_seq_end.c).
 *   - the partner fighting (whoever's, the battle menu's partner change too) wears its player's own stats: their
 *     HP and max HP in place of its rank's (BtlUnit_ReviseHpFp), its own FP in the unit in place of Mario's shared
 *     FP (BtlUnit_GetFp and the rest), kept for the player when it leaves the battle (BtlUnit_SetParamToPouch: the
 *     rank's HP in the pouch stays as it was). Mario's own partner, nobody's, is the game's as ever.
 *   - their HP and FP at the bottom of the screen with the partner's face, while it is in the battle.
 * Nothing here acts unless the switch is on (portCoopOwnPartnersOn: one screen, no versus fight). */
#include "port/coop_partners.h"
#include "port/brothers.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "port/statesync.h" /* portSecondPlayerPartnerOwner */
#include "port/stats.h"     /* portRecapRect: the battle's recap card */
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/dispdrv.h"
#include "driver/npcdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include "system.h"

#include <stdio.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static int partnerKind(const BattleUnit* unit) {
    return unit != NULL && unit->currentKind >= TYPE_PARTNER_MIN && unit->currentKind < TYPE_PARTNER_MAX;
}

/* the battle unit kind of partner member (1-7), 0 none */
static BattleUnitType kindOf(int member) {
    int k;
    for (k = TYPE_PARTNER_MIN; k < TYPE_PARTNER_MAX; k++) {
        if (BattleTransPartyId((BattleUnitType)k) == member) {
            return (BattleUnitType)k;
        }
    }
    return (BattleUnitType)0;
}

/* Btl_UnitSetup, before it: player 2's own partner in the partner's slot */
static int unitSetupPre(BOOL* r, BattleWork** wp) {
    FieldBattleInfo* info = *wp != NULL ? (*wp)->fbatInfo : NULL;
    int member;
    BattleUnitType kind;
    (void)r;
    portCoopPartnersBattleBegin();
    if (info == NULL || info->setup == NULL || !portCoopOwnPartnersOn() || portBrothersOn() || portVersusOn() ||
        (member = portCoopOwnPartnerOf(2)) == 0 || (kind = kindOf(member)) == 0 || kind == info->party) {
        return 0;
    }
    if (info->setup->battleFlags & (NPC_BATTLE_NO_ESCAPE | NPC_BATTLE_NO_PARTY_CHANGE | NPC_BATTLE_LOSS_OK |
                                    NPC_BATTLE_NO_PLAYER_ENTRY)) {
        printf("[coop] own partners: a boss's or the story's battle keeps Mario's partner\n");
        fflush(stdout);
        return 0;
    }
    if (info->partyId == 7 || info->partyId == 8) {
        printf("[coop] own partners: Mario's partner struck first, it opens the battle\n");
        fflush(stdout);
        return 0;
    }
    portCoopPartnersSetMarioPartner(info->party != 0 ? BattleTransPartyId(info->party) : 0);
    printf("[coop] own partners: player 2's partner %d fights in the partner's slot (Mario's %d sits out)\n", member,
           info->party != 0 ? (int)BattleTransPartyId(info->party) : 0);
    fflush(stdout);
    info->party = kind;
    return 0;
}

/* BtlUnit_ReviseHpFp (a partner entering, its badges worn): its player's own HP and FP */
static void revisePost(BattleUnit* unit) {
    PortCoopStats s;
    int owner, player, maxHp;
    if (!partnerKind(unit) || !portCoopOwnPartnersOn()) {
        return;
    }
    owner = portSecondPlayerPartnerOwner(unit); /* (0 player 1's: Mario's own partner, the game's) */
    player = owner >= 1 && owner <= 3 ? owner + 1 : 0;
    portCoopPartnersSetUnitPlayer((int)unit->unitId, player);
    if (player == 0 || !portCoopPartnersStats(player, &s)) {
        return;
    }
    maxHp = s.maxHp + unit->badgesEquipped.HpPlus * 5;
    unit->baseMaxHp = (s16)s.maxHp;
    unit->maxHp = (s16)(maxHp > 999 ? 999 : maxHp);
    unit->currentHp = (s16)(s.hp < unit->maxHp ? s.hp : unit->maxHp);
    unit->baseMaxFp = (s16)s.maxFp;
    unit->maxFp = (s16)s.maxFp;
    unit->currentFp = (s16)(s.fp < s.maxFp ? s.fp : s.maxFp);
}

/* BtlUnit_SetParamToPouch (the battle's end, a partner swapped out): its player's HP and FP theirs, the rank's HP in
   the pouch as it was */
static struct {
    int pending, member, hp;
} sKeep;

static int toPouchPre(BattleUnit** unit) {
    const int player = portCoopPartnersUnitOwn(*unit);
    PouchData* pouch = pouchGetPtr();
    sKeep.pending = 0;
    if (player == 0 || pouch == NULL) {
        return 0;
    }
    portCoopPartnersStore(player, (*unit)->currentHp, (*unit)->currentFp);
    sKeep.member = BattleTransPartyId((*unit)->currentKind);
    sKeep.hp = pouch->partyData[sKeep.member].currentHP;
    sKeep.pending = 1;
    return 0;
}

static void toPouchPost(BattleUnit* unit) {
    PouchData* pouch = pouchGetPtr();
    (void)unit;
    if (sKeep.pending && pouch != NULL) {
        pouch->partyData[sKeep.member].currentHP = (s16)sKeep.hp;
    }
    sKeep.pending = 0;
}

/* the FP of a partner with its player's stats: its own (the unit's), not Mario's */
static int getFpPre(s32* r, BattleUnit** unit) {
    if (!portCoopPartnersUnitOwn(*unit)) {
        return 0;
    }
    *r = (*unit)->currentFp;
    return 1;
}

static int setFpPre(BattleUnit** unit, s32* value) {
    if (!portCoopPartnersUnitOwn(*unit)) {
        return 0;
    }
    (*unit)->currentFp = (s16)(*value < 0 ? 0 : *value);
    return 1;
}

static int recoverFpPre(BattleUnit** unit, s32* value) {
    BattleUnit* u = *unit;
    int fp;
    if (!portCoopPartnersUnitOwn(u)) {
        return 0;
    }
    fp = u->currentFp + *value;
    u->currentFp = (s16)(fp > u->maxFp ? u->maxFp : fp);
    return 1;
}

static int getMaxFpPre(s32* r, BattleUnit** unit) {
    if (!portCoopPartnersUnitOwn(*unit)) {
        return 0;
    }
    *r = (*unit)->maxFp;
    return 1;
}

static int setMaxFpPre(BattleUnit** unit, s32* value) {
    if (!portCoopPartnersUnitOwn(*unit)) {
        return 0;
    }
    (*unit)->maxFp = (s16)*value;
    return 1;
}

/* battleMain: the partner fighting, standing: its player fought this battle (their Star Points at its end) */
static void battleMainPost(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* party;
    int player;
    if (wp == NULL || (party = BattleGetPartyPtr(wp)) == NULL || (player = portCoopPartnersUnitOwn(party)) == 0) {
        return;
    }
    if (party->currentHp > 0) {
        portCoopPartnersJoined(player);
    }
}

/* the partner's own HP and FP at the bottom of the screen, its face on them (as Brothers mode's Luigi's) */
static void ownHud(CameraId camId, void* param) {
    portStatusWinDispOther(camId, param);
}

static void statusWinPost(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* party;
    StatusValue v;
    float rx, ry, rw, rh;
    if (gp == NULL || !gp->inBattle || wp == NULL || portVersusOn() || portBrothersOn() ||
        (party = BattleGetPartyPtr(wp)) == NULL || portCoopPartnersUnitOwn(party) == 0) {
        return;
    }
    if (portRecapRect(&rx, &ry, &rw, &rh)) {
        return; /* (not under the battle's recap card) */
    }
    memset(&v, 0, sizeof(v));
    v.hp = party->currentHp;
    v.maxHp = party->maxHp;
    v.fp = party->currentFp;
    v.maxFp = party->maxFp;
    portStatusWinSetOther(&v, -176.0f);
    portStatusWinSetOtherHpFpOnly();
    portStatusWinSetOtherFace((s32)BattleTransPartyId(party->currentKind));
    dispEntry(CAMERA_2D, 500.0f, 0, ownHud, NULL);
}

void portCoopPartnersRegister(void) {
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
    portModHostAddHook(1, kSlot_BtlUnit_ReviseHpFp, (void*)revisePost);
    portModHostAddHook(0, kSlot_BtlUnit_SetParamToPouch, (void*)toPouchPre);
    portModHostAddHook(1, kSlot_BtlUnit_SetParamToPouch, (void*)toPouchPost);
    portModHostAddHook(0, kSlot_BtlUnit_GetFp, (void*)getFpPre);
    portModHostAddHook(0, kSlot_BtlUnit_SetFp, (void*)setFpPre);
    portModHostAddHook(0, kSlot_BtlUnit_RecoverFp, (void*)recoverFpPre);
    portModHostAddHook(0, kSlot_BtlUnit_GetMaxFp, (void*)getMaxFpPre);
    portModHostAddHook(0, kSlot_BtlUnit_SetMaxFp, (void*)setMaxFpPre);
    portModHostAddHook(1, kSlot_battleMain, (void*)battleMainPost);
    portModHostAddHook(1, kSlot_statusWinMain, (void*)statusWinPost);
}
