#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_SHADOWDECODESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_SHADOWDECODESDL_H

#include "openblood/engine_types.h"

struct SPrimShadowMesh;

enum {
    SHADOWDECODE_PRIM_TYPE = 10,
    SHADOWDECODE_MAX_VERTICES = 65536
};

struct SShadowDecodeVertex {
    float vPosition[3];
    float vProjection[3];
    uint8 lIntensity;
    uint8 Pad[3];
};

struct SShadowDecodeSizes {
    uint32 lNrVertices;
    uint32 lNrIndices;
};

struct SShadowDecodeMesh {
    SShadowDecodeVertex *pVertices;
    uint16 *pIndices;
    SShadowDecodeSizes Capacity;
    SShadowDecodeSizes Used;
};

const SPrimShadowMesh *ShadowDecodeRecord(uint32 lPrim);
bool ShadowDecodeQuery(const SPrimShadowMesh *pShadow, SShadowDecodeSizes *pSizes);
bool ShadowDecode(const SPrimShadowMesh *pShadow, SShadowDecodeMesh *pMesh);

#endif
