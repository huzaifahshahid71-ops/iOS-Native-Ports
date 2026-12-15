#ifndef PORT_MODES_H
#define PORT_MODES_H

/* Opt-in modes over the game's own battle setups (port/src/aurora/modes_aurora.c,
 * the Modes tab in port/settings/features/modes.cpp):
 *   boss rush          every boss in story order, from a chosen loadout, timed
 *   endless Glitz Pit  the Glitz Pit's teams one after another with a random
 *                      match condition each and stronger enemies each round,
 *                      once the story's Glitz Pit is done
 *   boss refights      any one boss this file has beaten in the story, fought
 *                      again; then back to the room the refight started in
 * Each fight is on a small map the mode adds in the boss's (or the Glitz
 * Pit's) area, so the area's battle table is the game's own. Nothing changes
 * until a mode is started from the Modes tab. */

#include "port/mode_lending.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_MODE_NONE, PORT_MODE_BOSS_RUSH, PORT_MODE_ENDLESS_PIT, PORT_MODE_REFIGHT };
enum { PORT_LOADOUT_OWN, PORT_LOADOUT_MID, PORT_LOADOUT_LATE, PORT_LOADOUT_COUNT };

typedef struct PortModeStatus {
    int mode;              /* PORT_MODE_*, NONE when none runs */
    int step, steps;       /* the boss (from 1) of steps; the Glitz Pit's round (steps 0) */
    const char* next;      /* the boss or team being fought */
    const char* condition; /* the Glitz Pit match's condition (the game's text), or NULL */
    unsigned long long ms; /* time since the start */
    int finished;          /* the last one ended the run: 1 won, 2 lost; ms is the final time */
    int loadout;           /* the boss rush's PORT_LOADOUT_* */
    int from;              /* the boss rush's first step (1: from the start; only then is its time a best) */
    int remix;             /* a boss rush: 0 the story's fights; 1..3 Boss Rush 2.0's remixes at that tier
                              (port/include/port/boss_rush2.h) */
    /* Boss modes 2.0 (Lab boss_modes2: the rules below, read as the run began) */
    int v2;                /* 1: this run plays by them */
    int kit, rest, twists; /* the boss rush's PORT_KIT_*, PORT_REST_*, PORT_TWIST_* mask */
    int rounds, par;       /* the fight under way: its round so far and its par (0 none: the Pit) */
    int strikes, fans;     /* the endless Pit's: conditions broken (3: out) and the fans won */
    int title;             /* the Pit's match is a title match (1 Rawk Hawk, 2 Macho Grubba) */
} PortModeStatus;

/* --- Boss modes 2.0 (Lab boss_modes2; port/settings/features/modes.cpp's rows, modes_aurora.c's rules) ---
 * Every boss fight (the rush's, a refight) has three medals: Par (won within its par rounds), Untouched (Mario and
 * his partner took no damage), Encore (the crowd at least 3/4 of the stage's at the end). The rush lends a badge
 * kit, rests between fights and takes twists; a refight is practice (nothing spent is lost, a loss brings Mario
 * back); the endless Pit has strikes, title matches and fans. Off: every mode as before. */
enum { PORT_MEDAL_PAR = 1, PORT_MEDAL_UNTOUCHED = 2, PORT_MEDAL_ENCORE = 4, PORT_MEDAL_ALL = 7 };
enum { PORT_KIT_OWN, PORT_KIT_POWER, PORT_KIT_GUARD, PORT_KIT_FLOWER, PORT_KIT_SHOW, PORT_KIT_COUNT };
enum { PORT_REST_HALF, PORT_REST_FULL, PORT_REST_NONE, PORT_REST_COUNT };
enum { PORT_TWIST_NO_ITEMS = 1, PORT_TWIST_DOUBLE_PAIN = 2, PORT_TWIST_ALL = 3 };
#define PORT_PIT_STRIKES 3

/* one fight of the run (the rush's bosses, a refight, the Pit's matches), for the results */
typedef struct PortModeFight {
    char name[40];              /* the boss's (English) or the Pit team's */
    int boss;                   /* the boss list's index (the rush, a refight), -1 the Pit */
    unsigned long long ms;      /* the fight's own time */
    unsigned long long at;      /* the run's clock at its end */
    int rounds, par, damage;    /* rounds fought (the Shadow Queen's two battles summed), par, damage taken */
    int crowd;                  /* the crowd at the end, percent of the stage's */
    int medals;                 /* PORT_MEDAL_* */
    int result;                 /* 1 won, 2 lost, 3 won but the condition broken (a strike) */
    int condition;              /* the Pit: 1 kept, 0 broken, -1 none */
    int fans;                   /* the Pit: fans won by it */
} PortModeFight;

/* the Lab on (the rows to show) */
int portModeV2On(void);
/* the boss rush's choices (the page's and the Start menu's; __atomic: the page's thread) */
void portModeV2Set(int kit, int rest, int twists);
int portModeV2Kit(void);
int portModeV2Rest(void);
int portModeV2Twists(void);
/* a boss's par rounds (the boss list's index) */
int portModeBossPar(int boss);
/* the last (or running) run's fights, in order: count, and each (NULL out of range) */
int portModeFightCount(void);
const PortModeFight* portModeFightAt(int i);

/* Starts a mode in the field; 0 and why when it can't now. A boss rush starts
 * at the "Start at" choice below. */
int portModeStart(int mode, int loadout, const char** why);
/* The boss rush's "Start at", one choice for the Modes tab, the Start menu's
 * form and the Multiplayer page's Boss rush: the story's bosses (0: from the
 * start), then "Paper Mario 64 bosses only" (from Jr. Troopa: the rush takes
 * them in even with "pm64_bosses" off) while they can be fought. Names in
 * English. A choice no longer there (the ROM unlinked, online) is the start. */
int portModeRushStartCount(void);
const char* portModeRushStartName(int choice);
int portModeRushStart(void);
void portModeRushStartSet(int choice);
/* Boss Rush 2.0 (port/include/port/boss_rush2.h): the boss rush with every boss remixed, at a tier (1..3), with a
 * loadout; it starts at the "Start at" choice (the story's bosses only). Off during online play. 0 and why when it
 * can't now. Its run is the boss rush's (PORT_MODE_BOSS_RUSH, status remix > 0). */
int portModeStartRemix(int tier, int loadout, const char** why);
/* Boss Rush 2.0's time to beat each boss of the run (ms since its start, 0 not beaten), boss 0..count-1 */
unsigned long long portModeRemixSplit(int boss);
/* A boss rush's step (from 1): its boss's name (English, as PortModeStatus.next), or NULL. Its split (the run's
   clock as it was beaten) is portModeRemixSplit(step - 1), in every rush. */
const char* portModeStepName(int step);
/* A leaderboard run of Boss Rush 2.0 (as portModeQueue): from the start, at a tier. */
void portModeQueueRemix(int tier, int loadout);
/* Starts a mode on the next frame in the field, unchecked (a leaderboard
 * run's start, asked for at start-up: port/include/port/boards.h). */
void portModeQueue(int mode, int loadout);
/* Ends it: in a battle, once the battle is over; then the file's pouch and the player's difficulty back and
 * Mario back where the mode started (the modes' maps have no way out). */
void portModeStop(void);
/* Why no mode may start now, or NULL (every mode's start asks it: another mode lending, inside a house the
 * game shows on walking in, a stretch of the story fast travel refuses, someone following Mario). English. */
const char* portModeStartRefusal(void);
/* Each frame: the run's state (a run ends at a Game Over or the title). */
const PortModeStatus* portModeStatus(void);
/* The endless Glitz Pit is there once the story's Glitz Pit is done. */
int portModePitUnlocked(void);
/* 1 while the picture is held black between two of a run's fights (the boss rush, the endless Pit: from the
 * battle's end to the next battle's curtain, so the field maps on the way never show); the modes' boxes wait. */
int portModeHoldingBlack(void);
/* the picture held black from now to the next battle's curtain (at most 10 s): a mode that changes to a room
 * only to start a fight there (the raid) so the room and its status bar never show for those frames */
void portModeHoldBlackToBattle(void);
/* a mode's way into its fight's room from a room in view: the black fades in over the room (10 frames), then the
 * map changes (asked at once, the room cut to black in one frame), held black to the battle's curtain as above.
 * Cancel: a start called off in those frames (no map change) */
void portModeFadeToMap(const char* map);
void portModeFadeToMapCancel(void);
/* called in a battle: the picture held black from its end until the map changes (the raid's boss room on the
 * way back), as a run's between its fights */
void portModeHoldBlackAfterBattle(void);

/* Boss refights: the bosses (in story order), their names, and whether this
 * file has beaten them in the story. */
int portModeBossCount(void);
const char* portModeBossName(int boss);
int portModeBossBeaten(int boss);
/* Refights boss (0..count-1) with a loadout; 0 and why when it can't now.
 * Paper Mario 64's bosses are open from the start (portModeBossBeaten 1). */
int portModeRefight(int boss, int loadout, const char** why);
/* The Paper Mario 64 boss list (pm64_media.cpp, the Star Haven corner's board:
 * pm64_board_aurora.c): fight (0..PM64_BOSS_FIGHTS-1, the rush's order) on its
 * own, with a ROM linked whatever "pm64_bosses" says; a loss doesn't end the
 * game; won, lost or fled, back to the room and the place it started from.
 * Winning marks it beaten on this file (portPm64BossBeaten). */
int portModePm64Fight(int fight, int loadout, const char** why);
/* The same, early 1: the boss's first fight where it has one (portPm64FightHasEarly: Jr. Troopa's prologue fight;
 * the lists' "First fight"), else its last (the default). A story meeting in Rogueport is none of these: an
 * ordinary battle on the boss's field NPC (pm64_story_aurora.c), lost to the game's Game Over. */
int portModePm64FightAs(int fight, int loadout, int early, const char** why);

/* Lends Mario boots and hammer (0 none, 1 normal, 2 Super, 3 Ultra) on a lent
 * pouch (a loadout: the boss rush, refights, raids, the dojo, puzzles, versus):
 * the level and the key item it is read back from (pouchGetJumpLv and
 * pouchGetHammerLv recount it from the key items at a hammer swing, a field
 * object, the Mario menu), so the field can't put the file's back. */
void portModeLendGear(int jump, int hammer);
/* After a lent pouch's levels are set: with fitBadges, the badges worn that the
 * lent BP can't carry come off (the last first); then HP, FP and BP are worked
 * out again as the game does (HP Plus, the partners' ranks, the badges' cost)
 * and Mario and every partner start full. */
void portModeLendRevise(int fitBadges);
/* What any mode lends now: portModeLending (port/include/port/mode_lending.h, included above). */

/* A story fight that can't be won on its own and ends interrupted (battle result 5) where the story goes on to
 * another: the entry of the area battle table (files: a map of the area, its first three letters the area) to
 * fight next, or -1. The Shadow Queen's first form (btlsetup_las_tbl's entry 16) is held off for three turns; the story then plays the
 * crystal stars' scene and the real fight, entry 17. A mode, a refight or a puzzle with entry 16 fights entry 17
 * after it, the party healed first as the scene does. */
int portModeStoryPhase2(const char* files, int battle);

/* The maps the modes add (mods.cpp's host maps): registered once. */
void portModesRegisterMaps(void);

#ifdef __cplusplus
}
#endif

#endif
