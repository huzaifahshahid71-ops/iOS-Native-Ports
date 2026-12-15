#include "engine/debug/_sdl/debugui.h"
#include "engine/debug/_sdl/debuggame.h"
#include "hitman3/levelcontrol/_sdl/levelcontrolportsdl.h"
#include "engine/debug/_sdl/debugstate.h"
#include "engine/debug/_sdl/pcfixestestsdl.h"
#include "engine/debug/_sdl/modelstestsdl.h"
#include "engine/debug/_sdl/pctexttestsdl.h"
#include "engine/debug/_sdl/pcanimtestsdl.h"
#include "engine/debug/_sdl/pclayouttestsdl.h"
#include "engine/debug/_sdl/pctuningtestsdl.h"
#include "engine/debug/_sdl/scenefxtestsdl.h"
#include "engine/system/_sdl/crashcontext.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "openblood/crt.h"

#include "engine/enginedata/scene.h"
#include "engine/enginedata/locale.h"
#include "engine/zstdlib/iozip.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "hitman3/levelcontrol/rating.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/hitman3/hm3gamedata.h"

#include "imgui.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/mods/_sdl/modglb.h"
#include "hitman3/gui/_sdl/hudstylesdl.h"
#include "hitman3/hitman3/_sdl/launchersdl.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlgpu3.h"

#include <SDL3/SDL.h>

extern ZEngineDataBase *g_pEngineData;

enum {
    DEBUG_ACTION_MAX = 16,
    DEBUG_STATUS_SIZE = 256,
    DEBUG_WINDOW_INITIAL_WIDTH = 620,
    DEBUG_WINDOW_INITIAL_HEIGHT = 560
};

struct SDebugUi {
    bool bInitialized;
    bool bOverlay;
    bool bOpen;
    bool bPositioned;
    bool bFrameReady;
    bool bReadRatingLocale;
    char *pRatingLocale;
    bool bShowDemo;
    bool bTrace;
    char szStatus[DEBUG_STATUS_SIZE];
    uint32 lActionSerial;
    // A tab to bring to the front the next time the window is drawn
    // (OPENBLOOD_DEBUG_UI_TAB, also when the overlay starts closed), or -1,
    // and a mod's tab by its title (DebugUiOpenModTab), or "".
    int32 lSelectTab;
    char szSelectModTab[48];
    uint32 lGameFrame;
    SDebugAction aActions[DEBUG_ACTION_MAX];
    uint32 lNrActions;
};

static SDebugUi s_Ui;

static const float HUD_FONT_SIZE = 32.0f;
static ImFont *s_pHudFont;
static ImFont *s_pHudCondensedFont;
static ImFont *s_pHudHeavyFont;

// The fonts belong to the ImGui context: once it is destroyed they are gone,
// and a launcher run after Quit to launcher (the touch layout editor's HUD
// style) took a freed font for one that is there.
static void ForgetHudFonts()
{
    s_pHudFont = 0;
    s_pHudCondensedFont = 0;
    s_pHudHeavyFont = 0;
}

ImFont *DebugUiHudFont()
{
    return s_pHudFont;
}

ImFont *DebugUiHudCondensedFont()
{
    return s_pHudCondensedFont;
}

ImFont *DebugUiHudHeavyFont()
{
    return s_pHudHeavyFont;
}

bool DebugUiEnabled()
{
    const char *pszValue = SDL_getenv("OPENBLOOD_DEBUG_UI");
    return !pszValue || !pszValue[0] || SDL_strcmp(pszValue, "0") != 0;
}

bool DebugUiInitialize(SDL_GPUDevice *pDevice, SDL_Window *pWindow, SDL_GPUTextureFormat SwapchainFormat)
{
    if (s_Ui.bInitialized)
        return true;
    s_Ui.bInitialized = true;
    s_Ui.bOverlay = false;
    s_Ui.bOpen = false;
    s_Ui.bPositioned = false;
    s_Ui.lNrActions = 0;
    s_Ui.szStatus[0] = 0;
    s_Ui.bShowDemo = false;
    s_Ui.bTrace = SDL_getenv("OPENBLOOD_DEBUG_UI_TRACE") != 0;
    s_Ui.lSelectTab = -1;
    s_Ui.lGameFrame = 0;
    const char *pszTab = SDL_getenv("OPENBLOOD_DEBUG_UI_TAB");
    if (pszTab && pszTab[0])
        s_Ui.lSelectTab = SDL_atoi(pszTab);
    if (s_Ui.lSelectTab < 0 || s_Ui.lSelectTab >= DEBUG_TAB_COUNT)
        s_Ui.lSelectTab = -1;
    DebugStateInitialize();
    // Any active mod may draw over the game (the built-in rating, Instinct's
    // markers), whether or not it has registered its listeners yet.
    const bool bInGameUi = ModRuntimeHudWanted() || ModManagerActiveCount() > 0 || TouchControlsSupported();
    if (!DebugUiEnabled() && !bInGameUi) {
        // The queued actions and the scene/save-state hooks stay available so
        // the stress runs can drive the engine without a window.
        return true;
    }
    if (!pDevice || !pWindow || SwapchainFormat == SDL_GPU_TEXTUREFORMAT_INVALID)
        return true;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &Io = ImGui::GetIO();
    Io.IniFilename = 0;
    Io.LogFilename = 0;
    // The debug overlay keeps ImGui's own font; the HUD elements the port
    // draws over the game use the launcher's.
    Io.Fonts->AddFontDefault();
    int lFontSize = 0;
    const unsigned char *pFont = LauncherFontData(&lFontSize);
    ImFontConfig FontConfig;
    FontConfig.FontDataOwnedByAtlas = false;
    s_pHudFont = Io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char *>(pFont), lFontSize, HUD_FONT_SIZE, &FontConfig);
    pFont = LauncherCondensedFontData(&lFontSize);
    s_pHudCondensedFont = Io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char *>(pFont), lFontSize, HUD_FONT_SIZE, &FontConfig);
    pFont = LauncherHeavyFontData(&lFontSize);
    s_pHudHeavyFont = Io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char *>(pFont), lFontSize, HUD_FONT_SIZE, &FontConfig);
    ImGui::StyleColorsDark();
    ImGuiStyle &Style = ImGui::GetStyle();
    Style.WindowRounding = 4.0f;
    Style.FrameRounding = 3.0f;
    Style.WindowBorderSize = 1.0f;
    if (!ImGui_ImplSDL3_InitForSDLGPU(pWindow)) {
        SDL_Log("debug overlay: SDL3 platform backend failed (%s)", SDL_GetError());
        ImGui::DestroyContext();
        ForgetHudFonts();
        return true;
    }
    ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_Manual, 0, 0);
    ImGui_ImplSDLGPU3_InitInfo Info;
    Info.Device = pDevice;
    Info.ColorTargetFormat = SwapchainFormat;
    Info.MSAASamples = SDL_GPU_SAMPLECOUNT_1;
    Info.SwapchainComposition = SDL_GPU_SWAPCHAINCOMPOSITION_SDR;
    Info.PresentMode = SDL_GPU_PRESENTMODE_VSYNC;
    if (!ImGui_ImplSDLGPU3_Init(&Info)) {
        SDL_Log("debug overlay: SDL_GPU renderer backend failed (%s)", SDL_GetError());
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
        ForgetHudFonts();
        return true;
    }
    PortModRegisterDevice(pDevice);
    s_Ui.bOverlay = true;
    const char *pszStart = SDL_getenv("OPENBLOOD_DEBUG_UI");
    s_Ui.bOpen = pszStart && pszStart[0] && DebugUiEnabled() && SDL_strcasecmp(pszStart, "closed") != 0;
    if (s_Ui.bOpen)
        SDL_Log("debug overlay ready, Shift+F1 or F10 toggles it");
    return true;
}

void DebugUiShutdown()
{
    if (!s_Ui.bInitialized)
        return;
    DebugStateShutdown();
    SDL_free(s_Ui.pRatingLocale);
    s_Ui.pRatingLocale = 0;
    s_Ui.bReadRatingLocale = false;
    s_Ui.bFrameReady = false;
    // Mods' models hold textures and buffers of the device the session closes
    // (their own device pointer, so a no-op when none was made).
    ModModelsShutdownGpu();
    if (s_Ui.bOverlay) {
        PortModHudShutdownGpu();
        PortModRegisterDevice(0);
        ImGui_ImplSDLGPU3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }
    ForgetHudFonts();
    s_Ui.bInitialized = false;
    s_Ui.bOverlay = false;
}

bool DebugUiIsOpen()
{
    // The launcher's settings over the game take the input as the overlay does.
    if (LauncherSettingsTakesInput())
        return true;
    return s_Ui.bInitialized && s_Ui.bOverlay && (s_Ui.bOpen || ModRuntimeWantsUiInput());
}

void DebugUiSetOpen(bool bOpen)
{
    if (!s_Ui.bInitialized || !s_Ui.bOverlay)
        return;
    s_Ui.bOpen = bOpen && DebugUiEnabled();
}

void DebugUiToggle()
{
    DebugUiSetOpen(!s_Ui.bOpen);
}

void DebugUiOpenModTab(const char *pszTitle)
{
    DebugUiSetOpen(true);
    SDL_strlcpy(s_Ui.szSelectModTab, pszTitle ? pszTitle : "", sizeof(s_Ui.szSelectModTab));
}

bool DebugUiProcessEvent(const SDL_Event &Event)
{
    if (!s_Ui.bInitialized || !s_Ui.bOverlay)
        return false;
    // Bare F1 is PC's ToggleCamera (first-person view); toggle the debug overlay
    // with the bound Debug menu key (default F10) or Shift+F1.
    if (DebugUiEnabled() && Event.type == SDL_EVENT_KEY_DOWN && !Event.key.repeat &&
        ((Event.key.scancode == SDL_SCANCODE_F1 && (Event.key.mod & SDL_KMOD_SHIFT)) ||
            SettingsActionMatchesKey(INPUT_ACTION_DEBUG_MENU, Event.key.scancode))) {
        DebugUiToggle();
        return true;
    }
    if (DebugUiEnabled() && Event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN &&
        SettingsActionMatchesGamepad(INPUT_ACTION_DEBUG_MENU, Event.gbutton.button)) {
        DebugUiToggle();
        return true;
    }
    if (Event.type == SDL_EVENT_KEY_DOWN && !Event.key.repeat &&
        SettingsActionMatchesKey(INPUT_ACTION_MOD_INSPECTOR, Event.key.scancode)) {
        ModRuntimeToggleConsole();
        return true;
    }
    if (Event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN &&
        SettingsActionMatchesGamepad(INPUT_ACTION_MOD_INSPECTOR, Event.gbutton.button)) {
        ModRuntimeToggleConsole();
        return true;
    }
    ImGui_ImplSDL3_ProcessEvent(&Event);
    return false;
}

bool DebugUiWantsKeyboard()
{
    if (LauncherSettingsTakesInput())
        return true;
    if (!s_Ui.bInitialized || !s_Ui.bOverlay || (!s_Ui.bOpen && !ModRuntimeWantsUiInput()))
        return false;
    return ImGui::GetIO().WantTextInput;
}

static void DrawMenuBar()
{
    if (!ImGui::BeginMenuBar())
        return;
    if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("Dear ImGui demo", 0, &s_Ui.bShowDemo);
        ImGui::EndMenu();
    }
    ImGui::EndMenuBar();
}

// Gameplay scenes omit the newspaper strings. All results scenes carry the
// same rating table, including names in the language of the mounted disc.
static const char *MissionRatingName(const sStatStruct &stats)
{
    if (!s_Ui.bReadRatingLocale) {
        s_Ui.bReadRatingLocale = true;
        FsZip_t archive;
        if (archive.initFS("cdrom0:\\SCENES\\M01\\M01_NEWS.ZIP;1", IOFS_READONLY)) {
            const char *member = "*M01_news.LOC";
            long size = archive.GetSize(member);
            if (size > 0) {
                char *buffer = static_cast<char *>(SDL_malloc(size));
                if (buffer && archive.Load(member, buffer, size, 0) == size)
                    s_Ui.pRatingLocale = buffer;
                else
                    SDL_free(buffer);
            }
        }
    }
    char key[96];
    if (stats.eSpecial)
        SDL_snprintf(key, sizeof(key), "NewsPaper/Statistics/Rating/SpecialRating%u", stats.eSpecial);
    else
        SDL_snprintf(key, sizeof(key), "NewsPaper/Statistics/Rating/%ux%u", stats.eViolence, stats.eNoise);
    const char *name = ResourceCollection::GetPackedResourceText(s_Ui.pRatingLocale, key);
    return name ? name : "Rating unavailable";
}

// The live rating's name in capitals and whether Suit Only is lost, or false
// outside a mission (the hideout and menus).
bool DebugUiMissionRating(char *pszRating, int lSize, bool *pbSuitLost)
{
    ZHM3GameData *game = DebugGameData();
    if (!game || !game->GetHitman() || !game->GetLevelControl() || !g_pEngineData ||
        !g_pEngineData->m_pScene || !g_pEngineData->m_pScene->m_Loaded)
        return false;
    const char *scene = g_pEngineData->GetSceneName();
    if (!scene || !SDL_strcasestr(scene, "_main") || SDL_strcasestr(scene, "hideout"))
        return false;
    sStatStruct stats;
    PortLiveRatingStats(game->GetLevelControl(), stats);
    ZRatingSystem *rating = game->GetRatingSystem();
    rating->CalculateRating(&stats);
    rating->CalculateSpecialRating(&stats);
    SDL_strlcpy(pszRating, MissionRatingName(stats), lSize);
    for (char *p = pszRating; *p; p++)
        *p = static_cast<char>(SDL_toupper(static_cast<unsigned char>(*p)));
    *pbSuitLost = stats.lDisguisesUsed != 0;
    return true;
}

// What is costing the rating: each noise and violence entry
// ZRatingSystem::CalculateRating counts that is not zero, with the same
// difficulty rules (target bodies count from Expert, items left behind on
// Professional). Silent Assassin needs none of them.
int32 DebugUiRatingReasons(SRatingReasonSDL *pReasons, int32 lMax)
{
    ZHM3GameData *game = DebugGameData();
    if (!game || !game->GetLevelControl() || !game->GetLevelLinking())
        return 0;
    sStatStruct stats;
    PortLiveRatingStats(game->GetLevelControl(), stats);
    const uint32 lDifficulty = game->GetLevelLinking()->GetDifficulty();
    const struct {
        const char *pszName;
        uint32 lCount;
    } aAll[] = {
        { "WITNESSES", stats.lWitnesses },
        { "BODIES FOUND", stats.lBodiesFound + (lDifficulty >= eEXPERT ? stats.lTargetBodiesFound : 0) },
        { "SEDATED BODIES FOUND", stats.lSedatedBodiesFound },
        { "CAUGHT ON CAMERA", stats.lCaughtOnTape },
        { "COVER BLOWN", stats.lCoverBlown },
        { "FRISKS FAILED", stats.lFriskFailed },
        { "WEAPONS LEFT", lDifficulty == ePROFESSIONAL ? stats.lCustomWeaponsLeftOnLevel : 0 },
        { "SUIT LEFT", lDifficulty == ePROFESSIONAL ? stats.lSuitLeftOnLevel : 0 },
        { "INNOCENTS KILLED", stats.lInnocentsKilled },
        { "INNOCENTS WOUNDED", stats.lInnocentsWounded },
        { "ENEMIES KILLED", stats.lEnemiesKilled },
        { "ENEMIES WOUNDED", stats.lEnemiesWounded },
        { "POLICE KILLED", stats.lPoliceMenKilled },
        { "POLICE WOUNDED", stats.lPoliceMenWounded },
    };
    int32 lCount = 0;
    for (uint32 i = 0; i != SDL_arraysize(aAll) && lCount != lMax; i++) {
        if (aAll[i].lCount) {
            pReasons[lCount].pszName = aAll[i].pszName;
            pReasons[lCount].lCount = aAll[i].lCount;
            lCount++;
        }
    }
    return lCount;
}

void DebugUiBeginFrame()
{
    if (!s_Ui.bInitialized || !s_Ui.bOverlay)
        return;
    ImGui_ImplSDLGPU3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ModRuntimeHudDraw();
    ModRuntimeUiDraw();
    TouchControlsDraw();
    if (s_Ui.bOpen) {
        if (!s_Ui.bPositioned) {
            ImGui::SetNextWindowPos(ImVec2(24.0f, 24.0f), ImGuiCond_Once);
            ImGui::SetNextWindowSize(ImVec2(DEBUG_WINDOW_INITIAL_WIDTH, DEBUG_WINDOW_INITIAL_HEIGHT), ImGuiCond_Once);
            s_Ui.bPositioned = true;
        }
        ImGui::Begin("Open Blood Money Debug", &s_Ui.bOpen, ImGuiWindowFlags_MenuBar);
        DrawMenuBar();
        if (s_Ui.bShowDemo)
            ImGui::ShowDemoWindow(&s_Ui.bShowDemo);
        if (ImGui::BeginTabBar("##tabs")) {
            const int32 lSelect = s_Ui.lSelectTab;
            s_Ui.lSelectTab = -1;
            ImGuiTabItemFlags lFirstFlags = lSelect == DEBUG_TAB_PERFORMANCE ? ImGuiTabItemFlags_SetSelected : 0;
            ImGuiTabItemFlags lScenarioFlags = lSelect == DEBUG_TAB_SCENARIOS ? ImGuiTabItemFlags_SetSelected : 0;
            ImGuiTabItemFlags lStateFlags = lSelect == DEBUG_TAB_STATES ? ImGuiTabItemFlags_SetSelected : 0;
            ImGuiTabItemFlags lModFlags = lSelect == DEBUG_TAB_MODS ? ImGuiTabItemFlags_SetSelected : 0;
            ImGuiTabItemFlags lLogFlags = lSelect == DEBUG_TAB_LOG ? ImGuiTabItemFlags_SetSelected : 0;
            if (ImGui::BeginTabItem("Performance", 0, lFirstFlags)) {
                DebugPanelPerformance();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Scenarios", 0, lScenarioFlags)) {
                DebugPanelScenario();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Save states", 0, lStateFlags)) {
                DebugPanelStates();
                ImGui::EndTabItem();
            }
            // The tabs mods add (the built-in cheat menu's among them).
            ModRuntimeDebugTabs(s_Ui.szSelectModTab[0] ? s_Ui.szSelectModTab : 0);
            s_Ui.szSelectModTab[0] = 0;
            if (ImGui::BeginTabItem("Mods", 0, lModFlags)) {
                ModRuntimeDebugPanel();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Log", 0, lLogFlags)) {
                DebugPanelLog();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
        if (s_Ui.szStatus[0])
            ImGui::TextWrapped("%s", s_Ui.szStatus);
        ImGui::Separator();
        ImGui::TextDisabled("F10 or Shift+F1 toggles the overlay, the game keeps running behind it.");
        ImGui::End();
    }
    ImGui::Render();
    s_Ui.bFrameReady = true;
}

void DebugUiRender(SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pSwapchain)
{
    if (!s_Ui.bInitialized || !s_Ui.bOverlay || !pCommands || !pSwapchain)
        return;
    if (!s_Ui.bFrameReady)
        return;
    s_Ui.bFrameReady = false;
    ImDrawData *pDrawData = ImGui::GetDrawData();
    if (!pDrawData || pDrawData->CmdListsCount == 0)
        return;
    ImGui_ImplSDLGPU3_PrepareDrawData(pDrawData, pCommands);
    SDL_GPUColorTargetInfo Target;
    SDL_zero(Target);
    Target.texture = pSwapchain;
    Target.load_op = SDL_GPU_LOADOP_LOAD;
    Target.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPURenderPass *pPass = SDL_BeginGPURenderPass(pCommands, &Target, 1, 0);
    if (!pPass)
        return;
    ImGui_ImplSDLGPU3_RenderDrawData(pDrawData, pCommands, pPass);
    SDL_EndGPURenderPass(pPass);
}

void DebugUiSetStatus(const char *pszStatus)
{
    SDL_strlcpy(s_Ui.szStatus, pszStatus ? pszStatus : "", sizeof(s_Ui.szStatus));
    if (s_Ui.szStatus[0]) {
        CrashContextAdd("debug ui: %s", s_Ui.szStatus);
        if (s_Ui.bTrace)
            SDL_Log("debug ui: %s", s_Ui.szStatus);
    }
}

void DebugUiQueueAction(EDebugActionType eType, const char *pszText)
{
    if (s_Ui.lNrActions == DEBUG_ACTION_MAX) {
        for (uint32 i = 0; i + 1 < DEBUG_ACTION_MAX; i++)
            s_Ui.aActions[i] = s_Ui.aActions[i + 1];
        s_Ui.lNrActions--;
    }
    SDebugAction &Action = s_Ui.aActions[s_Ui.lNrActions++];
    Action.eType = eType;
    SDL_strlcpy(Action.szText, pszText ? pszText : "", sizeof(Action.szText));
}

void DebugUiQueueLoadScene(const char *pszScene)
{
    DebugUiQueueAction(DEBUG_ACTION_LOAD_SCENE, pszScene);
}

void DebugUiQueueSaveState(const char *pszName)
{
    DebugUiQueueAction(DEBUG_ACTION_SAVE_STATE, pszName);
}

void DebugUiQueueLoadState(const char *pszName)
{
    DebugUiQueueAction(DEBUG_ACTION_LOAD_STATE, pszName);
}

void DebugUiQueueDeleteState(const char *pszName)
{
    DebugUiQueueAction(DEBUG_ACTION_DELETE_STATE, pszName);
}

void DebugUiQueueGiveItem(const char *pszItem)
{
    DebugUiQueueAction(DEBUG_ACTION_GIVE_ITEM, pszItem);
}

static void ApplySceneLoad(const char *pszScene)
{
    if (!g_pEngineData) {
        DebugUiSetStatus("no engine to load a scene into");
        return;
    }
    g_pEngineData->LoadScene(pszScene);
    char szStatus[DEBUG_STATUS_SIZE];
    SDL_snprintf(szStatus, sizeof(szStatus), "loading scene %s", pszScene);
    DebugUiSetStatus(szStatus);
}

static void ApplySaveState(const char *pszName)
{
    char szMessage[DEBUG_STATUS_SIZE];
    // The message says how it went either way.
    DebugStateSave(pszName, szMessage, sizeof(szMessage));
    DebugUiSetStatus(szMessage);
}

static void ApplyLoadState(const char *pszName)
{
    char szMessage[DEBUG_STATUS_SIZE];
    char szScene[DEBUG_STATE_SCENE_SIZE];
    if (!DebugStateBeginLoad(pszName, szScene, sizeof(szScene), szMessage, sizeof(szMessage))) {
        DebugUiSetStatus(szMessage);
        return;
    }
    if (!g_pEngineData) {
        DebugUiSetStatus("no engine to load the state into");
        DebugStateCancelLoad();
        return;
    }
    g_pEngineData->LoadScene(szScene);
    DebugUiSetStatus(szMessage);
}

static void ApplyDeleteState(const char *pszName)
{
    char szMessage[DEBUG_STATUS_SIZE];
    DebugStateDelete(pszName, szMessage, sizeof(szMessage));
    DebugUiSetStatus(szMessage);
}

static ZItemTemplate *FindItemTemplate(const char *pszName)
{
    ZHM3GameData *pData = DebugGameData();
    if (!pData || !pszName || !pszName[0])
        return 0;
    int32 lTemplates = pData->GetNumItemTemplates();
    for (int32 i = 0; i < lTemplates; i++) {
        ZGEOM *pGeom = pData->GetItemTemplate(i);
        if (!pGeom)
            continue;
        const char *pszTemplateName = pGeom->Name();
        if (pszTemplateName && SDL_strcasecmp(pszTemplateName, pszName) == 0)
            return static_cast<ZItemTemplate *>(pGeom);
    }
    // The level's item list leaves out the weapons, equipment and ammunition
    // groups; any template the scene loads can be given.
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 0;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        const char *pszTemplateName = pGeom ? pGeom->Name() : 0;
        if (pGeom && IsGeomType<ZItemTemplate>(pGeom) && pszTemplateName && SDL_strcasecmp(pszTemplateName, pszName) == 0)
            return static_cast<ZItemTemplate *>(pGeom);
    }
    return 0;
}

static void ApplyGiveItem(const char *pszItem)
{
    ZHM3GameData *pData = DebugGameData();
    ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
    if (!pHitman) {
        DebugUiSetStatus("no player in this scene");
        return;
    }
    ZItemTemplate *pTemplate = FindItemTemplate(pszItem);
    char szStatus[DEBUG_STATUS_SIZE];
    if (!pTemplate) {
        SDL_snprintf(szStatus, sizeof(szStatus), "no item template named %s in this scene", pszItem);
        DebugUiSetStatus(szStatus);
        return;
    }
    ZItem *pItem = pHitman->AddItemToInventory(pTemplate);
    if (pItem)
        SDL_snprintf(szStatus, sizeof(szStatus), "gave %s", pszItem);
    else
        SDL_snprintf(szStatus, sizeof(szStatus), "the inventory refused %s", pszItem);
    DebugUiSetStatus(szStatus);
}

static void ApplyGiveDefaultWeapons()
{
    ZHM3GameData *pData = DebugGameData();
    if (!pData) {
        DebugUiSetStatus("no game data yet");
        return;
    }
    pData->GiveDefaultWeapons();
    DebugUiSetStatus("gave the default weapons");
}

void DebugUiApplyPending()
{
    if (!s_Ui.bInitialized)
        return;
    uint32 lGameFrame = s_Ui.lGameFrame++;
    PcFixesTestFrame();
    ModelsTestFrame();
    PcTextTestFrame();
    PcAnimationsTestFrame();
    PcLayoutTestFrame();
    PcTuningTestFrame();
    ScenefxTestFrame();
    if (DebugStatePollLoad())
        DebugUiSetStatus("save state loaded");
    if (s_Ui.bTrace) {
        // Hooks for the headless boot runs: OPENBLOOD_DEBUG_SCENE_TEST queues a
        // scene switch (a comma-separated list cycles through one per
        // OPENBLOOD_DEBUG_SCENE_TEST_FRAMES frames) and OPENBLOOD_DEBUG_STATE_TEST
        // saves and reloads a state.
        static char s_szSceneTest[4096];
        static int s_lSceneTestIndex = 0;
        static uint32 s_lSceneTestNext = 60;
        if (s_szSceneTest[0] == 0) {
            const char *pszSceneTest = SDL_getenv("OPENBLOOD_DEBUG_SCENE_TEST");
            if (pszSceneTest)
                SDL_strlcpy(s_szSceneTest, pszSceneTest, sizeof(s_szSceneTest));
        }
        if (s_szSceneTest[0] && lGameFrame >= s_lSceneTestNext) {
            char *pScene = s_szSceneTest;
            for (int i = 0; i < s_lSceneTestIndex && *pScene; i++) {
                pScene = SDL_strchr(pScene, ',');
                if (pScene)
                    pScene++;
            }
            if (!pScene || !*pScene) {
                // Wrap around and keep cycling.
                s_lSceneTestIndex = 0;
                pScene = s_szSceneTest;
            }
            if (pScene && *pScene) {
                char szScene[256];
                uint32 lLength = 0;
                while (pScene[lLength] && pScene[lLength] != ',' && lLength + 1 < sizeof(szScene)) {
                    szScene[lLength] = pScene[lLength];
                    lLength++;
                }
                szScene[lLength] = 0;
                DebugUiQueueLoadScene(szScene);
                s_lSceneTestIndex++;
                uint32 lPeriod = 600;
                const char *pszPeriod = SDL_getenv("OPENBLOOD_DEBUG_SCENE_TEST_FRAMES");
                if (pszPeriod && pszPeriod[0])
                    lPeriod = static_cast<uint32>(SDL_atoi(pszPeriod));
                s_lSceneTestNext = lGameFrame + (lPeriod ? lPeriod : 600);
            }
        }
        const char *pszItemTest = SDL_getenv("OPENBLOOD_DEBUG_ITEM_TEST");
        if (pszItemTest && pszItemTest[0] && lGameFrame >= 300 && (lGameFrame - 300) % 600 == 0) {
            // One template per call, in a cycle, and only when the player does
            // not already carry it. Giving the same four templates every 600
            // frames filled the inventory within minutes, which no real
            // session does, and then tripped the inventory menu's entry limit.
            static int32 s_lItemTestNext = 0;
            ZHM3GameData *pData = DebugGameData();
            ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
            int32 lCount = pData ? pData->GetNumItemTemplates() : 0;
            if (pHitman && lCount > 0) {
                for (int32 lTries = 0; lTries < lCount; lTries++) {
                    int32 i = s_lItemTestNext++ % lCount;
                    ZGEOM *pGeom = pData->GetItemTemplate(i);
                    const char *pszName = pGeom ? pGeom->Name() : 0;
                    if (!pszName || pHitman->IsItemInInventory(const_cast<char *>(pszName), true))
                        continue;
                    DebugUiQueueGiveItem(pszName);
                    break;
                }
            }
        }
        const char *pszWeaponTest = SDL_getenv("OPENBLOOD_DEBUG_WEAPON_TEST");
        if (pszWeaponTest && pszWeaponTest[0] && lGameFrame >= 300 && (lGameFrame - 300) % 900 == 0)
            DebugUiQueueAction(DEBUG_ACTION_GIVE_DEFAULT_WEAPONS, "");
        const char *pszStateTest = SDL_getenv("OPENBLOOD_DEBUG_STATE_TEST");
        if (pszStateTest && SDL_strncmp(pszStateTest, "load:", 5) == 0) {
            if (lGameFrame == 60)
                DebugUiQueueLoadState(pszStateTest + 5);
        } else if (pszStateTest && SDL_strncmp(pszStateTest, "cycle", 5) == 0) {
            // Save and reload the same state over and over.
            uint32 lPhase = lGameFrame >= 60 ? (lGameFrame - 60) % 600 : 0xffffffff;
            if (lPhase == 0)
                DebugUiQueueSaveState("cycle");
            else if (lPhase == 120)
                DebugUiQueueLoadState("cycle");
        } else if (pszStateTest && pszStateTest[0]) {
            if (lGameFrame == 60)
                DebugUiQueueSaveState(pszStateTest);
            else if (lGameFrame == 180)
                DebugUiQueueLoadState(pszStateTest);
        }
    }
    if (s_Ui.lNrActions)
        s_Ui.lActionSerial++;
    for (uint32 i = 0; i != s_Ui.lNrActions; i++) {
        const SDebugAction &Action = s_Ui.aActions[i];
        switch (Action.eType) {
        case DEBUG_ACTION_LOAD_SCENE:
            ApplySceneLoad(Action.szText);
            break;
        case DEBUG_ACTION_SAVE_STATE:
            ApplySaveState(Action.szText);
            break;
        case DEBUG_ACTION_LOAD_STATE:
            ApplyLoadState(Action.szText);
            break;
        case DEBUG_ACTION_DELETE_STATE:
            ApplyDeleteState(Action.szText);
            break;
        case DEBUG_ACTION_GIVE_ITEM:
            ApplyGiveItem(Action.szText);
            break;
        case DEBUG_ACTION_GIVE_DEFAULT_WEAPONS:
            ApplyGiveDefaultWeapons();
            break;
        default:
            break;
        }
    }
    s_Ui.lNrActions = 0;
}

uint32 DebugUiActionSerial()
{
    return s_Ui.lActionSerial;
}
