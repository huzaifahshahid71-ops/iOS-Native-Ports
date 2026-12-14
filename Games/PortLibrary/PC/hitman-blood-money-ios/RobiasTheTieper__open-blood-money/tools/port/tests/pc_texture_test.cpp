// Checks the PC texture converter (port/engine/system/_sdl/pcdata/pctexture.cpp).
//
//   pc_texture_test convert PC.TEX ...
//       Converts each PC .TEX member, compacts the result the way
//       ZRenderDllSDL::CompactTextureBuffer does, checks every record and
//       decodes every level through DecodeTexture. Prints sizes and timings.
//   pc_texture_test compare PC.TEX PS2.TEX
//       Converts the PC member, decodes both buffers and pairs textures by
//       name (a PS2 name is the last 23 characters of "<PC name>#<layer>").
//       For each pair it compares the aspect ratio and the level-0 images at
//       a common size: colour textures by the mean absolute error of their
//       colours multiplied by alpha (so the colour of a transparent texel
//       does not count), normal maps by the correlation of their x and y
//       components.
//   pc_texture_test fuzz PC.TEX COUNT
//       Converts COUNT damaged copies of the member (bytes overwritten,
//       truncated), each ending against an inaccessible page on Windows, and
//       decodes every texture of those that convert.
//
// Build (from the repository root; see docs/internals/formats/tex.md):
//   clang++ -std=gnu++98 -O2 -fsigned-char -fno-strict-aliasing -fno-exceptions -fno-rtti -nostdinc++ -DNON_MATCHING
//       -Isrc -Iport tools/port/tests/pc_texture_test.cpp port/engine/drawing/old/_sdl/texturedecodesdl.cpp
//       port/engine/system/_sdl/pcdata/pctexture.cpp -o build/pc-only/tex/pc_texture_test

#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/texturedecodesdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/_sdl/pcdata/pctexture.h"
#include "openblood/crt.h"
#include <math.h>
#include <time.h>

struct SFileData {
    char *pData;
    uint32 lSize;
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

static double Seconds() {
    return static_cast<double>(clock()) / CLOCKS_PER_SEC;
}

// As ZRenderDllSDL::CompactTextureBuffer with no textures to free.
static uint32 CompactTextureBuffer(char *pBuffer) {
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
    return lUsedSize;
}

struct STexture {
    const STextureRecordPS2 *pRecord;
    char szName[25];
    uint32 lWidth;
    uint32 lHeight;
    bool bNormalMap;
    bool bAlpha;                // some level-0 texel has alpha below 255
    uint8 *pPixels;             // level 0, RGBA8
    const char *pszPcName;      // PC textures: the full name from the PC member
    uint32 lPcFormat;
};

struct SBuffer {
    char *pData;
    uint32 lSize;
    STexture *pTextures;
    uint32 lNrTextures;
    uint32 lFailed;
    uint64 lDecodedBytes;       // every level as RGBA8
};

static bool DecodeBuffer(SBuffer *pBuffer, bool bKeepPixels) {
    const STextureBufferHeaderPS2 *pHeader = reinterpret_cast<const STextureBufferHeaderPS2 *>(pBuffer->pData);
    const uint32 *pTextureList = reinterpret_cast<const uint32 *>(pBuffer->pData + pHeader->lTextureOffsets);
    pBuffer->lNrTextures = pTextureList[0];
    pBuffer->pTextures = static_cast<STexture *>(calloc(pBuffer->lNrTextures ? pBuffer->lNrTextures : 1, sizeof(STexture)));
    for (uint32 i = 0; i != pBuffer->lNrTextures; i++) {
        STexture *pTexture = &pBuffer->pTextures[i];
        const STextureRecordPS2 *pRecord = reinterpret_cast<const STextureRecordPS2 *>(pBuffer->pData + pTextureList[i + 1]);
        pTexture->pRecord = pRecord;
        memcpy(pTexture->szName, pRecord->szName, 24);
        uint32 lSize = TextureDecodedSize(pRecord);
        uint8 *pPixels = static_cast<uint8 *>(malloc(lSize ? lSize : 1));
        STextureDecoded Decoded;
        if (!lSize || !DecodeTexture(pRecord, pBuffer->pData, &Decoded, pPixels) || Decoded.lSize != lSize) {
            printf("  texture %u (%s): decode failed\n", pRecord->lTextureId, pTexture->szName);
            pBuffer->lFailed++;
            free(pPixels);
            continue;
        }
        pBuffer->lDecodedBytes += lSize;
        pTexture->lWidth = Decoded.lWidth;
        pTexture->lHeight = Decoded.lHeight;
        pTexture->bNormalMap = Decoded.bNormalMap || ((pRecord->lFlags >> 13) & 1);
        for (uint32 t = 0; t != Decoded.lWidth * Decoded.lHeight && !pTexture->bAlpha; t++)
            pTexture->bAlpha = pPixels[t * 4 + 3] != 255;
        if (bKeepPixels)
            pTexture->pPixels = pPixels;
        else
            free(pPixels);
    }
    return true;
}

// Every record of a converted buffer, checked against the PC member.
static uint32 CheckRecords(const SBuffer &Buffer, const uint8 *pPc, uint32 lPcSize) {
    uint32 lErrors = 0;
    uint32 lIdTable = *reinterpret_cast<const uint32 *>(pPc);
    uint32 lPrevious = 0;
    for (uint32 i = 0; i != Buffer.lNrTextures; i++) {
        const STextureRecordPS2 *pRecord = Buffer.pTextures[i].pRecord;
        uint32 lId = pRecord->lTextureId;
        uint32 lPcOffset = lId < PCTEXTURE_MAX_ID ? reinterpret_cast<const uint32 *>(pPc + lIdTable)[lId] : 0;
        bool bOk = lPcOffset && lPcOffset < lPcSize && (i == 0 || lId > lPrevious);
        if (bOk) {
            const uint8 *pPcRecord = pPc + lPcOffset;
            uint32 lHeight = pPcRecord[0x10] | (pPcRecord[0x11] << 8);
            uint32 lWidth = pPcRecord[0x12] | (pPcRecord[0x13] << 8);
            uint32 lLevels = *reinterpret_cast<const uint32 *>(pPcRecord + 0x14);
            const char *pszName = reinterpret_cast<const char *>(pPcRecord + 0x24);
            uint32 lLength = strlen(pszName);
            const char *pszTail = lLength > 23 ? pszName + lLength - 23 : pszName;
            bOk = pRecord->usSize[0] == lWidth && pRecord->usSize[1] == lHeight && pRecord->lMipLevels == lLevels
                && strcmp(pRecord->szName, pszTail) == 0 && !pRecord->lOffsetPaletteData && (pRecord->lFlags & 0x1fff) == 0
                && pRecord->lDrawEntryId == 0 && pRecord->fScaleFactor == 1.0f && pRecord->fMoveSpeed[0] == 0.0f
                && PcTextureBlock(pRecord->lFormat, Buffer.pData + pRecord->lOffsetTextureData, Buffer.lSize - pRecord->lOffsetTextureData);
            const_cast<STexture &>(Buffer.pTextures[i]).pszPcName = pszName;
            const_cast<STexture &>(Buffer.pTextures[i]).lPcFormat = pRecord->lFormat & 0xffff;
        }
        if (bOk && pRecord->lAnimData) {
            const uint32 *pFrames = reinterpret_cast<const uint32 *>(Buffer.pData + pRecord->lAnimData);
            for (uint32 lFrame = 0; lFrame != pFrames[0]; lFrame++) {
                uint32 lFrameId = pFrames[lFrame + 1];
                bOk = bOk && lFrameId < PCTEXTURE_MAX_ID && reinterpret_cast<const uint32 *>(pPc + lIdTable)[lFrameId];
            }
        }
        if (!bOk) {
            printf("  texture %u (%s): record does not match the PC member\n", lId, pRecord->szName);
            lErrors++;
        }
        lPrevious = lId;
    }
    return lErrors;
}

static bool ConvertPc(const char *pszPath, SBuffer *pBuffer, SPcTexturesReport *pReport, double *pfSeconds, SFileData *pPc) {
    *pPc = ReadFile(pszPath);
    if (!pPc->lSize) {
        printf("%s: cannot read\n", pszPath);
        return false;
    }
    uint8 *pOut = 0;
    size_t lOut = 0;
    double fStart = Seconds();
    bool bOk = PcConvertTextures(reinterpret_cast<const uint8 *>(pPc->pData), pPc->lSize, &pOut, &lOut, pReport);
    *pfSeconds = Seconds() - fStart;
    if (!bOk) {
        printf("%s: conversion failed: %s\n", pszPath, pReport->szError);
        return false;
    }
    pBuffer->pData = reinterpret_cast<char *>(pOut);
    pBuffer->lSize = CompactTextureBuffer(pBuffer->pData);
    return true;
}

static int Convert(int argc, char **argv) {
    uint32 lFiles = 0, lFailedFiles = 0, lTextures = 0, lFailed = 0, lRecordErrors = 0;
    uint64 lPcBytes = 0, lOutBytes = 0, lDecoded = 0;
    uint32 alFormats[7] = { 0 };
    uint32 lNormalMaps = 0, lAnimated = 0, lCubes = 0, lFixed = 0, lLevels = 0;
    uint32 alWithAlpha[7] = { 0 }, alColour[7] = { 0 };
    double fConvert = 0.0, fDecode = 0.0, fWorst = 0.0;
    for (int i = 0; i < argc; i++) {
        SBuffer Buffer;
        memset(&Buffer, 0, sizeof(Buffer));
        SPcTexturesReport Report;
        double fSeconds = 0.0;
        SFileData Pc;
        lFiles++;
        if (!ConvertPc(argv[i], &Buffer, &Report, &fSeconds, &Pc)) {
            lFailedFiles++;
            continue;
        }
        double fStart = Seconds();
        DecodeBuffer(&Buffer, false);
        double fDecodeSeconds = Seconds() - fStart;
        uint32 lErrors = CheckRecords(Buffer, reinterpret_cast<const uint8 *>(Pc.pData), Pc.lSize);
        printf("%s: %u textures, PC %u bytes -> %u bytes (%u after compaction), convert %.0f ms, decode all %.0f ms, RGBA8 %.1f MB, %u failed, %u record errors\n",
            argv[i], Report.lTextures, Pc.lSize, Report.lOutBytes, Buffer.lSize, fSeconds * 1000.0, fDecodeSeconds * 1000.0,
            Buffer.lDecodedBytes / 1048576.0, Buffer.lFailed, lErrors);
        lTextures += Report.lTextures;
        lFailed += Buffer.lFailed;
        lRecordErrors += lErrors;
        lPcBytes += Pc.lSize;
        lOutBytes += Report.lOutBytes;
        lDecoded += Buffer.lDecodedBytes;
        for (uint32 f = 0; f != 7; f++)
            alFormats[f] += Report.alFormats[f];
        lNormalMaps += Report.lNormalMaps;
        lAnimated += Report.lAnimated;
        lCubes += Report.lCubeMaps;
        lFixed += Report.lAnimFramesFixed;
        for (uint32 t = 0; t != Buffer.lNrTextures; t++) {
            const STexture &Texture = Buffer.pTextures[t];
            if (Texture.bNormalMap || Texture.lPcFormat > 6)
                continue;
            alColour[Texture.lPcFormat]++;
            alWithAlpha[Texture.lPcFormat] += Texture.bAlpha;
        }
        lLevels += Report.lLevels;
        fConvert += fSeconds;
        fDecode += fDecodeSeconds;
        fWorst = fSeconds > fWorst ? fSeconds : fWorst;
        free(Pc.pData);
        free(Buffer.pData);
        free(Buffer.pTextures);
    }
    printf("TOTAL %u files (%u failed), %u textures (%u failed to decode, %u record errors), %u levels\n", lFiles, lFailedFiles, lTextures, lFailed,
        lRecordErrors, lLevels);
    printf("  formats DXT1 %u, DXT3 %u, RGBA %u, I8 %u, U8V8 %u, PALN %u; %u normal maps, %u animated, %u cube maps, %u frame ids fixed\n",
        alFormats[1], alFormats[2], alFormats[3], alFormats[4], alFormats[5], alFormats[6], lNormalMaps, lAnimated, lCubes, lFixed);
    printf("  PC %.1f MB -> converted %.1f MB (%+.2f%%); all levels as RGBA8 %.1f MB\n", lPcBytes / 1048576.0, lOutBytes / 1048576.0,
        lPcBytes ? (static_cast<double>(lOutBytes) - lPcBytes) * 100.0 / lPcBytes : 0.0, lDecoded / 1048576.0);
    printf("  convert %.2f s in all, worst member %.0f ms; decode %.2f s\n", fConvert, fWorst * 1000.0, fDecode);
    printf("  colour textures with alpha below 255 in level 0: DXT1 %u of %u, DXT3 %u of %u, RGBA %u of %u, I8 %u of %u, U8V8 %u of %u, PALN %u of %u\n",
        alWithAlpha[1], alColour[1], alWithAlpha[2], alColour[2], alWithAlpha[3], alColour[3], alWithAlpha[4], alColour[4], alWithAlpha[5], alColour[5],
        alWithAlpha[6], alColour[6]);
    return lFailedFiles || lFailed || lRecordErrors ? 1 : 0;
}

// Area-average resample of an RGBA8 image to lWidth x lHeight, as floats.
static void Resample(const STexture &Texture, uint32 lWidth, uint32 lHeight, float *pOut) {
    for (uint32 y = 0; y != lHeight; y++) {
        uint32 lY0 = y * Texture.lHeight / lHeight;
        uint32 lY1 = (y + 1) * Texture.lHeight / lHeight;
        lY1 = lY1 > lY0 ? lY1 : lY0 + 1;
        for (uint32 x = 0; x != lWidth; x++) {
            uint32 lX0 = x * Texture.lWidth / lWidth;
            uint32 lX1 = (x + 1) * Texture.lWidth / lWidth;
            lX1 = lX1 > lX0 ? lX1 : lX0 + 1;
            double afSum[4] = { 0, 0, 0, 0 };
            for (uint32 sy = lY0; sy != lY1; sy++) {
                for (uint32 sx = lX0; sx != lX1; sx++) {
                    const uint8 *pTexel = Texture.pPixels + (sy * Texture.lWidth + sx) * 4;
                    for (uint32 c = 0; c != 4; c++)
                        afSum[c] += pTexel[c];
                }
            }
            double fCount = static_cast<double>((lY1 - lY0) * (lX1 - lX0));
            for (uint32 c = 0; c != 4; c++)
                pOut[(y * lWidth + x) * 4 + c] = static_cast<float>(afSum[c] / fCount);
        }
    }
}

static bool EndsWithNoCase(const char *pszText, const char *pszSuffix, uint32 lSuffix) {
    uint32 lText = strlen(pszText);
    if (lSuffix > lText)
        return false;
    return strncasecmp(pszText + lText - lSuffix, pszSuffix, lSuffix) == 0;
}

static double Correlation(const float *pA, const float *pB, uint32 lCount, uint32 lChannelA, uint32 lChannelB) {
    double fMeanA = 0, fMeanB = 0;
    for (uint32 i = 0; i != lCount; i++) {
        fMeanA += pA[i * 4 + lChannelA];
        fMeanB += pB[i * 4 + lChannelB];
    }
    fMeanA /= lCount;
    fMeanB /= lCount;
    double fAB = 0, fAA = 0, fBB = 0;
    for (uint32 i = 0; i != lCount; i++) {
        double a = pA[i * 4 + lChannelA] - fMeanA;
        double b = pB[i * 4 + lChannelB] - fMeanB;
        fAB += a * b;
        fAA += a * a;
        fBB += b * b;
    }
    return fAA > 1e-6 && fBB > 1e-6 ? fAB / sqrt(fAA * fBB) : 0.0;
}

struct SPairScore {
    double fMae;                // mean absolute RGB error, 0..255
    double fMaePremultiplied;   // the same on colours multiplied by their alpha
    double fMaeSwapped;         // with the PC texture's R and B swapped
    double fLumaCorrelation;
    double fAlphaMae;
    double afNormal[4];         // corr(ps2 x, pc x), corr(ps2 y, pc y), corr(ps2 x, pc y), corr(ps2 y, pc x)
};

static SPairScore Score(const STexture &Ps2, const STexture &Pc) {
    uint32 lWidth = Ps2.lWidth < Pc.lWidth ? Ps2.lWidth : Pc.lWidth;
    uint32 lHeight = Ps2.lHeight < Pc.lHeight ? Ps2.lHeight : Pc.lHeight;
    if (Ps2.lWidth * Pc.lHeight != Ps2.lHeight * Pc.lWidth) {
        lWidth = 32;
        lHeight = 32;
    }
    uint32 lCount = lWidth * lHeight;
    float *pA = static_cast<float *>(malloc(lCount * 16));
    float *pB = static_cast<float *>(malloc(lCount * 16));
    Resample(Ps2, lWidth, lHeight, pA);
    Resample(Pc, lWidth, lHeight, pB);
    SPairScore Result;
    memset(&Result, 0, sizeof(Result));
    float *pLumaA = static_cast<float *>(malloc(lCount * 16));
    float *pLumaB = static_cast<float *>(malloc(lCount * 16));
    for (uint32 i = 0; i != lCount; i++) {
        for (uint32 c = 0; c != 3; c++) {
            Result.fMae += fabs(pA[i * 4 + c] - pB[i * 4 + c]);
            Result.fMaeSwapped += fabs(pA[i * 4 + c] - pB[i * 4 + 2 - c]);
            Result.fMaePremultiplied += fabs(pA[i * 4 + c] * pA[i * 4 + 3] - pB[i * 4 + c] * pB[i * 4 + 3]) / 255.0;
        }
        Result.fAlphaMae += fabs(pA[i * 4 + 3] - pB[i * 4 + 3]);
        pLumaA[i * 4] = 0.299f * pA[i * 4] + 0.587f * pA[i * 4 + 1] + 0.114f * pA[i * 4 + 2];
        pLumaB[i * 4] = 0.299f * pB[i * 4] + 0.587f * pB[i * 4 + 1] + 0.114f * pB[i * 4 + 2];
    }
    Result.fMae /= lCount * 3.0;
    Result.fMaeSwapped /= lCount * 3.0;
    Result.fMaePremultiplied /= lCount * 3.0;
    Result.fAlphaMae /= lCount;
    Result.fLumaCorrelation = Correlation(pLumaA, pLumaB, lCount, 0, 0);
    Result.afNormal[0] = Correlation(pA, pB, lCount, 0, 0);
    Result.afNormal[1] = Correlation(pA, pB, lCount, 1, 1);
    Result.afNormal[2] = Correlation(pA, pB, lCount, 0, 1);
    Result.afNormal[3] = Correlation(pA, pB, lCount, 1, 0);
    free(pA);
    free(pB);
    free(pLumaA);
    free(pLumaB);
    return Result;
}

static bool Opaque(const STexture &Texture, uint32 *plBelow) {
    uint32 lBelow = 0;
    for (uint32 i = 0; i != Texture.lWidth * Texture.lHeight; i++)
        lBelow += Texture.pPixels[i * 4 + 3] < 255 ? 1 : 0;
    if (plBelow)
        *plBelow = lBelow;
    return lBelow == 0;
}

static int Compare(const char *pszPc, const char *pszPs2, bool bVerbose) {
    SBuffer Pc;
    memset(&Pc, 0, sizeof(Pc));
    SPcTexturesReport Report;
    double fSeconds = 0.0;
    SFileData PcFile;
    if (!ConvertPc(pszPc, &Pc, &Report, &fSeconds, &PcFile))
        return 1;
    DecodeBuffer(&Pc, true);
    CheckRecords(Pc, reinterpret_cast<const uint8 *>(PcFile.pData), PcFile.lSize);
    SFileData Ps2File = ReadFile(pszPs2);
    if (!Ps2File.lSize) {
        printf("%s: cannot read\n", pszPs2);
        return 1;
    }
    SBuffer Ps2;
    memset(&Ps2, 0, sizeof(Ps2));
    Ps2.pData = Ps2File.pData;
    Ps2.lSize = CompactTextureBuffer(Ps2.pData);
    DecodeBuffer(&Ps2, true);

    uint32 lPaired = 0, lUnpaired = 0, lSameAspect = 0, lSameSize = 0, lPcLarger = 0;
    uint32 alMae[5] = { 0 };    // < 8, < 16, < 32, < 64, >= 64
    uint32 lSwappedBetter = 0, lCorrelated = 0;
    uint32 lNormalPairs = 0, alNormalSign[4] = { 0 };   // x+, x-, y+, y-
    uint32 lNormalSwapped = 0;
    uint32 lOpaquePs2 = 0, lOpaquePs2AlphaPc = 0, lAlphaBoth = 0, lAlphaClose = 0;
    double fMaeSum = 0.0;
    for (uint32 i = 0; i != Ps2.lNrTextures; i++) {
        const STexture &A = Ps2.pTextures[i];
        if (!A.pPixels)
            continue;
        // The PS2 name without its "#layer" suffix; truncated on the left.
        const char *pszHash = strrchr(A.szName, '#');
        uint32 lStem = pszHash ? static_cast<uint32>(pszHash - A.szName) : strlen(A.szName);
        if (lStem < 4) {
            lUnpaired++;
            continue;
        }
        const STexture *pBest = 0;
        SPairScore BestScore;
        memset(&BestScore, 0, sizeof(BestScore));
        double fBest = 1e30;
        for (uint32 j = 0; j != Pc.lNrTextures; j++) {
            const STexture &B = Pc.pTextures[j];
            if (!B.pPixels || !B.pszPcName || B.bNormalMap != A.bNormalMap || !EndsWithNoCase(B.pszPcName, A.szName, lStem))
                continue;
            if (!A.bNormalMap && (B.lPcFormat == PCTEXTURE_I8))
                continue;
            SPairScore S = Score(A, B);
            double fKey = A.bNormalMap ? -(S.afNormal[0] + S.afNormal[1]) : S.fMaePremultiplied;
            if (A.lWidth * B.lHeight != A.lHeight * B.lWidth)
                fKey += 1000.0;
            if (fKey < fBest) {
                fBest = fKey;
                pBest = &B;
                BestScore = S;
            }
        }
        if (!pBest) {
            lUnpaired++;
            continue;
        }
        const STexture &B = *pBest;
        lPaired++;
        bool bSameAspect = A.lWidth * B.lHeight == A.lHeight * B.lWidth;
        lSameAspect += bSameAspect;
        lSameSize += A.lWidth == B.lWidth && A.lHeight == B.lHeight;
        lPcLarger += B.lWidth * B.lHeight > A.lWidth * A.lHeight;
        if (A.bNormalMap) {
            lNormalPairs++;
            alNormalSign[BestScore.afNormal[0] >= 0 ? 0 : 1]++;
            alNormalSign[BestScore.afNormal[1] >= 0 ? 2 : 3]++;
            lNormalSwapped += fabs(BestScore.afNormal[2]) + fabs(BestScore.afNormal[3]) > fabs(BestScore.afNormal[0]) + fabs(BestScore.afNormal[1]);
            if (bVerbose)
                printf("  normal %4u %-24s %3ux%-3u | %4u %-40s %4ux%-4u corr x %+.2f y %+.2f (xy %+.2f yx %+.2f)\n", A.pRecord->lTextureId, A.szName,
                    A.lWidth, A.lHeight, B.pRecord->lTextureId, B.pszPcName, B.lWidth, B.lHeight, BestScore.afNormal[0], BestScore.afNormal[1],
                    BestScore.afNormal[2], BestScore.afNormal[3]);
            continue;
        }
        double fMae = BestScore.fMaePremultiplied;
        fMaeSum += fMae;
        alMae[fMae < 8 ? 0 : fMae < 16 ? 1
                : fMae < 32            ? 2
                : fMae < 64            ? 3
                                       : 4]++;
        lSwappedBetter += BestScore.fMaeSwapped + 0.5 < BestScore.fMae;
        lCorrelated += BestScore.fLumaCorrelation > 0.5;
        uint32 lBelowA = 0, lBelowB = 0;
        bool bOpaqueA = Opaque(A, &lBelowA);
        bool bOpaqueB = Opaque(B, &lBelowB);
        if (bOpaqueA) {
            lOpaquePs2++;
            lOpaquePs2AlphaPc += !bOpaqueB;
        } else if (!bOpaqueB) {
            lAlphaBoth++;
            lAlphaClose += BestScore.fAlphaMae < 32.0;
        }
        if (bVerbose || fMae >= 32 || !bSameAspect)
            printf("  %s %4u %-24s %3ux%-3u | %4u %-44s %4ux%-4u fmt %u mae %5.1f (rgb %5.1f, R/B swapped %5.1f) luma corr %+.2f alpha mae %5.1f%s\n",
                fMae >= 32 || !bSameAspect ? "POOR" : "pair", A.pRecord->lTextureId, A.szName, A.lWidth, A.lHeight, B.pRecord->lTextureId,
                B.pszPcName, B.lWidth, B.lHeight, B.lPcFormat, fMae, BestScore.fMae, BestScore.fMaeSwapped, BestScore.fLumaCorrelation, BestScore.fAlphaMae,
                bOpaqueA && !bOpaqueB ? " ps2-opaque/pc-alpha" : "");
    }
    // PALN textures have no names: pair each with the PS2 texture of the same
    // size whose picture is closest.
    uint32 lPalettes = 0, alPaletteMae[3] = { 0 };
    for (uint32 j = 0; j != Pc.lNrTextures; j++) {
        const STexture &B = Pc.pTextures[j];
        if (!B.pPixels || B.lPcFormat != PCTEXTURE_PALN || B.lWidth * B.lHeight < 64)
            continue;
        double fBest = 1e30;
        const STexture *pBest = 0;
        for (uint32 i = 0; i != Ps2.lNrTextures; i++) {
            const STexture &A = Ps2.pTextures[i];
            if (!A.pPixels || A.bNormalMap || A.lWidth != B.lWidth || A.lHeight != B.lHeight)
                continue;
            SPairScore S = Score(A, B);
            if (S.fMaePremultiplied < fBest) {
                fBest = S.fMaePremultiplied;
                pBest = &A;
            }
        }
        if (!pBest)
            continue;
        lPalettes++;
        alPaletteMae[fBest < 1 ? 0 : fBest < 8 ? 1
                                               : 2]++;
        if (bVerbose)
            printf("  palette %4u %3ux%-3u | %4u %-24s mae %5.1f\n", B.pRecord->lTextureId, B.lWidth, B.lHeight, pBest->pRecord->lTextureId,
                pBest->szName, fBest);
    }
    printf("  PALN textures with a PS2 texture of the same size: %u; closest premultiplied mae < 1 %u, < 8 %u, >= 8 %u\n", lPalettes,
        alPaletteMae[0], alPaletteMae[1], alPaletteMae[2]);
    uint32 lColourPairs = lPaired - lNormalPairs;
    printf("%s vs %s: PS2 %u textures, PC %u; paired %u (%u unpaired); same aspect %u, same size %u, PC larger %u\n", pszPc, pszPs2,
        Ps2.lNrTextures, Pc.lNrTextures, lPaired, lUnpaired, lSameAspect, lSameSize, lPcLarger);
    printf("  colour pairs %u: premultiplied RGB mae <8 %u, <16 %u, <32 %u, <64 %u, >=64 %u; mean %.1f; R/B swap better %u; luma corr > 0.5 %u\n", lColourPairs,
        alMae[0], alMae[1], alMae[2], alMae[3], alMae[4], lColourPairs ? fMaeSum / lColourPairs : 0.0, lSwappedBetter, lCorrelated);
    printf("  alpha: PS2 opaque %u (PC has alpha in %u); both with alpha %u (alpha mae < 32 in %u)\n", lOpaquePs2, lOpaquePs2AlphaPc, lAlphaBoth,
        lAlphaClose);
    printf("  normal pairs %u: corr x >= 0 %u, < 0 %u; corr y >= 0 %u, < 0 %u; axes swapped %u\n", lNormalPairs, alNormalSign[0], alNormalSign[1],
        alNormalSign[2], alNormalSign[3], lNormalSwapped);
    printf("STATS %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %.3f\n", lPaired, lUnpaired, lSameAspect, lSameSize, lColourPairs,
        alMae[0], alMae[1], alMae[2], alMae[3], alMae[4], lSwappedBetter, lCorrelated, lOpaquePs2, lOpaquePs2AlphaPc, lAlphaBoth, lAlphaClose,
        lNormalPairs, alNormalSign[0], alNormalSign[2], lNormalSwapped, fMaeSum);
    return 0;
}

#if defined(_WIN32)
extern "C" __declspec(dllimport) void *__stdcall VirtualAlloc(void *pAddress, size_t lSize, unsigned long lType, unsigned long lProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void *pAddress, size_t lSize, unsigned long lType);
#endif

// lSize bytes that end where an inaccessible page starts (Windows), so a read
// past the member faults.
static uint8 *GuardedCopy(const uint8 *pData, uint32 lSize, void **ppBase) {
#if defined(_WIN32)
    const size_t lPage = 4096;
    size_t lSpan = (lSize + lPage - 1) / lPage * lPage;
    uint8 *pBase = static_cast<uint8 *>(VirtualAlloc(0, lSpan + lPage, 0x3000, 0x04));
    VirtualAlloc(pBase + lSpan, lPage, 0x1000, 0x01);
    *ppBase = pBase;
    uint8 *pCopy = pBase + lSpan - lSize;
#else
    uint8 *pCopy = static_cast<uint8 *>(malloc(lSize ? lSize : 1));
    *ppBase = pCopy;
#endif
    memcpy(pCopy, pData, lSize);
    return pCopy;
}

static void FreeGuarded(void *pBase) {
#if defined(_WIN32)
    VirtualFree(pBase, 0, 0x8000);
#else
    free(pBase);
#endif
}

static int Fuzz(const char *pszPath, uint32 lCount) {
    SFileData File = ReadFile(pszPath);
    if (!File.lSize) {
        printf("%s: cannot read\n", pszPath);
        return 1;
    }
    uint32 lSeed = 12345;
    uint32 lAccepted = 0, lRejected = 0;
    for (uint32 i = 0; i != lCount; i++) {
        uint32 lSize = File.lSize;
        if (i % 4 == 3) {
            lSeed = lSeed * 1103515245 + 12345;
            lSize = (lSeed >> 4) % File.lSize;
        }
        void *pBase = 0;
        uint8 *pCopy = GuardedCopy(reinterpret_cast<const uint8 *>(File.pData), lSize, &pBase);
        uint32 lEdits = 1 + i % 8;
        for (uint32 e = 0; e != lEdits && lSize; e++) {
            lSeed = lSeed * 1103515245 + 12345;
            uint32 lAt = (lSeed >> 3) % lSize;
            lSeed = lSeed * 1103515245 + 12345;
            // Mostly near the header, the tables and record headers.
            if (e & 1)
                lAt = lAt % (lSize < 64 ? lSize : 64);
            pCopy[lAt] = static_cast<uint8>(lSeed >> 16);
        }
        uint8 *pOut = 0;
        size_t lOut = 0;
        SPcTexturesReport Report;
        if (PcConvertTextures(pCopy, lSize, &pOut, &lOut, &Report)) {
            lAccepted++;
            SBuffer Buffer;
            memset(&Buffer, 0, sizeof(Buffer));
            Buffer.pData = reinterpret_cast<char *>(pOut);
            Buffer.lSize = CompactTextureBuffer(Buffer.pData);
            DecodeBuffer(&Buffer, false);
            free(Buffer.pTextures);
            free(pOut);
        } else {
            lRejected++;
        }
        FreeGuarded(pBase);
    }
    printf("%s: %u damaged copies, %u accepted and decoded, %u rejected\n", pszPath, lCount, lAccepted, lRejected);
    free(File.pData);
    return 0;
}

int main(int argc, char **argv) {
    if (argc >= 3 && strcmp(argv[1], "convert") == 0)
        return Convert(argc - 2, argv + 2);
    if (argc == 4 && strcmp(argv[1], "fuzz") == 0)
        return Fuzz(argv[2], static_cast<uint32>(atoi(argv[3])));
    if ((argc == 4 || argc == 5) && strcmp(argv[1], "compare") == 0)
        return Compare(argv[2], argv[3], argc == 5 && strcmp(argv[4], "-v") == 0);
    printf("usage: %s convert PC.TEX ... | compare PC.TEX PS2.TEX [-v] | fuzz PC.TEX COUNT\n", argv[0]);
    return 2;
}
