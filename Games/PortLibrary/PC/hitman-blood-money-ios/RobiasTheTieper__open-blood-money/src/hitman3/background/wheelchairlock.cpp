#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/wheelchairlock.h"
#include "engine/animation/animation.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgeom.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/boids/boid.h"
#include "engine/boids/clients/human.h"

ZROUTCLASSINFO ZGEOM_WheelChairLock_ClassInfo("ZGEOM_WheelChairLock", sizeof(ZWheelChairLock), 0,
    "WheelChairLock", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZWheelChairLock> ZWheelChairLock_Producer("ZGEOM_WheelChairLock", ZGEOM_WheelChairLock_ClassInfo);
ZFactoryProducer<ZWheelChairLock> ZWheelChairLock_Producer2("WheelChairLock", ZGEOM_WheelChairLock_ClassInfo);

// 0x002f9390: ZWheelChairLock::ZWheelChairLock (52 bytes)
ZWheelChairLock::ZWheelChairLock() : m_rActor(0) {}

// 0x002f93c4: ZWheelChairLock::Init (100 bytes)
void ZWheelChairLock::Init() {
    m_pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rActor));
    Animation::BoneID boneId = static_cast<Animation::BoneID>(g_pEngineData->m_AnimationManager->m_BoneNames.GetId("rocking", Animation::eBoneIdNA));
    m_iBoneId = boneId;
    m_pActor->flags.bits.m_bRelayShootIntoGroundCB = true;
}

// 0x002f9428: ZWheelChairLock::Command (48 bytes)
int32 ZWheelChairLock::Command(ZMSG Msg, void *pData) {
    if (Msg == MSG_StopFrameUpdate) {
        DeactivateFrameUpdate();
    }
    return 0;
}

// 0x002f9458: ZWheelChairLock::SetWheelChairOrientation (248 bytes)
void ZWheelChairLock::SetWheelChairOrientation() {
    V3 p1;
    V3 p2;
    V3 p3;
    V3 n;
    M33 m;
    V3 pos;

    GetHM3GameData()->GetLevelControl()->GetShootIntoGroundData(p1, p2, p3, n);
    m_pActor->Parent()->GetRootTM(m, pos);

    m[3] = n[0];
    m[4] = n[1];
    m[5] = n[2];
    vcross(&m[6], &m[3], &m[0]);
    vcross(&m[0], &m[6], &m[3]);
    vnorm(&m[6]);
    vnorm(&m[0]);
    m_pActor->Parent()->SetRootTM(m, pos);
}

// 0x002f9550: ZWheelChairLock::FrameUpdate (328 bytes)
void ZWheelChairLock::FrameUpdate() {
    Animation::Model *pModel = m_pActor->GetAnimationModel();
    if (!pModel || !pModel->m_BoneIdToIndexLookup)
        return;

    if (m_pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE)
        SetWheelChairOrientation();

    V3 pos;
    M33 m;
    uint16 iBoneIndex = pModel->m_BoneIdToIndexLookup[m_iBoneId];
    const ZBone *pBone = &m_pActor->m_pBoneModify->GetBones(m_pActor)[iBoneIndex];
    vcopy(pos, pBone->_Pos);
    mcpy(m, pBone->_Mat);
    m_pActor->GetRootMatPos(m, pos);

    static_cast<ZActor *>(m_pBaseGeom)->SetActorRootTM(m, pos);
    ZVector3f &tracker = static_cast<ZActor *>(m_pBaseGeom)->GetBoid()->m_Tracker;
    ZVector3f trackerPos(pos[0], pos[1], pos[2]);
    tracker = trackerPos;
    if (m_pActor->IsOnStairs()) {
        V3 p;
        m_pActor->OnPushed(p, true, false);
    }
}

// 0x002f9698: __static_initialization_and_destruction_0 (616 bytes)

// 0x002f9900: global constructors keyed to ZGEOM_WheelChairLock_ClassInfo (28 bytes)

// 0x002f991c: global destructors keyed to ZGEOM_WheelChairLock_ClassInfo (28 bytes)

// 0x0045fbac: ZWheelChairLock::~ZWheelChairLock (36 bytes)
ZWheelChairLock::~ZWheelChairLock() {}

// 0x0045fc10: ZWheelChairLock::GetProperties (12 bytes)
const ZPropertyInfo &ZWheelChairLock::GetProperties() const {
    return Info;
}

// 0x0045fc1c: ZFactoryProducer<ZWheelChairLock>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZWheelChairLock>::Create(ZROUTCLASSINFO &);

