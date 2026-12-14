#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/waterbox.h"
#include "common/basic/zcomponentproducer.h"
#include "engine/zstdlib/zenginecomponents.h"

class ZWaterBoxManager;

#if !defined(OPENBLOOD_HOST_TEST)
TypeID ZWaterBox::m_Id = 0;
template <> ZWaterBoxManager *ZComponentSingleton<ZWaterBoxManager, ZRuntimeComponentBase>::m_pInstance = 0;
TypeID ZWaterBox::m_Mask = 0;
ZFactoryProducer<ZWaterBox> ZWaterBox_Producer(0x2000d2,
    ZGEOMCLASSINFO("ZWaterBox", sizeof(ZWaterBox), 0, 0x2000d2, 0, "ZBoxPrimitive",
        ZGeomValidator<ZWaterBox>::SetTypeIDAndMask, &ZWaterBox::m_Id, &ZWaterBox::m_Mask));
ZGEOMCLASSINFO &ZWaterBox::m_OldClassInfo = ZWaterBox_Producer.m_Data;
ZMessageResolver ZWaterBox::m_msgSetCurrent("SetCurrent");
ZMessageResolver ZWaterBox::m_msgRemoveGeom("RemoveGeom");
ZMessageResolver ZWaterBox::m_msgWaterBoxEnter("WaterBoxEnter");
ZMessageResolver ZWaterBox::m_msgWaterBoxLeave("WaterBoxLeave");
template <> template <> ZComponentBase *ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZWaterBoxManager>::Create() {
    ZWaterBoxManager *pManager =
        static_cast<ZWaterBoxManager *>(ZComponentDefaultAllocator::Alloc(sizeof(ZWaterBoxManager)));
    if (pManager)
        new (pManager) ZWaterBoxManager;
    return pManager;
}

template <> template <> void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZWaterBoxManager>::Destroy(ZComponentBase *pComponent) {
    pComponent->~ZComponentBase();
    ZComponentDefaultAllocator::Free(pComponent);
}

template <> template <> void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZWaterBoxManager>::SetInstance(ZComponentBase *pComponent) {
    ZComponentSingleton<ZWaterBoxManager, ZRuntimeComponentBase>::m_pInstance =
        static_cast<ZWaterBoxManager *>(pComponent);
}

struct ZWaterBoxManagerProducer_t : ZComponentProducerData {
    ZWaterBoxManagerProducer_t(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZWaterBoxManager>::Create,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZWaterBoxManager>::Destroy,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZWaterBoxManager>::SetInstance,
              parameters) {
        if (GetType() == DEPENDENT) {
            AddDependency(ZRuntimeComponentBase::ComponentId());
        }
    }
};
ZWaterBoxManagerProducer_t ZWaterBoxManagerProducer("ZWaterBoxManager", 0, "");
#endif

template <> const ZWaterBox *geom_cast<ZWaterBox>(const ZGEOM *pObj);
template <> ZWaterBox *geom_cast<ZWaterBox>(ZGEOM *pObj);
template <> ZWaterBox *ref_cast<ZWaterBox>(REF ref);

// 0x001c7904: ZWaterBox::PostLoad (32 bytes)
// A water box adds no post-load state of its own: the primitive base restores
// the shared box fields, and the water box reports success either way.
bool ZWaterBox::PostLoad(ISerializerStream &stream) {
    ZBoxPrimitive::PostLoad(stream);
    return true;
}

// 0x001c7924: ZWaterBox::ZWaterBox (52 bytes)
ZWaterBox::ZWaterBox(const char *Name, ZBaseGeom *pBaseGeom) : ZBoxPrimitive(Name, pBaseGeom) {}

// 0x001c7958: ZWaterBox::~ZWaterBox (88 bytes)
ZWaterBox::~ZWaterBox() {
    ZWaterBoxManager::Instance().Remove(this);
}

// 0x001c79b0: ZWaterBox::~ZWaterBox (92 bytes)

// 0x001c7a0c: ZWaterBox::ClassInit (32 bytes)
void ZWaterBox::ClassInit() {
    ZWaterBoxManager::Instance().Add(this);
}

// 0x001c7a2c: ZWaterBox::RemoveLostGeoms (288 bytes)
void ZWaterBox::RemoveLostGeoms() {
    int32 tot = m_Geoms.Count();
    if (!tot) {
        DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        return;
    }
    REFTAB32 removals;
    for (int32 i = 0; i < tot; ++i) {
        REF ref = m_Geoms[i];
        if (!ref_cast<ZGEOM>(ref)) {
            removals.Add(ref);
        }
    }
    tot = removals.Count();
    if (tot) {
        for (int32 i = 0; i < tot; ++i) {
            m_Geoms.Remove(removals[i]);
        }
    }
}

// 0x001c7b4c: ZWaterBox::Exists (28 bytes)
bool ZWaterBox::Exists(REF geom) const {
    return m_Geoms.Exists(geom);
}

// 0x001c7b68: ZWaterBox::Add (148 bytes)
bool ZWaterBox::Add(REF geom) {
    bool bAdded;
    if (m_Geoms.Exists(geom)) {
        bAdded = false;
    } else {
        SendCommand(geom, m_msgWaterBoxEnter, 0);
        m_Geoms.Add(geom);
        EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        bAdded = true;
    }
    return bAdded;
}

// 0x001c7bfc: ZWaterBox::Remove (80 bytes)
void ZWaterBox::Remove(REF geom) {
    SendCommand(geom, m_msgWaterBoxLeave, 0);
    m_Geoms.Remove(geom);
}

// 0x001c7c4c: ZWaterBox::CopyData (212 bytes)
void ZWaterBox::CopyData(const ZGEOM *Source) {
    ZBoxPrimitive::CopyData(Source);
    const ZWaterBox *pSource = geom_cast<ZWaterBox>(Source);
    m_Geoms.Clear();
    int32 count = pSource->m_Geoms.Count();
    for (int32 i = 0; i < count; i++) {
        m_Geoms.Add(pSource->m_Geoms[i]);
    }
    const float *pSourceCurrent = pSource->m_vCurrent;
    float *pCurrent = m_vCurrent;
    float x = pSourceCurrent[0];
    float y = pSourceCurrent[1];
    float z = pSourceCurrent[2];
    pCurrent[0] = x;
    pCurrent[1] = y;
    pCurrent[2] = z;
}

// 0x001c7d20: ZWaterBox::ClassCommand (152 bytes)
int32 ZWaterBox::ClassCommand(ZMSG Msg, void *pData) {
    if (m_msgSetCurrent == Msg) {
        if (pData) {
            const float *vCurrent = static_cast<const float *>(pData);
            float x = vCurrent[0];
            float y = vCurrent[1];
            float z = vCurrent[2];
            float *pCurrent = m_vCurrent;
            pCurrent[0] = x;
            pCurrent[1] = y;
            pCurrent[2] = z;
        }
    } else if (m_msgRemoveGeom == Msg) {
        if (pData) {
            Remove(*static_cast<REF *>(pData));
        }
    }
    return ZGEOM::ClassCommand(Msg, pData);
}

// 0x001c7db8: ZWaterBox::ClassFrameUpdate (20 bytes)
void ZWaterBox::ClassFrameUpdate() {
    RemoveLostGeoms();
}

// 0x001c7dcc: ZWaterBoxManager::NukeAndRestart (24 bytes)
void ZWaterBoxManager::NukeAndRestart() {
    m_WaterBoxList.Clear();
}

// 0x001c7de4: ZWaterBoxManager::Add (52 bytes)
bool ZWaterBoxManager::Add(ZWaterBox *pWaterBox) {
    return Add(pWaterBox->GetRef());
}

// 0x001c7e18: ZWaterBoxManager::Add (88 bytes)
bool ZWaterBoxManager::Add(REF WaterBox) {
    if (!WaterBox || m_WaterBoxList.Exists(WaterBox)) {
        return false;
    }
    m_WaterBoxList.Add(WaterBox);
    return true;
}

// 0x001c7e70: ZWaterBoxManager::Remove (48 bytes)
void ZWaterBoxManager::Remove(const ZWaterBox *pWaterBox) {
    Remove(pWaterBox->GetRef());
}

// 0x001c7ea0: ZWaterBoxManager::Remove (40 bytes)
void ZWaterBoxManager::Remove(REF WaterBox) {
    if (WaterBox) {
        m_WaterBoxList.Remove(WaterBox);
    }
}

// 0x001c7ec8: ZWaterBoxManager::Find (192 bytes)
ZWaterBox *ZWaterBoxManager::Find(ZGEOM *pGeom) const {
    REF geom = pGeom->GetRef();
    int32 count = m_WaterBoxList.Count();
    for (int32 i = 0; i < count; i++) {
        ZWaterBox *pWaterBox = ref_cast<ZWaterBox>(m_WaterBoxList[i]);
        if (pWaterBox && pWaterBox->Exists(geom)) {
            return pWaterBox;
        }
    }
    return 0;
}

// 0x001c7f88: ZWaterBoxManager::Find (128 bytes)
ZWaterBox *ZWaterBoxManager::Find(uint32 nIndex) const {
    if (nIndex < static_cast<uint32>(m_WaterBoxList.Count())) {
        return ref_cast<ZWaterBox>(m_WaterBoxList[nIndex]);
    }
    return 0;
}

// 0x001c8008: __static_initialization_and_destruction_0 (832 bytes)

// 0x001c8348: global constructors keyed to ZWaterBox::m_Id (28 bytes)

// 0x001c8364: global destructors keyed to ZWaterBox::m_Id (28 bytes)

// 0x004455e0: geom_cast<ZWaterBox> (88 bytes)
template <> const ZWaterBox *geom_cast<ZWaterBox>(const ZGEOM *pObj) {
    if (pObj && IsGeomType<ZWaterBox>(pObj)) {
        return static_cast<const ZWaterBox *>(pObj);
    }
    return 0;
}

// 0x00445638: ref_cast<ZWaterBox> (32 bytes)
template <> ZWaterBox *ref_cast<ZWaterBox>(REF ref) {
    return geom_cast<ZWaterBox>(ZGEOM::RefToPtr(ref));
}

// 0x00445658: geom_cast<ZWaterBox> (88 bytes)
template <> ZWaterBox *geom_cast<ZWaterBox>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZWaterBox>(pObj)) {
        return static_cast<ZWaterBox *>(pObj);
    }
    return 0;
}

// 0x004456b0: ZWaterBox::GetProperties (12 bytes)
const ZPropertyInfo &ZWaterBox::GetProperties() const {
    return Info;
}

// 0x004456bc: ZWaterBox::GetObjectId (12 bytes)
TypeID ZWaterBox::GetObjectId() const {
    return m_Id;
}

// 0x004456c8: ZWaterBox::GetObjectIdAndMask (28 bytes)
void ZWaterBox::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004456e4: ZWaterBox::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZWaterBox::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004456f0: ZWaterBoxManager::~ZWaterBoxManager (80 bytes)

// 0x00445740: ZWaterBoxManager::~ZWaterBoxManager (84 bytes)

// 0x00445794: ZGeomValidator<ZWaterBox>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZWaterBox>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004457a8: ZFactoryProducer<ZWaterBox>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZWaterBox>::Create(ZGEOMCLASSINFO &);

// 0x004457f0: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZWaterBoxManager>::Create (88 bytes)

// 0x00445848: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZWaterBoxManager>::Destroy (48 bytes)

// 0x00445878: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZWaterBoxManager>::SetInstance (12 bytes)

// 0x00445884: znew_placement<ZWaterBox, char const*, ZBaseGeom*> (48 bytes)
template ZWaterBox *znew_placement<ZWaterBox, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

