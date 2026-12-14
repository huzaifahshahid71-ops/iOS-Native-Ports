#include "engine/mods/_sdl/modglb.h"
#include "engine/mods/_sdl/modglbparse.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/drawing/old/_sdl/drawlistsdl.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/zstdlib/zmath.h"
#include <SDL3/SDL.h>

enum {
    MOD_GLB_MAX_OVERRIDES = 256,
    MOD_GLB_MAX_TEXTURES = 64,
    MOD_GLB_MAX_PROPS = 128
};

struct SModModelOverride {
    const SPrims *pPrim;
    char szGlbPath[192];
};

struct SModGlbTexture {
    char szGlbPath[192];
    SDL_GPUTexture *pTexture;
};

struct SModPropRuntime {
    SModPropInfo Info;
    bool bActive;
    bool bBuilt;
    bool bFailed;
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUBuffer *pIndexBuffer;
    SDL_GPUTexture *pTexture;
    uint32 lNrIndices;
};

static SModModelOverride s_aOverrides[MOD_GLB_MAX_OVERRIDES];
static int32 s_lOverrideCount;
static int32 s_lOverriddenMeshes;
static SModGlbTexture s_aTextures[MOD_GLB_MAX_TEXTURES];
static int32 s_lTextureCount;
static SModPropRuntime s_aProps[MOD_GLB_MAX_PROPS];
static int32 s_lPropCount;
static SDL_GPUDevice *s_pGlbDevice;

// Prop buffers dropped while the frame that draws them is still being built:
// obm.props.remove or clear from hud_draw or ui_draw runs after the scene's
// draw list has taken the buffers and before it is submitted, so they are
// released at the start of the next frame (ModGlbReleaseDeferred).
static SDL_GPUBuffer **s_ppDeferredBuffers;
static int32 s_lDeferredCount;
static int32 s_lDeferredCapacity;

static void DeferRelease(SDL_GPUBuffer *pBuffer)
{
    if (!pBuffer || !s_pGlbDevice)
        return;
    if (s_lDeferredCount == s_lDeferredCapacity) {
        const int32 lCapacity = s_lDeferredCapacity ? s_lDeferredCapacity * 2 : 64;
        SDL_GPUBuffer **ppNew = static_cast<SDL_GPUBuffer **>(SDL_realloc(s_ppDeferredBuffers, lCapacity * sizeof(SDL_GPUBuffer *)));
        if (!ppNew)
            return;
        s_ppDeferredBuffers = ppNew;
        s_lDeferredCapacity = lCapacity;
    }
    s_ppDeferredBuffers[s_lDeferredCount++] = pBuffer;
}

static void DeferReleasePropBuffers(SModPropRuntime &P)
{
    DeferRelease(P.pVertexBuffer);
    DeferRelease(P.pIndexBuffer);
    P.pVertexBuffer = 0;
    P.pIndexBuffer = 0;
}

void ModGlbReleaseDeferred()
{
    if (s_pGlbDevice) {
        for (int32 i = 0; i < s_lDeferredCount; i++)
            SDL_ReleaseGPUBuffer(s_pGlbDevice, s_ppDeferredBuffers[i]);
    }
    s_lDeferredCount = 0;
}

void ModModelsClear()
{
    s_lOverrideCount = 0;
    s_lOverriddenMeshes = 0;
}

void ModModelsShutdownGpu()
{
    ModGlbReleaseDeferred();
    SDL_free(s_ppDeferredBuffers);
    s_ppDeferredBuffers = 0;
    s_lDeferredCapacity = 0;
    if (s_pGlbDevice) {
        for (int32 i = 0; i < s_lTextureCount; i++) {
            if (s_aTextures[i].pTexture)
                SDL_ReleaseGPUTexture(s_pGlbDevice, s_aTextures[i].pTexture);
        }
        for (int32 i = 0; i < s_lPropCount; i++) {
            if (s_aProps[i].pVertexBuffer)
                SDL_ReleaseGPUBuffer(s_pGlbDevice, s_aProps[i].pVertexBuffer);
            if (s_aProps[i].pIndexBuffer)
                SDL_ReleaseGPUBuffer(s_pGlbDevice, s_aProps[i].pIndexBuffer);
        }
    }
    SDL_zero(s_aTextures);
    s_lTextureCount = 0;
    for (int32 i = 0; i < s_lPropCount; i++) {
        s_aProps[i].pVertexBuffer = 0;
        s_aProps[i].pIndexBuffer = 0;
        s_aProps[i].pTexture = 0;
        s_aProps[i].bBuilt = false;
        s_aProps[i].bFailed = false;
    }
    s_pGlbDevice = 0;
}

int32 ModModelsRegisteredCount()
{
    return s_lOverrideCount;
}

int32 ModModelsOverriddenCount()
{
    return s_lOverriddenMeshes;
}

bool ModModelsRegisterPrim(const SPrims *pPrim, const char *pszGlbPath)
{
    if (!pPrim || !pszGlbPath || !pszGlbPath[0])
        return false;
    for (int32 i = 0; i < s_lOverrideCount; i++) {
        if (s_aOverrides[i].pPrim == pPrim) {
            SDL_strlcpy(s_aOverrides[i].szGlbPath, pszGlbPath, sizeof(s_aOverrides[i].szGlbPath));
            return true;
        }
    }
    if (s_lOverrideCount >= MOD_GLB_MAX_OVERRIDES)
        return false;
    SModModelOverride &O = s_aOverrides[s_lOverrideCount++];
    SDL_zero(O);
    O.pPrim = pPrim;
    SDL_strlcpy(O.szGlbPath, pszGlbPath, sizeof(O.szGlbPath));
    return true;
}

static const char *FindOverridePath(const SPrims *pPrim)
{
    if (!pPrim || s_lOverrideCount == 0)
        return 0;
    for (int32 i = s_lOverrideCount - 1; i >= 0; i--) {
        if (s_aOverrides[i].pPrim == pPrim)
            return s_aOverrides[i].szGlbPath;
    }
    return 0;
}

bool ModModelsHasOverride(const SPrims *pPrim)
{
    return FindOverridePath(pPrim) != 0;
}

SDL_GPUTexture *ModUploadRgbaTexture(SDL_GPUDevice *pDevice, const void *pPixels, int32 lPitch, int32 lWidth, int32 lHeight)
{
    if (!pDevice || !pPixels || lWidth <= 0 || lHeight <= 0 || lWidth > MOD_GLB_MAX_TEXTURE_SIZE || lHeight > MOD_GLB_MAX_TEXTURE_SIZE ||
        lPitch < lWidth * 4)
        return 0;
    const uint32 lW = static_cast<uint32>(lWidth);
    const uint32 lH = static_cast<uint32>(lHeight);
    SDL_GPUTextureCreateInfo TexInfo;
    SDL_zero(TexInfo);
    TexInfo.type = SDL_GPU_TEXTURETYPE_2D;
    TexInfo.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    TexInfo.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    TexInfo.width = lW;
    TexInfo.height = lH;
    TexInfo.layer_count_or_depth = 1;
    TexInfo.num_levels = 1;
    SDL_GPUTexture *pTex = SDL_CreateGPUTexture(pDevice, &TexInfo);
    SDL_GPUTransferBufferCreateInfo BufInfo;
    SDL_zero(BufInfo);
    BufInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    BufInfo.size = lW * lH * 4;
    SDL_GPUTransferBuffer *pTransfer = pTex ? SDL_CreateGPUTransferBuffer(pDevice, &BufInfo) : 0;
    uint8 *pDst = pTransfer ? static_cast<uint8 *>(SDL_MapGPUTransferBuffer(pDevice, pTransfer, false)) : 0;
    if (!pDst) {
        if (pTransfer)
            SDL_ReleaseGPUTransferBuffer(pDevice, pTransfer);
        if (pTex)
            SDL_ReleaseGPUTexture(pDevice, pTex);
        return 0;
    }
    for (uint32 y = 0; y < lH; y++)
        SDL_memcpy(pDst + static_cast<size_t>(y) * lW * 4, static_cast<const uint8 *>(pPixels) + static_cast<size_t>(y) * lPitch, lW * 4);
    SDL_UnmapGPUTransferBuffer(pDevice, pTransfer);

    SDL_GPUCommandBuffer *pCmd = SDL_AcquireGPUCommandBuffer(pDevice);
    SDL_GPUCopyPass *pCopy = pCmd ? SDL_BeginGPUCopyPass(pCmd) : 0;
    if (!pCopy) {
        // Without the upload the texture would sample uninitialised memory.
        if (pCmd)
            SDL_CancelGPUCommandBuffer(pCmd);
        SDL_ReleaseGPUTransferBuffer(pDevice, pTransfer);
        SDL_ReleaseGPUTexture(pDevice, pTex);
        return 0;
    }
    SDL_GPUTextureTransferInfo Src;
    SDL_zero(Src);
    Src.transfer_buffer = pTransfer;
    SDL_GPUTextureRegion Dst;
    SDL_zero(Dst);
    Dst.texture = pTex;
    Dst.w = lW;
    Dst.h = lH;
    Dst.d = 1;
    SDL_UploadToGPUTexture(pCopy, &Src, &Dst, false);
    SDL_EndGPUCopyPass(pCopy);
    SDL_SubmitGPUCommandBuffer(pCmd);
    SDL_ReleaseGPUTransferBuffer(pDevice, pTransfer);
    return pTex;
}

SDL_GPUTexture *ModUploadPngTexture(SDL_GPUDevice *pDevice, const void *pBytes, size_t lSize, int32 *plWidth, int32 *plHeight)
{
    const uint8 *pPng = static_cast<const uint8 *>(pBytes);
    if (!pDevice || !pPng || lSize < 16)
        return 0;
    // Refuse oversized images from the header, before decoding them.
    uint32 lHeaderW = 0;
    uint32 lHeaderH = 0;
    if (!ModGlbPngSizeAllowed(pPng, lSize, &lHeaderW, &lHeaderH)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "mods: image is not a PNG of at most %dx%d",
            static_cast<int>(MOD_GLB_MAX_TEXTURE_SIZE), static_cast<int>(MOD_GLB_MAX_TEXTURE_SIZE));
        return 0;
    }
    SDL_IOStream *pIo = SDL_IOFromConstMem(pPng, lSize);
    if (!pIo)
        return 0;
    SDL_Surface *pLoaded = SDL_LoadPNG_IO(pIo, true);
    if (!pLoaded)
        return 0;
    SDL_Surface *pSurf = SDL_ConvertSurface(pLoaded, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(pLoaded);
    if (!pSurf)
        return 0;
    if (pSurf->w <= 0 || pSurf->h <= 0 || pSurf->w > MOD_GLB_MAX_TEXTURE_SIZE || pSurf->h > MOD_GLB_MAX_TEXTURE_SIZE ||
        !pSurf->pixels) {
        SDL_DestroySurface(pSurf);
        return 0;
    }
    const int32 lW = pSurf->w;
    const int32 lH = pSurf->h;
    SDL_GPUTexture *pTex = ModUploadRgbaTexture(pDevice, pSurf->pixels, pSurf->pitch, lW, lH);
    SDL_DestroySurface(pSurf);
    if (pTex && plWidth)
        *plWidth = lW;
    if (pTex && plHeight)
        *plHeight = lH;
    return pTex;
}

static SDL_GPUTexture *GetOrCacheGlbTexture(SDL_GPUDevice *pDevice, const char *pszGlbPath)
{
    if (!pDevice || !pszGlbPath || !pszGlbPath[0])
        return 0;
    for (int32 i = 0; i < s_lTextureCount; i++) {
        if (SDL_strcasecmp(s_aTextures[i].szGlbPath, pszGlbPath) == 0)
            return s_aTextures[i].pTexture;
    }
    if (s_lTextureCount >= MOD_GLB_MAX_TEXTURES)
        return 0;
    SModGlbTexture &Slot = s_aTextures[s_lTextureCount++];
    SDL_zero(Slot);
    SDL_strlcpy(Slot.szGlbPath, pszGlbPath, sizeof(Slot.szGlbPath));
    size_t lSize = 0;
    void *pData = ModVfsReadFile(pszGlbPath, &lSize);
    if (!pData)
        return 0;
    const uint8 *pImage = 0;
    size_t lImageSize = 0;
    if (ModGlbFindEmbeddedImage(static_cast<const uint8 *>(pData), lSize, &pImage, &lImageSize))
        s_pGlbDevice = pDevice;
    Slot.pTexture = ModUploadPngTexture(pDevice, pImage, lImageSize, 0, 0);
    SDL_free(pData);
    return Slot.pTexture;
}

SDL_GPUTexture *ModModelsTextureForPrim(SDL_GPUDevice *pDevice, const SPrims *pPrim)
{
    const char *pszPath = FindOverridePath(pPrim);
    if (!pszPath)
        return 0;
    return GetOrCacheGlbTexture(pDevice, pszPath);
}

bool ModModelsTryOverride(SDL_GPUDevice *pDevice, const SPrims *pPrim, const SPrimDecodeSubMesh *pFallbackSub, SPrimDecodeMesh *pOut)
{
    const char *pszGlbPath = FindOverridePath(pPrim);
    if (!pszGlbPath || !pOut)
        return false;
    size_t lSize = 0;
    void *pData = ModVfsReadFile(pszGlbPath, &lSize);
    if (!pData)
        return false;
    bool bOk = ModGlbParseMesh(static_cast<const uint8 *>(pData), lSize, pFallbackSub, pOut, 0, 0);
    SDL_free(pData);
    if (bOk) {
        if (pDevice)
            GetOrCacheGlbTexture(pDevice, pszGlbPath);
        s_lOverriddenMeshes++;
        SDL_Log("mod models: replaced prim %p with '%s' (%u verts, %u indices)", pPrim, pszGlbPath,
            pOut->Used.lNrVertices, pOut->Used.lNrIndices);
    }
    return bOk;
}

bool ModModelsTryOverrideSkin(SDL_GPUDevice *pDevice, const SPrimStripsPS2 *pPrim, const SPrimDecodeSubMesh *pFallbackSub, SPrimDecodeMesh *pOut)
{
    return ModModelsTryOverride(pDevice, reinterpret_cast<const SPrims *>(pPrim), pFallbackSub, pOut);
}

// --- Standalone 3D World Prop Spawner (#9) ---

static int32 FindPropIndex(const char *pszId)
{
    for (int32 i = 0; i < s_lPropCount; i++) {
        if (s_aProps[i].bActive && SDL_strcasecmp(s_aProps[i].Info.szId, pszId) == 0)
            return i;
    }
    return -1;
}

bool ModPropsSpawn(const char *pszId, const char *pszGlbPath, float x, float y, float z,
    float rx, float ry, float rz, float fScale, bool bSolid)
{
    if (!pszId || !pszId[0] || !pszGlbPath || !pszGlbPath[0])
        return false;
    int32 lIdx = FindPropIndex(pszId);
    if (lIdx < 0) {
        if (s_lPropCount >= MOD_GLB_MAX_PROPS)
            return false;
        lIdx = s_lPropCount++;
        SDL_zero(s_aProps[lIdx]);
    } else {
        // Another model: the old one's buffers go (they leaked before), and
        // the new one is built at the next draw.
        if (SDL_strcasecmp(s_aProps[lIdx].Info.szGlbPath, pszGlbPath) != 0) {
            DeferReleasePropBuffers(s_aProps[lIdx]);
            s_aProps[lIdx].bBuilt = false;
            s_aProps[lIdx].bFailed = false;
        }
    }
    SModPropRuntime &P = s_aProps[lIdx];
    P.bActive = true;
    SDL_strlcpy(P.Info.szId, pszId, sizeof(P.Info.szId));
    SDL_strlcpy(P.Info.szGlbPath, pszGlbPath, sizeof(P.Info.szGlbPath));
    P.Info.vPos[0] = x;
    P.Info.vPos[1] = y;
    P.Info.vPos[2] = z;
    P.Info.vRotDeg[0] = rx;
    P.Info.vRotDeg[1] = ry;
    P.Info.vRotDeg[2] = rz;
    P.Info.fScale = fScale > 0.01f ? fScale : 1.0f;
    P.Info.bSolid = bSolid;
    return true;
}

bool ModPropsSetTransform(const char *pszId, float x, float y, float z,
    float rx, float ry, float rz, float fScale, bool bSolid)
{
    int32 lIdx = FindPropIndex(pszId);
    if (lIdx < 0)
        return false;
    SModPropInfo &I = s_aProps[lIdx].Info;
    I.vPos[0] = x;
    I.vPos[1] = y;
    I.vPos[2] = z;
    I.vRotDeg[0] = rx;
    I.vRotDeg[1] = ry;
    I.vRotDeg[2] = rz;
    I.fScale = fScale > 0.01f ? fScale : 1.0f;
    I.bSolid = bSolid;
    return true;
}

bool ModPropsRemove(const char *pszId)
{
    int32 lIdx = FindPropIndex(pszId);
    if (lIdx < 0)
        return false;
    DeferReleasePropBuffers(s_aProps[lIdx]);
    s_aProps[lIdx] = s_aProps[s_lPropCount - 1];
    SDL_zero(s_aProps[s_lPropCount - 1]);
    s_lPropCount--;
    return true;
}

void ModPropsClear()
{
    for (int32 i = 0; i < s_lPropCount; i++)
        DeferReleasePropBuffers(s_aProps[i]);
    SDL_zero(s_aProps);
    s_lPropCount = 0;
}

int32 ModPropsCount()
{
    return s_lPropCount;
}

const SModPropInfo *ModPropsGet(int32 lIndex)
{
    if (lIndex < 0 || lIndex >= s_lPropCount || !s_aProps[lIndex].bActive)
        return 0;
    return &s_aProps[lIndex].Info;
}

static void BuildPropMatrix(const SModPropInfo &Info, float *pOut)
{
    const float fRad = 0.0174532925f;
    float cx = SDL_cosf(Info.vRotDeg[0] * fRad), sx = SDL_sinf(Info.vRotDeg[0] * fRad);
    float cy = SDL_cosf(Info.vRotDeg[1] * fRad), sy = SDL_sinf(Info.vRotDeg[1] * fRad);
    float cz = SDL_cosf(Info.vRotDeg[2] * fRad), sz = SDL_sinf(Info.vRotDeg[2] * fRad);
    float s = Info.fScale;
    // Row-major object-to-root matrix matching Glacier's mload44 layout.
    pOut[0] = (cy * cz) * s;
    pOut[1] = (cy * sz) * s;
    pOut[2] = (-sy) * s;
    pOut[3] = 0.0f;
    pOut[4] = (sx * sy * cz - cx * sz) * s;
    pOut[5] = (sx * sy * sz + cx * cz) * s;
    pOut[6] = (sx * cy) * s;
    pOut[7] = 0.0f;
    pOut[8] = (cx * sy * cz + sx * sz) * s;
    pOut[9] = (cx * sy * sz - sx * cz) * s;
    pOut[10] = (cx * cy) * s;
    pOut[11] = 0.0f;
    pOut[12] = Info.vPos[0];
    pOut[13] = Info.vPos[1];
    pOut[14] = Info.vPos[2];
    pOut[15] = 1.0f;
}

static void Draw3DPrimitives(SDrawListSDL *pList, const float *pRootToClip);

void ModPropsDraw3D(SDrawListSDL *pList, const float *pRootToClip, float fFogScale, float fFogAdd)
{
    if (!pList || !pList->pGpu || !pRootToClip)
        return;
    SDL_GPUDevice *pDevice = pList->pGpu->pDevice;
    s_pGlbDevice = pDevice;

    for (int32 i = 0; i < s_lPropCount; i++) {
        SModPropRuntime &P = s_aProps[i];
        if (!P.bActive || P.bFailed)
            continue;
        if (!P.bBuilt) {
            size_t lSize = 0;
            void *pData = ModVfsReadFile(P.Info.szGlbPath, &lSize);
            if (!pData) {
                P.bFailed = true;
                continue;
            }
            SPrimDecodeMesh Dec;
            bool bOk = ModGlbParseMesh(static_cast<const uint8 *>(pData), lSize, 0, &Dec,
                P.Info.vBoundsMin, P.Info.vBoundsMax);
            SDL_free(pData);
            if (!bOk) {
                P.bFailed = true;
                continue;
            }
            SDrawVertexSDL *pVerts = static_cast<SDrawVertexSDL *>(SDL_malloc(Dec.Used.lNrVertices * sizeof(SDrawVertexSDL)));
            if (!pVerts) {
                ModGlbFreeMesh(&Dec);
                P.bFailed = true;
                continue;
            }
            for (uint32 v = 0; v < Dec.Used.lNrVertices; v++) {
                pVerts[v].Position[0] = Dec.pVertices[v].vPosition[0];
                pVerts[v].Position[1] = Dec.pVertices[v].vPosition[1];
                pVerts[v].Position[2] = Dec.pVertices[v].vPosition[2];
                pVerts[v].Position[3] = 1.0f;
                pVerts[v].UV[0] = Dec.pVertices[v].vUV[0];
                pVerts[v].UV[1] = Dec.pVertices[v].vUV[1];
                SDL_memcpy(pVerts[v].Color, Dec.pVertices[v].aColor, 4);
            }
            bool bUp = MeshQueueUpload(pList, SDL_GPU_BUFFERUSAGE_VERTEX, pVerts,
                           Dec.Used.lNrVertices * sizeof(SDrawVertexSDL), &P.pVertexBuffer) &&
                MeshQueueUpload(pList, SDL_GPU_BUFFERUSAGE_INDEX, Dec.pIndices,
                    Dec.Used.lNrIndices * sizeof(uint16), &P.pIndexBuffer);
            SDL_free(pVerts);
            const uint32 lNrIndices = Dec.Used.lNrIndices;
            ModGlbFreeMesh(&Dec);
            if (!bUp) {
                P.bFailed = true;
                continue;
            }
            P.lNrIndices = lNrIndices;
            P.pTexture = GetOrCacheGlbTexture(pDevice, P.Info.szGlbPath);
            P.bBuilt = true;
            SDL_Log("mod props: spawned '%s' (%s, %u indices, tex=%s)", P.Info.szId, P.Info.szGlbPath,
                P.lNrIndices, P.pTexture ? "yes" : "no");
        }
        if (!P.pVertexBuffer || !P.pIndexBuffer || !P.lNrIndices)
            continue;

        float ObjToRoot[16];
        BuildPropMatrix(P.Info, ObjToRoot);
        SDrawUniformsSDL Vertex;
        DrawUniformsDefault(&Vertex);
        mmmul44(Vertex.ObjectToClip, ObjToRoot, pRootToClip);
        Vertex.FogDepth[0] = fFogScale;
        Vertex.FogDepth[1] = fFogAdd;
        Vertex.ColorScale[0] = 1.0f;
        Vertex.ColorScale[1] = 1.0f;
        Vertex.ColorScale[2] = 1.0f;
        Vertex.ColorScale[3] = 1.0f;

        SGsStateSDL Gs;
        GsCalcMaterialState(&Gs, 0, 0, 0, 0, 0, true);
        Gs.bTextured = P.pTexture != 0;
        SDrawStateSDL State;
        SFragmentUniformsSDL Fragment;
        uint32 lFixAlpha = 0;
        GsToDrawState(&Gs, &State, &Fragment, &lFixAlpha);
        uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
        DrawListAddMesh(pList, &State, P.pTexture, DRAW_SAMPLER_LINEAR_REPEAT, lUniforms, lFixAlpha,
            P.pVertexBuffer, P.pIndexBuffer, true, 0, P.lNrIndices, 0);
    }

    Draw3DPrimitives(pList, pRootToClip);
}

bool ModPropsRaycast(const float *pOrigin, const float *pDir, float fMaxDist,
    float *pfOutDist, float *pOutNorm, char *pszOutId, size_t lIdSize)
{
    if (!pOrigin || !pDir || s_lPropCount == 0)
        return false;
    bool bHit = false;
    float fBest = fMaxDist;
    float vBestNorm[3] = { 0.0f, 1.0f, 0.0f };
    const char *pszBest = "";
    for (int32 i = 0; i < s_lPropCount; i++) {
        const SModPropRuntime &P = s_aProps[i];
        if (!P.bActive || !P.bBuilt)
            continue;
        float s = P.Info.fScale;
        float bMin[3] = {
            P.Info.vPos[0] + P.Info.vBoundsMin[0] * s,
            P.Info.vPos[1] + P.Info.vBoundsMin[1] * s,
            P.Info.vPos[2] + P.Info.vBoundsMin[2] * s
        };
        float bMax[3] = {
            P.Info.vPos[0] + P.Info.vBoundsMax[0] * s,
            P.Info.vPos[1] + P.Info.vBoundsMax[1] * s,
            P.Info.vPos[2] + P.Info.vBoundsMax[2] * s
        };
        float tMin = 0.0f, tMax = fBest;
        int lHitAxis = -1;
        float fHitSign = 1.0f;
        bool bMiss = false;
        for (int a = 0; a < 3; a++) {
            if (SDL_fabsf(pDir[a]) < 1e-6f) {
                if (pOrigin[a] < bMin[a] || pOrigin[a] > bMax[a]) {
                    bMiss = true;
                    break;
                }
            } else {
                float inv = 1.0f / pDir[a];
                float t1 = (bMin[a] - pOrigin[a]) * inv;
                float t2 = (bMax[a] - pOrigin[a]) * inv;
                float fSign = -1.0f;
                if (t1 > t2) {
                    float tmp = t1;
                    t1 = t2;
                    t2 = tmp;
                    fSign = 1.0f;
                }
                if (t1 > tMin) {
                    tMin = t1;
                    lHitAxis = a;
                    fHitSign = fSign;
                }
                if (t2 < tMax)
                    tMax = t2;
                if (tMin > tMax) {
                    bMiss = true;
                    break;
                }
            }
        }
        if (!bMiss && tMin >= 0.0f && tMin < fBest) {
            fBest = tMin;
            bHit = true;
            vBestNorm[0] = vBestNorm[1] = vBestNorm[2] = 0.0f;
            if (lHitAxis >= 0)
                vBestNorm[lHitAxis] = fHitSign;
            pszBest = P.Info.szId;
        }
    }
    if (bHit) {
        if (pfOutDist)
            *pfOutDist = fBest;
        if (pOutNorm)
            SDL_memcpy(pOutNorm, vBestNorm, 12);
        if (pszOutId && lIdSize)
            SDL_strlcpy(pszOutId, pszBest, lIdSize);
    }
    return bHit;
}

// --- Immediate-mode 3D Drawing & Articulated 3D Agent Avatars (#1, #6, #9) ---

namespace {

enum {
    MOD_3D_MAX_LINES = 2048,
    MOD_3D_MAX_TRIS = 4096
};

struct SMod3DVert {
    float x, y, z;
    uint8 r, g, b, a;
};

SMod3DVert s_aLinesDepth[MOD_3D_MAX_LINES * 2];
int32 s_lLinesDepthCount = 0;
SMod3DVert s_aLinesXray[MOD_3D_MAX_LINES * 2];
int32 s_lLinesXrayCount = 0;
SMod3DVert s_aTrisDepth[MOD_3D_MAX_TRIS * 3];
int32 s_lTrisDepthCount = 0;
SMod3DVert s_aTrisXray[MOD_3D_MAX_TRIS * 3];
int32 s_lTrisXrayCount = 0;

void UnpackRgb(uint32 lRgb, float fAlpha, uint8 *pOut)
{
    // PS2/Open Blood Money color convention: 0x80 = full brightness, alpha 0x80 = opaque.
    pOut[0] = static_cast<uint8>(((lRgb >> 16) & 0xff) >> 1);
    pOut[1] = static_cast<uint8>(((lRgb >> 8) & 0xff) >> 1);
    pOut[2] = static_cast<uint8>((lRgb & 0xff) >> 1);
    pOut[3] = static_cast<uint8>(SDL_clamp(fAlpha, 0.0f, 1.0f) * 128.0f);
}

void PushTri3D(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2,
    const uint8 c[4], bool bXray)
{
    SMod3DVert *pBuf = bXray ? s_aTrisXray : s_aTrisDepth;
    int32 &lCount = bXray ? s_lTrisXrayCount : s_lTrisDepthCount;
    if (lCount >= MOD_3D_MAX_TRIS)
        return;
    SMod3DVert *p = &pBuf[lCount * 3];
    p[0] = { x0, y0, z0, c[0], c[1], c[2], c[3] };
    p[1] = { x1, y1, z1, c[0], c[1], c[2], c[3] };
    p[2] = { x2, y2, z2, c[0], c[1], c[2], c[3] };
    lCount++;
}

void PushSolidBox3D(float cx, float cy, float cz, float hx, float hy, float hz, float fYawRad, uint32 lRgb, float fAlpha, bool bXray)
{
    uint8 c[4];
    UnpackRgb(lRgb, fAlpha, c);
    float cs = SDL_cosf(fYawRad), sn = SDL_sinf(fYawRad);
    float corners[8][3];
    const float sx[8] = { -1, 1, 1, -1, -1, 1, 1, -1 };
    const float sy[8] = { -1, -1, 1, 1, -1, -1, 1, 1 };
    const float sz[8] = { -1, -1, -1, -1, 1, 1, 1, 1 };
    for (int i = 0; i < 8; i++) {
        float lx = sx[i] * hx;
        float ly = sy[i] * hy;
        float lz = sz[i] * hz;
        corners[i][0] = cx + lx * cs - lz * sn;
        corners[i][1] = cy + ly;
        corners[i][2] = cz + lx * sn + lz * cs;
    }
    static const int faces[12][3] = {
        { 0, 1, 2 }, { 0, 2, 3 }, { 5, 4, 7 }, { 5, 7, 6 },
        { 4, 0, 3 }, { 4, 3, 7 }, { 1, 5, 6 }, { 1, 6, 2 },
        { 3, 2, 6 }, { 3, 6, 7 }, { 4, 5, 1 }, { 4, 1, 0 }
    };
    for (int f = 0; f < 12; f++) {
        uint8 cf[4] = { c[0], c[1], c[2], c[3] };
        // Subtle directional shading per face so 3D shapes read clearly.
        float fShade = (f >= 8 && f <= 9) ? 1.0f : (f >= 10 ? 0.55f : ((f & 2) ? 0.85f : 0.72f));
        cf[0] = static_cast<uint8>(c[0] * fShade);
        cf[1] = static_cast<uint8>(c[1] * fShade);
        cf[2] = static_cast<uint8>(c[2] * fShade);
        const float *a = corners[faces[f][0]];
        const float *b = corners[faces[f][1]];
        const float *d = corners[faces[f][2]];
        PushTri3D(a[0], a[1], a[2], b[0], b[1], b[2], d[0], d[1], d[2], cf, bXray);
    }
}

void Flush3DBatch(SDrawListSDL *pList, const float *pRootToClip, const SMod3DVert *pVerts, int32 lVertCount,
    bool bLines, bool bXray)
{
    if (lVertCount <= 0)
        return;
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    SDL_memcpy(Vertex.ObjectToClip, pRootToClip, 64);
    Vertex.ColorScale[0] = Vertex.ColorScale[1] = Vertex.ColorScale[2] = Vertex.ColorScale[3] = 1.0f;
    SFragmentUniformsSDL Fragment;
    SDL_zero(Fragment);
    Fragment.Modulate[0] = Fragment.Modulate[1] = Fragment.Modulate[2] = Fragment.Modulate[3] = 1.0f;

    SDrawStateSDL State;
    DrawStateOpaque(&State);
    State.bBlend = 1;
    State.lBlendA = GS_BLEND_SOURCE;
    State.lBlendB = GS_BLEND_DEST;
    State.lBlendC = GS_BLEND_SOURCE_ALPHA;
    State.lBlendD = GS_BLEND_DEST;
    State.lDepthTest = bXray ? DRAW_DEPTH_ALWAYS : DRAW_DEPTH_GEQUAL;
    State.bDepthWrite = bXray ? 0 : (bLines ? 0 : 1);
    State.lPrimitive = bLines ? DRAW_LINES : DRAW_TRIANGLES;
    State.lCull = DRAW_CULL_NONE;

    uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    SDrawVertexSDL *pDst = DrawListAddVertices(pList, &State, 0, DRAW_SAMPLER_POINT_CLAMP, lUniforms, 0,
        static_cast<uint32>(lVertCount));
    if (!pDst)
        return;
    for (int32 i = 0; i < lVertCount; i++) {
        pDst[i].Position[0] = pVerts[i].x;
        pDst[i].Position[1] = pVerts[i].y;
        pDst[i].Position[2] = pVerts[i].z;
        pDst[i].Position[3] = 1.0f;
        pDst[i].UV[0] = 0.0f;
        pDst[i].UV[1] = 0.0f;
        pDst[i].Color[0] = pVerts[i].r;
        pDst[i].Color[1] = pVerts[i].g;
        pDst[i].Color[2] = pVerts[i].b;
        pDst[i].Color[3] = pVerts[i].a;
    }
}

} // namespace

static void Draw3DPrimitives(SDrawListSDL *pList, const float *pRootToClip)
{
    Flush3DBatch(pList, pRootToClip, s_aTrisDepth, s_lTrisDepthCount * 3, false, false);
    Flush3DBatch(pList, pRootToClip, s_aLinesDepth, s_lLinesDepthCount * 2, true, false);
    Flush3DBatch(pList, pRootToClip, s_aTrisXray, s_lTrisXrayCount * 3, false, true);
    Flush3DBatch(pList, pRootToClip, s_aLinesXray, s_lLinesXrayCount * 2, true, true);
}

void ModDraw3DClear()
{
    s_lLinesDepthCount = 0;
    s_lLinesXrayCount = 0;
    s_lTrisDepthCount = 0;
    s_lTrisXrayCount = 0;
}

void ModDraw3DLine(float x1, float y1, float z1, float x2, float y2, float z2, uint32 lRgb, float fAlpha, bool bXray)
{
    SMod3DVert *pBuf = bXray ? s_aLinesXray : s_aLinesDepth;
    int32 &lCount = bXray ? s_lLinesXrayCount : s_lLinesDepthCount;
    if (lCount >= MOD_3D_MAX_LINES)
        return;
    uint8 c[4];
    UnpackRgb(lRgb, fAlpha, c);
    pBuf[lCount * 2 + 0] = { x1, y1, z1, c[0], c[1], c[2], c[3] };
    pBuf[lCount * 2 + 1] = { x2, y2, z2, c[0], c[1], c[2], c[3] };
    lCount++;
}

void ModDraw3DBox(float cx, float cy, float cz, float hx, float hy, float hz, uint32 lRgb, float fAlpha, bool bXray)
{
    PushSolidBox3D(cx, cy, cz, hx, hy, hz, 0.0f, lRgb, fAlpha, bXray);
}

void ModDraw3DSphere(float cx, float cy, float cz, float fRadius, uint32 lRgb, float fAlpha, bool bXray)
{
    // Octahedral/lat-lon 3D sphere (12 segments x 6 rings).
    uint8 c[4];
    UnpackRgb(lRgb, fAlpha, c);
    const int lSegs = 12, lRings = 6;
    for (int r = 0; r < lRings; r++) {
        float phi0 = (static_cast<float>(r) / lRings - 0.5f) * 3.14159265f;
        float phi1 = (static_cast<float>(r + 1) / lRings - 0.5f) * 3.14159265f;
        float y0 = SDL_sinf(phi0) * fRadius, rad0 = SDL_cosf(phi0) * fRadius;
        float y1 = SDL_sinf(phi1) * fRadius, rad1 = SDL_cosf(phi1) * fRadius;
        for (int s = 0; s < lSegs; s++) {
            float th0 = (static_cast<float>(s) / lSegs) * 6.2831853f;
            float th1 = (static_cast<float>(s + 1) / lSegs) * 6.2831853f;
            float c0 = SDL_cosf(th0), s0 = SDL_sinf(th0);
            float c1 = SDL_cosf(th1), s1 = SDL_sinf(th1);
            PushTri3D(cx + c0 * rad0, cy + y0, cz + s0 * rad0,
                cx + c1 * rad0, cy + y0, cz + s1 * rad0,
                cx + c1 * rad1, cy + y1, cz + s1 * rad1, c, bXray);
            PushTri3D(cx + c0 * rad0, cy + y0, cz + s0 * rad0,
                cx + c1 * rad1, cy + y1, cz + s1 * rad1,
                cx + c0 * rad1, cy + y1, cz + s0 * rad1, c, bXray);
        }
    }
}

void ModDraw3DCircle(float cx, float cy, float cz, float fRadius, uint32 lRgb, float fAlpha, bool bXray)
{
    const int lSegs = 28;
    for (int i = 0; i < lSegs; i++) {
        float a0 = (static_cast<float>(i) / lSegs) * 6.2831853f;
        float a1 = (static_cast<float>(i + 1) / lSegs) * 6.2831853f;
        ModDraw3DLine(cx + SDL_cosf(a0) * fRadius, cy, cz + SDL_sinf(a0) * fRadius,
            cx + SDL_cosf(a1) * fRadius, cy, cz + SDL_sinf(a1) * fRadius,
            lRgb, fAlpha, bXray);
    }
}

void ModDraw3DCone(float ox, float oy, float oz, float dx, float dy, float dz, float fLength, float fHalfAngleDeg, uint32 lRgb, float fAlpha, bool bXray)
{
    // Ground-projected stealth vision cone (semi-transparent fan + crisp outer rim lines).
    float fLenXZ = SDL_sqrtf(dx * dx + dz * dz);
    float fBaseAngle = fLenXZ > 0.001f ? SDL_atan2f(dz, dx) : 0.0f;
    float fHalfRad = fHalfAngleDeg * (3.14159265f / 180.0f);
    uint8 c[4];
    UnpackRgb(lRgb, fAlpha * 0.45f, c);
    const int lSegs = 12;
    float prevX = ox, prevZ = oz;
    for (int i = 0; i <= lSegs; i++) {
        float t = -1.0f + 2.0f * (static_cast<float>(i) / lSegs);
        float a = fBaseAngle + t * fHalfRad;
        float px = ox + SDL_cosf(a) * fLength;
        float pz = oz + SDL_sinf(a) * fLength;
        float py = oy + dy * fLength;
        if (i > 0) {
            PushTri3D(ox, oy, oz, prevX, py, prevZ, px, py, pz, c, bXray);
            ModDraw3DLine(prevX, py + 1.0f, prevZ, px, py + 1.0f, pz, lRgb, SDL_min(1.0f, fAlpha * 1.4f), bXray);
        }
        if (i == 0 || i == lSegs)
            ModDraw3DLine(ox, oy + 1.0f, oz, px, py + 1.0f, pz, lRgb, SDL_min(1.0f, fAlpha * 1.4f), bXray);
        prevX = px;
        prevZ = pz;
    }
}

void ModDraw3DAvatar(float x, float y, float z, float fYawRad, float fStridePhase, uint32 lSuitRgb, uint32 lTieRgb, bool bHoldingGun)
{
    // Articulated 3D Agent 47 / Agent 17 humanoid (175 cm tall) with walking stride & optional Silverballer.
    float cs = SDL_cosf(fYawRad), sn = SDL_sinf(fYawRad);
    float fSwing = SDL_sinf(fStridePhase) * 14.0f;
    auto PlacePart = [&](float lx, float ly, float lz, float hx, float hy, float hz, uint32 rgb) {
        float wx = x + lx * cs - lz * sn;
        float wy = y + ly;
        float wz = z + lx * sn + lz * cs;
        PushSolidBox3D(wx, wy, wz, hx, hy, hz, fYawRad, rgb, 0.92f, false);
    };
    // Legs
    PlacePart(-10.0f, 42.0f, fSwing, 7.5f, 42.0f, 8.5f, lSuitRgb);
    PlacePart(10.0f, 42.0f, -fSwing, 7.5f, 42.0f, 8.5f, lSuitRgb);
    // Torso (suit jacket) + crisp white shirt collar + signature tie
    PlacePart(0.0f, 114.0f, 0.0f, 20.0f, 32.0f, 12.0f, lSuitRgb);
    PlacePart(0.0f, 128.0f, 11.5f, 7.5f, 12.0f, 2.0f, 0xe8e8e8);
    PlacePart(0.0f, 118.0f, 12.8f, 3.0f, 18.0f, 1.5f, lTieRgb);
    // Arms (right arm extended forward when holding gun)
    PlacePart(-26.0f, 110.0f, -fSwing * 0.7f, 6.0f, 28.0f, 6.5f, lSuitRgb);
    if (bHoldingGun) {
        PlacePart(22.0f, 126.0f, 18.0f, 5.5f, 5.5f, 22.0f, lSuitRgb);
        PlacePart(22.0f, 128.0f, 43.0f, 2.5f, 4.0f, 12.0f, 0xc8d0d8); // Silverballer
    } else {
        PlacePart(26.0f, 110.0f, fSwing * 0.7f, 6.0f, 28.0f, 6.5f, lSuitRgb);
    }
    // Head
    PlacePart(0.0f, 160.0f, 0.0f, 11.0f, 13.0f, 11.5f, 0xd8b094);
}

bool ModPropsResolveCollision(float *pPos, float fRadius)
{
    if (!pPos || s_lPropCount == 0)
        return false;
    bool bPushed = false;
    for (int32 i = 0; i < s_lPropCount; i++) {
        const SModPropRuntime &P = s_aProps[i];
        if (!P.bActive || !P.bBuilt || !P.Info.bSolid)
            continue;
        float s = P.Info.fScale;
        float minX = P.Info.vPos[0] + P.Info.vBoundsMin[0] * s - fRadius;
        float maxX = P.Info.vPos[0] + P.Info.vBoundsMax[0] * s + fRadius;
        float minY = P.Info.vPos[1] + P.Info.vBoundsMin[1] * s - 20.0f;
        float maxY = P.Info.vPos[1] + P.Info.vBoundsMax[1] * s + 180.0f;
        float minZ = P.Info.vPos[2] + P.Info.vBoundsMin[2] * s - fRadius;
        float maxZ = P.Info.vPos[2] + P.Info.vBoundsMax[2] * s + fRadius;
        if (pPos[0] > minX && pPos[0] < maxX && pPos[1] > minY && pPos[1] < maxY && pPos[2] > minZ && pPos[2] < maxZ) {
            float dLeft = pPos[0] - minX;
            float dRight = maxX - pPos[0];
            float dBack = pPos[2] - minZ;
            float dFront = maxZ - pPos[2];
            float dMin = dLeft;
            int lAxis = 0;
            if (dRight < dMin) {
                dMin = dRight;
                lAxis = 1;
            }
            if (dBack < dMin) {
                dMin = dBack;
                lAxis = 2;
            }
            if (dFront < dMin) {
                dMin = dFront;
                lAxis = 3;
            }
            if (lAxis == 0)
                pPos[0] = minX;
            else if (lAxis == 1)
                pPos[0] = maxX;
            else if (lAxis == 2)
                pPos[2] = minZ;
            else
                pPos[2] = maxZ;
            bPushed = true;
        }
    }
    return bPushed;
}
