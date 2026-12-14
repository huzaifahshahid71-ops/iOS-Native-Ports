#include "engine/system/allocators.h"
#include "engine/system/mallocallocator.h"
#include "engine/system/debugbreak.h"
#include "openblood/crt.h"
#include "engine/system/_ps2/ps2registers.h"

// 0x0012dc98: operator new (284 bytes)
void *operator new(size_t size, EAllocType memory) {
    void *pMemory = 0;
    if (!size)
        return pMemory;
    if (size > 0x40000000)
        ZDebugBreak();
    if (!ISysMem::Exists())
        pMemory = malloc(size);
    else
        pMemory = static_cast<ZSysMem &>(ISysMem::Instance()).New(memory, size);
    if (!pMemory) {
        uint32 iColor;
        ZAllocatorBase *pAllocBase = ISysMem::Instance().GetAllocator(memory);
        if (pAllocBase && pAllocBase->ReturnNullOnAllocFail())
            return 0;
        ISysMem::Instance().GetAllocator(DEFAULT_MEM);
        iColor = 0xffff;
        for (;;) {
            *reinterpret_cast<volatile uint64 *>(GS_BGCOLOR_ADDRESS) = static_cast<uint64>(iColor);
            for (uint32 iWait = 0; iWait < 0x1000; iWait++)
                ;
            iColor = ((iColor + 0xff00) & 0xff00) | ((iColor + 1) & 0xff);
        }
    }
    return pMemory;
}

// 0x0012ddb4: operator delete (52 bytes)
void operator delete(void *p) {
    if (ZComponentSingleton<ISysMem, ZGlobalComponentBase>::m_pInstance && p)
        static_cast<ZSysMem *>(ZComponentSingleton<ISysMem, ZGlobalComponentBase>::m_pInstance)->Delete(static_cast<char *>(p));
}

// 0x0012dde8: operator new (24 bytes)
void *operator new(size_t size) { return operator new(size, DEFAULT_MEM); }

// 0x0012de00: operator new[] (24 bytes)
void *operator new[](size_t size) { return operator new[](size, DEFAULT_MEM); }

// 0x0012de18: operator delete[] (20 bytes)
void operator delete[](void *p) { operator delete(p); }

// 0x0012de2c: operator new[] (20 bytes)
void *operator new[](size_t size, EAllocType memory) { return operator new(size, memory); }

