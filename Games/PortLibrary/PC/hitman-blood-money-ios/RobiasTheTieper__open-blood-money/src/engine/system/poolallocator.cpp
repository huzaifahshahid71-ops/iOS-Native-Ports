#include "engine/system/poolallocator.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

ZPoolAllocator *ZPoolAllocator::s_PoolAllocators[32];

uint8 ZPoolAllocator::s_iNumPoolAllocators = 0;

// 0x001343e4: ZPoolAllocator::ResetAll (112 bytes)
void ZPoolAllocator::ResetAll() {
    for (int i = 0; i < s_iNumPoolAllocators; i++) {
        if (s_PoolAllocators[i]) {
            s_PoolAllocators[i]->Reset(0, 0, false);
        }
    }
}

// 0x00134454: ZPoolAllocator::CheckAllPools (104 bytes)
OBM_FN void ZPoolAllocator::CheckAllPools() {
    for (int i = 0; i < s_iNumPoolAllocators; i++) {
        if (s_PoolAllocators[i]) {
            s_PoolAllocators[i]->CheckPool();
        }
    }
}

// 0x001344bc: ZPoolAllocator::CheckPool (8 bytes)
void ZPoolAllocator::CheckPool() {}

// 0x001344c4: ZPoolAllocator::ReportHighWaterMarks (132 bytes)
OBM_FN void ZPoolAllocator::ReportHighWaterMarks() {
    if (g_pSysInterface->GetOption("PrintHighWaterMarks", 0)) {
        for (int i = 0; i < s_iNumPoolAllocators; i++) {
            if (s_PoolAllocators[i]) {
                s_PoolAllocators[i]->ReportHighWaterMark();
            }
        }
    }
}

// 0x00134548: ZPoolAllocator::ReportHighWaterMark (8 bytes)
OBM_FN void ZPoolAllocator::ReportHighWaterMark() {
}

// 0x00134550: ZPoolAllocator::ZPoolAllocator (68 bytes)
ZPoolAllocator::ZPoolAllocator(void *pBuffer, uint32 iSize, const char *pName, bool bDebug) {
    m_pName = pName;
    s_PoolAllocators[s_iNumPoolAllocators++] = this;
    Reset(pBuffer, iSize, bDebug);
}

// 0x00134594: ZPoolAllocator::~ZPoolAllocator (76 bytes)
ZPoolAllocator::~ZPoolAllocator() {
    for (int i = 0; i < s_iNumPoolAllocators; i++) {
        if (s_PoolAllocators[i] == this) {
            s_PoolAllocators[i] = 0;
        }
    }
}

// 0x001345e0: ZPoolAllocator::Reset (68 bytes)
void ZPoolAllocator::Reset(void *pBuffer, uint32 iSize, bool bDebug) {
    m_iAllocated = 0;
    m_iHighWaterMark = 0;
    if (pBuffer) {
        m_pBuffer = static_cast<char *>(pBuffer);
    }
    if (iSize) {
        m_iSize = iSize;
    }
    m_pBlockDataBegin = reinterpret_cast<ZBlockHeader *>(m_pBuffer + m_iSize);
    AddBlock(m_pBuffer, m_iSize);
}

// 0x00134624: ZPoolAllocator::Alloc (144 bytes)
OBM_FN void *ZPoolAllocator::Alloc(uint32 size) {
#if defined(OPENBLOOD_TARGET_PS2)
    size = (size + 3) & ~3;
#else
    size = (size + 7) & ~7;
#endif
    uint32 totalSize = size + sizeof(ZAllocHeader);
    ZBlockHeader *pBlockHeader = FindBestBlock(totalSize);
    if (!pBlockHeader) {
        return 0;
    }
    m_iAllocated += totalSize;
    if (m_iHighWaterMark < m_iAllocated) {
        m_iHighWaterMark = m_iAllocated;
    }
    ZAllocHeader *pHeader = reinterpret_cast<ZAllocHeader *>(pBlockHeader->pointer);
    pHeader->size = size;
    void *pData = pHeader + 1;
    ShrinkBlock(pBlockHeader, totalSize);
    return pData;
}

// 0x001346b4: ZPoolAllocator::Free (72 bytes)
void ZPoolAllocator::Free(void *p) {
    if (p) {
        ZAllocHeader *pHeader = static_cast<ZAllocHeader *>(p) - 1;
        m_iAllocated -= pHeader->size + sizeof(ZAllocHeader);
        AddBlock(reinterpret_cast<char *>(pHeader), pHeader->size + sizeof(ZAllocHeader));
    }
}

// 0x001346fc: ZPoolAllocator::AddBlock (280 bytes)
void ZPoolAllocator::AddBlock(char *pBlock, uint32 size) {
    ZBlockHeader *pEnd = reinterpret_cast<ZBlockHeader *>(m_pBuffer + m_iSize);
    ZBlockHeader *pBlockHeader;
    for (pBlockHeader = pEnd - 1; pBlockHeader >= m_pBlockDataBegin; --pBlockHeader) {
        if (pBlockHeader->pointer + pBlockHeader->size == pBlock) {
            ExpandBlockRight(pBlockHeader, size);
            break;
        }
        if (pBlockHeader->pointer == pBlock + size) {
            ExpandBlockLeft(pBlockHeader, size);
            break;
        }
    }
    if (pBlockHeader == m_pBlockDataBegin - 1) {
        if (m_pBlockDataBegin != pEnd && m_pBlockDataBegin->pointer + m_pBlockDataBegin->size != reinterpret_cast<char *>(m_pBlockDataBegin)) {
            ZDebugBreak();
        }
        m_pBlockDataBegin[-1].size = size;
        m_pBlockDataBegin--;
        m_pBlockDataBegin->pointer = pBlock;
        SortBlockHeaders();
    }
    ZBlockHeader *pLowest = m_pBlockDataBegin;
    char *lowestEnd = pLowest->pointer + pLowest->size;
    if (pLowest < reinterpret_cast<ZBlockHeader *>(lowestEnd)) {
        pLowest->size -= lowestEnd - reinterpret_cast<char *>(pLowest);
    }
}

// 0x00134814: ZPoolAllocator::ShrinkBlock (88 bytes)
void ZPoolAllocator::ShrinkBlock(ZBlockHeader *pBlockHeader, uint32 iAmountToShrink) {
    if (pBlockHeader->size == iAmountToShrink && pBlockHeader != reinterpret_cast<ZBlockHeader *>(m_pBuffer + m_iSize) - 1) {
        RemoveBlock(pBlockHeader);
        return;
    }
    pBlockHeader->size -= iAmountToShrink;
    pBlockHeader->pointer += iAmountToShrink;
}

// 0x0013486c: ZPoolAllocator::BlockHeaderSort (16 bytes)
int ZPoolAllocator::BlockHeaderSort(const void *a, const void *b) {
    return static_cast<const ZBlockHeader *>(b)->pointer - static_cast<const ZBlockHeader *>(a)->pointer;
}

// 0x0013487c: ZPoolAllocator::SortBlockHeaders (56 bytes)
void ZPoolAllocator::SortBlockHeaders() {
    qsort(m_pBlockDataBegin, reinterpret_cast<ZBlockHeader *>(m_pBuffer + m_iSize) - m_pBlockDataBegin, sizeof(ZBlockHeader), BlockHeaderSort);
}

// 0x001348b4: ZPoolAllocator::ExpandBlockRight (100 bytes)
void ZPoolAllocator::ExpandBlockRight(ZBlockHeader *pBlockHeader, uint32 iAmountToGrow) {
    pBlockHeader->size += iAmountToGrow;
    ZBlockHeader *pNeighbour = pBlockHeader > m_pBlockDataBegin ? pBlockHeader - 1 : 0;
    if (pNeighbour && pNeighbour->pointer == pBlockHeader->pointer + pBlockHeader->size) {
        pBlockHeader->size += pNeighbour->size;
        RemoveBlock(pNeighbour);
    }
}

// 0x00134918: ZPoolAllocator::ExpandBlockLeft (136 bytes)
void ZPoolAllocator::ExpandBlockLeft(ZBlockHeader *pBlockHeader, uint32 iAmountToGrow) {
    ZBlockHeader *pNeighbour = pBlockHeader < reinterpret_cast<ZBlockHeader *>(m_pBuffer + m_iSize) - 1 ? pBlockHeader + 1 : 0;
    pBlockHeader->size += iAmountToGrow;
    pBlockHeader->pointer -= iAmountToGrow;
    if (pNeighbour && pNeighbour->pointer + pNeighbour->size == pBlockHeader->pointer) {
        pBlockHeader->size += pNeighbour->size;
        pBlockHeader->pointer -= pNeighbour->size;
        RemoveBlock(pNeighbour);
    }
}

// 0x001349a0: ZPoolAllocator::RemoveBlock (260 bytes)
void ZPoolAllocator::RemoveBlock(ZBlockHeader *pBlockHeader) {
    ZBlockHeader *pBelow = pBlockHeader > m_pBlockDataBegin ? pBlockHeader - 1 : 0;
    ZBlockHeader *pAbove = pBlockHeader < reinterpret_cast<ZBlockHeader *>(m_pBuffer + m_iSize) - 1 ? pBlockHeader + 1 : 0;
    int removed;
    if (pAbove && pBelow && pAbove->pointer + pAbove->size == pBelow->pointer) {
        pAbove->size += pBelow->size + sizeof(ZAllocHeader);
        for (ZBlockHeader *pMoved = pBlockHeader - 2; pMoved >= m_pBlockDataBegin; --pMoved) {
            pMoved[2].pointer = pMoved[0].pointer;
            pMoved[2].size = pMoved[0].size;
        }
        removed = 2;
    } else {
        for (ZBlockHeader *pMoved = pBlockHeader - 1; pMoved >= m_pBlockDataBegin; --pMoved) {
            pMoved[1].pointer = pMoved[0].pointer;
            pMoved[1].size = pMoved[0].size;
        }
        removed = 1;
    }
    ZBlockHeader *pLowest = m_pBlockDataBegin;
    if (pLowest->pointer + pLowest->size == reinterpret_cast<char *>(pLowest)) {
        pLowest[removed].size += removed * sizeof(ZBlockHeader);
    }
    m_pBlockDataBegin = pLowest + removed;
}

// 0x00134aa4: ZPoolAllocator::FindBestBlock (76 bytes)
ZPoolAllocator::ZBlockHeader *ZPoolAllocator::FindBestBlock(uint32 size) {
    for (ZBlockHeader *pBlockHeader = reinterpret_cast<ZBlockHeader *>(m_pBuffer + m_iSize) - 1;
        pBlockHeader >= m_pBlockDataBegin; --pBlockHeader) {
        if (pBlockHeader->size >= size) {
            return pBlockHeader;
        }
    }
    return 0;
}

