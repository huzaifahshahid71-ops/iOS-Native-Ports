// The room light's entry points (remake_3d_api/room_light.inc; the pass itself: port/include/port/room_light.h).
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* the 3D scene's passes (port/src/aurora/room_light_aurora.c), with the 3D camera's view, projection and viewport
 * current: the remake room's shadow map and light pass when a remake room was drawn this frame with Lighting Full
 * or Lighter. 1 when drawn */
int portRemake3dLightPass(float (*view)[4]);
/* the pass wants the scene's depth this frame (a remake room drawn with its lighting on) */
int portRemake3dLightWanted(void);

#ifdef __cplusplus
}
#endif
