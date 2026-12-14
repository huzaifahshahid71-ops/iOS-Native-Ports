#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_MALLOCALLOCATOR_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_MALLOCALLOCATOR_H

#include "openblood/engine_types.h"
#include "engine/system/sysmem.h"

// Abstract allocator interface; the vtable slots follow _ZTV14ZAllocatorBase.
// The destructor is inline so derived destructors store this vtable directly.
#pragma interface

class ZAllocatorBase {
public:
    virtual ~ZAllocatorBase() {}
    virtual ISysMem::AllocDirection SetAllocDirection(ISysMem::AllocDirection direction) = 0;
    virtual char *Alloc(uint32 size, char *&outStart, char *&outEnd) = 0;
    virtual bool Free(char *address) = 0;
    virtual bool Shrink(char *address, uint32 size) = 0;
    virtual void Reset() = 0;
    virtual uint32 GetFreeTotal() = 0;
    virtual uint32 GetLargestBlock() = 0;
    virtual bool ReturnNullOnAllocFail() const = 0;
};

typedef char check_zallocatorbase_size[(sizeof(void *) != 4 || (sizeof(ZAllocatorBase) == 0x4)) ? 1 : -1];

#endif
