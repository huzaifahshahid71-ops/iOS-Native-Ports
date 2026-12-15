#include "engine/zwindows/xmlinterface/system/addresourcesfrontend.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zstdlib/ccom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"

ZROUTCLASSINFO ZGROUP_ZAddResourcesFrontend_ClassInfo("ZGROUP_ZAddResourcesFrontend", sizeof(ZAddResourcesFrontend), 0, "ZAddResourcesFrontend", "ZGROUP", 1,
    0, 0);
ZFactoryProducer<ZAddResourcesFrontend> ZAddResourcesFrontend_Producer("ZGROUP_ZAddResourcesFrontend", ZGROUP_ZAddResourcesFrontend_ClassInfo);
ZFactoryProducer<ZAddResourcesFrontend> ZAddResourcesFrontend_Producer2("ZAddResourcesFrontend", ZGROUP_ZAddResourcesFrontend_ClassInfo);
ZROUTCLASSINFO ZGROUP_ZAddResourcesBriefing_ClassInfo("ZGROUP_ZAddResourcesBriefing", sizeof(ZAddResourcesBriefing), 0, "ZAddResourcesBriefing", "ZGROUP", 1,
    0, 0);
ZFactoryProducer<ZAddResourcesBriefing> ZAddResourcesBriefing_Producer("ZGROUP_ZAddResourcesBriefing", ZGROUP_ZAddResourcesBriefing_ClassInfo);
ZFactoryProducer<ZAddResourcesBriefing> ZAddResourcesBriefing_Producer2("ZAddResourcesBriefing", ZGROUP_ZAddResourcesBriefing_ClassInfo);

// 0x002238c4: ZAddResourcesFrontend::ZAddResourcesFrontend (48 bytes)
ZAddResourcesFrontend::ZAddResourcesFrontend() {}

// 0x002238f4: ZAddResourcesFrontend::Init2 (264 bytes)
void ZAddResourcesFrontend::Init2() {
    ZGROUP *pResourceGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rResourceGroup")));
    for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(m_pBaseGeom)->m_pGroupFirst; ForGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->Next()) {
        ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
        ZGROUP *pGroupDestination = static_cast<ZGROUP *>(pResourceGroup->FindGeom(pGroup->Name(), 0));
        if (pGroupDestination) {
            for (ZBaseGeom *pBaseGeom2 = pGroup->m_pGroupFirst; pBaseGeom2; pBaseGeom2 = pGroup->m_pGroupFirst) {
                pGroupDestination->AttachGeom(pBaseGeom2->m_pExtraGeom, true);
            }
        }
    }
}

// 0x002239fc: ZAddResourcesBriefing::ZAddResourcesBriefing (48 bytes)
ZAddResourcesBriefing::ZAddResourcesBriefing() {}

// 0x00223a2c: ZAddResourcesBriefing::Init2 (268 bytes)
void ZAddResourcesBriefing::Init2() {
    ZGROUP *pResourceGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rResourceGroup")));
    if (!pResourceGroup)
        return;
    for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(m_pBaseGeom)->m_pGroupFirst; ForGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->Next()) {
        ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
        ZGROUP *pGroupDestination = static_cast<ZGROUP *>(pResourceGroup->FindGeom(pGroup->Name(), 0));
        if (pGroupDestination) {
            for (ZBaseGeom *pBaseGeom2 = pGroup->m_pGroupFirst; pBaseGeom2; pBaseGeom2 = pGroup->m_pGroupFirst) {
                pGroupDestination->AttachGeom(pBaseGeom2->m_pExtraGeom, true);
            }
        }
    }
}

// 0x00223b38: __static_initialization_and_destruction_0 (992 bytes)

// 0x00223f18: global constructors keyed to ZGROUP_ZAddResourcesFrontend_ClassInfo (28 bytes)

// 0x00223f34: global destructors keyed to ZGROUP_ZAddResourcesFrontend_ClassInfo (28 bytes)

// 0x0044e314: ZAddResourcesFrontend::~ZAddResourcesFrontend (36 bytes)
ZAddResourcesFrontend::~ZAddResourcesFrontend() {}

// 0x0044e338: ZAddResourcesFrontend::~ZAddResourcesFrontend (64 bytes)

// 0x0044e378: ZAddResourcesBriefing::~ZAddResourcesBriefing (36 bytes)
ZAddResourcesBriefing::~ZAddResourcesBriefing() {}

// 0x0044e39c: ZAddResourcesBriefing::~ZAddResourcesBriefing (64 bytes)

// 0x0044e3dc: ZAddResourcesFrontend::GetProperties (12 bytes)
const ZPropertyInfo &ZAddResourcesFrontend::GetProperties() const {
    return Info;
}

// 0x0044e3e8: ZAddResourcesFrontend::GetEventPriority (8 bytes)
EEventPriority ZAddResourcesFrontend::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0044e3f0: ZAddResourcesFrontend::CopyData (8 bytes)
void ZAddResourcesFrontend::CopyData(ZEventBase *pSource) {}

// 0x0044e3f8: ZAddResourcesBriefing::GetProperties (12 bytes)
const ZPropertyInfo &ZAddResourcesBriefing::GetProperties() const {
    return Info;
}

// 0x0044e404: ZAddResourcesBriefing::GetEventPriority (8 bytes)
EEventPriority ZAddResourcesBriefing::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0044e40c: ZAddResourcesBriefing::CopyData (8 bytes)
void ZAddResourcesBriefing::CopyData(ZEventBase *pSource) {}

// 0x0044e414: ZFactoryProducer<ZAddResourcesFrontend>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZAddResourcesFrontend>::Create(ZROUTCLASSINFO &);

// 0x0044e470: ZFactoryProducer<ZAddResourcesBriefing>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZAddResourcesBriefing>::Create(ZROUTCLASSINFO &);

