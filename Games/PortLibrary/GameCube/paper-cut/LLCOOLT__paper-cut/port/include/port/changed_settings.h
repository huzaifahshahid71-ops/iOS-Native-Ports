#ifndef PORT_CHANGED_SETTINGS_H
#define PORT_CHANGED_SETTINGS_H
/* Show what I changed (port/settings/features/changed_settings.cpp): which settings are not at their defaults.
 *
 *  - A dot beside each such row (the Start menu's Settings pages; the full page's "changed" marker, with Reset).
 *  - Settings > General > Changed settings: every one of them, each put back to its default by A twice (a click or a
 *    tap), and on the full page a Show them that lists them.
 *  - Search: the word "changed" (or its translation) finds just those.
 *
 * A setting is known by its value's address (a fixed field's or a declared setting's, as portSettingsControls hands
 * them out); a choice made of other settings has no default of its own and is never marked. A default is the
 * build's (portSettingsDefault): a first start's device settings (the Steam Deck's full screen) count as changed. */
#ifdef __cplusplus
extern "C" {
#endif

/* 1: a setting's value (by its address) is not its default */
int portSettingChanged(const int* value);
/* its key, or NULL for a value no setting has */
const char* portSettingKeyOf(const int* value);
/* back to its default, applied and saved: 1 when it was a setting */
int portSettingReset(int* value);
/* the search's words ask for the changed ones ("changed", or the menu language's word for it) */
int portSettingsChangedQuery(const char* query);

#ifdef __cplusplus
}
#endif

#endif
