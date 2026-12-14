#include "engine/system/_sdl/pcdata/pcanimations.h"
#include "engine/system/_sdl/pcdata/pcanimformat.h"
#include "engine/system/_sdl/portbytes.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Everything here reads the member byte by byte (little-endian), so the
// checks hold on any host whatever the buffer's alignment.

namespace {

using namespace PcAnimFormat;

// CheckStream's bit cursors are 8 * a byte offset in uint32: a member below
// 256 MB keeps every one of them (and the key tables past it) from wrapping.
const uint32 MAX_MEMBER_SIZE = 0x0fffffffu;

enum {
    MAX_CHUNK_DEPTH = 8,
    STREAM_TYPES = 9,                   // StreamPacker's aInfo tables
    QUAT_POS_SIZE = 28                  // QuatPos: float q[4], v[3]
};

enum EStreamKind {
    STREAM_STATE,
    STREAM_QUATS,
    STREAM_GROUND,
    STREAM_POSE
};

struct SChunk {
    uint32 lName;
    uint32 lPos;            // offset of the chunk in the member
    uint32 lEnd;            // lPos + size
    uint32 lData;           // offset of Data()
};

struct SContext {
    const uint8 *pData;
    size_t lSize;
    SPcAnimationsReport *pReport;
};

bool Fail(SContext &Ctx, const char *pszFormat, ...)
{
    if (Ctx.pReport && !Ctx.pReport->szError[0]) {
        va_list Args;
        va_start(Args, pszFormat);
        vsnprintf(Ctx.pReport->szError, sizeof(Ctx.pReport->szError), pszFormat, Args);
        va_end(Args);
    }
    return false;
}

// One CHUNKFILE (src/engine/zstdlib/chunk.h) at lPos inside [lPos, lLimit).
bool ParseChunk(SContext &Ctx, uint32 lPos, uint32 lLimit, int lDepth, SChunk *pOut)
{
    // A parent's data offset can be smaller than its children's start, so lPos
    // may already lie past lLimit (a malformed member).
    if (lPos > lLimit || lLimit - lPos < 8)
        return Fail(Ctx, "chunk at 0x%x: truncated", lPos);
    const uint8 *p = Ctx.pData + lPos;
    uint32 lTotal = PortReadU32LE(p + 4);
    uint32 lKind = lTotal & CHUNK_TYPE_MASK;
    uint32 lChunkSize = lTotal & CHUNK_SIZE_MASK;
    if (lChunkSize < 8 || lChunkSize > lLimit - lPos)
        return Fail(Ctx, "chunk at 0x%x: size 0x%x outside its parent", lPos, lChunkSize);
    pOut->lName = PortReadU32LE(p);
    pOut->lPos = lPos;
    pOut->lEnd = lPos + lChunkSize;
    if (lKind == 0) {
        pOut->lData = lPos + 8;
        return true;
    }
    if (lChunkSize < 16)
        return Fail(Ctx, "chunk at 0x%x: header truncated", lPos);
    uint32 lDataOffset = PortReadU32LE(p + 8);
    if (lDataOffset < 16 || lDataOffset > lChunkSize)
        return Fail(Ctx, "chunk at 0x%x: data offset 0x%x", lPos, lDataOffset);
    pOut->lData = lPos + lDataOffset;
    if (lKind == CHUNK_DATA_PIECES)
        return true;
    uint32 lChildren = PortReadU32LE(p + 12);
    uint32 lFirst = lPos + 16;
    if (lKind == CHUNK_CHILDREN_AND_DATA) {
        if (lChunkSize < 20)
            return Fail(Ctx, "chunk at 0x%x: header truncated", lPos);
        uint32 lPieces = PortReadU32LE(p + 16);
        if (lPieces > (lChunkSize - 20) / 4)
            return Fail(Ctx, "chunk at 0x%x: %u data pieces", lPos, lPieces);
        lFirst = lPos + 20 + 4 * lPieces;
    }
    if (lDepth >= MAX_CHUNK_DEPTH)
        return Fail(Ctx, "chunk at 0x%x: nested too deeply", lPos);
    uint32 lChild = lFirst;
    for (uint32 i = 0; i < lChildren; i++) {
        SChunk Child;
        if (!ParseChunk(Ctx, lChild, pOut->lData, lDepth + 1, &Child))
            return false;
        lChild = Child.lEnd;
    }
    return true;
}

// The root's direct child named lName (CHUNKFILE::FindChild).
bool FindRootChild(SContext &Ctx, const SChunk &Root, uint32 lName, SChunk *pOut)
{
    if (PortReadU32LE(Ctx.pData + 4) & CHUNK_DATA_PIECES)
        return false;
    uint32 lChildren = PortReadU32LE(Ctx.pData + 12);
    uint32 lPos = Root.lPos + 16;
    for (uint32 i = 0; i < lChildren; i++) {
        SChunk Child;
        if (!ParseChunk(Ctx, lPos, Root.lData, 1, &Child))
            return false;
        if (Child.lName == lName) {
            *pOut = Child;
            return true;
        }
        lPos = Child.lEnd;
    }
    return false;
}

// A bit cursor over one region of a stream; every read must end inside
// [.., lLimitBit) and its three-byte window inside the loaded member, which is
// what StreamPacker's GETBITS touches.
struct SBits {
    uint32 lBit;
    uint32 lLimitBit;
};

struct SStream {
    const uint8 *pBase;     // chunk 4 data
    uint32 lBaseSize;       // bytes readable from pBase
    bool bOk;
};

uint32 GetBits(SStream &S, SBits &B, uint32 lBits)
{
    if (B.lBit + lBits > B.lLimitBit || (B.lBit >> 3) + 3 > S.lBaseSize) {
        S.bOk = false;
        return 0;
    }
    uint32 lByte = B.lBit >> 3;
    uint32 lValue = S.pBase[lByte] | (S.pBase[lByte + 1] << 8) | (S.pBase[lByte + 2] << 16);
    lValue = (lValue >> (B.lBit & 7)) & ((1u << lBits) - 1);
    B.lBit += lBits;
    return lValue;
}

// Walks one StreamPacker vector (StreamPacker::DePackVector/DePackBlock,
// src/engine/animation/streampacker.cpp) through every block, so that a read
// at any frame stays inside the stream.
bool CheckStream(SContext &Ctx, const uint8 *pBase, uint32 lDataSize, uint32 lBaseSize, uint32 lOffset, int32 lSamples,
    EStreamKind eKind, uint32 lAnim)
{
    static const char *const s_apszKind[] = { "state", "quaternion", "ground", "pose" };
    const char *pszKind = s_apszKind[eKind];
    if (lOffset >= lDataSize)
        return Fail(Ctx, "animation %u: %s stream at 0x%x outside m_Data", lAnim, pszKind, lOffset);
    const uint8 *p = pBase + lOffset;
    uint32 lLeft = lDataSize - lOffset;
    uint32 lChannels = p[0];
    uint32 lHead = 1 + 3 * lChannels;
    lHead += lHead & 1;
    if (lHead + 6 > lLeft)
        return Fail(Ctx, "animation %u: %s stream header truncated", lAnim, pszKind);
    const uint8 *pIds = p + 1;
    const uint8 *pLps = pIds + 2 * lChannels;
    uint32 lHeadersSize = PortReadU16LE(p + lHead + 2);
    uint32 lKeyFrameSize = PortReadU16LE(p + lHead + 4);
    uint32 lSlots = (static_cast<uint32>(lSamples) + 7) >> 3;
    uint32 lHeaders = lHead + 6;
    uint32 lOffsets = lHeaders + 2 * lHeadersSize;
    uint32 lKeys = lOffsets + 2 * (lSlots + 1);
    if (lKeys > lLeft)
        return Fail(Ctx, "animation %u: %s stream tables truncated", lAnim, pszKind);
    uint32 lEnd = lKeys + 2 * PortReadU16LE(p + lOffsets + 2 * lSlots);
    if (lEnd > lLeft)
        return Fail(Ctx, "animation %u: %s stream ends past m_Data", lAnim, pszKind);
    for (uint32 c = 0; c < lChannels; c++) {
        uint32 lId = PortReadU16LE(pIds + 2 * c);
        uint32 lType = pLps[c] & 0xf;
        if (lType >= STREAM_TYPES)
            return Fail(Ctx, "animation %u: %s channel %u has type %u", lAnim, pszKind, c, lType);
        bool bIdOk = eKind == STREAM_STATE ? lId < STATE_IDS
            : eKind == STREAM_QUATS        ? lId < BONE_IDS
            : eKind == STREAM_GROUND       ? lId == GROUND_BONE_ID
                                           : lId < POSE_IDS;
        if (!bIdOk)
            return Fail(Ctx, "animation %u: %s channel %u has id %u", lAnim, pszKind, c, lId);
        if (eKind == STREAM_STATE && Ctx.pReport) {
            Ctx.pReport->lStateChannels++;
            if ((pLps[c] >> 4) == 14)
                Ctx.pReport->lStateChannels14++;
        }
    }
    for (uint32 s = 0; s < lSlots; s++) {
        if (PortReadU16LE(p + lOffsets + 2 * s) > PortReadU16LE(p + lOffsets + 2 * (s + 1)))
            return Fail(Ctx, "animation %u: %s block offsets decrease", lAnim, pszKind);
    }

    SStream S = { pBase, lBaseSize, true };
    const uint32 lStreamBit = lOffset * 8;
    for (uint32 lSlot = 0; lSlot < lSlots && S.bOk; lSlot++) {
        uint32 lWrap = lSlot == lSlots - 1 ? static_cast<uint32>(lSamples) - lSlot * 8 : 8;
        uint32 lKey1 = 2 * PortReadU16LE(p + lOffsets + 2 * lSlot);
        uint32 lKey2 = lSlot == lSlots - 1 ? lKey1 : 2 * PortReadU16LE(p + lOffsets + 2 * (lSlot + 1));
        SBits Headers = { lStreamBit + lHeaders * 8, lStreamBit + lOffsets * 8 };
        SBits Key1 = { lStreamBit + (lKeys + lKey1) * 8, lStreamBit + lEnd * 8 };
        SBits Key2 = { lStreamBit + (lKeys + lKey2) * 8, lStreamBit + lEnd * 8 };
        SBits Deltas = { lStreamBit + (lKeys + lKey1 + lKeyFrameSize) * 8, lStreamBit + lEnd * 8 };
        for (uint32 c = 0; c < lChannels && S.bOk; c++) {
            uint32 lType = pLps[c] & 0xf;
            uint32 lBits = pLps[c] >> 4;
            uint32 lQuatBits = lBits;
            uint32 lFloats = lType == 3 ? 0 : lType < 3 ? 1
                                                        : 3;
            bool bQuat = lType >= 3;
            if (lType == 2) {
                GetBits(S, Headers, 16);
                GetBits(S, Headers, 16);
            } else if (lType >= 4) {
                lQuatBits = 12;
            }
            if (bQuat) {
                if (!(GetBits(S, Headers, 4) & 1)) {
                    GetBits(S, Key1, 3);
                    GetBits(S, Key2, 3);
                    for (uint32 f = 0; f + 1 < lWrap; f++)
                        GetBits(S, Deltas, 3);
                }
                for (uint32 k = 0; k < 3; k++) {
                    if (GetBits(S, Headers, lQuatBits + 1) & 1)
                        continue;
                    uint32 lBand = GetBits(S, Headers, 4) + 1;
                    GetBits(S, Key1, lBand);
                    GetBits(S, Key2, lBand);
                    uint32 lLocal = GetBits(S, Deltas, 4);
                    for (uint32 f = 0; f + 1 < lWrap; f++)
                        GetBits(S, Deltas, lLocal);
                }
            }
            for (uint32 k = 0; k < lFloats; k++) {
                if (GetBits(S, Headers, lBits + 1) & 1)
                    continue;
                uint32 lBand = GetBits(S, Headers, 4) + 1;
                GetBits(S, Key1, lBand);
                GetBits(S, Key2, lBand);
                uint32 lLocal = GetBits(S, Deltas, 4);
                for (uint32 f = 0; f + 1 < lWrap; f++)
                    GetBits(S, Deltas, lLocal);
            }
        }
    }
    if (!S.bOk)
        return Fail(Ctx, "animation %u: %s stream reads past its end", lAnim, pszKind);
    return true;
}

bool CheckRange(uint32 lOffset, uint64 lLength, uint32 lLimit)
{
    return lOffset <= lLimit && lLength <= lLimit - lOffset;
}

// Chunk 4: the 13 manager words, the headers, m_Data, the name lists
// (Animation::Manager::LoadDataBlock) and every stream a header names.
bool CheckDatabase(SContext &Ctx, const SChunk &Chunk, const SChunk &MetaKeys)
{
    const uint8 *pBase = Ctx.pData + Chunk.lData;
    uint32 lSize = Chunk.lEnd - Chunk.lData;
    // Bytes a three-byte bit read may touch: the rest of the member.
    uint32 lReadable = static_cast<uint32>(Ctx.lSize) - Chunk.lData;
    if (lSize < 4 * MANAGER_WORDS)
        return Fail(Ctx, "animation database truncated");
    int32 alWords[MANAGER_WORDS];
    for (int i = 0; i < MANAGER_WORDS; i++) {
        alWords[i] = PortReadS32LE(pBase + 4 * i);
        if (i < 8 && alWords[i] < 0)
            return Fail(Ctx, "animation database word %d is %d", i, alWords[i]);
    }
    uint32 lAnimCount = alWords[0];
    uint32 lPos = alWords[1];
    uint64 lNeeded = 4ull * MANAGER_WORDS + static_cast<uint64>(lAnimCount) * HEADER_SIZE + lPos +
        static_cast<uint32>(alWords[2]) + static_cast<uint32>(alWords[3]) + static_cast<uint32>(alWords[4]);
    if (lNeeded > lSize)
        return Fail(Ctx, "animation database: %llu bytes of arrays in %u", static_cast<unsigned long long>(lNeeded), lSize);
    const uint8 *pHeaders = pBase + 4 * MANAGER_WORDS;
    const uint8 *pStreams = pHeaders + lAnimCount * HEADER_SIZE;
    const uint8 *pAnimNames = pStreams + lPos + alWords[2];
    // LoadDataBlock walks one NUL-terminated name per header.
    uint32 lAnimNamesSize = alWords[3];
    uint32 lName = 0;
    for (uint32 i = 0; i < lAnimCount; i++) {
        const void *pEnd = lName < lAnimNamesSize ? memchr(pAnimNames + lName, 0, lAnimNamesSize - lName) : 0;
        if (!pEnd)
            return Fail(Ctx, "animation %u has no name", i);
        lName = static_cast<uint32>(static_cast<const uint8 *>(pEnd) - pAnimNames) + 1;
    }
    uint32 lStreamBase = static_cast<uint32>(pStreams - pBase);
    uint32 lMetaSize = MetaKeys.lEnd - MetaKeys.lData;
    const uint8 *pMeta = Ctx.pData + MetaKeys.lData;
    if (Ctx.pReport)
        Ctx.pReport->lAnimations = lAnimCount;
    for (uint32 i = 0; i < lAnimCount; i++) {
        const uint8 *h = pHeaders + i * HEADER_SIZE;
        int32 lFrames = static_cast<int16>(PortReadU16LE(h + HEADER_FRAMES));
        int32 lMask = PortReadS32LE(h + HEADER_MASK);
        int32 lState = PortReadS32LE(h + HEADER_STATE_OFFSET);
        int32 lQuats = PortReadS32LE(h + HEADER_QUAT_OFFSET);
        int32 lGround = PortReadS32LE(h + HEADER_GROUND_OFFSET);
        int32 lMetaOffset = PortReadS32LE(h + HEADER_META_OFFSET);
        int32 lPose = PortReadS32LE(h + HEADER_POSE_OFFSET);
        if (lFrames < 1)
            return Fail(Ctx, "animation %u has %d frames", i, lFrames);
        if (lMetaOffset != -1) {
            if (lMetaOffset < 0 || !CheckRange(lMetaOffset, 16, lMetaSize))
                return Fail(Ctx, "animation %u: meta keys at 0x%x outside chunk 8", i, lMetaOffset);
            uint64 lKeys = PortReadU32LE(pMeta + lMetaOffset);
            if (!CheckRange(lMetaOffset, 16 * (lKeys + 1), lMetaSize))
                return Fail(Ctx, "animation %u: %llu meta keys overrun chunk 8", i, static_cast<unsigned long long>(lKeys));
        }
        if (lMask & HEADERMASK_HAS_UNCOMPRESSED) {
            // DePackUncompressed, GetGround, HasBone: int32 bone count and ids
            // at m_StateOffset, QuatPos[bones][frames] at m_QuatOffset.
            if (lState < 0 || lQuats < 0 || !CheckRange(lState, 4, lPos))
                return Fail(Ctx, "animation %u: uncompressed bone list outside m_Data", i);
            uint32 lBones = PortReadU32LE(pStreams + lState);
            if (!CheckRange(lState, 4 + 4ull * lBones, lPos) ||
                !CheckRange(lQuats, static_cast<uint64>(QUAT_POS_SIZE) * lBones * lFrames, lPos))
                return Fail(Ctx, "animation %u: uncompressed data outside m_Data", i);
            for (uint32 b = 0; b < lBones; b++) {
                if (PortReadU32LE(pStreams + lState + 4 + 4 * b) >= BONE_IDS)
                    return Fail(Ctx, "animation %u: uncompressed bone id out of range", i);
            }
            if (Ctx.pReport)
                Ctx.pReport->lUncompressed++;
            continue;
        }
        // The engine reads a stream when its offset is not -1 (DePackQuats and
        // DePackState also test the mask), so check every present one.
        const int32 alOffsets[4] = { lState, lQuats, lGround, lPose };
        for (int k = 0; k < 4; k++) {
            if (alOffsets[k] == -1)
                continue;
            if (alOffsets[k] < 0)
                return Fail(Ctx, "animation %u: stream offset %d", i, alOffsets[k]);
            if (!CheckStream(Ctx, pStreams, lPos, lReadable - lStreamBase, alOffsets[k], lFrames, static_cast<EStreamKind>(k), i))
                return false;
            if (Ctx.pReport) {
                uint32 *apCounts[4] = { &Ctx.pReport->lStateStreams, &Ctx.pReport->lQuatStreams,
                    &Ctx.pReport->lGroundStreams, &Ctx.pReport->lPoseStreams };
                (*apCounts[k])++;
            }
        }
    }
    return true;
}

// A chunk 6 variation buffer (ZAnimVariationBuffer, src/engine/zstdlib/zanimfile.cpp).
bool CheckVariations(SContext &Ctx, const SChunk &Chunk, uint32 lAnimCount)
{
    const uint8 *p = Ctx.pData + Chunk.lData;
    uint32 lSize = Chunk.lEnd - Chunk.lData;
    const void *pNameEnd = memchr(p, 0, lSize);
    if (!pNameEnd)
        return Fail(Ctx, "variation buffer at 0x%x has no name", Chunk.lPos);
    uint32 lPos = (static_cast<uint32>(static_cast<const uint8 *>(pNameEnd) - p) + 1 + 3) & ~3u;
    if (!CheckRange(lPos, 4, lSize))
        return Fail(Ctx, "variation buffer at 0x%x truncated", Chunk.lPos);
    uint32 lBuffer = lPos;
    uint32 lLists = PortReadU32LE(p + lPos);
    lPos += 4;
    // Where each list starts, relative to lBuffer: a template must name one, or
    // the merge's walk (BuildVariations) reads pairs out of step.
    uint8 *pStarts = static_cast<uint8 *>(calloc(lSize / 4 + 1, 1));
    if (!pStarts)
        return Fail(Ctx, "out of memory");
    for (uint32 l = 0; l < lLists; l++) {
        if (CheckRange(lPos, 8, lSize))
            pStarts[(lPos - lBuffer) / 4] = 1;
        for (;;) {
            if (!CheckRange(lPos, 8, lSize)) {
                free(pStarts);
                return Fail(Ctx, "variation buffer at 0x%x: list %u truncated", Chunk.lPos, l);
            }
            uint32 lFlags = PortReadU32LE(p + lPos);
            uint32 lAnim = PortReadU32LE(p + lPos + 4);
            lPos += 8;
            if (lAnim >= lAnimCount) {
                free(pStarts);
                return Fail(Ctx, "variation buffer at 0x%x: animation index %u of %u", Chunk.lPos, lAnim, lAnimCount);
            }
            if (!lFlags)
                break;
        }
    }
    // FindAnimListStart: one word, then the template count and offsets.
    if (!CheckRange(lPos, 8, lSize)) {
        free(pStarts);
        return Fail(Ctx, "variation buffer at 0x%x: template list truncated", Chunk.lPos);
    }
    uint32 lTemplates = PortReadU32LE(p + lPos + 4);
    if (!CheckRange(lPos + 8, 4ull * lTemplates, lSize)) {
        free(pStarts);
        return Fail(Ctx, "variation buffer at 0x%x: %u templates", Chunk.lPos, lTemplates);
    }
    uint32 lListsEnd = lPos;
    for (uint32 t = 0; t < lTemplates; t++) {
        int32 lOffset = PortReadS32LE(p + lPos + 8 + 4 * t);
        if (lOffset != -1 && (lOffset < 4 || static_cast<uint32>(lOffset) + 8 > lListsEnd - lBuffer || (lOffset & 3) || !pStarts[static_cast<uint32>(lOffset) / 4])) {
            free(pStarts);
            return Fail(Ctx, "variation buffer at 0x%x: template %u at %d is no list's start", Chunk.lPos, t, lOffset);
        }
    }
    free(pStarts);
    if (Ctx.pReport)
        Ctx.pReport->lVariationBuffers++;
    return true;
}

// Chunk 7 (ZAnimTemplatesNames): count, {name offset, template id} pairs, names.
bool CheckTemplates(SContext &Ctx, const SChunk &Chunk)
{
    const uint8 *p = Ctx.pData + Chunk.lData;
    uint32 lSize = Chunk.lEnd - Chunk.lData;
    if (lSize < 4)
        return Fail(Ctx, "template names truncated");
    uint32 lCount = PortReadU32LE(p);
    if (!CheckRange(4, 8ull * lCount, lSize))
        return Fail(Ctx, "template names: %u entries", lCount);
    uint32 lNames = 4 + 8 * lCount;
    for (uint32 i = 0; i < lCount; i++) {
        uint32 lOffset = PortReadU32LE(p + 4 + 8 * i);
        if (lOffset >= lSize - lNames || !memchr(p + lNames + lOffset, 0, lSize - lNames - lOffset))
            return Fail(Ctx, "template name %u at 0x%x outside chunk 7", i, lOffset);
    }
    return true;
}

bool Check(SContext &Ctx)
{
    if (Ctx.lSize < 16 || Ctx.lSize > MAX_MEMBER_SIZE)
        return Fail(Ctx, "member size %llu", static_cast<unsigned long long>(Ctx.lSize));
    SChunk Root;
    if (!ParseChunk(Ctx, 0, static_cast<uint32>(Ctx.lSize), 0, &Root))
        return false;
    if (Root.lName != ANM_ROOT_NAME || (PortReadU32LE(Ctx.pData + 4) & CHUNK_TYPE_MASK) != CHUNK_CHILDREN)
        return Fail(Ctx, "root chunk is not ANM with children");
    SChunk Database, MetaKeys, MetaStrings, Templates;
    bool bDatabase = FindRootChild(Ctx, Root, CHUNK_ANIMATIONS, &Database);
    if (Ctx.pReport && Ctx.pReport->szError[0])
        return false;
    // LoadDataBlock dereferences chunks 8 and 9 whenever an ANM is loaded.
    if (!FindRootChild(Ctx, Root, CHUNK_META_KEYS, &MetaKeys) || !FindRootChild(Ctx, Root, CHUNK_META_STRINGS, &MetaStrings))
        return Fail(Ctx, "chunk 8 or 9 missing");
    uint32 lAnimCount = 0;
    if (bDatabase) {
        if (!CheckDatabase(Ctx, Database, MetaKeys))
            return false;
        lAnimCount = PortReadU32LE(Ctx.pData + Database.lData);
    }
    if (FindRootChild(Ctx, Root, CHUNK_TEMPLATES, &Templates) && !CheckTemplates(Ctx, Templates))
        return false;
    uint32 lChildren = PortReadU32LE(Ctx.pData + 12);
    uint32 lPos = 16;
    for (uint32 i = 0; i < lChildren; i++) {
        SChunk Child;
        if (!ParseChunk(Ctx, lPos, Root.lData, 1, &Child))
            return false;
        if (Child.lName == CHUNK_VARIATIONS && !CheckVariations(Ctx, Child, lAnimCount))
            return false;
        lPos = Child.lEnd;
    }
    return true;
}

// Rewrites (or counts) every non-zero m_SoundIndex in a checked member.
bool RemapSoundIndices(SContext &Ctx, uint8 *pOut, PcAnimSoundIndexRemap pRemap, void *pRemapContext)
{
    SChunk Root, Database;
    if (!ParseChunk(Ctx, 0, static_cast<uint32>(Ctx.lSize), 0, &Root) || !FindRootChild(Ctx, Root, CHUNK_ANIMATIONS, &Database))
        return true;
    uint32 lAnimCount = PortReadU32LE(Ctx.pData + Database.lData);
    uint32 lHeaders = Database.lData + 4 * MANAGER_WORDS;
    for (uint32 i = 0; i < lAnimCount; i++) {
        uint32 lField = lHeaders + i * HEADER_SIZE + HEADER_SOUND_INDEX;
        int32 lIndex = PortReadS32LE(Ctx.pData + lField);
        if (!lIndex)
            continue;
        if (Ctx.pReport)
            Ctx.pReport->lSoundIndices++;
        if (!pRemap)
            continue;
        int32 lNew;
        if (!pRemap(pRemapContext, lIndex, &lNew))
            return Fail(Ctx, "animation %u: sound index 0x%x has no converted Seq", i, lIndex);
        pOut[lField] = static_cast<uint8>(lNew);
        pOut[lField + 1] = static_cast<uint8>(lNew >> 8);
        pOut[lField + 2] = static_cast<uint8>(lNew >> 16);
        pOut[lField + 3] = static_cast<uint8>(lNew >> 24);
    }
    return true;
}

} // namespace

bool PcCheckAnimations(const uint8 *pData, size_t lSize, SPcAnimationsReport *pReport)
{
    if (pReport)
        memset(pReport, 0, sizeof(*pReport));
    SContext Ctx = { pData, lSize, pReport };
    if (!pData)
        return Fail(Ctx, "no data");
    return Check(Ctx);
}

bool PcConvertAnimations(const uint8 *pData, size_t lSize, PcAnimSoundIndexRemap pRemap, void *pRemapContext,
    uint8 **ppOut, size_t *plOut, SPcAnimationsReport *pReport)
{
    *ppOut = 0;
    *plOut = 0;
    if (!PcCheckAnimations(pData, lSize, pReport))
        return false;
    SContext Ctx = { pData, lSize, pReport };
    uint8 *pOut = static_cast<uint8 *>(malloc(lSize));
    if (!pOut)
        return Fail(Ctx, "out of memory");
    memcpy(pOut, pData, lSize);
    if (!RemapSoundIndices(Ctx, pOut, pRemap, pRemapContext)) {
        free(pOut);
        return false;
    }
    *ppOut = pOut;
    *plOut = lSize;
    return true;
}
