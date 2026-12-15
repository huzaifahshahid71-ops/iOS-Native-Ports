#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_WATERMANAGER_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_WATERMANAGER_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstackarray.h"

struct SWaterRippleInst {
    float fXCenter; // 0x00
    float fYCenter; // 0x04
    float fZCenter; // 0x08
    float fOneOverRadius; // 0x0c
    float fAmplitude; // 0x10
    float fRadius; // 0x14
    float fFrequency; // 0x18
    float fPhase; // 0x1c
    float fWaveLength; // 0x20
    float fSpeed; // 0x24
    uint32 lGroupID; // 0x28
    float fDamping; // 0x2c
    float fRadiusSpeed; // 0x30
    unsigned char unknown_34[0xc];
};

struct SSineWave {
    float fP; // 0x0
    float fAmplitude; // 0x4
    float fQ; // 0x8
    float fR; // 0xc
};

struct SWaterPatchInst {
    int iXsegs; // 0x00
    int iZsegs; // 0x04
    float fSegSizeX; // 0x08
    float fSegSizeZ; // 0x0c
    float fXPos; // 0x10
    float fYPos; // 0x14
    float fZPos; // 0x18
    int iRipples; // 0x1c
    float fPass0ColorR; // 0x20
    float fPass0ColorG; // 0x24
    float fPass0ColorB; // 0x28
    float fPass0ColorA; // 0x2c
    float fPass1ColorR; // 0x30
    float fPass1ColorG; // 0x34
    float fPass1ColorB; // 0x38
    float fPass1ColorA; // 0x3c
    uint32 dwDrawMode; // 0x40
    float fReflectScale; // 0x44
    float fRefractScale; // 0x48
    float fFresnelMin; // 0x4c
    SSineWave pSineWaves[4]; // 0x50
    float pSineWavesSpeed[4]; // 0x90
    float pSineWavesFreq[4]; // 0xa0
    uint32 *pRippleChainStart; // 0xb0
    uint32 u32RippleChainSize; // 0xb4
    uint32 lGroupID; // 0xb8
    void *pKey; // 0xbc
    SWaterRippleInst *ripples[4]; // 0xc0
};

class ZWaterManager {
    friend class ZOldViewPS2;
    friend class ZOldDrawBase;
public:
    ZWaterManager(int iTotalPatches);
    SWaterPatchInst *AllocWaterPatch(void *pKey);
    SWaterPatchInst *FindWaterPatch(void *pKey);
    void FreeWaterPatch(void *pKey);
    void AddRipple(float fCx, float fCy, float fCz, float fAmplitude, float fRadius, float fWaveLength, float fSpeed, uint32 lGroupID, float fRadiusSpeed, float fDamping);
    void AddDefaultRipple(float fCx, float fCy, float fCz, uint32 lGroupID, bool bSlomo);
    const int GetNumRipples();
    int UpdateRippleInfo(SWaterPatchInst *p);
    void FrameUpdate(float fTime);
    const int GetNumPatches();
    SWaterPatchInst *GetWaterPatch(int iPatch) const;
#if !defined(OPENBLOOD_TARGET_PS2)
    bool CrossesSurface(const float *start, const float *end) const;
#endif
    SWaterPatchInst *CheckInside(float x, float z);

private:
    void InitManager(int iTotalPatches);

    int m_iTotalPatches; // 0x000
    int m_iNumPatches; // 0x004
    SWaterPatchInst *m_pPatchLinearMem; // 0x008
    SWaterPatchInst **m_pPatches; // 0x00c
    int m_iNumRipples; // 0x010
    unsigned char unknown_014[0xc];
    SWaterRippleInst m_pRipples[4]; // 0x020
    uint64 m_pNormalGifTags[4][2]; // 0x120
    uint64 m_pWireGifTags[4][2]; // 0x160
    uint64 m_pMirrorGifTags[4][2]; // 0x1a0
    ZStackArray<16, uint32> m_pMirrorStartIndices; // 0x1e0
    unsigned char unknown_224[0xc];
};

typedef char check_swaterrippleinst_size[(sizeof(void *) != 4 || (sizeof(SWaterRippleInst) == 0x40)) ? 1 : -1];
typedef char check_swaterpatchinst_size[(sizeof(void *) != 4 || (sizeof(SWaterPatchInst) == 0xd0)) ? 1 : -1];
typedef char check_zwatermanager_size[(sizeof(void *) != 4 || (sizeof(ZWaterManager) == 0x230)) ? 1 : -1];

extern ZWaterManager *g_pWaterManager;

#endif
