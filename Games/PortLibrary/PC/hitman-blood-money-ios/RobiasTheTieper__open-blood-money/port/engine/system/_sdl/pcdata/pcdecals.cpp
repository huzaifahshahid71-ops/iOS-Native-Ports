#include "engine/system/_sdl/pcdata/pcdecals.h"
#include "engine/system/_sdl/pcdata/pcerror.h"
#include "engine/system/_sdl/portbytes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The decal systems of a .PRP and the PRP side of the decal prims
// (pcdecals.h). The stream is ZPackedOutput's tagged token stream
// (docs/internals/formats/prp.md): every value carries its tag, so it can be
// walked without the class schema.

namespace {

enum {
    TAG_Array = 0x01,
    TAG_BeginObject = 0x02,
    TAG_Reference = 0x03,
    TAG_Container = 0x04,
    TAG_Char = 0x05,
    TAG_Bool = 0x06,
    TAG_Int8 = 0x07,
    TAG_Int16 = 0x08,
    TAG_Int32 = 0x09,
    TAG_Float32 = 0x0a,
    TAG_Float64 = 0x0b,
    TAG_String = 0x0c,
    TAG_RawData = 0x0d,
    TAG_Enum = 0x0e,
    TAG_Bitfield = 0x0f,
    TAG_EndArray = 0x7c,
    TAG_SkipMark = 0x7d,
    TAG_EndObject = 0x7e,
    TAG_EndOfStream = 0x7f,
    TAG_FLAG_Named = 0x80
};

enum {
    TYPE_Dictionary = 2,
    TYPE_StringEnums = 4,
    TYPE_StringTable = 8
};

const uint32 MAX_DEPTH = 64;
const uint32 SIGNATURE_SIZE = 14;      // "IOPacked v0.1\0"

// One value of the stream as the decal test needs it.
struct SNode {
    uint8 lTag;
    uint32 lAt;                 // offset of the tag
    uint32 lElems;              // array: element count
    uint8 lElemTag;             // array: the elements' tag when they share one, else 0
    uint32 lFirstElemAt;        // array: offset of the first element's tag
};

struct SWalker {
    const uint8 *p;
    size_t n;
    size_t i;
    int32 lType;
    SPcDecalSystems *pSystems;
    const char *pszError;

    bool Need(size_t k)
    {
        if (n - i < k) {
            pszError = "the stream ends inside a value";
            return false;
        }
        return true;
    }

    bool Skip(size_t k)
    {
        if (!Need(k))
            return false;
        i += k;
        return true;
    }

    bool U32(uint32 *pValue)
    {
        if (!Need(4))
            return false;
        *pValue = PortReadU32LE(p + i);
        i += 4;
        return true;
    }

    // Called for every object with its first values; lCount is the number
    // of values it holds.
    bool CheckObject(const SNode *pItems, uint32 lCount)
    {
        if (lCount != 13)
            return true;
        static const uint8 s_aHead[9] = { TAG_Enum, TAG_Array, TAG_Array, TAG_Bool, TAG_Int32, TAG_Bool, TAG_Int32, TAG_Float32, TAG_Float32 };
        for (uint32 k = 0; k != 9; k++) {
            if (pItems[k].lTag != s_aHead[k])
                return true;
        }
        if (pItems[1].lElems != 9 || pItems[1].lElemTag != TAG_Float32 || pItems[2].lElems != 3 || pItems[2].lElemTag != TAG_Float32)
            return true;
        const SNode *pArray = 0;
        if (pItems[9].lTag == TAG_Array && pItems[10].lTag == TAG_Bool && pItems[11].lTag == TAG_Float32 && pItems[12].lTag == TAG_Float32)
            pArray = &pItems[9];
        else if (pItems[9].lTag == TAG_Bool && pItems[10].lTag == TAG_Float32 && pItems[11].lTag == TAG_Float32 && pItems[12].lTag == TAG_Array)
            pArray = &pItems[12];
        if (!pArray || pArray->lElemTag != TAG_Int32 || pArray->lElems == 0)
            return true;
        if (pSystems->lCount == PC_MAX_DECAL_SYSTEMS) {
            pszError = "more decal systems than ZGeometryDecal holds";
            return false;
        }
        SPcDecalSystem &S = pSystems->aSystems[pSystems->lCount++];
        S.lMaxNrMarksOffset = pItems[6].lAt + 1;
        S.lPcMaxNrMarks = static_cast<int32>(PortReadU32LE(p + S.lMaxNrMarksOffset));
        S.lArrayOffset = pArray->lFirstElemAt;
        S.lArraySize = pArray->lElems;
        // The PS2 tool halved every system's mark count (16, 16, 16 and 32
        // against the PC's 32, 32, 32 and 64 in all 25 scenes that have
        // them); the ring buffers index with m_lMaxNrMarks - 1, so the count
        // stays a power of two.
        uint32 lWanted = S.lPcMaxNrMarks > 0 ? static_cast<uint32>(S.lPcMaxNrMarks) / 2 : 0;
        if (S.lPcMaxNrMarks > 0 && lWanted == 0)
            lWanted = 1;
        if (lWanted > S.lArraySize)
            lWanted = S.lArraySize;
        uint32 lMarks = 0;
        if (lWanted) {
            lMarks = 1;
            while (lMarks * 2 <= lWanted)
                lMarks *= 2;
        }
        S.lMarks = lMarks;
        S.lFirstMark = pSystems->lMarks;
        pSystems->lMarks += lMarks;
        return true;
    }

    bool Node(SNode *pNode, uint32 lDepth)
    {
        if (!Need(1))
            return false;
        memset(pNode, 0, sizeof(*pNode));
        pNode->lAt = static_cast<uint32>(i);
        uint8 lTag = p[i++];
        pNode->lTag = lTag;
        if (lTag & TAG_FLAG_Named) {
            pszError = "named tags (dictionary streams) are not supported";
            return false;
        }
        uint32 v = 0;
        switch (lTag) {
        case TAG_BeginObject:
        case TAG_Array: {
            if (lDepth == MAX_DEPTH) {
                pszError = "values nested too deeply";
                return false;
            }
            if (lTag == TAG_Array && !U32(&v))
                return false;
            uint8 lClose = lTag == TAG_Array ? TAG_EndArray : TAG_EndObject;
            SNode aItems[13];
            uint32 lCount = 0;
            bool bSameTag = true;
            for (;;) {
                SNode Item;
                if (!Node(&Item, lDepth + 1))
                    return false;
                if (Item.lTag == lClose)
                    break;
                if (Item.lTag == TAG_EndArray || Item.lTag == TAG_EndObject || Item.lTag == TAG_EndOfStream) {
                    pszError = "a value closed by the wrong tag";
                    return false;
                }
                if (lCount < 13)
                    aItems[lCount] = Item;
                if (lCount == 0) {
                    pNode->lElemTag = Item.lTag;
                    pNode->lFirstElemAt = Item.lAt;
                } else if (Item.lTag != pNode->lElemTag) {
                    bSameTag = false;
                }
                lCount++;
            }
            pNode->lElems = lCount;
            if (!bSameTag)
                pNode->lElemTag = 0;
            if (lTag == TAG_BeginObject)
                return CheckObject(aItems, lCount);
            return true;
        }
        case TAG_EndArray:
        case TAG_EndObject:
        case TAG_EndOfStream:
        case TAG_SkipMark:
            return true;
        case TAG_Bool:
        case TAG_Char:
        case TAG_Int8:
            return Skip(1);
        case TAG_Int16:
            return Skip(2);
        case TAG_Int32:
        case TAG_Float32:
        case TAG_Container:
        case TAG_Reference:
            return Skip(4);
        case TAG_Float64:
            return Skip(8);
        case TAG_String:
            if (lType & TYPE_StringTable)
                return Skip(4);
            return U32(&v) && Skip(v);
        case TAG_Enum:
            return Skip(4);
        case TAG_Bitfield:
            if (!(lType & TYPE_StringEnums))
                return Skip(4);
            if (!U32(&v))
                return false;
            if (v > (n - i) / 4) {
                pszError = "the stream ends inside a bitfield";
                return false;
            }
            return Skip(static_cast<size_t>(v) * 4);
        case TAG_RawData:
            return U32(&v) && Skip(v);
        default:
            pszError = "unknown tag";
            return false;
        }
    }
};

}  // namespace

bool PcFindDecalSystems(const uint8 *pPrp, size_t lPrpSize, SPcDecalSystems *pSystems, char *pszError, size_t lErrorSize)
{
    memset(pSystems, 0, sizeof(*pSystems));
    if (!pPrp || lPrpSize < SIGNATURE_SIZE + 9 || memcmp(pPrp, "IOPacked", 8)) {
        PcCopyError(pszError, lErrorSize, "not an IOPacked stream");
        return false;
    }
    SWalker W;
    W.p = pPrp;
    W.n = lPrpSize;
    W.i = SIGNATURE_SIZE;
    W.pSystems = pSystems;
    W.pszError = 0;
    uint8 lBigEndian = pPrp[W.i++];
    uint32 lType = 0, lContent = 0, lObjects = 0;
    W.U32(&lType);
    W.U32(&lContent);
    W.lType = static_cast<int32>(lType);
    if (lBigEndian || (lType & TYPE_Dictionary)) {
        PcCopyError(pszError, lErrorSize, "big-endian and dictionary streams are not supported");
        return false;
    }
    bool bOk = true;
    if (lType & TYPE_StringTable) {
        uint32 lLargest = 0, lLength = 0;
        bOk = W.U32(&lLargest) && W.U32(&lLength) && W.Skip(lLength);
    }
    bOk = bOk && W.U32(&lObjects);
    while (bOk) {
        SNode Node;
        if (!W.Node(&Node, 0)) {
            bOk = false;
            break;
        }
        if (Node.lTag == TAG_EndOfStream)
            break;
        if (Node.lTag == TAG_EndArray || Node.lTag == TAG_EndObject) {
            W.pszError = "an unbalanced closing tag";
            bOk = false;
        }
    }
    if (!bOk) {
        char szText[96];
        snprintf(szText, sizeof(szText), "%s at %#x", W.pszError ? W.pszError : "malformed stream", static_cast<uint32>(W.i));
        PcCopyError(pszError, lErrorSize, szText);
        memset(pSystems, 0, sizeof(*pSystems));
        return false;
    }
    return true;
}

bool PcConvertProperties(const uint8 *pPrp, size_t lPrpSize, const uint8 *pPrm, size_t lPrmSize, uint8 **ppOut, size_t *plOut,
    SPcPropertiesReport *pReport)
{
    SPcPropertiesReport LocalReport;
    if (!pReport)
        pReport = &LocalReport;
    memset(pReport, 0, sizeof(*pReport));
    *ppOut = 0;
    *plOut = 0;
    SPcDecalSystems Systems;
    char szError[128] = "";
    if (!PcFindDecalSystems(pPrp, lPrpSize, &Systems, szError, sizeof(szError))) {
        PcPrefixError(pReport->szError, sizeof(pReport->szError), "properties", szError);
        return false;
    }
    if (!pPrm || lPrmSize < 0x10) {
        snprintf(pReport->szError, sizeof(pReport->szError), "the scene's .PRM is missing");
        return false;
    }
    uint32 lPcHandles = PortReadU32LE(pPrm + 4);
    uint8 *pOut = static_cast<uint8 *>(malloc(lPrpSize ? lPrpSize : 1));
    if (!pOut) {
        snprintf(pReport->szError, sizeof(pReport->szError), "out of memory");
        return false;
    }
    memcpy(pOut, pPrp, lPrpSize);
    for (uint32 s = 0; s != Systems.lCount; s++) {
        const SPcDecalSystem &S = Systems.aSystems[s];
        PortWriteU32LE(pOut + S.lMaxNrMarksOffset, S.lMarks);
        for (uint32 k = 0; k != S.lArraySize; k++) {
            uint32 lValue = k < S.lMarks ? PcDecalPrimHandle(lPcHandles, S.lFirstMark + k) : 0;
            PortWriteU32LE(pOut + S.lArrayOffset + 5 * k + 1, lValue);
        }
    }
    pReport->lDecalSystems = Systems.lCount;
    pReport->lDecalMarks = Systems.lMarks;
    pReport->lFirstDecalHandle = Systems.lMarks ? PcDecalPrimHandle(lPcHandles, 0) : 0;
    pReport->lBytesOut = static_cast<uint32>(lPrpSize);
    *ppOut = pOut;
    *plOut = lPrpSize;
    return true;
}
