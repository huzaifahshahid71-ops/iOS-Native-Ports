#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/FormationController.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/shared/v3copy.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/pathfinder4/pf4interface.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/geomsextend/zactor.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZGEOM_CFormationController_ClassInfo("ZGEOM_CFormationController", sizeof(CFormationController), 0,
    "CFormationController", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CFormationController> CFormationController_Producer(
    "ZGEOM_CFormationController", ZGEOM_CFormationController_ClassInfo);
ZFactoryProducer<CFormationController> CFormationController_Producer2(
    "CFormationController", ZGEOM_CFormationController_ClassInfo);

// 0x002f6500: CFormationController::CFormationController (112 bytes)
CFormationController::CFormationController() {
    m_pPositions = 0;
    m_Formation = eArrow;
    m_bFormationInitialized = false;
    m_bStartToMoveSent = false;
    m_Followers.m_lNrEntries = 0;
}

// 0x002f6570: CFormationController::~CFormationController (84 bytes)
CFormationController::~CFormationController() {
    delete[] m_pPositions;
}

// 0x002f6628: CFormationController::GetFollowers (12 bytes)
void CFormationController::GetFollowers(REFTAB32 &followers) {
    ZDebugBreak();
}

// 0x002f6634: CFormationController::SetFollowers (292 bytes)
void CFormationController::SetFollowers(const REFTAB32 &followers) {
    if (&followers) {
        RefRun RRun;
        followers.RunInitNxtRef(&RRun);
        for (REF rActor = followers.RunNxtRef(&RRun); RRun._RunPtr; rActor = followers.RunNxtRef(&RRun)) {
            sFollower follower;
            follower.rActor = rActor;
            vreset(follower.vRelPos);
            vreset(follower.vNextPos);
            follower.lastUpdateTime = 0;
            follower.bPosFixed = false;
            follower.bIsOnFormation = false;
            m_Followers.Add(follower);
        }
    }
}

// 0x002f6758: CFormationController::PostLoad (28 bytes)
// The controller has no post-load work of its own; the event base restores the
// serialized state. The explicit qualification matches the direct call to
// ZEventBase::PostLoad at 0x0017481c rather than a virtual dispatch.
bool CFormationController::PostLoad(ISerializerStream &stream) {
    return ZEventBase::PostLoad(stream);
}

// 0x002f6774: CFormationController::PostSave (8 bytes)
void CFormationController::PostSave(ISerializerStream &stream) {}

// 0x002f677c: CFormationController::Init (20 bytes)
void CFormationController::Init() {
    InitPositions();
}

// 0x002f6790: CFormationController::Init2 (20 bytes)
void CFormationController::Init2() {
    DeactivateFrameUpdate();
}

// 0x002f67a4: CFormationController::PostInit (8 bytes)
void CFormationController::PostInit() {}

// 0x002f67ac: CFormationController::Command (332 bytes)
int32 CFormationController::Command(ZMSG Msg, void *pData) {
    if (Msg == MSG_FormationStop) {
        m_bFormationInitialized = false;
        m_bStartToMoveSent = false;
        for (int32 i = 0; i < static_cast<int32>(m_Followers.Count()); i++) {
            m_Followers[i].bIsOnFormation = false;
            break;
        }
        DeactivateFrameUpdate();
        return 0;
    }
    if (Msg == ZMSG_Activate) {
        m_bFormationInitialized = false;
        m_bStartToMoveSent = false;
        for (int32 i = 0; i < static_cast<int32>(m_Followers.Count()); i++) {
            m_Followers[i].bIsOnFormation = false;
            break;
        }
        ActivateFrameUpdate(false);
        return 0;
    }
    if (Msg == MSG_FollowerJoinFormation) {
        REF rSender = *static_cast<REF *>(pData);
        for (int32 i = 0; i < static_cast<int32>(m_Followers.Count()); i++) {
            if (m_Followers[i].rActor == rSender) {
                m_Followers[i].bIsOnFormation = true;
                break;
            }
        }
        return 0;
    }
    if (Msg == MSG_UpdateFollowerPositions) {
        for (int32 i = 0; i < static_cast<int32>(m_Followers.Count()); i++) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(m_Followers[i].rActor);
            pGeom->SendCommand(static_cast<ZMSG>(MSG_UpdateFollowerPositions), 0, 0);
        }
    }
    return 0;
}

// 0x002f68f8: CFormationController::FrameUpdate (260 bytes)
void CFormationController::FrameUpdate() {
    if (!m_bFormationInitialized) {
        InitFormation();
        UpdateFollowersPosition(true);
        for (int32 i = 0; i < static_cast<int32>(m_Followers.Count()); i++) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(m_Followers.m_Array[i].rActor);
            if (pGeom) {
                pGeom->SendCommand(static_cast<ZMSG>(MSG_StandFormation), 0, 0);
            }
        }
        m_bFormationInitialized = true;
    } else {
        UpdateFollowersPosition(false);
    }
    if (!m_bStartToMoveSent) {
        if (!m_bWaitForReadyFormation || IsFormationReady()) {
            m_pBaseGeom->SendCommand(static_cast<ZMSG>(MSG_StartToMove), 0, 0);
            m_bStartToMoveSent = true;
        }
    }
}

// 0x002f69fc: CFormationController::InitPositions (352 bytes)
void CFormationController::InitPositions() {
    m_pPositions = new sPositions[m_Followers.m_lNrEntries];
    if (m_Formation == eColumn) {
        for (int i = 0; i < static_cast<int>(m_Followers.m_lNrEntries); i++) {
            m_pPositions[i].y = m_pPositions[i].x = 0.0f;
            m_pPositions[i].z = (i + 1) * m_fDeltaZ;
        }
    } else {
        int row = 2;
        for (int i = 0; i < static_cast<int>(m_Followers.m_lNrEntries); i++) {
            if (i == 0) {
                m_pPositions[i].y = m_pPositions[i].x = 0.0f;
                m_pPositions[i].z = m_fDeltaZ;
            } else {
                m_pPositions[i].y = 0.0f;
                if (i % 2 != 0) {
                    m_pPositions[i].z = row * m_fDeltaZ;
                    m_pPositions[i].x = m_fDeltaX;
                } else {
                    m_pPositions[i].z = row * m_fDeltaZ;
                    m_pPositions[i].x = -m_fDeltaX;
                    row++;
                }
            }
            if (m_Formation == eInveseArrow) {
                m_pPositions[i].z = -m_pPositions[i].z;
            }
        }
    }
}

// 0x002f6b5c: CFormationController::GetClosestFollowerToPoint (360 bytes)
sFollower *CFormationController::GetClosestFollowerToPoint(float x, float y, float z, bool bIgnoreFixedPosition) {
    V3 vPos;
    vPos[0] = x;
    vPos[1] = y;
    vPos[2] = z;
    sFollower *pRet = 0;
    float fBestDist = 1.0e38f;
    m_pBaseGeom->GetRootPoint(vPos);
    for (int32 i = 0; i < static_cast<int32>(m_Followers.Count()); i++) {
        sFollower *pFollower = &m_Followers[i];
        if (!bIgnoreFixedPosition && pFollower->bPosFixed) {
            continue;
        }
        ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(pFollower->rActor));
        if (pActor->GetActorState() != ZActor::ACTORSTATE_AWAKE) {
            continue;
        }
        V3 vActorPos;
        vreset(vActorPos);
        pActor->GetRootPoint(vActorPos);
        vsub(vActorPos, vPos);
        if (vlen(vActorPos) < fBestDist) {
            pRet = pFollower;
            fBestDist = vlen(vActorPos);
        }
    }
    return pRet;
}

// 0x002f6cc4: CFormationController::InitFormation (168 bytes)
void CFormationController::InitFormation() {
    for (int32 i = 0; i < static_cast<int32>(m_Followers.Count()); i++) {
        sFollower *pFollower = GetClosestFollowerToPoint(
            m_pPositions[i].x, m_pPositions[i].y, m_pPositions[i].z, false);
        if (pFollower) {
            pFollower->bPosFixed = true;
            SetV3(pFollower->vRelPos, m_pPositions[i].x, m_pPositions[i].y, m_pPositions[i].z);
        }
    }
}

// 0x002f6d6c: CFormationController::CalcNewPosStraightLine (468 bytes)
void CFormationController::CalcNewPosStraightLine(sFollower *pFollower) {
    PF4::ZInterface *pf = g_pEngineData->m_pPathfinder4Data;
    V3 v0, v1, v2;
    V2 vEnd;
    ZHM3Actor *pLead = static_cast<ZHM3Actor *>(m_pBaseGeom);
    vreset(v1);
    pLead->GetRootPoint(v1);
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(pFollower->rActor));
    pActor->GetPosOnPath(m_pBaseGeom->GetRef(), -vlen(pFollower->vRelPos), v0);
    vEnd[0] = v0[0];
    vEnd[1] = v0[2];
    vsub(v2, v0, v1);
    float fMaxDist = vlen(v2);
    V3 vHitLine[2];
    V3 vEvadePoint;
    bool bHit = false;
    float fDist = pf->FindWallIntersection(pLead->m_Entity.GetLocation(), vEnd, fMaxDist, vHitLine, vEvadePoint, bHit, 0, 0, 0);
    if (bHit) {
        vsub(v0, v0, v1);
        vnorm(v0);
        vscalar(v0, fDist);
        vadd(v0, v1, v0);
    }
    vcopy(pFollower->vNextPos, v0);
}

// 0x002f6f40: CFormationController::CalcNewPosOffsetLine (668 bytes)
void CFormationController::CalcNewPosOffsetLine(sFollower *pFollower) {
    V3 v0, v1, v2, v3, vUp;
    V2 vEnd;
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    vreset(v3);
    PF4::ZInterface *pf = g_pEngineData->m_pPathfinder4Data;
    ZHM3Actor *pLead = static_cast<ZHM3Actor *>(m_pBaseGeom);
    pLead->GetRootPoint(v3);
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(pFollower->rActor));
    float f1 = -pFollower->vRelPos[2];
    float f2 = f1 + 10.0f;
    pActor->GetPosOnPath(m_pBaseGeom->GetRef(), f1, v1);
    pActor->GetPosOnPath(m_pBaseGeom->GetRef(), f2, v2);
    vsub(v2, v1, v2);
    vcross(v2, v2, vUp);
    vnorm(v2);
    vscalar(v2, pFollower->vRelPos[0]);
    vadd(v0, v1, v2);
    vEnd[0] = v0[0];
    vEnd[1] = v0[2];
    vsub(v2, v0, v3);
    float fMaxDist = vlen(v2);
    V3 vHitLine[2];
    V3 vEvadePoint;
    bool bHit = false;
    float fDist = pf->FindWallIntersection(pLead->m_Entity.GetLocation(), vEnd, fMaxDist, vHitLine, vEvadePoint, bHit, 0, 0, 0);
    if (bHit) {
        vsub(v0, v0, v3);
        vnorm(v0);
        vscalar(v0, fDist);
        vadd(v0, v3, v0);
    }
    vcopy(pFollower->vNextPos, v0);
}

// 0x002f71dc: CFormationController::UpdateFormation (44 bytes)
void CFormationController::UpdateFormation(sFollower *pFollower) {
    if (pFollower->vRelPos[0] == 0.0f) {
        CalcNewPosStraightLine(pFollower);
    } else {
        CalcNewPosOffsetLine(pFollower);
    }
}

// 0x002f7208: CFormationController::UpdateFollowersPosition (416 bytes)
void CFormationController::UpdateFollowersPosition(bool bForceUpdate) {
    for (int32 i = 0; i < static_cast<int32>(m_Followers.Count()); i++) {
        ZGEOM *pTarget = ZGEOM::RefToPtr(m_Followers[i].rActor);
        bool bForceTmp = bForceUpdate;
        if (!bForceUpdate) {
            V3 v0;
            vreset(v0);
            pTarget->GetRootPoint(v0);
            if (vdist(v0, m_Followers[i].vNextPos) <= 16.0f) {
                bForceTmp = true;
            }
        }
        if (m_Followers[i].lastUpdateTime + 1 < g_pSysInterface->FrameTime || bForceTmp) {
            UpdateFormation(&m_Followers[i]);
            m_Followers[i].lastUpdateTime = g_pSysInterface->FrameTime;
            zmsg_updateposition message;
            message.x = m_Followers[i].vNextPos[0];
            message.y = m_Followers[i].vNextPos[1];
            message.z = m_Followers[i].vNextPos[2];
            pTarget->SendCommand(static_cast<ZMSG>(MSG_UpdatePosition), &message, 0);
        }
    }
}

// 0x002f73a8: CFormationController::IsFormationReady (156 bytes)
bool CFormationController::IsFormationReady() {
    bool bReady = true;
    for (int32 i = 0; i < static_cast<int32>(m_Followers.Count()); i++) {
        sFollower *pFollower = &m_Followers[i];
        ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(pFollower->rActor));
        if (pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE && !pFollower->bIsOnFormation) {
            bReady = false;
        }
    }
    return bReady;
}

// 0x002f7444: __static_initialization_and_destruction_0 (616 bytes)

// 0x002f76ac: global constructors keyed to ZGEOM_CFormationController_ClassInfo (28 bytes)

// 0x002f76c8: global destructors keyed to ZGEOM_CFormationController_ClassInfo (28 bytes)

// 0x0045f804: CFormationController::GetProperties (12 bytes)
const ZPropertyInfo &CFormationController::GetProperties() const {
    return Info;
}

// 0x0045f810: ZFactoryProducer<CFormationController>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CFormationController>::Create(ZROUTCLASSINFO &);

