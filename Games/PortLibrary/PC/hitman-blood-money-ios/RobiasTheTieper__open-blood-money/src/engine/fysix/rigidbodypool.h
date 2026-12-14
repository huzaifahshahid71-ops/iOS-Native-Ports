#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_RIGIDBODYPOOL_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_RIGIDBODYPOOL_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zarray.h"
#include "engine/zstdlib/zenginecomponents.h"
#include "engine/system/sysmem.h"

class ZBaseConRout;
class ZGEOM;
class ZGROUP;

typedef ZArray<ZGEOM *> Shards;

class ZRigidBodyPoolManager;

// A fixed slot table of rigid-body pools. The manager owns one pool per
// registered shatter source and hands them out by name.
class ZRigidBodyPool {
    friend class ZRigidBodyPoolManager;

public:
    ZRigidBodyPool();
    ~ZRigidBodyPool();
    bool Create(uint32 total);
    void CleanUp();
    uint32 GetCount() const { return m_lCount; }
    uint32 GetUnused() const { return m_lUnused; }
    bool Assign(ZGEOM *pShard);
    bool Assign(const ZGROUP *pShards, uint32 lAssigned, Shards *pAssigned,
        Shards *pLeftovers, bool bForced);

private:
    bool Remove(uint16 id);
    bool ForceRemoval(uint16 amount);

    uint16 m_id;               // 0x00
    ZBaseConRout **m_pPool;    // 0x04
    bool *m_pActive;           // 0x08
    uint32 m_lCount;           // 0x0c
    uint32 m_lUnused;          // 0x10
    uint32 m_lLast;            // 0x14
};

typedef char check_zrigidbodypool_size[(sizeof(void *) != 4 || (sizeof(ZRigidBodyPool) == 0x18)) ? 1 : -1];

class ZRigidBodyPoolManager
    : public ZComponentSingleton<ZRigidBodyPoolManager, ZRuntimeComponentBase> {
    friend class ZRigidBodyPool;

public:
    struct SRBPoolEntry {
        char sName[64];            // 0x00
        ZRigidBodyPool *kRBPool;   // 0x40

        SRBPoolEntry() : kRBPool(0) {}
        ~SRBPoolEntry() { delete kRBPool; }
    };

    ZRigidBodyPoolManager() : m_pEntries(0), m_lCount(0) {}
    ~ZRigidBodyPoolManager();

    ZRigidBodyPool *Add(const char *pPoolName);
    bool Remove(uint16 id);

private:
    ZRigidBodyPool *Find(const char *pPoolName) const;
    uint16 CreateID(uint16 poolID, uint16 bodyID) const;

    SRBPoolEntry *m_pEntries;  // 0x10
    uint32 m_lCount;           // 0x14

    static uint32 m_lMaxEntries;
};

typedef char check_srbpoolentry_size[(sizeof(void *) != 4 || (sizeof(ZRigidBodyPoolManager::SRBPoolEntry) == 0x44)) ? 1 : -1];
typedef char check_zrigidbodypoolmanager_size[(sizeof(void *) != 4 || (sizeof(ZRigidBodyPoolManager) == 0x18)) ? 1 : -1];

#endif
