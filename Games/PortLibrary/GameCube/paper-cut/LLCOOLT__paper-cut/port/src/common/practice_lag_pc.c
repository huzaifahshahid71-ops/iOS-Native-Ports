/* Practice > Simulated lag: port/include/port/practice_lag.h. */
#include "port/practice_lag.h"
#include "port/labs.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>

#define STEP_MS 50 /* the setting's step: 1 is 50 ms, 6 is 300 */
#define STEPS 6
#define RING 32 /* frames kept (300 ms is 18 at 60 a second) */

static int* sSetting;
static PADStatus sRing[RING][PAD_MAX_CONTROLLERS];
static int sHead;
static int sActive, sFrames;
static unsigned sFrame;
/* the tests' signal: the first presses of A, the frame each was pressed, and the frame it reached the game */
static unsigned sPressedAt[4];
static int sPressedCount, sPressesTold;

static void declare(void) {
    if (sSetting == NULL) {
        sSetting = portSettingsDeclare("practice_lag", 0, 0, STEPS);
    }
}

int portPracticeLagMs(void) {
    declare();
    return portLabOn("practice_lag") ? *sSetting * STEP_MS : 0;
}

/* a battle on screen, this game's own (no session: online every game's timing is its own link's) */
static int battleNow(void) {
    return gp != NULL && gp->inBattle && seqGetSeq() == SEQ_BATTLE;
}

int portPracticeLagActive(void) {
    return sActive;
}

void portPracticeLagPad(PADStatus* pads) {
    const int ms = portPracticeLagMs();
    const int online = ms > 0 && portStateSyncOn();
    const int frames = (ms * 60 + 500) / 1000;
    static int sToldOnline;
    const PADStatus* out;
    int i;
    sFrame++;
    if (online && !sToldOnline) {
        sToldOnline = 1;
        printf("[lag] online: simulated lag off (Practice's, offline only)\n");
        fflush(stdout);
    }
    if (ms <= 0 || online || portReplayPlaying() || !battleNow()) {
        if (sActive) {
            printf("[lag] frame %u: out of the battle: controllers as pressed\n", sFrame);
            fflush(stdout);
        }
        sActive = 0;
        return;
    }
    if (!sActive || frames != sFrames) {
        /* (a new battle, or a new delay: what comes before the first held-back frame is nothing pressed, so no
           press is played twice or left out) */
        for (i = 0; i < RING; i++) {
            int p;
            memset(sRing[i], 0, sizeof(sRing[i]));
            for (p = 0; p < PAD_MAX_CONTROLLERS; p++) {
                sRing[i][p].err = pads[p].err;
            }
        }
        sHead = 0;
        sActive = 1;
        sFrames = frames;
        sPressedCount = sPressesTold = 0;
        printf("[lag] frame %u: a battle: the controllers %d ms (%d frames) behind\n", sFrame, ms, frames);
        fflush(stdout);
    }
    if (sPressedCount < 4 && (pads[0].button & PAD_BUTTON_A) &&
        !(sRing[(sHead + RING - 1) % RING][0].button & PAD_BUTTON_A)) {
        sPressedAt[sPressedCount++] = sFrame;
    }
    memcpy(sRing[sHead], pads, sizeof(sRing[sHead]));
    out = sRing[(sHead + RING - frames) % RING];
    sHead = (sHead + 1) % RING;
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        const s8 err = pads[i].err; /* (a controller there or not: as it is now) */
        pads[i] = out[i];
        pads[i].err = err;
    }
    if (sPressesTold < sPressedCount && (pads[0].button & PAD_BUTTON_A) &&
        !(sRing[(sHead + RING - frames - 2) % RING][0].button & PAD_BUTTON_A)) {
        printf("[lag] a press of A at frame %u reaches the game at frame %u (%u frames held back)\n",
               sPressedAt[sPressesTold], sFrame, sFrame - sPressedAt[sPressesTold]);
        fflush(stdout);
        sPressesTold++;
    }
}
