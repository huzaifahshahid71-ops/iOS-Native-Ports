#include "openblood/refcast.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/fysix/boneextend.h"
#include "engine/fysix/cloth.h"
#include "engine/fysix/physicsbasedanimated.h"
#include "engine/fysix/physicslinkage.h"
#include "engine/fysix/rigidbody.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/zstdlib/zmath.h"

ZROUTCLASSINFO ZGEOM_PhysicsLinkage_ClassInfo("ZGEOM_PhysicsLinkage", sizeof(ZPhysicsLinkage), 0, "PhysicsLinkage", "ZGEOM", 0,
    ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
const char *ZPhysicsLinkage::NAME = "PhysicsLinkage";

ZFactoryProducer<ZPhysicsLinkage> ZPhysicsLinkage_Producer("ZGEOM_PhysicsLinkage", ZGEOM_PhysicsLinkage_ClassInfo);
ZFactoryProducer<ZPhysicsLinkage> ZPhysicsLinkage_Producer2("PhysicsLinkage", ZGEOM_PhysicsLinkage_ClassInfo);
ZMessageResolver ZPhysicsLinkage::m_msgProjectileHit("ProjectileHit");
ZMessageResolver ZPhysicsLinkage::m_msgReleaseLinkage("ReleaseLinkage");
ZMessageResolver ZPhysicsLinkage::m_msgFracture("Fracture");
ZMessageResolver ZPhysicsLinkage::m_msgFreeze("Freeze");
ZMessageResolver ZPhysicsLinkage::m_msgThaw("Thaw");
ZMessageResolver ZPhysicsLinkage::m_msgSetVelocity("SetVelocity");
ZMessageResolver ZPhysicsLinkage::m_msgActivate("Activate");

// 0x002551f8: ZPhysicsLinkage::ZPhysicsLinkage (64 bytes)
ZPhysicsLinkage::ZPhysicsLinkage() {
    m_nBoneLink = 0;
    m_pRB = 0;
    m_Status = 0;
    m_sName.m_StringObject = 0;
}

// 0x00255238: ZPhysicsLinkage::~ZPhysicsLinkage (156 bytes)
ZPhysicsLinkage::~ZPhysicsLinkage() {
    delete m_pRB;
}

// 0x002552d4: ZPhysicsLinkage::~ZPhysicsLinkage (172 bytes)

// 0x00255380: ZPhysicsLinkage::Init2 (752 bytes)
void ZPhysicsLinkage::Init2() {
    char szDebugText[128];
    ZLNKOBJ *pLinkObject;
    if (!VerifyLinkObject(&pLinkObject)) {
        m_Status = 0;
        Remove();
        return;
    }
    m_nBoneLink = pLinkObject->GetBoneNrFromName(m_sName);
    if (!m_nBoneLink) {
        m_Status = 0;
        Remove();
        return;
    }
    if (pLinkObject->m_pBoneModify && pLinkObject->m_pBoneModify->ConnectPhysicsLinkage(*m_pBaseGeom)) {
        m_Status |= STATUS_Connected;
        DeactivateFrameUpdate();
    } else {
        ActivateFrameUpdate(false);
    }

    ZEventBase *check = m_pBaseGeom->FindEvent(ZPhysicsBasedAnimated::NAME);
    if (check) {
        if (static_cast<ZPhysicsBasedAnimated *>(check)->Linkage(
                static_cast<ZPhysicsBasedAnimated *>(pLinkObject->FindEvent(ZPhysicsBasedAnimated::NAME)), m_nBoneLink))
            m_Status |= STATUS_AnimatedLink;
    }

    if (IsGeomType<ZCloth>(m_pBaseGeom))
        m_Status |= STATUS_Cloth;

    const ZBone *bone = &pLinkObject->m_pBoneModify->GetBones(pLinkObject)[m_nBoneLink];
    M33 m;
    V3 p;
    mreset(m);
    vset(p, 0.0f, 0.0f, 0.0f);
    m_pBaseGeom->GetRootMatPos(m, p);
    pLinkObject->GetLocalMatPos(m, p);
    mmtmul(m_Rot, m, bone->_Mat);
    vsub(m_Pos, p, bone->_Pos);
    vmtmul(m_Pos, bone->_Mat);

    if (pLinkObject->FindEvent(ZPhysicsBasedAnimated::NAME))
        m_Status |= STATUS_Active;

    ZEventBase *rb = m_pBaseGeom->FindEvent(CRigidBody::NAME);
    if (rb) {
        m_Status |= STATUS_ReleaseOnFracture;
        rb->Command(m_msgFreeze, 0);
        m_pRB = new SRB;
        mcpy(m_pRB->m_LastMat[0], bone->_Mat);
        mcpy(m_pRB->m_LastMat[1], bone->_Mat);
        vcopy(m_pRB->m_LastPos[0], bone->_Pos);
        vcopy(m_pRB->m_LastPos[1], bone->_Pos);
    }
}

// 0x00255670: ZPhysicsLinkage::End (20 bytes)
void ZPhysicsLinkage::End() {
    DisconnectLinkage();
}

// 0x00255684: ZPhysicsLinkage::CopyData (8 bytes)
void ZPhysicsLinkage::CopyData(ZEventBase *pSource) {}

// 0x0025568c: ZPhysicsLinkage::PostLoad (52 bytes)
bool ZPhysicsLinkage::PostLoad(ISerializerStream &stream) {
    ZEventBase::PostLoad(stream);
    VerifyLinkObject(0);
    return true;
}

// 0x002556c0: ZPhysicsLinkage::VerifyLinkObject (104 bytes)
bool ZPhysicsLinkage::VerifyLinkObject(ZLNKOBJ **pLinkObject) {
    ZLNKOBJ *verify = ref_cast<ZLNKOBJ>(m_verify);
    if (verify) {
        m_Status |= STATUS_LinkVerified;
        if (pLinkObject)
            *pLinkObject = verify;
    } else {
        m_Status &= ~STATUS_LinkVerified;
    }
    return m_Status >> 7;
}

// 0x00255728: ZPhysicsLinkage::FrameUpdate (60 bytes)
void ZPhysicsLinkage::FrameUpdate() {
    ZLNKOBJ *pLinkObj = ref_cast<ZLNKOBJ>(m_verify);
    Update(pLinkObj->m_pBoneModify->GetBones(pLinkObj));
}

// 0x00255764: ZPhysicsLinkage::Update (756 bytes)
void ZPhysicsLinkage::Update(const ZBone *pBones) {
    if (!(m_Status >> 7))
        return;

    const ZBone *bone = &pBones[m_nBoneLink];
    ZGEOM &geom = *m_pBaseGeom;
    M33 m;
    V3 p;
    mmmul(m, m_Rot, bone->_Mat);
    vmmul(p, m_Pos, bone->_Mat);
    vadd(p, p, bone->_Pos);
    ref_cast<ZLNKOBJ>(m_verify)->GetRootMatPos(m, p);
    geom.Parent()->GetLocalMatPos(m, p);

    if (m_Status & STATUS_AnimatedLink)
        geom.SetPos(p);
    else
        geom.SetMatPos(m, p);

    if (!(m_Status & STATUS_ReleaseOnFracture))
        return;

    V3 vtmp;
    bool update = false;
    vsub(vtmp, &m_pRB->m_LastMat[1][6], &bone->_Mat[6]);
    if (0.01f <= vlen2(vtmp))
        update = true;
    else {
        vsub(vtmp, &m_pRB->m_LastMat[1][3], &bone->_Mat[3]);
        if (0.01f <= vlen2(vtmp))
            update = true;
        else {
            vsub(vtmp, &m_pRB->m_LastMat[1][0], &bone->_Mat[0]);
            if (0.01f <= vlen2(vtmp))
                update = true;
        }
    }
    if (update) {
        mcpy(m_pRB->m_LastMat[0], m_pRB->m_LastMat[1]);
        mcpy(m_pRB->m_LastMat[1], bone->_Mat);
    }

    vsub(vtmp, m_pRB->m_LastPos[1], bone->_Pos);
    if (1.0f <= vlen2(vtmp)) {
        vcopy(m_pRB->m_LastPos[0], m_pRB->m_LastPos[1]);
        vcopy(m_pRB->m_LastPos[1], bone->_Pos);
    }
}

// 0x00255a58: ZPhysicsLinkage::Command (136 bytes)
int32 ZPhysicsLinkage::Command(ZMSG Msg, void *pData) {
    if (m_Status >> 7) {
        if (m_msgProjectileHit == Msg) {
            if (pData)
                ProjectileHit(*static_cast<SHitInfo *>(pData));
        } else if (m_msgFracture == Msg) {
            if (pData)
                ReleaseLinkage(*static_cast<SBodyFracture *>(pData));
        } else if (m_msgReleaseLinkage == Msg) {
            ReleaseLinkage();
        }
    }
    return 0;
}

// 0x00255ae0: ZPhysicsLinkage::ProjectileHit (92 bytes)
bool ZPhysicsLinkage::ProjectileHit(const SHitInfo &data) {
    if (m_Status & STATUS_Active)
        ref_cast<ZLNKOBJ>(m_verify)->SendCommand(m_msgProjectileHit, const_cast<SHitInfo *>(&data), 0);
    return true;
}

// 0x00255b3c: ZPhysicsLinkage::ReleaseLinkage (188 bytes)
bool ZPhysicsLinkage::ReleaseLinkage(const SBodyFracture &data) {
    if (data.frac_obj != m_verify)
        return false;
    if (data.frac_bone == m_nBoneLink)
        return ReleaseLinkage();
    RemoveLinkage();
    if (m_Status & STATUS_ReleaseOnFracture) {
        ZEventBase *rb = m_pBaseGeom->FindEvent(CRigidBody::NAME);
        rb->Command(m_msgThaw, 0);
        rb->Command(m_msgActivate, 0);
    }
    return true;
}

// 0x00255bf8: ZPhysicsLinkage::ReleaseLinkage (296 bytes)
bool ZPhysicsLinkage::ReleaseLinkage() {
    RemoveLinkage();
    if (m_Status & STATUS_ReleaseOnFracture) {
        ZEventBase *rb = m_pBaseGeom->FindEvent(CRigidBody::NAME);
        rb->Command(m_msgThaw, 0);

        SRigidBodyVelocity vel;
        mcpy(vel.m_mOldMat, m_pRB->m_LastMat[0]);
        vcopy(vel.m_vOldPos, m_pRB->m_LastPos[0]);
        mcpy(vel.m_mMat, m_pRB->m_LastMat[1]);
        vcopy(vel.m_vPos, m_pRB->m_LastPos[1]);

        ref_cast<ZLNKOBJ>(m_verify)->GetRootMatPos(vel.m_mOldMat, vel.m_vOldPos);
        ref_cast<ZLNKOBJ>(m_verify)->GetRootMatPos(vel.m_mMat, vel.m_vPos);

        rb->Command(m_msgSetVelocity, &vel);
    }
    return true;
}

// 0x00255d20: ZPhysicsLinkage::DisconnectLinkage (84 bytes)
void ZPhysicsLinkage::DisconnectLinkage() {
    if (m_Status & STATUS_Connected) {
        ZLNKOBJ *pLinkObject;
        if (VerifyLinkObject(&pLinkObject))
            pLinkObject->m_pBoneModify->DisconnectPhysicsLinkage(*m_pBaseGeom);
    }
    m_Status &= ~(STATUS_Active | STATUS_Connected);
}

// 0x00255d74: ZPhysicsLinkage::RemoveLinkage (60 bytes)
void ZPhysicsLinkage::RemoveLinkage() {
    DisconnectLinkage();
    DeactivateFrameUpdate();
    Remove();
}

// 0x00255db0: __static_initialization_and_destruction_0 (1176 bytes)

// 0x00256248: global constructors keyed to ZGEOM_PhysicsLinkage_ClassInfo (28 bytes)

// 0x00256264: global destructors keyed to ZGEOM_PhysicsLinkage_ClassInfo (28 bytes)

// 0x004521a4: ZPhysicsLinkage::GetProperties (12 bytes)
const ZPropertyInfo &ZPhysicsLinkage::GetProperties() const {
    return Info;
}

// 0x004521b0: ZFactoryProducer<ZPhysicsLinkage>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPhysicsLinkage>::Create(ZROUTCLASSINFO &);

