#include "openblood/replaceable.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/explosioncontroller.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsextend/zitem.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/zhitman3actions.h"
#include "engine/system/sysinterface.h"
#include "engine/animation/animation.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/zstdlib/ccom.h"
#include "hitman3/background/humanflow.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "openblood/crt.h"
#include "engine/ScriptInterfaces/audioevent.h"

ZMessageResolver CExplosionController::m_msgProjectileHit("ProjectileHit");
V3 CExplosionController::m_vExplosionCenter = { 0.0f, 0.0f, 0.0f };

ZMessageResolver CExplosionController::m_msgHM3ExplodeBomb("HM3ExplodeBomb");
ZMessageResolver CExplosionController::m_msgExplodeBomb("ExplodeBomb");
ZMessageResolver CExplosionController::m_msgNotifyShotActivate("MSG_NOTIFYZSHOTACTIVATEGEOM");
ZROUTCLASSINFO ZGEOM_ExplosionController_ClassInfo("ZGEOM_ExplosionController", sizeof(CExplosionController), 0,
    "ExplosionController", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CExplosionController> CExplosionController_Producer(
    "ZGEOM_ExplosionController", ZGEOM_ExplosionController_ClassInfo);
ZFactoryProducer<CExplosionController> CExplosionController_Producer2(
    "ExplosionController", ZGEOM_ExplosionController_ClassInfo);

// 0x00301780: CExplosionController::CExplosionController (88 bytes)
CExplosionController::CExplosionController() : m_rAfterEffectGeomsToActivate(2, 0), m_rAfterEffectGeomsToInactivate(2, 0) {
    m_bExploded = false;
    m_bExploding = false;
}

// 0x003017d8: CExplosionController::~CExplosionController (80 bytes)
CExplosionController::~CExplosionController() {}

// 0x00301888: CExplosionController::Init (8 bytes)
void CExplosionController::Init() {}

// 0x00301890: CExplosionController::Init2 (36 bytes)
void CExplosionController::Init2() {
    Reset();
}

// 0x003018b4: CExplosionController::Command (296 bytes)
int32 CExplosionController::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgProjectileHit) {
        if (!m_bExploded) {
            ZHM3Damage *pDamage = static_cast<ZHM3Damage *>(pData);
            if (pDamage->m_eDamageType == EXPLOSIVE) {
                float fDamage = pDamage->m_fBaseDamage;
                m_fHitPoints -= fDamage;
            } else {
                m_fHitPoints -= CalcCausedDamage(&pDamage->HitInfo);
            }
            if (m_fHitPoints <= 0.0f) {
                bool bShooterControlChanged = false;
                ZGEOM *pShooter = ZGEOM::RefToPtr(pDamage->HitInfo.rWeaponOwner);
                if (pShooter && !(pShooter->m_pBaseGeom->m_lControl & COLIMASK_Background)) {
                    pShooter->m_pBaseGeom->SetControl(COLIMASK_Background, 0);
                    bShooterControlChanged = true;
                }
                Explode();
                if (pShooter && bShooterControlChanged) {
                    pShooter->m_pBaseGeom->SetControl(0, COLIMASK_Background);
                }
                m_bExploded = true;
            }
        }
    } else if (m_msgDirectActivationMessage == Msg && !m_bExploded) {
        Explode();
        m_bExploded = true;
    }
    return 0;
}

// 0x003019dc: CExplosionController::CalcCausedDamage (192 bytes)
float CExplosionController::CalcCausedDamage(SHitInfo *pHitInfo) {
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(pHitInfo->rWeapon));
    ZGEOM *pWeaponOwner = ZGEOM::RefToPtr(pHitInfo->rWeaponOwner);
    V3 vWeaponOwner;
    V3 vExplosion;
    vset(vWeaponOwner, 0.0f, 0.0f, 0.0f);
    vset(vExplosion, 0.0f, 0.0f, 0.0f);
    pWeaponOwner->GetRootPoint(vWeaponOwner);
    m_pBaseGeom->GetRootPoint(vExplosion);
    ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(pWeapon->GetItemTemplate());
    return pTemplate->CalcDamage(pWeapon, vdist(vWeaponOwner, vExplosion));
}

// 0x00301a9c: CExplosionController::FrameUpdate (36 bytes)
void CExplosionController::FrameUpdate() {
    if (m_bExploding) {
        UpdateExplosion();
    }
}

// 0x00301ac0: QSortCompareFunc2 (316 bytes)
int QSortCompareFunc2(const void *elem1, const void *elem2) {
    V3 explosionCenter;
    V3 firstCenter;
    V3 secondCenter;
    vcopy(explosionCenter, CExplosionController::m_vExplosionCenter);
    ZBaseGeom *firstGeom = *static_cast<ZBaseGeom *const *>(elem1);
    ZBaseGeom *secondGeom = *static_cast<ZBaseGeom *const *>(elem2);
    vcopy(firstCenter, firstGeom->m_vCen);
    firstGeom->GetRootPoint(firstCenter);
    vcopy(secondCenter, secondGeom->m_vCen);
    secondGeom->GetRootPoint(secondCenter);
    vsub(firstCenter, firstCenter, explosionCenter);
    vsub(secondCenter, secondCenter, explosionCenter);
    float firstDistance = vlen(firstCenter);
    float secondDistance = vlen(secondCenter);
    if (firstDistance < secondDistance) {
        return -1;
    }
    if (firstDistance > secondDistance) {
        return 1;
    }
    return 0;
}

// 0x00301bfc: CExplosionController::Explode (1268 bytes)
OBM_FN void CExplosionController::Explode() {
    M33 m0;
    V3 p0;
    V3 s0;
    ZBaseGeom *pTargets[30];
    int32 iNumberOfTargets;
    int32 j;
    REF rCrowd;
    float fMaxRange;
    if (GetHM3GameData()->GetLevelControl()) {
        GetHM3GameData()->GetLevelControl()->OnObjectExplode(m_pBaseGeom);
    }
    ActivateFrameUpdate(false);
    if (ZGEOM::RefToPtr(m_rExplodedGeom)) {
        ZGEOM::RefToPtr(m_rExplodedGeom)->MakeActive();
    }
    m_bExploding = true;
    fMaxRange = m_fMaxRange;
    m_iTargetCheck = 0;
    m_pBaseGeom->GetRootTM(m0, p0);
    mreset(m0);
    p0[1] += fMaxRange / 5.0f;
    zmath::vset(s0, fMaxRange, fMaxRange / 2.0f + fMaxRange / 5.0f, fMaxRange);
    iNumberOfTargets = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(pTargets, pTargets + 30,
        GT_StdObjs, m0, p0, s0, COLIMASK_Background, false, true, true);
    m_iNumberOfTargets = 0;
    for (j = 0; j < iNumberOfTargets; j++) {
        if (pTargets[j] && (IsGeomType<ZIKLNKOBJ>(pTargets[j]) || pTargets[j]->m_pExtraGeom->FindEvent("ExplosionController"))) {
            m_pTargets[m_iNumberOfTargets++] = pTargets[j];
        }
    }
    rCrowd = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
    if (rCrowd) {
        static_cast<ZHFlow *>(ZGEOM::RefToPtr(rCrowd))->ExplodeBomb(p0, 500.0f);
    }
    vcopy(m_vExplosionCenter, m_pBaseGeom->m_pBaseGeom->m_vCen);
    m_pBaseGeom->GetRootPoint(m_vExplosionCenter);
    qsort(m_pTargets, m_iNumberOfTargets, sizeof(m_pTargets[0]), QSortCompareFunc2);
    g_pEngineData->RegisterZMsg("MSG_NOTIFYDUPLICATEGEOM", 0, 0, 0);
    ZROOM *InnerRoomList[32];
    uint32 lNrInnerRooms;
    uint32 i;
    lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(InnerRoomList,
        &InnerRoomList[32], m0, p0, s0, false);
    if (g_pSysInterface->m_pSoundDll && lNrInnerRooms) {
        M33 mTemp;
        V3 vTemp;
        mcpy(mTemp, m0);
        vcopy(vTemp, p0);
        InnerRoomList[0]->GetLocalMatPos(mTemp, vTemp);
        InnerRoomList[0]->AddSound3d(mTemp, vTemp, 0, eAudioEvent_EXPLOSION, 0, 0);
    }
    for (i = 0; i < lNrInnerRooms; i++) {
        REFTAB *pReftab = 0;
        m_pBaseGeom->SendCommand(InnerRoomList[i],
            g_pEngineData->RegisterZMsg("GetRoomShatterList", 0, 0, 0), &pReftab);
        if (pReftab) {
            RefRun RRun;
            pReftab->RunInitNxtRef(&RRun);
            REF rRef = pReftab->RunNxtRef(&RRun);
            for (; RRun._RunPtr; rRef = pReftab->RunNxtRef(&RRun)) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
                if (pGeom) {
                    if (m_iNumberOfTargets >= 30) {
                        break;
                    }
                    V3 p1;
                    vcopy(p1, pGeom->m_pBaseGeom->m_vCen);
                    pGeom->GetRootPoint(p1);
                    if (vdist(p0, p1) > fMaxRange) {
                        continue;
                    }
                    m_pTargets[m_iNumberOfTargets++] = pGeom->m_pBaseGeom;
                }
            }
        }
    }
    ActivateEffect();
}

// 0x003020f0: CExplosionController::ActivateEffect (152 bytes)
void CExplosionController::ActivateEffect() {
    M33 mRoot;
    V3 vPos;
    m_pBaseGeom->m_pBaseGeom->GetOwnerRoom();
    m_pBaseGeom->GetRootTM(mRoot, vPos);
    ZGEOM *pEffectGroup = ZGEOM::RefToPtr(m_rEffectGroup);
    ZGEOM *pEffect = pEffectGroup->DuplicateInit(g_pEngineData->m_pRoot, mRoot, vPos, 0, false);
    pEffect->MakeDynamic(true);
    pEffect->SetAutoRoomAssign(true);
}

// 0x00302188: CExplosionController::UpdateExplosion (1060 bytes)
void CExplosionController::UpdateExplosion() {
    M33 mBomb;
    V3 vBomb;
    ZROOM *InnerRoomListBomb[4];
    uint32 lNrInnerRooms;
    uint32 i;
    m_pBaseGeom->GetRootTM(mBomb, vBomb);
    lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(&InnerRoomListBomb[0],
        &InnerRoomListBomb[4], mBomb, vBomb, m_pBaseGeom->m_pBaseGeom->Size(), false);
    for (i = 0; i < 3; i++) {
        if (m_iTargetCheck >= m_iNumberOfTargets) {
            ExplosionCleanup();
            return;
        }
        {
            bool bTargetHit = false;
            COLI coli;
            ZGEOM *pGeom = m_pTargets[m_iTargetCheck]->m_pExtraGeom;
            ZROOM *pTargetCurrentRoom = pGeom->m_pBaseGeom->GetOwnerRoom();
            for (uint32 i = 0; i < lNrInnerRooms; i++) {
                if (pTargetCurrentRoom == InnerRoomListBomb[i]) {
                    bTargetHit = true;
                    break;
                }
            }
            V3 p0;
            vcopy(coli.lp, m_pBaseGeom->m_pBaseGeom->m_vCen);
            m_pBaseGeom->GetRootPoint(coli.lp);
            if (IsGeomType<ZIKLNKOBJ>(m_pTargets[m_iTargetCheck])) {
                ZIKLNKOBJ *pActor = static_cast<ZIKLNKOBJ *>(m_pTargets[m_iTargetCheck]->m_pExtraGeom);
                pActor->GetIKBonePos(pActor->PelvisBoneIndex(), p0);
                pActor->GetRootPoint(p0);
            } else {
                vcopy(p0, m_pTargets[m_iTargetCheck]->m_vCen);
                m_pTargets[m_iTargetCheck]->GetRootPoint(p0);
            }
            vsub(coli.ln, p0, coli.lp);
            if (!bTargetHit) {
                vsetlen(coli.ln, vlen(coli.ln) + 10.0f);
                uint32 iColiBits = m_pBaseGeom->m_pBaseGeom->m_lControl & COLIMASK_Background;
                m_pBaseGeom->m_pBaseGeom->SetControl(0, iColiBits);
                bool bHit = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background, GEOMCLASS_StdObj, false, true);
                m_pBaseGeom->m_pBaseGeom->SetControl(iColiBits, 0);
                if (bHit) {
                    ZGEOM *pShotGeom = ZGEOM::RefToPtr(coli.ColiRef);
                    if (coli.ColiRef == m_pTargets[m_iTargetCheck]->m_pExtraGeom->GetRef()) {
                        bTargetHit = true;
                    }
                }
            } else {
                coli.ColiRef = pGeom->GetRef();
                vadd(coli.cp, coli.lp, coli.ln);
            }
            if (bTargetHit) {
                if (IsGeomType<ZIKLNKOBJ>(m_pTargets[m_iTargetCheck])
                    || m_pTargets[m_iTargetCheck]->m_pExtraGeom->FindEvent("ExplosionController")) {
                    ApplyDamage(&coli);
                }
            }
            m_iTargetCheck++;
        }
    }
}

// 0x003025ac: CExplosionController::ApplyDamage (220 bytes)
void CExplosionController::ApplyDamage(COLI *pColi) {
    V3 vDelta;
    vsub(vDelta, pColi->lp, pColi->cp);
    float fMaxDamageRange = m_fMaxDamageRange;
    float fMaxRange = m_fMaxRange;
    float fMaxDamage = m_fMaxDamage;
    float fDistance = vlen(vDelta);
    float fDamage;
    if (fDistance < fMaxDamageRange) {
        fDamage = fMaxDamage;
    } else if (fDistance < fMaxRange) {
        fDamage = fMaxDamage * (1.0f - (fDistance - fMaxDamageRange) / (fMaxRange - fMaxDamageRange));
    } else {
        return;
    }
    ProjectileHitEvent(fDamage, pColi);
}

// 0x00302688: CExplosionController::ProjectileHitEvent (536 bytes)
void CExplosionController::ProjectileHitEvent(float fDamage, COLI *pColi) {
    ZHM3Damage Damage;
    Damage.m_eDamageType = EXPLOSIVE;
    Damage.m_fBaseDamage = fDamage;
    Damage.HitInfo.pColi = pColi;
    Damage.HitInfo.rWeapon = m_pBaseGeom->GetRef();
    Damage.HitInfo.rWeaponOwner = m_pBaseGeom->GetRef();
    ZGEOM *pGeom = ZGEOM::RefToPtr(pColi->ColiRef);
    if (pGeom && IsGeomType<ZIKLNKOBJ>(pGeom)) {
        ZIKLNKOBJ *pActor = static_cast<ZIKLNKOBJ *>(pGeom);
        V3 p0;
        int32 i = static_cast<int32>(g_pSysInterface->FRand(0, 0) * 5.0f);
        switch (i) {
        case 0:
            pActor->GetIKBonePos(pActor->HeadBoneIndex(), p0);
            break;
        case 1:
            pActor->GetIKBonePos(pActor->GetBoneNrFromId(Animation::RForeTwist0), p0);
            break;
        case 2:
            pActor->GetIKBonePos(pActor->GetBoneNrFromId(Animation::LForeTwist1), p0);
            break;
        case 3:
            pActor->GetIKBonePos(pActor->GetBoneNrFromId(Animation::LToe), p0);
            break;
        case 4:
            pActor->GetIKBonePos(pActor->GetBoneNrFromId(Animation::RToe), p0);
            break;
        }
        pActor->GetRootPoint(p0);
        vcopy(Damage.HitInfo.pColi->cp, p0);
    }
    m_pBaseGeom->SendCommand(pColi->ColiRef, m_msgProjectileHit, &Damage);
}

// 0x003028a0: CExplosionController::ExplosionCleanup (368 bytes)
void CExplosionController::ExplosionCleanup() {
    m_iNumberOfTargets = 0;
    m_bExploding = false;
    m_pBaseGeom->MakeInactive();
    DeactivateFrameUpdate();
    RefRun inactivateRun;
    if (&m_rAfterEffectGeomsToInactivate) {
        (&m_rAfterEffectGeomsToInactivate)->RunInitNxtRef(&inactivateRun);
        REF rGeom = (&m_rAfterEffectGeomsToInactivate)->RunNxtRef(&inactivateRun);
        while (inactivateRun._RunPtr) {
            if (ZGEOM::RefToPtr(rGeom)) {
                ZGEOM::RefToPtr(rGeom)->MakeInactive();
            }
            rGeom = (&m_rAfterEffectGeomsToInactivate)->RunNxtRef(&inactivateRun);
        }
    }
    RefRun activateRun;
    if (&m_rAfterEffectGeomsToActivate) {
        (&m_rAfterEffectGeomsToActivate)->RunInitNxtRef(&activateRun);
        REF rGeom = (&m_rAfterEffectGeomsToActivate)->RunNxtRef(&activateRun);
        while (activateRun._RunPtr) {
            if (ZGEOM::RefToPtr(rGeom)) {
                ZGEOM::RefToPtr(rGeom)->MakeActive();
            }
            rGeom = (&m_rAfterEffectGeomsToActivate)->RunNxtRef(&activateRun);
        }
    }
}

// 0x00302a10: CExplosionController::Reset (396 bytes)
void CExplosionController::Reset() {
    if (ZGEOM::RefToPtr(m_rExplodedGeom)) {
        ZGEOM::RefToPtr(m_rExplodedGeom)->MakeInactive();
    }
    RefRun activateRun;
    if (&m_rAfterEffectGeomsToActivate) {
        (&m_rAfterEffectGeomsToActivate)->RunInitNxtRef(&activateRun);
        REF rGeom = (&m_rAfterEffectGeomsToActivate)->RunNxtRef(&activateRun);
        while (activateRun._RunPtr) {
            if (ZGEOM::RefToPtr(rGeom)) {
                ZGEOM::RefToPtr(rGeom)->MakeInactive();
            }
            rGeom = (&m_rAfterEffectGeomsToActivate)->RunNxtRef(&activateRun);
        }
    }
    RefRun inactivateRun;
    if (&m_rAfterEffectGeomsToInactivate) {
        (&m_rAfterEffectGeomsToInactivate)->RunInitNxtRef(&inactivateRun);
        REF rGeom = (&m_rAfterEffectGeomsToInactivate)->RunNxtRef(&inactivateRun);
        while (inactivateRun._RunPtr) {
            if (ZGEOM::RefToPtr(rGeom)) {
                ZGEOM::RefToPtr(rGeom)->MakeActive();
            }
            rGeom = (&m_rAfterEffectGeomsToInactivate)->RunNxtRef(&inactivateRun);
        }
    }
    m_pBaseGeom->MakeDynamic(true);
    DeactivateFrameUpdate();
    m_bExploded = false;
}

// 0x00302b9c: __static_initialization_and_destruction_0 (936 bytes)

// 0x00302f44: global constructors keyed to CExplosionController::m_msgProjectileHit (28 bytes)

// 0x00302f60: global destructors keyed to CExplosionController::m_msgProjectileHit (28 bytes)

// 0x00460a9c: CExplosionController::GetProperties (12 bytes)
const ZPropertyInfo &CExplosionController::GetProperties() const {
    return Info;
}

// 0x00460aa8: ZFactoryProducer<CExplosionController>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CExplosionController>::Create(ZROUTCLASSINFO &);

