#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/selectnotify.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/camera/zbasecamera.h"

ZROUTCLASSINFO ZLIST_SelectNotify_ClassInfo("ZLIST_SelectNotify", sizeof(ZSelectNotify), 0, "SelectNotify", "ZLIST", 10, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZSelectNotify> ZSelectNotify_Producer("ZLIST_SelectNotify",
    ZLIST_SelectNotify_ClassInfo);
ZFactoryProducer<ZSelectNotify> ZSelectNotify_Producer2("SelectNotify",
    ZLIST_SelectNotify_ClassInfo);

// 0x001e55e4: ZSelectNotify::ZSelectNotify (48 bytes)
ZSelectNotify::ZSelectNotify() {
}

// 0x001e5614: ZSelectNotify::Init (252 bytes)
void ZSelectNotify::Init() {
    m_rObjectsToNotify = CComRead(g_pEngineData->GetSceneCom(), "CameraControlList");
    m_rCamera = CComRead(g_pEngineData->GetSceneCom(), "CameraControl");
    m_msgNotify = g_pEngineData->RegisterZMsg("CamFollowGeom", 0, 0, 0);
    m_lCurSelectNr = 100000;
    m_MsgChoiceMade = g_pEngineData->RegisterZMsg("MSG_CHOICEMADE", 0, 0, 0);
    m_rCurSel = 0;
}

// 0x001e5710: ZSelectNotify::End (8 bytes)
void ZSelectNotify::End() {}

// 0x001e5718: ZSelectNotify::FrameUpdate (408 bytes)
void ZSelectNotify::FrameUpdate() {
    REF rSel;
    if (!m_rCurSel) {
        int32 a = 0;
        if (static_cast<ZLIST *>(m_pBaseGeom)->m_pZList) {
            RefRun RRun;
            static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->RunInitNxtRef(&RRun);
            REF Ref = static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pG = ZGEOM::RefToPtr(Ref);
                if (pG) {
                    if (IsGeomType<ZPlayer>(pG)) {
                        m_rCurSel = Ref;
                        m_lCurSelectNr = a;
                        break;
                    }
                    a++;
                }
                Ref = static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->RunNxtRef(&RRun);
            }
        }
    }
    rSel = static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->GetRefNr(m_lCurSelectNr);
    if (rSel != m_rCurSel) {
        if (m_rObjectsToNotify) {
            ZLIST *pNotifyList = static_cast<ZLIST *>(ZGEOM::RefToPtr(m_rObjectsToNotify));
            if (pNotifyList) {
                if (pNotifyList->m_pZList) {
                    RefRun RRun;
                    pNotifyList->m_pZList->RunInitNxtRef(&RRun);
                    REF Ref = pNotifyList->m_pZList->RunNxtRef(&RRun);
                    while (RRun._RunPtr) {
                        ZGEOM *pG = ZGEOM::RefToPtr(Ref);
                        pG->CallEvents(ROUTCASE_Command, reinterpret_cast<void *>(rSel), m_msgNotify, 0);
                        Ref = pNotifyList->m_pZList->RunNxtRef(&RRun);
                    }
                }
            }
        } else {
            ZBaseCamera *pCamera = static_cast<ZBaseCamera *>(
                ZEventBuffer::Instance().ConvEventRefToPtr(m_rCamera));
            if (pCamera) {
                pCamera->SetFollowGeom(rSel);
                m_rCurSel = rSel;
            }
        }
    }
}

// 0x001e58b0: ZSelectNotify::Command (24 bytes)
int32 ZSelectNotify::Command(ZMSG Msg, void *pData) {
    if (m_MsgChoiceMade == Msg) {
        m_lCurSelectNr = static_cast<int32>(reinterpret_cast<uintptr>(pData));
    }
    return 0;
}

// 0x004484b8: ZSelectNotify::~ZSelectNotify (36 bytes)
ZSelectNotify::~ZSelectNotify() {}

// 0x004484dc: ZSelectNotify::~ZSelectNotify (64 bytes)

// 0x0044851c: ZSelectNotify::GetProperties (12 bytes)
const ZPropertyInfo &ZSelectNotify::GetProperties() const {
    return Info;
}

// 0x00448528: ZSelectNotify::GetEventPriority (8 bytes)
EEventPriority ZSelectNotify::GetEventPriority() const {
    return PRIORITY_High;
}

// 0x00448530: ZFactoryProducer<ZSelectNotify>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZSelectNotify>::Create(ZROUTCLASSINFO &);

