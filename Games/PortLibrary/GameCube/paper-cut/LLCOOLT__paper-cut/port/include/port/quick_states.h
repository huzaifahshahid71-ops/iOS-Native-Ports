#ifndef PORT_QUICK_STATES_H
#define PORT_QUICK_STATES_H

/* Quick states (Settings > Tools > Practice states > Quick states, off by default; port/settings/features/
 * quick_states.cpp, the game's side port/src/aurora/quick_states_aurora.c): with it on, the Start menu's
 * Settings home has "Save state" and "Load state" keys on its quick row. Each opens a page of the quick slots,
 * each slot with the room it was saved in and the time; A saves there or loads it (a full slot asks first, a load
 * always asks: what was played since is lost). The slots are the save states' first three (port/include/port/
 * savestate.h), so the full page's Save states list shows them too, and F5 and F8 work on slot 1 as before; two
 * actions of their own (Controls > Bindings, none bound by default) save to and load the slot used last.
 *
 * The whole game in memory, for this run: nothing is written to the memory card. A state is taken or put back
 * once the Start menu has closed. A load counts as practice (port/include/port/practice.h): no achievements, no
 * autosave and no quick resume until a file is loaded again, so a state never reaches the save file but through
 * the game's own Save Block. Not online, in a replay or on the second screen's menu (the keys aren't there); not in
 * an Archipelago game, a time trial, a run for the leaderboards or while a mode runs, and no loads on a hardcore
 * file (the keys are there, the page greys its slots and says why). */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_QUICK_STATE_SLOTS 3

/* The setting (quick_states) is on, and the keys belong in this Start menu now. */
int portQuickStatesShown(void);
/* Why a quick save (load 0) or load can't be done now (English, a constant), or NULL. */
const char* portQuickStatesRefusal(int load);
/* A slot (0-2) holds a state: its place (the game's encoding, for its font) and the time it was saved ("14:32"). */
int portQuickStateSlot(int slot, char* place, int placeSize, char* when, int whenSize);
/* The slot saved to or loaded last (0 at first): the bindings' slot. */
int portQuickStateLast(void);
/* From the Start menu: the save or load, done once the menu has closed and the game is back in the field. */
void portQuickStateAsk(int slot, int load);
/* From a binding: done at the end of this frame (the save states' own rules: in the field or a battle). */
void portQuickStateNow(int slot, int load);
/* savestate_aurora.c: each frame, before a request is taken; and a save state's request done (ok) or refused. */
void portQuickStatesFrame(void);
void portQuickStateDone(int slot, int load, int ok);
/* The Start menu's page of the slots (port/include/port/pause_forms.h), to save (load 0) or to load. */
void portQuickStatesPageOpen(int load);
/* Tests (port/src/common/flows_pc.c's "prow:"): the page's slot row "Slot 1".. at (gx, gy); 0 not shown. */
int portQuickStatesRowAt(const char* want, float* gx, float* gy);
struct PortPausePage;
extern const struct PortPausePage gPortQuickStatesPage;

#ifdef __cplusplus
}
#endif

#endif
