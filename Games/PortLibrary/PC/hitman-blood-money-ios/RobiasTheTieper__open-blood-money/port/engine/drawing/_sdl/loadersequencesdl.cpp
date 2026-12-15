// SDL loading screen.
//
// Each mission scene carries a LOADER_S.ZIP next to it: a small scene whose
// ZLoader_Sequence_Setup geom holds a key-framed script (the level name card,
// the target portrait, a bar that follows the load progress) and whose sprite
// arrays and textures are the pictures. On the PS2,
// loader_sequence_player_ps2.cpp uploads the pictures to the GS and a vblank
// handler runs the VU1 program VU_LoaderSeq every frame while the game loads.
// The port reads the same data, follows the same rules (see Draw) and draws a
// frame whenever the loader reports progress. Finish keeps drawing until the
// sequence has played out, as the PS2 Finish waits for its handler.
//
// With pc_loading_screens and a PC install, a disc run shows the PC scene's
// loader instead (Loader_Sequence.ZIP beside the PC scene): about four times
// the texels, converted by the PC data converters as in a PC-data run
// (docs/development/port/pc-assets.md, "Loading screens").
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinterfacesdl.h"
#include "engine/drawing/_sdl/loadersequencesdl.h"
#include "engine/drawing/loader_sequence_player_base.h"
#include "engine/drawing/_ps2/loader_sequence_player_ps2.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/texturedecodesdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/loader_sequence_script.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sysfile.h"
#include "engine/zstdlib/iozip.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zstring.h"
#include "engine/drawing/old/zolddrawarray.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcprims.h"
#include "engine/system/_sdl/pcdata/pctexture.h"
#include "engine/audio/soundengine/_sdl/roomeffectsdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

typedef ZLoader_Sequence_Script_Reader::ZLoader_Sequence_Info ZLoader_Sequence_Info;

static const uint32 LOADER_BAR_COLOR = 0xff7f0000;

enum {
    // TypeID of ZLoader_Sequence_Setup in the compiled loader scene.
    LOADER_SEQUENCE_SETUP_TYPE = 0x20011b,
    LOADER_PRIM_TYPE_SPRITES = 2,
    LOADER_MAX_TEXTURE_IDS = 0x800,
    LOADER_FRAME_NS = 1000000000 / 60,
    // The PC loader scenes place their pictures on a 1024 x 768 screen (the
    // PS2's on the 512 x 448 display; every PC position and size along X is
    // twice the PS2's), so a PC loader is scaled to the PS2 screen.
    LOADER_PC_SCREEN_WIDTH = 1024,
    LOADER_PC_SCREEN_HEIGHT = 768
};

// The VU program's colour scale: 1.0 becomes the GS's 0x80.
static const float LOADER_GS_COLOR_SCALE = 128.5f;
// A load stall advances the clock by at most this much per frame, so a long
// read does not skip a fade the PS2 handler would have shown.
static const float LOADER_MAX_FRAME_TIME = 0.1f;

struct SLoaderKey {
    float fTime;
    bool bTimePosition;
    bool bProgressPosition;
    float fPosX;
    float fPosY;
    float fMultiply;
    float fOpacity;
};

struct SLoaderTile {
    SDL_GPUTexture *pTexture;
    float fX;
    float fY;
    float fWidth;
    float fHeight;
};

struct SLoaderPicture {
    uint32 lFirstTile;
    uint32 lNrTiles;
};

// Where the loader scene's members come from: the scene's own archive, or,
// for pc_loading_screens, the PC install's Loader_Sequence.ZIP read from the
// host.
struct SLoaderArchive {
    FsZip_t *pZip;
    const char *pszPcZip;
};

class ZLoader_Sequence_SDL : public ZLoader_Sequence_Player_Base {
public:
    ZLoader_Sequence_SDL();
    virtual void Start();
    virtual void Finish();
    virtual void Progress(float fProgress);
    virtual void Disable_Render() {}
    virtual void Enable_Render() {}

private:
    bool Install(SLoaderArchive &Archive, const char *pPicture_Names_And_Prims, const char *pPrimBuffer,
        const ZLoader_Sequence_Info *pInfo);
    SDL_GPUTexture *TextureForId(uint32 lTextureId, char *pTextureBuffer);
    void Advance();
    void Draw();
    void Release();

    bool m_bSuccess;
    // Screen pixels per loader unit: 1 for the PS2 loader, 0.5 and 0.583 for
    // the PC's.
    float m_fScaleX;
    float m_fScaleY;
    float m_fTime;
    float m_fProgress;
    float m_fFullProgressTime;
    float m_fLastKeyFrameTime;
    uint64 m_lLastTicks;
    uint32 m_lNrPictures;
    uint32 m_lNrKeys;
    SLoaderKey *m_pKeys;
    SLoaderPicture *m_pPictures;
    SLoaderTile *m_pTiles;
    uint32 m_lNrTiles;
    SDL_GPUTexture **m_ppTextures;
    SDL_GPUCommandBuffer *m_pUploadCommands;
    SDL_GPUCopyPass *m_pUploadPass;
};

ZLoader_Sequence_SDL::ZLoader_Sequence_SDL()
{
    m_bSuccess = false;
    m_fTime = 0.0f;
    m_fProgress = 0.0f;
    m_fFullProgressTime = 0.0f;
    m_fLastKeyFrameTime = 0.0f;
    m_lLastTicks = 0;
    m_lNrPictures = 0;
    m_lNrKeys = 0;
    m_fScaleX = 1.0f;
    m_fScaleY = 1.0f;
    m_pKeys = 0;
    m_pPictures = 0;
    m_pTiles = 0;
    m_lNrTiles = 0;
    m_ppTextures = 0;
    m_pUploadCommands = 0;
    m_pUploadPass = 0;
}

// The loader archive sits in the scene's directory.
static MYSTR LoaderFileName(const char *pszFile)
{
    char szPath[256];
    SDL_strlcpy(szPath, g_pEngineData->GetSceneName(), sizeof(szPath));
    char *pSlash = strrchr(szPath, '\\');
    char *pForward = strrchr(szPath, '/');
    if (!pSlash || (pForward && pForward > pSlash))
        pSlash = pForward;
    if (pSlash)
        pSlash[1] = 0;
    else
        szPath[0] = 0;
    SDL_strlcat(szPath, pszFile, sizeof(szPath));
    return g_pSysFile->ConvertFilename(szPath);
}

// A member of the PC loader archive read from the host, its prims and
// textures converted to the PS2 layout as PcDataMember converts them in a
// PC-data run. pszName is the pattern Start uses ("*Loader_Sequence.PRM").
static char *LoadPcLoaderMember(const char *pszZip, const char *pszName, int32 *pSize)
{
    *pSize = 0;
    const char *pszSuffix = pszName[0] == '*' ? pszName + 1 : pszName;
    const char *pszDot = SDL_strrchr(pszSuffix, '.');
    if (!pszDot)
        return 0;
    uint32 lRawSize = 0;
    uint8 *pRaw = PcSceneZipMember(pszZip, pszSuffix, &lRawSize);
    if (!pRaw)
        return 0;
    uint8 *pConverted = 0;
    size_t lConvertedSize = 0;
    bool bConverted = true;
    if (SDL_strcasecmp(pszDot, ".PRM") == 0) {
        char szSibling[64];
        uint32 lMatSize = 0, lOctSize = 0, lPrpSize = 0;
        SDL_snprintf(szSibling, sizeof(szSibling), "%.*s.MAT", static_cast<int>(pszDot - pszSuffix), pszSuffix);
        uint8 *pMat = PcSceneZipMember(pszZip, szSibling, &lMatSize);
        SDL_snprintf(szSibling, sizeof(szSibling), "%.*s.OCT", static_cast<int>(pszDot - pszSuffix), pszSuffix);
        uint8 *pOct = PcSceneZipMember(pszZip, szSibling, &lOctSize);
        SDL_snprintf(szSibling, sizeof(szSibling), "%.*s.PRP", static_cast<int>(pszDot - pszSuffix), pszSuffix);
        uint8 *pPrp = PcSceneZipMember(pszZip, szSibling, &lPrpSize);
        SPcPrimsReport Report;
        SDL_zero(Report);
        bConverted = pMat && pOct &&
            PcConvertPrims(pRaw, lRawSize, pMat, lMatSize, pOct, lOctSize, pPrp, lPrpSize, &pConverted, &lConvertedSize, &Report);
        if (!bConverted)
            SDL_Log("loader: PC prims of %s rejected: %s", pszZip, pMat && pOct ? Report.szError : "no .MAT or .OCT");
        SDL_free(pMat);
        SDL_free(pOct);
        SDL_free(pPrp);
    } else if (SDL_strcasecmp(pszDot, ".TEX") == 0) {
        SPcTexturesReport Report;
        SDL_zero(Report);
        bConverted = PcConvertTextures(pRaw, lRawSize, &pConverted, &lConvertedSize, &Report);
        if (!bConverted)
            SDL_Log("loader: PC textures of %s rejected: %s", pszZip, Report.szError);
    }
    char *pBuffer = 0;
    if (bConverted) {
        const uint8 *pData = pConverted ? pConverted : pRaw;
        const size_t lSize = pConverted ? lConvertedSize : lRawSize;
        pBuffer = new char[(lSize + 0xf) & ~static_cast<size_t>(0xf)];
        memcpy(pBuffer, pData, lSize);
        *pSize = static_cast<int32>(lSize);
    }
    // The converters allocate with malloc.
    free(pConverted);
    SDL_free(pRaw);
    return pBuffer;
}

static char *LoadZipMember(SLoaderArchive &Archive, const char *pszName, int32 *pSize)
{
    if (Archive.pszPcZip)
        return LoadPcLoaderMember(Archive.pszPcZip, pszName, pSize);
    FsZip_t &zip = *Archive.pZip;
    // A PC installation's prims and textures are converted to the PS2 layout.
    size_t lPcSize = 0;
    const uint8 *pPcData = PcDataMember(&zip, pszName, &lPcSize);
    if (pPcData) {
        *pSize = static_cast<int32>(lPcSize);
        char *pBuffer = new char[(lPcSize + 0xf) & ~static_cast<size_t>(0xf)];
        memcpy(pBuffer, pPcData, lPcSize);
        PcDataReleaseMember(&zip, pszName);
        return pBuffer;
    }
    const int32 lSize = zip.GetSize(pszName);
    *pSize = lSize;
    if (lSize <= 0)
        return 0;
    char *pBuffer = new char[(lSize + 0xf) & ~0xf];
    zip.Load(pszName, pBuffer, 0, 0);
    return pBuffer;
}

// The PC install's loader archive for the scene being loaded:
// <install>/Scenes/<folder>/Loader_Sequence.ZIP, the folder taken from the
// PS2 scene's name ("Scenes\M00\M00_Main.gms" gives M00), ignoring case.
static bool PcLoaderZip(char *pszZip, size_t lZipSize)
{
    if (!SettingsPcInstall()[0])
        return false;
    char szScene[256];
    SDL_strlcpy(szScene, g_pEngineData->GetSceneName(), sizeof(szScene));
    for (char *p = szScene; *p; p++) {
        if (*p == '\\')
            *p = '/';
    }
    const char *pszScenes = SDL_strcasestr(szScene, "scenes/");
    char *pszSlash = SDL_strrchr(szScene, '/');
    if (!pszScenes || !pszSlash || pszSlash < pszScenes)
        return false;
    // PcSceneZipPath takes a scene file and looks for the zip of its stem.
    SDL_strlcpy(pszSlash + 1, "Loader_Sequence.whd", sizeof(szScene) - static_cast<size_t>(pszSlash + 1 - szScene));
    return PcSceneZipPath(pszScenes, pszZip, lZipSize);
}

// The compiled geoms of the loader scene; the ZLoader_Sequence_Setup entry's
// prim offset points at the script text in the prim buffer.
static const char *FindScript(char *pGeomsData, const char *pPrimBuffer)
{
    const uint32 lTreeOffset = *reinterpret_cast<const uint32 *>(pGeomsData);
    const char *pTree = pGeomsData + lTreeOffset;
    const uint32 lNrGeoms = *reinterpret_cast<const uint32 *>(pTree);
    const SPackedGeomsTree *pGeoms = reinterpret_cast<const SPackedGeomsTree *>(pTree + 4);
    for (uint32 i = 0; i != lNrGeoms; i++) {
        const uint32 lOffset = (pGeoms[i].lCompiledGeomOffset & 0x00ffffff) * 4;
        const SCompiledGeom *pGeom = reinterpret_cast<const SCompiledGeom *>(pGeomsData + lOffset);
        if (pGeom->lGeomType == LOADER_SEQUENCE_SETUP_TYPE)
            return pPrimBuffer + pGeom->lPrim;
    }
    return 0;
}

void ZLoader_Sequence_SDL::Start()
{
    m_bSuccess = false;
    if (!stristr(g_pSysInterface->m_sDefaultScene, "main") && !stristr(g_pSysInterface->m_sDefaultScene, "hideout"))
        return;
    ZRenderSDL *pRender = static_cast<ZRenderSDL *>(g_pSysInterface->WindowFirst);
    if (!pRender || !pRender->m_bGpu)
        return;
    // The PS2 disc shortens the archive's name to 8.3; a PC installation does not.
    MYSTR sZipName = LoaderFileName(PcDataActive() ? "Loader_Sequence.ZIP" : "LOADER_S.ZIP");
    char szPcZip[SETTINGS_PATH_MAX + 256];
    const bool bPcLoader = !PcDataActive() && Settings().bPcLoadingScreens && PcLoaderZip(szPcZip, sizeof(szPcZip));
    if (!bPcLoader && !g_pSysFile->Exists(sZipName, false))
        return;
    FsZip_t zip;
    SPcDataArchiveScope PcArchive(&zip);
    if (!bPcLoader)
        zip.initFS(sZipName, IOFS_READONLY);
    SLoaderArchive Archive = { &zip, bPcLoader ? szPcZip : 0 };
    const bool bPcScreen = bPcLoader || PcDataActive();
    m_fScaleX = bPcScreen ? static_cast<float>(GPU_TARGET_WIDTH) / LOADER_PC_SCREEN_WIDTH : 1.0f;
    m_fScaleY = bPcScreen ? static_cast<float>(GPU_TARGET_HEIGHT) / LOADER_PC_SCREEN_HEIGHT : 1.0f;
    const char *pszArchiveName = bPcLoader ? szPcZip : sZipName.AsChar();

    int32 lPackedSize = 0;
    char *pPackedGeoms = LoadZipMember(Archive, "*Loader_Sequence.GMS", &lPackedSize);
    int32 lPrimSize = 0;
    char *pPrimBuffer = LoadZipMember(Archive, "*Loader_Sequence.PRM", &lPrimSize);
    char *pGeomsData = 0;
    if (pPackedGeoms) {
        ZPackedDataChunk Chunk;
        Chunk.setCustomBuffer(pPackedGeoms);
        const uint32 lGeomsSize = (Chunk.unpackedLength() + 0xf) & ~0xf;
        pGeomsData = new char[lGeomsSize];
        Chunk.unzip(pGeomsData, lGeomsSize);
        delete[] pPackedGeoms;
    }
    const char *pScript = pGeomsData && pPrimBuffer ? FindScript(pGeomsData, pPrimBuffer) : 0;
    if (pScript) {
        const uint32 lScriptSize = strlen(pScript) + 1;
        ZLoader_Sequence_Info Info;
        ZLoader_Sequence_Script_Reader Reader;
        Reader.Load_Script(&Info, pScript, lScriptSize);
        if (Info.m_iPicture_Name_Count && Info.m_iNr_Key_Frames) {
            const char *pPicture_Names_And_Prims = pScript + ((strlen(pScript) + 4) & ~3);
            if (Install(Archive, pPicture_Names_And_Prims, pPrimBuffer, &Info)) {
                m_fFullProgressTime = Reader.Full_Progress_Time();
                m_fLastKeyFrameTime = Reader.Last_KeyFrame_Time();
                m_fTime = 0.0f;
                m_fProgress = 0.0f;
                m_lLastTicks = SDL_GetTicksNS();
                m_bSuccess = true;
                SDL_Log("loader: %s, %u pictures, %u tiles, %.1f s", pszArchiveName, m_lNrPictures, m_lNrTiles,
                    m_fLastKeyFrameTime);
            }
        }
    }
    delete[] pGeomsData;
    delete[] pPrimBuffer;
    if (m_bSuccess)
        Draw();
    else
        Release();
}

// Decodes and uploads one picture texture. As in UploadTexture, a texture
// whose texels are all transparent is not uploaded and its tile is skipped.
static SDL_GPUTexture *UploadLoaderTexture(SDL_GPUDevice *pDevice, SDL_GPUCopyPass *pCopy, const STextureRecordPS2 *pRecord,
    const char *pBuffer)
{
    const uint32 lSize = TextureDecodedSize(pRecord);
    if (!lSize)
        return 0;
    uint8 *pPixels = static_cast<uint8 *>(SDL_malloc(lSize));
    if (!pPixels)
        return 0;
    STextureDecoded Decoded;
    SDL_GPUTexture *pTexture = 0;
    if (DecodeTexture(pRecord, pBuffer, &Decoded, pPixels)) {
        const uint32 lLevelSize = Decoded.aMips[0].lWidth * Decoded.aMips[0].lHeight * 4;
        const uint8 *pLevel = pPixels + Decoded.aMips[0].lOffset;
        bool bHasAlpha = false;
        for (uint32 i = 3; i < lLevelSize && !bHasAlpha; i += 4)
            bHasAlpha = pLevel[i] != 0;
        SDL_GPUTransferBuffer *pTransfer = bHasAlpha ? GpuCreateUploadBuffer(pDevice, pLevel, lLevelSize) : 0;
        pTexture = pTransfer ? GpuCreateTexture2D(pDevice, Decoded.aMips[0].lWidth, Decoded.aMips[0].lHeight, 1) : 0;
        if (pTexture)
            GpuUploadTextureLevel(pCopy, pTransfer, 0, pTexture, 0, 0, Decoded.aMips[0].lWidth, Decoded.aMips[0].lHeight);
        if (pTransfer)
            SDL_ReleaseGPUTransferBuffer(pDevice, pTransfer);
    }
    SDL_free(pPixels);
    return pTexture;
}

SDL_GPUTexture *ZLoader_Sequence_SDL::TextureForId(uint32 lTextureId, char *pTextureBuffer)
{
    if (!lTextureId || lTextureId >= LOADER_MAX_TEXTURE_IDS)
        return 0;
    if (m_ppTextures[lTextureId])
        return m_ppTextures[lTextureId];
    const STextureBufferHeaderPS2 *pHeader = reinterpret_cast<const STextureBufferHeaderPS2 *>(pTextureBuffer);
    const uint32 *pTextureOffsets = reinterpret_cast<const uint32 *>(pTextureBuffer + pHeader->lTextureOffsets);
    const uint32 lNrTextures = *pTextureOffsets++;
    for (uint32 i = 0; i != lNrTextures; i++) {
        if (!pTextureOffsets[i])
            continue;
        const STextureRecordPS2 *pRecord = reinterpret_cast<const STextureRecordPS2 *>(pTextureBuffer + pTextureOffsets[i]);
        if (pRecord->lTextureId == lTextureId) {
            m_ppTextures[lTextureId] = UploadLoaderTexture(RenderDeviceSDL(), m_pUploadPass, pRecord, pTextureBuffer);
            break;
        }
    }
    return m_ppTextures[lTextureId];
}

// Builds the pictures the way InstallTextureBuffer builds the VU program's
// input: per picture its key frames, then one textured tile per sprite of its
// sprite array.
bool ZLoader_Sequence_SDL::Install(SLoaderArchive &Archive, const char *pPicture_Names_And_Prims, const char *pPrimBuffer,
    const ZLoader_Sequence_Info *pInfo)
{
    int32 lTexSize = 0;
    char *pTextureBuffer = LoadZipMember(Archive, "*Loader_Sequence.TEX", &lTexSize);
    if (!pTextureBuffer)
        return false;
    TextureBufferResolve(pTextureBuffer);

    SDL_GPUDevice *pDevice = RenderDeviceSDL();
    m_pUploadCommands = pDevice ? SDL_AcquireGPUCommandBuffer(pDevice) : 0;
    m_pUploadPass = m_pUploadCommands ? SDL_BeginGPUCopyPass(m_pUploadCommands) : 0;
    if (!m_pUploadPass) {
        if (m_pUploadCommands)
            SDL_CancelGPUCommandBuffer(m_pUploadCommands);
        m_pUploadCommands = 0;
        delete[] pTextureBuffer;
        return false;
    }

    m_lNrPictures = pInfo->m_iPicture_Name_Count;
    m_lNrKeys = pInfo->m_iNr_Key_Frames;
    m_pKeys = new SLoaderKey[m_lNrPictures * m_lNrKeys];
    m_pPictures = new SLoaderPicture[m_lNrPictures];
    m_ppTextures = new SDL_GPUTexture *[LOADER_MAX_TEXTURE_IDS];
    memset(m_ppTextures, 0, LOADER_MAX_TEXTURE_IDS * sizeof(SDL_GPUTexture *));

    // Count the tiles first.
    const uint32 lNrPicturesInBuffer = *reinterpret_cast<const uint32 *>(pPicture_Names_And_Prims);
    const char *pFirstName = pPicture_Names_And_Prims + 4;
    uint32 lMaxTiles = 0;
    {
        const char *pCur = pFirstName;
        for (uint32 i = 0; i != lNrPicturesInBuffer; i++) {
            pCur += (strlen(pCur) + 4) & ~3;
            pCur += 4;
            const uint32 lNrPrims = *reinterpret_cast<const uint32 *>(pCur);
            pCur += 4 + lNrPrims * 4;
            lMaxTiles += lNrPrims;
        }
    }
    m_pTiles = new SLoaderTile[lMaxTiles ? lMaxTiles : 1];
    m_lNrTiles = 0;

    for (uint32 iPic = 0; iPic != m_lNrPictures; iPic++) {
        SLoaderPicture *pPicture = &m_pPictures[iPic];
        pPicture->lFirstTile = m_lNrTiles;
        pPicture->lNrTiles = 0;
        for (uint32 i = 0; i != m_lNrKeys; i++) {
            const SPicture_Info *pSettings = pInfo->m_pPicture_Info_Table + i * m_lNrPictures + iPic;
            SLoaderKey *pKey = &m_pKeys[iPic * m_lNrKeys + i];
            pKey->fTime = pInfo->m_pKey_Frame_Info_Table[i].m_fTime;
            pKey->bTimePosition = pSettings->m_iPosition_Interpolation == SPicture_Info::eTime;
            pKey->bProgressPosition = pSettings->m_iPosition_Interpolation == SPicture_Info::eProgress;
            pKey->fPosX = pSettings->m_fPosX;
            pKey->fPosY = pSettings->m_fPosY;
            pKey->fMultiply = pSettings->m_fMultiply;
            pKey->fOpacity = pSettings->m_fOpacity;
            if (SDL_getenv("OPENBLOOD_LOADER_LOG"))
                SDL_Log("loader: picture %u key %u: time %.2f pos %.1f,%.1f (%s) multiply %.2f opacity %.2f", iPic, i, pKey->fTime,
                    pKey->fPosX, pKey->fPosY, pKey->bTimePosition ? "time" : pKey->bProgressPosition ? "progress"
                                                                                                     : "fixed",
                    pKey->fMultiply, pKey->fOpacity);
        }

        const char *pName = pInfo->m_pPicture_Name_Buffer + pInfo->m_pPicture_Name_Offsets_Buffer[iPic];
        const char *pCur = pFirstName;
        int32 iPrim = -1;
        const uint32 *pPrims = 0;
        for (uint32 i = 0; i != lNrPicturesInBuffer; i++) {
            if (!strcmp(pCur, pName)) {
                pCur += (strlen(pCur) + 4) & ~3;
                iPrim = *reinterpret_cast<const int32 *>(pCur);
                pPrims = reinterpret_cast<const uint32 *>(pCur + 8);
                break;
            }
            pCur += (strlen(pCur) + 4) & ~3;
            pCur += 4;
            const uint32 lNrPrims = *reinterpret_cast<const uint32 *>(pCur);
            pCur += 4 + lNrPrims * 4;
        }
        if (iPrim < 0)
            continue;

        const endian_uint32 *pPrimData = reinterpret_cast<const endian_uint32 *>(pPrimBuffer + iPrim);
        const uint32 lNrSprites = *pPrimData;
        const SSpriteArrayElementUV *pSprites = reinterpret_cast<const SSpriteArrayElementUV *>(pPrimData + 1);
        const uint32 lNrTextures = *reinterpret_cast<const endian_uint32 *>(pSprites + lNrSprites);
        for (uint32 i = 0; i != lNrTextures && m_lNrTiles != lMaxTiles; i++) {
            if (!pPrims[i])
                continue;
            if (pSprites[i].u[0] == pSprites[i].u[1] || pSprites[i].v[0] == pSprites[i].v[1])
                continue;
            const SPrims *pHeader = reinterpret_cast<const SPrims *>(pPrimBuffer + pPrims[i]);
            if (pHeader->lType != LOADER_PRIM_TYPE_SPRITES)
                continue;
            SDL_GPUTexture *pTexture = TextureForId(pHeader->lTextureId, pTextureBuffer);
            if (!pTexture)
                continue;
            // The sprite's centre is stored with Y up; the tile is drawn from
            // its top-left corner in screen pixels.
            SLoaderTile *pTile = &m_pTiles[m_lNrTiles++];
            pTile->pTexture = pTexture;
            pTile->fX = pSprites[i].p[0] - pSprites[i].fScale[0] * 0.5f;
            pTile->fY = -pSprites[i].p[1] - pSprites[i].fScale[1] * 0.5f;
            pTile->fWidth = pSprites[i].fScale[0];
            pTile->fHeight = pSprites[i].fScale[1];
            pPicture->lNrTiles++;
            if (SDL_getenv("OPENBLOOD_LOADER_LOG"))
                SDL_Log("loader: picture %u %s tile %u: %.1f,%.1f %.1fx%.1f texture %u", iPic, pName, i, pTile->fX,
                    pTile->fY, pTile->fWidth, pTile->fHeight, pHeader->lTextureId);
        }
    }

    SDL_EndGPUCopyPass(m_pUploadPass);
    m_pUploadPass = 0;
    SDL_SubmitGPUCommandBuffer(m_pUploadCommands);
    m_pUploadCommands = 0;
    delete[] pTextureBuffer;
    return m_lNrTiles != 0;
}

// The handler's clock: real time, held at the full progress time until the
// load reports completion.
void ZLoader_Sequence_SDL::Advance()
{
    const uint64 lNow = SDL_GetTicksNS();
    float fDelta = static_cast<float>(lNow - m_lLastTicks) / 1000000000.0f;
    m_lLastTicks = lNow;
    if (fDelta > LOADER_MAX_FRAME_TIME)
        fDelta = LOADER_MAX_FRAME_TIME;
    m_fTime += fDelta;
    if (m_fTime > m_fFullProgressTime && m_fProgress < 1.0f)
        m_fTime = m_fFullProgressTime;
}

static uint8 LoaderColorByte(float fValue)
{
    if (!(fValue > 0.0f))
        return 0;
    return fValue >= 255.0f ? 255 : static_cast<uint8>(fValue);
}

// VU_LoaderSeq, one picture at a time in the script's order:
// - the key pair is the last key before the clock and the first at or after
//   it, and opacity, brightness and position are blended between them by
//   time;
// - a key whose position follows the progress instead takes the position
//   between the picture's first and last key by the load progress;
// - each tile is the texture times the brightness, its alpha times the
//   opacity, blended over the frame (GS ALPHA 0x44), on a frame cleared to
//   black.
void ZLoader_Sequence_SDL::Draw()
{
    ZRenderSDL *pRender = static_cast<ZRenderSDL *>(g_pSysInterface->WindowFirst);
    if (!pRender || !pRender->m_bGpu)
        return;
    SDrawListSDL *pList = &pRender->m_DrawList;
    DrawListReset(pList);
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    // Screen pixels: in widescreen the loading pictures stay 4:3 in the middle,
    // clipped to it, as some of their tiles start off-screen at the sides.
    GpuScreenToClip(Vertex.ObjectToClip, 0.0f, 0.0f);
    DrawListSetScissorExact(pList, 0, 0, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT);
    SFragmentUniformsSDL Fragment;
    SDL_zero(Fragment);
    Fragment.Modulate[0] = 1.0f;
    const uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    SDrawStateSDL State;
    DrawStateOpaque(&State);
    State.lDepthTest = DRAW_DEPTH_ALWAYS;
    State.bDepthWrite = 0;
    State.lColorMask = DRAW_COLOR_MASK_RGB;
    State.bBlend = 1;

    for (uint32 iPic = 0; iPic != m_lNrPictures; iPic++) {
        const SLoaderPicture *pPicture = &m_pPictures[iPic];
        if (!pPicture->lNrTiles)
            continue;
        const SLoaderKey *pKeys = &m_pKeys[iPic * m_lNrKeys];
        uint32 lNext = 0;
        while (lNext + 1 < m_lNrKeys && pKeys[lNext].fTime < m_fTime)
            lNext++;
        const uint32 lPrev = lNext && pKeys[lNext].fTime >= m_fTime ? lNext - 1 : lNext;
        const SLoaderKey *pA = &pKeys[lPrev];
        const SLoaderKey *pB = &pKeys[lNext];
        float fBlend = 0.0f;
        if (pA != pB && pB->fTime > pA->fTime)
            fBlend = (m_fTime - pA->fTime) / (pB->fTime - pA->fTime);
        if (fBlend > 1.0f)
            fBlend = 1.0f;
        float fPosX = pA->fPosX + (pB->fPosX - pA->fPosX) * fBlend;
        float fPosY = pA->fPosY + (pB->fPosY - pA->fPosY) * fBlend;
        const float fMultiply = pA->fMultiply + (pB->fMultiply - pA->fMultiply) * fBlend;
        const float fOpacity = pA->fOpacity + (pB->fOpacity - pA->fOpacity) * fBlend;
        const SLoaderKey *pFirst = &pKeys[0];
        const SLoaderKey *pLast = &pKeys[m_lNrKeys - 1];
        const float fProgressX = pFirst->fPosX + (pLast->fPosX - pFirst->fPosX) * m_fProgress;
        const float fProgressY = pFirst->fPosY + (pLast->fPosY - pFirst->fPosY) * m_fProgress;
        fPosX = (pA->bTimePosition ? fPosX : 0.0f) + (pA->bProgressPosition ? fProgressX : 0.0f);
        fPosY = (pA->bTimePosition ? fPosY : 0.0f) + (pA->bProgressPosition ? fProgressY : 0.0f);

        // The GS modulates by colour/128 and the port's shader by
        // colour/128 too, but takes texture alpha as A/255 where the PS2
        // halved the palette alpha first, so the vertex alpha is halved.
        const uint8 lColor = LoaderColorByte(fMultiply * LOADER_GS_COLOR_SCALE);
        const uint8 lAlpha = LoaderColorByte(fOpacity * LOADER_GS_COLOR_SCALE * 0.5f);
        if (!lAlpha)
            continue;
        for (uint32 i = 0; i != pPicture->lNrTiles; i++) {
            const SLoaderTile *pTile = &m_pTiles[pPicture->lFirstTile + i];
            SDrawVertexSDL *pVertices = DrawListAddVertices(pList, &State, pTile->pTexture, DRAW_SAMPLER_POINT_CLAMP, lUniforms, 0, 6);
            if (!pVertices)
                return;
            const float fLeft = (pTile->fX + fPosX) * m_fScaleX;
            const float fTop = (pTile->fY + fPosY) * m_fScaleY;
            const float fRight = fLeft + pTile->fWidth * m_fScaleX;
            const float fBottom = fTop + pTile->fHeight * m_fScaleY;
            const float Corners[6][4] = { { fLeft, fTop, 0.0f, 0.0f }, { fRight, fTop, 1.0f, 0.0f },
                { fLeft, fBottom, 0.0f, 1.0f }, { fRight, fTop, 1.0f, 0.0f },
                { fRight, fBottom, 1.0f, 1.0f }, { fLeft, fBottom, 0.0f, 1.0f } };
            for (uint32 v = 0; v != 6; v++) {
                pVertices[v].Position[0] = Corners[v][0];
                pVertices[v].Position[1] = Corners[v][1];
                pVertices[v].Position[2] = 0.0f;
                pVertices[v].Position[3] = 1.0f;
                pVertices[v].UV[0] = Corners[v][2];
                pVertices[v].UV[1] = Corners[v][3];
                pVertices[v].Color[0] = lColor;
                pVertices[v].Color[1] = lColor;
                pVertices[v].Color[2] = lColor;
                pVertices[v].Color[3] = lAlpha;
            }
        }
    }
    pRender->Present();
    DrawListReset(pList);
}

void ZLoader_Sequence_SDL::Progress(float fProgress)
{
    if (m_bSuccess) {
        m_fProgress = fProgress;
        // The PS2 handler redraws every vblank; the port redraws when the
        // loader reports progress, at most once per display frame. A
        // deterministic run does not redraw: how often real time allows it
        // differs from run to run, and each redraw moves the virtual clock.
        if (!DeterministicSDL() && SDL_GetTicksNS() - m_lLastTicks >= LOADER_FRAME_NS) {
            Advance();
            Draw();
        }
        return;
    }
    if (fProgress == 0.0f)
        return;
    ZRender *pRender = g_pSysInterface->WindowFirst;
    if (!pRender)
        return;
    pRender->ProgressBar(fProgress, LOADER_BAR_COLOR, LOADER_BAR_COLOR);
}

void ZLoader_Sequence_SDL::Finish()
{
    if (!m_bSuccess)
        return;
    m_fProgress = 1.0f;
    // Play the rest of the sequence, as the PS2 Finish waits for its handler
    // to pass the last key frame.
    uint64 lNext = SDL_GetTicksNS();
    while (!Settings().bFastLoads && !DeterministicSDL() && m_fTime <= m_fLastKeyFrameTime) {
        lNext += LOADER_FRAME_NS;
        const uint64 lNow = SDL_GetTicksNS();
        if (lNow < lNext)
            SDL_DelayPrecise(lNext - lNow);
        else
            lNext = lNow;
        SDL_PumpEvents();
        Advance();
        Draw();
    }
    Release();
    m_bSuccess = false;
}

void ZLoader_Sequence_SDL::Release()
{
    SDL_GPUDevice *pDevice = RenderDeviceSDL();
    if (m_ppTextures) {
        for (uint32 i = 0; i != LOADER_MAX_TEXTURE_IDS; i++) {
            if (m_ppTextures[i] && pDevice)
                SDL_ReleaseGPUTexture(pDevice, m_ppTextures[i]);
        }
    }
    delete[] m_ppTextures;
    m_ppTextures = 0;
    delete[] m_pKeys;
    m_pKeys = 0;
    delete[] m_pPictures;
    m_pPictures = 0;
    delete[] m_pTiles;
    m_pTiles = 0;
    m_lNrTiles = 0;
    m_lNrPictures = 0;
    m_lNrKeys = 0;
}

static ZLoader_Sequence_Player_Base *LoaderSequenceCreate()
{
    static void *s_aStorage[(sizeof(ZLoader_Sequence_SDL) + sizeof(void *) - 1) / sizeof(void *)];
    static ZLoader_Sequence_Player_Base *s_pPlayer;
    if (!s_pPlayer)
        s_pPlayer = new (s_aStorage) ZLoader_Sequence_SDL;
    return s_pPlayer;
}

void LoaderSequenceRegisterSDL()
{
    ZLoader_Sequence_Player::m_pCreate_Func = LoaderSequenceCreate;
}
