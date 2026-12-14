#ifndef PORT_REMAKE_FILESELECT_H
#define PORT_REMAKE_FILESELECT_H
/* Remake menus and windows: the title screen's Press Start and the file select (src/sequence/seq_title.c,
 * src/sequence/seq_load.c) as the remake's title and save-slot layouts have them, on the
 * game's own places, cursor, mouse and touch boxes. Every place, size and motion is read at run time from the
 * player's own remake files (port/include/port/remake_layout.h); the pictures are the set's ("title / file select"
 * rows of remake_ui_table.inc). The save files' cards themselves are port/settings/hd/remake_slots.cpp's.
 * port/src/aurora/remake_fileselect_aurora.c; the headless build has none (the game's look). */

#ifdef __cplusplus
extern "C" {
#endif

/* the file select drawn so: the remake's slot cards on (portRemakeSlotsOn), the remake's save-slot layout there, and
 * TTYD_REMAKE_GC_FILESELECT not set (to anything but "0": the game's window, words and arrow, for comparing) */
int portRemakeFileSelectOn(void);
/* the file select's prompt (msg, the game's words) on the remake's hanging window (SlotSelect_Wdw on its two cords)
 * where the game's box is (500 wide, its words' line 192 down to 160), dropping in by SaveSlot_Layout_Wdw_In each
 * time the words change. 0 when off (the game's box then) */
int portRemakeFileSelectPrompt(const char* msg);
/* a played save file's card extras, as SaveSlot's panes place them about the card's middle (cx, cy; k game units a
 * remake unit, tinted rgba as the card is): the player's face (Icon_MAR, Mario's look by his worn emblems; the
 * Play as pick's own face where the remake has one), the partner's face (Icon_Party, Yoshi in his colour) and the
 * cleared medal on the tab (Icon_Clear). save: the slot's CardSaveSlot data (cardmgr.h). Returns the card's x
 * (game units from cx) the slot's words must end before (the faces' left), or 0 when nothing was drawn */
float portRemakeFileSelectCard(float cx, float cy, float k, const void* saveData, const unsigned char* rgba);
/* the left of the slot's words (game units from the card's middle; Txt_Level's left) */
float portRemakeFileSelectTextLeft(float k);
/* the copy's arrow from save file src to dst (0-3: the game's top left, top right, bottom left, bottom right) as
 * the remake draws it: the source card's own arrow (Arrow_Slot<n>: Side, UnderTop or Diagonal) at its corner.
 * cx, cy: the four cards' middles; k as above. 0 when off (the game's arrow then) */
int portRemakeFileSelectCopyArrow(int src, int dst, const float* cx, const float* cy, float k);
/* the title's Press Start, each draw: its alpha (0-255) as the remake's Txt_Access fades in once (Title_Access_In)
 * while the title's fade (fadeAlpha, 0-1) comes up, and then stays, instead of the game's pulse (gameAlpha);
 * gameAlpha when off (TTYD_REMAKE_GC_TITLE, Remake menus and windows off, no title layout) */
int portRemakeTitlePressAlpha(int gameAlpha, float fadeAlpha);

/* ---- The remake's title (Remake menus and windows on, its title logo and title layouts there, and
 * TTYD_REMAKE_GC_TITLE not set): the logo drops in and leaves by its layout's own motions (in and out), the
 * credit line (the remake's own words, made at Prepare) fades in under it once the logo has landed,
 * Press Start sits on Txt_Access, and the way into the file select is the remake's: the centre curtain comes down
 * over the title and goes up on the file select, the memory card check loading without its messages. Each place and
 * motion is read at run time; the moments are the game's own (the title's states). Off: the game's title */
int portRemakeTitleOn(void);
/* each title frame (seq_title.c titleMain, the game's 60 a second), with its state (0-3 coming up, 10-12 into the
 * file select, 20-21 into the opening) */
void portRemakeTitleTick(int state);
/* the logo's middle (x, y on the 2D camera) and size (w x h; 0 while it is not in yet): 1, or 0 off (the game's
 * logo). halfW: the frame's half width on the 2D camera (a narrower frame than the remake's shrinks it) */
int portRemakeTitleLogoPlace(float halfW, float* x, float* y, float* w, float* h);
/* the logo drawn there (the set's whole picture of it): 1, or 0 off or not made (the game's logo) */
int portRemakeTitleLogoDisp(float halfW);
/* the credit line under the logo: 1 drawn (or not yet in), 0 off or its words not made (the game's own credit) */
int portRemakeTitleDevelopedDisp(float halfW);
/* Press Start's middle on the 2D camera (Txt_Access): 1 with y, 0 off */
int portRemakeTitlePressY(float* y);
/* the title's frames (the game's 60 a second) since its logo began to come in; -1 while the title comes up */
float portRemakeTitleLogoFrame(void);
/* the logo has gone out (the logo's out motion ended; at once without the layout) */
int portRemakeTitleOutDone(void);
/* the title brought the centre curtain down (seq_title.c, state 10): the file select raises it (Take: once) and the
 * memory card check loads quietly while it is down (Down) */
void portRemakeTitleCurtainSet(int down);
int portRemakeTitleCurtainTake(void);
int portRemakeTitleCurtainDown(void);

#ifdef __cplusplus
}
#endif
#endif
