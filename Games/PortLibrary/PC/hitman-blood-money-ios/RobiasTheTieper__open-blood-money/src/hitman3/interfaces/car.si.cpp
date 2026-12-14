#include "openblood/refcast.h"
#include "engine/geomsextend/zactor.h"
#include "engine/ScriptInterfaces/v3.h"
#include "engine/boids/clients/human.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsextend/editorspline.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zshape.h"
#include "engine/globals/globals.h"
#include "engine/shared/vehicles/pathfinderif.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/interfaces/car.si.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

template <> ZCar *geom_cast<ZCar>(ZGEOM *pObj);

// 0x00407754: Zcar__Moveto (88 bytes)
// The script type v3 and the engine V3 are the same three floats.
void Zcar__Moveto(REF Ref, v3 pos, unsigned char bStopAtDist) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    pCar->Mover()->MoveTo(reinterpret_cast<const V3 &>(pos), bStopAtDist != 0);
}

// 0x004077ac: Zcar__Setspeedmultiplier (96 bytes)
void Zcar__Setspeedmultiplier(REF Ref, float fSpeed) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    pCar->Mover()->SetMoveParams(fSpeed * 1200.0f, fSpeed * 500.0f, fSpeed * 500.0f, fSpeed * 1200.0f);
}

// 0x0040780c: Zcar__Settargetspeedmultiplier (60 bytes)
void Zcar__Settargetspeedmultiplier(REF Ref, float fSpeed, float fAcc) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    static_cast<PathMover *>(pCar->Mover())->SetTargetSpeedMultiplier(fSpeed, fAcc);
}

// 0x00407848: Zcar__Getpathendpoint (188 bytes)
v3 Zcar__Getpathendpoint(REF Ref) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    v3 pos;
    vcopy(&pos.x, pCar->Mover()->PathFinder()->SplineEnd());
    pCar->Mover()->PathFinder()->ConvertPathCoordsToGlobalCoords(reinterpret_cast<V3 &>(pos));
    return pos;
}

// 0x00407904: Zcar__Getpathstartpoint (188 bytes)
v3 Zcar__Getpathstartpoint(REF Ref) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    v3 pos;
    vcopy(&pos.x, pCar->Mover()->PathFinder()->SplineBegin());
    pCar->Mover()->PathFinder()->ConvertPathCoordsToGlobalCoords(reinterpret_cast<V3 &>(pos));
    return pos;
}

// 0x004079c0: Zcar__Setpath (340 bytes)
void Zcar__Setpath(REF Ref, REF rPath, unsigned char bInitDirPos) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    ZGEOM *pPath = ZGEOM::RefToPtr(rPath);
    if (!pPath)
        return;
    if (IsGeomType<ZEditorSpline>(pPath))
        pCar->Mover()->PathFinder()->SetSpline(static_cast<ZEditorSpline *>(pPath));
    else
        pCar->Mover()->PathFinder()->SetSpline(static_cast<ZSHAPE *>(pPath));
    pCar->InitPathFinder(pPath);
    if (bInitDirPos) {
        V3 vPos;
        BaseMoveModel *pMoveModel = pCar->MoveModel();
        vcopy(vPos, pCar->Mover()->PathFinder()->PctToPos(0.0f));
        pMoveModel->InitDirPos(pCar->Mover()->PathFinder()->Dir(), vPos);
    }
}

// 0x00407b14: Zcar__Getposobj (72 bytes)
REF Zcar__Getposobj(REF Ref, const char *name) {
    ZGROUP *pParent = ZGEOM::RefToPtr(Ref)->m_pBaseGeom->ParentGroup();
    return pParent->FindGeom(name, 0)->GetRef();
}

// 0x00407b5c: Zcar__Attachactortoseat (108 bytes)
void Zcar__Attachactortoseat(REF Ref, REF actor, int seat) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    ZGEOM *pActorGeom = ZGEOM::RefToPtr(actor);
    pCar->AttachGeomToBone(pActorGeom, pCar->SeatIndices()[seat]);
}

// 0x00407bc8: Zcar__Detachactorfromseat (264 bytes)
void Zcar__Detachactorfromseat(REF Ref, REF actor, int seat) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(actor));
    int seati = pCar->SeatIndices()[seat];
    V3 v0;
    M33 m0;
    pCar->GetBoneMatPos(m0, v0, pCar->BoneDefinitions()[seati].Id);
    pCar->GetRootPoint(v0);
    pCar->GetRootMat(m0);
    pActor->GetBoid()->TeleportPosition(ZVector3f(v0[0], v0[1], v0[2]));
    pCar->DetachGeomFromBone(pActor, seati);
    pActor->SetActorRootTM(m0, v0);
}

// 0x00407cd0: Zcar__Stop (56 bytes)
void Zcar__Stop(REF Ref, float fStopDist) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    pCar->Mover()->Stop(fStopDist);
}

// 0x00407d08: Zcar__Tempstop (36 bytes)
// A temporary stop always asks the car's path mover for zero stopping
// distance; the interface distance parameter is not used.
void Zcar__Tempstop(REF Ref, float fStopDist) {
    ZCar *pCar = ref_cast<ZCar>(Ref);
    static_cast<PathMover *>(pCar->Mover())->TempStop(0.0f);
}

// 0x00407d2c: Zcar__Continue_ (32 bytes)
void Zcar__Continue_(REF Ref) {
    ZCar *pCar = ref_cast<ZCar>(Ref);
    static_cast<PathMover *>(pCar->Mover())->Continue_();
}

// 0x00407d4c: Zcar__Hithitman (116 bytes)
// The shipped code initializes p0 = (0, 300, 0) without reading it (leftover
// from a removed debug report of the impact position).
void Zcar__Hithitman(REF Ref) {
    ZCar *pCar = static_cast<ZCar *>(ZGEOM::RefToPtr(Ref));
    V3 p0;
    zmath::vset(p0, 0.0f, 300.0f, 0.0f);
    GetHM3GameData()->GetHitman()->Die(true, false);
    pCar->Mover()->Stop(0.0f);
}

// 0x00407dc0: Zcar__Setcarposdir (96 bytes)
void Zcar__Setcarposdir(REF Ref, v3 pos, v3 dir) {
    ZCar *pCar = ref_cast<ZCar>(Ref);
    if (pCar)
        pCar->SetCarPosDir(&pos.x, &dir.x);
}

// 0x0047847c: ref_cast<ZCar> (32 bytes)
template <> ZCar *ref_cast<ZCar>(REF ref) {
    return geom_cast<ZCar>(ZGEOM::RefToPtr(ref));
}

// 0x0047849c: geom_cast<ZCar> (88 bytes)
template <> ZCar *geom_cast<ZCar>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZCar>(pObj))
        return static_cast<ZCar *>(pObj);
    return 0;
}

