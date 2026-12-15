#include "engine/zstdlib/mempool.h"

// 0x00116890: CMemPool::CMemPool (12 bytes)
CMemPool::CMemPool() {
    m_pxPool = 0;
    m_pAllocTable = 0;
#if !defined(OPENBLOOD_TARGET_PS2)
    m_bOwnPool = false;
#endif
}

// 0x0011689c: CMemPool::CMemPool (12 bytes)

// 0x001168a8: CMemPool::~CMemPool (20 bytes)
CMemPool::~CMemPool() {
    DeInit();
}

// 0x001168bc: CMemPool::~CMemPool (20 bytes)

// 0x001168d0: CMemPool::InitAllocTable (56 bytes)
void CMemPool::InitAllocTable() {
    uint16 *pTable = m_pAllocTable;
    for (int iBlock = 0; iBlock < m_iEntries; iBlock++) {
        pTable[iBlock] = iBlock;
    }
}

// 0x00116908: CMemPool::Init (116 bytes)
void CMemPool::Init(int iBlockSize, int iEntries, int iAlign) {
    iBlockSize += (iAlign - iBlockSize) & (iAlign - 1);
    m_iEntries = iEntries;
    m_iBlockSize = iBlockSize;
    m_iNumAlloc = 0;
    int iPoolBytes = iBlockSize * iEntries;
    iPoolBytes += iPoolBytes & 1;
    char *pMemory = new char[iPoolBytes + iEntries * 2];
    m_pxPool = pMemory;
    m_pAllocTable = reinterpret_cast<uint16 *>(pMemory + iPoolBytes);
    m_bOwnPool = true;
    InitAllocTable();
}

// 0x0011697c: CMemPool::Init (84 bytes)
void CMemPool::Init(int iBlockSize, int iEntries, void *pPool, int iAlign) {
    m_pxPool = pPool;
    iBlockSize += (iAlign - iBlockSize) & (iAlign - 1);
    m_iBlockSize = iBlockSize;
    m_iEntries = iEntries;
    m_iNumAlloc = 0;
    m_pAllocTable = new uint16[iEntries];
    m_bOwnPool = false;
    InitAllocTable();
}

// 0x001169d0: CMemPool::DeInit (72 bytes)
void CMemPool::DeInit() {
#if defined(OPENBLOOD_TARGET_PS2)
    if (m_bOwnPool) {
        if (m_pxPool) {
            operator delete(m_pxPool);
        }
    } else {
        if (m_pAllocTable) {
            operator delete(m_pAllocTable);
        }
    }
#else
    // An owned pool includes the allocation table at the end of the same array.
    // With external storage, only the separately allocated table belongs to us.
    if (m_bOwnPool) {
        delete[] static_cast<char *>(m_pxPool);
    } else {
        delete[] m_pAllocTable;
    }
    m_pAllocTable = 0;
#endif
    m_pxPool = 0;
}

// 0x00116a18: CMemPool::Alloc (64 bytes)
void *CMemPool::Alloc() {
    if (m_iNumAlloc == m_iEntries) {
        return 0;
    }
    return static_cast<char *>(m_pxPool) + m_pAllocTable[m_iNumAlloc++] * m_iBlockSize;
}

// 0x00116a58: CMemPool::Alloc (80 bytes)
void *CMemPool::Alloc(int &iBlock) {
    if (m_iNumAlloc == m_iEntries) {
        iBlock = -1;
        return 0;
    }
    iBlock = m_pAllocTable[m_iNumAlloc++];
    return static_cast<char *>(m_pxPool) + iBlock * m_iBlockSize;
}

// 0x00116aa8: CMemPool::DeAlloc (60 bytes)
void CMemPool::DeAlloc(void *pxBlock) {
    m_pAllocTable[--m_iNumAlloc] = (static_cast<char *>(pxBlock) - static_cast<char *>(m_pxPool)) / static_cast<unsigned int>(m_iBlockSize);
}

