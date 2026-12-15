#include "engine/debug/_sdl/debugui.h"
#include "engine/debug/_sdl/debuggame.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/system/_sdl/disc.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

#include "imgui.h"

#include <SDL3/SDL.h>

extern ZEngineDataBase *g_pEngineData;

enum {
    DEBUG_SCENE_MAX = 192,
    DEBUG_SCENE_NAME = 96,
    DEBUG_SCENE_LEVEL = 32,
    DEBUG_ITEM_FILTER_SIZE = 64,
    DEBUG_ITEM_LIST_HEIGHT = 180,
    DEBUG_SCENE_LIST_HEIGHT = 170
};

struct SDebugSceneList {
    char aNames[DEBUG_SCENE_MAX][DEBUG_SCENE_NAME];
    uint32 lCount;
};

struct SDebugSceneCollector {
    SDebugSceneList *pList;
    char szLevel[DEBUG_SCENE_LEVEL];
};

static SDebugSceneList s_Scenes;
static bool s_bScenesLoaded;
static int32 s_iSelectedScene = -1;
static char s_szSceneFilter[DEBUG_ITEM_FILTER_SIZE];
static char s_szItemFilter[DEBUG_ITEM_FILTER_SIZE];

static void AddScene(SDebugSceneList *pList, const char *pszName)
{
    if (pList->lCount == DEBUG_SCENE_MAX || !pszName || !pszName[0])
        return;
    for (uint32 i = 0; i != pList->lCount; i++) {
        if (SDL_strcasecmp(pList->aNames[i], pszName) == 0)
            return;
    }
    SDL_strlcpy(pList->aNames[pList->lCount], pszName, DEBUG_SCENE_NAME);
    pList->lCount++;
}

static void SortScenes(SDebugSceneList *pList)
{
    for (uint32 i = 1; i < pList->lCount; i++) {
        char szName[DEBUG_SCENE_NAME];
        SDL_strlcpy(szName, pList->aNames[i], sizeof(szName));
        uint32 j = i;
        while (j > 0 && SDL_strcasecmp(pList->aNames[j - 1], szName) > 0) {
            SDL_strlcpy(pList->aNames[j], pList->aNames[j - 1], DEBUG_SCENE_NAME);
            j--;
        }
        SDL_strlcpy(pList->aNames[j], szName, DEBUG_SCENE_NAME);
    }
}

static bool ZipStem(const char *pszName, char *pszStem, uint32 lStemSize)
{
    size_t lLength = strlen(pszName);
    if (lLength < 5 || SDL_strcasecmp(pszName + lLength - 4, ".zip") != 0)
        return false;
    if (lLength - 4 >= lStemSize)
        return false;
    memcpy(pszStem, pszName, lLength - 4);
    pszStem[lLength - 4] = 0;
    return true;
}

// Whether a scene is a level: Loader_Sequence and errormessages are archives of
// engine resources whose scene files would load through the same path, but
// they are not playable levels.
static bool IsLevelScene(const char *pszScene)
{
    return SDL_strcasecmp(pszScene, "Loader_Sequence") != 0 && SDL_strcasecmp(pszScene, "errormessages") != 0;
}

static void CollectScenes(void *pUserData, const char *pszName, bool bDirectory)
{
    SDebugSceneCollector *pCollector = static_cast<SDebugSceneCollector *>(pUserData);
    if (bDirectory)
        return;
    char szStem[DEBUG_SCENE_NAME];
    if (!ZipStem(pszName, szStem, sizeof(szStem)))
        return;
    // The disc stores the archive under its shortened 8.3 name, while the engine
    // loads the scene by the long name inside it (the .SUP member). Loading the
    // 8.3 name fails DoLoadScene's .SUP lookup and hits a ZDebugBreak.
    char szArchive[2 * DEBUG_SCENE_NAME];
    if (pCollector->szLevel[0])
        SDL_snprintf(szArchive, sizeof(szArchive), "SCENES/%s/%s", pCollector->szLevel, pszName);
    else
        SDL_snprintf(szArchive, sizeof(szArchive), "SCENES/%s", pszName);
    char szScene[DEBUG_SCENE_NAME];
    if (!DiscArchiveSceneName(szArchive, szScene, sizeof(szScene)) || !IsLevelScene(szScene))
        return;
    if (pCollector->szLevel[0]) {
        char szFull[DEBUG_SCENE_NAME];
        SDL_snprintf(szFull, sizeof(szFull), "%s/%s", pCollector->szLevel, szScene);
        AddScene(pCollector->pList, szFull);
    } else {
        AddScene(pCollector->pList, szScene);
    }
}

static void CollectLevels(void *pUserData, const char *pszName, bool bDirectory)
{
    SDebugSceneCollector *pCollector = static_cast<SDebugSceneCollector *>(pUserData);
    if (!bDirectory || SDL_strcasecmp(pszName, "ALLLEVEL") == 0)
        return;
    char szPath[DEBUG_SCENE_NAME];
    SDL_snprintf(szPath, sizeof(szPath), "SCENES/%s", pszName);
    SDL_strlcpy(pCollector->szLevel, pszName, sizeof(pCollector->szLevel));
    DiscListDirectory(szPath, CollectScenes, pCollector);
    pCollector->szLevel[0] = 0;
}

static void RefreshSceneList()
{
    s_Scenes.lCount = 0;
    SDebugSceneCollector Collector;
    Collector.pList = &s_Scenes;
    Collector.szLevel[0] = 0;
    // The front-end scenes (boot menu, attract mode, title) sit directly in
    // SCENES; the missions are one directory deep.
    DiscListDirectory("SCENES", CollectScenes, &Collector);
    DiscListDirectory("SCENES", CollectLevels, &Collector);
    SortScenes(&s_Scenes);
    if (SDL_getenv("OPENBLOOD_DEBUG_UI_TRACE")) {
        for (uint32 i = 0; i != s_Scenes.lCount; i++)
            SDL_Log("debug ui scene %u: %s", i, s_Scenes.aNames[i]);
    }
    s_bScenesLoaded = true;
}

static bool MatchesFilter(const char *pszText, const char *pszFilter)
{
    if (!pszFilter || !pszFilter[0])
        return true;
    return SDL_strcasestr(pszText, pszFilter) != 0;
}

static void DrawScenes()
{
    if (!s_bScenesLoaded)
        RefreshSceneList();
    ImGui::Text("Current scene: %s", g_pEngineData ? g_pEngineData->GetSceneName() : "-");
    if (ImGui::Button("Refresh scene list"))
        RefreshSceneList();
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputTextWithHint("##scenefilter", "filter scenes", s_szSceneFilter, sizeof(s_szSceneFilter));
    ImGui::BeginChild("##scenelist", ImVec2(0.0f, DEBUG_SCENE_LIST_HEIGHT), true);
    for (uint32 i = 0; i != s_Scenes.lCount; i++) {
        const char *pszScene = s_Scenes.aNames[i];
        if (!MatchesFilter(pszScene, s_szSceneFilter))
            continue;
        if (ImGui::Selectable(pszScene, s_iSelectedScene == static_cast<int32>(i)))
            s_iSelectedScene = static_cast<int32>(i);
    }
    ImGui::EndChild();
    if (s_iSelectedScene >= 0 && static_cast<uint32>(s_iSelectedScene) < s_Scenes.lCount) {
        if (ImGui::Button("Load selected scene")) {
            DebugUiQueueLoadScene(s_Scenes.aNames[s_iSelectedScene]);
        }
        ImGui::SameLine();
        ImGui::TextDisabled("%s", s_Scenes.aNames[s_iSelectedScene]);
    }
    ImGui::TextDisabled("%u scenes on the disc", s_Scenes.lCount);
}

static void DrawPlayer()
{
    ZHM3GameData *pData = DebugGameData();
    ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
    if (!pHitman) {
        ImGui::TextDisabled("No player: load a mission scene to use these controls.");
        return;
    }
    static float s_fHealth = 0.0f;
    static bool s_bEditingHealth = false;
    float fHealth = pHitman->m_fHitpoints;
    float fMaxHealth = pHitman->m_fHitpointsMax;
    if (fMaxHealth <= 0.0f)
        fMaxHealth = 100.0f;
    if (!s_bEditingHealth)
        s_fHealth = fHealth;
    ImGui::Text("Hitpoints: %.0f of %.0f", fHealth, fMaxHealth);
    ImGui::SetNextItemWidth(220.0f);
    ImGui::SliderFloat("##hitpoints", &s_fHealth, 0.0f, fMaxHealth, "%.0f");
    s_bEditingHealth = ImGui::IsItemActive();
    if (ImGui::IsItemDeactivatedAfterEdit())
        pHitman->SetHitpoints(s_fHealth);
    ImGui::SameLine();
    if (ImGui::Button("Full"))
        pHitman->SetHitpoints(fMaxHealth);
    bool bGodMode = pHitman->GodMode();
    if (ImGui::Checkbox("God mode", &bGodMode))
        pHitman->SetGodMode(bGodMode);
    ImGui::SameLine();
    bool bInfiniteAmmo = g_pEngineData && g_pEngineData->m_bInfAmmo;
    if (ImGui::Checkbox("Infinite ammo", &bInfiniteAmmo) && g_pEngineData)
        g_pEngineData->m_bInfAmmo = bInfiniteAmmo;
}

static void DrawItems()
{
    ZHM3GameData *pData = DebugGameData();
    if (!pData) {
        ImGui::TextDisabled("No game data yet.");
        return;
    }
    if (ImGui::Button("Give default weapons"))
        DebugUiQueueAction(DEBUG_ACTION_GIVE_DEFAULT_WEAPONS, "");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputTextWithHint("##itemfilter", "filter items", s_szItemFilter, sizeof(s_szItemFilter));
    int32 lTemplates = pData->GetNumItemTemplates();
    ImGui::TextDisabled("%d item templates in this scene", lTemplates);
    ImGui::BeginChild("##itemlist", ImVec2(0.0f, DEBUG_ITEM_LIST_HEIGHT), true);
    int32 lShown = 0;
    for (int32 i = 0; i < lTemplates; i++) {
        ZGEOM *pGeom = pData->GetItemTemplate(i);
        if (!pGeom)
            continue;
        const char *pszName = pGeom->Name();
        if (!pszName || !MatchesFilter(pszName, s_szItemFilter))
            continue;
        lShown++;
        ImGui::PushID(i);
        if (ImGui::Button("Give"))
            DebugUiQueueGiveItem(pszName);
        ImGui::SameLine();
        ImGui::TextUnformatted(pszName);
        ImGui::PopID();
    }
    if (!lShown)
        ImGui::TextDisabled("nothing matches");
    ImGui::EndChild();
}

static void DrawDebugToggles()
{
    if (!g_pEngineData) {
        ImGui::TextDisabled("No engine data yet.");
        return;
    }
    bool bPaused = g_pEngineData->m_bPause;
    if (ImGui::Checkbox("Pause scene", &bPaused))
        g_pEngineData->m_bPause = bPaused;
    ImGui::SameLine();
    bool bFrozen = g_pEngineData->m_bFrozen;
    if (ImGui::Checkbox("Freeze updates", &bFrozen))
        g_pEngineData->m_bFrozen = bFrozen;
}

void DebugPanelScenario()
{
    if (ImGui::CollapsingHeader("Scene", ImGuiTreeNodeFlags_DefaultOpen))
        DrawScenes();
    if (ImGui::CollapsingHeader("Player", ImGuiTreeNodeFlags_DefaultOpen))
        DrawPlayer();
    if (ImGui::CollapsingHeader("Items and weapons", ImGuiTreeNodeFlags_DefaultOpen))
        DrawItems();
    if (ImGui::CollapsingHeader("Engine"))
        DrawDebugToggles();
}
