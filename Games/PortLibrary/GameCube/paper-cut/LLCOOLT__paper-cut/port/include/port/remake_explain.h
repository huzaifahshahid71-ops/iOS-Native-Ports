#ifndef PORT_REMAKE_EXPLAIN_H
#define PORT_REMAKE_EXPLAIN_H
/* Remake menus and windows: the Start menu's help box (src/window/win_root.c winMsgDisp) as the remake's explain
 * window, placed where the remake's menus' common layout puts its explain window, at the Start menu pages'
 * scale (portRemakeMenuK: the pages hang from the frame's top). Every place, size and motion is read at run time from
 * the player's own remake files (port/include/port/remake_layout.h); the pictures are the set's ("explain / Paper Cut
 * pages" rows of remake_ui_table.inc). The game's words, item icon and title plate stay the game's, set in the
 * window's text box. port/src/aurora/remake_explain_aurora.c; the headless build has none (the game's box). */

#ifdef __cplusplus
extern "C" {
#endif

/* the remake's window draws the help box: the remake's tabs on, its explain window's layout there, its pictures made, and
 * TTYD_REMAKE_GC_EXPLAIN not set (to anything but "0": the game's box, for comparing) */
int portRemakeExplainOn(void);
/* where the window is: phase 0 coming in (Wdw_Explain_In), 1 still, 2 going out (its out motion), t from 0 to 1 of
 * that motion. box: its picture's box, text: its text box's (x0, y0, x1, y1 on the 2D camera, y up, x0 < x1, y0 < y1).
 * 0 when off */
int portRemakeExplainPlace(int phase, float t, float* box, float* text);
/* the window's wobble at the place last asked for (Wdw_Explain_In turns its root, IO, a few degrees each way as it
 * lands): the turn in radians, counter-clockwise (0 when still, going out or off), with IO's place (its pivot) as
 * (dx, dy) from the box's middle on the 2D camera */
float portRemakeExplainTilt(float* dx, float* dy);
/* the window's picture over box (as portRemakeExplainPlace gave it, or narrowed / raised off the touch controls and
 * for Large text: its corners kept, its middle stretched), the scroll bar's shadow under it when pages > 1 */
void portRemakeExplainDisp(const float* box, int pages);
/* the window's scroll bar over it (its rail and its knob, the knob down the rail by
 * the scroll motion) at box's right, for page of pages (pages > 1) */
void portRemakeExplainScroll(const float* box, int page, int pages);
/* Paper Cut's own pages (Settings, Wardrobe, Multiplayer: src/window/win_root.c winBgGX) on the remake's page at the
 * other pages' place and scale: the remake's settings page's sheet box, slid (x, y) with the menu, grown where it must
 * to keep the game's page (570 x 320, 18 over y) inside it, so every row of Paper Cut's stays on it (a narrow screen's
 * smaller pages). 0 when the game's page place is kept (TTYD_REMAKE_GC_PCPAGES, the remake's tabs off, no layout) */
int portRemakePaperPageBox(float x, float y, float* box);

#ifdef __cplusplus
}
#endif
#endif
