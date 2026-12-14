#ifndef PORT_REMAKE_FX_NICE_H
#define PORT_REMAKE_FX_NICE_H
/* Remake menus and windows: the action command ratings (src/effect/eff_nice.c: Nice, Good, Great, Wonderful,
 * Excellent, Lucky) in the remake's own motion (its battle layout, read at run time): the word whole, at
 * rest, grown in by its in animation's IO scale (its overshoot and settle), held, then shrunk by
 * its out animation's as it fades; where the game hops each letter in on its own and squashes it. The letters are
 * the remake set's (remake_ui_words.inc); the word's place and its time on screen stay the game's.
 * port/src/common/remake_fx_nice_pc.c. Only with the remake's menus and windows on and the layout in the player's
 * folder; TTYD_REMAKE_GC_NICE (anything but "0") keeps the game's motion. */

#ifdef __cplusplus
extern "C" {
#endif

/* each frame of a rating (types 0-6) before its pose's frame is worked out: 0 the game's motion (nothing done), 1 the
 * remake's (the pose held at rest, *scale the word's size now, its fade set: draw it), 2 over (release and delete).
 * *timer: the effect's frames so far (the work's own timer, 0 at its start) */
int portRemakeFxNiceMain(int poseId, int type, int* timer, float* scale);
/* from the draw: logs once that a rating in the remake's motion was drawn visibly (its pose past frame 0, its scale
 * above nothing): the line its ON test row needs */
void portRemakeFxNiceDrawn(float localFrame, float scale);

#ifdef __cplusplus
}
#endif

#endif
