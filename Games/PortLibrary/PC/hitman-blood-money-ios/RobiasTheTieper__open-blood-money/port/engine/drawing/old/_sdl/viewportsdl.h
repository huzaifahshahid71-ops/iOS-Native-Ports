#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_VIEWPORTSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_VIEWPORTSDL_H

#include "openblood/engine_types.h"

class ZCAMERA;
struct ZCameraSpace;

// The launcher's view settings as the renderer's port overrides use them
// (viewoverridesdl.cpp, humanflowoverridesdl.cpp).
// The draw distance (1 as on the PS2, larger draws finer scenery meshes farther
// out); rendersdl.cpp sets it from the settings.
extern float g_fPortDrawDistanceScale;
// The draw distance for a camera: 1 for orthogonal cameras and cameras that do
// not bound geometry.
float PortDrawDistanceScale(const ZCameraSpace *pCamera);
// The character detail distance: 1 as on the PS2, up to 4 (settingssdl.cpp).
int32 PortCharacterDetail();
// Where the screen's side edges are, in halves of the 4:3 projection's width:
// 1 unless the game's widescreen mode draws past the 4:3 edges, then the
// screen's own width (at least 16:9).
float PortScreenEdgeScale();
// The FOV (radians) to project and cull a camera with, given the game's
// (hitman3/hitman3/_sdl/fieldofviewsdl.cpp).
float PortCameraFieldOfView(const ZCAMERA *pCamera, float fFov);
// Exclusive right edge of the displayed picture in logical screen pixels (rendersdl.cpp).
int32 GetRenderRightEdge();

#endif
