#ifndef PORT_REMAKE_FX_POINTGET_H
#define PORT_REMAKE_FX_POINTGET_H
/* Remake menus and windows: the Star Points banner at a battle's end (src/effect/eff_pointget.c) in the remake's own
 * motion (ui/battle/Result_Layout, read at run time): slid in by the layout's word bone in its in animation and out
 * by its out one, where the game eases it in from 1000 left over 45 frames and out 1000 right over 60. The words are the
 * remake set's; how long it stays is the game's. port/src/common/remake_fx_pointget_pc.c. Only with the remake's menus
 * and windows on and the layout there; TTYD_REMAKE_GC_POINTGET (anything but "0") keeps the game's motion. */

#ifdef __cplusplus
extern "C" {
#endif

/* each frame after the game's own step: state 0 coming in, 1 held, 2 going out, timer its frames: *x (the banner's
 * place across) as the remake moves it; 0 the game's */
int portRemakeFxPointGet(int state, int timer, float* x);

#ifdef __cplusplus
}
#endif

#endif
