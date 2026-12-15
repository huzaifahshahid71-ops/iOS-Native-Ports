#include "engine/startup/_ps2/zerrormessages.h"
#include "engine/globals/globals.h"
#include "engine/system/sysfile.h"
#include "engine/system/debugbreak.h"
#include "engine/drawing/old/_ps2/renderdll.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "openblood/crt.h"

char g_AlwaysGfx[32944];

// 0x002b7c30: LoadAlwaysGFX (528 bytes)
void LoadAlwaysGFX() {
    g_pSysFile->UseBig("host0:Scenes\\AllLevels\\ErrorMessages.zip", true);
    int32 lSize = g_pSysFile->GetSize("Scenes\\AllLevels\\ErrorMessages.tex", false);
    if (lSize > 0) {
        uint8 *pTextures = new uint8[lSize];
        if (g_pSysFile->Load("Scenes\\AllLevels\\ErrorMessages.tex", pTextures, lSize, 0, false) == lSize) {
            ZTexturePS2 *pUseTexture = 0;
            const ZTextureBufferHeader *pHeader = reinterpret_cast<const ZTextureBufferHeader *>(pTextures);
            uint32 lTexturesOffsets = pHeader->lTextureOffsets;
            const SHandleTableEntry *pTextureHandleTable =
                reinterpret_cast<const SHandleTableEntry *>(pTextures + pHeader->lHandleTableOffset);
            uint32 *pTexturesOffsets =
                reinterpret_cast<uint32 *>(pTextures + pTextureHandleTable[lTexturesOffsets].lOffset);
            uint32 lNrTextures = *pTexturesOffsets;
            pTexturesOffsets++;
            while (lNrTextures) {
                uint32 lTextureOffset = pTexturesOffsets[0];
                pUseTexture = reinterpret_cast<ZTexturePS2 *>(
                    pTextures + pTextureHandleTable[lTextureOffset].lOffset);
                break;
            }
            if (pUseTexture) {
                uint32 lOffsetTransfer = reinterpret_cast<uint32>(pUseTexture->GetUserData());
                if (lOffsetTransfer) {
                    lOffsetTransfer = pTextureHandleTable[lOffsetTransfer].lOffset;
                    char *p = reinterpret_cast<char *>(
                        (reinterpret_cast<uint32>(g_AlwaysGfx) + 15) & ~15);
                    g_pGlobalTexture = reinterpret_cast<ZTexturePS2 *>(p);
                    memcpy(p, pUseTexture, sizeof(ZTexturePS2));
                    char *pEnd = g_AlwaysGfx + sizeof(g_AlwaysGfx);
                    char *pCurrent = reinterpret_cast<char *>(g_pGlobalTexture) + sizeof(ZTexturePS2);
                    uint32 lTextureSize = g_pGlobalTexture->GetDataSize();
                    char *pTransfer;
                    uint32 lTransferSize;
                    uint32 lOffsetTextureData;
                    uint32 lOffsetPaletteData;
                    if (pEnd < pCurrent + lTextureSize) {
                        ZDebugBreak();
                    }
                    pTransfer = reinterpret_cast<char *>(pTextures) + lOffsetTransfer;
                    memcpy(pCurrent, pTransfer, lTextureSize);
                    g_pGlobalTexture->m_lOffsetTextureData = reinterpret_cast<uint32>(pCurrent);
                    g_pGlobalTexture->SetUserData(pCurrent);
                    lOffsetTextureData = pTextureHandleTable[pUseTexture->m_lOffsetTextureData].lOffset;
                    lOffsetPaletteData = pTextureHandleTable[pUseTexture->m_lOffsetPaletteData].lOffset;
                    lTransferSize = lOffsetTextureData - lOffsetPaletteData;
                    if (pEnd < pCurrent + lTextureSize + lTransferSize) {
                        ZDebugBreak();
                    }
                    pTransfer = reinterpret_cast<char *>(pTextures) + lOffsetPaletteData;
                    memcpy(pCurrent + lTextureSize, pTransfer, lTransferSize);
                    g_pGlobalTexture->m_lOffsetPaletteData =
                        reinterpret_cast<uint32>(pCurrent + lTextureSize);
                }
            }
        }
        delete[] pTextures;
    }
    g_pSysFile->RemoveAllBigs();
}
