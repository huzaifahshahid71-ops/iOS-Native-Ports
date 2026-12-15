/* Boss rush and endless Glitz Pit (port/include/port/modes.h): the game's own
 * battle setups, fought one after another. Each fight is on a map the mode
 * adds to the mods' new maps (port/mods/mods.cpp): named for the boss's area,
 * with one of its maps' files, so the map change loads the area's REL and its
 * battle table; the map's only script starts the battle with an invisible
 * stand-in NPC (as the area's own scripts do: evt_npc_set_battle_info, then
 * evt_npc_battle_start) and, after it, goes on to the next map. */
#include "port/place_names.h"
#include "port/scene_describe.h"
#include "port/modes.h"
#include "port/boss_rush2.h"
#include "port/mode_leave.h"
#include "port/results.h"
#include "port/playbill.h"
#include "port/replay.h"
#include "port/tr.h"
#include "port/moderun.h"
#include "port/pm64.h"
#include "port/pm64_foes.h"
#include "port/pm64_media.h"
#include "port/playmodes.h"
#include "port/postgame.h"
#include "port/postgame_extra.h"
#include "port/hud.h"
#include "port/mode_hud.h"
#include "port/raid.h"
#include "port/pit1000.h"
#include "port/field_trials.h"
#include "port/glitz_career.h"
#include "port/rogue.h"
#include "port/levels.h"
#include "port/dojo.h"
#include "port/directors_cut.h"
#include "port/map_edits.h"
#include "port/mods.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "port/settings.h"
#include "port/labs.h"
#include "port/statesync.h"
#include "port/special_places.h"
#include "port/badge_try.h" /* a badge shop's try lends the pouch */
#include "battle/battle.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "driver/windowdrv.h"
#include "port/overlay_place.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "driver/windowdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_npc.h"
#include "evt/evt_pouch.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "party.h"
#include "mario/mario_pouch.h"
#include "data/item_data.h"
#include "mario/mariost.h"
#include "system.h"
#include "port/title_menu.h"
#include "port/world_entrances.h"
#include "port/together.h"
#include "port/battlex.h"
#include "port/fast_travel.h"
#include "port/versus.h"
#include "pmario_sound.h"

#include "port/run_clock.h"
#include <SDL3/SDL_timer.h>
#include <stdio.h>

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture */
#include <stdlib.h>
#include <string.h>

/* One fight: the mode's map (area prefix: the area's REL), the map whose
 * files it reads, the area battle table's entry, and the name shown. */
typedef struct ModeFight {
    const char* map;
    const char* files;
    s32 battle;
    const char* name;
    s32 pm64; /* a Paper Mario 64 boss (port/include/port/pm64_foes.h): its index + 1; 0: the area's battle */
} ModeFight;

/* The bosses in story order (each area's btlsetup_<area>_tbl) */
static const ModeFight kBosses[] = {
    {"gor_m0", "gor_00", 2, "Lord Crump"},
    {"tik_m0", "tik_02", 3, "Blooper"},
    {"hei_m0", "hei_10", 19, "Gold Fuzzy"},
    {"gon_m0", "gon_11", 20, "Hooktail"},
    {"win_m0", "win_00", 4, "the Shadow Sirens"},
    {"mri_m0", "mri_20", 20, "Magnus von Grapple"},
    {"tou_m0", "tou_03", 23, "Macho Grubba"},
    {"jin_m0", "jin_04", 5, "Doopliss"},
    {"muj_m0", "muj_12", 4, "Cortez"},
    {"muj_m1", "muj_12", 5, "Lord Crump"},
    {"rsh_m0", "rsh_06_a", 1, "Smorg"},
    {"aji_m0", "aji_00", 5, "Magnus von Grapple 2.0"},
    {"las_m0", "las_26", 14, "Gloomtail"},
    {"las_m1", "las_28", 15, "Sir Grodus"},
    {"las_m2", "las_28", 13, "Bowser and Kammy"},
    {"las_m3", "las_29", 16, "the Shadow Queen"},
};
#define BOSS_COUNT ((s32)(sizeof(kBosses) / sizeof(kBosses[0])))

/* Boss refights: the story's progress (GSW 0) from which each boss counts as
 * beaten on this file, kBosses' order. The Shadow Queen: after the battle,
 * as a file saved after the credits is. */
static const s32 kBeatenAt[] = {
    STORY_STG0_19_BLOOPER_BATTLE,      /* Lord Crump (the prologue's, before Blooper) */
    STORY_STG0_19_BLOOPER_BATTLE + 1,  /* Blooper */
    STORY_STG1_06_01_GOLD_FUZZY + 1,   /* Gold Fuzzy */
    STORY_STG1_16_HOOKTAIL + 1,        /* Hooktail */
    STORY_STG2_08_SHADOW_SIRENS_LOSE,  /* the Shadow Sirens */
    STORY_STG2_22_LORD_CRUMP_APPEARS + 1, /* Magnus von Grapple */
    STORY_STG3_33_03_PEACH_GRODUS,     /* Macho Grubba (chapter 3 done) */
    STORY_STG4_15_DOOPLISS_BATTLE_2 + 1, /* Doopliss */
    STORY_STG5_33_CORTEZ_AND_THE_TREASURE + 1, /* Cortez */
    STORY_STG5_58_FAIR_WINDS,          /* Lord Crump (chapter 5's) */
    STORY_STG6_48_SMORG_MIASMA + 1,    /* Smorg */
    STORY_STG7_20_LORD_CRUMP_DEFEATED + 1, /* Magnus von Grapple 2.0 */
    STORY_STG8_04_GLOOMTAIL + 1,       /* Gloomtail */
    STORY_STG8_16_SHADOW_QUEEN,        /* Sir Grodus */
    STORY_STG8_16_SHADOW_QUEEN,        /* Bowser and Kammy */
    STORY_STG8_END_AFTER_THE_BATTLE,   /* the Shadow Queen */
};
_Static_assert(sizeof(kBeatenAt) / sizeof(kBeatenAt[0]) == sizeof(kBosses) / sizeof(kBosses[0]), "one per boss");

/* Paper Mario 64's bosses, after the game's own with "pm64_bosses" on (pm64_bosses_aurora.c): each on the
 * stage of a boss rush map (its battle entry gives the stage); refights once the story is over. The first ten
 * are the rush's; the eleventh, the Koopa Bros.' rematch (port/include/port/pm64.h), is the boss list's, the
 * board's and the story's only. */
static const ModeFight kPm64Fights[] = {
    {"hei_m0", "hei_10", 19, NULL, 1},   {"gon_m0", "gon_11", 20, NULL, 2},   {"muj_m0", "muj_12", 4, NULL, 3},
    {"jin_m0", "jin_04", 5, NULL, 4},    {"tou_m0", "tou_03", 23, NULL, 5},   {"las_m0", "las_26", 14, NULL, 6},
    {"rsh_m0", "rsh_06_a", 1, NULL, 7},  {"aji_m0", "aji_00", 5, NULL, 8},    {"las_m2", "las_28", 13, NULL, 9},
    {"las_m2", "las_28", 13, NULL, 10},
    {"gon_m0", "gon_11", 20, NULL, 2}, /* the Koopa Bros.' rematch: their stage and boss again */
};
#define PM64_FIGHTS ((s32)(sizeof(kPm64Fights) / sizeof(kPm64Fights[0])))
_Static_assert(PM64_FIGHTS == PM64_BOSS_FIGHTS, "the beaten marks: one per fight (port/include/port/pm64.h)");
#define PM64_RUSH_FIGHTS PM64_BOSS_RUSH_FIGHTS /* (the rush's and the refights': not the rematch) */
_Static_assert(PM64_BOSS_FIGHTS - 1 == PM64_FIGHT_KOOPA_BROS_REMATCH, "the rematch is the last fight");

const char* portPm64FightEnglish(int fight) {
    if (fight == PM64_FIGHT_KOOPA_BROS_REMATCH) {
        return "Koopa Bros. (rematch)";
    }
    return fight >= 0 && fight < PM64_FIGHTS ? portPm64BossEnglish(kPm64Fights[fight].pm64 - 1) : "";
}
USER_FUNC(evt_pm64boss_battle); /* pm64_bosses_aurora.c */

/* the lists' bosses (the refights', the rush's by default): the story's, Paper Mario 64's after with
 * "pm64_bosses" on */
static s32 bossCount(void) {
    return BOSS_COUNT + (portPm64BossesOn() ? PM64_RUSH_FIGHTS : 0);
}

/* the running boss rush's: Paper Mario 64's taken in as it started (the setting on, or "Start at" one of them) */
static int sRushPm64;

static s32 rushCount(void) {
    return BOSS_COUNT + (sRushPm64 ? PM64_RUSH_FIGHTS : 0);
}

/* Boss Rush 2.0 (port/include/port/boss_rush2.h): the tier asked for (__atomic), and the run's time at each boss
   beaten. Its remixes are the story's sixteen, in kBosses' order (boss_rush2_aurora.c's kRemix) */
static int sStartRemix;
static unsigned long long sSplits[16];
_Static_assert(sizeof(kBosses) / sizeof(kBosses[0]) == 16, "Boss Rush 2.0 remixes these sixteen, in this order");


/* "Start at" (portModeRushStart): 0..BOSS_COUNT-1 the story's bosses, BOSS_COUNT Paper Mario 64's only */
static int sRushFrom; /* __atomic (the settings page's thread) */

int portModeRushStartCount(void) {
    return BOSS_COUNT + (portPm64BossesReady() ? 1 : 0);
}

const char* portModeRushStartName(int choice) {
    if (choice == BOSS_COUNT) {
        return "Paper Mario 64 bosses only";
    }
    return choice >= 0 && choice < BOSS_COUNT ? kBosses[choice].name : "";
}

int portModeRushStart(void) {
    const int c = __atomic_load_n(&sRushFrom, __ATOMIC_SEQ_CST);
    return c >= 0 && c < portModeRushStartCount() ? c : 0;
}

void portModeRushStartSet(int choice) {
    __atomic_store_n(&sRushFrom, choice >= 0 && choice < portModeRushStartCount() ? choice : 0, __ATOMIC_SEQ_CST);
}

static const ModeFight* bossAt(s32 i) {
    static ModeFight f;
    if (i < BOSS_COUNT) {
        return &kBosses[i];
    }
    f = kPm64Fights[i - BOSS_COUNT];
    f.name = portPm64FightEnglish(i - BOSS_COUNT);
    return &f;
}

static char sReturnMap[16]; /* the room a mode started in (a refight's end and a stop come back to it) */
static Vec sReturnPos;      /*   and where Mario stood in it */
static int sReturnPosAsked; /*   put back once he's free there again */
static s32 sRefightBoss;
/* __atomic: the Paper Mario 64 refight asked for is its boss's first fight (portModePm64FightAs: Jr. Troopa's prologue
   fight, PM64_BOSS_FLAG_EARLY); and the one running is. (A story meeting in Rogueport is no refight: an ordinary
   battle on the boss's field NPC, pm64_story_aurora.c.) */
static int sEarlyAsk;
static int sEarlyRun;

static int isPm64Fight(s32 i) {
    return i >= BOSS_COUNT && i < BOSS_COUNT + PM64_FIGHTS;
}

/* The Glitz Pit: tou_03's files and REL (seq_mapchange.c); the teams are
 * btlsetup_tou_tbl's 1-22, the ranking's 20th to the top (Grubba is 23) */
static const ModeFight kPitMap = {"tou_m1", "tou_03", 0, NULL};
#define PIT_TEAMS 22
#define PIT_IRON_CLEFTS 10 /* btlsetup_tou_tbl's こうてつウォリアーズ: the Armored Harriers, two Iron Clefts */

/* The Glitz Pit's match conditions (tou2.c's major-league set): rule id, its
 * two parameters, and the condition's text */
static const struct {
    u8 rule, param, param2;
    const char* msg;
} kConditions[] = {
    {18, 5, 5, "stg3_tou_cp_010"},     {1, 1, 1, "stg3_tou_cp_011"},     {3, 1, 1, "stg3_tou_cp_012"},
    {48, 1, 1, "stg3_tou_cp_013"},     {5, 1, 1, "stg3_tou_cp_014"},     {26, 1, 1, "stg3_tou_cp_015"},
    {32, 1, 1, "stg3_tou_cp_016"},     {59, 5, 5, "stg3_tou_cp_017"},    {6, 1, 1, "stg3_tou_cp_019"},
    {11, 20, 20, "stg3_tou_cp_020"},   {43, 3, 3, "stg3_tou_cp_021"},    {65, 3, 3, "stg3_tou_cp_022"},
    {64, 255, 255, "stg3_tou_cp_023"}, {63, 255, 255, "stg3_tou_cp_024"},
};
#define CONDITION_COUNT ((s32)(sizeof(kConditions) / sizeof(kConditions[0])))

static PortModeStatus sStatus;

/* the log's name for the mode running */
static const char* modeName(void) {
    return sStatus.mode == PORT_MODE_BOSS_RUSH ? (sStatus.remix > 0 ? "boss rush 2.0" : "boss rush")
           : sStatus.mode == PORT_MODE_REFIGHT ? "refight"
                                               : "endless pit";
}
static Uint64 sStartedAt;
static s32 sCondition = -1;    /* the Pit match's condition, kConditions index */
static s32 sTeam;              /* the Pit match's team */
static char sTeamName[32];
static PouchData sSavedPouch;  /* the boss rush's: Mario as he was */
static int sPouchSaved;
static int sStopPending; /* a stop asked in a battle (or on the way to one): done as the battle ends */
static int sInFight;     /* the fight's script chose a battle and it hasn't ended yet */

static void stopAndReturn(void);

/* --- Boss modes 2.0 (Lab boss_modes2: port/include/port/modes.h) ----------------------------------------------
 * The run's rules are read as it starts (sStatus.v2): a Lab switched mid-run changes nothing until the next. */

/* par rounds per story boss, kBosses' order (the Shadow Queen's: her first form's three scripted rounds and the
   real fight's six); Paper Mario 64's: 5 each. Rounds are the battle's turn counter, so stalling only adds. */
static const u8 kPar[] = {3, 4, 3, 5, 5, 4, 5, 5, 6, 4, 6, 5, 6, 6, 5, 9};
_Static_assert(sizeof(kPar) == 16, "one par per story boss");
#define PM64_PAR 5
#define BR2_PAR_EXTRA 2 /* Boss Rush 2.0: its two added phases */

/* the badge kits ("badges as loadouts"), worn in this order (the first kept when the lent BP is short) */
static const s16 kKits[PORT_KIT_COUNT][6] = {
    {0},
    {ITEM_POWER_PLUS, ITEM_POWER_JUMP, ITEM_POWER_SMASH, ITEM_CHARGE, ITEM_POWER_RUSH, ITEM_CLOSE_CALL},
    {ITEM_DEFEND_PLUS, ITEM_DAMAGE_DODGE, ITEM_HP_PLUS, ITEM_FEELING_FINE, ITEM_LAST_STAND, ITEM_HAPPY_HEART},
    {ITEM_FP_PLUS, ITEM_FLOWER_SAVER, ITEM_QUAKE_HAMMER, ITEM_MULTIBOUNCE, ITEM_HAPPY_FLOWER, ITEM_FIRE_DRIVE},
    {ITEM_SUPER_APPEAL, ITEM_TIMING_TUTOR, ITEM_POWER_BOUNCE, ITEM_REFUND, ITEM_PRETTY_LUCKY, ITEM_SIMPLIFIER},
};

static int sV2Kit, sV2Rest, sV2Twists; /* __atomic: the choices for the next rush */

#define V2_FIGHTS 128 /* the results' rows (a Pit run past it keeps its first 128 and counts on) */
static PortModeFight sFights[V2_FIGHTS];
static int sFightCount;
/* the fight under way: its start, what its battles have banked (the Shadow Queen's first), the live sample */
static Uint64 sFightStart;
static Uint64 sFightEnd; /* its battle's result reached (the victory pose not counted, as the run's clock: clockNow) */
static int sBankRounds, sBankDamage;
static struct {
    int seen, rounds, damage, crowd;
} sLive;

int portModeV2On(void) {
    return portLabOn("boss_modes2");
}

void portModeV2Set(int kit, int rest, int twists) {
    __atomic_store_n(&sV2Kit, kit >= 0 && kit < PORT_KIT_COUNT ? kit : 0, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sV2Rest, rest >= 0 && rest < PORT_REST_COUNT ? rest : 0, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sV2Twists, twists & PORT_TWIST_ALL, __ATOMIC_SEQ_CST);
}
int portModeV2Kit(void) {
    return __atomic_load_n(&sV2Kit, __ATOMIC_SEQ_CST);
}
int portModeV2Rest(void) {
    return __atomic_load_n(&sV2Rest, __ATOMIC_SEQ_CST);
}
int portModeV2Twists(void) {
    return __atomic_load_n(&sV2Twists, __ATOMIC_SEQ_CST);
}

int portModeBossPar(int boss) {
    if (boss >= 0 && boss < BOSS_COUNT) {
        return kPar[boss];
    }
    return boss >= BOSS_COUNT && boss < BOSS_COUNT + PM64_FIGHTS ? PM64_PAR : 0;
}

int portModeFightCount(void) {
    return sFightCount < V2_FIGHTS ? sFightCount : V2_FIGHTS;
}

const PortModeFight* portModeFightAt(int i) {
    return i >= 0 && i < portModeFightCount() ? &sFights[i] : NULL;
}

/* each battle frame of a v2 run's fight: its round, the damage taken, the crowd (kept after the battle for its
   end: the last battle frame's) */
static void sampleFight(void) {
    BattleWork* wp = seqGetSeq() == SEQ_BATTLE ? _battleWorkPointer : NULL;
    if (!sStatus.v2 || sStatus.finished || !sInFight || wp == NULL || wp->turnCount <= 0) {
        return;
    }
    if (BattleGetSeq(wp, SEQ_UNKNOWN) >= 3) { /* (3 its end, 4 over: the result, as resultFightEnding) */
        sFightEnd = sFightEnd != 0 ? sFightEnd : portRunClockMs();
    } else {
        sFightEnd = 0; /* (the Shadow Queen's second form: the fight goes on) */
    }
    sLive.seen = 1;
    sLive.rounds = wp->turnCount;
    sLive.damage = wp->actRecord.marioDamageTaken + wp->actRecord.partnerDamageTaken;
    sLive.crowd = wp->audience.maxAudience > 0 ? wp->audience.currentAudienceIntCount * 100 / wp->audience.maxAudience
                                               : 0;
    sStatus.rounds = sBankRounds + sLive.rounds;
}

/* a battle of the fight over (the Shadow Queen's first form, or the fight's last): its sample banked */
static void bankBattle(void) {
    if (sLive.seen) {
        sBankRounds += sLive.rounds;
        sBankDamage += sLive.damage;
    }
    sLive.seen = sLive.rounds = sLive.damage = 0;
}

static void fightBegins(void) {
    sFightStart = portRunClockMs();
    sFightEnd = 0;
    sBankRounds = sBankDamage = 0;
    memset(&sLive, 0, sizeof(sLive));
    sStatus.rounds = 0;
}

/* the fight's row for the results; its medals (a boss fight won) */
static PortModeFight* fightRow(const char* name, int boss, int result) {
    PortModeFight* r = &sFights[sFightCount < V2_FIGHTS ? sFightCount : V2_FIGHTS - 1];
    const int crowd = sLive.crowd;
    bankBattle();
    memset(r, 0, sizeof(*r));
    snprintf(r->name, sizeof(r->name), "%s", name != NULL ? name : "");
    r->boss = boss;
    {
        /* (to its result, as the run's clock: the pose and Star Points after it read as the fight's, and a
           refight's row said 1:23.3 under a run of 1:19.4, J1 11-19) */
        const Uint64 end = sFightEnd != 0 ? sFightEnd : portRunClockMs();
        r->ms = end - sFightStart;
        r->at = end - sStartedAt;
    }
    sFightEnd = 0;
    r->rounds = sBankRounds;
    r->damage = sBankDamage;
    r->crowd = crowd;
    r->par = sStatus.par;
    r->result = result;
    r->condition = -1;
    if (result == 1 && boss >= 0 && r->rounds > 0) {
        r->medals = (r->rounds <= r->par ? PORT_MEDAL_PAR : 0) | (r->damage == 0 ? PORT_MEDAL_UNTOUCHED : 0) |
                    (crowd >= 75 ? PORT_MEDAL_ENCORE : 0);
    }
    if (sFightCount < V2_FIGHTS) {
        sFightCount++;
    }
    printf("[modes2] %s: %s in %d rounds (par %d), damage %d, crowd %d%%, medals%s%s%s%s, %llu ms\n",
           name != NULL ? name : "?", result == 1 ? "won" : result == 3 ? "won, condition broken" : "lost", r->rounds,
           r->par, r->damage, crowd, r->medals & PORT_MEDAL_PAR ? " par" : "",
           r->medals & PORT_MEDAL_UNTOUCHED ? " untouched" : "", r->medals & PORT_MEDAL_ENCORE ? " encore" : "",
           r->medals == 0 ? " none" : "", r->ms);
    fflush(stdout);
    return r;
}

/* the fight's par (the rush's and a refight's boss; Boss Rush 2.0's two phases more) */
static void setPar(void) {
    sStatus.par = sStatus.mode == PORT_MODE_ENDLESS_PIT ? 0 : portModeBossPar(sStatus.step - 1);
    if (sStatus.par > 0 && sStatus.remix > 0) {
        sStatus.par += BR2_PAR_EXTRA;
    }
}

/* the rush's rest after a boss won: Mario and every partner get half (or all) their HP and FP back */
static void restBetween(void) {
    PouchData* p = pouchGetPtr();
    const int num = sStatus.rest == PORT_REST_FULL ? 2 : sStatus.rest == PORT_REST_HALF ? 1 : 0;
    s32 i;
    if (num == 0) {
        return;
    }
#define REST_ADD(cur, max) ((cur) = (s16)((cur) + (max) * num / 2 > (max) ? (max) : (cur) + (max) * num / 2))
    REST_ADD(p->currentHP, p->maximumHP);
    REST_ADD(p->currentFP, p->maximumFP);
    for (i = 1; i <= 7; i++) {
        REST_ADD(p->partyData[i].currentHP, p->partyData[i].maximumHP);
    }
#undef REST_ADD
    printf("[modes2] rest (%s): HP %d/%d, FP %d/%d\n", num == 2 ? "full" : "half", p->currentHP, p->maximumHP,
           p->currentFP, p->maximumFP);
    fflush(stdout);
}

/* a badge worn on the lent pouch (owned too: equippedBadges pairs with the badge list slot for slot,
   pouchEquipBadgeIndex), an owned unworn copy's slot else a free one; moved to the lists' top, the pair together,
   when first: kept when the BP runs short (portModeLendRevise takes the last ones off) */
static void wearBadge(s16 badge, int first) {
    PouchData* p = pouchGetPtr();
    s32 i, slot = -1, empty = -1;
    for (i = 0; i < MAX_BADGES && slot < 0; i++) {
        if (p->badges[i] == badge && p->equippedBadges[i] == ITEM_NULL) {
            slot = i;
        } else if (empty < 0 && p->badges[i] == ITEM_NULL && p->equippedBadges[i] == ITEM_NULL) {
            empty = i;
        }
    }
    if (slot < 0) {
        if (empty < 0) {
            return; /* (no room in the list) */
        }
        slot = empty;
    }
    if (first && slot > 0) {
        memmove(&p->badges[1], &p->badges[0], sizeof(p->badges[0]) * (size_t)slot);
        memmove(&p->equippedBadges[1], &p->equippedBadges[0], sizeof(p->equippedBadges[0]) * (size_t)slot);
        slot = 0;
    }
    p->badges[slot] = badge;
    p->equippedBadges[slot] = badge;
}

/* the rush's kit and twists, on the pouch it lends (saved first: giveLoadout, or v2's own save) */
static void giveKitAndTwists(void) {
    PouchData* p = pouchGetPtr();
    s32 i;
    if (sStatus.kit > PORT_KIT_OWN && sStatus.kit < PORT_KIT_COUNT) {
        memset(p->equippedBadges, 0, sizeof(p->equippedBadges));
        for (i = 0; i < 6; i++) {
            wearBadge(kKits[sStatus.kit][i], 0);
        }
    }
    if (sStatus.twists & PORT_TWIST_DOUBLE_PAIN) {
        wearBadge(ITEM_DOUBLE_PAIN, 1);
    }
    if (sStatus.twists & PORT_TWIST_NO_ITEMS) {
        memset(p->heldItems, 0, sizeof(p->heldItems));
    }
    portModeLendRevise(1);
    printf("[modes2] rush kit %d, rest %d, twists %d: BP %d (%d left), first badge %d\n", sStatus.kit, sStatus.rest,
           sStatus.twists, p->maximumBP, p->availableBP, p->equippedBadges[0]);
    fflush(stdout);
}

/* the fight's NPC: a loss isn't the game's Game Over in a v2 run (back where it started, the pouch back) */
USER_FUNC(evt_mode_v2_flags) {
    NpcEntry* npc = npcNameToPtr_NoAssert("mode_foe");
    (void)event;
    (void)isFirstCall;
    if (sStatus.v2 && !sStatus.finished && npc != NULL) {
        npc->battleInfo.battleFlags |= NPC_BATTLE_LOSS_OK;
    }
    return EVT_RETURN_DONE;
}

/* port/gameplus.h (not included: its PORT_LOADOUT_COUNT is a macro of its own): the endless Pit's scaling, in
   memory only. It once went into the player's own difficulty settings, which any settings save (a volume
   change, a handheld's suspend) wrote out: a quit mid-run kept enemies at 240% HP in the story. */
void portDifficultyOverride(int hpPercent, int attackPercent);

static void stopNow(void);

/* --- the fight's script --- */

USER_FUNC(evt_mode_battle);
USER_FUNC(evt_mode_battle_end);
USER_FUNC(evt_mode_phase2);

/* the fight couldn't be set (a PM64 boss with no stage): the mode stops, and Mario goes back where it started.
 * (It once only asked portModeStop(), which waits for !sInFight; evt_mode_battle had set it and nothing cleared
 * it on this path, so the mode ran on with Mario on its exitless map: a softlock.) */
USER_FUNC(evt_mode_refused) {
    (void)event;
    (void)isFirstCall;
    printf("[modes] fight refused: the mode stops\n");
    fflush(stdout);
    portCoopNotice("The fight couldn't be set up here: the mode stopped.");
    sInFight = 0;
    stopAndReturn(); /* (in the field, from the host map's script: the map change is safe here) */
    return EVT_RETURN_DONE;
}

/* out: 1 when this game is an online co-op guest (the host's game runs the mode; this one follows its world) */
USER_FUNC(evt_mode_coop_guest) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portStateSyncCoopGuest() ? 1 : 0);
    return EVT_RETURN_DONE;
}

/* LW(0): the battle table entry (-1: no mode runs: nothing) */
static EVT_BEGIN(mode_fight_evt)
    WAIT_FRAMES(20)
    CALL(evt_mode_battle, LW(0), LW(1), LW(2), LW(3), LW(4), LW(5))
    IF_INT_EQUAL(LW(0), -1)
        /* an online co-op guest runs no mode of its own: the host's fight comes as a shared battle, whose
           invitation names the host's foe. Its stand-in here (hidden, below the room: the battle itself comes
           from the invitation), or the guest declined "that enemy isn't here" and only ever watched (a dungeon
           master online never had its enemies) */
        CALL(evt_mode_coop_guest, LW(9))
        IF_INT_EQUAL(LW(9), 1)
            CALL(evt_npc_entry, STRING("mode_foe"), STRING("c_kuribo"))
            CALL(evt_npc_flag_onoff, 1, STRING("mode_foe"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
            CALL(evt_npc_set_position, STRING("mode_foe"), 0, -1000, 0)
        END_IF
        RETURN
    END_IF
    CALL(evt_npc_entry, STRING("mode_foe"), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING("mode_foe"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING("mode_foe"), 0, -1000, 0)
    IF_INT_NOT_EQUAL(LW(4), -1)
        CALL(evt_pm64boss_battle, STRING("mode_foe"), LW(4), LW(0), LW(5), LW(6))
        IF_INT_EQUAL(LW(6), 0)
            /* (refused, no stage to fight it on: no battle, and the mode stops) */
            CALL(evt_npc_delete, STRING("mode_foe"))
            CALL(evt_mode_refused)
            RETURN
        END_IF
    ELSE
        CALL(evt_npc_set_battle_info, STRING("mode_foe"), LW(0))
    END_IF
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_npc_set_battle_rule, STRING("mode_foe"), LW(2), LW(3), LW(3))
    END_IF
    CALL(evt_mode_v2_flags) /* (boss modes 2.0: a loss brings Mario back) */
    CALL(evt_npc_battle_start, STRING("mode_foe"))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    /* the Shadow Queen's first form ends interrupted (result 5): her second fight follows, as in las_29 */
    CALL(evt_mode_phase2, LW(0), LW(7))
    IF_INT_NOT_EQUAL(LW(7), -1)
        CALL(evt_pouch_all_party_recovery) /* (the crystal stars' scene heals the party) */
        CALL(evt_npc_set_battle_info, STRING("mode_foe"), LW(7))
        CALL(evt_mode_v2_flags)
        CALL(evt_npc_battle_start, STRING("mode_foe"))
        CALL(evt_npc_wait_battle_end)
        CALL(evt_npc_get_battle_result, LW(0))
    END_IF
    CALL(evt_npc_get_battle_rule_keep_result, LW(1))
    CALL(evt_mode_battle_end, LW(0), LW(1))
    RETURN
EVT_END()

static EVT_BEGIN(mode_map_init)
    SPAWN_EVENT(mode_fight_evt)
    RETURN
EVT_END()

static const ModeFight* currentFight(void) {
    /* (a refight: any of them, the boss list's whatever "pm64_bosses" says) */
    if ((sStatus.mode == PORT_MODE_BOSS_RUSH || sStatus.mode == PORT_MODE_REFIGHT) && sStatus.step >= 1 &&
        sStatus.step <= (sStatus.mode == PORT_MODE_REFIGHT ? BOSS_COUNT + PM64_FIGHTS : rushCount())) {
        return bossAt(sStatus.step - 1);
    }
    if (sStatus.mode == PORT_MODE_ENDLESS_PIT) {
        return &kPitMap;
    }
    return NULL;
}

int portModeStoryPhase2(const char* files, int battle) {
    /* (btlsetup_las_tbl: 16, her first fight, ends by btlevtcmd_InterruptStop(1) in queen_phase_event, her
       first form invincible; 17, the second, is the fight that can be won. It once fought 16 alone:
       every boss rush stopped at her, result 5, and a refight of her could never be won.) */
    if (files != NULL && strncmp(files, "las", 3) == 0 && battle == 16) {
        return 17;
    }
    return -1;
}

/* in: the battle's result; out: the story fight that follows an interrupted one (portModeStoryPhase2), -1 none */
USER_FUNC(evt_mode_phase2) {
    EvtWord* args = event->args;
    const s32 result = evtGetValue(event, args[0]);
    const ModeFight* f = currentFight();
    s32 next = -1;
    (void)isFirstCall;
    if (result == 5 && !sStopPending && sStatus.mode != PORT_MODE_NONE && !sStatus.finished && f != NULL &&
        f->pm64 == 0 && gp != NULL && strcmp(gp->currentMapName, f->map) == 0) {
        next = portModeStoryPhase2(f->files, f->battle);
    }
    if (next >= 0) {
        bankBattle(); /* (boss modes 2.0: the first form's rounds and damage count toward the fight's) */
        sInFight = 1; /* (the second battle: a stop waits for its end again) */
        printf("[modes] %s's first form held off: the second fight, battle %d (step %d)\n",
               f->name != NULL ? f->name : "the boss", (int)next, (int)sStatus.step);
        fflush(stdout);
    }
    evtSetValue(event, args[1], next);
    return EVT_RETURN_DONE;
}

/* out: the battle entry (-1 none), whether a rule applies, the rule and its parameter */
USER_FUNC(evt_mode_battle) {
    EvtWord* args = event->args;
    const ModeFight* f = currentFight();
    s32 battle = -1;
    (void)isFirstCall;
    sInFight = 0;
    if (sStopPending && sStatus.mode != PORT_MODE_NONE && !sStatus.finished) {
        stopAndReturn(); /* (a stop asked on the way here: no battle, back) */
        f = NULL;
    }
    if (f != NULL && strcmp(gp->currentMapName, f->map) == 0) {
        battle = sStatus.mode == PORT_MODE_ENDLESS_PIT ? sTeam : f->battle;
        sInFight = 1; /* (from here to evt_mode_battle_end a stop waits for the battle's end) */
        fightBegins();
        setPar();
    }
    evtSetValue(event, args[0], battle);
    evtSetValue(event, args[1], sStatus.mode == PORT_MODE_ENDLESS_PIT && sCondition >= 0);
    evtSetValue(event, args[2], sCondition >= 0 ? kConditions[sCondition].rule : 0);
    evtSetValue(event, args[3], sCondition >= 0 ? kConditions[sCondition].param : 0);
    evtSetValue(event, args[4], battle >= 0 && f != NULL && f->pm64 > 0 ? f->pm64 - 1 : -1);
    /* a Paper Mario 64 boss fought on its own: a loss isn't the game's Game Over (back where it started) */
    /* (and, "pm64_boss_scale" on, scaled to Mario's level: the boss rush keeps its post-game rule). Run Away: a
       refight's works (fled: back where it started, evt_mode_battle_end); the boss rush's stays off, its rule */
    {
        static int* sScaleOn;
        const int pm64 = sStatus.mode == PORT_MODE_REFIGHT && isPm64Fight(sStatus.step - 1);
        if (sScaleOn == NULL) {
            sScaleOn = portSettingsDeclare("pm64_boss_scale", 1, 0, 1);
        }
        evtSetValue(event, args[5],
                    pm64 ? NPC_BATTLE_LOSS_OK | (sScaleOn != NULL && *sScaleOn ? PM64_BOSS_FLAG_SCALE : 0) |
                               (sEarlyRun ? PM64_BOSS_FLAG_EARLY : 0)
                         : NPC_BATTLE_NO_ESCAPE);
    }
    if (sStatus.mode == PORT_MODE_ENDLESS_PIT && sCondition >= 0) {
        /* the condition's text from the Pit map's own messages (stg3_tou_*), loaded now; looked up
         * before the map change it was the game's red "No messages" */
        sStatus.condition = msgSearch(kConditions[sCondition].msg);
    }
    printf("[modes] map %s: battle %d (step %d, PM64 boss %d)\n", gp->currentMapName, (int)battle, (int)sStatus.step,
           battle >= 0 && f != NULL && f->pm64 > 0 ? (int)f->pm64 - 1 : -1);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* --- the runs --- */

static void restorePouch(void) {
    if (sPouchSaved) {
        *pouchGetPtr() = sSavedPouch;
        sPouchSaved = 0;
        portStatusWinSnap(); /* (the bar counted the loadout's down to the file's on screen, blinking) */
        printf("[modes] the file's pouch back: level %d, HP %d/%d, FP %d/%d\n", pouchGetPtr()->level,
               pouchGetPtr()->currentHP, pouchGetPtr()->maximumHP, pouchGetPtr()->currentFP, pouchGetPtr()->maximumFP);
        fflush(stdout);
    }
    portPm64JoinHold(0); /* (the file's own partners again: the PM64 ones join by them) */
}

static void restoreDifficulty(void) {
    const int* d = portSettingsFind("difficulty");
    if (sStatus.mode == PORT_MODE_ENDLESS_PIT) {
        printf("[modes] the Pit's scaling off: the player's own difficulty again (difficulty %d)\n",
               d != NULL ? *d : -1);
        fflush(stdout);
    }
    portDifficultyOverride(0, 0); /* (it was never changed) */
}

static unsigned long long sStoppedMs; /* the run's clock as its result came (portModeStatus), or 0 */
static unsigned long long clockNow(void);

/* the boss rush's results screen (port/include/port/results.h): Retry starts the same rush again */
static int sRushRetryLoadout, sRushRetryRemix;
static int rushResultAct(unsigned action) {
    const char* why = NULL;
    if (action != PORT_RESULTS_RETRY) {
        return 0;
    }
    if (!(sRushRetryRemix > 0 ? portModeStartRemix(sRushRetryRemix, sRushRetryLoadout, &why)
                              : portModeStart(PORT_MODE_BOSS_RUSH, sRushRetryLoadout, &why))) {
        printf("[modes] the rush's retry refused: %s\n", why != NULL ? why : "?");
        fflush(stdout);
    }
    return 1;
}

unsigned long long portModesRushBest(int loadout, int remix); /* modes.cpp: the best before this run, 0 none */

static void rushResults(int how) {
    static const char* const kKey[PORT_LOADOUT_COUNT] = {"own", "mid", "late"};
    static const char* const kName[PORT_LOADOUT_COUNT] = {"As you are", "Mid-game", "Late game"};
    const int loadout = sStatus.loadout >= 0 && sStatus.loadout < PORT_LOADOUT_COUNT ? sStatus.loadout : 0;
    const int from = sStatus.from > 1 ? sStatus.from : 1;
    const int whole = from == 1 && (how != 1 || sStatus.step >= sStatus.steps);
    const int beatenCount = how == 1 ? sStatus.step - from + 1 : sStatus.step - from;
    char key[48], beaten[32];
    unsigned long long before = 0;
    int i;
    if (sStatus.remix > 0) {
        snprintf(key, sizeof(key), "boss_rush2.%d.%s", sStatus.remix, kKey[loadout]);
    } else {
        snprintf(key, sizeof(key), "boss_rush.%s", kKey[loadout]);
    }
    {
        /* (one mode, Original or Remixed: the remix and its tier in the title, so no subtitle repeats the tier) */
        static const char* const kRemixTitle[PORT_BR2_TIERS] = {"Boss rush (Remixed, Normal)",
                                                                "Boss rush (Remixed, Hard)",
                                                                "Boss rush (Remixed, Expert)"};
        portResultsBegin(key, sStatus.remix > 0 ? kRemixTitle[(sStatus.remix - 1) % PORT_BR2_TIERS] : "Boss rush",
                         how == 1 ? PORT_RESULTS_WON : how == 3 ? PORT_RESULTS_LEFT : PORT_RESULTS_LOST,
                         whole ? 0 : PORT_RESULTS_NO_RECORDS);
    }
    portResultsTime(sStatus.ms, portModesRushBest(loadout, sStatus.remix));
    for (i = from; i <= sStatus.step && i <= 16; i++) {
        const char* name = portModeStepName(i);
        const unsigned long long at = sSplits[i - 1];
        const int done = at != 0 && (i < sStatus.step || how == 1);
        portResultsSplit(name != NULL ? name : "?", done && at > before ? at - before : 0, done);
        before = done ? at : before;
    }
    snprintf(beaten, sizeof(beaten), "%d/%d", beatenCount < 0 ? 0 : beatenCount, sStatus.steps - from + 1);
    portResultsStat("Bosses beaten", beaten);
    portResultsStat("Loadout", kName[loadout]);
    if (from > 1 && portModeStepName(from) != NULL) {
        /* (a rush started part way: where, as the page's Start at row names it) */
        portResultsStat("Start at", portModeStepName(from));
    }
    portResultsBattleStats(NULL);
    if (how != 1 && sStatus.next != NULL) {
        char where[32];
        snprintf(where, sizeof(where), "%d/%d", sStatus.step, sStatus.steps);
        portResultsFell(where, sStatus.next);
    }
    sRushRetryLoadout = loadout;
    sRushRetryRemix = sStatus.remix;
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, rushResultAct);
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

/* the endless Glitz Pit's and a refight's results screens: Retry the same again */
static int sRetryMode, sRetryLoadout, sRetryBoss;
static int modeResultAct(unsigned action) {
    const char* why = NULL;
    int ok;
    if (action != PORT_RESULTS_RETRY) {
        return 0;
    }
    if (sRetryMode == PORT_MODE_REFIGHT) {
        ok = sRetryBoss >= BOSS_COUNT ? portModePm64Fight(sRetryBoss - BOSS_COUNT, sRetryLoadout, &why)
                                      : portModeRefight(sRetryBoss, sRetryLoadout, &why);
    } else {
        ok = portModeStart(sRetryMode, sRetryLoadout, &why);
    }
    if (!ok) {
        printf("[modes] the results' retry refused: %s\n", why != NULL ? why : "?");
        fflush(stdout);
    }
    return 1;
}

static void pitResults(int how) {
    char text[64];
    const int rounds = sStatus.step - 1 > 0 ? sStatus.step - 1 : 0;
    portResultsBegin("endless_pit", "Endless Glitz Pit", how == 3 ? PORT_RESULTS_LEFT : PORT_RESULTS_LOST, 0);
    portResultsSubtitleInts("Round %d", sStatus.step, 0);
    portResultsTime(sStatus.ms, 0);
    portResultsStatInt("Rounds won", rounds, PORT_RESULTS_HIGHER);
    portResultsBattleStats(NULL);
    if (how != 3) {
        char team[64];
        snprintf(team, sizeof(team), portTr("Glitz Pit team %d of %d"), (int)sTeam, PIT_TEAMS);
        snprintf(text, sizeof(text), portTr("Round %d"), sStatus.step); /* (the loss's "Fell at") */
        portResultsFell(text, team);
    }
    sRetryMode = PORT_MODE_ENDLESS_PIT;
    sRetryLoadout = sStatus.loadout;
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, modeResultAct);
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

static void refightResults(int how) {
    char key[48];
    const int boss = sStatus.step - 1;
    snprintf(key, sizeof(key), "refight.%d.%d", boss, sStatus.loadout);
    portResultsBegin(key, "Boss refights",
                     how == 1 ? PORT_RESULTS_WON : how == 3 ? PORT_RESULTS_LEFT : PORT_RESULTS_LOST, 0);
    portResultsSubtitle(sStatus.next);
    portResultsTime(sStatus.ms, how == 1 ? PORT_RESULTS_AUTO : 0);
    portResultsBattleStats(NULL);
    if (how == 2 && sStatus.next != NULL) {
        portResultsFell(NULL, sStatus.next);
    }
    sRetryMode = PORT_MODE_REFIGHT;
    sRetryLoadout = sStatus.loadout;
    sRetryBoss = boss;
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, modeResultAct);
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

/* a run's end on the results screen (how 1 won, 2 lost, 3 left) */
static void modeResults(int how) {
    if (sStatus.mode == PORT_MODE_BOSS_RUSH) {
        rushResults(how);
    } else if (sStatus.mode == PORT_MODE_ENDLESS_PIT) {
        pitResults(how);
    } else if (sStatus.mode == PORT_MODE_REFIGHT) {
        refightResults(how);
    }
}

/* The Playbill (port/include/port/playbill.h, a no-op while its Lab is off): a run ended pays its played reward,
 * its goals and its mastery ranks. Boss modes 2.0's medals (each fight's row) give the ones that need them:
 * a rush won under par (every fight's Par medal), a refight without a scratch, a refight's Par once per boss. */
static void playbillEnd(int how) {
    const int n = portModeFightCount();
    const PortModeFight* last = n > 0 ? portModeFightAt(n - 1) : NULL;
    int i, allPar = sStatus.v2 && n > 0;
    if (sStatus.mode == PORT_MODE_ENDLESS_PIT) {
        const int rounds = sStatus.step - 1;
        portModePlayed(PB_PIT);
        if (rounds >= 50) {
            portModeGoal(PB_PIT, "floor50");
        }
        if (rounds >= 100) {
            portModeGoal(PB_PIT, "floor100");
        }
        if (rounds >= 25) {
            portModeRank(PB_PIT, rounds >= 100 ? 4 : rounds / 25);
        }
        return;
    }
    portModePlayed(PB_BOSSES);
    for (i = 0; i < n; i++) {
        allPar = allPar && (portModeFightAt(i)->medals & PORT_MEDAL_PAR);
    }
    if (sStatus.mode == PORT_MODE_REFIGHT) {
        if (how == 1 && last != NULL && sStatus.v2) {
            if (last->medals & PORT_MEDAL_UNTOUCHED) {
                portModeGoal(PB_BOSSES, "no_damage");
                portModeRank(PB_BOSSES, 3);
            }
            if (last->medals & PORT_MEDAL_PAR) {
                char key[24];
                snprintf(key, sizeof(key), "boss%d_par", last->boss);
                portModeReward(PB_BOSSES, PB_REWARD_BONUS, 5, key);
            }
        }
        return;
    }
    /* (a rush: only a whole one, from the first boss to the last, counts for its goal and ranks) */
    if (how != 1 || sStatus.from > 1 || sStatus.step < sStatus.steps) {
        return;
    }
    if (sStatus.remix > 0) {
        portModeGoal(PB_BOSSES, "rush2");
        portModeRank(PB_BOSSES, sStatus.v2 && (sStatus.twists & PORT_TWIST_NO_ITEMS) ? 5 : 4);
    } else {
        portModeGoal(PB_BOSSES, "rush");
        portModeRank(PB_BOSSES, allPar ? 2 : 1);
    }
    printf("[modes2] playbill: %s%s\n", sStatus.remix > 0 ? "rush2" : "rush", allPar ? ", every boss under par" : "");
    fflush(stdout);
}

static void finish(int how) {
    sStatus.ms = clockNow();
    sStatus.finished = how;
    printf("[modes] %s %s at step %d, %llu ms\n", modeName(), how == 1 ? "won" : "lost", sStatus.step, sStatus.ms);
    fflush(stdout);
    restoreDifficulty();
    restorePouch();
    if (!portReplayPlaying()) {
        playbillEnd(how);
    }
    if (!sStatus.v2) {
        modeResults(how); /* (boss modes 2.0 builds its own, with each fight's medals: modes.cpp v2Results) */
    }
}

/* The next Pit match: a team a little above the round (all of them past the
 * 22nd), a random condition, enemies stronger by 10% each round. */
/* (boss modes 2.0: a rematch, the condition broken, keeps the team: rematch 1) */
static void pitMatch(int rematch);
static void pitNextMatch(void) {
    pitMatch(0);
}

/* boss modes 2.0's Pit scaling: HP +8% and attack +4% a round, to 400% and 250% */
#define PIT2_HP(step) (100 + 8 * ((step) - 1) < 400 ? 100 + 8 * ((step) - 1) : 400)
#define PIT2_ATK(step) (100 + 4 * ((step) - 1) < 250 ? 100 + 4 * ((step) - 1) : 250)

static void pitMatch(int rematch) {
    s32 lo = sStatus.step < PIT_TEAMS ? sStatus.step : PIT_TEAMS - 8;
    s32 hi = sStatus.step + 2 < PIT_TEAMS ? sStatus.step + 2 : PIT_TEAMS;
    if (!rematch) {
        sTeam = lo + irand(hi - lo + 1);
        if (sTeam == PIT_IRON_CLEFTS && !(pouchGetPtr()->partyData[PARTNER_YOSHI].flags & POUCH_PARTY_FLAG_JOINED)) {
            /* (the Armored Harriers, two Iron Clefts: nothing but Yoshi's Gulp hurts them (defence_attr 4 for every
               element), as the story's match has Yoshi hatch for it. Without him the match can't be won, and a Run
               Away only starts it again: bossmodes2_pit_pad fled round 9 23 times. A neighbour team instead) */
            sTeam = sTeam < hi ? sTeam + 1 : sTeam - 1;
            printf("[modes2] pit round %d: the Armored Harriers need Yoshi, who hasn't joined: team %d instead\n",
                   (int)sStatus.step, (int)sTeam);
            fflush(stdout);
        }
    }
    sCondition = portModeRunPitMatch((int)sStatus.step, irand(CONDITION_COUNT), CONDITION_COUNT); /* (tests) */
    sStatus.title = 0;
    if (sStatus.v2) {
        /* title matches: Rawk Hawk (setup 22) every 5th round, Macho Grubba (23) every 10th, each with a condition;
           rounds 1-10 a condition on the odd rounds only, every match after */
        if (sStatus.step % 10 == 0) {
            sTeam = PIT_TEAMS + 1;
            sStatus.title = 2;
        } else if (sStatus.step % 5 == 0) {
            sTeam = PIT_TEAMS;
            sStatus.title = 1;
        } else if (sStatus.step <= 10 && sStatus.step % 2 == 0) {
            sCondition = -1;
        }
        printf("[modes2] pit round %d: team %d%s, %s, strikes %d/%d, fans %d\n", (int)sStatus.step, (int)sTeam,
               sStatus.title == 2 ? " (title match: Macho Grubba)" : sStatus.title == 1 ? " (title match: Rawk Hawk)" : "",
               sCondition >= 0 ? "a condition" : "no condition", sStatus.strikes, PORT_PIT_STRIKES, sStatus.fans);
        fflush(stdout);
    }
    /* the team by its name in the game (exhibition_aurora.c's roster, translated as the Exhibition page's are):
       "Round 1: The Goomba Bros." reads in every language; "Round 1: Glitz Pit team 2 of 22" read as two counts */
    snprintf(sTeamName, sizeof(sTeamName), "Glitz Pit team %d of %d", (int)sTeam, PIT_TEAMS);
    for (int i = 0; i < portExhibitionCount(); i++) {
        if (portExhibitionTeamSetup(i) == (int)sTeam) {
            snprintf(sTeamName, sizeof(sTeamName), "%s", portExhibitionName(i));
            break;
        }
    }
    sStatus.next = sTeamName;
    sStatus.condition = NULL; /* its text once on the Pit's map (evt_mode_battle) */
    {
        const int* d = portSettingsFind("difficulty");
        const int* hp = portSettingsFind("difficulty_enemy_hp");
        const int* atk = portSettingsFind("difficulty_enemy_attack");
        printf("[modes] pit round %d: enemies at %d%% HP, %d%% attack (the mode's own scaling; the player's "
               "settings stay difficulty %d, enemy HP %d%%, attack %d%%)\n",
               (int)sStatus.step, 100 + 10 * (sStatus.step - 1) < 300 ? 100 + 10 * (int)(sStatus.step - 1) : 300,
               100 + 5 * (sStatus.step - 1) < 300 ? 100 + 5 * (int)(sStatus.step - 1) : 300, d != NULL ? *d : -1,
               hp != NULL ? *hp : -1, atk != NULL ? *atk : -1);
        fflush(stdout);
    }
    if (sStatus.v2 && sStatus.title == 2) {
        snprintf(sTeamName, sizeof(sTeamName), "%s", "Macho Grubba"); /* (not in the Exhibition roster) */
    }
    /* (the mode's own percentages over the difficulty, as custom's were: never the player's settings) */
    if (sStatus.v2) {
        portDifficultyOverride(PIT2_HP(sStatus.step), PIT2_ATK(sStatus.step));
        return;
    }
    portDifficultyOverride(100 + 10 * (sStatus.step - 1) < 300 ? 100 + 10 * (sStatus.step - 1) : 300,
                           100 + 5 * (sStatus.step - 1) < 300 ? 100 + 5 * (sStatus.step - 1) : 300);
}

#define HOLD_FADE 10 /* frames of a run start's fade to black (holdDisp) */
/* A run's start: its first map change waits for the black to fade in over the room (HOLD_FADE frames, the
   hold's own); asked at once, the room cut to black in one frame (the map change took it before the fade's
   first frame). The run's clock starts with the map change, as it did when that was at once. */
static int sGoDefer;              /* startNow: goTo keeps the map for later */
static const ModeFight* sGoLater; /* the run's first map, asked once the fade is in */
static int sGoIn;                 /* frames to it */

static void goTo(const ModeFight* f) {
    if (sGoDefer) {
        sGoLater = f;
        return;
    }
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, f->map, NULL);
}

/* Boss modes 2.0: a fight's end (the battle's result and whether the rule was kept, as below). Each fight a row
 * of the results; a loss (the battle's LOSS_OK) back where the run started, never a Game Over; the rush rests
 * between bosses; the Pit's broken condition is a strike and a rematch, its title matches a full rest. */
static void v2Back(const char* dflt) {
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : dflt, NULL);
}

static void v2BattleEnd(s32 result, s32 kept) {
    const int pit = sStatus.mode == PORT_MODE_ENDLESS_PIT;
    const int boss = pit ? -1 : sStatus.step - 1;
    const char* name = pit ? sTeamName : bossAt(boss)->name;
    if (result == 4 && sStatus.mode != PORT_MODE_REFIGHT) {
        goTo(currentFight()); /* fled: the same fight again (its clock and rounds from the start again) */
        return;
    }
    if (result != 1) {
        fightRow(name, boss, 2);
        finish(2);
        v2Back(pit ? "tou_02" : "gor_01");
        return;
    }
    if (sStatus.mode == PORT_MODE_REFIGHT) {
        fightRow(name, boss, 1);
        finish(1);
        v2Back("gor_01");
        return;
    }
    if (!pit) {
        const char* last = getenv("TTYD_MODE_LAST"); /* (tests, as below) */
        fightRow(name, boss, 1);
        if (sStatus.remix > 0 && sStatus.step >= 1 && sStatus.step <= 16) {
            sSplits[sStatus.step - 1] = portRunClockMs() - sStartedAt;
        }
        if (sStatus.step >= rushCount() || (last != NULL && atoi(last) >= 1 && sStatus.step >= atoi(last))) {
            finish(1);
            v2Back("gor_01");
            return;
        }
        restBetween();
        sStatus.step++;
        sStatus.next = bossAt(sStatus.step - 1)->name;
        goTo(bossAt(sStatus.step - 1));
        return;
    }
    {
        const int broken = sCondition >= 0 && kept != 6;
        PortModeFight* r = fightRow(name, -1, broken ? 3 : 1);
        r->condition = sCondition >= 0 ? !broken : -1;
        if (broken) {
            sStatus.strikes++;
            printf("[modes2] pit round %d: the condition broken, strike %d of %d\n", (int)sStatus.step, sStatus.strikes,
                   PORT_PIT_STRIKES);
            fflush(stdout);
            if (sStatus.strikes >= PORT_PIT_STRIKES) {
                finish(2); /* three strikes: Grubba shows Mario out */
                v2Back("tou_02");
                return;
            }
            pitMatch(1); /* the same team again, a new condition */
            goTo(&kPitMap);
            return;
        }
        r->fans = 10 + (sCondition >= 0 ? 5 : 0) + (r->crowd >= 75 ? 5 : 0) + (sStatus.title ? 20 : 0);
        sStatus.fans += r->fans;
        pouchAddCoin(10 + sStatus.step + (sStatus.title ? 30 : 0));
        if (sStatus.title) {
            /* the locker room after a title match: everyone back to full */
            PouchData* p = pouchGetPtr();
            s32 i;
            p->currentHP = p->maximumHP;
            p->currentFP = p->maximumFP;
            for (i = 1; i <= 7; i++) {
                p->partyData[i].currentHP = p->partyData[i].maximumHP;
            }
            printf("[modes2] title match won: a full rest, %d fans in all\n", sStatus.fans);
            fflush(stdout);
        }
        sStatus.step++;
        pitNextMatch();
        goTo(&kPitMap);
    }
}

/* in: the battle's result (1 won, 3 lost, 4 fled), whether the rule was kept (6) */
USER_FUNC(evt_mode_battle_end) {
    EvtWord* args = event->args;
    s32 result = evtGetValue(event, args[0]);
    s32 kept = evtGetValue(event, args[1]);
    (void)isFirstCall;
    sInFight = 0;
    if (sStatus.mode == PORT_MODE_NONE || sStatus.finished) {
        return EVT_RETURN_DONE;
    }
    if (result == 1 && (sStatus.mode == PORT_MODE_BOSS_RUSH || sStatus.mode == PORT_MODE_REFIGHT) &&
        isPm64Fight(sStatus.step - 1)) {
        portPm64BossSetBeaten(sStatus.step - 1 - BOSS_COUNT); /* (its star; in "Beat their boss", its partner) */
    }
    if (sStopPending) {
        stopAndReturn(); /* (asked in the battle: the battle over, the pouch back after it wrote its end) */
        return EVT_RETURN_DONE;
    }
    if (result == 5) {
        /* interrupted, or refused before it began (evt_npc_battle_start: no stage for its entry): a stop and
           back, never finish(2) with Mario left on the mode's exitless map */
        printf("[modes] fight refused (battle result 5): the mode stops\n");
        fflush(stdout);
        portCoopNotice("The fight couldn't be set up here: the mode stopped.");
        stopAndReturn();
        return EVT_RETURN_DONE;
    }
    if (sStatus.v2) {
        v2BattleEnd(result, kept);
        return EVT_RETURN_DONE;
    }
    if (sStatus.mode == PORT_MODE_REFIGHT) {
        /* won or fled: back where it started (a loss is the game's Game Over, as in the story; Paper Mario 64's
           boss lost: back too, the battle's LOSS_OK) */
        if (result == 1 || result == 4 || isPm64Fight(sStatus.step - 1)) {
            finish(result == 1 ? 1 : 2);
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
        } else {
            finish(2);
        }
        return EVT_RETURN_DONE;
    }
    if (result == 4) {
        goTo(currentFight()); /* fled: the same fight again */
        return EVT_RETURN_DONE;
    }
    if (result != 1) {
        finish(2);
        return EVT_RETURN_DONE;
    }
    if (sStatus.mode == PORT_MODE_BOSS_RUSH) {
        /* $TTYD_MODE_LAST=N (tests): the rush ends, won, after its Nth boss (one remixed fight on its own) */
        const char* last = getenv("TTYD_MODE_LAST");
        if (sStatus.step >= 1 && sStatus.step <= 16) { /* (every rush's: its results screen's splits) */
            sSplits[sStatus.step - 1] = portRunClockMs() - sStartedAt;
        }
        if (sStatus.step >= rushCount() || (last != NULL && atoi(last) >= 1 && sStatus.step >= atoi(last))) {
            finish(1);
            /* back where it started, as a stop and a refight's end come back (it once always went to Rogueport:
               a rush begun from the Modes page in Glitzville or Petalburg ended in gor_01) */
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
            return EVT_RETURN_DONE;
        }
        sStatus.step++;
        sStatus.next = bossAt(sStatus.step - 1)->name;
        goTo(bossAt(sStatus.step - 1));
    } else {
        if (sCondition >= 0 && kept != 6) {
            finish(2); /* the condition was broken: the run ends here */
            /* back where it started (the Glitz Pit's lobby, tou_02, when begun there): it once always went to
               tou_02, so a run begun from the Modes page elsewhere left Mario in Glitzville */
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "tou_02", NULL);
            return EVT_RETURN_DONE;
        }
        pouchAddCoin(10 + sStatus.step);
        sStatus.step++;
        pitNextMatch();
        goTo(&kPitMap);
    }
    return EVT_RETURN_DONE;
}

void portModeLendGear(int jump, int hammer) {
    static const s16 kBoots[3] = {ITEM_BOOTS, ITEM_SUPER_BOOTS, ITEM_ULTRA_BOOTS};
    static const s16 kHammers[3] = {ITEM_HAMMER, ITEM_SUPER_HAMMER, ITEM_ULTRA_HAMMER};
    PouchData* p = pouchGetPtr();
    s32 i, n = 0;
    jump = jump < 0 ? 0 : jump > 3 ? 3 : jump;
    hammer = hammer < 0 ? 0 : hammer > 3 ? 3 : hammer;
    /* the file's boots and hammers out (a higher tier would win the recount), the rest kept in order */
    for (i = 0; i < MAX_KEY_ITEMS; i++) {
        const s16 k = p->keyItems[i];
        if (k >= ITEM_BOOTS && k <= ITEM_ULTRA_HAMMER) {
            continue;
        }
        p->keyItems[n++] = k;
    }
    for (i = n; i < MAX_KEY_ITEMS; i++) {
        p->keyItems[i] = ITEM_NULL;
    }
    /* (written straight in, not by pouchGetItem: no item-got hooks for lent gear) */
    if (jump > 0 && n < MAX_KEY_ITEMS) {
        p->keyItems[n++] = kBoots[jump - 1];
    }
    if (hammer > 0 && n < MAX_KEY_ITEMS) {
        p->keyItems[n++] = kHammers[hammer - 1];
    }
    p->jumpLevel = (s8)jump;
    p->hammerLevel = (s8)hammer;
}

void portModeLendRevise(int fitBadges) {
    PouchData* p = pouchGetPtr();
    s32 i, cost = 0;
    for (i = 0; i < MAX_BADGES; i++) {
        cost += itemDataTable[p->equippedBadges[i]].bp_cost;
    }
    for (i = MAX_BADGES - 1; fitBadges && i >= 0 && cost > p->maximumBP; i--) {
        if (p->equippedBadges[i] != ITEM_NULL) {
            cost -= itemDataTable[p->equippedBadges[i]].bp_cost;
            p->equippedBadges[i] = ITEM_NULL;
        }
    }
    pouchReviseMarioParam(); /* (max HP and FP from the base and HP/FP Plus, the BP left) */
    pouchRevisePartyParam(); /* (each partner's max HP from its rank and HP Plus P) */
    p->currentHP = p->maximumHP;
    p->currentFP = p->maximumFP;
    for (i = 1; i <= 7; i++) {
        p->partyData[i].currentHP = p->partyData[i].maximumHP;
    }
}

/* The loadouts: level, HP, FP, BP, boots and hammer, Star Powers, items */
static void giveLoadout(int loadout) {
    static const s16 kItems[2][8] = {
        {ITEM_MUSHROOM, ITEM_MUSHROOM, ITEM_SUPER_SHROOM, ITEM_SUPER_SHROOM, ITEM_HONEY_SYRUP, ITEM_HONEY_SYRUP,
         ITEM_FIRE_FLOWER, ITEM_THUNDER_RAGE},
        {ITEM_ULTRA_SHROOM, ITEM_ULTRA_SHROOM, ITEM_ULTRA_SHROOM, ITEM_LIFE_SHROOM, ITEM_JAMMIN_JELLY,
         ITEM_JAMMIN_JELLY, ITEM_MAPLE_SYRUP, ITEM_THUNDER_RAGE},
    };
    PouchData* p = pouchGetPtr();
    const int late = loadout == PORT_LOADOUT_LATE;
    s32 i;
    sSavedPouch = *p;
    sPouchSaved = 1;
    portPm64JoinHold(1); /* (every TTYD partner lent for the run: no PM64 partner joins by them) */
    for (i = 1; i <= 7; i++) {
        partyJoin((PartyId)i);
        p->partyData[i].attackLevel = (s16)(late ? 2 : 1);
        p->partyData[i].HPLevel = (s16)(late ? 2 : 1);
        p->partyData[i].techLevel = (s16)(late ? 2 : 1);
    }
    p->level = (s16)(late ? 30 : 15);
    p->baseMaxHP = p->maximumHP = p->currentHP = (s16)(late ? 60 : 30);
    p->baseMaxFP = p->maximumFP = p->currentFP = (s16)(late ? 50 : 25);
    p->maximumBP = (s16)(late ? 51 : 21);
    p->availableBP = p->maximumBP;
    /* (boots and hammer 1 normal, 2 Super, 3 Ultra: mario_pouch.c. Mid-game 1 was the normal boots, whose 1 a hit
       did nothing to a defence of 2: Jr. Troopa stood through every turn) */
    portModeLendGear(late ? 3 : 2, late ? 3 : 2); /* (with the key items the field recounts them from) */
    p->starPowersObtained = (u16)(late ? 0xFF : 0x0F);
    p->maximumSP = p->currentSP = (s16)(late ? 800 : 400);
    memset(p->heldItems, 0, sizeof(p->heldItems));
    for (i = 0; i < 8; i++) {
        pouchGetItem((ItemType)kItems[late][i]);
    }
    /* (the file's badges stay worn as far as the lent BP goes; the partners' max HP by their lent rank: before,
       they kept the file's, and HP Plus counted only at the next equip) */
    portModeLendRevise(1);
    printf("[modes] loadout %s: level %d, HP %d, FP %d, BP %d (%d left), boots %d, hammer %d (recounted %d %d), "
           "Goombella HP %d\n",
           late ? "late" : "mid", p->level, p->maximumHP, p->maximumFP, p->maximumBP, p->availableBP, p->jumpLevel,
           p->hammerLevel, (int)pouchGetJumpLv(), (int)pouchGetHammerLv(), p->partyData[1].maximumHP);
    fflush(stdout);
}

/* boss modes 2.0's rush and refights with "As you are": the file's pouch kept as a loadout's is, so what the run
   spends (items, HP, a kit, a twist) comes back after it (restorePouch) */
static void v2SavePouch(void) {
    sSavedPouch = *pouchGetPtr();
    sPouchSaved = 1;
    printf("[modes2] the file's pouch kept for the run: it comes back as it was\n");
    fflush(stdout);
}

int portModePitUnlocked(void) {
    return swStoryPeek() >= STORY_STG3_34_RETURN_TO_ROGUEPORT; /* (menus read it too: no side effects) */
}

/* Starts and stops asked for from the settings page (its own thread): done
 * on the game's frame (frameHook) */
static int sStartMode, sStartLoadout, sStopAsked; /* __atomic */
static int sStartFrom = 1; /* __atomic: a boss rush's first step */

static void holdRunStart(void);

static void startNow(int mode, int loadout) {
    stopNow();
    memset(&sStatus, 0, sizeof(sStatus));
    sStatus.mode = mode;
    sStatus.step = 1;
    sStatus.loadout = loadout;
    sStatus.remix = mode == PORT_MODE_BOSS_RUSH ? __atomic_exchange_n(&sStartRemix, 0, __ATOMIC_SEQ_CST) : 0;
    /* boss modes 2.0: the Lab as the run starts (online, the host's: the guest runs no mode of its own) */
    sStatus.v2 = portModeV2On();
    if (sStatus.v2 && mode == PORT_MODE_BOSS_RUSH) {
        sStatus.kit = portModeV2Kit();
        sStatus.rest = portModeV2Rest();
        sStatus.twists = portModeV2Twists();
    }
    sFightCount = 0;
    memset(sSplits, 0, sizeof(sSplits));
    portRunStatsBegin(); /* the run's battle numbers, for its results screen (port/include/port/results.h) */
    sStartedAt = portRunClockMs();
    sStoppedMs = 0;
    sStopPending = 0;
    sInFight = 0;
    sEarlyRun = __atomic_exchange_n(&sEarlyAsk, 0, __ATOMIC_SEQ_CST) && mode == PORT_MODE_REFIGHT;
    /* where it started, for every mode: a refight's end and a stop come back to it (the modes' maps have no way
       out) */
    snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
    sReturnPos = marioGetPtr()->position;
    sReturnPosAsked = 1;
    sGoLater = NULL;
    sGoIn = 0;
    sGoDefer = seqGetSeq() == SEQ_GAME && !seqCheckSeq(); /* (a room in view: faded to black first) */
    if (mode == PORT_MODE_REFIGHT) {
        sStatus.step = __atomic_load_n(&sRefightBoss, __ATOMIC_SEQ_CST) + 1;
        sStatus.steps = 1;
        sStatus.next = bossAt(sStatus.step - 1)->name;
        sCondition = -1;
        if (loadout != PORT_LOADOUT_OWN) {
            giveLoadout(loadout);
        } else if (sStatus.v2) {
            v2SavePouch(); /* (practice: what the fight spends comes back) */
        }
        goTo(bossAt(sStatus.step - 1));
    } else if (mode == PORT_MODE_BOSS_RUSH) {
        /* "Start at" (as it was asked for: a leaderboard's run from the start); $TTYD_MODE_STEP=N: from the Nth
           boss (tests) */
        const char* step = getenv("TTYD_MODE_STEP");
        const int from = step != NULL && atoi(step) >= 1 ? atoi(step) : __atomic_load_n(&sStartFrom, __ATOMIC_SEQ_CST);
        /* (Boss Rush 2.0: the story's sixteen only, its remixes) */
        sRushPm64 = sStatus.remix == 0 && (portPm64BossesOn() || (from > BOSS_COUNT && portPm64BossesReady()));
        sStatus.step = from >= 1 && from <= rushCount() ? from : 1;
        sStatus.from = sStatus.step;
        sStatus.steps = rushCount();
        sStatus.next = bossAt(sStatus.step - 1)->name;
        sCondition = -1;
        if (loadout != PORT_LOADOUT_OWN) {
            giveLoadout(loadout);
        } else if (sStatus.v2) {
            v2SavePouch();
        }
        if (sStatus.v2) {
            giveKitAndTwists(); /* (the kit, the twists; everyone starts full) */
        }
        goTo(bossAt(sStatus.step - 1));
    } else {
        /* $TTYD_MODE_STEP=N: from the Nth round (tests: the scaling above 100%) */
        const char* step = getenv("TTYD_MODE_STEP");
        if (step != NULL && atoi(step) >= 1) {
            sStatus.step = atoi(step);
        }
        pitNextMatch();
        goTo(&kPitMap);
    }
    printf("[modes] %s started (from %s at %.0f %.0f %.0f)\n", modeName(), sReturnMap, sReturnPos.x, sReturnPos.y, sReturnPos.z);
    fflush(stdout);
    holdRunStart(); /* (the fade in starts now: no map change asked yet) */
    sGoDefer = 0;
    if (sGoLater != NULL) {
        sGoIn = HOLD_FADE + 1; /* (the fade whole on its last frame, then the change) */
    }
}

/* each frame: the run's first map change, once the black is in (startNow) */
static void goLaterFrame(void) {
    if (sGoLater == NULL || --sGoIn > 0) {
        return;
    }
    if (sStatus.mode != PORT_MODE_NONE && !sStatus.finished && !sStopPending) {
        sStartedAt = portRunClockMs(); /* (the clock from the map change, as before the fade) */
        sStoppedMs = 0;
        goTo(sGoLater);
    }
    sGoLater = NULL;
}

/* the raid's start, as a run's (port/modes.h) */
static char sFadeMap[16];
static int sFadeIn;

void portModeFadeToMap(const char* map) {
    if (seqGetSeq() != SEQ_GAME || seqCheckSeq()) {
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, map, NULL);
        portModeHoldBlackToBattle();
        return;
    }
    snprintf(sFadeMap, sizeof(sFadeMap), "%s", map);
    sFadeIn = HOLD_FADE + 1;
    portModeHoldBlackToBattle(); /* (fades in: no map change asked yet) */
}

void portModeFadeToMapCancel(void) {
    sFadeMap[0] = '\0';
}

static void fadeToMapFrame(void) {
    if (sFadeMap[0] == '\0' || --sFadeIn > 0) {
        return;
    }
    /* the sequence keeps the name's pointer and reads it on a later frame: hand it a copy that stays */
    static char sFadeGo[16];
    memcpy(sFadeGo, sFadeMap, sizeof(sFadeGo));
    sFadeMap[0] = '\0';
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sFadeGo, NULL);
}

void portModeV2Left(const PortModeStatus* s); /* modes.cpp: boss modes 2.0's own results for a run left */

static void stopNow(void) {
    sGoLater = NULL; /* (a stop in the fade: no map change) */
    if (sStatus.mode != PORT_MODE_NONE && !sStatus.finished) {
        restoreDifficulty();
        restorePouch();
        if (sStatus.step >= 1) {
            sStatus.ms = clockNow();
            if (sStatus.v2) {
                /* boss modes 2.0: a run left gets the same results as one ended (the endless Pit's fans, strikes
                   and each fight's row), not the old modes' card: the status is cleared below before modes.cpp's
                   frame would see it finished, so it is handed over now */
                sStatus.finished = 3;
                portModeV2Left(&sStatus);
            } else {
                modeResults(3); /* (left: its results screen once the field is back) */
            }
        }
    }
    memset(&sStatus, 0, sizeof(sStatus));
    sCondition = -1;
    sStopPending = 0;
    sInFight = 0;
}

/* A stop (the Modes tab, the Start menu's row) once no battle is on: the file's pouch and the player's
 * difficulty back, and Mario back where the mode started, in his spot (returnToSpot). Before, he stayed on the
 * mode's map, which has no way out (a softlock), and a stop in a battle put the file's pouch back under it, the
 * battle's end then writing the loadout's HP into it. */
static void stopAndReturn(void) {
    const int running = sStatus.mode != PORT_MODE_NONE && !sStatus.finished;
    const int away = gp != NULL && portModsIsHostMap(gp->currentMapName);
    if (running) {
        printf("[modes] %s stopped at step %d: back to %s\n", modeName(), (int)sStatus.step, sReturnMap[0] != '\0' ? sReturnMap : "gor_01");
        fflush(stdout);
    }
    stopNow();
    if (running && away) {
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
    }
}

/* After a refight (or a stop), back in its room: Mario (and his partner) where he stood when it began, once
 * he's free */
static void returnToSpot(void) {
    PartyEntry* party;
    int i;
    if (!sReturnPosAsked || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle ||
        (sStatus.mode != PORT_MODE_NONE && !sStatus.finished)) {
        return;
    }
    if (strcmp(gp->currentMapName, sReturnMap) != 0) {
        sReturnPosAsked = 0; /* (somewhere else: a Game Over's file loaded, a warp) */
        return;
    }
    if (!marioChkCtrl()) {
        return;
    }
    sReturnPosAsked = 0;
    marioGetPtr()->position = sReturnPos;
    for (i = 0; i < 2; i++) {
        if ((party = partyGetPtr(i == 0 ? partyCtrlNo : 1)) != NULL) {
            party->position = sReturnPos; /* (a step to Mario's left, not inside him: rogue_aurora.c) */
            party->position.x -= 30.0f;
            party->position.z -= 10.0f;
        }
    }
    printf("[modes] back at %.0f %.0f %.0f in %s\n", sReturnPos.x, sReturnPos.y, sReturnPos.z, sReturnMap);
    fflush(stdout);
}

/* --- black between a run's fights --------------------------------------------------------------------------
 * A boss rush's win went back to the boss's room, changed map to the next boss's and stood there 20 frames
 * before the battle: two field pictures flashed between the curtains. From the battle's end the picture stays
 * black until the next battle (its curtain is down from its first frame), or, the run over (won, lost, stopped),
 * until the map it goes back to is up; a Game Over or the title end it at once. */
static int sHold;          /* 1 holding */
static int sHoldWasBattle; /* the last frame was the battle's */
static int sHoldOver;      /* frames held since the run ended (a run that ends on its own map: let go soon) */
static char sHoldMap[16];  /* the map the hold began on */

/* a hold asked on the field (a run's start) comes in over HOLD_FADE frames: the room cut to black in one frame.
   One that follows a battle's end is whole at once (the battle's own fade is under it). */
/* (HOLD_FADE: defined with goTo, above) */
static int sHoldFade; /* frames of the fade in left (0: whole) */

static void holdDisp(CameraId camId, void* param) {
    const int a = sHoldFade > 0 ? 255 * (HOLD_FADE - sHoldFade) / HOLD_FADE : 255;
    (void)camId;
    (void)param;
    /* (the item lists' frame, black and far bigger than any picture: its round corners never show) */
    windowDispGX_Waku_col(0, (GXColor){0x00, 0x00, 0x00, (u8)a}, -4000.0f, 4000.0f, 8000.0f, 8000.0f, 0.0f);
}

int portModeHoldingBlack(void) {
    return sHold;
}

static int sHoldAfterAsked; /* portModeHoldBlackAfterBattle: this battle's end holds black to the next map */

void portModeHoldBlackAfterBattle(void) {
    sHoldAfterAsked = 1; /* (asked from the battle's setup: cleared by its end) */
}

static int sHoldToBattle; /* frames left of a hold asked to the next battle (0: not asked) */
static int sHoldInBattle; /* frames of the battle the hold has stayed for */
#define HOLD_INTO_BATTLE 16 /* (the curtain's way down: about 12 frames) */
static int sHoldOwn;      /* that hold is a run's own (its first fight's): over with the run, not only by its time */
static int sHoldFight;    /* the battle under way is a run's fight (not one met in the field after it) */

/* a run begins: its fight's room is only the way into it, so black from here to the battle's curtain (the room
   showed for its 20 frames, dimmed, the run's box already over it) */
static void holdRunStart(void) {
    portModeHoldBlackToBattle();
    sHoldOwn = 1;
}

void portModeHoldBlackToBattle(void) {
    if (seqGetSeq() == SEQ_BATTLE) {
        return;
    }
    if (!sHold && seqGetSeq() == SEQ_GAME && !seqCheckSeq()) {
        sHoldFade = HOLD_FADE; /* (from a room in view: faded in; already black or mid-load: at once) */
    }
    sHold = 1;
    sHoldToBattle = 600;
    sHoldOver = 0;
    snprintf(sHoldMap, sizeof(sHoldMap), "%s", gp != NULL ? gp->currentMapName : "");
    printf("[modes] black before the fight: held from %s\n", sHoldMap);
    fflush(stdout);
}

static void holdBetweenFights(void) {
    const int seq = seqGetSeq();
    const int running = sStatus.mode != PORT_MODE_NONE && !sStatus.finished && !sStopPending;
    if (seq == SEQ_BATTLE) {
        sHoldToBattle = 0;
        sHoldOwn = 0;
        sHoldFight = sInFight;
        sHoldFade = 0;
        if (sHold && ++sHoldInBattle < HOLD_INTO_BATTLE) {
            /* the battle's first frames still show the room, its status bar on it, while the curtain comes
               down over it: black until the curtain is down */
            sHoldWasBattle = 1;
            dispEntry(CAMERA_2D, 99000.0f, 2, holdDisp, NULL);
            return;
        }
        sHoldInBattle = 0;
        if (sHold) {
            sHold = 0;
            printf("[modes] black between fights: the next battle's curtain\n");
            fflush(stdout);
        }
        sHoldWasBattle = 1;
        return;
    }
    /* (a refight's too: its win went back through the boss's room, bright, the box over it; and a run's last
       fight, to the room it goes back to) */
    if (sHoldWasBattle && gp != NULL && (running || sHoldFight) &&
        (sStatus.mode == PORT_MODE_BOSS_RUSH || sStatus.mode == PORT_MODE_ENDLESS_PIT ||
         sStatus.mode == PORT_MODE_REFIGHT)) {
        sHold = 1; /* (the battle just ended: its room must not show) */
        sHoldFade = 0;
        sHoldOver = 0;
        snprintf(sHoldMap, sizeof(sHoldMap), "%s", gp->currentMapName);
        printf("[modes] black between fights: held from the end of step %d's battle\n", (int)sStatus.step);
        fflush(stdout);
    } else if (sHoldWasBattle && gp != NULL && sHoldAfterAsked) {
        sHold = 1; /* (the raid's: its boss's room on the way back must not show) */
        sHoldFade = 0;
        sHoldOver = 0;
        snprintf(sHoldMap, sizeof(sHoldMap), "%s", gp->currentMapName);
        printf("[modes] black after the battle: held from %s to the next map\n", sHoldMap);
        fflush(stdout);
    }
    if (sHoldWasBattle) {
        sHoldAfterAsked = 0; /* (one battle's) */
    }
    sHoldWasBattle = 0;
    sHoldFight = 0;
    if (!sHold) {
        return;
    }
    if (sHoldOwn && sHoldToBattle > 0 && !running) {
        /* the run over before its first fight (refused, stopped): let go as any run's end is, below */
        sHoldToBattle = 0;
        sHoldOwn = 0;
        sHoldOver = 0;
    }
    if (seq == SEQ_GAME_OVER || seq == SEQ_TITLE || gp == NULL) {
        sHold = 0;
        sHoldToBattle = 0;
        sHoldOwn = 0;
        return;
    }
    if (sHoldToBattle > 0 && !running && !portRaidStatus()->active && seq == SEQ_GAME && !seqCheckSeq()) {
        /* a hold to a battle with no run or raid left to bring one (over, won, left): let go now, not after its
           600 frames (a won online raid's guest sat 10 s on black on its way home) */
        sHold = 0;
        sHoldToBattle = 0;
        sHoldOwn = 0;
        printf("[modes] black before the fight: let go, no run or raid to bring a battle\n");
        fflush(stdout);
        return;
    }
    if (sHoldToBattle > 0) {
        /* asked to the battle's curtain (portModeHoldBlackToBattle): no other let-go but a long wait */
        if (--sHoldToBattle == 0) {
            sHold = 0;
            printf("[modes] black before the fight: let go, no battle came\n");
            fflush(stdout);
            return;
        }
    } else if (!running && seq == SEQ_GAME && !seqCheckSeq()) {
        /* the run over: once the map it goes back to is up (or, none asked, soon on this one) */
        if (strcmp(gp->currentMapName, sHoldMap) != 0 || ++sHoldOver > 30) {
            sHold = 0;
            printf("[modes] black between fights: let go, the run over (%s)\n", gp->currentMapName);
            fflush(stdout);
            return;
        }
    }
    /* blended (mode 2) and far into its band: after every 2D draw of modes 0 and 1 (the status bar's opaque
       mode 0 at 500 drew over a mode 1 black: the HP, FP and Star Points bar on the held black), and after the
       blended ones nearer the front (the recap card's 0, the kit's toasts): no HUD on the black */
    dispEntry(CAMERA_2D, 99000.0f, 2, holdDisp, NULL);
    if (sHoldFade > 0) {
        sHoldFade--;
    }
}

/* After marioStMain, each frame of the game */
static void frameHook(void) {
    {
        /* $TTYD_MODE_STOP=N (tests): a stop asked N frames into the run, as the Modes tab's Stop is */
        static const char* sStopTest;
        static int sStopRead;
        static unsigned sRunFrames;
        if (!sStopRead) {
            sStopRead = 1;
            sStopTest = getenv("TTYD_MODE_STOP");
        }
        sRunFrames = sStatus.mode != PORT_MODE_NONE && !sStatus.finished ? sRunFrames + 1 : 0;
        if (sStopTest != NULL && atoi(sStopTest) > 0 && sRunFrames == (unsigned)atoi(sStopTest)) {
            printf("[modes] TTYD_MODE_STOP: stop asked (%s)\n", gp->inBattle ? "in a battle" : "in the field");
            fflush(stdout);
            portModeStop();
        }
    }
    if (__atomic_exchange_n(&sStopAsked, 0, __ATOMIC_SEQ_CST)) {
        if (sStatus.mode != PORT_MODE_NONE && !sStatus.finished) {
            sStopPending = 1; /* (done below in the field, or as the battle ends) */
        } else {
            stopNow();
        }
    }
    if (sStopPending) {
        if (sStatus.mode == PORT_MODE_NONE || sStatus.finished) {
            sStopPending = 0; /* (ended meanwhile: a Game Over, the title) */
        } else if (seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() && !sInFight) {
            stopAndReturn(); /* (on a mode's map before its battle, or a start's frame) */
        }
    }
    returnToSpot();
    /* a start waits for the field (not a map change or a battle) and for a menu to close (the Start
     * menu's pages start these too: port/settings/features/modes.cpp) */
    if (seqGetSeq() == SEQ_GAME && !gp->inBattle && !seqCheckSeq() && marioStGetSystemLevel() == 0) {
        const int mode = __atomic_exchange_n(&sStartMode, 0, __ATOMIC_SEQ_CST);
        if (mode != PORT_MODE_NONE) {
            startNow(mode, __atomic_load_n(&sStartLoadout, __ATOMIC_SEQ_CST));
        }
    }
    if (sStatus.mode != PORT_MODE_NONE && !sStatus.finished) {
        const int seq = seqGetSeq();
        if (seq == SEQ_GAME_OVER || seq == SEQ_TITLE) {
            finish(2); /* a Game Over, or back to the title */
        }
    }
    if (seqGetSeq() == SEQ_GAME_OVER || seqGetSeq() == SEQ_TITLE) {
        sReturnPosAsked = 0;
    }
    sampleFight();         /* (boss modes 2.0: the fight's round, damage and crowd) */
    holdBetweenFights();   /* (black between a run's fights) */
    goLaterFrame();        /* (a run's first map change, once its black is in) */
    fadeToMapFrame();      /* (the raid's, likewise) */
    portModeSwitchFrame(); /* (a start asked for with a leave: once the mode left is over) */
    portModeRunFrame();    /* (tests: $TTYD_MODERUN's checks, port/include/port/moderun.h) */
}

int portModeLending(void) {
    int s = 0;
    if (gp == NULL) {
        return 0;
    }
    if (sStatus.mode != PORT_MODE_NONE && !sStatus.finished) {
        s |= PORT_LEND_MAP | (sStatus.mode == PORT_MODE_ENDLESS_PIT ? PORT_LEND_SETTINGS : 0);
    }
    if (sPouchSaved) {
        s |= PORT_LEND_POUCH;
    }
    if (portRaidActive()) {
        s |= PORT_LEND_POUCH | PORT_LEND_MAP;
    }
    if (portDojoActive()) {
        s |= PORT_LEND_POUCH | PORT_LEND_MAP; /* (its end puts the file's pouch back, "every move" or not) */
    }
    if (portPuzzleActive(NULL, NULL, NULL) >= 0) {
        s |= PORT_LEND_POUCH | PORT_LEND_MAP;
    }
    if (portVersusBusy()) {
        s |= PORT_LEND_POUCH | PORT_LEND_WORDS | PORT_LEND_MAP;
    }
    s |= portRogueLending(); /* the roguelike's run (port/include/port/rogue.h) */
    s |= portPit1000Lending(); /* the Pit of 1000's run (port/include/port/pit1000.h) */
    s |= portFieldTrialLending(); /* a partner field trial (port/include/port/field_trials.h) */
    s |= portGlitzCareerLending(); /* the Glitz Pit career (port/include/port/glitz_career.h) */
    s |= portLevelLending(); /* a level edited or played (port/include/port/levels.h) */
    s |= portSpecialLending(); /* a special place's visit (port/special_places.h) */
    s |= portBadgeTryLending() ? PORT_LEND_POUCH : 0; /* a badge shop's try (port/include/port/badge_try.h) */
    /* the modes' own maps (a start's and an end's frames too: the map change asked, not yet made), and a
       refight's room before Mario is back in his spot. Star Haven is a host map but no mode's: an ordinary room
       of the file, its board's refights and story bosses start from it as from the plaza (pm64_haven_aurora.c) */
    if ((portModsIsHostMap(gp->currentMapName) && !portPm64HavenHere()) || portPuzzleReturning() ||
        (sReturnPosAsked && strcmp(gp->currentMapName, sReturnMap) == 0)) {
        s |= PORT_LEND_MAP;
    }
    return s;
}

const char* portModeStartRefusal(void) {
    const char* story;
    if (gp == NULL) {
        return "Start it in the field, with a file loaded.";
    }
    if (portModeLending() != 0 || __atomic_load_n(&sStartMode, __ATOMIC_SEQ_CST) != PORT_MODE_NONE ||
        portModeLeaveName() != NULL) {
        /* (portModeLeaveName: the field's modes too, which lend nothing: a climb of the Paper Tower, a chapter
           replay, the Pit in co-op. Before, a boss rush could start in the middle of one. The Start menu then
           asks to leave it and start the new one: port/include/port/mode_leave.h) */
        return "Another mode is running: finish it first.";
    }
    if (psndGetFlag() & PSND_FLAG_MUTE_DOOR_SFX) {
        /* (a house or shop the game shows on walking in: come back to without its door, the inside is hidden and
           its floor off, and Mario fell for ever: resume_aurora.c) */
        return "Not indoors: step outside first.";
    }
    if ((story = portTravelStoryKeeps()) != NULL) {
        return story; /* (the trip away and back would undo the stretch: the train, a timer, a follower) */
    }
    return NULL;
}

static int refused(const char** why) {
    static const char* sLastSaid; /* (a test start is tried each frame: each reason said once in a row) */
    const char* r = portModeStartRefusal();
    if (r != NULL) {
        *why = r;
        if (r != sLastSaid) {
            printf("[modes] start refused: %s\n", r);
            fflush(stdout);
        }
        sLastSaid = r;
        return 1;
    }
    sLastSaid = NULL;
    return 0;
}

/* a start asked for (remix: Boss Rush 2.0's tier, 0 none), its tier stored before the mode the frame takes */
static int startAsk(int mode, int loadout, int remix, const char** why) {
    int from;
    if (seqGetSeq() != SEQ_GAME || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (refused(why)) {
        return 0;
    }
    if (mode == PORT_MODE_ENDLESS_PIT && !portModePitUnlocked()) {
        *why = "The endless Glitz Pit opens once the story's Glitz Pit is done.";
        return 0;
    }
    from = portModeRushStart() + 1; /* (choice c: step c + 1) */
    if (remix > 0 && from > BOSS_COUNT) {
        from = 1; /* (Boss Rush 2.0: the story's bosses only; "Paper Mario 64 bosses only" is the start) */
    }
    __atomic_store_n(&sStartFrom, from, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartRemix, remix, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartLoadout, loadout, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartMode, mode, __ATOMIC_SEQ_CST);
    return 1;
}

int portModeStart(int mode, int loadout, const char** why) {
    return startAsk(mode, loadout, 0, why);
}

int portModeStartRemix(int tier, int loadout, const char** why) {
    if (portStateSyncOn()) {
        *why = "Remixed bosses are off during online play.";
        return 0;
    }
    return startAsk(PORT_MODE_BOSS_RUSH, loadout,
                    tier >= PORT_BR2_NORMAL && tier <= PORT_BR2_EXPERT ? tier : PORT_BR2_NORMAL, why);
}

void portModeQueueRemix(int tier, int loadout) {
    __atomic_store_n(&sStartRemix, tier >= PORT_BR2_NORMAL && tier <= PORT_BR2_EXPERT ? tier : PORT_BR2_NORMAL,
                     __ATOMIC_SEQ_CST);
    portModeQueue(PORT_MODE_BOSS_RUSH, loadout);
}

const char* portModeStepName(int step) {
    return sStatus.mode == PORT_MODE_BOSS_RUSH && step >= 1 && step <= rushCount() ? bossAt(step - 1)->name : NULL;
}

unsigned long long portModeRemixSplit(int boss) {
    return boss >= 0 && boss < 16 ? sSplits[boss] : 0;
}

int portModeBossCount(void) {
    return bossCount();
}

const char* portModeBossName(int boss) {
    return boss >= 0 && boss < bossCount() ? bossAt(boss)->name : "";
}

int portModeBossBeaten(int boss) {
    if (boss >= BOSS_COUNT && boss < bossCount()) {
        return gp != NULL; /* Paper Mario 64's: open any time */
    }
    return boss >= 0 && boss < BOSS_COUNT && gp != NULL && swStoryPeek() >= kBeatenAt[boss];
}

int portModeRefight(int boss, int loadout, const char** why) {
    if (boss < 0 || boss >= bossCount()) {
        *why = "No such boss.";
        return 0;
    }
    if (seqGetSeq() != SEQ_GAME || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (!portModeBossBeaten(boss)) {
        *why = "Beat this boss in the story first.";
        return 0;
    }
    if (refused(why)) {
        return 0;
    }
    __atomic_store_n(&sRefightBoss, boss, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartLoadout, loadout, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartMode, PORT_MODE_REFIGHT, __ATOMIC_SEQ_CST);
    return 1;
}

int portModePm64Fight(int fight, int loadout, const char** why) {
    return portModePm64FightAs(fight, loadout, 0, why);
}

int portModePm64FightAs(int fight, int loadout, int early, const char** why) {
    const PortModeStatus* s = &sStatus;
    if (fight < 0 || fight >= PM64_FIGHTS) {
        *why = "No such boss.";
        return 0;
    }
    if (!portPm64BossesReady()) {
        *why = portPm64Linked() == PM64_NONE ? "Link your Paper Mario ROM first." : "Not during online play or a replay.";
        return 0;
    }
    if (seqGetSeq() != SEQ_GAME || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (s->mode != PORT_MODE_NONE && !s->finished) {
        *why = "Not while another mode runs.";
        return 0;
    }
    if (refused(why)) {
        return 0;
    }
    __atomic_store_n(&sRefightBoss, BOSS_COUNT + fight, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartLoadout, loadout, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sEarlyAsk, early && portPm64FightHasEarly(fight), __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartMode, PORT_MODE_REFIGHT, __ATOMIC_SEQ_CST);
    printf("[modes] Paper Mario 64 refight asked: %s, loadout %d%s\n", portPm64FightEnglish(fight), loadout,
           early && portPm64FightHasEarly(fight) ? ", his first fight" : "");
    fflush(stdout);
    return 1;
}

/* A leaderboard run (board_run_aurora.c): started on the first frame in the
 * field, as a start from the Modes tab is, without its checks (at start-up
 * there's no field yet); a boss rush from the start */
void portModeQueue(int mode, int loadout) {
    __atomic_store_n(&sStartFrom, 1, __ATOMIC_SEQ_CST); /* (a remix's tier: portModeQueueRemix sets it first) */
    __atomic_store_n(&sStartLoadout, loadout, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartMode, mode, __ATOMIC_SEQ_CST);
}

void portModeStop(void) {
    __atomic_store_n(&sStopAsked, 1, __ATOMIC_SEQ_CST);
}

extern WindowEntry* WinObjects; /* windowdrv.c */

int portBattleBubbleUp(void) {
    int i;
    if (gp == NULL || !gp->inBattle || WinObjects == NULL) {
        return 0;
    }
    for (i = 0; i < PORT_WINDOW_SLOTS; i++) {
        if (WinObjects[i].flags & WINDOW_FLAG_USED) {
            return 1; /* (a battle's windows are its speech bubbles and its messages) */
        }
    }
    return 0;
}

/* The run's clock stops at its result: a refight's (or a boss rush's last) fight decided, the battle's end up (its
 * victory pose and Star Points), not when Mario is back on the field. It kept counting through the pose. */
static int resultFightEnding(void) {
    BattleWork* const wp = seqGetSeq() == SEQ_BATTLE ? _battleWorkPointer : NULL;
    if (wp == NULL || BattleGetSeq(wp, SEQ_UNKNOWN) < 3) { /* (3 its end, 4 over) */
        return 0;
    }
    return sStatus.mode == PORT_MODE_REFIGHT || (sStatus.mode == PORT_MODE_BOSS_RUSH && sStatus.step >= sStatus.steps);
}

static unsigned long long clockNow(void) {
    if (sStatus.mode == PORT_MODE_NONE) {
        sStoppedMs = 0;
    } else if (sStoppedMs == 0 && resultFightEnding()) {
        sStoppedMs = portRunClockMs() - sStartedAt;
        sStoppedMs = sStoppedMs != 0 ? sStoppedMs : 1;
        printf("[modes] %s's clock stopped at the result: %llu ms\n", modeName(), sStoppedMs);
        fflush(stdout);
    } else if (sStoppedMs != 0 && seqGetSeq() == SEQ_BATTLE && !resultFightEnding()) {
        sStoppedMs = 0; /* (a fight begun again: fled, or lost and retried) */
    }
    return sStoppedMs != 0 ? sStoppedMs : portRunClockMs() - sStartedAt;
}

const PortModeStatus* portModeStatus(void) {
    if (sStatus.mode != PORT_MODE_NONE && !sStatus.finished) {
        sStatus.ms = clockNow();
    }
    return &sStatus;
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* BattleStage_WallCloseCheck, before: a fight that can't be fled shows the game's "Can't flee this fight!"
 * (btl_msg_escape_wall_close2) at its first turn, three seconds unless A or B is pressed. The story keeps it; a
 * mode's fight (a refight, the rush, the Pit...: on a mode's map) leaves it out: the run says what it is, and the
 * message came up over the curtain's rise before anyone had touched the menu. Run Away greyed out still says why
 * when it is picked (battle_seq_command.c's btl_msg_cmderror_no_escape). */
static int wallCloseCheckPre(void) {
    static unsigned sLogged;
    if (gp == NULL || !(portModeLending() & PORT_LEND_MAP)) {
        return 0;
    }
    if (sLogged++ < 8) {
        printf("[modes] the first turn's \"Can't flee this fight!\" left out (a mode's fight on %s)\n",
               gp->currentMapName);
        fflush(stdout);
    }
    return 1; /* (no wall event: the first act goes on at once, closeWallEvtId 0) */
}

void portModesRegisterMaps(void) {
    s32 i;
    for (i = 0; i < BOSS_COUNT; i++) {
        portModsAddHostMap(kBosses[i].map, mode_map_init, kBosses[i].files);
    }
    (void)portPm64BossesOn(); /* (its setting declared; its fights are on the maps above) */
    /* the bosses whose speeches are in another room's text than the ground's
     * (the boss's own room, as the story's battle loads it) */
    portModsSetHostMapText("mri_m0", "mri_01"); /* Magnus von Grapple */
    portModsSetHostMapText("muj_m1", "muj_00"); /* Lord Crump, chapter 5 */
    portModsSetHostMapText("aji_m0", "aji_14"); /* Magnus von Grapple 2.0 */
    portModsAddHostMap(kPitMap.map, mode_map_init, kPitMap.files);
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_BattleStage_WallCloseCheck, (void*)wallCloseCheckPre);
    portPlayModesInit(); /* chapter select and the other play modes (playmodes.h) */
    portPostgameInit();  /* the trophy room and the other post-game modes (postgame.h) */
    portDirectorsCutInit(); /* Director's Cut's hooks (directors_cut.h) */
    portMapEditsInit();     /* the map edits' frame (map_edits.h) */
    portAreaBannerInit();   /* the area name banner on every area entry (place_names.h) */
    portSceneDescribeInit(); /* the story's scenes described by Read text aloud (scene_describe.h) */
    portRaidInit();         /* the raid boss's maps and hooks (raid.h) */
    portModeHudInit();      /* the modes' boxes at the top, in the game's look (mode_hud.h) */
    portDojoRegisterMaps(); /* the action-command dojo's map and hooks (dojo.h) */
    portWorldEntrancesInit(); /* the modes' hosts in the game's rooms (world_entrances.h) */
    portTitleMenuInit();    /* the title menu's setting and its temporary file's hook (title_menu.h) */
    portTogetherInit();     /* the Multiplayer page's picks and seats each frame (together.h) */
    portModeLeaveInit();    /* a mode's battle left by Start, Start (mode_leave.h) */
    portRogueInit();        /* the roguelike's maps, settings and frame (rogue.h) */
    portBossRush2Init();    /* Boss Rush 2.0's remixed fights (boss_rush2.h) */
    portPit1000Init();      /* the Pit of 1000's maps, setting and frame (pit1000.h) */
    portGlitzCareerInit();  /* the Glitz Pit career's maps, texts and frame (glitz_career.h) */
    portLevelsInit();       /* the levels' hold and play (levels.h) */
}
