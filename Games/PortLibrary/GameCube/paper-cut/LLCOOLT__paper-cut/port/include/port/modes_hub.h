#ifndef PORT_MODES_HUB_H
#define PORT_MODES_HUB_H

/* The Start menu's Modes hub (port/src/aurora/modes_hub_aurora.c): where the
 * Modes page is drawn as picture buttons (the title's Modes over the title art),
 * a button for each page of the Modes tab's strip (Party, Battles, Runs, Story,
 * Daily, Shown: port/settings/settings_layout.cpp's GROUP lines; a group still
 * under its older name goes under its page's button), and a button opens that
 * page's list (port/src/aurora/pause_settings_aurora.c).
 *
 * A group with no entry in the hub's table (modes_hub_aurora.c, kButtons)
 * still gets its button, named as its group, with the Modes page's picture:
 * a new mode's group needs only its line in settings_layout.cpp, and a line
 * in kButtons (and a picture in port/assets/luigi/art/recipes/modes_hub.recipe)
 * when it wants a picture or a shorter name of its own. */

#ifdef __cplusplus
extern "C" {
#endif

/* The hub button a group of the Modes tab is shown under: its own, or
 * another group's (a small group folded into a bigger one). English. */
const char* portModesHubButton(const char* group);
/* The button's name on the hub (English): a shorter one than its group's, or the group's. */
const char* portModesHubName(const char* button);
/* The button's picture, made from the disc by recipe at Preparing graphics:
 * 1 and *texObj (a GXTexObj) set, its size in w and h; 0 when there is none
 * (then *icon: one of the game's icons to draw instead, or -1). */
int portModesHubPicture(const char* button, void* texObj, float* w, float* h, int* icon);


/* --- The Modes tab's strip (0.6.0: Party, Battles, Runs, Story, Daily, Shown) and each mode's own page ---------
 * (port/settings/features/mode_pages.cpp: one table of every mode's strip page, its row there and what it needs;
 * port/settings/features/mode_switches.cpp: the modes' own on/off) */

struct PortPauseRow;
struct PortPauseForm;

/* The strip's page a mode (PortModeInfo's id: "boss_rush") is on, and its row there (its own, or the row whose
 * page holds it: the daily seed in This week's). English; NULL: not on the strip
 * (Remix, the map editor and Your levels are in Settings). */
const char* portModeStripPage(const char* id);
const char* portModeStripRow(const char* id);
/* The mode a strip row is (its label, English: "Boss rush"), or NULL (not a mode's row; Daily shop specials has
 * a page but no switch on the Modes shown list). */
const char* portModeIdOfRow(const char* row);
/* A mode's own page, the rows after its own start buttons and options: "Needs" (what it needs, or nothing),
 * "Also at" (its host in the world, when one offers it) and "Hide this mode" (while it is on). row: the page's
 * mode, by its strip row's label. Fills out (at most max; 3 is enough) and returns how many: 0 for a row that is
 * no mode's. The rows are a form's (port/pause_forms.h): the page's builder adds them as its other form rows,
 * with portModePageForm() as their form, so A, a click and a tap on one reach its act as any form row's. */
int portModePageRows(const char* row, struct PortPauseRow* out, int max);
const struct PortPauseForm* portModePageForm(void);
/* 1 once after "Hide this mode" was chosen: the page shown is of a mode now hidden, so the strip comes back */
int portModePageTakeClose(void);
/* A mode's own on/off set (the key the Modes shown checklist sets: mode_on_<id>, or its Experimental switch),
 * saved. host: the world host that asked (its short name, "clerk"), or NULL (the mode's page, the checklist).
 * Prints "[s3] modes: hide <id>", "[s3] modes: host <host> hides <id>" or "[s3] modes: show <id>". 1: a mode. */
int portModeShownSet(const char* id, int on, const char* host);

#ifdef __cplusplus
}
#endif

#endif
