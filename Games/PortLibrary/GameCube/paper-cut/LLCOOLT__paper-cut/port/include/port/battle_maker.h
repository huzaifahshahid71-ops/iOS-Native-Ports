#ifndef PORT_BATTLE_MAKER_H
#define PORT_BATTLE_MAKER_H

/* The battle maker (Settings > Modes > Battles, "Battle maker": port/settings/features/battle_maker.cpp): a
 * battle of the player's own, played the way battle puzzles are (port/include/port/battlex.h): a place's stage,
 * up to five of its enemies (each the game's, or one of the Enemy maker's versions of it), Mario's set-up (a
 * level tier, a partner, badges, items) and a goal (win within some turns, and the puzzles' other goals and
 * rules). Shared as a code, as Your levels are:
 *
 *   PCBATTLE1:<base64url of "key=value;key=value...">
 *
 * keys: n name (percent-escaped ';' '=' '%'), a area (the puzzles' places, 0-based), s stage (that place's battle
 * table entry whose stage and music it uses), f the foes' kinds ("1,1,5"), v<k> foe k's Enemy maker version (a
 * PCFOE1 code's part after the colon), t tier (0-5), p partner (0-7), b badges and i items (item ids, ","), g
 * goal (PORT_PUZZLE_GOAL_*), m turns (1-30), x rules (PORT_PUZZLE_NO_*), w won by its maker (1).
 *
 * Only the game's own places, enemies, badges and items: a code names them, nothing of the disc's is in it. A
 * made battle is played on the puzzles' terms: Mario's pouch lent and put back, back where he was, nothing kept
 * (no coins, Star Points, items or rewards: no Playbill, no stars). Not online, not in a replay.
 *
 * The enemies offered for a place are those its own ordinary battles have (not a boss fight's: a battle Mario
 * can run from), and the stages those battles' (port/src/aurora/battle_maker_aurora.c). A battle can be shared
 * once its maker has won it. */

#include "port/enemy_variant.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_MADE_FOES 5
#define PORT_MADE_BADGES 6
#define PORT_MADE_ITEMS 6
#define PORT_MADE_NAME 32
#define PORT_MADE_TURNS_MAX 30
#define PORT_MADE_CODE_MAX 6000

typedef struct PortMadeBattle {
    char name[PORT_MADE_NAME];
    int area;  /* portMadeAreaName */
    int stage; /* the area's battle table entry */
    int foeCount;
    int foes[PORT_MADE_FOES];       /* BattleUnitType */
    int hasVariant[PORT_MADE_FOES]; /* foe k is an Enemy maker version: variants[k] */
    PortEnemyVariant variants[PORT_MADE_FOES];
    int tier;    /* 0 the prologue .. 5 chapter 8 (the puzzles' tiers) */
    int partner; /* PartyId, 0 Mario alone */
    int badges[PORT_MADE_BADGES]; /* 0 none */
    int items[PORT_MADE_ITEMS];
    int goal;       /* PORT_PUZZLE_GOAL_*: WIN, SURVIVE, PARTNER, STATUS, ITEMS or NO_AC */
    int maxTurns;   /* 1-PORT_MADE_TURNS_MAX */
    unsigned rules; /* PORT_PUZZLE_NO_* */
    int won;        /* won by its maker: it can be shared */
} PortMadeBattle;

/* A new battle: the first place, its first stage and foe, the first tier, win in 5 turns. */
void portMadeInit(PortMadeBattle* b);

/* The places (the puzzles' areas) */
int portMadeAreaCount(void);
const char* portMadeAreaName(int area); /* English */
/* The area's stages (its ordinary battles' entries, in order): their count and entry numbers */
int portMadeStages(int area, int* out, int max);
/* The enemy kinds offered for the area (its ordinary battles'): their count */
int portMadeFoeKinds(int area, int* out, int max);
/* An enemy kind's name (the game's text, UTF-8) */
const char* portMadeFoeName(int kind, char* out, int size);
/* The goals offered, in order (PORT_PUZZLE_GOAL_*), and their count */
int portMadeGoals(int* out, int max);

/* What keeps it from being played (English, plain: for the player), NULL none */
const char* portMadeCheck(const PortMadeBattle* b);
/* As a code into out (size with its NUL): its length, 0 if it didn't fit */
int portMadeEncode(const PortMadeBattle* b, char* out, int size);
/* A code (text around "PCBATTLE1:" ignored) read and checked: 0 and why when it isn't one or can't be played */
int portMadeDecode(const char* code, PortMadeBattle* out, const char** why);

/* Played (from the field, a file loaded): 0 and why when it can't be now. ($TTYD_BATTLE_CODE: a code played as
 * soon as the field is calm, tests.) */
int portMadeStart(const PortMadeBattle* b, const char** why);
/* The last made battle's end: 1 won 0 not, its turns; a count that changes (0 none yet) */
unsigned portMadeLastResult(int* won, int* turns);

/* battle_maker_aurora.c, for puzzles_aurora.c: the battle being played's NPC battle info (its foes on its stage,
   made at its start; NULL none); its Enemy maker versions armed for the battle starting (a version that changes
   nothing when it has none: the player's own "Use my enemies" list stays out of a shared battle); its end */
struct NpcSetupBattleInfo;
struct NpcSetupBattleInfo* portMadeBattleSetup(void);
void portMadeArmVariants(void);
void portMadeResult(int won, int turns);
/* puzzles_aurora.c's frame: $TTYD_BATTLE_CODE played once the field has been calm (calm) a while */
void portMadeTestFrame(int calm);

/* puzzles_aurora.c: the made battle armed as the puzzles' extra slot (its index, portPuzzleInfo of it) */
int portPuzzleMadeIndex(void);
int portPuzzleStartMade(const PortMadeBattle* b, const char** why);
/* puzzles_aurora.c: the puzzles' places (the map whose files a battle there reads: "gon_11") */
int portPuzzleAreaCount(void);
const char* portPuzzleAreaFiles(int area);

#ifdef __cplusplus
}
#endif

#endif
