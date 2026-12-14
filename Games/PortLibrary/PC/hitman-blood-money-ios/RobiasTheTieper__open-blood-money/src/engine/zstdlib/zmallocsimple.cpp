#include "engine/zstdlib/zmallocsimple.h"
#include "openblood/crt.h"

struct SMallocBlockHeader {
    uint32 lBlockSize;
};

typedef char check_malloc_block_header_size[sizeof(SMallocBlockHeader) == sizeof(uint32) ? 1 : -1];

enum { MIN_FREE_RANGE_SIZE = 8 };

// 0x00120d20: ZMallocSimple::ZMallocSimple (20 bytes)
ZMallocSimple::ZMallocSimple(uint32 lMaxNrFreeLinks, uint32 lAlignment) {
    m_lNrFreeLinks = 0;
    m_lTotalSize = 0;
    m_lAlignment = lAlignment;
    m_lMaxNrFreeLinks = lMaxNrFreeLinks;
}

// 0x00120d34: ZMallocSimple::~ZMallocSimple (8 bytes)
ZMallocSimple::~ZMallocSimple() {}

// 0x00120d3c: ZMallocSimple::Alloc (268 bytes)
char *ZMallocSimple::Alloc(uint32 lSize, char *&pRealStart, char *&pRealEnd) {
    if (lSize == 0) {
        return 0;
    }
    lSize += m_lAlignment;
    lSize = lSize + m_lAlignment - 1;
    uint32 lBlockSize = lSize & -m_lAlignment;
    uint32 lBestRemainder = ~static_cast<uint32>(0);
    SFreeLink *pBest = 0;
    SFreeLink *pLink = m_aFreeLinks;
    for (uint32 i = 0; i < m_lNrFreeLinks; i++, pLink++) {
        if (pLink->m_lFreeSize < lBlockSize) {
            continue;
        }
        uint32 lRemainder = pLink->m_lFreeSize - lBlockSize;
        if (lRemainder < lBestRemainder) {
            lBestRemainder = lRemainder;
            pBest = pLink;
            if (lRemainder < MIN_FREE_RANGE_SIZE) {
                break;
            }
        }
    }
    if (pBest) {
        char *pBlock = pBest->m_pFreeRam;
        if (lBestRemainder < MIN_FREE_RANGE_SIZE) {
            lBlockSize += lBestRemainder;
        }
        reinterpret_cast<SMallocBlockHeader *>(pBlock)->lBlockSize = lBlockSize;
        char *pBlockEnd = pBlock + lBlockSize;
        pBest->m_pFreeRam = pBlockEnd;
        pBest->m_lFreeSize -= lBlockSize;
        if (pBest->m_lFreeSize == 0) {
            FreeFreeLink(pBest);
        }
        pRealStart = pBlock;
        pRealEnd = pBlockEnd;
        return pBlock + m_lAlignment;
    }
    return 0;
}

// 0x00120e48: ZMallocSimple::Free (212 bytes)
void ZMallocSimple::Free(char *pRam) {
    if (!pRam) {
        return;
    }
    char *pBlock = pRam - m_lAlignment;
    uint32 lSize = reinterpret_cast<const SMallocBlockHeader *>(pBlock)->lBlockSize;
    SFreeLink *pLastNeighbour = 0;
    SFreeLink *pFreeLink = m_aFreeLinks;
    for (uint32 i = 0; i < m_lNrFreeLinks; i++, pFreeLink++) {
        if (pBlock + lSize == pFreeLink->m_pFreeRam) {
            lSize += pFreeLink->m_lFreeSize;
            pFreeLink->m_pFreeRam = pBlock;
            pFreeLink->m_lFreeSize = lSize;
        } else if (pFreeLink->m_pFreeRam + pFreeLink->m_lFreeSize == pBlock) {
            lSize += pFreeLink->m_lFreeSize;
            pBlock = pFreeLink->m_pFreeRam;
            pFreeLink->m_lFreeSize = lSize;
        } else {
            continue;
        }
        if (pLastNeighbour) {
            FreeFreeLink(pLastNeighbour);
            return;
        }
        pLastNeighbour = pFreeLink;
    }
    if (pLastNeighbour) {
        return;
    }
    SFreeLink *pNewLink = AllocFreeLink();
    if (pNewLink) {
        pNewLink->m_pFreeRam = pBlock;
        pNewLink->m_lFreeSize = lSize;
    }
}

// 0x00120f1c: ZMallocSimple::AllocSize (20 bytes)
uint32 ZMallocSimple::AllocSize(const char *pRam) {
    return reinterpret_cast<const SMallocBlockHeader *>(pRam - m_lAlignment)->lBlockSize - m_lAlignment;
}

// 0x00120f30: ZMallocSimple::AddBlock (76 bytes)
void ZMallocSimple::AddBlock(char *pBlockStart, uint32 lSize) {
    m_lTotalSize += lSize;
    SFreeLink *pLink = AllocFreeLink();
    if (pLink) {
        pLink->m_pFreeRam = pBlockStart;
        pLink->m_lFreeSize = lSize;
    }
}

// 0x00120f7c: ZMallocSimple::AllocFreeLink (48 bytes)
SFreeLink *ZMallocSimple::AllocFreeLink() {
    if (m_lNrFreeLinks < m_lMaxNrFreeLinks) {
        return &m_aFreeLinks[m_lNrFreeLinks++];
    }
    return 0;
}

// 0x00120fac: ZMallocSimple::FreeFreeLink (80 bytes)
void ZMallocSimple::FreeFreeLink(SFreeLink *pFreeLink) {
    if (m_lNrFreeLinks) {
        m_lNrFreeLinks--;
        SFreeLink *pLast = &m_aFreeLinks[m_lNrFreeLinks];
        if (pFreeLink != pLast) {
            memcpy(pFreeLink, pLast, sizeof(SFreeLink));
        }
    }
}

