#ifndef PORT_BOARDS_H
#define PORT_BOARDS_H
/* Leaderboards backed by replays (docs/LEADERBOARDS.md): boss rush and Pit of
 * 100 Trials times on the relay, each with the replay that made it.
 *
 * - A run is a replay (port/include/port/replay.h) recorded for a board: the
 *   game starts again from where the player is, the run is armed at start-up
 *   (a boss rush starts at once, as the Modes tab's would; a Pit run's clock
 *   starts on entering floor 1), and its time is the frames from its start to
 *   its end (the boss rush won; floor 100 reached). The recording is saved
 *   then, with a MODE trailer: the board and the frames.
 * - The run's clock (port/src/aurora/board_run_aurora.c) only reads the game;
 *   the one thing a run changes, the boss rush's start, is asked for at
 *   start-up in the recording and its playback alike, so it happens on the
 *   same frame in both: the playback plays out the same.
 * - Checked by re-simulating: a run goes on a board only after this game
 *   played its replay back and the run ended on the same frame; each game
 *   that plays an entry back tells the relay whether it did too (the board
 *   shows how many checked it). port/settings/features/boards.cpp.
 *
 * None of it is on online co-op's path: replays are off during online play. */

#ifdef __cplusplus
extern "C" {
#endif

/* PORT_BOARD_ROGUE: the roguelike's daily run (docs/ROGUELIKE.md), a board a day ("rogue-<the day's code>"). Its
   "frames" are a score that ranks the deepest floor first, then the fastest: (31 - floor) << 26 | frames (a run
   that ends, won or lost, is done; one left isn't), so the board's ordering and its checks (the same frames)
   are the other boards' own. portBoardScore splits it. */
/* PORT_BOARD_PIT1000: the Pit of 1000's deepest floor (docs/PIT_OF_1000.md), one board ("pit1000"), every run on
   the same floors (PIT1000_BOARD_SEED) from floor 1. Its score ranks the deepest floor first, then the fastest:
   (1001 - floor) << 21 | frames (frames past 2^21, about 9.7 hours, count as that), done however the run ends. */
/* PORT_BOARD_RUSH2_*: Boss Rush 2.0 (port/include/port/boss_rush2.h) at each tier, from the start: Normal with the
   mid-game loadout, Hard and Expert with the late game's */
enum {
    PORT_BOARD_RUSH_MID,
    PORT_BOARD_RUSH_LATE,
    PORT_BOARD_PIT,
    PORT_BOARD_ROGUE,
    PORT_BOARD_PIT1000,
    PORT_BOARD_RUSH2_NORMAL,
    PORT_BOARD_RUSH2_HARD,
    PORT_BOARD_RUSH2_EXPERT,
    /* chapter select's chapters 1-8 on the Stage kit (the Playbill, Lab chapters2; the setting "chapter_boards",
       port/include/port/side_jobs.h), from the title card to the chapter's end: the run starts the chapter at
       once, its frames are the chapter's */
    PORT_BOARD_CHAPTER_1,
    PORT_BOARD_CHAPTER_8 = PORT_BOARD_CHAPTER_1 + 7,
    PORT_BOARD_COUNT
};
/* a chapter board's chapter (1-8), or 0 */
static inline int portBoardChapter(int board) {
    return board >= PORT_BOARD_CHAPTER_1 && board <= PORT_BOARD_CHAPTER_8 ? board - PORT_BOARD_CHAPTER_1 + 1 : 0;
}
#define PORT_BOARD_SCORE_SHIFT 26
#define PORT_BOARD_PIT1000_SHIFT 21
/* a rogue board's score: 1 and its floor and frames; 0 for a time (the other boards') */
static inline int portBoardScore(unsigned score, int* floor, unsigned* frames) {
    if (score < (1u << PORT_BOARD_SCORE_SHIFT)) {
        return 0;
    }
    *floor = 31 - (int)(score >> PORT_BOARD_SCORE_SHIFT);
    *frames = score & ((1u << PORT_BOARD_SCORE_SHIFT) - 1u);
    return 1;
}
/* board's score: 1 and its floor and frames (the rogue and Pit of 1000 boards'); 0 for a time */
static inline int portBoardScoreOf(int board, unsigned score, int* floor, unsigned* frames) {
    if (board == PORT_BOARD_PIT1000) {
        if (score < (1u << PORT_BOARD_PIT1000_SHIFT)) {
            return 0;
        }
        *floor = 1001 - (int)(score >> PORT_BOARD_PIT1000_SHIFT);
        *frames = score & ((1u << PORT_BOARD_PIT1000_SHIFT) - 1u);
        return 1;
    }
    return portBoardScore(score, floor, frames);
}
/* the Pit of 1000 board's score for a run that reached floor (1..1000) in frames */
static inline unsigned portBoardPit1000Score(int floor, unsigned frames) {
    const unsigned most = (1u << PORT_BOARD_PIT1000_SHIFT) - 1u;
    floor = floor < 1 ? 1 : floor > 1000 ? 1000 : floor;
    return ((unsigned)(1001 - floor) << PORT_BOARD_PIT1000_SHIFT) | (frames < most ? frames : most);
}

/* the board's relay name ("bossrush-mid", ...; the rogue board's: the day's, by the lockstep day, so a replay
   played back names its recording's day) and its English title */
const char* portBoardKey(int board);
const char* portBoardTitle(int board);

/* The Playbill's "Race the best ghost" (boards.cpp): the board's first run fetched with its replay, then raced
   (a ghost race of it, as the Leaderboards page's); 0 and why (English) when it can't start */
int portBoardsRaceBest(int board, const char** why);
/* the last word on a race or a watch that couldn't happen (English), or NULL */
const char* portBoardsRaceSaid(void);

/* --- the run's clock (board_run_aurora.c) --- */

enum { PORT_BOARD_RUN_NONE, PORT_BOARD_RUN_ARMED, PORT_BOARD_RUN_RUNNING, PORT_BOARD_RUN_DONE, PORT_BOARD_RUN_FAILED };

/* At start-up (the recording's or playback's): this run is for board. */
void portBoardRunArm(int board);
/* src/system.c, each frame. */
void portBoardRunFrame(void);
/* the state, the board, and the run's frames so far (its time once done) */
int portBoardRunState(void);
int portBoardRunBoard(void);
unsigned portBoardRunFrames(void);

#ifdef __cplusplus
}
#endif

#endif
