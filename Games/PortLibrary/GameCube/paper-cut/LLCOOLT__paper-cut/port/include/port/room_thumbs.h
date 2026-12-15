#ifndef PORT_ROOM_THUMBS_H
#define PORT_ROOM_THUMBS_H

/* The rooms' small pictures for fast travel's map (port/src/aurora/room_thumbs_aurora.c): what a room looks
 * like, so the player sees where a trip goes.
 *
 * Taken, never shipped: on each visit to a room of the area maps (port/include/port/area_maps.h), once the
 * field has been quiet a while (Mario has his controls, no Start menu or message, no fade, no scene, no
 * battle, the HUD closed), the picture as shown (aurora_capture_picture: the game's picture, not Paper Cut's
 * overlay windows) is cut to 4:3 from its middle, made small (128 x 96) and saved as <user>/thumbs/<room>.png
 * (the room by the area maps' six letters, "gor_01"). Nothing of a room never visited is drawn or loaded. Not
 * in a replay, not as Peach or Bowser, not on a picture that comes back black (a fade the checks missed: taken
 * again a little later).
 *
 * Tests: "[thumbs] <room> taken (<w>x<h>, ...)" on each picture saved; $TTYD_THUMBS_STEADY=<frames> for the
 * quiet stretch (default 45). */

#ifdef __cplusplus
extern "C" {
#endif

/* the frame hook (battlex_aurora.c, beside the Scrapbook's) */
void portRoomThumbsInit(void);
/* Draws room's picture (a table name, "gor_01") with its top-left at (x, y), w x h, in the 2D camera's units.
 * 0 when it has none (never visited since pictures were taken, or not read yet): nothing drawn. */
int portRoomThumbDraw(const char* room, float x, float y, float w, float h);

#ifdef __cplusplus
}
#endif

#endif
