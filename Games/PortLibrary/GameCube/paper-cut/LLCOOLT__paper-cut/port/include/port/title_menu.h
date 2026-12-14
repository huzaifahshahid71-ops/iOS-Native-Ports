#ifndef PORT_TITLE_MENU_H
#define PORT_TITLE_MENU_H
/* The title menu (port/src/aurora/title_menu_aurora.c, docs/TECHNICAL.md): once
 * "Press Start" is pressed, a row of four in the game's windows instead of
 * the file select at once: Play (the file select, as before), Modes, Online
 * and Settings, before any save file is loaded.
 *
 * - Settings and Online open the Start menu's own tabs over the title, with
 *   no file (scope PORT_TITLE_NO_FILE): the same book pages, the rows that
 *   need a file in play greyed with a note.
 * - Modes opens the Settings tab over the title on its Modes hub, with every
 *   mode that doesn't need the player's own file, on a temporary file
 *   (scope PORT_TITLE_TEMP_FILE): a new file in memory, never saved, the
 *   story over and the Tattle Log lent. A mode's start there is kept
 *   (portTitleModesDefer) and made in Rogueport's Westside, the hold room,
 *   hidden; when the mode is over, back to the title and the hub again. The
 *   Multiplayer page's party picks take the same file in the room in view.
 *
 * Off (the game's own Start: straight to the file select) online and in
 * replays, so a session's games stay in step as before, in tests with an
 * input script, and with the setting "Title menu" off. */
#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_TITLE_NONE = 0, PORT_TITLE_NO_FILE = 1, PORT_TITLE_TEMP_FILE = 2 };

/* seq_title.c, each frame while "Press Start" is up (state 3, past its
 * first second): 0 the game's own (no menu), 1 the menu has the frame,
 * 2 Play was chosen (on to the file select, as A did). */
int portTitleMenuMain(void);
/* The Start menu's scope now (win_root.c, pause_settings_aurora.c). */
int portTitleScope(void);
/* A temporary file is in play: never saved, nor counted (autosave, quick
 * resume, the Records, achievements). */
int portTitleTempFile(void);
/* win_main.c, with the Start menu closed and Mario free: open it now on the
 * Settings tab (the temporary file's first moment in the room). */
int portTitleModesPoll(void);
/* pause_settings_aurora.c: B on the temporary file's Modes hub (the menu
 * closes): back to the title at once. */
void portTitleModesBack(void);
/* The Start menu's pages are over the title (win_root.c: no file's tabs). */
int portTitleOnPages(void);
/* The title menu's buttons or its pages are up (tests: flows_pc.c's "until menu" on the title). */
int portTitleMenuShown(void);
/* How far the menu has moved the title's logo up and its credit line down now (place(): the game's own; the remake's
 * title, remake_fileselect_aurora.c, moves its own by the same), in the 2D camera's units; 0 with no menu. */
void portTitleMenuShift(float* logoUp, float* creditDown);
/* The Modes hub is over the title (no room yet: the field's starts are kept). */
int portTitleModesOverTitle(void);
/* The hold room is hidden now (win_main.c: no Start menu; the second
 * screen's menu waits). */
int portTitleModesHidden(void);
/* A start asked for on the Modes hub over the title, whose own answer (said,
 * English) is the field's refusal "Start it in the field, with a file
 * loaded.": kept (act(id, 0) made in the hold room; name for the log) and 1
 * (the menu closes); 0 anywhere else, or for any other answer. */
int portTitleModesDefer(const char* (*act)(int id, int dir), int id, const char* name, const char* said);
/* pause_settings_aurora.c: the help box's message the next time the Modes
 * hub opens over the title (English, a constant; NULL none). */
void portPauseSettingsSay(const char* english);
/* pause_settings_aurora.c: the Settings tab straight on the Modes hub; and
 * the title menu's buttons, painted as the Settings tab's front page's (the
 * Journal's) at s times their size, with one or two of the game's icons
 * (-1 none) and a word in the game's encoding, at alpha a; wp: the menu's
 * work, win.tpl loaded. */
void portPauseSettingsOpenModes(void);
struct WindowWork;
void portPauseTitleButton(struct WindowWork* wp, float x, float y, float s, const char* name, int icon, int icon2,
                          int selected, int a);
/* At start (modes_aurora.c): the setting and the frame hook. */
void portTitleMenuInit(void);

#ifdef __cplusplus
}
#endif
#endif
