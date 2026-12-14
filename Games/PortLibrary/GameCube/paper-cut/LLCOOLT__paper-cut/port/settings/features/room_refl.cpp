// The remake rooms' reflection stage (port/include/port/room_refl.h): the specular image-based light and the
// screen-space reflection's resolve, a full-screen pass of its own into a float target the room light adds to its
// HDR frame (room_light.cpp takes it with roomReflTake). Inputs: the scene's colour, depth and normals (the room
// light's snapshots), the reflectance target the room's surfaces drew (portRoomReflBegin/End: F0, roughness, metal)
// and the room's two environment cubes (the specular one and the metal one, R11G11B10 with their mips). The
// methods are the published ones the header names; every number not from the room's own settings is ours.
// On the deferred path the trace is the remake's own instead (the section at the end: roomSsrRun, over the light
// pass's lit colour), and the light pass resolves it; this file's first trace serves the older path only.
#include <aurora/gfx.hpp>
#include <aurora/scene.h>
#include <dolphin/gx.h>
#include <webgpu/webgpu_cpp.h>

#include <SDL3/SDL_log.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include "port/room_refl.h"
#include "port/worker_pipelines.h"

extern "C" int portRoomLightSceneSize(uint32_t* w, uint32_t* h); // (room_light.cpp: this frame's scene snapshot)
wgpu::TextureView roomDeferredStencil(); // (room_deferred.cpp: its stencil bits this frame, or none)

namespace {

struct Uniforms {
  float invProj[16]; // rows: view (homogeneous) = invProj * (ndc, depth, 1)
  float proj[16];    // rows: clip = proj * view
  float viewport[4]; // left, top, width, height (target pixels)
  float target[4];   // width, height, depth range min, max
  float toRoom[12];  // rows (xyz): the cube's axes = this x view
  float specMul[4];  // rgb; w: the scene depth reversed (1/0)
  float metalMul[4]; // rgb; w: the exposure
  float rot[4];      // the dielectric's H, V, the metal's H, V (radians)
  float albedo[4];   // rgb: the drawn colour to the albedo; w: the draws' headroom
  float up[4];       // the world's up (view space); w: the trace on (1/0)
  float ssrA[4];     // x: edge fill (1/0), y: the up threshold, z: toward its absolute value, w: the depth way's threshold
  float ssrB[4];     // x: the ray's length, y: the thickness, z: the fade's share, w: the mirror gain
  float ssrC[4];     // the strength along the ray: begin, end, distance; w: the colour's range
  float ssrD[4];     // the model reflection's: begin, end, distance; w: its base alpha (0: off)
  float misc[4];     // x: the specular cube's mips, y: the metal's, z: debug
  float blurA[4];    // the trace's blur: the radius's base min, max, its growth with the hit distance, the size max
  float blurB[4];    // x: the blur's sample count, y: remake units to view units, z, w: the trace target's size
  float rayA[4];     // the rays (view units): short, long, side lengths; w: 1 the set's rays (0: ssr_b's length)
  float rayB[4];     // x, y: the short and long thicknesses (view units)
  float specG[4];    // the specular rows' tint by type (Q16)
  float specT[4];    // x, y: the grey share of types 0 and 1
};
static_assert(sizeof(Uniforms) % 16 == 0);

constexpr const char* kShader = R"(
struct U {
  inv_proj: mat4x4f,
  proj: mat4x4f,
  viewport: vec4f,
  tgt: vec4f,
  to_room0: vec4f,
  to_room1: vec4f,
  to_room2: vec4f,
  spec_mul: vec4f,
  metal_mul: vec4f,
  rot: vec4f,
  albedo: vec4f,
  up: vec4f,
  ssr_a: vec4f,
  ssr_b: vec4f,
  ssr_c: vec4f,
  ssr_d: vec4f,
  misc: vec4f,
  blur_a: vec4f,
  blur_b: vec4f,
  ray_a: vec4f,
  ray_b: vec4f,
  spec_g: vec4f,
  spec_t: vec4f,
};
@group(0) @binding(0) var<uniform> u: U;
@group(0) @binding(1) var color_tex: texture_2d<f32>;
@group(0) @binding(2) var depth_tex: texture_2d<f32>;
@group(0) @binding(3) var snap_n: texture_2d<f32>;
@group(0) @binding(4) var mat_col: texture_2d<f32>;
@group(0) @binding(5) var mat_depth: texture_2d<f32>;
@group(0) @binding(6) var specEnvCube: texture_cube<f32>;
@group(0) @binding(7) var metal_cube: texture_cube<f32>;
@group(0) @binding(8) var cube_s: sampler;
@group(0) @binding(9) var src_tex: texture_2d<f32>; // (the trace target: the blurs' source, the resolve's)
@group(0) @binding(10) var rad_tex: texture_2d<f32>; // (the trace's blur radius per texel)
// the deferred path's stencil bits (room_deferred.cpp): its after-reflection pixels (0x08) aren't the trace's source,
// as the remake draws them after the reflection (Q30-4); a ray meets nothing there (a 1 x 1 zero without the path)
@group(0) @binding(11) var st_tex: texture_2d<u32>;
fn ar_at(q: vec2i) -> bool {
  let d = vec2i(textureDimensions(st_tex));
  if (any(d != vec2i(textureDimensions(depth_tex)))) {
    return false;
  }
  return (textureLoad(st_tex, clamp(q, vec2i(0), d - vec2i(1)), 0).r & 8u) != 0u;
}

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

fn to_linear(c: vec3f) -> vec3f {
  let x = max(c, vec3f(0.0));
  let lo = x / 12.92;
  let mid = pow((x + vec3f(0.055)) / 1.055, vec3f(2.4));
  let hi = pow(x, vec3f(2.4));
  return select(select(mid, lo, x <= vec3f(0.04045)), hi, x > vec3f(1.0));
}

fn far_depth(d: f32) -> bool {
  return select(d >= 0.99999, d <= 0.00001, u.spec_mul.w > 0.5);
}

fn view_at(px: vec2f, d: f32) -> vec3f {
  let ndc = vec2f((px.x - u.viewport.x) / u.viewport.z * 2.0 - 1.0,
                  1.0 - (px.y - u.viewport.y) / u.viewport.w * 2.0);
  let z = (d - u.tgt.z) / max(u.tgt.w - u.tgt.z, 1e-6);
  let h = vec4f(ndc, z, 1.0) * u.inv_proj;
  return h.xyz / h.w;
}

fn ign(p: vec2f) -> f32 {
  return fract(52.9829189 * fract(dot(p, vec2f(0.06711056, 0.00583715))));
}

fn screen_of(s: vec3f) -> vec3f {
  let c = vec4f(s, 1.0) * u.proj;
  let nd = c.xy / max(c.w, 1e-5);
  return vec3f(u.viewport.x + (nd.x * 0.5 + 0.5) * u.viewport.z, u.viewport.y + (0.5 - nd.y * 0.5) * u.viewport.w,
               c.w);
}

// a view-space direction into the cube's axes, then the cube's turn: about X by -V, about Y by H, z flipped
fn cube_dir(d: vec3f, h: f32, v: f32) -> vec3f {
  let r = vec3f(dot(u.to_room0.xyz, d), dot(u.to_room1.xyz, d), dot(u.to_room2.xyz, d));
  let cv = cos(-v);
  let sv = sin(-v);
  let y1 = r.y * cv - r.z * sv;
  let z1 = r.y * sv + r.z * cv;
  let ch = cos(h);
  let sh = sin(h);
  return vec3f(r.x * ch + z1 * sh, y1, -(-r.x * sh + z1 * ch));
}

// the lobe's directional albedo for F0 0 (A) and 1 (B): Karis's analytic fit of the split sum's lookup
fn dfg(nv: f32, rough: f32) -> vec2f {
  let c0 = vec4f(-1.0, -0.0275, -0.572, 0.022);
  let c1 = vec4f(1.0, 0.0425, 1.04, -0.04);
  let r = rough * c0 + c1;
  let a004 = min(r.x * r.x, exp2(-9.28 * nv)) * r.x + r.y;
  let ab = vec2f(-1.04, 1.04) * a004 + r.zw;
  return vec2f(ab.y, ab.x + ab.y);
}

// a full-size pixel's surface: whether it reflects here (the target's surface is the scene's), its view point,
// normal and reflectance
struct Surf {
  ok: bool,
  v: vec3f,
  n: vec3f,
  m: vec4f,
};

fn surf_at(p: vec2i) -> Surf {
  var o: Surf;
  o.ok = false;
  o.v = vec3f(0.0);
  o.n = vec3f(0.0, 0.0, 1.0);
  o.m = vec4f(0.0);
  let d = textureLoad(depth_tex, p, 0).r;
  if (far_depth(d)) {
    return o;
  }
  let px = vec2f(p) + vec2f(0.5);
  o.v = view_at(px, d);
  let md = textureLoad(mat_depth, p, 0).r;
  if (far_depth(md) || abs(view_at(px, md).z - o.v.z) > max(5e-4 * abs(o.v.z), 1e-3)) {
    return o;
  }
  let n4 = textureLoad(snap_n, p, 0);
  if (n4.a < 0.5) {
    return o;
  }
  o.n = normalize(n4.xyz * 2.0 - 1.0);
  o.m = textureLoad(mat_col, p, 0);
  o.ok = true;
  return o;
}

fn reflect_of(v: vec3f, n: vec3f) -> vec3f {
  let e = normalize(v);
  return select(reflect(e, n), e, dot(n, -e) <= 0.0);
}

// the surface's trace gates as soft weights: its up component past the threshold (x 20, clamped) and the ray's
// view z (Rz, < 0 away from the eye) below the rayZThreshold t: clamp((t - Rz) / W), W = max(0.3 (1 - 0.9 |t|),
// 0.01), t at least -0.999 and t - W at least -1 (Q21-10)
fn trace_gate(n: vec3f, r: vec3f) -> f32 {
  let ny0 = dot(n, u.up.xyz);
  let ny = mix(ny0, abs(ny0), u.ssr_a.z);
  let t = max(u.ssr_a.w, -0.999);
  let wz = min(max(0.3 * (1.0 - 0.9 * abs(t)), 0.01), t + 1.0);
  return clamp(20.0 * (ny - u.ssr_a.y), 0.0, 1.0) * clamp((t - r.z) / max(wz, 1e-4), 0.0, 1.0);
}

fn blur_radius(rho: f32, d: f32, z: f32) -> f32 {
  return min((u.blur_a.x + rho * (u.blur_a.y - u.blur_a.x) + rho * u.blur_a.z * d) / max(0.02 * z, 1.0), 1.0);
}

struct TraceOut {
  @location(0) c: vec4f,
  @location(1) r: vec4f,
};

// the trace, at the trace target's size (a third of the scene's, each texel the middle of its 3 x 3): the found
// colour (linear, the frame's light, its range and strength applied) and its alpha (the hit x its length and
// screen-edge fades; a miss: 0 with edge fill, else 1 with no colour), and the blur's radius from the roughness,
// the hit distance and the depth (remake units)
@fragment
fn fs_trace(in: VsOut) -> TraceOut {
  var o: TraceOut;
  o.c = vec4f(0.0);
  o.r = vec4f(0.0);
  let lim = vec2i(textureDimensions(depth_tex)) - vec2i(1);
  let p = clamp(vec2i(in.pos.xy) * 3 + vec2i(1), vec2i(0), lim);
  let sf = surf_at(p);
  if (!sf.ok || u.up.w < 0.5) {
    return o;
  }
  let v = sf.v;
  let r = reflect_of(v, sf.n);
  if (trace_gate(sf.n, r) <= 0.0) {
    return o;
  }
  let rho = clamp(sf.m.g, 0.0, 1.0);
  let k = max(u.blur_b.y, 1e-4);
  let z = -v.z / k;
  // the ray's lengths: from the side's (walls) to the floor's with the normal's up component, over N.V
  let ny = abs(dot(sf.n, u.up.xyz));
  let nv = max(dot(sf.n, -normalize(v)), 0.05);
  var lshort = u.ssr_b.x * 0.1;
  var len = u.ssr_b.x;
  if (u.ray_a.w > 0.5) {
    lshort = min(u.ray_a.z + (u.ray_a.x - u.ray_a.z) * ny, u.ray_a.x) / nv;
    len = max(min(u.ray_a.z + (u.ray_a.y - u.ray_a.z) * ny, u.ray_a.y) / nv, lshort);
  }
  let steps = 48;
  let jit = ign(vec2f(p) + vec2f(3.0, 11.0));
  var lo = 0.0;
  var hi = -1.0;
  for (var i = 1; i <= steps; i++) {
    // (the first 16 steps over the short length, the rest over the long one)
    let fi = f32(i) - jit;
    let t = select(lshort + (len - lshort) * (fi - 16.0) / f32(steps - 16), lshort * fi / 16.0, fi <= 16.0);
    let thick = select(u.ray_b.y, u.ray_b.x, t <= lshort) + select((len - lshort) / 32.0, lshort / 16.0, t <= lshort);
    let s = v + r * t;
    let c = vec4f(s, 1.0) * u.proj;
    if (c.w <= 1e-5) {
      break;
    }
    let nd = c.xy / c.w;
    if (abs(nd.x) >= 1.0 || abs(nd.y) >= 1.0) {
      break;
    }
    let sp = screen_of(s).xy;
    let sd = textureLoad(depth_tex, clamp(vec2i(sp), vec2i(0), lim), 0).r;
    if (!far_depth(sd) && !ar_at(vec2i(sp))) {
      let behind = view_at(sp, sd).z - s.z;
      if (behind > 0.0 && behind < select(u.ssr_b.y + 2.0 * len / f32(steps), thick, u.ray_a.w > 0.5)) {
        hi = t;
        break;
      }
    }
    lo = t;
  }
  if (hi < 0.0) {
    if (u.ssr_a.x < 0.5) {
      o.c = vec4f(0.0, 0.0, 0.0, 1.0);
    }
    o.r = vec4f(blur_radius(rho, 0.0, z));
    return o;
  }
  for (var j = 0; j < 5; j++) {
    let t = 0.5 * (lo + hi);
    let s = v + r * t;
    let sp = screen_of(s).xy;
    let sd = textureLoad(depth_tex, clamp(vec2i(sp), vec2i(0), lim), 0).r;
    if (!far_depth(sd) && !ar_at(vec2i(sp)) && view_at(sp, sd).z - s.z > 0.0) {
      hi = t;
    } else {
      lo = t;
    }
  }
  let s = v + r * hi;
  let q = screen_of(s);
  let nd = vec2f((q.x - u.viewport.x) / u.viewport.z * 2.0 - 1.0, (q.y - u.viewport.y) / u.viewport.w * 2.0 - 1.0);
  let hit = textureLoad(color_tex, clamp(vec2i(q.xy), vec2i(0), lim), 0);
  let paper = i32(round(hit.a * 255.0)) == 40;
  let sc = to_linear(hit.rgb) * max(u.albedo.w, 1.0);
  let tl = hi / len;
  let fade = 1.0 - smoothstep(1.0 - max(u.ssr_b.z, 1e-3), 1.0, tl);
  let edge = clamp((1.0 - max(abs(nd.x), abs(nd.y))) / 0.1, 0.0, 1.0);
  var w = fade * edge;
  var strength = mix(u.ssr_c.x, u.ssr_c.y, clamp(hi / u.ssr_c.z, 0.0, 1.0));
  if (u.ssr_d.w > 0.0 && paper) {
    strength = mix(u.ssr_d.x, u.ssr_d.y, clamp(hi / u.ssr_d.z, 0.0, 1.0));
    w *= u.ssr_d.w;
  }
  o.c = vec4f(sc * u.ssr_c.w * strength, w);
  o.r = vec4f(blur_radius(rho, hi / k, z));
  return o;
}

// one of the trace's two separable blurs (dir: (1, 0) across, (0, 1) down): a kernel of n = the radius x the size
// max, a percent of the target's width (down: of 16/9 its height), taps delta = n / count apart, each weighed by a
// smoothstep fall-off and its own radius over the middle's; the colour weighed by its alpha, the alpha averaged
fn blur(p: vec2i, dir: vec2i) -> vec4f {
  let lim = vec2i(textureDimensions(src_tex)) - vec2i(1);
  let rc = max(textureLoad(rad_tex, p, 0).r, 1e-4);
  let sz = rc * u.blur_a.w;
  let span = select(u.blur_b.z, u.blur_b.w * 16.0 / 9.0, dir.y != 0);
  let n = max(sz * span / 100.0, 2.0);
  let delta = max(n / max(u.blur_b.x, 1.0), 1.0);
  let half = n * 0.5 + 0.1;
  var cs = vec3f(0.0);
  var ca = 0.0;
  var ws = 0.0;
  for (var k = -32; k <= 32; k++) {
    let off = f32(k) * delta;
    if (abs(off) > half) {
      continue;
    }
    let q = clamp(p + dir * i32(round(off)), vec2i(0), lim);
    let c = textureLoad(src_tex, q, 0);
    let rn = textureLoad(rad_tex, q, 0).r;
    // (Q21-10: 1 - smoothstep(0, 0.8 n, x), the tap's distance and the kernel's width in traced texels)
    let w = (1.0 - smoothstep(0.0, 0.8 * n, abs(off))) * clamp(rn / rc, 0.0, 1.0);
    cs += c.rgb * c.a * w;
    ca += c.a * w;
    ws += w;
  }
  return vec4f(cs / max(ca, 1e-5), ca / max(ws, 1e-5));
}

@fragment
fn fs_blur_h(in: VsOut) -> @location(0) vec4f {
  return blur(vec2i(in.pos.xy), vec2i(1, 0));
}

@fragment
fn fs_blur_v(in: VsOut) -> @location(0) vec4f {
  return blur(vec2i(in.pos.xy), vec2i(0, 1));
}

// the resolve at the scene's size: the cube's specular light (split sum) and the blurred trace over it by its weight
// (its alpha x the surface's gates), the direct mirror gain; the trace target drawn up bilinearly
@fragment
fn fs_main(in: VsOut) -> @location(0) vec4f {
  let p = vec2i(in.pos.xy);
  let sf = surf_at(p);
  if (u.misc.z > 4.5 && u.misc.z < 5.5) {
    // ($TTYD_RMREFL_DEBUG=5: the raw depths, the scene's (red) and the reflectance target's (green))
    return vec4f(textureLoad(depth_tex, p, 0).r, textureLoad(mat_depth, p, 0).r, 0.0, 1.0);
  }
  if (u.misc.z > 3.5 && u.misc.z < 4.5) {
    // ($TTYD_RMREFL_DEBUG=4: why a pixel takes no reflection: red no reflectance drawn, green its depth not the
    // scene's, blue no normal; white: it does)
    let d = textureLoad(depth_tex, p, 0).r;
    let md = textureLoad(mat_depth, p, 0).r;
    let px = vec2f(p) + vec2f(0.5);
    let vz = view_at(px, d).z;
    let off = !far_depth(md) && abs(view_at(px, md).z - vz) > max(5e-4 * abs(vz), 1e-3);
    if (sf.ok) {
      return vec4f(1.0, 1.0, 1.0, 1.0);
    }
    // (green: the relative depth gap, log10 from 1e-5 (0) to 1 (1))
    let gap = abs(view_at(px, md).z - vz) / max(abs(vz), 1e-6);
    return vec4f(select(0.0, 1.0, far_depth(md)), select(0.0, clamp((log2(max(gap, 1e-9)) / 3.3219 + 5.0) / 5.0, 0.004, 1.0), off),
                 select(0.0, 1.0, textureLoad(snap_n, p, 0).a < 0.5), 1.0);
  }
  if (!sf.ok) {
    return vec4f(0.0, 0.0, 0.0, 1.0);
  }
  let v = sf.v;
  let n = sf.n;
  let m = sf.m;
  let f0 = m.r;
  let rough = clamp(m.g, 0.0, 1.0);
  let metal = select(0.0, 1.0, m.b > 0.5);
  // the specular row (Q16, Q20a; the target's alpha: 128 + 64 tinted + 16 x (type mod 4) + 15 x e72): its tint by
  // type, its grey share (types 0 and 1), its tint by the albedo (e72); white-forced rows take none of them
  let code = u32(round(m.a * 255.0));
  let row_on = code >= 128u;
  let tinted = row_on && (code & 64u) != 0u;
  let rtype = (code >> 4u) & 3u;
  let e72 = select(0.0, f32(code & 15u) / 15.0, row_on);
  let g_tint = select(1.0, u.spec_g[rtype], tinted);
  let gray = select(0.0, select(0.0, u.spec_t[rtype], rtype < 2u), tinted);
  let col = textureLoad(color_tex, p, 0);
  let alb = to_linear(clamp(col.rgb * u.albedo.rgb, vec3f(0.0), vec3f(1.0)));
  let f0c = f0 * mix(vec3f(1.0), alb, metal);
  let e = normalize(v);
  let nv = max(dot(n, -e), 1e-4);
  let r = reflect_of(v, n);
  // the lobe's dominant direction (toward the normal as the roughness grows)
  let r2 = rough * rough;
  let dom = normalize(n + (r - n) * (1.0 - r2) * (sqrt(1.0 - r2) + r2));
  let h = mix(u.rot.x, u.rot.z, metal);
  let vr = mix(u.rot.y, u.rot.w, metal);
  let cd = cube_dir(dom, h, vr);
  var ibl: vec3f;
  if (metal > 0.5) {
    ibl = textureSampleLevel(metal_cube, cube_s, cd, min(5.0 * rough, u.misc.y)).rgb * u.metal_mul.rgb;
  } else {
    ibl = textureSampleLevel(specEnvCube, cube_s, cd, min(5.0 * rough, u.misc.x)).rgb * u.spec_mul.rgb;
  }
  ibl *= u.metal_mul.w; // (the scene's light to the frame's: the exposure)
  // L = C x Env x g x mix(1, albedo, e72), then L + t (0.33 sum L - L) (Q16)
  ibl *= g_tint * mix(vec3f(1.0), alb, e72);
  ibl += gray * (vec3f(0.33 * (ibl.r + ibl.g + ibl.b)) - ibl);
  let ab = dfg(nv, rough);
  let f90 = mix(clamp(16.5 * (f0c.r + f0c.g + f0c.b), 0.0, 1.0), 1.0, metal);
  let em = f90 * (vec3f(ab.x) + f0c * (ab.y - ab.x));
  let ms = vec3f(1.0) + f0c * (1.0 / max(ab.y, 1e-3) - 1.0);
  var spec = em * ms * ibl;
  if (u.up.w > 0.5) {
    let uv = (vec2f(p) + vec2f(0.5)) / u.tgt.xy;
    let t = textureSampleLevel(src_tex, cube_s, uv, 0.0);
    let w = clamp(t.a, 0.0, 1.0) * trace_gate(n, r);
    let dr = u.ssr_b.w;
    if (dr > 0.0) {
      spec = (1.0 - w) * em * ms * ibl + w * ((1.0 - dr) * em * ms * t.rgb + dr * f90 * t.rgb);
    } else {
      spec = em * ms * ((1.0 - w) * ibl + w * t.rgb);
    }
  }
  if (u.misc.z > 0.5 && u.misc.z < 1.5) {
    return vec4f(m.rgb, 1.0); // ($TTYD_RMREFL_DEBUG=1: the reflectance target)
  }
  if (u.misc.z > 1.5 && u.misc.z < 2.5) {
    // ($TTYD_RMREFL_DEBUG=2: the specular cube's sharpest level at the surface's normal, x 0.5)
    return vec4f(textureSampleLevel(specEnvCube, cube_s, cube_dir(n, u.rot.x, u.rot.y), 0.0).rgb * 0.5, 1.0);
  }
  if (u.misc.z > 2.5 && u.misc.z < 3.5) {
    return vec4f(max(spec, vec3f(0.0)) * 8.0, 1.0); // ($TTYD_RMREFL_DEBUG=3: the reflection x 8)
  }
  return vec4f(max(spec, vec3f(0.0)), 1.0);
}
)";

constexpr wgpu::TextureFormat kOutFormat = wgpu::TextureFormat::RGBA16Float;

const aurora::gfx::RenderTargetLayout& outLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524C2D5245464C31ull; // (ours: no Aurora layout has it)
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[0].format = kOutFormat;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}

std::mutex sMutex;
wgpu::BindGroupLayout sLayout;
wgpu::TextureView sNoStencilV; // (the trace's stencil bits without the deferred path: one zero)
wgpu::ShaderModule sModule;
wgpu::Sampler sSampler;

// the passes (pipeline variants): the resolve at the scene's size, the trace into the trace target and its radius,
// the two blurs
enum Variant { kResolve = 0, kTrace, kBlurH, kBlurV, kVariants };
constexpr wgpu::TextureFormat kRadFormat = wgpu::TextureFormat::R16Float;

wgpu::RenderPipeline build(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  // (the lock for the layout, module and sampler made once; the pipeline itself is built after it, unlocked: built
  // under it, a compile thread held every reader of the cubes, the game thread's portRoomReflCubeName 0.3 s of tik_07's
  // cover, 12-05)
  std::unique_lock lock{sMutex};
  if (!sLayout) {
    wgpu::BindGroupLayoutEntry e[12] = {};
    e[0] = {.binding = 0,
            .visibility = wgpu::ShaderStage::Fragment,
            .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(Uniforms)}};
    for (uint32_t b = 1; b <= 10; b++) {
      if (b == 6 || b == 7 || b == 8) {
        continue;
      }
      e[b] = {.binding = b,
              .visibility = wgpu::ShaderStage::Fragment,
              .texture = {.sampleType = b == 9 ? wgpu::TextureSampleType::Float
                                               : wgpu::TextureSampleType::UnfilterableFloat,
                          .viewDimension = wgpu::TextureViewDimension::e2D}};
    }
    for (uint32_t b = 6; b <= 7; b++) {
      e[b] = {.binding = b,
              .visibility = wgpu::ShaderStage::Fragment,
              .texture = {.sampleType = wgpu::TextureSampleType::Float,
                          .viewDimension = wgpu::TextureViewDimension::Cube}};
    }
    e[8] = {.binding = 8,
            .visibility = wgpu::ShaderStage::Fragment,
            .sampler = {.type = wgpu::SamplerBindingType::Filtering}};
    e[11] = {.binding = 11,
             .visibility = wgpu::ShaderStage::Fragment,
             .texture = {.sampleType = wgpu::TextureSampleType::Uint,
                         .viewDimension = wgpu::TextureViewDimension::e2D}};
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Room reflection layout", .entryCount = 12, .entries = e};
    sLayout = dev.CreateBindGroupLayout(&ld);
    const wgpu::TextureDescriptor zd{.label = "Room reflection stencil (none)",
                                     .usage = wgpu::TextureUsage::TextureBinding,
                                     .size = {1, 1, 1},
                                     .format = wgpu::TextureFormat::R8Uint};
    sNoStencilV = dev.CreateTexture(&zd).CreateView();
    wgpu::ShaderSourceWGSL source{};
    source.code = kShader;
    const wgpu::ShaderModuleDescriptor md{.nextInChain = &source, .label = "Room reflection"};
    sModule = dev.CreateShaderModule(&md);
    const wgpu::SamplerDescriptor sd{
        .label = "Room reflection cubes",
        .addressModeU = wgpu::AddressMode::ClampToEdge,
        .addressModeV = wgpu::AddressMode::ClampToEdge,
        .addressModeW = wgpu::AddressMode::ClampToEdge,
        .magFilter = wgpu::FilterMode::Linear,
        .minFilter = wgpu::FilterMode::Linear,
        .mipmapFilter = wgpu::MipmapFilterMode::Linear,
    };
    sSampler = dev.CreateSampler(&sd);
  }
  static const char* const kEntry[kVariants] = {"fs_main", "fs_trace", "fs_blur_h", "fs_blur_v"};
  if (variant < 0 || variant >= kVariants) {
    return {};
  }
  const wgpu::ShaderModule module = sModule;
  const wgpu::BindGroupLayout bgl = sLayout;
  lock.unlock();
  wgpu::ColorTargetState targets[2] = {{.format = kOutFormat}, {.format = kRadFormat}};
  const wgpu::FragmentState fragment{.module = module,
                                     .entryPoint = kEntry[variant],
                                     .targetCount = variant == kTrace ? 2u : 1u,
                                     .targets = targets};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &bgl};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Room reflection",
      .layout = pl,
      .vertex = {.module = module, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sCache{"room_refl", build};

// the cubes: the CPU's texels until the render worker uploads them (a new name drops the old texture)
struct Cube {
  std::string name;
  int size = 0, mips = 0;
  std::vector<uint32_t> texels;
  bool dirty = false;
  wgpu::Texture tex;
  wgpu::TextureView view;
};
Cube sCube[2];
// the cubes' names on their own lock (portRoomReflCubeName, the game thread's each frame): never behind an upload
std::mutex sNameMutex;
std::string sCubeName[2];

// this frame's values (main thread) and the pass's state
PortRoomRefl sSet{};
uint32_t sSetFrame = ~0u;
aurora::gfx::ResolvedTargets sMat;
uint32_t sMatFrame = ~0u;
bool sMatOpen = false;
aurora::gfx::EncoderTaskId sTask = aurora::gfx::InvalidEncoderTask;
bool sUnsupported = false;

// (render worker) the output target and whether this frame's task drew it
wgpu::Texture sOut;
wgpu::TextureView sOutV;
uint32_t sOutW = 0, sOutH = 0;
std::atomic<bool> sDrawn{false};
bool sTraceFresh = false; // (render worker) the trace drawn since the deferred path took it
wgpu::Texture sBlackCube;
wgpu::TextureView sBlackCubeV;
// (render worker) the trace targets at a third of the scene's size: the trace and its blur's ping-pong, the radius;
// and a 1x1 stand-in for the pass's unused inputs
wgpu::Texture sTr[2], sRad, sNone;
wgpu::TextureView sTrV[2], sRadV, sNoneV;
uint32_t sTrW = 0, sTrH = 0;

struct TaskPayload {
  aurora::gfx::Range uniforms;
  WGPUTextureView color, depth, normal, matColor, matDepth; // referenced; released by the task
  uint16_t width, height;
};
static_assert(sizeof(TaskPayload) <= aurora::gfx::InlineDrawPayloadSize);

void release(const TaskPayload& p) {
  for (WGPUTextureView v : {p.color, p.depth, p.normal, p.matColor, p.matDepth}) {
    if (v != nullptr) {
      wgpuTextureViewRelease(v);
    }
  }
}

// (render worker) a cube's texture made from its texels when they changed
void upload(const wgpu::Device& dev, const wgpu::Queue& q, Cube& c) {
  std::lock_guard lock{sMutex};
  if (!c.dirty) {
    return;
  }
  c.dirty = false;
  c.tex = {};
  c.view = {};
  if (c.texels.empty() || c.size <= 0 || c.mips <= 0) {
    return;
  }
  wgpu::TextureDescriptor td{
      .label = "Room reflection cube",
      .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
      .size = {uint32_t(c.size), uint32_t(c.size), 6},
      .format = wgpu::TextureFormat::RG11B10Ufloat,
      .mipLevelCount = uint32_t(c.mips),
  };
  wgpu::TextureBindingViewDimension cubeHint{};
  wpipe::cubeHintFor(dev, td, cubeHint);
  c.tex = dev.CreateTexture(&td);
  if (!c.tex) {
    return;
  }
  size_t at = 0;
  for (uint32_t f = 0; f < 6; f++) {
    for (int m = 0; m < c.mips; m++) {
      const uint32_t s = std::max(1, c.size >> m);
      const size_t n = size_t(s) * s;
      if (at + n > c.texels.size()) {
        c.tex = {};
        return;
      }
      const wgpu::TexelCopyTextureInfo dst{.texture = c.tex, .mipLevel = uint32_t(m), .origin = {0, 0, f}};
      const wgpu::TexelCopyBufferLayout layout{.bytesPerRow = s * 4, .rowsPerImage = s};
      const wgpu::Extent3D ext{s, s, 1};
      q.WriteTexture(&dst, c.texels.data() + at, n * 4, &layout, &ext);
      at += n;
    }
  }
  const wgpu::TextureViewDescriptor vd{.dimension = wgpu::TextureViewDimension::Cube,
                                       .mipLevelCount = uint32_t(c.mips),
                                       .arrayLayerCount = 6};
  c.view = c.tex.CreateView(&vd);
}

void task(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const void* data, size_t size,
          void*) {
  if (size != sizeof(TaskPayload)) {
    return;
  }
  TaskPayload tp;
  std::memcpy(&tp, data, sizeof(tp));
  aurora::gfx::DrawContext dc{};
  dc.layout = outLayout();
  const auto pipeline = sCache.get(dc);
  if (pipeline && tp.color != nullptr && tp.depth != nullptr && tp.normal != nullptr && tp.matColor != nullptr &&
      tp.matDepth != nullptr) {
    for (Cube& c : sCube) {
      upload(ctx.device, ctx.queue, c);
    }
    if (!sBlackCube) {
      wgpu::TextureDescriptor td{
          .label = "Room reflection no cube",
          .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
          .size = {1, 1, 6},
          .format = wgpu::TextureFormat::RG11B10Ufloat,
      };
      wgpu::TextureBindingViewDimension cubeHint{};
      wpipe::cubeHintFor(ctx.device, td, cubeHint);
      sBlackCube = ctx.device.CreateTexture(&td);
      const uint32_t zero[6] = {};
      const wgpu::TexelCopyTextureInfo dst{.texture = sBlackCube};
      const wgpu::TexelCopyBufferLayout layout{.bytesPerRow = 4, .rowsPerImage = 1};
      const wgpu::Extent3D ext{1, 1, 6};
      ctx.queue.WriteTexture(&dst, zero, sizeof(zero), &layout, &ext);
      const wgpu::TextureViewDescriptor vd{.dimension = wgpu::TextureViewDimension::Cube, .arrayLayerCount = 6};
      sBlackCubeV = sBlackCube.CreateView(&vd);
    }
    if (sOutW != tp.width || sOutH != tp.height || !sOutV) {
      const wgpu::TextureDescriptor td{
          .label = "Room reflection",
          .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
          .size = {tp.width, tp.height, 1},
          .format = kOutFormat,
      };
      sOut = ctx.device.CreateTexture(&td);
      sOutV = sOut ? sOut.CreateView() : wgpu::TextureView{};
      sOutW = tp.width;
      sOutH = tp.height;
    }
    wgpu::TextureView sc, mc;
    wgpu::Sampler smp;
    {
      std::lock_guard lock{sMutex};
      sc = sCube[0].view ? sCube[0].view : sBlackCubeV;
      mc = sCube[1].view ? sCube[1].view : sc;
      smp = sSampler;
    }
    const uint32_t tw = (uint32_t(tp.width) + 2) / 3, th = (uint32_t(tp.height) + 2) / 3;
    if (sTrW != tw || sTrH != th || !sTrV[0]) {
      auto make = [&](wgpu::Texture& t, wgpu::TextureView& v, wgpu::TextureFormat f, const char* label) {
        const wgpu::TextureDescriptor td{
            .label = label,
            .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
            .size = {tw, th, 1},
            .format = f,
        };
        t = ctx.device.CreateTexture(&td);
        v = t ? t.CreateView() : wgpu::TextureView{};
      };
      make(sTr[0], sTrV[0], kOutFormat, "Room reflection trace");
      make(sTr[1], sTrV[1], kOutFormat, "Room reflection trace blur");
      make(sRad, sRadV, kRadFormat, "Room reflection trace radius");
      sTrW = tw;
      sTrH = th;
    }
    if (!sNone) {
      const wgpu::TextureDescriptor td{
          .label = "Room reflection none",
          .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
          .size = {1, 1, 1},
          .format = wgpu::TextureFormat::RGBA8Unorm,
      };
      sNone = ctx.device.CreateTexture(&td);
      const uint32_t zero = 0;
      const wgpu::TexelCopyTextureInfo dst{.texture = sNone};
      const wgpu::TexelCopyBufferLayout layout{.bytesPerRow = 4, .rowsPerImage = 1};
      const wgpu::Extent3D ext{1, 1, 1};
      ctx.queue.WriteTexture(&dst, &zero, 4, &layout, &ext);
      sNoneV = sNone.CreateView();
    }
    wgpu::RenderPipeline pl[kVariants];
    bool ready = sOutV && smp && sTrV[0] && sTrV[1] && sRadV;
    for (int v = 0; v < kVariants && ready; v++) {
      pl[v] = sCache.get(dc, v);
      ready = bool(pl[v]);
    }
    if (ready) {
      wgpu::BindGroupLayout layout;
      {
        std::lock_guard lock{sMutex};
        layout = sLayout;
      }
      wgpu::TextureView st = roomDeferredStencil();
      if (!st) {
        std::lock_guard lock{sMutex};
        st = sNoStencilV;
      }
      auto group = [&](const wgpu::TextureView& src, const wgpu::TextureView& rad) {
        const wgpu::BindGroupEntry entries[12] = {
            {.binding = 0, .buffer = ctx.uniformBuffer, .offset = tp.uniforms.offset, .size = sizeof(Uniforms)},
            {.binding = 1, .textureView = wgpu::TextureView(tp.color)},
            {.binding = 2, .textureView = wgpu::TextureView(tp.depth)},
            {.binding = 3, .textureView = wgpu::TextureView(tp.normal)},
            {.binding = 4, .textureView = wgpu::TextureView(tp.matColor)},
            {.binding = 5, .textureView = wgpu::TextureView(tp.matDepth)},
            {.binding = 6, .textureView = sc},
            {.binding = 7, .textureView = mc},
            {.binding = 8, .sampler = smp},
            {.binding = 9, .textureView = src},
            {.binding = 10, .textureView = rad},
            {.binding = 11, .textureView = st},
        };
        const wgpu::BindGroupDescriptor bd{.layout = layout, .entryCount = 12, .entries = entries};
        return ctx.device.CreateBindGroup(&bd);
      };
      auto pass = [&](const wgpu::RenderPipeline& p, const wgpu::BindGroup& g, const wgpu::TextureView& t0,
                      const wgpu::TextureView* t1, const char* label) {
        wgpu::RenderPassColorAttachment att[2] = {
            {.view = t0, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}},
            {.view = t1 != nullptr ? *t1 : wgpu::TextureView{},
             .loadOp = wgpu::LoadOp::Clear,
             .storeOp = wgpu::StoreOp::Store,
             .clearValue = {0, 0, 0, 0}},
        };
        const wgpu::RenderPassDescriptor rp{
            .label = label, .colorAttachmentCount = t1 != nullptr ? 2u : 1u, .colorAttachments = att};
        const wgpu::RenderPassEncoder enc = cmd.BeginRenderPass(&rp);
        enc.SetPipeline(p);
        enc.SetBindGroup(0, g, 0, nullptr);
        enc.Draw(3);
        enc.End();
      };
      // the trace (and its radius), then its blur across into the second target and down back into the first, then
      // the resolve at the scene's size over the blurred trace
      pass(pl[kTrace], group(sNoneV, sNoneV), sTrV[0], &sRadV, "Room reflection trace");
      pass(pl[kBlurH], group(sTrV[0], sRadV), sTrV[1], nullptr, "Room reflection blur");
      pass(pl[kBlurV], group(sTrV[1], sRadV), sTrV[0], nullptr, "Room reflection blur");
      pass(pl[kResolve], group(sTrV[0], sNoneV), sOutV, nullptr, "Room reflection");
      sDrawn.store(true);
      sTraceFresh = true;
    }
  }
  release(tp);
}

bool ensureTask() {
  if (sUnsupported) {
    return false;
  }
  if (sCache.refused()) {
    SDL_Log("room_refl: its pipeline was refused: off for this run");
    sUnsupported = true;
    return false;
  }
  if (sTask == aurora::gfx::InvalidEncoderTask) {
    sTask = aurora::gfx::register_encoder_task_type({.label = "Room reflection", .callback = task});
    if (sTask == aurora::gfx::InvalidEncoderTask) {
      sUnsupported = true;
      return false;
    }
  }
  aurora::gfx::DrawContext c{};
  c.layout = outLayout();
  bool all = true;
  for (int v = 0; v < kVariants; v++) {
    all = bool(sCache.get(c, v)) && all;
  }
  return all;
}

} // namespace

extern "C" int portRoomReflBegin(void) {
  if (sMatFrame != aurora::gfx::current_frame()) {
    sMat = {};
  }
  uint32_t w = 0, h = 0;
  if (sMatOpen || aurora::gfx::is_offscreen() || !portRoomLightSceneSize(&w, &h)) {
    return 0;
  }
  AuroraSceneView view;
  if (!aurora_scene_view(&view) || view.viewport[2] < 1.f || view.viewport[3] < 1.f) {
    return 0;
  }
  if (!aurora::gfx::create_pass(w, h)) {
    return 0;
  }
  sMatOpen = true;
  GXSetViewportRender(view.viewport[0], view.viewport[1], view.viewport[2], view.viewport[3], view.depthRange[0],
                      view.depthRange[1]);
  GXSetScissorRender(0, 0, w, h);
  return 1;
}

extern "C" int portRoomReflEnd(void) {
  if (!sMatOpen) {
    return 0;
  }
  sMatOpen = false;
  sMat = {};
  if (!aurora::gfx::resolve_pass({.color = true, .depth = true, .normal = false}, sMat) || !sMat.color ||
      !sMat.depth) {
    sMat = {};
    return 0;
  }
  sMatFrame = aurora::gfx::current_frame();
  return 1;
}

extern "C" void portRoomReflCube(int which, const char* name, int size, int mips, const uint32_t* texels) {
  if (which < 0 || which > 1) {
    return;
  }
  {
    std::lock_guard nameLock{sNameMutex};
    sCubeName[which] = name != nullptr && texels != nullptr ? name : "";
  }
  std::lock_guard lock{sMutex};
  Cube& c = sCube[which];
  c.name = name != nullptr && texels != nullptr ? name : "";
  c.size = size;
  c.mips = mips;
  c.texels.clear();
  if (texels != nullptr && size > 0 && mips > 0) {
    size_t n = 0;
    for (int m = 0; m < mips; m++) {
      const size_t s = size_t(std::max(1, size >> m));
      n += s * s;
    }
    c.texels.assign(texels, texels + 6 * n);
  }
  c.dirty = true;
}

extern "C" const char* portRoomReflCubeName(int which) {
  if (which < 0 || which > 1) {
    return "";
  }
  std::lock_guard lock{sNameMutex};
  static std::string held[2];
  held[which] = sCubeName[which];
  return held[which].c_str();
}

extern "C" void portRoomReflSet(const PortRoomRefl* r) {
  if (r == nullptr) {
    return;
  }
  sSet = *r;
  sSetFrame = aurora::gfx::current_frame();
}

namespace {
void ssrPush(uint32_t w, uint32_t h); // (the deferred path's trace: its values for this frame, below)
}

// (room_light.cpp, main thread: its HDR frame about to be pushed) this frame's pass pushed ahead of it, over the
// room light's snapshots; false: none this frame
bool roomReflPush(WGPUTextureView color, WGPUTextureView depth, WGPUTextureView normal, uint32_t w, uint32_t h) {
  ssrPush(w, h);
  const uint32_t frame = aurora::gfx::current_frame();
  if (sSetFrame != frame || !sSet.on || sMatFrame != frame || !sMat.color || !sMat.depth || color == nullptr ||
      depth == nullptr || normal == nullptr || !ensureTask()) {
    return false;
  }
  AuroraSceneView view;
  if (!aurora_scene_view(&view) || view.viewport[2] < 1.f || view.viewport[3] < 1.f) {
    return false;
  }
  Uniforms u{};
  // (the inverse projection: the same cofactor inverse room_light.cpp makes; Gauss-Jordan here)
  {
    double a[4][8];
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        a[i][j] = view.proj[i * 4 + j];
        a[i][4 + j] = i == j ? 1.0 : 0.0;
      }
    }
    for (int c = 0; c < 4; c++) {
      int piv = c;
      for (int r = c + 1; r < 4; r++) {
        if (std::fabs(a[r][c]) > std::fabs(a[piv][c])) {
          piv = r;
        }
      }
      if (std::fabs(a[piv][c]) < 1e-20) {
        return false;
      }
      for (int j = 0; j < 8; j++) {
        std::swap(a[c][j], a[piv][j]);
      }
      const double inv = 1.0 / a[c][c];
      for (int j = 0; j < 8; j++) {
        a[c][j] *= inv;
      }
      for (int r = 0; r < 4; r++) {
        if (r != c) {
          const double f = a[r][c];
          for (int j = 0; j < 8; j++) {
            a[r][j] -= f * a[c][j];
          }
        }
      }
    }
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        u.invProj[i * 4 + j] = float(a[i][4 + j]);
      }
    }
  }
  std::memcpy(u.proj, view.proj, sizeof(u.proj));
  std::memcpy(u.viewport, view.viewport, sizeof(u.viewport));
  u.target[0] = float(w);
  u.target[1] = float(h);
  u.target[2] = view.depthRange[0];
  u.target[3] = view.depthRange[1];
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      u.toRoom[i * 4 + j] = sSet.viewToRoom[i * 3 + j];
    }
  }
  constexpr float kDeg = 3.14159265f / 180.f;
  for (int k = 0; k < 3; k++) {
    u.specMul[k] = std::max(sSet.specMul[k], 0.f);
    u.metalMul[k] = std::max(sSet.metalMul[k], 0.f);
    u.albedo[k] = std::clamp(sSet.albedo[k], 0.f, 8.f);
    u.up[k] = sSet.upView[k];
  }
  u.specMul[3] = view.reversedZ ? 1.f : 0.f;
  u.metalMul[3] = std::max(sSet.exposure, 0.f);
  u.rot[0] = sSet.rotH * kDeg;
  u.rot[1] = sSet.rotV * kDeg;
  u.rot[2] = sSet.rotHMetal * kDeg;
  u.rot[3] = sSet.rotVMetal * kDeg;
  u.albedo[3] = std::max(sSet.gain, 1.f);
  u.up[3] = sSet.ssr ? 1.f : 0.f;
  u.ssrA[0] = sSet.ssrEdgeFill ? 1.f : 0.f;
  u.ssrA[1] = sSet.ssrNormalY;
  u.ssrA[2] = std::clamp(sSet.ssrNormalYAbs, 0.f, 1.f);
  u.ssrA[3] = sSet.ssrRayZ;
  u.ssrB[0] = std::max(sSet.ssrLength, 1e-3f);
  u.ssrB[1] = std::max(sSet.ssrThick, 1e-3f);
  u.ssrB[2] = std::clamp(sSet.ssrFade, 0.f, 1.f);
  u.ssrB[3] = sSet.ssrDirect;
  for (int k = 0; k < 2; k++) {
    u.ssrC[k] = std::max(sSet.ssrStrength[k], 0.f);
    u.ssrD[k] = std::max(sSet.ssrModelStrength[k], 0.f);
  }
  u.ssrC[2] = std::max(sSet.ssrStrength[2], 1e-3f);
  u.ssrC[3] = std::max(sSet.ssrRange, 0.f);
  u.ssrD[2] = std::max(sSet.ssrModelStrength[2], 1e-3f);
  u.ssrD[3] = sSet.ssrModel ? std::clamp(sSet.ssrModelAlpha, 0.f, 1.f) : 0.f;
  {
    std::lock_guard lock{sMutex};
    u.misc[0] = float(std::max(sCube[0].mips - 1, 0));
    u.misc[1] = float(std::max((sCube[1].texels.empty() ? sCube[0] : sCube[1]).mips - 1, 0));
  }
  static const int debug = [] {
    const char* e = std::getenv("TTYD_RMREFL_DEBUG");
    return e != nullptr ? std::atoi(e) : 0;
  }();
  u.misc[2] = float(debug);
  for (int k = 0; k < 4; k++) {
    u.blurA[k] = std::max(sSet.blur[k], 0.f);
  }
  u.blurB[0] = std::max(sSet.blur[4], 1.f);
  u.blurB[1] = std::max(sSet.roomScale, 1e-4f);
  u.blurB[2] = float((w + 2) / 3);
  u.blurB[3] = float((h + 2) / 3);
  for (int k = 0; k < 3; k++) {
    u.rayA[k] = std::max(sSet.ray[k], 0.01f) * u.blurB[1];
  }
  u.rayA[3] = sSet.ray[1] > 0.f ? 1.f : 0.f;
  u.rayB[0] = std::max(sSet.ray[3], 0.01f) * u.blurB[1];
  u.rayB[1] = std::max(sSet.ray[4], 0.01f) * u.blurB[1];
  for (int k = 0; k < 4; k++) {
    u.specG[k] = std::max(sSet.specGroup[k], 0.f);
  }
  u.specT[0] = std::clamp(sSet.specGray[0], 0.f, 1.f);
  u.specT[1] = std::clamp(sSet.specGray[1], 0.f, 1.f);
  TaskPayload tp{};
  tp.uniforms = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&u), sizeof(u));
  if (tp.uniforms.size == 0) {
    aurora::gfx::take_push_full();
    return false;
  }
  tp.color = color;
  tp.depth = depth;
  tp.normal = normal;
  tp.matColor = sMat.color.Get();
  tp.matDepth = sMat.depth.Get();
  tp.width = uint16_t(std::min(w, 0xFFFFu));
  tp.height = uint16_t(std::min(h, 0xFFFFu));
  for (WGPUTextureView v : {tp.color, tp.depth, tp.normal, tp.matColor, tp.matDepth}) {
    wgpuTextureViewAddRef(v);
  }
  if (!aurora::gfx::push_encoder_task(sTask, &tp, sizeof(tp))) {
    release(tp);
    return false;
  }
  sMatFrame = ~0u; // (taken)
  return true;
}

// (room_light.cpp, render worker: its light pass's bind group) the reflection this frame's task drew, or null; taken
// once
// (render worker, room_deferred.cpp) this frame's blurred trace (null: none this frame) and the two cubes (null:
// none uploaded)
bool roomReflViews(wgpu::TextureView& trace, wgpu::TextureView& spec, wgpu::TextureView& metal) {
  trace = sTraceFresh ? sTrV[0] : wgpu::TextureView{};
  sTraceFresh = false;
  std::lock_guard lock{sMutex};
  spec = sCube[0].view;
  metal = sCube[1].view ? sCube[1].view : sCube[0].view;
  return bool(trace);
}

WGPUTextureView roomReflTake() {
  if (!sDrawn.exchange(false)) {
    return nullptr;
  }
  return sOutV ? sOutV.Get() : nullptr;
}

// ======================================================================= the deferred path's screen-space reflection
// The remake's reflection object on the deferred path (port/include/port/remake_ssr_math.h mirrors every formula):
// the trace of this frame's lit colour (the light pass's diffuse before any specular: room_deferred.cpp fs_lit) at
// the traced size (ceil(W / bufferDiv) x ceil(H / divY)), the edge fill of the untraced texels, the separable blur,
// the fill once more. The resolve is the light pass's own specular (room_deferred.cpp), which reads the result. The
// remake's stencil marks are its mark test, evaluated per texel here (the same pixels; there is no stencil target on
// this path); its end-of-pass stencil filter clears the G-buffer stencil's low bits (roomSsrStencilFilter).
#include "port/remake_ssr_math.h"
#include "room_stage_tap.h" // (the check's taps)

namespace {

struct SsrU {
  float invProj[16]; // rows: view (homogeneous) = invProj * (ndc, depth, 1)
  float proj[16];    // rows: clip = proj * view
  float viewport[4]; // left, top, width, height (target pixels)
  float target[4];   // width, height, depth range min, max
  float up[4];       // the world's up (view, unit); w: the depth reversed (1/0)
  float buf[4];      // the traced width, height; the near and far planes' distances (view units; far 0: none)
  float mask[4];     // normalYThreshold, normalYAbs, rayZThreshold; w: view units per remake unit
  float ray[4];      // rayMaxLength_short, _long, _side (view units); w: 1 / rayMaxLength_short (remake units)
  float thick[4];    // rayThickness_short, _long (view units); lengthFade_short, _long
  float dda[4];      // strideNearLength (remake units), strideShort, strideLong (traced px), stepLoopLimit
  float dda2[4];     // the step cap (traced px), startStep (remake units), screenEndCorrect, screenFadeRange
  float col[4];      // colorIntensity begin, end, distance (remake units), linearRatio
  float col2[4];     // sideFaceBrightness, 1 / max(colorRange, 0.1), its inverse, the clear's alpha
  float blur[4];     // baseBlurMin, baseBlurMax, incBlurPer1cm, blurSizeMax
  float blur2[4];    // blurSampleCountMax, blurEx, the edge fill (1/0), the binary refinement's steps
};
static_assert(sizeof(SsrU) % 16 == 0);

constexpr const char* kSsrShader = R"(
struct S {
  inv_proj: mat4x4f,
  proj: mat4x4f,
  viewport: vec4f,
  tgt: vec4f,
  up: vec4f,
  buf: vec4f,
  mask: vec4f,
  ray: vec4f,
  thick: vec4f,
  dda: vec4f,
  dda2: vec4f,
  col: vec4f,
  col2: vec4f,
  blur: vec4f,
  blur2: vec4f,
};
@group(0) @binding(0) var<uniform> s: S;
@group(0) @binding(1) var lit_tex: texture_2d<f32>;  // (this frame's lit colour, before the specular: full size)
@group(0) @binding(2) var gdepth: texture_depth_2d;   // (the G-buffer's depth, reversed: 0 empty)
@group(0) @binding(3) var gn_tex: texture_2d<f32>;    // (t1: the view normal's spheremap, its z sign in alpha)
@group(0) @binding(4) var gm_tex: texture_2d<f32>;    // (t2: F0, roughness)
@group(0) @binding(5) var st_tex: texture_2d<u32>;    // (the G-buffer's stencil bits: 0x08 after reflection)
@group(0) @binding(6) var src_tex: texture_2d<f32>;   // (the traced colour the fill and blur read)
@group(0) @binding(7) var rad_tex: texture_2d<f32>;   // (the blur radius)
@group(0) @binding(8) var lin: sampler;
// the check's tap ($TTYD_REMAKE_DEFERRED_CHECK): the traced size's 16 cell middles, 25 vec4s each (the trace's
// inputs and terms, the blurs'); written only when bound at full size
@group(0) @binding(9) var<storage, read_write> stap: array<vec4f>;

struct VsOut {
  @builtin(position) pos: vec4f,
};

// a traced texel's record in the tap: its cell's x 25 when it is a middle of the 4 x 4 grid and the check is on,
// else -1
fn tap_at(q: vec2i) -> i32 {
  if (arrayLength(&stap) < 400u) {
    return -1;
  }
  let cell = vec2i(floor((vec2f(q) + vec2f(0.5)) / s.buf.xy * 4.0));
  let mid = vec2i(floor((vec2f(cell) + vec2f(0.5)) * s.buf.xy / 4.0));
  if (any(q != mid) || any(cell < vec2i(0)) || any(cell >= vec2i(4))) {
    return -1;
  }
  return (cell.y * 4 + cell.x) * 25;
}

@vertex
fn vs_main(@builtin(vertex_index) i: u32) -> VsOut {
  let uv = vec2f(f32((i << 1u) & 2u), f32(i & 2u));
  var o: VsOut;
  o.pos = vec4f(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, 0.0, 1.0);
  return o;
}

fn far_d(d: f32) -> bool {
  return select(d >= 0.99999, d <= 0.00001, s.up.w > 0.5);
}

fn view_at(px: vec2f, d: f32) -> vec3f {
  let ndc = vec2f((px.x - s.viewport.x) / s.viewport.z * 2.0 - 1.0,
                  1.0 - (px.y - s.viewport.y) / s.viewport.w * 2.0);
  let z = (d - s.tgt.z) / max(s.tgt.w - s.tgt.z, 1e-6);
  let h = vec4f(ndc, z, 1.0) * s.inv_proj;
  return h.xyz / h.w;
}

fn clip_of(v: vec3f) -> vec4f {
  return vec4f(v, 1.0) * s.proj;
}

// a clip point to the traced buffer's pixels
fn traced_of(c: vec4f) -> vec2f {
  let nd = c.xy / c.w;
  let px = vec2f(s.viewport.x + (nd.x * 0.5 + 0.5) * s.viewport.z, s.viewport.y + (0.5 - nd.y * 0.5) * s.viewport.w);
  return px * s.buf.xy / s.tgt.xy;
}

// a traced position to its full-size pixel
fn full_of(q: vec2f) -> vec2i {
  return clamp(vec2i(floor(q * s.tgt.xy / s.buf.xy)), vec2i(0), vec2i(s.tgt.xy) - vec2i(1));
}

fn unpack_normal(t: vec4f) -> vec3f {
  let e = t.xy - vec2f(0.5);
  let az = clamp(1.0 - 8.0 * dot(e, e), 0.0, 1.0);
  let k = sqrt(8.0 * az + 8.0);
  return vec3f(e * k, select(az, -az, t.w < 0.5));
}

// a full-size pixel's surface; none where the G-buffer is empty or the pixel is an after-reflection shape's (the
// remake draws those after the reflection: no trace from them, no hit on them)
struct Px {
  ok: bool,
  v: vec3f,
  n: vec3f,
  m: vec4f,
};
fn px_at(p: vec2i) -> Px {
  var o: Px;
  o.ok = false;
  o.v = vec3f(0.0);
  o.n = vec3f(0.0, 0.0, 1.0);
  o.m = vec4f(0.0);
  let d = textureLoad(gdepth, p, 0);
  if (far_d(d) || (textureLoad(st_tex, p, 0).r & 8u) != 0u) {
    return o;
  }
  o.v = view_at(vec2f(p) + vec2f(0.5), d);
  o.n = normalize(unpack_normal(textureLoad(gn_tex, p, 0)));
  o.m = textureLoad(gm_tex, p, 0);
  o.ok = true;
  return o;
}
// its positive view depth, or -1
fn depth_at(p: vec2i) -> f32 {
  let d = textureLoad(gdepth, p, 0);
  if (far_d(d) || (textureLoad(st_tex, p, 0).r & 8u) != 0u) {
    return -1.0;
  }
  return -view_at(vec2f(p) + vec2f(0.5), d).z;
}

// the mark: ny' = mix(ny, |ny|, normalYAbs) >= normalYThreshold and Rz < rayZThreshold, R = normalise(reflect(P,
// N)); hard cuts
fn marked_px(x: Px) -> bool {
  if (!x.ok) {
    return false;
  }
  let ny = dot(x.n, s.up.xyz);
  let r = normalize(reflect(x.v, x.n));
  return mix(ny, abs(ny), s.mask.y) >= s.mask.x && r.z < s.mask.z;
}
fn marked(q: vec2i) -> bool {
  return marked_px(px_at(full_of(vec2f(q) + vec2f(0.5))));
}

// the length cut: the end in front of the near plane and nearer than 0.9 far; at least 0.001 (remake units)
fn cut(l0: f32, pz: f32, rz: f32) -> f32 {
  var l = l0;
  if (rz > 1e-6) {
    l = min(l, (-s.buf.z - pz) / rz);
  } else if (rz < -1e-6 && s.buf.w > 0.0) {
    l = min(l, (0.9 * s.buf.w + pz) / -rz);
  }
  return max(l, 0.001 * s.mask.w);
}

// the ray's positive view depth at the screen fraction f (1/w and z/w run linearly on the screen)
fn ray_depth(k0: f32, k1: f32, z0: f32, z1: f32, f: f32) -> f32 {
  return -(z0 * k0 + f * (z1 * k1 - z0 * k0)) / (k0 + f * (k1 - k0));
}

struct Hit {
  ok: bool,
  f: f32,
  q: vec2f,
};

// one march from p0 along r over the length l, thickness th: along the major screen axis in traced pixels,
// strideShort up to the near point (E x strideNearLength / rayMaxLength_short), strideLong after it, both scaled so
// the march ends within stepLoopLimit steps, each step capped; the first sample at least E x startStep /
// rayMaxLength_short out; a hit is a sample whose ray depth is behind the scene's by at most th, then placed by the
// binary refinement
fn march(p0: vec3f, r: vec3f, l: f32, th: f32) -> Hit {
  var h: Hit;
  h.ok = false;
  h.f = 0.0;
  h.q = vec2f(0.0);
  let p1 = p0 + r * l;
  let c0 = clip_of(p0);
  let c1 = clip_of(p1);
  if (c0.w <= 1e-5 || c1.w <= 1e-5) {
    return h;
  }
  let a = traced_of(c0);
  let dl = traced_of(c1) - a;
  let efull = max(abs(dl.x), abs(dl.y));
  if (efull < 1e-3) {
    return h;
  }
  var fend = 1.0;
  if (s.dda2.z > 0.5) {
    // (screenEndCorrect: a ray leaving the screen shortened to its border)
    if (dl.x > 1e-6) {
      fend = min(fend, (s.buf.x - a.x) / dl.x);
    } else if (dl.x < -1e-6) {
      fend = min(fend, -a.x / dl.x);
    }
    if (dl.y > 1e-6) {
      fend = min(fend, (s.buf.y - a.y) / dl.y);
    } else if (dl.y < -1e-6) {
      fend = min(fend, -a.y / dl.y);
    }
    fend = max(fend, 0.0);
  }
  let e = efull * fend;
  let nearp = min(e * s.dda.x * s.ray.w, e);
  var ss = s.dda.y;
  var sl = s.dda.z;
  let lim = max(s.dda.w, 1.0);
  let cnt = nearp / ss + (e - nearp) / sl;
  if (cnt > lim) {
    ss *= cnt / lim;
    sl *= cnt / lim;
  }
  let cap = s.dda2.x;
  let k0 = 1.0 / c0.w;
  let k1 = 1.0 / c1.w;
  var x = max(min(ss, cap), e * s.dda2.y * s.ray.w);
  var xprev = 0.0;
  let n = i32(lim) + 1;
  for (var i = 0; i < n; i++) {
    if (x > e) {
      break;
    }
    let f = x / efull;
    let q = a + dl * f;
    if (any(q < vec2f(0.0)) || any(q >= s.buf.xy)) {
      break;
    }
    let ds = depth_at(full_of(q));
    if (ds > 0.0) {
      let dd = ray_depth(k0, k1, p0.z, p1.z, f) - ds;
      if (dd >= 0.0 && dd <= th) {
        var lo = xprev / efull;
        var hi = f;
        for (var j = 0; j < i32(s.blur2.w); j++) {
          let m = 0.5 * (lo + hi);
          let dm = depth_at(full_of(a + dl * m));
          if (dm > 0.0 && ray_depth(k0, k1, p0.z, p1.z, m) - dm >= 0.0) {
            hi = m;
          } else {
            lo = m;
          }
        }
        h.ok = true;
        h.f = hi;
        h.q = a + dl * hi;
        return h;
      }
    }
    xprev = x;
    x += min(select(sl, ss, x < nearp), cap);
  }
  return h;
}

fn radius(rho: f32, d: f32, z: f32) -> f32 {
  return min((s.blur.x + rho * (s.blur.y - s.blur.x) + rho * s.blur.z * d) / max(0.02 * z, 1.0), 1.0);
}

struct TraceOut {
  @location(0) c: vec4f,
  @location(1) r: vec4f,
};

// the trace, one traced texel: an untraced (unmarked) texel the clear; a miss alpha 0; a hit its lit colour x
// I(dist) x the side face's scale / colorRange and its weight (the length fade x the top edge's fade); the radius
@fragment
fn fs_trace(in: VsOut) -> TraceOut {
  var o: TraceOut;
  o.c = vec4f(0.0, 0.0, 0.0, s.col2.w);
  o.r = vec4f(0.0);
  let q = vec2i(in.pos.xy);
  let tb = tap_at(q);
  let x = px_at(full_of(vec2f(q) + vec2f(0.5)));
  if (!marked_px(x)) {
    if (tb >= 0) {
      stap[tb + 0] = vec4f(1.0, 0.0, 0.0, 0.0);
      stap[tb + 5] = o.c;
      stap[tb + 6] = s.col2;
    }
    return o;
  }
  o.c = vec4f(0.0);
  let k = s.mask.w;
  var n = x.n;
  if (dot(n, s.up.xyz) >= 0.999962) {
    n = s.up.xyz; // (the normal snapped to exactly up)
  }
  let v = -normalize(x.v);
  var r = reflect(-v, n);
  r = normalize(r + n * max(0.0, 0.1 - dot(r, n)));
  let ny = abs(dot(n, s.up.xyz));
  let nv = max(dot(n, v), 0.05);
  let ls = cut(min(s.ray.z + (s.ray.x - s.ray.z) * ny, s.ray.x) / nv, x.v.z, r.z);
  let ll = cut(min(s.ray.z + (s.ray.y - s.ray.z) * ny, s.ray.y) / nv, x.v.z, r.z);
  let rho = clamp(x.m.g, 0.0, 1.0);
  let zw = -x.v.z / k;
  var hit = march(x.v, r, ls, s.thick.x);
  var len = ls;
  var lf = s.thick.z;
  if (!hit.ok) {
    hit = march(x.v, r, ll, s.thick.y);
    len = ll;
    lf = s.thick.w;
  }
  if (!hit.ok) {
    o.r = vec4f(radius(rho, 0.0, zw));
    if (tb >= 0) {
      stap[tb + 0] = vec4f(2.0, 0.0, 0.0, 0.0);
      stap[tb + 5] = o.c;
      stap[tb + 7] = vec4f(rho, zw, k, o.r.x);
      stap[tb + 8] = s.blur;
    }
    return o;
  }
  // the hit point, its world distance
  let p1 = x.v + r * len;
  let c0 = clip_of(x.v);
  let c1 = clip_of(p1);
  let k0 = 1.0 / c0.w;
  let k1 = 1.0 / c1.w;
  let hp = (x.v * k0 + hit.f * (p1 * k1 - x.v * k0)) / (k0 + hit.f * (k1 - k0));
  let dist = length(hp - x.v);
  let a_len = 1.0 - smoothstep(0.0, 1.0, clamp((dist / len - lf) / max(1.0 - lf, 1e-4), 0.0, 1.0));
  // the top edge's fade (v 0 at the bottom, 1 at the top)
  let vh = 1.0 - hit.q.y / s.buf.y;
  let vp = 1.0 - (f32(q.y) + 0.5) / s.buf.y;
  let fade = clamp((1.0 - vh) / max(min(1.0 - vp, s.dda2.w), 0.0001), 0.0, 1.0);
  let hq = full_of(hit.q);
  let lc = max(textureLoad(lit_tex, hq, 0).rgb, vec3f(0.0));
  let u1 = 1.0 - clamp((dist / k) / max(s.col.z, 0.1), 0.0, 1.0);
  let ci = s.col.y + (s.col.x - s.col.y) * mix(u1 * u1, u1, s.col.w);
  // a face seen side-on: the hit's own normal within 0.1 of edge-on to the ray, or turned from it
  let hn = normalize(unpack_normal(textureLoad(gn_tex, hq, 0)));
  let side = select(1.0, s.col2.x, dot(hn, -r) < 0.1);
  o.c = vec4f(lc * ci * side * s.col2.y, a_len * fade);
  o.r = vec4f(radius(rho, dist / k, zw));
  if (tb >= 0) {
    stap[tb + 0] = vec4f(3.0, dist, len, lf);
    stap[tb + 1] = vec4f(vh, vp, s.dda2.w, a_len);
    stap[tb + 2] = vec4f(fade, 0.0, 0.0, 0.0);
    stap[tb + 3] = vec4f(lc, side);
    stap[tb + 4] = vec4f(dot(hn, -r), s.col2.x, ci, s.col2.z);
    stap[tb + 5] = o.c;
    stap[tb + 6] = s.col;
    stap[tb + 7] = vec4f(rho, zw, k, o.r.x);
    stap[tb + 8] = s.blur;
  }
  return o;
}

// the edge fill: an untraced texel the average of its non-empty 4 neighbours; a traced texel as it is
fn fill_at(q: vec2i) -> vec4f {
  let c = textureLoad(src_tex, q, 0);
  if (marked(q)) {
    return c;
  }
  let lim = vec2i(textureDimensions(src_tex)) - vec2i(1);
  var sum = vec4f(0.0);
  var cnt = 0.0;
  var offs = array<vec2i, 4>(vec2i(1, 0), vec2i(-1, 0), vec2i(0, 1), vec2i(0, -1));
  for (var i = 0; i < 4; i++) {
    let p = q + offs[i];
    if (all(p >= vec2i(0)) && all(p <= lim)) {
      let t = textureLoad(src_tex, p, 0);
      if (any(t != vec4f(0.0))) {
        sum += t;
        cnt += 1.0;
      }
    }
  }
  return select(c, sum / max(cnt, 1.0), cnt > 0.0);
}

@fragment
fn fs_fill(in: VsOut) -> @location(0) vec4f {
  return fill_at(vec2i(in.pos.xy));
}

// the last fill (when on) into the resolve's input, the colour back x colorRange
@fragment
fn fs_final(in: VsOut) -> @location(0) vec4f {
  let q = vec2i(in.pos.xy);
  let c = select(textureLoad(src_tex, q, 0), fill_at(q), s.blur2.z > 0.5);
  return vec4f(c.rgb * s.col2.z, c.a);
}

// one blur direction over a traced texel (untraced texels and radius 0 pass through): n = max(s / 100 x the
// buffer's width (vertical: 16/9 its height), 2) texels with s = min(r0 x blurSizeMax, 10); taps every delta =
// max(n / blurSampleCountMax, 1) while k delta <= n / 2 + 0.1 (one_sided: only those below), each weighed by 1 -
// smoothstep(0, 0.8 n, x) x its radius over the middle's, the colour also by 0.999 a + 0.001
fn blur(q: vec2i, dir: vec2f, one_sided: bool) -> vec4f {
  var tb = tap_at(q);
  if (tb >= 0) {
    tb += select(9, 17, dir.y != 0.0); // (across: vec4s 9..16; down: 17..24)
  }
  let c0 = textureLoad(src_tex, q, 0);
  if (!marked(q)) {
    if (tb >= 0) {
      stap[tb + 0] = vec4f(1.0, 0.0, 0.0, 0.0);
    }
    return c0;
  }
  let size = vec2f(textureDimensions(src_tex));
  let uv0 = (vec2f(q) + vec2f(0.5)) / size;
  let r0 = textureSampleLevel(rad_tex, lin, uv0, 0.0).r;
  if (r0 <= 0.0) {
    if (tb >= 0) {
      stap[tb + 0] = vec4f(1.0, r0, 0.0, 0.0);
    }
    return c0;
  }
  let sp = min(r0 * s.blur.w, 10.0);
  let n = max(sp / 100.0 * select(s.buf.x, s.buf.y * 16.0 / 9.0, dir.y != 0.0), 2.0);
  let dt = max(n / max(s.blur2.x, 1.0), 1.0);
  let cw0 = 0.999 * c0.a + 0.001;
  var cs = c0.rgb * cw0;
  var cw = cw0;
  var asum = c0.a;
  var aw = 1.0;
  var pairs = 0.0;
  var t1 = vec4f(0.0); // (the first pair's + side tap: f, w, wc, in range)
  var t1b = vec4f(0.0); // (its radius sample, its alpha)
  for (var k = 1; k <= 64; k++) {
    let x = f32(k) * dt;
    if (x > n * 0.5 + 0.1) {
      break;
    }
    pairs = f32(k);
    let f = 1.0 - smoothstep(0.0, 0.8 * n, x);
    for (var sg = 0; sg < 2; sg++) {
      if (one_sided && sg == 0) {
        continue;
      }
      let uv = uv0 + dir * select(-x, x, sg == 1) / size;
      if (any(uv < vec2f(0.0)) || any(uv > vec2f(1.0))) {
        continue;
      }
      let c = textureSampleLevel(src_tex, lin, uv, 0.0);
      let rs = textureSampleLevel(rad_tex, lin, uv, 0.0).r;
      let w = f * rs / max(r0, 0.0001);
      let wc = w * (0.999 * c.a + 0.001);
      if (k == 1 && sg == 1) {
        t1 = vec4f(f, w, wc, 1.0);
        t1b = vec4f(rs, c.a, 0.0, 0.0);
      }
      cs += c.rgb * wc;
      cw += wc;
      asum += c.a * w;
      aw += w;
    }
  }
  let res = vec4f(cs / cw, asum / aw);
  if (tb >= 0) {
    stap[tb + 0] = vec4f(2.0, r0, n, dt);
    stap[tb + 1] = vec4f(s.blur.w, select(s.buf.x, s.buf.y, dir.y != 0.0), select(0.0, 1.0, dir.y != 0.0),
                         s.blur2.x);
    stap[tb + 2] = vec4f(pairs, select(0.0, 1.0, one_sided), c0.a, cw0);
    stap[tb + 3] = t1;
    stap[tb + 4] = t1b;
    stap[tb + 5] = vec4f(cs, cw);
    stap[tb + 6] = vec4f(asum, aw, 0.0, 0.0);
    stap[tb + 7] = res;
  }
  return res;
}

@fragment
fn fs_blur_h(in: VsOut) -> @location(0) vec4f {
  return blur(vec2i(in.pos.xy), vec2f(1.0, 0.0), false);
}

@fragment
fn fs_blur_v(in: VsOut) -> @location(0) vec4f {
  return blur(vec2i(in.pos.xy), vec2f(0.0, 1.0), s.blur2.y > 0.5);
}
)";

// the end-of-pass stencil filter: bits 0..3 zeroed; the after-reflection redraw's own marks (0x08, its shadow
// receiver's 0x01) back on its pixels (rssr::stencilAfter)
constexpr const char* kSsrStencilShader = R"(
@group(0) @binding(0) var st_src: texture_2d<u32>;
@vertex
fn vs_main(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  let uv = vec2f(f32((i << 1u) & 2u), f32(i & 2u));
  return vec4f(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, 0.0, 1.0);
}
@fragment
fn fs_main(@builtin(position) pos: vec4f) -> @location(0) vec4u {
  let st = textureLoad(st_src, vec2i(pos.xy), 0).r;
  return vec4u(select(st & 0xF0u, st & 0xF9u, (st & 0x08u) != 0u), 0u, 0u, 0u);
}
)";

enum SsrVariant { kSsrTrace = 0, kSsrFill, kSsrBlurH, kSsrBlurV, kSsrFinal, kSsrStencil, kSsrVariants };
constexpr wgpu::TextureFormat kSsrColour = wgpu::TextureFormat::RGBA8Unorm; // (T0, T1: the remake's RGBA8)
constexpr wgpu::TextureFormat kSsrRadius = wgpu::TextureFormat::R8Unorm;   // (T2)
constexpr wgpu::TextureFormat kSsrOut = wgpu::TextureFormat::RGBA16Float;  // (the resolve's input, x colorRange)
constexpr wgpu::TextureFormat kSsrLit = wgpu::TextureFormat::RGBA16Float;  // (room_deferred.cpp's kHdr)

const aurora::gfx::RenderTargetLayout& ssrLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524C2D5353524431ull; // (ours: no Aurora layout has it)
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].format = kSsrColour;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}

wgpu::BindGroupLayout sSsrLayout, sSsrStLayout;
wgpu::ShaderModule sSsrModule, sSsrStModule;
wgpu::Sampler sSsrSampler;

wgpu::RenderPipeline ssrBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sMutex}; // (held for the once-made parts only, as build's)
  if (!sSsrLayout) {
    wgpu::BindGroupLayoutEntry e[10] = {};
    e[0] = {.binding = 0,
            .visibility = wgpu::ShaderStage::Fragment,
            .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(SsrU)}};
    const wgpu::TextureSampleType types[8] = {
        wgpu::TextureSampleType::Undefined,         wgpu::TextureSampleType::UnfilterableFloat,
        wgpu::TextureSampleType::Depth,             wgpu::TextureSampleType::UnfilterableFloat,
        wgpu::TextureSampleType::UnfilterableFloat, wgpu::TextureSampleType::Uint,
        wgpu::TextureSampleType::Float,             wgpu::TextureSampleType::Float};
    for (uint32_t b = 1; b <= 7; b++) {
      e[b] = {.binding = b,
              .visibility = wgpu::ShaderStage::Fragment,
              .texture = {.sampleType = types[b], .viewDimension = wgpu::TextureViewDimension::e2D}};
    }
    e[8] = {.binding = 8,
            .visibility = wgpu::ShaderStage::Fragment,
            .sampler = {.type = wgpu::SamplerBindingType::Filtering}};
    e[9] = rstap::layoutEntry(9); // (the check's tap)
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Room SSR layout", .entryCount = 10, .entries = e};
    sSsrLayout = dev.CreateBindGroupLayout(&ld);
    const wgpu::BindGroupLayoutEntry se{.binding = 0,
                                        .visibility = wgpu::ShaderStage::Fragment,
                                        .texture = {.sampleType = wgpu::TextureSampleType::Uint,
                                                    .viewDimension = wgpu::TextureViewDimension::e2D}};
    const wgpu::BindGroupLayoutDescriptor sld{
        .label = "Room SSR stencil filter layout", .entryCount = 1, .entries = &se};
    sSsrStLayout = dev.CreateBindGroupLayout(&sld);
    wgpu::ShaderSourceWGSL source{};
    source.code = kSsrShader;
    const wgpu::ShaderModuleDescriptor md{.nextInChain = &source, .label = "Room SSR"};
    sSsrModule = dev.CreateShaderModule(&md);
    wgpu::ShaderSourceWGSL ssource{};
    ssource.code = kSsrStencilShader;
    const wgpu::ShaderModuleDescriptor smd{.nextInChain = &ssource, .label = "Room SSR stencil filter"};
    sSsrStModule = dev.CreateShaderModule(&smd);
    const wgpu::SamplerDescriptor sd{
        .label = "Room SSR",
        .addressModeU = wgpu::AddressMode::ClampToEdge,
        .addressModeV = wgpu::AddressMode::ClampToEdge,
        .addressModeW = wgpu::AddressMode::ClampToEdge,
        .magFilter = wgpu::FilterMode::Linear,
        .minFilter = wgpu::FilterMode::Linear,
    };
    sSsrSampler = dev.CreateSampler(&sd);
  }
  if (variant < 0 || variant >= kSsrVariants) {
    return {};
  }
  static const char* const kEntry[kSsrVariants] = {"fs_trace", "fs_fill", "fs_blur_h", "fs_blur_v", "fs_final",
                                                   "fs_main"};
  const bool st = variant == kSsrStencil;
  wgpu::ColorTargetState targets[2] = {{.format = kSsrColour}, {.format = kSsrRadius}};
  if (variant == kSsrFinal) {
    targets[0].format = kSsrOut;
  } else if (st) {
    targets[0].format = wgpu::TextureFormat::R8Uint;
  }
  const wgpu::ShaderModule mod = st ? sSsrStModule : sSsrModule;
  const wgpu::BindGroupLayout bgl = st ? sSsrStLayout : sSsrLayout;
  lock.unlock();
  const wgpu::FragmentState fragment{.module = mod,
                                     .entryPoint = kEntry[variant],
                                     .targetCount = variant == kSsrTrace ? 2u : 1u,
                                     .targets = targets};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &bgl};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Room SSR",
      .layout = pl,
      .vertex = {.module = mod, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sSsrCache{"room_ssr", ssrBuild};

// this frame's values, main thread to render worker (an encoder task ahead of the room light's)
struct SsrPayload {
  aurora::gfx::Range uniforms;
  uint16_t width, height, bufW, bufH;
  uint8_t on, fill;
};
static_assert(sizeof(SsrPayload) <= aurora::gfx::InlineDrawPayloadSize);
aurora::gfx::EncoderTaskId sSsrTask = aurora::gfx::InvalidEncoderTask;
bool sSsrUnsupported = false;

// (render worker) this frame's values; the lit colour; the traced targets (T0, T1, T2), the resolve's input
SsrPayload sSsrP{};
wgpu::Texture sSsrLitT, sSsrT[2], sSsrRadT, sSsrOutT, sSsrNoneT, sSsrStCopyT;
wgpu::TextureView sSsrLitV, sSsrTV[2], sSsrRadV, sSsrOutV, sSsrNoneV, sSsrStCopyV;
uint32_t sSsrLitW = 0, sSsrLitH = 0, sSsrBufW = 0, sSsrBufH = 0, sSsrStW = 0, sSsrStH = 0;
bool sSsrUsed = false; // (render worker) the trace's targets asked for since the last release tick (roomSsrRelease)

void ssrTask(const aurora::gfx::EncoderTaskContext&, const wgpu::CommandEncoder&, const void* data, size_t size,
             void*) {
  if (size == sizeof(SsrPayload)) {
    std::memcpy(&sSsrP, data, sizeof(sSsrP));
  }
}

bool invert4(const float* m, float* out) {
  double a[4][8];
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      a[i][j] = m[i * 4 + j];
      a[i][4 + j] = i == j ? 1.0 : 0.0;
    }
  }
  for (int c = 0; c < 4; c++) {
    int piv = c;
    for (int r = c + 1; r < 4; r++) {
      if (std::fabs(a[r][c]) > std::fabs(a[piv][c])) {
        piv = r;
      }
    }
    if (std::fabs(a[piv][c]) < 1e-20) {
      return false;
    }
    for (int j = 0; j < 8; j++) {
      std::swap(a[c][j], a[piv][j]);
    }
    const double inv = 1.0 / a[c][c];
    for (int j = 0; j < 8; j++) {
      a[c][j] *= inv;
    }
    for (int r = 0; r < 4; r++) {
      if (r != c) {
        const double f = a[r][c];
        for (int j = 0; j < 8; j++) {
          a[r][j] -= f * a[c][j];
        }
      }
    }
  }
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      out[i * 4 + j] = float(a[i][4 + j]);
    }
  }
  return true;
}

// the view z at the screen's middle for a normalised depth z01, through the inverse projection (false: at infinity)
bool viewZAt(const float* inv, float z01, float& z) {
  const float v[4] = {0.0f, 0.0f, z01, 1.0f};
  float h[4];
  for (int i = 0; i < 4; i++) {
    h[i] = inv[i * 4] * v[0] + inv[i * 4 + 1] * v[1] + inv[i * 4 + 2] * v[2] + inv[i * 4 + 3] * v[3];
  }
  if (std::fabs(h[3]) <= 1e-9f) {
    return false;
  }
  z = std::fabs(h[2] / h[3]);
  return true;
}

bool ssrReady() {
  if (sSsrUnsupported) {
    return false;
  }
  if (sSsrCache.refused()) {
    SDL_Log("room_refl: the deferred trace's pipeline was refused: off for this run");
    sSsrUnsupported = true;
    return false;
  }
  if (sSsrTask == aurora::gfx::InvalidEncoderTask) {
    sSsrTask = aurora::gfx::register_encoder_task_type({.label = "Room SSR values", .callback = ssrTask});
    if (sSsrTask == aurora::gfx::InvalidEncoderTask) {
      sSsrUnsupported = true;
      return false;
    }
  }
  aurora::gfx::DrawContext c{};
  c.layout = ssrLayout();
  bool all = true;
  for (int v = 0; v < kSsrVariants; v++) {
    all = bool(sSsrCache.get(c, v)) && all;
  }
  return all;
}

void ssrPush(uint32_t w, uint32_t h) {
  const bool ready = ssrReady();
  if (sSsrTask == aurora::gfx::InvalidEncoderTask) {
    return;
  }
  SsrPayload tp{};
  const uint32_t frame = aurora::gfx::current_frame();
  AuroraSceneView view;
  SsrU u{};
  if (ready && sSetFrame == frame && sSet.on && sSet.ssr && w > 0 && h > 0 && w <= 0xFFFFu && h <= 0xFFFFu &&
      aurora_scene_view(&view) && view.viewport[2] >= 1.f && view.viewport[3] >= 1.f &&
      invert4(view.proj, u.invProj)) {
    const float k = std::max(sSet.roomScale, 1e-4f); // (view units per remake unit)
    const int bw = std::max(rssr::tracedW(int(w), sSet.ssrBufDiv), 1);
    const int bh = std::max(rssr::tracedH(int(h), sSet.ssrBufDiv, sSet.ssrBufDivY), 1);
    // (the remake's pixel constants are at 1600 x 900: the strides and the step cap scaled by our height)
    const float ps = float(h) / 900.0f;
    std::memcpy(u.proj, view.proj, sizeof(u.proj));
    std::memcpy(u.viewport, view.viewport, sizeof(u.viewport));
    u.target[0] = float(w);
    u.target[1] = float(h);
    u.target[2] = view.depthRange[0];
    u.target[3] = view.depthRange[1];
    for (int i = 0; i < 3; i++) {
      u.up[i] = sSet.upView[i];
    }
    u.up[3] = view.reversedZ ? 1.f : 0.f;
    float z0 = 0.0f, z1 = 0.0f;
    const bool f0 = viewZAt(u.invProj, 0.0f, z0), f1 = viewZAt(u.invProj, 1.0f, z1);
    u.buf[0] = float(bw);
    u.buf[1] = float(bh);
    u.buf[2] = f0 && f1 ? std::min(z0, z1) : (f0 ? z0 : z1);
    u.buf[3] = f0 && f1 ? std::max(z0, z1) : 0.0f;
    u.mask[0] = sSet.ssrNormalY;
    u.mask[1] = std::clamp(sSet.ssrNormalYAbs, 0.f, 1.f);
    u.mask[2] = sSet.ssrRayZ;
    u.mask[3] = k;
    for (int i = 0; i < 3; i++) {
      u.ray[i] = std::max(sSet.ray[i], 0.01f) * k;
    }
    u.ray[3] = 1.0f / std::max(sSet.ray[0], 0.01f);
    u.thick[0] = std::max(sSet.ray[3], 0.01f) * k;
    u.thick[1] = std::max(sSet.ray[4], 0.01f) * k;
    u.thick[2] = sSet.ssrLengthFade[0];
    u.thick[3] = sSet.ssrLengthFade[1];
    u.dda[0] = sSet.ssrStrideNear;
    u.dda[1] = std::max(sSet.ssrStride[0], 1.0f) * ps;
    u.dda[2] = std::max(sSet.ssrStride[1], 1.0f) * ps;
    u.dda[3] = std::clamp(sSet.ssrStepLimit, 1.0f, 256.0f);
    u.dda2[0] = rssr::stepCap(sSet.ssrHideShortStep) * ps;
    u.dda2[1] = sSet.ssrStartStep;
    u.dda2[2] = sSet.ssrScreenEndCorrect ? 1.f : 0.f;
    u.dda2[3] = sSet.ssrScreenFade;
    // (the colour curve's distance back in remake units: PortRoomRefl's is in view units)
    u.col[0] = std::max(sSet.ssrStrength[0], 0.f);
    u.col[1] = std::max(sSet.ssrStrength[1], 0.f);
    u.col[2] = std::max(sSet.ssrStrength[2], 0.f) / k;
    u.col[3] = sSet.ssrLinearRatio;
    u.col2[0] = sSet.ssrSideFace;
    u.col2[1] = rssr::storeScale(sSet.ssrRange);
    u.col2[2] = 1.0f / u.col2[1];
    u.col2[3] = sSet.ssrEdgeFill ? 0.0f : sSet.ssrClearAlpha;
    for (int i = 0; i < 4; i++) {
      u.blur[i] = std::max(sSet.blur[i], 0.f);
    }
    u.blur2[0] = std::max(sSet.blur[4], 1.f);
    u.blur2[1] = sSet.ssrBlurEx ? 1.f : 0.f;
    u.blur2[2] = sSet.ssrEdgeFill ? 1.f : 0.f;
    u.blur2[3] = float(rssr::kRefineSteps);
    tp.uniforms = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&u), sizeof(u));
    if (tp.uniforms.size == 0) {
      aurora::gfx::take_push_full();
    } else {
      tp.on = 1;
      tp.fill = sSet.ssrEdgeFill ? 1 : 0;
      tp.width = uint16_t(w);
      tp.height = uint16_t(h);
      tp.bufW = uint16_t(bw);
      tp.bufH = uint16_t(bh);
    }
  }
  aurora::gfx::push_encoder_task(sSsrTask, &tp, sizeof(tp));
}

wgpu::TextureView makeTarget(const wgpu::Device& dev, wgpu::Texture& t, uint32_t w, uint32_t h,
                             wgpu::TextureFormat f, const char* label) {
  const wgpu::TextureDescriptor td{
      .label = label,
      .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
      .size = {w, h, 1},
      .format = f,
  };
  t = dev.CreateTexture(&td);
  return t ? t.CreateView() : wgpu::TextureView{};
}

// ---- the shader-equals-spec gate ($TTYD_REMAKE_DEFERRED_CHECK) for the trace and the blurs: the traced size's 16
// cell middles, every term recomputed with remake_ssr_math.h from the inputs the shader recorded ----
constexpr int kSsrTapVec4s = 25;
rstap::Tap sSsrTap{"Room SSR check", 16 * kSsrTapVec4s * 16};

void checkSsrTap(const float* rec) {
  rstap::Term terms[11] = {{"ssr length fade"},     {"ssr screen fade"},    {"ssr hit weight a"},
                           {"ssr intensity"},       {"ssr colour (S x cR)"}, {"ssr untraced/miss"},
                           {"ssr radius (T2)"},     {"ssr blur n,delta,k"}, {"ssr blur weights"},
                           {"ssr blur sums"},       {"ssr blur output"}};
  int pixels = 0;
  for (int px = 0; rec != nullptr && px < 16; px++) {
    const float* r = rec + px * kSsrTapVec4s * 4;
    auto v4 = [&](int i) { return r + i * 4; };
    const int kind = int(v4(0)[0] + 0.5f); // 1 untraced, 2 a miss, 3 a hit
    if (kind == 0) {
      continue;
    }
    pixels++;
    const float* out = v4(5);
    if (kind == 1) {
      // (untraced: the clear's alpha, colour 0)
      const float want[4] = {0.0f, 0.0f, 0.0f, v4(6)[3]};
      terms[5].cmp(out, want, 4);
    } else {
      const float* rr = v4(7); // rho, the positive view depth (remake units), k, the radius written
      const float* bl = v4(8); // baseBlurMin, baseBlurMax, incBlurPer1cm
      if (kind == 2) {
        const float want[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        terms[5].cmp(out, want, 4);
        terms[6].cmp1(rr[3], rssr::radius(bl[0], bl[1], bl[2], rr[0], 0.0f, rr[1]));
      } else {
        const float dist = v4(0)[1], len = v4(0)[2], lf = v4(0)[3];
        const float* f1 = v4(1); // v of the hit, v of the pixel, screenFadeRange, the length fade
        const float aLen = rssr::lengthFade(dist, len, lf);
        terms[0].cmp1(f1[3], aLen);
        const float sf = rssr::screenFade(f1[0], f1[1], f1[2]);
        terms[1].cmp1(v4(2)[0], sf);
        terms[2].cmp1(out[3], aLen * sf);
        const float* c = v4(6); // colorIntensity begin, end, distance, linearRatio
        const float* h = v4(4); // dot(the hit's normal, -R), sideFaceBrightness, I, colorRange
        const float k = rr[2];
        const float ci = rssr::intensity(dist / k, c[0], c[1], c[2], c[3]);
        terms[3].cmp1(h[2], ci);
        const float side = rssr::sideFace(h[1], h[0] < 0.1f);
        const float* lc = v4(3);
        const float sc = rssr::storeScale(h[3]);
        for (int i = 0; i < 3; i++) {
          // (rgb x colorRange: the hit's lit colour x I x the side face's scale)
          terms[4].cmp1(out[i] * h[3], lc[i] * ci * side * sc * h[3]);
        }
        terms[4].cmp1(lc[3], side);
        terms[6].cmp1(rr[3], rssr::radius(bl[0], bl[1], bl[2], rr[0], dist / k, rr[1]));
      }
    }
    for (int d = 0; d < 2; d++) {
      const float* b = r + (d == 0 ? 9 : 17) * 4;
      auto bv = [&](int i) { return b + i * 4; };
      if (int(bv(0)[0] + 0.5f) != 2) {
        continue; // (passed through: untraced or radius 0)
      }
      const float r0 = bv(0)[1], n = bv(0)[2], dt = bv(0)[3];
      const float* p1 = bv(1); // blurSizeMax, the size, vertical, blurSampleCountMax
      const float wantN = rssr::blurN(r0, p1[0], p1[1], p1[2] > 0.5f);
      terms[7].cmp1(n, wantN);
      const float wantD = rssr::blurDelta(wantN, p1[3]);
      terms[7].cmp1(dt, wantD);
      terms[7].cmp1(bv(2)[0], float(std::min(rssr::blurPairs(wantN, wantD), 64)));
      terms[8].cmp1(bv(2)[3], rssr::blurColourWeight(1.0f, bv(2)[2]));
      const float* t1 = bv(3); // the first pair's + side tap: f, w, wc, in range
      if (t1[3] > 0.5f) {
        const float f = rssr::blurFalloff(dt, n);
        const float w = f * bv(4)[0] / std::max(r0, 0.0001f);
        terms[8].cmp1(t1[0], f);
        terms[8].cmp1(t1[1], w);
        terms[8].cmp1(t1[2], rssr::blurColourWeight(w, bv(4)[1]));
      }
      const float* cs = bv(5);
      const float* as = bv(6);
      const float* res = bv(7);
      for (int i = 0; i < 3; i++) {
        terms[10].cmp1(res[i], cs[i] / cs[3]);
      }
      terms[10].cmp1(res[3], as[0] / as[1]);
      // (the sums hold at least the middle's own weight: 0.999 a + 0.001 for the colour, 1 for the alpha)
      terms[9].cmp1(std::min(cs[3], bv(2)[3]), bv(2)[3]);
      terms[9].cmp1(std::min(as[1], 1.0f), 1.0f);
    }
  }
  rstap::report("ssr", terms, pixels);
}

} // namespace

// (render worker, room_deferred.cpp's light step) the lit colour's target its fs_lit draws this frame (w x h,
// RGBA16F), or none: no trace this frame
wgpu::TextureView roomSsrLit(const wgpu::Device& dev, uint32_t w, uint32_t h) {
  if (sSsrP.on == 0 || sSsrP.width != w || sSsrP.height != h) {
    rstap::idle(sSsrTap, checkSsrTap); // (the check: no trace this frame)
    return {};
  }
  sSsrUsed = true;
  if (sSsrLitW != w || sSsrLitH != h || !sSsrLitV) {
    sSsrLitV = makeTarget(dev, sSsrLitT, w, h, kSsrLit, "Room SSR lit colour");
    sSsrLitW = w;
    sSsrLitH = h;
  }
  return sSsrLitV;
}

// (render worker, room_deferred.cpp's light step, after fs_lit into roomSsrLit's target) the trace, the fill and
// the blur over this frame's G-buffer: the resolve's input (the traced size, RGBA16F: rgb the traced colour x
// colorRange, a the hit weight; read bilinear at the frame's uv), or none
namespace {
wgpu::TextureView ssrRun(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                         const wgpu::TextureView& gdepth, const wgpu::TextureView& t1, const wgpu::TextureView& t2,
                         const wgpu::TextureView& t4, uint32_t w, uint32_t h) {
  const SsrPayload p = sSsrP;
  sSsrP.on = 0;
  if (p.on == 0 || p.width != w || p.height != h || !sSsrLitV || sSsrLitW != w || sSsrLitH != h || !gdepth ||
      !t1 || !t2 || !t4) {
    return {};
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = ssrLayout();
  wgpu::RenderPipeline pl[kSsrVariants];
  for (int v = 0; v < kSsrVariants; v++) {
    pl[v] = sSsrCache.get(dc, v);
    if (!pl[v]) {
      return {};
    }
  }
  wgpu::BindGroupLayout layout;
  wgpu::Sampler smp;
  {
    std::lock_guard lock{sMutex};
    layout = sSsrLayout;
    smp = sSsrSampler;
  }
  if (!layout || !smp) {
    return {};
  }
  const uint32_t bw = p.bufW, bh = p.bufH;
  if (sSsrBufW != bw || sSsrBufH != bh || !sSsrTV[0]) {
    sSsrTV[0] = makeTarget(ctx.device, sSsrT[0], bw, bh, kSsrColour, "Room SSR T0");
    sSsrTV[1] = makeTarget(ctx.device, sSsrT[1], bw, bh, kSsrColour, "Room SSR T1");
    sSsrRadV = makeTarget(ctx.device, sSsrRadT, bw, bh, kSsrRadius, "Room SSR T2");
    sSsrOutV = makeTarget(ctx.device, sSsrOutT, bw, bh, kSsrOut, "Room SSR result");
    sSsrBufW = bw;
    sSsrBufH = bh;
  }
  if (!sSsrNoneV) {
    const wgpu::TextureDescriptor td{.label = "Room SSR none",
                                     .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
                                     .size = {1, 1, 1},
                                     .format = wgpu::TextureFormat::RGBA8Unorm};
    sSsrNoneT = ctx.device.CreateTexture(&td);
    if (sSsrNoneT) {
      const uint32_t zero = 0;
      const wgpu::TexelCopyTextureInfo dst{.texture = sSsrNoneT};
      const wgpu::TexelCopyBufferLayout bl{.bytesPerRow = 4, .rowsPerImage = 1};
      const wgpu::Extent3D ext{1, 1, 1};
      ctx.queue.WriteTexture(&dst, &zero, 4, &bl, &ext);
      sSsrNoneV = sSsrNoneT.CreateView();
    }
  }
  if (!sSsrTV[0] || !sSsrTV[1] || !sSsrRadV || !sSsrOutV || !sSsrNoneV) {
    return {};
  }
  auto group = [&](const wgpu::TextureView& src, const wgpu::TextureView& rad) {
    const wgpu::BindGroupEntry entries[10] = {
        {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p.uniforms.offset, .size = sizeof(SsrU)},
        {.binding = 1, .textureView = sSsrLitV},
        {.binding = 2, .textureView = gdepth},
        {.binding = 3, .textureView = t1},
        {.binding = 4, .textureView = t2},
        {.binding = 5, .textureView = t4},
        {.binding = 6, .textureView = src},
        {.binding = 7, .textureView = rad},
        {.binding = 8, .sampler = smp},
        rstap::groupEntry(9, ctx.device, sSsrTap),
    };
    const wgpu::BindGroupDescriptor bd{.layout = layout, .entryCount = 10, .entries = entries};
    return ctx.device.CreateBindGroup(&bd);
  };
  auto pass = [&](const wgpu::RenderPipeline& pipe, const wgpu::BindGroup& g, const wgpu::TextureView& t0,
                  const wgpu::TextureView* t1v, const char* label) {
    wgpu::RenderPassColorAttachment att[2] = {
        {.view = t0, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}},
        {.view = t1v != nullptr ? *t1v : wgpu::TextureView{},
         .loadOp = wgpu::LoadOp::Clear,
         .storeOp = wgpu::StoreOp::Store,
         .clearValue = {0, 0, 0, 0}},
    };
    const wgpu::RenderPassDescriptor rp{
        .label = label, .colorAttachmentCount = t1v != nullptr ? 2u : 1u, .colorAttachments = att};
    const wgpu::RenderPassEncoder enc = cmd.BeginRenderPass(&rp);
    enc.SetPipeline(pipe);
    enc.SetBindGroup(0, g, 0, nullptr);
    enc.Draw(3);
    enc.End();
  };
  rstap::before(cmd, sSsrTap); // (the check's tap: the trace and the blurs write it)
  // the trace into T0 (and T2); the edge fill (when on); the blur across, then down; the fill again (when on) into
  // the resolve's input, x colorRange
  pass(pl[kSsrTrace], group(sSsrNoneV, sSsrNoneV), sSsrTV[0], &sSsrRadV, "Room SSR trace");
  int at = 0;
  if (p.fill != 0) {
    pass(pl[kSsrFill], group(sSsrTV[at], sSsrRadV), sSsrTV[1 - at], nullptr, "Room SSR fill");
    at = 1 - at;
  }
  pass(pl[kSsrBlurH], group(sSsrTV[at], sSsrRadV), sSsrTV[1 - at], nullptr, "Room SSR blur");
  at = 1 - at;
  pass(pl[kSsrBlurV], group(sSsrTV[at], sSsrRadV), sSsrTV[1 - at], nullptr, "Room SSR blur");
  at = 1 - at;
  pass(pl[kSsrFinal], group(sSsrTV[at], sSsrRadV), sSsrOutV, nullptr, "Room SSR fill");
  return sSsrOutV;
}
} // namespace

wgpu::TextureView roomSsrRun(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                             const wgpu::TextureView& gdepth, const wgpu::TextureView& t1,
                             const wgpu::TextureView& t2, const wgpu::TextureView& t4, uint32_t w, uint32_t h) {
  const wgpu::TextureView v = ssrRun(ctx, cmd, gdepth, t1, t2, t4, w, h);
  rstap::after(cmd, sSsrTap, checkSsrTap); // (the check; a frame with no trace: none drawn)
  return v;
}

// (game thread, room_deferred.cpp's room transition hold) the trace's pipelines asked for; true once built (or the
// trace is off for the run)
bool roomSsrWarm() {
  return ssrReady() || sSsrUnsupported;
}

// (render worker, room_deferred.cpp's release tick) the trace's full-screen targets freed when no frame asked for
// them since the last tick; the next frame that traces makes them again
void roomSsrRelease() {
  if (sSsrUsed) {
    sSsrUsed = false;
    return;
  }
  sSsrLitT = {};
  sSsrLitV = {};
  for (int i = 0; i < 2; i++) {
    sSsrT[i] = {};
    sSsrTV[i] = {};
  }
  sSsrRadT = {};
  sSsrRadV = {};
  sSsrOutT = {};
  sSsrOutV = {};
  sSsrStCopyT = {};
  sSsrStCopyV = {};
  sSsrLitW = sSsrLitH = sSsrBufW = sSsrBufH = sSsrStW = sSsrStH = 0;
}

// (render worker, room_deferred.cpp's light step, after the specular resolve) the remake's end-of-pass stencil
// filter on the G-buffer's stencil bits: bits 0..3 zero (the after-reflection pixels keep 0x08 and 0x01, which
// their own redraw writes again); t4 needs CopySrc
void roomSsrStencilFilter(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                          const wgpu::Texture& t4, const wgpu::TextureView& t4v, uint32_t w, uint32_t h) {
  if (!t4 || !t4v || w == 0 || h == 0) {
    return;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = ssrLayout();
  const auto pipe = sSsrCache.get(dc, kSsrStencil);
  wgpu::BindGroupLayout layout;
  {
    std::lock_guard lock{sMutex};
    layout = sSsrStLayout;
  }
  if (!pipe || !layout) {
    return;
  }
  sSsrUsed = true;
  if (sSsrStW != w || sSsrStH != h || !sSsrStCopyV) {
    const wgpu::TextureDescriptor td{.label = "Room SSR stencil copy",
                                     .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
                                     .size = {w, h, 1},
                                     .format = wgpu::TextureFormat::R8Uint};
    sSsrStCopyT = ctx.device.CreateTexture(&td);
    sSsrStCopyV = sSsrStCopyT ? sSsrStCopyT.CreateView() : wgpu::TextureView{};
    sSsrStW = w;
    sSsrStH = h;
  }
  if (!sSsrStCopyV) {
    return;
  }
  const wgpu::TexelCopyTextureInfo src{.texture = t4};
  const wgpu::TexelCopyTextureInfo dst{.texture = sSsrStCopyT};
  const wgpu::Extent3D ext{w, h, 1};
  cmd.CopyTextureToTexture(&src, &dst, &ext);
  const wgpu::BindGroupEntry be{.binding = 0, .textureView = sSsrStCopyV};
  const wgpu::BindGroupDescriptor bd{.layout = layout, .entryCount = 1, .entries = &be};
  const auto g = ctx.device.CreateBindGroup(&bd);
  const wgpu::RenderPassColorAttachment att{
      .view = t4v, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
  const wgpu::RenderPassDescriptor rp{
      .label = "Room SSR stencil filter", .colorAttachmentCount = 1, .colorAttachments = &att};
  const wgpu::RenderPassEncoder enc = cmd.BeginRenderPass(&rp);
  enc.SetPipeline(pipe);
  enc.SetBindGroup(0, g, 0, nullptr);
  enc.Draw(3);
  enc.End();
}
