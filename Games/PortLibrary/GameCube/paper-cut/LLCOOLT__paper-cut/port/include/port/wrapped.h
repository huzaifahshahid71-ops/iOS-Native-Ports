#ifndef PORT_WRAPPED_H
#define PORT_WRAPPED_H

/* The curtain call and "Your TTYD Wrapped" (docs/BATTLE_EXTRAS.md).
 *
 * - The Wrapped counters (port/src/common/wrapped_pc.c): what the lifetime stats (port/include/port/stats.h)
 *   didn't count yet, kept in the save itself, in Paper Cut's own save words (port/include/port/save_words.h,
 *   PORT_GSW_WRAPPED_*; the game never reads them, so the save stays the GameCube's and Dolphin's): the Game
 *   Overs, each partner's battles and moves, each story boss's tries, and the battles each badge was worn in.
 *   Counted as the stats are (a file played: not in replays, puzzles, the modes' lent loadouts, or by an online
 *   guest), and not online at all (state sync merges the save's words: these stay off its wire). A count never
 *   goes back: a Game Over's Continue, a state loaded or a rewind reloads the words from before, and the counts
 *   made since are put back (the same file: its slot and name; a new game starts from nothing).
 * - The Wrapped card (port/src/aurora/curtain_call_aurora.c): those and the stats' hours, battles,
 *   Superguards and coins on one card: at the end of the story, after the curtain call; and on demand (the
 *   Journal's Records, X; the Modes tab and its Start-menu form). It can be saved as a picture.
 * - The curtain call (the same file): after the credits, on a battle stage, the partners and then the bosses
 *   step out one at a time and bow (their own animations; a model without a bow tips forward), the audience
 *   cheering; then everyone bows together. Skipped with A, B, Start, a click or a tap. Played again from the
 *   Journal's Records (Y) or the Modes tab and its form, once the file has seen the credits.
 *
 * Plain C; the counters in every build, the card and the curtain call on Aurora only. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_WRAPPED_BOSSES 22 /* the story's bosses whose tries are counted (wrapped_pc.c kBosses) */

/* --- the counters (wrapped_pc.c) --- */

/* the game's side: a file loaded (portStatsFileLoaded), each game frame (portStatsFrame), a battle started
 * (portBattlexBattleStart: its units entered), a battle over (portBattlexBattleOver: result 1 won, 3 lost,
 * 4 fled; others not counted), a Game Over (seq_gameOverInit) */
void portWrappedFileLoaded(void);
void portWrappedFrame(void);
void portWrappedBattleStart(void);
struct BattleWork;
void portWrappedBattleOver(struct BattleWork* wp, int result);
void portWrappedGameOver(void);
/* tests ($TTYD_STATS_SEED): a Wrapped word set by its key ("game_overs", "partner<n>", "boss<n>", "badge<item>");
   0 when the key isn't one of them */
int portWrappedTestSeed(const char* key, int value);

/* this file's (0 / -1: none yet) */
int portWrappedGameOvers(void);
/* the partner (party id 1-7) with the most battles and moves, and its count */
int portWrappedFavouritePartner(int* count);
/* the badge (its item id) worn in the most battles, and about how many */
int portWrappedTopBadge(int* battles);
/* the story boss (0 .. PORT_WRAPPED_BOSSES-1) tried the most times, its tries; and its unit kind (its name) */
int portWrappedTopBoss(int* tries);
int portWrappedBossKind(int boss);

/* --- the card and the curtain call (Aurora: curtain_call_aurora.c) --- */

/* the hooks, the map and the frames (postgame_extra_aurora.c) */
void portCurtainInit(void);
/* src/sdk/DEMOPad.c: while the curtain call or the card is up, its buttons, none for the game */
struct PADStatus;
void portCurtainPad(struct PADStatus* pads);
/* the curtain call again: from the field, the menu closed; 0 and why (English) when it can't now */
int portCurtainReplay(const char** why);
int portCurtainOpen(void); /* the file has seen the credits */
/* the Wrapped card: shown once the menu is closed, in the field; 0 and why when it can't now */
int portWrappedShow(const char** why);

#ifdef __cplusplus
}
#endif

#endif
