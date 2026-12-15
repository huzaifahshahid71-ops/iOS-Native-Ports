#pragma once
// The remake look's coatings (port/settings/features/room_coating.cpp): the remake's DeferredCoating pass. A material
// whose user data names the aniso coating program (the save blocks' rainbow panels, coins, star stones, locks, the
// flow blocks) has its lit pixels replaced, after the light pass and the reflections, by a specular-only
// anisotropic shade of its own geometry (port/include/port/remake_coat_math.h). Behind the deferred path only.
#include <cstddef>
#include <cstdint>

namespace rcoat {

// the material's coating (its user data: the AnisoCoatingComponent's values, defaults where it has none)
struct Params {
  bool on = false;       // the user data names the aniso program
  bool edgeArea = false; // option use_edgearea_map: the edge's pixels take the material's edge colour
  float loopTime = 1.5f, highLightTime = 1.5f, startAngle = 0.0f, endAngle = 360.0f;
  float changeIntensity = 0.0f, dsi = 1.0f, fakeView = 0.0f;
  float param0f = 0.0f;  // the sweep's strength (material param_0f)
  int tmSlot = -1;       // the tangent map (an index into the material's textures), -1 none
  // the reflection coating (its user data names the reflection_plane program): not this pass's; the light pass's
  // resolve adds the planes' picture over its pixels (remake_3d_deferred.inc). dm: its detail map's name ("DM=")
  bool refPlane = false;
  char dm[48]{};
};
// (any thread) the coating of the FMAT at `fmat` in a BFRES held in `data`; its tangent map found by name among `tex`
// (the material's texture names, n of them)
Params readMaterial(const uint8_t* data, size_t size, uint64_t fmat, const char* const* tex, int n);

// (game thread, once a frame before the deferred path's frame) the environment's running time in seconds (whole game
// ticks of 1/30 s)
void setTime(float seconds);
float timeNow();

// on with the deferred path; $TTYD_REMAKE_COAT=0 leaves the coated surfaces as the light pass lit them (A/B)
bool on();

// (game thread) every pipeline of the coating pass asked for; true once all are built (or refused)
bool pipelinesWarm();

} // namespace rcoat
