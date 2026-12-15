#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_LITMESHSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_LITMESHSDL_H

#include "engine/drawing/old/_sdl/drawlistsdl.h"

struct SPrims;
struct ZPrimInstDrawEntry;
struct ZGeomDrawEntry;
struct SLightSetSDL;

bool LitMeshPrim(const SPrims *pPrim, const ZGeomDrawEntry *pGeomDraw);
bool LitMeshLightEnabled(const SPrims *pPrim);
uint32 LitMeshStaticLight(const SPrims *pPrim, const ZGeomDrawEntry *pGeomDraw);
void LitMeshUpdate(const ZPrimInstDrawEntry *pInstance, const SPrims *pPrim, const ZGeomDrawEntry *pGeomDraw, const SLightSetSDL *pSet);
SDL_GPUBuffer *LitMeshVertexBuffer(SDrawListSDL *pList, const ZPrimInstDrawEntry *pInstance, const SPrims *pPrim);
void LitMeshChanged(const SPrims *pPrim);
void LitMeshForgetInstance(const ZPrimInstDrawEntry *pInstance);
void LitMeshCacheClear(SDL_GPUDevice *pDevice);

#endif
