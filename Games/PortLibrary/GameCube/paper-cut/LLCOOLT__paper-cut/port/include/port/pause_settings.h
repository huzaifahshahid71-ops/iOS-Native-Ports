#pragma once
/* The pause menu's Settings tab (port/src/aurora/pause_settings_aurora.c): a
 * sixth tab after the Journal, drawn with the game's own windows and font,
 * holding the most-used settings and "All settings" (the full page). */
#include "win/win_main.h"

#ifdef __cplusplus
extern "C" {
#endif

/* the tab's id (WinTab.id; the game's are 0-4) */
#define PORT_PAUSE_SETTINGS_TAB 5
/* the Wardrobe's (port/src/aurora/wardrobe_aurora.c): Mario's, the partner's
 * and the status bar's colours, shown on him (and them) as they're picked */
#define PORT_PAUSE_WARDROBE_TAB 6
/* Online's (port/src/aurora/pause_online_aurora.c): online co-op, from the
 * game itself (port/include/port/online_menu.h) */
#define PORT_PAUSE_ONLINE_TAB 7

/* Quit's (port/src/aurora/pause_quit_aurora.c): a small X at the row's right end, after Settings; its page asks
 * "Quit Paper Cut?" and A there closes the game as the window's close does (port/include/port/quit.h). Not on
 * iOS, Android or the web (apps there don't close themselves), nor on the second screen's menu */
#define PORT_PAUSE_QUIT_TAB 8
/* Modes' (0.6.0): PORT_PAUSE_MODES_TAB, in port/include/port/menu3.h (the place and number the Wardrobe's tab
 * had). Its page is the Settings tab's page machinery showing the Modes strip alone (portPauseSettingsAsModes(1)
 * while that tab is the one chosen): win_root.c enters it with portPauseSettingsInit2 and active
 * PORT_PAUSE_MODES_TAB + 11, runs portPauseSettingsMain (-1: B, back to the tab row) and draws
 * portPauseSettingsDisp, which paints that tab's background and takes the cursor as its own while active is that */

/* a tab's x in a row of n (the game's five: 105 apart; six: closer) and
 * the labels' scale */
float portPauseTabX(int n, int i);
float portPauseTabScale(int n);
/* the same for tab i of this menu's row: with Quit's small X at its end, the others as a row without it (a
 * little to the left), the X after them at half their size */
float portPauseRowTabX(WindowWork* w, int i);
float portPauseRowTabScale(WindowWork* w, int i);
/* Quit's tab in this menu's row (a desktop's, not the second screen's menu) */
int portPauseQuitShown(void);
void portPauseQuitTabDisp(WindowWork* wp, float x, float y, float scale, GXColor c);
void portPauseQuitInit2(WindowWork* wp);
s32 portPauseQuitMain(WindowWork* wp);
void portPauseQuitDisp(s32 camId, WindowWork* wp, s32 idx);
const char* portPauseQuitMsg(const char* tag);
/* the menu's hand this frame a size other than 1 (a page's main, each frame: the keyboards' small hand at
 * the chosen key, off the key before it); Take: that size, and back to 1 (win_root.c, as it draws the hand) */
void portPauseHandScale(float scale);
float portPauseHandScaleTake(void);
/* the same for its turn (degrees, counter-clockwise; 90: pointing up, from below what it points at: the Settings
 * tab's sub-tab strip, its hand off the next sub-tab's name); Take: that, and back to 0 */
void portPauseHandTurn(float degrees);
float portPauseHandTurnTake(void);
/* headless (port/src/headless/platform/headless.c): Paper Cut's tags that its own code asks for
 * there and only Aurora's sources answer (the tab row's help: src/window/win_root.c; Dizzy Stomp's
 * name: pm64_badges_pc.c), in Aurora's words; NULL for any other (msgSearch) */
const char* portHeadlessMsg(const char* tag);
/* the tab's label at (x, y), in color c (white selected, grey not) */
void portPauseSettingsTabDisp(WindowWork* wp, float x, float y, float scale, GXColor c);
/* a flat box of colour c (its alpha blended) from (x, y) down h and across w, in the menu's 2D
 * camera: a highlight band, a rule (port/src/aurora/pause_pages_aurora.c) */
void portPauseBox(float x, float y, float w, float h, GXColor c);
/* the menu opens; the tab is entered (A); its page each frame (0 open,
 * -1 back to the tabs); its page drawn in menu slot idx */
void portPauseSettingsInit(WindowWork* wp);
void portPauseSettingsInit2(WindowWork* wp);
/* A row opened from the field (the Pianta Parlor's usher: the Box Office): the next Start menu opens on the
 * Settings tab at path ("Modes/Every day/Your title", as $TTYD_PAUSE_ROW names one). Poll (win_main.c): one is
 * waiting; portPauseSettingsInit2 takes it. A path is "Tab/Row label" or "Tab/Page/Row label"; one from before
 * 0.6.0's 13 tabs (an old tab, an old page, a Modes hub button) still opens its row's page now, through the
 * layout's aliases and the row's own label, and logs "[pause] row path <path> -> <tab>/<page>/<label>" */
void portPauseSettingsOpenAt(const char* path);
int portPauseSettingsOpenAtPoll(void);
s32 portPauseSettingsMain(WindowWork* wp);
void portPauseSettingsDisp(s32 camId, WindowWork* wp, s32 idx);
/* Start closes the Start menu from Paper Cut's tabs as from the game's (win_root.c), except where it is
 * taken: a text field's OK (the Multiplayer page's keyboard, a form's text page), a row's question waiting
 * for its second A, a key or button being asked for */
int portPauseStartTaken(void);
/* a Settings row's first A asked its question ("Press {A} again to confirm."): its second A, tap or click is wanted */
int portPauseSettingsConfirming(void);
/* A settings row's control (port/include/port/settings.h portSettingsControls', an on/off, a choice or a number)
 * changed exactly as its Settings row in the Start menu changes it: the same locks and reasons, applied and saved.
 * dir -1 or 1. 1 changed; 0 not, with *why (may be NULL) the reason in English for portTrGame, or NULL. For a
 * window that shows the row elsewhere (the Options window, port/src/aurora/pou_aurora.c) */
struct PortSettingsControl;
int portPauseSettingsRowChange(const struct PortSettingsControl* c, int dir, const char** why);
int portPauseOnlineTakesStart(void); /* pause_online_aurora.c: its keyboard up, or a row asking */
int portPauseTextUp(void);           /* pause_pages_aurora.c: the text page up */
/* a category's page (its English name: "Multiplayer") opened from another tab's page, which then runs
 * portPauseSettingsMain and portPauseSettingsDisp in its place: -1 from Main is B on it (back to that page,
 * then CloseHosted). Open: 1 opened, 0 no such category */
int portPauseSettingsOpenOn(WindowWork* wp, const char* cat);
void portPauseSettingsCloseHosted(void);
/* text in the game's encoding wrapped for the menu's help box (about 30
 * columns; between words, Japanese ones too), its '<' and '>' made ( ) */
void portPauseWrap(const char* text, char* out, size_t size);
/* text in the game's encoding broken into lines no wider than w at scale s (as FontGetMessageWidth
 * measures): between words (the JP release's full-width space too; inside a word only when it is
 * longer than a line; the text's own line breaks kept). Never cut: the last of max lines takes all
 * that's left (callers make room for every line, or turn pages). The count of lines, each at most
 * PORT_PAUSE_WRAP_LINE - 1 bytes. */
#define PORT_PAUSE_WRAP_LINE 256
int portPauseWrapLines(const char* text, float w, float s, char lines[][PORT_PAUSE_WRAP_LINE], int max);
/* each frame on the port's tabs (win_root.c): a help text longer than the
 * box's two lines turns its page by itself now and then */
void portPauseHelpTurn(WindowWork* wp);
/* msgSearch: the tab's own messages ("pc_menu_..."), or NULL */
const char* portPauseSettingsMsg(const char* tag);

/* the Wardrobe tab: as the Settings tab's above; Exit as the menu closes
 * (its models freed), Msg its "pc_menu_wardrobe..." messages */
void portPauseWardrobeTabDisp(WindowWork* wp, float x, float y, float scale, GXColor c);
void portPauseWardrobeInit(WindowWork* wp);
void portPauseWardrobeInit2(WindowWork* wp);
s32 portPauseWardrobeMain(WindowWork* wp);
void portPauseWardrobeDisp(s32 camId, WindowWork* wp, s32 idx);
void portPauseWardrobeExit(WindowWork* wp);
const char* portPauseWardrobeMsg(const char* tag);
/* Yoshi's colour (0-6) set as the Wardrobe's row sets it (the pouch, his field model): the second screen's
 * row, done by the game (port/companion.h, PORT_COMPANION_TAP_YOSHI); nothing in a replay */
void portWardrobeYoshiSet(int colour);

/* the Online tab: as the Wardrobe's above */
void portPauseOnlineTabDisp(WindowWork* wp, float x, float y, float scale, GXColor c);
void portPauseOnlineInit(WindowWork* wp);
void portPauseOnlineInit2(WindowWork* wp);
s32 portPauseOnlineMain(WindowWork* wp);
void portPauseOnlineDisp(s32 camId, WindowWork* wp, s32 idx);
void portPauseOnlineExit(WindowWork* wp);
const char* portPauseOnlineMsg(const char* tag);

#ifdef __cplusplus
}
#endif
