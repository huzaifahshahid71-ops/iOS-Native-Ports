// dispdrv.c: the display driver (DispEntry, dispEntry/dispDraw): per-camera draw callbacks sorted by depth.
#pragma once

#include <dolphin/types.h>
#include "driver/camdrv.h"

typedef void (*DispCallback)(CameraId cameraId, void* param);

typedef struct DispEntry {
    u8 cameraId;           // 0x0, CameraId
    u8 renderMode;         // 0x1
    f32 order;             // 0x4
    DispCallback callback; // 0x8
    void* param;           // 0xC
} DispEntry;

void dispInit(void);
void dispReInit(void);
void dispEntry(CameraId camera, f32 order, s32 renderMode, DispCallback callback, void* param);
void dispSort(void);
void dispDraw(CameraId cameraId);
f32 dispCalcZ(Vec* input);
DispEntry* dispGetCurWork(void);
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
/* PC port: a see-through (render mode 2 or 5) draw on the 3D camera that pictures something solid draws its shape
 * again between these, into the depth alone (its texels of alpha 0x80 and up), when a pass over the 3D scene reads
 * the depth (port/remaster.h portScenePostReadsDepth): Begin returns 0 when nothing is to be drawn, End puts back
 * the entry's own state. Nothing changes on the screen; the pass then sees the picture, not what is behind it. */
int portDispDepthPassBegin(CameraId cameraId);
void portDispDepthPassEnd(void);
/* PC port: an overlay drawn on a 3D camera with a projection of its own and no depth (the Chapter clear banner,
 * eff_stageclear.c) is listed here once; while a pass over the 3D scene reads the depth, its entries are left out
 * of dispDraw (portDispDefer) and drawn after that pass (portDispDrawAfterPost: camdrv.c's camDraw and
 * interp_aurora.c's in-between frames), so the pass doesn't shade them by the scene behind them */
void portDispAfterPost(DispCallback callback);
int portDispDefer(DispEntry* entry);
void portDispDrawAfterPost(void);
/* PC port: an overlay that covers the 3D scene but must stay under the effect cameras (fadedrv.c's fades on the
 * 3D camera: the closing spot, the black and white fades, the white-out) is listed here once; while a pass over the
 * 3D scene reads the depth, those passes (sun shadow, ray-traced lighting, Remaster) run in dispDraw just before
 * its entry instead of before the 2D camera, so they shade the scene and not the fade (rim light outlined the stage
 * through a black fade, ambient occlusion shaded it through a white one). portScenePasses is the 2D camera's place
 * (camDraw, interp_aurora.c, the replay's hook): those passes unless they already ran this view, then bloom;
 * portSceneDepthPasses is the early run (the replay's PORT_INTERP_HOOK_DEPTH_PASSES runs it again). */
void portDispBeforePasses(DispCallback callback);
void portScenePasses(void);
void portSceneDepthPasses(void);
#endif
