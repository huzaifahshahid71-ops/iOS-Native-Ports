// 47's movement control's port behaviour: the game switches between pad and mouse
// movement as the PC version does (g_pSysInterface->m_bUseGameController), and the
// stick's turn takes the frame's share of a 1/30 s frame.
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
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
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/system/_sdl/portoverride.h"
#include "hitman3/characters/_sdl/lookportsdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// The PC version's switch between pad and mouse movement (the PS2 reads the
// UseGameController action).
static inline bool UsesGamepadMovement()
{
    return g_pSysInterface->m_bUseGameController;
}

static const float GAMEPAD_RECOIL_SCALE = 0.5f; // as in src/hitman3/characters/zhitman3movementcontrol.cpp

extern Action::ZHandle a_Stick2h;
extern Action::ZHandle a_Stick2v;

// As in src/hitman3/characters/zhitman3movementcontrol.cpp.
static const float STICK_DEAD_ZONE = 0.0001220703125f;
// ZHitman3ControlConsoleStrafe::SetTurn's horizontal scale, and the mouse's turn
// speed per second (ZHitman3ControlMouseStrafe::SetTurnSpeed).
static const float CONSOLE_STRAFE_TURN_SCALE = 2.5f;
static const float MOUSE_STRAFE_TURN_SPEED = 0.01f;

// ZHM3MovementControl::Update's count, and the one whose turn took the other
// device's look.
static uint32 s_lControlUpdate;
static uint32 s_lOtherLookUpdate;
// The other device's horizontal look in the strafe controls' turn this call, for
// 47's turn speed (ZHitman3ControlBase::SetTurn).
static float s_fOtherStrafeTurn;

// The look of the device the current controls do not read: the mouse under the
// stick controls (as the mouse controls turn), the right stick under the mouse
// controls (as ZHitman3ControlConsole and ZHitman3ControlConsoleStrafe::UpdateTurn
// turn, a deflection taking the frame's share of a 1/30 s frame). Both need 47
// active; the third-person stick also turns in a closet, as on the PS2.
static bool OtherDeviceLook(const ZHM3MovementControl *pControl, V2 &vTurn)
{
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    const ZHitman3ControlBase *pCurrent = pControl->m_pCurrentControl;
    if (!pHitman || !pCurrent || TouchControlsActive())
        return false;
    const bool bStrafe = pCurrent == pControl->m_pControlConsoleStrafe || pCurrent == pControl->m_pControlMouseStrafe;
    if (!pHitman->m_bActive) {
        ZHM3Camera *pCamera = pHitman->m_pCameraControl;
        if (bStrafe || !UsesGamepadMovement() || !pCamera || pCamera->GetCurrentCameraMode() != ZHM3Camera::eClosetCamera)
            return false;
    }
    if (UsesGamepadMovement()) {
        PortMouseLook(bStrafe, vTurn);
    } else {
        V2 vSpeed;
        PortLookSpeed(vSpeed);
        const float fScale = PS2FrameFraction() * (bStrafe ? PortZoomInputScale() : 1.0f);
        vTurn[0] = a_Stick2h.Analog() * vSpeed[0] * fScale;
        vTurn[1] = a_Stick2v.Analog() * vSpeed[1] * fScale;
    }
    return vTurn[0] != 0.0f || vTurn[1] != 0.0f;
}

// Port copy of ZHM3MovementControl::Update (src/hitman3/characters/zhitman3movementcontrol.cpp, 0x00362a40).
void ZHM3MovementControl::Update()
{
    s_lControlUpdate++;
    m_pTurnEaseInOut->Update();
    if (m_pCurrentControl) {
        bool console = m_pCurrentControl == m_pControlConsole || m_pCurrentControl == m_pControlConsoleStrafe;
        if (console != UsesGamepadMovement()) {
            bool strafe = m_pCurrentControl == m_pControlConsoleStrafe || m_pCurrentControl == m_pControlMouseStrafe;
            SetMovementControlType(strafe ? eHM3FirstPerson : eHM3ThirPerson);
        }
        m_pCurrentControl->Update();
    }
}

// Port copy of ZHM3MovementControl::SetTurn (src/hitman3/characters/zhitman3movementcontrol.cpp, 0x00362af0).
void ZHM3MovementControl::SetTurn(V2 &v0)
{
    m_vTurn[0] = v0[0] * m_vTurnMultiplier[0];
    m_vTurn[1] = v0[1] * m_vTurnMultiplier[1];
    // The cameras add m_vTurn to their angles once a frame. The stick's turn
    // is a deflection, so faster frames take a smaller share of it; the
    // mouse's and direct touch drag's are the motion during the frame already.
    if (UsesGamepadMovement() && !TouchControlsDirectLookActive()) {
        float fFraction = PS2FrameFraction();
        // A controller's right stick turns at the player's multiple of the
        // game's rate; a touch look stick has its own sensitivity.
        if (InputLookStickMoved())
            fFraction *= Settings().fStickLookSensitivity;
        m_vTurn[0] *= fFraction;
        m_vTurn[1] *= fFraction;
    }
    // Port: the controls follow the device moving 47 (sysinputsdl.cpp), and the
    // other device's look adds in, so the mouse turns while the left stick walks
    // and the right stick turns while the keys do. Once a frame: the mouse
    // controls' smart camera takes the turn at once and sets it again to 0.
    V2 vOther;
    s_fOtherStrafeTurn = 0.0f;
    if (s_lOtherLookUpdate != s_lControlUpdate && OtherDeviceLook(this, vOther)) {
        s_lOtherLookUpdate = s_lControlUpdate;
        m_vTurn[0] += vOther[0] * m_vTurnMultiplier[0];
        m_vTurn[1] += vOther[1] * m_vTurnMultiplier[1];
        if (m_pCurrentControl == m_pControlConsoleStrafe || m_pCurrentControl == m_pControlMouseStrafe)
            s_fOtherStrafeTurn = vOther[0];
    }
}

// Port: the strafe controls (aiming, first person) turn 47 while he walks at the
// turn speed and in the direction their own look sets, and the camera follows
// him, so the other device's horizontal look adds to both, as it would turn him
// under its own controls: the mouse at ZHitman3ControlMouseStrafe's speed per
// second, the right stick at ZHitman3ControlConsoleStrafe's scale of its
// deflection. Without it, walking with one device dropped the other's
// horizontal look while its vertical look still worked. vTurn[0] is in the
// current controls' units, as their SetTurnSpeed takes it.
static void AddOtherStrafeTurn(const ZHitman3ControlBase *pCurrent, const ZHM3MovementControl *pControl, V2 &vTurn)
{
    const float fFrameTime = ZMAX(ZMIN(g_pSysInterface->DeltaFrameTime, 1.0f), 0.001f);
    const bool bConsole = pCurrent == pControl->m_pControlConsoleStrafe;
    // The other device's turn speed, in ZHitman3ControlBase::SetTurnSpeed's units.
    float fSpeed;
    if (bConsole) {
        fSpeed = s_fOtherStrafeTurn * MOUSE_STRAFE_TURN_SPEED / fFrameTime;
    } else {
        const float fFraction = PS2FrameFraction();
        if (fFraction <= 0.0f)
            return;
        fSpeed = s_fOtherStrafeTurn * CONSOLE_STRAFE_TURN_SCALE / fFraction;
    }
    vTurn[0] += bConsole ? fSpeed : fSpeed * fFrameTime / MOUSE_STRAFE_TURN_SPEED;
    // ZHitman3ControlConsoleStrafe::UpdateTurn set the direction from the right
    // stick alone; ZHitman3ControlMouseStrafe::UpdateTurn sets it after this from
    // vTurn[0], as here.
    int32 &lStatus = GetHM3GameData()->GetHitman()->m_CurrentStatus;
    lStatus &= ~(PLAYER_STATUS_TurnLeft | PLAYER_STATUS_TurnRight);
    if (vTurn[0] > STICK_DEAD_ZONE)
        lStatus |= PLAYER_STATUS_TurnRight;
    else if (vTurn[0] < -STICK_DEAD_ZONE)
        lStatus |= PLAYER_STATUS_TurnLeft;
}

// Port copy of ZHM3MovementControl::SetMovementControlType (src/hitman3/characters/zhitman3movementcontrol.cpp, 0x00362b14).
void ZHM3MovementControl::SetMovementControlType(EMovementType eType)
{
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

// Port copy of ZHitman3ControlBase::SetTurn (src/hitman3/characters/zhitman3movementcontrol.cpp, 0x003631b8).
void ZHitman3ControlBase::SetTurn(V2 &vTurn)
{
    if (UsesGamepadMovement() && !TouchControlsDirectLookActive()) {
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
    if (s_fOtherStrafeTurn != 0.0f)
        AddOtherStrafeTurn(this, m_pControl, vTurn);
    float fTurnSpeed = ZAbs(vTurn[0]);
    SetTurnSpeed(fTurnSpeed);
}
