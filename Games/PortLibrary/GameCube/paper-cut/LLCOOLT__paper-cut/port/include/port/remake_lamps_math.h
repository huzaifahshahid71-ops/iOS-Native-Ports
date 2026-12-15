#ifndef PORT_REMAKE_LAMPS_MATH_H
#define PORT_REMAKE_LAMPS_MATH_H
// The remake look's lamps (its point and spot lights) as plain C++ (header only, no state): the lamp records the
// light pass reads, the per-pixel lamp terms of the deferred light (front and back) and of the forward draws, the
// lamp shadows (two casters at most: a point's dual paraboloid, a spot's moments, their blur and their receive), the
// dark-flame albedo recolour and the darkness filter's lit circles. The WGSL in port/settings/features/room_lamps.cpp
// mirrors these line for line; tests/port/remake_lamps_test.inc checks them against the worked pixels.
// Units: the remake room's (positions, radii); angles in degrees are FULL cone angles unless named half.
#include "port/remake_deferred_math.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace rlm {

using rdm::dot;
using rdm::len;
using rdm::mix;
using rdm::norm;
using rdm::sat;
using rdm::V3;
using rdm::v3;

constexpr float kPi = 3.14159265f;
constexpr int kMaxLamps = 512;  // the lamp list's records, at most (points first, then spots)
constexpr int kMaxCasters = 2;  // lamp shadow casters in total
constexpr int kShadowSide = 448; // each lamp shadow layer's side (texels)
constexpr int kShadowLayers = 4; // two points' front and back halves
constexpr int kDarkLights = 16;  // the darkness filter's lit circles

inline float rad(float deg) { return deg * kPi / 180.0f; }

// a lamp as its sources give it (the light file's list, its scene's colour and anim factor, the script's factors)
struct Lamp {
  bool spot = false;
  V3 pos;                       // room units
  V3 travel = {0.0f, -1.0f, 0.0f}; // a spot's beam (unit)
  V3 rgb = {1.0f, 1.0f, 1.0f};  // the colour curve, each part clamped 0..1
  float intensity = 1.0f, anim = 1.0f, subMul = 1.0f;
  float probeFactor = 1.0f;     // the probes' lightScale / lightReference when it takes it, else 1
  float inner = 1.0f, outer = 5.0f;    // radii after their clamps
  float coneIn = 20.0f, coneOut = 80.0f; // full angles (degrees)
  bool castShadow = false, back = true, noDiffuse = false, darkFlame = false, cookie = false;
  float cookieNear = 0.0f;      // the list's entry 5 as the file holds it
  int channel = 0;
  float wrap = 1.0f, spec = 1.0f;
  bool visible = true;
};
// in the list: visible, intensity, anim factor and sub-multiplier all > 0
inline bool lampLit(const Lamp& l) { return l.visible && l.intensity > 0.0f && l.anim > 0.0f && l.subMul > 0.0f; }
// k = intensity x anim x subMul x pi (x the probes' factor when it takes it)
inline float lampK(const Lamp& l) { return l.intensity * l.anim * l.subMul * kPi * l.probeFactor; }
// a table record's spot travel from its azimuth and altitude (CalcLightDirection): alt +90 straight down, az 0 to +Z
inline V3 spotTravel(float azDeg, float altDeg) {
  const float a = rad(azDeg), e = rad(altDeg);
  return norm(v3(-std::sin(a) * std::cos(e), -std::sin(e), std::cos(a) * std::cos(e)));
}
// the culling radius: the outer radius for a point; R / (2 cos^2(outer / 2)) for a spot
inline float cullRadius(bool spot, float outer, float coneOutDeg) {
  if (!spot) {
    return outer;
  }
  const float c = std::cos(rad(coneOutDeg) * 0.5f);
  return outer / std::max(2.0f * c * c, 1e-6f);
}

// one lamp record (0x70 bytes: 7 vec4s, as the shader reads it)
struct Rec {
  V3 pos;
  float invInner = 1.0f;     // +0x0c: 1 / inner (1 when inner <= 0)
  V3 axis;                   // +0x10: -travel for a spot, 0 for a point
  float isSpot = 0.0f;       // +0x1c
  float inner = 1.0f, S = 0.0f, cosIn = 1.0f, outerCos = 1.0f; // +0x20: S = 1 / (1 + (outer / inner)^2)
  V3 col;                    // +0x30: colour x k (0 with diffuse off)
  float cull = 0.0f;         // +0x3c: the culling radius
  V3 back;                   // +0x40: colour x k with back surface, else 0
  float backAdd = 0.0f;      // +0x4c: 0 (the file reader always writes false)
  int shadowType = 3;        // +0x50: slot + 1 for shadow slot 0 or 1, else 3
  int cookieSlot = 0;        // +0x54: 1..4, 0 none
  int cookieNear = 0;        // +0x58: entry 5 x 10
  int channel = 0;           // +0x5c
  float wrap = 1.0f, spec = 1.0f, dark = 0.0f; // +0x60, +0x64, +0x68
};
inline Rec record(const Lamp& l, float k, int shadowSlot, int cookieSlot) {
  Rec r;
  r.pos = l.pos;
  r.invInner = l.inner > 0.0f ? 1.0f / l.inner : 1.0f;
  r.axis = l.spot ? l.travel * -1.0f : v3(0.0f);
  r.isSpot = l.spot ? 1.0f : 0.0f;
  r.inner = l.inner;
  const float q = l.outer * r.invInner;
  r.S = 1.0f / (1.0f + q * q);
  r.cosIn = l.spot ? std::cos(rad(l.coneIn) * 0.5f) : 1.0f;
  r.outerCos = l.spot ? std::cos(rad(l.coneOut) * 0.5f) : 1.0f;
  r.col = l.rgb * (k * (l.noDiffuse ? 0.0f : 1.0f));
  r.cull = cullRadius(l.spot, l.outer, l.coneOut);
  r.back = l.back ? l.rgb * k : v3(0.0f);
  r.backAdd = 0.0f;
  r.shadowType = shadowSlot == 0 || shadowSlot == 1 ? shadowSlot + 1 : 3;
  r.cookieSlot = !l.spot && l.cookie ? cookieSlot : 0;
  r.cookieNear = int(l.cookieNear * 10.0f);
  r.channel = l.channel;
  r.wrap = l.wrap;
  r.spec = l.spec;
  r.dark = !l.spot && l.darkFlame ? 1.0f : 0.0f;
  return r;
}
// the culling sphere's centre: pos - axis x R (pos + travel x R for a spot)
inline V3 cullCentre(const Rec& r) { return r.pos - r.axis * r.cull; }

// ---- per pixel (shared by the deferred and forward programs) ----
// the fall-off: max(0, 1 / (1 + (d r)^2) - S) / (1 - S): 1 at the lamp, 0 at d >= outer
inline float att(float d, float r, float S) {
  const float x = d * r;
  return std::max(0.0f, 1.0f / (1.0f + x * x) - S) / std::max(1.0f - S, 1e-6f);
}
// the spot cone: c = sat(L . axis); 1 inside innerCos, 0 outside outerCos, ((c - co) / (ci - co))^2 between
inline float spotCone(float cRaw, float cosIn, float outerCos) {
  const float c = sat(cRaw);
  if (c >= cosIn) {
    return 1.0f;
  }
  if (c < outerCos) {
    return 0.0f;
  }
  const float t = (c - outerCos) / std::max(cosIn - outerCos, 1e-6f);
  return t * t;
}
// the wrapped diffuse: max(0, mix(nl, nlc + (1 - nlc) / (1 + r d)^2, w)); w 0 plain Lambert
inline float nlWrap(float nl, float r, float d) {
  const float nlc = std::max(nl, 0.0f);
  const float q = 1.0f + r * d;
  return nlc + (1.0f - nlc) / (q * q);
}
inline float diffTerm(float nl, float r, float d, float w) { return std::max(0.0f, mix(nl, nlWrap(nl, r, d), w)); }
// GGX D with the combined visibility, no Fresnel: a = max(rough, 0.04), a4 = a^4,
// a4 / max(4 pi (a + 0.5) LH^2 (NH^2 (a4 - 1) + 1)^2, 1e-4)
inline float dvTerm(float rough, float nh, float lh) {
  const float a = std::max(rough, 0.04f);
  const float a4 = a * a * a * a;
  const float den = nh * nh * (a4 - 1.0f) + 1.0f;
  return a4 / std::max(4.0f * kPi * (a + 0.5f) * lh * lh * den * den, 1e-4f);
}
// the pixel's inputs to the deferred lamps (room units; e-fields from its row; id the material row)
struct Px {
  V3 P, N, V;             // position, unit normal, unit toward the eye
  V3 a, dA, F0c;          // albedo, dA = a (1 - F0 e0), F0c = mix(F0, F0 a, e0)
  float F0 = 0.0f, rough = 1.0f;
  int id = 0;
  float e4 = 1.0f, e16 = 0.0f, e20 = 0.0f, e24 = 1.0f, e28 = 1.0f, e32 = 1.0f, e88 = 0.0f;
  float rt2z = 0.0f;      // the material target's z (the back term's T when e88 < 0)
};
struct Terms {
  V3 front, back;
};
inline bool outsideCull(const Rec& r, V3 P) { return len(P - cullCentre(r)) > r.cull; }
// shadowResult: x (type 0; never written), y (slot 0), z (slot 1); 1 for type 3
inline float shadowOf(int type, float x, float y, float z) {
  return type == 0 ? x : type == 1 ? y : type == 2 ? z : 1.0f;
}
// one lamp on a deferred pixel: the front term C x att x spot x mask x cookie x shadow x (diff + spec) and the back
// term B x att x spot x mask x (g e20 + e16) x T x dA x min(rec+0x4c + e32, 1). cookie: the cube's rgb x a (1: none)
inline Terms lampDeferred(const Rec& r, const Px& p, float shX, float shY, float shZ, float cookie = 1.0f) {
  Terms t{};
  if (outsideCull(r, p.P)) {
    return t;
  }
  const V3 lv = r.pos - p.P;
  const float d = len(lv);
  const V3 L = d > 0.0f ? lv * (1.0f / d) : v3(0.0f);
  const float at = att(d, r.invInner, r.S);
  const float sp = r.isSpot > 0.0f ? spotCone(dot(L, r.axis), r.cosIn, r.outerCos) : 1.0f;
  const float mask = r.channel >= 1 && (p.id == 14 || p.id == 15) ? 0.0f : 1.0f;
  const float nl = dot(p.N, L);
  const float nlc = std::max(nl, 0.0f);
  const float dt = diffTerm(nl, r.invInner, d, r.wrap);
  const V3 diff = p.dA * (p.e24 * dt / kPi);
  const V3 H = norm(p.V + L);
  const float nh = sat(dot(p.N, H)), lh = sat(dot(L, H));
  const V3 spec = p.F0c * (p.e28 * r.spec * nlc * dvTerm(p.rough, nh, lh));
  const float ck = r.cookieSlot > 0 ? cookie * (d >= float(r.cookieNear) * 0.1f ? 1.0f : 0.0f) : 1.0f;
  const float sh = shadowOf(r.shadowType, shX, shY, shZ);
  t.front = r.col * (at * sp * mask * ck * sh) * (diff + spec);
  const float tb = sat(dot(L * -1.0f, p.V));
  const float g = std::exp2(2.0f * tb - 2.0f);
  const float T = p.e88 >= 0.0f ? p.e88 : p.rt2z * (1.0f - p.e4);
  t.back = r.back * (at * sp * mask * (g * p.e20 + p.e16) * T * std::min(r.backAdd + p.e32, 1.0f)) * p.dA;
  return t;
}
// every lamp of the list on a deferred pixel; darkProgram: the dark-flame program (its dark-flame lamps add no light)
inline V3 lampsDeferred(const std::vector<Rec>& recs, const Px& p, float shY, float shZ, bool darkProgram) {
  V3 s = v3(0.0f);
  for (const Rec& r : recs) {
    if (darkProgram && r.dark > 0.5f) {
      continue;
    }
    const Terms t = lampDeferred(r, p, 1.0f, shY, shZ);
    s = s + t.front + t.back;
  }
  return s;
}
// one lamp on a forward pixel (forward/base with apply_dynamic_light): the same fall-off, cone, wrap and D_V; the
// diffuse a x e24 x diffTerm x 0.75 / pi (albedo, not dA); the specular the scalar F0 x e28 x s x nlc x D_V; no
// shadow, mask, back term, cookie or dark-flame handling
inline V3 lampForward(const Rec& r, V3 P, V3 N, V3 V, V3 a, float F0, float rough, float e24, float e28) {
  if (outsideCull(r, P)) {
    return v3(0.0f);
  }
  const V3 lv = r.pos - P;
  const float d = len(lv);
  const V3 L = d > 0.0f ? lv * (1.0f / d) : v3(0.0f);
  const float at = att(d, r.invInner, r.S);
  const float sp = r.isSpot > 0.0f ? spotCone(dot(L, r.axis), r.cosIn, r.outerCos) : 1.0f;
  const float nl = dot(N, L);
  const float nlc = std::max(nl, 0.0f);
  const float dt = diffTerm(nl, r.invInner, d, r.wrap);
  const V3 H = norm(V + L);
  const float nh = sat(dot(N, H)), lh = sat(dot(L, H));
  const V3 diff = a * (e24 * dt * 0.75f / kPi);
  const float spec = F0 * e28 * r.spec * nlc * dvTerm(rough, nh, lh);
  return r.col * (at * sp) * (diff + v3(spec));
}
inline V3 lampsForward(const std::vector<Rec>& recs, V3 P, V3 N, V3 V, V3 a, float F0, float rough, float e24,
                       float e28) {
  V3 s = v3(0.0f);
  for (const Rec& r : recs) {
    s = s + lampForward(r, P, N, V, a, F0, rough, e24, e28);
  }
  return s;
}

// ---- lamp shadows ----
// the range: far = the outer radius; near = 0.99 when far >= 1, else far - 0.01
inline float shadowNear(float far) { return far >= 1.0f ? 0.99f : far - 0.01f; }
// the casters: the lit casting lamps by squared distance to the player, at most two, then points first; slot i
inline int pickCasters(const std::vector<Lamp>& lamps, V3 player, bool dynamicShadow, int out[kMaxCasters]) {
  out[0] = out[1] = -1;
  if (!dynamicShadow) {
    return 0;
  }
  std::vector<int> c;
  for (int i = 0; i < int(lamps.size()); i++) {
    if (lampLit(lamps[size_t(i)]) && lamps[size_t(i)].castShadow) {
      c.push_back(i);
    }
  }
  std::stable_sort(c.begin(), c.end(), [&](int a, int b) {
    const V3 da = lamps[size_t(a)].pos - player, db = lamps[size_t(b)].pos - player;
    return dot(da, da) < dot(db, db);
  });
  if (c.size() > size_t(kMaxCasters)) {
    c.resize(size_t(kMaxCasters));
  }
  std::stable_sort(c.begin(), c.end(),
                   [&](int a, int b) { return !lamps[size_t(a)].spot && lamps[size_t(b)].spot; });
  for (size_t i = 0; i < c.size(); i++) {
    out[i] = c[i];
  }
  return int(c.size());
}
// slot i's first layer: a point 2i (front, the +Z half; 2i + 1 the back), a spot i (layer 1 when the pair is one
// point and one spot: the point's back layer)
inline int shadowLayer(bool spot, int slot) { return spot ? slot : 2 * slot; }
// a point caster in the lamp's frame q (the back layer: (-x, y, -z)): the paraboloid's screen xy and the moments'
// first value dn + 0.001; false: discarded (q.z / |q| < -0.02, or nearer the lamp than the clip distance)
inline bool pointCaster(V3 q, float near, float far, float clipDist, float& x, float& y, float& m1) {
  const float ld = len(q);
  if (!(ld > 0.0f) || q.z / ld < -0.02f || ld < clipDist) {
    return false;
  }
  const float k = 1.0f / std::max(1.0f + q.z / ld, 1e-6f);
  x = q.x / ld * k;
  y = q.y / ld * k;
  m1 = (ld - near) / (far - near) + 0.001f;
  return true;
}
// a spot caster in its look-at frame q (looking down -z): xy = (q.xy / Ld') / sin(outer / 2), Ld' = |q| + 0.01,
// dn = (Ld' - near) / max(far - near, 0.1); false behind the lamp
inline bool spotCaster(V3 q, float near, float far, float invSinHalf, float& x, float& y, float& dn) {
  if (q.z >= 0.0f) {
    return false;
  }
  const float ld = len(q) + 0.01f;
  x = q.x / ld * invSinHalf;
  y = q.y / ld * invSinHalf;
  dn = (ld - near) / std::max(far - near, 0.1f);
  return true;
}
// the blur (separable, horizontal then vertical, per layer): 3 bilinear taps at -4/3, 0, +4/3 texels, weights
// 6/17, 5/17, 6/17, the border white. A tap at +4/3 is 2/3 of the next texel and 1/3 of the one after
inline float blurTap(float t1, float t2) { return (2.0f / 3.0f) * t1 + (1.0f / 3.0f) * t2; }
inline float blur3(float m2, float m1, float c, float p1, float p2) {
  return (6.0f / 17.0f) * blurTap(m1, m2) + (5.0f / 17.0f) * c + (6.0f / 17.0f) * blurTap(p1, p2);
}
inline float linstep(float a, float b, float x) { return sat((x - a) / (b - a)); }
// a point's receive (VSM): 1 when dn <= mu, else linstep(0.85, 1, var / (var + (dn - mu)^2)), var = |m2 - mu^2|
inline float pointVis(float mu, float m2, float dn) {
  if (dn <= mu) {
    return 1.0f;
  }
  const float var = std::fabs(m2 - mu * mu);
  const float e = dn - mu;
  return linstep(0.85f, 1.0f, var / std::max(var + e * e, 1e-30f));
}
// its output: mix(1 - darkness / 100, 1, sat(vis + (|P - Lp| / (far - near))^4 + sat(N . (P - Lp) / |P - Lp|)))
inline float pointShadow(float vis, V3 P, V3 Lp, V3 N, float near, float far, float darkness) {
  const V3 dv = P - Lp;
  const float dl = len(dv);
  const float k = dl / (far - near);
  const float f = dl > 0.0f ? sat(dot(N, dv * (1.0f / dl))) : 0.0f;
  return mix(1.0f - darkness / 100.0f, 1.0f, sat(vis + k * k * k * k + f));
}
// the point lookup: P'' = P + 0.5 N in the lamp's frame; the front layer when dir.z > 0; uv = dir.xy / (1 + |dir.z|)
// (x mirrored on the back layer) as -1..1; dn = (|Pl| - near) / (far - near)
inline void pointLookup(V3 pl, float near, float far, bool& backLayer, float& x, float& y, float& dn) {
  const float l = std::max(len(pl), 1e-6f);
  const V3 d = pl * (1.0f / l);
  backLayer = !(d.z > 0.0f);
  const float k = 1.0f / (1.0f + std::fabs(d.z));
  x = (backLayer ? -d.x : d.x) * k;
  y = d.y * k;
  dn = (l - near) / (far - near);
}
// a spot's receive: p = var / (var + (dn - mu)^2) (1 when dn <= mu); vis = sat((p - 0.5) x 2)
inline float spotVis(float mu, float m2, float dn) {
  float p = 1.0f;
  if (dn > mu) {
    const float var = std::fabs(m2 - mu * mu);
    const float e = dn - mu;
    p = var / std::max(var + e * e, 1e-30f);
  }
  return sat((p - 0.5f) * 2.0f);
}
inline float spotShadow(float vis, float darkness) { return mix(1.0f - darkness / 100.0f, 1.0f, vis); }
// the spot lookup (no normal offset; in front only): rr = |Pl| + 0.01, xy = Pl.xy / rr x scale (-1..1),
// dn = (|Pl| - bias - near) / (far - near)
inline bool spotLookup(V3 pl, float near, float far, float invSinHalf, float bias, float& x, float& y, float& dn) {
  if (pl.z >= 0.0f) {
    return false;
  }
  const float l = len(pl);
  const float rr = l + 0.01f;
  x = pl.x / rr * invSinHalf;
  y = pl.y / rr * invSinHalf;
  dn = (l - bias - near) / (far - near);
  return true;
}
// the receive target is RGBA8: each channel kept to 1/255
inline float unorm8(float x) { return std::round(sat(x) * 255.0f) / 255.0f; }

// ---- the dark flame (the dark-flame programs) ----
struct DarkFlame {
  float S = 0, V = 0, R = 0, G = 0, B = 0;
  float wS[2] = {0.5f, 0.5f}, wV[2] = {0.5f, 0.5f}, wR[2] = {0.5f, 0.5f}, wG[2] = {0.5f, 0.5f}, wB[2] = {0.5f, 0.5f};
  V3 bright;
  float intensity = 0;
};
// the CPU's weights: org / (org + spc), spc / (org + spc); both 0.5 when org + spc < 1 (integers)
inline void dfWeights(int org, int spc, float w[2]) {
  if (org + spc < 1) {
    w[0] = w[1] = 0.5f;
    return;
  }
  w[0] = float(org) / float(org + spc);
  w[1] = float(spc) / float(org + spc);
}
// one lamp's share of the recolour weight: mean(C) / pi x dark x att x spot x max(0, mix(nl, nlWrap, w)), none on
// the paper characters (14, 15); no shadow, no albedo
inline float dfLampWeight(const Rec& r, V3 P, V3 N, int id) {
  if (r.dark < 0.5f || id == 14 || id == 15 || outsideCull(r, P)) {
    return 0.0f;
  }
  const V3 lv = r.pos - P;
  const float d = len(lv);
  const V3 L = d > 0.0f ? lv * (1.0f / d) : v3(0.0f);
  const float at = att(d, r.invInner, r.S);
  const float sp = r.isSpot > 0.0f ? spotCone(dot(L, r.axis), r.cosIn, r.outerCos) : 1.0f;
  return (r.col.x + r.col.y + r.col.z) / 3.0f / kPi * at * sp * diffTerm(dot(N, L), r.invInner, d, r.wrap);
}
// the recoloured albedo A' = mix(A, R x bright, amt), amt = min(min(w, 1) x intensity, 1)
inline V3 dfRecolour(V3 A, float w, const DarkFlame& df) {
  const float amt = std::min(std::min(w, 1.0f) * df.intensity, 1.0f);
  const float vmax = std::max(A.x, std::max(A.y, A.z)), vmin = std::min(A.x, std::min(A.y, A.z));
  const float sa = vmax > 0.0f ? (vmax - vmin) / vmax : 0.0f;
  const float s2 = sa * df.wS[0] + df.S * df.wS[1];
  const float v2 = vmax * df.wV[0] + df.V * df.wV[1];
  const V3 C = v3(A.x * df.wR[0] + df.R * df.wR[1], A.y * df.wG[0] + df.G * df.wG[1], A.z * df.wB[0] + df.B * df.wB[1]);
  const float M = std::max(C.x, std::max(C.y, C.z)), m = std::min(C.x, std::min(C.y, C.z));
  const float k = M != m ? M * s2 / (M - m) : 0.0f;
  const V3 D = v3(M) + (C - v3(M)) * k;
  const float md = std::max(D.x, std::max(D.y, D.z));
  const V3 R = md < 1e-4f ? D : D * (v2 / md);
  return mix(A, R * df.bright, amt);
}

// ---- the darkness filter (mode 7) ----
// one lit circle: customFade off: sat((1 / (1 + d^2 / Rl^2) - 0.5) / 0.5); on: u = sat((d - fadeWidth) /
// (Rl - fadeWidth)), 1 - (u^2 (3 - 2u))^fadeExp
inline float darkLight(float d, float rl, bool customFade, float fadeWidth, float fadeExp) {
  if (!customFade) {
    return sat((1.0f / (1.0f + d * d / std::max(rl * rl, 1e-12f)) - 0.5f) / 0.5f);
  }
  const float u = sat((d - fadeWidth) / (rl - fadeWidth));
  return 1.0f - std::pow(u * u * (3.0f - 2.0f * u), fadeExp);
}
// acc = max(l, acc) x lightIntensity on every light; out = mix(base, lit, acc)
inline float darkAcc(const float* l, int n, float lightIntensity) {
  float acc = 0.0f;
  for (int i = 0; i < n; i++) {
    acc = std::max(l[i], acc) * lightIntensity;
  }
  return acc;
}
inline V3 darkOut(V3 base, float lit, float acc) { return mix(base, v3(lit), acc); }

} // namespace rlm

#endif
