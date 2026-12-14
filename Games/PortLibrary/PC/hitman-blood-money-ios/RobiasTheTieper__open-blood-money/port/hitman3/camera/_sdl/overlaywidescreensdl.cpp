// The overlay camera's masks in widescreen (docs/guide/resolution-and-widescreen.md,
// "Scopes and binoculars").
//
// ZHM3OverlayCameraClass draws the active overlay group (the scope, binocular,
// keyhole or closet mask) 495 units in front of its own perspective camera.
// The masks are modelled for the 4:3 picture, so in widescreen, where the 3D
// view extends past the 4:3 edges, the sides showed the scene behind the mask:
// the binocular and keyhole views had the unmagnified game view at both edges.
// A scope that uses the centre camera (USECENTER, the W2000's and the air
// rifle's ring scopes) is a round ring over the normal view by design, so its
// sides stay as they are.
#include "hitman3/camera/_sdl/overlaywidescreensdl.h"
#include "hitman3/camera/hm3overlaycameraclass.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/system/_sdl/portoverride.h"

OBM_PRIVATE_MEMBER(OverlayCurrentType, ZHM3OverlayCameraClass, ZHM3OverlayCameraClass::EOverlayType, m_eCurrentOverLayType);
OBM_PRIVATE_MEMBER(OverlayActive, ZHM3OverlayCameraClass, ZGROUP *, m_pActiveOverlay);

bool PortIsOverlayCamera(const ZCAMERA *pCamera)
{
    return pCamera && IsGeomType<ZHM3OverlayCameraClass>(const_cast<ZCAMERA *>(pCamera));
}

bool PortOverlayCoversPicture(ZCAMERA *pCamera)
{
    if (!GpuView().bWide || !pCamera || !IsGeomType<ZHM3OverlayCameraClass>(pCamera))
        return false;
    ZHM3OverlayCameraClass *pOverlay = static_cast<ZHM3OverlayCameraClass *>(pCamera);
    if (!(pOverlay->*OBM_PRIVATE(OverlayActive)))
        return false;
    switch (pOverlay->*OBM_PRIVATE(OverlayCurrentType)) {
    case ZHM3OverlayCameraClass::eBinoculars:
    case ZHM3OverlayCameraClass::eKeyhole:
    case ZHM3OverlayCameraClass::eCloset:
        return true;
    case ZHM3OverlayCameraClass::eSniper:
        return static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "USECENTER")) == 0;
    default:
        return false;
    }
}
