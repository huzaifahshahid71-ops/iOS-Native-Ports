#ifndef PORT_REMAKE_FX_MINIGAME_H
#define PORT_REMAKE_FX_MINIGAME_H
/* Remake menus and windows: the mini-game banners (src/effect/eff_minigame.c: type 0 the 3-2-1 count and START, 1
 * FINISH, 2 the retire banner) in the remake's own motion (its count layout, read at run time): each word whole, its
 * letters at rest, moved by the layout's Count / Start / Finish / Retire bone in its _In animation when the game's
 * letters start in, and its _Out when they start out (a fade with it where the remake grows or drops the word away).
 * The letters are the remake set's (remake_ui_words.inc); the banners' times stay the game's.
 * port/src/common/remake_fx_minigame_pc.c. Only with the remake's menus and windows on and the layout there;
 * TTYD_REMAKE_GC_MINIGAME (anything but "0") keeps the game's motion. */

#ifdef __cplusplus
extern "C" {
#endif

/* each frame, for letter i (from 1) after the game's own step: its state into *mark (the work's unused word) */
void portRemakeFxMiniGameTick(int type, int i, int state, int* mark);
/* letter i of count - 1 as the remake moves it, its word's leading letter's mark leadMark (the letter whose times
 * the word follows: portRemakeFxMiniGameLead): its place, size, turns and alpha in place of the game's; 0 the game's */
int portRemakeFxMiniGameLetter(int type, int i, int count, int leadMark, float* x, float* y, float* sx, float* sy,
                               float* rotA, float* rotB, int* alpha);
/* the letter whose times letter i's word follows */
int portRemakeFxMiniGameLead(int type, int i);

#ifdef __cplusplus
}
#endif

#endif
