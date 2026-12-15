#include "engine/system/poolallocreftab.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

// 0x001341cc: ZPoolAllocRefTab::ZPoolAllocRefTab (72 bytes)
ZPoolAllocRefTab::ZPoolAllocRefTab(ZPoolAllocator *pAllocator, int32 pPoolSize, int32 pUserData)
    : REFTAB(pPoolSize, pUserData) {
    m_pAllocator = pAllocator;
}

// 0x00134214: ZPoolAllocRefTab::ZPoolAllocRefTab (72 bytes)
ZPoolAllocRefTab::ZPoolAllocRefTab(ZPoolAllocator *pAllocator) : REFTAB(0x20, 0) {
    m_pAllocator = pAllocator;
}

// 0x0013425c: ZPoolAllocRefTab::NewBlock (92 bytes)
TabBlk *ZPoolAllocRefTab::NewBlock() {
#if defined(OPENBLOOD_TARGET_PS2)
    TabBlk *pBlock = static_cast<TabBlk *>(m_pAllocator->Alloc(BlkSize * sizeof(REF) + sizeof(TabBlk)));
    memset(pBlock, 0x22, BlkSize * sizeof(REF) + sizeof(TabBlk));
    return pBlock;
#else
    uint32 lSize = BlkSize * sizeof(REF) + sizeof(TabBlk);
    TabBlk *pBlock = static_cast<TabBlk *>(m_pAllocator->Alloc(lSize));
    if (!pBlock) {
        // The original has no room to fail: a null block is written through.
        // A full pool must not take the process down, so this one block comes
        // from the heap; DeleteBlock picks the matching release.
        static bool s_bWarned = false;
        if (!s_bWarned) {
            fprintf(stderr, "reftab: pool is full, a block comes from the heap\n");
            s_bWarned = true;
        }
        pBlock = static_cast<TabBlk *>(operator new(lSize));
    }
    memset(pBlock, 0x22, lSize);
    return pBlock;
#endif
}

// 0x001342b8: ZPoolAllocRefTab::DeleteBlock (24 bytes)
void ZPoolAllocRefTab::DeleteBlock(TabBlk *pTabBlk) {
#if defined(OPENBLOOD_TARGET_PS2)
    m_pAllocator->Free(pTabBlk);
#else
    if (m_pAllocator->Owns(pTabBlk)) {
        m_pAllocator->Free(pTabBlk);
    } else {
        operator delete(pTabBlk);
    }
#endif
}

// 0x001342d0: ZPoolAllocLinkSortRefTab::ZPoolAllocLinkSortRefTab (72 bytes)
ZPoolAllocLinkSortRefTab::ZPoolAllocLinkSortRefTab(ZPoolAllocator *pAllocator, int32 pPoolSize, int32 pUserData)
    : LINKSORTREFTAB(pPoolSize, pUserData) {
    m_pAllocator = pAllocator;
}

// 0x00134318: ZPoolAllocLinkSortRefTab::NewBlock (36 bytes)
TabBlk *ZPoolAllocLinkSortRefTab::NewBlock() {
#if defined(OPENBLOOD_TARGET_PS2)
    return static_cast<TabBlk *>(m_pAllocator->Alloc(BlkSize * sizeof(REF) + sizeof(TabBlk)));
#else
    uint32 lSize = BlkSize * sizeof(REF) + sizeof(TabBlk);
    TabBlk *pBlock = static_cast<TabBlk *>(m_pAllocator->Alloc(lSize));
    if (!pBlock) {
        static bool s_bWarned = false;
        if (!s_bWarned) {
            fprintf(stderr, "reftab: pool is full, a block comes from the heap\n");
            s_bWarned = true;
        }
        pBlock = static_cast<TabBlk *>(operator new(lSize));
    }
    return pBlock;
#endif
}

// 0x0013433c: ZPoolAllocLinkSortRefTab::DeleteBlock (24 bytes)
void ZPoolAllocLinkSortRefTab::DeleteBlock(TabBlk *pTabBlk) {
#if defined(OPENBLOOD_TARGET_PS2)
    m_pAllocator->Free(pTabBlk);
#else
    if (m_pAllocator->Owns(pTabBlk)) {
        m_pAllocator->Free(pTabBlk);
    } else {
        operator delete(pTabBlk);
    }
#endif
}

// 0x00134354: ZPoolAllocLinkSortRefTab::RemoveFreeStack (60 bytes)
OBM_FN void ZPoolAllocLinkSortRefTab::RemoveFreeStack() {
    FreeStack->Clear();
    m_pAllocator->Free(FreeStack);
}

// 0x00134390: ZPoolAllocLinkSortRefTab::CreateFreeStack (84 bytes)
OBM_FN void ZPoolAllocLinkSortRefTab::CreateFreeStack() {
#if defined(OPENBLOOD_TARGET_PS2)
    FreeStack = new (m_pAllocator->Alloc(sizeof(ZPoolAllocRefTab))) ZPoolAllocRefTab(m_pAllocator, 8, 0);
#else
    // The original skips the construction when the pool is full and leaves the
    // free stack null; LINKREFTAB then drops a removed entry instead of writing
    // through the null table (see RunDelRef and DelRefPtr).
    void *p = m_pAllocator->Alloc(sizeof(ZPoolAllocRefTab));
    FreeStack = p ? new (p) ZPoolAllocRefTab(m_pAllocator, 8, 0) : 0;
    if (!FreeStack) {
        static bool s_bWarned = false;
        if (!s_bWarned) {
            fprintf(stderr, "reftab: no room for a free stack, removed entries are dropped\n");
            s_bWarned = true;
        }
    }
#endif
}

// 0x0043b470: ZPoolAllocRefTab::~ZPoolAllocRefTab (36 bytes)
ZPoolAllocRefTab::~ZPoolAllocRefTab() {}

// 0x0043b494: ZPoolAllocRefTab::~ZPoolAllocRefTab (52 bytes)

// 0x0043b4c8: ZPoolAllocLinkSortRefTab::~ZPoolAllocLinkSortRefTab (36 bytes)
ZPoolAllocLinkSortRefTab::~ZPoolAllocLinkSortRefTab() {
#if !defined(OPENBLOOD_TARGET_PS2)
    // The free stack is allocated lazily from the same pool as the table. The
    // original leaks it and relies on the per-scene pool reset; a natively
    // longer scene that creates and destroys many items exhausts the pool, so
    // return it here.
    if (FreeStack) {
        FreeStack->Clear();
        m_pAllocator->Free(FreeStack);
        FreeStack = 0;
    }
#endif
}

// 0x0043b4ec: ZPoolAllocLinkSortRefTab::~ZPoolAllocLinkSortRefTab (52 bytes)
