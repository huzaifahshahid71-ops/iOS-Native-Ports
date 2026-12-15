#include "engine/system/_sdl/pcdata/pctexture.h"
#include "engine/system/_sdl/portbytes.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The PC member (docs/internals/formats/tex.md, "PC version"):
//   0x00 u32 offset of the id table (2,048 record offsets, 0 for no texture)
//   0x04 u32 offset of the extra table (2,048 offsets of frame and face lists)
//   0x08 u32 0
//   0x0c u32 4
// A record: u32 size (from the record start to the end of its data), FourCC
// twice, u32 id, u16 height, u16 width, u32 mip count, u32 flags, f32, u32,
// the NUL-terminated name, then per level u32 size and the data, then for
// PALN u32 colour count and the colours.

enum {
    PC_TABLE_ENTRIES = 2048,
    PC_RECORD_SIZE = 0x24,
    PC_FOURCC_DXT1 = 0x44585431,    // the FourCCs as the PC loader reads them (the bytes "1TXD")
    PC_FOURCC_DXT3 = 0x44585433,
    PC_FOURCC_RGBA = 0x52474241,
    PC_FOURCC_I8 = 0x49382020,
    PC_FOURCC_U8V8 = 0x55385638,
    PC_FOURCC_PALN = 0x50414c4e,

    PS2_HEADER_SIZE = 0x10,
    PS2_HANDLE_SIZE = 0x10,
    PS2_RECORD_SIZE = 0x60,
    PS2_NAME_SIZE = 24,
    PS2_FLAG_NORMALMAP = 1 << 13,
    PS2_MATERIAL_DEFAULT = 1,       // m_lMaterialDescription of 20,340 of the disc's 24,869 records
    // ZTexturePS2's sampler word: MMAG (bit 28) and MMIN (bits 29 to 31),
    // L and K 0. MMIN 1 is LINEAR, 5 LINEAR_MIPMAP_LINEAR.
    PS2_SAMPLER_LINEAR = 0x30000000,
    PS2_SAMPLER_MIPMAP = 0xb0000000
};

struct SPcRecord {
    uint32 lOffset;
    uint32 lId;
    uint32 lFormat;             // EPcTextureFormat
    uint32 lWidth;
    uint32 lHeight;
    uint32 lLevels;
    uint32 lFlags;
    const char *pszName;
    uint32 lNameLength;
    uint32 alLevelOffset[PCTEXTURE_MAX_LEVELS];
    uint32 alLevelSize[PCTEXTURE_MAX_LEVELS];
    uint32 lPaletteOffset;
    uint32 lPaletteCount;
    uint32 lPayload;            // level and palette bytes
    uint32 lAnimOffset;         // extra-table list of an animated texture
    uint32 lAnimCount;
    uint32 lCubeOffset;         // extra-table list of a cube map's six faces (0: not a cube map)
};

static uint32 Align16(uint32 lValue)
{
    return (lValue + 15) & ~15u;
}

static uint32 LevelSide(uint32 lSide, uint32 lLevel)
{
    uint32 lValue = lSide >> lLevel;
    return lValue ? lValue : 1;
}

static bool Fail(SPcTexturesReport *pReport, const char *pszFormat, uint32 lA, uint32 lB, uint32 lC = 0)
{
    if (pReport)
        snprintf(pReport->szError, sizeof(pReport->szError), pszFormat, lA, lB, lC);
    return false;
}

uint32 PcTextureLevelSize(uint32 lFormat, uint32 lWidth, uint32 lHeight)
{
    uint32 lBlocks = ((lWidth + 3) / 4) * ((lHeight + 3) / 4);
    switch (lFormat) {
    case PCTEXTURE_DXT1:
        return lBlocks * 8;
    case PCTEXTURE_DXT3:
        return lBlocks * 16;
    case PCTEXTURE_RGBA:
        return lWidth * lHeight * 4;
    case PCTEXTURE_U8V8:
        return lWidth * lHeight * 2;
    case PCTEXTURE_I8:
    case PCTEXTURE_PALN:
        return lWidth * lHeight;
    default:
        return 0;
    }
}

static uint32 FormatFromFourCC(uint32 lFourCC)
{
    switch (lFourCC) {
    case PC_FOURCC_DXT1:
        return PCTEXTURE_DXT1;
    case PC_FOURCC_DXT3:
        return PCTEXTURE_DXT3;
    case PC_FOURCC_RGBA:
        return PCTEXTURE_RGBA;
    case PC_FOURCC_I8:
        return PCTEXTURE_I8;
    case PC_FOURCC_U8V8:
        return PCTEXTURE_U8V8;
    case PC_FOURCC_PALN:
        return PCTEXTURE_PALN;
    default:
        return 0;
    }
}

// Reads and checks one record. Every offset it keeps lies inside the member.
static bool ParseRecord(const uint8 *pData, size_t lSize, uint32 lSlot, uint32 lOffset, SPcRecord *pRecord, SPcTexturesReport *pReport)
{
    memset(pRecord, 0, sizeof(*pRecord));
    if (lOffset > lSize || lSize - lOffset < PC_RECORD_SIZE + 1)
        return Fail(pReport, "texture %u: record at 0x%x is outside the member", lSlot, lOffset);
    const uint8 *p = pData + lOffset;
    uint32 lRecordSize = PortReadU32LE(p);
    uint32 lFourCC = PortReadU32LE(p + 4);
    if (PortReadU32LE(p + 8) != lFourCC)
        return Fail(pReport, "texture %u: the two FourCCs differ (0x%x)", lSlot, lFourCC);
    pRecord->lFormat = FormatFromFourCC(lFourCC);
    if (!pRecord->lFormat)
        return Fail(pReport, "texture %u: unknown format 0x%08x", lSlot, lFourCC);
    pRecord->lOffset = lOffset;
    pRecord->lId = PortReadU32LE(p + 0x0c);
    if (pRecord->lId != lSlot)
        return Fail(pReport, "texture %u: record says id %u", lSlot, pRecord->lId);
    pRecord->lHeight = PortReadU16LE(p + 0x10);
    pRecord->lWidth = PortReadU16LE(p + 0x12);
    pRecord->lLevels = PortReadU32LE(p + 0x14);
    pRecord->lFlags = PortReadU32LE(p + 0x18);
    if (!pRecord->lWidth || !pRecord->lHeight || pRecord->lWidth > PCTEXTURE_MAX_SIDE || pRecord->lHeight > PCTEXTURE_MAX_SIDE || !pRecord->lLevels || pRecord->lLevels > PCTEXTURE_MAX_LEVELS)
        return Fail(pReport, "texture %u: size or mip count out of range (%u levels)", lSlot, pRecord->lLevels);
    if (lRecordSize > lSize - lOffset || lRecordSize < PC_RECORD_SIZE + 1)
        return Fail(pReport, "texture %u: record size 0x%x runs past the member", lSlot, lRecordSize);
    const uint8 *pEnd = p + lRecordSize;
    const uint8 *pCursor = p + PC_RECORD_SIZE;
    pRecord->pszName = reinterpret_cast<const char *>(pCursor);
    while (pCursor < pEnd && *pCursor)
        pCursor++;
    if (pCursor == pEnd)
        return Fail(pReport, "texture %u: name is not terminated inside its record (%u)", lSlot, lRecordSize);
    pRecord->lNameLength = static_cast<uint32>(pCursor - reinterpret_cast<const uint8 *>(pRecord->pszName));
    pCursor++;
    for (uint32 lLevel = 0; lLevel != pRecord->lLevels; lLevel++) {
        if (pEnd - pCursor < 4)
            return Fail(pReport, "texture %u: level %u header is outside its record", lSlot, lLevel);
        uint32 lLevelSize = PortReadU32LE(pCursor);
        pCursor += 4;
        uint32 lExpected = PcTextureLevelSize(pRecord->lFormat, LevelSide(pRecord->lWidth, lLevel), LevelSide(pRecord->lHeight, lLevel));
        if (lLevelSize != lExpected)
            return Fail(pReport, "texture %u: level size %u, the format needs %u", lSlot, lLevelSize, lExpected);
        if (static_cast<uint32>(pEnd - pCursor) < lLevelSize)
            return Fail(pReport, "texture %u: level %u is outside its record", lSlot, lLevel);
        pRecord->alLevelOffset[lLevel] = static_cast<uint32>(pCursor - pData);
        pRecord->alLevelSize[lLevel] = lLevelSize;
        pRecord->lPayload += lLevelSize;
        pCursor += lLevelSize;
    }
    if (pRecord->lFormat == PCTEXTURE_PALN) {
        if (pEnd - pCursor < 4)
            return Fail(pReport, "texture %u: palette header is outside its record (%u)", lSlot, lRecordSize);
        pRecord->lPaletteCount = PortReadU32LE(pCursor);
        pCursor += 4;
        if (!pRecord->lPaletteCount || pRecord->lPaletteCount > 256 || static_cast<uint32>(pEnd - pCursor) < pRecord->lPaletteCount * 4)
            return Fail(pReport, "texture %u: palette of %u colours does not fit", lSlot, pRecord->lPaletteCount);
        pRecord->lPaletteOffset = static_cast<uint32>(pCursor - pData);
        pRecord->lPayload += pRecord->lPaletteCount * 4;
        pCursor += pRecord->lPaletteCount * 4;
    }
    if (pCursor != pEnd)
        return Fail(pReport, "texture %u: %u bytes left over in its record", lSlot, static_cast<uint32>(pEnd - pCursor));
    return true;
}

// The frame list of an animated texture: count, then texture ids, as the PS2
// buffer's animation block and ZTextureDrawEntry::GetTextureFrame expect.
static bool ParseAnimation(const uint8 *pData, size_t lSize, uint32 lExtraOffset, SPcRecord *pRecord, SPcTexturesReport *pReport)
{
    if (lExtraOffset > lSize || lSize - lExtraOffset < 4)
        return Fail(pReport, "texture %u: frame list at 0x%x is outside the member", pRecord->lId, lExtraOffset);
    uint32 lCount = PortReadU32LE(pData + lExtraOffset);
    if (lCount == 0xffffffff || lCount == 0)
        return true;
    if (lCount > PC_TABLE_ENTRIES || (lSize - lExtraOffset - 4) / 4 < lCount)
        return Fail(pReport, "texture %u: frame list of %u entries does not fit", pRecord->lId, lCount);
    pRecord->lAnimOffset = lExtraOffset;
    pRecord->lAnimCount = lCount;
    return true;
}

static uint32 NameTail(const SPcRecord &Record)
{
    return Record.lNameLength > PS2_NAME_SIZE - 1 ? Record.lNameLength - (PS2_NAME_SIZE - 1) : 0;
}

// The PC uploads every U8V8 texture as A8L8 and samples a bump map as .agb.
// Its 2,150 U8V8 and 2,081 DXT3 records with PCTEXTURE_FLAG_NORMALMAP average
// close to 128 in both components; 102 of the 106 U8V8 records without it
// are grey images whose alpha byte is 255 throughout, not normal maps.
static bool IsNormalMap(uint32 lFormat, uint32 lPcFlags)
{
    return (lPcFlags & PCTEXTURE_FLAG_NORMALMAP) && (lFormat == PCTEXTURE_U8V8 || lFormat == PCTEXTURE_DXT3);
}

// The record: m_usSize, m_fOffset (0, 0), m_fMoveSpeed (0, 0), m_szName,
// m_pUserData and m_lOffsetTextureData (the data handle), m_pAnimData,
// m_Format, m_dwDataSize, m_fScaleFactor 1, m_lTextureId, m_lDrawEntryId 0,
// the sampler word, no palette, m_lMaterialDescription, m_lMipLevels.
static void WriteRecord(uint8 *p, const SPcRecord &Record, uint32 lDataHandle, uint32 lDataSize, uint32 lAnimHandle)
{
    memset(p, 0, PS2_RECORD_SIZE);
    PortWriteU16LE(p + 0x00, Record.lWidth);
    PortWriteU16LE(p + 0x02, Record.lHeight);
    memcpy(p + 0x14, Record.pszName + NameTail(Record), Record.lNameLength - NameTail(Record));
    PortWriteU32LE(p + 0x2c, lDataHandle);
    PortWriteU32LE(p + 0x30, lAnimHandle);
    PortWriteU32LE(p + 0x34, PCTEXTURE_RECORD_FORMAT | Record.lFormat);
    PortWriteU32LE(p + 0x38, lDataSize);
    PortWriteF32LE(p + 0x3c, 1.0f);
    PortWriteU16LE(p + 0x40, Record.lId);
    uint32 lFlags = Record.lLevels > 1 ? PS2_SAMPLER_MIPMAP : PS2_SAMPLER_LINEAR;
    if (IsNormalMap(Record.lFormat, Record.lFlags))
        lFlags |= PS2_FLAG_NORMALMAP;
    PortWriteU32LE(p + 0x44, lFlags);
    PortWriteU32LE(p + 0x4c, lDataHandle);
    PortWriteU32LE(p + 0x50, PS2_MATERIAL_DEFAULT);
    p[0x54] = static_cast<uint8>(Record.lLevels);
}

// A handle table entry: offset, size, reference count 1, pad.
static void PutHandle(uint8 *pTable, uint32 lHandle, uint32 lOffset, uint32 lSize)
{
    uint8 *pEntry = pTable + lHandle * PS2_HANDLE_SIZE;
    PortWriteU32LE(pEntry, lOffset);
    PortWriteU32LE(pEntry + 4, lSize);
    PortWriteU32LE(pEntry + 8, 1);
    PortWriteU32LE(pEntry + 12, 0);
}

static uint32 BlockSize(const SPcRecord &Record)
{
    return Align16(sizeof(SPcTextureBlock) + Record.lPayload + (Record.lCubeOffset ? PCTEXTURE_CUBE_FACES * 4 : 0));
}

static void WriteBlock(uint8 *p, const SPcRecord &Record, const uint8 *pData, const bool *abPresent)
{
    SPcTextureBlock Block;
    memset(&Block, 0, sizeof(Block));
    Block.lMagic = PCTEXTURE_MAGIC;
    Block.lFormat = Record.lFormat;
    Block.usWidth = static_cast<uint16>(Record.lWidth);
    Block.usHeight = static_cast<uint16>(Record.lHeight);
    Block.lLevels = Record.lLevels;
    Block.lPcFlags = Record.lFlags;
    uint32 lCursor = sizeof(SPcTextureBlock);
    for (uint32 lLevel = 0; lLevel != Record.lLevels; lLevel++) {
        Block.aLevels[lLevel].lOffset = lCursor;
        Block.aLevels[lLevel].lSize = Record.alLevelSize[lLevel];
        memcpy(p + lCursor, pData + Record.alLevelOffset[lLevel], Record.alLevelSize[lLevel]);
        lCursor += Record.alLevelSize[lLevel];
    }
    if (Record.lPaletteCount) {
        Block.lPaletteOffset = lCursor;
        Block.lPaletteCount = Record.lPaletteCount;
        memcpy(p + lCursor, pData + Record.lPaletteOffset, Record.lPaletteCount * 4);
        lCursor += Record.lPaletteCount * 4;
    }
    if (Record.lCubeOffset) {
        // The six face ids (+x, -x, +y, -y, +z, -z), the first the cube's own;
        // an id that names no texture becomes the cube's own.
        Block.lCubeFaces = lCursor;
        for (uint32 lFace = 0; lFace != PCTEXTURE_CUBE_FACES; lFace++) {
            uint32 lFaceId = PortReadU32LE(pData + Record.lCubeOffset + 4 + lFace * 4);
            if (lFaceId >= PC_TABLE_ENTRIES || !abPresent[lFaceId])
                lFaceId = Record.lId;
            PortWriteU32LE(p + lCursor, lFaceId);
            lCursor += 4;
        }
    }
    memset(p + lCursor, 0, BlockSize(Record) - lCursor);
    memcpy(p, &Block, sizeof(Block));
}

bool PcConvertTextures(const uint8 *pData, size_t lSize, uint8 **ppOut, size_t *plOut, SPcTexturesReport *pReport)
{
    if (pReport)
        memset(pReport, 0, sizeof(*pReport));
    *ppOut = 0;
    *plOut = 0;
    if (!pData || lSize < 16 || lSize > 0x7fffffff)
        return Fail(pReport, "member of %u bytes is out of range", static_cast<uint32>(lSize), 0);
    uint32 lIdTable = PortReadU32LE(pData);
    uint32 lExtraTable = PortReadU32LE(pData + 4);
    if (lIdTable > lSize || lSize - lIdTable < PC_TABLE_ENTRIES * 4 || lExtraTable > lSize || lSize - lExtraTable < PC_TABLE_ENTRIES * 4)
        return Fail(pReport, "tables at 0x%x and 0x%x are outside the member", lIdTable, lExtraTable);

    SPcRecord *pRecords = static_cast<SPcRecord *>(malloc(PC_TABLE_ENTRIES * sizeof(SPcRecord)));
    if (!pRecords)
        return Fail(pReport, "out of memory", 0, 0);
    bool abPresent[PC_TABLE_ENTRIES];
    uint32 lNrTextures = 0;
    uint32 lNrAnimations = 0;
    for (uint32 lSlot = 0; lSlot != PC_TABLE_ENTRIES; lSlot++) {
        uint32 lOffset = PortReadU32LE(pData + lIdTable + lSlot * 4);
        abPresent[lSlot] = lOffset != 0;
        if (!lOffset)
            continue;
        SPcRecord &Record = pRecords[lNrTextures];
        if (!ParseRecord(pData, lSize, lSlot, lOffset, &Record, pReport)) {
            free(pRecords);
            return false;
        }
        uint32 lExtra = PortReadU32LE(pData + lExtraTable + lSlot * 4);
        if ((Record.lFlags & PCTEXTURE_FLAG_ANIMATED) && lExtra) {
            if (!ParseAnimation(pData, lSize, lExtra, &Record, pReport)) {
                free(pRecords);
                return false;
            }
            lNrAnimations += Record.lAnimCount ? 1 : 0;
        }
        if ((Record.lFlags & PCTEXTURE_FLAG_CUBE) && lExtra && lExtra <= lSize && lSize - lExtra >= 4 + PCTEXTURE_CUBE_FACES * 4 &&
            PortReadU32LE(pData + lExtra) == PCTEXTURE_CUBE_FACES)
            Record.lCubeOffset = lExtra;
        lNrTextures++;
    }

    // Handles: 0 the header, then per texture its texel block and its record
    // (and its frame list), then the texture list; the table ends the buffer.
    uint32 lNrHandles = 1 + lNrTextures * 2 + lNrAnimations + 1;
    uint64 lTotal = PS2_HEADER_SIZE;
    for (uint32 i = 0; i != lNrTextures; i++) {
        lTotal += BlockSize(pRecords[i]) + PS2_RECORD_SIZE;
        if (pRecords[i].lAnimCount)
            lTotal += Align16(4 + pRecords[i].lAnimCount * 4);
    }
    lTotal += Align16(4 + lNrTextures * 4);
    uint64 lTableOffset = lTotal;
    lTotal += static_cast<uint64>(lNrHandles) * PS2_HANDLE_SIZE;
    if (lTotal > 0x7fffffff) {
        free(pRecords);
        return Fail(pReport, "converted buffer of %u MB is too large", static_cast<uint32>(lTotal >> 20), 0);
    }
    uint8 *pOut = static_cast<uint8 *>(malloc(static_cast<size_t>(lTotal)));
    if (!pOut) {
        free(pRecords);
        return Fail(pReport, "out of memory for %u bytes", static_cast<uint32>(lTotal), 0);
    }
    uint8 *pTable = pOut + lTableOffset;
    uint32 lHandle = 0;
    uint32 lCursor = 0;
    // Blocks are written in handle order, each at the end of the previous
    // one, as CompactTextureBuffer's memmove expects.
    PutHandle(pTable, lHandle++, 0, PS2_HEADER_SIZE);
    lCursor = PS2_HEADER_SIZE;
    uint32 *plRecordHandles = static_cast<uint32 *>(malloc((lNrTextures ? lNrTextures : 1) * sizeof(uint32)));
    if (!plRecordHandles) {
        free(pOut);
        free(pRecords);
        return Fail(pReport, "out of memory", 0, 0);
    }
    for (uint32 i = 0; i != lNrTextures; i++) {
        const SPcRecord &Record = pRecords[i];
        uint32 lDataHandle = lHandle++;
        uint32 lDataSize = BlockSize(Record);
        WriteBlock(pOut + lCursor, Record, pData, abPresent);
        PutHandle(pTable, lDataHandle, lCursor, lDataSize);
        lCursor += lDataSize;
        uint32 lAnimHandle = 0;
        if (Record.lAnimCount) {
            lAnimHandle = lHandle++;
            uint32 lAnimSize = Align16(4 + Record.lAnimCount * 4);
            uint8 *pAnim = pOut + lCursor;
            memset(pAnim, 0, lAnimSize);
            PortWriteU32LE(pAnim, Record.lAnimCount);
            for (uint32 lFrame = 0; lFrame != Record.lAnimCount; lFrame++) {
                uint32 lFrameId = PortReadU32LE(pData + Record.lAnimOffset + 4 + lFrame * 4);
                if (lFrameId >= PC_TABLE_ENTRIES || !abPresent[lFrameId]) {
                    lFrameId = Record.lId;
                    if (pReport)
                        pReport->lAnimFramesFixed++;
                }
                PortWriteU32LE(pAnim + 4 + lFrame * 4, lFrameId);
            }
            PutHandle(pTable, lAnimHandle, lCursor, lAnimSize);
            lCursor += lAnimSize;
        }
        uint32 lRecordHandle = lHandle++;
        WriteRecord(pOut + lCursor, Record, lDataHandle, lDataSize, lAnimHandle);
        PutHandle(pTable, lRecordHandle, lCursor, PS2_RECORD_SIZE);
        lCursor += PS2_RECORD_SIZE;
        plRecordHandles[i] = lRecordHandle;
        if (pReport) {
            pReport->lTextures++;
            pReport->alFormats[Record.lFormat]++;
            pReport->lLevels += Record.lLevels;
            pReport->lNormalMaps += IsNormalMap(Record.lFormat, Record.lFlags) ? 1 : 0;
            pReport->lAnimated += Record.lAnimCount ? 1 : 0;
            pReport->lCubeMaps += (Record.lFlags & PCTEXTURE_FLAG_CUBE) ? 1 : 0;
            pReport->lPcBytes += Record.lPayload;
        }
    }
    uint32 lListHandle = lHandle++;
    uint32 lListSize = Align16(4 + lNrTextures * 4);
    uint8 *pList = pOut + lCursor;
    memset(pList, 0, lListSize);
    PortWriteU32LE(pList, lNrTextures);
    for (uint32 i = 0; i != lNrTextures; i++)
        PortWriteU32LE(pList + 4 + i * 4, plRecordHandles[i]);
    PutHandle(pTable, lListHandle, lCursor, lListSize);
    lCursor += lListSize;
    free(plRecordHandles);
    free(pRecords);

    PortWriteU32LE(pOut + 0x0, lListHandle);
    PortWriteU32LE(pOut + 0x4, lCursor);
    PortWriteU32LE(pOut + 0x8, static_cast<uint32>(lTotal));
    PortWriteU32LE(pOut + 0xc, lNrHandles);
    if (lHandle != lNrHandles || lCursor != lTableOffset) {
        free(pOut);
        return Fail(pReport, "internal layout error (%u handles, cursor 0x%x)", lHandle, lCursor);
    }
    if (pReport)
        pReport->lOutBytes = static_cast<uint32>(lTotal);
    *ppOut = pOut;
    *plOut = static_cast<size_t>(lTotal);
    return true;
}

uint8 *PcTexturesFindRecord(uint8 *pBuffer, size_t lSize, uint32 lTextureId)
{
    if (!pBuffer || lSize < PS2_HEADER_SIZE)
        return 0;
    uint32 lList = PortReadU32LE(pBuffer);
    uint32 lTable = PortReadU32LE(pBuffer + 4);
    uint32 lNrHandles = PortReadU32LE(pBuffer + 12);
    if (lTable > lSize || (lSize - lTable) / PS2_HANDLE_SIZE < lNrHandles || lList >= lNrHandles)
        return 0;
    const uint8 *pTable = pBuffer + lTable;
    uint32 lListOffset = PortReadU32LE(pTable + lList * PS2_HANDLE_SIZE);
    uint32 lListSize = PortReadU32LE(pTable + lList * PS2_HANDLE_SIZE + 4);
    if (lListOffset > lSize || lSize - lListOffset < lListSize || lListSize < 4)
        return 0;
    uint32 lCount = PortReadU32LE(pBuffer + lListOffset);
    if ((lListSize - 4) / 4 < lCount)
        return 0;
    for (uint32 i = 0; i != lCount; i++) {
        uint32 lHandle = PortReadU32LE(pBuffer + lListOffset + 4 + i * 4);
        if (lHandle >= lNrHandles)
            return 0;
        uint32 lOffset = PortReadU32LE(pTable + lHandle * PS2_HANDLE_SIZE);
        if (lOffset > lSize || lSize - lOffset < PS2_RECORD_SIZE)
            return 0;
        if (PortReadU16LE(pBuffer + lOffset + 0x40) == lTextureId)
            return pBuffer + lOffset;
    }
    return 0;
}

bool PcTexturesAppendRgba(uint8 **ppBuffer, size_t *plSize, uint32 lTextureId, const char *pszName, uint32 lWidth, uint32 lHeight,
    uint32 lLevels, const uint8 *pPixels)
{
    uint8 *pBuffer = *ppBuffer;
    const size_t lSize = *plSize;
    if (!pBuffer || lSize < PS2_HEADER_SIZE || !lTextureId || lTextureId >= PCTEXTURE_MAX_ID || !lWidth || !lHeight || lWidth > PCTEXTURE_MAX_SIDE || lHeight > PCTEXTURE_MAX_SIDE || !lLevels || lLevels > PCTEXTURE_MAX_LEVELS)
        return false;
    if (PcTexturesFindRecord(pBuffer, lSize, lTextureId))
        return false;
    // PcConvertTextures' layout: the texture list is the last block, and its
    // handle the last handle, so the new blocks go in front of it and every
    // existing handle keeps its number.
    const uint32 lList = PortReadU32LE(pBuffer);
    const uint32 lTable = PortReadU32LE(pBuffer + 4);
    const uint32 lNrHandles = PortReadU32LE(pBuffer + 12);
    if (lNrHandles < 2 || lList != lNrHandles - 1 || lTable > lSize || (lSize - lTable) / PS2_HANDLE_SIZE < lNrHandles)
        return false;
    const uint8 *pTable = pBuffer + lTable;
    const uint32 lListOffset = PortReadU32LE(pTable + lList * PS2_HANDLE_SIZE);
    const uint32 lListSize = PortReadU32LE(pTable + lList * PS2_HANDLE_SIZE + 4);
    if (lListOffset > lTable || lListOffset + lListSize != lTable || lListSize < 4)
        return false;
    const uint32 lCount = PortReadU32LE(pBuffer + lListOffset);
    if ((lListSize - 4) / 4 < lCount)
        return false;

    SPcRecord Record;
    memset(&Record, 0, sizeof(Record));
    Record.lId = lTextureId;
    Record.lFormat = PCTEXTURE_RGBA;
    Record.lWidth = lWidth;
    Record.lHeight = lHeight;
    Record.lLevels = lLevels;
    Record.pszName = pszName;
    Record.lNameLength = static_cast<uint32>(strlen(pszName));
    for (uint32 lLevel = 0; lLevel != lLevels; lLevel++) {
        Record.alLevelOffset[lLevel] = Record.lPayload;
        Record.alLevelSize[lLevel] = PcTextureLevelSize(PCTEXTURE_RGBA, LevelSide(lWidth, lLevel), LevelSide(lHeight, lLevel));
        Record.lPayload += Record.alLevelSize[lLevel];
    }
    const uint32 lDataSize = BlockSize(Record);
    const uint32 lNewListSize = Align16(4 + (lCount + 1) * 4);
    const uint32 lNewTable = lListOffset + lDataSize + PS2_RECORD_SIZE + lNewListSize;
    const uint32 lNewHandles = lNrHandles + 2;
    const uint64 lTotal = static_cast<uint64>(lNewTable) + static_cast<uint64>(lNewHandles) * PS2_HANDLE_SIZE;
    if (lTotal > 0x7fffffff)
        return false;
    uint8 *pOut = static_cast<uint8 *>(malloc(static_cast<size_t>(lTotal)));
    if (!pOut)
        return false;
    memcpy(pOut, pBuffer, lListOffset);
    uint8 *pNewTable = pOut + lNewTable;
    memcpy(pNewTable, pTable, lList * PS2_HANDLE_SIZE);
    uint32 lCursor = lListOffset;
    const uint32 lDataHandle = lList;
    WriteBlock(pOut + lCursor, Record, pPixels, 0);
    PutHandle(pNewTable, lDataHandle, lCursor, lDataSize);
    lCursor += lDataSize;
    const uint32 lRecordHandle = lList + 1;
    WriteRecord(pOut + lCursor, Record, lDataHandle, lDataSize, 0);
    PutHandle(pNewTable, lRecordHandle, lCursor, PS2_RECORD_SIZE);
    lCursor += PS2_RECORD_SIZE;
    const uint32 lNewList = lList + 2;
    memset(pOut + lCursor, 0, lNewListSize);
    PortWriteU32LE(pOut + lCursor, lCount + 1);
    memcpy(pOut + lCursor + 4, pBuffer + lListOffset + 4, lCount * 4);
    PortWriteU32LE(pOut + lCursor + 4 + lCount * 4, lRecordHandle);
    PutHandle(pNewTable, lNewList, lCursor, lNewListSize);
    PortWriteU32LE(pOut + 0x0, lNewList);
    PortWriteU32LE(pOut + 0x4, lNewTable);
    PortWriteU32LE(pOut + 0x8, static_cast<uint32>(lTotal));
    PortWriteU32LE(pOut + 0xc, lNewHandles);
    free(pBuffer);
    *ppBuffer = pOut;
    *plSize = static_cast<size_t>(lTotal);
    return true;
}

const SPcTextureBlock *PcTextureBlock(uint32 lRecordFormat, const void *pBlock, size_t lAvailable)
{
    if ((lRecordFormat & 0xffff0000) != PCTEXTURE_RECORD_FORMAT || !pBlock)
        return 0;
    if (lAvailable && lAvailable < sizeof(SPcTextureBlock))
        return 0;
    const SPcTextureBlock *pTexture = static_cast<const SPcTextureBlock *>(pBlock);
    if (pTexture->lMagic != PCTEXTURE_MAGIC || pTexture->lFormat != (lRecordFormat & 0xffff))
        return 0;
    if (!pTexture->usWidth || !pTexture->usHeight || pTexture->usWidth > PCTEXTURE_MAX_SIDE || pTexture->usHeight > PCTEXTURE_MAX_SIDE || !pTexture->lLevels || pTexture->lLevels > PCTEXTURE_MAX_LEVELS)
        return 0;
    for (uint32 lLevel = 0; lLevel != pTexture->lLevels; lLevel++) {
        const SPcTextureLevel &Level = pTexture->aLevels[lLevel];
        uint32 lExpected = PcTextureLevelSize(pTexture->lFormat, LevelSide(pTexture->usWidth, lLevel), LevelSide(pTexture->usHeight, lLevel));
        if (Level.lSize != lExpected || Level.lOffset < sizeof(SPcTextureBlock))
            return 0;
        if (lAvailable && (Level.lOffset > lAvailable || lAvailable - Level.lOffset < Level.lSize))
            return 0;
    }
    if (pTexture->lFormat == PCTEXTURE_PALN) {
        if (!pTexture->lPaletteCount || pTexture->lPaletteCount > 256 || pTexture->lPaletteOffset < sizeof(SPcTextureBlock))
            return 0;
        if (lAvailable && (pTexture->lPaletteOffset > lAvailable || (lAvailable - pTexture->lPaletteOffset) / 4 < pTexture->lPaletteCount))
            return 0;
    }
    return pTexture;
}

bool PcTextureIsNormalMap(const SPcTextureBlock *pBlock)
{
    return IsNormalMap(pBlock->lFormat, pBlock->lPcFlags);
}

// BC1 colours as the Direct3D 9 reference decoder expands them: 5 and 6 bit
// components widened by replicating their top bits, the two interpolated
// colours at 1/3 and 2/3 (or the midpoint and transparent black when c0 <= c1
// and the block may be transparent).
static void ColorBlock(const uint8 *pBlock, bool bAllowTransparent, uint8 aaColors[4][4])
{
    uint32 lColor0 = PortReadU16LE(pBlock);
    uint32 lColor1 = PortReadU16LE(pBlock + 2);
    uint32 alRgb[2][3];
    uint32 alPacked[2] = { lColor0, lColor1 };
    for (uint32 i = 0; i != 2; i++) {
        uint32 r = (alPacked[i] >> 11) & 0x1f;
        uint32 g = (alPacked[i] >> 5) & 0x3f;
        uint32 b = alPacked[i] & 0x1f;
        alRgb[i][0] = (r << 3) | (r >> 2);
        alRgb[i][1] = (g << 2) | (g >> 4);
        alRgb[i][2] = (b << 3) | (b >> 2);
    }
    for (uint32 c = 0; c != 3; c++) {
        aaColors[0][c] = static_cast<uint8>(alRgb[0][c]);
        aaColors[1][c] = static_cast<uint8>(alRgb[1][c]);
        if (lColor0 > lColor1 || !bAllowTransparent) {
            aaColors[2][c] = static_cast<uint8>((2 * alRgb[0][c] + alRgb[1][c]) / 3);
            aaColors[3][c] = static_cast<uint8>((alRgb[0][c] + 2 * alRgb[1][c]) / 3);
        } else {
            aaColors[2][c] = static_cast<uint8>((alRgb[0][c] + alRgb[1][c]) / 2);
            aaColors[3][c] = 0;
        }
    }
    for (uint32 i = 0; i != 4; i++)
        aaColors[i][3] = 255;
    if (lColor0 <= lColor1 && bAllowTransparent)
        aaColors[3][3] = 0;
}

static void DecodeDxt(const uint8 *pData, uint32 lWidth, uint32 lHeight, bool bExplicitAlpha, uint8 *pPixels)
{
    uint32 lBlockSize = bExplicitAlpha ? 16 : 8;
    for (uint32 lBlockY = 0; lBlockY < lHeight; lBlockY += 4) {
        for (uint32 lBlockX = 0; lBlockX < lWidth; lBlockX += 4) {
            const uint8 *pBlock = pData;
            pData += lBlockSize;
            uint8 aaColors[4][4];
            ColorBlock(bExplicitAlpha ? pBlock + 8 : pBlock, !bExplicitAlpha, aaColors);
            uint32 lIndices = PortReadU32LE(bExplicitAlpha ? pBlock + 12 : pBlock + 4);
            for (uint32 i = 0; i != 16; i++) {
                uint32 x = lBlockX + (i & 3);
                uint32 y = lBlockY + (i >> 2);
                if (x >= lWidth || y >= lHeight)
                    continue;
                uint8 *pTexel = pPixels + (y * lWidth + x) * 4;
                memcpy(pTexel, aaColors[(lIndices >> (i * 2)) & 3], 4);
                if (bExplicitAlpha) {
                    uint32 lAlpha = (pBlock[i >> 1] >> ((i & 1) * 4)) & 0xf;
                    pTexel[3] = static_cast<uint8>(lAlpha * 17);
                }
            }
        }
    }
}

// The PC shaders read a normal map as tosigned(texel.agb) (Common.fx,
// CalculateBumpNormalPS) and rebuild z from x and y; the port's dot3 pass
// reads (nx, ny, nz) with 128 as zero (dot3.hlsl).
static void PackNormal(uint8 *pTexel, uint32 lX, uint32 lY)
{
    float fX = (static_cast<float>(lX) - 127.5f) / 127.5f;
    float fY = (static_cast<float>(lY) - 127.5f) / 127.5f;
    float fZz = 1.0f - fX * fX - fY * fY;
    float fZ = fZz > 0.0f ? sqrtf(fZz) : 0.0f;
    float afN[3] = { fX, fY, fZ };
    for (uint32 c = 0; c != 3; c++) {
        float fByte = afN[c] * 127.0f + 128.0f + 0.5f;
        pTexel[c] = static_cast<uint8>(fByte < 0.0f ? 0.0f : (fByte > 255.0f ? 255.0f : fByte));
    }
    pTexel[3] = 255;
}

bool PcTextureDecodeLevel(const SPcTextureBlock *pBlock, uint32 lLevel, uint8 *pPixels)
{
    if (lLevel >= pBlock->lLevels)
        return false;
    const uint8 *pBase = reinterpret_cast<const uint8 *>(pBlock);
    const uint8 *pData = pBase + pBlock->aLevels[lLevel].lOffset;
    uint32 lWidth = LevelSide(pBlock->usWidth, lLevel);
    uint32 lHeight = LevelSide(pBlock->usHeight, lLevel);
    uint32 lTexels = lWidth * lHeight;
    bool bNormalMap = PcTextureIsNormalMap(pBlock);
    switch (pBlock->lFormat) {
    case PCTEXTURE_DXT1:
        DecodeDxt(pData, lWidth, lHeight, false, pPixels);
        return true;
    case PCTEXTURE_DXT3:
        DecodeDxt(pData, lWidth, lHeight, true, pPixels);
        if (bNormalMap) {
            for (uint32 i = 0; i != lTexels; i++)
                PackNormal(pPixels + i * 4, pPixels[i * 4 + 3], pPixels[i * 4 + 1]);
        }
        return true;
    case PCTEXTURE_RGBA:
        memcpy(pPixels, pData, lTexels * 4);
        return true;
    case PCTEXTURE_I8:
        for (uint32 i = 0; i != lTexels; i++) {
            pPixels[i * 4 + 0] = pData[i];
            pPixels[i * 4 + 1] = pData[i];
            pPixels[i * 4 + 2] = pData[i];
            pPixels[i * 4 + 3] = 255;
        }
        return true;
    case PCTEXTURE_U8V8:
        // A8L8: luminance byte 0, alpha byte 1, so texel.agb is (byte 1, byte 0, byte 0).
        for (uint32 i = 0; i != lTexels; i++) {
            if (bNormalMap) {
                PackNormal(pPixels + i * 4, pData[i * 2 + 1], pData[i * 2]);
                continue;
            }
            pPixels[i * 4 + 0] = pData[i * 2];
            pPixels[i * 4 + 1] = pData[i * 2];
            pPixels[i * 4 + 2] = pData[i * 2];
            pPixels[i * 4 + 3] = pData[i * 2 + 1];
        }
        return true;
    case PCTEXTURE_PALN: {
        const uint8 *pPalette = pBase + pBlock->lPaletteOffset;
        for (uint32 i = 0; i != lTexels; i++) {
            uint32 lIndex = pData[i];
            if (lIndex < pBlock->lPaletteCount)
                memcpy(pPixels + i * 4, pPalette + lIndex * 4, 4);
            else
                memset(pPixels + i * 4, 0, 4);
        }
        return true;
    }
    default:
        return false;
    }
}
