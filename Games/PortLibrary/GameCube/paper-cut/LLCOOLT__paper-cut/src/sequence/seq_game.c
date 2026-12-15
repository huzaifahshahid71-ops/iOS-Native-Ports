// Game sequence: the sequence that runs while Mario is in the field.

#include "port_hook.h"
#include "seq/seq_game.h"
#include "driver/fadedrv.h"
#include "evt/evt_fade.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#ifdef PORT_MODS
#include "port/hooks/src_sequence_seq_game.h"
#endif

#ifdef TARGET_PC
#include "port/gameplus.h"
#include "port/toggles.h"
/* this file's own none_key, apart from mariost.h's (static after extern:
 * MSVC-only extension) */
#define none_key seq_game_none_key
#include <stdio.h>
#include "driver/npcdrv.h"
#include "win/win_main.h"

/* A save loaded in a room whose init puts the field battle mode at 7 (#133: hei_12 before the Sun Stone, to keep
 * its Fuzzy still) left Mario walking with every pick-up and exit dead (N_fbatPreventMarioEventChk) until the
 * pause menu's close set it back to 1. evt_bero_info_run sets 1 on a load and returns, and the room's init sets 7
 * after it; a walk-in sets 1 again as it ends, but a load has none. The game only ever loaded in save block rooms,
 * none of which do this; quick resume's and the crash-safe snapshots' Continue loads where Mario stood. So for a
 * while after a load: 7 with Mario free (keys and control, no menu, no scene) for a moment is set to 1, as the
 * walk-in would have. */
#define LOADED_WATCH_FRAMES 300 /* how long after the load */
#define LOADED_FREE_FRAMES 10   /* Mario free that long, with 7 */
static int sLoadedWatch, sLoadedFree;

void portSeqGameLoadedWatch(void) {
    sLoadedWatch = LOADED_WATCH_FRAMES;
    sLoadedFree = 0;
}

static void loadedWatchFrame(void) {
    FieldBattleData* fbat;
    if (sLoadedWatch <= 0) {
        return;
    }
    sLoadedWatch--;
    fbat = fbatGetPointer();
    if (fbat == NULL || fbat->mode != 7 || gp->inBattle || marioStGetSystemLevel() != 0 || winCheck() ||
        !marioChkKey() || !marioChkCtrl()) {
        sLoadedFree = 0;
        return;
    }
    if (++sLoadedFree < LOADED_FREE_FRAMES) {
        return;
    }
    fbatChangeMode(1);
    sLoadedWatch = sLoadedFree = 0;
    printf("[load] %s: field battle mode 7 after the load with Mario free: back to 1\n", gp->currentMapName);
    fflush(stdout);
}
#endif
//.sbss
static OSTime none_key;

/** .sdata */
EVT_BEGIN(maku_spread)
    WAIT_MS(2000)
    CALL(evt_fade_entry, FADE_CURTAIN_LEAVE, 0, 0, 0, 0)
    RETURN
EVT_END()

/** Enters the field sequence: records the time (none_key, otherwise unused here) and clears system level flag 0x10. */
void PORT_HOOKABLE(seq_gameInit)(SequenceWork* wp) {
    none_key = OSGetTime();
    gp->systemLevelFlags &= ~SYSTEM_LEVEL_FLAG_NO_BATTLE;
}

/**
 * Per-frame field sequence.
 * State 0 starts the fade-in (curtain opening after a stage-show intro, else the map or area fade)
 * and resets the next fades to a 300 ms black fade;
 * state 1 keeps the sound listener on the 3D camera and, on a kiosk build after the idle timeout,
 * jumps to the game-over sequence once the fade has finished.
 */
void PORT_HOOKABLE(seq_gameMain)(SequenceWork* wp) {
    CameraEntry *camera, *camera2;
    Vec position;

    switch (wp->state) {
        case 0:
            if ((gp->flags & GLOBAL_FLAG_CURTAIN_OPEN) != 0) {
                fadeEntry(FADE_IN_WHITE_2D, 900, (GXColor){0, 0, 0, 0xFF});
                evtEntryType(maku_spread, 0, 0, 0);
                gp->flags &= ~GLOBAL_FLAG_CURTAIN_OPEN;
            } else if (!gp->didAreaChange) {
#ifdef TARGET_PC
                gp->mapFadeOutType = portPageTurnArrive(gp->mapFadeOutType); /* page-turn transitions (port/toggles.h) */
#endif
                fadeEntry(gp->mapFadeOutType, gp->mapFadeOutDuration, (GXColor){0, 0, 0, 0xFF});
            } else {
#ifdef TARGET_PC
                gp->areaFadeOutType = portPageTurnArrive(gp->areaFadeOutType);
#endif
                fadeEntry(gp->areaFadeOutType, gp->areaFadeOutDuration, (GXColor){0, 0, 0, 0xFF});
            }
            gp->mapFadeOutType = FADE_IN_BLACK;
            gp->mapFadeOutDuration = 300;
            gp->areaFadeOutType = FADE_IN_BLACK;
            gp->areaFadeOutDuration = 300;
            wp->state++;
#ifdef TARGET_PC
            portRetryPoint(); // Enhancements: a room's entry, for a retry on Game Over
#endif
            break;

        case 1:
            if (gp->flags & GLOBAL_FLAG_KIOSK && gp->flags & GLOBAL_FLAG_KIOSK_TIMEOUT && fadeIsFinish() && !seqCheckSeq()) {
                gp->flags &= ~GLOBAL_FLAG_KIOSK_TIMEOUT;
                seqSetSeq(SEQ_GAME_OVER, NULL, NULL);
            }
            marioGetPtr(); // unused
            camera = camGetPtr(CAMERA_3D);
            position = camera->cameraPos;
            camera2 = camGetPtr(CAMERA_3D);
            psndSetPosDirListener(&position, camera2->viewYaw);
#ifdef TARGET_PC
            loadedWatchFrame();
#endif
            break;
    }
}

/** Leaves the field sequence; clears GLOBAL_FLAG_SKIP_MAP_EVENTS so the next map runs its events. */
void PORT_HOOKABLE(seq_gameExit)(SequenceWork* wp) {
    gp->flags &= ~GLOBAL_FLAG_SKIP_MAP_EVENTS;
}

#ifdef PORT_MODS
#include "port/hooks/src_sequence_seq_game.inc"
#endif
