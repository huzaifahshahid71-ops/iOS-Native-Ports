#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/checkinside.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zcubegrid.h"
#include "engine/geomsbase/zlist.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/zstdlib/ccom.h"

ZROUTCLASSINFO ZGEOM_CheckInside_ClassInfo("ZGEOM_CheckInside", sizeof(CCheckInside), 0, "CheckInside", "ZGEOM", 0, ZEventBase::ROUTCASE_TimeUpdate, 0);
ZMSG CCheckInside::s_msgActivate = 0;
ZMSG CCheckInside::s_msgDeActivate = 0;

ZFactoryProducer<CCheckInside> CCheckInside_Producer("ZGEOM_CheckInside",
    ZGEOM_CheckInside_ClassInfo);
ZFactoryProducer<CCheckInside> CCheckInside_Producer2("CheckInside",
    ZGEOM_CheckInside_ClassInfo);

// 0x001f16a8: CCheckInside::PostLoad (144 bytes)
bool CCheckInside::PostLoad(ISerializerStream &stream) {
    ZEventBase::PostLoad(stream);
    REF rMainCamera = CComRead(g_pEngineData->GetSceneCom(), "MainCamera");
    m_rMainCamera = rMainCamera;
    if (!rMainCamera) {
        if (g_pSysInterface->WindowFirst) {
            m_rMainCamera = g_pSysInterface->WindowFirst->GetCamera(0);
        }
    }
    return true;
}

// 0x001f1738: CCheckInside::CCheckInside (104 bytes)
CCheckInside::CCheckInside() : m_bIsInside(false), m_bFirstUpdate(true) {
    m_msgGetFollowGeom = g_pEngineData->RegisterZMsg("MainCameraControl_GetFollowGeom", 0, 0, 0);
}

// 0x001f1808: CCheckInside::Init (304 bytes)
void CCheckInside::Init() {
    char szDebugText[128];
    if (!m_TrackObj) {
        m_TrackObj = g_pGameData->GetPlayer(0)->GetRef();
    }
    if (!m_TargetObj && m_bListBroadCast) {
        m_TargetObj = ZLIST::m_TrackLinkObjectsInstance->GetRef();
    }
    if (m_bHide) {
        m_pBaseGeom->Hide(true);
    }
    if ((!ZGEOM::RefToPtr(m_TrackObj) && !m_bUseCameraObject) || (m_bUseCameraObject && !ZGEOM::RefToPtr(m_rMainCamera))) {
        Remove();
        return;
    }
    m_pBaseGeom->DispBound(true);
    s_msgActivate = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    s_msgDeActivate = g_pEngineData->RegisterZMsg("DeActivate", 0, 0, 0);
}

// 0x001f1938: CCheckInside::GetTrackObj (168 bytes)
ZGEOM *CCheckInside::GetTrackObj() {
    ZGEOM *pTrackObj = 0;
    if (!m_bUseCameraObject) {
        pTrackObj = ZGEOM::RefToPtr(m_TrackObj);
    } else {
        if (m_rMainCamera) {
            ZGEOM *pCamera = ZGEOM::RefToPtr(m_rMainCamera);
            if (pCamera) {
                REF rFollow;
                pCamera->SendCommand(m_msgGetFollowGeom, &rFollow, 0);
                if (rFollow) {
                    pTrackObj = ZGEOM::RefToPtr(rFollow);
                }
            }
        }
        if (!pTrackObj) {
            pTrackObj = g_pGameData->GetPlayer(0);
        }
    }
    return pTrackObj;
}

// 0x001f19e0: CCheckInside::TimeUpdate (132 bytes)
void CCheckInside::TimeUpdate() {
    ZGEOM *pTrackObj = GetTrackObj();
    if (pTrackObj) {
        if (IsGeomType<ZLIST>(pTrackObj)) {
            CheckInsideList(static_cast<ZLIST *>(pTrackObj));
        } else {
            CheckInsideGeom(pTrackObj);
        }
        m_bFirstUpdate = false;
    }
}

// 0x001f1a64: CCheckInside::IsInside (180 bytes)
bool CCheckInside::IsInside(ZGEOM *pGeom) {
    V3 vPos;
    pGeom->GetCen(vPos);
    pGeom->GetRootPoint(vPos);
    m_pBaseGeom->GetLocalPoint(vPos);
    if (IsGeomType<ZCubeGrid>(m_pBaseGeom)) {
        return static_cast<ZCubeGrid *>(m_pBaseGeom)->IsLocalPointInside(vPos);
    }
    return m_pBaseGeom->CheckPointInside(vPos, -10.0f);
}

// 0x001f1b18: CCheckInside::CheckInsideGeom (156 bytes)
void CCheckInside::CheckInsideGeom(ZGEOM *pGeom) {
    if (IsInside(pGeom)) {
        if (m_bFirstUpdate || !m_bIsInside) {
            m_bIsInside = true;
            SendMessage(m_msgEnter);
        }
    } else if (m_bIsInside || (m_bFirstUpdate && m_bSendLeaveOnStart)) {
        m_bIsInside = false;
        SendMessage(m_msgLeave);
    }
}

// 0x001f1bb4: CCheckInside::CheckInsideList (344 bytes)
void CCheckInside::CheckInsideList(ZLIST *pList) {
    bool bInside = false;
    if (pList->m_pZList) {
        RefRun run;
        pList->m_pZList->RunInitNxtRef(&run);
        REF rGeom = pList->m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            V3 vPos;
            ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
            pGeom->GetCen(vPos);
            pGeom->GetRootPoint(vPos);
            m_pBaseGeom->GetLocalPoint(vPos);
            if (m_pBaseGeom->CheckPointInside(vPos, -10.0f)) {
                bInside = true;
                break;
            }
            rGeom = pList->m_pZList->RunNxtRef(&run);
        }
    }
    if (bInside && (m_bFirstUpdate || !m_bIsInside)) {
        m_bIsInside = true;
        SendMessage(m_msgEnter);
    } else if (m_bIsInside && !bInside) {
        m_bIsInside = false;
        SendMessage(m_msgLeave);
    }
}

// 0x001f1d0c: CCheckInside::Command (100 bytes)
int32 CCheckInside::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgActivate) {
        ActivateTimeUpdate(0.0f);
        m_bFirstUpdate = true;
    } else if (Msg == s_msgDeActivate) {
        DeactivateTimeUpdate();
    }
    return 0;
}

// 0x001f1d70: CCheckInside::SendMessage (292 bytes)
void CCheckInside::SendMessage(ZMSG Msg) {
    ZGEOM *pTarget = ZGEOM::RefToPtr(m_TargetObj);
    if (pTarget) {
#if defined(OPENBLOOD_TARGET_PS2)
        REF rSender = m_pBaseGeom->GetRef();
#else
        // The check-inside enter and leave messages carry two REFs (the sender
        // and the actor). The original passes the address of one local, so the
        // script reads whatever the next stack slot holds; natively that read
        // crosses the end of the object. Send a complete payload.
        struct SCheckInsidePayload {
            REF rSender;
            REF rActor;
        } aSender = { m_pBaseGeom->GetRef(), 0 };
#endif
        if (m_bListBroadCast && IsGeomType<ZLIST>(pTarget)) {
            ZLIST *pList = static_cast<ZLIST *>(pTarget);
            if (pList->m_pZList) {
                RefRun run;
                pList->m_pZList->RunInitNxtRef(&run);
                REF rTarget = pList->m_pZList->RunNxtRef(&run);
                while (run._RunPtr) {
#if defined(OPENBLOOD_TARGET_PS2)
                    m_pBaseGeom->SendCommand(rTarget, Msg, &rSender);
#else
                    m_pBaseGeom->SendCommand(rTarget, Msg, &aSender);
#endif
                    rTarget = pList->m_pZList->RunNxtRef(&run);
                }
            }
        } else {
#if defined(OPENBLOOD_TARGET_PS2)
            m_pBaseGeom->SendCommand(m_TargetObj, Msg, &rSender);
#else
            m_pBaseGeom->SendCommand(m_TargetObj, Msg, &aSender);
#endif
        }
        if (m_bOneShot && !m_bFirstUpdate) {
            DeactivateTimeUpdate();
        }
    }
}

// 0x00449738: CCheckInside::GetProperties (12 bytes)
const ZPropertyInfo &CCheckInside::GetProperties() const {
    return Info;
}

// 0x00449744: CCheckInside::CopyData (8 bytes)
void CCheckInside::CopyData(ZEventBase *pSource) {}

// 0x0044974c: ZFactoryProducer<CCheckInside>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CCheckInside>::Create(ZROUTCLASSINFO &);

