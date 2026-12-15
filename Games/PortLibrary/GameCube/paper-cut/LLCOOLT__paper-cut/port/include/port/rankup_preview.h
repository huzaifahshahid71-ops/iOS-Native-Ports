#ifndef PORT_RANKUP_PREVIEW_H
#define PORT_RANKUP_PREVIEW_H

/* Rank-up preview ("rankup_preview", on by default, Experimental; port/src/common/rankup_preview_pc.c,
 * port/settings/features/rankup_preview.cpp).
 *
 * Merlon's partner list (and Chet Rippo's rank-up pick, winmgr.c's select types 6 and 7) gets a window of the
 * game's own beside it, under the list's title: the move the partner under the hand learns at its next rank,
 * with its icon, its FP cost and what it does. Everything is read from the game at run time: the partner's move
 * list as the Party tab has it (win_party.c's tables, a Super Paper Mario Pixl's own moves in its place, Paper
 * Mario 64's partner's text when one stands there), the move's name and description through msgSearch (so every
 * language has them), its FP through the battle's own cost (an Archipelago seed's costs too), and the Legend move
 * when Merlon offers Legend rank. Draw only: nothing of the game changes. The hand moves by controller,
 * keyboard, mouse and touch as the list's own does; the window follows it. */

#ifdef __cplusplus
extern "C" {
#endif

/* the setting (and its Experimental switch) */
int portRankupPreviewOn(void);

/* winmgr.c's partner list help, each frame it stands still: party (party.h's id, 1 Goombella .. 7 Ms. Mowz),
 * legend 1 while Merlon is choosing for Legend rank; the room: left x, top y, width w down to bottom (2D units,
 * y up). Posts the window (port/include/port/ui_kit.h): it opens and closes with the list. */
void portRankupPreview(int party, int legend, float x, float top, float w, float bottom);

#ifdef __cplusplus
}
#endif

#endif
