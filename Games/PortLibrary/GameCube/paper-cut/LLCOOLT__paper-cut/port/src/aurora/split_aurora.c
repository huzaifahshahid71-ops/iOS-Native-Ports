/* Split screen, the picture's side (port/include/port/split_screen.h; the game's side, when to split and
 * what each view shows, is port/src/common/coop_camera_pc.c).
 *
 * The game's frame (camdrv.c camDraw) draws player 1's view: each scene camera (the background, the 3D
 * camera and its two effect cameras) scissored to its half, its picture moved across into that half's
 * middle. Just before the 2D camera the second view is drawn into the other half: the same cameras again,
 * moved to the other players (view and projection), as a redraw that changes nothing (interp_aurora.c's
 * pure redraw: the game's state as after the first view, every draw's changes put back), so the game's
 * own draw runs exactly as it would without it. Cheaper than the first: the render-to-texture cameras
 * (offscreen, shadow) aren't drawn again (the first view's pictures serve both), nor the 3D image camera
 * (fades, curtains: over the whole frame once), nor captures (as in any redraw); ray-traced lighting is off
 * while split, and bloom runs once over both views (camDraw's hook after the 2D camera's turn). Then a line
 * between the halves, fading in with the split (portSplitScreenDivider, after those passes: they redraw the
 * picture). The HUD (2D camera) is the frame's, once: the game's status bar in player 1's half and the same bar
 * for the other view's player in theirs (statuswindow.c portStatusWinDispSplit, hud_aurora.c); second_player_pc.c
 * puts each player's tag in their view (and players 3 and 4 an HP line under the other view's bar).
 *
 * Frame interpolation: the redraw path's in-between frames (interp_aurora.c drawScene) do the same inside
 * their own pure redraw; the replay path records the game's frame, both views, and replays it whole (the
 * second view's draws tagged apart from the first's, so each pairs with its own: interp_replay_aurora.c).
 *
 * $TTYD_SPLIT_STATS=1 (tests): a line every 300 game frames with the game's frame's draw (CPU, ms: camDraw
 * submitting both views) and the second view's share, split or not (a run with the setting off is the
 * baseline); $TTYD_FPS_LOG's work per frame has the GPU's side. */
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "system.h"
#include "wide_x.h"
#include "port/interp_replay.h"
#include "port/pause_settings.h"
#include "port/split_screen.h"
#include "port/stereo.h"
#include "port/view.h"
#include "port/widescreen.h"

void portCamEvalNearFar(CameraEntry* camera); /* camdrv.c */
BOOL portInterpInBetween(void);               /* interp_aurora.c */
void portInterpPureBeginAfter(void);
int portPhotoOn(void); /* photo_mode.cpp */

static int sOn;        /* this frame is split (portSplitScreenFrameBegin) */
static int sView;      /* the view being drawn: 0 player 1's, 1 the others' */
static int sSecond;    /* the second view is being drawn */
static float sAmount;  /* how far split (the line's strength) */
static unsigned sSaved; /* the cameras moved for the view (bits by id) */
static Mtx sKeepView[CAMERA_MAX];
static Mtx44 sKeepProj[CAMERA_MAX];
static Vec sKeepPos[CAMERA_MAX], sKeepAt[CAMERA_MAX];

/* stats ($TTYD_SPLIT_STATS) */
static int sStats = -1;
static Uint64 sFrameFrom, sSecondFrom;
static double sFrameUs, sSecondUs;
static unsigned sStatFrames, sStatSplit;

int portSplitScreenDrawAllowed(void) {
    return portStereoMode() == PORT_STEREO_OFF && !portViewFreeActive() && !portPhotoOn();
}

int portSplitScreenShown(void) {
    return sOn;
}

int portSplitScreenSecondDrawing(void) {
    return sSecond;
}

void portSplitScreenFrameBegin(void) {
    if (sStats < 0) {
        const char* v = getenv("TTYD_SPLIT_STATS");
        sStats = v != NULL && v[0] != '\0' && v[0] != '0';
    }
    sOn = 0;
    sView = 0;
    sSaved = 0;
    if (portSplitScreenSetting()) {
        /* (a draw list that makes extdrv's textures can't be drawn twice: that frame shows one view) */
        sOn = portSplitScreenActive() && portInterpListRedrawable();
        sAmount = sOn ? portSplitScreenAmount() : 0.0f;
    }
    if (sStats && !portInterpInBetween()) {
        sFrameFrom = SDL_GetTicksNS();
    }
}

void portSplitScreenFrameEnd(void) {
    portSplitScreenRestore();
    if (sStats && !portInterpInBetween() && sFrameFrom != 0) {
        sFrameUs += (double)(SDL_GetTicksNS() - sFrameFrom) / 1000.0;
        sStatSplit += sOn;
        if (++sStatFrames >= 300) {
            printf("[split] draw: the game's frame %.2f ms (the second view %.2f ms of it), %u of %u frames split\n",
                   sFrameUs / 1000.0 / sStatFrames, sStatSplit > 0 ? sSecondUs / 1000.0 / sStatSplit : 0.0,
                   sStatSplit, sStatFrames);
            fflush(stdout);
            sFrameUs = sSecondUs = 0.0;
            sStatFrames = sStatSplit = 0;
        }
        sFrameFrom = 0;
    }
    sOn = 0;
}

/* the scene's cameras: the background (scissored only), the 3D camera and its effect cameras (moved too) */
static int sceneCamera(int id) {
    return id == CAMERA_BACKGROUND || id == CAMERA_3D || id == CAMERA_3D_EFFECTA || id == CAMERA_3D_EFFECTB;
}

void portSplitScreenCamera(int cameraId) {
    CameraEntry* cam;
    float c[3], img;
    int side, r;
    u32 x, y, w, h;
    if (!sOn || !sceneCamera(cameraId) || (cam = camGetPtr((CameraId)cameraId)) == NULL) {
        return;
    }
    side = portSplitScreenSide(sView);
    x = cam->scissor[0], y = cam->scissor[1], w = cam->scissor[2], h = cam->scissor[3];
    if (portSplitScreenVertical()) {
        GXSetScissor(side < 0 ? x : x + w / 2, y, side < 0 ? w / 2 : w - w / 2, h);
    } else {
        GXSetScissor(x, side > 0 ? y : y + h / 2, w, side > 0 ? h / 2 : h - h / 2); /* (the EFB's y runs down) */
    }
    if (cameraId == CAMERA_BACKGROUND || (sSaved & (1u << cameraId)) || !portSplitScreenShift(sView, c, &img)) {
        return;
    }
    sSaved |= 1u << cameraId;
    PSMTXCopy(cam->view, sKeepView[cameraId]);
    memcpy(sKeepProj[cameraId], cam->projection, sizeof(Mtx44));
    sKeepPos[cameraId] = cam->cameraPos;
    sKeepAt[cameraId] = cam->cameraAt;
    if (c[0] != 0.0f || c[1] != 0.0f || c[2] != 0.0f) {
        /* the camera moved by c (its own axes): the world's move is c through the view's rotation, turned back */
        Vec d;
        d.x = cam->view[0][0] * c[0] + cam->view[1][0] * c[1] + cam->view[2][0] * c[2];
        d.y = cam->view[0][1] * c[0] + cam->view[1][1] * c[1] + cam->view[2][1] * c[2];
        d.z = cam->view[0][2] * c[0] + cam->view[1][2] * c[1] + cam->view[2][2] * c[2];
        for (r = 0; r < 3; r++) {
            cam->view[r][3] -= c[r];
        }
        cam->cameraPos.x += d.x, cam->cameraPos.y += d.y, cam->cameraPos.z += d.z;
        cam->cameraAt.x += d.x, cam->cameraAt.y += d.y, cam->cameraAt.z += d.z;
    }
    /* the picture moved into its half's middle: x on the screen is the projection's times the widescreen squeeze
       (negative: mirror mode), so the projection's move is the screen's through it */
    if (portSplitScreenVertical()) {
        const float sx = portWidescreenScaleX();
        const float k = sx != 0.0f ? img / sx : img;
        if (cam->projType == GX_PERSPECTIVE) {
            cam->projection[0][2] -= k; /* (x / w: -P00 x / z - P02) */
        } else {
            cam->projection[0][3] += k;
        }
    } else if (cam->projType == GX_PERSPECTIVE) {
        cam->projection[1][2] -= img;
    } else {
        cam->projection[1][3] += img;
    }
}

void portSplitScreenRestore(void) {
    int id;
    for (id = 0; id < CAMERA_MAX; id++) {
        if (sSaved & (1u << id)) {
            CameraEntry* cam = camGetPtr((CameraId)id);
            PSMTXCopy(sKeepView[id], cam->view);
            memcpy(cam->projection, sKeepProj[id], sizeof(Mtx44));
            cam->cameraPos = sKeepPos[id];
            cam->cameraAt = sKeepAt[id];
        }
    }
    sSaved = 0;
}

/* the line between the views, in the 2D camera's units, as strong as the split: after the passes over the whole
   picture (bloom, Remaster and the remake look redraw it, so a line drawn with the second view was painted over),
   under the HUD */
void portSplitScreenDivider(void) {
    CameraEntry* cam2d = camGetPtr(CAMERA_2D);
    const float edge = 304.0f * portWidescreenEdgeScale();
    const u8 a = (u8)(0xE0 * (sAmount < 0.0f ? 0.0f : sAmount > 1.0f ? 1.0f : sAmount));
    if (!sOn || a == 0 || cam2d == NULL || (cam2d->flags & CAM_FLAG_HIDDEN)) {
        return;
    }
    /* (the state the passes leave: colour writes on, no indirect stage, the plain swap table) */
    GXSetColorUpdate(GX_TRUE);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetViewport(cam2d->viewport[0], cam2d->viewport[1], cam2d->viewport[2], cam2d->viewport[3], cam2d->viewport[4],
                  cam2d->viewport[5]);
    GXSetScissor(cam2d->scissor[0], cam2d->scissor[1], cam2d->scissor[2], cam2d->scissor[3]);
    portWidescreenCamera(CAMERA_2D);
    GXSetProjection(cam2d->projection, cam2d->projType);
    if (portSplitScreenVertical()) {
        portPauseBox(-2.0f, 240.0f, 4.0f, 480.0f, (GXColor){0x10, 0x10, 0x18, a});
    } else {
        portPauseBox(-edge, 2.0f, 2.0f * edge, 4.0f, (GXColor){0x10, 0x10, 0x18, a});
    }
}

void portSplitScreenSecondView(void) {
    const int own = !portInterpInBetween(); /* (an in-between frame is a redraw that changes nothing already) */
    Uint64 from = 0;
    int id;
    if (!sOn) {
        return;
    }
    if (sStats && own) {
        from = SDL_GetTicksNS();
    }
    portSplitScreenRestore(); /* the first view's cameras as the game has them */
    if (own) {
        portInterpPureBeginAfter(); /* the game's frame drawn once more, nothing it changes kept */
    }
    portPaperEyeBegin(); /* the paper shadows queued and drawn again (as stereo's second eye) */
    sView = 1;
    sSecond = 1;
    for (id = CAMERA_BACKGROUND; id < CAMERA_2D; id++) {
        CameraEntry* cam = camGetPtr((CameraId)id);
        if (!sceneCamera(id)) {
            continue;
        }
        portInterpCamera(id);
        if (cam->flags & CAM_FLAG_HIDDEN) {
            continue;
        }
        camSetCurNo((CameraId)id);
        GXSetViewport(cam->viewport[0], cam->viewport[1], cam->viewport[2], cam->viewport[3], cam->viewport[4],
                      cam->viewport[5]);
        GXSetScissor(cam->scissor[0], cam->scissor[1], cam->scissor[2], cam->scissor[3]);
        if ((cam->flags & CAM_FLAG_EVAL_NEAR_FAR) && cam->projType == GX_PERSPECTIVE) {
            portCamEvalNearFar(cam);
            MTXPerspective(cam->projection, cam->fovY, cam->aspect, cam->near, cam->far);
        }
        portWidescreenCamera(id);
        portSplitScreenCamera(id);
        GXSetProjection(cam->projection, cam->projType);
        dispDraw((CameraId)id);
        sysDummyDraw(cam->view);
    }
    portSplitScreenRestore();
    portInterpCamera(CAMERA_2D);
    sSecond = 0;
    sView = 0;
    if (own) {
        portInterpPureEnd();
    }
    if (from != 0) {
        sSecondUs += (double)(SDL_GetTicksNS() - from) / 1000.0;
    }
}
