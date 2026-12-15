// OPENBLOOD_TRACE_FRAMERATE=1: once a second of real time, the time spent in the
// ragdoll, rigid-body and cloth simulation and how often each ran
// (physicsportsdl.h).
#include "engine/fysix/_sdl/physicsportsdl.h"
#include "engine/system/_sdl/frameratesdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinterfacesdl.h"
#include <SDL3/SDL.h>
#include "engine/debug/_sdl/tracesdl.h"

namespace {
Uint64 s_alTicks[PHYSICS_TRACE_COUNT];
Uint32 s_alCalls[PHYSICS_TRACE_COUNT];
Uint64 s_lWindowStart;
Uint32 s_lBodies;
Uint32 s_lBodyVertices;
Uint32 s_lBodyMaxVertices;

bool Enabled()
{
    return TraceLevelSDL(TRACE_FRAMERATE) != 0;
}

void Flush(Uint64 lNow)
{
    const Uint64 lFrequency = SDL_GetPerformanceFrequency();
    if (!s_lWindowStart) {
        s_lWindowStart = lNow;
        return;
    }
    if (lNow - s_lWindowStart < lFrequency)
        return;
    const double fSeconds = static_cast<double>(lNow - s_lWindowStart) / static_cast<double>(lFrequency);
    const double fMs = 1000.0 / static_cast<double>(lFrequency);
    SDL_Log("physics: %.2f s fps %u pc_physics %d | ragdoll %.2f ms/s %u steps, %u skipped, %u activated, %u rested"
            " | rigid %.2f ms/s %u moves, %u rested (%u set up, %u vertices, max %u) | cloth %.2f ms/s %u steps",
        fSeconds, FrameRateSDL(), Settings().bPcPhysics ? 1 : 0,
        static_cast<double>(s_alTicks[PHYSICS_TRACE_RAGDOLL]) * fMs / fSeconds, s_alCalls[PHYSICS_TRACE_RAGDOLL],
        s_alCalls[PHYSICS_TRACE_RAGDOLL_SKIP], s_alCalls[PHYSICS_TRACE_RAGDOLL_ACTIVATE],
        s_alCalls[PHYSICS_TRACE_RAGDOLL_REST],
        static_cast<double>(s_alTicks[PHYSICS_TRACE_RIGIDBODY]) * fMs / fSeconds, s_alCalls[PHYSICS_TRACE_RIGIDBODY],
        s_alCalls[PHYSICS_TRACE_RIGIDBODY_REST], s_lBodies, s_lBodyVertices, s_lBodyMaxVertices,
        static_cast<double>(s_alTicks[PHYSICS_TRACE_CLOTH]) * fMs / fSeconds, s_alCalls[PHYSICS_TRACE_CLOTH]);
    SDL_zeroa(s_alTicks);
    SDL_zeroa(s_alCalls);
    s_lWindowStart = lNow;
}
} // namespace

unsigned long long PhysicsTraceBegin()
{
    if (!Enabled())
        return 0;
    return SDL_GetPerformanceCounter();
}

void PhysicsTraceEnd(int lTrace, unsigned long long lStart)
{
    if (!lStart)
        return;
    const Uint64 lNow = SDL_GetPerformanceCounter();
    s_alTicks[lTrace] += lNow - lStart;
    s_alCalls[lTrace]++;
    Flush(lNow);
}

void PhysicsTraceCount(int lTrace)
{
    if (!Enabled())
        return;
    s_alCalls[lTrace]++;
}

void PhysicsTraceVertices(const char *pszName, unsigned long long lRef, unsigned int lVertices)
{
    if (!Enabled())
        return;
    SDL_Log("physics: rigid body %s ref %llu, %u vertices, pc_physics %d", pszName ? pszName : "", lRef, lVertices,
        Settings().bPcPhysics ? 1 : 0);
    s_lBodies++;
    s_lBodyVertices += lVertices;
    if (lVertices > s_lBodyMaxVertices)
        s_lBodyMaxVertices = lVertices;
}

namespace {
float s_fMapPan;
Uint32 s_lMapFrames;
Uint64 s_lMapWindowStart;
Uint64 s_lMapLastFrame;
float s_fMapSeconds;
} // namespace

void FrameRateTraceMapPan(float fStep)
{
    if (!Enabled())
        return;
    const Uint64 lNow = SDL_GetPerformanceCounter();
    const Uint64 lFrequency = SDL_GetPerformanceFrequency();
    // Real time between two map frames, so that the time the map was closed
    // does not count.
    if (s_lMapLastFrame && lNow - s_lMapLastFrame < lFrequency / 5)
        s_fMapSeconds += static_cast<float>(lNow - s_lMapLastFrame) / static_cast<float>(lFrequency);
    s_lMapLastFrame = lNow;
    if (fStep != 0.0f) {
        s_fMapPan += SDL_fabsf(fStep);
        s_lMapFrames++;
    }
    if (!s_lMapWindowStart)
        s_lMapWindowStart = lNow;
    if (lNow - s_lMapWindowStart >= lFrequency) {
        if (s_lMapFrames && s_fMapSeconds > 0.0f)
            SDL_Log("framerate: map pan %.3f scale/s over %.2f s, %u frames (%.1f a second)", s_fMapPan / s_fMapSeconds,
                s_fMapSeconds, s_lMapFrames, s_lMapFrames / s_fMapSeconds);
        s_fMapPan = 0.0f;
        s_lMapFrames = 0;
        s_fMapSeconds = 0.0f;
        s_lMapWindowStart = lNow;
    }
}
