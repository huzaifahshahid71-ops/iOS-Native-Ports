#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_NORMALALLOCATOR_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_NORMALALLOCATOR_H

#include "openblood/engine_types.h"

class ZMalloc;
#include "engine/system/mallocallocator.h"

// Allocator that hands out blocks of one memory region through a ZMalloc. The
// virtual slots follow _ZTV16ZAllocatorNormal.
class ZAllocatorNormal : public ZAllocatorBase {
public:
    ZAllocatorNormal(char *pBlock, uint32 blockSize);
    virtual ~ZAllocatorNormal() {}
    virtual ISysMem::AllocDirection SetAllocDirection(ISysMem::AllocDirection eDirection);
    virtual char *Alloc(uint32 iSize, char *&pRealStart, char *&pRealEnd);
    virtual bool Free(char *pFree);
    virtual bool Shrink(char *pData, uint32 iNewSize);
    virtual void Reset();
    virtual uint32 GetFreeTotal();
    virtual uint32 GetLargestBlock();
    void AddTemporaryBlock(char *pAddr, uint32 iSize);
    virtual bool ReturnNullOnAllocFail() const;

private:
    char *m_pBlock;      // 0x4
    uint32 m_blockSize;  // 0x8
    ZMalloc *m_pAlloc;   // 0xc
};

typedef char check_zallocatornormal_size[(sizeof(void *) != 4 || (sizeof(ZAllocatorNormal) == 0x10)) ? 1 : -1];
typedef char check_zallocatornormal_align[(sizeof(void *) != 4 || (__alignof__(ZAllocatorNormal) == 4)) ? 1 : -1];

#endif
