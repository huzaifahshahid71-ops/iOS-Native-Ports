#ifndef PORT_SETTINGS_SEARCH_H
#define PORT_SETTINGS_SEARCH_H

/* The Start menu's search (Settings Plan 2, G1; port/settings/settings_search.inc): every Start menu row whose
 * setting matches query's words (the full page's matching: names, notes, keywords, the old places' names), in the
 * tabs' order, each once; group: the page it is on (its English name). */
#include "port/settings.h"

#ifdef __cplusplus
extern "C" {
#endif

int portSettingsSearchRows(const char* query, PortSettingsPageRow* out, int max);

/* Go there from a form's row (Settings Plan 2, G5: Your games' checklist; pause_settings_aurora.c): the Start menu
 * goes to tab's page, the cursor on the row labelled label (English; constants, kept until done), next frame. */
void portPauseSettingsGoTo(const char* tab, const char* label);

/* The same on the full page or the launcher's Settings tab (settings_ui.cpp): that one setting shown, found by its
 * label (English) as the page's search finds it; NULL clears the search. */
void portSettingsShowSearch(const char* label);

#ifdef __cplusplus
}
#endif

#endif
