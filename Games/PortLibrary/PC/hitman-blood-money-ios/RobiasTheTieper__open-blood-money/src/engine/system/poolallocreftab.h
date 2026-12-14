#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_POOLALLOCREFTAB_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_POOLALLOCREFTAB_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/reftab.h"
#include "engine/system/poolallocator.h"

// Reference tables whose blocks come from a ZPoolAllocator. Freshly allocated
// blocks of the plain table are filled with 0x22.
class ZPoolAllocRefTab : public REFTAB {
public:
    ZPoolAllocRefTab(ZPoolAllocator *pAllocator);
    ZPoolAllocRefTab(ZPoolAllocator *pAllocator, int32 pPoolSize, int32 pUserData);
    virtual ~ZPoolAllocRefTab();

protected:
    virtual void DeleteBlock(TabBlk *pTabBlk);
    virtual TabBlk *NewBlock();
    ZPoolAllocator *m_pAllocator;  // 0x1c
};

class ZPoolAllocLinkSortRefTab : public LINKSORTREFTAB {
public:
    ZPoolAllocLinkSortRefTab(ZPoolAllocator *pAllocator, int32 pPoolSize, int32 pUserData);
    virtual ~ZPoolAllocLinkSortRefTab();

protected:
    virtual void DeleteBlock(TabBlk *pTabBlk);
    virtual TabBlk *NewBlock();
    virtual void RemoveFreeStack();
    virtual void CreateFreeStack();
    ZPoolAllocator *m_pAllocator;  // 0x2c
};

typedef char check_zpoolallocreftab_size[(sizeof(void *) != 4 || (sizeof(ZPoolAllocRefTab) == 0x20)) ? 1 : -1];
typedef char check_zpoolalloclinksortreftab_size[(sizeof(void *) != 4 || (sizeof(ZPoolAllocLinkSortRefTab) == 0x30)) ? 1 : -1];

#endif
