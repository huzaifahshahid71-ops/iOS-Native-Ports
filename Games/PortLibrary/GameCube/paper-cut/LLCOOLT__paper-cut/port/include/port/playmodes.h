#ifndef PORT_PLAYMODES_H
#define PORT_PLAYMODES_H

/* Play and challenge modes over the story (docs/MODES.md), each off until
 * started or turned on, so the normal game is unchanged (and online co-op's
 * fingerprints with it):
 *
 * - Chapter select (port/src/aurora/chapters_aurora.c): once a file has
 *   finished the game, any chapter's story played again with the file's
 *   Mario; the file's story is put back as it was when the chapter ends.
 *
 * - Remix modes (port/src/aurora/remix_aurora.c), settings that change play:
 *   "remix_enemies" (each field enemy's fight drawn from its area's, by
 *   "remix_seed"), "remix_badge_draft" (three badges to choose from at each
 *   chapter's title card) and "hardcore_next" (the next new file has one
 *   life; its Game Over ends it for good and saves a run being recorded as
 *   a replay, a ghost to race).
 *
 * The game side runs on the game's frame (a marioStMain hook); the settings
 * page (port/settings/features/play_modes.cpp) asks for things through these
 * calls, which are safe from its thread. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- chapter select ------------------------------------------------------ */

#define PORT_CHAPTERS 8

/* The file has finished the game (the story's back in Rogueport after the credits). */
int portChapterSelectUnlocked(void);
/* Starts chapter 1-8 from its title card; 0 and why when it can't now. */
int portChapterStart(int chapter, const char** why);
/* The chapter being played again (1-8), or 0. */
int portChapterActive(void);
/* Ends the replay now: the file's story as it was, Mario back in the room it started from. */
void portChapterAbandon(void);
/* The last replay's end, for the page: the chapter (0 none) and its time in ms;
 * a different count each time one ends. */
int portChapterLastResult(int* chapter, unsigned long long* ms);
/* Milliseconds into the replay now. */
unsigned long long portChapterElapsed(void);

/* --- chapter select v2, the Playbill (the Lab "chapters2"; off: the calls above as they were) --- */

#define PORT_CHAPTER_KIT_FILE 0  /* this file's Mario: his level, badges, items */
#define PORT_CHAPTER_KIT_STAGE 1 /* the Stage kit: the chapter's fixed kit, the pouch put back after */
#define PORT_CHAPTER_KITS 2
#define PORT_CHAPTER_SPLITS 5
#define PORT_CHAPTER_STAMPS 6 /* curtain call, Star Pieces, Shine Sprites, no Game Over, Stage kit, encore */

/* The Lab is on: the Start menu's Chapter select is the Playbill. */
int portChapterV2(void);
/* The kit the next start uses (the Playbill's Kit row), and sets it. */
int portChapterKit(void);
void portChapterSetKit(int kit);
/* the Stage kit's Mario, partners, boots and hammer for chapter c (1..8): what a first playthrough has at its
 * start (tests: spm_bosses_aurora.c's $TTYD_SPMB_TEST fights at the boss's own point); out: its level */
int portChapterStageKitFor(int chapter);
/* The running replay is a v2 one: its kit, game frames into it (60 a second). */
int portChapterV2Active(int* kit, unsigned* frames);
/* The last split reached: its count (a different one each split), its index in the chapter's splits, its time
 * against the best run's (frames; INT_MIN when there is no best yet). */
unsigned portChapterSplitSerial(int* index, int* delta);
/* the Replay clock setting: 1 shown over a replay (default), 0 hidden (it counts either way) */
int portChapterClockShown(void);
/* A chapter's split i (0-4): its name (English), or NULL past the last. */
const char* portChapterSplitName(int chapter, int i);
/* The Playbill's page for chapter 1-8 over the Start menu's Settings tab. */
void portChapterOpenPlaybill(int chapter);
/* the page's rows for tests ("dev click prow:Kit"): Kit, Start, Next, Previous; 0 when the page isn't up */
int portChapterPlaybillRowAt(const char* name, float* gx, float* gy);
/* A chapter's stamps (bit i: PORT_CHAPTER_STAMPS' order) and its best time on a kit (frames, 0 none). */
unsigned portChapterStamps(int chapter);
unsigned portChapterBest(int chapter, int kit);
/* game frames as h:mm:ss.cc */
void portChapterClock(unsigned frames, char* out, size_t size);

/* The last v2 replay's end: count a different one each end. */
typedef struct PortChapterResult {
    unsigned count;
    int chapter, kit, done; /* done 0: left */
    unsigned frames, best;  /* best: the best before this run (0 none) */
    int newBest;
    unsigned splits[PORT_CHAPTER_SPLITS];
    int splitN;
    int pieces, piecesTotal, shines, shinesTotal, battles, gameOvers;
    unsigned newStamps, stamps;
    int resumed; /* a save loaded during it: no records */
} PortChapterResult;
const PortChapterResult* portChapterResult(void);

/* --- remix modes --------------------------------------------------------- */

/* The remix settings declared (the page and the game call it). */
void portRemixDeclare(void);
/* A hardcore (one-life) file is in play: no Retry on Game Over, no save state loads. */
int portHardcoreActive(void);
/* The remix's badge draft is up (save states refused meanwhile). */
int portRemixDrafting(void);
/* tests: where the draft's badge choice (0-2, -1 the last) is, in the 2D units; 0 when the draft isn't up */
int portRemixDraftChoiceAt(int choice, float* gx, float* gy);

/* --- trick practice (port/src/aurora/tricks_aurora.c) --------------------- */

/* The set-ups: the built-in rooms first, then <user>/tricks.txt's spots. */
int portTrickCount(void);
const char* portTrickName(int i);
int portTrickBuiltin(int i);
void portTricksReload(void);
/* Warps to set-up i; 0 and why when it can't now. */
int portTrickWarp(int i, const char** why);
/* Keeps where Mario is (the room, the story, his place) as a spot named name. */
int portTrickSaveHere(const char* name, const char** why);

/* --- ghost races (port/src/aurora/ghost_aurora.c) ------------------------ */

/* The recording's ghost track as the replay file's last section (its size; 0
 * none); with out NULL or too small, only the size. */
size_t portGhostBlob(unsigned char* out, size_t room);
/* A replay file's rest after its checks holds a ghost track. */
int portGhostHasTrack(const unsigned char* data, size_t size);
/* A race against that track begins (from the start of the program); 0: not one. */
int portGhostRaceBegin(const unsigned char* data, size_t size, const char* name);
int portGhostRacing(void);
const char* portGhostRaceName(void);
double portGhostRaceSeconds(void);
/* The player's time in the room just entered minus the ghost's (seconds);
 * returns a count that changes with each room matched. */
int portGhostDelta(float* seconds);
/* The rooms matched so far this race (the splits), and whether the ghost's run has ended (its track's last
 * sample passed) with its length in seconds. */
int portGhostSplits(void);
int portGhostDone(double* seconds);
/* The finish: the player has reached the ghost's last room (the room its run ends in). 1 then, with the player's
 * time there (seconds) and the split there against the ghost's; 0 before. */
int portGhostFinished(double* seconds, float* delta);
/* A playback of a replay without a ghost track: its Mario kept as it plays, as a recording keeps him, so a
 * replay from before ghost tracks (or a leaderboard run sent without one) can be raced once it has been
 * watched to its end (replay.cpp keeps it beside the file, <file>.ghost). portGhostBlob gives it. */
void portGhostMakeFromPlayback(int on);
/* Ghosts are drawn as paper silhouettes, the game's Mario multiplied down to one flat tone: */
#define PORT_GHOST_INK 0    /* a replay's ghost, a time trial's best */
#define PORT_GHOST_PENCIL 1 /* a time trial's last run */
#define PORT_GHOST_GOLD 2   /* a time trial's par run */
/* A time trial (port/include/port/courses.h): from now, the run is kept as a ghost track (portGhostCourseBlob
 * gives it) and race (a track, or NULL) is drawn beside it in tone; 1 when a ghost is raced. Again to restart. */
int portGhostCourseBegin(const unsigned char* race, size_t size, int tone);
void portGhostCourseEnd(void);
size_t portGhostCourseBlob(unsigned char* out, size_t room);

/* --- the Pit of 100 Trials in co-op (port/src/aurora/pit_coop_aurora.c) --- */

/* The file has found the Pit (or is past chapter 2). */
int portPitCoopUnlocked(void);
/* A run from the Pit's first floor, the second player on the partner; 0 and why when it can't now. */
int portPitCoopStart(const char** why);
/* online (the host's Pit together, statesync_modes_pc.inc): the same run, without the second player */
int portPitCoopStartOnline(const char** why);
void portPitCoopStop(void);
int portPitCoopActive(void);
int portPitCoopFloor(void); /* 1-100 */
unsigned long long portPitCoopElapsed(void);
/* The last run's end (floor reached, ms); a count that changes as each ends. */
int portPitCoopResult(int* floor, unsigned long long* ms);
/* The deepest floor and the best time to the bottom (0: none). */
int portPitCoopBest(int* floor, unsigned long long* ms);
/* Autosave on (port/src/common/autosave_pc.c), each frame: a run's new deepest floor kept at once; 1 when it
 * was written now. */
int portPitCoopAutosave(void);

/* The game side, each frame (playmodes_aurora.c's marioStMain hook), and its hooks. */
void portChaptersFrame(void);
void portRemixFrame(void);
void portTricksFrame(void);
void portGhostFrame(void);
void portPitCoopFrame(void);
void portRemixInit(void);

/* Once, from the maps' registration (mods.cpp, after modes_aurora.c's). */
void portPlayModesInit(void);

#ifdef __cplusplus
}
#endif

#endif
