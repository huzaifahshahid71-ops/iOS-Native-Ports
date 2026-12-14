#ifndef PORT_REMAKE_WORLDMAP_H
#define PORT_REMAKE_WORLDMAP_H

/* Remake menus and windows (docs/REMAKE_ICONS.md): the Journal's world map (src/window/win_log.c, state 10, mapGX)
 * drawn as the Switch remake's, from the pictures Prepare remake windows made from the player's own copy
 * (port/settings/hd/remake_worldmap.inc; port/src/aurora/remake_worldmap_aurora.c draws them). The remake's map is
 * a flat picture, wider than the game's (16:9): its sepia drawing, each chapter's colours over it once that
 * chapter's Crystal Star is Mario's, its dotted roads to each place shown, an oval disc on each place (red, with a
 * glow, under the cursor), the Crystal Stars Mario has, and the Thousand-Year Door over the Palace once it is open.
 * The game's places keep their names, help, fast travel and pins; each sits where the remake's map has that place.
 *
 * Units: the Journal's map units (tubuDt's: x right, y up, from the map's middle). The game's map is 608 x 480 of
 * them; the remake's is drawn 480 high, so portRemakeWorldMapWidth() wide. A set without the map (an older set, a
 * remake folder without the world map layout) leaves the game's map, said once in the log. */

#ifdef __cplusplus
extern "C" {
#endif

/* 1 while the remake's map stands for the game's (Remake menus and windows on, its set has the map) */
int portRemakeWorldMapOn(void);
/* the map's width in its units: 608 the game's, about 853 the remake's (the height is 480 for both) */
float portRemakeWorldMapWidth(void);
/* the Journal's scroll range (win_log.c's scrollX, scrollY): the game's [460 - width, 0] and [-240, 0]; on the
 * remake's map narrower, so its painted part (inside its paper edge: the picture's clear margin and dark rim never
 * show) fills the view at either end */
void portRemakeWorldMapScrollRange(float* xMin, float* xMax, float* yMin, float* yMax);
/* where the game's place `map` (tubuDt's area: "gor", "hou", "eki", "sin"...) is on the remake's map; 0 none */
int portRemakeWorldMapPlace(const char* map, float* x, float* y);
/* a point of the game's map on the remake's, and back (pins are kept in the game's units: either map shows them) */
void portRemakeWorldMapFromGame(float gx, float gy, float* x, float* y);
void portRemakeWorldMapToGame(float x, float y, float* gx, float* gy);
/* the map drawn, its middle at (mx, my) on the 2D camera, inside the game's scissor: the picture, the chapters'
 * colours, the roads and discs of the places shown (the game's by shown(area), as its dots; the remake's own few by
 * the story), the disc of `selected` (an area, NULL none) red and glowing, `dim(area)` the tint of a place's disc
 * (fast travel's places never visited; NULL: none), the Crystal Stars Mario has, the Door; `selected` may also
 * be one of the remake's own places' ids (below) */
void portRemakeWorldMapDisp(float mx, float my, const char* selected, int (*shown)(const char* area),
                            unsigned (*dim)(const char* area));
/* the map's scroll arrow `dir` (0 up, 1 right, 2 down, 3 left) centred at (x, y); 0: none (the game's is drawn) */
int portRemakeWorldMapArrow(int dir, float x, float y);
/* the frame round the map's view (460 x 240, its middle at x, y): the remake's map sheet's rim and its window's inner
 * shadow; 0: none (with the remake's map on, the game's white lines are not drawn either) */
int portRemakeWorldMapFrame(float x, float y);
/* the remake's own places, with no place of the game's (Shhwonk Fortress, the Glitz Pit's arena, the Excess Express,
 * the snowfield by Fahr Outpost, the hills before the fortress: each by its id), shown by
 * the story: the nearest one shown to (x, y) (map units from its middle; *d its distance), NULL none; one's place;
 * the tag of its name for the help box (the game's own where it has one, else Paper Cut's "pc_wm_name_<id>"); its
 * help line is "pc_wm_help_<id>". portRemakeWorldMapMsg: msgdrv.c's "pc_wm_*" tags (Paper Cut's own text, in the
 * player's language: port/assets/lang/<lang>/remake-ui.txt; never the remake's) */
const char* portRemakeWorldMapExtraNear(float x, float y, float* d);
int portRemakeWorldMapExtraPlace(const char* id, float* x, float* y);
const char* portRemakeWorldMapExtraName(const char* id);
const char* portRemakeWorldMapMsg(const char* tag);
/* the map page's window (win_log.c) for tests: 1 while the map page is up and its panel in place, the area named
 * under the cursor in *selected (NULL none; a remake's own place's id too); MapGoto: the cursor put on that area's
 * place, or that remake's own place (0: not up, not shown) */
int portJournalMapState(const char** selected);
int portJournalMapGoto(const char* area);

#ifdef __cplusplus
}
#endif

#endif
