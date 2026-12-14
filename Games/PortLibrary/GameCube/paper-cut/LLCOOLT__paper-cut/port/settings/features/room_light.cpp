// Room lighting pass (port/include/port/room_light.h): a sun shadow map and a full-screen pass over the 3D scene
// that takes the sun away where the map says it is blocked and adds a sun highlight on glossy surfaces. Our own,
// from textbook methods (shadow mapping with percentage-closer filtering, Lambert's diffuse term, a normalised
// Blinn-Phong lobe with Schlick's Fresnel: "Real-Time Rendering", 4th ed., ch. 7 and 9; LearnOpenGL "Shadow
// Mapping"). The pass is a custom draw (aurora/gfx.hpp) as rt_lighting.cpp's: resolve_pass snapshots the colour,
// depth and normals, aurora_scene_view gives the projection the draws used. Draw-only: nothing the game reads
// changes. Every number below is ours, tuned by eye on the remake rooms.
#include <aurora/gfx.hpp>
#include <aurora/scene.h>
#include <dolphin/gx.h>
#include <webgpu/webgpu_cpp.h>

#include <SDL3/SDL_log.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>

#include "port/room_light.h"
#include "port/worker_pipelines.h"
#include "room_light_termdump.h" // (tests: the term dump's taps and readback)
#include "room_post.h"          // the remake post chain after the light (fog, depth of field, tone, pre-HUD, FXAA)
#include "room_post_check.h"    // (its check gate: $TTYD_REMAKE_DEFERRED_CHECK)

// the reflection stage (room_refl.cpp): its pass pushed ahead of the HDR frame's, and its target taken by the light
bool roomReflPush(WGPUTextureView color, WGPUTextureView depth, WGPUTextureView normal, uint32_t w, uint32_t h);
WGPUTextureView roomReflTake();
// the deferred path (room_deferred.cpp): its pixels into the HDR frame, after the light pass
bool roomDeferredApply(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                       const wgpu::TextureView& hdr, const wgpu::TextureView& sceneDepth,
                       const wgpu::TextureView& shadow, const wgpu::TextureView& sceneColor,
                       const wgpu::TextureView& sceneNormal, uint64_t rlOffset, uint32_t w, uint32_t h);
const char* roomLightUniformWgsl();
wgpu::TextureView roomDeferredBloomMask(uint32_t w, uint32_t h);
// (room_deferred.cpp, the character passes) the player's silhouette fill's alpha over the tonemapped frame, or none
wgpu::TextureView roomDeferredSilhouette(uint32_t w, uint32_t h);
uint64_t roomLightUniformSize();
// --- the remake look's event screen filters (room_eventfilter.cpp): the clock and the HDR fill before the task (true:
// a filter hides the depth of field), EventFilter's fill in the task after the deferred light, the filters after
// the tone step
bool roomEvfBegin(float exposure);
void roomEvfHdr(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                const wgpu::TextureView& hdr, const wgpu::TextureView& sceneColor, uint32_t w, uint32_t h);
void roomEvfAfterTone(uint32_t w, uint32_t h);
// --- (end of the event screen filters)

namespace {

struct Uniforms {
  float invProj[16];  // rows: view (homogeneous) = invProj * (ndc, depth, 1)
  float toShadow[16]; // rows: shadow (x, y, depth, 1) = toShadow * view
  float viewport[4];  // left, top, width, height (target pixels)
  float target[4];    // width, height, depth range min, max
  float sunView[4];   // toward the sun (view space); w: shadow on (1/0)
  float amb[4];       // ambient (0..1); w: darkness
  float sun[4];       // sun diffuse (0..1); w: taps
  float shadowP[4];   // x: depth bias, y: normal offset (view units), z: softness (texels)
  float mapRect[4];   // the map's place in its snapshot: left, top, width, height (texels)
  float specP[4];     // rgb: highlight colour x strength; w: on (1/0)
  float misc[4];      // x: scene depth reversed (1/0); y: paper edge strength; z: its width (pixels)
  float rimC[4];      // the paper edge's colour; w: glow strength
  float glowP[4];     // x: glow radius (pixels); y: the headroom's gain (rset::headroom)
  float hemi[4];      // xyz: up (view space); w: the hemisphere ambient's strength
  float blobN[4];     // x: contact shadows; y: their darkness
  float blob[PORT_ROOM_BLOBS][4]; // each: the feet (view space), the oval's radius
  float fogC[4];      // rgb: the fog's colour; w: 0 none, 1 laid over, 2 added
  float fogD[4];      // distance fog: start, end, exponent, on
  float fogH[4];      // height fog: start, end, exponent, on
  float fogUp[4];     // the fog's up (view space); w: the height's offset
  float fogEye[4];    // the fog's eye (view space); w: the height part's far clip from the eye along the axis
  float dofA[4];      // nearStart, nearEnd, farStart, farEnd
  float dofB[4];      // x: blurSize; y: on (1/0); z: only far (1/0); w: the far-only box (1/0)
  float sharpP[4];    // x: on (1/0); y: the limit; z: the depth of field from the fog's eye (1/0)
  float hdrP[4];      // the HDR frame: x the exposure, y the bloom's blend factor, z its threshold, w its power
  float toneA[4];     // the GT curve: P, a, m, l
  float toneB[4];     // c, b, the exponent; w: the bloom on (1/0)
  float mfog[4];      // the mesh fog: x its card targets this frame (0..PORT_ROOM_FOG_GROUPS)
  float bloomC[4];    // the per-mesh bloom mask: x on (1/0), y the custom threshold, z the custom power
  float fogL[4];      // the screen fog's colour as linear, exposed light (the HDR frame's fog)
  float mfogK0[4];    // each card target's soft contact distance (view units)
  float mfogK1[4];    // each card target's exponent
  float iblSh[4];     // the sun's shadow on the diffuse IBL: x its share of the ambient, y k, z the exponent
  // caustics
  float cauRoom[12];  // rows: the room position = this x the view position (w: the eye's)
  float cauQ[12];     // rows: the rotated room position q
  float cauA[4];      // x: on (1/0), y: the sea's height, z: the intensity, w: the clock x the time scale
  float cauB[4];      // the caustics' light's way (room axes); w: its light distance
  float cauC[4];      // x: the tenth-light distance, y: the LOD's full distance
  // lamps
  float lampN[4];     // x: the lamps this frame; y: the highlights' strength
  float lampK[4];     // rgb: the drawn colour to the albedo
  float lamp[PORT_ROOM_LAMPS * 4][4]; // each lamp's four (PortRoomLight.lamp)
  float shadowN[4];   // the sun shadow's normal offset: x on (1/0), y its distance (view units), z x this on paper
  float blobF[4];     // the contact shadows' fades: darkness start, end; hard edge until, soft from (view units)
  // the screen-space reflection
  float proj[16];     // rows: clip = proj * view (the 3D camera's)
  float ssrA[4];      // x: on (1/0), y: the up threshold, z: toward its absolute value, w: the depth way's threshold
  float ssrB[4];      // x: the ray's length, y: the thickness (view units), z: the fade's share, w: the mirror gain
  float ssrC[4];      // the strength along the ray: begin, end, distance (view units); w: the colour's range
  float ssrD[4];      // the model reflection's strength: begin, end, distance; w: its base alpha (0: off)
  float hlb[4];       // the baked light boost: x on (1/0, its target bound), y the intensity, z the IBL's share;
                      // w: the target's Vb in green (0 none, else 1 + the bake's multiply ratio)
  float sunSh[4];     // the sun shadow's own share (PortRoomLight.sunShare): rgb the set's sun, w on (1/0)
  float sunShA[4];    // rgb: the room's mean ambient light; w: the remake's chain (PortRoomLight.chain)
  float dofC[4];      // the depth of field: x the tap's reach (pixels per blurSize); y the 8-bit sharpen over its blur
  // the paper characters' own maps (PortRoomLight.pera)
  float peraN[4];     // x: the maps; y: darkness; z, w: the darkness fade (view units)
  float peraB[4];     // x: the blur's radius (texels); y, z: the blur fade (view units); w: the depth bias
  float peraTo[PORT_ROOM_PERA][16];
  float peraRect[PORT_ROOM_PERA][4]; // each map's place in its snapshot (texels)
  float peraZ[PORT_ROOM_PERA][4];    // x: each map's depth range (view units)
  float shadowF[4];                  // the sun shadow's distance fade (PortRoomLight.shadowFade)
  float ssaoP[4];   // the screen-space occlusion: x radius, y the cosine threshold, z power, w 0 off, 1 paper only, 2 all
  float ssaoS[4];   // x: view units to the remake's (1 / the room's scale); y: our 3D view's lines over the remake's 900
  float vig[4];      // the vignette (PortRoomLight.vignetteP): radius, softness, the height's scale; w: -1 none, 0
                     // the smoothstep, > 0 the natural falloff's falloff
  float vigD[4];     // x: the vignette's dither intensity (Q24)
  float bloomQ[4];   // the bloom's sizes: x the first one blurred (0: 1/2, 1: 1/4), y the 3x3 box down (1/0), z the
                     // fast bright pass (1/0)
  RoomPostU post;    // the remake post chain's block (room_post.cpp; its WGSL: post, kRoomPostVec4s vec4s)
};
static_assert(sizeof(Uniforms) % 16 == 0);
static_assert(kRoomPostVec4s == 20); // (the WGSL's post: array<vec4f, 20>)

struct Payload {
  aurora::gfx::Range uniforms;
  WGPUTextureView color; // referenced (AddRef'd); released by the draw
  WGPUTextureView depth;
  WGPUTextureView normal; // may be null (no normal target yet: a flat light is used)
  WGPUTextureView shadow; // may be null (no map this frame)
  // the mesh fog's card targets (portRoomLightFogBegin), one per pair of card values; null: none this frame
  WGPUTextureView fogColor[PORT_ROOM_FOG_GROUPS];
  WGPUTextureView fogDepth[PORT_ROOM_FOG_GROUPS];
  // the baked light boost's target (portRoomLightBakeBegin): its colour (red: b) and depth; null: none this frame
  WGPUTextureView bakeColor;
  WGPUTextureView bakeDepth;
  // (the paper characters' maps ride in the last mesh fog group's depth, its colour null, when that group is free:
  // the payload has no room for a view of their own)
};

// the HDR frame's encoder task (the light into the float target, the bloom on it): the same views as Payload
struct HdrPayload {
  Payload light;
  uint16_t width, height; // the scene's (16 bits: the payload's inline room)
  uint8_t bloom;
  uint8_t dof; // the depth of field's two passes over the light, before the bloom
  uint8_t bloomFirst; // the first of the bloom's sizes blurred (0: 1/2, 1: 1/4)
  uint8_t post;       // the remake post chain's passes this frame (room_post.h kPost*, bits 0..2); bits 3..7 the
                      // check gate's note of this frame's values (roomPostCheckNote, 1..31; 0 none)
};
static_assert(sizeof(HdrPayload) <= aurora::gfx::InlineDrawPayloadSize);

// the HDR frame's last step, in the scene's pass: the tone curve and the display encode, the scene's depth put back
struct CompPayload {
  aurora::gfx::Range uniforms;
  WGPUTextureView color; // referenced (AddRef'd); released by the draw
  WGPUTextureView depth;
};

constexpr const char* kUniformWgsl = R"(
struct U {
  inv_proj: mat4x4f,
  to_shadow: mat4x4f,
  viewport: vec4f,
  tgt: vec4f,
  sun_view: vec4f,
  amb: vec4f,
  sun: vec4f,
  shadow_p: vec4f,
  map_rect: vec4f,
  spec_p: vec4f,
  misc: vec4f,
  rim_c: vec4f,
  glow_p: vec4f,
  hemi: vec4f,
  blob_n: vec4f,
  blob: array<vec4f, 16>,
  fog_c: vec4f,
  fog_d: vec4f,
  fog_h: vec4f,
  fog_up: vec4f,
  fog_from: vec4f,
  dof_a: vec4f,
  dof_b: vec4f,
  sharp_p: vec4f,
  hdr_p: vec4f,
  tone_a: vec4f,
  tone_b: vec4f,
  mfog: vec4f,
  bloom_c: vec4f,
  fog_l: vec4f,
  mfog_k0: vec4f,
  mfog_k1: vec4f,
  ibl_sh: vec4f,
  // caustics
  cau_room: array<vec4f, 3>,
  cau_q: array<vec4f, 3>,
  cau_a: vec4f,
  cau_b: vec4f,
  cau_c: vec4f,
  // lamps
  lamp_n: vec4f,
  lamp_k: vec4f,
  lamp: array<vec4f, 128>,
  shadow_n: vec4f,
  blob_f: vec4f,
  proj: mat4x4f,
  ssr_a: vec4f,
  ssr_b: vec4f,
  ssr_c: vec4f,
  ssr_d: vec4f,
  hlb: vec4f,
  sun_sh: vec4f,
  sun_sh_a: vec4f,
  dof_c: vec4f,
  pera_n: vec4f,
  pera_b: vec4f,
  pera_to: array<mat4x4f, 8>,
  pera_rect: array<vec4f, 8>,
  pera_z: array<vec4f, 8>,
  shadow_f: vec4f,
  ssao_p: vec4f,
  ssao_s: vec4f,
  vig: vec4f,
  vig_d: vec4f,
  bloom_q: vec4f,
  post: array<vec4f, 20>, // (room_post.h kRoomPostVec4s)
};
@group(0) @binding(0) var<uniform> u: U;

struct VsOut {
  @builtin(position) pos: vec4f,
};

@vertex
fn vs_main(@builtin(vertex_index) i: u32) -> VsOut {
  let uv = vec2f(f32((i << 1u) & 2u), f32(i & 2u));
  var o: VsOut;
  o.pos = vec4f(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, 0.0, 1.0);
  return o;
}

// the display encode taken back (the draws' colour as the room's light gives it to GX: the sRGB curve, past 1 its
// power, rset::shownGx) to linear light
fn to_linear(c: vec3f) -> vec3f {
  let x = max(c, vec3f(0.0));
  let lo = x / 12.92;
  let mid = pow((x + vec3f(0.055)) / 1.055, vec3f(2.4));
  let hi = pow(x, vec3f(2.4));
  return select(select(mid, lo, x <= vec3f(0.04045)), hi, x > vec3f(1.0));
}

// linear 0..1 to the display (the sRGB encode)
fn to_display(x: vec3f) -> vec3f {
  let c = clamp(x, vec3f(0.0), vec3f(1.0));
  let hi = 1.055 * pow(max(c, vec3f(1e-7)), vec3f(1.0 / 2.4)) - vec3f(0.055);
  return select(hi, 12.92 * c, c < vec3f(0.0031308));
}
)";

constexpr const char* kShader = R"(
@group(0) @binding(1) var color_tex: texture_2d<f32>;
@group(0) @binding(2) var depth_tex: texture_2d<f32>;
@group(0) @binding(3) var snap_n: texture_2d<f32>;
@group(0) @binding(4) var light_depth: texture_2d<f32>;
@group(0) @binding(5) var fog_col0: texture_2d<f32>;
@group(0) @binding(6) var fog_depth0: texture_2d<f32>;
@group(0) @binding(7) var fog_col1: texture_2d<f32>;
@group(0) @binding(8) var fog_depth1: texture_2d<f32>;
@group(0) @binding(9) var fog_col2: texture_2d<f32>;
@group(0) @binding(10) var fog_depth2: texture_2d<f32>;
@group(0) @binding(11) var fog_col3: texture_2d<f32>;
@group(0) @binding(12) var fog_depth3: texture_2d<f32>;
@group(0) @binding(13) var bake_col: texture_2d<f32>;
@group(0) @binding(14) var bake_depth: texture_2d<f32>;
@group(0) @binding(15) var pera_depth: texture_2d<f32>;
@group(0) @binding(16) var refl_tex: texture_2d<f32>; // (the reflection stage, room_refl.cpp; alpha 0: none)

// the colour, and the scene's depth written back (the sun's map was drawn into the scene's depth buffer)
struct FsOut {
  @location(0) color: vec4f,
  @builtin(frag_depth) depth: f32,
};

fn reversed() -> bool {
  return u.misc.x > 0.5;
}

fn far_depth(d: f32) -> bool {
  return select(d >= 0.99999, d <= 0.00001, reversed());
}

// (rows uploaded as vec4s: v * M is M (row-major) times v)
fn view_at(px: vec2f, d: f32) -> vec3f {
  let ndc = vec2f((px.x - u.viewport.x) / u.viewport.z * 2.0 - 1.0,
                  1.0 - (px.y - u.viewport.y) / u.viewport.w * 2.0);
  let z = (d - u.tgt.z) / max(u.tgt.w - u.tgt.z, 1e-6);
  let h = vec4f(ndc, z, 1.0) * u.inv_proj;
  return h.xyz / h.w;
}

// interleaved gradient noise (Jimenez 2014): a per-pixel turn of the filter's disc
fn ign(p: vec2f) -> f32 {
  return fract(52.9829189 * fract(dot(p, vec2f(0.06711056, 0.00583715))));
}

// a Poisson disc of 16 points in the unit circle (our own set, made by dart throwing)
const DISC = array<vec2f, 16>(
  vec2f(-0.613, 0.617), vec2f(0.170, -0.040), vec2f(-0.299, -0.792), vec2f(0.645, 0.493),
  vec2f(-0.651, -0.177), vec2f(0.421, -0.616), vec2f(-0.105, 0.388), vec2f(0.925, -0.039),
  vec2f(-0.931, 0.240), vec2f(0.196, 0.902), vec2f(-0.396, 0.098), vec2f(0.582, -0.188),
  vec2f(0.002, -0.410), vec2f(-0.211, 0.924), vec2f(0.844, -0.497), vec2f(-0.760, -0.588));

// the paper characters' own shadows at view-space point v: each caster's map tested (8 taps, wider with the distance
// behind the caster: hard near it, blurred farther), darkened to 1 - darkness, lightened with that distance (1 lit)
var<private> pera_dbg = vec4f(0.0);
var<private> pera_p = 1.0; // (the least p of the maps: the occlusion's share)

fn is_paper(a: f32) -> bool {
  return i32(round(a * 255.0)) == 40;
}

// the screen-space occlusion at pixel p (view point v, normal n; PortRoomLight.ssao): 20 depth taps, five centres in
// a cross (the middle and half the radius out each way) with four taps each at 4 pixels along the axes, the radius in
// pixels max(26.08 x radius x (1 / (1 + 0.005 z^2) + 0.1 x the pixel's checker (x & 1) + (y & 1)), 12) (z, distances: remake
// units; pixels at 900 lines, scaled to ours). Each tap: max(0, n . its way - the threshold) / (1 + 5 d^2); A =
// clamp(1 - 0.1 x their sum), the occlusion A^(2 x power)
// (those numbers are the behaviour the rooms' SSAO spec, Q30(3), states: radius formula, checker, tap weight, sum
// scale; the code is ours)
const SSAO_C = array<vec2f, 5>(vec2f(0.0, 0.0), vec2f(0.5, 0.0), vec2f(-0.5, 0.0), vec2f(0.0, 0.5), vec2f(0.0, -0.5));
const SSAO_T = array<vec2f, 4>(vec2f(4.0, 0.0), vec2f(-4.0, 0.0), vec2f(0.0, 4.0), vec2f(0.0, -4.0));

// the share of the paper mark's border at p: 8 neighbours at the edge's width, those not marked (the cut-out's
// outline from its own alpha shape, as its draw cut it)
fn paper_border(p: vec2i) -> f32 {
  let w = u.misc.z;
  let lim = vec2i(textureDimensions(color_tex)) - vec2i(1);
  var out = 0.0;
  for (var k = 0; k < 8; k++) {
    let a = f32(k) * 0.785398;
    let q = clamp(p + vec2i(round(vec2f(cos(a), sin(a)) * w)), vec2i(0), lim);
    out += select(1.0, 0.0, is_paper(textureLoad(color_tex, q, 0).a));
  }
  return out / 8.0;
}

// (the per-mesh bloom mask's mark: a custom-bloom shape, lit as any other)
fn is_custom(a: f32) -> bool {
  return i32(round(a * 255.0)) == 80;
}
// (a kept GameCube part's mark, 96: its texture drawn alone, lit by the deferred path on row 0)
fn is_gc_part(a: f32) -> bool {
  return i32(round(a * 255.0)) == 96;
}

// (a GameCube-drawn character's mark, 112: drawn at its whole colour, lit by the deferred path as the remake's
// characters; remake_3d_deferred.inc portRemakeDeferredCharBegin)
fn is_gc_char(a: f32) -> bool {
  return i32(round(a * 255.0)) == 112;
}

// (a tracing-paper leaf's mark, 88: blended over the scene and lit by its own layer lights)
fn is_leaf(a: f32) -> bool {
  return i32(round(a * 255.0)) == 88;
}

// (the glow marks: 48, 56, 64, 72, by the surface's emission)
fn is_glow(a: f32) -> bool {
  let b = i32(round(a * 255.0));
  return b >= 48 && b <= 72 && b % 8 == 0;
}

// the glow at p: the marked (emissive) pixels' colour on two rings around it (and p itself), weighed by a Gaussian
// of their distance (sigma half the radius); the rings turned per pixel (ign) so no pattern shows
fn glow_at(p: vec2i, px: vec2f) -> vec3f {
  let r = u.glow_p.x;
  let lim = vec2i(textureDimensions(color_tex)) - vec2i(1);
  let a0 = ign(px + vec2f(17.0, 5.0)) * 6.2831853;
  var sum = vec3f(0.0);
  var wsum = 0.0;
  for (var k = 0; k < 12; k++) {
    let ring = select(0.4, 1.0, k >= 6);
    let a = a0 + f32(k % 6) * 1.0471976 + select(0.0, 0.5236, k >= 6);
    let q = clamp(p + vec2i(round(vec2f(cos(a), sin(a)) * r * ring)), vec2i(0), lim);
    let c = textureLoad(color_tex, q, 0);
    let w = exp(-2.0 * ring * ring);
    wsum += w;
    if (is_glow(c.a)) {
      // (only its bright part glows: over a threshold, as a bloom's bright pass; ours 0.55)
      sum += max(c.rgb - vec3f(0.55), vec3f(0.0)) * 2.2 * w;
    }
  }
  return sum / max(wsum, 1e-3);
}

fn gloss_level(a: f32) -> i32 {
  let b = i32(round(a * 255.0));
  if (b == 8) { return 1; }
  if (b == 16) { return 2; }
  if (b == 24) { return 3; }
  if (b == 32) { return 4; }
  return 0;
}

// the depth of field (PortRoomLight.dof): the eye's distance to what pixel q shows (the sky far away); the eye the
// fog's (PortRoomLight.dofEye) or the view's
fn dof_eye() -> vec3f {
  return select(vec3f(0.0), u.fog_from.xyz, u.sharp_p.z > 0.5);
}

fn dof_dist(q: vec2i) -> f32 {
  let d = textureLoad(depth_tex, q, 0).r;
  if (far_depth(d)) {
    return 1e6;
  }
  return length(view_at(vec2f(q) + vec2f(0.5), d) - dof_eye());
}

fn dof_coc(dist: f32) -> f32 {
  let ns = 1.0 / max(u.dof_a.y - u.dof_a.x, 0.1);
  let fs = 1.0 / max(u.dof_a.w - u.dof_a.z, 0.1);
  let near = select(1.0 - clamp((dist - u.dof_a.x) * ns, 0.0, 1.0), 0.0, u.dof_b.z > 0.5);
  return clamp(near + clamp((dist - u.dof_a.z) * fs, 0.0, 1.0), 0.0, 1.0);
}

const DOF_A = array<vec2f, 4>(vec2f(-0.349, 0.508), vec2f(0.501, 0.673), vec2f(0.017, -0.655), vec2f(-0.701, -0.270));
const DOF_B = array<vec2f, 4>(vec2f(-0.495, 0.389), vec2f(0.472, 0.698), vec2f(-0.093, -0.432), vec2f(-0.518, -0.590));

// the blur share pixel p takes (0 inside the far-only box)
fn dof_share(p: vec2i) -> f32 {
  if (u.dof_b.w > 0.5) {
    let d = textureLoad(depth_tex, p, 0).r;
    let v = select(view_at(vec2f(p) + vec2f(0.5), d) - dof_eye(), vec3f(1e6), far_depth(d));
    if (max(abs(v.x), max(abs(v.y), abs(v.z))) <= u.dof_a.z * 0.7071) {
      return 0.0;
    }
  }
  return dof_coc(dof_dist(p));
}

fn dof_at(p: vec2i, c: vec3f) -> vec3f {
  let d0 = dof_dist(p);
  if (u.dof_b.w > 0.5) {
    // (only far: past the box about the eye)
    let d = textureLoad(depth_tex, p, 0).r;
    let v = select(view_at(vec2f(p) + vec2f(0.5), d) - dof_eye(), vec3f(1e6), far_depth(d));
    if (max(abs(v.x), max(abs(v.y), abs(v.z))) <= u.dof_a.z * 0.7071) {
      return c;
    }
  }
  let coc = dof_coc(d0);
  if (coc <= 0.0) {
    return c;
  }
  let r = coc * u.dof_b.x * u.dof_c.x; // (blurSize x the tap's reach, in pixels)
  let lim = vec2i(u.tgt.xy) - vec2i(1);
  var acc = c;
  var w = 1.0;
  for (var i = 0; i < 4; i++) {
    for (var j = 0; j < 4; j++) {
      // (the tap where it falls, filtered: rounded to whole pixels, every tap under half a pixel out landed on the
      // middle and the blur did nothing at the small blur sizes)
      let off = (DOF_A[i] + DOF_B[j]) * r;
      let q = clamp(p + vec2i(round(off)), vec2i(0), lim);
      let dq = dof_dist(q);
      let wq = select(dof_coc(dq), 1.0, dq > d0);
      acc += color_bilinear(vec2f(p) + off, lim) * wq;
      w += wq;
    }
  }
  return acc / w;
}

// the drawn colour between pixel centres (the four around, weighed by distance), pixel units
fn color_bilinear(f: vec2f, lim: vec2i) -> vec3f {
  let b = floor(f);
  let t = f - b;
  let i = vec2i(b);
  let c00 = textureLoad(color_tex, clamp(i, vec2i(0), lim), 0).rgb;
  let c10 = textureLoad(color_tex, clamp(i + vec2i(1, 0), vec2i(0), lim), 0).rgb;
  let c01 = textureLoad(color_tex, clamp(i + vec2i(0, 1), vec2i(0), lim), 0).rgb;
  let c11 = textureLoad(color_tex, clamp(i + vec2i(1, 1), vec2i(0), lim), 0).rgb;
  return mix(mix(c00, c10, t.x), mix(c01, c11, t.x), t.y);
}

const SHARP_OFFS = array<vec2i, 4>(vec2i(-1, 0), vec2i(1, 0), vec2i(0, -1), vec2i(0, 1));

// the sharpen (PortRoomLight.sharpen): 3 x the middle - 0.5 x each direct neighbour, the neighbours kept within the
// middle +- the limit when it is under 1
fn sharpened(p: vec2i, c: vec3f) -> vec3f {
  let lim = vec2i(u.tgt.xy) - vec2i(1);
  let l = u.sharp_p.y;
  var s = vec3f(0.0);
  for (var i = 0; i < 4; i++) {
    let q = clamp(p + SHARP_OFFS[i], vec2i(0), lim);
    var n = textureLoad(color_tex, q, 0).rgb;
    if (u.dof_c.y > 0.5 && u.dof_b.y > 0.5) {
      // (with the depth of field, the neighbours as it leaves them: the sharpen runs over the blurred frame, as the
      // HDR frame's does; the drawn neighbours undid the blur)
      n = dof_at(q, n);
    }
    if (l < 1.0) {
      n = clamp(n, c - vec3f(l), c + vec3f(l));
    }
    s += n;
  }
  return max(3.0 * c - 0.5 * s, vec3f(0.0));
}

// the mesh fog over pixel p whose scene lies at view depth scene_z (the sky: far): each card target's card there
// laid over on its own, the farthest first (the cards write no depth over the scene: each blends over what is
// there), its alpha clamp((scene depth - card depth) x its texture alpha / P0)^P1 (both view depths, its target's
// pair), its colour the texture's x its alpha (source alpha, one minus source alpha). A card fades out where it
// meets what is behind it. lin: on linear light (the HDR frame's), the card's colour taken back to linear
fn mesh_fogged(rgb: vec3f, p: vec2i, scene_z: f32, lin: bool) -> vec3f {
  let n = i32(u.mfog.x + 0.5);
  if (n <= 0) {
    return rgb;
  }
  var cz = array<f32, 4>(-1.0, -1.0, -1.0, -1.0);
  var cc = array<vec4f, 4>(vec4f(0.0), vec4f(0.0), vec4f(0.0), vec4f(0.0));
  let ds = array<f32, 4>(textureLoad(fog_depth0, p, 0).r, textureLoad(fog_depth1, p, 0).r,
                         textureLoad(fog_depth2, p, 0).r, textureLoad(fog_depth3, p, 0).r);
  cc[0] = textureLoad(fog_col0, p, 0);
  cc[1] = textureLoad(fog_col1, p, 0);
  cc[2] = textureLoad(fog_col2, p, 0);
  cc[3] = textureLoad(fog_col3, p, 0);
  for (var g = 0; g < 4; g++) {
    if (g < n && !far_depth(ds[g])) {
      cz[g] = -view_at(vec2f(p) + vec2f(0.5), ds[g]).z;
    }
  }
  var res = rgb;
  for (var k = 0; k < 4; k++) {
    // (the farthest card left)
    var best = -1;
    for (var g = 0; g < 4; g++) {
      if (cz[g] >= 0.0 && (best < 0 || cz[g] > cz[best])) {
        best = g;
      }
    }
    if (best < 0) {
      break;
    }
    let card = cc[best];
    let t = clamp((scene_z - cz[best]) * card.a / max(u.mfog_k0[best], 1e-4), 0.0, 1.0);
    let a = pow(max(t, 1e-6), max(u.mfog_k1[best], 1e-3));
    let c = select(card.rgb, to_linear(card.rgb), lin);
    res = mix(res, c * card.a, a);
    cz[best] = -1.0;
  }
  return res;
}

// the room's lamps at view-space point v (normal n, glossy at level): their diffuse light (to go x the albedo) and
// their highlights. Each lamp's windowed inverse square, its cone, a wrapped N.L (the wrap grows as the lamp nears:
// a sphere light's look) and, on glossy pixels, a GGX-style lobe with a constant F0 (no Fresnel curve)
struct LampLight {
  diff: vec3f,
  spec: vec3f,
};

@fragment
fn fs_main(in: VsOut) -> FsOut {
  var o: FsOut;
  o.color = shade(in, false);
  o.depth = textureLoad(depth_tex, vec2i(in.pos.xy), 0).r;
  return o;
}

// the HDR frame's light (into its float target): linear light, alpha what the tone step does with it (0: the drawn
// colour as it is, the sky's; 1: the tone curve, a lit pixel's; 2: as it is and no bloom, a paper character's, which
// took its light through the tone already)
@fragment
fn fs_hdr(in: VsOut) -> @location(0) vec4f {
  return shade(in, true);
}

fn shade(in: VsOut, hdr: bool) -> vec4f {
  let p = vec2i(in.pos.xy);
  let col = textureLoad(color_tex, p, 0);
  let level = gloss_level(col.a);
  let paper = is_paper(col.a);
  let glowing = is_glow(col.a);
  let custom = is_custom(col.a);
  let leaf = is_leaf(col.a);
  // (a mark put back to the 3D cameras' alpha, the clear's 0: their draws never write it, and some blend by it)
  let alpha = select(col.a, 0.0, level > 0 || paper || glowing || custom || leaf || is_gc_part(col.a) ||
                                 is_gc_char(col.a));
  td(0, col);
  td(4, vec4f(1.0, 1.0, select(0.0, 1.0, paper), f32(level) + select(0.0, 8.0, glowing) + select(0.0, 16.0, custom) +
                                                select(0.0, 32.0, leaf)));
  var glow = vec3f(0.0);
  if (u.rim_c.w > 0.0) {
    glow = glow_at(p, in.pos.xy) * u.rim_c.w;
  }
  if (u.misc.w > 5.5 && u.misc.w < 6.5) {
    // $TTYD_RMLIGHT_DEBUG=6: the marks (paper red, gloss green by level, glow blue), the scene dimmed elsewhere
    if (paper || level > 0 || is_glow(col.a) || custom) {
      return vec4f(select(0.0, 1.0, paper || custom), f32(level) / 4.0, select(0.0, 1.0, is_glow(col.a) || custom), 1.0);
    }
    return vec4f(col.rgb * 0.25, 1.0);
  }
  let d = textureLoad(depth_tex, p, 0).r;
  if (u.misc.w > 7.5 && u.misc.w < 8.5) {
    // $TTYD_RMLIGHT_DEBUG=8: the depth of field's blur share (coc) as grey, the sky's too; the scene dimmed red where
    // the room has none
    if (u.dof_b.y < 0.5) {
      return vec4f(col.rgb * 0.25 + vec3f(0.2, 0.0, 0.0), 1.0);
    }
    return vec4f(vec3f(dof_share(p)), 1.0);
  }
  var base = col.rgb;
  // the 8-bit frame: the depth of field, then the sharpen, over the drawn colour (one pass: the neighbours are taken
  // before the light, the light of the middle then lies over them). The HDR frame has them in their own places:
  // the depth of field on the light before the bloom, the sharpen after the tone curve
  if (u.dof_b.y > 0.5 && !hdr) {
    base = dof_at(p, base);
  }
  if (u.sharp_p.x > 0.5 && !hdr) {
    base = sharpened(p, base);
  }
  if (paper && u.misc.y > 0.0) {
    // the paper edge: pale where the mark ends, eased (smoothstep) so a single stray texel shows little
    let b = smoothstep(0.1, 0.6, paper_border(p));
    base = mix(base, u.rim_c.rgb, b * u.misc.y);
  }
  if (leaf) {
    // (a tracing-paper leaf over a drawn surface: the remake lights it forward, by its own layer lights, after the
    // tile pass; the surface under it (its depth and normal here) isn't its light. It drew at 1/gain as the lit pixels
    // did, so it takes the gain back, then the tone curve and the bloom as a lit pixel)
    let fb = base * max(u.glow_p.y, 1.0);
    if (hdr) {
      return vec4f(to_linear(fb + glow), 1.0);
    }
    return vec4f(min(fb, vec3f(1.0)) + glow, alpha);
  }
  if (far_depth(d)) {
    // (no depth here: the sky, and what blends over it with no depth of its own (win_00's tracing-paper canopy). All
    // of it drew at 1/gain as the lit pixels did (the sky too: remake_3d's skyFull is off), so it takes the gain back
    // the same: a blended leaf over the sky had stayed at 2/3 of its light)
    let fb = base * max(u.glow_p.y, 1.0);
    if (hdr) {
      return vec4f(mesh_fogged(to_linear(fb + glow), p, 1e6, true), 0.0);
    }
    return vec4f(mesh_fogged(min(fb, vec3f(1.0)) + glow, p, 1e6, false), alpha);
  }
  // everything else the GX scene drew where the deferred path has no surface of its own (its light pass replaces the
  // G-buffer's pixels after this): the drawn colour as it is, its gain taken back (the old ratio relight is gone). A
  // GameCube-drawn character never drew at 1/gain: as drawn (the light pass then lights it)
  let fb = base * select(max(u.glow_p.y, 1.0), 1.0, is_gc_char(col.a));
  if (hdr) {
    return vec4f(to_linear(fb + glow), 0.0);
  }
  return vec4f(min(fb, vec3f(1.0)) + glow, alpha);
}
)";

// the HDR frame's bloom (as the remake's, from its frame graph's description and its passes): a bright pass on the
// exposed light at full size (its luminance over the threshold kept x the power, a hard cut), fetched down into the
// first size blurred (1/4; 1/2 with the set's highQualityOpt) and on down to 1/16 (one bilinear fetch, or a 3x3 box
// of them a source pixel apart with smoothFilterOn); with enableFastMode the bright pass is drawn straight into
// that first size, its threshold on the bilinear mean of the 2x2 under it. Then, smallest first, each size takes the
// smaller one drawn up into it x the power by the larger of the two (a MAX blend) and is blurred: a separable
// binomial cut short (row 12's middle 9 taps at 1/2 and 1/4, row 16's middle 13 at 1/8 and 1/16)
constexpr const char* kBloomShader = R"(
@group(0) @binding(1) var src_tex: texture_2d<f32>;
@group(0) @binding(2) var small_tex: texture_2d<f32>;

// (the remake's luminance weights, remake_post_math.h lum)
fn lum(c: vec3f) -> f32 {
  return dot(c, vec3f(0.298912, 0.586611, 0.114478));
}

// (remake_post_math.h lumScale) the no-bloom mask n binarised on the set's isMaskBinarization (post[17].y)
fn mask_n(n: f32) -> f32 {
  return select(clamp(n, 0.0, 1.0), select(0.0, 1.0, n >= 0.0001), u.post[17].y > 0.5);
}
// the bright pass's threshold and power at mesh mask m (0 / 1): T + m (Tc - T), P + m (P Pc - P); and whether it
// runs (bloomWanted, post[17].x, or m 1: with it off only the mesh mask's pixels bloom)
fn bright_cut(m: f32) -> f32 {
  return u.hdr_p.z + m * (u.bloom_c.y - u.hdr_p.z);
}
fn bright_power(m: f32) -> f32 {
  return u.hdr_p.w + m * (u.hdr_p.w * u.bloom_c.z - u.hdr_p.w);
}
fn bright_runs(m: f32) -> bool {
  return u.post[17].x > 0.5 || m >= 1.0;
}

// the bright pass at one full-size pixel (on exposed light: our frame's): kept where its luminance passes the
// threshold, x the power x (1 - n). A paper character's (alpha 2) never; a deferred pixel's (alpha 1 or 4) n the
// deferred path's bloom mask (small_tex's blue at full size in this pass: the row's e8, the forward translucents
// blended over it; black without the path). The per-mesh bloom mask m: 1 on a custom-bloom shape (alpha 3) with
// the mask on, else 0 (with no shape drawn every pixel takes the normal threshold and power)
fn lum_at(q: vec2i, lim: vec2i) -> vec3f {
  let h = textureLoad(src_tex, clamp(q, vec2i(0), lim), 0);
  let m = select(0.0, 1.0, u.bloom_c.x > 0.5 && h.a > 2.5 && h.a < 3.5);
  let keep = bright_runs(m) && lum(h.rgb) > bright_cut(m) && (h.a < 1.5 || h.a > 2.5);
  let mlim = vec2i(textureDimensions(small_tex)) - vec2i(1);
  let n = select(0.0, mask_n(textureLoad(small_tex, clamp(q, vec2i(0), mlim), 0).b), h.a < 1.5 || h.a > 3.5);
  return select(vec3f(0.0), h.rgb * bright_power(m) * (1.0 - n), keep);
}

// a bilinear fetch of the source at f (its pixels, centres on integers): the bright pass's (bright) or as it is
fn fetch(f: vec2f, bright: bool) -> vec3f {
  let lim = vec2i(textureDimensions(src_tex)) - vec2i(1);
  let b = floor(f);
  let t = f - b;
  let i = vec2i(b);
  var c: array<vec3f, 4>;
  for (var k = 0; k < 4; k++) {
    let q = i + vec2i(k & 1, k >> 1u);
    c[k] = select(textureLoad(src_tex, clamp(q, vec2i(0), lim), 0).rgb, lum_at(q, lim), bright);
  }
  return mix(mix(c[0], c[1], t.x), mix(c[2], c[3], t.x), t.y);
}

// the source fetched down into a target of dims at pixel p: one bilinear fetch at its centre, or the mean of a 3x3
// box of them a source pixel apart (u.bloom_q.y: smoothFilterOn)
fn down(p: vec2f, dims: vec2f, bright: bool) -> vec3f {
  let sd = vec2f(textureDimensions(src_tex));
  let f = (p + vec2f(0.5)) / dims * sd - vec2f(0.5);
  if (u.bloom_q.y < 0.5) {
    return fetch(f, bright);
  }
  var s = vec3f(0.0);
  for (var k = 0; k < 9; k++) {
    s += fetch(f + vec2f(f32(k % 3 - 1), f32(k / 3 - 1)), bright);
  }
  return s / 9.0;
}

// (a size's dims: half the larger, rounded down to even)
fn half_of(d: vec2u) -> vec2u {
  return (d / 2u) & vec2u(~1u);
}

// the fast bright pass at f: the bilinear mean of the light (and of its marks) over the 2x2 under it, cut and powered
// as one pixel (a paper character's share kept out of it)
fn bright_mean(f: vec2f) -> vec3f {
  let lim = vec2i(textureDimensions(src_tex)) - vec2i(1);
  let b = floor(f);
  let t = f - b;
  let i = vec2i(b);
  var c = vec3f(0.0);
  var paper = 0.0;
  var custom = 0.0;
  for (var k = 0; k < 4; k++) {
    let h = textureLoad(src_tex, clamp(i + vec2i(k & 1, k >> 1u), vec2i(0), lim), 0);
    let w = select(1.0 - t.x, t.x, (k & 1) == 1) * select(1.0 - t.y, t.y, (k >> 1u) == 1);
    c += h.rgb * w;
    let mlim = vec2i(textureDimensions(small_tex)) - vec2i(1);
    let mask = textureLoad(small_tex, clamp(i + vec2i(k & 1, k >> 1u), vec2i(0), mlim), 0).b;
    paper += select(select(0.0, w * mask_n(mask), h.a < 1.5 || h.a > 3.5), w, h.a > 1.5 && h.a < 2.5);
    custom += select(0.0, w, h.a > 2.5 && h.a < 3.5);
  }
  let m = select(0.0, 1.0, u.bloom_c.x > 0.5 && custom > 0.5);
  let keep = bright_runs(m) && lum(c) > bright_cut(m);
  return select(vec3f(0.0), c * bright_power(m) * (1.0 - clamp(paper, 0.0, 1.0)), keep);
}

// the bright pass, fetched down into the first size blurred (u.bloom_q.x: 0 at 1/2, 1 at 1/4); fast (u.bloom_q.z)
// drawn there at once
@fragment
fn fs_cut(in: VsOut) -> @location(0) vec4f {
  var d = half_of(textureDimensions(src_tex));
  for (var k = 0; k < i32(u.bloom_q.x + 0.5); k++) {
    d = half_of(d);
  }
  if (u.bloom_q.z > 0.5) {
    let sd = vec2f(textureDimensions(src_tex));
    return vec4f(bright_mean((floor(in.pos.xy) + vec2f(0.5)) / vec2f(d) * sd - vec2f(0.5)), 1.0);
  }
  return vec4f(down(floor(in.pos.xy), vec2f(d), true), 1.0);
}

// the next size down
@fragment
fn fs_half(in: VsOut) -> @location(0) vec4f {
  return vec4f(down(floor(in.pos.xy), vec2f(half_of(textureDimensions(src_tex))), false), 1.0);
}

// (binomial rows 12 and 16 without their two outer taps a side: the sums 4070 and 65502)
const B9 = array<f32, 9>(66.0, 220.0, 495.0, 792.0, 924.0, 792.0, 495.0, 220.0, 66.0);
const B13 = array<f32, 13>(120.0, 560.0, 1820.0, 4368.0, 8008.0, 11440.0, 12870.0, 11440.0, 8008.0, 4368.0, 1820.0,
                           560.0, 120.0);

// the smaller size between its pixel centres (f in its pixels)
fn small_at(f: vec2f) -> vec3f {
  let lim = vec2i(textureDimensions(small_tex)) - vec2i(1);
  let b = floor(f);
  let t = f - b;
  let i = vec2i(b);
  let c00 = textureLoad(small_tex, clamp(i, vec2i(0), lim), 0).rgb;
  let c10 = textureLoad(small_tex, clamp(i + vec2i(1, 0), vec2i(0), lim), 0).rgb;
  let c01 = textureLoad(small_tex, clamp(i + vec2i(0, 1), vec2i(0), lim), 0).rgb;
  let c11 = textureLoad(small_tex, clamp(i + vec2i(1, 1), vec2i(0), lim), 0).rgb;
  return mix(mix(c00, c10, t.x), mix(c01, c11, t.x), t.y);
}

// this size at q with the smaller one drawn up into it x the power, the larger kept (the smallest size's smaller
// is black: itself)
fn combined(q: vec2i, lim: vec2i) -> vec3f {
  let c = clamp(q, vec2i(0), lim);
  let f = (vec2f(c) + vec2f(0.5)) / vec2f(lim + vec2i(1)) * vec2f(textureDimensions(small_tex)) - vec2f(0.5);
  return max(textureLoad(src_tex, c, 0).rgb, small_at(f) * u.hdr_p.w);
}

fn blur(p: vec2i, dir: vec2i, up: bool) -> vec3f {
  let dims = vec2i(textureDimensions(src_tex));
  let lim = dims - vec2i(1);
  var s = vec3f(0.0);
  // (the size from the full frame's width: 1/8 and 1/16 take 13 taps)
  if (u.tgt.x >= 6.0 * f32(dims.x)) {
    for (var i = 0; i < 13; i++) {
      let q = p + dir * (i - 6);
      s += select(textureLoad(src_tex, clamp(q, vec2i(0), lim), 0).rgb, combined(q, lim), up) * B13[i];
    }
    return s / 65502.0;
  }
  for (var i = 0; i < 9; i++) {
    let q = p + dir * (i - 4);
    s += select(textureLoad(src_tex, clamp(q, vec2i(0), lim), 0).rgb, combined(q, lim), up) * B9[i];
  }
  return s / 4070.0;
}

// the horizontal blur of this size with the smaller one combined into it, into the work copy
@fragment
fn fs_blur_h(in: VsOut) -> @location(0) vec4f {
  return vec4f(blur(vec2i(in.pos.xy), vec2i(1, 0), true), 1.0);
}

// the vertical blur, from the work copy back into the size
@fragment
fn fs_blur_v(in: VsOut) -> @location(0) vec4f {
  return vec4f(blur(vec2i(in.pos.xy), vec2i(0, 1), false), 1.0);
}
)";

// (the depth of field, the tone map, the pre-HUD filter and FXAA after the bloom: room_post.cpp)

aurora::gfx::DrawTypeId sDrawType = aurora::gfx::InvalidDrawType;
aurora::gfx::DrawTypeId sCompType = aurora::gfx::InvalidDrawType;   // the HDR frame's last step (room_post.cpp)
aurora::gfx::EncoderTaskId sHdrTask = aurora::gfx::InvalidEncoderTask; // the HDR frame's light and bloom
bool sUnsupported = false;
bool sHdrUnsupported = false;
std::mutex sPipelineMutex;
wgpu::BindGroupLayout sLayout, sBloomLayout;
wgpu::ShaderModule sModule, sBloomModule;
wgpu::Texture sBlackTex, sWhiteTex; // stand-ins: no normals (alpha 0), no shadow map (depth "far" either way)
wgpu::TextureView sNoNormal, sNoShadow;
bool sReversed = false;

// the scene as drawn (colour, depth, normals), snapshot before the sun's map is drawn over its depth
aurora::gfx::ResolvedTargets sScene;
uint32_t sSceneFrame = ~0u;
// the sun's map drawn this frame into the scene's depth buffer (its depth snapshot), kept until the pass takes it
wgpu::TextureView sShadow;
uint32_t sShadowFrame = ~0u;
wgpu::TextureView sPera; // the paper characters' maps (portRoomLightPeraBegin/End)
uint32_t sPeraFrame = ~0u;
bool sPeraOpen = false;
bool sShadowOpen = false;
// the mesh fog's card targets drawn this frame (each its colour and depth, one per pair of card values), kept until
// the pass takes them
aurora::gfx::ResolvedTargets sFog[PORT_ROOM_FOG_GROUPS];
int sFogCount = 0;
uint32_t sFogFrame = ~0u;
bool sFogOpen = false;
// the baked light boost's target drawn this frame (its colour and depth), kept until the pass takes it
aurora::gfx::ResolvedTargets sBake;
uint32_t sBakeFrame = ~0u;
bool sBakeOpen = false;
// the frame the room's bloom was last drawn on the HDR frame (portRoomLightHdrBloomed)
std::atomic<uint32_t> sHdrBloomFrame{~0u};
// the frame the tone step last drew the room's vignette (portRoomLightHdrVignetted)
std::atomic<uint32_t> sHdrVignetteFrame{~0u};

// (render worker) the HDR frame's targets: the light (float16, the scene's size) and the bloom's four sizes, each
// with its work copy; made again when the scene's size changes
struct HdrTargets {
  uint32_t w = 0, h = 0;
  wgpu::Texture hdr;
  wgpu::TextureView hdrV;
  int levels = 0;
  wgpu::Texture lv[4], work[4];
  wgpu::TextureView lvV[4], workV[4];
  uint32_t lw[4]{}, lh[4]{};
};
HdrTargets sHdr;
bool sHdrDrawn = false;  // (render worker) this frame's task drew the light: the last step may run
// (diagnosis, portRoomLightHdrState) why the last compose took the 8-bit frame, and the HDR frame's draws so far:
// tasks that drew the light, tasks that drew the bloom, last steps drawn, last steps left out (no light this frame)
const char* sHdrWhy = "not asked yet";
std::atomic<uint32_t> sHdrTasks{0}, sHdrBlooms{0}, sHdrComps{0}, sHdrCompsLeft{0};
bool sHdrBloomed = false; // (render worker) and its bloom
int sHdrBloomFirst = 0;   // (render worker) its largest size (the one the tone step adds)

constexpr wgpu::TextureFormat kHdrFormat = wgpu::TextureFormat::RGBA16Float;
enum HdrVariant { kHdrLight = 0, kHdrBright, kHdrDown, kHdrBlurH, kHdrBlurV, kHdrVariants };

// the HDR passes' own layout (one float16 colour target, no depth): their pipelines' key in the worker cache
const aurora::gfx::RenderTargetLayout& hdrLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524C2D4844522D31ull; // (ours: no Aurora layout has it)
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[0].format = kHdrFormat;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}

bool invert4(const float* m, float* out) {
  // (cofactor expansion; m and out row-major)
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
  if (std::fabs(det) < 1e-20f) {
    return false;
  }
  for (int i = 0; i < 16; ++i) {
    out[i] = inv[i] / det;
  }
  return true;
}

wgpu::TextureView standIn(const wgpu::Device& dev, wgpu::Texture& tex, wgpu::TextureFormat fmt, const void* texel,
                          uint32_t bytes) {
  const wgpu::TextureDescriptor td{
      .label = "Room light stand-in",
      .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
      .size = {1, 1, 1},
      .format = fmt,
  };
  tex = dev.CreateTexture(&td);
  const wgpu::TexelCopyTextureInfo dst{.texture = tex};
  const wgpu::TexelCopyBufferLayout layout{.bytesPerRow = bytes, .rowsPerImage = 1};
  const wgpu::Extent3D size{1, 1, 1};
  dev.GetQueue().WriteTexture(&dst, texel, bytes, &layout, &size);
  return tex.CreateView();
}

wgpu::ShaderModule moduleOf(const wgpu::Device& dev, const char* body, const char* label) {
  const std::string code = std::string(kUniformWgsl) + body;
  wgpu::ShaderSourceWGSL source{};
  source.code = code.c_str();
  const wgpu::ShaderModuleDescriptor moduleDesc{.nextInChain = &source, .label = label};
  return dev.CreateShaderModule(&moduleDesc);
}

// a bind group layout: the uniforms at 0, then `textures` unfilterable 2D textures at 1..
wgpu::BindGroupLayout layoutOf(const wgpu::Device& dev, uint32_t textures, const char* label) {
  wgpu::BindGroupLayoutEntry entries[17] = {};
  entries[0] = {.binding = 0,
                .visibility = wgpu::ShaderStage::Fragment,
                .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(Uniforms)}};
  for (uint32_t b = 1; b <= textures && b < 17; b++) {
    entries[b] = {.binding = b,
                  .visibility = wgpu::ShaderStage::Fragment,
                  .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                              .viewDimension = wgpu::TextureViewDimension::e2D}};
  }
  const wgpu::BindGroupLayoutDescriptor layoutDesc{.label = label, .entryCount = textures + 1, .entries = entries};
  return dev.CreateBindGroupLayout(&layoutDesc);
}

// (main thread, under sPipelineMutex) the shaders, layouts and stand-ins every pipeline here shares
void ensureShared(const wgpu::Device& dev) {
  if (sLayout) {
    return;
  }
  sLayout = layoutOf(dev, 4 + 2 * PORT_ROOM_FOG_GROUPS + 4, "Room light bind group layout"); // (16: room_refl)
  sBloomLayout = layoutOf(dev, 2, "Room light bloom bind group layout");
  sModule = moduleOf(dev, (std::string(kShader) + portRoomLightTermWgsl()).c_str(), "Room light");
  sBloomModule = moduleOf(dev, kBloomShader, "Room light bloom");
  const uint32_t noNormal = 0; // (RGBA8: alpha 0, no normal there; black: no bloom, no card)
  sNoNormal = standIn(dev, sBlackTex, wgpu::TextureFormat::RGBA8Unorm, &noNormal, 4);
  const float farDepth = 0.5f; // (unused: the pass is told there is no map, no cards)
  sNoShadow = standIn(dev, sWhiteTex, wgpu::TextureFormat::R32Float, &farDepth, 4);
}
} // namespace

// (tests: the term dump) the light pass's layout and its whole shader, for its own pipelines
void portRoomLightTermShared(const wgpu::Device& dev, wgpu::BindGroupLayout* layout, std::string* wgsl) {
  std::lock_guard lock{sPipelineMutex};
  ensureShared(dev);
  *layout = sLayout;
  *wgsl = std::string(kUniformWgsl) + kShader + portRoomLightTermWgsl();
}

namespace {

// a full-screen pipeline over the pass's layout: `entry` of `module` with `bindLayout`, the scene colour written (the
// other attachments kept), the depth written whatever was there when the pass has one
wgpu::RenderPipeline fullScreen(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout& lay,
                                const wgpu::ShaderModule& module, const char* entry,
                                const wgpu::BindGroupLayout& bindLayout, const char* label) {
  wgpu::ColorTargetState targets[aurora::gfx::MaxColorAttachments]{};
  const uint32_t count = std::max<uint32_t>(lay.colorAttachmentCount, 1);
  for (uint32_t i = 0; i < count && i < aurora::gfx::MaxColorAttachments; ++i) {
    targets[i].format = lay.colorAttachments[i].format;
    // the colour and its alpha (a mark put back); other attachments as they are
    targets[i].writeMask =
        i == aurora::gfx::SceneColorAttachmentIndex ? wgpu::ColorWriteMask::All : wgpu::ColorWriteMask::None;
  }
  const wgpu::FragmentState fragment{.module = module, .entryPoint = entry, .targetCount = count, .targets = targets};
  const wgpu::PipelineLayoutDescriptor pipelineLayoutDesc{.bindGroupLayoutCount = 1, .bindGroupLayouts = &bindLayout};
  const auto pipelineLayout = dev.CreatePipelineLayout(&pipelineLayoutDesc);
  wgpu::DepthStencilState depth{
      .format = lay.depthStencilFormat,
      .depthWriteEnabled = wgpu::OptionalBool::True, // (the scene's depth put back over the sun's map)
      .depthCompare = wgpu::CompareFunction::Always,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = label,
      .layout = pipelineLayout,
      .vertex = {.module = module, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .depthStencil = lay.depthStencilFormat != wgpu::TextureFormat::Undefined ? &depth : nullptr,
      .multisample = {.count = std::max<uint32_t>(lay.sampleCount, 1), .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}

// (main thread, port/worker_pipelines.h) the pipeline for the pass it draws in
wgpu::RenderPipeline pipelineBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout& lay, int) {
  std::unique_lock lock{sPipelineMutex};
  ensureShared(dev);
  const wgpu::ShaderModule module = sModule;
  const wgpu::BindGroupLayout layout = sLayout;
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return fullScreen(dev, lay, module, "fs_main", layout, "Room light");
}
wpipe::Cache sPipelineCache{"room_light", pipelineBuild};

// (main thread) the HDR frame's passes, into its float16 targets (hdrLayout): the light, then the bloom's
wgpu::RenderPipeline hdrBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout& lay, int variant) {
  std::unique_lock lock{sPipelineMutex};
  ensureShared(dev);
  static const char* const kEntry[kHdrVariants] = {"fs_hdr", "fs_cut", "fs_half", "fs_blur_h", "fs_blur_v"};
  if (variant < 0 || variant >= kHdrVariants) {
    return {};
  }
  const bool light = variant == kHdrLight;
  const wgpu::ShaderModule module = light ? sModule : sBloomModule;
  const wgpu::BindGroupLayout layout = light ? sLayout : sBloomLayout;
  lock.unlock(); // (the build unlocked, as pipelineBuild's)
  return fullScreen(dev, lay, module, kEntry[variant], layout, light ? "Room light HDR" : "Room light bloom");
}
wpipe::Cache sHdrCache{"room_light_hdr", hdrBuild};

// (any thread) the pipelines of the HDR passes are built (a layout not seen yet is queued for the main thread)
bool hdrPipelinesReady() {
  aurora::gfx::DrawContext c{};
  c.layout = hdrLayout();
  bool all = true;
  for (int v = 0; v < kHdrVariants; v++) {
    all = sHdrCache.get(c, v) && all;
  }
  return all;
}

void releasePayload(const Payload& p) {
  for (WGPUTextureView v : {p.color, p.depth, p.normal, p.shadow, p.bakeColor, p.bakeDepth}) {
    if (v != nullptr) {
      wgpuTextureViewRelease(v);
    }
  }
  for (int g = 0; g < PORT_ROOM_FOG_GROUPS; g++) {
    for (WGPUTextureView v : {p.fogColor[g], p.fogDepth[g]}) {
      if (v != nullptr) {
        wgpuTextureViewRelease(v);
      }
    }
  }
}

// (render worker) the light pass's bind group for its views (null ones: their stand-ins)
wgpu::BindGroup lightBindGroup(const wgpu::Device& dev, const wgpu::Buffer& uniforms, const Payload& payload,
                               const wgpu::TextureView& color, const wgpu::TextureView& depth) {
  wgpu::TextureView nv, sv, fc[PORT_ROOM_FOG_GROUPS], fd[PORT_ROOM_FOG_GROUPS], bc, bd, pv;
  {
    std::lock_guard lock{sPipelineMutex};
    nv = payload.normal != nullptr ? wgpu::TextureView(payload.normal) : sNoNormal;
    sv = payload.shadow != nullptr ? wgpu::TextureView(payload.shadow) : sNoShadow;
    bc = payload.bakeColor != nullptr ? wgpu::TextureView(payload.bakeColor) : sNoNormal;
    bd = payload.bakeDepth != nullptr ? wgpu::TextureView(payload.bakeDepth) : sNoShadow;
    for (int g = 0; g < PORT_ROOM_FOG_GROUPS; g++) {
      fc[g] = payload.fogColor[g] != nullptr ? wgpu::TextureView(payload.fogColor[g]) : sNoNormal;
      fd[g] = payload.fogDepth[g] != nullptr ? wgpu::TextureView(payload.fogDepth[g]) : sNoShadow;
    }
    // (the paper characters' maps: the last fog group's depth with no colour)
    constexpr int kLast = PORT_ROOM_FOG_GROUPS - 1;
    const bool pera = payload.fogColor[kLast] == nullptr && payload.fogDepth[kLast] != nullptr;
    pv = pera ? wgpu::TextureView(payload.fogDepth[kLast]) : sNoShadow;
    if (pera) {
      fd[kLast] = sNoShadow;
    }
  }
  wgpu::BindGroupEntry entries[5 + 2 * PORT_ROOM_FOG_GROUPS + 4] = {
      {.binding = 0, .buffer = uniforms, .offset = payload.uniforms.offset, .size = sizeof(Uniforms)},
      {.binding = 1, .textureView = color},
      {.binding = 2, .textureView = depth},
      {.binding = 3, .textureView = nv},
      {.binding = 4, .textureView = sv},
  };
  for (int g = 0; g < PORT_ROOM_FOG_GROUPS; g++) {
    entries[5 + 2 * g] = {.binding = uint32_t(5 + 2 * g), .textureView = fc[g]};
    entries[6 + 2 * g] = {.binding = uint32_t(6 + 2 * g), .textureView = fd[g]};
  }
  constexpr uint32_t kBake = 5 + 2 * PORT_ROOM_FOG_GROUPS; // (the baked light boost's target: 13, 14)
  entries[kBake] = {.binding = kBake, .textureView = bc};
  entries[kBake + 1] = {.binding = kBake + 1, .textureView = bd};
  entries[kBake + 2] = {.binding = kBake + 2, .textureView = pv}; // (the paper characters' maps: 15)
  // (the reflection stage's target, drawn ahead of this pass this frame: 16; else the black stand-in, alpha 0)
  const WGPUTextureView rv = roomReflTake();
  {
    std::lock_guard lock{sPipelineMutex};
    entries[kBake + 3] = {.binding = kBake + 3, .textureView = rv != nullptr ? wgpu::TextureView(rv) : sNoNormal};
  }
  const wgpu::BindGroupDescriptor bindDesc{.layout = sLayout, .entryCount = kBake + 4, .entries = entries};
  return dev.CreateBindGroup(&bindDesc);
}

// (render worker) the pass: the snapshots and uniforms bound, a full-screen triangle
void draw(const aurora::gfx::DrawContext& ctx, const wgpu::RenderPassEncoder& pass, const void* data, size_t size,
          void*) {
  if (size != sizeof(Payload)) {
    return;
  }
  Payload payload;
  std::memcpy(&payload, data, sizeof(payload));
  const auto pipeline = sPipelineCache.get(ctx);
  if (pipeline && payload.color != nullptr && payload.depth != nullptr) {
    const auto bindGroup = lightBindGroup(ctx.device, ctx.uniformBuffer, payload, wgpu::TextureView(payload.color),
                                          wgpu::TextureView(payload.depth));
    pass.SetPipeline(pipeline);
    pass.SetBindGroup(0, bindGroup, 0, nullptr);
    pass.Draw(3);
  }
  releasePayload(payload);
}

// (render worker) the HDR frame's targets for a scene of w x h (the bloom's sizes 1/2 .. 1/16, each rounded down to
// even, as long as they stay 2 or more)
bool hdrTargets(const wgpu::Device& dev, uint32_t w, uint32_t h) {
  if (sHdr.hdr && sHdr.w == w && sHdr.h == h) {
    return true;
  }
  sHdr = {};
  auto make = [&](uint32_t tw, uint32_t th, wgpu::Texture& t, wgpu::TextureView& v, const char* label) {
    const wgpu::TextureDescriptor td{
        .label = label,
        .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
        .size = {tw, th, 1},
        .format = kHdrFormat,
    };
    t = dev.CreateTexture(&td);
    v = t ? t.CreateView() : wgpu::TextureView{};
    return bool(v);
  };
  if (!make(w, h, sHdr.hdr, sHdr.hdrV, "Room light HDR")) {
    sHdr = {};
    return false;
  }
  uint32_t lw = w, lh = h;
  for (int i = 0; i < 4; i++) {
    lw = (lw / 2) & ~1u;
    lh = (lh / 2) & ~1u;
    if (lw < 2 || lh < 2 || !make(lw, lh, sHdr.lv[i], sHdr.lvV[i], "Room light bloom") ||
        !make(lw, lh, sHdr.work[i], sHdr.workV[i], "Room light bloom work")) {
      break;
    }
    sHdr.lw[i] = lw;
    sHdr.lh[i] = lh;
    sHdr.levels = i + 1;
  }
  sHdr.w = w;
  sHdr.h = h;
  return true;
}

// (render worker) one full-screen pass into `target` (cleared first)
void hdrPass(const wgpu::CommandEncoder& cmd, const wgpu::RenderPipeline& pipeline, const wgpu::BindGroup& group,
             const wgpu::TextureView& target, const char* label) {
  const wgpu::RenderPassColorAttachment att{
      .view = target,
      .loadOp = wgpu::LoadOp::Clear,
      .storeOp = wgpu::StoreOp::Store,
      .clearValue = {0.0, 0.0, 0.0, 0.0},
  };
  const wgpu::RenderPassDescriptor rp{.label = label, .colorAttachmentCount = 1, .colorAttachments = &att};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetPipeline(pipeline);
  pass.SetBindGroup(0, group, 0, nullptr);
  pass.Draw(3);
  pass.End();
}

// (render worker) the HDR frame's encoder task, between the scene's passes: the light into the float target (the
// deferred path's light, its decals, the screen fog and its forward draws over it), the depth of field, the room's
// bloom (bright pass, the sizes down, each blurred and the smaller combined up into it), then the tone map and the
// pre-HUD filter into the post chain's encoded frame (room_post.cpp)
void hdrTask(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const void* data,
             size_t size, void*) {
  sHdrDrawn = false;
  sHdrBloomed = false;
  if (size != sizeof(HdrPayload)) {
    return;
  }
  HdrPayload hp;
  std::memcpy(&hp, data, sizeof(hp));
  const Payload& payload = hp.light;
  aurora::gfx::DrawContext dc{};
  dc.layout = hdrLayout();
  wgpu::RenderPipeline pl[kHdrVariants];
  bool ready = payload.color != nullptr && payload.depth != nullptr;
  for (int v = 0; v < kHdrVariants && ready; v++) {
    pl[v] = sHdrCache.get(dc, v);
    ready = bool(pl[v]);
  }
  roomPostBegin(hp.post & kRoomPostFlagBits);
  roomPostCheckBegin(ctx, cmd, uint8_t(hp.post >> 3)); // (the post chain's check gate: nothing without it)
  if (ready && hdrTargets(ctx.device, hp.width, hp.height)) {
    const auto group = lightBindGroup(ctx.device, ctx.uniformBuffer, payload, wgpu::TextureView(payload.color),
                                      wgpu::TextureView(payload.depth));
    hdrPass(cmd, pl[kHdrLight], group, sHdr.hdrV, "Room light HDR");
    {
      wgpu::TextureView sv, nv;
      {
        std::lock_guard lock{sPipelineMutex};
        sv = payload.shadow != nullptr ? wgpu::TextureView(payload.shadow) : sNoShadow;
        nv = payload.normal != nullptr ? wgpu::TextureView(payload.normal) : sNoNormal;
      }
      roomDeferredApply(ctx, cmd, sHdr.hdrV, wgpu::TextureView(payload.depth), sv, wgpu::TextureView(payload.color), nv,
                        payload.uniforms.offset, hp.width, hp.height);
      // (the screen fog where the deferred path drew none this frame; else it ran between its light and forward)
      roomPostFog(ctx, cmd, sHdr.hdrV, wgpu::TextureView(payload.depth), payload.uniforms.offset, hp.width, hp.height);
    }
    roomEvfHdr(ctx, cmd, sHdr.hdrV, wgpu::TextureView(payload.color), hp.width, hp.height); // (event filters)
    portRoomLightTermTap(ctx.device, cmd, group, hp.width, hp.height); // (tests: the term dump)
    sHdrTasks++;
    auto bloomGroup = [&](const wgpu::TextureView& src, const wgpu::TextureView& small) {
      const wgpu::BindGroupEntry entries[] = {
          {.binding = 0, .buffer = ctx.uniformBuffer, .offset = payload.uniforms.offset, .size = sizeof(Uniforms)},
          {.binding = 1, .textureView = src},
          {.binding = 2, .textureView = small},
      };
      const wgpu::BindGroupDescriptor bindDesc{.layout = sBloomLayout, .entryCount = 3, .entries = entries};
      return ctx.device.CreateBindGroup(&bindDesc);
    };
    if (hp.dof) {
      // the depth of field after the forward draws, before the bloom
      roomPostDof(ctx, cmd, sHdr.hdrV, wgpu::TextureView(payload.depth), payload.uniforms.offset, hp.width,
                  hp.height);
    }
    // ---- (the post chain's check gate: the frame into the bloom and the tone map; no-ops without it)
    roomPostCheckTap(ctx, cmd, kTapHdr, sHdr.hdrV);
    // ----
    if (hp.bloom && sHdr.levels > 0) {
      wgpu::TextureView black;
      {
        std::lock_guard lock{sPipelineMutex};
        black = sNoNormal;
      }
      const int n = sHdr.levels;
      // (the bright pass fetched straight into the first size blurred; each smaller one blurred first, then drawn up
      // into the next and blurred with it)
      const int first = std::clamp(int(hp.bloomFirst), 0, n - 1);
      // (the deferred path's bloom mask beside it, Q29 7; black without it)
      wgpu::TextureView mask = roomDeferredBloomMask(hp.width, hp.height);
      hdrPass(cmd, pl[kHdrBright], bloomGroup(sHdr.hdrV, mask ? mask : black), sHdr.lvV[first],
              "Room light bloom bright");
      for (int i = first + 1; i < n; i++) {
        hdrPass(cmd, pl[kHdrDown], bloomGroup(sHdr.lvV[i - 1], black), sHdr.lvV[i], "Room light bloom down");
      }
      // ---- (the check gate: the mask and each size before its blur)
      if (roomPostCheckTapping()) {
        roomPostCheckTap(ctx, cmd, kTapMask, mask ? mask : black);
        for (int i = first; i < n && i < 4; i++) {
          roomPostCheckTap(ctx, cmd, kTapDown0 + i, sHdr.lvV[i]);
        }
      }
      // ----
      for (int i = n - 1; i >= first; i--) {
        hdrPass(cmd, pl[kHdrBlurH], bloomGroup(sHdr.lvV[i], i + 1 < n ? sHdr.lvV[i + 1] : black), sHdr.workV[i],
                "Room light bloom blur");
        hdrPass(cmd, pl[kHdrBlurV], bloomGroup(sHdr.workV[i], black), sHdr.lvV[i], "Room light bloom blur");
      }
      // ---- (the check gate: each size after its blur)
      if (roomPostCheckTapping()) {
        for (int i = first; i < n && i < 4; i++) {
          roomPostCheckTap(ctx, cmd, kTapBlur0 + i, sHdr.lvV[i]);
        }
        roomPostCheckBloom(first, std::min(n, 4));
      }
      // ----
      sHdrBloomFirst = first;
      sHdrBloomed = true;
      sHdrBlooms++;
    }
    // the tone map (the bloom's largest size added) and the pre-HUD filter, for the last step
    const wgpu::TextureView bloomV = sHdrBloomed ? sHdr.lvV[std::clamp(sHdrBloomFirst, 0, sHdr.levels - 1)]
                                                 : wgpu::TextureView();
    sHdrDrawn = roomPostTone(ctx, cmd, sHdr.hdrV, bloomV, payload.uniforms.offset, hp.width, hp.height);
  }
  roomPostCheckEnd(cmd); // (the check gate: the copy read back a frame later)
  releasePayload(payload);
}

// (render worker) the HDR frame's last step in the scene's pass: FXAA from the post chain's encoded frame
// (room_post.cpp), the scene's depth and alpha marks put back
void compDraw(const aurora::gfx::DrawContext& ctx, const wgpu::RenderPassEncoder& pass, const void* data, size_t size,
              void*) {
  if (size != sizeof(CompPayload)) {
    return;
  }
  CompPayload payload;
  std::memcpy(&payload, data, sizeof(payload));
  const auto color = wgpu::TextureView::Acquire(payload.color);
  const auto depth = wgpu::TextureView::Acquire(payload.depth);
  if (!sHdrDrawn || !roomPostFinal(ctx, pass, payload.uniforms.offset, color, depth)) {
    sHdrCompsLeft++;
    return;
  }
  sHdrDrawn = false;
  sHdrComps++;
}

void unsupported(const char* why) {
  if (!sUnsupported) {
    SDL_Log("room_light: not supported here (%s): off for this run", why);
  }
  sUnsupported = true;
}

bool ensureDrawType() {
  if (sPipelineCache.refused()) {
    unsupported("the device refused its shader");
  }
  if (sUnsupported) {
    return false;
  }
  if (sDrawType == aurora::gfx::InvalidDrawType) {
    sDrawType = aurora::gfx::register_draw_type({.label = "Room light", .draw = draw});
    if (sDrawType == aurora::gfx::InvalidDrawType) {
      unsupported("no custom draws");
      return false;
    }
    sReversed = aurora::gfx::uses_reversed_z();
  }
  return true;
}

// the HDR frame can be drawn: its float16 pipelines built (a device that can't build them refuses them, and the
// pass stays on the 8-bit frame, as before, for the run), its task and last step registered.
// $TTYD_RMLIGHT_HDR=0: the 8-bit frame always
bool hdrAvailable() {
  static const bool off = [] {
    const char* e = std::getenv("TTYD_RMLIGHT_HDR");
    return e != nullptr && e[0] == '0';
  }();
  if (off || sHdrUnsupported || !ensureDrawType()) {
    sHdrWhy = off ? "off ($TTYD_RMLIGHT_HDR=0)" : "not on this device";
    return false;
  }
  if (sHdrCache.refused() || roomPostRefused()) {
    if (!sHdrUnsupported) {
      SDL_Log("room_light: no float16 frame on this device: the 8-bit frame for this run");
    }
    sHdrUnsupported = true;
    sHdrWhy = "its pipelines refused";
    return false;
  }
  if (sHdrTask == aurora::gfx::InvalidEncoderTask) {
    sHdrTask = aurora::gfx::register_encoder_task_type({.label = "Room light HDR", .callback = hdrTask});
    sCompType = aurora::gfx::register_draw_type({.label = "Room light tone", .draw = compDraw});
    if (sHdrTask == aurora::gfx::InvalidEncoderTask || sCompType == aurora::gfx::InvalidDrawType) {
      sHdrUnsupported = true;
      sHdrWhy = "no encoder tasks or custom draws";
      return false;
    }
  }
  // (the last step's pipeline for the scene's layout, and the passes', queued for the main thread until built)
  aurora::gfx::DrawContext c{};
  c.layout = aurora::gfx::scene_render_target_layout();
  const bool comp = roomPostReady(c.layout);
  const bool ready = hdrPipelinesReady() && comp;
  if (!ready) {
    sHdrWhy = "its pipelines not built yet";
  }
  return ready;
}

} // namespace

extern "C" int portRoomLightAvailable(void) {
  return ensureDrawType() ? 1 : 0;
}

extern "C" int portRoomLightReversedZ(void) {
  ensureDrawType();
  return sReversed ? 1 : 0;
}

extern "C" unsigned char portRoomLightGlossAlpha(int level) {
  static const unsigned char kAlpha[PORT_ROOM_GLOSS_LEVELS] = {8, 16, 24, 32};
  return level >= 1 && level <= PORT_ROOM_GLOSS_LEVELS ? kAlpha[level - 1] : 0;
}

extern "C" unsigned char portRoomLightPaperAlpha(void) {
  return 40;
}

extern "C" unsigned char portRoomLightLeafAlpha(void) {
  return 88;
}

extern "C" unsigned char portRoomLightGlowAlpha(void) {
  return 48;
}

extern "C" unsigned char portRoomLightGlowLevelAlpha(int level) {
  return static_cast<unsigned char>(48 + 8 * (std::clamp(level, 1, 4) - 1));
}

extern "C" const char* portRoomLightHdrState(void) {
  static char buf[160];
  std::snprintf(buf, sizeof(buf), "%s; light %u, bloom %u, tone %u (left out %u)", sHdrWhy, sHdrTasks.load(),
                sHdrBlooms.load(), sHdrComps.load(), sHdrCompsLeft.load());
  return buf;
}

extern "C" int portRoomLightHdrBloomed(void) {
  const uint32_t f = sHdrBloomFrame.load();
  return f != ~0u && f + 2u > aurora::gfx::current_frame() ? 1 : 0;
}

extern "C" int portRoomLightHdrVignetted(void) {
  const uint32_t f = sHdrVignetteFrame.load();
  return f != ~0u && f + 2u > aurora::gfx::current_frame() ? 1 : 0;
}

extern "C" int portRoomLightFogBegin(void) {
  // (an offscreen target of the scene's size: the cards' own colour and depth, the scene's not in it; the pass
  // compares the two depths itself. The frame's next one: up to PORT_ROOM_FOG_GROUPS)
  if (sFogFrame != aurora::gfx::current_frame()) {
    for (aurora::gfx::ResolvedTargets& t : sFog) {
      t = {};
    }
    sFogCount = 0;
    sFogFrame = aurora::gfx::current_frame();
  }
  if (sFogOpen || sShadowOpen || sSceneFrame != aurora::gfx::current_frame() || sScene.width == 0 ||
      aurora::gfx::is_offscreen() || sFogCount >= PORT_ROOM_FOG_GROUPS) {
    return 0;
  }
  AuroraSceneView view;
  if (!aurora_scene_view(&view) || view.viewport[2] < 1.f || view.viewport[3] < 1.f) {
    return 0;
  }
  if (!aurora::gfx::create_pass(sScene.width, sScene.height)) {
    return 0;
  }
  sFogOpen = true;
  // (the 3D view's rectangle in the target's pixels, as the scene's: the same pixels line up)
  GXSetViewportRender(view.viewport[0], view.viewport[1], view.viewport[2], view.viewport[3], view.depthRange[0],
                      view.depthRange[1]);
  GXSetScissorRender(0, 0, sScene.width, sScene.height);
  return 1;
}

extern "C" int portRoomLightFogEnd(void) {
  if (!sFogOpen) {
    return 0;
  }
  sFogOpen = false;
  aurora::gfx::ResolvedTargets& t = sFog[sFogCount];
  t = {};
  if (!aurora::gfx::resolve_pass({.color = true, .depth = true, .normal = false}, t) || !t.color || !t.depth) {
    t = {};
    return 0;
  }
  sFogCount++;
  return 1;
}

extern "C" int portRoomLightBakeBegin(void) {
  // (an offscreen target of the scene's size, as the mesh fog's cards': the boosting shapes' own baked channels and
  // depth, the scene's not in it; the pass takes them only where the two depths agree)
  if (sBakeFrame != aurora::gfx::current_frame()) {
    sBake = {};
  }
  if (sBakeOpen || sFogOpen || sShadowOpen || sSceneFrame != aurora::gfx::current_frame() || sScene.width == 0 ||
      aurora::gfx::is_offscreen()) {
    return 0;
  }
  AuroraSceneView view;
  if (!aurora_scene_view(&view) || view.viewport[2] < 1.f || view.viewport[3] < 1.f) {
    return 0;
  }
  if (!aurora::gfx::create_pass(sScene.width, sScene.height)) {
    return 0;
  }
  sBakeOpen = true;
  GXSetViewportRender(view.viewport[0], view.viewport[1], view.viewport[2], view.viewport[3], view.depthRange[0],
                      view.depthRange[1]);
  GXSetScissorRender(0, 0, sScene.width, sScene.height);
  return 1;
}

extern "C" int portRoomLightBakeEnd(void) {
  if (!sBakeOpen) {
    return 0;
  }
  sBakeOpen = false;
  sBake = {};
  if (!aurora::gfx::resolve_pass({.color = true, .depth = true, .normal = false}, sBake) || !sBake.color ||
      !sBake.depth) {
    sBake = {};
    return 0;
  }
  sBakeFrame = aurora::gfx::current_frame();
  return 1;
}

// (room_refl.cpp) the scene snapshot's size this frame, while no other target of the pass is open; 0: none
extern "C" int portRoomLightSceneSize(uint32_t* w, uint32_t* h) {
  if (sBakeOpen || sFogOpen || sShadowOpen || sSceneFrame != aurora::gfx::current_frame() || sScene.width == 0) {
    return 0;
  }
  *w = sScene.width;
  *h = sScene.height;
  return 1;
}

extern "C" unsigned char portRoomLightCustomBloomAlpha(void) {
  return 80;
}

extern "C" int portRoomLightSceneBegin(void) {
  if (!ensureDrawType() || aurora::gfx::is_offscreen()) {
    return 0;
  }
  sScene = {};
  if (!aurora::gfx::resolve_pass({.color = true, .depth = true, .normal = true}, sScene)) {
    return 0;
  }
  if (!sScene.depth || !sScene.color) {
    unsupported("no depth snapshots on this device");
    sScene = {};
    return 0;
  }
  sSceneFrame = aurora::gfx::current_frame();
  return 1;
}

extern "C" int portRoomLightShadowBegin(void) {
  // (the map is drawn into the scene's own depth buffer, its colour writes off: an offscreen pass's GX draws never
  // reached its snapshot here. The pass puts the scene's depth back)
  if (sShadowOpen || sSceneFrame != aurora::gfx::current_frame()) {
    return 0;
  }
  sShadowOpen = true;
  return 1;
}

extern "C" int portRoomLightShadowEnd(void) {
  if (!sShadowOpen) {
    return 0;
  }
  sShadowOpen = false;
  aurora::gfx::ResolvedTargets t;
  if (!aurora::gfx::resolve_pass({.color = false, .depth = true, .normal = false}, t) || !t.depth) {
    sShadow = nullptr;
    return 0;
  }
  sShadow = t.depth;
  sShadowFrame = aurora::gfx::current_frame();
  return 1;
}

extern "C" int portRoomLightPeraBegin(void) {
  if (sShadowOpen || sPeraOpen || sSceneFrame != aurora::gfx::current_frame()) {
    return 0;
  }
  sPeraOpen = true;
  return 1;
}

extern "C" int portRoomLightPeraEnd(void) {
  if (!sPeraOpen) {
    return 0;
  }
  sPeraOpen = false;
  aurora::gfx::ResolvedTargets t;
  if (!aurora::gfx::resolve_pass({.color = false, .depth = true, .normal = false}, t) || !t.depth) {
    sPera = nullptr;
    return 0;
  }
  sPera = t.depth;
  sPeraFrame = aurora::gfx::current_frame();
  return 1;
}

extern "C" int portRoomLightCompose(const PortRoomLight* in) {
  if (in == nullptr || !ensureDrawType()) {
    return 0;
  }
  AuroraSceneView view;
  if (!aurora_scene_view(&view) || view.viewport[2] < 1.f || view.viewport[3] < 1.f) {
    return 0;
  }
  Uniforms u{};
  if (!invert4(view.proj, u.invProj)) {
    return 0;
  }
  if (sSceneFrame != aurora::gfx::current_frame() || !sScene.color || !sScene.depth) {
    return 0;
  }
  const aurora::gfx::ResolvedTargets& targets = sScene;
  const bool shadow = in->shadow && sShadow && sShadowFrame == aurora::gfx::current_frame();
  std::memcpy(u.toShadow, in->toShadow, sizeof(u.toShadow));
  std::memcpy(u.viewport, view.viewport, sizeof(u.viewport));
  u.target[0] = float(targets.width);
  u.target[1] = float(targets.height);
  u.target[2] = view.depthRange[0];
  u.target[3] = view.depthRange[1];
  u.sunView[0] = in->sunView[0];
  u.sunView[1] = in->sunView[1];
  u.sunView[2] = in->sunView[2];
  u.sunView[3] = shadow ? 1.f : 0.f;
  for (int k = 0; k < 3; k++) {
    u.amb[k] = in->amb[k];
    u.sun[k] = in->sun[k];
    u.specP[k] = in->specColour[k] * in->spec;
  }
  u.amb[3] = std::clamp(in->darkness, 0.f, 1.f);
  u.sun[3] = float(std::clamp(in->taps, 1, 16));
  std::memcpy(u.shadowF, in->shadowFade, sizeof(u.shadowF));
  u.ssaoP[0] = std::max(in->ssao[0], 0.f);
  u.ssaoP[1] = in->ssao[1];
  u.ssaoP[2] = std::max(in->ssao[2], 0.f);
  u.ssaoP[3] = in->ssaoMode == 2 ? 2.f : in->ssaoMode == 1 ? 1.f : 0.f;
  u.ssaoS[0] = in->ssaoUnits > 0.f ? 1.f / in->ssaoUnits : 1.f;
  u.ssaoS[1] = std::max(view.viewport[3], 1.f) / 900.f;
  u.shadowP[0] = in->depthBias;
  u.shadowP[1] = in->texel;
  u.shadowP[2] = in->softness;
  u.shadowP[3] = in->paperOffset != 0.f ? in->paperOffset : 1.f;
  // the map: the view's own rectangle (its top-left part at a smaller scale), in the snapshot's texels
  const float ms = std::clamp(in->mapScale, 0.125f, 1.f);
  u.mapRect[0] = std::floor(view.viewport[0]);
  u.mapRect[1] = std::floor(view.viewport[1]);
  u.mapRect[2] = std::max(1.f, std::floor(view.viewport[2] * ms));
  u.mapRect[3] = std::max(1.f, std::floor(view.viewport[3] * ms));
  u.specP[3] = in->spec > 0.f ? 1.f : 0.f;
  u.misc[0] = view.reversedZ ? 1.f : 0.f;
  u.misc[1] = std::clamp(in->rim, 0.f, 1.f);
  u.misc[2] = std::clamp(in->rimWidth, 1.f, 6.f);
  static const int debug = [] {
    const char* e = std::getenv("TTYD_RMLIGHT_DEBUG");
    return e != nullptr ? std::atoi(e) : 0;
  }();
  u.misc[3] = float(debug);
  for (int k = 0; k < 3; k++) {
    u.rimC[k] = in->rimColour[k];
  }
  u.rimC[3] = std::clamp(in->glow, 0.f, 2.f);
  u.glowP[0] = std::clamp(in->glowRadius, 1.f, 32.f);
  u.glowP[1] = std::clamp(in->gain, 1.f, 4.f);
  u.hemi[0] = in->upView[0];
  u.hemi[1] = in->upView[1];
  u.hemi[2] = in->upView[2];
  u.hemi[3] = std::clamp(in->hemi, 0.f, 1.f);
  const int nb = std::clamp(in->blobs, 0, PORT_ROOM_BLOBS);
  u.blobN[0] = float(nb);
  u.blobN[1] = std::clamp(in->blobDark, 0.f, 1.f);
  std::memcpy(u.blob, in->blob, sizeof(float) * 4 * size_t(nb));
  std::memcpy(u.blobF, in->blobFade, sizeof(u.blobF));
  {
    const bool paperOn = in->pera > 0 && sPera && sPeraFrame == aurora::gfx::current_frame();
    const int np = paperOn ? std::clamp(in->pera, 0, PORT_ROOM_PERA) : 0;
    u.peraN[0] = float(np);
    u.peraN[1] = std::clamp(in->peraP[0], 0.f, 1.f);
    u.peraN[2] = in->peraP[2];
    u.peraN[3] = in->peraP[3];
    u.peraB[0] = std::max(in->peraB[0], 0.f);
    u.peraB[1] = in->peraB[1];
    u.peraB[2] = in->peraB[2];
    u.peraB[3] = in->peraP[1];
    for (int i = 0; i < np; i++) {
      std::memcpy(u.peraTo[i], in->peraTo[i], sizeof(u.peraTo[i]));
      u.peraRect[i][0] = std::floor(view.viewport[0] + in->peraTile[i][0] * view.viewport[2]);
      u.peraRect[i][1] = std::floor(view.viewport[1] + in->peraTile[i][1] * view.viewport[3]);
      u.peraRect[i][2] = std::max(1.f, std::floor(in->peraTile[i][2] * view.viewport[2]));
      u.peraRect[i][3] = std::max(1.f, std::floor(in->peraTile[i][3] * view.viewport[3]));
      u.peraZ[i][0] = in->peraDepth[i];
      for (int k = 0; k < 3; k++) {
        u.peraZ[i][1 + k] = in->peraLight[k]; // (the light, view space: each map's the same)
      }
    }
  }
  for (int k = 0; k < 3; k++) {
    u.fogC[k] = std::max(in->fogRgb[k], 0.f);
    u.fogUp[k] = in->fogUp[k];
    u.fogEye[k] = in->fogEye[k];
  }
  u.fogC[3] = in->fog ? (in->fogAdd ? 2.f : 1.f) : 0.f;
  u.fogUp[3] = in->fogUp[3];
  u.fogEye[3] = in->fogHeight[3] > 0.5f ? in->fogClip : -1e30f;
  std::memcpy(u.fogD, in->fogDist, sizeof(u.fogD));
  std::memcpy(u.fogH, in->fogHeight, sizeof(u.fogH));
  u.dofA[0] = in->dofNear[0];
  u.dofA[1] = in->dofNear[1];
  u.dofA[2] = in->dofFar[0];
  u.dofA[3] = in->dofFar[1];
  u.dofB[0] = std::clamp(in->dofBlur, 0.f, 64.f);
  u.dofB[1] = in->dof && in->dofBlur > 0.f ? 1.f : 0.f;
  u.dofB[2] = in->dofOnlyFar ? 1.f : 0.f;
  // the far-only box: a unit cube about the eye scaled by farStart x 1.4142, so its faces stand farStart x 0.7071 from
  // the eye, inside the farStart sphere: the pixels in it (left sharp) never blur anyway. (It once took 1.4142 as the
  // half side, which hid the whole 80..100 ramp of bom_00/03/04.) $TTYD_REMAKE_DOFBOX=0: no box
  static const bool dofBox = [] {
    const char* e = std::getenv("TTYD_REMAKE_DOFBOX");
    return e == nullptr || e[0] != '0';
  }();
  u.dofB[3] = in->dofOnlyFar && dofBox ? 1.f : 0.f;
  u.iblSh[0] = std::clamp(in->iblShare, 0.f, 1.f);
  u.iblSh[1] = std::clamp(in->iblShadowK, 0.f, 2.f);
  u.iblSh[2] = std::max(in->iblShadowPow, 1e-4f);
  u.iblSh[3] = std::clamp(in->toOcclusion, 0.f, 1.f); // (an exponent 0 is the remake's 1e-4: the weight 1, 2.3)
  u.sharpP[0] = in->sharpen ? 1.f : 0.f;
  u.sharpP[1] = std::max(in->sharpenLimit, 0.f);
  u.sharpP[2] = in->dofEye ? 1.f : 0.f; // (the depth of field's distances from the fog's eye, fogEye)
  // the depth of field's tap reach: blurSize x 0.35 pixels at full blur (blur 2: about 0.7 pixels out, as the
  // remake's taps land; it was 0.25, half a pixel, and bom_00's far blur showed as none).
  // $TTYD_REMAKE_DOFREACH=0: 0.25 as before. The 8-bit frame's sharpen over the blurred neighbours:
  // $TTYD_REMAKE_DOFSHARPEN=0: over the drawn ones, as before
  static const bool dofReachOff = [] {
    const char* e = std::getenv("TTYD_REMAKE_DOFREACH");
    return e != nullptr && e[0] == '0';
  }();
  static const bool dofSharpOff = [] {
    const char* e = std::getenv("TTYD_REMAKE_DOFSHARPEN");
    return e != nullptr && e[0] == '0';
  }();
  // The remake's taps lie coc x blurSize x 0.5 x a half texel x the offset away on its 1600 x 900 3D target, so a
  // quarter pixel per blurSize there; ours the same share of the 3D view's height ($TTYD_REMAKE_DOFRES=0: 0.35
  // pixels whatever the size, as before)
  static const bool dofResOff = [] {
    const char* e = std::getenv("TTYD_REMAKE_DOFRES");
    return e != nullptr && e[0] == '0';
  }();
  u.dofC[0] = dofReachOff ? 0.25f : dofResOff ? 0.35f : 0.25f * std::max(view.viewport[3], 1.f) / 900.f;
  u.dofC[1] = dofSharpOff ? 0.f : 1.f;
  // (z, w: the occlusion's albedo mix, aoAlbedoMix, and on: PortRoomLight.aoAlbedoMix)
  u.dofC[2] = std::clamp(in->aoAlbedoMix, 0.f, 1.f);
  u.dofC[3] = in->aoAlbedoMix > 0.f ? 1.f : 0.f;
  // the mesh fog's card targets drawn this frame, each with its pair
  const int fogCards = sFogFrame == aurora::gfx::current_frame() ? std::clamp(std::min(in->meshFogOn, sFogCount), 0,
                                                                                PORT_ROOM_FOG_GROUPS)
                                                                 : 0;
  u.mfog[0] = float(fogCards);
  if (fogCards >= PORT_ROOM_FOG_GROUPS) {
    u.peraN[0] = 0.f; // (no free fog group to carry the paper characters' maps: none this frame)
  }
  for (int g = 0; g < PORT_ROOM_FOG_GROUPS; g++) {
    u.mfogK0[g] = std::max(in->meshFog[g][0], 1e-4f);
    u.mfogK1[g] = std::max(in->meshFog[g][1], 1e-3f);
  }
  for (int k = 0; k < 3; k++) {
    u.fogL[k] = std::max(in->fogLinear[k], 0.f);
  }
  // the baked light boost: its target drawn this frame, and a room intensity to lift by
  const bool bakeHere = sBakeFrame == aurora::gfx::current_frame() && sBake.color && sBake.depth;
  const bool boostOn = in->hlBoost && in->hlLift > 0.f && bakeHere;
  const bool visOn = in->bakeVis && in->chain && bakeHere;
  const bool bakeOn = boostOn || visOn;
  u.hlb[0] = boostOn ? 1.f : 0.f;
  u.hlb[3] = visOn ? 1.f + std::clamp(in->bakeMulRatio, 0.f, 1.f) : 0.f;
  u.hlb[1] = std::max(in->hlLift, 0.f);
  u.hlb[2] = std::clamp(in->hlIblShare, 0.f, 1.f);
  // the sun shadow's own share
  for (int k = 0; k < 3; k++) {
    u.sunSh[k] = std::max(in->sunLight[k], 0.f);
    u.sunShA[k] = std::max(in->ambLight[k], 0.f);
  }
  u.sunSh[3] = in->sunShare ? 1.f : 0.f;
  u.sunShA[3] = in->chain ? 1.f : 0.f;
  // caustics
  if (in->caustics) {
    std::memcpy(u.cauRoom, in->causticsRoom, sizeof(u.cauRoom));
    std::memcpy(u.cauQ, in->causticsQ, sizeof(u.cauQ));
    u.cauA[0] = 1.f;
    u.cauA[1] = in->causticsSeaY;
    u.cauA[2] = std::max(in->causticsIntensity, 0.f);
    u.cauA[3] = in->causticsTime;
    for (int k = 0; k < 3; k++) {
      u.cauB[k] = in->causticsDir[k];
    }
    u.cauB[3] = in->causticsLightDist;
    u.cauC[0] = std::max(in->causticsTenthDist, 1e-3f);
    u.cauC[1] = std::max(in->causticsLodMaxDist, 1e-3f);
  }
  // lamps
  {
    const int nl = std::clamp(in->lamps, 0, PORT_ROOM_LAMPS);
    u.lampN[0] = float(nl);
    u.lampN[1] = std::max(in->lampShine, 0.f);
    for (int k = 0; k < 3; k++) {
      u.lampK[k] = std::clamp(in->lampAlbedo[k], 0.f, 8.f);
    }
    std::memcpy(u.lamp, in->lamp, sizeof(float) * 16 * size_t(nl));
  }
  u.shadowN[0] = in->shadowNormal ? 1.f : 0.f;
  u.shadowN[1] = std::max(in->shadowNormalDist, 0.f);
  u.shadowN[2] = in->shadowPaperScale;
  if (in->ssr) {
    std::memcpy(u.proj, view.proj, sizeof(u.proj));
    u.ssrA[0] = 1.f;
    u.ssrA[1] = in->ssrNormalY;
    u.ssrA[2] = std::clamp(in->ssrNormalYAbs, 0.f, 1.f);
    u.ssrA[3] = in->ssrRayZ;
    u.ssrB[0] = std::max(in->ssrLength, 1e-3f);
    u.ssrB[1] = std::max(in->ssrThick, 1e-3f);
    u.ssrB[2] = std::clamp(in->ssrFade, 0.f, 1.f);
    u.ssrB[3] = in->ssrDirect;
    for (int k = 0; k < 2; k++) {
      u.ssrC[k] = std::max(in->ssrStrength[k], 0.f);
      u.ssrD[k] = std::max(in->ssrModelStrength[k], 0.f);
    }
    u.ssrC[2] = std::max(in->ssrStrength[2], 1e-3f);
    u.ssrC[3] = std::max(in->ssrRange, 0.f);
    u.ssrD[2] = std::max(in->ssrModelStrength[2], 1e-3f);
    u.ssrD[3] = in->ssrModel ? std::clamp(in->ssrModelAlpha, 0.f, 1.f) : 0.f;
  }
  // the HDR frame: only with the headroom (its draws' light past the display's white), not in the debug views
  const bool hdr = in->hdr && in->gain > 1.f && debug == 0 && hdrAvailable();
  if (!in->hdr || in->gain <= 1.f || debug != 0) {
    sHdrWhy = !in->hdr ? "not asked (no set)" : debug != 0 ? "a debug view" : "no headroom this frame";
  }
  const bool bloom = hdr && in->bloom && in->bloomBlend > 0.f;
  if (hdr) {
    u.hdrP[0] = std::max(in->exposure, 0.f);
    u.hdrP[1] = std::max(in->bloomBlend, 0.f);
    u.hdrP[2] = std::max(in->bloomCut, 0.f);
    u.hdrP[3] = std::max(in->bloomPower, 0.f);
    u.toneA[0] = std::max(in->tone[0], 1e-3f);
    u.toneA[1] = std::max(in->tone[1], 1e-3f);
    u.toneA[2] = in->tone[2];
    u.toneA[3] = in->tone[3];
    u.toneB[0] = in->tone[4];
    u.toneB[1] = in->tone[5];
    u.toneB[2] = in->tone[6] > 0.f ? in->tone[6] : 1.f;
    u.toneB[3] = bloom ? 1.f : 0.f;
    u.bloomC[0] = in->bloomMask ? 1.f : 0.f;
    u.bloomC[1] = std::max(in->bloomCustomCut, 0.f);
    u.bloomC[2] = std::max(in->bloomCustomPower, 0.f);
    u.bloomQ[0] = float(std::clamp(in->bloomFirst, 0, 1));
    u.bloomQ[1] = in->bloomSoft ? 1.f : 0.f;
    u.bloomQ[2] = in->bloomFast ? 1.f : 0.f;
    u.vig[3] = -1.f;
    if (in->vignette) {
      u.vig[0] = in->vignetteP[0];
      u.vig[1] = std::max(in->vignetteP[1], 1e-3f);
      u.vig[2] = in->vignetteP[2];
      u.vig[3] = in->vignetteP[3] < 0.5f ? 0.f : std::max(in->vignetteP[4], 1e-6f);
      u.vigD[0] = in->vignetteDither;
    }
    if (bloom) {
      u.rimC[3] = 0.f; // (the bloom glows the emissive parts: no gathered glow over it)
    }
  }
  // the remake post chain's block (room_post.cpp): with its own screen fog the light pass lays none
  uint8_t postFlags = 0;
  if (hdr) {
    postFlags = roomPostFill(in, view, u.invProj, targets.width, targets.height, u.post);
    if ((postFlags & kPostFog) != 0) {
      u.fogC[3] = 0.f;
    }
  }
  // ---- (the post chain's check gate, $TTYD_REMAKE_DEFERRED_CHECK: this frame's values for the HDR task's tap)
  uint8_t postCheck = 0;
  if (hdr && roomPostCheckOn()) {
    RoomPostCheckU cu{};
    std::copy(u.invProj, u.invProj + 16, cu.invProj);
    auto cp4 = [](const float* a, float* b) { std::copy(a, a + 4, b); };
    cp4(u.viewport, cu.viewport), cp4(u.target, cu.target), cp4(u.misc, cu.misc), cp4(u.hdrP, cu.hdrP);
    cp4(u.toneA, cu.toneA), cp4(u.toneB, cu.toneB), cp4(u.bloomC, cu.bloomC), cp4(u.bloomQ, cu.bloomQ);
    cp4(u.vig, cu.vig), cp4(u.vigD, cu.vigD);
    std::memcpy(cu.post, u.post.v, sizeof(cu.post));
    postCheck = roomPostCheckNote(cu);
  }
  // ----
  Payload payload{};
  payload.uniforms = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&u), sizeof(u));
  if (payload.uniforms.size == 0) {
    aurora::gfx::take_push_full();
    return 0;
  }
  sSceneFrame = ~0u; // (taken)
  payload.color = targets.color.Get();
  payload.depth = targets.depth.Get();
  payload.normal = targets.normal ? targets.normal.Get() : nullptr;
  payload.shadow = shadow ? sShadow.Get() : nullptr;
  for (int g = 0; g < PORT_ROOM_FOG_GROUPS; g++) {
    payload.fogColor[g] = g < fogCards ? sFog[g].color.Get() : nullptr;
    payload.fogDepth[g] = g < fogCards ? sFog[g].depth.Get() : nullptr;
  }
  payload.bakeColor = bakeOn ? sBake.color.Get() : nullptr;
  payload.bakeDepth = bakeOn ? sBake.depth.Get() : nullptr;
  if (u.peraN[0] > 0.f && fogCards < PORT_ROOM_FOG_GROUPS) {
    payload.fogColor[PORT_ROOM_FOG_GROUPS - 1] = nullptr;
    payload.fogDepth[PORT_ROOM_FOG_GROUPS - 1] = sPera.Get();
  }
  auto addRef = [](const Payload& p) {
    for (WGPUTextureView v : {p.color, p.depth, p.normal, p.shadow, p.bakeColor, p.bakeDepth}) {
      if (v != nullptr) {
        wgpuTextureViewAddRef(v);
      }
    }
    for (int g = 0; g < PORT_ROOM_FOG_GROUPS; g++) {
      for (WGPUTextureView v : {p.fogColor[g], p.fogDepth[g]}) {
        if (v != nullptr) {
          wgpuTextureViewAddRef(v);
        }
      }
    }
  };
  if (hdr) {
    // the light and the bloom into the float targets between the scene's passes, then the tone step over the scene
    HdrPayload hp{};
    hp.light = payload;
    hp.width = uint16_t(std::min(targets.width, 0xFFFFu));
    hp.height = uint16_t(std::min(targets.height, 0xFFFFu));
    hp.bloom = bloom ? 1 : 0;
    const bool evfNoDof = roomEvfBegin(in->exposure); // (event filters: their clock; one hides the DOF)
    hp.dof = u.dofB[1] > 0.5f && !evfNoDof ? 1 : 0;
    hp.bloomFirst = uint8_t(std::clamp(in->bloomFirst, 0, 1));
    hp.post = uint8_t(postFlags | postCheck << 3);
    addRef(hp.light);
    // (the reflection stage's pass first, over the same snapshots: room_refl.cpp)
    roomReflPush(payload.color, payload.depth, payload.normal, targets.width, targets.height);
    if (!aurora::gfx::push_encoder_task(sHdrTask, &hp, sizeof(hp))) {
      releasePayload(hp.light);
    } else {
      CompPayload cp{};
      cp.uniforms = payload.uniforms;
      cp.color = payload.color;
      cp.depth = payload.depth;
      wgpuTextureViewAddRef(cp.color);
      wgpuTextureViewAddRef(cp.depth);
      if (!aurora::gfx::push_custom_draw(sCompType, &cp, sizeof(cp))) {
        wgpuTextureViewRelease(cp.color);
        wgpuTextureViewRelease(cp.depth);
        return 0;
      }
      roomEvfAfterTone(targets.width, targets.height); // (event filters after the tone map)
      if (bloom) {
        sHdrBloomFrame.store(aurora::gfx::current_frame());
      }
      if (u.vig[3] >= 0.f) {
        sHdrVignetteFrame.store(aurora::gfx::current_frame());
      }
      sHdrWhy = "drawn";
      return 1;
    }
    // (the task refused: the 8-bit frame this once)
    sHdrWhy = "its task refused";
  }
  addRef(payload);
  if (!aurora::gfx::push_custom_draw(sDrawType, &payload, sizeof(payload))) {
    releasePayload(payload);
    return 0;
  }
  return 1;
}

// (room_deferred.cpp) the uniform block its light pass reads too
const char* roomLightUniformWgsl() { return kUniformWgsl; }
uint64_t roomLightUniformSize() { return sizeof(Uniforms); }
