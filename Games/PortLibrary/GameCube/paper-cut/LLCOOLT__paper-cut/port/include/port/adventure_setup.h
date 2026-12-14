#ifndef PORT_ADVENTURE_SETUP_H
#define PORT_ADVENTURE_SETUP_H
/* Adventure setup (the 0.6.0 settings plan, section 3, step 1): the page a new file opens with, and the
 * chips on a file's card that say what it was started with.
 *
 * The page (port/src/aurora/adventure_setup_aurora.c) is shown by the file select when {A} is pressed on an empty
 * file, in the game's own windows (port/include/port/ui_kit.h): "New adventure - File N", with the gameplay presets
 * (Style), the Play as picks and Brothers mode (Hero), one tile each for the rules that make it another game (Twists)
 * and the Difficulty. Every tile IS its Settings row: found the way the Settings page finds it and changed through
 * the same setter (portPauseSettingsRowChange, a feature's own Start menu form, the presets' portPresetUse). No
 * setting changes scope here. "Begin" starts the file as {A} on it did before; {B} goes back to the
 * files. Skipped with $TTYD_ADVENTURE_SETUP=0, in a replay, and under an input script ($TTYD_INPUT) unless
 * $TTYD_ADVENTURE_SETUP=1.
 *
 * The chips: when a file is begun through the page, what it was started with is written into the file's own block
 * (port/include/port/cardsave_pc.h; port/settings/features/save_files.cpp: the lines adv_style, adv_hero,
 * adv_twists, adv_diff) with its first save, kept by every later save and by a copy. Both file selects draw up to
 * four of them on the file's card; a file with no record shows none. */
#ifdef __cplusplus
extern "C" {
#endif

/* --- the page (adventure_setup_aurora.c; nothing on the headless build) --- */

/* The file select, {A} on the empty file slot (0-3): 1 when the page opened (the file select then waits for it),
 * 0 when it is skipped (the file starts as before). Prints "[s3] adventure: page shown for file N". */
int portAdventureSetupOpen(int slot);
/* Each frame of the file select's own menu, with its buttons (PAD_BUTTON_*) and stick (DEMO_STICK_*) of the frame:
 * 0 not up; 1 up (it took the frame's input); 2 Begin was pressed: the file starts now, as {A} on it
 * did before the page; 4 closed with {B}: back to the files. */
int portAdventureSetup(unsigned trg, unsigned dir);
/* 1 while the page is up (the file select's own cursor and pointer wait) */
int portAdventureSetupUp(void);
/* The new file was not started after all (its way in or its name entry backed out of): the record waiting for its
 * first save is dropped. */
void portAdventureSetupForget(void);
/* tests ("dev click|finger arow:NAME", port/src/common/flows_pc.c): the middle of the tile whose English name is
 * NAME ("Luigi", "Hardcore", "Begin"; any case, its "..." optional) in the 2D units; 1 when the page
 * is up and has it */
int portAdventureTileAt(const char* name, float* gx, float* gy);

/* --- the chips --- */

/* A file's chips ("Luigi", "Remake rules", "Randomizer 7F3A", "Hardcore") for slot 0-3, in the menu language
 * (UTF-8): up to max (at most 4) into out, returns how many; 0 for a file with no record. Read from the running
 * game's card, or from the card file itself before the game starts (the launcher). The texts stay valid until the
 * next call for the same slot. (port/settings/features/save_files.cpp) */
int portAdventureChips(int slot, const char** out, int max);
/* the same in parts, for the game's font: each chip's English name ("Luigi", "Randomizer": translated where it is
 * drawn, a hero's with portTrGameNoPlayAs) and what follows the name as it is (a seed; "" for none). shown, names
 * and rests may each be NULL. */
int portAdventureChipParts(int slot, const char** shown, const char** names, const char** rests, int max);
/* The record for slot's next first save: lines "adv_<key>=<value>\n" (English values; at most 240 bytes), or NULL
 * or "" to drop it. (save_files.cpp) */
void portAdventureRecord(int slot, const char* lines);
/* The randomizer's settings (the built-in one's, and with it the daily seed's) are not the ones this run started
 * with: a new file begun now would play by the old ones. (save_files.cpp) */
int portAdventureRandoPending(void);
/* A file's chips drawn on its card in the game's 2D units, inside a CAMERA_2D drawing: one line of small labels
 * centred on cx, its top at top, at most w wide; dim for a card that is not the chosen one. Returns how many.
 * (adventure_setup_aurora.c) */
int portAdventureChipsDraw(int slot, float cx, float top, float w, int dim);
/* The remake look's card (port/src/aurora/remake_fileselect_aurora.c): the chips under its last line (the card's
 * middle cx, cy; k game units a remake unit, as portRemakeFileSelectCard's) */
int portRemakeFileSelectChips(int slot, float cx, float cy, float k, int dim);

#ifdef __cplusplus
}
#endif
#endif
