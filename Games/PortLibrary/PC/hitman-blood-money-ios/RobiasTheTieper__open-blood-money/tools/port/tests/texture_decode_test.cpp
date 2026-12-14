#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/texturedecodesdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "openblood/crt.h"

struct SFileData {
    char *pData;
    uint32 lSize;
};

struct SDecodeTally {
    uint32 lTextures;
    uint32 lLevels;
    uint32 lMatchedLevels;
    uint32 lMismatchedLevels;
    uint32 lMissingLevels;
    uint32 lFailedTextures;
};

static SFileData ReadFile(const char *pszPath) {
    SFileData File = { 0, 0 };
    FILE *pFile = fopen(pszPath, "rb");
    if (!pFile)
        return File;
    fseek(pFile, 0, SEEK_END);
    File.lSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    File.pData = static_cast<char *>(malloc(File.lSize ? File.lSize : 1));
    if (fread(File.pData, 1, File.lSize, pFile) != File.lSize)
        File.lSize = 0;
    fclose(pFile);
    return File;
}

static uint32 Crc32(const uint8 *pData, uint32 lSize) {
    uint32 lCrc = 0xffffffff;
    for (uint32 i = 0; i < lSize; i++) {
        lCrc ^= pData[i];
        for (uint32 lBit = 0; lBit < 8; lBit++)
            lCrc = (lCrc >> 1) ^ (0xedb88320 & (0 - (lCrc & 1)));
    }
    return ~lCrc;
}

static void CompactTextureBuffer(char *pBuffer) {
    STextureBufferHeaderPS2 *pHeader = reinterpret_cast<STextureBufferHeaderPS2 *>(pBuffer);
    SHandleTableEntry *pHandles = reinterpret_cast<SHandleTableEntry *>(pBuffer + pHeader->lHandleTableOffset);
    uint32 lUsedSize = 0;
    for (uint32 i = 0; i < pHeader->lNumHandles; i++) {
        if (!pHandles[i].lRefCount)
            continue;
        memmove(pBuffer + lUsedSize, pBuffer + pHandles[i].lOffset, pHandles[i].lSize);
        pHandles[i].lOffset = lUsedSize;
        lUsedSize += pHandles[i].lSize;
    }
    uint32 *pTextureList = reinterpret_cast<uint32 *>(pBuffer + pHandles[pHeader->lTextureOffsets].lOffset);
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
}

static bool HasSuffix(const char *pszText, const char *pszSuffix) {
    uint32 lText = strlen(pszText);
    uint32 lSuffix = strlen(pszSuffix);
    return lText >= lSuffix && strcmp(pszText + lText - lSuffix, pszSuffix) == 0;
}

static bool NextCrcLine(const char **ppCursor, uint32 *pIndex, uint32 *pLevel, uint32 *pCrc) {
    uint32 lWidth = 0;
    uint32 lHeight = 0;
    int iConsumed = 0;
    if (sscanf(*ppCursor, "%u %u %u %u %x\n%n", pIndex, pLevel, &lWidth, &lHeight, pCrc, &iConsumed) != 5)
        return false;
    *ppCursor += iConsumed;
    return true;
}

static void CompareLevel(SDecodeTally *pTally, const uint8 *pDecoded, uint32 lSize, const SFileData &Reference, uint32 lRawOffset, const char **ppCrcCursor, uint32 lIndex, uint32 lLevel) {
    bool bRaw = !*ppCrcCursor;
    pTally->lLevels++;
    if (bRaw) {
        if (lRawOffset + lSize > Reference.lSize) {
            pTally->lMissingLevels++;
            return;
        }
        if (memcmp(pDecoded, Reference.pData + lRawOffset, lSize) == 0) {
            pTally->lMatchedLevels++;
            return;
        }
        pTally->lMismatchedLevels++;
        printf("texture %u level %u differs\n", lIndex, lLevel);
        return;
    }
    uint32 lLineIndex = 0;
    uint32 lLineLevel = 0;
    uint32 lExpected = 0;
    if (!NextCrcLine(ppCrcCursor, &lLineIndex, &lLineLevel, &lExpected) || lLineIndex != lIndex || lLineLevel != lLevel) {
        pTally->lMissingLevels++;
        return;
    }
    if (lExpected == Crc32(pDecoded, lSize)) {
        pTally->lMatchedLevels++;
        return;
    }
    pTally->lMismatchedLevels++;
    printf("texture %u level %u crc %08x expected %08x\n", lIndex, lLevel, Crc32(pDecoded, lSize), lExpected);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("usage: %s file.TEX reference.rgba|reference.crc\n", argv[0]);
        return 2;
    }
    SFileData Texture = ReadFile(argv[1]);
    SFileData Reference = ReadFile(argv[2]);
    if (!Texture.lSize || !Reference.pData) {
        printf("cannot read input\n");
        return 2;
    }
    const char *pCrcCursor = 0;
    if (HasSuffix(argv[2], ".crc")) {
        Reference.pData = static_cast<char *>(realloc(Reference.pData, Reference.lSize + 1));
        Reference.pData[Reference.lSize] = 0;
        pCrcCursor = Reference.pData;
    }
    CompactTextureBuffer(Texture.pData);
    const STextureBufferHeaderPS2 *pHeader = reinterpret_cast<const STextureBufferHeaderPS2 *>(Texture.pData);
    const uint32 *pTextureList = reinterpret_cast<const uint32 *>(Texture.pData + pHeader->lTextureOffsets);
    uint32 lNrTextures = pTextureList[0];
    SDecodeTally Tally = { 0, 0, 0, 0, 0, 0 };
    uint32 lRawOffset = 0;
    for (uint32 i = 0; i != lNrTextures; i++) {
        if (!pTextureList[i + 1])
            continue;
        const STextureRecordPS2 *pRecord = reinterpret_cast<const STextureRecordPS2 *>(Texture.pData + pTextureList[i + 1]);
        Tally.lTextures++;
        uint32 lSize = TextureDecodedSize(pRecord);
        uint8 *pPixels = static_cast<uint8 *>(malloc(lSize ? lSize : 1));
        STextureDecoded Decoded;
        if (!DecodeTexture(pRecord, Texture.pData, &Decoded, pPixels) || Decoded.lSize != lSize) {
            Tally.lFailedTextures++;
            printf("texture %u failed to decode\n", i);
            free(pPixels);
            continue;
        }
        for (uint32 lLevel = 0; lLevel < Decoded.lMipCount; lLevel++) {
            const STextureMip &Mip = Decoded.aMips[lLevel];
            uint32 lLevelSize = Mip.lWidth * Mip.lHeight * 4;
            CompareLevel(&Tally, pPixels + Mip.lOffset, lLevelSize, Reference, lRawOffset, &pCrcCursor, i, lLevel);
            lRawOffset += lLevelSize;
        }
        free(pPixels);
    }
    printf("%s: %u textures, %u levels, %u match, %u differ, %u missing, %u failed\n", argv[1], Tally.lTextures, Tally.lLevels,
        Tally.lMatchedLevels, Tally.lMismatchedLevels, Tally.lMissingLevels, Tally.lFailedTextures);
    return Tally.lMismatchedLevels || Tally.lMissingLevels || Tally.lFailedTextures ? 1 : 0;
}
