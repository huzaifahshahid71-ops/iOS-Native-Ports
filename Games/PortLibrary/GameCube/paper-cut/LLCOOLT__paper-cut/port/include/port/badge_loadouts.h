#ifndef PORT_BADGE_LOADOUTS_H
#define PORT_BADGE_LOADOUTS_H

/* The Badges page's loadouts (port/src/aurora/badge_loadouts_aurora.c): src/window/win_badge.c's page of
 * the file's badge loadouts, opened from the Badges page's own Loadouts button (over the list, beside the All
 * Badges tab: up from All Badges and A, a click or a tap on it) or X anywhere on the page (its shortcut), Aurora
 * only. */
#include "port/pause_forms.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const PortPausePage gPortBadgeLoadouts;
/* the button at the page's (xo, yo), the chosen key's cream while the hand is on it (chosen) */
void portBadgeLoadoutsButton(float xo, float yo, int chosen);
/* the button's left edge and top (game units, the page at 0, 0) when moved (the remake's Badges page: on the strip
 * over the list, left of the cost column's tab); not moved: the game's page's place. Drawing, the hand and the
 * pointer all follow it */
void portBadgeLoadoutsButtonPlace(int moved, float left, float top);
/* where the page's hand points at it (game units, the page at 0, 0) */
void portBadgeLoadoutsButtonHand(float* x, float* y);
/* the pointer on it this frame: 1 moved onto it, 2 a click or a tap on it, 0 neither */
int portBadgeLoadoutsButtonPoint(void);
/* the help box's message (a message tag) while the hand is on it */
const char* portBadgeLoadoutsButtonMsg(void);
/* the page is there: the loadouts' Lab (wardrobe_looks) on, or the badge builder on, whose page opens from it
 * (with only the builder: its one row, under its own name) */
int portBadgeLoadoutsPageOn(void);
/* tests: a row of the page by its English label, the button; their middles in game units (flows_pc.c) */
int portBadgeLoadoutsRowAt(const char* want, float* gx, float* gy);
int portBadgeLoadoutsButtonAt(float* gx, float* gy);

#ifdef __cplusplus
}
#endif

#endif
