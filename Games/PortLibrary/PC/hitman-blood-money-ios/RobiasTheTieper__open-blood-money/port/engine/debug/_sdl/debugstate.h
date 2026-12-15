#ifndef OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGSTATE_H
#define OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGSTATE_H

#include "openblood/engine_types.h"

// Debug save states are the engine's own save games plus a small text record
// that names the scene and the frame they were taken in. They live next to the
// memory-card files under mc0/savestates/, so a state can be handed to a future
// run of the port and loaded straight back into the game.
enum {
    DEBUG_STATE_NAME_SIZE = 64,
    DEBUG_STATE_LABEL_SIZE = 128,
    DEBUG_STATE_SCENE_SIZE = 256,
    DEBUG_STATE_MAX = 64
};

struct SDebugSaveState {
    char szName[DEBUG_STATE_NAME_SIZE];
    char szLabel[DEBUG_STATE_LABEL_SIZE];
    char szScene[DEBUG_STATE_SCENE_SIZE];
    uint32 lFrame;
    uint64 lTime;
    uint32 lControlSize;
    uint32 lDataSize;
};

void DebugStateInitialize();
void DebugStateShutdown();

bool DebugStateSave(const char *pszName, char *pszMessage, uint32 lMessageSize);
bool DebugStateBeginLoad(const char *pszName, char *pszScene, uint32 lSceneSize, char *pszMessage, uint32 lMessageSize);
void DebugStateCancelLoad();
// Destroys the load-info instance once the scene reload that consumes the saved
// streams has finished, so later scene loads start clean. Returns true on the
// frame the reloaded scene reports itself loaded.
bool DebugStatePollLoad();
bool DebugStateDelete(const char *pszName, char *pszMessage, uint32 lMessageSize);
uint32 DebugStateEnumerate(SDebugSaveState *pStates, uint32 lMax);

#endif
