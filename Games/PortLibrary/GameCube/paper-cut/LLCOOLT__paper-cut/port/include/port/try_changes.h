#ifndef PORT_TRY_CHANGES_H
#define PORT_TRY_CHANGES_H
/* Try changes (Settings > Display > Try changes, try_changes, on by default; Experimental): see a change before
 * keeping it. A change to how the game looks or sounds (a Display, Graphics or Audio row) made in the Start menu or
 * on the settings page over the game is played with once the menu closes: five seconds, then at a quiet moment one
 * card asks "Keep the change to <setting>?" with Keep, Undo and Don't ask again (port/include/port/ask_card.h). A
 * setting used at start can't be tried now: its row already says "next start", and it is left out. On the full page
 * a row changed since the page opened has a Try it button, which closes the page to show it.
 *
 * The values are taken as a menu opens and compared as it closes (port/src/aurora/try_changes_aurora.c). Never
 * online or in a replay. "[try] ..." lines in the log. */
#ifdef __cplusplus
extern "C" {
#endif

/* the full page's row for this value has a Try it now: the page is over a game and the value changed since the
 * menu opened */
int portTryChangesOffered(const int* value);

#ifdef __cplusplus
}
#endif

#endif
