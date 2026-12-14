#include "engine/drawing/old/_ps2/renderdll.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/system/debugbreak.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/system/sysinterface.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "openblood/crt.h"

extern "C" int sceGsSyncPath(int lMode, uint32 lTimeout);
extern "C" int sceGsSyncV(int lMode);
extern "C" void FlushCache(int lMode);

uint32 g_lTextureToFreeCount = 0;
uint32 g_lTextureToFreeList[1024];
volatile bool g_bCDError = false;

// 0x00290660: ZRenderDll::ZRenderDll (100 bytes)
ZRenderDll::ZRenderDll() {
    SetPopSceneFade(1.0f, 0);
    m_pTexCon = 0;
    m_pRender = 0;
    memset(m_pTextures, 0, sizeof(m_pTextures));
}

// 0x002906c4: ZRenderDll::~ZRenderDll (36 bytes)
ZRenderDll::~ZRenderDll() {}

// 0x002906e8: ZRenderDll::~ZRenderDll (52 bytes)

// 0x0029071c: ZRenderDll::CreatePrimControl (80 bytes)
void ZRenderDll::CreatePrimControl() {
    if (!m_pPrimControl) {
        m_pPrimControl = new ZPrimControlPS2(false);
    }
}

// 0x0029076c: ZRenderDll::Init (96 bytes)
void ZRenderDll::Init() {
    ZRenderBaseDll::Init();
    ZRenderPS2 *pRender = new ZRenderPS2(0, 0);
    pRender->MakeMe(0);
    m_pRender = pRender;
}

// 0x002907cc: ZRenderDll::ParseConfiguration (24 bytes)
void ZRenderDll::ParseConfiguration() {
    m_pRender->ParseConfiguration();
}

// 0x002907e4: ZRenderDll::ParseOptions (20 bytes)
void ZRenderDll::ParseOptions() {
    ZRenderBaseDll::ParseOptions();
}

// 0x002907f8: ZRenderDll::SetGlobalMessage (648 bytes)
void ZRenderDll::SetGlobalMessage(GLOBALMESSAGECALLBACK CallBack, void *pData) {
    bool bValid = false;
    g_bCDError = true;
    ZRenderPS2 *pRenderDraw = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    if (!pRenderDraw) {
        ZDebugBreak();
    }
    uint32 lStartX = (pRenderDraw->m_Setup.GetDisplayBufferX() - 0x100) >> 1;
    uint32 lStartY = (pRenderDraw->m_Setup.GetDisplayBufferY() - 0x40) >> 1;
    uint32 lEndX = (pRenderDraw->m_Setup.GetDisplayBufferX() + 0x100) >> 1;
    uint32 lEndY = (pRenderDraw->m_Setup.GetDisplayBufferY() + 0x40) >> 1;
    if (GetGlobalTexture()) {
        pRenderDraw->WaitVU0Done();
        bValid = true;
        pRenderDraw->WaitVU1Done();
        sceGsSyncPath(0, 0);
        pRenderDraw->BackupFrontBuffer(lStartX, lStartY, lEndX, lEndY);
    }
    GLOBALMESSAGE lOldMessage = NONE;
    for (;;) {
        GLOBALMESSAGE lNewMessage = CallBack(pData);
        if (lNewMessage == NONE) {
            break;
        }
        if (lOldMessage == lNewMessage) {
            sceGsSyncV(0);
            continue;
        }
        if (bValid) {
            uint32 lSubTextureNr = (lNewMessage - 1) & 3;
            float fVHeight = 0.25f;
            float fVStart = fVHeight * static_cast<float>(lSubTextureNr);
            float fUPixelSize = 1.0f / static_cast<float>(GetGlobalTexture()->GetSizeX());
            float fVPixelSize = 1.0f / static_cast<float>(GetGlobalTexture()->GetSizeY());
            V2 vUVTopLeft = { 0.0f, fVStart };
            V2 vUVBottomRight = { 1.0f - fUPixelSize, fVStart + fVHeight - fVPixelSize };
            pRenderDraw->DrawFrontSprite(GetGlobalTexture(), lStartX, lStartY, lEndX, lEndY,
                vUVTopLeft, vUVBottomRight);
        }
        lOldMessage = lNewMessage;
    }
    if (bValid) {
        pRenderDraw->RestoreFrontBuffer(lStartX, lStartY, lEndX, lEndY);
    }
    g_bCDError = false;
}

// 0x00290a80: ZRenderDll::PackPrimBuffer (152 bytes)
void *ZRenderDll::PackPrimBuffer(uint32 *pAvailSize, char *pPackBuffer, uint32 lPackBufferSize) {
    m_pRender->InvalidateDraw();
    uint32 lSize = m_pTextureBufferEnd - m_pTextureBuffer;
    if (lSize > 0x2b0000) {
        lSize = 0x2b0000;
    }
    lSize &= ~0x3ff;
    sceGsSyncPath(0, 0);
    FlushCache(0);
    char *pTextureBuffer = m_pTextureBuffer;
    char *pTextureBufferEnd = m_pTextureBufferEnd;
    *pAvailSize = lSize;
    m_pRemTextureBufferEnd = pTextureBufferEnd;
    m_pRemTextureBuffer = pTextureBuffer;
    m_pTextureBuffer = 0;
    m_pTextureBufferEnd = 0;
    return pTextureBuffer;
}

// 0x00290b18: ZRenderDll::RestorePrimBuffer (88 bytes)
void ZRenderDll::RestorePrimBuffer(char *pPackBuffer) {
    m_pRender->WaitVU1Done();
    m_pTextureBuffer = m_pRemTextureBuffer;
    m_pTextureBufferEnd = m_pRemTextureBufferEnd;
    sceGsSyncPath(0, 0);
    FlushCache(0);
    m_pRender->m_Setup.ClearDraw(0);
}

// 0x00290b70: ZRenderDll::InitCollision (8 bytes)
void ZRenderDll::InitCollision() {}

// 0x00290b78: ZRenderDll::InitTexturePack (12 bytes)
void ZRenderDll::InitTexturePack() {
    ZDebugBreak();
}

// 0x00290b84: ZRenderDll::InitPrimPack (12 bytes)
void ZRenderDll::InitPrimPack() {
    ZDebugBreak();
}

// 0x00290b90: ZRenderDll::InstallPrimBuffer (116 bytes)
void ZRenderDll::InstallPrimBuffer(void *pPrimBuffer, uint32 lAllocatedPrimBufferSize) {
    if (!m_pPrimControl) {
        m_pPrimControl = new ZPrimControlPS2(false);
    }
    ZRenderBaseDll::InstallPrimBuffer(pPrimBuffer, lAllocatedPrimBufferSize);
}

// 0x00290c04: ZRenderDll::FreeTextureData (48 bytes)
void ZRenderDll::FreeTextureData(uint32 lTextureId) {
    if (lTextureId)
        g_lTextureToFreeList[g_lTextureToFreeCount++] = lTextureId;
}

// 0x00290c34: ZRenderDll::CompactTextureBuffer (868 bytes)
uint32 ZRenderDll::CompactTextureBuffer(void *pTextureBuffer, uint32 lTextureBufferSize) {
    char *pBuffer = static_cast<char *>(pTextureBuffer);
    ZTextureBufferHeader *pHeader = reinterpret_cast<ZTextureBufferHeader *>(pBuffer);
    uint32 lTexturesOffsets = pHeader->lTextureOffsets;
    SHandleTableEntry *pTextureHandleTable =
        reinterpret_cast<SHandleTableEntry *>(pBuffer + pHeader->lHandleTableOffset);
    uint32 *pNrTextures = reinterpret_cast<uint32 *>(
        pBuffer + pTextureHandleTable[lTexturesOffsets].lOffset);
    uint32 *pTexturesOffsets = pNrTextures + 1;
    uint32 lHandleCount = pHeader->lNumHandles;
    uint32 alTextureIdToHandle[2048];
    if (g_lTextureToFreeCount) {
        memset(alTextureIdToHandle, 0, sizeof(alTextureIdToHandle));
        for (uint32 i = 0; i != *pNrTextures; i++) {
            uint32 lTextureOffset = pTexturesOffsets[i];
            ZTexturePS2 *pTexture = reinterpret_cast<ZTexturePS2 *>(
                pBuffer + pTextureHandleTable[lTextureOffset].lOffset);
            alTextureIdToHandle[pTexture->GetTextureId()] = i;
        }
        for (uint32 i = 0; i < g_lTextureToFreeCount; i++) {
            uint32 lTextureId = g_lTextureToFreeList[i];
            uint32 lTextureHandle = alTextureIdToHandle[lTextureId];
            uint32 lTextureOffset = pTexturesOffsets[lTextureHandle];
            ZTexturePS2 *pTexture = reinterpret_cast<ZTexturePS2 *>(
                pBuffer + pTextureHandleTable[lTextureOffset].lOffset);
            pTextureHandleTable[lTextureOffset].lRefCount--;
            if (pTexture->m_lOffsetPaletteData) {
                pTextureHandleTable[pTexture->m_lOffsetPaletteData].lRefCount--;
            }
            if (pTexture->m_lOffsetTextureData) {
                pTextureHandleTable[pTexture->m_lOffsetTextureData].lRefCount--;
            }
            uint32 *pAnimData = pTexture->AnimData();
            if (pAnimData) {
                uint32 lAnimData = reinterpret_cast<uint32>(pAnimData);
                pTextureHandleTable[lAnimData].lRefCount--;
                if (pTextureHandleTable[lAnimData].lRefCount == 0) {
                    uint32 *pAnimDataOffsets = reinterpret_cast<uint32 *>(
                        pBuffer + pTextureHandleTable[lAnimData].lOffset);
                    uint32 lAnimDataCount = *pAnimDataOffsets++;
                    for (uint32 j = 0; j < lAnimDataCount; j++) {
                        pTextureHandleTable[pAnimDataOffsets[j]].lRefCount--;
                    }
                }
            }
        }
        for (uint32 i = 0; i != *pNrTextures; i++) {
            uint32 lTextureOffset = pTexturesOffsets[i];
            if (pTextureHandleTable[lTextureOffset].lRefCount == 0) {
                pTexturesOffsets[i] = 0;
            }
        }
    }
    uint32 lOffset = 0;
    for (uint32 i = 0; i < lHandleCount; i++) {
        if (pTextureHandleTable[i].lRefCount) {
            memcpy(pBuffer + lOffset, pBuffer + pTextureHandleTable[i].lOffset,
                pTextureHandleTable[i].lSize);
            pTextureHandleTable[i].lOffset = lOffset;
            lOffset += pTextureHandleTable[i].lSize;
        }
    }
    lTexturesOffsets = pHeader->lTextureOffsets;
    pNrTextures = reinterpret_cast<uint32 *>(
        pBuffer + pTextureHandleTable[lTexturesOffsets].lOffset);
    pTexturesOffsets = pNrTextures + 1;
    uint32 i;
    for (i = 0; i != *pNrTextures; i++) {
        uint32 lTextureOffset = pTexturesOffsets[i];
        if (lTextureOffset) {
            uint32 lOffsetTransfer = pTextureHandleTable[lTextureOffset].lOffset;
            pTexturesOffsets[i] = lOffsetTransfer;
            ZTexturePS2 *pTexture = reinterpret_cast<ZTexturePS2 *>(pBuffer + lOffsetTransfer);
            if (pTexture->GetUserData()) {
                pTexture->SetUserData(pBuffer + pTextureHandleTable[reinterpret_cast<uint32>(pTexture->GetUserData())].lOffset);
            }
            if (pTexture->m_lOffsetPaletteData) {
                pTexture->m_lOffsetPaletteData =
                    pTextureHandleTable[pTexture->m_lOffsetPaletteData].lOffset;
            }
            if (pTexture->m_lOffsetTextureData) {
                pTexture->m_lOffsetTextureData =
                    pTextureHandleTable[pTexture->m_lOffsetTextureData].lOffset;
            }
            uint32 lAnimData = reinterpret_cast<uint32>(pTexture->AnimData());
            if (lAnimData) {
                if (pTextureHandleTable[lAnimData].lPad[0] == 0) {
                    pTextureHandleTable[lAnimData].lPad[0] = 1;
                }
                pTexture->SetAnimData(reinterpret_cast<uint32 *>(
                    pTextureHandleTable[lAnimData].lOffset));
            }
        }
    }
    pHeader->lTextureOffsets = pTextureHandleTable[pHeader->lTextureOffsets].lOffset;
    pHeader->lUsedSize = lOffset;
    g_lTextureToFreeCount = 0;
    return lOffset;
}

// 0x00290f98: ZRenderDll::InstallTextureBuffer (224 bytes)
void ZRenderDll::InstallTextureBuffer(void *pTextureBuffer, uint32 lAllocatedTextureBufferSize) {
    ZRenderBaseDll::InstallTextureBuffer(pTextureBuffer, lAllocatedTextureBufferSize);
    char *pBuffer = m_pTextureBuffer;
    const ZTextureBufferHeader *pHeader = reinterpret_cast<const ZTextureBufferHeader *>(pBuffer);
    uint32 *pTexturesOffsets = reinterpret_cast<uint32 *>(pBuffer + pHeader->lTextureOffsets);
    uint32 lNrTextures = *pTexturesOffsets++;
    for (uint32 i = 0; i != lNrTextures; i++) {
        uint32 lTextureOffset = *pTexturesOffsets++;
        if (lTextureOffset) {
            ZTexturePS2 *pTexture = reinterpret_cast<ZTexturePS2 *>(pBuffer + lTextureOffset);
            void *pUserData = pTexture->GetUserData();
            if (pUserData) {
                pTexture->SetUserData(pBuffer + reinterpret_cast<uint32>(pUserData));
            }
            if (pTexture->m_lOffsetPaletteData) {
                pTexture->m_lOffsetPaletteData =
                    reinterpret_cast<uint32>(pBuffer) + pTexture->m_lOffsetPaletteData;
            }
            if (pTexture->m_lOffsetTextureData) {
                pTexture->m_lOffsetTextureData =
                    reinterpret_cast<uint32>(pBuffer) + pTexture->m_lOffsetTextureData;
            }
            uint32 *pAnimData = pTexture->AnimData();
            if (pAnimData) {
                pTexture->SetAnimData(reinterpret_cast<uint32 *>(pBuffer + reinterpret_cast<uint32>(pAnimData)));
            }
            SetTexture(pTexture, pTexture->GetTextureId());
        }
    }
}

// 0x00291078: ZRenderDll::PushScene (20 bytes)
void ZRenderDll::PushScene(const char *pszName) {
    ZRenderBaseDll::PushScene(pszName);
}

// 0x0029108c: ZRenderDll::PopScene (48 bytes)
void ZRenderDll::PopScene() {
    sceGsSyncPath(0, 0);
    ZRenderBaseDll::PopScene();
}

// 0x002910bc: ZRenderDll::SetTextureLevel (20 bytes)
void ZRenderDll::SetTextureLevel(const int32 lSceneDepth) {
    ZRenderBaseDll::SetTextureLevel(lSceneDepth);
}

// 0x002910d0: ZRenderDll::SetTexture (28 bytes)
void ZRenderDll::SetTexture(ZTextureBase *pTexture, uint32 lTextureId) {
    uint32 lSlot = lTextureId;
    if (lTextureId >= 2048)
        lSlot = lTextureId - 2048;
    m_pTextures[lSlot] = pTexture;
}

// 0x002910ec: ZRenderDll::GetTexture (56 bytes)
ZTextureBase *ZRenderDll::GetTexture(uint32 lTextureId) {
    if (!m_pTextureBuffer)
        ZDebugBreak();
    if (!lTextureId)
        return 0;
    uint32 lSlot = lTextureId;
    if (lTextureId >= 2048)
        lSlot = lTextureId - 2048;
    return m_pTextures[lSlot];
}

// 0x00291124: ZRenderDll::End (8 bytes)
void ZRenderDll::End() {}

// 0x0029112c: ZRenderDll::SetupWindow (8 bytes)
ZRender *ZRenderDll::SetupWindow(void *Parent) {
    return m_pRender;
}

// 0x00291134: ZRenderDll::LoadTextures (12 bytes)
void ZRenderDll::LoadTextures(REF *pTexturesRemap) {
    ZDebugBreak();
}

