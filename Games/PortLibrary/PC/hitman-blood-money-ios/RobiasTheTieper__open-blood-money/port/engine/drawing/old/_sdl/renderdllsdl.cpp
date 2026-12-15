#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/old/_sdl/texturecachesdl.h"
#include "engine/drawing/old/_sdl/texturepacksdl.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "hitman3/gui/_sdl/menumousesdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/old/_sdl/skinmeshsdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/debugbreak.h"
#include "openblood/crt.h"

// Cloth and decals rewrite strips after the renderer has decoded them.
class ZPrimControlSDL : public ZPrimControlPS2 {
public:
    ZPrimControlSDL() : ZPrimControlPS2(false) {}
    void SetPrimExtraData(uint32 prim, uint32 flag, const void *data, uint32 count) override
    {
        // The PS2 writes only plain strips. The PC data's bump-mapped cloth
        // (47's tie) is converted to dot3 strips (pcprims.cpp), whose record
        // starts with the same fields (SPrimStripsDot3PS2), so the cloth's
        // vertices and normals are written as for plain strips; skipped, the
        // tie stayed in the pose it was first drawn in.
        SPrimStripsPS2 *pStrips = static_cast<SPrimStripsPS2 *>(const_cast<void *>(GetPrimData(prim)));
        const bool bDot3 = pStrips && pStrips->lType == PRIMTYPE_STRIPS_DOT3;
        if (bDot3)
            pStrips->lType = PRIMTYPE_STRIPS;
        ZPrimControlPS2::SetPrimExtraData(prim, flag, data, count);
        if (bDot3)
            pStrips->lType = PRIMTYPE_STRIPS_DOT3;
        MeshChanged(static_cast<const SPrims *>(GetPrimData(prim)));
    }
    void SetActiveNrTriangles(uint32 prim, uint32 count) override
    {
        ZPrimControlPS2::SetActiveNrTriangles(prim, count);
        MeshChanged(static_cast<const SPrims *>(GetPrimData(prim)));
    }
};

static uint32 TextureSlot(uint32 lTextureId)
{
    return lTextureId >= RENDER_MAX_TEXTURES ? lTextureId - RENDER_MAX_TEXTURES : lTextureId;
}

ZTextureSDL::ZTextureSDL()
{
    m_pRecord = 0;
    m_pBuffer = 0;
    m_pGpuTexture = 0;
    m_lGpuState = TEXTURE_STATE_NONE;
    m_bGpuLinear = true;
}

void ZTextureSDL::Load(const STextureRecordPS2 *pRecord, char *pBuffer)
{
    m_pRecord = pRecord;
    m_pBuffer = pBuffer;
    m_usSize[0] = pRecord->usSize[0];
    m_usSize[1] = pRecord->usSize[1];
    m_fOffset[0] = pRecord->fOffset[0];
    m_fOffset[1] = pRecord->fOffset[1];
    m_fMoveSpeed[0] = pRecord->fMoveSpeed[0];
    m_fMoveSpeed[1] = pRecord->fMoveSpeed[1];
    memcpy(m_szName, pRecord->szName, sizeof(m_szName));
    m_pUserData = pRecord->lUserData ? pBuffer + pRecord->lUserData : 0;
    m_pAnimData = pRecord->lAnimData ? reinterpret_cast<uint32 *>(pBuffer + pRecord->lAnimData) : 0;
    m_Format = static_cast<ZPFORMAT>(pRecord->lFormat);
    m_dwDataSize = pRecord->lDataSize;
    m_fScaleFactor = pRecord->fScaleFactor;
    m_lTextureId = pRecord->lTextureId;
    m_lDrawEntryId = pRecord->lDrawEntryId;
    m_lNrColors = pRecord->lFlags & 0x1fff;
    m_bIsNormalMap = (pRecord->lFlags >> 13) & 1;
    m_L = (pRecord->lFlags >> 14) & 3;
    m_K = (pRecord->lFlags >> 16) & 0xfff;
    m_MMag = (pRecord->lFlags >> 28) & 1;
    m_MMin = (pRecord->lFlags >> 29) & 7;
    m_lOffsetPaletteData = pRecord->lOffsetPaletteData;
    m_lOffsetTextureData = pRecord->lOffsetTextureData;
    m_lMaterialDescription = pRecord->lMaterialDescription;
    m_lMipLevels = pRecord->lMipLevels;
}

ZRenderDllSDL::ZRenderDllSDL()
{
    SetPopSceneFade(1.0f, 0);
    m_pTexCon = 0;
    m_pRender = 0;
    m_pInstalledTextures = 0;
    m_lNrInstalledTextures = 0;
    m_lTexturesToFreeCount = 0;
    memset(m_apTextures, 0, sizeof(m_apTextures));
}

ZRenderDllSDL::~ZRenderDllSDL()
{
    ReleaseInstalledTextures();
    delete m_pRender;
}

void ZRenderDllSDL::ReleaseInstalledTextures()
{
    // The streaming threads read the textures' records and buffer.
    TextureStreamCancel();
    TextureCacheEndScene();
    SDL_GPUDevice *pDevice = RenderDeviceSDL();
    for (uint32 i = 0; i != m_lNrInstalledTextures; i++)
        TextureRelease(pDevice, &m_pInstalledTextures[i]);
    for (uint32 i = 0; i != RENDER_MAX_TEXTURES; i++) {
        ZTextureSDL *pTexture = static_cast<ZTextureSDL *>(m_apTextures[i]);
        if (pTexture >= m_pInstalledTextures && pTexture < m_pInstalledTextures + m_lNrInstalledTextures)
            m_apTextures[i] = 0;
    }
    delete[] m_pInstalledTextures;
    m_pInstalledTextures = 0;
    m_lNrInstalledTextures = 0;
}

void ZRenderDllSDL::PushScene(const char *pszName)
{
    MenuMouseSceneUnload();
    TouchControlsSceneUnload();
    ZRenderBaseDll::PushScene(pszName);
}

void ZRenderDllSDL::PopScene()
{
    // The scene's texture buffer may be freed with it.
    TextureStreamCancel();
    TextureCacheEndScene();
    MenuMouseSceneUnload();
    TouchControlsSceneUnload();
    ModRuntimeSceneUnload();
    ZRenderBaseDll::PopScene();
}

void ZRenderDllSDL::Init()
{
    ZRenderBaseDll::Init();
    m_pRender = new ZRenderSDL;
    m_pRender->Init();
}

ZRender *ZRenderDllSDL::SetupWindow(void *)
{
    return m_pRender;
}

void ZRenderDllSDL::InitPrimPack()
{
    ZDebugBreak();
}

void ZRenderDllSDL::CreatePrimControl()
{
    if (!m_pPrimControl)
        m_pPrimControl = new ZPrimControlSDL;
}

void ZRenderDllSDL::InstallPrimBuffer(void *pPrimBuffer, uint32 lPrimBufferSize)
{
    CreatePrimControl();
    MeshCacheClear(RenderDeviceSDL());
    SkinMeshCacheClear();
    ZRenderBaseDll::InstallPrimBuffer(pPrimBuffer, lPrimBufferSize);
}

void ZRenderDllSDL::InitTexturePack()
{
    ZDebugBreak();
}

void ZRenderDllSDL::FreeTextureData(uint32 lTextureId)
{
    if (lTextureId)
        m_alTexturesToFree[m_lTexturesToFreeCount++] = lTextureId;
}

static STextureRecordPS2 *TextureRecord(char *pBuffer, const SHandleTableEntry *pHandles, uint32 lHandle)
{
    return reinterpret_cast<STextureRecordPS2 *>(pBuffer + pHandles[lHandle].lOffset);
}

static void ReleaseTextureHandles(SHandleTableEntry *pHandles, char *pBuffer, const STextureRecordPS2 *pRecord)
{
    if (pRecord->lOffsetPaletteData)
        pHandles[pRecord->lOffsetPaletteData].lRefCount--;
    if (pRecord->lOffsetTextureData)
        pHandles[pRecord->lOffsetTextureData].lRefCount--;
    if (!pRecord->lAnimData)
        return;
    SHandleTableEntry &AnimHandle = pHandles[pRecord->lAnimData];
    AnimHandle.lRefCount--;
    if (AnimHandle.lRefCount)
        return;
    const uint32 *pAnimFrames = reinterpret_cast<const uint32 *>(pBuffer + AnimHandle.lOffset);
    uint32 lFrameCount = *pAnimFrames++;
    for (uint32 i = 0; i < lFrameCount; i++)
        pHandles[pAnimFrames[i]].lRefCount--;
}

void ZRenderDllSDL::ReleaseFreedTextures(char *pBuffer, SHandleTableEntry *pHandles, uint32 *pTextureHandles, uint32 lNrTextures)
{
    uint32 *pTextureIdToIndex = new uint32[RENDER_MAX_TEXTURES];
    memset(pTextureIdToIndex, 0, RENDER_MAX_TEXTURES * sizeof(uint32));
    for (uint32 i = 0; i != lNrTextures; i++)
        pTextureIdToIndex[TextureRecord(pBuffer, pHandles, pTextureHandles[i])->lTextureId] = i;
    for (uint32 i = 0; i < m_lTexturesToFreeCount; i++) {
        uint32 lHandle = pTextureHandles[pTextureIdToIndex[m_alTexturesToFree[i]]];
        pHandles[lHandle].lRefCount--;
        ReleaseTextureHandles(pHandles, pBuffer, TextureRecord(pBuffer, pHandles, lHandle));
    }
    for (uint32 i = 0; i != lNrTextures; i++) {
        if (pHandles[pTextureHandles[i]].lRefCount == 0)
            pTextureHandles[i] = 0;
    }
    delete[] pTextureIdToIndex;
}

uint32 ZRenderDllSDL::CompactTextureBuffer(void *pTextureBuffer, uint32)
{
    char *pBuffer = static_cast<char *>(pTextureBuffer);
    STextureBufferHeaderPS2 *pHeader = reinterpret_cast<STextureBufferHeaderPS2 *>(pBuffer);
    SHandleTableEntry *pHandles = reinterpret_cast<SHandleTableEntry *>(pBuffer + pHeader->lHandleTableOffset);
    uint32 *pTextureList = reinterpret_cast<uint32 *>(pBuffer + pHandles[pHeader->lTextureOffsets].lOffset);
    if (m_lTexturesToFreeCount)
        ReleaseFreedTextures(pBuffer, pHandles, pTextureList + 1, pTextureList[0]);
    uint32 lUsedSize = 0;
    for (uint32 i = 0; i < pHeader->lNumHandles; i++) {
        if (!pHandles[i].lRefCount)
            continue;
        memmove(pBuffer + lUsedSize, pBuffer + pHandles[i].lOffset, pHandles[i].lSize);
        pHandles[i].lOffset = lUsedSize;
        lUsedSize += pHandles[i].lSize;
    }
    pTextureList = reinterpret_cast<uint32 *>(pBuffer + pHandles[pHeader->lTextureOffsets].lOffset);
    uint32 lNrTextures = pTextureList[0];
    uint32 *pTextureOffsets = pTextureList + 1;
    for (uint32 i = 0; i != lNrTextures; i++) {
        if (!pTextureOffsets[i])
            continue;
        pTextureOffsets[i] = pHandles[pTextureOffsets[i]].lOffset;
        STextureRecordPS2 *pRecord = reinterpret_cast<STextureRecordPS2 *>(pBuffer + pTextureOffsets[i]);
        if (pRecord->lUserData)
            pRecord->lUserData = pHandles[pRecord->lUserData].lOffset;
        if (pRecord->lOffsetPaletteData)
            pRecord->lOffsetPaletteData = pHandles[pRecord->lOffsetPaletteData].lOffset;
        if (pRecord->lOffsetTextureData)
            pRecord->lOffsetTextureData = pHandles[pRecord->lOffsetTextureData].lOffset;
        if (pRecord->lAnimData)
            pRecord->lAnimData = pHandles[pRecord->lAnimData].lOffset;
    }
    pHeader->lTextureOffsets = pHandles[pHeader->lTextureOffsets].lOffset;
    pHeader->lUsedSize = lUsedSize;
    m_lTexturesToFreeCount = 0;
    return lUsedSize;
}

void ZRenderDllSDL::InstallTextureBuffer(void *pTextureBuffer, uint32 lTextureBufferSize)
{
    // The base frees the old buffer, which the streaming and cache threads read.
    TextureStreamCancel();
    TextureCacheEndScene();
    ZRenderBaseDll::InstallTextureBuffer(pTextureBuffer, lTextureBufferSize);
    ReleaseInstalledTextures();
    // The buffer is the scene's .TEX (ZEngineDataBase::GetTextureData), so
    // the scene's name keys its replacement textures.
    TexturePackBeginScene(g_pEngineData ? g_pEngineData->GetSceneName() : 0);
    char *pBuffer = m_pTextureBuffer;
    const STextureBufferHeaderPS2 *pHeader = reinterpret_cast<const STextureBufferHeaderPS2 *>(pBuffer);
    const uint32 *pTextureOffsets = reinterpret_cast<const uint32 *>(pBuffer + pHeader->lTextureOffsets);
    uint32 lNrTextures = *pTextureOffsets++;
    if (!lNrTextures)
        return;
    m_pInstalledTextures = new ZTextureSDL[lNrTextures];
    m_lNrInstalledTextures = lNrTextures;
    for (uint32 i = 0; i != lNrTextures; i++) {
        if (!pTextureOffsets[i])
            continue;
        ZTextureSDL *pTexture = &m_pInstalledTextures[i];
        pTexture->Load(reinterpret_cast<const STextureRecordPS2 *>(pBuffer + pTextureOffsets[i]), pBuffer);
        SetTexture(pTexture, pTexture->GetTextureId());
    }
    TextureCacheBeginScene(RenderDeviceSDL(), g_pEngineData ? g_pEngineData->GetSceneName() : 0, m_pTextureBuffer,
        static_cast<uint32>(m_pCurrentTextureBuffer - m_pTextureBuffer), m_pInstalledTextures, lNrTextures);
}

void ZRenderDllSDL::SetTexture(ZTextureBase *pTexture, uint32 lTextureId)
{
    m_apTextures[TextureSlot(lTextureId)] = pTexture;
}

ZTextureBase *ZRenderDllSDL::GetTexture(uint32 lTextureId)
{
    if (!m_pTextureBuffer)
        ZDebugBreak();
    if (!lTextureId)
        return 0;
    uint32 lSlot = TextureSlot(lTextureId);
    if (lSlot >= RENDER_MAX_TEXTURES)
        return 0;
    return m_apTextures[lSlot];
}
