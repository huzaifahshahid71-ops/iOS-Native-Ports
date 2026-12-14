#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSMEM_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSMEM_H

#include "openblood/engine_types.h"
#include "common/basic/zcomponent.h"
#include "common/basic/zcomponentproducer.h"

class ZAllocatorBase;

enum EAllocType {
    RENDERCPU_MEM = 0,
    RENDERPRIMACCESS_MEM = 1,
    DEFAULT_MEM = 2,
    SLOW_MEM = 3,
    FAST_MEM = 4,
    STATIC_MEM = 5,
    END_OF_ALLOCATOR_TYPES = 6
};

struct SAllocatorInfo {
    ZAllocatorBase *m_pAllocator;
};

// Partial component hierarchy recovered from the ZSysMem vtable and its
// constructor and destructor. The generic base classes live in
// engine/zstdlib/zenginecomponents.h, which now models their virtual
// interfaces.
#include "engine/zstdlib/zenginecomponents.h"

// Memory-operation observer registered through ZSysMem::AddDebugHandler. The
// retail build instantiates no handler, so the class survives only as this
// forward reference plus the seven calls ZSysMem makes on it; the debug record
// holds no member or method list, so the hook names are descriptive.
class ZSysmemDebugHandler : public ZGlobalComponentBase {
public:
    virtual void OnNewSize(uint32 &iSize) = 0;
    virtual void OnNewData(char *&pData, uint32 &iSize) = 0;
    virtual void OnDeleteData(char *&pFree) = 0;
    virtual void OnNewBlock(char *pData, uint32 iSize, char *pRealStart, char *pRealEnd) = 0;
    virtual void OnDelete(char *pFree) = 0;
    virtual void OnShrink(char *&pData, uint32 &iNewSize) = 0;
    virtual void OnReset() = 0;
};

class ISysMem : public ZComponentSingleton<ISysMem, ZGlobalComponentBase> {
public:
    enum AllocDirection {
        AD_FORWARD = 0,
        AD_BACKWARD = 1
    };

    virtual void CreateAllocators() = 0;
    virtual void DestroyAllocators() = 0;
    virtual void Reset() = 0;
    virtual void SetAllocator(EAllocType eType, ZAllocatorBase *pAllocator) = 0;
    virtual ZAllocatorBase *GetAllocator(EAllocType eType) = 0;
    virtual void SetAllocDirection(AllocDirection direction) = 0;
    virtual void AddDebugHandler(ZSysmemDebugHandler *pDebugHandler) = 0;
    virtual void RemoveDebugHandler(ZSysmemDebugHandler *pDebugHandler) = 0;
    virtual void SetFileLine(const char *file, int line) = 0;
    virtual void GetFileLine(const char *&file, int &line) const = 0;
};

class ZSysMem : public ISysMem {
public:
    ZSysMem();
    virtual ~ZSysMem();
    virtual void CreateAllocators();
    virtual void DestroyAllocators();
    virtual void Reset();
    virtual void SetAllocator(EAllocType eType, ZAllocatorBase *pAllocator);
    virtual ZAllocatorBase *GetAllocator(EAllocType eType);
    virtual void SetAllocDirection(ISysMem::AllocDirection eDirection);
    virtual void AddDebugHandler(ZSysmemDebugHandler *pDebugHandler);
    virtual void RemoveDebugHandler(ZSysmemDebugHandler *pDebugHandler);
    virtual void SetFileLine(const char *file, int line);
    virtual void GetFileLine(const char *&file, int &line) const;
    char *New(EAllocType eType, uint32 iSize);
    void Delete(char *pFree);
    void Shrink(char *pData, uint32 iNewSize);

private:
    void InitializeCriticalSection();
    void EnterCriticalSection();
    void LeaveCriticalSection();

    SAllocatorInfo m_pAllocatorList[6]; // 0x10
    ZSysmemDebugHandler *m_pDebugHandlers[8]; // 0x28
    uint32 m_iNrDebugHandlers; // 0x48
    const char *m_File; // 0x4c
    int m_Line; // 0x50
};

typedef char check_zsysmem_size[(sizeof(void *) != 4 || (sizeof(ZSysMem) == 0x54)) ? 1 : -1];

#endif
