#ifndef OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGSTATS_H
#define OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGSTATS_H

#include "openblood/engine_types.h"

// One sample per rendered frame, kept for the performance panel's graphs. The
// collector is independent of Dear ImGui so the renderer and the main loop can
// record timings even when the overlay is closed.
enum {
    DEBUG_STATS_SAMPLES = 240
};

struct SDebugFrameStats {
    float fFrameMs;      // wall time between the previous Flip and this one
    float fMainLoopMs;   // ZEngineDataBase::MainLoop
    float fRenderMs;     // ZRenderSDL::Present, the draw list submission
    float fWaitMs;       // ZRenderSDL::WaitForNextFrame
    float fSwapchainMs;  // part of fRenderMs waiting for a drawable (display refresh or GPU)
    float fBetweenMs;    // the end of the previous Flip to the start of this one: the frame's update
    float fOverlayMs;    // DebugUiBeginFrame in Flip: the debug overlay and the mods' HUD drawing
    uint32 lDrawCalls;
    uint32 lVertices;
    uint32 lIndices;
    uint32 lUniforms;
    uint32 lPasses;
    bool bOverflow;
    uint32 lTextures;
    uint32 lMeshes;
    uint32 lHeapFree;
    uint32 lHeapTotal;
    uint32 lScriptCalls;  // engine interfaces the scripts called this frame
    // Work done the first time something is drawn: pipelines created, textures
    // decoded and uploaded, meshes decoded. Cheap on a fast PC, it is what
    // makes a slow phone miss frames when a new room or character appears.
    uint32 aFirstUseCount[3];
    float afFirstUseMs[3];
    uint32 lFirstUseKB;
};

// The kinds of first-use work DebugStatsAddFirstUse counts.
enum EDebugFirstUseSDL {
    DEBUG_FIRST_USE_PIPELINE = 0,
    DEBUG_FIRST_USE_TEXTURE = 1,
    DEBUG_FIRST_USE_MESH = 2,
    DEBUG_FIRST_USE_KINDS = 3
};

void DebugStatsBeginGameFrame(uint32 lDrawCalls, uint32 lVertices, uint32 lIndices, uint32 lUniforms, uint32 lPasses, bool bOverflow);
void DebugStatsAddMainLoop(float fMs);
void DebugStatsAddRender(float fMs);
void DebugStatsAddWait(float fMs);
void DebugStatsAddSwapchainWait(float fMs);
void DebugStatsEndFlip();
void DebugStatsAddOverlay(float fMs);
// One piece of first-use work that began at lStart (SDL_GetPerformanceCounter)
// and ends now; lBytes of data it made for the GPU.
void DebugStatsAddFirstUse(EDebugFirstUseSDL eKind, uint64 lStart, uint32 lBytes);
// More time for first-use work already counted (its upload to the GPU).
void DebugStatsAddFirstUseTime(EDebugFirstUseSDL eKind, uint64 lStart);

// Where a Present's time went, for OPENBLOOD_TRACE_SLOW_PRESENT=ms.
struct SDebugPresentTiming {
    uint64 lUpload;
    uint64 lTextureUpload;
    uint64 lMeshUpload;
    uint64 lPassRuns;
    uint64 lCalls;
    uint64 lFinish;
    uint64 lSceneSubmit;
    uint64 lSubmit;
    uint32 lTextureUploads;
    uint32 lMeshUploads;
};
extern SDebugPresentTiming g_DebugPresent;

const SDebugFrameStats &DebugStatsAt(uint32 lAge);
uint32 DebugStatsCount();
float DebugStatsAverageFrameMs(uint32 lSamples);
float DebugStatsSlowestFrameMs(uint32 lSamples);
// The flips so far, the frame number the perf log's hitches give. The
// profiler's sampling thread tags each sample with it.
uint32 DebugStatsFrame();

#endif
