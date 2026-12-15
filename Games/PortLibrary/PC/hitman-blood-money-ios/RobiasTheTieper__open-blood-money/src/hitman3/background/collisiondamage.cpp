#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/globals/globals.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsextend/zactor.h"
#include "hitman3/background/collisiondamage.h"

ZROUTCLASSINFO ZGEOM_CollisionDamage_ClassInfo("ZGEOM_CollisionDamage", sizeof(ZCollisionDamage), 0,
    "CollisionDamage", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZCollisionDamage> ZCollisionDamage_Producer("ZGEOM_CollisionDamage", ZGEOM_CollisionDamage_ClassInfo);
ZFactoryProducer<ZCollisionDamage> ZCollisionDamage_Producer2("CollisionDamage", ZGEOM_CollisionDamage_ClassInfo);
ZMessageResolver ZCollisionDamage::m_msgStart("Activate");
ZMessageResolver ZCollisionDamage::m_msgStop("Deactivate");

// 0x002d367c: ZCollisionDamage::Init (8 bytes)
void ZCollisionDamage::Init() {}

// 0x002d3684: ZCollisionDamage::Init2 (76 bytes)
void ZCollisionDamage::Init2() {
    if (!m_bStartActivated) {
        DeactivateFrameUpdate();
    }
    FillV3(m_vLastFramePos, 0.0f);
    m_pBaseGeom->GetRootPoint(m_vLastFramePos);
}

// 0x002d36d0: ZCollisionDamage::FrameUpdate (372 bytes)
void ZCollisionDamage::FrameUpdate() {
    M33 m0;
    V3 p0;
    V3 s0;
    ZLNKWHANDS *pVictims[64];
    mreset(m0);
    FillV3(p0, 0.0f);
    GetBaseGeom()->GetCen(p0);
    GetBaseGeom()->GetRootMatPos(m0, p0);
    GetBaseGeom()->GetSize(s0);
    uint32 iNumTargets = ZLNKWHANDS::GetListOfLWHObjectsWithinBox(pVictims, pVictims + 64, m0, p0, s0);
    uint32 nActorsAvailable = 8;
    for (uint32 a = 0; a < iNumTargets && nActorsAvailable != 0; a++) {
        if (IsGeomType<ZActor>(pVictims[a]) && static_cast<ZActor *>(pVictims[a])->GetActorState() == ZActor::ACTORSTATE_DEAD)
            continue;
        uint32 iBodyPart = pVictims[a]->CheckBoxCollision(m0, p0, s0);
        if (iBodyPart) {
            nActorsAvailable--;
            SendDamageMessage(pVictims[a], iBodyPart);
        }
    }
    FillV3(m_vLastFramePos, 0.0f);
    GetBaseGeom()->GetRootPoint(m_vLastFramePos);
}

// 0x002d3844: ZCollisionDamage::SendDamageMessage (484 bytes)
bool ZCollisionDamage::SendDamageMessage(ZGEOM *pGeom, uint32 iBodyPart) {
    float fDamage = m_fBaseDamage;
    if (m_fSpeedDamage > 0.0f) {
        V3 vDiff;
        FillV3(vDiff, 0.0f);
        GetBaseGeom()->GetRootPoint(vDiff);
        vsub(vDiff, m_vLastFramePos);
        float len2 = vlen2(vDiff);
        if (len2 > 0.0001f) {
            fDamage += m_fSpeedDamage * vlen(vDiff);
        } else {
            return false;
        }
    }
    if (fDamage <= 0.0f) {
        return false;
    }
    ZHM3Damage hm3Damage;
    hm3Damage.SetDamageType(LARGEBLUNT);
    hm3Damage.m_BodyPart = iBodyPart;
    hm3Damage.SetBaseDamage(fDamage);
    ZHM3Actor *pActor = geom_cast<ZHM3Actor>(pGeom);
    if (pActor && pActor->GetHitpoints() <= fDamage) {
        GetHM3GameData()->GetLevelControl()->IncAccidentKills(pActor, false);
    }
    ZMSG msg = g_pEngineData->RegisterZMsg("ProjectileHit", 0, 0, 0);
    GetBaseGeom()->SendCommand(pGeom, msg, &hm3Damage);
    return true;
}

// 0x002d3a28: ZCollisionDamage::Command (88 bytes)
int32 ZCollisionDamage::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgStart) {
        ActivateFrameUpdate(false);
    } else if (Msg == m_msgStop) {
        DeactivateFrameUpdate();
    }
    return 0;
}

// 0x002d3a80: __static_initialization_and_destruction_0 (776 bytes)

// 0x002d3d88: global constructors keyed to ZGEOM_CollisionDamage_ClassInfo (28 bytes)

// 0x002d3da4: global destructors keyed to ZGEOM_CollisionDamage_ClassInfo (28 bytes)

// 0x0045d570: ZCollisionDamage::~ZCollisionDamage (36 bytes)
ZCollisionDamage::~ZCollisionDamage() {}

// 0x0045d5d4: ZCollisionDamage::GetProperties (12 bytes)
const ZPropertyInfo &ZCollisionDamage::GetProperties() const {
    return Info;
}

// 0x0045d5e0: ZCollisionDamage::GetEventPriority (8 bytes)
EEventPriority ZCollisionDamage::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0045d5e8: ZFactoryProducer<ZCollisionDamage>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZCollisionDamage>::Create(ZROUTCLASSINFO &);

