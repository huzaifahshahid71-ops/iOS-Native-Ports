#include "engine/debug/_sdl/debugui.h"
#include "engine/debug/_sdl/debugstate.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/scene.h"

#include "imgui.h"

#include <SDL3/SDL.h>

extern ZEngineDataBase *g_pEngineData;

enum {
    DEBUG_STATE_NAME_INPUT = DEBUG_STATE_NAME_SIZE,
    DEBUG_STATE_LIST_HEIGHT = 220,
    DEBUG_STATE_KILOBYTE = 1024,
    DEBUG_STATE_TIME_TEXT = 32
};

static char s_szNewStateName[DEBUG_STATE_NAME_INPUT] = "state1";
static SDebugSaveState s_aStates[DEBUG_STATE_MAX];
static uint32 s_lStateCount;
static uint32 s_lStateSerial = 0xffffffff;
static bool s_bStatesLoaded;

// The state records the engine's own file name ("host0:SCENES\M00\M00_Main.gms").
// The table shows the scene path the debug window loads, without the device or
// the extension.
static const char *DisplayScene(const char *pszScene, char *pszText, uint32 lSize)
{
    const char *pszName = pszScene;
    const char *pszColon = SDL_strrchr(pszName, ':');
    if (pszColon)
        pszName = pszColon + 1;
    while (*pszName == '\\' || *pszName == '/')
        pszName++;
    if (SDL_strncasecmp(pszName, "SCENES\\", 7) == 0)
        pszName += 7;
    SDL_strlcpy(pszText, pszName, lSize);
    for (char *p = pszText; *p; p++) {
        if (*p == '\\')
            *p = '/';
    }
    char *pszDot = SDL_strrchr(pszText, '.');
    if (pszDot && SDL_strcasestr(pszDot, ".gms"))
        *pszDot = 0;
    return pszText;
}

static void FormatTime(uint64 lTime, char *pszText, uint32 lSize)
{
    SDL_Time Ticks = static_cast<SDL_Time>(lTime);
    SDL_DateTime Date;
    if (!lTime || !SDL_TimeToDateTime(Ticks, &Date, true)) {
        SDL_strlcpy(pszText, "-", lSize);
        return;
    }
    SDL_snprintf(pszText, lSize, "%04d-%02d-%02d %02d:%02d", Date.year, Date.month, Date.day, Date.hour, Date.minute);
}

static void RefreshStates()
{
    s_lStateCount = DebugStateEnumerate(s_aStates, DEBUG_STATE_MAX);
    s_lStateSerial = DebugUiActionSerial();
    s_bStatesLoaded = true;
}

static void DrawSaveControls()
{
    ImGui::Text("A state is the engine's own save game plus the scene it belongs to.");
    ImGui::TextDisabled("Files live in the port's user data under mc0/savestates.");
    ImGui::SetNextItemWidth(220.0f);
    ImGui::InputText("Name##statename", s_szNewStateName, sizeof(s_szNewStateName));
    bool bCanSave = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded && s_szNewStateName[0];
    if (!bCanSave)
        ImGui::BeginDisabled();
    if (ImGui::Button("Save current state")) {
        DebugUiQueueSaveState(s_szNewStateName);
    }
    if (!bCanSave)
        ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::Button("Refresh list"))
        RefreshStates();
    ImGui::SameLine();
    ImGui::TextDisabled("%u states", s_lStateCount);
}

static void DrawStateTable()
{
    if (!s_bStatesLoaded || s_lStateSerial != DebugUiActionSerial())
        RefreshStates();
    if (!s_lStateCount) {
        ImGui::TextDisabled("No save states yet.");
        return;
    }
    ImGui::BeginChild("##statelist", ImVec2(0.0f, DEBUG_STATE_LIST_HEIGHT), true);
    if (ImGui::BeginTable("##states", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("State");
        ImGui::TableSetupColumn("Scene");
        ImGui::TableSetupColumn("Frame");
        ImGui::TableSetupColumn("Size");
        ImGui::TableSetupColumn("");
        ImGui::TableHeadersRow();
        for (uint32 i = 0; i != s_lStateCount; i++) {
            const SDebugSaveState &State = s_aStates[i];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(State.szName);
            ImGui::TableNextColumn();
            char szScene[DEBUG_STATE_SCENE_SIZE];
            ImGui::TextUnformatted(DisplayScene(State.szScene, szScene, sizeof(szScene)));
            if (ImGui::IsItemHovered()) {
                char szTime[DEBUG_STATE_TIME_TEXT];
                FormatTime(State.lTime, szTime, sizeof(szTime));
                ImGui::SetTooltip("%s\nsaved %s", State.szScene, szTime);
            }
            ImGui::TableNextColumn();
            ImGui::Text("%u", State.lFrame);
            ImGui::TableNextColumn();
            ImGui::Text("%u KB", (State.lControlSize + State.lDataSize) / DEBUG_STATE_KILOBYTE);
            ImGui::TableNextColumn();
            ImGui::PushID(static_cast<int>(i));
            if (ImGui::Button("Load"))
                DebugUiQueueLoadState(State.szName);
            ImGui::SameLine();
            if (ImGui::Button("Delete"))
                DebugUiQueueDeleteState(State.szName);
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::EndChild();
}

void DebugPanelStates()
{
    DrawSaveControls();
    ImGui::Separator();
    DrawStateTable();
}
