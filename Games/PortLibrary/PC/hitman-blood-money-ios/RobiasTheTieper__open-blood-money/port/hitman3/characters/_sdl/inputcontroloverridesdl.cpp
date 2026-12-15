// 47's input control's port behaviour: the PC version's run key, the modern
// layouts' throw mode, and the fast dismount of the modern layouts and the
// Reprisal touch layout (Reprisal's ZHM3InputControl).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/serializerlib/inputstreambase.h"
#include "engine/system/actions_new.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/system/_sdl/portoverride.h"
#include <SDL3/SDL.h>

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// The unit's action handles the copy uses (OBM_STATIC in src/hitman3/characters/zhitman3inputcontrol.cpp).
extern Action::ZHandle a_LeanOutLeft;
extern Action::ZHandle a_LeanOutLeftShoot;
extern Action::ZHandle a_LeanOutRight;
extern Action::ZHandle a_LeanOutRightShoot;
extern Action::ZHandle a_Run;
extern Action::ZHandle a_crouch;

OBM_PRIVATE_MEMBER(PortClimbLineStatus, ZHM3MovementClimbVerticalLine, ZHM3MovementClimbVerticalLine::EClimbStatus, m_eStatus);
OBM_PRIVATE_MEMBER(PortClimbWallStatus, ZHM3MovementClimbWall, ZHM3MovementClimbWall::EClimbStatus, m_eClimbStatus);

// Reprisal's fast dismount (ZHM3MovementClimbVerticalLine::Move 0x16d7d58,
// MoveLeanFall 0x16d8498, ZHM3MovementClimbWall::Move 0x16d0ec4): FastDescend
// rather than crouch starts the lean, and the lean only goes forward until it
// becomes the fall. The game's climbs lean while CrouchSneak is held and go
// forward with it held, so on a climb CrouchSneak is FastDescend, and held
// through the lean. The wall's sideways test never stops a lean that the up test
// lets through, so it needs nothing. Whether a climb is in its lean, or 0 when
// 47 is not on a ladder, drainpipe or climbing wall.
static int32 ClimbLeanState(ZHitman3 *pHitman)
{
    ZMovementBase *pMovement = pHitman->GetActiveMovement();
    switch (pHitman->GetActiveMovementType()) {
    case HM3MC_CLIMBLADDER:
    case HM3MC_CLIMBDRAINPIPE:
        return static_cast<ZHM3MovementClimbVerticalLine *>(pMovement)->*OBM_PRIVATE(PortClimbLineStatus) == ZHM3MovementClimbVerticalLine::eLean ? 2 : 1;
    case HM3MC_CLIMBWALL:
        return static_cast<ZHM3MovementClimbWall *>(pMovement)->*OBM_PRIVATE(PortClimbWallStatus) == ZHM3MovementClimbWall::eLean ? 2 : 1;
    default:
        return 0;
    }
}

// On a climb, crouch is the fast dismount: FastDescend held, and held through
// the lean.
static bool ModernClimbCrouch(bool bCrouch, bool bFastDescend)
{
    ZHitman3 *pHitman = g_pGameData ? GetHM3GameData()->GetHitman() : 0;
    if (!pHitman)
        return bCrouch;
    const int32 lClimb = ClimbLeanState(pHitman);
    if (lClimb)
        bCrouch = bFastDescend || lClimb == 2;
    // OPENBLOOD_TRACE_MODERN=1 logs getting on and off a climb and its lean.
    static int32 s_lLastClimb;
    static const char *const s_apszClimb[] = { "off", "on", "lean" };
    if (lClimb != s_lLastClimb && PortTraceModern())
        SDL_Log("modern climb: movement %d, %s", pHitman->GetActiveMovementType(), s_apszClimb[lClimb]);
    s_lLastClimb = lClimb;
    return bCrouch;
}

// Port copy of 0x0034b020: ZHM3InputControl::Update (48 bytes) (src/hitman3/characters/zhitman3inputcontrol.cpp)
void ZHM3InputControl::Update()
{
    UpdateCameraActions();
    UpdateBaseMovements();
    UpdateBaseActions();
    // Port: the modern keyboard and mouse layout drives 47 through the PC
    // version's controls (UpdateBaseMovementsPC), whose ThrowItem is its key held.
    // Ctrl toggles the crouch and, held on a climb, is FastDescend; right click
    // held is throw mode (SModernPadSDL), which ThrowItem reports instead.
    if (InputModernKbmDrives()) {
        m_Movements.m_bCrouchSneak = ModernClimbCrouch(m_Movements.m_bCrouchSneak, InputModernFastDescend());
        m_bThrowItem = InputModernThrowItem();
    }
}

// Port copy of ZHM3InputControl::UpdateBaseMovementsConsole (src/hitman3/characters/zhitman3inputcontrol.cpp, 0x0034b1d8).
void ZHM3InputControl::UpdateBaseMovementsConsole()
{
    m_Movements.m_bRun = a_Run.Digital();
    m_Movements.m_bLeanLeftShoot = a_LeanOutLeftShoot.Digital();
    m_Movements.m_bLeanRightShoot = a_LeanOutRightShoot.Digital();
    m_Movements.m_bLeanLeft = a_LeanOutLeft.Digital();
    m_Movements.m_bLeanRight = a_LeanOutRight.Digital();
    m_Movements.m_bCrouchSneak = a_crouch.Digital();
    m_Movements.m_bMovementIncrease = false;
    m_Movements.m_bMovementDecrease = false;
    // Port: the fast dismount with the modern layout's RS, or the Reprisal touch
    // layout's crouch button held (whose tap, a toggled crouch, no longer leans).
    bool bTouchHeld;
    const bool bTouch = InputTouchFastDescend(&bTouchHeld);
    const bool bPad = InputModernPadDrives();
    if (!bPad && !bTouch)
        return;
    m_Movements.m_bCrouchSneak = ModernClimbCrouch(m_Movements.m_bCrouchSneak, bPad ? InputModernFastDescend() : bTouchHeld);
    if (!bPad)
        return;
    // Port: UpdateBaseActions, which runs next, starts ThrowItem with a
    // controller only after it has been held 0.5 s and ignores drops for 0.5 s
    // after a cut sequence. Reprisal has neither: ThrowItem is its throw mode.
    // The layout holds the throw button through play (SModernPadSDL), and these
    // settings make UpdateBaseActions report it as throw mode says.
    m_fCutSeqTime = 0.0f;
    if (InputModernThrowItem()) {
        m_fThrowTime = -1.0f;
    } else {
        m_fThrowTime = 0.0f;
        m_bThrowItem = true;
    }
}
