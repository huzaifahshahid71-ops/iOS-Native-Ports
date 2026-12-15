#include "engine/system/_sdl/pcdata/pcloc.h"
#include "engine/system/_sdl/portbytes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Mask bits of an element (docs/internals/formats/loc.md).
enum {
    LOC_MASK_TEXT = 0x01,
    LOC_MASK_FOLDER = 0x10,
    LOC_MAX_ELEMENTS = 255,
    LOC_MAX_DEPTH = 32
};

// The strings the PC corrects (pc-assets.md, "Text and languages"). The
// murder template comes first: EPcLocTemplate decides how it is taken.
static const char *const s_apCorrections[] = {
    "NewsPaper/Texts/NewsPaperTextStats_Murder",               // was/were: "The victim was" for one victim
    "NewsPaper/Statistics/MissionData/Target1NameShort/4",      // M05: named the full name ("Carmine DeSalvo")
    "NewsPaper/Statistics/MissionData/Target1NameShortArticle/4", // M05: "_Multi name error short_"
    "NewsPaper/Statistics/Sentences/160",                       // "is" to "are at the moment questioning"
    "M00/Tutorials/01_Control_PC",                              // "hold  the  Sneak key"
    "FMVSubtitles/Outro/1018-1171",                             // "May I check your briefcase?" to "take"
};

enum {
    CORRECTION_MURDER_TEMPLATE = 0,
    CORRECTION_COUNT = sizeof(s_apCorrections) / sizeof(s_apCorrections[0])
};

// The PC-only folders PCLOC_INTERFACE_KEYS adds or completes.
static const char *const s_apInterfaceFolders[] = {
    "AllLevels/Interface/Mouse",
    "AllLevels/Interface/KeyConfiguration",
    "AllLevels/Interface/Options",       // EAX, the Sound menu's room reverb toggle
};

// PCLOC_TEMPLATE_LOGIC: the PC template's layout changes, undone. Each must
// occur exactly once in the PC text, or the disc's template is kept.
struct SReplacement {
    const char *pszFind;
    const char *pszReplace;
};

static const SReplacement s_aDiscLayout[] = {
    { "{set LinesInArticle\t= 83}", "{set LinesInArticle\t= 85}" },
    { "<justify center>\n<kerning -40>\n<linespacing -20>", "<justify center>\n<linespacing -20>" },
    { "</caps>\n</kerning>\n</linespacing>\n<linespacing -60>", "</caps>\n</linespacing>\n<linespacing -60>" },
};

const char *PcLocCorrectionKey(uint32 lIndex)
{
    return lIndex < CORRECTION_COUNT ? s_apCorrections[lIndex] : 0;
}

// ---------------------------------------------------------------------------
// The tree. Every allocation goes through an arena that is freed in one go,
// so entries may point into either source table or into replaced text.

struct SArenaBlock {
    SArenaBlock *pNext;
};

struct SArena {
    SArenaBlock *pBlocks;
    bool bFailed;
};

static void *ArenaAlloc(SArena *pArena, size_t lSize)
{
    SArenaBlock *pBlock = static_cast<SArenaBlock *>(malloc(sizeof(SArenaBlock) + 16 + lSize));
    if (!pBlock) {
        pArena->bFailed = true;
        return 0;
    }
    pBlock->pNext = pArena->pBlocks;
    pArena->pBlocks = pBlock;
    return reinterpret_cast<uint8 *>(pBlock) + sizeof(SArenaBlock) + 16;
}

static void ArenaFree(SArena *pArena)
{
    while (pArena->pBlocks) {
        SArenaBlock *pNext = pArena->pBlocks->pNext;
        free(pArena->pBlocks);
        pArena->pBlocks = pNext;
    }
}

struct SLocNode;

struct SLocEntry {
    const uint8 *pName;     // not NUL-terminated
    uint32 lNameLength;
    uint8 lMask;
    int32 lAlias;           // >= 0: a repeated key sharing that entry's body
    SLocNode *pChild;       // folders
    const uint8 *pPayload;  // the rest of the element after the mask byte
    uint32 lPayloadSize;
};

struct SLocNode {
    uint32 lCount;
    SLocEntry *pEntries;
};

static int LowerAscii(int c)
{
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
}

// As loc.py's parser: element i spans from its offset to the next later
// offset that differs, the last one to the end of its parent.
static SLocNode *ParseNode(SArena *pArena, const uint8 *pData, size_t lPos, size_t lLimit, uint32 lDepth, char *pszError)
{
    if (lPos >= lLimit || lDepth > LOC_MAX_DEPTH) {
        snprintf(pszError, 128, "node at %#x out of range", static_cast<unsigned>(lPos));
        return 0;
    }
    SLocNode *pNode = static_cast<SLocNode *>(ArenaAlloc(pArena, sizeof(SLocNode)));
    if (!pNode)
        return 0;
    const uint32 lCount = pData[lPos];
    pNode->lCount = lCount;
    pNode->pEntries = 0;
    if (lCount == 0)
        return pNode;
    const size_t lBase = lPos + 1 + 4 * (lCount - 1);
    if (lBase > lLimit) {
        snprintf(pszError, 128, "offset table at %#x runs past its node", static_cast<unsigned>(lPos));
        return 0;
    }
    pNode->pEntries = static_cast<SLocEntry *>(ArenaAlloc(pArena, sizeof(SLocEntry) * lCount));
    if (!pNode->pEntries)
        return 0;
    uint32 aOffsets[LOC_MAX_ELEMENTS + 1];
    aOffsets[0] = 0;
    for (uint32 i = 1; i < lCount; i++)
        aOffsets[i] = PortReadU32LE(pData + lPos + 1 + 4 * (i - 1));
    for (uint32 i = 0; i < lCount; i++) {
        SLocEntry &Entry = pNode->pEntries[i];
        memset(&Entry, 0, sizeof(Entry));
        Entry.lAlias = -1;
        for (uint32 j = 0; j < i; j++) {
            if (aOffsets[j] == aOffsets[i]) {
                Entry = pNode->pEntries[j];
                Entry.lAlias = static_cast<int32>(pNode->pEntries[j].lAlias >= 0 ? pNode->pEntries[j].lAlias : j);
                break;
            }
        }
        if (Entry.lAlias >= 0)
            continue;
        if (i && aOffsets[i] < aOffsets[i - 1]) {
            snprintf(pszError, 128, "node at %#x: element %u lies before element %u", static_cast<unsigned>(lPos), i, i - 1);
            return 0;
        }
        const size_t lStart = lBase + aOffsets[i];
        size_t lEnd = lLimit;
        for (uint32 j = i + 1; j < lCount; j++) {
            if (aOffsets[j] != aOffsets[i]) {
                lEnd = lBase + aOffsets[j];
                break;
            }
        }
        if (lStart >= lEnd || lEnd > lLimit) {
            snprintf(pszError, 128, "element %u of node %#x out of range", i, static_cast<unsigned>(lPos));
            return 0;
        }
        const uint8 *pNul = static_cast<const uint8 *>(memchr(pData + lStart, 0, lEnd - lStart));
        if (!pNul || static_cast<size_t>(pNul - pData) + 2 > lEnd) {
            snprintf(pszError, 128, "element %u of node %#x has no name", i, static_cast<unsigned>(lPos));
            return 0;
        }
        Entry.pName = pData + lStart;
        Entry.lNameLength = static_cast<uint32>(pNul - Entry.pName);
        Entry.lMask = pNul[1];
        const size_t lPayload = static_cast<size_t>(pNul - pData) + 2;
        if (Entry.lMask & LOC_MASK_FOLDER) {
            Entry.pChild = ParseNode(pArena, pData, lPayload, lEnd, lDepth + 1, pszError);
            if (!Entry.pChild)
                return 0;
        } else {
            Entry.pPayload = pData + lPayload;
            Entry.lPayloadSize = static_cast<uint32>(lEnd - lPayload);
        }
    }
    return pNode;
}

static bool NameIs(const SLocEntry &Entry, const char *pszName, size_t lLength)
{
    if (Entry.lNameLength != lLength)
        return false;
    for (size_t i = 0; i < lLength; i++) {
        if (LowerAscii(Entry.pName[i]) != LowerAscii(static_cast<uint8>(pszName[i])))
            return false;
    }
    return true;
}

static SLocEntry *FindEntry(SLocNode *pNode, const char *pszName, size_t lLength)
{
    for (uint32 i = 0; pNode && i < pNode->lCount; i++) {
        if (pNode->pEntries[i].lAlias < 0 && NameIs(pNode->pEntries[i], pszName, lLength))
            return &pNode->pEntries[i];
    }
    return 0;
}

// The entry at a path ("AllLevels/Interface/Mouse"), or 0.
static SLocEntry *FindPath(SLocNode *pRoot, const char *pszKey)
{
    SLocNode *pNode = pRoot;
    SLocEntry *pEntry = 0;
    const char *p = pszKey;
    while (*p) {
        while (*p == '/')
            p++;
        const char *pEnd = p;
        while (*pEnd && *pEnd != '/')
            pEnd++;
        if (pEnd == p)
            break;
        if (!pNode)
            return 0;
        pEntry = FindEntry(pNode, p, static_cast<size_t>(pEnd - p));
        if (!pEntry)
            return 0;
        pNode = pEntry->pChild;
        p = pEnd;
    }
    return pEntry;
}

// A plain string's text (mask bit 0, no folder), NUL-terminated inside the
// payload, or 0.
static const char *EntryText(const SLocEntry *pEntry, size_t *plLength)
{
    if (!pEntry || (pEntry->lMask & LOC_MASK_FOLDER) || !(pEntry->lMask & LOC_MASK_TEXT))
        return 0;
    const uint8 *pNul = static_cast<const uint8 *>(memchr(pEntry->pPayload, 0, pEntry->lPayloadSize));
    if (!pNul)
        return 0;
    *plLength = static_cast<size_t>(pNul - pEntry->pPayload);
    return reinterpret_cast<const char *>(pEntry->pPayload);
}

// Gives the entry new text and keeps what follows the old text (the second
// string, the sound id, the trailing word).
static bool SetEntryText(SArena *pArena, SLocEntry *pEntry, const char *pText, size_t lLength)
{
    size_t lOld = 0;
    if (!EntryText(pEntry, &lOld))
        return false;
    const size_t lRest = pEntry->lPayloadSize - (lOld + 1);
    uint8 *pPayload = static_cast<uint8 *>(ArenaAlloc(pArena, lLength + 1 + lRest));
    if (!pPayload)
        return false;
    memcpy(pPayload, pText, lLength);
    pPayload[lLength] = 0;
    memcpy(pPayload + lLength + 1, pEntry->pPayload + lOld + 1, lRest);
    pEntry->pPayload = pPayload;
    pEntry->lPayloadSize = static_cast<uint32>(lLength + 1 + lRest);
    return true;
}

static int CompareNames(const SLocEntry &Left, const SLocEntry &Right)
{
    const uint32 lLength = Left.lNameLength < Right.lNameLength ? Left.lNameLength : Right.lNameLength;
    for (uint32 i = 0; i < lLength; i++) {
        const int iDiff = LowerAscii(Left.pName[i]) - LowerAscii(Right.pName[i]);
        if (iDiff)
            return iDiff;
    }
    return static_cast<int>(Left.lNameLength) - static_cast<int>(Right.lNameLength);
}

// Inserts a copy of the entry where Lookup's binary search expects it.
static bool InsertEntry(SArena *pArena, SLocNode *pNode, const SLocEntry &New)
{
    if (pNode->lCount >= LOC_MAX_ELEMENTS)
        return false;
    uint32 lAt = 0;
    while (lAt < pNode->lCount && CompareNames(pNode->pEntries[lAt], New) <= 0)
        lAt++;
    SLocEntry *pEntries = static_cast<SLocEntry *>(ArenaAlloc(pArena, sizeof(SLocEntry) * (pNode->lCount + 1)));
    if (!pEntries)
        return false;
    for (uint32 i = 0, j = 0; i <= pNode->lCount; i++) {
        if (i == lAt) {
            pEntries[i] = New;
            pEntries[i].lAlias = -1;
            continue;
        }
        pEntries[i] = pNode->pEntries[j++];
        if (pEntries[i].lAlias >= static_cast<int32>(lAt))
            pEntries[i].lAlias++;
    }
    pNode->pEntries = pEntries;
    pNode->lCount++;
    return true;
}

static uint32 CountStrings(const SLocNode *pNode)
{
    uint32 lCount = 0;
    for (uint32 i = 0; pNode && i < pNode->lCount; i++) {
        const SLocEntry &Entry = pNode->pEntries[i];
        if (Entry.lAlias >= 0)
            continue;
        lCount += Entry.pChild ? CountStrings(Entry.pChild) : 1;
    }
    return lCount;
}

// Adds the PC node's entries the disc node lacks, recursing into folders
// both have. Returns false when a node would overflow.
static bool AddMissing(SArena *pArena, SLocNode *pDisc, const SLocNode *pPc, uint32 *plAdded)
{
    for (uint32 i = 0; i < pPc->lCount; i++) {
        const SLocEntry &Pc = pPc->pEntries[i];
        if (Pc.lAlias >= 0)
            continue;
        SLocEntry *pDiscEntry = FindEntry(pDisc, reinterpret_cast<const char *>(Pc.pName), Pc.lNameLength);
        if (!pDiscEntry) {
            if (!InsertEntry(pArena, pDisc, Pc))
                return false;
            *plAdded += Pc.pChild ? CountStrings(Pc.pChild) : 1;
        } else if (pDiscEntry->pChild && Pc.pChild) {
            if (!AddMissing(pArena, pDiscEntry->pChild, Pc.pChild, plAdded))
                return false;
        }
    }
    return true;
}

// The folder at a path, created (empty) under its parent when missing.
static SLocNode *FolderAt(SArena *pArena, SLocNode *pRoot, const char *pszKey)
{
    SLocEntry *pEntry = FindPath(pRoot, pszKey);
    if (pEntry)
        return pEntry->pChild;
    const char *pszSlash = strrchr(pszKey, '/');
    if (!pszSlash)
        return 0;
    char szParent[128];
    const size_t lParent = static_cast<size_t>(pszSlash - pszKey);
    if (lParent >= sizeof(szParent))
        return 0;
    memcpy(szParent, pszKey, lParent);
    szParent[lParent] = 0;
    SLocEntry *pParent = FindPath(pRoot, szParent);
    if (!pParent || !pParent->pChild)
        return 0;
    SLocNode *pChild = static_cast<SLocNode *>(ArenaAlloc(pArena, sizeof(SLocNode)));
    if (!pChild)
        return 0;
    pChild->lCount = 0;
    pChild->pEntries = 0;
    SLocEntry New;
    memset(&New, 0, sizeof(New));
    New.pName = reinterpret_cast<const uint8 *>(pszSlash + 1);
    New.lNameLength = static_cast<uint32>(strlen(pszSlash + 1));
    New.lMask = LOC_MASK_FOLDER;
    New.pChild = pChild;
    if (!InsertEntry(pArena, pParent->pChild, New))
        return 0;
    return FindPath(pRoot, pszKey)->pChild;
}

// ---------------------------------------------------------------------------
// Writing: the disc layout, every offset derived from the bodies.

static size_t NodeSize(const SLocNode *pNode);

static size_t EntrySize(const SLocEntry &Entry)
{
    return Entry.lNameLength + 2 + (Entry.pChild ? NodeSize(Entry.pChild) : Entry.lPayloadSize);
}

static size_t NodeSize(const SLocNode *pNode)
{
    if (!pNode->lCount)
        return 1;
    size_t lSize = 1 + 4 * (pNode->lCount - 1);
    for (uint32 i = 0; i < pNode->lCount; i++) {
        if (pNode->pEntries[i].lAlias < 0)
            lSize += EntrySize(pNode->pEntries[i]);
    }
    return lSize;
}

static uint8 *WriteNode(const SLocNode *pNode, uint8 *pOut)
{
    pOut[0] = static_cast<uint8>(pNode->lCount);
    if (!pNode->lCount)
        return pOut + 1;
    uint32 aOffsets[LOC_MAX_ELEMENTS];
    uint32 lPosition = 0;
    for (uint32 i = 0; i < pNode->lCount; i++) {
        const SLocEntry &Entry = pNode->pEntries[i];
        if (Entry.lAlias >= 0) {
            aOffsets[i] = aOffsets[Entry.lAlias];
            continue;
        }
        aOffsets[i] = lPosition;
        lPosition += static_cast<uint32>(EntrySize(Entry));
    }
    for (uint32 i = 1; i < pNode->lCount; i++)
        PortWriteU32LE(pOut + 1 + 4 * (i - 1), aOffsets[i]);
    uint8 *p = pOut + 1 + 4 * (pNode->lCount - 1);
    for (uint32 i = 0; i < pNode->lCount; i++) {
        const SLocEntry &Entry = pNode->pEntries[i];
        if (Entry.lAlias >= 0)
            continue;
        memcpy(p, Entry.pName, Entry.lNameLength);
        p += Entry.lNameLength;
        *p++ = 0;
        *p++ = Entry.lMask;
        if (Entry.pChild) {
            p = WriteNode(Entry.pChild, p);
        } else {
            memcpy(p, Entry.pPayload, Entry.lPayloadSize);
            p += Entry.lPayloadSize;
        }
    }
    return p;
}

// ---------------------------------------------------------------------------

// The PC murder template with the disc's layout values, or 0 when the PC
// text is not the one these replacements were written for.
static char *DiscLayoutTemplate(SArena *pArena, const char *pText, size_t lLength, size_t *plOut)
{
    size_t lSize = lLength;
    for (size_t r = 0; r < sizeof(s_aDiscLayout) / sizeof(s_aDiscLayout[0]); r++) {
        const char *pFound = strstr(pText, s_aDiscLayout[r].pszFind);
        if (!pFound || strstr(pFound + 1, s_aDiscLayout[r].pszFind))
            return 0;
        lSize += strlen(s_aDiscLayout[r].pszReplace) - strlen(s_aDiscLayout[r].pszFind);
    }
    // The text is edited in place, so the buffer holds the longer of the two.
    char *pOut = static_cast<char *>(ArenaAlloc(pArena, (lSize > lLength ? lSize : lLength) + 1));
    if (!pOut)
        return 0;
    memcpy(pOut, pText, lLength);
    pOut[lLength] = 0;
    for (size_t r = 0; r < sizeof(s_aDiscLayout) / sizeof(s_aDiscLayout[0]); r++) {
        char *pFound = strstr(pOut, s_aDiscLayout[r].pszFind);
        const size_t lFind = strlen(s_aDiscLayout[r].pszFind);
        const size_t lReplace = strlen(s_aDiscLayout[r].pszReplace);
        memmove(pFound + lReplace, pFound + lFind, strlen(pFound + lFind) + 1);
        memcpy(pFound, s_aDiscLayout[r].pszReplace, lReplace);
    }
    *plOut = strlen(pOut);
    return pOut;
}

bool PcLocMerge(const uint8 *pDisc, size_t lDiscSize, const uint8 *pPc, size_t lPcSize, uint32 lFlags, EPcLocTemplate eTemplate,
    uint8 **ppOut, size_t *plOut, SPcLocReport *pReport)
{
    SPcLocReport Report;
    memset(&Report, 0, sizeof(Report));
    SArena Arena = { 0, false };
    bool bOk = false;
    SLocNode *pDiscRoot = pDisc && lDiscSize ? ParseNode(&Arena, pDisc, 0, lDiscSize, 0, Report.szError) : 0;
    SLocNode *pPcRoot = pDiscRoot && pPc && lPcSize ? ParseNode(&Arena, pPc, 0, lPcSize, 0, Report.szError) : 0;
    if (!pDiscRoot || !pPcRoot) {
        if (!Report.szError[0])
            snprintf(Report.szError, sizeof(Report.szError), "%s", Arena.bFailed ? "out of memory" : "no table");
    } else {
        bOk = true;
        if (lFlags & PCLOC_CORRECTIONS) {
            for (uint32 i = 0; bOk && i < CORRECTION_COUNT; i++) {
                if (i == CORRECTION_MURDER_TEMPLATE && eTemplate == PCLOC_TEMPLATE_DISC)
                    continue;
                SLocEntry *pDiscEntry = FindPath(pDiscRoot, s_apCorrections[i]);
                size_t lDiscText = 0;
                size_t lPcText = 0;
                const char *pszDiscText = EntryText(pDiscEntry, &lDiscText);
                const char *pszPcText = EntryText(FindPath(pPcRoot, s_apCorrections[i]), &lPcText);
                if (!pszDiscText || !pszPcText)
                    continue;
                if (i == CORRECTION_MURDER_TEMPLATE && eTemplate == PCLOC_TEMPLATE_LOGIC) {
                    pszPcText = DiscLayoutTemplate(&Arena, pszPcText, lPcText, &lPcText);
                    if (!pszPcText)
                        continue;
                }
                if (lDiscText == lPcText && memcmp(pszDiscText, pszPcText, lPcText) == 0)
                    continue;
                bOk = SetEntryText(&Arena, pDiscEntry, pszPcText, lPcText);
                Report.lReplaced++;
                Report.lCorrections |= 1u << i;
            }
        }
        if (bOk && (lFlags & PCLOC_INTERFACE_KEYS)) {
            for (size_t i = 0; bOk && i < sizeof(s_apInterfaceFolders) / sizeof(s_apInterfaceFolders[0]); i++) {
                SLocEntry *pPcFolder = FindPath(pPcRoot, s_apInterfaceFolders[i]);
                if (!pPcFolder || !pPcFolder->pChild)
                    continue;
                SLocNode *pDiscFolder = FolderAt(&Arena, pDiscRoot, s_apInterfaceFolders[i]);
                bOk = pDiscFolder && AddMissing(&Arena, pDiscFolder, pPcFolder->pChild, &Report.lAdded);
            }
        }
        if (!bOk)
            snprintf(Report.szError, sizeof(Report.szError), "%s", Arena.bFailed ? "out of memory" : "a folder would hold more than 255 entries");
        bOk = bOk && !Arena.bFailed;
    }
    if (bOk) {
        const size_t lSize = NodeSize(pDiscRoot);
        uint8 *pOut = static_cast<uint8 *>(malloc(lSize ? lSize : 1));
        if (pOut && static_cast<size_t>(WriteNode(pDiscRoot, pOut) - pOut) == lSize) {
            *ppOut = pOut;
            *plOut = lSize;
        } else {
            free(pOut);
            snprintf(Report.szError, sizeof(Report.szError), "%s", pOut ? "layout size mismatch" : "out of memory");
            bOk = false;
        }
    }
    ArenaFree(&Arena);
    if (pReport)
        *pReport = Report;
    return bOk;
}

// ResourceCollection::Lookup (src/engine/enginedata/locale.cpp) over a raw
// table, with bounds checks.
const char *PcLocText(const uint8 *pData, size_t lSize, const char *pszKey)
{
    size_t lNode = 0;
    const char *pKey = pszKey;
    for (;;) {
        while (*pKey == '/')
            pKey++;
        size_t l = 0;
        while (pKey[l] != '/' && pKey[l] != 0)
            l++;
        if (lNode >= lSize)
            return 0;
        const uint32 lCount = pData[lNode];
        const size_t lBase = lNode + 1 + 4 * (lCount ? lCount - 1 : 0);
        if (!lCount || lBase > lSize)
            return 0;
        uint32 lFirst = 0;
        uint32 lLength = lCount;
        while (lLength > 0) {
            const uint32 lHalf = lLength >> 1;
            const uint32 lMiddle = lFirst + lHalf;
            const size_t lAt = lBase + (lMiddle ? PortReadU32LE(pData + lNode + 1 + 4 * (lMiddle - 1)) : 0);
            if (lAt + l > lSize)
                return 0;
            int iCompare = 0;
            for (size_t i = 0; i < l && !iCompare; i++)
                iCompare = LowerAscii(pData[lAt + i]) - LowerAscii(static_cast<uint8>(pKey[i]));
            if (iCompare < 0) {
                lFirst = lMiddle + 1;
                lLength = lLength - lHalf - 1;
            } else {
                lLength = lHalf;
            }
        }
        if (lFirst >= lCount)
            return 0;
        const size_t lAt = lBase + (lFirst ? PortReadU32LE(pData + lNode + 1 + 4 * (lFirst - 1)) : 0);
        if (lAt + l + 2 > lSize)
            return 0;
        for (size_t i = 0; i < l; i++) {
            if (LowerAscii(pData[lAt + i]) != LowerAscii(static_cast<uint8>(pKey[i])))
                return 0;
        }
        const size_t lElement = lAt + l + 2;
        if (pKey[l] == 0) {
            const uint8 lMask = pData[lElement - 1];
            return lMask & LOC_MASK_TEXT ? reinterpret_cast<const char *>(pData + lElement) : "";
        }
        lNode = lElement;
        pKey += l + 1;
    }
}
