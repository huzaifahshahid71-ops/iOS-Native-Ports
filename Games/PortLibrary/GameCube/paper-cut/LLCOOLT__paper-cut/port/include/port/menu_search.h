#ifndef PORT_MENU_SEARCH_H
#define PORT_MENU_SEARCH_H

/* Find in the Start menu's Items and Badges lists (port/src/aurora/menu_search_aurora.c), Aurora only: Y on
 * the Items or Badges page (or a click or tap on its "{Y} Find" hint) opens a page of its own over the list:
 *
 *   Find    the letters a name has (A types them on the text page, port/include/port/pause_forms.h: the
 *           stick and A, a tap, or the keyboard); left and right pick a first letter at once
 *   Show    a filter (badges: all, worn, not worn, fits your BP; items: all, heals HP, heals FP, usable here)
 *   then the matches, the list's own order: A on a badge wears it or takes it off (BP checked, as the list's
 *   A); A on an item goes to it in the list. B goes back to the list with its cursor on the match chosen.
 *
 * Names are matched in the game's language, letters with or without their accents. */
#include "port/pause_forms.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_SEARCH_BADGES = 0, PORT_SEARCH_ITEMS = 1, PORT_SEARCH_KEY_ITEMS = 2 };

/* opened with portPauseOpenPage(&gPortMenuSearch, PORT_SEARCH_*) */
extern const PortPausePage gPortMenuSearch;
/* After it closed: the list place (the list's own index) of the match it was on, or -1 (none chosen); once. */
int portMenuSearchTake(void);
/* the Important Items list (win_item.c's), before opening the page on PORT_SEARCH_KEY_ITEMS */
void portMenuSearchKeys(const short* list, int count);
/* the hint under the list, at the page's (xo, yo) and the hint's own offset; a click or tap on it this frame */
void portMenuSearchHint(float xo, float yo, float dx, float dy);
/* the same in white letters (the remake's pages: on their dark foot bar, beside the sort hint) */
void portMenuSearchHintLight(float xo, float yo, float dx, float dy);
int portMenuSearchHintTapped(float dx, float dy);
/* tests (flows_pc.c's "hint:find", "prow:NAME"): the hint's middle as its tap last read it, in the game's units
 * (0 when no list asked within the last frames); the open page's row "Find", "Show" or a match ("1" the first in
 * view) */
int portMenuSearchHintAt(float* gx, float* gy);
int portMenuSearchRowAt(const char* want, float* gx, float* gy);

#ifdef __cplusplus
}
#endif

#endif
