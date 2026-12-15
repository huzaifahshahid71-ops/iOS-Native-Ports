#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_DRAWTRACESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_DRAWTRACESDL_H

#include "openblood/engine_types.h"

bool DrawTraceEnabled();
void DrawTraceReason(const char *pszReason);
void DrawTraceEntry(uint32 lMaterial, const char *pszGeom, bool bDrawn);
void DrawTraceFrame(uint32 lFrame);

#endif
