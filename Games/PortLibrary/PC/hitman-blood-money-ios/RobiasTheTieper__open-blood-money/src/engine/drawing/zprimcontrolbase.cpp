#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/abs.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

SPrims *g_apPrimHandleToPointerTable[0xa000];
uint32 g_lPrimHandleToPointerCount = 0;
uint32 g_lPrimHandleToPointerFreeBack = 40959;
uint32 g_lPrimHandleToPointerFreeFront = 0;
uint32 g_lPrimToFreeCount = 0;
uint32 g_lPrimToFreeList[256];
SHandleTableEntry *g_pPrimHandleTable = 0;

static inline void CopyOmniLightValues(SPrimLightOmni *pDst, const SPrimLightOmni *pSrc) {
    pDst->lDiffuseColor = pSrc->lDiffuseColor;
    pDst->fMultiplier = pSrc->fMultiplier;
    pDst->lStaticShadowColor = pSrc->lStaticShadowColor;
    float fFarRange = pSrc->fFarRange;
    float fNearRange = ZMIN(fFarRange - 1.0f, pSrc->fNearRange);
    pDst->fFarRange = fFarRange;
    pDst->fNearRange = fNearRange;
    pDst->fInverseFarMinusNear = 1.0f / (fFarRange - fNearRange);
}

static bool HasMoreDynamicPrimHandles();
static int32 AvailableDynamicPrimSpace();

// 0x00139a60: ZPrimControlBase::Instance (16 bytes)
ZPrimControlBase &ZPrimControlBase::Instance() {
    return *g_pRenderDll->m_pPrimControl;
}

// 0x00139a70: ZPrimControlBase::ZPrimControlBase (16 bytes)
ZPrimControlBase::ZPrimControlBase(bool bPackEnabled) {}

// 0x00139a80: ZPrimControlBase::~ZPrimControlBase (16 bytes)
ZPrimControlBase::~ZPrimControlBase() {}

// 0x00139ac0: ZPrimControlBase::AllocSprites (68 bytes)
void *ZPrimControlBase::AllocSprites(uint32 lSize) {
    void *pMemory = 0;
    if (lSize) {
        pMemory = IDraw::Instance().AllocSprites(lSize);
    }
    return pMemory;
}

// 0x00139b04: ZPrimControlBase::FreeSprites (80 bytes)
void ZPrimControlBase::FreeSprites(void *pMemory, uint32 lSize) {
    if (lSize) {
        IDraw::Instance().FreeSprites(pMemory, lSize);
    }
}

// 0x00139b54: ZPrimControlBase::AllocSpriteArray (28 bytes)
SSpriteArrayElement *ZPrimControlBase::AllocSpriteArray(uint32 lNrSprites) {
    return static_cast<SSpriteArrayElement *>(AllocSprites(lNrSprites * sizeof(SSpriteArrayElement)));
}

// 0x00139b70: ZPrimControlBase::AllocSpriteArrayUV (28 bytes)
SSpriteArrayElementUV *ZPrimControlBase::AllocSpriteArrayUV(uint32 lNrSprites) {
    return static_cast<SSpriteArrayElementUV *>(AllocSprites(lNrSprites * sizeof(SSpriteArrayElementUV)));
}

// 0x00139b8c: ZPrimControlBase::AllocSpriteArrayRaw (28 bytes)
SSpriteArrayElementRaw *ZPrimControlBase::AllocSpriteArrayRaw(uint32 lNrSprites) {
    return static_cast<SSpriteArrayElementRaw *>(AllocSprites(lNrSprites * sizeof(SSpriteArrayElementRaw)));
}

// 0x00139ba8: ZPrimControlBase::AllocPrimList (24 bytes)
endian_uint32 *ZPrimControlBase::AllocPrimList(uint32 lNrPrims) {
    return static_cast<endian_uint32 *>(AllocSprites(lNrPrims * sizeof(endian_uint32)));
}

// 0x00139bc0: ZPrimControlBase::AllocSpriteArrays (76 bytes)
SSpriteArray *ZPrimControlBase::AllocSpriteArrays(uint32 lNrSpriteArrays) {
    uint32 lSize = lNrSpriteArrays * sizeof(SSpriteArray);
    SSpriteArray *pSpriteArrays = static_cast<SSpriteArray *>(AllocSprites(lSize));
    memset(pSpriteArrays, 0, lSize);
    return pSpriteArrays;
}

// 0x00139c0c: ZPrimControlBase::FreeSpriteArrayUV (28 bytes)
void ZPrimControlBase::FreeSpriteArrayUV(SSpriteArrayElementUV *pSpriteArray, uint32 lNrSprites) {
    FreeSprites(pSpriteArray, lNrSprites * sizeof(SSpriteArrayElementUV));
}

// 0x00139c28: ZPrimControlBase::FreeSpriteArrayRaw (28 bytes)
void ZPrimControlBase::FreeSpriteArrayRaw(SSpriteArrayElementRaw *pSpriteArray, uint32 lNrSprites) {
    FreeSprites(pSpriteArray, lNrSprites * sizeof(SSpriteArrayElementRaw));
}

// 0x00139c44: ZPrimControlBase::FreePrimList (24 bytes)
void ZPrimControlBase::FreePrimList(endian_uint32 *pPrimList, uint32 lNrPrims) {
    FreeSprites(pPrimList, lNrPrims * sizeof(endian_uint32));
}

// 0x00139c5c: ZPrimControlBase::FreeSpriteArrays (28 bytes)
void ZPrimControlBase::FreeSpriteArrays(SSpriteArray *pSpriteArrays, uint32 lNrSpriteArrays) {
    FreeSprites(pSpriteArrays, lNrSpriteArrays * sizeof(SSpriteArray));
}

// 0x00139c78: ZPrimControlBase::ShouldUseBoundForLightCheck (8 bytes)
bool ZPrimControlBase::ShouldUseBoundForLightCheck(uint32 lPrim) const {
    return false;
}

// 0x00139c80: ZPrimControlBase::AddPrimDataUnique (300 bytes)
uint32 ZPrimControlBase::AddPrimDataUnique(const void *pData, const uint32 lDataSize, bool bSaveLoadThisPrim) {
    if (!g_pRenderDll->m_pPrimBuffer) {
        ZDebugBreak();
        return 0;
    }
    if (AvailableDynamicPrimSpace() < lDataSize || !HasMoreDynamicPrimHandles())
        ZDebugBreak();
    char *pPrimData;
    if (bSaveLoadThisPrim) {
        pPrimData = g_pRenderDll->m_pCurrentPrimBuffer;
        memcpy(pPrimData, pData, lDataSize);
        g_pRenderDll->m_pCurrentPrimBuffer += lDataSize;
    } else {
        g_pRenderDll->m_pCurrentPrimBufferBack -= lDataSize;
        pPrimData = g_pRenderDll->m_pCurrentPrimBufferBack;
        memcpy(pPrimData, pData, lDataSize);
    }
    uint32 lHandle;
    if (bSaveLoadThisPrim) {
        lHandle = g_lPrimHandleToPointerFreeFront++;
        g_apPrimHandleToPointerTable[lHandle] = reinterpret_cast<SPrims *>(pPrimData);
    } else {
        lHandle = g_lPrimHandleToPointerFreeBack--;
        g_apPrimHandleToPointerTable[lHandle] = reinterpret_cast<SPrims *>(pPrimData);
    }
    return lHandle;
}

// 0x00139dac: ZPrimControlBase::FreePrimData (88 bytes)
void ZPrimControlBase::FreePrimData(uint32 lPrimHandle) {
#if !defined(OPENBLOOD_TARGET_PS2)
    lPrimHandle &= 0x7fffffff;
#endif
    if (lPrimHandle != 0) {
        if (g_pPrimHandleTable != 0)
            g_pPrimHandleTable[lPrimHandle].lRefCount--;
        else
            g_lPrimToFreeList[g_lPrimToFreeCount++] = lPrimHandle;
    }
}

// 0x00139e04: ZPrimControlBase::GetPrimData (60 bytes)
const void *ZPrimControlBase::GetPrimData(const uint32 lId) const {
    const void *pData = 0;
    if (lId) {
        if (!g_pRenderDll->m_pPrimBuffer) {
            ZDebugBreak();
        }
        pData = g_apPrimHandleToPointerTable[lId];
    }
    return pData;
}

// 0x00139e40: ZPrimControlBase::GetPrimPackType (40 bytes)
uint8 ZPrimControlBase::GetPrimPackType(const uint32 lPrim) const {
    return static_cast<const SPrims *>(GetPrimData(lPrim))->lPackType;
}

// 0x00139e68: ZPrimControlBase::GetPrimOffset (12 bytes)
uint32 ZPrimControlBase::GetPrimOffset(const void *pPrim) const {
    ZDebugBreak();
    return 0;
}

// 0x00139e74: ZPrimControlBase::CheckInPrimBuffer (60 bytes)
bool ZPrimControlBase::CheckInPrimBuffer(const void *pPointer) const {
    const char *pPrimBuffer = g_pRenderDll->m_pPrimBuffer;
    const char *pPrimBufferEnd = g_pRenderDll->m_pPrimBufferEnd;
    if (pPointer >= pPrimBuffer && pPrimBuffer != 0 && pPointer < pPrimBufferEnd)
        return true;
    return false;
}

// 0x00139eb0: ZPrimControlBase::IsPrimUnique (24 bytes)
bool ZPrimControlBase::IsPrimUnique(uint32 lPrim) const {
    return lPrim >= g_lPrimHandleToPointerCount;
}

// 0x00139ec8: ZPrimControlBase::GetPrimPropertyBones (152 bytes)
const SPropertyBones *ZPrimControlBase::GetPrimPropertyBones(uint32 lPrim) const {
    const SPrimObjectHeader *pHeader = static_cast<const SPrimObjectHeader *>(ResolvePrim(lPrim));
    if (pHeader->lType != PRIMTYPE_OBJECT_HEADER) {
        return 0;
    }
    if (!(pHeader->lPropertyFlags & HAS_BONES)) {
        return 0;
    }
    const uint32 *pPropertyTable = static_cast<const uint32 *>(GetPrimData(pHeader->lPropertyData));
    return static_cast<const SPropertyBones *>(GetPrimData(pPropertyTable[PROPERTY_BONES]));
}

// 0x00139f60: ZPrimControlBase::CountSubPrims (88 bytes)
uint32 ZPrimControlBase::CountSubPrims(uint32 lPrim) const {
    uint32 lCount = 0;
    if (lPrim != 0) {
        do {
            lCount++;
            lPrim = static_cast<const SPrims *>(GetPrimData(lPrim))->lNextPrim;
        } while (lPrim != 0);
    }
    return lCount;
}

// 0x00139fb8: ZPrimControlBase::GetPrimType (40 bytes)
uint32 ZPrimControlBase::GetPrimType(uint32 lPrim) {
    return static_cast<const SPrims *>(GetPrimData(lPrim))->lType;
}

// 0x00139fe0: ZPrimControlBase::IsVariantAvailable (140 bytes)
bool ZPrimControlBase::IsVariantAvailable(uint32 lPrim, uint32 lVariantId) const {
    if (lPrim == 0)
        return false;
    if (ResolvePrim(lPrim)->lType == PRIMTYPE_BONE_STRIPS) {
        while (lPrim != 0) {
            const SPrimDrawSetup *pPrim = static_cast<const SPrimDrawSetup *>(ResolvePrim(lPrim));
            if (lVariantId == pPrim->lVariantId)
                return true;
            lPrim = pPrim->lNextPrim;
        }
    }
    return false;
}

// 0x0013a06c: ZPrimControlBase::GetNumVariants (140 bytes)
uint32 ZPrimControlBase::GetNumVariants(uint32 lPrim) const {
    uint32 lNumVariants = 0;
    if (lPrim != 0 && ResolvePrim(lPrim)->lType == PRIMTYPE_BONE_STRIPS) {
        while (lPrim != 0) {
            const SPrimDrawSetup *pPrim = static_cast<const SPrimDrawSetup *>(ResolvePrim(lPrim));
            if (lNumVariants < pPrim->lVariantId)
                lNumVariants = pPrim->lVariantId;
            lPrim = pPrim->lNextPrim;
        }
    }
    return lNumVariants;
}

// 0x0013a0f8: ZPrimControlBase::GetPrimColiBits (68 bytes)
uint32 ZPrimControlBase::GetPrimColiBits(uint32 lPrim) {
    const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(GetPrimData(lPrim));
    uint32 lColiBits = 0;
    if (pStrips->lType == PRIMTYPE_STRIPS || pStrips->lType == PRIMTYPE_STRIPS_DOT3) {
        lColiBits = pStrips->lColiBits;
    }
    return lColiBits;
}

// 0x0013a13c: ZPrimControlBase::CheckPointInsidePrim (248 bytes)
bool ZPrimControlBase::CheckPointInsidePrim(uint32 lPrim, const float *p0, float fThreshold) {
    while (lPrim != 0) {
        const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(GetPrimData(lPrim));
        if (pStrips->lType == PRIMTYPE_STRIPS || pStrips->lType == PRIMTYPE_STRIPS_DOT3) {
            if (pStrips->lInsideCheckData != 0) {
                const uint32 *pInsideCheck = static_cast<const uint32 *>(GetPrimData(pStrips->lInsideCheckData));
                uint32 lNumPlanes = pInsideCheck[0];
                const float *pPlane = reinterpret_cast<const float *>(pInsideCheck + 1);
                for (uint32 i = 0; i != lNumPlanes; i++) {
                    float fDist = ZDot(pPlane, p0) + pPlane[3];
                    if (fDist > -fThreshold)
                        return false;
                    pPlane += 4;
                }
            }
        }
        lPrim = pStrips->lNextPrim;
    }
    return true;
}

// 0x0013a234: ZPrimControlBase::CheckBoxInsidePrim (444 bytes)
bool ZPrimControlBase::CheckBoxInsidePrim(uint32 lPrim, const float *m0, const float *p0, const float *s0) {
    float fRadius = s0[0];
    if (s0[1] > fRadius)
        fRadius = s0[1];
    if (s0[2] > fRadius)
        fRadius = s0[2];
    while (lPrim != 0) {
        SPrimStrips *pStrips = const_cast<SPrimStrips *>(static_cast<const SPrimStrips *>(GetPrimData(lPrim)));
        if (pStrips->lType == PRIMTYPE_STRIPS || pStrips->lType == PRIMTYPE_STRIPS_DOT3) {
            if (pStrips->lInsideCheckData != 0) {
                uint32 *pInsideCheckData = const_cast<uint32 *>(static_cast<const uint32 *>(GetPrimData(pStrips->lInsideCheckData)));
                uint32 lNrPlanes = pInsideCheckData[0];
                float *pPlanes = reinterpret_cast<float *>(pInsideCheckData + 1);
                for (uint32 c = 0; c != lNrPlanes; c++) {
                    V1 fDist = ZDot(pPlanes, p0) + pPlanes[3];
                    if (fRadius < fDist)
                        return false;
                    V3 v0;
                    v0[0] = m0[6] * pPlanes[0] + m0[7] * pPlanes[1] + m0[8] * pPlanes[2];
                    v0[1] = m0[3] * pPlanes[0] + m0[4] * pPlanes[1] + m0[5] * pPlanes[2];
                    v0[2] = vdot(m0, pPlanes);
                    float fLength = ZAbs(s0[0] * v0[0]);
                    fLength += ZAbs(s0[1] * v0[1]);
                    fLength += ZAbs(s0[2] * v0[2]);
                    if (fLength < fDist)
                        return false;
                    pPlanes += 4;
                }
            }
        }
        lPrim = pStrips->lNextPrim;
    }
    return true;
}

// 0x0013a3f0: ZPrimControlBase::GetBasePrim (12 bytes)
uint32 ZPrimControlBase::GetBasePrim(uint32 lPrimType) {
    ZDebugBreak();
    return 0;
}

// 0x0013a3fc: ZPrimControlBase::CopyBasePrim (12 bytes)
uint32 ZPrimControlBase::CopyBasePrim(uint32 lPrimType) {
    ZDebugBreak();
    return 0;
}

// 0x0013a408: ZPrimControlBase::CopyPrim (208 bytes)
uint32 ZPrimControlBase::CopyPrim(uint32 lPrim, uint32 lFlags) {
    uint32 lFirstCopy = 0;
    uint32 lPreviousCopy = 0;
    while (lPrim != 0) {
        const SPrims *pPrim = static_cast<const SPrims *>(GetPrimData(lPrim));
        uint32 lCopy = CopySinglePrim(lPrim, lFlags);
        if (lFirstCopy == 0) {
            lFirstCopy = lCopy;
        }
        if (lPreviousCopy != 0) {
            const_cast<SPrims *>(static_cast<const SPrims *>(GetPrimData(lPreviousCopy)))->lNextPrim = lCopy;
        }
        lPreviousCopy = lCopy;
        lPrim = pPrim->lNextPrim;
    }
    return lFirstCopy;
}

// 0x0013a4d8: ZPrimControlBase::CalcLightCenSize (56 bytes)
bool ZPrimControlBase::CalcLightCenSize(const SPrims *pPrim, float *vCenter, float *vSize) const {
    vsetzero(vCenter);
    float fSize = vCenter[0];
    int32 lLightType = static_cast<const SPrimLight *>(pPrim)->lLightType;
    if (lLightType >= 0) {
        if (lLightType < 3) {
            fSize = static_cast<const SPrimLightOmni *>(pPrim)->fFarRange;
        }
    }
    zmath::vset(vSize, fSize, fSize, fSize);
    return true;
}

// 0x0013a510: ZPrimControlBase::CalcPrimCenSize (660 bytes)
bool ZPrimControlBase::CalcPrimCenSize(uint32 lPrim, float *vCen, float *vSize, bool bIncludeLights) {
    V3 vMin;
    V3 vMax;
    if (lPrim == 0)
        return false;
    SPrims *pPrim = const_cast<SPrims *>(static_cast<const SPrims *>(GetPrimData(lPrim)));
    if (pPrim == 0)
        return false;
    if (pPrim->lType == PRIMTYPE_LIGHT) {
        if (!bIncludeLights)
            return false;
        return CalcLightCenSize(pPrim, vCen, vSize);
    } else if (pPrim->lType == PRIMTYPE_OBJECT_HEADER) {
        v3copy(vMax, static_cast<SPrimObjectHeader *>(pPrim)->vMax);
        v3copy(vMin, static_cast<SPrimObjectHeader *>(pPrim)->vMin);
    } else if (pPrim->lType == PRIMTYPE_STRIPS || pPrim->lType == PRIMTYPE_BONE_STRIPS || pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
        if (static_cast<SPrimStrips *>(pPrim)->lTempHeader == 0)
            ZDebugBreak();
        pPrim = const_cast<SPrims *>(static_cast<const SPrims *>(GetPrimData(static_cast<SPrimStrips *>(pPrim)->lTempHeader)));
        if (pPrim == 0)
            return false;
        SPrimHeaderStrip *pPrimHeaderStrip = reinterpret_cast<SPrimHeaderStrip *>(pPrim);
        v3copy(vMax, pPrimHeaderStrip->vMax);
        v3copy(vMin, pPrimHeaderStrip->vMin);
    } else if (pPrim->lType == PRIMTYPE_SHADOW_MESH) {
        v3copy(vCen, static_cast<SPrimShadowMesh *>(pPrim)->vCen);
        v3copy(vSize, static_cast<SPrimShadowMesh *>(pPrim)->vSize);
        return true;
    } else if (pPrim->lType == PRIMTYPE_WATER_PATCH) {
        if (static_cast<SPrimDrawSetup *>(pPrim)->lTempHeader == 0)
            ZDebugBreak();
        pPrim = const_cast<SPrims *>(static_cast<const SPrims *>(GetPrimData(static_cast<SPrimDrawSetup *>(pPrim)->lTempHeader)));
        SPrimHeaderStripWaterPatch *pWaterPatch = reinterpret_cast<SPrimHeaderStripWaterPatch *>(pPrim);
        vMin[0] = pWaterPatch->m_vPos[0];
        vMin[1] = -0.001f;
        vMin[2] = pWaterPatch->m_vPos[2];
        vMax[0] = pWaterPatch->m_fXSize;
        vMax[1] = 0.001f;
        vMax[2] = pWaterPatch->m_fZSize;
    } else {
        vsetzero(vMin);
        zmath::vset(vMax, 1.0f, 1.0f, 1.0f);
    }
    vsub(vSize, vMax, vMin);
    vscalar(vSize, 0.5f);
    vsub(vCen, vMax, vSize);
    return true;
}

// 0x0013a7a4: ZPrimControlBase::CalcPrimCenSizeAlongMat (120 bytes)
bool ZPrimControlBase::CalcPrimCenSizeAlongMat(uint32 lPrim, float *vCen, float *vSize, float *mMat, bool bIncludeLights) {
    if (CalcPrimCenSize(lPrim, vCen, vSize, bIncludeLights)) {
        vmmul(vCen, mMat);
        TransformBox(mMat, vSize);
        return true;
    }
    return false;
}

// 0x0013a81c: ZPrimControlBase::CreateSpriteArray (164 bytes)
uint32 ZPrimControlBase::CreateSpriteArray(uint32 lTextureId, uint32 lDrawMode, SPRITETYPE lSpriteType, bool bSaveLoadThisPrim) {
    SPrimSpritesArray sprites;
    memset(&sprites, 0, sizeof(sprites));
    sprites.lSpriteType = lSpriteType;
    sprites.lPackType = 1;
    sprites.lDrawDestination = DD_RGB;
    sprites.lTextureId = lTextureId;
    sprites.lDrawMode = lDrawMode;
    sprites.lType = PRIMTYPE_SPRITES_ARRAY;
    sprites.lNextPrim = 0;
    sprites.lDrawEntryId = 0;
    return AddPrimDataUnique(&sprites, sizeof(sprites), bSaveLoadThisPrim);
}

// 0x0013a8c0: ZPrimControlBase::GetSubPrim (120 bytes)
uint32 ZPrimControlBase::GetSubPrim(uint32 lPrim, uint32 lSubPrimNumber) {
    if (lPrim == 0)
        return 0;
    do {
        const SPrims *pPrim = static_cast<const SPrims *>(GetPrimData(lPrim));
        lSubPrimNumber--;
        if (lSubPrimNumber == 0xffffffff)
            return lPrim;
        lPrim = pPrim->lNextPrim;
    } while (lPrim != 0);
    return 0;
}

// 0x0013a938: ZPrimControlBase::GetSubPrims (144 bytes)
uint32 ZPrimControlBase::GetSubPrims(uint32 lPrim, uint32 *SubPrims, uint32 iMaxPrims) {
    uint32 lCount = 0;
    if (lPrim && iMaxPrims) {
        do {
            const SPrims *pPrim = static_cast<const SPrims *>(GetPrimData(lPrim));
            SubPrims[lCount++] = lPrim;
            lPrim = pPrim->lNextPrim;
        } while (lPrim && lCount < iMaxPrims);
    }
    return lCount;
}

// 0x0013a9c8: ZPrimControlBase::GetSubPrimUsingTexture (212 bytes)
uint32 ZPrimControlBase::GetSubPrimUsingTexture(uint32 lPrim, const char *pTextureName) {
    while (lPrim != 0) {
        const SPrims *pPrim = static_cast<const SPrims *>(GetPrimData(lPrim));
        if ((pPrim->lTextureId & 0x7ff) != 0) {
            if (!pTextureName || strcasecmp(pTextureName, "*") == 0)
                return lPrim;
            ZTextureBase *pTexture = g_pRenderDll->GetTexture(pPrim->lTextureId);
            if (pTexture != 0 && striwcmp(pTexture->Name(), pTextureName) == 0)
                return lPrim;
        }
        lPrim = pPrim->lNextPrim;
    }
    return 0;
}

// 0x0013aa9c: ZPrimControlBase::GetPrimTextureId (84 bytes)
uint32 ZPrimControlBase::GetPrimTextureId(uint32 lPrim, const char *pTextureName) {
    uint32 lSubPrim = GetSubPrimUsingTexture(lPrim, pTextureName);
    if (lSubPrim == 0)
        return 0;
    return static_cast<const SPrims *>(GetPrimData(lSubPrim))->lTextureId;
}

// 0x0013aaf0: ZPrimControlBase::GetTextureFromPrim (104 bytes)
ZTextureBase *ZPrimControlBase::GetTextureFromPrim(uint32 lPrim) {
    if (!lPrim) {
        return 0;
    }
    const SPrims *pPrim = static_cast<const SPrims *>(GetPrimData(lPrim));
    if (pPrim->lType < PRIMTYPE_SPRITES_ARRAY || pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
        return g_pRenderDll->GetTexture(pPrim->lTextureId);
    }
    return 0;
}

// 0x0013ab58: ZPrimControlBase::GetMaterialIdFromPrim (156 bytes)
uint32 ZPrimControlBase::GetMaterialIdFromPrim(uint32 lPrim, uint32 lSubPrimIndex) const {
    if (lPrim == 0) {
        return 0;
    }
    const SPrimObjectHeader *pHeader = static_cast<const SPrimObjectHeader *>(GetPrimData(lPrim));
    if (pHeader->lType != PRIMTYPE_OBJECT_HEADER) {
        return 0;
    }
    if (lSubPrimIndex > pHeader->lNumObjects) {
        return 0;
    }
    const uint32 *pObjectTable = static_cast<const uint32 *>(GetPrimData(pHeader->lObjectTable));
    const SPrimObject *pObject = static_cast<const SPrimObject *>(GetPrimData(pObjectTable[lSubPrimIndex]));
    return pObject->lMaterialId;
}

// 0x0013abf4: ZPrimControlBase::GetOmniLightData (84 bytes)
bool ZPrimControlBase::GetOmniLightData(const uint32 lPrimId, SPrimLightOmni *pDst) const {
    GetLightOmniData(pDst, static_cast<const SPrimLightOmni *>(GetPrimData(lPrimId)));
    return true;
}

// 0x0013ac48: ZPrimControlBase::GetSpotLightData (84 bytes)
bool ZPrimControlBase::GetSpotLightData(const uint32 lPrimId, SPrimLightSpot *pDst) const {
    GetLightSpotData(pDst, static_cast<const SPrimLightSpot *>(GetPrimData(lPrimId)));
    return true;
}

// 0x0013ac9c: ZPrimControlBase::GetSpotLightSquareData (84 bytes)
bool ZPrimControlBase::GetSpotLightSquareData(const uint32 lPrimId, SPrimLightSpotSquare *pDst) const {
    GetLightSpotSquareData(pDst, static_cast<const SPrimLightSpotSquare *>(GetPrimData(lPrimId)));
    return true;
}

// 0x0013acf0: ZPrimControlBase::GetEnvironmentLightData (120 bytes)
bool ZPrimControlBase::GetEnvironmentLightData(const uint32 lPrimId, SPrimLightEnvironment *pDst) const {
    const SPrimLightEnvironment *pSrc = static_cast<const SPrimLightEnvironment *>(GetPrimData(lPrimId));
    if (pSrc->bIsDirectional ? pSrc->lLightType != LIGHTTYPE_ENVIRONMENT_DIRECTIONAL : pSrc->lLightType != LIGHTTYPE_ENVIRONMENT) {
        ZDebugBreak();
    }
    GetLightEnvironmentData(pDst, pSrc);
    return true;
}

// 0x0013ad68: ZPrimControlBase::GetLightData (44 bytes)
void ZPrimControlBase::GetLightData(SPrimLight *pDstLight, const SPrimLight *pSrcLight) const {
    pDstLight->lLightType = pSrcLight->lLightType;
    pDstLight->lLightControl = pSrcLight->lLightControl;
    pDstLight->lDiffuseColor = pSrcLight->lDiffuseColor;
    pDstLight->fMultiplier = pSrcLight->fMultiplier;
    pDstLight->lStaticShadowColor = pSrcLight->lStaticShadowColor;
}

// 0x0013ad94: ZPrimControlBase::GetLightOmniData (80 bytes)
void ZPrimControlBase::GetLightOmniData(SPrimLightOmni *pDstOmni, const SPrimLightOmni *pSrcOmni) const {
    GetLightData(pDstOmni, pSrcOmni);
    pDstOmni->fNearRange = pSrcOmni->fNearRange;
    pDstOmni->fFarRange = pSrcOmni->fFarRange;
    pDstOmni->fInverseFarMinusNear = pSrcOmni->fInverseFarMinusNear;
}

// 0x0013ade4: ZPrimControlBase::GetLightSpotData (96 bytes)
void ZPrimControlBase::GetLightSpotData(SPrimLightSpot *pDstSpot, const SPrimLightSpot *pSrcSpot) const {
    GetLightOmniData(pDstSpot, pSrcSpot);
    pDstSpot->fFallOff = pSrcSpot->fFallOff;
    pDstSpot->fHotSpot = pSrcSpot->fHotSpot;
    pDstSpot->fCosFallOff = pSrcSpot->fCosFallOff;
    pDstSpot->fCosHotSpot = pSrcSpot->fCosHotSpot;
    pDstSpot->fLConst1 = pSrcSpot->fLConst1;
}

// 0x0013ae44: ZPrimControlBase::GetLightSpotSquareData (64 bytes)
void ZPrimControlBase::GetLightSpotSquareData(SPrimLightSpotSquare *pDstSpotSquare, const SPrimLightSpotSquare *pSrcSpotSquare) const {
    GetLightSpotData(pDstSpotSquare, pSrcSpotSquare);
    pDstSpotSquare->fAspect = pSrcSpotSquare->fAspect;
}

// 0x0013ae84: ZPrimControlBase::GetLightEnvironmentData (64 bytes)
void ZPrimControlBase::GetLightEnvironmentData(SPrimLightEnvironment *pDst, const SPrimLightEnvironment *pSrc) const {
    GetLightData(pDst, pSrc);
    pDst->lDiffuseColorBack = pSrc->lDiffuseColorBack;
}

// 0x0013aec4: ZPrimControlBase::CreateUserLight (264 bytes)
uint32 ZPrimControlBase::CreateUserLight(uint32 lType) {
    uint32 lSize = 0;
    switch (lType) {
    case LIGHTTYPE_SPOT:
        lSize = GetSizeOfLightOmni();
        break;
    case LIGHTTYPE_OMNI:
        lSize = GetSizeOfLightSpot();
        break;
    case LIGHTTYPE_SPOTSQUARE:
        lSize = GetSizeOfLightSpotSquare();
        break;
    case LIGHTTYPE_ENVIRONMENT:
    case LIGHTTYPE_ENVIRONMENT_DIRECTIONAL:
        ZDebugBreak();
        break;
    }
    char *aLightData = static_cast<char *>(__builtin_alloca(lSize));
    memset(aLightData, 0, lSize);
    uint32 lPrim = AddPrimDataUnique(aLightData, lSize, true);
    SPrimLight *pLight = const_cast<SPrimLight *>(static_cast<const SPrimLight *>(GetPrimData(lPrim)));
    pLight->lLightType = lType;
    pLight->lType = PRIMTYPE_LIGHT;
    return lPrim;
}

// 0x0013afcc: ZPrimControlBase::ModifyOmniLight (80 bytes)
void ZPrimControlBase::ModifyOmniLight(uint32 lPrim, const SPrimLightOmni *pSrc) {
    ModifyOmniLight(const_cast<SPrimLightOmni *>(static_cast<const SPrimLightOmni *>(GetPrimData(lPrim))), pSrc);
}

// 0x0013b01c: ZPrimControlBase::ModifySpotLight (80 bytes)
void ZPrimControlBase::ModifySpotLight(uint32 lPrim, const SPrimLightSpot *pSrc) {
    ModifySpotLight(const_cast<SPrimLightSpot *>(static_cast<const SPrimLightSpot *>(GetPrimData(lPrim))), pSrc);
}

// 0x0013b06c: ZPrimControlBase::ModifySpotLightSquare (80 bytes)
void ZPrimControlBase::ModifySpotLightSquare(uint32 lPrim, const SPrimLightSpotSquare *pSrc) {
    ModifySpotLightSquare(const_cast<SPrimLightSpotSquare *>(static_cast<const SPrimLightSpotSquare *>(GetPrimData(lPrim))), pSrc);
}

// 0x0013b0bc: ZPrimControlBase::ModifyEnvironment (80 bytes)
void ZPrimControlBase::ModifyEnvironment(uint32 lPrim, const SPrimLightEnvironment *pSrc) {
    ModifyEnvironmentLight(const_cast<SPrimLightEnvironment *>(static_cast<const SPrimLightEnvironment *>(GetPrimData(lPrim))), pSrc);
}

// 0x0013b10c: ZPrimControlBase::ModifyLight (20 bytes)
void ZPrimControlBase::ModifyLight(SPrimLight *pDst, const SPrimLight *pSrc) {
    pDst->lDiffuseColor = pSrc->lDiffuseColor;
    pDst->fMultiplier = pSrc->fMultiplier;
}

// 0x0013b120: ZPrimControlBase::ModifyOmniLight (84 bytes)
void ZPrimControlBase::ModifyOmniLight(SPrimLightOmni *pDst, const SPrimLightOmni *pSrc) {
    CopyOmniLightValues(pDst, pSrc);
}

// 0x0013b174: ZPrimControlBase::ModifySpotLight (240 bytes)
void ZPrimControlBase::ModifySpotLight(SPrimLightSpot *pDst, const SPrimLightSpot *pSrc) {
    pDst->lDiffuseColor = pSrc->lDiffuseColor;
    pDst->lStaticShadowColor = pSrc->lStaticShadowColor;
    pDst->fMultiplier = pSrc->fMultiplier;
    if (pSrc->fNearRange > pSrc->fFarRange - 1.0f)
        pDst->fNearRange = pSrc->fFarRange - 1.0f;
    else
        pDst->fNearRange = pSrc->fNearRange;
    pDst->fFarRange = pSrc->fFarRange;
    pDst->fInverseFarMinusNear = 1.0f / (pDst->fFarRange - pDst->fNearRange);
    pDst->fHotSpot = pSrc->fHotSpot;
    pDst->fFallOff = pSrc->fFallOff;
    pDst->fCosHotSpot = fast_cos(pSrc->fHotSpot);
    pDst->fCosFallOff = fast_cos(pSrc->fFallOff);
    float fDiff = pSrc->fFallOff - pSrc->fHotSpot;
    if (fDiff != 0.0f)
        pDst->fLConst1 = 1.0f / (pDst->fCosHotSpot - pDst->fCosFallOff);
    else
        pDst->fLConst1 = 1.0f;
}

// 0x0013b264: ZPrimControlBase::ModifySpotLightSquare (248 bytes)
void ZPrimControlBase::ModifySpotLightSquare(SPrimLightSpotSquare *pDst, const SPrimLightSpotSquare *pSrc) {
    pDst->lDiffuseColor = pSrc->lDiffuseColor;
    pDst->lStaticShadowColor = pSrc->lStaticShadowColor;
    pDst->fMultiplier = pSrc->fMultiplier;
    if (pSrc->fNearRange > pSrc->fFarRange - 1.0f)
        pDst->fNearRange = pSrc->fFarRange - 1.0f;
    else
        pDst->fNearRange = pSrc->fNearRange;
    pDst->fFarRange = pSrc->fFarRange;
    pDst->fInverseFarMinusNear = 1.0f / (pDst->fFarRange - pDst->fNearRange);
    pDst->fHotSpot = pSrc->fHotSpot;
    pDst->fFallOff = pSrc->fFallOff;
    pDst->fCosHotSpot = fast_cos(pSrc->fHotSpot);
    pDst->fCosFallOff = fast_cos(pSrc->fFallOff);
    float fDiff = pSrc->fFallOff - pSrc->fHotSpot;
    if (fDiff != 0.0f)
        pDst->fLConst1 = 1.0f / (pDst->fCosHotSpot - pDst->fCosFallOff);
    else
        pDst->fLConst1 = 1.0f;
    pDst->fAspect = pSrc->fAspect;
}

// 0x0013b35c: ZPrimControlBase::ModifyEnvironmentLight (44 bytes)
void ZPrimControlBase::ModifyEnvironmentLight(SPrimLightEnvironment *pDst, const SPrimLightEnvironment *pSrc) {
    pDst->lDiffuseColor = pSrc->lDiffuseColor;
    pDst->lStaticShadowColor = pSrc->lStaticShadowColor;
    pDst->fMultiplier = pSrc->fMultiplier;
    pDst->bIsDirectional = pSrc->bIsDirectional;
    pDst->lDiffuseColorBack = pSrc->lDiffuseColorBack;
}

// 0x0013b388: ZPrimControlBase::ColorUTOIU (12 bytes)
void ZPrimControlBase::ColorUTOIU(uint32 *pDst, const uint32 *pSrc) const {
    *pDst = *pSrc;
}

// 0x0013b394: ZPrimControlBase::ColorIUTOU (12 bytes)
void ZPrimControlBase::ColorIUTOU(uint32 *pDst, const uint32 *pSrc) const {
    *pDst = *pSrc;
}

// 0x0013b3a0: ZPrimControlBase::ColorFVTOIU (108 bytes)
void ZPrimControlBase::ColorFVTOIU(uint32 *pDst, const float *pSrc) const {
#if defined(OPENBLOOD_TARGET_PS2)
    register uint32 *pColor __asm__("$5") = pDst;
    register const float *pComponents __asm__("$6") = pSrc;
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lwc1 $f0, 0x0(%[pComponents])\n\t"
        "lui $8, 0x437f\n\t"
        "mtc1 $8, $f4\n\t"
        "lwc1 $f1, 0x4(%[pComponents])\n\t"
        "lwc1 $f2, 0x8(%[pComponents])\n\t"
        "lwc1 $f3, 0xc(%[pComponents])\n\t"
        "mul.s $f0, $f0, $f4\n\t"
        "mul.s $f1, $f1, $f4\n\t"
        "mul.s $f2, $f2, $f4\n\t"
        "mul.s $f3, $f3, $f4\n\t"
        "cvt.w.s $f0, $f0\n\t"
        "cvt.w.s $f1, $f1\n\t"
        "cvt.w.s $f2, $f2\n\t"
        "cvt.w.s $f3, $f3\n\t"
        "mfc1 $8, $f0\n\t"
        "mfc1 $9, $f1\n\t"
        "mfc1 $10, $f2\n\t"
        "sll $8, $8, 0x10\n\t"
        "mfc1 $11, $f3\n\t"
        "sll $9, $9, 0x8\n\t"
        "or $8, $8, $9\n\t"
        "sll $11, $11, 0x18\n\t"
        "or $11, $11, $10\n\t"
        "or $8, $11, $8\n\t"
        "sw $8, 0x0(%[pColor])\n\t"
        ".set reorder\n\t"
        :
        : [pColor] "r"(pColor), [pComponents] "r"(pComponents)
        : "memory", "$8", "$9", "$10", "$11", "$f0", "$f1", "$f2", "$f3", "$f4");
#else
    int32 lRed = static_cast<int32>(pSrc[0] * 255.0f);
    int32 lGreen = static_cast<int32>(pSrc[1] * 255.0f);
    int32 lBlue = static_cast<int32>(pSrc[2] * 255.0f);
    int32 lAlpha = static_cast<int32>(pSrc[3] * 255.0f);
    *pDst = (static_cast<uint32>(lAlpha) << 24) | (static_cast<uint32>(lRed) << 16) | (static_cast<uint32>(lGreen) << 8) | static_cast<uint32>(lBlue);
#endif
}

// 0x0013b40c: ZPrimControlBase::ColorIUTOFV (276 bytes)
void ZPrimControlBase::ColorIUTOFV(float *pDst, const uint32 *pSrc) const {
    uint32 lColor = *pSrc;
    pDst[0] = static_cast<float>((lColor >> 16) & 0xff) / 255.0f;
    pDst[1] = static_cast<float>((lColor >> 8) & 0xff) / 255.0f;
    pDst[2] = static_cast<float>(lColor & 0xff) / 255.0f;
    pDst[3] = static_cast<float>((lColor >> 24) & 0xff) / 255.0f;
}

// 0x0013b520: ZPrimControlBase::ColorUTOFV (276 bytes)
void ZPrimControlBase::ColorUTOFV(float *pDst, const uint32 *pSrc) const {
    uint32 lColor = *pSrc;
    pDst[0] = static_cast<float>((lColor >> 16) & 0xff) / 255.0f;
    pDst[1] = static_cast<float>((lColor >> 8) & 0xff) / 255.0f;
    pDst[2] = static_cast<float>(lColor & 0xff) / 255.0f;
    pDst[3] = static_cast<float>((lColor >> 24) & 0xff) / 255.0f;
}

// 0x0013b634: ZPrimControlBase::GetLightIntensity (216 bytes)
float ZPrimControlBase::GetLightIntensity(const uint32 lPrim, const float fDistance) const {
    const SPrimLight *pLight = static_cast<const SPrimLight *>(GetPrimData(lPrim));
    float fIntensity;
    switch (pLight->lLightType) {
    case LIGHTTYPE_ENVIRONMENT:
    case LIGHTTYPE_ENVIRONMENT_DIRECTIONAL:
        fIntensity = pLight->fMultiplier;
        break;
    case LIGHTTYPE_OMNI: {
        const SPrimLightOmni *pRangeLight = static_cast<const SPrimLightOmni *>(pLight);
        fIntensity = (pRangeLight->fFarRange - fDistance) * pRangeLight->fInverseFarMinusNear;
        fIntensity = fIntensity >= 0.0f ? ZMIN(fIntensity, 1.0f) : 0.0f;
        fIntensity *= pLight->fMultiplier;
        break;
    }
    case LIGHTTYPE_SPOT: {
        const SPrimLightOmni *pRangeLight = static_cast<const SPrimLightOmni *>(pLight);
        fIntensity = (pRangeLight->fFarRange - fDistance) * pRangeLight->fInverseFarMinusNear;
        fIntensity = fIntensity >= 0.0f ? ZMIN(fIntensity, 1.0f) : 0.0f;
        fIntensity *= pLight->fMultiplier;
        break;
    }
    case LIGHTTYPE_SPOTSQUARE: {
        const SPrimLightSpotSquare *pRangeLight = static_cast<const SPrimLightSpotSquare *>(pLight);
        fIntensity = (pRangeLight->fFarRange - fDistance) * pRangeLight->fInverseFarMinusNear;
        fIntensity = fIntensity >= 0.0f ? ZMIN(fIntensity, 1.0f) : 0.0f;
        fIntensity *= pLight->fMultiplier;
        break;
    }
    }
    uint32 lDiffuseIntensity = ((pLight->lDiffuseColor >> 16) & 0xff) + ((pLight->lDiffuseColor >> 8) & 0xff) + (pLight->lDiffuseColor & 0xff);
    float fDiffuseIntensity = lDiffuseIntensity;
    return fDiffuseIntensity * fIntensity;
}

// 0x0013b70c: ZPrimControlBase::CombinePrimVariants (312 bytes)
uint32 ZPrimControlBase::CombinePrimVariants(const uint32 *aOriginalPrims, uint32 lOriginalPrimCount, const SPrimVariant *aVariants, uint32 lVariantCount) {
    if (lOriginalPrimCount == 0) {
        return 0;
    }
    uint32 lCombinedPrim = 0;
    if (lVariantCount != 0) {
        lCombinedPrim = CreateVariantPrim(&aVariants[lVariantCount - 1]);
    }
    for (int32 i = lVariantCount - 2; i >= 0; i--) {
        uint32 lVariantPrim = CreateVariantPrim(&aVariants[i]);
        AppendPrims(lVariantPrim, lCombinedPrim);
        lCombinedPrim = lVariantPrim;
    }
    for (int32 i = lOriginalPrimCount - 1; i >= 0; i--) {
        uint32 lOriginalPrim = aOriginalPrims[i];
        AppendPrims(lOriginalPrim, lCombinedPrim);
        lCombinedPrim = lOriginalPrim;
    }
    UpdateStripBounds(lCombinedPrim);
    return lCombinedPrim;
}

// 0x0013b844: ZPrimControlBase::CreateVariantPrim (40 bytes)
uint32 ZPrimControlBase::CreateVariantPrim(const SPrimVariant *pVariant) {
    return CopyPrim(pVariant->m_lPrim, 0);
}

// 0x0013b86c: ZPrimControlBase::AppendPrims (92 bytes)
void ZPrimControlBase::AppendPrims(uint32 lFirstPrim, uint32 lLastPrim) {
    if (lFirstPrim != 0) {
        SPrims *pPrim = const_cast<SPrims *>(static_cast<const SPrims *>(GetPrimData(lFirstPrim)));
        while (pPrim->lNextPrim != 0)
            pPrim = const_cast<SPrims *>(static_cast<const SPrims *>(GetPrimData(pPrim->lNextPrim)));
        pPrim->lNextPrim = lLastPrim;
    }
}

// 0x0013b8c8: ZPrimControlBase::UpdateStripBounds (232 bytes)
void ZPrimControlBase::UpdateStripBounds(uint32 lPrim) {
    if (lPrim != 0) {
        const SPrimObjectHeader *pObject = static_cast<const SPrimObjectHeader *>(GetPrimData(lPrim));
        SPrimObjectHeader *pBounds = const_cast<SPrimObjectHeader *>(static_cast<const SPrimObjectHeader *>(GetPrimData(pObject->lObjectTable)));
        uint32 lStrip = pObject->lNextPrim;
        while (lStrip != 0) {
            const SPrimDrawSetup *pStrip = static_cast<const SPrimDrawSetup *>(GetPrimData(lStrip));
            if (pStrip->lType < PRIMTYPE_SPRITES_ARRAY || pStrip->lType == PRIMTYPE_STRIPS_DOT3) {
                if (pStrip->lTempHeader != 0) {
                    const SPrimObjectHeader *pStripBounds = static_cast<const SPrimObjectHeader *>(GetPrimData(pStrip->lTempHeader));
                    vmax(pBounds->vMin, pStripBounds->vMin);
                    vmin(pBounds->vMax, pStripBounds->vMax);
                }
            }
            lStrip = pStrip->lNextPrim;
        }
    }
}

// 0x0013b9b0: ZPrimControlBase::SetPrimFrameNr (108 bytes)
void ZPrimControlBase::SetPrimFrameNr(const ZBaseGeom *pBaseGeom, float fFrameNr) {
    if (pBaseGeom->m_lDrawId) {
        ZOldDrawBase *pDrawBase = static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase());
        ZGeomDrawEntry *pEntry = static_cast<ZGeomDrawEntry *>(pDrawBase->GetDrawIdToPointer()[pBaseGeom->m_lDrawId & DRAW_ID_INDEX_MASK]);
        pEntry->m_fFrameNr = fFrameNr;
    }
}

// 0x0013ba1c: SSpriteArrayElementUV::ResetTextureCoordinates (32 bytes)
void SSpriteArrayElementUV::ResetTextureCoordinates() {
    u[0] = 0.0f;
    u[1] = 1.0f;
    v[0] = 1.0f;
    v[1] = 0.0f;
}

// 0x0013ba3c: SSpriteArrayElementRaw::ResetVerticies (92 bytes)
void SSpriteArrayElementRaw::ResetVerticies() {
    float *pTopLeft = vertex[0];
    float *pTopRight = vertex[1];
    float *pBottomRight = vertex[2];
    float *pBottomLeft = vertex[3];
    zmath::vset(pTopLeft, -0.5f, -0.5f, 0.0f);
    zmath::vset(pTopRight, 0.5f, -0.5f, 0.0f);
    zmath::vset(pBottomRight, 0.5f, 0.5f, 0.0f);
    zmath::vset(pBottomLeft, -0.5f, 0.5f, 0.0f);
}

// 0x0013ba98: SSpriteArrayElementRaw::ResetTextureCoordinates (48 bytes)
void SSpriteArrayElementRaw::ResetTextureCoordinates() {
    uv[0] = 0.0f;
    uv[1] = 1.0f;
    uv[2] = 1.0f;
    uv[3] = 1.0f;
    uv[4] = 1.0f;
    uv[5] = 0.0f;
    uv[6] = 0.0f;
    uv[7] = 0.0f;
}

// 0x0013bac8: SSpriteArrayElementRaw::VerticesAlignLeftBottom (80 bytes)
void SSpriteArrayElementRaw::VerticesAlignLeftBottom() {
    float *pTopLeft = vertex[0];
    float *pTopRight = vertex[1];
    float *pBottomRight = vertex[2];
    float *pBottomLeft = vertex[3];
    vsetzero(pTopLeft);
    zmath::vset(pTopRight, 1.0f, 0.0f, 0.0f);
    zmath::vset(pBottomRight, 1.0f, 1.0f, 0.0f);
    zmath::vset(pBottomLeft, 0.0f, 1.0f, 0.0f);
}

// 0x0013bb18: HasMoreDynamicPrimHandles (28 bytes)
static bool HasMoreDynamicPrimHandles() {
    return g_lPrimHandleToPointerFreeFront <= g_lPrimHandleToPointerFreeBack;
}

// 0x0013bb34: AvailableDynamicPrimSpace (24 bytes)
static int32 AvailableDynamicPrimSpace() {
    return g_pRenderDll->m_pCurrentPrimBufferBack - g_pRenderDll->m_pCurrentPrimBuffer;
}

// 0x0043b7e4: ZPrimControlBase::GetPrimInfoString (8 bytes)
void ZPrimControlBase::GetPrimInfoString(char *pInfo, uint32 lInfoMaxSize, uint32 lPrim) const {
    *pInfo = 0;
}

// 0x0043b7ec: ZPrimControlBase::IsRigidBones (8 bytes)
bool ZPrimControlBase::IsRigidBones(uint32 lPrim) const {
    return false;
}

// 0x0043b7f4: ZPrimControlBase::GetPrimSize (8 bytes)
uint32 ZPrimControlBase::GetPrimSize(const SPrims *pPrim) const {
    return 0;
}

// 0x0043b7fc: ZPrimControlBase::SetPrimExtraData (8 bytes)
void ZPrimControlBase::SetPrimExtraData(uint32 lPrim, uint32 lFlag, const void *pData, uint32 lCount) {}

// 0x0043b804: ZPrimControlBase::ExtraDataSupport (8 bytes)
bool ZPrimControlBase::ExtraDataSupport() { return true; }

// 0x0043b80c: ZPrimControlBase::GetInvertGlobalPrimBones (8 bytes)
const float *ZPrimControlBase::GetInvertGlobalPrimBones(uint32 lPrim) const {
    return 0;
}

// 0x0043b814: ZPrimControlBase::GetPrimTextureAnimData (8 bytes)
bool ZPrimControlBase::GetPrimTextureAnimData(uint32 lPrim, uint32 *pFrameCount) const {
    return false;
}

// 0x0043b81c: ZPrimControlBase::SetPrimTextureFrameNr (8 bytes)
void ZPrimControlBase::SetPrimTextureFrameNr(const ZBaseGeom *pBaseGeom, float fFrameNr) {}

// 0x0043b824: ZPrimControlBase::CopyPrimDrawMode (8 bytes)
void ZPrimControlBase::CopyPrimDrawMode(uint32 lDestPrim, uint32 lSourcePrim) {}

// 0x0043b82c: ZPrimControlBase::SetActiveNrTriangles (8 bytes)
void ZPrimControlBase::SetActiveNrTriangles(uint32 lPrim, uint32 lNrTriangles) {}

// 0x0043b834: ZPrimControlBase::GetActiveNrTriangles (8 bytes)
uint32 ZPrimControlBase::GetActiveNrTriangles(uint32 lPrim) { return 0; }

// 0x0043b83c: ZPrimControlBase::GetSizeOfLightOmni (8 bytes)
uint32 ZPrimControlBase::GetSizeOfLightOmni() const {
    return 44;
}

// 0x0043b844: ZPrimControlBase::GetSizeOfLightSpot (8 bytes)
uint32 ZPrimControlBase::GetSizeOfLightSpot() const {
    return 64;
}

// 0x0043b84c: ZPrimControlBase::GetSizeOfLightSpotSquare (8 bytes)
uint32 ZPrimControlBase::GetSizeOfLightSpotSquare() const {
    return 68;
}

// 0x0043b854: ZPrimControlBase::GetSizeOfLightEnvironment (8 bytes)
uint32 ZPrimControlBase::GetSizeOfLightEnvironment() {
    return 40;
}

