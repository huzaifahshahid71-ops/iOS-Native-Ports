#ifndef PORT_REMAKE_FX_BREAK_H
#define PORT_REMAKE_FX_BREAK_H
/* Remake menus and windows: the bingo banner (src/effect/eff_break.c, the battle's break slot: BINGO!) in the remake's
 * own motion (its battle layout, read at run time): the word whole, every letter shown in its box, dropped in
 * by the layout's BINGO bone in its in animation (its fall and bounce) when the game's first letter drops,
 * and lifted away by its out animation when the game's first letter starts out; where the game drops each letter
 * into its own box one after another. The letters are the remake set's; the banner's times stay the game's.
 * port/src/common/remake_fx_break_pc.c. Only with the remake's menus and windows on and the layout there;
 * TTYD_REMAKE_GC_BINGO (anything but "0") keeps the game's motion. */

#ifdef __cplusplus
extern "C" {
#endif

/* each frame, for letter i (from 1) after the game's own step: its state into *mark (the work's unread counter) */
void portRemakeFxBreakTick(int i, int state, int* mark);
/* a letter as the remake moves its word, the first letter's mark leadMark: its picture's offset in its box (0 all
 * of it shown) and the word's drop (*dy, 2D units, added to its place); 0 the game's */
int portRemakeFxBreakLetter(int leadMark, float scale, float* offsetY, float* dy);

#ifdef __cplusplus
}
#endif

#endif
