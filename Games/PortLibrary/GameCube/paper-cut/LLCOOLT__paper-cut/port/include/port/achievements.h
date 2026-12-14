#ifndef PORT_ACHIEVEMENTS_H
#define PORT_ACHIEVEMENTS_H

/* The achievements' counters (port/src/common/achievements_pc.c; the list
 * and the page: port/include/port/practice.h). A mode counts what it does
 * into a named counter, kept per save file in the achievements' record
 * beside the memory cards; an achievement of kind K_COUNTER is earned when
 * its counter reaches its goal, with the usual pop-up.
 *
 * To add an achievement for a mode: a row in achievements_pc.c's kList
 * ({id, name, note, K_COUNTER, goal, "counter"}) and, where the mode does
 * the thing, portAchievementCounterAdd("counter", 1) (a count) or
 * portAchievementCounterMax("counter", value) (a best: a floor, a round).
 * Or watch the mode's own calls from port/src/aurora/achievements_modes_aurora.c,
 * as the 0.4.0 modes are, so the mode's file needn't change.
 *
 * Counted only while achievements are on, with a save file loaded and the
 * practice tools not used since (as achievements are given). Draw-only: the
 * game's state isn't touched. Plain C, any file. */

#ifdef __cplusplus
extern "C" {
#endif

void portAchievementCounterAdd(const char* key, int n);
void portAchievementCounterMax(const char* key, int value);
/* Sets bit (0-30) of a counter used as a set (each partner, boss, emote seen). */
void portAchievementCounterBit(const char* key, int bit);
/* The counter's value on this file (0 if never counted). */
int portAchievementCounter(const char* key);

/* 0.5.0's battle feats, from the battle's own record (achievements_pc.c):
 * a battle over (battlex_pc.c, result 1 won), and a Special move chosen
 * (battle_seq_command.c, the weapon from superActionTable). */
struct BattleWork;
void portAchievementsBattleOver(struct BattleWork* wp, int result);
void portAchievementsSpecialUsed(const void* weapon);

/* Online co-op: a guest (no save file of its own) keeps its achievements against its copy of the host's
 * adventure (coop_save_pc.c's <host>_<room>), with the same checks on the mirrored game and its toasts on its
 * own screen; when the copy is kept as file slot (0-3: coop_copy_pc.c, the launcher), the record becomes that
 * file's (with Souvenir). On one computer players 2-4 play player 1's file, so theirs count on it. */
void portAchievementsCoopCopyKept(int slot);

/* Aurora builds: the modes watched for their counters, each game frame
 * (port/src/aurora/achievements_modes_aurora.c, from postgame_aurora.c). */
void portAchievementsModesFrame(void);

/* tests: toasts up or waiting their turn (an input script's end waits for them under $TTYD_ACHIEVEMENT_SHOTS) */
int portAchievementToastsPending(void);

/* The list in Recomp Achievements' model (achievements_pc.c's kList; the launcher's side is recomp_ach_pc.c, its
 * list tools/port/gen_recomp_achievements.py): for row i (0 .. portAchievementCount()-1) its id (a number, never
 * reused), its name key (the list's event: "chapter1"), its points (5, 10, 25, 50) and its type. Beaten:
 * every progression row and a win earned; Mastered: every row but the bonus ones. */
enum { PORT_ACH_PLAIN, PORT_ACH_PROGRESSION, PORT_ACH_WIN, PORT_ACH_MISSABLE, PORT_ACH_BONUS };
int portAchievementId(int i);
const char* portAchievementSlug(int i);
int portAchievementPoints(int i);
int portAchievementType(int i);
int portAchievementPointsEarned(int* total); /* this file's */
int portAchievementsBeaten(void);
int portAchievementsMastered(void);
/* the leaderboards: board b's id (0: none), its English title and note, the list's format ("value",
 * "millisecs", "frames") and whether lower is better; portAchievementBoard: a mode's result for board id (sent
 * while achievements are counted) */
int portAchievementBoardCount(void);
int portAchievementBoardInfo(int b, const char** title, const char** note, const char** format, int* lowerBetter);
void portAchievementBoard(int id, long long value);

/* Recomp Achievements (port/src/common/recomp_ach_pc.c, through libs/rl_achievements): only with its setting on and
 * the game started by RecompLauncher ($RL_SESSION, its local pipe or socket; on Android the intent's extra);
 * otherwise each does nothing. Only event names and board values go out, and only to the launcher. */
void portRecompAchFrame(void);                /* each game frame (achievements_pc.c) */
void portRecompAchRecordLoaded(void);         /* a file's record loaded: a save loaded, then what it has earned */
void portRecompAchEarned(int i, int earlier); /* row i earned (earlier: the loaded file had already done it) */
void portRecompAchCasual(const char* reason); /* the practice tools changed the game (once a load) */
void portRecompAchBoard(int id, int value);
int portRecompAchQuietToasts(void); /* the launcher shows the notices itself */

#ifdef __cplusplus
}
#endif

#endif
