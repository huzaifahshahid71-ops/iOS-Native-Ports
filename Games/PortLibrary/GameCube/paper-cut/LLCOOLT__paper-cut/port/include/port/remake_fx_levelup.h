#ifndef PORT_REMAKE_FX_LEVELUP_H
#define PORT_REMAKE_FX_LEVELUP_H
/* Remake menus and windows: the LEVEL UP! banner (src/effect/eff_levelup.c, at a battle's end) in the remake's own
 * motion (its battle layout, read at run time): the word whole, slid in from the left by the layout's
 * word bone in its one animation, its punch (a quick swell) at rest, held while the game holds it, then slid
 * out to the right by the same animation's end when the game's pieces start out; where the game drops its pieces in
 * with a bounce, stretches the last ones and slides them off both ways. The letters are the remake set's
 * (remake_ui_words.inc); the banner's times stay the game's. port/src/common/remake_fx_levelup_pc.c. Only with the
 * remake's menus and windows on and the layout there; TTYD_REMAKE_GC_LEVELUP (anything but "0") keeps the game's. */

#ifdef __cplusplus
extern "C" {
#endif

/* each frame after the game's own step: inFrames the frames since the banner came (the game's pieces still in or
 * held), outFrames those since its pieces started out (-1 not yet): the word's offset across (*dx, 2D units) and its
 * size (*s); 0 the game's */
int portRemakeFxLevelup(int inFrames, int outFrames, float* dx, float* s);
/* from the draw: logs once that the banner was drawn in the remake's motion (the line its ON row needs) */
void portRemakeFxLevelupDrawn(void);

#ifdef __cplusplus
}
#endif

#endif
