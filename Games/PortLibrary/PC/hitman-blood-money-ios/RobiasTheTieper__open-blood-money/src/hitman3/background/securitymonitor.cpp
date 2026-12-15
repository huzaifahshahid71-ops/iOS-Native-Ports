#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/securitymonitor.h"
#include "engine/geomsbase/zgeom.h"
#include "hitman3/background/securitycamera.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/enginedata/enginedatabase.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZGEOM_SecurityMonitor_ClassInfo("ZGEOM_SecurityMonitor", sizeof(ZSecurityMonitor), 0,
    "SecurityMonitor", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZSecurityMonitor> ZSecurityMonitor_Producer("ZGEOM_SecurityMonitor", ZGEOM_SecurityMonitor_ClassInfo);
ZFactoryProducer<ZSecurityMonitor> ZSecurityMonitor_Producer2("SecurityMonitor", ZGEOM_SecurityMonitor_ClassInfo);

// 0x002d59d8: ZSecurityMonitor::ZSecurityMonitor (128 bytes)
ZSecurityMonitor::ZSecurityMonitor() : m_rtObservers(2, 0), m_rtCameras(2, 0) {
    m_bHitmanVisible = false;
    m_bActive = true;
}

// 0x002d5a58: ZSecurityMonitor::Init (168 bytes)
void ZSecurityMonitor::Init() {
    msg_Deactivate = g_pEngineData->RegisterZMsg("Deactivate", 0, 0, 0);
    msg_Activate = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    msg_CameraNotification = g_pEngineData->RegisterZMsg("SecurityCameraNotification", 0, 0, 0);
}

// 0x002d5b00: ZSecurityMonitor::PostLoad (224 bytes)
bool ZSecurityMonitor::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    if (&m_rtCameras) {
        RefRun run;
        (&m_rtCameras)->RunInitNxtRef(&run);
        REF cameraRef = (&m_rtCameras)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (cameraRef) {
                ZSecurityCamera *camera = static_cast<ZSecurityCamera *>(ZGEOM::RefToPtr(cameraRef)->FindEvent("SecurityCamera"));
                if (camera) {
                    camera->m_rTargetDisplay = m_pBaseGeom->GetRef();
                }
            }
            cameraRef = (&m_rtCameras)->RunNxtRef(&run);
        }
    }
    return loaded;
}

// 0x002d5be0: ZSecurityMonitor::CopyData (24 bytes)
void ZSecurityMonitor::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(uint32));
}

// 0x002d5bf8: ZSecurityMonitor::IsActorInside (184 bytes)
bool ZSecurityMonitor::IsActorInside(REF rActor) {
    if (IsGeomType<ZBoxPrimitive>(m_pBaseGeom)) {
        ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
        if (pActor) {
            V3 vPoint;
            pActor->GetCen(vPoint);
            pActor->GetRootPoint(vPoint);
            m_pBaseGeom->GetLocalPoint(vPoint);
            return m_pBaseGeom->CheckPointInside(vPoint, -10.0f);
        }
    }
    return false;
}

// 0x002d5cb0: ZSecurityMonitor::RelayMessageToTargets (188 bytes)
void ZSecurityMonitor::RelayMessageToTargets(ZMSG Msg, void *pData) {
    if (m_bActive) {
        if (&m_rtObservers) {
            RefRun run;
            (&m_rtObservers)->RunInitNxtRef(&run);
            REF r = (&m_rtObservers)->RunNxtRef(&run);
            while (run._RunPtr) {
                if (m_ObserverInfos[0].GetInside()) {
                    m_pBaseGeom->SendCommand(r, Msg, pData);
                }
                r = (&m_rtObservers)->RunNxtRef(&run);
            }
        }
    }
}

// 0x002d5d6c: ZSecurityMonitor::Command (96 bytes)
int32 ZSecurityMonitor::Command(ZMSG Msg, void *pData) {
    if (Msg == msg_Activate) {
        m_bActive = true;
        RelayMessageToTargets(Msg, pData);
    } else if (Msg == msg_Deactivate) {
        m_bActive = false;
        RelayMessageToTargets(Msg, pData);
    } else if (m_bActive) {
        RelayMessageToTargets(Msg, pData);
    }
    return 0;
}

// 0x002d5dcc: ZSecurityMonitor::FrameUpdate (184 bytes)
void ZSecurityMonitor::FrameUpdate() {
    if (&m_rtObservers) {
        RefRun run;
        (&m_rtObservers)->RunInitNxtRef(&run);
        REF rActor = (&m_rtObservers)->RunNxtRef(&run);
        int32 iObserver = 0;
        while (run._RunPtr) {
            m_ObserverInfos[iObserver].SetInside(IsActorInside(rActor));
            iObserver++;
            rActor = (&m_rtObservers)->RunNxtRef(&run);
        }
    }
}

// 0x002d5e84: __static_initialization_and_destruction_0 (616 bytes)

// 0x002d60ec: global constructors keyed to ZGEOM_SecurityMonitor_ClassInfo (28 bytes)

// 0x002d6108: global destructors keyed to ZGEOM_SecurityMonitor_ClassInfo (28 bytes)

// 0x0045d87c: ZSecurityMonitor::~ZSecurityMonitor (80 bytes)
ZSecurityMonitor::~ZSecurityMonitor() {}

// 0x0045d92c: ZSecurityMonitor::GetProperties (12 bytes)
const ZPropertyInfo &ZSecurityMonitor::GetProperties() const {
    return Info;
}

// 0x0045d938: ZFactoryProducer<ZSecurityMonitor>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZSecurityMonitor>::Create(ZROUTCLASSINFO &);

