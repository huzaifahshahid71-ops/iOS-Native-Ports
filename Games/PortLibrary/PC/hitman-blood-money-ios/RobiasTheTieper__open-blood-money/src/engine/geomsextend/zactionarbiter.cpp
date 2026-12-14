#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/zactionarbiter.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/system/sysinterface.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsextend/zactor.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/ccom.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "openblood/crt.h"

uint32 Link_ZActionArbiter;
TypeID ZActionArbiter::m_Id = 0;
TypeID ZActionArbiter::m_Mask = 0;
ZFactoryProducer<ZActionArbiter> ZActionArbiter_Producer(0x80000c9,
    ZGEOMCLASSINFO("ZActionArbiter", sizeof(ZActionArbiter), 0, 0x80000c9, 0, "ZLIST",
        ZGeomValidator<ZActionArbiter>::SetTypeIDAndMask, &ZActionArbiter::m_Id, &ZActionArbiter::m_Mask));
ZGEOMCLASSINFO &ZActionArbiter::m_OldClassInfo = ZActionArbiter_Producer.m_Data;

struct SScriptEventPos {
    const char *szMessage;
    float vPosition[3];
};

struct SScriptEventRef {
    const char *szMessage;
    REF rTarget;
};

struct SScriptEventMessage {
    const char *szMessage;
};

struct TGT {
    int32 refReporter;
    int32 refTarget;
    const char *szDressName;
    const char *szMsg;
};

struct STarget {
    int32 refReporter;
    int32 refTarget;
    const char *szDressName;
};

struct SAtt {
    int32 refAttacker;
    int32 refTarget;
    const char *szDressName;
};

struct SReportNewTarget {
    const char *szName;
    REF rTarget;
    char *szDressName;
};

struct CSI {
    int32 rObject;
    int32 reactEvent;
    float x;
    float y;
    float z;
};

// 0x0019d1a8: ZActionArbiter::ZActionArbiter (204 bytes)
ZActionArbiter::ZActionArbiter(const char *Name, ZBaseGeom *pBaseGeom) : ZLIST(Name, pBaseGeom), m_rtActionInfos(16, 5) {
    m_psMessages = 0;
    m_pPathFinder4 = 0;
    m_fBroadCastTime = -1.0f;
    m_fBroadCastSMSTime = -1.0f;
    m_rBroadCastReportSnd = 0;
    m_strBroadCastCustomMsg = 0;
    m_msgDisplayWarning = g_pEngineData->RegisterZMsg("MSG_DISPWARNING", 0, 0, 0);
    m_msgDisplayInfo = g_pEngineData->RegisterZMsg("MSG_DISPINFO", 0, 0, 0);
    m_sTgtInfo.m_sBroadCastTargetDress = 0;
}

// 0x0019d274: ZActionArbiter::~ZActionArbiter (116 bytes)
ZActionArbiter::~ZActionArbiter() {
    ClassEnd();
    if (m_psMessages) {
        delete[] m_psMessages;
        m_psMessages = 0;
    }
    if (m_strBroadCastCustomMsg) {
        delete[] m_strBroadCastCustomMsg;
    }
}

// 0x0019d2e8: ZActionArbiter::~ZActionArbiter (120 bytes)

// 0x0019d360: ZActionArbiter::ClassInit (76 bytes)
void ZActionArbiter::ClassInit() {
    ZLIST::ClassInit();
    m_bEnableWarnDisplay = true;
    m_bEnableInfoDisplay = true;
    m_sTgtInfo.m_sBroadCastTargetDress = 0;
    m_strBroadCastCustomMsg = 0;
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
}

// 0x0019d3ac: ZActionArbiter::Script_EnableWarnDisplay (12 bytes)
void ZActionArbiter::Script_EnableWarnDisplay(int32 enable) {
    m_bEnableWarnDisplay = enable != 0;
}

// 0x0019d3b8: ZActionArbiter::Script_EnableInfoDisplay (12 bytes)
void ZActionArbiter::Script_EnableInfoDisplay(int32 enable) {
    m_bEnableInfoDisplay = enable != 0;
}

// 0x0019d3c4: ZActionArbiter::ClassInit2 (20 bytes)
void ZActionArbiter::ClassInit2() {
    m_pPathFinder4 = g_pEngineData->m_pPathfinder4Data;
}

// 0x0019d3d8: ZActionArbiter::ClassEnd (80 bytes)
void ZActionArbiter::ClassEnd() {
    if (m_sTgtInfo.m_sBroadCastTargetDress) {
        delete m_sTgtInfo.m_sBroadCastTargetDress;
        m_sTgtInfo.m_sBroadCastTargetDress = 0;
    }
    if (m_strBroadCastCustomMsg) {
        delete[] m_strBroadCastCustomMsg;
        m_strBroadCastCustomMsg = 0;
    }
}

// 0x0019d428: ZActionArbiter::ClassFrameUpdate (788 bytes)
void ZActionArbiter::ClassFrameUpdate() {
    if (m_fBroadCastTime > 0.0f && g_pSysInterface->FrameTime > m_fBroadCastTime) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_iBroadCastReporterRef);
        if (!ActorAlive(ZGEOM::RefToPtr(m_iBroadCastReporterRef))) {
            return;
        }
        ZMSG msg = g_pEngineData->RegisterZMsg("ScriptEvent", 0, 0, 0);
        SReportNewTarget evt;
        evt.szName = "ReportNewTarget";
        evt.rTarget = m_sTgtInfo.m_iBroadCastTargetRef;
        if (m_pZList) {
            RefRun RRun;
            m_pZList->RunInitNxtRef(&RRun);
            REF Ref = m_pZList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                if (m_iBroadCastReporterRef != Ref) {
                    evt.szDressName = new char[strlen(m_sTgtInfo.m_sBroadCastTargetDress) + 1];
                    strcpy(evt.szDressName, m_sTgtInfo.m_sBroadCastTargetDress);
                    SendCommand(Ref, msg, &evt);
                }
                Ref = m_pZList->RunNxtRef(&RRun);
            }
        }
        m_fBroadCastTime = -1.0f;
        delete m_sTgtInfo.m_sBroadCastTargetDress;
        m_sTgtInfo.m_sBroadCastTargetDress = 0;
        pGeom = ZGEOM::RefToPtr(m_iBroadCastReporterRef);
        if (!pGeom) {
            return;
        }
        M33 mat;
        V3 pos;
        pGeom->GetRootTM(mat, pos);
        if (m_rBroadCastReportSnd) {
            Parent()->AddSound3d(mat, pos, m_rBroadCastReportSnd, 0, 0, 0);
        }
        if (m_strBroadCastCustomMsg) {
            m_sSMS.msg = m_strBroadCastCustomMsg;
        } else {
            m_sSMS.msg = "AllLevels/Warnings/NearByGuardsAlarmed";
        }
        m_sSMS.type = 999;
        m_sSMS.x = pos[0];
        m_sSMS.y = pos[1];
        m_sSMS.z = pos[2];
        m_fBroadCastSMSTime = g_pSysInterface->FrameTime + 1.0f;
    } else if (m_fBroadCastSMSTime > 0.0f
        && g_pSysInterface->FrameTime > m_fBroadCastSMSTime) {
        ReportDisplayWarning(&m_sSMS);
        m_fBroadCastSMSTime = -1.0f;
        if (m_strBroadCastCustomMsg) {
            delete[] m_strBroadCastCustomMsg;
            m_strBroadCastCustomMsg = 0;
        }
    }
}

// 0x0019d73c: ZActionArbiter::BroadcastTargetMsg (164 bytes)
void ZActionArbiter::BroadcastTargetMsg(void *pArg) {
    TGT *pTarget = static_cast<TGT *>(pArg);
    if (m_sTgtInfo.m_sBroadCastTargetDress
        && strcasecmp(m_sTgtInfo.m_sBroadCastTargetDress, pTarget->szDressName) == 0
        && m_sTgtInfo.m_iBroadCastTargetRef == pTarget->refTarget) {
        return;
    }
    if (m_strBroadCastCustomMsg) {
        delete[] m_strBroadCastCustomMsg;
        m_strBroadCastCustomMsg = 0;
    }
    m_strBroadCastCustomMsg = new char[strlen(pTarget->szMsg) + 1];
    strcpy(m_strBroadCastCustomMsg, pTarget->szMsg);
    BroadcastTarget(pArg);
}

// 0x0019d7e0: ZActionArbiter::BroadcastTarget (244 bytes)
void ZActionArbiter::BroadcastTarget(void *pArg) {
    STarget *pTarget = static_cast<STarget *>(pArg);
    if (m_sTgtInfo.m_sBroadCastTargetDress
        && strcasecmp(m_sTgtInfo.m_sBroadCastTargetDress, pTarget->szDressName) == 0
        && m_sTgtInfo.m_iBroadCastTargetRef == pTarget->refTarget) {
        return;
    }
    TIMETYPE tTime = g_pSysInterface->FrameTime + TIMETYPE(m_fBroadCastDelay);
    m_fBroadCastTime = tTime;
    m_sTgtInfo.m_iBroadCastTargetRef = pTarget->refTarget;
    if (m_sTgtInfo.m_sBroadCastTargetDress) {
        delete m_sTgtInfo.m_sBroadCastTargetDress;
    }
    m_sTgtInfo.m_sBroadCastTargetDress = new char[strlen(pTarget->szDressName) + 1];
    strcpy(m_sTgtInfo.m_sBroadCastTargetDress, pTarget->szDressName);
    m_iBroadCastReporterRef = pTarget->refReporter;
}

// 0x0019d8d4: ZActionArbiter::QueryAttackTarget (432 bytes)
void ZActionArbiter::QueryAttackTarget(int32 refQuery) {
    ZGEOM *pSource = ZGEOM::RefToPtr(refQuery);
    if (!pSource) {
        return;
    }
    V3 vSourcePos;
    vsetzero(vSourcePos);
    pSource->GetRootPoint(vSourcePos);
    ZMSG msg = g_pEngineData->RegisterZMsg("QueryAttackTarget", 0, 0, 0);
    V3 vMemberPos;
    if (!ZLIST::m_TrackLinkObjectsInstance || !m_pZList) {
        return;
    }
    RefRun run;
    m_pZList->RunInitNxtRef(&run);
    REF rMember = m_pZList->RunNxtRef(&run);
    while (run._RunPtr) {
        ZGEOM *pMember = ZGEOM::RefToPtr(rMember);
        if (pMember && IsGeomType<ZActor>(pMember) && pMember != pSource) {
            vsetzero(vMemberPos);
            pMember->GetRootPoint(vMemberPos);
            if (vdist(vSourcePos, vMemberPos) * 0.01f < m_fWarnRange) {
                pMember->SendCommand(msg, 0, static_cast<ZGEOM *>(0));
            }
        }
        rMember = m_pZList->RunNxtRef(&run);
    }
}

// 0x0019da84: ZActionArbiter::AttackingTarget (648 bytes)
void ZActionArbiter::AttackingTarget(void *pArg) {
    SAtt *pAtt = static_cast<SAtt *>(pArg);
    SAtt ai;
    ai.refTarget = pAtt->refTarget;
    ZGEOM *pAttackGeom = ZGEOM::RefToPtr(pAtt->refAttacker);
    ZGEOM *pTargetGeom = ZGEOM::RefToPtr(pAtt->refTarget);
    if (!pTargetGeom) {
        return;
    }
    if (!pAttackGeom) {
        return;
    }
    V3 v1;
    V3 v2;
    V3 res;
    vsetzero(v1);
    pAttackGeom->GetRootPoint(v1);
    ZMSG msgForceVis = g_pEngineData->RegisterZMsg("MSG_ForceVisible", 0, 0, 0);
    ZMSG msg = g_pEngineData->RegisterZMsg("ScriptEvent", 0, 0, 0);
    ZLIST *pTrackList = ZLIST::m_TrackLinkObjectsInstance;
    if (!pTrackList || !m_pZList) {
        return;
    }
    RefRun run;
    m_pZList->RunInitNxtRef(&run);
    REF rMember = m_pZList->RunNxtRef(&run);
    while (run._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rMember);
        if (pGeom && ActorAlive(pGeom) && pAttackGeom != pGeom && pTargetGeom != pGeom) {
            vsetzero(v2);
            pGeom->GetRootPoint(v2);
            vsub(res, v2, v1);
            float fPLen = vlen(res) * 0.01f;
            if (fPLen < m_fWarnRange) {
                float fPLenDist = vdist(v1, v2) * 0.01f;
                if (fPLenDist < m_fWarnRange) {
                    ai.refAttacker = rMember;
                    pTrackList->SendCommand(msgForceVis, &ai, 0);
                    SReportNewTarget eventData;
                    eventData.szName = "ReportNewTarget";
                    eventData.rTarget = pAtt->refTarget;
                    eventData.szDressName = new char[strlen(pAtt->szDressName) + 1];
                    strcpy(eventData.szDressName, pAtt->szDressName);
                    SendCommand(rMember, msg, &eventData);
                }
            }
        }
        rMember = m_pZList->RunNxtRef(&run);
    }
}

// 0x0019dd0c: ZActionArbiter::ResetSingle (88 bytes)
void ZActionArbiter::ResetSingle(int32 rObject) {
    char szDebugText[0x100];
    int32 idx = -1;
    REF *pRef = m_rtActionInfos.Find(rObject);
    if (pRef) {
        SActionInfo *pActionInfo = reinterpret_cast<SActionInfo *>(pRef + 1);
        pActionInfo->reactEvent = pActionInfo->status = idx;
    } else {
        // The original drops the base geom pointer; the call only validates the reference.
        ZGeomBuffer::m_Instance->GeomRefToBasePtr(rObject);
    }
}

// 0x0019dd64: ZActionArbiter::Reset (136 bytes)
void ZActionArbiter::Reset() {
    if (&m_rtActionInfos) {
        RefRun run;
        (&m_rtActionInfos)->RunInitNxtRef(&run);
        REF *pRef = (&m_rtActionInfos)->RunNxtRefPtr(&run);
        while (pRef) {
            SActionInfo *pActionInfo = reinterpret_cast<SActionInfo *>(pRef + 1);
            pActionInfo->reactEvent = pActionInfo->status = -1;
            pRef = (&m_rtActionInfos)->RunNxtRefPtr(&run);
        }
    }
    m_iMsgIdx = 0;
}

// 0x0019ddec: ZActionArbiter::ApproachCrimeScene (328 bytes)
int32 ZActionArbiter::ApproachCrimeScene(void *pArg) {
    CSI *pCSI = static_cast<CSI *>(pArg);
    int32 iResult = 0;
    if (&m_rtActionInfos) {
        RefRun run;
        (&m_rtActionInfos)->RunInitNxtRef(&run);
        REF *pRef = (&m_rtActionInfos)->RunNxtRefPtr(&run);
        while (pRef) {
            SActionInfo *pActionInfo = reinterpret_cast<SActionInfo *>(pRef + 1);
            if (pActionInfo->reactEvent == pCSI->reactEvent) {
                V3 v1;
                V3 v2;
                zmath::vset(v1, pCSI->x, pCSI->y, pCSI->z);
                zmath::vset(v2, pActionInfo->x, pActionInfo->y, pActionInfo->z);
                vsub(v1, v1, v2);
                vlen(v1);
            }
            if (*pRef == pCSI->rObject) {
                pActionInfo->reactEvent = pCSI->reactEvent;
                pActionInfo->x = pCSI->x;
                pActionInfo->y = pCSI->y;
                pActionInfo->z = pCSI->z;
                iResult = 1;
            }
            pRef = (&m_rtActionInfos)->RunNxtRefPtr(&run);
        }
    }
    return iResult;
}

// 0x0019df34: ZActionArbiter::QueueMessage (308 bytes)
bool ZActionArbiter::QueueMessage(SMessageInfo &mi) {
    V3 v1;
    float fNow = g_pSysInterface->FrameTime;
    v1[0] = mi.x;
    v1[1] = mi.y;
    v1[2] = mi.z;
    for (int32 i = 0; i < m_iMsgMaxIdx; i++) {
        if (m_psMessages[i].type != mi.type) {
            continue;
        }
        V3 v2;
        const float x = m_psMessages[i].x - v1[0];
        const float y = m_psMessages[i].y - v1[1];
        const float z = m_psMessages[i].z - v1[2];
        v2[0] = x;
        v2[1] = y;
        v2[2] = z;
        float dist = vlen(v2);
        if (dist * 0.01f < m_fGridSize) {
            if (fNow - m_psMessages[i].time < m_fMessageInterval) {
                return false;
            }
        }
    }
    return true;
}

// 0x0019e068: ZActionArbiter::ReportDisplayWarning (400 bytes)
void ZActionArbiter::ReportDisplayWarning(void *pArg) {
    SMS *pSMS = static_cast<SMS *>(pArg);
    SMessageInfo mi;
    mi.type = -1;
    mi.time = g_pSysInterface->FrameTime;
    mi.type = pSMS->type;
    mi.x = pSMS->x;
    mi.y = pSMS->y;
    mi.z = pSMS->z;
    if (!QueueMessage(mi)) {
        return;
    }
    if (!m_bEnableWarnDisplay) {
        return;
    }
    SMessageInfo *pMessage = &m_psMessages[m_iMsgIdx];
    *pMessage = mi;
    if (m_iMsgMaxIdx < 10) {
        m_iMsgMaxIdx++;
    }
    m_iMsgIdx = (m_iMsgIdx + 1) % 10;
    ZPlayer *pPlayer = g_pGameData->GetPlayer(0);
    if (pPlayer && pPlayer->IsDead()) {
        return;
    }
    CComRead readValue(g_pEngineData->GetSceneCom(), "rIngameBriefer");
    REF rValue = readValue;
    SendCommand(rValue, m_msgDisplayWarning, pSMS->msg);
}

// 0x0019e1f8: ZActionArbiter::Script_ReportDisplayInfo (400 bytes)
void ZActionArbiter::Script_ReportDisplayInfo(void *pArg) {
    SMS *pSMS = static_cast<SMS *>(pArg);
    SMessageInfo mi;
    mi.type = -1;
    mi.time = g_pSysInterface->FrameTime;
    mi.type = pSMS->type;
    mi.x = pSMS->x;
    mi.y = pSMS->y;
    mi.z = pSMS->z;
    if (!QueueMessage(mi)) {
        return;
    }
    if (!m_bEnableInfoDisplay) {
        return;
    }
    SMessageInfo *pMessage = &m_psMessages[m_iMsgIdx];
    *pMessage = mi;
    if (m_iMsgMaxIdx < 10) {
        m_iMsgMaxIdx++;
    }
    m_iMsgIdx = (m_iMsgIdx + 1) % 10;
    ZPlayer *pPlayer = g_pGameData->GetPlayer(0);
    if (pPlayer && pPlayer->IsDead()) {
        return;
    }
    CComRead readValue(g_pEngineData->GetSceneCom(), "rIngameBriefer");
    REF rValue = readValue;
    SendCommand(rValue, m_msgDisplayInfo, pSMS->msg);
}

// 0x0019e388: ZActionArbiter::ActorAlive (108 bytes)
bool ZActionArbiter::ActorAlive(ZGEOM *pGeom) {
    bool bAlive;
    if (!pGeom) {
        bAlive = false;
    } else if (!IsGeomType<ZActor>(pGeom)) {
        bAlive = false;
    } else {
        bAlive = static_cast<ZActor *>(pGeom)->GetActorState() != ZActor::ACTORSTATE_DEAD;
    }
    return bAlive;
}

// 0x0019e3f4: ZActionArbiter::GetClosestMemberFromDistance (352 bytes)
REF ZActionArbiter::GetClosestMemberFromDistance(REF rSource, float *fCurrentMinDist) {
    REF rClosest = 0;
    float fBestDist = 9.99999968e37f;
    ZGEOM *pSource = ZGEOM::RefToPtr(rSource);
    if (!pSource) {
        return 0;
    }
    V3 vSourcePos;
    vsetzero(vSourcePos);
    pSource->GetRootPoint(vSourcePos);
    V3 vMemberPos;
    if (m_pZList) {
        RefRun run;
        m_pZList->RunInitNxtRef(&run);
        REF rMember = m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rMember != rSource) {
                ZGEOM *pMember = ZGEOM::RefToPtr(rMember);
                vsetzero(vMemberPos);
                pMember->GetRootPoint(vMemberPos);
                float fDist = vdist(vSourcePos, vMemberPos);
                if (fDist < fBestDist && *fCurrentMinDist < fDist) {
                    fBestDist = fDist;
                    rClosest = rMember;
                }
            }
            rMember = m_pZList->RunNxtRef(&run);
        }
    }
    if (rClosest) {
        *fCurrentMinDist = fBestDist;
    }
    return rClosest;
}

// 0x0019e554: ZActionArbiter::BroadcastMessage (192 bytes)
void ZActionArbiter::BroadcastMessage(REF rThis, const char *szMessage) {
    ZMSG msg = g_pEngineData->RegisterZMsg(szMessage, 0, 0, 0);
    if (m_pZList) {
        RefRun run;
        m_pZList->RunInitNxtRef(&run);
        REF rReceiver = m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rReceiver != rThis) {
                SendCommand(rReceiver, msg, 0);
            }
            rReceiver = m_pZList->RunNxtRef(&run);
        }
    }
}

// 0x0019e614: ZActionArbiter::BroadcastMessagePos (248 bytes)
void ZActionArbiter::BroadcastMessagePos(REF rThis, const char *szMessage, float *vAlertPosition) {
    ZMSG msg = g_pEngineData->RegisterZMsg("ScriptEvent", 0, 0, 0);
    if (m_pZList) {
        RefRun run;
        m_pZList->RunInitNxtRef(&run);
        REF rReceiver = m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rReceiver != rThis) {
                SScriptEventPos eventData;
                eventData.szMessage = szMessage;
                v3copy(eventData.vPosition, vAlertPosition);
                SendCommand(rReceiver, msg, &eventData);
            }
            rReceiver = m_pZList->RunNxtRef(&run);
        }
    }
}

// 0x0019e70c: ZActionArbiter::BroadcastMessageRef (228 bytes)
void ZActionArbiter::BroadcastMessageRef(REF rThis, const char *szMessage, REF rMessageRef) {
    ZMSG msg = g_pEngineData->RegisterZMsg("ScriptEvent", 0, 0, 0);
    if (m_pZList) {
        RefRun run;
        m_pZList->RunInitNxtRef(&run);
        REF rReceiver = m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rReceiver != rThis) {
                SScriptEventRef eventData;
                eventData.szMessage = szMessage;
                eventData.rTarget = rMessageRef;
                SendCommand(rReceiver, msg, &eventData);
            }
            rReceiver = m_pZList->RunNxtRef(&run);
        }
    }
}

// 0x0019e7f0: ZActionArbiter::BroadcastMessageClosestN (196 bytes)
void ZActionArbiter::BroadcastMessageClosestN(REF rThis, const char *szMessage, int32 iNumberOfPersons) {
    ZMSG msg = g_pEngineData->RegisterZMsg("ScriptEvent", 0, 0, 0);
    float fCurrentMinDist = 0.0f;
    while (iNumberOfPersons > 0) {
        REF rReceiver = GetClosestMemberFromDistance(rThis, &fCurrentMinDist);
        if (!rReceiver) {
            break;
        }
        SScriptEventMessage eventData;
        eventData.szMessage = szMessage;
        SendCommand(rReceiver, msg, &eventData);
        iNumberOfPersons--;
    }
}

// 0x0019e8b4: ZActionArbiter::SetSharedRef (8 bytes)
void ZActionArbiter::SetSharedRef(REF rShared) {
    m_rSharedRef = rShared;
}

// 0x0019e8bc: ZActionArbiter::GetSharedRef (8 bytes)
REF ZActionArbiter::GetSharedRef() {
    return m_rSharedRef;
}

// 0x0019e8c4: ZActionArbiter::AddGeom (76 bytes)
void ZActionArbiter::AddGeom(REF rGeom) {
    ZLIST::AddGeom(rGeom);
    SActionInfo *pActionInfo = reinterpret_cast<SActionInfo *>(m_rtActionInfos.Add(rGeom));
    pActionInfo->reactEvent = pActionInfo->status = -1;
}

// 0x0019e910: ZActionArbiter::RemoveGeom (60 bytes)
void ZActionArbiter::RemoveGeom(REF rGeom) {
    ZLIST::RemoveGeom(rGeom);
    m_rtActionInfos.Remove(rGeom);
}

// 0x0019e94c: __static_initialization_and_destruction_0 (340 bytes)

// 0x0019eaa0: global constructors keyed to Link_ZActionArbiter (28 bytes)

// 0x0019eabc: global destructors keyed to Link_ZActionArbiter (28 bytes)

// 0x00443178: ZActionArbiter::GetProperties (12 bytes)
const ZPropertyInfo &ZActionArbiter::GetProperties() const {
    return Info;
}

// 0x00443184: ZActionArbiter::GetObjectId (12 bytes)
TypeID ZActionArbiter::GetObjectId() const {
    return m_Id;
}

// 0x00443190: ZActionArbiter::GetObjectIdAndMask (28 bytes)
void ZActionArbiter::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004431ac: ZActionArbiter::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZActionArbiter::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004431b8: ZGeomValidator<ZActionArbiter>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZActionArbiter>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004431cc: ZFactoryProducer<ZActionArbiter>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZActionArbiter>::Create(ZGEOMCLASSINFO &);

// 0x00443214: znew_placement<ZActionArbiter, char const*, ZBaseGeom*> (48 bytes)
template ZActionArbiter *znew_placement<ZActionArbiter, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

