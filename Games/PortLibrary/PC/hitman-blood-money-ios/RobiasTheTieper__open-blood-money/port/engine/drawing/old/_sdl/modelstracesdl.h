#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_MODELSTRACESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_MODELSTRACESDL_H

// OPENBLOOD_MODELS_LOG=N logs, every N frames, the triangles each skinned
// character drew in the view that drew the most of them, with its distance
// from the camera and its LOD level (modelstracesdl.cpp).

#include "openblood/engine_types.h"

struct ZGeomDrawEntry;
struct ZGeomViewEntry;

void ModelsTraceDraw(const ZGeomDrawEntry *pGeom, const ZGeomViewEntry *pView, const void *pCamera, const float *pCameraPosition, uint32 lTriangles);

#endif
