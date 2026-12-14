// Remaster (Settings > Graphics > Remaster; port/include/port/remaster.h, docs/PAPER_LOOKS.md): the settings'
// rows, the one-row preset, and the full-screen pass the screen-space upgrades draw in. The game's side (what to
// draw this frame: the room's palette, the lamp, the focus, the shadows) is port/src/aurora/remaster_aurora.c.
//
// The pass is one full-screen triangle over the 3D scene, under the HUD (where ray-traced lighting and bloom go):
// Aurora's resolve_pass snapshots the colour and depth, aurora_scene_view (port/patches/aurora/0033) gives the
// projection the draws used, and the pass is a custom draw, as rt_lighting.cpp's. In it, in this order: depth of
// field (a disc of taps from the colour, each weighed by its own blur so a sharp thing never bleeds into the blur
// behind it), ambient occlusion (rays over each surface's hemisphere against the depth, short, shading toward an
// ink colour), the rim light (where a near surface meets a far one, on the lamp's side) and the colour grading
// (the room's tints by brightness, saturation and a gentle curve). Each part costs nothing when off; all off, the
// pass isn't drawn. Where the device can't snapshot depth only the grading is drawn; where the pipeline fails,
// the screen-space rows go for the run. Draw-only: nothing the game reads changes.
#include <aurora/gfx.hpp>
#include "port/worker_pipelines.h"
#include <aurora/scene.h>
#include <webgpu/webgpu_cpp.h>

#include <SDL3/SDL_log.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <mutex>
#include <unordered_map>

#include "port/display.h"
#include "port/remaster.h"
#include "port/safe_graphics.h"
#include "port/settings.h"

namespace {

// --- the settings ---

// (settings merge 6: Soft shadows and bounce light, rt_lighting.cpp, is the preset's "with soft light", and the
// parts show only under Custom)
constexpr const char* kPreset[] = {"Off", "Remaster", "Remaster with soft light", "Custom"};
constexpr int kCustomChoice = 3;
constexpr const char* kOnOff[] = {"Off", "On"};
constexpr const char* kLevels[] = {"Off", "Subtle", "Strong"};
constexpr const char* kDof[] = {"Off", "Scenes and photo mode", "Photo mode only"};

#if defined(__ANDROID__) || (defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE)
constexpr bool kPhone = true;
#else
constexpr bool kPhone = false;
#endif

struct PresetValue {
  const char* key;
  int desktop, phone; // the preset's value on a computer and on a phone or tablet
  int off;            // Off's (-1: the player's own, below)
};
// a phone's: no ambient occlusion or rim light (each a full-screen loop of taps), depth of field in photo mode only
// and anisotropic filtering at 4x. Anisotropic filtering and Texture detail are the player's own rows (Graphics >
// Quality, no Lab's): Remaster raises them, and Off gives back what they were before it did (this run's, while the
// player hasn't changed them since) or else leaves them, never the defaults over the player's choice
const PresetValue kPresetValues[] = {
    {"remaster_shadows", 1, 1, 0}, {"remaster_ssao", 1, 0, 0}, {"remaster_dof", 1, 2, 0},
    {"remaster_grading", 1, 1, 0}, {"remaster_rim", 1, 0, 0},  {"aniso", 4, 2, -1},
    {"lod_bias", PORT_LOD_SHARP, PORT_LOD_SHARP, -1},
};
constexpr int kPresetCount = static_cast<int>(sizeof(kPresetValues) / sizeof(kPresetValues[0]));
int sBefore[kPresetCount]; // the player's own values as Remaster was chosen (off < 0 rows), -1 none

int* sRt; // rt_lighting (0 off, 1 on, 2 high): the soft light

// the five parts and the two Quality rows: 0 Off, 1 Remaster, 2 neither
int partsGet() {
  bool remaster = true, off = true;
  for (const PresetValue& p : kPresetValues) {
    const int* v = portSettingsFind(p.key);
    if (v == nullptr) {
      return 2;
    }
    remaster &= *v == (kPhone ? p.phone : p.desktop);
    if (std::strncmp(p.key, "remaster_", 9) == 0) {
      off &= *v == 0;
    }
  }
  return remaster ? 1 : off ? 0 : 2;
}

// Custom chosen on the row: the parts shown, whatever they match, until another is chosen (tests:
// $TTYD_REMASTER_CUSTOM=1 starts on Custom, so a row of one part is there from the defaults)
bool sCustomPicked = std::getenv("TTYD_REMASTER_CUSTOM") != nullptr;

int presetGet() {
  if (sCustomPicked) {
    return kCustomChoice;
  }
  const int parts = partsGet(), rt = sRt != nullptr ? *sRt : 0;
  if (parts == 0 && rt == 0) {
    return 0;
  }
  if (parts == 1 && rt == 0) {
    return 1;
  }
  if (parts == 1 && rt == 1 && portRtLightingAvailable()) {
    return 2;
  }
  return kCustomChoice; // (soft light on High, or alone, or parts of their own)
}

void partsSet(int choice);

void presetSet(int choice) {
  sCustomPicked = choice == kCustomChoice;
  if (sCustomPicked) {
    return; // (Custom: each row as it is, shown under the row)
  }
  partsSet(choice >= 1 ? 1 : 0);
  if (sRt != nullptr && portRtLightingAvailable()) {
    *sRt = choice == 2 ? 1 : 0;
  }
}

void partsSet(int choice) {
  static bool sInit = [] {
    std::fill(std::begin(sBefore), std::end(sBefore), -1);
    return true;
  }();
  (void)sInit;
  for (int i = 0; i < kPresetCount; i++) {
    const PresetValue& p = kPresetValues[i];
    int* v = portSettingsFind(p.key);
    if (v == nullptr) {
      continue;
    }
    const int preset = kPhone ? p.phone : p.desktop;
    if (choice == 1) {
      if (p.off < 0 && *v != preset) {
        sBefore[i] = *v; // (the player's own, given back by Off)
      }
      *v = preset;
    } else if (p.off >= 0) {
      *v = p.off;
    } else if (sBefore[i] >= 0 && *v == preset) {
      *v = sBefore[i]; // (still Remaster's: the player's own back; changed since, theirs stays)
      sBefore[i] = -1;
    }
  }
}

bool sScreenUnsupported = false; // the device refused the pass: its rows go for the run

// with Safe graphics the group goes (and its settings are off for the run, safe_graphics.cpp)
int shownAll() { return !portSafeGraphicsAtStart(); }
int shownScreen() { return !portSafeGraphicsAtStart() && !sScreenUnsupported; }
// a part's row: only under Custom
int shownPart() { return shownAll() && presetGet() == kCustomChoice; }
int shownScreenPart() { return shownScreen() && presetGet() == kCustomChoice; }

const bool sAdded = [] {
  portSettingsDeclare("remaster_shadows", 0, 0, 1);
  portSettingsDeclare("remaster_ssao", 0, 0, 2);
  portSettingsDeclare("remaster_dof", 0, 0, 2);
  portSettingsDeclare("remaster_grading", 0, 0, 2);
  portSettingsDeclare("remaster_rim", 0, 0, 1);
  portSettingsDeclare("aniso", PORT_ANISO_DEFAULT, 0, 4);
  portSettingsDeclare("lod_bias", PORT_LOD_GAME, 0, PORT_LOD_COUNT - 1);
  portSettingsAddChoiceOf("Graphics", "Remaster",
                          "The graphics upgrades in one choice (phones and tablets get a lighter set). With soft "
                          "light adds Soft shadows and bounce light where it works. Custom shows each part.",
                          0, "remaster_preset", presetGet, presetSet, kPreset, 4,
                          "remaster hd enhanced graphics quality preset upgrade");
  portSettingsAddChoice("Graphics", "High-resolution shadows",
                        "The shadows the game draws from its lamps (some rooms', and the characters' in some "
                        "places) drawn several times finer, with soft edges.",
                        0, "remaster_shadows", kOnOff, 2, "shadow map resolution pcf soft edges filtering");
  portSettingsAddChoice("Graphics", "Ambient occlusion",
                        "A soft shade, in an ink colour, where things meet: the floor at a wall, under a ledge, "
                        "behind a character. Costs graphics card time.",
                        0, "remaster_ssao", kLevels, 3, "ssao ambient occlusion shade contact corners");
  portSettingsAddChoice("Graphics", "Depth of field",
                        "What is nearer or farther than what the camera looks at gently blurred, in the story's "
                        "scenes and photo mode (where its own depth of field choice uses the scene's depth). "
                        "Never while you play.",
                        0, "remaster_dof", kDof, 3, "dof depth of field blur bokeh cinematic focus scenes photo");
  portSettingsAddChoice("Graphics", "Area colours",
                        "Colour grading for each area from its own lamps, light and fog: warmer where the lamps "
                        "are warm, cooler in the cold, eased from room to room.",
                        0, "remaster_grading", kLevels, 3, "colour color grading lut tone palette area mood");
  portSettingsAddChoice("Graphics", "Rim light",
                        "A thin light in the colour of the room's main lamp along the edges of the paper "
                        "characters and things in front of the scenery, on the lamp's side.",
                        0, "remaster_rim", kOnOff, 2, "rim light edge outline backlight glow characters");
  portSettingsSetShown("remaster_preset", shownAll);
  portSettingsSetShown("remaster_shadows", shownPart);
  portSettingsSetShown("remaster_ssao", shownScreenPart);
  portSettingsSetShown("remaster_dof", shownScreenPart);
  portSettingsSetShown("remaster_grading", shownScreenPart);
  portSettingsSetShown("remaster_rim", shownScreenPart);
  sRt = portSettingsDeclare("rt_lighting", 0, 0, 2);
  return true;
}();

// --- the pass ---

struct Uniforms {
  float proj[16];      // rows: clip = proj * view
  float invProj[16];   // rows: view (homogeneous) = invProj * (ndc, depth, 1)
  float viewport[4];   // left, top, width, height (target pixels)
  float target[4];     // width, height, depth range min, max
  float ao[4];         // strength, radius, reversed Z (1/0), split (0 none, 1 side by side, 2 top and bottom)
  float rim[4];        // strength, toward the lamp on the screen (x, y), width (the game's pixels)
  float rimColor[4];   // rgb, the distance it fades out by
  float dof[4];        // the largest blur (the game's pixels), focus distance (0: read at the focus), focus x, y
  float grade[4];      // amount, saturation, contrast, 0
  float tintDark[4];   // the dark parts' tint
  float tintLight[4];  // the bright parts'
  float samples[4];    // the contact shade's rays, the blur's taps, the rim's taps, 0 (the remake tier's)
};
static_assert(sizeof(Uniforms) % 16 == 0);

struct Payload {
  aurora::gfx::Range uniforms;
  WGPUTextureView color; // referenced (AddRef'd); released by the draw
  WGPUTextureView depth; // the depth snapshot, or the colour's again where there is none (then unread)
};

constexpr const char* kShader = R"(
struct U {
  proj: mat4x4f,
  inv_proj: mat4x4f,
  viewport: vec4f,
  tgt: vec4f,
  ao: vec4f,
  rim: vec4f,
  rim_color: vec4f,
  dof: vec4f,
  grade: vec4f,
  tint_dark: vec4f,
  tint_light: vec4f,
  samples: vec4f,
};
@group(0) @binding(0) var<uniform> u: U;
@group(0) @binding(1) var color_tex: texture_2d<f32>;
@group(0) @binding(2) var depth_tex: texture_2d<f32>;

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

fn far_depth(d: f32) -> bool {
  return select(d >= 0.99999, d <= 0.00001, u.ao.z > 0.5);
}

// the pixel's own view (split screen: its half), left, top, right, bottom
fn view_rect(p: vec2f) -> vec4f {
  var r = vec4f(u.viewport.xy, u.viewport.xy + u.viewport.zw);
  if (u.ao.w > 0.5 && u.ao.w < 1.5) {
    let mid = floor((r.x + r.z) * 0.5);
    if (p.x < mid) { r.z = mid; } else { r.x = mid; }
  } else if (u.ao.w > 1.5) {
    let mid = floor((r.y + r.w) * 0.5);
    if (p.y < mid) { r.w = mid; } else { r.y = mid; }
  }
  return r;
}

fn in_rect(q: vec2f, r: vec4f) -> vec2i {
  return vec2i(clamp(q, r.xy, r.zw - vec2f(1.0)));
}

fn load_depth(p: vec2i) -> f32 {
  let c = clamp(p, vec2i(0), vec2i(u.tgt.xy) - vec2i(1));
  return textureLoad(depth_tex, c, 0).r;
}

// (rows uploaded as vec4s: v * M is M (row-major) times v)
fn view_at(px: vec2f, d: f32) -> vec3f {
  let ndc = vec2f((px.x - u.viewport.x) / u.viewport.z * 2.0 - 1.0,
                  1.0 - (px.y - u.viewport.y) / u.viewport.w * 2.0);
  let z = (d - u.tgt.z) / max(u.tgt.w - u.tgt.z, 1e-6);
  let h = vec4f(ndc, z, 1.0) * u.inv_proj;
  return h.xyz / h.w;
}

// how far in front of the eye (the game's units); the sky and the far plane a long way
fn dist_at(q: vec2i) -> f32 {
  let d = load_depth(q);
  if (far_depth(d)) {
    return 1.0e6;
  }
  return -view_at(vec2f(q) + vec2f(0.5), d).z;
}

// a view-space point to target pixels; z < 0: behind the eye
fn to_screen(v: vec3f) -> vec3f {
  let c = vec4f(v, 1.0) * u.proj;
  if (c.w <= 1e-4) {
    return vec3f(0.0, 0.0, -1.0);
  }
  let n = c.xy / c.w;
  return vec3f(u.viewport.x + (n.x * 0.5 + 0.5) * u.viewport.z, u.viewport.y + (0.5 - n.y * 0.5) * u.viewport.w, 1.0);
}

fn ign(p: vec2f) -> f32 {
  return fract(52.9829189 * fract(dot(p, vec2f(0.06711056, 0.00583715))));
}

fn luma(c: vec3f) -> f32 {
  return dot(c, vec3f(0.299, 0.587, 0.114));
}

// the blur at a distance z with zf in focus: 0 sharp (within an eighth of the focus distance) .. 1 the most
fn coc(z: f32, zf: f32) -> f32 {
  let k = abs(1.0 - zf / max(z, 1.0));
  return clamp((k - 0.12) * 1.6, 0.0, 1.0);
}

@fragment
fn fs_main(in: VsOut) -> @location(0) vec4f {
  let p = vec2i(in.pos.xy);
  let col = textureLoad(color_tex, p, 0);
  let vp = vec4f(u.viewport.xy, u.viewport.xy + u.viewport.zw);
  if (in.pos.x < vp.x || in.pos.y < vp.y || in.pos.x >= vp.z || in.pos.y >= vp.w) {
    return col;
  }
  let rect = view_rect(in.pos.xy);
  let gpx = u.viewport.w / 480.0; // one of the game's pixels
  let noise = ign(in.pos.xy);
  let noise2 = ign(in.pos.xy + vec2f(37.0, 17.0));
  var c = col.rgb;
  let depthy = u.ao.x > 0.0 || u.rim.x > 0.0 || u.dof.x > 0.0;
  var d = 1.0;
  var is_far = true;
  var P = vec3f(0.0, 0.0, -1.0e6);
  if (depthy) {
    d = load_depth(p);
    is_far = far_depth(d);
    if (!is_far) {
      P = view_at(in.pos.xy, d);
    }
  }
  let z = -P.z;

  // depth of field: a disc of taps, each weighed by whether its own blur reaches here
  if (u.dof.x > 0.0) {
    var zf = u.dof.y;
    if (zf <= 0.0) {
      let fp = vec2f(u.dof.z, u.dof.w);
      let s = 3.0 * gpx;
      zf = min(min(dist_at(in_rect(fp, rect)), dist_at(in_rect(fp + vec2f(s, 0.0), rect))),
               min(dist_at(in_rect(fp - vec2f(s, 0.0), rect)), dist_at(in_rect(fp + vec2f(0.0, s), rect))));
    }
    let r0 = coc(z, zf) * u.dof.x * gpx;
    if (r0 > 0.75) {
      var sum = c;
      var wsum = 1.0;
      let nd = i32(u.samples.y);
      for (var i = 0; i < nd; i++) {
        let fi = (f32(i) + 0.5) / f32(nd);
        let a = 2.3999632 * f32(i) + 6.2831853 * noise;
        let o = vec2f(cos(a), sin(a)) * (sqrt(fi) * r0);
        let q = in_rect(in.pos.xy + o, rect);
        let rq = coc(dist_at(q), zf) * u.dof.x * gpx;
        let w = clamp(rq - length(o) + 1.0, 0.0, 1.0);
        sum += textureLoad(color_tex, q, 0).rgb * w;
        wsum += w;
      }
      c = sum / wsum;
    }
  }

  // ambient occlusion: short rays over the surface's hemisphere, against the depth
  if (u.ao.x > 0.0 && !is_far) {
    let pr = view_at(in.pos.xy + vec2f(1.0, 0.0), load_depth(p + vec2i(1, 0)));
    let pl = view_at(in.pos.xy - vec2f(1.0, 0.0), load_depth(p - vec2i(1, 0)));
    let pd = view_at(in.pos.xy + vec2f(0.0, 1.0), load_depth(p + vec2i(0, 1)));
    let pu = view_at(in.pos.xy - vec2f(0.0, 1.0), load_depth(p - vec2i(0, 1)));
    let dx = select(pr - P, P - pl, abs(pl.z - P.z) < abs(pr.z - P.z));
    let dy = select(pd - P, P - pu, abs(pu.z - P.z) < abs(pd.z - P.z));
    var n = cross(dx, dy);
    if (dot(n, n) > 1e-12) {
      n = normalize(n);
      if (dot(n, -P) < 0.0) {
        n = -n;
      }
      let up = select(vec3f(0.0, 1.0, 0.0), vec3f(1.0, 0.0, 0.0), abs(n.y) > 0.9);
      let t = normalize(cross(up, n));
      let b = cross(n, t);
      let radius = u.ao.y;
      let o = P + n * (0.04 * radius + 0.002 * z);
      var occ = 0.0;
      let na = i32(u.samples.x);
      for (var i = 0; i < na; i++) {
        let fi = (f32(i) + noise) / f32(na);
        let phi = 6.2831853 * (f32(i) * 0.618034 + noise2);
        let r = sqrt(fi);
        let dir = t * (cos(phi) * r) + b * (sin(phi) * r) + n * sqrt(max(1.0 - fi, 0.0));
        let len = radius * mix(0.2, 1.0, fract(f32(i) * 0.7548777 + noise));
        let s = o + dir * len;
        let sp = to_screen(s);
        if (sp.z <= 0.0) {
          continue;
        }
        let q = in_rect(sp.xy, rect);
        let dq = load_depth(q);
        if (far_depth(dq)) {
          continue;
        }
        let scene = view_at(vec2f(q) + vec2f(0.5), dq);
        if (scene.z - s.z > 0.02 * radius) {
          // only what is near: a far wall behind never shades
          occ += clamp(radius / max(abs(scene.z - P.z), 1e-3) - 0.25, 0.0, 1.0);
        }
      }
      let ao = clamp(occ / f32(na) * u.ao.x, 0.0, 1.0);
      // shaded toward an ink colour, as a paper's shading, not grey
      c *= mix(vec3f(1.0), vec3f(0.40, 0.35, 0.33), ao);
    }
  }

  // the rim light: where this near surface meets a far one, on the lamp's side
  if (u.rim.x > 0.0 && !is_far && z < u.rim_color.w) {
    let w = u.rim.w * gpx;
    let thr = max(10.0, 0.06 * z);
    var edge = 0.0;
    let nr = i32(u.samples.z);
    let rstep = 6.2831853 / f32(nr);
    for (var k = 0; k < nr; k++) {
      let a = rstep * f32(k);
      let dir = vec2f(cos(a), sin(a));
      let q = in_rect(in.pos.xy + dir * w, rect);
      let gap = dist_at(q) - z;
      let e = smoothstep(thr, thr * 3.0, gap) * (0.3 + 0.7 * max(dot(dir, u.rim.yz), 0.0));
      edge = max(edge, e);
    }
    let fade = 1.0 - smoothstep(u.rim_color.w * 0.6, u.rim_color.w, z);
    c += u.rim_color.rgb * (edge * u.rim.x * fade);
  }

  // the room's colours: its tints by brightness, then saturation and a gentle curve
  if (u.grade.x > 0.0) {
    let l = luma(c);
    let tint = mix(u.tint_dark.rgb, u.tint_light.rgb, smoothstep(0.15, 0.75, l));
    var g = clamp(c * tint, vec3f(0.0), vec3f(1.0));
    g = mix(vec3f(luma(g)), g, u.grade.y);
    g = clamp(g, vec3f(0.0), vec3f(1.0));
    g = mix(g, g * g * (3.0 - 2.0 * g), u.grade.z);
    c = mix(c, g, u.grade.x);
  }
  return vec4f(clamp(c, vec3f(0.0), vec3f(1.0)), col.a);
}
)";

bool sUnsupported = false; // no custom draws or the device refused the pass: nothing drawn for the run
aurora::gfx::DrawTypeId sDrawType = aurora::gfx::InvalidDrawType;

// (render worker)
std::mutex sPipelineMutex;
wgpu::BindGroupLayout sLayout;
wgpu::ShaderModule sModule;
std::atomic<bool> sPipelineFailed{false};

bool invert4(const float* m, float* out) {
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

// the pipeline for the pass it draws in (its attachments), made once per layout
// (main thread: port/worker_pipelines.h; its error scopes turn a refused pipeline's draw off)
wgpu::RenderPipeline pipelineBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout& lay, int) {
  std::unique_lock lock{sPipelineMutex};
  if (!sLayout) {
    const wgpu::BindGroupLayoutEntry entries[] = {
        {.binding = 0,
         .visibility = wgpu::ShaderStage::Fragment,
         .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(Uniforms)}},
        {.binding = 1,
         .visibility = wgpu::ShaderStage::Fragment,
         .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                     .viewDimension = wgpu::TextureViewDimension::e2D}},
        {.binding = 2,
         .visibility = wgpu::ShaderStage::Fragment,
         .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                     .viewDimension = wgpu::TextureViewDimension::e2D}},
    };
    const wgpu::BindGroupLayoutDescriptor layoutDesc{
        .label = "Remaster bind group layout",
        .entryCount = 3,
        .entries = entries,
    };
    sLayout = dev.CreateBindGroupLayout(&layoutDesc);
    wgpu::ShaderSourceWGSL source{};
    source.code = kShader;
    const wgpu::ShaderModuleDescriptor moduleDesc{.nextInChain = &source, .label = "Remaster"};
    sModule = dev.CreateShaderModule(&moduleDesc);
  }
  wgpu::ColorTargetState targets[aurora::gfx::MaxColorAttachments]{};
  const uint32_t count = std::max<uint32_t>(lay.colorAttachmentCount, 1);
  for (uint32_t i = 0; i < count && i < aurora::gfx::MaxColorAttachments; ++i) {
    targets[i].format = lay.colorAttachments[i].format;
    // the colour, not its alpha (the game's destination alpha); other attachments as they are
    targets[i].writeMask = i == aurora::gfx::SceneColorAttachmentIndex
                               ? wgpu::ColorWriteMask::Red | wgpu::ColorWriteMask::Green | wgpu::ColorWriteMask::Blue
                               : wgpu::ColorWriteMask::None;
  }
  const wgpu::FragmentState fragment{
      .module = sModule,
      .entryPoint = "fs_main",
      .targetCount = count,
      .targets = targets,
  };
  const wgpu::PipelineLayoutDescriptor pipelineLayoutDesc{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sLayout};
  const auto pipelineLayout = dev.CreatePipelineLayout(&pipelineLayoutDesc);
  wgpu::DepthStencilState depth{
      .format = lay.depthStencilFormat,
      .depthWriteEnabled = wgpu::OptionalBool::False,
      .depthCompare = wgpu::CompareFunction::Always,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remaster",
      .layout = pipelineLayout,
      .vertex = {.module = sModule, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .depthStencil = lay.depthStencilFormat != wgpu::TextureFormat::Undefined ? &depth : nullptr,
      .multisample = {.count = std::max<uint32_t>(lay.sampleCount, 1), .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sPipelineCache{"remaster", pipelineBuild};

// (render worker) the pass: the snapshots and uniforms bound, a full-screen triangle
void draw(const aurora::gfx::DrawContext& ctx, const wgpu::RenderPassEncoder& pass, const void* data, size_t size,
          void*) {
  if (size != sizeof(Payload)) {
    return;
  }
  Payload payload;
  std::memcpy(&payload, data, sizeof(payload));
  const auto color = wgpu::TextureView::Acquire(payload.color);
  const auto depth = wgpu::TextureView::Acquire(payload.depth);
  const auto pipeline = sPipelineCache.get(ctx);
  if (sPipelineFailed || !pipeline || !color || !depth) {
    return;
  }
  const wgpu::BindGroupEntry entries[] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = payload.uniforms.offset, .size = sizeof(Uniforms)},
      {.binding = 1, .textureView = color},
      {.binding = 2, .textureView = depth},
  };
  const wgpu::BindGroupDescriptor bindDesc{.layout = sLayout, .entryCount = 3, .entries = entries};
  const auto bindGroup = ctx.device.CreateBindGroup(&bindDesc);
  pass.SetPipeline(pipeline);
  pass.SetBindGroup(0, bindGroup, 0, nullptr);
  pass.Draw(3);
}

void unsupported(const char* why) {
  if (!sUnsupported) {
    SDL_Log("remaster: the screen-space upgrades aren't supported here (%s): off for this run", why);
  }
  sUnsupported = true;
  sScreenUnsupported = true;
}

} // namespace

// rt_lighting.cpp: Soft shadows and bounce light's row shows under Remaster's Custom (settings merge 6)
extern "C" int portRemasterCustomShown(void) { return presetGet() == kCustomChoice; }

extern "C" int portRemasterAvailable(void) { return !sUnsupported; }

namespace {
std::atomic<bool> sNoDepth{false}; // the device gave no depth snapshot: no depth of field (photo mode keeps its own)
}

extern "C" int portRemasterHasDepth(void) { return !sNoDepth.load(std::memory_order_relaxed); }

extern "C" void portRemasterDraw(const PortRemasterParams* params) {
  if (sPipelineFailed || sPipelineCache.refused()) {
    unsupported("the device refused its shader");
  }
  if (sUnsupported || params == nullptr) {
    return;
  }
  if (sDrawType == aurora::gfx::InvalidDrawType) {
    sDrawType = aurora::gfx::register_draw_type({.label = "Remaster", .draw = draw});
    if (sDrawType == aurora::gfx::InvalidDrawType) {
      unsupported("no custom draws");
      return;
    }
  }
  AuroraSceneView view;
  if (!aurora_scene_view(&view) || view.viewport[2] < 1.f || view.viewport[3] < 1.f) {
    return; // (offscreen, or no frame: not this time)
  }
  Uniforms u{};
  std::memcpy(u.proj, view.proj, sizeof(u.proj));
  if (!invert4(view.proj, u.invProj)) {
    return;
  }
  const bool depthy = params->ao > 0.f || params->rim > 0.f || params->dof > 0.f;
  aurora::gfx::ResolvedTargets targets;
  if (!aurora::gfx::resolve_pass({.color = true, .depth = depthy, .normal = false}, targets) || !targets.color) {
    return;
  }
  const bool haveDepth = depthy && targets.depth;
  if (depthy && !targets.depth) {
    static bool sTold;
    if (!sTold) {
      sTold = true;
      SDL_Log("remaster: no depth snapshots on this device: only the colour grading is drawn");
    }
    sNoDepth = true;
    if (params->grade <= 0.f) {
      return;
    }
  }
  std::memcpy(u.viewport, view.viewport, sizeof(u.viewport));
  u.target[0] = static_cast<float>(targets.width);
  u.target[1] = static_cast<float>(targets.height);
  u.target[2] = view.depthRange[0];
  u.target[3] = view.depthRange[1];
  u.ao[0] = haveDepth ? params->ao : 0.f;
  u.ao[1] = params->aoRadius;
  u.ao[2] = view.reversedZ ? 1.f : 0.f;
  u.ao[3] = static_cast<float>(params->split);
  u.rim[0] = haveDepth ? params->rim : 0.f;
  u.rim[1] = params->light2d[0];
  u.rim[2] = params->light2d[1];
  u.rim[3] = 1.5f;
  std::memcpy(u.rimColor, params->rimColor, sizeof(params->rimColor));
  u.rimColor[3] = 900.f; // (the game's units: the rim fades out by here)
  u.dof[0] = haveDepth ? params->dof : 0.f;
  u.dof[1] = params->focusDepth;
  u.dof[2] = view.viewport[0] + params->focus[0] * view.viewport[2];
  u.dof[3] = view.viewport[1] + params->focus[1] * view.viewport[3];
  u.grade[0] = params->grade;
  u.grade[1] = params->saturation;
  u.grade[2] = params->contrast;
  std::memcpy(u.tintDark, params->shadowTint, sizeof(params->shadowTint));
  std::memcpy(u.tintLight, params->lightTint, sizeof(params->lightTint));
  // (fewer samples on a lighter tier: the same parts drawn, each a little noisier)
  u.samples[0] = float(params->aoSamples > 0 ? std::min(params->aoSamples, 10) : 10);
  u.samples[1] = float(params->dofTaps > 0 ? std::min(params->dofTaps, 20) : 20);
  u.samples[2] = float(params->rimTaps > 0 ? std::min(params->rimTaps, 8) : 8);
  if (u.ao[0] <= 0.f && u.rim[0] <= 0.f && u.dof[0] <= 0.f && u.grade[0] <= 0.f) {
    return;
  }
  Payload payload{};
  payload.uniforms = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&u), sizeof(u));
  if (payload.uniforms.size == 0) {
    aurora::gfx::take_push_full(); // (the frame's uniforms are full: left out, not the game's next draw)
    return;
  }
  payload.color = targets.color.Get();
  payload.depth = haveDepth ? targets.depth.Get() : targets.color.Get();
  wgpuTextureViewAddRef(payload.color);
  wgpuTextureViewAddRef(payload.depth);
  if (!aurora::gfx::push_custom_draw(sDrawType, &payload, sizeof(payload))) {
    wgpuTextureViewRelease(payload.color);
    wgpuTextureViewRelease(payload.depth);
  }
}
