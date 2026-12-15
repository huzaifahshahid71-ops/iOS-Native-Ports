#include "engine/drawing/_ps2/loader_sequence_player_ps2.h"
#include "engine/geomsbase/zloader_sequence_setup.h"
#include "engine/system/debugbreak.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/iozip.h"
#include "engine/system/sysfile.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/loader_sequence_script.h"
#include "engine/zstdlib/zstring.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/system/_ps2/ps2registers.h"
#include "engine/system/sync.h"
#include "engine/system/_ps2/interrupts.h"
#include "engine/system/_ps2/leadingbits.h"
#include "engine/system/_ps2/floatingregisters.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"

extern "C" void *sceGsSyncVCallback(int (*pCallback)(int));

static int MyVSyncHandler(int a);
static void Get_Prim_Data(char *&pPrimBuffer, int32 &iPrimSize, FsZip_t &zip);
static void Get_Geoms_Data(char *&pGeomsData, uint32 &iGeomsDataSize, FsZip_t &zip);
static const char *Get_My_Data(char *pGeomsData, char *pPrimBuffer);
static MYSTR Calc_Total_Name(const char *pzFile);

typedef ZLoader_Sequence_Script_Reader::ZLoader_Sequence_Info ZLoader_Sequence_Info;

bool InstallTextureBuffer(FsZip_t &zip, const char *pPicture_Names_And_Prims, const char *pPrimBuffer, ZLoader_Sequence_Info *pInfo);
static void UploadTexture(ZTexturePS2 *pTexture, unsigned long &tex0Set, uint32 &lFreeVramBegin);

extern volatile bool g_bCDError;

enum {
    VIFCODE_STCYCL_WL_SHIFT = 8,
    VIFCODE_UNPACK_NUM_SHIFT = 16
};

enum { DMA_CHCR_BUSY = 0x100 };

enum EGifPackedRegister {
    GIF_REG_RGBAQ = 0x1,
    GIF_REG_ST = 0x2,
    GIF_REG_XYZ2 = 0x5
};

static const uint64 GIF_TAG_NLOOP_TWO = 2;
static const uint64 GIF_TAG_NLOOP_FOURTEEN = 0xe;
static const uint64 GIF_TAG_SPRITE_ST_RGBAQ_XYZ2 = static_cast<uint64>(0xc0bd) << 46 | GIF_TAG_EOP | GIF_TAG_NLOOP_TWO;
static const uint64 GIF_TAG_SPRITE_ST_XYZ2 = static_cast<uint64>(0x802d) << 46 | GIF_TAG_NLOOP_TWO;
static const uint64 GIF_TAG_SPRITE_RGBAQ_XYZ2 = static_cast<uint64>(0x801d) << 46 | GIF_TAG_EOP | GIF_TAG_NLOOP_TWO;
static const uint64 GIF_REGS_ST_RGBAQ_XYZ2 = (GIF_REG_XYZ2 << 8) | (GIF_REG_RGBAQ << 4) | GIF_REG_ST;
static const uint64 GIF_REGS_ST_XYZ2 = (GIF_REG_XYZ2 << 4) | GIF_REG_ST;
static const uint64 GIF_REGS_RGBAQ_XYZ2 = (GIF_REG_XYZ2 << 4) | GIF_REG_RGBAQ;
static const uint64 GS_TEXA_VALUE = static_cast<uint64>(0x81) << 32 | GIF_TAG_EOP | 0x7f;
static const uint64 GS_ALPHA_VALUE = 0x44;
static const uint64 GS_FRAME_ALPHA_MASK = static_cast<uint64>(0xff) << 56;
static const uint32 GS_TEX0_TW_512 = 9 << 26;
static const uint64 GS_TEX0_TH_512_DECAL = static_cast<uint64>(0x39) << 30;
static const uint32 GS_SCREEN_CENTER = 0x800;
static const uint32 GS_OFFSET_CENTER = 0x8000;
static const uint32 GS_SUBPIXELS = 16;
static const float GS_COLOR_SCALE = 128.5f;
static const float GS_SPRITE_HALF = 0.5f;
static const float GS_TEXTURE_HEIGHT = 512.0f;
static const uint32 VU_DATA_QUADS = 0x400;
static const uint32 VU_UNPACK_MAX_QUADS = 0xff;
static const uint32 MAX_TEXTURE_IDS = 0x800;
static const uint32 VRAM_TEXTURE_START = 0x400;

extern const uint8 VU_LoaderSeq_Begin[];
extern const uint8 VU_LoaderSeq_End[];

static const uint32 PALETTE_SIZE = 16;
static const uint32 PALETTE_QUADS = PALETTE_SIZE * PALETTE_SIZE * 4 / 16;
static const uint32 PALETTE_BLOCKS = 4;
static const uint32 SMALL_PALETTE_COLORS = 16;
static const float PALETTE_ALPHA_TO_GS = 0.5039215f;

// Set by the load-completion interrupt handler that MyVSyncHandler installs.
static volatile bool g_bIsFinished;
// Length of the currently playing sequence.
static float g_fFullProgressTime;
// Time of the last key frame of the currently playing sequence.
static float g_fLastKeyFrameTime;
// Playback clock: [0] is the elapsed time the VSync handler advances, [1] is
// the progress the loader asks for.
static float g_fParams[4];
// DMA chain buffer the VSync handler hands to the VIF.
static char g_VifChainData[48];

ZSet_Create_Func Loader_Sequence_Player_Create_Func(ZLoader_Sequence_PS2::Create);
bool g_interrupt = false;

// 0x00286c50: ZLoader_Sequence_PS2::Create (84 bytes)
ZLoader_Sequence_Player_Base *ZLoader_Sequence_PS2::Create() {
    static ZLoader_Sequence_PS2 instance;
    return &instance;
}

// 0x00286ca4: ZLoader_Sequence_PS2::ZLoader_Sequence_PS2 (20 bytes)
ZLoader_Sequence_PS2::ZLoader_Sequence_PS2() : m_bSuccess(false) {}

// 0x00286cb8: ZLoader_Sequence_PS2::~ZLoader_Sequence_PS2 (44 bytes)
ZLoader_Sequence_PS2::~ZLoader_Sequence_PS2() {
    ZDebugBreak();
}

// 0x00286d20: ZLoader_Sequence_PS2::Start (564 bytes)
void ZLoader_Sequence_PS2::Start() {
    m_bSuccess = false;
    if (!stristr(g_pSysInterface->m_sDefaultScene, "main") && !stristr(g_pSysInterface->m_sDefaultScene, "hideout"))
        return;
    MYSTR Zip_File_Name = Calc_Total_Name("LOADER_S.ZIP");
    if (!g_pSysFile->Exists(Zip_File_Name, false))
        return;
    FsZip_t zip;
    zip.initFS(Zip_File_Name, IOFS_READONLY);
    char *pGeomsData;
    uint32 iGeomsDataSize;
    char *pPrimBuffer;
    int32 iPrimSize;
    Get_Geoms_Data(pGeomsData, iGeomsDataSize, zip);
    Get_Prim_Data(pPrimBuffer, iPrimSize, zip);
    m_bSuccess = false;
    if (pGeomsData && pPrimBuffer) {
        const char *pMy_Data = Get_My_Data(pGeomsData, pPrimBuffer);
        if (pMy_Data) {
            uint32 iScriptSize = strlen(pMy_Data) + 1;
            if (iScriptSize) {
                ZLoader_Sequence_Info info;
                ZLoader_Sequence_Script_Reader Reader;
                Reader.Load_Script(&info, pMy_Data, iScriptSize);
                if (info.m_iPicture_Name_Count) {
                    const char *pPicture_Names_And_Prims =
                        pMy_Data + ((strlen(pMy_Data) + 4) & ~3);
                    if (InstallTextureBuffer(zip, pPicture_Names_And_Prims, pPrimBuffer, &info)) {
                        g_fFullProgressTime = Reader.Full_Progress_Time();
                        g_fLastKeyFrameTime = Reader.Last_KeyFrame_Time();
                        g_bIsFinished = false;
                        sceGsSyncVCallback(MyVSyncHandler);
                        m_bSuccess = true;
                    }
                }
            }
        }
    }
    delete pGeomsData;
    pGeomsData = 0;
    delete pPrimBuffer;
    pPrimBuffer = 0;
}

// 0x00286f54: ZLoader_Sequence_PS2::Finish (108 bytes)
void ZLoader_Sequence_PS2::Finish() {
    if (!m_bSuccess)
        return;
    Progress(1.0f);
    while (!g_bIsFinished) {
    }
    sceGsSyncVCallback(0);
    m_bSuccess = false;
}

// 0x00286fc0: ZLoader_Sequence_PS2::Progress (100 bytes)
void ZLoader_Sequence_PS2::Progress(float fProgress) {
    if (m_bSuccess) {
        g_fParams[1] = fProgress;
        return;
    }
    if (fProgress == 0.0f)
        return;
    ZRender *pRender = g_pSysInterface->WindowFirst;
    if (!pRender)
        return;
    pRender->ProgressBar(fProgress, 0xff7f0000, 0xff7f0000);
}

// 0x00287024: ZLoader_Sequence_PS2::Disable_Render (8 bytes)
void ZLoader_Sequence_PS2::Disable_Render() {
}

// 0x0028702c: ZLoader_Sequence_PS2::Enable_Render (8 bytes)
void ZLoader_Sequence_PS2::Enable_Render() {
}

// 0x00287034: Get_Prim_Data (168 bytes)
static void Get_Prim_Data(char *&pPrimBuffer, int32 &iPrimSize, FsZip_t &zip) {
    pPrimBuffer = 0;
    int32 iSize = zip.GetSize("*Loader_Sequence.PRM");
    iPrimSize = iSize;
    if (iSize > 0) {
        pPrimBuffer = new char[(iSize + 0xf) & ~0xf];
        zip.Load("*Loader_Sequence.PRM", pPrimBuffer, 0, 0);
    }
}

// 0x002870dc: Get_Geoms_Data (288 bytes)
static void Get_Geoms_Data(char *&pGeomsData, uint32 &iGeomsDataSize, FsZip_t &zip) {
    pGeomsData = 0;
    iGeomsDataSize = 0;
    int32 iGMSSize = zip.GetSize("*Loader_Sequence.GMS");
    if (iGMSSize <= 0)
        return;
    char *pGMSBuffer = new char[(iGMSSize + 0xf) & ~0xf];
    zip.Load("*Loader_Sequence.GMS", pGMSBuffer, 0, 0);
    ZPackedDataChunk pdc;
    pdc.setCustomBuffer(pGMSBuffer);
    iGeomsDataSize = pdc.unpackedLength();
    pGeomsData = new char[(iGeomsDataSize + 0xf) & ~0xf];
    pdc.unzip(pGeomsData, (iGeomsDataSize + 0xf) & ~0xf);
    delete pGMSBuffer;
}

// 0x002871fc: Get_My_Data (108 bytes)
// The packed world file stores a table of compiled geometry offsets; the entry
// that belongs to ZLoader_Sequence_Setup (TypeID 0x20011b) points at the prim
// buffer this player hands to the renderer.
struct SPackedGeomsTreeHeader {
    uint32 lNrPackedGeoms;
    SPackedGeomsTree aEntries[1];
};

struct SLoaderPictureEntry {
    int32 iPrim;
    uint32 iNrPrims;
    uint32 aPrims[1];
};

static const char *Get_My_Data(char *pGeomsData, char *pPrimBuffer) {
    const char *pScript = 0;
    uint32 lOffsetPackedGeomsTree = *reinterpret_cast<const uint32 *>(pGeomsData);
    SPackedGeomsTreeHeader *pPackedGeomsTreeHeader =
        reinterpret_cast<SPackedGeomsTreeHeader *>(pGeomsData + lOffsetPackedGeomsTree);
    uint32 lNrPackedGeoms = pPackedGeomsTreeHeader->lNrPackedGeoms;
    SPackedGeomsTree *pPackedGeomsTree = pPackedGeomsTreeHeader->aEntries;
    for (uint32 a = 0; a != lNrPackedGeoms; a++) {
        uint32 lOffset = (pPackedGeomsTree[a].lCompiledGeomOffset & 0x00ffffff) * 4;
        SCompiledGeom *pCompiledGeom = reinterpret_cast<SCompiledGeom *>(pGeomsData + lOffset);
        if (pCompiledGeom->lGeomType == GEOMCLASS_LoaderSequenceSetup) {
            uint32 iPrimOffset = pCompiledGeom->lPrim;
            pScript = pPrimBuffer + iPrimOffset;
            break;
        }
    }
    return pScript;
}

namespace {
struct SLoaderGifRegister {
    uint64 value;
    uint64 address;
};

struct SLoaderPicturePacket {
    SGifTag registerTag;
    SLoaderGifRegister texture;
    SGifTag spriteTag;
};

struct SLoaderPreKickPacket {
    SGifTag registerTag;
    SLoaderGifRegister textureFilter;
    SLoaderGifRegister scissor;
    SLoaderGifRegister perPixelAlphaBlend;
    SLoaderGifRegister textureAlpha;
    SLoaderGifRegister framebufferAlpha;
    SLoaderGifRegister depthTest;
    SLoaderGifRegister textureClamp;
    SLoaderGifRegister alphaBlend;
    SLoaderGifRegister zBuffer;
    SLoaderGifRegister fogColor;
    SLoaderGifRegister colorClamp;
    SLoaderGifRegister framebuffer;
    SLoaderGifRegister xyOffset;
    SLoaderGifRegister texture;
};

typedef char LoaderPicturePacketSize[(sizeof(SLoaderPicturePacket) == 0x30) ? 1 : -1];
typedef char LoaderPreKickPacketSize[(sizeof(SLoaderPreKickPacket) == 0xf0) ? 1 : -1];

const uint32 VU_PICTURE_COUNT_OFFSET = 0x150;
}

// 0x00287268: InstallTextureBuffer (3144 bytes)
bool InstallTextureBuffer(FsZip_t &zip, const char *pPicture_Names_And_Prims, const char *pPrimBuffer, ZLoader_Sequence_Info *pInfo) {
    uint32 iNr_Pictures_In_Buffer = *reinterpret_cast<const uint32 *>(pPicture_Names_And_Prims);
    const char *pFirst_Name = pPicture_Names_And_Prims + 4;

    int32 iTexSize = zip.GetSize("*Loader_Sequence.TEX");
    if (iTexSize <= 0)
        return false;

    char *pTextureBufMem = new char[iTexSize + 0x40];
    // Round up to the next 64-byte boundary inside the 0x40 extra bytes.
    char *textureBuffer = reinterpret_cast<char *>((reinterpret_cast<uint32>(pTextureBufMem) + 0x3f) & ~0x3f);
    zip.Load("*Loader_Sequence.TEX", textureBuffer, 0, 0);

    g_pRenderDll->CompactTextureBuffer(textureBuffer, iTexSize);

    uint32 lOffset = *reinterpret_cast<uint32 *>(textureBuffer);
    uint32 *pTexturesOffsets = reinterpret_cast<uint32 *>(textureBuffer + lOffset);
    uint32 lNrTextures = *pTexturesOffsets++;
    for (uint32 i = 0; i != lNrTextures; i++) {
        uint32 lTextureOffset = pTexturesOffsets[i];
        if (!lTextureOffset)
            continue;
        ZTexturePS2 *pTexture = reinterpret_cast<ZTexturePS2 *>(textureBuffer + lTextureOffset);
        if (pTexture->GetUserData())
            pTexture->SetUserData(textureBuffer + reinterpret_cast<uint32>(pTexture->GetUserData()));
        if (pTexture->m_lOffsetPaletteData)
            pTexture->m_lOffsetPaletteData = reinterpret_cast<uint32>(textureBuffer + pTexture->m_lOffsetPaletteData);
        if (pTexture->m_lOffsetTextureData)
            pTexture->m_lOffsetTextureData = reinterpret_cast<uint32>(textureBuffer + pTexture->m_lOffsetTextureData);
        if (pTexture->AnimData())
            pTexture->SetAnimData(reinterpret_cast<uint32 *>(textureBuffer + reinterpret_cast<uint32>(pTexture->AnimData())));
    }

    ZPS2Setup *pSetup = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst)->GetSetup();
    pSetup->ClearDraw(0);

    unsigned long *rgTex0Set = new unsigned long[MAX_TEXTURE_IDS];
    memset(rgTex0Set, 0, MAX_TEXTURE_IDS * sizeof(unsigned long));
    uint32 lFreeVramBegin = VRAM_TEXTURE_START;

    uint128 *rgVuData = new uint128[VU_DATA_QUADS];
    memset(rgVuData, 0, VU_DATA_QUADS * sizeof(uint128));

    *rgVuData = 0;
    uint128 *pVU = rgVuData + 2;
    float *pf = reinterpret_cast<float *>(rgVuData + 1);
    uint32 *pPreKickBuffer = reinterpret_cast<uint32 *>(rgVuData + 1) + 2;
    pf[0] = GS_SCREEN_CENTER - (pSetup->GetDrawBufferX() >> 1);
    pf[1] = GS_SCREEN_CENTER - (pSetup->GetDrawBufferY() >> 1);
    pf[2] = 0.0f;
    pf[3] = 0.0f;

    SLoaderPicturePacket *pPicturePacket = reinterpret_cast<SLoaderPicturePacket *>(pVU);
    pPicturePacket->registerTag.tag = GIF_TAG_NREG_ONE | GIF_TAG_NLOOP_ONE;
    pPicturePacket->registerTag.registers = GIF_REG_AD;
    pPicturePacket->texture.value = 0;
    pPicturePacket->texture.address = GS_REG_TEX0_1;
    pPicturePacket->spriteTag.tag = GIF_TAG_SPRITE_ST_RGBAQ_XYZ2;
    pPicturePacket->spriteTag.registers = GIF_REGS_ST_RGBAQ_XYZ2;

    pVU += VU_PICTURE_COUNT_OFFSET / sizeof(*pVU);
    *pVU++ = pInfo->m_iPicture_Name_Count;

    for (uint32 iPic = 0; iPic < pInfo->m_iPicture_Name_Count; iPic++) {
        const char *pPicture_Name = pInfo->m_pPicture_Name_Buffer + pInfo->m_pPicture_Name_Offsets_Buffer[iPic];
        const char *pCur_Buffer = pFirst_Name;
        int32 iPrim = -1;
        uint32 *pPrims = 0;
        for (uint32 iPicInBuf = 0; iPicInBuf != iNr_Pictures_In_Buffer; iPicInBuf++) {
            if (!strcmp(pCur_Buffer, pPicture_Name)) {
                pCur_Buffer += (strlen(pCur_Buffer) + 4) & ~3;
                SLoaderPictureEntry *pEntry = reinterpret_cast<SLoaderPictureEntry *>(const_cast<char *>(pCur_Buffer));
                iPrim = pEntry->iPrim;
                pPrims = pEntry->aPrims;
                break;
            }
            pCur_Buffer += (strlen(pCur_Buffer) + 4) & ~3;
            pCur_Buffer += sizeof(int32);
            uint32 inrprims = *reinterpret_cast<const uint32 *>(pCur_Buffer);
            pCur_Buffer += sizeof(uint32);
            pCur_Buffer += inrprims * sizeof(uint32);
        }

        if (iPrim == -1)
            continue;

        endian_uint32 *pPrimData = reinterpret_cast<endian_uint32 *>(const_cast<char *>(pPrimBuffer) + iPrim);
        uint32 iNumBlocks = *pPrimData;
        SSpriteArrayElementUV *pWinfaces = reinterpret_cast<SSpriteArrayElementUV *>(pPrimData + 1);
        pPrimData = reinterpret_cast<endian_uint32 *>(pWinfaces + iNumBlocks);
        uint32 iNumTextures = *pPrimData;

        *reinterpret_cast<uint32 *>(pVU++) = pInfo->m_iNr_Key_Frames;
        for (uint32 i = 0; i < pInfo->m_iNr_Key_Frames; i++) {
            SKeyFrame_Info *pKey = &pInfo->m_pKey_Frame_Info_Table[i];
            SPicture_Info *pPicture = pInfo->m_pPicture_Info_Table + i * pInfo->m_iPicture_Name_Count + iPic;
            float *pf = reinterpret_cast<float *>(pVU++);
            pf[0] = pKey->m_fTime;
            pf[1] = pPicture->m_iPosition_Interpolation == SPicture_Info::eTime ? 1.0f : 0.0f;
            pf[2] = pPicture->m_iPosition_Interpolation == SPicture_Info::eProgress ? 1.0f : 0.0f;
            pf[3] = 0.0f;
            pf = reinterpret_cast<float *>(pVU++);
            pf[0] = pPicture->m_fPosX;
            pf[1] = pPicture->m_fPosY;
            pf[2] = pPicture->m_fMultiply * GS_COLOR_SCALE;
            pf[3] = pPicture->m_fOpacity * GS_COLOR_SCALE;
        }

        uint32 *pVuNumTextures = reinterpret_cast<uint32 *>(pVU++);
        for (uint32 i = 0; i < iNumTextures; i++) {
            uint32 iPrim = pPrims[i];
            if (!iPrim)
                continue;
            if (pWinfaces[i].u[0] == pWinfaces[i].u[1])
                continue;
            if (pWinfaces[i].v[0] == pWinfaces[i].v[1])
                continue;
            SPrimHeader *pPrimHeader = reinterpret_cast<SPrimHeader *>(const_cast<char *>(pPrimBuffer) + iPrim);
            if (pPrimHeader->lType != PRIMTYPE_SPRITES_ARRAY)
                continue;
            uint16 i2 = static_cast<SPrims *>(pPrimHeader)->lTextureId;
            if (!i2)
                continue;
            if (!rgTex0Set[i2]) {
                for (uint32 j = 0; j < lNrTextures; j++) {
                    uint32 lTextureOffset = pTexturesOffsets[j];
                    if (!lTextureOffset)
                        continue;
                    ZTexturePS2 *pTexture = reinterpret_cast<ZTexturePS2 *>(textureBuffer + lTextureOffset);
                    if (pTexture->m_lTextureId == i2) {
                        UploadTexture(pTexture, rgTex0Set[i2], lFreeVramBegin);
                        break;
                    }
                }
            }
            if (!rgTex0Set[i2])
                continue;
            (*pVuNumTextures)++;
            uint64 *pTex0 = reinterpret_cast<uint64 *>(pVU++);
            pTex0[0] = rgTex0Set[i2];
            pTex0[1] = GS_REG_TEX0_1;
            pf = reinterpret_cast<float *>(pVU++);
            pf[0] = pWinfaces[i].p[0] - pWinfaces[i].fScale[0] * GS_SPRITE_HALF;
            pf[1] = -pWinfaces[i].p[1] - pWinfaces[i].fScale[1] * GS_SPRITE_HALF;
            pf[2] = pWinfaces[i].fScale[0];
            pf[3] = pWinfaces[i].fScale[1];
        }
    }

    delete pTextureBufMem;

    *pPreKickBuffer = pVU - rgVuData;

    SLoaderPreKickPacket *pSetupPacket = reinterpret_cast<SLoaderPreKickPacket *>(pVU);
    pSetupPacket->registerTag.tag = GIF_TAG_NREG_ONE | GIF_TAG_NLOOP_FOURTEEN;
    pSetupPacket->registerTag.registers = GIF_REG_AD;
    pSetupPacket->textureFilter.value = 0;
    pSetupPacket->textureFilter.address = GS_REG_TEX1_1;
    pSetupPacket->scissor.value = static_cast<uint64>(pSetup->GetDrawBufferX() << 16) | (static_cast<uint64>(pSetup->GetDrawBufferY()) << 48);
    pSetupPacket->scissor.address = GS_REG_SCISSOR_1;
    pSetupPacket->perPixelAlphaBlend.value = 0;
    pSetupPacket->perPixelAlphaBlend.address = GS_REG_PABE;
    pSetupPacket->textureAlpha.value = GS_TEXA_VALUE;
    pSetupPacket->textureAlpha.address = GS_REG_TEXA;
    pSetupPacket->framebufferAlpha.value = 0;
    pSetupPacket->framebufferAlpha.address = GS_REG_FBA_1;
    pSetupPacket->depthTest.value = GS_TEST_ZTE_ALWAYS;
    pSetupPacket->depthTest.address = GS_REG_TEST_1;
    pSetupPacket->textureClamp.value = 0;
    pSetupPacket->textureClamp.address = GS_REG_CLAMP_1;
    pSetupPacket->alphaBlend.value = GS_ALPHA_VALUE;
    pSetupPacket->alphaBlend.address = GS_REG_ALPHA_1;
    pSetupPacket->zBuffer.value = pSetup->GetGifRegZBufferDisable();
    pSetupPacket->zBuffer.address = GS_REG_ZBUF_1;
    pSetupPacket->fogColor.value = 0;
    pSetupPacket->fogColor.address = GS_REG_FOGCOL;
    pSetupPacket->colorClamp.value = 1;
    pSetupPacket->colorClamp.address = GS_REG_COLCLAMP;
    pSetupPacket->framebuffer.value = static_cast<uint64>(pSetup->GetDisplayBufferPage() | ((pSetup->GetDisplayBufferX() >> 6) << 16) | (pSetup->CalcDepthMode(pSetup->GetDisplayBufferDepth()) << 24)) | GS_FRAME_ALPHA_MASK;
    pSetupPacket->framebuffer.address = GS_REG_FRAME_1;
    pSetupPacket->xyOffset.value = static_cast<uint64>(GS_OFFSET_CENTER - (pSetup->GetDisplayBufferX() >> 1) * GS_SUBPIXELS) | ((GS_OFFSET_CENTER - static_cast<uint64>((pSetup->GetDisplayBufferY() >> 1) * GS_SUBPIXELS)) << 32);
    pSetupPacket->xyOffset.address = GS_REG_XYOFFSET_1;
    pSetupPacket->texture.value = static_cast<uint64>((pSetup->GetDrawBufferStart() >> 6) | ((pSetup->GetDrawBufferX() >> 6) << 14) | (pSetup->CalcDepthMode(pSetup->GetDrawBufferDepth()) << 20) | GS_TEX0_TW_512) | GS_TEX0_TH_512_DECAL;
    pSetupPacket->texture.address = GS_REG_TEX0_1;
    pVU += sizeof(SLoaderPreKickPacket) / sizeof(*pVU);

    uint32 lSizeX = pSetup->GetDisplayBufferX();
    uint32 lSizeY = pSetup->GetDisplayBufferY();
    int Vertex[8];
    Vertex[0] = GS_OFFSET_CENTER - (lSizeX >> 1) * GS_SUBPIXELS;
    Vertex[1] = GS_OFFSET_CENTER - (lSizeY >> 1) * GS_SUBPIXELS;
    Vertex[2] = 1;
    Vertex[3] = 0;
    Vertex[4] = lSizeX * GS_SUBPIXELS + Vertex[0];
    Vertex[5] = lSizeY * GS_SUBPIXELS + Vertex[1];
    Vertex[6] = 1;
    Vertex[7] = 0;
    float ST0[4] = { 0.0f, 0.0f, 1.0f, 0.0f };
    float ST1[4] = { 1.0f, pSetup->GetDrawBufferY() / GS_TEXTURE_HEIGHT, 1.0f, 0.0f };

    reinterpret_cast<uint64 *>(pVU)[0] = GIF_TAG_SPRITE_ST_XYZ2;
    reinterpret_cast<uint64 *>(pVU)[1] = GIF_REGS_ST_XYZ2;
    pVU++;
    *pVU++ = *reinterpret_cast<uint128 *>(ST0);
    *pVU++ = *reinterpret_cast<uint128 *>(&Vertex[0]);
    *pVU++ = *reinterpret_cast<uint128 *>(ST1);
    *pVU++ = *reinterpret_cast<uint128 *>(&Vertex[4]);

    reinterpret_cast<uint64 *>(pVU)[0] = GIF_TAG_NREG_ONE | GIF_TAG_NLOOP_TWO;
    reinterpret_cast<uint64 *>(pVU)[1] = GIF_REG_AD;
    reinterpret_cast<uint64 *>(pVU)[2] = static_cast<uint64>(pSetup->GetDrawBufferPage() | ((pSetup->GetDrawBufferX() >> 6) << 16) | (pSetup->CalcDepthMode(pSetup->GetDrawBufferDepth()) << 24)) | GS_FRAME_ALPHA_MASK;
    reinterpret_cast<uint64 *>(pVU)[3] = GS_REG_FRAME_1;
    uint64 lOffsetX = GS_OFFSET_CENTER - (pSetup->GetDrawBufferX() >> 1) * GS_SUBPIXELS;
    reinterpret_cast<uint64 *>(pVU)[4] = lOffsetX | ((GS_OFFSET_CENTER - static_cast<uint64>((pSetup->GetDrawBufferY() >> 1) * GS_SUBPIXELS)) << 32);
    reinterpret_cast<uint64 *>(pVU)[5] = GS_REG_XYOFFSET_1;
    pVU += 0x30 / sizeof(uint128);

    lSizeX = pSetup->GetDrawBufferX();
    lSizeY = pSetup->GetDrawBufferY();
    int Color[4] = { 0, 0, 0, 0 };
    Vertex[0] = lOffsetX;
    Vertex[1] = GS_OFFSET_CENTER - (lSizeY >> 1) * GS_SUBPIXELS;
    Vertex[4] = lSizeX * GS_SUBPIXELS + Vertex[0];
    Vertex[5] = lSizeY * GS_SUBPIXELS + Vertex[1];

    reinterpret_cast<uint64 *>(pVU)[0] = GIF_TAG_SPRITE_RGBAQ_XYZ2;
    reinterpret_cast<uint64 *>(pVU)[1] = GIF_REGS_RGBAQ_XYZ2;
    pVU++;
    *pVU++ = *reinterpret_cast<uint128 *>(Color);
    *pVU++ = *reinterpret_cast<uint128 *>(&Vertex[0]);
    *pVU++ = *reinterpret_cast<uint128 *>(Color);
    *pVU++ = *reinterpret_cast<uint128 *>(&Vertex[4]);

    char VifChainData[160];
    ZVifChain1 VifChain(VifChainData, sizeof(VifChainData) / 16);
    uint128 *pData = rgVuData;
    if (pVU - pData >= 0x100) {
        do {
            VifChain.AddRefPacket(pData, VU_UNPACK_MAX_QUADS,
                (static_cast<uint64>(VIFCODE_UNPACK_V4_32 | (VU_UNPACK_MAX_QUADS << VIFCODE_UNPACK_NUM_SHIFT) | (pData - rgVuData)) << 32) | VIFCODE_STCYCL | (1 << VIFCODE_STCYCL_WL_SHIFT) | 1);
            pData += VU_UNPACK_MAX_QUADS;
        } while (pVU - pData >= 0x100);
    }
    if (pData != pVU)
        VifChain.AddRefPacket(pData, pVU - pData,
            (static_cast<uint64>(VIFCODE_UNPACK_V4_32 | (static_cast<uint32>(pVU - pData) << VIFCODE_UNPACK_NUM_SHIFT) | (pData - rgVuData)) << 32) | VIFCODE_STCYCL | (1 << VIFCODE_STCYCL_WL_SHIFT) | 1);

    VifChain.AddMicroProgram(VU_LoaderSeq_Begin, VU_LoaderSeq_End, 0);
    VifChain.AddRefPacket(0, 0, static_cast<uint64>(VIFCODE_FLUSH) << 32);
    VifChain.BeginEndPacket(0);
    VifChain.EndPacket();
    VifChain.Execute();
    VifChain.Wait();

    delete rgVuData;

    delete rgTex0Set;

    v4reset(g_fParams);
    return true;
}

// 0x00287eb0: UploadTexture (1352 bytes)
static void UploadTexture(ZTexturePS2 *pTexture, unsigned long &tex0Set, uint32 &lFreeVramBegin) {
    uint8 paletteData[1024];
    memcpy(paletteData, reinterpret_cast<const void *>(pTexture->m_lOffsetPaletteData), pTexture->m_lNrColors * 4);
    uint8 *pPaletteEnd = paletteData + pTexture->m_lNrColors * 4;
    uint8 *pTex = paletteData;
    while (pTex != pPaletteEnd) {
        pTex[3] = static_cast<uint8>(pTex[3] * PALETTE_ALPHA_TO_GS);
        pTex += 4;
    }
    bool bHasAlpha = false;
    pTex = reinterpret_cast<uint8 *>(pTexture->m_lOffsetTextureData);
    uint8 *pTexEnd = pTex + pTexture->GetDataSize();
    while (pTex != pTexEnd && !bHasAlpha) {
        bHasAlpha = bHasAlpha || paletteData[*pTex * 4 + 3] != 0;
        pTex++;
    }
    if (!bHasAlpha)
        return;
    uint32 lPaletteBegin = lFreeVramBegin;
    lFreeVramBegin += PALETTE_BLOCKS;
    uint64 lNrColors = pTexture->m_lNrColors;
    const int32 top_dimX = pTexture->GetSizeX();
    const int32 top_dimY = pTexture->GetSizeY();
    const int32 lTexelsPerQuadShift = lNrColors <= SMALL_PALETTE_COLORS ? 5 : 4;
    const uint32 uQsize = (top_dimX * top_dimY) >> lTexelsPerQuadShift;
    MakeLocations(top_dimX, top_dimY, 2);
    const STexLevLoc &sTexLoc = sTexLevLoc[0];
    char VifChainData[272];
    ZVifChain1 VifChain(VifChainData, sizeof(VifChainData) / 16);
    VifChain.BeginCntPacket((static_cast<uint64>(VIFCODE_DIRECT | 6) << 32) | VIFCODE_FLUSH);
    VifChain.Add64(GIF_TAG_NREG_ONE | 4);
    VifChain.Add64(GIF_REG_AD);
    VifChain.Add64((static_cast<uint64>(lPaletteBegin) << GS_BITBLTBUF_DBP_SHIFT) | (static_cast<uint64>(1) << GS_BITBLTBUF_DBW_SHIFT));
    VifChain.Add64(GS_REG_BITBLTBUF);
    VifChain.Add64(0);
    VifChain.Add64(GS_REG_TRXPOS);
    VifChain.Add64((static_cast<uint64>(PALETTE_SIZE) << GS_TRXREG_RRH_SHIFT) | PALETTE_SIZE);
    VifChain.Add64(GS_REG_TRXREG);
    VifChain.Add64(0);
    VifChain.Add64(GS_REG_TRXDIR);
    VifChain.Add64(GIF_TAG_IMAGE | GIF_TAG_EOP | PALETTE_QUADS);
    VifChain.Add64(0);
    VifChain.EndPacket();
    VifChain.AddRefPacket(paletteData, PALETTE_QUADS, static_cast<uint64>(VIFCODE_DIRECT | PALETTE_QUADS) << 32);
    VifChain.BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 5) << 32);
    VifChain.Add64(GIF_TAG_NREG_ONE | 3);
    VifChain.Add64(GIF_REG_AD);
    VifChain.Add64((static_cast<uint64>(sTexLoc.up_mode) << GS_BITBLTBUF_DPSM_SHIFT) | (static_cast<uint64>(sTexLoc.buffer_width) << GS_BITBLTBUF_DBW_SHIFT) | ZDMAChain::RegisterField(static_cast<int32>(lPaletteBegin + PALETTE_BLOCKS) + sTexLoc.block, GS_BITBLTBUF_DBP_SHIFT));
    VifChain.Add64(GS_REG_BITBLTBUF);
    VifChain.Add64((static_cast<uint64>(sTexLoc.up_dimY) << GS_TRXREG_RRH_SHIFT) | sTexLoc.up_dimX);
    VifChain.Add64(GS_REG_TRXREG);
    VifChain.Add64(0);
    VifChain.Add64(GS_REG_TRXDIR);
    VifChain.Add64(GIF_TAG_IMAGE | GIF_TAG_EOP | uQsize);
    VifChain.Add64(0);
    VifChain.EndPacket();
    VifChain.AddRefPacket(reinterpret_cast<const void *>(pTexture->m_lOffsetTextureData), uQsize,
        static_cast<uint64>(VIFCODE_DIRECT | uQsize) << 32);
    VifChain.BeginEndPacket(0);
    VifChain.Add32(0);
    VifChain.Add32(0);
    VifChain.Add32(VIFCODE_FLUSH);
    VifChain.EndPacket();
    VifChain.Execute();
    VifChain.Wait();
    const uint32 tbw = MakeBufWidth(top_dimX, true);
    const uint32 tw = HighestBit(top_dimX);
    const uint32 th = HighestBit(top_dimY);
    const int32 mode = lNrColors <= SMALL_PALETTE_COLORS ? GS_PSMT4 : GS_PSMT8;
    tex0Set = (static_cast<uint64>(1) << GS_TEX0_CLD_SHIFT) | (static_cast<uint64>(lPaletteBegin) << GS_TEX0_CBP_SHIFT) | (static_cast<uint64>(1) << GS_TEX0_TCC_SHIFT) | (static_cast<uint64>((1 << th) < top_dimY ? th + 1 : th) << GS_TEX0_TH_SHIFT) | (static_cast<uint64>((1 << tw) < top_dimX ? tw + 1 : tw) << GS_TEX0_TW_SHIFT) | (static_cast<uint64>(mode) << GS_TEX0_PSM_SHIFT) | (static_cast<uint64>(tbw) << GS_TEX0_TBW_SHIFT) | static_cast<uint64>(lPaletteBegin + PALETTE_BLOCKS);
    lFreeVramBegin += (tbw << th) >> 2;
}

// 0x002883f8: LoadHandlerInit (136 bytes)
void LoadHandlerInit(void *pxData) {
    ZSaveFloatRegisters(pxData);
}

// 0x00288480: LoadHandlerExit (136 bytes)
void LoadHandlerExit(void *pxData) {
    ZRestoreFloatRegisters(pxData);
}

// 0x00288508: MyVSyncHandler (532 bytes)
static int MyVSyncHandler(int a) {
    uint32 aFloats[32];
    LoadHandlerInit(aFloats);
    if (g_bCDError) {
        LoadHandlerExit(aFloats);
        ZSyncMemory();
        ZEnableInterrupts();
        return 0;
    }
    if (*reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR) & DMA_CHCR_BUSY) {
        g_fParams[0] += 1.0f / g_pSysInterface->m_fFramesPerSecond;
        LoadHandlerExit(aFloats);
        ZSyncMemory();
        ZEnableInterrupts();
        return 0;
    }
    g_interrupt = true;
    ZVifChain1 VifChain(g_VifChainData, sizeof(g_VifChainData) / 16);
    g_fParams[0] += 1.0f / g_pSysInterface->m_fFramesPerSecond;
    if (g_fParams[0] > g_fFullProgressTime && g_fParams[1] < 1.0f)
        g_fParams[0] = g_fFullProgressTime;
    VifChain.Add32(DMATAG_REF | 1);
    VifChain.Add32(reinterpret_cast<uint32>(g_fParams));
    VifChain.Add64((static_cast<uint64>(VIFCODE_UNPACK_V4_32 | (1 << VIFCODE_UNPACK_NUM_SHIFT)) << 32) | VIFCODE_STCYCL | (1 << VIFCODE_STCYCL_WL_SHIFT) | 1);
    VifChain.Add32(DMATAG_REF);
    VifChain.Add32(0);
    VifChain.Add64((static_cast<uint64>(VIFCODE_MSCAL) << 32) | VIFCODE_FLUSHA);
    VifChain.BeginPacket();
    VifChain.Add32(DMATAG_END);
    VifChain.Add32(0);
    VifChain.Add64(0);
    VifChain.EndPacket();
    VifChain.Execute();
    g_bIsFinished = g_fParams[0] > g_fLastKeyFrameTime;
    g_interrupt = false;
    LoadHandlerExit(aFloats);
    ZSyncMemory();
    ZEnableInterrupts();
    return 0;
}

// 0x0028871c: Calc_Total_Name (220 bytes)
static MYSTR Calc_Total_Name(const char *pzFile) {
    char zPath[256];
    strcpy(zPath, g_pEngineData->GetSceneName());
    int idx = strlen(zPath) - 1;
    while (zPath[idx] != '\\')
        idx--;
    strcpy(&zPath[idx + 1], pzFile);
    MYSTR s = g_pSysFile->ConvertFilename(zPath);
    return s;
}

// 0x002887f8: __static_initialization_and_destruction_0 (40 bytes)

// 0x00288820: __tcf_2 (28 bytes)

// 0x0028883c: global constructors keyed to Loader_Sequence_Player_Create_Func (28 bytes)

