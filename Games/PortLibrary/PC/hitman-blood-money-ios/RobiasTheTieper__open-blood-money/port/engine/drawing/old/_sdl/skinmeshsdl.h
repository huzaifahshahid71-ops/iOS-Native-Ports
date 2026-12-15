#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_SKINMESHSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_SKINMESHSDL_H

#include "engine/drawing/old/_sdl/primdecodesdl.h"

struct SPrimStripsPS2;

struct SSkinMeshSDL {
    const SPrimStripsPS2 *pPrim;
    uint8 lState;
    SPrimDecodeSubMesh SubMesh;
    SPrimDecodeVertex *pVertices;
    uint16 *pIndices;
};

const SSkinMeshSDL *SkinMeshForDraw(const SPrimStripsPS2 *pPrim);
void SkinMeshCacheClear();

#endif
