/* The computer's side in a versus battle (port/include/port/versus.h,
 * docs/VERSUS.md): Luigi and his partners played by the computer, at a skill
 * of easy, normal or hard.
 *
 * Its commands go through the game's own command menu: it looks at what the
 * menu would offer (Mario's jumps and hammers with the badges' moves, the
 * partner's moves, the items), weighs each by the damage it would do to the
 * other side (the weapon's own power less the target's defence, a win or a
 * knock-out worth more) against its FP, heals when HP run low, swaps in
 * another partner when its own is down, and Defends when nothing else will
 * do; then puts its pick in the menu's place (the list, its cursor, the
 * targets) and lets the menu's last step make the attack, as an A press on
 * the target would. Its guards and Superguards and its own action commands
 * come up by chance, more often the harder it is.
 *
 * The random numbers are its own, from the same start each fight, so every
 * game of an online session (and a replay) plays the computer out the same. */
#include "port/versus.h"
#include "port/spm.h" /* portSpmPixlMoves */
#include "port/members.h" /* portMemberMoves: a PM64 partner's own moves */
#include "port/pm64_spirits.h" /* $TTYD_AUTO_PICK's spirit:N */
#include "port/brothers.h"
#include "port/coop_extras.h" /* $TTYD_AUTO_EXTRA_CHANGE */
#include "port/duo.h"
#include "port/bros_attacks.h"
#include "port/statesync.h" /* a shared battle: the partner played in another game */
#include "battle/battle.h"
#include "battle/battle_ac_help.h"
#include "battle/battle_actrecord.h"
#include "battle/battle_break_slot.h"
#include "battle/battle_damage.h"
#include "battle/battle_detect.h"
#include "battle/battle_mario.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_unit.h"
#include "battle/sac/sac_common.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "mario/mario_pouch.h"

#include <demo/DEMOPad.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern BattleWeapon marioDefaultWeapon_Jump;  /* battle_mario.c */
extern BattleWeapon marioWeapon_KururinJump;
extern BattleWeapon marioWeapon_JyabaraJump;
extern BattleWeapon marioDefaultWeapon_Hammer;
extern BattleWeapon marioWeapon_KaitenHammer;
extern BattleWeapon marioWeapon_UltraHammer;
extern BattleWeapon partyWeapon_ChristineMonosiri; /* unit_party_christine.c: Tattle */
extern s32 _jump_badge_table[8];  /* battle_seq_command.c */
extern s32 _hammer_badge_table[9];
void BattleCommandDisplay_ActMenuEnd(BattleWork* wp); /* battle_seq_command.c */
void BattleCommandDisplay_WeaponSelectMenuEnd(BattleWork* wp);
void BattleCommandDisplay_OperationMenuEnd(BattleWork* wp);
void BattleCommandDisplay_MultiItemMenuEnd(BattleWork* wp);
void BattleCommandDisplay_ChangePartySelectMenuEnd(BattleWork* wp);
void BattleCommandDisplay_TargetSelectMenuEnd(BattleWork* wp);
void BattleCommandDisplay_ProtectPartnerSelectMenuEnd(BattleWork* wp);

/* by skill: easy, normal, hard */
static const int kAcPct[3] = {45, 75, 95};    /* its action commands done right */
static const int kGuardPct[3] = {20, 55, 80}; /* a guard */
static const int kSuperPct[3] = {0, 6, 20};   /* of those, a Superguard */
static const int kRandomPct[3] = {35, 12, 0}; /* a move picked at random among the usable ones */
static const int kThinkFrames[3] = {55, 40, 28};
static const int kHealBelow[3] = {25, 40, 45}; /* % of max HP */
static const int kSpecialPct[3] = {40, 85, 100}; /* the Star Powers looked at, this turn */
static const int kChargePct[3] = {30, 70, 100};  /* Charge looked at, this turn */
/* frames of its turn with the menu not where it chooses (state 2) before it
 * gives up and Defends: its turn can never wait forever */
#define STUCK_FRAMES 300

static int sSkill = PORT_VERSUS_NORMAL;
static unsigned sRng = 1;
static int sThink;
static int sStuck;
static int sAcGood;
static int sSac = -1; /* the Star Power it picked this turn (superActionTable's; -1 none) */
static int sAnyFoe; /* portVersusCpuCommandAuto (tests): any unit of the other side is a target, not only Mario's kind */
static int sNoItems; /* portVersusCpuCommandAuto without items: attacks only (the bag left as it is) */
/* portVersusCpuAutoHeal (tests, the hands' $TTYD_HANDS_HEAL): someone of Mario's side at or under this percent of
 * their HP is healed first: a healing item on whoever is lowest, or Sweet Treat / Sweet Feast (0: as ever) */
static int sHealFirst;
static int sBoost = 1; /* portVersusCpuAutoBoost (tests): what each hit on an enemy is multiplied by, at least 1 each */
/* tests (sAnyFoe): the partner's last command had nothing that hurts (every move countered: Bristles' spikes
 * against Goombella's Headbonk); with Mario's none either, Mario changes partner (usefulPartner) */
static int sPartnerUseless;
/* tests (sAnyFoe): behind a barrier its summons hold (BARRIER_HIT_ALL), the partner's last command had nothing that
 * hits every foe; the partners tried for it this battle (bits by party id: hitAllPartner) */
static int sPartnerNoHitAll;
static unsigned sHitAllTried;
/* tests (sAnyFoe): the partners usefulPartner has had out this battle (bits by party id), and whether every one
 * joined has been tried with nothing that hurts (portVersusCpuAutoPartnersSpent: a planned Run Away soon) */
static unsigned sUsefulTried;
static int sUsefulSpent;
/* portVersusCpuCommandAuto (tests): what its hits really did. A boss's barrier while its summons are up (Grodus
 * and the Grodus X), an invulnerable phase, a body that only the hands' fall opens up: no table says so, but the
 * HP that didn't move after a hit does. A target hit for nothing twice running is worth next to nothing until a
 * hit lands again, so the computer turns to what keeps it safe. */
#define AUTO_MEMORY 16
static struct {
    BattleUnit* unit;
    int misses;
    int rest; /* commands since it was set aside */
} sMemory[AUTO_MEMORY];
static BattleUnit* sLastTarget;
static int sLastTargetHp;
/* tests (sAnyFoe): the best option's score at the last choice, and how many commands running nothing Mario's side
 * had hurt any foe (every option 1 or less: items and other partners weighed too). A team only explosions or a
 * Star Power hurt (two Bald Clefts, Defence 2, against a Jump and a Headbonk of 1 each): portVersusCpuAutoHarmless */
static int sLastBest, sHarmless;

static int autoMisses(const BattleUnit* u) {
    int i;
    for (i = 0; i < AUTO_MEMORY; i++) {
        if (sMemory[i].unit == u) {
            return sMemory[i].misses;
        }
    }
    return 0;
}

static void autoRemember(BattleUnit* u, int missed) {
    int i, free = -1;
    for (i = 0; i < AUTO_MEMORY; i++) {
        if (sMemory[i].unit == u) {
            sMemory[i].misses = missed ? sMemory[i].misses + 1 : 0;
            sMemory[i].rest = 0;
            return;
        }
        if (sMemory[i].unit == NULL && free < 0) {
            free = i;
        }
    }
    if (free >= 0 && missed) {
        sMemory[free].unit = u;
        sMemory[free].misses = 1;
    }
}
static int sBingoWait = -1; /* frames to the next BINGO! reel it stops (bingo) */
static int sFireDrive; /* its pick this turn is Fire Drive (the stick held left: portVersusCpuSacPad) */
static int sSacCur, sSacRound, sSacWait, sSacGood; /* Showstopper's buttons as it plays them */

static unsigned next(void) {
    sRng ^= sRng << 13;
    sRng ^= sRng >> 17;
    sRng ^= sRng << 5;
    return sRng;
}

static int chance(int pct) {
    return (int)(next() % 100u) < pct;
}

void portVersusCpuReset(int skill) {
    sSkill = skill < PORT_VERSUS_EASY ? PORT_VERSUS_EASY : skill > PORT_VERSUS_HARD ? PORT_VERSUS_HARD : skill;
    sRng = 0x2545F491u;
    sThink = 0;
    sStuck = 0;
    sAcGood = 0;
    sSac = -1;
    sFireDrive = 0;
    sBingoWait = -1;
    sPartnerUseless = 0;
}

void portVersusCpuCommandBegins(void) {
    sThink = 0;
    sStuck = 0;
    sSac = -1;
    sFireDrive = 0;
}

static int playerKind(const BattleUnit* u) {
    return u->currentKind == UNIT_MARIO || (u->currentKind >= TYPE_PARTNER_MIN && u->currentKind < TYPE_PARTNER_MAX);
}

/* --- what the menu would offer --- */

typedef struct Option {
    int type;                 /* the menu's: 0 jumps, 1 hammers, 2 items, 4 Star Powers, 6 the partner's moves; 5 Tactics */
    BattleCommandWeapon w;    /* the list's row (type 0, 1, 2, 4, 6) */
    int special;              /* type 4: which Star Power (superActionTable's) */
    int operation;            /* Tactics: 0 change partner, 1 Charge, 5 Appeal, 6 Defend */
    int partyKind;            /* Tactics' change partner: to whom */
    int target;               /* the target (its place in the sampled targets), single-target moves */
    int score;
    int duo;                  /* tests ($TTYD_AUTO_DUO): a duo move's row (duo_pc.c), picked whenever usable */
    int hurts;                /* tests (sAnyFoe): some target of the other side takes damage from it */
    int unaffordable;         /* its FP (or SP) not there now, nothing else against it (judge) */
} Option;

#define MAX_OPTIONS 64 /* every jump, hammer, Star Power and item Mario can have (51) */

static Option sOptions[MAX_OPTIONS];
static int sCount;
/* tests ($TTYD_HANDS: portVersusCpuPlanAuto): the choice kept, not entered */
static int sPlanOnly, sPlanned;
static Option sPlanPick;
static BattleCommand sScratch;           /* the partner's move list is made here */
static BattleWorkWeaponTargets sTargets;

/* tests (sAnyFoe): a foe behind a barrier no ordinary hit gets through (defence 99: Paper Mario 64's Bowser and his
 * Star Rod, which only a Star Power special breaks, pm64_bosses_aurora.c). The auto battler looked at the Star
 * Powers only in a lesson about them, so his barrier never broke and the fight ran to the turn cap.
 * 0: none; BARRIER_STAR_POWER: broken by a Star Power's hit; BARRIER_HIT_ALL: by a hit on every foe at once. */
enum { BARRIER_STAR_POWER = 1, BARRIER_HIT_ALL = 2 };
static int foeBehindBarrier(BattleWork* wp) {
    int i;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        const BattleUnitPart* p;
        if (u == NULL || u->alliance != 1 || u->currentHp <= 0) {
            continue;
        }
        for (p = u->parts; p != NULL; p = p->nextPart) {
            if (p->defense != NULL && p->defense->defenses[0] >= 99) {
                return BARRIER_STAR_POWER;
            }
            /* (immune to every element on its main part: Sir Grodus's barrier while four Grodus X stand,
             * defence_attr_muteki; he checks it only on his own turn and calls two more each time, so killing
             * one or two a turn never got him out: Boss Rush 2.0's phase 3, fast, ran 200 turns. A hit on them
             * all does, as a player would: an item or move that hits every foe (judge). Not a Star Power: the
             * auto battler doesn't play their commands, so Earth Tremor did 0 every time (acd11d's
             * lab_boss_rush2_play, 11 Earth Tremors, no hit, to the 4800 s timeout)) */
            if ((p->attributes & PART_ATTR_MAIN) && p->defenseAttr != NULL &&
                p->defenseAttr->defenseAttrs[0] == 2 && p->defenseAttr->defenseAttrs[1] == 2 &&
                p->defenseAttr->defenseAttrs[2] == 2 && p->defenseAttr->defenseAttrs[3] == 2 &&
                p->defenseAttr->defenseAttrs[4] == 2) {
                return BARRIER_HIT_ALL;
            }
        }
    }
    return 0;
}

/* tests: the unit whose options are being listed (listOptions, listItems), for ruleBans */
static const BattleUnit* sListing;

/* tests (sAnyFoe): a Glitz Pit match's condition (fbatInfo->ruleType, battle_actrecord.c) the option would break:
 * "don't jump" and the like. Unheeded, the hands jumped through 41's "no jumps" match (Lakitu and Spinies), the
 * crowd's condition lost and the story never went on (exit 5) */
static int ruleBans(int type) {
    const BattleWork* wp = _battleWorkPointer;
    const int mario = sListing != NULL && sListing->currentKind == UNIT_MARIO;
    if (!sAnyFoe || wp == NULL || wp->fbatInfo == NULL || sListing == NULL || sListing->alliance != 0) {
        return 0;
    }
    switch (wp->fbatInfo->ruleType) {
        case ACT_RECORD_COND_JUMP_LESS: return mario && type == 0;
        case ACT_RECORD_COND_HAMMER_LESS: return mario && type == 1;
        case ACT_RECORD_COND_USE_SPECIAL_MOVES_LESS: return mario && type == 4;
        case ACT_RECORD_COND_MARIO_ONLY_JUMP_OR_DEFEND: return mario && type != 0;
        case ACT_RECORD_COND_MARIO_ONLY_HAMMER_OR_DEFEND: return mario && type != 1;
        case ACT_RECORD_COND_MARIO_USE_FEWER_ITEMS: return mario && type == 2;
        case ACT_RECORD_COND_PARTNERS_USE_FEWER_ITEMS: return !mario && type == 2;
        case ACT_RECORD_COND_PARTY_USE_FEWER_ITEMS: return type == 2;
        default: return 0;
    }
}

static void addWeapon(int type, BattleWeapon* weapon, int itemId, int index) {
    Option* o;
    if (weapon == NULL || sCount >= MAX_OPTIONS || ruleBans(type)) {
        return;
    }
    o = &sOptions[sCount++];
    memset(o, 0, sizeof(*o));
    o->type = type;
    o->w.weapon = weapon;
    o->w.enabled = 1;
    o->w.itemId = itemId;
    o->w.index = index;
    o->w.icon = itemId != 0 ? itemDataTable[itemId].icon_id : weapon->icon;
    o->w.name = msgSearch(weapon->name != NULL ? weapon->name : itemDataTable[weapon->itemId].name); /* (as the menu's row) */
}

/* the bag's battle items (the menu's Items list) */
static void listItems(BattleUnit* unit) {
    PouchData* pouch = pouchGetPtr(); /* (the acting side's: versus_aurora.c swaps them) */
    int i;
    sListing = unit;
    if (unit->flippedTurns) {
        return;
    }
    for (i = 0; i < 20; i++) {
        const int id = pouch->heldItems[i];
        if (id != 0 && (itemDataTable[id].usable_locations & 2) && itemDataTable[id].battle_params != NULL) {
            addWeapon(2, itemDataTable[id].battle_params, id, i);
        }
    }
}

/* (tests) $TTYD_VERSUS_CPU_SAC=N: Star Power N whenever it can; in an auto battle too (TTYD_AUTO_BATTLE), and with
   $TTYD_VERSUS_CPU_SAC_LUIGI=1 there on Brothers mode's Luigi's turns only (-1: none forced now) */
static int sacForced(void) {
    const char* force = getenv("TTYD_VERSUS_CPU_SAC");
    if (force == NULL) {
        return -1;
    }
    if (sAnyFoe && getenv("TTYD_VERSUS_CPU_SAC_LUIGI") != NULL && !portBrothersLuigiActs()) {
        return -1;
    }
    return atoi(force);
}

static void listOptions(BattleWork* wp, BattleUnit* unit) {
    PouchData* pouch = pouchGetPtr(); /* (the acting side's: versus_aurora.c swaps them) */
    int i;
    sCount = 0;
    sListing = unit;
    if (sAnyFoe && unit->currentKind == UNIT_MARIO && wp->lectureUnitId != -1 &&
        (wp->flags & (BATTLE_FLAG_LECTURE_JUMP | BATTLE_FLAG_LECTURE_HAMMER))) {
        /* (tests: a lesson's Jump or Hammer step: only the lesson's own move, as its menu offers it
         * (battle_seq_command.c's weapon list); anything else is refused with an error message) */
        BattleUnit* teacher = BattleGetUnitPtr(wp, wp->lectureUnitId);
#if VERSION <= VERSION_DEMO_JP
        const int jump = 0x43, hammer = 0x44;
#else
        const int jump = 0x44, hammer = 0x45;
#endif
        if (teacher != NULL && (wp->flags & BATTLE_FLAG_LECTURE_JUMP)) {
            addWeapon(0, (BattleWeapon*)BtlUnit_GetData(teacher, jump), 0, -1);
        }
        if (teacher != NULL && (wp->flags & BATTLE_FLAG_LECTURE_HAMMER)) {
            addWeapon(1, (BattleWeapon*)BtlUnit_GetData(teacher, hammer), 0, -1);
        }
        return;
    }
    if (unit->currentKind == UNIT_MARIO) {
        if (!unit->badgesEquipped.Hammerman) {
            if (pouch->jumpLevel >= 1) {
                addWeapon(0, &marioDefaultWeapon_Jump, 0, -1);
            }
            if (pouch->jumpLevel >= 2) {
                addWeapon(0, &marioWeapon_KururinJump, 0, -1);
            }
            if (pouch->jumpLevel >= 3) {
                addWeapon(0, &marioWeapon_JyabaraJump, 0, -1);
            }
            for (i = 0; i < 8; i++) {
                if (pouchEquipCheckBadge(_jump_badge_table[i]) > 0) {
                    addWeapon(0, itemDataTable[_jump_badge_table[i]].battle_params, _jump_badge_table[i], i);
                }
            }
        }
        if (!unit->badgesEquipped.Jumpman) {
            if (pouch->hammerLevel >= 1) {
                addWeapon(1, &marioDefaultWeapon_Hammer, 0, -1);
            }
            if (pouch->hammerLevel >= 2) {
                addWeapon(1, &marioWeapon_KaitenHammer, 0, -1);
            }
            if (pouch->hammerLevel >= 3) {
                addWeapon(1, &marioWeapon_UltraHammer, 0, -1);
            }
            for (i = 0; i < 9; i++) {
                if (pouchEquipCheckBadge(_hammer_badge_table[i]) > 0) {
                    addWeapon(1, itemDataTable[_hammer_badge_table[i]].battle_params, _hammer_badge_table[i], i);
                }
            }
        }
        if (sAnyFoe && getenv("TTYD_AUTO_DUO") != NULL) {
            /* (tests: the duo moves (and Brothers mode's Bros. moves) the Jump and Hammer lists have, usable
             * ones only, as the menu lists them (duo_pc.c); judge picks one whenever it can. $TTYD_AUTO_DUO a
             * move's key (flutter_drop): that one only) */
            const char* key = getenv("TTYD_AUTO_DUO");
            const int any = strcmp(key, "1") == 0;
            int t, n;
            for (t = 0; t < 2; t++) {
                n = 0;
                memset(&sScratch, 0, sizeof(sScratch));
                portDuoAddWeapons(&sScratch, t, &n);
                portDuoCheckWeapons(&sScratch, n);
                for (i = 0; i < n; i++) {
                    const char* name = sScratch.weapon[i].weapon->name;
                    if (!any && (name == NULL || strncmp(name, "pc_duo_name_", 12) != 0 || strcmp(name + 12, key) != 0)) {
                        continue;
                    }
                    if (sScratch.weapon[i].disableReason != PORT_DUO_REASON && sCount < MAX_OPTIONS) {
                        addWeapon(t, sScratch.weapon[i].weapon, 0, -1);
                        sOptions[sCount - 1].duo = 1;
                    }
                }
            }
        }
        if (sAnyFoe && getenv("TTYD_AUTO_BROS") != NULL) {
            /* (tests: Brothers mode's Bros. Attacks, the Bros. list's usable ones (bros_attacks_pc.c); judge picks
             * one whenever it can. $TTYD_AUTO_BROS a move's key (leapfrog, catapult): that one only) */
            const char* key = getenv("TTYD_AUTO_BROS");
            const int any = strcmp(key, "1") == 0;
            int n = 0;
            memset(&sScratch, 0, sizeof(sScratch));
            portBrosAttacksAddWeapons(&sScratch, PORT_BROS_ACT_TYPE, &n);
            portBrosAttacksCheckWeapons(&sScratch, PORT_BROS_ACT_TYPE, n);
            for (i = 0; i < n; i++) {
                const char* name = sScratch.weapon[i].weapon->name;
                if (!any && (name == NULL || strncmp(name, "pc_bros_name_", 13) != 0 || strcmp(name + 13, key) != 0)) {
                    continue;
                }
                if (sScratch.weapon[i].disableReason != PORT_BROS_REASON && sCount < MAX_OPTIONS) {
                    addWeapon(PORT_BROS_ACT_TYPE, sScratch.weapon[i].weapon, 0, -1);
                    sOptions[sCount - 1].duo = 1;
                }
            }
        }
        /* the Star Powers (the menu's Special list), some turns: the harder, the more often */
        if (sAnyFoe ? (wp->flags & BATTLE_FLAG_LECTURE_SPECIAL) != 0 || foeBehindBarrier(wp) == BARRIER_STAR_POWER ||
                          sHealFirst > 0 ||
                          sacForced() >= 0
                    : (sacForced() >= 0 || chance(kSpecialPct[sSkill]))) {
            /* (tests: the Star Powers only in a lesson about them, where nothing else is allowed, or to break a
               barrier: foeBehindBarrier) */
            for (i = 0; i < 8; i++) {
                if ((pouch->starPowersObtained & (1 << i)) && superActionTable[i] != NULL && sCount < MAX_OPTIONS) {
                    addWeapon(4, superActionTable[i], 0, -1);
                    sOptions[sCount - 1].special = i;
                }
            }
            if (sAnyFoe && foeBehindBarrier(wp) == BARRIER_STAR_POWER && portPm64StarBeamLearned() &&
                sCount < MAX_OPTIONS) {
                /* (tests: with the Star Beam here only its Peach Beam breaks Paper Mario's Bowser's Star Rod
                   barrier, port/pm64_spirits.h: the beam, as a player would) */
                addWeapon(4, (BattleWeapon*)portPm64BeamWeapon(portPm64PeachBeamNow() ? PM64_BEAM_PEACH : PM64_BEAM_STAR),
                          0, -1);
                sOptions[sCount - 1].special = -1;
            }
        }
    } else if (!unit->flippedTurns) {
        void (*make)(BattleCommand*, s32*) = (void (*)(BattleCommand*, s32*))BtlUnit_GetData(unit, 1);
        s32 n = 0;
        const s32 host = (unit->currentKind >= TYPE_PARTNER_MIN && unit->currentKind < TYPE_PARTNER_MAX)
                             ? BattleTransPartyId(unit->currentKind)
                             : 0;
        const s32 m = host > 0 ? portMemberOfUnit(host, unit->kindParams) : 0; /* (the unit's own: members.h) */
        BattleWeapon* own[8];
        const int nOwn = m > 7 ? portMemberMoves(m, portMemberRank(m), own, NULL, 8) : 0;
        if (nOwn > 0) {
            /* a PM64 partner (or another member) in the host's place: its own moves, as the menu lists them
               (battle_seq_command.c), never the host's TTYD moves (Mini-Egg's script on Parakarry crashed in
               btlevtcmd_SetPartsWork) */
            for (i = 0; i < nOwn; i++) {
                addWeapon(6, own[i], 0, -1);
            }
        } else if (make != NULL) {
            memset(&sScratch, 0, sizeof(sScratch));
            make(&sScratch, &n);
            /* a Super Paper Mario Pixl wearing the place: its moves, as the menu has them, never the partner's own
               (Bomb Squad under Thudley ran Bobbery's script and the battle stuck: port/include/port/spm.h) */
            portSpmPixlMoves(&sScratch, 0, &n, unit->currentKind);
            for (i = 0; i < n && i < 21; i++) {
                addWeapon(6, sScratch.weapon[i].weapon, 0, -1);
            }
        }
    }
    if (!sNoItems) {
        listItems(unit);
    }
    (void)wp;
}

/* the targets the move would have, as the menu samples them */
static int sample(BattleWork* wp, BattleUnit* unit, BattleWeapon* weapon) {
    BattleSamplingEnemy(&sTargets, weapon, wp->activeUnitId, BtlUnit_GetEnemyBelong(unit), weapon->targetClassFlags,
                        weapon->targetPropertyFlags, (s32)wp->alliances[unit->alliance].attackDirection);
    return sTargets.numTargets;
}

static BattleUnit* targetUnit(BattleWork* wp, int i, BattleUnitPart** part) {
    const BattleWorkTarget* t = &sTargets.targets[sTargets.targetIndices[i]];
    BattleUnit* u = BattleGetUnitPtr(wp, t->unitIdx);
    *part = u != NULL ? BtlUnit_GetPartsPtr(u, t->partIdx) : NULL;
    return u;
}

/* the target's counter would hurt the unit for that hit (spikes, fire, ice, a shock): battle_damage.c's own
 * check (BattleCheckCounter, on a scratch record) */
static int countered(BattleUnit* unit, BattleWeapon* weapon, BattleUnit* target, BattleUnitPart* part) {
    CounterWork cw;
    u32 flags = DAMAGE_FLAG_LAST_HIT;
    if (unit == NULL || weapon == NULL || target == NULL || part == NULL) {
        return 0;
    }
    BattleInitCounterPreCheckWork(&cw);
    BattleCheckCounter(&cw, unit, target, part, weapon, &flags);
    return !cw.noHazard;
}

/* the damage the move would do to the target, its action command done right */
static int damage(BattleWork* wp, BattleUnit* unit, BattleWeapon* weapon, BattleUnit* target, BattleUnitPart* part,
                  int type) {
    const s32 keptResult = wp->actionCommands.result;
    int power, def = 0;
    if (weapon->hpDamageFn == NULL || part == NULL) {
        return 0;
    }
    wp->actionCommands.result |= 2; /* (the jumps' and hammers' power reads the command's result) */
    power = weapon->hpDamageFn(unit, weapon, target, part);
    wp->actionCommands.result = keptResult;
    if (part->defense != NULL && weapon->element < 5) {
        def = part->defense->defenses[weapon->element];
    }
    if (weapon->special & SPECIAL_PIERCES_DEFENSE) {
        /* (as battle_damage.c: a piercing hit takes no defence off, 99 too. Weighed with it, the POW Block hei_05's script
         * picks up for them did nothing to the Bristles (defence 4), so the hands jumped on their spikes and ran:
         * storyhands_08's Game Over) */
        def = 0;
    }
    if (def >= 99) {
        return 0;
    }
    if (sAnyFoe && ((part->attributes & (PART_ATTR_NO_HP_LOSS | PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS)) ||
                    (target->attributeFlags & UNIT_ATTR_HP_LOCKED) ||
                    (part->defenseAttr != NULL && weapon->element < 5 &&
                     part->defenseAttr->defenseAttrs[weapon->element] >= 2 &&
                     /* (attr 4 is hurt only by hits that pierce it: Yoshi's Gulp, whose events pass
                      * DAMAGE_FLAG_PIERCE_IMMUNE; the Iron Clefts) */
                     !(part->defenseAttr->defenseAttrs[weapon->element] == 4 && weapon->name != NULL &&
                       strcmp(weapon->name, "btl_wn_pys_lv1") == 0)))) {
        return 0; /* (tests: nothing takes its HP now: immune to the element (2), healed by it (3), a barrier) */
    }
    if (sAnyFoe && countered(unit, weapon, target, part)) {
        /* (tests: a hit the target counters does nothing (battle_damage.c's BattlePreCheckDamage): a jump
         * on a Spiky Goomba, a hammer on a Lava Bubble; the fight never ended picking it every turn) */
        return 0;
    }
    power -= def;
    if (power < 0) {
        power = 0;
    }
    if (sAnyFoe && sBoost > 1 && target->alliance == 1) {
        power = (power > 0 ? power : 1) * sBoost; /* (tests' god mode: every hit lands, multiplied) */
    }
    return type == 0 ? power * 2 : power; /* (most jumps land twice) */
}

/* tests: a unit a boss calls in, again and again (worth, below) */
static int summonedAdd(int kind) {
    switch (kind) {
        case UNIT_MINI_YUX:
        case UNIT_MINI_Z_YUX:
        case UNIT_MINI_X_YUX:
        case UNIT_X_FIST:
        case UNIT_X_PUNCH:
        case UNIT_GRODUS_X:
        case UNIT_SMORG_MIASMA_TENTACLE_A:
        case UNIT_SMORG_MIASMA_TENTACLE_B:
        case UNIT_SMORG_MIASMA_TENTACLE_C:
        case UNIT_SMORG_MIASMA_CLAW:
        case UNIT_SHADOW_QUEEN_LEFT_RIGHT_HAND:
        case UNIT_SHADOW_QUEEN_DEAD_HANDS:
            return 1;
        default:
            return 0;
    }
}

/* tests: a foe standing that is no one's summons (the boss, or another foe beside them) and can be hurt now: not
 * shielded by them (the Yux while a Mini-Yux stands: its part immune; Grodus behind the barrier four X hold: every
 * element blocked). A shielded boss leaves its summons their full worth: they are what opens it (a hit on them all,
 * a Multibounce or a Fire Flower, clears the Mini-Yux; at a quarter, Mario jumped one at a time for ever) */
static int bossUp(void) {
    const BattleWork* wp = _battleWorkPointer;
    int i;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        const BattleUnitPart* p;
        if (u == NULL || u->alliance != 1 || u->currentHp <= 0 || summonedAdd(u->currentKind)) {
            continue;
        }
        for (p = u->parts; p != NULL; p = p->nextPart) {
            if (!(p->attributes & PART_ATTR_MAIN)) {
                continue;
            }
            if ((p->attributes & PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS) ||
                (p->defenseAttr != NULL && p->defenseAttr->defenseAttrs[0] >= 2 &&
                 p->defenseAttr->defenseAttrs[1] >= 2 && p->defenseAttr->defenseAttrs[2] >= 2 &&
                 p->defenseAttr->defenseAttrs[3] >= 2 && p->defenseAttr->defenseAttrs[4] >= 2)) {
                break; /* (shielded) */
            }
            return 1;
        }
    }
    return 0;
}

/* what hitting the target is worth: the damage, more on the leader (whose
 * fall wins) and on a knock-out */
static int worth(const BattleUnit* target, int dmg) {
    int v;
    if (target->currentHp <= 0 || dmg <= 0) {
        return 0;
    }
    v = (dmg < target->currentHp ? dmg : target->currentHp) * 10;
    if (target->currentKind == UNIT_MARIO) {
        v = v * 13 / 10;
        if (dmg >= target->currentHp) {
            v += 400; /* the win */
        }
    } else if (dmg >= target->currentHp) {
        v += sAnyFoe ? 10 : 60; /* (tests: little for a knock-out, or a boss's endless summons (Grodus X) outrank the boss) */
    }
    if (sAnyFoe && summonedAdd(target->currentKind) && bossUp()) {
        /* (tests: a boss's summons are worth a quarter while the boss stands: they come back (Grodus calls two
         * more Grodus X before every player phase, the Yux its Mini-Yux, Magnus its X-Fists, Smorg its tentacles),
         * so they are hit only when the boss can't be (Grodus behind the barrier four X hold: one is killed to drop
         * it, then the boss), and a hit on them all counts only with two or more up. At 3 HP against Grodus's 1 +
         * one defence per X left, an X's 40 outranked his 30 for every actor after the first: pm64run_90_grodus ran
         * to the 60-turn cap with him at 14 of 50; storyhands_30's X-Naut and Yux fight never ended on Mini-Yux) */
        v /= 4;
    }
    return v;
}

static int ownSide(const BattleUnit* unit, const BattleUnit* other) {
    return other->alliance == unit->alliance;
}

/* HP missing, up to a heal's worth */
static int missing(const BattleUnit* u, int most) {
    const int m = u != NULL && u->currentHp > 0 ? u->maxHp - u->currentHp : 0;
    return m < most ? m : most;
}

/* --- statuses --- */

/* the move's chance (%) of the status, as battle_damage.c's _getSickStatusRate */
static int statusRate(const BattleWeapon* w, int type) {
    switch (type) {
        case STATUS_SLEEP: return w->sleepChance;
        case STATUS_STOP: return w->stopChance;
        case STATUS_DIZZY: return w->dizzyChance;
        case STATUS_POISON: return w->poisonChance;
        case STATUS_CONFUSE: return w->confuseChance;
        case STATUS_ELECTRIC: return w->electricChance;
        case STATUS_DODGY: return w->dodgyChance;
        case STATUS_BURN: return w->burnChance;
        case STATUS_FREEZE: return w->freezeChance;
        case STATUS_TINY: return w->sizeChangeStrength <= 0 ? w->sizeChangeChance : 0;
        case STATUS_ATTACK_UP: return w->atkChangeStrength > 0 ? w->atkChangeChance : 0;
        case STATUS_ATTACK_DOWN: return w->atkChangeStrength <= 0 ? w->atkChangeChance : 0;
        case STATUS_DEFENSE_UP: return w->defChangeStrength > 0 ? w->defChangeChance : 0;
        case STATUS_DEFENSE_DOWN: return w->defChangeStrength <= 0 ? w->defChangeChance : 0;
        case STATUS_INVISIBLE: return w->invisibleChance;
        case STATUS_FAST: return w->fastChance;
        case STATUS_SLOW: return w->slowChance;
        case STATUS_HP_REGEN: return w->hpRegenTime > 0 ? 100 : 0;
        case STATUS_PAYBACK: return w->paybackTime != 0 ? 100 : 0;
        case STATUS_HOLD_FAST: return w->holdFastTime > 0 ? 100 : 0;
        case STATUS_INSTANT_KILL: return (u8)w->ohkoChance;
        case STATUS_GALE_FORCE: return w->galeForceChance;
        default: return 0;
    }
}

/* the unit's own rate against it (%), as battle_damage.c's _getRegistStatus */
static int statusRegist(const BattleUnit* u, int type) {
    const BattleVulnerableStatus* v = u->vulnStatus;
    if (v == NULL) {
        return 100;
    }
    switch (type) {
        case STATUS_SLEEP: return v->sleepRate;
        case STATUS_STOP: return v->stopRate;
        case STATUS_DIZZY: return v->dizzyRate;
        case STATUS_POISON: return v->poisonRate;
        case STATUS_CONFUSE: return v->confuseRate;
        case STATUS_ELECTRIC: return v->electricRate;
        case STATUS_DODGY: return v->dodgyRate;
        case STATUS_BURN: return v->burnRate;
        case STATUS_FREEZE: return v->freezeRate;
        case STATUS_TINY: return v->tinyRate;
        case STATUS_ATTACK_UP: return v->attackUpRate;
        case STATUS_ATTACK_DOWN: return v->attackDownRate;
        case STATUS_DEFENSE_UP: return v->defenseUpRate;
        case STATUS_DEFENSE_DOWN: return v->defenseDownRate;
        case STATUS_INVISIBLE: return v->invisibleRate;
        case STATUS_FAST: return v->fastRate;
        case STATUS_SLOW: return v->slowRate;
        case STATUS_INSTANT_KILL: return v->instaKillRate;
        case STATUS_GALE_FORCE: return v->galeForceRate;
        default: return 100;
    }
}

/* The chance (%) it takes on the target: the move's, the target's own rate,
 * and what keeps it off (as BattleSetStatusDamage: immune parts, Allergic,
 * Feeling Fine, Ice Power); 0 when the target has it already. */
static int statusChance(const BattleWeapon* w, BattleUnit* t, const BattleUnitPart* part, int type) {
    int rate = statusRate(w, type);
    if (rate <= 0 || part == NULL || (part->attributes & (PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS | PART_ATTR_IMMUNE_TO_STATUS))) {
        return 0;
    }
    if (type != STATUS_GALE_FORCE && BtlUnit_CheckStatus(t, (StatusEffectType)type)) { /* (no turns kept for a gale) */
        return 0; /* (already: no gain) */
    }
    switch (type) {
        case STATUS_SLEEP:
        case STATUS_STOP:
        case STATUS_DIZZY:
        case STATUS_POISON:
        case STATUS_CONFUSE:
        case STATUS_TINY:
        case STATUS_ATTACK_DOWN:
        case STATUS_DEFENSE_DOWN:
        case STATUS_INSTANT_KILL:
            if (t->badgesEquipped.FeelingFine) {
                return 0;
            }
            /* fall through */
        case STATUS_BURN:
        case STATUS_FREEZE:
        case STATUS_SLOW:
            if (BtlUnit_CheckStatus(t, STATUS_ALLERGIC) || (part->attributes & PART_ATTR_IMMUNE_TO_MOST_STATUS) ||
                (type == STATUS_BURN && t->badgesEquipped.IcePower)) {
                return 0;
            }
            break;
        default:
            break;
    }
    if (!(w->special & SPECIAL_IGNORE_STATUS_VULNERABILITY) || statusRegist(t, type) == 0) {
        rate = rate * statusRegist(t, type) / 100;
    }
    return rate > 100 ? 100 : rate;
}

/* turns a status lasts, as far as the computer looks ahead (three) */
static int turnsOf(int time) {
    return time <= 0 ? 1 : time > 3 ? 3 : time;
}

/* What a move's statuses are worth on a foe: turns it can't act (sleep,
 * stop, freeze: as Clock Out's), half of that for dizzy, slow and confused,
 * the damage poison and burn do, the attack and defence it loses, and a
 * knock-out (Showstopper's: worth its whole HP); each by its chance. */
static int foeStatusWorth(const BattleWeapon* w, BattleUnit* t, const BattleUnitPart* part) {
    const int turn = t->currentKind == UNIT_MARIO ? 45 : 25;
    int v = 0, p;
    if (t->currentHp <= 0) {
        return 0;
    }
    if ((p = statusChance(w, t, part, STATUS_SLEEP)) > 0) {
        v += turn * turnsOf(w->sleepTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_STOP)) > 0) {
        v += turn * turnsOf(w->stopTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_FREEZE)) > 0) {
        v += turn * turnsOf(w->freezeTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_DIZZY)) > 0) {
        v += turn / 2 * turnsOf(w->dizzyTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_CONFUSE)) > 0) {
        v += turn / 2 * turnsOf(w->confuseTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_SLOW)) > 0) {
        v += turn / 2 * turnsOf(w->slowTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_POISON)) > 0) {
        v += worth(t, (w->poisonStrength > 0 ? w->poisonStrength : 1) * turnsOf(w->poisonTime)) * 7 / 10 * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_BURN)) > 0) {
        v += worth(t, turnsOf(w->burnTime)) * 7 / 10 * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_TINY)) > 0) {
        v += 15 * turnsOf(w->sizeChangeTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_ATTACK_DOWN)) > 0) {
        v += 12 * (w->atkChangeStrength < 0 ? -w->atkChangeStrength : 1) * turnsOf(w->atkChangeTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_DEFENSE_DOWN)) > 0) {
        v += 10 * (w->defChangeStrength < 0 ? -w->defChangeStrength : 1) * turnsOf(w->defChangeTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_INSTANT_KILL)) > 0) {
        v += worth(t, t->currentHp) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_GALE_FORCE)) > 0) {
        /* (blown away: out of the fight as a knock-out is. Unweighed, Flurrie's Gale Force scored 1 against the
           Glitz Pit's Bristles, whom spikes and defence 4 keep from every other move then, and the hands ran:
           storyhands_46; at half, two Bristles' 22 fell under its 4 FP) */
        v += worth(t, t->currentHp) * p / 100;
    }
    return v;
}

/* What a move's statuses are worth on its own side: an extra move (Rally
 * Wink), attack and defence up, dodging and going unseen, healing over
 * turns while hurt, Payback and Hold Fast */
static int allyStatusWorth(const BattleWeapon* w, BattleUnit* t, const BattleUnitPart* part) {
    const int lead = t->currentKind == UNIT_MARIO;
    int v = 0, p;
    if (t->currentHp <= 0) {
        return 0;
    }
    if ((p = statusChance(w, t, part, STATUS_FAST)) > 0) {
        v += (lead ? 60 : 40) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_ATTACK_UP)) > 0) {
        v += 14 * (w->atkChangeStrength > 0 ? w->atkChangeStrength : 1) * turnsOf(w->atkChangeTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_DEFENSE_UP)) > 0) {
        v += (lead ? 12 : 8) * (w->defChangeStrength > 0 ? w->defChangeStrength : 1) * turnsOf(w->defChangeTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_DODGY)) > 0) {
        v += (lead ? 25 : 15) * turnsOf(w->dodgyTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_INVISIBLE)) > 0) {
        v += (lead ? 40 : 20) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_ELECTRIC)) > 0) {
        v += 12 * turnsOf(w->electricTime) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_HP_REGEN)) > 0 && t->currentHp * 100 < t->maxHp * 70) {
        v += missing(t, (w->hpRegenStrength > 0 ? w->hpRegenStrength : 1) * turnsOf(w->hpRegenTime)) * (lead ? 10 : 6) *
             p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_PAYBACK)) > 0) {
        v += (lead ? 25 : 15) * p / 100;
    }
    if ((p = statusChance(w, t, part, STATUS_HOLD_FAST)) > 0) {
        v += (lead ? 20 : 12) * p / 100;
    }
    return v;
}

/* --- Showstopper --- */

/* its knock-out chance as the computer plays its buttons (each press right
 * by kShowPressPct): 50% with no round cleared, 10 more a round
 * (sac_suki.c), so about 58, 70 and 89% */
static const int kShowstopperPct[3] = {58, 70, 89};
static const int kShowPressPct[3] = {80, 92, 98};
static const int kShowPressFrames[3] = {30, 20, 14}; /* (each round gives 180 frames and up for 3 to 7 buttons) */

int portShowstopperWants(s32* button, s32* cur, s32* round); /* sac_suki.c */

static unsigned showstopperButtons(void) {
    s32 button, cur, round;
    if (!portShowstopperWants(&button, &cur, &round)) {
        return 0;
    }
    if (cur != sSacCur || round != sSacRound) {
        /* the next button: a moment to find it, and whether it is pressed right */
        sSacCur = cur;
        sSacRound = round;
        sSacWait = kShowPressFrames[sSkill];
        sSacGood = chance(kShowPressPct[sSkill]);
    }
    if (sSacWait > 0) {
        sSacWait--;
        return 0;
    }
    if (!sSacGood) {
        return 0u; /* (not right: it lets the time run out) */
    }
    if (sSacWait == 0) {
        sSacWait = -1;
        printf("[versus] the computer: Showstopper, round %d, button %d\n", (int)round + 1, (int)cur + 1);
        fflush(stdout);
    }
    return (unsigned)button;
}

/* --- the other Star Powers' games, played by skill (easy poor, normal
 * decent, hard near-perfect but never frame-perfect), from its own random
 * numbers --- */

static int between(int lo, int hi) { /* lo..hi */
    return lo + (int)(next() % (unsigned)(hi - lo + 1));
}

static void say(const char* what) {
    printf("[versus] the computer: %s\n", what);
    fflush(stdout);
}

/* Earth Tremor: A as the cursor passes each star (within 7 of it). Right:
 * somewhere inside that, never at its middle every time; wrong: too early. */
static const int kTremorPct[3] = {82, 93, 99};
static float sTrNext, sTrAt;
static int sTrDone;

static unsigned earthTremor(void) {
    f32 cursor, speed, at;
    if (!portEarthTremorWants(&cursor, &speed, &at)) {
        return 0;
    }
    (void)speed;
    if (at != sTrNext) {
        const int good = chance(kTremorPct[sSkill]);
        sTrNext = at;
        sTrAt = good ? at + (float)between(-5, 5) : at - (float)between(9, 13);
        sTrDone = 0;
    }
    if (!sTrDone && cursor >= sTrAt) {
        sTrDone = 1;
        return PAD_BUTTON_A;
    }
    return 0;
}

/* A button mashed: a press every few frames, by skill (Supernova fills its
 * gauge in time with about 13 frames between presses on the first cut, 10
 * on the last: easy makes a cut or two, normal about three, hard all five;
 * Clock Out's fills well under 10) */
static const int kMashMin[3] = {11, 8, 5};
static const int kMashMax[3] = {15, 11, 7};
static const int kNovaMin[3] = {12, 10, 5};
static const int kNovaMax[3] = {15, 13, 7};
static int sMashWait, sMashes;

static int mash(const int* lo, const int* hi) {
    if (sMashWait > 0) {
        sMashWait--;
        return 0;
    }
    sMashWait = between(lo[sSkill], hi[sSkill]) - 1;
    sMashes++;
    return 1;
}

static unsigned supernova(void) {
    return portSupernovaWants() && mash(kNovaMin, kNovaMax) ? PAD_BUTTON_A : 0;
}

/* Clock Out: mashes the button that throws the bomb to the foes (keeping it
 * there fills the gauge too); a moment to find it when the buttons swap,
 * and now and then the wrong one */
static const int kClockReact[3] = {45, 25, 12};
static const int kClockWrongPct[3] = {6, 2, 0};
static u32 sCoButton;

static unsigned clockOut(void) {
    static const unsigned kAbx[3] = {PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_X};
    u32 foe;
    if (!portClockOutWants(&foe)) {
        return 0;
    }
    if (foe != sCoButton) {
        sCoButton = foe;
        sMashWait = kClockReact[sSkill];
    }
    if (!mash(kMashMin, kMashMax)) {
        return 0;
    }
    if (chance(kClockWrongPct[sSkill])) {
        unsigned b;
        do {
            b = kAbx[next() % 3u];
        } while (b == foe);
        return b;
    }
    return foe;
}

/* Power Lift: the cursor to the nearest arrow (attack first on a tie) and
 * A; a moment for each step; the poison mushroom now and then taken for an
 * arrow */
static const int kLiftReactMin[3] = {16, 8, 4};
static const int kLiftReactMax[3] = {24, 12, 6};
static const int kLiftPoisonPct[3] = {15, 4, 0};
static int sPlWait;

static unsigned powerLift(unsigned* dirs) {
    s32 cur, types[9];
    int i, best = -1, bestD = 99, wrong;
    const int r = portPowerLiftGrid(&cur, types);
    if (r <= 0) {
        return 0;
    }
    if (sPlWait > 0) {
        sPlWait--;
        return 0;
    }
    wrong = chance(kLiftPoisonPct[sSkill]);
    for (i = 0; i < 9; i++) {
        int d;
        if (types[i] < 0 || (types[i] == 2 && !wrong)) {
            continue;
        }
        d = (i / 3 > cur / 3 ? i / 3 - cur / 3 : cur / 3 - i / 3) + (i % 3 > cur % 3 ? i % 3 - cur % 3 : cur % 3 - i % 3);
        d = d * 2 + (types[i] != 0); /* (attack on a tie) */
        if (d < bestD) {
            bestD = d;
            best = i;
        }
    }
    if (best < 0) {
        sPlWait = 3; /* (nothing yet) */
        return 0;
    }
    sPlWait = between(kLiftReactMin[sSkill], kLiftReactMax[sSkill]);
    if (best == cur) {
        return PAD_BUTTON_A;
    }
    if (best % 3 != cur % 3) {
        *dirs = best % 3 > cur % 3 ? DEMO_STICK_RIGHT : DEMO_STICK_LEFT;
    } else {
        *dirs = best / 3 > cur / 3 ? DEMO_STICK_DOWN : DEMO_STICK_UP;
    }
    return 0;
}

/* Sweet Treat and Sweet Feast: the stick pulled and let go when a shot then
 * would hit an item (the shot leaves 8 frames later), judged a few frames
 * off by skill; a breath between shots; easy doesn't see the poison */
static const int kTreatErr[3] = {4, 2, 1};
static const int kTreatGap[3] = {30, 14, 8};
static int sStPulled, sStGap, sStErr;

static int sweetTreat(void) {
    int r;
    if (sStPulled) {
        sStPulled = 0; /* (let go: it fires) */
        sStGap = kTreatGap[sSkill];
        return 0;
    }
    if (sStGap > 0) {
        sStGap--;
        return 0;
    }
    r = portSweetTreatAim(8 + sStErr);
    if (r == 1 || (r == 2 && sSkill == PORT_VERSUS_EASY)) {
        sStPulled = 1;
        sStErr = sSkill == PORT_VERSUS_HARD && chance(70) ? 0 : between(-kTreatErr[sSkill], kTreatErr[sSkill]);
        return -127;
    }
    return 0;
}

/* Art Attack: a loop drawn around all the foes it can hit (one loop hits
 * each it covers by 30% or more, harder the more), again and again until
 * the time is up: an ellipse round their boxes, overshot so the line
 * crosses itself and closes; steered with the stick (the star speeds up by
 * stick / 50 a frame and keeps 86% of its speed). Easy draws slow, loose
 * loops that miss some; hard quick, sure ones. */
#define ART_POINTS 24
static const float kArtSpeed[3] = {5.0f, 7.0f, 9.0f};
static const int kArtSizeMin[3] = {60, 85, 105}; /* % of the loop that covers the boxes */
static const int kArtSizeMax[3] = {120, 120, 118};
static const int kArtShift[3] = {25, 8, 0};
static const int kArtPause[3] = {40, 15, 4};
static float sArtX[ART_POINTS + 1], sArtY[ART_POINTS + 1];
static int sArtPlan, sArtIdx, sArtLast, sArtPause, sArtLoops;

static void artPlan(float hx, float hy) {
    f32 box[4][4];
    const int n = portArtAttackTargets(box, 4);
    float x0 = 100000.0f, y0 = 100000.0f, x1 = -100000.0f, y1 = -100000.0f, cx, cy, rx, ry, a0, f;
    int i;
    if (n <= 0) {
        return;
    }
    for (i = 0; i < n; i++) {
        x0 = box[i][0] < x0 ? box[i][0] : x0;
        y0 = box[i][1] < y0 ? box[i][1] : y0;
        x1 = box[i][2] > x1 ? box[i][2] : x1;
        y1 = box[i][3] > y1 ? box[i][3] : y1;
    }
    f = (float)between(kArtSizeMin[sSkill], kArtSizeMax[sSkill]) / 100.0f;
    cx = (x0 + x1) / 2.0f + (float)between(-kArtShift[sSkill], kArtShift[sSkill]);
    cy = (y0 + y1) / 2.0f + (float)between(-kArtShift[sSkill], kArtShift[sSkill]);
    /* (an ellipse through a box's corners is its half-size times 1.42) */
    rx = ((x1 - x0) / 2.0f * 1.42f + 12.0f) * f;
    ry = ((y1 - y0) / 2.0f * 1.42f + 12.0f) * f;
    rx = rx < 30.0f ? 30.0f : rx;
    ry = ry < 30.0f ? 30.0f : ry;
    a0 = (float)atan2(hy - cy, hx - cx);
    for (i = 0; i <= ART_POINTS; i++) {
        /* once round and a quarter more */
        const float a = a0 + (float)i * (2.5f * 3.14159265f) / (float)ART_POINTS;
        float px = cx + rx * (float)cos(a), py = cy + ry * (float)sin(a);
        sArtX[i] = px < -295.0f ? -295.0f : px > 295.0f ? 295.0f : px;
        sArtY[i] = py < -195.0f ? -195.0f : py > 195.0f ? 195.0f : py;
    }
    sArtPlan = 1;
    sArtIdx = 0;
}

static void artAttack(int* sx, int* sy) {
    f32 x, y, vx, vy;
    s32 points, timer;
    float dx, dy, d, want, ax, ay, m;
    if (!portArtAttackDraw(&x, &y, &vx, &vy, &points, &timer)) {
        sArtPlan = 0;
        return;
    }
    if (points < sArtLast) {
        sArtPlan = 0; /* (a loop closed: the next) */
        sArtPause = kArtPause[sSkill];
        sArtLoops++;
        printf("[versus] the computer: Art Attack, loop %d\n", sArtLoops);
        fflush(stdout);
    }
    sArtLast = points;
    if (!sArtPlan) {
        if (sArtPause > 0) {
            sArtPause--;
            return;
        }
        artPlan(x, y);
        if (!sArtPlan) {
            return;
        }
    }
    dx = sArtX[sArtIdx] - x;
    dy = sArtY[sArtIdx] - y;
    d = (float)sqrt(dx * dx + dy * dy);
    if (d < 18.0f) {
        /* the next point; past the last, round again (it closes soon) */
        sArtIdx = sArtIdx >= ART_POINTS ? ART_POINTS / 4 : sArtIdx + 1;
        dx = sArtX[sArtIdx] - x;
        dy = sArtY[sArtIdx] - y;
        d = (float)sqrt(dx * dx + dy * dy);
    }
    if (d < 0.001f) {
        return;
    }
    want = d * 0.35f + 2.0f;
    want = want > kArtSpeed[sSkill] ? kArtSpeed[sSkill] : want;
    /* the stick that brings its speed to that (v' = 0.86 (v + stick / 50)) */
    ax = 50.0f * (dx / d * want / 0.86f - vx);
    ay = 50.0f * (dy / d * want / 0.86f - vy);
    m = (float)sqrt(ax * ax + ay * ay);
    if (m > 127.0f) {
        ax *= 127.0f / m;
        ay *= 127.0f / m;
    } else if (m < 43.0f) {
        /* (under 42 the stick does nothing: a nudge, or let it coast) */
        if (m < 20.0f) {
            return;
        }
        ax *= 43.0f / m;
        ay *= 43.0f / m;
    }
    *sx = (int)ax;
    *sy = (int)ay;
}

/* BINGO!: the slot's reels stop one by one on A, and only on A
 * (battle_break_slot.c, phase 3, from its 15th frame). When they spin at the
 * end of the computer's own act, its side's controller is the one read, and
 * nobody would ever press it: the fight waited forever. So it stops them
 * itself, a reel a moment, by skill (no random numbers of its own taken: the
 * reels' cards are the game's). */
static const int kBingoWait[3] = {34, 24, 16};

static unsigned bingo(void) {
    const BreakSlotWork* slot = BattleBreakSlotGetPtr();
    if (slot->phase != 3) {
        sBingoWait = -1;
        return 0;
    }
    if (sBingoWait < 0) {
        sBingoWait = kBingoWait[sSkill];
    }
    if (slot->phaseTimer < 15 || --sBingoWait > 0) {
        return 0;
    }
    sBingoWait = kBingoWait[sSkill];
    say("BINGO!, a reel stopped");
    return PAD_BUTTON_A;
}

void portVersusCpuSacPad(PortVersusCpuPad* pad) {
    int sx = 0, sy = 0;
    memset(pad, 0, sizeof(*pad));
    pad->press = bingo();
    if (pad->press != 0) {
        return;
    }
    if (sFireDrive) {
        /* Fire Drive's script waits for the stick held left before its swing (battle_mario.c's
         * marioAttackEvent_FireNaguri reads the pad itself, not through the action command): held
         * through the move, or the fight waited forever */
        pad->stickX = -72;
        return;
    }
    switch (sSac) {
        case 0: /* Sweet Treat */
        case 5: /* Sweet Feast */
            pad->stickX = sweetTreat();
            break;
        case 1:
            pad->press = earthTremor();
            break;
        case 2:
            pad->press = clockOut();
            break;
        case 3:
            pad->press = powerLift(&pad->dirs);
            break;
        case 4:
            artAttack(&sx, &sy);
            pad->stickX = sx;
            pad->stickY = sy;
            break;
        case 6:
            pad->press = showstopperButtons();
            break;
        case 7:
            pad->press = supernova();
            break;
        default:
            break;
    }
}

/* a Star Power picked: its game from the start */
static void sacBegins(void) {
    sSacCur = sSacRound = -1;
    sTrNext = -1.0f;
    sTrDone = 1;
    sMashWait = kMashMin[sSkill];
    sMashes = 0;
    sCoButton = 0;
    sPlWait = kLiftReactMax[sSkill];
    sStPulled = sStGap = sStErr = 0;
    sArtPlan = sArtIdx = sArtLast = sArtPause = sArtLoops = 0;
    say(sSac == 0 ? "Sweet Treat" : sSac == 1 ? "Earth Tremor" : sSac == 2 ? "Clock Out" : sSac == 3 ? "Power Lift"
        : sSac == 4 ? "Art Attack" : sSac == 5 ? "Sweet Feast" : sSac == 6 ? "Showstopper" : "Supernova");
}

/* A Star Power's worth: the heals once HP run low; the attacks by the damage
 * they would likely do (their action commands about half right; they pierce
 * defence); Clock Out by the foes' turns it may take; Power Lift while it
 * isn't on; Showstopper by the knock-outs it would likely make (as it plays
 * the buttons); less their Star Power, which is slow to fill. */
static void judgeSpecial(BattleWork* wp, BattleUnit* unit, Option* o, int n) {
    static const int kHit[8] = {0, 3, 0, 0, 5, 0, 0, 10}; /* a foe's likely damage: Earth Tremor, Art Attack, Supernova */
    BattleUnit* party = BattleGetPartnerPtr(wp, unit);
    const int force = sacForced(); /* (tests: this Star Power whenever it can) */
    int i, v = 0;
    if (o->special < 0 || o->special >= 8) {
        /* (not one of the game's own: the Star Beam, over any other special while a foe is behind a barrier) */
        if (portPm64BeamOf(o->w.weapon) != PM64_BEAM_NONE && sAnyFoe && foeBehindBarrier(wp) == BARRIER_STAR_POWER) {
            o->target = 0;
            o->score = 6000;
        }
        return;
    }
    if (force >= 0 && !(sAnyFoe && (wp->flags & BATTLE_FLAG_LECTURE_SPECIAL))) {
        if (force == o->special) {
            o->target = 0;
            o->score = 100000;
        }
        return;
    }
    if (sAnyFoe && (wp->flags & BATTLE_FLAG_LECTURE_SPECIAL)) {
        o->target = 0; /* (tests, a Star Power lesson: the first Star Power it has) */
        o->score = 1000 - o->special;
        return;
    }
    if (sAnyFoe && sHealFirst > 0 && foeBehindBarrier(wp) != BARRIER_STAR_POWER) {
        /* (tests, the hands' heal: Sweet Treat or Sweet Feast while Mario or the partner is that low, under any
           healing item's score (the bag first: its use is sure, the stars' game is played); nothing else) */
        if ((o->special == 0 || o->special == 5) &&
            (unit->currentHp * 100 <= unit->maxHp * sHealFirst ||
             (party != NULL && party->currentHp > 0 && party->currentHp * 100 <= party->maxHp * sHealFirst))) {
            o->target = 0;
            o->score = 50000 - o->w.weapon->baseSpCost * 10;
        }
        return;
    }
    if (sAnyFoe) {
        /* (tests, a foe behind a barrier: the cheapest Star Power that hits the foes, over any hit that bounces;
           the barrier breaks on the special's hit (pm64_bosses_aurora.c calcPost); only that barrier: a Star
           Power's hit, its command unplayed by the auto battler, does nothing else (Earth Tremor: 0)) */
        if (kHit[o->special] > 0 && foeBehindBarrier(wp) == BARRIER_STAR_POWER) {
            o->target = 0;
            o->score = 5000 - o->w.weapon->baseSpCost * 10;
        }
        return;
    }
    switch (o->special) {
        case 0:   /* Sweet Treat */
        case 5: { /* Sweet Feast */
            const int big = o->special == 5;
            const int fp = unit->maxFp - unit->currentFp;
            if (unit->currentHp * 100 >= unit->maxHp * kHealBelow[sSkill]) {
                return;
            }
            v = missing(unit, big ? 20 : 8) * 14 + missing(party, big ? 20 : 6) * 7;
            if (unit->currentFp * 100 < unit->maxFp * 30) {
                v += (fp < (big ? 15 : 6) ? fp : (big ? 15 : 6)) * 4;
            }
            break;
        }
        case 1: /* Earth Tremor */
        case 4: /* Art Attack */
        case 7: /* Supernova */
            for (i = 0; i < n; i++) {
                BattleUnitPart* part;
                BattleUnit* t = targetUnit(wp, i, &part);
                if (t != NULL && !ownSide(unit, t) && playerKind(t)) {
                    v += worth(t, kHit[o->special]);
                }
            }
            break;
        case 2: /* Clock Out: a turn or two lost, by chance */
            for (i = 0; i < n; i++) {
                BattleUnitPart* part;
                BattleUnit* t = targetUnit(wp, i, &part);
                if (t != NULL && !ownSide(unit, t) && playerKind(t) && t->currentHp > 0 && t->stopTurns <= 0) {
                    v += t->currentKind == UNIT_MARIO ? 45 : 25;
                }
            }
            break;
        case 3: /* Power Lift */
            if (unit->atkChangeTurns <= 0) {
                v = 70;
            }
            break;
        case 6: /* Showstopper: a knock-out of each foe by chance; with the rule off, a share of its HP */
            for (i = 0; i < n; i++) {
                BattleUnitPart* part;
                BattleUnit* t = targetUnit(wp, i, &part);
                int p;
                if (t == NULL || ownSide(unit, t) || !playerKind(t)) {
                    continue;
                }
                if (portVersusShowstopperSoft()) {
                    /* (sac_suki.c: the knock-out chance the stars earned, over 3, of its max HP) */
                    v += worth(t, (t->maxHp * kShowstopperPct[sSkill] + 299) / 300);
                } else if ((p = statusChance(o->w.weapon, t, part, STATUS_INSTANT_KILL)) > 0) {
                    v += worth(t, t->currentHp) * p / 100 * kShowstopperPct[sSkill] / 100;
                }
            }
            break;
        default:
            return;
    }
    v -= o->w.weapon->baseSpCost * (sSkill == PORT_VERSUS_HARD ? 12 : 18);
    if (v > 0) {
        o->target = 0;
        o->score = v;
    }
}

/* scores a move (and picks its target) */
static void judge(BattleWork* wp, BattleUnit* unit, Option* o) {
    BattleWeapon* weapon = o->w.weapon;
    int n, i, best = -1, bestV = 0, sum = 0, hurtN = 0;
    o->score = -1;
    o->hurts = 0;
    o->unaffordable = 0;
    if (weapon->attackEvtScript == NULL || (weapon->baseSpCost > 0 && o->type != 4)) {
        return;
    }
    if (!BtlUnit_CheckWeaponCost(unit, weapon)) {
        o->unaffordable = weapon->baseSpCost == 0; /* (FP short: godTopUp may make it up) */
        return;
    }
    if (weapon == &partyWeapon_ChristineMonosiri) {
        /* (Tattle: nothing to learn of a player's side, and its window waits for an A no one presses; tests,
         * $TTYD_AUTO_TATTLE with TTYD_AUTO_TEXT: each enemy not tattled yet, through the game's own Tattle) */
        if (getenv("TTYD_AUTO_TATTLE") != NULL && (n = sample(wp, unit, weapon)) > 0) {
            for (i = 0; i < n; i++) {
                BattleUnitPart* part;
                BattleUnit* t = targetUnit(wp, i, &part);
                if (t != NULL && t->alliance == 1 && t->currentHp > 0 &&
                    battleGetUnitMonosiriPtr(t->currentKind)->tattleBtlTag != NULL && !battleCheckUnitMonosiriFlag(t)) {
                    printf("[story] tattle: kind %d ('%s')\n", (int)t->currentKind,
                           battleGetUnitMonosiriPtr(t->currentKind)->tattleBtlTag);
                    fflush(stdout);
                    o->target = i;
                    o->score = 100000;
                    return;
                }
            }
        }
        return;
    }
    n = sample(wp, unit, weapon);
    if (n <= 0) {
        return;
    }
    if (o->duo) {
        /* (tests, $TTYD_AUTO_DUO and $TTYD_AUTO_BROS: the first enemy it can hit without its counter (a Bros.
         * Attack's stomp on a Spiky Goomba hurt the brother every turn and the fight never ended), over anything
         * else). $TTYD_AUTO_BROS_COUNTERED: the first one that counters it (a Bros. Attack on spikes, tested) */
        const int onSpikes = getenv("TTYD_AUTO_BROS_COUNTERED") != NULL;
        for (i = 0; i < n && onSpikes; i++) {
            BattleUnitPart* part;
            BattleUnit* t = targetUnit(wp, i, &part);
            if (t != NULL && !ownSide(unit, t) && t->currentHp > 0 && countered(unit, weapon, t, part)) {
                o->target = i;
                o->score = 100000;
                return;
            }
        }
        for (i = 0; i < n; i++) {
            BattleUnitPart* part;
            BattleUnit* t = targetUnit(wp, i, &part);
            if (t != NULL && !ownSide(unit, t) && t->currentHp > 0 && !countered(unit, weapon, t, part)) {
                o->target = i;
                o->score = 100000;
                return;
            }
        }
        return;
    }
    if (o->type == 4) {
        judgeSpecial(wp, unit, o, n);
        return;
    }
    if (o->type == 2 && (itemDataTable[o->w.itemId].hp_restored > 0 || itemDataTable[o->w.itemId].fp_restored > 0)) {
        /* a healing item: worth it on whoever is lowest, once low */
        const ItemData* item = &itemDataTable[o->w.itemId];
        for (i = 0; i < n; i++) {
            BattleUnitPart* part;
            BattleUnit* t = targetUnit(wp, i, &part);
            int v = 0;
            if (t == NULL || !ownSide(unit, t) || t->currentHp <= 0) {
                continue;
            }
            if (item->hp_restored > 0 && sAnyFoe && sHealFirst > 0) {
                /* (tests, the hands' heal: at or under its percent, before any attack) */
                if (t->currentHp * 100 <= t->maxHp * sHealFirst) {
                    const int gain = t->maxHp - t->currentHp < item->hp_restored ? t->maxHp - t->currentHp : item->hp_restored;
                    v = 100000 + gain * (t->currentKind == UNIT_MARIO ? 14 : 9);
                }
            } else if (item->hp_restored > 0 && t->currentHp * 100 < t->maxHp * kHealBelow[sSkill]) {
                const int gain = t->maxHp - t->currentHp < item->hp_restored ? t->maxHp - t->currentHp : item->hp_restored;
                v = gain * (t->currentKind == UNIT_MARIO ? 14 : 9);
            }
            if (item->fp_restored > 0 && t->currentKind == UNIT_MARIO && t->currentFp * 100 < t->maxFp * 30) {
                v += (t->maxFp - t->currentFp < item->fp_restored ? t->maxFp - t->currentFp : item->fp_restored) * 4;
            }
            if (v > bestV) {
                bestV = v;
                best = i;
            }
        }
        if (best < 0) {
            return;
        }
        o->target = (weapon->targetClassFlags & TARGET_CLASS_SINGLE) ? best : 0;
        o->score = bestV;
        return;
    }
    for (i = 0; i < n; i++) {
        BattleUnitPart* part;
        BattleUnit* t = targetUnit(wp, i, &part);
        int v;
        if (t == NULL || !(playerKind(t) || (sAnyFoe && !ownSide(unit, t) && t->alliance == 1))) {
            continue;
        }
        if (sAnyFoe && !ownSide(unit, t) && t->currentHp <= 0) {
            /* (tests: a foe already down: a collapsed Dry Bones' pile, whose every hit starts its count back
             * again; hitting it each turn kept a Paper Tower fight going for good) */
            continue;
        }
        if (ownSide(unit, t)) {
            /* a move for its own side (Rally Wink, Veil, a Power Punch, ...): its statuses */
            v = allyStatusWorth(weapon, t, part);
            if (v <= 0) {
                continue;
            }
        } else {
            /* the damage, and the statuses it gives (alone: Sleepy Sheep, Tease, a Stopwatch, ...) */
            const int hit = worth(t, damage(wp, unit, weapon, t, part, o->type));
            v = hit + foeStatusWorth(weapon, t, part);
            /* (a gust that can blow it away counts as a hit: else Mario swapped Flurrie out after one Gale Force,
             * "nothing of hers hurts", storyhands_46's Bristles) */
            o->hurts |= hit > 0 || (weapon->galeForceChance > 0 && v > 0);
            hurtN += hit > 0;
            if (sAnyFoe && v > 0 && (t->currentKind == UNIT_BILL_BLASTER || t->currentKind == UNIT_BOMBSHELL_BILL_BLASTER)) {
                v += 300; /* (tests: what makes more enemies first, or the fight never ends) */
            }
            if (sAnyFoe && hit > 0 && autoMisses(t) >= 2) {
                /* (tests: hit twice for nothing: the others first, this one again only when nothing else. Its HP
                 * hits only: Mario's jumps on the Bristles' spikes left Gale Force's blow-away at 2 a Bristle,
                 * under its FP: storyhands_46 ran) */
                v = 2;
            }
        }
        sum += v;
        if (v > bestV || best < 0) {
            bestV = v;
            best = i;
        }
    }
    if (best < 0) {
        return;
    }
    if (weapon->targetClassFlags & TARGET_CLASS_SINGLE) {
        o->target = best;
        o->score = bestV;
        if (sSkill == PORT_VERSUS_EASY && chance(40)) {
            o->target = (int)(next() % (unsigned)n); /* (easy: any target the move has) */
        }
    } else {
        o->target = 0;
        o->score = sum;
        if (sAnyFoe && hurtN >= 2 && foeBehindBarrier(wp) == BARRIER_HIT_ALL) {
            o->score += 5000; /* (tests: a barrier held by its summons (Sir Grodus's): what hits them all, first) */
        }
    }
    if (o->score <= 0) {
        /* (a move for an effect it can't weigh: little; tests: a hit that does nothing still beats Defend
         * every turn, which never ends a fight) */
        o->score = weapon->hpDamageFn == NULL || sAnyFoe ? 1 : 0;
        return;
    }
    o->score -= BtlUnit_GetWeaponCost(unit, weapon) * (sSkill == PORT_VERSUS_HARD ? 4 : 6);
    if (o->type == 2) {
        o->score -= 15; /* (items are few: kept unless they do better) */
    }
    if (o->score < 1) {
        o->score = 1;
    }
}

/* Tests ($TTYD_AUTO_EXTRA_CHANGE=1): player 3's or 4's own fighter (port/coop_extras.h), at its first turn of each
 * battle, changes partner (Tactics) to the first joined partner no one else on Mario's side stands as: an extra's
 * Change Partner (and Quick Change's free turn) played without a menu script */
static int extraChange(BattleWork* wp, BattleUnit* unit, Option* o) {
    static const void* sDone[2];
    static const void* sBattle;
    PouchData* pouch = pouchGetPtr();
    int id, seat;
    if (getenv("TTYD_AUTO_EXTRA_CHANGE") == NULL || (seat = portCoopExtraUnit(unit)) == 0) {
        return 0;
    }
    if (sBattle != (const void*)wp->fbatInfo) {
        sBattle = wp->fbatInfo; /* (a new battle: each extra changes once more) */
        sDone[0] = sDone[1] = NULL;
    }
    if (sDone[seat - 3] != NULL) {
        return 0;
    }
    for (id = 1; id <= PARTNER_MSMOWZ; id++) {
        const BattleUnitType kind = BattleTransPartyIdToUnitKind(id);
        if ((pouch->partyData[id].flags & POUCH_PARTY_FLAG_JOINED) && pouch->partyData[id].currentHP > 0 &&
            kind != unit->currentKind && !portCoopExtrasEngineTaken(id)) {
            sDone[seat - 3] = unit;
            memset(o, 0, sizeof(*o));
            o->type = 5;
            o->operation = 0;
            o->partyKind = kind;
            o->score = 120;
            printf("[story] test: P%d's extra changes partner to %d\n", seat, id);
            fflush(stdout);
            return 1;
        }
    }
    return 0;
}

/* Tactics: another partner when the one out is down */
static int changePartner(BattleWork* wp, BattleUnit* unit, Option* o) {
    BattleUnit* party = BattleGetPartnerPtr(wp, unit);
    PouchData* pouch = pouchGetPtr();
    int id;
    if (unit->currentKind != UNIT_MARIO || party == NULL || party->currentHp > 0) {
        return 0;
    }
    for (id = 1; id <= PARTNER_MSMOWZ; id++) {
        const BattleUnitType kind = BattleTransPartyIdToUnitKind(id);
        if ((pouch->partyData[id].flags & POUCH_PARTY_FLAG_JOINED) && pouch->partyData[id].currentHP > 0 &&
            kind != party->currentKind) {
            memset(o, 0, sizeof(*o));
            o->type = 5;
            o->operation = 0;
            o->partyKind = kind;
            o->score = 120;
            return 1;
        }
    }
    return 0;
}

/* Tests ($TTYD_AUTO_TATTLE): an enemy standing that isn't tattled yet (a boss's next form come in by a hand-off,
 * a wave's newcomer) while Goombella isn't the partner out: she comes back in for it (her Tattle, judge). Without
 * it, a partner usefulPartner swapped in for a form she couldn't hurt (Jr. Troopa's spiked flying form: her
 * Headbonk scores 1) stayed for the rest of the fight, and the next form (the mage) was never tattled:
 * pm64_tattle_boss_01. Once per enemy kind, so an enemy she can't aim at never swaps her in and out for good. */
static unsigned char sTattleSwapped[UNIT_MAX];

static int tattlePartner(BattleWork* wp, BattleUnit* unit, Option* o) {
    BattleUnit* party = BattleGetPartnerPtr(wp, unit);
    PouchData* pouch = pouchGetPtr();
    const BattleUnitType goombella = BattleTransPartyIdToUnitKind(PARTNER_GOOMBELLA);
    int i;
    if (getenv("TTYD_AUTO_TATTLE") == NULL || unit->currentKind != UNIT_MARIO || unit->alliance != 0 ||
        party == NULL || party->currentKind == goombella ||
        !(pouch->partyData[PARTNER_GOOMBELLA].flags & POUCH_PARTY_FLAG_JOINED) ||
        pouch->partyData[PARTNER_GOOMBELLA].currentHP <= 0) {
        return 0;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* t = wp->units[i];
        if (t != NULL && t->alliance == 1 && t->currentHp > 0 && (int)t->currentKind >= 0 &&
            (int)t->currentKind < UNIT_MAX && !sTattleSwapped[t->currentKind] &&
            battleGetUnitMonosiriPtr(t->currentKind)->tattleBtlTag != NULL && !battleCheckUnitMonosiriFlag(t)) {
            sTattleSwapped[t->currentKind] = 1;
            printf("[versus] Goombella back in to Tattle kind %d\n", (int)t->currentKind);
            fflush(stdout);
            memset(o, 0, sizeof(*o));
            o->type = 5;
            o->operation = 0;
            o->partyKind = goombella;
            o->score = 1;
            sPartnerUseless = 0;
            return 1;
        }
    }
    return 0;
}

/* Tests (sAnyFoe): neither Mario nor the partner out has a move that hurts (a Glitz Pit team of Bristles: jumps,
 * the hammer and Goombella's Headbonk all countered; the fight ran to the turn cap): the next partner joined, in
 * the partner menu's id order, takes the field; each that can't either is passed over the same way. Each is tried
 * once a battle: with every one tried, none again (a Cleft before a Pale Piranha, top-spiky, at win_00, the FP
 * spent: Mario's turns went on swapping partners for ever, 16 harmless commands to each Run Away, and the walk met
 * them four times; storyhands_39b's Game Over) */
static int usefulPartner(BattleWork* wp, BattleUnit* unit, Option* o) {
    BattleUnit* party = BattleGetPartnerPtr(wp, unit);
    PouchData* pouch = pouchGetPtr();
    int cur = 0, id, k;
    if (!sAnyFoe || !sPartnerUseless || unit->currentKind != UNIT_MARIO || party == NULL || party->currentHp <= 0) {
        return 0;
    }
    for (id = 1; id <= PARTNER_MSMOWZ; id++) {
        if (BattleTransPartyIdToUnitKind(id) == party->currentKind) {
            cur = id;
        }
    }
    sUsefulTried |= 1u << cur;
    for (k = 1; k < PARTNER_MSMOWZ; k++) {
        id = (cur + k - 1) % PARTNER_MSMOWZ + 1;
        if (!(sUsefulTried & (1u << id)) && (pouch->partyData[id].flags & POUCH_PARTY_FLAG_JOINED) &&
            pouch->partyData[id].currentHP > 0 && BattleTransPartyIdToUnitKind(id) != party->currentKind) {
            memset(o, 0, sizeof(*o));
            o->type = 5;
            o->operation = 0;
            o->partyKind = BattleTransPartyIdToUnitKind(id);
            o->score = 1;
            sPartnerUseless = 0;
            return 1;
        }
    }
    sUsefulSpent = 1;
    return 0;
}

/* Tests (sAnyFoe): behind a barrier its summons hold (Sir Grodus's four Grodus X) with nothing out that hits every
 * foe (the bag's one Thunder Rage spent: lab_boss_rush2_play, Goombella's moves all single, 200 turns of Grodus X
 * killed one at a time and called again): the next partner joined not tried yet this battle takes the field, until
 * one has such a move (judge's +5000) or every one has been tried */
static int hitAllPartner(BattleWork* wp, BattleUnit* unit, Option* o) {
    BattleUnit* party = BattleGetPartnerPtr(wp, unit);
    PouchData* pouch = pouchGetPtr();
    int cur = 0, id, k;
    if (!sAnyFoe || !sPartnerNoHitAll || unit->currentKind != UNIT_MARIO || party == NULL || party->currentHp <= 0 ||
        foeBehindBarrier(wp) != BARRIER_HIT_ALL) {
        return 0;
    }
    for (id = 1; id <= PARTNER_MSMOWZ; id++) {
        if (BattleTransPartyIdToUnitKind(id) == party->currentKind) {
            cur = id;
        }
    }
    sHitAllTried |= 1u << cur;
    for (k = 1; k < PARTNER_MSMOWZ; k++) {
        id = (cur + k - 1) % PARTNER_MSMOWZ + 1;
        if (!(sHitAllTried & (1u << id)) && (pouch->partyData[id].flags & POUCH_PARTY_FLAG_JOINED) &&
            pouch->partyData[id].currentHP > 0) {
            memset(o, 0, sizeof(*o));
            o->type = 5;
            o->operation = 0;
            o->partyKind = BattleTransPartyIdToUnitKind(id);
            o->score = 1;
            sPartnerNoHitAll = 0;
            printf("[versus] the computer: a partner who may hit every foe (party %d)\n", id);
            fflush(stdout);
            return 1;
        }
    }
    return 0;
}

/* Tactics' Charge (the Charge or Charge P badge): worth it when no hit now
 * would win and the charge isn't high already; the next move does the more */
static int charge(BattleUnit* unit, int bestScore, Option* o) {
    BattleWeapon* weapon = unit->currentKind == UNIT_MARIO ? &badgeWeapon_Charge : &badgeWeapon_ChargeP;
    int v;
    if (!unit->badgesEquipped.Charge || (unit->attributeFlags & UNIT_ATTR_VEILED) || unit->chargeStrength >= 4 ||
        bestScore >= 400 || !BtlUnit_CheckWeaponCost(unit, weapon) || !chance(kChargePct[sSkill])) {
        return 0;
    }
    if (unit->currentKind == UNIT_MARIO && BtlUnit_GetFp(unit) - BtlUnit_GetWeaponCost(unit, weapon) < 2) {
        return 0; /* (FP left for a move to follow it) */
    }
    /* (+2 a badge to the next move, a jump's two hits: against what the best move does now, so it
     * charges when its hits are weak, against high defence) */
    v = 2 * unit->badgesEquipped.Charge * (unit->chargeStrength > 0 ? 11 : 22) -
        BtlUnit_GetWeaponCost(unit, weapon) * (sSkill == PORT_VERSUS_HARD ? 4 : 6);
    if (v <= bestScore) {
        return 0;
    }
    memset(o, 0, sizeof(*o));
    o->type = 5;
    o->operation = 1;
    o->score = v;
    return 1;
}

static BattleCursor* cursorFor(BattleCommand* cmd, int type) {
    switch (type) {
        case 0:
            return &cmd->cursor[2];
        case 1:
            return &cmd->cursor[3];
        case 2:
            return &cmd->cursor[11];
        case 4:
            return &cmd->cursor[7];
        case PORT_BROS_ACT_TYPE:
            return &cmd->cursor[5]; /* (the Bros. list's: battle_seq_command.c's type 7) */
        default:
            return &cmd->cursor[4];
    }
}

/* whatever menus are up put away, as their own steps do */
static void closeMenus(BattleWork* wp) {
    BattleCommand* cmd = &wp->commandMenu;
    if (cmd->flags & CMD_MENU_FLAG_ACT) {
        BattleCommandDisplay_ActMenuEnd(wp);
    }
    if (cmd->flags & CMD_MENU_FLAG_WEAPON_SELECT) {
        BattleCommandDisplay_WeaponSelectMenuEnd(wp);
    }
    if (cmd->flags & CMD_MENU_FLAG_MULTI_ITEM) {
        BattleCommandDisplay_MultiItemMenuEnd(wp);
    }
    if (cmd->flags & CMD_MENU_FLAG_OPERATION) {
        BattleCommandDisplay_OperationMenuEnd(wp);
    }
    if (cmd->flags & CMD_MENU_FLAG_CHANGE_PARTY) {
        BattleCommandDisplay_ChangePartySelectMenuEnd(wp);
    }
    if (cmd->flags & CMD_MENU_FLAG_TARGET_SELECT) {
        BattleCommandDisplay_TargetSelectMenuEnd(wp);
    }
    if (cmd->flags & CMD_MENU_FLAG_PROTECT_PARTNER) {
        BattleCommandDisplay_ProtectPartnerSelectMenuEnd(wp);
    }
    cmd->flags &= ~(CMD_MENU_FLAG_ACT | CMD_MENU_FLAG_WEAPON_SELECT | CMD_MENU_FLAG_MULTI_ITEM | CMD_MENU_FLAG_OPERATION |
                    CMD_MENU_FLAG_CHANGE_PARTY | CMD_MENU_FLAG_TARGET_SELECT | CMD_MENU_FLAG_PROTECT_PARTNER);
    BattleAcHelpSetDispType(0);
}

/* the pick in the menu's place, and its last step next (state 29: the attack set) */
static void decide(BattleWork* wp, BattleUnit* unit, const Option* o) {
    BattleCommand* cmd = &wp->commandMenu;
    closeMenus(wp);
    cmd->cancelled = 0;
    cmd->actType = o->type;
    if (o->type == 13) {
        /* (a lesson's End Lesson: no weapon, no target) */
    } else if (o->type == 5) {
        cmd->operationType = o->operation;
        cmd->partyKind = o->partyKind;
    } else {
        BattleCursor* cursor = cursorFor(cmd, o->type);
        cmd->weapon[0] = o->w;
        /* (the move's action command help, as the menu sets it at its pick (battle_seq_command.c's state 10): a
           move whose script never sets it showed the last one picked, online_guest_battle_mash) */
        BattleAcHelpSetHelp(o->w.weapon != NULL ? o->w.weapon->acHelpMsg : NULL);
        cursor->absPos = 0;
        cursor->relPos = 0;
        cursor->count = 1;
        sample(wp, unit, o->w.weapon);
        wp->weaponTargets = sTargets;
        wp->weaponTargets.currentTarget = (s8)(o->target < sTargets.numTargets ? o->target : 0);
        if (!(o->w.weapon->targetClassFlags & TARGET_CLASS_SINGLE) &&
            (o->w.weapon->targetPropertyFlags & (TARGET_PROP_START_OWN_SIDE | TARGET_PROP_START_OPPOSING_SIDE))) {
            /* a move on all at once (Clock Out, a Fire Flower): from where the menu starts it
             * (_btlcmd_SelectWeaponDecide), as the attack hits from there to the list's end:
             * the last of its own side, or the first of the other */
            int i, sel = -1;
            for (i = 0; i < sTargets.numTargets; i++) {
                BattleUnitPart* part;
                BattleUnit* t = targetUnit(wp, i, &part);
                if (t == NULL) {
                    continue;
                }
                if (o->w.weapon->targetPropertyFlags & TARGET_PROP_START_OWN_SIDE) {
                    if (ownSide(unit, t)) {
                        sel = i;
                    }
                } else if (!ownSide(unit, t)) {
                    sel = i;
                    break;
                }
            }
            if (sel >= 0) {
                wp->weaponTargets.currentTarget = (s8)sel;
            }
        }
    }
    sSac = o->type == 4 ? o->special : -1;
    sFireDrive = o->type == 1 && o->w.weapon == (BattleWeapon*)itemDataTable[ITEM_FIRE_DRIVE].battle_params;
    if (sSac >= 0) {
        sacBegins();
    }
    wp->flags |= BATTLE_FLAG_ACT_DECIDED;
    cmd->state = 29;
}

/* Defend (Appeal while its Star Power isn't full), when nothing else will do */
static void fallback(Option* o) {
    const PouchData* pouch = pouchGetPtr();
    memset(o, 0, sizeof(*o));
    o->type = 5;
    o->operation = pouch->starPowersObtained != 0 && pouchGetAP() < pouch->maximumSP ? 5 : 6;
}

/* tests (sAnyFoe): a foe behind a barrier (foeBehindBarrier) and the Star Power short of the cheapest Star Power
 * Mario has (Earth Tremor's 2): Appeal, Mario or the partner, as a player would, rather than hits that bounce off
 * (PM64's Bowser raised his Star Rod a fifth time once four Earth Tremors had spent the gauge, and won) */
static int appealForBarrier(BattleWork* wp, BattleUnit* unit, Option* o) {
    const PouchData* pouch = pouchGetPtr();
    static const int kBreakers[3] = {1, 4, 7}; /* (judgeSpecial's: Earth Tremor, Art Attack, Supernova hit the foes) */
    int k, i, cheapest = -1;
    if (!sAnyFoe || unit->alliance != 0 || pouch->starPowersObtained == 0 ||
        foeBehindBarrier(wp) != BARRIER_STAR_POWER || portPm64StarBeamLearned()) {
        return 0; /* (the Star Beam costs nothing: no Appeal for it) */
    }
    for (k = 0; k < 3; k++) {
        i = kBreakers[k];
        if ((pouch->starPowersObtained & (1 << i)) && superActionTable[i] != NULL &&
            (cheapest < 0 || superActionTable[i]->baseSpCost < cheapest)) {
            cheapest = superActionTable[i]->baseSpCost;
        }
    }
    if (cheapest < 0 || pouchGetAP() >= cheapest * 100 || pouchGetAP() >= pouch->maximumSP) {
        return 0;
    }
    memset(o, 0, sizeof(*o));
    o->type = 5;
    o->operation = 5;
    return 1;
}

static const char* pickName(const Option* o) {
    if (o->type == 5) {
        return o->operation == 0 ? "another partner" : o->operation == 1 ? "Charge" : o->operation == 5 ? "Appeal" : "Defend";
    }
    return o->w.weapon->name != NULL ? o->w.weapon->name : "an item";
}

/* tests ($TTYD_AUTO_PICK, the auto battler's): Mario's first commands of each battle given in order, one each,
 * before it judges anything: "item:ID" (the bag's item ID, on its first target), "special:N" (superActionTable's
 * Star Power N, when it is had and affordable), "spirit:N" (Star Spirit N's power, port/pm64_spirits.h), "starbeam"
 * (the Star Beam, or the Peach Beam once it has become that), "spring" (the Spring Jump, the Ultra Boots had), "run" (Tactics:
 * Run Away), "defend"; a pick that can't be made is passed over. Then the auto battler's own choices. */
static int sForcedNext; /* the next of the list (portVersusCpuAutoReset: each battle from its first) */

static int forcedPick(BattleWork* wp, BattleUnit* unit, Option* o) {
    const char* list = getenv("TTYD_AUTO_PICK");
    const char* p = list;
    char want[32];
    size_t len;
    int k, i;
    if (!sAnyFoe || list == NULL || unit->currentKind != UNIT_MARIO || unit->alliance != 0) {
        return 0;
    }
    for (k = 0; k < sForcedNext && p != NULL; k++) {
        p = strchr(p, ',');
        p = p != NULL ? p + 1 : NULL;
    }
    if (p == NULL || *p == '\0') {
        return 0;
    }
    len = strchr(p, ',') != NULL ? (size_t)(strchr(p, ',') - p) : strlen(p);
    snprintf(want, sizeof(want), "%.*s", (int)(len < sizeof(want) ? len : sizeof(want) - 1), p);
    sForcedNext++;
    memset(o, 0, sizeof(*o));
    if (strcmp(want, "run") == 0 || strcmp(want, "defend") == 0) {
        o->type = 5;
        o->operation = want[0] == 'r' ? 3 : 6;
        return 1;
    }
    sCount = 0;
    if (strncmp(want, "item:", 5) == 0) {
        const int id = (int)strtol(want + 5, NULL, 0);
        PouchData* pouch = pouchGetPtr();
        for (i = 0; i < 20 && sCount == 0; i++) {
            if (pouch->heldItems[i] == id && id > 0 && itemDataTable[id].battle_params != NULL) {
                addWeapon(2, itemDataTable[id].battle_params, id, i);
            }
        }
    } else if (strncmp(want, "special:", 8) == 0) {
        const int n = atoi(want + 8);
        PouchData* pouch = pouchGetPtr();
        if (n >= 0 && n < 8 && (pouch->starPowersObtained & (1 << n)) && superActionTable[n] != NULL &&
            pouchGetAP() >= superActionTable[n]->baseSpCost * 100) {
            addWeapon(4, superActionTable[n], 0, -1);
            sOptions[0].special = n;
        }
    } else if (strncmp(want, "spirit:", 7) == 0) {
        /* a Star Spirit's power (port/pm64_spirits.h), when learned and affordable */
        const int n = atoi(want + 7);
        BattleWeapon* w = (BattleWeapon*)portPm64SpiritWeapon(n);
        if (w != NULL && portPm64SpiritLearned(n) && pouchGetAP() >= w->baseSpCost * 100) {
            addWeapon(4, w, 0, -1);
            if (sCount > 0) {
                sOptions[0].special = -1; /* (no Crystal Star move's command to play) */
            }
        }
    } else if (strcmp(want, "starbeam") == 0) {
        /* the Star Beam, or this battle's Peach Beam (port/pm64_spirits.h), when learned */
        BattleWeapon* w = (BattleWeapon*)portPm64BeamWeapon(portPm64PeachBeamNow() ? PM64_BEAM_PEACH : PM64_BEAM_STAR);
        if (w != NULL && portPm64StarBeamLearned() && pouchGetAP() >= w->baseSpCost * 100) {
            addWeapon(4, w, 0, -1);
            if (sCount > 0) {
                sOptions[0].special = -1;
            }
        }
    } else if (strcmp(want, "spring") == 0 && pouchGetPtr()->jumpLevel >= 3) {
        addWeapon(0, &marioWeapon_JyabaraJump, 0, -1);
    }
    if (sCount == 0 || sample(wp, unit, sOptions[0].w.weapon) <= 0) {
        printf("[versus] the computer: the forced pick %s can't be made\n", want);
        fflush(stdout);
        return 0;
    }
    *o = sOptions[0];
    o->target = 0;
    printf("[versus] the computer: %s, as $TTYD_AUTO_PICK asks\n", want);
    fflush(stdout);
    return 1;
}

int portVersusCpuCommand(BattleWork* wp, BattleUnit* unit) {
    static Option sPick;
    int i, best = -1, usable = 0;
    if (wp->commandMenu.state != 2 && sPlanOnly) {
        return 0; /* (the hands' plan: made only at the act ring; the menus elsewhere are theirs) */
    }
    if (wp->commandMenu.state != 2) {
        /* The menu somewhere the computer doesn't choose from: an error message
         * or an audience's item ends by itself. Anything that doesn't, a while
         * on, ends in Defend (in a Double Dip, the rest passed, as its cancel
         * does), so its turn always ends. */
        if (++sStuck < STUCK_FRAMES) {
            return 0;
        }
        printf("[versus] the computer: the menu stuck in state %d; Defend\n", (int)wp->commandMenu.state);
        fflush(stdout);
        sStuck = 0;
        if ((s8)(u8)unit->moveState >= 5 && (s8)(u8)unit->moveState <= 9) {
            closeMenus(wp);
            wp->commandMenu.cancelled = 1;
            wp->flags |= BATTLE_FLAG_ACT_DECIDED;
            wp->commandMenu.state = 29;
            return 1;
        }
        memset(&sPick, 0, sizeof(sPick));
        sPick.type = 5;
        sPick.operation = 6;
        decide(wp, unit, &sPick);
        return 1;
    }
    if (++sThink < kThinkFrames[sSkill]) {
        return 0; /* (the menu up a moment first, as a player's would be) */
    }
    if (forcedPick(wp, unit, &sPick)) {
        decide(wp, unit, &sPick);
        return 1;
    }
    if (sAnyFoe && unit->alliance == 0 && unit->currentKind == UNIT_MARIO && portStateSyncSharedBattle() &&
        portStateSyncBattleSelf() == 0 && portStateSyncBattlePlayers() >= 2) {
        /* (tests, a shared battle: the partner's commands are its player's, picked in that game, so this game never
           judged them and usefulPartner never fired: Mario jumped on the Glitz Pit's Bristles and Yoshi gulped at
           them, both harmless, to the harmless run's Run Away (46_super_hammer online; solo the partner changed).
           Her moves judged here too, as her own command would, before Mario's list) */
        BattleUnit* party = BattleGetPartnerPtr(wp, unit);
        if (party != NULL && party->currentHp > 0) {
            int k, hurts = 0;
            listOptions(wp, party);
            for (k = 0; k < sCount; k++) {
                judge(wp, party, &sOptions[k]);
                hurts |= sOptions[k].hurts && sOptions[k].score > 1;
            }
            if (sPartnerUseless != !hurts) {
                printf("[versus] the computer: the partner (played in another game) %s\n",
                       hurts ? "has a move that hurts" : "has nothing that hurts: another may come in");
                fflush(stdout);
            }
            sPartnerUseless = !hurts;
        }
    }
    if (getenv("TTYD_VERSUS_CPU_LOG") != NULL) {
        printf("[versus]   listing unit %d (kind %d, active %d, the game's partner %d)\n", (int)unit->unitId,
               (int)unit->currentKind, (int)wp->activeUnitId,
               BattleGetPartyPtr(wp) != NULL ? (int)BattleGetPartyPtr(wp)->unitId : -1);
        fflush(stdout);
    }
    listOptions(wp, unit);
    for (i = 0; i < sCount; i++) {
        judge(wp, unit, &sOptions[i]);
        if (getenv("TTYD_VERSUS_CPU_LOG") != NULL) {
            /* (every option the computer weighed, for a fight that never ends) */
            printf("[versus]   option %s (type %d): score %d\n", pickName(&sOptions[i]), sOptions[i].type,
                   sOptions[i].score);
        }
        if (sOptions[i].score > 0) {
            usable++;
            if (best < 0 || sOptions[i].score > sOptions[best].score) {
                best = i;
            }
        }
    }
    if (sAnyFoe && sBoost > 1 && unit->alliance == 0 && (best < 0 || sOptions[best].score <= 1)) {
        /* (tests' god mode: nothing hurts but a move short of FP (Yoshi's Gulp, the one thing that hurts the Iron
           Clefts, cost 4 of a level-2 Mario's 5: the first Gulp, then Run Away for ever, bossmodes2_pit_pad):
           Mario's FP topped up, as god mode keeps his HP, and those moves weighed again) */
        BattleUnit* mario = BattleGetMarioPtr(wp);
        int short_ = 0;
        for (i = 0; i < sCount; i++) {
            short_ |= sOptions[i].unaffordable;
        }
        if (short_ && mario != NULL && mario->currentFp < mario->maxFp) {
            printf("[versus] the computer: god mode tops up FP %d -> %d (a move short of it)\n", (int)mario->currentFp,
                   (int)mario->maxFp);
            fflush(stdout);
            mario->currentFp = mario->maxFp;
            for (i = 0; i < sCount; i++) {
                if (!sOptions[i].unaffordable) {
                    continue;
                }
                judge(wp, unit, &sOptions[i]);
                if (sOptions[i].score > 0) {
                    usable++;
                    if (best < 0 || sOptions[i].score > sOptions[best].score) {
                        best = i;
                    }
                }
            }
        }
    }
    if (sAnyFoe && sNoItems && unit->alliance == 0 &&
        (best < 0 || sOptions[best].score <= 1 ||
         (sOptions[best].score < 5000 && foeBehindBarrier(wp) == BARRIER_HIT_ALL))) {
        /* (tests: attacks only, yet none of them hurts (a Paper Tower floor's spiky Frost Piranhas behind a Dry
         * Bones' pile, which the hammer stops at): the bag's items too, this command. So too behind a barrier
         * its summons hold, with no move that hits them all: a Thunder Rage or Fire Flower from the bag) */
        const int first = sCount;
        listItems(unit);
        for (i = first; i < sCount; i++) {
            judge(wp, unit, &sOptions[i]);
            if (sOptions[i].score > 1) {
                usable++;
                if (best < 0 || sOptions[i].score > sOptions[best].score) {
                    best = i;
                }
            }
        }
    }
    if (best >= 0 && usable > 1 && chance(kRandomPct[sSkill])) {
        int k = (int)(next() % (unsigned)usable);
        for (i = 0; i < sCount; i++) {
            if (sOptions[i].score > 0 && k-- == 0) {
                best = i;
                break;
            }
        }
    }
    if (sAnyFoe && unit->alliance == 0 && unit->currentKind != UNIT_MARIO) {
        /* (usefulPartner, Mario's next command: nothing of hers hurts a foe. A move for her own side doesn't count:
         * against Jr. Troopa's spiked flying form Goombella's Rally Wink scored 44, so she stayed out for good, every
         * extra turn a jump onto his spikes, and his later forms never came: pm64_boss_handoff_jr_troopa) */
        int k, hurts = 0;
        for (k = 0; k < sCount; k++) {
            hurts |= sOptions[k].hurts && sOptions[k].score > 1;
        }
        sPartnerUseless = !hurts;
        if (foeBehindBarrier(wp) == BARRIER_HIT_ALL) {
            /* (hitAllPartner, Mario's next command: nothing of hers hits every foe) */
            int all = 0;
            for (k = 0; k < sCount; k++) {
                all |= sOptions[k].score >= 5000;
            }
            sPartnerNoHitAll = !all;
        }
    }
    sLastBest = best >= 0 ? sOptions[best].score : 0;
    if (extraChange(wp, unit, &sPick)) {
        /* (tests: $TTYD_AUTO_EXTRA_CHANGE, an extra's first turn: Change Partner) */
    } else if ((best < 0 || sOptions[best].score <= 1) && appealForBarrier(wp, unit, &sPick)) {
        /* (tests: a barrier only a Star Power breaks, none affordable, nothing better: Appeal for it) */
    } else if ((best < 0 || sOptions[best].score < 400) && changePartner(wp, unit, &sPick)) {
        /* (the partner down and no win in sight: another partner first) */
    } else if ((best < 0 || sOptions[best].score < 400) && tattlePartner(wp, unit, &sPick)) {
        /* (tests: an enemy not tattled yet: Goombella back in for it) */
    } else if ((best < 0 || sOptions[best].score < 5000) && hitAllPartner(wp, unit, &sPick)) {
        /* (tests: a barrier its summons hold, nothing out hits them all: a partner that may) */
    } else if ((best < 0 || sOptions[best].score <= 1) && usefulPartner(wp, unit, &sPick)) {
        /* (tests: nothing either of them has hurts: another partner) */
    } else if (charge(unit, best >= 0 ? sOptions[best].score : 0, &sPick)) {
        /* (a Charge first: no hit now worth more) */
    } else if (best >= 0) {
        sPick = sOptions[best];
    } else if (sAnyFoe && sCount > 0 && sOptions[0].w.weapon != NULL && sample(wp, unit, sOptions[0].w.weapon) > 0) {
        sPick = sOptions[0]; /* (tests: nothing scores, a lesson's one move: the first move on the first target,
                              * rather than a Defend the menu may not even offer) */
        sPick.target = 0;
    } else {
        fallback(&sPick);
    }
    printf("[versus] the computer: %s (item %d, score %d)", pickName(&sPick), sPick.type == 2 ? sPick.w.itemId : 0,
           sPick.score);
    if (sAnyFoe && sPick.type != 5 && sPick.w.weapon != NULL && (sPick.w.weapon->targetClassFlags & TARGET_CLASS_SINGLE) &&
        sample(wp, unit, sPick.w.weapon) > sPick.target) {
        /* (tests: on whom, and their HP: a fight that never ends shows what each hit was for) */
        BattleUnitPart* part;
        const BattleUnit* t = targetUnit(wp, sPick.target, &part);
        if (t != NULL) {
            printf(" on kind %d hp %d/%d", (int)t->currentKind, (int)t->currentHp, (int)t->maxHp);
        }
    }
    printf("\n");
    fflush(stdout);
    if (sPlanOnly) {
        sPlanPick = sPick; /* (the hands enter it: portVersusCpuPlanAuto) */
        sPlanned = 1;
        return 1;
    }
    decide(wp, unit, &sPick);
    return 1;
}

void portVersusCpuAutoHeal(int percent) {
    sHealFirst = percent > 0 ? percent : 0;
}

void portVersusCpuAutoBoost(int boost) {
    sBoost = boost > 1 ? boost : 1;
}

int portVersusCpuLectureEnd(BattleWork* wp, BattleUnit* unit) {
    Option o;
    memset(&o, 0, sizeof(o));
    o.type = 13; /* the menu's "End Lesson" (_btlcmd_SetAttackEvent: btldefaultevt_LectureEnd) */
    printf("[versus] the computer: End Lesson\n");
    fflush(stdout);
    decide(wp, unit, &o);
    return 1;
}

int portVersusCpuEscape(BattleWork* wp, BattleUnit* unit) {
    Option o;
    memset(&o, 0, sizeof(o));
    o.type = 5;
    o.operation = 3; /* Tactics: Run Away (_btlcmd_SetAttackEvent's btldefaultevt_Escape) */
    printf("[versus] the computer: Run Away\n");
    fflush(stdout);
    decide(wp, unit, &o);
    return 1;
}

int portVersusCpuDefend(BattleWork* wp, BattleUnit* unit) {
    Option o;
    memset(&o, 0, sizeof(o));
    o.type = 5;
    o.operation = 6; /* Tactics: Defend */
    decide(wp, unit, &o);
    return 1;
}

void portVersusCpuAutoReset(void) {
    sForcedNext = 0;
    memset(sMemory, 0, sizeof(sMemory));
    sLastTarget = NULL;
    sHarmless = 0;
    sPartnerNoHitAll = 0;
    sHitAllTried = 0;
    sUsefulTried = 0;
    sUsefulSpent = 0;
}

int portVersusCpuAutoHarmless(void) {
    return sHarmless;
}

int portVersusCpuAutoPartnersSpent(void) {
    return sUsefulSpent;
}

int portVersusCpuCommandAuto(BattleWork* wp, BattleUnit* unit, int items) {
    const int keptSkill = sSkill;
    int r;
    if (sThink == 0) {
        /* a target left alone a few commands is tried again: what shielded it may be gone (Grodus's barrier
         * stands only while all four Grodus X do, and he calls new ones: left out for good, the fight went on
         * killing Grodus X for ever) */
        int i;
        for (i = 0; i < AUTO_MEMORY; i++) {
            if (sMemory[i].unit != NULL && sMemory[i].misses >= 2 && ++sMemory[i].rest >= 4) {
                sMemory[i].misses = 1;
                sMemory[i].rest = 0;
            }
        }
    }
    if (sLastTarget != NULL && sThink == 0) {
        /* what the last hit did (once per command: its first frame) */
        int i, alive = 0;
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            alive |= wp->units[i] == sLastTarget;
        }
        if (alive) {
            autoRemember(sLastTarget, sLastTarget->currentHp >= sLastTargetHp);
        }
        sLastTarget = NULL;
    }
    sSkill = PORT_VERSUS_HARD;
    sAnyFoe = 1;
    sNoItems = !items;
    sLastBest = -1;
    r = portVersusCpuCommand(wp, unit);
    sAnyFoe = 0;
    sNoItems = 0;
    sSkill = keptSkill;
    if (r && sLastBest >= 0) {
        /* (a choice made this frame: a hit that hurts somewhere ends the run of harmless commands; a partner
         * swapped in counts as harmless until the new one has something that hurts) */
        sHarmless = sLastBest <= 1 ? sHarmless + 1 : 0;
    }
    if (r && sPlanOnly) {
        /* (the hands' plan: its target from the plan, the menu not there yet) */
        if (sPlanned && sPlanPick.type != 5 && sPlanPick.type != 13 && sPlanPick.w.weapon != NULL &&
            sample(wp, unit, sPlanPick.w.weapon) > 0) {
            BattleUnitPart* part;
            BattleUnit* u = targetUnit(wp, sPlanPick.target < sTargets.numTargets ? sPlanPick.target : 0, &part);
            if (u != NULL && u->alliance == 1) {
                sLastTarget = u;
                sLastTargetHp = u->currentHp;
            }
        }
    } else if (r && wp->commandMenu.actType != 5 && wp->weaponTargets.numTargets > 0) {
        const BattleWorkTarget* t =
            &wp->weaponTargets.targets[wp->weaponTargets.targetIndices[wp->weaponTargets.currentTarget]];
        BattleUnit* u = BattleGetUnitPtr(wp, t->unitIdx);
        if (u != NULL && u->alliance == 1) {
            sLastTarget = u;
            sLastTargetHp = u->currentHp;
            printf("[versus] the computer's target: kind %d (hp %d/%d)\n", (int)u->currentKind, (int)u->currentHp,
                   (int)u->maxHp);
            fflush(stdout);
        }
    }
    return r;
}

int portVersusCpuPlanAuto(BattleWork* wp, BattleUnit* unit, int items, PortVersusPlan* out) {
    int r;
    sPlanOnly = 1;
    sPlanned = 0;
    r = portVersusCpuCommandAuto(wp, unit, items);
    sPlanOnly = 0;
    if (!r || !sPlanned) {
        return 0;
    }
    /* (a Star Power planned: its game is then portVersusCpuSacPad's to play, as after decide) */
    sSac = sPlanPick.type == 4 ? sPlanPick.special : -1;
    if (sSac >= 0) {
        sacBegins();
    }
    memset(out, 0, sizeof(*out));
    out->type = sPlanPick.type;
    out->weapon = sPlanPick.w.weapon;
    out->itemId = sPlanPick.w.itemId;
    out->operation = sPlanPick.operation;
    out->partyKind = sPlanPick.partyKind;
    out->name = pickName(&sPlanPick);
    out->targetUnit = -1;
    out->targetPart = -1;
    if (sPlanPick.type != 5 && sPlanPick.type != 13 && sPlanPick.w.weapon != NULL &&
        (sPlanPick.w.weapon->targetClassFlags & TARGET_CLASS_SINGLE) && sample(wp, unit, sPlanPick.w.weapon) > 0) {
        const int i = sPlanPick.target < sTargets.numTargets ? sPlanPick.target : 0;
        const BattleWorkTarget* t = &sTargets.targets[sTargets.targetIndices[i]];
        out->targetUnit = t->unitIdx;
        out->targetPart = t->partIdx;
    }
    return 1;
}

void portVersusCpuDecidePlan(BattleWork* wp, BattleUnit* unit) {
    decide(wp, unit, &sPlanPick);
}

int portVersusCpuGuard(BattleUnit* unit, BattleWeapon* weapon) {
    if (unit->currentHp <= 0 || BtlUnit_CheckStatus(unit, STATUS_SLEEP) || BtlUnit_CheckStatus(unit, STATUS_STOP) ||
        BtlUnit_CheckStatus(unit, STATUS_FREEZE) || BtlUnit_CheckStatus(unit, STATUS_INSTANT_KILL)) {
        return 2;
    }
    if (!chance(kGuardPct[sSkill])) {
        return 2; /* no guard */
    }
    if (weapon != NULL && weapon->superguardsAllowed && chance(kSuperPct[sSkill] * 100 / kGuardPct[sSkill])) {
        return 5; /* a Superguard */
    }
    return 4; /* a guard */
}

void portVersusCpuActionCommand(void) {
    sAcGood = chance(kAcPct[sSkill]);
}

int portVersusCpuActionGood(void) {
    return sAcGood;
}
