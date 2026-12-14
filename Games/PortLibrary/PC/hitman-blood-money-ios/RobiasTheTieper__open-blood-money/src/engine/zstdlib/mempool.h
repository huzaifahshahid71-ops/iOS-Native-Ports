#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_MEMPOOL_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_MEMPOOL_H

#include "openblood/engine_types.h"

class CMemPool {
public:
    CMemPool();
    ~CMemPool();

    void Init(int iBlockSize, int iEntries, int iAlign);
    void Init(int iBlockSize, int iEntries, void *pPool, int iAlign);
    void DeInit();
    void *Alloc();
    void *Alloc(int &iBlock);
    void DeAlloc(void *pxBlock);
    void *GetPoolBase() const { return m_pxPool; }
    bool IsFull() const { return m_iNumAlloc == m_iEntries; }
    // Block-addressed access used by the tree nodes: a block index is an offset
    // in block units into the pool storage.
    void *GetPtrFromBlockNum(int iBlock) const { return static_cast<char *>(m_pxPool) + iBlock * m_iBlockSize; }

private:
    void InitAllocTable();

    void *m_pxPool; // 0x0
    uint16 *m_pAllocTable; // 0x4
    int m_iEntries; // 0x8
    int m_iBlockSize; // 0xc
    int m_iNumAlloc; // 0x10
    bool m_bOwnPool; // 0x14
};

typedef char check_cmempool_size[(sizeof(void *) != 4 || (sizeof(CMemPool) == 0x18)) ? 1 : -1];

#endif
