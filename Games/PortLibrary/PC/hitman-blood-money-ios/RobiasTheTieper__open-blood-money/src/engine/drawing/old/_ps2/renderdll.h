#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_RENDERDLL_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_RENDERDLL_H

#include "openblood/engine_types.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/old/_ps2/MagicMemSave.h"

class ZRenderPS2;
class ZTextureBase;

class ZRenderDll : public ZRenderBaseDll {
public:
    ZRenderDll();
    virtual ~ZRenderDll();
    virtual void Init();
    virtual void End();
    virtual void PushScene(const char *pszName);
    virtual void PopScene();
    virtual void ParseOptions();
    virtual void *PackPrimBuffer(uint32 *pAvailSize, char *pPackBuffer, uint32 lPackBufferSize);
    virtual void RestorePrimBuffer(char *pPackBuffer);
    virtual ZRender *SetupWindow(void *Parent);
    virtual void InitPrimPack();
    virtual void CreatePrimControl();
    virtual void InstallPrimBuffer(void *pPrimBuffer, uint32 lAllocatedPrimBufferSize);
    virtual void SetGlobalMessage(GLOBALMESSAGECALLBACK CallBack, void *pData);
    virtual void InitTexturePack();
    virtual uint32 CompactTextureBuffer(void *pTextureBuffer, uint32 lTextureBufferSize);
    virtual void InstallTextureBuffer(void *pTextureBuffer, uint32 lAllocatedTextureBufferSize);
    virtual void FreeTextureData(uint32 lTextureId);
    virtual ZTextureBase *GetTexture(uint32 lTextureId);
    virtual void SetTextureLevel(const int32 lSceneDepth);
    virtual void SetTexture(ZTextureBase *pTexture, uint32 lTextureId);
    virtual void LoadTextures(REF *pTexturesRemap);
    virtual void InitCollision();

    void ParseConfiguration();

    ZTextureBase *m_pTextures[2048]; // 0xc0
    char *m_pRemTextureBufferEnd; // 0x20c0
    char *m_pRemTextureBuffer; // 0x20c4
    ZRenderPS2 *m_pRender; // 0x20c8
    CMagicMemSave m_MagicMemSave; // 0x20cc
    unsigned char unknown_20d8[0x8];
};

typedef char check_zrenderdll_size[(sizeof(ZRenderDll) == 0x20e0) ? 1 : -1];

#endif
