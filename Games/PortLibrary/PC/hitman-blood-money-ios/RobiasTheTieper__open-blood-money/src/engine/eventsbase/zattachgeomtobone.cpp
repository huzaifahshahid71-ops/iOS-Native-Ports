#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/zattachgeomtobone.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/enginedata/enginedatabase.h"

ZROUTCLASSINFO ZGEOM_AttachGeomToBone_ClassInfo("ZGEOM_AttachGeomToBone", sizeof(ZAttachGeomToBone), 0, "AttachGeomToBone", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZAttachGeomToBone> ZAttachGeomToBone_Producer("ZGEOM_AttachGeomToBone",
    ZGEOM_AttachGeomToBone_ClassInfo);
ZFactoryProducer<ZAttachGeomToBone> ZAttachGeomToBone_Producer2("AttachGeomToBone",
    ZGEOM_AttachGeomToBone_ClassInfo);

// 0x001d0d10: ZAttachGeomToBone::Init (232 bytes)
void ZAttachGeomToBone::Init() {
    char szDebugText[128];
    if (!ZGEOM::RefToPtr(m_rGeomToAttach)) {
        Remove();
        return;
    }
    m_bAttached = false;
    if (!IsGeomType<ZLNKOBJ>(m_pBaseGeom)) {
        Remove();
        return;
    }
    m_pActor = static_cast<ZLNKOBJ *>(m_pBaseGeom);
    ActivateFrameUpdate(false);
    m_msgAttach = g_pEngineData->RegisterZMsg("AttachToBone", 0, 0, 0);
    m_msgDetach = g_pEngineData->RegisterZMsg("DetachFromBone", 0, 0, 0);
}

// 0x001d0df8: ZAttachGeomToBone::FrameUpdate (144 bytes)
void ZAttachGeomToBone::FrameUpdate() {
    if (!m_bAttached) {
        m_bAttached = true;
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_rGeomToAttach);
        if (m_bOwnerDraw) {
            pGeom->m_pBaseGeom->SetOwnerDraw(true);
        }
        m_pActor->AttachBaseGeomToBone(pGeom->m_pBaseGeom, m_lBoneId, 0, 0);
        DeactivateFrameUpdate();
    }
}

// 0x001d0e88: ZAttachGeomToBone::Attach (128 bytes)
void ZAttachGeomToBone::Attach() {
    if (!m_bAttached && m_pActor) {
        m_bAttached = true;
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_rGeomToAttach);
        if (m_bOwnerDraw) {
            pGeom->m_pBaseGeom->SetOwnerDraw(true);
        }
        m_pActor->AttachBaseGeomToBone(pGeom->m_pBaseGeom, m_lBoneId, 0, 0);
    }
}

// 0x001d0f08: ZAttachGeomToBone::Detach (88 bytes)
void ZAttachGeomToBone::Detach() {
    if (m_bAttached && m_pActor) {
        m_bAttached = false;
        m_pActor->DetachBaseGeomFromBone(ZGEOM::RefToPtr(m_rGeomToAttach)->m_pBaseGeom, m_lBoneId);
    }
}

// 0x001d0f60: ZAttachGeomToBone::Command (100 bytes)
int32 ZAttachGeomToBone::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgAttach) {
        Attach();
    }
    if (Msg == m_msgDetach) {
        Detach();
    }
    return 0;
}

// 0x00445cc0: ZAttachGeomToBone::~ZAttachGeomToBone (36 bytes)
ZAttachGeomToBone::~ZAttachGeomToBone() {}

// 0x00445ce4: ZAttachGeomToBone::~ZAttachGeomToBone (64 bytes)

// 0x00445d24: ZAttachGeomToBone::GetProperties (12 bytes)
const ZPropertyInfo &ZAttachGeomToBone::GetProperties() const {
    return Info;
}

// 0x00445d30: ZFactoryProducer<ZAttachGeomToBone>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZAttachGeomToBone>::Create(ZROUTCLASSINFO &);

