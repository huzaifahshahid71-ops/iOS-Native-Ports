#ifndef OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGUI_H
#define OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGUI_H

#include "openblood/engine_types.h"
#include <SDL3/SDL.h>

// The debug overlay is a Dear ImGui window drawn over the swapchain at window
// resolution after the game's frame has been composited. OPENBLOOD_DEBUG_UI=0
// turns it off, any other value but "closed" opens it at start, and the Debug
// menu key (F10 by default) or Shift+F1 toggles it. The game keeps running
// behind it, so the scenario panel's actions are queued and applied at the
// start of the next game frame, where scene changes normally happen.
enum EDebugActionType {
    DEBUG_ACTION_NONE = 0,
    DEBUG_ACTION_LOAD_SCENE,         // szText: scene path, for example M00/M00_Main
    DEBUG_ACTION_SAVE_STATE,         // szText: save-state name
    DEBUG_ACTION_LOAD_STATE,         // szText: save-state name
    DEBUG_ACTION_DELETE_STATE,       // szText: save-state name
    DEBUG_ACTION_GIVE_ITEM,          // szText: item template name in the current scene
    DEBUG_ACTION_GIVE_DEFAULT_WEAPONS
};

struct SDebugAction {
    EDebugActionType eType;
    char szText[256];
};

// False when OPENBLOOD_DEBUG_UI=0 turns the overlay off.
bool DebugUiEnabled();
// The launcher's font, for HUD elements drawn over the game (null before the
// overlay starts).
struct ImFont;
ImFont *DebugUiHudFont();
ImFont *DebugUiHudCondensedFont();
ImFont *DebugUiHudHeavyFont();
bool DebugUiInitialize(SDL_GPUDevice *pDevice, SDL_Window *pWindow, SDL_GPUTextureFormat SwapchainFormat);
void DebugUiShutdown();
bool DebugUiIsOpen();
void DebugUiSetOpen(bool bOpen);
void DebugUiToggle();

// The overlay's tabs, in order.
enum EDebugTabSDL {
    DEBUG_TAB_PERFORMANCE = 0,
    DEBUG_TAB_SCENARIOS,
    DEBUG_TAB_STATES,
    DEBUG_TAB_MODS,
    DEBUG_TAB_LOG,
    DEBUG_TAB_COUNT
};

// Opens the overlay with a tab a mod added in front (obm.debug.open), or as it
// was for "".
void DebugUiOpenModTab(const char *pszTitle);

// Forward an SDL event to the overlay. Returns true when the overlay used it.
bool DebugUiProcessEvent(const SDL_Event &Event);
// True while an overlay text field has the keyboard, so the game must not also
// read the keys the player is typing.
bool DebugUiWantsKeyboard();

// Builds the window and renders the ImGui frame. Must be called once per
// rendered frame, before DebugUiRender.
void DebugUiBeginFrame();
// Draws the prepared ImGui frame into the acquired swapchain texture.
void DebugUiRender(SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pSwapchain);

// Applies the actions the panels queued during the previous frame. The main
// loop calls this at the start of a frame.
void DebugUiApplyPending();
// Increases whenever queued actions were applied, so panels can refresh
// listings that the actions changed.
uint32 DebugUiActionSerial();

void DebugUiQueueAction(EDebugActionType eType, const char *pszText);
void DebugUiQueueLoadScene(const char *pszScene);
void DebugUiQueueSaveState(const char *pszName);
void DebugUiQueueLoadState(const char *pszName);
void DebugUiQueueDeleteState(const char *pszName);
void DebugUiQueueGiveItem(const char *pszItem);

// Panels, one per tab.
void DebugPanelPerformance();
void DebugPanelScenario();
void DebugPanelStates();
// The lines the port logged (engine/debug/_sdl/logcapturesdl.h).
void DebugPanelLog();
// The live rating in capitals and whether Suit Only is lost; false outside a
// mission.
bool DebugUiMissionRating(char *pszRating, int lSize, bool *pbSuitLost);
// What is costing the rating (Rating details): up to lMax entries, each a
// name and how many; none means nothing stands between 47 and Silent Assassin.
struct SRatingReasonSDL {
    const char *pszName;
    uint32 lCount;
};
enum {
    RATING_REASON_MAX = 14
};
int32 DebugUiRatingReasons(SRatingReasonSDL *pReasons, int32 lMax);

// Shared status line under the tab bar.
void DebugUiSetStatus(const char *pszStatus);

#endif
