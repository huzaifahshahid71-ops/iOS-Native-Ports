#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_ZOLDDRAWPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_ZOLDDRAWPS2_H

#include "openblood/engine_types.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"

struct ZRoomDrawEntry;

typedef ee_ulong GSRegister64;

class ZGeomDrawEntry;
class ZRenderPS2;
class ZBaseGeom;
class ZPrimDrawEntry;
class ZTextureDrawEntry;
class ZVifChain0;
class ZVifChain1;
class ZGifChain;
struct ZPrimChunk;
struct ZTexturePS2;
struct ZTextureSetupPS2 {
    uint64 m_GifChain[30]; // 0x0
    float m_Attrips[4]; // 0xf0
    GSRegister64 m_GifSetRegs[12]; // 0x100
};

#if !defined(__wasm__)
typedef char check_ztexturesetupps2_size[(sizeof(ZTextureSetupPS2) == 0x160) ? 1 : -1];
#endif

struct ZTextureDrawEntryPS2 : public ZTextureDrawEntry {
    ZTextureSetupPS2 m_Setup[2]; // 0x10
};

struct ZPrimDrawEntryPS2 : public ZPrimDrawEntry {
    ZPrimDrawEntryPS2() {
        m_pLightChain = 0;
        m_lLightChainSize = 0;
    }

    uint32 m_Pade[1]; // 0x14
    uint32 *m_pLightChain; // 0x18
    uint32 m_lLightChainSize; // 0x1c
    GSRegister64 m_Regs[12]; // 0x20
    uint32 m_Chain[24]; // 0x80
};

struct SDot3ChainHeader {
    uint32 lDotsAddress;
    uint32 lColorsAddress;
    uint32 *pLightColors;
    uint32 *pLightDirections;
};

typedef char check_dot3_chain_header_size[(sizeof(void *) != 4 || sizeof(SDot3ChainHeader) == 0x10) ? 1 : -1];

struct ZPrimInstDrawEntryPS2 : public ZPrimInstDrawEntry {
    ZPrimInstDrawEntryPS2() {
        m_pLightColors = 0;
        m_pDMAChain = 0;
        m_lChainSize = 0;
        m_lLightColorsSize = 0;
    }

    uint32 AllocSize() { return m_lChainSize + m_lLightColorsSize; }

    uint32 *m_pLightColors; // 0x18
    uint32 *m_pDMAChain; // 0x1c
    uint16 m_lChainSize; // 0x20
    uint16 m_lLightColorsSize; // 0x22
};

struct ZLightDrawEntryPS2 : public ZLightDrawEntry {
    ZLightDrawEntryPS2() { m_pDMAChainDest = 0; }

    uint32 *m_pDMAChainDest; // 0x4c
};

struct ZOverrideMatrix : public ZMatrix {
    ZMatrix m_TransferMatrix; // 0x30
};

#if !defined(__wasm__)
typedef char check_ztexturedrawentryps2_size[(sizeof(void *) != 4 || (sizeof(ZTextureDrawEntryPS2) == 0x2d0)) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_zprimdrawentryps2_size[(sizeof(void *) != 4 || (sizeof(ZPrimDrawEntryPS2) == 0xe0)) ? 1 : -1];
#endif
typedef char check_zprimInstdrawentryps2_size[(sizeof(void *) != 4 || (sizeof(ZPrimInstDrawEntryPS2) == 0x24)) ? 1 : -1];
typedef char check_zlightdrawentryps2_size[(sizeof(void *) != 4 || (sizeof(ZLightDrawEntryPS2) == 0x50)) ? 1 : -1];
typedef char check_zoverridematrix_size[(sizeof(ZOverrideMatrix) == 0x60) ? 1 : -1];

struct SPrimStrips : SPrimDrawSetup {
    endian_uint16 lNrStrips; // 0x1c
    endian_uint16 lNrEntries; // 0x1e
    endian_uint32 lVertices; // 0x20
    endian_uint32 lColors; // 0x24
    endian_uint32 lKeys; // 0x28
    endian_uint32 lInsideCheckData; // 0x2c
    endian_uint32 lColiId; // 0x30
    endian_uint32 lColiBits; // 0x34
};

struct SPrimBoneStripsPS2;

struct SPrimStripsPS2 : SPrimStrips {
    uint32 lUVCds; // 0x38
    uint32 lPrimChunks; // 0x3c
    uint8 lRigidBoneId; // 0x40
    uint8 lZOffset; // 0x41
    uint8 lAlphaCutoff; // 0x42
    uint8 lNrChunks; // 0x43
    float fUVScale; // 0x44
};

struct SPrimStripsDot3PS2 : SPrimStripsPS2 {
    uint32 lTangents; // 0x48
    uint32 lBiNormals; // 0x4c
    uint32 lSpecularColor; // 0x50
    float fDisableDot3AtDistSq; // 0x54
    float fDisableSpecularAtDistSq; // 0x58
    uint16 lNormalMapId; // 0x5c
    uint16 lSpecularMapId; // 0x5e
};

typedef char check_sprimstrips_size[(sizeof(SPrimStrips) == 0x38) ? 1 : -1];
typedef char check_sprimstripsps2_size[(sizeof(SPrimStripsPS2) == 0x48) ? 1 : -1];
typedef char check_sprimstripsdot3ps2_size[(sizeof(SPrimStripsDot3PS2) == 0x60) ? 1 : -1];

typedef endian_float endian_V3[3];

struct SScatterHeader : SPrimStrips {
    uint8 lTileX;
    uint8 lTileZ;
    uint8 lDensity;
    uint8 lBillboardTypes;
    endian_float fWidth;
    endian_float fHeight;
    endian_float fRandomHeight;
    endian_uint32 lMasterPrim;
    endian_uint32 lMasterSize;
    endian_uint32 lDistributionPrim;
    endian_uint32 lDistributionSize;
    endian_float fTileSize;
    endian_uint32 lObjsInMaster;
    endian_V3 vBaseline;
    endian_V3 vScale;
    endian_V3 vCen;
    endian_V3 vSize;
    endian_float fDrawDist;
    endian_uint32 lColorA;
    endian_uint32 lColorB;
    uint8 lAlphaRef;
    uint8 lPad[3];
};

typedef char check_sscatterheader_size[(sizeof(SScatterHeader) == 0xa0) ? 1 : -1];

struct SScatterTileVertex {
    uint8 aDeltaPos[3];
    uint8 nID;
    uint8 rgba[4];
};

typedef char check_tileflexvertexps2_size[(sizeof(SScatterTileVertex) == 0x8) ? 1 : -1];

uint32 CalcExtBufQuadSize(const uint32 uNumMipMaps);
uint32 MakeBufWidth(const int32 dimX, const bool bIndexColor);
void MakeLocations(const int32 width, const int32 height, const int32 mode);
void TRANS_FROMSP_WAIT(void *maindest, int spr, int qsize);
void TRANS_TOSP_WAIT(const void *addr, int spdst, int qsize);

// Texture level placement table, filled by MakeLocations and InsertMiniLevels.
struct STexLevLoc {
    uint16 block;
    uint16 buffer_width;
    uint16 up_dimX;
    uint16 up_dimY;
    uint16 up_mode;
};

extern STexLevLoc sTexLevLoc[12];
uint32 InsertMiniLevels(const uint32 *block_offs, const uint32 bl_offs_len, uint32 level_number, const uint32 page_number, uint32 proc_width, uint32 proc_height, const uint32 min_subwidth, const uint32 min_subheight, bool select_width);

#if !defined(__wasm__)
typedef char check_gsregister64_size[(sizeof(void *) != 4 || (sizeof(GSRegister64) == 8)) ? 1 : -1];
#endif

enum EGSAlphaColor {
    GS_ALPHA_SOURCE_COLOR = 0,
    GS_ALPHA_DEST_COLOR = 1,
    GS_ALPHA_ZERO_COLOR = 2
};

enum EGSAlphaFactor {
    GS_ALPHA_SOURCE_ALPHA = 0,
    GS_ALPHA_DEST_ALPHA = 1,
    GS_ALPHA_FIXED_ALPHA = 2
};

enum EGSAlphaTest {
    GS_ATST_NEVER = 0,
    GS_ATST_ALWAYS = 1,
    GS_ATST_GREATER = 6
};

enum EGSAlphaFail {
    GS_AFAIL_KEEP = 0,
    GS_AFAIL_ZB_ONLY = 2,
    GS_AFAIL_RGB_ONLY = 3
};

enum EGSDepthTest {
    GS_ZTST_ALWAYS = 1,
    GS_ZTST_GEQUAL = 2,
    GS_ZTST_FIELD_MASK = 3
};

enum EGSClamp {
    GS_CLAMP_U = 1,
    GS_CLAMP_V = 4
};

enum { GS_ALPHA_FIX_ONE = 0x80 };

inline uint64 GSAlphaReg(uint64 a, uint64 b, uint64 c, uint64 d, uint64 fix) {
    return a | (b << 2) | (c << 4) | (d << 6) | (fix << 32);
}

inline uint64 GSTestReg(uint64 ate, uint64 atst, uint64 aref, uint64 afail, uint64 date, uint64 datm, uint64 zte, uint64 ztst) {
    return ate | (atst << 1) | (aref << 4) | (afail << 12) | (date << 14) | (datm << 15) | (zte << 16) | (ztst << 17);
}

class ZOldDrawPS2 : public ZOldDrawBase {
public:
    ZOldDrawPS2();
    virtual ~ZOldDrawPS2();
    virtual void Flush();
    virtual void Update(ZRender *pUpdateRender);
    virtual ZRenderViewBase *NewView(ZRender *pRender, uint32 lViewNumber, uint32 lViewId);
    virtual void UpdateDynamic();
    virtual void OutOfMemory();
    virtual void CreateTables();
    virtual void RoomCreate(ZRoomDrawEntry *pRoomDrawEntry);
    virtual void PrimFree(ZPrimDrawEntry *pPrimDrawEntry);
    virtual bool PrimCreate(ZPrimDrawEntry *pPrimDrawEntry);
    virtual bool PrimInstanceCreate(ZPrimInstDrawEntry *pPrimInstDrawEntry, const SPrims *pPrim, ZGeomDrawEntry *pGeomDrawEntry);
    bool PrimInstanceCreateStaticShadow(ZPrimInstDrawEntry *pPrimInstDrawEntry, ZGeomDrawEntry *pGeomDrawEntry, const SPrims *pPrim);
    virtual void PrimInstanceFree(ZPrimInstDrawEntry *pPrimInstDrawEntry);
    virtual void TextureFree(ZTextureDrawEntry *pTextureDrawEntry);
    virtual void TextureCreate(ZTextureDrawEntry *pTextureDrawEntry);
    void AddGifChainTexture(ZGifChain *pChain, GSRegister64 *pGSRegs, ZTexturePS2 *pTexture, unsigned long lCurrentTexture, void *pExMemory);
    virtual void UpdateAnimatedTextures();
    virtual void UpdateLight();
    virtual void CreatePrettyLightsBuffer(ZGeomDrawEntry *pGeomDrawEntry, ZBaseGeom **pLights, uint32 lNrLights, float *vAmbientColor, float *vDirectionColor, float *vDirection);
    virtual void UpdateGeomWithKeys();
    virtual void UpdateBoneModifiers();
    virtual void CreateDefaultBones(ZGeomDrawEntry *pGeomDrawEntry, bool bFirstTime, uint32 lFirstBoneNum);
    virtual void BeginShadows();
    virtual void EndShadows();
    virtual void DrawShadow(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, const ZBaseGeom **pReceivers, uint32 lNrReceivers);
    void UpdateBoneModifiersIK();
    void UpdateBoneModifiersIK(ZGeomDrawEntry *pRenderEntryBones);
    void CreateDeformBones();
    void UpdateBoneModifiersIKH0(ZGeomDrawEntry *pRenderEntryBones);
    void UpdateBoneModifiersIKH1(ZGeomDrawEntry *pRenderEntryBones);
    void UpdateBoneModifiersIKH2(ZGeomDrawEntry *pRenderEntryBones);
    uint32 CalcDot3ChainForDots(const SPrimStripsDot3PS2 *pStrips);
    uint32 CalcDot3ChainForColors(const SPrimStripsDot3PS2 *pStrips);
    bool PrimInstanceCreateDot3Mesh(ZPrimInstDrawEntry *pPrimInstDrawEntry, ZGeomDrawEntry *pGeomDrawEntry, const SPrims *pPrim);
    bool PrimInstanceCreateWaterPatch(ZPrimInstDrawEntry *pPrimInstDrawEntry, ZGeomDrawEntry *pGeomDrawEntry, const SPrims *pPrim);
    bool PrimInstanceCreateScatter(ZPrimInstDrawEntry *pPrimInstDrawEntry, ZGeomDrawEntry *pGeomDrawEntry, const SPrims *pPrim);
    void CreateDot3GeomChain(ZVifChain1 *pChain, const float *pVertices, const float *pUVCds, const uint32 *pColors, const ZPrimChunk *pPrimChunks, const bool bColors16, const uint32 *pLightColors, const uint32 *pLightDirections, const SPrimStripsDot3PS2 *pStrips, bool bIsTangentChain);
    bool CalcGSRegs(GSRegister64 *pGifTags, GSRegister64 *pRegs, uint32 lFogColor, uint32 lDrawCon, uint32 lType, uint32 lTextureId, uint32 lAlphaCutoff, bool bUpdateRGB);
    bool CheckPrimLightEnabled(const SPrimDrawSetup *pPrimDrawSetup);
    float BiasToScale(const uint8 uBias, const uint32 uDrawMode);
    const float *GetNormalPlanes(const SPrimStrips *pStrips) const;
    void BuildCasterTextureChain();
    bool GenerateCasterTexture(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, float *mLight, float *vLight, float *vAspects, float *vShear, float *pLightClipPlanes);
    void UnpackAndFixAlign(ZVifChain1 *pChain, const uint16 *pData, const int iNrElems, const int iUpackType, const uint32 vuAddr, const bool bIs16Elems, const bool bEnableMask, const bool bWithSign);
    void AddPrimStripChainStart(ZVifChain1 *pChain, GSRegister64 *pRegsDest, const SPrimStripsPS2 *pStrips);
    void AddBonePrimStripChainStart(ZVifChain1 *pChain, GSRegister64 *pRegsDest, const SPrimDrawSetup *pPrimDrawSetup);
    void AddPrimSpriteChainStart(ZVifChain1 *pChain, GSRegister64 *pRegsDest, const SPrimSpritesArray *pSprites);
    void AddPrimToDMAChain(ZVifChain1 *pChain, uint32 *pPrimChain, const SPrimStripsPS2 *pStrips, uint32 *pLightColors, ZGeomDrawEntry *pGeomDrawEntry);
    void AddBonePrimToDMAChain(ZVifChain1 *pChain, uint32 *pObjectChain, const SPrimBoneStripsPS2 *pStrips, ZGeomDrawEntry *pGeomDrawEntry);
    void AddPrimChunksToDMAChain(ZVifChain1 *pChain, const SPrimStripsPS2 *pStrips, uint32 *pLightColors, bool bIncLightColors, bool bIsCallChain);
    void CalcStripChainStartValues(const SPrimStripsPS2 *pStrips, uint32 *pVU1Control, float *pfBias, float *pfZOffset);
    uint32 CalcSubPrimVU1ChainSize(const SPrimStripsPS2 *pStrips, ZGeomDrawEntry *pGeomDrawEntry);
    uint32 CalcByteSizePrimitiveToLightChain(const SPrimStripsPS2 *pStrips);
    void CreateStripsLightDMAChain(ZVifChain0 *pChain, const SPrimStripsPS2 *pStrips);
    void SetKeyChainFramePointers(ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2, float fFrameNr);

private:
    void Initialize();
    friend class ZOldViewPS2;

    ZRenderPS2 *m_pRenderDraw;
    unsigned char unknown_e03c[0x4];
    GSRegister64 m_ShadowCasterGifTags[4]; // 0xe040
    GSRegister64 m_ShadowCasterRegs[12]; // 0xe060
    GSRegister64 m_ShadowReceiverGifTags[4]; // 0xe0c0
    GSRegister64 m_ShadowReceiverRegs[12]; // 0xe0e0
    GSRegister64 m_AllPassGifTags[4]; // 0xe140
    GSRegister64 m_AllPassRegs[12]; // 0xe160
    GSRegister64 m_MirrorSetAlphaGifTags[4]; // 0xe1c0
    GSRegister64 m_MirrorSetAlphaRegs[12]; // 0xe1e0
    GSRegister64 m_MirrorClearZGifTags[4]; // 0xe240
    GSRegister64 m_MirrorClearZRegs[12]; // 0xe260
    uint32 m_lCurrentTextureCount; // 0xe2c0
    unsigned char unknown_e2c4[0xe2d0 - 0xe2c4];
};

#if !defined(__wasm__)
typedef char check_zolddrawps2_size[(sizeof(void *) != 4 || (sizeof(ZOldDrawPS2) == 0xe2d0)) ? 1 : -1];
#endif

extern float g_mirrorbiaspercent;
extern float g_mirrorbiaslimit;
extern float g_zbiaspercent;
extern bool g_CancelMaterialBreak;

void memsetuint32(uint32 *pDest, uint32 lVal, int lWords);
int32 GenQuadruple(float f1, float f2, float f3, float f4);

#endif
