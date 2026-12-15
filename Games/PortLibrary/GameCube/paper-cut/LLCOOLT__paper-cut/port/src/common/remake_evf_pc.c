/* The remake look's event screen filters (port/include/port/remake_evf.h): the game's side. The script commands and
 * the envdrv.c / eff_starstone.c hooks hand their moment to the core (port/settings/features/room_eventfilter.cpp),
 * which does nothing while the deferred path is off. None of them waits: the GameCube's timing is kept. */
#include "port/remake_evf.h"

#include "driver/camdrv.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mariost.h"
#include <dolphin/gx.h>

unsigned portRemakeEvfRetrace(void) {
    return gp != NULL ? (unsigned)gp->retraceCount : 0u;
}

int portEvtRemakeEvfStarWhite(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    (void)isFirstCall;
    portRemakeEvfCmd(evtGetValue(event, args[0]) != 0 ? PORT_EVF_STAR_WHITE_ON : PORT_EVF_STAR_WHITE_OFF, 0.0f, 0.0f,
                     0.0f);
    return EVT_RETURN_DONE;
}

int portEvtRemakeEvfBattleBlur(struct EventEntry* event, int isFirstCall) {
    (void)event;
    (void)isFirstCall;
    /* (EventBattleRadialBlur's defaults, as every pilot caller passes them) */
    portRemakeEvfCmd(PORT_EVF_BATTLE_BLUR, 0.5f, 0.5f, 0.7f);
    return EVT_RETURN_DONE;
}

int portEvtRemakeEvfBlurPulse(struct EventEntry* event, int isFirstCall) {
    (void)event;
    (void)isFirstCall;
    portRemakeEvfCmd(PORT_EVF_BLUR_PULSE, 0.0f, 0.0f, 0.0f);
    return EVT_RETURN_DONE;
}

int portEvtRemakeEvfFeedback(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    (void)isFirstCall;
    if (gp != NULL && !gp->inBattle) {
        portRemakeEvfCmd(PORT_EVF_FEEDBACK_ON, (float)evtGetValue(event, args[0]),
                         evtGetValue(event, args[1]) != 0 ? 1.0f : 0.0f, 0.0f);
    }
    return EVT_RETURN_DONE;
}

void portRemakeEvfEnvBlurOn(int type, int msec) {
    /* (the field's only: a battle's stage has no remake room frame) */
    if (gp != NULL && !gp->inBattle) {
        portRemakeEvfCmd(PORT_EVF_FEEDBACK_ON, (float)msec, type != 0 ? 1.0f : 0.0f, 0.0f);
    }
}

void portRemakeEvfEnvBlurOff(void) {
    if (gp != NULL && !gp->inBattle) {
        portRemakeEvfCmd(PORT_EVF_FEEDBACK_OFF, 0.0f, 0.0f, 0.0f);
    }
}

int portRemakeEvfEnvBlurOwns(void) {
    return gp != NULL && !gp->inBattle && portRemakeEvfFeedbackOwns();
}

void portRemakeEvfReset(void) {
    portRemakeEvfCmd(PORT_EVF_RESET, 0.0f, 0.0f, 0.0f);
}

static int sStarMarking;

int portRemakeEvfStarstoneMarkBegin(void) {
    if (!portRemakeEvfMarkWanted(PORT_EVF_MARK_STARSTONE)) {
        return 0;
    }
    /* (the 3D cameras draw with alpha writes off: on for the mark, put back after, as the room light's marks) */
    GXSetAlphaUpdate(GX_TRUE);
    GXSetDstAlpha(GX_ENABLE, portRemakeEvfMaskAlpha());
    sStarMarking = 1;
    return 1;
}

void portRemakeEvfStarstoneMarkEnd(void) {
    int cam;
    if (!sStarMarking) {
        return;
    }
    sStarMarking = 0;
    GXSetDstAlpha(GX_DISABLE, 0);
    cam = camGetCurNo();
    GXSetAlphaUpdate(cam == CAMERA_3D || cam == CAMERA_3D_EFFECTA || cam == CAMERA_3D_EFFECTB ? GX_FALSE : GX_TRUE);
}
