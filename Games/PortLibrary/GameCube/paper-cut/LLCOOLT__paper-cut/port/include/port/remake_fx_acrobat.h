#ifndef PORT_REMAKE_FX_ACROBAT_H
#define PORT_REMAKE_FX_ACROBAT_H
/* Remake menus and windows: the Stylish! word (src/effect/eff_nice.c type 7, acrobatMain) in the remake's own motion
 * (its battle layout, read at run time): the word whole, its letters at rest where the game's settle, popped in by
 * the layout's Acrobat bone in its in animation (its overshoot and settle), held, then squeezed away by its out one
 * (narrower faster than lower); where the game slides each letter in from the right, squashes it, springs it out and
 * stretches it away one after another. The letters are the remake set's (remake_ui_words.inc); its time on screen is
 * the game's. port/src/common/remake_fx_acrobat_pc.c. Only with the remake's menus and windows on and the layout there;
 * TTYD_REMAKE_GC_STYLISH (anything but "0") keeps the game's motion. */

#ifdef __cplusplus
extern "C" {
#endif

/* each frame of the word (letters the count of letters): *timer its frames so far (the effect's first work's own,
 * unused by the game's Stylish!): 0 the game's motion, 1 the remake's (the word's size into *sx, *sy: draw the letters
 * at rest), 2 over (delete) */
int portRemakeFxAcrobat(int letters, int* timer, float* sx, float* sy);
/* from the draw: logs once that the word was drawn visibly in the remake's motion (the line its ON row needs) */
void portRemakeFxAcrobatDrawn(float sx, float sy);

#ifdef __cplusplus
}
#endif

#endif
