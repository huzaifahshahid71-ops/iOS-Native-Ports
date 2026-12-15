// pc_animations: the PC scene's animations merged into the PS2 scene's
// (PcMergeAnimations, pcanimations.h; docs/internals/formats/anm.md, "The PC
// animations in the PS2 game"). Both members pass PcCheckAnimations first,
// so every offset read below lies inside its member. Everything is read and
// written byte by byte (little-endian).
#include "engine/system/_sdl/pcdata/pcanimations.h"
#include "engine/system/_sdl/pcdata/pcanimformat.h"
#include "engine/system/_sdl/pcdata/pcerror.h"
#include "engine/system/_sdl/portbytes.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {

using namespace PcAnimFormat;

enum {
    NO_INDEX = -1
};

// The four stream offsets of a header, in the order the merge handles them.
const uint32 s_alStreamFields[4] = { HEADER_STATE_OFFSET, HEADER_QUAT_OFFSET, HEADER_GROUND_OFFSET, HEADER_POSE_OFFSET };

// ---------------------------------------------------------------------------
// A growing malloc'd byte buffer; bOk turns false when an allocation fails.

struct SBuffer {
    uint8 *p;
    size_t lSize;
    size_t lCapacity;
    bool bOk;
};

void BufInit(SBuffer &B)
{
    B.p = 0;
    B.lSize = 0;
    B.lCapacity = 0;
    B.bOk = true;
}

bool BufReserve(SBuffer &B, size_t lMore)
{
    if (!B.bOk)
        return false;
    if (B.lSize + lMore <= B.lCapacity)
        return true;
    size_t lCapacity = B.lCapacity ? B.lCapacity : 4096;
    while (lCapacity < B.lSize + lMore)
        lCapacity *= 2;
    uint8 *p = static_cast<uint8 *>(realloc(B.p, lCapacity));
    if (!p) {
        B.bOk = false;
        return false;
    }
    B.p = p;
    B.lCapacity = lCapacity;
    return true;
}

void BufPut(SBuffer &B, const void *pData, size_t lLength)
{
    if (lLength && BufReserve(B, lLength)) {
        memcpy(B.p + B.lSize, pData, lLength);
        B.lSize += lLength;
    }
}

void BufZero(SBuffer &B, size_t lLength)
{
    if (lLength && BufReserve(B, lLength)) {
        memset(B.p + B.lSize, 0, lLength);
        B.lSize += lLength;
    }
}

void BufPut32(SBuffer &B, uint32 lValue)
{
    uint8 a[4];
    PortWriteU32LE(a, lValue);
    BufPut(B, a, 4);
}

void BufAlign(SBuffer &B, size_t lAlign)
{
    BufZero(B, (lAlign - B.lSize % lAlign) % lAlign);
}

// A plain CHUNKFILE: name, size word, the data padded to 4 bytes.
void BufPutPlainChunk(SBuffer &B, uint32 lName, const SBuffer &Data)
{
    uint32 lPadded = static_cast<uint32>((Data.lSize + 3) & ~static_cast<size_t>(3));
    BufPut32(B, lName);
    BufPut32(B, 8 + lPadded);
    BufPut(B, Data.p, Data.lSize);
    BufZero(B, lPadded - Data.lSize);
}

// ---------------------------------------------------------------------------
// A checked member, as the merge reads it

struct SChunk {
    uint32 lName;
    uint32 lPos;
    uint32 lEnd;
    uint32 lData;
};

SChunk ChunkAt(const uint8 *pFile, uint32 lPos)
{
    SChunk C;
    uint32 lTotal = PortReadU32LE(pFile + lPos + 4);
    C.lName = PortReadU32LE(pFile + lPos);
    C.lPos = lPos;
    C.lEnd = lPos + (lTotal & CHUNK_SIZE_MASK);
    C.lData = (lTotal & CHUNK_TYPE_MASK) ? lPos + PortReadU32LE(pFile + lPos + 8) : lPos + 8;
    return C;
}

// The first lCount NUL-terminated names of a list of lSize bytes (fewer if
// the list ends first), and where the last one ends.
const char **ReadNames(const uint8 *p, uint32 lSize, uint32 lCount, uint32 *plFound, uint32 *plEnd)
{
    const char **pp = static_cast<const char **>(malloc(sizeof(char *) * (lCount + 1)));
    uint32 lPos = 0, n = 0;
    if (pp) {
        while (n < lCount && lPos < lSize) {
            const void *pEnd = memchr(p + lPos, 0, lSize - lPos);
            if (!pEnd)
                break;
            pp[n++] = reinterpret_cast<const char *>(p + lPos);
            lPos = static_cast<uint32>(static_cast<const uint8 *>(pEnd) - p) + 1;
        }
    }
    *plFound = n;
    *plEnd = lPos;
    return pp;
}

struct SAnmView {
    const uint8 *pFile;
    SChunk Root;
    SChunk *pChildren;
    uint32 lChildren;
    int32 lDatabase, lTemplates, lMetaKeys, lMetaStrings;   // child indices, or -1
    int32 alWords[MANAGER_WORDS];
    const uint8 *pHeaders;
    const uint8 *pStreams;
    uint32 lPos;
    const uint8 *pBoneNames, *pAnimNames, *pPoseNames;
    const char **ppBones, **ppAnims, **ppPoses;
    uint32 lBones, lAnims, lPoses;
    uint32 lAnimNamesEnd;
};

void ViewFree(SAnmView &V)
{
    free(V.pChildren);
    free(V.ppBones);
    free(V.ppAnims);
    free(V.ppPoses);
    memset(&V, 0, sizeof(V));
}

bool ViewOpen(const uint8 *pFile, SAnmView &V)
{
    memset(&V, 0, sizeof(V));
    V.pFile = pFile;
    V.lDatabase = V.lTemplates = V.lMetaKeys = V.lMetaStrings = NO_INDEX;
    V.Root = ChunkAt(pFile, 0);
    if ((PortReadU32LE(pFile + 4) & CHUNK_TYPE_MASK) != CHUNK_CHILDREN)
        return false;
    uint32 lChildren = PortReadU32LE(pFile + 12);
    V.pChildren = static_cast<SChunk *>(malloc(sizeof(SChunk) * (lChildren + 1)));
    if (!V.pChildren)
        return false;
    uint32 lPos = 16;
    for (uint32 i = 0; i < lChildren; i++) {
        SChunk &Child = V.pChildren[i];
        Child = ChunkAt(pFile, lPos);
        int32 *plIndex = Child.lName == CHUNK_ANIMATIONS ? &V.lDatabase
            : Child.lName == CHUNK_TEMPLATES             ? &V.lTemplates
            : Child.lName == CHUNK_META_KEYS             ? &V.lMetaKeys
            : Child.lName == CHUNK_META_STRINGS          ? &V.lMetaStrings
                                                         : 0;
        if (plIndex && *plIndex == NO_INDEX)
            *plIndex = static_cast<int32>(i);
        lPos = Child.lEnd;
    }
    V.lChildren = lChildren;
    if (V.lDatabase == NO_INDEX || V.lMetaKeys == NO_INDEX || V.lMetaStrings == NO_INDEX)
        return false;
    const SChunk &Db = V.pChildren[V.lDatabase];
    // ANM chunks are plain on the disc; a database inside another kind is
    // not something this merge rebuilds.
    if ((PortReadU32LE(pFile + Db.lPos + 4) & CHUNK_TYPE_MASK) != 0)
        return false;
    const uint8 *pDb = pFile + Db.lData;
    for (int i = 0; i < MANAGER_WORDS; i++)
        V.alWords[i] = PortReadS32LE(pDb + 4 * i);
    V.lAnims = V.alWords[0];
    V.lPos = V.alWords[1];
    V.pHeaders = pDb + 4 * MANAGER_WORDS;
    V.pStreams = V.pHeaders + V.lAnims * HEADER_SIZE;
    V.pBoneNames = V.pStreams + V.lPos;
    V.pAnimNames = V.pBoneNames + V.alWords[2];
    V.pPoseNames = V.pAnimNames + V.alWords[3];
    uint32 lFound = 0, lEnd = 0;
    V.ppBones = ReadNames(V.pBoneNames, V.alWords[2], V.alWords[5], &V.lBones, &lEnd);
    V.ppAnims = ReadNames(V.pAnimNames, V.alWords[3], V.lAnims, &lFound, &V.lAnimNamesEnd);
    V.ppPoses = ReadNames(V.pPoseNames, V.alWords[4], V.alWords[7], &V.lPoses, &lEnd);
    return V.ppBones && V.ppAnims && V.ppPoses && lFound == V.lAnims;
}

const uint8 *Header(const SAnmView &V, uint32 i)
{
    return V.pHeaders + i * HEADER_SIZE;
}

int32 HeaderWord(const SAnmView &V, uint32 i, uint32 lField)
{
    return PortReadS32LE(Header(V, i) + lField);
}

int32 HeaderFrames(const SAnmView &V, uint32 i)
{
    return static_cast<int16>(PortReadU16LE(Header(V, i) + HEADER_FRAMES));
}

// The bytes of a stream of lFrames samples at lOffset in m_Data: header,
// tables and key data (PcCheckAnimations has walked it).
uint32 StreamLength(const SAnmView &V, uint32 lOffset, int32 lFrames)
{
    const uint8 *p = V.pStreams + lOffset;
    uint32 lChannels = p[0];
    uint32 lHead = 1 + 3 * lChannels;
    lHead += lHead & 1;
    uint32 lOffsets = lHead + 6 + 2 * PortReadU16LE(p + lHead + 2);
    uint32 lSlots = (static_cast<uint32>(lFrames) + 7) >> 3;
    return lOffsets + 2 * (lSlots + 1) + 2 * PortReadU16LE(p + lOffsets + 2 * lSlots);
}

// The same channel ids with the same types, in the same order.
bool SameChannels(const uint8 *pA, const uint8 *pB)
{
    uint32 n = pA[0];
    if (pB[0] != n || memcmp(pA + 1, pB + 1, 2 * n))
        return false;
    for (uint32 c = 0; c < n; c++) {
        if ((pA[1 + 2 * n + c] & 0xf) != (pB[1 + 2 * n + c] & 0xf))
            return false;
    }
    return true;
}

// A stable bottom-up merge sort of indices by name (strcmp).
void SortByName(int32 *pIndex, uint32 n, const char *const *ppNames, int32 *pScratch)
{
    int32 *pFrom = pIndex, *pTo = pScratch;
    for (uint32 lWidth = 1; lWidth < n; lWidth *= 2) {
        for (uint32 lLow = 0; lLow < n; lLow += 2 * lWidth) {
            uint32 lMid = lLow + lWidth < n ? lLow + lWidth : n;
            uint32 lHigh = lLow + 2 * lWidth < n ? lLow + 2 * lWidth : n;
            uint32 a = lLow, b = lMid, o = lLow;
            while (a < lMid && b < lHigh)
                pTo[o++] = strcmp(ppNames[pFrom[b]], ppNames[pFrom[a]]) < 0 ? pFrom[b++] : pFrom[a++];
            while (a < lMid)
                pTo[o++] = pFrom[a++];
            while (b < lHigh)
                pTo[o++] = pFrom[b++];
        }
        int32 *pSwap = pFrom;
        pFrom = pTo;
        pTo = pSwap;
    }
    if (pFrom != pIndex)
        memcpy(pIndex, pFrom, sizeof(int32) * n);
}

// Pairs the k-th animation of a name in A with the k-th of that name in B.
bool PairByName(const SAnmView &A, const SAnmView &B, int32 *pAtoB, int32 *pBtoA)
{
    int32 *pSa = static_cast<int32 *>(malloc(sizeof(int32) * (A.lAnims + 1)));
    int32 *pSb = static_cast<int32 *>(malloc(sizeof(int32) * (B.lAnims + 1)));
    int32 *pScratch = static_cast<int32 *>(malloc(sizeof(int32) * (A.lAnims + B.lAnims + 1)));
    bool bOk = pSa && pSb && pScratch;
    if (bOk) {
        for (uint32 i = 0; i < A.lAnims; i++) {
            pSa[i] = static_cast<int32>(i);
            pAtoB[i] = NO_INDEX;
        }
        for (uint32 i = 0; i < B.lAnims; i++) {
            pSb[i] = static_cast<int32>(i);
            pBtoA[i] = NO_INDEX;
        }
        SortByName(pSa, A.lAnims, A.ppAnims, pScratch);
        SortByName(pSb, B.lAnims, B.ppAnims, pScratch);
        uint32 a = 0, b = 0;
        while (a < A.lAnims && b < B.lAnims) {
            int lCompare = strcmp(A.ppAnims[pSa[a]], B.ppAnims[pSb[b]]);
            if (lCompare < 0) {
                a++;
            } else if (lCompare > 0) {
                b++;
            } else {
                pAtoB[pSa[a]] = pSb[b];
                pBtoA[pSb[b]] = pSa[a];
                a++;
                b++;
            }
        }
    }
    free(pSa);
    free(pSb);
    free(pScratch);
    return bOk;
}

int32 FindName(const char *const *ppNames, uint32 n, const char *pszName)
{
    for (uint32 i = 0; i < n; i++) {
        if (!strcmp(ppNames[i], pszName))
            return static_cast<int32>(i);
    }
    return NO_INDEX;
}

// ---------------------------------------------------------------------------
// Streams

enum EStreamCopy {
    COPY_AS_IS,         // PS2 streams and PC state streams
    COPY_BONES,         // PC quaternion and ground streams: bone ids to the PS2 list
    COPY_POSES          // PC pose streams: pose ids to the PS2 list
};

uint32 StreamCopyKind(int lField)
{
    return lField == 0 ? COPY_AS_IS : lField == 3 ? COPY_POSES
                                                  : COPY_BONES;
}

// A stream copied into the merged m_Data.
struct SStreamCopy {
    uint32 lOffset;     // in the source m_Data
    uint32 lLength;
    uint32 lCopy;       // EStreamCopy
    uint32 lState;      // used as a state stream (for m_StateSize)
    uint32 lNew;        // in the merged m_Data
};

int CompareStreamCopies(const void *pA, const void *pB)
{
    const SStreamCopy &A = *static_cast<const SStreamCopy *>(pA), &B = *static_cast<const SStreamCopy *>(pB);
    if (A.lOffset != B.lOffset)
        return A.lOffset < B.lOffset ? -1 : 1;
    return A.lCopy < B.lCopy ? -1 : A.lCopy > B.lCopy ? 1
                                                      : 0;
}

// Sorts by offset and merges duplicates (headers share streams).
uint32 UniqueStreams(SStreamCopy *p, uint32 n)
{
    qsort(p, n, sizeof(SStreamCopy), CompareStreamCopies);
    uint32 lOut = 0;
    for (uint32 i = 0; i < n; i++) {
        if (lOut && p[lOut - 1].lOffset == p[i].lOffset && p[lOut - 1].lCopy == p[i].lCopy) {
            if (p[i].lLength > p[lOut - 1].lLength)
                p[lOut - 1].lLength = p[i].lLength;
            p[lOut - 1].lState |= p[i].lState;
            continue;
        }
        p[lOut++] = p[i];
    }
    return lOut;
}

uint32 FindStream(const SStreamCopy *p, uint32 n, uint32 lOffset, uint32 lCopy)
{
    SStreamCopy Key;
    memset(&Key, 0, sizeof(Key));
    Key.lOffset = lOffset;
    Key.lCopy = lCopy;
    const SStreamCopy *pFound = static_cast<const SStreamCopy *>(bsearch(&Key, p, n, sizeof(SStreamCopy), CompareStreamCopies));
    return pFound ? pFound->lNew : 0;
}

void AddStream(SStreamCopy *p, uint32 &n, uint32 lOffset, uint32 lLength, uint32 lCopy, bool bState)
{
    p[n].lOffset = lOffset;
    p[n].lLength = lLength;
    p[n].lCopy = lCopy;
    p[n].lState = bState;
    p[n].lNew = 0;
    n++;
}

// The id a PC channel takes in the PS2 lists, by name, or -1. Bone ids
// past the PC list are Animation::EBoneID values, the same on both.
int32 MapChannelId(const SAnmView &Pc, const SAnmView &Ps2, uint32 lId, uint32 lCopy)
{
    if (lCopy == COPY_POSES)
        return lId < Pc.lPoses ? FindName(Ps2.ppPoses, Ps2.lPoses, Pc.ppPoses[lId]) : NO_INDEX;
    if (lId < Pc.lBones)
        return FindName(Ps2.ppBones, Ps2.lBones, Pc.ppBones[lId]);
    return lId < EBONE_IDS ? static_cast<int32>(lId) : NO_INDEX;
}

bool ChannelsMap(const SAnmView &Pc, const SAnmView &Ps2, uint32 lOffset, uint32 lCopy, bool bGround)
{
    const uint8 *p = Pc.pStreams + lOffset;
    for (uint32 c = 0; c < p[0]; c++) {
        int32 lId = MapChannelId(Pc, Ps2, PortReadU16LE(p + 1 + 2 * c), lCopy);
        if (lId < 0 || lId >= (lCopy == COPY_POSES ? POSE_IDS : BONE_IDS) || (bGround && lId != GROUND_BONE_ID))
            return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// m_SoundIndex: a byte offset into the scene's .SND, whose PC layout differs.
// The PS2 offset of a PC one is the one paired animations agree on.

struct SSoundPair {
    int32 lPc;
    int32 lPs2;
};

int32 MapSound(const SSoundPair *p, uint32 n, int32 lPc, bool *pbFound)
{
    *pbFound = false;
    int32 lPs2 = 0;
    for (uint32 i = 0; i < n; i++) {
        if (p[i].lPc != lPc)
            continue;
        if (*pbFound && p[i].lPs2 != lPs2) {
            *pbFound = false;
            return 0;
        }
        *pbFound = true;
        lPs2 = p[i].lPs2;
    }
    return lPs2;
}

// ---------------------------------------------------------------------------
// Chunk 7 (count, {name offset, template id} pairs, names) and chunk 6
// (ZAnimVariationBuffer)

struct STemplates {
    const uint8 *p;
    uint32 lCount;
    const char *pNames;
    uint32 lNamesSize;
};

STemplates ReadTemplates(const SAnmView &V)
{
    STemplates T;
    memset(&T, 0, sizeof(T));
    if (V.lTemplates == NO_INDEX)
        return T;
    const SChunk &C = V.pChildren[V.lTemplates];
    T.p = V.pFile + C.lData;
    T.lCount = PortReadU32LE(T.p);
    T.pNames = reinterpret_cast<const char *>(T.p + 4 + 8 * T.lCount);
    T.lNamesSize = C.lEnd - C.lData - 4 - 8 * T.lCount;
    return T;
}

const char *TemplateName(const STemplates &T, uint32 i)
{
    return T.pNames + PortReadU32LE(T.p + 4 + 8 * i);
}

int32 TemplateId(const STemplates &T, uint32 i)
{
    return PortReadS32LE(T.p + 8 + 8 * i);
}

int32 FindTemplate(const STemplates &T, const char *pszName)
{
    for (uint32 i = 0; i < T.lCount; i++) {
        if (!strcmp(TemplateName(T, i), pszName))
            return static_cast<int32>(i);
    }
    return NO_INDEX;
}

struct SVariations {
    const uint8 *pChunkData;    // the collection name
    const uint8 *pBuffer;       // after the 4-byte aligned name
    uint32 lNameSize;
    uint32 lLists;
    uint32 lListsEnd;           // from pBuffer: the word before the template count
    uint32 lTemplates;
    uint32 lRest;               // bytes after the template offsets
};

SVariations ReadVariations(const SAnmView &V, const SChunk &C)
{
    SVariations B;
    B.pChunkData = V.pFile + C.lData;
    uint32 lSize = C.lEnd - C.lData;
    B.lNameSize = (static_cast<uint32>(strlen(reinterpret_cast<const char *>(B.pChunkData))) + 1 + 3) & ~3u;
    B.pBuffer = B.pChunkData + B.lNameSize;
    B.lLists = PortReadU32LE(B.pBuffer);
    uint32 lPos = 4;
    for (uint32 l = 0; l < B.lLists; l++) {
        while (PortReadU32LE(B.pBuffer + lPos))
            lPos += 8;
        lPos += 8;
    }
    B.lListsEnd = lPos;
    B.lTemplates = PortReadU32LE(B.pBuffer + lPos + 4);
    B.lRest = lSize - B.lNameSize - (lPos + 8 + 4 * B.lTemplates);
    return B;
}

int32 VariationOffset(const SVariations &B, uint32 lTemplate)
{
    return lTemplate < B.lTemplates ? PortReadS32LE(B.pBuffer + B.lListsEnd + 8 + 4 * lTemplate) : NO_INDEX;
}

// A template the PC has and the PS2 lacks.
struct SNewTemplate {
    int32 lPcId;
    int32 lId;              // the merged id
    const char *pszName;
    uint32 lLists;          // buffers that got a list for it
    uint32 lNameOffset;     // in the merged chunk 7 names
};

struct STemplateEntry {
    const char *pszName;
    uint32 lNameOffset;
    int32 lId;
};

int CompareTemplateEntries(const void *pA, const void *pB)
{
    return strcmp(static_cast<const STemplateEntry *>(pA)->pszName, static_cast<const STemplateEntry *>(pB)->pszName);
}

// ---------------------------------------------------------------------------
// The merge

struct SMergeState {
    SPcAnimMergeReport *pReport;
    SAnmView Ps2, Pc;
    int32 *pPs2ToPc;        // PS2 index -> PC twin, or -1
    int32 *pPcToPs2;        // PC index -> PS2 twin, or -1
    int32 *pPcToMerged;     // PC index -> merged index, or -1
    uint8 *pbReplace;       // PS2 index: takes the PC state stream
    uint32 lAdded;
    SStreamCopy *pPs2Streams, *pPcStreams;
    uint32 lPs2Streams, lPcStreams;
    SBuffer Data, MetaKeys, Database, Templates;
    SBuffer *pVariations;   // per PS2 root child: a rebuilt chunk 6, or empty
    uint32 lVariations;
    SNewTemplate *pNewTemplates;
    uint32 lNewTemplates;
    SSoundPair *pSounds;
    uint32 lSounds;
};

bool Fail(SMergeState &M, const char *pszFormat, ...)
{
    if (!M.pReport->szError[0]) {
        va_list Args;
        va_start(Args, pszFormat);
        vsnprintf(M.pReport->szError, sizeof(M.pReport->szError), pszFormat, Args);
        va_end(Args);
    }
    return false;
}

void MergeFree(SMergeState &M)
{
    if (M.pVariations) {
        for (uint32 i = 0; i < M.lVariations; i++)
            free(M.pVariations[i].p);
    }
    free(M.pVariations);
    ViewFree(M.Ps2);
    ViewFree(M.Pc);
    free(M.pPs2ToPc);
    free(M.pPcToPs2);
    free(M.pPcToMerged);
    free(M.pbReplace);
    free(M.pPs2Streams);
    free(M.pPcStreams);
    free(M.Data.p);
    free(M.MetaKeys.p);
    free(M.Database.p);
    free(M.Templates.p);
    free(M.pNewTemplates);
    free(M.pSounds);
}

bool IsAppended(const SMergeState &M, uint32 lPc)
{
    return M.pPcToPs2[lPc] < 0 && M.pPcToMerged[lPc] >= 0;
}

// Which PS2 animations take the PC state stream, and which PC animations are
// appended.
void ChooseAnimations(SMergeState &M)
{
    const SAnmView &Ps2 = M.Ps2, &Pc = M.Pc;
    SPcAnimMergeReport &R = *M.pReport;
    const uint8 *pPcMeta = Pc.pFile + Pc.pChildren[Pc.lMetaKeys].lData;
    const uint32 lPcStrings = Pc.pChildren[Pc.lMetaStrings].lEnd - Pc.pChildren[Pc.lMetaStrings].lData;
    for (uint32 j = 0; j < Ps2.lAnims; j++) {
        int32 i = M.pPs2ToPc[j];
        if (i < 0)
            continue;
        R.lPaired++;
        int32 lPs2State = HeaderWord(Ps2, j, HEADER_STATE_OFFSET), lPcState = HeaderWord(Pc, i, HEADER_STATE_OFFSET);
        int32 lMask = HeaderWord(Ps2, j, HEADER_MASK);
        bool bReplace = !(lMask & HEADERMASK_HAS_UNCOMPRESSED) && lMask == HeaderWord(Pc, i, HEADER_MASK) &&
            HeaderFrames(Ps2, j) == HeaderFrames(Pc, i) && lPs2State != -1 && lPcState != -1 &&
            SameChannels(Ps2.pStreams + lPs2State, Pc.pStreams + lPcState);
        M.pbReplace[j] = bReplace;
        if (bReplace)
            R.lStatesReplaced++;
        else
            R.lStatesKept++;
        int32 lPs2Sound = HeaderWord(Ps2, j, HEADER_SOUND_INDEX), lPcSound = HeaderWord(Pc, i, HEADER_SOUND_INDEX);
        if (lPs2Sound && lPcSound) {
            M.pSounds[M.lSounds].lPc = lPcSound;
            M.pSounds[M.lSounds].lPs2 = lPs2Sound;
            M.lSounds++;
        }
    }
    for (uint32 i = 0; i < Pc.lAnims; i++) {
        M.pPcToMerged[i] = M.pPcToPs2[i];
        if (M.pPcToPs2[i] >= 0)
            continue;
        bool bOk = !(HeaderWord(Pc, i, HEADER_MASK) & HEADERMASK_HAS_UNCOMPRESSED);
        int32 lQuats = HeaderWord(Pc, i, HEADER_QUAT_OFFSET), lGround = HeaderWord(Pc, i, HEADER_GROUND_OFFSET);
        int32 lPose = HeaderWord(Pc, i, HEADER_POSE_OFFSET), lMeta = HeaderWord(Pc, i, HEADER_META_OFFSET);
        bOk = bOk && (lQuats == -1 || ChannelsMap(Pc, Ps2, lQuats, COPY_BONES, false));
        bOk = bOk && (lGround == -1 || ChannelsMap(Pc, Ps2, lGround, COPY_BONES, true));
        bOk = bOk && (lPose == -1 || ChannelsMap(Pc, Ps2, lPose, COPY_POSES, false));
        // A meta key string would name the PC chunk 9 (empty on both discs).
        if (bOk && lMeta != -1 && lPcStrings) {
            uint32 lKeys = PortReadU32LE(pPcMeta + lMeta);
            for (uint32 k = 1; k <= lKeys && bOk; k++)
                bOk = PortReadU32LE(pPcMeta + lMeta + META_KEY_SIZE * k + META_KEY_VALUE) != META_VALUE_STRING;
        }
        if (!bOk) {
            R.lSkipped++;
            continue;
        }
        M.pPcToMerged[i] = static_cast<int32>(Ps2.lAnims + M.lAdded++);
    }
    R.lAdded = M.lAdded;
}

// The merged m_Data: the PS2 streams still named, then the PC state streams
// and the appended animations' streams, each at an even offset.
bool BuildData(SMergeState &M)
{
    const SAnmView &Ps2 = M.Ps2, &Pc = M.Pc;
    for (uint32 j = 0; j < Ps2.lAnims; j++) {
        // Uncompressed animations keep a bone list at m_StateOffset (none
        // occur on either disc).
        if (HeaderWord(Ps2, j, HEADER_MASK) & HEADERMASK_HAS_UNCOMPRESSED)
            return Fail(M, "PS2 animation %u is uncompressed", j);
        for (int k = 0; k < 4; k++) {
            int32 lOffset = HeaderWord(Ps2, j, s_alStreamFields[k]);
            if (lOffset == -1)
                continue;
            if (k == 0 && M.pbReplace[j]) {
                int32 i = M.pPs2ToPc[j];
                uint32 lPcOffset = HeaderWord(Pc, i, HEADER_STATE_OFFSET);
                AddStream(M.pPcStreams, M.lPcStreams, lPcOffset, StreamLength(Pc, lPcOffset, HeaderFrames(Pc, i)), COPY_AS_IS, true);
                continue;
            }
            AddStream(M.pPs2Streams, M.lPs2Streams, lOffset, StreamLength(Ps2, lOffset, HeaderFrames(Ps2, j)), COPY_AS_IS, k == 0);
        }
    }
    for (uint32 i = 0; i < Pc.lAnims; i++) {
        if (!IsAppended(M, i))
            continue;
        for (int k = 0; k < 4; k++) {
            int32 lOffset = HeaderWord(Pc, i, s_alStreamFields[k]);
            if (lOffset != -1)
                AddStream(M.pPcStreams, M.lPcStreams, lOffset, StreamLength(Pc, lOffset, HeaderFrames(Pc, i)), StreamCopyKind(k), k == 0);
        }
    }
    M.lPs2Streams = UniqueStreams(M.pPs2Streams, M.lPs2Streams);
    M.lPcStreams = UniqueStreams(M.pPcStreams, M.lPcStreams);
    for (uint32 s = 0; s < M.lPs2Streams; s++) {
        BufAlign(M.Data, 2);
        M.pPs2Streams[s].lNew = static_cast<uint32>(M.Data.lSize);
        BufPut(M.Data, Ps2.pStreams + M.pPs2Streams[s].lOffset, M.pPs2Streams[s].lLength);
    }
    for (uint32 s = 0; s < M.lPcStreams; s++) {
        SStreamCopy &S = M.pPcStreams[s];
        BufAlign(M.Data, 2);
        S.lNew = static_cast<uint32>(M.Data.lSize);
        BufPut(M.Data, Pc.pStreams + S.lOffset, S.lLength);
        if (S.lCopy == COPY_AS_IS || !M.Data.bOk)
            continue;
        uint8 *p = M.Data.p + S.lNew;
        for (uint32 c = 0; c < p[0]; c++) {
            uint32 lId = static_cast<uint32>(MapChannelId(Pc, Ps2, PortReadU16LE(p + 1 + 2 * c), S.lCopy));
            p[1 + 2 * c] = static_cast<uint8>(lId);
            p[2 + 2 * c] = static_cast<uint8>(lId >> 8);
        }
    }
    BufAlign(M.Data, 4);
    return M.Data.bOk || Fail(M, "out of memory");
}

// Chunk 4: the PS2 manager words, headers and lists with the merged streams,
// the appended animations after the PS2 ones; chunk 8 with their meta keys.
bool BuildDatabase(SMergeState &M)
{
    const SAnmView &Ps2 = M.Ps2, &Pc = M.Pc;
    SBuffer &B = M.Database;
    const uint8 *pPcMeta = Pc.pFile + Pc.pChildren[Pc.lMetaKeys].lData;
    const SChunk &Ps2Meta = Ps2.pChildren[Ps2.lMetaKeys];
    BufPut(M.MetaKeys, Ps2.pFile + Ps2Meta.lData, Ps2Meta.lEnd - Ps2Meta.lData);

    uint32 lStateSize = 0;
    for (uint32 s = 0; s < M.lPs2Streams; s++)
        lStateSize += M.pPs2Streams[s].lState ? M.pPs2Streams[s].lLength : 0;
    for (uint32 s = 0; s < M.lPcStreams; s++)
        lStateSize += M.pPcStreams[s].lState ? M.pPcStreams[s].lLength : 0;
    uint32 lAddedNames = 0;
    for (uint32 i = 0; i < Pc.lAnims; i++) {
        if (IsAppended(M, i))
            lAddedNames += static_cast<uint32>(strlen(Pc.ppAnims[i])) + 1;
    }
    // m_SizeUncompressed and m_HumanQuatSize (not read) change with the
    // extra animations: the PC's when all of them are in.
    const bool bAllIn = M.lAdded && !M.pReport->lSkipped;
    int32 alWords[MANAGER_WORDS];
    memcpy(alWords, Ps2.alWords, sizeof(alWords));
    alWords[0] = static_cast<int32>(Ps2.lAnims + M.lAdded);
    alWords[1] = static_cast<int32>(M.Data.lSize);
    alWords[3] = static_cast<int32>(Ps2.alWords[3] + lAddedNames);
    alWords[6] = static_cast<int32>(Ps2.alWords[6] + M.lAdded);
    alWords[8] = bAllIn ? Pc.alWords[8] : Ps2.alWords[8];
    alWords[9] = static_cast<int32>(lStateSize);
    alWords[10] = bAllIn ? Pc.alWords[10] : Ps2.alWords[10];
    for (int i = 0; i < MANAGER_WORDS; i++)
        BufPut32(B, static_cast<uint32>(alWords[i]));

    for (uint32 j = 0; j < Ps2.lAnims; j++) {
        uint8 aHeader[HEADER_SIZE];
        memcpy(aHeader, Header(Ps2, j), HEADER_SIZE);
        for (int k = 0; k < 4; k++) {
            int32 lOffset = PortReadS32LE(aHeader + s_alStreamFields[k]);
            if (lOffset == -1)
                continue;
            if (k == 0 && M.pbReplace[j]) {
                int32 i = M.pPs2ToPc[j];
                PortWriteU32LE(aHeader + HEADER_STATE_OFFSET,
                    FindStream(M.pPcStreams, M.lPcStreams, HeaderWord(Pc, i, HEADER_STATE_OFFSET), COPY_AS_IS));
                // m_Size counts the streams: the PC's, whose other streams
                // have the PS2's sizes.
                PortWriteU32LE(aHeader + HEADER_SIZE_FIELD, HeaderWord(Pc, i, HEADER_SIZE_FIELD));
                continue;
            }
            PortWriteU32LE(aHeader + s_alStreamFields[k], FindStream(M.pPs2Streams, M.lPs2Streams, lOffset, COPY_AS_IS));
        }
        BufPut(B, aHeader, HEADER_SIZE);
    }
    for (uint32 i = 0; i < Pc.lAnims; i++) {
        if (!IsAppended(M, i))
            continue;
        uint8 aHeader[HEADER_SIZE];
        memcpy(aHeader, Header(Pc, i), HEADER_SIZE);
        for (int k = 0; k < 4; k++) {
            int32 lOffset = PortReadS32LE(aHeader + s_alStreamFields[k]);
            if (lOffset != -1)
                PortWriteU32LE(aHeader + s_alStreamFields[k], FindStream(M.pPcStreams, M.lPcStreams, lOffset, StreamCopyKind(k)));
        }
        int32 lMeta = PortReadS32LE(aHeader + HEADER_META_OFFSET);
        if (lMeta != -1) {
            PortWriteU32LE(aHeader + HEADER_META_OFFSET, static_cast<uint32>(M.MetaKeys.lSize));
            BufPut(M.MetaKeys, pPcMeta + lMeta, META_KEY_SIZE * (PortReadU32LE(pPcMeta + lMeta) + 1));
        }
        int32 lSound = PortReadS32LE(aHeader + HEADER_SOUND_INDEX);
        if (lSound) {
            bool bFound;
            int32 lPs2Sound = MapSound(M.pSounds, M.lSounds, lSound, &bFound);
            if (bFound)
                M.pReport->lSoundsMapped++;
            else
                M.pReport->lSoundsDropped++;
            PortWriteU32LE(aHeader + HEADER_SOUND_INDEX, static_cast<uint32>(lPs2Sound));
        }
        PortWriteU32LE(aHeader + HEADER_NAME, 0);
        BufPut(B, aHeader, HEADER_SIZE);
    }
    BufPut(B, M.Data.p, M.Data.lSize);
    BufPut(B, Ps2.pBoneNames, Ps2.alWords[2]);
    BufPut(B, Ps2.pAnimNames, Ps2.lAnimNamesEnd);
    for (uint32 i = 0; i < Pc.lAnims; i++) {
        if (IsAppended(M, i))
            BufPut(B, Pc.ppAnims[i], strlen(Pc.ppAnims[i]) + 1);
    }
    BufZero(B, Ps2.alWords[3] - Ps2.lAnimNamesEnd);
    BufPut(B, Ps2.pPoseNames, Ps2.alWords[4]);
    return (B.bOk && M.MetaKeys.bOk) || Fail(M, "out of memory");
}

// One rebuilt chunk 6: the PS2 lists, then the PC lists of the new
// templates (paOffsets[n] gets each one's offset, or -1), then the template
// offsets extended to the new ids.
bool BuildVariations(SMergeState &M, const SVariations &B2, const SVariations &Bc, SBuffer &Out)
{
    const SAnmView &Pc = M.Pc;
    SBuffer Lists;
    BufInit(Lists);
    int32 *pOffsets = static_cast<int32 *>(malloc(sizeof(int32) * (M.lNewTemplates + 1)));
    if (!pOffsets)
        return Fail(M, "out of memory");
    uint32 lNewLists = 0;
    int32 lMaxId = -1;
    for (uint32 n = 0; n < M.lNewTemplates; n++) {
        pOffsets[n] = NO_INDEX;
        int32 lPcOffset = VariationOffset(Bc, M.pNewTemplates[n].lPcId);
        if (lPcOffset < 0)
            continue;
        // The pairs up to and including the one with iFlags 0; each
        // animation must have a merged index.
        uint32 lPairs = 0;
        bool bOk = true;
        for (;;) {
            uint32 lAnim = PortReadU32LE(Bc.pBuffer + lPcOffset + 8 * lPairs + 4);
            bOk = bOk && lAnim < Pc.lAnims && M.pPcToMerged[lAnim] >= 0;
            if (!PortReadU32LE(Bc.pBuffer + lPcOffset + 8 * lPairs++))
                break;
        }
        if (!bOk)
            continue;
        pOffsets[n] = static_cast<int32>(B2.lListsEnd + Lists.lSize);
        for (uint32 k = 0; k < lPairs; k++) {
            BufPut32(Lists, PortReadU32LE(Bc.pBuffer + lPcOffset + 8 * k));
            BufPut32(Lists, static_cast<uint32>(M.pPcToMerged[PortReadU32LE(Bc.pBuffer + lPcOffset + 8 * k + 4)]));
        }
        lNewLists++;
        M.pNewTemplates[n].lLists++;
        if (M.pNewTemplates[n].lId > lMaxId)
            lMaxId = M.pNewTemplates[n].lId;
    }
    if (lNewLists) {
        uint32 lTemplates = static_cast<uint32>(lMaxId + 1) > B2.lTemplates ? static_cast<uint32>(lMaxId + 1) : B2.lTemplates;
        BufPut(Out, B2.pChunkData, B2.lNameSize);
        BufPut32(Out, B2.lLists + lNewLists);
        BufPut(Out, B2.pBuffer + 4, B2.lListsEnd - 4);
        BufPut(Out, Lists.p, Lists.lSize);
        // FindAnimListStart's word between the lists and the template count.
        BufPut(Out, B2.pBuffer + B2.lListsEnd, 4);
        BufPut32(Out, lTemplates);
        for (uint32 t = 0; t < lTemplates; t++) {
            int32 lOffset = VariationOffset(B2, t);
            for (uint32 n = 0; n < M.lNewTemplates; n++) {
                if (M.pNewTemplates[n].lId == static_cast<int32>(t) && pOffsets[n] >= 0)
                    lOffset = pOffsets[n];
            }
            BufPut32(Out, static_cast<uint32>(lOffset));
        }
        BufPut(Out, B2.pBuffer + B2.lListsEnd + 8 + 4 * B2.lTemplates, B2.lRest);
        M.pReport->lListsAdded += lNewLists;
    }
    bool bOk = Lists.bOk && Out.bOk;
    free(Lists.p);
    free(pOffsets);
    return bOk || Fail(M, "out of memory");
}

// Chunks 6 and 7: the PC templates the PS2 lacks, at ids after the PS2's,
// with the PC's variation list in every buffer that has one.
bool BuildTemplates(SMergeState &M)
{
    const SAnmView &Ps2 = M.Ps2, &Pc = M.Pc;
    STemplates T2 = ReadTemplates(Ps2), Tc = ReadTemplates(Pc);
    if (!Tc.p || !T2.p)
        return true;
    int32 lNextId = 0;
    for (uint32 t = 0; t < T2.lCount; t++) {
        if (TemplateId(T2, t) >= lNextId)
            lNextId = TemplateId(T2, t) + 1;
    }
    M.pNewTemplates = static_cast<SNewTemplate *>(calloc(Tc.lCount + 1, sizeof(SNewTemplate)));
    if (!M.pNewTemplates)
        return Fail(M, "out of memory");
    for (uint32 t = 0; t < Tc.lCount; t++) {
        if (FindTemplate(T2, TemplateName(Tc, t)) != NO_INDEX)
            continue;
        SNewTemplate &N = M.pNewTemplates[M.lNewTemplates++];
        N.lPcId = TemplateId(Tc, t);
        N.lId = lNextId++;
        N.pszName = TemplateName(Tc, t);
    }
    if (!M.lNewTemplates)
        return true;

    for (uint32 c = 0; c < Ps2.lChildren; c++) {
        const SChunk &C = Ps2.pChildren[c];
        if (C.lName != CHUNK_VARIATIONS)
            continue;
        SVariations B2 = ReadVariations(Ps2, C);
        const char *pszCollection = reinterpret_cast<const char *>(B2.pChunkData);
        const SChunk *pPcChunk = 0;
        for (uint32 p = 0; p < Pc.lChildren && !pPcChunk; p++) {
            const SChunk &P = Pc.pChildren[p];
            if (P.lName == CHUNK_VARIATIONS && !strcmp(reinterpret_cast<const char *>(Pc.pFile + P.lData), pszCollection))
                pPcChunk = &P;
        }
        if (pPcChunk && !BuildVariations(M, B2, ReadVariations(Pc, *pPcChunk), M.pVariations[c]))
            return false;
    }

    // Chunk 7: the PS2 entries and the new ones that got a list, sorted by
    // name for FindAnimVariationHandle's binary search; the PS2 names keep
    // their offsets and the new names follow them.
    STemplateEntry *pEntries = static_cast<STemplateEntry *>(malloc(sizeof(STemplateEntry) * (T2.lCount + M.lNewTemplates)));
    if (!pEntries)
        return Fail(M, "out of memory");
    uint32 lEntries = 0, lNamesSize = T2.lNamesSize;
    for (uint32 t = 0; t < T2.lCount; t++) {
        pEntries[lEntries].pszName = TemplateName(T2, t);
        pEntries[lEntries].lNameOffset = PortReadU32LE(T2.p + 4 + 8 * t);
        pEntries[lEntries].lId = TemplateId(T2, t);
        lEntries++;
    }
    for (uint32 n = 0; n < M.lNewTemplates; n++) {
        SNewTemplate &N = M.pNewTemplates[n];
        if (!N.lLists)
            continue;
        N.lNameOffset = lNamesSize;
        lNamesSize += static_cast<uint32>(strlen(N.pszName)) + 1;
        pEntries[lEntries].pszName = N.pszName;
        pEntries[lEntries].lNameOffset = N.lNameOffset;
        pEntries[lEntries].lId = N.lId;
        lEntries++;
        M.pReport->lTemplatesAdded++;
    }
    if (lEntries != T2.lCount) {
        qsort(pEntries, lEntries, sizeof(STemplateEntry), CompareTemplateEntries);
        BufPut32(M.Templates, lEntries);
        for (uint32 e = 0; e < lEntries; e++) {
            BufPut32(M.Templates, pEntries[e].lNameOffset);
            BufPut32(M.Templates, static_cast<uint32>(pEntries[e].lId));
        }
        BufPut(M.Templates, T2.pNames, T2.lNamesSize);
        for (uint32 n = 0; n < M.lNewTemplates; n++) {
            if (M.pNewTemplates[n].lLists)
                BufPut(M.Templates, M.pNewTemplates[n].pszName, strlen(M.pNewTemplates[n].pszName) + 1);
        }
    }
    free(pEntries);
    return M.Templates.bOk || Fail(M, "out of memory");
}

// The PS2 root with its children in their order and the rebuilt ones in
// their places.
bool BuildFile(SMergeState &M, SBuffer &Out)
{
    const SAnmView &Ps2 = M.Ps2;
    BufPut32(Out, ANM_ROOT_NAME);
    BufPut32(Out, 0);
    BufPut32(Out, 0);
    BufPut32(Out, Ps2.lChildren);
    for (uint32 c = 0; c < Ps2.lChildren; c++) {
        const SChunk &C = Ps2.pChildren[c];
        const int32 lChild = static_cast<int32>(c);
        if (lChild == Ps2.lDatabase)
            BufPutPlainChunk(Out, C.lName, M.Database);
        else if (lChild == Ps2.lMetaKeys)
            BufPutPlainChunk(Out, C.lName, M.MetaKeys);
        else if (lChild == Ps2.lTemplates && M.Templates.lSize)
            BufPutPlainChunk(Out, C.lName, M.Templates);
        else if (C.lName == CHUNK_VARIATIONS && M.pVariations[c].lSize)
            BufPutPlainChunk(Out, C.lName, M.pVariations[c]);
        else
            BufPut(Out, Ps2.pFile + C.lPos, C.lEnd - C.lPos);
    }
    uint32 lDataOffset = static_cast<uint32>(Out.lSize);
    BufPut(Out, Ps2.pFile + Ps2.Root.lData, Ps2.Root.lEnd - Ps2.Root.lData);
    if (!Out.bOk)
        return Fail(M, "out of memory");
    if (Out.lSize > CHUNK_SIZE_MASK)
        return Fail(M, "merged member too large");
    PortWriteU32LE(Out.p + 4, CHUNK_CHILDREN | static_cast<uint32>(Out.lSize));
    PortWriteU32LE(Out.p + 8, lDataOffset);
    return true;
}

// The chunks the rebuilt ones replace must be plain on the PS2 side.
bool PlainChunks(const SAnmView &V)
{
    for (uint32 c = 0; c < V.lChildren; c++) {
        const SChunk &C = V.pChildren[c];
        bool bRebuilt = C.lName == CHUNK_ANIMATIONS || C.lName == CHUNK_VARIATIONS || C.lName == CHUNK_TEMPLATES ||
            C.lName == CHUNK_META_KEYS;
        if (bRebuilt && (PortReadU32LE(V.pFile + C.lPos + 4) & CHUNK_TYPE_MASK))
            return false;
    }
    return true;
}

} // namespace

bool PcMergeAnimations(const uint8 *pPs2, size_t lPs2Size, const uint8 *pPc, size_t lPcSize, uint8 **ppOut, size_t *plOut,
    SPcAnimMergeReport *pReport)
{
    SPcAnimMergeReport Local;
    SPcAnimMergeReport &R = pReport ? *pReport : Local;
    memset(&R, 0, sizeof(R));
    *ppOut = 0;
    *plOut = 0;
    SPcAnimationsReport Check;
    if (!PcCheckAnimations(pPs2, lPs2Size, &Check)) {
        PcPrefixError(R.szError, sizeof(R.szError), "PS2 member", Check.szError);
        return false;
    }
    if (!PcCheckAnimations(pPc, lPcSize, &Check)) {
        PcPrefixError(R.szError, sizeof(R.szError), "PC member", Check.szError);
        return false;
    }
    SMergeState M;
    memset(&M, 0, sizeof(M));
    M.pReport = &R;
    BufInit(M.Data);
    BufInit(M.MetaKeys);
    BufInit(M.Database);
    BufInit(M.Templates);
    bool bOk = true;
    if (!ViewOpen(pPs2, M.Ps2) || !PlainChunks(M.Ps2))
        bOk = Fail(M, "PS2 member: no plain animation database");
    else if (!ViewOpen(pPc, M.Pc))
        bOk = Fail(M, "PC member: no animation database");
    if (bOk) {
        const uint32 n2 = M.Ps2.lAnims, nc = M.Pc.lAnims;
        R.lPs2Animations = n2;
        R.lPcAnimations = nc;
        R.lPs2DataSize = M.Ps2.lPos;
        M.pPs2ToPc = static_cast<int32 *>(malloc(sizeof(int32) * (n2 + 1)));
        M.pPcToPs2 = static_cast<int32 *>(malloc(sizeof(int32) * (nc + 1)));
        M.pPcToMerged = static_cast<int32 *>(malloc(sizeof(int32) * (nc + 1)));
        M.pbReplace = static_cast<uint8 *>(calloc(n2 + 1, 1));
        M.pPs2Streams = static_cast<SStreamCopy *>(malloc(sizeof(SStreamCopy) * (4 * n2 + 1)));
        M.pPcStreams = static_cast<SStreamCopy *>(malloc(sizeof(SStreamCopy) * (n2 + 4 * nc + 1)));
        M.pSounds = static_cast<SSoundPair *>(malloc(sizeof(SSoundPair) * (n2 + 1)));
        M.lVariations = M.Ps2.lChildren;
        M.pVariations = static_cast<SBuffer *>(malloc(sizeof(SBuffer) * (M.lVariations + 1)));
        if (M.pVariations) {
            for (uint32 c = 0; c < M.lVariations; c++)
                BufInit(M.pVariations[c]);
        }
        bOk = M.pPs2ToPc && M.pPcToPs2 && M.pPcToMerged && M.pbReplace && M.pPs2Streams && M.pPcStreams && M.pSounds &&
            M.pVariations;
        if (!bOk)
            Fail(M, "out of memory");
    }
    if (bOk && !PairByName(M.Ps2, M.Pc, M.pPs2ToPc, M.pPcToPs2))
        bOk = Fail(M, "out of memory");
    if (bOk)
        ChooseAnimations(M);
    bOk = bOk && BuildData(M) && BuildDatabase(M) && BuildTemplates(M);
    SBuffer Out;
    BufInit(Out);
    bOk = bOk && BuildFile(M, Out);
    R.lDataSize = static_cast<uint32>(M.Data.lSize);
    MergeFree(M);
    if (bOk && !PcCheckAnimations(Out.p, Out.lSize, &Check)) {
        PcPrefixError(R.szError, sizeof(R.szError), "merged member", Check.szError);
        bOk = false;
    }
    if (!bOk) {
        free(Out.p);
        return false;
    }
    *ppOut = Out.p;
    *plOut = Out.lSize;
    return true;
}
