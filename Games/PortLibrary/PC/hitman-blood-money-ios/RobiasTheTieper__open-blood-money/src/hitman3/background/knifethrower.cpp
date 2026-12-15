#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/crt.h"
#include "hitman3/background/knifethrower.h"
#include "hitman3/background/humanflow.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sqrt.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsextend/zitem.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/fysix/rigidbody.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/eventsbase/coli.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/collision/old/zcollisionboxold.h"
#include "engine/system/sysinterface.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "openblood/refcast.h"
#include "engine/system/minmaxoperator.h"

template <> ZGEOM *ref_cast<ZGEOM>(REF ref);

ZROUTCLASSINFO ZGEOM_KnifeThrower_ClassInfo("ZGEOM_KnifeThrower", sizeof(ZKnifeThrower), 0,
    "KnifeThrower", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZKnifeThrower> ZKnifeThrower_Producer("ZGEOM_KnifeThrower", ZGEOM_KnifeThrower_ClassInfo);
ZFactoryProducer<ZKnifeThrower> ZKnifeThrower_Producer2("KnifeThrower", ZGEOM_KnifeThrower_ClassInfo);

// 0x002d88bc: ZKnifeThrower::Init (200 bytes)
void ZKnifeThrower::Init() {
    m_fMoveStep = 0.0f;
    if (IsGeomType<ZItem>(m_pBaseGeom))
        static_cast<ZItem *>(m_pBaseGeom)->EnablePickup(false);
    m_iSpinAxis = 6;
    REF rCrowd = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
    if (rCrowd)
        m_pCrowd = static_cast<ZSTDOBJ *>(ZGEOM::RefToPtr(rCrowd));
    else
        m_pCrowd = 0;
}

// 0x002d8984: ZKnifeThrower::CopyData (24 bytes)
void ZKnifeThrower::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(uint32));
}

// 0x002d899c: ZKnifeThrower::CreatePanicInCrowd (48 bytes)
void ZKnifeThrower::CreatePanicInCrowd(float *vPos, float fRadius) {
    if (m_pCrowd) {
        static_cast<ZHFlow *>(m_pCrowd)->AddPanicSource(vPos, fRadius);
    }
}

// 0x002d89cc: ZKnifeThrower::FrameUpdate (3972 bytes)
void ZKnifeThrower::FrameUpdate() {
    ZGEOM &This = *m_pBaseGeom;
    V3 vLastFramePos;
    V3 vPos;
    float dist;
    float alt;
    M33 mMat;
    M33 mRot;
    ZGEOM *pOwner;
    int32 iColiBitsOwner;
    int32 iColiBitsSelf;
    bool bColided;
    ZGEOM *pHit;

    vreset(vLastFramePos);
    This.GetRootPoint(vLastFramePos);

    m_fMoveStep += g_pSysInterface->DeltaFrameTime / 0.16666667f;
    dist = m_fMoveStep * fast_cos(m_fMoveAngle) * 500.0f;
    alt = m_fMoveStep * fast_sin(m_fMoveAngle) * 500.0f - m_fMoveStep * m_fMoveStep * 4.905f;
    vscalar(vPos, m_vDirection, dist);
    vadd(vPos, vPos, m_vStartPos);
    vPos[1] += alt * 20.0f;
    This.SetWorldPosition(vPos);

    This.GetMat(mMat);
    mrotaxis(-30.0f, mMat[m_iSpinAxis], mMat[m_iSpinAxis + 1], mMat[m_iSpinAxis + 2], mRot);
    mmmul(mMat, mRot);
    vnorm(&mMat[6]);
    vnorm(&mMat[3]);
    vnorm(mMat);
    This.SetMatSimple(mMat);

    COLI coli;
    COLI coli2;
    v3copy(coli.lp, vLastFramePos);
    vsub(coli.ln, vPos, vLastFramePos);
    pOwner = ref_cast<ZGEOM>(m_rOwner);
    iColiBitsOwner = pOwner->Control() & (COLIMASK_Background | COLIMASK_Shot | COLIMASK_NoWalk);
    iColiBitsSelf = This.Control() & (COLIMASK_Background | COLIMASK_Shot | COLIMASK_NoWalk);
    pOwner->m_pBaseGeom->SetControl(0, iColiBitsOwner);
    This.m_pBaseGeom->SetControl(0, iColiBitsSelf);
    if (m_pCrowd) {
        v3copy(coli2.lp, coli.lp);
        v3copy(coli2.ln, coli.ln);
        coli2.t = 1.0f;
        coli2.m_bBothSides = true;
    }
    bColided = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot | COLIMASK_NoWalk, -1, true, true);
    pOwner->m_pBaseGeom->SetControl(iColiBitsOwner, 0);
    This.m_pBaseGeom->SetControl(iColiBitsSelf, 0);
    pHit = 0;
    if (bColided) {
        pHit = ZGEOM::RefToPtr(coli.ColiRef);
        if (pHit && IsGeomType<ZLNKOBJ>(pHit)) {
            ZHM3Damage dam;
            float fDam = 2.5f;
            V3 vColiPoint;
            if (IsGeomType<ZHM3ItemWeapon>(m_pBaseGeom)) {
                if (static_cast<ZHM3ItemWeapon *>(m_pBaseGeom)->GetHM3WeaponTemplate())
                    fDam = static_cast<ZHM3ItemWeapon *>(m_pBaseGeom)->GetHM3WeaponTemplate()->GetDamageMultiplier() * fDam;
            }
            v3copy(vColiPoint, coli.cp);
            dam.SetBaseDamage(fDam);
            dam.SetHitLocNorm(vColiPoint, coli.ln);
            dam.SetWeaponOwner(GetHM3GameData()->m_rHitman);
            dam.SetDamageType(PROJECTILE);
            dam.SetWeaponRef(m_pBaseGeom->GetRef());
            pHit->SendCommand(g_pEngineData->RegisterZMsg("ProjectileHit", 0, 0, 0), &dam, 0);
            if (m_pCrowd) {
                V3 v0;
                vreset(v0);
                pHit->GetRootPoint(v0);
                v0[0] = coli.cp[0];
                v0[2] = coli.cp[2];
                CreatePanicInCrowd(v0, 200.0f);
            }
        }
    } else if (m_pCrowd) {
        if (m_pCrowd->ChkLineColi(&coli2, true)) {
            V3 v0;
            vreset(v0);
            GetHM3GameData()->GetHitman()->GetRootPoint(v0);
            coli2.cp[1] = v0[1];
            CreatePanicInCrowd(coli2.cp, 200.0f);
            Remove();
            if (IsGeomType<ZHM3ItemWeapon>(m_pBaseGeom)) {
                EHM3ItemType eItemType = ZHM3ItemTool::GetHM3Type(static_cast<ZItem *>(m_pBaseGeom));
                if (eItemType == eHM3CCHammer || eItemType == eHM3CCScrewdriver01 || eItemType == eHM3CC_Hammer_Used_01 || eItemType == eHM3CC_Screwdriver_Used_01) {
                    ZGEOM *pThis = &This;
                    ZHM3ItemWeapon *pBloodyWeapon = static_cast<ZHM3ItemWeapon *>(pThis)->GetBloodyVersionOfWeapon();
                    if (pBloodyWeapon) {
                        static_cast<ZItem *>(pThis)->SetState(IS_HIDE, 0);
                        pThis = pBloodyWeapon;
                        ZGROUP *pOwner = pThis->GetOwner(true);
                        static_cast<ZItem *>(pThis)->SetState(IS_SHOW, 0);
                        static_cast<ZItem *>(pThis)->SetState(IS_NORMAL, 0);
                        static_cast<ZItem *>(pThis)->SetItemOwner(0, pOwner, false, true);
                        pThis->SetWorldPosition(v0);
                        pThis->SetMatSimple(mMat);
                    }
                    AddRigidBody(pThis);
                    static_cast<ZItem *>(pThis)->EnablePickup(true);
                    return;
                }
            }
            m_pBaseGeom->MakeInactive();
            return;
        }
    }
    if (bColided && pHit) {
        V3 v0;
        char szDebugText[128];
        vsub(v0, vLastFramePos, coli.cp);
        vnorm(v0);
        vscalar(v0, 10.0f);
        vadd(v0, v0, coli.cp);
        This.SetWorldPosition(v0);
        Remove();
        if (IsGeomType<ZHM3Actor>(pHit)) {
            EHM3ItemType eItemType = ZHM3ItemTool::GetHM3Type(static_cast<ZItem *>(m_pBaseGeom));
            if (IsGeomType<ZHM3ItemWeapon>(m_pBaseGeom) && ZHM3ItemTool::GetItemCategory(eItemType) == KNIFE) {
                ZHM3ItemWeapon *pKnife = static_cast<ZHM3ItemWeapon *>(m_pBaseGeom);
                ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pHit);
                V3 vColiPoint;
                v3copy(vColiPoint, coli.cp);
                pHit->GetLocalPoint(vColiPoint);
                int32 boneNr = pActor->GetBoneFromPoint(vColiPoint);
                const SBoneDefinition *pBoneDefinition = pActor->GetBoneDefinitions();
                uint8 boneId = pBoneDefinition[boneNr].Id;
                if (pActor->GetHitpoints() <= 0.0f) {
                    M33 BoneMat;
                    V3 BonePos;
                    M33 KnifeMat;
                    V3 KnifePos;
                    V3 vImpactAxis;
                    V3 vUpAxis;
                    pActor->GetBoneMatPos(BoneMat, BonePos, boneId);
                    v3copy(KnifePos, coli.cp);
                    v3copy(vImpactAxis, coli.ln);
                    vnorm(vImpactAxis);
                    zmath::vset(vUpAxis, 0.0f, 1.0f, 0.0f);
                    if (eItemType != eHM3CCScrewdriver01 && eItemType != eHM3CC_Screwdriver_Used_01) {
                        M33 m;
                        ZBaseGeom *pGeom = pKnife->GetHM3WeaponTemplate()->m_pGroupFirst;
                        pGeom->GetMat(m);
                        if (m[0] > 0.0f)
                            vneg(vImpactAxis);
                        createmat(KnifeMat, vImpactAxis, vUpAxis);
                    } else {
                        V3 temp;
                        createmat(KnifeMat, vImpactAxis, vUpAxis);
                        v3copy(temp, &KnifeMat[3]);
                        v3copy(&KnifeMat[3], KnifeMat);
                        v3copy(KnifeMat, temp);
                        vneg(KnifeMat);
                    }
                    pHit->GetLocalMatPos(KnifeMat, KnifePos);
                    V3 BBPos;
                    V3 BBSize;
                    ZHM3ItemTool::GetBBOffsetSize(pKnife, BBPos, BBSize);
                    M33 mMain;
                    V3 vMain;
                    pKnife->GetMain()->GetMatPos(mMain, vMain);
                    vmmul(BBPos, BBPos, mMain);
                    vadd(BBPos, BBPos, vMain);
                    vmmul(BBPos, BBPos, KnifeMat);
                    vsub(KnifePos, BBPos);
                    V3 vBoneOffset;
                    vsub(vBoneOffset, KnifePos, BonePos);
                    vmtmul(vBoneOffset, vBoneOffset, BoneMat);
                    M33 temp;
                    mcpy(temp, KnifeMat);
                    mmtmul(KnifeMat, temp, BoneMat);
                    m_pBaseGeom->Hide(false);
                    m_pBaseGeom->m_pBaseGeom->SetOwnerDraw(true);
                    pActor->AttachBaseGeomToBone(m_pBaseGeom->m_pBaseGeom, boneId, KnifeMat, vBoneOffset);
                    V3 vSpurtDir;
                    v3copy(vSpurtDir, coli.ln);
                    vneg(vSpurtDir);
                    pActor->ActivateBloodSpurt(boneId, vSpurtDir, ZHM3Actor::eKnifeSlit);
                    return;
                }
            }
        }
        ZGEOM *pThis = &This;
        if (IsGeomType<ZHM3Actor>(pHit) && IsGeomType<ZHM3ItemWeapon>(pThis)) {
            EHM3ItemType eItemType = ZHM3ItemTool::GetHM3Type(static_cast<ZItem *>(m_pBaseGeom));
            if (eItemType == eHM3CCHammer || eItemType == eHM3CCScrewdriver01) {
                ZHM3ItemWeapon *pBloodyWeapon = static_cast<ZHM3ItemWeapon *>(pThis)->GetBloodyVersionOfWeapon();
                if (pBloodyWeapon) {
                    static_cast<ZItem *>(pThis)->SetState(IS_HIDE, 0);
                    pThis = pBloodyWeapon;
                    ZGROUP *pOwner = pThis->GetOwner(true);
                    static_cast<ZItem *>(pThis)->SetState(IS_SHOW, 0);
                    static_cast<ZItem *>(pThis)->SetState(IS_NORMAL, 0);
                    static_cast<ZItem *>(pThis)->SetItemOwner(0, pOwner, false, true);
                    pThis->SetWorldPosition(v0);
                    pThis->SetMatSimple(mMat);
                }
            }
        }
        if (IsGeomType<ZItem>(pThis))
            static_cast<ZItem *>(pThis)->EnablePickup(true);
        if (!IsGeomType<ZActor>(pHit) && IsGeomType<ZItem>(m_pBaseGeom)) {
            V3 c0;
            V3 s0;
            V3 vSize;
            V3 vDir;
            V3 vOrigCen;
            M33 m;
            char Data[51200];
            static_cast<ZItem *>(m_pBaseGeom)->GetMainItemRootTM(m, c0);
            vreset(c0);
            ZHM3ItemTool::GetCenSize(m_pBaseGeom, c0, s0);
            v3copy(vOrigCen, c0);
            m_pBaseGeom->GetRootPoint(c0);
            coli.Normal(vDir);
            pHit->GetRootVect(vDir);
            ZCollisionBox *pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(Data, 0xc800);
            M33 mBox;
            mreset(mBox);
            float f = 2.0f * vlen(s0);
            zmath::vset(vSize, f, f, f);
            pCollisionBox->SetBox(mBox, c0, vSize);
            pCollisionBox->GetStrips(COLIMASK_Sight);
            vnorm(vDir);
            f = f / 20.0f;
            vscalar(vDir, f);
            for (int i = 0; i < 10; i++) {
                if (!pCollisionBox->CheckBoxCollision(m, c0, s0))
                    break;
                vadd(c0, c0, vDir);
            }
            ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
            vmmul(vOrigCen, m);
            vsub(c0, vOrigCen);
            m_pBaseGeom->SetWorldPosition(c0);
        }
        AddRigidBody(pThis);
    }
}

// 0x002d9950: ZKnifeThrower::AddRigidBody (484 bytes)
void ZKnifeThrower::AddRigidBody(ZGEOM *pThis) {
    SRigidBodyVelocity sVelocity;
    V3 vdir;
    uint32 Material[1];
    bool bSendImpactEvent[1];
    Material[0] = static_cast<ZItem *>(pThis)->GetItemTemplate()->GetMaterial();
    ZEventBase *pEvent = pThis->AddEvent("ZGEOM_QRigidBody");
    if (!pEvent)
        return;
    pEvent->Call(ZEventBase::ROUTCASE_Command, 0,
        g_pEngineData->RegisterZMsg("Activate", 0, 0, 0));
    pEvent->Call(ZEventBase::ROUTCASE_Command, Material,
        g_pEngineData->RegisterZMsg("SetMaterial", 0, 0, 0));
    bSendImpactEvent[0] = static_cast<ZItem *>(pThis)->GetItemTemplate()->m_bSendImpactEvent;
    if (!bSendImpactEvent[0])
        pEvent->Call(ZEventBase::ROUTCASE_Command, bSendImpactEvent,
            g_pEngineData->RegisterZMsg("SendImpactEvent", 0, 0, 0));
    pThis->GetRootTM(sVelocity.m_mOldMat, sVelocity.m_vOldPos);
    mcpy(sVelocity.m_mMat, sVelocity.m_mOldMat);
    vcopy(sVelocity.m_vPos, sVelocity.m_vOldPos);
    sVelocity.m_fTime = 0.018f;
    zmath::vset(vdir, 0.0f, 1.0f, 0.0f);
    vaddscalar(sVelocity.m_vPos, vdir, 0.018f);
    pEvent->Call(ZEventBase::ROUTCASE_Command, &sVelocity,
        g_pEngineData->RegisterZMsg("SetVelocity", 0, 0, 0));
}

// 0x002d9b34: ZKnifeThrower::SetTarget (396 bytes)
void ZKnifeThrower::SetTarget(float *vTarget) {
    V3 vPos;
    M33 mMat;
    ZGEOM *pGeom = m_pBaseGeom;

    vreset(vPos);
    pGeom->GetRootPoint(vPos);
    v3copy(m_vTarget, vTarget);
    v3copy(m_vStartPos, vPos);
    vsub(m_vDirection, vTarget, vPos);
    vnorm(m_vDirection);
    zmath::vset(&mMat[3], 0.0f, 1.0f, 0.0f);
    vcross(&mMat[6], &mMat[3], m_vDirection);
    vcross(&mMat[3], m_vDirection, &mMat[6]);
    v3copy(mMat, m_vDirection);
    pGeom->SetRootTM(mMat, vPos);
    float fDist = vdist(vPos, vTarget);
    m_fMoveAngle = ArcSin(fDist * 0.00003924f) * 0.5f;
    m_fMoveStep = 0.0f;
}

// 0x002d9cc0: ZKnifeThrower::ArcSin (84 bytes)
float ZKnifeThrower::ArcSin(float ss) {
    float sn = ss * ss;
    sn = 1.0f - ZMIN(sn, 1.0f);
    sn = ZSqrt(sn);
    if (sn == 0.0f)
        return fast_atanf(0.0f);
    return fast_atanf(ss / sn);
}

// 0x002d9d14: ZKnifeThrower::Command (8 bytes)
int32 ZKnifeThrower::Command(ZMSG Msg, void *pData) { return 0; }

// 0x002d9d1c: __static_initialization_and_destruction_0 (616 bytes)

// 0x002d9f84: global constructors keyed to ZGEOM_KnifeThrower_ClassInfo (28 bytes)

// 0x002d9fa0: global destructors keyed to ZGEOM_KnifeThrower_ClassInfo (28 bytes)

// 0x0045dde4: ZKnifeThrower::~ZKnifeThrower (36 bytes)
ZKnifeThrower::~ZKnifeThrower() {}

// 0x0045de48: ZKnifeThrower::GetProperties (12 bytes)
const ZPropertyInfo &ZKnifeThrower::GetProperties() const {
    return Info;
}

// 0x0045de54: ZKnifeThrower::Init2 (8 bytes)
void ZKnifeThrower::Init2() {}

// 0x0045de5c: ZKnifeThrower::End (8 bytes)
void ZKnifeThrower::End() {}

// 0x0045de64: ZFactoryProducer<ZKnifeThrower>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZKnifeThrower>::Create(ZROUTCLASSINFO &);

