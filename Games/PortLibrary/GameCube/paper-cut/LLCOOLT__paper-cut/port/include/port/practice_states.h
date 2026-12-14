#ifndef PORT_PRACTICE_STATES_H
#define PORT_PRACTICE_STATES_H

/* The practice state library (the Practice tab's "Practice states", port/settings/features/practice_states.cpp;
 * the game's side port/src/aurora/practice_states_aurora.c): named states, one per trick, in folders, kept in
 * the user folder (practice_states/<game id>/<folder>/<name>.ttydstate) across runs, exported and imported as
 * files.
 *
 * A save state holds this run's memory, pointers and all (savestate_aurora.c), so it can't be written out and
 * read back by another run. Each library state is two things:
 * - the exact state, in one of the save states' library slots (PORT_SAVE_STATE_LIBRARY): for this run, the
 *   newest few; loading one of those is a save state's load, mid-battle and all;
 * - its portable part, in the file: a save made as quick resume makes one (portCardSnapshot: the story, the
 *   pouch, the party, the map and where Mario stands), only in the field with Mario in control. Loading a state
 *   whose exact copy is gone (another run, an imported file) loads that save through the save warp (file 4 of
 *   the card, never the player's 1-3) and puts Mario back where he stood. A state taken in a battle or a scene
 *   has no portable part: this run only.
 * Like save states: never online (or in a co-op guest's host world), never in a replay, no loads on a hardcore
 * file. Loading counts as practice: no achievements until a file is loaded again. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_PSTATE_NAME 48 /* a name or a folder's, bytes with the end */

/* From the settings page (any thread): a state saved now under folder/name (replacing one of that name), or
 * one loaded. 0 and why (English) when it can't be asked now; the result comes in portPracticeStateStatus. */
int portPracticeStateSave(const char* folder, const char* name, const char** why);
int portPracticeStateLoad(const char* folder, const char* name, const char** why);
/* The last result (in the menu language), for a few seconds; NULL when none. */
const char* portPracticeStateStatus(void);
/* Bumped whenever the game's side writes a file (the page lists the folder again). */
unsigned portPracticeStatesChanged(void);
/* The state's exact copy is still held this run (its id from the file). */
int portPracticeStateHeld(const char* id);
/* The library's folder for this game ("<user>/practice_states/<game id>"), made if missing. */
const char* portPracticeStatesDir(void);
/* Saves and loads aren't possible now at all (online, a replay): why (English), else NULL. */
const char* portPracticeStatesRefusal(void);

/* The game's side (savestate_aurora.c): between frames, before a save state's request is taken; and a library
 * slot's save or load done (ok) or not, the game still held. */
void portPracticeStatesFrame(void);
void portPracticeStateDone(int libSlot, int load, int ok);

/* The file's layout (a GCI as the save warps read one, then the library's lines): the game id at 0, the card's
 * file header (unused), the save (all zero without a portable part), then "PCSTATE 1\n" and key=value lines. */
#define PORT_PSTATE_MAGIC "PCSTATE 1\n"

#ifdef __cplusplus
}
#endif

#endif
