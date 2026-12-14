#include "engine/shared/vehicles/boatmovemodel.h"
#include "engine/shared/vehicles/zvehicle.h"
#include "engine/shared/vehicles/basemover.h"
#include "engine/shared/vehicles/pathfinderif.h"
#include "engine/globals/globals.h"
#include "engine/shared/v3copy.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/system/_ps2/dot.h"

// 0x00264574: ZBoatMoveModel::ZBoatMoveModel (104 bytes)
ZBoatMoveModel::ZBoatMoveModel() {
    m_iFrontFindGroundCounter = 0;
    float *vHorDir = m_vHorDir;
    float *vOldHorDir = m_vOldHorDir;
    vHorDir[1] = vHorDir[2] = 0.0f;
    m_vHorDir[0] = 0.0f;
    m_iBackFindGroundCounter = 1;
    vOldHorDir[1] = vOldHorDir[2] = 0.0f;
    m_vOldHorDir[0] = 0.0f;
}

// 0x002645dc: ZBoatMoveModel::Init (176 bytes)
void ZBoatMoveModel::Init() {
    if (Vehicle()) {
        InitBoneIndexes(Vehicle()->BoneDefinitions());
        Vehicle()->GetRootTM(m_mMat, m_vPos);
        CopyV3(m_vHorDir, m_mMat);
        CopyV3(m_vOldHorDir, m_vHorDir);
        CreateBoat();
        m_fPreUpdateTime = g_pSysInterface->FrameTime;
    }
}

// 0x0026468c: ZBoatMoveModel::CreateBoat (52 bytes)
void ZBoatMoveModel::CreateBoat() {
    m_fGravityAccelParam = 400.0f;
    m_fGravityTurnSpdParam = 1.0471973419189453f;
    m_fTimeStep = 0.005f;
}

// 0x002646c0: ZBoatMoveModel::InitDirPos (236 bytes)
void ZBoatMoveModel::InitDirPos(const float *vHorDir, const float *vPos) {
    CopyV3(m_vPos, vPos);
    CopyV3(m_vHorDir, vHorDir);
    m_vHorDir[1] = 0.0f;
    CopyV3(m_vOldHorDir, m_vHorDir);
    createmat(m_mMat, m_vHorDir, 0);
    Vehicle()->m_pBaseGeom->ParentGroup()->SetRootTM(m_mMat, m_vPos);
    m_fSteerAngle = 0.0f;
    m_fPreUpdateTime = g_pSysInterface->FrameTime;
}

// 0x002647ac: ZBoatMoveModel::InitRootTM (36 bytes)
void ZBoatMoveModel::InitRootTM(const float *mRootMat, const float *vRootPos) {
    InitDirPos(mRootMat, vRootPos);
}

// 0x002647d0: ZBoatMoveModel::FrameUpdate (212 bytes)
void ZBoatMoveModel::FrameUpdate() {
    if (Vehicle()) {
        CopyV3(m_vPos, Vehicle()->Mover()->Pos());
        V3 vDir;
        CopyV3(vDir, Vehicle()->Mover()->Dir());
        createmat(m_mMat, vDir, 0);
        Vehicle()->m_pBaseGeom->ParentGroup()->SetRootTM(m_mMat, m_vPos);
    }
}

// 0x002648a4: ZBoatMoveModel::GlobalBoneUpdate (136 bytes)
void ZBoatMoveModel::GlobalBoneUpdate() {
    if (!Vehicle() || g_pSysInterface->DeltaFrameTime < 0.0001220703125f) {
        return;
    }
    UpdateTurnAngleSpd();
    UpdateAccelAndTurn();
    DynamicsFrameUpdate();
    Vehicle()->m_pBaseGeom->ParentGroup()->SetRootTM(m_mMat, m_vPos);
}

// 0x0026492c: ZBoatMoveModel::UpdateTurnAngleSpd (344 bytes)
void ZBoatMoveModel::UpdateTurnAngleSpd() {
    float flenlen = vlen(m_vOldHorDir) * vlen(m_vHorDir);
    if (flenlen > 0.0001220703125f)
        m_fTurnAngle = safe_acos(ZDot(m_vOldHorDir, m_vHorDir) / flenlen);
    else
        m_fTurnAngle = 0.0f;
    V3 vCross;
    vcross(vCross, m_vOldHorDir, m_vHorDir);
    if (vCross[1] < 0.0f)
        m_fTurnAngle = -m_fTurnAngle;
    m_fTurnAngleSpd = m_fTurnAngle / g_pSysInterface->DeltaFrameTime;
    CopyV3(m_vOldHorDir, m_vHorDir);
}

// 0x00264a84: ZBoatMoveModel::UpdateAccelAndTurn (112 bytes)
void ZBoatMoveModel::UpdateAccelAndTurn() {
    if (MoveWithPath()) {
        Vehicle()->Mover()->Acc();
        Vehicle()->Mover()->DirFactor();
        Vehicle()->Mover()->Spd();
    }
}

// 0x00264af4: ZBoatMoveModel::DynamicsFrameUpdate (292 bytes)
void ZBoatMoveModel::DynamicsFrameUpdate() {
    int iNumIterations = static_cast<int>(static_cast<float>(g_pSysInterface->FrameTime - m_fPreUpdateTime) / m_fTimeStep);
    if (iNumIterations >= 10)
        iNumIterations = 10;
    if (iNumIterations > 0) {
        for (int i = 0; i < iNumIterations; i++)
            DynamicsTimeStep();
        if (iNumIterations >= 10)
            m_fPreUpdateTime = g_pSysInterface->FrameTime;
        else
            m_fPreUpdateTime += iNumIterations * m_fTimeStep;
    }
    UpdateYPos();
}

// 0x00264c18: ZBoatMoveModel::DynamicsTimeStep (20 bytes)
void ZBoatMoveModel::DynamicsTimeStep() {
    UpdateYPos();
}

// 0x00264c2c: ZBoatMoveModel::UpdateYPos (8 bytes)
void ZBoatMoveModel::UpdateYPos() {}

// 0x00264c34: ZBoatMoveModel::OnCameraEnter (116 bytes)
void ZBoatMoveModel::OnCameraEnter() {
    const V3 &vDir = Vehicle()->Mover()->Dir();
    const V3 &vPos = Vehicle()->Mover()->Pos();
    InitDirPos(vDir, vPos);
}

// 0x00264ca8: ZBoatMoveModel::OnCameraLeave (8 bytes)
void ZBoatMoveModel::OnCameraLeave() {}

// 0x00264cb0: ZBoatMoveModel::OnDamage (8 bytes)
void ZBoatMoveModel::OnDamage() {}

// 0x00264cb8: ZBoatMoveModel::LocalBoneUpdate (8 bytes)
void ZBoatMoveModel::LocalBoneUpdate() {}

