#ifndef PORT_REMAKE_FX_STAGECLEAR_H
#define PORT_REMAKE_FX_STAGECLEAR_H
/* Remake menus and windows: the stage clear banner (src/effect/eff_stageclear.c: the end of a chapter, and Bowser's
 * stage clear in its Japanese form) in the remake's own motion: the remake hangs its STAGE CLEAR from the top of the
 * screen on a cord (its interlude layout: its Anm bone at the top unrolls by the clear animation's height, the
 * words hanging under it on Pos, read at run time): the word whole, unrolled down from the top with the remake's
 * wobble when the game's first letter appears, where the game pops each letter in one after another. The letters
 * stay the game's (the remake set's where it has them); the banner's times are the game's (its owner removes it).
 * port/src/common/remake_fx_stageclear_pc.c. Only with the remake's menus and windows on and the layout there;
 * TTYD_REMAKE_GC_STAGECLEAR (anything but "0") keeps the game's motion. */

#ifdef __cplusplus
extern "C" {
#endif

/* a letter as the remake moves the word, t the frames since the first letter appeared (0 not yet), bannerScale the
 * banner's own scale: *dy added to its place (the banner's units), its size across and down; 0 the game's */
int portRemakeFxStageClear(int t, float bannerScale, float* dy, float* sx, float* sy);

#ifdef __cplusplus
}
#endif

#endif
