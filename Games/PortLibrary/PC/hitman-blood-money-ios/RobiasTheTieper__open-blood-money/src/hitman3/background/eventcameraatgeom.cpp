#include "engine/system/sysinterface.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/eventcameraatgeom.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"

ZROUTCLASSINFO ZGEOM_EventCameraAtGeom_ClassInfo("ZGEOM_EventCameraAtGeom", sizeof(ZEventCameraAtGeom), 0,
    "EventCameraAtGeom", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZEventCameraAtGeom> ZEventCameraAtGeom_Producer(
    "ZGEOM_EventCameraAtGeom", ZGEOM_EventCameraAtGeom_ClassInfo);
ZFactoryProducer<ZEventCameraAtGeom> ZEventCameraAtGeom_Producer2(
    "EventCameraAtGeom", ZGEOM_EventCameraAtGeom_ClassInfo);
ZMessageResolver ZEventCameraAtGeom::s_msgActivate("Activate");

// 0x002f7ea8: ZEventCameraAtGeom::FrameUpdate (80 bytes)
void ZEventCameraAtGeom::FrameUpdate() {
    m_fTimeOutCounter += g_pSysInterface->DeltaFrameTime;
    if (m_iTime != 0 && static_cast<float>(m_iTime) <= m_fTimeOutCounter) {
        Deactivate();
    }
}

// 0x002f7ef8: ZEventCameraAtGeom::Command (52 bytes)
int32 ZEventCameraAtGeom::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgActivate) {
        Activate();
    }
    return 0;
}

// 0x002f7f2c: ZEventCameraAtGeom::Activate (272 bytes)
void ZEventCameraAtGeom::Activate() {
    Deactivate();
    ActivateFrameUpdate(false);
    m_fTimeOutCounter = 0.0f;
    ZGEOM *pLookAtGeom = ZGEOM::RefToPtr(m_rLookAtGeom);
    if (pLookAtGeom) {
        m_iEventId = GetHM3GameData()->GetEventCamera()->PushEvent(
            ZGEOM::RefToPtr(m_rAttachToGeom), eEventCameraType_AttachToGeomLookAtGeom, 0, pLookAtGeom,
            0, EventCamera::eDefault);
    } else {
        m_iEventId = GetHM3GameData()->GetEventCamera()->PushEvent(
            ZGEOM::RefToPtr(m_rAttachToGeom), eEventCameraType_AttachToGeom, 0, 0, 0, EventCamera::eDefault);
    }
    if (m_iEventId) {
        GetHM3GameData()->GetEventCamera()->SetFOV(90.0f);
    } else {
        Deactivate();
    }
}

// 0x002f803c: ZEventCameraAtGeom::Deactivate (76 bytes)
void ZEventCameraAtGeom::Deactivate() {
    DeactivateFrameUpdate();
    if (m_iEventId) {
        GetHM3GameData()->GetEventCamera()->PopEvent(m_iEventId);
    }
}

// 0x002f8088: __static_initialization_and_destruction_0 (696 bytes)

// 0x002f8340: global constructors keyed to ZGEOM_EventCameraAtGeom_ClassInfo (28 bytes)

// 0x002f835c: global destructors keyed to ZGEOM_EventCameraAtGeom_ClassInfo (28 bytes)

// 0x0045f9a4: ZEventCameraAtGeom::~ZEventCameraAtGeom (36 bytes)
ZEventCameraAtGeom::~ZEventCameraAtGeom() {}

// 0x0045fa08: ZEventCameraAtGeom::GetProperties (12 bytes)
const ZPropertyInfo &ZEventCameraAtGeom::GetProperties() const {
    return Info;
}

// 0x0045fa14: ZFactoryProducer<ZEventCameraAtGeom>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZEventCameraAtGeom>::Create(ZROUTCLASSINFO &);

