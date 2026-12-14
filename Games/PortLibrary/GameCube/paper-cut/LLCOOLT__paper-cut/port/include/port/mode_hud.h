#ifndef PORT_MODE_HUD_H
#define PORT_MODE_HUD_H

/* The modes' boxes at the top of the picture (port/src/aurora/mode_hud_aurora.c): the boss rush's and a refight's
 * clock, the Pit's round, the raid's bar, the tower's floor, a chapter's or a ghost race's time... drawn by the
 * game in its own look: the item lists' white frame (windowDispGX_Waku_col), the game's font, ink on white.
 *
 *  - Where: at the right edge of the frame (the status bar's coins and Star Points edge, widened with the
 *    widescreen HUD), or the middle; several stack down in the order posted. Their top is under the room the
 *    status bar's rows take when the bar is OPEN (port/hud.h portHudStatusRowsBottomOpen), whether it is out or
 *    not, so a box never moves with the bar's slide in and out (it used to pop between two heights).
 *  - When: in a battle, they come in with the battle's status bar (faded in as it slides in), never over the
 *    curtain before it; in the field at once. Not while a speech bubble or sign is up (its words are at the top),
 *    nor over the Start menu.
 *  - Posting: call portModeHudBox and its rows each frame of the ImGui overlays' pass (a feature's
 *    portModHostAddDraw function, where these boxes used to be drawn with Dear ImGui's font): what a pass posts
 *    is drawn by the game's next frames until the next pass. Texts are UTF-8, already in the menu language
 *    (portTr); the game's encoding is made here.
 *
 * Other overlays at the top (a toast, a notice: port/overlay_place.h portOverlayTopClear) go under these. */

#ifdef __cplusplus
extern "C" {
#endif

/* where a box stands */
#define PORT_MODE_HUD_RIGHT 0
#define PORT_MODE_HUD_CENTRE 1
#define PORT_MODE_HUD_BOTTOM 2 /* low in the middle (a hint), stacked up */
#define PORT_MODE_HUD_LEFT 3   /* at the left edge of the frame, under the HP rows (a race room's runners) */

/* text tones, chosen for ink on the white frame */
#define PORT_MODE_HUD_INK 0    /* the line itself */
#define PORT_MODE_HUD_GOLD 1   /* what to do now, a condition, a kind of floor (the old gold) */
#define PORT_MODE_HUD_GOOD 2   /* ahead, won */
#define PORT_MODE_HUD_BAD 3    /* behind, lost, a red warning */
#define PORT_MODE_HUD_DIM 4    /* a quiet note */
#define PORT_MODE_HUD_BLUE 5   /* a ghost race's time */
#define PORT_MODE_HUD_TITLE 6  /* a box's heading (the raid's boss) */

/* text sizes */
#define PORT_MODE_HUD_NORMAL 0
#define PORT_MODE_HUD_SMALL 1
#define PORT_MODE_HUD_BIG 2

/* a new box (at: PORT_MODE_HUD_RIGHT or _CENTRE), at least minWidth 2D units wide (0: as its text) */
void portModeHudBox(int at, float minWidth);
/* a row of the box: left text, and right text right-aligned on the same row (either may be NULL) */
void portModeHudRow(const char* left, int leftTone, const char* right, int rightTone, int size);
/* a bar across the box: fill 0..1, red (open: it takes damage) or grey-blue (closed), marks evenly spaced lines
 * dividing it (the raid's phases: 4 parts, 3 lines) */
void portModeHudBar(float fill, int open, int parts);

/* A run's result, the same card for every mode: the kit's notice at the top (port/ui_kit.h: the game's window,
 * opening with its sound), up for 8 s of the field once the run's last battle, its black and the room's fade
 * are over (never over "You got N Star Points!" or a load). id names the card; serial counts up with each
 * result (0: none; a new one shows); text is in the game's encoding (portUiGameText/Format). Call it each
 * overlay pass while the result stands. Returns 0 while it waits for the field, 1 while it shows, 2 after. */
int portModeHudResult(const char* id, unsigned serial, const char* gameText);

/* modes_aurora.c, once at start: the game frame's hook */
void portModeHudInit(void);
/* vi_aurora.c, before the overlays' pass: the last pass's boxes give way to this one's */
void portModeHudPass(void);
/* the boxes' bottom as last drawn, as a share of the picture's height from its top (0: none drawn just now) */
float portModeHudBottom(void);
/* the same for the boxes over the 2D units' x0..x1 only (a label at the left stands under the left's and the
   centre's boxes, not under the right's) */
float portModeHudBottomOver(float x0, float x1);
/* the boxes' own bottom (as portModeHudBottom, without what was reserved under them) */
float portModeHudBoxesBottom(void);
/* this frame: keys a mode draws under its box over x0..x1 reach down to bottomY (2D units, y up); the boxes'
   bottom (portModeHudBottom, ...Over) counts them, so the kit's notices at the top go under them */
void portModeHudReserveUnder(float x0, float x1, float bottomY);
/* the low boxes' top as last drawn (2D units, y up; a raid's bar, Boss Rush 2.0's phase line), -1000 when none:
   the kit's low notices (a mode's leave ask) stand over them, not across them */
float portModeHudLowTop(void);
/* the boxes' place: the 2D units' y their top stands at (y up, 240 the top) */
float portModeHudTop(void);

#ifdef __cplusplus
}
#endif

#endif
