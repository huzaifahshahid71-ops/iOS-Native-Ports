// Display driver: queues draw callbacks per camera with a render mode and depth each frame, sorts
// them and calls them in order.

#include "driver/dispdrv.h"
#include "memory.h"
#include "system.h"
#include <dolphin/mtx.h>
#include <string.h>
#include "driver/fadedrv.h"
#include "version.h"
#ifdef TARGET_PC
#include "port/hud.h"
#include "port/remake_fx.h"
#include "port/toggles.h"
#endif
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
#include "port/interp_replay.h"
#include "port/remaster.h"
#include "port/split_screen.h"
#include "port/stereo.h"
#include "port/widescreen.h"
#include <dolphin/gx.h>
#include <stdlib.h>
static void portDispPassesBefore(DispEntry* entry);
#endif

#define DISP_MAX_ENTRIES 1024

//.sdata
f32 offset_tbl[] = {
    400000.0f, 400000.0f, 600000.0f, 100000.0f, 100000.0f,
    300000.0f, 900000.0f, 1100000.0f, 1000000.0f, 500000.0f,
#if VERSION >= VERSION_JP
    700000.0f //700K new in retail
#endif
};

//.sbss
DispEntry* currentWorkPtr;
s32 entry_n;
DispEntry** pSortWork;
DispEntry* pDispWork;

// local prototypes
static s32 _sort(const void* sortA, const void* sortB);

/** Allocates the display list of 1024 draw requests and its sort table at boot. */
void dispInit(void) {
    pDispWork = __memAlloc(HEAP_DEFAULT, sizeof(DispEntry) * DISP_MAX_ENTRIES);
    pSortWork = __memAlloc(HEAP_DEFAULT, sizeof(DispEntry*) * DISP_MAX_ENTRIES);
    memset(pDispWork, 0, sizeof(DispEntry) * DISP_MAX_ENTRIES);
    memset(pSortWork, 0, sizeof(DispEntry*) * DISP_MAX_ENTRIES);
    entry_n = 0;
}

/** Empties the display list at the start of each frame. */
void dispReInit(void) {
    entry_n = 0;
}

/**
 * Queues a draw callback for camera camId this frame.
 * renderMode picks the blend, alpha test and depth setup (0 opaque, 1 alpha-tested, 2/5 translucent,
 * 3/4 no depth) and a base depth from offset_tbl;
 * order shifts it within that band (translucent modes draw far to near, the rest near to far).
 * NaN orders are dropped. The JP and later releases add translucent modes 9 and 10.
 */
void dispEntry(CameraId camId, f32 order, s32 renderMode, DispCallback callback, void* param) {
    DispEntry* entry = &pDispWork[entry_n];

    if (order != order)
        return;
#ifdef TARGET_PC
    if (gPortRemakeFxNoDisp) {
        return; /* an effect the remake's particles draw in place of */
    }
#endif
    entry->cameraId = camId;
    entry->renderMode = (u8)renderMode;
    entry->callback = callback;
    entry->param = param;

    switch (renderMode) {
        case 2:
        case 5:
#if VERSION >= VERSION_JP
        case 9:
        case 10:
#endif
            entry->order = offset_tbl[renderMode] + order;
            break;
        default:
            entry->order = offset_tbl[renderMode] - order;
            break;
    }

    pSortWork[entry_n] = entry;
    entry_n++;
}

/** qsort comparator for draw requests: ascending by their combined order. */
static s32 _sort(const void* sortA, const void* sortB) {
    f32 orderB;
    f32 orderA;

    orderA = (*(DispEntry* const*)sortA)->order;
    orderB = (*(DispEntry* const*)sortB)->order;
    if (orderA > orderB) {
        return 1;
    }
    if (orderA < orderB) {
        return -1;
    }
    return 0;
}

/** Sorts this frame's draw requests by order before the cameras are drawn. */
void dispSort(void) {
	qqsort(pSortWork, entry_n, sizeof(DispEntry*), _sort);
}

/**
 * Calls every queued draw callback for camera camId in sorted order, first setting the GX blend,
 * alpha compare and depth state its render mode asks for.
 * Colour updates are always on; alpha updates are off for cameras 4, 5 and 7.
 */
void dispDraw(CameraId camId) {
    s32 i;
#ifdef TARGET_PC
    if (portBatteryUndrawn()) {
        return; /* battery saver: a frame that runs without being drawn (port/toggles.h) */
    }
#endif

    for (i = 0; i < entry_n; i++) {
        DispEntry* entry = pSortWork[i];
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
        if (entry->cameraId == camId && portDispDefer(entry)) {
            continue; /* (drawn over the 3D scene's passes: portDispDrawAfterPost) */
        }
        if (entry->cameraId == camId) {
            portDispPassesBefore(entry); /* (a fade on the 3D camera: the scene's passes run under it) */
        }
#endif
        if (entry->cameraId == camId) {
            GXSetColorUpdate(GX_TRUE);
            switch (camId) {
                case 4:
                case 5:
                case 7:
                    GXSetAlphaUpdate(GX_FALSE);
                    break;
                default:
                case 6:
                    GXSetAlphaUpdate(GX_TRUE);
                    break;
            }
#if VERSION >= VERSION_US
            GXSetZScaleOffset(fadeConstOne, 0.0f); // US reads the 1.0f constant defined in fadedrv.c
#else
            GXSetZScaleOffset(1.0f, 0.0f);
#endif
            switch (entry->renderMode) {
                case 0:
                    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_OR);
                    GXSetZCompLoc(GX_TRUE);
                    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
                    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
                    break;
                case 3:
                    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
                    GXSetZCompLoc(GX_TRUE);
                    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
                    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
                    break;
                case 1:
                    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
                    GXSetZCompLoc(GX_FALSE);
                    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
                    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
                    break;
                case 4:
                    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
                    GXSetZCompLoc(GX_FALSE);
                    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
                    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
                    break;
                case 2:
                case 5:
#if VERSION >= VERSION_JP
                case 9:
                case 10:
#endif
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                    GXSetZCompLoc(GX_TRUE);
                    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
                    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
                    break;
            }
            currentWorkPtr = entry;
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
            portHudDraw(camId, entry->callback, entry->param); /* PC port: HUD scale (port/hud.h) */
            portInterpEntry(camId, entry, (void*)entry->callback, entry->param); /* its identity; drawn once a frame */
#endif
            entry->callback(camId, entry->param);
        }
    }
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
    portInterpCamera(camId);
#endif
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
    portHudDraw(camId, NULL, NULL);
#endif
}

/**
 * Turns a world position into a dispEntry order from its projected depth under the 3D camera,
 * scaled to 0..10000 (clamped) and negated, so callers can sort objects by distance.
 */
f32 dispCalcZ(Vec* input) {
    CameraEntry* camera;
    Vec output;
    f32 calc;

    camera = camGetPtr(CAMERA_3D);
    MTXMultVec(camera->view, input, &output);
    MTX44MultVec(camera->projection, &output, &output);
    calc = (5000.0f * output.z) + 5000.0f;
    if (calc < 0.0f) {
        calc = 0.0f;
    } else if (calc > 10000.0f) {
        calc = 10000.0f;
    }
    calc *= -1.0f;
    return calc;
}

/** Returns the draw request whose callback is running now, so a callback can read its own render mode. */
DispEntry* dispGetCurWork(void) {
    return currentWorkPtr;
}

#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
/* (include/driver/dispdrv.h) the depth alone: no colour, no alpha, no blend; the texels of alpha 0x80 and up (the
   alpha-tested mode 1's test) write their depth */
int portDispDepthPassBegin(CameraId cameraId) {
    if (cameraId != CAMERA_3D || currentWorkPtr == NULL ||
        (currentWorkPtr->renderMode != 2 && currentWorkPtr->renderMode != 5) || !portScenePostReadsDepth()) {
        return 0;
    }
    GXSetColorUpdate(GX_FALSE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    return 1;
}

/* (include/driver/dispdrv.h) the 3D scene's passes, at the 2D camera or before a listed fade's entry */
void portRtLightingApply(void);      /* port/src/aurora/rt_lighting_aurora.c */
void portRoomLightApply(void);       /* port/src/aurora/room_light_aurora.c: the remake rooms' light */
void portBloomApply(void);           /* port/src/aurora/bloom_aurora.c */
#define BEFORE_PASSES_MAX 4
static DispCallback sBeforePasses[BEFORE_PASSES_MAX];
static int sPassesEarly; /* (this view's depth passes already ran, before a fade's entry) */

void portDispBeforePasses(DispCallback callback) {
    int i;
    for (i = 0; i < BEFORE_PASSES_MAX; i++) {
        if (sBeforePasses[i] == callback) {
            return;
        }
        if (sBeforePasses[i] == NULL) {
            sBeforePasses[i] = callback;
            return;
        }
    }
}

/* A game frame that runs undrawn (battery saver's every other one; keep game speed's when the GPU falls behind, an
 * iPhone at 120 fps with the remake rooms; an off-grid frame rate's) still runs camDraw, so its scene passes ran on a
 * frame with nothing drawn, into Aurora's frame left open for the next game frame: the room light composed an empty
 * scene there and told the next frame's draws it had not (headroom and lamps off for them), so every picture after an
 * undrawn frame came out darker, a flash every few frames (11-30). Those frames run no pass now.
 * $TTYD_UNDRAWN_PASSES=1: they do, as before */
static int undrawnNoPasses(void) {
    static int sAsBefore = -1;
    if (sAsBefore < 0) {
        const char* e = getenv("TTYD_UNDRAWN_PASSES");
        sAsBefore = e != NULL && e[0] == '1';
    }
    return !sAsBefore && portBatteryUndrawn();
}

void portSceneDepthPasses(void) {
    if (undrawnNoPasses()) {
        return;
    }
    portRoomLightApply();
    portRtLightingApply();
    portRemasterApply();
    sPassesEarly = 1;
}

void portScenePasses(void) {
    if (undrawnNoPasses()) {
        sPassesEarly = 0;
        return;
    }
    if (!sPassesEarly) {
        portRoomLightApply();
        portRtLightingApply();
        portRemasterApply();
    }
    sPassesEarly = 0;
    portBloomApply();
}

static void portDispPassesBefore(DispEntry* entry) {
    int i, listed = 0;
    CameraEntry* camera;
    if (sPassesEarly || entry->cameraId != CAMERA_3D) {
        return;
    }
    for (i = 0; i < BEFORE_PASSES_MAX && sBeforePasses[i] != NULL; i++) {
        listed |= sBeforePasses[i] == entry->callback;
    }
    /* (split screen and stereoscopic 3D: the passes at the 2D camera, as each view or eye draws its cameras) */
    if (!listed || !portScenePostReadsDepth() || portSplitScreenShown() || portStereoMode() != PORT_STEREO_OFF) {
        return;
    }
    portInterpHookBegin(); /* (a port pass inside the game's frame: run again at its place in each replay) */
    portSceneDepthPasses();
    portInterpHookEnd(PORT_INTERP_HOOK_DEPTH_PASSES);
    /* the 3D camera's state again, as camDraw set it for dispDraw */
    camera = camGetPtr(CAMERA_3D);
    GXSetViewport(camera->viewport[0], camera->viewport[1], camera->viewport[2], camera->viewport[3],
                  camera->viewport[4], camera->viewport[5]);
    GXSetScissor(camera->scissor[0], camera->scissor[1], camera->scissor[2], camera->scissor[3]);
    portWidescreenCamera(CAMERA_3D);
    GXSetProjection(camera->projection, camera->projType);
}

/* (include/driver/dispdrv.h) the overlays drawn after the 3D scene's passes: the callbacks, and this frame's entries */
#define AFTER_POST_MAX 4
#define DEFERRED_MAX 16
static DispCallback sAfterPost[AFTER_POST_MAX];
static DispEntry* sDeferred[DEFERRED_MAX];
static int sDeferredCount;

void portDispAfterPost(DispCallback callback) {
    int i;
    for (i = 0; i < AFTER_POST_MAX; i++) {
        if (sAfterPost[i] == callback) {
            return;
        }
        if (sAfterPost[i] == NULL) {
            sAfterPost[i] = callback;
            return;
        }
    }
}

int portDispDefer(DispEntry* entry) {
    int i, listed = 0;
    if (entry->cameraId < CAMERA_3D || entry->cameraId > CAMERA_3D_EFFECTB) {
        return 0;
    }
    for (i = 0; i < AFTER_POST_MAX && sAfterPost[i] != NULL; i++) {
        listed |= sAfterPost[i] == entry->callback;
    }
    /* (split screen and stereoscopic 3D: drawn in place, as each view or eye draws its cameras) */
    if (!listed || sDeferredCount >= DEFERRED_MAX || !portScenePostReadsDepth() || portSplitScreenShown() ||
        portStereoMode() != PORT_STEREO_OFF) {
        return 0;
    }
    sDeferred[sDeferredCount++] = entry;
    return 1;
}

void portDispDrawAfterPost(void) {
    const CameraId curNo = camGetCurNo(); /* (the entries' own camera is current while they draw, as in dispDraw) */
    int i;
    for (i = 0; i < sDeferredCount; i++) {
        DispEntry* entry = sDeferred[i];
        const CameraId camId = (CameraId)entry->cameraId;
        CameraEntry* camera = camGetPtr(camId);
        if (camera == NULL || (camera->flags & CAM_FLAG_HIDDEN)) {
            continue;
        }
        GXSetViewport(camera->viewport[0], camera->viewport[1], camera->viewport[2], camera->viewport[3],
                      camera->viewport[4], camera->viewport[5]);
        GXSetScissor(camera->scissor[0], camera->scissor[1], camera->scissor[2], camera->scissor[3]);
        portWidescreenCamera(camId);
        GXSetProjection(camera->projection, camera->projType);
        /* (dispDraw's state for the entry's camera and a see-through mode; other modes set their own) */
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(camId == CAMERA_3D_IMAGE ? GX_TRUE : GX_FALSE);
        GXSetZScaleOffset(1.0f, 0.0f);
        if (entry->renderMode == 2 || entry->renderMode == 5) {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            GXSetZCompLoc(GX_TRUE);
            GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        }
        currentWorkPtr = entry;
        camSetCurNo(camId);
        portHudDraw(camId, entry->callback, entry->param);
        portInterpEntry(camId, entry, (void*)entry->callback, entry->param);
        entry->callback(camId, entry->param);
        portHudDraw(camId, NULL, NULL);
    }
    if (sDeferredCount > 0) {
        camSetCurNo(curNo);
    }
    sDeferredCount = 0;
    portWidescreenCameraDone();
}

/* (dispDraw's state for a see-through entry on the 3D camera, as before Begin) */
void portDispDepthPassEnd(void) {
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
}
#endif
