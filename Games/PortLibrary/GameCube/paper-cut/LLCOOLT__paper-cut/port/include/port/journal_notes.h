#ifndef PORT_JOURNAL_NOTES_H
#define PORT_JOURNAL_NOTES_H

/* The Journal's Notes book and the Tattle Log's other logs (port/src/aurora/journal_notes_aurora.c), Aurora builds.
 *
 * From 0.6.0 the Journal lists eight books: the game's five, then Progress, Notes and Photos. Notes is one page of
 * rows in the Tattle Log's book, each a thing that had a Journal entry, a key or a Settings row of its own:
 *   Quests         the Quests book (port/include/port/journal_quests.h), run and drawn in here
 *   Where next?    what Y on the Journal's tab says (port/include/port/journal_hint.h), in the help box
 *   Tracker        the randomizer's Tracker (port/include/port/rando_tracker.h), run and drawn in here
 *   Paper notes    the switch: the key "paper_notes", as Settings > Multiplayer's row sets it
 *   Your notes...  the Paper notes page (port/include/port/pause_notes.h), run and drawn in here
 *   Message log    the Start menu's Message log page (Settings > Accessibility's form's row)
 *   Jukebox        the Jukebox's rows (Settings' "Tracks" form), run and drawn in here
 * Every row is always there: one that can't be used now is grey and says why. Up and down move, A (a click on the
 * chosen row, a second tap) chooses, left and right change the switch, B goes back, Start closes the menu.
 * Each action prints a "[s3] journal: ..." line.
 *
 * The Tattle Log's other logs: a strip of keys on the Tattle Log's page, "This game | Paper Mario 64 | Card
 * players", each there when its book is (portPm64JournalEntry, portCardsJournalEntry); none when it would be
 * "This game" alone. X and Y step through them, a click or tap picks one; win_log.c opens the book in the Tattle
 * Log's place and B there comes back to it. */

#ifdef __cplusplus
extern "C" {
#endif

struct WindowWork;

/* 1 while the Journal's own books (Progress, Notes, Photos) are listed: the setting "journal_books" */
int portJournalBooksOn(void);

/* --- the Notes book (win_log.c: menu id 13, state 23) --- */
int portJournalNotesEntry(void);
void portJournalNotesOpen(struct WindowWork* wp);
/* once a frame: 0 stay, -1 back to the Journal's list, -2 the menu closed */
int portJournalNotesMain(struct WindowWork* wp);
void portJournalNotesDisp(struct WindowWork* wp, float x, float y);
/* 1 while it shows a page as wide as the Journal's sheet (Your notes..., the Message log): win_log.c draws no entry
 * button over it */
int portJournalNotesFullPage(void);
/* tests (flows_pc.c's "book:left|right", after the Quests and Card players books): the Notes book's page middle
 * while its list is up (side 0 the rows, 1 the right page: a click there is the chosen row's A) */
int portJournalNotesPageAt(int side, float* gx, float* gy);
/* the Journal closed under it (winLogExit): what it has open is closed */
void portJournalNotesClose(void);
/* msgSearch (through portProgressHubMsg, progress_hub_aurora.c): "pc_menu_notes..." or NULL */
const char* portJournalNotesMsg(const char* tag);

/* --- the Tattle Log's other logs --- */
enum { PORT_SISTER_GAME, PORT_SISTER_PM64, PORT_SISTER_CARDS, PORT_SISTERS };
/* 1 when the strip shows (a second log is there) */
int portJournalSistersShown(void);
/* once a frame on the page of log cur: the log chosen now (PORT_SISTER_*), or -1. X and Y, a click, a tap */
int portJournalSistersMain(struct WindowWork* wp, int cur);
/* the strip at the Journal's (x, y): down the book's left edge, or (foot not NULL: the remake look's Tattle Log)
 * along the book's foot from foot[0] to foot[1], its middle at foot[2] */
void portJournalSistersDisp(struct WindowWork* wp, float x, float y, int cur, const float* foot);

/* --- the story recap's switch (the Progress book's Recap page): the keys "recap_on" and "recap_days", as Settings'
 * "Story recap" row sets them --- */
/* the choice now: 0 Off, 1-5 after 1, 3, 7, 14, 30 days; its name (English) */
int portJournalRecapChoice(void);
const char* portJournalRecapChoiceName(int choice);
/* a step left (-1) or right (1), kept and saved; the choice then */
int portJournalRecapStep(int dir);

#ifdef __cplusplus
}
#endif

#endif
