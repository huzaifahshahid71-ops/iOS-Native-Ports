#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/interestpoint.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/pathfinder4/tracker.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "hitman3/characters/hm3actor.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/perception.h"
#include "engine/geomsextend/zactor.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZGEOM_InterestPoint_ClassInfo("ZGEOM_InterestPoint", sizeof(ZInterestPoint), 0,
    "InterestPoint", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZInterestPoint> ZInterestPoint_Producer("ZGEOM_InterestPoint", ZGEOM_InterestPoint_ClassInfo);
ZFactoryProducer<ZInterestPoint> ZInterestPoint_Producer2("InterestPoint", ZGEOM_InterestPoint_ClassInfo);
ZMessageResolver ZInterestPoint::s_msgDeactivate("DeactivateInterestPoint");
ZMessageResolver ZInterestPoint::s_msgActivate("Activate");
uint32 ZInterestPoint::s_iNumberOfInstances;

// 0x002e71f4: ZInterestPoint::CopyData (24 bytes)
void ZInterestPoint::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(uint32));
}

// 0x002e720c: ZInterestPoint::LoadInit (172 bytes)
void ZInterestPoint::LoadInit() {
    m_bIsAttachedToActor = IsGeomType<ZActor>(m_pBaseGeom);
    if (IsGeomType<ZGEOM>(m_pBaseGeom)) {
        m_rBaseThis = m_pBaseGeom->GetRef();
    } else {
        m_rBaseThis = 0;
    }
    UpdateMapLocation();
    m_iIndex = s_iNumberOfInstances++;
}

// 0x002e72b8: ZInterestPoint::Init (20 bytes)
void ZInterestPoint::Init() {
    LoadInit();
}

// 0x002e72cc: ZInterestPoint::UpdateMapLocation (156 bytes)
void ZInterestPoint::UpdateMapLocation() {
    if (m_bIsAttachedToActor) {
        m_MapLocation = static_cast<ZActor *>(m_pBaseGeom)->m_Entity.GetLocation();
    } else {
        m_pBaseGeom->GetWorldPosition(m_vPos);
        g_pEngineData->m_pPathfinder4Data->MapLocation(m_vPos, m_MapLocation);
    }
}

// 0x002e7368: ZInterestPoint::FrameUpdate (1248 bytes)
void ZInterestPoint::FrameUpdate() {
    if (m_bRunning == False)
        return;

    if ((g_pSysInterface->m_lFrameCount + m_iIndex) % m_iEveryNthFrame == 0) {
        V3 v0;
        m_pBaseGeom->GetWorldPosition(v0);
        if (30.0f < vdist(v0, m_vPos)) {
            UpdateMapLocation();
        }
    }

    if (m_fTriggerProbability < 1.0f) {
        if (m_fTriggerProbability < g_pSysInterface->FRand(0, 0))
            return;
    }

    if ((g_pSysInterface->m_lFrameCount + m_iIndex) % m_iEveryNthFrame != 0)
        return;

    ZEntityTracker::ZResult results[16];
    uint32 iActorType = g_pEngineData->m_pEntityTracker->ActorType();
    uint32 num = g_pEngineData->m_pEntityTracker->GetClosest(m_MapLocation, results, 16, m_fRadius, iActorType);
    for (uint32 i = 0; i < num; i++) {
        ZEntity *pEntity = results[i].pNode;
        if (pEntity->m_Type != iActorType)
            continue;
        if (results[i].fDistance < m_fRadius) {
            ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEntity->m_Data);
            v3 pos;
            pos.x = m_vPos[0];
            pos.y = m_vPos[1];
            pos.z = m_vPos[2];
            switch (m_iType) {
            case FOOD:
                if (90.0f < pActor->GetNeed(eNeed_FOOD)) {
                    SendPerceptionCommand(pActor, ePerceptionType_InterestPoint_Food, results[i].fDistance, pos, m_rBaseThis, m_eInterestlevel, 0, g_pSysInterface->FrameTime, ePerceptionInfo_NONE);
                    pActor->SetNeed(eNeed_FOOD, 0.0f);
                }
                break;
            case DRINK:
                if (90.0f < pActor->GetNeed(eNeed_DRINK)) {
                    SendPerceptionCommand(pActor, ePerceptionType_InterestPoint_Drink, results[i].fDistance, pos, m_rBaseThis, m_eInterestlevel, 0, g_pSysInterface->FrameTime, ePerceptionInfo_NONE);
                    pActor->SetNeed(eNeed_DRINK, 0.0f);
                }
                break;
            case TOILET:
                if (90.0f < pActor->GetNeed(eNeed_TOILET)) {
                    SendPerceptionCommand(pActor, ePerceptionType_InterestPoint_Toilet, results[i].fDistance, pos, m_rBaseThis, m_eInterestlevel, 0, g_pSysInterface->FrameTime, ePerceptionInfo_NONE);
                    pActor->SetNeed(eNeed_TOILET, 0.0f);
                }
                break;
            case INTERESTING:
                if (90.0f < pActor->GetNeed(eNeed_INTEREST)) {
                    SendPerceptionCommand(pActor, ePerceptionType_InterestPoint, results[i].fDistance, pos, m_rBaseThis, m_eInterestlevel, 0, g_pSysInterface->FrameTime, ePerceptionInfo_NONE);
                    pActor->SetNeed(eNeed_INTEREST, 0.0f);
                }
                break;
            }
        }
    }
}

// 0x002e7848: ZInterestPoint::Command (56 bytes)
int32 ZInterestPoint::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgActivate) {
        m_bRunning = True;
    } else if (Msg == s_msgDeactivate) {
        m_bRunning = False;
    }
    return 0;
}

// 0x002e7880: __static_initialization_and_destruction_0 (776 bytes)

// 0x002e7b88: global constructors keyed to ZGEOM_InterestPoint_ClassInfo (28 bytes)

// 0x002e7ba4: global destructors keyed to ZGEOM_InterestPoint_ClassInfo (28 bytes)

// 0x0045ea28: ZInterestPoint::GetProperties (12 bytes)
const ZPropertyInfo &ZInterestPoint::GetProperties() const {
    return Info;
}

// 0x0045ea34: ZInterestPoint::~ZInterestPoint (36 bytes)
ZInterestPoint::~ZInterestPoint() {}

// 0x0045ea98: ZFactoryProducer<ZInterestPoint>::Create (136 bytes)
template ZBaseConRout *ZFactoryProducer<ZInterestPoint>::Create(ZROUTCLASSINFO &);

