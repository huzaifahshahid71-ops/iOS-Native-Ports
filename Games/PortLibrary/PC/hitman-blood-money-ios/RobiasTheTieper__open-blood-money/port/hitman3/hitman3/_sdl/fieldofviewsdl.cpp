// The launcher's field of view (Settings().lFieldOfView, in horizontal degrees
// at 16:9) for the gameplay cameras. ZOldViewBase::UpdateCamera builds the
// projection and the view's clip planes from the value returned here, so
// culling follows the wider or narrower view; the camera's own FOV keeps the
// game's value.

#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/old/_sdl/viewportsdl.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/system/_sdl/settingssdl.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include <SDL3/SDL_stdinc.h>

// Keeps the view below a straight angle however the game's FOV is set.
static const float FIELD_OF_VIEW_LIMIT = 3.0f;
// The game's default 3rd-person 67 deg 4:3 FOV widened Hor+ to 16:9.
static const float BASE_HORIZ_FOV_DEG = 82.86f;
static const float DEG_TO_RAD = 3.14159265f / 180.0f;

static float PlayerFieldOfView(const ZCAMERA *pCamera, float fFov)
{
    const int32 lDegrees = Settings().lFieldOfView;
    const float fModScale = PortModCameraFovScale();
    if (lDegrees == FIELD_OF_VIEW_DEFAULT && fModScale == 1.0f)
        return fFov;
    ZHitman3 *pHitman = g_pGameData ? GetHM3GameData()->GetHitman() : 0;
    ZHM3Camera *pMain = pHitman ? pHitman->CameraControl() : 0;
    if (!pMain || pMain->GetCameraGeom() != pCamera || pHitman->IsInCutsequence())
        return fFov;
    // Scopes, binoculars, keyholes, closets and the event cameras set their
    // own view; only the third- and first-person cameras follow the setting.
    const ZHM3Camera::ECameraMode eMode = pMain->GetCurrentCameraMode();
    if (eMode != ZHM3Camera::e3rdPersonCamera && eMode != ZHM3Camera::e1stPersonCamera)
        return fFov;
    const float fBaseTan = SDL_tanf(BASE_HORIZ_FOV_DEG * 0.5f * DEG_TO_RAD);
    const float fDesiredTan = lDegrees == FIELD_OF_VIEW_DEFAULT
        ? fBaseTan
        : SDL_tanf(static_cast<float>(lDegrees) * 0.5f * DEG_TO_RAD);
    const float fScale = (fDesiredTan / fBaseTan) * fModScale;
    const float fScaled = 2.0f * SDL_atanf(SDL_tanf(fFov * 0.5f) * fScale);
    return fScaled < FIELD_OF_VIEW_LIMIT ? fScaled : FIELD_OF_VIEW_LIMIT;
}

float PortCameraFieldOfView(const ZCAMERA *pCamera, float fFov)
{
    if (!pCamera || !(pCamera->CameraCon & CAMERA_HM3_MAIN_CLASS) || (pCamera->CameraCon & CAMERA_ORTHOGRAPHIC))
        return fFov;
    return PortModOverrideFov(PlayerFieldOfView(pCamera, fFov));
}
