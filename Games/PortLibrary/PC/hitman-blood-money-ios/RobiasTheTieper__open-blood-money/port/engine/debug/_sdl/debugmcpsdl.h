#ifndef OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGMCPSDL_H
#define OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGMCPSDL_H

#include "openblood/engine_types.h"
#include <stddef.h>

struct SModJson;

SModJson *DebugMcpInitializeResult(const SModJson *pParams);
SModJson *DebugMcpToolsResult();
const char *DebugMcpBuildCall(const SModJson *pParams, char *pszPath, size_t lPathSize, char *pszQuery, size_t lQuerySize, char **ppBody);
SModJson *DebugMcpCallResult(int32 lStatus, const char *pszContentType, const char *pData, size_t lSize);

#endif
