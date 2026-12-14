// (tests) The remake look's term dump (port/include/port/remake_termdump.h): one frame's per-pixel lighting inputs
// and the room light pass's own per-term values, for tools/port/remake_termcheck.py. Off unless
// $TTYD_REMAKE_TERMDUMP names a folder; then nothing is drawn differently either, except in the isolation modes
// ($TTYD_REMAKE_TERMDUMP_ISO), which exist only to measure one input at a time.
//
// Files, for a room R and mode M:
//   R.M.json        the frame's constants (camera, the room's axes, the pass's inputs, rset::shownGx as a table)
//   R.M.gpu.json    the readback's size and slot names
//   R.M.tNN.f32     slot NN: width x height x 4 float32, rows top first (the pass's taps, room_light.cpp shade())
#include "port/remake_termdump.h"
#include "port/room_light.h"
#include "port/worker_pipelines.h"
#include "room_light_termdump.h"

#include <aurora/gfx.hpp>
#include <dolphin/gx.h>
#include <webgpu/webgpu_cpp.h>

#include <SDL3/SDL_log.h>

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace {

constexpr int kSlots = 16;
constexpr int kPairs = kSlots / 2;
const char* const kSlotNames[kSlots] = {"base",  "normal", "viewpos", "vis",  "occ",     "kept", "a0",   "amb",
                                        "sw",    "iw",     "litdisp", "lamp", "hl_lin",  "refl", "glow", "final"};

const char* dumpDir() {
  static const char* d = [] {
    const char* e = std::getenv("TTYD_REMAKE_TERMDUMP");
    return e != nullptr && e[0] != '\0' ? e : nullptr;
  }();
  return d;
}

const char* const kIsoNames[] = {"full", "albedo", "bake", "giraw", "iblraw", "sunraw", "gi", "ibl", "sun", "lamp"};

int isoMode() {
  static const int m = [] {
    const char* e = std::getenv("TTYD_REMAKE_TERMDUMP_ISO");
    if (dumpDir() == nullptr || e == nullptr) {
      return 0;
    }
    for (int i = 0; i < int(sizeof(kIsoNames) / sizeof(kIsoNames[0])); i++) {
      if (std::strcmp(e, kIsoNames[i]) == 0) {
        return i;
      }
    }
    return 0;
  }();
  return m;
}

std::mutex sMutex;
std::string sTag;                 // "<room>.<mode>" of the armed dump
std::atomic<bool> sArmed{false};  // the next HDR encoder task reads back

struct Pending {
  wgpu::Buffer buf[kSlots];
  wgpu::Texture tex[2];
  uint32_t w = 0, h = 0, pitch = 0;
  int wait = 0;   // frames until mapped
  bool mapped = false;
  std::string tag;
  std::atomic<int> left{0};
};
std::shared_ptr<Pending> sPending; // (render worker)

// the readback's layout: two RGBA32Float targets, no depth
constexpr wgpu::TextureFormat kFmt = wgpu::TextureFormat::RGBA32Float;
const aurora::gfx::RenderTargetLayout& termLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524C2D5445524D31ull; // (ours: "RL-TERM1")
    l.colorAttachmentCount = 2;
    l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[0].format = kFmt;
    l.colorAttachments[1].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[1].format = kFmt;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}

// (main thread) the pair `variant` of slots: fs_term with TD_SEL = variant
wgpu::RenderPipeline termBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  static wgpu::BindGroupLayout layout;
  static wgpu::ShaderModule module;
  if (!module) {
    std::string src;
    portRoomLightTermShared(dev, &layout, &src);
    wgpu::ShaderSourceWGSL source{};
    source.code = src.c_str();
    const wgpu::ShaderModuleDescriptor md{.nextInChain = &source, .label = "Room light term dump"};
    module = dev.CreateShaderModule(&md);
  }
  wgpu::ColorTargetState targets[2]{};
  targets[0].format = kFmt;
  targets[1].format = kFmt;
  wgpu::ConstantEntry sel{};
  sel.key = "TD_SEL";
  sel.value = double(variant);
  const wgpu::FragmentState fragment{
      .module = module, .entryPoint = "fs_term", .constantCount = 1, .constants = &sel, .targetCount = 2,
      .targets = targets};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &layout};
  const auto pipelineLayout = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Room light term dump",
      .layout = pipelineLayout,
      .vertex = {.module = module, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sCache{"room_light_termdump", termBuild};

void writeFile(const std::string& path, const void* data, size_t n) {
  if (FILE* f = std::fopen(path.c_str(), "wb")) {
    std::fwrite(data, 1, n, f);
    std::fclose(f);
  } else {
    SDL_Log("[termdump] can't write %s", path.c_str());
  }
}

// (render worker) the read back slots mapped once their frame is done; each written as it comes
void mapPending() {
  if (!sPending || sPending->mapped) {
    return;
  }
  if (sPending->wait-- > 0) {
    return;
  }
  std::shared_ptr<Pending> p = sPending;
  p->mapped = true;
  p->left = kSlots;
  const size_t bytes = size_t(p->pitch) * p->h;
  for (int s = 0; s < kSlots; s++) {
    wgpu::Buffer b = p->buf[s];
    p->buf[s].MapAsync(wgpu::MapMode::Read, 0, bytes, wgpu::CallbackMode::AllowSpontaneous,
                       [p, b, s](wgpu::MapAsyncStatus status, wgpu::StringView) {
                         const size_t row = size_t(p->w) * 16;
                         if (status == wgpu::MapAsyncStatus::Success) {
                           const auto* src = static_cast<const uint8_t*>(b.GetConstMappedRange(0, size_t(p->pitch) * p->h));
                           if (src != nullptr) {
                             std::vector<uint8_t> out(row * p->h);
                             for (uint32_t y = 0; y < p->h; y++) {
                               std::memcpy(out.data() + row * y, src + size_t(p->pitch) * y, row);
                             }
                             char name[16];
                             std::snprintf(name, sizeof name, ".t%02d.f32", s);
                             writeFile(std::string(dumpDir()) + "/" + p->tag + name, out.data(), out.size());
                           }
                           b.Unmap();
                         } else {
                           SDL_Log("[termdump] slot %d not mapped", s);
                         }
                         if (--p->left == 0) {
                           std::string j = "{\"width\": " + std::to_string(p->w) + ", \"height\": " +
                                           std::to_string(p->h) + ", \"slots\": [";
                           for (int k = 0; k < kSlots; k++) {
                             j += std::string(k ? ", " : "") + "\"" + kSlotNames[k] + "\"";
                           }
                           j += "]}\n";
                           writeFile(std::string(dumpDir()) + "/" + p->tag + ".gpu.json", j.data(), j.size());
                           SDL_Log("[termdump] %s written (%ux%u, %d slots)", p->tag.c_str(), p->w, p->h, kSlots);
                         }
                       });
  }
}

void fmtArr(std::string& o, const char* k, const float* v, int n) {
  char b[64];
  o += std::string(", \"") + k + "\": [";
  for (int i = 0; i < n; i++) {
    std::snprintf(b, sizeof b, "%s%.8g", i ? ", " : "", std::isfinite(v[i]) ? double(v[i]) : 0.0);
    o += b;
  }
  o += "]";
}
void fmtNum(std::string& o, const char* k, double v) {
  char b[96];
  std::snprintf(b, sizeof b, ", \"%s\": %.8g", k, std::isfinite(v) ? v : 0.0);
  o += b;
}

} // namespace

// ------------------------------------------------------------------------------------------- the pass's side ---

const char* portRoomLightTermWgsl() {
  return R"(
// (tests: the term dump, room_light_termdump.cpp) the taps' store and the dump's entry
var<private> tdump: array<vec4f, 16>;
fn td(i: i32, x: vec4f) {
  tdump[i] = x;
}
override TD_SEL: u32 = 0u;
struct TdOut {
  @location(0) a: vec4f,
  @location(1) b: vec4f,
};
@fragment
fn fs_term(in: VsOut) -> TdOut {
  for (var i = 0; i < 16; i++) {
    tdump[i] = vec4f(0.0);
  }
  let r = shade(in, true);
  tdump[15] = r;
  var o: TdOut;
  o.a = tdump[2u * TD_SEL];
  o.b = tdump[2u * TD_SEL + 1u];
  return o;
}
)";
}

void portRoomLightTermTap(const wgpu::Device& dev, const wgpu::CommandEncoder& cmd, const wgpu::BindGroup& group,
                          uint32_t width, uint32_t height) {
  if (dumpDir() == nullptr) {
    return;
  }
  mapPending();
  if (!sArmed.load() || width == 0 || height == 0) {
    return;
  }
  aurora::gfx::DrawContext c{};
  c.layout = termLayout();
  wgpu::RenderPipeline pl[kPairs];
  bool ready = true;
  for (int v = 0; v < kPairs; v++) {
    pl[v] = sCache.get(c, v);
    ready = ready && bool(pl[v]);
  }
  if (!ready) {
    return; // (built at the frame's end: the next frame's task reads back)
  }
  sArmed = false;
  auto p = std::make_shared<Pending>();
  {
    std::lock_guard lock{sMutex};
    p->tag = sTag;
  }
  p->w = width;
  p->h = height;
  p->pitch = (width * 16 + 255) & ~255u;
  p->wait = 3;
  for (int t = 0; t < 2; t++) {
    const wgpu::TextureDescriptor td{
        .label = "Room light term dump",
        .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::CopySrc,
        .size = {width, height, 1},
        .format = kFmt,
    };
    p->tex[t] = dev.CreateTexture(&td);
  }
  for (int s = 0; s < kSlots; s++) {
    const wgpu::BufferDescriptor bd{.label = "Room light term dump",
                                    .usage = wgpu::BufferUsage::MapRead | wgpu::BufferUsage::CopyDst,
                                    .size = uint64_t(p->pitch) * height};
    p->buf[s] = dev.CreateBuffer(&bd);
  }
  const wgpu::TextureView views[2] = {p->tex[0].CreateView(), p->tex[1].CreateView()};
  for (int v = 0; v < kPairs; v++) {
    wgpu::RenderPassColorAttachment att[2]{};
    for (int t = 0; t < 2; t++) {
      att[t].view = views[t];
      att[t].loadOp = wgpu::LoadOp::Clear;
      att[t].storeOp = wgpu::StoreOp::Store;
      att[t].clearValue = {0.0, 0.0, 0.0, 0.0};
    }
    const wgpu::RenderPassDescriptor rp{.label = "Room light term dump", .colorAttachmentCount = 2,
                                        .colorAttachments = att};
    const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
    pass.SetPipeline(pl[v]);
    pass.SetBindGroup(0, group, 0, nullptr);
    pass.Draw(3);
    pass.End();
    for (int t = 0; t < 2; t++) {
      const wgpu::TexelCopyTextureInfo src{.texture = p->tex[t]};
      const wgpu::TexelCopyBufferInfo dst{.layout = {.bytesPerRow = p->pitch, .rowsPerImage = height},
                                          .buffer = p->buf[2 * v + t]};
      const wgpu::Extent3D size{width, height, 1};
      cmd.CopyTextureToBuffer(&src, &dst, &size);
    }
  }
  sPending = p;
  SDL_Log("[termdump] %s: %d slots read back (%ux%u)", p->tag.c_str(), kSlots, width, height);
}

// -------------------------------------------------------------------------------------- the drawer's side ---

namespace rtd {

int iso() { return isoMode(); }

bool isoStages(bool lit, bool hasBake, bool giVtx) {
  const int m = isoMode();
  if (m == kFull || !lit) {
    return false;
  }
  auto one = [](GXTexCoordID tc, GXTexMapID map, GXChannelID ch) {
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, tc, map, ch);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  };
  const bool raw = m == kGiRaw || m == kIblRaw || m == kSunRaw;
  if (m == kAlbedo) {
    one(GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    return true;
  }
  if (m == kBake) {
    if (hasBake) {
      one(GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
      GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    } else {
      one(GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
      GXSetTevKColor(GX_KCOLOR3, GXColor{0xFF, 0xFF, 0x00, 0xFF});
      GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K3);
      GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_KONST);
    }
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    return true;
  }
  if (!giVtx) {
    // (no per-vertex light of its own: black, left out by the tool)
    one(GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    return true;
  }
  if (raw) {
    one(GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    return true;
  }
  return false;
}

void isoVertex(float probe[3], float sky[3], float add[3]) {
  const int m = isoMode();
  const bool keepProbe = m == kFull || m == kAlbedo || m == kBake || m == kGiRaw || m == kGi;
  const bool keepSky = m == kFull || m == kAlbedo || m == kBake || m == kIblRaw || m == kIbl;
  const bool keepAdd = m == kFull || m == kAlbedo || m == kBake;
  for (int k = 0; k < 3; k++) {
    probe[k] = keepProbe ? probe[k] : 0.0f;
    sky[k] = keepSky ? sky[k] : 0.0f;
    add[k] = keepAdd ? add[k] : 0.0f;
  }
}

GXColor isoAmbient(GXColor amb) {
  const int m = isoMode();
  return m == kSun || m == kSunRaw || m == kLamp ? GXColor{0, 0, 0, amb.a} : amb;
}

uint32_t isoLights(uint32_t mask) {
  switch (isoMode()) {
  case kGi:
  case kGiRaw:
  case kIbl:
  case kIblRaw:
    return 0;
  case kSun:
  case kSunRaw:
    return mask & GX_LIGHT0;
  case kLamp:
    return mask & ~uint32_t(GX_LIGHT0);
  default:
    return mask;
  }
}

float lutLevel(int i) {
  // 0, then 1/4096 .. 64 log-spaced
  return i == 0 ? 0.0f : std::exp2(-12.0f + 18.0f * float(i - 1) / float(kLutN - 2));
}

void frame(const PortRoomLight& in, const float view[12], const float* toRoom, const char* room, unsigned roomFrame,
           float headroom, float probeGain, const float* shownLut) {
  if (dumpDir() == nullptr) {
    return;
  }
  static std::string done;
  static const unsigned at = [] {
    const char* e = std::getenv("TTYD_REMAKE_TERMDUMP_AT");
    return e != nullptr && e[0] != '\0' ? unsigned(std::strtoul(e, nullptr, 10)) : 240u;
  }();
  if (room == nullptr || roomFrame < at || done == room) {
    return;
  }
  done = room;
  const std::string tag = std::string(room) + "." + kIsoNames[isoMode()];
  std::string o = "{\"room\": \"" + std::string(room) + "\", \"iso\": \"" + kIsoNames[isoMode()] + "\"";
  fmtNum(o, "room_frame", roomFrame);
  fmtArr(o, "view", view, 12);
  if (toRoom != nullptr) {
    fmtArr(o, "to_room", toRoom, 12);
  }
  fmtNum(o, "headroom", headroom);
  fmtNum(o, "probe_gain", probeGain);
  fmtNum(o, "exposure", in.exposure);
  fmtNum(o, "hdr", in.hdr);
  fmtNum(o, "gain", in.gain);
  fmtNum(o, "shadow", in.shadow);
  fmtNum(o, "darkness", in.darkness);
  fmtArr(o, "sun_view", in.sunView, 3);
  fmtArr(o, "up_view", in.upView, 3);
  fmtArr(o, "pass_amb", in.amb, 3);
  fmtArr(o, "pass_sun", in.sun, 3);
  fmtNum(o, "hemi", in.hemi);
  fmtNum(o, "sun_share", in.sunShare);
  fmtNum(o, "chain", in.chain);
  fmtArr(o, "sun_light", in.sunLight, 3);
  fmtArr(o, "amb_light", in.ambLight, 3);
  fmtNum(o, "ibl_share", in.iblShare);
  fmtNum(o, "ibl_shadow_k", in.iblShadowK);
  fmtNum(o, "ibl_shadow_pow", in.iblShadowPow);
  fmtNum(o, "to_occlusion", in.toOcclusion);
  fmtNum(o, "hl_boost", in.hlBoost);
  fmtNum(o, "hl_lift", in.hlLift);
  fmtNum(o, "hl_ibl_share", in.hlIblShare);
  fmtArr(o, "lamp_albedo", in.lampAlbedo, 3);
  fmtNum(o, "lamps", in.lamps);
  fmtArr(o, "tone", in.tone, 7);
  fmtNum(o, "bloom", in.bloom);
  fmtNum(o, "bloom_cut", in.bloomCut);
  fmtNum(o, "bloom_power", in.bloomPower);
  fmtNum(o, "bloom_blend", in.bloomBlend);
  fmtNum(o, "fog", in.fog);
  fmtNum(o, "ssr", in.ssr);
  fmtNum(o, "sharpen", in.sharpen);
  float lv[kLutN];
  for (int i = 0; i < kLutN; i++) {
    lv[i] = lutLevel(i);
  }
  fmtArr(o, "shown_levels", lv, kLutN);
  fmtArr(o, "shown_values", shownLut, kLutN);
  o += "}\n";
  writeFile(std::string(dumpDir()) + "/" + tag + ".json", o.data(), o.size());
  {
    std::lock_guard lock{sMutex};
    sTag = tag;
  }
  sArmed = true;
  SDL_Log("[termdump] %s: frame %u, constants written; the pass reads back next", tag.c_str(), roomFrame);
}

} // namespace rtd
