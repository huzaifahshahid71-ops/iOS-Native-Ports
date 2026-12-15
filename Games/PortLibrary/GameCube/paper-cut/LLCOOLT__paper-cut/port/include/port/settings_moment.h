#ifndef PORT_SETTINGS_MOMENT_H
#define PORT_SETTINGS_MOMENT_H

/* Settings for this moment ("settings_moment", on by default; port/src/aurora/settings_moment_aurora.c): while
 * Mario is somewhere a few settings fit (the Pianta Parlor, the Glitz Pit, the Pit of 100 Trials, a boss's room
 * before the boss, Peach's and Bowser's interludes), the Start menu's Settings home has a key of the moment's name
 * first on its quick row; it opens the search's results page (pause_settings_aurora.c) with those two or three rows,
 * the real settings rows, changed right there as on their own page. No key when no moment applies, the setting is
 * off, a mode runs or every one of its rows is hidden. The moments are a short hand-made table: a test of where
 * Mario is, and the rows by their setting keys (their English labels when a key is a row's of several). Aurora only. */
#include "port/settings.h"

#ifdef __cplusplus
extern "C" {
#endif

/* the moment now: the key's English label ("Right now: Pianta Parlor..."), or NULL */
const char* portSettingsMomentKey(void);
/* its id for the logs ("parlor"), or NULL */
const char* portSettingsMomentId(void);
/* its rows as portSettingsPageRows gives them (group: the tab each is on), at most max: how many */
int portSettingsMomentRows(PortSettingsPageRow* out, int max);

#ifdef __cplusplus
}
#endif

#endif
