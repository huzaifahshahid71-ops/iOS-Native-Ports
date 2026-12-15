#ifndef PORT_PIT1000_H
#define PORT_PIT1000_H

/* The Pit of 1000 (docs/PIT_OF_1000.md): an endless-style Pit down to floor 1000. Floors 1-99 are the Pit of 100
 * Trials' own sets; past its ceiling every floor draws from all of the game's enemy sets (and Paper Mario 64's foes
 * with a ROM, by the modes' mix), scaled by the depth. A rest every 10 floors, a boss every 50, a new rule every 100
 * (shown on a card), the run kept every 10 floors to continue later, the runs' history and a best-floor board.
 * Mario plays as the file has him, on a lent copy of its pouch: the story file is never touched. Aurora only
 * (port/src/aurora/pit1000_*.c); the settings page and the Start menu's form (port/settings/features/pit1000.cpp)
 * ask through these calls, which are safe from their threads. */

#ifdef __cplusplus
extern "C" {
#endif

#define PIT1000_FLOORS 1000
#define PIT1000_BOARD_SEED 1000u /* a leaderboard run's floors: the same for everyone */

enum { PIT1000_BATTLE, PIT1000_REST, PIT1000_BOSS };
enum { PIT1000_LEFT, PIT1000_WON, PIT1000_LOST };

/* The rule layers, one more every 100 floors (floor 100 brings the first, 1000 the tenth) */
#define PIT1000_RULES 10
/* the rules in play on floor (0..PIT1000_RULES) */
int portPit1000RulesAt(int floor);
/* rule i's (0-based, the order they join in) name and what it does (English: through portTr / portTrGame) */
const char* portPit1000RuleName(int i);
const char* portPit1000RuleAbout(int i);

/* A run from floor 1 (a seed from "pit1000_seed", or a new one); 0 and why (English) when it can't now. A run kept
   to continue is given up (its history line written). */
int portPit1000Start(const char** why);
/* The run kept in pit1000_run.bin, from its last save (every 10 floors); 0 and why. */
int portPit1000Continue(const char** why);
int portPit1000CanContinue(void);
int portPit1000KeptFloor(void); /* the floor a continue starts on, 0 none */
/* Leave: Mario back where the run began, the file's pouch back; the run stays kept from its last save. */
void portPit1000Stop(void);

int portPit1000Active(void);
int portPit1000Floor(void);     /* 1..1000 (0: none) */
int portPit1000FloorKind(void); /* PIT1000_* of this floor */
unsigned portPit1000Seed(void);
unsigned long long portPit1000Elapsed(void);
/* the enemies' HP and attack on this floor, in percent of their own (the depth's scaling and the rules') */
void portPit1000Scale(int* hpPercent, int* attackPercent);

/* The last run's end: its result (PIT1000_*), floor and time; a count that changes as each ends. */
int portPit1000Result(int* result, int* floor, unsigned long long* ms);
const char* portPit1000ResultCause(void); /* what ended a run lost (UTF-8), or "" */

/* --- the history (pit1000_history.txt) --- */
typedef struct PortPit1000Run {
    unsigned day;   /* days since 1970 (UTC) */
    unsigned seed;
    int start;      /* the floor it began on (1, or a test's) */
    int reached;    /* the deepest floor */
    int result;     /* PIT1000_* (left: given up for a new run) */
    int level;
    unsigned long long ms;
    char cause[48]; /* what ended it, UTF-8, or "" */
} PortPit1000Run;
int portPit1000HistoryCount(void);
int portPit1000HistoryGet(int i, PortPit1000Run* out); /* the newest first */
typedef struct PortPit1000Totals {
    int runs, bestFloor, deepestRule; /* deepestRule: the most rules a run met */
    unsigned long long bestMs;        /* the time of the best floor's run */
} PortPit1000Totals;
void portPit1000HistoryTotals(PortPit1000Totals* out);
void portPit1000HistoryClear(void);

/* --- the leaderboard (port/include/port/boards.h's PORT_BOARD_PIT1000) --- */
/* A run for the board: from floor 1 on PIT1000_BOARD_SEED, never kept to continue. */
int portPit1000StartBoard(const char** why);

/* --- Boss Rush 2.0's remixes (a hook): a boss floor's boss from its remixes, when that mode is in. Its own
   strong definition fills map (a host map whose script is the Pit of 1000's: register it with
   portPit1000AddBossMap), battle (that map's area's battle table entry), name (the log's) and chapter (0..9: the
   depth the boss stands for), and returns 1. Weak here: 0, the story's bosses. --- */
int portPit1000RemixBoss(int floor, unsigned seed, const char** map, int* battle, const char** name, int* chapter);
/* a host map for a remixed boss, run by the Pit of 1000's floor script (before portModsInit: at start) */
void portPit1000AddBossMap(const char* map, const char* files, const char* text);

/* --- the game side --- */
void portPit1000Init(void);       /* the maps, the setting, the hooks (modes_aurora.c) */
int portPit1000Lending(void);     /* PORT_LEND_* (port/include/port/mode_lending.h) */
int portPit1000NoRetry(void);     /* no Retry on Game Over during a run (gameplus_pc.c; weak there) */

#ifdef __cplusplus
}
#endif

#endif
