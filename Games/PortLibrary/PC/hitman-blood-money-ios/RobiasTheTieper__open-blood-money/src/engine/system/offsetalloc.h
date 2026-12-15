#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_OFFSETALLOC_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_OFFSETALLOC_H

#include "openblood/engine_types.h"

struct REFTAB;

class ZOffsetAlloc {
public:
    struct ZLink {
        uint32 m_lOffset;
        uint32 m_lSize;
    };

    ZOffsetAlloc(uint32 lStartOffset, uint32 lEndOffset, uint32 lMaxNrAllocs, ZLink *pBuffer);
    virtual ~ZOffsetAlloc();
    int32 Alloc(uint32 lSize, bool bLargeUseHigh);
    int32 AllocHi(uint32 lSize);
    void GetFreeList(REFTAB *pFreeList) const;
    void Free(uint32 lOffset, uint32 lSize);
    int32 GetLargestFreeBlock();
    void Reset(uint32 lStartOffset, uint32 lEndOffset);
    void AddFreeSpace(uint32 lOffset, uint32 lSize);
    void CopyLastToCurrent(ZLink *pLink);

protected:
    ZLink *m_pLinks;                    // 0x04
    uint32 m_lNrLinks;                  // 0x08
    uint32 m_lMaxNrLinks;               // 0x0c
    bool m_bUserSuppliedLinkBuffer;     // 0x10
};

typedef char check_zoffsetalloc_zlink_size[(sizeof(ZOffsetAlloc::ZLink) == 0x8) ? 1 : -1];
typedef char check_zoffsetalloc_size[(sizeof(void *) != 4 || (sizeof(ZOffsetAlloc) == 0x14)) ? 1 : -1];

#endif
