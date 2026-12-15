/* Device check (port/settings/features/device_check.cpp): the game's side, what C++ asks of it. */
#include "port/replay.h"
#include "port/statesync.h"
#include "driver/seqdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "win/win_main.h"

/* the frames shown now are play to measure: a file loaded, in the field or a battle, no Start menu or list open;
 * never online or in a replay (2: refused for good there, 0: not now). Nothing is asked before a file is loaded:
 * the overlay asks from the first presented frame, and online's first look (portStateSyncOn) starts its network,
 * which must wait for the game (a check asked at start, $TTYD_DEVICE_CHECK_START, ended the run at boot) */
int portDeviceCheckPlayable(void) {
    const s32 seq = (s32)seqGetSeq();
    if (gp == NULL || pouchGetPtr() == NULL || (seq != SEQ_GAME && seq != SEQ_BATTLE)) {
        return 0;
    }
    if (portStateSyncOn() || portReplayActive()) {
        return 2;
    }
    return !winCheck();
}
