#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_SAVE_MEMORY_MANAGER_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_SAVE_MEMORY_MANAGER_H

#include "common/basic/dynamic_singleton.h"

class ISaveMemoryManager : public IDynamicSingleton<ISaveMemoryManager> {
public:
    ~ISaveMemoryManager() {}
    static void *Alloc(int size) { return Instance().AllocMemory(size); }
    static void Free(void *address) { Instance().FreeMemory(address); }

private:
    virtual void *AllocMemory(int size) = 0;
    virtual void FreeMemory(void *address) = 0;
};

class ZSaveMemoryManager : public ISaveMemoryManager {
public:
    ZSaveMemoryManager();
    ~ZSaveMemoryManager();
    virtual void *AllocMemory(int size);
    virtual void FreeMemory(void *_address);
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char ISaveMemoryManager_size_check[sizeof(ISaveMemoryManager) == 8 ? 1 : -1];
typedef char ZSaveMemoryManager_size_check[sizeof(ZSaveMemoryManager) == 8 ? 1 : -1];
#endif

#endif
