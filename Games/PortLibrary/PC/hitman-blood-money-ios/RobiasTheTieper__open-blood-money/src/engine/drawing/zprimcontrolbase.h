#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_ZPRIMCONTROLBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_ZPRIMCONTROLBASE_H

#include "openblood/engine_types.h"
class ZBaseGeom;
class ZTextureBase;

typedef unsigned short endian_uint16;

enum LIGHTTYPE {
    LIGHTTYPE_OMNI = 0,
    LIGHTTYPE_SPOT = 1,
    LIGHTTYPE_SPOTSQUARE = 2,
    LIGHTTYPE_ENVIRONMENT = 3,
    LIGHTTYPE_ENVIRONMENT_DIRECTIONAL = 4
};

enum EPrimType {
    PRIMTYPE_STRIPS = 0,
    PRIMTYPE_BONE_STRIPS = 1,
    PRIMTYPE_SPRITES_ARRAY = 2,
    PRIMTYPE_WIRE_STRIPS = 3,
    PRIMTYPE_SPLINES = 4,
    PRIMTYPE_BONE_VARIANT = 5,
    PRIMTYPE_STRIPS_DOT3 = 6,
    PRIMTYPE_OBJECT_HEADER = 7,
    PRIMTYPE_OBJECT = 8,
    PRIMTYPE_SCATTER = 9,
    PRIMTYPE_SHADOW_MESH = 10,
    PRIMTYPE_WATER_PATCH = 11,
    PRIMTYPE_LIGHT = 12
};

enum EPrimDrawMode {
    PRIMDRAWMODE_TRANSPARENT = 0x1,
    PRIMDRAWMODE_ADDITIVE = 0x2,
    PRIMDRAWMODE_UNLIT_ADDITIVE = 0x8,
    PRIMDRAWMODE_DEST_ALPHA_BLEND = 0x20,
    PRIMDRAWMODE_ANGLE_BLEND = 0x40,
    PRIMDRAWMODE_LIT = 0x80,
    PRIMDRAWMODE_NO_ZWRITE = 0x100,
    PRIMDRAWMODE_ALPHA_BLEND = 0x200,
    PRIMDRAWMODE_RECEIVE_SHADOWS = 0x800,
    PRIMDRAWMODE_SHARED_VERTICES = 0x1000,
    PRIMDRAWMODE_SUBTRACTIVE = 0x2000,
    PRIMDRAWMODE_CLAMP_U = 0x4000,
    PRIMDRAWMODE_CLAMP_V = 0x8000,
    PRIMDRAWMODE_MIRROR_MASK = 0x10000,
    PRIMDRAWMODE_NO_ZTEST = 0x20000,
    PRIMDRAWMODE_FORCE_NO_ZWRITE = 0x40000,
    PRIMDRAWMODE_NO_FOG = 0x100000,
    PRIMDRAWMODE_WOBBLE = 0x200000,
    PRIMDRAWMODE_HIDDEN = 0x800000,
    PRIMDRAWMODE_MULTIPLY = 0x1000000,
    PRIMDRAWMODE_NO_CHARS_IN_MIRROR = 0x2000000,
    PRIMDRAWMODE_ONE_SIDED = 0x4000000,
    PRIMDRAWMODE_SKIP_VIEW = 0x40000000,
    PRIMDRAWMODE_SKIP_MIRROR_VIEW = 0x80000000
};

enum DRAW_DESTINATION {
    DD_RGB = 1,
    DD_BLOOM = 2,
    DD_ZBLUR = 4,
    DD_MIRROR = 8,
    DD_FIRSTPERSON = 16,
    PRIMDEST_CUSTOM = 0x80
};

enum MATERIAL_SORT_VALUE {
    MSV_BACKGROUND_OPAQUE = 0,
    MSV_BACKDROP_OPAQUE = 1,
    MSV_BACKDROP_TRANS = 2,
    MSV_BACKGROUND_SEMIOPAQUE = 3,
    MSV_CHARACTER_OPAQUE = 4,
    MSV_CHARACTER_TRANS = 5,
    MSV_BACKGROUND_TRANS = 6,
    MSV_SPRITE = 7,
    MSV_SIZE = 8
};

enum USER_SORT_VALUE {
    USV_OPAQUE = 0,
    USV_TRANS_ON_OPAQUE = 1,
    USV_ADD_ON_OPAQUE = 3,
    USV_SEMI_OPAQUE = 6,
    USV_ADD_BEFORE_TRANS = 9,
    USV_TRANS = 12,
    USV_ADD = 15
};

enum EPrimLightControl {
    PRIMLIGHT_IGNORE_SHADOW_MULT = 0x8
};

struct SPrimHeader {
    uint8 lDrawDestination;
    uint8 lPackType;
    endian_uint16 lType;
};

enum EPrimPackType {
    PRIMPACK_SKY_BACKGROUND = 4,
    PRIMPACK_RIGID_BONE = 8
};

struct SPrims : SPrimHeader {
    endian_uint16 lTextureId;
    uint16 lDrawEntryId;
    endian_uint32 lNextPrim;
};

struct SPrimDrawSetup : SPrims {
    uint8 lLODControl;
    uint8 lBias;
    endian_uint16 lVariantId;
    endian_uint32 lDrawMode;
    endian_uint32 lDiffuseColor;
    endian_uint32 lTempHeader;
};

struct SPrimObjectHeader : SPrims {
    endian_uint32 lPropertyFlags; // 0x0c
    endian_uint32 lPropertyData; // 0x10
    endian_uint32 lNumObjects; // 0x14
    endian_uint32 lObjectTable; // 0x18
    endian_uint32 lColiId; // 0x1c
    V3 vMin; // 0x20
    V3 vMax; // 0x2c
    endian_uint32 lPlanes; // 0x38
};

struct SPrimObject : SPrims {
    uint8 lSubType; // 0x0c
    uint8 lProperties; // 0x0d
    uint8 lLODMask; // 0x0e
    uint8 lVariantId; // 0x0f
    uint8 lNumInstances; // 0x10
    uint8 lPad[1]; // 0x11
    endian_uint16 lMaterialId; // 0x12
    endian_uint32 lColiBits; // 0x14
    endian_uint32 lWireColor; // 0x18
    endian_uint32 lDrawMode; // 0x1c
    endian_uint32 lTransformations; // 0x20
    endian_uint32 lExtraData; // 0x24
};

struct SPrimSpritesArray : SPrims {
    endian_uint32 lSpriteType; // 0x0c
    endian_uint32 lDrawMode; // 0x10
};

enum PROPERTY_FLAGS {
    HAS_BONES = 1,
    HAS_FRAMES = 2,
    IS_RIGID_OBJECT = 4,
    IS_WEIGHTED_OBJECT = 8,
    HAS_REFLECTION2D = 16,
    HAS_REFRACTION2D = 32,
    IS_TWOSIDED = 64,
    HAS_PARALLAX = 128,
    USE_BOUNDS = 256
};

enum PROPERTY_INDEX {
    PROPERTY_NONE = 0,
    PROPERTY_BONES = 1,
    PROPERTY_REFLECTION2D = 2,
    MAX_PROPERTY_INDEX = 3
};

struct SPropertyBones {
    endian_uint32 lNumBones; // 0x00
    endian_uint32 lBoneDefinitions; // 0x04
    endian_uint32 lGlobalBones; // 0x08
    endian_uint32 lLocalBones; // 0x0c
    endian_uint32 lConvBones; // 0x10
    endian_uint32 lBoneIdToIndexLookup; // 0x14
    endian_uint32 lLocalBonesQuats; // 0x18
    endian_uint32 lBoneConstraintsHeader; // 0x1c
    endian_uint32 lBoneIdToIndexLookup2; // 0x20
    endian_uint32 lBoneIndexToIdLookup2; // 0x24
    endian_uint32 lBoneIdToPosLookup; // 0x28
    endian_uint32 lBonePoseHeader; // 0x2c
    endian_uint32 stateModel; // 0x30
    endian_uint32 lParentLookup; // 0x34
    endian_uint16 lNumBonesUsedLOD[8]; // 0x38
    endian_uint32 lInvertGlobalBones; // 0x48
    endian_uint32 lParentBones; // 0x4c
};

struct SPrimLight : SPrims {
    uint8 lLightType;
    uint8 lPad[1];
    endian_uint16 lLightControl;
    endian_uint32 lDiffuseColor;
    endian_float fMultiplier;
    endian_uint32 lProjectorMap;
    endian_uint32 lStaticShadowColor;
};

struct SPrimLightEnvironment : SPrimLight {
    endian_uint32 lDiffuseColorBack;
    bool bIsDirectional;
};

struct SPrimLightOmni : SPrimLight {
    endian_float fNearRange;
    endian_float fFarRange;
    endian_float fInverseFarMinusNear;
};

struct SPrimLightSpot : SPrimLightOmni {
    endian_float fFallOff;
    endian_float fHotSpot;
    endian_float fCosFallOff;
    endian_float fCosHotSpot;
    endian_float fLConst1;
};

struct SPrimLightSpotSquare : SPrimLightSpot {
    endian_float fAspect;
};

struct SSpriteArrayElement {
    endian_float p[3];
    endian_float fScale;
    endian_float fAngle;
    uint32 lColor;
};

struct SSpriteArrayElementUV {
    endian_float p[3];
    endian_float u[2];
    endian_float v[2];
    endian_float fScale[2];
    uint32 lColor;

    void ResetTextureCoordinates();
};

struct SSpriteArrayElementRaw {
    endian_float p[3];
    endian_float uv[8];
    V3 vertex[4];
    endian_float fScale[2];
    uint32 lColor[4];

    void ResetVerticies();
    void ResetTextureCoordinates();
    void VerticesAlignLeftBottom();
};

struct SSpriteArrayElementParticle;

struct SDrawArray {};

struct SSpriteArray : SDrawArray {
    endian_uint32 lNumSprites;
    uint32 lDrawMask;
    union {
        SSpriteArrayElement *pSprites;
        SSpriteArrayElementUV *pSpritesUV;
        SSpriteArrayElementRaw *pSpritesRaw;
        SSpriteArrayElementParticle *pSpritesParticle;
    };
};

#if !defined(OPENBLOOD_TARGET_PS2)
struct SSpriteArrayFileRecord {
    endian_uint32 lNumSprites;
    uint32 lDrawMask;
    uint32 lFirstSprite;
};
#endif

class ZRenderMaterialBuffer;
class ZPrimControlBase;
struct SBoneDefinition;
struct ZBoneConstraintsHeader;
struct ZBoneConstraint;

struct ZBoneConstraintsHeader {
    uint32 m_lNrConstraints;                       // 0x0

    const ZBoneConstraint *First() const { return (const ZBoneConstraint *)(this + 1); }
    uint32 Size() const { return m_lNrConstraints; }
};

enum SPRITETYPE {
    SPRITETYPE_ARRAY = 1,
    SPRITETYPE_ARRAY_BOX = 3,
    SPRITETYPE_ARRAY_BOX_SCALE = 4,
    SPRITETYPE_ARRAY_UV = 5,
    SPRITETYPE_ARRAY_RAW = 6,
    SPRITETYPE_ARRAY_PARTICLE = 7
};

enum EPrimExtraData {
    PRIMDATA_VERTICES = 1,
    PRIMDATA_COLORS = 2,
    PRIMDATA_NORMALS = 4,
    PRIMDATA_UVS = 8,
    PRIMDATA_STRIPS = 16
};

struct SPrimVariant {
    uint32 m_lPrim;
    uint32 m_lVariantId;
    uint32 m_lTextureId;
};

struct SPrimBufferHeader {
    uint32 lHandleTableOffset; // 0x0
    uint32 lNumHandles; // 0x4
    uint32 lUsedSize; // 0x8
};

struct SHandleTableEntry {
    endian_uint32 lOffset;
    endian_uint32 lSize;
    endian_uint32 lRefCount;
    endian_uint32 lPad[1];
};

#include "engine/drawing/renderbase.h"

extern SHandleTableEntry *g_pPrimHandleTable;
extern uint32 g_lPrimHandleToPointerCount;
extern uint32 g_lPrimHandleToPointerFreeFront;
extern uint32 g_lPrimHandleToPointerFreeBack;
extern uint32 g_lPrimToFreeCount;
extern uint32 g_lPrimToFreeList[256];
extern SPrims *g_apPrimHandleToPointerTable[0xa000];

static inline const SPrims *ResolvePrim(uint32 lPrim) {
    if (static_cast<int32>(lPrim) < 0)
        return reinterpret_cast<const SPrims *>(lPrim & 0x7fffffff);
    return g_apPrimHandleToPointerTable[lPrim];
}

class ZPrimControlBase {
public:
    static ZPrimControlBase &Instance();
    ZPrimControlBase(bool bPackEnabled);
    virtual bool ShouldUseBoundForLightCheck(uint32 lPrim) const;
    virtual uint8 GetPrimPackType(const uint32 lPrim) const;
    virtual const void *GetPrimData(const uint32 lId) const;
    virtual uint32 GetPrimOffset(const void *pPrim) const;
    virtual bool CheckInPrimBuffer(const void *pPointer) const;
    virtual bool IsPrimUnique(uint32 lPrim) const;
    virtual bool CheckPointInsidePrim(uint32 lPrim, const float *p0, float fThreshold);
    virtual bool CheckBoxInsidePrim(uint32 lPrim, const float *m0, const float *p0, const float *s0);
    virtual uint32 AddPrimDataUnique(const void *pData, const uint32 lDataSize, bool bSaveLoadThisPrim);
    virtual void FreePrimData(uint32 lPrimHandle);
    virtual void GetPrimInfoString(char *pInfo, uint32 lInfoMaxSize, uint32 lPrim) const;
    virtual uint32 CountSubPrims(uint32 lPrim) const;
    virtual uint32 GetPrimType(uint32 lPrim);
    virtual bool HasKeys(uint32 lPrim) = 0;
    virtual bool IsRigidBones(uint32 lPrim) const;
    virtual uint32 GetPrimSize(const SPrims *pPrim) const;
    virtual uint32 GetSubPrim(uint32 lPrim, uint32 lSubPrimNumber);
    virtual uint32 GetSubPrims(uint32 lPrim, uint32 *SubPrims, uint32 iMaxPrims);
    virtual uint32 CopySinglePrim(uint32 lPrim, uint32 lFlags) = 0;
    virtual uint32 GetNumEntries(uint32 lPrim, uint32 lFlag) = 0;
    virtual uint32 CopyPrim(uint32 lPrim, uint32 lFlags);
    virtual void SetPrimExtraData(uint32 lPrim, uint32 lFlag, const void *pData, uint32 lCount);
    virtual void SetSubPrimOnTop(uint32 lPrim, uint32 lSubPrim) = 0;
    virtual bool ExtraDataSupport();
    virtual bool IsVariantAvailable(uint32 lPrim, uint32 lVariantId) const;
    virtual uint32 GetNumVariants(uint32 lPrim) const;
    virtual uint32 CreateUserLight(uint32 lType);
    virtual bool GetOmniLightData(const uint32 lPrimId, SPrimLightOmni *pDst) const;
    virtual bool GetSpotLightData(const uint32 lPrimId, SPrimLightSpot *pDst) const;
    virtual bool GetSpotLightSquareData(const uint32 lPrimId, SPrimLightSpotSquare *pDst) const;
    virtual bool GetEnvironmentLightData(const uint32 lPrimId, SPrimLightEnvironment *pDst) const;
    virtual void ModifyOmniLight(uint32 lPrim, const SPrimLightOmni *pSrc);
    virtual void ModifySpotLight(uint32 lPrim, const SPrimLightSpot *pSrc);
    virtual void ModifySpotLightSquare(uint32 lPrim, const SPrimLightSpotSquare *pSrc);
    virtual void ModifyEnvironment(uint32 lPrim, const SPrimLightEnvironment *pSrc);
    virtual uint32 GetNrBones(uint32 lPrim) = 0;
    virtual const float *GetLocalPrimBones(uint32 lPrim) = 0;
    virtual const float *GetLocalPrimBonesQuats(uint32 lPrim) = 0;
    virtual const float *GetGlobalPrimBones(uint32 lPrim) = 0;
    virtual const float *GetInvertGlobalPrimBones(uint32 lPrim) const;
    virtual const float *GetConvBones(uint32 lPrim) const = 0;
    virtual const SBoneDefinition *GetBoneDefinitions(uint32 lPrim) = 0;
    virtual const ZBoneConstraintsHeader *GetBoneConstraints(uint32 lPrim) = 0;
    virtual const uint8 *GetBoneIdToIndexLookup(uint32 lPrim) = 0;
    virtual uint32 GetVerticesXYZ(uint32 lPrim, float *pVertices, uint32 lNrVertices) = 0;
    virtual void GetVerticesColor(uint32 lPrim, uint32 *pColors, uint32 lNrVertices) const = 0;
    virtual uint32 GetPrimVertices(uint32 lPrim, float *pVertices, uint32 lNrVertices) = 0;
    virtual bool GetPrimVertAnim(uint32 lPrim, uint32 *pFrameStart, uint32 *pFrameStep, uint32 *pNrKeys) = 0;
    virtual void SetPrimFrameNr(const ZBaseGeom *pBaseGeom, float fFrameNr);
    virtual bool GetPrimTextureAnimData(uint32 lPrim, uint32 *pFrameCount) const;
    virtual void SetPrimTextureFrameNr(const ZBaseGeom *pBaseGeom, float fFrameNr);
    virtual uint32 GetPrimTextureId(uint32 lPrim, const char *pTextureName);
    virtual uint32 GetSubPrimUsingTexture(uint32 lPrim, const char *pTextureName);
    virtual void CopyPrimDrawMode(uint32 lDestPrim, uint32 lSourcePrim);
    virtual void SetActiveNrTriangles(uint32 lPrim, uint32 lNrTriangles);
    virtual uint32 GetActiveNrTriangles(uint32 lPrim);
    virtual ZTextureBase *GetTextureFromPrim(uint32 lPrim);
    virtual uint32 GetMaterialIdFromPrim(uint32 lPrim, uint32 lSubPrimIndex) const;
    virtual const endian_float *GetPrimSplineVertices(uint32 lPrim) = 0;
    virtual const endian_uint32 *GetPrimSplineIndices(uint32 lPrim) = 0;
    virtual uint32 CreateSpriteArray(uint32 lTextureId, uint32 lDrawMode, SPRITETYPE lSpriteType, bool bSaveLoadThisPrim);
    virtual uint32 CopyBasePrim(uint32 lPrimType);
    virtual uint32 GetBasePrim(uint32 lPrimType);
    virtual bool CalcPrimCenSize(uint32 lPrim, float *vCen, float *vSize, bool bIncludeLights);
    virtual bool CalcPrimCenSizeAlongMat(uint32 lPrim, float *vCen, float *vSize, float *mMat, bool bIncludeLights);
    virtual uint32 GetSizeOfLightOmni() const;
    virtual uint32 GetSizeOfLightSpot() const;
    virtual uint32 GetSizeOfLightSpotSquare() const;
    virtual uint32 GetSizeOfLightEnvironment();
    virtual void ColorIUTOU(uint32 *pDst, const uint32 *pSrc) const;
    virtual void ColorUTOIU(uint32 *pDst, const uint32 *pSrc) const;
    virtual void ColorFVTOIU(uint32 *pDst, const float *pSrc) const;
    virtual void ColorIUTOFV(float *pDst, const uint32 *pSrc) const;
    virtual void ColorUTOFV(float *pDst, const uint32 *pSrc) const;
    virtual float GetLightIntensity(const uint32 lPrim, const float fDistance) const;
    virtual uint32 CombinePrimVariants(const uint32 *aOriginalPrims, uint32 lOriginalPrimCount, const SPrimVariant *aVariants, uint32 lVariantCount);
    virtual void ModifyLight(SPrimLight *pDst, const SPrimLight *pSrc);
    virtual void ModifyOmniLight(SPrimLightOmni *pDst, const SPrimLightOmni *pSrc);
    virtual void ModifySpotLight(SPrimLightSpot *pDst, const SPrimLightSpot *pSrc);
    virtual void ModifySpotLightSquare(SPrimLightSpotSquare *pDst, const SPrimLightSpotSquare *pSrc);
    virtual void ModifyEnvironmentLight(SPrimLightEnvironment *pDst, const SPrimLightEnvironment *pSrc);
    virtual void GetLightData(SPrimLight *pDstLight, const SPrimLight *pSrcLight) const;
    virtual void GetLightOmniData(SPrimLightOmni *pDstOmni, const SPrimLightOmni *pSrcOmni) const;
    virtual void GetLightSpotData(SPrimLightSpot *pDstSpot, const SPrimLightSpot *pSrcSpot) const;
    virtual void GetLightSpotSquareData(SPrimLightSpotSquare *pDstSpotSquare, const SPrimLightSpotSquare *pSrcSpotSquare) const;
    virtual void GetLightEnvironmentData(SPrimLightEnvironment *pDst, const SPrimLightEnvironment *pSrc) const;
    virtual bool CalcLightCenSize(const SPrims *pPrim, float *vCenter, float *vSize) const;
    virtual uint32 CreateVariantPrim(const SPrimVariant *pVariant);
    virtual void AppendPrims(uint32 lFirstPrim, uint32 lLastPrim);
    virtual void UpdateStripBounds(uint32 lPrim);
    virtual ~ZPrimControlBase();
    uint32 GetPrimColiBits(uint32 lPrim);
    const SPropertyBones *GetPrimPropertyBones(uint32 lPrim) const;
    SSpriteArrayElement *AllocSpriteArray(uint32 lNrSprites);
    SSpriteArrayElementUV *AllocSpriteArrayUV(uint32 lNrSprites);
    SSpriteArrayElementRaw *AllocSpriteArrayRaw(uint32 lNrSprites);
    endian_uint32 *AllocPrimList(uint32 lNrPrims);
    SSpriteArray *AllocSpriteArrays(uint32 lNrSpriteArrays);
    void FreeSpriteArrays(SSpriteArray *pSpriteArrays, uint32 lNrSpriteArrays);
    void FreeSpriteArrayUV(SSpriteArrayElementUV *pSpriteArray, uint32 lNrSprites);
    void FreeSpriteArrayRaw(SSpriteArrayElementRaw *pSpriteArray, uint32 lNrSprites);
    void FreePrimList(endian_uint32 *pPrimList, uint32 lNrPrims);
protected:
    void *AllocSprites(uint32 lSize);
    void FreeSprites(void *pMemory, uint32 lSize);
};

#endif
