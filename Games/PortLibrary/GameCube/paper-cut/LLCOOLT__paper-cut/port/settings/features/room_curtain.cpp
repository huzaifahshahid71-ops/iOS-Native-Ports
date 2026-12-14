// The remake look's stage curtain shadow (port/include/port/room_curtain.h). As the remake draws it: the curtain's
// cloth (the receivers) drawn as usual; then, once per curtain draw, a screen target cleared to 1; the shapes walked
// in ascending order of their names' trailing integers; each shadow shape (a caster) writes its picture's red into
// the target keeping the minimum, with no depth test; each cloth shape after at least one caster multiplies the
// frame at its own pixels by the target's red as it stands then. The formulas are port/include/port/
// remake_offs_math.h's (sortIndex, castersBefore, casterMin, receiverOut), mirrored in the WGSL below.
//
// How it is drawn here (GX has neither a minimum blend nor a second target): one encoder task, its own targets.
// Pass A draws the cloth shapes into a depth of its own and an R8Uint target holding, for the nearest cloth shape at
// each pixel, how many casters come before it in the order (0: none, the pixel is left alone; its cut-outs cut by
// its picture's alpha test). Pass B draws, for each count L used, the first L casters into layer L - 1 of an R8
// array cleared to 1, keeping the minimum. Then one custom draw in the frame's own pass multiplies every marked
// pixel by its layer's red. Game thread: take() and flush(); render worker: the task and the draw.
#include "port/room_curtain.h"

#include <aurora/gfx.hpp>
#include <aurora/scene.h>
#include <dolphin/gx.h>
#include <webgpu/webgpu_cpp.h>

#include <SDL3/SDL_log.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include "port/remake_offs_math.h"
#include "port/room_deferred.h"
#include "port/worker_pipelines.h"

namespace rcur {
namespace {

constexpr int kMaxLayers = 8;     // (the casters a cloth shape can see: the curtain has 7, the last read by none)
constexpr size_t kMaxShapes = 256;

bool envOffK(const char* k) {
  const char* v = std::getenv(k);
  return v != nullptr && v[0] == '0';
}

// ----------------------------------------------------------------------------------------- the shaders ---
constexpr const char* kDrawWgsl = R"(
struct View { proj: mat4x4f };
@group(0) @binding(0) var<uniform> view: View;
// x: the cloth's cut-out (its alpha test, < 0 none), y: a caster's red without a picture, z: 1 its picture is read,
// w: the cloth's count of casters before it
struct Shp { p: vec4f };
@group(1) @binding(0) var<uniform> shp: Shp;
@group(1) @binding(1) var pic: texture_2d<f32>;
@group(1) @binding(2) var smp: sampler;

struct VIn {
  @location(0) v: vec3f,
  @location(1) uv: vec2f,
};
struct VOut {
  @builtin(position) clip: vec4f,
  @location(0) uv: vec2f,
};

@vertex
fn vs_main(in: VIn) -> VOut {
  var o: VOut;
  o.clip = vec4f(in.v, 1.0) * view.proj;
  o.uv = in.uv;
  return o;
}

// pass A: the nearest cloth shape's count of casters before it
@fragment
fn fs_recv(in: VOut) -> @location(0) u32 {
  let c = textureSample(pic, smp, in.uv);
  if (shp.p.z > 0.5 && shp.p.x >= 0.0 && c.a < shp.p.x) {
    discard;
  }
  return u32(shp.p.w);
}

// pass B: a caster's red (casterMin by the blend's minimum)
@fragment
fn fs_cast(in: VOut) -> @location(0) vec4f {
  let c = textureSample(pic, smp, in.uv);
  let r = select(shp.p.y, c.r, shp.p.z > 0.5);
  return vec4f(r, r, r, 1.0);
}
)";

constexpr const char* kApplyWgsl = R"(
@group(0) @binding(0) var ids: texture_2d<u32>;
@group(0) @binding(1) var shade: texture_2d_array<f32>;

@vertex
fn vs_full(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  let c = vec2f(f32((i << 1u) & 2u), f32(i & 2u));
  return vec4f(c.x * 2.0 - 1.0, 1.0 - c.y * 2.0, 0.5, 1.0);
}

// receiverOut: the frame times the target's red (the blend multiplies), at the marked pixels only
@fragment
fn fs_apply(@builtin(position) q: vec4f) -> @location(0) vec4f {
  let d = vec2i(textureDimensions(ids));
  let px = vec2i(floor(q.xy));
  if (px.x >= d.x || px.y >= d.y) {
    discard;
  }
  let k = textureLoad(ids, px, 0).r;
  if (k == 0u) {
    discard;
  }
  let r = textureLoad(shade, px, i32(k) - 1, 0).r;
  return vec4f(r, r, r, 1.0);
}
)";

constexpr wgpu::TextureFormat kIds = wgpu::TextureFormat::R8Uint;
constexpr wgpu::TextureFormat kShade = wgpu::TextureFormat::R8Unorm;
constexpr wgpu::TextureFormat kDepth = wgpu::TextureFormat::Depth32Float;

// ------------------------------------------------------------------------------------- game thread side ---
struct TexUp {
  const void* key = nullptr;
  int w = 0, h = 0;
  wgpu::TextureFormat fmt = wgpu::TextureFormat::RGBA8Unorm;
  int bw = 1, bh = 1, bpb = 4;
  std::vector<uint8_t> bytes;
};
struct Rec {
  bool caster = false;
  int order = 0;
  int count = 0; // (a cloth shape: the casters before it; a caster: its place among the casters)
  aurora::gfx::Range v, i, u;
  uint32_t ni = 0;
  const void* tex = nullptr;
  int wrapS = 1, wrapT = 1;
};
struct Packet {
  uint64_t seq = 0;
  std::vector<Rec> recs;
  std::vector<std::shared_ptr<TexUp>> ups;
  bool dropTex = false;
  aurora::gfx::Range view;
  float vp[4]{};
  float dr[2]{0, 1};
  bool reversed = false;
  int layers = 0;
  uint32_t w = 0, h = 0;
};
struct Pending {
  bool caster = false;
  int order = 0;
  std::vector<float> verts; // view xyz, uv
  std::vector<uint32_t> idx;
  const void* tex = nullptr;
  bool picture = false;
  int wrapS = 1, wrapT = 1;
  float alphaRef = -1.0f, fallback = 0.75f;
};

std::mutex sPacketMutex;
std::map<uint64_t, std::shared_ptr<Packet>> sPackets;
uint64_t sSeq = 0;
std::vector<Pending> sPending;
std::vector<std::shared_ptr<TexUp>> sUps;
struct Sent {
  int w = 0, h = 0;
  size_t size = 0;
  const uint8_t* bytes = nullptr; // (a Tex freed and another made at its address: its bytes elsewhere, sent again)
};
std::unordered_map<const void*, Sent> sSent;
bool sDropTex = false;

aurora::gfx::EncoderTaskId sTask = aurora::gfx::InvalidEncoderTask;
aurora::gfx::DrawTypeId sApply = aurora::gfx::InvalidDrawType;
bool sUnsupported = false;

// a packed PC format's WebGPU format (its sRGB variant when `srgb`), block size and bytes per block
bool packedFormat(uint32_t fmt, bool srgb, wgpu::TextureFormat& out, int& bw, int& bh, int& bpb) {
  using F = wgpu::TextureFormat;
  bw = bh = 4;
  bpb = 16;
  if (fmt == GX_TF_BC1_PC) {
    out = srgb ? F::BC1RGBAUnormSrgb : F::BC1RGBAUnorm;
    bpb = 8;
    return true;
  }
  if (fmt == GX_TF_BC3_PC) {
    out = srgb ? F::BC3RGBAUnormSrgb : F::BC3RGBAUnorm;
    return true;
  }
  if (fmt == GX_TF_BC7_PC) {
    out = srgb ? F::BC7RGBAUnormSrgb : F::BC7RGBAUnorm;
    return true;
  }
  if (fmt >= GX_TF_ASTC4x4_PC && fmt <= GX_TF_ASTC12x12_PC) {
    static const int kDim[14][2] = {{4, 4}, {5, 4}, {5, 5}, {6, 5}, {6, 6}, {8, 5}, {8, 6},
                                    {8, 8}, {10, 5}, {10, 6}, {10, 8}, {10, 10}, {12, 10}, {12, 12}};
    static const F kU[14] = {F::ASTC4x4Unorm,   F::ASTC5x4Unorm,   F::ASTC5x5Unorm,   F::ASTC6x5Unorm,
                             F::ASTC6x6Unorm,   F::ASTC8x5Unorm,   F::ASTC8x6Unorm,   F::ASTC8x8Unorm,
                             F::ASTC10x5Unorm,  F::ASTC10x6Unorm,  F::ASTC10x8Unorm,  F::ASTC10x10Unorm,
                             F::ASTC12x10Unorm, F::ASTC12x12Unorm};
    static const F kS[14] = {F::ASTC4x4UnormSrgb,   F::ASTC5x4UnormSrgb,   F::ASTC5x5UnormSrgb,
                             F::ASTC6x5UnormSrgb,   F::ASTC6x6UnormSrgb,   F::ASTC8x5UnormSrgb,
                             F::ASTC8x6UnormSrgb,   F::ASTC8x8UnormSrgb,   F::ASTC10x5UnormSrgb,
                             F::ASTC10x6UnormSrgb,  F::ASTC10x8UnormSrgb,  F::ASTC10x10UnormSrgb,
                             F::ASTC12x10UnormSrgb, F::ASTC12x12UnormSrgb};
    const int i = int(fmt - GX_TF_ASTC4x4_PC);
    out = srgb ? kS[i] : kU[i];
    bw = kDim[i][0];
    bh = kDim[i][1];
    return true;
  }
  return false;
}

// a picture's level 0 for the worker (RGBA8 rows from GameCube RGBA8 tiles: 4 x 4 texels, 32 bytes of AR pairs
// then 32 of GB). False: a picture not read here
bool pictureUp(const TexRef& t, TexUp& up) {
  if (t.key == nullptr || t.bytes == nullptr || t.w <= 0 || t.h <= 0 || t.w > 8192 || t.h > 8192) {
    return false;
  }
  up.key = t.key;
  up.w = t.w;
  up.h = t.h;
  if (t.packed) {
    if (!packedFormat(t.fmt, t.srgb, up.fmt, up.bw, up.bh, up.bpb)) {
      return false;
    }
    const size_t n = size_t((t.w + up.bw - 1) / up.bw) * size_t((t.h + up.bh - 1) / up.bh) * size_t(up.bpb);
    if (n > t.size) {
      return false;
    }
    up.bytes.assign(t.bytes, t.bytes + n);
    return true;
  }
  up.fmt = t.srgb ? wgpu::TextureFormat::RGBA8UnormSrgb : wgpu::TextureFormat::RGBA8Unorm;
  up.bw = up.bh = 1;
  up.bpb = 4;
  const size_t n = size_t(t.w) * size_t(t.h) * 4;
  if (t.rows) {
    if (n > t.size) {
      return false;
    }
    up.bytes.assign(t.bytes, t.bytes + n);
    return true;
  }
  const int tx = (t.w + 3) / 4, ty = (t.h + 3) / 4;
  if (size_t(tx) * size_t(ty) * 64 > t.size) {
    return false;
  }
  up.bytes.assign(n, 0);
  for (int by = 0; by < ty; by++) {
    for (int bx = 0; bx < tx; bx++) {
      const uint8_t* b = t.bytes + (size_t(by) * size_t(tx) + size_t(bx)) * 64;
      for (int k = 0; k < 16; k++) {
        const int x = bx * 4 + (k & 3), y = by * 4 + (k >> 2);
        if (x >= t.w || y >= t.h) {
          continue;
        }
        uint8_t* o = &up.bytes[(size_t(y) * size_t(t.w) + size_t(x)) * 4];
        o[0] = b[k * 2 + 1];
        o[1] = b[32 + k * 2];
        o[2] = b[32 + k * 2 + 1];
        o[3] = b[k * 2];
      }
    }
  }
  return true;
}

void taskRun(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const void* data,
             size_t size, void*);
void applyDraw(const aurora::gfx::DrawContext& ctx, const wgpu::RenderPassEncoder& pass, const void* data,
               size_t size, void*);

bool registered() {
  if (sUnsupported) {
    return false;
  }
  if (sTask == aurora::gfx::InvalidEncoderTask) {
    sTask = aurora::gfx::register_encoder_task_type({.label = "Remake curtain shadow", .callback = taskRun});
    sApply = aurora::gfx::register_draw_type({.label = "Remake curtain shadow apply", .draw = applyDraw});
    if (sTask == aurora::gfx::InvalidEncoderTask || sApply == aurora::gfx::InvalidDrawType) {
      SDL_Log("remake curtain: no custom draws here: the curtain's shadow shapes multiply as before");
      sUnsupported = true;
      return false;
    }
  }
  return true;
}

// ------------------------------------------------------------------------------------ render worker side ---
std::mutex sGpuMutex; // (the modules and layouts: made on the main thread by the pipeline builds)
wgpu::ShaderModule sDrawModule, sApplyModule;
wgpu::BindGroupLayout sViewLayout, sShapeLayout, sApplyLayout;

const aurora::gfx::RenderTargetLayout& recvLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4355525431ull; // (ours: no Aurora layout has it)
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].format = kIds;
    l.depthStencilFormat = kDepth;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
const aurora::gfx::RenderTargetLayout& castLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4355525432ull;
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].format = kShade;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}

void drawModules(const wgpu::Device& dev) {
  if (sDrawModule) {
    return;
  }
  wgpu::ShaderSourceWGSL src{};
  src.code = kDrawWgsl;
  const wgpu::ShaderModuleDescriptor md{.nextInChain = &src, .label = "Remake curtain shadow"};
  sDrawModule = dev.CreateShaderModule(&md);
  const wgpu::BindGroupLayoutEntry ve[] = {
      {.binding = 0,
       .visibility = wgpu::ShaderStage::Vertex,
       .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = 64}},
  };
  const wgpu::BindGroupLayoutDescriptor vd{.label = "Remake curtain view", .entryCount = 1, .entries = ve};
  sViewLayout = dev.CreateBindGroupLayout(&vd);
  const wgpu::BindGroupLayoutEntry se[] = {
      {.binding = 0,
       .visibility = wgpu::ShaderStage::Fragment,
       .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = 16}},
      {.binding = 1,
       .visibility = wgpu::ShaderStage::Fragment,
       .texture = {.sampleType = wgpu::TextureSampleType::Float, .viewDimension = wgpu::TextureViewDimension::e2D}},
      {.binding = 2, .visibility = wgpu::ShaderStage::Fragment, .sampler = {.type = wgpu::SamplerBindingType::Filtering}},
  };
  const wgpu::BindGroupLayoutDescriptor sd{.label = "Remake curtain shape", .entryCount = 3, .entries = se};
  sShapeLayout = dev.CreateBindGroupLayout(&sd);
}

// (main thread) the passes' pipelines: 0 the cloth into the counts (normal depth: less), 1 the same with reversed
// depth (greater), 2 the casters into a layer (the minimum)
wgpu::RenderPipeline drawBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  drawModules(dev);
  if (!sDrawModule || !sViewLayout || !sShapeLayout) {
    return {};
  }
  const wgpu::VertexAttribute attrs[] = {
      {.format = wgpu::VertexFormat::Float32x3, .offset = 0, .shaderLocation = 0},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 12, .shaderLocation = 1},
  };
  const wgpu::VertexBufferLayout vbl{.stepMode = wgpu::VertexStepMode::Vertex,
                                     .arrayStride = 20,
                                     .attributeCount = 2,
                                     .attributes = attrs};
  const bool cast = variant == 2;
  using BC = decltype(wgpu::BlendState::color);
  const BC mn{
      .operation = wgpu::BlendOperation::Min, .srcFactor = wgpu::BlendFactor::One, .dstFactor = wgpu::BlendFactor::One};
  const wgpu::BlendState minBlend{.color = mn, .alpha = mn};
  wgpu::ColorTargetState target{.format = cast ? kShade : kIds, .blend = cast ? &minBlend : nullptr};
  const wgpu::FragmentState fragment{
      .module = sDrawModule, .entryPoint = cast ? "fs_cast" : "fs_recv", .targetCount = 1, .targets = &target};
  const wgpu::BindGroupLayout groups[2] = {sViewLayout, sShapeLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 2, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::DepthStencilState depth{
      .format = kDepth,
      .depthWriteEnabled = wgpu::OptionalBool::True,
      .depthCompare = variant == 1 ? wgpu::CompareFunction::Greater : wgpu::CompareFunction::Less,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = cast ? "Remake curtain casters" : "Remake curtain cloth",
      .layout = pl,
      .vertex = {.module = sDrawModule, .entryPoint = "vs_main", .bufferCount = 1, .buffers = &vbl},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList, .cullMode = wgpu::CullMode::None},
      .depthStencil = cast ? nullptr : &depth,
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sDrawCache{"remake curtain", drawBuild};

// (main thread) the multiply into the frame's own pass, for its layout
wgpu::RenderPipeline applyBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout& lay, int) {
  std::unique_lock lock{sGpuMutex};
  if (!sApplyModule) {
    wgpu::ShaderSourceWGSL src{};
    src.code = kApplyWgsl;
    const wgpu::ShaderModuleDescriptor md{.nextInChain = &src, .label = "Remake curtain shadow apply"};
    sApplyModule = dev.CreateShaderModule(&md);
    const wgpu::BindGroupLayoutEntry e[] = {
        {.binding = 0,
         .visibility = wgpu::ShaderStage::Fragment,
         .texture = {.sampleType = wgpu::TextureSampleType::Uint, .viewDimension = wgpu::TextureViewDimension::e2D}},
        {.binding = 1,
         .visibility = wgpu::ShaderStage::Fragment,
         .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                     .viewDimension = wgpu::TextureViewDimension::e2DArray}},
    };
    const wgpu::BindGroupLayoutDescriptor d{.label = "Remake curtain apply", .entryCount = 2, .entries = e};
    sApplyLayout = dev.CreateBindGroupLayout(&d);
  }
  if (!sApplyModule || !sApplyLayout) {
    return {};
  }
  // (the frame x src in colour; its alpha kept: the scene's alpha carries the room light's marks)
  using BC = decltype(wgpu::BlendState::color);
  const BC mulC{
      .operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::Zero, .dstFactor = wgpu::BlendFactor::Src};
  const BC keepA{
      .operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::Zero, .dstFactor = wgpu::BlendFactor::One};
  const wgpu::BlendState mul{.color = mulC, .alpha = keepA};
  wgpu::ColorTargetState targets[aurora::gfx::MaxColorAttachments]{};
  const uint32_t count = std::max<uint32_t>(lay.colorAttachmentCount, 1);
  for (uint32_t i = 0; i < count && i < aurora::gfx::MaxColorAttachments; ++i) {
    targets[i].format = lay.colorAttachments[i].format;
    if (i == aurora::gfx::SceneColorAttachmentIndex) {
      targets[i].blend = &mul;
      targets[i].writeMask = wgpu::ColorWriteMask::Red | wgpu::ColorWriteMask::Green | wgpu::ColorWriteMask::Blue;
    } else {
      targets[i].writeMask = wgpu::ColorWriteMask::None;
    }
  }
  const wgpu::FragmentState fragment{
      .module = sApplyModule, .entryPoint = "fs_apply", .targetCount = count, .targets = targets};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sApplyLayout};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::DepthStencilState depth{
      .format = lay.depthStencilFormat,
      .depthWriteEnabled = wgpu::OptionalBool::False,
      .depthCompare = wgpu::CompareFunction::Always,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake curtain shadow apply",
      .layout = pl,
      .vertex = {.module = sApplyModule, .entryPoint = "vs_full"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .depthStencil = lay.depthStencilFormat != wgpu::TextureFormat::Undefined ? &depth : nullptr,
      .multisample = {.count = std::max<uint32_t>(lay.sampleCount, 1), .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sApplyCache{"remake curtain apply", applyBuild};

// (render worker) the pictures, the targets, the samplers
struct GpuTex {
  wgpu::Texture tex;
  wgpu::TextureView view;
};
std::unordered_map<const void*, GpuTex> sTexs;
GpuTex sWhite;
std::map<int, wgpu::Sampler> sSamplers;
struct Targets {
  uint32_t w = 0, h = 0;
  int layers = 0;
  wgpu::Texture depth, ids, shade;
  wgpu::TextureView depthV, idsV, shadeV;
  wgpu::TextureView layerV[kMaxLayers];
} sT;
uint64_t sDone = 0; // (the packet whose passes the targets hold now)

wgpu::Sampler samplerFor(const wgpu::Device& dev, int ws, int wt) {
  const int key = ws * 16 + wt;
  auto it = sSamplers.find(key);
  if (it != sSamplers.end()) {
    return it->second;
  }
  auto mode = [](int w) {
    return w == GX_CLAMP ? wgpu::AddressMode::ClampToEdge
           : w == GX_MIRROR ? wgpu::AddressMode::MirrorRepeat
                            : wgpu::AddressMode::Repeat;
  };
  const wgpu::SamplerDescriptor sd{
      .label = "Remake curtain",
      .addressModeU = mode(ws),
      .addressModeV = mode(wt),
      .magFilter = wgpu::FilterMode::Linear,
      .minFilter = wgpu::FilterMode::Linear,
      .mipmapFilter = wgpu::MipmapFilterMode::Linear,
  };
  return sSamplers[key] = dev.CreateSampler(&sd);
}

void upload(const wgpu::Device& dev, const wgpu::Queue& q, const TexUp& up) {
  const wgpu::TextureDescriptor td{
      .label = "Remake curtain picture",
      .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
      .size = {uint32_t(up.w), uint32_t(up.h), 1},
      .format = up.fmt,
  };
  GpuTex g;
  g.tex = dev.CreateTexture(&td);
  if (!g.tex) {
    return;
  }
  const uint32_t bx = uint32_t((up.w + up.bw - 1) / up.bw), by = uint32_t((up.h + up.bh - 1) / up.bh);
  const wgpu::TexelCopyTextureInfo dst{.texture = g.tex};
  const wgpu::TexelCopyBufferLayout layout{.bytesPerRow = bx * uint32_t(up.bpb), .rowsPerImage = by};
  const wgpu::Extent3D ext{bx * uint32_t(up.bw), by * uint32_t(up.bh), 1};
  q.WriteTexture(&dst, up.bytes.data(), up.bytes.size(), &layout, &ext);
  g.view = g.tex.CreateView();
  sTexs[up.key] = std::move(g);
}

bool targets(const wgpu::Device& dev, uint32_t w, uint32_t h, int layers) {
  if (sT.w == w && sT.h == h && sT.layers >= layers && sT.depthV) {
    return true;
  }
  sT = {};
  const int nl = std::max(layers, 1);
  const wgpu::TextureDescriptor dd{.label = "Remake curtain depth",
                                   .usage = wgpu::TextureUsage::RenderAttachment,
                                   .size = {w, h, 1},
                                   .format = kDepth};
  const wgpu::TextureDescriptor id{.label = "Remake curtain counts",
                                   .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
                                   .size = {w, h, 1},
                                   .format = kIds};
  const wgpu::TextureDescriptor sd{.label = "Remake curtain shadow target",
                                   .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
                                   .size = {w, h, uint32_t(nl)},
                                   .format = kShade};
  sT.depth = dev.CreateTexture(&dd);
  sT.ids = dev.CreateTexture(&id);
  sT.shade = dev.CreateTexture(&sd);
  if (!sT.depth || !sT.ids || !sT.shade) {
    sT = {};
    return false;
  }
  sT.depthV = sT.depth.CreateView();
  sT.idsV = sT.ids.CreateView();
  const wgpu::TextureViewDescriptor av{.dimension = wgpu::TextureViewDimension::e2DArray,
                                       .baseArrayLayer = 0,
                                       .arrayLayerCount = uint32_t(nl)};
  sT.shadeV = sT.shade.CreateView(&av);
  for (int l = 0; l < nl; l++) {
    const wgpu::TextureViewDescriptor lv{.dimension = wgpu::TextureViewDimension::e2D,
                                         .baseArrayLayer = uint32_t(l),
                                         .arrayLayerCount = 1};
    sT.layerV[l] = sT.shade.CreateView(&lv);
  }
  sT.w = w;
  sT.h = h;
  sT.layers = nl;
  return true;
}

void taskRun(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const void* data,
             size_t size, void*) {
  if (size != sizeof(uint64_t)) {
    return;
  }
  uint64_t seq;
  std::memcpy(&seq, data, sizeof seq);
  std::shared_ptr<Packet> p;
  {
    std::lock_guard lock{sPacketMutex};
    auto it = sPackets.find(seq);
    if (it == sPackets.end()) {
      return;
    }
    p = it->second;
    sPackets.erase(it);
  }
  if (p->dropTex) {
    sTexs.clear();
  }
  for (const auto& up : p->ups) {
    upload(ctx.device, ctx.queue, *up);
  }
  if (!sWhite.tex) {
    const wgpu::TextureDescriptor td{.label = "Remake curtain white",
                                     .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
                                     .size = {1, 1, 1},
                                     .format = wgpu::TextureFormat::RGBA8Unorm};
    sWhite.tex = ctx.device.CreateTexture(&td);
    if (sWhite.tex) {
      const uint8_t px[4] = {255, 255, 255, 255};
      const wgpu::TexelCopyTextureInfo dst{.texture = sWhite.tex};
      const wgpu::TexelCopyBufferLayout layout{.bytesPerRow = 4, .rowsPerImage = 1};
      const wgpu::Extent3D ext{1, 1, 1};
      ctx.queue.WriteTexture(&dst, px, 4, &layout, &ext);
      sWhite.view = sWhite.tex.CreateView();
    }
  }
  if (!sWhite.view || p->recs.empty() || !targets(ctx.device, p->w, p->h, p->layers)) {
    return;
  }
  aurora::gfx::DrawContext rdc{};
  rdc.layout = recvLayout();
  aurora::gfx::DrawContext cdc{};
  cdc.layout = castLayout();
  const wgpu::RenderPipeline recvPl = sDrawCache.get(rdc, p->reversed ? 1 : 0);
  const wgpu::RenderPipeline castPl = sDrawCache.get(cdc, 2);
  wgpu::BindGroupLayout viewLayout, shapeLayout;
  {
    std::lock_guard lock{sGpuMutex};
    viewLayout = sViewLayout;
    shapeLayout = sShapeLayout;
  }
  if (!recvPl || !castPl || !viewLayout || !shapeLayout) {
    return; // (the pipelines still building: this curtain draw unshadowed)
  }
  const wgpu::BindGroupEntry ve{.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->view.offset, .size = 64};
  const wgpu::BindGroupDescriptor vbd{.layout = viewLayout, .entryCount = 1, .entries = &ve};
  const wgpu::BindGroup viewGroup = ctx.device.CreateBindGroup(&vbd);
  std::vector<wgpu::BindGroup> groups(p->recs.size());
  for (size_t i = 0; i < p->recs.size(); i++) {
    const Rec& r = p->recs[i];
    const auto it = r.tex != nullptr ? sTexs.find(r.tex) : sTexs.end();
    const wgpu::TextureView pic = it != sTexs.end() && it->second.view ? it->second.view : sWhite.view;
    const wgpu::BindGroupEntry se[] = {
        {.binding = 0, .buffer = ctx.uniformBuffer, .offset = r.u.offset, .size = 16},
        {.binding = 1, .textureView = pic},
        {.binding = 2, .sampler = samplerFor(ctx.device, r.wrapS, r.wrapT)},
    };
    const wgpu::BindGroupDescriptor sbd{.layout = shapeLayout, .entryCount = 3, .entries = se};
    groups[i] = ctx.device.CreateBindGroup(&sbd);
  }
  auto drawRec = [&](const wgpu::RenderPassEncoder& pass, size_t i) {
    const Rec& r = p->recs[i];
    pass.SetBindGroup(1, groups[i], 0, nullptr);
    pass.SetVertexBuffer(0, ctx.vertexBuffer, r.v.offset, r.v.size);
    pass.SetIndexBuffer(ctx.indexBuffer, wgpu::IndexFormat::Uint32, r.i.offset, r.i.size);
    pass.DrawIndexed(r.ni);
  };
  auto viewport = [&](const wgpu::RenderPassEncoder& pass) {
    pass.SetViewport(p->vp[0], p->vp[1], p->vp[2], p->vp[3], p->dr[0], p->dr[1]);
  };
  // pass A: the nearest cloth shape's count, the curtain's own depth
  {
    const wgpu::RenderPassColorAttachment ca{.view = sT.idsV,
                                             .loadOp = wgpu::LoadOp::Clear,
                                             .storeOp = wgpu::StoreOp::Store,
                                             .clearValue = {0, 0, 0, 0}};
    const wgpu::RenderPassDepthStencilAttachment da{.view = sT.depthV,
                                                    .depthLoadOp = wgpu::LoadOp::Clear,
                                                    .depthStoreOp = wgpu::StoreOp::Discard,
                                                    .depthClearValue = p->reversed ? 0.0f : 1.0f};
    const wgpu::RenderPassDescriptor rp{.label = "Remake curtain cloth",
                                        .colorAttachmentCount = 1,
                                        .colorAttachments = &ca,
                                        .depthStencilAttachment = &da};
    const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
    pass.SetPipeline(recvPl);
    viewport(pass);
    pass.SetBindGroup(0, viewGroup, 0, nullptr);
    for (size_t i = 0; i < p->recs.size(); i++) {
      if (!p->recs[i].caster) {
        drawRec(pass, i);
      }
    }
    pass.End();
  }
  // pass B: each count's layer, its casters' minimum over 1
  for (int l = 1; l <= p->layers && l <= sT.layers; l++) {
    const wgpu::RenderPassColorAttachment ca{.view = sT.layerV[l - 1],
                                             .loadOp = wgpu::LoadOp::Clear,
                                             .storeOp = wgpu::StoreOp::Store,
                                             .clearValue = {1, 1, 1, 1}};
    const wgpu::RenderPassDescriptor rp{
        .label = "Remake curtain casters", .colorAttachmentCount = 1, .colorAttachments = &ca};
    const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
    pass.SetPipeline(castPl);
    viewport(pass);
    pass.SetBindGroup(0, viewGroup, 0, nullptr);
    for (size_t i = 0; i < p->recs.size(); i++) {
      if (p->recs[i].caster && p->recs[i].count < l) {
        drawRec(pass, i);
      }
    }
    pass.End();
  }
  sDone = seq;
}

void applyDraw(const aurora::gfx::DrawContext& ctx, const wgpu::RenderPassEncoder& pass, const void* data,
               size_t size, void*) {
  if (size != sizeof(uint64_t)) {
    return;
  }
  uint64_t seq;
  std::memcpy(&seq, data, sizeof seq);
  if (seq != sDone || !sT.idsV || !sT.shadeV) {
    return; // (its passes didn't run: the cloth stays unshadowed this frame)
  }
  const wgpu::RenderPipeline pl = sApplyCache.get(ctx, 0);
  wgpu::BindGroupLayout layout;
  {
    std::lock_guard lock{sGpuMutex};
    layout = sApplyLayout;
  }
  if (!pl || !layout) {
    return;
  }
  const wgpu::BindGroupEntry e[] = {
      {.binding = 0, .textureView = sT.idsV},
      {.binding = 1, .textureView = sT.shadeV},
  };
  const wgpu::BindGroupDescriptor bd{.layout = layout, .entryCount = 2, .entries = e};
  pass.SetPipeline(pl);
  pass.SetBindGroup(0, ctx.device.CreateBindGroup(&bd), 0, nullptr);
  const auto& color = ctx.layout.colorAttachments[aurora::gfx::SceneColorAttachmentIndex];
  const uint32_t w = std::max<uint32_t>(color.width, 1), h = std::max<uint32_t>(color.height, 1);
  pass.SetViewport(0.f, 0.f, float(w), float(h), 0.f, 1.f);
  pass.SetScissorRect(0, 0, w, h);
  pass.Draw(3);
}

} // namespace

bool on() {
  static const bool v = rdef::on() && !envOffK("TTYD_REMAKE_CURTAIN_SHADOW");
  return v && registered();
}

void roomChanged() {
  // (the pictures' keys are Tex addresses: the next room's can reuse one, so nothing counts as sent from here, and
  // the worker's copies go with the next packet)
  if (!sSent.empty() || !sUps.empty()) {
    sSent.clear();
    sUps.clear(); // (the last room's, not sent yet)
    sDropTex = true;
  }
}

bool take(const Shape& s) {
  if (!on() || aurora::gfx::is_offscreen() || s.pos == nullptr || s.uv == nullptr || s.idx == nullptr || s.nv == 0 ||
      s.ni < 3 || sPending.size() >= kMaxShapes) {
    return false;
  }
  Pending pd;
  pd.caster = s.caster;
  pd.order = roffm::sortIndex(s.name);
  if (pd.order < 0) {
    pd.order = 0; // (no trailing integer: first; the curtain's shapes all have one)
  }
  pd.fallback = s.fallback;
  pd.alphaRef = s.caster ? -1.0f : s.alphaRef;
  // the vertices into view space here (the matrix the draw loaded), the picture's UV transform applied
  pd.verts.resize(s.nv * 5);
  for (size_t v = 0; v < s.nv; v++) {
    const float* q = &s.pos[v * 3];
    for (int r = 0; r < 3; r++) {
      pd.verts[v * 5 + size_t(r)] = s.mv[r][0] * q[0] + s.mv[r][1] * q[1] + s.mv[r][2] * q[2] + s.mv[r][3];
    }
    const float u = s.uv[v * 2], w = s.uv[v * 2 + 1];
    pd.verts[v * 5 + 3] = s.srtOn ? s.srt[0][0] * u + s.srt[0][1] * w + s.srt[0][3] : u;
    pd.verts[v * 5 + 4] = s.srtOn ? s.srt[1][0] * u + s.srt[1][1] * w + s.srt[1][3] : w;
  }
  pd.idx.reserve(s.ni);
  for (size_t i = 0; i < s.ni; i++) {
    if (s.idx[i] >= s.nv) {
      return false;
    }
    pd.idx.push_back(s.idx[i]);
  }
  // its picture: sent once (again when it changes)
  if (s.tex.key != nullptr) {
    const auto it = sSent.find(s.tex.key);
    const bool sent = it != sSent.end() && it->second.w == s.tex.w && it->second.h == s.tex.h &&
                      it->second.size == s.tex.size && it->second.bytes == s.tex.bytes;
    if (sent) {
      pd.picture = true;
    } else {
      auto up = std::make_shared<TexUp>();
      if (pictureUp(s.tex, *up)) {
        if (sSent.size() > 64) {
          sSent.clear();
          sDropTex = true;
        }
        sSent[s.tex.key] = Sent{s.tex.w, s.tex.h, s.tex.size, s.tex.bytes};
        sUps.push_back(std::move(up));
        pd.picture = true;
      }
    }
    pd.tex = pd.picture ? s.tex.key : nullptr;
    pd.wrapS = s.tex.wrapS;
    pd.wrapT = s.tex.wrapT;
  }
  const bool caster = pd.caster;
  sPending.push_back(std::move(pd));
  return caster;
}

void flush() {
  if (sPending.empty()) {
    return;
  }
  std::vector<Pending> pend;
  pend.swap(sPending);
  // the casters in ascending order (stable: a tie keeps the draw's order; ties share an order and min commutes)
  std::vector<int> casterOrders;
  for (const Pending& pd : pend) {
    if (pd.caster) {
      casterOrders.push_back(pd.order);
    }
  }
  std::sort(casterOrders.begin(), casterOrders.end());
  int layers = 0;
  std::vector<int> counts(pend.size(), 0);
  for (size_t i = 0; i < pend.size(); i++) {
    if (pend[i].caster) {
      // its place among the casters: drawn into every layer that counts more casters than its place
      counts[i] = roffm::castersBefore(casterOrders.data(), int(casterOrders.size()), pend[i].order);
    } else {
      counts[i] = std::min(roffm::castersBefore(casterOrders.data(), int(casterOrders.size()), pend[i].order),
                           kMaxLayers);
      layers = std::max(layers, counts[i]);
    }
  }
  if (layers == 0) {
    return; // (no cloth after a caster: nothing to multiply; the casters were never the frame's)
  }
  AuroraSceneView view;
  if (!aurora_scene_view(&view) || view.viewport[2] < 1.0f || view.viewport[3] < 1.0f) {
    return;
  }
  auto p = std::make_shared<Packet>();
  std::memcpy(p->vp, view.viewport, sizeof p->vp);
  p->vp[0] = std::max(p->vp[0], 0.0f);
  p->vp[1] = std::max(p->vp[1], 0.0f);
  p->dr[0] = view.depthRange[0];
  p->dr[1] = view.depthRange[1];
  p->reversed = view.reversedZ != 0;
  p->layers = layers;
  p->w = uint32_t(std::ceil(p->vp[0] + p->vp[2]));
  p->h = uint32_t(std::ceil(p->vp[1] + p->vp[3]));
  p->view = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(view.proj), sizeof view.proj);
  if (p->view.size == 0) {
    aurora::gfx::take_push_full();
    return;
  }
  for (size_t i = 0; i < pend.size(); i++) {
    // (a cloth shape no caster comes before is drawn too, marking its pixels 0: a shape behind it isn't taken)
    const Pending& pd = pend[i];
    Rec r;
    r.caster = pd.caster;
    r.order = pd.order;
    r.count = counts[i];
    r.tex = pd.tex;
    r.wrapS = pd.wrapS;
    r.wrapT = pd.wrapT;
    r.ni = uint32_t(pd.idx.size());
    const float u[4] = {pd.alphaRef, pd.fallback, pd.picture ? 1.0f : 0.0f, float(pd.caster ? 0 : counts[i])};
    r.u = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(u), sizeof u);
    r.v = aurora::gfx::push_verts(reinterpret_cast<const uint8_t*>(pd.verts.data()), pd.verts.size() * 4, 4);
    r.i = aurora::gfx::push_indices(reinterpret_cast<const uint8_t*>(pd.idx.data()), pd.idx.size() * 4, 4);
    if (r.u.size == 0 || r.v.size == 0 || r.i.size == 0) {
      aurora::gfx::take_push_full();
      return;
    }
    p->recs.push_back(r);
  }
  // (the pictures first seen: with this packet; put back for the next one if it doesn't go)
  p->ups.swap(sUps);
  p->dropTex = sDropTex;
  p->seq = ++sSeq;
  {
    std::lock_guard lock{sPacketMutex};
    // (a task never replayed: its packet dropped, but its pictures and its drop carried into this one, oldest
    // first: sSent says they were sent, so they'd never go again and their cloth would draw white)
    while (!sPackets.empty() && sPackets.size() >= 6) {
      const std::shared_ptr<Packet> old = sPackets.begin()->second;
      sPackets.erase(sPackets.begin());
      p->dropTex = p->dropTex || old->dropTex;
      p->ups.insert(p->ups.begin(), old->ups.begin(), old->ups.end());
    }
    sPackets[p->seq] = p;
  }
  const uint64_t seq = p->seq;
  if (!aurora::gfx::push_encoder_task(sTask, &seq, sizeof seq)) {
    std::lock_guard lock{sPacketMutex};
    sPackets.erase(seq);
    sUps.swap(p->ups);
    return;
  }
  sDropTex = false;
  aurora::gfx::push_custom_draw(sApply, &seq, sizeof seq);
}

} // namespace rcur
