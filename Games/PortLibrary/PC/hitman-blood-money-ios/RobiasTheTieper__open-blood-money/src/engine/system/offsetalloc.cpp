#include "engine/system/offsetalloc.h"
#include "engine/zstdlib/reftab.h"
#include "engine/system/debugbreak.h"
#include "engine/system/minmaxoperator.h"

// 0x00133d0c: ZOffsetAlloc::ZOffsetAlloc (132 bytes)
ZOffsetAlloc::ZOffsetAlloc(uint32 lStartOffset, uint32 lEndOffset, uint32 lMaxNrAllocs, ZLink *pBuffer) {
    m_bUserSuppliedLinkBuffer = pBuffer != 0;
    if (m_bUserSuppliedLinkBuffer) {
        m_pLinks = pBuffer;
    } else {
        m_pLinks = new ZLink[lMaxNrAllocs];
    }
    m_lMaxNrLinks = lMaxNrAllocs;
    Reset(lStartOffset, lEndOffset);
}

// 0x00133d90: ZOffsetAlloc::~ZOffsetAlloc (52 bytes)
ZOffsetAlloc::~ZOffsetAlloc() {
    if (!m_bUserSuppliedLinkBuffer) {
        operator delete(m_pLinks);
    }
}

// 0x00133dc4: ZOffsetAlloc::~ZOffsetAlloc (64 bytes)

// 0x00133e04: ZOffsetAlloc::Reset (48 bytes)
void ZOffsetAlloc::Reset(uint32 lStartOffset, uint32 lEndOffset) {
    m_lNrLinks = 0;
    if (!(lStartOffset < lEndOffset)) {
        ZDebugBreak();
    }
    AddFreeSpace(lStartOffset, lEndOffset - lStartOffset);
}

// 0x00133e34: ZOffsetAlloc::CopyLastToCurrent (44 bytes)
void ZOffsetAlloc::CopyLastToCurrent(ZLink *pLink) {
    m_lNrLinks--;
    const ZLink &rLast = m_pLinks[m_lNrLinks];
    uint32 lOffset = rLast.m_lOffset;
    uint32 lSize = rLast.m_lSize;
    pLink->m_lSize = lSize;
    pLink->m_lOffset = lOffset;
}

// 0x00133e60: ZOffsetAlloc::AddFreeSpace (36 bytes)
void ZOffsetAlloc::AddFreeSpace(uint32 lOffset, uint32 lSize) {
    ZLink *pLink = &m_pLinks[m_lNrLinks++];
    pLink->m_lOffset = lOffset;
    pLink->m_lSize = lSize;
}

// 0x00133e84: ZOffsetAlloc::GetLargestFreeBlock (64 bytes)
int32 ZOffsetAlloc::GetLargestFreeBlock() {
    uint32 lLargest = 0;
    const ZLink *pLink = m_pLinks;
    for (uint32 i = 0; i != m_lNrLinks; i++, pLink++) {
        lLargest = ZMAX(lLargest, pLink->m_lSize);
    }
    return lLargest;
}

// 0x00133ec4: ZOffsetAlloc::GetFreeList (196 bytes)
void ZOffsetAlloc::GetFreeList(REFTAB *pFreeList) const {
    const ZLink *pLink = m_pLinks;
    for (uint32 i = 0; i != m_lNrLinks; i++, pLink++) {
        if (pFreeList->Size() == 1) {
            pFreeList->Add(pLink->m_lOffset);
            pFreeList->Add(pLink->m_lSize);
        } else {
            *pFreeList->Add(pLink->m_lSize) = pLink->m_lOffset;
        }
    }
}

// 0x00133f88: ZOffsetAlloc::Free (248 bytes)
void ZOffsetAlloc::Free(uint32 lOffset, uint32 lSize) {
    const uint32 lEnd = lOffset + lSize;
    ZLink *pMerged;
    uint32 i = 0;
    ZLink *pLink = m_pLinks;
    while (i != m_lNrLinks) {
        if (pLink->m_lOffset == lEnd) {
            pLink->m_lOffset -= lSize;
            i++;
            pLink->m_lSize += lSize;
            pMerged = pLink;
            pLink++;
            for (; i < m_lNrLinks; i++, pLink++) {
                if (pLink->m_lOffset + pLink->m_lSize == lOffset) {
                    pMerged->m_lOffset -= pLink->m_lSize;
                    pMerged->m_lSize += pLink->m_lSize;
                    CopyLastToCurrent(pLink);
                    return;
                }
            }
            return;
        }
        if (pLink->m_lOffset + pLink->m_lSize == lOffset) {
            pLink->m_lSize += lSize;
            i++;
            pMerged = pLink;
            pLink++;
            for (; i < m_lNrLinks; i++, pLink++) {
                if (pLink->m_lOffset == lEnd) {
                    pMerged->m_lSize += pLink->m_lSize;
                    CopyLastToCurrent(pLink);
                    return;
                }
            }
            return;
        }
        i++;
        pLink++;
    }
    AddFreeSpace(lOffset, lSize);
}

// 0x00134080: ZOffsetAlloc::AllocHi (164 bytes)
int32 ZOffsetAlloc::AllocHi(uint32 lSize) {
    ZLink *pBest = 0;
    ZLink *pLink = m_pLinks;
    for (uint32 i = 0; i != m_lNrLinks; i++, pLink++) {
        if (pLink->m_lSize >= lSize) {
            if (pLink->m_lSize == lSize) {
                const int32 lOffset = pLink->m_lOffset;
                CopyLastToCurrent(pLink);
                return lOffset;
            }
            if (!pBest || pBest->m_lOffset < pLink->m_lOffset) {
                pBest = pLink;
            }
        }
    }
    if (!pBest) {
        return -1;
    }
    pBest->m_lSize -= lSize;
    return pBest->m_lOffset + pBest->m_lSize;
}

// 0x00134124: ZOffsetAlloc::Alloc (168 bytes)
int32 ZOffsetAlloc::Alloc(uint32 lSize, bool bLargeUseHigh) {
    ZLink *pBest = 0;
    ZLink *pLink = m_pLinks;
    for (uint32 i = 0; i != m_lNrLinks; i++, pLink++) {
        if (pLink->m_lSize >= lSize) {
            if (pLink->m_lSize == lSize) {
                const int32 lOffset = pLink->m_lOffset;
                CopyLastToCurrent(pLink);
                return lOffset;
            }
            if (!pBest || pLink->m_lSize < pBest->m_lSize) {
                pBest = pLink;
            }
        }
    }
    if (!pBest) {
        return -1;
    }
    const int32 lOffset = pBest->m_lOffset;
    pBest->m_lOffset += lSize;
    pBest->m_lSize -= lSize;
    return lOffset;
}

