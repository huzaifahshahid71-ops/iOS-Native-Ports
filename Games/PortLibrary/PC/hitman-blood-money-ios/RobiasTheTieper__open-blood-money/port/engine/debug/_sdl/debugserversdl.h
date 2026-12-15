#ifndef OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGSERVERSDL_H
#define OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGSERVERSDL_H

#include "openblood/engine_types.h"
#include <stddef.h>

enum {
    DEBUG_SERVER_DEFAULT_PORT = 7878
};

bool DebugServerStart();
void DebugServerStop();
bool DebugServerHoldFrame();
void DebugServerLauncherFrame();
bool DebugServerRunning();
uint32 DebugServerFrame();
bool DebugServerPaused();
void DebugServerSetPaused(bool bPaused);
uint32 DebugServerStep(uint32 lFrames);
bool DebugServerSaveScreenshot(const char *pszPath, char *pszWritten, size_t lWrittenSize);
bool DebugFreezeAi();
void DebugSetFreezeAi(bool bFreeze);

struct SModJson;
SModJson *DebugServerStatusJson(bool bGame);
SModJson *DebugServerLogJson(int64 lSince, int64 lTail, int64 lLimit, const char *pszContains);
SModJson *DebugServerStatsJson(int64 lFrameCount);
SModJson *DebugServerStatesJson();
SModJson *DebugServerTracesJson();

#endif
