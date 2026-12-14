// The post chain's shader-equals-spec gate (room_post_check.h): a compute pass copies a block of texels around 16
// grid points out of each target the chain reads or writes; a few frames later the copy is read back and every pass
// recomputed on the CPU from its own copied inputs with port/include/port/remake_post_math.h. Each term's worst error
// is logged against a tolerance for the target's storage (float16 relative, 10-bit absolute). Off (and nothing
// allocated) without $TTYD_REMAKE_DEFERRED_CHECK.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "room_post_check.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <vector>

#include "port/remake_post_math.h"

#define PCLOG(...) (std::printf("[rmdeferred] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

namespace {

constexpr uint32_t kRad = 8;                // the block's reach around each point
constexpr uint32_t kSide = 2 * kRad + 1;    // 17 x 17 texels
constexpr uint32_t kPts = 16;               // the 4 x 4 grid
constexpr uint32_t kNum[4] = {9, 25, 41, 57}; // the grid's places, in 64ths of each target's size
constexpr uint32_t kSlotVec4s = 1 + kPts * kSide * kSide; // (a header: the size, valid; then the blocks)
constexpr uint64_t kBytes = uint64_t(kSlotVec4s) * 16u * kTapSlots;
constexpr uint64_t kParamStride = 256; // (a uniform offset's alignment)

// the copy: invocation (x, y, point) takes the texel at the point's centre + (x, y) - reach, clamped to the target,
// as the post chain's own loads clamp; point 0's first invocation writes the target's size
constexpr const char* kTapWgsl = R"(
@group(0) @binding(0) var<uniform> prm: vec4u; // x: the slot's first vec4, y: the reach
@group(0) @binding(1) var src: texture_2d<f32>;
@group(0) @binding(2) var<storage, read_write> outb: array<vec4f>;

const NUM = array<u32, 4>(9u, 25u, 41u, 57u);

@compute @workgroup_size(8, 8, 1)
fn cs_tap(@builtin(global_invocation_id) g: vec3u) {
  let rad = prm.y;
  let side = 2u * rad + 1u;
  let dims = textureDimensions(src);
  if (g.x == 0u && g.y == 0u && g.z == 0u) {
    outb[prm.x] = vec4f(f32(dims.x), f32(dims.y), 1.0, 0.0);
  }
  if (g.x >= side || g.y >= side || g.z >= 16u) {
    return;
  }
  let c = vec2i(i32(dims.x * NUM[g.z % 4u] / 64u), i32(dims.y * NUM[g.z / 4u] / 64u));
  let q = clamp(c + vec2i(g.xy) - vec2i(i32(rad)), vec2i(0), vec2i(dims) - vec2i(1));
  outb[prm.x + 1u + (g.z * side + g.y) * side + g.x] = textureLoad(src, q, 0);
}
)";

struct Meta {
  uint32_t slots = 0;
  bool fog = false, fogLaid = false, dof = false, fxaa = false;
  int first = -1, levels = 0;
};

struct State {
  wgpu::Buffer buf, read, params;
  wgpu::BindGroupLayout layout;
  wgpu::ComputePipeline pipe;
  bool failed = false;
  int stage = 0; // 0 idle, 1 copied (map at the next task), 3 mapping
  int done = 0;
  unsigned tasks = 0;
  std::atomic<int> mapped{0};
  bool tapping = false;
  Meta meta;
  RoomPostCheckU u{};
  Meta pendMeta;
  RoomPostCheckU pendU{};
};
State S;

std::mutex sRingMutex;
RoomPostCheckU sRing[4];
uint8_t sRingNote[4] = {0, 0, 0, 0};
uint8_t sNext = 0;

bool ensure(const wgpu::Device& dev) {
  if (S.pipe) {
    return true;
  }
  if (S.failed) {
    return false;
  }
  S.failed = true;
  const wgpu::BufferDescriptor bd{.label = "Remake post check tap",
                                  .usage = wgpu::BufferUsage::Storage | wgpu::BufferUsage::CopySrc |
                                           wgpu::BufferUsage::CopyDst,
                                  .size = kBytes};
  S.buf = dev.CreateBuffer(&bd);
  const wgpu::BufferDescriptor rd{.label = "Remake post check read",
                                  .usage = wgpu::BufferUsage::MapRead | wgpu::BufferUsage::CopyDst,
                                  .size = kBytes};
  S.read = dev.CreateBuffer(&rd);
  const wgpu::BufferDescriptor pd{.label = "Remake post check params",
                                  .usage = wgpu::BufferUsage::Uniform | wgpu::BufferUsage::CopyDst,
                                  .size = kParamStride * kTapSlots};
  S.params = dev.CreateBuffer(&pd);
  if (!S.buf || !S.read || !S.params) {
    PCLOG("check: post chain: no buffers, the post terms are not checked");
    return false;
  }
  std::vector<uint32_t> p(size_t(kParamStride / 4) * kTapSlots, 0u);
  for (uint32_t s = 0; s < uint32_t(kTapSlots); s++) {
    p[s * (kParamStride / 4) + 0] = s * kSlotVec4s;
    p[s * (kParamStride / 4) + 1] = kRad;
  }
  dev.GetQueue().WriteBuffer(S.params, 0, p.data(), p.size() * sizeof(uint32_t));
  wgpu::BindGroupLayoutEntry e[3] = {};
  e[0] = {.binding = 0,
          .visibility = wgpu::ShaderStage::Compute,
          .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = 16}};
  e[1] = {.binding = 1,
          .visibility = wgpu::ShaderStage::Compute,
          .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                      .viewDimension = wgpu::TextureViewDimension::e2D}};
  e[2] = {.binding = 2,
          .visibility = wgpu::ShaderStage::Compute,
          .buffer = {.type = wgpu::BufferBindingType::Storage, .minBindingSize = kBytes}};
  const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake post check layout", .entryCount = 3, .entries = e};
  S.layout = dev.CreateBindGroupLayout(&ld);
  wgpu::ShaderSourceWGSL source{};
  source.code = kTapWgsl;
  const wgpu::ShaderModuleDescriptor md{.nextInChain = &source, .label = "Remake post check tap"};
  const wgpu::ShaderModule module = dev.CreateShaderModule(&md);
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &S.layout};
  const wgpu::ComputePipelineDescriptor cd{.label = "Remake post check tap",
                                           .layout = dev.CreatePipelineLayout(&pld),
                                           .compute = {.module = module, .entryPoint = "cs_tap"}};
  S.pipe = dev.CreateComputePipeline(&cd);
  if (!S.pipe) {
    PCLOG("check: post chain: no tap pipeline, the post terms are not checked");
    return false;
  }
  S.failed = false;
  return true;
}

// ---------------------------------------------------------------------------------- the CPU side ---

using V4 = std::array<float, 4>;

// one slot's copied blocks
struct Blk {
  const float* base = nullptr;
  int w = 0, h = 0;
  bool ok = false;
};
Blk blk(const float* rec, const Meta& m, int slot) {
  Blk k;
  if ((m.slots & (1u << slot)) == 0) {
    return k;
  }
  k.base = rec + size_t(slot) * kSlotVec4s * 4;
  k.w = int(k.base[0]);
  k.h = int(k.base[1]);
  k.ok = k.base[2] == 1.0f && k.w > 0 && k.h > 0;
  return k;
}
// the point's centre in this target (the shader's integer arithmetic)
int cx(const Blk& k, int pt) { return int(uint32_t(k.w) * kNum[pt % 4] / 64u); }
int cy(const Blk& k, int pt) { return int(uint32_t(k.h) * kNum[pt / 4] / 64u); }

// the texel at (x, y), clamped to the target as the shaders' loads are; miss set when it lies outside the copy
V4 tx(const Blk& k, int pt, int x, int y, bool& miss) {
  V4 v{0, 0, 0, 0};
  if (!k.ok) {
    miss = true;
    return v;
  }
  x = std::clamp(x, 0, k.w - 1);
  y = std::clamp(y, 0, k.h - 1);
  const int dx = x - cx(k, pt) + int(kRad), dy = y - cy(k, pt) + int(kRad);
  if (dx < 0 || dy < 0 || dx >= int(kSide) || dy >= int(kSide)) {
    miss = true;
    return v;
  }
  const float* t = k.base + 4 * (1 + (size_t(pt) * kSide + size_t(dy)) * kSide + size_t(dx));
  std::copy(t, t + 4, v.begin());
  return v;
}

V4 mix4(const V4& a, const V4& b, float t) {
  V4 r;
  for (int c = 0; c < 4; c++) {
    r[c] = a[c] * (1.0f - t) + b[c] * t;
  }
  return r;
}
// the shaders' bilinear, edge-clamped fetch at f (texel indices: centres on integers)
V4 bil(const Blk& k, int pt, float fx, float fy, bool& miss) {
  const float bx = std::floor(fx), by = std::floor(fy);
  const float wx = fx - bx, wy = fy - by;
  const int ix = int(bx), iy = int(by);
  const V4 c00 = tx(k, pt, ix, iy, miss), c10 = tx(k, pt, ix + 1, iy, miss);
  const V4 c01 = tx(k, pt, ix, iy + 1, miss), c11 = tx(k, pt, ix + 1, iy + 1, miss);
  return mix4(mix4(c00, c10, wx), mix4(c01, c11, wx), wy);
}

struct Term {
  const char* name;
  double tol;
  double floor; // relative errors: |gpu - cpu| / max(|cpu|, floor); 0: absolute
  double worst = 0;
  int n = 0, bad = 0, miss = 0;
  void add(float gpu, float cpu) {
    const double d = std::fabs(double(gpu) - double(cpu));
    const double err = floor > 0 ? d / std::max(std::fabs(double(cpu)), floor) : d;
    n++;
    worst = std::max(worst, std::isfinite(err) ? err : 1e30);
    if (!(err <= tol)) {
      bad++;
    }
  }
  void addRgb(const V4& gpu, const V4& cpu) {
    for (int c = 0; c < 3; c++) {
      add(gpu[c], cpu[c]);
    }
  }
};

// the frame's view point at pixel centre (px, py) of depth d (room_post.cpp view_at), and into the remake room
std::array<float, 3> viewAt(const RoomPostCheckU& u, float px, float py, float d) {
  const float v[4] = {(px - u.viewport[0]) / u.viewport[2] * 2.0f - 1.0f,
                      1.0f - (py - u.viewport[1]) / u.viewport[3] * 2.0f,
                      (d - u.target[2]) / std::max(u.target[3] - u.target[2], 1e-6f), 1.0f};
  float h[4];
  for (int i = 0; i < 4; i++) {
    h[i] = u.invProj[i * 4 + 0] * v[0] + u.invProj[i * 4 + 1] * v[1] + u.invProj[i * 4 + 2] * v[2] +
           u.invProj[i * 4 + 3] * v[3];
  }
  return {h[0] / h[3], h[1] / h[3], h[2] / h[3]};
}
std::array<float, 3> toRoom(const RoomPostCheckU& u, const std::array<float, 3>& v) {
  std::array<float, 3> r{};
  for (int i = 0; i < 3; i++) {
    r[i] = u.post[i][0] * v[0] + u.post[i][1] * v[1] + u.post[i][2] * v[2] + u.post[i][3];
  }
  return r;
}
bool farDepth(const RoomPostCheckU& u, float d) { return u.misc[0] > 0.5f ? d <= 0.00001f : d >= 0.99999f; }

// ----- the screen fog
void checkFog(const float* rec, const RoomPostCheckU& u, const Meta& m, Term& t) {
  if (!m.fog) {
    return;
  }
  const Blk in = blk(rec, m, kTapFogIn), dep = blk(rec, m, kTapFogDepth), out = blk(rec, m, kTapFogOut);
  rpost::FogRows f{};
  for (int r = 0; r < 7; r++) {
    std::copy(u.post[4 + r], u.post[4 + r] + 4, f.r[r]);
  }
  const int bits = int(u.post[11][0] + 0.5f);
  for (int pt = 0; pt < int(kPts); pt++) {
    bool miss = false;
    const int x = cx(out, pt), y = cy(out, pt);
    const float d = tx(dep, pt, x, y, miss)[0];
    const V4 a = tx(in, pt, x, y, miss), g = tx(out, pt, x, y, miss);
    if (miss) {
      t.miss++;
      continue;
    }
    V4 e = a;
    if (!farDepth(u, d)) {
      const auto P = toRoom(u, viewAt(u, float(x) + 0.5f, float(y) + 0.5f, d));
      const float Pp[3] = {P[0], P[1], P[2]};
      const float A = rpost::fogAmount(f, bits, Pp, u.post[3]);
      for (int c = 0; c < 3; c++) {
        e[c] = rpost::fogApply(a[c], u.post[12][c], A, m.fogLaid);
      }
    }
    t.addRgb(g, e);
  }
}

// ----- the depth of field
bool dofMarked(const RoomPostCheckU& u, const Blk& dep, int pt, int x, int y, bool& miss) {
  if (u.post[15][1] < 0.5f) {
    return true;
  }
  const float d = tx(dep, pt, x, y, miss)[0];
  if (farDepth(u, d)) {
    return true;
  }
  const auto P = toRoom(u, viewAt(u, float(x) + 0.5f, float(y) + 0.5f, d));
  const float Pp[3] = {P[0], P[1], P[2]};
  return rpost::dofBoxMarked(Pp, u.post[3], u.post[13][2]);
}
// one of the two 4-tap gathers at (x, y) over src with the coc pass's (key, coc)
V4 dofBlur(const RoomPostCheckU& u, const Blk& src, const Blk& coc, int pt, int x, int y, int which, bool& miss) {
  const V4 c0 = tx(src, pt, x, y, miss);
  const V4 kc0 = tx(coc, pt, x, y, miss);
  if (kc0[1] == 0.0f) {
    return c0;
  }
  const float s = rpost::dofReach(kc0[1], u.post[14][2]);
  const float (*taps)[2] = rpost::dofTaps(which);
  V4 acc = c0;
  float ws = 1.0f;
  for (int i = 0; i < 4; i++) {
    const float fx = float(x) + 0.5f + taps[i][0] * s * u.post[15][2] - 0.5f;
    const float fy = float(y) + 0.5f - taps[i][1] * s * u.post[15][3] - 0.5f;
    const V4 kc = bil(coc, pt, fx, fy, miss);
    const float w = rpost::dofWeight(kc[0], kc[1], kc0[0]);
    const V4 c = bil(src, pt, fx, fy, miss);
    for (int ch = 0; ch < 3; ch++) {
      acc[ch] += w * c[ch];
    }
    ws += w;
  }
  for (int ch = 0; ch < 3; ch++) {
    acc[ch] /= ws;
  }
  return acc;
}
void checkDof(const float* rec, const RoomPostCheckU& u, const Meta& m, Term& tc, Term& t1, Term& t2) {
  if (!m.dof) {
    return;
  }
  const Blk in = blk(rec, m, kTapDofIn), dep = blk(rec, m, kTapDofDepth), coc = blk(rec, m, kTapCoc);
  const Blk work = blk(rec, m, kTapDofWork), out = blk(rec, m, kTapHdr);
  const float* r0 = u.post[13];
  for (int pt = 0; pt < int(kPts); pt++) {
    const int x = cx(coc, pt), y = cy(coc, pt);
    // the coc pass
    {
      bool miss = false;
      const bool marked = dofMarked(u, dep, pt, x, y, miss);
      const float d = tx(dep, pt, x, y, miss)[0];
      const V4 g = tx(coc, pt, x, y, miss);
      if (miss) {
        tc.miss++;
      } else {
        float key = 0.0f, c = 0.0f;
        if (marked) {
          float dist = u.post[14][1];
          key = 1.0f;
          if (!farDepth(u, d)) {
            const auto v = viewAt(u, float(x) + 0.5f, float(y) + 0.5f, d);
            const auto P = toRoom(u, v);
            const float dx = P[0] - u.post[3][0], dy = P[1] - u.post[3][1], dz = P[2] - u.post[3][2];
            dist = std::sqrt(dx * dx + dy * dy + dz * dz);
            key = rpost::sat(-v[2] * u.post[16][0]);
          }
          c = rpost::dofCoc(dist, r0);
        }
        tc.add(g[0], key);
        tc.add(g[1], c);
      }
    }
    // the first gather into the work copy (cleared 0 where unmarked), the second back into the frame
    {
      bool miss = false;
      const bool marked = dofMarked(u, dep, pt, x, y, miss);
      const V4 e = marked ? dofBlur(u, in, coc, pt, x, y, 0, miss) : V4{0, 0, 0, 0};
      const V4 g = tx(work, pt, x, y, miss);
      if (miss) {
        t1.miss++;
      } else {
        t1.addRgb(g, e);
      }
    }
    {
      bool miss = false;
      const bool marked = dofMarked(u, dep, pt, x, y, miss);
      const V4 e = marked ? dofBlur(u, work, coc, pt, x, y, 1, miss) : tx(in, pt, x, y, miss);
      const V4 g = tx(out, pt, x, y, miss);
      if (miss) {
        t2.miss++;
      } else {
        t2.addRgb(g, e);
      }
    }
  }
}

// ----- the bloom
struct BloomK {
  rpost::Bright b;
  bool mask = false, smooth = false, fast = false;
  float cut(float m) const { return b.T + m * (b.Tc - b.T); }
  float power(float m) const { return b.P + m * (b.P * b.Pc - b.P); }
  bool runs(float m) const { return b.enable || m >= 1.0f; }
  float maskN(float n) const { return b.binarize ? (n >= 0.0001f ? 1.0f : 0.0f) : rpost::sat(n); }
};
BloomK bloomK(const RoomPostCheckU& u) {
  BloomK k;
  k.b.T = u.hdrP[2];
  k.b.P = u.hdrP[3];
  k.b.Tc = u.bloomC[1];
  k.b.Pc = u.bloomC[2];
  k.b.enable = u.post[17][0] > 0.5f;
  k.b.binarize = u.post[17][1] > 0.5f;
  k.mask = u.bloomC[0] > 0.5f;
  k.smooth = u.bloomQ[1] > 0.5f;
  k.fast = u.bloomQ[2] > 0.5f;
  return k;
}
// the bright pass at one full-size texel
V4 brightAt(const BloomK& k, const Blk& hdr, const Blk& mask, int pt, int x, int y, bool& miss) {
  const V4 h = tx(hdr, pt, x, y, miss);
  const float m = k.mask && h[3] > 2.5f && h[3] < 3.5f ? 1.0f : 0.0f;
  const bool alphaOk = h[3] < 1.5f || h[3] > 2.5f;
  float n = 0.0f;
  if (h[3] < 1.5f || h[3] > 3.5f) {
    n = rpost::sat(tx(mask, pt, x, y, miss)[2]);
  }
  const float s = alphaOk ? rpost::lumScale(k.b, rpost::lum(h[0], h[1], h[2]), n, m) : 0.0f;
  return {h[0] * s, h[1] * s, h[2] * s, 0.0f};
}
// a bilinear fetch of the bright pass (or of src as it is) at f
V4 fetch(const BloomK& k, const Blk& src, const Blk& mask, bool bright, int pt, float fx, float fy, bool& miss) {
  const float bx = std::floor(fx), by = std::floor(fy);
  const float wx = fx - bx, wy = fy - by;
  const int ix = int(bx), iy = int(by);
  V4 c[4];
  for (int q = 0; q < 4; q++) {
    const int x = ix + (q & 1), y = iy + (q >> 1);
    c[q] = bright ? brightAt(k, src, mask, pt, x, y, miss) : tx(src, pt, x, y, miss);
  }
  return mix4(mix4(c[0], c[1], wx), mix4(c[2], c[3], wx), wy);
}
V4 down(const BloomK& k, const Blk& src, const Blk& mask, bool bright, int pt, int px, int py, int dw, int dh,
        bool& miss) {
  const float fx = (float(px) + 0.5f) / float(dw) * float(src.w) - 0.5f;
  const float fy = (float(py) + 0.5f) / float(dh) * float(src.h) - 0.5f;
  if (!k.smooth) {
    return fetch(k, src, mask, bright, pt, fx, fy, miss);
  }
  V4 s{0, 0, 0, 0};
  for (int q = 0; q < 9; q++) {
    const V4 c = fetch(k, src, mask, bright, pt, fx + float(q % 3 - 1), fy + float(q / 3 - 1), miss);
    for (int ch = 0; ch < 3; ch++) {
      s[ch] += c[ch];
    }
  }
  for (int ch = 0; ch < 3; ch++) {
    s[ch] /= 9.0f;
  }
  return s;
}
// the fast bright pass: the bilinear mean of the 2x2 under f, cut and powered as one pixel
V4 brightMean(const BloomK& k, const Blk& hdr, const Blk& mask, int pt, float fx, float fy, bool& miss) {
  const float bx = std::floor(fx), by = std::floor(fy);
  const float tx_ = fx - bx, ty = fy - by;
  const int ix = int(bx), iy = int(by);
  float c[3] = {0, 0, 0}, paper = 0.0f, custom = 0.0f;
  for (int q = 0; q < 4; q++) {
    const int x = ix + (q & 1), y = iy + (q >> 1);
    const V4 h = tx(hdr, pt, x, y, miss);
    const float w = ((q & 1) ? tx_ : 1.0f - tx_) * ((q >> 1) ? ty : 1.0f - ty);
    for (int ch = 0; ch < 3; ch++) {
      c[ch] += h[ch] * w;
    }
    const float mk = tx(mask, pt, x, y, miss)[2];
    if (h[3] > 1.5f && h[3] < 2.5f) {
      paper += w;
    } else if (h[3] < 1.5f || h[3] > 3.5f) {
      paper += w * k.maskN(mk);
    }
    if (h[3] > 2.5f && h[3] < 3.5f) {
      custom += w;
    }
  }
  const float m = k.mask && custom > 0.5f ? 1.0f : 0.0f;
  if (!k.runs(m) || !(rpost::lum(c[0], c[1], c[2]) > k.cut(m))) {
    return {0, 0, 0, 0};
  }
  const float s = k.power(m) * (1.0f - rpost::sat(paper));
  return {c[0] * s, c[1] * s, c[2] * s, 0.0f};
}
int halfOf(int d) { return (d / 2) & ~1; }

void checkBloom(const float* rec, const RoomPostCheckU& u, const Meta& m, Term& tb, Term& td, Term& tg) {
  if (m.first < 0 || m.levels <= m.first) {
    return;
  }
  const BloomK k = bloomK(u);
  const Blk hdr = blk(rec, m, kTapHdr), mask = blk(rec, m, kTapMask);
  // the bright pass, fetched (or, fast, drawn) into the first size
  {
    const Blk dst = blk(rec, m, kTapDown0 + m.first);
    int dw = halfOf(hdr.w), dh = halfOf(hdr.h);
    for (int i = 0; i < int(u.bloomQ[0] + 0.5f); i++) {
      dw = halfOf(dw);
      dh = halfOf(dh);
    }
    for (int pt = 0; pt < int(kPts); pt++) {
      bool miss = false;
      const int x = cx(dst, pt), y = cy(dst, pt);
      V4 e;
      if (k.fast) {
        const float fx = (float(x) + 0.5f) / float(dw) * float(hdr.w) - 0.5f;
        const float fy = (float(y) + 0.5f) / float(dh) * float(hdr.h) - 0.5f;
        e = brightMean(k, hdr, mask, pt, fx, fy, miss);
      } else {
        e = down(k, hdr, mask, true, pt, x, y, dw, dh, miss);
      }
      const V4 g = tx(dst, pt, x, y, miss);
      if (miss || !dst.ok) {
        tb.miss++;
      } else {
        tb.addRgb(g, e);
      }
    }
  }
  // each smaller size from the one above it (unblurred)
  for (int lv = m.first + 1; lv < m.levels; lv++) {
    const Blk src = blk(rec, m, kTapDown0 + lv - 1), dst = blk(rec, m, kTapDown0 + lv);
    for (int pt = 0; pt < int(kPts); pt++) {
      bool miss = false;
      const int x = cx(dst, pt), y = cy(dst, pt);
      const V4 e = down(k, src, mask, false, pt, x, y, halfOf(src.w), halfOf(src.h), miss);
      const V4 g = tx(dst, pt, x, y, miss);
      if (miss || !dst.ok) {
        td.miss++;
      } else {
        td.addRgb(g, e);
      }
    }
  }
  // each size's blur, the smaller (blurred) size combined into it by MAX x the power
  static const float r12[9] = {66, 220, 495, 792, 924, 792, 495, 220, 66};
  static const float r16[13] = {120, 560, 1820, 4368, 8008, 11440, 12870, 11440, 8008, 4368, 1820, 560, 120};
  for (int lv = m.first; lv < m.levels; lv++) {
    const Blk D = blk(rec, m, kTapDown0 + lv), G = blk(rec, m, kTapBlur0 + lv);
    const bool hasSmall = lv + 1 < m.levels;
    const Blk Sm = hasSmall ? blk(rec, m, kTapBlur0 + lv + 1) : Blk{};
    const bool wide = u.target[0] >= 6.0f * float(D.w);
    const float* w = wide ? r16 : r12;
    const int n = wide ? 13 : 9, half = n / 2;
    const float sum = wide ? 65502.0f : 4070.0f;
    for (int pt = 0; pt < int(kPts); pt++) {
      bool miss = false;
      const int x = cx(G, pt), y = cy(G, pt);
      V4 e{0, 0, 0, 0};
      for (int j = 0; j < n; j++) {
        const int yy = std::clamp(y + j - half, 0, std::max(D.h - 1, 0));
        V4 row{0, 0, 0, 0};
        for (int i = 0; i < n; i++) {
          const int xx = std::clamp(x + i - half, 0, std::max(D.w - 1, 0));
          V4 c = tx(D, pt, xx, yy, miss);
          if (hasSmall) {
            const float fx = (float(xx) + 0.5f) / float(D.w) * float(Sm.w) - 0.5f;
            const float fy = (float(yy) + 0.5f) / float(D.h) * float(Sm.h) - 0.5f;
            const V4 s = bil(Sm, pt, fx, fy, miss);
            for (int ch = 0; ch < 3; ch++) {
              c[ch] = std::max(c[ch], s[ch] * u.hdrP[3]);
            }
          } else {
            for (int ch = 0; ch < 3; ch++) {
              c[ch] = std::max(c[ch], 0.0f);
            }
          }
          for (int ch = 0; ch < 3; ch++) {
            row[ch] += c[ch] * w[i];
          }
        }
        for (int ch = 0; ch < 3; ch++) {
          e[ch] += row[ch] / sum * w[j];
        }
      }
      for (int ch = 0; ch < 3; ch++) {
        e[ch] /= sum;
      }
      const V4 g = tx(G, pt, x, y, miss);
      if (miss || !G.ok) {
        tg.miss++;
      } else {
        tg.addRgb(g, e);
      }
    }
  }
}

// ----- the tone map with the bloom added and the vignette, then the silhouette fill
void checkTone(const float* rec, const RoomPostCheckU& u, const Meta& m, Term& t) {
  const Blk hdr = blk(rec, m, kTapHdr), lin = blk(rec, m, kTapLin), sil = blk(rec, m, kTapSil);
  if (!lin.ok) {
    return;
  }
  const bool bloomOn = u.toneB[3] > 0.5f;
  const Blk bl = bloomOn && m.first >= 0 ? blk(rec, m, kTapBlur0 + m.first) : Blk{};
  rpost::Gt g;
  g.P = u.toneA[0];
  g.a = u.toneA[1];
  g.m = std::max(u.toneA[2], 1e-4f);
  g.l = u.toneA[3];
  g.c = u.toneB[0];
  g.b = u.toneB[1];
  g.exponent = u.toneB[2];
  static const float kSil[3] = {0.0262412f, 0.0129830f, 0.0069954f};
  for (int pt = 0; pt < int(kPts); pt++) {
    bool miss = false;
    const int x = cx(lin, pt), y = cy(lin, pt);
    const V4 h = tx(hdr, pt, x, y, miss);
    float c[3] = {h[0], h[1], h[2]};
    if (bloomOn) {
      const float fx = (float(x) + 0.5f) / float(hdr.w) * float(bl.w) - 0.5f;
      const float fy = (float(y) + 0.5f) / float(hdr.h) * float(bl.h) - 0.5f;
      const V4 b = bil(bl, pt, fx, fy, miss);
      for (int ch = 0; ch < 3; ch++) {
        c[ch] += b[ch] * u.hdrP[1] * u.hdrP[0];
      }
    }
    const bool toned = (h[3] > 0.5f && h[3] < 1.5f) || h[3] > 2.5f;
    // the vignette: exact, or (with the per-pixel dither) the range its dither spans
    float vLo = 1.0f, vHi = 1.0f;
    if (u.vig[3] >= 0.0f) {
      const float uu = (float(x) + 0.5f - u.viewport[0]) / std::max(u.viewport[2], 1.0f);
      const float vv = (float(y) + 0.5f - u.viewport[1]) / std::max(u.viewport[3], 1.0f);
      if (u.vig[3] == 0.0f) {
        if (u.vigD[0] == 0.0f) {
          vLo = vHi = rpost::vignette0(uu, vv, u.vig[2], u.vig[0], u.vig[1], 0.0f);
        } else {
          const float du = uu - 0.5f, dv = (vv - 0.5f) * u.vig[2];
          const float d0 = 1.414f * std::sqrt(du * du + dv * dv);
          auto f = [&](float hh) {
            const float tt = rpost::sat((u.vig[0] - (d0 + (hh - 0.5f) * u.vigD[0])) / u.vig[1]);
            return tt * tt * (3.0f - 2.0f * tt);
          };
          vLo = std::min(f(0.0f), f(1.0f));
          vHi = std::max(f(0.0f), f(1.0f));
        }
      } else {
        vLo = vHi = rpost::vignetteNatural(uu, vv, u.vig[3]);
      }
    }
    const float sa = tx(sil, pt, x, y, miss)[0];
    const V4 gpu = tx(lin, pt, x, y, miss);
    if (miss) {
      t.miss++;
      continue;
    }
    for (int ch = 0; ch < 3; ch++) {
      const float yv = toned ? rpost::gt(c[ch], g) : c[ch];
      const float a = rpost::sat(yv * vLo * (1.0f - sa) + kSil[ch] * sa);
      const float b = rpost::sat(yv * vHi * (1.0f - sa) + kSil[ch] * sa);
      const float lo = std::min(a, b), hi = std::max(a, b);
      // (inside the dither's range: no error; else the distance to it)
      t.add(gpu[ch], std::clamp(gpu[ch], lo, hi));
    }
  }
}

// ----- the pre-HUD filter: the brightness curve, the sharpen, the sRGB encode
void checkPreHud(const float* rec, const RoomPostCheckU& u, const Meta& m, Term& t) {
  const Blk lin = blk(rec, m, kTapLin), enc = blk(rec, m, kTapEnc);
  if (!enc.ok) {
    return;
  }
  const float s = u.post[18][0];
  const int prog = int(u.post[18][1] + 0.5f);
  const float lim = u.post[18][2];
  static const int kOff[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
  for (int pt = 0; pt < int(kPts); pt++) {
    bool miss = false;
    const int x = cx(enc, pt), y = cy(enc, pt);
    const V4 c0 = tx(lin, pt, x, y, miss);
    V4 nb[4];
    for (int i = 0; i < 4; i++) {
      nb[i] = tx(lin, pt, x + kOff[i][0], y + kOff[i][1], miss);
    }
    const V4 g = tx(enc, pt, x, y, miss);
    if (miss) {
      t.miss++;
      continue;
    }
    for (int ch = 0; ch < 3; ch++) {
      const float c = rpost::brightness(c0[ch], s);
      float o = c;
      if (prog != 0) {
        float n[4];
        for (int i = 0; i < 4; i++) {
          n[i] = rpost::brightness(nb[i][ch], s);
          if (prog == 3) {
            n[i] = std::clamp(n[i], c - lim, c + lim);
          }
        }
        o = rpost::sharpen(c, n[0], n[1], n[2], n[3]);
      }
      t.add(g[ch], rpost::srgbEncode(o));
    }
  }
}

// ----- FXAA (its check pass: the same function, into a float target)
void checkFxaa(const float* rec, const Meta& m, Term& t) {
  const Blk enc = blk(rec, m, kTapEnc), out = blk(rec, m, kTapFxaa);
  if (!m.fxaa || !out.ok) {
    return;
  }
  for (int pt = 0; pt < int(kPts); pt++) {
    bool miss = false;
    const int x = cx(out, pt), y = cy(out, pt);
    auto fetch = [&](float fx, float fy, float o[3]) {
      const V4 c = bil(enc, pt, fx - 0.5f, fy - 0.5f, miss);
      std::copy(c.begin(), c.begin() + 3, o);
    };
    float e[3];
    rpost::fxaa(fetch, float(x) + 0.5f, float(y) + 0.5f, e);
    const V4 g = tx(out, pt, x, y, miss);
    if (miss) {
      t.miss++;
      continue;
    }
    // (a luma right at one of the pass's two thresholds may take the other branch on the GPU: then its result, the
    // middle texel, either blur, is accepted)
    float worst = 0.0f;
    for (int ch = 0; ch < 3; ch++) {
      worst = std::max(worst, std::fabs(g[ch] - e[ch]));
    }
    if (worst > float(t.tol)) {
      float M[3];
      fetch(float(x) + 0.5f, float(y) + 0.5f, M);
      bool alt = true;
      for (int ch = 0; ch < 3; ch++) {
        alt = alt && std::fabs(g[ch] - M[ch]) <= float(t.tol);
      }
      if (alt) {
        std::copy(M, M + 3, e);
      }
    }
    t.addRgb(g, V4{e[0], e[1], e[2], 0.0f});
  }
}

void runCheck(const float* rec, const RoomPostCheckU& u, const Meta& m) {
  // (float16 targets: relative to the value, under 0.05 absolute; 10-bit targets absolute)
  Term terms[] = {
      {"post fog", 4e-3, 0.05},         {"post dof coc", 4e-3, 0.05},      {"post dof blur 1", 4e-3, 0.05},
      {"post dof blur 2", 4e-3, 0.05},  {"post bloom bright", 4e-3, 0.05}, {"post bloom down", 4e-3, 0.05},
      {"post bloom blur", 4e-3, 0.05},  {"post tone", 2.5e-3, 0.0},       {"post prehud", 2.5e-3, 0.0},
      {"post fxaa", 2e-3, 0.0},
  };
  checkFog(rec, u, m, terms[0]);
  checkDof(rec, u, m, terms[1], terms[2], terms[3]);
  checkBloom(rec, u, m, terms[4], terms[5], terms[6]);
  checkTone(rec, u, m, terms[7]);
  checkPreHud(rec, u, m, terms[8]);
  checkFxaa(rec, m, terms[9]);
  int bad = 0, values = 0;
  for (const Term& t : terms) {
    if (t.n == 0) {
      PCLOG("check: %-20s   0 values (not drawn this frame%s)", t.name, t.miss > 0 ? ", or out of the copy" : "");
      continue;
    }
    PCLOG("check: %-20s %3d values, worst %.3g, %s%s", t.name, t.n, t.worst, t.bad == 0 ? "PASS" : "FAIL",
          t.miss > 0 ? " (some points out of the copy)" : "");
    bad += t.bad;
    values += t.n;
  }
  PCLOG("check: post chain %d values, %s", values,
        bad == 0 && values > 0 ? "PASS (the post shaders are the spec's math)" : "FAIL");
}

} // namespace

bool roomPostCheckOn() {
  static const bool v = [] {
    const char* e = std::getenv("TTYD_REMAKE_DEFERRED_CHECK");
    return e != nullptr && e[0] != '\0' && e[0] != '0';
  }();
  return v;
}

uint8_t roomPostCheckNote(const RoomPostCheckU& u) {
  if (!roomPostCheckOn()) {
    return 0;
  }
  std::lock_guard lock{sRingMutex};
  sNext = uint8_t(sNext % 31 + 1); // (5 bits above the payload's flags)
  sRing[sNext & 3] = u;
  sRingNote[sNext & 3] = sNext;
  return sNext;
}

void roomPostCheckBegin(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, uint8_t note) {
  S.tapping = false;
  if (!roomPostCheckOn()) {
    return;
  }
  S.tasks++;
  if (S.stage == 1) {
    // (the copy's command buffer went in with the last frame: read it back)
    S.stage = 3;
    S.mapped = 0;
    S.read.MapAsync(wgpu::MapMode::Read, 0, kBytes, wgpu::CallbackMode::AllowSpontaneous,
                    [](wgpu::MapAsyncStatus status, wgpu::StringView) {
                      S.mapped = status == wgpu::MapAsyncStatus::Success ? 1 : 2;
                    });
    return;
  }
  if (S.stage == 3) {
    const int mp = S.mapped.load();
    if (mp == 1) {
      const float* rec = static_cast<const float*>(S.read.GetConstMappedRange(0, kBytes));
      if (rec != nullptr) {
        runCheck(rec, S.pendU, S.pendMeta);
      }
      S.read.Unmap();
      S.stage = 0;
      S.done++;
    } else if (mp == 2) {
      S.stage = 0;
    }
    return;
  }
  // (a few seconds in, then every two seconds: three checks, as the light's)
  if (S.stage != 0 || S.done >= 3 || note == 0 || S.tasks < 120u + 120u * unsigned(S.done)) {
    return;
  }
  {
    std::lock_guard lock{sRingMutex};
    if (sRingNote[note & 3] != note) {
      return;
    }
    S.u = sRing[note & 3];
  }
  if (!ensure(ctx.device)) {
    return;
  }
  cmd.ClearBuffer(S.buf, 0, kBytes);
  S.meta = Meta{};
  S.tapping = true;
}

bool roomPostCheckTapping() { return S.tapping; }

void roomPostCheckTap(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, int slot,
                      const wgpu::TextureView& src) {
  if (!S.tapping || !src || slot < 0 || slot >= int(kTapSlots)) {
    return;
  }
  const wgpu::BindGroupEntry e[3] = {
      {.binding = 0, .buffer = S.params, .offset = uint64_t(slot) * kParamStride, .size = 16},
      {.binding = 1, .textureView = src},
      {.binding = 2, .buffer = S.buf, .offset = 0, .size = kBytes},
  };
  const wgpu::BindGroupDescriptor gd{.layout = S.layout, .entryCount = 3, .entries = e};
  const wgpu::BindGroup group = ctx.device.CreateBindGroup(&gd);
  const wgpu::ComputePassDescriptor cd{.label = "Remake post check tap"};
  const wgpu::ComputePassEncoder pass = cmd.BeginComputePass(&cd);
  pass.SetPipeline(S.pipe);
  pass.SetBindGroup(0, group, 0, nullptr);
  pass.DispatchWorkgroups((kSide + 7) / 8, (kSide + 7) / 8, kPts);
  pass.End();
  S.meta.slots |= 1u << slot;
}

void roomPostCheckFog(bool laid) {
  if (S.tapping) {
    S.meta.fog = true;
    S.meta.fogLaid = laid;
  }
}
void roomPostCheckDof() {
  if (S.tapping) {
    S.meta.dof = true;
  }
}
void roomPostCheckBloom(int first, int levels) {
  if (S.tapping) {
    S.meta.first = first;
    S.meta.levels = levels;
  }
}
void roomPostCheckFxaa(bool on) {
  if (S.tapping) {
    S.meta.fxaa = on;
  }
}

void roomPostCheckEnd(const wgpu::CommandEncoder& cmd) {
  if (!S.tapping) {
    return;
  }
  S.tapping = false;
  cmd.CopyBufferToBuffer(S.buf, 0, S.read, 0, kBytes);
  S.pendMeta = S.meta;
  S.pendU = S.u;
  S.stage = 1;
}
