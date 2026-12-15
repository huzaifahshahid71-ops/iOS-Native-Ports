#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zactor.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/ScriptInterfaces/actor.si.h"
#include "engine/ScriptInterfaces/v3.h"
#include "engine/boids/clients/human.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/shared/v3copy.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/zstdlib/zmath.h"

// 0x00268110: GetZActor (100 bytes)
ZActor *GetZActor(REF Ref) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
    if (pGeom == 0)
        return 0;
    if (!IsGeomType<ZActor>(pGeom))
        pGeom = 0;
    return static_cast<ZActor *>(pGeom);
}

// 0x00268174: Zactor__Setscriptpaused (64 bytes)
void Zactor__Setscriptpaused(REF Ref, unsigned char b) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->flags2.bits.m_bScriptPaused = b;
}

// 0x002681b4: Zactor__Setmoveset (88 bytes)
void Zactor__Setmoveset(REF Ref, eMoveSet number, int moveState) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetMoveSet(number, moveState, false);
}

// 0x0026820c: Zactor__Stopmovementatdistance (64 bytes)
void Zactor__Stopmovementatdistance(REF Ref, float fDist) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->StopMovementAtDistance(fDist);
}

// 0x0026824c: Zactor__Setmovespeedmultiplier (64 bytes)
void Zactor__Setmovespeedmultiplier(REF Ref, float speed) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetMoveSpeedMultiplier(speed);
}

// 0x0026828c: Zactor__Getactorspeed (52 bytes)
float Zactor__Getactorspeed(REF Ref, REF rActor) {
    ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(rActor));
    if (pActor)
        return pActor->GetBoidSpeed();
    return 0.0f;
}

// 0x002682c0: Zactor__Dontstop (68 bytes)
void Zactor__Dontstop(REF Ref, unsigned char b) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->flags.bits.m_bDontStop = b;
}

// 0x00268304: Zactor__Movetoposq (236 bytes)
int Zactor__Movetoposq(REF Ref, v3 pos, float speed, eMoveSet moveSetID, int moveState) {
    ZActor *pActor = GetZActor(Ref);
    int res = 1;
    if (!pActor)
        return res;
    res = pActor->MoveToPosition(&pos.x, 0);
    if (res == ZActor::EXEEDED_MAX_LEN) {
        if (moveState == ZLocomotionState::LOCOSTATE_ACTIVEANIM && pActor->GetBoid()->TotalRemaining() < 65.0f)
            moveState = ZLocomotionState::LOCOSTATE_STAND;
        pActor->SetMoveSpeedMultiplier(speed);
        pActor->SetMoveSet(moveSetID, moveState, false);
    }
    return res;
}

// 0x002683f0: Zactor__Movetolocationq (352 bytes)
int Zactor__Movetolocationq(REF Ref, REF refLocation, float speed, eMoveSet moveSetID, int moveState) {
    ZActor *pActor = GetZActor(Ref);
    if (!pActor)
        return 1;
    V3 destPos;
    M33 mat;
    ZGEOM *pGeom = ZGEOM::RefToPtr(refLocation);
    if (pGeom) {
        pGeom->GetRootTM(mat, destPos);
        if (IsGeomType<ZBoxPrimitive>(pGeom))
            static_cast<ZBoxPrimitive *>(ZGEOM::RefToPtr(refLocation))->CalcPositionInBox(destPos);
        vneg(mat);
        int res = pActor->MoveToPosition(destPos, mat);
        if (res == ZActor::EXEEDED_MAX_LEN) {
            if (moveState == ZLocomotionState::LOCOSTATE_ACTIVEANIM && pActor->GetBoid()->TotalRemaining() < 65.0f)
                moveState = ZLocomotionState::LOCOSTATE_STAND;
            pActor->SetMoveSpeedMultiplier(speed);
            pActor->SetMoveSet(moveSetID, moveState, false);
        }
        return res;
    }
    return 1;
}

// 0x00268550: Zactor__Stoppath (64 bytes)
void Zactor__Stoppath(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->RemovePath(ZActor::PATH_CANCELED, ZActor::eREQUEST, false);
}

// 0x00268590: Zactor__Setstopdistance (64 bytes)
void Zactor__Setstopdistance(REF Ref, float d) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetStopDistance(d);
}

// 0x002685d0: Zactor__Setpathnotify (64 bytes)
void Zactor__Setpathnotify(REF Ref, float d) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetPathNotify(d);
}

// 0x00268610: Zactor__Setupdateposition (72 bytes)
void Zactor__Setupdateposition(REF Ref, unsigned char b) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->flags.bits.m_bUpdatePosition = b;
}

// 0x00268658: Zactor__Lockmovement (44 bytes)
void Zactor__Lockmovement(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->flags.bits.m_bPositionLock = true;
}

// 0x00268684: Zactor__Unlockmovement (48 bytes)
void Zactor__Unlockmovement(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->flags.bits.m_bPositionLock = false;
}

// 0x002686b4: Zactor__Clearreservation (48 bytes)
void Zactor__Clearreservation(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->ClearReservation();
}

// 0x002686e4: Zactor__Ignorereservations (48 bytes)
void Zactor__Ignorereservations(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->flags.bits.m_bIgnoreReservations = true;
}

// 0x00268714: Zactor__Usereservations (52 bytes)
void Zactor__Usereservations(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->flags.bits.m_bIgnoreReservations = false;
}

// 0x00268748: Zactor__Isragdollactive (48 bytes)
unsigned char Zactor__Isragdollactive(REF Ref, REF rActor) {
    ZActor *pActor = GetZActor(rActor);
    return pActor ? pActor->IsRagdollActive(rActor) : false;
}

// 0x00268778: Zactor__Isdead (84 bytes)
unsigned char Zactor__Isdead(REF Ref) {
    ZCTRLIKLNKOBJ *pActor = static_cast<ZCTRLIKLNKOBJ *>(ZGEOM::RefToPtr(Ref));
    unsigned char dead = false;
    if (pActor) {
        pActor->GetObjectId();
        dead = pActor->IsDead();
    }
    return dead;
}

// 0x002687cc: Zactor__Isunconscious (60 bytes)
unsigned char Zactor__Isunconscious(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    unsigned char result = false;
    if (pActor)
        result = pActor->GetActorState() == ZActor::ACTORSTATE_UNCONSCIOUS;
    return result;
}

// 0x00268808: Zactor__Isawake (60 bytes)
unsigned char Zactor__Isawake(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    unsigned char result = false;
    if (pActor)
        result = pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE;
    return result;
}

// 0x00268844: Zactor__Getactorstate (48 bytes)
int Zactor__Getactorstate(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        return pActor->GetActorState();
    return 0;
}

// 0x00268874: Zactor__Setawake (56 bytes)
void Zactor__Setawake(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetActorState(ZActor::ACTORSTATE_AWAKE);
}

// 0x002688ac: Zactor__Setunconscious (56 bytes)
void Zactor__Setunconscious(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetActorState(ZActor::ACTORSTATE_UNCONSCIOUS);
}

// 0x002688e4: Zactor__Setsleeping (56 bytes)
void Zactor__Setsleeping(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetActorState(ZActor::ACTORSTATE_SLEEPING);
}

// 0x0026891c: Zactor__Setdead (56 bytes)
void Zactor__Setdead(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetActorState(ZActor::ACTORSTATE_DEAD);
}

// 0x00268954: Zactor__Lookat (64 bytes)
void Zactor__Lookat(REF Ref, REF refObject) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->LookAt(refObject);
}

// 0x00268994: Zactor__Getlookat (44 bytes)
REF Zactor__Getlookat(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        return pActor->m_rHeadTarget;
    return 0;
}

// 0x002689c0: Zactor__Enablelookat (72 bytes)
void Zactor__Enablelookat(REF Ref, unsigned char bValue) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->flags.bits.m_bEnableLookAt = bValue;
}

// 0x00268a08: Zactor__Islookatenabled (48 bytes)
unsigned char Zactor__Islookatenabled(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    return pActor ? pActor->IsLookAtEnabled() : true;
}

// 0x00268a38: Zactor__Setactorposdir (104 bytes)
void Zactor__Setactorposdir(REF Ref, v3 pos, v3 dir) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetActorPosDir(&pos.x, &dir.x);
}

// 0x00268aa0: Zactor__Copytoref (104 bytes)
void Zactor__Copytoref(REF Ref, REF rTarget) {
    ZActor *pActor = GetZActor(Ref);
    ZGEOM *pGeom = ZGEOM::RefToPtr(rTarget);
    if (pGeom) {
        M33 m;
        V3 v;
        pGeom->GetRootTM(m, v);
        pActor->MoveToMatPos(m, v);
    }
}

// 0x00268b08: Zactor__Setvisfov (52 bytes)
void Zactor__Setvisfov(REF Ref, float fFOV) {
    ZActor *pActor = GetZActor(Ref);
    ZCheckVisible::m_pCheckVisible->SetFOV(pActor, fFOV);
}

// 0x00268b3c: Zactor__Isonstairs (60 bytes)
unsigned char Zactor__Isonstairs(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        return pActor->IsOnStairs();
    return 0;
}

// 0x00268b78: Zactor__Setshootintoground (68 bytes)
void Zactor__Setshootintoground(REF Ref, unsigned char bOnOff) {
    ZActor *pActor = GetZActor(Ref);
    bool enabled = bOnOff;
    if (pActor)
        pActor->SetShootIntoGround(enabled);
}

// 0x00268bbc: Zactor__Setshootintogroundinfullbody (68 bytes)
void Zactor__Setshootintogroundinfullbody(REF Ref, unsigned char bOnOff) {
    ZActor *pActor = GetZActor(Ref);
    bool enabled = bOnOff;
    if (pActor)
        pActor->SetShootIntoGroundInFullbody(enabled);
}

// 0x00268c00: Zactor__Getboidspeed (52 bytes)
float Zactor__Getboidspeed(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        return pActor->GetBoidSpeed();
    return 0.0f;
}

// 0x00268c34: Zactor__Inactivateboid (44 bytes)
void Zactor__Inactivateboid(REF Ref) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->m_pkBoid->m_eState = eInActive;
}

// 0x00268c60: Zactor__Placeactorinmovinggroup (272 bytes)
void Zactor__Placeactorinmovinggroup(REF Ref, REF rGroup, REF rPosGeom) {
    ZActor *pActor = GetZActor(Ref);
    if (!pActor)
        return;
    ZGEOM *pGroup = ZGEOM::RefToPtr(rGroup);
    if (!pGroup)
        return;
    if (!IsGeomType<ZGROUP>(pGroup))
        return;
    M33 m;
    V3 p;
    ZGEOM *pPosGeom = ZGEOM::RefToPtr(rPosGeom);
    pPosGeom->GetMatPos(m, p);
    pActor->Parent()->SetMatPos(m, p);
    pActor->Parent()->MakeDynamic(false);
    static_cast<ZGROUP *>(pGroup)->AttachGeom(pActor->Parent(), true);
    pActor->SetShootIntoGround(false);
}

// 0x00268d70: Zactor__Removeactorfrommovinggroup (280 bytes)
void Zactor__Removeactorfrommovinggroup(REF Ref, REF rGroup) {
    ZActor *pActor = GetZActor(Ref);
    if (!pActor)
        return;
    ZGEOM *pGroup = ZGEOM::RefToPtr(rGroup);
    if (!pGroup)
        return;
    if (!IsGeomType<ZGROUP>(pGroup))
        return;
    M33 m;
    V3 p;
    pActor->GetRootTM(m, p);
    pGroup->Parent()->AttachGeom(pActor->Parent(), true);
    pActor->Parent()->MakeDynamic(true);
    pActor->Parent()->SetAutoRoomAssign(true);
    pActor->Parent()->SetRootTM(m, p);
    pActor->SetShootIntoGround(true);
}

// 0x00268e88: Zactor__Getnumoftransitions (72 bytes)
int Zactor__Getnumoftransitions(REF Ref, eMoveSet iSetNr) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        return pActor->GetNumOfTransitions(iSetNr);
    return -1;
}

// 0x00268ed0: Zactor__Setnumoftransitions (84 bytes)
void Zactor__Setnumoftransitions(REF Ref, eMoveSet iSetNr, int nNum) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetNumOfTransitions(iSetNr, nNum);
}

// 0x00268f24: Zactor__Setfootwearmaterial (44 bytes)
void Zactor__Setfootwearmaterial(REF Ref, int material) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetMaterial(material);
}

// 0x00268f50: Zactor__Setmovepoolweight (64 bytes)
void Zactor__Setmovepoolweight(REF Ref, float fWeight) {
    ZActor *pActor = GetZActor(Ref);
    if (pActor)
        pActor->SetMovePoolWeight(fWeight);
}

// 0x00268f90: Zactor__Sethandtarget (136 bytes)
void Zactor__Sethandtarget(REF Ref, int iHand, REF rTarget, float weight) {
    ZLNKWHANDS *pGeom = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(Ref));
    if (!pGeom)
        return;
    ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
    if (!pTarget)
        return;
    V3 vTargetPos;
    pTarget->GetWorldPosition(vTargetPos);
    pGeom->SetHandTarget(iHand, vTargetPos, weight);
}

// 0x00269018: Zactor__Getvariant (72 bytes)
int Zactor__Getvariant(REF Ref) {
    ZGEOM *geom = ZGEOM::RefToPtr(Ref);
    int variantId = -1;
    if (geom) {
        geom->GetObjectId();
        variantId = static_cast<ZLNKOBJ *>(geom)->GetVariantId();
    }
    return variantId;
}

// 0x00269060: Zactor__Setvariant (76 bytes)
void Zactor__Setvariant(REF Ref, int iID) {
    ZGEOM *geom = ZGEOM::RefToPtr(Ref);
    if (geom) {
        geom->GetObjectId();
        static_cast<ZLNKOBJ *>(geom)->SetVariantId(iID);
    }
}

// 0x002690ac: Zactor__Addtoforcedrawoffscreenlist (64 bytes)
void Zactor__Addtoforcedrawoffscreenlist(REF Ref) {
    ZLNKOBJ *pActor = ref_cast<ZLNKOBJ>(Ref);
    ZHM3GameData *pGameData = GetHM3GameData();
    pGameData->GetMainCamera()->GetCamera()->GetCameraGeom()->AddAlwaysDrawGeom(pActor->m_pBaseGeom);
}

// 0x002690ec: Zactor__Removefromforcedrawoffscreenlist (68 bytes)
void Zactor__Removefromforcedrawoffscreenlist(REF Ref) {
    ZLNKOBJ *pActor = ref_cast<ZLNKOBJ>(Ref);
    ZHM3GameData *pGameData = GetHM3GameData();
    pGameData->GetMainCamera()->GetCamera()->GetCameraGeom()->RemoveAlwaysDrawGeom(pActor->m_pBaseGeom);
}

// 0x00269130: Zactor__Turnactor (180 bytes)
void Zactor__Turnactor(REF Ref, float degrees) {
    M33 m;
    M33 mRot;
    V3 p;
    V3 vAxis;
    float radians = DegToRad(degrees);
    ZActor *pActor = ref_cast<ZActor>(Ref);
    if (pActor) {
        pActor->GetActorRootTM(m, p);
        zmath::vset(vAxis, 0.0f, radians, 0.0f);
        mreset(mRot);
        mrot(mRot, vAxis);
        mmmul(m, mRot);
        pActor->MoveToMatPos(m, p);
    }
}

// 0x002691e4: Zactor__Setcanopendoors (72 bytes)
void Zactor__Setcanopendoors(REF Ref, unsigned char value) {
    ZHM3Actor *pActor = ref_cast<ZHM3Actor>(Ref);
    if (pActor)
        pActor->flags.bits.m_bCanOpenDoors = value;
}

// 0x004530f0: geom_cast<ZActor> (88 bytes)
template <> ZActor *geom_cast<ZActor>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZActor>(pObj))
        return static_cast<ZActor *>(pObj);
    return 0;
}

// 0x00453148: geom_cast<ZHM3Actor> (88 bytes)
template <> ZHM3Actor *geom_cast<ZHM3Actor>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZHM3Actor>(pObj))
        return static_cast<ZHM3Actor *>(pObj);
    return 0;
}

// 0x004530b0: ref_cast<ZActor> (32 bytes)
template <> ZActor *ref_cast<ZActor>(REF ref) {
    return geom_cast<ZActor>(ZGEOM::RefToPtr(ref));
}

// 0x004530d0: ref_cast<ZHM3Actor> (32 bytes)
template <> ZHM3Actor *ref_cast<ZHM3Actor>(REF ref) {
    return geom_cast<ZHM3Actor>(ZGEOM::RefToPtr(ref));
}
