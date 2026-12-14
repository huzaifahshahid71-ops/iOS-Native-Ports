#ifndef PORT_PRACTICE_LAG_H
#define PORT_PRACTICE_LAG_H

/* Practice > Simulated lag (port/src/common/practice_lag_pc.c; the page's choice
 * port/settings/features/practice_lag.cpp): offline, every controller's input in a battle reaches the game
 * 50 to 300 ms after it was pressed (the setting practice_lag: 0 off, 1-6 that many 50 ms), as on a slow online
 * link, to practise Superguards and action commands at that timing. The field and the menus outside battles
 * are as ever. Never online (a session on: off, whatever the setting) and never in a replay's playback (its
 * input is what it recorded, held back already). */

#ifdef __cplusplus
extern "C" {
#endif

/* the delay asked for (ms, 0 off), whatever the place */
int portPracticeLagMs(void);
/* held back now: a battle, offline (the overlay's note) */
int portPracticeLagActive(void);
/* DEMOPadRead, after the port's own input and before online's and the replay's: the battle's input held back */
struct PADStatus;
void portPracticeLagPad(struct PADStatus* pads);

#ifdef __cplusplus
}
#endif

#endif
