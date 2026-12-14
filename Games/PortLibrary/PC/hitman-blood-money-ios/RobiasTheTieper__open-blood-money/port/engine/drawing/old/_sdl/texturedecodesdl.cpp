#include "engine/drawing/old/_sdl/texturedecodesdl.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/_sdl/pcdata/pctexture.h"
#include "openblood/crt.h"

enum {
    TEXTURE_ELEMENT_OUTSIDE = 0xffffffff,
    GS_NIBBLES_PER_BLOCK = 512
};

struct SGSPoint {
    uint32 lX;
    uint32 lY;
};

struct SLevelLayout {
    uint32 lWidth;
    uint32 lHeight;
    uint32 lBufferWidth;
    bool bSwizzled;
    uint32 lUploadWidth;
    uint32 lUploadHeight;
    uint32 lUploadBufferWidth;
};

static const uint32 s_alNormalClutBlocksT4[4] = { 0, 1, 4, 5 };

static uint32 MakeBufWidth(uint32 lWidth, bool bIndexColor)
{
    if (bIndexColor)
        return (lWidth + 127) / 128 * 2;
    return (lWidth + 63) / 64;
}

static uint32 TextureColorCount(const STextureRecordPS2 *pRecord)
{
    return pRecord->lFlags & 0x1fff;
}

static bool TextureIsNormalMap(const STextureRecordPS2 *pRecord)
{
    return (pRecord->lFlags >> 13) & 1;
}

static uint32 TextureLodShift(const STextureRecordPS2 *pRecord)
{
    return (pRecord->lFlags >> 14) & 3;
}

static int32 TextureLodBias16(const STextureRecordPS2 *pRecord)
{
    int32 iK = (pRecord->lFlags >> 16) & 0xfff;
    return iK & 0x800 ? iK - 0x1000 : iK;
}

static bool TextureMagLinear(const STextureRecordPS2 *pRecord)
{
    return (pRecord->lFlags >> 28) & 1;
}

static uint32 TextureMinFilter(const STextureRecordPS2 *pRecord)
{
    return (pRecord->lFlags >> 29) & 7;
}

static ETexturePsm TexturePsm(const STextureRecordPS2 *pRecord)
{
    if (!pRecord->lOffsetPaletteData)
        return TEXTURE_PSM_CT32;
    return TextureColorCount(pRecord) < 17 ? TEXTURE_PSM_T4 : TEXTURE_PSM_T8;
}

static uint32 TextureMipCount(const STextureRecordPS2 *pRecord)
{
    return pRecord->lMipLevels ? pRecord->lMipLevels : 1;
}

// A texture converted from the PC version (PcConvertTextures) keeps its PC
// levels in an SPcTextureBlock; its record has no palette.
static const SPcTextureBlock *TexturePcBlock(const STextureRecordPS2 *pRecord, const char *pBuffer)
{
    if (!pRecord->lOffsetTextureData)
        return 0;
    return PcTextureBlock(pRecord->lFormat, pBuffer + pRecord->lOffsetTextureData, 0);
}

static bool TextureIsDecodable(const STextureRecordPS2 *pRecord)
{
    return pRecord->usSize[0] && pRecord->usSize[1] && pRecord->lOffsetTextureData && TextureMipCount(pRecord) <= TEXTURE_MAX_MIPS;
}

static uint32 LevelDimension(uint32 lSize, uint32 lLevel)
{
    uint32 lValue = lSize >> lLevel;
    return lValue ? lValue : 1;
}

static uint32 TopLevelQwords(ETexturePsm ePsm, uint32 lWidth, uint32 lHeight)
{
    if (ePsm == TEXTURE_PSM_T4)
        return (lWidth * lHeight) >> 5;
    if (ePsm == TEXTURE_PSM_T8)
        return (lWidth * lHeight) >> 4;
    return (lWidth * lHeight) >> 2;
}

static bool SwizzlableT8(uint32 lWidth, uint32 lHeight)
{
    return (lWidth & 0xf) == 0 && (lHeight & 0x3) == 0;
}

static bool SwizzlableT4(uint32 lWidth, uint32 lHeight)
{
    bool bHorizontal = (lWidth & 0x7f) == 0 || ((lWidth & 0x1f) == 0 && lWidth < 0x80);
    bool bVertical = (lHeight & 0x7f) == 0 || ((lHeight & 0xf) == 0 && lHeight < 0x80);
    return bHorizontal && bVertical;
}

static SLevelLayout LevelLayout(ETexturePsm ePsm, uint32 lWidth, uint32 lHeight, uint32 lLevel)
{
    SLevelLayout Layout;
    Layout.lWidth = LevelDimension(lWidth, lLevel);
    Layout.lHeight = LevelDimension(lHeight, lLevel);
    Layout.lBufferWidth = MakeBufWidth(Layout.lWidth, ePsm != TEXTURE_PSM_CT32);
    Layout.bSwizzled = false;
    Layout.lUploadWidth = Layout.lWidth;
    Layout.lUploadHeight = Layout.lHeight;
    Layout.lUploadBufferWidth = Layout.lBufferWidth;
    bool bLocated = lLevel == 0 || (Layout.lWidth >= 8 && Layout.lHeight >= 8);
    if (!bLocated)
        return Layout;
    if (ePsm == TEXTURE_PSM_T8 && SwizzlableT8(Layout.lWidth, Layout.lHeight)) {
        Layout.bSwizzled = true;
        Layout.lUploadWidth = Layout.lWidth >> 1;
        Layout.lUploadHeight = Layout.lHeight >> 1;
    }
    if (ePsm == TEXTURE_PSM_T4 && SwizzlableT4(Layout.lWidth, Layout.lHeight)) {
        Layout.bSwizzled = true;
        Layout.lUploadWidth = Layout.lHeight >> 1;
        Layout.lUploadHeight = Layout.lWidth >> 2;
    }
    Layout.lUploadBufferWidth = MakeBufWidth(Layout.lUploadWidth, false);
    return Layout;
}

static uint32 BlockCT32(uint32 lBlockX, uint32 lBlockY)
{
    return (lBlockX & 1) | ((lBlockY & 1) << 1) | ((lBlockX & 2) << 1) | ((lBlockY & 2) << 2) | ((lBlockX & 4) << 2);
}

static uint32 BlockT4(uint32 lBlockX, uint32 lBlockY)
{
    return (lBlockY & 1) | ((lBlockX & 1) << 1) | ((lBlockY & 2) << 1) | ((lBlockX & 2) << 2) | ((lBlockY & 4) << 2);
}

static uint32 ColumnWord(uint32 lColumn, uint32 lX, uint32 lY)
{
    return lColumn * 16 + (lX & 1) + ((lY & 1) << 1) + ((lX >> 1) << 2);
}

static uint32 IndexedColumnX(uint32 lX, uint32 lY)
{
    uint32 lColumn = (lY >> 2) & 3;
    uint32 lRotate = ((lY >> 1) & 1) ^ (lColumn & 1);
    return ((lX & 7) + 4 * lRotate) & 7;
}

static uint32 NibbleAddressCT32(uint32 lX, uint32 lY, uint32 lBufferWidth)
{
    uint32 lPage = (lY >> 5) * lBufferWidth + (lX >> 6);
    uint32 lBlock = BlockCT32((lX >> 3) & 7, (lY >> 3) & 3);
    uint32 lWord = ColumnWord((lY >> 1) & 3, lX & 7, lY & 1);
    return ((lPage * 32 + lBlock) * 64 + lWord) * 8;
}

static uint32 NibbleAddressT8(uint32 lX, uint32 lY, uint32 lBufferWidth)
{
    uint32 lPage = (lY >> 6) * (lBufferWidth >> 1) + (lX >> 7);
    uint32 lBlock = BlockCT32((lX >> 4) & 7, (lY >> 4) & 3);
    uint32 lWord = ColumnWord((lY >> 2) & 3, IndexedColumnX(lX, lY), lY & 1);
    uint32 lByte = ((lY >> 1) & 1) | (((lX >> 3) & 1) << 1);
    return (((lPage * 32 + lBlock) * 64 + lWord) * 4 + lByte) * 2;
}

static uint32 NibbleAddressT4(uint32 lX, uint32 lY, uint32 lBufferWidth)
{
    uint32 lPage = (lY >> 7) * (lBufferWidth >> 1) + (lX >> 7);
    uint32 lBlock = BlockT4((lX >> 5) & 3, (lY >> 4) & 7);
    uint32 lWord = ColumnWord((lY >> 2) & 3, IndexedColumnX(lX, lY), lY & 1);
    uint32 lNibble = ((lY >> 1) & 1) | (((lX >> 3) & 3) << 1);
    return ((lPage * 32 + lBlock) * 64 + lWord) * 8 + lNibble;
}

static SGSPoint PointCT32(uint32 lNibble, uint32 lBufferWidth)
{
    uint32 lWord = lNibble >> 3;
    uint32 lPage = lWord >> 11;
    uint32 lBlock = (lWord >> 6) & 31;
    uint32 lBlockWord = lWord & 63;
    uint32 lBlockX = (lBlock & 1) | ((lBlock >> 1) & 2) | ((lBlock >> 2) & 4);
    uint32 lBlockY = ((lBlock >> 1) & 1) | ((lBlock >> 2) & 2);
    uint32 lColumnX = (lBlockWord & 1) | (((lBlockWord >> 2) & 3) << 1);
    uint32 lColumnY = ((lBlockWord >> 4) << 1) | ((lBlockWord >> 1) & 1);
    SGSPoint Point;
    Point.lX = (lPage % lBufferWidth) * 64 + lBlockX * 8 + lColumnX;
    Point.lY = (lPage / lBufferWidth) * 32 + lBlockY * 8 + lColumnY;
    return Point;
}

static uint32 SwizzledElement(const SLevelLayout &Layout, ETexturePsm ePsm, uint32 lX, uint32 lY)
{
    uint32 lNibble = ePsm == TEXTURE_PSM_T4 ? NibbleAddressT4(lX, lY, Layout.lBufferWidth) : NibbleAddressT8(lX, lY, Layout.lBufferWidth);
    SGSPoint Point = PointCT32(lNibble, Layout.lUploadBufferWidth);
    if (Point.lX >= Layout.lUploadWidth || Point.lY >= Layout.lUploadHeight)
        return TEXTURE_ELEMENT_OUTSIDE;
    uint32 lSourceNibble = (Point.lY * Layout.lUploadWidth + Point.lX) * 8 + (lNibble & 7);
    return ePsm == TEXTURE_PSM_T4 ? lSourceNibble : lSourceNibble >> 1;
}

static uint32 LevelElement(const SLevelLayout &Layout, ETexturePsm ePsm, uint32 lX, uint32 lY)
{
    if (Layout.bSwizzled)
        return SwizzledElement(Layout, ePsm, lX, lY);
    return lY * Layout.lWidth + lX;
}

static uint32 IndexAt(const uint8 *pData, ETexturePsm ePsm, uint32 lElement)
{
    if (lElement == TEXTURE_ELEMENT_OUTSIDE)
        return 0;
    if (ePsm == TEXTURE_PSM_T4)
        return (pData[lElement >> 1] >> ((lElement & 1) * 4)) & 15;
    return pData[lElement];
}

static uint32 ClutEntryOffset(uint32 lEntry, uint32 lBlock, uint32 lRasterWidth)
{
    uint32 lX = (lEntry & 7) | ((lEntry >> 1) & 8);
    uint32 lY = ((lEntry >> 3) & 1) | ((lEntry >> 4) & 14);
    SGSPoint Point = PointCT32(lBlock * GS_NIBBLES_PER_BLOCK + NibbleAddressCT32(lX, lY, 1), 1);
    return (Point.lY * lRasterWidth + Point.lX) * 4;
}

static uint32 NormalClutBlock(ETexturePsm ePsm, uint32 lClut)
{
    return ePsm == TEXTURE_PSM_T8 ? lClut * 4 : s_alNormalClutBlocksT4[lClut];
}

static void BuildPalette(const uint8 *pClut, ETexturePsm ePsm, bool bNormalMap, uint8 *pPalette)
{
    uint32 lCount = ePsm == TEXTURE_PSM_T8 ? 256 : 16;
    uint32 lClutWidth = ePsm == TEXTURE_PSM_T8 ? 16 : 8;
    uint32 lClutsAcross = ePsm == TEXTURE_PSM_T8 ? 3 : 5;
    uint32 lRasterWidth = bNormalMap ? lClutWidth * lClutsAcross : lClutWidth;
    for (uint32 i = 0; i < lCount; i++) {
        uint8 *pColor = pPalette + i * 4;
        if (bNormalMap) {
            for (uint32 lClut = 0; lClut < 4; lClut++)
                pColor[lClut] = pClut[ClutEntryOffset(i, NormalClutBlock(ePsm, lClut), lRasterWidth) + 3];
            continue;
        }
        memcpy(pColor, pClut + ClutEntryOffset(i, 0, lRasterWidth), 4);
    }
}

static void DecodeLevel(const SLevelLayout &Layout, ETexturePsm ePsm, const uint8 *pData, const uint8 *pPalette, uint8 *pPixels)
{
    for (uint32 y = 0; y < Layout.lHeight; y++) {
        for (uint32 x = 0; x < Layout.lWidth; x++) {
            uint8 *pTexel = pPixels + (y * Layout.lWidth + x) * 4;
            uint32 lElement = LevelElement(Layout, ePsm, x, y);
            if (ePsm == TEXTURE_PSM_CT32)
                memcpy(pTexel, pData + lElement * 4, 4);
            else
                memcpy(pTexel, pPalette + IndexAt(pData, ePsm, lElement) * 4, 4);
        }
    }
}

static void FillSampler(const STextureRecordPS2 *pRecord, STextureDecoded *pOut)
{
    static const bool s_abMinLinear[8] = { false, true, false, false, true, true, true, true };
    static const ETextureMipFilter s_aeMipFilter[8] = {
        TEXTURE_MIP_NONE, TEXTURE_MIP_NONE, TEXTURE_MIP_NEAREST, TEXTURE_MIP_LINEAR,
        TEXTURE_MIP_NEAREST, TEXTURE_MIP_LINEAR, TEXTURE_MIP_NONE, TEXTURE_MIP_NONE
    };
    uint32 lMinFilter = TextureMinFilter(pRecord);
    pOut->bMagLinear = TextureMagLinear(pRecord);
    pOut->bMinLinear = s_abMinLinear[lMinFilter];
    pOut->eMipFilter = pOut->lMipCount > 1 ? s_aeMipFilter[lMinFilter] : TEXTURE_MIP_NONE;
    pOut->lLodShift = TextureLodShift(pRecord);
    pOut->fLodBias = TextureLodBias16(pRecord) / 16.0f;
}

uint32 TextureDecodedSize(const STextureRecordPS2 *pRecord, uint32 lFirstLevel)
{
    if (!TextureIsDecodable(pRecord))
        return 0;
    uint32 lSize = 0;
    for (uint32 lLevel = lFirstLevel; lLevel < TextureMipCount(pRecord); lLevel++)
        lSize += LevelDimension(pRecord->usSize[0], lLevel) * LevelDimension(pRecord->usSize[1], lLevel) * 4;
    return lSize;
}

bool TextureMagnifiesLinear(const STextureRecordPS2 *pRecord)
{
    return TextureMagLinear(pRecord);
}

bool TextureDxtBlocks(const STextureRecordPS2 *pRecord, const char *pBuffer, STextureBlocks *pOut)
{
    if (!TextureIsDecodable(pRecord))
        return false;
    const SPcTextureBlock *pBlock = TexturePcBlock(pRecord, pBuffer);
    if (!pBlock || (pBlock->lFormat != PCTEXTURE_DXT1 && pBlock->lFormat != PCTEXTURE_DXT3) || PcTextureIsNormalMap(pBlock))
        return false;
    if (pBlock->usWidth != pRecord->usSize[0] || pBlock->usHeight != pRecord->usSize[1] || pBlock->lLevels != TextureMipCount(pRecord) ||
        (pBlock->usWidth & 3) || (pBlock->usHeight & 3))
        return false;
    pOut->bDxt3 = pBlock->lFormat == PCTEXTURE_DXT3;
    pOut->lWidth = pBlock->usWidth;
    pOut->lHeight = pBlock->usHeight;
    pOut->lLevels = pBlock->lLevels;
    pOut->bMagLinear = TextureMagLinear(pRecord);
    const uint8 *pBase = reinterpret_cast<const uint8 *>(pBlock);
    for (uint32 lLevel = 0; lLevel != pBlock->lLevels; lLevel++) {
        const uint32 lSize = PcTextureLevelSize(pBlock->lFormat, LevelDimension(pBlock->usWidth, lLevel), LevelDimension(pBlock->usHeight, lLevel));
        if (pBlock->aLevels[lLevel].lSize != lSize)
            return false;
        pOut->apLevels[lLevel] = pBase + pBlock->aLevels[lLevel].lOffset;
        pOut->alLevelSizes[lLevel] = lSize;
    }
    return true;
}

uint32 TextureFirstLevelWithin(const STextureRecordPS2 *pRecord, uint32 lMaxPixels)
{
    if (!TextureIsDecodable(pRecord))
        return TEXTURE_MAX_MIPS;
    for (uint32 lLevel = 0; lLevel < TextureMipCount(pRecord); lLevel++) {
        if (LevelDimension(pRecord->usSize[0], lLevel) * LevelDimension(pRecord->usSize[1], lLevel) <= lMaxPixels)
            return lLevel;
    }
    return TEXTURE_MAX_MIPS;
}

static bool DecodePcTexture(const STextureRecordPS2 *pRecord, const SPcTextureBlock *pBlock, STextureDecoded *pOut, uint8 *pPixels,
    uint32 lFirstLevel)
{
    if (pBlock->usWidth != pRecord->usSize[0] || pBlock->usHeight != pRecord->usSize[1] || pBlock->lLevels != TextureMipCount(pRecord))
        return false;
    pOut->lWidth = LevelDimension(pRecord->usSize[0], lFirstLevel);
    pOut->lHeight = LevelDimension(pRecord->usSize[1], lFirstLevel);
    pOut->lMipCount = pBlock->lLevels - lFirstLevel;
    pOut->ePsm = TEXTURE_PSM_CT32;
    pOut->bNormalMap = PcTextureIsNormalMap(pBlock);
    uint32 lOffset = 0;
    for (uint32 lLevel = lFirstLevel; lLevel < pBlock->lLevels; lLevel++) {
        uint32 lWidth = LevelDimension(pRecord->usSize[0], lLevel);
        uint32 lHeight = LevelDimension(pRecord->usSize[1], lLevel);
        if (!PcTextureDecodeLevel(pBlock, lLevel, pPixels + lOffset))
            return false;
        pOut->aMips[lLevel - lFirstLevel].lWidth = lWidth;
        pOut->aMips[lLevel - lFirstLevel].lHeight = lHeight;
        pOut->aMips[lLevel - lFirstLevel].lOffset = lOffset;
        lOffset += lWidth * lHeight * 4;
    }
    pOut->lSize = lOffset;
    FillSampler(pRecord, pOut);
    return true;
}

bool DecodeTexture(const STextureRecordPS2 *pRecord, const char *pBuffer, STextureDecoded *pOut, uint8 *pPixels, uint32 lFirstLevel)
{
    if (!TextureIsDecodable(pRecord) || lFirstLevel >= TextureMipCount(pRecord))
        return false;
    if (const SPcTextureBlock *pBlock = TexturePcBlock(pRecord, pBuffer))
        return DecodePcTexture(pRecord, pBlock, pOut, pPixels, lFirstLevel);
    ETexturePsm ePsm = TexturePsm(pRecord);
    bool bNormalMap = ePsm != TEXTURE_PSM_CT32 && TextureIsNormalMap(pRecord);
    uint8 aPalette[256 * 4];
    if (ePsm != TEXTURE_PSM_CT32)
        BuildPalette(reinterpret_cast<const uint8 *>(pBuffer + pRecord->lOffsetPaletteData), ePsm, bNormalMap, aPalette);
    const uint8 *pData = reinterpret_cast<const uint8 *>(pBuffer + pRecord->lOffsetTextureData);
    uint32 lTopQwords = TopLevelQwords(ePsm, pRecord->usSize[0], pRecord->usSize[1]);
    const uint32 lMipCount = TextureMipCount(pRecord);
    pOut->lWidth = LevelDimension(pRecord->usSize[0], lFirstLevel);
    pOut->lHeight = LevelDimension(pRecord->usSize[1], lFirstLevel);
    pOut->lMipCount = lMipCount - lFirstLevel;
    pOut->ePsm = ePsm;
    pOut->bNormalMap = bNormalMap;
    uint32 lOffset = 0;
    for (uint32 lLevel = 0; lLevel < lMipCount; lLevel++) {
        if (lLevel >= lFirstLevel) {
            SLevelLayout Layout = LevelLayout(ePsm, pRecord->usSize[0], pRecord->usSize[1], lLevel);
            DecodeLevel(Layout, ePsm, pData, aPalette, pPixels + lOffset);
            pOut->aMips[lLevel - lFirstLevel].lWidth = Layout.lWidth;
            pOut->aMips[lLevel - lFirstLevel].lHeight = Layout.lHeight;
            pOut->aMips[lLevel - lFirstLevel].lOffset = lOffset;
            lOffset += Layout.lWidth * Layout.lHeight * 4;
        }
        pData += (lTopQwords >> (lLevel * 2)) * 16;
    }
    pOut->lSize = lOffset;
    FillSampler(pRecord, pOut);
    return true;
}

void TextureBufferResolve(void *pBuffer)
{
    char *pBytes = static_cast<char *>(pBuffer);
    STextureBufferHeaderPS2 *pHeader = static_cast<STextureBufferHeaderPS2 *>(pBuffer);
    const SHandleTableEntry *pHandles = reinterpret_cast<const SHandleTableEntry *>(pBytes + pHeader->lHandleTableOffset);
    pHeader->lTextureOffsets = pHandles[pHeader->lTextureOffsets].lOffset;
    uint32 *pTextureList = reinterpret_cast<uint32 *>(pBytes + pHeader->lTextureOffsets);
    const uint32 lNrTextures = pTextureList[0];
    uint32 *pTextureOffsets = pTextureList + 1;
    for (uint32 i = 0; i != lNrTextures; i++) {
        if (!pTextureOffsets[i])
            continue;
        pTextureOffsets[i] = pHandles[pTextureOffsets[i]].lOffset;
        STextureRecordPS2 *pRecord = reinterpret_cast<STextureRecordPS2 *>(pBytes + pTextureOffsets[i]);
        pRecord->lUserData = pRecord->lUserData ? pHandles[pRecord->lUserData].lOffset : 0;
        pRecord->lOffsetPaletteData = pRecord->lOffsetPaletteData ? pHandles[pRecord->lOffsetPaletteData].lOffset : 0;
        pRecord->lOffsetTextureData = pRecord->lOffsetTextureData ? pHandles[pRecord->lOffsetTextureData].lOffset : 0;
        pRecord->lAnimData = 0;
    }
}
