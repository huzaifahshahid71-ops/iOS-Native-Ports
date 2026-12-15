/* Smarter enemies (port/include/port/smart_foes.h): the shared layer every enemy's choice goes through, the move
 * picks the bosses' and the Pit's scripts name (btlevtcmd_port_SmartPick) and the held items. Plain C, every
 * build. Off, nothing here draws a random number or changes a value: the game picks as the original does. */
#include "port/smart_foes.h"
#include "port/dojo.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/toggles.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "system.h"

#include <stdio.h>
#include <stdlib.h>

/* $TTYD_FOES_LOG=1: every pick in the log (tests) */
static int logOn(void) {
    static int on = -1;
    if (on < 0) {
        const char* v = getenv("TTYD_FOES_LOG");
        on = v != NULL && v[0] != '\0' && v[0] != '0';
    }
    return on;
}

static int settingOn(void) {
    int* v = portSettingsDeclare("smart_foes", 0, 0, 1);
    return v != NULL && *v != 0;
}

int portSmartFoesOn(void) {
    if (!settingOn() || _battleWorkPointer == NULL) {
        return 0;
    }
    /* the original's rules, a practice fight, another player's side, a battle another game decides */
    if (portConsoleAccurate() || portDojoRunning() || portVersusOn() || portStateSyncSharedBattle()) {
        return 0;
    }
    return 1;
}

static const char* unitName(BattleUnit* u) {
    if (u == NULL) {
        return "?";
    }
    return u->kindParams != NULL && u->kindParams->name != NULL ? u->kindParams->name : "unit";
}

/* --- the battle as an enemy sees it --- */

static int standing(BattleUnit* u) {
    return u != NULL && u->currentHp > 0 && !(u->attributeFlags & (UNIT_ATTR_INACTIVE | UNIT_ATTR_NOT_SAMPLED_AS_TARGET)) &&
           u->currentKind != UNIT_SYSTEM;
}

static float hpShare(BattleUnit* u) {
    return u->maxHp > 0 ? (float)u->currentHp / (float)u->maxHp : 1.0f;
}

/* one hit or two from a KO: a quarter of the HP or less, or 5 or less (Mario's Danger) */
static int low(BattleUnit* u) {
    return u->currentHp <= 5 || u->currentHp * 4 <= u->maxHp;
}

/* asleep, stopped, frozen, dizzy...: it can't act, so it can't guard either */
static int helpless(BattleUnit* u) {
    return !BtlUnit_CanActStatus(u);
}

/* already carries a status an enemy's status attack would give */
static int afflicted(BattleUnit* u) {
    static const StatusEffectType kBad[] = {STATUS_SLEEP, STATUS_STOP,      STATUS_DIZZY, STATUS_POISON,
                                            STATUS_CONFUSE, STATUS_BURN,    STATUS_FREEZE, STATUS_TINY,
                                            STATUS_ATTACK_DOWN, STATUS_DEFENSE_DOWN, STATUS_SLOW};
    unsigned i;
    for (i = 0; i < sizeof(kBad) / sizeof(kBad[0]); i++) {
        if (BtlUnit_CheckStatus(u, kBad[i])) {
            return 1;
        }
    }
    return 0;
}

typedef struct {
    BattleUnit* self;
    float selfShare;
    float lowestAlly; /* the lowest HP share on its side (itself too) */
    int allies;       /* standing on its side, itself too */
    int foes;         /* standing on Mario's side */
    int foesLow;
    int foesAfflicted;
} Scene;

static void look(BattleUnit* self, Scene* s) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    s->self = self;
    s->selfShare = hpShare(self);
    s->lowestAlly = s->selfShare;
    s->allies = 0;
    s->foes = s->foesLow = s->foesAfflicted = 0;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (!standing(u)) {
            continue;
        }
        if (u->alliance == self->alliance) {
            s->allies++;
            if (hpShare(u) < s->lowestAlly) {
                s->lowestAlly = hpShare(u);
            }
        } else if (u->alliance == 0) {
            s->foes++;
            s->foesLow += low(u);
            s->foesAfflicted += afflicted(u);
        }
    }
}

/* how much more (or less) an option of this role is worth now; 1 as the game weighs it */
static float roleWeight(int role, const Scene* s) {
    BattleUnit* self = s->self;
    const int hurt = s->selfShare <= 0.5f;
    switch (role) {
        case SF_STRONG:
            return s->foesLow > 0 ? 3.0f : s->selfShare <= 0.3f ? 1.8f : 1.3f;
        case SF_HEAL:
            return s->selfShare >= 0.999f ? 0.0f : s->selfShare <= 0.35f ? 6.0f : s->selfShare <= 0.6f ? 1.5f : 0.4f;
        case SF_HEAL_ALLY:
            return s->lowestAlly >= 0.999f ? 0.0f : s->lowestAlly <= 0.4f ? 5.0f : s->lowestAlly <= 0.7f ? 1.2f : 0.3f;
        case SF_DEF_UP:
            return BtlUnit_CheckStatus(self, STATUS_DEFENSE_UP) ? 0.1f : hurt ? 2.5f : 1.0f;
        case SF_DODGY:
            return BtlUnit_CheckStatus(self, STATUS_DODGY) ? 0.1f : hurt ? 2.5f : 1.0f;
        case SF_HIDE:
            return BtlUnit_CheckStatus(self, STATUS_INVISIBLE) ? 0.1f : hurt ? 2.5f : 1.0f;
        case SF_POWER_UP:
            return (BtlUnit_CheckStatus(self, STATUS_HUGE) || BtlUnit_CheckStatus(self, STATUS_ATTACK_UP)) ? 0.1f
                   : s->foesLow > 0                                                                    ? 0.5f
                                                                                                       : 1.3f;
        case SF_CHARGE:
            return BtlUnit_CheckStatus(self, STATUS_CHARGE) ? 0.1f : s->foesLow > 0 ? 0.3f : 1.2f;
        case SF_ALL:
            return s->foes >= 2 ? (s->foesLow >= 2 ? 2.5f : 1.5f) : 0.5f;
        case SF_STATUS: {
            float w = s->foes > 0 && s->foesAfflicted >= s->foes ? 0.3f : s->foesAfflicted == 0 ? 1.4f : 1.0f;
            return s->foesLow > 0 ? w * 0.6f : w;
        }
        case SF_SUMMON:
            return s->allies <= 1 ? 2.5f : s->allies >= 4 ? 0.3f : 1.0f;
        case SF_WEAK:
            return s->foesLow > 0 ? 0.8f : 0.5f;
        case SF_DRAIN:
            return s->lowestAlly >= 0.999f ? 0.6f : s->lowestAlly <= 0.5f ? 2.5f : 1.0f;
        case SF_PAYBACK:
            return BtlUnit_CheckStatus(self, STATUS_PAYBACK) ? 0.1f : hurt ? 1.8f : 1.0f;
        default:
            return 1.0f;
    }
}

static const char* const kRoleNames[] = {"plain",  "strong", "heal",   "heal an ally", "Defense up", "Dodgy",
                                         "hide",   "power",  "charge", "hit both",     "status",     "summon",
                                         "filler", "drain",  "Payback", "?"};

/* the last btlevtcmd_DrawLots: its script, count and weights (for an SF_LOTS pick right after it) */
static void* sLotsEvent;
static s32 sLotsCount, sLotsWeights[8];

void portSmartFoesDrawn(void* event, s32 pick, s32 count, const s32* weights) {
    s32 i;
    sLotsEvent = event;
    sLotsCount = count > 8 ? 0 : count;
    for (i = 0; i < sLotsCount; i++) {
        sLotsWeights[i] = weights[i];
    }
    if (logOn() && _battleWorkPointer != NULL) {
        BattleUnit* u = BattleGetUnitPtr(_battleWorkPointer, ((EventEntry*)event)->unitId);
        if (u != NULL && u->alliance == 1) {
            printf("[foes] %s draws %d of %d\n", unitName(u), (int)pick, (int)count);
            fflush(stdout);
        }
    }
}

/* the role an enemy's last pick had, for its target (a heal for the most hurt of its side) */
static int sRoleUnit = -1, sRoleTurn = -1, sRole;

/**
 * Script (PC port, smart_foes.h): after an enemy script's own move pick in args[0], re-draws it for Smarter enemies.
 * args: the pick (read and written), the roles (SF_ROLES*), the form (SF_INDEX or SF_ROLL), the count, then each
 * option's weight as the script gave it. Off, it leaves the pick alone and draws nothing.
 */
USER_FUNC(btlevtcmd_port_SmartPick) {
    EvtWord* args = event->args;
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* self;
    Scene scene;
    s32 weights[8], fresh[8];
    u32 roles;
    s32 form, count, value, pick, i, total, freshTotal, at, changed;

    (void)isFirstCall;
    if (wp == NULL) {
        return EVT_RETURN_DONE;
    }
    self = BattleGetUnitPtr(wp, BattleTransID(event, BTL_UNIT_SELF));
    if (!portSmartFoesOn() || self == NULL || self->alliance != 1) {
        if (logOn() && self != NULL) {
            printf("[foes] %s: the game's pick %d\n", unitName(self), (int)evtGetValue(event, args[0]));
            fflush(stdout);
        }
        portRuleTrace("smart_foes", 0, "an enemy's move as the game picks it");
        return EVT_RETURN_DONE;
    }
    roles = (u32)evtGetValue(event, args[1]);
    form = evtGetValue(event, args[2]);
    if (form == SF_LOTS) {
        if (sLotsEvent != (void*)event) {
            return EVT_RETURN_DONE; /* (no draw of its own just before: nothing to weigh) */
        }
        count = sLotsCount;
    } else {
        count = evtGetValue(event, args[3]);
    }
    if (count < 2 || count > 8) {
        return EVT_RETURN_DONE;
    }
    value = evtGetValue(event, args[0]);
    total = 0;
    for (i = 0; i < count; i++) {
        weights[i] = form == SF_LOTS ? sLotsWeights[i] : evtGetValue(event, args[4 + i]);
        if (weights[i] < 0) {
            weights[i] = 0;
        }
        total += weights[i];
    }
    /* the game's pick as an option's number */
    pick = value;
    if (form == SF_ROLL) {
        at = 0;
        pick = count - 1;
        for (i = 0; i < count; i++) {
            at += weights[i];
            if (value < at) {
                pick = i;
                break;
            }
        }
    }
    if (total <= 0 || pick < 0 || pick >= count) {
        return EVT_RETURN_DONE;
    }
    look(self, &scene);
    freshTotal = 0;
    changed = 0;
    for (i = 0; i < count; i++) {
        const int role = (int)((roles >> (4 * i)) & 0xF);
        const float m = roleWeight(role, &scene);
        fresh[i] = weights[i];
        if (weights[i] > 0 && m != 1.0f) { /* (a 0 stays 0: a move the script has locked) */
            fresh[i] = (s32)(weights[i] * m * 10.0f + 0.5f);
            if (m > 0.0f && fresh[i] < 1) {
                fresh[i] = 1;
            }
            changed = 1;
        } else {
            fresh[i] = weights[i] * 10;
        }
        freshTotal += fresh[i];
    }
    if (!changed || freshTotal <= 0) {
        if (logOn()) {
            printf("[foes] %s: the game's pick %d (nothing to weigh)\n", unitName(self), (int)pick);
            fflush(stdout);
        }
        return EVT_RETURN_DONE;
    }
    /* a new draw from the reweighed options: still a draw, so a fight never runs the same twice */
    at = irand(freshTotal);
    for (i = 0; i < count; i++) {
        if (at < fresh[i]) {
            break;
        }
        at -= fresh[i];
    }
    if (i >= count) {
        i = count - 1;
    }
    sRoleUnit = self->unitId;
    sRoleTurn = wp->turnCount;
    sRole = (int)((roles >> (4 * i)) & 0xF);
    if (form == SF_ROLL) {
        s32 start = 0, k;
        for (k = 0; k < i; k++) {
            start += weights[k];
        }
        evtSetValue(event, args[0], start);
    } else {
        evtSetValue(event, args[0], i);
    }
    portRuleTrace("smart_foes", 1, "an enemy's move reweighed for the moment");
    if (logOn()) {
        printf("[foes] %s: smart pick %d (%s), the game's was %d (%s); HP %d/%d\n", unitName(self), (int)i,
               kRoleNames[sRole], (int)pick, kRoleNames[(roles >> (4 * pick)) & 0xF], self->currentHp, self->maxHp);
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* --- targets --- */

/* the weapon's base damage (its damage function's first number: the plain one's, and the bosses' own functions
 * start from it too), 0 when it does none; before Defense, guards and the difficulty */
static int weaponDamage(BattleWeapon* w) {
    if (w == NULL || w->hpDamageFn == NULL) {
        return 0;
    }
    return (int)w->hpDamageWork[0];
}

/* how good a target the unit on Mario's side is for this attack */
static float targetScore(BattleUnit* u, int damage) {
    float s = 100.0f + 80.0f * (1.0f - hpShare(u));
    if (damage > 0 && damage >= u->currentHp) {
        s += u->currentKind == UNIT_MARIO ? 180.0f : 120.0f; /* a KO; Mario's ends the fight */
    } else if (low(u)) {
        s += 40.0f;
    }
    if (helpless(u)) {
        s += 40.0f; /* it can't guard */
    }
    if (BtlUnit_CheckStatus(u, STATUS_INVISIBLE)) {
        s *= 0.3f;
    }
    if (BtlUnit_CheckStatus(u, STATUS_DODGY)) {
        s *= 0.6f;
    }
    if (BtlUnit_CheckStatus(u, STATUS_PAYBACK)) {
        s *= 0.6f;
    }
    if (BtlUnit_CheckStatus(u, STATUS_DEFENSE_UP)) {
        s *= 0.85f;
    }
    return s;
}

void portSmartFoesTarget(struct BattleWorkWeaponTargets* d, s32* unitOut, s32* partOut) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit *self, *picked, *best = NULL;
    float bestScore = 0.0f, pickedScore;
    s32 bestPart = 0;
    int i;

    if (wp == NULL || d == NULL || *unitOut < 0) {
        return;
    }
    self = BattleGetUnitPtr(wp, d->unitId);
    picked = BattleGetUnitPtr(wp, *unitOut);
    if (self == NULL || picked == NULL || self->alliance != 1) {
        return;
    }
    if (!portSmartFoesOn()) {
        if (logOn() && picked->alliance == 0) {
            printf("[foes] %s targets %s (the game's)\n", unitName(self), unitName(picked));
            fflush(stdout);
        }
        return;
    }
    if (d->numTargets < 2) {
        return;
    }
    /* a heal on its own side: the most hurt one */
    if (picked->alliance == self->alliance) {
        if (sRoleUnit != self->unitId || sRoleTurn != wp->turnCount || (sRole != SF_HEAL_ALLY && sRole != SF_HEAL)) {
            return;
        }
        for (i = 0; i < d->numTargets; i++) {
            BattleWorkTarget* t = &d->targets[d->targetIndices[i]];
            BattleUnit* u = BattleGetUnitPtr(wp, t->unitIdx);
            if (standing(u) && u->alliance == self->alliance && (best == NULL || hpShare(u) < bestScore)) {
                best = u;
                bestScore = hpShare(u);
                bestPart = t->partIdx;
            }
        }
        if (best != NULL && best != picked && bestScore < 0.999f) {
            *unitOut = best->unitId;
            *partOut = bestPart;
            if (logOn()) {
                printf("[foes] %s heals %s (the most hurt), not %s\n", unitName(self), unitName(best), unitName(picked));
                fflush(stdout);
            }
        }
        return;
    }
    if (picked->alliance != 0) {
        return;
    }
    pickedScore = standing(picked) ? targetScore(picked, weaponDamage(d->weapon)) : 0.0f;
    for (i = 0; i < d->numTargets; i++) {
        BattleWorkTarget* t = &d->targets[d->targetIndices[i]];
        BattleUnit* u = BattleGetUnitPtr(wp, t->unitIdx);
        float s;
        if (!standing(u) || u->alliance != 0) {
            continue;
        }
        s = targetScore(u, weaponDamage(d->weapon));
        if (best == NULL || s > bestScore) {
            best = u;
            bestScore = s;
            bestPart = t->partIdx;
        }
    }
    /* (only a clearly weaker one: two alike, the game's pick stands) */
    if (best == NULL || best == picked || bestScore < pickedScore * 1.15f) {
        if (logOn()) {
            printf("[foes] %s targets %s (as the game picked: none clearly weaker)\n", unitName(self), unitName(picked));
            fflush(stdout);
        }
        return;
    }
    /* one time in four the game's pick stands */
    if (irand(4) == 0) {
        if (logOn()) {
            printf("[foes] %s targets %s (the game's, kept)\n", unitName(self), unitName(picked));
            fflush(stdout);
        }
        return;
    }
    *unitOut = best->unitId;
    *partOut = bestPart;
    portRuleTrace("smart_foes", 1, "an enemy's attack goes for the weaker side");
    if (logOn()) {
        printf("[foes] %s targets %s (weaker: HP %d/%d), not %s (HP %d/%d)\n", unitName(self), unitName(best),
               best->currentHp, best->maxHp, unitName(picked), picked->currentHp, picked->maxHp);
        fflush(stdout);
    }
}

/* --- held items --- */

void* portSmartFoesItem(struct BattleUnit* self, void* gameAnswer, void* itemScript) {
    BattleWork* wp = _battleWorkPointer;
    ItemData* item;
    BattleWeapon* weapon;
    int i;

    if (self == NULL || self->alliance != 1 || self->heldItem <= 0 || wp == NULL) {
        return gameAnswer;
    }
    item = &itemDataTable[self->heldItem];
    weapon = item->battle_params;
    if (weapon == NULL || itemScript == NULL) {
        return gameAnswer;
    }
    /* a healing item: kept until one of its side is down to half */
    if (gameAnswer != NULL && item->hp_restored > 0 && !item->fp_restored) {
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            BattleUnit* u = BattleGetUnitPtr(wp, i);
            if (standing(u) && u->alliance == self->alliance && u->currentHp * 2 <= u->maxHp) {
                return gameAnswer;
            }
        }
        if (logOn()) {
            printf("[foes] %s keeps its item for later (no one below half HP)\n", unitName(self));
            fflush(stdout);
        }
        return NULL;
    }
    /* an attack item: at once when it could KO */
    if (gameAnswer == NULL && weaponDamage(weapon) > 0 && !(self->tokenFlags & TOKEN_FLAG_CONFUSED_ACTION)) {
        const int damage = weaponDamage(weapon);
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            BattleUnit* u = BattleGetUnitPtr(wp, i);
            if (standing(u) && u->alliance == 0 && damage >= u->currentHp) {
                if (logOn()) {
                    printf("[foes] %s uses its item now: it could KO %s\n", unitName(self), unitName(u));
                    fflush(stdout);
                }
                return itemScript;
            }
        }
    }
    return gameAnswer;
}
