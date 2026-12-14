#ifndef PORT_REMAKE_COAT_MATH_H
#define PORT_REMAKE_COAT_MATH_H
// The remake look's coatings and character images: every per-pixel formula as plain C++ (header only, no state).
// - the anisotropic coating (the remake's DeferredCoating pass, shader type 0x11): the save blocks, coins, star
//   stones, locks and flow blocks shaded specular-only over their lit pixels (room_coating.cpp's WGSL mirrors these
//   line for line);
// - the character image renders (the remake's combineAlbedo cores): the paper characters' lit image (the partner and
//   NPC front reflection image), its fast sRGB encode and the cores' ortho texel mapping;
// - the soap-film bubble (the remake's AuroraFilm pass, bubble_blower materials): its billboard, wobble, aurora uv,
//   colour noise and combine.
// tests/port/remake_coat_test.inc checks them against the stated worked numbers.
#include "port/remake_deferred_math.h"

#include <algorithm>
#include <cmath>

namespace rcoatm {

using rdm::cross;
using rdm::dot;
using rdm::len;
using rdm::mix;
using rdm::norm;
using rdm::sat;
using rdm::V3;
using rdm::v3;

constexpr float kPi = 3.14159265f;

inline V3 neg(V3 a) { return {-a.x, -a.y, -a.z}; }
inline V3 sat3(V3 a) { return {sat(a.x), sat(a.y), sat(a.z)}; }
inline V3 reflect(V3 i, V3 n) { return i - n * (2.0f * dot(n, i)); }

// ---- the coating (aniso_coating) ----
// the program's acos: sqrt(1 - |x|) (1.5707288 + |x| (-0.2121144 + |x| (-0.0187293))), mirrored by pi for x < 0
inline float acosPoly(float x) {
  const float ax = std::min(std::fabs(x), 1.0f);
  const float r = std::sqrt(1.0f - ax) * (1.5707288f + ax * (-0.2121144f + ax * -0.0187293f));
  return x < 0.0f ? kPi - r : r;
}
// v turned about the unit axis k by a radians (right-handed)
inline V3 rotAbout(V3 v, V3 k, float a) {
  const float c = std::cos(a), s = std::sin(a);
  return v * c + cross(k, v) * s + k * (dot(k, v) * (1.0f - c));
}

// the coated mesh's data map d: F0 = d.x a, r = 1 - d.y (roughness), s = d.z (signed anisotropy), w = d.w (the
// iso -> aniso mix)
struct Data {
  float dx = 0, dy = 0, dz = 0, dw = 0;
};

// the tangent: t0 = normalize(T); with a tangent map m (its x, y in -1..1) t = normalize(T m.x + B m.y + n sqrt(sat(1 -
// m.x^2 - m.y^2))), B = (n x t0) T.w
inline V3 coatTangent(V3 T, float tw, V3 n, bool hasMap, float mx, float my) {
  const V3 t0 = norm(T);
  if (!hasMap) {
    return t0;
  }
  const V3 b = cross(n, t0) * tw;
  return norm(t0 * mx + b * my + n * std::sqrt(sat(1.0f - mx * mx - my * my)));
}

// the fake view: A = FakeViewIntensity pi/2; at A >= 0.001, wgt = 1 - sat(theta / A), Vr = V turned about -t0 by
// (A - theta), Vf = mix(V, Vr, wgt); else Vf = V
inline V3 fakeView(V3 n, V3 v, V3 t0, float fakeViewIntensity) {
  const float A = fakeViewIntensity * kPi * 0.5f;
  if (A < 0.001f) {
    return v;
  }
  const float th = acosPoly(dot(n, v));
  const float wgt = 1.0f - sat(th / A);
  const V3 vr = rotAbout(v, neg(t0), A - th);
  return mix(v, vr, wgt);
}

// the roughness: rc = max(r, 0.04), alpha = rc^2, alpha_t = max(alpha (1 + s), 0.002), alpha_b = max(alpha (1 - s), 0.002)
struct Alphas {
  float a = 0, at = 0, ab = 0;
};
inline Alphas coatAlphas(float r, float s) {
  const float rc = std::max(r, 0.04f);
  const float a = rc * rc;
  return {a, std::max(a * (1.0f + s), 0.002f), std::max(a * (1.0f - s), 0.002f)};
}

// Schlick with f90 = sat(25 F0.g) for every channel
inline V3 coatFresnel(V3 f0, float vh) {
  const float f90 = sat(25.0f * f0.y);
  const float k = std::pow(sat(1.0f - vh), 5.0f);
  return f0 + (v3(f90) - f0) * k;
}

// the anisotropic GGX lobe (Filament's): a2 = at ab, w2 = a2 / |(ab H.t, at H.b, a2 n.H)|^2, D = a2 w2^2 / pi;
// lambdaV = |(at Vf.t, ab Vf.b, NV')|, lambdaL = |(at L.t, ab L.b, NL')|, Vis = sat(0.5 / (NL' lambdaV + NV' lambdaL));
// NL' = sat(n.L) + 1e-5, NV' = sat(|n.Vf|) + 1e-5
inline float anisoD(V3 n, V3 t, V3 b, V3 h, float at, float ab) {
  const float a2 = at * ab;
  const V3 q = v3(ab * dot(h, t), at * dot(h, b), a2 * dot(n, h));
  const float w2 = a2 / std::max(dot(q, q), 1e-20f);
  return a2 * w2 * w2 / kPi;
}
inline float anisoVis(V3 n, V3 t, V3 b, V3 vf, V3 l, float at, float ab) {
  const float nl = sat(dot(n, l)) + 1e-5f;
  const float nv = sat(std::fabs(dot(n, vf))) + 1e-5f;
  const float lv = len(v3(at * dot(vf, t), ab * dot(vf, b), nv));
  const float ll = len(v3(at * dot(l, t), ab * dot(l, b), nl));
  return sat(0.5f / (nl * lv + nv * ll));
}
// the sun's aniso specular: sat(D Vis F DSI) max(0, n.L) sunColour (sunColour = Env1, the colour x pi); no shadow
inline V3 anisoSun(V3 n, V3 t, V3 b, V3 vf, V3 l, V3 f0, const Alphas& al, float dsi, V3 sunColour) {
  const V3 h = norm(vf + l);
  const float d = anisoD(n, t, b, h, al.at, al.ab);
  const float vis = anisoVis(n, t, b, vf, l, al.at, al.ab);
  const V3 f = coatFresnel(f0, dot(vf, h));
  return sat3(f * (d * vis * dsi)) * std::max(0.0f, dot(n, l)) * sunColour;
}

// the isotropic sun lobe: D = alpha^2 / (pi ((n.H)^2 (alpha^2 - 1) + 1)^2), Vis = 0.5 / (NV' (alpha + NL' (1 - alpha)) +
// NL' (alpha + NV' (1 - alpha))); sat(D Vis F) nlc (the tint mix(1, a, e72) applied by the caller) sunColour
inline V3 isoSun(V3 n, V3 vf, V3 l, V3 f0, float alpha, V3 sunColour) {
  const V3 h = norm(vf + l);
  const float nh = dot(n, h);
  const float a2 = alpha * alpha;
  const float den = nh * nh * (a2 - 1.0f) + 1.0f;
  const float d = a2 / (kPi * den * den);
  const float nl = sat(dot(n, l)) + 1e-5f;
  const float nv = sat(std::fabs(dot(n, vf))) + 1e-5f;
  const float vis = 0.5f / (nv * (alpha + nl * (1.0f - alpha)) + nl * (alpha + nv * (1.0f - alpha)));
  const V3 f = coatFresnel(f0, dot(vf, h));
  return sat3(f * (d * vis)) * std::max(0.0f, dot(n, l)) * sunColour;
}

// the aniso IBL's bent normal: aDir = b if s >= 0 else t; bent = (aDir x Vf) x aDir; Nb = normalize(mix(n, bent, |s|))
inline V3 bentNormal(V3 n, V3 t, V3 b, V3 vf, float s) {
  const V3 adir = s >= 0.0f ? b : t;
  const V3 bent = cross(cross(adir, vf), adir);
  return norm(mix(n, bent, std::fabs(s)));
}
// the reflection: reflect(-Vf, N), or -Vf if Vf.N <= 0
inline V3 coatReflect(V3 nn, V3 vf) { return dot(vf, nn) <= 0.0f ? neg(vf) : reflect(neg(vf), nn); }
// the dominant direction's weight (1 - r^2)(sqrt(1 - r^2) + r^2)
inline float dominantW(float r) {
  const float r2 = r * r;
  return (1.0f - r2) * (std::sqrt(1.0f - r2) + r2);
}
// D1 = mix(N, R, the weight) (not normalised: the cube reads a direction)
inline V3 dominantDir(V3 nn, V3 vf, float r) { return mix(nn, coatReflect(nn, vf), dominantW(r)); }
// the metal cube's turn (degrees as radians): about X by V (y' = y cos V + z sin V, z' = z cos V - y sin V), then
// about Y by H; looked up at (x', y', -z')
inline V3 metalLookup(V3 d, float h, float v) {
  const float cv = std::cos(v), sv = std::sin(v);
  const float y1 = d.y * cv + d.z * sv;
  const float z1 = d.z * cv - d.y * sv;
  const float ch = std::cos(h), sh = std::sin(h);
  const float x2 = d.x * ch + z1 * sh;
  const float z2 = z1 * ch - d.x * sh;
  return v3(x2, y1, -z2);
}
// the cube's radLight into L1: cube e48 mix(1, tint, e72) x Env12 (no own cube; the caller's mul holds Env12 and the
// exposure), then desaturated by e68 (0.33 weights)
inline V3 coatL1(V3 cube, V3 mul, float e48, V3 tintMix, float e68) {
  const V3 l1 = cube * mul * tintMix * e48;
  return mix(l1, v3(0.33f * (l1.x + l1.y + l1.z)), e68);
}
// the split sum with the multi-scatter compensation: L1 (A + F0 (B - A)) (1 + F0 (1/B - 1))
inline V3 coatEnergy(V3 f0, float A, float B) { return v3(A) + f0 * (B - A); }
inline V3 coatMs(V3 f0, float B) { return v3(1.0f) + f0 * (1.0f / std::max(B, 1e-4f) - 1.0f); }
inline V3 coatIbl(V3 l1, V3 f0, float A, float B) { return l1 * coatEnergy(f0, A, B) * coatMs(f0, B); }

// the sweep: cycle = LoopTime + HighLightTime, tm = time mod cycle, hl = (tm >= LoopTime) param_0f; u = max(0, tm -
// LoopTime) / HighLightTime, ang = Start + (End - Start) frac(u) degrees; p1 = sat(Vf.(M n))^16 with M = -Rot(axis
// (1, 1, 0)/sqrt 2, -ang), p2 = sat(Vf.(-Rot(ang) (1, 0, 0)))^16 (the same axis); out = base (1 + hl p1)(1 + hl p2)
struct Sweep {
  float loopTime = 1.5f, highLightTime = 1.5f, startAngle = 0.0f, endAngle = 360.0f, param0f = 0.0f;
};
inline float sweepHl(const Sweep& s, float time, float& angDeg) {
  const float cycle = std::max(s.loopTime + s.highLightTime, 1e-6f);
  const float tm = std::fmod(std::max(time, 0.0f), cycle);
  const float on = tm >= s.loopTime ? 1.0f : 0.0f;
  const float u = std::max(0.0f, tm - s.loopTime) / std::max(s.highLightTime, 1e-6f);
  angDeg = s.startAngle + (s.endAngle - s.startAngle) * (u - std::floor(u));
  return on * s.param0f;
}
inline float sweepMul(const Sweep& s, float time, V3 n, V3 vf) {
  float ang = 0.0f;
  const float hl = sweepHl(s, time, ang);
  if (hl == 0.0f) {
    return 1.0f;
  }
  const float rad = ang * 0.0174532925f;
  const V3 ax = norm(v3(1.0f, 1.0f, 0.0f));
  const V3 mn = neg(rotAbout(n, ax, -rad));
  const V3 x1 = neg(rotAbout(v3(1.0f, 0.0f, 0.0f), ax, rad));
  const float p1 = std::pow(sat(dot(vf, mn)), 16.0f);
  const float p2 = std::pow(sat(dot(vf, x1)), 16.0f);
  return (1.0f + hl * p1) * (1.0f + hl * p2);
}

// ---- the character image renders (combineAlbedo) ----
// the fast linear-to-sRGB encode (pera_combine, effects bit 128): 0.662002687 x^1/2 + 0.684122086 x^1/4 - 0.3235836
// x^1/8 - 0.0225411 x
inline float fastSrgb(float x) {
  x = std::max(x, 0.0f);
  const float s1 = std::sqrt(x), s2 = std::sqrt(s1), s3 = std::sqrt(s2);
  return 0.662002687f * s1 + 0.684122086f * s2 - 0.3235836f * s3 - 0.0225411f * x;
}
// the paper wrap: nlc + e44 ((0.5 nlc + 0.5)^2 - nlc)
inline float peraWrap(float nlc, float e44) {
  const float h = 0.5f * nlc + 0.5f;
  return nlc + e44 * (h * h - nlc);
}
// the partner / NPC image's lit colour (pera_combine_shading): sun = a Env1 (1/pi)(1 - e44/4) e24 wrap F_sun; GI = a
// S(probe) Env1.w e60; ambient a Env2; diffuse IBL a cube Env11 F_ibl; self a max(E, emission.x); lit = sun + self +
// e24 (GI + ambient + diffuse IBL); out = mix(a e40, lit, e36). No specular IBL, no lobe, no lamps (stored linear)
struct PeraIn {
  V3 a;
  float nlc = 0, e24 = 1, e36 = 1, e40 = 0, e44 = 0.5f, e60 = 0.85f;
  V3 env1;          // the sun colour x pi
  float fSun = 1;   // F_sun
  V3 giIrr;         // S(probe irrad), after the saturation
  float env1w = 1;  // the probes' gain
  V3 ambient;       // Env2
  V3 iblIrr;        // cube30 x Env11
  float fIbl = 1;
  float self = 0;   // max(E, emission.x)
};
inline V3 peraCombineLit(const PeraIn& in) {
  const V3 sun = in.a * in.env1 * ((1.0f / kPi) * (1.0f - in.e44 / 4.0f) * in.e24 * peraWrap(in.nlc, in.e44) * in.fSun);
  const V3 gi = in.a * in.giIrr * (in.env1w * in.e60);
  const V3 amb = in.a * in.ambient;
  const V3 ibl = in.a * in.iblIrr * in.fIbl;
  const V3 self = in.a * in.self;
  const V3 lit = sun + self + (gi + amb + ibl) * in.e24;
  return mix(in.a * in.e40, lit, in.e36);
}
// a core's ortho mapping: the volume w x h about its centre (cx, cy), size px; a model point (x, y) to (u, v) (v 0 at
// the top), Flip u -> 1 - u
inline void coreUv(float x, float y, float w, float h, float cx, float cy, bool flip, float& u, float& v) {
  u = 0.5f + (x - cx) / w;
  v = 0.5f - (y - cy) / h;
  if (flip) {
    u = 1.0f - u;
  }
}
// the core's size by its owner: 256 the player, 128 NPCs and partners, 0 (none) items and others
inline int coreSize(bool player, bool npc) { return player ? 256 : npc ? 128 : 0; }
// SlitModelCtrl's volumes by mode: 0 slit 5 x 5.8, 1 bellows 4.25 x 4.25, 2 party change and roll 5 x 5.382
inline void slitVolume(int mode, float& w, float& h) {
  w = mode == 1 ? 4.25f : 5.0f;
  h = mode == 0 ? 5.8f : mode == 1 ? 4.25f : 5.382f;
}

// ---- the soap-film bubble (bubble_blower) ----
// the facing basis: F = normalize(E - O), R = normalize(F.z, 0, -F.x) (horizontal), U = normalize(F x R)
struct Basis {
  V3 r, u, f;
};
inline Basis bubbleBasis(V3 eye, V3 origin) {
  Basis b;
  b.f = norm(eye - origin);
  b.r = norm(v3(b.f.z, 0.0f, -b.f.x));
  b.u = norm(cross(b.f, b.r));
  return b;
}
// the wobble: n_p = normalize(P_o + 0.01); phi1 = 0.7071 (n.y + n.z) + t ShapeNoiseZ + e0, phi2 = 0.7071 (n.x + n.y) +
// t ShapeNoiseZ + e0; wk = 0.2 ShapeNoiseX (0.5 sin phik + 0.5 sin 2 phik); x' = x + y tan w1, y' = y + x tan w2
// (ShapeNoiseY never read)
inline void bubbleShear(V3 po, float time, float shapeX, float shapeZ, float e0, float& xs, float& ys) {
  const V3 np = norm(po + v3(0.01f));
  const float p1 = 0.7071068f * (np.y + np.z) + time * shapeZ + e0;
  const float p2 = 0.7071068f * (np.x + np.y) + time * shapeZ + e0;
  const float w1 = 0.2f * shapeX * (0.5f * std::sin(p1) + 0.5f * std::sin(2.0f * p1));
  const float w2 = 0.2f * shapeX * (0.5f * std::sin(p2) + 0.5f * std::sin(2.0f * p2));
  xs = po.x + po.y * std::tan(w1);
  ys = po.y + po.x * std::tan(w2);
}
// the world position P = O + R (sx x') + U (sy y') + F P_o.z
inline V3 bubblePos(const Basis& b, V3 origin, float sx, float sy, float xs, float ys, float pz) {
  return origin + b.r * (sx * xs) + b.u * (sy * ys) + b.f * pz;
}
// the aurora u: theta = acos(-d.y) in degrees (the program's acos), 360 - theta when d.x < 0; sat(min(theta / 360,
// 0.9999))
inline float auroraU(float dx, float dy) {
  float th = acosPoly(-dy) * 57.29578f;
  if (dx < 0.0f) {
    th = 360.0f - th;
  }
  return sat(std::min(th / 360.0f, 0.9999f));
}
// the colour noise's hash fract(sin(12.9898 x + 78.233 y + 56.787 z) 43758.5469)
inline float bubbleHash(float x, float y, float z) {
  const float s = std::sin(12.9898f * x + 78.233f * y + 56.787f * z) * 43758.5469f;
  return s - std::floor(s);
}
// value noise: the hash at the 8 corners of floor(q), smoothstep weights 3t^2 - 2t^3
inline float valueNoise(V3 q) {
  const float fx = std::floor(q.x), fy = std::floor(q.y), fz = std::floor(q.z);
  auto sm = [](float t) { return t * t * (3.0f - 2.0f * t); };
  const float tx = sm(q.x - fx), ty = sm(q.y - fy), tz = sm(q.z - fz);
  float c[8];
  for (int i = 0; i < 8; i++) {
    c[i] = bubbleHash(fx + float(i & 1), fy + float((i >> 1) & 1), fz + float(i >> 2));
  }
  const float x0 = mix(c[0], c[1], tx), x1 = mix(c[2], c[3], tx), x2 = mix(c[4], c[5], tx), x3 = mix(c[6], c[7], tx);
  return mix(mix(x0, x1, ty), mix(x2, x3, ty), tz);
}
// fbm = (32 vn(q) + 16 vn(2q) + 8 vn(4q) + 4 vn(8q) + 2 vn(16q)) / 63
inline float bubbleFbm(V3 q) {
  return (32.0f * valueNoise(q) + 16.0f * valueNoise(q * 2.0f) + 8.0f * valueNoise(q * 4.0f) +
          4.0f * valueNoise(q * 8.0f) + 2.0f * valueNoise(q * 16.0f)) /
         63.0f;
}
// the aurora v: time AnmScale + fbm ColorNoiseY + r (0.5 + 0.5 / sx) Repeat + e0
inline float auroraV(float time, float anmScale, float fbm, float colorNoiseY, float r, float sx, float repeat, float e0) {
  return time * anmScale + fbm * colorNoiseY + r * (0.5f + 0.5f / sx) * repeat + e0;
}
// the combine: rgb = diffuse (Env11 cube30 + Env1.w G'') + max(0, N.L) diffuse LC / pi + Sibl / max(alpha, 1e-4) +
// Ssun / max(alpha, 0.01)
inline V3 bubbleCombine(V3 diffuse, V3 iblIrr, V3 gi, float nl, V3 lc, V3 sibl, V3 ssun, float alpha) {
  return diffuse * (iblIrr + gi) + diffuse * lc * (std::max(0.0f, nl) / kPi) + sibl * (1.0f / std::max(alpha, 1e-4f)) +
         ssun * (1.0f / std::max(alpha, 0.01f));
}

} // namespace rcoatm

#endif
