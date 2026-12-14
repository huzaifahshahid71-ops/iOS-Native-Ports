#ifndef PORT_BATTLEX_H
#define PORT_BATTLEX_H

/* Battle extras (docs/BATTLE_EXTRAS.md):
 *
 * - Battle grades ("battle_grades"): each battle won graded D to S from the
 *   Stylish moves, Superguards, damage taken and turns; an S pays a few more
 *   coins, an A one more. port/src/common/battlex_pc.c.
 * - The Paper Cut badge set ("pc_badges") and the badge maker: badges made
 *   of the game's own badges' effects, sold by a merchant in Rogueport's
 *   plaza; Zess T.'s new dishes ("pc_recipes"). port/src/common/battlex_pc.c
 *   (the items), port/src/aurora/battlex_aurora.c (their texts, the merchant).
 * - Battle puzzles: fixed battles to win under a condition, a daily one by
 *   the date. port/src/aurora/puzzles_aurora.c.
 * - Enemy variants: port/include/port/enemy_variant.h.
 *
 * Each is off until turned on (or started), so the original game is
 * untouched; the ones that change play are settings the online host sends.
 *
 * The items: on PC the item table (src/data/item_data.c itemDataTable) is
 * longer than the game's 0x154 entries, and the port's own items take ids
 * from PORT_ITEM_MIN, past the game's last (ITEM_TYPE_MAX 0x153), so no id
 * the game or a save uses changes meaning. The game's two unused badge ids
 * (0x14F/0x150, the unused Defend badges) are left alone: two weren't enough,
 * and Dolphin's game reads them as real badges. A save holding the port's
 * items still loads in the port with the items in place; the GameCube game
 * would read them past its table, so a file meant for Dolphin should be
 * kept free of them (sold or thrown away first). */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_ITEM_MIN 0x160
#define PORT_BADGE_SET_MIN 0x160 /* the Paper Cut badge set */
#define PORT_BADGE_SET_COUNT 12
#define PORT_BADGE_CUSTOM_MIN 0x170 /* the badge maker's badges */
#define PORT_BADGE_CUSTOM_COUNT 8
#define PORT_DISH_MIN 0x180 /* Zess T.'s new dishes */
#define PORT_DISH_COUNT 17 /* (the 17th, the Hottest Dog: 0.5.0) */
#define PORT_PM64_BADGE_MIN 0x1A0 /* Paper Mario 64's badges, with a ROM linked (port/include/port/pm64_media.h) */
#define PORT_PM64_BADGE_COUNT 16
#define PORT_PM64_BADGE2_MIN 0x19C /* more of them (0.5.1: Dizzy Attack), in the dishes' gap */
#define PORT_PM64_BADGE2_COUNT 4
#define PORT_PM64_FOOD_MIN 0x1B0 /* Paper Mario 64's dishes and ingredients (Tayce T.'s recipes), same */
#define PORT_PM64_FOOD_COUNT 32
#define PORT_BADGE_COMBO_MIN 0x1D0 /* the badge builder's combined badges (port/include/port/badge_builder.h) */
#define PORT_BADGE_COMBO_COUNT 16
#define PORT_SS_THING_MIN 0x1E0 /* Sticker Star's Things, with the game linked (port/include/port/ss_things.h) */
#define PORT_SS_THING_COUNT 16
#define PORT_ITEM_END 0x1F0
#define PORT_ITEM_TABLE_SIZE PORT_ITEM_END /* itemDataTable's length on PC */

#define PORT_BADGE_GRANTS 4 /* a made badge's effects: up to four of the game's badges */

/* --- the items --- */

/* Fills the port's item table entries (once; safe to call again). */
void portItemsInit(void);
/* id is one of the port's badges / held items (dishes). */
int portItemIsBadge(int id);
int portItemIsHeld(int id);
/* A port badge's effects: the game's badges it counts as (n, up to
 * PORT_BADGE_GRANTS; 0 for one with none, as a badge maker slot left empty). */
int portBadgeGrants(int id, const short** grants);
/* Badges worn now: how many of the game's badge baseId the port's badges
 * add (mario_pouch.c pouchEquipCheckBadge and pouchReviseMarioParam). */
int portBadgeEquippedGrants(int baseId);
/* gor_01.c cook_chk2, a pair with no recipe of the game's: a new dish, or 0. */
int portRecipeCook(int a, int b);
/* gor_01.c cook_chk, one ingredient with no recipe of the game's: a new dish, or 0. */
int portRecipeCook1(int a);
/* A dish's or badge's English name and description (the merchant's list, the page). */
const char* portItemName(int id);
const char* portItemDescription(int id);

/* The badge maker's slots (settings "badge_maker_<k>_fx", "badge_maker_<k>_icon"):
 * effects as the game's badge ids (0 none), the icon's badge id. */
int portBadgeMakerGet(int slot, short grants[PORT_BADGE_GRANTS], int* iconBadge);
void portBadgeMakerSet(int slot, const short grants[PORT_BADGE_GRANTS], int iconBadge);
/* Reads the badge maker's slots from the settings again (each frame: the
 * online host's may have arrived); a count that changes when they did. */
unsigned portBattlexRefresh(void);
/* A made badge's name (offline; the page reads <user>/badges.txt); "" none. */
void portBadgeMakerSetName(int slot, const char* name);
const char* portBadgeMakerName(int slot);
/* The fair BP cost of a badge of these effects: the sum of theirs, one less
 * for each effect past the first, at least 1. */
int portBadgeMakerCost(const short grants[PORT_BADGE_GRANTS]);
/* The merchant's price: 20 coins and 15 a BP. */
int portBadgeMakerPrice(int bp);
/* The merchant's stock now (badge ids, at most max; the count): the set when "pc_badges"
 * is on, the badge maker's filled slots. */
int portMerchantStock(int* out, int max);
/* The second merchant's (Rowf's, port/include/port/pm64_media.h) stock while his list is up: set
 * around his evt_win_other_select, the list (portMerchantListStock) shows it instead. */
extern int (*gPortMerchantStockHook)(int* out, int max);
/* The PORT_SELECT_MERCHANT list's rows (src/manager/winmgr.c): Rowf's stock while his hook is set, else the
 * merchant's (portMerchantStock never answers with Rowf's) */
int portMerchantListStock(int* out, int max);
/* evt_win_other_select's window type for the merchant's list (src/manager/winmgr.c) */
#define PORT_SELECT_MERCHANT 0x7F01

/* --- battle grades --- */

enum { PORT_GRADE_D, PORT_GRADE_C, PORT_GRADE_B, PORT_GRADE_A, PORT_GRADE_S, PORT_GRADE_COUNT };
typedef struct PortBattleGrade {
    int grade; /* PORT_GRADE_* */
    int score;
    int stylish, superguards, damageTaken, turns, par;
    int bonusCoins;
    unsigned serial; /* a different number each battle graded (0: none yet) */
} PortBattleGrade;
/* The last battle's grade; its serial (0: none since the start). */
unsigned portBattleGradeLast(PortBattleGrade* out);
/* Battles graded so far with this grade (kept in <user>/battle_grades.txt;
 * for the achievements). */
int portBattleGradeCount(int grade);
const char* portBattleGradeLetter(int grade);

/* The game's hooks (TARGET_PC blocks): */
/* battle.c Btl_UnitSetup: a battle begins with numEnemies. */
void portBattlexBattleStart(int numEnemies);
/* battle_acrobat.c: a Stylish move landed. */
void portBattlexStylish(void);
/* battle_damage.c: a Superguard. */
void portBattlexSuperguard(void);
/* This battle's Stylish moves, Superguards and guards so far (any may be NULL): the raid's applause meter
 * (raid_aurora.c) counts them as they come. */
void portBattlexStyleCounts(int* stylish, int* superguards, int* guards);
/* battle_damage.c, for the recap (port/include/port/stats.h): a guard; a
 * hit's damage (BattleDamageDirect: the alliances, -1 no attacker); an enemy
 * of unit kind defeated. */
void portBattlexGuard(void);
void portBattlexHit(int attackerAlliance, int targetAlliance, int damage, int heal);
void portBattlexDefeated(int kind);
/* battle_seq_end.c, the battle won: the coins to add (grades, variants). */
struct BattleWork;
int portBattlexBattleWon(struct BattleWork* wp);
/* battle_seq_end.c: the result decided (1 won, 3 lost, 4 fled, 5 interrupted). */
void portBattlexBattleOver(struct BattleWork* wp, int result);
/* The grades' counts to their file (the game's frame, outside the battle). */
void portBattleGradesSave(void);
/* The puzzles' share of the battle's end (set by puzzles_aurora.c; NULL none). */
extern void (*gPortBattlexOverHook)(struct BattleWork* wp, int result);

/* --- battle puzzles (port/src/aurora/puzzles_aurora.c) --- */

enum {
    PORT_PUZZLE_NO_ITEMS = 1,   /* no items used */
    PORT_PUZZLE_NO_DAMAGE = 2,  /* neither Mario nor the partner hurt */
    PORT_PUZZLE_NO_JUMP = 4,    /* Jump greyed out */
    PORT_PUZZLE_NO_HAMMER = 8,  /* Hammer greyed out */
    PORT_PUZZLE_NO_SPECIAL = 16, /* no Star Power used */
};
/* The tracks (puzzles v2): the 0.5 set is the tutorial; each later track is built around a family of goals */
enum {
    PORT_PUZZLE_TRACK_TUTORIAL,
    PORT_PUZZLE_TRACK_LETHAL,   /* everything down this turn, on an exact budget */
    PORT_PUZZLE_TRACK_HOLD,     /* survive, keep the partner up, Superguard */
    PORT_PUZZLE_TRACK_CROWD,    /* Star Power from the audience */
    PORT_PUZZLE_TRACK_HITLIST,  /* the order of knock-outs, the finisher */
    PORT_PUZZLE_TRACK_ODD,      /* status only, items only, no action commands */
    PORT_PUZZLE_TRACK_GAUNTLET, /* waves */
    PORT_PUZZLE_TRACK_COUNT
};
/* The goal kinds: each is "win within maxTurns" plus this */
enum {
    PORT_PUZZLE_GOAL_WIN,       /* nothing more */
    PORT_PUZZLE_GOAL_SURVIVE,   /* still standing as turn maxTurns + 1 begins (or won before) */
    PORT_PUZZLE_GOAL_SP,        /* goalArg hundredths of Star Power earned (100: a bar) */
    PORT_PUZZLE_GOAL_PARTNER,   /* the partner never down */
    PORT_PUZZLE_GOAL_STATUS,    /* no direct damage by Mario's side: statuses, blown or scared away, confusion */
    PORT_PUZZLE_GOAL_ITEMS,     /* items only: no jump, hammer, Star Power or partner's move */
    PORT_PUZZLE_GOAL_NO_AC,     /* no action command landed */
    PORT_PUZZLE_GOAL_FINISHER,  /* the last knock-out by act goalArg (PORT_PUZZLE_ACT_*) */
    PORT_PUZZLE_GOAL_FIRST,     /* unit kind goalArg the first knocked out */
    PORT_PUZZLE_GOAL_LAST,      /* unit kind goalArg the last knocked out */
    PORT_PUZZLE_GOAL_COUNT
};
enum { PORT_PUZZLE_ACT_JUMP, PORT_PUZZLE_ACT_HAMMER, PORT_PUZZLE_ACT_ITEM, PORT_PUZZLE_ACT_SPECIAL,
       PORT_PUZZLE_ACT_PARTNER, PORT_PUZZLE_ACT_COUNT };
#define PORT_PUZZLE_MASTER_BIT 0x100 /* (the result hook's puzzle: its Master variant) */
typedef struct PortPuzzleInfo {
    const char* name;  /* English */
    const char* hint;  /* English: the first nudge */
    const char* foes;  /* English: who's fought */
    int difficulty;    /* 1-5 */
    int maxTurns;      /* win in this many turns or fewer */
    unsigned flags;    /* PORT_PUZZLE_*: the goal's other conditions */
    /* v2 */
    int track;         /* PORT_PUZZLE_TRACK_* */
    int goal, goalArg; /* PORT_PUZZLE_GOAL_* */
    int superguards;   /* at least this many Superguards (0: none asked) */
    int par;           /* the proven solution's turns */
    int waves;         /* battles back to back (1: one) */
    const char* hint2; /* English: the second nudge, or NULL */
    const char* goalName; /* English: the goal's object for the goal line (a foe's name), or NULL */
    int hasMaster;     /* a Master variant */
} PortPuzzleInfo;
int portPuzzleCount(void);
const PortPuzzleInfo* portPuzzleInfo(int i);
/* The Master variant's goal (the same puzzle made tighter); NULL when it has none */
const PortPuzzleInfo* portPuzzleMasterInfo(int i);
/* The set-up as a line: level, HP, FP, Star Power, partner (English, "Level 5, 20 HP, 10 FP ...") */
int portPuzzleSetup(int i, int master, char* out, int size);
/* A track's name (English) and its puzzles in order (indices; the count) */
const char* portPuzzleTrackName(int track);
int portPuzzleTrackList(int track, int* out, int max);
/* Stars earned: 0 none, 1 solved, 2 at par or better, 3 the Master variant solved too */
int portPuzzleStars(int i);
/* The Master variant solved (and its fewest turns) */
int portPuzzleMasterSolved(int i, int* bestTurns);
/* Starts puzzle i (from the field, a file loaded); 0 and why when it can't. */
int portPuzzleStart(int i, int daily, const char** why);
/* The same for its Master variant (unlocked once solved at par) */
int portPuzzleStartMaster(int i, const char** why);
/* The goal line (English, translated by tr; the game's or the menu's encoding by which tr) */
int portPuzzleGoalText(const PortPuzzleInfo* p, const char* (*tr)(const char*), char* out, int size);
/* The battle's events the puzzles judge from (battlex_pc.c): PORT_PUZZLE_EV_* */
enum { PORT_PUZZLE_EV_HIT, PORT_PUZZLE_EV_DEFEAT, PORT_PUZZLE_EV_SUPERGUARD };
extern void (*gPortPuzzleBattleHook)(int ev, int a, int b, int c);
/* Drops the one being played, the pouch back (the game's thread: a start's clean slate; Mario stays). */
void portPuzzleStop(void);
/* Gives up (the settings page and the Start menu's form): on the game's next frame (online, every game's
 * alike), in a battle once it ends; Mario back as he was, where he was. */
void portPuzzleGiveUp(void);
/* The puzzle being played (-1 none), whether it's the daily one, the
 * battle's turn and the limit. */
int portPuzzleActive(int* daily, int* turn, int* maxTurns);
/* The one being played is its Master variant; its goal's progress as a short line (English made, the menu's
 * encoding by tr; "" none): "Star Power 1.5 of 3", "Superguards 1 of 2", "wave 2 of 3" */
int portPuzzleActiveMaster(void);
int portPuzzleProgress(const char* (*tr)(const char*), char* out, int size);
/* One has ended and Mario isn't back in his spot in the room it started in yet. */
int portPuzzleReturning(void);
/* The last one's end: puzzle, 1 solved 0 not, turns; a count that changes. */
unsigned portPuzzleLastResult(int* puzzle, int* solved, int* turns);
/* that last one was a Master variant */
int portPuzzleLastResultMaster(void);
/* Solved before (kept in <user>/puzzles.txt), and the fewest turns. */
int portPuzzleSolved(int i, int* bestTurns);
/* Today's puzzle (the UTC day's number, picked from the hard half). */
int portPuzzleDaily(void);
unsigned portPuzzleDay(void);
/* A results board later (through the relay): called as each puzzle ends;
 * NULL: none. */
extern void (*gPortPuzzleResultHook)(int puzzle, int daily, unsigned day, int solved, int turns);

/* The frame hooks and the maps (Aurora; port/src/aurora/battlex_aurora.c). */
void portBattlexInit(void);
/* A variant's name and Tattle in place of its kind's (NULL, NULL: the game's again). */
void portBattlexVariantTexts(int kind, const char* name, const char* tattle);
/* An enemy kind's name in UTF-8 (the game's text; "" when it has none or no game runs). */
const char* portBattlexEnemyName(int kind, char* out, int size);
/* The Enemy maker's variants, armed for every battle while "enemy_variants" is
 * on (not when a mode armed its own); safe from the page's thread. */
struct PortEnemyVariant;
void portBattlexSetUserVariants(const struct PortEnemyVariant* list, int count);

#ifdef __cplusplus
}
#endif

#endif
