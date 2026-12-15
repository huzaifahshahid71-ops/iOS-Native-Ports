#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_ZOLDVIEWPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_ZOLDVIEWPS2_H

#include "openblood/engine_types.h"
#include "engine/drawing/old/zoldviewbase.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/drawing/old/_ps2/spritevertices.h"
#include "engine/system/_ps2/leadingbits.h"

inline uint32 Log2RoundUp(uint32 lValue) {
    int32 res = ZCountLeadingSignBits(lValue);
    if (lValue & (lValue - 1)) {
        res--;
    }
    return 30 - res;
}

inline uint32 Log2Ceil(const uint32 uVal) {
    return 31 - ZCountLeadingSignBits(uVal - 1);
}

typedef float M44[16];

// One sprite in the format the general sprite program unpacks.
struct VU1GenSprite {
    V3 Position; // 0x0
    float fScale; // 0xc
    V2 UVLowerLeft; // 0x10
    V2 UVUpperRight; // 0x18
    uint32 Color[3]; // 0x20
    float fScale1; // 0x2c
};

// One corner of a raw sprite in the format the sprite program unpacks: the
// position, the texture coordinates and the RGBA channels.
struct VU1RawCorner {
    float Position[4]; // 0x0
    float UV[4]; // 0x10
    uint32 Color[4]; // 0x20
};

struct VU1RawSprite {
    VU1RawCorner Corners[4]; // 0x0
};

struct ScatterLightPS2_t {
    V4 campos; // 0x0
    V4 pos[4]; // 0x10
    V4 col[4]; // 0x50
    V4 cammisc; // 0x90
    V4 fog; // 0xa0
};

struct ZSplashTriangle {
    V3 m_p0; // 0x0
    uint32 m_lSeed0; // 0xc
    V3 m_p1; // 0x10
    uint32 m_lSeed1; // 0x1c
    V3 m_p2; // 0x20
    uint32 m_lSeed2; // 0x2c
};

struct SplashSeed {
    uint32 lSeed0;
    uint32 lSeed1;
    uint32 lSeed2;
};

struct RainArgsAsm {
    const float *pClipPlanes; // 0x0
    const uint8 *pIndices; // 0x4
    const float *pScale; // 0x8
    const int16 *pVertices; // 0xc
    void *pWorkTri; // 0x10
    void *pWorkSeed; // 0x14
    uint32 uSeed; // 0x18
    uint32 lTotal; // 0x1c
    void *pDestSeed; // 0x20
    uint32 lSeedStep; // 0x24
};

struct ZPackedTriangleMesh;

struct MeshVisi {
    ZPackedTriangleMesh *pMesh; // 0x0
    uint32 *pSeedOutput; // 0x4
};

class ZOldViewPS2;
class ZCameraSpace;
struct SSpriteArrayBox;
struct SPrimStrips;

class ZCameraViewEntryPS2 : public ZCameraViewEntry {
    friend class ZOldViewPS2;
public:
    ZCameraViewEntryPS2() {
        mreset(reinterpret_cast<float *>(&m_Reset));
        float *pResetPosition = m_Reset.p0;
        pResetPosition[0] = 0.0f;
        pResetPosition[1] = 0.0f;
        pResetPosition[2] = 0.0f;
        m_fFogAdd = 0.0f;
        m_fFogScale = 1.0f;
    }

    virtual void Update(ZOldViewBase *pViewBase);
    void Init(ZOldViewBase *pViewBase);
    void CalcTransferMatrixAndClipPlanes(ZCameraSpace *pCameraSpace, ZOldViewPS2 *pViewPS2);
    void CalcScissor(int32 *pScissor, const float *pView, const int32 *pViewPort) const;
    void GetScissor(int32 *pSissor) const {
        for (uint32 i = 0; i < 4; i++) {
            pSissor[i] = m_lScissor[i];
        }
    }
    void CreateRootToCamera(float *mRootToCamera44);
    void CreateTransferMatrix(float *mCameraToView44, float *mRootToCamera44);

protected:
    int32 m_lScissor[4]; // 0x90
    float m_Setup[8]; // 0xa0
    M44 m_RootToCamera44; // 0xc0
    float m_TransferEyePos[4]; // 0x100
    float m_TransferWFog[4]; // 0x110
    float m_TransferMatrixHomogeneousScaleBias[28]; // 0x120
    float m_TransferMatrixAndPlanes[40]; // 0x190
    float m_TransferMatrixAndPlanesNoFar[40]; // 0x230
    float m_TransferMatrixAndPlanesLocal[40]; // 0x2d0
    float m_TransferMatrixAndPlanesLocalNoFar[40]; // 0x370
    float m_CameraPlanesRoot[24]; // 0x410
    ScatterLightPS2_t m_ScatterLightPS2; // 0x470
    float m_SpriteClipSetup[12]; // 0x520
    float m_fFogScale; // 0x550
    float m_fFogAdd; // 0x554
    unsigned char unknown_558[0x8];
    ZMatrix m_Reset; // 0x560
};

typedef char check_zcameraviewentryps2_size[(sizeof(void *) != 4 || (sizeof(ZCameraViewEntryPS2) == 0x590)) ? 1 : -1];

struct ZGeomViewEntryPS2 : ZGeomViewEntry {
};

struct ZPrimInstViewEntryPS2 : ZPrimInstViewEntry {
    ZPrimInstViewEntryPS2() { m_Chain[0] = 0; }

    uint32 m_Chain[24]; // 0x20
};

struct ZPrimViewEntryPS2 : ZPrimViewEntry {
};

struct ZTextureViewEntryPS2 : ZTextureViewEntry {
};

class ZRenderPS2;
class ZOldDrawBase;
class ZVifChain1;
struct ZTextureSetupPS2;

// ZOldViewPS2 is 0x8e80 bytes.
#if !defined(OPENBLOOD_TARGET_PS2)
bool ClipRenderExit(SRenderExit *pView, const float *pCorners, const SRenderExit &exit);
bool TransformRenderExit(const float *pFarCorners, float *pPlane, float *pCorners, const float *m0, const float *p0, const ZROOM::ZExit *pExit);
#endif

class ZOldViewPS2 : public ZOldViewBase {
public:
    friend class ZPostFilterPS2;
    friend class ZCameraViewEntryPS2;
    ZOldViewPS2(ZRender *pRender, ZOldDrawBase *pDrawBase, uint32 lViewNumber, uint32 lViewId);

    virtual void Init();
    virtual void CreatePostfilter();
    virtual void UploadToBackBuffer(void *pImageData, uint32 lImageX, uint32 lImageY);
    virtual bool Draw();
    virtual void DrawRoomRainSplashes(ZRoomDrawEntry *pRoomDrawEntry, ZCameraSpace *pCameraSpace, ZCameraViewEntry *pCameraViewEntry, float *pClipPlanes, uint32 lNrClipPlanes);
    virtual void CreateTables();
    virtual void Flush();
    virtual void BeginCamera(ZCameraViewEntry *pCameraViewEntry);
    virtual void AddAlwaysDrawMaterials();
    virtual void UpdateDynamic();
    virtual void Clear(ZCameraViewEntry *pCameraViewEntry);
    void Setup(ZCameraViewEntry *pCameraViewEntry);
    virtual bool PrimInstanceCreate(ZPrimInstViewEntry *pPrimInstViewEntry);
    virtual bool InitializeExit(float *pFarCorners, float *vPlane, float *pCorners, const float *m0, const float *p0, const ZROOM::ZExit *pExit) const;
    virtual bool ExitVsExitChck(SRenderExit *pCommView, const float *pCorners, const SRenderExit &Exitin) const;
    virtual void BeginShadows();
    virtual void EndShadows();
    virtual void UpdateRainLevel();
    virtual void DrawRainSplashesFinalize();
    void DrawRainSplashesInit();

    void MergeShadowsAlphaDest();
    uint32 DrawDestAlpha(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, uint32 lNrEntries);
    uint32 DrawWaterPatches(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries, const uint8 lActiveMirrorGroup);
    uint32 DrawWater(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries);
    void BeginWaterMirrors(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries, const uint8 lActiveMirrorGroup);
    void DrawWaterMirrors(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries, const uint8 lActiveMirrorGroup);
    bool SetupMaterial(ZVifChain1 *pChain, const ZSortEntry *pDrawEntry);
    void SetTexture(ZVifChain1 *pChain, const ZSortEntry *pDrawEntry);
    void TextureSync(ZVifChain1 *pChain);
    void SetFrameBuffer(ZVifChain1 *pChain, uint32 lMask);
    void FillCameraViewBorder(ZCameraViewEntry *pCameraViewEntry);
    void AddDrawStripsProgram(ZVifChain1 *pChain, bool bCheckWire);
    void EndWaterMirrors(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries, const uint8 lActiveMirrorGroup);
    void DrawSeamsLayerFixup(ZVifChain1 *pVifDrawChain);
    void CalculateRainPalette(float fMin, float fMax);
    void PrepareDot3IndexPass(ZVifChain1 *pChain, const int iNrChannelNum, const bool bAlphaSet);
    void Dot3InitProgram(ZVifChain1 *pChain, const unsigned long uFrameReg);
    void DrawDot3Pass(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 *pIndices,
        const uint32 *pTexIDs, const int32 iNrEntries, const int iPassMode,
        const bool bIsDiffuse, const unsigned long uFrameRegister, const bool bForceCodeUpload,
        const bool bForceAlphaScale);

    struct tmp_entry {
        const ZSortEntry *pDrawEntry; // 0x0
        uint8 lType; // 0x4
        uint8 lBlue; // 0x5
        uint8 lGreen; // 0x6
        uint8 lRed; // 0x7
    };

    typedef char check_shadow_entry_size[(sizeof(void *) != 4 || sizeof(tmp_entry) == 8) ? 1 : -1];

    const ZOldDrawPS2 *GetDrawPS2() const;
    ZOldDrawPS2 *DrawPS2();
    const float *GetNormalPlanes(const SPrimStrips *pStrips) const;
    uint32 CreateSpriteCameraChain(ZVifChain1 *pChain, ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2, ZCameraViewEntryPS2 *pCameraViewEntryPS2, void *pTransferMatrixAndPlanes, void *pTransferMatrixAndPlanesLocal);
    void AddParticlesHeader(ZVifChain1 *pChain, ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2);
    void DrawSpritesParticles(ZVifChain1 *pChain, ZPrimInstViewEntryPS2 *pPrimInstViewEntryPS2);
    void DrawSpritesArray(ZVifChain1 *pChain, const SSpriteArray *pArray, bool bIsTextured);
    void DrawSpritesArrayUV(ZVifChain1 *pChain, const SSpriteArray *pArray);
    void DrawSpritesArrayRaw(ZVifChain1 *pChain, const SSpriteArray *pArray);
    void DrawSpritesBox(ZVifChain1 *pChain, const SSpriteArrayBox *pArrayBox);
    void DrawSpritesBoxScale(ZVifChain1 *pChain, const SSpriteArrayBox *pArrayBox);
    void AddClearBufferSprite(ZVifChain1 *pChain, uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY, uint32 lColor);
    void TextureSwitchInDot3Pass(ZVifChain1 *pChain, const uint16 uTexID, const bool bIsNormalMap);
    void InitializeLookupTables();
    uint32 DrawMirrors(ZVifChain1 *pChain, ZCameraViewEntry *pCameraViewEntry, const ZSortEntry *pDrawEntries, uint32 lNrEntries);
    uint32 DrawMirror(ZVifChain1 *pChain, ZOldDrawIdListMirror *pMirror, ZCameraViewEntry *pCameraViewEntry, const ZSortEntry *pDrawEntries, uint32 lNrEntries);
    void BeginMirror(ZVifChain1 *pChain, ZGeomViewEntry *pMirrorGeomViewEntry);
    void EndMirror(ZVifChain1 *pChain, ZGeomViewEntry *pMirrorGeomViewEntry);
    uint32 DrawStaticShadows(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntries);
    uint32 DrawNormalMapped(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, const uint32 lNrEntriesLeft);
    uint32 DrawSprites(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, uint32 lNrEntries, bool bDestinationAlphaTest, void *pTransferMatrixAndPlanes, void *pTransferMatrixAndPlanesLocal);
    uint32 DrawArrays(ZVifChain1 *pChain, const ZSortEntry *pDrawEntries, uint32 lNrEntries);

    void DrawShadowsOfType(ZVifChain1 *pChain, const tmp_entry *pEntries, const int lNrEntries, const uint128 *vuLabelStart, const uint128 *vuLabelEnd, const bool bAlphaEnabled);
    void DrawShadowReceivers(const ZBaseGeom **pReceivers, uint32 lNrReceivers, const ZBaseGeom *pCaster, const ZBaseGeom *pLight, float *mLight, float *vLight, float *vAspects, float *vShear, float *pLightClipPlanes);
    int32 ChooseShadowColors(tmp_entry *pEntries, const int lNrShadows, uint32 *pColors, const int lMaxColors);

private:
    static unsigned long m_uSphTex0;
    static unsigned long m_uSphTex1;
    static unsigned long m_uSpecTex0;
    static unsigned long m_uArraySpecTex0[2];
    static void *uSpecTableChainPtr[2];
    static uint32 g_uShadowDialationFadePalette[256];
    static bool g_bStaticShadowDialationEnabled;
    static bool g_bStaticShadowDisableAdd;

    ZRenderPS2 *m_pRenderDraw; // 0x87f0
    bool m_bDrawAlphaZero; // 0x87f4
    unsigned char unknown_87f5[0x3];
    uint32 m_lNrShadowReceiversDrawn; // 0x87f8
    uint32 m_lRGBAMask; // 0x87fc
    uint32 m_lTextureCount; // 0x8800
    ZTextureSetupPS2 *m_pCurrentTextureSetup; // 0x8804
    ZSortEntry m_LastSortEntry; // 0x8808
    ZPrimInstViewEntryPS2 m_SeamsFixupPrimInstViewEntry; // 0x8810
    ZPrimInstViewEntryPS2 m_PostEffectFixupPrimInstViewEntry; // 0x8890
    int m_lCurRainTexture; // 0x8910
    unsigned char unknown_8914[0x8920 - 0x8914];
    uint32 m_anRainRandom[12]; // 0x8920
    unsigned char unknown_8950[0x8980 - 0x8950];
    uint32 m_RainPalette[256]; // 0x8980
    bool m_bViewRainAlpha; // 0x8d80
    bool m_bDrawTempBuffer; // 0x8d81
    unsigned char unknown_8d82[0x2];
    uint32 m_lCurSplashBuffer; // 0x8d84
    unsigned char unknown_8d88[0x8e00 - 0x8d88];
    ZSplashTriangle m_pSplashTriangle[2][1]; // 0x8e00
    const uint128 *m_vuPrevShadowStart; // 0x8e60
    bool m_bPrevAA; // 0x8e64
    bool m_bFirstPersonZClear; // 0x8e65
    unsigned char unknown_8e66[0x8e80 - 0x8e66];
};

typedef char check_zoldviewps2_size[(sizeof(void *) != 4 || (sizeof(ZOldViewPS2) == 0x8e80)) ? 1 : -1];

struct ZBoundElement {
    V3 vCenter;
    float fRadius;
    M33 mMatrix;
    V3 vSize;
};

typedef char check_zboundelement_size[(sizeof(ZBoundElement) == 0x40) ? 1 : -1];

#endif
