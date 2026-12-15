// The remake look's event screen filters (port/include/port/remake_evf.h for the game's side): the screen effects
// the remake's event scripts switch on, drawn in the remake room's frame with the deferred path on
// ($TTYD_REMAKE_DEFERRED). Every formula is port/include/port/remake_evf_math.h's, mirrored in the WGSL below.
//
// Where they go in our frame (room_light.cpp's HDR task and its tone step, the remake's priorities):
// - EventFilter, pass modes 0 and 1 (0x80 / 0x8e): roomEvfHdr, in the HDR task right after the deferred light (and
//   its forward translucents), before the depth of field and the bloom. Its fills: colour (alpha-blended, and the
//   bloom mask raised by the same alpha so a full fill doesn't bloom) and brightness (multiplied). The masks are
//   marked in a plane of their own: the scene's alpha, where the marked models drew (portRemakeEvfMaskAlpha), never
//   a stencil bit another pass uses. Our HDR frame is already exposed, so a fill is mix(frame, colour, alpha), the
//   remake's mix(t0, colour / E, alpha) times E.
// - After the tone map (0xb0, then 0xd1): roomEvfAfterTone, a resolve of the toned frame, then an encoder task of
//   ours (decode to linear, the distortion, the radial blur, the feedback blur, EventFilter's pass mode 2, the
//   monitor filter, in the remake's order) and a draw that puts the result back, encoded, in the scene's pass.
// - OverWriteColor (0x20, 0x5f): the formulas only (remake_evf_math.h); its G-buffer pass belongs to the deferred
//   path's surfaces (not drawn here).
// The game thread holds every filter's state and runs its clock (the game's retrace count: 1/60 s a count, the
// remake's 2 units per 33.3 ms calc at the same rate), never frozen for events or menus.
#include <aurora/gfx.hpp>
#include <webgpu/webgpu_cpp.h>

#include <SDL3/SDL_log.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>

#include "port/remake_evf.h"
#include "port/remake_evf_math.h"
#include "port/room_deferred.h"
#include "port/worker_pipelines.h"
#include "room_stage_tap.h" // (the check's tap)

wgpu::TextureView roomDeferredBloomMask(uint32_t w, uint32_t h); // (room_deferred.cpp: the bloom mask, or none)

namespace {

using namespace revfm;

constexpr unsigned char kMaskAlpha = 104; // (the scene alpha's mark: the room light's are 8 .. 96)
constexpr wgpu::TextureFormat kHdr = wgpu::TextureFormat::RGBA16Float; // (room_light.cpp's kHdrFormat)
constexpr wgpu::TextureFormat kXw = wgpu::TextureFormat::RGBA16Float;  // (room_deferred.cpp's bloom mask target)
constexpr wgpu::TextureFormat kWork = wgpu::TextureFormat::RGBA16Float; // (the toned frame, linear 0..1)

// =====================================================================================================================
// the game thread's state
// =====================================================================================================================
struct State {
  EventFilter ef;
  bool starMasks = false;   // (the Crystal Stars drawn by their caller are marked)
  bool whiteEnding = false; // (starstone_white_end's fade)
  float whiteT = 0;         // (its units, capped at 60)
  Radial rb;
  int rbMode = 0; // 0 none, 1 the battle helper's ramp, 2 a pulse
  float rbT = 0, rbR = kBattleBlurRadius;
  bool rbFresh = false;
  Feedback fb;
  Distortion dist;
  Monitor mon;
  double clock = 0; // (the time of day the distortion and monitor read, seconds)
  float exposure = 1;
  unsigned lastRetrace = 0;
  bool haveRetrace = false;
  uint32_t composeFrame = 0; // (aurora's frame of the last tone step this drew after)
  bool composed = false;
};
State sS;

bool live() { return rdef::on(); }

// the last tone step was this frame or the one before (the GameCube draws its own version otherwise)
bool recent() {
  return sS.composed && aurora::gfx::current_frame() - sS.composeFrame <= 2u;
}

void endFilterNow() {
  endFilter(sS.ef);
  sS.starMasks = false;
  sS.whiteEnding = false;
}

void tick(float units) {
  if (sS.whiteEnding) {
    sS.whiteT = std::min(sS.whiteT + units, 60.0f);
    filterFillAlpha(sS.ef, 0, starWhiteAlpha(sS.whiteT));
    if (sS.whiteT >= 60.0f) {
      endFilterNow();
    }
  }
  if (sS.rbMode != 0) {
    if (sS.rbFresh) {
      sS.rbFresh = false;
    } else {
      sS.rbT += units * kUnitMs;
    }
    if (sS.rbMode == 1) {
      if (sS.rbT >= kBattleBlurMs) {
        radialDisable(sS.rb);
        sS.rbMode = 0;
      } else {
        sS.rb.radius = battleBlurRadius(sS.rbT, sS.rbR);
      }
    } else if (sS.rbT >= kPulseMs) {
      radialDisable(sS.rb);
      sS.rbMode = 0;
    } else {
      sS.rb.radius = pulseRadius(sS.rbT);
    }
  }
  feedbackCalc(sS.fb, units);
  if (sS.fb.active && feedbackDone(sS.fb)) {
    feedbackStop(sS.fb); // (the native finishes: the filter hidden)
  }
  if (sS.mon.shown) {
    monitorCalc(sS.mon, units);
  }
  sS.clock = std::fmod(sS.clock + double(units) / 60.0, 86400.0);
}

// =====================================================================================================================
// the render worker's side
// =====================================================================================================================
// EventFilter's HDR fill this frame (written by the game thread before the HDR task is pushed)
struct HdrFill {
  bool on = false;
  int type = kFillColor;
  float rgb[3] = {0, 0, 0};
  float w = 0;
  int maskMode = 0;
};
std::mutex sFillMutex;
HdrFill sFill;

struct FillU {
  float c[4]; // linear rgb, w (the alpha, or 2^b)
  float p[4]; // type (0 brightness, 1 colour), mask mode, the mark, -
};
static_assert(sizeof(FillU) == 32);

// the passes after the tone map
struct PostU {
  float size[4];  // w, h, 1 / w, 1 / h
  float rad[4];   // the radial blur's centre (the remake's uv, v up), radius, alpha
  float radn[4];  // its sampling count, the feedback blur's rate, -, -
  float d[4][4];  // the distortion's constants (remake_evf_math.h distortionConsts)
  float dt[4];    // speed x T (reduced); the feedback blur's msec, mode, elapsed (the check's: its rate's inputs)
  float m[5][4];  // the monitor's: aberration; blur, saturation, value, scanline alpha; scanline count, frac(T x its
                  // speed), noise alpha, colour bar; scroll speed, time, threshold, curve; scroll elapsed, T
  float fill[4];  // EventFilter mode 2: linear rgb / E, w
  float fillp[4]; // type, mask mode, the mark, -
};
static_assert(sizeof(PostU) % 16 == 0);

enum PostFlag : uint8_t {
  kPfDist = 1,
  kPfRadial = 2,
  kPfFbBlend = 4,
  kPfFbCapture = 8,
  kPfFill = 16,
  kPfMon = 32,
  kPfMonHist = 64,
};
struct PostPayload {
  WGPUTextureView snap = nullptr; // (the toned frame, display-encoded; its alpha the marks)
  aurora::gfx::Range uni{};
  uint16_t w = 0, h = 0;
  uint8_t flags = 0;
};
static_assert(sizeof(PostPayload) <= aurora::gfx::InlineDrawPayloadSize);
struct BlitPayload {
  uint32_t frame = 0;
};

enum PostVariant { kPvDecode = 0, kPvDistort, kPvRadial, kPvFeedback, kPvFill, kPvMonitor, kPvCount };
enum FillVariant { kFvColor1 = 0, kFvBright1, kFvColor2, kFvBright2, kFvCount };

constexpr const char* kPrelude = R"(
struct VsOut {
  @builtin(position) pos: vec4f,
};

// one triangle over the screen from the vertex id: clip (-1, -1), (3, -1), (-1, 3)
@vertex
fn vs_main(@builtin(vertex_index) i: u32) -> VsOut {
  var o: VsOut;
  o.pos = vec4f(select(-1.0, 3.0, i == 1u), select(-1.0, 3.0, i == 2u), 0.0, 1.0);
  return o;
}
)";

constexpr const char* kPostHead = R"(
struct Post {
  size: vec4f,
  rad: vec4f,
  radn: vec4f,
  d0: vec4f,
  d1: vec4f,
  d2: vec4f,
  d3: vec4f,
  dt: vec4f,
  m0: vec4f,
  m1: vec4f,
  m2: vec4f,
  m3: vec4f,
  m4: vec4f,
  fill: vec4f,
  fillp: vec4f,
};
@group(0) @binding(0) var<uniform> u: Post;
@group(0) @binding(1) var src: texture_2d<f32>;
@group(0) @binding(2) var aux: texture_2d<f32>;
@group(0) @binding(3) var lin: sampler;
@group(0) @binding(4) var rep: sampler;
// the check's tap ($TTYD_REMAKE_DEFERRED_CHECK): the 4 x 4 grid's cell middles, 49 vec4s each (the radial blur 0..28,
// the feedback blur 29..32, the distortion 33..37; the HDR fill 38..42 and its before / after 43..48); written only
// when bound at full size
@group(0) @binding(5) var<storage, read_write> etap: array<vec4f>;

// the remake's uv at a pixel (v up: 0 at the bottom row, no flip of the script centre: cam::GetScreenPos's sense)
fn uv_of(pos: vec4f) -> vec2f {
  return vec2f(pos.x * u.size.z, 1.0 - pos.y * u.size.w);
}
// our texture coordinate of a remake uv (rows top-down)
fn tc(uv: vec2f) -> vec2f {
  return vec2f(uv.x, 1.0 - uv.y);
}
)";

// the check's record of a pixel: its cell's x 49 when it is a middle of the 4 x 4 grid over `size` and the check is on,
// else -1 (after a module's own `etap` binding)
constexpr const char* kTapFn = R"(
fn etap_at(p: vec2i, size: vec2f) -> i32 {
  if (arrayLength(&etap) < 784u) {
    return -1;
  }
  let cell = vec2i(floor((vec2f(p) + vec2f(0.5)) / size * 4.0));
  let mid = vec2i(floor((vec2f(cell) + vec2f(0.5)) * size / 4.0));
  if (any(p != mid) || any(cell < vec2i(0)) || any(cell >= vec2i(4))) {
    return -1;
  }
  return (cell.y * 4 + cell.x) * 49;
}
)";

// decode, the radial blur, the feedback blur, EventFilter mode 2
constexpr const char* kPostBase = R"(
fn decode(x: vec3f) -> vec3f {
  let c = clamp(x, vec3f(0.0), vec3f(1.0));
  return select(pow((c + vec3f(0.055)) / 1.055, vec3f(2.4)), c / 12.92, c <= vec3f(0.04045));
}

// the toned frame back to linear (the tone step encoded it for the display)
@fragment
fn fs_decode(in: VsOut) -> @location(0) vec4f {
  let c = textureLoad(src, vec2i(in.pos.xy), 0);
  return vec4f(decode(c.rgb), c.a);
}

// filter/event_radialblur and preset 1: N bilinear taps toward the centre, uv - k s d, s = |d| R / N
@fragment
fn fs_radial(in: VsOut) -> @location(0) vec4f {
  let frame = textureLoad(src, vec2i(in.pos.xy), 0);
  let uv = uv_of(in.pos);
  let c = u.rad.xy;
  let n = max(i32(u.radn.x), 1);
  let d = uv - c;
  let s = length(d) * u.rad.z / f32(n);
  let tb = etap_at(vec2i(in.pos.xy), u.size.xy);
  var sum = vec3f(0.0);
  for (var k = 0; k < n; k++) {
    let tu = uv - d * (f32(k) * s);
    let t = textureSampleLevel(src, lin, tc(tu), 0.0).rgb;
    sum += t;
    if (tb >= 0 && k < 16) {
      // (the first 16 taps: their texels, their remake uvs two to a vec4)
      etap[tb + 5 + k] = vec4f(t, 0.0);
      let j = tb + 21 + k / 2;
      if ((k & 1) == 0) {
        etap[j].x = tu.x;
        etap[j].y = tu.y;
      } else {
        etap[j].z = tu.x;
        etap[j].w = tu.y;
      }
    }
  }
  let blur = sum / f32(n);
  let o = vec4f(blur * u.rad.w + frame.rgb * (1.0 - u.rad.w), frame.a);
  if (tb >= 0) {
    etap[tb + 0] = vec4f(uv, c);
    etap[tb + 1] = vec4f(u.rad.z, u.rad.w, f32(n), 1.0);
    etap[tb + 2] = frame;
    etap[tb + 3] = o;
    etap[tb + 4] = vec4f(blur, 0.0);
  }
  return o;
}

// filter/event_feedbackblur and preset 1: rate x the previous capture + (1 - rate) x the frame
@fragment
fn fs_feedback(in: VsOut) -> @location(0) vec4f {
  let frame = textureLoad(src, vec2i(in.pos.xy), 0);
  let cap = textureSampleLevel(aux, lin, in.pos.xy * u.size.zw, 0.0).rgb;
  let r = u.radn.y;
  let o = vec4f(cap * r + frame.rgb * (1.0 - r), frame.a);
  let tb = etap_at(vec2i(in.pos.xy), u.size.xy);
  if (tb >= 0) {
    etap[tb + 29] = vec4f(r, u.dt.y, u.dt.z, u.dt.w);
    etap[tb + 30] = vec4f(cap, 1.0);
    etap[tb + 31] = frame;
    etap[tb + 32] = o;
  }
  return o;
}

// EventFilter at 0xd1 (pass mode 2) on the toned frame: where the mask test passes (mask mode 1: the marked
// pixels; 0: the others), brightness x 2^b or the colour (already / E) at its alpha
@fragment
fn fs_fill(in: VsOut) -> @location(0) vec4f {
  let p = vec2i(in.pos.xy);
  let frame = textureLoad(src, p, 0);
  let marked = i32(round(textureLoad(aux, p, 0).a * 255.0)) == i32(u.fillp.z);
  if (marked != (u.fillp.y > 0.5)) {
    return frame;
  }
  if (u.fillp.x < 0.5) {
    return vec4f(frame.rgb * u.fill.w, frame.a);
  }
  return vec4f(mix(frame.rgb, u.fill.rgb, u.fill.w), frame.a);
}
)";

// filter/distortion v0 (clipYZ off: the only variant scripts reach)
constexpr const char* kPostDist = R"(
@fragment
fn fs_distort(in: VsOut) -> @location(0) vec4f {
  let a = textureLoad(src, vec2i(in.pos.xy), 0).a;
  let uv = uv_of(in.pos);
  let f = clamp((length(uv - u.d0.xy) - u.d0.z) * u.d0.w, 0.0, 1.0);
  let phase = 6.2831853 * uv.x * u.d1.x - 6.2831853 * uv.y * u.d1.y + u.dt.x;
  let A = sin(phase) * u.d1.w * f;
  let q = uv + vec2f(cos(u.d2.x), sin(u.d2.x)) * A;
  let o = vec4f(textureSampleLevel(src, lin, tc(q), 0.0).rgb, a);
  let tb = etap_at(vec2i(in.pos.xy), u.size.xy);
  if (tb >= 0) {
    etap[tb + 33] = vec4f(uv, f, 1.0);
    etap[tb + 34] = u.d0;
    etap[tb + 35] = u.d1;
    etap[tb + 36] = vec4f(u.d2.x, u.dt.x, q.x, q.y);
    etap[tb + 37] = o;
  }
  return o;
}
)";

// filter/event_monitor
constexpr const char* kPostMon = R"(
fn hsv_of(c: vec3f) -> vec3f {
  let mx = max(c.r, max(c.g, c.b));
  let mn = min(c.r, min(c.g, c.b));
  let d = mx - mn;
  var h = 0.0;
  if (d > 0.0) {
    if (mx == c.r) {
      h = (c.g - c.b) / d;
      if (h < 0.0) {
        h += 6.0;
      }
    } else if (mx == c.g) {
      h = (c.b - c.r) / d + 2.0;
    } else {
      h = (c.r - c.g) / d + 4.0;
    }
  }
  return vec3f(h / 6.0, select(0.0, d / mx, mx > 0.0), mx);
}

fn rgb_of(hsv: vec3f) -> vec3f {
  let h6 = hsv.x * 6.0;
  let i = floor(h6);
  let f = h6 - i;
  let s = hsv.y;
  let v = hsv.z;
  let p = v * (1.0 - s);
  let q = v * (1.0 - s * f);
  let t = v * (1.0 - s * (1.0 - f));
  let k = ((i32(i) % 6) + 6) % 6;
  if (k == 0) {
    return vec3f(v, t, p);
  }
  if (k == 1) {
    return vec3f(q, v, p);
  }
  if (k == 2) {
    return vec3f(p, v, t);
  }
  if (k == 3) {
    return vec3f(p, q, v);
  }
  if (k == 4) {
    return vec3f(t, p, v);
  }
  return vec3f(v, p, q);
}

@fragment
fn fs_monitor(in: VsOut) -> @location(0) vec4f {
  let a = textureLoad(src, vec2i(in.pos.xy), 0).a;
  let uv = uv_of(in.pos);
  let E = u.m4.x;
  let T = u.m4.y;
  let P = select(0.0, 1.0, sin(6.2831853 * E / u.m3.y) >= u.m3.z);
  let ca = u.m3.w * (1.0 - sin(3.14159265 * uv.x));
  let cb = u.m3.w * (1.0 - sin(3.14159265 * uv.y));
  let v1 = uv.y + ca * (2.0 * uv.y - 1.0);
  let u1 = uv.x + cb * (2.0 * uv.x - 1.0);
  let v2 = v1 - P * E * u.m3.x;
  let gb = textureSampleLevel(src, rep, tc(vec2f(u1, v2)), 0.0).rgb;
  let r = textureSampleLevel(src, rep, tc(vec2f(u1 + u.m0.x, v2 + u.m0.y)), 0.0).r;
  var hsv = hsv_of(vec3f(r, gb.g, gb.b));
  hsv.y = hsv.y * u.m1.y;
  hsv.z = hsv.z * u.m1.z;
  var col = rgb_of(hsv);
  let phi = fract(v2 + u.m2.y) * u.m2.x;
  col += u.m1.w * vec3f(cos(phi), sin(phi), cos(phi));
  let n = fract(sin(T * (12.9898 * uv.x + 78.233 * uv.y)) * 43758.5469);
  col += vec3f(u.m2.z * n);
  let hist = textureSampleLevel(aux, lin, tc(uv), 0.0).rgb;
  col = col + (hist - col) * u.m1.x;
  return vec4f(col, a);
}
)";

// the result back in the scene's pass, encoded for the display as the tone step does
constexpr const char* kBlit = R"(
@group(0) @binding(0) var img: texture_2d<f32>;

fn encode(x: vec3f) -> vec3f {
  let c = clamp(x, vec3f(0.0), vec3f(1.0));
  let hi = 1.055 * pow(max(c, vec3f(1e-7)), vec3f(1.0 / 2.4)) - vec3f(0.055);
  return select(hi, 12.92 * c, c < vec3f(0.0031308));
}

@fragment
fn fs_blit(in: VsOut) -> @location(0) vec4f {
  let c = textureLoad(img, vec2i(in.pos.xy), 0);
  return vec4f(encode(c.rgb), c.a);
}
)";

// EventFilter in the HDR frame (0x80 / 0x8e)
constexpr const char* kFill = R"(
struct Fill {
  c: vec4f,
  p: vec4f,
};
@group(0) @binding(0) var<uniform> f: Fill;
@group(0) @binding(1) var scol: texture_2d<f32>;
@group(0) @binding(2) var<storage, read_write> etap: array<vec4f>; // (the check's tap: kTapFn)

// the mask test: mask mode 1 (ref 1) fills the marked pixels, mask mode 0 (ref 0) the others
fn masked_out(pos: vec4f) -> bool {
  let marked = i32(round(textureLoad(scol, vec2i(pos.xy), 0).a * 255.0)) == i32(f.p.z);
  return marked != (f.p.y > 0.5);
}

// filter/event_color (blend preset 1; the frame exposed already: the colour as authored) or filter/brightness
// (multiply: (k, k, k, 1))
fn fill_out() -> vec4f {
  if (f.p.x < 0.5) {
    return vec4f(vec3f(f.c.w), 1.0);
  }
  return vec4f(f.c.rgb, f.c.w);
}

// the check's record: the scene's alpha, the mask test, the fill's output and constants
fn fill_tap(pos: vec4f) {
  let p = vec2i(pos.xy);
  let tb = etap_at(p, vec2f(textureDimensions(scol)));
  if (tb >= 0) {
    let a = textureLoad(scol, p, 0).a;
    let marked = i32(round(a * 255.0)) == i32(f.p.z);
    etap[tb + 38] = vec4f(vec2f(p), a, 1.0);
    etap[tb + 39] = vec4f(select(0.0, 1.0, marked), select(0.0, 1.0, masked_out(pos)), 0.0, 0.0);
    etap[tb + 40] = fill_out();
    etap[tb + 41] = f.c;
    etap[tb + 42] = f.p;
  }
}

@fragment
fn fs_fill1(in: VsOut) -> @location(0) vec4f {
  fill_tap(in.pos);
  if (masked_out(in.pos)) {
    discard;
  }
  return fill_out();
}

struct Two {
  @location(0) c: vec4f,
  @location(1) m: vec4f,
};

// (with the bloom mask: lit t1 goes toward (0, 0, 1) by the same alpha, its blue the mask)
@fragment
fn fs_fill2(in: VsOut) -> Two {
  fill_tap(in.pos);
  if (masked_out(in.pos)) {
    discard;
  }
  var o: Two;
  o.c = fill_out();
  o.m = vec4f(0.0, 0.0, 1.0, f.c.w);
  return o;
}
)";

// ---- the shader-equals-spec gate ($TTYD_REMAKE_DEFERRED_CHECK) for the event filters: while a filter is active,
// the 4 x 4 grid's cell middles of the HDR fill (its mask test and output; the HDR frame and the bloom mask before and
// after it, read by a probe) and of the post-tone passes (the distortion, the radial blur, the feedback blur), every
// term recomputed with remake_evf_math.h from what the shaders recorded ----
wgpu::ShaderModule moduleOf(const wgpu::Device& dev, const std::string& code, const char* label);
constexpr int kEvfTapVec4s = 49;
rstap::Tap sEvfTap{"Remake event filters check", 16 * kEvfTapVec4s * 16, 16, true};

// (render worker) the probe: the HDR frame and the bloom mask at the grid's middles into the tap, before (0) or
// after (1) the fill
constexpr const char* kProbe = R"(
@group(0) @binding(0) var chdr: texture_2d<f32>;
@group(0) @binding(1) var cxw: texture_2d<f32>;
@group(0) @binding(2) var<storage, read_write> etap: array<vec4f>;
fn probe(i: u32, which: u32) {
  if (arrayLength(&etap) < 784u) {
    return;
  }
  let size = vec2f(textureDimensions(chdr));
  let cell = vec2f(f32(i % 4u), f32(i / 4u));
  let mid = vec2i(floor((cell + vec2f(0.5)) * size / 4.0));
  let has = all(textureDimensions(cxw) == textureDimensions(chdr));
  let b = i * 49u;
  etap[b + 43u + which] = textureLoad(chdr, mid, 0);
  if (has) {
    etap[b + 45u + which] = textureLoad(cxw, mid, 0);
  }
  etap[b + 47u + which] = vec4f(vec2f(mid), select(0.0, 1.0, has), 1.0);
}
@compute @workgroup_size(16)
fn cs_before(@builtin(local_invocation_index) i: u32) {
  probe(i, 0u);
}
@compute @workgroup_size(16)
fn cs_after(@builtin(local_invocation_index) i: u32) {
  probe(i, 1u);
}
)";
struct EvfProbe {
  wgpu::BindGroupLayout layout;
  wgpu::ComputePipeline pipe[2];
  wgpu::Texture none;
  wgpu::TextureView noneV;
  bool tried = false;
} sProbe;

void evfProbe(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const wgpu::TextureView& hdr,
              const wgpu::TextureView& mask, int which) {
  if (!rstap::on() || rstap::bindSize(sEvfTap) != sEvfTap.bytes || !hdr) {
    return;
  }
  if (!sProbe.tried) {
    sProbe.tried = true;
    const auto tex = [](uint32_t b) {
      return wgpu::BindGroupLayoutEntry{.binding = b,
                                        .visibility = wgpu::ShaderStage::Compute,
                                        .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                                                    .viewDimension = wgpu::TextureViewDimension::e2D}};
    };
    const wgpu::BindGroupLayoutEntry e[3] = {
        tex(0), tex(1),
        {.binding = 2,
         .visibility = wgpu::ShaderStage::Compute,
         .buffer = {.type = wgpu::BufferBindingType::Storage, .minBindingSize = 16}}};
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake event filters check probe", .entryCount = 3, .entries = e};
    sProbe.layout = ctx.device.CreateBindGroupLayout(&ld);
    const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sProbe.layout};
    const auto pl = ctx.device.CreatePipelineLayout(&pld);
    const wgpu::ShaderModule mod = moduleOf(ctx.device, kProbe, "Remake event filters check probe");
    for (int i = 0; i < 2; i++) {
      const wgpu::ComputePipelineDescriptor cd{
          .label = "Remake event filters check probe",
          .layout = pl,
          .compute = {.module = mod, .entryPoint = i == 0 ? "cs_before" : "cs_after"}};
      sProbe.pipe[i] = ctx.device.CreateComputePipeline(&cd);
    }
    const wgpu::TextureDescriptor td{.label = "Remake event filters check (no mask)",
                                     .usage = wgpu::TextureUsage::TextureBinding,
                                     .size = {1, 1, 1},
                                     .format = kXw};
    sProbe.none = ctx.device.CreateTexture(&td);
    sProbe.noneV = sProbe.none ? sProbe.none.CreateView() : wgpu::TextureView{};
  }
  if (!sProbe.layout || !sProbe.pipe[which] || !sProbe.noneV) {
    return;
  }
  const wgpu::BindGroupEntry e[3] = {
      {.binding = 0, .textureView = hdr},
      {.binding = 1, .textureView = mask ? mask : sProbe.noneV},
      rstap::groupEntry(2, ctx.device, sEvfTap),
  };
  const wgpu::BindGroupDescriptor gd{.layout = sProbe.layout, .entryCount = 3, .entries = e};
  const wgpu::ComputePassDescriptor cp{.label = "Remake event filters check probe"};
  const wgpu::ComputePassEncoder pass = cmd.BeginComputePass(&cp);
  pass.SetPipeline(sProbe.pipe[which]);
  pass.SetBindGroup(0, ctx.device.CreateBindGroup(&gd), 0, nullptr);
  pass.DispatchWorkgroups(1);
  pass.End();
}

void checkEvfTap(const float* rec) {
  rstap::Term fill[4] = {{"evf fill mask test"}, {"evf fill output"}, {"evf fill hdr after"}, {"evf fill xw.b"}};
  rstap::Term rad[3] = {{"evf radial taps"}, {"evf radial blur"}, {"evf radial composite"}};
  rstap::Term fb[2] = {{"evf feedback rate"}, {"evf feedback blend"}};
  rstap::Term dist[2] = {{"evf distort falloff"}, {"evf distort v0"}};
  // (the HDR frame and the bloom mask are half floats: their terms at half precision)
  for (int i = 2; i < 4; i++) {
    fill[i].abs = 1e-4;
    fill[i].rel = 2e-3;
  }
  dist[1].abs = 1e-4; // (the GPU's sin and cos)
  int nFill = 0, nRad = 0, nFb = 0, nDist = 0;
  for (int px = 0; rec != nullptr && px < 16; px++) {
    const float* r = rec + px * kEvfTapVec4s * 4;
    auto v4 = [&](int i) { return r + i * 4; };
    auto V = [&](const float* f) { return v3(f[0], f[1], f[2]); };
    // ---- the HDR fill (its own record, the probes' before and after at the same pixel) ----
    if (v4(38)[3] > 0.5f && v4(47)[3] > 0.5f && v4(48)[3] > 0.5f) {
      nFill++;
      const float* fc = v4(41); // linear rgb, w
      const float* fp = v4(42); // type (0 brightness), mask mode, the mark
      const bool same = v4(38)[0] == v4(47)[0] && v4(38)[1] == v4(47)[1];
      fill[0].cmp1(same ? 1.0f : 0.0f, 1.0f); // (the fill's pixel is the probe's)
      const bool marked = int(std::lround(v4(38)[2] * 255.0f)) == int(std::lround(fp[2]));
      const bool masked = marked != (fp[1] > 0.5f);
      fill[0].cmp1(v4(39)[0], marked ? 1.0f : 0.0f);
      fill[0].cmp1(v4(39)[1], masked ? 1.0f : 0.0f);
      const bool bright = fp[0] < 0.5f;
      const float want[4] = {bright ? fc[3] : fc[0], bright ? fc[3] : fc[1], bright ? fc[3] : fc[2],
                             bright ? 1.0f : fc[3]};
      fill[1].cmp(v4(40), want, 4);
      const float* b = v4(43);
      const float* a = v4(44);
      V3 out = V(b);
      if (!masked) {
        out = bright ? brightnessPixel(V(b), fc[3]) : eventColorExposed(V(b), V(fc), fc[3]);
      }
      fill[2].cmp(a, &out.x, 3);
      fill[2].cmp1(a[3], b[3]); // (the frame's alpha kept)
      if (v4(47)[2] > 0.5f) {
        const float m = !masked && !bright ? bloomMaskAfterFill(v4(45)[2], fc[3]) : v4(45)[2];
        fill[3].cmp1(v4(46)[2], m);
      }
    }
    // ---- the radial blur ----
    if (v4(1)[3] > 0.5f) {
      nRad++;
      const V2 uv = v2(v4(0)[0], v4(0)[1]), c = v2(v4(0)[2], v4(0)[3]);
      const float R = v4(1)[0], A = v4(1)[1];
      const int n = std::max(int(v4(1)[2] + 0.5f), 1);
      for (int k = 0; k < std::min(n, 16); k++) {
        const V2 t = radialTap(uv, c, R, n, k);
        const float* q = v4(21 + k / 2) + ((k & 1) != 0 ? 2 : 0);
        const float want[2] = {t.x, t.y};
        rad[0].cmp(q, want, 2);
      }
      if (n <= 16) {
        int call = 0;
        const V3 blur = radialBlur(uv, c, R, n, [&](V2) { return V(v4(5 + call++)); });
        rad[1].cmp(v4(4), &blur.x, 3);
      }
      const V3 o = radialComposite(V(v4(4)), V(v4(2)), A);
      rad[2].cmp(v4(3), &o.x, 3);
      rad[2].cmp1(v4(3)[3], v4(2)[3]);
    }
    // ---- the feedback blur ----
    if (v4(30)[3] > 0.5f) {
      nFb++;
      Feedback f;
      f.msec = int(std::lround(v4(29)[1]));
      f.mode = int(std::lround(v4(29)[2]));
      f.elapsed = v4(29)[3];
      f.active = true;
      fb[0].cmp1(v4(29)[0], feedbackRate(f));
      const V3 o = feedbackBlend(V(v4(30)), V(v4(31)), v4(29)[0]);
      fb[1].cmp(v4(32), &o.x, 3);
      fb[1].cmp1(v4(32)[3], v4(31)[3]);
    }
    // ---- the distortion ----
    if (v4(33)[3] > 0.5f) {
      nDist++;
      const V2 uv = v2(v4(33)[0], v4(33)[1]);
      const float* d0 = v4(34);
      const float* d1 = v4(35);
      const float* d2 = v4(36); // angle, speed x T, q
      const float fo = distortionFalloff(uv, d0[0], d0[1], d0[2], d0[3]);
      dist[0].cmp1(v4(33)[2], fo);
      const V2 q = distortV0(uv, d1[0], d1[1], d2[1], d1[3], d2[0], v4(33)[2]);
      const float want[2] = {q.x, q.y};
      dist[1].cmp(d2 + 2, want, 2);
    }
  }
  rstap::report("evf fill", fill, nFill);
  rstap::report("evf radial blur", rad, nRad);
  rstap::report("evf feedback blur", fb, nFb);
  rstap::report("evf distortion", dist, nDist);
}

std::mutex sGpuMutex;
wgpu::BindGroupLayout sPostLayout, sBlitLayout, sFillLayout;
wgpu::ShaderModule sBaseMod, sDistMod, sMonMod, sBlitMod, sFillMod;
wgpu::Sampler sLin, sRep;

wgpu::ShaderModule moduleOf(const wgpu::Device& dev, const std::string& code, const char* label) {
  wgpu::ShaderSourceWGSL source{};
  source.code = code.c_str();
  const wgpu::ShaderModuleDescriptor md{.nextInChain = &source, .label = label};
  return dev.CreateShaderModule(&md);
}

// (main thread, under sGpuMutex) the layouts, modules and samplers every pass shares
void ensureShared(const wgpu::Device& dev) {
  if (sPostLayout) {
    return;
  }
  {
    wgpu::BindGroupLayoutEntry e[6] = {};
    e[0] = {.binding = 0,
            .visibility = wgpu::ShaderStage::Fragment,
            .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(PostU)}};
    e[5] = rstap::layoutEntry(5); // (the check's tap)
    for (uint32_t b = 1; b <= 2; b++) {
      e[b] = {.binding = b,
              .visibility = wgpu::ShaderStage::Fragment,
              .texture = {.sampleType = wgpu::TextureSampleType::Float, .viewDimension = wgpu::TextureViewDimension::e2D}};
    }
    for (uint32_t b = 3; b <= 4; b++) {
      e[b] = {.binding = b, .visibility = wgpu::ShaderStage::Fragment, .sampler = {.type = wgpu::SamplerBindingType::Filtering}};
    }
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake event filters", .entryCount = 6, .entries = e};
    sPostLayout = dev.CreateBindGroupLayout(&ld);
  }
  {
    wgpu::BindGroupLayoutEntry e{.binding = 0,
                                 .visibility = wgpu::ShaderStage::Fragment,
                                 .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                                             .viewDimension = wgpu::TextureViewDimension::e2D}};
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake event filters back", .entryCount = 1, .entries = &e};
    sBlitLayout = dev.CreateBindGroupLayout(&ld);
  }
  {
    wgpu::BindGroupLayoutEntry e[3] = {};
    e[0] = {.binding = 0,
            .visibility = wgpu::ShaderStage::Fragment,
            .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(FillU)}};
    e[2] = rstap::layoutEntry(2); // (the check's tap)
    e[1] = {.binding = 1,
            .visibility = wgpu::ShaderStage::Fragment,
            .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                        .viewDimension = wgpu::TextureViewDimension::e2D}};
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake event filter", .entryCount = 3, .entries = e};
    sFillLayout = dev.CreateBindGroupLayout(&ld);
  }
  const std::string head = std::string(kPrelude) + kPostHead;
  // (one module per filter family: a shader the device refuses turns off only its own passes)
  sBaseMod = moduleOf(dev, head + kTapFn + kPostBase, "Remake event filters");
  sDistMod = moduleOf(dev, head + kTapFn + kPostDist, "Remake distortion filter");
  sMonMod = moduleOf(dev, head + kTapFn + kPostMon, "Remake monitor filter");
  sBlitMod = moduleOf(dev, std::string(kPrelude) + kBlit, "Remake event filters back");
  sFillMod = moduleOf(dev, std::string(kPrelude) + kFill + kTapFn, "Remake event filter");
  // (the SDK default the radial blur's object samples with: clamped, all linear; the monitor's Repeat)
  const wgpu::SamplerDescriptor ls{
      .label = "Remake event filters",
      .addressModeU = wgpu::AddressMode::ClampToEdge,
      .addressModeV = wgpu::AddressMode::ClampToEdge,
      .addressModeW = wgpu::AddressMode::ClampToEdge,
      .magFilter = wgpu::FilterMode::Linear,
      .minFilter = wgpu::FilterMode::Linear,
      .mipmapFilter = wgpu::MipmapFilterMode::Linear,
  };
  sLin = dev.CreateSampler(&ls);
  wgpu::SamplerDescriptor rs = ls;
  rs.label = "Remake monitor filter";
  rs.addressModeU = wgpu::AddressMode::Repeat;
  rs.addressModeV = wgpu::AddressMode::Repeat;
  sRep = dev.CreateSampler(&rs);
}

aurora::gfx::RenderTargetLayout oneTarget(uint64_t key, wgpu::TextureFormat fmt) {
  aurora::gfx::RenderTargetLayout l{};
  l.key = key;
  l.colorAttachmentCount = 1;
  l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
  l.colorAttachments[0].format = fmt;
  l.depthStencilFormat = wgpu::TextureFormat::Undefined;
  l.sampleCount = 1;
  return l;
}
const aurora::gfx::RenderTargetLayout& postLayout() {
  static const aurora::gfx::RenderTargetLayout lay = oneTarget(0x5245564650535431ull, kWork); // ("REVFPST1")
  return lay;
}
const aurora::gfx::RenderTargetLayout& fillLayout(bool withMask) {
  static const aurora::gfx::RenderTargetLayout one = oneTarget(0x5245564648445231ull, kHdr); // ("REVFHDR1")
  static const aurora::gfx::RenderTargetLayout two = [] {
    aurora::gfx::RenderTargetLayout l = oneTarget(0x5245564648445232ull, kHdr); // ("REVFHDR2")
    l.colorAttachmentCount = 2;
    l.colorAttachments[1].format = kXw;
    return l;
  }();
  return withMask ? two : one;
}

wgpu::RenderPipeline postBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  static const char* const kEntry[kPvCount] = {"fs_decode", "fs_distort", "fs_radial", "fs_feedback", "fs_fill",
                                               "fs_monitor"};
  if (variant < 0 || variant >= kPvCount) {
    return {};
  }
  const wgpu::ShaderModule& mod = variant == kPvDistort ? sDistMod : variant == kPvMonitor ? sMonMod : sBaseMod;
  const wgpu::ColorTargetState target{.format = kWork};
  const wgpu::FragmentState fragment{.module = mod, .entryPoint = kEntry[variant], .targetCount = 1, .targets = &target};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sPostLayout};
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake event filters",
      .layout = dev.CreatePipelineLayout(&pld),
      .vertex = {.module = mod, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sPostCache{"remake_event_filters", postBuild};

// (in the scene's pass: its layout's targets, the colour only written, its depth left as it is)
wgpu::RenderPipeline blitBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout& lay, int) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  wgpu::ColorTargetState targets[aurora::gfx::MaxColorAttachments]{};
  const uint32_t count = std::max<uint32_t>(lay.colorAttachmentCount, 1);
  for (uint32_t i = 0; i < count && i < aurora::gfx::MaxColorAttachments; ++i) {
    targets[i].format = lay.colorAttachments[i].format;
    targets[i].writeMask =
        i == aurora::gfx::SceneColorAttachmentIndex ? wgpu::ColorWriteMask::All : wgpu::ColorWriteMask::None;
  }
  const wgpu::FragmentState fragment{.module = sBlitMod, .entryPoint = "fs_blit", .targetCount = count, .targets = targets};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sBlitLayout};
  const wgpu::DepthStencilState depth{
      .format = lay.depthStencilFormat,
      .depthWriteEnabled = wgpu::OptionalBool::False,
      .depthCompare = wgpu::CompareFunction::Always,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake event filters back",
      .layout = dev.CreatePipelineLayout(&pld),
      .vertex = {.module = sBlitMod, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .depthStencil = lay.depthStencilFormat != wgpu::TextureFormat::Undefined ? &depth : nullptr,
      .multisample = {.count = std::max<uint32_t>(lay.sampleCount, 1), .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sBlitCache{"remake_event_filters_back", blitBuild};

// EventFilter's fills on the HDR frame (and the bloom mask with variants 2 / 3): colour by preset 1, brightness by
// the multiply; the frame's alpha (the room light's pixel classes) kept
wgpu::RenderPipeline fillBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  if (variant < 0 || variant >= kFvCount) {
    return {};
  }
  const bool bright = variant == kFvBright1 || variant == kFvBright2;
  const bool two = variant >= kFvColor2;
  using BC = decltype(wgpu::BlendState::color);
  const BC keepA{.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::Zero,
                   .dstFactor = wgpu::BlendFactor::One};
  const BC over{.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::SrcAlpha,
                  .dstFactor = wgpu::BlendFactor::OneMinusSrcAlpha};
  const BC mul{.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::Zero,
                 .dstFactor = wgpu::BlendFactor::Src};
  const wgpu::BlendState hdrBlend{.color = bright ? mul : over, .alpha = keepA};
  const wgpu::BlendState maskBlend{.color = over, .alpha = keepA};
  wgpu::ColorTargetState targets[2] = {
      {.format = kHdr, .blend = &hdrBlend, .writeMask = wgpu::ColorWriteMask::All},
      {.format = kXw, .blend = &maskBlend, .writeMask = bright ? wgpu::ColorWriteMask::None : wgpu::ColorWriteMask::Blue},
  };
  const wgpu::FragmentState fragment{
      .module = sFillMod, .entryPoint = two ? "fs_fill2" : "fs_fill1", .targetCount = two ? 2u : 1u, .targets = targets};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sFillLayout};
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake event filter",
      .layout = dev.CreatePipelineLayout(&pld),
      .vertex = {.module = sFillMod, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sFillCache{"remake_event_filter", fillBuild};

// (render worker only) the work targets: two to ping-pong, the feedback blur's capture, the monitor's history
struct Work {
  uint32_t w = 0, h = 0;
  wgpu::Texture t[4];
  wgpu::TextureView v[4];
  bool captureOk = false, historyOk = false;
  unsigned resetGen = 0;
} sW;
static std::atomic<unsigned> sResetGen{0};
wgpu::TextureView sOut; // (the chain's result for the draw that follows its task)
wgpu::Buffer sFillBuf;

bool workTargets(const wgpu::Device& dev, uint32_t w, uint32_t h) {
  if (sW.t[0] && sW.w == w && sW.h == h) {
    return true;
  }
  sW = {};
  static const char* const kLabel[4] = {"Remake event filters A", "Remake event filters B",
                                        "Remake feedback blur capture", "Remake monitor history"};
  for (int i = 0; i < 4; i++) {
    const wgpu::TextureDescriptor td{
        .label = kLabel[i],
        .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding |
                 wgpu::TextureUsage::CopySrc | wgpu::TextureUsage::CopyDst,
        .size = {w, h, 1},
        .format = kWork,
    };
    sW.t[i] = dev.CreateTexture(&td);
    sW.v[i] = sW.t[i] ? sW.t[i].CreateView() : wgpu::TextureView{};
    if (!sW.v[i]) {
      sW = {};
      return false;
    }
  }
  sW.w = w;
  sW.h = h;
  return true;
}

void copyWhole(const wgpu::CommandEncoder& cmd, const wgpu::Texture& from, const wgpu::Texture& to, uint32_t w,
               uint32_t h) {
  const wgpu::TexelCopyTextureInfo a{.texture = from};
  const wgpu::TexelCopyTextureInfo b{.texture = to};
  const wgpu::Extent3D size{w, h, 1};
  cmd.CopyTextureToTexture(&a, &b, &size);
}

// (render worker) the passes after the tone map, into our work targets
void postTask(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const void* data,
              size_t size, void*) {
  sOut = {};
  if (size != sizeof(PostPayload)) {
    return;
  }
  PostPayload pp;
  std::memcpy(&pp, data, sizeof(pp));
  const wgpu::TextureView snap = wgpu::TextureView::Acquire(pp.snap);
  wgpu::BindGroupLayout layout;
  wgpu::Sampler lin, rep;
  {
    std::lock_guard lock{sGpuMutex};
    layout = sPostLayout;
    lin = sLin;
    rep = sRep;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = postLayout();
  wgpu::RenderPipeline pl[kPvCount];
  for (int v = 0; v < kPvCount; v++) {
    pl[v] = sPostCache.get(dc, v);
  }
  if (!snap || !layout || !lin || !pl[kPvDecode] || !workTargets(ctx.device, pp.w, pp.h)) {
    return;
  }
  if (const unsigned rg = sResetGen.load(std::memory_order_acquire); sW.resetGen != rg) {
    sW.resetGen = rg;
    sW.captureOk = false;
    sW.historyOk = false;
  }
  auto pass = [&](int variant, const wgpu::TextureView& src, const wgpu::TextureView& aux, int dst, const char* label) {
    const wgpu::BindGroupEntry e[6] = {
        {.binding = 0, .buffer = ctx.uniformBuffer, .offset = pp.uni.offset, .size = sizeof(PostU)},
        {.binding = 1, .textureView = src},
        {.binding = 2, .textureView = aux},
        {.binding = 3, .sampler = lin},
        {.binding = 4, .sampler = rep},
        rstap::groupEntry(5, ctx.device, sEvfTap),
    };
    const wgpu::BindGroupDescriptor gd{.layout = layout, .entryCount = 6, .entries = e};
    const wgpu::RenderPassColorAttachment att{
        .view = sW.v[dst], .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
    const wgpu::RenderPassDescriptor rp{.label = label, .colorAttachmentCount = 1, .colorAttachments = &att};
    const wgpu::RenderPassEncoder p = cmd.BeginRenderPass(&rp);
    p.SetPipeline(pl[variant]);
    p.SetBindGroup(0, ctx.device.CreateBindGroup(&gd), 0, nullptr);
    p.Draw(3);
    p.End();
  };
  int cur = 0;
  rstap::before(cmd, sEvfTap); // (the check's tap: the distortion, the radial and feedback blurs write it)
  // (the 2D textures a pass doesn't read stand in for its aux)
  pass(kPvDecode, snap, sW.v[2], cur, "Remake event filters decode");
  auto step = [&](int variant, const wgpu::TextureView& aux, const char* label) {
    if (!pl[variant]) {
      return;
    }
    pass(variant, sW.v[cur], aux, 1 - cur, label);
    cur = 1 - cur;
  };
  if (pp.flags & kPfDist) {
    step(kPvDistort, sW.v[2], "Remake distortion filter");
  }
  if (pp.flags & kPfRadial) {
    step(kPvRadial, sW.v[2], "Remake radial blur");
  }
  if ((pp.flags & kPfFbBlend) && sW.captureOk) {
    step(kPvFeedback, sW.v[2], "Remake feedback blur");
  }
  if (pp.flags & kPfFbCapture) {
    copyWhole(cmd, sW.t[cur], sW.t[2], pp.w, pp.h);
    sW.captureOk = true;
  }
  if (pp.flags & kPfFill) {
    step(kPvFill, snap, "Remake event filter after the tone map");
  }
  if (pp.flags & kPfMon) {
    if (!sW.historyOk) {
      // (no history yet: the frame itself, so a blur alpha of 0 or 1 reads the same picture)
      copyWhole(cmd, sW.t[cur], sW.t[3], pp.w, pp.h);
    }
    step(kPvMonitor, sW.v[3], "Remake monitor filter");
    if (pp.flags & kPfMonHist) {
      copyWhole(cmd, sW.t[cur], sW.t[3], pp.w, pp.h);
      sW.historyOk = true;
    }
  }
  sOut = sW.v[cur];
}

// (render worker, in the scene's pass right after the task) the chain's result over the toned frame
void blitDraw(const aurora::gfx::DrawContext& ctx, const wgpu::RenderPassEncoder& pass, const void*, size_t, void*) {
  const wgpu::TextureView out = std::move(sOut);
  sOut = {};
  const auto pipeline = sBlitCache.get(ctx);
  wgpu::BindGroupLayout layout;
  {
    std::lock_guard lock{sGpuMutex};
    layout = sBlitLayout;
  }
  if (!out || !pipeline || !layout) {
    return;
  }
  const wgpu::BindGroupEntry e{.binding = 0, .textureView = out};
  const wgpu::BindGroupDescriptor gd{.layout = layout, .entryCount = 1, .entries = &e};
  pass.SetPipeline(pipeline);
  pass.SetBindGroup(0, ctx.device.CreateBindGroup(&gd), 0, nullptr);
  pass.Draw(3);
}

aurora::gfx::EncoderTaskId sPostTask = aurora::gfx::InvalidEncoderTask;
aurora::gfx::DrawTypeId sBlitType = aurora::gfx::InvalidDrawType;
bool sTypesTried = false;

bool ensureTypes() {
  if (!sTypesTried) {
    sTypesTried = true;
    sPostTask = aurora::gfx::register_encoder_task_type({.label = "Remake event filters", .callback = postTask});
    sBlitType = aurora::gfx::register_draw_type({.label = "Remake event filters back", .draw = blitDraw});
    if (sPostTask == aurora::gfx::InvalidEncoderTask || sBlitType == aurora::gfx::InvalidDrawType) {
      SDL_Log("remake event filters: no encoder tasks or custom draws here: off for this run");
    }
  }
  return sPostTask != aurora::gfx::InvalidEncoderTask && sBlitType != aurora::gfx::InvalidDrawType;
}

// (game thread) the pipelines asked for ahead of their first use (built on the main thread at the frame's end)
void prewarm() {
  aurora::gfx::DrawContext dc{};
  dc.layout = postLayout();
  for (int v = 0; v < kPvCount; v++) {
    sPostCache.get(dc, v);
  }
  for (int v = 0; v < kFvCount; v++) {
    dc.layout = fillLayout(v >= kFvColor2);
    sFillCache.get(dc, v);
  }
  dc.layout = aurora::gfx::scene_render_target_layout();
  sBlitCache.get(dc);
}

} // namespace

// =====================================================================================================================
// room_light.cpp's hooks
// =====================================================================================================================
// (game thread, each compose of the HDR frame, before its task is pushed) the clock advanced, this frame's HDR fill
// handed to the task; true while a filter hides the room's depth of field (BeginFilter's HIDE_BY_LAYER on the DOF)
bool roomEvfBegin(float exposure) {
  if (!live()) {
    return false;
  }
  const unsigned r = portRemakeEvfRetrace();
  const float units = sS.haveRetrace ? float(std::min<unsigned>(r - sS.lastRetrace, 600u)) : 0.0f;
  sS.lastRetrace = r;
  sS.haveRetrace = true;
  sS.exposure = exposure > 0 ? exposure : 1.0f;
  tick(units);
  prewarm();
  HdrFill f;
  const Layer& l = sS.ef.layer[0];
  // (0x8e in modes 0, 1 and 4+, 0x80 in 1 and 4+: one draw here; 0x8f's mode 3 is the battle's monochrome)
  const bool at = drawStageAt(sS.ef, kPt8e) >= 0 || drawStageAt(sS.ef, kPt80) >= 0;
  if (at && !passModeLdr(sS.ef.passMode) && sS.ef.passMode != 3 &&
      (l.fillType == kFillColor || l.fillType == kFillBrightness)) {
    const LayerParams p = layerParams(l);
    f.on = l.fillType == kFillBrightness ? p.w != 1.0f : p.w != 0.0f;
    f.type = l.fillType;
    f.rgb[0] = p.rgb.x;
    f.rgb[1] = p.rgb.y;
    f.rgb[2] = p.rgb.z;
    f.w = p.w;
    f.maskMode = sS.ef.maskMode;
  }
  {
    std::lock_guard lock{sFillMutex};
    sFill = f;
  }
  return sS.ef.dofHidden;
}

// (render worker, room_light.cpp's HDR task right after the deferred light) EventFilter's fill over the HDR frame;
// sceneColor the scene's colour snapshot (its alpha the marks)
void roomEvfHdr(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                const wgpu::TextureView& hdr, const wgpu::TextureView& sceneColor, uint32_t w, uint32_t h) {
  // (the check, once a frame: the last frame's filters' records, copied while a filter is active)
  rstap::after(cmd, sEvfTap, checkEvfTap);
  HdrFill f;
  {
    std::lock_guard lock{sFillMutex};
    f = sFill;
  }
  if (!f.on || !hdr || !sceneColor || !live()) {
    return;
  }
  const wgpu::TextureView mask = roomDeferredBloomMask(w, h);
  const bool bright = f.type == kFillBrightness;
  const bool two = bool(mask) && !bright;
  const int variant = two ? kFvColor2 : bright ? kFvBright1 : kFvColor1;
  aurora::gfx::DrawContext dc{};
  dc.layout = fillLayout(two);
  const auto pipeline = sFillCache.get(dc, variant);
  wgpu::BindGroupLayout layout;
  {
    std::lock_guard lock{sGpuMutex};
    layout = sFillLayout;
  }
  if (!pipeline || !layout) {
    return;
  }
  if (!sFillBuf) {
    const wgpu::BufferDescriptor bd{
        .label = "Remake event filter", .usage = wgpu::BufferUsage::Uniform | wgpu::BufferUsage::CopyDst, .size = sizeof(FillU)};
    sFillBuf = ctx.device.CreateBuffer(&bd);
    if (!sFillBuf) {
      return;
    }
  }
  FillU fu{};
  fu.c[0] = f.rgb[0];
  fu.c[1] = f.rgb[1];
  fu.c[2] = f.rgb[2];
  fu.c[3] = f.w;
  fu.p[0] = bright ? 0.0f : 1.0f;
  fu.p[1] = f.maskMode == 1 ? 1.0f : 0.0f;
  fu.p[2] = float(kMaskAlpha);
  ctx.queue.WriteBuffer(sFillBuf, 0, &fu, sizeof(fu));
  const wgpu::BindGroupEntry e[3] = {
      {.binding = 0, .buffer = sFillBuf, .offset = 0, .size = sizeof(FillU)},
      {.binding = 1, .textureView = sceneColor},
      rstap::groupEntry(2, ctx.device, sEvfTap),
  };
  const wgpu::BindGroupDescriptor gd{.layout = layout, .entryCount = 3, .entries = e};
  rstap::before(cmd, sEvfTap); // (the check's tap: the fill writes it; the probes read the frame around it)
  evfProbe(ctx, cmd, hdr, mask, 0);
  const wgpu::RenderPassColorAttachment att[2] = {
      {.view = hdr, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store},
      {.view = mask, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store},
  };
  const wgpu::RenderPassDescriptor rp{.label = "Remake event filter", .colorAttachmentCount = two ? 2u : 1u, .colorAttachments = att};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetPipeline(pipeline);
  pass.SetBindGroup(0, ctx.device.CreateBindGroup(&gd), 0, nullptr);
  pass.Draw(3);
  pass.End();
  evfProbe(ctx, cmd, hdr, mask, 1);
}

// (game thread, right after the HDR frame's tone step was pushed into the scene's pass) the filters after the tone
// map: the toned frame resolved, our task, the result drawn back
void roomEvfAfterTone(uint32_t w, uint32_t h) {
  if (!live()) {
    return;
  }
  sS.composeFrame = aurora::gfx::current_frame();
  sS.composed = true;
  uint8_t flags = 0;
  PostU u{};
  u.size[0] = float(w);
  u.size[1] = float(h);
  u.size[2] = w > 0 ? 1.0f / float(w) : 0.0f;
  u.size[3] = h > 0 ? 1.0f / float(h) : 0.0f;
  // the distortion (no trigger reaches it in the pilots; its state is kept for the scripts that set it)
  if (distortionDraws(sS.dist) && !sS.dist.clipYZ) {
    const DistortionConsts k = distortionConsts(sS.dist);
    std::memcpy(u.d, k.c, sizeof(u.d));
    u.dt[0] = speedTime(sS.dist.speed, sS.clock);
    flags |= kPfDist;
  }
  if (sS.rb.shown && sS.rb.radius != 0.0f && sS.rb.alpha != 0.0f) {
    u.rad[0] = sS.rb.cx;
    u.rad[1] = sS.rb.cy;
    u.rad[2] = sS.rb.radius;
    u.rad[3] = sS.rb.alpha;
    u.radn[0] = float(std::max(sS.rb.sampling, 1));
    flags |= kPfRadial;
  }
  if (sS.fb.active) {
    u.dt[1] = float(sS.fb.msec); // (the check's: the rate's inputs as feedbackDraw reads them)
    u.dt[2] = float(sS.fb.mode);
    u.dt[3] = sS.fb.elapsed;
    const FeedbackDraw d = feedbackDraw(sS.fb);
    u.radn[1] = d.rate;
    flags |= (d.blend ? kPfFbBlend : 0) | (d.capture ? kPfFbCapture : 0);
  }
  {
    const Layer& l = sS.ef.layer[0];
    if (drawStageAt(sS.ef, kPtD1) >= 0 && (l.fillType == kFillColor || l.fillType == kFillBrightness)) {
      const LayerParams p = layerParams(l);
      // (event_color divides by E, and nothing after 0xd1 multiplies it back)
      const float k = l.fillType == kFillColor ? 1.0f / sS.exposure : 1.0f;
      u.fill[0] = p.rgb.x * k;
      u.fill[1] = p.rgb.y * k;
      u.fill[2] = p.rgb.z * k;
      u.fill[3] = p.w;
      u.fillp[0] = l.fillType == kFillColor ? 1.0f : 0.0f;
      u.fillp[1] = sS.ef.maskMode == 1 ? 1.0f : 0.0f;
      u.fillp[2] = float(kMaskAlpha);
      flags |= kPfFill;
    }
  }
  if (sS.mon.shown) {
    const MonitorConsts k = monitorConsts(sS.mon);
    std::memcpy(u.m[0], k.ca, sizeof(k.ca));
    u.m[1][0] = k.blurAlpha;
    u.m[1][1] = k.saturation;
    u.m[1][2] = k.value;
    u.m[1][3] = k.scanAlpha;
    u.m[2][0] = k.scanCount;
    u.m[2][1] = float(std::fmod(sS.clock * double(k.scanSpeed), 1.0));
    u.m[2][2] = k.noiseAlpha;
    u.m[2][3] = k.barAlpha;
    u.m[3][0] = k.scrollSpeed;
    u.m[3][1] = k.scrollTime;
    u.m[3][2] = k.scrollThreshold;
    u.m[3][3] = k.curveRate;
    u.m[4][0] = k.scrollElapsed;
    u.m[4][1] = float(sS.clock);
    flags |= kPfMon;
    if (sS.mon.blurOn) {
      flags |= kPfMonHist;
      sS.mon.history = true;
    }
  }
  if (flags == 0 || !ensureTypes() || w == 0 || h == 0) {
    return;
  }
  aurora::gfx::ResolvedTargets snap;
  if (!aurora::gfx::resolve_pass({.color = true, .depth = false, .normal = false}, snap) || !snap.color ||
      snap.width != w || snap.height != h) {
    return;
  }
  PostPayload pp;
  pp.uni = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&u), sizeof(u));
  if (pp.uni.size == 0) {
    aurora::gfx::take_push_full();
    return;
  }
  pp.snap = snap.color.Get();
  wgpuTextureViewAddRef(pp.snap);
  pp.w = uint16_t(std::min<uint32_t>(w, 0xFFFFu));
  pp.h = uint16_t(std::min<uint32_t>(h, 0xFFFFu));
  pp.flags = flags;
  if (!aurora::gfx::push_encoder_task(sPostTask, &pp, sizeof(pp))) {
    wgpuTextureViewRelease(pp.snap);
    return;
  }
  BlitPayload bp;
  bp.frame = aurora::gfx::current_frame();
  aurora::gfx::push_custom_draw(sBlitType, &bp, sizeof(bp));
}

// =====================================================================================================================
// the game's side (port/include/port/remake_evf.h)
// =====================================================================================================================
extern "C" {

void portRemakeEvfCmd(int cmd, float a, float b, float c) {
  if (!live() && cmd != PORT_EVF_RESET) {
    return;
  }
  switch (cmd) {
  case PORT_EVF_STAR_WHITE_ON:
    // gor_01 starstone_white_start: BeginFilterKeepEffectScene, mask mode 1, the seven stones masked, white at 1
    beginFilter(sS.ef);
    sS.ef.maskMode = 1;
    sS.ef.masks = true;
    sS.starMasks = true;
    filterFillColor(sS.ef, 0, 1, 1, 1);
    filterFillAlpha(sS.ef, 0, 1);
    sS.whiteEnding = false;
    sS.whiteT = 0;
    break;
  case PORT_EVF_STAR_WHITE_OFF:
    // starstone_white_end: LINEAR 1 -> 0 over 60 units, then EndFilter
    if (sS.ef.shown && sS.starMasks) {
      sS.whiteEnding = true;
      sS.whiteT = 0;
    }
    break;
  case PORT_EVF_BATTLE_BLUR:
    radialEnable(sS.rb);
    sS.rb.cx = a;
    sS.rb.cy = b;
    sS.rbR = c;
    sS.rb.radius = battleBlurRadius(0.0f, c);
    sS.rbMode = 1;
    sS.rbT = 0;
    sS.rbFresh = true;
    break;
  case PORT_EVF_BLUR_PULSE:
    // (the scene's Enable: centre (0.5, 0.5), alpha 0.8, sampling 8; the pulse sets the radius)
    if (!sS.rb.shown || sS.rbMode != 2) {
      radialEnable(sS.rb);
    }
    sS.rb.radius = pulseRadius(0.0f);
    sS.rbMode = 2;
    sS.rbT = 0;
    sS.rbFresh = true;
    break;
  case PORT_EVF_FEEDBACK_ON:
    feedbackOn(sS.fb, std::max(int(std::lround(a)), 0), b != 0.0f ? 1 : 0);
    break;
  case PORT_EVF_FEEDBACK_OFF:
    feedbackStop(sS.fb);
    break;
  case PORT_EVF_RESET: {
    const unsigned r = sS.lastRetrace;
    const bool have = sS.haveRetrace;
    sS = State{};
    sS.lastRetrace = r;
    sS.haveRetrace = have;
    sResetGen.fetch_add(1, std::memory_order_release);
    break;
  }
  default:
    break;
  }
}

int portRemakeEvfFeedbackOwns(void) {
  return live() && sS.fb.active && recent() ? 1 : 0;
}

int portRemakeEvfMarkWanted(int what) {
  if (!live() || !recent() || !sS.ef.shown || !sS.ef.masks) {
    return 0;
  }
  return what == PORT_EVF_MARK_STARSTONE && sS.starMasks ? 1 : 0;
}

unsigned char portRemakeEvfMaskAlpha(void) {
  return kMaskAlpha;
}

} // extern "C"
