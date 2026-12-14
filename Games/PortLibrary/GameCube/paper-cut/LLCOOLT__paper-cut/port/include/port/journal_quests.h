#ifndef PORT_JOURNAL_QUESTS_H
#define PORT_JOURNAL_QUESTS_H

/* Map pins and the quest log, in the Start menu's Journal (port/src/aurora/journal_quests_aurora.c), Aurora:
 *
 * - Map pins: on the Journal's map, Y (or a click or tap on the "{Y} Pin" hint; X there is fast travel's) puts a numbered pin where the
 *   glove points, or takes away the pin under it; up to PORT_PIN_MAX a file, kept beside the save (never in it:
 *   <user>/practice/journal_<us|jp|eu>_file<N>.txt). Each pin is named after the nearest place on the map.
 * - Quests: a Journal entry of its own, after the game's: where the story goes next, the Trouble taken, the
 *   Troubles not solved yet and the map's pins, in one book; L and R (or the stick) turn its pages.
 *
 * Draw and read only: nothing of the game's state changes. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_PIN_MAX 12

struct WindowWork;

/* --- map pins (win_log.c's map, state 10) --- */
/* Y pressed (X is fast travel's special places) or the hint tapped at the glove's place (px, py: the map's place units, tubuDt's) with the
 * nearest place's map name (tubuDt's, NULL none): a pin added, or the one there taken away. */
void portJournalPinToggle(float px, float py, const char* nearMap);
/* the map's pins drawn, its place units' origin at (mx, my) on the screen */
void portJournalPinsDisp(float mx, float my);
/* Troubles on the map (port/include/port/troubles_more.h): each Trouble held, a paper note with its number at each of
 * its places (under the pins), the map's units' origin at (mx, my); and win_log.c's place dot (the map's units,
 * the remake's map's where that is on), 0 while the place isn't shown yet */
void portJournalTroubleNotesDisp(float mx, float my);
int portJournalAreaDot(const char* area, float* x, float* y);
/* the Troubles held with a note at a map place (its 3-letter area): their numbers and clients, a message tag for
 * the help box while the glove is on the place; NULL none */
const char* portJournalTroubleHelp(const char* area);
/* the hint over the map panel at (x, y) the panel's middle; a click or tap on it this frame */
void portJournalPinHint(float x, float y);
/* the pin's button on the map: always PAD_BUTTON_Y (X is fast travel's special places) */
int portJournalPinButton(void);
int portJournalPinHintTapped(float x, float y);
/* 1 while (gx, gy), the pointer, is on the hint of the panel at (x, y): the mouse on its way to click it leaves the
 * glove where it was, or a click on the hint pinned the hint's own place (grad_quests_mouse) */
int portJournalPinHintUnder(float x, float y, float gx, float gy);
/* tests (flows_pc.c's "hint:pin", "book:left|right"): the Pin hint's middle while the map reads it, a Quests book
 * page's middle while the book is drawn (side 0 left, 1 right), in the game's units as their taps read them */
int portJournalPinHintAt(float* gx, float* gy);
int portQuestBookPageAt(int side, float* gx, float* gy);
/* each map frame: 1 while a pin's change is still to be said (the help box's "pc_menu_quests_pin") */
int portJournalPinSaying(void);
/* The pins are the save file's, not the slot's: the pins file is stamped with the save file's id (its Paper Cut
 * block's, cardsave_pc.h), and pins stamped for another save (the slot's file deleted, copied over, put back from
 * a backup or the library) or found under a new game are dropped as the file is read.
 * practice_pc.c, a file loaded (the file select's new game or continue, a warp): read again before use.
 * cardmgr.c's cardWrite, after the save's id is set: the pins stamped with it (a first save gives it). */
void portJournalPinsFileLoaded(void);
void portJournalPinsSaved(int slot);

/* --- the Quests entry (win_log.c: menu id 9, state 23) --- */
int portQuestJournalEntry(void);
void portQuestJournalOpen(struct WindowWork* wp);
int portQuestJournalMain(struct WindowWork* wp);
void portQuestJournalDisp(struct WindowWork* wp, float x, float y);
/* its button in the Journal's list (port/src/aurora/pause_settings_aurora.c, as the Tracker's) */
void portQuestJournalButton(struct WindowWork* wp, float x, float y, int selected);
/* msgdrv.c: "pc_menu_quests..." tags, the help box's text */
const char* portQuestJournalMsg(const char* tag);

#ifdef __cplusplus
}
#endif

#endif
