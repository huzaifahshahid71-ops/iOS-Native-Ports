#ifndef PORT_ROOM_CASCADES_H
#define PORT_ROOM_CASCADES_H
// The remake look's sun cascades, the game thread's part (port/settings/features/room_cascades.cpp): this frame's
// splits, each cascade's light fit (port/include/port/remake_casc_math.h) and which casters each one draws. The
// deferred path (room_deferred.cpp) turns the result into its uniforms and the casters' draws.
#include <cstddef>
#include <cstdint>
#include <vector>

#include "port/remake_deferred_math.h"
#include "port/room_deferred.h"

namespace rcas {

// a sun caster: its model-view (rows: its model's units into the view) and its box in its model's units (a rigid
// shape its submesh's box, a posed one a cube about its sphere)
struct Caster {
  const float (*mv)[4] = nullptr;
  float lo[3]{}, hi[3]{};
};
struct Cascade {
  bool on = false;
  rdm::M4 room;    // a room point to the map's clip
  rdm::M4 roomInv; // the map's clip back to the room (the occluder's rebuild)
  bool warped = false;
  float nOpt = 0;
};
struct Frame {
  bool ok = false;     // (false: no cascade this frame)
  rdm::Splits sp;
  rdm::M4 viewToRoom;  // a view point into the remake room
  float units = 0;     // the room's units per view unit
  bool clip = false, fixedBox = false;
  Cascade c[2];
  std::vector<uint8_t> cast; // per caster: bit c, drawn into cascade c
};
// (game thread) the cascades this frame from the set's /depthShadow/ values, the view's way into the room, the
// scene's projection (rows) and the casters
void fit(const rdef::Light::Shadow& sh, const float viewToRoomPos[3][4], const float proj[16],
         const std::vector<Caster>& casters, Frame& out);

} // namespace rcas

#endif
