#if defined(OPENBLOOD_TARGET_PS2)
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/_ps2/zoldviewps2.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sqrt.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/_ps2/leadingbits.h"
#include "engine/system/sync.h"
#include "engine/drawing/watermanager.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/system/abs.h"
#include "engine/system/minmax.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/_ps2/BoneMatFixPS2.h"
#include "engine/drawing/old/_ps2/BoneParentMatPS2.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/shared/vehicles/zvehicle.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/listuser.h"
#include "engine/drawing/old/_ps2/calclightdot3.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/system/_ps2/ps2registers.h"

extern ZWaterManager *g_pWaterManager;

// The lighting VU1 microprogram lives in .vutext, which leaves only the
// assembler's labels. VLightTest_Begin starts the program and InitLightRegs
// names the first instruction of the register-initialisation entry point.
extern const uint8 VLightTest_Begin[];
extern const uint8 InitLightRegs[];
extern const uint8 VProjClip_Begin[];
extern const uint8 GetClipPlane_End[];
extern const uint8 newlight_begin[];
extern const uint8 newlight_end[];

enum EVifCode {
    VIFCODE_UNPACK_CMD = 0x60,
    VIFCODE_UNPACK_USN = 0x4000,
    VIFCODE_UNPACK_MASK = 0x10000000
};

static const uint64 VIF_FLUSH = 0x1100000000000000;
static const uint64 VIF_MSCAL = 0x1400000000000000;

static const uint32 STATIC_SHADOW_PROGRAM = 2;
static const uint64 VIF_UNPACK_TEX_PROJ_PLANES = 0x6804800700000000;

static const uint64 VIF_UNPACK_GS_REGS = 0x6c06801e00000000;
static const uint64 VIF_UNPACK_STRIP_START = 0x6c03801200000000;
static const uint64 VIF_UNPACK_GS_REGS_MASKED = 0x6c06801901000101;
static const uint64 VIF_UNPACK_KEY_SETUP = 0x6c01801701000101;
static const uint64 VIF_UNPACK_DIRECT_LIGHTS = 0x6c07802104000001;
static const uint64 VIF_UNPACK_NORMAL_PLANES = 0x6c02803101000101;
static const uint64 VIF_UNPACK_RIGID_BONE = 0x6804803801000101;
static const uint64 VIF_UNPACK_ANGLE_BLEND = 0x6c03803301000101;
static const uint64 VIF_UNPACK_WOBBLE = 0x6c01803601000101;
static const uint64 VIF_UNPACK_WOBBLE_DYNAMIC = 0x6c01803701000101;
static const uint32 VIFCODE_UNPACK_BIAS = 0x6c018017;
static const uint32 VIFCODE_UNPACK_GIF_TAGS = 0x6c028013;
static const uint32 VIFCODE_UNPACK_DIFFUSE = 0x6e01c018;
static const uint64 VIF_UNPACK_PARTICLE_GS_REGS = 0x6c06801201000101;
static const uint64 VIF_UNPACK_PARTICLE_GIF_TAG = 0x6c01800901000101;
static const uint64 VIF_UNPACK_SPRITE_GS_REGS = 0x6c06001501000101;
static const uint64 VIF_UNPACK_SPRITE_GIF_TAG = 0x6c01000801000101;
static const uint32 VIFCODE_UNPACK_8BIT = 0x6e000000;
static const uint32 VIFCODE_UNPACK_16BIT = 0x6d000000;
static const uint32 VIFCODE_UNPACK_COLUMNS = 0x6c010000;
static const uint32 VIFCODE_UNPACK_LIGHT_BUFFER = 0x70010001;
static const uint32 VU1_COLUMN_ADDRESS = 0x80;
static const uint32 VU0_LIGHT_BUFFER = 0x70000000;
static const uint64 VIF_STCYCL_1_2 = 0x01000102;
static const uint64 VIF_UNPACK_LIGHT_COLORS = 0x750140e7;
static const uint64 VIF_MPG_LIGHT = 0x05000002;
static const int32 LIGHT_BUFFER_COLUMNS = 0x19d;
static const uint32 VIFCODE_UNPACK_HQ_LIGHTS = 0x6c008002;
static const uint32 VIFCODE_UNPACK_BONES = 0x68000000;
static const uint32 VIFCODE_UNPACK_STRIPS = 0x6e008000;
static const uint32 VIFCODE_UNPACK_WEIGHTS = 0x6e00c002;
static const uint32 VIFCODE_MSCAL_HQ = 0x1400000e;
static const uint64 VIF_UNPACK_BONE_LIGHTS = 0x6c07801501000101;
static const uint64 VIF_UNPACK_BONE_BOUNDS = 0x6c02801c01000101;
static const uint64 VIF_FLUSH_BONE_PROGRAM = 0x1400000a11000000;
static const uint64 VIF_UNPACK_BONE_CHUNK_SETUP = 0x6c01800001000101;
static const uint64 VIF_MSCAL_HQ_LIGHTS = 0x1400001000000000;
static const uint64 VIF_MSCAL_BONE_CHUNK_END = 0x1400000c00000000;
static const uint64 VIF_MSCAL_BONE_END = 0x1400001200000000;

static const uint64 VIF_UNPACK_WATER_SCALES = 0x6c01800801000101;
static const uint64 VIF_FLUSH_WATER_PROGRAM = 0x1400000211000000;
static const uint64 VIF_UNPACK_WATER_GRID = 0x6c05800d01000101;
static const uint64 VIF_UNPACK_WATER_WAVES = 0x6c04801201000101;

static const int WATER_PATCH_CHAIN_SIZE = 0x300;
static const int WATER_PATCH_GRID_QUADS = 5;
static const int WATER_PATCH_WAVE_QUADS = 4;

static const uint64 VIF_FLUSH_DOT3_PROGRAM = 0x1400000211000000;
static const uint64 VIF_STROW_STCYCL_1_2 = 0x3000000001000102;
static const uint64 VIF_UNPACK_DOT3_SETUP = 0x6c02800001000101;
static const uint64 VIF_MSCAL_DOT3 = 0x1400000400000000;
static const uint32 VIFCODE_UNPACK_SCATTER_TILES = 0x6c080000;
static const uint32 VIFCODE_UNPACK_MASTER_TILES = 0x6a004000;
static const uint32 VIFCODE_UNPACK_DISTRIBUTION = 0x72004000;
static const uint32 VIFCODE_UNPACK_TILE_GRID = 0x6e00c001;
static const uint32 VIFCODE_OFFSET_SCATTER = 0x20000a3;

static const uint64 VIF_UNPACK_SCATTER_PROGRAM = 0x6c0803e000000000;
static const uint64 VIF_SCATTER_STROW = 0x503f400000000000;
static const uint64 VIF_SCATTER_CONSTANT_TAG = 0x42412;
static const uint64 VIF_UNPACK_TILE_INSTANCES = 0x6c01c00000000000;
static const uint64 VIF_MSCAL_SCATTER = 0x1400000200000000;
static const uint64 VIF_MSCAL_SCATTER_END = 0x1400000400000000;
static const uint64 VIF_STMASK_SCATTER = 0x3f3f3f3f20000000;

static const uint64 GIF_TAG_AD_THREE = 0x1000000000000003;
static const uint64 GS_ALPHA_1_BLEND = 0x44;
static const uint64 GS_TEST_1_BASE = 0x7100d;

// Amount of per-object wobble applied to dynamic geometry, one factor per
// directional component.
float g_pWobbleDynamic[4] = { 0.f, 0.f, 0.f, 0.f };
bool g_CancelMaterialBreak = false;
uint32 g_DummyTexture[8] = { 0x8010, 0x8000000, 0, 0, 0, 0, 0, 0 };
uint32 g_DummyTextureChain[64];
uint32 g_WhiteChunk[64];
uint32 g_WhiteChunkMirrors[64];
uint32 g_lNumExAllocs = 0;
float g_mirrorbiaslimit = 0.1f;
float g_mirrorbiaspercent = 0.19f;
float g_zbiaspercent = 0.2f;

// A chain packet carries raw float bit patterns, so the value has to reach
// Add32 as an integer.
static inline uint32 FloatBits(const float &fValue) {
    return reinterpret_cast<const uint32 &>(fValue);
}

static inline uint32 FloatValueBits(float fValue) {
    return *reinterpret_cast<uint32 *>(&fValue);
}

static const uint32 PRIM_HANDLE_MASK = 0x7fffffff;

static inline void ResolvePrimVariant(const SPrims *&pPrim) {
    uint32 lHandleValue = static_cast<const SPrimBoneStripVariant *>(pPrim)->lPrim;
    if (static_cast<int32>(lHandleValue) < 0) {
        pPrim = reinterpret_cast<const SPrims *>(lHandleValue & PRIM_HANDLE_MASK);
    } else {
        pPrim = g_apPrimHandleToPointerTable[lHandleValue];
    }
}

static inline const SPrims *PrimHandlePointer(uint32 lHandleValue) {
    const SPrims *pPrim = g_apPrimHandleToPointerTable[lHandleValue & PRIM_HANDLE_MASK];
    return pPrim;
}

static inline uint32 RoomFogColor() {
    uint32 lCol = 0;
    if (g_pEngineData->m_pRoot) {
        lCol = g_pEngineData->m_pRoot->m_lFogColor;
    }
    return lCol;
}

// Texture level placement, shared by MakeLocations and InsertMiniLevels.
STexLevLoc sTexLevLoc[12];

// Entry offset of the InitLightRegs microprogram inside the VLightTest
// program, in instructions.
static const unsigned long iInitLightRegsExecute =
    (reinterpret_cast<uint32>(&InitLightRegs[0]) - reinterpret_cast<uint32>(&VLightTest_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;

// 0x00299e1c: ZPrimDrawEntry::GetDrawInfo (640 bytes)
void ZPrimDrawEntry::GetDrawInfo(ZOldDrawInfo *pDrawInfo) const {
    const SPrims *pPrim = m_pPrim;
    if (pPrim->lType == PRIMTYPE_STRIPS || pPrim->lType == PRIMTYPE_STRIPS_DOT3 || pPrim->lType == PRIMTYPE_WIRE_STRIPS || pPrim->lType == PRIMTYPE_SPLINES || pPrim->lType == PRIMTYPE_BONE_STRIPS || pPrim->lType == PRIMTYPE_BONE_VARIANT || pPrim->lType == PRIMTYPE_SHADOW_MESH) {
        if (pPrim->lDrawEntryId == 0) {
            return;
        }
        const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(pPrim);
        if (m_pPrim->lType == PRIMTYPE_BONE_VARIANT) {
            const SPrimBoneStripVariant *pVariant = static_cast<const SPrimBoneStripVariant *>(pPrim);
            pStrips = static_cast<const SPrimStripsPS2 *>(ResolvePrim(pVariant->lPrim));
        } else if (m_pPrim->lType == PRIMTYPE_SHADOW_MESH) {
            const SPrimShadowMesh *pShadowMesh = static_cast<const SPrimShadowMesh *>(pPrim);
            if (pPrim->lTextureId) {
                pDrawInfo->m_lStaticTexturedShadowTriangles += pShadowMesh->lNumTriangles;
            } else {
                pDrawInfo->m_lStaticUntexturedShadowTriangles += pShadowMesh->lNumTriangles;
            }
            return;
        }
        if (pStrips->lType == PRIMTYPE_BONE_STRIPS) {
            pDrawInfo->m_lNrBonePrims++;
            const ZPrimChunkBones *pPrimChunks = reinterpret_cast<const ZPrimChunkBones *>(ResolvePrim(pStrips->lPrimChunks));
            pDrawInfo->m_lNrBoneChunks += pStrips->lNrChunks;
            if (pStrips->lTextureId) {
                pDrawInfo->AddUsedBoneTexture(pStrips->lTextureId);
            }
            for (uint32 c = 0; c != pStrips->lNrChunks; c++) {
                if (pPrimChunks->m_lNrElems >= 0x44 || pPrimChunks->m_lNrElems < (pPrimChunks->m_lNrStrips << 1)) {
                    ZDebugBreak();
                }
                uint32 lNrTriangles = pPrimChunks->m_lNrElems - (pPrimChunks->m_lNrStrips << 1);
                pDrawInfo->m_lNrTrianglesBones += lNrTriangles;
                pDrawInfo->m_lNrBoneVertices += pPrimChunks->m_lNrElems;
                pPrimChunks++;
            }
            return;
        }
        const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(pStrips->lPrimChunks));
        for (uint32 c = 0; c != pStrips->lNrChunks; c++) {
            if (pPrimChunks->m_lNrElems >= 0x3f || pPrimChunks->m_lNrElems < (pPrimChunks->m_lNrStrips << 1)) {
                ZDebugBreak();
            }
            uint32 lNrTriangles = pPrimChunks->m_lNrElems - (pPrimChunks->m_lNrStrips << 1);
            if (m_pPrim->lType != PRIMTYPE_STRIPS_DOT3) {
                pDrawInfo->m_lNrTriangles += lNrTriangles;
            } else {
                pDrawInfo->m_lNrDot3Triangles += lNrTriangles;
            }
            pPrimChunks++;
        }
    }
}

// 0x0029a09c: ZOldDrawPS2::ZOldDrawPS2 (52 bytes)
ZOldDrawPS2::ZOldDrawPS2() {
    Initialize();
}

// 0x0029a0d0: ZOldDrawPS2::Initialize (664 bytes)
void ZOldDrawPS2::Initialize() {
    m_pRenderDraw = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    for (uint32 a = 0; a != 64; a++) {
        g_WhiteChunkMirrors[a] = 0x007f7f7f;
    }
    for (uint32 a = 0; a != 64; a++) {
        g_WhiteChunk[a] = 0x80808080;
    }
    uint32 lDummyTextureBlock = (m_pRenderDraw->GetSetup()->GetTextureEnd() - 0x340) >> 6;
    ZGifChain Chain(g_DummyTextureChain, 0x10);
    Chain.BeginCntPacket(0);
    Chain.AddReg(GS_REG_TRXPOS, 0);
    Chain.AddReg(GS_REG_TRXPOS, 0);
    Chain.AddReg(GS_REG_TRXPOS, 0);
    Chain.EndPacket();
    Chain.BeginCntPacket(0);
    Chain.BeginGifPacket(&g_GifTagRegsADNoEop);
    Chain.AddReg(GS_REG_BITBLTBUF, lDummyTextureBlock);
    Chain.AddReg(GS_REG_TRXREG, 0x14);
    Chain.AddReg(GS_REG_TRXDIR, 0);
    Chain.EndGifPacket();
    Chain.EndPacket();
    Chain.AddRefPacket(g_DummyTexture, 0x11, 0);
    Chain.BeginRetPacket(0);
    Chain.Add64((static_cast<uint64>(1) << 60) | 3);
    Chain.Add64(GIF_REG_AD);
    Chain.EndPacket();
}

// 0x0029a368: ZOldDrawPS2::NewView (116 bytes)
ZRenderViewBase *ZOldDrawPS2::NewView(ZRender *pRender, uint32 lViewNumber, uint32 lViewId) {
    return new ZOldViewPS2(pRender, this, lViewNumber, lViewId);
}

// 0x0029a3dc: ZOldDrawPS2::CreateTables (320 bytes)
void ZOldDrawPS2::CreateTables() {
    if (!m_pTextures) {
        m_pTextures = new ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pPrims) {
        m_pPrims = new ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pPrimInsts) {
        m_pPrimInsts = new ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pLights) {
        m_pLights = new ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pMatrices) {
        m_pMatrices = new ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>(0, &m_Allocator);
    }
    ZOldDrawBase::CreateTables();
    BuildCasterTextureChain();
}

// 0x0029a51c: ZOldDrawPS2::Flush (68 bytes)
void ZOldDrawPS2::Flush() {
    m_pRenderDraw->WaitVU0Done();
    m_pRenderDraw->WaitVU1Done();
    ZOldDrawBase::Flush();
}

// 0x0029a560: ZOldDrawPS2::OutOfMemory (12 bytes)
void ZOldDrawPS2::OutOfMemory() {
    ZDebugBreak();
}

// 0x0029a56c: ZOldDrawPS2::Update (32 bytes)
void ZOldDrawPS2::Update(ZRender *pUpdateRender) {
    m_lCurrentTextureCount = 0;
    ZOldDrawBase::Update(pUpdateRender);
}

inline float ZTextureBase::GetOffsetX() const {
    if (m_fMoveSpeed[0] == 0.0f) {
        return m_fOffset[0];
    }
    float fOffset = m_fOffset[0] + m_fMoveSpeed[0] * g_pSysInterface->FrameTime;
    return fOffset - static_cast<float>(fOffset < 0.0f ? static_cast<int32>(fOffset) - 1 : static_cast<int32>(fOffset));
}

inline float ZTextureBase::GetOffsetY() const {
    if (m_fMoveSpeed[1] == 0.0f) {
        return m_fOffset[1];
    }
    float fOffset = m_fOffset[1] + m_fMoveSpeed[1] * g_pSysInterface->FrameTime;
    return fOffset - static_cast<float>(fOffset < 0.0f ? static_cast<int32>(fOffset) - 1 : static_cast<int32>(fOffset));
}

// 0x0029a58c: ZOldDrawPS2::UpdateAnimatedTextures (676 bytes)
void ZOldDrawPS2::UpdateAnimatedTextures() {
    for (uint32 i = 0; i != m_ScrollTextures.Count(); i++) {
        ZTextureDrawEntryPS2 *pTextureDrawEntryPS2 = static_cast<ZTextureDrawEntryPS2 *>(m_ScrollTextures[i]);
        pTextureDrawEntryPS2->m_Setup[0].m_Attrips[0] = pTextureDrawEntryPS2->m_pTexture->GetOffsetX();
        pTextureDrawEntryPS2->m_Setup[0].m_Attrips[1] = pTextureDrawEntryPS2->m_pTexture->GetOffsetY();
        pTextureDrawEntryPS2->m_Setup[1].m_Attrips[0] = pTextureDrawEntryPS2->m_Setup[0].m_Attrips[0];
        pTextureDrawEntryPS2->m_Setup[1].m_Attrips[1] = pTextureDrawEntryPS2->m_Setup[0].m_Attrips[1];
    }
    for (uint32 i = 0; i != m_AnimTextures.Count(); i++) {
        ZTextureDrawEntryPS2 *pTextureDrawEntryPS2 = static_cast<ZTextureDrawEntryPS2 *>(m_AnimTextures[i]);
        uint32 lTextureFrameNumber = pTextureDrawEntryPS2->m_pTexture->AnimData()[0];
        pTextureDrawEntryPS2->m_lTextureFrameNr = static_cast<int32>(fast_mod(static_cast<float>(g_pSysInterface->FrameTime) * 25.0f, static_cast<float>(lTextureFrameNumber - 1)));
    }
}

// The recovered SDK headers do not carry a prototype for the klib cache
// control service yet, so state its original C interface here.
extern "C" int FlushCache(int mode);

// 0x0029a830: ZOldDrawPS2::RoomCreate (32 bytes)
// The generic drawing base registers the room and its draw entries; the PS2
// backend then flushes the instruction cache through the klib syscall.
void ZOldDrawPS2::RoomCreate(ZRoomDrawEntry *pRoomDrawEntry) {
    ZOldDrawBase::RoomCreate(pRoomDrawEntry);
    FlushCache(0);
}

// 0x0029a850: CalcExtBufQuadSize (16 bytes)
uint32 CalcExtBufQuadSize(const uint32 uNumMipMaps) {
    return uNumMipMaps * 7 - 6;
}

// 0x0029a860: ZOldDrawPS2::TextureCreate (456 bytes)
void ZOldDrawPS2::TextureCreate(ZTextureDrawEntry *pTextureDrawEntry) {
    ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    uint32 lLargestTexture = pSetup->GetLargestAllowedTexture() >> 8;
    uint32 lTextureMemStart = pSetup->GetTextureStart() >> 6;
    ZTexturePS2 *pTexture = static_cast<ZTexturePS2 *>(pTextureDrawEntry->m_pTexture);
    uint32 lTextureDest1 = lTextureMemStart + lLargestTexture;
    uint32 lMipLevels = pTexture->GetMipLevels();
    void *pExTextureMemory0 = 0;
    void *pExTextureMemory1 = 0;
    if (lMipLevels > 1) {
        const uint32 uExtChainSizeQuads = CalcExtBufQuadSize(lMipLevels);
        pExTextureMemory0 = Alloc(uExtChainSizeQuads << 5, 0, 0);
        if (pExTextureMemory0) {
            g_lNumExAllocs++;
            pExTextureMemory1 = static_cast<uint8 *>(pExTextureMemory0) + (uExtChainSizeQuads << 4);
        }
    }
    ZTextureDrawEntryPS2 *pTextureDrawEntryPS2 = static_cast<ZTextureDrawEntryPS2 *>(pTextureDrawEntry);
    ZGifChain Chain1(pTextureDrawEntryPS2->m_Setup[0].m_GifChain, 0xf);
    memcpy(pTextureDrawEntryPS2->m_Setup[0].m_GifSetRegs, m_pRenderDraw->m_GifSetRegs, sizeof(m_pRenderDraw->m_GifSetRegs));
    AddGifChainTexture(&Chain1, pTextureDrawEntryPS2->m_Setup[0].m_GifSetRegs, pTexture, lTextureMemStart, pExTextureMemory0);
    ZGifChain Chain2(pTextureDrawEntryPS2->m_Setup[1].m_GifChain, 0xf);
    memcpy(pTextureDrawEntryPS2->m_Setup[1].m_GifSetRegs, m_pRenderDraw->m_GifSetRegs, sizeof(m_pRenderDraw->m_GifSetRegs));
    AddGifChainTexture(&Chain2, pTextureDrawEntryPS2->m_Setup[1].m_GifSetRegs, pTexture, lTextureDest1, pExTextureMemory1);
    memset(pTextureDrawEntryPS2->m_Setup[0].m_Attrips, 0, sizeof(pTextureDrawEntryPS2->m_Setup[0].m_Attrips));
    memset(pTextureDrawEntryPS2->m_Setup[1].m_Attrips, 0, sizeof(pTextureDrawEntryPS2->m_Setup[1].m_Attrips));
}

static inline bool IsBloatTexPacket(const uint32 uTransSize, const bool bGotPalette) {
    return (uTransSize < 8 && bGotPalette) || (uTransSize < 17 && !bGotPalette);
}

// 0x0029aa28: ZOldDrawPS2::TextureFree (312 bytes)
void ZOldDrawPS2::TextureFree(ZTextureDrawEntry *pTextureDrawEntry) {
    ZTextureDrawEntryPS2 *pTextureDrawEntryPS2 = static_cast<ZTextureDrawEntryPS2 *>(pTextureDrawEntry);
    ZTexturePS2 *pTexture = static_cast<ZTexturePS2 *>(pTextureDrawEntry->m_pTexture);
    const bool bGotPalette = pTexture->m_lOffsetPaletteData != 0;
    const uint32 uShift = bGotPalette ? (pTexture->m_lNrColors < 17 ? 5 : 4) : 2;
    const uint32 uTransSize = ((pTexture->GetSizeX() * pTexture->GetSizeY()) >> uShift) + (bGotPalette ? (pTexture->m_lNrColors < 17 ? 4 : 64) : 0);
    const bool bBloatTexPacket = IsBloatTexPacket(uTransSize, bGotPalette);
    const bool bForcePalette = bGotPalette || bBloatTexPacket;
    const uint64 *pDmaTag = bForcePalette ? &pTextureDrawEntryPS2->m_Setup[0].m_GifChain[26] : &pTextureDrawEntryPS2->m_Setup[0].m_GifChain[12];
    const uint32 uID = (pDmaTag[0] >> 28) & 7;
    if (uID != 2) {
        return;
    }
    const uint32 lMipLevels = pTexture->GetMipLevels();
    g_lNumExAllocs--;
    Free(reinterpret_cast<void *>(static_cast<int64>(pDmaTag[0] >> 32) & 0x7fffffff), CalcExtBufQuadSize(lMipLevels) << 5);
}

// 0x0029ab60: MakeBufWidth (60 bytes)
uint32 MakeBufWidth(const int32 dimX, const bool bIndexColor) {
    if (bIndexColor) {
        return (dimX + 127) / 128 * 2;
    }
    return (dimX + 63) / 64;
}

// 0x0029ab9c: ZOldDrawPS2::AddGifChainTexture (2284 bytes)
void ZOldDrawPS2::AddGifChainTexture(ZGifChain *pChain, GSRegister64 *pGSRegs, ZTexturePS2 *pTexture, unsigned long lCurrentTexture, void *pExMemory) {
    const bool bIsNormalMap = pTexture->m_bIsNormalMap;
    const bool bGotPalette = pTexture->m_lOffsetPaletteData != 0;
    uint64 lTextureStart = bIsNormalMap ? lCurrentTexture + 28 : bGotPalette ? lCurrentTexture + 4
                                                                             : lCurrentTexture;
    const uint64 lNrColors = pTexture->m_lNrColors;
    const int32 top_dimX = pTexture->GetSizeX();
    const int32 top_dimY = pTexture->GetSizeY();
    const uint32 uShift = bGotPalette ? (lNrColors < 17 ? 5 : 4) : 2;
    const uint32 uQTopSize = (top_dimX * top_dimY) >> uShift;
    const uint32 uNumLevels = pExMemory ? pTexture->GetMipLevels() : 1;
    const uint32 uTransSize = bGotPalette ? (lNrColors < 17 ? uQTopSize + 4 : uQTopSize + 64) : uQTopSize;
    const bool bBloatTexPacket = IsBloatTexPacket(uTransSize, bGotPalette);
    const bool bForcePalette = bGotPalette || bBloatTexPacket;
    if (bForcePalette) {
        int32 palW;
        int32 palH;
        if (lNrColors < 17 || bBloatTexPacket) {
            palW = 8;
            palH = bBloatTexPacket ? 4 : 2;
        } else {
            palW = 16;
            palH = 16;
        }
        if (bIsNormalMap) {
            if (lNrColors < 17) {
                palW *= 5;
            } else {
                palW *= 3;
                palH *= 2;
            }
        }
        const uint32 uQPal = palW * palH / 4;
        pChain->BeginPacket();
        pChain->Add32(DMATAG_CNT);
        pChain->Add32(0);
        pChain->Add64(0);
        pChain->AddReg(GS_REG_BITBLTBUF, (lCurrentTexture << 32) | (static_cast<uint64>(1) << 48));
        pChain->AddReg(GS_REG_TRXREG, (static_cast<uint64>(palH) << 32) | palW);
        pChain->AddReg(GS_REG_TRXDIR, 0);
        pChain->Add64(GIF_TAG_IMAGE | uQPal);
        pChain->Add64(0);
        pChain->EndPacket();
        const void *pPal = reinterpret_cast<const void *>(bGotPalette ? pTexture->m_lOffsetPaletteData : pTexture->m_lOffsetTextureData);
        pChain->Add32(uQPal | DMATAG_REF);
        pChain->Add32(reinterpret_cast<uint32>(pPal));
        pChain->Add64(0);
    }
    uint32 uQsize = uQTopSize >> 2;
    const uint128 *pData = reinterpret_cast<const uint128 *>(pTexture->m_lOffsetTextureData) + uQTopSize;
    MakeLocations(top_dimX, top_dimY, bGotPalette ? (lNrColors < 17 ? 3 : 2) : 0);
    for (int32 i = 0; i < uNumLevels; i++) {
        const bool bLast = i == uNumLevels - 1;
        const int32 mip_index = bLast ? 0 : i + 1;
        const STexLevLoc &sTexLoc = sTexLevLoc[mip_index];
        if (bLast) {
            uQsize = uQTopSize;
            pData = reinterpret_cast<const uint128 *>(pTexture->m_lOffsetTextureData);
        }
        pChain->BeginPacket();
        pChain->Add32(DMATAG_CNT);
        pChain->Add32(0);
        pChain->Add64(0);
        if ((bForcePalette || i > 0) && i != 1) {
            pChain->Add64(GIF_TAG_AD_THREE);
            pChain->Add64(GIF_REG_AD);
        }
        pChain->AddReg(GS_REG_BITBLTBUF, (static_cast<uint64>(sTexLoc.up_mode) << 56) | (static_cast<uint64>(sTexLoc.buffer_width) << 48) | ((lTextureStart + sTexLoc.block) << 32));
        pChain->AddReg(GS_REG_TRXREG, (static_cast<uint64>(sTexLoc.up_dimY) << 32) | sTexLoc.up_dimX);
        pChain->AddReg(GS_REG_TRXDIR, 0);
        pChain->Add64(uQsize | (bLast ? GIF_TAG_IMAGE | GIF_TAG_EOP : GIF_TAG_IMAGE));
        pChain->Add64(0);
        pChain->EndPacket();
        pChain->Add32(uQsize | DMATAG_REF);
        pChain->Add32(reinterpret_cast<uint32>(pData));
        pChain->Add64(0);
        pData += uQsize;
        uQsize >>= 2;
        if (i == 0 && !bLast) {
            pChain->BeginPacket();
            pChain->Add32(DMATAG_NEXT);
            pChain->Add32(reinterpret_cast<uint32>(pExMemory));
            pChain->Add64(0);
            pChain->Add64(GIF_TAG_AD_THREE);
            pChain->Add64(GIF_REG_AD);
            pChain->EndPacket();
            pChain->SetBuffer(pExMemory, CalcExtBufQuadSize(uNumLevels));
        }
    }
    pChain->BeginPacket();
    pChain->Add32(DMATAG_RET);
    pChain->Add32(0);
    pChain->Add64(0);
    pChain->Add64(GIF_TAG_AD_THREE);
    pChain->Add64(GIF_REG_AD);
    pChain->EndPacket();
    const uint32 tbw = MakeBufWidth(top_dimX, bGotPalette);
    const uint32 tw = HighestBit(top_dimX);
    const uint32 th = HighestBit(top_dimY);
    const int32 mode = bGotPalette ? (lNrColors < 17 ? 20 : 19) : 0;
    pGSRegs[2] = (lCurrentTexture << 37) | (static_cast<uint64>(bGotPalette ? 0x08000001 : 1) << 34) | (static_cast<uint64>((1 << th) < top_dimY ? th + 1 : th) << 30) | (static_cast<uint64>((1 << tw) < top_dimX ? tw + 1 : tw) << 26) | (static_cast<uint64>(mode) << 20) | (static_cast<uint64>(tbw) << 14) | lTextureStart;
    pGSRegs[4] = (static_cast<uint64>(pTexture->m_K) << 32) | (static_cast<uint64>(pTexture->m_L) << 19) | (static_cast<uint64>(pTexture->m_MMin) << 6) | (static_cast<uint64>(pTexture->m_MMag) << 5) | (static_cast<uint64>(static_cast<int32>(uNumLevels - 1)) << 2);
    const uint32 bp1 = lTextureStart + sTexLevLoc[1].block;
    const uint32 bw1 = MakeBufWidth(top_dimX >> 1, bGotPalette);
    const uint32 bp2 = lTextureStart + sTexLevLoc[2].block;
    const uint32 bw2 = MakeBufWidth(top_dimX >> 2, bGotPalette);
    const uint32 bp3 = lTextureStart + sTexLevLoc[3].block;
    const uint32 bw3 = MakeBufWidth(top_dimX >> 3, bGotPalette);
    const uint32 bp4 = lTextureStart + sTexLevLoc[4].block;
    const uint32 bw4 = MakeBufWidth(top_dimX >> 4, bGotPalette);
    const uint32 bp5 = lTextureStart + sTexLevLoc[5].block;
    const uint32 bw5 = MakeBufWidth(top_dimX >> 5, bGotPalette);
    const uint32 bp6 = lTextureStart + sTexLevLoc[6].block;
    const uint32 bw6 = MakeBufWidth(top_dimX >> 6, bGotPalette);
    pGSRegs[6] = (static_cast<uint64>(bw3) << 54) | (static_cast<uint64>(bp3) << 40) | (static_cast<uint64>(bw2) << 34) | (static_cast<uint64>(bp2) << 20) | (static_cast<uint64>(bw1) << 14) | bp1;
    pGSRegs[8] = (static_cast<uint64>(bw6) << 54) | (static_cast<uint64>(bp6) << 40) | (static_cast<uint64>(bw5) << 34) | (static_cast<uint64>(bp5) << 20) | (static_cast<uint64>(bw4) << 14) | bp4;
}

// 0x0029b488: MakeLocations (944 bytes)
void MakeLocations(const int32 width, const int32 height, const int32 mode) {
    int32 min_subwidth = 8;
    int32 min_subheight = 8;
    int32 proc_width = width;
    int32 proc_height = height;
    switch (mode) {
    case 1:
        proc_width = height;
        proc_height = width >> 1;
        min_subheight = 4;
        break;
    case 2:
        proc_width = width >> 1;
        proc_height = height >> 1;
        min_subwidth = 4;
        min_subheight = 4;
        break;
    case 3:
        proc_width = height >> 1;
        proc_height = width >> 2;
        min_subwidth = 4;
        min_subheight = 2;
        break;
    case 0:
        break;
    }
    int32 level_number = 0;
    int32 page_number = 0;
    while (proc_width >= 0x40 && proc_height >= 0x20) {
        sTexLevLoc[level_number].block = page_number << 5;
        page_number += proc_width * proc_height / 2048;
        level_number++;
        proc_width >>= 1;
        proc_height >>= 1;
    }
    if (proc_height < 0x20) {
        const uint32 block_offs[5] = { 0x0, 0x2, 0x8, 0xa, 0x1a };
        InsertMiniLevels(block_offs, 5, level_number, page_number, proc_width, proc_height, min_subwidth, min_subheight, false);
    } else {
        const uint32 block_offs[8] = { 0x0, 0x1, 0x4, 0x5, 0x10, 0x11, 0x14, 0x15 };
        InsertMiniLevels(block_offs, 8, level_number, page_number, proc_width, proc_height, min_subwidth, min_subheight, true);
    }
    int32 width_ = width;
    int32 height_ = height;
    int32 cur_level = 0;
    do {
        STexLevLoc *pTexLoc = &sTexLevLoc[cur_level++];
        pTexLoc->up_dimX = width_;
        pTexLoc->up_dimY = height_;
        pTexLoc->up_mode = GS_PSMCT32;
        const bool b4HorzSwizzable = (width_ & 0x7f) == 0 || ((width_ & 0x1f) == 0 && width_ < 0x80);
        const bool b4VertSwizzable = (height_ & 0x7f) == 0 || ((height_ & 0xf) == 0 && height_ < 0x80);
        const bool b8HorzSwizzable = (width_ & 0xf) == 0;
        const bool b8VertSwizzable = (height_ & 0x3) == 0;
        const bool b16HorzSwizzable = (width_ & 0x3f) == 0 || ((width_ & 0xf) == 0 && width_ < 0x40);
        const bool b16VertSwizzable = (height_ & 0x3f) == 0 || ((height_ & 0x7) == 0 && height_ < 0x40);
        const bool bSwizzable = (mode == 3 && b4HorzSwizzable && b4VertSwizzable) || (mode == 2 && b8HorzSwizzable && b8VertSwizzable) || (mode == 1 && b16HorzSwizzable && b16VertSwizzable);
        switch (mode) {
        case 1:
            if (bSwizzable) {
                pTexLoc->up_dimX = height_;
                pTexLoc->up_dimY = width_ >> 1;
            } else {
                pTexLoc->up_mode = GS_PSMCT16;
            }
        case 2:
            if (bSwizzable) {
                pTexLoc->up_dimX = width_ >> 1;
                pTexLoc->up_dimY = height_ >> 1;
            } else {
                pTexLoc->up_mode = GS_PSMT8;
            }
            break;
        case 3:
            if (bSwizzable) {
                pTexLoc->up_dimX = height_ >> 1;
                pTexLoc->up_dimY = width_ >> 2;
            } else {
                pTexLoc->up_mode = GS_PSMT4;
            }
            break;
        }
        pTexLoc->buffer_width = MakeBufWidth(pTexLoc->up_dimX, static_cast<uint32>(pTexLoc->up_mode - 2) < 2);
        width_ >>= 1;
        height_ >>= 1;
    } while (width_ >= 8 && height_ >= 8);
}

// 0x0029b838: InsertMiniLevels (244 bytes)
uint32 InsertMiniLevels(const uint32 *block_offs, const uint32 bl_offs_len, uint32 level_number, const uint32 page_number, uint32 proc_width, uint32 proc_height, const uint32 min_subwidth, const uint32 min_subheight, const bool select_width) {
    const uint32 uConsLastPages = !select_width ? (proc_width + 0x3f) >> 6 : (proc_height + 0x1f) >> 5;
    const uint32 uBlockNr = page_number << 5;
    int32 dim_sum = 0;
    while (proc_width >= min_subwidth && proc_height >= min_subheight) {
        STexLevLoc &texLoc = sTexLevLoc[level_number++];
        const uint32 index = dim_sum >> 3;
        if (!select_width && proc_height == 2 && proc_width > 16 && index == bl_offs_len - 1) {
            const uint32 uPrevLevelCrossesNumPages = ((proc_width << 1) + 0x3f) >> 6;
            const uint32 uLowerLeftBlockNumber = block_offs[bl_offs_len - 2];
            texLoc.block = uBlockNr + (uPrevLevelCrossesNumPages << 5) + uLowerLeftBlockNumber;
        } else {
            texLoc.block = block_offs[index] + uBlockNr;
        }
        const int32 iAdder = select_width ? proc_width : proc_height;
        dim_sum += iAdder < 8 ? 8 : iAdder;
        proc_width >>= 1;
        proc_height >>= 1;
    }
    return uConsLastPages;
}

// 0x0029b92c: ZOldDrawPS2::UpdateDynamic (504 bytes)
void ZOldDrawPS2::UpdateDynamic() {
    if (g_pWaterManager) {
        g_pWaterManager->FrameUpdate(g_pSysInterface->FrameTime);
    }
    g_pWobbleDynamic[0] = g_pSysInterface->FrameTime;
    ZOldDrawBase::UpdateDynamic();
    CreateDeformBones();
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it;
    for (it = m_ActiveBoneGeoms.begin(); it != m_ActiveBoneGeoms.end(); ++it) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        ZBoneModifyBase *pBoneModify = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->GetGeom())->GetBoneModifier();
        float *pBoundingBox = pGeomDrawEntry->BoundingBox();
        v3copy(pBoundingBox, pBoneModify->m_vCenter);
        v3copy(pBoundingBox + 4, pBoneModify->m_vSize);
        CalcBoneLightSources(pGeomDrawEntry);
    }
}

// 0x0029bb24: ZOldDrawPS2::UpdateGeomWithKeys (300 bytes)
void ZOldDrawPS2::UpdateGeomWithKeys() {
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it = m_GeomsWithKeys.begin();
    while (it != m_GeomsWithKeys.end()) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        if (!pGeomDrawEntry->IsActive()) {
            m_GeomsWithKeys.erase(it);
        } else {
            ++it;
            ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
            for (uint32 i = 0; i != pGeomDrawEntry->m_lNrActivePrimInstances; i++) {
                ZPrimInstDrawEntry *pPrimInstDrawEntry = pActivePrimInstances++->m_pPrimInstDrawEntry;
                if (pPrimInstDrawEntry) {
                    SetKeyChainFramePointers(static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstDrawEntry), pGeomDrawEntry->m_fFrameNr);
                }
            }
        }
    }
}

// 0x0029bc50: ZOldDrawPS2::SetKeyChainFramePointers (772 bytes)
void ZOldDrawPS2::SetKeyChainFramePointers(ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2, float fFrameNr) {
    uint32 *pDMAChain = pPrimInstDrawEntryPS2->m_pDMAChain;
    if (!pDMAChain) {
        return;
    }
    const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(pPrimInstDrawEntryPS2->m_pPrimDrawEntry->m_pPrim);
    const SPrimKeyHeader *pKeyHeader = reinterpret_cast<const SPrimKeyHeader *>(ResolvePrim(pStrips->lKeys));
    const SPrimKey *pPrimKey = reinterpret_cast<const SPrimKey *>(pKeyHeader + 1);
    fFrameNr = (fFrameNr - pKeyHeader->lFrameStart) / pKeyHeader->lFrameStep;
    if (fFrameNr < 0.0f) {
        return;
    }
    int32 lFrameNr = static_cast<int32>(fFrameNr);
    fFrameNr -= lFrameNr;
    pPrimKey += lFrameNr;
    const uint32 *pKeyColors0 = reinterpret_cast<const uint32 *>(ResolvePrim(pPrimKey->lColors));
    bool bIncCol0 = true;
    if (!pKeyColors0) {
        bIncCol0 = false;
        pKeyColors0 = g_WhiteChunk;
    }
    const float *pKeyVertices0 = reinterpret_cast<const float *>(ResolvePrim(pPrimKey->lVertices));
    const float *pKeyUVCds0 = reinterpret_cast<const float *>(ResolvePrim(pPrimKey->lUVCds));
    if (lFrameNr < pKeyHeader->lNrKeys - 1) {
        pPrimKey++;
    }
    const uint32 *pKeyColors1 = reinterpret_cast<const uint32 *>(ResolvePrim(pPrimKey->lColors));
    bool bIncCol1 = true;
    if (!pKeyColors1) {
        bIncCol1 = false;
        pKeyColors1 = g_WhiteChunk;
    }
    const float *pKeyVertices1 = reinterpret_cast<const float *>(ResolvePrim(pPrimKey->lVertices));
    const float *pKeyUVCds1 = reinterpret_cast<const float *>(ResolvePrim(pPrimKey->lUVCds));
    pDMAChain[6] = FloatBits(fFrameNr);
    pDMAChain += 0x30 / 4;
    if (pStrips->lDrawMode & PRIMDRAWMODE_ANGLE_BLEND) {
        pDMAChain += 0x40 / 4;
    }
    if (pStrips->lDrawMode & PRIMDRAWMODE_WOBBLE) {
        pDMAChain += 0x30 / 4;
    }
    const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(pStrips->lPrimChunks));
    for (uint32 i = 0; i != pStrips->lNrChunks; i++) {
        pDMAChain[1] = reinterpret_cast<uint32>(pKeyColors0);
        pDMAChain[5] = reinterpret_cast<uint32>(pKeyColors1);
        pDMAChain[0x11] = reinterpret_cast<uint32>(pKeyVertices0);
        pDMAChain[0x15] = reinterpret_cast<uint32>(pKeyUVCds0);
        pDMAChain[0x19] = reinterpret_cast<uint32>(pKeyVertices1);
        pDMAChain[0x1d] = reinterpret_cast<uint32>(pKeyVertices1 + 8);
        pDMAChain[0x21] = reinterpret_cast<uint32>(pKeyUVCds1);
        pDMAChain[0x25] = reinterpret_cast<uint32>(pKeyUVCds1 + 8);
        pDMAChain += 0xf0 / 4;
        if (bIncCol0) {
            pKeyColors0 += pPrimChunks->m_lNrElems;
        }
        if (bIncCol1) {
            pKeyColors1 += pPrimChunks->m_lNrElems;
        }
        pKeyVertices0 += pPrimChunks->m_lDMAVertexSize * 4;
        pKeyVertices1 += pPrimChunks->m_lDMAVertexSize * 4;
        pKeyUVCds0 += pPrimChunks->m_lDMAUVSize * 4;
        pKeyUVCds1 += pPrimChunks->m_lDMAUVSize * 4;
        pPrimChunks++;
    }
}

// 0x0029bf54: ZOldDrawPS2::UpdateBoneModifiers (20 bytes)
void ZOldDrawPS2::UpdateBoneModifiers() {
    UpdateBoneModifiersIK();
}

// 0x0029bf68: ZOldDrawPS2::UpdateBoneModifiersIK (756 bytes)
void ZOldDrawPS2::UpdateBoneModifiersIK() {
    FlushCache(0);
    m_pRenderDraw->WaitVU0Done();
    InitParentBoneDmaSimple();
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it;
    int heroCount = 0;
    int humanCount = 0;
    int itemCount = 0;
    {
        ZGeomDrawEntry *heroes[8];
        ZGeomDrawEntry *humans[256];
        ZGeomDrawEntry *items[256];
        int c;
        it = m_ActiveBoneGeoms.begin();
        while (it != m_ActiveBoneGeoms.end()) {
            ZGeomDrawEntry *pRenderEntryBones = *it;
            if (!pRenderEntryBones->IsActive()) {
                m_ActiveBoneGeoms.erase(it);
            } else {
                ZGEOM *pGeom = pRenderEntryBones->m_pBaseGeom->m_pExtraGeom;
                ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeom);
                if (pLnkObj->GetAnimationModel()->m_State) {
                    if (IsGeomType<ZPlayer>(pGeom)) {
                        heroes[heroCount++] = pRenderEntryBones;
                    } else if (!pLnkObj->GetBoneModifier()->DoAnimations() || !pLnkObj->GetAnimationModel()->m_Animated) {
                        items[itemCount++] = pRenderEntryBones;
                    } else {
                        humans[humanCount++] = pRenderEntryBones;
                    }
                } else {
                    items[itemCount++] = pRenderEntryBones;
                }
                ++it;
            }
        }
        for (c = 0; c < heroCount; c++)
            UpdateBoneModifiersIKH0(heroes[c]);
        for (c = 0; c < humanCount; c++)
            UpdateBoneModifiersIKH0(humans[c]);
        for (c = 0; c < itemCount; c++)
            UpdateBoneModifiersIKH0(items[c]);
        FlushCache(0);
        for (c = 0; c < heroCount; c++)
            UpdateBoneModifiersIK(heroes[c]);
        for (c = 0; c < itemCount; c++)
            UpdateBoneModifiersIK(items[c]);
        for (c = 0; c < humanCount; c++)
            UpdateBoneModifiersIKH1(humans[c]);
        for (c = 0; c < humanCount; c++)
            UpdateBoneModifiersIKH2(humans[c]);
    }
}
// 0x0029c25c: ZOldDrawPS2::UpdateBoneModifiersIKH0 (168 bytes)
void ZOldDrawPS2::UpdateBoneModifiersIKH0(ZGeomDrawEntry *pRenderEntryBones) {
    ZBaseGeom *pBaseGeom = pRenderEntryBones->m_pBaseGeom;
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pBaseGeom->m_pExtraGeom);
    Animation::Model *pModel = pLnkObj->GetAnimationModel();
    ZBoneModifyBase *pBoneModify = pLnkObj->m_pBoneModify;
    pBoneModify->SetVisibleDistanceFromCamera(GetNearestVisibleDistance(pBaseGeom->m_lDrawEntryId));
    pLnkObj->GetBoneDefinitions();
    if (pModel->m_Valid) {
        pRenderEntryBones->UpdateActiveNumBones();
        if (pModel->m_BoneCount != pBoneModify->NumActiveBones()) {
            pModel->m_BoneCount = pBoneModify->NumActiveBones();
        }
        pModel->PrepareAnim();
    }
}

enum EBoneModifyScratchpad {
    SPR_BONE_MATRICES = 0x70000000,
    SPR_BONE_POSITION = 0x70000024,
    SPR_BONE_BLEND_BONES = 0x70001b30,
    SPR_BONE_PARENTS = 0x70003660,
    SPR_BONE_STATE_SAVED = 0x700038b0,
    SPR_BONE_STATE_QUADS = 0x1a
};

// 0x0029c304: ZOldDrawPS2::UpdateBoneModifiersIKH1 (300 bytes)
void ZOldDrawPS2::UpdateBoneModifiersIKH1(ZGeomDrawEntry *pRenderEntryBones) {
    ZGEOM *pGeom = pRenderEntryBones->m_pBaseGeom->m_pExtraGeom;
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeom);
    Animation::Model *model = pLnkObj->GetAnimationModel();
    ZHumanState *org_state = model->m_State;
    if (pLnkObj->GetBoneModifier()->NumActiveBones() == 0) {
        return;
    }
    if (IsGeomType<ZLNKWHANDS>(pGeom)) {
        static_cast<ZLNKWHANDS *>(pLnkObj)->GetAttachBones(3);
    }
    TRANS_TOSP_WAIT(model->m_State, SPR_BONE_STATE_SAVED, SPR_BONE_STATE_QUADS);
    model->m_State = reinterpret_cast<ZHumanState *>(SPR_BONE_STATE_SAVED);
    if (model->m_BoneCount >= 0x33) {
        if (model->m_Poses.m_PoseIdx) {
            model->BlendOutPoseWeights();
        }
    }
    model->m_Bones = reinterpret_cast<ZBone *>(SPR_BONE_MATRICES);
    pGeom->GetRootTM(reinterpret_cast<float *>(SPR_BONE_MATRICES), reinterpret_cast<float *>(SPR_BONE_POSITION));
    model->AnimateState(g_pSysInterface->m_pEngineData->m_AnimationManager, g_pSysInterface->DeltaFrameTime);
    model->m_Bones = pRenderEntryBones->Bones();
    TRANS_FROMSP_WAIT(org_state, SPR_BONE_STATE_SAVED, SPR_BONE_STATE_QUADS);
    model->m_State = org_state;
}

// 0x0029c430: ZOldDrawPS2::UpdateBoneModifiersIKH2 (1640 bytes)
void ZOldDrawPS2::UpdateBoneModifiersIKH2(ZGeomDrawEntry *pRenderEntryBones) {
    ZBaseGeom *pBaseGeom = pRenderEntryBones->m_pBaseGeom;
    ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
    ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pGeom);
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    Animation::Model *model = pLnkObj->GetAnimationModel();
    ZBoneModifyBase *pBoneModify = pLnkObj->GetBoneModifier();
    uint32 lPrim = pBaseGeom->GetPrimHandle();
    if (pBoneModify->NumActiveBones() == 0) {
        return;
    }
    if (!pBoneModify->DoAnimations()) {
        return;
    }
    if (!model->m_Animated) {
        return;
    }
    Animation::ZBlendBone *org_BlendBones = model->m_BlendBones;
    int lBoneSizeQ = (model->m_BoneCount * sizeof(ZBone)) >> 4;
    TRANS_TOSP_WAIT(model->m_BlendBones, SPR_BONE_BLEND_BONES, lBoneSizeQ);
    model->m_BlendBones = reinterpret_cast<Animation::ZBlendBone *>(SPR_BONE_BLEND_BONES);
    model->m_Bones = reinterpret_cast<ZBone *>(SPR_BONE_MATRICES);
    ZHumanState *org_state = model->m_State;
    if (IsGeomType<ZLNKWHANDS>(pGeom)) {
        static_cast<ZLNKWHANDS *>(pLnkObj)->GetAttachBones(3);
    }
    const SPrimBoneStripsPS2 *pBoneStrips = static_cast<const SPrimBoneStripsPS2 *>(ResolvePrim(lPrim));
    TRANS_TOSP_WAIT(ResolvePrim(pBoneStrips->lParentBones), SPR_BONE_PARENTS, (model->m_BoneCount * 4 + 0xf) >> 4);
    TRANS_TOSP_WAIT(model->m_State, SPR_BONE_STATE_SAVED, SPR_BONE_STATE_QUADS);
    model->m_State = reinterpret_cast<ZHumanState *>(SPR_BONE_STATE_SAVED);
    Animation::ZBlendBone *pBlendBone = model->m_BlendBones + 1;
    ZBone *pBone = model->m_Bones + 1;
    uint128 *src = reinterpret_cast<uint128 *>(pBlendBone);
    uint128 *dst = reinterpret_cast<uint128 *>(pBone);
    for (int c = 1; c < model->m_BoneCount; c++) {
        const uint128 tmp1 = src[0];
        const uint128 tmp2 = src[1];
        const uint128 tmp3 = src[2];
        dst[0] = tmp1;
        dst[1] = tmp2;
        dst[2] = tmp3;
        src += 3;
        dst += 3;
    }
    pGeom->GetRootTM(reinterpret_cast<float *>(model->m_Bones), reinterpret_cast<float *>(model->m_Bones) + 9);
    if (model->m_BoneCount >= 0x33) {
        pLnkObj->LocalStateIK();
    }
    Animation::ZAngelBone temp;
    if (IsGeomType<ZPlayer>(pGeom)) {
        model->Bank(g_pSysInterface->DeltaFrameTime);
        model->LookAt(&temp, manager, g_pSysInterface->DeltaFrameTime);
    }
    model->StateFit(&temp);
    model->m_State = org_state;
    mreset(reinterpret_cast<float *>(model->m_Bones));
    vreset(reinterpret_cast<float *>(model->m_Bones) + 9);
    model->AnimateQuats(manager);
    model->BlendQuats();
    if (IsGeomType<ZLNKWHANDS>(pGeom)) {
        int mask = static_cast<ZLNKWHANDS *>(pLnkObj)->DontAnimateAttachers();
        static_cast<ZLNKWHANDS *>(pLnkObj)->SetAttachBones(~mask);
        if (mask) {
            ZBone *pBones = model->m_Bones;
            static_cast<ZLNKWHANDS *>(pLnkObj)->GetAttachBones(mask);
            if (mask & 1) {
                int idx = model->m_BoneIdToIndexLookup[Animation::eLHandAttacher];
                if (idx != eBoneIndexNA) {
                    v4copy(reinterpret_cast<float *>(pBones + idx), reinterpret_cast<const float *>(model->m_BlendBones + idx));
                    v4copy(reinterpret_cast<float *>(pBones + idx) + 4, reinterpret_cast<const float *>(model->m_BlendBones + idx) + 4);
                }
            }
            if (mask & 2) {
                int idx = model->m_BoneIdToIndexLookup[Animation::eRHandAttacher];
                if (idx != eBoneIndexNA) {
                    v4copy(reinterpret_cast<float *>(pBones + idx), reinterpret_cast<const float *>(model->m_BlendBones + idx));
                    v4copy(reinterpret_cast<float *>(pBones + idx) + 4, reinterpret_cast<const float *>(model->m_BlendBones + idx) + 4);
                }
            }
        }
    }
    model->m_BlendBones = org_BlendBones;
    TRANS_FROMSP_WAIT(org_BlendBones, SPR_BONE_BLEND_BONES, lBoneSizeQ);
    if (pGeom->IsLinkBaseObj()) {
        static_cast<ZLinkBase *>(pGeom)->SetBonePtr(reinterpret_cast<ZBoneQuat *>(model->m_Bones));
        static_cast<ZLinkBase *>(pGeom)->LocalBoneUpdate();
        static_cast<ZLinkBase *>(pGeom)->SetBonePtr(static_cast<ZBoneQuat *>(0));
    }
    if (model->m_BoneCount >= 0x3d && model->m_State && model->m_PoseWeights && model->m_Poses.m_PoseIdx) {
        if (IsGeomType<ZLNKWHANDS>(pGeom)) {
            static_cast<ZLNKWHANDS *>(pLnkObj)->GetPoseEffects(model->m_PoseWeights, model->m_Poses.idToPosLookup());
        }
        model->PoseRotationAndTranslation();
    }
    VU0ExecParentBoneMatsSafe(reinterpret_cast<void *>(SPR_BONE_MATRICES), reinterpret_cast<void *>(SPR_BONE_PARENTS), model->m_BoneCount - 1);
    if (!pGeom->IsLinkBaseObj()) {
        pBoneModify->UpdateGlobalIK(model->m_Bones, lPrim, pLnkObj);
    } else {
        pLnkObj->ForceFacing(reinterpret_cast<const float *>(model->m_Bones));
        pLnkObj->DisableControls();
        pLnkObj->ForceFacing(0);
    }
    if (pRenderEntryBones->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_DEFORMBONES) {
        memcpy(reinterpret_cast<void *>(reinterpret_cast<uint32>(pRenderEntryBones->Bones2()) | DMA_CHAIN_UNCACHED_SEGMENT), model->m_Bones, model->m_BoneCount * sizeof(ZBone));
        pBoneModify->AnimDone();
    }
    if (pBoneModify->GetDistanceFromCamera() > 300.0f) {
        v3copy(pBoneModify->m_vCenter, pGeom->BaseGeom()->Cen());
        v3copy(pBoneModify->m_vSize, pGeom->BaseGeom()->Size());
    } else {
        pBoneModify->CalcCenSize(model->m_Bones, pLnkObj->GetBoneDefinitions());
    }
    model->m_Bones = pRenderEntryBones->Bones();
    TRANS_FROMSP_WAIT(model->m_Bones, SPR_BONE_MATRICES, lBoneSizeQ);
}

// 0x0029ca98: ZOldDrawPS2::UpdateBoneModifiersIK (2036 bytes)
void ZOldDrawPS2::UpdateBoneModifiersIK(ZGeomDrawEntry *pRenderEntryBones) {
    ZBaseGeom *pBaseGeom = pRenderEntryBones->m_pBaseGeom;
    ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
    ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pGeom);
    ZBoneModifyBase *pBoneModify = pLnkObj->GetBoneModifier();
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    Animation::Model *model = pLnkObj->GetAnimationModel();
    uint32 lPrim = pBaseGeom->GetPrimHandle();
    if (pBoneModify->NumActiveBones() == 0) {
        return;
    }
    pBoneModify->SetVisibleDistanceFromCamera(GetNearestVisibleDistance(pBaseGeom->m_lDrawEntryId));
    const SBoneDefinition *pBoneDefinition = pLnkObj->GetBoneDefinitions();
    if (!model->m_Valid) {
        return;
    }
    ZHumanState *org_state = model->m_State;
    Animation::ZBlendBone *org_BlendBones = model->m_BlendBones;
    int lBoneSizeQ = (model->m_BoneCount * sizeof(ZBone)) >> 4;
    if (!pBoneModify->DoAnimations() || (!model->m_Animated && !model->m_State && !pGeom->IsLinkBaseObj() && pBoneModify->m_fGlobalScale == 1.0f)) {
        TRANS_TOSP_WAIT(model->m_Bones, SPR_BONE_MATRICES, lBoneSizeQ);
        model->m_Bones = reinterpret_cast<ZBone *>(SPR_BONE_MATRICES);
        if (!pGeom->IsLinkBaseObj()) {
            pBoneModify->UpdateGlobalIK(model->m_Bones, lPrim, pLnkObj);
        } else {
            pLnkObj->ForceFacing(reinterpret_cast<const float *>(model->m_Bones));
            pLnkObj->DisableControls();
            pLnkObj->ForceFacing(0);
        }
    } else {
        TRANS_TOSP_WAIT(model->m_BlendBones, SPR_BONE_BLEND_BONES, lBoneSizeQ);
        model->m_BlendBones = reinterpret_cast<Animation::ZBlendBone *>(SPR_BONE_BLEND_BONES);
        model->m_Bones = reinterpret_cast<ZBone *>(SPR_BONE_MATRICES);
        if (IsGeomType<ZLNKWHANDS>(pGeom)) {
            static_cast<ZLNKWHANDS *>(pLnkObj)->GetAttachBones(3);
        }
        const SPrimBoneStripsPS2 *pBoneStrips = static_cast<const SPrimBoneStripsPS2 *>(ResolvePrim(lPrim));
        TRANS_TOSP_WAIT(ResolvePrim(pBoneStrips->lParentBones), SPR_BONE_PARENTS, (model->m_BoneCount * 4 + 0xf) >> 4);
        if (org_state) {
            TRANS_TOSP_WAIT(model->m_State, SPR_BONE_STATE_SAVED, SPR_BONE_STATE_QUADS);
            model->m_State = reinterpret_cast<ZHumanState *>(SPR_BONE_STATE_SAVED);
        }
        Animation::ZBlendBone *pBlendBone = model->m_BlendBones + 1;
        ZBone *pBone = model->m_Bones + 1;
        uint128 *src = reinterpret_cast<uint128 *>(pBlendBone);
        uint128 *dst = reinterpret_cast<uint128 *>(pBone);
        for (int c = 1; c < model->m_BoneCount; c++) {
            const uint128 tmp1 = src[0];
            const uint128 tmp2 = src[1];
            const uint128 tmp3 = src[2];
            dst[0] = tmp1;
            dst[1] = tmp2;
            dst[2] = tmp3;
            src += 3;
            dst += 3;
        }
        if (model->m_State) {
            Animation::ZAngelBone temp;
            if (model->m_BoneCount >= 0x33) {
                if (model->m_Poses.m_PoseIdx) {
                    model->BlendOutPoseWeights();
                }
            }
            pGeom->GetRootTM(reinterpret_cast<float *>(model->m_Bones), reinterpret_cast<float *>(model->m_Bones) + 9);
            model->AnimateState(g_pSysInterface->m_pEngineData->m_AnimationManager, g_pSysInterface->DeltaFrameTime);
            if (IsGeomType<ZPlayer>(pGeom)) {
                ZCopyQuadWords(reinterpret_cast<void *>(SPR_ANIM_STATE), model->m_State, SPR_BONE_STATE_QUADS * 16);
            }
            if (model->m_BoneCount >= 0x33) {
                pLnkObj->LocalStateIK();
            }
            if (IsGeomType<ZPlayer>(pGeom)) {
                model->Bank(g_pSysInterface->DeltaFrameTime);
                model->LookAt(&temp, manager, g_pSysInterface->DeltaFrameTime);
            }
            model->StateFit(&temp);
            if (IsGeomType<ZPlayer>(pGeom)) {
                ZCopyQuadWords(model->m_State, reinterpret_cast<const void *>(SPR_ANIM_STATE), SPR_BONE_STATE_QUADS * 16);
            }
            TRANS_FROMSP_WAIT(org_state, SPR_BONE_STATE_SAVED, SPR_BONE_STATE_QUADS);
            model->m_State = org_state;
        }
        mreset(reinterpret_cast<float *>(model->m_Bones));
        vreset(reinterpret_cast<float *>(model->m_Bones) + 9);
        model->AnimateQuats(manager);
        model->BlendQuats();
        if (IsGeomType<ZLNKWHANDS>(pGeom)) {
            int mask = static_cast<ZLNKWHANDS *>(pLnkObj)->DontAnimateAttachers();
            static_cast<ZLNKWHANDS *>(pLnkObj)->SetAttachBones(~mask);
            if (mask) {
                ZBoneQuat *bonequat = reinterpret_cast<ZBoneQuat *>(model->m_Bones);
                static_cast<ZLNKWHANDS *>(pLnkObj)->GetAttachBones(mask);
                if (mask & 1) {
                    int idx = model->m_BoneIdToIndexLookup[Animation::eLHandAttacher];
                    if (idx != eBoneIndexNA) {
                        v4copy(reinterpret_cast<float *>(bonequat + idx), reinterpret_cast<const float *>(model->m_BlendBones + idx));
                        v4copy(reinterpret_cast<float *>(bonequat + idx) + 4, reinterpret_cast<const float *>(model->m_BlendBones + idx) + 4);
                    }
                }
                if (mask & 2) {
                    int idx = model->m_BoneIdToIndexLookup[Animation::eRHandAttacher];
                    if (idx != eBoneIndexNA) {
                        v4copy(reinterpret_cast<float *>(bonequat + idx), reinterpret_cast<const float *>(model->m_BlendBones + idx));
                        v4copy(reinterpret_cast<float *>(bonequat + idx) + 4, reinterpret_cast<const float *>(model->m_BlendBones + idx) + 4);
                    }
                }
            }
        }
        model->m_BlendBones = org_BlendBones;
        TRANS_FROMSP_WAIT(org_BlendBones, SPR_BONE_BLEND_BONES, lBoneSizeQ);
        if (pGeom->IsLinkBaseObj()) {
            static_cast<ZLinkBase *>(pGeom)->SetBonePtr(reinterpret_cast<ZBoneQuat *>(model->m_Bones));
            static_cast<ZLinkBase *>(pGeom)->LocalBoneUpdate();
            static_cast<ZLinkBase *>(pGeom)->SetBonePtr(static_cast<ZBoneQuat *>(0));
        }
        if (model->m_BoneCount >= 0x3d && model->m_State && model->m_PoseWeights && model->m_Poses.m_PoseIdx) {
            if (IsGeomType<ZLNKWHANDS>(pGeom)) {
                static_cast<ZLNKWHANDS *>(pLnkObj)->GetPoseEffects(model->m_PoseWeights, model->m_Poses.idToPosLookup());
            }
            model->PoseRotationAndTranslation();
        }
        VU0ExecParentBoneMatsSafe(reinterpret_cast<void *>(SPR_BONE_MATRICES), reinterpret_cast<void *>(SPR_BONE_PARENTS), model->m_BoneCount - 1);
        if (!pGeom->IsLinkBaseObj()) {
            pBoneModify->UpdateGlobalIK(model->m_Bones, lPrim, pLnkObj);
        } else {
            pLnkObj->ForceFacing(reinterpret_cast<const float *>(model->m_Bones));
            pLnkObj->DisableControls();
            pLnkObj->ForceFacing(0);
        }
    }
    if (pRenderEntryBones->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_DEFORMBONES) {
        memcpy(reinterpret_cast<void *>(reinterpret_cast<uint32>(pRenderEntryBones->Bones2()) | DMA_CHAIN_UNCACHED_SEGMENT), model->m_Bones, model->m_BoneCount * sizeof(ZBone));
        pBoneModify->AnimDone();
    }
    if (pBoneModify->GetDistanceFromCamera() > 300.0f) {
        v3copy(pBoneModify->m_vCenter, pGeom->BaseGeom()->Cen());
        v3copy(pBoneModify->m_vSize, pGeom->BaseGeom()->Size());
    } else {
        pBoneModify->CalcCenSize(model->m_Bones, pBoneDefinition);
    }
    model->m_Bones = pRenderEntryBones->Bones();
    TRANS_FROMSP_WAIT(model->m_Bones, SPR_BONE_MATRICES, lBoneSizeQ);
}

struct SPrettyLightsCounts {
    uint32 lOmni;
    uint32 lSpot;
    uint32 lSquareSpot;
    uint32 lReserved;
};

enum { MAX_PRETTY_LIGHTS = 8 };

struct SPrettyEnvironment {
    V4 vX;
    V4 vY;
    V4 vZ;
    V4 vBase;
};

struct SPrettyOmniPosition {
    V3 vPosition;
    uint32 lLightConstBits;
};

struct SPrettyOmniColor {
    V3 vBGR;
    float fNegInvDistanceRange;
};

struct SPrettySquareSpotVectors {
    V3 vSide;
    uint32 lLightConstBits;
    V3 vUp;
    uint32 lNegScaleBits;
    V3 vAxis;
    uint32 lNegHotSpotOverRangeBits;
    V3 vPosition;
    uint32 lInvHotSpotRangeBits;
};

struct SPrettySpotVectors {
    V3 vPosition;
    uint32 lPositionReserved;
    V3 vAxis;
    uint32 lAxisReserved;
};

struct SPrettySpotColor {
    V3 vBGR;
    uint32 lReserved;
};

typedef char PrettyLightsCountsSize[(sizeof(SPrettyLightsCounts) == 0x10) ? 1 : -1];
typedef char PrettyEnvironmentSize[(sizeof(SPrettyEnvironment) == 0x40) ? 1 : -1];
typedef char PrettyOmniPositionSize[(sizeof(SPrettyOmniPosition) == 0x10) ? 1 : -1];
typedef char PrettyOmniColorSize[(sizeof(SPrettyOmniColor) == 0x10) ? 1 : -1];
typedef char PrettySpotVectorsSize[(sizeof(SPrettySpotVectors) == 0x20) ? 1 : -1];
typedef char PrettySpotColorSize[(sizeof(SPrettySpotColor) == 0x10) ? 1 : -1];
typedef char PrettySquareSpotVectorsSize[(sizeof(SPrettySquareSpotVectors) == 0x40) ? 1 : -1];

// 0x0029d28c: ZOldDrawPS2::CreatePrettyLightsBuffer (2200 bytes)
void ZOldDrawPS2::CreatePrettyLightsBuffer(ZGeomDrawEntry *pGeomDrawEntry, ZBaseGeom **pLights, uint32 lNrLights, float *vAmbientColor, float *vDirectionColor, float *vDirection) {
    if (lNrLights > MAX_PRETTY_LIGHTS) {
        lNrLights = MAX_PRETTY_LIGHTS;
    }
    uint32 *pWrite = pGeomDrawEntry->HQLights();
    SPrettyEnvironment *pEnvironment = reinterpret_cast<SPrettyEnvironment *>(pWrite);
    float *vEnvironmentY = pEnvironment->vY;
    float *vEnvironmentZ = pEnvironment->vZ;
    float *vEnvironmentBase = pEnvironment->vBase;
    V3 vEnvironmentSum;
    V3 vEnvironmentDifference;
    V3 vLocalDirection;
    vEnvironmentSum[0] = vDirectionColor[2] + vAmbientColor[2];
    vEnvironmentSum[1] = vDirectionColor[1] + vAmbientColor[1];
    vEnvironmentSum[2] = vDirectionColor[0] + vAmbientColor[0];
    vEnvironmentDifference[0] = vDirectionColor[2] - vAmbientColor[2];
    vEnvironmentDifference[1] = vDirectionColor[1] - vAmbientColor[1];
    vEnvironmentDifference[2] = vDirectionColor[0] - vAmbientColor[0];
    vscalar(vEnvironmentSum, 0.5f);
    vscalar(vEnvironmentDifference, 0.5f);
    vmtmul(vLocalDirection, vDirection, pGeomDrawEntry->m_RootMatrix.m0[0]);
    vscalar(pEnvironment->vX, vEnvironmentDifference, vLocalDirection[0]);
    vscalar(vEnvironmentY, vEnvironmentDifference, vLocalDirection[1]);
    vscalar(vEnvironmentZ, vEnvironmentDifference, vLocalDirection[2]);
    vadd(vEnvironmentBase, pEnvironment->vX, vEnvironmentY);
    vsub(vEnvironmentBase, vEnvironmentSum, vEnvironmentBase);
    vadd(pEnvironment->vX, pEnvironment->vX);
    vadd(vEnvironmentY, vEnvironmentY);
    pWrite += sizeof(SPrettyEnvironment) / sizeof(*pWrite);
    SPrettyLightsCounts *pCounts = reinterpret_cast<SPrettyLightsCounts *>(pWrite);
    pWrite += sizeof(SPrettyLightsCounts) / sizeof(*pWrite);
    pCounts->lOmni = 0;
    pCounts->lSpot = 0;
    pCounts->lSquareSpot = 0;
    for (uint32 lLight = 0; lLight < lNrLights; lLight++) {
        ZBaseGeom *pLightBase = pLights[lLight];
        if (!pLightBase) {
            continue;
        }
        if (!pLightBase->m_lDrawId) {
            continue;
        }
        const SPrimLightOmniPS2 *pLight = reinterpret_cast<const SPrimLightOmniPS2 *>(ResolvePrim(pLightBase->GetPrimHandle()));
        if (pLight->lLightType == LIGHTTYPE_SPOT) {
            SPrettyOmniPosition *pPosition = reinterpret_cast<SPrettyOmniPosition *>(pWrite);
            vsub(pPosition->vPosition, static_cast<const ZLightDrawEntry *>(GetDrawEntry(pLightBase->m_lDrawId))->m_RootMatrix.p0, pGeomDrawEntry->m_RootMatrix.p0);
            vmtmul(pPosition->vPosition, pGeomDrawEntry->m_RootMatrix.m0[0]);
            pPosition->lLightConstBits = FloatBits(pLight->fLightConst1);
            SPrettyOmniColor *pColor = reinterpret_cast<SPrettyOmniColor *>(pWrite + sizeof(SPrettyOmniPosition) / sizeof(*pWrite));
            pColor->vBGR[0] = pLight->vTransferColor[2] * pLight->fMultiplier;
            pColor->vBGR[1] = pLight->vTransferColor[1] * pLight->fMultiplier;
            pColor->vBGR[2] = pLight->vTransferColor[0] * pLight->fMultiplier;
            pColor->fNegInvDistanceRange = -pLight->fInverseFarMinusNear;
            pWrite += (sizeof(SPrettyOmniPosition) + sizeof(SPrettyOmniColor)) / sizeof(*pWrite);
            pCounts->lOmni++;
            pLights[lLight--] = pLights[--lNrLights];
        }
    }
    for (uint32 lLight = 0; lLight < lNrLights; lLight++) {
        ZBaseGeom *pLightBase = pLights[lLight];
        if (!pLightBase) {
            continue;
        }
        if (!pLightBase->m_lDrawId) {
            continue;
        }
        const SPrimLightSpotPS2 *pLight = reinterpret_cast<const SPrimLightSpotPS2 *>(ResolvePrim(pLightBase->GetPrimHandle()));
        if (pLight->lLightType == LIGHTTYPE_OMNI) {
            SPrettySpotVectors *pVectors = reinterpret_cast<SPrettySpotVectors *>(pWrite);
            const ZLightDrawEntry *pLightDrawEntry = static_cast<const ZLightDrawEntry *>(GetDrawEntry(pLightBase->m_lDrawId));
            vsub(pVectors->vPosition, pLightDrawEntry->m_RootMatrix.p0, pGeomDrawEntry->m_RootMatrix.p0);
            vmtmul(pVectors->vPosition, pGeomDrawEntry->m_RootMatrix.m0[0]);
            vmtmul(pVectors->vAxis, pLightDrawEntry->m_RootMatrix.m0[0], pGeomDrawEntry->m_RootMatrix.m0[0]);
            pVectors->lPositionReserved = 0;
            pVectors->lAxisReserved = 0;
            pWrite += sizeof(SPrettySpotVectors) / sizeof(*pWrite);
            SPrettySpotColor *pColor = reinterpret_cast<SPrettySpotColor *>(pWrite);
            uint32 lColor = pLight->lTransferColorAndFallOff & 0xffffff;
            pColor->vBGR[2] = lColor & 0xff;
            pColor->vBGR[1] = (lColor >> 8) & 0xff;
            pColor->vBGR[0] = (lColor >> 16) & 0xff;
            vscalar(pColor->vBGR, pLight->fMultiplier);
            pColor->lReserved = 0;
            pWrite += sizeof(SPrettySpotColor) / sizeof(*pWrite);
            float fOuter = pLight->fCosFallOff;
            float fInner = pLight->fCosHotSpot;
            float fScale = pLight->fScale;
            float fLightConst1 = pLight->fLightConst1;
            fInner = fOuter - fInner;
            fScale = -fScale;
            *pWrite++ = *reinterpret_cast<uint32 *>(&fScale);
            *pWrite++ = *reinterpret_cast<uint32 *>(&fLightConst1);
            float fNegInvRange = -1.0f / fInner;
            float fOuterOverRange = fOuter / fInner;
            *pWrite++ = *reinterpret_cast<uint32 *>(&fNegInvRange);
            *pWrite++ = *reinterpret_cast<uint32 *>(&fOuterOverRange);
            pCounts->lSpot++;
            pLights[lLight--] = pLights[--lNrLights];
        }
    }
    for (uint32 lLight = 0; lLight < lNrLights; lLight++) {
        ZBaseGeom *pLightBase = pLights[lLight];
        if (!pLightBase) {
            continue;
        }
        if (!pLightBase->m_lDrawId) {
            continue;
        }
        const SPrimLightSpotSquarePS2 *pLight = reinterpret_cast<const SPrimLightSpotSquarePS2 *>(ResolvePrim(pLightBase->GetPrimHandle()));
        if (pLight->lLightType == LIGHTTYPE_SPOTSQUARE) {
            const ZLightDrawEntry *pLightDrawEntry = static_cast<const ZLightDrawEntry *>(GetDrawEntry(pLightBase->m_lDrawId));
            M33 m0;
            V3 p0;
            vsub(p0, pLightDrawEntry->m_RootMatrix.p0, pGeomDrawEntry->m_RootMatrix.p0);
            vmtmul(p0, pGeomDrawEntry->m_RootMatrix.m0[0]);
            vmtmul(m0 + 6, pLightDrawEntry->m_RootMatrix.m0[2], pGeomDrawEntry->m_RootMatrix.m0[0]);
            vmtmul(m0 + 3, pLightDrawEntry->m_RootMatrix.m0[1], pGeomDrawEntry->m_RootMatrix.m0[0]);
            vmtmul(m0, pLightDrawEntry->m_RootMatrix.m0[0], pGeomDrawEntry->m_RootMatrix.m0[0]);
            float fAsp = pLight->fAspect;
            float fHalfFov = pLight->fFallOff;
            float fHalfHotFov = pLight->fHotSpot;
            float fTanFall = tanf(fHalfFov);
            float fTanNewFallOff = fTanFall * ZSqrt(fAsp);
            float fScaleX = 1.0f / fTanNewFallOff;
            float fScaleY = fScaleX * fAsp;
            float fHotSpotFraction = tanf(fHalfHotFov) / fTanFall;
            float fFallOffFraction = 1.0f - fHotSpotFraction;
            float fNegHotSpotFraction = -fHotSpotFraction;
            float fLightConst1 = pLight->fLightConst1;
            float fScale = pLight->fScale;
            m0[6] *= fScaleX;
            m0[3] *= fScaleX;
            m0[0] *= fScaleX;
            m0[7] *= fScaleY;
            m0[4] *= fScaleY;
            m0[1] *= fScaleY;
            SPrettySquareSpotVectors *pVectors = reinterpret_cast<SPrettySquareSpotVectors *>(pWrite);
            v3copy(pVectors->vSide, m0 + 6);
            v3copy(pVectors->vUp, m0 + 3);
            v3copy(pVectors->vAxis, m0);
            v3copy(pVectors->vPosition, p0);
            pVectors->lLightConstBits = FloatBits(fLightConst1);
            fScale = -fScale;
            pVectors->lNegScaleBits = FloatBits(fScale);
            pVectors->lNegHotSpotOverRangeBits = FloatBits(fNegHotSpotFraction / fFallOffFraction);
            pVectors->lInvHotSpotRangeBits = FloatBits(1.0f / fFallOffFraction);
            pWrite += sizeof(SPrettySquareSpotVectors) / sizeof(*pWrite);
            uint32 lBlueBits = FloatBits(pLight->vColor[2] * pLight->fMultiplier);
            uint32 lGreenBits = FloatBits(pLight->vColor[1] * pLight->fMultiplier);
            uint32 lRedBits = FloatBits(pLight->vColor[0] * pLight->fMultiplier);
            *pWrite++ = lBlueBits;
            *pWrite++ = lGreenBits;
            *pWrite++ = lRedBits;
            *pWrite++ = 0;
            pCounts->lSquareSpot++;
        }
    }
}

// 0x0029db24: ZOldDrawPS2::CreateDeformBones (616 bytes)
void ZOldDrawPS2::CreateDeformBones() {
    if (m_ActiveBoneGeoms.Count()) {
        bool roundTwo = false;
        FlushCache(0);
        InitBoneDma();
        ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it;
        it = m_ActiveBoneGeoms.begin();
        while (it != m_ActiveBoneGeoms.end()) {
            ZGeomDrawEntry *pGeomDrawEntry = *it;
            ZBaseGeom *pBaseGeom = pGeomDrawEntry->m_pBaseGeom;
            const SPrimBoneStripsPS2 *pBoneStrips = static_cast<const SPrimBoneStripsPS2 *>(ResolvePrim(pBaseGeom->GetPrimHandle()));
            const float *pBoneOrgBuf = reinterpret_cast<const float *>(ResolvePrim(pBoneStrips->lInvertGlobalBones));
            uint32 uNumBones = pBoneStrips->lTotalNumBones;
            ZMatrix *pBonesDest = pGeomDrawEntry->DeformBones();
            float *pBonesBuf = reinterpret_cast<float *>(pGeomDrawEntry->Bones());
            if (roundTwo) {
                pBonesDest = pGeomDrawEntry->DeformBones2();
                pBonesBuf = reinterpret_cast<float *>(pGeomDrawEntry->Bones2());
            }
            uint32 uMatSpaceLeft = 0x38;
            bool bNotEmpty = true;
            while (bNotEmpty) {
                if (uMatSpaceLeft >= uNumBones) {
                    uMatSpaceLeft -= uNumBones;
                    bNotEmpty = false;
                    if (AddMoreBones(pBonesBuf, const_cast<float *>(pBoneOrgBuf), uNumBones)) {
                        ExecDMAbones(0x38 - uMatSpaceLeft, pBonesDest, 0);
                        pBonesDest += 0x38 - uMatSpaceLeft;
                    }
                } else {
                    if (uMatSpaceLeft) {
                        uNumBones -= uMatSpaceLeft;
                        AddMoreBones(pBonesBuf, const_cast<float *>(pBoneOrgBuf), uMatSpaceLeft);
                        pBonesBuf += uMatSpaceLeft * 12;
                        pBoneOrgBuf += uMatSpaceLeft * 12;
                    }
                    ExecDMAbones(0x38, pBonesDest, 0);
                    pBonesDest += 0x38;
                    uMatSpaceLeft = 0x38;
                }
            }
            FlushBones(0x38 - uMatSpaceLeft, pBonesDest);
            if (pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_DEFORMBONES) {
                roundTwo = (roundTwo == false);
                if (roundTwo) {
                    continue;
                }
            }
            ++it;
        }
    }
}

// The direct lights are the seven quadwords that DrawBones sends to VU1
// (VIF_UNPACK_DIRECT_LIGHTS): three directions, three colours and the ambient
// colour. ZOldDrawBase::CalcBoneLightSources eases them towards each new frame's
// lights unless the first direction's unused w word is still -1, the value
// CreateDefaultBones gives a new entry; it then stores 0 there.

// 0x0029dd8c: ZOldDrawPS2::CreateDefaultBones (164 bytes)
void ZOldDrawPS2::CreateDefaultBones(ZGeomDrawEntry *pGeomDrawEntry, bool bFirstTime, uint32 lFirstBoneNum) {
    ZOldDrawBase::CreateDefaultBones(pGeomDrawEntry, bFirstTime, lFirstBoneNum);
    if (!bFirstTime) {
        return;
    }
    ZMatrix *pBonesDest = pGeomDrawEntry->DeformBones();
    for (uint32 i = 0; i != pGeomDrawEntry->m_lNumAllocatedBones; i++) {
        mreset(pBonesDest->m0[0]);
        vsetzero(pBonesDest[1].m0[2]);
        pBonesDest++;
    }
    SLightInfo *pDirectLights = pGeomDrawEntry->DirectLights();
    memset(pDirectLights, 0, sizeof(*pDirectLights));
    pDirectLights->aLights[0].lUpdateMarker = BONE_LIGHTS_NEED_UPDATE;
}

// 0x0029de30: ZOldDrawPS2::PrimFree (68 bytes)
void ZOldDrawPS2::PrimFree(ZPrimDrawEntry *pPrimDrawEntry) {
    ZPrimDrawEntryPS2 *pPS2Entry = static_cast<ZPrimDrawEntryPS2 *>(pPrimDrawEntry);
    if (pPS2Entry->m_pLightChain) {
        Free(pPS2Entry->m_pLightChain, pPS2Entry->m_lLightChainSize);
        pPS2Entry->m_pLightChain = 0;
        pPS2Entry->m_lLightChainSize = 0;
    }
}

// 0x0029de74: ZOldDrawPS2::PrimCreate (384 bytes)
bool ZOldDrawPS2::PrimCreate(ZPrimDrawEntry *pPrimDrawEntry) {
    ZPrimDrawEntryPS2 *pPS2Entry = static_cast<ZPrimDrawEntryPS2 *>(pPrimDrawEntry);
    ZVifChain1 Chain(pPS2Entry->m_Chain, 6);
    const SPrimDrawSetup *pPrimDrawSetup = static_cast<const SPrimDrawSetup *>(pPrimDrawEntry->m_pPrim);
    const SPrimStripsPS2 *pStrips = reinterpret_cast<const SPrimStripsPS2 *>(pPrimDrawSetup);
    switch (pPrimDrawSetup->lType) {
    case PRIMTYPE_STRIPS:
    case PRIMTYPE_WIRE_STRIPS:
    case PRIMTYPE_SPLINES:
        AddPrimStripChainStart(&Chain, pPS2Entry->m_Regs, pStrips);
        if (CheckPrimLightEnabled(pPrimDrawSetup)) {
            uint32 lLightChainSize = CalcByteSizePrimitiveToLightChain(pStrips);
            pPS2Entry->m_pLightChain = static_cast<uint32 *>(Alloc(lLightChainSize, 0, 0));
            if (!pPS2Entry->m_pLightChain) {
                return false;
            }
            pPS2Entry->m_lLightChainSize = lLightChainSize;
            ZVifChain0 LightChain(pPS2Entry->m_pLightChain, lLightChainSize >> 2);
            CreateStripsLightDMAChain(&LightChain, pStrips);
        }
        break;
    case PRIMTYPE_BONE_STRIPS:
    case PRIMTYPE_BONE_VARIANT:
        AddBonePrimStripChainStart(&Chain, pPS2Entry->m_Regs, pPrimDrawSetup);
        break;
    case PRIMTYPE_SPRITES_ARRAY:
        AddPrimSpriteChainStart(&Chain, pPS2Entry->m_Regs, reinterpret_cast<const SPrimSpritesArray *>(pPrimDrawSetup));
        break;
    case PRIMTYPE_STRIPS_DOT3:
        AddPrimStripChainStart(&Chain, pPS2Entry->m_Regs, pStrips);
        break;
    case PRIMTYPE_SCATTER:
    case PRIMTYPE_SHADOW_MESH:
    case PRIMTYPE_WATER_PATCH:
        break;
    case PRIMTYPE_OBJECT_HEADER:
    case PRIMTYPE_OBJECT:
    default:
        ZDebugBreak();
        break;
    }
    return true;
}

// 0x0029dff4: ZOldDrawPS2::PrimInstanceFree (168 bytes)
void ZOldDrawPS2::PrimInstanceFree(ZPrimInstDrawEntry *pPrimInstDrawEntry) {
    ZOldDrawBase::PrimInstanceFree(pPrimInstDrawEntry);
    ZPrimInstDrawEntryPS2 *pPS2Entry = static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstDrawEntry);
    if (pPS2Entry->m_pDMAChain) {
        Free(pPS2Entry->m_pDMAChain, pPS2Entry->m_lChainSize + pPS2Entry->m_lLightColorsSize);
    }
    pPS2Entry->m_lChainSize = 0;
    pPS2Entry->m_lLightColorsSize = 0;
    pPS2Entry->m_pDMAChain = 0;
    pPS2Entry->m_pLightColors = 0;
    if (pPS2Entry->m_pPrimDrawEntry && pPS2Entry->m_pPrimDrawEntry->m_pPrim->lType == PRIMTYPE_WATER_PATCH) {
        g_pWaterManager->FreeWaterPatch(pPrimInstDrawEntry);
    }
}

#else
#include "engine/system/minmaxoperator.h"
#include "openblood/engine_types.h"
#endif

// 0x0029e09c: memsetuint32 (160 bytes)
void memsetuint32(uint32 *pDest, uint32 lVal, int lWords) {
#if defined(OPENBLOOD_TARGET_PS2)
    int lFirst = (-(reinterpret_cast<uint32>(pDest) >> 2)) & 3;
    int lRemain = lWords - lFirst;
    int lQuad4 = lRemain >> 4;
    lRemain -= lQuad4 << 4;
    for (int iDst = 0; iDst < lFirst; iDst++) {
        *pDest++ = lVal;
    }
    register uint128 lRes __asm__("$14");
    __asm__ __volatile__(
        "pcpyld %0, %1, %1\n\t"
        "pcpyh %0, %0"
        : "=&r"(lRes)
        : "r"(lVal));
    uint128 *pDest128 = reinterpret_cast<uint128 *>(pDest);
    for (int iDst = 0; iDst < lQuad4; iDst++) {
        pDest128[0] = lRes;
        pDest128[1] = lRes;
        pDest128[2] = lRes;
        pDest128[3] = lRes;
        pDest128 += 4;
    }
    pDest += lQuad4 * 16;
    for (int iDst = 0; iDst < lRemain; iDst++) {
        *pDest++ = lVal;
    }
#else
    int first = static_cast<int>((-(reinterpret_cast<uintptr>(pDest) / sizeof(uint32))) & 3);
    int aligned = ZMIN(first, lWords);
    for (int i = 0; i < aligned; i++)
        *pDest++ = lVal;
    int remaining = lWords - aligned;
    uint32 packed = (lVal & 0xffffu) * 0x10001u;
    int bulk = remaining / 16 * 16;
    for (int i = 0; i < bulk; i++)
        *pDest++ = packed;
    for (int i = bulk; i < remaining; i++)
        *pDest++ = lVal;
#endif
}

#if defined(OPENBLOOD_TARGET_PS2)
// 0x0029e13c: ZOldDrawPS2::PrimInstanceCreate (780 bytes)
bool ZOldDrawPS2::PrimInstanceCreate(ZPrimInstDrawEntry *pPrimInstDrawEntry, const SPrims *pPrim, ZGeomDrawEntry *pGeomDrawEntry) {
    if (!ZOldDrawBase::PrimInstanceCreate(pPrimInstDrawEntry, pPrim, pGeomDrawEntry)) {
        return false;
    }
    ZPrimInstDrawEntryPS2 *pPS2Entry = static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstDrawEntry);
    pPS2Entry->m_pDMAChain = 0;
    switch (pPrim->lType) {
    case PRIMTYPE_SPRITES_ARRAY:
        pPS2Entry->m_lChainSize = 0;
        pPS2Entry->m_lLightColorsSize = 0;
        return true;
    case PRIMTYPE_SCATTER:
        PrimInstanceCreateScatter(pPrimInstDrawEntry, pGeomDrawEntry, pPrim);
        return true;
    case PRIMTYPE_WATER_PATCH:
        return PrimInstanceCreateWaterPatch(pPrimInstDrawEntry, pGeomDrawEntry, pPrim);
    case PRIMTYPE_SHADOW_MESH:
        return PrimInstanceCreateStaticShadow(pPrimInstDrawEntry, pGeomDrawEntry, pPrim);
    case PRIMTYPE_STRIPS_DOT3:
        return PrimInstanceCreateDot3Mesh(pPrimInstDrawEntry, pGeomDrawEntry, pPrim);
    }
    uint32 lSize = CalcSubPrimVU1ChainSize(static_cast<const SPrimStripsPS2 *>(pPrim), pGeomDrawEntry);
    ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPS2Entry->m_pPrimDrawEntry);
    pPS2Entry->m_lChainSize = lSize << 4;
    switch (pPrim->lType) {
    case PRIMTYPE_STRIPS:
    case PRIMTYPE_WIRE_STRIPS:
    case PRIMTYPE_SPLINES:
        if (CheckPrimLightEnabled(static_cast<const SPrimDrawSetup *>(pPrim)) || (pPS2Entry->m_pGeomDrawEntry->m_pBaseGeom->m_lControl & BASEGEOM_DynamicLit)) {
            uint32 lLightSize = static_cast<const SPrimStripsPS2 *>(pPrim)->lNrEntries << 2;
            pPS2Entry->m_pGeomDrawEntry->m_pBaseGeom->m_lControl |= BASEGEOM_LightDirty;
            pPS2Entry->m_lLightColorsSize = lLightSize;
            pPS2Entry->m_pDMAChain = static_cast<uint32 *>(Alloc(pPS2Entry->AllocSize(), 0, 0));
            if (!pPS2Entry->m_pDMAChain) {
                return false;
            }
            pPS2Entry->m_pLightColors = pPS2Entry->m_pDMAChain + lSize * 4;
            memsetuint32(reinterpret_cast<uint32 *>(reinterpret_cast<uint32>(pPS2Entry->m_pLightColors) | DMA_CHAIN_UNCACHED_SEGMENT), 0x7f7f7f, static_cast<const SPrimStripsPS2 *>(pPrim)->lNrEntries);
            ZVifChain1 Chain(pPS2Entry->m_pDMAChain, lSize);
            AddPrimToDMAChain(&Chain, pPrimDrawEntryPS2->m_Chain, static_cast<const SPrimStripsPS2 *>(pPrim), pPS2Entry->m_pLightColors, pGeomDrawEntry);
        } else {
            pPS2Entry->m_lLightColorsSize = 0;
            pPS2Entry->m_pDMAChain = static_cast<uint32 *>(Alloc(pPS2Entry->AllocSize(), 0, 0));
            if (!pPS2Entry->m_pDMAChain) {
                return false;
            }
            ZVifChain1 Chain(pPS2Entry->m_pDMAChain, lSize);
            AddPrimToDMAChain(&Chain, pPrimDrawEntryPS2->m_Chain, static_cast<const SPrimStripsPS2 *>(pPrim), pPS2Entry->m_pLightColors, pGeomDrawEntry);
        }
        break;
    case PRIMTYPE_BONE_VARIANT:
        ResolvePrimVariant(pPrim);
    case PRIMTYPE_BONE_STRIPS: {
        pPS2Entry->m_lLightColorsSize = 0;
        pPS2Entry->m_pDMAChain = static_cast<uint32 *>(Alloc(pPS2Entry->AllocSize(), 0, 0));
        if (!pPS2Entry->m_pDMAChain) {
            return false;
        }
        ZVifChain1 Chain(pPS2Entry->m_pDMAChain, lSize);
        AddBonePrimToDMAChain(&Chain, pPrimDrawEntryPS2->m_Chain, static_cast<const SPrimBoneStripsPS2 *>(pPrim), pGeomDrawEntry);
        break;
    }
    default:
        ZDebugBreak();
        break;
    }
    return true;
}

// 0x0029e448: ZOldDrawPS2::CalcSubPrimVU1ChainSize (380 bytes)
uint32 ZOldDrawPS2::CalcSubPrimVU1ChainSize(const SPrimStripsPS2 *pStrips, ZGeomDrawEntry *pGeomDrawEntry) {
    if (pStrips->lType == PRIMTYPE_BONE_VARIANT) {
        pStrips = static_cast<const SPrimStripsPS2 *>(ResolvePrim(static_cast<const SPrimBoneStripVariant *>(static_cast<const SPrimDrawSetup *>(pStrips))->lPrim));
    }
    uint32 lChainSize;
    if (pStrips->lType == PRIMTYPE_BONE_STRIPS) {
        lChainSize = static_cast<const SPrimBoneStripsPS2 *>(pStrips)->lNrCopyBones + 3;
        lChainSize += pStrips->lNrChunks * 7;
        if (pGeomDrawEntry->HQLights()) {
            lChainSize += pStrips->lNrChunks * 2;
        }
    } else {
        if (pStrips->lKeys) {
            lChainSize = pStrips->lNrChunks * 15 + 3;
        } else {
            const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(pStrips->lPrimChunks));
            int32 lDrawNrStrips = pStrips->lNrStrips;
            uint32 lNrDrawChunks = 0;
            for (uint32 c = 0; c != pStrips->lNrChunks; c++) {
                lNrDrawChunks++;
                lDrawNrStrips -= pPrimChunks->m_lNrStrips;
                if (lDrawNrStrips <= 0) {
                    break;
                }
                pPrimChunks++;
            }
            lChainSize = lNrDrawChunks * 9 + 1;
        }
        if (GetNormalPlanes(pStrips)) {
            lChainSize++;
        }
        if (pStrips->lPackType == PRIMPACK_RIGID_BONE) {
            lChainSize++;
        }
        if (pStrips->lDrawMode & PRIMDRAWMODE_ANGLE_BLEND) {
            lChainSize += 4;
        }
        if (pStrips->lDrawMode & PRIMDRAWMODE_WOBBLE) {
            lChainSize += 3;
        }
    }
    return lChainSize;
}

// 0x0029e5c4: ZOldDrawPS2::GetNormalPlanes (88 bytes)
const float *ZOldDrawPS2::GetNormalPlanes(const SPrimStrips *pStrips) const {
    const uint32 lPrim = pStrips->lTempHeader;
    if (!lPrim) {
        return 0;
    }
    const float *pPlanes = reinterpret_cast<const float *>(ResolvePrim(lPrim));
    if (pPlanes[0] < 2.f) {
        return pPlanes;
    }
    return 0;
}

// 0x0029e61c: ZOldDrawPS2::AddPrimToDMAChain (1496 bytes)
void ZOldDrawPS2::AddPrimToDMAChain(ZVifChain1 *pChain, uint32 *pPrimChain, const SPrimStripsPS2 *pStrips, uint32 *pLightColors, ZGeomDrawEntry *pGeomDrawEntry) {
    if (pStrips->lKeys) {
        pChain->BeginCntPacket(VIF_UNPACK_KEY_SETUP);
        pChain->Add32(pPrimChain[7]);
        pChain->Add32(pPrimChain[8]);
        pChain->Add32(pPrimChain[9]);
        pChain->Add32(pPrimChain[10]);
        pChain->EndPacket();
    }
    if (pGeomDrawEntry->Owner()) {
        pChain->AddRefPacket(pGeomDrawEntry->Owner()->DirectLights(), sizeof(SLightInfo) / sizeof(uint128), VIF_UNPACK_DIRECT_LIGHTS);
    } else if (pStrips->lPackType == PRIMPACK_RIGID_BONE) {
        pChain->AddRefPacket(pGeomDrawEntry->DirectLights(), sizeof(SLightInfo) / sizeof(uint128), VIF_UNPACK_DIRECT_LIGHTS);
    } else {
        pChain->AddRefPacket(0, 0, 0x04000000);
    }
    const float *pPlanes = GetNormalPlanes(pStrips);
    if (pPlanes) {
        pChain->AddRefPacket(pPlanes, 2, VIF_UNPACK_NORMAL_PLANES);
    }
    if (pStrips->lPackType == PRIMPACK_RIGID_BONE) {
        ZMatrix *pBonesDest = pGeomDrawEntry->DeformBones();
        ZMatrix *pMatrix1 = &pBonesDest[pStrips->lRigidBoneId];
        pChain->AddRefPacket(pMatrix1, 3, VIF_UNPACK_RIGID_BONE);
    }
    if (pStrips->lDrawMode & PRIMDRAWMODE_ANGLE_BLEND) {
        float AlphaDistAngleFade[12];
        pChain->BeginCntPacket(VIF_UNPACK_ANGLE_BLEND);
        const SPrimHeaderStripDestinationAngleBlend *pHeader = reinterpret_cast<const SPrimHeaderStripDestinationAngleBlend *>(ResolvePrim(pStrips->lTempHeader));
        float Angle1 = DegToRad(pHeader->m_fAngle1);
        float Angle2 = DegToRad(pHeader->m_fAngle2);
        float beg_cos = fast_cos(Angle2);
        float end_cos = fast_cos(Angle1);
        float a_dist = pHeader->m_fNear1;
        float b_dist = pHeader->m_fNear2;
        float c_dist = pHeader->m_fFar1;
        float d_dist = pHeader->m_fFar2;
        beg_cos = beg_cos == end_cos ? (beg_cos - 0.0000001f > 0.0f ? beg_cos - 0.0000001f : 0.0f) : beg_cos;
        end_cos = beg_cos == end_cos ? (end_cos + 0.0000001f < 1.0f ? end_cos + 0.0000001f : 1.0f) : end_cos;
        ZMinTo(beg_cos, beg_cos, end_cos - 0.0000001f);
        ZMinTo(c_dist, c_dist, d_dist - 0.0000001f);
        ZMinTo(b_dist, b_dist, c_dist - 0.0000001f);
        ZMinTo(a_dist, a_dist, b_dist - 0.0000001f);
        float alpha1 = pHeader->m_fOpacity1 / 100.0f;
        float alpha2 = pHeader->m_fOpacity2 / 100.0f;
        float alphadist2 = 1.0f;
        AlphaDistAngleFade[0] = -beg_cos / (end_cos - beg_cos);
        AlphaDistAngleFade[1] = -a_dist / (b_dist - a_dist);
        AlphaDistAngleFade[2] = -d_dist / (c_dist - d_dist);
        AlphaDistAngleFade[4] = alphadist2 / ((end_cos - beg_cos) * 64.0f);
        AlphaDistAngleFade[5] = alphadist2 / (b_dist - a_dist);
        AlphaDistAngleFade[6] = alphadist2 / (c_dist - d_dist);
        AlphaDistAngleFade[8] = alpha1 * 2.0f;
        AlphaDistAngleFade[9] = alphadist2;
        AlphaDistAngleFade[10] = 0.0f;
        AlphaDistAngleFade[11] = alpha2 * 2.0f;
        pChain->AddData128(AlphaDistAngleFade, 3);
        pChain->EndPacket();
    }
    if (pStrips->lDrawMode & PRIMDRAWMODE_WOBBLE) {
        pChain->BeginCntPacket(VIF_UNPACK_WOBBLE);
        const SPrimHeaderStripWobble *pHeader = reinterpret_cast<const SPrimHeaderStripWobble *>(ResolvePrim(pStrips->lTempHeader));
        float tmpfl[8];
        tmpfl[0] = pHeader->m_fWobbleUSpeed;
        tmpfl[1] = pHeader->m_fWobbleVSpeed;
        tmpfl[2] = pHeader->m_fWobblePositionAmplitude;
        tmpfl[3] = pHeader->m_fWobbleNormalAmplitude;
        pChain->AddData128(tmpfl, 1);
        pChain->EndPacket();
        g_pWobbleDynamic[1] = pHeader->m_fWobblePeriod * 6.2831855f;
        pChain->AddRefPacket(g_pWobbleDynamic, 1, VIF_UNPACK_WOBBLE_DYNAMIC);
    }
    AddPrimChunksToDMAChain(pChain, pStrips, pLightColors, true, true);
}

static const uint32 VIFCODE_UNPACK_COLORS = 0x6e00c000;
static const uint32 VIFCODE_UNPACK_COLORS16 = 0x6f00c000;
static const uint32 VIFCODE_UNPACK_VERTEX16 = 0x6d008000;
static const uint64 VIF_STROW_STMOD_DIFFERENCE = 0x3000000005000002;
static const uint64 VIF_UNPACK_STRIP_SETUP = 0x6c02800001000101;

// 0x0029ebf4: ZOldDrawPS2::AddPrimChunksToDMAChain (2256 bytes)
void ZOldDrawPS2::AddPrimChunksToDMAChain(ZVifChain1 *pChain, const SPrimStripsPS2 *pStrips, uint32 *pLightColors, bool bIncLightColors, bool bIsCallChain) {
    uint32 lFirstTag = VIFCODE_MSCAL | STATIC_SHADOW_PROGRAM;
    uint32 lDrawMSCall = 8;
    if ((pStrips->lDrawMode & (PRIMDRAWMODE_WOBBLE | PRIMDRAWMODE_SHARED_VERTICES | PRIMDRAWMODE_ANGLE_BLEND)) || pStrips->lKeys) {
        lDrawMSCall = 4;
    }
    const float *pVertices = reinterpret_cast<const float *>(ResolvePrim(pStrips->lVertices));
    const float *pUVCds = reinterpret_cast<const float *>(ResolvePrim(pStrips->lUVCds));
    const uint8 *pColors = reinterpret_cast<const uint8 *>(PrimHandlePointer(pStrips->lColors));
    const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(pStrips->lPrimChunks));
    bool bColors16 = false;
    bool bIncVCols = true;
    if (!pColors) {
        bIncVCols = false;
        pColors = reinterpret_cast<const uint8 *>(g_WhiteChunk);
    } else if (pStrips->lColors & 0x80000000) {
        bColors16 = true;
    }
    if (!pLightColors) {
        bIncLightColors = false;
        pLightColors = g_WhiteChunk;
    }
    int32 lDrawNrStrips = pStrips->lNrStrips;
    for (uint32 c = 0; c != pStrips->lNrChunks; c++) {
        const uint8 *pLengths = reinterpret_cast<const uint8 *>(ResolvePrim(pPrimChunks->m_lLengths));
        uint32 lNrStrips = pPrimChunks->m_lNrStrips;
        uint32 lElems = pPrimChunks->m_lNrElems;
        lDrawNrStrips -= lNrStrips;
        uint32 lUseNrStrips = lNrStrips;
        uint32 lUseNrElems = lElems;
        if (lDrawNrStrips < 0) {
            lUseNrStrips = lNrStrips + lDrawNrStrips;
            lUseNrElems = 0;
            for (uint32 i = 0; i != lUseNrStrips; i++) {
                lUseNrElems += pLengths[i];
            }
        }
        if (!bColors16) {
            uint32 lAlign = (reinterpret_cast<uint32>(pColors) >> 2) & 3;
            uint32 lSize = (lUseNrElems + lAlign + 3) & ~3;
            pChain->AddRefPacket(pColors - lAlign * 4, lSize >> 2, (static_cast<uint64>((lSize << 16) | (lElems * 3 - lAlign + 3) | VIFCODE_UNPACK_COLORS) << 32) | lFirstTag);
            if (pStrips->lKeys) {
                pChain->AddRefPacket(pColors - lAlign * 4, lSize >> 2, (static_cast<uint64>((lSize << 16) | (lElems * 7 - lAlign + 7) | VIFCODE_UNPACK_COLORS) << 32) | VIF_STCYCL_1_1);
            }
            if (bIncVCols) {
                pColors += lElems * 4;
            }
        } else {
            uint32 lAlign = reinterpret_cast<uint32>(pColors) & ~0xf;
            uint32 lSize = ((reinterpret_cast<uint32>(pColors) + lUseNrElems * 2 + 0xf) & ~0xf) - lAlign;
            uint32 lOffset = (reinterpret_cast<uint32>(pColors) - lAlign) >> 1;
            pChain->AddRefPacket(reinterpret_cast<const void *>(lAlign), lSize >> 4, (static_cast<uint64>((lSize << 15) | (lElems * 3 - lOffset + 3) | VIFCODE_UNPACK_COLORS16) << 32) | lFirstTag);
            if (pStrips->lKeys) {
                pChain->AddRefPacket(reinterpret_cast<const void *>(lAlign), lSize >> 4, (static_cast<uint64>((lSize << 15) | (lElems * 7 - lOffset + 7) | VIFCODE_UNPACK_COLORS16) << 32) | VIF_STCYCL_1_1);
            }
            if (bIncVCols) {
                pColors += lElems * 2;
            }
        }
        lFirstTag = VIF_STCYCL_1_1;
        uint32 lAlign = (reinterpret_cast<uint32>(pLightColors) >> 2) & 3;
        uint32 lSize = (lUseNrElems + lAlign + 3) & ~3;
        pChain->AddRefPacket(pLightColors - lAlign, lSize >> 2, (static_cast<uint64>((lSize << 16) | (3 - lAlign) | VIFCODE_UNPACK_COLORS) << 32) | VIF_STCYCL_1_1);
        if (pStrips->lKeys) {
            pChain->AddRefPacket(pLightColors - lAlign, lSize >> 2, (static_cast<uint64>((lSize << 16) | (lElems * 4 - lAlign + 7) | VIFCODE_UNPACK_COLORS) << 32) | VIF_STCYCL_1_1);
        }
        pChain->AddRefPacket(pVertices, pPrimChunks->m_lDMAVertexSize, VIF_STROW_STCYCL_1_2);
        pChain->AddRefPacket(pUVCds, pPrimChunks->m_lDMAUVSize, VIF_STROW_STCYCL_1_2);
        if (pStrips->lKeys) {
            pChain->AddRefPacket(pVertices, 1, VIF_STROW_STMOD_DIFFERENCE);
            if (*reinterpret_cast<const int32 *>(pVertices + 7) == static_cast<uint64>((lElems << 16) | (lElems + 3) | VIFCODE_UNPACK_STRIPS)) {
                pChain->AddRefPacket(pVertices + 8, pPrimChunks->m_lDMAVertexSize - 2, (static_cast<uint64>((lElems << 16) | (lElems * 5 + 7) | VIFCODE_UNPACK_STRIPS) << 32) | VIF_STCYCL_1_2);
            } else {
                pChain->AddRefPacket(pVertices + 8, pPrimChunks->m_lDMAVertexSize - 2, (static_cast<uint64>((lElems << 16) | (lElems * 5 + 7) | VIFCODE_UNPACK_VERTEX16) << 32) | VIF_STCYCL_1_2);
            }
            pChain->AddRefPacket(pUVCds, 1, VIF_STROW_STMOD_DIFFERENCE);
            if (*reinterpret_cast<const int32 *>(pUVCds + 7) == static_cast<uint64>((lElems << 16) | (lElems + 4) | VIFCODE_UNPACK_STRIPS)) {
                pChain->AddRefPacket(pUVCds + 8, pPrimChunks->m_lDMAUVSize - 2, (static_cast<uint64>((lElems << 16) | (lElems * 5 + 8) | VIFCODE_UNPACK_STRIPS) << 32) | VIF_STCYCL_1_2);
            } else {
                pChain->AddRefPacket(pUVCds + 8, pPrimChunks->m_lDMAUVSize - 2, (static_cast<uint64>((lElems << 16) | (lElems * 5 + 8) | VIFCODE_UNPACK_VERTEX16) << 32) | VIF_STCYCL_1_2);
            }
        }
        pVertices += pPrimChunks->m_lDMAVertexSize * 4;
        pUVCds += pPrimChunks->m_lDMAUVSize * 4;
        uint32 lLengthsSize = (lUseNrStrips + 0xf) >> 4;
        pChain->AddRefPacket(pLengths, lLengthsSize, (static_cast<uint64>((lLengthsSize << 18) | (lElems * 4 + 3) | VIFCODE_UNPACK_STRIPS) << 32) | VIF_STCYCL_1_1);
        pChain->BeginCntPacket(VIF_UNPACK_STRIP_SETUP);
        pChain->Add32(lElems);
        pChain->Add32(lUseNrStrips);
        pChain->Add32(FloatBits(pPrimChunks->m_fVertexScale));
        pChain->Add32(FloatBits(pStrips->fUVScale));
        pChain->Add32(FloatBits(pPrimChunks->m_vSphere[0]));
        pChain->Add32(FloatBits(pPrimChunks->m_vSphere[1]));
        pChain->Add32(FloatBits(pPrimChunks->m_vSphere[2]));
        pChain->Add32(FloatBits(pPrimChunks->m_vSphere[3]));
        pChain->EndPacket();
        if (bIsCallChain && lDrawNrStrips <= 0) {
            pChain->BeginRetPacket(static_cast<uint64>(VIFCODE_MSCAL | lDrawMSCall) << 32);
        } else {
            pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_MSCAL | lDrawMSCall) << 32);
        }
        pChain->EndPacket();
        if (lDrawNrStrips <= 0) {
            break;
        }
        if (bIncLightColors) {
            pLightColors += lUseNrElems;
        }
        pPrimChunks++;
    }
}

// 0x0029f4c4: ZOldDrawPS2::AddPrimSpriteChainStart (572 bytes)
void ZOldDrawPS2::AddPrimSpriteChainStart(ZVifChain1 *pChain, GSRegister64 *pRegsDest, const SPrimSpritesArray *pSprites) {
    GSRegister64 GifTags[4];
    bool bAlpha = CalcGSRegs(GifTags, pRegsDest, RoomFogColor(), pSprites->lDrawMode, pSprites->lType, pSprites->lTextureId, 0xff, true);
    ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    switch (pSprites->lSpriteType) {
    case SPRITETYPE_ARRAY:
    case SPRITETYPE_ARRAY_BOX:
    case SPRITETYPE_ARRAY_UV:
        if (pSprites->lTextureId == 0) {
            if (bAlpha) {
                memcpy(GifTags, pSetup->m_GifTagRegsSpriteAlpha, sizeof(pSetup->m_GifTagRegsSpriteAlpha));
            } else {
                memcpy(GifTags, pSetup->m_GifTagRegsSprite, sizeof(pSetup->m_GifTagRegsSprite));
            }
        } else {
            if (bAlpha) {
                memcpy(GifTags, pSetup->m_GifTagRegsTextureSpriteAlpha, sizeof(pSetup->m_GifTagRegsTextureSpriteAlpha));
            } else {
                memcpy(GifTags, pSetup->m_GifTagRegsTextureSprite, sizeof(pSetup->m_GifTagRegsTextureSprite));
            }
        }
        break;
    case SPRITETYPE_ARRAY_BOX_SCALE:
    case SPRITETYPE_ARRAY_RAW:
        if (bAlpha) {
            memcpy(GifTags, pSetup->m_GifTagStripAlpha, sizeof(pSetup->m_GifTagStripAlpha));
        } else {
            memcpy(GifTags, pSetup->m_GifTagStrip, sizeof(pSetup->m_GifTagStrip));
        }
        break;
    case SPRITETYPE_ARRAY_PARTICLE:
        if (bAlpha) {
            memcpy(GifTags, pSetup->m_GifTagStripParticleAlpha, sizeof(pSetup->m_GifTagStripParticleAlpha));
        } else {
            memcpy(GifTags, pSetup->m_GifTagStripParticle, sizeof(pSetup->m_GifTagStripParticle));
        }
        pChain->AddRefPacket(pRegsDest, 6, VIF_UNPACK_PARTICLE_GS_REGS);
        pChain->BeginRetPacket(VIF_UNPACK_PARTICLE_GIF_TAG);
        pChain->AddData128(GifTags, 1);
        pChain->EndPacket();
        return;
    default:
        ZDebugBreak();
        break;
    }
    pChain->AddRefPacket(pRegsDest, 6, VIF_UNPACK_SPRITE_GS_REGS);
    pChain->BeginRetPacket(VIF_UNPACK_SPRITE_GIF_TAG);
    pChain->AddData128(GifTags, 1);
    pChain->EndPacket();
}

// 0x0029f700: ZOldDrawPS2::BiasToScale (176 bytes)
float ZOldDrawPS2::BiasToScale(const uint8 uBias, const uint32 uDrawMode) {
    float fScale = static_cast<float>(uBias);
    if (uDrawMode & PRIMDRAWMODE_SUBTRACTIVE) {
        fScale = 8.0f;
    }
    fScale = ZMIN(fScale, 10.0f);
    fScale = 10.0f - fScale;
    fScale = g_zbiaspercent * fScale / 255.0f + 1.0f;
    if ((uDrawMode & PRIMDRAWMODE_MIRROR_MASK) && !uBias) {
        fScale = g_mirrorbiaspercent * (10.0f - g_mirrorbiaslimit) / 255.0f + 1.0f;
        if (uDrawMode & PRIMDRAWMODE_NO_CHARS_IN_MIRROR) {
            fScale = 100000.0f;
        }
    }
    return fScale;
}

// 0x0029f7b0: ZOldDrawPS2::CalcStripChainStartValues (264 bytes)
void ZOldDrawPS2::CalcStripChainStartValues(const SPrimStripsPS2 *pStrips, uint32 *pVU1Control, float *pfBias, float *pfZOffset) {
    uint32 lVU1Control = 0;
    if (pStrips->lPackType == PRIMPACK_RIGID_BONE) {
        lVU1Control |= 0x1000;
    }
    if (!(pStrips->lDrawMode & PRIMDRAWMODE_NO_FOG)) {
        lVU1Control |= 1;
    }
    if (pStrips->lDrawMode & PRIMDRAWMODE_SHARED_VERTICES) {
        lVU1Control |= 4;
    }
    if (GetNormalPlanes(pStrips)) {
        lVU1Control |= 0x20;
    }
    float fScale = BiasToScale(pStrips->lBias, pStrips->lDrawMode);
    float fZOffset = pStrips->lZOffset;
    if (pStrips->lDrawMode & PRIMDRAWMODE_ONE_SIDED) {
        lVU1Control |= 2;
    }
    if (pStrips->lDrawMode & PRIMDRAWMODE_ANGLE_BLEND) {
        lVU1Control |= 0x400;
    }
    if (pStrips->lDrawMode & PRIMDRAWMODE_WOBBLE) {
        lVU1Control |= 0x800;
    }
    if (pStrips->lKeys) {
        lVU1Control |= 8;
    }
    if (pStrips->lDrawMode & 0x10000000) {
        lVU1Control |= 0x100;
    }
    *pVU1Control = lVU1Control;
    *pfBias = fScale;
    *pfZOffset = fZOffset;
}

// 0x0029f8b8: ZOldDrawPS2::AddPrimStripChainStart (500 bytes)
void ZOldDrawPS2::AddPrimStripChainStart(ZVifChain1 *pChain, GSRegister64 *pRegsDest, const SPrimStripsPS2 *pStrips) {
    GSRegister64 GifTags[4];
    uint32 lVU1Control;
    float fBias;
    float fZOffset;
    CalcStripChainStartValues(pStrips, &lVU1Control, &fBias, &fZOffset);
    CalcGSRegs(GifTags, pRegsDest, RoomFogColor(), pStrips->lDrawMode, pStrips->lType, pStrips->lTextureId, pStrips->lAlphaCutoff, true);
    pChain->AddRefPacket(pRegsDest, 6, VIF_UNPACK_GS_REGS_MASKED);
    pChain->BeginCntPacket((static_cast<uint64>(FloatBits(fBias)) << 32) | VIFCODE_UNPACK_BIAS);
    pChain->Add32(FloatBits(fZOffset));
    pChain->Add32(0);
    pChain->Add32(lVU1Control);
    pChain->Add32(VIFCODE_UNPACK_GIF_TAGS);
    pChain->AddData128(GifTags, 2);
    pChain->EndPacket();
    pChain->BeginRetPacket((static_cast<uint64>(pStrips->lDiffuseColor) << 32) | VIFCODE_UNPACK_DIFFUSE);
    pChain->EndPacket();
}

// 0x0029faac: ZOldDrawPS2::AddBonePrimStripChainStart (436 bytes)
void ZOldDrawPS2::AddBonePrimStripChainStart(ZVifChain1 *pChain, GSRegister64 *pRegsDest, const SPrimDrawSetup *pPrimDrawSetup) {
    GSRegister64 GifTags[4];
    CalcGSRegs(GifTags, pRegsDest, RoomFogColor(), pPrimDrawSetup->lDrawMode, pPrimDrawSetup->lType, pPrimDrawSetup->lTextureId, static_cast<const SPrimStripsPS2 *>(pPrimDrawSetup)->lAlphaCutoff, true);
    pChain->AddRefPacket(pRegsDest, 6, VIF_UNPACK_GS_REGS);
    float fBias = pPrimDrawSetup->lBias;
    if (fBias > 10.0f) {
        fBias = 10.0f;
    }
    fBias = 10.0f - fBias;
    fBias = fBias * 0.3f / 255.0f + 1.0f;
    pChain->BeginRetPacket(VIF_UNPACK_STRIP_START);
    pChain->AddData128(GifTags, 2);
    pChain->Add32(FloatBits(fBias));
    pChain->Add32((pPrimDrawSetup->lDiffuseColor >> 1) & 0x7f);
    pChain->Add32((pPrimDrawSetup->lDiffuseColor >> 9) & 0x7f);
    pChain->Add32((pPrimDrawSetup->lDiffuseColor >> 17) & 0x7f);
    pChain->EndPacket();
}

// 0x0029fc60: ZOldDrawPS2::AddBonePrimToDMAChain (1636 bytes)
void ZOldDrawPS2::AddBonePrimToDMAChain(ZVifChain1 *pChain, uint32 *pObjectChain, const SPrimBoneStripsPS2 *pStrips, ZGeomDrawEntry *pGeomDrawEntry) {
    float *pBonesDest = reinterpret_cast<float *>(pGeomDrawEntry->DeformBones());
    if (pStrips->lLODControl == 0x80 && (pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_DEFORMBONES)) {
        pBonesDest = reinterpret_cast<float *>(pGeomDrawEntry->DeformBones2());
    }
    uint32 *pHQLights = pGeomDrawEntry->HQLights();
    uint32 lHQSizeQuads = pGeomDrawEntry->HQLightsMaxByteSize() >> 4;
    if (pGeomDrawEntry->Owner()) {
        pChain->AddRefPacket(pGeomDrawEntry->Owner()->DirectLights(), sizeof(SLightInfo) / sizeof(uint128), VIF_UNPACK_BONE_LIGHTS);
    } else {
        pChain->AddRefPacket(pGeomDrawEntry->DirectLights(), sizeof(SLightInfo) / sizeof(uint128), VIF_UNPACK_BONE_LIGHTS);
    }
    pChain->AddRefPacket(pGeomDrawEntry->BoundingBox(), sizeof(static_cast<SGeomBoneBuffer *>(0)->aBounds) / sizeof(uint128), VIF_UNPACK_BONE_BOUNDS);
    pChain->AddRefPacket(0, 0, VIF_FLUSH_BONE_PROGRAM);
    uint32 lNrCopyBones = pStrips->lNrCopyBones;
    const uint32 *pCopyBonesList = reinterpret_cast<const uint32 *>(ResolvePrim(pStrips->lCopyBones));
    uint32 lBoneAddr = 0x388;
    for (uint32 lBone = 0; lBone != lNrCopyBones; lBone++) {
        uint32 lNrBones = *pCopyBonesList++;
        pChain->AddRefPacket(pBonesDest + ((*pCopyBonesList++ * 3) >> 2), (lNrBones * 3) >> 2, (static_cast<uint64>((lNrBones << 16) | lBoneAddr | VIFCODE_UNPACK_BONES) << 32) | VIF_STCYCL_1_1);
        lBoneAddr += lNrBones;
    }
    uint64 GifTags[4];
    const float *pVertices = reinterpret_cast<const float *>(ResolvePrim(pStrips->lVertices));
    const float *pUVCds = reinterpret_cast<const float *>(ResolvePrim(pStrips->lUVCds));
    const ZPrimChunkBones *pPrimChunks = reinterpret_cast<const ZPrimChunkBones *>(ResolvePrim(pStrips->lPrimChunks));
    uint32 lChunkNr = pStrips->lNrChunks;
    lChunkNr--;
    uint32 lNrStripsTotal = 0;
    for (; lChunkNr != 0xffffffff; lChunkNr--) {
        uint32 lNrStrips = pPrimChunks->m_lNrStrips;
        uint32 lElems = pPrimChunks->m_lNrElems;
        const uint8 *pWeights = reinterpret_cast<const uint8 *>(ResolvePrim(pStrips->lVU1Weights)) + pPrimChunks->m_lWeights;
        int32 lWeightsSize = pPrimChunks->m_lWeightsSize;
        const uint8 *pLengths = reinterpret_cast<const uint8 *>(ResolvePrim(pPrimChunks->m_lLengths));
        pChain->AddRefPacket(pVertices, pPrimChunks->m_lDMAVertexSize, VIF_STROW_STCYCL_1_2);
        pChain->AddRefPacket(pUVCds, pPrimChunks->m_lDMAUVSize, (static_cast<uint64>(VIFCODE_STROW) << 32) | (lNrStripsTotal | VIFCODE_ITOP));
        uint32 lLengthsSize = (lNrStrips + 15) >> 4;
        pVertices += pPrimChunks->m_lDMAVertexSize * 4;
        pUVCds += pPrimChunks->m_lDMAUVSize * 4;
        pChain->AddRefPacket(pLengths, lLengthsSize, (static_cast<uint64>((lLengthsSize << 18) | (lElems * 2 + 0x5d) | VIFCODE_UNPACK_STRIPS) << 32) | VIF_STCYCL_1_1);
        pChain->AddRefPacket(pWeights, lWeightsSize >> 4, (static_cast<uint64>(((lWeightsSize >> 2) << 16) | VIFCODE_UNPACK_WEIGHTS) << 32) | VIF_STCYCL_1_1);
        pChain->BeginCntPacket(VIF_UNPACK_BONE_CHUNK_SETUP);
        pChain->Add32(lElems);
        pChain->Add32(lNrStrips);
        pChain->Add32(FloatBits(pPrimChunks->m_fVertexScale));
        pChain->Add32(FloatBits(pStrips->fUVScale));
        pChain->EndPacket();
        if (pHQLights) {
            pChain->AddRefPacket(0, 0, VIF_MSCAL_HQ_LIGHTS);
            pChain->AddRefPacket(pHQLights, lHQSizeQuads, (static_cast<uint64>((lHQSizeQuads << 16) | VIFCODE_UNPACK_HQ_LIGHTS) << 32) | VIFCODE_MSCAL_HQ);
            if (lChunkNr == 0) {
                pChain->BeginRetPacket(VIF_MSCAL_BONE_CHUNK_END);
            } else {
                pChain->BeginCntPacket(VIF_MSCAL_BONE_CHUNK_END);
            }
        } else {
            if (lChunkNr == 0) {
                pChain->BeginRetPacket(VIF_MSCAL_BONE_END);
            } else {
                pChain->BeginCntPacket(VIF_MSCAL_BONE_END);
            }
        }
        pChain->EndPacket();
        lNrStripsTotal += lNrStrips;
        pPrimChunks++;
    }
}

// 0x002a02c4: ZOldDrawPS2::CalcGSRegs (1548 bytes)
bool ZOldDrawPS2::CalcGSRegs(GSRegister64 *pGifTags, GSRegister64 *pRegs, uint32 lFogColor, uint32 lDrawCon, uint32 lType, uint32 lTextureId, uint32 lAlphaCutoff, bool bUpdateRGB) {
    lTextureId &= 0x7ff;
    bool bForceWireframe = m_pRenderDraw->m_lMode == ZRenderPS2::RENDERMODE_WIREFRAME;
    uint64 lAlpha_1;
    uint64 lZBuf_1;
    uint64 Clamp_1 = 0;
    bool bIsWire = lType == PRIMTYPE_WIRE_STRIPS || lType == PRIMTYPE_SPLINES;
    if (lDrawCon & PRIMDRAWMODE_CLAMP_U)
        Clamp_1 |= GS_CLAMP_U;
    if (lDrawCon & PRIMDRAWMODE_CLAMP_V)
        Clamp_1 |= GS_CLAMP_V;
    uint32 lTest_1 = GSTestReg(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
    bool bAlphaBlend = false;
    if (lDrawCon & 0x1402603) {
        bAlphaBlend = true;
        if (lType == PRIMTYPE_BONE_STRIPS && (lDrawCon & PRIMDRAWMODE_ADDITIVE)) {
            lFogColor = 0;
            lAlpha_1 = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIXED_ALPHA, GS_ALPHA_DEST_COLOR, GS_ALPHA_FIX_ONE);
        } else {
            if (lAlphaCutoff < 0x80) {
                lTest_1 = GSTestReg(1, GS_ATST_GREATER, 0, GS_AFAIL_RGB_ONLY, 0, 0, 1, GS_ZTST_GEQUAL) | (static_cast<uint64>(lAlphaCutoff) << 4);
            }
            if (lDrawCon & PRIMDRAWMODE_SUBTRACTIVE) {
                lAlpha_1 = GSAlphaReg(GS_ALPHA_DEST_COLOR, GS_ALPHA_SOURCE_COLOR, GS_ALPHA_FIXED_ALPHA, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIX_ONE);
            } else if (lDrawCon & PRIMDRAWMODE_ALPHA_BLEND) {
                lAlpha_1 = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_DEST_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_DEST_COLOR, 0);
            } else if (lDrawCon & PRIMDRAWMODE_ADDITIVE) {
                lAlpha_1 = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_DEST_COLOR, 0);
                lFogColor = 0;
            } else if (lDrawCon & PRIMDRAWMODE_MULTIPLY) {
                lFogColor = 0;
                lTest_1 = GSTestReg(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);
                lAlpha_1 = GSAlphaReg(GS_ALPHA_DEST_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIX_ONE);
            } else {
                lAlpha_1 = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_DEST_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_DEST_COLOR, 0);
            }
        }
    } else {
        lAlpha_1 = GSAlphaReg(GS_ALPHA_ZERO_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIXED_ALPHA, GS_ALPHA_SOURCE_COLOR, GS_ALPHA_FIX_ONE);
    }
    if (lDrawCon & PRIMDRAWMODE_UNLIT_ADDITIVE) {
        lFogColor = 0;
        if (lTextureId)
            lTest_1 = GSTestReg(1, GS_ATST_GREATER, 2, GS_AFAIL_RGB_ONLY, 0, 0, 1, GS_ZTST_GEQUAL);
        lAlpha_1 = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_DEST_COLOR, 0);
        lDrawCon |= PRIMDRAWMODE_FORCE_NO_ZWRITE;
    }
    if (lDrawCon & PRIMDRAWMODE_DEST_ALPHA_BLEND) {
        bAlphaBlend = true;
        lTest_1 = GSTestReg(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
        lAlpha_1 = GSAlphaReg(GS_ALPHA_DEST_COLOR, GS_ALPHA_SOURCE_COLOR, GS_ALPHA_DEST_ALPHA, GS_ALPHA_SOURCE_COLOR, 0);
    }
    if (lDrawCon & PRIMDRAWMODE_NO_ZTEST) {
        lTest_1 &= ~GSTestReg(0, 0, 0, 0, 0, 0, 0, GS_ZTST_FIELD_MASK);
        lTest_1 |= GSTestReg(0, 0, 0, 0, 0, 0, 0, GS_ZTST_ALWAYS);
    }
    if (lDrawCon & PRIMDRAWMODE_MIRROR_MASK) {
        lTest_1 = GSTestReg(1, GS_ATST_NEVER, 0, GS_AFAIL_ZB_ONLY, 1, 1, 1, GS_ZTST_ALWAYS);
        lZBuf_1 = m_pRenderDraw->m_Setup.GetGifRegZBufferEnable();
    } else if (lDrawCon & (PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZWRITE)) {
        lZBuf_1 = m_pRenderDraw->m_Setup.GetGifRegZBufferDisable();
    } else {
        lZBuf_1 = m_pRenderDraw->m_Setup.GetGifRegZBufferEnable();
    }
    if (!bUpdateRGB) {
        lTest_1 = GSTestReg(1, GS_ATST_NEVER, 0, GS_AFAIL_ZB_ONLY, 1, 1, 1, GS_ZTST_ALWAYS);
        lAlpha_1 = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIXED_ALPHA, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIX_ONE);
        bAlphaBlend = false;
        lZBuf_1 = m_pRenderDraw->m_Setup.GetGifRegZBufferEnable();
    }
    if (lDrawCon & 0x10000000) {
        lZBuf_1 = m_pRenderDraw->m_Setup.GetGifRegZBufferDisable();
    }
    if (lType != PRIMTYPE_SPRITES_ARRAY) {
        bool bFog = true;
        if (lDrawCon & PRIMDRAWMODE_NO_FOG) {
            bFog = false;
        }
        ZGifTag GifTagStrip;
        GifTagStrip.Clear();
        GifTagStrip.SetPrimPoint();
        GifTagStrip.SetGouraud();
        GifTagStrip.SetPre();
        if (lTextureId && !bForceWireframe) {
            GifTagStrip.SetTexture();
        }
        if (bAlphaBlend) {
            GifTagStrip.SetAlphaBlend();
        }
        if (bFog) {
            GifTagStrip.SetFog();
        }
        GifTagStrip.SetRegsST();
        GifTagStrip.SetRegsRgbaq();
        ZGifTag GifTagTriangle(GifTagStrip);
        if (bFog) {
            GifTagTriangle.SetRegsXyzf2();
            GifTagTriangle.SetRegsST();
            GifTagTriangle.SetRegsRgbaq();
            GifTagTriangle.SetRegsXyzf2();
            if (!bIsWire) {
                GifTagTriangle.SetRegsST();
                GifTagTriangle.SetRegsRgbaq();
                GifTagTriangle.SetRegsXyzf2();
            }
            GifTagStrip.SetRegsXyzf2();
        } else {
            GifTagTriangle.SetRegsXyz2();
            GifTagTriangle.SetRegsST();
            GifTagTriangle.SetRegsRgbaq();
            GifTagTriangle.SetRegsXyz2();
            if (!bIsWire) {
                GifTagTriangle.SetRegsST();
                GifTagTriangle.SetRegsRgbaq();
                GifTagTriangle.SetRegsXyz2();
            }
            GifTagStrip.SetRegsXyz2();
        }
        if (bIsWire) {
            GifTagStrip.SetPrimLineStrip();
            GifTagTriangle.SetPrimLine();
        } else if (bForceWireframe) {
            GifTagStrip.SetPrimLineStrip();
            GifTagTriangle.SetPrimLineStrip();
        } else {
            GifTagStrip.SetPrimTriangleStrip();
            GifTagTriangle.SetPrimTriangle();
        }
        GifTagStrip.Get(pGifTags);
        GifTagTriangle.Get(pGifTags + 2);
    }
    ZGifChain GifChain(pRegs, 11);
    GifChain.BeginGifPacket(&g_GifTagRegsAD);
    GifChain.AddReg(GS_REG_TEST_1, lTest_1);
    GifChain.AddReg(GS_REG_ALPHA_1, lAlpha_1);
    GifChain.AddReg(GS_REG_FOGCOL, lFogColor);
    GifChain.AddReg(GS_REG_ZBUF_1, lZBuf_1);
    GifChain.AddReg(GS_REG_CLAMP_1, Clamp_1);
    if (lType == PRIMTYPE_SPRITES_ARRAY)
        GifChain.SetCurrent(GifChain.Current(), 5 * sizeof(ZGifTag));
    GifChain.EndGifPacket();
    return bAlphaBlend;
}

// 0x002a08d0: ZOldDrawPS2::CheckPrimLightEnabled (80 bytes)
bool ZOldDrawPS2::CheckPrimLightEnabled(const SPrimDrawSetup *pPrimDrawSetup) {
    if (pPrimDrawSetup->lDrawMode & PRIMDRAWMODE_UNLIT_ADDITIVE) {
        return false;
    }
    if (!(pPrimDrawSetup->lDrawMode & PRIMDRAWMODE_LIT)) {
        return false;
    }
    if (pPrimDrawSetup->lType == PRIMTYPE_WIRE_STRIPS || pPrimDrawSetup->lType == PRIMTYPE_SPLINES) {
        return false;
    }
    if (pPrimDrawSetup->lType != PRIMTYPE_BONE_STRIPS && pPrimDrawSetup->lType != PRIMTYPE_BONE_VARIANT) {
        return true;
    }
    return false;
}
// 0x002a0920: ZOldDrawPS2::CreateStripsLightDMAChain (1540 bytes)
void ZOldDrawPS2::CreateStripsLightDMAChain(ZVifChain0 *pChain, const SPrimStripsPS2 *pStrips) {
    uint32 *pColDest = 0;
    void *pPrevTagSet = 0;
    int32 iNumColsInOutBuf = 0;
    int32 iTagColCount = 0;
    bool bNewObject = true;
    uint32 uVifIrq = 0;
    const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(pStrips->lPrimChunks));
    const float *pVertices = reinterpret_cast<const float *>(ResolvePrim(pStrips->lVertices));
    const float *pUVCds = reinterpret_cast<const float *>(ResolvePrim(pStrips->lUVCds));
    int32 lDrawNrStrips = pStrips->lNrStrips;
    for (uint32 i = 0; i != pStrips->lNrChunks; i++) {
        uint32 lElems = pPrimChunks->m_lNrElems;
        uint32 lOrigElems = lElems;
        lDrawNrStrips -= pPrimChunks->m_lNrStrips;
        if (lDrawNrStrips < 0) {
            uint32 lUseNrStrips = pPrimChunks->m_lNrStrips + lDrawNrStrips;
            lElems = 0;
            const uint8 *pLengths = reinterpret_cast<const uint8 *>(ResolvePrim(pPrimChunks->m_lLengths));
            for (uint32 j = 0; j != lUseNrStrips; j++) {
                lElems += pLengths[j];
            }
        }
        int iExtraLoad = 0;
        if (bNewObject) {
            iExtraLoad = 4 + ((-(iNumColsInOutBuf & 3)) & 3);
        }
        uint32 iLoadInOutBuf = lElems + iExtraLoad;
        bool bCleanBoard = false;
        if (iNumColsInOutBuf + iLoadInOutBuf >= LIGHT_BUFFER_COLUMNS) {
            bCleanBoard = true;
            iExtraLoad = 4 + ((reinterpret_cast<uint32>(pColDest) >> 2) & 3);
            iLoadInOutBuf = lElems + iExtraLoad;
            uVifIrq = 0x80000000;
            iNumColsInOutBuf = 0;
        }
        uint64 lStart = lOrigElems + 3;
        pChain->AddRefPacket(pVertices, 1, (static_cast<uint64>(VIFCODE_STROW | uVifIrq) << 32) | VIF_MPG_LIGHT);
        if (*reinterpret_cast<const int32 *>(pVertices + 7) == (static_cast<uint64>((lOrigElems << 16) | VIFCODE_UNPACK_8BIT) | lStart | VIFCODE_UNPACK_FLG)) {
            pChain->AddRefPacket(pVertices + 8, pPrimChunks->m_lDMAVertexSize - 2, (static_cast<uint64>((lOrigElems << 16) | VIFCODE_UNPACK_8BIT) << 32) | VIF_STCYCL_1_2);
        } else {
            pChain->AddRefPacket(pVertices + 8, pPrimChunks->m_lDMAVertexSize - 2, (static_cast<uint64>((lOrigElems << 16) | VIFCODE_UNPACK_16BIT) << 32) | VIF_STCYCL_1_2);
        }
        pChain->AddRefPacket(pUVCds, 1, static_cast<uint64>(VIFCODE_STROW) << 32);
        if (*reinterpret_cast<const int32 *>(pUVCds + 7) == (static_cast<uint64>((lOrigElems << 16) | VIFCODE_UNPACK_8BIT) | (lStart + 1) | VIFCODE_UNPACK_FLG)) {
            pChain->AddRefPacket(pUVCds + 8, pPrimChunks->m_lDMAUVSize - 2, (static_cast<uint64>((lOrigElems << 16) | VIFCODE_UNPACK_8BIT | 1) << 32) | VIF_STCYCL_1_2);
        } else {
            pChain->AddRefPacket(pUVCds + 8, pPrimChunks->m_lDMAUVSize - 2, (static_cast<uint64>((lOrigElems << 16) | VIFCODE_UNPACK_16BIT | 1) << 32) | VIF_STCYCL_1_2);
        }
        pVertices += pPrimChunks->m_lDMAVertexSize * 4;
        pUVCds += pPrimChunks->m_lDMAUVSize * 4;
        uint64 vu0DeliveryAddr;
        uint64 uVal;
        if (bNewObject || bCleanBoard) {
            if (pPrevTagSet) {
                int32 iTagQuads = (iTagColCount >> 2) + (((iTagColCount & 3) + 3) >> 2);
                *static_cast<uint64 *>(pPrevTagSet) = (*static_cast<uint64 *>(pPrevTagSet) & ~static_cast<uint64>(0xffff)) | iTagQuads;
            }
            uint32 uVU0Addr = VU1_COLUMN_ADDRESS + ((((iExtraLoad + iNumColsInOutBuf) & ~3) - 4) >> 2);
            pChain->BeginCntPacket((static_cast<uint64>(VIFCODE_UNPACK_COLUMNS | uVU0Addr) << 32) | VIF_STCYCL_1_1);
            uint64 uID = (reinterpret_cast<uint32>(pColDest) >> 2) & 3;
            pChain->Add64((static_cast<uint64>(reinterpret_cast<uint32>(pColDest) & 0xfffffff0) << 32) | VU0_LIGHT_BUFFER);
            pChain->Add64(uID);
            pChain->EndPacket();
            pPrevTagSet = pChain->Current() - 0x10;
            iTagColCount = lElems;
            uVifIrq = 0;
            if (!bNewObject) {
                iTagColCount += iExtraLoad & 3;
            }
        } else {
            iTagColCount += lElems;
        }
        vu0DeliveryAddr = iNumColsInOutBuf + iExtraLoad;
        uVal = (static_cast<uint64>(lElems) << 16) | vu0DeliveryAddr;
        pChain->BeginCntPacket((uVal << 32) | VIF_UNPACK_LIGHT_COLORS);
        pChain->Add32(VIFCODE_UNPACK_LIGHT_BUFFER);
        pChain->Add32(FloatBits(pPrimChunks->m_fVertexScale));
        pChain->Add32(VIFCODE_MSCAL);
        pChain->Add32(VIFCODE_FLUSHE);
        pChain->EndPacket();
        pColDest += lElems;
        iNumColsInOutBuf += iLoadInOutBuf;
        pPrimChunks++;
        bNewObject = false;
        if (lDrawNrStrips <= 0) {
            break;
        }
    }
    if (pPrevTagSet) {
        if (iNumColsInOutBuf > 0) {
            *reinterpret_cast<uint32 *>(pChain->Current() - 4) |= 0x80000000;
        }
        int32 iTagQuads = (iTagColCount >> 2) + (((iTagColCount & 3) + 3) >> 2);
        *static_cast<uint64 *>(pPrevTagSet) = (*static_cast<uint64 *>(pPrevTagSet) & ~static_cast<uint64>(0xffff)) | iTagQuads;
    }
    pChain->BeginRetPacket(0);
    pChain->EndPacket();
}

// 0x002a0f24: ZOldDrawPS2::CalcByteSizePrimitiveToLightChain (332 bytes)
uint32 ZOldDrawPS2::CalcByteSizePrimitiveToLightChain(const SPrimStripsPS2 *pStrips) {
    uint32 *pColDest = 0;
    uint32 uLgtChainSize = 0;
    int32 iNumColsInOutBuf = 0;
    bool bNewObject = true;
    const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(pStrips->lPrimChunks));
    int32 lDrawNrStrips = pStrips->lNrStrips;
    for (uint32 i = 0; i != pStrips->lNrChunks; i++) {
        lDrawNrStrips -= pPrimChunks->m_lNrStrips;
        uint32 lElems = pPrimChunks->m_lNrElems;
        if (lDrawNrStrips < 0) {
            uint32 lUseNrStrips = pPrimChunks->m_lNrStrips + lDrawNrStrips;
            lElems = 0;
            const uint8 *pLengths = reinterpret_cast<const uint8 *>(ResolvePrim(pPrimChunks->m_lLengths));
            for (uint32 j = 0; j != lUseNrStrips; j++) {
                lElems += pLengths[j];
            }
        }
        int iExtraLoad = 0;
        if (bNewObject) {
            iExtraLoad = 4 + ((-(iNumColsInOutBuf & 3)) & 3);
        }
        uint32 iLoadInOutBuf = lElems + iExtraLoad;
        bool bCleanBoard = false;
        if (iNumColsInOutBuf + iLoadInOutBuf >= LIGHT_BUFFER_COLUMNS) {
            bCleanBoard = true;
            iExtraLoad = 4 + ((reinterpret_cast<uint32>(pColDest) >> 2) & 3);
            iLoadInOutBuf = lElems + iExtraLoad;
            iNumColsInOutBuf = 0;
        }
        if (bNewObject || bCleanBoard) {
            uLgtChainSize += 0x20;
        }
        uLgtChainSize += 0x60;
        pColDest += lElems;
        iNumColsInOutBuf += iLoadInOutBuf;
        pPrimChunks++;
        bNewObject = false;
        if (lDrawNrStrips <= 0) {
            break;
        }
    }
    return uLgtChainSize + 0x10;
}
#endif

// 0x002a1070: GenQuadruple (124 bytes)
int32 GenQuadruple(float f1, float f2, float f3, float f4) {
#if defined(OPENBLOOD_TARGET_PS2)
    register float fHighByte __asm__("$f12") = f1;
    register float fSecondByte __asm__("$f13") = f2;
    register float fThirdByte __asm__("$f14") = f3;
    register float fLowByte __asm__("$f15") = f4;
    register int32 lQuadruple __asm__("$2");
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lui %[lQuadruple], 0xc300\n\t"
        "mtc1 $0, $f4\n\t"
        "lui $8, 0x42fe\n\t"
        "mtc1 %[lQuadruple], $f5\n\t"
        "lui $9, 0x437f\n\t"
        "mtc1 $8, $f6\n\t"
        "mtc1 $9, $f7\n\t"
        "max.s %[fHighByte], $f5, %[fHighByte]\n\t"
        "max.s %[fSecondByte], $f4, %[fSecondByte]\n\t"
        "max.s %[fThirdByte], $f4, %[fThirdByte]\n\t"
        "max.s %[fLowByte], $f4, %[fLowByte]\n\t"
        "min.s %[fHighByte], $f6, %[fHighByte]\n\t"
        "min.s %[fSecondByte], $f7, %[fSecondByte]\n\t"
        "min.s %[fThirdByte], $f7, %[fThirdByte]\n\t"
        "min.s %[fLowByte], $f7, %[fLowByte]\n\t"
        "cvt.w.s %[fHighByte], %[fHighByte]\n\t"
        "cvt.w.s %[fSecondByte], %[fSecondByte]\n\t"
        "cvt.w.s %[fThirdByte], %[fThirdByte]\n\t"
        "cvt.w.s %[fLowByte], %[fLowByte]\n\t"
        "mfc1 %[lQuadruple], %[fHighByte]\n\t"
        "mfc1 $8, %[fSecondByte]\n\t"
        "mfc1 $9, %[fThirdByte]\n\t"
        "sll %[lQuadruple], %[lQuadruple], 0x18\n\t"
        "mfc1 $10, %[fLowByte]\n\t"
        "sll $8, $8, 0x10\n\t"
        "sll $9, $9, 0x8\n\t"
        "or %[lQuadruple], $8, %[lQuadruple]\n\t"
        "or $9, $10, $9\n\t"
        "or %[lQuadruple], $9, %[lQuadruple]\n\t"
        ".set reorder\n\t"
        : [lQuadruple] "=&r"(lQuadruple), [fHighByte] "+f"(fHighByte), [fSecondByte] "+f"(fSecondByte),
        [fThirdByte] "+f"(fThirdByte), [fLowByte] "+f"(fLowByte)
        :
        : "$8", "$9", "$10", "$f4", "$f5", "$f6", "$f7");
    return lQuadruple;
#else
    f1 = ZMAX(-128.0f, f1);
    f2 = ZMAX(0.0f, f2);
    f3 = ZMAX(0.0f, f3);
    f4 = ZMAX(0.0f, f4);
    f1 = ZMIN(127.0f, f1);
    f2 = ZMIN(255.0f, f2);
    f3 = ZMIN(255.0f, f3);
    f4 = ZMIN(255.0f, f4);
    return (static_cast<uint32>(static_cast<int32>(f1)) << 24) | (static_cast<uint32>(f2) << 16) | (static_cast<uint32>(f3) << 8) | static_cast<uint32>(f4);
#endif
}

#if defined(OPENBLOOD_TARGET_PS2)

static const uint32 VU0_MICRO_MEMORY = 0x11000000;
static const uint32 VIFCODE_UNPACK_LIGHTS = 0x6c020000;
static const uint32 VIFCODE_UNPACK_LIGHT_PARAMS = 0x680100e7;
static const uint64 VIF_UNPACK_LIGHT_SETUP = 0x6c07000001000101;

static inline void minverse(ZMatrix &mDst, const ZMatrix &mSrc) {
    tmat(mDst.m0[0], mSrc.m0[0]);
    vmtmul(mDst.p0, mSrc.p0, mSrc.m0[0]);
    vneg(mDst.p0);
}

// 0x002a10ec: ZOldDrawPS2::UpdateLight (3824 bytes)
void ZOldDrawPS2::UpdateLight() {
    m_pRenderDraw->WaitVU0Done();
    m_pRenderDraw->PrepareLightChainBuild();
    bool bDisableLight = m_pRenderDraw->m_lMode == ZRenderPS2::RENDERMODE_NO_LIGHTING;
    bool bNewLightVU0CodeLoaded = false;
    bool bBreakOnVU0CodeLoad = false;
    CListUser *pLightUserList = g_pEngineData->GetListUser();
    uint32 lLightCount = 0;
    ZLightDrawEntryPS2 *ChainEndLights[256];
    char *pEndLightsDest = 0;
    V4 v4Direction;
    V4 v4Color1;
    V4 v4Color2;
    vset4(v4Direction, 0.0f, 1.0f, 0.0f, 0.0f);
    vset4(v4Color1, 127.0f, 0.0f, 0.0f, 0.0f);
    vset4(v4Color2, 0.0f, 0.0f, 0.0f, 0.0f);
    ZVifChain0 *pLightChain = m_pRenderDraw->m_pLightChain;
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it = m_Geoms.begin();
    while (it != m_Geoms.end()) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        if (!pGeomDrawEntry->m_pBaseGeom || !pGeomDrawEntry->IsActive()) {
            m_Geoms.erase(it);
            continue;
        }
        GeomDrawEntryUpdate(pGeomDrawEntry);
        ZBaseGeom *pBaseGeom = pGeomDrawEntry->m_pBaseGeom;
        if (!pBaseGeom || !pGeomDrawEntry->IsActive()) {
            m_Geoms.erase(it);
            continue;
        }
        ++it;
        if (pLightChain->GetAvailSize() < 200) {
            continue;
        }
        bool bOwnerBones = pGeomDrawEntry->Owner() && (pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_DOT3) && pGeomDrawEntry->Bones();
        if (!(pBaseGeom->m_lControl & BASEGEOM_LightDirty) && !bOwnerBones) {
            continue;
        }
        pBaseGeom->m_lControl &= ~BASEGEOM_LightDirty;
        if (!pBaseGeom->m_uListID) {
            continue;
        }
        if (pBaseGeom->m_lPotentialLightListChange) {
            pBaseGeom->FixLightList();
        }
        if (pBaseGeom->UpdateLight()) {
            pBaseGeom->UpdateLightListForGeom();
        }
        if (pGeomDrawEntry->Bones() && !(pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_DOT3)) {
            continue;
        }
        if (bDisableLight) {
            continue;
        }
        uint32 lNrLights;
        ZBaseGeom **pLights = 0;
        if (pLightUserList) {
            pLights = reinterpret_cast<ZBaseGeom **>(pLightUserList->UnfoldList(&lNrLights, pGeomDrawEntry->Owner() ? pGeomDrawEntry->Owner()->m_pBaseGeom->m_uListID : pBaseGeom->m_uListID));
        } else {
            lNrLights = 0;
        }
        ZBaseGeom **pUseLights = pLights;
        for (uint32 b = 0; b < lNrLights; b++) {
            ZBaseGeom *pLightBase = pLights[b];
            if (pLightBase->m_lControl & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) {
                continue;
            }
            if (!pLightBase->m_lDrawId) {
                continue;
            }
            const SPrimLight *pLight = static_cast<const SPrimLight *>(ResolvePrim(pLightBase->GetPrimHandle()));
            if (pLight->fMultiplier <= 0.0f || !(pLight->lDiffuseColor & 0xffffff)) {
                continue;
            }
            *pUseLights++ = pLightBase;
        }
        lNrLights = pUseLights - pLights;
        if (lNrLights > 12) {
            lNrLights = 12;
        }
        ZLightDrawEntry *pEnvironment = pGeomDrawEntry->Environment();
        bool bIsDirectionalLight = false;
        if (pEnvironment && pEnvironment->m_pBaseGeom) {
            v3copy(v4Direction, pEnvironment->m_RootMatrix.m0[0]);
            const SPrimLightEnvironmentPS2 *pEnvLight = static_cast<const SPrimLightEnvironmentPS2 *>(ResolvePrim(pEnvironment->m_pBaseGeom->GetPrimHandle()));
            bIsDirectionalLight = pEnvLight->bIsDirectional;
            float fMultiplier = pEnvLight->fMultiplier;
            vscalar(v4Color1, pEnvLight->vDirectionColor, fMultiplier);
            vscalar(v4Color2, pEnvLight->vAmbientColor, fMultiplier);
        } else {
            vset4(v4Color1, 0.0f, 0.0f, 0.0f, 0.0f);
            vset4(v4Color2, 0.0f, 0.0f, 0.0f, 0.0f);
            vset4(v4Direction, 0.0f, 0.0f, 0.0f, 0.0f);
        }
        ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
        bool bNoDot3FoundYet = true;
        ZMatrix RootToObj;
        for (uint32 a = 0; a != pGeomDrawEntry->m_lNrActivePrimInstances; a++) {
            ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<ZPrimInstDrawEntryPS2 *>(pActivePrimInstances[a].m_pPrimInstDrawEntry);
            if (!pPrimInstDrawEntryPS2 || !pPrimInstDrawEntryPS2->IsActive()) {
                continue;
            }
            const SPrimStripsPS2 *pPrim = static_cast<const SPrimStripsPS2 *>(pPrimInstDrawEntryPS2->m_pPrimDrawEntry->m_pPrim);
            if (pPrim->lType != PRIMTYPE_STRIPS_DOT3) {
                continue;
            }
            if (!bNewLightVU0CodeLoaded) {
                const uint128 *pSrc = reinterpret_cast<const uint128 *>(newlight_begin);
                uint128 *pDest = reinterpret_cast<uint128 *>(VU0_MICRO_MEMORY);
                for (uint32 j = 0; j < (reinterpret_cast<uint32>(newlight_end) - reinterpret_cast<uint32>(newlight_begin) + 15) >> 4; j++) {
                    *pDest++ = *pSrc++;
                }
                bNewLightVU0CodeLoaded = true;
                if (bBreakOnVU0CodeLoad) {
                    ZDebugBreak();
                }
            }
            if (bNoDot3FoundYet) {
                minverse(RootToObj, pGeomDrawEntry->m_RootMatrix);
                bNoDot3FoundYet = false;
            }
            const SDot3ChainHeader *pDot3 = reinterpret_cast<const SDot3ChainHeader *>(pPrimInstDrawEntryPS2->m_pDMAChain);
            uint32 *pLightColors = pDot3->pLightColors;
            uint32 *pLightDirections = pDot3->pLightDirections;
            ComputeDot3Lighting(*static_cast<const SPrimStripsDot3PS2 *>(pPrim), RootToObj, pGeomDrawEntry->m_RootMatrix, pLights, lNrLights, pLightColors, pLightDirections, v4Color1, v4Color2, v4Direction, bIsDirectionalLight);
        }
        if (pGeomDrawEntry->Bones()) {
            continue;
        }
        if (!pEndLightsDest) {
            pEndLightsDest = static_cast<char *>(pLightChain->AddQuadsEnd(0x200));
        }
        uint32 lCallChainSize = lNrLights + 8;
        void *pCallChain = pLightChain->AddQuadsEnd(lCallChainSize);
        ZVifChain0 Chain(pCallChain, lCallChainSize);
        uint32 lLightTypes = 0;
        uint32 lTypeSlot = 15;
        uint32 lUnpackAddress = 7;
        for (uint32 i = 0; i < lNrLights; i++) {
            ZBaseGeom *pLightBase = pLights[i];
            const SPrimLight *pLight = static_cast<const SPrimLight *>(ResolvePrim(pLightBase->GetPrimHandle()));
            ZLightDrawEntryPS2 *pLightDrawEntryPS2 = static_cast<ZLightDrawEntryPS2 *>(GetDrawEntry(pLightBase->m_lDrawId));
            if (!pLightDrawEntryPS2->m_pDMAChainDest) {
                if (lLightCount == 256) {
                    ZDebugBreak();
                }
                pLightDrawEntryPS2->m_pDMAChainDest = reinterpret_cast<uint32 *>(pEndLightsDest);
                pEndLightsDest += 0x20;
                ChainEndLights[lLightCount++] = pLightDrawEntryPS2;
            }
            Chain.AddRefPacket(pLightDrawEntryPS2->m_pDMAChainDest, 2, (static_cast<uint64>(VIFCODE_UNPACK_LIGHTS | lUnpackAddress) << 32) | VIF_STCYCL_1_1);
            lLightTypes += pLight->lLightType << (lTypeSlot * 2);
            lUnpackAddress += 2;
            lTypeSlot--;
        }
        Chain.BeginRetPacket(VIF_UNPACK_LIGHT_SETUP);
        Chain.AddData128(&pGeomDrawEntry->m_RootMatrix, 3);
        Chain.Add128(0);
        Chain.Add128(*reinterpret_cast<uint128 *>(v4Direction));
        Chain.Add128(*reinterpret_cast<uint128 *>(v4Color1));
        Chain.Add128(*reinterpret_cast<uint128 *>(v4Color2));
        Chain.EndPacket();
        for (uint32 a = 0; a != pGeomDrawEntry->m_lNrActivePrimInstances; a++) {
            ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<ZPrimInstDrawEntryPS2 *>(pActivePrimInstances[a].m_pPrimInstDrawEntry);
            if (!pPrimInstDrawEntryPS2 || !pPrimInstDrawEntryPS2->IsActive()) {
                continue;
            }
            if (!pPrimInstDrawEntryPS2->m_pLightColors) {
                continue;
            }
            ZPrimDrawEntryPS2 *pPrimDrawEntry = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstDrawEntryPS2->m_pPrimDrawEntry);
            const SPrimStripsPS2 *pPrim = static_cast<const SPrimStripsPS2 *>(pPrimDrawEntry->m_pPrim);
            if (pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
                continue;
            }
            if (!pPrimDrawEntry->m_pLightChain) {
                continue;
            }
            const uint16 uUpperTypes = lLightTypes >> 16;
            const uint16 uLowerTypes = lLightTypes;
            pLightChain->AddCallPacket(pCallChain, 0);
            pLightChain->BeginCntPacket((reinterpret_cast<unsigned long>(pPrimInstDrawEntryPS2->m_pLightColors) << 32) | VIFCODE_UNPACK_LIGHT_PARAMS);
            pLightChain->Add64((static_cast<uint64>(uUpperTypes) << 32) | ((lNrLights << 16) | uLowerTypes));
            pLightChain->Add64((static_cast<uint64>(VIFCODE_MSCAL | iInitLightRegsExecute) << 32) | (VIFCODE_ITOP | bIsDirectionalLight));
            pLightChain->EndPacket();
            pLightChain->AddCallPacket(pPrimDrawEntry->m_pLightChain, VIFCODE_FLUSHE);
        }
    }
    V3 p0;
    for (uint32 i = 0; i != lLightCount; i++) {
        ZLightDrawEntryPS2 *pLightDrawEntryPS2 = ChainEndLights[i];
        uint32 *pChainDest = pLightDrawEntryPS2->m_pDMAChainDest;
        pLightDrawEntryPS2->m_pDMAChainDest = 0;
        ZBaseGeom *pLightBase = pLightDrawEntryPS2->m_pBaseGeom;
        const SPrimLight *pLight = static_cast<const SPrimLight *>(ResolvePrim(pLightBase->GetPrimHandle()));
        memcpy(pChainDest, pLightDrawEntryPS2->m_RootMatrix.p0, sizeof(pLightDrawEntryPS2->m_RootMatrix.p0));
        switch (pLight->lLightType) {
        case LIGHTTYPE_OMNI: {
            const SPrimLightSpotPS2 *pSpotLight = static_cast<const SPrimLightSpotPS2 *>(pLight);
            v3copy(p0, pLightDrawEntryPS2->m_RootMatrix.m0[0]);
            pChainDest[3] = FloatBits(pSpotLight->fLightConst1);
            float fX = (p0[0] + 1.0f) * 127.5f;
            if (fX < 0.0f)
                fX = 0.0f;
            else if (fX > 255.0f)
                fX = 255.0f;
            float fY = (p0[1] + 1.0f) * 127.5f;
            if (fY < 0.0f)
                fY = 0.0f;
            else if (fY > 255.0f)
                fY = 255.0f;
            float fZ = (p0[2] + 1.0f) * 127.5f;
            if (fZ < 0.0f)
                fZ = 0.0f;
            else if (fZ > 255.0f)
                fZ = 255.0f;
            int32 uVal1 = (static_cast<int32>(fZ) << 16) | (static_cast<int32>(fY) << 8) | static_cast<int32>(fX);
            uint32 lNegScale = FloatValueBits(-pSpotLight->fScale);
            pChainDest[4] = uVal1;
            uint32 lTransferColorAndFallOff = pSpotLight->lTransferColorAndFallOff;
            V3 vColor;
            vColor[0] = lTransferColorAndFallOff & 0xff;
            vColor[1] = (lTransferColorAndFallOff >> 8) & 0xff;
            vColor[2] = (lTransferColorAndFallOff >> 16) & 0xff;
            vscalar(vColor, pSpotLight->fMultiplier);
            int32 l0 = static_cast<int32>(vColor[0]);
            int32 l1 = static_cast<int32>(vColor[1]);
            int32 l2 = static_cast<int32>(vColor[2]);
            l0 = l0 < 0 ? 0 : (l0 > 255 ? 255 : l0);
            l1 = l1 < 0 ? 0 : (l1 > 255 ? 255 : l1);
            l2 = l2 < 0 ? 0 : (l2 > 255 ? 255 : l2);
            lTransferColorAndFallOff &= 0xff000000;
            lTransferColorAndFallOff |= (l2 << 16) | (l1 << 8) | l0;
            pChainDest[5] = lTransferColorAndFallOff;
            pChainDest[6] = FloatBits(pSpotLight->fLightConst2);
            pChainDest[7] = lNegScale;
            break;
        }
        case LIGHTTYPE_SPOT: {
            const SPrimLightOmniPS2 *pOmniLight = static_cast<const SPrimLightOmniPS2 *>(pLight);
            pChainDest[3] = FloatBits(pOmniLight->fLightConst1);
            float *pColor = reinterpret_cast<float *>(pChainDest + 4);
            vscalar(pColor, pOmniLight->vTransferColor, pOmniLight->fMultiplier);
            pColor[3] = -pOmniLight->fInverseFarMinusNear;
            break;
        }
        case LIGHTTYPE_SPOTSQUARE: {
            const SPrimLightSpotSquarePS2 *pSquareLight = static_cast<const SPrimLightSpotSquarePS2 *>(pLight);
            pChainDest[3] = FloatBits(pSquareLight->fLightConst1);
            float fAsp = pSquareLight->fAspect;
            float fTanFall = tanf(pSquareLight->fFallOff);
            float fTanNewFallOff = fTanFall * ZSqrt(fAsp);
            float fNewFallOff = fast_atanf(fTanNewFallOff);
            float fNewHotSpot = fast_atanf(tanf(pSquareLight->fHotSpot) * fTanNewFallOff / fTanFall);
            float c1 = (fNewFallOff + fNewFallOff) / 3.14159265f;
            c1 = (c1 - 0.5f) * 255.0f;
            float c2 = (fNewHotSpot + fNewHotSpot) / 3.14159265f;
            c2 = (c2 - 0.5f) * 255.0f;
            v3copy(p0, pLightDrawEntryPS2->m_RootMatrix.m0[0]);
            float fX = (p0[0] + 1.0f) * 127.5f;
            float fY = (p0[1] + 1.0f) * 127.5f;
            float fZ = (p0[2] + 1.0f) * 127.5f;
            v3copy(p0, pLightDrawEntryPS2->m_RootMatrix.m0[2]);
            float fX2 = (p0[0] + 1.0f) * 127.5f;
            float fY2 = (p0[1] + 1.0f) * 127.5f;
            float fZ2 = (p0[2] + 1.0f) * 127.5f;
            uint32 uVal1 = GenQuadruple(c2, fZ, fY, fX);
            uint32 uVal2 = GenQuadruple(c1, fZ2, fY2, fX2);
            float fR = pSquareLight->vColor[0] * pSquareLight->fMultiplier;
            float fG = pSquareLight->vColor[1] * pSquareLight->fMultiplier;
            float fB = pSquareLight->vColor[2] * pSquareLight->fMultiplier;
            fAsp = fAsp >= 1.0f ? fAsp * 8.0f : -(1.0f / fAsp) * 8.0f;
            uint32 uVal3 = GenQuadruple(fAsp, fB, fG, fR);
            float fScale = pSquareLight->fScale;
            pChainDest[4] = uVal1;
            pChainDest[5] = uVal2;
            pChainDest[6] = uVal3;
            pChainDest[7] = FloatValueBits(-fScale);
            break;
        }
        default:
            ZDebugBreak();
            break;
        }
    }
}

// 0x002a1fdc: ZOldDrawPS2::BeginShadows (212 bytes)
void ZOldDrawPS2::BeginShadows() {
    ZVifChain1 *pChain = m_pRenderDraw->m_pVifDrawChain;
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIF_FLUSH);
    pChain->AddMicroProgram(&VProjClip_Begin[0], &GetClipPlane_End[0], 0);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIF_OFFSET_BASE);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIF_MSCAL);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIF_FLUSH);
    ZOldDrawBase::BeginShadows();
}

// 0x002a20b0: ZOldDrawPS2::EndShadows (20 bytes)
void ZOldDrawPS2::EndShadows() {
    ZOldDrawBase::EndShadows();
}

// 0x002a20c4: ZOldDrawPS2::DrawShadow (304 bytes)
void ZOldDrawPS2::DrawShadow(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, const ZBaseGeom **pReceivers, uint32 lNrReceivers) {
    M33 mLight;
    V3 vLight;
    V3 vAspects;
    V2 vShear;
    float LightClipPlanes[4];
    if (!GenerateCasterTexture(pLight, pCaster, mLight, vLight, vAspects, vShear, LightClipPlanes)) {
        return;
    }
    for (uint32 a = 0; a != m_Views.Count(); a++) {
        ZOldViewPS2 *pViewPS2 = static_cast<ZOldViewPS2 *>(m_Views[a]);
        if (pViewPS2->GetDefaultCamera() && g_CancelMaterialBreak) {
            continue;
        }
        if (pViewPS2->GetOwnerDraw()) {
            continue;
        }
        pViewPS2->DrawShadowReceivers(pReceivers, lNrReceivers, pCaster, pLight, mLight, vLight, vAspects, vShear, LightClipPlanes);
    }
}

// 0x002a21f4: ZOldDrawPS2::BuildCasterTextureChain (284 bytes)
void ZOldDrawPS2::BuildCasterTextureChain() {
    CalcGSRegs(m_ShadowCasterGifTags, m_ShadowCasterRegs, 0,
        PRIMDRAWMODE_NO_FOG | PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZTEST,
        0, 0, 0xff, true);
    CalcGSRegs(m_ShadowReceiverGifTags, m_ShadowReceiverRegs, 0,
        PRIMDRAWMODE_NO_FOG | PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_CLAMP_V | PRIMDRAWMODE_CLAMP_U | 0x10 | PRIMDRAWMODE_ADDITIVE,
        0, 1, 2, true);
    CalcGSRegs(m_AllPassGifTags, m_AllPassRegs, 0,
        PRIMDRAWMODE_NO_FOG | PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZTEST,
        0, 0, 0xff, true);
    CalcGSRegs(m_MirrorSetAlphaGifTags, m_MirrorSetAlphaRegs, 0,
        PRIMDRAWMODE_NO_FOG | PRIMDRAWMODE_FORCE_NO_ZWRITE,
        0, 0, 0xff, true);
    CalcGSRegs(m_MirrorClearZGifTags, m_MirrorClearZRegs, 0, PRIMDRAWMODE_NO_FOG, 0, 0, 0xff, false);
}

static const uint64 VIF_ITOP_FLUSH_CASTER = 0x11000000040003ff;
static const uint64 VIF_OFFSET_BASE_CASTER = 0x03000000020001c0;
static const uint64 VIF_ITOP_FLUSH_SHADOW = 0x1100000004000000;
static const uint64 VIF_UNPACK_CASTER_COLOR = 0x6c01801401000101;
static const uint64 VIF_UNPACK_CASTER_MATRIX = 0x6c04800601000101;
static const uint64 VIF_UNPACK_CASTER_GIF_TAGS = 0x6c02801200000000;
static const uint64 VIF_UNPACK_CASTER_GS_REGS = 0x6c06801e01000101;
static const uint64 VIF_UNPACK_CASTER_OBJECT_MATRIX = 0x6804800201000101;
static const uint64 VIF_UNPACK_TEXTURED_OBJECT_MATRIX = 0x6804800301000101;
static const uint64 VIF_UNPACK_TEXTURED_PROJECTION = 0x6c04800700000000;
static const uint64 VIF_UNPACK_TEXTURED_GIF_TAGS = 0x6c02801300000000;
static const uint64 VIF_UNPACK_TEXTURED_GS_REGS = 0x6c06801900000000;

inline bool ZDMAChain::CheckChainRoomDebug(unsigned int lqSize, char *pFile, unsigned int lLine) {
    if (GetAvailSize() < lqSize) {
        static float fTime;
        if (fTime < g_pSysInterface->FrameTime) {
            fTime = g_pSysInterface->FrameTime + 1.0f;
        }
        return false;
    }
    return true;
}

static inline uint64 GSScissor(uint32 lMinX, uint32 lMaxX, uint32 lMinY, uint32 lMaxY) {
    return lMinX | (lMaxX << 16) | (static_cast<uint64>(lMinY) << 32) | (static_cast<uint64>(lMaxY) << 48);
}

// 0x002a2310: ZOldDrawPS2::GenerateCasterTexture (4492 bytes)
bool ZOldDrawPS2::GenerateCasterTexture(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, float *mLight, float *vLight, float *vAspects, float *vShear, float *pLightClipPlanes) {
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pCaster->GetGeom());
    ZBoneModifyBase *pBoneModify = pLnkObj->GetBoneModifier();
    ZVifChain1 *pVifDrawChain = m_pRenderDraw->m_pVifDrawChain;
    M33 m0;
    V3 p0;
    V3 vUp;
    M33 mRootLight;
    V3 vCasterCen;
    pLight->GetRootTM(mRootLight, vLight);
    pCaster->GetRootTM(m0, p0);
    const SPrimLight *pPrimLight = static_cast<const SPrimLight *>(ResolvePrim(pLight->GetPrimHandle()));
    if (pPrimLight->lLightType == LIGHTTYPE_ENVIRONMENT || pPrimLight->lLightType == LIGHTTYPE_ENVIRONMENT_DIRECTIONAL) {
        vaddscalar(vLight, p0, mRootLight, -100000.0f);
    }
    ZGeomDrawEntry *pGeomDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pCaster->m_lDrawId));
    v3copy(vCasterCen, pLnkObj->m_pBaseGeom->Cen());
    vmmul(vCasterCen, m0);
    vadd(vCasterCen, p0);
    vsub(vCasterCen, vLight);
    float fCasterDistFromLight = vnorm(vCasterCen);
    vmtmul(vUp, &m0[3], mRootLight);
    if (ZAbs(ZDot(vUp, vCasterCen)) < 0.0001220703125f) {
        vmtmul(vUp, m0, mRootLight);
    }
    v3copy(mLight, vCasterCen);
    vcross(&mLight[6], mLight, vUp);
    vnorm(&mLight[6]);
    vcross(&mLight[3], mLight, &mLight[6]);
    float fDistanceToLightClip = fCasterDistFromLight;
    if (pPrimLight->lLightType != LIGHTTYPE_ENVIRONMENT && pPrimLight->lLightType != LIGHTTYPE_ENVIRONMENT_DIRECTIONAL) {
        fDistanceToLightClip = fCasterDistFromLight - 40.0f;
        if (fDistanceToLightClip < 5.0f) {
            fDistanceToLightClip = 5.0f;
        }
    }
    vset4(pLightClipPlanes, 0.0f, 0.0f, 1.0f, -fDistanceToLightClip);
    float *pLightToView44 = static_cast<float *>(pVifDrawChain->AddQuadsEnd(4));
    M33 m1;
    V3 p1;
    vsub(p1, p0, vLight);
    vmtmul(p1, mLight);
    mmtmul(m1, m0, mLight);
    V4 vTans;
    pLnkObj->CalcShadowProjectPlane(vTans, m1, p1);
    float fCWx = (vTans[0] + vTans[1]) * 0.5f;
    float fCWy = (vTans[2] + vTans[3]) * 0.5f;
    float fViewWdth = vTans[1] - fCWx;
    float fViewHgth = vTans[3] - fCWy;
    vAspects[0] = 1.0f / (fViewWdth * 2.0f);
    vAspects[1] = 1.0f / (fViewHgth * 2.0f);
    vShear[0] = -fCWx;
    vShear[1] = -fCWy;
    ioiFpuViewScreenMatrix(pLightToView44, 1.0f, vAspects[0] * 256.0f, vAspects[1] * 256.0f, 2176.0f, 2176.0f, 0.0f, 0.0f, 1.0f, 10000000.0f);
    pLightToView44[8] += vShear[0] * pLightToView44[0];
    pLightToView44[9] += vShear[1] * pLightToView44[5];
    if (!pVifDrawChain->CheckChainRoomDebug(500, __FILE__, __LINE__)) {
        return false;
    }
    ZMatrix RootToLight;
    tmat(RootToLight.m0[0], mLight);
    vmmul(RootToLight.p0, vLight, RootToLight.m0[0]);
    vneg(RootToLight.p0);
    M44 mtLightToView44;
    M44 mtemp1;
    M44 mtRootToLight44;
    M44 m_RootToLight44;
    mload44(m_RootToLight44, &RootToLight);
    tmat44(mtLightToView44, pLightToView44);
    tmat44(mtRootToLight44, m_RootToLight44);
    mmmul44(mtemp1, mtLightToView44, mtRootToLight44);
    tmat44(pLightToView44, mtemp1);
    ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    uint32 lShadowFrame = (pSetup->m_lDrawZBufferStart >> 11) | (4 << 16);
    pVifDrawChain->BeginCntPacket(0);
    pVifDrawChain->Add32(0);
    pVifDrawChain->Add32(0);
    pVifDrawChain->Add32(VIFCODE_FLUSH);
    pVifDrawChain->BeginDirectPacket();
    int DefaultColor[4];
    DefaultColor[0] = 0;
    DefaultColor[1] = 0;
    DefaultColor[2] = 0;
    DefaultColor[3] = 0;
    int Vertex[8] = { 0x7fff, 0x7fff, 1, 0, 0x8fff, 0x8fff, 1, 0 };
    pVifDrawChain->BeginGifPacket(&g_GifTagRegsADNoEop);
    pVifDrawChain->AddReg(GS_REG_XYOFFSET_1, (static_cast<uint64>(0x7fff) << 32) | 0x7fff);
    pVifDrawChain->AddReg(GS_REG_FRAME_1, static_cast<uint64>(lShadowFrame | (pSetup->CalcDepthMode(4) << 24)) | (static_cast<uint64>(0xffffff) << 32));
    pVifDrawChain->AddReg(GS_REG_SCISSOR_1, GSScissor(0, 256, 0, 256));
    pVifDrawChain->AddReg(GS_REG_ZBUF_1, pSetup->GetGifRegZBufferDisable());
    pVifDrawChain->AddReg(GS_REG_TEST_1, 0x30003);
    pVifDrawChain->EndGifPacket();
    pVifDrawChain->BeginGifPacket(pSetup->m_GifTagRegsSolidSpriteNoEop);
    pVifDrawChain->Add128(*reinterpret_cast<uint128 *>(DefaultColor));
    pVifDrawChain->Add128(*reinterpret_cast<uint128 *>(&Vertex[0]));
    pVifDrawChain->Add128(*reinterpret_cast<uint128 *>(DefaultColor));
    pVifDrawChain->Add128(*reinterpret_cast<uint128 *>(&Vertex[4]));
    pVifDrawChain->EndGifPacket();
    pVifDrawChain->BeginGifPacket(&g_GifTagRegsAD);
    pVifDrawChain->AddReg(GS_REG_SCISSOR_1, GSScissor(2, 252, 2, 252));
    pVifDrawChain->EndGifPacket();
    pVifDrawChain->EndDirectPacket();
    pVifDrawChain->EndPacket();
    pVifDrawChain->AddRefPacket(0, 0, VIF_ITOP_FLUSH_CASTER);
    pVifDrawChain->AddRefPacket(0, 0, VIF_OFFSET_BASE);
    pVifDrawChain->AddRefPacket(0, 0, VIF_MSCAL);
    pVifDrawChain->AddRefPacket(0, 0, VIFCODE_FLUSH);
    ZGeomDrawEntry::ZAttachedGeom AttachedGeoms[12];
    uint32 lNrAttachedGeoms = pGeomDrawEntry->GetAttachedGeoms(AttachedGeoms, 12);
    ZStackArray<12, ZBaseGeom *> AttachedLinkObjects;
    for (uint32 a = 0; a != lNrAttachedGeoms; a++) {
        ZBaseGeom *pBaseGeom = AttachedGeoms[a].m_pBaseGeom;
        if (IsGeomType<ZGROUP>(pBaseGeom)) {
            ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->GetGeom());
            if (pGroup->Control() & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) {
                continue;
            }
            for (pBaseGeom = pGroup->m_pBaseGeom; pBaseGeom; pGroup->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
                if (IsGeomType<ZGROUP>(pBaseGeom) || !pBaseGeom->GetPrimHandle() || (pBaseGeom->Control() & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) || !pBaseGeom->m_lDrawId) {
                    continue;
                }
                if (IsGeomType<ZLNKOBJ>(pBaseGeom) && !g_pRenderDll->m_pPrimControl->IsRigidBones(pBaseGeom->GetPrimHandle())) {
                    AttachedLinkObjects.Add(pBaseGeom);
                } else {
                    ZGeomDrawEntry *pDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pBaseGeom->m_lDrawId));
                    if (pDrawEntry) {
                        uint32 lShadowLODMask = GetShadowLODLevel(pBaseGeom->m_lDrawId);
                        ZMatrix *pMatrix = &pDrawEntry->m_RootMatrix;
                        ZActivePrimInstance *pActivePrimInstances = pDrawEntry->m_pActivePrimInstances;
                        for (uint32 lPrimInst = 0; lPrimInst != pDrawEntry->m_lNrActivePrimInstances; lPrimInst++) {
                            ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<ZPrimInstDrawEntryPS2 *>(pActivePrimInstances[lPrimInst].m_pPrimInstDrawEntry);
                            if (!pPrimInstDrawEntryPS2 || !pPrimInstDrawEntryPS2->IsActive()) {
                                continue;
                            }
                            const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(pActivePrimInstances[lPrimInst].m_pPrim);
                            if (!(pStrips->lLODControl & lShadowLODMask)) {
                                continue;
                            }
                            if ((pStrips->lDrawMode & (PRIMDRAWMODE_WOBBLE | PRIMDRAWMODE_SHARED_VERTICES | PRIMDRAWMODE_ANGLE_BLEND)) || pStrips->lKeys) {
                                continue;
                            }
                            if (!(pStrips->lDrawMode & PRIMDRAWMODE_LIT)) {
                                continue;
                            }
                            ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstDrawEntryPS2->m_pPrimDrawEntry);
                            uint32 *pChain = pPrimInstDrawEntryPS2->m_pDMAChain;
                            pVifDrawChain->AddCallPacket(pPrimDrawEntryPS2->m_Chain, 0);
                            pVifDrawChain->AddRefPacket(pMatrix, 3, VIF_UNPACK_TEXTURED_OBJECT_MATRIX);
                            pVifDrawChain->AddRefPacket(pLightToView44, 4, VIF_UNPACK_TEXTURED_PROJECTION);
                            pVifDrawChain->AddRefPacket(m_ShadowCasterGifTags, 2, VIF_UNPACK_TEXTURED_GIF_TAGS);
                            pVifDrawChain->AddRefPacket(m_ShadowCasterRegs, 6, VIF_UNPACK_TEXTURED_GS_REGS);
                            if (pStrips->lType != PRIMTYPE_STRIPS_DOT3) {
                                pVifDrawChain->AddCallPacket(pChain + 4, 0);
                            } else {
                                pVifDrawChain->AddCallPacket(reinterpret_cast<const void *>(pChain[1]), 0);
                            }
                        }
                    }
                }
            }
        } else if (pBaseGeom->GetPrimHandle() && !(pBaseGeom->Control() & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) && pBaseGeom->m_lDrawId) {
            ZGeomDrawEntry *pDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pBaseGeom->m_lDrawId));
            if (pDrawEntry) {
                uint32 lShadowLODMask = GetShadowLODLevel(pBaseGeom->m_lDrawId);
                ZMatrix *pMatrix = &pDrawEntry->m_RootMatrix;
                ZActivePrimInstance *pActivePrimInstances = pDrawEntry->m_pActivePrimInstances;
                for (uint32 lPrimInst = 0; lPrimInst != pDrawEntry->m_lNrActivePrimInstances; lPrimInst++) {
                    ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<ZPrimInstDrawEntryPS2 *>(pActivePrimInstances[lPrimInst].m_pPrimInstDrawEntry);
                    if (!pPrimInstDrawEntryPS2 || !pPrimInstDrawEntryPS2->IsActive()) {
                        continue;
                    }
                    const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(pActivePrimInstances[lPrimInst].m_pPrim);
                    if (!(pStrips->lLODControl & lShadowLODMask)) {
                        continue;
                    }
                    if ((pStrips->lDrawMode & (PRIMDRAWMODE_WOBBLE | PRIMDRAWMODE_SHARED_VERTICES | PRIMDRAWMODE_ANGLE_BLEND)) || pStrips->lKeys) {
                        continue;
                    }
                    if (!(pStrips->lDrawMode & PRIMDRAWMODE_LIT)) {
                        continue;
                    }
                    ZPrimDrawEntryPS2 *pPrimDrawEntryPS2 = static_cast<ZPrimDrawEntryPS2 *>(pPrimInstDrawEntryPS2->m_pPrimDrawEntry);
                    uint32 *pChain = pPrimInstDrawEntryPS2->m_pDMAChain;
                    pVifDrawChain->AddCallPacket(pPrimDrawEntryPS2->m_Chain, 0);
                    pVifDrawChain->AddRefPacket(pMatrix, 3, VIF_UNPACK_TEXTURED_OBJECT_MATRIX);
                    pVifDrawChain->AddRefPacket(pLightToView44, 4, VIF_UNPACK_TEXTURED_PROJECTION);
                    pVifDrawChain->AddRefPacket(m_ShadowCasterGifTags, 2, VIF_UNPACK_TEXTURED_GIF_TAGS);
                    pVifDrawChain->AddRefPacket(m_ShadowCasterRegs, 6, VIF_UNPACK_TEXTURED_GS_REGS);
                    if (pStrips->lType != PRIMTYPE_STRIPS_DOT3) {
                        pVifDrawChain->AddCallPacket(pChain + 4, 0);
                    } else {
                        pVifDrawChain->AddCallPacket(reinterpret_cast<const void *>(pChain[1]), 0);
                    }
                }
            }
        }
    }
    uint8 lShadowLODMask = pBoneModify->GetShadowDrawLODMask();
    void *pCasterChain = pVifDrawChain->AddQuadsEnd(10);
    ZVifChain1 VifChain(pCasterChain, 6);
    ZMatrix *pMatrix = &pGeomDrawEntry->m_RootMatrix;
    VifChain.BeginCntPacket(VIF_UNPACK_CASTER_COLOR);
    VifChain.Add128(0);
    VifChain.EndPacket();
    VifChain.AddRefPacket(pLightToView44, 4, VIF_UNPACK_CASTER_MATRIX);
    VifChain.AddRefPacket(m_ShadowCasterGifTags, 2, VIF_UNPACK_CASTER_GIF_TAGS);
    VifChain.AddRefPacket(m_ShadowCasterRegs, 6, VIF_UNPACK_CASTER_GS_REGS);
    VifChain.BeginRetPacket(0);
    VifChain.EndPacket();
    pVifDrawChain->AddRefPacket(0, 0, VIF_ITOP_FLUSH_SHADOW);
    pVifDrawChain->AddRefPacket(0, 0, VIF_OFFSET_BASE_CASTER);
    pVifDrawChain->AddRefPacket(0, 0, VIF_MSCAL);
    ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
    for (uint32 lPrimInst = 0; lPrimInst != pGeomDrawEntry->m_lNrActivePrimInstances; lPrimInst++) {
        ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<ZPrimInstDrawEntryPS2 *>(pActivePrimInstances[lPrimInst].m_pPrimInstDrawEntry);
        if (!pPrimInstDrawEntryPS2 || !pPrimInstDrawEntryPS2->IsActive()) {
            continue;
        }
        const SPrimDrawSetup *pStrips = static_cast<const SPrimDrawSetup *>(pActivePrimInstances[lPrimInst].m_pPrim);
        if (pStrips->lLODControl & lShadowLODMask) {
            pVifDrawChain->AddCallPacket(pCasterChain, 0);
            pVifDrawChain->AddRefPacket(pMatrix, 3, VIF_UNPACK_CASTER_OBJECT_MATRIX);
            pVifDrawChain->AddCallPacket(pPrimInstDrawEntryPS2->m_pDMAChain, 0);
        }
    }
    for (uint32 b = 0; b != AttachedLinkObjects.Count(); b++) {
        ZBaseGeom *pBaseGeom = AttachedLinkObjects[b];
        ZGeomDrawEntry *pDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pBaseGeom->m_lDrawId));
        if (pDrawEntry) {
            GetShadowLODLevel(pBaseGeom->m_lDrawId);
            ZMatrix *pMatrix = &pDrawEntry->m_RootMatrix;
            ZActivePrimInstance *pActivePrimInstances = pDrawEntry->m_pActivePrimInstances;
            for (uint32 lPrimInst = 0; lPrimInst != pDrawEntry->m_lNrActivePrimInstances; lPrimInst++) {
                ZPrimInstDrawEntryPS2 *pPrimInstDrawEntryPS2 = static_cast<ZPrimInstDrawEntryPS2 *>(pActivePrimInstances[lPrimInst].m_pPrimInstDrawEntry);
                if (pPrimInstDrawEntryPS2) {
                    pVifDrawChain->AddCallPacket(pCasterChain, 0);
                    pVifDrawChain->AddRefPacket(pMatrix, 3, VIF_UNPACK_CASTER_OBJECT_MATRIX);
                    pVifDrawChain->AddCallPacket(pPrimInstDrawEntryPS2->m_pDMAChain, 0);
                }
            }
        }
    }
    return true;
}

// 0x002a349c: ZOldDrawPS2::PrimInstanceCreateStaticShadow (436 bytes)
bool ZOldDrawPS2::PrimInstanceCreateStaticShadow(ZPrimInstDrawEntry *pPrimInstDrawEntry, ZGeomDrawEntry *pGeomDrawEntry, const SPrims *pPrim) {
    ZPrimInstDrawEntryPS2 *pPS2Entry = static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstDrawEntry);
    const SPrimShadowMesh *pShadowMesh = reinterpret_cast<const SPrimShadowMesh *>(pPrim);
    const bool bGotTexProj = pShadowMesh->lTempHeader != 0;
    const int lChainSize = bGotTexProj ? 0x30 : 0x20;
    pPS2Entry->m_lLightColorsSize = 0;
    pPS2Entry->m_lChainSize = lChainSize;
    pPS2Entry->m_pDMAChain = static_cast<uint32 *>(Alloc(lChainSize, 0, 0));
    if (!pPS2Entry->m_pDMAChain) {
        return false;
    }
    ZVifChain1 Chain(pPS2Entry->m_pDMAChain, lChainSize >> 4);
    const int iVifStreamSize = pShadowMesh->iSizeOfVifStream;
    const SPrims *pVifStream = ResolvePrim(pShadowMesh->uVifStreamPrim);
    if (bGotTexProj) {
        const SPrims *pTexProj = ResolvePrim(pShadowMesh->lTempHeader);
        Chain.Add32(DMATAG_REF | 3);
        Chain.Add32(reinterpret_cast<uint32>(pTexProj));
        Chain.Add64(VIF_UNPACK_TEX_PROJ_PLANES);
    }
    Chain.Add32(DMATAG_REF | (iVifStreamSize >> 4));
    Chain.Add32(reinterpret_cast<uint32>(pVifStream));
    Chain.Add64(VIFCODE_MSCAL | STATIC_SHADOW_PROGRAM);
    Chain.BeginPacket();
    Chain.Add32(DMATAG_RET);
    Chain.Add32(0);
    Chain.Add64(0);
    Chain.EndPacket();
    return true;
}

// 0x002a3650: ZOldDrawPS2::CalcDot3ChainForDots (20 bytes)
uint32 ZOldDrawPS2::CalcDot3ChainForDots(const SPrimStripsDot3PS2 *pStrips) {
    return pStrips->lNrChunks * 10 + 1;
}

// 0x002a3664: ZOldDrawPS2::CalcDot3ChainForColors (44 bytes)
uint32 ZOldDrawPS2::CalcDot3ChainForColors(const SPrimStripsDot3PS2 *pStrips) {
    if (pStrips->lNormalMapId != 0) {
        return pStrips->lNrChunks * 10 + 1;
    }
    return pStrips->lNrChunks * 9 + 1;
}

// 0x002a3690: ZOldDrawPS2::UnpackAndFixAlign (192 bytes)
void ZOldDrawPS2::UnpackAndFixAlign(ZVifChain1 *pChain, const uint16 *pData, const int iNrElems, const int iUpackType, const uint32 vuAddr, const bool bIs16Elems, const bool bEnableMask, const bool bWithSign) {
    const int iIsHalfWord = bIs16Elems ? 1 : 0;
    const int32 uOffByNrEntries = (reinterpret_cast<uint32>(pData) - (reinterpret_cast<uint32>(pData) & 0xfffffff0)) >> (2 - iIsHalfWord);
    const int32 uNrElemsTotal = iNrElems + (iIsHalfWord << 2);
    const int32 uNrQuads = (uNrElemsTotal + uOffByNrEntries + 3) >> (iIsHalfWord + 2);
    uint64 uTTE = bWithSign ? 0 : VIFCODE_UNPACK_USN;
    uTTE |= (bEnableMask ? VIFCODE_UNPACK_MASK : 0) | static_cast<uint64>((static_cast<uint32>(iUpackType | VIFCODE_UNPACK_CMD) << 24) | (static_cast<uint32>(uNrQuads * (4 << iIsHalfWord)) << 16) | (vuAddr - uOffByNrEntries) | VIFCODE_UNPACK_FLG);
    pChain->AddRefPacket(reinterpret_cast<const void *>(reinterpret_cast<uint32>(pData) & 0xfffffff0), uNrQuads, (uTTE << 32) | VIF_STCYCL_1_1);
}

// 0x002a3750: ZOldDrawPS2::CreateDot3GeomChain (1036 bytes)
void ZOldDrawPS2::CreateDot3GeomChain(ZVifChain1 *pChain, const float *pVertices, const float *pUVCds, const uint32 *pColors, const ZPrimChunk *pPrimChunks, const bool bColors16, const uint32 *pLightColors, const uint32 *pLightDirections, const SPrimStripsDot3PS2 *pStrips, const bool bIsTangentChain) {
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIF_FLUSH_DOT3_PROGRAM);
    for (uint32 c = 0; c < pStrips->lNrChunks; c++) {
        const SPrims *pLengths = ResolvePrim(pPrimChunks->m_lLengths);
        const uint32 lNrStrips = pPrimChunks->m_lNrStrips;
        const uint32 lElems = pPrimChunks->m_lNrElems;
        uint32 lLengthsSize = lElems * 2;
        UnpackAndFixAlign(pChain, reinterpret_cast<const uint16 *>(pLightColors), lElems, 0xe, 3, false, false, bIsTangentChain);
        UnpackAndFixAlign(pChain, reinterpret_cast<const uint16 *>(pColors), lElems, bColors16 ? 0xf : 0xe, lLengthsSize + lElems + 3, bColors16, false, bIsTangentChain);
        if (bIsTangentChain || pStrips->lNormalMapId) {
            UnpackAndFixAlign(pChain, reinterpret_cast<const uint16 *>(pLightDirections), lElems, 0, 3, false, true, false);
        }
        pChain->AddRefPacket(pVertices, pPrimChunks->m_lDMAVertexSize, VIF_STROW_STCYCL_1_2);
        pChain->AddRefPacket(pUVCds, pPrimChunks->m_lDMAUVSize, VIF_STROW_STCYCL_1_2);
        pChain->AddRefPacket(pLengths, (lNrStrips + 15) >> 4, (static_cast<uint64>(((((lNrStrips + 15) >> 4) * 4) << 16) | (lElems * 4 + 3) | VIFCODE_UNPACK_STRIPS) << 32) | VIF_STCYCL_1_1);
        pChain->BeginCntPacket(VIF_UNPACK_DOT3_SETUP);
        pChain->Add32(lElems);
        pChain->Add32(lNrStrips);
        pChain->Add32(FloatValueBits(pPrimChunks->m_fVertexScale));
        pChain->Add32(FloatValueBits(pStrips->fUVScale));
        pChain->Add32(FloatValueBits(pPrimChunks->m_vSphere[0]));
        pChain->Add32(FloatValueBits(pPrimChunks->m_vSphere[1]));
        pChain->Add32(FloatValueBits(pPrimChunks->m_vSphere[2]));
        pChain->Add32(FloatValueBits(pPrimChunks->m_vSphere[3]));
        pChain->EndPacket();
        if (c == pStrips->lNrChunks - 1) {
            pChain->BeginRetPacket(VIF_MSCAL_DOT3);
        } else {
            pChain->BeginCntPacket(VIF_MSCAL_DOT3);
        }
        pChain->EndPacket();
        pVertices += pPrimChunks->m_lDMAVertexSize * 4;
        pUVCds += pPrimChunks->m_lDMAUVSize * 4;
        pLightDirections += lElems;
        pLightColors += lElems;
        if (pColors != g_WhiteChunk) {
            pColors = bColors16 ? reinterpret_cast<const uint32 *>(reinterpret_cast<const uint8 *>(pColors) + lLengthsSize) : pColors + lElems;
        }
        pPrimChunks++;
    }
}

// 0x002a3b5c: ZOldDrawPS2::PrimInstanceCreateDot3Mesh (796 bytes)
bool ZOldDrawPS2::PrimInstanceCreateDot3Mesh(ZPrimInstDrawEntry *pPrimInstDrawEntry, ZGeomDrawEntry *pGeomDrawEntry, const SPrims *pPrim) {
    ZPrimInstDrawEntryPS2 *pPS2Entry = static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstDrawEntry);
    const SPrimStripsDot3PS2 *pStrips = static_cast<const SPrimStripsDot3PS2 *>(pPrim);
    const uint32 uChainSizeAlloc1 = CalcDot3ChainForDots(pStrips);
    const uint32 uChainSizeAlloc2 = CalcDot3ChainForColors(pStrips);
    const uint32 uChainSizeAlloc = uChainSizeAlloc1 + uChainSizeAlloc2 + 1;
    pPS2Entry->m_pGeomDrawEntry->m_pBaseGeom->AddControl(BASEGEOM_LightDirty);
    pPS2Entry->m_lLightColorsSize = pStrips->lNrEntries * 8;
    pPS2Entry->m_lChainSize = uChainSizeAlloc << 4;
    const float *pVertices = reinterpret_cast<const float *>(ResolvePrim(pStrips->lVertices));
    const float *pUVCds = reinterpret_cast<const float *>(ResolvePrim(pStrips->lUVCds));
    const uint32 *pTangents = reinterpret_cast<const uint32 *>(ResolvePrim(pStrips->lTangents));
    const uint32 *pBiNormals = reinterpret_cast<const uint32 *>(ResolvePrim(pStrips->lBiNormals));
    const uint32 *pColors = reinterpret_cast<const uint32 *>(PrimHandlePointer(pStrips->lColors));
    const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(pStrips->lPrimChunks));
    uint32 *pDMAChain = static_cast<uint32 *>(Alloc(pPS2Entry->AllocSize(), 0, 0));
    pPS2Entry->m_pDMAChain = pDMAChain;
    if (!pDMAChain) {
        pPS2Entry->m_lLightColorsSize = 0;
        pPS2Entry->m_lChainSize = 0;
        return false;
    }
    const bool bColors16 = (pStrips->lColors & 0x80000000) != 0;
    if (!pColors) {
        pColors = g_WhiteChunk;
    }
    SDot3ChainHeader *pDot3 = reinterpret_cast<SDot3ChainHeader *>(pDMAChain);
    uint128 *pChainForDots = reinterpret_cast<uint128 *>(pDot3 + 1);
    uint128 *pChainForColors = pChainForDots + uChainSizeAlloc1;
    uint32 *pLightColors = reinterpret_cast<uint32 *>(pChainForColors + uChainSizeAlloc2);
    uint32 *pLightDirections = pLightColors + pStrips->lNrEntries;
    memsetuint32(reinterpret_cast<uint32 *>(reinterpret_cast<uint32>(pLightColors) | DMA_CHAIN_UNCACHED_SEGMENT), 0x808080, pStrips->lNrEntries);
    memsetuint32(reinterpret_cast<uint32 *>(reinterpret_cast<uint32>(pLightDirections) | DMA_CHAIN_UNCACHED_SEGMENT), 0x62d7d7, pStrips->lNrEntries);
    pDot3->lDotsAddress = reinterpret_cast<uint32>(pChainForDots);
    pDot3->lColorsAddress = reinterpret_cast<uint32>(pChainForColors);
    pDot3->pLightColors = pLightColors;
    pDot3->pLightDirections = pLightDirections;
    ZVifChain1 Chain1(pChainForDots, uChainSizeAlloc1);
    ZVifChain1 Chain2(pChainForColors, uChainSizeAlloc2);
    CreateDot3GeomChain(&Chain1, pVertices, pUVCds, pBiNormals, pPrimChunks, false, pTangents, pLightDirections, pStrips, true);
    CreateDot3GeomChain(&Chain2, pVertices, pUVCds, pColors, pPrimChunks, bColors16, pLightColors, pLightDirections, pStrips, false);
    return true;
}

// 0x002a3e78: ZOldDrawPS2::PrimInstanceCreateWaterPatch (1404 bytes)
bool ZOldDrawPS2::PrimInstanceCreateWaterPatch(ZPrimInstDrawEntry *pPrimInstDrawEntry, ZGeomDrawEntry *pGeomDrawEntry, const SPrims *pPrim) {
    float pUnprojectScaleBias[4];
    M33 m0;
    V3 p0;
    V3 xaxis;
    V3 zaxis;
    char szDebugText[128];
    ZPrimInstDrawEntryPS2 *pPS2Entry = static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstDrawEntry);
    const SPrimWaterPatch *pPatch = reinterpret_cast<const SPrimWaterPatch *>(ResolvePrim(static_cast<const SPrimDrawSetup *>(pPrim)->lTempHeader));
    SWaterPatchInst *pWaterPatch = g_pWaterManager->AllocWaterPatch(pPrimInstDrawEntry);
    if (!pWaterPatch) {
        return false;
    }
    pGeomDrawEntry->m_pBaseGeom->GetRootTM(m0, p0);
    float fAxisY = 0.0f;
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < 3; i++) {
            xaxis[1] = fAxisY = m0[7];
        }
    }
    xaxis[0] = m0[6];
    xaxis[1] = fAxisY;
    xaxis[2] = m0[8];
    v3copy(zaxis, m0);
    float fXScale = vlen(xaxis);
    float fZScale = vlen(zaxis);
    pWaterPatch->iXsegs = pPatch->m_iXSegs;
    pWaterPatch->iZsegs = pPatch->m_iZSegs;
    pWaterPatch->fSegSizeX = pPatch->m_fXSize * fXScale / static_cast<float>(pPatch->m_iXSegs);
    pWaterPatch->fSegSizeZ = pPatch->m_fZSize * fZScale / static_cast<float>(pPatch->m_iZSegs);
    pWaterPatch->fXPos = p0[0] + pPatch->m_vPos[0];
    pWaterPatch->fYPos = p0[1];
    pWaterPatch->fZPos = p0[2] + pPatch->m_vPos[2];
    pWaterPatch->iRipples = 0;
    pWaterPatch->fPass0ColorR = pPatch->m_pColor0[0] / 255.0f;
    pWaterPatch->fPass0ColorG = pPatch->m_pColor0[1] / 255.0f;
    pWaterPatch->fPass0ColorB = pPatch->m_pColor0[2] / 255.0f;
    pWaterPatch->fPass0ColorA = pPatch->m_pColor0[3] / 255.0f;
    pWaterPatch->fPass1ColorR = pPatch->m_pColor1[0] / 255.0f;
    pWaterPatch->fPass1ColorG = pPatch->m_pColor1[1] / 255.0f;
    pWaterPatch->fPass1ColorB = pPatch->m_pColor1[2] / 255.0f;
    pWaterPatch->fPass1ColorA = pPatch->m_pColor1[3] / 255.0f;
    pWaterPatch->dwDrawMode = pPatch->m_lFlags;
    pWaterPatch->fReflectScale = pPatch->m_fReflectScale;
    pWaterPatch->fRefractScale = pPatch->m_fRefractScale;
    pWaterPatch->fFresnelMin = pPatch->m_fFresnelMin;
    for (int i = 0; i < 4; i++) {
        const SWaterPatchSineWaveDesc &sdesc = pPatch->m_pWavesDesc[i];
        const float freq = 6.2831855f / sdesc.m_fWaveLength;
        pWaterPatch->pSineWaves[i].fP = freq * sdesc.m_fWaveDir[0];
        pWaterPatch->pSineWaves[i].fAmplitude = sdesc.m_fWaveAmplitude;
        pWaterPatch->pSineWaves[i].fQ = freq * sdesc.m_fWaveDir[1];
        pWaterPatch->pSineWaves[i].fR = 0.0f;
        pWaterPatch->pSineWavesSpeed[i] = sdesc.m_fWaveSpeed;
        pWaterPatch->pSineWavesFreq[i] = freq;
    }
    const ZPS2Setup *pSetup = m_pRenderDraw->GetSetup();
    pPS2Entry->m_lLightColorsSize = 0;
    const int lChainSize = WATER_PATCH_CHAIN_SIZE;
    pPS2Entry->m_lChainSize = lChainSize;
    pPS2Entry->m_pDMAChain = static_cast<uint32 *>(Alloc(lChainSize, 0, 0));
    if (!pPS2Entry->m_pDMAChain) {
        return false;
    }
    ZVifChain1 Chain(pPS2Entry->m_pDMAChain, lChainSize >> 4);
    const uint32 lDrawX = pSetup->GetDisplayBufferX();
    const uint32 lDrawY = pSetup->GetDisplayBufferY();
    const uint32 lLogX = Log2RoundUp(lDrawX);
    const uint32 lLogY = Log2RoundUp(lDrawY);
    const uint32 lDrawXPow2 = 1 << lLogX, lDrawYPow2 = 1 << lLogY;
    pSetup->CalcDepthMode(pSetup->GetDrawBufferDepth());
    pUnprojectScaleBias[0] = 1.0f / static_cast<float>(lDrawXPow2);
    pUnprojectScaleBias[1] = 1.0f / static_cast<float>(lDrawYPow2);
    pUnprojectScaleBias[2] = static_cast<float>(lDrawX);
    pUnprojectScaleBias[3] = static_cast<float>(lDrawY);
    Chain.BeginPacket();
    Chain.Add32(DMATAG_CNT);
    Chain.Add32(0);
    Chain.Add64(VIF_UNPACK_WATER_SCALES);
    Chain.Add128(*reinterpret_cast<const uint128 *>(pUnprojectScaleBias));
    Chain.EndPacket();
    Chain.Add32(DMATAG_REF);
    Chain.Add32(0);
    Chain.Add64(VIF_FLUSH_WATER_PROGRAM);
    Chain.Add32(DMATAG_REF | WATER_PATCH_GRID_QUADS);
    Chain.Add32(reinterpret_cast<uint32>(pWaterPatch));
    Chain.Add64(VIF_UNPACK_WATER_GRID);
    Chain.Add32(DMATAG_REF | WATER_PATCH_WAVE_QUADS);
    Chain.Add32(reinterpret_cast<uint32>(pWaterPatch->pSineWaves));
    Chain.Add64(VIF_UNPACK_WATER_WAVES);
    pWaterPatch->u32RippleChainSize = static_cast<uint32>(Chain.Current() - Chain.Start());
    pWaterPatch->pRippleChainStart = reinterpret_cast<uint32 *>(Chain.Current());
    return true;
}

// 0x002a43f4: ZOldDrawPS2::PrimInstanceCreateScatter (1964 bytes)
bool ZOldDrawPS2::PrimInstanceCreateScatter(ZPrimInstDrawEntry *pPrimInstDrawEntry, ZGeomDrawEntry *pGeomDrawEntry, const SPrims *pPrim) {
    static float g_front = 10.0f;
    static float g_back = 200000.0f;
    enum {
        SCATTER_SUBGRID_CELLS = 8,
        SCATTER_MASTER_TILE_COUNT = 8,
        SCATTER_VIF_MAX_ENTRIES = 256,
        SCATTER_MASTER_TILE_STRIDE = 3,
        DMA_QUAD_BYTES = 16,
        SCATTER_VERTICES_PER_QUAD = DMA_QUAD_BYTES / sizeof(SScatterTileVertex)
    };
    const SScatterHeader *pScatter = static_cast<const SScatterHeader *>(pPrim);
    int lSubGridX = (pScatter->lTileX + SCATTER_SUBGRID_CELLS - 1) / SCATTER_SUBGRID_CELLS;
    int lSubGridZ = (pScatter->lTileZ + SCATTER_SUBGRID_CELLS - 1) / SCATTER_SUBGRID_CELLS;
    int lChainSizeQ = 21 + ((pScatter->lObjsInMaster + 0xff) >> 8) + ((pScatter->lDistributionSize + 0xff) >> 8) + lSubGridX * lSubGridZ * 3 + 1;
    int lChainSize = lChainSizeQ << 4;
    ZPrimInstDrawEntryPS2 *pEntry = static_cast<ZPrimInstDrawEntryPS2 *>(pPrimInstDrawEntry);
    pEntry->m_lLightColorsSize = 0;
    pEntry->m_lChainSize = lChainSize;
    pEntry->m_pDMAChain = static_cast<uint32 *>(Alloc(lChainSize, 0, 0));
    if (!pEntry->m_pDMAChain) {
        return false;
    }
    const uint8 *pMasterTiles = reinterpret_cast<const uint8 *>(ResolvePrim(pScatter->lMasterPrim));
    ZVifChain1 Chain(pEntry->m_pDMAChain, lChainSize >> 4);
    int nPrimBankSize = pScatter->lMasterSize / 3;
    int nTileAddr = 0x3cd - nPrimBankSize;
    int nVtxAddr = nTileAddr - 0x146;
    int nVtxBankSize = nVtxAddr / 2;
    int nVtxBanks = (nVtxBankSize - 1) / 5;
    int lRemain;
    int lCurAddr;
    const SScatterTileVertex *pTileInstances;
    Chain.BeginCntPacket(VIF_UNPACK_SCATTER_PROGRAM);
    Chain.Add64(VIF_SCATTER_STROW);
    Chain.Add64(VIF_SCATTER_CONSTANT_TAG);
    Chain.Add32(nTileAddr);
    Chain.Add32(nVtxAddr);
    Chain.Add32(nVtxBankSize);
    Chain.Add32(nVtxBanks);
    Chain.AddFloat(pScatter->fWidth);
    Chain.AddFloat(pScatter->fHeight);
    Chain.AddFloat(pScatter->fRandomHeight);
    Chain.AddFloat(1.0f);
    Chain.AddFloat(g_front);
    Chain.AddFloat(pScatter->fDrawDist);
    Chain.AddFloat(pScatter->fDrawDist);
    Chain.AddFloat(0.0025f);
    Chain.AddFloat(pScatter->vBaseline[0]);
    Chain.AddFloat(pScatter->vBaseline[1]);
    Chain.AddFloat(pScatter->vBaseline[2]);
    Chain.Add32(pScatter->lObjsInMaster);
    Chain.AddFloat(pScatter->vScale[0]);
    Chain.AddFloat(pScatter->vScale[1]);
    Chain.AddFloat(pScatter->vScale[2]);
    Chain.Add32(0);
    Chain.Add32(pScatter->lColorA & 0xff);
    Chain.Add32((pScatter->lColorA >> 8) & 0xff);
    Chain.Add32((pScatter->lColorA >> 16) & 0xff);
    Chain.Add32(pScatter->lBillboardTypes);
    Chain.Add32(pScatter->lColorB & 0xff);
    Chain.Add32((pScatter->lColorB >> 8) & 0xff);
    Chain.Add32((pScatter->lColorB >> 16) & 0xff);
    Chain.Add32(0);
    Chain.EndPacket();
    Chain.AddRefPacket(pMasterTiles, SCATTER_MASTER_TILE_COUNT, (static_cast<uint64>(nTileAddr | VIFCODE_UNPACK_SCATTER_TILES) << 32) | VIF_STCYCL_1_1);
    pMasterTiles += SCATTER_MASTER_TILE_COUNT * DMA_QUAD_BYTES;
    lRemain = pScatter->lObjsInMaster;
    lCurAddr = nTileAddr + SCATTER_MASTER_TILE_COUNT;
    do {
        int lCnt = lRemain <= SCATTER_VIF_MAX_ENTRIES ? lRemain : SCATTER_VIF_MAX_ENTRIES;
        int lQuads = (lCnt * SCATTER_MASTER_TILE_STRIDE + DMA_QUAD_BYTES - 1) / DMA_QUAD_BYTES;
        Chain.AddRefPacket(pMasterTiles, lQuads, (static_cast<uint64>(((lCnt & 0xff) << 16) | lCurAddr | VIFCODE_UNPACK_MASTER_TILES) << 32) | VIF_STCYCL_1_1);
        lRemain -= lCnt;
        lCurAddr += lCnt;
        pMasterTiles += lQuads * DMA_QUAD_BYTES;
    } while (lRemain > 0);
    {
        const uint8 *pWork = reinterpret_cast<const uint8 *>(ResolvePrim(pScatter->lDistributionPrim));
        Chain.AddRefPacket(0, 0, VIF_STMASK_SCATTER);
        int lRemain = pScatter->lDistributionSize;
        int lCurAddr = nTileAddr + SCATTER_MASTER_TILE_COUNT;
        do {
            int lCnt = lRemain <= SCATTER_VIF_MAX_ENTRIES ? lRemain : SCATTER_VIF_MAX_ENTRIES;
            int lSizeQ = (lCnt + DMA_QUAD_BYTES - 1) / DMA_QUAD_BYTES;
            Chain.AddRefPacket(pWork, lSizeQ, (static_cast<uint64>(((lCnt & 0xff) << 16) | lCurAddr | VIFCODE_UNPACK_DISTRIBUTION) << 32) | VIF_STCYCL_1_1);
            lRemain -= lCnt;
            lCurAddr += lCnt;
            pWork += lSizeQ * DMA_QUAD_BYTES;
        } while (lRemain > 0);
    }
    Chain.BeginCntPacket(0);
    Chain.Add32(0);
    Chain.Add32(0);
    Chain.Add32(VIFCODE_FLUSH);
    Chain.BeginDirectPacket();
    Chain.BeginGifPacket(&g_GifTagRegsAD);
    Chain.AddReg(GS_REG_TEST_1, (static_cast<uint64>(pScatter->lAlphaRef) << 4) | GS_TEST_1_BASE);
    Chain.AddReg(GS_REG_ALPHA_1, GS_ALPHA_1_BLEND);
    Chain.AddReg(GS_REG_ZBUF_1, m_pRenderDraw->GetSetup()->GetGifRegZBufferEnable());
    Chain.AddReg(GS_REG_FOGCOL, RoomFogColor());
    Chain.EndGifPacket();
    Chain.EndDirectPacket();
    Chain.EndPacket();
    Chain.AddRefPacket(0, 0, VIF_MSCAL_SCATTER);
    Chain.AddRefPacket(0, 0, (static_cast<uint64>(VIFCODE_OFFSET_SCATTER) << 32) | (nVtxAddr | VIFCODE_BASE));
    pTileInstances = reinterpret_cast<const SScatterTileVertex *>(pScatter + 1);
    for (int iSubZ = 0; iSubZ < lSubGridZ; iSubZ++) {
        int lStopZ = pScatter->lTileZ - iSubZ * SCATTER_SUBGRID_CELLS;
        if (lStopZ > SCATTER_SUBGRID_CELLS) {
            lStopZ = SCATTER_SUBGRID_CELLS;
        }
        for (int iSubX = 0; iSubX < lSubGridX; iSubX++) {
            int lStopX = pScatter->lTileX - iSubX * SCATTER_SUBGRID_CELLS;
            if (lStopX > SCATTER_SUBGRID_CELLS) {
                lStopX = SCATTER_SUBGRID_CELLS;
            }
            int nVtxBankSizePackedQ = (lStopX + 1) * (lStopZ + 1);
            int lVtx = (nVtxBankSizePackedQ * static_cast<int>(sizeof(SScatterTileVertex)) + DMA_QUAD_BYTES - 1) / DMA_QUAD_BYTES;
            Chain.AddRefPacket(pTileInstances, 1, VIF_UNPACK_TILE_INSTANCES);
            pTileInstances += SCATTER_VERTICES_PER_QUAD;
            Chain.AddRefPacket(pTileInstances, lVtx, static_cast<uint64>((nVtxBankSizePackedQ << 17) | VIFCODE_UNPACK_TILE_GRID) << 32);
            pTileInstances += lVtx * SCATTER_VERTICES_PER_QUAD;
            Chain.AddRefPacket(0, 0, VIF_MSCAL_SCATTER_END);
        }
    }
    Chain.BeginRetPacket(VIF_FLUSH);
    Chain.EndPacket();
    return true;
}

// 0x00459be0: ZOldDrawPS2::~ZOldDrawPS2 (36 bytes)
ZOldDrawPS2::~ZOldDrawPS2() {
}

// 0x00459c38: TRANS_FROMSP_WAIT (152 bytes)
void TRANS_FROMSP_WAIT(void *maindest, int spr, int qsize) {
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
    }
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) & DMA_CHCR_STR) {
    }
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_MADR) = reinterpret_cast<uint32>(maindest);
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_SADR) = spr;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_QWC) = qsize;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) = DMA_CHCR_STR;
    ZSyncMemory();
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
    }
}

// 0x00459cd0: TRANS_TOSP_WAIT (156 bytes)
void TRANS_TOSP_WAIT(const void *addr, int spdst, int qsize) {
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
    }
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) & DMA_CHCR_STR) {
    }
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_SADR) = spdst & 0x3fff;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_QWC) = qsize;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_MADR) = reinterpret_cast<uint32>(addr);
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) = DMA_CHCR_STR;
    ZSyncMemory();
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) & DMA_CHCR_STR) {
    }
}

template uint32 ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::EntrySize() const;
template ZTextureDrawEntry *ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::Remove(ZTextureDrawEntry *);
template uint8 ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZTextureDrawEntry *);
template void ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZTextureDrawEntryPS2, ZTextureDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::EntrySize() const;
template ZPrimDrawEntry *ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::Remove(ZPrimDrawEntry *);
template uint8 ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZPrimDrawEntry *);
template void ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZPrimDrawEntryPS2, ZPrimDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::EntrySize() const;
template ZPrimInstDrawEntry *ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::Remove(ZPrimInstDrawEntry *);
template uint8 ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZPrimInstDrawEntry *);
template void ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZPrimInstDrawEntryPS2, ZPrimInstDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::EntrySize() const;
template ZLightDrawEntry *ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::Remove(ZLightDrawEntry *);
template uint8 ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZLightDrawEntry *);
template void ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZLightDrawEntryPS2, ZLightDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::EntrySize() const;
template ZMatrix *ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::Add();
template void ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::Remove(ZMatrix *);
template uint8 ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::GetEntryArrayIndex(ZMatrix *);
template void ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZOverrideMatrix, ZMatrix, ZArrayBlock>::ClearThis();
#endif
