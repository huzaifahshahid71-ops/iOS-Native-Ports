#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_PRIMDECODESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_PRIMDECODESDL_H

#include "openblood/engine_types.h"

struct SPrimStripsPS2;

enum EPrimDecodeFlags {
    PRIMDECODE_NORMALS = 0x1,
    PRIMDECODE_COLORS = 0x2,
    PRIMDECODE_COLORS16 = 0x4,
    PRIMDECODE_BONES = 0x8,
    PRIMDECODE_RIGID_BONE = 0x10,
    PRIMDECODE_TANGENTS = 0x20,
    PRIMDECODE_KEYS = 0x40,
    PRIMDECODE_VARIANT = 0x80,
    PRIMDECODE_UVS = 0x100,
    PRIMDECODE_HIDDEN = 0x200
};

struct SPrimDecodeVertex {
    float vPosition[3];
    float vNormal[3];
    float vUV[2];
    uint8 aColor[4];
    uint8 aBoneIndex[4];
    uint8 aBoneWeight[4];
    float vTangent[3];
    float vBiNormal[3];
};

struct SPrimDecodeSubMesh {
    uint32 lPrim;
    uint32 lMeshPrim;
    uint16 lType;
    uint8 lDrawDestination;
    uint8 lPackType;
    uint16 lTextureId;
    uint16 lVariantId;
    uint8 lLODControl;
    uint8 lBias;
    uint8 lRigidBoneId;
    uint8 lZOffset;
    uint8 lAlphaCutoff;
    uint8 lNrChunks;
    uint16 lNormalMapId;
    uint16 lSpecularMapId;
    uint32 lDrawMode;
    uint32 lDiffuseColor;
    uint32 lSpecularColor;
    uint32 lTempHeader;
    uint32 lColiBits;
    float fUVScale;
    float fDisableDot3AtDistSq;
    float fDisableSpecularAtDistSq;
    uint32 lFlags;
    uint32 lFirstVertex;
    uint32 lNrVertices;
    uint32 lFirstIndex;
    uint32 lNrIndices;
    uint32 lFirstKeyVertex;
    uint16 lNrKeys;
    uint16 lFrameStart;
    uint16 lFrameEnd;
    uint16 lFrameStep;
};

struct SPrimDecodeSizes {
    uint32 lNrSubMeshes;
    uint32 lNrVertices;
    uint32 lNrIndices;
    uint32 lNrKeyVertices;
};

struct SPrimDecodeMesh {
    SPrimDecodeSubMesh *pSubMeshes;
    SPrimDecodeVertex *pVertices;
    uint16 *pIndices;
    SPrimDecodeVertex *pKeyVertices;
    SPrimDecodeSizes Capacity;
    SPrimDecodeSizes Used;
};

bool PrimDecodeQuery(uint32 lPrim, SPrimDecodeSizes *pSizes);
bool PrimDecode(uint32 lPrim, SPrimDecodeMesh *pMesh);
bool PrimDecodeQueryStrips(const SPrimStripsPS2 *pStrips, SPrimDecodeSizes *pSizes);
bool PrimDecodeStrips(const SPrimStripsPS2 *pStrips, uint32 lPrim, SPrimDecodeMesh *pMesh);
// Decodes pStrips into buffers allocated to pSizes (PrimDecodeQueryStrips's);
// the key vertices are freed once decoded. False, with nothing left
// allocated, when an allocation or the decode fails. PrimDecodeFreeMesh frees
// the rest.
bool PrimDecodeStripsAlloc(const SPrimStripsPS2 *pStrips, const SPrimDecodeSizes *pSizes, SPrimDecodeMesh *pMesh);
// Frees a mesh's buffers (any may be 0) and zeroes it.
void PrimDecodeFreeMesh(SPrimDecodeMesh *pMesh);

#endif
