// The remake look's post chain after the light (room_post.cpp): the screen fog, the depth of field, the tone map with
// the vignette, the pre-HUD brightness, sharpen and sRGB encode, and FXAA. room_light.cpp's HDR task runs them around
// its bloom; room_deferred.cpp runs the fog between its light and its forward draws.
#pragma once

#include <aurora/gfx.hpp>
#include <aurora/scene.h>
#include <webgpu/webgpu_cpp.h>

#include <cstdint>

#include "port/room_light.h"

// the post block at the end of room_light.cpp's uniforms (its WGSL: post: array<vec4f, 20>)
constexpr int kRoomPostVec4s = 20;
struct RoomPostU {
  float v[kRoomPostVec4s][4];
};
static_assert(sizeof(RoomPostU) == 16 * kRoomPostVec4s);

// what the frame's post chain draws (the HDR task's payload carries it)
enum : uint8_t { kPostFog = 1, kPostFxaa = 2, kPostFogLaid = 4 };

// (game thread, room_light.cpp's compose) the post block for this frame, from the room light's values, the view and
// the light pass's inverse projection (rows); the passes it draws
uint8_t roomPostFill(const PortRoomLight* in, const AuroraSceneView& view, const float invProj[16], uint32_t w,
                     uint32_t h, RoomPostU& out);

// (render worker) the HDR task's start: this frame's passes
void roomPostBegin(uint8_t flags);
// (render worker) the screen fog over the HDR frame by the scene's depth (once a task; nothing when off). rlOffset:
// the room light's uniforms in the frame's uniform buffer
bool roomPostFog(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                 const wgpu::TextureView& hdr, const wgpu::TextureView& depth, uint64_t rlOffset, uint32_t w,
                 uint32_t h);
// (render worker) the depth of field over the HDR frame: the coc pass, then its two blurs (the second into the frame)
bool roomPostDof(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                 const wgpu::TextureView& hdr, const wgpu::TextureView& depth, uint64_t rlOffset, uint32_t w,
                 uint32_t h);
// (render worker) the tone map (the bloom's largest size added; null: none) and the pre-HUD filter, into the
// post chain's own encoded frame
bool roomPostTone(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                  const wgpu::TextureView& hdr, const wgpu::TextureView& bloom, uint64_t rlOffset, uint32_t w,
                  uint32_t h);
// (render worker, the scene's pass) FXAA from the encoded frame into the scene (a plain copy with it off), the
// scene's depth and its alpha marks put back as the light pass leaves them
bool roomPostFinal(const aurora::gfx::DrawContext& ctx, const wgpu::RenderPassEncoder& pass, uint64_t rlOffset,
                   const wgpu::TextureView& sceneColor, const wgpu::TextureView& sceneDepth);
// (any thread) the pipelines are built for the scene's layout (one not seen yet is queued); refused: off for the run
bool roomPostReady(const aurora::gfx::RenderTargetLayout& scene);
bool roomPostRefused();
