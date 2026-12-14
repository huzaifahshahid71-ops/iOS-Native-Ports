#ifndef PORT_THEATRE_FRAME_H
#define PORT_THEATRE_FRAME_H

/* The theatre frame (the setting "theatre_frame", off by default; Experimental "theatre_frame"; Graphics > Paper and
 * 3D). Where the picture has bars, a paper proscenium stands in them instead of black: the game's own stage curtain
 * (fadedrv.c's OFF_d_maku models, port/assets/luigi/art/recipes/theatre_frame.recipe, made from the player's disc)
 * hangs down each side, its swag with the gold drape over it, the gold fringe band as the trim down the inner edge,
 * and the footlights' warm glow at the foot. Two kinds of bars:
 *  - the window's, beside the picture (a 4:3 picture on a wider screen, past the widest picture): drawn with Dear
 *    ImGui's background list (port/settings/features/theatre_frame.cpp), so every Paper Cut window and notice is
 *    over it, and never on the picture;
 *  - the frame's own, inside a wide picture where a room's set ends or past a battle's proscenium
 *    (widescreen_aurora.c's mattes): the 2D camera's first draw, under the HUD, as the black ones were.
 * Drawing only; nothing else changes. Without the pictures (no disc to make them from) the bars stay black.
 * port/src/aurora/theatre_frame_aurora.c (Aurora builds). */

#ifdef __cplusplus
extern "C" {
#endif

/* the setting is on */
int portTheatreFrameOn(void);

/* widescreen_aurora.c's mattes, in the 2D camera (view loaded as the position matrix): the bars from x in[s] to
 * out[s] (2D units, signed: the left one's are negative), each where on[s], over y -260..260. 1 drawn (the black
 * quads skipped), 0 not (off, or the pictures can't be had). */
int portTheatreFrameMattes(const float in[2], const float out[2], const int on[2]);

/* The pictures, straight RGBA8, top row first, for the window's bars (k: 0 the curtain, 1 the swag, 2 the trim);
 * NULL when it can't be made. */
const unsigned char* portTheatreFramePicture(int k, int* w, int* h);

/* The pieces of one side's frame, each a quad to draw (corners inner-top, outer-top, outer-bottom, inner-bottom:
 * xy the place, uv the picture's, rgba each corner's colour, 0xRRGGBBAA, which the picture is multiplied by), in
 * the order drawn: the curtain, the footlights' glow (tex -1: no picture), the trim, the swag. inner and outer
 * are the bar's edges' x, top and bottom its y, in the caller's units (either way up); unit is the size of one of
 * the game's 2D units (640 x 480) in them. */
typedef void (*PortTheatreQuad)(void* user, int tex, const float xy[8], const float uv[8], const unsigned rgba[4]);
void portTheatreFrameSide(float inner, float outer, float top, float bottom, float unit, PortTheatreQuad fn,
                          void* user);

/* What of a side w wide and height high (the caller's units, unit as portTheatreFrameSide's) its swag covers at the
 * top (*top, its height) and its trim at the picture's edge (*inner, its width): the side bars' cards
 * (side_bars.cpp) hang below the one and clear of the other, on the curtain as playbills. */
void portTheatreFrameInsets(float w, float height, float unit, float* top, float* inner);

/* The screening room's curtains (port/include/port/screening.h): the same curtains, swags and trim, drawn closing
 * over the whole picture from both sides, shut 0 (open: nothing drawn) .. 1 (met in the middle, the picture hidden),
 * in the 2D camera (its view loaded here), half the picture's width in 2D units. Without the pictures, plain
 * dark-red cloth. Whatever the frame's own setting: these are the room's. */
void portTheatreFrameCurtains(float shut, float half);

#ifdef __cplusplus
}
#endif

#endif
