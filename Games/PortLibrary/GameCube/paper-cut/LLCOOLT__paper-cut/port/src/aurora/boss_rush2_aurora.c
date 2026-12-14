/* Boss Rush 2.0's remixed fights (port/include/port/boss_rush2.h, docs/MODES.md): the boss rush's run
 * (modes_aurora.c, its status's remix tier) on the same maps; here, through the game's battle hooks (as the raid
 * boss and Master Quest change their fights), each boss's remix:
 *   - Btl_UnitSetup, before: the fight is a remixed one; the boss armed as an enemy variant (its HP and attack by
 *     the tier, its Tattle the remix's: port/include/port/enemy_variant.h);
 *   - BtlUnit_Entry, after: the boss's units (its "core": the Sirens are three, Bowser and Kammy two) noted, also
 *     the ones its scripts bring in later (the Sirens, Kammy, the Shadow Queen's true form);
 *   - BattleCalculateDamage, after: the damage dealt to the core counted against its pool (the HP it enters with,
 *     and its known refills: Hooktail's plea, Cortez's forms, Crump's second wind); a hit never takes it past the
 *     next phase's line, so no phase is skipped; reaching a line starts that phase's telegraph at once;
 *   - BattleCheckDamage, before: the core's attacks on Mario's side with the phases' borrowed statuses and
 *     piercing, as a changed copy of the weapon;
 *   - BattleSetSeq/BattleIncSeq, after: when the enemies' phase is over (BATTLE_PHASE_AFTER_ENEMY, nobody acting),
 *     a phase that began is applied: statuses on the boss, its own AI's unit work, minions, the stage's hazards;
 *     and each turn the phases' standing changes (Smorg's quick regrowth...).
 * The telegraph comes first (the line over the picture as the line is reached, while Mario's side still acts),
 * the effect after the enemies' turn, so the player always has a turn to answer it. */
#include "port/boss_rush2.h"
#include "port/enemy_variant.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/pit1000.h"
#include "port/postgame_extra.h"
#include "port/remix2.h"
#include "port/tattles_plus.h"
#include "battle/battle.h"
#include "battle/battle_database_common.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_unit.h"
#include "data/mapdata.h"
#include "driver/npcdrv.h"
#include "mario/mariost.h"
#include "system.h"

#include <dolphin/vi.h>
#include <stdio.h>
#include <string.h>

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture */

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* --- the remixes ------------------------------------------------------------------------------------------ */

#define CORE_MAX 3
#define ALL (-1) /* a status or a unit work word on every core unit standing */

/* the stage's hazards (BattleWork.debug's force bits: read where the game rolls them after an attack,
   btlevtcmd_WeaponAftereffect, and in the audience's frame) */
#define HZ_STAGE_FALL (BATTLE_DEBUG_FORCE_DESTROY_BG_A1 | BATTLE_DEBUG_FORCE_DESTROY_BG_A2)
#define HZ_OBJECTS (BATTLE_DEBUG_FORCE_IRON_FRAME_FALL | BATTLE_DEBUG_FORCE_OBJECT_FALL)
#define HZ_JETS (BATTLE_DEBUG_FORCE_NOZZLE_WORK | BATTLE_DEBUG_FORCE_NOZZLE_TURN) /* the nozzles' fire and fog */
#define HZ_CROWD BATTLE_DEBUG_FORCE_AUDIENCE_ITEM_THROW

typedef struct Br2Status {
    signed char who;  /* core index, or ALL; 0 with type 0: none */
    signed char type; /* StatusEffectType */
    signed char turns, strength;
} Br2Status;

typedef struct Br2Work {
    signed char who;  /* core index, or ALL */
    signed char index; /* -1 none */
    short value;
} Br2Work;

typedef struct Br2Hit {
    signed char type; /* -1 none */
    signed char chance, turns, strength;
} Br2Hit;

typedef struct Br2Phase {
    const char* line;    /* the telegraph (English) */
    Br2Status status[2];
    Br2Work work[2];     /* the boss's own AI, steered (each script's safe words: see its remix) */
    short minion[2];     /* BattleUnitType of the area's enemies brought in (0 none) */
    signed char minions; /* how many of minion[0] (minion[1] one) */
    Br2Hit hit;          /* the core's attacks give this from now on */
    signed char pierce;  /* the core's attacks pierce defense from now on */
    unsigned hazards;
} Br2Phase;

typedef struct Br2Remix {
    const char* name;  /* English, for the log */
    char area[4];
    short core[CORE_MAX]; /* BattleUnitType, 0 ends */
    short refill;          /* HP its scripts give back after its first fall (not scaled by the tier) */
    Br2Phase phase[2];     /* phases 2 and 3 */
    const char* tattle;
} Br2Remix;

#define NO_STATUS {0, 0, 0, 0}
#define NO_WORK {0, -1, 0}
#define NO_HIT {-1, 0, 0, 0}

/* The unit work words used below are the bosses' own scripts' (rels/<area>/src/unit/unit_boss_*.c), each a value
 * that script itself writes, so the boss only does sooner what it does anyway:
 *   Blooper work 3: turns before it wakes or rises (1: the next check);
 *   Hooktail work 5: her opening step (0: fire breath next);
 *   the Sirens' work 7: angry (1: Marilyn's lightning, Vivian's flame next; Beldam's blizzard drawn);
 *   Magnus and Magnus 2.0 work 1: turns before the fists come back (kept at 1); 2.0's work 7: the audience throw
 *     used (0: once more);
 *   Grubba work 1: his HP stage (2: posing, lariat and body slam drawn);
 *   Doopliss (fight 1) work 1: the HP under which he turns into Mario (high: at the next check);
 *   Cortez work 10: the bone rain charged (his second form only), his blades' work 1: turns to come back;
 *   Smorg work 1: turns to regrow (kept at 1), work 2: the claw next;
 *   Gloomtail work 0: her stage (4: charge, then the Megabreath; 2: the earthquake);
 *   Grodus work 2: his staff's fizzle chance (0: none);
 *   Bowser work 4: his opening step (0: fire breath next);
 *   the Shadow Queen work 0: her step (1: charge, then the dark wave). */
static const Br2Remix kRemix[] = {
    {"Lord Crump", "gor", {UNIT_LORD_CRUMP_PROLOGUE}, 0,
     {{"Lord Crump is charging up: guard his next hit!", {{0, STATUS_CHARGE, 1, 2}, NO_STATUS}, {NO_WORK, NO_WORK},
       {0, 0}, 0, NO_HIT, 0, HZ_CROWD},
      {"Lord Crump is fast now: two moves a turn!", {{0, STATUS_FAST, 2, 1}, NO_STATUS}, {NO_WORK, NO_WORK}, {0, 0}, 0,
       {STATUS_DIZZY, 30, 2, 0}, 0, 0}},
     "Lord Crump, back for more. He's been training, if you can believe it!<p>Hurt him and he charges up, then "
     "he gets fast. The crowd may throw things at you too, so keep an eye on them.<k>"},
    {"Blooper", "tik", {UNIT_BLOOPER}, 0,
     {{"Blooper's ink makes you dizzy now, and it comes back up sooner!", {NO_STATUS, NO_STATUS},
       {{0, 3, 1}, NO_WORK}, {0, 0}, 0, {STATUS_DIZZY, 40, 2, 0}, 0, 0},
      {"A Hammer Bro has come to help Blooper!", {{0, STATUS_HP_REGEN, 3, 1}, NO_STATUS}, {{0, 3, 1}, NO_WORK},
       {UNIT_HAMMER_BRO, 0}, 1, NO_HIT, 0, 0}},
     "It's Blooper, remixed! Its ink can make you dizzy, and it doesn't stay down for long.<p>Later a Hammer Bro "
     "comes to help it. Take out the tentacles, then hit the body hard!<k>"},
    {"Gold Fuzzy", "hei", {UNIT_GOLD_FUZZY}, 0,
     {{"Fuzzies are joining the Gold Fuzzy!", {{0, STATUS_CHARGE, 1, 1}, NO_STATUS}, {NO_WORK, NO_WORK},
       {UNIT_FUZZY, 0}, 2, NO_HIT, 0, 0},
      {"The Gold Fuzzy is slippery now: it may dodge, and it heals!",
       {{0, STATUS_DODGY, 2, 0}, {0, STATUS_HP_REGEN, 3, 1}}, {NO_WORK, NO_WORK}, {0, 0}, 0, NO_HIT, 0, 0}},
     "The Gold Fuzzy again, and this time it brings friends from the start of its tantrum.<p>Then it gets "
     "slippery and heals itself. Don't let it drag on!<k>"},
    {"Hooktail", "gon", {UNIT_HOOKTAIL}, 10,
     {{"Hooktail breathes Gloomtail's poison now: her breath comes next!", {NO_STATUS, NO_STATUS},
       {{0, 5, 0}, NO_WORK}, {0, 0}, 0, {STATUS_POISON, 50, 3, 1}, 0, 0},
      {"Bones answer Hooktail's roar, and the ceiling is coming down!", {{0, STATUS_ATTACK_UP, 2, 1}, NO_STATUS},
       {NO_WORK, NO_WORK}, {UNIT_RED_BONES, UNIT_DULL_BONES}, 1, NO_HIT, 0, HZ_STAGE_FALL | HZ_OBJECTS}},
     "That's Hooktail, remixed! Hurt her enough and she breathes poison like her brother Gloomtail.<p>Later the "
     "castle's Bones come to help her, and the stage starts falling apart. Keep your HP up!<k>"},
    {"the Shadow Sirens", "win", {UNIT_BELDAM_CHAPTER2, UNIT_MARILYN_CHAPTER2, UNIT_VIVIAN_CHAPTER2}, 0,
     {{"The Shadow Sirens are angry: lightning and fire are coming!", {NO_STATUS, NO_STATUS},
       {{ALL, 7, 1}, NO_WORK}, {0, 0}, 0, {STATUS_FREEZE, 25, 1, 0}, 0, 0},
      {"A Dark Puff drifts in, and Marilyn is charging up!", {{1, STATUS_CHARGE, 1, 2}, NO_STATUS},
       {NO_WORK, NO_WORK}, {UNIT_DARK_PUFF, 0}, 1, NO_HIT, 0, 0}},
     "The Shadow Sirens, remixed. They get angry much sooner: Marilyn's lightning and Vivian's fire come early, "
     "and their hits can freeze you.<p>Then a Dark Puff joins them. Beldam first, if you can!<k>"},
    {"Magnus von Grapple", "mri", {UNIT_MAGNUS}, 0,
     {{"Magnus von Grapple is electrified, and his fists come back faster!",
       {{0, STATUS_ELECTRIC, 2, 0}, NO_STATUS}, {NO_WORK, NO_WORK}, {0, 0}, 0, NO_HIT, 0, 0},
      {"An X-Naut rushes in, and Magnus's hits lower your defense!", {NO_STATUS, NO_STATUS}, {NO_WORK, NO_WORK},
       {UNIT_X_NAUT, 0}, 1, {STATUS_DEFENSE_DOWN, 40, 2, 1}, 0, HZ_OBJECTS}},
     "Magnus von Grapple, remixed! His body gets electrified, so don't touch him without protection.<p>His "
     "fists come back quicker, an X-Naut helps him, and his punches soften you up.<k>"},
    {"Macho Grubba", "tou", {UNIT_MACHO_GRUBBA}, 0,
     {{"Macho Grubba is stacking his charge, and the jets are live!", {{0, STATUS_CHARGE, 1, 3}, NO_STATUS},
       {{0, 1, 2}, NO_WORK}, {0, 0}, 0, NO_HIT, 0, HZ_JETS},
      {"Grubba stacks it even higher, and the crowd is throwing things!",
       {{0, STATUS_CHARGE, 1, 3}, {0, STATUS_ATTACK_UP, 2, 1}}, {NO_WORK, NO_WORK}, {0, 0}, 0, NO_HIT, 0, HZ_CROWD}},
     "Macho Grubba, remixed. He stacks charge on charge, so one hit from him can hurt a lot!<p>The Pit's jets "
     "fire and fog, and the crowd joins in. Guard his big hits, and hit him while he poses.<k>"},
    {"Doopliss", "jin", {UNIT_DOOPLISS_CHAPTER4_FIGHT1}, 0,
     {{"Doopliss is about to become Mario and copy his moves!", {NO_STATUS, NO_STATUS}, {{0, 1, 999}, NO_WORK},
       {UNIT_BOO, 0}, 1, NO_HIT, 0, 0},
      {"Doopliss plays tricks: his hits can confuse you!", {{0, STATUS_DODGY, 2, 0}, NO_STATUS}, {NO_WORK, NO_WORK},
       {0, 0}, 0, {STATUS_CONFUSE, 40, 2, 0}, 0, HZ_STAGE_FALL}},
     "Doopliss, remixed! He copies Mario much sooner, and a Boo comes to play.<p>Later his tricks can confuse "
     "you, and he gets hard to hit. Stay sharp!<k>"},
    {"Cortez", "muj", {UNIT_CORTEZ}, 40,
     {{"Embers join Cortez, and his bones are about to rain down!", {NO_STATUS, NO_STATUS}, {NO_WORK, NO_WORK},
       {UNIT_EMBER, 0}, 1, NO_HIT, 0, 0},
      {"Cortez's blades poison now, and they come back faster!", {{0, STATUS_ATTACK_UP, 2, 1}, NO_STATUS},
       {NO_WORK, NO_WORK}, {0, 0}, 0, {STATUS_POISON, 40, 3, 1}, 0, HZ_CROWD}},
     "Cortez, remixed. An Ember joins his crew and his bone rain comes sooner.<p>Then his blades poison and "
     "come back faster. Break them, then go for him!<k>"},
    {"Lord Crump", "muj", {UNIT_LORD_CRUMP_CHAPTER5}, 30,
     {{"Lord Crump is charging up, and a Putrid Piranha has sprouted!", {{0, STATUS_CHARGE, 1, 3}, NO_STATUS},
       {NO_WORK, NO_WORK}, {UNIT_PUTRID_PIRANHA, 0}, 1, NO_HIT, 0, 0},
      {"Lord Crump is fast now, and things are falling!", {{0, STATUS_FAST, 2, 1}, NO_STATUS}, {NO_WORK, NO_WORK},
       {0, 0}, 0, NO_HIT, 0, HZ_STAGE_FALL | HZ_OBJECTS}},
     "Lord Crump again, remixed. He charges up, and a Putrid Piranha sprouts beside him.<p>Then he gets fast "
     "and the stage starts falling. Watch out for poison!<k>"},
    {"Smorg", "rsh", {UNIT_SMORG}, 0,
     {{"Smorg's tentacles regrow faster, and its miasma makes you dizzy!", {NO_STATUS, NO_STATUS},
       {NO_WORK, NO_WORK}, {0, 0}, 0, {STATUS_DIZZY, 40, 2, 0}, 0, 0},
      {"Smorg is regenerating, and its claw comes out next!", {{0, STATUS_HP_REGEN, 3, 3}, NO_STATUS},
       {{0, 2, 1}, NO_WORK}, {0, 0}, 0, NO_HIT, 0, 0}},
     "Smorg, remixed! Its tentacles grow back really fast, and the miasma makes you dizzy.<p>Later it heals "
     "itself and brings out the claw. Hit hard while its tentacles are down!<k>"},
    {"Magnus von Grapple 2.0", "aji", {UNIT_MAGNUS2_0}, 0,
     {{"Magnus 2.0 can throw the audience again, and an Elite X-Naut joins!", {NO_STATUS, NO_STATUS},
       {{0, 7, 0}, NO_WORK}, {UNIT_ELITE_X_NAUT, 0}, 1, NO_HIT, 0, 0},
      {"Magnus 2.0 is electrified, and his attacks pierce your defense!", {{0, STATUS_ELECTRIC, 2, 0}, NO_STATUS},
       {NO_WORK, NO_WORK}, {UNIT_X_NAUT_PHD, 0}, 1, NO_HIT, 1, 0}},
     "Magnus 2.0, remixed. He gets to throw the audience again, and X-Nauts come to help.<p>Later he's "
     "electrified and his attacks pierce defense. Superguard what you can!<k>"},
    {"Gloomtail", "las", {UNIT_GLOOMTAIL}, 0,
     {{"Gloomtail is charging her Megabreath: it hits next turn!", {NO_STATUS, NO_STATUS}, {{0, 0, 4}, NO_WORK},
       {0, 0}, 0, {STATUS_BURN, 40, 2, 0}, 0, 0},
      {"Dry Bones and a Chain Chomp join Gloomtail, and the ground shakes!", {NO_STATUS, NO_STATUS},
       {NO_WORK, NO_WORK}, {UNIT_DRY_BONES, UNIT_CHAIN_CHOMP}, 1, NO_HIT, 0, HZ_STAGE_FALL}},
     "Gloomtail, remixed! She charges her Megabreath early, and her breath burns like Hooktail's.<p>Later Dry "
     "Bones and a Chain Chomp join her. Guard the Megabreath, or eat a mushroom first!<k>"},
    {"Sir Grodus", "las", {UNIT_GRODUS}, 0,
     {{"A Dark Wizzerd joins Sir Grodus, and his spells can't fizzle!", {NO_STATUS, NO_STATUS}, {{0, 2, 0}, NO_WORK},
       {UNIT_DARK_WIZZERD, 0}, 1, NO_HIT, 0, 0},
      {"Sir Grodus is quick now: two spells a turn!", {{0, STATUS_FAST, 2, 1}, NO_STATUS}, {NO_WORK, NO_WORK}, {0, 0},
       0, {STATUS_BURN, 30, 2, 0}, 0, 0}},
     "Sir Grodus, remixed. A Dark Wizzerd comes to his aid, and his spells stop fizzling.<p>Then he casts two "
     "spells a turn. Clear his Grodus Xs fast!<k>"},
    {"Bowser and Kammy", "las", {UNIT_BOWSER_CHAPTER8, UNIT_KAMMY_KOOPA}, 0,
     {{"Bowser is huge now, and his fire breath comes next!", {{0, STATUS_HUGE, 2, 2}, NO_STATUS},
       {{0, 4, 0}, NO_WORK}, {0, 0}, 0, NO_HIT, 0, 0},
      {"A Dry Bones joins Bowser and Kammy, and the crowd is throwing things!", {{1, STATUS_CHARGE, 1, 2}, NO_STATUS},
       {NO_WORK, NO_WORK}, {UNIT_DRY_BONES, 0}, 1, NO_HIT, 0, HZ_CROWD}},
     "Bowser and Kammy, remixed! Kammy's magic makes Bowser huge, and his fire comes sooner.<p>Later a Dry "
     "Bones joins them and the crowd gets rowdy. Take Kammy down first!<k>"},
    {"the Shadow Queen", "las", {UNIT_SHADOW_QUEEN_DEMON}, 0,
     {{"The Shadow Queen is charging her dark wave: it hits everyone soon!", {NO_STATUS, NO_STATUS},
       {{0, 0, 1}, NO_WORK}, {UNIT_PHANTOM_EMBER, 0}, 1, NO_HIT, 0, 0},
      {"The Shadow Queen is regenerating, and her magic confuses!", {{0, STATUS_HP_REGEN, 3, 3}, NO_STATUS},
       {NO_WORK, NO_WORK}, {0, 0}, 0, {STATUS_CONFUSE, 40, 2, 0}, 0, 0}},
     "The Shadow Queen, remixed. She charges her dark wave early, and a Phantom Ember joins her.<p>Later she "
     "heals herself and her magic confuses. Keep everyone's HP up!<k>"},
};
#define REMIXES ((int)(sizeof(kRemix) / sizeof(kRemix[0])))

static const char* const kTierNames[PORT_BR2_TIERS] = {"Normal", "Hard", "Expert"};
static const char* const kTierNotes[PORT_BR2_TIERS] = {
    "The remixes as they are.",
    "The bosses have 30% more HP and hit 1 harder; the phases' buffs are stronger.",
    "The bosses have 70% more HP and hit 2 harder; more minions, and the crowd throws things from the second phase.",
};
static const int kTierHp[PORT_BR2_TIERS] = {100, 130, 170};

const char* portBossRush2TierName(int tier) {
    return tier >= 1 && tier <= PORT_BR2_TIERS ? kTierNames[tier - 1] : "";
}

const char* portBossRush2TierNote(int tier) {
    return tier >= 1 && tier <= PORT_BR2_TIERS ? kTierNotes[tier - 1] : "";
}

const char* portBossRush2PhaseLine(int boss, int phase) {
    return boss >= 0 && boss < REMIXES && phase >= 2 && phase <= 3 ? kRemix[boss].phase[phase - 2].line : "";
}

/* --- the fight's state ------------------------------------------------------------------------------------ */

static int sOn;        /* this battle is a remixed one */
static int sBoss;      /* kRemix index */
static int sTier;      /* 1..PORT_BR2_TIERS */
static int sPhase;     /* 1..3 */
static int sPending;   /* phases reached and not yet applied (bits: 1 phase 2, 2 phase 3) */
static int sDealt;     /* damage dealt to the core */
static int sCoreId[8]; /* core units' ids (-1 none) */
static int sCoreOf[8]; /* each one's core index */
static int sCoreMax[8]; /* each one's max HP, read at its first hit (after the variant's) */
static int sCores;
static int sMinionsMade;
static int sLastTurn = -1; /* the turn the standing changes were last made */
static const char* sTelegraph;

const char* portBossRush2Telegraph(void) {
    return sOn && gp != NULL && gp->inBattle ? sTelegraph : NULL;
}

/* --- the Pit of 1000's boss floors (port/include/port/pit1000.h, portPit1000RemixBoss) ----------------------- */

/* A remixed boss on a map of its own the Pit of 1000's floor script runs (the boss rush's maps are its own mode's):
 * the area's prefix (its REL and battle table), the files of the boss rush's map for it, the battle table's entry,
 * the room whose text has its speeches, and the chapter it stands for. The Shadow Queen isn't one: her fight is
 * two battles (the first held off), which only the boss rush's script plays. */
static const struct {
    const char* map;
    const char* files;
    int battle;
    const char* text;
    int chapter;
} kPitBoss[REMIXES] = {
    {"gor_b0", "gor_00", 2, NULL, 0},     {"tik_b0", "tik_02", 3, NULL, 0},    {"hei_b0", "hei_10", 19, NULL, 1},
    {"gon_b0", "gon_11", 20, NULL, 1},    {"win_b0", "win_00", 4, NULL, 2},    {"mri_b0", "mri_20", 20, "mri_01", 2},
    {"tou_b0", "tou_03", 23, NULL, 3},    {"jin_b0", "jin_04", 5, NULL, 4},    {"muj_b0", "muj_12", 4, NULL, 5},
    {"muj_b1", "muj_12", 5, "muj_00", 5}, {"rsh_b0", "rsh_06_a", 1, NULL, 6}, {"aji_b0", "aji_00", 5, "aji_14", 7},
    {"las_b0", "las_26", 14, NULL, 8},    {"las_b1", "las_28", 15, NULL, 8},   {"las_b2", "las_28", 13, NULL, 8},
    {NULL, NULL, -1, NULL, 9},
};

/* the tier by depth: Normal before floor 300, Hard to 699, Expert from 700 */
static int pitTier(int floor) {
    return floor < 300 ? PORT_BR2_NORMAL : floor < 700 ? PORT_BR2_HARD : PORT_BR2_EXPERT;
}

/* Floor f's boss: one of the remixes within a chapter of the depth the floor stands for (the Pit of 1000's own
 * rule: 50 the first chapters', then a chapter deeper each 100 floors), picked from the run's seed and the floor
 * alone, so a continued run and a leaderboard's playback meet the same one. */
int portPit1000RemixBoss(int floor, unsigned seed, const char** map, int* battle, const char** name, int* chapter) {
    const int c = floor < 100 ? 1 : (1 + (floor - 100) / 100 > 8 ? 8 : 1 + (floor - 100) / 100);
    unsigned h = 0x811C9DC5u;
    int i, n = 0, k;
    for (i = 0; i < REMIXES; i++) {
        n += kPitBoss[i].map != NULL && kPitBoss[i].chapter >= c - 1 && kPitBoss[i].chapter <= c + 1;
    }
    if (n == 0) {
        return 0;
    }
    h = (h ^ seed) * 16777619u;
    h = (h ^ (unsigned)floor) * 16777619u;
    h ^= h >> 15;
    k = (int)(h % (unsigned)n);
    for (i = 0; i < REMIXES; i++) {
        if (kPitBoss[i].map != NULL && kPitBoss[i].chapter >= c - 1 && kPitBoss[i].chapter <= c + 1 && k-- == 0) {
            *map = kPitBoss[i].map;
            *battle = kPitBoss[i].battle;
            *name = kRemix[i].name;
            *chapter = kPitBoss[i].chapter;
            return 1;
        }
    }
    return 0;
}

/* the remix of the Pit of 1000's boss floor Mario is on, or -1 */
static int pitRemixHere(void) {
    int i;
    if (!portPit1000Active() || portPit1000FloorKind() != PIT1000_BOSS || gp == NULL) {
        return -1;
    }
    for (i = 0; i < REMIXES; i++) {
        if (kPitBoss[i].map != NULL && strcmp(gp->currentMapName, kPitBoss[i].map) == 0) {
            return i;
        }
    }
    return -1;
}

/* Remix v2's bosses (port/include/port/remix2.h, remix2_bosses): the remix of the story's boss fight setting
 * up now in its own room (kPitBoss's files: the story's room for it), or -1. The fight must have one of the
 * remix's core units, so the room's other fights (the Gold Fuzzy's meadow) and a room two bosses share stay
 * apart. Never in a mode's own fights. */
static int storyRemixHere(const BattleWork* wp) {
    const NpcBattleInfo* info = wp != NULL && wp->fbatInfo != NULL ? wp->fbatInfo->setup : NULL;
    const BattleGroupSetup* g = info != NULL ? info->groupSetup : NULL;
    int i, e, k;
    if (portRemix2Bosses() <= 0 || gp == NULL || g == NULL || g->enemyData == NULL ||
        (portModeStatus()->mode != PORT_MODE_NONE && !portModeStatus()->finished) || portPit1000Active()) {
        return -1;
    }
    for (i = 0; i < REMIXES; i++) {
        if (kPitBoss[i].files == NULL || strcmp(gp->currentMapName, kPitBoss[i].files) != 0) {
            continue;
        }
        for (e = 0; e < g->numEnemies; e++) {
            const BattleUnitSetup* u = &g->enemyData[e];
            for (k = 0; u->unitKindParams != NULL && k < CORE_MAX && kRemix[i].core[k] != 0; k++) {
                if ((int)u->unitKindParams->unitType == kRemix[i].core[k]) {
                    return i;
                }
            }
        }
    }
    return -1;
}

static int remixRunning(const BattleWork* wp, int* boss, int* tier) {
    const PortModeStatus* s = portModeStatus();
    const int pit = pitRemixHere();
    const int story = storyRemixHere(wp);
    if (story >= 0) {
        *boss = story;
        *tier = portRemix2Bosses() >= 2 ? PORT_BR2_HARD : PORT_BR2_NORMAL;
        printf("[bossrush2] the story's %s: its remix (Remix, %s)\n", kRemix[story].name, kTierNames[*tier - 1]);
        fflush(stdout);
        return 1;
    }
    if (pit >= 0) {
        *boss = pit;
        *tier = pitTier(portPit1000Floor());
        printf("[bossrush2] Pit of 1000 floor %d: %s's remix\n", portPit1000Floor(), kRemix[pit].name);
        fflush(stdout);
        return 1;
    }
    if (s->mode != PORT_MODE_BOSS_RUSH || s->remix <= 0 || s->finished || s->step < 1 || s->step > REMIXES ||
        gp == NULL || !portModsIsHostMap(gp->currentMapName) ||
        strncmp(gp->currentMapName, kRemix[s->step - 1].area, 3) != 0) {
        return 0;
    }
    *boss = s->step - 1;
    *tier = s->remix > PORT_BR2_TIERS ? PORT_BR2_TIERS : s->remix;
    return 1;
}

static int coreIndexOfKind(int kind) {
    int k;
    for (k = 0; k < CORE_MAX && kRemix[sBoss].core[k] != 0; k++) {
        if (kRemix[sBoss].core[k] == kind) {
            return k;
        }
    }
    return -1;
}

static int coreSlot(const BattleUnit* u) {
    int i;
    for (i = 0; u != NULL && i < sCores; i++) {
        if (sCoreId[i] == u->unitId) {
            return i;
        }
    }
    return -1;
}

static BattleUnit* coreUnit(int i) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u;
    if (wp == NULL || i < 0 || i >= sCores || sCoreId[i] < 0 || sCoreId[i] >= BATTLE_UNIT_MAX) {
        return NULL;
    }
    u = wp->units[sCoreId[i]];
    return u != NULL && u->alliance == 1 && u->currentHp > 0 ? u : NULL;
}

/* the core's HP the phases are lines of: each core unit's max HP read at the first hit that asks (the variant's HP
 * is set after its entry). Read here, not only in a hit that did damage: a fight whose first hits all came to 0
 * (Magnus von Grapple's defence of 1 against a level-2 Mario's Jump, the file's own loadout) had a pool of 0, so a
 * test's god power, kept within the next phase's line, added nothing, and the fight ran its 200 turns at 30/30 */
static int pool(void) {
    int i, p = kRemix[sBoss].refill;
    for (i = 0; i < sCores; i++) {
        if (sCoreMax[i] == 0) {
            const BattleUnit* u = _battleWorkPointer != NULL && sCoreId[i] >= 0 ? _battleWorkPointer->units[sCoreId[i]]
                                                                                : NULL;
            sCoreMax[i] = u != NULL ? u->maxHp : 0;
        }
        p += sCoreMax[i];
    }
    return p;
}

/* the damage dealt at which phase 2 and 3 begin */
static int lineOf(int phase) {
    const int p = pool();
    return phase == 2 ? (p * 40 + 99) / 100 : (p * 75 + 99) / 100;
}

/* --- the variants: HP and attack by the tier, the remix's Tattle ------------------------------------------- */

/* a remix's Tattle Log entry's key (tattles_plus_aurora.c's pc_tattles.txt) */
static void remixKey(int i, char* out, size_t size) {
    snprintf(out, size, "br2 %s %s", kRemix[i].name, kRemix[i].area);
}

static void armVariants(void) {
    static PortEnemyVariant sV[CORE_MAX];
    int k, n = 0;
    for (k = 0; k < CORE_MAX && kRemix[sBoss].core[k] != 0; k++) {
        PortEnemyVariant* v = &sV[n++];
        portEnemyVariantInit(v, kRemix[sBoss].core[k]);
        v->hpPercent = kTierHp[sTier - 1];
        v->attack = sTier - 1;
        v->color = sTier == PORT_BR2_EXPERT ? 0xFFC0C0FFu : 0xFFFFFFFFu;
        snprintf(v->tattle, sizeof(v->tattle), "%s", portGameLayout(portPgTr(kRemix[sBoss].tattle), 30, 3));
        {
            char key[48]; /* (the Tattle Log's Paper Cut page: port/include/port/tattles_plus.h) */
            remixKey(sBoss, key, sizeof(key));
            portTattlesPlusFoe(kRemix[sBoss].core[k], key);
        }
    }
    portEnemyVariantArm(sV, n);
}

/* --- the hooks -------------------------------------------------------------------------------------------- */

/* Btl_UnitSetup(wp), before: a remixed fight begins */
static int unitSetupPre(BOOL* result, BattleWork** wpp) {
    int boss = 0, tier = 0;
    (void)result;
    /* (wpp: the fight setting up, for the story's boss rooms) */
    sOn = remixRunning(wpp != NULL ? *wpp : NULL, &boss, &tier);
    sCores = 0;
    sPhase = 1;
    sPending = 0;
    sDealt = 0;
    sMinionsMade = 0;
    sLastTurn = -1;
    sTelegraph = NULL;
    if (!sOn) {
        return 0;
    }
    sBoss = boss;
    sTier = tier;
    armVariants();
    {
        /* (a log line only, nothing on screen: a boss of two fights, the Shadow Queen's second form, sets up a
           remixed fight twice, and the second read as the remix begun twice, r62_adfix12. Said as its own fight) */
        static int sLastBoss = -1;
        static u32 sLastAt;
        const u32 now = VIGetRetraceCount();
        const int again = sLastBoss == sBoss && now - sLastAt < 60u * 60u * 5u;
        printf("[bossrush2] %s: the remix %s (%s)\n", kRemix[sBoss].name,
               again ? "goes on: its next fight, the phases from the start" : "begins", kTierNames[sTier - 1]);
        fflush(stdout);
        sLastBoss = sBoss;
        sLastAt = now;
    }
    return 0;
}

/* BtlUnit_Entry(setup), after: a core unit noted (also one a script brings in mid-fight) */
static void entryPost(BattleUnit** result, BattleUnitSetup* setup) {
    BattleUnit* u = *result;
    int k;
    (void)setup;
    if (!sOn || u == NULL) {
        return;
    }
    if ((k = coreSlot(u)) >= 0 && coreIndexOfKind((int)u->currentKind) < 0) {
        sCoreId[k] = -1; /* (another unit in a fallen core unit's place: a summon's) */
    }
    if (u->alliance != 1 || sCores >= (int)(sizeof(sCoreId) / sizeof(sCoreId[0])) ||
        (k = coreIndexOfKind((int)u->currentKind)) < 0 || coreSlot(u) >= 0) {
        return;
    }
    sCoreId[sCores] = u->unitId;
    sCoreOf[sCores] = k;
    sCoreMax[sCores] = 0; /* (read at the first hit: the variant's HP is set after this) */
    sCores++;
}

static void reach(int phase) {
    sPhase = phase;
    sPending |= 1 << (phase - 2);
    sTelegraph = kRemix[sBoss].phase[phase - 2].line;
    printf("[bossrush2] %s: phase %d at turn %d (%d of %d dealt): %s\n", kRemix[sBoss].name, phase,
           _battleWorkPointer != NULL ? (int)_battleWorkPointer->turnCount : -1, sDealt, pool(), sTelegraph);
    fflush(stdout);
    if (portModeStatus()->mode == PORT_MODE_NONE) {
        /* (the story's and the Pit of 1000's remixes: no run's box. A mode's run shows it in its box alone,
           modes.cpp: this notice as well put the line on screen twice, r62's 03_crump_phase) */
        portCoopNotice(sTelegraph);
    }
}

/* BattleCalculateDamage(...), after: a hit on the core counted; never past the next phase's line */
static void damagePost(s32* result, BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part,
                       BattleWeapon* weapon, u32* resultFlags, u32 flags) {
    int damage = *result;
    (void)attacker, (void)part, (void)weapon, (void)resultFlags, (void)flags;
    if (!sOn || target == NULL || damage <= 0 || coreSlot(target) < 0) {
        return;
    }
    if (sPending != 0) {
        damage = 0; /* (a phase reached and not yet played: the boss holds until the enemies' turn plays it) */
    } else if (sPhase < 3) {
        const int left = lineOf(sPhase + 1) - sDealt;
        if (left > 0 && damage > left) {
            damage = left;
        }
    }
    *result = damage;
    sDealt += damage;
    while (sPhase < 3 && sDealt >= lineOf(sPhase + 1)) {
        reach(sPhase + 1);
    }
}

/* a test's god power (story_test_aurora.c, TTYD_GOD_POWER) on a hit the remix already counted: scaled within the
 * same rules (never past the next phase's line, nothing while a phase reached holds the boss), so the phases still
 * play. It multiplied after the remix's cap: Lord Crump's 2 became 20 and a held 0 became 10, the boss fell in one
 * turn with phase 2 never played, and a row waiting on the partner's turn ran into Blooper's opening. */
int portBossRush2GodHit(const BattleUnit* target, int damage, int power) {
    int extra;
    if (!sOn || target == NULL || coreSlot(target) < 0) {
        return -1;
    }
    if (sPending != 0) {
        return damage; /* (held, as damagePost left it) */
    }
    extra = (damage > 0 ? damage : 1) * power - damage;
    if (sPhase < 3) {
        const int left = lineOf(sPhase + 1) - sDealt;
        if (extra > left) {
            extra = left > 0 ? left : 0;
        }
    }
    if (extra <= 0) {
        return damage;
    }
    sDealt += extra;
    while (sPhase < 3 && sDealt >= lineOf(sPhase + 1)) {
        reach(sPhase + 1);
    }
    return damage + extra;
}

/* the status of a phase's borrowed hit into the weapon (the larger chance wins) */
static void hitStatus(BattleWeapon* w, const Br2Hit* h, int chance) {
    u8* c = NULL;
    s8* time = NULL;
    s8* strength = NULL;
    s8 sign = 1;
    switch (h->type) {
        case STATUS_DIZZY: c = &w->dizzyChance; time = &w->dizzyTime; break;
        case STATUS_POISON: c = &w->poisonChance; time = &w->poisonTime; strength = &w->poisonStrength; break;
        case STATUS_CONFUSE: c = &w->confuseChance; time = &w->confuseTime; break;
        case STATUS_BURN: c = &w->burnChance; time = &w->burnTime; break;
        case STATUS_FREEZE: c = &w->freezeChance; time = &w->freezeTime; break;
        case STATUS_DEFENSE_DOWN:
            c = &w->defChangeChance; time = &w->defChangeTime; strength = &w->defChangeStrength; sign = -1;
            break;
        default: return;
    }
    if (*c >= (u8)chance) {
        return;
    }
    *c = (u8)chance;
    *time = h->turns;
    if (strength != NULL) {
        *strength = (s8)(sign * (h->strength > 0 ? h->strength : 1));
    }
}

#define COPIES 8
static BattleWeapon sCopies[COPIES];
static int sCopyNext;

/* BattleCheckDamage(attacker, target, part, weapon, flags), before: the core's attack with the phases' statuses */
static int checkDamagePre(s32* result, BattleUnit** attacker, BattleUnit** target, BattleUnitPart** part,
                          BattleWeapon** weapon, s32* flags) {
    BattleWeapon* w;
    int p, pierce = 0, any = 0;
    (void)result, (void)part, (void)flags;
    if (!sOn || sPhase < 2 || *attacker == NULL || *target == NULL || *weapon == NULL || (*attacker)->alliance != 1 ||
        (*target)->alliance != 0 || coreSlot(*attacker) < 0 || (*weapon)->hpDamageFn == NULL) {
        return 0;
    }
    /* (only the phases already in play: applied, not just reached) */
    for (p = 2; p <= 3; p++) {
        const Br2Phase* ph = &kRemix[sBoss].phase[p - 2];
        if (p > sPhase || (sPending & (1 << (p - 2)))) {
            continue;
        }
        any |= ph->hit.type >= 0;
        pierce |= ph->pierce;
    }
    if (!any && !pierce) {
        return 0;
    }
    w = &sCopies[sCopyNext];
    sCopyNext = (sCopyNext + 1) % COPIES;
    *w = **weapon;
    if (pierce) {
        w->special |= SPECIAL_PIERCES_DEFENSE;
    }
    for (p = 2; p <= 3; p++) {
        const Br2Phase* ph = &kRemix[sBoss].phase[p - 2];
        if (p <= sPhase && !(sPending & (1 << (p - 2))) && ph->hit.type >= 0) {
            const int chance = ph->hit.chance + 10 * (sTier - 1);
            hitStatus(w, &ph->hit, chance > 90 ? 90 : chance);
        }
    }
    *weapon = w;
    return 0;
}

/* --- a phase applied ---------------------------------------------------------------------------------------- */

/* the area's battle table's entry for a kind of enemy (its item table, height and work), or NULL */
static const BattleUnitSetup* templateOf(int kind) {
    const AreaData* a = areaDataPtr(kRemix[sBoss].area);
    const NpcSetupBattleInfo* table = a != NULL ? (const NpcSetupBattleInfo*)a->btlSetupTbl : NULL;
    int i, s, u;
    for (i = 0; table != NULL && table[i].name != NULL && i < 512; i++) {
        for (s = 0; s < 2; s++) {
            const NpcBattleSelect* sel = s == 0 ? table[i].select : table[i].altSelect;
            for (; sel != NULL && sel->weight > 0; sel++) {
                const BattleGroupSetup* g = sel->groupSetup;
                for (u = 0; g != NULL && g->enemyData != NULL && u < g->numEnemies; u++) {
                    const BattleUnitSetup* e = &g->enemyData[u];
                    if (e->unitKindParams != NULL && e->alliance == 1 && (int)e->unitKindParams->unitType == kind) {
                        return e;
                    }
                }
            }
        }
    }
    return NULL;
}

#define MINION_SETUPS 8
static BattleUnitSetup sMinionSetup[MINION_SETUPS];

/* the minions standing (ours) */
static int minionsStanding(void) {
    BattleWork* wp = _battleWorkPointer;
    int i, n = 0;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        n += u != NULL && u->alliance == 1 && u->currentHp > 0 && (u->attributeFlags & UNIT_ATTR_IGNORE_FOR_CLEAR) &&
             coreSlot(u) < 0;
    }
    return n;
}

/* the nearest any enemy (standing, or fallen and still in its place) is to x, at its home or where it is now */
static float nearestEnemy(float x) {
    BattleWork* wp = _battleWorkPointer;
    float best = 1e9f;
    int i, j;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        if (u == NULL || u->alliance != 1) {
            continue;
        }
        for (j = 0; j < 2; j++) {
            float d = (j == 0 ? u->homePosition.x : u->position.x) - x;
            d = d < 0.0f ? -d : d;
            best = d < best ? d : best;
        }
    }
    return best;
}

/* a minion's x: 60 in front of the boss (side -1) or behind it (1), within 30..200, and never on another enemy's
 * x. Two enemies on one x stop an attack that sweeps the enemies front to back: Koops' Power Shell moves 0 to the
 * second, btlevtcmd_MovePosition leaves his move speed at 0 (the game's own sum), and his run off the stage after
 * the last one never ends; the attack waits forever, and so does a fallen boss's dead_event (btlevtcmd_WaitAttackEnd).
 * Expert's second Dry Bones, at Bowser's x + 60, stood under Kammy (x 150): the full Expert rush stalled at las_m2. */
#define MINION_GAP 25.0f
static float minionX(float lead, float side) {
    static const float kStep[] = {60.0f, 90.0f, 30.0f, 120.0f, 150.0f};
    float best = 100.0f, bestGap = -1.0f;
    int pass, k;
    for (pass = 0; pass < 2; pass++) {
        const float dir = pass == 0 ? side : -side; /* (the side asked first, then the other) */
        for (k = 0; k < (int)(sizeof(kStep) / sizeof(kStep[0])); k++) {
            float x = lead + dir * kStep[k], gap;
            x = x < 30.0f ? 30.0f : x > 200.0f ? 200.0f : x;
            gap = nearestEnemy(x);
            if (gap >= MINION_GAP) {
                return x;
            }
            if (gap > bestGap) {
                bestGap = gap;
                best = x;
            }
        }
    }
    /* none near the boss (a boss far back, Hooktail's x past 300: every step clamped to 200, her three minions on
       one x): the first clear place from 200 down to 30, else the one farthest from the rest */
    for (k = 0; k <= 34; k++) {
        const float x = 200.0f - 5.0f * (float)k;
        const float gap = nearestEnemy(x);
        if (gap >= MINION_GAP) {
            return x;
        }
        if (gap > bestGap) {
            bestGap = gap;
            best = x;
        }
    }
    return best;
}

/* one of the area's enemies brought in beside the boss as a summon is: not counted for the fight's end (the
   boss's fall ends it, as the Paper Mario 64 modes' escorts' does), no drops */
static void minion(int kind) {
    const BattleUnitSetup* tpl = templateOf(kind);
    const BattleUnit* lead = coreUnit(0);
    BattleUnitSetup* s;
    BattleUnit* u;
    float x;
    if (tpl == NULL) {
        printf("[bossrush2] %s: no %d in %s's battles: no minion\n", kRemix[sBoss].name, kind, kRemix[sBoss].area);
        fflush(stdout);
        return;
    }
    if (minionsStanding() >= 3) {
        return; /* (never more than three at a time) */
    }
    s = &sMinionSetup[sMinionsMade % MINION_SETUPS];
    *s = *tpl;
    s->alliance = 1;
    s->itemDropTable = NULL;
    /* in front of the boss (nearer Mario), then behind it, by turns; never on another enemy's x (minionX) */
    x = minionX(lead != NULL ? lead->homePosition.x : 100.0f, sMinionsMade % 2 == 0 ? -1.0f : 1.0f);
    s->position.x = x;
    s->position.z = (sMinionsMade % 2 == 0) ? 30.0f : -20.0f;
    u = BtlUnit_Spawn(s, 0);
    sMinionsMade++;
    if (u == NULL) {
        printf("[bossrush2] %s: no room for a minion\n", kRemix[sBoss].name);
        fflush(stdout);
        return;
    }
    u->attributeFlags = (BattleUnitAttribute_Flags)(u->attributeFlags | UNIT_ATTR_IGNORE_FOR_CLEAR);
    {
        /* (in the place of a fallen core unit, a Siren say: never counted as the boss) */
        int i;
        for (i = 0; i < sCores; i++) {
            if (sCoreId[i] == u->unitId) {
                sCoreId[i] = -1;
            }
        }
    }
    printf("[bossrush2] %s: minion %d joins at x %.0f\n", kRemix[sBoss].name, kind, x);
    fflush(stdout);
}

static void eachCore(int who, void (*fn)(BattleUnit*, const void*), const void* arg) {
    int i;
    for (i = 0; i < sCores; i++) {
        BattleUnit* u = coreUnit(i);
        if (u != NULL && (who == ALL || sCoreOf[i] == who)) {
            fn(u, arg);
            if (who != ALL) {
                return; /* (the first standing of that kind) */
            }
        }
    }
}

static void giveStatus(BattleUnit* u, const void* arg) {
    const Br2Status* st = (const Br2Status*)arg;
    int strength = st->strength, turns = st->turns;
    if (st->type == STATUS_CHARGE || st->type == STATUS_ATTACK_UP || st->type == STATUS_DEFENSE_UP ||
        st->type == STATUS_HP_REGEN) {
        strength += sTier - 1;
    }
    turns += sTier == PORT_BR2_EXPERT ? 1 : 0;
    BtlUnit_SetStatus(u, (StatusEffectType)st->type, (s8)turns, (s8)strength);
}

static void setWork(BattleUnit* u, const void* arg) {
    const Br2Work* w = (const Br2Work*)arg;
    u->work[w->index] = (EvtWord)w->value;
}

/* the boss's own words a phase may only set in some of its states (see each remix) */
static int workAllowed(const Br2Work* w, const BattleUnit* u) {
    if (u == NULL) {
        return 0;
    }
    switch ((int)u->currentKind) {
        case UNIT_DOOPLISS_CHAPTER4_FIGHT1: return (int)u->work[0] != 2; /* (not once he's Mario) */
        case UNIT_GLOOMTAIL: return w->value != 4 || (int)u->work[0] < 4 || (int)u->work[0] == 7;
        case UNIT_SMORG: return (int)u->work[2] == 0; /* (the claw not already chosen) */
        default: return 1;
    }
}

static void applyPhase(int phase) {
    const Br2Phase* ph = &kRemix[sBoss].phase[phase - 2];
    BattleWork* wp = _battleWorkPointer;
    int k, n;
    printf("[bossrush2] %s: phase %d begins\n", kRemix[sBoss].name, phase);
    fflush(stdout);
    for (k = 0; k < 2; k++) {
        if (ph->status[k].type != 0) { /* (STATUS_ALLERGIC, 0, is never a phase's) */
            eachCore(ph->status[k].who, giveStatus, &ph->status[k]);
        }
        if (ph->work[k].index >= 0) {
            int i;
            for (i = 0; i < sCores; i++) {
                BattleUnit* u = coreUnit(i);
                if (u != NULL && (ph->work[k].who == ALL || sCoreOf[i] == ph->work[k].who) &&
                    workAllowed(&ph->work[k], u)) {
                    setWork(u, &ph->work[k]);
                    if (ph->work[k].who != ALL) {
                        break;
                    }
                }
            }
        }
    }
    /* Cortez: his bone rain charged (only his second form has it: work 5 the stance, 1 to 3) */
    if (sBoss == 8 && phase == 2) {
        BattleUnit* u = coreUnit(0);
        if (u != NULL && (int)u->work[5] >= 1 && (int)u->work[5] <= 3) {
            u->work[10] = (EvtWord)1;
        }
    }
    n = ph->minions + (sTier == PORT_BR2_EXPERT && ph->minion[0] != 0 ? 1 : 0);
    for (k = 0; ph->minion[0] != 0 && k < n; k++) {
        minion(ph->minion[0]);
    }
    if (ph->minion[1] != 0) {
        minion(ph->minion[1]);
    }
    if (wp != NULL) {
        wp->debug.flags |= (s32)(ph->hazards | (sTier == PORT_BR2_EXPERT ? HZ_CROWD : 0));
    }
}

/* each turn while a phase stands: the bosses whose remix keeps a word set (their own timers) */
static void standing(void) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (sPhase < 2 || wp == NULL) {
        return;
    }
    for (i = 0; i < sCores; i++) {
        BattleUnit* u = coreUnit(i);
        if (u == NULL) {
            continue;
        }
        switch ((int)u->currentKind) {
            case UNIT_SMORG: /* regrowth in one turn (its timer is 2; never 0: it would never regrow) */
            case UNIT_MAGNUS:
            case UNIT_MAGNUS2_0: /* the fists back in one turn once both are down */
                if ((int)u->work[1] > 1) {
                    u->work[1] = (EvtWord)1;
                }
                break;
            default: break;
        }
    }
    if (sBoss == 8 && sPhase >= 3) {
        /* Cortez's blades: each broken one back at the next turn (its own countdown, work 1) */
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            BattleUnit* u = wp->units[i];
            if (u != NULL && u->alliance == 1 && u->currentKind >= UNIT_CORTEZ_SWORD &&
                u->currentKind <= UNIT_CORTEZ_SABER && (int)u->work[1] > 1) {
                u->work[1] = (EvtWord)1;
            }
        }
    }
}

/* the enemies' phase over: what began is applied, and the standing changes kept */
static void seqChanged(BattleWork* wp, BattleSequence seq) {
    int p;
    if (!sOn || wp == NULL || seq != SEQ_PHASE || (u32)BattleGetSeq(wp, SEQ_PHASE) != (u32)BATTLE_PHASE_AFTER_ENEMY ||
        sLastTurn == wp->turnCount) {
        return;
    }
    sLastTurn = wp->turnCount;
    for (p = 2; p <= 3; p++) {
        if (sPending & (1 << (p - 2))) {
            sPending &= ~(1 << (p - 2));
            applyPhase(p);
        }
    }
    standing();
}

static void setSeqPost(BattleWork* wp, BattleSequence seq, u32 value) {
    (void)value;
    seqChanged(wp, seq);
}

static void incSeqPost(BattleWork* wp, BattleSequence seq) {
    seqChanged(wp, seq);
}

void portBossRush2Init(void) {
    static int sDone;
    int i;
    if (sDone) {
        return;
    }
    sDone = 1;
    for (i = 0; i < REMIXES; i++) {
        if (kPitBoss[i].map != NULL) {
            portPit1000AddBossMap(kPitBoss[i].map, kPitBoss[i].files, kPitBoss[i].text); /* (the Pit of 1000's) */
        }
        {
            char key[48];
            remixKey(i, key, sizeof(key));
            portTattlesPlusAddEntry(key, kRemix[i].name, kRemix[i].tattle, "boss_rush2");
        }
    }
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
    portModHostAddHook(1, kSlot_BtlUnit_Entry, (void*)entryPost);
    portModHostAddHook(1, kSlot_BattleCalculateDamage, (void*)damagePost);
    portModHostAddHook(0, kSlot_BattleCheckDamage, (void*)checkDamagePre);
    portModHostAddHook(1, kSlot_BattleSetSeq, (void*)setSeqPost);
    portModHostAddHook(1, kSlot_BattleIncSeq, (void*)incSeqPost);
}
