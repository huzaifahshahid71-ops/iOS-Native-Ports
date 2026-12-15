#include "engine/system/_ps2/dot.h"
#include "hitman3/characters/hm3boid.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/damage.h"
#include "hitman3/characters/zhitman3actions.h"
#include "engine/eventsbase/coli.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/geomsbase/zlist.h"
#include "engine/zstdlib/reftab.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/audio/soundengine/eventcontroller.h"
#include "hitman3/interfaces/hm3actor.si.h"
#include "engine/system/minmaxoperator.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/enginedata/enginedatabase.h"

enum {
    MSG_GroundHit = 0x802
};

uint32 Link_Boid = 0;
static uint32 g_iBoidSequenceCounter;

TypeID ZHM3Boid::m_Id = 0;
TypeID ZHM3Boid::m_Mask = 0;
ZFactoryProducer<ZHM3Boid> ZHM3Boid_Producer(0x200449,
    ZGEOMCLASSINFO("ZHM3Boid", sizeof(ZHM3Boid), 0, 0x200449, 0, "ZIKLNKOBJ",
        ZGeomValidator<ZHM3Boid>::SetTypeIDAndMask, &ZHM3Boid::m_Id, &ZHM3Boid::m_Mask));
ZGEOMCLASSINFO &ZHM3Boid::m_OldClassInfo = ZHM3Boid_Producer.m_Data;
ZMessageResolver ZHM3Boid::msgProjectileHit("ProjectileHit");
ZMessageResolver ZHM3Boid::msgSound("Msg_SoundEvent");

static inline ZIKLNKOBJ *RefToLinkObject(REF ref) {
    return static_cast<ZIKLNKOBJ *>(ZGEOM::RefToPtr(ref));
}

static inline ZLNKWHANDS *RefToSeeableActor(REF ref) {
    return static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(ref));
}

// 0x0039a298: ZHM3Boid::ZHM3Boid (480 bytes)
ZHM3Boid::ZHM3Boid(const char *Name, ZBaseGeom *pBaseGeom) : ZIKLNKOBJ(Name, pBaseGeom) {
    m_fSize = 30.0f;
    m_fVisionRange = 400.0f;
    m_fVisionAngle = 270.0f;
    m_fCosVisionAngle = fast_cos(2.356194f);
    m_bUpdateLocalSpace = true;
    m_fMinSpeed = 50.0f;
    m_fMinForce = 0.0f;
    m_fTheta = 0.0f;
    m_fWanderRadius = 50.0f;
    m_fWanderOffsetX = 0.0f;
    m_fWanderOffsetZ = 100.0f;
    m_bBankingEnabled = false;
    m_bFleeEnabled = false;
    m_bWander2DEnabled = false;
    m_bSeparationEnabled = false;
    m_bCohesionEnabled = false;
    m_bAllignmentEnabled = false;
    m_bFallEnabled = false;
    m_bStayInBoxEnabled = false;
    m_bFollowWaypointsEnabled = false;
    m_bSeekEnabled = false;
    m_bStayInSphereEnabled = false;
    m_bStayOutsideSphereEnabled = false;
    m_bAvoidPlaneEnabled = false;
    m_bAllignUpEnabled = false;
    m_bAvoidActorEnabled = false;
    m_bCollisionAvoidanceEnabled = false;
    m_iActiveBehaviors = 0;
    zmath::vset(m_vForceConstraint, 1.0f, 1.0f, 1.0f);
    vsetzero(m_vConstForce);
    vsetzero(m_vGravity);
    vsetzero(m_vOldForce);
    m_bAffectedByForce = false;
    zmath::vset(m_vBankingGoal, 0.0f, 1.0f, 0.0f);
    vset(m_vSpherePos, 0.0f, 0.0f, 0.0f);
    m_iSequenceNumber = g_iBoidSequenceCounter++ & 7;
}

// 0x0039a478: ZHM3Boid::ClassInit (20 bytes)
void ZHM3Boid::ClassInit() {
    ZIKLNKOBJ::ClassInit();
}

// 0x0039a48c: ZHM3Boid::ClassInit2 (312 bytes)
void ZHM3Boid::ClassInit2() {
    ZIKLNKOBJ::ClassInit2();
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    if (g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->ActorRegister(this);
    if (m_rBoidList)
        m_pBoidList = static_cast<ZLIST *>(ZGEOM::RefToPtr(m_rBoidList));
    else
        m_pBoidList = 0;
    m_pGroup = m_pBaseGeom->ParentGroup();
    m_pGroup->GetRootTM(m_mMat, m_vPos);
    const float *position = m_vPos;
    float *oldPosition = m_vOldPos;
    float x = position[0];
    float y = position[1];
    float z = position[2];
    oldPosition[0] = x;
    oldPosition[1] = y;
    oldPosition[2] = z;
    m_eBoidState = BOIDSTATE_ALIVE;
    float *wallMemory = m_vWallMemory;
    vsetzero(wallMemory);
    const float *forward = m_mMat;
    float *velocity = m_vVelocity;
    x = forward[0];
    y = forward[1];
    z = forward[2];
    velocity[0] = x;
    velocity[1] = y;
    velocity[2] = z;
    vneg(velocity);
    float *facing = m_vFacing;
    float facingX = velocity[0];
    float facingY = velocity[1];
    float facingZ = velocity[2];
    zmath::vset(facing, facingX, facingY, facingZ);
    vsetlen(velocity, m_fSpeed);
}

// 0x0039a5c4: ZHM3Boid::DisableBoid (60 bytes)
void ZHM3Boid::DisableBoid() {
    DisableAllBehaviors();
    DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    m_eBoidState = BOIDSTATE_DEAD;
}

// 0x0039a600: ZHM3Boid::DisableAllBehaviors (184 bytes)
void ZHM3Boid::DisableAllBehaviors() {
    m_bSeekEnabled = false;
    m_bFleeEnabled = false;
    m_bWander2DEnabled = false;
    m_bSeparationEnabled = false;
    m_bCohesionEnabled = false;
    m_bAllignmentEnabled = false;
    m_bStayInBoxEnabled = false;
    m_bStayInSphereEnabled = false;
    m_bFallEnabled = false;
    m_bFollowWaypointsEnabled = false;
    m_iActiveBehaviors = 0;
    float *forceConstraint = m_vForceConstraint;
    float *constForce = m_vConstForce;
    float *wallMemory = m_vWallMemory;
    zmath::vset(forceConstraint, 1.0f, 1.0f, 1.0f);
    vsetzero(constForce);
    vsetzero(wallMemory);
    m_bAffectedByForce = false;
}

// 0x0039a6b8: ZHM3Boid::EnableFlee (212 bytes)
void ZHM3Boid::EnableFlee(const REF rTarget, float threshold, int priority) {
    if (priority) {
        if (!m_bFleeEnabled)
            m_iActiveBehaviors++;
        m_fFleeThreshold = threshold;
        m_bFleeEnabled = true;
        m_pFleeTarget = ZGEOM::RefToPtr(rTarget);
    } else {
        if (m_bFleeEnabled)
            m_iActiveBehaviors--;
        m_bFleeEnabled = false;
        m_pFleeTarget = 0;
    }
}

// 0x0039a78c: ZHM3Boid::EnableWander2D (232 bytes)
void ZHM3Boid::EnableWander2D(float dtheta, float radius, float offsetX, float offsetZ, int priority) {
    if (priority) {
        if (!m_bWander2DEnabled)
            m_iActiveBehaviors++;
        m_fWanderRadius = radius;
        m_fWanderOffsetX = offsetX;
        m_bWander2DEnabled = true;
        m_fDTheta = dtheta;
        m_fWanderOffsetZ = offsetZ;
        SetUpVector(0.0f, 1.0f, 0.0f);
    } else {
        if (m_bWander2DEnabled)
            m_iActiveBehaviors--;
        m_bWander2DEnabled = false;
    }
}

// 0x0039a874: ZHM3Boid::EnableSeparation (156 bytes)
void ZHM3Boid::EnableSeparation(float sepDist, int priority) {
    if (priority) {
        if (!m_bSeparationEnabled)
            m_iActiveBehaviors++;
        m_fSeparationDistance = sepDist;
        m_bSeparationEnabled = true;
    } else {
        if (m_bSeparationEnabled)
            m_iActiveBehaviors--;
        m_bSeparationEnabled = false;
    }
}

// 0x0039a910: ZHM3Boid::EnableCohesion (152 bytes)
void ZHM3Boid::EnableCohesion(int priority) {
    if (priority) {
        if (!m_bCohesionEnabled)
            m_iActiveBehaviors++;
        m_bCohesionEnabled = true;
    } else {
        if (m_bCohesionEnabled)
            m_iActiveBehaviors--;
        m_bCohesionEnabled = false;
    }
}

// 0x0039a9a8: ZHM3Boid::EnableAllignment (152 bytes)
void ZHM3Boid::EnableAllignment(int priority) {
    if (priority) {
        if (!m_bAllignmentEnabled)
            m_iActiveBehaviors++;
        m_bAllignmentEnabled = true;
    } else {
        if (m_bAllignmentEnabled)
            m_iActiveBehaviors--;
        m_bAllignmentEnabled = false;
    }
}

// 0x0039aa40: ZHM3Boid::EnableFall (172 bytes)
void ZHM3Boid::EnableFall(float x, float y, float z, int priority) {
    if (priority) {
        if (!m_bFallEnabled)
            m_iActiveBehaviors++;
        float *gravity = m_vGravity;
        gravity[0] = x;
        gravity[1] = y;
        gravity[2] = z;
        m_bFallEnabled = true;
    } else {
        if (m_bFallEnabled)
            m_iActiveBehaviors--;
        m_bFallEnabled = false;
    }
}

// 0x0039aaec: ZHM3Boid::EnableStayInBox (300 bytes)
void ZHM3Boid::EnableStayInBox(REF rBox, int priority) {
    if (rBox) {
        if (priority) {
            if (!m_bStayInBoxEnabled)
                m_iActiveBehaviors++;
            m_bStayInBoxEnabled = true;
            m_pBox = ZGEOM::RefToPtr(rBox);
            float *boxSize = m_vBoxSize;
            const float *size = m_pBox->m_pBaseGeom->m_vSize;
            float x = size[0];
            float y = size[1];
            float z = size[2];
            boxSize[0] = x;
            boxSize[1] = y;
            boxSize[2] = z;
            mreset(m_mBoxMat);
            m_pBox->GetRootMat(m_mBoxMat);
        } else {
            if (m_bStayInBoxEnabled)
                m_iActiveBehaviors--;
            m_bStayInBoxEnabled = false;
            float *boxSize = m_vBoxSize;
            m_pBox = 0;
            vsetzero(boxSize);
        }
    }
}

// 0x0039ac18: ZHM3Boid::EnableFollowWaypoints (504 bytes)
void ZHM3Boid::EnableFollowWaypoints(REF rWpList, float switchDist, int mode, int priority) {
    if (priority && ZGEOM::RefToPtr(rWpList) && IsGeomType<ZLIST>(ZGEOM::RefToPtr(rWpList))) {
        m_pWpList = static_cast<ZLIST *>(ZGEOM::RefToPtr(rWpList));
        if (!m_bFollowWaypointsEnabled)
            m_iActiveBehaviors++;
        m_bFollowWaypointsEnabled = true;
        m_fSwitchDist = switchDist;
        m_iMode = mode;
        m_iCurrentIndx = 0;
        m_iPathIncrementor = 1;
        m_iNrOfWps = m_pWpList ? m_pWpList->m_pZList->Count() : 0;
        if (m_iNrOfWps) {
            m_pTargetWp = ZGEOM::RefToPtr(m_pWpList->m_pZList->GetRefNr(m_iCurrentIndx));
            GetWayPointPos(m_pTargetWp, m_vWPPos);
        } else {
            m_iActiveBehaviors--;
            m_bFollowWaypointsEnabled = false;
        }
    } else {
        if (m_bFollowWaypointsEnabled)
            m_iActiveBehaviors--;
        m_pWpList = 0;
        m_bFollowWaypointsEnabled = false;
    }
}

// 0x0039ae10: ZHM3Boid::EnableSeek (244 bytes)
void ZHM3Boid::EnableSeek(const REF rTarget, float *pos, int priority) {
    if (priority) {
        if (!m_bSeekEnabled)
            m_iActiveBehaviors++;
        m_bSeekEnabled = true;
        if (rTarget) {
            m_pSeekTarget = ZGEOM::RefToPtr(rTarget);
        } else {
            float *seekPos = m_vSeekPos;
            float x = pos[0];
            float y = pos[1];
            float z = pos[2];
            seekPos[0] = x;
            seekPos[1] = y;
            seekPos[2] = z;
        }
    } else {
        if (m_bSeekEnabled)
            m_iActiveBehaviors--;
        m_pSeekTarget = 0;
        m_bSeekEnabled = false;
    }
}

// 0x0039af04: ZHM3Boid::EnableStayInSphere (236 bytes)
void ZHM3Boid::EnableStayInSphere(const REF rSphere, float radius, int priority) {
    if (priority) {
        if (!m_bStayInSphereEnabled)
            m_iActiveBehaviors++;
        m_bStayInSphereEnabled = true;
        m_pSphere = ZGEOM::RefToPtr(rSphere);
        m_pSphere->GetRootPoint(m_vSpherePos);
        m_fRadius = radius;
    } else {
        if (m_bStayInSphereEnabled)
            m_iActiveBehaviors--;
        m_bStayInSphereEnabled = false;
        m_pSphere = 0;
        m_fRadius = 0.0f;
    }
}

// 0x0039aff0: ZHM3Boid::EnableStayInSphere (204 bytes)
void ZHM3Boid::EnableStayInSphere(const float *Sphere, float radius, int priority) {
    if (priority) {
        if (!m_bStayInSphereEnabled)
            m_iActiveBehaviors++;
        m_pSphere = 0;
        m_bStayInSphereEnabled = true;
        float *spherePos = m_vSpherePos;
        float x = Sphere[0];
        float y = Sphere[1];
        float z = Sphere[2];
        spherePos[0] = x;
        spherePos[1] = y;
        spherePos[2] = z;
        m_fRadius = radius;
    } else {
        if (m_bStayInSphereEnabled)
            m_iActiveBehaviors--;
        m_bStayInSphereEnabled = false;
        m_pSphere = 0;
        m_fRadius = 0.0f;
    }
}

// 0x0039b0bc: ZHM3Boid::ProcessProjectileHit (332 bytes)
void ZHM3Boid::ProcessProjectileHit(SHitInfo *pHitInfo) {
    GetLocalPoint(pHitInfo->pColi->cp);
    int hitLink;
    switch (GetBoneFromPoint(pHitInfo->pColi->cp)) {
    case HITBODYPART_LeftLeg:
        hitLink = 5;
        break;
    case HITBODYPART_Torso1:
        hitLink = 2;
        break;
    case HITBODYPART_Head:
        hitLink = 1;
        break;
    case HITBODYPART_LeftShoulder:
        hitLink = 3;
        break;
    case HITBODYPART_RightShoulder:
        hitLink = 4;
        break;
    case HITBODYPART_RightLeg:
        hitLink = 6;
        break;
    case HITBODYPART_Torso0:
    default:
        hitLink = 0;
        break;
    }
    V3 hitLoc;
    V3 hitDir;
    vcopy(hitLoc, pHitInfo->pColi->cp);
    vcopy(hitDir, pHitInfo->pColi->ln);
    zmsg_actordamage damage;
    damage.vhitlocationx = hitLoc[0];
    damage.vhitlocationy = hitLoc[1];
    damage.vhitlocationz = hitLoc[2];
    damage.vhitdirectionx = hitDir[0];
    damage.vhitdirectiony = hitDir[1];
    damage.vhitdirectionz = hitDir[2];
    damage.idamage = 10;
    damage.rowner = pHitInfo->rWeaponOwner;
    damage.shitanim = "";
    damage.ihitlink = hitLink;
    damage.idamagetype = PROJECTILE;
    damage.ibigforce = 0;
    damage.rweapon = 0;
    damage.ianimmode = ANIMCON_StopMatching;
    SendCommand(MSG_ActorDamage, &damage, 0);
}

// 0x0039b208: ZHM3Boid::ClassCommand (288 bytes)
int32 ZHM3Boid::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == msgProjectileHit) {
        ProcessProjectileHit(static_cast<SHitInfo *>(pData));
    } else if (Msg == msgSound && pData) {
        REFTAB *events = static_cast<REFTAB *>(pData);
        RefRun run;
        events->RunInitNxtRef(&run);
        for (REF *current = events->RunNxtRefPtr(&run); current; current = events->RunNxtRefPtr(&run)) {
            CEVENTINFO *event = reinterpret_cast<CEVENTINFO *>(current);
            int eventType = event->m_dwEvent;
            if (eventType == eAudioEvent_SHOT || eventType == eAudioEvent_PAIN || eventType == eAudioEvent_DIE || eventType == eAudioEvent_BULLET_IMPACT || eventType == eAudioEvent_EXPLOSION || eventType == eAudioEvent_HELPREQUEST || eventType == eAudioEvent_DISTRACTION) {
                SendCommand(ZMSG_ScarySound, 0, static_cast<ZGEOM *>(0));
            }
        }
    }
    return ZGEOM::ClassCommand(Msg, pData);
}

// 0x0039b328: ZHM3Boid::ClassFrameUpdate (1136 bytes)
void ZHM3Boid::ClassFrameUpdate() {
    if ((m_pBaseGeom->m_lControl & BASEGEOM_InDrawList) || (g_pSysInterface->m_lFrameCount & 7) == m_iSequenceNumber) {
        ZIKLNKOBJ::ClassFrameUpdate();
        m_pGroup->GetMat(m_mMat);
        m_pGroup->GetPos(m_vPos);
        if (m_iActiveBehaviors || m_bAffectedByForce) {
            vcopy(m_vForce, m_vConstForce);
            if (m_bStayInBoxEnabled)
                StayInBox(m_vForce);
            if (m_bFleeEnabled)
                Flee(m_vForce);
            if (m_bWander2DEnabled && m_iWallDecay >= 30)
                Wander2D(m_vForce);
            if (m_bSeparationEnabled && m_bCohesionEnabled && m_bAllignmentEnabled) {
                Flocking(m_vForce);
            } else {
                if (m_bSeparationEnabled)
                    Separation(m_vForce);
                if (m_bCohesionEnabled)
                    Cohesion(m_vForce);
                if (m_bAllignmentEnabled)
                    Allignment(m_vForce);
            }
            if (m_bFallEnabled)
                Fall(m_vForce);
            if (m_bFollowWaypointsEnabled)
                FollowWaypoints(m_vForce);
            if (m_bStayInSphereEnabled) {
                vadd(m_vForce, m_vSphereMemory);
                StayInSphere(m_vForce);
            }
            if (m_bSeekEnabled)
                Seek(m_vForce);
            if (m_iWallDecay < 30) {
                vscalar(m_vWallMemory, 0.99f);
                m_iWallDecay++;
            }
            vadd(m_vForce, m_vWallMemory);
            vmul(m_vForce, m_vForceConstraint);
            Truncate(m_vForce, m_fMinForce, m_fMaxForce);
            float time = g_pSysInterface->DeltaFrameTime;
            vcopy(m_vOldPos, m_vPos);
            UpdatePosVel(m_vPos, m_vVelocity, m_vForce, time);
            m_pGroup->SetPos(m_vPos);
            if (m_bUpdateLocalSpace && (m_iActiveBehaviors || m_bAffectedByForce)) {
                vneg(m_vFacing);
                UpdateLocalSpace(m_mMat, m_vFacing, m_vForce);
                vneg(m_vFacing);
                m_pGroup->SetMat(m_mMat);
            }
            vscalar(m_vOldForce, 0.5f);
            vscalar(m_vForce, 0.5f);
            vadd(m_vOldForce, m_vForce);
        }
        if (m_pDragTarget)
            UpdateDrag();
    }
}

// 0x0039b798: ZHM3Boid::SetDragTarget (236 bytes)
void ZHM3Boid::SetDragTarget(REF rTarget, int boneNr, float *offset) {
    if (rTarget) {
        m_pDragTarget = RefToLinkObject(rTarget);
        float *dragOffset = m_vDragOffset;
        float x = offset[0];
        float y = offset[1];
        float z = offset[2];
        dragOffset[0] = x;
        dragOffset[1] = y;
        dragOffset[2] = z;
        m_iDragBone = boneNr;
        m_bReleaseDragTarget = false;
        ZCheckVisible::m_pCheckVisible->RemoveSeer(ZGEOM::RefToPtr(rTarget));
        ZCheckVisible *checkVisible = ZCheckVisible::m_pCheckVisible;
        checkVisible->RemoveSeeableActor(RefToSeeableActor(rTarget));
    } else {
        m_bReleaseDragTarget = true;
    }
}

// 0x0039b884: ZHM3Boid::GetDistanceFromBoneToObject (164 bytes)
float ZHM3Boid::GetDistanceFromBoneToObject(int bone, REF rObj) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rObj);
    if (pObject) {
        V3 ownPos;
        M33 boneMat;
        V3 objectPos;
        m_pBoneModify->GetIKBoneMatPos(boneMat, ownPos, m_iDragBone, this, 0);
        GetRootPoint(ownPos);
        vreset(objectPos);
        pObject->GetRootPoint(objectPos);
        return vdist(ownPos, objectPos);
    }
    return -1.0f;
}

// 0x0039b928: ZHM3Boid::UpdateDrag (740 bytes)
void ZHM3Boid::UpdateDrag() {
    if (m_pDragTarget->ActivateRagdoll(true, true, true)) {
        if (m_bReleaseDragTarget) {
            m_pDragTarget->m_pBoneModify->UnfixParticle(5);
            m_pDragTarget->m_pBoneModify->UnfixParticle(6);
            m_pDragTarget->m_pBoneModify->UnfixParticle(8);
            if (m_bDisableRagdoll)
                m_pDragTarget->m_pBoneModify->ActivateRagdoll(m_pDragTarget, false, true, false);
            m_pDragTarget = 0;
        } else {
            V3 p0;
            V3 p5;
            V3 p6;
            V3 p8;
            M33 m0;
            m_pBoneModify->GetIKBoneMatPos(m0, p0, m_iDragBone, this, 0);
            m_pDragTarget->m_pBoneModify->GetParticlePos(p5, 5);
            m_pDragTarget->m_pBoneModify->GetParticlePos(p6, 6);
            m_pDragTarget->m_pBoneModify->GetParticlePos(p8, 8);
            float l56 = vdist(p5, p6);
            float l58 = vdist(p5, p8);
            vcopy(p5, m_vDragOffset);
            vmmul(p5, m0);
            vadd(p5, p0, p5);
            vcopy(p6, m_vDragOffset);
            p6[0] += l56;
            vmmul(p6, m0);
            vadd(p6, p0, p6);
            vcopy(p8, m_vDragOffset);
            p8[1] += l58;
            vmmul(p8, m0);
            vadd(p8, p0, p8);
            GetRootPoint(p5);
            GetRootPoint(p6);
            GetRootPoint(p8);
            m_pDragTarget->m_pBoneModify->FixParticle(5, p5);
            m_pDragTarget->m_pBoneModify->FixParticle(6, p6);
            m_pDragTarget->m_pBoneModify->FixParticle(8, p8);
        }
    }
}

// 0x0039bc0c: ZHM3Boid::SetPos (160 bytes)
void ZHM3Boid::SetPos(float x, float y, float z) {
    V3 pos;
    M33 mat;
    m_pGroup->GetRootTM(mat, pos);
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    m_pGroup->SetRootTM(mat, pos);
    float *boidPos = m_vPos;
    float posX = pos[0];
    float posY = pos[1];
    float posZ = pos[2];
    zmath::vset(boidPos, posX, posY, posZ);
}

// 0x0039bcac: ZHM3Boid::Truncate (144 bytes)
void ZHM3Boid::Truncate(float *v, float min, float max) {
    float length = vlen(v);
    if (max < length)
        vsetlen(v, max);
    if (length < min)
        vsetlen(v, min);
}

// 0x0039bd3c: ZHM3Boid::UpdatePosVel (476 bytes)
void ZHM3Boid::UpdatePosVel(float *pos, float *vel, float *force, float time) {
    V3 dp;
    V3 dv;
    if (m_bWander2DEnabled) {
        vel[1] = 0.0f;
        force[1] = 0.0f;
        m_vOldForce[1] = 0.0f;
    }
    v3copy(dp, vel);
    vscalar(dp, time);
    vadd(pos, dp);
    if (ZDot(force, m_vOldForce) < 0.0f) {
        V3 modForce;
        vadd(modForce, force, m_vOldForce);
        v3copy(dv, modForce);
    } else {
        v3copy(dv, force);
    }
    vscalar(dv, time / m_fMass);
    vadd(vel, dv);
    Truncate(vel, m_fMinSpeed, m_fMaxSpeed);
    if (vlen(vel) > 0.1f) {
        v3copy(m_vFacing, vel);
        m_fSpeed = vnorm(m_vFacing);
    } else {
        m_fSpeed = vlen(vel);
    }
}

// 0x0039bf18: ZHM3Boid::UpdateLocalSpace (332 bytes)
void ZHM3Boid::UpdateLocalSpace(float *mat, float *facing, float *force) {
    V3 vCurrentUp;
    V3 xforce;
    vcopy(vCurrentUp, &mat[3]);
    createmat(mat, facing, 0);
    if (m_bBankingEnabled) {
        vcopy(xforce, &mat[6]);
        vscalar(xforce, ZDot(&mat[6], force));
        vaddscalar(m_vBankingGoal, xforce, &mat[3], m_fMaxForce);
        vnorm(m_vBankingGoal);
        vpul(&mat[3], vCurrentUp, m_vBankingGoal, 0.01f);
        vnorm(&mat[3]);
        vcross(&mat[6], &mat[3], mat);
        vnorm(&mat[6]);
        vcross(mat, &mat[6], &mat[3]);
        vnorm(mat);
    }
}

// 0x0039c064: ZHM3Boid::SetUpVector (180 bytes)
void ZHM3Boid::SetUpVector(float x, float y, float z) {
    float *up = m_mMat + 3;
    up[0] = x;
    up[1] = y;
    up[2] = z;
    vnorm(up);
    float *right = m_mMat;
    float *forward = m_mMat + 6;
    vcross(forward, up, right);
    vnorm(forward);
    vcross(right, forward, up);
    m_pGroup->SetMat(right);
    float *facing = m_vFacing;
    float rightX = right[0];
    float rightY = right[1];
    float rightZ = right[2];
    zmath::vset(facing, rightX, rightY, rightZ);
    vneg(facing);
}

// 0x0039c118: ZHM3Boid::IsVisible (168 bytes)
bool ZHM3Boid::IsVisible(float *pos) {
    V3 v;
    vsub(v, pos, m_vPos);
    float d = vnorm(v);
    if (d < m_fVisionRange) {
        if (ZDot(m_vFacing, v) > m_fCosVisionAngle)
            return true;
    }
    return false;
}

// 0x0039c1c0: ZHM3Boid::IsVisibleV (132 bytes)
float ZHM3Boid::IsVisibleV(float *v) {
    float distance = vnorm(v);
    if (distance < m_fVisionRange) {
        if (ZDot(m_vFacing, v) > m_fCosVisionAngle)
            return distance;
    }
    return 0.0f;
}

// 0x0039c244: ZHM3Boid::ShootIntoGround (284 bytes)
void ZHM3Boid::ShootIntoGround() {
    COLI coli;
    V3 dir;
    zmath::vset(dir, 0.0f, -200.0f, 0.0f);
    vcopy(coli.lp, m_vPos);
    coli.lp[1] += 100.0f;
    vcopy(coli.ln, dir);
    coli.m_bBothSides = false;
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, false)) {
        vcopy(m_vPos, coli.cp);
        m_pGroup->SetPos(m_vPos);
        SetUpVector(0.0f, 1.0f, 0.0f);
    }
}

// 0x0039c360: ZHM3Boid::Separation (468 bytes)
bool ZHM3Boid::Separation(float *force) {
    bool separated = false;
    if (m_pBoidList) {
        bool applied = false;
        V3 toOther;
        V3 repulsion;
        int boidCount = m_pBoidList->m_pZList->Count();
        vsetzero(repulsion);
        for (int i = 0; i < boidCount; i++) {
            ZHM3Boid *pOther = static_cast<ZHM3Boid *>(ZGEOM::RefToPtr(m_pBoidList->m_pZList->GetRefNr(i)));
            if (pOther != this && pOther->m_eBoidState != BOIDSTATE_DEAD) {
                float *ownPos = m_vPos;
                float *otherPos = pOther->m_vPos;
                vsub(toOther, otherPos, ownPos);
                float distance = IsVisibleV(toOther);
                float minDistance = m_fSize + pOther->m_fSize + m_fSeparationDistance;
                if (distance != 0.0f && distance < minDistance) {
                    applied = true;
                    vscalar(toOther, (minDistance / distance - 1.0f) * 100.0f);
                    vadd(repulsion, toOther);
                }
            }
        }
        vsub(force, repulsion);
        separated = applied;
    }
    return separated;
}

// 0x0039c534: ZHM3Boid::Allignment (520 bytes)
bool ZHM3Boid::Allignment(float *force) {
    int neighborCount = 0;
    bool applied = false;
    V3 toOther;
    V3 heading;
    int boidCount = m_pBoidList->m_pZList->Count();
    vsetzero(heading);
    for (int i = 0; i < boidCount; i++) {
        ZHM3Boid *pOther = static_cast<ZHM3Boid *>(ZGEOM::RefToPtr(m_pBoidList->m_pZList->GetRefNr(i)));
        if (pOther != this && pOther->m_eBoidState != BOIDSTATE_DEAD) {
            float *ownPos = m_vPos;
            float *otherPos = pOther->m_vPos;
            vsub(toOther, otherPos, ownPos);
            if (IsVisibleV(toOther) != 0.0f) {
                float *otherFacing = pOther->m_vFacing;
                neighborCount++;
                applied = true;
                vadd(heading, otherFacing);
            }
        }
    }
    if (neighborCount) {
        vscalar(heading, 1.0f / neighborCount);
        float *ownFacing = m_vFacing;
        vsub(heading, ownFacing);
        vscalar(heading, 10.0f);
        vadd(force, heading);
    }
    return applied;
}

// 0x0039c73c: ZHM3Boid::Cohesion (436 bytes)
bool ZHM3Boid::Cohesion(float *force) {
    int neighborCount = 0;
    bool applied = false;
    V3 center;
    int boidCount = m_pBoidList->m_pZList->Count();
    vsetzero(center);
    for (int i = 0; i < boidCount; i++) {
        ZHM3Boid *pOther = static_cast<ZHM3Boid *>(ZGEOM::RefToPtr(m_pBoidList->m_pZList->GetRefNr(i)));
        if (pOther != this && pOther->m_eBoidState != BOIDSTATE_DEAD) {
            float *otherPos = pOther->m_vPos;
            if (IsVisible(otherPos)) {
                neighborCount++;
                applied = true;
                vadd(center, otherPos);
            }
        }
    }
    if (neighborCount) {
        vscalar(center, 1.0f / neighborCount);
        float *ownPos = m_vPos;
        V3 steer;
        vsub(steer, center, ownPos);
        vadd(force, steer);
    }
    return applied;
}

// 0x0039c8f0: ZHM3Boid::Flocking (904 bytes)
bool ZHM3Boid::Flocking(float *force) {
    bool bBehaviorActive = false;
    int bCounter = 0;
    V3 to;
    V3 separationForce;
    V3 averageFacing;
    V3 averagePos;
    int n = m_pBoidList->m_pZList->Count();
    float testDist = m_fSize * 2.0f + m_fSeparationDistance;
    vsetzero(separationForce);
    vsetzero(averageFacing);
    vsetzero(averagePos);
    for (int i = 0; i < n; i++) {
        ZHM3Boid *pCurrentBoid = static_cast<ZHM3Boid *>(ZGEOM::RefToPtr(m_pBoidList->m_pZList->GetRefNr(i)));
        if (pCurrentBoid != this && pCurrentBoid->GetBoidState() != BOIDSTATE_DEAD) {
            vsub(to, pCurrentBoid->m_vPos, m_vPos);
            float d = IsVisibleV(to);
            if (d != 0.0f) {
                bCounter++;
                bBehaviorActive = true;
                if (d < testDist) {
                    float r = (testDist / d - 1.0f) * 100.0f;
                    vscalar(to, r);
                    vadd(separationForce, to);
                }
                vadd(averageFacing, pCurrentBoid->m_vFacing);
                vadd(averagePos, pCurrentBoid->m_vPos);
            }
        }
    }
    vsub(force, separationForce);
    if (bCounter) {
        float r = 1.0f / bCounter;
        vscalar(averageFacing, r);
        vsub(averageFacing, m_vFacing);
        vscalar(averageFacing, 10.0f);
        vadd(force, averageFacing);
        vscalar(averagePos, r);
        vsub(to, averagePos, m_vPos);
        vadd(force, to);
    }
    return bBehaviorActive;
}

// 0x0039cc78: ZHM3Boid::Wander2D (288 bytes)
void ZHM3Boid::Wander2D(float *force) {
    m_fTheta = m_fTheta + (g_pSysInterface->FRand(0, 0) - 0.5f) * m_fDTheta;
    V3 forward;
    V3 side;
    V3 spare;
    const float *right = m_mMat + 6;
    forward[0] = m_vFacing[0];
    forward[1] = 0.0f;
    forward[2] = m_vFacing[2];
    v3copy(side, right);
    vscalar(forward, m_fWanderOffsetZ + m_fWanderRadius * fast_cos(m_fTheta));
    vscalar(side, m_fWanderRadius * fast_sin(m_fTheta) + m_fWanderOffsetX);
    force[0] += side[0] + forward[0];
    force[1] += side[1] + forward[1];
    force[2] += side[2] + forward[2];
}

// 0x0039cd98: ZHM3Boid::Flee (260 bytes)
void ZHM3Boid::Flee(float *force) {
    if (m_pFleeTarget) {
        V3 away;
        V3 targetPos;
        M33 targetMat;
        V3 steer;
        m_pFleeTarget->GetRootTM(targetMat, targetPos);
        const float *pos = m_vPos;
        vsub(away, pos, targetPos);
        float distance = vlen(away);
        if (distance < m_fFleeThreshold) {
            vsetlen(away, m_fMaxSpeed * m_fFleeThreshold / distance);
            const float *velocity = m_vVelocity;
            vsub(steer, away, velocity);
            vadd(force, steer);
        }
    }
}

// 0x0039ce9c: ZHM3Boid::Fall (472 bytes)
bool ZHM3Boid::Fall(float *force) {
    COLI coli;
    coli.m_bBothSides = false;
    vcopy(coli.lp, m_vPos);
    vsub(coli.ln, m_vPos, m_vOldPos);
    vscalar(coli.ln, 1.1f);
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, false)) {
        vcopy(m_vPos, coli.cp);
        m_pGroup->SetPos(m_vPos);
        SetUpVector(0.0f, 1.0f, 0.0f);
        vsetzero(m_vVelocity);
        m_fSpeed = 0.0f;
        vsetzero(m_vForce);
        DisableAllBehaviors();
        SendCommand(MSG_GroundHit, 0, static_cast<ZGEOM *>(0));
        return true;
    }
    vscalar(m_vVelocity, 0.99f);
    m_fSpeed *= 0.99f;
    vadd(force, m_vGravity);
    return false;
}

// 0x0039d074: ZHM3Boid::StayInBox (1016 bytes)
bool ZHM3Boid::StayInBox(float *force) {
    bool bBehaviorActive = false;
    bool bPosModified = false;
    V3 steerPoint;
    V3 wallRepulsion;
    vaddscalar(steerPoint, m_vPos, m_vFacing, m_fVisionRange);
    m_pBox->GetLocalPoint(steerPoint);
    for (int i = 0; i < 3; i++) {
        float coord = ZAbs(steerPoint[i]) - m_vBoxSize[i];
        if (coord > 0.0f) {
            if (steerPoint[i] > 0.0f)
                steerPoint[i] = m_vBoxSize[i] - coord;
            else
                steerPoint[i] = coord - m_vBoxSize[i];
            bBehaviorActive = true;
        }
    }
    vsetzero(wallRepulsion);
    if (bBehaviorActive) {
        V3 wallNormal;
        V3 BoidPos;
        vcopy(BoidPos, m_vPos);
        m_pBox->GetLocalPoint(BoidPos);
        for (int i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                vcopy(wallNormal, &m_mBoxMat[6]);
                break;
            case 1:
                vcopy(wallNormal, &m_mBoxMat[3]);
                break;
            case 2:
                vcopy(wallNormal, &m_mBoxMat[0]);
                break;
            }
            if (steerPoint[i] > 0.0f) {
                float wallDist = ZAbs(BoidPos[i] - m_vBoxSize[i]);
                if (wallDist < m_fSpeed)
                    vscalar(wallNormal, -m_fMaxSpeed / ZMAX(wallDist, 1.0f));
            } else {
                float wallDist = ZAbs(BoidPos[i] + m_vBoxSize[i]);
                if (wallDist < m_fSpeed)
                    vscalar(wallNormal, m_fMaxSpeed / ZMAX(wallDist, 1.0f));
            }
            if (ZAbs(BoidPos[i]) > m_vBoxSize[i]) {
                if (BoidPos[i] > 0.0f)
                    BoidPos[i] = m_vBoxSize[i] - 10.0f;
                else
                    BoidPos[i] = 10.0f - m_vBoxSize[i];
                bPosModified = true;
            }
            vadd(wallRepulsion, wallNormal);
        }
        if (bPosModified) {
            m_pBox->GetRootPoint(BoidPos);
            vcopy(m_vPos, BoidPos);
        }
    }
    if (bBehaviorActive) {
        m_pBox->GetRootPoint(steerPoint);
        V3 vel;
        V3 res;
        vcopy(vel, m_vFacing);
        vscalar(vel, m_fSpeed);
        vadd(vel, m_vPos, vel);
        vsub(steerPoint, steerPoint, vel);
        vsetlen(steerPoint, m_fMaxForce);
        m_pBox->GetRootVect(wallRepulsion);
        vsetlen(wallRepulsion, m_fMaxForce);
        vadd(res, steerPoint, wallRepulsion);
        vcopy(m_vWallMemory, res);
        vadd(force, res);
        m_iWallDecay = 0;
    }
    return bBehaviorActive;
}

// 0x0039d46c: ZHM3Boid::GetWayPointPos (168 bytes)
void ZHM3Boid::GetWayPointPos(ZGEOM *pWaypoint, float *pos) {
    if (IsGeomType<ZBoxPrimitive>(pWaypoint)) {
        V3 point;
        static_cast<ZBoxPrimitive *>(pWaypoint)->CalcPositionInBox(point);
        v3copy(pos, point);
    } else {
        vreset(pos);
        pWaypoint->GetRootPoint(pos);
    }
}

// 0x0039d514: ZHM3Boid::FollowWaypoints (536 bytes)
void ZHM3Boid::FollowWaypoints(float *force) {
    V3 wpDir;
    M33 mat;
    mreset(mat);
    vsub(wpDir, m_vWPPos, m_vPos);
    if (m_fSwitchDist < vlen(wpDir)) {
        SeekPoint(force, mat, m_vWPPos);
        return;
    }
    m_iCurrentIndx += m_iPathIncrementor;
    if (m_iCurrentIndx < m_iNrOfWps) {
        SendCommand(this, g_pEngineData->RegisterZMsg("SwitchingWaypoint", 0, 0, 0), 0);
        m_pTargetWp = ZGEOM::RefToPtr(m_pWpList->m_pZList->GetRefNr(m_iCurrentIndx));
        GetWayPointPos(m_pTargetWp, m_vWPPos);
    } else {
        switch (m_iMode) {
        case 0:
            SendCommand(this, g_pEngineData->RegisterZMsg("ApproachingPathEnd", 0, 0, 0), 0);
            return;
        case 1:
            m_iCurrentIndx = 0;
            SendCommand(this, g_pEngineData->RegisterZMsg("RestartingPath", 0, 0, 0), 0);
            m_pTargetWp = ZGEOM::RefToPtr(m_pWpList->m_pZList->GetRefNr(m_iCurrentIndx));
            GetWayPointPos(m_pTargetWp, m_vWPPos);
            break;
        case 2:
            m_iPathIncrementor *= -1;
            m_iCurrentIndx += m_iPathIncrementor;
            SendCommand(this, g_pEngineData->RegisterZMsg("ReversingPath", 0, 0, 0), 0);
            m_pTargetWp = ZGEOM::RefToPtr(m_pWpList->m_pZList->GetRefNr(m_iCurrentIndx));
            GetWayPointPos(m_pTargetWp, m_vWPPos);
            break;
        }
    }
}

// 0x0039d72c: ZHM3Boid::SeekPoint (368 bytes)
void ZHM3Boid::SeekPoint(float *force, float *mat, float *pos) {
    V3 targetVector;
    V3 steeringForce;
    vsub(targetVector, pos, m_vPos);
    vsetlen(targetVector, m_fMaxSpeed);
    vsub(steeringForce, targetVector, m_vVelocity);
    if (ZDot(&mat[3], steeringForce) < 5.0f) {
        if (ZDot(&mat[6], steeringForce) < 5.0f) {
            if (ZDot(steeringForce, mat) < 0.0f)
                vaddscalar(steeringForce, steeringForce, &mat[6], 40.0f);
        }
    }
    vadd(force, steeringForce);
}

// 0x0039d89c: ZHM3Boid::Seek (132 bytes)
void ZHM3Boid::Seek(float *force) {
    M33 targetMat;
    V3 targetPos;
    if (m_pSeekTarget) {
        m_pSeekTarget->GetRootTM(targetMat, targetPos);
    } else {
        const float *seekPos = m_vSeekPos;
        v3copy(targetPos, seekPos);
        mreset(targetMat);
    }
    SeekPoint(force, targetMat, targetPos);
}

// 0x0039d920: ZHM3Boid::StayInSphere (492 bytes)
bool ZHM3Boid::StayInSphere(float *force) {
    bool outside = false;
    V3 ahead;
    const float *facing = m_vFacing;
    v3copy(ahead, facing);
    vsetlen(ahead, m_fVisionRange * 0.25f);
    const float *pos = m_vPos;
    vadd(ahead, pos);
    if (m_pSphere) {
        m_pSphere->GetLocalPoint(ahead);
    } else {
        const float *center = m_vSpherePos;
        vsub(ahead, center);
    }
    float distance = vlen(ahead);
    if (m_fRadius * 0.95f < distance) {
        float *memory = m_vSphereMemory;
        v3copy(memory, ahead);
        outside = true;
        if (m_pSphere)
            m_pSphere->GetRootVect(memory);
        vscalar(memory, -1.0f / distance);
        if (m_fRadius < distance)
            vscalar(memory, m_fMaxForce);
        else
            vscalar(memory, (m_fRadius - distance) / m_fRadius * m_fMaxForce);
        force[0] += m_vSphereMemory[0];
        force[1] += memory[1];
        force[2] += memory[2];
    }
    vscalar(m_vSphereMemory, 0.6f);
    return outside;
}

// 0x0039db0c: ZHM3Boid::PostLoad (108 bytes)
bool ZHM3Boid::PostLoad(ISerializerStream &stream) {
    bool bResult = ZLNKOBJ::PostLoad(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        LoadSave(stream);
    }
    return bResult;
}

// 0x0039db78: ZHM3Boid::PostSave (56 bytes)
void ZHM3Boid::PostSave(ISerializerStream &stream) {
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        LoadSave(stream);
    }
}

// 0x0039dbb0: ZHM3Boid::LoadSave (100 bytes)
void ZHM3Boid::LoadSave(ISerializerStream &stream) {
    char boidState = m_eBoidState;
    stream.Exchange("m_eBoidState", boidState);
    stream.Exchange("Mask", mask);
    m_eBoidState = static_cast<BOIDSTATE>(boidState);
}

// 0x0039dc14: __static_initialization_and_destruction_0 (524 bytes)

// 0x0039de20: global constructors keyed to Link_Boid (28 bytes)

// 0x0039de3c: global destructors keyed to Link_Boid (28 bytes)

// 0x004679d0: ZHM3Boid::~ZHM3Boid (36 bytes)
ZHM3Boid::~ZHM3Boid() {}

// 0x004679f4: ZHM3Boid::~ZHM3Boid (52 bytes)

// 0x00467a28: ZHM3Boid::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3Boid::GetProperties() const {
    return Info;
}

// 0x00467a34: ZHM3Boid::GetObjectId (12 bytes)
TypeID ZHM3Boid::GetObjectId() const {
    return m_Id;
}

// 0x00467a40: ZHM3Boid::GetObjectIdAndMask (28 bytes)
void ZHM3Boid::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00467a5c: ZHM3Boid::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3Boid::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00467a68: ZGeomValidator<ZHM3Boid>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3Boid>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00467a7c: ZFactoryProducer<ZHM3Boid>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3Boid>::Create(ZGEOMCLASSINFO &);

// 0x00467ac4: znew_placement<ZHM3Boid, char const*, ZBaseGeom*> (48 bytes)
template ZHM3Boid *znew_placement<ZHM3Boid, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

