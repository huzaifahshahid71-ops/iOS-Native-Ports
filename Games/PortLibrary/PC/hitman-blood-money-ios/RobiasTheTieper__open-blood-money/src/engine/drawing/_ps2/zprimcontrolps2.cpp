#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/_ps2/packedstrip.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/debugbreak.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/zstdlib/zstring.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "openblood/crt.h"

// 0x00283f7c: ZPrimControlPS2::ZPrimControlPS2 (52 bytes)
ZPrimControlPS2::ZPrimControlPS2(bool bPackEnabled) : ZPrimControlBase(bPackEnabled) {}

// 0x00283fb0: ZPrimControlPS2::~ZPrimControlPS2 (36 bytes)
ZPrimControlPS2::~ZPrimControlPS2() {}

// 0x00284008: ZPrimControlPS2::IsVariantAvailable (160 bytes)
bool ZPrimControlPS2::IsVariantAvailable(uint32 lPrim, uint32 lVariantId) const {
    const SPrimBoneStripsPS2 *pPrim = static_cast<const SPrimBoneStripsPS2 *>(ResolvePrim(lPrim));
    if (pPrim->lType != PRIMTYPE_BONE_STRIPS)
        return false;
    if (pPrim->lVariantArray != 0) {
        const SPrimVariantArray *pVariants = reinterpret_cast<const SPrimVariantArray *>(ResolvePrim(pPrim->lVariantArray));
        if (lVariantId >= pPrim->lNumVariants)
            return false;
        uint32 lNumPrimsInVariant = pVariants[lVariantId].m_lNumPrimsInVariant;
        if (lNumPrimsInVariant != 0)
            return true;
    }
    return false;
}

// 0x002840a8: ZPrimControlPS2::GetNumVariants (84 bytes)
uint32 ZPrimControlPS2::GetNumVariants(uint32 lPrim) const {
    const SPrimBoneStripsPS2 *pPrim = static_cast<const SPrimBoneStripsPS2 *>(ResolvePrim(lPrim));
    if (pPrim->lType == PRIMTYPE_BONE_STRIPS && pPrim->lVariantArray != 0)
        return pPrim->lNumVariants;
    return 0;
}

// 0x002840fc: ZPrimControlPS2::GetPrimSize (152 bytes)
uint32 ZPrimControlPS2::GetPrimSize(const SPrims *pPrim) const {
    switch (pPrim->lType) {
    case PRIMTYPE_STRIPS:
        return sizeof(SPrimStripsPS2);
    case PRIMTYPE_BONE_STRIPS:
        return sizeof(SPrimBoneStripsPS2);
    case PRIMTYPE_SPLINES:
        return sizeof(SPrimSplinesPS2);
    case PRIMTYPE_STRIPS_DOT3:
        return sizeof(SPrimStripsDot3PS2);
    case PRIMTYPE_LIGHT:
        switch (static_cast<const SPrimLight *>(pPrim)->lLightType) {
        case LIGHTTYPE_OMNI:
            return sizeof(SPrimLightSpotPS2);
        case LIGHTTYPE_SPOTSQUARE:
            return sizeof(SPrimLightSpotSquarePS2);
        case LIGHTTYPE_SPOT:
        case LIGHTTYPE_ENVIRONMENT:
        case LIGHTTYPE_ENVIRONMENT_DIRECTIONAL:
            return sizeof(SPrimLightOmniPS2);
        default:
            ZDebugBreak();
        }
    default:
        ZDebugBreak();
    }
}

// 0x00284194: ZPrimControlPS2::CopySinglePrim (312 bytes)
uint32 ZPrimControlPS2::CopySinglePrim(uint32 lPrim, uint32 lFlags) {
    SPrims *pPrim = const_cast<SPrims *>(static_cast<const SPrims *>(GetPrimData(lPrim)));
    uint32 lNewPrim = AddPrimDataUnique(pPrim, GetPrimSize(pPrim), true);
    if (lFlags != 0) {
        if (lFlags == 1) {
            SPrimStripsPS2 *pNewPrim = const_cast<SPrimStripsPS2 *>(static_cast<const SPrimStripsPS2 *>(GetPrimData(lNewPrim)));
            if (pNewPrim->lType != PRIMTYPE_STRIPS)
                ZDebugBreak();
            ZPrimChunk *pPrimChunks = const_cast<ZPrimChunk *>(static_cast<const ZPrimChunk *>(GetPrimData(pNewPrim->lPrimChunks)));
            uint32 lDMASize = 0;
            for (uint32 i = 0; i != pNewPrim->lNrChunks; i++) {
                lDMASize += pPrimChunks->m_lDMAVertexSize;
                pPrimChunks++;
            }
            pNewPrim->lVertices = AddPrimDataUnique(GetPrimData(pNewPrim->lVertices), lDMASize * 0x10, true);
        }
    }
    return lNewPrim;
}

// 0x002842cc: ZPrimControlPS2::ModifyOmniLight (248 bytes)
void ZPrimControlPS2::ModifyOmniLight(SPrimLightOmni *pDst, const SPrimLightOmni *pSrc) {
    ZPrimControlBase::ModifyOmniLight(pDst, pSrc);
    SPrimLightOmniPS2 *pLight = static_cast<SPrimLightOmniPS2 *>(pDst);
    if (pLight->fMultiplier < 0.0f)
        pLight->fMultiplier = 0.0f;
    pLight->vTransferColor[0] = static_cast<float>((pLight->lDiffuseColor >> 16) & 0xff);
    pLight->vTransferColor[1] = static_cast<float>((pLight->lDiffuseColor >> 8) & 0xff);
    pLight->vTransferColor[2] = static_cast<float>(pLight->lDiffuseColor & 0xff);
    vscalar(pLight->vTransferColor, 0.5f);
    pLight->fLightConst1 = pLight->fFarRange * pLight->fInverseFarMinusNear;
}

// 0x002843c4: ZPrimControlPS2::ModifySpotLight (224 bytes)
void ZPrimControlPS2::ModifySpotLight(SPrimLightSpot *pDst, const SPrimLightSpot *pSrc) {
    ZPrimControlBase::ModifySpotLight(pDst, pSrc);
    SPrimLightSpotPS2 *pLight = static_cast<SPrimLightSpotPS2 *>(pDst);
    if (pLight->fMultiplier < 0.0f)
        pLight->fMultiplier = 0.0f;
    uint32 lColor = pLight->lDiffuseColor;
    int32 lFallOff = static_cast<int32>((pLight->fCosFallOff - 0.5f) * 255.0f);
    uint32 lHalfRed = ((lColor >> 16) >> 1) & 0x7f;
    uint32 lHalfGreen = ((lColor >> 8) >> 1) & 0x7f;
    uint32 lHalfBlue = (lColor >> 1) & 0x7f;
    pLight->lTransferColorAndFallOff = (lFallOff << 24) | (lHalfBlue << 16) | (lHalfGreen << 8) | lHalfRed;
    pLight->fScale = 1.0f / (pLight->fFarRange - pLight->fNearRange);
    pLight->fLightConst1 = pLight->fFarRange * pLight->fScale;
    pLight->fLightConst2 = 1.0f / (pLight->fCosHotSpot - pLight->fCosFallOff);
}

// 0x002844a4: ZPrimControlPS2::ModifySpotLightSquare (280 bytes)
void ZPrimControlPS2::ModifySpotLightSquare(SPrimLightSpotSquare *pDst, const SPrimLightSpotSquare *pSrc) {
    ZPrimControlBase::ModifySpotLightSquare(pDst, pSrc);
    SPrimLightSpotSquarePS2 *pLight = static_cast<SPrimLightSpotSquarePS2 *>(pDst);
    if (pLight->fMultiplier < 0.0f)
        pLight->fMultiplier = 0.0f;
    pLight->vColor[0] = static_cast<float>((pLight->lDiffuseColor >> 16) & 0xff);
    pLight->vColor[1] = static_cast<float>((pLight->lDiffuseColor >> 8) & 0xff);
    pLight->vColor[2] = static_cast<float>(pLight->lDiffuseColor & 0xff);
    vscalar(pLight->vColor, 0.5f);
    pLight->fScale = 1.0f / (pLight->fFarRange - pLight->fNearRange);
    pLight->fLightConst1 = pLight->fFarRange * pLight->fScale;
}

// 0x002845bc: ZPrimControlPS2::ModifyEnvironmentLight (388 bytes)
void ZPrimControlPS2::ModifyEnvironmentLight(SPrimLightEnvironment *pDst, const SPrimLightEnvironment *pSrc) {
    ZPrimControlBase::ModifyEnvironmentLight(pDst, pSrc);
    SPrimLightEnvironmentPS2 *pLight = static_cast<SPrimLightEnvironmentPS2 *>(pDst);
    pLight->vAmbientColor[0] = static_cast<float>((pLight->lDiffuseColorBack >> 16) & 0xff);
    pLight->vAmbientColor[1] = static_cast<float>((pLight->lDiffuseColorBack >> 8) & 0xff);
    pLight->vAmbientColor[2] = static_cast<float>(pLight->lDiffuseColorBack & 0xff);
    pLight->vDirectionColor[0] = static_cast<float>((pLight->lDiffuseColor >> 16) & 0xff);
    pLight->vDirectionColor[1] = static_cast<float>((pLight->lDiffuseColor >> 8) & 0xff);
    pLight->vDirectionColor[2] = static_cast<float>(pLight->lDiffuseColor & 0xff);
    vscalar(pLight->vAmbientColor, 0.5f);
    vscalar(pLight->vDirectionColor, 0.5f);
}

// 0x00284740: ZPrimControlPS2::GetPrimInfoString (628 bytes)
void ZPrimControlPS2::GetPrimInfoString(char *pInfo, uint32 lInfoMaxSize, uint32 lPrim) const {
    char buf[2048];
    *pInfo = 0;
    SPrimStripsPS2 *pStrips = static_cast<SPrimStripsPS2 *>(const_cast<void *>(GetPrimData(lPrim)));
    buf[0] = 0;
    switch (pStrips->lType) {
    case PRIMTYPE_STRIPS:
        g_pSysInterface->BeforeFormat()->SPrintF(buf, "Chunks %d\nStrips %d\n", pStrips->lNrChunks, pStrips->lNrStrips);
        break;
    case PRIMTYPE_BONE_STRIPS: {
        g_pSysInterface->BeforeFormat()->SPrintF(buf, "Bones %d\nChunks %d\nStrips %d\nEntries %d\n",
            static_cast<SPrimBoneStripsPS2 *>(pStrips)->lTotalNumBones, pStrips->lNrChunks, pStrips->lNrStrips, pStrips->lNrEntries);
        char *pCurBuf = buf + strlen(buf);
        uint32 lTempPrim = lPrim;
        while (lTempPrim != 0) {
            SPrimBoneStripsPS2 *pBoneStrips1 = static_cast<SPrimBoneStripsPS2 *>(const_cast<void *>(GetPrimData(lTempPrim)));
            if (pBoneStrips1->lType == PRIMTYPE_BONE_STRIPS) {
                ZTexturePS2 *pTexture = static_cast<ZTexturePS2 *>(g_pRenderDll->GetTexture(pBoneStrips1->lTextureId));
                if (pTexture != 0) {
                    MYSTR Name;
                    Name = MYSTR(pTexture->Name());
                    if (strrchr(Name, '#') != 0)
                        *strrchr(Name, '#') = 0;
                    g_pSysInterface->BeforeFormat()->SPrintF(pCurBuf, "Tex %s\n(%d,%d) mem %d\n",
                        static_cast<char *>(Name), pTexture->GetSizeX(), pTexture->GetSizeY(), pTexture->GetDataSize());
                    pCurBuf += strlen(pCurBuf);
                }
            }
            lTempPrim = pBoneStrips1->lNextPrim;
        }
        break;
    }
    default:
        ZDebugBreak();
        break;
    }
    strncpy(pInfo, buf, lInfoMaxSize);
    if (strlen(buf) >= lInfoMaxSize)
        pInfo[lInfoMaxSize - 1] = 0;
}

// 0x002849b4: ZPrimControlPS2::GetLocalPrimBonesQuats (64 bytes)
const float *ZPrimControlPS2::GetLocalPrimBonesQuats(uint32 lPrim) {
    return static_cast<const float *>(GetPrimData(static_cast<const SPrimBoneStripsPS2 *>(GetPrimData(lPrim))->lLocalBonesQuats));
}

// 0x002849f4: ZPrimControlPS2::GetLocalPrimBones (64 bytes)
const float *ZPrimControlPS2::GetLocalPrimBones(uint32 lPrim) {
    return static_cast<const float *>(GetPrimData(static_cast<const SPrimBoneStripsPS2 *>(GetPrimData(lPrim))->lLocalBones));
}

// 0x00284a34: ZPrimControlPS2::GetGlobalPrimBones (64 bytes)
const float *ZPrimControlPS2::GetGlobalPrimBones(uint32 lPrim) {
    return static_cast<const float *>(GetPrimData(static_cast<const SPrimBoneStripsPS2 *>(GetPrimData(lPrim))->lGlobalBones));
}

// 0x00284a74: ZPrimControlPS2::GetInvertGlobalPrimBones (64 bytes)
const float *ZPrimControlPS2::GetInvertGlobalPrimBones(uint32 lPrim) const {
    return static_cast<const float *>(GetPrimData(static_cast<const SPrimBoneStripsPS2 *>(GetPrimData(lPrim))->lInvertGlobalBones));
}

// 0x00284ab4: ZPrimControlPS2::GetConvBones (64 bytes)
const float *ZPrimControlPS2::GetConvBones(uint32 lPrim) const {
    return static_cast<const float *>(GetPrimData(static_cast<const SPrimBoneStripsPS2 *>(GetPrimData(lPrim))->lConvBones));
}

// 0x00284af4: ZPrimControlPS2::GetBoneDefinitions (64 bytes)
const SBoneDefinition *ZPrimControlPS2::GetBoneDefinitions(uint32 lPrim) {
    return static_cast<const SBoneDefinition *>(GetPrimData(static_cast<const SPrimBoneStripsPS2 *>(GetPrimData(lPrim))->lBoneDefinitions));
}

// 0x00284b34: ZPrimControlPS2::GetBoneConstraints (104 bytes)
const ZBoneConstraintsHeader *ZPrimControlPS2::GetBoneConstraints(uint32 lPrim) {
    const SPrimDrawSetup *pPrim = static_cast<const SPrimDrawSetup *>(GetPrimData(lPrim));
    const SPrimHeaderStripBones *pHeader = reinterpret_cast<const SPrimHeaderStripBones *>(ResolvePrim(pPrim->lTempHeader));
    return static_cast<const ZBoneConstraintsHeader *>(GetPrimData(pHeader->lBoneConstraintsHeader));
}

// 0x00284b9c: ZPrimControlPS2::GetBoneIdToIndexLookup (64 bytes)
const uint8 *ZPrimControlPS2::GetBoneIdToIndexLookup(uint32 lPrim) {
    return static_cast<const uint8 *>(GetPrimData(static_cast<const SPrimBoneStripsPS2 *>(GetPrimData(lPrim))->lBoneIdToIndexLookup));
}

// 0x00284bdc: ZPrimControlPS2::GetNrBones (40 bytes)
uint32 ZPrimControlPS2::GetNrBones(uint32 lPrim) {
    return static_cast<const SPrimBoneStripsPS2 *>(GetPrimData(lPrim))->lTotalNumBones;
}

// 0x00284c04: ZPrimControlPS2::ModifyAmbientColor (8 bytes)
void ZPrimControlPS2::ModifyAmbientColor(const uint32 lPrim, const uint32 lAmbientColor) {}

// 0x00284c0c: ZPrimControlPS2::GetPrimVertAnim (176 bytes)
bool ZPrimControlPS2::GetPrimVertAnim(uint32 lPrim, uint32 *pFrameStart, uint32 *pFrameStep, uint32 *pNrKeys) {
    const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(GetPrimData(lPrim));
    bool bAnimated = false;
    if (pStrips) {
        if (pStrips->lType == PRIMTYPE_STRIPS) {
            if (pStrips->lKeys != 0) {
                const SPrimKeyHeader *pKeys = static_cast<const SPrimKeyHeader *>(GetPrimData(pStrips->lKeys));
                *pFrameStart = pKeys->lFrameStart;
                *pFrameStep = pKeys->lFrameStep;
                *pNrKeys = pKeys->lNrKeys;
            } else {
                *pFrameStart = 0;
                *pFrameStep = 0;
                *pNrKeys = 1;
            }
            bAnimated = true;
        }
    }
    return bAnimated;
}

// 0x00284cbc: ZPrimControlPS2::GetPrimSplineVertices (64 bytes)
const endian_float *ZPrimControlPS2::GetPrimSplineVertices(uint32 lPrim) {
    return static_cast<const endian_float *>(GetPrimData(static_cast<const SPrimSplinesPS2 *>(GetPrimData(lPrim))->lSplineVertices));
}

// 0x00284cfc: ZPrimControlPS2::GetPrimSplineIndices (64 bytes)
const endian_uint32 *ZPrimControlPS2::GetPrimSplineIndices(uint32 lPrim) {
    return static_cast<const endian_uint32 *>(GetPrimData(static_cast<const SPrimSplinesPS2 *>(GetPrimData(lPrim))->lSplineIndices));
}

// 0x00284d3c: ZPrimControlPS2::GetVerticesXYZ (200 bytes)
uint32 ZPrimControlPS2::GetVerticesXYZ(uint32 lPrim, float *pVertices, uint32 lNrVertices) {
    const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(GetPrimData(lPrim));
    float *pBuffer = static_cast<float *>(__builtin_alloca(pStrips->lNrEntries * 4 * sizeof(float)));
    UnpackVertices(pBuffer, pStrips);
    float *pStripVertices = pBuffer;
    lNrVertices = pStrips->lNrEntries < lNrVertices ? pStrips->lNrEntries : lNrVertices;
    for (uint32 i = 0; i != lNrVertices; i++) {
        v3copy(pVertices, pStripVertices);
        pStripVertices += 4;
        pVertices += 3;
    }
    return lNrVertices;
}

// 0x00284e04: ZPrimControlPS2::GetPrimVertices (12 bytes)
uint32 ZPrimControlPS2::GetPrimVertices(uint32 lPrim, float *pVertices, uint32 lNrVertices) {
    ZDebugBreak();
    return 0;
}

// 0x00284e10: ZPrimControlPS2::UnpackVertices (580 bytes)
uint32 ZPrimControlPS2::UnpackVertices(float *pUnpackedVertices, const SPrimStripsPS2 *pStrips) const {
    char *pPackedVertices = static_cast<char *>(const_cast<void *>(GetPrimData(pStrips->lVertices)));
    ZPrimChunk *pPrimChunks = static_cast<ZPrimChunk *>(const_cast<void *>(GetPrimData(pStrips->lPrimChunks)));
    float *pCurrentVertices = pUnpackedVertices;
    uint32 lDMASize = 0;
    for (uint32 a = 0; a != pStrips->lNrChunks; a++) {
        int32 lElems = pPrimChunks->m_lNrElems;
        int32 lCurrentDelta[4];
        float fScale = pPrimChunks->m_fVertexScale;
        uint32 lPackBits = 8;
        uint64 lStart = lElems + 3;
        int32 *pDMAVertices = reinterpret_cast<int32 *>(pPackedVertices + lDMASize);
        const SPackedStreamHeader *pVertexHeader = reinterpret_cast<const SPackedStreamHeader *>(pDMAVertices);
        lCurrentDelta[0] = pVertexHeader->initial.x;
        lCurrentDelta[1] = pVertexHeader->initial.y;
        lCurrentDelta[2] = pVertexHeader->initial.z;
        lCurrentDelta[3] = pVertexHeader->initial.w;
        if (pVertexHeader->lUnpackCode == (static_cast<uint64>((lElems << 16) | VIFCODE_UNPACK_V4_8) | lStart | VIFCODE_UNPACK_FLG)) {
            lPackBits = 8;
        } else if (pVertexHeader->lUnpackCode == (static_cast<uint64>((lElems << 16) | VIFCODE_UNPACK_V4_16) | lStart | VIFCODE_UNPACK_FLG)) {
            lPackBits = 16;
        } else {
            ZDebugBreak();
        }
        pDMAVertices += sizeof(SPackedStreamHeader) / sizeof(*pDMAVertices);
        for (int32 e = 0; e != lElems; e++) {
            int32 lDeltaX;
            int32 lDeltaY;
            int32 lDeltaZ;
            int32 lDeltaW;
            if (lPackBits == 8) {
                SPackedStripDelta8 *pDelta = reinterpret_cast<SPackedStripDelta8 *>(pDMAVertices);
                lDeltaX = pDelta->x;
                lDeltaY = pDelta->y;
                lDeltaZ = pDelta->z;
                lDeltaW = pDelta->w;
                pDMAVertices += sizeof(*pDelta) / sizeof(*pDMAVertices);
            } else if (lPackBits == 16) {
                SPackedStripDelta16 *pDelta = reinterpret_cast<SPackedStripDelta16 *>(pDMAVertices);
                lDeltaX = pDelta->x;
                lDeltaY = pDelta->y;
                lDeltaZ = pDelta->z;
                lDeltaW = pDelta->w;
                pDMAVertices += sizeof(*pDelta) / sizeof(*pDMAVertices);
            } else {
                ZDebugBreak();
            }
            lCurrentDelta[0] += lDeltaX;
            lCurrentDelta[1] += lDeltaY;
            lCurrentDelta[2] += lDeltaZ;
            lCurrentDelta[3] += lDeltaW;
            float fVertexX = static_cast<float>(lCurrentDelta[0]) * fScale;
            float fVertexY = static_cast<float>(lCurrentDelta[1]) * fScale;
            float fVertexZ = static_cast<float>(lCurrentDelta[2]) * fScale;
            float fNormalZ = static_cast<float>(lCurrentDelta[3]) / 63.0f;
            pCurrentVertices[0] = fVertexX;
            pCurrentVertices[1] = fVertexY;
            pCurrentVertices[2] = fVertexZ;
            pCurrentVertices[3] = fNormalZ;
            pCurrentVertices += 4;
        }
        lDMASize = reinterpret_cast<char *>(pDMAVertices) - pPackedVertices;
        lDMASize = (lDMASize + 0xf) & ~0xf;
        pPrimChunks++;
    }
    return (pCurrentVertices - pUnpackedVertices) >> 2;
}

// 0x00285054: ZPrimControlPS2::UnpackKeyVertices (736 bytes)
uint32 ZPrimControlPS2::UnpackKeyVertices(float *pUnpackedVertices, const SPrimStripsPS2 *pStrips) const {
    if (pStrips->lKeys) {
        SPrimKeyHeader *pPrimKeys = static_cast<SPrimKeyHeader *>(const_cast<void *>(GetPrimData(pStrips->lKeys)));
        uint32 lNrKeys = pPrimKeys->lNrKeys;
        bool bIsBones = pStrips->lType == PRIMTYPE_BONE_STRIPS;
        float *pCurrentVertices = pUnpackedVertices;
        SPrimKey *pPrimKey = reinterpret_cast<SPrimKey *>(pPrimKeys + 1);
        for (uint32 lKey = 0; lKey < lNrKeys; lKey++) {
            char *pPackedVertices = static_cast<char *>(const_cast<void *>(GetPrimData(pPrimKey->lVertices)));
            ZPrimChunk *pPrimChunks = static_cast<ZPrimChunk *>(const_cast<void *>(GetPrimData(pStrips->lPrimChunks)));
            uint32 lDMASize = 0;
            for (uint32 a = 0; a != pStrips->lNrChunks; a++) {
                int32 lElems = pPrimChunks->m_lNrElems;
                int32 lCurrentDelta[4];
                float fScale = pPrimChunks->m_fVertexScale;
                uint32 lPackBits = 8;
                uint64 lStart = lElems + 3;
                if (bIsBones)
                    lStart = 0x5d;
                int32 *pDMAVertices = reinterpret_cast<int32 *>(pPackedVertices + lDMASize);
                const SPackedStreamHeader *pVertexHeader = reinterpret_cast<const SPackedStreamHeader *>(pDMAVertices);
                lCurrentDelta[0] = pVertexHeader->initial.x;
                lCurrentDelta[1] = pVertexHeader->initial.y;
                lCurrentDelta[2] = pVertexHeader->initial.z;
                lCurrentDelta[3] = pVertexHeader->initial.w;
                if (pVertexHeader->lUnpackCode == (static_cast<uint64>((lElems << 16) | VIFCODE_UNPACK_V4_8) | lStart | VIFCODE_UNPACK_FLG)) {
                    lPackBits = 8;
                } else if (pVertexHeader->lUnpackCode == (static_cast<uint64>((lElems << 16) | VIFCODE_UNPACK_V4_16) | lStart | VIFCODE_UNPACK_FLG)) {
                    lPackBits = 16;
                } else {
                    ZDebugBreak();
                }
                pDMAVertices += sizeof(SPackedStreamHeader) / sizeof(*pDMAVertices);
                for (int32 e = 0; e != lElems; e++) {
                    int32 lDeltaX;
                    int32 lDeltaY;
                    int32 lDeltaZ;
                    int32 lDeltaW;
                    if (lPackBits == 8) {
                        SPackedStripDelta8 *pDelta = reinterpret_cast<SPackedStripDelta8 *>(pDMAVertices);
                        lDeltaX = pDelta->x;
                        lDeltaY = pDelta->y;
                        lDeltaZ = pDelta->z;
                        lDeltaW = pDelta->w;
                        pDMAVertices += sizeof(*pDelta) / sizeof(*pDMAVertices);
                    } else if (lPackBits == 16) {
                        SPackedStripDelta16 *pDelta = reinterpret_cast<SPackedStripDelta16 *>(pDMAVertices);
                        lDeltaX = pDelta->x;
                        lDeltaY = pDelta->y;
                        lDeltaZ = pDelta->z;
                        lDeltaW = pDelta->w;
                        pDMAVertices += sizeof(*pDelta) / sizeof(*pDMAVertices);
                    } else {
                        ZDebugBreak();
                    }
                    lCurrentDelta[0] += lDeltaX;
                    lCurrentDelta[1] += lDeltaY;
                    lCurrentDelta[2] += lDeltaZ;
                    lCurrentDelta[3] += lDeltaW;
                    float fVertexX = static_cast<float>(lCurrentDelta[0]) * fScale;
                    float fVertexY = static_cast<float>(lCurrentDelta[1]) * fScale;
                    float fVertexZ = static_cast<float>(lCurrentDelta[2]) * fScale;
                    float fNormalZ = static_cast<float>(lCurrentDelta[3]) / 63.0f;
                    pCurrentVertices[0] = fVertexX;
                    pCurrentVertices[1] = fVertexY;
                    pCurrentVertices[2] = fVertexZ;
                    pCurrentVertices[3] = fNormalZ;
                    pCurrentVertices += 4;
                }
                lDMASize = reinterpret_cast<char *>(pDMAVertices) - pPackedVertices;
                lDMASize = (lDMASize + 0xf) & ~0xf;
                pPrimChunks = bIsBones ? static_cast<ZPrimChunk *>(static_cast<ZPrimChunkBones *>(pPrimChunks) + 1) : pPrimChunks + 1;
            }
            pPrimKey++;
        }
        return (pCurrentVertices - pUnpackedVertices) >> 2;
    }
    return UnpackVertices(pUnpackedVertices, pStrips);
}

// 0x00285334: ZPrimControlPS2::SetActiveNrTriangles (60 bytes)
void ZPrimControlPS2::SetActiveNrTriangles(uint32 lPrim, uint32 lNrTriangles) {
    SPrimStrips *pStrips = const_cast<SPrimStrips *>(static_cast<const SPrimStrips *>(GetPrimData(lPrim)));
    pStrips->lNrStrips = lNrTriangles;
    pStrips->lNrEntries = lNrTriangles * 3;
}

// 0x00285370: ZPrimControlPS2::GetActiveNrTriangles (40 bytes)
uint32 ZPrimControlPS2::GetActiveNrTriangles(uint32 lPrim) {
    return static_cast<const SPrimStrips *>(GetPrimData(lPrim))->lNrStrips;
}

// 0x00285398: ZPrimControlPS2::CopyPrimDrawMode (104 bytes)
void ZPrimControlPS2::CopyPrimDrawMode(uint32 lDestPrim, uint32 lSourcePrim) {
    SPrimDrawSetup *pDest = const_cast<SPrimDrawSetup *>(static_cast<const SPrimDrawSetup *>(GetPrimData(lDestPrim)));
    const SPrimDrawSetup *pSource = static_cast<const SPrimDrawSetup *>(GetPrimData(lSourcePrim));
    pDest->lDrawMode = pSource->lDrawMode;
    pDest->lTextureId = pSource->lTextureId;
}

// 0x00285400: ZPrimControlPS2::SetSubPrimOnTop (196 bytes)
void ZPrimControlPS2::SetSubPrimOnTop(uint32 lPrim, uint32 lSubPrim) {
    uint32 lBias = 0;
    uint32 lZOffset = 0;
    while (lPrim != 0) {
        SPrimStripsPS2 *pStrips = static_cast<SPrimStripsPS2 *>(const_cast<void *>(GetPrimData(lPrim)));
        if (pStrips->lType == PRIMTYPE_STRIPS) {
            if (lBias < pStrips->lBias)
                lBias = pStrips->lBias;
            if (lZOffset < pStrips->lZOffset)
                lZOffset = pStrips->lZOffset;
        }
        lPrim = pStrips->lNextPrim;
    }
    lBias++;
    SPrimStripsPS2 *pStrips = static_cast<SPrimStripsPS2 *>(const_cast<void *>(GetPrimData(lSubPrim)));
    if (pStrips->lType == PRIMTYPE_STRIPS) {
        if (lBias >= 0x100)
            lBias = 0xff;
        pStrips->lBias = lBias;
        pStrips->lZOffset = lZOffset;
    }
}

// 0x002854c4: ZPrimControlPS2::IsRigidBones (68 bytes)
bool ZPrimControlPS2::IsRigidBones(uint32 lPrim) const {
    const SPrims *pPrim = static_cast<const SPrims *>(GetPrimData(lPrim));
    if (pPrim != 0 && pPrim->lPackType == PRIMPACK_RIGID_BONE)
        return true;
    return false;
}

// 0x00285508: ZPrimControlPS2::HasKeys (68 bytes)
bool ZPrimControlPS2::HasKeys(uint32 lPrim) {
    const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(GetPrimData(lPrim));
    if (pStrips->lType == PRIMTYPE_STRIPS && pStrips->lKeys != 0)
        return true;
    return false;
}

// 0x0028554c: ZPrimControlPS2::GetNumEntries (188 bytes)
uint32 ZPrimControlPS2::GetNumEntries(uint32 lPrim, uint32 lFlag) {
    const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(GetPrimData(lPrim));
    if (pStrips->lType == PRIMTYPE_STRIPS) {
        switch (lFlag) {
        case PRIMDATA_STRIPS: {
            uint32 lNrEntries = pStrips->lNrStrips + 1;
            return lNrEntries + pStrips->lNrEntries;
        }
        case PRIMDATA_VERTICES:
        case PRIMDATA_COLORS:
        case PRIMDATA_NORMALS:
        case PRIMDATA_UVS:
            if (pStrips->lKeys) {
                const SPrimKeyHeader *pPrimKeys = static_cast<const SPrimKeyHeader *>(GetPrimData(pStrips->lKeys));
                return static_cast<uint32>(pStrips->lNrEntries) * pPrimKeys->lNrKeys;
            }
            return pStrips->lNrEntries;
        default:
            ZDebugBreak();
        }
    }
    return 0;
}

// 0x00285608: ZPrimControlPS2::SetPrimExtraData (1764 bytes)
void ZPrimControlPS2::SetPrimExtraData(uint32 lPrim, uint32 lFlag, const void *pData, uint32 lCount) {
    SPrimStripsPS2 *pPrim;
    int32 lCurrentDelta[4];
    ZPrimChunk *pPrimChunks;
    uint32 lPackBits;

    if (lPrim == 0)
        ZDebugBreak();
    pPrim = static_cast<SPrimStripsPS2 *>(const_cast<void *>(GetPrimData(lPrim)));
    if (pPrim->lType != PRIMTYPE_STRIPS)
        return;
    pPrimChunks = static_cast<ZPrimChunk *>(const_cast<void *>(GetPrimData(pPrim->lPrimChunks)));
    lPackBits = 0;
    switch (lFlag) {
    case PRIMDATA_COLORS: {
        if (static_cast<int32>(pPrim->lColors) < 0)
            ZDebugBreak();
        uint32 *pColors = static_cast<uint32 *>(const_cast<void *>(GetPrimData(pPrim->lColors)));
        uint32 *pNewColors = static_cast<uint32 *>(const_cast<void *>(pData));
        for (uint32 a = 0; a != pPrim->lNrChunks; a++) {
            int32 lElems = pPrimChunks->m_lNrElems;
            for (uint32 b = 0; b != lElems; b++) {
                *pColors = *pNewColors;
                pNewColors++;
                if (--lCount == 0)
                    return;
                pColors++;
            }
            pPrimChunks++;
        }
        break;
    }
    case PRIMDATA_NORMALS: {
        char *pPackedUVCds = static_cast<char *>(const_cast<void *>(GetPrimData(pPrim->lUVCds)));
        char *pPackedVertices = static_cast<char *>(const_cast<void *>(GetPrimData(pPrim->lVertices)));
        uint32 lPackBitsUV = 0;
        const float *pNormals = static_cast<const float *>(pData);
        for (uint32 a = 0; a != pPrim->lNrChunks; a++) {
            int32 lElems = pPrimChunks->m_lNrElems;
            int32 *pDMAUVCds = reinterpret_cast<int32 *>(pPackedUVCds);
            int32 *pDMAVertices = reinterpret_cast<int32 *>(pPackedVertices);
            for (uint32 b = 0; b != lElems; b++) {
                int32 lNormalX = static_cast<int32>(pNormals[0] * 63.0f);
                int32 lNormalY = static_cast<int32>(pNormals[1] * 63.0f);
                int32 lNormalZ = static_cast<int32>(pNormals[2] * 63.0f);
                if (b == 0) {
                    lCurrentDelta[0] = lNormalX;
                    lCurrentDelta[1] = lNormalY;
                    lCurrentDelta[2] = lNormalZ;
                    pDMAUVCds[2] = lCurrentDelta[0];
                    pDMAUVCds[3] = lCurrentDelta[1];
                    pDMAVertices[3] = lCurrentDelta[2];
                    if (pDMAUVCds[7] == static_cast<uint64>((lElems << 16) | (lElems + 4) | VIFCODE_UNPACK_V4_8 | VIFCODE_UNPACK_FLG)) {
                        pDMAUVCds += 9;
                        lPackBitsUV = 8;
                    } else {
                        pDMAUVCds += 10;
                        lPackBitsUV = 16;
                    }
                    if (pDMAVertices[7] == static_cast<uint64>((lElems << 16) | (lElems + 3) | VIFCODE_UNPACK_V4_8 | VIFCODE_UNPACK_FLG)) {
                        pDMAVertices += 9;
                        lPackBits = 8;
                    } else {
                        pDMAVertices += 10;
                        lPackBits = 16;
                    }
                } else {
                    int32 lDeltaX = lNormalX - lCurrentDelta[0];
                    int32 lDeltaY = lNormalY - lCurrentDelta[1];
                    int32 lDeltaZ = lNormalZ - lCurrentDelta[2];
                    if (lPackBitsUV == 8) {
                        reinterpret_cast<int8 *>(pDMAUVCds)[2] = lDeltaX;
                        reinterpret_cast<int8 *>(pDMAUVCds)[3] = lDeltaY;
                        pDMAUVCds++;
                    } else {
                        reinterpret_cast<int16 *>(pDMAUVCds)[2] = lDeltaX;
                        reinterpret_cast<int16 *>(pDMAUVCds)[3] = lDeltaY;
                        pDMAUVCds += 2;
                    }
                    if (lPackBits == 8) {
                        reinterpret_cast<int8 *>(pDMAVertices)[3] = lDeltaZ;
                        pDMAVertices++;
                    } else {
                        reinterpret_cast<int16 *>(pDMAVertices)[3] = lDeltaZ;
                        pDMAVertices += 2;
                    }
                    lCurrentDelta[0] += lDeltaX;
                    lCurrentDelta[1] += lDeltaY;
                    lCurrentDelta[2] += lDeltaZ;
                }
                if (--lCount == 0)
                    return;
                pNormals += 3;
            }
            pPackedVertices += pPrimChunks->m_lDMAVertexSize << 4;
            pPackedUVCds += pPrimChunks->m_lDMAUVSize << 4;
            pPrimChunks++;
        }
        break;
    }
    case PRIMDATA_UVS: {
        char *pPackedUVCds = static_cast<char *>(const_cast<void *>(GetPrimData(pPrim->lUVCds)));
        const float *pUVCds = static_cast<const float *>(pData);
        float fScale = 1.0f / pPrim->fUVScale;
        for (uint32 a = 0; a != pPrim->lNrChunks; a++) {
            int32 lElems = pPrimChunks->m_lNrElems;
            int32 *pDMAUVCds = reinterpret_cast<int32 *>(pPackedUVCds);
            for (uint32 b = 0; b != lElems; b++) {
                float fVertexU = pUVCds[0];
                float fVertexV = pUVCds[1];
                fVertexU = fVertexU > 20.0f ? 20.0f : fVertexU;
                fVertexU = fVertexU < -20.0f ? -20.0f : fVertexU;
                fVertexV = fVertexV > 20.0f ? 20.0f : fVertexV;
                fVertexV = fVertexV < -20.0f ? -20.0f : fVertexV;
                fVertexU = fVertexU * fScale;
                fVertexV = fVertexV * fScale;
                if (fVertexU > 0.0f)
                    fVertexU += 0.5f;
                else if (fVertexU < 0.0f)
                    fVertexU -= 0.5f;
                if (fVertexV > 0.0f)
                    fVertexV += 0.5f;
                else if (fVertexV < 0.0f)
                    fVertexV -= 0.5f;
                int32 lVertexU = static_cast<int32>(fVertexU);
                int32 lVertexV = static_cast<int32>(fVertexV);
                if (b == 0) {
                    lCurrentDelta[0] = lVertexU;
                    lCurrentDelta[1] = lVertexV;
                    SPackedStreamHeader *pUVHeader = reinterpret_cast<SPackedStreamHeader *>(pDMAUVCds);
                    pUVHeader->initial.x = lCurrentDelta[0];
                    pUVHeader->initial.y = lCurrentDelta[1];
                    if (pUVHeader->lUnpackCode == static_cast<uint64>((lElems << 16) | (lElems + 4) | VIFCODE_UNPACK_V4_8 | VIFCODE_UNPACK_FLG)) {
                        pDMAUVCds += 9;
                        lPackBits = 8;
                    } else {
                        pDMAUVCds += 10;
                        lPackBits = 16;
                    }
                } else {
                    int32 lDeltaX = lVertexU - lCurrentDelta[0];
                    int32 lDeltaY = lVertexV - lCurrentDelta[1];
                    if (lPackBits == 8) {
                        SPackedStripDelta8 *pDelta = reinterpret_cast<SPackedStripDelta8 *>(pDMAUVCds);
                        pDelta->x = lDeltaX;
                        pDelta->y = lDeltaY;
                        pDMAUVCds += sizeof(*pDelta) / sizeof(*pDMAUVCds);
                    } else {
                        SPackedStripDelta16 *pDelta = reinterpret_cast<SPackedStripDelta16 *>(pDMAUVCds);
                        pDelta->x = lDeltaX;
                        pDelta->y = lDeltaY;
                        pDMAUVCds += sizeof(*pDelta) / sizeof(*pDMAUVCds);
                    }
                    lCurrentDelta[0] += lDeltaX;
                    lCurrentDelta[1] += lDeltaY;
                }
                if (--lCount == 0)
                    return;
                pUVCds += 2;
            }
            pPackedUVCds += pPrimChunks->m_lDMAUVSize << 4;
            pPrimChunks++;
        }
    }
    case PRIMDATA_VERTICES: {
        char *pPackedVertices = static_cast<char *>(const_cast<void *>(GetPrimData(pPrim->lVertices)));
        const float *pVertices = static_cast<const float *>(pData);
        int32 lMax = 0;
        int32 lMin = 0;
        for (uint32 a = 0; a != pPrim->lNrChunks; a++) {
            int32 lElems = pPrimChunks->m_lNrElems;
            float fScale = 1.0f / pPrimChunks->m_fVertexScale;
            int32 *pDMAVertices = reinterpret_cast<int32 *>(pPackedVertices);
            for (uint32 b = 0; b != lElems; b++) {
                float fVertexX = pVertices[0] * fScale;
                float fVertexY = pVertices[1] * fScale;
                float fVertexZ = pVertices[2] * fScale;
                int32 lVertexX = static_cast<int32>(fVertexX);
                int32 lVertexY = static_cast<int32>(fVertexY);
                int32 lVertexZ = static_cast<int32>(fVertexZ);
                if (b == 0) {
                    lCurrentDelta[0] = lVertexX;
                    lCurrentDelta[1] = lVertexY;
                    lCurrentDelta[2] = lVertexZ;
                    SPackedStreamHeader *pVertexHeader = reinterpret_cast<SPackedStreamHeader *>(pDMAVertices);
                    pVertexHeader->initial.x = lCurrentDelta[0];
                    pVertexHeader->initial.y = lCurrentDelta[1];
                    pVertexHeader->initial.z = lCurrentDelta[2];
                    if (pVertexHeader->lUnpackCode == static_cast<uint64>((lElems << 16) | (lElems + 3) | VIFCODE_UNPACK_V4_8 | VIFCODE_UNPACK_FLG)) {
                        pDMAVertices += 9;
                        lPackBits = 8;
                    } else {
                        pDMAVertices += 10;
                        lPackBits = 16;
                    }
                    lMax = (1 << (lPackBits - 1)) - 1;
                    lMin = -(1 << (lPackBits - 1));
                } else {
                    int32 lDeltaX = lVertexX - lCurrentDelta[0];
                    int32 lDeltaY = lVertexY - lCurrentDelta[1];
                    int32 lDeltaZ = lVertexZ - lCurrentDelta[2];
                    if (lMax < lDeltaX)
                        lDeltaX = lMax;
                    if (lMax < lDeltaY)
                        lDeltaY = lMax;
                    if (lMax < lDeltaZ)
                        lDeltaZ = lMax;
                    if (lDeltaX < lMin)
                        lDeltaX = lMin;
                    if (lDeltaY < lMin)
                        lDeltaY = lMin;
                    if (lDeltaZ < lMin)
                        lDeltaZ = lMin;
                    if (lPackBits == 8) {
                        SPackedStripDelta8 *pDelta = reinterpret_cast<SPackedStripDelta8 *>(pDMAVertices);
                        pDelta->x = lDeltaX;
                        pDelta->y = lDeltaY;
                        pDelta->z = lDeltaZ;
                        pDMAVertices += sizeof(*pDelta) / sizeof(*pDMAVertices);
                    } else {
                        SPackedStripDelta16 *pDelta = reinterpret_cast<SPackedStripDelta16 *>(pDMAVertices);
                        pDelta->x = lDeltaX;
                        pDelta->y = lDeltaY;
                        pDelta->z = lDeltaZ;
                        pDMAVertices += sizeof(*pDelta) / sizeof(*pDMAVertices);
                    }
                    lCurrentDelta[0] += lDeltaX;
                    lCurrentDelta[1] += lDeltaY;
                    lCurrentDelta[2] += lDeltaZ;
                }
                if (--lCount == 0)
                    return;
                pVertices += 3;
            }
            pPackedVertices += pPrimChunks->m_lDMAVertexSize << 4;
            pPrimChunks++;
        }
        break;
    }
    default:
        ZDebugBreak();
    }
}

// 0x00285cec: ZPrimControlPS2::GetPrimTextureAnimData (116 bytes)
bool ZPrimControlPS2::GetPrimTextureAnimData(uint32 lPrim, uint32 *pFrameCount) const {
    SPrimStrips *pStrips = static_cast<SPrimStrips *>(const_cast<void *>(GetPrimData(lPrim)));
    if (pStrips->lType != PRIMTYPE_STRIPS)
        return false;
    ZTextureBase *pTexture = g_pRenderDll->GetTexture(pStrips->lTextureId);
    uint32 *pAnimData = pTexture->AnimData();
    if (pAnimData != 0) {
        *pFrameCount = *pAnimData;
        return true;
    }
    return false;
}

// 0x00285d60: ZPrimControlPS2::SetPrimTextureFrameNr (8 bytes)
void ZPrimControlPS2::SetPrimTextureFrameNr(const ZBaseGeom *pBaseGeom, float fFrameNr) {}

// 0x00285d68: ZPrimControlPS2::SetPrimFrameNr (28 bytes)
void ZPrimControlPS2::SetPrimFrameNr(const ZBaseGeom *pBaseGeom, float fFrameNr) {
    const ZBaseGeom *const &pGeom = pBaseGeom;
    ZPrimControlBase::SetPrimFrameNr(pGeom, fFrameNr);
}

// 0x00285d84: ZPrimControlPS2::ShouldUseBoundForLightCheck (64 bytes)
bool ZPrimControlPS2::ShouldUseBoundForLightCheck(uint32 lPrim) const {
    uint16 lType = static_cast<const SPrims *>(GetPrimData(lPrim))->lType;
    if (lType != PRIMTYPE_STRIPS && lType != PRIMTYPE_STRIPS_DOT3)
        return true;
    return false;
}

// 0x00459b00: ZPrimControlPS2::GetVerticesColor (8 bytes)
void ZPrimControlPS2::GetVerticesColor(uint32 lPrim, uint32 *pColors, uint32 lNrVertices) const {}

// 0x00459b08: ZPrimControlPS2::GetSizeOfLightOmni (8 bytes)
uint32 ZPrimControlPS2::GetSizeOfLightOmni() const {
    return 0x40;
}

// 0x00459b10: ZPrimControlPS2::GetSizeOfLightSpot (8 bytes)
uint32 ZPrimControlPS2::GetSizeOfLightSpot() const {
    return 0x50;
}

// 0x00459b18: ZPrimControlPS2::GetSizeOfLightSpotSquare (8 bytes)
uint32 ZPrimControlPS2::GetSizeOfLightSpotSquare() const {
    return 0x58;
}

// 0x00459b20: ZPrimControlPS2::GetSizeOfLightEnvironment (8 bytes)
uint32 ZPrimControlPS2::GetSizeOfLightEnvironment() {
    return 0x40;
}

