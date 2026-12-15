#include "engine/debug/_sdl/debugui.h"
#include "engine/debug/_sdl/debugstats.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_sdl/crashsdl.h"

#include "imgui.h"

#include <SDL3/SDL.h>

extern ZSysInterface *g_pSysInterface;

enum {
    DEBUG_PERF_AVERAGE_SAMPLES = 60,
    DEBUG_PERF_GRAPH_HEIGHT = 70,
    DEBUG_PERF_MEGABYTE = 1024 * 1024
};

static float s_aFrameMs[DEBUG_STATS_SAMPLES];
static float s_aUpdateMs[DEBUG_STATS_SAMPLES];
static float s_aRenderMs[DEBUG_STATS_SAMPLES];

static uint32 GraphSamples(float *pfValues, uint32 lMax, float (*pRead)(const SDebugFrameStats &))
{
    uint32 lCount = DebugStatsCount();
    if (lCount > lMax)
        lCount = lMax;
    for (uint32 i = 0; i != lCount; i++)
        pfValues[i] = pRead(DebugStatsAt(lCount - 1 - i));
    return lCount;
}

// The crash handler writes its report next to the save states. The overlay
// shows the file's tail so a crash from a normal launch can be read without a
// terminal.
static char s_szCrashReport[16384];
static bool s_bCrashReportLoaded;

static void LoadCrashReport()
{
    s_szCrashReport[0] = 0;
    const char *pszPath = CrashReportPath();
    size_t lSize = 0;
    char *pText = pszPath && pszPath[0] ? static_cast<char *>(SDL_LoadFile(pszPath, &lSize)) : 0;
    if (pText) {
        size_t lOffset = lSize > sizeof(s_szCrashReport) - 1 ? lSize - (sizeof(s_szCrashReport) - 1) : 0;
        SDL_strlcpy(s_szCrashReport, pText + lOffset, sizeof(s_szCrashReport));
        SDL_free(pText);
    }
    s_bCrashReportLoaded = true;
}

static void DrawLastCrash()
{
    ImGui::Separator();
    if (!ImGui::CollapsingHeader("Last crash report"))
        return;
    if (!s_bCrashReportLoaded)
        LoadCrashReport();
    ImGui::SameLine();
    if (ImGui::SmallButton("Reload")) {
        s_bCrashReportLoaded = false;
        LoadCrashReport();
    }
    const char *pszPath = CrashReportPath();
    ImGui::TextDisabled("%s", pszPath && pszPath[0] ? pszPath : "no report path");
    ImGui::BeginChild("##crashreport", ImVec2(0.0f, 220.0f), true);
    if (s_szCrashReport[0])
        ImGui::TextUnformatted(s_szCrashReport);
    else
        ImGui::TextDisabled("no crash has been recorded");
    ImGui::EndChild();
}

static float ReadFrameMs(const SDebugFrameStats &Stats)
{
    return Stats.fFrameMs;
}

// ZEngineDataBase::MainLoop calls Flip, which submits the draw list and then
// waits for the frame limiter. What is left is the engine's own update cost.
static float ReadEngineUpdateMs(const SDebugFrameStats &Stats)
{
    float fUpdate = Stats.fMainLoopMs - Stats.fRenderMs - Stats.fWaitMs;
    return fUpdate > 0.0f ? fUpdate : 0.0f;
}

static float ReadRenderMs(const SDebugFrameStats &Stats)
{
    return Stats.fRenderMs;
}

static void DrawFrameGraph()
{
    uint32 lCount = GraphSamples(s_aFrameMs, DEBUG_STATS_SAMPLES, ReadFrameMs);
    float fSlowest = DebugStatsSlowestFrameMs(DEBUG_STATS_SAMPLES);
    float fGraphMax = fSlowest > 40.0f ? fSlowest * 1.1f : 40.0f;
    char szOverlay[64];
    SDL_snprintf(szOverlay, sizeof(szOverlay), "last %u frames, peak %.2f ms", lCount, fSlowest);
    ImGui::PlotLines("##frametimes", s_aFrameMs, static_cast<int>(lCount), 0, szOverlay, 0.0f, fGraphMax,
        ImVec2(0.0f, static_cast<float>(DEBUG_PERF_GRAPH_HEIGHT)));
}

static void DrawSectionGraph()
{
    uint32 lCount = GraphSamples(s_aUpdateMs, DEBUG_STATS_SAMPLES, ReadEngineUpdateMs);
    GraphSamples(s_aRenderMs, DEBUG_STATS_SAMPLES, ReadRenderMs);
    float fMax = 1.0f;
    for (uint32 i = 0; i != lCount; i++) {
        if (s_aUpdateMs[i] > fMax)
            fMax = s_aUpdateMs[i];
        if (s_aRenderMs[i] > fMax)
            fMax = s_aRenderMs[i];
    }
    fMax *= 1.1f;
    ImGui::TextUnformatted("Engine update and render submit");
    ImGui::PlotLines("##update", s_aUpdateMs, static_cast<int>(lCount), 0, "engine update", 0.0f, fMax, ImVec2(0.0f, 40.0f));
    ImGui::PlotLines("##render", s_aRenderMs, static_cast<int>(lCount), 0, "render submit", 0.0f, fMax, ImVec2(0.0f, 40.0f));
}

static void StatRow(const char *pszName, const char *pszFormat, double dValue)
{
    ImGui::TableNextRow();
    ImGui::TableNextColumn();
    ImGui::TextUnformatted(pszName);
    ImGui::TableNextColumn();
    char szValue[64];
    SDL_snprintf(szValue, sizeof(szValue), pszFormat, dValue);
    ImGui::TextUnformatted(szValue);
}

void DebugPanelPerformance()
{
    const SDebugFrameStats &Stats = DebugStatsAt(0);
    float fFps = Stats.fFrameMs > 0.0001f ? 1000.0f / Stats.fFrameMs : 0.0f;
    float fAverageMs = DebugStatsAverageFrameMs(DEBUG_PERF_AVERAGE_SAMPLES);
    float fAverageFps = fAverageMs > 0.0001f ? 1000.0f / fAverageMs : 0.0f;
    float fSlowestMs = DebugStatsSlowestFrameMs(DEBUG_STATS_SAMPLES);
    uint32 lFrameRate = RenderFrameRateSDL();
    float fBudgetMs = lFrameRate ? 1000.0f / static_cast<float>(lFrameRate) : 33.3f;

    if (Stats.fFrameMs > fBudgetMs * 1.05f)
        ImGui::TextColored(ImVec4(1.0f, 0.55f, 0.35f, 1.0f), "%.1f fps  %.2f ms  (budget %.1f ms)", fFps, Stats.fFrameMs, fBudgetMs);
    else
        ImGui::Text("%.1f fps  %.2f ms  (budget %.1f ms)", fFps, Stats.fFrameMs, fBudgetMs);
    ImGui::SameLine();
    ImGui::TextDisabled("average %.1f fps / %.2f ms, slowest %.2f ms", fAverageFps, fAverageMs, fSlowestMs);
    DrawFrameGraph();
    DrawSectionGraph();

    ImGui::Separator();
    if (ImGui::BeginTable("##performance", 2, ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("Item");
        ImGui::TableSetupColumn("Value");
        StatRow("Engine update", "%.2f ms", ReadEngineUpdateMs(Stats));
        StatRow("Main loop total", "%.2f ms", Stats.fMainLoopMs);
        StatRow("Render submit", "%.2f ms", Stats.fRenderMs);
        StatRow("Swapchain wait", "%.2f ms", Stats.fSwapchainMs);
        StatRow("Frame limit wait", "%.2f ms", Stats.fWaitMs);
        StatRow("Script calls", "%.0f", Stats.lScriptCalls);
        StatRow("Draw calls", "%.0f", Stats.lDrawCalls);
        StatRow("Vertices", "%.0f", Stats.lVertices);
        StatRow("Indices", "%.0f", Stats.lIndices);
        StatRow("Uniforms", "%.0f", Stats.lUniforms);
        StatRow("Passes", "%.0f", Stats.lPasses);
        StatRow("GPU textures", "%.0f", Stats.lTextures);
        StatRow("GPU meshes", "%.0f", Stats.lMeshes);
        ImGui::EndTable();
    }
    if (Stats.bOverflow)
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "The draw list overflowed this frame.");

    ImGui::Separator();
    double dHeapTotal = static_cast<double>(Stats.lHeapTotal) / DEBUG_PERF_MEGABYTE;
    double dHeapUsed = static_cast<double>(Stats.lHeapTotal - Stats.lHeapFree) / DEBUG_PERF_MEGABYTE;
    float fHeapFraction = Stats.lHeapTotal ? 1.0f - static_cast<float>(Stats.lHeapFree) / static_cast<float>(Stats.lHeapTotal) : 0.0f;
    ImGui::Text("Game heap: %.1f of %.1f MB used", dHeapUsed, dHeapTotal);
    char szHeap[64];
    SDL_snprintf(szHeap, sizeof(szHeap), "%.1f MB used", dHeapUsed);
    ImGui::ProgressBar(fHeapFraction, ImVec2(-1.0f, 0.0f), szHeap);
    ImGui::TextDisabled("Frame %u, frame limiter %u fps", g_pSysInterface ? g_pSysInterface->m_lFrameCount : 0, lFrameRate);
    DrawLastCrash();
}
