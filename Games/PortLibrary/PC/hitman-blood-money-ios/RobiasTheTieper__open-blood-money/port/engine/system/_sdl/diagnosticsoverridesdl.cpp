// The port's memory diagnostics, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md):
// - live game items, item state references and free stacks, for the periodic
//   debug-stats line (engine/debug/_sdl/debugstats.cpp), so a leak shows;
// - OPENBLOOD_POOL_STATS: every pool's use at scene unload and every ten seconds,
//   and a line when a pool runs out.
#include "engine/geomsextend/zitem.h"
#include "engine/system/poolallocator.h"
#include "engine/system/poolallocreftab.h"
#include "engine/system/sysinterface.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"
#include "engine/system/_sdl/portoverride.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>

int g_DebugLiveItems = 0;
int g_DebugItemStateRefs = 0;
int g_DebugLiveFreeStacks = 0;

// --- Items ---

// As in zitem.cpp: the item pool can fill up when a save state brings many
// runtime items back; the member is then left null, as the original does.
template <class T>
static T *NewItemStateTable()
{
    void *p = ZItem::s_ItemMemoryAllocator.Alloc(sizeof(T));
    if (!p) {
        static bool s_bWarned = false;
        if (!s_bWarned) {
            SDL_Log("item pool: no room for state tables, this item has none");
            s_bWarned = true;
        }
        return 0;
    }
    return new (p) T(&ZItem::s_ItemMemoryAllocator, 8, 0);
}

// Port copy of 0x001adb48: ZItem::ZItem (432 bytes) (src/engine/geomsextend/zitem.cpp)
ZItem::ZItem(const char *pName, ZBaseGeom *pBaseGeom)
    : ZGROUP(pName, pBaseGeom)
{
    m_NewItem = true;
    m_iVisionID = 0xff;
    m_lCurrentState = IS_NORMAL;
    m_rItemOwner = 0;
    m_rItemTemplate = 0;
    m_rMain = 0;
    m_pDeactivateStates = NewItemStateTable<ZPoolAllocLinkSortRefTab>();
    m_pActivateStates = NewItemStateTable<ZPoolAllocLinkSortRefTab>();
    m_pStateRemove = NewItemStateTable<ZPoolAllocRefTab>();
    m_pStateReuse = NewItemStateTable<ZPoolAllocRefTab>();
    m_msgSetItemState = g_pEngineData->RegisterZMsg("MSG_ITEMSETSTATE", 0, 0, 0);
    m_msgGetAvailableStates = g_pEngineData->RegisterZMsg("MSG_GETAVAILABLESTATES", 0, 0, 0);
    m_msgSetItem = g_pEngineData->RegisterZMsg("MSG_SetItem", 0, 0, 0);
    g_pGameData->AddItemOnGround(this);
    // Port: counted.
    g_DebugLiveItems++;
}

// ZItem::~ZItem is ZItem's key function (portoverride.h): its complete-object and
// base-object variants, which run the base class's destructor at the end.
struct PortItem : ZItem {
    PortItem *PortDestruct() OBM_SYMBOL(_ZN5ZItemD2Ev);
    PortItem *PortDestructComplete() OBM_SYMBOL(_ZN5ZItemD1Ev);
};

PortItem *PortItem::PortDestructComplete()
{
    return PortDestruct();
}

// Port copy of 0x001adea8: ZItem::~ZItem (308 bytes) (src/engine/geomsextend/zitem.cpp)
PortItem *PortItem::PortDestruct()
{
    // Port: counted.
    g_DebugLiveItems--;
    if (g_pGameData)
        g_pGameData->RemoveItemOnGround(this);
    if (m_pStateRemove) {
        RefRun RRun;
        m_pStateRemove->RunInitNxtRef(&RRun);
        REF *pRef = m_pStateRemove->RunNxtRefPtr(&RRun);
        while (pRef) {
            ZGEOM *pZGeom = ZGEOM::RefToPtr(*pRef);
            if (pZGeom)
                pZGeom->Delete();
            pRef = m_pStateRemove->RunNxtRefPtr(&RRun);
        }
    }
    // Port: a table the constructor could not allocate (NewItemStateTable) is
    // null; the game's text calls Clear through it.
    if (m_pStateReuse)
        m_pStateReuse->Clear();
    s_ItemMemoryAllocator.Free(m_pStateReuse);
    if (m_pStateRemove)
        m_pStateRemove->Clear();
    s_ItemMemoryAllocator.Free(m_pStateRemove);
    if (m_pActivateStates)
        m_pActivateStates->Clear();
    s_ItemMemoryAllocator.Free(m_pActivateStates);
    if (m_pDeactivateStates)
        m_pDeactivateStates->Clear();
    s_ItemMemoryAllocator.Free(m_pDeactivateStates);
    // Port: what the compiler adds to a destructor, the base class's destructor.
    this->ZGROUP::~ZGROUP();
    return this;
}

// Port copy of 0x001adb20: ZItem::NukeIt (40 bytes) (src/engine/geomsextend/zitem.cpp)
void ZItem::NukeIt()
{
    s_ItemMemoryAllocator.Reset(0, 0, false);
    // Port: the pool reset drops every item without running a destructor, so the
    // counters go with it; otherwise the debug stats keep adding every scene's items.
    g_DebugLiveItems = 0;
    g_DebugItemStateRefs = 0;
}

// Port copy of 0x001ae374: ZItem::PostLoad (464 bytes) (src/engine/geomsextend/zitem.cpp)
bool ZItem::PostLoad(ISerializerStream &stream)
{
    if (!stream.IsSavedGame()) {
        return true;
    }
    m_NewItem = false;
    int32 count;
    stream.Exchange("m_pStateRemoveCount", count);
    for (int32 i = 0; i < count; i++) {
        REF r;
        stream.Exchange("ref", r);
        // Port: tested like the other three tables.
        if (m_pStateRemove)
            m_pStateRemove->Add(r);
    }
    stream.Exchange("m_pStateReuseCount", count);
    for (int32 i = 0; i < count; i++) {
        REF r;
        stream.Exchange("ref", r);
        if (m_pStateReuse) {
            m_pStateReuse->Add(r);
        }
    }
    stream.Exchange("m_pDeactivateStatesCount", count);
    for (int32 i = 0; i < count; i++) {
        REF r;
        stream.Exchange("ref", r);
        if (m_pDeactivateStates) {
            m_pDeactivateStates->Add(r);
        }
    }
    stream.Exchange("m_pActivateStatesCount", count);
    for (int32 i = 0; i < count; i++) {
        REF r;
        stream.Exchange("ref", r);
        if (m_pActivateStates) {
            m_pActivateStates->Add(r);
        }
    }
    // Port: the references the four state tables hold after a save state.
    if (m_pStateRemove)
        g_DebugItemStateRefs += m_pStateRemove->Count();
    if (m_pStateReuse)
        g_DebugItemStateRefs += m_pStateReuse->Count();
    if (m_pDeactivateStates)
        g_DebugItemStateRefs += m_pDeactivateStates->Count();
    if (m_pActivateStates)
        g_DebugItemStateRefs += m_pActivateStates->Count();
    return true;
}

// --- Free stacks of the pool-allocated reference tables ---

// Port copy of 0x00134390: ZPoolAllocLinkSortRefTab::CreateFreeStack (84 bytes) (src/engine/system/poolallocreftab.cpp)
void ZPoolAllocLinkSortRefTab::CreateFreeStack()
{
    // The original skips the construction when the pool is full and leaves the
    // free stack null; LINKREFTAB then drops a removed entry instead of writing
    // through the null table (see RunDelRef and DelRefPtr).
    void *p = m_pAllocator->Alloc(sizeof(ZPoolAllocRefTab));
    FreeStack = p ? new (p) ZPoolAllocRefTab(m_pAllocator, 8, 0) : 0;
    if (!FreeStack) {
        static bool s_bWarned = false;
        if (!s_bWarned) {
            SDL_Log("reftab: no room for a free stack, removed entries are dropped");
            s_bWarned = true;
        }
    }
    // Port: counted.
    if (FreeStack)
        g_DebugLiveFreeStacks++;
}

// Port copy of 0x00134354: ZPoolAllocLinkSortRefTab::RemoveFreeStack (60 bytes) (src/engine/system/poolallocreftab.cpp)
void ZPoolAllocLinkSortRefTab::RemoveFreeStack()
{
    // Port: counted.
    g_DebugLiveFreeStacks--;
    FreeStack->Clear();
    m_pAllocator->Free(FreeStack);
}

// --- Pool statistics (OPENBLOOD_POOL_STATS) ---

// Port copy of 0x00134454: ZPoolAllocator::CheckAllPools (104 bytes) (src/engine/system/poolallocator.cpp)
void ZPoolAllocator::CheckAllPools()
{
    // Port: a timeline about every ten seconds (this runs every frame), so a long
    // run shows whether a pool keeps growing instead of settling.
    static uint32 s_lStatsFrame = 0;
    if (getenv("OPENBLOOD_POOL_STATS") && ++s_lStatsFrame % 300 == 0) {
        SDL_Log("pool stats at frame %u:", s_lStatsFrame);
        for (int i = 0; i < s_iNumPoolAllocators; i++) {
            if (s_PoolAllocators[i])
                s_PoolAllocators[i]->ReportHighWaterMark();
        }
    }
    for (int i = 0; i < s_iNumPoolAllocators; i++) {
        if (s_PoolAllocators[i]) {
            s_PoolAllocators[i]->CheckPool();
        }
    }
}

// The native port keeps the pools at their PS2 sizes and its records are wider,
// so a pool that only just fits on the console can run out: every pool's peak
// use at each scene unload.
void ZPoolAllocator::ReportHighWaterMarks()
{
    if ((g_pSysInterface && g_pSysInterface->GetOption("PrintHighWaterMarks", 0)) || getenv("OPENBLOOD_POOL_STATS")) {
        for (int i = 0; i < s_iNumPoolAllocators; i++) {
            if (s_PoolAllocators[i])
                s_PoolAllocators[i]->ReportHighWaterMark();
        }
    }
}

// The game's is empty.
void ZPoolAllocator::ReportHighWaterMark()
{
    if (!getenv("OPENBLOOD_POOL_STATS"))
        return;
    SDL_Log("pool %-48s %7u of %7u bytes (%3u%%), %u peak", m_pName ? m_pName : "?", m_iAllocated,
        m_iSize, m_iSize ? static_cast<unsigned>(m_iAllocated * 100 / m_iSize) : 0u, m_iHighWaterMark);
}

// Port copy of 0x00134624: ZPoolAllocator::Alloc (144 bytes) (src/engine/system/poolallocator.cpp)
void *ZPoolAllocator::Alloc(uint32 size)
{
    size = (size + 7) & ~7;
    uint32 totalSize = size + sizeof(ZAllocHeader);
    ZBlockHeader *pBlockHeader = FindBestBlock(totalSize);
    if (!pBlockHeader) {
        // Port: a pool that runs out says so.
        SDL_Log("pool allocation failed: %s, %u bytes of %u allocated (high %u), requested %u",
            m_pName ? m_pName : "?", m_iAllocated, m_iSize, m_iHighWaterMark, size);
        return 0;
    }
    m_iAllocated += totalSize;
    if (m_iHighWaterMark < m_iAllocated) {
        m_iHighWaterMark = m_iAllocated;
    }
    ZAllocHeader *pHeader = reinterpret_cast<ZAllocHeader *>(pBlockHeader->pointer);
    pHeader->size = size;
    void *pData = pHeader + 1;
    ShrinkBlock(pBlockHeader, totalSize);
    return pData;
}
