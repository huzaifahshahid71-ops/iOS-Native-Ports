/* The Switch remake's rule changes and the players' rule wishes
 * (port/include/port/rules.h): every one its own setting, off by default.
 * Where the remake's exact numbers aren't published, the values here are
 * judged to its feel and noted. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "port/rules.h"
#include "port/ui_kit.h"
#include "port/labs.h"
#include "port/crowd.h"
#include <dolphin/pad.h>
#include "port/gameplus.h"
#include "port/settings.h"
#include "port/practice_more.h"
#include "port/practice_jump.h"
#include "port/mode_lending.h"
#include "port/tutorials.h"
#include "mario/mario_pouch.h"
#include "data/item_data.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "evt/evt_badgeshop.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "battle/battle_item_data.h"
#include "battle/battle_database_common.h"
#include "driver/npcdrv.h"
#include <string.h>
#include "battle/battle_seq_command.h"
#include "battle/battle_mario.h"
#include "statuswindow.h"
#include "pmario_sound.h"
#include <dolphin/vi.h>
#include "battle/battle_sub.h"
#include "battle/battle_audience.h"
#include "battle/battle_disp.h"
#include "battle/battle_status_effect.h"
#include "driver/dispdrv.h"
#include "manager/fontmgr.h"
#include "manager/evtmgr_cmd.h"
#include "port/platform.h"
#include "system.h"
#include "driver/animdrv.h"
#include <dolphin/mtx.h>
#include "battle/battle_information.h"
#include "driver/camdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "evt/evt_cmd.h"
#include "eff/eff_small_star.h"
#include "port/statesync.h"
#include "port/master_quest.h"
#include "port/versus.h"
#include "port/toggles.h"
#include "port/tr.h"
#include "port/battle_order.h"

static const struct {
    const char* key;
    int def, min, max;
} kRules[] = {
    /* the remake's item and badge data */
    {"rules_sleepy_sheep", 0, 0, 1},  /* Sleepy Sheep: 3 turns of sleep (was 5) */
    {"rules_power_lift", 0, 0, 1},    /* Power Lift: 4 arrows a point (was 5) */
    {"rules_sweet_treat", 0, 0, 1},   /* Sweet Treat: 2 Poison Mushrooms (was 3) */
    {"rules_mystery_box", 0, 0, 1},   /* Mystery: the remake's pool, better after chapter 4 */
    {"rules_lottery", 0, 0, 1},       /* the lottery's first prizes swapped (Lucky Day first) */
    {"rules_pit_shop", 0, 0, 1},      /* Charlieton in the Pit: Ultra Shroom and Jammin' Jelly too */
    {"rules_trouble_coins", 0, 0, 1}, /* a Trouble's 20-coin reward is 30 */
    {"rules_boss_coins", 0, 0, 1},    /* bosses pay 50/100/200 coins (Bonetail 999) */
    {"rules_flee_coins", 0, 0, 1},    /* running away drops no coins */
    {"rules_hazard_pierce", 0, 0, 1}, /* stage hazards go through defense */
    {"rules_deep_sleep", 0, 0, 1},    /* a hit wakes a sleeper 20 % of the time (was 50 %) */
    /* the remake's enemy rules */
    {"rules_bomb_no_sp", 0, 0, 1},       /* a Bob-omb that blows up (not knocked out) gives no Star Points */
    {"rules_buzzy_blast", 0, 0, 1},      /* Buzzies and Spike Tops are immune to explosions */
    {"rules_flower_fuzzy", 0, 0, 1},     /* Flower Fuzzies go for Mario (his FP) only */
    {"rules_bandit_returns", 0, 0, 1},   /* what a Bandit stole comes back when the battle ends */
    {"rules_spider_strike", 0, 0, 1},    /* Piders and Arantulas easier to First Strike */
    {"rules_swoopula_swoop", 0, 0, 1},   /* Swoopulas also Swoop: a plain hit, no drain */
    {"rules_chomp_still", 0, 0, 1},      /* Chain Chomps stop hopping while a jump is aimed at them */
    /* the battle screen's information (output only) */
    {"battle_fp_preview", 0, 0, 1},  /* the FP gauge blinks over a move that costs FP */
    {"battle_sp_grey", 0, 0, 1},     /* Special greyed when no Special is affordable */
    {"spring_jump_cue", 0, 0, 1},    /* a sound as Spring Jump's timing window opens */
    {"battle_immune_cross", 0, 0, 1}, /* statuses the target can't take crossed out over it */
    {"rules_audience_pause", 0, 0, 1}, /* the battle menu waits while the audience throws */
    {"rules_sp_fill_wait", 0, 0, 1},   /* the enemy turn waits for the Star Power fill */
    {"rules_doopliss", 0, 0, 1},       /* Doopliss: easier Run Away, a Life Shroom in the chapter 4 fight */
    {"rules_doopliss_shed", 0, 0, 1},  /* Doopliss's surprise attack in the Twilight Trail shed takes 1 HP */
    {"rules_glitz_conditions", 0, 0, 1}, /* Glitz Pit: Iron Adonises want a partner move, Rawk Hawk nothing, no SP from the cake */
    {"rules_tremor_stagehand", 0, 0, 1}, /* a stagehand carries a helpless partner away from a quake */
    {"less_flashing", 0, 0, 1},        /* flash effects at a quarter of their strength */
    /* bosses */
    {"rules_retattle", 0, 0, 1}, /* a boss's second fight hides its HP until tattled again */
    /* players' wishes */
    {"balanced_badges", 0, 0, 1},    /* one Power Rush / Mega Rush counts, Charge to +5, Power Lift to +3 */
    {"no_stage_hazards", 0, 0, 1},   /* attacks never bring the scenery down or set off the stage's jets */
    {"no_audience_throws", 0, 0, 1}, /* the audience never throws anything */
    {"less_shake", 0, 0, 1},         /* screen shakes at a third of their size */
    {"spring_jump_standing", 0, 0, 1}, /* the Spring Jump only from standing, not out of a landing */
    {"auto_win_weak", 0, 0, 1},      /* touching a field enemy 10 levels below Mario wins at once */
    {"story_mode", 0, 0, 2},         /* battles play themselves (2: ordinary field fights won at once too) */
};

static int sDeclared;

void portRulesDeclare(void) {
    size_t i;
    if (sDeclared) {
        return;
    }
    sDeclared = 1;
    for (i = 0; i < sizeof(kRules) / sizeof(kRules[0]); i++) {
        portSettingsDeclare(kRules[i].key, kRules[i].def, kRules[i].min, kRules[i].max);
    }
}

static int on(const char* key) {
    return portGameplus(key) != 0;
}

/* tests ($TTYD_RULE_TRACE=1): port/include/port/rules.h */
int portRuleTracing(void) {
    static int sTrace = -1;
    if (sTrace < 0) {
        const char* v = getenv("TTYD_RULE_TRACE");
        sTrace = v != NULL && v[0] == '1';
    }
    return sTrace;
}

static int sTraceHeld;

void portRuleTraceHold(int hold) {
    sTraceHeld = hold != 0;
}

void portRuleTrace(const char* key, int isOn, const char* fmt, ...) {
    static struct {
        const char* key;
        int told[2];
    } sKeys[160];
    static int sKeyCount;
    char what[160];
    va_list ap;
    int i;
    if (!portRuleTracing() || key == NULL || sTraceHeld) {
        return;
    }
    isOn = isOn != 0;
    for (i = 0; i < sKeyCount && strcmp(sKeys[i].key, key) != 0; i++) {
    }
    if (i == sKeyCount) {
        if (sKeyCount == (int)(sizeof(sKeys) / sizeof(sKeys[0]))) {
            return;
        }
        sKeys[sKeyCount].key = key; /* (the callers' string literals) */
        sKeys[sKeyCount].told[0] = sKeys[sKeyCount].told[1] = 0;
        sKeyCount++;
    }
    if (sKeys[i].told[isOn] >= 4) {
        return;
    }
    sKeys[i].told[isOn]++;
    va_start(ap, fmt);
    vsnprintf(what, sizeof(what), fmt, ap);
    va_end(ap);
    printf("[rule] %s %s: %s\n", key, isOn ? "on" : "off", what);
    fflush(stdout);
}

static int crystalStars(void) {
    int i, n = 0;
    if (pouchGetPtr() == NULL) {
        return 0;
    }
    for (i = ITEM_DIAMOND_STAR; i <= ITEM_CRYSTAL_STAR; i++) {
        n += pouchCheckItem(i) != 0;
    }
    return n;
}

/* --- Remake item and badge data --- */

float portRulesPowerLiftStep(float step) {
    const int r = on("rules_power_lift");
    portRuleTrace("rules_power_lift", r, "a Power Lift arrow worth %.2f of a point", r ? 0.25f : step);
    return r ? 0.25f : step;
}

int portRulesSweetTreatPoisons(int count) {
    const int r = on("rules_sweet_treat");
    portRuleTrace("rules_sweet_treat", r, "Sweet Treat throws %d Poison Mushrooms", r && count > 2 ? 2 : count);
    return r && count > 2 ? 2 : count;
}

/* Mystery's roulette: no Dried Shroom; Thunder Bolt, Fire Flower and the
 * stronger attack items in; after the fourth Crystal Star the healing ones
 * grow (Ultra Shroom, Jammin' Jelly) and Thunder Bolt is Thunder Rage. Only
 * items Mystery's own script plays (battle_item_data.c ItemEvent_Naniga_Okorukana). */
static const int kMysteryEarly[] = {
    ITEM_MUSHROOM, ITEM_HONEY_SYRUP, ITEM_THUNDER_BOLT, ITEM_FIRE_FLOWER, ITEM_THUNDER_RAGE, ITEM_SHOOTING_STAR,
    ITEM_VOLT_SHROOM, ITEM_REPEL_CAPE, ITEM_STOPWATCH, ITEM_SLOW_SHROOM, ITEM_GRADUAL_SYRUP, ITEM_MUSHROOM, 0,
};
static const int kMysteryLate[] = {
    ITEM_ULTRA_SHROOM, ITEM_JAMMIN_JELLY, ITEM_THUNDER_RAGE, ITEM_FIRE_FLOWER, ITEM_THUNDER_RAGE, ITEM_SHOOTING_STAR,
    ITEM_VOLT_SHROOM, ITEM_REPEL_CAPE, ITEM_STOPWATCH, ITEM_SLOW_SHROOM, ITEM_GRADUAL_SYRUP, ITEM_SHOOTING_STAR, 0,
};

const int* portRulesMysteryTable(const int* original) {
    if (!on("rules_mystery_box")) {
        portRuleTrace("rules_mystery_box", 0, "Mystery's own roulette");
        return original;
    }
    portRuleTrace("rules_mystery_box", 1, "the remake's roulette (%s)", crystalStars() >= 4 ? "late" : "early");
    return crystalStars() >= 4 ? kMysteryLate : kMysteryEarly;
}

int portRulesLotteryPrize(int rank, int item) {
    if (!on("rules_lottery")) {
        portRuleTrace("rules_lottery", 0, "rank %d's prize item %d", rank, item);
        return item;
    }
    portRuleTrace("rules_lottery", 1, "rank %d's prize item %d", rank,
                  item == ITEM_POWER_PLUS && rank == 0   ? ITEM_LUCKY_DAY
                  : item == ITEM_LUCKY_DAY && rank == 1 ? ITEM_POWER_PLUS
                                                         : item);
    if (item == ITEM_POWER_PLUS && rank == 0) {
        return ITEM_LUCKY_DAY;
    }
    if (item == ITEM_LUCKY_DAY && rank == 1) {
        return ITEM_POWER_PLUS;
    }
    return item;
}

int portRulesHazardPierces(struct BattleUnit* attacker) {
    if (attacker == NULL || attacker->currentKind != UNIT_SYSTEM) {
        return 0;
    }
    portRuleTrace("rules_hazard_pierce", on("rules_hazard_pierce"), "a stage hazard's hit %s defense",
                  on("rules_hazard_pierce") ? "goes through" : "meets");
    return on("rules_hazard_pierce");
}

int portRulesWakeChance(int percent) {
    const int r = on("rules_deep_sleep");
    portRuleTrace("rules_deep_sleep", r, "a hit wakes a sleeper %d%% of the time", r ? 20 : percent);
    return r ? 20 : percent;
}

/* the data tables the rules change, kept as the game had them */
static void sleepySheep(int want) {
    static int sApplied, sSaid = -1;
    static s8 sTime;
    if (want != sSaid) { /* (tests: the first frame's, and each change) */
        sSaid = want;
        portRuleTrace("rules_sleepy_sheep", want, "Sleepy Sheep puts foes to sleep for %d turns",
                      want ? 3 : (sApplied ? sTime : ItemWeaponData_Nemure_Yoikoyo.sleepTime));
    }
    if (want == sApplied) {
        return;
    }
    if (want) {
        sTime = ItemWeaponData_Nemure_Yoikoyo.sleepTime;
        ItemWeaponData_Nemure_Yoikoyo.sleepTime = 3;
    } else {
        ItemWeaponData_Nemure_Yoikoyo.sleepTime = sTime;
    }
    sApplied = want;
}

/* Charlieton's Pit stock: the remake adds Ultra Shroom and Jammin' Jelly
 * (evt_badgeshop.c leaves two slots for them past the zero end) */
static void pitShop(int want) {
    static int sApplied, sSaid = -1;
    int n = 0;
    if (want != sSaid) {
        sSaid = want;
        portRuleTrace("rules_pit_shop", want, "the Pit's Charlieton %s Ultra Shrooms and Jammin' Jellies",
                      want ? "sells" : "has no");
    }
    if (want == sApplied) {
        return;
    }
    while (badge_bottakuru100_table[n] != 0) {
        n++;
    }
    if (want) {
        badge_bottakuru100_table[n] = ITEM_ULTRA_SHROOM;
        badge_bottakuru100_table[n + 1] = ITEM_JAMMIN_JELLY;
        badge_bottakuru100_table[n + 2] = 0;
    } else if (n >= 2 && badge_bottakuru100_table[n - 1] == ITEM_JAMMIN_JELLY &&
               badge_bottakuru100_table[n - 2] == ITEM_ULTRA_SHROOM) {
        badge_bottakuru100_table[n - 2] = 0;
        badge_bottakuru100_table[n - 1] = 0;
    }
    sApplied = want;
}

/* A Trouble's reward of 20 coins becomes 30. The rewards are paid by evt_sub_get_coin (evt_sub.c, its
 * "iraiCoin" window: the Trouble Center's own, used by nothing else), which asks here as it starts, so the
 * window shows the 30 too. Before, a 20-coin gain within 10 s of any Trouble solved paid 10 more (an item
 * reward, then a sale for 20), and a real one was missed with the coins near the cap. */
int portRulesTroubleCoins(int coins) {
    if (coins == 20) {
        portRuleTrace("rules_trouble_coins", on("rules_trouble_coins"), "a Trouble's reward of %d coins",
                      on("rules_trouble_coins") ? 30 : 20);
    }
    return coins == 20 && on("rules_trouble_coins") ? 30 : coins; /* (asked on each of the window's frames) */
}

/* the coins a boss pays (chapter 1-2 bosses 50, 3-5 100, 6-8 200) */
static int bossCoins(int kind) {
    switch (kind) {
        case UNIT_BLOOPER:
        case UNIT_GOLD_FUZZY:
        case UNIT_HOOKTAIL:
        case UNIT_MAGNUS:
        case UNIT_BELDAM_CHAPTER2:
            return 50;
        case UNIT_MACHO_GRUBBA:
        case UNIT_RAWK_HAWK:
        case UNIT_DOOPLISS_CHAPTER4_FIGHT2:
        case UNIT_CORTEZ:
        case UNIT_LORD_CRUMP_CHAPTER5:
            return 100;
        case UNIT_SMORG:
        case UNIT_MAGNUS2_0:
        case UNIT_GLOOMTAIL:
        case UNIT_BELDAM_CHAPTER8:
        case UNIT_DOOPLISS_CHAPTER8:
        case UNIT_BOWSER_CHAPTER8:
        case UNIT_GRODUS:
            return 200;
        case UNIT_BONETAIL:
            return 999;
    }
    return 0;
}

static int sBossCoins; /* the most a boss in this battle pays */
static int sBossCoinsPaid; /* what the last battle won paid (the results screen shows it) */

static void bossSeen(void) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (seqGetSeq() != SEQ_BATTLE || wp == NULL) {
        sBossCoins = 0;
        return;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        if (u != NULL && u->alliance == 1 && bossCoins(u->currentKind) > sBossCoins) {
            sBossCoins = bossCoins(u->currentKind);
        }
    }
}

void portRulesBattleWon(struct BattleWork* wp) {
    (void)wp;
    sBossCoinsPaid = 0;
    bossSeen();
#ifdef TTYD_BACKEND_AURORA
    if (portModeLending() != 0) {
        /* a boss refight, a rush step (or any mode's battle): the bounty is the story's, once a boss; paid on every
           refight, Macho Grubba, Smorg and Grodus at will were a coin farm the remake's one-time bounty isn't */
        sBossCoins = 0;
        return;
    }
#endif
    if (sBossCoins > 0) {
        portRuleTrace("rules_boss_coins", on("rules_boss_coins"), "a boss beaten: %d coins of bounty",
                      on("rules_boss_coins") ? sBossCoins : 0);
    }
    if (sBossCoins > 0 && on("rules_boss_coins")) {
        printf("[rules] boss coins: %d\n", sBossCoins);
        fflush(stdout);
        pouchAddCoin(sBossCoins);
        sBossCoinsPaid = sBossCoins;
    }
    sBossCoins = 0;
}

int portRulesBossCoinsPaid(void) {
    return sBossCoinsPaid;
}

/* --- The remake's enemy rules --- */

int portRulesExp(struct BattleUnit* unit, int exp) {
    if (unit == NULL) {
        return exp;
    }
    switch (unit->currentKind) {
        case UNIT_BOB_OMB:
        case UNIT_BULKY_BOB_OMB:
        case UNIT_BOB_ULK:
            if (unit->currentHp > 0) { /* blew up (its own blast or a chain), not knocked out */
                portRuleTrace("rules_bomb_no_sp", on("rules_bomb_no_sp"), "a Bob-omb kind %d blew up: %d Star Points",
                              (int)unit->currentKind, on("rules_bomb_no_sp") ? 0 : exp);
                return on("rules_bomb_no_sp") ? 0 : exp;
            }
    }
    return exp;
}

int portRulesDefenseAttr(struct BattleUnit* target, int element, int attr) {
    if (target == NULL || element != ELEMENT_EXPLOSION) {
        return attr;
    }
    switch (target->currentKind) {
        case UNIT_BUZZY_BEETLE:
        case UNIT_SPIKE_TOP:
        case UNIT_PARABUZZY:
        case UNIT_SPIKY_PARABUZZY:
        case UNIT_RED_SPIKY_BUZZY:
            portRuleTrace("rules_buzzy_blast", on("rules_buzzy_blast"), "a blast on a Buzzy kind %d: %s",
                          (int)target->currentKind, on("rules_buzzy_blast") ? "immune" : "as the game has it");
            return on("rules_buzzy_blast") ? 2 : attr; /* immune */
    }
    return attr;
}

static void stagehandTargets(BattleWorkWeaponTargets* d); /* the stagehand, below */

void portRulesTargets(BattleWorkWeaponTargets* d) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* attacker;
    int i, n = 0, mario = 0;
    stagehandTargets(d);
    if (wp == NULL || d->numTargets <= 0) {
        return;
    }
    attacker = BattleGetUnitPtr(wp, d->unitId);
    if (attacker == NULL || attacker->currentKind != UNIT_FLOWER_FUZZY || attacker->alliance != 1) {
        return;
    }
    for (i = 0; i < d->numTargets; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, d->targets[d->targetIndices[i]].unitIdx);
        mario += u != NULL && u->currentKind == UNIT_MARIO;
    }
    if (!mario) {
        return; /* Mario out of reach: as the game had it */
    }
    portRuleTrace("rules_flower_fuzzy", on("rules_flower_fuzzy"), "a Flower Fuzzy's targets: %s",
                  on("rules_flower_fuzzy") ? "Mario only" : "Mario and the partner");
    if (!on("rules_flower_fuzzy")) {
        return;
    }
    for (i = 0; i < d->numTargets; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, d->targets[d->targetIndices[i]].unitIdx);
        if (u != NULL && u->currentKind == UNIT_MARIO) {
            d->targetIndices[n++] = d->targetIndices[i];
        }
    }
    d->numTargets = (s8)n;
}

int portRulesStolenBack(struct BattleUnit* unit) {
    BattleWork* wp = _battleWorkPointer;
    NpcBattleInfo* info;
    int i;
    if (unit == NULL || unit->heldItem == 0 || wp == NULL || wp->fbatInfo == NULL) {
        return 0;
    }
    portRuleTrace("rules_bandit_returns", on("rules_bandit_returns"), "a thief leaves with item %d: %s",
                  (int)unit->heldItem, on("rules_bandit_returns") ? "given back" : "kept");
    if (!on("rules_bandit_returns")) {
        return 0;
    }
    if (unit->heldItem == ITEM_COIN) {
        pouchAddCoin(unit->stolenCoins > 0 ? unit->stolenCoins : 1);
        printf("[rules] Bandit: %d coins back\n", unit->stolenCoins);
    } else {
        info = wp->fbatInfo->setup;
        for (i = 0; i < 8 && info->recoveredItems[i] != 0; i++) {
        }
        if (i == 8) {
            return 0; /* no room: kept as the game keeps it */
        }
        info->recoveredItems[i] = unit->heldItem;
        printf("[rules] Bandit: item %d back\n", unit->heldItem);
    }
    fflush(stdout);
    unit->heldItem = 0;
    unit->stolenCoins = 0;
    return 1;
}

float portRulesFirstStrikeReach(struct NpcEntry* npc, float r) {
    if (npc == NULL || npc->tribe == NULL || npc->tribe->modelName == NULL ||
        strncmp(npc->tribe->modelName, "c_paid", 6) != 0) {
        return r;
    }
    /* Pider (c_paid) and Arantula (c_paid_b): they hang high, so a wider reach */
    portRuleTrace("rules_spider_strike", on("rules_spider_strike"), "a hit's reach on %s: %.0f",
                  npc->tribe->modelName, on("rules_spider_strike") ? r + 20.0f : r);
    return on("rules_spider_strike") ? r + 20.0f : r;
}

/* the remake's Swoop: the bite's own data, without piercing (its power as
 * the bite's; a plain hit, so nothing is drained) */
int portEvtRuleSwoop(EventEntry* event, int isFirstCall) {
    static BattleWeapon sSwoop;
    const BattleWeapon* bite = (const BattleWeapon*)evtGetValue(event, event->args[0]);
    BattleWeapon* out = NULL;
    (void)isFirstCall;
    if (bite != NULL && on("rules_swoopula_swoop") && irand(100) < 50) {
        sSwoop = *bite;
        sSwoop.special &= ~SPECIAL_PIERCES_DEFENSE;
        out = &sSwoop;
        printf("[rules] Swoopula: Swoop\n");
        fflush(stdout);
        portRuleTrace("rules_swoopula_swoop", 1, "a Swoop instead of the bite");
    } else if (bite != NULL) {
        portRuleTrace("rules_swoopula_swoop", on("rules_swoopula_swoop"), "the bite (its drain)");
    }
    evtSetValue(event, event->args[1], (EvtWord)out);
    return EVT_RETURN_DONE;
}

int portEvtRuleChompHold(EventEntry* event, int isFirstCall) {
    BattleWork* wp = _battleWorkPointer;
    int hold = 0;
    (void)isFirstCall;
    if (wp != NULL) {
        BattleWorkWeaponTargets* d = &wp->weaponTargets;
        BattleUnit* actor = BattleGetUnitPtr(wp, wp->activeUnitId);
        int self = BattleTransID(event, evtGetValue(event, event->args[0]));
        if (actor != NULL && actor->alliance == 0 && d->unitId == wp->activeUnitId && d->weapon != NULL &&
            (d->weapon->targetPropertyFlags & TARGET_PROP_JUMPLIKE) && d->numTargets > 0 && d->currentTarget >= 0 &&
            d->currentTarget < d->numTargets && d->targets[d->targetIndices[d->currentTarget]].unitIdx == self) {
            hold = on("rules_chomp_still");
            portRuleTrace("rules_chomp_still", hold, "a jump aimed at a Chain Chomp: it %s",
                          hold ? "holds still" : "hops on");
        }
    }
    evtSetValue(event, event->args[1], hold);
    return EVT_RETURN_DONE;
}

/* the prologue's fight with Lord Crump is at STORY_STG0_05_1000_X_NAUTS_BEFORE (gor_00); after it, or in a mode's
   fight with him, Goombella's first-battle lessons aren't said again; nor with Skip the tutorials on
   (port/include/port/tutorials.h) */
int portEvtCrumpTutorialDone(EventEntry* event, int isFirstCall) {
    int done = swStoryPeek() >= STORY_STG0_06_1000_X_NAUTS_AFTER;
    (void)isFirstCall;
    if (!done && portTutorialsSkipped()) {
        static unsigned sTold;
        done = 1;
        if (sTold++ == 0) { /* (asked at each of the fight's lesson points: said once) */
            portTutorialsSkip("Goombella's lessons in the fight with Lord Crump");
        }
    }
#ifdef TTYD_BACKEND_AURORA
    if (!done && portModeLending() != 0) {
        static unsigned sSaid;
        done = 1;
        if (sSaid++ < 4) {
            /* (the tests' proof: a mode's Crump fight says none of the prologue's lessons) */
            printf("[rules] Lord Crump in a mode's fight: Goombella's prologue lessons left out\n");
            fflush(stdout);
        }
    }
#endif
    evtSetValue(event, event->args[0], done);
    return EVT_RETURN_DONE;
}

/* --- Bosses --- */

int portRulesRetattle(int kind) {
    switch (kind) {
        case UNIT_DOOPLISS_CHAPTER4_FIGHT2:
        case UNIT_DOOPLISS_CHAPTER8:
        case UNIT_BELDAM_CHAPTER8:
        case UNIT_MARILYN_CHAPTER8:
        case UNIT_BOWSER_CHAPTER8:
        case UNIT_SHADOW_QUEEN_DEMON:
            portRuleTrace("rules_retattle", on("rules_retattle"), "boss kind %d's HP %s", kind,
                          on("rules_retattle") ? "hidden until tattled again" : "shown from the first fight's Tattle");
            return on("rules_retattle");
    }
    return 0;
}

/* --- Players' wishes --- */

int portRulesBadgeStack(int count) {
    if (count > 1) {
        portRuleTrace("balanced_badges", on("balanced_badges"), "%d Power Rush or Mega Rush badges count as %d", count,
                      on("balanced_badges") ? 1 : count);
    }
    return on("balanced_badges") && count > 1 ? 1 : count;
}

int portRulesChargeCap(int strength) {
    if (strength > 5) {
        portRuleTrace("balanced_badges", on("balanced_badges"), "a Charge of %d hits for %d", strength,
                      on("balanced_badges") ? 5 : strength);
    }
    return on("balanced_badges") && strength > 5 ? 5 : strength;
}

float portRulesPowerLiftMax(float max) {
    return on("balanced_badges") ? 3.0f : max;
}

int portRulesNoStageHazards(void) {
    static int told;
    portRuleTrace("no_stage_hazards", on("no_stage_hazards"), "an attack's aftereffect on the stage %s",
                  on("no_stage_hazards") ? "skipped" : "played");
    if (!on("no_stage_hazards")) {
        return 0;
    }
    if (told < 3) { /* (the first few: the test pass's signal) */
        told++;
        printf("[rules] no stage hazards: an attack's aftereffect skipped\n");
        fflush(stdout);
    }
    return 1;
}

int portRulesNoAudienceThrows(void) {
    BattleWork* wp = _battleWorkPointer;
    /* a shared online battle: the crowd's throws are off on every screen. Each game's crowd rolls its own
     * throws, every frame of a command menu (battle_audience.c), and each game spends a different time in
     * the menu, so a mushroom or a rock landed on one screen only: player 1's snapshot then corrected
     * the HP on the others (a versus fight's 23 -> 25). */
    if (!on("no_audience_throws") && !portStateSyncSharedBattle()) {
        portRuleTrace("no_audience_throws", 0, "the audience may throw");
        return 0;
    }
    portRuleTrace("no_audience_throws", on("no_audience_throws"), "a throw held back");
    /* Frankly's lessons still throw what they teach with */
    if (wp != NULL && (wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_JUMP |
                                    BATTLE_FLAG_LECTURE_HAMMER | BATTLE_FLAG_LECTURE_SPECIAL |
                                    BATTLE_FLAG_LECTURE_MENU | BATTLE_FLAG_LECTURE_STEP2))) {
        return 0;
    }
    {
        static int told;
        if (told < 3) { /* (the first few: the test pass's signal) */
            told++;
            printf("[rules] no audience throws: a throw held back%s\n",
                   on("no_audience_throws") ? "" : " (shared battle)");
            fflush(stdout);
        }
    }
    return 1;
}

int portRulesNoAudienceStageActs(int reaction) {
    /* a shared online battle: the crowd's acts on the battle itself are off on every screen, as its throws are.
     * Each game's crowd is its own (who sits where, who comes and goes, its rolls every frame), so a Boo turning
     * a unit invisible or a Shy Guy running on to drop a stage prop or fire the nozzles (their decisions and
     * their picks the crowd's) came on one screen only, or on another unit. The crowd's own shows (the Koopas'
     * shells, the Punies, a Dayzee's song, a Bulky Bob-omb, a Piranha Plant) stay: they touch only the crowd */
    if (!portStateSyncSharedBattle()) {
        return 0;
    }
    {
        static int told;
        if (told < 3) {
            told++;
            printf("[rules] shared battle: the crowd's %s left out\n", reaction == 4 ? "Boo" : "Shy Guy run");
            fflush(stdout);
        }
    }
    return 1;
}

float portRulesShakeScale(void) {
    return on("less_shake") ? 0.33f : 1.0f;
}

/* The Ultra Boots' quick Spring Jump: A held and the stick turned as Mario comes down from a jump
 * springs him up the moment he lands (marioFall). With this setting on he lands as from any jump
 * and springs only from standing: A held and a full turn of the stick. */
int portRulesSpringStanding(void) {
    return on("spring_jump_standing");
}

/* tests: TTYD_JUMP_LOG=1 also logs each Spin Jump and Spring Jump the field starts (luigi_jump_pc.c logs
 * the plain jumps' tops) */
void portRulesJumpLog(const char* what) {
    static int sLog = -1;
    if (sLog < 0) {
        const char* v = getenv("TTYD_JUMP_LOG");
        sLog = v != NULL && v[0] == '1';
    }
    if (sLog) {
        printf("[jump] %s\n", what);
        fflush(stdout);
    }
}

int portRulesSpringLanding(void) {
    const int standing = portRulesSpringStanding();
    portRulesJumpLog(standing ? "no Spring Jump out of the landing (from standing only)"
                              : "a Spring Jump out of the landing");
    return !standing;
}

/* --- Battle screen information --- */

int portRulesSpecialsShort(void) {
    PouchData* pouch = pouchGetPtr();
    int j;
    if (pouch == NULL) {
        return 0;
    }
    for (j = 0; j < 16; j++) {
        if ((pouch->starPowersObtained & (1 << j)) && superActionTable[j] != NULL &&
            pouch->currentSP >= superActionTable[j]->baseSpCost * 100) {
            return 0;
        }
    }
    portRuleTrace("battle_sp_grey", on("battle_sp_grey"), "no Special affordable: the command %s",
                  on("battle_sp_grey") ? "greyed" : "as ever");
    return on("battle_sp_grey");
}

void portRulesAcWindow(void* unit, int kind, int toJudge, int window) {
    static unsigned sCuedAt;
    BattleWork* wp = _battleWorkPointer;
    if (kind != 1 || toJudge < 0 || toJudge > window || wp == NULL) {
        return;
    }
    if (unit != (void*)BattleGetMarioPtr(wp) || wp->weaponTargets.weapon != &marioWeapon_JyabaraJump) {
        return;
    }
    if (VIGetRetraceCount() - sCuedAt < 30) {
        return; /* once a window */
    }
    sCuedAt = VIGetRetraceCount();
    portRuleTrace("spring_jump_cue", on("spring_jump_cue"), "Spring Jump's window opens: %s",
                  on("spring_jump_cue") ? "the cue played" : "no cue");
    if (!on("spring_jump_cue")) {
        return;
    }
    psndSFXOn("SFX_BTL_CURSOR_OK1");
}

void portStatusWinFpPreview(void); /* port/hud.h */

/* the FP gauge blinks while the cursor is on a move that costs FP */
static void fpPreview(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleSubMenu* menu;
    if (seqGetSeq() != SEQ_BATTLE || wp == NULL) {
        return;
    }
    menu = wp->commandMenu.subMenu;
    if (!(wp->commandMenu.flags & CMD_MENU_FLAG_WEAPON_SELECT) || menu == NULL || menu->weapons == NULL ||
        menu->cursor == NULL || menu->cursor->absPos < 0 || menu->cursor->absPos >= 21) {
        return;
    }
    {
        const BattleWeapon* w = menu->weapons[menu->cursor->absPos].weapon;
        if (w != NULL && w->baseFpCost > 0) {
            portRuleTrace("battle_fp_preview", on("battle_fp_preview"), "the cursor on a %d FP move: the gauge %s",
                          (int)w->baseFpCost, on("battle_fp_preview") ? "blinks" : "still");
            if (on("battle_fp_preview")) {
                portStatusWinFpPreview(); /* (the FP number alone, blinking: port/hud.h) */
            }
        }
    }
}

/* --- Immunity crossed out ("battle_immune_cross") --- */

s32 portStatusIconId(s32 statusType); /* battle_status_icon.c */

/* the statuses a move can give and the target can't take (its vulnerability
 * 0), as status types; their count */
static int immuneStatuses(const BattleWeapon* w, const BattleUnit* t, int* out) {
    const StatusVulnerability* v;
    int n = 0;
    if (w == NULL || t == NULL || t->kindParams == NULL || t->kindParams->statusVulnerability == NULL) {
        return 0;
    }
    v = t->kindParams->statusVulnerability;
/* (only the statuses with a status icon: Fright, Gale Force and instant KO have none, and
 * portStatusIconId's -1 read past the battle menu's TPL: Bow's Spook on a Fright-immune enemy) */
#define IMMUNE(chance, field, type)          \
    if ((chance) > 0 && v->field == 0 && n < 6 && portStatusIconId(type) >= 0) { \
        out[n++] = (type);                   \
    }
    IMMUNE(w->sleepChance, sleep, STATUS_SLEEP)
    IMMUNE(w->stopChance, stop, STATUS_STOP)
    IMMUNE(w->dizzyChance, dizzy, STATUS_DIZZY)
    IMMUNE(w->poisonChance, poison, STATUS_POISON)
    IMMUNE(w->confuseChance, confuse, STATUS_CONFUSE)
    IMMUNE(w->burnChance, burn, STATUS_BURN)
    IMMUNE(w->freezeChance, freeze, STATUS_FREEZE)
    IMMUNE(w->sizeChangeStrength < 0 ? w->sizeChangeChance : 0, tiny, STATUS_TINY)
    IMMUNE(w->atkChangeStrength < 0 ? w->atkChangeChance : 0, attackDown, STATUS_ATTACK_DOWN)
    IMMUNE(w->defChangeStrength < 0 ? w->defChangeChance : 0, defenseDown, STATUS_DEFENSE_DOWN)
    IMMUNE(w->ohkoChance, ohko, STATUS_INSTANT_KILL)
    IMMUNE(w->frightChance, fright, STATUS_FRIGHT)
    IMMUNE(w->galeForceChance, galeForce, STATUS_GALE_FORCE)
#undef IMMUNE
    return n;
}

/* the targets the cursor is on while Mario's side picks one: the current one, or
 * every one for a move that hits them all at once (as the game's own target
 * display, battle_seq_command.c BattleCommandDisplay_TargetSelectMenuDisp) */
static int cursorTargets(BattleWork* wp, BattleWorkTarget** out, int max) {
    BattleWorkWeaponTargets* d;
    BattleUnit* actor;
    int i, n = 0;
    if (wp == NULL || !(wp->commandMenu.flags & CMD_MENU_FLAG_TARGET_SELECT)) {
        return 0;
    }
    d = &wp->weaponTargets;
    actor = BattleGetUnitPtr(wp, wp->activeUnitId);
    if (actor == NULL || actor->alliance != 0 || d->weapon == NULL || d->numTargets <= 0 || d->currentTarget < 0 ||
        d->currentTarget >= d->numTargets) {
        return 0;
    }
    if (d->weapon->targetClassFlags & TARGET_CLASS_SINGLE) {
        out[n++] = &d->targets[d->targetIndices[d->currentTarget]];
        return n;
    }
    for (i = 0; i < d->numTargets && n < max; i++) {
        out[n++] = &d->targets[d->targetIndices[i]];
    }
    return n;
}

static void immuneDisp(CameraId camId, void* param) {
    BattleWork* wp = _battleWorkPointer;
    BattleWorkTarget* targets[BATTLE_UNIT_MAX];
    const int count = cursorTargets(wp, targets, BATTLE_UNIT_MAX);
    const u32 seed = portRandState(); /* the font's random numbers kept (popups do the same) */
    int k;
    (void)camId;
    (void)param;
    for (k = 0; k < count; k++) {
        BattleUnit* t = BattleGetUnitPtr(wp, targets[k]->unitIdx);
        int st[6], n, i;
        Vec at, screen;
        f32 y;
        if (t == NULL || (n = immuneStatuses(wp->weaponTargets.weapon, t, st)) == 0) {
            continue;
        }
        /* over the hand cursor (drawn at the target's point, pointing down at it; under
         * it for a unit on the ceiling, whose hand is flipped) */
        at.x = targets[k]->posX;
        at.y = targets[k]->posY;
        at.z = targets[k]->posZ;
        btlGetScreenPoint(&at, &screen);
        y = (t->attributeFlags & UNIT_ATTR_CEILING) ? screen.y - 58.0f : screen.y + 58.0f;
        for (i = 0; i < n; i++) {
            Mtx m;
            const f32 edge = portUiSafeHalfWidth() - 14.0f; /* (the icon's half width in, at any aspect) */
            f32 x = screen.x + (i - (n - 1) * 0.5f) * 26.0f;
            x = x > edge ? edge : x < -edge ? -edge : x;
            PSMTXScale(m, 0.7f, 0.7f, 1.0f);
            m[0][3] = x;
            m[1][3] = y;
            m[2][3] = 0.0f;
            btlDispTexPlane2(m, (u32)portStatusIconId(st[i]), (GXColor){0xFF, 0xFF, 0xFF, 0xC0}, 0);
            FontDrawStart_alpha(0xFF);
            FontDrawEdge();
            FontDrawColor((GXColor){0xFF, 0x30, 0x30, 0xFF});
            FontDrawScale(1.0f);
            FontDrawString(x - FontGetMessageWidth("X") * 0.5f, y + 10.0f, "X");
        }
    }
    portRandSetState(seed);
}

static void immuneCross(void) {
    BattleWorkTarget* t[1];
    if (seqGetSeq() == SEQ_BATTLE && cursorTargets(_battleWorkPointer, t, 1) > 0) {
        BattleWork* wp = _battleWorkPointer;
        BattleUnit* u = BattleGetUnitPtr(wp, t[0]->unitIdx);
        int st[6];
        if (immuneStatuses(wp->weaponTargets.weapon, u, st) > 0) {
            portRuleTrace("battle_immune_cross", on("battle_immune_cross"), "a target immune to the move's status: %s",
                          on("battle_immune_cross") ? "crossed out" : "nothing shown");
        }
        if (on("battle_immune_cross")) {
            dispEntry(CAMERA_2D, 903.0f, 1, immuneDisp, NULL);
        }
    }
}

/* --- Inputs paused while the audience throws ("rules_audience_pause") --- */

void portRulesCommandInputPre(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleAudience* aud;
    int i;
    if (wp == NULL || (aud = BattleAudienceBaseGetPtr()) == NULL) {
        return;
    }
    for (i = 0; i < AUDIENCE_ITEM_MAX; i++) {
        if (aud->items[i].flags & AUDIENCE_ITEM_FLAG_ACTIVE) {
            portRuleTrace("rules_audience_pause", on("rules_audience_pause"), "a throw in the air: the menu %s",
                          on("rules_audience_pause") ? "waits" : "takes presses");
            if (!on("rules_audience_pause")) {
                return;
            }
            /* this frame's presses dropped: the menu waits for the throw; but X, while the thrower can still be
               stopped (the game's own way to stop a throw, BattleCommandAttackAudienceCheck: dropped too, it
               couldn't be stopped at all) */
            const u32 keep = portAudienceThrowPending() ? PAD_BUTTON_X : 0u;
            wp->padWork[0].buttonsPressedHistory[0] &= keep;
            wp->padWork[0].buttonsRepeatHistory[0] &= keep;
            return;
        }
    }
}

/* --- The enemy turn waits for the Star Power fill ("rules_sp_fill_wait") --- */

int portRulesWaitStarPower(void) {
    BattleAudience* aud;
    int i;
    if ((aud = BattleAudienceBaseGetPtr()) == NULL) {
        return 0;
    }
    /* (tests, $TTYD_RULE_TRACE: asked as every enemies' phase begins; the sparkles still in the air at that moment
       came in one fight of many, so the rows never met the rule, fin35 gm_sp_wait_*) */
    portRuleTrace("rules_sp_fill_wait", on("rules_sp_fill_wait"), "the enemies' phase begins: %s",
                  on("rules_sp_fill_wait") ? "after any Star Power still filling" : "at once");
    for (i = 0; i < AUDIENCE_ITEM_MAX; i++) {
        if (aud->starpower[i].flags & AUDIENCE_STAR_FLAG_ACTIVE) {
            portRuleTrace("rules_sp_fill_wait", on("rules_sp_fill_wait"), "Star Power still filling: the phase %s",
                          on("rules_sp_fill_wait") ? "waits" : "goes on");
            return on("rules_sp_fill_wait");
        }
    }
    return 0;
}

/* --- Doopliss ("rules_doopliss") --- */

static int isDoopliss(int kind) {
    return kind == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || kind == UNIT_DOOPLISS_CHAPTER4_INVINCIBLE ||
           kind == UNIT_DOOPLISS_CHAPTER4_FIGHT2;
}

int portRulesEscapeRate(int rate) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (wp == NULL) {
        return rate;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        if (u != NULL && u->alliance == 1 && isDoopliss(u->currentKind)) {
            portRuleTrace("rules_doopliss", on("rules_doopliss"), "Run Away from Doopliss: the gauge starts at %d",
                          on("rules_doopliss") && rate < 90 ? 90 : rate);
            return on("rules_doopliss") && rate < 90 ? 90 : rate; /* the gauge starts nearly full */
        }
    }
    return rate;
}

/* the chapter 4 Doopliss fight holds a Life Shroom (the game's own enemy
 * revive), given once a battle */
static void dooplissShroom(void) {
    static int sGiven;
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (seqGetSeq() != SEQ_BATTLE || wp == NULL) {
        sGiven = 0;
        return;
    }
    if (sGiven) {
        return;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        if (u != NULL && u->alliance == 1 && u->currentKind == UNIT_DOOPLISS_CHAPTER4_FIGHT2 && u->heldItem == 0 &&
            !on("rules_doopliss")) {
            portRuleTrace("rules_doopliss", 0, "Doopliss's second fight holds nothing");
        }
        if (u != NULL && u->alliance == 1 && u->currentKind == UNIT_DOOPLISS_CHAPTER4_FIGHT2 && u->heldItem == 0 &&
            on("rules_doopliss")) {
            portRuleTrace("rules_doopliss", 1, "Doopliss's second fight holds a Life Shroom");
            u->heldItem = ITEM_LIFE_SHROOM;
            sGiven = 1;
            printf("[rules] Doopliss holds a Life Shroom\n");
            fflush(stdout);
        }
    }
}

/* Doopliss's surprise attack in the Twilight Trail shed (gra_00.c) hurts:
 * 1 HP, never Mario's last, with the field's hit sound and stars */
int portEvtRuleShedHit(EventEntry* event, int isFirstCall) {
    MarioWork* mario = marioGetPtr();
    int hit = 0;
    (void)isFirstCall;
    portRuleTrace("rules_doopliss_shed", on("rules_doopliss_shed"), "Doopliss's surprise attack in the shed %s",
                  on("rules_doopliss_shed") ? "hurts" : "only startles");
    if (on("rules_doopliss_shed") && mario != NULL && pouchGetHP() > 1) {
        pouchAddHP(-1);
        psndSFXOn_3D("SFX_BTL_FLD_MARIO_DAMAGED1", &mario->position);
        effSmallStarEntry(3, 3, mario->position.x, mario->position.y + mario->wPlayerCollisionBox.y, mario->position.z,
                          0.0f, -1.0f, 0.0f);
        hit = 1;
        printf("[rules] Doopliss's surprise attack: 1 HP\n");
        fflush(stdout);
    }
    evtSetValue(event, event->args[0], hit);
    return EVT_RETURN_DONE;
}

/* --- The Glitz Pit ("rules_glitz_conditions") --- */

/* the fighters' ids (tou.c fighterDt) */
#define TOU_RAWK_HAWK 0
#define TOU_ARMORED_HARRIERS 10 /* the Iron Adonises, Red and Blue */
/* ACT_RECORD_COND_PARTNERS_USE_MOVES_MORE (battle_actrecord.h): the
 * partner's FP moves at least param times; no Glitz Pit table has it */
#define TOU_RULE_PARTNER_MOVE 0x35

int portRulesGlitzRule(int mode, int after, const char** speech, int* id, int* param, int* param2) {
    /* tests: $TTYD_GLITZ_RULE=<id> books every match with that condition (an ACT_RECORD_COND_ id, 0 none:
     * always kept), so the climb doesn't hang on a random condition the auto battler ignores
     * (tests/port/full_run, chapter 3); read once */
    static int sForced = -2;
    if (sForced == -2) {
        const char* v = getenv("TTYD_GLITZ_RULE");
        sForced = v != NULL && *v ? atoi(v) : -1;
        if (sForced >= 0) {
            printf("[rules] TTYD_GLITZ_RULE: every Glitz Pit match booked with condition %d\n", sForced);
            fflush(stdout);
        }
    }
    if (sForced >= 0) {
        *speech = after ? "pc_rules_tou_test_re" : "pc_rules_tou_test";
        *id = sForced;
        *param = 1;
        *param2 = 255;
        return 1;
    }
    if (mode == TOU_RAWK_HAWK || mode == TOU_ARMORED_HARRIERS) {
        portRuleTrace("rules_glitz_conditions", on("rules_glitz_conditions"), "%s's match: %s",
                      mode == TOU_RAWK_HAWK ? "Rawk Hawk" : "the Iron Adonises",
                      !on("rules_glitz_conditions")  ? "the game's own condition"
                      : mode == TOU_RAWK_HAWK ? "no condition"
                                              : "a partner's FP move");
    }
    if (!on("rules_glitz_conditions")) {
        return 0;
    }
    if (mode == TOU_RAWK_HAWK) {
        *speech = after ? "pc_rules_tou_free_re" : "pc_rules_tou_free";
        *id = 0; /* ACT_RECORD_COND_NONE: always kept, no banner */
        *param = 0;
        *param2 = 0;
        return 1;
    }
    if (mode == TOU_ARMORED_HARRIERS) {
        *speech = after ? "pc_rules_tou_partner_re" : "pc_rules_tou_partner";
        *id = TOU_RULE_PARTNER_MOVE;
        *param = 1;
        *param2 = 255; /* no turn limit */
        return 1;
    }
    return 0;
}

const char* portRulesGlitzDesc(int id) {
    if (id == TOU_RULE_PARTNER_MOVE) {
        return "pc_rules_tou_cp_partner";
    }
    if (id == 0) {
        return "pc_rules_tou_cp_free";
    }
    return NULL;
}

int portEvtRuleCakeSp(EventEntry* event, int isFirstCall) {
    static int sAp = -1;
    (void)isFirstCall;
    if (evtGetValue(event, event->args[0]) == 0) {
        portRuleTrace("rules_glitz_conditions", on("rules_glitz_conditions"), "the cake %s Star Power",
                      on("rules_glitz_conditions") ? "gives no" : "gives");
        sAp = on("rules_glitz_conditions") ? pouchGetAP() : -1;
    } else if (sAp >= 0) {
        pouchSetAP((s16)sAp);
        sAp = -1;
    }
    return EVT_RETURN_DONE;
}

static const char* trGame(const char* english) {
#ifdef TTYD_BACKEND_AURORA
    return portTrGame(english);
#else
    return english; /* the headless build has no translations */
#endif
}

/* Grubba's and (after chapter 3) Jolene's lines for the remake's conditions,
 * in Paper Cut's own words, following their booking speech (stg3_tou_107_00 /
 * stg3_tou_re_361, which end with <o>); the short texts as the condition banner and the booking
 * notice show them ("The promoter asks that you [...]") */
const char* portRulesMsg(const char* tag) {
    if (tag == NULL || strncmp(tag, "pc_rules_", 9) != 0) {
        return NULL;
    }
    if (strcmp(tag, "pc_rules_tou_free") == 0) {
        return trGame("<p>\nIt's the title match, son!\nNo special conditions this\ntime. Just beat the champ!\n<k>\n"
                      "<p>\nNow go on out there an'\nbring the house down!\n<k>");
    }
    if (strcmp(tag, "pc_rules_tou_free_re") == 0) {
        return trGame("<p>\nThis is the title match, so\nthere are no special\nconditions. Just win!\n<k>\n"
                      "<p>\nNow go out there and bring\nthe house down, all right?\n<k>");
    }
    if (strcmp(tag, "pc_rules_tou_partner") == 0) {
        return trGame("<p>\nHere's the deal, son: this time\nI want your partner to use\none of their FP moves, OK?\n<k>\n"
                      "<p>\nThose iron boys don't feel a\nthing from your boots, so\nlet your buddy shine!\n<k>");
    }
    if (strcmp(tag, "pc_rules_tou_partner_re") == 0) {
        return trGame("<p>\nOne thing: for this battle,\nI'd like your partner to use\none of their FP moves, OK?\n<k>\n"
                      "<p>\nNow go out there and bring\nthe house down, all right?\n<k>");
    }
    if (strcmp(tag, "pc_rules_tou_cp_partner") == 0) {
        return trGame("Have your partner use an\nFP move at least once!");
    }
    if (strcmp(tag, "pc_rules_tou_cp_free") == 0) {
        return trGame("Just win the match!");
    }
    /* $TTYD_GLITZ_RULE (tests only): the booking speech, whatever the condition */
    if (strcmp(tag, "pc_rules_tou_test") == 0 || strcmp(tag, "pc_rules_tou_test_re") == 0) {
        return "<p>\nThe test's condition this time.\n<k>";
    }
    return NULL;
}

/* --- The stagehand ("rules_tremor_stagehand") ---
 * An enemy's quake (a move on every grounded unit of Mario's side: Gloomtail's
 * and Magnus 2.0's, any move like them) aimed at a partner who can't act
 * (asleep, stopped, frozen, flipped): a Toad stagehand runs on, carries the
 * partner off-stage before the shake lands (no target there for it or for
 * the rest of the enemies' phase) and carries them back as Mario's side's next
 * phase begins. The Toad is the game's own (c_kinopio, its run). */

enum { HAND_IDLE, HAND_OFF_IN, HAND_OFF_OUT, HAND_AWAY, HAND_BACK_IN, HAND_BACK_OUT };

#define HAND_EDGE (-460.0f)   /* where the stagehand comes on and goes off */
#define HAND_AWAY_X (-900.0f) /* the partner's place off-stage */
#define HAND_SPEED 10.0f      /* a run's step a frame */
#define HAND_LIFT 34.0f       /* the partner held over the Toad's head */

static struct {
    int state;
    BattleUnit* partner;
    int pose;
    char poseFile[64];
    float x, y, z;
    int facingRight;
} sHand = {HAND_IDLE, NULL, -1, "", 0.0f, 0.0f, 0.0f, 0};

/* the stagehand's running sound (the audience's run, a loop: nothing stops it by itself, so it is his to stop) */
static s32 sHandSfx = -1;

static void handSfxOff(void) {
    if (sHandSfx != -1 && psndSFXChk(sHandSfx) == 0) {
        psndSFXOff(sHandSfx);
    }
    sHandSfx = -1;
}

static int handPoseOurs(void) {
    const AnimationPose* p;
    if (sHand.pose < 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(sHand.pose);
    return (p->flags & ANIM_POSE_FLAG_USED) && strcmp(animPoseGetAnimBaseDataPtr(sHand.pose)->fileName, sHand.poseFile) == 0;
}

static void handReset(void) {
    if (handPoseOurs()) {
        animPoseRelease(sHand.pose);
    }
    handSfxOff();
    sHand.state = HAND_IDLE;
    sHand.partner = NULL;
    sHand.pose = -1;
}

static int isQuake(const BattleWeapon* w) {
    return w != NULL && (w->targetClassFlags & TARGET_CLASS_MULTIPLE) &&
           (w->targetPropertyFlags & (TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_FLOATING_2));
}

static int helpless(BattleUnit* u) {
    return u != NULL && u->currentHp > 0 && !BtlUnit_CanActStatus(u);
}

static void handRun(int right) {
    sHand.facingRight = right;
    if (handPoseOurs()) {
        animPoseSetAnim(sHand.pose, "KNP_R_1", TRUE);
    }
    handSfxOff();
    sHandSfx = psndSFXOn_3D("SFX_AUDIENCE_RUN1", &sHand.partner->position);
}

static void stagehandTargets(BattleWorkWeaponTargets* d) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* attacker;
    BattleUnit* partner;
    int i, n = 0, aimed = 0;
    if (wp == NULL || d->numTargets <= 0) {
        return;
    }
    if (!on("rules_tremor_stagehand")) {
        attacker = BattleGetUnitPtr(wp, d->unitId);
        partner = BattleGetPartyPtr(wp);
        if (attacker != NULL && attacker->alliance == 1 && isQuake(d->weapon) && helpless(partner)) {
            portRuleTrace("rules_tremor_stagehand", 0, "a quake at a helpless partner: no stagehand");
        }
        return;
    }
    attacker = BattleGetUnitPtr(wp, d->unitId);
    partner = BattleGetPartyPtr(wp);
    if (attacker == NULL || attacker->alliance != 1 || partner == NULL) {
        return;
    }
    for (i = 0; i < d->numTargets; i++) {
        aimed |= BattleGetUnitPtr(wp, d->targets[d->targetIndices[i]].unitIdx) == partner;
    }
    if (!aimed) {
        return;
    }
    if (sHand.state == HAND_IDLE) {
        if (!isQuake(d->weapon) || !helpless(partner)) {
            return;
        }
        sHand.partner = partner;
        sHand.x = HAND_EDGE;
        sHand.y = partner->homePosition.y;
        sHand.z = partner->homePosition.z + 8.0f; /* in front of the partner */
        sHand.pose = animPoseEntry("c_kinopio", 1);
        if (sHand.pose >= 0) {
            snprintf(sHand.poseFile, sizeof(sHand.poseFile), "%s", animPoseGetAnimBaseDataPtr(sHand.pose)->fileName);
        }
        sHand.state = HAND_OFF_IN;
        handRun(1);
        printf("[rules] stagehand: the partner carried off before the quake\n");
        fflush(stdout);
        portRuleTrace("rules_tremor_stagehand", 1, "a quake at a helpless partner: the stagehand carries them off");
    } else if (sHand.partner != partner || sHand.state == HAND_BACK_OUT) {
        return;
    }
    /* off-stage (or on the way): nothing of the enemies' reaches them */
    for (i = 0; i < d->numTargets; i++) {
        if (BattleGetUnitPtr(wp, d->targets[d->targetIndices[i]].unitIdx) != partner) {
            d->targetIndices[n++] = d->targetIndices[i];
        }
    }
    d->numTargets = (s8)n;
}

int portRulesStagehandWait(int phase) {
    if (sHand.state == HAND_IDLE || phase == BATTLE_PHASE_ENEMY || phase == BATTLE_PHASE_AFTER_ENEMY) {
        return 0;
    }
    if (sHand.state == HAND_AWAY) {
        sHand.state = HAND_BACK_IN;
        sHand.x = HAND_EDGE;
        handRun(1);
    }
    return sHand.state != HAND_BACK_OUT;
}

static void handDisp(CameraId cam, void* param) {
    Mtx m, r;
    (void)cam;
    (void)param;
    if (!handPoseOurs()) {
        return;
    }
    MTXScale(m, 1.0f, 1.0f, 1.0f);
    MTXRotRad(r, 'y', sHand.facingRight ? 3.14159265f : 0.0f);
    MTXConcat(r, m, m);
    MTXTrans(r, sHand.x, sHand.y, sHand.z);
    MTXConcat(r, m, m);
    animPoseDrawMtx(sHand.pose, m, 1, 0.0f, 2.0f);
    animPoseDrawMtx(sHand.pose, m, 2, 0.0f, 2.0f);
    animPoseDrawMtx(sHand.pose, m, 3, 0.0f, 2.0f);
}

static void stagehandFrame(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* partner;
    if (sHand.state == HAND_IDLE) {
        return;
    }
    if (seqGetSeq() != SEQ_BATTLE || wp == NULL || (partner = BattleGetPartyPtr(wp)) != sHand.partner) {
        /* the battle over (its poses already let go), or the partner gone or
         * changed: no one to carry */
        if (seqGetSeq() != SEQ_BATTLE) {
            sHand.pose = -1;
        }
        handReset();
        return;
    }
    switch (sHand.state) {
        case HAND_OFF_IN: /* runs on to the partner */
            sHand.x += HAND_SPEED;
            if (sHand.x >= partner->position.x) {
                sHand.x = partner->position.x;
                sHand.state = HAND_OFF_OUT;
                handRun(0);
            }
            break;
        case HAND_OFF_OUT: /* and off with them overhead */
            sHand.x -= HAND_SPEED;
            partner->position.x = sHand.x;
            partner->position.y = sHand.y + HAND_LIFT;
            if (sHand.x <= HAND_EDGE) {
                sHand.state = HAND_AWAY;
                handSfxOff(); /* (off stage: his run heard no more) */
            }
            break;
        case HAND_AWAY:
            partner->position.x = HAND_AWAY_X;
            partner->position.y = sHand.y;
            break;
        case HAND_BACK_IN: /* back on, carrying them home */
            sHand.x += HAND_SPEED;
            partner->position.x = sHand.x;
            partner->position.y = sHand.y + HAND_LIFT;
            if (sHand.x >= partner->homePosition.x) {
                partner->position = partner->homePosition;
                sHand.state = HAND_BACK_OUT;
                handRun(0);
            }
            break;
        case HAND_BACK_OUT:
            sHand.x -= HAND_SPEED;
            if (sHand.x <= HAND_EDGE) {
                handReset();
                return;
            }
            break;
    }
    if (sHand.state != HAND_AWAY && handPoseOurs()) {
        Vec pos = {sHand.x, sHand.y, sHand.z};
        animPoseMain(sHand.pose);
        dispEntry(CAMERA_3D, dispCalcZ(&pos), 1, handDisp, NULL);
    }
}

/* --- Auto-win much weaker fights ("auto_win_weak") --- */

/* Mario's level at least this far over the group's strongest: below it every
 * Star Point is 0 anyway (BtlUnit_GetExp), so the fight only cost time */
#define AUTO_WIN_GAP 10

static NpcEntry* sTouched;

void portRulesFieldTouch(NpcEntry* npc) {
    sTouched = npc;
}

/* the hearts, flowers and item a won fight leaves (battle_information.c
 * BattleInformationSetDropMaterial, from the pouch's HP and FP: there is no
 * battle Mario; Item Hog's own extra drop left out) */
static void autoWinDrops(NpcBattleInfo* setup) {
    BattleGroupSetup* group = setup->groupSetup;
    PointDropData* t;
    const int stat[2] = {pouchGetHP() * 100 / (pouchGetMaxHP() > 0 ? pouchGetMaxHP() : 1),
                         pouchGetFP() * 100 / (pouchGetMaxFP() > 0 ? pouchGetMaxFP() : 1)};
    int k, i, n, r, held, random, none, hog;
    for (k = 0; k < 2; k++) {
        int pct = stat[k] > 100 ? 100 : stat[k];
        int drops = 0;
        for (t = k == 0 ? group->hpDropTable : group->fpDropTable; t != NULL && t->maxStatPercent; t++) {
            if (pct <= t->maxStatPercent) {
                if (irand(100) < t->overallDropChance) {
                    for (n = t->numDrops; n != 0; n--) {
                        drops += irand(100) < t->dropChance;
                    }
                }
                break;
            }
        }
        if (k == 0) {
            setup->heartsDropped = drops;
        } else {
            setup->flowersDropped = drops;
        }
    }
    held = group->heldItemWeight;
    random = group->randomItemWeight;
    none = group->noItemWeight;
    hog = pouchEquipCheckBadge(ITEM_ITEM_HOG);
    if (hog >= 1) {
        held *= hog + 1;
        random *= hog + 1;
    }
    setup->itemDropped = 0;
    if (random + held + none <= 0) {
        return;
    }
    r = irand(random + held + none);
    if (r < random) {
        ItemDropData* d = group->enemyData->itemDropTable;
        ItemDropData* p;
        int sum = 0;
        for (p = d; p != NULL && (p->dropWeight > 0 || p->type != 0); p++) {
            sum += p->dropWeight;
        }
        if (sum > 0) {
            r = irand(sum);
            for (; d->dropWeight > 0 || d->type != 0; d++) {
                if ((r -= d->dropWeight) < 0) {
                    setup->itemDropped = d->type;
                    break;
                }
            }
        }
    } else if (r < random + held) {
        for (n = i = 0; i < 8; i++) {
            n += setup->heldItems[i] != 0;
        }
        if (n > 0) {
            r = irand(n);
            for (i = 0; i < 8; i++) {
                if (setup->heldItems[i] && --r < 0) {
                    setup->itemDropped = setup->heldItems[i];
                    break;
                }
            }
        }
    }
}

int portRulesAutoWin(NpcEntry* npc, FieldBattleInfo* info) {
    NpcEntry* touched = sTouched;
    PouchData* pouch = pouchGetPtr();
    MarioWork* mario = marioGetPtr();
    BattleGroupSetup* group;
    int i, top = 0, coins = 0, exp = 0, foes = 0;
    /* story mode's own (portStoryMode 2): any ordinary fight, with its Star Points */
    const int story = portStoryMode() == 2;
    sTouched = NULL;
    if (npc != NULL && npc == touched) { /* (tests, $TTYD_RULE_TRACE: the rule asked at a field enemy's touch) */
        portRuleTrace("auto_win_weak", on("auto_win_weak"), "a field enemy touched: %s",
                      on("auto_win_weak") ? "won at once when it is weak" : "the battle");
    }
    /* only a field enemy Mario ran into (no scripted fight), only Mario, and
     * never in the Pit, Master Quest, a challenge or online */
    if ((!on("auto_win_weak") && !story) || npc == NULL || npc != touched || pouch == NULL || mario == NULL ||
        mario->characterId != 0 || (group = npc->battleInfo.groupSetup) == NULL || group->enemyData == NULL) {
        return 0;
    }
    if (strncmp(gp->currentMapName, "jon", 3) == 0 || portMasterQuestOn() || portStateSyncOn() ||
        portChallenge("challenge_ohko") || portChallenge("challenge_guard") || portChallenge("challenge_commands") ||
        portChallenge("challenge_no_battle_items")) {
        return 0;
    }
    /* the fights the game itself won't let Bump Attack end, or never lets Mario run from */
    if (npc->battleInfo.battleFlags & (NPC_BATTLE_NO_BUMP_ATTACK | NPC_BATTLE_NO_ESCAPE)) {
        return 0;
    }
    for (i = 0; i < group->numEnemies; i++) {
        const BattleUnitSetup* u = &group->enemyData[i];
        if (u->unitKindParams == NULL || u->alliance != 1) {
            continue;
        }
        if (bossCoins(u->unitKindParams->unitType) != 0) {
            return 0; /* a boss */
        }
        top = u->unitKindParams->level > top ? u->unitKindParams->level : top;
        foes++;
    }
    if (story) {
        /* the Star Points the fight would give (BtlUnit_GetExp for each enemy: half the levels it is over
         * Mario's, by the group's size, and its kind's bonus); a fight that would level Mario up plays itself
         * instead, so the level-up comes as ever */
        const float scale = foes <= 2 ? 1.0f : foes == 3 ? 1.1f : foes == 4 ? 1.3f : 1.5f;
        for (i = 0; i < group->numEnemies; i++) {
            const BattleUnitKind* k = group->enemyData[i].unitKindParams;
            if (k == NULL || group->enemyData[i].alliance != 1) {
                continue;
            }
            /* (level sync's own floor too: port/toggles.h) */
            exp += portLevelSyncExp(
                pouch->level > k->level ? 0 : (int)(scale * (float)(k->level - pouch->level) / 2.0f) + k->bonusExp,
                k->bonusExp, group->numEnemies);
        }
        if (pouch->starPoints + exp >= 100) {
            return 0;
        }
    } else if (top + AUTO_WIN_GAP > pouch->level || portLevelSyncOn()) {
        /* (level sync on: the enemies are raised to Mario's level and pay, so not much weaker) */
        return 0;
    }
    /* a won battle's coins (BtlUnit_GetCoin for each enemy; the field's
     * fbatBattleMode multiplies them as after a battle) and drops */
    for (i = 0; i < group->numEnemies; i++) {
        const BattleUnitKind* k = group->enemyData[i].unitKindParams;
        int b;
        if (k == NULL || group->enemyData[i].alliance != 1) {
            continue;
        }
        coins += k->baseCoin;
        for (b = 0; b < k->bonusCoin; b++) {
            coins += irand(100) < k->bonusCoinRate;
        }
    }
    if (npc->battleInfo.battleFlags & NPC_BATTLE_NO_COINS) {
        coins = 0;
    }
    BattleInfomationSetBattleSetupInfo(info, &npc->battleInfo);
    info->coins = (u32)coins;
    autoWinDrops(&npc->battleInfo);
    pouch->starPoints = (s16)(pouch->starPoints + exp);
    printf("[rules] auto-win%s: group level %d, Mario %d, %d coins, %d Star Points\n", story ? " (story mode)" : "",
           top, pouch->level, coins, exp);
    fflush(stdout);
    return 1;
}

/* --- Story mode ("story_mode", port/include/port/rules.h) --- */

int portStoryMode(void) {
    const int mode = portLabOn("story_mode") ? portGameplus("story_mode") : 0;
    if (mode == 0 || gp == NULL || portStateSyncOn() || portMasterQuestOn() ||
        strncmp(gp->currentMapName, "jon", 3) == 0 || portChallenge("challenge_ohko") ||
        portChallenge("challenge_guard") || portChallenge("challenge_commands") ||
        portChallenge("challenge_no_battle_items")) {
        return 0;
    }
    return mode;
}

int portStoryModeBattle(void) {
    return gp != NULL && gp->inBattle && _battleWorkPointer != NULL && !portVersusOn() && portStoryMode() != 0;
}

/* --- Less flashing ("less_flashing") --- */

int portRulesFlashAlpha(int alpha) {
    return on("less_flashing") ? alpha / 4 : alpha;
}

void portRulesFrame(void) {
    portRoomWarpFrame(); /* practice_more_pc.c: a warp asked for */
    portPracticeJumpFrame(); /* practice_jump_pc.c: a jump to a chapter asked for (and its question) */
    dooplissShroom();
    stagehandFrame();
    fpPreview();
    immuneCross();
    portBattleOrderFrame(); /* battle_order_pc.c: turn order and enemy intent */
    sleepySheep(on("rules_sleepy_sheep"));
    pitShop(on("rules_pit_shop"));
    bossSeen();
}
