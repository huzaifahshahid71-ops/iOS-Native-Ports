#ifndef PORT_MENU_TAP_H
#define PORT_MENU_TAP_H

/* Tapping a row of the game's selection lists (port/src/common/menu_tap_pc.c):
 * the touch overlay hands over a tap on the picture; a selection list's
 * frame (src/manager/winmgr.c) takes it as its row. */
#ifdef __cplusplus
extern "C" {
#endif

/* A tap at (nx, ny), 0-1 across the game's picture (touch overlay). */
void portMenuTap(float nx, float ny);
/* The same by the mouse's left button (menu_mouse.cpp): read as a tap, known as the mouse's (portMenuPointMouse). */
void portMenuClick(float nx, float ny);
/* The Start menu's tabs had the cursor and a click or tap landed on the page below (win_root.c's winRootMouse):
 * the tab entered, and the point carried into it, at (gx, gy) in the 2D units: frames of the pointer over it (the
 * row under it selected), then, with click, a click there (the mouse's: the row pressed). The pointer's own press
 * ends it (a mouse's move only moves where its click lands); portMenuCarryStop ends it (the tabs have the cursor
 * again, the menu closing). */
void portMenuCarry(float gx, float gy, int frames, int click);
void portMenuCarryStop(void);
/* This frame's click (portMenuPoint's 1) is the mouse's, not a finger's; this frame's point is a carried one; and
 * a finger's tap carried in, over its row (a list's box takes it in as the second screen's carried tap) */
int portMenuPointMouse(void);
int portMenuCarried(void);
int portMenuCarryingTap(void);
/* The mouse pointer moved to (nx, ny): the row under it is selected, never
 * confirmed (port/settings/features/menu_mouse.cpp). */
void portMenuHover(float nx, float ny);
/* The pointer moved to (nx, ny) with the mouse's left button or a finger down (a drag): a hover to the lists, and
 * the cursor's number's bar in the Start menu's Settings tab follows it (portMenuPoint's 3). */
void portMenuDrag(float nx, float ny);
/* Aurora: each SDL event, for the mouse in menus (menu_mouse.cpp). */
void portMenuMouseEvent(const void* sdlEvent);
/* A menu reading its buttons this frame, for ports (a mask): the controllers' B backs out in it (the menu
 * layer, port/include/port/menu_buttons.h) */
void portMenuMark(unsigned ports);
/* A message reading its buttons: the layer as for a menu, the button pictures left as the field's */
void portMenuMarkText(unsigned ports);
/* The game's X (or Y), read as an action while a menu is up, stays on the controller button the field has it
 * on (ports a mask, buttons PAD_BUTTON_X/Y): the battle menus' X while an audience member winds up a throw.
 * The menu layer then moves only what doesn't take it from there; as a mark, for this frame and two more. */
void portMenuMarkKeep(unsigned ports, unsigned buttons);
/* the game's face buttons kept so for a port now (portMenuLayerFrame's) */
unsigned portMenuLayerKeep(int port);
/* A help that shows the field's buttons is up over a menu (the battle's action command help, its buttons
 * pressed after the menu closes): the button pictures stay the field's; the menu's B still backs out */
void portMenuMarkFieldPictures(unsigned ports);
/* The menu layer's places (port/include/port/menu_buttons.h), for a controller whose confirm and back give the
 * game's face buttons confirm and back (0-3: A B X Y) out of the menus: to[i] the game's face button that the
 * one giving i out of the menus gives in them. Only confirm and back move (onto A and B), and only what they
 * displace moves with them: X and Y stay where the field has them whenever they can, keep's (PAD_BUTTON_*)
 * never move. Nonzero when anything moves. */
int portMenuLayerPlace(int confirm, int back, unsigned keep, int to[4]);
/* tests ($TTYD_INPUT): a script read the game's buttons (evt_sub.c's evt_key_get_*): logged when it has a face
 * button, with the menu layer's state then (a lesson's read: off, the field's buttons) */
void portMenuScriptKeys(unsigned keys);
/* A window of Paper Cut's over a script that waits for a button (Remix's badge draft over a chapter's title card)
 * holds the script back while it is up: the scripts' button reads (evt_key_get_*) read nothing meanwhile.
 * Set each frame by its owner (portScriptKeysHold(1) while up, 0 when gone). */
void portScriptKeysHold(int on);
int portScriptKeysHeld(void);
/* the touch controls: a tap at (nx, ny), 0-1 across the picture, is on a zone (portMenuTapZone) */
int portMenuTapInZone(float nx, float ny);
/* the touch controls: a finger at (nx, ny), 0-1 across the picture, is on a key zone (portMenuKeyZone) */
int portMenuKeyInZone(float nx, float ny);
/* A selection list is up (taps on the picture are its rows, not A). */
int portMenuOpen(void);
/* (No panel hides the touch controls: they are fixed, and a menu or panel under them sits where it sits; a tap on
 * a control is the control's, one elsewhere the menu's.)
 * A finger's left and right on a menu: a sideways
 * swipe on it is one step left (dir -1) or right (1), the stick tilted once that way at the next pad read, as
 * portMenuWheel's notch is a step up or down (a choice back or on, a form row's pick, a number down or up, the
 * front page's other column, the gallery's next). portMenuSwipeArm as its finger goes down; the page calls
 * portMenuDragTake when that finger's drag was its own (the Settings tab's bar followed it), and the swipe is then
 * no step. */
void portMenuSwipe(int dir);
void portMenuSwipeArm(void);
void portMenuDragTake(void);
/* Where the mouse's and Esc's back is the game's B: a menu up (portMenuOpen), or a message or choice
 * window (a talk, a sign, a shop's lines: B turns its page or picks its cancel, as a controller's). */
int portMenuBackOpen(void);
/* With a menu or a message up (portMenuBackOpen): a right click or the mouse's back button is B, a notch of
 * the wheel tilts the stick up or down once (menu_mouse.cpp). */
void portMenuBack(void);
void portMenuWheel(int notches);
/* A place on the page that takes the wheel itself (the same units as portMenuPoint, x0..x1, y0..y1), asked each
 * frame the page is up: a notch with the pointer last over it is the page's (portMenuWheelZoneTake: the notches
 * since, up > 0), not the stick's. The Settings tab's sub-tab strip turns its pages so. */
void portMenuWheelZone(float x0, float y0, float x1, float y1);
int portMenuWheelZoneTake(void);
/* tests (flows_pc.c's "dev click|finger row:NAME"): a page's row finder found NAME on its page but out of view,
 * below it (1) or above it (-1); the flow then scrolls toward it (the wheel, the touch stick) before its press */
void portFlowsRowAway(int dir);
/* ... and a row found in view: whether the page's cursor is on it (1) or not (0) */
void portFlowsRowCursor(int on);
/* With no menu and no message up (the field): the game's Start pressed for port 0, as a right click's (the Start
 * menu opens, as a controller's or the keyboard's Start opens it: the mouse reaches every menu on its own). */
void portMenuStart(void);
/* The partner's field ability by mouse (input parity): portMenuFieldClick, a left click on the picture with no
 * menu or message up (0-1 across it): the game's X for port 0 when it is on the partner out with Mario (checked at
 * the next pad read, where the partner is drawn); portMenuPartnerAbility, the mouse's side button (X1) there: X.
 * portFieldPartnerAt: the point (0-1 across the picture) is on that partner (ping_pc.c: such a click never pings);
 * portFieldPartnerScreen: its middle in the game's 2D units (tests: flows_pc.c "dev click partner:out"). */
void portMenuFieldClick(float nx, float ny);
void portMenuPartnerAbility(void);
int portFieldPartnerAt(float nx, float ny);
int portFieldPartnerScreen(float* gx, float* gy);
int portFieldTalkNpcAt(float nx, float ny);
/* A right click: B with a menu or a message up (portMenuBack), else Start (portMenuStart). */
void portMenuRightClick(void);
/* the right clicks so far (a count; a battle has no mouse Start, so a mode's battle takes one, with its B, as
   the leave's first press: port/src/aurora/mode_leave_aurora.c) */
int portMenuRightClicks(void);
/* Esc on the keyboard (settings_ui.cpp, after every page and feature had its look): with a game menu up and
 * Esc on none of the game's buttons, the menu's back (portMenuBack); nonzero when it was taken
 * (menu_mouse.cpp) */
int portMenuEscape(void);
/* The game's buttons (PAD_BUTTON_*) a port (0-3) has held this frame from no controller of its own: the touch
 * controls', the mouse's and Esc's B (portMenuBack). They are the game's buttons as they are, never a
 * controller's confirm and back moved (portMenuButtons) */
unsigned portMenuVirtualHeld(int port);
/* The touch controls' buttons on their port this frame (0: none; port/touch/touch_overlay.cpp) */
void portMenuSetVirtualHeld(int port, unsigned buttons);
/* A controller touchpad's finger move (0-1 across the pad) with a menu up:
 * the stick tilted against it on the next frame (controller_light.cpp). */
void portMenuTouchpad(float dx, float dy);
#ifndef __cplusplus
struct WinMgrSelect;
struct WinMgrEntry;
struct PADStatus;
/* The selection list's frame: the tapped row (cursor index), or -1. */
int portMenuTapRow(struct WinMgrSelect* sel, struct WinMgrEntry* list);
extern int portMenuConfirm; /* this frame: the selected row was tapped (A) */
/* Menus that keep their own cursor (the battle commands, the file select, the
 * pause menu), each frame they take input: the pointer this frame in the 2D
 * units (608 x 480 from the centre, y up), 1 if it clicked, 2 if it moved, 3
 * if it moved held down (a drag: a move to a menu that only points), 0 if none. Asking marks a menu as up; every caller of a frame sees the
 * same answer. While the badge lesson has the Start menu (portWinLectureOn) it is 0: the pointer goes nowhere. */
int portMenuPoint(float* gx, float* gy);
/* Frankly's badge lesson has the Start menu (src/window/win_main.c: from winLectureOn until the menu closes). Its
 * key mask lets through only the press each step asks for (A, Right, Start; never B), so the pointer stays out of
 * the menu meanwhile: a click or a tap took the menu where no step's press led and no press got out (the Loadouts
 * button or Find over the Badges list, whose way out is B: the badges menu's softlock in 0.6.0) */
int portWinLectureOn(void);
/* Meanwhile a click or a tap this frame (the pointer's, kept out of the menu) stands for the step's press: 1 when
 * there was one (win_main.c winLectureKeyMask: A, Right or Start, as the step asks; msgdrv.c, through
 * portMenuClicked, the text's A while portWinLectureClickIsA). Every caller of a frame sees the same answer. */
int portMenuLectureClick(void);
int portWinLectureClickIsA(void);
/* A window that takes a click anywhere as A (a talk's message waiting or printing, msgdrv.c): asks
 * portMenuPoint (so the mouse's and the touch controls' clicks come to it), nonzero when it clicked this frame. */
int portMenuClicked(void);
/* A window of rows the game keeps its own cursor on (a talk's choice, the level-up's blocks and Yes / No): the
 * pointer this frame (portMenuPoint) inside x0..x1, y0..y1 (the 2D units) is on the row whose middle (rowY[i]: a
 * y) is nearest: that row (-1 none, or the pointer off the window). A click or tap on the row that is cur already
 * sets *confirm (A); on another, it only moves there (a finger's first tap, as in the lists); a move over it moves
 * there. what names it in the tests' log. */
int portMenuPickRow(int n, const float* rowY, float x0, float x1, float y0, float y1, int cur, int* confirm,
                    const char* what);
/* A tap waiting (a click), where (the same units), without taking it or marking a menu up: 1 if there is
 * one (the players' bars look whether it is theirs); portMenuTapTake takes it (no one else gets it). */
int portMenuTapPeek(float* gx, float* gy);
void portMenuTapTake(void);
/* A place a tap is wanted on this frame though no list is up (the same units, x0..x1, y0..y1): a paper note's
 * sheet, balloon and choices, the players' bars. The touch controls hand a tap there over (portMenuTap), as
 * they do with a list up, instead of pressing A for it; a zone lasts 3 frames. */
void portMenuTapZone(float x0, float y0, float x1, float y1);
/* A key of a window that takes no C-stick (its pad read zeroes it: the results screen's buttons, the curtain call
 * card's), the same units, this frame: a finger on the touch C-stick there is the key's tap, not C. The controls
 * stay where they are (fixed); on a phone held sideways the C-stick sat on the results' Leave, and a tap on Leave
 * pressed C. A key zone is a tap zone too; it lasts 3 frames. */
void portMenuKeyZone(float x0, float y0, float x1, float y1);
/* The battle command menu (battle_menu_disp.c): the ring icon (list 0) or
 * list row (list 1) under the pointer this frame, or -1; *click as
 * portMenuPoint's answer. */
int portBattleMenuPick(int list, int* click);
/* Each frame the ring (list 0) or a sub-menu's list (1) takes input: moves
 * its cursor to the pointer; nonzero when a click chose the cursor's one (A). */
int portBattleMenuMouse(int list);
/* The pause menu's lists (win_root.c): choice first + k (k < n, cols to a
 * row) is where the game's cursor hand points at it, (x + k % cols * dx,
 * y - k / cols * dy), and spans w right of that and h about it. The one under
 * the pointer gets *cur (sfx, if not NULL); nonzero when a click chose *cur
 * (A). */
int portWinMouse(int* cur, int first, int n, float x, float y, float dx, float dy, int cols, float w, float h,
                 const char* sfx);
/* A page whose list is a level in (the item and badge pages' list buttons first): a click inside the list's
 * box (x0..x1, y0..y1, the menu's units, y up), or the second screen's tap carried in, goes in (nonzero: the
 * page presses A; the tap goes on into the list, port/companion_menu.h). */
int portWinMouseIn(float x0, float y0, float x1, float y1);
/* A click (or tap) inside the box: a hint's ("{Z} Sort"), its button pressed by the page. */
int portWinClickIn(float x0, float y0, float x1, float y1);
/* After the pad is read: the B and stick presses portMenuBack and
 * portMenuWheel asked for (input_pc.c). */
void portMenuApplyPad(struct PADStatus* pad);
#endif

#ifdef __cplusplus
}
#endif

#endif
