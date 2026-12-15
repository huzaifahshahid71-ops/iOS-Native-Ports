#include "engine/zstdlib/zmalloc.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/crt.h"

ZMalloc *ZMalloc::s_pInstance = 0;

// 0x00120448: ZMalloc::ZMalloc (248 bytes)
ZMalloc::ZMalloc() {
    s_pInstance = this;
    m_lTotalBlockSize = 0;
    m_lNrAllocs = 0;
    m_AllocDirection = 0;
    m_lTotalUsed = 0;
    m_lFreeMallocBinStackPos = 0;
    for (int i = 0; i != 1024; i++) {
        m_SVEDIGALLOC_FREEPTRS_BinTreeNodes[i] = m_SVEDIGALLOC_FREEBUF_BinTreeNodes + i * sizeof(SBinTreeNode);
    }
    m_SVEDIGALLOC_MAX_NR_ELEMS_BinTreeNodes = 1024;
    m_SVEDIGALLOC_NR_USEDPTRS_BinTreeNodes = 0;
    for (int i = 0; i != 768; i++) {
        m_SVEDIGALLOC_FREEPTRS_MallocBinStruct[i] = m_SVEDIGALLOC_FREEBUF_MallocBinStruct + i * sizeof(SMallocBin);
    }
    m_sAllocColor = 0x4210;
    m_SVEDIGALLOC_MAX_NR_ELEMS_MallocBinStruct = 768;
    m_SVEDIGALLOC_NR_USEDPTRS_MallocBinStruct = 0;
}

// 0x00120540: ZMalloc::Reset (20 bytes)
void ZMalloc::Reset() {
    znew_placement<ZMalloc>(this);
}

// 0x00120554: ZMalloc::SetAllocDirection (32 bytes)
ISysMem::AllocDirection ZMalloc::SetAllocDirection(ISysMem::AllocDirection eAllocDirection) {
    const ISysMem::AllocDirection previous = m_AllocDirection != 0 ? ISysMem::AD_BACKWARD : ISysMem::AD_FORWARD;
    m_AllocDirection = ISysMem::AD_FORWARD;
    if (eAllocDirection == ISysMem::AD_BACKWARD) {
        m_AllocDirection = eAllocDirection;
    }
    return previous;
}

// 0x00120574: ZMalloc::MarkUsed (60 bytes)
void ZMalloc::MarkUsed(void *p) {
    SBinTreeNode *node = reinterpret_cast<SBinTreeNode *>(m_SVEDIGALLOC_FREEPTRS_BinTreeNodes[m_SVEDIGALLOC_NR_USEDPTRS_BinTreeNodes++]);
    node->m_lKey = static_cast<int32>(reinterpret_cast<uintptr>(p));
    m_MallocedBlocks.Insert(node);
}

// 0x001205b0: ZMalloc::MarkFree (92 bytes)
void ZMalloc::MarkFree(void *p) {
    SBinTreeNode *node = m_MallocedBlocks.Search(static_cast<int32>(reinterpret_cast<uintptr>(p)), 0);
    m_SVEDIGALLOC_FREEPTRS_BinTreeNodes[--m_SVEDIGALLOC_NR_USEDPTRS_BinTreeNodes] = reinterpret_cast<char *>(m_MallocedBlocks.Delete(node));
}

// 0x0012060c: ZMalloc::GetMallocBin (112 bytes)
SMallocBin *ZMalloc::GetMallocBin() {
    if (m_lFreeMallocBinStackPos != 0) {
        return m_FreeMallocBinList[--m_lFreeMallocBinStackPos];
    }
    SMallocBin *bin = reinterpret_cast<SMallocBin *>(m_SVEDIGALLOC_FREEPTRS_MallocBinStruct[m_SVEDIGALLOC_NR_USEDPTRS_MallocBinStruct++]);
    MarkUsed(bin);
    return bin;
}

// 0x0012067c: ZMalloc::FreeMallocBin (104 bytes)
void ZMalloc::FreeMallocBin(SMallocBin *pBin) {
    if (m_lFreeMallocBinStackPos == 100) {
        m_SVEDIGALLOC_FREEPTRS_MallocBinStruct[--m_SVEDIGALLOC_NR_USEDPTRS_MallocBinStruct] = reinterpret_cast<char *>(pBin);
        MarkFree(pBin);
    } else {
        m_FreeMallocBinList[m_lFreeMallocBinStackPos++] = pBin;
    }
}

// 0x001206e4: ZMallocTree::CopyData (12 bytes)
void ZMallocTree::CopyData(SBinTreeNode *pDst, SBinTreeNode *pSrc) {
    static_cast<SMallocBin *>(pDst)->m_pFirst = static_cast<SMallocBin *>(pSrc)->m_pFirst;
}

static const uint32 MALLOC_ALIGN_MASK = 0xf;
static const uint32 MALLOC_MIN_SPLIT_REMAINDER = 0x18;

// 0x001206f0: ZMalloc::Alloc (244 bytes)
char *ZMalloc::Alloc(int32 lSize, char *&pRealStart, char *&pRealEnd) {
    if (lSize == 0) {
        return 0;
    }
    int iOrigSize = lSize;
    lSize = lSize < sizeof(SMallocFreeHeader) ? sizeof(SMallocFreeHeader) : lSize;
    lSize += MALLOC_ALIGN_MASK;
    lSize &= ~MALLOC_ALIGN_MASK;
    SMallocBin *pBin = GetFreeBin(lSize);
    if (pBin == 0) {
        return 0;
    }
    SMallocFreeHeader *pFreeHeader = static_cast<SMallocFreeHeader *>(pBin->m_pFirst);
    RemoveFreeHeaderFromBins(pFreeHeader, pBin);
    SMallocHeader *pUsedHeader;
    if (m_AllocDirection != 0) {
        pUsedHeader = AllocBackward(pFreeHeader, lSize);
    } else {
        pUsedHeader = AllocForward(pFreeHeader, lSize);
    }
    if (pUsedHeader == 0) {
        return 0;
    }
    pRealStart = reinterpret_cast<char *>(pUsedHeader);
    int32 lFreeSize = pUsedHeader->m_lSize;
    if (lFreeSize < 0) {
        lFreeSize = -lFreeSize;
    }
    pRealEnd = reinterpret_cast<char *>(pUsedHeader) + lFreeSize + sizeof(SMallocHeader);
    pUsedHeader->m_lRequestedSize = iOrigSize;
    return reinterpret_cast<char *>(pUsedHeader + 1);
}

// 0x001207e4: ZMalloc::AllocForward (184 bytes)
SMallocHeader *ZMalloc::AllocForward(SMallocFreeHeader *pFreeHeader, int32 lSize) {
    SMallocHeader *remainder = reinterpret_cast<SMallocHeader *>(reinterpret_cast<char *>(pFreeHeader) + lSize + sizeof(SMallocHeader));
    uint32 remaining = pFreeHeader->m_lSize - lSize;
    if (remaining > MALLOC_MIN_SPLIT_REMAINDER) {
        int32 remainderSize = remaining - sizeof(SMallocHeader);
        remainder->m_lSize = remainderSize;
        remainder->m_lPrvSize = -lSize;
        AddHeaderToBin(static_cast<SMallocFreeHeader *>(remainder));
        reinterpret_cast<SMallocHeader *>(reinterpret_cast<char *>(remainder) + remaining)->m_lPrvSize = remainderSize;
    } else {
        lSize += remaining;
        reinterpret_cast<SMallocHeader *>(reinterpret_cast<char *>(pFreeHeader) + lSize + sizeof(SMallocHeader))->m_lPrvSize = -lSize;
    }
    pFreeHeader->m_lSize = -lSize;
    m_lTotalUsed += lSize + sizeof(SMallocHeader);
    return pFreeHeader;
}

// 0x0012089c: ZMalloc::AllocBackward (168 bytes)
SMallocHeader *ZMalloc::AllocBackward(SMallocFreeHeader *pFreeHeader, int32 lSize) {
    uint32 lSizeRemaining = pFreeHeader->m_lSize - lSize;
    if (lSizeRemaining > MALLOC_MIN_SPLIT_REMAINDER) {
        pFreeHeader->m_lSize = lSizeRemaining - sizeof(SMallocHeader);
        SMallocFreeHeader *pFreeHeader1 = reinterpret_cast<SMallocFreeHeader *>(reinterpret_cast<char *>(pFreeHeader) + lSizeRemaining);
        pFreeHeader1->m_lPrvSize = lSizeRemaining - sizeof(SMallocHeader);
        pFreeHeader1->m_lSize = -lSize;
        AddHeaderToBin(pFreeHeader);
        reinterpret_cast<SMallocHeader *>(reinterpret_cast<char *>(pFreeHeader1) + lSize + sizeof(SMallocHeader))->m_lPrvSize = -lSize;
        pFreeHeader = pFreeHeader1;
    } else {
        lSize += lSizeRemaining;
        reinterpret_cast<SMallocHeader *>(reinterpret_cast<char *>(pFreeHeader) + lSize + sizeof(SMallocHeader))->m_lPrvSize = -lSize;
    }
    pFreeHeader->m_lSize = -lSize;
    m_lTotalUsed += lSize + sizeof(SMallocHeader);
    return pFreeHeader;
}

// 0x00120944: ZMalloc::Free (264 bytes)
void ZMalloc::Free(void *p) {
    SMallocHeader *pUsedHeader = static_cast<SMallocHeader *>(p) - 1;
    m_lNrAllocs--;
    int32 lSize = -pUsedHeader->m_lSize;
    if (lSize < 0) {
        ZDebugBreak();
    }
    m_lTotalUsed -= lSize + sizeof(SMallocHeader);
    pUsedHeader->m_lSize = lSize;
    SMallocFreeHeader *pFreeHeader = static_cast<SMallocFreeHeader *>(pUsedHeader);
    SMallocHeader *pNxtHeader = reinterpret_cast<SMallocHeader *>(reinterpret_cast<char *>(pUsedHeader) + lSize) + 1;
    int32 lPrvSize = pUsedHeader->m_lPrvSize;
    SMallocHeader *pPrvHeader = 0;
    if (lPrvSize < 0) {
        lPrvSize = -lPrvSize;
    }
    if (lPrvSize != 0) {
        pPrvHeader = reinterpret_cast<SMallocHeader *>(reinterpret_cast<char *>(pUsedHeader) - lPrvSize) - 1;
    }
    if (pFreeHeader->m_lPrvSize > 0) {
        RemoveFreeHeaderFromBins(static_cast<SMallocFreeHeader *>(pPrvHeader), 0);
        lSize += pPrvHeader->m_lSize + sizeof(SMallocHeader);
        pPrvHeader->m_lSize = lSize;
        pFreeHeader = static_cast<SMallocFreeHeader *>(pPrvHeader);
    }
    pNxtHeader->m_lPrvSize = lSize;
    if (pNxtHeader->m_lSize > 0) {
        RemoveFreeHeaderFromBins(static_cast<SMallocFreeHeader *>(pNxtHeader), 0);
        lSize += pNxtHeader->m_lSize + sizeof(SMallocHeader);
        reinterpret_cast<SMallocHeader *>(reinterpret_cast<char *>(pFreeHeader) + lSize + sizeof(SMallocHeader))->m_lPrvSize = lSize;
    }
    pFreeHeader->m_lSize = lSize;
    AddHeaderToBin(pFreeHeader);
}

// 0x00120a4c: ZMalloc::Shrink (112 bytes)
void ZMalloc::Shrink(void *p, uint32 lNewSize) {
    lNewSize += 0xf;
    lNewSize &= ~0xf;
    int32 lSize = -static_cast<SMallocHeader *>(p)[-1].m_lSize;
    if (lSize < 0) {
        ZDebugBreak();
    }
    uint32 diffSize = lSize - lNewSize;
    if (diffSize < 0x20) {
        return;
    }
    static_cast<SMallocHeader *>(p)[-1].m_lSize = -static_cast<int32>(lNewSize);
    SMallocHeader *pFakeHeader = reinterpret_cast<SMallocHeader *>(static_cast<char *>(p) + lNewSize);
    pFakeHeader->m_lPrvSize = -static_cast<int32>(lNewSize);
    pFakeHeader->m_lSize = sizeof(SMallocHeader) - diffSize;
    SMallocHeader *pNextHeader = reinterpret_cast<SMallocHeader *>(static_cast<char *>(p) + lSize);
    pNextHeader->m_lPrvSize = sizeof(SMallocHeader) - diffSize;
    Free(pFakeHeader + 1);
}

// 0x00120abc: ZMalloc::RemoveFreeHeaderFromBins (160 bytes)
void ZMalloc::RemoveFreeHeaderFromBins(SMallocFreeHeader *pFreeHeader, SMallocBin *pBin) {
    if (pBin == 0) {
        pBin = static_cast<SMallocBin *>(m_FreeBins.Search(pFreeHeader->m_lSize + sizeof(SMallocHeader), 0));
    }
    if (pFreeHeader->m_pPrev) {
        pFreeHeader->m_pPrev->m_pNext = pFreeHeader->m_pNext;
    } else {
        pBin->m_pFirst = pFreeHeader->m_pNext;
    }
    if (pFreeHeader->m_pNext) {
        pFreeHeader->m_pNext->m_pPrev = pFreeHeader->m_pPrev;
    }
    if (pBin->m_pFirst == 0) {
        FreeMallocBin(static_cast<SMallocBin *>(m_FreeBins.Delete(pBin)));
    }
}

// 0x00120b5c: ZMalloc::GetBlockSize (8 bytes)
int ZMalloc::GetBlockSize() {
    return m_lTotalBlockSize;
}

// 0x00120b64: ZMalloc::AddBlock (124 bytes)
void ZMalloc::AddBlock(char *pBlockStart, uint32 iSize) {
    m_lTotalBlockSize += iSize;
    memset(pBlockStart, 0, iSize);
    SMallocBlockHeader *pBlockHeader = reinterpret_cast<SMallocBlockHeader *>(pBlockStart);
    pBlockHeader->m_lSize = iSize;
    pBlockHeader->m_pPrv = 0;
    pBlockHeader->m_pNxt = 0;
    SMallocHeader *pHeader = reinterpret_cast<SMallocHeader *>(pBlockHeader + 1);
    iSize -= sizeof(SMallocBlockHeader) + 2 * sizeof(SMallocHeader);
    pHeader->m_lSize = iSize;
    pHeader->m_lPrvSize = 0;
    SMallocHeader *pNxtHeader = reinterpret_cast<SMallocHeader *>(reinterpret_cast<char *>(pHeader) + iSize) + 1;
    pNxtHeader->m_lSize = 0;
    pNxtHeader->m_lPrvSize = iSize;
    AddHeaderToBin(static_cast<SMallocFreeHeader *>(pHeader));
}

// 0x00120be0: ZMalloc::RemoveBlock (44 bytes)
void ZMalloc::RemoveBlock(char *pBlockStart) {
#if defined(OPENBLOOD_TARGET_PS2)
    SMallocHeader *blockHeader = reinterpret_cast<SMallocHeader *>(pBlockStart);
    int32 blockSize = blockHeader->m_lRequestedSize;
    m_lTotalBlockSize -= blockSize;
    RemoveFreeHeaderFromBins(static_cast<SMallocFreeHeader *>(blockHeader + 1), 0);
#else
    SMallocBlockHeader *pBlockHeader = reinterpret_cast<SMallocBlockHeader *>(pBlockStart);
    m_lTotalBlockSize -= pBlockHeader->m_lSize;
    RemoveFreeHeaderFromBins(reinterpret_cast<SMallocFreeHeader *>(pBlockHeader + 1), 0);
#endif
}

// 0x00120c0c: ZMalloc::AddHeaderToBin (168 bytes)
void ZMalloc::AddHeaderToBin(SMallocFreeHeader *pHeader) {
    int32 key = pHeader->m_lSize + sizeof(SMallocHeader);
    SMallocBin *bin = static_cast<SMallocBin *>(m_FreeBins.Search(key, 0));
    if (bin == 0) {
        bin = GetMallocBin();
        bin->m_pFirst = 0;
        bin->m_lKey = key;
        m_FreeBins.Insert(bin);
    }
    pHeader->m_pPrev = 0;
    pHeader->m_pNext = bin->m_pFirst;
    bin->m_pFirst = pHeader;
    if (pHeader->m_pNext) {
        pHeader->m_pNext->m_pPrev = pHeader;
    }
}

// 0x00120cb4: ZMalloc::GetLargestFreeBlockSize (72 bytes)
uint32 ZMalloc::GetLargestFreeBlockSize() {
    SBinTreeNode *root = m_FreeBins.GetRoot();
    if (root != 0) {
        return m_FreeBins.Maximum(root)->m_lKey;
    }
    return 0;
}

// 0x00120cfc: ZMalloc::GetFreeBin (36 bytes)
// The result test keeps the call a normal jal; returning the call directly
// becomes a sibling jump in the pinned compiler.
SMallocBin *ZMalloc::GetFreeBin(int32 lSize) {
    SBinTreeNode *pNode = m_FreeBins.SearchLargerOrSame(lSize + sizeof(SMallocHeader), 0);
    if (pNode != 0)
        return static_cast<SMallocBin *>(pNode);
    return 0;
}

// 0x0043a1f0: znew_placement<ZMalloc> (48 bytes)
template ZMalloc *znew_placement<ZMalloc>(void *pMemory);

