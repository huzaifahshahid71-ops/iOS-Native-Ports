#ifndef OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTLEVELSDL_H
#define OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTLEVELSDL_H

#include "engine/zstdlib/_sdl/scriptlibrarysdl.h"

void ScriptInstallFunctions(void *pTable);
void ScriptResetHostHandles();
const void *ScriptImageBase(const void *pAddress);
// The script patch sets the settings turn on, and their application to a level that
// attaches (scriptpatchsdl.cpp; tables from scriptlibrarysdl.h).
unsigned int ScriptPatchSets();
void ScriptPatchesApply(const char *pszLevel, const ScriptLibraryTables *pTables, char *pData, char *pDataEnd);

#endif
