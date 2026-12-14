#include "engine/zstdlib/save_memory_manager.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"

template <> ISaveMemoryManager *IDynamicSingleton<ISaveMemoryManager>::m_Instance = 0;

// 0x001272e0: ZSaveMemoryManager::ZSaveMemoryManager (96 bytes)
ZSaveMemoryManager::ZSaveMemoryManager() {
    ZRenderDrawBase *pDrawBase = g_pSysInterface->WindowFirst->GetDrawBase();
    pDrawBase->Flush();
}

// 0x00127340: ZSaveMemoryManager::~ZSaveMemoryManager (28 bytes)
ZSaveMemoryManager::~ZSaveMemoryManager() {}

namespace {
struct SSaveAllocationHeader {
    uint32 lReserved[3];
    int32 lAllocationSize;
};

typedef char SaveAllocationHeaderSize[(sizeof(SSaveAllocationHeader) == 0x10) ? 1 : -1];
}

// 0x0012735c: ZSaveMemoryManager::AllocMemory (100 bytes)
void *ZSaveMemoryManager::AllocMemory(int size) {
    ZRenderDrawBase *pDrawBase = g_pSysInterface->WindowFirst->GetDrawBase();
    int32 lAllocationSize = size + static_cast<int32>(sizeof(SSaveAllocationHeader));
    SSaveAllocationHeader *pHeader = static_cast<SSaveAllocationHeader *>(pDrawBase->Alloc(lAllocationSize, "engine/zstdlib/save_memory_manager.cpp", 22));
    pHeader->lAllocationSize = lAllocationSize;
    return pHeader + 1;
}

// 0x001273c0: ZSaveMemoryManager::FreeMemory (80 bytes)
void ZSaveMemoryManager::FreeMemory(void *pMemory) {
    ZRenderDrawBase *pDrawBase = g_pSysInterface->WindowFirst->GetDrawBase();
    SSaveAllocationHeader *pPayload = static_cast<SSaveAllocationHeader *>(pMemory);
    pDrawBase->Free(pPayload - 1, pPayload[-1].lAllocationSize);
}

