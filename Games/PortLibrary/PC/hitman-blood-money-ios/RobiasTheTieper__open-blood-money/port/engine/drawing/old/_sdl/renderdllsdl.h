#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_RENDERDLLSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_RENDERDLLSDL_H

#include "engine/drawing/renderbase.h"
#include "hitman3/hitman3/_ps2/startup.h"

enum {
    RENDER_MAX_TEXTURES = 2048
};

struct STextureBufferHeaderPS2 {
    uint32 lTextureOffsets;
    uint32 lHandleTableOffset;
    uint32 lUsedSize;
    uint32 lNumHandles;
};

struct STextureRecordPS2 {
    uint16 usSize[2];
    float fOffset[2];
    float fMoveSpeed[2];
    char szName[24];
    uint32 lUserData;
    uint32 lAnimData;
    uint32 lFormat;
    uint32 lDataSize;
    float fScaleFactor;
    uint16 lTextureId;
    uint16 lDrawEntryId;
    uint32 lFlags;
    uint32 lOffsetPaletteData;
    uint32 lOffsetTextureData;
    uint32 lMaterialDescription;
    uint8 lMipLevels;
    uint8 lPad[3];
    uint32 lPad2[2];
};

struct SDL_GPUTexture;

struct ZTextureSDL : public ZTexturePS2 {
    ZTextureSDL();
    void Load(const STextureRecordPS2 *pRecord, char *pBuffer);

    const STextureRecordPS2 *m_pRecord;
    const char *m_pBuffer;
    SDL_GPUTexture *m_pGpuTexture;
    uint8 m_lGpuState;
    bool m_bGpuLinear;
};

struct SHandleTableEntry;

static const uint32 TEXTURES_TO_FREE_MAX = 1024;

class ZRenderSDL;

class ZRenderDllSDL : public ZRenderBaseDll {
public:
    ZRenderDllSDL();
    virtual ~ZRenderDllSDL();
    virtual void Init();
    virtual void PushScene(const char *pszName);
    virtual void PopScene();
    virtual ZRender *SetupWindow(void *Parent);
    virtual void InitPrimPack();
    virtual void CreatePrimControl();
    virtual void InstallPrimBuffer(void *pPrimBuffer, uint32 lPrimBufferSize);
    virtual void InitTexturePack();
    virtual uint32 CompactTextureBuffer(void *pTextureBuffer, uint32 lTextureBufferSize);
    virtual void FreeTextureData(uint32 lTextureId);
    virtual void InstallTextureBuffer(void *pTextureBuffer, uint32 lTextureBufferSize);
    virtual ZTextureBase *GetTexture(uint32 lTextureId);

    void SetTexture(ZTextureBase *pTexture, uint32 lTextureId);
    void ReleaseInstalledTextures();
    void ReleaseFreedTextures(char *pBuffer, SHandleTableEntry *pHandles, uint32 *pTextureHandles, uint32 lNrTextures);

    ZTextureBase *m_apTextures[RENDER_MAX_TEXTURES];
    uint32 m_alTexturesToFree[TEXTURES_TO_FREE_MAX];
    uint32 m_lTexturesToFreeCount;
    ZTextureSDL *m_pInstalledTextures;
    uint32 m_lNrInstalledTextures;
    ZRenderSDL *m_pRender;
};

#endif
