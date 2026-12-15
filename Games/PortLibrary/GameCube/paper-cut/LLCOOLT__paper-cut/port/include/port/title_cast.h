#ifndef PORT_TITLE_CAST_H
#define PORT_TITLE_CAST_H

/* A title screen that follows your file (the setting "title_follows", on by default; Experimental "title_follows";
 * port/src/aurora/title_cast_aurora.c, Aurora builds; src/sequence/seq_title.c calls these). The game's title picture
 * takes the sky of the chapter of the file saved last, and its cast stands small on the grass band under the
 * picture's own painted cast (never over it): Mario (the Play as pick) and the partners that file has, the Shadow
 * Sirens before chapter 1; after the ending the seven Crystal Stars in the sky beside the logo. Nothing changes with
 * no file saved, or under the remake's title. */

#include <dolphin/gx.h>

#ifdef __cplusplus
extern "C" {
#endif

int portTitleCastOn(void);
/* the colour the title picture is drawn in (white: as the game has it) */
GXColor portTitleCastSky(void);
/* drawn over the title picture, in its 2D camera (halfW: the picture's half width, widescreen's included) */
void portTitleCastDisp(float halfW);
/* the title left (seq_titleExit): the poses let go, the file read again next time */
void portTitleCastRelease(void);
/* one Crystal Star (0 the Diamond Star .. 6 the Crystal Star) as the Journal draws it, in the 2D camera (size 1:
 * about 21 across; spin: its turn, degrees); the title's after the ending, the postcards' stamps */
void portCrystalStarDisp(int star, float x, float y, float size, float spin);

#ifdef __cplusplus
}
#endif

#endif
