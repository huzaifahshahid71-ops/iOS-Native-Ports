/* Player 2 in their own window, Aurora side (port/include/port/p2_window.h; GitHub #52).
 *
 * Before player 1's scene draws, draws the scene cameras from player 2's viewpoint into the EFB (full screen,
 * no half-screen scissor), copies and clears the EFB with GXCopyTex(..., GX_TRUE) into an AuroraReadbackStream,
 * and hands the untiled RGBA8 pixels to portP2WindowPresentFrame for the second SDL window. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <aurora/gfx.h>
#include <stdlib.h>
#include <string.h>

#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "system.h"
#include "port/p2_window.h"
#include "port/widescreen.h"

GXRenderModeObj* DEMOGetRenderModeObj(void);
void portCamEvalNearFar(CameraEntry* camera);
BOOL portInterpInBetween(void);
void portInterpPureBeginAfter(void);
void portInterpPureEnd(void);
void portInterpCamera(int cameraId);
int portInterpListRedrawable(void);
void portPaperEyeBegin(void);

static AuroraReadbackStream sStream;
static u8 sCopyId;
static u64 sKey;
static u8* sTiles;
static u8* sRgba;
static u32 sAllocW, sAllocH;
static int sInFlight;
static u32 sInFlightW, sInFlightH;

static int sceneCamera(int id) {
    return id == CAMERA_BACKGROUND || id == CAMERA_3D || id == CAMERA_3D_EFFECTA || id == CAMERA_3D_EFFECTB;
}

static void untile(const u8* tex, u8* rgba, u32 w, u32 h) {
    u32 tx, ty, i;
    const u32 cols = w / 4;
    const u32 rows = h / 4;
    for (ty = 0; ty < rows; ty++) {
        for (tx = 0; tx < cols; tx++) {
            const u8* t = tex + (ty * cols + tx) * 64;
            for (i = 0; i < 16; i++) {
                const u32 x = tx * 4 + (i & 3), y = ty * 4 + (i >> 2);
                u8* o = rgba + (y * w + x) * 4;
                o[0] = t[i * 2 + 1];
                o[1] = t[32 + i * 2];
                o[2] = t[32 + i * 2 + 1];
                o[3] = 0xFF;
            }
        }
    }
}

static void collect(void) {
    AuroraReadbackDest dest;
    size_t bytes;
    if (!sInFlight || sInFlightW == 0 || sInFlightH == 0) {
        return;
    }
    bytes = (size_t)sInFlightW * (size_t)sInFlightH * 4;
    if (sAllocW != sInFlightW || sAllocH != sInFlightH) {
        free(sTiles);
        free(sRgba);
        sTiles = (u8*)malloc(bytes);
        sRgba = (u8*)malloc(bytes);
        sAllocW = sInFlightW;
        sAllocH = sInFlightH;
    }
    if (sTiles == NULL || sRgba == NULL) {
        sInFlight = 0;
        return;
    }
    dest.key = sKey;
    dest.dest = sTiles;
    dest.size = (u32)bytes;
    dest.found = GX_FALSE;
    if (AuroraReadbackGet(sStream, &dest, 1) && dest.found) {
        untile(sTiles, sRgba, sInFlightW, sInFlightH);
        portP2WindowPresentFrame(sRgba, (int)sInFlightW, (int)sInFlightH);
        sInFlight = 0;
    }
}

void portP2WindowCapture(void) {
    GXRenderModeObj* rmode = DEMOGetRenderModeObj();
    float c[3];
    Mtx keepView[CAMERA_MAX];
    Vec keepPos[CAMERA_MAX], keepAt[CAMERA_MAX];
    unsigned saved = 0;
    int id, own;
    u32 w, h;
    AuroraReadbackCopySrc src;

    if (!portP2WindowActive() || !portInterpListRedrawable() || rmode == NULL) {
        return;
    }
    collect();
    if (!portP2WindowShift(c)) {
        return;
    }
    own = !portInterpInBetween();
    if (own) {
        portInterpPureBeginAfter();
    }
    portPaperEyeBegin();

    for (id = CAMERA_BACKGROUND; id < CAMERA_2D; id++) {
        CameraEntry* cam = camGetPtr((CameraId)id);
        int r;
        if (!sceneCamera(id) || cam == NULL) {
            continue;
        }
        portInterpCamera(id);
        if (cam->flags & CAM_FLAG_HIDDEN) {
            continue;
        }
        if (id != CAMERA_BACKGROUND && (c[0] != 0.0f || c[1] != 0.0f || c[2] != 0.0f)) {
            Vec d;
            saved |= 1u << id;
            PSMTXCopy(cam->view, keepView[id]);
            keepPos[id] = cam->cameraPos;
            keepAt[id] = cam->cameraAt;
            d.x = cam->view[0][0] * c[0] + cam->view[1][0] * c[1] + cam->view[2][0] * c[2];
            d.y = cam->view[0][1] * c[0] + cam->view[1][1] * c[1] + cam->view[2][1] * c[2];
            d.z = cam->view[0][2] * c[0] + cam->view[1][2] * c[1] + cam->view[2][2] * c[2];
            for (r = 0; r < 3; r++) {
                cam->view[r][3] -= c[r];
            }
            cam->cameraPos.x += d.x, cam->cameraPos.y += d.y, cam->cameraPos.z += d.z;
            cam->cameraAt.x += d.x, cam->cameraAt.y += d.y, cam->cameraAt.z += d.z;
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
        GXSetProjection(cam->projection, cam->projType);
        dispDraw((CameraId)id);
        sysDummyDraw(cam->view);
    }

    for (id = 0; id < CAMERA_MAX; id++) {
        if (saved & (1u << id)) {
            CameraEntry* cam = camGetPtr((CameraId)id);
            PSMTXCopy(keepView[id], cam->view);
            cam->cameraPos = keepPos[id];
            cam->cameraAt = keepAt[id];
        }
    }
    portInterpCamera(CAMERA_2D);
    if (own) {
        portInterpPureEnd();
    }

    w = rmode->fbWidth & ~3u;
    h = rmode->efbHeight & ~3u;
    if (w == 0 || h == 0) {
        return;
    }
    if (sStream == 0) {
        sStream = AuroraReadbackCreateStream();
    }
    GXSetViewport(0.0f, 0.0f, (f32)rmode->fbWidth, (f32)rmode->efbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetTexCopySrc(0, 0, (u16)w, (u16)h);
    GXSetTexCopyDst((u16)w, (u16)h, GX_TF_RGBA8, GX_FALSE);
    GXCopyTex(&sCopyId, GX_TRUE);
    if (!sInFlight) {
        src.key = ++sKey;
        src.src = &sCopyId;
        if (AuroraReadbackCaptureCopies(sStream, &src, 1)) {
            sInFlight = 1;
            sInFlightW = w;
            sInFlightH = h;
        }
    }
}
