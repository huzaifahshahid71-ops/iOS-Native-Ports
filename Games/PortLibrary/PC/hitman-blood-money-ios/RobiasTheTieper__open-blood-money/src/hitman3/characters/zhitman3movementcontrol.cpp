#include "hitman3/characters/zhitman3movementcontrol.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3camerabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/actions_new.h"
#include "engine/system/cconfiguration.h"
#include "engine/zstdlib/zmath.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/serializerlib/inputstreambase.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

static const float STICK_DEAD_ZONE = 0.0001220703125f;
static const float TURN_COS_ANGLE_CONSTRAINT = 0.99996f;
static const float MOUSE_TURN_COS_ANGLE_CONSTRAINT = 0.99996f;
static const float CONSOLE_TURN_COS_ANGLE_CONSTRAINT = 0.99996f;
static const float GAMEPAD_RECOIL_SCALE = 0.5f;
static const float MOUSE_TURN_SCALE = 0.05f;
static const float fCos15 = 0.966f;
static const float fCos110 = -0.34202f;

static inline void FillVector(V3 &vector, float value) {
    vector[0] = vector[1] = vector[2] = value;
}

static inline bool IsRunPressed(const ZHM3InputControl &input) {
    bool bRun = input.m_bActive && input.m_Movements.m_bRun;
    return bRun;
}

static inline bool IsForceCrouchBit(const ZHitman3 *pHitman) {
    uint8 bSet = (pHitman->GetCurrentStatusExtended() >> 19) & 1;
    return bSet;
}

static inline bool IsForceSneakBit(const ZHitman3 *pHitman) {
    uint8 bSet = (pHitman->GetCurrentStatusExtended() >> 20) & 1;
    return bSet;
}

inline void ZHitman3ControlBase::SetMovementSpeedPrc(float fVal) {
    m_pControl->SetMovementSpeedPrc(fVal);
}

Action::ZHandle a_Stick1h("Stick1h");
Action::ZHandle a_Stick1v("Stick1v");
Action::ZHandle a_Stick2h("Stick2h");
Action::ZHandle a_Stick2v("Stick2v");
Action::ZHandle a_MoveVer("MoveVer");
Action::ZHandle a_MoveHor("MoveHor");
Action::ZHandle a_TurnHor("TurnHor");
Action::ZHandle a_TurnVer("TurnVer");
Action::ZHandle a_CursorLeft("CursorLeft");
Action::ZHandle a_CursorRight("CursorRight");
Action::ZHandle a_CursorUp("CursorUp");
Action::ZHandle a_CursorDown("CursorDown");
Action::ZHandle a_UseGameController("UseGameController");

#define UsesGamepadMovement() a_UseGameController.Digital()

int g_SmartCam = 1;
V2 g_SuperDuperInputVect = { 0.0f, 0.0f };
float g_fZoomInputScale = 1.0f;

// 0x00362830: ZHM3MovementControl::ZHM3MovementControl (176 bytes)
ZHM3MovementControl::ZHM3MovementControl() {
    m_vTurnMultiplier[0] = m_vTurnMultiplier[1] = 1.0f;
    CreateControls();
    m_pTurnEaseInOut = new CEaseInOut(0.05f, 1.0f, 3.5f);
    m_fMovementSpeedPrc = 0.0f;
    m_bDisableMovement = false;
    m_bStrafeModeActive = false;
    m_bNoTurnStrafeMode = false;
    m_bForceFaceCamera = false;
    FillVector(m_vMoveSpeed, m_fMovementSpeedPrc);
}

// 0x003628e0: ZHM3MovementControl::~ZHM3MovementControl (76 bytes)
ZHM3MovementControl::~ZHM3MovementControl() {
    TerminateControls();
    delete m_pTurnEaseInOut;
}

// 0x0036292c: ZHM3MovementControl::Init (24 bytes)
void ZHM3MovementControl::Init() {
    SetMovementControlType(eHM3ThirPerson);
}

// 0x00362944: ZHM3MovementControl::CreateControls (152 bytes)
void ZHM3MovementControl::CreateControls() {
    m_pControlMouseStrafe = new ZHitman3ControlMouseStrafe(this);
    m_pControlMouse = new ZHitman3ControlMouse(this);
    m_pControlConsoleStrafe = new ZHitman3ControlConsoleStrafe(this);
    m_pControlConsole = new ZHitman3ControlConsole(this);
}

// 0x003629dc: ZHM3MovementControl::TerminateControls (100 bytes)
void ZHM3MovementControl::TerminateControls() {
    if (m_pControlMouse) {
        delete m_pControlMouse;
    }
    if (m_pControlMouseStrafe) {
        delete m_pControlMouseStrafe;
    }
    if (m_pControlConsole) {
        delete m_pControlConsole;
    }
}

// 0x00362a40: ZHM3MovementControl::Update (68 bytes)
OBM_FN void ZHM3MovementControl::Update() {
    m_pTurnEaseInOut->Update();
    if (m_pCurrentControl) {
        m_pCurrentControl->Update();
    }
}

// 0x00362a84: ZHM3MovementControl::UpdateMovementSpeedMult (48 bytes)
void ZHM3MovementControl::UpdateMovementSpeedMult() {
    if (m_pCurrentControl) {
        m_pCurrentControl->UpdateMovementSpeedMult();
    }
}

// 0x00362ab4: ZHM3MovementControl::UpdateMovementStatus (60 bytes)
void ZHM3MovementControl::UpdateMovementStatus() {
    if (!m_bDisableMovement && m_pCurrentControl) {
        m_pCurrentControl->SetHitmanMovementStatus();
    }
}

// 0x00362af0: ZHM3MovementControl::SetTurn (36 bytes)
OBM_FN void ZHM3MovementControl::SetTurn(V2 &v0) {
    m_vTurn[0] = v0[0] * m_vTurnMultiplier[0];
    m_vTurn[1] = v0[1] * m_vTurnMultiplier[1];
}

// 0x00362b14: ZHM3MovementControl::SetMovementControlType (124 bytes)
OBM_FN void ZHM3MovementControl::SetMovementControlType(EMovementType eType) {
    switch (eType) {
    case eHM3FirstPerson:
        m_pCurrentControl = UsesGamepadMovement() ? static_cast<ZHitman3ControlBase *>(m_pControlConsoleStrafe) : m_pControlMouseStrafe;
        break;
    case eHM3ThirPerson:
        m_pCurrentControl = UsesGamepadMovement() ? static_cast<ZHitman3ControlBase *>(m_pControlConsole) : m_pControlMouse;
        break;
    }
    m_pCurrentControl->Activate();
}

static inline bool IsForceCrouch(const ZHitman3 *pHitman) {
    return (pHitman->m_CurrentStatusExtended & STATUSEXT_ForceCrouch) != 0;
}

// 0x00362b90: ZHM3MovementControl::GetMovementSpeedPrc (156 bytes)
float ZHM3MovementControl::GetMovementSpeedPrc() const {
    if (GetHM3GameData()->GetHitman()->IsSneakingMode(true)
        && ZGEOM::RefToPtr(GetHM3GameData()->GetHitman()->m_rNearestFrontEnemy)) {
        return 1.0f;
    }
    if (GetHM3GameData()->GetHitman()->IsDragging()) {
        return 0.0f;
    }
    if (!IsForceCrouch(GetHM3GameData()->GetHitman())) {
        return m_fMovementSpeedPrc;
    }
    return 0.0f;
}

// 0x00362c2c: ZHM3MovementControl::GetTurnHitmanFaceCameraDirection (40 bytes)
bool ZHM3MovementControl::GetTurnHitmanFaceCameraDirection() const {
    return m_pCurrentControl->GetTurnHitmanFaceCameraDirection();
}

// 0x00362c54: ZHM3MovementControl::LoadObject (292 bytes)
void ZHM3MovementControl::LoadObject(IInputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        stream.Exchange("m_bDisableMovement", m_bDisableMovement);
        stream.Exchange("m_fMovementSpeedPrc", m_fMovementSpeedPrc);
        stream.Exchange("m_bStrafeModeActive", m_bStrafeModeActive);
        stream.Exchange("m_bNoTurnStrafeMode", m_bNoTurnStrafeMode);
        stream.Exchange("m_bForceFaceCamera", m_bForceFaceCamera);
        stream.Exchange("m_fTurnToWalkAngle", m_fTurnToWalkAngle);
        m_pControlMouseStrafe->LoadObject(stream);
        m_pControlMouse->LoadObject(stream);
        m_pControlConsoleStrafe->LoadObject(stream);
        m_pControlConsole->LoadObject(stream);
        m_pTurnEaseInOut->LoadObject(stream);
    }
}

// 0x00362d78: ZHM3MovementControl::SaveObject (476 bytes)
void ZHM3MovementControl::SaveObject(IOutputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        bool &bDisableMovement = m_bDisableMovement;
        float &fMovementSpeedPrc = m_fMovementSpeedPrc;
        bool &bStrafeModeActive = m_bStrafeModeActive;
        bool &bNoTurnStrafeMode = m_bNoTurnStrafeMode;
        bool &bForceFaceCamera = m_bForceFaceCamera;
        float &fTurnToWalkAngle = m_fTurnToWalkAngle;
        stream.Exchange(stream.GetToken("m_bDisableMovement"), bDisableMovement);
        stream.Exchange(stream.GetToken("m_fMovementSpeedPrc"), fMovementSpeedPrc);
        stream.Exchange(stream.GetToken("m_bStrafeModeActive"), bStrafeModeActive);
        stream.Exchange(stream.GetToken("m_bNoTurnStrafeMode"), bNoTurnStrafeMode);
        stream.Exchange(stream.GetToken("m_bForceFaceCamera"), bForceFaceCamera);
        stream.Exchange(stream.GetToken("m_fTurnToWalkAngle"), fTurnToWalkAngle);
        m_pControlMouseStrafe->SaveObject(stream);
        m_pControlMouse->SaveObject(stream);
        m_pControlConsoleStrafe->SaveObject(stream);
        m_pControlConsole->SaveObject(stream);
        m_pTurnEaseInOut->SaveObject(stream);
    }
}

// 0x00362f54: ZHitman3ControlBase::ZHitman3ControlBase (60 bytes)
ZHitman3ControlBase::ZHitman3ControlBase(ZHM3MovementControl *pControl) {
    m_pControl = pControl;
    g_SuperDuperInputVect[0] = g_SuperDuperInputVect[1] = 0.0f;
    g_fZoomInputScale = 1.0f;
}

// 0x00362f90: ZHitman3ControlBase::SetHitmanMovementStatus (552 bytes)
void ZHitman3ControlBase::SetHitmanMovementStatus() {
    int32 *pCurrentStatus = &GetHM3GameData()->GetHitman()->m_CurrentStatus;
    uint32 *pCurrentStatusExt = &GetHM3GameData()->GetHitman()->m_CurrentStatusExtended;
    if (m_vMove[1] > STICK_DEAD_ZONE) {
        *pCurrentStatus |= PLAYER_STATUS_Walking;
        if (GetHM3GameData()->GetHitman()->ActionRun() && GetHM3GameData()->GetHitman()->IsRunAllowed()) {
            *pCurrentStatus |= PLAYER_STATUS_Running;
        }
    } else if (m_vMove[1] < -STICK_DEAD_ZONE) {
        *pCurrentStatus |= PLAYER_STATUS_Walking | PLAYER_STATUS_Backward;
        if (GetHM3GameData()->GetHitman()->ActionRun() && GetHM3GameData()->GetHitman()->IsRunAllowed()) {
            *pCurrentStatus |= PLAYER_STATUS_Running;
        }
    }
    if (m_vMove[0] < -STICK_DEAD_ZONE) {
        *pCurrentStatus |= PLAYER_STATUS_StrafeLeft;
        if (GetHM3GameData()->GetHitman()->ActionRun() && GetHM3GameData()->GetHitman()->IsRunAllowed()) {
            *pCurrentStatus |= PLAYER_STATUS_Running;
            if (ZAbs(m_vMove[1]) > STICK_DEAD_ZONE) {
                *pCurrentStatus |= PLAYER_STATUS_StrafeLeft;
            } else {
                *pCurrentStatusExt |= 4;
            }
        }
    }
    if (m_vMove[0] > STICK_DEAD_ZONE) {
        *pCurrentStatus |= PLAYER_STATUS_StrafeRight;
        if (GetHM3GameData()->GetHitman()->ActionRun() && GetHM3GameData()->GetHitman()->IsRunAllowed()) {
            *pCurrentStatus |= PLAYER_STATUS_Running;
            if (ZAbs(m_vMove[1]) > STICK_DEAD_ZONE) {
                *pCurrentStatus |= PLAYER_STATUS_StrafeRight;
            } else {
                *pCurrentStatusExt |= 8;
            }
        }
    }
}

// 0x003631b8: ZHitman3ControlBase::SetTurn (296 bytes)
OBM_FN void ZHitman3ControlBase::SetTurn(V2 &vTurn) {
    if (UsesGamepadMovement()) {
        if (v2len(vTurn) != 0.0f) {
            v2scalar(vTurn, m_pControl->m_pTurnEaseInOut->GetValue());
            m_pControl->m_pTurnEaseInOut->SetActive(true);
        } else {
            m_pControl->m_pTurnEaseInOut->SetActive(false);
        }
    }
    V2 vScale;
    vScale[0] = GetRecoilScaleX();
    vScale[1] = GetRecoilScaleY();
    if (UsesGamepadMovement()) {
        vScale[0] *= GAMEPAD_RECOIL_SCALE;
        vScale[1] *= GAMEPAD_RECOIL_SCALE;
    }
    GetHM3GameData()->GetHitman()->AddRecoil(vTurn, vScale);
    m_pControl->SetTurn(vTurn);
    float fTurnSpeed = ZAbs(vTurn[0]);
    SetTurnSpeed(fTurnSpeed);
}

// 0x003632e0: ZHitman3ControlBase::GetCameraVector (104 bytes)
void ZHitman3ControlBase::GetCameraVector(V3 &v0) {
    ZHM3Camera *pCamera = GetHM3GameData()->GetHitman()->m_pCameraControl;
    if (!pCamera) {
        vreset(v0);
        return;
    }
    ZHM3CameraBase *pCurrentCamera = pCamera->GetCurrentCamera();
    if (pCurrentCamera) {
        pCurrentCamera->GetCameraRotVector(v0);
        v0[1] = 0.0f;
    }
}

// 0x00363348: ZHitman3ControlBase::CalcSetMoveSpeedFromVect (180 bytes)
void ZHitman3ControlBase::CalcSetMoveSpeedFromVect(M33 &m0, V3 &vRes, V2 &vMove) {
    V3 vCamera;
    GetCameraVector(vCamera);
    createmat(m0, vCamera, 0);
    vRes[0] = vMove[0];
    vRes[1] = 0.0f;
    vRes[2] = vMove[1];
    vmmul(vRes, m0);
    vnorm(vRes);
    vneg(vRes);
    float fMoveSpeedX = vRes[0];
    float fMoveSpeedY = vRes[1];
    float fMoveSpeedZ = vRes[2];
    float *vMoveSpeed = m_pControl->m_vMoveSpeed;
    zmath::vset(vMoveSpeed, fMoveSpeedX, fMoveSpeedY, fMoveSpeedZ);
}

// 0x003633fc: ZHitman3ControlBase::SetTurnSpeed (20 bytes)
void ZHitman3ControlBase::SetTurnSpeed(float fTurnSpeed) {
    GetHM3GameData()->GetHitman()->m_fTurnSpeed = fTurnSpeed;
}

// 0x00363410: ZHitman3ControlBase::GetTurnHitmanFaceCameraDirection (168 bytes)
bool ZHitman3ControlBase::GetTurnHitmanFaceCameraDirection() const {
    bool bFaceCamera = false;
    if (GetHM3GameData()->GetHitman()->IsAiming()
        || GetHM3GameData()->GetHitman()->CurrentLnkActionId() == HITMANACTION_ThrowItem
        || m_pControl->m_bForceFaceCamera
        || GetHM3GameData()->GetHitman()->m_pHumanShieldTarget) {
        bFaceCamera = true;
    }
    return bFaceCamera;
}

// 0x003634b8: ZHitman3ControlTurnCalcFacingBase::ZHitman3ControlTurnCalcFacingBase (16 bytes)
ZHitman3ControlTurnCalcFacingBase::ZHitman3ControlTurnCalcFacingBase(ZHM3MovementControl *pControl) {
    m_pHitman = static_cast<ZHitman3 *>(pControl);
}

// 0x003634c8: ZHitman3ControlTurnCalcFacingBase::CalcTurnSpeedFromVector (476 bytes)
void ZHitman3ControlTurnCalcFacingBase::CalcTurnSpeedFromVector(float *vTurnToVector, float fCosAngleConstraint) {
    M33 m0;
    V3 p0;
    m_pHitman->GetRootTM(m0, p0);
    vnorm(vTurnToVector);
    float fCosAngle = ZDot(m0, vTurnToVector);
    if (fCosAngle < fCosAngleConstraint) {
        float fTurnSpeed = safe_acos(fCosAngle);
        V3 vUp;
        vcross(vUp, m0, vTurnToVector);
        if (vUp[1] > 0.0f) {
            m_pHitman->m_CurrentStatus |= PLAYER_STATUS_TurnRight;
        } else {
            m_pHitman->m_CurrentStatus |= PLAYER_STATUS_TurnLeft;
        }
        fTurnSpeed = fTurnSpeed * 6.2831855f;
        if (vUp[1] > 0.0f) {
            fTurnSpeed = -fTurnSpeed;
        }
        m_pHitman->m_fTurnSpeed = fTurnSpeed;
        if (fCosAngle < -0.38268343f && !m_pHitman->IsAiming()) {
            if (fTurnSpeed > 0.0f) {
                m_pHitman->m_CurrentStatusExtended |= STATUSEXT_Turn180Left;
            } else {
                m_pHitman->m_CurrentStatusExtended |= STATUSEXT_Turn180Right;
            }
        } else if (fCosAngle < 0.38267f) {
            if (fTurnSpeed >= STICK_DEAD_ZONE) {
                m_pHitman->m_CurrentStatusExtended |= STATUSEXT_TurnLeft90;
            } else {
                m_pHitman->m_CurrentStatusExtended |= STATUSEXT_TurnRight90;
            }
        }
    } else {
        m_pHitman->m_fTurnSpeed = 0.0f;
    }
}

// 0x003636a4: ZHitman3ControlTurnCalcFacingBase::SetupStrafeBitsTurnAround (360 bytes)
void ZHitman3ControlTurnCalcFacingBase::SetupStrafeBitsTurnAround(V2 &vMove, V3 &vTurnTo) {
    float fAngle = GetAngle(vMove[1], -vMove[0]);
    if (fAngle > 3.1415927f) {
        fAngle = fAngle - 3.1415927f + -3.1415927f;
    }
    float fAbsAngle = ZAbs(fAngle);
    if (fAbsAngle <= 0.78539807f) {
        m_pHitman->m_CurrentStatus |= PLAYER_STATUS_Walking;
    }
    if (fAbsAngle >= 2.356194f) {
        vneg(vTurnTo);
        m_pHitman->m_CurrentStatus |= PLAYER_STATUS_Walking | PLAYER_STATUS_Backward;
    }
    if (fAngle > 0.78539807f && fAngle < 2.356194f) {
        float fSide = vTurnTo[0];
        vTurnTo[0] = vTurnTo[2];
        vTurnTo[2] = -fSide;
        m_pHitman->m_CurrentStatus |= PLAYER_STATUS_StrafeLeft;
    } else if (fAngle < -0.78539807f && fAngle > -2.356194f) {
        float fSide = vTurnTo[2];
        m_pHitman->m_CurrentStatus |= PLAYER_STATUS_StrafeRight;
        vTurnTo[2] = vTurnTo[0];
        vTurnTo[0] = -fSide;
    }
}

// 0x0036380c: ZHitman3ControlMouseBase::ZHitman3ControlMouseBase (52 bytes)
ZHitman3ControlMouseBase::ZHitman3ControlMouseBase(ZHM3MovementControl *pControl) : ZHitman3ControlBase(pControl) {
    m_iMovementSpeedVal = 0;
}

// 0x00363840: ZHitman3ControlMouseBase::Activate (72 bytes)
void ZHitman3ControlMouseBase::Activate() {
    m_iMovementSpeedVal = static_cast<int32>(m_pControl->GetMovementSpeedPrc() * 4.0f);
    m_fDesiredMovementSpeedPrc = 0.0f;
}

// 0x00363888: ZHitman3ControlMouseBase::Update (8 bytes)
void ZHitman3ControlMouseBase::Update() {}

// 0x00363890: ZHitman3ControlMouseBase::UpdateMovementSpeedMult (500 bytes)
void ZHitman3ControlMouseBase::UpdateMovementSpeedMult() {
    if (!GetHM3GameData()->GetHitman()->IsRunAllowed()) {
        m_iMovementSpeedVal = 0;
    } else {
        bool bForceRun = false;
        if ((GetHM3GameData()->GetHitman()->IsCrouchSneakingMode(true)
                && (GetHM3GameData()->GetHitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Locomotion)
                && !IsForceCrouchBit(GetHM3GameData()->GetHitman()))
            || IsForceSneakBit(GetHM3GameData()->GetHitman())) {
            bForceRun = true;
        }
        GetHM3GameData()->GetHitman()->IsCrouchSneakingMode(true);
        if (g_pSysInterface->m_bUseGameController) {
            m_fDesiredMovementSpeedPrc = 0.0f;
        } else {
            ZHM3InputControl &input = *GetHM3GameData()->GetHitman();
            if ((IsRunPressed(input) && !GetHM3GameData()->GetHitman()->IsCrouchSneakingMode(true)) || bForceRun) {
                m_fDesiredMovementSpeedPrc = 1.0f;
            } else {
                m_fDesiredMovementSpeedPrc = 0.0f;
            }
        }
        float fDiff = m_fDesiredMovementSpeedPrc - m_pControl->GetMovementSpeedPrc();
        if (fDiff > STICK_DEAD_ZONE) {
            fDiff = fDiff * g_pSysInterface->DeltaFrameTime * 3.0f;
        } else if (fDiff < -STICK_DEAD_ZONE) {
            fDiff = fDiff * g_pSysInterface->DeltaFrameTime * 8.0f;
        }
        float fNewSpeedPrc = m_pControl->GetMovementSpeedPrc() + fDiff;
        m_pControl->m_fMovementSpeedPrc = fNewSpeedPrc >= 0.0f ? ZMIN(fNewSpeedPrc, 1.0f) : 0.0f;
    }
}

// 0x00363a84: ZHitman3ControlMouseStrafe::ZHitman3ControlMouseStrafe (48 bytes)
ZHitman3ControlMouseStrafe::ZHitman3ControlMouseStrafe(ZHM3MovementControl *pControl) : ZHitman3ControlMouseBase(pControl) {}

// 0x00363ab4: ZHitman3ControlMouseStrafe::SetHitmanMovementStatus (20 bytes)
void ZHitman3ControlMouseStrafe::SetHitmanMovementStatus() {
    ZHitman3ControlBase::SetHitmanMovementStatus();
}

// 0x00363ac8: ZHitman3ControlMouseStrafe::Update (48 bytes)
void ZHitman3ControlMouseStrafe::Update() {
    ZHitman3ControlMouseBase::Update();
    UpdateTurn();
    UpdateMovement();
}

// 0x00363af8: ZHitman3ControlMouseStrafe::UpdateTurn (504 bytes)
OBM_FN void ZHitman3ControlMouseStrafe::UpdateTurn() {
    CConfiguration *pConfiguration = g_pSysInterface->GetConfiguration();
    float fMouseSpeedX;
    if (pConfiguration->m_bInvertHorizontal[0]) {
        fMouseSpeedX = -pConfiguration->m_fMouseSpeed;
    } else {
        fMouseSpeedX = pConfiguration->m_fMouseSpeed;
    }
    float fMouseSpeedY;
    if (pConfiguration->m_bInvertVertical[0]) {
        fMouseSpeedY = -pConfiguration->m_fMouseSpeed;
    } else {
        fMouseSpeedY = pConfiguration->m_fMouseSpeed;
    }
    if (g_fZoomInputScale > 1.0f) {
        g_fZoomInputScale = 1.0f;
    }
    if (g_fZoomInputScale < 0.1f) {
        g_fZoomInputScale = 1.0f;
    }
    V2 vTurn;
    vTurn[0] = a_TurnHor.Analog() * g_fZoomInputScale * fMouseSpeedX;
    vTurn[0] *= MOUSE_TURN_SCALE;
    vTurn[1] = a_TurnVer.Analog() * g_fZoomInputScale * fMouseSpeedY;
    vTurn[1] *= MOUSE_TURN_SCALE;
    g_SuperDuperInputVect[0] = a_TurnHor.Analog();
    g_SuperDuperInputVect[1] = a_TurnVer.Analog();
    if (!GetHM3GameData()->GetHitman()->m_bActive) {
        vTurn[0] = 0.0f;
        vTurn[1] = 0.0f;
    }
    SetTurn(vTurn);
    if (vTurn[0] > STICK_DEAD_ZONE) {
        GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_TurnRight;
    } else if (vTurn[0] < -STICK_DEAD_ZONE) {
        GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_TurnLeft;
    }
}

// 0x00363cf0: ZHitman3ControlMouseStrafe::UpdateMovement (124 bytes)
void ZHitman3ControlMouseStrafe::UpdateMovement() {
    M33 mCamera;
    V3 vMoveVector;
    m_vMove[0] = a_MoveHor.Analog();
    m_vMove[1] = a_MoveVer.Analog();
    if (!GetHM3GameData()->GetHitman()->m_bActive) {
        m_vMove[0] = 0.0f;
        m_vMove[1] = 0.0f;
    }
    CalcSetMoveSpeedFromVect(mCamera, vMoveVector, m_vMove);
}

// 0x00363d6c: ZHitman3ControlMouseStrafe::GetCameraVector (100 bytes)
void ZHitman3ControlMouseStrafe::GetCameraVector(V3 &v0) {
    ZHM3CameraBase *pCurrentCamera = GetHM3GameData()->GetHitman()->m_pCameraControl->GetCurrentCamera();
    if (pCurrentCamera) {
        pCurrentCamera->GetCameraRotVector(v0);
        v0[1] = 0.0f;
        vneg(v0);
    }
}

// 0x00363dd0: ZHitman3ControlMouseStrafe::SetTurnSpeed (92 bytes)
void ZHitman3ControlMouseStrafe::SetTurnSpeed(float fTurnSpeed) {
    float fFrameTime = ZMAX(ZMIN(g_pSysInterface->DeltaFrameTime, 1.0f), 0.001f);
    ZHitman3ControlBase::SetTurnSpeed(fTurnSpeed * (0.01f / fFrameTime));
}

// 0x00363e2c: ZHitman3ControlMouse::ZHitman3ControlMouse (72 bytes)
ZHitman3ControlMouse::ZHitman3ControlMouse(ZHM3MovementControl *pControl) : ZHitman3ControlMouseBase(pControl), ZHitman3ControlTurnCalcFacingBase(pControl) {}

// 0x00363e74: ZHitman3ControlMouse::Update (368 bytes)
void ZHitman3ControlMouse::Update() {
    ZHitman3ControlMouseBase::Update();
    SetTurnSpeed(0.0f);
    m_vMove[0] = a_MoveHor.Analog();
    m_vMove[1] = a_MoveVer.Analog();
    if (!GetHM3GameData()->GetHitman()->m_bActive) {
        m_vMove[0] = 0.0f;
        m_vMove[1] = 0.0f;
    }
    m_fStick1Length = ZSqrt(m_vMove[0] * m_vMove[0] + m_vMove[1] * m_vMove[1]);
    if (ZAbs(m_fStick1Length) > STICK_DEAD_ZONE) {
        m_fStick1Angle = atan2f(m_vMove[0] / m_fStick1Length, m_vMove[1] / m_fStick1Length);
    } else {
        m_fStick1Angle = 0.0f;
    }
    m_fStick1Length = ZMIN(m_fStick1Length, 0.5f);
    if (m_pControl->m_bDisableMovement) {
        m_vMove[0] = 0.0f;
        m_vMove[1] = 0.0f;
        m_fStick1Length = 0.0f;
    }
    UpdateTurn();
    if (g_SmartCam) {
        ZHM3CameraBase *pCurrentCamera = GetHM3GameData()->GetHitman()->m_pCameraControl->GetCurrentCamera();
        if (!pCurrentCamera) {
            return;
        }
        pCurrentCamera->UpdateInput();
        V2 vTurn = { 0.0f, 0.0f };
        SetTurn(vTurn);
    }
    UpdateMovement();
}

// 0x00363fe4: ZHitman3ControlMouse::UpdateTurn (256 bytes)
void ZHitman3ControlMouse::UpdateTurn() {
    CConfiguration *pConfiguration = g_pSysInterface->GetConfiguration();
    float fMouseSpeedX;
    if (pConfiguration->m_bInvertHorizontal[0]) {
        fMouseSpeedX = -pConfiguration->m_fMouseSpeed;
    } else {
        fMouseSpeedX = pConfiguration->m_fMouseSpeed;
    }
    float fMouseSpeedY;
    if (pConfiguration->m_bInvertVertical[0]) {
        fMouseSpeedY = -pConfiguration->m_fMouseSpeed;
    } else {
        fMouseSpeedY = pConfiguration->m_fMouseSpeed;
    }
    V2 vTurn;
    vTurn[0] = a_TurnHor.Analog() * fMouseSpeedX * MOUSE_TURN_SCALE;
    vTurn[1] = a_TurnVer.Analog() * fMouseSpeedY * MOUSE_TURN_SCALE;
    if (!GetHM3GameData()->GetHitman()->m_bActive) {
        vTurn[0] = 0.0f;
        vTurn[1] = 0.0f;
    }
    SetTurn(vTurn);
}

// 0x003640e4: ZHitman3ControlMouse::UpdateMovement (8 bytes)
void ZHitman3ControlMouse::UpdateMovement() {}

// 0x003640ec: ZHitman3ControlMouse::SetHitmanMovementStatus (484 bytes)
void ZHitman3ControlMouse::SetHitmanMovementStatus() {
    V3 v1;
    M33 m0;
    V3 v2;
    vreset(m_pControl->m_vMoveSpeed);
    if (m_pControl->m_bStrafeModeActive) {
        SetHitmanMovementStatusStrafe();
    } else if (m_fStick1Length < STICK_DEAD_ZONE) {
        SetHitmanMovementStatusStandStill();
    } else {
        CalcSetMoveSpeedFromVect(m0, v2, m_vMove);
        v3copy(v1, v2);
        vneg(v1);
        if (m_pControl->m_bNoTurnStrafeMode) {
            SetHitmanMovementStatusNoTurnStrafeMode(v1);
        } else {
            if (GetTurnHitmanFaceCameraDirection()) {
                SetupStrafeBitsTurnAround(m_vMove, v1);
            } else {
                if (!vIsZero(v2)) {
                    GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_Walking;
                }
            }
            CalcTurnSpeedFromVector(v1, MOUSE_TURN_COS_ANGLE_CONSTRAINT);
            mreset(m0);
            GetHM3GameData()->GetHitman()->GetRootMat(m0);
            if (ZDot(m0, v1) < m_pControl->m_fTurnToWalkAngle) {
                GetHM3GameData()->GetHitman()->m_CurrentStatus &= ~PLAYER_STATUS_Walking;
            }
        }
    }
}

// 0x003642d0: ZHitman3ControlMouse::SetHitmanMovementStatusStrafe (236 bytes)
void ZHitman3ControlMouse::SetHitmanMovementStatusStrafe() {
    int32 &status = GetHM3GameData()->GetHitman()->m_CurrentStatus;
    if (m_vMove[1] > STICK_DEAD_ZONE) {
        status |= PLAYER_STATUS_Walking;
    } else if (m_vMove[1] < -STICK_DEAD_ZONE) {
        status |= PLAYER_STATUS_Walking | PLAYER_STATUS_Backward;
    }
    if (m_vMove[0] < -STICK_DEAD_ZONE) {
        status |= PLAYER_STATUS_StrafeLeft;
    } else if (m_vMove[0] > STICK_DEAD_ZONE) {
        status |= PLAYER_STATUS_StrafeRight;
    }
    V3 vCameraVector;
    GetCameraVector(vCameraVector);
    CalcTurnSpeedFromVector(vCameraVector, TURN_COS_ANGLE_CONSTRAINT);
}

// 0x003643bc: ZHitman3ControlMouse::SetHitmanMovementStatusNoTurnStrafeMode (308 bytes)
void ZHitman3ControlMouse::SetHitmanMovementStatusNoTurnStrafeMode(V3 &v0) {
    M33 m0;
    V3 p0;
    V3 v1;
    GetHM3GameData()->GetHitman()->GetRootTM(m0, p0);
    float fCosAngle = ZDot(m0, v0);
    vcross(v1, m0, v0);
    if (fCosAngle > 0.38267f) {
        GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_Walking;
    } else if (fCosAngle < -0.38268343f) {
        GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_Walking | PLAYER_STATUS_Backward;
    }
    if (fCosAngle < 0.9239f && fCosAngle > -0.9238795f) {
        if (v1[1] > 0.0f) {
            GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_StrafeRight;
        } else {
            GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_StrafeLeft;
        }
    }
}

// 0x003644f0: ZHitman3ControlMouse::SetHitmanMovementStatusStandStill (272 bytes)
void ZHitman3ControlMouse::SetHitmanMovementStatusStandStill() {
    if (GetHM3GameData()->GetHitman()->IsAiming()
        || GetTurnHitmanFaceCameraDirection()) {
        float fTurnToAngleLimit = GetTurnHitmanFaceCameraDirection() ? fCos15 : fCos110;
        V3 v0;
        M33 m0;
        GetCameraVector(v0);
        mreset(m0);
        GetHM3GameData()->GetHitman()->GetRootMat(m0);
        if (ZDot(m0, v0) < fTurnToAngleLimit) {
            CalcTurnSpeedFromVector(v0, MOUSE_TURN_COS_ANGLE_CONSTRAINT);
        }
    }
}

// 0x00364600: ZHitman3ControlMouse::SetTurn (20 bytes)
void ZHitman3ControlMouse::SetTurn(V2 &vTurn) {
    ZHitman3ControlBase::SetTurn(vTurn);
}

// 0x00364614: ZHitman3ControlConsoleStrafe::ZHitman3ControlConsoleStrafe (48 bytes)
ZHitman3ControlConsoleStrafe::ZHitman3ControlConsoleStrafe(ZHM3MovementControl *pControl) : ZHitman3ControlBase(pControl) {}

// 0x00364644: ZHitman3ControlConsoleStrafe::Update (640 bytes)
void ZHitman3ControlConsoleStrafe::Update() {
    m_vStick1[0] = a_Stick1h.Analog();
    m_vStick1[1] = a_Stick1v.Analog();
    if (!GetHM3GameData()->GetHitman()->m_bActive) {
        m_vStick1[0] = 0.0f;
        m_vStick1[1] = 0.0f;
    }
    m_fStick1Length = ZSqrt(m_vStick1[0] * m_vStick1[0] + m_vStick1[1] * m_vStick1[1]);
    if (ZAbs(m_fStick1Length) <= STICK_DEAD_ZONE) {
        m_fStick1Angle = 0.0f;
    } else {
        m_fStick1Angle = atan2f(m_vStick1[0] / m_fStick1Length, m_vStick1[1] / m_fStick1Length);
    }
    CConfiguration *pConfiguration = g_pSysInterface->GetConfiguration();
    float fStickScaleX;
    if (pConfiguration->m_bInvertHorizontal[0]) {
        fStickScaleX = -pConfiguration->m_fMouseSpeed;
    } else {
        fStickScaleX = pConfiguration->m_fMouseSpeed;
    }
    float fStickScaleY;
    if (pConfiguration->m_bInvertVertical[0]) {
        fStickScaleY = -pConfiguration->m_fMouseSpeed;
    } else {
        fStickScaleY = pConfiguration->m_fMouseSpeed;
    }
    if (g_fZoomInputScale > 1.0f) {
        g_fZoomInputScale = 1.0f;
    }
    if (g_fZoomInputScale < 0.1f) {
        g_fZoomInputScale = 1.0f;
    }
    m_vStick2[0] = a_Stick2h.Analog() * fStickScaleX * g_fZoomInputScale;
    m_vStick2[1] = a_Stick2v.Analog() * fStickScaleY * g_fZoomInputScale;
    g_SuperDuperInputVect[0] = a_Stick2h.Analog();
    g_SuperDuperInputVect[1] = a_Stick2v.Analog();
    if (!GetHM3GameData()->GetHitman()->m_bActive) {
        m_vStick2[0] = 0.0f;
        m_vStick2[1] = 0.0f;
    }
    m_fStick2Length = ZSqrt(m_vStick2[0] * m_vStick2[0] + m_vStick2[1] * m_vStick2[1]);
    if (ZAbs(m_fStick2Length) <= STICK_DEAD_ZONE) {
        m_fStick2Angle = 0.0f;
    } else {
        m_fStick2Angle = atan2f(m_vStick2[0] / m_fStick2Length, m_vStick2[1] / m_fStick2Length);
    }
    UpdateTurn();
    UpdateMovement();
}

// 0x003648c4: ZHitman3ControlConsoleStrafe::UpdateTurn (232 bytes)
void ZHitman3ControlConsoleStrafe::UpdateTurn() {
    SetMovementSpeedPrc(GetMovementSpeedPrc());
    if (m_fStick2Angle > DegToRad(45.0f) && m_fStick2Angle < DegToRad(135.0f)) {
        GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_TurnRight;
    }
    if (m_fStick2Angle < DegToRad(-45.0f) && m_fStick2Angle > DegToRad(-135.0f)) {
        GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_TurnLeft;
    }
    SetTurn(m_vStick2);
}

// 0x003649ac: ZHitman3ControlConsoleStrafe::GetMovementSpeedPrc (108 bytes)
float ZHitman3ControlConsoleStrafe::GetMovementSpeedPrc() {
    bool bRunAllowed = GetHM3GameData()->GetHitman()->IsRunAllowed();
    if (!bRunAllowed) {
        return 0.6f;
    }
    return ZMAX(m_fStick1Length - 0.6f, 0.0f) * 2.5f;
}

// 0x00364a18: ZHitman3ControlConsoleStrafe::UpdateMovement (312 bytes)
void ZHitman3ControlConsoleStrafe::UpdateMovement() {
    V3 v0;
    M33 m0;
    if ((m_vStick1[0] > STICK_DEAD_ZONE && m_fStick1Angle > 0.39269903f && m_fStick1Angle < 2.748893f)
        || (m_fStick1Angle < -0.39269903f && m_fStick1Angle > -2.748893f)) {
        m_vMove[0] = m_vStick1[0];
    } else {
        m_vMove[0] = 0.0f;
    }
    if ((m_vStick1[1] > STICK_DEAD_ZONE && m_fStick1Angle < 1.178097f && m_fStick1Angle > -1.178097f)
        || m_fStick1Angle < -1.9634951f || m_fStick1Angle > 1.9634951f) {
        m_vMove[1] = -m_vStick1[1];
    } else {
        m_vMove[1] = 0.0f;
    }
    CalcSetMoveSpeedFromVect(m0, v0, m_vMove);
}

// 0x00364b50: ZHitman3ControlConsoleStrafe::GetCameraVector (100 bytes)
void ZHitman3ControlConsoleStrafe::GetCameraVector(V3 &v0) {
    ZHM3CameraBase *pCurrentCamera = GetHM3GameData()->GetHitman()->m_pCameraControl->GetCurrentCamera();
    if (pCurrentCamera) {
        pCurrentCamera->GetCameraRotVector(v0);
        v0[1] = 0.0f;
        vneg(v0);
    }
}

// 0x00364bb4: ZHitman3ControlConsoleStrafe::SetTurn (152 bytes)
void ZHitman3ControlConsoleStrafe::SetTurn(V2 &vTurn) {
    float fTurnScale = 1.0f;
    if (g_pSysInterface->Get_TimeMultiplier() < fTurnScale) {
        fTurnScale /= g_pSysInterface->Get_TimeMultiplier();
    }
    vTurn[0] = vTurn[0] * fTurnScale * 2.5f;
    ZHitman3ControlBase::SetTurn(vTurn);
}

// 0x00364c4c: ZHitman3ControlConsole::ZHitman3ControlConsole (76 bytes)
ZHitman3ControlConsole::ZHitman3ControlConsole(ZHM3MovementControl *pControl) : ZHitman3ControlBase(pControl), ZHitman3ControlTurnCalcFacingBase(pControl), m_fMovementStrafeTime(0) {}

// 0x00364c98: ZHitman3ControlConsole::Update (280 bytes)
void ZHitman3ControlConsole::Update() {
    m_vStick1[0] = a_Stick1h.Analog();
    m_vStick1[1] = -a_Stick1v.Analog();
    if (!GetHM3GameData()->GetHitman()->m_bActive) {
        m_vStick1[0] = 0.0f;
        m_vStick1[1] = 0.0f;
    }
    m_fStick1Length = ZSqrt(m_vStick1[0] * m_vStick1[0] + m_vStick1[1] * m_vStick1[1]);
    if (ZAbs(m_fStick1Length) <= STICK_DEAD_ZONE) {
        m_fStick1Angle = 0.0f;
    } else {
        m_fStick1Angle = atan2f(m_vStick1[0] / m_fStick1Length, m_vStick1[1] / m_fStick1Length);
    }
    v2copy(m_vMove, m_vStick1);
    SetMovementSpeedPrc(GetMovementSpeedPrc());
    UpdateTurn();
    UpdateMovement();
}

// 0x00364db0: ZHitman3ControlConsole::UpdateTurn (256 bytes)
void ZHitman3ControlConsole::UpdateTurn() {
    CConfiguration *pConfiguration = g_pSysInterface->GetConfiguration();
    float fStickScaleX;
    if (pConfiguration->m_bInvertHorizontal[0]) {
        fStickScaleX = -pConfiguration->m_fMouseSpeed;
    } else {
        fStickScaleX = pConfiguration->m_fMouseSpeed;
    }
    float fStickScaleY;
    if (pConfiguration->m_bInvertVertical[0]) {
        fStickScaleY = -pConfiguration->m_fMouseSpeed;
    } else {
        fStickScaleY = pConfiguration->m_fMouseSpeed;
    }
    V2 vTurn;
    vTurn[0] = a_Stick2h.Analog() * fStickScaleX;
    vTurn[1] = a_Stick2v.Analog() * fStickScaleY;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!pHitman->m_bActive) {
        ZHM3Camera *pCamera = pHitman->m_pCameraControl;
        if (!pCamera || pCamera->GetCurrentCameraMode() != ZHM3Camera::eClosetCamera) {
            vTurn[0] = 0.0f;
            vTurn[1] = 0.0f;
        }
    }
    SetTurn(vTurn);
}

// 0x00364eb0: ZHitman3ControlConsole::UpdateMovement (8 bytes)
void ZHitman3ControlConsole::UpdateMovement() {}

// 0x00364eb8: ZHitman3ControlConsole::GetMovementSpeedPrc (108 bytes)
float ZHitman3ControlConsole::GetMovementSpeedPrc() {
    bool bRunAllowed = GetHM3GameData()->GetHitman()->IsRunAllowed();
    float fSpeedPrc = 0.5f;
    if (bRunAllowed) {
        fSpeedPrc = ZMAX(m_fStick1Length - 0.6f, 0.0f) * 2.5f;
    }
    return fSpeedPrc;
}

// 0x00364f24: ZHitman3ControlConsole::SetHitmanMovementStatus (424 bytes)
void ZHitman3ControlConsole::SetHitmanMovementStatus() {
    V3 v0;
    V3 v1;
    M33 m0;
    CalcSetMoveSpeedFromVect(m0, v0, m_vMove);
    if (m_pControl->m_bStrafeModeActive) {
        SetHitmanMovementStatusStrafe();
    } else if (m_fStick1Length < STICK_DEAD_ZONE) {
        m_fMovementStrafeTime = TIMETYPE(0);
        SetHitmanMovementStatusStandStill();
    } else {
        v3copy(v1, v0);
        vneg(v1);
        if (m_pControl->m_bNoTurnStrafeMode) {
            SetHitmanMovementStatusNoTurnStrafeMode(v1);
        } else {
            if (GetTurnHitmanFaceCameraDirection()) {
                SetupStrafeBitsTurnAround(m_vMove, v1);
            }
            GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_Walking;
            CalcTurnSpeedFromVector(v1, CONSOLE_TURN_COS_ANGLE_CONSTRAINT);
            mreset(m0);
            GetHM3GameData()->GetHitman()->GetRootMat(m0);
            if (ZDot(m0, v1) < m_pControl->m_fTurnToWalkAngle) {
                GetHM3GameData()->GetHitman()->m_CurrentStatus &= ~PLAYER_STATUS_Walking;
            }
        }
    }
}

// 0x003650cc: ZHitman3ControlConsole::SetHitmanMovementStatusNoTurnStrafeMode (308 bytes)
void ZHitman3ControlConsole::SetHitmanMovementStatusNoTurnStrafeMode(V3 &v0) {
    M33 m0;
    V3 p0;
    V3 v1;
    GetHM3GameData()->GetHitman()->GetRootTM(m0, p0);
    float fCosAngle = ZDot(m0, v0);
    vcross(v1, m0, v0);
    if (fCosAngle > 0.38267f) {
        GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_Walking;
    } else if (fCosAngle < -0.38268343f) {
        GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_Walking | PLAYER_STATUS_Backward;
    }
    if (fCosAngle < 0.9239f && fCosAngle > -0.9238795f) {
        if (v1[1] > 0.0f) {
            GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_StrafeRight;
        } else {
            GetHM3GameData()->GetHitman()->m_CurrentStatus |= PLAYER_STATUS_StrafeLeft;
        }
    }
}

// 0x00365200: ZHitman3ControlConsole::SetHitmanMovementStatusStrafe (424 bytes)
void ZHitman3ControlConsole::SetHitmanMovementStatusStrafe() {
    if (m_fStick1Length < STICK_DEAD_ZONE) {
        m_fMovementStrafeTime = TIMETYPE(0);
        SetHitmanMovementStatusStandStill();
        return;
    }
    V3 v0;
    int32 *pCurrentStatus = &GetHM3GameData()->GetHitman()->m_CurrentStatus;
    if (m_fStick1Angle > DegToRad(-55.0f) && m_fStick1Angle < DegToRad(55.0f)) {
        *pCurrentStatus |= PLAYER_STATUS_Walking;
    } else if (m_fStick1Angle < DegToRad(-125.0f) || m_fStick1Angle > DegToRad(125.0f)) {
        *pCurrentStatus |= PLAYER_STATUS_Walking | PLAYER_STATUS_Backward;
    }
    if (m_fStick1Angle >= DegToRad(35.0f) && m_fStick1Angle < DegToRad(145.0f)) {
        *pCurrentStatus |= PLAYER_STATUS_StrafeRight;
    } else if (m_fStick1Angle <= DegToRad(-35.0f) && m_fStick1Angle > DegToRad(-145.0f)) {
        *pCurrentStatus |= PLAYER_STATUS_StrafeLeft;
    }
    ZHM3CameraBase *pCurrentCamera = GetHM3GameData()->GetHitman()->m_pCameraControl->GetCurrentCamera();
    if (pCurrentCamera) {
        pCurrentCamera->GetCameraRotVector(v0);
        v0[1] = 0.0f;
        CalcTurnSpeedFromVector(v0, CONSOLE_TURN_COS_ANGLE_CONSTRAINT);
    }
}

// 0x003653a8: ZHitman3ControlConsole::SetHitmanMovementStatusStandStill (272 bytes)
void ZHitman3ControlConsole::SetHitmanMovementStatusStandStill() {
    if (GetHM3GameData()->GetHitman()->IsAiming()
        || GetTurnHitmanFaceCameraDirection()) {
        float fTurnToAngleLimit = GetTurnHitmanFaceCameraDirection() ? fCos15 : fCos110;
        V3 v0;
        M33 m0;
        GetCameraVector(v0);
        mreset(m0);
        GetHM3GameData()->GetHitman()->GetRootMat(m0);
        if (ZDot(m0, v0) < fTurnToAngleLimit) {
            CalcTurnSpeedFromVector(v0, CONSOLE_TURN_COS_ANGLE_CONSTRAINT);
        }
    }
}

// 0x003654b8: ZHitman3ControlConsole::SetTurn (44 bytes)
void ZHitman3ControlConsole::SetTurn(V2 &vTurn) {
    vTurn[1] *= 0.8f;
    ZHitman3ControlBase::SetTurn(vTurn);
}

// 0x003654e4: ZHitman3ControlConsole::LoadObject (8 bytes)
void ZHitman3ControlConsole::LoadObject(IInputSerializerStream &stream) {}

// 0x003654ec: ZHitman3ControlConsole::SaveObject (8 bytes)
void ZHitman3ControlConsole::SaveObject(IOutputSerializerStream &stream) {}

// 0x003654f4: CEaseInOut::CEaseInOut (52 bytes)
CEaseInOut::CEaseInOut(float fValueOff, float fValueOn, float fDiff) {
    m_fValueOff = fValueOff;
    m_fValueOn = fValueOn;
    m_fDiff = fDiff;
    m_fValue = 0.0f;
    m_bActive = false;
    Reset();
}

// 0x00365528: CEaseInOut::Reset (24 bytes)
void CEaseInOut::Reset() {
    if (!m_bActive) {
        m_fValue = m_fValueOff;
    } else {
        m_fValue = m_fValueOn;
    }
}

// 0x00365540: CEaseInOut::Update (208 bytes)
void CEaseInOut::Update() {
    bool bActive = m_bActive;
    float fDiff;
    if (!bActive) {
        fDiff = ZAbs(m_fValue - m_fValueOff);
    } else {
        fDiff = ZAbs(m_fValue - m_fValueOn);
    }
    if (fDiff < STICK_DEAD_ZONE) {
        return;
    }
    float fDeltaTime = g_pSysInterface->DeltaFrameTime;
    float fTimeDiff;
    if (bActive) {
        fTimeDiff = fDeltaTime * m_fDiff;
        if (m_fValueOff < m_fValueOn) {
        } else {
            fTimeDiff = -fTimeDiff;
        }
    } else if (m_fValueOff < m_fValueOn) {
        fTimeDiff = -(fDeltaTime * m_fDiff * 2.0f);
    } else {
        fTimeDiff = fDeltaTime * m_fDiff * 2.0f;
    }
    m_fValue += fTimeDiff;
    if (m_fValueOff < m_fValueOn) {
        m_fValue = m_fValue < m_fValueOn ? m_fValue : m_fValueOn;
        m_fValue = m_fValue > m_fValueOff ? m_fValue : m_fValueOff;
    } else {
        m_fValue = m_fValue < m_fValueOff ? m_fValue : m_fValueOff;
        m_fValue = m_fValue > m_fValueOn ? m_fValue : m_fValueOn;
    }
}

// 0x00365610: __static_initialization_and_destruction_0 (1036 bytes)

// 0x00365a1c: global constructors keyed to a_Stick1h (28 bytes)

// 0x00365a38: global destructors keyed to a_Stick1h (28 bytes)

// 0x00464c98: ZHitman3ControlBase::Activate (8 bytes)
void ZHitman3ControlBase::Activate() {}

// 0x00464ca0: ZHitman3ControlBase::GetMove (12 bytes)
float *ZHitman3ControlBase::GetMove() {
    return m_vMove;
}

// 0x00464cac: ZHitman3ControlBase::UpdateMovementSpeedMult (8 bytes)
void ZHitman3ControlBase::UpdateMovementSpeedMult() {}

// 0x00464cb4: ZHitman3ControlBase::GetRecoilScaleX (16 bytes)
float ZHitman3ControlBase::GetRecoilScaleX() const {
    return 1.0f;
}

// 0x00464cc4: ZHitman3ControlBase::GetRecoilScaleY (16 bytes)
float ZHitman3ControlBase::GetRecoilScaleY() const {
    return 1.0f;
}

// 0x00464cd4: ZHitman3ControlBase::LoadObject (8 bytes)
void ZHitman3ControlBase::LoadObject(IInputSerializerStream &stream) {}

// 0x00464cdc: ZHitman3ControlBase::SaveObject (8 bytes)
void ZHitman3ControlBase::SaveObject(IOutputSerializerStream &stream) {}

// 0x00464ce4: ZHitman3ControlMouseStrafe::GetRecoilScaleX (16 bytes)
float ZHitman3ControlMouseStrafe::GetRecoilScaleX() const {
    return 5.0f;
}

// 0x00464cf4: ZHitman3ControlMouseStrafe::GetRecoilScaleY (16 bytes)
float ZHitman3ControlMouseStrafe::GetRecoilScaleY() const {
    return 3.0f;
}

// 0x00464d04: CEaseInOut::~CEaseInOut (32 bytes)
CEaseInOut::~CEaseInOut() {}

// 0x00464d34: CEaseInOut::GetProperties (12 bytes)
const ZPropertyInfo &CEaseInOut::GetProperties() const {
    return Info;
}

// 0x00464d40: CEaseInOut::LoadObject (20 bytes)
void CEaseInOut::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
}

// 0x00464d54: CEaseInOut::SaveObject (20 bytes)
void CEaseInOut::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
}

