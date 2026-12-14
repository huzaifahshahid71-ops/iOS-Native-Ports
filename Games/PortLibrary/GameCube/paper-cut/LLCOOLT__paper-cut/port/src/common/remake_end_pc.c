/* The credits on the remake's stage (port/include/port/remake_end.h): the switch end_00.c asks, and its front
 * curtain played through the remake room's placed-record animation (port/settings/hd/remake_3d.cpp); the remake's
 * credits pictures on the stage's back screen, its logos and its THE END (port/settings/hd/remake_credits.cpp). */
#include "port/remake_end.h"
#include "../../settings/hd/remake_3d_internal.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_pouch.h"
#include "port/remake_music.h"
#include <stdio.h>
#include <string.h>

/* the curtain's record in the remake's end_00 (a key: port/remake_names.h) and its animations */
static const char kCurtain[] = "#h4a59b3eba3d0dec9";
/* the curtain's last state played (-1 none): a second Close (the logos closed it already) isn't played again */
static int sCurtain = -1;

/* (asked only by end_00.c, so in end_00: there the remake room in is the credits stage) */
int portRemakeEndStage(void) { return portRemake3dRoomActive() ? 1 : 0; }

void portRemakeEndCurtain(int state) {
    static const char* const kAnim[] = {"Wait", "Open", "Close"};
    if (state < 0 || state > PORT_END_CURTAIN_CLOSE || !portRemakeEndStage()) {
        return;
    }
    if (state == PORT_END_CURTAIN_CLOSE && sCurtain == PORT_END_CURTAIN_CLOSE) {
        return;
    }
    sCurtain = state;
    if (!portRemake3dRecordPlay(kCurtain, kAnim[state], state == PORT_END_CURTAIN_WAIT)) {
        printf("[remake] end_00: no %s placed (the curtain stays at rest)\n", kCurtain);
    }
}

/* CALL(evt_port_end_curtain, state) */
USER_FUNC(evt_port_end_curtain) {
    EvtWord* args = event->args;
    (void)isFirstCall;
    portRemakeEndCurtain((int)evtGetValue(event, args[0]));
    return EVT_RETURN_DONE;
}

/* the roll's game frame (0 at the room's start), the GameCube roll's picture (GW(11) while GW(10) is up; -1
 * before its first), whether it has asked for its last (49, latched), and the logo showing (0 none, 1 Intelligent
 * Systems, 2 Nintendo) at its alpha */
static s32 sRollFrame;
static s32 sRollPicture;
static s32 sRollFinal;
static s32 sLogo;
static s32 sLogoAlpha;

static void endMonitorDisp(CameraId cameraId, void* param) {
    CameraEntry* cam = camGetPtr(cameraId);
    PouchData* pouch = pouchGetPtr();
    /* Ms. Mowz with Mario: in the party, or away from it for now (a save's flags, or $TTYD_PARTY's partyJoin) */
    const s32 mowz = (pouch->partyData[PARTNER_MSMOWZ].flags & (POUCH_PARTY_FLAG_JOINED | POUCH_PARTY_FLAG_AWAY)) != 0;
    (void)param;
    portRemakeCreditsMonitorDraw(cam->view, sRollFrame, sRollFinal, sRollPicture, portRemakeMusicOn(),
                                 pouchGetPartyColor(PARTNER_YOSHI), mowz);
    portRemakeCreditsNamesDraw(sRollFrame);
    if (sLogo > 0) {
        portRemakeCreditsLogoDraw(sLogo - 1, sLogoAlpha);
    }
}

/* CALL(evt_port_end_monitor): each frame, the back screen and the remake's names (never returns; the room's change
 * ends it) */
USER_FUNC(evt_port_end_monitor) {
    s32 shown;
    (void)event;
    if (isFirstCall) {
        sRollFrame = 0;
        sRollPicture = -1;
        sRollFinal = 0;
        sLogo = 0;
        sCurtain = -1;
    } else {
        sRollFrame++;
    }
    /* end_image_main_evt: GW(10) 1 or 2 while picture GW(11) shows; 49 is the last */
    shown = evtGetValue(NULL, GW(10)) != 0;
    if (shown && evtGetValue(NULL, GW(11)) >= 0 && evtGetValue(NULL, GW(11)) < 49) {
        sRollPicture = evtGetValue(NULL, GW(11));
    }
    if (shown && evtGetValue(NULL, GW(11)) == 49) {
        sRollFinal = 1;
    }
    if (portRemakeCreditsOn()) {
        dispEntry(CAMERA_3D, 0.0f, 7, endMonitorDisp, NULL);
    }
    return EVT_RETURN_BLOCK;
}

/* CALL(evt_port_end_logos), on the roll's last picture: the epilogue picture held 2 s, the curtain closes, then each
 * logo fades in (20 frames), holds (150) and fades out (20); the remake's stage script has them between its last
 * picture and THE END ("Corporate Logo"). At once without the remake's pictures (the GameCube's timing). */
USER_FUNC(evt_port_end_logos) {
    enum { kHold = 120, kClosing = 30, kIn = 20, kShow = 150, kOut = 20, kLogo = kIn + kShow + kOut };
    static s32 sT; /* (its own count: the calling script's LW words stay its own) */
    s32 t;
    (void)event;
    if (isFirstCall) {
        sT = 0;
        if (!portRemakeCreditsOn()) {
            return EVT_RETURN_DONE;
        }
    }
    t = sT++;
    if (t == kHold) {
        portRemakeEndCurtain(PORT_END_CURTAIN_CLOSE);
    }
    t -= kHold + kClosing;
    if (t < 0) {
        return EVT_RETURN_BLOCK;
    }
    if (t >= 2 * kLogo) {
        sLogo = 0;
        return EVT_RETURN_DONE;
    }
    sLogo = 1 + t / kLogo;
    t %= kLogo;
    sLogoAlpha = t < kIn ? 255 * t / kIn : t < kIn + kShow ? 255 : 255 * (kLogo - t) / kOut;
    return EVT_RETURN_BLOCK;
}

/* end_00.c's roll, after it writes a name's window text: with the remake's names drawn, the GameCube's go
 * see-through (their windows still open, wait and close, so the roll keeps its timing) */
void portRemakeEndNameText(char* text) {
    static const char kCol[] = "<col f0f0f0ff>";
    char* at;
    if (text == NULL || !portRemakeCreditsNamesOn()) {
        return;
    }
    at = strstr(text, kCol);
    if (at != NULL) {
        memcpy(at + sizeof(kCol) - 4, "00", 2); /* (the colour's alpha) */
    }
}

/* CALL(evt_port_end_free) */
USER_FUNC(evt_port_end_free) {
    (void)event;
    (void)isFirstCall;
    sLogo = 0;
    portRemakeCreditsFree();
    return EVT_RETURN_DONE;
}
