#ifndef PORT_MENU3_H
#define PORT_MENU3_H
/* The Start menu's shape from 0.6.0 (the 0.6.0 settings plan 2.4): Mario, Party, Gear, Badges, Journal,
 * Modes, Multiplayer, the Settings gear and Quit. Modes has the tab the Wardrobe had; the Wardrobe is the same
 * page, opened from the Mario tab (Wardrobe...), the Party tab (Looks...) and Settings. (src/window/win_root.c
 * owns the tab row and these calls.) */
#ifdef __cplusplus
extern "C" {
#endif

/* The Modes tab's id (WinTab.id): the place and the number the Wardrobe's tab had (port/include/port/pause_settings.h
 * PORT_PAUSE_WARDROBE_TAB), so the row's count, spacing, hit boxes and the tests' "tab 6" stay as they were. Its
 * page is the Settings tab's machinery with portPauseSettingsAsModes(1) (below). */
#define PORT_PAUSE_MODES_TAB 6

/* From a page of the Start menu (the Mario or Party tab's row, a Settings row): the Wardrobe's page over it, its
 * cursor on the section named (English: "Mario", a partner's name, "Status bar"), or its top with NULL. B comes
 * back to the page it was opened from. Prints "[s3] wardrobe opened from <tab> at <section>". Called from the
 * page's own main (the page's main returns 0 that frame); the Wardrobe is up from the next frame. Not in a menu
 * without the Mario tab (the title's, a guest's: no models there): "[s3] wardrobe not opened: ...". */
void portMenu3OpenWardrobe(const char* section);
/* 1 while the Wardrobe is up over a page (that page's main and drawing are not run meanwhile) */
int portMenu3WardrobeUp(void);
/* tests (an input script's old "wardrobe" tab, port/src/common/input_pc.c; $TTYD_S3_WARDROBE=<section>): the
 * Wardrobe asked for once, at section (NULL or "top": its top), the next time the Mario tab's page runs: a row that
 * goes to the Mario tab and presses A lands in the Wardrobe as it did on the Wardrobe's own tab */
void portMenu3TestWardrobe(const char* section);
/* port/src/aurora/wardrobe_aurora.c: the Wardrobe's cursor on a section's first row, the section's name at the top
 * of its list (as portMenu3OpenWardrobe's; NULL: the top). 1 when found */
int portWardrobeAtSection(const char* section);
/* The Modes tab's page opened on a strip page (English: "Party", "Battles", "Runs", "Story", "Daily", "Shown") and,
 * when row is not NULL, with its cursor on that mode's row (its English label). From the title's Modes button, a
 * host in the world, a results screen, Settings' Modes link. 1 when found. With the Start menu open (a Settings
 * row, a Journal page): its Modes tab chosen and entered at once. With it shut: kept ten seconds, the menu opens
 * on it when it next can (portMenu3ModesPoll, src/window/win_main.c). Prints "[s3] modes opened ...". 0, and
 * nothing asked, where the menu has no Modes tab (portMenu3ModesTabShown: the title's menus, which keep the Settings
 * tab's Modes hub, and a guest's): the caller keeps its way from before 0.6.0. */
int portMenu3OpenModes(const char* page, const char* row);
/* src/window/win_main.c, the Start menu shut: 1 while a Modes page is asked for (the menu opens on its Modes tab) */
int portMenu3ModesPoll(void);
/* 1 while the Start menu's tab row holds the Modes tab (not on the title's two menus, not for a guest: where the
 * Wardrobe's tab was not) */
int portMenu3ModesTabShown(void);

/* port/src/aurora/pause_settings_aurora.c: the Settings tab's page machinery also serves the Modes tab. While on,
 * the page entered is the Modes strip alone (Party, Battles, Runs, Story, Daily, Shown: no Settings home, B goes
 * back to the tab row); win_root.c turns it on when the Modes tab is the one chosen and off when another is.
 * portPauseSettingsModesAt puts the page and the cursor (page and row as portMenu3OpenModes's; 1 when found).
 * win_root.c's order on entering: AsModes(1), ModesAt when a page was asked for, then portPauseSettingsInit2 (which
 * leaves the cursor where ModesAt put it). win_root.c calls AsModes every frame the tabs or a page are up; only a
 * change does anything. The machinery serves one tab's pages at a time, so the Modes page left under a page sliding
 * in is not drawn (win_root.c winRootDisp). */
void portPauseSettingsAsModes(int on);
int portPauseSettingsIsModes(void);
/* 1 while the Settings tab's own page shows a Modes page (it went there by itself: the search's Go there on a mode's
 * row, a path asked from the field) in a menu whose tab row holds the Modes tab. win_root.c then lights the Modes
 * tab and calls portPauseSettingsTakeAsModes: the machinery is the Modes tab's from there (B back to the tab row),
 * the page, its row and its panel kept as they are. */
int portPauseSettingsOnModes(void);
void portPauseSettingsTakeAsModes(void);
int portPauseSettingsModesAt(const char* page, const char* row);

/* The Settings tab's sub-tab strip lent to the Start menu's other pages (src/window/win_party.c's games: Thousand-Year
 * Door, Paper Mario 64, Super Paper Mario), so every strip looks and turns alike. portPauseStripTab: one tab, w x h
 * about (cx, cy) in the 2D units, its word at sx across (narrowed to the tab) and sy tall; on: the page shown; dim: a
 * page with nobody on it, greyer than the others. portPauseStripHold: called each frame such a strip takes input, so
 * the keyboard's Page Up and Page Down or Shift with Left and Right (port/settings/features/pause_subtabs.cpp) come to
 * it through portPauseSubtabKeyTake (-1 the page before, 1 the next; Shift held: portPauseSubtabShiftHeld) */
struct WindowWork;
void portPauseStripTab(struct WindowWork* wp, float cx, float cy, float w, float h, int on, int dim, float sx, float sy,
                       const char* word);
void portPauseStripHold(void);
int portPauseSubtabKeyTake(void);
int portPauseSubtabShiftHeld(void);

#ifdef __cplusplus
}
#endif
#endif
