// The remake look's post chain after the light (room_post.h), as the remake's frame runs it: the screen fog after
// the deferred light and its decals, before the forward draws; the depth of field after the forward draws, before
// the bloom (room_light.cpp); the tone map with the vignette; the pre-HUD filter (brightness, sharpen, sRGB encode);
// FXAA on the encoded frame before the HUD. Every formula is port/include/port/remake_post_math.h's, mirrored in the
// WGSL below. Our HDR frame holds exposed light (the light pass writes x 2^bias), so the fog's colour is exposed
// here and the tone map does not expose again. Aurora only.
#include "room_post.h"

#include <aurora/gfx.hpp>
#include <webgpu/webgpu_cpp.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>

#include "port/remake_post_math.h"
#include "port/room_deferred.h"
#include "port/worker_pipelines.h"
#include "room_post_check.h" // (the check gate's taps, $TTYD_REMAKE_DEFERRED_CHECK)

// (room_light.cpp) its uniform block's WGSL (struct U at group 0 binding 0, VsOut, vs_main, the encodes) and size
const char* roomLightUniformWgsl();
uint64_t roomLightUniformSize();

// (room_deferred.cpp, the character passes) the player's silhouette fill's alpha over the tonemapped frame, or none
wgpu::TextureView roomDeferredSilhouette(uint32_t w, uint32_t h);

namespace {

constexpr wgpu::TextureFormat kHdr = wgpu::TextureFormat::RGBA16Float; // (room_light.cpp's kHdrFormat)
constexpr wgpu::TextureFormat kCoc = wgpu::TextureFormat::RG16Float;   // (key, coc)
constexpr wgpu::TextureFormat kLdr = wgpu::TextureFormat::RGB10A2Unorm; // the tone map's and the pre-HUD's frames

// the post block's rows (RoomPostU; the WGSL's P_* below)
enum : int {
  kPRoom = 0, // 0..2: rows, the remake room's point = this x (view point, 1)
  kPEye = 3,  // the remake camera's eye in the room
  kPFog = 4,  // 4..10: the fog's rows 0..6
  kPFogM = 11, // x: the program's bits (1 distance, 2 height), y: 1 laid over (else added)
  kPFogC = 12, // the fog's colour x intensity x the exposure
  kPDof0 = 13, // the depth of field's row 0
  kPDof1 = 14, // row 1: the camera's near and far (remake units), blurSize, farStart x 1.4142
  kPDofM = 15, // x: on, y: the far-only box, z, w: our pixels per remake pixel (its 1600 x 900)
  kPDofK = 16, // x: the key's scale (1 / the camera's far, view units)
  kPBloom = 17, // x: bloomWanted, y: isMaskBinarization (room_light.cpp's bright pass)
  kPHud = 18,   // x: the brightness strength s, y: the sharpen's program (0 none, 1, 3 the limit), z: the limit
  kPFxaa = 19,  // x: on
};

constexpr const char* kCommon = R"(
const P_EYE = 3;
const P_FOG = 4;
const P_FOGM = 11;
const P_FOGC = 12;
const P_DOF0 = 13;
const P_DOF1 = 14;
const P_DOFM = 15;
const P_DOFK = 16;
const P_HUD = 18;
const P_FXAA = 19;

// (the scene's cleared depth: the sky)
fn far_depth(d: f32) -> bool {
  return select(d >= 0.99999, d <= 0.00001, u.misc.x > 0.5);
}

// the view-space point at pixel centre px of depth d (rows uploaded as vec4s: v * M is M (row-major) times v)
fn view_at(px: vec2f, d: f32) -> vec3f {
  let ndc = vec2f((px.x - u.viewport.x) / u.viewport.z * 2.0 - 1.0,
                  1.0 - (px.y - u.viewport.y) / u.viewport.w * 2.0);
  let z = (d - u.tgt.z) / max(u.tgt.w - u.tgt.z, 1e-6);
  let h = vec4f(ndc, z, 1.0) * u.inv_proj;
  return h.xyz / h.w;
}

// the view point in the remake room (remake units)
fn to_room(v: vec3f) -> vec3f {
  let h = vec4f(v, 1.0);
  return vec3f(dot(u.post[0], h), dot(u.post[1], h), dot(u.post[2], h));
}

// a bilinear, edge-clamped fetch at f (texel indices: centres on integers)
fn bil(t: texture_2d<f32>, f: vec2f) -> vec4f {
  let lim = vec2i(textureDimensions(t)) - vec2i(1);
  let b = floor(f);
  let w = f - b;
  let i = vec2i(b);
  let c00 = textureLoad(t, clamp(i, vec2i(0), lim), 0);
  let c10 = textureLoad(t, clamp(i + vec2i(1, 0), vec2i(0), lim), 0);
  let c01 = textureLoad(t, clamp(i + vec2i(0, 1), vec2i(0), lim), 0);
  let c11 = textureLoad(t, clamp(i + vec2i(1, 1), vec2i(0), lim), 0);
  return mix(mix(c00, c10, w.x), mix(c01, c11, w.x), w.y);
}

// x^e as exp2(e log2 x)
fn powe(x: f32, e: f32) -> f32 {
  if (x <= 0.0) {
    return select(1.0, 0.0, e > 0.0);
  }
  return exp2(e * log2(x));
}
)";

// the screen fog (remake_post_math.h fogDist, fogHeight, fogAmount): over every pixel with depth (the sky and the
// cleared depth none), its colour x A added (blend 0) or laid over by A, by the pipeline's blend
constexpr const char* kFog = R"(
@group(0) @binding(1) var depth_tex: texture_2d<f32>;

fn fog_amount(P: vec3f) -> f32 {
  let bits = u32(u.post[P_FOGM].x + 0.5);
  let r0 = u.post[P_FOG];
  let r1 = u.post[P_FOG + 1];
  let r2 = u.post[P_FOG + 2];
  var ad = 0.0;
  var ah = 0.0;
  if ((bits & 1u) != 0u) {
    let dist = length(P - u.post[P_EYE].xyz);
    let r = clamp(r0.x + r0.y * dist, 0.0, 1.0);
    let e = r0.z;
    ad = select(1.0 - powe(r, -e), powe(1.0 - r, e), e >= 0.0);
  }
  if ((bits & 2u) != 0u) {
    let p4 = vec4f(P, 1.0);
    let h = dot(u.post[P_FOG + 5], p4);
    let c = dot(u.post[P_FOG + 6], p4);
    let rh = clamp(r1.x + r1.y * (h - r1.w), 0.0, 1.0);
    ah = select(0.0, powe(1.0 - rh, r1.z), c >= r2.x);
  }
  if (bits == 3u) {
    return 1.0 - min(1.0 - ad, 1.0 - ah);
  }
  return select(ah, ad, bits == 1u);
}

@fragment
fn fs_fog(in: VsOut) -> @location(0) vec4f {
  let d = textureLoad(depth_tex, vec2i(in.pos.xy), 0).r;
  if (far_depth(d)) {
    discard;
  }
  let a = fog_amount(to_room(view_at(in.pos.xy, d)));
  return vec4f(u.post[P_FOGC].rgb * a, a);
}
)";

// the depth of field (remake_post_math.h dofCoc, dofWeight, dofBoxMarked): the coc pass into (key, coc), then two
// 4-tap gathers, the light into the work copy, the work copy back into the frame; with the far-only box only the
// pixels past it (the rest keep coc 0 and their colour)
constexpr const char* kDof = R"(
@group(0) @binding(1) var src_tex: texture_2d<f32>;
@group(0) @binding(2) var coc_tex: texture_2d<f32>;
@group(0) @binding(3) var depth_tex: texture_2d<f32>;

fn dof_marked(p: vec2i) -> bool {
  if (u.post[P_DOFM].y < 0.5) {
    return true;
  }
  let d = textureLoad(depth_tex, p, 0).r;
  if (far_depth(d)) {
    return true;
  }
  let q = abs(to_room(view_at(vec2f(p) + vec2f(0.5), d)) - u.post[P_EYE].xyz);
  return max(q.x, max(q.y, q.z)) > 0.70711 * u.post[P_DOF0].z;
}

@fragment
fn fs_coc(in: VsOut) -> @location(0) vec4f {
  let p = vec2i(in.pos.xy);
  if (!dof_marked(p)) {
    discard;
  }
  let d = textureLoad(depth_tex, p, 0).r;
  let r0 = u.post[P_DOF0];
  // (the sky: the far plane's distance, key 1)
  var dist = u.post[P_DOF1].y;
  var key = 1.0;
  if (!far_depth(d)) {
    let v = view_at(in.pos.xy, d);
    dist = length(to_room(v) - u.post[P_EYE].xyz);
    key = clamp(-v.z * u.post[P_DOFK].x, 0.0, 1.0);
  }
  let nt = clamp((dist - r0.x) * r0.y, 0.0, 1.0);
  let ft = clamp((dist - r0.z) * r0.w, 0.0, 1.0);
  return vec4f(key, clamp(1.0 - nt + ft, 0.0, 1.0), 0.0, 1.0);
}

// (y along +v: up the frame, so down our rows)
fn dof_blur(pos: vec2f, taps: array<vec2f, 4>) -> vec4f {
  let p = vec2i(pos);
  if (!dof_marked(p)) {
    discard;
  }
  let c0 = textureLoad(src_tex, p, 0);
  let kc0 = textureLoad(coc_tex, p, 0).xy;
  if (kc0.y == 0.0) {
    return c0;
  }
  let s = 0.5 * kc0.y * u.post[P_DOF1].z;
  let sc = u.post[P_DOFM].zw;
  var acc = c0.rgb;
  var ws = 1.0;
  for (var i = 0; i < 4; i++) {
    let f = pos + vec2f(taps[i].x, -taps[i].y) * s * sc - vec2f(0.5);
    let kc = bil(coc_tex, f).xy;
    let w = select(kc.y, 1.0, kc.x > kc0.x);
    acc += w * bil(src_tex, f).rgb;
    ws += w;
  }
  return vec4f(acc / ws, c0.a);
}

@fragment
fn fs_dof1(in: VsOut) -> @location(0) vec4f {
  return dof_blur(in.pos.xy, array<vec2f, 4>(vec2f(-0.349406, 0.508148), vec2f(0.501221, 0.673175),
                                             vec2f(0.017432, -0.655199), vec2f(-0.700710, -0.269722)));
}

@fragment
fn fs_dof2(in: VsOut) -> @location(0) vec4f {
  return dof_blur(in.pos.xy, array<vec2f, 4>(vec2f(-0.495249, 0.388929), vec2f(0.472044, 0.697767),
                                             vec2f(-0.092758, -0.432030), vec2f(-0.517761, -0.589602)));
}
)";

// the tone map (remake_post_math.h gt, vignette0, vignetteNatural): the bloom's largest size added (x its blend factor
// and the exposure: the remake exposes the bloom twice), the GT curve per channel on the lit pixels (alpha 1, 3, 4;
// the sky's and the paper characters' drawn colour as it is), x the vignette, into a linear 10-bit frame; then the
// pre-HUD filter: the brightness curve on five fetches, the sharpen (3 C - 0.5 x the four neighbours), the sRGB encode
constexpr const char* kTone = R"(
@group(0) @binding(1) var hdr_tex: texture_2d<f32>;
@group(0) @binding(2) var bloomTex: texture_2d<f32>;
@group(0) @binding(3) var sil_tex: texture_2d<f32>; // (the deferred path's silhouette fill: its red the alpha)

fn gt(x0: vec3f) -> vec3f {
  var x = x0;
  if (abs(u.tone_b.z - 1.0) >= 0.001) {
    x = vec3f(powe(abs(x.r), u.tone_b.z), powe(abs(x.g), u.tone_b.z), powe(abs(x.b), u.tone_b.z));
  }
  let P = u.tone_a.x;
  let a = u.tone_a.y;
  let m = max(u.tone_a.z, 1e-4);
  let l = u.tone_a.w;
  let c = u.tone_b.x;
  let b = u.tone_b.y;
  let l0 = (P - m) * l / a;
  let S0 = m + l0;
  let S1 = m + a * l0;
  let C2 = P - S1;
  let CP = -a / C2;
  let xm = abs(x / m);
  let T = m * vec3f(powe(xm.r, c), powe(xm.g, c), powe(xm.b, c)) + vec3f(b);
  let L = vec3f(m) + a * (x - vec3f(m));
  let S = vec3f(P) - C2 * exp(CP * (x - vec3f(S0)));
  let t = clamp(x / m, vec3f(0.0), vec3f(1.0));
  let w0 = vec3f(1.0) - t * t * (vec3f(3.0) - 2.0 * t);
  let w2 = select(vec3f(0.0), vec3f(1.0), x >= vec3f(S0));
  let w1 = vec3f(1.0) - w0 - w2;
  return clamp(T * w0 + L * w1 + S * w2, vec3f(0.0), vec3f(1.0));
}

// (u.vig: radius, softness, the height's scale; w -1 none, 0 the smoothstep, > 0 the natural falloff's falloff)
fn vignette_at(q: vec2i) -> f32 {
  if (u.vig.w < 0.0) {
    return 1.0;
  }
  let uv = (vec2f(q) + vec2f(0.5) - u.viewport.xy) / max(u.viewport.zw, vec2f(1.0));
  if (u.vig.w == 0.0) {
    let h = fract(sin(12.9898 * uv.x + 78.233 * uv.y) * 43758.5469);
    let d = 1.414 * length(vec2f(uv.x - 0.5, (uv.y - 0.5) * u.vig.z)) + (h - 0.5) * u.vig_d.x;
    let t = clamp((u.vig.x - d) / u.vig.y, 0.0, 1.0);
    return t * t * (3.0 - 2.0 * t);
  }
  let r = u.vig.w * length(2.0 * (uv - vec2f(0.5)));
  return 1.0 / ((1.0 + r * r) * (1.0 + r * r));
}

@fragment
fn fs_tone(in: VsOut) -> @location(0) vec4f {
  let q = vec2i(in.pos.xy);
  let h = textureLoad(hdr_tex, q, 0);
  var x = h.rgb;
  if (u.tone_b.w > 0.5) {
    let f = (vec2f(q) + vec2f(0.5)) / vec2f(textureDimensions(hdr_tex)) * vec2f(textureDimensions(bloomTex)) -
            vec2f(0.5);
    x += bil(bloomTex, f).rgb * u.hdr_p.y * u.hdr_p.x;
  }
  let toned = (h.a > 0.5 && h.a < 1.5) || h.a > 2.5;
  let y = select(x, gt(x), toned) * vignette_at(q);
  // the player silhouette (the remake's 0xc0, after its tone pass): C 0.75 E f + y (1 - 0.75 E f), C sRGB (45, 30, 20)
  // decoded; the fill's alpha in the silhouette target's red
  let sa = textureLoad(sil_tex, min(q, vec2i(textureDimensions(sil_tex)) - vec2i(1)), 0).r;
  return vec4f(clamp(mix(y, vec3f(0.0262412, 0.0129830, 0.0069954), sa), vec3f(0.0), vec3f(1.0)), 1.0);
}

// the brightness curve (s >= 1: x + k (x^2 - x); else x + k (sqrt x - x))
fn bright_curve(x: vec3f) -> vec3f {
  let s = u.post[P_HUD].x;
  if (s >= 1.0) {
    let t = max(s - 1.0, 0.0);
    let k = t + (t * (2.0 - t) - t) * 0.7;
    return x + k * (x * x - x);
  }
  let t = max(1.0 - s, 0.0);
  let k = 2.0 * t * t * (3.0 - 2.0 * t);
  return x + k * (sqrt(max(x, vec3f(0.0))) - x);
}

fn ldr_at(p: vec2i) -> vec3f {
  let lim = vec2i(textureDimensions(hdr_tex)) - vec2i(1);
  return bright_curve(textureLoad(hdr_tex, clamp(p, vec2i(0), lim), 0).rgb);
}

const SHARP_OFFS = array<vec2i, 4>(vec2i(-1, 0), vec2i(1, 0), vec2i(0, -1), vec2i(0, 1));

// (this pass's hdr_tex is the tone map's linear frame)
@fragment
fn fs_prehud(in: VsOut) -> @location(0) vec4f {
  let p = vec2i(in.pos.xy);
  let c = ldr_at(p);
  let prog = i32(u.post[P_HUD].y + 0.5);
  var o = c;
  if (prog != 0) {
    let lim = vec3f(u.post[P_HUD].z);
    var s = vec3f(0.0);
    for (var i = 0; i < 4; i++) {
      var n = ldr_at(p + SHARP_OFFS[i]);
      if (prog == 3) {
        n = clamp(n, c - lim, c + lim);
      }
      s += n;
    }
    o = 3.0 * c - 0.5 * s;
  }
  return vec4f(to_display(o), 1.0);
}
)";

// FXAA (remake_post_math.h fxaa) from the encoded frame into the scene: 2x2 corner lumas from an origin 0.75 texel
// back, a direction from their differences, two blur estimates along it, the luma range picking between them
constexpr const char* kFxaa = R"(
@group(0) @binding(1) var enc_tex: texture_2d<f32>;
@group(0) @binding(2) var color_tex: texture_2d<f32>;
@group(0) @binding(3) var depth_tex: texture_2d<f32>;

struct FsOut {
  @location(0) color: vec4f,
  @builtin(frag_depth) depth: f32,
};

// (f: texel coordinates, centres at i + 0.5)
fn fx(f: vec2f) -> vec3f {
  return bil(enc_tex, f - vec2f(0.5)).rgb;
}
fn fl(c: vec3f) -> f32 {
  return dot(c, vec3f(0.298912, 0.586611, 0.114478));
}

fn fxaa(p: vec2f) -> vec3f {
  let z = p - vec2f(0.75);
  let lpp = fl(fx(z + vec2f(1.0, 1.0)));
  let lmp = fl(fx(z + vec2f(0.0, 1.0)));
  let lpm = fl(fx(z + vec2f(1.0, 0.0)));
  let lmm = fl(fx(z));
  let m = fx(p);
  let lm = fl(m);
  let lo = min(lm, min(min(lpp, lmp), min(lpm, lmm)));
  let hi = max(lm, max(max(lpp, lmp), max(lpm, lmm)));
  if (hi - lo < 0.0833) {
    return m;
  }
  let dx = (lpp + lmp) - (lpm + lmm);
  let dy = (lmp + lmm) - (lpp + lpm);
  let reduce = max(0.03125 * (lpp + lmp + lpm + lmm), 0.0078125);
  let s = 1.0 / (min(abs(dx), abs(dy)) + reduce);
  let d = clamp(vec2f(dx, dy) * s, vec2f(-8.0), vec2f(8.0));
  let a = 0.5 * (fx(p + 0.1666 * d) + fx(p - 0.1666 * d));
  let b = 0.5 * a + 0.25 * (fx(p - 0.5 * d) + fx(p + 0.5 * d));
  let lb = fl(b);
  return select(b, a, lb < lo || lb > hi);
}

@fragment
fn fs_fxaa(in: VsOut) -> FsOut {
  let p = vec2i(in.pos.xy);
  var rgb = textureLoad(enc_tex, p, 0).rgb;
  if (u.post[P_FXAA].x > 0.5) {
    rgb = fxaa(in.pos.xy);
  }
  // (the marks, 8 .. 80 in steps of 8, put back to the 3D cameras' alpha 0, as the light pass does)
  let a = textureLoad(color_tex, p, 0).a;
  let k = i32(round(a * 255.0));
  let marked = k >= 8 && k <= 80 && k % 8 == 0;
  var o: FsOut;
  o.color = vec4f(rgb, select(a, 0.0, marked));
  o.depth = textureLoad(depth_tex, p, 0).r;
  return o;
}

// (the check gate's pass, $TTYD_REMAKE_DEFERRED_CHECK: the same FXAA into a float target the check copies)
@fragment
fn fs_fxaa_tap(in: VsOut) -> @location(0) vec4f {
  return vec4f(fxaa(in.pos.xy), 1.0);
}
)";

// (kVFxaaTap: the check gate's, built only with the check on; not among the passes roomPostReady waits for)
enum Variant { kVFogAdd = 0, kVFogLaid, kVCoc, kVDof1, kVDof2, kVTone, kVPreHud, kVariants, kVFxaaTap = kVariants };

std::mutex sMutex;
wgpu::BindGroupLayout sLayout; // the uniforms, then three unfilterable 2D textures
wgpu::ShaderModule sFogM, sDofM, sToneM, sFxaaM;
wgpu::Texture sBlackT;
wgpu::TextureView sBlack;

// (render worker) the chain's own targets at the scene's size
struct Targets {
  uint32_t w = 0, h = 0;
  wgpu::Texture coc, work, lin, enc;
  wgpu::TextureView cocV, workV, linV, encV;
};
Targets sT;
bool sTUsed = false;    // (render worker) sT asked for since the last release tick (roomPostRelease)
uint8_t sFlags = 0;     // (render worker) this task's passes
bool sFogDone = false;  // the fog drawn this task
bool sEncReady = false; // the encoded frame drawn this task, for the scene's pass

wgpu::ShaderModule moduleOf(const wgpu::Device& dev, const char* body, const char* label) {
  const std::string code = std::string(roomLightUniformWgsl()) + kCommon + body;
  wgpu::ShaderSourceWGSL source{};
  source.code = code.c_str();
  const wgpu::ShaderModuleDescriptor desc{.nextInChain = &source, .label = label};
  return dev.CreateShaderModule(&desc);
}

// (under sMutex) the modules, the layout and the black stand-in
void ensure(const wgpu::Device& dev) {
  if (sLayout) {
    return;
  }
  wgpu::BindGroupLayoutEntry e[4] = {};
  e[0] = {.binding = 0,
          .visibility = wgpu::ShaderStage::Fragment,
          .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = roomLightUniformSize()}};
  for (uint32_t b = 1; b < 4; b++) {
    e[b] = {.binding = b,
            .visibility = wgpu::ShaderStage::Fragment,
            .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                        .viewDimension = wgpu::TextureViewDimension::e2D}};
  }
  const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake post bind group layout", .entryCount = 4, .entries = e};
  sLayout = dev.CreateBindGroupLayout(&ld);
  sFogM = moduleOf(dev, kFog, "Remake post fog");
  sDofM = moduleOf(dev, kDof, "Remake post depth of field");
  sToneM = moduleOf(dev, kTone, "Remake post tone");
  sFxaaM = moduleOf(dev, kFxaa, "Remake post FXAA");
  const wgpu::TextureDescriptor td{
      .label = "Remake post black",
      .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
      .size = {1, 1, 1},
      .format = wgpu::TextureFormat::RGBA8Unorm,
  };
  sBlackT = dev.CreateTexture(&td);
  const uint32_t zero = 0;
  const wgpu::TexelCopyTextureInfo dst{.texture = sBlackT};
  const wgpu::TexelCopyBufferLayout bl{.bytesPerRow = 4, .rowsPerImage = 1};
  const wgpu::Extent3D one{1, 1, 1};
  dev.GetQueue().WriteTexture(&dst, &zero, 4, &bl, &one);
  sBlack = sBlackT.CreateView();
}

// one full-screen pipeline: `entry` of `module` into one target of `fmt` (blend: null none), the colour channels
// `mask`; or, with a scene layout, into its scene colour with the depth written
wgpu::RenderPipeline pipelineOf(const wgpu::Device& dev, const wgpu::ShaderModule& module, const char* entry,
                                wgpu::TextureFormat fmt, const wgpu::BlendState* blend, wgpu::ColorWriteMask mask,
                                const char* label) {
  const wgpu::ColorTargetState target{.format = fmt, .blend = blend, .writeMask = mask};
  const wgpu::FragmentState fragment{.module = module, .entryPoint = entry, .targetCount = 1, .targets = &target};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sLayout};
  const wgpu::RenderPipelineDescriptor desc{
      .label = label,
      .layout = dev.CreatePipelineLayout(&pld),
      .vertex = {.module = module, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}

// (main thread) the chain's own passes, one variant each (their layout: offLayout)
wgpu::RenderPipeline offBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sMutex};
  ensure(dev);
  // (the modules copied, the build unlocked: under the lock, the render worker and game thread waited out each compile)
  const wgpu::ShaderModule fogM = sFogM, dofM = sDofM, toneM = sToneM, fxaaM = sFxaaM;
  lock.unlock();
  constexpr auto kRgb = wgpu::ColorWriteMask::Red | wgpu::ColorWriteMask::Green | wgpu::ColorWriteMask::Blue;
  constexpr auto kAll = wgpu::ColorWriteMask::All;
  // the fog's two blends: added (src x A + dst) and laid over (src x A + dst (1 - A)); the frame's alpha kept
  static const wgpu::BlendState add{
      .color = {.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::One,
                .dstFactor = wgpu::BlendFactor::One},
      .alpha = {.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::Zero,
                .dstFactor = wgpu::BlendFactor::One}};
  static const wgpu::BlendState laid{
      .color = {.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::One,
                .dstFactor = wgpu::BlendFactor::OneMinusSrcAlpha},
      .alpha = {.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::Zero,
                .dstFactor = wgpu::BlendFactor::One}};
  switch (variant) {
  case kVFogAdd: return pipelineOf(dev, fogM, "fs_fog", kHdr, &add, kRgb, "Remake post fog");
  case kVFogLaid: return pipelineOf(dev, fogM, "fs_fog", kHdr, &laid, kRgb, "Remake post fog");
  case kVCoc: return pipelineOf(dev, dofM, "fs_coc", kCoc, nullptr, kAll, "Remake post coc");
  case kVDof1: return pipelineOf(dev, dofM, "fs_dof1", kHdr, nullptr, kAll, "Remake post depth of field");
  case kVDof2: return pipelineOf(dev, dofM, "fs_dof2", kHdr, nullptr, kRgb, "Remake post depth of field");
  case kVTone: return pipelineOf(dev, toneM, "fs_tone", kLdr, nullptr, kAll, "Remake post tone");
  case kVPreHud: return pipelineOf(dev, toneM, "fs_prehud", kLdr, nullptr, kAll, "Remake post pre-HUD");
  case kVFxaaTap: return pipelineOf(dev, fxaaM, "fs_fxaa_tap", kHdr, nullptr, kAll, "Remake post FXAA check");
  default: return {};
  }
}
wpipe::Cache sOffCache{"room_post", offBuild};

// (main thread) FXAA into the scene's pass: its scene colour written (other attachments kept), its depth put back
wgpu::RenderPipeline finalBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout& lay, int) {
  std::unique_lock lock{sMutex};
  ensure(dev);
  wgpu::ColorTargetState targets[aurora::gfx::MaxColorAttachments]{};
  const uint32_t count = std::max<uint32_t>(lay.colorAttachmentCount, 1);
  for (uint32_t i = 0; i < count && i < aurora::gfx::MaxColorAttachments; ++i) {
    targets[i].format = lay.colorAttachments[i].format;
    targets[i].writeMask =
        i == aurora::gfx::SceneColorAttachmentIndex ? wgpu::ColorWriteMask::All : wgpu::ColorWriteMask::None;
  }
  const wgpu::FragmentState fragment{.module = sFxaaM, .entryPoint = "fs_fxaa", .targetCount = count,
                                     .targets = targets};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sLayout};
  wgpu::DepthStencilState depth{
      .format = lay.depthStencilFormat,
      .depthWriteEnabled = wgpu::OptionalBool::True,
      .depthCompare = wgpu::CompareFunction::Always,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake post FXAA",
      .layout = dev.CreatePipelineLayout(&pld),
      .vertex = {.module = sFxaaM, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .depthStencil = lay.depthStencilFormat != wgpu::TextureFormat::Undefined ? &depth : nullptr,
      .multisample = {.count = std::max<uint32_t>(lay.sampleCount, 1), .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sFinalCache{"room_post_final", finalBuild};

// the chain's own passes' cache key (no Aurora layout has it)
const aurora::gfx::RenderTargetLayout& offLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D504F53542Dull;
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[0].format = kHdr;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}

wgpu::RenderPipeline off(int variant) {
  aurora::gfx::DrawContext dc{};
  dc.layout = offLayout();
  return sOffCache.get(dc, variant);
}

bool targets(const wgpu::Device& dev, uint32_t w, uint32_t h) {
  sTUsed = true;
  if (sT.coc && sT.w == w && sT.h == h) {
    return true;
  }
  sT = {};
  auto make = [&](wgpu::TextureFormat fmt, wgpu::Texture& t, wgpu::TextureView& v, const char* label) {
    const wgpu::TextureDescriptor td{
        .label = label,
        .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
        .size = {w, h, 1},
        .format = fmt,
    };
    t = dev.CreateTexture(&td);
    v = t ? t.CreateView() : wgpu::TextureView{};
    return bool(v);
  };
  if (w == 0 || h == 0 || !make(kCoc, sT.coc, sT.cocV, "Remake post coc") ||
      !make(kHdr, sT.work, sT.workV, "Remake post depth of field work") ||
      !make(kLdr, sT.lin, sT.linV, "Remake post tone") || !make(kLdr, sT.enc, sT.encV, "Remake post encoded")) {
    sT = {};
    return false;
  }
  sT.w = w;
  sT.h = h;
  return true;
}

wgpu::BindGroup groupOf(const wgpu::Device& dev, const wgpu::Buffer& uniforms, uint64_t offset,
                        const wgpu::TextureView& a, const wgpu::TextureView& b, const wgpu::TextureView& c) {
  wgpu::TextureView black;
  {
    std::lock_guard lock{sMutex};
    black = sBlack;
  }
  const wgpu::BindGroupEntry e[4] = {
      {.binding = 0, .buffer = uniforms, .offset = offset, .size = roomLightUniformSize()},
      {.binding = 1, .textureView = a ? a : black},
      {.binding = 2, .textureView = b ? b : black},
      {.binding = 3, .textureView = c ? c : black},
  };
  const wgpu::BindGroupDescriptor gd{.layout = sLayout, .entryCount = 4, .entries = e};
  return dev.CreateBindGroup(&gd);
}

// one full-screen pass into `target`, cleared to 0 first or loaded
void pass(const wgpu::CommandEncoder& cmd, const wgpu::RenderPipeline& pipeline, const wgpu::BindGroup& group,
          const wgpu::TextureView& target, bool load, const char* label) {
  const wgpu::RenderPassColorAttachment att{
      .view = target,
      .loadOp = load ? wgpu::LoadOp::Load : wgpu::LoadOp::Clear,
      .storeOp = wgpu::StoreOp::Store,
      .clearValue = {0.0, 0.0, 0.0, 0.0},
  };
  const wgpu::RenderPassDescriptor rp{.label = label, .colorAttachmentCount = 1, .colorAttachments = &att};
  const wgpu::RenderPassEncoder p = cmd.BeginRenderPass(&rp);
  p.SetPipeline(pipeline);
  p.SetBindGroup(0, group, 0, nullptr);
  p.Draw(3);
  p.End();
}

bool envOff(const char* k) {
  const char* v = std::getenv(k);
  return v != nullptr && v[0] == '0';
}

// the view depth at normalised depth z (rows: view = invProj x (0, 0, z, 1)); <= 0 when it has none (at infinity)
float viewDepthAt(const float* m, float z) {
  const float hz = m[8] * 0.0f + m[9] * 0.0f + m[10] * z + m[11];
  const float hw = m[12] * 0.0f + m[13] * 0.0f + m[14] * z + m[15];
  if (std::fabs(hw) < 1e-12f) {
    return -1.0f;
  }
  const float d = -hz / hw;
  return std::isfinite(d) ? d : -1.0f;
}

} // namespace

uint8_t roomPostFill(const PortRoomLight* in, const AuroraSceneView& view, const float invProj[16], uint32_t w,
                     uint32_t h, RoomPostU& o) {
  std::memset(&o, 0, sizeof(o));
  uint8_t flags = 0;
  const bool deferred = rdef::on();
  const float k = in->postScale > 0.0f ? in->postScale : 1.0f;
  // the view to the remake room (without the room's transform: the view's axes, its units / the scale)
  float eye[3];
  if (in->postOk) {
    for (int i = 0; i < 3; i++) {
      std::copy(in->postToRoom + 4 * i, in->postToRoom + 4 * i + 4, o.v[kPRoom + i]);
      eye[i] = in->postEye[i];
    }
  } else {
    for (int i = 0; i < 3; i++) {
      o.v[kPRoom + i][i] = 1.0f / k;
      eye[i] = in->fogEye[i] / k;
    }
  }
  std::copy(eye, eye + 3, o.v[kPEye]);
  const float ex = std::max(in->exposure, 0.0f);
  // the screen fog: the deferred path's (room_deferred.cpp draws it between its light and its forward draws)
  static const bool fogOff = envOff("TTYD_REMAKE_POSTFOG");
  if (deferred && !fogOff && in->postOk && in->postFogBits != 0) {
    for (int r = 0; r < 7; r++) {
      std::copy(in->postFog[r], in->postFog[r] + 4, o.v[kPFog + r]);
    }
    o.v[kPFogM][0] = float(in->postFogBits & 3);
    o.v[kPFogM][1] = in->postFogBlend != 0.0f ? 1.0f : 0.0f;
    if (in->postFogBlend != 0.0f) {
      flags |= kPostFogLaid;
    }
    for (int c = 0; c < 3; c++) {
      // (flat: the colour x intensity, exposed as our frame is)
      o.v[kPFogC][c] = in->postFog[3][c] * in->postFog[3][3] * ex;
    }
    flags |= kPostFog;
  }
  // the depth of field: the camera's near and far from the projection (the key is the view depth over the far)
  const float dr0 = view.depthRange[0], dr1 = view.depthRange[1];
  const float span = std::fabs(dr1 - dr0) > 1e-6f ? dr1 - dr0 : 1.0f;
  const float zNear = viewDepthAt(invProj, ((view.reversedZ ? 1.0f : 0.0f) - dr0) / span);
  float zFar = viewDepthAt(invProj, ((view.reversedZ ? 0.0f : 1.0f) - dr0) / span);
  if (!(zFar > zNear) || zFar > 1e7f) {
    zFar = 1e6f * k; // (an infinite far plane: the sky far past any blur)
  }
  std::copy(in->postDof, in->postDof + 4, o.v[kPDof0]);
  o.v[kPDof1][0] = std::max(zNear, 0.0f) / k;
  o.v[kPDof1][1] = zFar / k;
  o.v[kPDof1][2] = std::max(in->postDofBlur, 0.0f);
  o.v[kPDof1][3] = in->postDof[2] * 1.4142f;
  o.v[kPDofM][0] = in->dof ? 1.0f : 0.0f;
  o.v[kPDofM][1] = in->dofOnlyFar ? 1.0f : 0.0f;
  o.v[kPDofM][2] = std::max(view.viewport[2], 1.0f) / 1600.0f;
  o.v[kPDofM][3] = std::max(view.viewport[3], 1.0f) / 900.0f;
  o.v[kPDofK][0] = 1.0f / zFar;
  // the bloom's bright pass switches
  o.v[kPBloom][0] = in->bloomOn ? 1.0f : 0.0f;
  o.v[kPBloom][1] = in->bloomBinarize ? 1.0f : 0.0f;
  // the pre-HUD filter: the brightness strength; the sharpen's program (none at 3840 x 2160; the round colour
  // limit's under 1)
  o.v[kPHud][0] = in->brightness > 0.0f ? in->brightness : 1.0f;
  o.v[kPHud][1] = !in->sharpen || (w == 3840 && h == 2160) ? 0.0f : in->sharpenLimit >= 1.0f ? 1.0f : 3.0f;
  o.v[kPHud][2] = std::max(in->sharpenLimit, 0.0f);
  // FXAA, the deferred path's ($TTYD_REMAKE_FXAA=0: none)
  static const bool fxaaOff = envOff("TTYD_REMAKE_FXAA");
  if (deferred && !fxaaOff) {
    o.v[kPFxaa][0] = 1.0f;
    flags |= kPostFxaa;
  }
  return flags;
}

void roomPostBegin(uint8_t flags) {
  sFlags = flags;
  sFogDone = false;
  sEncReady = false;
}

// (render worker, room_deferred.cpp's release tick) the chain's full-screen targets freed when no frame asked for them
// since the last tick; the next frame that runs the chain makes them again
void roomPostRelease() {
  if (sTUsed) {
    sTUsed = false;
    return;
  }
  if (sT.w != 0 || sT.coc) {
    sT = {};
    sEncReady = false;
  }
}

bool roomPostFog(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                 const wgpu::TextureView& hdr, const wgpu::TextureView& depth, uint64_t rlOffset, uint32_t w,
                 uint32_t h) {
  if ((sFlags & kPostFog) == 0 || sFogDone || !hdr || !depth) {
    return false;
  }
  sFogDone = true;
  const auto add = off(kVFogAdd), laid = off(kVFogLaid);
  if (!add || !laid) {
    return false;
  }
  (void)w, (void)h;
  // (blend 0 added, else laid over: the two pipelines' blends, the shader's alpha A)
  const auto group = groupOf(ctx.device, ctx.uniformBuffer, rlOffset, depth, {}, {});
  roomPostCheckTap(ctx, cmd, kTapFogIn, hdr); // (the check gate: no-ops without it)
  roomPostCheckTap(ctx, cmd, kTapFogDepth, depth);
  pass(cmd, (sFlags & kPostFogLaid) != 0 ? laid : add, group, hdr, true, "Remake post fog");
  roomPostCheckTap(ctx, cmd, kTapFogOut, hdr);
  roomPostCheckFog((sFlags & kPostFogLaid) != 0);
  return true;
}

bool roomPostDof(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                 const wgpu::TextureView& hdr, const wgpu::TextureView& depth, uint64_t rlOffset, uint32_t w,
                 uint32_t h) {
  const auto coc = off(kVCoc), d1 = off(kVDof1), d2 = off(kVDof2);
  if (!coc || !d1 || !d2 || !hdr || !depth || !targets(ctx.device, w, h)) {
    return false;
  }
  // the coc pass (cleared 0: the far-only box's unmarked pixels keep (0, 0)), blur 1 into the work copy (cleared 0),
  // blur 2 back into the frame (its unmarked pixels left as they are)
  roomPostCheckTap(ctx, cmd, kTapDofIn, hdr); // (the check gate; the frame after it: room_light.cpp's kTapHdr)
  roomPostCheckTap(ctx, cmd, kTapDofDepth, depth);
  pass(cmd, coc, groupOf(ctx.device, ctx.uniformBuffer, rlOffset, {}, {}, depth), sT.cocV, false, "Remake post coc");
  roomPostCheckTap(ctx, cmd, kTapCoc, sT.cocV);
  pass(cmd, d1, groupOf(ctx.device, ctx.uniformBuffer, rlOffset, hdr, sT.cocV, depth), sT.workV, false,
       "Remake post depth of field");
  roomPostCheckTap(ctx, cmd, kTapDofWork, sT.workV);
  pass(cmd, d2, groupOf(ctx.device, ctx.uniformBuffer, rlOffset, sT.workV, sT.cocV, depth), hdr, true,
       "Remake post depth of field");
  roomPostCheckDof();
  return true;
}

bool roomPostTone(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                  const wgpu::TextureView& hdr, const wgpu::TextureView& bloom, uint64_t rlOffset, uint32_t w,
                  uint32_t h) {
  sEncReady = false;
  const auto tone = off(kVTone), hud = off(kVPreHud);
  if (!tone || !hud || !hdr || !targets(ctx.device, w, h)) {
    return false;
  }
  const wgpu::TextureView sil = roomDeferredSilhouette(w, h); // (none: black, no fill)
  pass(cmd, tone, groupOf(ctx.device, ctx.uniformBuffer, rlOffset, hdr, bloom, sil), sT.linV, false,
       "Remake post tone");
  pass(cmd, hud, groupOf(ctx.device, ctx.uniformBuffer, rlOffset, sT.linV, {}, {}), sT.encV, false,
       "Remake post pre-HUD");
  sEncReady = true;
  if (roomPostCheckTapping()) {
    // (the check gate: the tone map's inputs and outputs, and FXAA's function run into the free work copy)
    wgpu::TextureView black;
    {
      std::lock_guard lock{sMutex};
      black = sBlack;
    }
    roomPostCheckTap(ctx, cmd, kTapSil, sil ? sil : black);
    roomPostCheckTap(ctx, cmd, kTapLin, sT.linV);
    roomPostCheckTap(ctx, cmd, kTapEnc, sT.encV);
    roomPostCheckFxaa((sFlags & kPostFxaa) != 0);
    if (const auto fx = off(kVFxaaTap)) {
      pass(cmd, fx, groupOf(ctx.device, ctx.uniformBuffer, rlOffset, sT.encV, {}, {}), sT.workV, false,
           "Remake post FXAA check");
      roomPostCheckTap(ctx, cmd, kTapFxaa, sT.workV);
    }
  }
  return true;
}

bool roomPostFinal(const aurora::gfx::DrawContext& ctx, const wgpu::RenderPassEncoder& pass, uint64_t rlOffset,
                   const wgpu::TextureView& sceneColor, const wgpu::TextureView& sceneDepth) {
  const bool ready = sEncReady;
  sEncReady = false;
  const auto pipeline = sFinalCache.get(ctx);
  if (!ready || !pipeline || !sceneColor || !sceneDepth || !sT.encV) {
    return false;
  }
  pass.SetPipeline(pipeline);
  pass.SetBindGroup(0, groupOf(ctx.device, ctx.uniformBuffer, rlOffset, sT.encV, sceneColor, sceneDepth), 0, nullptr);
  pass.Draw(3);
  return true;
}

bool roomPostReady(const aurora::gfx::RenderTargetLayout& scene) {
  bool all = true;
  for (int v = 0; v < kVariants; v++) {
    all = bool(off(v)) && all;
  }
  if (roomPostCheckOn()) {
    (void)off(kVFxaaTap); // (the check gate's pass, queued early)
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = scene;
  return bool(sFinalCache.get(dc)) && all;
}

bool roomPostRefused() { return sOffCache.refused() || sFinalCache.refused(); }
