#include "engine/zstdlib/zarray.h"
#include "engine/fysix/rigidbodypool.h"
#include "engine/fysix/rigidbody.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zmath.h"
#include "common/basic/zcomponentproducer.h"
#include "engine/zstdlib/zenginecomponents.h"
#include "openblood/crt.h"

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) { return pMemory; }
#endif

template <> template <>
struct ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager> {
    static ZComponentBase *Create();
    static void Destroy(ZComponentBase *pComponent);
    static void SetInstance(ZComponentBase *pComponent);
};

#if !defined(OPENBLOOD_HOST_TEST)
uint32 ZRigidBodyPoolManager::m_lMaxEntries = 3;
struct ZRigidBodyPoolManagerProducer_t : ZComponentProducerData {
    ZRigidBodyPoolManagerProducer_t(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager>::Create,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager>::Destroy,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager>::SetInstance,
              parameters) {
        if (GetType() == DEPENDENT) {
            AddDependency(ZRuntimeComponentBase::ComponentId());
        }
    }
};
ZRigidBodyPoolManagerProducer_t ZRigidBodyPoolManagerProducer("ZRigidBodyPoolManager", 0, "");
template <>
ZRigidBodyPoolManager *ZComponentSingleton<ZRigidBodyPoolManager, ZRuntimeComponentBase>::m_pInstance = 0;
#endif

// 0x0024d494: ZRigidBodyPoolManager::Add (252 bytes)
ZRigidBodyPool *ZRigidBodyPoolManager::Add(const char *pPoolName) {
    if (m_pEntries) {
        ZRigidBodyPool *res = Find(pPoolName);
        if (res)
            return res;
    } else {
        m_pEntries = new SRBPoolEntry[m_lMaxEntries];
    }

    strcpy(m_pEntries[m_lCount].sName, pPoolName);
    ZRigidBodyPool *pPool = m_pEntries[m_lCount].kRBPool = new ZRigidBodyPool;
    pPool->m_id = m_lCount++;
    return pPool;
}

// 0x0024d590: ZRigidBodyPoolManager::Find (148 bytes)
ZRigidBodyPool *ZRigidBodyPoolManager::Find(const char *pPoolName) const {
    for (uint32 n = 0; n < m_lCount; n++) {
        if (!m_pEntries[n].kRBPool)
            break;
        if (strcmp(m_pEntries[n].sName, pPoolName) == 0)
            return m_pEntries[n].kRBPool;
    }
    return 0;
}

// 0x0024d624: ZRigidBodyPoolManager::Remove (76 bytes)
bool ZRigidBodyPoolManager::Remove(uint16 id) {
    const uint16 pool = id >> 12;
    bool removed = false;
    if (pool < m_lCount)
        removed = m_pEntries[pool].kRBPool->Remove(id & 0xfff);
    return removed;
}

// 0x0024d670: ZRigidBodyPoolManager::CreateID (28 bytes)
uint16 ZRigidBodyPoolManager::CreateID(uint16 poolID, uint16 bodyID) const {
    const uint16 id = static_cast<uint16>((poolID << 12) | bodyID);
    return id;
}

// 0x0024d68c: ZRigidBodyPool::ZRigidBodyPool (32 bytes)
ZRigidBodyPool::ZRigidBodyPool() {
    m_id = 0xffff;
    m_pPool = 0;
    m_pActive = 0;
    m_lCount = 0;
    m_lUnused = 0;
    m_lLast = 0;
}

// 0x0024d6ac: ZRigidBodyPool::~ZRigidBodyPool (20 bytes)
ZRigidBodyPool::~ZRigidBodyPool() {
    CleanUp();
}

// 0x0024d6c0: ZRigidBodyPool::Create (152 bytes)
bool ZRigidBodyPool::Create(uint32 total) {
    if (m_lCount != 0)
        return false;
    m_lUnused = total;
    m_lCount = total;
    m_lLast = 0;
    m_pPool = total ? new ZBaseConRout *[total] : 0;
    m_pActive = total ? new bool[total] : 0;
    for (uint32 i = 0; i < total; i++) {
        m_pPool[i] = 0;
        m_pActive[i] = false;
    }
    return true;
}

// 0x0024d758: ZRigidBodyPool::CleanUp (92 bytes)
void ZRigidBodyPool::CleanUp() {
    delete[] m_pPool;
    delete[] m_pActive;
    m_pPool = 0;
    m_pActive = 0;
    m_lCount = 0;
    m_lUnused = 0;
    m_lLast = 0;
}

// 0x0024d7b4: ZRigidBodyPool::Assign (200 bytes)
bool ZRigidBodyPool::Assign(ZGEOM *pShard) {
    if (m_lUnused == 0)
        return false;
    while (m_pActive[m_lLast]) {
        m_lLast++;
        if (m_lLast == m_lCount)
            m_lLast = 0;
    }
    m_pActive[m_lLast] = true;
    m_lUnused--;
    CRigidBody *pRout = static_cast<CRigidBody *>(pShard->AddEvent("ZGEOM_QRigidBody"));
    m_pPool[m_lLast] = pRout;
    pRout->m_id = ZRigidBodyPoolManager::Instance().CreateID(m_id, m_lLast);
    return true;
}

// 0x0024d87c: ZRigidBodyPool::Assign (1168 bytes)
bool ZRigidBodyPool::Assign(const ZGROUP *pShards, uint32 lAssigned, Shards *pAssigned,
    Shards *pLeftovers, bool bForced) {
    if (m_lUnused < lAssigned) {
        if (!bForced)
            return false;
        if (!ForceRemoval(lAssigned - m_lUnused))
            return false;
    }

    Shards temp;
    for (ZBaseGeom *pBaseGeom = pShards->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (!pGeom->FindEvent(CRigidBody::NAME) && !pGeom->FindEvent("ZGEOM_QRigidBody"))
            temp.Add(pGeom);
    }

    if (lAssigned >= temp.Count()) {
        for (uint32 n = 0; n < temp.Count(); n++) {
            ZGEOM *geom = temp.Get(n);
            Assign(geom);
            if (pAssigned)
                pAssigned->Add(geom);
        }
    } else {
        while (lAssigned) {
            uint32 index = RandomRange(0, temp.Count() - 1);
            ZGEOM *geom = temp.Get(index);
            Assign(geom);
            if (pAssigned)
                pAssigned->Add(geom);
            temp.RemoveByIdx(index);
            lAssigned--;
        }
        if (pLeftovers) {
            for (uint32 n = 0; n < temp.Count(); n++) {
                ZGEOM *pGeom = temp.Get(n);
                pLeftovers->Add(pGeom);
            }
        }
    }
    return true;
}

// 0x0024dd0c: ZRigidBodyPool::Remove (80 bytes)
bool ZRigidBodyPool::Remove(uint16 id) {
    if (id >= m_lCount)
        return false;
    if (!m_pActive[id])
        return true;
    m_lUnused++;
    m_pActive[id] = false;
    m_pPool[id] = 0;
    return true;
}

// 0x0024dd5c: ZRigidBodyPool::ForceRemoval (212 bytes)
bool ZRigidBodyPool::ForceRemoval(uint16 amount) {
    if (m_lCount - m_lUnused < amount)
        return false;
    uint32 idx = m_lLast;
    while (amount) {
        if (m_pActive[idx]) {
            ZBaseConRout *pRout = m_pPool[idx];
            static_cast<CRigidBody *>(pRout)->Disable();
            pRout->m_pBaseGeom->MakeInactive();
            pRout->Delete();
            Remove(idx);
            amount--;
        }
        idx++;
        if (idx == m_lCount)
            idx = 0;
    }
    return true;
}

// 0x0024de30: __static_initialization_and_destruction_0 (196 bytes)

// 0x0024def4: global constructors keyed to ZRigidBodyPoolManager::m_lMaxEntries (28 bytes)

// 0x0024df10: global destructors keyed to ZRigidBodyPoolManager::m_lMaxEntries (28 bytes)

// 0x0045184c: ZArray<ZGEOM*>::~ZArray (60 bytes)
template ZArray<ZGEOM *>::~ZArray();

// 0x00451888: ZArray<ZGEOM*>::~ZArray (56 bytes)

// 0x004518c0: ZBlockArrayBase2<ZGEOM*>::~ZBlockArrayBase2 (56 bytes)
template ZBlockArrayBase2<ZGEOM *>::~ZBlockArrayBase2();

// 0x004518f8: ZBlockArrayBase2<ZGEOM*>::~ZBlockArrayBase2 (60 bytes)

// 0x00451934: ZBlockArrayBase2<ZGEOM*>::Construct (8 bytes)
template void ZBlockArrayBase2<ZGEOM *>::Construct(void *) const;

// 0x0045193c: ZBlockArrayBase2<ZGEOM*>::Destruct (8 bytes)
template void ZBlockArrayBase2<ZGEOM *>::Destruct(void *) const;

// 0x00451944: ZBlockArrayBase2<ZGEOM*>::Copy (24 bytes)
template void ZBlockArrayBase2<ZGEOM *>::Copy(void *, const void *) const;

// 0x0045195c: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager>::Create (88 bytes)
ZComponentBase *ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager>::Create() {
    ZRigidBodyPoolManager *pManager =
        static_cast<ZRigidBodyPoolManager *>(
            ZComponentDefaultAllocator::Alloc(sizeof(ZRigidBodyPoolManager)));
    if (pManager) {
        new (pManager) ZRigidBodyPoolManager;
    }
    return pManager;
}

// 0x004519b4: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager>::Destroy (48 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager>::Destroy(ZComponentBase *p) {
    p->~ZComponentBase();
    ZComponentDefaultAllocator::Free(p);
}

// 0x004519e4: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager>::SetInstance (12 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZRigidBodyPoolManager>::SetInstance(ZComponentBase *p) {
    ZComponentSingleton<ZRigidBodyPoolManager, ZRuntimeComponentBase>::m_pInstance =
        static_cast<ZRigidBodyPoolManager *>(p);
}

// 0x004519f0: ZRigidBodyPoolManager::~ZRigidBodyPoolManager (168 bytes)
ZRigidBodyPoolManager::~ZRigidBodyPoolManager() {
    delete[] m_pEntries;
}

// 0x00451a98: ZRigidBodyPoolManager::~ZRigidBodyPoolManager (172 bytes)
// The deleting destructor is generated from the ~ZRigidBodyPoolManager above.

