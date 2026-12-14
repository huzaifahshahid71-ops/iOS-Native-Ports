// 47's mouse turn in first person: the PC version's scale (docs/guide/enhancements.md,
// "Mouse turn"). Kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md).
//
// The PC version is the reference for mouse play. Its mouse device
// (ZMouseWintel, PC 0x00450010) feeds DirectInput's relative counts into the
// TurnHor and TurnVer actions as they come, as the port's ZMouseDeviceSDL feeds
// SDL's relative motion at mouse_sensitivity 1, and both read CConfiguration's
// m_fMouseSpeed (1 at the menu's middle setting). The third-person turn
// (ZHitman3ControlMouse::UpdateTurn, PC 0x0062c540) scales both axes by 0.05 on
// both versions. The first-person turn (scope, binoculars, first-person camera)
// scales the horizontal axis by 0.18 on the PC (0x00794fa4) and by
// MOUSE_TURN_SCALE, 0.05, on the PS2; the vertical scale is 0.05 on both.
#include "hitman3/characters/zhitman3movementcontrol.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/actions_new.h"
#include "engine/system/cconfiguration.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/characters/_sdl/lookportsdl.h"
#include "engine/system/_sdl/portoverride.h"

// As in src/hitman3/characters/zhitman3movementcontrol.cpp.
static const float STICK_DEAD_ZONE = 0.0001220703125f;
static const float MOUSE_TURN_SCALE = 0.05f;
// The PC version's horizontal scale in first person (PC 0x00794fa4).
static const float PC_MOUSE_TURN_SCALE_STRAFE_X = 0.18f;

extern Action::ZHandle a_TurnHor;
extern Action::ZHandle a_TurnVer;
extern V2 g_SuperDuperInputVect;
extern float g_fZoomInputScale;

// Port copy of 0x00363af8: ZHitman3ControlMouseStrafe::UpdateTurn (504 bytes) (src/hitman3/characters/zhitman3movementcontrol.cpp)
void ZHitman3ControlMouseStrafe::UpdateTurn()
{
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
    // Port: the PC version's horizontal scale.
    vTurn[0] *= PC_MOUSE_TURN_SCALE_STRAFE_X;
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

// CConfiguration's look settings are its friends' alone; these name them for the
// port as OBM_PRIVATE_MEMBER does a member's.
#define PORT_CONFIG_STATIC(tag, Type, member) \
    struct tag { \
        typedef Type MemberType; \
        friend MemberType PortPrivate(tag); \
    }; \
    template struct PortPrivateMember<tag, &CConfiguration::member>
PORT_CONFIG_STATIC(ConfigMouseSpeed, float *, m_fMouseSpeed);
typedef bool PortConfigInvert[4];
PORT_CONFIG_STATIC(ConfigInvertHorizontal, PortConfigInvert *, m_bInvertHorizontal);
PORT_CONFIG_STATIC(ConfigInvertVertical, PortConfigInvert *, m_bInvertVertical);

void PortLookSpeed(V2 &vSpeed)
{
    const float fSpeed = *OBM_PRIVATE(ConfigMouseSpeed);
    vSpeed[0] = (*OBM_PRIVATE(ConfigInvertHorizontal))[0] ? -fSpeed : fSpeed;
    vSpeed[1] = (*OBM_PRIVATE(ConfigInvertVertical))[0] ? -fSpeed : fSpeed;
}

float PortZoomInputScale()
{
    return g_fZoomInputScale > 1.0f || g_fZoomInputScale < 0.1f ? 1.0f : g_fZoomInputScale;
}

void PortMouseLook(bool bStrafe, V2 &vTurn)
{
    V2 vSpeed;
    PortLookSpeed(vSpeed);
    vTurn[0] = a_TurnHor.Analog() * vSpeed[0];
    vTurn[1] = a_TurnVer.Analog() * vSpeed[1] * MOUSE_TURN_SCALE;
    if (bStrafe) {
        vTurn[0] *= PortZoomInputScale() * PC_MOUSE_TURN_SCALE_STRAFE_X;
        vTurn[1] *= PortZoomInputScale();
    } else {
        vTurn[0] *= MOUSE_TURN_SCALE;
    }
}
