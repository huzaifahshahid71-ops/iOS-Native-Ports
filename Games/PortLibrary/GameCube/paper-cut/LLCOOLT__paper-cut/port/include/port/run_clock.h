#ifndef PORT_RUN_CLOCK_H
#define PORT_RUN_CLOCK_H

/* A mode run's clock in ms (the Pit of 1000, the Roguelike, Chapter select, the Pit in co-op, the boss rush and the
 * Modes' timed runs; the Paper Tower's towerMs is the same): the game's own lockstep clock (port/platform.h's
 * portLockstepClock), the real clock for a player, and under $TTYD_FAST, a replay or an online shared battle the
 * virtual one, a 60 Hz frame a retrace. On SDL_GetTicks a test on a busy machine timed the machine, not the game:
 * a Pit of 1000 run left after the same 24242 frames read 10:38 where its golden read 2:53, and its result notice
 * was gone before the continued run's picture. Saved times (a kept run's ms) carry on from either. */
#include <dolphin/os.h>
#include "port/platform.h"

static inline unsigned long long portRunClockMs(void) {
    return (unsigned long long)OSTicksToMilliseconds((OSTime)portLockstepClock());
}

#endif
