// Action command help text: displays the short on-screen hint that explains the current action command.
#include "port_hook.h"
#include "battle/battle_ac_help.h"
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include <dolphin/mtx.h>
#ifdef TARGET_PC
#include "mario/mariost.h"
#include "port/menu_tap.h"
/* PC port (port/src/common/ui_kit_pc.c): where the hint box was last drawn (2D units, y up: left, bottom, right,
 * top) and the frame it was, so the port's low notices stand above it while it shows (it is drawn after them: the
 * crowd-control notice was hidden under the stick's hint) */
static f32 sPortAcHelpRect[4];
static u32 sPortAcHelpFrame;
static int sPortAcHelpDrawn;
int portAcHelpRect(float out[4]);
int portAcHelpRect(float out[4]) {
    if (!sPortAcHelpDrawn || gp == NULL || gp->retraceCount - sPortAcHelpFrame > 2) {
        return 0;
    }
    out[0] = sPortAcHelpRect[0];
    out[1] = sPortAcHelpRect[1];
    out[2] = sPortAcHelpRect[2];
    out[3] = sPortAcHelpRect[3];
    return 1;
}
#endif
#ifdef PORT_MODS
#include "port/hooks/src_battle_battle_ac_help.h"
#endif
/** Sets the message id of the action-command hint box shown above the stage (the weapon's acHelpMsg). */
void PORT_HOOKABLE(BattleAcHelpSetHelp)(const char* msg) {
    _battleWorkPointer->acHelpMsg = msg;
}
/**
 * Sets how the action-command hint is drawn: 0 hides it, 1 draws it half transparent, 2 fully opaque.
 * The audience window is only allowed while the hint is hidden.
 */
void PORT_HOOKABLE(BattleAcHelpSetDispType)(s32 type) {
    _battleWorkPointer->acHelpDispType = type;
    switch (type) {
        case 0:
            BattleAudience_WinSetActive(TRUE);
            break;
        default:
            BattleAudience_WinSetActive(FALSE);
            break;
    }
}
/** Empty in the retail games; called once from battle setup. */
void PORT_HOOKABLE(BattleAcHelpInit)(void) {
    // stubbed in retail
}
static void _ac_help_disp(CameraId cameraId, void* param);
/** Per-frame battle hook: queues the hint box draw when a hint is set and shown, except during a First Strike. */
void PORT_HOOKABLE(BattleAcHelpMain)(void) {
    BattleWork* wp = _battleWorkPointer;
    s32* type = &wp->acHelpDispType;
    if (wp->acHelpMsg && *type && !(wp->flags & BATTLE_FLAG_FIRST_ATTACK)) {
        dispEntry(CAMERA_2D, 498.0f, 1, _ac_help_disp, NULL);
#ifdef TARGET_PC
        /* its buttons are the action command's, pressed once the menu has closed, where the field has them: its
         * pictures the field's though a menu is still up (port/include/port/menu_buttons.h) */
        portMenuMarkFieldPictures(0xF);
#endif
    }
    if (_ac_help_disp) {
    }
}
/**
 * Draws the action-command hint: a white framed window near the top of the screen sized to the message,
 * with the text centred inside. Falls back to a "message not found" string when the id is missing.
 */
static void _ac_help_disp(CameraId cameraId, void* param) {
    u16 lines;
    const char* msgs[2]; // FAKE: register-promoted array; one msg pointer differs
    BattleWork* wp = _battleWorkPointer;
    s32 width;
    u8 alpha;
    f32 x;
    f32 y;
    const char** help = &wp->acHelpMsg;
    alpha = 0xFF;
    if (wp->acHelpDispType == 1) {
        alpha = 0x80;
    }
    msgs[0] = msgSearch(*help);
    if (!msgs[0]) {
        msgs[0] = (0, "めっせーじがみつかりません");
    }
    msgs[1] = msgs[0];
    width = FontGetMessageWidthLine(msgs[1], &lines);
    lines++;
    y = 0.0f;
#ifdef TARGET_PC
    {
        /* a help wider than the picture (a translation, Large text, a team attack's buttons drawn as pictures: "ress
         * {A} on Mario's turns..." cut at both sides, r_p2d): its text drawn smaller to fit, the box with it, in
         * the 2D's 4:3 middle every look, screen and HUD size shares */
        const s32 most = 560;
        if (width + 40 > most) {
            const f32 k = (f32)(most - 40) / (f32)width;
            x = -0.5f * (f32)(most - 40);
            windowDispGX_Waku_col(0, (GXColor){0xFF, 0xFF, 0xFF, alpha}, x - 20.0f, (-145.0f) + ((lines - 1) * 29), most,
                                  (lines * 29) + 1, 10.0f);
            sPortAcHelpRect[0] = x - 20.0f;
            sPortAcHelpRect[3] = -145.0f + (f32)((lines - 1) * 29);
            sPortAcHelpRect[2] = x - 20.0f + (f32)most;
            sPortAcHelpRect[1] = sPortAcHelpRect[3] - (f32)(lines * 29 + 1);
            sPortAcHelpFrame = gp != NULL ? gp->retraceCount : 0;
            sPortAcHelpDrawn = 1;
            {
                /* (the text squeezed across only, its height the game's: FontDrawMessage draws at full size
                 * whatever FontDrawScale says, so through a matrix, as the shops' narrow labels are) */
                Mtx m, sc;
                FontDrawStart_alpha(alpha);
                PSMTXTrans(m, x, -148.0f + (f32)((lines - 1) * 29), 0.0f);
                PSMTXScale(sc, k, k < 0.8f ? 0.8f : k, 1.0f);
                PSMTXConcat(m, sc, m);
                FontDrawMessageMtx(m, msgs[1]);
            }
            return;
        }
    }
#endif
    windowDispGX_Waku_col(0, (GXColor){0xFF, 0xFF, 0xFF, alpha}, (x = y - (width / 2)) - 20.0f, (-145.0f) + ((lines - 1) * 29), width + 40, (lines * 29) + 1, 10.0f);
#ifdef TARGET_PC
    sPortAcHelpRect[0] = x - 20.0f;
    sPortAcHelpRect[3] = -145.0f + (f32)((lines - 1) * 29);
    sPortAcHelpRect[2] = x - 20.0f + (f32)(width + 40);
    sPortAcHelpRect[1] = sPortAcHelpRect[3] - (f32)(lines * 29 + 1);
    sPortAcHelpFrame = gp != NULL ? gp->retraceCount : 0;
    sPortAcHelpDrawn = 1;
#endif
    y = -148.0f;
    FontDrawStart_alpha(alpha);
    FontDrawMessage(x, ((s32)y) + ((lines - 1) * 29), msgs[1]);
}

#ifdef PORT_MODS
#include "port/hooks/src_battle_battle_ac_help.inc"
#endif
