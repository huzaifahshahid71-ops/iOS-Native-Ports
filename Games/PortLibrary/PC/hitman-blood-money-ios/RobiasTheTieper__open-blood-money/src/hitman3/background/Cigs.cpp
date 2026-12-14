#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/Cigs.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "engine/system/debugbreak.h"
#include "hitman3/characters/hm3items.h"

TypeID ZCigs::m_Id = 0;
TypeID ZCigs::m_Mask = 0;
ZFactoryProducer<ZCigs> ZCigs_Producer(0x100456,
    ZGEOMCLASSINFO("ZCigs", sizeof(ZCigs), 0, 0x100456, 0, "ZAllocMany",
        ZGeomValidator<ZCigs>::SetTypeIDAndMask, &ZCigs::m_Id, &ZCigs::m_Mask));
ZGEOMCLASSINFO &ZCigs::m_OldClassInfo = ZCigs_Producer.m_Data;

// 0x00302f7c: ZCigs::ZCigs (48 bytes)
ZCigs::ZCigs(const char *Name, ZBaseGeom *pBaseGeom) : ZAllocMany(Name, pBaseGeom) {}

// 0x00302fac: ZCigs::GetCig (284 bytes)
REF ZCigs::GetCig(REF &rSmoke) {
    if (GetNumFree() > 0) {
        ZAllocMany *pNew = AllocOne(g_pEngineData->m_pRoot, false);
        if (!pNew)
            return 0;
        pNew->MakeActiveRecursive();
        REF rCig = 0;
        for (ZBaseGeom *pG = pNew->m_pGroupFirst; pG; pG = pG->Next()) {
            if (IsGeomType<ZParticleEmitter>(pG->m_pExtraGeom))
                rSmoke = pG->m_pExtraGeom->GetRef();
            else if (IsGeomType<ZHM3Item>(pG->m_pExtraGeom))
                rCig = pG->m_pExtraGeom->GetRef();
            else
                ZDebugBreak();
        }
        return rCig;
    }
    return 0;
}

// 0x003030c8: ZCigs::FreeCig (168 bytes)
void ZCigs::FreeCig(REF r) {
    for (int i = 0; i < m_iNumObjects; i++) {
        if (m_pFreeObjects[i]->m_pGroupFirst->m_pExtraGeom->GetRef() == r) {
            m_pFreeObjects[i]->Free(true);
            return;
        }
    }
}

// 0x00303170: __static_initialization_and_destruction_0 (340 bytes)

// 0x003032c4: global constructors keyed to ZCigs::m_Id (28 bytes)

// 0x003032e0: global destructors keyed to ZCigs::m_Id (28 bytes)

// 0x00460b04: ZCigs::~ZCigs (36 bytes)
ZCigs::~ZCigs() {}

// 0x00460b28: ZCigs::~ZCigs (52 bytes)

// 0x00460b5c: ZCigs::GetProperties (12 bytes)
const ZPropertyInfo &ZCigs::GetProperties() const {
    return Info;
}

// 0x00460b68: ZCigs::GetObjectId (12 bytes)
TypeID ZCigs::GetObjectId() const {
    return m_Id;
}

// 0x00460b74: ZCigs::GetObjectIdAndMask (28 bytes)
void ZCigs::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00460b90: ZCigs::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCigs::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00460b9c: ZGeomValidator<ZCigs>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZCigs>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00460bb0: ZFactoryProducer<ZCigs>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZCigs>::Create(ZGEOMCLASSINFO &);

// 0x00460bf8: znew_placement<ZCigs, char const*, ZBaseGeom*> (48 bytes)
template ZCigs *znew_placement<ZCigs, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

