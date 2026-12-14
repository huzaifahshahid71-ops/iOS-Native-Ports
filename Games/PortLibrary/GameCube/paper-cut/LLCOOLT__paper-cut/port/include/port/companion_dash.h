#ifndef PORT_COMPANION_DASH_H
#define PORT_COMPANION_DASH_H

/* The second screen's dashboard (docs/SECOND_SCREEN_MENU.md, "The dashboard"): a page of its own on the second
 * screen, drawn with the game's own code and art (the Start menu's boxes and plates, its font, hand and labels, the
 * HUD's banners, faces, numbers and Star Power gauge, the item and badge icons, the Journal's world map, the battle's
 * HP bar) in the second screen's frame (port/src/aurora/companion_menu_aurora.c: the same frame as its Start menu,
 * the game put back exactly after it). Field: the area's map (or the world's), the HUD's values, Party / Items /
 * Badges, the story's next step and buttons to the Start menu's pages. Battle (switches by itself): the enemies'
 * cards (their HP as the game shows it: tattled or Peekaboo), whose turn comes, the Tattle Log's text.
 *
 * What it would change is a tap of the second screen (port/companion.h: a partner, an item on someone, a badge
 * taken off), which the game acts on as input. Its own state (the view, the tab, the cursor) is outside the save
 * states' sections. Plain C. */

#ifdef __cplusplus
extern "C" {
#endif

/* The second screen shows the dashboard (1) or the Start menu (0, the mirror). The first view: Android, the setting
 * "second_screen_view" (0 the dashboard, the default; 1 the Start menu); the desktop's test window, the Start menu.
 * $TTYD_COMPANION_VIEW (dash or menu) over either. The setting changed: its view. */
int portCompanionDashView(void);
/* The view changed (the dashboard's Menu, Journal, Tattle log and Settings; the Start menu's way back): page is the
 * Start menu's tab to open at (win_root.c's ids: 4 the Journal, 5 Settings; -1 where it is). */
void portCompanionDashSetView(int dash, int page);
/* page: the Journal's Tattle Log itself (the Journal tab, then its Tattle Log entry, as A on it) */
#define PORT_COMPANION_DASH_PAGE_TATTLE 104
/* The Start menu's page asked for with the change, once (-1: none). */
int portCompanionDashTakePage(void);

/* Its shape: the AYN Thor's bottom screen, 1240 x 1080 (about 1.15 : 1). Its picture is the frame buffer's top
 * left PORT_COMPANION_DASH_PX x _PY (the game's 640 x 480's units), copied at portCompanionDashCopyScale times that
 * ($TTYD_COMPANION_DASH_SCALE, 1 or 2; 1 by default); it lays out on a canvas of PORT_COMPANION_DASH_UNITS_W x _H
 * (half the Thor's pixels: a unit is 2 of them there), x right and y up from its middle. A presenter's tap at nx, ny
 * (0-1 across the picture) is (nx - 0.5) * UNITS_W, (0.5 - ny) * UNITS_H there. */
#define PORT_COMPANION_DASH_PX 552
#define PORT_COMPANION_DASH_PY 480
#define PORT_COMPANION_DASH_UNITS_W 620.0f
#define PORT_COMPANION_DASH_UNITS_H 540.0f
int portCompanionDashCopyScale(void);

/* --- in the second screen's frame (companion_menu_aurora.c) --- */
/* This frame's input (battle: in a battle now; tap 1 with gx, gy in its canvas's units; button a PORT_COMPANION_BUTTON_*, 0 none), acted on. */
void portCompanionDashMain(int battle, int tap, float gx, float gy, int button);
/* Its picture (CAMERA_2D's draw callback): its own viewport, scissor and projection (its canvas on its part of the
 * frame buffer), then the page. */
void portCompanionDashDisp(int battle);
/* Its battle page's enemy pictures (their models, poses in the frame's own animation work) let go: as its field page
 * starts, and as the Start menu's view runs (the poses it shares). Nothing when none are held. */
void portCompanionDashPicturesFree(void);
/* The Start menu's view: the way back to the dashboard, a plate over its top left ("{B} Dashboard", B on its tab
 * row), drawn over the menu; nonzero for a tap on it. */
void portCompanionDashBackDisp(void);
int portCompanionDashBackAt(float gx, float gy);

#ifdef __cplusplus
}
#endif

#endif
