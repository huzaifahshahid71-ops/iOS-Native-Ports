// Quick Play's pictures from the player's Blood Money PC data
// (launcherartsdl.h).
//
// A mission's loading screen is a stack of 1024x768 layers, each stored as
// four tiles in texture id order (512x512, 512x512, 512x256 and 512x256: top
// left, top right, bottom left, bottom right). The stack holds the word
// LOADING, the mission's title, the briefing background (opaque), each target
// in colour and as a dark silhouette (the screen fades from one to the other),
// and the targets' names. The card keeps the first opaque layer and the colour
// portraits: partly transparent layers whose opaque texels are not dark (a
// silhouette's average under 20 of 255, a portrait's over 30). Text layers
// cover under 3% of the screen.
//
// The ZIPs are found on the main thread (a ZIP source extracts them first);
// a worker reads them, decodes the textures and builds the pictures with
// their mip chains; the main thread uploads them.

#include "hitman3/hitman3/_sdl/launcherartsdl.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/_sdl/disc.h"
#include "engine/system/_sdl/pczip.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/pcdata/pctexture.h"
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>

namespace {

enum {
    ART_WIDTH = 1024,
    ART_HEIGHT = 768,
    ART_MIPS = 6,
    ART_MAX_TILES = 96
};

struct SCpuImage {
    uint32 lWidth;
    uint32 lHeight;
    uint32 lMips;
    uint32 alMipOffset[ART_MIPS];
    uint8 *pPixels; // every level, one after another
    uint32 lBytes;
};

struct SArtJob {
    char aszMissionZip[LAUNCHER_ART_MISSIONS][SETTINGS_PATH_MAX];
    SCpuImage aMissions[LAUNCHER_ART_MISSIONS];
};

struct SArtState {
    SDL_GPUDevice *pDevice;
    char szLoadedPath[SETTINGS_PATH_MAX];
    SDL_Thread *pWorker;
    SArtJob *pJob;
    SDL_AtomicInt lWorkerDone;
    SLauncherImage aMissions[LAUNCHER_ART_MISSIONS];
};

static SArtState s_Art;

// One decoded texture of a scene: its id, name (the PC name's last 23
// characters), size and RGBA texels.
struct STile {
    uint32 lId;
    char szName[24];
    uint32 lWidth;
    uint32 lHeight;
    uint8 *pPixels;
};

static int CompareTiles(const void *pA, const void *pB)
{
    const uint32 a = static_cast<const STile *>(pA)->lId;
    const uint32 b = static_cast<const STile *>(pB)->lId;
    return a < b ? -1 : (a > b ? 1 : 0);
}

// Decodes level 0 of the scene textures that pWant accepts (by name), up to
// lMax, sorted by id. Returns how many.
static uint32 DecodeTiles(const uint8 *pTex, uint32 lTexSize, bool (*pWant)(const char *pszName, uint32 lWidth, uint32 lHeight), STile *pTiles,
    uint32 lMax)
{
    uint8 *pBuffer = 0;
    size_t lSize = 0;
    SPcTexturesReport Report;
    if (!PcConvertTextures(pTex, lTexSize, &pBuffer, &lSize, &Report)) {
        SDL_Log("launcher art: textures not read: %s", Report.szError);
        return 0;
    }
    const STextureBufferHeaderPS2 *pHeader = reinterpret_cast<const STextureBufferHeaderPS2 *>(pBuffer);
    const SHandleTableEntry *pHandles = reinterpret_cast<const SHandleTableEntry *>(pBuffer + pHeader->lHandleTableOffset);
    const uint32 *pList = reinterpret_cast<const uint32 *>(pBuffer + static_cast<uint32>(pHandles[pHeader->lTextureOffsets].lOffset));
    uint32 lCount = 0;
    for (uint32 i = 0; i != pList[0] && lCount != lMax; i++) {
        if (!pList[1 + i])
            continue;
        const STextureRecordPS2 *pRecord =
            reinterpret_cast<const STextureRecordPS2 *>(pBuffer + static_cast<uint32>(pHandles[pList[1 + i]].lOffset));
        if (!pRecord->lOffsetTextureData)
            continue;
        const uint32 lData = pHandles[pRecord->lOffsetTextureData].lOffset;
        if (lData >= lSize)
            continue;
        const SPcTextureBlock *pBlock = PcTextureBlock(pRecord->lFormat, pBuffer + lData, lSize - lData);
        if (!pBlock || PcTextureIsNormalMap(pBlock))
            continue;
        char szName[24];
        SDL_strlcpy(szName, pRecord->szName, sizeof(szName));
        if (!pWant(szName, pBlock->usWidth, pBlock->usHeight))
            continue;
        STile &Tile = pTiles[lCount];
        Tile.lId = pRecord->lTextureId;
        SDL_strlcpy(Tile.szName, szName, sizeof(Tile.szName));
        Tile.lWidth = pBlock->usWidth;
        Tile.lHeight = pBlock->usHeight;
        Tile.pPixels = static_cast<uint8 *>(malloc(static_cast<size_t>(Tile.lWidth) * Tile.lHeight * 4));
        if (Tile.pPixels && PcTextureDecodeLevel(pBlock, 0, Tile.pPixels))
            lCount++;
        else
            free(Tile.pPixels);
    }
    free(pBuffer);
    SDL_qsort(pTiles, lCount, sizeof(STile), CompareTiles);
    return lCount;
}

static void FreeTiles(STile *pTiles, uint32 lCount)
{
    for (uint32 i = 0; i != lCount; i++)
        free(pTiles[i].pPixels);
}

// The rest of the image's mip chain from its level 0 (2x2 box filter on
// straight alpha, weighted by alpha so transparent texels do not darken
// edges).
static bool BuildImage(SCpuImage *pImage, const uint8 *pLevel0, uint32 lWidth, uint32 lHeight, uint32 lMaxMips)
{
    uint32 lBytes = 0;
    uint32 w = lWidth, h = lHeight, lMips = 0;
    for (; lMips != lMaxMips && w && h; lMips++) {
        pImage->alMipOffset[lMips] = lBytes;
        lBytes += w * h * 4;
        if (w == 1 || h == 1) {
            lMips++;
            break;
        }
        w /= 2;
        h /= 2;
    }
    pImage->pPixels = static_cast<uint8 *>(malloc(lBytes));
    if (!pImage->pPixels)
        return false;
    pImage->lWidth = lWidth;
    pImage->lHeight = lHeight;
    pImage->lMips = lMips;
    pImage->lBytes = lBytes;
    memcpy(pImage->pPixels, pLevel0, static_cast<size_t>(lWidth) * lHeight * 4);
    w = lWidth;
    h = lHeight;
    for (uint32 m = 1; m != lMips; m++) {
        const uint8 *pSrc = pImage->pPixels + pImage->alMipOffset[m - 1];
        uint8 *pDst = pImage->pPixels + pImage->alMipOffset[m];
        const uint32 lSrcW = w;
        w /= 2;
        h /= 2;
        for (uint32 y = 0; y != h; y++) {
            for (uint32 x = 0; x != w; x++) {
                uint32 aSum[3] = { 0, 0, 0 };
                uint32 lAlpha = 0;
                for (uint32 k = 0; k != 4; k++) {
                    const uint8 *p = pSrc + ((y * 2 + (k >> 1)) * lSrcW + x * 2 + (k & 1)) * 4;
                    for (uint32 c = 0; c != 3; c++)
                        aSum[c] += p[c] * p[3];
                    lAlpha += p[3];
                }
                uint8 *q = pDst + (y * w + x) * 4;
                for (uint32 c = 0; c != 3; c++)
                    q[c] = static_cast<uint8>(lAlpha ? aSum[c] / lAlpha : 0);
                q[3] = static_cast<uint8>(lAlpha / 4);
            }
        }
    }
    return true;
}

static bool WantLoaderTile(const char *, uint32 lWidth, uint32 lHeight)
{
    return lWidth == 512 && (lHeight == 512 || lHeight == 256);
}

// Draws the layer whose four tiles start at pTiles over pOut with straight
// alpha, or, with no pOut, measures it: the share of texels with alpha >= 128
// and their mean luma.
static void Layer(const STile *pTiles, uint8 *pOut, float *pfCoverage, float *pfLuma)
{
    static const uint32 s_alX[4] = { 0, 512, 0, 512 };
    static const uint32 s_alY[4] = { 0, 0, 512, 512 };
    uint64 lCovered = 0;
    uint64 lLuma = 0;
    for (uint32 t = 0; t != 4; t++) {
        const STile &Tile = pTiles[t];
        for (uint32 y = 0; y != Tile.lHeight; y++) {
            const uint8 *pSrc = Tile.pPixels + y * Tile.lWidth * 4;
            uint8 *pDst = pOut ? pOut + ((s_alY[t] + y) * ART_WIDTH + s_alX[t]) * 4 : 0;
            for (uint32 x = 0; x != Tile.lWidth; x++, pSrc += 4) {
                if (pDst) {
                    const uint32 a = pSrc[3];
                    for (uint32 c = 0; c != 3; c++)
                        pDst[c] = static_cast<uint8>((pSrc[c] * a + pDst[c] * (255 - a)) / 255);
                    pDst[3] = 255;
                    pDst += 4;
                } else if (pSrc[3] >= 128) {
                    lCovered++;
                    lLuma += (pSrc[0] * 77 + pSrc[1] * 150 + pSrc[2] * 29) >> 8;
                }
            }
        }
    }
    if (pfCoverage) {
        *pfCoverage = static_cast<float>(lCovered) / static_cast<float>(ART_WIDTH * ART_HEIGHT);
        *pfLuma = lCovered ? static_cast<float>(lLuma) / static_cast<float>(lCovered) : 0.0f;
    }
}

static bool IsLayer(const STile *pTiles, uint32 lLeft)
{
    return lLeft >= 4 && pTiles[0].lHeight == 512 && pTiles[1].lHeight == 512 && pTiles[2].lHeight == 256 && pTiles[3].lHeight == 256;
}

static void BuildMission(const char *pszZip, SCpuImage *pImage)
{
    uint32 lTexSize = 0;
    uint8 *pTex = ZipReadMember(pszZip, ".TEX", &lTexSize);
    if (!pTex)
        return;
    STile aTiles[ART_MAX_TILES];
    const uint32 lTiles = DecodeTiles(pTex, lTexSize, WantLoaderTile, aTiles, ART_MAX_TILES);
    SDL_free(pTex);
    uint8 *pCard = static_cast<uint8 *>(calloc(ART_WIDTH * ART_HEIGHT, 4));
    bool bBackground = false;
    uint32 lPortraits = 0;
    for (uint32 i = 0; pCard && i < lTiles;) {
        if (!IsLayer(aTiles + i, lTiles - i)) {
            i++;
            continue;
        }
        float fCoverage = 0.0f, fLuma = 0.0f;
        Layer(aTiles + i, 0, &fCoverage, &fLuma);
        const bool bOpaque = fCoverage > 0.95f;
        if ((bOpaque && !bBackground) || (!bOpaque && fCoverage > 0.03f && fLuma > 25.0f)) {
            Layer(aTiles + i, pCard, 0, 0);
            bBackground = bBackground || bOpaque;
            lPortraits += bOpaque ? 0 : 1;
        }
        i += 4;
    }
    FreeTiles(aTiles, lTiles);
    if (pCard && bBackground && BuildImage(pImage, pCard, ART_WIDTH, ART_HEIGHT, ART_MIPS))
        SDL_Log("launcher art: %s: background and %u portrait%s", pszZip, lPortraits, lPortraits == 1 ? "" : "s");
    free(pCard);
}

static void FreeJob(SArtJob *pJob)
{
    if (!pJob)
        return;
    for (uint32 i = 0; i != LAUNCHER_ART_MISSIONS; i++)
        free(pJob->aMissions[i].pPixels);
    free(pJob);
}

static void RunJob(SArtJob *pJob)
{
    for (uint32 i = 0; i != LAUNCHER_ART_MISSIONS; i++) {
        if (pJob->aszMissionZip[i][0])
            BuildMission(pJob->aszMissionZip[i], &pJob->aMissions[i]);
    }
}

static int SDLCALL WorkerThread(void *pArg)
{
    RunJob(static_cast<SArtJob *>(pArg));
    SDL_SetAtomicInt(&s_Art.lWorkerDone, 1);
    return 0;
}

static void Release(SLauncherImage *pImage)
{
    if (pImage->pTexture && s_Art.pDevice)
        SDL_ReleaseGPUTexture(s_Art.pDevice, pImage->pTexture);
    SDL_zerop(pImage);
}

static void ReleaseAll()
{
    for (uint32 i = 0; i != LAUNCHER_ART_MISSIONS; i++)
        Release(&s_Art.aMissions[i]);
}

static void Upload(SDL_GPUCommandBuffer *pCmd, const SCpuImage &Image, SLauncherImage *pOut)
{
    if (!Image.pPixels)
        return;
    SDL_GPUTextureCreateInfo Info;
    SDL_zero(Info);
    Info.type = SDL_GPU_TEXTURETYPE_2D;
    Info.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    Info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    Info.width = Image.lWidth;
    Info.height = Image.lHeight;
    Info.layer_count_or_depth = 1;
    Info.num_levels = Image.lMips;
    SDL_GPUTexture *pTexture = SDL_CreateGPUTexture(s_Art.pDevice, &Info);
    if (!pTexture)
        return;
    SDL_GPUTransferBufferCreateInfo TransferInfo;
    SDL_zero(TransferInfo);
    TransferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    TransferInfo.size = Image.lBytes;
    SDL_GPUTransferBuffer *pTransfer = SDL_CreateGPUTransferBuffer(s_Art.pDevice, &TransferInfo);
    void *pMap = pTransfer ? SDL_MapGPUTransferBuffer(s_Art.pDevice, pTransfer, false) : 0;
    if (!pMap) {
        if (pTransfer)
            SDL_ReleaseGPUTransferBuffer(s_Art.pDevice, pTransfer);
        SDL_ReleaseGPUTexture(s_Art.pDevice, pTexture);
        return;
    }
    memcpy(pMap, Image.pPixels, Image.lBytes);
    SDL_UnmapGPUTransferBuffer(s_Art.pDevice, pTransfer);
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCmd);
    for (uint32 m = 0; m != Image.lMips; m++) {
        SDL_GPUTextureTransferInfo Src;
        SDL_zero(Src);
        Src.transfer_buffer = pTransfer;
        Src.offset = Image.alMipOffset[m];
        SDL_GPUTextureRegion Dst;
        SDL_zero(Dst);
        Dst.texture = pTexture;
        Dst.mip_level = m;
        Dst.w = SDL_max(Image.lWidth >> m, 1u);
        Dst.h = SDL_max(Image.lHeight >> m, 1u);
        Dst.d = 1;
        SDL_UploadToGPUTexture(pCopy, &Src, &Dst, false);
    }
    SDL_EndGPUCopyPass(pCopy);
    SDL_ReleaseGPUTransferBuffer(s_Art.pDevice, pTransfer);
    pOut->pTexture = pTexture;
    pOut->lWidth = Image.lWidth;
    pOut->lHeight = Image.lHeight;
}

static void UploadJob(const SArtJob *pJob)
{
    SDL_GPUCommandBuffer *pCmd = SDL_AcquireGPUCommandBuffer(s_Art.pDevice);
    if (!pCmd)
        return;
    for (uint32 i = 0; i != LAUNCHER_ART_MISSIONS; i++)
        Upload(pCmd, pJob->aMissions[i], &s_Art.aMissions[i]);
    SDL_SubmitGPUCommandBuffer(pCmd);
}

static void PollWorker()
{
    if (!s_Art.pWorker || !SDL_GetAtomicInt(&s_Art.lWorkerDone))
        return;
    SDL_WaitThread(s_Art.pWorker, 0);
    s_Art.pWorker = 0;
    UploadJob(s_Art.pJob);
    FreeJob(s_Art.pJob);
    s_Art.pJob = 0;
}

static void WaitAndClear()
{
    if (s_Art.pWorker)
        SDL_WaitThread(s_Art.pWorker, 0);
    s_Art.pWorker = 0;
    FreeJob(s_Art.pJob);
    s_Art.pJob = 0;
    SDL_SetAtomicInt(&s_Art.lWorkerDone, 0);
}

} // namespace

void LauncherArtInit(SDL_GPUDevice *pDevice)
{
    SDL_zero(s_Art);
    s_Art.pDevice = pDevice;
}

void LauncherArtShutdown()
{
    WaitAndClear();
    ReleaseAll();
    SDL_zero(s_Art);
}

void LauncherArtEnsureLoaded(const char *pszGamePath, const char *const *apszFolders, int32 lCount, bool bSync)
{
    if (!s_Art.pDevice)
        return;
    PollWorker();
    if (!pszGamePath)
        pszGamePath = "";
    if (SDL_strcmp(pszGamePath, s_Art.szLoadedPath) == 0)
        return;
    WaitAndClear();
    ReleaseAll();
    SDL_strlcpy(s_Art.szLoadedPath, pszGamePath, sizeof(s_Art.szLoadedPath));
    if (!pszGamePath[0] || !DiscOpen(pszGamePath) || !DiscIsPcInstall() || !DiscDirectory()[0]) {
        DiscClose();
        return;
    }
    SArtJob *pJob = static_cast<SArtJob *>(calloc(1, sizeof(SArtJob)));
    char szScenes[SETTINGS_PATH_MAX];
    if (pJob && PcInstallFind(DiscDirectory(), "Scenes", szScenes, sizeof(szScenes))) {
        char szFolder[SETTINGS_PATH_MAX];
        for (int32 i = 0; i < lCount && i < LAUNCHER_ART_MISSIONS; i++) {
            if (apszFolders[i] && apszFolders[i][0] && PcInstallFind(szScenes, apszFolders[i], szFolder, sizeof(szFolder)) &&
                !PcInstallFind(szFolder, "Loader_Sequence.zip", pJob->aszMissionZip[i], sizeof(pJob->aszMissionZip[i])))
                pJob->aszMissionZip[i][0] = 0;
        }
    }
    DiscClose();
    if (!pJob)
        return;
    if (bSync) {
        RunJob(pJob);
        UploadJob(pJob);
        FreeJob(pJob);
        return;
    }
    s_Art.pJob = pJob;
    SDL_SetAtomicInt(&s_Art.lWorkerDone, 0);
    s_Art.pWorker = SDL_CreateThread(WorkerThread, "obm_art", pJob);
    if (!s_Art.pWorker) {
        FreeJob(pJob);
        s_Art.pJob = 0;
    }
}

bool LauncherArtMission(int32 lSlot, SLauncherImage *pImage)
{
    PollWorker();
    if (lSlot < 0 || lSlot >= LAUNCHER_ART_MISSIONS || !s_Art.aMissions[lSlot].pTexture)
        return false;
    *pImage = s_Art.aMissions[lSlot];
    return true;
}
