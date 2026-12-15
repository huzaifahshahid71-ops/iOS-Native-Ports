#ifndef PORT_ROGUE_H
#define PORT_ROGUE_H

/* The roguelike mode (docs/ROGUELIKE.md): a run of floors from the game's own rooms, enemies and bosses, made from a
 * seed, Mario alone at level 1 with a pouch lent for the run, a pick of one of three rewards after each fight, a Game
 * Over the end of it. Aurora only (port/src/aurora/rogue_*.c); the settings page and the Start menu's form
 * (port/settings/features/rogue.cpp) ask through these calls, which are safe from their threads. */

#ifdef __cplusplus
extern "C" {
#endif

enum { ROGUE_EASY, ROGUE_NORMAL, ROGUE_HARD, ROGUE_OWN_RULES, ROGUE_DIFFICULTIES };
enum { ROGUE_BATTLE, ROGUE_REST, ROGUE_BOSS };
enum { ROGUE_LEFT, ROGUE_WON, ROGUE_LOST };
/* a floor that is a chapter area (R3): a few of a chapter's rooms, its enemies, its boss (rogue_chapters_aurora.c) */
#define ROGUE_AREA 16 /* (apart from rogue_meta.h's ROGUE_SHOP 8 and ROGUE_EVENT 9) */
/* the tour's stops of their own (rogue_route_aurora.c): a tough fight (the Pit's set two deeper, a better pick, more
   coins) and a treasure chest (a pick of three badges, a tier up, on the Pit's rest room) */
#define ROGUE_ELITE 10
#define ROGUE_TREASURE 11

#define ROGUE_FLOOR_CHOICES 4 /* the "rogue_floors" setting's: 5, 10, 20, 30 */
#define ROGUE_MAX_FLOORS 30
#define ROGUE_MAX_PICKS 64

/* The floors of a "rogue_floors" choice. */
int portRogueFloorsOf(int choice);

/* A run from here with the settings' difficulty, floors and seed; 0 and why (English) when it can't now. */
int portRogueStart(const char** why);
/* The run kept in roguelike_run.bin, from where it was left; 0 and why. */
int portRogueContinue(const char** why);
/* A run is kept to continue (not while one runs). */
int portRogueCanContinue(void);
/* A run again from here after the curtain call: the last run's seed (same) or a new one, its difficulty and floors;
   0 and why. */
int portRogueStartAgain(int sameSeed, const char** why);
/* The curtain call (the run's end window) is up, or is waiting for the field to be free */
int portRogueEndUp(void);
int portRogueEndShown(void);
/* Ends the run now (Leave): Mario back where it began, the file's pouch back. */
void portRogueStop(void);

int portRogueActive(void);
int portRogueFloor(void);     /* 1..floors (0: none) */
int portRogueFloors(void);
int portRogueFloorKind(void); /* ROGUE_* of this floor */
int portRogueDifficulty(void);
unsigned portRogueSeed(void);
unsigned long long portRogueElapsed(void);
/* The pick of one of three is up. */
int portRogueDrafting(void);
/* A window of the run's is up and takes keys: the pick of one of three (the Pit of 1000's too), a shop or an event
 * (tests: the flows' "pick" check, port/src/common/flows_pc.c). */
int portRogueWindowUp(void);
/* Tests: which window is up, as a number that differs from one window to the next (its kind, 1 the pick of three, 2
 * a shop or event, 3 the tour map, 4 the run's end; times 100, plus the floor), 0 none: the flows' "pick changed"
 * (a pick taken and the tour map up the same frame: "pick closed" never held, r62's lab_rogue_mouse). */
int portRogueWindowKind(void);
/* Tests (the flows' "pick:N" place, for a click or a tap): choice N of the window up (the draft's picks, the shop's
 * wares then Leave, an event's choices; -1 the last), its middle in 2D units as the window's pointer test reads
 * it; 0 when none is up or there is no such choice. */
int portRogueWindowChoiceAt(int choice, float* gx, float* gy);

/* The tour map (rogue_route_aurora.c) is up: the route's next stop being chosen */
int portRogueRouteUp(void);
/* The encores (rogue_meta_aurora.c): levels above the difficulty, each adding a rule; a run won at one opens the
   next. The run's (0: none), and the highest open. */
#define ROGUE_ENCORES 10
int portRogueEncore(void);
int portRogueEncoreOpen(void);

/* The last run's end: its result (ROGUE_WON...), floor and time; a count that changes as each ends. */
int portRogueResult(int* result, int* floor, unsigned long long* ms);
/* What ended the last run lost (the enemy's name, UTF-8), or "" */
const char* portRogueResultCause(void);

/* --- the history (roguelike_history.txt) --- */
typedef struct PortRogueRun {
    unsigned day;           /* days since 1970 (UTC) */
    unsigned seed;
    int difficulty, floors, reached, result, level;
    unsigned long long ms;
    char cause[48];         /* what ended it, UTF-8 (the enemy or boss), or "" */
    int picks;              /* rewards taken */
} PortRogueRun;
/* The runs kept, the newest first (i from 0); 0 when there are fewer. */
int portRogueHistoryCount(void);
int portRogueHistoryGet(int i, PortRogueRun* out);
typedef struct PortRogueTotals {
    int runs, wins, bestFloor;
    unsigned long long fastestWin; /* 0: none */
    char commonCause[48];          /* what ended the most runs, or "" */
    int commonCauseRuns;
} PortRogueTotals;
void portRogueHistoryTotals(PortRogueTotals* out);
void portRogueHistoryClear(void);

/* --- seed codes, the daily run, online runs (rogue_net_aurora.c; docs/ROGUELIKE.md) --- */
/* A run's code, "ABC-DEF": its seed (1..99999), difficulty and floors choice, with a check (a typo is refused) */
void portRogueCode(unsigned seed, int difficulty, int floorsChoice, char* out, int size);
int portRogueCodeRead(const char* text, unsigned* seed, int* difficulty, int* floorsChoice); /* 1: a code */
/* The daily run: a day's seed (the same for everyone that day, UTC), Normal, 10 floors; its code */
#define ROGUE_DAILY_DIFFICULTY ROGUE_NORMAL
#define ROGUE_DAILY_FLOORS 1 /* (the "rogue_floors" choice: 10 floors) */
unsigned portRogueDailySeed(unsigned day);
void portRogueDailyCode(unsigned day, char* out, int size);
int portRogueStartDaily(const char** why);
int portRogueDaily(void); /* the run under way is the daily run */
/* Online: co-op (the host's run, everyone along: the plain Start, playing together), versus (the same seed, each
   their own run) and race (the same, the first win ends everyone's) */
enum { ROGUE_NET_NONE, ROGUE_NET_COOP, ROGUE_NET_VERSUS, ROGUE_NET_RACE };
int portRogueNetStart(int kind, const char** why); /* the host: a versus run or race for everyone */
int portRogueNetKind(void);       /* the online run under way here (a co-op guest's: the host's), ROGUE_NET_* */
int portRogueNetFollowing(void);  /* a co-op guest following the host's run */
int portRogueNetHostFloor(int* floor, int* floors); /* ... its floor */
int portRogueNetApart(void);      /* a versus run or race among the players: nobody follows anyone */
int portRogueNetModeFloor(void);  /* statesync's floor word: 3000 + a co-op run's floor, 4000 + 100 p + one's own */
/* the others' runs (versus, race), i from 0: their name (UTF-8), floor, floors, state (-1 under way, ROGUE_*),
   time; 0 when there are fewer */
int portRogueNetRival(int i, char* name, int size, int* floor, int* floors, int* state, unsigned long long* ms);

/* --- the game side --- */
/* the maps, the settings and the frame hook, once (modes_aurora.c) */
void portRogueInit(void);
/* what a run lends now (PORT_LEND_*, port/include/port/mode_lending.h) */
int portRogueLending(void);
/* Retry on Game Over is off during a run (gameplus_pc.c; weak there, 0 off Aurora) */
int portRogueNoRetry(void);

#ifdef __cplusplus
}
#endif

#endif
