#ifndef PORT_ONE_SWITCH_H
#define PORT_ONE_SWITCH_H

/* One-switch play (Accessibility, "one_switch"; off by default): the game's menus and battle commands with
 * one button. The focus moves by itself through the choices, one step every "Scan speed" (one_switch_scan_ms),
 * and the switch picks: a press and let go is A; held past ONE_SWITCH_HOLD_MS it is back (B) in a menu, a
 * message or a battle, and the Start menu in the field. The switch is any of the controller's face buttons,
 * Space or Enter, a mouse click or a tap on the screen.
 *
 *   port/src/common/one_switch_pc.c        the game's side: which menu is up and which way it moves, the
 *                                          steps and the switch's A, B or Start, on player 1's controller
 *                                          (DEMOPad.c, before online's exchange: the other games see presses)
 *   port/settings/features/one_switch.cpp  the settings rows, the switch read from every device, Paper
 *                                          Cut's own pages (the launcher, the settings page) scanned through
 *                                          Dear ImGui's navigation, and the cue over the picture
 *
 * Scanned: the battle command menu (the wheel, the lists, the target), the game's choices (yes/no, lists),
 * the Start menu (its tabs, then down its pages), the shops' and the game's item lists, the level-up choice,
 * the file select (right and down in turn: every file and button), the name entry (along the cursor's row; a
 * long hold ends the name), Paper Cut's Start-menu pages and Dear ImGui pages. Not covered: walking in the
 * field (the switch is A there: talk, check, jump), the action commands (automatic while it is on, outside
 * Console-accurate mode and online's shared battles), the minigames' own controls. */

#include <dolphin/pad.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ONE_SWITCH_HOLD_MS 800 /* a press held this long is back (or the Start menu), not a pick */

/* one-switch play is on */
int portOneSwitchOn(void);
/* DEMOPad.c, after the assists: player 1's face buttons and D-pad become the switch's A, B or Start and the
 * scan's steps (the stick tilted one step the menu's way) */
void portOneSwitchPad(PADStatus* pads);
/* gameplus_pc.c portGameplus: the action commands and guards automatic now (on, in a battle, outside
 * Console-accurate mode, not in online's shared battles) */
int portOneSwitchAutoCommands(void);

/* Set by one_switch.cpp (Aurora): the switch held on a device the pad doesn't carry (a key, the mouse, a
 * finger), and the retrace Dear ImGui last had the controls (the launcher, the settings page): the game's
 * side waits meanwhile */
extern int gPortOneSwitchHeld;
extern unsigned gPortOneSwitchUiAt;

/* the cue (one_switch.cpp's overlay): 0 when nothing is scanned or held; else the way the scan steps
 * (1 down, 2 right), how far to the next step (0..1) and how far the switch is held towards back (0..1) */
int portOneSwitchCue(float* step, float* hold);

#ifdef __cplusplus
}
#endif

#endif
