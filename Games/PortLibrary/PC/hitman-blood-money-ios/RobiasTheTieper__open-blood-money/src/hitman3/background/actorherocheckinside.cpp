#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/actorherocheckinside.h"
#include "engine/pathfinder4/tracker.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zcubegrid.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/zstdlib/zmath.h"

ZROUTCLASSINFO ZGEOM_ActorHeroCheckInside_ClassInfo("ZGEOM_ActorHeroCheckInside", sizeof(ZActorHeroCheckInside), 0,
    "ActorHeroCheckInside", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZActorHeroCheckInside> ZActorHeroCheckInside_Producer(
    "ZGEOM_ActorHeroCheckInside", ZGEOM_ActorHeroCheckInside_ClassInfo);
ZFactoryProducer<ZActorHeroCheckInside> ZActorHeroCheckInside_Producer2(
    "ActorHeroCheckInside", ZGEOM_ActorHeroCheckInside_ClassInfo);

// 0x002f5f10: ZActorHeroCheckInside::ZActorHeroCheckInside (76 bytes)
ZActorHeroCheckInside::ZActorHeroCheckInside() {
    m_rReceiver = 0;
}

// 0x002f5f5c: ZActorHeroCheckInside::PostLoad (68 bytes)
bool ZActorHeroCheckInside::PostLoad(ISerializerStream &stream) {
    bool bResult = ZEventBase::PostLoad(stream);
    Init();
    return bResult;
}

// 0x002f5fa0: ZActorHeroCheckInside::Init (152 bytes)
void ZActorHeroCheckInside::Init() {
    m_fCheckDist = vlen(m_pBaseGeom->m_pBaseGeom->m_vSize) + 200.0f;
    V3 position;
    m_pBaseGeom->GetWorldPosition(position);
    g_pEngineData->m_pPathfinder4Data->MapLocation(position, m_MapLocation);
    m_iActorType = g_pEngineData->m_pEntityTracker->ActorType();
    m_iHitmanType = g_pEngineData->m_pEntityTracker->HeroType();
    m_iNumberOfResults = 0;
    m_iCurrentCheckIndex = 0;
}

// 0x002f6038: ZActorHeroCheckInside::Command (48 bytes)
int32 ZActorHeroCheckInside::Command(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_ActorHeroCheckInsideReactivate) {
        ActivateFrameUpdate(false);
    }
    return 0;
}

// 0x002f6068: ZActorHeroCheckInside::FrameUpdate (108 bytes)
void ZActorHeroCheckInside::FrameUpdate() {
    if (m_iCurrentCheckIndex >= m_iNumberOfResults) {
        m_iNumberOfResults = g_pEngineData->m_pEntityTracker->GetClosest(m_MapLocation, m_aResults, 32, m_fCheckDist, -1);
        m_iCurrentCheckIndex = 0;
    } else {
        CheckNearbyActors();
    }
}

// 0x002f60d4: ZActorHeroCheckInside::IsInside (180 bytes)
bool ZActorHeroCheckInside::IsInside(ZGEOM *pGeom) {
    V3 vLocalPos;
    pGeom->GetCen(vLocalPos);
    pGeom->GetRootPoint(vLocalPos);
    m_pBaseGeom->GetLocalPoint(vLocalPos);
    if (IsGeomType<ZCubeGrid>(m_pBaseGeom)) {
        return static_cast<ZCubeGrid *>(m_pBaseGeom)->IsLocalPointInside(vLocalPos);
    }
    return m_pBaseGeom->CheckPointInside(vLocalPos, -10.0f);
}

// 0x002f6188: ZActorHeroCheckInside::CheckNearbyActors (216 bytes)
void ZActorHeroCheckInside::CheckNearbyActors() {
    for (uint32 index = m_iCurrentCheckIndex; index < m_iNumberOfResults; ++index) {
        PF4::ZMetaNode *node = m_aResults[index].pNode;
        ++m_iCurrentCheckIndex;
        if (node->m_Type == m_iActorType || node->m_Type == m_iHitmanType) {
            ZGEOM *actor = static_cast<ZGEOM *>(node->m_Data);
            if (IsInside(actor)) {
                DeactivateFrameUpdate();
                ZGEOM *receiver = ZGEOM::RefToPtr(m_rReceiver);
                REF actorRef = actor->GetRef();
                receiver->SendCommand(ZMSG_ActorHeroCheckInsideEnter, &actorRef, 0);
            }
            return;
        }
    }
}

// 0x002f6260: __static_initialization_and_destruction_0 (616 bytes)

// 0x002f64c8: global constructors keyed to ZGEOM_ActorHeroCheckInside_ClassInfo (28 bytes)

// 0x002f64e4: global destructors keyed to ZGEOM_ActorHeroCheckInside_ClassInfo (28 bytes)

// 0x0045f738: ZActorHeroCheckInside::~ZActorHeroCheckInside (36 bytes)
ZActorHeroCheckInside::~ZActorHeroCheckInside() {}

// 0x0045f79c: ZActorHeroCheckInside::GetProperties (12 bytes)
const ZPropertyInfo &ZActorHeroCheckInside::GetProperties() const {
    return Info;
}

// 0x0045f7a8: ZFactoryProducer<ZActorHeroCheckInside>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZActorHeroCheckInside>::Create(ZROUTCLASSINFO &);

