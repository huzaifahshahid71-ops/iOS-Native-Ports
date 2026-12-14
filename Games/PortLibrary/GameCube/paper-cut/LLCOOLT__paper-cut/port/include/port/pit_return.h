#ifndef PORT_PIT_RETURN_H
#define PORT_PIT_RETURN_H

/* Back to your Pit floor (the setting "pit_return", off by default; Experimental "pit_return";
 * port/src/aurora/pit_return_aurora.c, Aurora builds; Settings > Extras > After the story).
 *
 * The Pit of 100 Trials was all or nothing: leaving it by a rest floor's pipe (every tenth floor's, back to
 * Rogueport) took the file back to floor 1. Now that pipe keeps the floor (the save word PORT_GSW_PIT_KEPT: the
 * rest floor's tens, 1..9), and the next visit, as Mario lands on floor 1, is asked: down to that rest floor, or
 * from floor 1. The floor is the file's own: one it reached, so its level is the level it had there or more, and
 * a save from before holds none. The mover's way back (ten coins) keeps nothing, as in the game; floor 100's pipe
 * neither (the Pit is done). Not online, nor in a replay. */

#include "evt/evt_cmd.h"

#ifdef __cplusplus
extern "C" {
#endif

/* jon.c's floor_clear (a rest floor's pipe back to Rogueport): the floor kept, before the game clears it */
USER_FUNC(portEvtPitKeep);
/* the frame hook (battlex_aurora.c, beside the seals') */
void portPitReturnInit(void);
/* the rest floor kept on the file in play (10..90), 0 none */
int portPitReturnKept(void);

#ifdef __cplusplus
}
#endif

#endif
