#pragma once
// The coatings' side of the deferred path (room_coating.cpp), as room_deferred.cpp drives it: the game thread
// records each coated surface it took (add) and pushes the records with the packet (finish); the render worker
// hands over the packet's draws, nearest first, after the light decals (pass).
#include <aurora/gfx.hpp>
#include <webgpu/webgpu_cpp.h>

#include <cstdint>
#include <vector>

#include "port/room_coating.h"

namespace rcoat {

constexpr size_t kRecFloats = 12; // (three vec4s a record: the coating's numbers, see room_coating.cpp)

// one packet's coated surfaces
struct Part {
  std::vector<uint32_t> draws; // each record's draw in the packet
  std::vector<float> z;        // its box centre's view z (GX looks down -z: the larger the nearer)
  std::vector<float> recs;     // kRecFloats each
  std::vector<uint32_t> order; // the records nearest first (finish)
  aurora::gfx::Range buf{};    // the records on the GPU (finish)
};
// (game thread) one coated surface: its draw, its view z, its coating; returns the record's index + 1 (the item's
// flags.z), 0 when not taken
uint32_t add(Part& p, uint32_t draw, float viewZ, const Params& c, bool hasTangentMap);
// (game thread, the packet's frame) the order and the records' push
void finish(Part& p);

// one draw as the render worker hands it over (in the order to draw)
struct DrawIn {
  wgpu::Buffer vb;
  uint64_t vbOff = 0, vbSize = 0;
  wgpu::Buffer ib;
  uint64_t ibSize = 0;
  uint32_t ni = 0;
  uint32_t inst = 0; // its item (the instance index)
  int cull = 0;      // 0 none, 1 front, 2 back (the G-buffer's)
  wgpu::TextureView a0, d0, tm;
  wgpu::Sampler s0, s1, s2;
};
struct FrameIn {
  wgpu::TextureView hdr;    // the HDR frame (lit)
  wgpu::TextureView gdepth; // the G-buffer's depth (Depth32Float, reversed)
  wgpu::TextureView sdepth; // the scene's depth (R32F)
  wgpu::TextureView mcube;  // the metal IBL cube (the reflection stage's)
  wgpu::Sampler lin;        // the light's linear clamp sampler
  aurora::gfx::Range light{}, view{}, items{};
  float viewport[4]{};
  float depthRange[2]{0, 1}; // (the G-buffer pass's: the same depth)
  wgpu::Buffer tap;          // the check's tap (kTapBytes, storage: room_deferred.cpp's, cleared and read back there)
};

// ---- the shader-equals-spec gate ($TTYD_REMAKE_DEFERRED_CHECK=1): up to kTapPixels coated fragments on a 16-pixel
// lattice, kTapVec4s vec4s each (the inputs and every term), after a 16-byte header (the u32 count claimed)
constexpr uint32_t kTapPixels = 16;
constexpr uint32_t kTapVec4s = 32;
constexpr uint64_t kTapBytes = 16 + uint64_t(kTapPixels) * kTapVec4s * 16;
// the light pass's values the coating reads, as the CPU sent them
struct CheckLu {
  float sun[3]{}, sunRgb[3]{}, metalMul[3]{};
  float rotH = 0, rotV = 0, exposure = 1;
  float toRoom[3][4]{};
  float row3[64][4]{}; // each row's specular fields (e48, e68, e72, e28)
};
// (render worker) every tapped term recomputed with remake_coat_math.h and compared, logged as
// "[rmdeferred] check: coat ... PASS|FAIL"
void checkTap(const float* rec, const CheckLu& lu);
// (render worker) the coated draws over the lit pixels of their own surfaces
void pass(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const FrameIn& f, const Part& p,
          const std::vector<DrawIn>& draws);

} // namespace rcoat

// (room_deferred.cpp, main thread) the light pass's WGSL: room_light.cpp's uniform block and the apply's bindings and
// functions, which the coating's WGSL follows
const char* roomDeferredApplyWgsl();
