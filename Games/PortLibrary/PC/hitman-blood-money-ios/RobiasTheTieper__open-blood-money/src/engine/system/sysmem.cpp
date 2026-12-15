#include "engine/system/sysmem.h"
#include "engine/system/mallocallocator.h"
#include "openblood/crt.h"
#include "engine/system/_ps2/ps2registers.h"

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) { return pMemory; }
#endif

template <> template <>
struct ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem> {
    static ZComponentBase *Create();
    static void Destroy(ZComponentBase *p);
    static void SetInstance(ZComponentBase *p);
};

// 0x0012e030: ZSysMem::ZSysMem (112 bytes)
ZSysMem::ZSysMem() {
    memset(m_pAllocatorList, 0, sizeof(m_pAllocatorList));
    memset(m_pDebugHandlers, 0, sizeof(m_pDebugHandlers));
    m_iNrDebugHandlers = 0;
    m_File = 0;
    m_Line = 0;
    InitializeCriticalSection();
    CreateAllocators();
}

// 0x0012e0a0: ZSysMem::~ZSysMem (92 bytes)
ZSysMem::~ZSysMem() {
    EnterCriticalSection();
    DestroyAllocators();
    LeaveCriticalSection();
}

template <>
ISysMem *ZComponentSingleton<ISysMem, ZGlobalComponentBase>::m_pInstance = 0;

#if !defined(OPENBLOOD_HOST_TEST)
struct ZSysMemProducer_t : ZComponentProducerData {
    ZSysMemProducer_t(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem>::Create,
              &ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem>::Destroy,
              &ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem>::SetInstance,
              parameters) {
        if (GetType() == DEPENDENT) {
            AddDependency(ZGlobalComponentBase::ComponentId());
        }
    }
};
ZSysMemProducer_t ZSysMemProducer("ZSysMem", 1, "");
#endif

// 0x0012e15c: ZSysMem::SetAllocator (76 bytes)
void ZSysMem::SetAllocator(EAllocType eType, ZAllocatorBase *pAllocator) {
    EnterCriticalSection();
    m_pAllocatorList[eType].m_pAllocator = pAllocator;
    LeaveCriticalSection();
}

// 0x0012e1a8: ZSysMem::GetAllocator (16 bytes)
ZAllocatorBase *ZSysMem::GetAllocator(EAllocType eType) {
    return m_pAllocatorList[eType].m_pAllocator;
}

// 0x0012e1b8: ZSysMem::SetAllocDirection (128 bytes)
void ZSysMem::SetAllocDirection(ISysMem::AllocDirection eDirection) {
    EnterCriticalSection();
    for (int index = 0; index != END_OF_ALLOCATOR_TYPES; index++) {
        if (m_pAllocatorList[index].m_pAllocator) {
            m_pAllocatorList[index].m_pAllocator->SetAllocDirection(eDirection);
        }
    }
    LeaveCriticalSection();
}

// 0x0012e238: ZSysMem::New (508 bytes)
char *ZSysMem::New(EAllocType eType, uint32 iSize) {
    EnterCriticalSection();
    char *pStart;
    char *pRealStart = 0;
    char *pRealEnd = 0;
    eType = m_pAllocatorList[eType].m_pAllocator ? eType : DEFAULT_MEM;
    for (uint32 i = 0; i != m_iNrDebugHandlers; i++) {
        m_pDebugHandlers[i]->OnNewSize(iSize);
    }
    pStart = m_pAllocatorList[eType].m_pAllocator->Alloc(iSize, pRealStart, pRealEnd);
    if (!pStart && m_pAllocatorList[eType].m_pAllocator->ReturnNullOnAllocFail()) {
        LeaveCriticalSection();
        return 0;
    }
    if (!pStart) {
#if !defined(OPENBLOOD_TARGET_PS2)
        ZAllocatorBase *pFailed = m_pAllocatorList[eType].m_pAllocator;
        printf("out of game memory: allocator %d, %u bytes requested, %u free, largest block %u\n", static_cast<int>(eType), iSize,
            pFailed->GetFreeTotal(), pFailed->GetLargestBlock());
        fflush(0);
        abort();
#endif
        ISysMem::Instance().GetAllocator(DEFAULT_MEM);
        uint32 iColor = 0xffff;
        for (;;) {
            *reinterpret_cast<volatile uint64 *>(GS_BGCOLOR_ADDRESS) = iColor;
            for (uint32 iWait = 0; iWait < 0x1000; iWait++) {
            }
            iColor = ((iColor + 0xff00) & 0xff00) | ((iColor + 1) & 0xff);
        }
    }
    for (uint32 i = m_iNrDebugHandlers; i != 0; i--) {
        m_pDebugHandlers[i - 1]->OnNewData(pStart, iSize);
    }
    for (uint32 i = m_iNrDebugHandlers; i != 0; i--) {
        m_pDebugHandlers[i - 1]->OnNewBlock(pStart, iSize, pRealStart, pRealEnd);
    }
    LeaveCriticalSection();
    return pStart;
}

// 0x0012e434: ZSysMem::Delete (268 bytes)
void ZSysMem::Delete(char *pFree) {
    if (!pFree) {
        return;
    }
    EnterCriticalSection();
    for (int index = 0; index < m_iNrDebugHandlers; index++) {
        m_pDebugHandlers[index]->OnDelete(pFree);
    }
    for (uint32 index = 0; index != m_iNrDebugHandlers; index++) {
        m_pDebugHandlers[index]->OnDeleteData(pFree);
    }
    for (int id = 0; id < END_OF_ALLOCATOR_TYPES; id++) {
        ZAllocatorBase *pAllocator = m_pAllocatorList[id].m_pAllocator;
        if (pAllocator) {
            if (pAllocator->Free(pFree)) {
                break;
            }
        }
    }
    LeaveCriticalSection();
}

// 0x0012e540: ZSysMem::Shrink (228 bytes)
void ZSysMem::Shrink(char *pData, uint32 iNewSize) {
    for (int index = 0; index < m_iNrDebugHandlers; index++) {
        m_pDebugHandlers[index]->OnShrink(pData, iNewSize);
    }
    if (m_pAllocatorList[DEFAULT_MEM].m_pAllocator->Shrink(pData, iNewSize)) {
        return;
    }
    for (int id = SLOW_MEM; id < END_OF_ALLOCATOR_TYPES; id++) {
        ZAllocatorBase *pAllocator = m_pAllocatorList[id].m_pAllocator;
        if (pAllocator) {
            if (pAllocator->Shrink(pData, iNewSize)) {
                break;
            }
        }
    }
}

// 0x0012e624: ZSysMem::Reset (164 bytes)
void ZSysMem::Reset() {
    EnterCriticalSection();
    for (int index = 0; index != END_OF_ALLOCATOR_TYPES; index++) {
        ZAllocatorBase *pAllocator = m_pAllocatorList[index].m_pAllocator;
        if (pAllocator) {
            pAllocator->Reset();
        }
    }
    for (uint32 index = 0; index != m_iNrDebugHandlers; index++) {
        m_pDebugHandlers[index]->OnReset();
    }
    LeaveCriticalSection();
}

// 0x0012e6c8: ZSysMem::AddDebugHandler (84 bytes)
void ZSysMem::AddDebugHandler(ZSysmemDebugHandler *pDebugHandler) {
    EnterCriticalSection();
    uint32 count = m_iNrDebugHandlers;
    if (count < 8) {
        m_pDebugHandlers[count] = pDebugHandler;
        m_iNrDebugHandlers = count + 1;
    }
    LeaveCriticalSection();
}

// 0x0012e71c: ZSysMem::RemoveDebugHandler (132 bytes)
void ZSysMem::RemoveDebugHandler(ZSysmemDebugHandler *pDebugHandler) {
    EnterCriticalSection();
    uint32 index;
    for (index = 0; index != m_iNrDebugHandlers; index++) {
        if (m_pDebugHandlers[index] == pDebugHandler) {
            break;
        }
    }
    if (index != m_iNrDebugHandlers) {
        m_pDebugHandlers[index] = m_pDebugHandlers[--m_iNrDebugHandlers];
    }
    LeaveCriticalSection();
}

// 0x0012e7a0: ZSysMem::SetFileLine (12 bytes)
void ZSysMem::SetFileLine(const char *file, int line) {
    m_File = file;
    m_Line = line;
}

// 0x0012e7ac: ZSysMem::GetFileLine (20 bytes)
void ZSysMem::GetFileLine(const char *&file, int &line) const {
    file = m_File;
    line = m_Line;
}

// 0x0043b0d4: ZComponentDescription<1u, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem>::Create (60 bytes)
ZComponentBase *ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem>::Create() {
    ZSysMem *pComponent = static_cast<ZSysMem *>(ZGlobalComponentAllocator::Alloc(sizeof(ZSysMem)));
    if (pComponent) {
        new (pComponent) ZSysMem;
    }
    return pComponent;
}

// 0x0043b110: ZComponentDescription<1u, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem>::Destroy (48 bytes)
void ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem>::Destroy(ZComponentBase *pComponent) {
    pComponent->~ZComponentBase();
    ZGlobalComponentAllocator::Free(pComponent);
}

// 0x0043b140: ZComponentDescription<1u, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem>::SetInstance (12 bytes)
void ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZSysMem>::SetInstance(ZComponentBase *pComponent) {
    ZComponentSingleton<ISysMem, ZGlobalComponentBase>::m_pInstance = static_cast<ISysMem *>(pComponent);
}
