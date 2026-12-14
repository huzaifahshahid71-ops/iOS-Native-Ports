// The remake look's coatings (port/include/port/room_coating.h): the remake's DeferredCoating pass.
//
// Per the remake: after the light pass, the reflections and the post-lighting decals, every element whose material
// user data names the aniso coating program is drawn again over the lit frame, opaque, depth Equal against its own
// surface, nearest first, and its pixels take a specular-only anisotropic shade (no diffuse, AO, fog or exposure
// term of its own): the sun's aniso GGX lobe x DirectSpecularIntensity, the metal IBL cube along the bent normal's
// dominant direction, an isotropic twin of both mixed in by the data map's w, a fake view that tilts near head-on views
// toward grazing, the streaks' spin over time (ChangeIntensity) and the sweep highlight (param_0f, 0 in every shipped
// material). The rainbow comes from the coated material's own albedo; the rainbow LUT the pass binds is never read,
// so it isn't here. The formulas are port/include/port/remake_coat_math.h's, mirrored line for line below.
//
// Ours: the coated surfaces are the G-buffer's own draws (room_deferred.cpp offers them, their meshes, maps and items
// as the G-buffer drew them), drawn here into the HDR frame after the light decals and before the forward
// translucents. The depth Equal is done in the shader against the G-buffer's depth (the light pass's own agreement
// with the scene's depth too), so a pixel the light pass didn't take over (the scene in front) keeps the scene's.
// The vertex tangent is the mesh's own (_t0, posed as its normal) where the mesh has one; a mesh without one takes
// the uv0 frame from the screen derivatives in its place.
//
// Not drawn here, by how they map onto ours:
// - the remake's character image renders (its combineAlbedo cores: the front reflection image each character carries,
//   the slit, bellows and dot textures of the party change, the roll and the slit effect): our paper characters are
//   the GameCube's own models and their slit, roll and party-change looks the GameCube's own animations, and no
//   surface of ours samples a front reflection image (the reflections trace the scene itself). The lit image's
//   formula, its fast sRGB encode and the cores' mapping are in remake_coat_math.h for when one does;
// - the soap-film bubbles (the remake's AuroraFilm pass, bubble_blower materials, on in two rooms only): their
//   billboard, wobble, aurora uv, colour noise and combine are in remake_coat_math.h; the bubble keeps its aurora
//   sheet draw meanwhile.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "room_coating_pass.h"

#include "port/remake_coat_math.h"
#include "port/remake_names.h"
#include "port/room_deferred.h"
#include "port/worker_pipelines.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <numeric>
#include <string>

#define CLOG(...) (std::printf("[rmcoat] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

namespace rcoat {
namespace {

bool envOffK(const char* k) {
  const char* v = std::getenv(k);
  return v != nullptr && v[0] == '0';
}

// a BFRES reader over the player's file (little-endian; out of range reads 0)
struct Rd {
  const uint8_t* d;
  size_t n;
  bool ok(uint64_t o, size_t len) const { return o + len <= n && o + len >= o; }
  uint8_t u8(uint64_t o) const { return ok(o, 1) ? d[o] : 0; }
  uint16_t u16(uint64_t o) const { return ok(o, 2) ? uint16_t(d[o] | d[o + 1] << 8) : 0; }
  uint32_t u32(uint64_t o) const {
    return ok(o, 4) ? uint32_t(d[o]) | uint32_t(d[o + 1]) << 8 | uint32_t(d[o + 2]) << 16 | uint32_t(d[o + 3]) << 24 : 0;
  }
  uint64_t u64(uint64_t o) const { return uint64_t(u32(o)) | uint64_t(u32(o + 4)) << 32; }
  float f32(uint64_t o) const {
    const uint32_t v = u32(o);
    float f;
    std::memcpy(&f, &v, 4);
    return f;
  }
  std::string str(uint64_t o) const {
    if (o == 0 || !ok(o, 2)) {
      return {};
    }
    const uint16_t len = u16(o);
    return ok(o + 2, len) ? std::string(reinterpret_cast<const char*>(d + o + 2), len) : std::string();
  }
};

std::mutex sTimeMutex;
float sTime = 0.0f;

} // namespace

bool on() {
  static const bool off = envOffK("TTYD_REMAKE_COAT");
  return !off && rdef::on();
}

void setTime(float seconds) {
  std::lock_guard lock{sTimeMutex};
  sTime = seconds;
}
float timeNow() {
  std::lock_guard lock{sTimeMutex};
  return sTime;
}

// FMAT: the user data (0x40 each: name @0, data @8, count u32 @0x10, type u8 @0x14: 0 int, 1 float, 2 string) at
// +0x68, its count u16 at +0xA6; the shader assign at +0x20 (its options: values @0x30, keys' dictionary @0x38,
// count u16 @0x46); the shader parameters (0x20 each: name @8, value offset u16 @0x12) at +0x50, their values at
// +0x60, the count u16 at +0x9E
Params readMaterial(const uint8_t* data, size_t size, uint64_t o, const char* const* tex, int nTex) {
  const Rd r{data, size};
  Params c;
  const uint64_t ua = r.u64(o + 0x68);
  const int nUd = r.u16(o + 0xA6);
  auto num = [&](uint64_t e) {
    const uint64_t dp = r.u64(e + 8);
    return r.u8(e + 0x14) == 1 ? r.f32(dp) : float(int32_t(r.u32(dp)));
  };
  for (int k = 0; ua != 0 && k < nUd && k < 64; k++) {
    const uint64_t e = ua + uint64_t(k) * 0x40;
    const std::string key = r.str(r.u64(e));
    const uint8_t type = r.u8(e + 0x14);
    const bool isNum = (type == 0 || type == 1) && r.u32(e + 0x10) >= 1;
    if (rtNameEq("#he85452a79019d26e", key.c_str()) && (type == 2 || type == 3) && r.u32(e + 0x10) >= 1) {
      // (the coating's program: "lighting/<value>_coating"; only the aniso one draws: the reflection ones aren't
      // this pass's)
      const std::string v = r.str(r.u64(r.u64(e + 8)));
      c.on = rtNameEq("#hbab5f0cd4be7cc7f", v.c_str()) != 0;
      c.refPlane = rtNameEq("#h3bada06e210a1f71", v.c_str()) != 0;
      // (its other strings: "DM=<the detail map>")
      for (uint32_t j = 1; c.refPlane && j < r.u32(e + 0x10) && j < 8; j++) {
        const std::string w = r.str(r.u64(r.u64(e + 8) + 8 * uint64_t(j)));
        if (w.size() > 3 && w.compare(0, 3, "DM=") == 0) {
          std::snprintf(c.dm, sizeof c.dm, "%s", w.c_str() + 3);
        }
      }
    } else if (!isNum) {
      continue;
    } else if (rtNameEq("#he7e0efc4d5897dc2", key.c_str())) {
      c.loopTime = num(e);
    } else if (rtNameEq("#h31158f1c1724b296", key.c_str())) {
      c.highLightTime = num(e);
    } else if (rtNameEq("#h79e68df347d35396", key.c_str())) {
      c.startAngle = num(e);
    } else if (rtNameEq("#hdb0f7626dc15f449", key.c_str())) {
      c.endAngle = num(e);
    } else if (rtNameEq("#h318e6e1c17a8c1c2", key.c_str())) {
      c.changeIntensity = num(e);
    } else if (rtNameEq("#h293d4d1ef8f777da", key.c_str())) {
      c.dsi = num(e);
    } else if (rtNameEq("#hcc66e1bd30e1b692", key.c_str())) {
      c.fakeView = num(e);
    }
  }
  if (!c.on) {
    return c;
  }
  // the edge-area option
  if (const uint64_t sa = r.u64(o + 0x20); sa != 0) {
    const uint64_t dict = r.u64(sa + 0x38), vals = r.u64(sa + 0x30);
    const uint32_t cnt = std::min<uint32_t>(dict != 0 ? r.u32(dict + 4) : 0, 256);
    for (uint32_t i = 0; i < cnt && i < r.u16(sa + 0x46); i++) {
      const std::string k = r.str(r.u64(dict + 8 + 16 * uint64_t(i + 1) + 8));
      if (rtNameEq("#h25f054ccbc96bbe4", k.c_str())) {
        c.edgeArea = r.str(r.u64(vals + 8 * uint64_t(i))) == "1";
      }
    }
  }
  // param_0f: the sweep's strength
  const uint64_t pa = r.u64(o + 0x50), pv = r.u64(o + 0x60);
  for (int k = 0; k < r.u16(o + 0x9E) && k < 256; k++) {
    const uint64_t e = pa + uint64_t(k) * 0x20;
    if (rtNameEq("#h5c27f555f2b25df9", r.str(r.u64(e + 8)).c_str())) {
      c.param0f = r.f32(pv + r.u16(e + 0x12));
    }
  }
  // the tangent map: the material's "_TM" texture (BC5, its x and y)
  for (int k = 0; k < nTex; k++) {
    const char* t = tex[k];
    const size_t l = t != nullptr ? std::strlen(t) : 0;
    if (l >= 3 && std::strcmp(t + l - 3, "_TM") == 0) {
      c.tmSlot = k;
      break;
    }
  }
  static std::atomic<int> told{0};
  if (told.fetch_add(1) < 24) {
    CLOG("coating: material %s (spin %.2f, sun %.2f, fake view %.2f, loop %.2f + %.2f, sweep %.2f%s%s)",
         r.str(r.u64(o + 8)).c_str(), c.changeIntensity, c.dsi, c.fakeView, c.loopTime, c.highLightTime, c.param0f,
         c.tmSlot >= 0 ? ", tangent map" : "", c.edgeArea ? ", edge area" : "");
  }
  return c;
}

// ------------------------------------------------------------------------------------------ the records ---
// a record (three vec4s): (StartAngle, EndAngle, DirectSpecularIntensity, FakeViewIntensity); (LoopTime,
// ChangeIntensity, HighLightTime, param_0f); (a tangent map, the edge area, 0, the time in seconds)
uint32_t add(Part& p, uint32_t draw, float viewZ, const Params& c, bool hasTangentMap) {
  if (!c.on || p.draws.size() >= 4096) {
    return 0;
  }
  p.draws.push_back(draw);
  p.z.push_back(viewZ);
  const float rec[kRecFloats] = {c.startAngle, c.endAngle,      c.dsi,         c.fakeView,
                                 c.loopTime,   c.changeIntensity, c.highLightTime, c.param0f,
                                 hasTangentMap ? 1.0f : 0.0f, c.edgeArea ? 1.0f : 0.0f, 0.0f, timeNow()};
  p.recs.insert(p.recs.end(), rec, rec + kRecFloats);
  return uint32_t(p.draws.size());
}

void finish(Part& p) {
  const float t = timeNow(); // (this frame's: set before the deferred path's frame)
  for (size_t i = 0; i < p.draws.size(); i++) {
    p.recs[i * kRecFloats + 11] = t;
  }
  p.order.resize(p.draws.size());
  std::iota(p.order.begin(), p.order.end(), 0u);
  // (nearest first: the view's z descending)
  std::stable_sort(p.order.begin(), p.order.end(), [&](uint32_t a, uint32_t b) { return p.z[a] > p.z[b]; });
  p.buf = {};
  if (!p.recs.empty()) {
    p.buf = aurora::gfx::push_storage(reinterpret_cast<const uint8_t*>(p.recs.data()), p.recs.size() * sizeof(float));
  }
  static bool told = false;
  if (!told && !p.draws.empty()) {
    told = true;
    CLOG("coatings: %zu coated surfaces this frame (the aniso coating over their lit pixels)", p.draws.size());
  }
}

// --------------------------------------------------------------------------------------- the render side ---
namespace {

// after the light pass's WGSL (its group 0: lu at 1, gdepth 6, sdepth 7, lin 15, mcube 17; cube_dir, room_dir, dfg)
constexpr const char* kCoatWgsl = R"(
struct CView {
  proj: mat4x4f,
  misc: vec4f,
};
struct CItem {
  mv0: vec4f, mv1: vec4f, mv2: vec4f,
  nm0: vec4f, nm1: vec4f, nm2: vec4f,
  srt0: vec4f, srt1: vec4f,
  p1v: vec4f,
  edge: vec4f,
  misc: vec4f,
  flags: vec4u,
  nmap0: vec4f, nmap1: vec4f, // (the normal map's UV: room_deferred.cpp GpuItem)
};
struct CRec {
  r0: vec4f,
  r1: vec4f,
  r2: vec4f,
};
@group(1) @binding(0) var<uniform> cview: CView;
@group(1) @binding(1) var<storage, read> citems: array<CItem>;
@group(1) @binding(2) var<storage, read> crecs: array<CRec>;
// (the check's tap: the count claimed, then 32 vec4s a fragment)
struct CoatTap {
  n: atomic<u32>,
  pad0: u32, pad1: u32, pad2: u32,
  v: array<vec4f>,
};
@group(1) @binding(3) var<storage, read_write> ctap: CoatTap;
@group(2) @binding(0) var ca0_t: texture_2d<f32>;
@group(2) @binding(1) var ca0_s: sampler;
@group(2) @binding(2) var cd0_t: texture_2d<f32>;
@group(2) @binding(3) var cd0_s: sampler;
@group(2) @binding(4) var ctm_t: texture_2d<f32>;
@group(2) @binding(5) var ctm_s: sampler;

struct CVIn {
  @location(0) pos: vec3f,
  @location(1) nrm: vec3f,
  @location(2) uv0: vec2f,
  @location(3) uv1: vec2f,
  @location(4) uv2: vec2f,
  @location(5) uv3: vec2f,
  @location(6) tan: vec4f,
  @builtin(instance_index) inst: u32,
};
struct CVOut {
  @builtin(position) clip: vec4f,
  @location(0) n: vec3f,
  @location(1) uv0: vec2f,
  @location(2) uv1: vec2f,
  @location(3) uv2: vec2f,
  @location(4) uv3: vec2f,
  @location(5) @interpolate(flat) inst: u32,
  @location(6) vp: vec3f,
  @location(7) t: vec4f,
};

// (the G-buffer's vertex stage, as written there: the same position, so its depth is the G-buffer's)
@vertex
fn vs_coat(in: CVIn) -> CVOut {
  let it = citems[in.inst];
  let p = vec4f(in.pos, 1.0);
  let v = vec3f(dot(it.mv0, p), dot(it.mv1, p), dot(it.mv2, p));
  var o: CVOut;
  o.clip = vec4f(v, 1.0) * cview.proj;
  o.n = vec3f(dot(it.nm0.xyz, in.nrm), dot(it.nm1.xyz, in.nrm), dot(it.nm2.xyz, in.nrm));
  o.uv0 = in.uv0;
  o.uv1 = in.uv1;
  o.uv2 = in.uv2;
  o.uv3 = in.uv3;
  o.inst = in.inst;
  o.vp = v;
  // (the tangent by the model-view's own 3x3, no inverse transpose; w passed on; 0 when the mesh has none)
  o.t = vec4f(dot(it.mv0.xyz, in.tan.xyz), dot(it.mv1.xyz, in.tan.xyz), dot(it.mv2.xyz, in.tan.xyz), in.tan.w);
  return o;
}

const CO_PI = 3.14159265;

// the program's acos: sqrt(1 - |x|) (1.5707288 + |x| (-0.2121144 + |x| (-0.0187293))), mirrored by pi below 0
fn co_acos(x: f32) -> f32 {
  let ax = min(abs(x), 1.0);
  let r = sqrt(1.0 - ax) * (1.5707288 + ax * (-0.2121144 + ax * -0.0187293));
  return select(r, CO_PI - r, x < 0.0);
}
// v turned about the unit axis k by a radians
fn co_rot(v: vec3f, k: vec3f, a: f32) -> vec3f {
  let c = cos(a);
  let s = sin(a);
  return v * c + cross(k, v) * s + k * (dot(k, v) * (1.0 - c));
}
// Schlick, f90 = sat(25 F0.g) for every channel
fn co_fresnel(f0: vec3f, vh: f32) -> vec3f {
  let f90 = clamp(25.0 * f0.g, 0.0, 1.0);
  return f0 + (vec3f(f90) - f0) * pow(clamp(1.0 - vh, 0.0, 1.0), 5.0);
}
// the aniso GGX lobe's F D Vis (Filament's: D = a2 w2^2 / pi, the anisotropic Smith Vis saturated)
fn co_aniso(n: vec3f, t: vec3f, b: vec3f, vf: vec3f, l: vec3f, f0: vec3f, at: f32, ab: f32) -> vec3f {
  let h = normalize(vf + l);
  let a2 = at * ab;
  let q = vec3f(ab * dot(h, t), at * dot(h, b), a2 * dot(n, h));
  let w2 = a2 / max(dot(q, q), 1e-20);
  let d = a2 * w2 * w2 / CO_PI;
  let nl = clamp(dot(n, l), 0.0, 1.0) + 1e-5;
  let nv = clamp(abs(dot(n, vf)), 0.0, 1.0) + 1e-5;
  let lv = length(vec3f(at * dot(vf, t), ab * dot(vf, b), nv));
  let ll = length(vec3f(at * dot(l, t), ab * dot(l, b), nl));
  let vis = clamp(0.5 / (nl * lv + nv * ll), 0.0, 1.0);
  return co_fresnel(f0, dot(vf, h)) * (d * vis);
}
// the isotropic lobe's F D Vis
fn co_iso(n: vec3f, vf: vec3f, l: vec3f, f0: vec3f, al: f32) -> vec3f {
  let h = normalize(vf + l);
  let nh = dot(n, h);
  let a2 = al * al;
  let den = nh * nh * (a2 - 1.0) + 1.0;
  let d = a2 / (CO_PI * den * den);
  let nl = clamp(dot(n, l), 0.0, 1.0) + 1e-5;
  let nv = clamp(abs(dot(n, vf)), 0.0, 1.0) + 1e-5;
  let vis = 0.5 / (nv * (al + nl * (1.0 - al)) + nl * (al + nv * (1.0 - al)));
  return co_fresnel(f0, dot(vf, h)) * (d * vis);
}
// reflect(-Vf, N), or -Vf if Vf.N <= 0; the dominant direction mix(N, R, (1 - r^2)(sqrt(1 - r^2) + r^2)) (a direction:
// not normalised)
fn co_dom(nn: vec3f, vf: vec3f, r: f32) -> vec3f {
  let rr = select(reflect(-vf, nn), -vf, dot(vf, nn) <= 0.0);
  let r2 = r * r;
  return mix(nn, rr, (1.0 - r2) * (sqrt(1.0 - r2) + r2));
}
// the metal cube (slot 28: /env/ibl_metal) at LOD 5r, looked up along the turned direction (cube_dir: the metal
// angles); its texel as stored (Env12 x the exposure: the caller's lu.metal_mul)
fn co_cube(look: vec3f, r: f32) -> vec3f {
  let lod = min(5.0 * r, f32(textureNumLevels(mcube)) - 1.0);
  return textureSampleLevel(mcube, lin, look, lod).rgb;
}
// L1 = cube x Env12 x the exposure x e48 mix(1, tint, e72), desaturated by e68 (0.33 weights)
fn co_l1(cube: vec3f, e48: f32, tint: vec3f, e68: f32) -> vec3f {
  let l0 = cube * lu.metal_mul.rgb * tint * e48;
  return mix(l0, vec3f(0.33 * (l0.r + l0.g + l0.b)), e68);
}
// L1 (A + F0 (B - A))(1 + F0 (1/B - 1)), (A, B) the split sum's at (NV, r)
fn co_ibl(l1: vec3f, f0: vec3f, ab: vec2f) -> vec3f {
  return l1 * (vec3f(ab.x) + f0 * (ab.y - ab.x)) * (vec3f(1.0) + f0 * (1.0 / max(ab.y, 1e-4) - 1.0));
}
// the sweep: its multiplier (1 while param_0f is 0, every shipped material)
fn co_sweep(cr: CRec, time: f32, n: vec3f, vf: vec3f) -> f32 {
  let cycle = max(cr.r1.x + cr.r1.z, 1e-6);
  let tm = max(time, 0.0) - floor(max(time, 0.0) / cycle) * cycle;
  let hl = select(0.0, 1.0, tm >= cr.r1.x) * cr.r1.w;
  if (hl == 0.0) {
    return 1.0;
  }
  let u = max(0.0, tm - cr.r1.x) / max(cr.r1.z, 1e-6);
  let ang = (cr.r0.x + (cr.r0.y - cr.r0.x) * fract(u)) * 0.0174532925;
  let ax = vec3f(0.70710678, 0.70710678, 0.0);
  let mn = -co_rot(n, ax, -ang);
  let x1 = -co_rot(vec3f(1.0, 0.0, 0.0), ax, ang);
  let p1 = pow(clamp(dot(vf, mn), 0.0, 1.0), 16.0);
  let p2 = pow(clamp(dot(vf, x1), 0.0, 1.0), 16.0);
  return (1.0 + hl * p1) * (1.0 + hl * p2);
}

@fragment
fn fs_coat(in: CVOut) -> @location(0) vec4f {
  let it = citems[in.inst];
  let cr = crecs[max(it.flags.z, 1u) - 1u];
  let f = it.flags.x;
  // (uniform control flow: the derivatives and the maps first)
  let dp1 = dpdx(in.vp);
  let dp2 = dpdy(in.vp);
  let du1 = dpdx(in.uv0);
  let du2 = dpdy(in.uv0);
  var uv = in.uv0;
  if ((f & 128u) != 0u) {
    uv = vec2f(dot(it.srt0, vec4f(in.uv0, 0.0, 1.0)), dot(it.srt1, vec4f(in.uv0, 0.0, 1.0)));
  }
  let as0 = textureSample(ca0_t, ca0_s, uv);
  let duv = select(select(in.uv1, in.uv0, it.misc.z < 0.5), in.uv3, it.misc.z > 2.5);
  let d = textureSample(cd0_t, cd0_s, duv);
  let tm = textureSample(ctm_t, ctm_s, uv).rg * 2.0 - vec2f(1.0); // (the BC5 snorm map read as unorm)
  // depth Equal: its own surface, where the light pass took the pixel (the G-buffer's surface the scene's)
  let p = vec2i(in.clip.xy);
  let dg = textureLoad(gdepth, p, 0);
  let ds = textureLoad(sdepth, p, 0).r;
  let tol = max(1e-7, lu.mode.y * ds);
  if (dg <= 0.0 || abs(dg - ds) > tol || abs(in.clip.z - dg) > tol) {
    discard;
  }
  if ((f & 1u) != 0u && as0.a < it.edge.w) {
    discard;
  }
  // the albedo (sRGB decoded by its view); the edge area's pixels the material's edge colour
  var a = as0.rgb;
  if (cr.r2.y > 0.5 && in.uv2.x >= 0.5) {
    a = it.edge.rgb;
  }
  // the data map: F0 = d.x a, r = 1 - d.y, s = d.z, w = d.w
  let f0 = d.r * a;
  let rough = clamp(1.0 - d.g, 0.0, 1.0);
  let s = d.b;
  let wmix = d.a;
  let n = normalize(in.n);
  let vv = normalize(-in.vp);
  // the tangent T (its handedness T.w): the mesh's own (t0 = normalize(T)); a mesh without one: its uv0 frame from
  // the screen derivatives
  let dp2p = cross(dp2, n);
  let dp1p = cross(n, dp1);
  let tr = dp2p * du1.x + dp1p * du2.x;
  let br = dp2p * du1.y + dp1p * du2.y;
  var tt = tr - n * dot(n, tr);
  if (dot(tt, tt) < 1e-24) {
    let up = select(vec3f(1.0, 0.0, 0.0), vec3f(0.0, 1.0, 0.0), abs(n.x) > 0.9);
    tt = up - n * dot(n, up);
  }
  var t0 = normalize(tt);
  var tw = select(-1.0, 1.0, dot(cross(n, t0), br) >= 0.0);
  if (dot(in.t.xyz, in.t.xyz) > 0.0) {
    t0 = normalize(in.t.xyz);
    tw = select(-1.0, 1.0, in.t.w >= 0.0);
  }
  var t = t0;
  if (cr.r2.x > 0.5) {
    let bt = cross(n, t0) * tw;
    t = normalize(t0 * tm.x + bt * tm.y + n * sqrt(clamp(1.0 - tm.x * tm.x - tm.y * tm.y, 0.0, 1.0)));
  }
  var b = cross(n, t);
  let time = cr.r2.w;
  if (cr.r1.y > 0.0) {
    let ph = time * cr.r1.y; // (the streaks' spin: Env6.w x ChangeIntensity radians)
    t = co_rot(t, n, ph);
    b = co_rot(b, n, ph);
  }
  // the fake view
  var vf = vv;
  let fa = cr.r0.w * CO_PI * 0.5;
  if (fa >= 0.001) {
    let th = co_acos(dot(n, vv));
    let wgt = 1.0 - clamp(th / fa, 0.0, 1.0);
    vf = mix(vv, co_rot(vv, -t0, fa - th), wgt);
  }
  let l = lu.sun.xyz;
  let sunc = lu.sun_rgb.rgb * CO_PI; // (Env1: the colour x pi)
  let nlc = max(0.0, dot(n, l));
  let rc = max(rough, 0.04);
  let al = rc * rc;
  let at = max(al * (1.0 + s), 0.002);
  let ab = max(al * (1.0 - s), 0.002);
  // the row's specular fields: e48 the tint, e68 the desaturation, e72 the tint by albedo, e28
  let r3 = lu.rows[min(u32(it.misc.y + 0.5), 63u) * 4u + 3u];
  let e48 = r3.x;
  let e68 = r3.y;
  let e72 = r3.z;
  let e28 = r3.w;
  // aniso: the sun's lobe x DSI, the IBL along the bent normal
  let spec_a = clamp(co_aniso(n, t, b, vf, l, f0, at, ab) * cr.r0.z, vec3f(0.0), vec3f(1.0)) * nlc * sunc;
  let adir = select(t, b, s >= 0.0);
  let bent = cross(cross(adir, vf), adir);
  let nb = normalize(mix(n, bent, abs(s)));
  let d1a = co_dom(nb, vf, rough);
  let look_a = cube_dir(room_dir(d1a), lu.rot2.x, lu.rot2.y);
  let cube_a = co_cube(look_a, rough);
  let l1a = co_l1(cube_a, e48, mix(vec3f(1.0), a * (1.0 - d.r), e72), e68);
  let dfg_a = dfg(max(dot(nb, vf), 1e-4), rough);
  let ibl_a = co_ibl(l1a, f0, dfg_a);
  // iso: F0iso = e28 d.x a mix(1, a, e72), along n
  let ti = mix(vec3f(1.0), a, e72);
  let f0i = e28 * d.r * a * ti;
  let spec_i = clamp(co_iso(n, vf, l, f0i, al), vec3f(0.0), vec3f(1.0)) * nlc * ti * sunc;
  let d1i = co_dom(n, vf, rough);
  let look_i = cube_dir(room_dir(d1i), lu.rot2.x, lu.rot2.y);
  let cube_i = co_cube(look_i, rough);
  let l1i = co_l1(cube_i, e48, ti, e68);
  let dfg_i = dfg(max(dot(n, vf), 1e-4), rough);
  let ibl_i = co_ibl(l1i, f0i, dfg_i);
  // (lamps: the coating's tiled lamp loop isn't here yet; emission.x is 0 in every coating material)
  var base = mix(spec_i + ibl_i, spec_a + ibl_a, wmix);
  base *= co_sweep(cr, time, room_dir(n), room_dir(vf));
  // (opaque over the lit pixel; our HDR frame holds exposed light, so exposed here as the light pass's is)
  let outc = base * lu.rot.z;
  // the check's tap (lu.rot.w: $TTYD_REMAKE_DEFERRED_CHECK): fragments on a 16-pixel lattice, the first 16 claimed
  if (lu.rot.w > 0.5 && (p.x & 15) == 8 && (p.y & 15) == 8) {
    let k = atomicAdd(&ctap.n, 1u);
    if (k < 16u) {
      let o = k * 32u;
      ctap.v[o + 0u] = vec4f(in.n, in.uv2.x);
      ctap.v[o + 1u] = vec4f(in.vp, time);
      ctap.v[o + 2u] = vec4f(t0, tw);
      ctap.v[o + 3u] = vec4f(tm, it.misc.y, 0.0);
      ctap.v[o + 4u] = as0;
      ctap.v[o + 5u] = d;
      ctap.v[o + 6u] = cr.r0;
      ctap.v[o + 7u] = cr.r1;
      ctap.v[o + 8u] = cr.r2;
      ctap.v[o + 9u] = vec4f(cube_a, 0.0);
      ctap.v[o + 10u] = vec4f(cube_i, 0.0);
      ctap.v[o + 11u] = it.edge;
      ctap.v[o + 12u] = vec4f(n, 0.0);
      ctap.v[o + 13u] = vec4f(t, 0.0);
      ctap.v[o + 14u] = vec4f(b, 0.0);
      ctap.v[o + 15u] = vec4f(vf, 0.0);
      ctap.v[o + 16u] = vec4f(f0, rough);
      ctap.v[o + 17u] = vec4f(rc, at, ab, al);
      ctap.v[o + 18u] = vec4f(d1a, 0.0);
      ctap.v[o + 19u] = vec4f(look_a, 0.0);
      ctap.v[o + 20u] = vec4f(d1i, 0.0);
      ctap.v[o + 21u] = vec4f(look_i, 0.0);
      ctap.v[o + 22u] = vec4f(l1a, 0.0);
      ctap.v[o + 23u] = vec4f(l1i, 0.0);
      ctap.v[o + 24u] = vec4f(dfg_a, dfg_i);
      ctap.v[o + 25u] = vec4f(spec_a, 0.0);
      ctap.v[o + 26u] = vec4f(ibl_a, 0.0);
      ctap.v[o + 27u] = vec4f(spec_i, 0.0);
      ctap.v[o + 28u] = vec4f(ibl_i, 0.0);
      ctap.v[o + 29u] = vec4f(base, 0.0);
      ctap.v[o + 30u] = vec4f(outc, lu.rot.z);
      ctap.v[o + 31u] = vec4f(1.0, f32(p.x), f32(p.y), 0.0);
    }
  }
  return vec4f(outc, 1.0);
}
)";

constexpr wgpu::TextureFormat kHdr = wgpu::TextureFormat::RGBA16Float; // (room_light.cpp's kHdrFormat)
constexpr uint64_t kVertBytes = rdef::kVertBytes;                       // (the G-buffer's vertex: room_deferred.cpp)

std::mutex sGpuMutex;
wgpu::BindGroupLayout sFrameLayout, sViewLayout, sTexLayout;
wgpu::ShaderModule sModule;

const aurora::gfx::RenderTargetLayout& coatLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D434F415431ull; // (ours: no Aurora layout has it)
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[0].format = kHdr;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}

// (main thread, under sGpuMutex) the layouts and the module
void ensure(const wgpu::Device& dev) {
  if (sModule) {
    return;
  }
  using TS = wgpu::TextureSampleType;
  using VD = wgpu::TextureViewDimension;
  const auto F = wgpu::ShaderStage::Fragment;
  {
    const wgpu::BindGroupLayoutEntry e[5] = {
        {.binding = 1, .visibility = F, .buffer = {.type = wgpu::BufferBindingType::Uniform}},
        {.binding = 6, .visibility = F, .texture = {.sampleType = TS::Depth, .viewDimension = VD::e2D}},
        {.binding = 7, .visibility = F, .texture = {.sampleType = TS::UnfilterableFloat, .viewDimension = VD::e2D}},
        {.binding = 15, .visibility = F, .sampler = {.type = wgpu::SamplerBindingType::Filtering}},
        {.binding = 17, .visibility = F, .texture = {.sampleType = TS::Float, .viewDimension = VD::Cube}},
    };
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake coating frame", .entryCount = 5, .entries = e};
    sFrameLayout = dev.CreateBindGroupLayout(&ld);
  }
  {
    const auto VF = wgpu::ShaderStage::Vertex | wgpu::ShaderStage::Fragment;
    const wgpu::BindGroupLayoutEntry e[4] = {
        {.binding = 0, .visibility = VF, .buffer = {.type = wgpu::BufferBindingType::Uniform}},
        {.binding = 1, .visibility = VF, .buffer = {.type = wgpu::BufferBindingType::ReadOnlyStorage}},
        {.binding = 2, .visibility = F, .buffer = {.type = wgpu::BufferBindingType::ReadOnlyStorage}},
        {.binding = 3, .visibility = F, .buffer = {.type = wgpu::BufferBindingType::Storage}}, // (the check's tap)
    };
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake coating view", .entryCount = 4, .entries = e};
    sViewLayout = dev.CreateBindGroupLayout(&ld);
  }
  {
    wgpu::BindGroupLayoutEntry e[6] = {};
    for (uint32_t s = 0; s < 3; s++) {
      e[2 * s] = {.binding = 2 * s, .visibility = F, .texture = {.sampleType = TS::Float, .viewDimension = VD::e2D}};
      e[2 * s + 1] = {.binding = 2 * s + 1, .visibility = F, .sampler = {.type = wgpu::SamplerBindingType::Filtering}};
    }
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake coating maps", .entryCount = 6, .entries = e};
    sTexLayout = dev.CreateBindGroupLayout(&ld);
  }
  static const std::string code = std::string(roomDeferredApplyWgsl()) + kCoatWgsl;
  wgpu::ShaderSourceWGSL source{};
  source.code = code.c_str();
  const wgpu::ShaderModuleDescriptor md{.nextInChain = &source, .label = "Remake coating"};
  sModule = dev.CreateShaderModule(&md);
}

// variants: the cull (0 none, 1 front, 2 back). Opaque into the HDR frame's colour (its alpha's codes kept: the
// bloom's mask is the G-buffer's), no depth target (the test is the shader's)
wgpu::RenderPipeline coatBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensure(dev);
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
      .stepMode = wgpu::VertexStepMode::Vertex, .arrayStride = kVertBytes, .attributeCount = 7, .attributes = attrs};
  const int cull = variant % 3;
  const wgpu::ColorTargetState target{
      .format = kHdr,
      .writeMask = wgpu::ColorWriteMask::Red | wgpu::ColorWriteMask::Green | wgpu::ColorWriteMask::Blue};
  const wgpu::FragmentState fragment{.module = sModule, .entryPoint = "fs_coat", .targetCount = 1, .targets = &target};
  const wgpu::BindGroupLayout groups[3] = {sFrameLayout, sViewLayout, sTexLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 3, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake coating",
      .layout = pl,
      .vertex = {.module = sModule, .entryPoint = "vs_coat", .bufferCount = 1, .buffers = &vbl},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList,
                    .frontFace = wgpu::FrontFace::CW,
                    .cullMode = cull == 1   ? wgpu::CullMode::Front
                                : cull == 2 ? wgpu::CullMode::Back
                                            : wgpu::CullMode::None},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sCoatCache{"remake_coating", coatBuild};

} // namespace

void pass(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const FrameIn& f, const Part& p,
          const std::vector<DrawIn>& draws) {
  if (!on() || draws.empty() || p.buf.size == 0 || f.light.size == 0 || f.view.size == 0 || f.items.size == 0 ||
      !f.hdr || !f.gdepth || !f.sdepth || !f.mcube || !f.lin || !f.tap) {
    return;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = coatLayout();
  wgpu::RenderPipeline pl[3];
  wgpu::BindGroupLayout frameLay, viewLay, texLay;
  {
    std::lock_guard lock{sGpuMutex};
    frameLay = sFrameLayout;
    viewLay = sViewLayout;
    texLay = sTexLayout;
  }
  if (!frameLay || !viewLay || !texLay) {
    sCoatCache.get(dc, 0); // (the first frame: the layouts come with the pipeline, built on the main thread)
    return;
  }
  const wgpu::BindGroupEntry fe[5] = {
      {.binding = 1, .buffer = ctx.uniformBuffer, .offset = f.light.offset, .size = f.light.size},
      {.binding = 6, .textureView = f.gdepth},
      {.binding = 7, .textureView = f.sdepth},
      {.binding = 15, .sampler = f.lin},
      {.binding = 17, .textureView = f.mcube},
  };
  const wgpu::BindGroupDescriptor fgd{.layout = frameLay, .entryCount = 5, .entries = fe};
  const auto frameGroup = ctx.device.CreateBindGroup(&fgd);
  const wgpu::BindGroupEntry ve[4] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = f.view.offset, .size = f.view.size},
      {.binding = 1, .buffer = ctx.storageBuffer, .offset = f.items.offset, .size = f.items.size},
      {.binding = 2, .buffer = ctx.storageBuffer, .offset = p.buf.offset, .size = p.buf.size},
      {.binding = 3, .buffer = f.tap, .offset = 0, .size = kTapBytes},
  };
  const wgpu::BindGroupDescriptor vgd{.layout = viewLay, .entryCount = 4, .entries = ve};
  const auto viewGroup = ctx.device.CreateBindGroup(&vgd);
  const wgpu::RenderPassColorAttachment att{
      .view = f.hdr, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
  const wgpu::RenderPassDescriptor rp{.label = "Remake coating", .colorAttachmentCount = 1, .colorAttachments = &att};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetViewport(f.viewport[0], f.viewport[1], std::max(f.viewport[2], 1.0f), std::max(f.viewport[3], 1.0f),
                   std::clamp(f.depthRange[0], 0.0f, 1.0f), std::clamp(f.depthRange[1], 0.0f, 1.0f));
  pass.SetBindGroup(0, frameGroup, 0, nullptr);
  pass.SetBindGroup(1, viewGroup, 0, nullptr);
  int bound = -1;
  for (const DrawIn& d : draws) {
    if (!d.vb || !d.ib || d.ni == 0 || !d.a0 || !d.d0 || !d.tm || !d.s0 || !d.s1 || !d.s2) {
      continue;
    }
    const int v = std::clamp(d.cull, 0, 2);
    if (!pl[v]) {
      pl[v] = sCoatCache.get(dc, v);
      if (!pl[v]) {
        continue;
      }
    }
    if (v != bound) {
      pass.SetPipeline(pl[v]);
      bound = v;
    }
    const wgpu::BindGroupEntry te[6] = {
        {.binding = 0, .textureView = d.a0}, {.binding = 1, .sampler = d.s0}, {.binding = 2, .textureView = d.d0},
        {.binding = 3, .sampler = d.s1},     {.binding = 4, .textureView = d.tm}, {.binding = 5, .sampler = d.s2},
    };
    const wgpu::BindGroupDescriptor tgd{.layout = texLay, .entryCount = 6, .entries = te};
    pass.SetBindGroup(2, ctx.device.CreateBindGroup(&tgd), 0, nullptr);
    pass.SetVertexBuffer(0, d.vb, d.vbOff, d.vbSize);
    pass.SetIndexBuffer(d.ib, wgpu::IndexFormat::Uint32, 0, d.ibSize);
    pass.DrawIndexed(d.ni, 1, 0, 0, d.inst);
  }
  pass.End();
}

// ------------------------------------------------------------------------------- the shader-equals-spec gate ---
// each tapped fragment's terms recomputed from its tapped inputs and the shader's own upstream terms (so a term's
// difference is its own), with remake_coat_math.h; the cube's texels are inputs (the CPU can't sample it), its
// lookup direction is checked. The split sum's (A, B) is the light pass's analytic fit on both sides (no table of the
// remake's PreDFG is kept)
void checkTap(const float* rec, const CheckLu& L) {
  using namespace rcoatm;
  struct Term {
    const char* name;
    float rel = 2e-4f;
    double worst = 0;
    int n = 0, bad = 0;
  };
  Term terms[18] = {{"n"},        {"t"},     {"b"},          {"Vf"},           {"F0,r"},  {"rc,at,ab,a"},
                    {"D1 aniso"}, {"look a"}, {"D1 iso"},     {"look i"},       {"L1 a,i"}, {"dfg(A,B)"},
                    {"spec_a", 1e-3f}, {"ibl_a"}, {"spec_i", 1e-3f}, {"ibl_i"}, {"base"},  {"out,lu.rot.z"}};
  auto cmp = [](Term& t, const float* got, const float* want, int k) {
    for (int i = 0; i < k; i++) {
      const double d = std::fabs(double(got[i]) - double(want[i]));
      const double tol = 1e-5 + double(t.rel) * std::fabs(double(want[i]));
      t.worst = std::max(t.worst, d);
      t.n++;
      t.bad += d > tol ? 1 : 0;
    }
  };
  auto cmpV = [&](Term& t, const float* got, V3 w) {
    const float a[3] = {w.x, w.y, w.z};
    cmp(t, got, a, 3);
  };
  auto V = [](const float* f) { return v3(f[0], f[1], f[2]); };
  auto room = [&](V3 d) {
    return v3(L.toRoom[0][0] * d.x + L.toRoom[0][1] * d.y + L.toRoom[0][2] * d.z,
              L.toRoom[1][0] * d.x + L.toRoom[1][1] * d.y + L.toRoom[1][2] * d.z,
              L.toRoom[2][0] * d.x + L.toRoom[2][1] * d.y + L.toRoom[2][2] * d.z);
  };
  uint32_t claimed = 0;
  std::memcpy(&claimed, rec, 4);
  const V3 l = V(L.sun);
  const V3 sunc = V(L.sunRgb) * kPi;
  const V3 mul = V(L.metalMul);
  int pixels = 0;
  for (uint32_t k = 0; k < kTapPixels; k++) {
    const float* r = rec + 4 + size_t(k) * kTapVec4s * 4;
    auto v4 = [&](int i) { return r + i * 4; };
    if (v4(31)[0] < 0.5f) {
      continue;
    }
    pixels++;
    const float uv2x = v4(0)[3], time = v4(1)[3], tw = v4(2)[3];
    const float* tm = v4(3);
    const float* as0 = v4(4);
    const float* d = v4(5);
    const float* r0 = v4(6);
    const float* r1 = v4(7);
    const float* r2 = v4(8);
    const float* e = L.row3[std::clamp(int(tm[2] + 0.5f), 0, 63)];
    const float e48 = e[0], e68 = e[1], e72 = e[2], e28 = e[3];
    // the inputs: n, V, t0, the albedo (the edge area's colour on its flagged vertices), the data map
    const V3 n = norm(V(v4(0)));
    cmpV(terms[0], v4(12), n);
    const V3 vv = norm(neg(V(v4(1))));
    const V3 t0 = V(v4(2));
    const V3 a = r2[1] > 0.5f && uv2x >= 0.5f ? V(v4(11)) : V(as0);
    // the tangent frame (the shader's n), its spin
    V3 t = coatTangent(t0, tw, V(v4(12)), r2[0] > 0.5f, tm[0], tm[1]);
    V3 b = cross(V(v4(12)), t);
    if (r1[1] > 0.0f) {
      const float ph = time * r1[1];
      t = rotAbout(t, V(v4(12)), ph);
      b = rotAbout(b, V(v4(12)), ph);
    }
    cmpV(terms[1], v4(13), t);
    cmpV(terms[2], v4(14), b);
    const V3 ns = V(v4(12)), ts = V(v4(13)), bs = V(v4(14));
    cmpV(terms[3], v4(15), fakeView(ns, vv, t0, r0[3]));
    const V3 vf = V(v4(15));
    const V3 f0 = a * d[0];
    const float rough = sat(1.0f - d[1]);
    {
      const float w[4] = {f0.x, f0.y, f0.z, rough};
      cmp(terms[4], v4(16), w, 4);
    }
    const Alphas al = coatAlphas(v4(16)[3], d[2]);
    {
      const float w[4] = {std::max(v4(16)[3], 0.04f), al.at, al.ab, al.a};
      cmp(terms[5], v4(17), w, 4);
    }
    const V3 f0s = V(v4(16));
    const float rs = v4(16)[3];
    // the IBL's directions and the cube's turn
    const V3 nb = bentNormal(ns, ts, bs, vf, d[2]);
    cmpV(terms[6], v4(18), dominantDir(nb, vf, rs));
    cmpV(terms[7], v4(19), metalLookup(room(V(v4(18))), L.rotH, L.rotV));
    cmpV(terms[8], v4(20), dominantDir(ns, vf, rs));
    cmpV(terms[9], v4(21), metalLookup(room(V(v4(20))), L.rotH, L.rotV));
    // L1 from the cube's texels (x Env12 x the exposure, e48, the tints, e68)
    const V3 ti = mix(v3(1.0f), a, e72);
    cmpV(terms[10], v4(22), coatL1(V(v4(9)), mul, e48, mix(v3(1.0f), a * (1.0f - d[0]), e72), e68));
    cmpV(terms[10], v4(23), coatL1(V(v4(10)), mul, e48, ti, e68));
    float A = 0, B = 0, Ai = 0, Bi = 0;
    rdm::dfgKaris(std::max(dot(nb, vf), 1e-4f), rs, A, B);
    rdm::dfgKaris(std::max(dot(ns, vf), 1e-4f), rs, Ai, Bi);
    {
      const float w[4] = {A, B, Ai, Bi};
      cmp(terms[11], v4(24), w, 4);
    }
    const float* ab = v4(24);
    // the lobes and the IBLs
    cmpV(terms[12], v4(25), anisoSun(ns, ts, bs, vf, l, f0s, al, r0[2], sunc));
    cmpV(terms[13], v4(26), coatIbl(V(v4(22)), f0s, ab[0], ab[1]));
    const V3 f0i = a * (e28 * d[0]) * ti;
    cmpV(terms[14], v4(27), isoSun(ns, vf, l, f0i, al.a, sunc) * ti);
    cmpV(terms[15], v4(28), coatIbl(V(v4(23)), f0i, ab[2], ab[3]));
    // the mix and the sweep, then the exposure
    const Sweep sw{r1[0], r1[2], r0[0], r0[1], r1[3]};
    const V3 base = mix(V(v4(27)) + V(v4(28)), V(v4(25)) + V(v4(26)), d[3]) * sweepMul(sw, time, room(ns), room(vf));
    cmpV(terms[16], v4(29), base);
    {
      const V3 o = V(v4(29)) * L.exposure;
      const float w[4] = {o.x, o.y, o.z, L.exposure};
      cmp(terms[17], v4(30), w, 4);
    }
  }
  int bad = 0;
  for (Term& t : terms) {
    bad += t.bad;
    std::printf("[rmdeferred] check: coat %-14s %3d values, worst %.3g, %s\n", t.name, t.n, t.worst,
                t.bad == 0 ? "PASS" : "FAIL");
  }
  std::printf("[rmdeferred] check: coat %d pixels (%u fragments on the lattice; dfg: the analytic fit, no PreDFG "
              "table), %s\n",
              pixels, claimed,
              bad == 0 && pixels > 0 ? "PASS (the shader is the spec's math)" : pixels == 0 ? "none drawn" : "FAIL");
  portLogFlushSoon();
}

bool pipelinesWarm() {
  aurora::gfx::DrawContext dc{};
  dc.layout = coatLayout();
  bool all = true;
  for (int v = 0; v < 3; v++) {
    all = sCoatCache.settled(dc, v) && all;
  }
  return all;
}

} // namespace rcoat
