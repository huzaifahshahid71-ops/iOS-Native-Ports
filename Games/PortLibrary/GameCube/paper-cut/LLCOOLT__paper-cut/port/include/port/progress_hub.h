#ifndef PORT_PROGRESS_HUB_H
#define PORT_PROGRESS_HUB_H

#include "port/pause_forms.h"

/* The Journal's Progress book (a Lab: "progress_hub"; port/src/aurora/progress_hub_aurora.c), Aurora builds.
 *
 * One Journal entry, Progress (the Diamond Star on its banner), in the Scrapbook's place: the Tattle Log's book
 * with four tabs down its left edge, each a game item's icon and a word:
 *   Plaques    the achievements by group (Almost there first: the closest unearned ones), each with a bar or the
 *              day it was earned; secrets "???" until earned.
 *   Scrapbook  the Scrapbook's pictures (port/include/port/scrapbook.h), its chapter cards moved to Numbers.
 *   Numbers    the Records book first, one A deeper (port/include/port/stats.h; its entry folds in here), then
 *              Goombella's notes (a few facts from the lifetime stats) and the chapter cards (Adventure in numbers).
 *              The stick, L and R go round from the last entry to the first and back.
 *   This week  this_week.cpp's rows (the raid, the daily seed, the puzzle, the daily run) with their bests, the
 *              chosen one's details and boards on the right, and the streak. Only with that Lab on.
 * X and Y (or a click or tap on a tab) change the tab, L and R turn the pages, the stick moves, A chooses, B goes
 * back to the Journal's list. The help box speaks as Goombella.
 *
 * Draw and read only, but for This week's starts, which are the Modes form's own calls. Not in replays. */

#ifdef __cplusplus
extern "C" {
#endif

struct WindowWork;

/* the Lab on, a file played, not a replay: the Journal's entry 11 (the Scrapbook's) is the Progress book */
int portProgressHubOn(void);
void portProgressHubOpen(struct WindowWork* wp);
/* once a frame: 0 stay, -1 back to the entries, -2 the menu closed */
int portProgressHubMain(struct WindowWork* wp);
void portProgressHubDisp(struct WindowWork* wp, float x, float y);
/* its button in the Journal's list (pause_settings_aurora.c, beside the Scrapbook's) */
void portProgressHubButton(struct WindowWork* wp, float x, float y, int selected);
/* msgdrv.c: "pc_menu_progress..." (and the entry's "pc_menu_scrapbook" while the book stands in its place) */
const char* portProgressHubMsg(const char* tag);
/* tests (flows_pc.c "nrow:NAME"): the Numbers page's entry by its English name (Records, Goombella's_notes,
 * Chapter_1, Prologue, The_whole_adventure; any case, '_' for a space) or "last", on the left page while the list is
 * up and the entry in view: its middle in the pointer's units; 0 otherwise */
int portProgressNumRowAt(const char* name, float* gx, float* gy);
/* tests (flows_pc.c "ptab:NAME"): the book's tab by its English name (Plaques, Scrapbook, Numbers, This_week,
 * Recap; any case, '_' for a space) while the book is up: the middle of its hit, in the pointer's units; 0 otherwise */
int portProgressTabAt(const char* name, float* gx, float* gy);

/* --- the Scrapbook's side (scrapbook_aurora.c) --- */
/* in the book: the Scrapbook's leaves are its pictures only, and it draws no label of its own */
void portScrapbookHubMode(int on);
/* the chapter cards there are (Adventure in numbers): out the chapters (10: the whole adventure), in story order */
int portScrapbookCards(int* out, int max);
/* a card drawn on the book's page, its top left at (x, y), w across */
void portScrapbookCardDisp(int chapter, float x, float y, float w);
/* the Scrapbook's spread now, for the book's label: at (from 1; 0 none) of */
void portScrapbookSpread(int* at, int* of);

/* --- This week's side (port/settings/features/this_week.cpp) --- */
/* the Modes form's rows but its "Everything and the boards" (headings, and Play rows with their bests) */
int portThisWeekRows(PortPauseRow* out, int max);
/* a Play row chosen (its id): what to say (English), or NULL */
const char* portThisWeekAct(int id);
/* the chosen one's lines (game text): what it is, your best, its board's first places */
int portThisWeekDetail(int id, char (*out)[PORT_PAUSE_LINE], int max);
/* the boards fetched (once a while) */
void portThisWeekFetch(void);
/* the streak now (days in a row a day's challenge was started; one missed day a week forgiven), and its best */
int portThisWeekStreak(int* best);

#ifdef __cplusplus
}
#endif

#endif
