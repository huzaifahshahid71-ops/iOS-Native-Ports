#ifndef PORT_ART_GALLERY_H
#define PORT_ART_GALLERY_H

/* The remake's Art Gallery in the trophy room (ballot #74): with the remake linked (Games and mods > Link the
 * remake), the trophy room's wall (the pedestal's front) has a third page, Art: the remake's concept art and sketches,
 * read from the player's own extracted copy (its ui/gallery folder: one texture set a chapter, the prologue's first,
 * and one of specials), on this device only. Nothing of it is kept on disk: the pieces are read when looked at,
 * unpacked and decoded in memory (port/settings/hd/remake_tex.h's Zstandard, BNTX, block-linear and BC7, written from
 * public format descriptions), and let go when the wall closes.
 *
 * As in the remake, the pieces open one at a time as Star Pieces are found: the file's Star Pieces found (every one
 * the world has, counted by their flags, not the ones in the bag) spread over the pieces in story order, the last
 * opening with the last Star Piece. The page lists every piece ("?" for one still shut, with how many more Star
 * Pieces open it), its thumbnail beside the list; A opens one full screen, L and R step through the open ones.
 *
 * The reader (port/settings/features/art_gallery.cpp) runs on a thread of its own; the trophy room's page
 * (port/src/aurora/trophy_room_aurora.c) asks it each frame. Its switch: "remake_gallery" (Games and mods >
 * Remake, "Art gallery", on by default). Tests: $TTYD_ART_GALLERY_TEST=<piece> opens that piece once the wall is up;
 * logs "[art] ...". */

#ifdef __cplusplus
extern "C" {
#endif

/* the switch on and the remake linked (a folder picked, of a release this reads) */
int portArtGalleryOn(void);
/* the pieces found in the folder: -1 still looking (the first ask starts it), 0 none */
int portArtGalleryCount(void);
/* piece i's group: 0 the prologue, 1-8 the chapters, 9 the specials; and its number in its group (1 the first) */
int portArtGalleryGroup(int i);
int portArtGalleryNumber(int i);
/* piece i as a GX RGBA8 texture (4x4 tiles, padded to whole tiles), its picture's size in w, h and the texture's in
 * texW, texH: thumb 1 its thumbnail, 0 the piece itself (at most 1920 across, made smaller from the remake's own).
 * NULL while it is read (asked for now, on the reader's thread) or when it can't be. The bytes stay as they are
 * while the wall is up (a queued draw may point at them). */
const void* portArtGalleryTexture(int i, int thumb, int* w, int* h, int* texW, int* texH);
/* the wall closed: every piece read let go */
void portArtGalleryRelease(void);

/* The Star Pieces found on this file (their flags), of total; the trophy room's opening rule (portArtGalleryOpen):
 * piece i of count opens once found reaches its share; 0 still shut, with how many more it needs in *more */
int portArtGalleryStarPieces(int* total);
int portArtGalleryOpen(int i, int count, int* more);

#ifdef __cplusplus
}
#endif

#endif
