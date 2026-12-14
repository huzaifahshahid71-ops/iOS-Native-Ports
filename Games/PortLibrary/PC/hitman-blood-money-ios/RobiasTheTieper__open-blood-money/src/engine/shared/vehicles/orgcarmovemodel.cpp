#include "engine/shared/vehicles/orgcarmovemodel.h"
#include "engine/shared/vehicles/zvehicle.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/shared/dynamics1d/damper.h"
#include "engine/zstdlib/zmath.h"
#include "engine/globals/globals.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/shared/v3copy.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/shared/vehicles/basemover.h"
#include "engine/system/minmaxoperator.h"

static inline void vsub2d(float *vres, const float *v0, const float *v1) {
    vres[0] = v0[0] - v1[0];
    vres[2] = v0[2] - v1[2];
}

static inline float AngleFromDot(const V3 &v1, const V3 &v2, float flenlen) {
    const float a = ZDot(v1, v2) / flenlen;
    float fResult;
    if (a > 1.0f)
        fResult = 0.0f;
    else if (a < -1.0f)
        fResult = 3.1415927f;
    else
        fResult = fast_acos(a);
    return fResult;
}

// 0x002620a4: OrgCarMoveModel::OrgCarMoveModel (140 bytes)
OrgCarMoveModel::OrgCarMoveModel()
    : m_Dampers() {
    m_iFrontFindGroundCounter = 0;
    m_iBackFindGroundCounter = 1;
    vreset(m_vHorDir);
    vreset(m_vOldHorDir);
    m_fRollAngle[0] = 0.0f;
    m_fTiltAngle[0] = 0.0f;
    m_fLeftRightWheelDistX = 0.0f;
    m_fFrontBackWheelDistZ = 0.0f;
    m_iFrontWheelDistance = 0;
    m_iRearWheelDistance = 0;
}

// 0x00262130: OrgCarMoveModel::Init (184 bytes)
void OrgCarMoveModel::Init() {
    if (Vehicle()) {
        InitBoneIndexes(Vehicle()->BoneDefinitions());
        Vehicle()->GetRootTM(m_mMat, m_vPos);
        CopyV3(m_vHorDir, m_mMat);
        CopyV3(m_vOldHorDir, m_vHorDir);
        CreateCar();
        InitGlobalDamperPositions();
        m_fPreUpdateTime = g_pSysInterface->FrameTime;
    }
}

// 0x002621e8: OrgCarMoveModel::LoadSave (728 bytes)
void OrgCarMoveModel::LoadSave(ISerializerStream &stream, const bool bSaving) {
    BaseMoveModel::LoadSave(stream, bSaving);
    stream.Exchange("m_vPos", m_vPos);
    stream.Exchange("m_mMat", m_mMat);
    for (CDamper *itDamper = m_Dampers.begin(); itDamper != m_Dampers.end(); itDamper++) {
        if (itDamper)
            itDamper->LoadSave(stream, bSaving);
    }
    stream.Exchange("m_vFrontAxelPosNew", m_vFrontAxelPosNew);
    stream.Exchange("m_vRearAxelPos", m_vRearAxelPos);
    stream.Exchange("m_vFrontAxelPos", m_vFrontAxelPos);
    stream.Exchange("m_vFrontAxelDistance", m_vFrontAxelDistance);
    stream.Exchange("m_vRearAxelDistance", m_vRearAxelDistance);
    stream.Exchange("m_iFrontWheelDistance", m_iFrontWheelDistance);
    stream.Exchange("m_iRearWheelDistance", m_iRearWheelDistance);
    stream.Exchange("m_fAngle", m_fAngle);
    // The original serialises one element past each array, which lands on the
    // member that follows it in the layout; the reference does the same.
    stream.Exchange("m_vOldWheelPos[NUMBEROFWHEELS]", m_vOldWheelPos[NUMBEROFWHEELS]);
    stream.Exchange("m_fWheelRotAngle[NUMBEROFWHEELS]", m_fWheelRotAngle[NUMBEROFWHEELS]);
    stream.Exchange("m_bReversing", m_bReversing);
    stream.Exchange("m_fSteerAngle", m_fSteerAngle);
    stream.Exchange("m_fTiltAngle[2]", m_fTiltAngle[2]);
    stream.Exchange("m_fRollAngle[2]", m_fRollAngle[2]);
    stream.Exchange("m_iFrontFindGroundCounter", m_iFrontFindGroundCounter);
    stream.Exchange("m_iBackFindGroundCounter", m_iBackFindGroundCounter);
    stream.Exchange("m_fPreUpdateTime", m_fPreUpdateTime);
    stream.Exchange("m_vHorDir", m_vHorDir);
    stream.Exchange("m_vOldHorDir", m_vOldHorDir);
    stream.Exchange("m_fTurnAngle", m_fTurnAngle);
    stream.Exchange("m_fTurnAngleSpd", m_fTurnAngleSpd);
    stream.Exchange("m_bDampersAtMinLen", m_bDampersAtMinLen);
    stream.Exchange("m_fGravityAccelParam", m_fGravityAccelParam);
    stream.Exchange("m_fGravityTurnSpdParam", m_fGravityTurnSpdParam);
    stream.Exchange("m_fTimeStep", m_fTimeStep);
    stream.Exchange("m_fLeftRightWheelDistX", m_fLeftRightWheelDistX);
    stream.Exchange("m_fFrontBackWheelDistZ", m_fFrontBackWheelDistZ);
}

// 0x002624c0: OrgCarMoveModel::CreateCar (1084 bytes)
void OrgCarMoveModel::CreateCar() {
    m_fGravityAccelParam = HEAVY_CAR_GRAVITY_ACC_PARAM;
    m_fGravityTurnSpdParam = HEAVY_CAR_GRAVITY_TURN_SPD_PARAM;
    m_fTimeStep = HEAVY_CAR_TIME_STEP;
    m_Dampers.push_back(CDamper(WHEEL_FRONT_RIGHT, CDamper::eCarFront, CDamper::eCarRight, DAMPER_LEN));
    m_Dampers.push_back(CDamper(WHEEL_FRONT_LEFT, CDamper::eCarFront, CDamper::eCarLeft, DAMPER_LEN));
    m_Dampers.push_back(CDamper(WHEEL_BACK_LEFT, CDamper::eCarBack, CDamper::eCarLeft, DAMPER_LEN));
    m_Dampers.push_back(CDamper(WHEEL_BACK_RIGHT, CDamper::eCarBack, CDamper::eCarRight, DAMPER_LEN));
    m_fLeftRightWheelDistX = ZAbs(Vehicle()->OriginalBones()[WHEEL_FRONT_RIGHT]._Pos[0]
        - Vehicle()->OriginalBones()[WHEEL_FRONT_LEFT]._Pos[0]);
    m_fFrontBackWheelDistZ = ZAbs(Vehicle()->OriginalBones()[WHEEL_FRONT_RIGHT]._Pos[2]
        - Vehicle()->OriginalBones()[WHEEL_BACK_RIGHT]._Pos[2]);
    m_iFrontWheelDistance = static_cast<int>(ZAbs(Vehicle()->OriginalBones()[WHEEL_FRONT_RIGHT]._Pos[2]));
    m_iRearWheelDistance = static_cast<int>(ZAbs(Vehicle()->OriginalBones()[WHEEL_BACK_RIGHT]._Pos[2]));
    for (int Loopcount = 0; Loopcount < NUMBEROFWHEELS; Loopcount++) {
        m_fWheelRotAngle[Loopcount] = 0.0f;
        vreset(m_vOldWheelPos[Loopcount]);
    }
}

// 0x002628fc: OrgCarMoveModel::InitDirPos (432 bytes)
void OrgCarMoveModel::InitDirPos(const float *vHorDir, const float *vPos) {
    if (Vehicle()) {
        CopyV3(m_vPos, vPos);
        CopyV3(m_vHorDir, vHorDir);
        m_vHorDir[1] = 0.0f;
        CopyV3(m_vOldHorDir, m_vHorDir);
        CopyV3(m_vFrontAxelDistance, m_vHorDir);
        vscalar(m_vFrontAxelDistance, m_iFrontWheelDistance);
        float *vCarPos = m_vPos;
        float *vAxelDistance = m_vFrontAxelDistance;
        m_vPos[0] -= m_vFrontAxelDistance[0];
        vCarPos[1] -= vAxelDistance[1];
        vCarPos[2] -= vAxelDistance[2];
        createmat(m_mMat, m_vHorDir, 0);
        Vehicle()->m_pBaseGeom->ParentGroup()->SetRootTM(m_mMat, m_vPos);
        InitGlobalDamperPositions();
        UpdateYPos();
        CalcRollAndTilt();
        GetMat(m_mMat, m_vHorDir, m_fRollAngle[0], m_fTiltAngle[0]);
        Vehicle()->m_pBaseGeom->ParentGroup()->SetRootTM(m_mMat, m_vPos);
        m_fSteerAngle = 0.0f;
        m_fPreUpdateTime = g_pSysInterface->FrameTime;
    }
}

// 0x00262aac: OrgCarMoveModel::InitGlobalDamperPositions (144 bytes)
void OrgCarMoveModel::InitGlobalDamperPositions() {
    for (CDamper *pDamper = m_Dampers.begin(); pDamper != m_Dampers.end(); pDamper++) {
        V3 vWheelPos;
        GetWheelOriginalPos(vWheelPos, pDamper->BoneWheelID());
        Vehicle()->m_pBaseGeom->ParentGroup()->GetRootPoint(vWheelPos);
        pDamper->InitAtGround(vWheelPos);
    }
}

// 0x00262b3c: OrgCarMoveModel::InitRootTM (36 bytes)
void OrgCarMoveModel::InitRootTM(const float *mRootMat, const float *vRootPos) {
    InitDirPos(mRootMat, vRootPos);
}

// 0x00262b60: OrgCarMoveModel::ReceiveImpact (196 bytes)
void OrgCarMoveModel::ReceiveImpact(float fMomentumFac, V3 &vPos) {
    for (CDamper *pDamper = m_Dampers.begin(); pDamper != m_Dampers.end(); pDamper++) {
        V3 vWheelPos;
        GetWheelOriginalPos(vWheelPos, pDamper->BoneWheelID());
        float fDist = vdist(vWheelPos, vPos);
        pDamper->DoBump(fMomentumFac * ZMIN(100.0f / fDist, 1.0f));
    }
}

// 0x00262c24: OrgCarMoveModel::Update (804 bytes)
void OrgCarMoveModel::Update(bool on_screen) {
    if (!Vehicle())
        return;
    if (!MoveWithPath())
        return;
    if (Vehicle()->Mover()->IsHumanMover())
        return;
    if (g_pSysInterface->DeltaFrameTime < 0.0001220703125f)
        return;
    m_vFrontAxelPosNew[0] = Vehicle()->Mover()->Pos()[0];
    m_vFrontAxelPosNew[2] = Vehicle()->Mover()->Pos()[2];
    CopyV3(m_vFrontAxelPos, m_vPos);
    CopyV3(m_vFrontAxelDistance, m_vHorDir);
    vscalar(m_vFrontAxelDistance, static_cast<float>(m_iFrontWheelDistance));
    vadd(m_vFrontAxelPos, m_vFrontAxelPos, m_vFrontAxelDistance);
    CopyV3(m_vRearAxelPos, m_vPos);
    CopyV3(m_vRearAxelDistance, m_vHorDir);
    vscalar(m_vRearAxelDistance, static_cast<float>(m_iRearWheelDistance));
    vsub(m_vRearAxelPos, m_vRearAxelPos, m_vRearAxelDistance);
    CopyV3(m_vOldHorDir, m_vHorDir);
    vsub(m_vHorDir, m_vFrontAxelPosNew, m_vRearAxelPos);
    m_fAngle = GetAngle(m_vHorDir[0], m_vHorDir[2]);
    m_vHorDir[2] = fast_sin(m_fAngle);
    m_vHorDir[0] = fast_cos(m_fAngle);
    m_vHorDir[1] = 0.0f;
    CopyV3(m_vFrontAxelDistance, m_vHorDir);
    vscalar(m_vFrontAxelDistance, static_cast<float>(m_iFrontWheelDistance));
    m_vPos[0] = m_vFrontAxelPosNew[0] - m_vFrontAxelDistance[0];
    m_vPos[2] = m_vFrontAxelPosNew[2] - m_vFrontAxelDistance[2];
    if (on_screen) {
        UpdateTurnAngleSpd();
        SetGroundForDampers();
        UpdateAccelAndTurn();
        SetGlobalHorizontalDamperPositions();
        DynamicsFrameUpdate();
    } else {
        GetMat(m_mMat, m_vHorDir, m_fRollAngle[0], m_fTiltAngle[0]);
        InitGlobalDamperPositions();
        UpdateYPos();
    }
    Vehicle()->m_pBaseGeom->ParentGroup()->SetRootTM(m_mMat, m_vPos);
}

// 0x00262f48: OrgCarMoveModel::FrameUpdate (52 bytes)
void OrgCarMoveModel::FrameUpdate() {
    Update(!(Vehicle()->m_pBaseGeom->m_lControl & BASEGEOM_Hidden)
        && (Vehicle()->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList) != 0);
}

// 0x00262f7c: OrgCarMoveModel::GlobalBoneUpdate (8 bytes)
void OrgCarMoveModel::GlobalBoneUpdate() {}

// 0x00262f84: OrgCarMoveModel::TurnWheelsLocal (1024 bytes)
void OrgCarMoveModel::TurnWheelsLocal() {
    V3 vCurrentPos;
    V3 vMovement;
    float fSteerAngle;
    int iFirstWheel = AllWheels[0];
    uint16 *itWheelBoneGr = AllWheels.begin();
    for (; itWheelBoneGr != AllWheels.end(); itWheelBoneGr++) {
        uint16 iWheelBoneID = *itWheelBoneGr;
        ZBoneQuat *itWheelBone = &Vehicle()->LocalBones()[iWheelBoneID];
        M33 mRot;
        M33 m;
        v3copy(vCurrentPos, itWheelBone->m_vPosition);
        Vehicle()->GetRootPoint(vCurrentPos);
        vsub2d(vMovement, vCurrentPos, m_vOldWheelPos[iWheelBoneID - iFirstWheel]);
        vMovement[1] = 0.0f;
        if (iWheelBoneID == WHEEL_FRONT_LEFT || iWheelBoneID == WHEEL_FRONT_RIGHT) {
            if (vlen(vMovement) > 1.0f) {
                fSteerAngle = GetAngle(m_vHorDir[0], m_vHorDir[2])
                    - GetAngle(vMovement[0], vMovement[2]);
                if (m_bReversing)
                    fSteerAngle += 3.1415927f;
                while (fSteerAngle > 3.1415927f)
                    fSteerAngle -= 6.2831855f;
                if (fSteerAngle < -1.0471975f)
                    fSteerAngle = -1.0471975f;
                if (fSteerAngle > 1.0471975f)
                    fSteerAngle = 1.0471975f;
                if (m_fSteerAngle < fSteerAngle)
                    m_fSteerAngle += 0.02f;
                if (fSteerAngle < m_fSteerAngle)
                    m_fSteerAngle -= 0.02f;
            }
            mrotaxis(RadToDeg(-m_fSteerAngle), 0.0f, 1.0f, 0.0f, mRot);
        } else {
            fSteerAngle = vMovement[1];
            mrotaxis(-fSteerAngle, fSteerAngle, 1.0f, fSteerAngle, mRot);
        }
        m_bReversing = false;
        if (vlen(vMovement) * vlen(m_vHorDir) != 0.0f)
            m_bReversing = vangle(vMovement, m_vHorDir) > 1.5707964f;
        if (WheelRadius(iWheelBoneID) != 0.0f && !m_bReversing)
            m_fWheelRotAngle[iWheelBoneID - iFirstWheel] += vlen(vMovement) / WheelRadius(iWheelBoneID);
        if (WheelRadius(iWheelBoneID) != 0.0f && m_bReversing)
            m_fWheelRotAngle[iWheelBoneID - iFirstWheel] -= vlen(vMovement) / WheelRadius(iWheelBoneID);
        mrotaxis(RadToDeg(-m_fWheelRotAngle[iWheelBoneID - iFirstWheel]), 1.0f, 0.0f, 0.0f, m);
        mmmul(m, mRot);
        mattoquat(itWheelBone->m_vQuat, m);
        v3copy(m_vOldWheelPos[iWheelBoneID - iFirstWheel], vCurrentPos);
    }
}

// 0x00263384: OrgCarMoveModel::UpdateTurnAngleSpd (344 bytes)
void OrgCarMoveModel::UpdateTurnAngleSpd() {
    float flenlen = vlen(m_vOldHorDir) * vlen(m_vHorDir);
    if (flenlen > 0.0001220703125f)
        m_fTurnAngle = AngleFromDot(m_vOldHorDir, m_vHorDir, flenlen);
    else
        m_fTurnAngle = 0.0f;
    V3 vCross;
    vcross(vCross, m_vOldHorDir, m_vHorDir);
    if (vCross[1] < 0.0f)
        m_fTurnAngle = -m_fTurnAngle;
    m_fTurnAngleSpd = m_fTurnAngle / g_pSysInterface->DeltaFrameTime;
    CopyV3(m_vOldHorDir, m_vHorDir);
}

// 0x002634dc: OrgCarMoveModel::SetGroundForDampers (128 bytes)
void OrgCarMoveModel::SetGroundForDampers() {
    float fHorSpd = Vehicle()->Mover()->Spd();
    for (CDamper *pDamper = m_Dampers.begin(); pDamper != m_Dampers.end(); pDamper++) {
        pDamper->SetGroundAndHorSpeed(fHorSpd, true);
    }
}

// 0x0026355c: OrgCarMoveModel::UpdateAccelAndTurn (480 bytes)
void OrgCarMoveModel::UpdateAccelAndTurn() {
    if (!MoveWithPath())
        return;
    float fFacFront = 0.0f;
    float fFacBack = 0.0f;
    float fAcc = Vehicle()->Mover()->Acc();
    const float fDirFac = Vehicle()->Mover()->DirFactor();
    if (Vehicle()->Mover()->Spd() > 0.0001220703125f) {
        if (fDirFac * fAcc < 0.0f)
            fFacFront = ZAbs(fAcc) / m_fGravityAccelParam;
        else if (fDirFac * fAcc > 0.0f)
            fFacBack = ZAbs(fAcc) / m_fGravityAccelParam;
    }
    fFacFront = fFacFront < 20.0f ? fFacFront : 20.0f;
    fFacBack = fFacBack < 20.0f ? fFacBack : 20.0f;
    float fFac = 0.0f;
    CDamper::ECarSide carSide = CDamper::eCarLeft;
    if (m_fTurnAngleSpd * fDirFac <= 0.0f)
        carSide = CDamper::eCarRight;
    fFac = ZAbs(m_fTurnAngleSpd) / m_fGravityTurnSpdParam;
    if (fFac >= 0.0f)
        fAcc = fFac < 3.0f ? fFac : 3.0f;
    else
        fAcc = 0.0f;
    Vehicle()->Mover()->Spd();
    for (CDamper *itDamper = m_Dampers.begin(); itDamper != m_Dampers.end(); itDamper++) {
        if (itDamper->m_eCarEnd == CDamper::eCarFront)
            itDamper->m_fGravityFac = fFacFront + 1.0f;
        else
            itDamper->m_fGravityFac = fFacBack + 1.0f;
        if (itDamper->m_eCarSide == carSide)
            itDamper->m_fGravityFac += fAcc;
    }
}

// 0x0026373c: OrgCarMoveModel::SetGlobalHorizontalDamperPositions (144 bytes)
void OrgCarMoveModel::SetGlobalHorizontalDamperPositions() {
    for (CDamper *pDamper = m_Dampers.begin(); pDamper != m_Dampers.end(); pDamper++) {
        V3 vWheelPos;
        GetWheelOriginalPos(vWheelPos, pDamper->BoneWheelID());
        Vehicle()->m_pBaseGeom->ParentGroup()->GetRootPoint(vWheelPos);
        pDamper->SetHorizontalPos(vWheelPos);
    }
}

// 0x002637cc: OrgCarMoveModel::DynamicsFrameUpdate (324 bytes)
void OrgCarMoveModel::DynamicsFrameUpdate() {
    TIMETYPE tDelta = g_pSysInterface->FrameTime - TIMETYPE(m_fPreUpdateTime);
    int iNumIterations = static_cast<int>(static_cast<float>(tDelta) / m_fTimeStep);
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
    CalcRollAndTilt();
    GetMat(m_mMat, m_vHorDir, m_fRollAngle[0], m_fTiltAngle[0]);
}

// 0x00263910: OrgCarMoveModel::DynamicsTimeStep (76 bytes)
void OrgCarMoveModel::DynamicsTimeStep() {
    DampersDynamicsTimeStep();
    UpdateYPos();
    CalcRollAndTilt();
    GetMat(m_mMat, m_vHorDir, m_fRollAngle[0], m_fTiltAngle[0]);
}

// 0x0026395c: OrgCarMoveModel::DampersDynamicsTimeStep (132 bytes)
void OrgCarMoveModel::DampersDynamicsTimeStep() {
    m_bDampersAtMinLen = 0;
    for (CDamper *pDamper = m_Dampers.begin(); pDamper != m_Dampers.end(); pDamper++) {
        pDamper->DynamicsTimeStep(m_fTimeStep);
        if (pDamper->IsDamperAtMinLen()) {
            m_bDampersAtMinLen = 1.0f;
        }
    }
}

// 0x002639e0: OrgCarMoveModel::UpdateYPos (204 bytes)
void OrgCarMoveModel::UpdateYPos() {
    m_vPos[1] = 0.0f;
    for (CDamper *pDamper = m_Dampers.begin(); pDamper != m_Dampers.end(); pDamper++) {
        m_vPos[1] += pDamper->GetUpperYPos();
    }
    m_vPos[1] /= m_Dampers.size();
}

// 0x00263aac: OrgCarMoveModel::CalcRollAndTilt (524 bytes)
void OrgCarMoveModel::CalcRollAndTilt() {
    float fMaxDeltaLRYPos = m_Dampers[eFRONT_RIGHT].GetUpperYPos() - m_Dampers[eFRONT_LEFT].GetUpperYPos();
    if (ZAbs(m_Dampers[eBACK_RIGHT].GetUpperYPos() - m_Dampers[eBACK_LEFT].GetUpperYPos()) > ZAbs(fMaxDeltaLRYPos))
        fMaxDeltaLRYPos = m_Dampers[eBACK_RIGHT].GetUpperYPos() - m_Dampers[eBACK_LEFT].GetUpperYPos();
    float fMaxDeltaFBYPos = m_Dampers[eBACK_LEFT].GetUpperYPos() - m_Dampers[eFRONT_LEFT].GetUpperYPos();
    if (ZAbs(m_Dampers[eBACK_RIGHT].GetUpperYPos() - m_Dampers[eFRONT_RIGHT].GetUpperYPos()) > ZAbs(fMaxDeltaFBYPos))
        fMaxDeltaFBYPos = m_Dampers[eBACK_RIGHT].GetUpperYPos() - m_Dampers[eFRONT_RIGHT].GetUpperYPos();
    m_fRollAngle[1] = fast_atanf(fMaxDeltaLRYPos / m_fLeftRightWheelDistX);
    m_fTiltAngle[1] = fast_atanf(fMaxDeltaFBYPos / m_fFrontBackWheelDistZ);
    m_fRollAngle[1] = m_fRollAngle[1] >= -0.7853980660438538f
        ? ZMIN(m_fRollAngle[1], 0.7853980660438538f)
        : -0.7853980660438538f;
    m_fTiltAngle[1] = m_fTiltAngle[1] >= -0.7853980660438538f
        ? ZMIN(m_fTiltAngle[1], 0.7853980660438538f)
        : -0.7853980660438538f;
    PullToValue(m_fRollAngle[0], m_fRollAngle[0], m_fRollAngle[1],
        g_pSysInterface->DeltaFrameTime * 1.0471973f, 0.0001220703125f);
    PullToValue(m_fTiltAngle[0], m_fTiltAngle[0], m_fTiltAngle[1],
        g_pSysInterface->DeltaFrameTime * 1.0471973f, 0.0001220703125f);
}

// 0x00263cb8: OrgCarMoveModel::GetMat (144 bytes)
void OrgCarMoveModel::GetMat(M33 &mMat, V3 &vDir, float fRollAngle, float fTiltAngle) {
    vDir[1] = 0.0f;
    createmat(mMat, vDir, 0);
    M33 mRoll;
    M33 mTilt;
    LoadRotationAxisAngle(mRoll, &mMat[0], fRollAngle);
    LoadRotationAxisAngle(mTilt, &mMat[6], fTiltAngle);
    mmmul(mMat, mRoll);
    mmmul(mMat, mTilt);
}

// 0x00263d48: OrgCarMoveModel::WheelRadius (28 bytes)
const float OrgCarMoveModel::WheelRadius(uint16 iBoneIndex) const {
    return Vehicle()->BoneDefinitions()[iBoneIndex].Size[1];
}

// 0x00263d64: OrgCarMoveModel::GetWheelOriginalPos (104 bytes)
void OrgCarMoveModel::GetWheelOriginalPos(V3 &vPos, uint16 iBoneIndex) const {
    CopyV3(vPos, Vehicle()->OriginalBones()[iBoneIndex]._Pos);
    vPos[1] -= WheelRadius(iBoneIndex);
}

// 0x00263dcc: OrgCarMoveModel::OnCameraEnter (8 bytes)
void OrgCarMoveModel::OnCameraEnter() {}

// 0x00263dd4: OrgCarMoveModel::OnCameraLeave (8 bytes)
void OrgCarMoveModel::OnCameraLeave() {}

// 0x00263ddc: OrgCarMoveModel::OnDamage (8 bytes)
void OrgCarMoveModel::OnDamage() {}

// 0x00263de4: OrgCarMoveModel::LocalBoneUpdate (20 bytes)
void OrgCarMoveModel::LocalBoneUpdate() {
    TurnWheelsLocal();
}

// 0x004528b0: PullToValue<float, float, float, float, float> (84 bytes)
template <class T, class T0, class T1, class T2, class T3>
bool PullToValue(T &ResVal, const T0 SrcVal, const T1 DestVal, const T2 Delta, const T3 Epsilon) {
    bool bReachedValue = false;
    if (SrcVal > DestVal) {
        ResVal = SrcVal - Delta;
        if (ResVal < DestVal + Epsilon) {
            ResVal = DestVal;
            bReachedValue = true;
        }
    } else if (SrcVal < DestVal) {
        ResVal = SrcVal + Delta;
        if (ResVal > DestVal - Epsilon) {
            ResVal = DestVal;
            bReachedValue = true;
        }
    } else {
        ResVal = DestVal;
        bReachedValue = true;
    }
    return bReachedValue;
}

#if !defined(OPENBLOOD_HOST_TEST)
template bool PullToValue<float, float, float, float, float>(float &, const float, const float, const float, const float);
#endif
