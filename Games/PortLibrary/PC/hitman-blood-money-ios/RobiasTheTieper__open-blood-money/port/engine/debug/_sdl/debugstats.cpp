#include "engine/debug/_sdl/debugstats.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/system/sysmem.h"
#include "engine/system/mallocallocator.h"
#include "engine/system/_ps2/sysmemps2.h"
#include "openblood/scriptlevel.h"
#include "engine/drawing/renderbase.h"
#include "engine/enginedata/enginedatabase.h"

extern ZEngineDataBase *g_pEngineData;
extern ZSysInterface *g_pSysInterface;
#include "openblood/crt.h"
#include <SDL3/SDL.h>

struct SDebugStatBuffer {
    SDebugFrameStats Samples[DEBUG_STATS_SAMPLES];
    uint32 lWrite;
    uint32 lCount;
    uint64 lLastFlip;
    uint64 lLastFlipEnd;
    uint64 lLastScriptCalls;
    uint64 lFrequency;
    uint32 lFrames;
};

extern uint64 g_ScriptCallCount;
#if !defined(OPENBLOOD_TARGET_PS2)
extern int g_DebugLiveItems;
extern int g_DebugLiveFreeStacks;
extern int g_DebugItemStateRefs;
extern uint32 g_lLastScriptMessage;
extern uint32 g_ScriptMessageCounts[0x10000];
#endif

static SDebugStatBuffer s_Stats;
SDebugPresentTiming g_DebugPresent;

// OPENBLOOD_PERF_LOG=N: every N frames, one line with the frames' averages and
// worst case, for comparing builds from the command line (the performance
// panel shows the same numbers in the debug overlay).
struct SPerfLog {
    int32 lEvery;
    uint32 lFrames;
    double dFrame;
    double dUpdate;
    double dRender;
    double dWait;
    double dSwapchain;
    double dOverlay;
    float fWorst;
    uint64 lCalls;
    uint64 lVertices;
    // The time from one Present to the next: how evenly frames reach the
    // swapchain. At a capped rate below the display's refresh an uneven
    // spacing shows as judder.
    uint32 lPresents;
    double dPresent;
    double dPresentSquares;
    float fPresentWorst;
    uint32 aFirstUseCount[DEBUG_FIRST_USE_KINDS];
    double adFirstUseMs[DEBUG_FIRST_USE_KINDS];
    float fFirstUseWorst;
};

static SPerfLog s_PerfLog = { -1 };
static uint64 s_lLastPresent;
static float s_fLastPresentMs;

// OPENBLOOD_PERF_CSV=path: one line a frame with its timings, for finding the
// frames that miss a capped rate and what took their time.
static SDL_IOStream *s_pPerfCsv;
static bool s_bPerfCsvOpened;

static void PerfCsvSample(const SDebugFrameStats &Sample)
{
    if (!s_bPerfCsvOpened) {
        s_bPerfCsvOpened = true;
        if (const char *pszPath = SDL_getenv("OPENBLOOD_PERF_CSV")) {
            s_pPerfCsv = SDL_IOFromFile(pszPath, "w");
            if (s_pPerfCsv)
                SDL_IOprintf(s_pPerfCsv, "frame,frame_ms,update_ms,overlay_ms,wait_ms,render_ms,swapchain_ms,present_ms,first_use_ms,"
                                         "pipelines,textures,meshes,calls,script_calls\n");
        }
    }
    if (!s_pPerfCsv)
        return;
    SDL_IOprintf(s_pPerfCsv, "%u,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%u,%u,%u,%u,%u\n", s_Stats.lFrames,
        static_cast<double>(Sample.fFrameMs), static_cast<double>(Sample.fBetweenMs), static_cast<double>(Sample.fOverlayMs),
        static_cast<double>(Sample.fWaitMs), static_cast<double>(Sample.fRenderMs), static_cast<double>(Sample.fSwapchainMs),
        static_cast<double>(s_fLastPresentMs),
        static_cast<double>(Sample.afFirstUseMs[0] + Sample.afFirstUseMs[1] + Sample.afFirstUseMs[2]), Sample.aFirstUseCount[0],
        Sample.aFirstUseCount[1], Sample.aFirstUseCount[2], Sample.lDrawCalls, Sample.lScriptCalls);
    if ((s_Stats.lFrames & 255) == 0)
        SDL_FlushIO(s_pPerfCsv);
}

static void PerfLogSample(const SDebugFrameStats &Sample)
{
    if (s_PerfLog.lEvery < 0) {
        const char *pszEvery = SDL_getenv("OPENBLOOD_PERF_LOG");
        s_PerfLog.lEvery = pszEvery ? SDL_max(SDL_atoi(pszEvery), 1) : 0;
    }
    if (!s_PerfLog.lEvery || !Sample.lDrawCalls || Sample.fFrameMs <= 0.0f)
        return;
    s_PerfLog.lFrames++;
    s_PerfLog.dFrame += Sample.fFrameMs;
    s_PerfLog.dUpdate += Sample.fBetweenMs;
    s_PerfLog.dRender += Sample.fRenderMs;
    s_PerfLog.dWait += Sample.fWaitMs;
    s_PerfLog.dSwapchain += Sample.fSwapchainMs;
    s_PerfLog.dOverlay += Sample.fOverlayMs;
    s_PerfLog.fWorst = SDL_max(s_PerfLog.fWorst, Sample.fFrameMs);
    s_PerfLog.lCalls += Sample.lDrawCalls;
    s_PerfLog.lVertices += Sample.lVertices;
    float fFirstUseMs = 0.0f;
    for (uint32 i = 0; i != DEBUG_FIRST_USE_KINDS; i++) {
        s_PerfLog.aFirstUseCount[i] += Sample.aFirstUseCount[i];
        s_PerfLog.adFirstUseMs[i] += Sample.afFirstUseMs[i];
        fFirstUseMs += Sample.afFirstUseMs[i];
    }
    s_PerfLog.fFirstUseWorst = SDL_max(s_PerfLog.fFirstUseWorst, fFirstUseMs);
    // First-use work of a millisecond or more: a hitch on a device ten times
    // slower, even where this one keeps its rate.
    if (fFirstUseMs >= 1.0f)
        SDL_Log("perf: first use at frame %u: %.2f ms, %u pipelines %.2f ms, %u textures %.2f ms (%u KB), %u meshes %.2f ms",
            s_Stats.lFrames, static_cast<double>(fFirstUseMs), Sample.aFirstUseCount[DEBUG_FIRST_USE_PIPELINE],
            static_cast<double>(Sample.afFirstUseMs[DEBUG_FIRST_USE_PIPELINE]), Sample.aFirstUseCount[DEBUG_FIRST_USE_TEXTURE],
            static_cast<double>(Sample.afFirstUseMs[DEBUG_FIRST_USE_TEXTURE]), Sample.lFirstUseKB,
            Sample.aFirstUseCount[DEBUG_FIRST_USE_MESH], static_cast<double>(Sample.afFirstUseMs[DEBUG_FIRST_USE_MESH]));
    // A hitch: a frame over 20 ms and half as long again as the recent
    // average, so that at a capped 60 fps a missed refresh counts. A sample
    // runs from the start of one flip to the start of the next: that flip's
    // render and waits, then the next frame's update.
    static float s_fAverage = 0.0f;
    if (s_fAverage > 0.0f && Sample.fFrameMs > 1.5f * s_fAverage && Sample.fFrameMs > 20.0f)
        SDL_Log("perf: hitch at frame %u: %.2f ms (average %.2f), update %.2f, render %.2f (swapchain %.2f), wait %.2f, "
                "first use %.2f",
            s_Stats.lFrames, static_cast<double>(Sample.fFrameMs), static_cast<double>(s_fAverage),
            static_cast<double>(Sample.fBetweenMs), static_cast<double>(Sample.fRenderMs),
            static_cast<double>(Sample.fSwapchainMs), static_cast<double>(Sample.fWaitMs), static_cast<double>(fFirstUseMs));
    s_fAverage = s_fAverage > 0.0f ? s_fAverage * 0.95f + Sample.fFrameMs * 0.05f : Sample.fFrameMs;
    if (s_PerfLog.lFrames < static_cast<uint32>(s_PerfLog.lEvery))
        return;
    const double dFrames = static_cast<double>(s_PerfLog.lFrames);
    const double dPresents = s_PerfLog.lPresents ? static_cast<double>(s_PerfLog.lPresents) : 1.0;
    const double dPresentMean = s_PerfLog.dPresent / dPresents;
    const double dPresentVariance = s_PerfLog.dPresentSquares / dPresents - dPresentMean * dPresentMean;
    const double dPresentDeviation = dPresentVariance > 0.0 ? SDL_sqrt(dPresentVariance) : 0.0;
    // cpu: the frame less the limiter's sleep and the wait for a drawable.
    SDL_Log("perf: %u frames, %.2f ms a frame (%.1f fps, worst %.2f), update %.2f, overlay %.2f, render %.2f (swapchain %.2f), "
            "wait %.2f, cpu %.2f ms, %.0f calls, %.0f vertices, presents every %.2f ms (sd %.2f, worst %.2f), "
            "first use %.2f ms a frame (worst %.2f; %u pipelines, %u textures, %u meshes)",
        s_PerfLog.lFrames, s_PerfLog.dFrame / dFrames, 1000.0 * dFrames / s_PerfLog.dFrame, static_cast<double>(s_PerfLog.fWorst),
        s_PerfLog.dUpdate / dFrames, s_PerfLog.dOverlay / dFrames, s_PerfLog.dRender / dFrames, s_PerfLog.dSwapchain / dFrames,
        s_PerfLog.dWait / dFrames,
        (s_PerfLog.dFrame - s_PerfLog.dWait - s_PerfLog.dSwapchain) / dFrames, static_cast<double>(s_PerfLog.lCalls) / dFrames,
        static_cast<double>(s_PerfLog.lVertices) / dFrames, dPresentMean, dPresentDeviation, static_cast<double>(s_PerfLog.fPresentWorst),
        (s_PerfLog.adFirstUseMs[0] + s_PerfLog.adFirstUseMs[1] + s_PerfLog.adFirstUseMs[2]) / dFrames,
        static_cast<double>(s_PerfLog.fFirstUseWorst), s_PerfLog.aFirstUseCount[DEBUG_FIRST_USE_PIPELINE],
        s_PerfLog.aFirstUseCount[DEBUG_FIRST_USE_TEXTURE], s_PerfLog.aFirstUseCount[DEBUG_FIRST_USE_MESH]);
    const int32 lEvery = s_PerfLog.lEvery;
    SDL_zero(s_PerfLog);
    s_PerfLog.lEvery = lEvery;
}

static double StatsSeconds(uint64 lTicks)
{
    if (!s_Stats.lFrequency)
        s_Stats.lFrequency = SDL_GetPerformanceFrequency();
    return static_cast<double>(lTicks) / static_cast<double>(s_Stats.lFrequency);
}

static SDebugFrameStats &CurrentSample()
{
    return s_Stats.Samples[s_Stats.lWrite];
}

static void ReadHeap(SDebugFrameStats &Sample)
{
    Sample.lHeapFree = 0;
    Sample.lHeapTotal = g_lGlacierMemSize;
    if (!ISysMem::Exists())
        return;
    ZAllocatorBase *pAllocator = ISysMem::Instance().GetAllocator(DEFAULT_MEM);
    if (!pAllocator)
        return;
    Sample.lHeapFree = pAllocator->GetFreeTotal();
}

void DebugStatsBeginGameFrame(uint32 lDrawCalls, uint32 lVertices, uint32 lIndices, uint32 lUniforms, uint32 lPasses, bool bOverflow)
{
    uint64 lNow = SDL_GetPerformanceCounter();
    SDebugFrameStats &Sample = CurrentSample();
    if (s_Stats.lCount == 0)
        Sample.fFrameMs = 0.0f;
    else
        Sample.fFrameMs = static_cast<float>((StatsSeconds(lNow) - StatsSeconds(s_Stats.lLastFlip)) * 1000.0);
    Sample.fBetweenMs = s_Stats.lLastFlipEnd ? static_cast<float>((StatsSeconds(lNow) - StatsSeconds(s_Stats.lLastFlipEnd)) * 1000.0) : 0.0f;
    Sample.lDrawCalls = lDrawCalls;
    Sample.lVertices = lVertices;
    Sample.lIndices = lIndices;
    Sample.lUniforms = lUniforms;
    Sample.lPasses = lPasses;
    Sample.bOverflow = bOverflow;
    Sample.lTextures = TextureLiveCount();
    Sample.lMeshes = MeshCacheCount();
    Sample.lScriptCalls = static_cast<uint32>(g_ScriptCallCount - s_Stats.lLastScriptCalls);
    s_Stats.lLastScriptCalls = g_ScriptCallCount;
    ReadHeap(Sample);
    s_Stats.lLastFlip = lNow;
    if (s_Stats.lCount < DEBUG_STATS_SAMPLES)
        s_Stats.lCount++;
    s_Stats.lWrite = (s_Stats.lWrite + 1) % DEBUG_STATS_SAMPLES;
    memset(&CurrentSample(), 0, sizeof(SDebugFrameStats));
    PerfLogSample(Sample);
    PerfCsvSample(Sample);
    static const bool s_bTrace = SDL_getenv("OPENBLOOD_DEBUG_UI_TRACE") != 0;
    if (s_bTrace && Sample.lDrawCalls && s_Stats.lFrames % 50 == 0)
        SDL_Log("debug stats: %.2f ms, engine update %.2f ms, %u draw calls, %u script calls, heap %.1f of %.1f MB, "
                "%d items, %d free stacks, %d state refs, frame time %.3f",
            Sample.fFrameMs, Sample.fMainLoopMs - Sample.fRenderMs - Sample.fWaitMs, Sample.lDrawCalls, Sample.lScriptCalls,
            static_cast<double>(Sample.lHeapTotal - Sample.lHeapFree) / (1024.0 * 1024.0),
            static_cast<double>(Sample.lHeapTotal) / (1024.0 * 1024.0), g_DebugLiveItems, g_DebugLiveFreeStacks,
            g_DebugItemStateRefs, g_pSysInterface ? static_cast<double>(g_pSysInterface->FrameTime.secs) / 1024.0 : 0.0);
    // A script that spins (a cutscene waiting for an event that never comes)
    // shows up as an enormous script call count per frame. Report which script
    // it is once, with the messages it is hammering.
    static bool s_bScriptRunawayReported = false;
    if (Sample.lScriptCalls > 100000 && !s_bScriptRunawayReported) {
        s_bScriptRunawayReported = true;
        uint32 aUsed[5];
        char szTop[160];
        int lOffset = 0;
        for (int rank = 0; rank < 5; rank++) {
            uint32 lBest = 0;
            uint32 lBestCount = 0;
            for (uint32 i = 0; i < 0x10000; i++) {
                bool bUsed = false;
                for (int j = 0; j < rank; j++)
                    bUsed = bUsed || aUsed[j] == i;
                if (!bUsed && g_ScriptMessageCounts[i] > lBestCount) {
                    lBest = i;
                    lBestCount = g_ScriptMessageCounts[i];
                }
            }
            if (!lBestCount)
                break;
            aUsed[rank] = lBest;
            lOffset += SDL_snprintf(szTop + lOffset, sizeof(szTop) - lOffset, " %04x x%u", lBest, lBestCount);
        }
        SDL_Log("script runaway: %u calls this frame, script %s on %x, last message %04x, top:%s, pause %d",
            Sample.lScriptCalls, ScriptRunningName(), ScriptRunningObject(), static_cast<unsigned>(g_lLastScriptMessage),
            szTop, g_pEngineData ? static_cast<int>(g_pEngineData->m_bPause) : -1);
    } else if (Sample.lScriptCalls < 20000 && s_bScriptRunawayReported) {
        s_bScriptRunawayReported = false;
    }
    s_Stats.lFrames++;
}

void DebugStatsAddMainLoop(float fMs)
{
    CurrentSample().fMainLoopMs += fMs;
}

void DebugStatsAddRender(float fMs)
{
    CurrentSample().fRenderMs += fMs;
    // Called as Present returns.
    const uint64 lNow = SDL_GetPerformanceCounter();
    if (s_lLastPresent)
        s_fLastPresentMs = static_cast<float>(static_cast<double>(lNow - s_lLastPresent) * 1000.0 / static_cast<double>(SDL_GetPerformanceFrequency()));
    if (s_PerfLog.lEvery > 0 && s_lLastPresent) {
        const double dMs = static_cast<double>(lNow - s_lLastPresent) * 1000.0 / static_cast<double>(SDL_GetPerformanceFrequency());
        s_PerfLog.lPresents++;
        s_PerfLog.dPresent += dMs;
        s_PerfLog.dPresentSquares += dMs * dMs;
        s_PerfLog.fPresentWorst = SDL_max(s_PerfLog.fPresentWorst, static_cast<float>(dMs));
    }
    s_lLastPresent = lNow;
}

void DebugStatsAddWait(float fMs)
{
    CurrentSample().fWaitMs += fMs;
}

void DebugStatsAddOverlay(float fMs)
{
    CurrentSample().fOverlayMs += fMs;
}

void DebugStatsEndFlip()
{
    s_Stats.lLastFlipEnd = SDL_GetPerformanceCounter();
}

void DebugStatsAddSwapchainWait(float fMs)
{
    CurrentSample().fSwapchainMs += fMs;
}

void DebugStatsAddFirstUse(EDebugFirstUseSDL eKind, uint64 lStart, uint32 lBytes)
{
    SDebugFrameStats &Sample = CurrentSample();
    Sample.aFirstUseCount[eKind]++;
    Sample.afFirstUseMs[eKind] += static_cast<float>(StatsSeconds(SDL_GetPerformanceCounter() - lStart) * 1000.0);
    Sample.lFirstUseKB += lBytes / 1024;
}

void DebugStatsAddFirstUseTime(EDebugFirstUseSDL eKind, uint64 lStart)
{
    CurrentSample().afFirstUseMs[eKind] += static_cast<float>(StatsSeconds(SDL_GetPerformanceCounter() - lStart) * 1000.0);
}

const SDebugFrameStats &DebugStatsAt(uint32 lAge)
{
    if (lAge >= s_Stats.lCount)
        lAge = s_Stats.lCount ? s_Stats.lCount - 1 : 0;
    uint32 lIndex = (s_Stats.lWrite + DEBUG_STATS_SAMPLES - 1 - lAge) % DEBUG_STATS_SAMPLES;
    return s_Stats.Samples[lIndex];
}

uint32 DebugStatsCount()
{
    return s_Stats.lCount;
}

uint32 DebugStatsFrame()
{
    // Read from the profiler's thread too: one aligned word, a tag only.
    return *static_cast<volatile uint32 *>(&s_Stats.lFrames);
}

float DebugStatsAverageFrameMs(uint32 lSamples)
{
    if (!s_Stats.lCount)
        return 0.0f;
    if (lSamples > s_Stats.lCount)
        lSamples = s_Stats.lCount;
    float fTotal = 0.0f;
    for (uint32 i = 0; i != lSamples; i++)
        fTotal += DebugStatsAt(i).fFrameMs;
    return lSamples ? fTotal / static_cast<float>(lSamples) : 0.0f;
}

float DebugStatsSlowestFrameMs(uint32 lSamples)
{
    if (!s_Stats.lCount)
        return 0.0f;
    if (lSamples > s_Stats.lCount)
        lSamples = s_Stats.lCount;
    float fSlowest = 0.0f;
    for (uint32 i = 0; i != lSamples; i++) {
        float fSample = DebugStatsAt(i).fFrameMs;
        if (fSample > fSlowest)
            fSlowest = fSample;
    }
    return fSlowest;
}
