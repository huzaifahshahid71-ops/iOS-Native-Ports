#ifndef PORT_ALBUM_H
#define PORT_ALBUM_H

/* The album (the setting "album", on by default; Experimental "album"; port/src/aurora/album_aurora.c): a tab of
 * the Journal's Progress book with every badge, item and key item. The ones this file has had are drawn with
 * their names and the game's own descriptions; the rest are a "?" and a vague hint, from the game's own place for
 * it (port/include/port/game_tables.h): "Sold in a shop in Glitzville", "In a treasure chest in Hooktail
 * Castle". {A} (a click or a tap on its key) buys the exact hint for the Journal's hint price (Hints for coins'):
 * the kind and the area again, with the room as the randomizer names it.
 *
 * Had: picked up while this file played (pouchGetItem), in the bag, storage or badge list as the book opens, or
 * the game's own pick-up of it done (its flag; not with a randomizer seed, whose places hold other things). Kept
 * per save file in <user>/Album/<game id>/file<n>.txt (the bought hints too), never in the save. Not in replays.
 *
 * Keys: the stick moves on the page of icons, {L}{R} turn the page (badges, then items, then key items), {A} buys
 * the hint, {B} goes back. The mouse and a finger: a click or tap picks an icon, one on the picked one or on the
 * hint key buys, one on the arrows' column turns the page. Logged "[album] ...". */

#ifdef __cplusplus
extern "C" {
#endif

struct WindowWork;

/* the setting on (the Progress book's tab shows) */
int portAlbumOn(void);
/* the tab entered */
void portAlbumOpen(void);
/* once a frame in the tab, the book's top left at (bookX, bookY) in the pointer's units: 0 stay (said and keys:
 * the help's two lines, said in the game's encoding, keys English) */
int portAlbumMain(struct WindowWork* wp, float bookX, float bookY, const char** said, const char** keys);
void portAlbumDisp(struct WindowWork* wp, float bookX, float bookY);
/* the page (from 1) of the pages, for the book's label and arrows */
void portAlbumPage(int* at, int* of);
/* a test's click target ("acell:K" in port/src/common/flows_pc.c): the middle of icon K (from 0) of the page shown,
 * or with K -1 the exact hint's key, in the pointer's units; 0 when the Album tab isn't on screen or K is past the page */
int portAlbumCellAt(int k, float* gx, float* gy);

/* the game side: the pick-ups counted (a hook), the record kept */
void portAlbumInit(void);
void portAlbumFrame(void);

#ifdef __cplusplus
}
#endif

#endif
