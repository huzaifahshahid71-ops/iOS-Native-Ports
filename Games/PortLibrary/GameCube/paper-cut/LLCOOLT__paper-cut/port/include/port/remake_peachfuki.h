#ifndef PORT_REMAKE_PEACHFUKI_H
#define PORT_REMAKE_PEACHFUKI_H
/* Remake menus and windows: Peach's dance button bubbles in the X-Naut Fortress (aji_17; src/effect/
 * eff_peach_fukidashi.c, the game's speech bubble with a button icon in it and a red cross on a missed step) as the
 * remake shows its dance's buttons (its dance layout): the balloon's ring (Bln_*),
 * the button's disc (Base_*: lit, or out on a missed step) and its letter (A_1, B_1, X_1) in Mt_<button>'s colour
 * (the layout's default state), their sizes from the layout's boxes. The game's places stay: the bubble stands where the
 * game's button stands, beside Peach's head, facing the camera. port/src/aurora/remake_peachfuki_aurora.c; the
 * headless build has none (the game's bubble). TTYD_REMAKE_GC_DANCE (anything but "0") keeps the game's. */

#include <dolphin/mtx.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the bubbles drawn so (the set has them, the layout is there and no switch keeps the game's) */
int portRemakePeachBubbleOn(void);
/* one bubble: m the game's button icon's matrix (eff_peach_fukidashi.c: its 40 x 40 icon at 0.4 there, standing on
 * its origin; the 3D camera's view not applied), type the game's 0-2 (X, A, B), missed: the red cross is up (the
 * game's cross is still drawn over it). 0 when off */
int portRemakePeachBubbleDisp(int cameraId, Mtx m, int type, int missed);

#ifdef __cplusplus
}
#endif

#endif
