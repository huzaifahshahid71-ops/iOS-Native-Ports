#include "engine/system/_ps2/sysmemps2.h"
#include "engine/system/normalallocator.h"
#include "openblood/crt.h"

uint32 g_lGlacierMemSize = 0;

char *g_pGlacierMem = 0;

// 0x002be2d8: ZSysMem::InitializeCriticalSection (8 bytes)
void ZSysMem::InitializeCriticalSection() {}

// 0x002be2e0: ZSysMem::EnterCriticalSection (8 bytes)
void ZSysMem::EnterCriticalSection() {}

// 0x002be2e8: ZSysMem::LeaveCriticalSection (8 bytes)
void ZSysMem::LeaveCriticalSection() {}

// 0x002be2f0: ZSysMem::CreateAllocators (252 bytes)
void ZSysMem::CreateAllocators() {
    static ZAllocatorNormal DefaultAllocator(g_pGlacierMem, g_lGlacierMemSize);

    SetAllocator(DEFAULT_MEM, &DefaultAllocator);
    SetAllocator(SLOW_MEM, &DefaultAllocator);
    SetAllocator(FAST_MEM, &DefaultAllocator);
    SetAllocator(STATIC_MEM, &DefaultAllocator);
    SetAllocator(RENDERCPU_MEM, 0);
    SetAllocator(RENDERPRIMACCESS_MEM, 0);
}

// 0x002be3ec: ZSysMem::DestroyAllocators (60 bytes)
void ZSysMem::DestroyAllocators() {
    Reset();
    memset(m_pAllocatorList, 0, sizeof(m_pAllocatorList));
}
