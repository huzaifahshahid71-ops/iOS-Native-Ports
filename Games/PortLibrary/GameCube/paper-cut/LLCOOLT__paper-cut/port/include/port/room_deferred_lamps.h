#pragma once
// The remake look's lamps on the deferred path (port/settings/features/room_lamps.cpp): the lamp list (point and
// spot records, points first, at most 512) the deferred light pass and the forward draws read per pixel, the lamp
// shadows (at most two casters, nearest the player: a point's dual paraboloid, a spot's moments; 448 x 448 RG32F
// layers, blurred, received per pixel in the light pass), the dark-flame albedo recolour and the darkness filter
// (multiplied over the HDR frame after the forward draws). Everything behind rdef::on(). The formulas are
// port/include/port/remake_lamps_math.h's.
#include <aurora/gfx.hpp>
#include <webgpu/webgpu_cpp.h>

#include <functional>
#include <memory>
#include <string>

#include "port/room_deferred.h"

namespace rlmp {

struct Frame; // (one frame's lamp list, shadow slots and darkness filter: room_lamps.cpp)

// the light pass's bindings (group 0): 26 the lamp block (storage, read), 27 the lamp shadow layers (2D array,
// unfilterable); the forward draws take 26 only
constexpr uint32_t kBindLamps = 26, kBindOmni = 27;
// (render worker) the WGSL both programs append: the bindings above, lamps_px (the deferred light's lamp sum),
// lamps_albedo (the dark-flame recolour), lamps_fwd (the forward draws'), fs_darkness (the darkness filter)
const char* wgsl();

// (game thread, before rdef::frame, the 3D camera current) this frame's lamps: the room's lamps (room_lamps' list)
// into the remake room's units, their records, the shadow casters, the darkness filter's set values. camView: world
// to view (3 x 4); root: the player's remake folder
void gameFrame(const float camView[3][4], const rdef::Light& light, const std::string& root);
// (game thread, in rdef::frame) the frame gameFrame made, its blocks pushed (null: none); proj the 3D camera's
std::shared_ptr<Frame> take(const float proj[16]);
// (game thread) the shadow slots a caster's sphere (view space) can shadow: bit i slot i
unsigned casterSlots(const Frame& f, const float centreView[3], float radius);

// (render worker, the G-buffer task, after the cascades) the lamp shadow layers: per used layer its casters
// (draw(pass, slot, flip, setCull): every caster of that slot, setCull(cull 0..2) before each one's draw; false:
// its pipeline isn't ready, skip it), then the blur. view/tex: the G-buffer's group layouts; items: its items
using DrawCasters = std::function<void(const wgpu::RenderPassEncoder& pass, int slot, bool flip,
                                       const std::function<bool(int cull)>& setCull)>;
void shadows(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const Frame* f,
             const aurora::gfx::Range& items, const DrawCasters& draw);
// (render worker) bindings 26 and 27 for the apply's group (stand-ins when f is null or has none)
void bind(const aurora::gfx::EncoderTaskContext& ctx, const Frame* f, wgpu::BindGroupEntry out[2]);
// (render worker, the apply, after the forward draws) the darkness filter multiplied over the HDR frame; group the
// apply's group 0
void darkness(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const wgpu::TextureView& hdr,
              const wgpu::BindGroup& group, const Frame* f);

// (render worker, the check $TTYD_REMAKE_DEFERRED_CHECK) the lamp terms of one tapped pixel recomputed from its
// inputs. Deferred: tap points at the pixel's tap (see room_deferred.cpp's light pass: vec4s 39..42), the pixel's
// view-space point and normal, albedo, F0, roughness, row, its e4 / e24 / e28 and metal (e0); out: the lamps' sum,
// the two shadow results, the recoloured albedo. False: no lamps checked
struct CheckIn {
  float v[3], n[3], a[3], f0, rough, rt2z;
  int row;
  float e0, e4, e24, e28;
};
bool checkDeferred(const Frame& f, const CheckIn& in, const float* tap, float lamps[3], float sh[2], float albedo[3]);
bool checkForward(const Frame& f, const CheckIn& in, float lamps[3]);

// (game thread) every pipeline of the lamps' passes asked for; true once all are built (or refused)
bool pipelinesWarm();

} // namespace rlmp

namespace rdef {
// (room_deferred.cpp, any thread) the G-buffer's view and maps group layouts, the apply's module and group layout
// (made once, under its lock)
void lampShared(const wgpu::Device& dev, wgpu::BindGroupLayout& view, wgpu::BindGroupLayout& tex,
                wgpu::ShaderModule& apply, wgpu::BindGroupLayout& applyLayout);
} // namespace rdef
