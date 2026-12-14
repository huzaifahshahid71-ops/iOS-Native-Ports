#ifndef PORT_COMMUNITY_GOAL_H
#define PORT_COMMUNITY_GOAL_H

/* The weekend goal (Experimental: lab "weekend_goal"; the setting community_goal, Multiplayer > Notes and echoes,
 * OFF by default: nothing is sent until the player turns it on; port/settings/features/community_goal.cpp,
 * the relay's /goal: docs/ONLINE_RELAY.md "The weekend goal"). One shared target each weekend for everyone who
 * joins ("2,000 Superguards"), from a rotation the game and the relay both know. What the player does that
 * weekend (Friday to Sunday, UTC), counted from Paper Cut's own lifetime stats on this device (port/stats.h), is
 * added on Paper Cut's relay once a session (15 minutes into play, or Send now), never more; the board reads the
 * total at most every 10 minutes, only while it is looked at. A weekend helped whose goal is met, or three weekends
 * helped, gives the Wardrobe's Weekend colours (the Playbill's unlock "look.community").
 *
 * Its board: the Box Office (the Start menu's Modes, Every day; the Pianta Parlor's usher opens it), where Join in
 * turns the setting on; and under the setting on the settings page.
 *
 *   <user>/weekend_goal.txt   the device's token (16 hex digits, made once: the relay keeps only its hash), this
 *                             weekend's start count and what was sent, the weekends helped and met
 *
 * Logs "[goal] ...". Tests: $TTYD_GOAL_NOW=<unix seconds> the clock, $TTYD_GOAL_SEND_AFTER=<seconds> the wait before
 * the session's send (900). */

#include "port/pause_forms.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The Box Office's rows (playbill.cpp's form, after this week's bill), their ids from base; and a row's act */
int portGoalBoxRows(PortPauseRow* out, int max, int base);
const char* portGoalBoxAct(int row, int dir);
#define PORT_GOAL_BOX_ROWS 4

#ifdef __cplusplus
}
#endif

#endif
