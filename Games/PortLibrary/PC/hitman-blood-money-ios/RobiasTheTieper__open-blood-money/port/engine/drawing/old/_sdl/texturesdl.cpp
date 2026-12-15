#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/texturedecodesdl.h"
#include "engine/drawing/old/_sdl/texturecachesdl.h"
#include "engine/drawing/old/_sdl/texturepacksdl.h"
#include "engine/drawing/old/_sdl/texturemipsdl.h"
#include "engine/debug/_sdl/debugstats.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinterfacesdl.h"

static SDL_GPUTexture **s_apLiveTextures;
static uint32 s_lNrLiveTextures;
static uint32 s_lLiveTextureCapacity;

static void TrackTexture(SDL_GPUTexture *pTexture)
{
    if (s_lNrLiveTextures == s_lLiveTextureCapacity) {
        s_lLiveTextureCapacity = s_lLiveTextureCapacity ? s_lLiveTextureCapacity * 2 : 256;
        s_apLiveTextures = static_cast<SDL_GPUTexture **>(SDL_realloc(s_apLiveTextures, s_lLiveTextureCapacity * sizeof(SDL_GPUTexture *)));
    }
    s_apLiveTextures[s_lNrLiveTextures++] = pTexture;
}

static void UntrackTexture(SDL_GPUTexture *pTexture)
{
    for (uint32 i = 0; i != s_lNrLiveTextures; i++) {
        if (s_apLiveTextures[i] == pTexture) {
            s_apLiveTextures[i] = s_apLiveTextures[--s_lNrLiveTextures];
            return;
        }
    }
}

uint32 TextureLiveCount()
{
    return s_lNrLiveTextures;
}

// The texture's levels from lFirstLevel down, decoded to RGBA8 and
// SDL_malloc'd; *pbNormalMap tells whether it is a normal map. It reads only
// the texture's record and buffer, so it may run on any thread.
static uint8 *DecodeRaw(const ZTextureSDL *pTexture, STextureImageSDL *pImage, uint32 lFirstLevel, bool *pbNormalMap)
{
    SDL_zerop(pImage);
    *pbNormalMap = false;
    uint32 lSize = TextureDecodedSize(pTexture->m_pRecord, lFirstLevel);
    if (!lSize)
        return 0;
    uint8 *pPixels = static_cast<uint8 *>(SDL_malloc(lSize));
    if (!pPixels)
        return 0;
    STextureDecoded Decoded;
    if (!DecodeTexture(pTexture->m_pRecord, pTexture->m_pBuffer, &Decoded, pPixels, lFirstLevel) || Decoded.lMipCount > TEXTURE_MAX_MIPS) {
        SDL_free(pPixels);
        return 0;
    }
    pImage->lWidth = Decoded.lWidth;
    pImage->lHeight = Decoded.lHeight;
    pImage->lLevels = Decoded.lMipCount;
    pImage->lSize = Decoded.lSize;
    pImage->bLinear = Decoded.bMagLinear;
    for (uint32 i = 0; i != Decoded.lMipCount; i++) {
        pImage->LevelWidth[i] = Decoded.aMips[i].lWidth;
        pImage->LevelHeight[i] = Decoded.aMips[i].lHeight;
        pImage->LevelOffset[i] = Decoded.aMips[i].lOffset;
    }
    *pbNormalMap = Decoded.bNormalMap;
    return pPixels;
}

// Most of the disc's textures have a single level, which shimmers when drawn
// small at a high render scale. Normal maps keep theirs: the dot3 pass reads
// them as (nx, ny, nz, w). Any thread.
static uint8 *AddMips(uint8 *pPixels, STextureImageSDL *pImage, bool bNormalMap)
{
    if (Settings().bMipmaps && !bNormalMap)
        pPixels = TextureGenerateMips(pPixels, pImage);
    return pPixels;
}

// What the texture is drawn with, without a texture pack's replacement: for
// the streaming threads, which run only while no pack is active.
static uint8 *DecodeLevels(const ZTextureSDL *pTexture, STextureImageSDL *pImage, uint32 lFirstLevel)
{
    bool bNormalMap = false;
    uint8 *pPixels = DecodeRaw(pTexture, pImage, lFirstLevel, &bNormalMap);
    return pPixels ? AddMips(pPixels, pImage, bNormalMap) : 0;
}

static uint8 *DecodeImage(const ZTextureSDL *pTexture, STextureImageSDL *pImage)
{
    bool bNormalMap = false;
    uint8 *pPixels = DecodeRaw(pTexture, pImage, 0, &bNormalMap);
    if (!pPixels)
        return 0;
    // Every draw path samples with normalised coordinates (mesh ST times
    // fUVScale, sprite UVs in 0..1), so a replacement of another size needs
    // no change to the geometry; the sampler picks from its mip chain.
    STextureImageSDL Replacement;
    uint8 *pReplacement = TexturePackReplace(pTexture, pImage, pPixels, &Replacement);
    if (pReplacement) {
        SDL_free(pPixels);
        *pImage = Replacement;
        return pReplacement;
    }
    return AddMips(pPixels, pImage, bNormalMap);
}

uint8 *TextureDecodeImage(ZTextureBase *pTexture, STextureImageSDL *pImage)
{
    ZTextureSDL *pSdl = static_cast<ZTextureSDL *>(pTexture);
    if (!pSdl || !pSdl->m_pRecord) {
        SDL_zerop(pImage);
        return 0;
    }
    return DecodeImage(pSdl, pImage);
}

uint8 *TextureDecodeLevels(const ZTextureSDL *pTexture, STextureImageSDL *pImage)
{
    return DecodeLevels(pTexture, pImage, 0);
}

struct STextureCodecSDL {
    SDL_GPUTextureFormat Format;
    uint32 lBlockSide;
    uint32 lBlockBytes;
};

static const STextureCodecSDL s_aCodecs[TEXTURE_CODEC_COUNT] = {
    { SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, 1, 4 },
    { SDL_GPU_TEXTUREFORMAT_BC1_RGBA_UNORM, 4, 8 },
    { SDL_GPU_TEXTUREFORMAT_BC2_RGBA_UNORM, 4, 16 },
    { SDL_GPU_TEXTUREFORMAT_ASTC_4x4_UNORM, 4, 16 }
};

uint32 TextureCodecLevelSize(uint32 lCodec, uint32 lWidth, uint32 lHeight)
{
    const STextureCodecSDL &Codec = s_aCodecs[lCodec];
    return (lWidth + Codec.lBlockSide - 1) / Codec.lBlockSide * ((lHeight + Codec.lBlockSide - 1) / Codec.lBlockSide) * Codec.lBlockBytes;
}

bool TextureCodecSupported(SDL_GPUDevice *pDevice, uint32 lCodec)
{
    static SDL_GPUDevice *s_pDevice;
    static bool s_abSupported[TEXTURE_CODEC_COUNT];
    if (!pDevice || lCodec >= TEXTURE_CODEC_COUNT)
        return false;
    if (pDevice != s_pDevice) {
        s_pDevice = pDevice;
        for (uint32 i = 0; i != TEXTURE_CODEC_COUNT; i++)
            s_abSupported[i] = SDL_GPUTextureSupportsFormat(pDevice, s_aCodecs[i].Format, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_SAMPLER);
        SDL_Log("textures: BC1 %s, BC2 %s, ASTC 4x4 %s", s_abSupported[TEXTURE_CODEC_BC1] ? "yes" : "no",
            s_abSupported[TEXTURE_CODEC_BC2] ? "yes" : "no", s_abSupported[TEXTURE_CODEC_ASTC_4X4] ? "yes" : "no");
    }
    return s_abSupported[lCodec];
}

// OPENBLOOD_TEXTURE_DECODE=1 decodes the PC version's DXT textures as before
// the GPU read them directly, to compare.
static bool DxtWanted(SDL_GPUDevice *pDevice, const ZTextureSDL *pTexture, STextureBlocks *pBlocks)
{
    static const bool s_bDecode = SDL_getenv("OPENBLOOD_TEXTURE_DECODE") != 0;
    if (s_bDecode || !TextureDxtBlocks(pTexture->m_pRecord, pTexture->m_pBuffer, pBlocks))
        return false;
    // A chain of one level the port would extend with generated mips.
    if (pBlocks->lLevels == 1 && Settings().bMipmaps && (pBlocks->lWidth > 1 || pBlocks->lHeight > 1))
        return false;
    return TextureCodecSupported(pDevice, pBlocks->bDxt3 ? TEXTURE_CODEC_BC2 : TEXTURE_CODEC_BC1);
}

bool TextureDrawnAsDxt(SDL_GPUDevice *pDevice, const ZTextureSDL *pTexture)
{
    STextureBlocks Blocks;
    return DxtWanted(pDevice, pTexture, &Blocks);
}

// The texture's DXT levels, copied as they are, for a GPU that reads them
// (every desktop GPU): no decoding, and a quarter to an eighth of the memory.
static uint8 *DxtLevels(SDL_GPUDevice *pDevice, const ZTextureSDL *pTexture, STextureImageSDL *pImage)
{
    STextureBlocks Blocks;
    if (TexturePackActive() || !DxtWanted(pDevice, pTexture, &Blocks))
        return 0;
    SDL_zerop(pImage);
    pImage->lCodec = Blocks.bDxt3 ? TEXTURE_CODEC_BC2 : TEXTURE_CODEC_BC1;
    pImage->lWidth = Blocks.lWidth;
    pImage->lHeight = Blocks.lHeight;
    pImage->lLevels = Blocks.lLevels;
    pImage->bLinear = Blocks.bMagLinear;
    for (uint32 i = 0; i != Blocks.lLevels; i++) {
        pImage->LevelWidth[i] = SDL_max(Blocks.lWidth >> i, 1u);
        pImage->LevelHeight[i] = SDL_max(Blocks.lHeight >> i, 1u);
        pImage->LevelOffset[i] = pImage->lSize;
        pImage->lSize += Blocks.alLevelSizes[i];
    }
    uint8 *pData = static_cast<uint8 *>(SDL_malloc(pImage->lSize));
    if (!pData)
        return 0;
    for (uint32 i = 0; i != Blocks.lLevels; i++)
        SDL_memcpy(pData + pImage->LevelOffset[i], Blocks.apLevels[i], Blocks.alLevelSizes[i]);
    return pData;
}

// The levels the texture is drawn with, read from the cache or decoded.
// Any thread, when no texture pack is active.
static uint8 *CachedOrDecoded(const ZTextureSDL *pTexture, STextureImageSDL *pImage)
{
    if (TextureCacheHas(pTexture)) {
        if (uint8 *pData = TextureCacheRead(pTexture, pImage))
            return pData;
    }
    return DecodeLevels(pTexture, pImage, 0);
}

// Creates the GPU texture for pPixels (which the upload then owns) and queues
// its upload for this frame's submission; 0 if it could not (pPixels freed).
static SDL_GPUTexture *QueueUpload(SDrawListSDL *pList, ZTextureSDL *pTexture, uint8 *pPixels, const STextureImageSDL &Image)
{
    STextureUploadsSDL *pUploads = pList->pTextureUploads;
    if (pUploads->lNrPending == TEXTURE_MAX_UPLOADS) {
        SDL_free(pPixels);
        return 0;
    }
    STextureUploadSDL *pUpload = &pUploads->Pending[pUploads->lNrPending];
    pUpload->Image = Image;
    pUpload->pTexture =
        GpuCreateTexture2DFormat(pList->pGpu->pDevice, Image.lWidth, Image.lHeight, Image.lLevels, s_aCodecs[Image.lCodec].Format);
    if (!pUpload->pTexture) {
        SDL_Log("texture %s: %s", pTexture->Name(), SDL_GetError());
        SDL_free(pPixels);
        return 0;
    }
    pUpload->pPixels = pPixels;
    pUpload->lOffset = 0;
    pUploads->lNrPending++;
    TrackTexture(pUpload->pTexture);
    return pUpload->pTexture;
}

// Texture streaming (texture_streaming). The first time a texture is drawn,
// only its small levels are decoded, at once, and drawn as a stand-in, while
// worker threads decode the whole texture. When one is done, the draw list's
// next submission uploads it and swaps it in. A slow phone decodes a large PC
// texture in tens of milliseconds, and a new room or character brings dozens.
enum {
    STREAM_MAX_JOBS = 2048,
    STREAM_MAX_THREADS = 4,
    // The stand-in is the texture's levels from the first of at most this
    // many pixels: a few hundredths of a large texture's decoding.
    STREAM_STAND_IN_PIXELS = 64 * 64,
    // Stand-ins awaiting release: a frame's swaps and a cancel's at once.
    STREAM_MAX_RETIRED = 2 * STREAM_MAX_JOBS,
    // The most a frame's swaps (StreamCollect) copy to the staging buffer.
    STREAM_SWAP_BYTES = 4 << 20
};

static const uint64 STREAM_SWAP_NS = 1500000;

struct SStreamResultSDL {
    ZTextureSDL *pTexture;
    uint8 *pPixels;
    STextureImageSDL Image;
};

struct SStreamRetiredSDL {
    SDL_GPUTexture *pTexture;
    uint32 lFrame;
};

struct STextureStreamSDL {
    SDL_Mutex *pMutex;
    // Signalled when a texture is queued, and when a decode finishes.
    SDL_Condition *pWork;
    SDL_Condition *pIdle;
    bool bStarted;
    bool bFailed;
    ZTextureSDL *apQueue[STREAM_MAX_JOBS];
    uint32 lQueueHead;
    uint32 lQueueCount;
    uint32 lRunning;
    SStreamResultSDL aDone[STREAM_MAX_JOBS];
    uint32 lDone;
    // Stand-ins whose textures replaced them, released once the frame that
    // last drew them has been submitted (a GPU frame after lFrame).
    SStreamRetiredSDL aRetired[STREAM_MAX_RETIRED];
    uint32 lRetired;
    uint32 lFrame;
};

static STextureStreamSDL s_Stream;
static SStreamResultSDL s_aCollected[STREAM_MAX_JOBS];

static int SDLCALL StreamThread(void *)
{
    SDL_LockMutex(s_Stream.pMutex);
    for (;;) {
        while (!s_Stream.lQueueCount)
            SDL_WaitCondition(s_Stream.pWork, s_Stream.pMutex);
        ZTextureSDL *pTexture = s_Stream.apQueue[s_Stream.lQueueHead];
        s_Stream.lQueueHead = (s_Stream.lQueueHead + 1) % STREAM_MAX_JOBS;
        s_Stream.lQueueCount--;
        s_Stream.lRunning++;
        SDL_UnlockMutex(s_Stream.pMutex);
        SStreamResultSDL Result;
        Result.pTexture = pTexture;
        Result.pPixels = CachedOrDecoded(pTexture, &Result.Image);
        SDL_LockMutex(s_Stream.pMutex);
        s_Stream.aDone[s_Stream.lDone++] = Result;
        s_Stream.lRunning--;
        SDL_BroadcastCondition(s_Stream.pIdle);
    }
    return 0;
}

// The worker threads: one fewer than the cores, at most STREAM_MAX_THREADS.
// They wait for work for the rest of the run.
static bool StreamStart()
{
    if (s_Stream.bStarted || s_Stream.bFailed)
        return s_Stream.bStarted;
    s_Stream.bFailed = true;
    s_Stream.pMutex = SDL_CreateMutex();
    s_Stream.pWork = SDL_CreateCondition();
    s_Stream.pIdle = SDL_CreateCondition();
    if (!s_Stream.pMutex || !s_Stream.pWork || !s_Stream.pIdle)
        return false;
    const int32 lThreads = SDL_clamp(SDL_GetNumLogicalCPUCores() - 1, 1, static_cast<int32>(STREAM_MAX_THREADS));
    int32 lStarted = 0;
    for (int32 i = 0; i != lThreads; i++) {
        SDL_Thread *pThread = SDL_CreateThread(StreamThread, "obm-textures", 0);
        if (pThread) {
            SDL_DetachThread(pThread);
            lStarted++;
        }
    }
    if (!lStarted)
        return false;
    SDL_Log("textures: streaming on %d threads", static_cast<int>(lStarted));
    s_Stream.bFailed = false;
    s_Stream.bStarted = true;
    return true;
}

// A full list keeps the texture until the device closes (TextureReleaseAll).
static void Retire(SDL_GPUTexture *pTexture, uint32 lFrame)
{
    if (!pTexture || s_Stream.lRetired == STREAM_MAX_RETIRED)
        return;
    s_Stream.aRetired[s_Stream.lRetired].pTexture = pTexture;
    s_Stream.aRetired[s_Stream.lRetired].lFrame = lFrame;
    s_Stream.lRetired++;
}

// Draws pTexture's stand-in and queues the whole texture for the threads, or
// returns false to decode it now: streaming is off, a texture pack may
// replace it, it is small already (or has no small level), or the queue is
// full.
static bool StreamStandIn(SDrawListSDL *pList, ZTextureSDL *pTexture)
{
    if (!Settings().bTextureStreaming || TexturePackActive())
        return false;
    const uint32 lFirstLevel = TextureFirstLevelWithin(pTexture->m_pRecord, STREAM_STAND_IN_PIXELS);
    if (lFirstLevel == 0 || lFirstLevel >= TEXTURE_MAX_MIPS || !StreamStart())
        return false;
    SDL_LockMutex(s_Stream.pMutex);
    const bool bRoom = s_Stream.lQueueCount + s_Stream.lRunning + s_Stream.lDone < STREAM_MAX_JOBS;
    SDL_UnlockMutex(s_Stream.pMutex);
    if (!bRoom)
        return false;
    STextureImageSDL Image;
    uint8 *pPixels = DecodeLevels(pTexture, &Image, lFirstLevel);
    if (!pPixels)
        return false;
    SDL_GPUTexture *pStandIn = QueueUpload(pList, pTexture, pPixels, Image);
    if (!pStandIn)
        return false;
    pTexture->m_pGpuTexture = pStandIn;
    pTexture->m_bGpuLinear = Image.bLinear;
    pTexture->m_lGpuState = TEXTURE_STATE_STREAMING;
    SDL_LockMutex(s_Stream.pMutex);
    s_Stream.apQueue[(s_Stream.lQueueHead + s_Stream.lQueueCount) % STREAM_MAX_JOBS] = pTexture;
    s_Stream.lQueueCount++;
    SDL_SignalCondition(s_Stream.pWork);
    SDL_UnlockMutex(s_Stream.pMutex);
    return true;
}

// At the start of a submission: releases the stand-ins the last submitted
// frame drew, and swaps in the textures the threads have finished. In a
// deterministic run it waits for all of them, so that a run draws the same
// frames each time.
static void StreamCollect(SDrawListSDL *pList)
{
    // OPENBLOOD_TEXTURE_STAND_INS=1 keeps the stand-ins, to see what a texture
    // looks like for the frames before it arrives.
    static const bool s_bKeepStandIns = SDL_getenv("OPENBLOOD_TEXTURE_STAND_INS") != 0;
    if (!s_Stream.bStarted || s_bKeepStandIns)
        return;
    SDL_GPUDevice *pDevice = pList->pGpu->pDevice;
    const uint32 lFrame = pList->pGpu->lFrame;
    s_Stream.lFrame = lFrame;
    uint32 lKept = 0;
    for (uint32 i = 0; i != s_Stream.lRetired; i++) {
        if (lFrame > s_Stream.aRetired[i].lFrame) {
            UntrackTexture(s_Stream.aRetired[i].pTexture);
            SDL_ReleaseGPUTexture(pDevice, s_Stream.aRetired[i].pTexture);
        } else {
            s_Stream.aRetired[lKept++] = s_Stream.aRetired[i];
        }
    }
    s_Stream.lRetired = lKept;
    SDL_LockMutex(s_Stream.pMutex);
    if (DeterministicSDL()) {
        while (s_Stream.lQueueCount || s_Stream.lRunning)
            SDL_WaitCondition(s_Stream.pIdle, s_Stream.pMutex);
    }
    uint32 lRoom = TEXTURE_MAX_UPLOADS - pList->pTextureUploads->lNrPending;
    lRoom = SDL_min(lRoom, static_cast<uint32>(STREAM_MAX_RETIRED) - s_Stream.lRetired);
    const uint32 lCount = SDL_min(s_Stream.lDone, lRoom);
    SDL_memcpy(s_aCollected, s_Stream.aDone, lCount * sizeof(SStreamResultSDL));
    SDL_memmove(s_Stream.aDone, s_Stream.aDone + lCount, (s_Stream.lDone - lCount) * sizeof(SStreamResultSDL));
    s_Stream.lDone -= lCount;
    SDL_UnlockMutex(s_Stream.pMutex);
    // A frame swaps in at most STREAM_SWAP_BYTES or STREAM_SWAP_NS of
    // textures (always one), and leaves the rest for the next frames: a
    // scene's first frame can have hundreds ready from its loading screen.
    const bool bAll = DeterministicSDL();
    const uint64 lBegin = SDL_GetTicksNS();
    uint32 lBytes = 0;
    uint32 lUsed = 0;
    for (uint32 i = 0; i != lCount; i++, lUsed++) {
        if (!bAll && i && (lBytes >= STREAM_SWAP_BYTES || SDL_GetTicksNS() - lBegin >= STREAM_SWAP_NS))
            break;
        SStreamResultSDL &Result = s_aCollected[i];
        lBytes += Result.Image.lSize;
        ZTextureSDL *pTexture = Result.pTexture;
        const uint64 lStart = SDL_GetPerformanceCounter();
        SDL_GPUTexture *pWhole = Result.pPixels ? QueueUpload(pList, pTexture, Result.pPixels, Result.Image) : 0;
        // A texture that failed to decode keeps its stand-in.
        if (pWhole) {
            Retire(pTexture->m_pGpuTexture, lFrame);
            pTexture->m_pGpuTexture = pWhole;
            pTexture->m_bGpuLinear = Result.Image.bLinear;
            DebugStatsAddFirstUse(DEBUG_FIRST_USE_TEXTURE, lStart, Result.Image.lSize);
        }
        pTexture->m_lGpuState = TEXTURE_STATE_READY;
    }
    if (lUsed == lCount)
        return;
    // The rest go back to the front of the finished list, in order.
    SDL_LockMutex(s_Stream.pMutex);
    const uint32 lLeft = lCount - lUsed;
    SDL_memmove(s_Stream.aDone + lLeft, s_Stream.aDone, s_Stream.lDone * sizeof(SStreamResultSDL));
    SDL_memcpy(s_Stream.aDone, s_aCollected + lUsed, lLeft * sizeof(SStreamResultSDL));
    s_Stream.lDone += lLeft;
    SDL_UnlockMutex(s_Stream.pMutex);
}

// A texture whose decoding was abandoned goes back to undrawn, its stand-in
// retired, so that it streams again if it is drawn again. A cancel comes
// between submissions, and the frame being recorded may have drawn the
// stand-in already: it is kept until the submission after that one.
static void StreamForget(ZTextureSDL *pTexture)
{
    if (pTexture->m_lGpuState != TEXTURE_STATE_STREAMING)
        return;
    Retire(pTexture->m_pGpuTexture, s_Stream.lFrame + 1);
    pTexture->m_pGpuTexture = 0;
    pTexture->m_lGpuState = TEXTURE_STATE_NONE;
}

void TextureStreamCancel()
{
    if (!s_Stream.bStarted)
        return;
    SDL_LockMutex(s_Stream.pMutex);
    for (uint32 i = 0; i != s_Stream.lQueueCount; i++)
        StreamForget(s_Stream.apQueue[(s_Stream.lQueueHead + i) % STREAM_MAX_JOBS]);
    s_Stream.lQueueCount = 0;
    while (s_Stream.lRunning)
        SDL_WaitCondition(s_Stream.pIdle, s_Stream.pMutex);
    for (uint32 i = 0; i != s_Stream.lDone; i++) {
        SDL_free(s_Stream.aDone[i].pPixels);
        StreamForget(s_Stream.aDone[i].pTexture);
    }
    s_Stream.lDone = 0;
    SDL_UnlockMutex(s_Stream.pMutex);
}

void TextureReleaseAll(SDL_GPUDevice *pDevice)
{
    TextureStreamCancel();
    for (uint32 i = 0; i != s_lNrLiveTextures; i++)
        SDL_ReleaseGPUTexture(pDevice, s_apLiveTextures[i]);
    s_lNrLiveTextures = 0;
    // The retired stand-ins were among the live textures.
    s_Stream.lRetired = 0;
}

SDL_GPUTexture *TextureForDraw(SDrawListSDL *pList, ZTextureBase *pBase, bool *pLinear)
{
    ZTextureSDL *pTexture = static_cast<ZTextureSDL *>(pBase);
    *pLinear = true;
    if (!pTexture || !pTexture->m_pRecord)
        return 0;
    if (pTexture->m_lGpuState == TEXTURE_STATE_READY || pTexture->m_lGpuState == TEXTURE_STATE_STREAMING) {
        *pLinear = pTexture->m_bGpuLinear;
        return pTexture->m_pGpuTexture;
    }
    if (pTexture->m_lGpuState == TEXTURE_STATE_FAILED)
        return 0;
    if (pList->pTextureUploads->lNrPending == TEXTURE_MAX_UPLOADS)
        return 0;
    const uint64 lStart = SDL_GetPerformanceCounter();
    STextureImageSDL Image;
    // The PC version's DXT levels as they are, where the GPU reads them: as
    // cheap as a copy, so neither streamed nor cached.
    uint8 *pPixels = DxtLevels(pList->pGpu->pDevice, pTexture, &Image);
    if (!pPixels && StreamStandIn(pList, pTexture)) {
        DebugStatsAddFirstUse(DEBUG_FIRST_USE_TEXTURE, lStart, 0);
        *pLinear = pTexture->m_bGpuLinear;
        return pTexture->m_pGpuTexture;
    }
    if (!pPixels)
        pPixels = TexturePackActive() ? DecodeImage(pTexture, &Image) : CachedOrDecoded(pTexture, &Image);
    SDL_GPUTexture *pGpuTexture = pPixels ? QueueUpload(pList, pTexture, pPixels, Image) : 0;
    if (!pGpuTexture) {
        pTexture->m_lGpuState = TEXTURE_STATE_FAILED;
        return 0;
    }
    DebugStatsAddFirstUse(DEBUG_FIRST_USE_TEXTURE, lStart, Image.lSize);
    pTexture->m_pGpuTexture = pGpuTexture;
    pTexture->m_bGpuLinear = Image.bLinear;
    pTexture->m_lGpuState = TEXTURE_STATE_READY;
    *pLinear = pTexture->m_bGpuLinear;
    return pTexture->m_pGpuTexture;
}

void TextureRelease(SDL_GPUDevice *pDevice, ZTextureSDL *pTexture)
{
    if (pTexture->m_pGpuTexture && pDevice) {
        UntrackTexture(pTexture->m_pGpuTexture);
        SDL_ReleaseGPUTexture(pDevice, pTexture->m_pGpuTexture);
    }
    pTexture->m_pGpuTexture = 0;
    pTexture->m_lGpuState = TEXTURE_STATE_NONE;
}

enum {
    // The staging buffer grows in steps of this, and one grown past
    // TEXTURE_STAGING_KEEP by a burst (a scene's first frames) is released
    // after it, so that it does not hold that memory for the rest of the run.
    TEXTURE_STAGING_MIN = 4 << 20,
    TEXTURE_STAGING_KEEP = 16 << 20,
    // The GPU wants each upload's offset aligned (SDL's texel block size and
    // the APIs' copy alignment); 512 covers Direct3D 12's.
    TEXTURE_STAGING_ALIGN = 512
};

static void FreePending(STextureUploadsSDL *pUploads)
{
    for (uint32 i = 0; i != pUploads->lNrPending; i++) {
        SDL_free(pUploads->Pending[i].pPixels);
        pUploads->Pending[i].pPixels = 0;
    }
}

void TexturePrepareUploads(SDrawListSDL *pList)
{
    STextureUploadsSDL *pUploads = pList->pTextureUploads;
    if (!pUploads->lNrPending)
        return;
    const uint64 lStart = SDL_GetPerformanceCounter();
    SDL_GPUDevice *pDevice = pList->pGpu->pDevice;
    uint32 lTotal = 0;
    for (uint32 i = 0; i != pUploads->lNrPending; i++) {
        pUploads->Pending[i].lOffset = lTotal;
        lTotal += (pUploads->Pending[i].Image.lSize + TEXTURE_STAGING_ALIGN - 1) & ~(TEXTURE_STAGING_ALIGN - 1u);
    }
    if (pUploads->lTransferCapacity < lTotal) {
        if (pUploads->pTransfer)
            SDL_ReleaseGPUTransferBuffer(pDevice, pUploads->pTransfer);
        uint32 lCapacity = TEXTURE_STAGING_MIN;
        while (lCapacity < lTotal)
            lCapacity *= 2;
        SDL_GPUTransferBufferCreateInfo Info;
        SDL_zero(Info);
        Info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        Info.size = lCapacity;
        pUploads->pTransfer = SDL_CreateGPUTransferBuffer(pDevice, &Info);
        pUploads->lTransferCapacity = pUploads->pTransfer ? lCapacity : 0;
    }
    uint8 *pMapped = pUploads->pTransfer ? static_cast<uint8 *>(SDL_MapGPUTransferBuffer(pDevice, pUploads->pTransfer, true)) : 0;
    if (!pMapped) {
        // The textures stay blank; better than stopping the game.
        SDL_Log("textures: staging %u bytes: %s", lTotal, SDL_GetError());
        FreePending(pUploads);
        pUploads->lNrPending = 0;
        return;
    }
    for (uint32 i = 0; i != pUploads->lNrPending; i++)
        SDL_memcpy(pMapped + pUploads->Pending[i].lOffset, pUploads->Pending[i].pPixels, pUploads->Pending[i].Image.lSize);
    SDL_UnmapGPUTransferBuffer(pDevice, pUploads->pTransfer);
    FreePending(pUploads);
    DebugStatsAddFirstUseTime(DEBUG_FIRST_USE_TEXTURE, lStart);
}

void TextureUploadPending(SDrawListSDL *pList, SDL_GPUCopyPass *pCopy)
{
    STextureUploadsSDL *pUploads = pList->pTextureUploads;
    if (!pUploads->lNrPending)
        return;
    for (uint32 i = 0; i != pUploads->lNrPending; i++) {
        STextureUploadSDL *pUpload = &pUploads->Pending[i];
        const uint32 lBlock = s_aCodecs[pUpload->Image.lCodec].lBlockSide;
        for (uint32 lLevel = 0; lLevel != pUpload->Image.lLevels; lLevel++) {
            const uint32 lWidth = pUpload->Image.LevelWidth[lLevel];
            const uint32 lHeight = pUpload->Image.LevelHeight[lLevel];
            GpuUploadTextureLevel(pCopy, pUploads->pTransfer, pUpload->lOffset + pUpload->Image.LevelOffset[lLevel], pUpload->pTexture,
                lLevel, 0, lWidth, lHeight, (lWidth + lBlock - 1) / lBlock * lBlock, (lHeight + lBlock - 1) / lBlock * lBlock);
        }
    }
    pUploads->lNrPending = 0;
    // Released now, the buffer lives until the copy is done.
    if (pUploads->lTransferCapacity > TEXTURE_STAGING_KEEP) {
        SDL_ReleaseGPUTransferBuffer(pList->pGpu->pDevice, pUploads->pTransfer);
        pUploads->pTransfer = 0;
        pUploads->lTransferCapacity = 0;
    }
}

void TextureUploadsFree(SDL_GPUDevice *pDevice, STextureUploadsSDL *pUploads)
{
    FreePending(pUploads);
    pUploads->lNrPending = 0;
    if (pUploads->pTransfer && pDevice)
        SDL_ReleaseGPUTransferBuffer(pDevice, pUploads->pTransfer);
    pUploads->pTransfer = 0;
    pUploads->lTransferCapacity = 0;
}

void TextureStreamCollect(SDrawListSDL *pList)
{
    StreamCollect(pList);
}
