#ifndef PORT_REMAKE_FX_UPDOWN_H
#define PORT_REMAKE_FX_UPDOWN_H
/* Remake menus and windows: the battle's stat change numbers (src/effect/eff_updown.c: an attack's or defense's +N or
 * -N) in the remake's own motion. The remake shows these in its condition balloons (the balloon layout's
 * number), which unfold upward by its in animation and fold away by its out one (the bone's
 * height, read at run time): the number unfolds and folds so, held still between, where the game squashes it in,
 * bobs it and fades it. Its place and its time stay the game's. port/src/common/remake_fx_updown_pc.c. Only with the
 * remake's menus and windows on and the layout there; TTYD_REMAKE_GC_UPDOWN (anything but "0") keeps the game's. */

#ifdef __cplusplus
extern "C" {
#endif

/* each frame after the game's own step (frame: its frames so far, timer: its frames left, under 16 fading out): its
 * size and alpha as the remake moves it; 0 the game's */
int portRemakeFxUpdown(int frame, int timer, float* scaleX, float* scaleY, int* alpha);

#ifdef __cplusplus
}
#endif

#endif
