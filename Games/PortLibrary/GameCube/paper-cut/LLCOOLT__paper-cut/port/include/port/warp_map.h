#ifndef PORT_WARP_MAP_H
#define PORT_WARP_MAP_H

/* The warp map (Practice #4's warp to any room, on a map): a Start menu page
 * in the game's windows and font (port/src/aurora/warp_map_aurora.c).
 *
 * - The world: the Journal's world map (the disc's own w/<lang>/map7.tpl, read
 *   as the Journal reads it), a dot of the Journal's on each area where the
 *   Journal puts it (src/window/win_log.c's tubuDt), the area's name in the
 *   game's text.
 * - An area: its rooms as the game's paper cut-outs on the area's grid, joined
 *   the way their exits join them (port/include/port/area_maps.h, from the
 *   rels' BeroEntry tables), the ways out of the area as stubs.
 * - A room's ways in: the safe spawn first, then each exit by its direction.
 *   A warps there (portRoomWarpRequest: the list's own rules, refused online,
 *   in a replay or out of the field; the run counts as practice).
 * The stick or the D-pad move the cursor to the nearest dot or room that way,
 * the mouse and touch pick (a click on the picked one is A), B goes back a
 * level, X opens the room list (the full settings page, on Practice).
 *
 * Reached from the Practice tab's Warp to a room (its List / Map choice) on the
 * full settings page: the page closes and the Start menu opens on the map.
 * (Tests: the scenario step "practice warpmap" asks for it as the Map button does.)
 *
 * Tests: $TTYD_WARPMAP_AREA=<area> opens on that area's dot; $TTYD_WARPMAP_TOUR=1
 * shows every area in turn once the page opens, a picture of each
 * (warpmap_world_<area>, warpmap_area_<area>), then "[warpmap] tour done". */

#ifdef TTYD_BACKEND_AURORA
#include <dolphin/gx.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* the page can open now: in the field, not online, in a replay or on the second screen */
int portWarpMapAvailable(void);
/* why it can't (English, for the help box or the page), or NULL */
const char* portWarpMapRefusal(void);
/* opens it over the Start menu's Settings tab (the menu is open there) */
void portWarpMapOpen(void);
/* the full settings page's Map: the Start menu opens on the map once the page closes
 * (port/src/common/practice_more_pc.c keeps the request) */
void portWarpMapRequest(void);
int portWarpMapRequested(void); /* 1 once, and clears it (a request older than ten seconds is dropped) */
/* winMain (src/window/win_main.c), the Start menu closed: 1 when it should open on the Settings tab
 * for the map (the request taken) */
int portWarpMapPoll(void);
/* the Settings tab was entered straight (win_root.c) or is shown (pause_settings_aurora.c): 1 when it
 * opened the map */
int portWarpMapOpenIfRequested(void);

/* Fast travel's pages (port/include/port/fast_travel.h), the same map in its travel mode: in the
 * Journal's map (src/window/win_log.c), {A} on a place opens its area with only the rooms Mario
 * has been in (one he can't go to now shaded), then a room's ways in he knows; {A} travels (the
 * menu closes, the trip once Mario has the controls), {B} back to the Journal's map.
 * $TTYD_TRAVEL_AREA=<area> opens that area instead of the cursor's (tests; "gor,nok": each open the next). */
struct WindowWork;
/* 1 when it opened (the place has a room Mario has been in; else the buzzer) */
int portTravelJournalOpen(struct WindowWork* wp, const char* area);
/* why {A} on the place was refused (English; its help box's "pc_menu_travel_why"), until the glove leaves it; or NULL */
const char* portTravelJournalWhy(const char* area);
int portTravelJournalMain(struct WindowWork* wp); /* 0 stay, -1 back to the map, -2 the menu closed */
/* Beside the area's rooms, a column: the Journal's map small (its chapter's, as the Journal shows it) with a
 * paper flag bobbing on the picked place, Mario's place in the Journal's red and the Journal's small dots
 * walking from his place to it; under it the picked room's picture (port/include/port/room_thumbs.h), or its
 * name card with "No picture yet" / "Not visited yet". A room that can't be gone to now says why in the help
 * box as it is picked. Logs "[travel] preview <room>: picture|no picture yet|not visited yet" as it changes. */
/* a room's tile on the open area's page, in the page's units (the flows' "troom:<map>"); 0 when not shown */
int portTravelRoomAt(const char* map, float* gx, float* gy);
/* the ways in list's row N (from 0) on the room's page (the flows' "tway:N"); 0 when not shown */
int portTravelWayAt(int row, float* gx, float* gy);
void portTravelJournalDisp(struct WindowWork* wp, float x, float y);
/* the travel page covers the Journal's map (an area's rooms, its ways in): 1; the special places' list is a window
   over the map, which stays drawn behind it (0) */
int portTravelJournalCoversMap(void);
const char* portTravelJournalMsg(const char* tag); /* the help box's ("pc_menu_travel...") */
/* The special places (port/include/port/special_places.h) from the Journal's map: {X}, or a click or tap on
 * the "{X} Special places" tab above the map's frame (shown with fast travel on once one is seen, not in
 * Console-accurate mode), opens their list in the same page (1; else the buzzer, 0); {A} goes, {B} back. */
int portTravelJournalSpecial(struct WindowWork* wp);
int portTravelJournalSpecialShown(void);
int portTravelJournalSpecialHit(float gx, float gy); /* the map panel's coordinates (portMenuPoint's) */
void portTravelJournalSpecialTab(struct WindowWork* wp, float x, float y); /* mapGX, the map panel at (x, y) */
/* Warp home (port/include/port/niceties.h): with it and fast travel on, {Z} on the Journal's map, or a click or tap
 * on its "{Z} Rogueport" key at the map's foot, asks for Rogueport's plaza (1: asked, the menu closes; 0: refused,
 * the buzzer, and why on the keys' line for a moment). */
int portTravelJournalHomeShown(void);
int portTravelJournalHomeHit(float gx, float gy); /* the map panel's coordinates (portMenuPoint's) */
void portTravelJournalHomeKey(struct WindowWork* wp, float x, float y);
int portTravelJournalHome(struct WindowWork* wp);
#ifdef TTYD_BACKEND_AURORA
/* a place's dot on the Journal's map: dark while fast travel is on and Mario has been in none of its rooms */
GXColor portTravelJournalDot(const char* area, GXColor c);
#endif

#ifdef __cplusplus
}
#endif

#endif
