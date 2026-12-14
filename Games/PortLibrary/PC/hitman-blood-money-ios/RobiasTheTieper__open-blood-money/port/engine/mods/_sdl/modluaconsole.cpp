// The F12 mod console (log, Lua prompt, aim-to-inspect and the contract
// creator) and the F1 debug overlay's Mods tab.

#include "engine/mods/_sdl/modluastate.h"

void ConsoleAddLog(const char *pszFmt, ...)
{
    char szLine[256];
    va_list args;
    va_start(args, pszFmt);
    SDL_vsnprintf(szLine, sizeof(szLine), pszFmt, args);
    va_end(args);
    if (g_ModLua.lConsoleLogCount >= MOD_LUA_CONSOLE_LINES) {
        SDL_memmove(g_ModLua.aszConsoleLog[0], g_ModLua.aszConsoleLog[1],
            sizeof(g_ModLua.aszConsoleLog[0]) * (MOD_LUA_CONSOLE_LINES - 1));
        g_ModLua.lConsoleLogCount = MOD_LUA_CONSOLE_LINES - 1;
    }
    SDL_strlcpy(g_ModLua.aszConsoleLog[g_ModLua.lConsoleLogCount++], szLine, sizeof(g_ModLua.aszConsoleLog[0]));
}

void ModRuntimeToggleConsole()
{
    g_ModLua.bConsoleOpen = !g_ModLua.bConsoleOpen;
}

// Prints each value a console line returns (inside the protected call, so a
// __tostring metamethod runs under the watchdog).
static int ConsolePrintResults(lua_State *L)
{
    const int nValues = lua_gettop(L);
    for (int i = 1; i <= nValues; i++) {
        const char *pszVal = luaL_tolstring(L, i, 0);
        ConsoleAddLog("= %s", pszVal ? pszVal : "nil");
        lua_pop(L, 1);
    }
    return 0;
}

static int ConsoleRunChunk(lua_State *L)
{
    lua_call(L, 0, LUA_MULTRET);
    lua_pushcfunction(L, ConsolePrintResults);
    lua_insert(L, 1);
    lua_call(L, lua_gettop(L) - 1, 0);
    return 0;
}

// Runs a console line in the console's environment: as an expression when it
// is one, otherwise as a statement.
static void RunConsoleLine(lua_State *L, const char *pszLine)
{
    SLuaModRecord *pConsole = FindModRecord("console");
    if (!pConsole)
        return;
    const int lTop = lua_gettop(L);
    lua_rawgeti(L, LUA_REGISTRYINDEX, pConsole->lEnvRef);
    char szExpr[320];
    SDL_snprintf(szExpr, sizeof(szExpr), "return %s", pszLine);
    bool bLoaded = LoadModChunk(L, szExpr, SDL_strlen(szExpr), "=console", -1);
    if (!bLoaded) {
        lua_pop(L, 1);
        bLoaded = LoadModChunk(L, pszLine, SDL_strlen(pszLine), "=console", -1);
    }
    if (!bLoaded) {
        ConsoleAddLog("error: %s", lua_tostring(L, -1));
        lua_settop(L, lTop);
        return;
    }
    lua_pushcfunction(L, ConsoleRunChunk);
    lua_insert(L, -2);
    ProtectedCall(L, 1, 0, "console", "console");
    lua_settop(L, lTop);
}

void DrawBuiltinModConsole()
{
    if (!g_ModLua.bConsoleOpen)
        return;
    ImGui::SetNextWindowPos(ImVec2(48.0f, 64.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(520.0f, 460.0f), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Open Blood Money Mod Console & Inspector  [F12]", &g_ModLua.bConsoleOpen)) {
        if (ImGui::Button("Hot-Reload All Mods")) {
            g_ModLua.bPendingHotReload = true;
            ConsoleAddLog("[hot-reload] Reload queued...");
        }
        ImGui::SameLine();
        ImGui::TextDisabled("Active mods: %d  |  Scene: %s", ModManagerActiveCount(), g_ModLua.szLastScene[0] ? g_ModLua.szLastScene : "(none)");
        ImGui::Separator();

        if (ImGui::BeginTabBar("##obm_console_tabs")) {
            if (ImGui::BeginTabItem("Lua REPL")) {
                ImGui::BeginChild("##repl_log", ImVec2(0, -40), ImGuiChildFlags_Borders);
                for (int32 i = 0; i < g_ModLua.lConsoleLogCount; i++)
                    ImGui::TextWrapped("%s", g_ModLua.aszConsoleLog[i]);
                ImGui::EndChild();
                bool bExec = ImGui::InputText("##repl_in", g_ModLua.szReplInput, sizeof(g_ModLua.szReplInput),
                    ImGuiInputTextFlags_EnterReturnsTrue);
                ImGui::SameLine();
                if (ImGui::Button("Run") || bExec) {
                    if (g_ModLua.L && g_ModLua.szReplInput[0]) {
                        ConsoleAddLog("> %s", g_ModLua.szReplInput);
                        RunConsoleLine(g_ModLua.L, g_ModLua.szReplInput);
                        g_ModLua.szReplInput[0] = 0;
                    }
                }
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Aim-to-Inspect & Contracts")) {
                float vHit[3] = { 0, 0, 0 }, vNorm[3] = { 0, 1, 0 }, fDist = 0.0f;
                REF rHit = 0;
                char szHitName[128] = "";
                bool bActor = false;
                bool bAim = false;
                float vForward[3];
                float vRight[3];
                if (g_ModLua.bHasCamPose && ModLuaCameraAxes(vForward, vRight)) {
                    float vEnd[3] = {
                        g_ModLua.vCamPos[0] + vForward[0] * 5000.0f,
                        g_ModLua.vCamPos[1] + vForward[1] * 5000.0f,
                        g_ModLua.vCamPos[2] + vForward[2] * 5000.0f
                    };
                    bAim = PerformWorldRaycast(g_ModLua.vCamPos, vEnd, vHit, vNorm, &fDist, &rHit, szHitName, sizeof(szHitName), &bActor);
                }
                if (bAim) {
                    ImGui::Text("Aimed: %s  (ref=0x%08x, %.0f cm)", szHitName[0] ? szHitName : "World",
                        static_cast<unsigned>(rHit), fDist);
                    ImGui::Text("Pos: (%.1f, %.1f, %.1f)", vHit[0], vHit[1], vHit[2]);
                    if (ImGui::Button("Teleport 47 Here")) {
                        if (ZHitman3 *pHitman = ModHitman()) {
                            float vDst[3] = { vHit[0], vHit[1] + 5.0f, vHit[2] };
                            MoveGeomWorldPos(pHitman, vDst);
                        }
                    }
                    if (bActor && rHit) {
                        ImGui::SameLine();
                        if (ImGui::Button("Toggle Enforcer")) {
                            SModAiTag *pT = FindOrAllocAiTag(rHit, true);
                            if (pT)
                                pT->bEnforcer = !pT->bEnforcer;
                        }
                        ImGui::SameLine();
                        if (ImGui::Button("Toggle Ally")) {
                            SModAiTag *pT = FindOrAllocAiTag(rHit, true);
                            if (pT)
                                pT->bAlly = !pT->bAlly;
                        }
                        if (ImGui::Button("Add NPC to Contract Draft") && g_ModLua.lContractDraftTargets < MOD_CONTRACT_MAX_TARGETS) {
                            const char *pszShort = szHitName;
                            for (const char *p = szHitName; *p; p++) {
                                if (*p == '!')
                                    pszShort = p + 1;
                            }
                            SDL_strlcpy(g_ModLua.aszContractDraftTargets[g_ModLua.lContractDraftTargets++], pszShort,
                                sizeof(g_ModLua.aszContractDraftTargets[0]));
                        }
                    }
                    if (rHit) {
                        ZGEOM *pHitG = ModRefToGeom(rHit);
                        if (CDoorBase *pDoor = FindDoorEvent(pHitG)) {
                            ImGui::SameLine();
                            if (ImGui::Button("Unlock & Open Door")) {
                                pDoor->Unlock();
                                pDoor->Open(0);
                            }
                        }
                        if (ZSecurityCamera *pCam = FindCameraEvent(pHitG)) {
                            ImGui::SameLine();
                            if (ImGui::Button("Disable Camera")) {
                                pCam->Command(pCam->m_msgDeactivate, 0);
                                pCam->m_eCurrentState = CS_OFFLINE;
                            }
                        }
                    }
                } else {
                    ImGui::TextDisabled("Aim at any NPC, door, camera, or surface in-game to inspect it.");
                }
                ImGui::Separator();
                ImGui::Text("Contract Creator (saves to Launcher CONTRACTS screen)");
                ImGui::InputText("Title", g_ModLua.szContractDraftTitle, sizeof(g_ModLua.szContractDraftTitle));
                ImGui::Checkbox("Suit Only Complication", &g_ModLua.bContractDraftSuitOnly);
                for (int32 i = 0; i < g_ModLua.lContractDraftTargets; i++)
                    ImGui::BulletText("Target %d: %s", i + 1, g_ModLua.aszContractDraftTargets[i]);
                if (g_ModLua.lContractDraftTargets > 0 && ImGui::Button("Save & Activate Contract")) {
                    SModContract C;
                    SDL_zero(C);
                    SDL_strlcpy(C.szTitle, g_ModLua.szContractDraftTitle[0] ? g_ModLua.szContractDraftTitle : "Custom Contract", sizeof(C.szTitle));
                    // A fresh id: ModContractsSave replaces a contract with the same one.
                    ModContractsMakeId(C.szTitle, C.szId, sizeof(C.szId));
                    SDL_strlcpy(C.szAuthor, "Player", sizeof(C.szAuthor));
                    char szScenePath[64];
                    SDL_snprintf(szScenePath, sizeof(szScenePath), "%.3s/%s", g_ModLua.szLastScene, g_ModLua.szLastScene);
                    SDL_strlcpy(C.szScene, szScenePath, sizeof(C.szScene));
                    SDL_strlcpy(C.szBriefing, "Player-created community contract.", sizeof(C.szBriefing));
                    SDL_strlcpy(C.szKillMethod, "Any Method", sizeof(C.szKillMethod));
                    C.bSuitOnly = g_ModLua.bContractDraftSuitOnly;
                    SDL_strlcpy(C.szDisguise, C.bSuitOnly ? "Suit Only" : "Any Disguise", sizeof(C.szDisguise));
                    C.lTargetCount = g_ModLua.lContractDraftTargets;
                    for (int32 i = 0; i < C.lTargetCount; i++)
                        SDL_strlcpy(C.aszTargets[i], g_ModLua.aszContractDraftTargets[i], sizeof(C.aszTargets[0]));
                    if (ModContractsSave(C)) {
                        ModContractsSetActive(C.szId);
                        ConsoleAddLog("saved contract '%s'", C.szTitle);
                    }
                }
                if (g_ModLua.lContractDraftTargets > 0) {
                    ImGui::SameLine();
                    if (ImGui::Button("Clear Draft"))
                        g_ModLua.lContractDraftTargets = 0;
                }
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }
    ImGui::End();
}

// --- The debug overlay's Mods tab ---

struct SModCostSDL {
    float fAverageMs;
    float fPeakMs;
    float fAverageCalls;
};

static SModCostSDL HistoryCost(const float *pfMs, const int32 *plCalls)
{
    SModCostSDL Cost = { 0.0f, 0.0f, 0.0f };
    for (int32 i = 0; i < MOD_LUA_PROFILE_FRAMES; i++) {
        Cost.fAverageMs += pfMs[i];
        Cost.fPeakMs = SDL_max(Cost.fPeakMs, pfMs[i]);
        if (plCalls)
            Cost.fAverageCalls += static_cast<float>(plCalls[i]);
    }
    Cost.fAverageMs /= MOD_LUA_PROFILE_FRAMES;
    Cost.fAverageCalls /= MOD_LUA_PROFILE_FRAMES;
    return Cost;
}

static const char *ModDisplayName(const char *pszModId)
{
    const int32 lCount = ModManagerCount();
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        if (pMod && SDL_strcmp(pMod->szId, pszModId) == 0)
            return pMod->szName;
    }
    return SDL_strcmp(pszModId, "console") == 0 ? "F12 console" : pszModId;
}

// The last MOD_LUA_PROFILE_FRAMES frames, oldest first, scaled to fMax.
static void HistoryPlot(const char *pszId, const float *pfMs, float fMax)
{
    ImGui::PlotLines(pszId, pfMs, MOD_LUA_PROFILE_FRAMES, g_ModLua.lProfileFrame, 0, 0.0f, fMax, ImVec2(-1.0f, ImGui::GetTextLineHeight() * 1.4f));
}

static void CostCells(const SModCostSDL &Cost, size_t lHeap, int32 lErrors, bool bCalls)
{
    ImGui::TableNextColumn();
    ImGui::Text("%.3f", Cost.fAverageMs);
    ImGui::TableNextColumn();
    ImGui::Text("%.3f", Cost.fPeakMs);
    ImGui::TableNextColumn();
    if (bCalls)
        ImGui::Text("%.1f", Cost.fAverageCalls);
    ImGui::TableNextColumn();
    ImGui::Text("%.0f", static_cast<double>(lHeap) / 1024.0);
    ImGui::TableNextColumn();
    if (lErrors)
        ImGui::TextColored(ImVec4(1.0f, 0.45f, 0.4f, 1.0f), "%d", lErrors);
    else
        ImGui::TextDisabled("0");
}

// What each Lua mod costs: its own Lua time per frame (calls into other mods
// excluded), the engine's calls into it, its live Lua heap and its errors,
// and the runtime's own C++ work. Opened from the F1 overlay.
void ModRuntimeDebugPanel()
{
    if (ModManagerSafeMode()) {
        ImGui::TextDisabled("Mods are off: the port was started in safe mode.");
        return;
    }
    if (!g_ModLua.L) {
        ImGui::TextDisabled("No Lua mods are running.");
        return;
    }
    ImGui::Text("Lua heap %.2f MB of %u MB", static_cast<double>(g_ModLua.lHeapBytes) / (1024.0 * 1024.0),
        static_cast<unsigned>(MOD_LUA_HEAP_LIMIT / (1024u * 1024u)));
    ImGui::TextDisabled("Times are milliseconds per game frame over the last %d frames (a 30 Hz frame is 33.3 ms).", MOD_LUA_PROFILE_FRAMES);

    float fPlotMax = 0.5f;
    SModCostSDL aCosts[MOD_LUA_MAX_MODS];
    for (int32 i = 0; i < g_ModLua.lModCount; i++) {
        aCosts[i] = HistoryCost(g_ModLua.aMods[i].afHistoryMs, g_ModLua.aMods[i].alHistoryCalls);
        fPlotMax = SDL_max(fPlotMax, aCosts[i].fPeakMs);
    }
    const SModCostSDL Runtime = HistoryCost(g_ModLua.afRuntimeHistoryMs, 0);
    fPlotMax = SDL_max(fPlotMax, Runtime.fPeakMs);

    const ImGuiTableFlags lFlags = ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingStretchProp;
    if (!ImGui::BeginTable("##mod_costs", 7, lFlags))
        return;
    ImGui::TableSetupColumn("Mod", ImGuiTableColumnFlags_WidthStretch, 2.2f);
    ImGui::TableSetupColumn("ms", ImGuiTableColumnFlags_WidthStretch, 0.7f);
    ImGui::TableSetupColumn("peak", ImGuiTableColumnFlags_WidthStretch, 0.7f);
    ImGui::TableSetupColumn("calls", ImGuiTableColumnFlags_WidthStretch, 0.6f);
    ImGui::TableSetupColumn("heap KB", ImGuiTableColumnFlags_WidthStretch, 0.7f);
    ImGui::TableSetupColumn("errors", ImGuiTableColumnFlags_WidthStretch, 0.5f);
    ImGui::TableSetupColumn("history", ImGuiTableColumnFlags_WidthStretch, 1.6f);
    ImGui::TableHeadersRow();

    float fTotalMs = Runtime.fAverageMs;
    float fTotalPeak = 0.0f;
    float afTotalHistory[MOD_LUA_PROFILE_FRAMES];
    for (int32 f = 0; f < MOD_LUA_PROFILE_FRAMES; f++)
        afTotalHistory[f] = g_ModLua.afRuntimeHistoryMs[f];
    for (int32 i = 0; i < g_ModLua.lModCount; i++) {
        const SLuaModRecord &Mod = g_ModLua.aMods[i];
        fTotalMs += aCosts[i].fAverageMs;
        for (int32 f = 0; f < MOD_LUA_PROFILE_FRAMES; f++)
            afTotalHistory[f] += Mod.afHistoryMs[f];
        // The console's row only once it has been used.
        if (SDL_strcmp(Mod.szId, "console") == 0 && aCosts[i].fPeakMs <= 0.0f && !Mod.lErrors)
            continue;
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::PushID(i);
        const bool bOpen = ImGui::TreeNodeEx(ModDisplayName(Mod.szId), Mod.lContextCount ? 0 : ImGuiTreeNodeFlags_Leaf);
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("%s", Mod.szId);
        CostCells(aCosts[i], g_ModLua.alHeapByMod[i], Mod.lErrors, true);
        ImGui::TableNextColumn();
        HistoryPlot("##history", Mod.afHistoryMs, fPlotMax);
        if (bOpen) {
            // Each caller's moving average, largest first.
            int32 alOrder[MOD_LUA_PROFILE_CONTEXTS];
            for (int32 c = 0; c < Mod.lContextCount; c++)
                alOrder[c] = c;
            for (int32 a = 1; a < Mod.lContextCount; a++) {
                for (int32 b = a; b > 0 && Mod.aContexts[alOrder[b]].fAverageMs > Mod.aContexts[alOrder[b - 1]].fAverageMs; b--) {
                    const int32 lSwap = alOrder[b];
                    alOrder[b] = alOrder[b - 1];
                    alOrder[b - 1] = lSwap;
                }
            }
            for (int32 c = 0; c < Mod.lContextCount; c++) {
                const SLuaProfileContext &Context = Mod.aContexts[alOrder[c]];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::Indent();
                ImGui::TextDisabled("%s", Context.szName);
                ImGui::Unindent();
                ImGui::TableNextColumn();
                ImGui::TextDisabled("%.3f", Context.fAverageMs);
            }
            ImGui::TreePop();
        }
        ImGui::PopID();
    }
    for (int32 f = 0; f < MOD_LUA_PROFILE_FRAMES; f++)
        fTotalPeak = SDL_max(fTotalPeak, afTotalHistory[f]);

    ImGui::TableNextRow();
    ImGui::TableNextColumn();
    ImGui::TextUnformatted("Mod runtime (C++)");
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("The runtime's own work each frame around the mods' Lua: the frame loop, ghosts, projectiles, patrols,\n"
                          "weather and the HUD and UI passes. Mod models, props and lights drawn by the renderer are not included.");
    CostCells(Runtime, g_ModLua.alHeapByMod[MOD_LUA_HEAP_RUNTIME], 0, false);
    ImGui::TableNextColumn();
    HistoryPlot("##runtime", g_ModLua.afRuntimeHistoryMs, fPlotMax);

    ImGui::TableNextRow();
    ImGui::TableNextColumn();
    ImGui::TextUnformatted("Total");
    ImGui::TableNextColumn();
    ImGui::Text("%.3f", fTotalMs);
    ImGui::TableNextColumn();
    ImGui::Text("%.3f", fTotalPeak);
    ImGui::TableNextColumn();
    ImGui::TableNextColumn();
    ImGui::Text("%.0f", static_cast<double>(g_ModLua.lHeapBytes) / 1024.0);
    ImGui::TableNextColumn();
    ImGui::TableNextColumn();
    HistoryPlot("##total", afTotalHistory, SDL_max(fPlotMax, fTotalPeak));
    ImGui::EndTable();
}
