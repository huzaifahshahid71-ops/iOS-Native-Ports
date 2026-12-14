#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_POOLALLOCATOR_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_POOLALLOCATOR_H

#include "openblood/engine_types.h"
class ZPoolAllocator {
public:
    struct ZBlockHeader {
        uint32 size;
        char *pointer;
#if !defined(OPENBLOOD_TARGET_PS2)
        // The header array starts at m_pBuffer + m_iSize, which is only 4-byte
        // aligned for pools whose size comes from the PS2 (for example
        // 0x2004). A pointer member would require 8-byte alignment there, so
        // the host struct is packed; its stride becomes 12 instead of 16 and
        // the allocator's arithmetic uses sizeof consistently.
    } __attribute__((packed));
#else
    };
#endif

    struct ZAllocHeader {
        uint32 size;
#if !defined(OPENBLOOD_TARGET_PS2)
        // The data handed to the caller follows this header. Native pool
        // clients (REFTABs, event lists) contain pointers and need eight-byte
        // alignment, so the header is padded and allocation sizes are rounded
        // to eight in Alloc.
        uint32 m_Pad;
#endif
    };

    ZPoolAllocator(void *pBuffer, uint32 iSize, const char *pName, bool bDebug);
    ~ZPoolAllocator();
    void *Alloc(uint32 size);
    void Free(void *p);
    void Reset(void *pBuffer, uint32 iSize, bool bDebug);
    static void CheckAllPools();
    static void ReportHighWaterMarks();
    void CheckPool();
    void ReportHighWaterMark();
    static void ResetAll();

#if !defined(OPENBLOOD_TARGET_PS2)
    // True when a pointer was handed out by Alloc (and so belongs to this pool).
    // The pool-backed reference tables fall back to the heap when their pool is
    // full and use this to pick the matching release.
    bool Owns(const void *p) const {
        return p >= m_pBuffer && p < m_pBuffer + m_iSize;
    }
#endif

    uint32 m_iAllocated; // 0x0
    uint32 m_iHighWaterMark; // 0x4
    const char *m_pName; // 0x8
    static ZPoolAllocator *s_PoolAllocators[32];
    static uint8 s_iNumPoolAllocators;
private:
    char *m_pBuffer; // 0xc
    uint32 m_iSize; // 0x10
    ZBlockHeader *m_pBlockDataBegin; // 0x14

    void AddBlock(char *pBlock, uint32 size);
    ZBlockHeader *FindBestBlock(uint32 size);
    void ShrinkBlock(ZBlockHeader *pBlockHeader, uint32 iAmountToShrink);
    void ExpandBlockRight(ZBlockHeader *pBlockHeader, uint32 iAmountToGrow);
    void ExpandBlockLeft(ZBlockHeader *pBlockHeader, uint32 iAmountToGrow);
    void RemoveBlock(ZBlockHeader *pBlockHeader);
    void SortBlockHeaders();
    static int BlockHeaderSort(const void *a, const void *b);
};

typedef char check_zpoolallocator_size[(sizeof(void *) != 4 || (sizeof(ZPoolAllocator) == 0x18)) ? 1 : -1];

#endif
