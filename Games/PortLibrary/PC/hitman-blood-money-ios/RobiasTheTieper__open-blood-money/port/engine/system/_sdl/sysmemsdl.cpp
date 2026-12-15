#include "engine/system/_ps2/sysmemps2.h"
#include "engine/system/normalallocator.h"
#include "engine/system/_sdl/systemallocatorsdl.h"
#include "engine/system/scratchpad.h"
#include "engine/system/_sdl/placementnewsdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

char *g_pGlacierMem = 0;
uint32 g_lGlacierMemSize = 0;
static ZAllocatorNormal *s_pNormalAllocator;

void ZSysMem::InitializeCriticalSection() {}

void ZSysMem::EnterCriticalSection() {}

void ZSysMem::LeaveCriticalSection() {}

static ZAllocatorBase *DefaultAllocator()
{
    if (SDL_getenv("OPENBLOOD_SYSTEM_HEAP")) {
        static ZAllocatorSystem SystemAllocator;
        return &SystemAllocator;
    }
    alignas(ZAllocatorNormal) static unsigned char aStorage[sizeof(ZAllocatorNormal)];
    s_pNormalAllocator = new (aStorage) ZAllocatorNormal(g_pGlacierMem, g_lGlacierMemSize);
    return s_pNormalAllocator;
}

void ZSysMem::CreateAllocators()
{
    ZAllocatorBase *pDefault = DefaultAllocator();
    SetAllocator(DEFAULT_MEM, pDefault);
    SetAllocator(SLOW_MEM, pDefault);
    SetAllocator(FAST_MEM, pDefault);
    SetAllocator(STATIC_MEM, pDefault);
    SetAllocator(RENDERCPU_MEM, 0);
    SetAllocator(RENDERPRIMACCESS_MEM, 0);
}

void ZSysMem::DestroyAllocators()
{
    memset(m_pAllocatorList, 0, sizeof(m_pAllocatorList));
    if (s_pNormalAllocator) {
        s_pNormalAllocator->~ZAllocatorNormal();
        s_pNormalAllocator = 0;
    }
}
