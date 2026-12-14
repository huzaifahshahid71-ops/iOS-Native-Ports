#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING__PS2_ZPRIMCONTROLPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING__PS2_ZPRIMCONTROLPS2_H

#include "openblood/engine_types.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"

struct SPrimHeaderStrip {
    float Plane0[4];
    float Plane1[4];
    V3 vMax;
    V3 vMin;
};

struct SPrimHeaderStripBones : SPrimHeaderStrip {
    uint16 NumBonesUsedLOD[8];
    uint32 lBoneConstraintsHeader;
};

struct SPrimHeaderStripMirror : SPrimHeaderStrip {
    V3 vMax; // 0x38
    float Plane0[4]; // 0x44
    float Plane1[4]; // 0x54
    V3 vMin; // 0x64
    uint32 m_lFOGColor; // 0x70
    float m_fFOGNear; // 0x74
    float m_fFOGFar; // 0x78
    bool m_bOnlyCurrentRoom; // 0x7c
};

struct SPrimHeaderStripWobble : SPrimHeaderStrip {
    float m_fWobbleUSpeed; // 0x38
    float m_fWobbleVSpeed; // 0x3c
    float m_fWobblePositionAmplitude; // 0x40
    float m_fWobbleNormalAmplitude; // 0x44
    float m_fWobblePeriod; // 0x48
};

struct SPrimHeaderStripDestinationAngleBlend : SPrimHeaderStrip {
    float m_fAngle1; // 0x38
    float m_fOpacity1; // 0x3c
    float m_fAngle2; // 0x40
    float m_fOpacity2; // 0x44
    float m_fNear1; // 0x48
    float m_fNear2; // 0x4c
    float m_fFar1; // 0x50
    float m_fFar2; // 0x54
};

struct SPrimHeaderStripWaterPatch : SPrimHeaderStrip {
    int32 m_iXSegs; // 0x38
    int32 m_iZSegs; // 0x3c
    float m_fXSize; // 0x40
    float m_fZSize; // 0x44
    V3 m_vPos; // 0x48
    uint32 m_lFlags; // 0x54
};

struct SWaterPatchSineWaveDesc {
    V2 m_fWaveDir; // 0x0
    float m_fWaveSpeed; // 0x8
    float m_fWaveLength; // 0xc
    float m_fWaveAmplitude; // 0x10
};

struct SPrimWaterPatch : SPrimHeaderStripWaterPatch {
    SWaterPatchSineWaveDesc m_pWavesDesc[4]; // 0x58
    uint32 m_lGroupID; // 0xa8
    float m_fFresnelMin; // 0xac
    float m_fFresnelMax; // 0xb0
    float m_fReflectScale; // 0xb4
    float m_fRefractScale; // 0xb8
    uint8 m_pColor0[4]; // 0xbc
    uint8 m_pColor1[4]; // 0xc0
};

struct SPrimShadowMesh : SPrimStrips {
    uint32 lNumTriangles; // 0x38
    bool bIsLerp; // 0x3c
    V3 vCen; // 0x40
    V3 vSize; // 0x4c
    int iSizeOfVifStream; // 0x58
    uint32 uVifStreamPrim; // 0x5c
};

typedef char check_sprimheaderstrip_size[(sizeof(SPrimHeaderStrip) == 0x38) ? 1 : -1];
typedef char check_sprimheaderstripmirror_size[(sizeof(SPrimHeaderStripMirror) == 0x80) ? 1 : -1];
typedef char check_sprimheaderstripbones_size[(sizeof(SPrimHeaderStripBones) == 0x4c) ? 1 : -1];
typedef char check_sprimheaderstripwaterpatch_size[(sizeof(SPrimHeaderStripWaterPatch) == 0x58) ? 1 : -1];
typedef char check_sprimwaterpatch_size[(sizeof(SPrimWaterPatch) == 0xc4) ? 1 : -1];
typedef char check_sprimshadowmesh_size[(sizeof(SPrimShadowMesh) == 0x60) ? 1 : -1];

// ZPrimChunk belongs to engine/drawing/old/_ps2/zolddrawps2.h, whose copy is
// kept in a disabled reconstruction block; the chunk layout is verified here.
struct ZPrimChunk {
    uint8 m_lDMAVertexSize; // 0x0
    uint8 m_lDMAUVSize; // 0x1
    uint8 m_lNrStrips; // 0x2
    uint8 m_lNrElems; // 0x3
    uint32 m_lLengths; // 0x4
    float m_fVertexScale; // 0x8
    V4 m_vSphere; // 0xc
};

typedef char check_zprimchunk_size[(sizeof(ZPrimChunk) == 0x1c) ? 1 : -1];

// A bone chunk carries its VU1 weight block after the common fields.
struct ZPrimChunkBones : ZPrimChunk {
    uint32 m_lWeights; // 0x1c
    uint32 m_lWeightsSize; // 0x20
};

typedef char check_zprimchunkbones_size[(sizeof(ZPrimChunkBones) == 0x24) ? 1 : -1];

struct SPrimVariantArray {
    uint32 m_lNumPrimsInVariant;
    uint32 m_lPrimVariants;
};

struct SPrimKeyHeader {
    uint16 lNrKeys; // 0x0
    uint16 lFrameStart; // 0x2
    uint16 lFrameEnd; // 0x4
    uint16 lFrameStep; // 0x6
};

// The key table follows the header; the stride is 0xc in the original data.
struct SPrimKey {
    uint32 lVertices; // 0x0
    uint32 lUVCds; // 0x4
    uint32 lColors; // 0x8
};

typedef char check_sprimkey_size[(sizeof(SPrimKey) == 0xc) ? 1 : -1];

struct SPrimBoneStripsPS2 : SPrimStripsPS2 {
    uint16 lTotalNumBones; // 0x48
    uint16 lNrCopyBones; // 0x4a
    uint8 lNumVariants; // 0x4c
    uint8 lStateModel; // 0x4d
    uint8 lPad[2]; // 0x4e
    uint32 lLocalBonesQuats; // 0x50
    uint32 lLocalBones; // 0x54
    uint32 lGlobalBones; // 0x58
    uint32 lParentBones; // 0x5c
    uint32 lInvertGlobalBones; // 0x60
    uint32 lConvBones; // 0x64
    uint32 lVU1Weights; // 0x68
    uint32 lCopyBones; // 0x6c
    uint32 lBoneDefinitions; // 0x70
    uint32 lBoneIdToIndexLookup; // 0x74
    uint32 lVariantArray; // 0x78
    uint32 lBoneIdToIndexLookup2; // 0x7c
    uint32 lBoneIndexToIdLookup2; // 0x80
    uint32 lBoneIdToPosLookup; // 0x84
    uint32 lBonePoseHeader; // 0x88
    uint32 lParentLookup; // 0x8c
};

typedef char check_sprimbonestripsps2_size[(sizeof(void *) != 4 || (sizeof(SPrimBoneStripsPS2) == 0x90)) ? 1 : -1];

struct SPrimSplinesPS2 : SPrimStripsPS2 {
    uint32 lSplineVertices; // 0x48
    uint32 lSplineIndices; // 0x4c
};

struct SPrimLightOmniPS2 : SPrimLightOmni {
    float fLightConst1;
    float vTransferColor[4];
};

struct SPrimLightSpotPS2 : SPrimLightSpot {
    uint32 lTransferColorAndFallOff;
    float fScale;
    float fLightConst1;
    float fLightConst2;
};

struct SPrimLightSpotSquarePS2 : SPrimLightSpotSquare {
    float fScale;
    float fLightConst1;
    V3 vColor;
};

struct SPrimLightEnvironmentPS2 : SPrimLightEnvironment {
    float vAmbientColor[3];
    float vDirectionColor[3];
};

typedef char check_sprimlightomnips2_size[(sizeof(void *) != 4 || (sizeof(SPrimLightOmniPS2) == 0x40)) ? 1 : -1];
typedef char check_sprimlightspotps2_size[(sizeof(void *) != 4 || (sizeof(SPrimLightSpotPS2) == 0x50)) ? 1 : -1];
typedef char check_sprimlightspotsquareps2_size[(sizeof(void *) != 4 || (sizeof(SPrimLightSpotSquarePS2) == 0x58)) ? 1 : -1];
typedef char check_sprimlightenvironmentps2_size[(sizeof(void *) != 4 || (sizeof(SPrimLightEnvironmentPS2) == 0x40)) ? 1 : -1];

class ZPrimControlPS2 : public ZPrimControlBase {
public:
    ZPrimControlPS2(bool bPackEnabled);
    virtual bool ShouldUseBoundForLightCheck(uint32 lPrim) const;
    virtual void GetPrimInfoString(char *pInfo, uint32 lInfoMaxSize, uint32 lPrim) const;
    virtual bool HasKeys(uint32 lPrim);
    virtual bool IsRigidBones(uint32 lPrim) const;
    virtual uint32 GetPrimSize(const SPrims *pPrim) const;
    virtual uint32 CopySinglePrim(uint32 lPrim, uint32 lFlags);
    virtual uint32 GetNumEntries(uint32 lPrim, uint32 lFlag);
    virtual void SetPrimExtraData(uint32 lPrim, uint32 lFlag, const void *pData, uint32 lCount);
    virtual void SetSubPrimOnTop(uint32 lPrim, uint32 lSubPrim);
    virtual bool IsVariantAvailable(uint32 lPrim, uint32 lVariantId) const;
    virtual uint32 GetNumVariants(uint32 lPrim) const;
    virtual uint32 GetNrBones(uint32 lPrim);
    virtual const float *GetLocalPrimBones(uint32 lPrim);
    virtual const float *GetLocalPrimBonesQuats(uint32 lPrim);
    virtual const float *GetGlobalPrimBones(uint32 lPrim);
    virtual const float *GetInvertGlobalPrimBones(uint32 lPrim) const;
    virtual const float *GetConvBones(uint32 lPrim) const;
    virtual const SBoneDefinition *GetBoneDefinitions(uint32 lPrim);
    virtual const ZBoneConstraintsHeader *GetBoneConstraints(uint32 lPrim);
    virtual const uint8 *GetBoneIdToIndexLookup(uint32 lPrim);
    virtual uint32 GetVerticesXYZ(uint32 lPrim, float *pVertices, uint32 lNrVertices);
    virtual void GetVerticesColor(uint32 lPrim, uint32 *pColors, uint32 lNrVertices) const;
    virtual uint32 GetPrimVertices(uint32 lPrim, float *pVertices, uint32 lNrVertices);
    virtual bool GetPrimVertAnim(uint32 lPrim, uint32 *pFrameStart, uint32 *pFrameStep, uint32 *pNrKeys);
    virtual void SetPrimFrameNr(const ZBaseGeom *pBaseGeom, float fFrameNr);
    virtual bool GetPrimTextureAnimData(uint32 lPrim, uint32 *pFrameCount) const;
    virtual void SetPrimTextureFrameNr(const ZBaseGeom *pBaseGeom, float fFrameNr);
    virtual void CopyPrimDrawMode(uint32 lDestPrim, uint32 lSourcePrim);
    virtual void SetActiveNrTriangles(uint32 lPrim, uint32 lNrTriangles);
    virtual uint32 GetActiveNrTriangles(uint32 lPrim);
    virtual const endian_float *GetPrimSplineVertices(uint32 lPrim);
    virtual const endian_uint32 *GetPrimSplineIndices(uint32 lPrim);
    virtual uint32 GetSizeOfLightOmni() const;
    virtual uint32 GetSizeOfLightSpot() const;
    virtual uint32 GetSizeOfLightSpotSquare() const;
    virtual uint32 GetSizeOfLightEnvironment();
    virtual void ModifyOmniLight(SPrimLightOmni *pDst, const SPrimLightOmni *pSrc);
    virtual void ModifySpotLight(SPrimLightSpot *pDst, const SPrimLightSpot *pSrc);
    virtual void ModifySpotLightSquare(SPrimLightSpotSquare *pDst, const SPrimLightSpotSquare *pSrc);
    virtual void ModifyEnvironmentLight(SPrimLightEnvironment *pDst, const SPrimLightEnvironment *pSrc);
    virtual ~ZPrimControlPS2();
    virtual void ModifyAmbientColor(const uint32 lPrim, const uint32 lAmbientColor);
    virtual uint32 UnpackVertices(float *pUnpackedVertices, const SPrimStripsPS2 *pStrips) const;
    virtual uint32 UnpackKeyVertices(float *pUnpackedVertices, const SPrimStripsPS2 *pStrips) const;
};

#endif
