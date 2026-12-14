#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/waterbox.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/rigidbody.h"
#include "engine/geomsbase/zlist.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levelcontrolm02.h"
#include "hitman3/background/M02_JacuzziShooter.h"
#include "openblood/crt.h"

template <> ZBoxPrimitive *geom_cast<ZBoxPrimitive>(ZGEOM *pObj);
template <> ZBoxPrimitive *ref_cast<ZBoxPrimitive>(REF ref);

ZROUTCLASSINFO ZGEOM_M02_JacuzziShooter_ClassInfo("ZGEOM_M02_JacuzziShooter", sizeof(ZM02_JacuzziShooter), 0,
    "M02_JacuzziShooter", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
static bool m_bUpdateActors = false;

ZFactoryProducer<ZM02_JacuzziShooter> ZM02_JacuzziShooter_Producer(
    "ZGEOM_M02_JacuzziShooter", ZGEOM_M02_JacuzziShooter_ClassInfo);
ZFactoryProducer<ZM02_JacuzziShooter> ZM02_JacuzziShooter_Producer2(
    "M02_JacuzziShooter", ZGEOM_M02_JacuzziShooter_ClassInfo);
ZMessageResolver ZM02_JacuzziShooter::s_msgProjectileHit("ProjectileHit");
ZMessageResolver ZM02_JacuzziShooter::s_msgExplosionSplash("ExplosionSplash");

// 0x002f9fc0: ZM02_JacuzziShooter::ZM02_JacuzziShooter (96 bytes)
ZM02_JacuzziShooter::ZM02_JacuzziShooter() : m_rtActorsToRagdoll(1, 0), m_rtWaterGeoms(2, 0) {
    m_fTimeRemaining = 0;
    m_bUpdateActors = false;
    m_bWaterboxRemoved = false;
}

// 0x002fa020: ZM02_JacuzziShooter::PostLoad (132 bytes)
bool ZM02_JacuzziShooter::PostLoad(ISerializerStream &stream) {
    ZEventBase::PostLoad(stream);
    bool bLoading = !stream.IsSaving();
    if (bLoading && m_bWaterboxRemoved) {
        ZHM3LevelControlM02 *pLevelControl =
            static_cast<ZHM3LevelControlM02 *>(GetHM3GameData()->GetLevelControl());
        REF rWaterBox = 0;
        if (pLevelControl)
            rWaterBox = pLevelControl->m_rJacuzziWaterBox;
        if (rWaterBox)
            ZWaterBoxManager::Instance().Remove(rWaterBox);
    }
    return true;
}

// 0x002fa0a4: ZM02_JacuzziShooter::PerformJacuzziShot (576 bytes)
void ZM02_JacuzziShooter::PerformJacuzziShot() {
    static_cast<ZHM3LevelControlM02 *>(GetHM3GameData()->GetLevelControl())
        ->Command(g_pEngineData->RegisterZMsg("M02_JacuzziCrash", 0, 0, 0), 0);

    V3 vCenterPos;
    m_pBaseGeom->GetCen(vCenterPos);
    m_pBaseGeom->GetRootPoint(vCenterPos);

    ZHM3LevelControlM02 *pLevelControl =
        static_cast<ZHM3LevelControlM02 *>(GetHM3GameData()->GetLevelControl());
    REF rWaterBox = pLevelControl ? pLevelControl->m_rJacuzziWaterBox : 0;
    if (rWaterBox) {
        ZWaterBoxManager::Instance().Remove(rWaterBox);
        m_bWaterboxRemoved = true;
    }

    ZLIST *pList = g_pGameData->GetTrackLinkObjectList();
    if (pList) {
        if (pList->m_pZList) {
            RefRun RRun;
            pList->m_pZList->RunInitNxtRef(&RRun);
            REF rActor = pList->m_pZList->RunNxtRef(&RRun);
            for (;;) {
                if (!RRun._RunPtr)
                    break;
                ZHM3Actor *pActor = ref_cast<ZHM3Actor>(rActor);
                if (pActor && stristr(pActor->Parent()->Name(), "GovenorSon_01")) {
                    CheckKillActor(pActor, vCenterPos);
                    break;
                }
                rActor = pList->m_pZList->RunNxtRef(&RRun);
            }
        }

        if (pList->m_pZList) {
            RefRun RRun;
            pList->m_pZList->RunInitNxtRef(&RRun);
            REF rActor = pList->m_pZList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZHM3Actor *pActor = ref_cast<ZHM3Actor>(rActor);
                if (pActor && !stristr(pActor->Parent()->Name(), "GovenorSon_01"))
                    CheckKillActor(pActor, vCenterPos);
                rActor = pList->m_pZList->RunNxtRef(&RRun);
            }
        }
    }
}

// 0x002fa2e4: ZM02_JacuzziShooter::CheckKillActor (736 bytes)
void ZM02_JacuzziShooter::CheckKillActor(ZHM3Actor *pActor, const float (&vCenterPos)[3]) {
    V3 pos;
    ZBoxPrimitive *pBox = ref_cast<ZBoxPrimitive>(m_rBox);
    vset(pos, 0.0f, 0.0f, 0.0f);
    pActor->GetRootPoint(pos);
    pBox->GetLocalPoint(pos);
    if (!pBox->CheckPointInside(pos, 0.0f))
        return;

    V3 vActor;
    M33 m;
    if (!pActor->GetIKBoneMatPos(pActor->PelvisBoneIndex(), m, vActor))
        pActor->GetFocusMatPos(m, vActor);
    pActor->GetRootPoint(vActor);

    pActor->flags.bits.m_bLeaveBloodTrail = false;
    GetHM3GameData()->GetLevelControl()->IncAccidentKills(pActor, false);
    pActor->Die();
    if (pActor->ActivateRagdoll(true, true, false)) {
        V3 v0;
        vsub(v0, vCenterPos, vActor);
        pActor->HitRagdoll(vActor, v0, 1.0f);
    } else {
        V3 vActorToCenter;
        vsub(vActorToCenter, vCenterPos, vActor);
        V3 vUp = { 0.0f, 1.0f, 0.0f };
        M33 mActorToCenter;
        V3 vNewActorPos;
        createmat(mActorToCenter, vActorToCenter, vUp);
        vaddscalar(vNewActorPos, vActor, vActorToCenter, 0.5f);
        pActor->SetShootIntoGround(false);
        pActor->RemovePath(ZActor::PATH_CANCELED, ZActor::eREQUEST, false);
        pActor->StopAllAnims(false);
        Animation::Header *pDeathAnim = pActor->GetAnimHeaderFromVariation(ZHM3Actor::m_pDieOnSpot);
        pActor->SetBoneFrameBlend(pDeathAnim, static_cast<float>(pDeathAnim->m_Frames - 2), 0.0f, true, ANIMCON_NoBlend);
        m_bUpdateActors = true;
        m_fTimeRemaining = 0.1f;
        m_rtActorsToRagdoll.Add(pActor->GetRef());
    }
}

// 0x002fa5c4: ZM02_JacuzziShooter::FrameUpdate (444 bytes)
void ZM02_JacuzziShooter::FrameUpdate() {
    if (m_bUpdateActors) {
        if (m_rtActorsToRagdoll.Count() == 0) {
            Remove();
            return;
        }
        m_fTimeRemaining -= g_pSysInterface->m_fActualTimeDelta;
        if (m_fTimeRemaining <= 0) {
            RefRun RRun;
            if (&m_rtActorsToRagdoll) {
                (&m_rtActorsToRagdoll)->RunInitNxtRef(&RRun);
                REF rActor = (&m_rtActorsToRagdoll)->RunNxtRef(&RRun);
                if (RRun._RunPtr) {
                    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
                    SRigidBodyVelocity sVelocity;
                    pActor->Parent()->GetRootTM(sVelocity.m_mOldMat, sVelocity.m_vOldPos);
                    mcpy(sVelocity.m_mMat, sVelocity.m_mOldMat);
                    V3 vDown = { 0.0f, -50.0f, 0.0f };
                    v3copy(sVelocity.m_vPos, sVelocity.m_vOldPos);
                    vadd(sVelocity.m_vPos, vDown);
                    pActor->ActivateRigidBody(&sVelocity);
                    (&m_rtActorsToRagdoll)->RunDelRef(&RRun);
                }
            }
        }
    } else {
        if (m_fTimeRemaining != 0) {
            m_fTimeRemaining -= g_pSysInterface->DeltaFrameTime;
            if (m_fTimeRemaining <= 0) {
                m_fTimeRemaining = 0;
                PerformJacuzziShot();
            }
        }
    }
}

// 0x002fa780: ZM02_JacuzziShooter::Command (116 bytes)
int32 ZM02_JacuzziShooter::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgProjectileHit || Msg == s_msgExplosionSplash) {
        m_pBaseGeom->Hide(true);
        m_fTimeRemaining = 0.5f;
    }
    return 0;
}

// 0x002fa7f4: ZM02_JacuzziShooter::CopyData (24 bytes)
void ZM02_JacuzziShooter::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(m_fTimeRemaining));
}

// 0x002fa80c: __static_initialization_and_destruction_0 (776 bytes)

// 0x002fab14: global constructors keyed to ZGEOM_M02_JacuzziShooter_ClassInfo (28 bytes)

// 0x002fab30: global destructors keyed to ZGEOM_M02_JacuzziShooter_ClassInfo (28 bytes)

// 0x0045fd44: ref_cast<ZBoxPrimitive> (32 bytes)
template <> ZBoxPrimitive *ref_cast<ZBoxPrimitive>(REF ref) {
    return geom_cast<ZBoxPrimitive>(ZGEOM::RefToPtr(ref));
}

// 0x0045fd64: geom_cast<ZBoxPrimitive> (88 bytes)
template <> ZBoxPrimitive *geom_cast<ZBoxPrimitive>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZBoxPrimitive>(pObj)) {
        return static_cast<ZBoxPrimitive *>(pObj);
    }
    return 0;
}

// 0x0045fdbc: ZM02_JacuzziShooter::~ZM02_JacuzziShooter (80 bytes)
ZM02_JacuzziShooter::~ZM02_JacuzziShooter() {}

// 0x0045fe6c: ZM02_JacuzziShooter::GetProperties (12 bytes)
const ZPropertyInfo &ZM02_JacuzziShooter::GetProperties() const {
    return Info;
}

// 0x0045fe78: ZM02_JacuzziShooter::GetEventPriority (8 bytes)
EEventPriority ZM02_JacuzziShooter::GetEventPriority() const {
    return PRIORITY_High;
}

// 0x0045fe80: ZFactoryProducer<ZM02_JacuzziShooter>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZM02_JacuzziShooter>::Create(ZROUTCLASSINFO &);

