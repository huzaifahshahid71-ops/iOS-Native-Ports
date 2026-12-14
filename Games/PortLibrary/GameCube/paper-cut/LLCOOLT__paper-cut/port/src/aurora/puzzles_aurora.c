/* Battle puzzles (port/include/port/battlex.h): hand-made battles with a
 * fixed set-up (Mario's level, HP, FP, partner, badges and items) and a goal,
 * like chess puzzles. Each is one of the game's own battles, on a map this
 * file adds to the mods' new maps (port/mods/mods.cpp) the way the boss rush
 * does (modes_aurora.c): named for the battle's area, with one of its maps'
 * files, so the map change loads the area's REL and battle table. Mario's
 * pouch is put back and he returns where he started when the puzzle ends, won
 * or lost (a lost puzzle isn't a Game Over). Online they start from the Start
 * menu's form only (lockstep: every game of a session in the same frame, the
 * daily one by the host's day).
 *
 * Tracks (0.6.0): the 0.5 set is the Tutorial
 * (its numbers kept, so <user>/puzzles.txt still reads); the later tracks are
 * each built around a family of goals (PORT_PUZZLE_GOAL_*): everything down on
 * an exact budget, holding out, Star Power from the crowd, the order of
 * knock-outs, odd tools, waves. Each has a par (its proven solution's turns:
 * port/src/aurora/puzzle_solutions.c plays it through the menus), two hints
 * that nudge, and most a Master variant (tighter), unlocked at par. Stars: 1
 * solved, 2 at par, 3 the Master too.
 *
 * The daily puzzle comes from the later tracks by the UTC day, easier early in
 * the week and hardest at the weekend; results go to <user>/puzzles.txt and
 * gPortPuzzleResultHook. */
#include "port/hud.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/battlex.h"
#include "port/battle_maker.h"
#include "port/date_seed.h"
#include "port/enemy_variant.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/platform.h"
#include "port/playbill.h"
#include "port/pm64.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/settings.h"
#include "battle/battle.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_npc.h"
#include "evt/evt_pouch.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "system.h"

#include <SDL3/SDL_timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void portPuzzleSolutionsRegister(void); /* puzzle_solutions.c (tests) */
void portPuzzleSolutionsBegin(int puzzle, int master);
void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c (the made battle's own) */

/* The areas: the puzzle map, the map whose files it reads */
typedef struct PuzzleArea {
    const char* map;
    const char* files;
} PuzzleArea;

enum { A_TIK, A_HEI, A_GON, A_GOR, A_JIN, A_MRI, A_DOU, A_MUJ, A_EKI, A_RSH, A_BOM, A_MOO, A_AJI, A_GRA, A_PIK, A_LAS, A_COUNT };
static const PuzzleArea kAreas[A_COUNT] = {
    {"tik_q0", "tik_02"}, {"hei_q0", "hei_10"}, {"gon_q0", "gon_11"}, {"gor_q0", "gor_00"},
    {"jin_q0", "jin_04"}, {"mri_q0", "mri_20"}, {"dou_q0", "dou_01"}, {"muj_q0", "muj_12"},
    {"eki_q0", "eki_02"}, {"rsh_q0", "rsh_06_a"}, {"bom_q0", "bom_03"}, {"moo_q0", "moo_01"},
    {"aji_q0", "aji_00"}, {"gra_q0", "gra_01"}, {"pik_q0", "pik_03"}, {"las_q0", "las_26"},
};

/* Mario's tiers: level, HP, FP, boots, hammer, the partner's rank, Star Powers, SP */
typedef struct Tier {
    s16 level, hp, fp;
    s8 jump, hammer, rank;
    u16 starPowers;
    s16 sp;
} Tier;
static const Tier kTiers[] = {
    {1, 10, 5, 1, 1, 0, 0x00, 0},       /* 0: the prologue */
    {5, 20, 10, 1, 1, 0, 0x03, 200},    /* 1: chapter 1 */
    {10, 25, 15, 2, 1, 1, 0x07, 300},   /* 2: chapters 2-3 */
    {15, 30, 25, 2, 2, 1, 0x1F, 400},   /* 3: chapters 4-5 */
    {22, 40, 35, 2, 2, 2, 0x3F, 500},   /* 4: chapter 6-7 */
    {30, 60, 50, 3, 3, 2, 0xFF, 700},   /* 5: chapter 8 */
};

/* A Master variant: what it changes (0: the puzzle's own) */
typedef struct PuzzleMaster {
    s8 maxTurns;
    u8 flags;     /* added */
    s16 hp, fp;   /* Mario's */
    s16 sp;       /* -1: none */
    s16 goalArg;
    s8 superguards;
    s8 partnerHp; /* the partner's HP (0: full) */
} PuzzleMaster;

#define PZ_BADGES 6
#define PZ_ITEMS 6
typedef struct Puzzle {
    PortPuzzleInfo info;
    s8 area;
    s8 battle; /* the area battle table's entry */
    s8 tier;
    s8 partner; /* PartyId; 0 Mario alone */
    s16 badges[PZ_BADGES];
    s16 items[PZ_ITEMS];
    /* v2 (0: as the tier has it) */
    s8 wave2, wave3; /* more battles after the first, back to back: the entry + 1 (0: none) */
    s16 hp, fp;      /* Mario's HP and FP */
    s16 sp;          /* Star Power (hundredths of a bar; -1: none) */
    s8 partnerHp;    /* the partner's HP (0: full) */
    u8 starPowers;   /* the Star Powers known (0: the tier's) */
    PuzzleMaster master;
} Puzzle;

#define NI PORT_PUZZLE_NO_ITEMS
#define ND PORT_PUZZLE_NO_DAMAGE
#define NJ PORT_PUZZLE_NO_JUMP
#define NH PORT_PUZZLE_NO_HAMMER
#define NS PORT_PUZZLE_NO_SPECIAL
#define P(name, hint, foes, diff, turns, flags) {name, hint, foes, diff, turns, flags}
/* a v2 puzzle's goal: name, hints, foes, difficulty, track, goal kind and its argument, its object's name, turns,
   par, flags, Superguards asked, a Master variant */
#define V(name, hint, hint2, foes, diff, track, goal, arg, goalName, turns, par, flags, sg, master)                    \
    {name, hint, foes, diff, turns, flags, PORT_PUZZLE_TRACK_##track, PORT_PUZZLE_GOAL_##goal, arg, sg, par, 1,     \
     hint2, goalName, master}

/* unit kinds the goals name (battle_database_common.h's) */
#include "battle/battle_unit.h"

static const Puzzle kPuzzles[] = {
    /* 1: the basics */
    {P("First Steps", "Jump on it: a timed press lands the second hit.", "a Goomba", 1, 1, ND), A_TIK, 14, 0, 1},
    {P("Spike Sense", "Spikes on top: the hammer, then.", "a Spiky Goomba", 1, 1, NJ), A_TIK, 16, 0, 1},
    {P("Two at Once", "Mario takes one, Goombella the other. Mind the spikes.", "two Spiky Goombas", 1, 1, 0),
     A_TIK, 5, 0, 1},
    {P("Wings First", "A jump clips its wings; a timed press lands the second hit.", "a Paragoomba", 1, 1, NH), A_TIK,
     15, 0, 1},
    {P("Paper Thin", "Both of you, on the same one.", "a Spinia", 1, 1, 0), A_TIK, 6, 0, 1},
    {P("Shell Shock", "Turn the Koopa over first; then it's soft.", "a Koopa Troopa and a Goomba", 1, 2, 0), A_HEI, 6,
     1, 2, {ITEM_POWER_BOUNCE}},
    {P("Bristle Wall", "Piercing Blow goes through defence.", "two Bristles", 1, 2, NJ), A_HEI, 11, 1, 1,
     {ITEM_PIERCING_BLOW}},
    {P("Fuzzy Swarm", "Hit the whole row at once.", "four Fuzzies", 1, 2, 0), A_HEI, 22, 1, 1,
     {ITEM_QUAKE_HAMMER, ITEM_MULTIBOUNCE}},
    {P("Gold Rush", "Charge first; it can't run from a charged hammer.", "the Gold Fuzzy", 1, 3, 0), A_HEI, 19, 1, 2,
     {ITEM_POWER_SMASH, ITEM_CHARGE}, {ITEM_MUSHROOM}},
    {P("Bone Dry", "One item does it.", "four Dull Bones", 1, 1, 0), A_GON, 7, 1, 2, {0}, {ITEM_FIRE_FLOWER}},
    /* 2: chapters 1-2 */
    {P("Red Alert", "The red one leads: down it first, then sweep the rest.", "Red Bones and four Dull Bones", 2, 2,
       0), A_GON, 6, 1, 2, {ITEM_QUAKE_HAMMER, ITEM_POWER_JUMP}, {ITEM_FIRE_FLOWER}},
    {P("Flying Circus", "Bounce from one to the next.", "three Paratroopas", 2, 1, NH), A_GON, 18, 1, 1,
     {ITEM_MULTIBOUNCE, ITEM_POWER_JUMP}},
    {P("Dragon's Bark", "Charge, and save the Star Power for Sweet Treat.", "Hooktail", 2, 5, 0), A_GON, 20, 1, 2,
     {ITEM_POWER_SMASH, ITEM_POWER_JUMP, ITEM_CHARGE, ITEM_DEFEND_PLUS},
     {ITEM_FIRE_FLOWER, ITEM_THUNDER_RAGE, ITEM_SUPER_SHROOM, ITEM_SUPER_SHROOM}},
    {P("Crumpled", "He hits hard but can't take much: all in.", "Lord Crump", 2, 2, 0), A_GOR, 2, 1, 1,
     {ITEM_POWER_JUMP, ITEM_POWER_SMASH}, {ITEM_POWER_PUNCH}},
    {P("Kingdom of Ink", "Its arms first, or the head is out of reach.", "Blooper", 2, 3, 0), A_TIK, 3, 2, 2,
     {ITEM_POWER_SMASH, ITEM_MULTIBOUNCE, ITEM_POWER_PLUS}, {ITEM_THUNDER_RAGE}},
    {P("Spider Den", "They come down to bite: a bounce across all four.", "four Piders", 2, 2, 0), A_MRI, 8, 2, 5,
     {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS}},
    {P("Pale Garden", "Biting plants don't like the cold.", "four Pale Piranhas", 2, 2, NJ), A_MRI, 10, 2, 5,
     {ITEM_ICE_SMASH, ITEM_QUAKE_HAMMER}, {ITEM_ICE_STORM}},
    {P("Shield Wall", "The little ones shield the big one: clear them first.", "three Yuxes", 2, 3, 0), A_MRI, 14,
     2, 1, {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS}, {ITEM_THUNDER_RAGE}},
    {P("X-Factor", "Two X-Nauts: no time to waste.", "two X-Nauts", 2, 1, ND), A_MRI, 6, 2, 4,
     {ITEM_POWER_BOUNCE, ITEM_DAMAGE_DODGE}},
    {P("Grapple Tackle", "Its Mini-Yuxes heal it; strike when they're gone.", "Magnus von Grapple", 2, 5, 0), A_MRI,
     20, 2, 5, {ITEM_POWER_SMASH, ITEM_MULTIBOUNCE, ITEM_POWER_PLUS, ITEM_CHARGE},
     {ITEM_THUNDER_RAGE, ITEM_SUPER_SHROOM}},
    /* 3: chapters 3-4 */
    {P("Hard Hats", "They're hard on top; turn them over.", "four Buzzy Beetles", 3, 3, 0), A_JIN, 22, 2, 2,
     {ITEM_QUAKE_HAMMER, ITEM_POWER_BOUNCE}},
    {P("Spiked Hats", "No jumping on these.", "two Spike Tops", 3, 2, NJ), A_JIN, 23, 2, 2,
     {ITEM_PIERCING_BLOW, ITEM_QUAKE_HAMMER}},
    {P("Air Raid", "Clip both their wings, then they're grounded.", "a Paragoomba and a Paratroopa", 3, 1, NH), A_GON,
     13, 2, 1, {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS}},
    {P("Atomic Boo", "One big Boo is still a Boo: patience, and Star Power.", "the Atomic Boo", 3, 6, 0), A_JIN, 7, 3,
     5, {ITEM_POWER_SMASH, ITEM_POWER_JUMP, ITEM_POWER_PLUS, ITEM_CHARGE}, {ITEM_THUNDER_RAGE, ITEM_ULTRA_SHROOM}},
    {P("Mirror Match", "He copies you: hit before he's ready.", "Doopliss", 3, 6, 0), A_JIN, 5, 3, 6,
     {ITEM_POWER_SMASH, ITEM_POWER_BOUNCE, ITEM_POWER_PLUS}, {ITEM_FIRE_FLOWER, ITEM_ULTRA_SHROOM}},
    {P("Hot Foot", "Fight fire with ice.", "four Lava Bubbles", 3, 1, 0), A_DOU, 5, 3, 4, {ITEM_ICE_SMASH},
     {ITEM_ICE_STORM}},
    {P("Short Fuse", "Too slow and they go off; win before they do.", "four Bulky Bob-ombs", 3, 2, ND), A_DOU, 16, 3,
     4, {ITEM_QUAKE_HAMMER, ITEM_HAMMER_THROW}, {ITEM_THUNDER_RAGE}},
    {P("Blaster Duo", "Their shells are tough; their cannons tougher.", "two Bill Blasters", 3, 3, 0), A_DOU, 19, 3, 3,
     {ITEM_PIERCING_BLOW, ITEM_POWER_PLUS}},
    {P("Ember Glow", "Cold steel puts them out.", "three Embers", 3, 2, 0), A_DOU, 3, 3, 2,
     {ITEM_ICE_SMASH, ITEM_MULTIBOUNCE}},
    {P("Flying Hard Hats", "Knock them out of the air first.", "three Parabuzzies", 3, 2, 0), A_DOU, 12, 3, 2,
     {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS}},
    /* 4: chapters 5-6 */
    {P("Bone Collector", "His weapons first; his bones last.", "Cortez", 4, 7, 0), A_MUJ, 4, 3, 4,
     {ITEM_POWER_SMASH, ITEM_POWER_BOUNCE, ITEM_POWER_PLUS, ITEM_CHARGE, ITEM_DEFEND_PLUS},
     {ITEM_THUNDER_RAGE, ITEM_ULTRA_SHROOM, ITEM_MAPLE_SYRUP}},
    {P("Crump's Crew", "Scatter the X-Nauts, then the boss.", "Lord Crump and his X-Nauts", 4, 4, 0), A_MUJ, 5, 3, 3,
     {ITEM_QUAKE_HAMMER, ITEM_MULTIBOUNCE, ITEM_POWER_PLUS}, {ITEM_EARTH_QUAKE}},
    {P("Static Cling", "Touch them and you get a shock: Zap Tap's the other way round.", "three Dark Puffs", 4, 2, 0),
     A_EKI, 6, 4, 4, {ITEM_HAMMER_THROW, ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS}},
    {P("Mummy's Curse", "Poisonous on top: keep your feet off them.", "three Poison Pokeys", 4, 2, NJ), A_EKI, 9, 4, 3,
     {ITEM_FIRE_DRIVE, ITEM_POWER_PLUS}},
    {P("Spiky Fliers", "Spikes and wings: the partner gets them down.", "three Spiky Parabuzzies", 4, 3, 0), A_EKI,
     13, 4, 2, {ITEM_QUAKE_HAMMER, ITEM_HAMMER_THROW}},
    {P("Train Cloud", "The hands guard it; strike through them.", "Smorg", 4, 6, 0), A_RSH, 1, 4, 3,
     {ITEM_POWER_SMASH, ITEM_FIRE_DRIVE, ITEM_POWER_PLUS, ITEM_CHARGE},
     {ITEM_THUNDER_RAGE, ITEM_ULTRA_SHROOM, ITEM_JAMMIN_JELLY}},
    {P("Frozen Garden", "Biting plants like heat even less than cold.", "four Frost Piranhas", 4, 2, 0), A_BOM, 6, 4, 3,
     {ITEM_FIRE_DRIVE, ITEM_QUAKE_HAMMER}, {ITEM_FIRE_FLOWER}},
    {P("Big Guns", "The cannons fire Bombshell Bills; take the cannons out.", "two Bombshell Bill Blasters", 4, 3, 0),
     A_LAS, 25, 4, 3, {ITEM_PIERCING_BLOW, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {ITEM_THUNDER_RAGE}},
    /* 5: chapters 7-8 */
    {P("Moon Rocks", "Defence 5: only piercing hits get through.", "three Moon Clefts", 5, 3, 0), A_MOO, 14, 4, 3,
     {ITEM_PIERCING_BLOW, ITEM_HEAD_RATTLE}, {ITEM_THUNDER_RAGE}},
    {P("Z-Barrier", "Break the shield-makers first.", "two Z-Yuxes", 5, 3, 0), A_MOO, 6, 4, 5,
     {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS, ITEM_POWER_PLUS}},
    {P("Elite Squad", "Four of the best: a Star Power evens it.", "four Elite X-Nauts", 5, 2, 0), A_AJI, 12, 4, 3,
     {ITEM_QUAKE_HAMMER, ITEM_MULTIBOUNCE, ITEM_POWER_PLUS}, {ITEM_EARTH_QUAKE}},
    {P("Mad Scientists", "They buff each other; don't give them the time.", "four X-Naut PhDs", 5, 3, 0), A_AJI, 20, 4,
     6, {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {ITEM_THUNDER_RAGE}},
    {P("Grapple 2.0", "Its fists come back; its head doesn't.", "Magnus von Grapple 2.0", 5, 6, 0), A_AJI, 5, 4, 3,
     {ITEM_POWER_SMASH, ITEM_POWER_BOUNCE, ITEM_POWER_PLUS, ITEM_CHARGE, ITEM_DEFEND_PLUS},
     {ITEM_THUNDER_RAGE, ITEM_ULTRA_SHROOM, ITEM_JAMMIN_JELLY}},
    {P("Hyper Hype", "They charge up; hit them before they let go.", "three Hyper Goombas", 5, 1, ND), A_GRA, 4, 4, 4,
     {ITEM_POWER_BOUNCE, ITEM_POWER_PLUS, ITEM_POWER_PLUS}},
    {P("Hyper Spikes", "Charged and spiked.", "three Hyper Spiky Goombas", 5, 2, NJ), A_GRA, 6, 4, 2,
     {ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS, ITEM_POWER_PLUS}},
    {P("Haunted Hall", "Dark Boos vanish: hit them while you see them.", "four Dark Boos", 5, 2, 0), A_PIK, 9, 5, 1,
     {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS}, {ITEM_EARTH_QUAKE}},
    {P("Phantom Fire", "Fire can't hurt them: ice can.", "three Phantom Embers", 5, 2, 0), A_LAS, 55, 5, 4,
     {ITEM_ICE_SMASH, ITEM_MULTIBOUNCE}, {ITEM_ICE_STORM}},
    {P("Chain Gang", "Defence 5 and big teeth.", "three Chain Chomps", 5, 3, 0), A_LAS, 43, 5, 3,
     {ITEM_PIERCING_BLOW, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {ITEM_THUNDER_RAGE}},
    {P("Night Flight", "They drain what they bite: don't let them.", "four Swoopulas", 5, 2, ND), A_LAS, 20, 5, 5,
     {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS, ITEM_DAMAGE_DODGE}, {ITEM_EARTH_QUAKE}},
    {P("Gloom and Doom", "Its breath is the danger: guard it, then strike.", "Gloomtail", 5, 8, 0), A_LAS, 14, 5, 4,
     {ITEM_POWER_SMASH, ITEM_POWER_BOUNCE, ITEM_POWER_PLUS, ITEM_POWER_PLUS, ITEM_DEFEND_PLUS, ITEM_FEELING_FINE},
     {ITEM_ULTRA_SHROOM, ITEM_ULTRA_SHROOM, ITEM_JAMMIN_JELLY, ITEM_THUNDER_RAGE}},
    {P("Queen's Gambit", "Hold on through her first form; the real fight starts after.", "the Shadow Queen", 5, 12,
       0), A_LAS, 16, 5, 2,
     {ITEM_POWER_SMASH, ITEM_POWER_BOUNCE, ITEM_POWER_PLUS, ITEM_POWER_PLUS, ITEM_DEFEND_PLUS, ITEM_FEELING_FINE},
     {ITEM_ULTRA_SHROOM, ITEM_ULTRA_SHROOM, ITEM_JAMMIN_JELLY, ITEM_JAMMIN_JELLY, ITEM_LIFE_SHROOM}},
    /* --- Lethal: everything down this turn, on the FP given --- */
    {V("Clean Sweep", "Two moves that hit every Fuzzy: who pays for which?",
       "Five FP is exactly enough for both of them.", "four Fuzzies", 1, LETHAL, WIN, 0, NULL, 1, 1, NI, 0, 1),
     A_HEI, 22, 2, 2, {ITEM_MULTIBOUNCE}, {0}, .fp = 5, .master = {.hp = 1, .flags = ND}},
    {V("Wishbone", "The red one is the only one that matters, and the shell can't reach the rest.",
       "One swing for the floor, one shell for the leader.", "Red Bones and four Dull Bones", 2, LETHAL, WIN, 0,
       NULL, 1, 1, NI, 0, 1),
     A_GON, 6, 2, 2, {ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS}, {0}, .fp = 3, .master = {.hp = 1, .flags = ND}},
    {V("Hyper Drive", "They spend their first turn charging up: that is the only turn you can spare.",
       "Four FP, eight HP each: count what one move does to all three.", "three Hyper Goombas", 3, LETHAL,
       WIN, 0, NULL, 2, 2, NI, 0, 1),
     A_GRA, 4, 4, 0, {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {0}, .hp = 10, .fp = 4, .master = {.hp = 1, .flags = ND}},
    /* --- Hold the Line: survive, keep the partner up, Superguard --- */
    {V("Last Stand", "You can't beat it: you only need to be standing.", "Every guarded hit loses a point.",
       "Blooper", 2, HOLD, SURVIVE, 0, NULL, 3, 3, 0, 0, 1),
     A_TIK, 3, 1, 0, {0}, {0}, .hp = 3, .master = {.hp = 1, .superguards = 2}},
    {V("Perfect Parry", "One HP, and they hit for eight. A guard won't do.",
       "Press B just as the blow lands.", "three Hyper Goombas", 3, HOLD, SURVIVE, 0, NULL, 3, 3, 0, 2, 1),
     A_GRA, 4, 4, 0, {0}, {0}, .hp = 1, .master = {.maxTurns = 4, .superguards = 3}},
    {V("Bodyguard", "Goombella has one HP left: don't give them a turn to use it.",
       "Each X-Naut has four HP; each of you does two a stomp.", "two X-Nauts", 3, HOLD, PARTNER, 0, NULL, 1, 1, 0,
       0, 1),
     A_MRI, 6, 2, 1, {0}, {0}, .partnerHp = 1, .master = {.hp = 1, .flags = ND}},
    /* --- Crowd Pleaser: Star Power from the audience --- */
    {V("Showtime", "The crowd pays for a show, not for a quick win.", "Tactics has a way to play to them.",
       "a Goomba", 2, CROWD, SP, 50, NULL, 4, 4, 0, 0, 1),
     A_TIK, 14, 1, 0, {0}, {0}, .sp = -1, .master = {.hp = 1, .flags = ND}},
    /* --- Hit List: the order of knock-outs, the finisher --- */
    {V("Head of the Table", "The red one rebuilds the others: they have to be gone before he is.",
       "One bounce across the whole table first, then the red one.", "Red Bones and four Dull Bones", 3,
       HITLIST, LAST, UNIT_RED_BONES, "Red Bones", 2, 2, NI, 0, 1),
     A_GON, 6, 2, 1, {ITEM_POWER_PLUS, ITEM_MULTIBOUNCE}, {0}, .fp = 2, .master = {.flags = ND}},
    {V("Finishing Touch", "Save the bolt for the last one standing.", "The Goomba goes down to anything; the Koopa doesn't.",
       "a Koopa Troopa and a Goomba", 2, HITLIST, FINISHER, PORT_PUZZLE_ACT_ITEM, NULL, 2, 2, 0, 0, 1),
     A_HEI, 6, 1, 1, {0}, {ITEM_THUNDER_BOLT}, .master = {.flags = ND}},
    /* --- Odd Tools: status only, items only, no action commands --- */
    {V("Pocket Change", "No jump, no hammer, no partner: what's in the bag?", "The red one puts the others back together: leave nothing standing to do it.",
       "Red Bones and four Dull Bones", 2, ODD, ITEMS, 0, NULL, 2, 2, NJ | NH | NS, 0, 1),
     A_GON, 6, 1, 0, {0}, {ITEM_MUSHROOM, ITEM_THUNDER_BOLT, ITEM_FIRE_FLOWER, ITEM_POWER_PUNCH, ITEM_THUNDER_RAGE}, .master = {.flags = ND}},
    {V("Hands Off", "No timed presses: every attack lands once, for its plain damage.",
       "Two of you, two turns, two X-Nauts of four HP.", "two X-Nauts", 3, ODD, NO_AC, 0, NULL, 2, 2, NI, 0, 1),
     A_MRI, 6, 2, 1, {0}, {0}, .master = {.hp = 7}},
    /* --- Gauntlet: waves, HP and FP carried over --- */
    {V("Bone Yard", "Two fights, six FP, two turns.", "The same swing clears the small ones in both.",
       "Dull Bones, then Red Bones and Dull Bones", 3, GAUNTLET, WIN, 0, NULL, 2, 2, NI, 0, 1),
     A_GON, 7, 2, 2, {ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS}, {0}, .wave2 = 6 + 1, .fp = 6, .master = {.flags = ND}},
    /* --- (0.6.0, the second set: 64 on) --- */
    /* Lethal */
    {V("Overdrive", "They spend their first turn charging: there is no second one.",
       "Mario's bounce leaves each at half. What hits all three from the partner's side?", "three Hyper Goombas", 4,
       LETHAL, WIN, 0, NULL, 1, 1, NI, 0, 1),
     A_GRA, 4, 4, 2, {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {0}, .fp = 5, .master = {.hp = 1, .flags = ND}},
    {V("Last Call", "Spikes on every head: nothing from above.", "The ground shakes for all three; the shell rolls under all three.",
       "three Hyper Spiky Goombas", 5, LETHAL, WIN, 0, NULL, 1, 1, NI | NJ, 0, 1),
     A_GRA, 6, 4, 2, {ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {0}, .fp = 6, .master = {.hp = 1, .flags = ND}},
    {V("Weed Whacker", "Four plants, one turn, and a hammer that shakes the ground.",
       "The quake leaves them at one HP: the shell does the rest.", "four Pale Piranhas", 4, LETHAL, WIN, 0, NULL, 1, 1,
       NI | NJ, 0, 1),
     A_MRI, 10, 2, 2, {ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS}, {0}, .fp = 6, .master = {.hp = 1, .flags = ND}},
    /* Hold the Line */
    {V("Stand Firm", "You don't have to win: just be standing in two turns.", "A press of A as the blow lands takes a point off.",
       "a Goomba", 1, HOLD, SURVIVE, 0, NULL, 2, 2, 0, 0, 1),
     A_TIK, 14, 0, 0, {0}, {0}, .hp = 3, .master = {.hp = 1, .superguards = 1}},
    {V("Unbroken", "One HP for four turns of eight-damage hits.", "Every hit has to be met with B, right as it lands.",
       "three Hyper Goombas", 4, HOLD, SURVIVE, 0, NULL, 4, 4, 0, 3, 1),
     A_GRA, 4, 4, 0, {0}, {0}, .hp = 1, .master = {.maxTurns = 5, .superguards = 4}},
    {V("Fortress", "Spiked and charged, and you on one HP.", "Superguards hit back: a point each, and they add up.",
       "three Hyper Spiky Goombas", 5, HOLD, SURVIVE, 0, NULL, 4, 4, 0, 4, 1),
     A_GRA, 6, 4, 0, {0}, {0}, .hp = 1, .master = {.maxTurns = 5, .superguards = 5}},
    /* Crowd Pleaser */
    {V("Warm-Up Act", "Before the Goomba goes down, give them something to watch.", "Appeal is under Tactics.",
       "a Goomba", 1, CROWD, SP, 10, NULL, 3, 3, 0, 0, 1),
     A_TIK, 14, 1, 0, {0}, {0}, .sp = -1, .master = {.flags = ND}},
    {V("Encore", "Two of you can play to the crowd, and timed hits please it too.",
       "Appeal twice, then win with good timing.", "two X-Nauts", 3, CROWD, SP, 20, NULL, 3, 2, 0, 0, 1),
     A_MRI, 6, 2, 1, {0}, {0}, .sp = -1, .master = {.maxTurns = 2}},
    {V("Standing Ovation", "They charge for a turn: the crowd likes a show while they do.",
       "Their charged hit pays the crowd too, if you Superguard it.", "three Hyper Goombas", 4, CROWD, SP, 30, NULL,
       3, 2, 0, 0, 1),
     A_GRA, 4, 4, 2, {ITEM_MULTIBOUNCE, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {0}, .sp = -1, .master = {.maxTurns = 2}},
    {V("Curtain Call", "The bones fall fast; the crowd wants a longer show.", "Appeal first, then one sweep each turn.",
       "Red Bones and four Dull Bones", 5, CROWD, SP, 40, NULL, 3, 2, NI, 0, 1),
     A_GON, 6, 2, 2, {ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS}, {0}, .sp = -1, .master = {.maxTurns = 2}},
    {V("Matinee", "Four small Fuzzies make a long show if you let them.", "Appeal, both of you, then bounce across them.",
       "four Fuzzies", 4, CROWD, SP, 20, NULL, 3, 2, NI, 0, 1),
     A_HEI, 22, 2, 2, {ITEM_MULTIBOUNCE}, {0}, .sp = -1, .master = {.maxTurns = 2}},
    /* Hit List */
    {V("Partner's Credit", "The last blow is Goombella's to land.", "Mario can do something else this turn.", "a Goomba",
       1, HITLIST, FINISHER, PORT_PUZZLE_ACT_PARTNER, NULL, 1, 1, 0, 0, 1),
     A_TIK, 14, 1, 1, {0}, {0}, .master = {.hp = 1, .flags = ND}},
    {V("Shell First", "The Koopa goes down before the Goomba does.",
       "The ground-shaker takes the Goomba too: pick the move that hits only the Koopa, through its shell.",
       "a Koopa Troopa and a Goomba", 3, HITLIST, FIRST, UNIT_KOOPA_TROOPA, "the Koopa Troopa", 1, 1, NI, 0, 1),
     A_HEI, 6, 2, 1, {ITEM_QUAKE_HAMMER, ITEM_POWER_JUMP, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {0}, .fp = 3, .master = {.hp = 1, .flags = ND}},
    {V("Grand Finale", "The crowd wants the last ones down by a Star Power.", "Leave them all low first, then shake the stage.",
       "four Fuzzies", 5, HITLIST, FINISHER, PORT_PUZZLE_ACT_SPECIAL, NULL, 2, 2, NI, 0, 1),
     A_HEI, 22, 2, 1, {ITEM_MULTIBOUNCE}, {0}, .master = {.fp = 2}},
    {V("Hammer Time", "The last ones go down to the hammer.", "Leave them all low first, then shake the floor.",
       "four Fuzzies", 4, HITLIST, FINISHER, PORT_PUZZLE_ACT_HAMMER, NULL, 2, 2, NI, 0, 1),
     A_HEI, 22, 2, 1, {ITEM_MULTIBOUNCE, ITEM_QUAKE_HAMMER}, {0}, .master = {.fp = 5}},
    /* Odd Tools: no direct hits (Superguards hit back), items only, no action commands */
    {V("Return to Sender", "You may not hit it: let it come to you.", "A Superguard hits back for one.", "a Goomba", 1,
       ODD, STATUS, 0, NULL, 2, 2, NI, 0, 1),
     A_TIK, 14, 0, 0, {0}, {0}, .master = {.hp = 1}},
    {V("Thin Skin", "No hitting, and one HP.", "Every blow it throws must come back to it.", "a Spinia", 3, ODD,
       STATUS, 0, NULL, 3, 3, NI, 0, 1),
     A_TIK, 6, 0, 0, {0}, {0}, .hp = 1, .master = {.flags = ND}},
    {V("Live Wire", "Two spiked Goombas, one HP, and you may not touch them.",
       "Each Superguard is a point back: they have two each.", "two Spiky Goombas", 4, ODD, STATUS, 0, NULL, 4, 4,
       NI, 0, 1),
     A_TIK, 5, 0, 0, {0}, {0}, .hp = 1, .master = {.superguards = 4}},
    {V("Bag of Tricks", "They hit for eight once they've charged: one turn, and only the bag.",
       "Five to all from one, three to all from the other: two hands, two items.", "three Hyper Goombas", 5, ODD,
       ITEMS, 0, NULL, 1, 1, NJ | NH | NS, 0, 1),
     A_GRA, 4, 4, 1, {0}, {ITEM_MUSHROOM, ITEM_THUNDER_BOLT, ITEM_THUNDER_RAGE, ITEM_FIRE_FLOWER, ITEM_POW_BLOCK}, .master = {.hp = 1, .flags = ND}},
    {V("Silent Running", "No timed presses: every stomp lands once, for its plain damage.",
       "Four of them, two of you, two turns: one each, each time.", "four Dull Bones", 4, ODD, NO_AC, 0, NULL, 2, 2,
       NI, 0, 1),
     A_GON, 7, 2, 1, {0}, {0}, .master = {.hp = 5}},
    /* Gauntlet */
    {V("Double Feature", "Two fights, two turns: one blow each.", "The second one has spikes.",
       "a Goomba, then a Spiky Goomba", 1, GAUNTLET, WIN, 0, NULL, 2, 2, NI, 0, 1),
     A_TIK, 14, 0, 0, {0}, {0}, .wave2 = 16 + 1, .master = {.hp = 1, .flags = ND}},
    {V("Air and Ground", "Wings first, then spikes.", "The shell only reaches the front one.",
       "a Paragoomba, then two Spiky Goombas", 2, GAUNTLET, WIN, 0, NULL, 2, 2, NI, 0, 1),
     A_TIK, 15, 1, 2, {0}, {0}, .wave2 = 5 + 1, .master = {.hp = 1, .flags = ND}},
    {V("Graveyard Shift", "Three fights, nine FP, three turns.", "Each fight is one swing, and one shell for the leader.",
       "Dull Bones, Red Bones and Dull Bones, Dull Bones again", 4, GAUNTLET, WIN, 0, NULL, 3, 3, NI, 0, 1),
     A_GON, 7, 2, 2, {ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS}, {0}, .wave2 = 6 + 1, .wave3 = 7 + 1, .fp = 9, .master = {.flags = ND}},
    {V("Marathon", "Three fights, three turns, and the FP has to last all of them.",
       "The quake for the spikes, a bounce for the plain ones, the shell every time.",
       "three Hyper Spiky Goombas, then three Hyper Goombas twice", 5, GAUNTLET, WIN, 0, NULL, 3, 3, NI, 0, 1),
     A_GRA, 6, 4, 2, {ITEM_MULTIBOUNCE, ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {0}, .wave2 = 4 + 1,
     .wave3 = 4 + 1, .fp = 16, .master = {.hp = 1, .flags = ND}},
    {V("Night Shift", "Spiked first, then plain: the shell rolls under both.", "The quake for the spikes, the bounce for the rest.",
       "three Hyper Spiky Goombas, then three Hyper Goombas", 4, GAUNTLET, WIN, 0, NULL, 2, 2, NI, 0, 1),
     A_GRA, 6, 4, 2, {ITEM_MULTIBOUNCE, ITEM_QUAKE_HAMMER, ITEM_POWER_PLUS, ITEM_POWER_PLUS}, {0}, .wave2 = 4 + 1,
     .fp = 11, .master = {.hp = 1, .flags = ND}},
};
#define PUZZLE_COUNT ((int)(sizeof(kPuzzles) / sizeof(kPuzzles[0])))
#define PZ_MAX 128
_Static_assert(PUZZLE_COUNT <= PZ_MAX, "sBest holds a best for each puzzle");

/* The battle maker's battle (port/include/port/battle_maker.h): played as one more puzzle, in the last slot,
   never kept in puzzles.txt, the Playbill or the results hook */
#define PZ_MADE (PZ_MAX - 1)
_Static_assert(PUZZLE_COUNT < PZ_MADE, "the made battle's slot is past the puzzles'");
static Puzzle sMade;
static int sMadeOn;
static char sMadeName[PORT_MADE_NAME], sMadeFoes[200];

static const Puzzle* puz(int i) {
    return i == PZ_MADE ? &sMade : &kPuzzles[i];
}

void (*gPortPuzzleResultHook)(int puzzle, int daily, unsigned day, int solved, int turns);

static PortPuzzleInfo sInfo[PZ_MAX], sMasterInfo[PZ_MAX]; /* the info with par and waves filled; the Masters' */
static int sInfoMade;

static void makeInfo(void) {
    int i;
    if (sInfoMade) {
        return;
    }
    sInfoMade = 1;
    for (i = 0; i < PUZZLE_COUNT; i++) {
        const Puzzle* z = &kPuzzles[i];
        PortPuzzleInfo* p = &sInfo[i];
        PortPuzzleInfo* m = &sMasterInfo[i];
        *p = z->info;
        p->waves = 1 + (z->wave2 != 0) + (z->wave3 != 0);
        if (p->par <= 0) {
            p->par = p->maxTurns; /* (the tutorial: its limit) */
        }
        *m = *p;
        if (p->hasMaster) {
            m->maxTurns = z->master.maxTurns > 0 ? z->master.maxTurns : p->maxTurns;
            m->flags |= z->master.flags;
            m->goalArg = z->master.goalArg != 0 ? z->master.goalArg : p->goalArg;
            m->superguards = z->master.superguards != 0 ? z->master.superguards : p->superguards;
            m->par = m->maxTurns < p->par ? m->maxTurns : p->par;
            m->difficulty = p->difficulty < 5 ? p->difficulty + 1 : 5;
            m->hasMaster = 0;
        }
    }
}

static int sActive = -1, sDaily, sStarted, sTurn, sMaster;
static char sReturnMap[16];
static Vec sReturnPos;      /* where Mario stood as it started, */
static int sReturnPosAsked; /*   put back once he's free in sReturnMap again */
static int sGiveUp;         /* "Give up" asked: done in the field, or as the battle ends */
static int sInFight;        /* the puzzle's battle chosen and not ended yet */

/* the goal's records, over the whole puzzle (every wave) */
static int sWave, sWaveWon, sTurnBase; /* the wave fought (0 the first), its battle won, the turns before it */
static int sSpGained, sSpLast;          /* Star Power earned (increases only), the pouch's last seen */
static int sPartnerDown, sDirectHits, sSuperguards, sAcLanded, sSurvived;
static int sFirstKind, sLastKind, sLastKoAct, sCurAct, sKos;
static int sSoleKind; /* the one foe left standing (the last to fall, whether its knock-out is reported or not) */
static BattleActRecord sActSeen; /* the act record's counters last seen (each battle's own) */

static void finish(int solved, int turns);
static PouchData sSavedPouch;
static int sPouchSaved;
static int sSavedParty = -1; /* the partner out in the field before the puzzle (its battle leaves its own out) */
static unsigned sResultCount;
static int sResultPuzzle, sResultSolved, sResultTurns, sResultMaster;
static int sBest[PZ_MAX];       /* fewest turns solved in (0: never) */
static int sMasterBest[PZ_MAX]; /* the same for the Master variant */
static int sBestRead;
static int sStartAsk = -1, sStartDaily, sStartMaster, sStopAsk; /* __atomic: the page's thread */

int portPuzzleCount(void) {
    return PUZZLE_COUNT;
}

const PortPuzzleInfo* portPuzzleInfo(int i) {
    makeInfo();
    if (i == PZ_MADE) {
        return sMadeOn ? &sInfo[PZ_MADE] : NULL;
    }
    return i >= 0 && i < PUZZLE_COUNT ? &sInfo[i] : NULL;
}

const PortPuzzleInfo* portPuzzleMasterInfo(int i) {
    makeInfo();
    return i >= 0 && i < PUZZLE_COUNT && sInfo[i].hasMaster ? &sMasterInfo[i] : NULL;
}

/* the one being played's goal (the Master's when it's that) */
static const PortPuzzleInfo* activeInfo(void) {
    return sActive < 0 ? NULL : sMaster ? portPuzzleMasterInfo(sActive) : portPuzzleInfo(sActive);
}

static const char* const kTrackNames[PORT_PUZZLE_TRACK_COUNT] = {
    "Tutorial", "Lethal", "Hold the Line", "Crowd Pleaser", "Hit List", "Odd Tools", "Gauntlet",
};

const char* portPuzzleTrackName(int track) {
    return track >= 0 && track < PORT_PUZZLE_TRACK_COUNT ? kTrackNames[track] : "";
}

int portPuzzleTrackList(int track, int* out, int max) {
    int i, n = 0;
    for (i = 0; i < PUZZLE_COUNT; i++) {
        if (kPuzzles[i].info.track == track && n < max) {
            out[n++] = i;
        }
    }
    return n;
}

/* the lockstep clock's day (date_seed.h): the page's, the battle's and a replay's agree */
unsigned portPuzzleDay(void) {
    return portDateDay();
}

/* Today's: from the later tracks (never a tutorial lesson), by the UTC weekday's difficulty: Monday and Tuesday
   the gentle ones, the middle of the week 3, Friday 4, the weekend the hardest */
int portPuzzleDaily(void) {
    static const unsigned char kLow[7] = {1, 2, 3, 3, 4, 5, 4}, kHigh[7] = {2, 2, 3, 3, 4, 5, 5}; /* Monday first */
    const unsigned day = portPuzzleDay();
    const int weekday = (int)((day + 3u) % 7u); /* (1970-01-01, day 0, was a Thursday) */
    int pool[PZ_MAX], n = 0, i;
    unsigned x = day * 2654435761u;
    makeInfo();
    for (i = 0; i < PUZZLE_COUNT; i++) {
        if (sInfo[i].track != PORT_PUZZLE_TRACK_TUTORIAL && sInfo[i].difficulty >= kLow[weekday] &&
            sInfo[i].difficulty <= kHigh[weekday]) {
            pool[n++] = i;
        }
    }
    if (n == 0) {
        for (i = 0; i < PUZZLE_COUNT; i++) {
            if (sInfo[i].track != PORT_PUZZLE_TRACK_TUTORIAL) {
                pool[n++] = i;
            }
        }
    }
    x ^= x >> 15;
    return n > 0 ? pool[x % (unsigned)n] : 0;
}

/* --- results: <user>/puzzles.txt, "<number> <fewest turns> [<the Master's fewest>]" a line --- */

static void resultsPath(char* out, size_t size) {
    snprintf(out, size, "%s/puzzles.txt", portSettingsUserPath());
}

static void readBest(void) {
    char path[1024];
    FILE* f;
    if (sBestRead) {
        return;
    }
    sBestRead = 1;
    resultsPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) != NULL) {
        int n, t, m;
        char line[64];
        while (fgets(line, sizeof(line), f) != NULL) {
            const int got = sscanf(line, "%d %d %d", &n, &t, &m);
            if (got >= 2 && n >= 1 && n <= PUZZLE_COUNT) {
                sBest[n - 1] = t > 0 ? t : 0;
                sMasterBest[n - 1] = got == 3 && m > 0 ? m : 0;
            }
        }
        fclose(f);
    }
}

static void writeBest(void) {
    char path[1024];
    FILE* f;
    int i;
    resultsPath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) != NULL) {
        fprintf(f, "# Paper Cut battle puzzles solved: number, fewest turns, the Master variant's fewest\n");
        for (i = 0; i < PUZZLE_COUNT; i++) {
            if (sMasterBest[i] > 0) {
                fprintf(f, "%d %d %d\n", i + 1, sBest[i], sMasterBest[i]);
            } else if (sBest[i] > 0) {
                fprintf(f, "%d %d\n", i + 1, sBest[i]);
            }
        }
        portFileWriteClose(f, path);
    }
}

int portPuzzleSolved(int i, int* bestTurns) {
    readBest();
    if (i < 0 || i >= PUZZLE_COUNT) {
        return 0;
    }
    if (bestTurns != NULL) {
        *bestTurns = sBest[i];
    }
    return sBest[i] > 0;
}

int portPuzzleMasterSolved(int i, int* bestTurns) {
    readBest();
    if (i < 0 || i >= PUZZLE_COUNT) {
        return 0;
    }
    if (bestTurns != NULL) {
        *bestTurns = sMasterBest[i];
    }
    return sMasterBest[i] > 0;
}

int portPuzzleStars(int i) {
    const PortPuzzleInfo* p = portPuzzleInfo(i);
    int best = 0;
    if (p == NULL || !portPuzzleSolved(i, &best)) {
        return 0;
    }
    if (best > p->par) {
        return 1;
    }
    return p->hasMaster && portPuzzleMasterSolved(i, NULL) ? 3 : 2;
}

int portPuzzleActive(int* daily, int* turn, int* maxTurns) {
    const PortPuzzleInfo* p = activeInfo();
    if (daily != NULL) {
        *daily = sDaily;
    }
    if (turn != NULL) {
        *turn = sTurnBase + sTurn;
    }
    if (maxTurns != NULL) {
        *maxTurns = p != NULL ? p->maxTurns : 0;
    }
    return sActive;
}

int portPuzzleActiveMaster(void) {
    return sActive >= 0 && sMaster;
}

unsigned portPuzzleLastResult(int* puzzle, int* solved, int* turns) {
    *puzzle = sResultPuzzle;
    *solved = sResultSolved;
    *turns = sResultTurns;
    return sResultCount;
}

int portPuzzleLastResultMaster(void) {
    return sResultMaster;
}

/* --- the goal as words --- */

static const char* const kActNames[PORT_PUZZLE_ACT_COUNT] = {"a jump", "the hammer", "an item", "a Star Power",
                                                             "the partner"};

int portPuzzleGoalText(const PortPuzzleInfo* p, const char* (*tr)(const char*), char* out, int size) {
    int n = 0;
#define PZ_ADD(...) (n += snprintf(out + n, (size_t)(size - n > 0 ? size - n : 0), __VA_ARGS__))
    if (p == NULL || size <= 0) {
        return 0;
    }
    out[0] = '\0';
    if (p->goal == PORT_PUZZLE_GOAL_SURVIVE) {
        PZ_ADD(p->maxTurns == 1 ? tr("Hold out for 1 turn") : tr("Hold out for %d turns"), p->maxTurns);
    } else if (p->waves > 1) {
        PZ_ADD(tr("Win %d waves in %d turns"), p->waves, p->maxTurns);
    } else {
        PZ_ADD(p->maxTurns == 1 ? tr("Win in 1 turn") : tr("Win in %d turns"), p->maxTurns);
    }
    switch (p->goal) {
        case PORT_PUZZLE_GOAL_SP:
            PZ_ADD(tr(", earning %d.%d bars of Star Power"), p->goalArg / 100, (p->goalArg % 100) / 10);
            break;
        case PORT_PUZZLE_GOAL_PARTNER:
            PZ_ADD("%s", tr(", the partner never down"));
            break;
        case PORT_PUZZLE_GOAL_STATUS:
            PZ_ADD("%s", tr(", with no direct hits"));
            break;
        case PORT_PUZZLE_GOAL_ITEMS:
            PZ_ADD("%s", tr(", with items only"));
            break;
        case PORT_PUZZLE_GOAL_NO_AC:
            PZ_ADD("%s", tr(", with no action commands"));
            break;
        case PORT_PUZZLE_GOAL_FINISHER:
            PZ_ADD(tr(", the last knock-out by %s"),
                tr(kActNames[p->goalArg >= 0 && p->goalArg < PORT_PUZZLE_ACT_COUNT ? p->goalArg : 0]));
            break;
        case PORT_PUZZLE_GOAL_FIRST:
            PZ_ADD(tr(", %s down first"), tr(p->goalName != NULL ? p->goalName : ""));
            break;
        case PORT_PUZZLE_GOAL_LAST:
            PZ_ADD(tr(", %s down last"), tr(p->goalName != NULL ? p->goalName : ""));
            break;
        default:
            break;
    }
    if (p->superguards == 1) {
        PZ_ADD("%s", tr(", with a Superguard"));
    } else if (p->superguards > 1) {
        PZ_ADD(tr(", with %d Superguards"), p->superguards);
    }
    if (p->flags & PORT_PUZZLE_NO_ITEMS) {
        PZ_ADD("%s", tr(", without items"));
    }
    if (p->flags & PORT_PUZZLE_NO_DAMAGE) {
        PZ_ADD("%s", tr(", without being hurt"));
    }
    if (p->flags & PORT_PUZZLE_NO_JUMP) {
        PZ_ADD("%s", tr(", without jumping"));
    }
    if (p->flags & PORT_PUZZLE_NO_HAMMER) {
        PZ_ADD("%s", tr(", without the hammer"));
    }
    if (p->flags & PORT_PUZZLE_NO_SPECIAL) {
        PZ_ADD("%s", tr(", without Star Powers"));
    }
    PZ_ADD(".");
#undef PZ_ADD
    return n;
}

static const char* const kPartnerNames[8] = {"", "Goombella", "Koops", "Bobbery", "Yoshi", "Flurrie", "Vivian",
                                              "Ms. Mowz"};

/* the set-up's numbers (the Master's when master) */
static void setupNumbers(const Puzzle* z, int master, int* hp, int* fp, int* sp) {
    const Tier* t = &kTiers[z->tier];
    *hp = z->hp > 0 ? z->hp : t->hp;
    *fp = z->fp > 0 ? z->fp : t->fp;
    *sp = z->sp > 0 ? z->sp : z->sp < 0 ? 0 : t->sp;
    if (master && z->info.hasMaster) {
        *hp = z->master.hp > 0 ? z->master.hp : *hp;
        *fp = z->master.fp > 0 ? z->master.fp : *fp;
        *sp = z->master.sp > 0 ? z->master.sp : z->master.sp < 0 ? 0 : *sp;
    }
}

int portPuzzleSetup(int i, int master, char* out, int size) {
    const Puzzle* z;
    int hp, fp, sp, n;
    if (i < 0 || i >= PUZZLE_COUNT || size <= 0) {
        return 0;
    }
    z = &kPuzzles[i];
    setupNumbers(z, master, &hp, &fp, &sp);
    n = snprintf(out, (size_t)size, "Lv %d  HP %d  FP %d  SP %d.%d", kTiers[z->tier].level, hp, fp, sp / 100,
                 (sp % 100) / 10);
    if (z->partner > 0 && z->partner < 8 && n < size) {
        n += snprintf(out + n, (size_t)(size - n), "  + %s", kPartnerNames[(int)z->partner]);
    }
    return n;
}

int portPuzzleProgress(const char* (*tr)(const char*), char* out, int size) {
    const PortPuzzleInfo* p = activeInfo();
    int n = 0;
    if (size <= 0) {
        return 0;
    }
    out[0] = '\0';
    if (p == NULL) {
        return 0;
    }
    if (p->waves > 1) {
        n += snprintf(out + n, (size_t)(size - n), tr("Wave %d of %d"), sWave + 1, p->waves);
    }
    if (p->goal == PORT_PUZZLE_GOAL_SP && n < size) {
        n += snprintf(out + n, (size_t)(size - n), tr("%sStar Power %d.%d of %d.%d"), n > 0 ? "  " : "",
                      sSpGained / 100, (sSpGained % 100) / 10, p->goalArg / 100, (p->goalArg % 100) / 10);
    }
    if (p->superguards > 0 && n < size) {
        n += snprintf(out + n, (size_t)(size - n), tr("%sSuperguards %d of %d"), n > 0 ? "  " : "", sSuperguards,
                      p->superguards);
    }
    return n;
}

/* --- the set-up --- */

static void restorePouch(void) {
    if (sPouchSaved) {
        *pouchGetPtr() = sSavedPouch;
        portStatusWinSnap(); /* (the file's pouch shown as it is, never counted down from the mode's and blinked) */
        sPouchSaved = 0;
        portPm64JoinHold(0);
    }
    if (sSavedParty >= 0) { /* (the file's partner out again: the puzzle's came back out of its battle) */
        if (marioGetParty() != sSavedParty) {
            marioPartyKill();
            if (sSavedParty > 0) {
                marioPartyEntry((PartyId)sSavedParty);
            }
        }
        sSavedParty = -1;
    }
}

static void giveSetup(const Puzzle* z, int master) {
    PouchData* p = pouchGetPtr();
    const Tier* t = &kTiers[z->tier];
    int i, hp, fp, sp, partnerHp;
    setupNumbers(z, master, &hp, &fp, &sp);
    sSavedPouch = *p;
    sPouchSaved = 1;
    sSavedParty = marioGetParty(); /* (the partner, 1-7, 0 none; marioGetPartyId is a party slot) */
    portPm64JoinHold(1); /* (the lent partner isn't a join: no PM64 partner by it, Watt's mark stays) */
    for (i = 1; i <= 7; i++) {
        p->partyData[i].attackLevel = p->partyData[i].HPLevel = p->partyData[i].techLevel = t->rank;
    }
    if (z->partner > 0) {
        partyJoin((PartyId)z->partner);
    }
    p->level = t->level;
    p->baseMaxHP = p->maximumHP = t->hp > hp ? t->hp : hp;
    p->currentHP = hp;
    p->baseMaxFP = p->maximumFP = t->fp > fp ? t->fp : fp;
    p->currentFP = fp;
    p->maximumBP = 99;
    portModeLendGear(t->jump, t->hammer); /* (with the key items the field recounts them from) */
    p->starPowersObtained = z->starPowers != 0 ? z->starPowers : t->starPowers;
    p->maximumSP = t->sp > sp ? t->sp : sp;
    p->currentSP = sp;
    if (p->maximumSP < 100 && p->starPowersObtained != 0) {
        p->maximumSP = 100;
    }
    memset(p->heldItems, 0, sizeof(p->heldItems));
    memset(p->badges, 0, sizeof(p->badges));
    memset(p->equippedBadges, 0, sizeof(p->equippedBadges));
    for (i = 0; i < PZ_BADGES && z->badges[i] != 0; i++) {
        p->badges[i] = p->equippedBadges[i] = z->badges[i];
    }
    for (i = 0; i < PZ_ITEMS && z->items[i] != 0; i++) {
        p->heldItems[i] = z->items[i];
    }
    pouchReviseMarioParam();
    pouchRevisePartyParam();
    p->currentHP = hp < p->maximumHP ? hp : p->maximumHP; /* (the revise keeps the current; again after it) */
    p->currentFP = fp < p->maximumFP ? fp : p->maximumFP;
    partnerHp = master && z->info.hasMaster && z->master.partnerHp > 0 ? z->master.partnerHp : z->partnerHp;
    for (i = 1; i <= 7; i++) {
        p->partyData[i].currentHP = partnerHp > 0 && partnerHp < p->partyData[i].maximumHP ? partnerHp
                                                                                           : p->partyData[i].maximumHP;
    }
}

/* --- the fight's script --- */

USER_FUNC(evt_puzzle_battle);
USER_FUNC(evt_puzzle_battle_end);

/* the current wave's battle entry */
static int waveBattle(const Puzzle* z) {
    return sWave == 0 ? z->battle : sWave == 1 ? z->wave2 - 1 : z->wave3 - 1;
}

/* in: the battle's result; out: the story fight that follows an interrupted one (portModeStoryPhase2), -1 none.
 * ("Queen's Gambit" once fought her first form alone: it ends interrupted, never won, so it could never be
 * solved.) */
USER_FUNC(evt_puzzle_phase2) {
    EvtWord* args = event->args;
    const s32 result = evtGetValue(event, args[0]);
    s32 next = -1;
    (void)isFirstCall;
    if (result == 5 && sActive >= 0 && sActive != PZ_MADE && !sGiveUp && !sSurvived && gp != NULL &&
        strcmp(gp->currentMapName, kAreas[puz(sActive)->area].map) == 0) {
        next = portModeStoryPhase2(kAreas[puz(sActive)->area].files, puz(sActive)->battle);
    }
    if (next >= 0) {
        printf("[puzzles] %d: the first form held off: the second fight, battle %d\n", sActive + 1, (int)next);
        fflush(stdout);
    }
    evtSetValue(event, args[1], next);
    return EVT_RETURN_DONE;
}

/* in: the battle's result; out: the next wave's battle entry (its HP and FP carried over), -1 none */
USER_FUNC(evt_puzzle_next_wave) {
    EvtWord* args = event->args;
    const s32 result = evtGetValue(event, args[0]);
    s32 next = -1;
    (void)isFirstCall;
    if (result == 1 && sActive >= 0 && !sGiveUp && sWaveWon && sWave + 1 < activeInfo()->waves) {
        sWave++;
        sWaveWon = 0;
        next = waveBattle(puz(sActive));
        printf("[puzzles] %d: wave %d, battle %d (%d turns so far)\n", sActive + 1, sWave + 1, (int)next, sTurnBase);
        fflush(stdout);
    }
    evtSetValue(event, args[1], next);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(puzzle_fight_evt)
    WAIT_FRAMES(20)
    CALL(evt_puzzle_battle, LW(0))
    IF_INT_EQUAL(LW(0), -1)
        RETURN
    END_IF
    CALL(evt_npc_entry, STRING("puzzle_foe"), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING("puzzle_foe"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING("puzzle_foe"), 0, -1000, 0)
    CALL(evt_npc_set_battle_info, STRING("puzzle_foe"), LW(0))
    CALL(evt_puzzle_battle, LW(0)) /* again, now the NPC has its battle info: its flags */
    CALL(evt_npc_battle_start, STRING("puzzle_foe"))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    /* the Shadow Queen's first form ends interrupted (result 5): her second fight follows, as in las_29 */
    CALL(evt_puzzle_phase2, LW(0), LW(7))
    IF_INT_NOT_EQUAL(LW(7), -1)
        CALL(evt_pouch_all_party_recovery) /* (the crystal stars' scene heals the party) */
        CALL(evt_npc_set_battle_info, STRING("puzzle_foe"), LW(7))
        CALL(evt_puzzle_battle, LW(0)) /* (its flags again) */
        CALL(evt_npc_battle_start, STRING("puzzle_foe"))
        CALL(evt_npc_wait_battle_end)
        CALL(evt_npc_get_battle_result, LW(0))
    END_IF
    /* the waves: each a stand-in of its own (the last one won is done with) */
    CALL(evt_puzzle_next_wave, LW(0), LW(7))
    IF_INT_NOT_EQUAL(LW(7), -1)
        CALL(evt_npc_entry, STRING("puzzle_foe2"), STRING("c_kuribo"))
        CALL(evt_npc_flag_onoff, 1, STRING("puzzle_foe2"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
        CALL(evt_npc_set_position, STRING("puzzle_foe2"), 0, -1000, 0)
        CALL(evt_npc_set_battle_info, STRING("puzzle_foe2"), LW(7))
        CALL(evt_puzzle_battle, LW(0))
        CALL(evt_npc_battle_start, STRING("puzzle_foe2"))
        CALL(evt_npc_wait_battle_end)
        CALL(evt_npc_get_battle_result, LW(0))
        CALL(evt_puzzle_next_wave, LW(0), LW(7))
        IF_INT_NOT_EQUAL(LW(7), -1)
            CALL(evt_npc_entry, STRING("puzzle_foe3"), STRING("c_kuribo"))
            CALL(evt_npc_flag_onoff, 1, STRING("puzzle_foe3"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
            CALL(evt_npc_set_position, STRING("puzzle_foe3"), 0, -1000, 0)
            CALL(evt_npc_set_battle_info, STRING("puzzle_foe3"), LW(7))
            CALL(evt_puzzle_battle, LW(0))
            CALL(evt_npc_battle_start, STRING("puzzle_foe3"))
            CALL(evt_npc_wait_battle_end)
            CALL(evt_npc_get_battle_result, LW(0))
        END_IF
    END_IF
    CALL(evt_puzzle_battle_end, LW(0))
    RETURN
EVT_END()

static EVT_BEGIN(puzzle_map_init)
    SPAWN_EVENT(puzzle_fight_evt)
    RETURN
EVT_END()

/* out: the battle entry (-1: no puzzle for this map); the second call sets
 * the stand-in's battle flags (every stand-in's: the waves' too) */
USER_FUNC(evt_puzzle_battle) {
    const Puzzle* z = sActive >= 0 ? puz(sActive) : NULL;
    const PortPuzzleInfo* p = activeInfo();
    static const char* const kFoes[3] = {"puzzle_foe", "puzzle_foe2", "puzzle_foe3"};
    NpcEntry* npc;
    int k;
    (void)isFirstCall;
    if (z != NULL && sGiveUp) {
        finish(0, sTurnBase + sTurn); /* (given up on the way here: no battle, back) */
        z = NULL;
    }
    if (z == NULL || strcmp(gp->currentMapName, kAreas[z->area].map) != 0) {
        evtSetValue(event, event->args[0], -1);
        return EVT_RETURN_DONE;
    }
    sInFight = 1;
    if (sActive == PZ_MADE && (npc = npcNameToPtr_NoAssert(kFoes[0])) != NULL) {
        /* (the second call, the stand-in made: the made battle's own foes on its stage, its versions armed) */
        struct NpcSetupBattleInfo* made = portMadeBattleSetup();
        if (made != NULL) {
            npcSetupBattleInfo(npc, made);
        }
        portMadeArmVariants();
    }
    for (k = 0; k < 3; k++) {
        if ((npc = npcNameToPtr_NoAssert(kFoes[k])) != NULL) {
            s32 f = NPC_BATTLE_LOSS_OK | NPC_BATTLE_NO_COINS | NPC_BATTLE_NO_ITEM | NPC_BATTLE_NO_HEARTS |
                    NPC_BATTLE_NO_FLOWERS | NPC_BATTLE_NO_BUMP_ATTACK;
            if (p->flags & PORT_PUZZLE_NO_JUMP) {
                f |= NPC_BATTLE_NO_JUMP;
            }
            if (p->flags & PORT_PUZZLE_NO_HAMMER) {
                f |= NPC_BATTLE_NO_HAMMER;
            }
            npc->battleInfo.battleFlags |= f;
        }
    }
    evtSetValue(event, event->args[0], waveBattle(z));
    return EVT_RETURN_DONE;
}

static int startAsk(int i, int daily, int master, const char** why);

/* the results screen's buttons (port/include/port/results.h): the same puzzle again, or the track's next */
static int sAfterPuzzle = -1, sAfterDaily, sAfterMaster;

static int nextInTrack(int i) {
    int list[PZ_MAX], n, k;
    if (i == PZ_MADE) {
        return -1;
    }
    n = portPuzzleTrackList(kPuzzles[i].info.track, list, PZ_MAX);
    for (k = 0; k + 1 < n; k++) {
        if (list[k] == i) {
            return list[k + 1];
        }
    }
    return -1;
}

static int resultsAct(unsigned action) {
    const char* why = "";
    if (sAfterPuzzle < 0) {
        return 0;
    }
    if (action == PORT_RESULTS_RETRY) {
        startAsk(sAfterPuzzle, sAfterDaily, sAfterMaster, &why);
        return 1;
    }
    if (action == PORT_RESULTS_NEXT && nextInTrack(sAfterPuzzle) >= 0) {
        startAsk(nextInTrack(sAfterPuzzle), 0, 0, &why);
        return 1;
    }
    return 0;
}

/* the shared results screen: solved or not, the turns against par, the stars, what opened */
static void showResults(int was, int master, int solved, int turns) {
    const PortPuzzleInfo* p = master ? portPuzzleMasterInfo(was) : portPuzzleInfo(was);
    static const char* const kStars[4] = {"...", "*..", "**.", "***"};
    char key[32];
    const int n = portPuzzleStars(was);
    if (p == NULL) {
        return;
    }
    if (sDaily) {
        snprintf(key, sizeof(key), "daily");
    } else {
        snprintf(key, sizeof(key), "puzzle.%d%s", was + 1, master ? "m" : "");
    }
    portResultsBegin(key, solved ? "Puzzle solved!" : "Not solved this time",
                     solved ? PORT_RESULTS_WON : sGiveUp ? PORT_RESULTS_LEFT : PORT_RESULTS_LOST, 0);
    portResultsSubtitle(p->name);
    if (master) {
        portResultsStat("Variant", "Master variant");
    }
    portResultsStatInt("Turns", turns, solved ? PORT_RESULTS_LOWER : PORT_RESULTS_PLAIN);
    portResultsStatInt("Par", p->par, PORT_RESULTS_PLAIN);
    if (n > 0) { /* (none yet, a loss: no row; its "..." read as text cut short, r62's this_week_mouse) */
        portResultsStat("Stars", kStars[n <= 3 ? n : 3]);
    }
    if (solved && !master && n == 2 && portPuzzleMasterInfo(was) != NULL && !portPuzzleMasterSolved(was, NULL)) {
        portResultsReward(-1, "Its Master variant is open.");
    }
    if (!solved) {
        portResultsStat("Hint", p->hint);
    }
    portResultsBattleStats(NULL);
    sAfterPuzzle = was;
    sAfterDaily = sDaily;
    sAfterMaster = master;
    portResultsActions(PORT_RESULTS_RETRY | (nextInTrack(was) >= 0 && !master ? PORT_RESULTS_NEXT : 0) |
                           PORT_RESULTS_MODES | PORT_RESULTS_LEAVE,
                       resultsAct);
    portResultsNextLabel("Next puzzle");
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

/* The Playbill (port/include/port/playbill.h): a finish pays a little; the goals (playbill_goals.inc: the first
   solved, ten at par, a Master, Today's); the rank from the stars (every puzzle's 3, the tutorial's 2, out of
   them all: 1 a star, then a fifth, two fifths, three, nine tenths); a track all solved, once each */
static void playbill(int was, int master, int solved) {
    static const char* const kTrackKeys[PORT_PUZZLE_TRACK_COUNT] = {
        "track_tutorial", "track_lethal", "track_hold", "track_crowd", "track_hitlist", "track_odd", "track_gauntlet",
    };
    int i, stars = 0, most = 0, atPar = 0, rank, list[PZ_MAX], n, all = 1;
    portModePlayed(PB_PUZZLES);
    if (!solved) {
        return;
    }
    portModeGoal(PB_PUZZLES, "first");
    if (master) {
        portModeGoal(PB_PUZZLES, "master");
    }
    if (sDaily) {
        portModeGoal(PB_PUZZLES, "daily");
    }
    for (i = 0; i < PUZZLE_COUNT; i++) {
        const int s = portPuzzleStars(i);
        stars += s;
        most += sInfo[i].hasMaster ? 3 : 2;
        atPar += s >= 2;
    }
    if (atPar >= 10) {
        portModeGoal(PB_PUZZLES, "par10");
    }
    rank = stars * 10 >= most * 9 ? 5 : stars * 5 >= most * 3 ? 4 : stars * 5 >= most * 2 ? 3 : stars * 5 >= most ? 2
                                                                                                      : stars > 0;
    portModeRank(PB_PUZZLES, rank);
    printf("[puzzles] playbill: %d of %d stars, %d at par\n", stars, most, atPar);
    n = portPuzzleTrackList(kPuzzles[was].info.track, list, PZ_MAX);
    for (i = 0; i < n; i++) {
        all &= portPuzzleSolved(list[i], NULL);
    }
    if (all && n > 0) {
        portModeReward(PB_PUZZLES, PB_REWARD_BONUS, 15, kTrackKeys[kPuzzles[was].info.track]);
    }
}

static void finish(int solved, int turns) {
    const int was = sActive;
    const int master = sMaster;
    sResultPuzzle = was;
    sResultSolved = solved;
    sResultTurns = turns;
    sResultMaster = master;
    sResultCount++;
    if (was == PZ_MADE) {
        /* the battle maker's: nothing kept but its result (no best, no hook, no Playbill: a code anyone makes) */
        printf("[battle maker] %s %s in %d turns%s: back to %s\n", sMadeName, solved ? "won" : "lost", turns,
               sGiveUp ? " (given up)" : "", sReturnMap[0] != '\0' ? sReturnMap : "gor_01");
        fflush(stdout);
        portMadeResult(solved, turns);
        portResultsBegin("made", solved ? "Battle won!" : "Not won this time",
                         solved ? PORT_RESULTS_WON : sGiveUp ? PORT_RESULTS_LEFT : PORT_RESULTS_LOST, 0);
        portResultsSubtitle(sMadeName);
        portResultsStatInt("Turns", turns, solved ? PORT_RESULTS_LOWER : PORT_RESULTS_PLAIN);
        portResultsStatInt("Turn limit", sInfo[PZ_MADE].maxTurns, PORT_RESULTS_PLAIN);
        portResultsBattleStats(NULL);
        sAfterPuzzle = PZ_MADE;
        sAfterDaily = 0;
        sAfterMaster = 0;
        portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, resultsAct);
        portResultsShow(PORT_RESULTS_IN_FIELD);
        goto back;
    }
    if (solved) {
        int* best = master ? sMasterBest : sBest;
        readBest();
        if (best[was] == 0 || turns < best[was]) {
            best[was] = turns;
            if (master && sBest[was] == 0) {
                sBest[was] = turns; /* (the Master solved: the puzzle too) */
            }
            writeBest();
        }
    }
    if (gPortPuzzleResultHook != NULL) {
        gPortPuzzleResultHook(was | (master ? PORT_PUZZLE_MASTER_BIT : 0), sDaily, portPuzzleDay(), solved, turns);
    }
    playbill(was, master, solved);
    printf("[puzzles] %d%s %s in %d turns%s (par %d): back to %s\n", was + 1, master ? " master" : "",
           solved ? "solved" : "failed", turns, sGiveUp ? " (given up)" : "",
           (master ? portPuzzleMasterInfo(was) : portPuzzleInfo(was))->par,
           sReturnMap[0] != '\0' ? sReturnMap : "gor_01");
    fflush(stdout);
    showResults(was, master, solved, turns);
back:
    restorePouch();
    sActive = -1;
    sMaster = 0;
    sStarted = 0;
    sGiveUp = 0;
    sInFight = 0;
    sReturnPosAsked = sReturnMap[0] != '\0';
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
}

/* back in the room it started in: Mario (and his partner) where he stood, once he's free (the menu's promise:
   "where he was") */
static void returnToSpot(void) {
    PartyEntry* party;
    int i;
    if (!sReturnPosAsked || sActive >= 0 || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle) {
        return;
    }
    if (strcmp(gp->currentMapName, sReturnMap) != 0) {
        if (!portModsIsHostMap(gp->currentMapName)) {
            sReturnPosAsked = 0; /* (somewhere else: a warp, a file loaded) */
        }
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
    printf("[puzzles] back at %.0f %.0f %.0f in %s\n", sReturnPos.x, sReturnPos.y, sReturnPos.z, sReturnMap);
    fflush(stdout);
}

int portPuzzleReturning(void) {
    return sReturnPosAsked;
}

/* in: the battle's result; the judging was done at the battle's end (battleOver) */
static int sJudged, sJudgedSolved, sJudgedTurns;

USER_FUNC(evt_puzzle_battle_end) {
    (void)isFirstCall;
    (void)event;
    sInFight = 0;
    if (sActive >= 0) {
        /* not judged: fled or interrupted; given up in the battle: not solved, whatever its end */
        finish(!sGiveUp && sJudged && sJudgedSolved, sJudged ? sJudgedTurns : sTurnBase + sTurn);
    }
    sJudged = 0;
    return EVT_RETURN_DONE;
}

/* --- the goal's records during the battle --- */

/* the act now under way, from the act record's counters (each counts as its act begins) */
static void pollActs(const BattleWork* wp) {
    const BattleActRecord* r = &wp->actRecord;
    const BattleActRecord* s = &sActSeen;
    if (r->marioJumpMoves != s->marioJumpMoves) {
        sCurAct = PORT_PUZZLE_ACT_JUMP;
    } else if (r->marioHammerMoves != s->marioHammerMoves) {
        sCurAct = PORT_PUZZLE_ACT_HAMMER;
    } else if (r->marioSpecialAttacks != s->marioSpecialAttacks || r->marioSpecialSupports != s->marioSpecialSupports) {
        sCurAct = PORT_PUZZLE_ACT_SPECIAL;
    } else if (r->marioAttackItems != s->marioAttackItems || r->marioSupportItems != s->marioSupportItems ||
               r->partnerAttackItems != s->partnerAttackItems || r->partnerSupportItems != s->partnerSupportItems) {
        sCurAct = PORT_PUZZLE_ACT_ITEM;
    } else if (r->partnerAttackMoves != s->partnerAttackMoves || r->partnerSupportMoves != s->partnerSupportMoves) {
        sCurAct = PORT_PUZZLE_ACT_PARTNER;
    }
    sActSeen = *r;
}

static void battleEvent(int ev, int a, int b, int c) {
    BattleWork* wp = _battleWorkPointer;
    if (sActive < 0 || !sStarted || wp == NULL) {
        return;
    }
    switch (ev) {
        case PORT_PUZZLE_EV_HIT:
            if (a == 0 && b == 1 && c > 0) {
                sDirectHits++;
            }
            break;
        case PORT_PUZZLE_EV_DEFEAT:
            pollActs(wp);
            if (sKos++ == 0) {
                sFirstKind = a;
            }
            sLastKind = a;
            sLastKoAct = sCurAct;
            printf("[puzzles] knock-out %d: kind %d, by act %d\n", sKos, a, sCurAct);
            fflush(stdout);
            break;
        case PORT_PUZZLE_EV_SUPERGUARD:
            sSuperguards++;
            break;
        default:
            break;
    }
}

/* BattleActionCommandResult, after (the result, then the arguments as they were): an action command landed by Mario's side */
static void acResultPost(s32* result, BattleWork* wp) {
    const BattleUnit* u;
    if (sActive < 0 || !sStarted || wp == NULL || *result == 0) {
        return;
    }
    u = wp->actionCommands.acUnit;
    if (u != NULL && u->alliance == 0 && !sAcLanded) {
        sAcLanded = 1;
        printf("[puzzles] an action command landed (unit kind %d)\n", (int)u->currentKind);
        fflush(stdout);
    }
}

/* each frame of the battle: Star Power earned, the partner down, a survival's end */
static void battleFrame(BattleWork* wp) {
    const PortPuzzleInfo* p = activeInfo();
    const int sp = pouchGetPtr()->currentSP;
    BattleUnit* party;
    sTurn = wp->actRecord.turnCount;
    if (!sStarted) {
        return;
    }
    if (sp > sSpLast) {
        sSpGained += sp - sSpLast;
    }
    sSpLast = sp;
    pollActs(wp);
    {
        /* (some foes' last fall isn't a reported knock-out, Red Bones' among them: the last one standing is) */
        int u, alive = 0, kind = -1;
        for (u = 0; u < BATTLE_UNIT_MAX; u++) {
            const BattleUnit* e = wp->units[u];
            if (e != NULL && e->alliance == 1 && e->currentHp > 0 && e->currentKind < UNIT_UNUSED_TREE) {
                alive++;
                kind = e->currentKind;
            }
        }
        if (alive == 1) {
            sSoleKind = kind;
        }
    }
    if ((party = BattleGetPartyPtr(wp)) != NULL && party->currentHp <= 0 && !sPartnerDown) {
        sPartnerDown = 1;
        printf("[puzzles] the partner is down\n");
        fflush(stdout);
    }
    if (p != NULL && p->goal == PORT_PUZZLE_GOAL_SURVIVE && !sSurvived && sTurnBase + sTurn > p->maxTurns &&
        BattleGetSeq(wp, SEQ_UNKNOWN) == 2 && BattleGetMarioPtr(wp) != NULL &&
        BattleGetMarioPtr(wp)->currentHp > 0) {
        /* held out: the battle ends here, as the mode leave ends one (the game's own abort) */
        sSurvived = 1;
        printf("[puzzles] %d: held out for %d turns\n", sActive + 1, p->maxTurns);
        fflush(stdout);
        wp->flags |= BATTLE_FLAG_INTERRUPTED;
        BattleSetSeq(wp, SEQ_UNKNOWN, 3);
        BattleSetSeq(wp, SEQ_END, 0x7000000);
    }
}

/* battle_seq_end.c, the result decided: judged from the battle's records */
static void battleOver(BattleWork* wp, int result) {
    const PortPuzzleInfo* p = activeInfo();
    const BattleActRecord* r = &wp->actRecord;
    int ok, won, turns;
    const char* why = "";
    if (sActive < 0 || !sStarted || p == NULL) {
        return;
    }
    battleFrame(wp);
    sTurn = r->turnCount;
    turns = sTurnBase + sTurn;
    won = result == 1 || (p->goal == PORT_PUZZLE_GOAL_SURVIVE && sSurvived);
    if (won && result == 1 && sWave + 1 < p->waves) {
        /* a wave won, more to come: judged at the last one */
        sWaveWon = 1;
        sTurnBase += sTurn;
        sTurn = 0;
        sJudged = 0;
        memset(&sActSeen, 0, sizeof(sActSeen));
        printf("[puzzles] %d: wave %d of %d won in %d turns\n", sActive + 1, sWave + 1, p->waves, r->turnCount);
        fflush(stdout);
        return;
    }
    ok = won;
    if (!won) {
        why = "not won";
    }
    if (ok && p->goal == PORT_PUZZLE_GOAL_SURVIVE) {
        turns = p->maxTurns < turns ? p->maxTurns : turns;
    }
    if (ok && turns > p->maxTurns) {
        ok = 0, why = "too many turns";
    }
    if (ok && (p->flags & PORT_PUZZLE_NO_ITEMS) &&
        r->marioAttackItems + r->marioSupportItems + r->partnerAttackItems + r->partnerSupportItems != 0) {
        ok = 0, why = "an item used";
    }
    if (ok && (p->flags & PORT_PUZZLE_NO_DAMAGE) && r->marioDamageTaken + r->partnerDamageTaken != 0) {
        ok = 0, why = "hurt";
    }
    if (ok && (p->flags & PORT_PUZZLE_NO_SPECIAL) && r->marioSpecialAttacks + r->marioSpecialSupports != 0) {
        ok = 0, why = "a Star Power used";
    }
    if (ok && sSuperguards < p->superguards) {
        ok = 0, why = "too few Superguards";
    }
    if (ok) {
        switch (p->goal) {
            case PORT_PUZZLE_GOAL_SP:
                ok = sSpGained >= p->goalArg, why = "too little Star Power";
                break;
            case PORT_PUZZLE_GOAL_PARTNER:
                ok = !sPartnerDown, why = "the partner went down";
                break;
            case PORT_PUZZLE_GOAL_STATUS:
                ok = sDirectHits == 0, why = "a direct hit";
                break;
            case PORT_PUZZLE_GOAL_ITEMS:
                ok = r->marioJumpMoves + r->marioHammerMoves + r->marioSpecialAttacks + r->marioSpecialSupports +
                             r->partnerAttackMoves + r->partnerSupportMoves ==
                         0,
                why = "not items only";
                break;
            case PORT_PUZZLE_GOAL_NO_AC:
                ok = !sAcLanded, why = "an action command landed";
                break;
            case PORT_PUZZLE_GOAL_FINISHER:
                ok = sKos > 0 && sLastKoAct == p->goalArg, why = "another finisher";
                break;
            case PORT_PUZZLE_GOAL_FIRST:
                ok = sKos > 0 && sFirstKind == p->goalArg, why = "another one down first";
                break;
            case PORT_PUZZLE_GOAL_LAST:
                ok = (sSoleKind >= 0 ? sSoleKind : sLastKind) == p->goalArg, why = "another one down last";
                break;
            default:
                break;
        }
    }
    sTurn = turns - sTurnBase;
    printf("[puzzles] %d judged: result %d, %d turns, SP +%d, Superguards %d, direct hits %d, partner %s, "
           "action commands %s, %d knock-outs (first kind %d, last kind %d by act %d): %s%s\n",
           sActive + 1, result, turns, sSpGained, sSuperguards, sDirectHits, sPartnerDown ? "down" : "up",
           sAcLanded ? "landed" : "none", sKos, sFirstKind, sLastKind, sLastKoAct, ok ? "solved" : "not solved: ",
           ok ? "" : why);
    fflush(stdout);
    sJudged = 1;
    sJudgedSolved = ok;
    sJudgedTurns = turns;
}

/* the battle's units, for writing puzzles (tests: $TTYD_PUZZLE_TEST) */
static void probeUnits(BattleWork* wp) {
    int i;
    char name[64];
    printf("[puzzles] units:");
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        if (u != NULL && u->alliance == 1) {
            const BattleUnitPart* part = u->parts;
            portBattlexEnemyName(u->currentKind, name, sizeof(name));
            printf(" [%d] %s kind %d hp %d atk-def %d", i, name, (int)u->currentKind, (int)u->currentHp,
                   part != NULL && part->defense != NULL ? (int)part->defense->defenses[0] : -1);
        }
    }
    printf("\n");
    fflush(stdout);
}

/* Btl_UnitSetup, before: the puzzle's partner (or none) in the battle */
static int unitSetupPre(BOOL* result, BattleWork** wp) {
    (void)result;
    if (sActive >= 0 && (*wp)->fbatInfo != NULL) {
        /* the field holds the partner's battle unit kind (as seq_battle sets it), not its PartyId: the
         * PartyId, read as a kind, indexed entryunit_party far out of range (a crash in BtlUnit_Entry) */
        const int partner = puz(sActive)->partner;
        (*wp)->fbatInfo->party = partner > 0 ? BattleTransPartyIdToUnitKind(partner) : (BattleUnitType)0;
        sStarted = 1;
        sJudged = 0;
        sSpLast = pouchGetPtr()->currentSP;
        memset(&sActSeen, 0, sizeof(sActSeen));
    }
    return 0;
}

static void startNow(int i, int daily, int master) {
    portPuzzleStop();
    snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
    sReturnPos = marioGetPtr()->position;
    sReturnPosAsked = 0;
    sGiveUp = 0;
    sInFight = 0;
    sActive = i;
    sMaster = master && puz(i)->info.hasMaster;
    sDaily = daily;
    sTurn = 0;
    sStarted = 0;
    sJudged = 0;
    sWave = sWaveWon = sTurnBase = 0;
    sSpGained = sPartnerDown = sDirectHits = sSuperguards = sAcLanded = sSurvived = 0;
    sFirstKind = sLastKind = sLastKoAct = sCurAct = sSoleKind = -1;
    sKos = 0;
    giveSetup(puz(i), sMaster);
    portRunStatsBegin(); /* (the results screen's battle numbers: this puzzle's) */
    sSpLast = pouchGetPtr()->currentSP;
    portPuzzleSolutionsBegin(i, sMaster);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, kAreas[puz(i)->area].map, NULL);
    printf("[puzzles] %d (%s)%s started\n", i + 1, puz(i)->info.name, sMaster ? " master" : "");
    fflush(stdout);
}

/* (the game's thread only: a start's clean slate; a give-up is portPuzzleGiveUp, which brings Mario back) */
void portPuzzleStop(void) {
    if (sActive >= 0) {
        restorePouch();
    }
    sActive = -1;
    sMaster = 0;
    sStarted = 0;
    sGiveUp = 0;
    sInFight = 0;
}

/* $TTYD_PUZZLE_TEST: "N", "mN" (its Master), "daily", or a list "3,5,m7" played one after another; with
 * $TTYD_PUZZLE_TEST_EXIT=1 the run ends once the last is over */
static void testFrame(int calm) {
    static int sCalm, sNext, sDone;
    static const char* sList;
    const char* item;
    char one[16];
    int len;
    if (sDone || (sList == NULL && (sList = getenv("TTYD_PUZZLE_TEST")) == NULL)) {
        return;
    }
    sCalm = calm && sActive < 0 && !sReturnPosAsked && __atomic_load_n(&sStartAsk, __ATOMIC_SEQ_CST) < 0 ? sCalm + 1
                                                                                                           : 0;
    if (sCalm < 120) {
        return;
    }
    sCalm = 0;
    item = sList;
    for (len = 0; len < sNext && item != NULL; len++) {
        item = strchr(item, ',');
        item = item != NULL ? item + 1 : NULL;
    }
    if (item == NULL || *item == '\0') {
        sDone = 1;
        printf("[puzzles] test list over\n");
        fflush(stdout);
        if (getenv("TTYD_PUZZLE_TEST_EXIT") != NULL) {
            portTestExit(0);
        }
        return;
    }
    len = (int)strcspn(item, ",");
    snprintf(one, sizeof(one), "%.*s", len < 15 ? len : 15, item);
    sNext++;
    {
        const char* why = "";
        const int daily = strcmp(one, "daily") == 0;
        const int master = one[0] == 'm';
        const int n = daily ? portPuzzleDaily() : atoi(master ? one + 1 : one) - 1;
        if (!(master ? portPuzzleStartMaster(n, &why) : portPuzzleStart(n, daily, &why))) {
            printf("[puzzles] test start refused: %s\n", why);
            fflush(stdout);
        }
    }
}

static void frameHook(void) {
    /* a scene or a menu (the Start menu's form, online the way in every game alike): after it */
    const int calm = seqGetSeq() == SEQ_GAME && !gp->inBattle && !seqCheckSeq() && marioStGetSystemLevel() == 0;
    int ask = -1;
    testFrame(calm);
    portMadeTestFrame(calm); /* (battle_maker_aurora.c: $TTYD_BATTLE_CODE) */
    {
        /* $TTYD_PUZZLE_GIVEUP=N (tests): Give up N frames into the puzzle, as the Start menu's row does */
        static unsigned sPlayFrames;
        const char* g = getenv("TTYD_PUZZLE_GIVEUP");
        sPlayFrames = sActive >= 0 ? sPlayFrames + 1 : 0;
        if (g != NULL && atoi(g) > 0 && sPlayFrames == (unsigned)atoi(g)) {
            portPuzzleGiveUp();
        }
    }
    if (__atomic_exchange_n(&sStopAsk, 0, __ATOMIC_SEQ_CST) && sActive >= 0) {
        /* Give up: back as the menu promises. Before, the pouch went back at once (in a battle too, its end then
           writing the puzzle's HP into it) and Mario stayed on the puzzle's map, which has no way out. */
        sGiveUp = 1;
        printf("[puzzles] %d: given up%s\n", sActive + 1, sInFight || gp->inBattle ? " (as the battle ends)" : "");
        fflush(stdout);
    }
    if (sGiveUp && sActive >= 0 && seqGetSeq() == SEQ_GAME && !gp->inBattle && !seqCheckSeq() && !sInFight) {
        finish(0, sTurnBase + sTurn); /* (on the puzzle's map before its battle: back now) */
    }
    returnToSpot();
    if (calm) {
        ask = __atomic_exchange_n(&sStartAsk, -1, __ATOMIC_SEQ_CST);
    }
    if (ask >= 0) {
        startNow(ask, __atomic_load_n(&sStartDaily, __ATOMIC_SEQ_CST), __atomic_load_n(&sStartMaster, __ATOMIC_SEQ_CST));
    }
    if (sActive >= 0) {
        if (gp->inBattle) {
            static const void* sProbed;
            BattleWork* wp = _battleWorkPointer;
            if (wp != NULL) {
                battleFrame(wp);
                if (sProbed != (const void*)wp->units[0] && getenv("TTYD_PUZZLE_TEST") != NULL &&
                    wp->actRecord.turnCount >= 1) {
                    sProbed = (const void*)wp->units[0];
                    probeUnits(wp);
                }
            }
        } else if (seqGetSeq() == SEQ_GAME_OVER || seqGetSeq() == SEQ_TITLE) {
            restorePouch();
            sActive = -1;
            sMaster = 0;
            sGiveUp = 0;
            sInFight = 0;
        }
    }
    if (seqGetSeq() == SEQ_GAME_OVER || seqGetSeq() == SEQ_TITLE) {
        /* (as modes_aurora.c: a return to the spot asked before isn't kept for the next file, which would put
           Mario at the puzzle's old spot if it was saved in that room, and kept PORT_LEND_MAP meanwhile) */
        sReturnPosAsked = 0;
    }
}

static int startAsk(int i, int daily, int master, const char** why) {
    if ((i < 0 || i >= PUZZLE_COUNT) && !(i == PZ_MADE && sMadeOn && !master)) {
        *why = "No such puzzle.";
        return 0;
    }
    if (master && portPuzzleStars(i) < 2) {
        *why = "Solve it at par first.";
        if (getenv("TTYD_PUZZLE_SOLVE") == NULL) { /* (tests prove the Masters without the unlock) */
            return 0;
        }
    }
    if (portReplayActive()) {
        /* a start is no input: a playback would never go (online the Start menu's form starts it in every
         * game in the same frame; the settings page doesn't offer it then) */
        *why = "Not during a replay.";
        return 0;
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    {
        const char* refusal = portModeStartRefusal(); /* (another mode lending, indoors, the story's stretches) */
        if (refusal != NULL) {
            *why = refusal;
            return 0;
        }
    }
    __atomic_store_n(&sStartDaily, daily, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartMaster, master, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartAsk, i, __ATOMIC_SEQ_CST);
    return 1;
}

int portPuzzleStart(int i, int daily, const char** why) {
    return startAsk(i, daily, 0, why);
}

int portPuzzleStartMaster(int i, const char** why) {
    if (portPuzzleMasterInfo(i) == NULL) {
        *why = "This one has no Master variant.";
        return 0;
    }
    return startAsk(i, 0, 1, why);
}

void portPuzzleGiveUp(void) {
    __atomic_store_n(&sStopAsk, 1, __ATOMIC_SEQ_CST);
}

/* --- the battle maker's battle (port/include/port/battle_maker.h) --- */

int portPuzzleMadeIndex(void) {
    return PZ_MADE;
}

int portPuzzleAreaCount(void) {
    return A_COUNT;
}

const char* portPuzzleAreaFiles(int area) {
    return area >= 0 && area < A_COUNT ? kAreas[area].files : NULL;
}

int portPuzzleStartMade(const PortMadeBattle* b, const char** why) {
    Puzzle* z = &sMade;
    PortPuzzleInfo* p = &sInfo[PZ_MADE];
    static Puzzle sWas;
    static PortPuzzleInfo sWasInfo;
    static char sWasName[sizeof(sMadeName)], sWasFoes[sizeof(sMadeFoes)];
    const int wasOn = sMadeOn;
    int i, n = 0;
    if (b == NULL || b->area < 0 || b->area >= A_COUNT || b->tier < 0 ||
        b->tier >= (int)(sizeof(kTiers) / sizeof(kTiers[0]))) {
        *why = "That battle can't be played.";
        return 0;
    }
    if (sActive >= 0 || __atomic_load_n(&sStartAsk, __ATOMIC_SEQ_CST) >= 0) {
        *why = "A puzzle is being played.";
        return 0;
    }
    makeInfo();
    /* (the one before, put back if the start is refused: the results screen's Retry plays it) */
    sWas = sMade;
    sWasInfo = *p;
    memcpy(sWasName, sMadeName, sizeof(sWasName));
    memcpy(sWasFoes, sMadeFoes, sizeof(sWasFoes));
    snprintf(sMadeName, sizeof(sMadeName), "%s", b->name[0] != '\0' ? b->name : "My battle");
    sMadeFoes[0] = '\0';
    for (i = 0; i < b->foeCount && i < PORT_MADE_FOES; i++) {
        char name[64];
        const char* shown = b->hasVariant[i] && b->variants[i].name[0] != '\0'
                                ? b->variants[i].name
                                : portMadeFoeName(b->foes[i], name, sizeof(name));
        n += snprintf(sMadeFoes + n, n < (int)sizeof(sMadeFoes) ? sizeof(sMadeFoes) - (size_t)n : 0, "%s%s",
                      i > 0 ? ", " : "", shown);
        if (n >= (int)sizeof(sMadeFoes)) {
            break;
        }
    }
    memset(z, 0, sizeof(*z));
    z->info.name = sMadeName;
    z->info.hint = "";
    z->info.foes = sMadeFoes;
    z->info.difficulty = 1;
    z->info.maxTurns = b->maxTurns;
    z->info.flags = b->rules;
    z->info.track = PORT_PUZZLE_TRACK_TUTORIAL;
    z->info.goal = b->goal;
    z->info.par = b->maxTurns;
    z->info.waves = 1;
    z->area = (s8)b->area;
    z->battle = (s8)b->stage;
    z->tier = (s8)b->tier;
    z->partner = (s8)b->partner;
    for (i = 0; i < PZ_BADGES && i < PORT_MADE_BADGES; i++) {
        z->badges[i] = (s16)b->badges[i];
    }
    for (i = 0; i < PZ_ITEMS && i < PORT_MADE_ITEMS; i++) {
        z->items[i] = (s16)b->items[i];
    }
    *p = z->info;
    sMadeOn = 1;
    if (!startAsk(PZ_MADE, 0, 0, why)) {
        sMade = sWas;
        *p = sWasInfo;
        memcpy(sMadeName, sWasName, sizeof(sWasName));
        memcpy(sMadeFoes, sWasFoes, sizeof(sWasFoes));
        sMadeOn = wasOn;
        return 0;
    }
    printf("[battle maker] %s asked: %s, stage %d, %s; tier %d, partner %d, goal %d in %d turns, rules %u\n",
           sMadeName, kAreas[b->area].map, b->stage, sMadeFoes, b->tier, b->partner, b->goal, b->maxTurns,
           b->rules);
    fflush(stdout);
    return 1;
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portPuzzlesRegister(void) {
    int i;
    for (i = 0; i < A_COUNT; i++) {
        portModsAddHostMap(kAreas[i].map, puzzle_map_init, kAreas[i].files);
    }
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
    portModHostAddHook(1, kSlot_BattleActionCommandResult, (void*)acResultPost);
    gPortBattlexOverHook = battleOver;
    gPortPuzzleBattleHook = battleEvent;
    portPuzzleSolutionsRegister();
}
