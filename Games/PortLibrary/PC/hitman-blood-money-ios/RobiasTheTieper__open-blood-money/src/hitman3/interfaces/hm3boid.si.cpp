#include "hitman3/interfaces/hm3boid.si.h"
#include "engine/zstdlib/zmath.h"

// 0x00410e0c: GetZHM3Boid (100 bytes)
ZHM3Boid *GetZHM3Boid(REF Ref) {
    ZHM3Boid *pBoid = static_cast<ZHM3Boid *>(ZGEOM::RefToPtr(Ref));
    if (!pBoid)
        return 0;
    return (IsGeomType<ZHM3Boid>(pBoid)) ? pBoid : 0;
}

// 0x00410e70: Zhm3Boid__Die (36 bytes)
void Zhm3Boid__Die(REF Ref) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->m_eBoidState = BOIDSTATE_DEAD;
}

// 0x00410e94: Zhm3Boid__Getdistancefrombonetoobject (96 bytes)
float Zhm3Boid__Getdistancefrombonetoobject(REF Ref, int bone, REF rObj) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        return pZHM3Boid->GetDistanceFromBoneToObject(bone, rObj);
    return -1.0f;
}

// 0x00410ef4: Zhm3Boid__Getfacing (116 bytes)
v3 Zhm3Boid__Getfacing(REF Ref) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    v3 facing;
    facing.x = 0.0f;
    facing.y = 0.0f;
    facing.z = 0.0f;
    if (pZHM3Boid) {
        const float *boidFacing = pZHM3Boid->m_vFacing;
        float x = boidFacing[0];
        float y = boidFacing[1];
        float z = boidFacing[2];
        facing.x = x;
        facing.y = y;
        facing.z = z;
    }
    return facing;
}

// 0x00410f68: Zhm3Boid__Disableboid (48 bytes)
void Zhm3Boid__Disableboid(REF Ref) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->DisableBoid();
}

// 0x00410f98: Zhm3Boid__Shootintoground (52 bytes)
void Zhm3Boid__Shootintoground(REF Ref) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->ShootIntoGround();
}

// 0x00410fcc: Zhm3Boid__Disableallbehaviors (48 bytes)
void Zhm3Boid__Disableallbehaviors(REF Ref) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->DisableAllBehaviors();
}

// 0x00410ffc: Zhm3Boid__Updatelocalspace (72 bytes)
void Zhm3Boid__Updatelocalspace(REF Ref, unsigned char bOnOff) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->m_bUpdateLocalSpace = bOnOff;
}

// 0x00411044: Zhm3Boid__Setminmaxspeed (60 bytes)
void Zhm3Boid__Setminmaxspeed(REF Ref, float minSpeed, float maxSpeed) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        pZHM3Boid->m_fMaxSpeed = maxSpeed;
        pZHM3Boid->m_fMinSpeed = minSpeed;
    }
}

// 0x00411080: Zhm3Boid__Resetspeed (52 bytes)
void Zhm3Boid__Resetspeed(REF Ref) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        float *velocity = pZHM3Boid->m_vVelocity;
        float stopped = 0.0f;
        velocity[2] = stopped;
        velocity[1] = stopped;
        velocity[0] = stopped;
    }
}

// 0x004110b4: Zhm3Boid__Setminmaxforce (60 bytes)
void Zhm3Boid__Setminmaxforce(REF Ref, float minForce, float maxForce) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        pZHM3Boid->m_fMaxForce = maxForce;
        pZHM3Boid->m_fMinForce = minForce;
    }
}

// 0x004110f0: Zhm3Boid__Setvisionrangeandangle (96 bytes)
void Zhm3Boid__Setvisionrangeandangle(REF Ref, float range, float angle) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        pZHM3Boid->m_fVisionRange = range;
        pZHM3Boid->m_fVisionAngle = angle;
        pZHM3Boid->m_fCosVisionAngle = fast_cos(angle * 0.00872664526f);
    }
}

// 0x00411150: Zhm3Boid__Applyconstantforce (124 bytes)
void Zhm3Boid__Applyconstantforce(REF Ref, float x, float y, float z, unsigned char onOff) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        float *constForce = pZHM3Boid->m_vConstForce;
        constForce[0] = x;
        constForce[1] = y;
        constForce[2] = z;
        pZHM3Boid->m_bAffectedByForce = onOff;
    }
}

// 0x004111cc: Zhm3Boid__Enablebanking (72 bytes)
void Zhm3Boid__Enablebanking(REF Ref, unsigned char bOnOff) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->m_bBankingEnabled = bOnOff;
}

// 0x00411214: Zhm3Boid__Setforceconstraint (112 bytes)
void Zhm3Boid__Setforceconstraint(REF Ref, float x, float y, float z) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        float *constraint = pZHM3Boid->m_vForceConstraint;
        constraint[0] = x;
        constraint[1] = y;
        constraint[2] = z;
        vmul(pZHM3Boid->m_vVelocity, constraint);
    }
}

// 0x00411284: Zhm3Boid__Enableseparation (84 bytes)
void Zhm3Boid__Enableseparation(REF Ref, float separationDist, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->EnableSeparation(separationDist, priority);
}

// 0x004112d8: Zhm3Boid__Enablecohesion (64 bytes)
void Zhm3Boid__Enablecohesion(REF Ref, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->EnableCohesion(priority);
}

// 0x00411318: Zhm3Boid__Enableallignment (64 bytes)
void Zhm3Boid__Enableallignment(REF Ref, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->EnableAllignment(priority);
}

// 0x00411358: Zhm3Boid__Enableflee (112 bytes)
void Zhm3Boid__Enableflee(REF Ref, REF rFlee, float threshold, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid && rFlee)
        pZHM3Boid->EnableFlee(rFlee, threshold, priority);
}

// 0x004113c8: Zhm3Boid__Enablefall (124 bytes)
void Zhm3Boid__Enablefall(REF Ref, float x, float y, float z, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->EnableFall(x, y, z, priority);
}

// 0x00411444: Zhm3Boid__Enablestayinbox (92 bytes)
void Zhm3Boid__Enablestayinbox(REF Ref, REF rBox, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid && rBox)
        pZHM3Boid->EnableStayInBox(rBox, priority);
}

// 0x004114a0: Zhm3Boid__Enablestayinspherepos (120 bytes)
void Zhm3Boid__Enablestayinspherepos(REF Ref, v3 p, float radius, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        float center[3] = { p.x, p.y, p.z };
        pZHM3Boid->EnableStayInSphere(center, radius, priority);
    }
}

// 0x00411518: Zhm3Boid__Enablestayinsphere (104 bytes)
void Zhm3Boid__Enablestayinsphere(REF Ref, REF Sphere, float radius, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->EnableStayInSphere(Sphere, radius, priority);
}

// 0x00411580: Zhm3Boid__Enablefollowwaypoints (132 bytes)
void Zhm3Boid__Enablefollowwaypoints(REF Ref, REF rWpList, float swDist, int mode, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid && rWpList)
        pZHM3Boid->EnableFollowWaypoints(rWpList, swDist, mode, priority);
}

// 0x00411604: Zhm3Boid__Enablewander2D (144 bytes)
void Zhm3Boid__Enablewander2D(REF Ref, float dtheta, float radius, float OffsetX, float OffsetZ, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->EnableWander2D(dtheta, radius, OffsetX, OffsetZ, priority);
}

// 0x00411694: Zhm3Boid__Enableseekref (76 bytes)
void Zhm3Boid__Enableseekref(REF Ref, REF rTarget, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    float noPosition[3];
    if (pZHM3Boid)
        pZHM3Boid->EnableSeek(rTarget, noPosition, priority);
}

// 0x004116e0: Zhm3Boid__Enableseekpos (108 bytes)
void Zhm3Boid__Enableseekpos(REF Ref, v3 p, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        float position[3] = { p.x, p.y, p.z };
        pZHM3Boid->EnableSeek(0, position, priority);
    }
}

// 0x0041174c: Zhm3Boid__Enablefallbehavior (124 bytes)
void Zhm3Boid__Enablefallbehavior(REF Ref, float x, float y, float z, int priority) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->EnableFall(x, y, z, priority);
}

// 0x004117c8: Zhm3Boid__Setdragtarget (100 bytes)
void Zhm3Boid__Setdragtarget(REF Ref, REF rTarget, int boneNr, v3 pos) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        pZHM3Boid->SetDragTarget(rTarget, boneNr, &pos.x);
    }
}

// 0x0041182c: Zhm3Boid__Releasedragtarget (80 bytes)
void Zhm3Boid__Releasedragtarget(REF Ref, unsigned char bDisable) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid) {
        pZHM3Boid->m_bReleaseDragTarget = true;
        pZHM3Boid->m_bDisableRagdoll = bDisable;
    }
}

// 0x0041187c: Zhm3Boid__Setpos (92 bytes)
void Zhm3Boid__Setpos(REF Ref, float x, float y, float z) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->SetPos(x, y, z);
}

// 0x004118d8: Zhm3Boid__Setglobalbonescale (48 bytes)
void Zhm3Boid__Setglobalbonescale(REF Ref, float fScale) {
    ZHM3Boid *pZHM3Boid = GetZHM3Boid(Ref);
    if (pZHM3Boid)
        pZHM3Boid->m_pBoneModify->SetGlobalBoneScale(fScale);
}

