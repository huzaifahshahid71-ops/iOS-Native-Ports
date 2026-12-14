#include "hitman3/characters/zhitman3autoaim.h"
#include "engine/camera/zbasecamera.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/ztreftab.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sqrt.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3segmentedlinecoli.h"
#include "hitman3/characters/zhitman3movement.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsextend/zlnkwhands.h"

// The original header carries two vector fills. The constructor's writes the
// literal 0.0f and GCC stores an integer zero; the fills in the two targeting
// functions take the value through a float register, so they keep the scalar
// form.
static inline void SetVectorScalar(V3 &vector, float scalar) {
    vector[2] = scalar;
    vector[1] = scalar;
    vector[0] = scalar;
}

// 0x0036a1e8: ZHitman3AutoAim::ZHitman3AutoAim (36 bytes)
ZHitman3AutoAim::ZHitman3AutoAim() {
    m_pAutoAimList = 0;
    m_pAimTarget = 0;
    m_NotTargets.m_lNrEntries = 0;
    vsetzero(m_vAimPos);
    m_StaticTargets.m_lNrEntries = 0;
}

// 0x0036a20c: ZHitman3AutoAim::Init (84 bytes)
void ZHitman3AutoAim::Init() {
    m_pAutoAimList = ZLIST::m_TrackLinkObjectsInstance;
    m_pCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0)));
}

// 0x0036a7b4: ZHitman3AutoAim::GetAimTarget (8 bytes)
ZBaseGeom *ZHitman3AutoAim::GetAimTarget() {
    return m_pAimTarget;
}

// 0x0036a588: ZHitman3AutoAim::IsCoordInBounds (116 bytes)
bool ZHitman3AutoAim::IsCoordInBounds(float *vCoord) {
    if (vCoord[0] > 40.0f || vCoord[0] < -40.0f) {
        return false;
    }
    if (vCoord[1] > 80.0f) {
        return false;
    }
    bool bInside = true;
    if (vCoord[1] < -80.0f) {
        bInside = false;
    }
    return bInside;
}

// 0x0036a260: ZHitman3AutoAim::Update (536 bytes)
void ZHitman3AutoAim::Update() {
    if (m_pAutoAimList == 0) {
        return;
    }
    m_pAimTarget = 0;
    m_fAimTargetValue = 9.99999968e+37f;
    ZBaseGeom *BoneObjects[128];
    uint32 lNrBonesObjects = IDraw::Instance().GetVisibleBoneObjects(BoneObjects, 128);
    uint32 a;
    for (a = 0; a != lNrBonesObjects; a++) {
        ZBaseGeom *pBaseGeom = BoneObjects[a];
        if (pBaseGeom == 0) {
            continue;
        }
        if (pBaseGeom->m_lControl & BASEGEOM_OwnerDraw) {
            continue;
        }
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pBaseGeom->m_pExtraGeom);
        if (IsGeomType<ZHitman3>(pActor)) {
            continue;
        }
        if (!IsGeomType<ZHM3Actor>(pActor)) {
            continue;
        }
        if (pActor->GetActorState() == ZActor::ACTORSTATE_DEAD) {
            continue;
        }
        if (pActor->m_eActorSpecies != eHuman) {
            continue;
        }
        if (!pActor->GetAutoAimTarget()) {
            continue;
        }
        if (GetHM3GameData()->GetHitman()->m_pHumanShieldTarget == pActor) {
            continue;
        }
        V3 p0;
        if (!GetScreenCoord(pActor, p0)) {
            continue;
        }
        if (!IsCoordInBounds(p0)) {
            continue;
        }
        CheckSetAsTarget(pBaseGeom, p0);
    }
    uint32 lNrStaticTargets = m_StaticTargets.m_lNrEntries;
    for (a = 0; a < lNrStaticTargets; a++) {
        ZBaseGeom *pBaseGeom = m_StaticTargets[a];
        V3 p0;
        if (!GetScreenCoord(pBaseGeom->m_pExtraGeom, p0)) {
            continue;
        }
        if (!IsCoordInBounds(p0)) {
            continue;
        }
        CheckSetAsTarget(pBaseGeom, p0);
    }
}

// 0x0036a478: ZHitman3AutoAim::GetScreenCoord (272 bytes)
bool ZHitman3AutoAim::GetScreenCoord(ZGEOM *pGeom, float *vCoord) {
    V3 rootPosition;
    V3 cameraPosition;
    M33 rootMatrix;
    V2 projectedCoord;
    pGeom->GetRootTM(rootMatrix, rootPosition);
    vmmul(cameraPosition, pGeom->m_pBaseGeom->m_vCen, rootMatrix);
    vadd(cameraPosition, cameraPosition, rootPosition);
    m_pCamera->GetLocalPoint(cameraPosition);
    if (cameraPosition[2] < 0.0f) {
        return false;
    }
    float distance = vlen(cameraPosition);
    m_pCamera->Proj2D(projectedCoord, cameraPosition);
    cameraPosition[2] = distance;
    vcopy(vCoord, cameraPosition);
    return true;
}

// 0x0036a5fc: ZHitman3AutoAim::CheckSetAsTarget (440 bytes)
void ZHitman3AutoAim::CheckSetAsTarget(ZBaseGeom *pBaseGeom, V3 &p0) {
    uint32 i;
    for (i = 0; i < m_NotTargets.TotalNrEntries(); i++) {
        if (pBaseGeom == m_NotTargets[i]) {
            return;
        }
    }
    // The original keeps one scratch float: it seeds the two cleared vectors and
    // later receives the target's screen distance, which is why it stays live.
    float value = 0.0f;
    V3 p1;
    V3 vHitman;
    M33 mCamera;
    V3 p2;
    SetVectorScalar(p1, value);
    pBaseGeom->GetRootPoint(p1);
    SetVectorScalar(vHitman, value);
    GetHM3GameData()->GetHitman()->GetRootPoint(vHitman);
    mreset(mCamera);
    GetHM3GameData()->GetHitman()->CameraControl()->GetCameraGeom()->GetRootMat(mCamera);
    vsub(p2, p1, vHitman);
    vmtmul(p2, mCamera);
    if (p2[2] < 0.0f) {
        return;
    }
    float fLength = vdist(p1, vHitman);
    if (fLength > 4000.0f) {
        return;
    }
    value = p0[0] * p0[0] + p0[1] * p0[1];
    value = ZSqrt(value);
    if (m_fAimTargetValue < value) {
        return;
    }
    if (!CheckLOS(pBaseGeom, p0)) {
        return;
    }
    m_pAimTarget = pBaseGeom;
    vcopy(m_vAimPos, p0);
    m_fAimTargetValue = value;
}

// 0x0036a7bc: ZHitman3AutoAim::CheckLOS (664 bytes)
bool ZHitman3AutoAim::CheckLOS(ZBaseGeom *pBaseGeom, V3 &p0) {
    ZGEOM *pAimedGeom = GetHM3GameData()->GetHitman()->m_pSegAimColi->GetColiGeom();
    if (pAimedGeom && pAimedGeom == pBaseGeom->m_pExtraGeom) {
        return true;
    }
    V3 p1;
    V3 p2;
    V3 v0;
    V3 v1;
    REF rCamera = g_pSysInterface->WindowFirst->GetCamera(0);
    ZGEOM *pCamera = ZGEOM::RefToPtr(rCamera);
    SetVectorScalar(p1, 0.0f);
    pCamera->GetRootPoint(p1);
    if (IsGeomType<ZLNKWHANDS>(pBaseGeom)) {
        ZLNKWHANDS *pHands = static_cast<ZLNKWHANDS *>(pBaseGeom->m_pExtraGeom);
        pHands->GetIKBonePos(pHands->NeckBoneIndex(), p2);
        pHands->GetRootPoint(p2);
        p2[1] -= 20.0f;
    } else {
        vcopy(p2, pBaseGeom->m_vCen);
        pBaseGeom->GetRootPoint(p2);
    }
    vsub(v0, p2, p1);
    SetVectorScalar(v1, 0.0f);
    vaddscalar(v1, v0, 50.0f);
    COLI coli;
    vcopy(coli.lp, p1);
    vcopy(coli.ln, v1);
    coli.m_bBothSides = false;
    int32 iControl = GetHM3GameData()->GetHitman()->m_pBaseGeom->m_lControl & COLIMASK_Background;
    GetHM3GameData()->GetHitman()->m_pBaseGeom->SetControl(0, iControl);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background, -1, true, true);
    GetHM3GameData()->GetHitman()->m_pBaseGeom->SetControl(iControl, 0);
    if (!bColi) {
        return true;
    }
    return coli.ColiRef == pBaseGeom->m_pExtraGeom->GetRef();
}

