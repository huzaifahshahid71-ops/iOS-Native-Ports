#ifndef PORT_REMAKE_TELOP_H
#define PORT_REMAKE_TELOP_H
/* Remake menus and windows: the area name banner (src/event/evt_telop.c telop(): "Petal Meadows" as an area is first
 * entered, and Paper Cut's own place names) as the remake shows its place name: the rolled-paper scroll (the set's "place_wdw") at
 * the remake's place banner's place at the screen's lower right, sliding in and out by its layout's motions,
 * fading by their opacity, the name on its text box. Every place and motion is read at run time from the
 * player's own file. port/src/aurora/remake_telop_aurora.c; the headless build has none (the game's banner).
 * TTYD_REMAKE_GC_TELOP (anything but "0") keeps the game's. */

#ifdef __cplusplus
extern "C" {
#endif

/* one frame of a banner (slot 0 the game's, 1 Paper Cut's: each keeps its own motion) with its name (msg, the game's
 * text) at the game's alpha (-256 to 256: rising as it comes in, falling as it goes); 1 when drawn, with rect (2D
 * units, y up: left, bottom, right, top) where it is, 0 when off (the game's banner then) */
int portRemakeTelopDisp(int slot, const char* msg, int alpha, float rect[4]);

#ifdef __cplusplus
}
#endif

#endif
