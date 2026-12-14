#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SYSTEMALLOCATORSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SYSTEMALLOCATORSDL_H

#include "engine/system/mallocallocator.h"

class ZAllocatorSystem : public ZAllocatorBase {
public:
    ZAllocatorSystem();
    virtual ISysMem::AllocDirection SetAllocDirection(ISysMem::AllocDirection direction);
    virtual char *Alloc(uint32 size, char *&outStart, char *&outEnd);
    virtual bool Free(char *address);
    virtual bool Shrink(char *address, uint32 size);
    virtual void Reset();
    virtual uint32 GetFreeTotal();
    virtual uint32 GetLargestBlock();
    virtual bool ReturnNullOnAllocFail() const;

private:
    ISysMem::AllocDirection m_Direction;
};

#endif
