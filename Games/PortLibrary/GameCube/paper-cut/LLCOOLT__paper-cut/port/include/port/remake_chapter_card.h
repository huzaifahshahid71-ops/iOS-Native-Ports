#ifndef PORT_REMAKE_CHAPTER_CARD_H
#define PORT_REMAKE_CHAPTER_CARD_H
/* Chapter cards in the remake's style (the setting "remake_chapter_cards", on by default; Experimental
 * "remake_chapter_cards"; Graphics > Remake look and HD, shown with the remake linked). With the remake's menus and
 * windows on, a chapter's title card (rels/sys/src/sys.c, the sys_01 room: "Chapter 1" and its subtitle) comes in as
 * the remake's interlude cards do: hung from the top of the screen on its cord and unrolled down, by the motion of the
 * remake's own interlude layout (the one its END OF CHAPTER hangs from, remake_fx_stageclear.h), read at run time from
 * the player's own copy. Paper Cut keeps none of its numbers; without the layout (no remake linked, or another copy)
 * the card is the game's. TTYD_REMAKE_GC_CHAPTER (anything but "0") keeps the game's. A first version: the card's
 * letters and their fly-in stay the game's.
 * port/src/common/remake_chapter_card_pc.c. */

#ifdef __cplusplus
extern "C" {
#endif

struct CameraEntry;

/* sys.c's display_func, each draw: the view to draw the card with into out (the camera's, the card hung and unrolled
 * by the remake's motion; started: the card's letters have begun, the curtain open). 1 when it is the remake's motion,
 * 0 the camera's own view copied. */
int portRemakeChapterCardView(const struct CameraEntry* camera, int started, float (*out)[4]);

#ifdef __cplusplus
}
#endif

#endif
