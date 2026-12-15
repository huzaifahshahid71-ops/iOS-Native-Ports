#ifndef PORT_ASSIST_H
#define PORT_ASSIST_H

/* Hold instead of mashing (Controls > One-handed controls; port/src/common/
 * assist_pc.c): while a mash action command runs, a held button it counts
 * presses of is pressed and let go for the player, about 12 times a second
 * (a good masher's pace, a little under the most). Done to the local
 * controllers before online co-op sends them, so both games see the same.
 *
 * Hold or toggle (Accessibility, "hold_toggle"; the same file): a tap of the
 * button that starts a held action (Koops's shell, Flurrie's gust, Bobbery's
 * bomb, Yoshi's flutter, the spin hammer, a hold-and-release action command)
 * keeps it held until a tap again; held longer, the button works as ever.
 *
 * Stick spin (GitHub #129; the same file): the moves started by turning the
 * stick round (Tube Mode, the spin hammer, the Spring Jump) without turning
 * it: the "Stick spin (hold)" binding turns that player's stick while held,
 * and Hold to spin (Accessibility, "spin_hold", on) turns player 1's when the
 * move's own button (B with the Super Hammer, R in Paper Mode with Tube Mode)
 * is held a second with the stick let go. */

#include <dolphin/pad.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The mash action commands (src/battle/ac/ac_repeatedly*.c, the Supernova and
 * Clock Out special moves): this frame they count presses of buttons. */
void portMashWanted(unsigned int buttons);
/* DEMOPad.c, before online co-op's exchange: the held mash buttons pressed and
 * let go in turn, when the setting is on. */
void portAssistPad(PADStatus* pads);

#ifdef __cplusplus
}
#endif

#endif
