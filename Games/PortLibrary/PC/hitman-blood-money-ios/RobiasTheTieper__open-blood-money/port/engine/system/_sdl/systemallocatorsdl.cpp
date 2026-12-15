#include "engine/system/_sdl/systemallocatorsdl.h"
#include "openblood/crt.h"

static const uint32 SYSTEM_HEAP_REPORTED_SIZE = 0x7fffffff;

ZAllocatorSystem::ZAllocatorSystem()
    : m_Direction(ISysMem::AD_FORWARD)
{
}

ISysMem::AllocDirection ZAllocatorSystem::SetAllocDirection(ISysMem::AllocDirection direction)
{
    ISysMem::AllocDirection previous = m_Direction;
    m_Direction = direction;
    return previous;
}

char *ZAllocatorSystem::Alloc(uint32 size, char *&outStart, char *&outEnd)
{
    if (size == 0)
        return 0;
    char *pData = static_cast<char *>(calloc(1, size));
    outStart = pData;
    outEnd = pData + size;
    return pData;
}

bool ZAllocatorSystem::Free(char *address)
{
    free(address);
    return true;
}

bool ZAllocatorSystem::Shrink(char *, uint32)
{
    return true;
}

void ZAllocatorSystem::Reset() {}

uint32 ZAllocatorSystem::GetFreeTotal()
{
    return SYSTEM_HEAP_REPORTED_SIZE;
}

uint32 ZAllocatorSystem::GetLargestBlock()
{
    return SYSTEM_HEAP_REPORTED_SIZE;
}

bool ZAllocatorSystem::ReturnNullOnAllocFail() const
{
    return false;
}
