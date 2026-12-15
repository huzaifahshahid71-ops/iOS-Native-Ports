#include "engine/drawing/watermanager.h"
#include "openblood/replaceable.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "openblood/crt.h"

ZWaterManager *g_pWaterManager = 0;
float g_wfAmplitude1 = 8.0f;
float g_wfAmplitude2 = 6.0f;
float g_wfRadius = 100.0f;
float g_wfWaveLength = 110.0f;
float g_wfSpeed = -1.0f;
float g_wfRadiusSpeed = 5.0f;
float g_wfDamping = 0.1f;

enum { MAX_WATER_PATCHES = 256 };

static const uint64 GIF_REGS_ST_RGBAQ_XYZ2 = 0x412;

static const uint32 RIPPLE_CHAIN_QUADS = 2;
static const uint32 RIPPLE_VIF_UNPACK = 0x6c028000;
static const uint32 RIPPLE_VIF_BASE = 0x16;

static inline uint64 GifTagHeader(uint32 lControl) {
    return (uint64)lControl << 46;
}

// 0x0013ecbc: ZWaterManager::ZWaterManager (24 bytes)
ZWaterManager::ZWaterManager(int iTotalPatches) {
    m_pMirrorStartIndices.m_lNrEntries = 0;
    InitManager(iTotalPatches);
}

// 0x0013ecd4: ZWaterManager::InitManager (356 bytes)
void ZWaterManager::InitManager(int iTotalPatches) {
    m_iNumPatches = 0;
    m_iNumRipples = 0;
    if (iTotalPatches > MAX_WATER_PATCHES) {
        m_iTotalPatches = MAX_WATER_PATCHES;
    } else {
        m_iTotalPatches = iTotalPatches;
    }
    m_pPatchLinearMem = new SWaterPatchInst[m_iTotalPatches];
    m_pPatches = new SWaterPatchInst *[m_iTotalPatches];
    memset(m_pPatchLinearMem, 0, m_iTotalPatches * sizeof(SWaterPatchInst));
    for (int i = 0; i < m_iTotalPatches; i++) {
        m_pPatches[i] = &m_pPatchLinearMem[i];
    }
    m_pNormalGifTags[0][0] = GifTagHeader(0xc0f9);
    m_pNormalGifTags[0][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pNormalGifTags[1][0] = GifTagHeader(0xc0fb);
    m_pNormalGifTags[1][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pNormalGifTags[2][0] = GifTagHeader(0xc4f9);
    m_pNormalGifTags[2][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pNormalGifTags[3][0] = GifTagHeader(0xc4fb);
    m_pNormalGifTags[3][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pWireGifTags[0][0] = GifTagHeader(0xc0f5);
    m_pWireGifTags[0][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pWireGifTags[1][0] = GifTagHeader(0xc0f5);
    m_pWireGifTags[1][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pWireGifTags[2][0] = GifTagHeader(0xc4f5);
    m_pWireGifTags[2][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pWireGifTags[3][0] = GifTagHeader(0xc4f5);
    m_pWireGifTags[3][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pMirrorGifTags[0][0] = GifTagHeader(0xc099);
    m_pMirrorGifTags[0][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pMirrorGifTags[1][0] = GifTagHeader(0xc09b);
    m_pMirrorGifTags[1][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pMirrorGifTags[2][0] = GifTagHeader(0xc495);
    m_pMirrorGifTags[2][1] = GIF_REGS_ST_RGBAQ_XYZ2;
    m_pMirrorGifTags[3][0] = GifTagHeader(0xc495);
    m_pMirrorGifTags[3][1] = GIF_REGS_ST_RGBAQ_XYZ2;
}

// 0x0013ee38: ZWaterManager::AllocWaterPatch (80 bytes)
SWaterPatchInst *ZWaterManager::AllocWaterPatch(void *pKey) {
    if (m_iNumPatches >= m_iTotalPatches) {
        return 0;
    }
    SWaterPatchInst *pPatch = m_pPatches[m_iNumPatches];
    pPatch->iRipples = 0;
    pPatch->pKey = pKey;
    return m_pPatches[m_iNumPatches++];
}

// 0x0013ee88: ZWaterManager::FreeWaterPatch (108 bytes)
void ZWaterManager::FreeWaterPatch(void *pKey) {
    for (int i = 0; i < m_iNumPatches; i++) {
        if (pKey == m_pPatches[i]->pKey) {
            SWaterPatchInst *pPatch = m_pPatches[i];
            int iLast = m_iNumPatches - 1;
            m_iNumPatches = iLast;
            if (iLast != 0 && i != iLast) {
                m_pPatches[i] = m_pPatches[iLast];
                m_pPatches[iLast] = pPatch;
            }
            return;
        }
    }
}

// 0x0013eef4: ZWaterManager::CheckInside (148 bytes)
SWaterPatchInst *ZWaterManager::CheckInside(float x, float z) {
    for (int i = 0; i < m_iNumPatches; i++) {
        SWaterPatchInst *pPatch = m_pPatches[i];
        float fXMax = pPatch->fXPos + static_cast<float>(pPatch->iXsegs) * pPatch->fSegSizeX;
        float fZMax = pPatch->fZPos + static_cast<float>(pPatch->iZsegs) * pPatch->fSegSizeZ;
        if (pPatch->fXPos <= x) {
            if (x <= fXMax) {
                if (pPatch->fZPos <= z) {
                    if (z <= fZMax) {
                        return pPatch;
                    }
                }
            }
        }
    }
    return 0;
}

#if !defined(OPENBLOOD_TARGET_PS2)
bool ZWaterManager::CrossesSurface(const float *start, const float *end) const {
    for (int i = 0; i < m_iNumPatches; ++i) {
        const SWaterPatchInst &patch = *m_pPatches[i];
        float height = patch.fYPos;
        if ((start[1] < height && end[1] < height) || (start[1] > height && end[1] > height))
            continue;
        float dy = end[1] - start[1];
        float t = dy != 0.0f ? (height - start[1]) / dy : 1.0f;
        float x = start[0] + t * (end[0] - start[0]);
        float z = start[2] + t * (end[2] - start[2]);
        if (x >= patch.fXPos && x <= patch.fXPos + patch.iXsegs * patch.fSegSizeX && z >= patch.fZPos && z <= patch.fZPos + patch.iZsegs * patch.fSegSizeZ)
            return true;
    }
    return false;
}
#endif

// 0x0013ef88: ZWaterManager::AddDefaultRipple (104 bytes)
void ZWaterManager::AddDefaultRipple(float fCx, float fCy, float fCz, uint32 lGroupID, bool bSlomo) {
    float fAmplitude = bSlomo ? g_wfAmplitude1 : g_wfAmplitude2;
    g_pWaterManager->AddRipple(fCx, fCy, fCz, fAmplitude, g_wfRadius, g_wfWaveLength, g_wfSpeed, lGroupID, g_wfRadiusSpeed, g_wfDamping);
}

// 0x0013eff0: ZWaterManager::AddRipple (152 bytes)
void ZWaterManager::AddRipple(float fCx, float fCy, float fCz, float fAmplitude, float fRadius, float fWaveLength, float fSpeed, uint32 lGroupID, float fRadiusSpeed, float fDamping) {
    if (m_iNumRipples < 4) {
        SWaterRippleInst *pRipple = &m_pRipples[m_iNumRipples];
        float fOneOverRadius = 1.0f / fRadius;
        float fFrequency = 6.28318548f / fWaveLength;
        pRipple->fXCenter = fCx;
        pRipple->fRadiusSpeed = fRadiusSpeed;
        pRipple->fYCenter = fCy;
        pRipple->fZCenter = fCz;
        pRipple->fAmplitude = fAmplitude;
        pRipple->fRadius = fRadius;
        pRipple->fWaveLength = fWaveLength;
        pRipple->fSpeed = fSpeed;
        pRipple->lGroupID = lGroupID;
        pRipple->fDamping = fDamping;
        pRipple->fOneOverRadius = fOneOverRadius;
        pRipple->fPhase = 0.0f;
        m_iNumRipples++;
        pRipple->fFrequency = fFrequency;
    }
}

// 0x0013f088: ZWaterManager::FrameUpdate (676 bytes)
OBM_FN void ZWaterManager::FrameUpdate(float fTime) {
    int i;
    for (i = 0; i < m_iNumRipples; i++) {
        SWaterRippleInst *pRipple = &m_pRipples[i];
        pRipple->fAmplitude -= pRipple->fDamping;
        if (pRipple->fAmplitude > 0.0f) {
            pRipple->fRadius += pRipple->fRadiusSpeed;
            pRipple->fOneOverRadius = 1.0f / pRipple->fRadius;
            pRipple->fPhase = 2.0f * pRipple->fSpeed * fTime * 3.1415927f;
        } else {
            int iLast = m_iNumRipples - 1;
            m_iNumRipples = iLast;
            if (iLast != 0) {
                memcpy(&m_pRipples[i], &m_pRipples[iLast], sizeof(SWaterRippleInst));
                i--;
            }
        }
    }
    for (i = 0; i < m_iNumPatches; i++) {
        SWaterPatchInst *p = m_pPatches[i];
        UpdateRippleInfo(p);
        p->pSineWaves[0].fR = p->pSineWavesSpeed[0] * p->pSineWavesFreq[0] * fTime;
        p->pSineWaves[1].fR = p->pSineWavesSpeed[1] * p->pSineWavesFreq[1] * fTime;
        p->pSineWaves[2].fR = p->pSineWavesSpeed[2] * p->pSineWavesFreq[2] * fTime;
        p->pSineWaves[3].fR = p->pSineWavesSpeed[3] * p->pSineWavesFreq[3] * fTime;
#if defined(OPENBLOOD_TARGET_PS2)
        ZVifChain1 Chain(p->pRippleChainStart, p->u32RippleChainSize >> 4);
        Chain.Reset();
        if (p->iRipples) {
            uint32 lVifAddress = RIPPLE_VIF_BASE;
            for (int j = 0; j < p->iRipples; j++) {
                uint64 llUnpack = (static_cast<uint64>(RIPPLE_VIF_UNPACK | lVifAddress) << 32) | VIF_STCYCL_1_1;
                Chain.Add32(DMATAG_REF | RIPPLE_CHAIN_QUADS);
                Chain.Add32(reinterpret_cast<uintptr>(p->ripples[j]));
                Chain.Add64(llUnpack);
                lVifAddress += RIPPLE_CHAIN_QUADS;
            }
        }
        Chain.BeginPacket();
        Chain.Add32(DMATAG_RET);
        Chain.Add32(0);
        Chain.Add64(0);
        Chain.EndPacket();
#endif
    }
}

// 0x0013f32c: ZWaterManager::UpdateRippleInfo (208 bytes)
int ZWaterManager::UpdateRippleInfo(SWaterPatchInst *p) {
    float fXSize = p->fSegSizeX * static_cast<float>(p->iXsegs);
    float fZSize = p->fSegSizeZ * static_cast<float>(p->iZsegs);
    p->iRipples = 0;
    float fXMin = p->fXPos;
    float fZMin = p->fZPos;
    float fXMax = fXMin + fXSize;
    float fZMax = fZMin + fZSize;
    for (int i = 0; i < m_iNumRipples; i++) {
        if (p->iRipples >= 4) {
            break;
        }
        SWaterRippleInst *pRipple = &m_pRipples[i];
        float fRadius = pRipple->fRadius;
        float fXLow = pRipple->fXCenter - fRadius;
        float fXHigh = pRipple->fXCenter + fRadius;
        float fZLow = pRipple->fZCenter - fRadius;
        float fZHigh = pRipple->fZCenter + fRadius;
        if (fXHigh < fXMin || fXMax < fXLow || fZHigh < fZMin || fZMax < fZLow) {
            continue;
        }
        p->ripples[p->iRipples++] = pRipple;
    }
    return p->iRipples;
}

