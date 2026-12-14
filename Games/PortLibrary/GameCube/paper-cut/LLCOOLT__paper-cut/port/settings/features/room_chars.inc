// (included by room_deferred.cpp inside namespace rdef, its anonymous namespace open, after the forward pass) the
// character passes of the remake look's deferred path, per the remake's render objects:
//  - PlayerSilhouette (0xc0): a flat dark-brown tint where the field player or a partner is hidden behind the map,
//    over the tonemapped frame at 0.75 E, E fading by the visible share of the field player's samples;
//  - StencilShadow (0x68): the small objects' straight-down (-Y) blob shadows, stencil volumes with an analytic
//    footprint, an alpha mask multiplied onto the lit frame;
//  - ModelFadeRenderer (0x88): a fading model drawn whole into its own float target, then cross-faded over the frame.
// The maths are port/include/port/remake_chars_math.h's (rchm), mirrored in the WGSL here. Stencil ops by name. Our
// depth is reversed (cleared 0, nearer is larger), so the remake's Less is our Greater and its Greater our Less.

// ===================================================================================================== shared ===
constexpr wgpu::TextureFormat kChDs = wgpu::TextureFormat::Depth24PlusStencil8; // (the volumes' depth and stencil)
constexpr wgpu::TextureFormat kChMask = wgpu::TextureFormat::RGBA8Unorm;       // (full_r8g8b8a8: the shadows' mask)
constexpr wgpu::TextureFormat kChMark = wgpu::TextureFormat::R8Unorm;          // (the silhouette's marks)
constexpr wgpu::TextureFormat kChFill = wgpu::TextureFormat::R16Float;         // (the silhouette fill's alpha)
constexpr wgpu::TextureFormat kChFade = wgpu::TextureFormat::RGBA16Float;      // (the model fade's target)
constexpr uint32_t kSsCap = 512;   // (instances per rich kind)
constexpr uint32_t kSilSlots = 64; // (the silhouette's counted shapes)

// the passes' uniform (vec4s): the projection's inverse, the view to the room and back, the scene viewport and its
// depth range, the silhouette fill's alpha, the occluders' e76 by row
struct CharsU {
  float invProj[16];
  float toRoom[3][4];
  float toView[3][4];
  float viewport[4];
  float depth[4]; // the depth range, the target's size
  float sil[4];   // x the fill's alpha (0.75 E)
  float e76[8][4];
};
static_assert(sizeof(CharsU) == 336);
// one stencil-shadow instance (rchm::Instance; std430 vec4s)
struct SsGpu {
  float m[3][4];
  float P[4], P2[4], P3[4];
  float misc[4]; // E, O, the kind, 0
};
static_assert(sizeof(SsGpu) == 112);

struct CharsFrame {
  aurora::gfx::Range u{}, inst{};
  uint32_t ssFirst[3]{}, ssCount[3]{}; // (ellipse, circle, rounded box)
  bool ccw = true;                     // (the volumes' outer faces counter-clockwise on screen)
  bool silOn = false;                  // (the silhouette's draws counted this frame)
  float silAlpha = 0.0f;               // (0.75 E; 0: no fill)
  std::vector<uint32_t> silDraws, fadeOpaque, fadeBlend;
};

// the general 4x4 inverse (16 floats; false when singular)
bool chInv4(const float* m, float* o) {
  float inv[16];
  inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] +
           m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
  inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] -
           m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
  inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] +
           m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
  inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] -
            m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
  inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] -
           m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
  inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] +
           m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
  inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] -
           m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
  inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] +
            m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
  inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] +
           m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
  inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] -
           m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
  inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] +
            m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
  inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] -
            m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
  inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] -
           m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
  inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] +
           m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
  inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] -
            m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
  inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] +
            m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
  const float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
  if (std::fabs(det) < 1e-30f) {
    return false;
  }
  for (int i = 0; i < 16; i++) {
    o[i] = inv[i] / det;
  }
  return true;
}
// (as the shaders take a vec4 times the matrix: h[c] = sum_i x[i] m[4c + i])
void chMulVec4(const float* m, const float x[4], float h[4]) {
  for (int c = 0; c < 4; c++) {
    h[c] = x[0] * m[4 * c] + x[1] * m[4 * c + 1] + x[2] * m[4 * c + 2] + x[3] * m[4 * c + 3];
  }
}

// ============================================================================================== the game thread ===
struct CharsGame {
  uint32_t frame = ~0u; // (the frame the casters are of)
  std::vector<StencilCaster> casters;
  rchm::SilState sil;
  uint64_t silTick = 0;
  bool silTicked = false;
};
CharsGame sChG;
std::atomic<float> sSilV{1.0f}; // (the worker's latest visible share of the field player: the renderer starts at 1)

} // namespace

uint64_t logicTick() {
  using Clk = std::chrono::steady_clock;
  static const Clk::time_point t0 = Clk::now();
  return uint64_t(std::chrono::duration<double>(Clk::now() - t0).count() * 30.0);
}

void charsRoomChanged() {
  sChG.sil = rchm::SilState{};
  sChG.silTicked = false;
  sChG.casters.clear();
  sChG.frame = ~0u;
  sSilV.store(1.0f);
}

void stencilCaster(const StencilCaster& c) {
  if (!on()) {
    return;
  }
  if (sChG.frame != frameNow()) {
    sChG.casters.clear();
    sChG.frame = frameNow();
  }
  if (sChG.casters.size() < 3 * kSsCap) {
    sChG.casters.push_back(c);
  }
}

namespace {

void charsFrame(const Light& L, const AuroraSceneView& view, Packet& p) {
  auto cf = std::make_shared<CharsFrame>();
  CharsU u{};
  const bool invOk = chInv4(view.proj, u.invProj);
  std::memcpy(u.toRoom, L.viewToRoomPos, sizeof u.toRoom);
  // (the room back to the view: the inverse of the affine view-to-room)
  const float(*R)[4] = L.viewToRoomPos;
  const float det = R[0][0] * (R[1][1] * R[2][2] - R[1][2] * R[2][1]) -
                    R[0][1] * (R[1][0] * R[2][2] - R[1][2] * R[2][0]) +
                    R[0][2] * (R[1][0] * R[2][1] - R[1][1] * R[2][0]);
  const bool roomOk = invOk && std::fabs(det) > 1e-20f;
  if (roomOk) {
    float ri[3][3];
    ri[0][0] = (R[1][1] * R[2][2] - R[1][2] * R[2][1]) / det;
    ri[0][1] = (R[0][2] * R[2][1] - R[0][1] * R[2][2]) / det;
    ri[0][2] = (R[0][1] * R[1][2] - R[0][2] * R[1][1]) / det;
    ri[1][0] = (R[1][2] * R[2][0] - R[1][0] * R[2][2]) / det;
    ri[1][1] = (R[0][0] * R[2][2] - R[0][2] * R[2][0]) / det;
    ri[1][2] = (R[0][2] * R[1][0] - R[0][0] * R[1][2]) / det;
    ri[2][0] = (R[1][0] * R[2][1] - R[1][1] * R[2][0]) / det;
    ri[2][1] = (R[0][1] * R[2][0] - R[0][0] * R[2][1]) / det;
    ri[2][2] = (R[0][0] * R[1][1] - R[0][1] * R[1][0]) / det;
    for (int r = 0; r < 3; r++) {
      for (int k = 0; k < 3; k++) {
        u.toView[r][k] = ri[r][k];
      }
      u.toView[r][3] = -(ri[r][0] * R[0][3] + ri[r][1] * R[1][3] + ri[r][2] * R[2][3]);
    }
  }
  std::memcpy(u.viewport, view.viewport, sizeof u.viewport);
  u.depth[0] = view.depthRange[0];
  u.depth[1] = view.depthRange[1];
  u.depth[2] = float(p.w);
  u.depth[3] = float(p.h);
  for (int r = 0; r < 32; r++) {
    u.e76[r / 4][r % 4] = rchm::silE76(r); // (rows 30+ read the last: lit)
  }
  // ---- the stencil shadows: the casters in the room's axes, their instances by kind (B.3) ----
  // (the volumes' faces wind counter-clockwise from outside in the room; a mirroring view or the mirrored screen
  // turns them. $TTYD_REMAKE_STENCIL_FLIP=1 turns them again, for a check)
  static const bool flip = envOnK("TTYD_REMAKE_STENCIL_FLIP");
  cf->ccw = ((det > 0.0f) != (portWidescreenScaleX() < 0.0f)) != flip;
  std::vector<SsGpu> inst[3];
  if (roomOk && sChG.frame == frameNow() && !sChG.casters.empty()) {
    // (the near plane's centre and bottom-right corner, room space: the near side is the one nearer the eye)
    float n0[3] = {}, nc[3] = {};
    {
      float best = -1.0f;
      for (float zn : {0.0f, 1.0f}) {
        const float a[4] = {0, 0, zn, 1}, b[4] = {1, -1, zn, 1};
        float ha[4], hb[4];
        chMulVec4(u.invProj, a, ha);
        chMulVec4(u.invProj, b, hb);
        if (std::fabs(ha[3]) < 1e-20f || std::fabs(hb[3]) < 1e-20f) {
          continue;
        }
        const float va[3] = {ha[0] / ha[3], ha[1] / ha[3], ha[2] / ha[3]};
        const float vb[3] = {hb[0] / hb[3], hb[1] / hb[3], hb[2] / hb[3]};
        if (best < 0.0f || std::fabs(va[2]) < best) {
          best = std::fabs(va[2]);
          for (int r = 0; r < 3; r++) {
            n0[r] = R[r][0] * va[0] + R[r][1] * va[1] + R[r][2] * va[2] + R[r][3];
            nc[r] = R[r][0] * vb[0] + R[r][1] * vb[1] + R[r][2] * vb[2] + R[r][3];
          }
        }
      }
    }
    static bool boxTold = false;
    for (const StencilCaster& sc : sChG.casters) {
      if (sc.kind == rchm::kBox) {
        if (!boxTold) {
          boxTold = true;
          DLOG("stencil shadow: a box-kind record (ShadowType 3), which no shipped asset has: not drawn");
        }
        continue;
      }
      const int k = sc.kind == rchm::kEllipse ? 0 : sc.kind == rchm::kCircle ? 1 : sc.kind == rchm::kRichBox ? 2 : -1;
      if (k < 0 || inst[k].size() >= kSsCap) {
        continue;
      }
      rchm::Caster c;
      float* ax[4] = {c.X, c.Y, c.Z, c.T};
      for (int col = 0; col < 4; col++) {
        for (int r = 0; r < 3; r++) {
          float v = R[r][0] * sc.mv[0][col] + R[r][1] * sc.mv[1][col] + R[r][2] * sc.mv[2][col];
          if (col == 3) {
            v += R[r][3];
          }
          ax[col][r] = v;
        }
      }
      c.kind = sc.kind;
      c.len = sc.len;
      c.dark = sc.dark;
      c.blur = sc.blur;
      c.radius = sc.radius;
      float lo[3], hi[3];
      rchm::ssAabb(c, lo, hi);
      const rchm::Instance in = rchm::ssInstance(c, rchm::ssNearOffset(lo, hi, n0, nc));
      SsGpu g{};
      std::memcpy(g.m, in.m, sizeof g.m);
      std::memcpy(g.P, in.P, sizeof g.P);
      std::memcpy(g.P2, in.P2, sizeof g.P2);
      std::memcpy(g.P3, in.P3, sizeof g.P3);
      g.misc[0] = in.E;
      g.misc[1] = in.O;
      g.misc[2] = float(in.kind);
      inst[k].push_back(g);
    }
  }
  {
    std::vector<SsGpu> all;
    for (int k = 0; k < 3; k++) {
      cf->ssFirst[k] = uint32_t(all.size());
      cf->ssCount[k] = uint32_t(inst[k].size());
      all.insert(all.end(), inst[k].begin(), inst[k].end());
    }
    if (!all.empty()) {
      cf->inst = aurora::gfx::push_storage(reinterpret_cast<const uint8_t*>(all.data()), all.size() * sizeof(SsGpu));
      if (cf->inst.size == 0) {
        std::fill(cf->ssCount, cf->ssCount + 3, 0u);
      }
    }
  }
  // ---- the silhouette (A.7): its shapes' slots; E by the calcs since the last frame ----
  uint32_t slot = 0;
  bool player = false;
  for (size_t i = 0; i < p.draws.size() && i < sG.items.size(); i++) {
    const uint8_t role = p.draws[i].silRole;
    if (role == 0) {
      continue;
    }
    sG.items[i].flags[2] = uint32_t(role) | std::min(slot, kSilSlots - 1) << 4;
    slot++;
    player = player || role == 1;
    cf->silDraws.push_back(uint32_t(i));
  }
  {
    rchm::SilState& s = sChG.sil;
    const uint64_t now = logicTick();
    const int calcs = sChG.silTicked ? int(std::min<uint64_t>(now - sChG.silTick, 8)) : 1;
    sChG.silTicked = true;
    sChG.silTick = now;
    if (!L.silOff) {
      // (the Stop state hides it; its end shows it again from E 0 after two held calcs)
      if (L.silStop) {
        s.hidden = true;
      } else if (s.hidden) {
        rchm::silShow(s);
      }
      const float V = sSilV.load();
      for (int c = 0; c < calcs; c++) {
        rchm::silCalc(s, V);
      }
    }
    cf->silOn = !L.silOff && !s.hidden && player && invOk;
    cf->silAlpha = cf->silOn ? rchm::kSilAlpha * s.E : 0.0f;
    u.sil[0] = cf->silAlpha;
  }
  if (!cf->silOn) {
    cf->silDraws.clear();
  }
  // ---- the model fade (S4.1.5): classes 0 near to far; the rest by rank, far to near ----
  for (size_t i = 0; i < p.draws.size(); i++) {
    if (p.draws[i].decal == 12) {
      (p.draws[i].fadeClass == 0 ? cf->fadeOpaque : cf->fadeBlend).push_back(uint32_t(i));
    }
  }
  std::stable_sort(cf->fadeOpaque.begin(), cf->fadeOpaque.end(),
                   [&](uint32_t a, uint32_t b) { return p.draws[a].fwdZ > p.draws[b].fwdZ; });
  std::stable_sort(cf->fadeBlend.begin(), cf->fadeBlend.end(), [&](uint32_t a, uint32_t b) {
    const Draw& x = p.draws[a];
    const Draw& y = p.draws[b];
    return x.fwdRank != y.fwdRank ? x.fwdRank < y.fwdRank : x.fwdZ < y.fwdZ;
  });
  cf->u = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&u), sizeof u);
  if (cf->u.size == 0) {
    return;
  }
  p.chars = std::move(cf);
}

// ============================================================================================ the render worker ===
constexpr const char* kCharsWgsl = R"(
struct View {
  proj: mat4x4f,
  misc: vec4f,
};
struct CU {
  inv_proj: mat4x4f,
  to_room: array<vec4f, 3>,
  to_view: array<vec4f, 3>,
  viewport: vec4f,
  depth: vec4f,
  sil: vec4f,
  e76: array<vec4f, 8>,
};
struct Inst {
  m0: vec4f, m1: vec4f, m2: vec4f,
  p: vec4f, p2: vec4f, p3: vec4f,
  misc: vec4f,
};
@group(0) @binding(0) var<uniform> view: View;
@group(0) @binding(1) var<uniform> cu: CU;
@group(0) @binding(2) var<storage, read> insts: array<Inst>;
@group(0) @binding(3) var gdepth: texture_depth_2d;
@group(0) @binding(4) var stn: texture_2d<u32>;
@group(0) @binding(5) var src: texture_2d<f32>;
@group(0) @binding(6) var gt2: texture_2d<f32>;
// the check's taps ($TTYD_REMAKE_DEFERRED_CHECK): up to 16 fragments on the every-8th-pixel lattice (x, y = 4 mod 8)
// claim a record each; written only when bound at full size
struct CTap {
  n: atomic<u32>,
  p0: u32,
  p1: u32,
  p2: u32,
  rec: array<vec4f>,
};
@group(0) @binding(7) var<storage, read_write> vtap: CTap; // (the footprints: 17 vec4s a record)
@group(0) @binding(8) var<storage, read_write> ltap: CTap; // (the silhouette's fill: 3 vec4s a record)
fn vtap_claim(p: vec2i) -> i32 {
  if (arrayLength(&vtap.rec) < 272u || (p.x & 7) != 4 || (p.y & 7) != 4) {
    return -1;
  }
  let k = atomicAdd(&vtap.n, 1u);
  return select(-1, i32(k) * 17, k < 16u);
}
fn ltap_claim(p: vec2i) -> i32 {
  if (arrayLength(&ltap.rec) < 48u || (p.x & 7) != 4 || (p.y & 7) != 4) {
    return -1;
  }
  let k = atomicAdd(&ltap.n, 1u);
  return select(-1, i32(k) * 3, k < 16u);
}

struct FullOut {
  @builtin(position) pos: vec4f,
};
// a full-screen triangle from the vertex index: u = (i 2) & 2, v = i & 2
@vertex
fn vs_full(@builtin(vertex_index) i: u32) -> FullOut {
  let u = f32((i << 1u) & 2u);
  let v = f32(i & 2u);
  var o: FullOut;
  o.pos = vec4f(2.0 * u - 1.0, 2.0 * v - 1.0, 0.0, 1.0);
  return o;
}

// ---- the stencil shadows (0x68) ----
// the G-buffer's depth into the volumes' depth target
@fragment
fn fs_ss_copy(in: FullOut) -> @builtin(frag_depth) f32 {
  return textureLoad(gdepth, vec2i(in.pos.xy), 0);
}
// the receive rule (B.8): the G-buffer's 0x10 pixels (a caster's own shapes) marked 0x10, so neither pass starts there
@fragment
fn fs_ss_recv(in: FullOut) {
  if ((textureLoad(stn, vec2i(in.pos.xy), 0).r & 16u) == 0u) {
    discard;
  }
}
// pass 0 writes no colour
@fragment
fn fs_ss_none(in: FullOut) {
}

struct VolIn {
  @location(0) pos: vec4f,
  @location(1) nrm: vec3f,
  @builtin(instance_index) inst: u32,
};
struct VolOut {
  @builtin(position) clip: vec4f,
  @location(0) @interpolate(flat) inst: u32,
  @location(1) b: f32,
};
// (B.4) Pw = M p; Nw = M3 n (not normalised), d = -Nw.y: d >= 0 drops by E, an up face by O; pass 1: d == 0 by both
fn vol(in: VolIn, pass1: bool) -> VolOut {
  let it = insts[in.inst];
  let p = vec4f(in.pos.xyz, 1.0);
  var w = vec3f(dot(it.m0, p), dot(it.m1, p), dot(it.m2, p));
  let d = -dot(it.m1.xyz, in.nrm);
  let y0 = w.y;
  var dn = it.misc.y;
  if (pass1 && d == 0.0) {
    dn = it.misc.x + it.misc.y;
  } else if (d >= 0.0) {
    dn = it.misc.x;
  }
  w.y = w.y - dn;
  let hw = vec4f(w, 1.0);
  let v = vec3f(dot(cu.to_view[0], hw), dot(cu.to_view[1], hw), dot(cu.to_view[2], hw));
  var o: VolOut;
  o.clip = vec4f(v, 1.0) * view.proj;
  o.inst = in.inst;
  o.b = it.m1.w - abs(y0 - it.m1.w);
  return o;
}
@vertex
fn vs_vol0(in: VolIn) -> VolOut {
  return vol(in, false);
}
@vertex
fn vs_vol1(in: VolIn) -> VolOut {
  return vol(in, true);
}
@fragment
fn fs_vol0(in: VolOut) {
}
// (B.7) the footprint of the rich kinds: the G-buffer's depth at the pixel (the linear sampler's fetch at a pixel's
// own centre is that texel), the world point, its drop below the caster's bottom, the end fade, the kind's shape
@fragment
fn fs_vol1(in: VolOut) -> @location(0) vec4f {
  let it = insts[in.inst];
  let px = in.clip.xy;
  let z = textureLoad(gdepth, vec2i(px), 0);
  let ndc = vec2f((px.x - cu.viewport.x) / cu.viewport.z * 2.0 - 1.0,
                  1.0 - (px.y - cu.viewport.y) / cu.viewport.w * 2.0);
  let zn = (z - cu.depth.x) / max(cu.depth.y - cu.depth.x, 1e-6);
  let h = vec4f(ndc, zn, 1.0) * cu.inv_proj;
  let vv = vec4f(h.xyz / h.w, 1.0);
  let wp = vec3f(dot(cu.to_room[0], vv), dot(cu.to_room[1], vv), dot(cu.to_room[2], vv));
  let q = vec2f(wp.x - it.p.x, wp.z - it.p.y);
  let hh = max(0.0, in.b - wp.y);
  let l1 = max(abs(it.p2.y), 1e-4);
  let lc = min(l1, 2.0);
  let f = clamp((hh - (l1 - lc)) / lc, 0.0, 1.0);
  let g = select(0.0, 1.0, it.p2.y < 0.0);
  let dk = it.p2.x;
  let kind = u32(it.misc.z + 0.5);
  var a0 = 0.0;
  var e_rec = -1.0; // (the check's: the edge term e, -1 where the kind has none)
  if (kind == 5u) {
    let uu = it.p2.zw;
    let s = dot(q, uu);
    let pp = length(q - s * uu);
    let r = it.p3.z;
    let wb = it.p3.x;
    let dx = max(abs(s) - (it.p.w - r), 0.0);
    let dy = max(pp - (it.p.z - r), 0.0);
    let dl = sqrt(dx * dx + dy * dy);
    if (wb > 0.0) {
      let e = clamp((dl - (r - wb)) / wb, 0.0, 1.0);
      e_rec = e;
      a0 = dk * (1.0 - e * e);
    } else {
      a0 = select(0.0, dk, dl <= r);
    }
  } else {
    var e = 0.0;
    if (kind == 2u) {
      let uu = it.p2.zw;
      let s = dot(q, uu);
      let vq = q - s * uu;
      e = clamp(length(vq + s * uu * it.p.w) * it.p.z, 0.0, 1.0);
    } else {
      e = clamp(length(q) * it.p.z, 0.0, 1.0);
    }
    a0 = select(dk, dk * (1.0 - e * e) * it.p3.y, e * e >= it.p3.x);
    e_rec = e;
  }
  let ao = a0 * (1.0 - g * f);
  let tb = vtap_claim(vec2i(px));
  if (tb >= 0) {
    vtap.rec[tb + 0] = vec4f(px, z, f32(kind));
    vtap.rec[tb + 1] = vv;
    vtap.rec[tb + 2] = vec4f(wp, in.b);
    vtap.rec[tb + 3] = vec4f(hh, f, e_rec, ao);
    vtap.rec[tb + 4] = cu.to_room[0];
    vtap.rec[tb + 5] = cu.to_room[1];
    vtap.rec[tb + 6] = cu.to_room[2];
    vtap.rec[tb + 7] = cu.inv_proj[0];
    vtap.rec[tb + 8] = cu.inv_proj[1];
    vtap.rec[tb + 9] = cu.inv_proj[2];
    vtap.rec[tb + 10] = cu.inv_proj[3];
    vtap.rec[tb + 11] = cu.viewport;
    vtap.rec[tb + 12] = cu.depth;
    vtap.rec[tb + 13] = it.p;
    vtap.rec[tb + 14] = it.p2;
    vtap.rec[tb + 15] = it.p3;
    vtap.rec[tb + 16] = vec4f(1.0, 0.0, 0.0, 0.0);
  }
  return vec4f(0.0, 0.0, 0.0, ao);
}
// the composite (B.5 4): lit' = 0 A + lit (1 - A), A the mask's 8-bit alpha
@fragment
fn fs_ss_comp(in: FullOut) -> @location(0) vec4f {
  return vec4f(0.0, 0.0, 0.0, textureLoad(src, vec2i(in.pos.xy), 0).a);
}

// ---- the silhouette (0xc0): the fill's alpha, the marks x e76 of the occluder's row x 0.75 E (A.6) ----
@fragment
fn fs_sil_fill(in: FullOut) -> @location(0) vec4f {
  let p = vec2i(in.pos.xy);
  let m = textureLoad(src, p, 0).r;
  let id = u32(textureLoad(gt2, p, 0).a * 255.0 + 0.5);
  var f = 1.0;
  if (id != 0u) {
    let r = min(id, 31u);
    f = cu.e76[r / 4u][r % 4u];
  }
  let o = m * f * cu.sil.x;
  if (m > 0.0) {
    let tb = ltap_claim(p);
    if (tb >= 0) {
      ltap.rec[tb + 0] = vec4f(vec2f(p), m, f32(id));
      ltap.rec[tb + 1] = vec4f(f32(select(0u, min(id, 31u), id != 0u)), f, cu.sil.x, o);
      ltap.rec[tb + 2] = vec4f(1.0, 0.0, 0.0, 0.0);
    }
  }
  return vec4f(o, 0.0, 0.0, 1.0);
}

// ---- the model fade (0x88): the resolve (S4.1.6), the target as it is; the blend does the cross-fade ----
@fragment
fn fs_fade_resolve(in: FullOut) -> @location(0) vec4f {
  return textureLoad(src, vec2i(in.pos.xy), 0);
}
)";

// the silhouette's marks (A.4 5-6), after the G-buffer pass's own WGSL (its view, items, maps and vs_main): a player
// or partner fragment behind the G-buffer's surface marks the pixel (MaskTest's depth-fail Replace 3); a fragment at
// or in front of a surface without the paper bit clears it (StencilTest's depth-fail Replace 0); the field player's
// shapes count their visible fragments and their hidden ones behind a non-paper surface (the two queries)
constexpr const char* kCharsSilWgsl = R"(
@group(2) @binding(10) var sil_depth: texture_depth_2d;
@group(2) @binding(11) var sil_stn: texture_2d<u32>;
@group(2) @binding(12) var<storage, read_write> sil_count: array<atomic<u32>>;

fn sil_alpha(in: VOut) -> f32 {
  let it = items[in.inst];
  var uv = in.uv0;
  if ((it.flags.x & F_SRT) != 0u) {
    uv = vec2f(dot(it.srt0, vec4f(in.uv0, 0.0, 1.0)), dot(it.srt1, vec4f(in.uv0, 0.0, 1.0)));
  }
  return textureSampleBias(a0_t, a0_s, uv, -0.5).a;
}
@fragment
fn fs_sil_mark(in: VOut) -> @location(0) vec4f {
  let it = items[in.inst];
  let a = sil_alpha(in);
  let p = vec2i(in.clip.xy);
  let zs = textureLoad(sil_depth, p, 0);
  let st = textureLoad(sil_stn, p, 0).r;
  // (the card's own cut, as the G-buffer pass cuts it)
  if (a <= it.edge.w) {
    discard;
  }
  let vis = in.clip.z >= zs;
  let role = it.flags.z & 15u;
  let slot = min(it.flags.z >> 4u, 63u);
  if (role == 1u) {
    if (vis) {
      atomicAdd(&sil_count[slot * 2u], 1u);
    } else if ((st & 64u) == 0u) {
      atomicAdd(&sil_count[slot * 2u + 1u], 1u);
    }
  }
  if (vis) {
    discard;
  }
  return vec4f(1.0);
}
@fragment
fn fs_sil_clear(in: VOut) -> @location(0) vec4f {
  let it = items[in.inst];
  let a = sil_alpha(in);
  let p = vec2i(in.clip.xy);
  let zs = textureLoad(sil_depth, p, 0);
  let st = textureLoad(sil_stn, p, 0).r;
  if (a <= it.edge.w || in.clip.z < zs || (st & 64u) != 0u) {
    discard;
  }
  return vec4f(0.0);
}
)";

// the model fade's element program (S4.0), after the forward pass's WGSL: the forward-lit colour (a paper card's
// normal turned to the camera), the alpha by the element's program from f, the type-4 flag and the opacity
constexpr const char* kCharsFadeWgsl = R"(
// the check's tap ($TTYD_REMAKE_DEFERRED_CHECK): up to 16 fragments on the every-8th-pixel lattice, 3 vec4s each
struct FdTap {
  n: atomic<u32>,
  p0: u32,
  p1: u32,
  p2: u32,
  rec: array<vec4f>,
};
@group(3) @binding(0) var<storage, read_write> fdtap: FdTap;
@fragment
fn fs_fade(in: FVOut) -> @location(0) vec4f {
  let it = fitems[in.inst];
  var fv = in;
  if ((it.flags.x & 16384u) != 0u && dot(fv.n, fv.vp) > 0.0) {
    fv.n = -fv.n;
  }
  let c = fwd_shade(fv, false);
  let prog = u32(it.p1v.z + 0.5);
  var a = mix(it.p1v.x, it.p1v.w, it.p1v.y);
  if (prog == 1u) {
    a = mix(it.p1v.x, c.a, it.p1v.y);
  } else if (prog == 2u) {
    a = mix(c.a * it.p1v.x, c.a, it.p1v.y);
  }
  let pp = vec2i(in.clip.xy);
  if (arrayLength(&fdtap.rec) >= 48u && (pp.x & 7) == 4 && (pp.y & 7) == 4) {
    let k = atomicAdd(&fdtap.n, 1u);
    if (k < 16u) {
      let tb = k * 3u;
      fdtap.rec[tb + 0u] = vec4f(vec2f(pp), f32(prog), 1.0);
      fdtap.rec[tb + 1u] = vec4f(it.p1v.x, it.p1v.y, it.p1v.w, c.a);
      fdtap.rec[tb + 2u] = vec4f(a, 0.0, 0.0, 0.0);
    }
  }
  return vec4f(c.rgb, a);
}
)";

// ---- the shader-equals-spec gate ($TTYD_REMAKE_DEFERRED_CHECK) for the character passes: up to 16 fragments of
// each (fs_vol1, fs_sil_fill, fs_fade) on the every-8th-pixel lattice, every term recomputed with
// remake_chars_math.h from what the shader recorded (a 16-byte header: the claim count, then the records) ----
constexpr uint64_t kChTapOff = 32; // (the header and one vec4: the shaders write nothing at this size)
rstap::Tap sChVolTap{"Remake stencil shadow check", 16 + 16 * 17 * 16, kChTapOff};
rstap::Tap sChSilTap{"Remake silhouette fill check", 16 + 16 * 3 * 16, kChTapOff};
rstap::Tap sChFadeTap{"Remake model fade check", 16 + 16 * 3 * 16, kChTapOff};

void checkChVol(const float* rec) {
  rstap::Term terms[5] = {{"chars vol view point"}, {"chars vol wp"}, {"chars vol h, f"}, {"chars vol e"},
                          {"chars vol alpha"}};
  int pixels = 0;
  for (int k = 0; rec != nullptr && k < 16; k++) {
    const float* r = rec + 4 + k * 17 * 4;
    auto v4 = [&](int i) { return r + i * 4; };
    if (v4(16)[0] < 0.5f) {
      continue;
    }
    pixels++;
    const float* a = v4(0); // the pixel (its centre), the G-buffer's depth, the kind
    const float* vp = v4(11);
    const float* dr = v4(12);
    // the view point: (ndc, zn, 1) through the inverse projection (the WGSL's v * M: column dots)
    const float ndc[4] = {(a[0] - vp[0]) / vp[2] * 2.0f - 1.0f, 1.0f - (a[1] - vp[1]) / vp[3] * 2.0f,
                          (a[2] - dr[0]) / std::max(dr[1] - dr[0], 1e-6f), 1.0f};
    float h[4];
    for (int c = 0; c < 4; c++) {
      const float* col = v4(7 + c);
      h[c] = ndc[0] * col[0] + ndc[1] * col[1] + ndc[2] * col[2] + ndc[3] * col[3];
    }
    const float vv[3] = {h[0] / h[3], h[1] / h[3], h[2] / h[3]};
    terms[0].cmp(v4(1), vv, 3);
    const float* sv = v4(1); // (the shader's, for the next terms)
    float wp[3];
    for (int i = 0; i < 3; i++) {
      const float* t = v4(4 + i);
      wp[i] = t[0] * sv[0] + t[1] * sv[1] + t[2] * sv[2] + t[3];
    }
    terms[1].cmp(v4(2), wp, 3);
    rchm::Instance in;
    in.kind = int(a[3] + 0.5f);
    std::copy(v4(13), v4(13) + 4, in.P);
    std::copy(v4(14), v4(14) + 4, in.P2);
    std::copy(v4(15), v4(15) + 4, in.P3);
    const float X = v4(2)[0], Y = v4(2)[1], Z = v4(2)[2], B = v4(2)[3];
    // h and the end fade f (the lines of rchm::ssAlpha)
    const float hh = std::max(0.0f, B - Y);
    const float L1 = std::max(std::fabs(in.P2[1]), 1e-4f);
    const float Lc = std::min(L1, 2.0f);
    const float f = rchm::sat((hh - (L1 - Lc)) / Lc);
    terms[2].cmp1(v4(3)[0], hh);
    terms[2].cmp1(v4(3)[1], f);
    // the edge term e (the same lines): the rounded box's with a blur, the ellipse's, the circle's
    const float q[2] = {X - in.P[0], Z - in.P[1]};
    float e = -1.0f;
    if (in.kind == rchm::kRichBox) {
      const float s = q[0] * in.P2[2] + q[1] * in.P2[3];
      const float px = q[0] - s * in.P2[2], pz = q[1] - s * in.P2[3];
      const float pp = std::sqrt(px * px + pz * pz);
      const float rr = in.P3[2], w = in.P3[0];
      const float dx = std::max(std::fabs(s) - (in.P[3] - rr), 0.0f);
      const float dy = std::max(pp - (in.P[2] - rr), 0.0f);
      if (w > 0.0f) {
        e = rchm::sat((std::sqrt(dx * dx + dy * dy) - (rr - w)) / w);
      }
    } else if (in.kind == rchm::kEllipse) {
      const float s = q[0] * in.P2[2] + q[1] * in.P2[3];
      const float vx = q[0] - s * in.P2[2], vz = q[1] - s * in.P2[3];
      const float ex = vx + s * in.P2[2] * in.P[3], ez = vz + s * in.P2[3] * in.P[3];
      e = rchm::sat(std::sqrt(ex * ex + ez * ez) * in.P[2]);
    } else {
      e = rchm::sat(std::sqrt(q[0] * q[0] + q[1] * q[1]) * in.P[2]);
    }
    terms[3].cmp1(v4(3)[2], e);
    terms[4].cmp1(v4(3)[3], rchm::ssAlpha(in, X, Y, Z, B));
  }
  rstap::report("stencil shadow", terms, pixels);
}

void checkChSil(const float* rec) {
  rstap::Term terms[3] = {{"chars sil row"}, {"chars sil f (e76)"}, {"chars sil fill"}};
  int pixels = 0;
  for (int k = 0; rec != nullptr && k < 16; k++) {
    const float* r = rec + 4 + k * 3 * 4;
    if (r[8] < 0.5f) {
      continue;
    }
    pixels++;
    const int id = int(r[3] + 0.5f);
    const int row = id == 0 ? 0 : std::min(id, 31);
    terms[0].cmp1(r[4], float(row));
    const float f = rchm::silE76(row);
    terms[1].cmp1(r[5], f);
    terms[2].cmp1(r[7], r[2] * f * r[6]); // (the marks x e76 of the occluder's row x cu.sil.x)
  }
  rstap::report("silhouette fill", terms, pixels);
}

void checkChFade(const float* rec) {
  rstap::Term terms[1] = {{"chars fade alpha"}};
  int pixels = 0;
  for (int k = 0; rec != nullptr && k < 16; k++) {
    const float* r = rec + 4 + k * 3 * 4;
    if (r[3] < 0.5f) {
      continue;
    }
    pixels++;
    const int prog = int(r[2] + 0.5f);
    const float f = r[4], t4 = r[5], op = r[6], ca = r[7];
    // (program 0: the material's opacity; 1 and 2: the lit colour's alpha, the albedo's alpha x the opacity)
    const float want = prog == 0 ? rchm::fadeAlpha(0, f, t4, ca, op) : rchm::fadeAlpha(prog, f, t4, ca, 1.0f);
    terms[0].cmp1(r[8], want);
  }
  rstap::report("model fade", terms, pixels);
}

wgpu::BindGroupLayout sChLayout, sChSilLayout, sChTapLayout;
wgpu::ShaderModule sChModule, sChSilModule, sChFadeModule;
wgpu::Buffer sChCubeVb, sChCubeIb, sChDummy, sChFwdTap, sSilCount;

// (main thread, under sGpuMutex, after ensureShared) the passes' layouts, modules, the cube and the buffers
void ensureChars(const wgpu::Device& dev) {
  if (sChModule) {
    return;
  }
  {
    using TS = wgpu::TextureSampleType;
    const auto vf = wgpu::ShaderStage::Vertex | wgpu::ShaderStage::Fragment;
    const auto tx = [](uint32_t b, TS t) {
      return wgpu::BindGroupLayoutEntry{
          .binding = b,
          .visibility = wgpu::ShaderStage::Fragment,
          .texture = {.sampleType = t, .viewDimension = wgpu::TextureViewDimension::e2D}};
    };
    const wgpu::BindGroupLayoutEntry e[9] = {
        {.binding = 0, .visibility = vf,
         .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(ViewU)}},
        {.binding = 1, .visibility = vf,
         .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(CharsU)}},
        {.binding = 2, .visibility = vf,
         .buffer = {.type = wgpu::BufferBindingType::ReadOnlyStorage, .minBindingSize = sizeof(SsGpu)}},
        tx(3, TS::Depth),
        tx(4, TS::Uint),
        tx(5, TS::UnfilterableFloat),
        tx(6, TS::UnfilterableFloat),
        rstap::layoutEntry(7, kChTapOff), // (the check's taps: the footprints, the silhouette's fill)
        rstap::layoutEntry(8, kChTapOff),
    };
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake character passes", .entryCount = 9, .entries = e};
    sChLayout = dev.CreateBindGroupLayout(&ld);
    const wgpu::BindGroupLayoutEntry te = rstap::layoutEntry(0, kChTapOff); // (the model fade's check tap: group 3)
    const wgpu::BindGroupLayoutDescriptor tld{.label = "Remake model fade check", .entryCount = 1, .entries = &te};
    sChTapLayout = dev.CreateBindGroupLayout(&tld);
    const wgpu::BindGroupLayoutEntry s[3] = {
        tx(10, TS::Depth),
        tx(11, TS::Uint),
        {.binding = 12, .visibility = wgpu::ShaderStage::Fragment,
         .buffer = {.type = wgpu::BufferBindingType::Storage, .minBindingSize = kSilSlots * 2 * 4}},
    };
    const wgpu::BindGroupLayoutDescriptor sd{.label = "Remake silhouette marks", .entryCount = 3, .entries = s};
    sChSilLayout = dev.CreateBindGroupLayout(&sd);
  }
  sChModule = moduleOf(dev, kCharsWgsl, "Remake character passes");
  {
    static const std::string code = std::string(kGbufWgsl) + kCharsSilWgsl;
    sChSilModule = moduleOf(dev, code.c_str(), "Remake silhouette marks");
    static const std::string fcode = std::string(roomLightUniformWgsl()) + kApplyWgsl + rlmp::wgsl() + kFwdWgsl + kCharsFadeWgsl;
    sChFadeModule = moduleOf(dev, fcode.c_str(), "Remake model fade");
  }
  const auto q = dev.GetQueue();
  const rchm::CubeMesh cube = rchm::ssCube();
  {
    const wgpu::BufferDescriptor bd{.label = "Remake stencil shadow cube",
                                    .usage = wgpu::BufferUsage::Vertex | wgpu::BufferUsage::CopyDst,
                                    .size = sizeof cube.v};
    sChCubeVb = dev.CreateBuffer(&bd);
    q.WriteBuffer(sChCubeVb, 0, cube.v.data(), sizeof cube.v);
    const wgpu::BufferDescriptor id{.label = "Remake stencil shadow cube indices",
                                    .usage = wgpu::BufferUsage::Index | wgpu::BufferUsage::CopyDst,
                                    .size = sizeof cube.idx};
    sChCubeIb = dev.CreateBuffer(&id);
    q.WriteBuffer(sChCubeIb, 0, cube.idx.data(), sizeof cube.idx);
  }
  {
    const wgpu::BufferDescriptor bd{.label = "Remake character passes (none)",
                                    .usage = wgpu::BufferUsage::Storage | wgpu::BufferUsage::CopyDst,
                                    .size = sizeof(SsGpu)};
    sChDummy = dev.CreateBuffer(&bd);
    const wgpu::BufferDescriptor td{.label = "Remake model fade check (unused)",
                                    .usage = wgpu::BufferUsage::Storage | wgpu::BufferUsage::CopyDst,
                                    .size = kFwdTapBytes};
    sChFwdTap = dev.CreateBuffer(&td);
    const wgpu::BufferDescriptor cd{.label = "Remake silhouette counts",
                                    .usage = wgpu::BufferUsage::Storage | wgpu::BufferUsage::CopySrc |
                                             wgpu::BufferUsage::CopyDst,
                                    .size = kSilSlots * 2 * 4};
    sSilCount = dev.CreateBuffer(&cd);
  }
}

const aurora::gfx::RenderTargetLayout& charsLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4348415253ull; // (ours: every variant below keys on it)
    l.colorAttachmentCount = 0;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
// the variants
enum : int {
  kChCopy = 0,     // the G-buffer's depth into the volumes' target
  kChRecv = 1,     // the receive rule's 0x10
  kChVol0 = 2,     // pass 0 (RS0): + 1 for clockwise outer faces
  kChVol1 = 4,     // pass 1 (RS1): + 1 for clockwise outer faces
  kChSsComp = 6,   // the mask onto the lit frame
  kChSilMark = 7,  // the silhouette's marks
  kChSilClear = 8, // its clears
  kChSilFill = 9,  // the fill's alpha
  kChFadeOp = 10,  // a fading class-0 shape: + the cull (0 none, 1 front, 2 back)
  kChFadeBl = 13,  // a fading blended shape: + the cull
  kChFadeRes = 16, // the fade's resolve over the lit frame
  kChVariants = 17
};
wgpu::RenderPipeline charsBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int v) {
  std::lock_guard lock{sGpuMutex};
  ensureShared(dev);
  ensureChars(dev);
  using BF = wgpu::BlendFactor;
  using BO = wgpu::BlendOperation;
  using BC = decltype(wgpu::BlendState::color);
  using SO = wgpu::StencilOperation;
  using CF = wgpu::CompareFunction;
  const auto rgb = wgpu::ColorWriteMask::Red | wgpu::ColorWriteMask::Green | wgpu::ColorWriteMask::Blue;
  const BC keepA{.operation = BO::Add, .srcFactor = BF::Zero, .dstFactor = BF::One};
  const wgpu::BlendState over{
      .color = {.operation = BO::Add, .srcFactor = BF::SrcAlpha, .dstFactor = BF::OneMinusSrcAlpha}, .alpha = keepA};
  const wgpu::PipelineLayoutDescriptor chPld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sChLayout};
  const wgpu::PrimitiveState tris{.topology = wgpu::PrimitiveTopology::TriangleList};
  const wgpu::MultisampleState ms{.count = 1, .mask = UINT32_MAX};
  // ---- the full-screen ones ----
  if (v == kChCopy || v == kChRecv || v == kChSsComp || v == kChSilFill || v == kChFadeRes) {
    const auto pl = dev.CreatePipelineLayout(&chPld);
    wgpu::ColorTargetState target{};
    wgpu::DepthStencilState ds{};
    const char* entry = "fs_ss_none";
    bool depth = false;
    if (v == kChCopy || v == kChRecv) {
      target = {.format = kChMask, .writeMask = wgpu::ColorWriteMask::None};
      depth = true;
      ds.format = kChDs;
      ds.depthWriteEnabled = v == kChCopy ? wgpu::OptionalBool::True : wgpu::OptionalBool::False;
      ds.depthCompare = CF::Always;
      if (v == kChRecv) {
        const wgpu::StencilFaceState mark{.compare = CF::Always, .failOp = SO::Keep, .depthFailOp = SO::Keep,
                                          .passOp = SO::Replace};
        ds.stencilFront = mark;
        ds.stencilBack = mark;
        ds.stencilReadMask = 0xFF;
        ds.stencilWriteMask = 0x10;
      }
      entry = v == kChCopy ? "fs_ss_copy" : "fs_ss_recv";
    } else if (v == kChSsComp) {
      target = {.format = kHdr, .blend = &over, .writeMask = rgb};
      entry = "fs_ss_comp";
    } else if (v == kChSilFill) {
      target = {.format = kChFill};
      entry = "fs_sil_fill";
    } else {
      target = {.format = kHdr, .blend = &over, .writeMask = rgb};
      entry = "fs_fade_resolve";
    }
    const wgpu::FragmentState fragment{.module = sChModule, .entryPoint = entry, .targetCount = 1, .targets = &target};
    const wgpu::RenderPipelineDescriptor desc{
        .label = "Remake character passes",
        .layout = pl,
        .vertex = {.module = sChModule, .entryPoint = "vs_full"},
        .primitive = tris,
        .depthStencil = depth ? &ds : nullptr,
        .multisample = ms,
        .fragment = &fragment,
    };
    return dev.CreateRenderPipeline(&desc);
  }
  // ---- the volumes (B.6): RS0 marks 1 where a front face lies before the surface on an unmarked, receiving pixel;
  // RS1 shades where a back face lies behind the surface on a marked one, its alpha by MAX ----
  if (v >= kChVol0 && v < kChSsComp) {
    const bool pass1 = v >= kChVol1;
    const bool cw = (v - (pass1 ? kChVol1 : kChVol0)) == 1;
    const auto pl = dev.CreatePipelineLayout(&chPld);
    const wgpu::VertexAttribute attrs[2] = {
        {.format = wgpu::VertexFormat::Float32x4, .offset = 0, .shaderLocation = 0},
        {.format = wgpu::VertexFormat::Float32x3, .offset = 16, .shaderLocation = 1},
    };
    const wgpu::VertexBufferLayout vbl{
        .stepMode = wgpu::VertexStepMode::Vertex, .arrayStride = 28, .attributeCount = 2, .attributes = attrs};
    wgpu::DepthStencilState ds{.format = kChDs, .depthWriteEnabled = wgpu::OptionalBool::False};
    const wgpu::StencilFaceState idle{.compare = CF::Always, .failOp = SO::Keep, .depthFailOp = SO::Keep,
                                      .passOp = SO::Keep};
    if (!pass1) {
      // RS0: depth Less (ours Greater), no write; read 0x17, write 7; front face Greater, ref 1, pass Replace
      ds.depthCompare = CF::Greater;
      ds.stencilFront = {.compare = CF::Greater, .failOp = SO::Keep, .depthFailOp = SO::Keep, .passOp = SO::Replace};
      ds.stencilBack = idle;
      ds.stencilReadMask = 0x17;
      ds.stencilWriteMask = 0x07;
    } else {
      // RS1: depth GREATER (ours Less), no write; read 7, write 7; back face Less, ref 0, every op Keep
      ds.depthCompare = CF::Less;
      ds.stencilFront = idle;
      ds.stencilBack = {.compare = CF::Less, .failOp = SO::Keep, .depthFailOp = SO::Keep, .passOp = SO::Keep};
      ds.stencilReadMask = 0x07;
      ds.stencilWriteMask = 0x07;
    }
    // (MAX: colour src 1 + dst 0, alpha max(src, dst))
    const wgpu::BlendState maxA{.color = {.operation = BO::Add, .srcFactor = BF::One, .dstFactor = BF::Zero},
                                .alpha = {.operation = BO::Max, .srcFactor = BF::One, .dstFactor = BF::One}};
    const wgpu::ColorTargetState target = pass1 ? wgpu::ColorTargetState{.format = kChMask, .blend = &maxA}
                                                : wgpu::ColorTargetState{.format = kChMask,
                                                                         .writeMask = wgpu::ColorWriteMask::None};
    const wgpu::FragmentState fragment{
        .module = sChModule, .entryPoint = pass1 ? "fs_vol1" : "fs_vol0", .targetCount = 1, .targets = &target};
    const wgpu::RenderPipelineDescriptor desc{
        .label = "Remake stencil shadow volumes",
        .layout = pl,
        .vertex = {.module = sChModule, .entryPoint = pass1 ? "vs_vol1" : "vs_vol0", .bufferCount = 1,
                   .buffers = &vbl},
        .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList,
                      .frontFace = cw ? wgpu::FrontFace::CW : wgpu::FrontFace::CCW,
                      .cullMode = pass1 ? wgpu::CullMode::Front : wgpu::CullMode::Back},
        .depthStencil = &ds,
        .multisample = ms,
        .fragment = &fragment,
    };
    return dev.CreateRenderPipeline(&desc);
  }
  // ---- the G-buffer's vertices: the silhouette's marks and the fading shapes ----
  const wgpu::VertexAttribute attrs[7] = {
      {.format = wgpu::VertexFormat::Float32x3, .offset = 0, .shaderLocation = 0},
      {.format = wgpu::VertexFormat::Float32x3, .offset = 12, .shaderLocation = 1},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 24, .shaderLocation = 2},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 32, .shaderLocation = 3},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 40, .shaderLocation = 4},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 48, .shaderLocation = 5},
      {.format = wgpu::VertexFormat::Float32x4, .offset = 56, .shaderLocation = 6}, // (the tangent: the normal maps)
  };
  const wgpu::VertexBufferLayout vbl{
      .stepMode = wgpu::VertexStepMode::Vertex, .arrayStride = kVertFloats * 4, .attributeCount = 7, .attributes = attrs};
  if (v == kChSilMark || v == kChSilClear) {
    // (no depth attachment: the shader tests the G-buffer's depth itself; group 2 holds the marks' inputs)
    const wgpu::BindGroupLayout groups[3] = {sViewLayout, sTexLayout, sChSilLayout};
    const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 3, .bindGroupLayouts = groups};
    const auto pl = dev.CreatePipelineLayout(&pld);
    const wgpu::BlendState maxB{.color = {.operation = BO::Max, .srcFactor = BF::One, .dstFactor = BF::One},
                                .alpha = {.operation = BO::Max, .srcFactor = BF::One, .dstFactor = BF::One}};
    const wgpu::ColorTargetState target = v == kChSilMark ? wgpu::ColorTargetState{.format = kChMark, .blend = &maxB}
                                                          : wgpu::ColorTargetState{.format = kChMark};
    const wgpu::FragmentState fragment{.module = sChSilModule,
                                       .entryPoint = v == kChSilMark ? "fs_sil_mark" : "fs_sil_clear",
                                       .targetCount = 1,
                                       .targets = &target};
    const wgpu::RenderPipelineDescriptor desc{
        .label = "Remake silhouette marks",
        .layout = pl,
        .vertex = {.module = sChSilModule, .entryPoint = "vs_main", .bufferCount = 1, .buffers = &vbl},
        .primitive = tris,
        .multisample = ms,
        .fragment = &fragment,
    };
    return dev.CreateRenderPipeline(&desc);
  }
  if (v >= kChFadeOp && v < kChFadeRes) {
    // S4.1.5: classes 0 and 6 blend 0, scene depth Less (ours Greater) with write; the rest colour src-alpha over,
    // alpha One + One, Less (ours Greater) without write
    const bool blended = v >= kChFadeBl;
    const int cull = v - (blended ? kChFadeBl : kChFadeOp);
    const wgpu::BindGroupLayout groups[4] = {sFwdLayout, sViewLayout, sTexLayout, sChTapLayout};
    const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 4, .bindGroupLayouts = groups};
    const auto pl = dev.CreatePipelineLayout(&pld);
    const wgpu::BlendState add{
        .color = {.operation = BO::Add, .srcFactor = BF::SrcAlpha, .dstFactor = BF::OneMinusSrcAlpha},
        .alpha = {.operation = BO::Add, .srcFactor = BF::One, .dstFactor = BF::One}};
    const wgpu::ColorTargetState target{.format = kChFade, .blend = blended ? &add : nullptr};
    const wgpu::FragmentState fragment{
        .module = sChFadeModule, .entryPoint = "fs_fade", .targetCount = 1, .targets = &target};
    const wgpu::DepthStencilState ds{.format = kDepth,
                                     .depthWriteEnabled = blended ? wgpu::OptionalBool::False : wgpu::OptionalBool::True,
                                     .depthCompare = CF::Greater};
    const wgpu::RenderPipelineDescriptor desc{
        .label = "Remake model fade",
        .layout = pl,
        .vertex = {.module = sChFadeModule, .entryPoint = "vs_fwd", .bufferCount = 1, .buffers = &vbl},
        .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList,
                      .frontFace = wgpu::FrontFace::CW,
                      .cullMode = cull == 1   ? wgpu::CullMode::Front
                                  : cull == 2 ? wgpu::CullMode::Back
                                              : wgpu::CullMode::None},
        .depthStencil = &ds,
        .multisample = ms,
        .fragment = &fragment,
    };
    return dev.CreateRenderPipeline(&desc);
  }
  return {};
}
wpipe::Cache sChCache{"remake_chars", charsBuild};

// (render worker) the passes' own targets at the scene's size
struct CharsTargets {
  uint32_t w = 0, h = 0;
  wgpu::Texture ds, mask, mark, fill, fade, fadeDepth;
  wgpu::TextureView dsV, maskV, markV, fillV, fadeV, fadeDepthV;
};
CharsTargets sCT;
bool sSilFilled = false; // (render worker) this frame's silhouette fill drawn
bool charsTargets(const wgpu::Device& dev, uint32_t w, uint32_t h) {
  sTargetsUsed = true; // (room_deferred.cpp's release tick)
  if (sCT.w == w && sCT.h == h && sCT.fadeDepthV) {
    return true;
  }
  sCT = {};
  const auto make = [&](wgpu::Texture& t, wgpu::TextureView& tv, wgpu::TextureFormat f, bool sampled,
                        const char* label) {
    const wgpu::TextureDescriptor td{
        .label = label,
        .usage = wgpu::TextureUsage::RenderAttachment | (sampled ? wgpu::TextureUsage::TextureBinding
                                                                 : wgpu::TextureUsage::None),
        .size = {w, h, 1},
        .format = f,
    };
    t = dev.CreateTexture(&td);
    if (t) {
      tv = t.CreateView();
    }
    return bool(t);
  };
  if (!make(sCT.ds, sCT.dsV, kChDs, false, "Remake stencil shadow volumes") ||
      !make(sCT.mask, sCT.maskV, kChMask, true, "Remake stencil shadow mask") ||
      !make(sCT.mark, sCT.markV, kChMark, true, "Remake silhouette marks") ||
      !make(sCT.fill, sCT.fillV, kChFill, true, "Remake silhouette fill") ||
      !make(sCT.fade, sCT.fadeV, kChFade, true, "Remake model fade") ||
      !make(sCT.fadeDepth, sCT.fadeDepthV, kDepth, false, "Remake model fade depth")) {
    sCT = {};
    return false;
  }
  sCT.w = w;
  sCT.h = h;
  return true;
}

// the silhouette's counts read back (three in flight): the visible share for the game thread
struct SilRead {
  wgpu::Buffer buf;
  int stage = 0; // 0 free, 1 copied (mapped at the next apply), 2 mapping
  std::atomic<int> mapped{0};
};
SilRead sSilRead[3];
void silReadback(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd) {
  constexpr uint64_t bytes = kSilSlots * 2 * 4;
  for (SilRead& r : sSilRead) {
    if (r.stage == 1) {
      r.stage = 2;
      r.mapped = 0;
      SilRead* rp = &r;
      r.buf.MapAsync(wgpu::MapMode::Read, 0, bytes, wgpu::CallbackMode::AllowSpontaneous,
                     [rp](wgpu::MapAsyncStatus status, wgpu::StringView) {
                       rp->mapped = status == wgpu::MapAsyncStatus::Success ? 1 : 2;
                     });
    } else if (r.stage == 2 && r.mapped.load() != 0) {
      if (r.mapped.load() == 1) {
        const uint32_t* c = static_cast<const uint32_t*>(r.buf.GetConstMappedRange(0, bytes));
        if (c != nullptr) {
          uint32_t vis = 0, hid = 0;
          for (uint32_t s = 0; s < kSilSlots; s++) {
            vis = std::max(vis, c[2 * s]);
            hid = std::max(hid, c[2 * s + 1]);
          }
          sSilV.store(rchm::silVisibility(vis, hid));
        }
        r.buf.Unmap();
      }
      r.stage = 0;
    }
  }
  for (SilRead& r : sSilRead) {
    if (r.stage == 0) {
      if (!r.buf) {
        const wgpu::BufferDescriptor bd{.label = "Remake silhouette counts read",
                                        .usage = wgpu::BufferUsage::MapRead | wgpu::BufferUsage::CopyDst,
                                        .size = bytes};
        r.buf = ctx.device.CreateBuffer(&bd);
      }
      cmd.CopyBufferToBuffer(sSilCount, 0, r.buf, 0, bytes);
      r.stage = 1;
      break;
    }
  }
}

void charsBegin() { sSilFilled = false; }

wgpu::TextureView charsSilView(uint32_t w, uint32_t h) {
  return sSilFilled && sCT.w == w && sCT.h == h ? sCT.fillV : wgpu::TextureView();
}

// a bind group of the full-screen / volume layout: `srcV` at binding 5 (a stand-in while it is a target)
wgpu::BindGroup chGroup(const aurora::gfx::EncoderTaskContext& ctx, const Packet& p, const CharsFrame& cf,
                        const wgpu::TextureView& srcV, const wgpu::TextureView& zero) {
  const bool inst = cf.inst.size != 0;
  const wgpu::BindGroupEntry e[9] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p.view.offset, .size = sizeof(ViewU)},
      {.binding = 1, .buffer = ctx.uniformBuffer, .offset = cf.u.offset, .size = sizeof(CharsU)},
      {.binding = 2, .buffer = inst ? ctx.storageBuffer : sChDummy, .offset = inst ? cf.inst.offset : 0,
       .size = inst ? cf.inst.size : sizeof(SsGpu)},
      {.binding = 3, .textureView = sT.depthV},
      {.binding = 4, .textureView = sT.v[4]},
      {.binding = 5, .textureView = srcV ? srcV : zero},
      {.binding = 6, .textureView = sT.v[2]},
      rstap::groupEntry(7, ctx.device, sChVolTap),
      rstap::groupEntry(8, ctx.device, sChSilTap),
  };
  const wgpu::BindGroupDescriptor gd{.layout = sChLayout, .entryCount = 9, .entries = e};
  return ctx.device.CreateBindGroup(&gd);
}

// a draw's maps as the G-buffer binds them
wgpu::BindGroup chTexGroup(const aurora::gfx::EncoderTaskContext& ctx, const Draw& d, const wgpu::BindGroupLayout& lay,
                           const wgpu::TextureView& dummy, const wgpu::TextureView& white) {
  wgpu::BindGroupEntry te[10]; // (a0, d0, m0, p0, the normal map: room_deferred.cpp mapsEntries)
  mapsEntries(ctx.device, d, dummy, white, te);
  const wgpu::BindGroupDescriptor tgd{.layout = lay, .entryCount = 10, .entries = te};
  return ctx.device.CreateBindGroup(&tgd);
}
// a draw's vertices and indices bound (false: its mesh isn't uploaded)
bool chBindMesh(const wgpu::RenderPassEncoder& pass, const Draw& d) {
  auto mi = sMeshes.find(d.mesh);
  auto ai = sTexs.find(d.a0);
  if (mi == sMeshes.end() || ai == sTexs.end() || !ai->second.view) {
    texMissDraw(); // (room_deferred.cpp: the texture check)
    return false;
  }
  if (d.dynSize != 0) {
    pass.SetVertexBuffer(0, sDyn, d.dynOff, d.dynSize);
  } else {
    pass.SetVertexBuffer(0, mi->second.vb, 0, mi->second.vb.GetSize());
  }
  pass.SetIndexBuffer(mi->second.ib, wgpu::IndexFormat::Uint32, 0, mi->second.ib.GetSize());
  return true;
}

// (render worker, in the apply, after the light and its light decals) the stencil shadows (B.5) onto the lit frame,
// then the silhouette's marks and its fill's alpha (A.4)
void charsAfterLightRun(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                        const wgpu::TextureView& hdr, const std::shared_ptr<Packet>& p) {
  if (!p || !p->chars || p->view.size == 0 || p->items.size == 0 || !sT.depthV || sT.w != p->w || sT.h != p->h) {
    return;
  }
  const CharsFrame& cf = *p->chars;
  const uint32_t nSs = cf.ssCount[0] + cf.ssCount[1] + cf.ssCount[2];
  if (nSs == 0 && cf.silDraws.empty()) {
    return;
  }
  if (!charsTargets(ctx.device, p->w, p->h)) {
    return;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = charsLayout();
  wgpu::RenderPipeline pl[kChVariants];
  for (int v : {int(kChCopy), int(kChRecv), int(kChVol0), int(kChVol0) + 1, int(kChVol1), int(kChVol1) + 1,
                int(kChSsComp), int(kChSilMark), int(kChSilClear), int(kChSilFill)}) {
    pl[v] = sChCache.get(dc, v);
  }
  wgpu::BindGroupLayout chLay, silLay, viewLayout, texLayout;
  wgpu::TextureView zero, dummy, white;
  {
    std::lock_guard lock{sGpuMutex};
    chLay = sChLayout;
    silLay = sChSilLayout;
    viewLayout = sViewLayout;
    texLayout = sTexLayout;
    zero = sZero4V;
    dummy = sDummyD0;
    white = sWhite;
  }
  if (!chLay || !silLay || !zero || !viewLayout || !texLayout) {
    return;
  }
  const float* vp = p->viewport;
  const float d0 = std::clamp(p->depthRange[0], 0.0f, 1.0f), d1 = std::clamp(p->depthRange[1], 0.0f, 1.0f);
  // ---- the stencil shadows: the mask cleared 0, the depth and stencil from the G-buffer, ellipse, circle, rounded
  // box each pass 0 then pass 1; then the mask onto the lit frame ----
  const int volOff = cf.ccw ? 0 : 1;
  if (nSs > 0 && pl[kChCopy] && pl[kChRecv] && pl[kChVol0 + volOff] && pl[kChVol1 + volOff] && pl[kChSsComp]) {
    const auto group = chGroup(ctx, *p, cf, {}, zero);
    const wgpu::RenderPassColorAttachment ca{
        .view = sCT.maskV, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
    const wgpu::RenderPassDepthStencilAttachment da{.view = sCT.dsV,
                                                    .depthLoadOp = wgpu::LoadOp::Clear,
                                                    .depthStoreOp = wgpu::StoreOp::Discard,
                                                    .depthClearValue = 0.0f,
                                                    .stencilLoadOp = wgpu::LoadOp::Clear,
                                                    .stencilStoreOp = wgpu::StoreOp::Discard,
                                                    .stencilClearValue = 0};
    rstap::before(cmd, sChVolTap); // (the check's tap: fs_vol1 writes it)
    const wgpu::RenderPassDescriptor rp{.label = "Remake stencil shadow",
                                        .colorAttachmentCount = 1,
                                        .colorAttachments = &ca,
                                        .depthStencilAttachment = &da};
    const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
    pass.SetBindGroup(0, group, 0, nullptr);
    pass.SetPipeline(pl[kChCopy]);
    pass.Draw(3);
    pass.SetPipeline(pl[kChRecv]);
    pass.SetStencilReference(0x10);
    pass.Draw(3);
    pass.SetViewport(vp[0], vp[1], std::max(vp[2], 1.0f), std::max(vp[3], 1.0f), d0, d1);
    pass.SetVertexBuffer(0, sChCubeVb, 0, sChCubeVb.GetSize());
    pass.SetIndexBuffer(sChCubeIb, wgpu::IndexFormat::Uint32, 0, sChCubeIb.GetSize());
    for (int k = 0; k < 3; k++) {
      if (cf.ssCount[k] == 0) {
        continue;
      }
      pass.SetPipeline(pl[kChVol0 + volOff]);
      pass.SetStencilReference(1);
      pass.DrawIndexed(108, cf.ssCount[k], 0, 0, cf.ssFirst[k]);
      pass.SetPipeline(pl[kChVol1 + volOff]);
      pass.SetStencilReference(0);
      pass.DrawIndexed(108, cf.ssCount[k], 0, 0, cf.ssFirst[k]);
    }
    pass.End();
    const auto cgroup = chGroup(ctx, *p, cf, sCT.maskV, zero);
    const wgpu::RenderPassColorAttachment ha{
        .view = hdr, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
    const wgpu::RenderPassDescriptor hrp{
        .label = "Remake stencil shadow composite", .colorAttachmentCount = 1, .colorAttachments = &ha};
    const wgpu::RenderPassEncoder hpass = cmd.BeginRenderPass(&hrp);
    hpass.SetPipeline(pl[kChSsComp]);
    hpass.SetBindGroup(0, cgroup, 0, nullptr);
    hpass.Draw(3);
    hpass.End();
    static int told = 0;
    if (told < 3) {
      told++;
      DLOG("stencil shadow: %u ellipse, %u circle, %u rounded box casters", cf.ssCount[0], cf.ssCount[1],
           cf.ssCount[2]);
    }
  }
  // ---- the silhouette: every player and partner shape's marks, then its clears; the counts read back; the fill ----
  if (!cf.silDraws.empty() && pl[kChSilMark] && pl[kChSilClear] && pl[kChSilFill]) {
    cmd.ClearBuffer(sSilCount, 0, kSilSlots * 2 * 4);
    const wgpu::BindGroupEntry ve[2] = {
        {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->view.offset, .size = sizeof(ViewU)},
        {.binding = 1, .buffer = ctx.storageBuffer, .offset = p->items.offset, .size = p->items.size},
    };
    const wgpu::BindGroupDescriptor vgd{.layout = viewLayout, .entryCount = 2, .entries = ve};
    const auto viewGroup = ctx.device.CreateBindGroup(&vgd);
    const wgpu::BindGroupEntry se[3] = {
        {.binding = 10, .textureView = sT.depthV},
        {.binding = 11, .textureView = sT.v[4]},
        {.binding = 12, .buffer = sSilCount, .offset = 0, .size = kSilSlots * 2 * 4},
    };
    const wgpu::BindGroupDescriptor sgd{.layout = silLay, .entryCount = 3, .entries = se};
    const auto silGroup = ctx.device.CreateBindGroup(&sgd);
    const wgpu::RenderPassColorAttachment ma{
        .view = sCT.markV, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
    const wgpu::RenderPassDescriptor mrp{
        .label = "Remake silhouette marks", .colorAttachmentCount = 1, .colorAttachments = &ma};
    const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&mrp);
    pass.SetViewport(vp[0], vp[1], std::max(vp[2], 1.0f), std::max(vp[3], 1.0f), d0, d1);
    pass.SetBindGroup(0, viewGroup, 0, nullptr);
    pass.SetBindGroup(2, silGroup, 0, nullptr);
    std::vector<wgpu::BindGroup> tex(cf.silDraws.size());
    for (int phase = 0; phase < 2; phase++) {
      pass.SetPipeline(pl[phase == 0 ? kChSilMark : kChSilClear]);
      for (size_t j = 0; j < cf.silDraws.size(); j++) {
        const uint32_t i = cf.silDraws[j];
        const Draw& d = p->draws[i];
        if (!chBindMesh(pass, d)) {
          continue;
        }
        if (!tex[j]) {
          tex[j] = chTexGroup(ctx, d, texLayout, dummy, white);
        }
        pass.SetBindGroup(1, tex[j], 0, nullptr);
        auto mi = sMeshes.find(d.mesh);
        pass.DrawIndexed(mi->second.ni, 1, 0, 0, i);
      }
    }
    pass.End();
    silReadback(ctx, cmd);
    if (cf.silAlpha > 1.0f / 2048.0f) {
      const auto fgroup = chGroup(ctx, *p, cf, sCT.markV, zero);
      const wgpu::RenderPassColorAttachment fa{
          .view = sCT.fillV, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
      rstap::before(cmd, sChSilTap); // (the check's tap: fs_sil_fill writes it)
      const wgpu::RenderPassDescriptor frp{
          .label = "Remake silhouette fill", .colorAttachmentCount = 1, .colorAttachments = &fa};
      const wgpu::RenderPassEncoder fpass = cmd.BeginRenderPass(&frp);
      fpass.SetViewport(vp[0], vp[1], std::max(vp[2], 1.0f), std::max(vp[3], 1.0f), 0.0f, 1.0f);
      fpass.SetPipeline(pl[kChSilFill]);
      fpass.SetBindGroup(0, fgroup, 0, nullptr);
      fpass.Draw(3);
      fpass.End();
      sSilFilled = true;
    }
  }
}

// (render worker, in the apply, after the forward translucents) the model fade (S4.1.5): the fading shapes whole into
// the float target over a copy of the scene's depth, then cross-faded over the lit frame (target 1 left alone)
void charsAfterForwardRun(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                          const wgpu::TextureView& hdr, const wgpu::TextureView& sceneDepth,
                          const std::shared_ptr<Packet>& p, const wgpu::BindGroupEntry* frame, size_t frameCount) {
  if (!p || !p->chars || (p->chars->fadeOpaque.empty() && p->chars->fadeBlend.empty()) || p->view.size == 0 ||
      p->items.size == 0 || !sT.depthV || sT.w != p->w || sT.h != p->h) {
    return;
  }
  const CharsFrame& cf = *p->chars;
  if (!charsTargets(ctx.device, p->w, p->h)) {
    return;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = charsLayout();
  wgpu::RenderPipeline pl[kChVariants];
  for (int v = kChFadeOp; v <= kChFadeRes; v++) {
    pl[v] = sChCache.get(dc, v);
  }
  aurora::gfx::DrawContext ddc{};
  ddc.layout = fwdDepthLayoutRt();
  const auto depthPipe = sFwdDepthCache.get(ddc);
  wgpu::BindGroupLayout chLay, viewLayout, texLayout, fwdLay, depthLay, tapLay;
  wgpu::TextureView zero, dummy, white;
  {
    std::lock_guard lock{sGpuMutex};
    chLay = sChLayout;
    tapLay = sChTapLayout;
    viewLayout = sViewLayout;
    texLayout = sTexLayout;
    fwdLay = sFwdLayout;
    depthLay = sFwdDepthLayout;
    zero = sZero4V;
    dummy = sDummyD0;
    white = sWhite;
  }
  if (!depthPipe || !pl[kChFadeRes] || !chLay || !viewLayout || !texLayout || !fwdLay || !depthLay || !zero ||
      !tapLay) {
    return;
  }
  {
    // (the scene's depth: the fading shapes test against it and write theirs into it, S4.1.7)
    const wgpu::BindGroupEntry de{.binding = 7, .textureView = sceneDepth};
    const wgpu::BindGroupDescriptor dgd{.layout = depthLay, .entryCount = 1, .entries = &de};
    const auto dgroup = ctx.device.CreateBindGroup(&dgd);
    const wgpu::RenderPassDepthStencilAttachment da{.view = sCT.fadeDepthV,
                                                    .depthLoadOp = wgpu::LoadOp::Clear,
                                                    .depthStoreOp = wgpu::StoreOp::Store,
                                                    .depthClearValue = 0.0f};
    const wgpu::RenderPassDescriptor rp{
        .label = "Remake model fade depth", .colorAttachmentCount = 0, .depthStencilAttachment = &da};
    const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
    pass.SetPipeline(depthPipe);
    pass.SetBindGroup(0, dgroup, 0, nullptr);
    pass.Draw(3);
    pass.End();
  }
  wgpu::BindGroupEntry fe[18];
  size_t n = 0;
  for (size_t i = 0; i < frameCount && n < 16; i++) {
    if (frame[i].binding <= 1 || (frame[i].binding >= 8 && frame[i].binding <= 18) ||
        frame[i].binding == 25 || frame[i].binding == rlmp::kBindLamps) {
      fe[n++] = frame[i];
    }
  }
  fe[n++] = {.binding = 20, .buffer = sChFwdTap, .offset = 0, .size = kFwdTapBytes}; // (not the forward check's)
  fe[n++] = {.binding = 28, .textureView = white}; // (the forward layout's leaf layers: none here, g 1)
  const wgpu::BindGroupDescriptor fgd{.layout = fwdLay, .entryCount = n, .entries = fe};
  const auto frameGroup = ctx.device.CreateBindGroup(&fgd);
  const wgpu::BindGroupEntry ve[2] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->view.offset, .size = sizeof(ViewU)},
      {.binding = 1, .buffer = ctx.storageBuffer, .offset = p->items.offset, .size = p->items.size},
  };
  const wgpu::BindGroupDescriptor vgd{.layout = viewLayout, .entryCount = 2, .entries = ve};
  const auto viewGroup = ctx.device.CreateBindGroup(&vgd);
  const wgpu::RenderPassColorAttachment ca{
      .view = sCT.fadeV, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
  const wgpu::RenderPassDepthStencilAttachment da{
      .view = sCT.fadeDepthV, .depthLoadOp = wgpu::LoadOp::Load, .depthStoreOp = wgpu::StoreOp::Store};
  const wgpu::BindGroupEntry tpe = rstap::groupEntry(0, ctx.device, sChFadeTap);
  const wgpu::BindGroupDescriptor tpgd{.layout = tapLay, .entryCount = 1, .entries = &tpe};
  const auto tapGroup = ctx.device.CreateBindGroup(&tpgd);
  rstap::before(cmd, sChFadeTap); // (the check's tap: fs_fade writes it)
  const wgpu::RenderPassDescriptor rp{
      .label = "Remake model fade", .colorAttachmentCount = 1, .colorAttachments = &ca, .depthStencilAttachment = &da};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetViewport(p->viewport[0], p->viewport[1], std::max(p->viewport[2], 1.0f), std::max(p->viewport[3], 1.0f),
                   std::clamp(p->depthRange[0], 0.0f, 1.0f), std::clamp(p->depthRange[1], 0.0f, 1.0f));
  pass.SetBindGroup(0, frameGroup, 0, nullptr);
  pass.SetBindGroup(1, viewGroup, 0, nullptr);
  pass.SetBindGroup(3, tapGroup, 0, nullptr);
  int bound = -1;
  uint32_t drawn = 0;
  for (int pick = 0; pick < 2; pick++) {
    for (const uint32_t i : pick == 0 ? cf.fadeOpaque : cf.fadeBlend) {
      const Draw& d = p->draws[i];
      const int v = (pick == 0 ? kChFadeOp : kChFadeBl) + std::clamp(d.cull, 0, 2);
      if (!pl[v] || !chBindMesh(pass, d)) {
        continue;
      }
      if (v != bound) {
        pass.SetPipeline(pl[v]);
        bound = v;
      }
      pass.SetBindGroup(2, chTexGroup(ctx, d, texLayout, dummy, white), 0, nullptr);
      auto mi = sMeshes.find(d.mesh);
      pass.DrawIndexed(mi->second.ni, 1, 0, 0, i);
      drawn++;
    }
  }
  pass.End();
  if (drawn == 0) {
    return; // (S4.1.5 4: nothing resolved when no fading shape drew)
  }
  const auto rgroup = chGroup(ctx, *p, cf, sCT.fadeV, zero);
  const wgpu::RenderPassColorAttachment ha{
      .view = hdr, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
  const wgpu::RenderPassDescriptor hrp{.label = "Remake model fade resolve", .colorAttachmentCount = 1, .colorAttachments = &ha};
  const wgpu::RenderPassEncoder hpass = cmd.BeginRenderPass(&hrp);
  hpass.SetPipeline(pl[kChFadeRes]);
  hpass.SetBindGroup(0, rgroup, 0, nullptr);
  hpass.Draw(3);
  hpass.End();
}

// (render worker, in the apply) the passes, then the check's taps once a frame (a frame they didn't draw: idle)
void charsAfterLight(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                     const wgpu::TextureView& hdr, const std::shared_ptr<Packet>& p) {
  charsAfterLightRun(ctx, cmd, hdr, p);
  rstap::after(cmd, sChVolTap, checkChVol);
  rstap::after(cmd, sChSilTap, checkChSil);
}
void charsAfterForward(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                       const wgpu::TextureView& hdr, const wgpu::TextureView& sceneDepth,
                       const std::shared_ptr<Packet>& p, const wgpu::BindGroupEntry* frame, size_t frameCount) {
  charsAfterForwardRun(ctx, cmd, hdr, sceneDepth, p, frame, frameCount);
  rstap::after(cmd, sChFadeTap, checkChFade);
}
