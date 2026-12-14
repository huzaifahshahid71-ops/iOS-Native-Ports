#ifndef PORT_REMAKE_DEFERRED_MATH_H
#define PORT_REMAKE_DEFERRED_MATH_H
// The remake look's deferred path: every per-pixel formula as plain C++ (header only, no state). The WGSL of the
// G-buffer pass (port/settings/hd/remake_deferred.cpp) and of the light pass (port/settings/features/
// room_deferred.cpp) mirror these line for line; tests/port/remake_deferred_test.cpp checks them against the worked
// numbers of the lighting notes. Rule tags in the comments: Qn = the lighting notes' answer n; "2.2" etc. = the rooms
// behaviour notes' sections; "I-n.n" = the integration rules.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace rdm {

struct V3 {
  float x = 0, y = 0, z = 0;
};
inline V3 v3(float a) { return {a, a, a}; }
inline V3 v3(float a, float b, float c) { return {a, b, c}; }
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline V3 operator*(float s, V3 a) { return a * s; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) {
  const float l = len(a);
  return l > 0 ? a * (1.0f / l) : a;
}
inline float sat(float x) { return std::clamp(x, 0.0f, 1.0f); }
inline float mix(float a, float b, float t) { return a + (b - a) * t; }
inline V3 mix(V3 a, V3 b, float t) { return a + (b - a) * t; }
inline V3 mix(V3 a, V3 b, V3 t) { return a + (b - a) * t; }
inline float smoothstep(float e0, float e1, float x) {
  const float t = sat((x - e0) / (e1 - e0));
  return t * t * (3.0f - 2.0f * t);
}
// luminance (Rec. 709 weights: the lighting notes' worked Y values)
inline float lumY(V3 c) { return 0.2126f * c.x + 0.7152f * c.y + 0.0722f * c.z; }

// ---- colour encodings (Q1, Q18, I-7.1) ----
// sRGB decode of an 8-bit-normalised value: what a *UnormSrgb texture view returns
inline float srgbDecode(float c) {
  return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
}
inline float srgbEncode(float l) {
  l = sat(l);
  return l <= 0.0031308f ? l * 12.92f : 1.055f * std::pow(l, 1.0f / 2.4f) - 0.055f;
}
inline float byteDecode(int b) { return srgbDecode(float(b) / 255.0f); }

// ---- G-buffer packing (Q18, DECOMP_Q18 encodings) ----
// t1: the view-space normal's spheremap of |z|: xy / sqrt(8|z| + 8) + 0.5; the z sign in the 2-bit alpha (0 = negative)
struct T1 {
  float r, g, b, a;
};
inline T1 packNormal(V3 n, float emissionX) {
  const float az = std::fabs(n.z);
  const float k = 1.0f / std::sqrt(8.0f * az + 8.0f);
  return {n.x * k + 0.5f, n.y * k + 0.5f, sat(0.1f * emissionX), n.z < 0.0f ? 0.0f : 1.0f};
}
// t1's 2-bit alpha (Q18, Q30-4): the normal's z sign (>= 0.5 non-negative) and the after-reflection bit (1/3, 2/3)
inline float packT1a(bool zNeg, bool ar) { return zNeg ? (ar ? 1.0f / 3.0f : 0.0f) : (ar ? 2.0f / 3.0f : 1.0f); }
inline bool t1aAr(float a) { return a > 0.1f && a < 0.9f; }
inline V3 unpackNormal(const T1& t) {
  const float ex = t.r - 0.5f, ey = t.g - 0.5f;
  const float az = std::clamp(1.0f - 8.0f * (ex * ex + ey * ey), 0.0f, 1.0f);
  const float s = std::sqrt(8.0f * az + 8.0f);
  return {ex * s, ey * s, t.a < 0.5f ? -az : az};
}
inline float unpackEmission(const T1& t) { return t.b; } // e = 0.1 x emission.x (2.2 step 7 multiplies by 10)

// t2 (Q16, Q18): R = linear _d0.r (F0), G = 1 - linear _d0.g (roughness), B = 1 - linear _m0.g, A = row / 255
struct T2 {
  float f0, rough, b, row;
};
inline T2 packT2(float d0r, float d0g, float m0g, int row, bool edgePixel) {
  if (edgePixel) { // (Q20c: edge pixels R 0, G 1; B and A unchanged)
    return {0.0f, 1.0f, 1.0f - m0g, float(row) / 255.0f};
  }
  return {d0r, 1.0f - d0g, 1.0f - m0g, float(row) / 255.0f};
}
inline int unpackRow(float a) { return int(a * 255.0f + 1e-3f); } // (Q16: row id = trunc(t2.w x 255))
// the Dummy _d0 (BC7 sRGB texels 25, 25): F0 0.0097, roughness 0.990 (Q16)
inline T2 dummyT2(float m0g, int row) { return packT2(byteDecode(25), byteDecode(25), m0g, row, false); }

// ---- material rows (Q16, Q20a, 12.2a) ----
struct RowIn {
  int useExtra = 0;    // the material's use_extra option
  int colcorNo = 0;    // render info ext_colcorNo
  bool metalMask = false;
  bool applyBloomOff = false; // apply_bloom "0"
  bool starstone = false;     // user data "starstone"
  bool specularIbl = false;   // user data "SpecularIBL"
  int ownRow = -1;            // the room's own-row ring slot (30+) when it has one
  bool chara = false;
  bool charaSelfLit = false;  // row 15 for self-lit materials, else 14 (Q21-9)
};
inline int rowId(const RowIn& in) {
  if (in.chara) {
    return in.charaSelfLit ? 15 : 14;
  }
  if (in.starstone) {
    return 16;
  }
  if (in.useExtra >= 2 || in.specularIbl) {
    return in.ownRow >= 30 ? in.ownRow : 0;
  }
  const int type = in.useExtra != 0 ? in.colcorNo : 0;
  const int v = in.metalMask ? 1 : in.applyBloomOff ? 2 : 0;
  return type * 3 + v;
}
// the bloom mask's rows (e8, Q21-9): 2, 5, 6, 7, 8, 11, 14, 16, 17, 20, 23, 26, 29 (not 15)
inline bool rowBloomMasked(int row) {
  switch (row) {
  case 2: case 5: case 6: case 7: case 8: case 11: case 14: case 16: case 17: case 20: case 23: case 26: case 29:
    return true;
  default:
    return false;
  }
}
// rows that ignore the baked shadow (e4 = 0, Q22-2): 12, 13, 21-26
inline bool rowBakeShadow(int row) { return !(row == 12 || row == 13 || (row >= 21 && row <= 26)); }
// a row's light-pass fields (Q22(2)): the base values, metal on i mod 3 = 1 (every fixed row's column agrees), bake
// off on the no-bake rows, the bloom mask's rows; id 0 the built-in values (the same here). Per-frame rows (9/10's
// tint, 14/15's pera values) and rows 6/18/20's s rule are filled over these by the caller
struct Row {
  float metal = 0, bake = 1, bloomMask = 0, overall = 1;
  float ratio = 1, unlit = 1, h = 0, giScale = 1;
  float add[3] = {0, 0, 0};
};
inline Row rowBase(int i) {
  Row r;
  if (i <= 0 || i >= 30) {
    return r; // (id 0: built in; own rows 30+: their own ext values, base until read)
  }
  r.metal = i % 3 == 1 ? 1.0f : 0.0f;
  r.bake = rowBakeShadow(i) ? 1.0f : 0.0f;
  r.bloomMask = rowBloomMasked(i) ? 1.0f : 0.0f;
  return r;
}
// the shadow decal (Q25a): its value g = 1 - a (1 - tex.r), a = tex.a x opacity x r0; the realtime shadow's x =
// min(Vrt, g) stands for Vrt in V_sun, V_ibl and the specular IBL's shadow (never GI, ambient, emission, add, lamps,
// AO; not gated by e4)
inline float shadowDecalG(float a, float texR) { return 1.0f - a * (1.0f - texR); }

// a light decal's add into the HDR frame (Q26a): tex_c x I x tex.a x opacity x r0 x dA_c x e24 x Sh x AO, facing 1;
// dA = albedo (1 - F0 e0); Sh = clamp(1 - s (1 - min(Vg, x))), Vg = 1 + e4 (Vb - 1), Vb = min(1, (1 - t2.b) / (1 - W));
// AO = min(w, O) (no aoAlbedoMix). Before the exposure
inline float lightDecalSh(float s, float t2b, float W, float e4, float x) {
  const float vb = std::min(1.0f, (1.0f - t2b) / std::max(1.0f - W, 1e-6f));
  const float vg = 1.0f + e4 * (vb - 1.0f);
  return sat(1.0f - s * (1.0f - std::min(vg, x)));
}
inline V3 lightDecalAdd(V3 tex, float texA, float I, float opacity, float r0, V3 albedo, float f0, float e0, float e24,
                        float sh, float w, float O) {
  const V3 dA = albedo * (1.0f - f0 * e0);
  return tex * dA * (I * texA * opacity * r0 * e24 * sh * std::min(w, O));
}

// the bake's visibility through the row's e4: Vbake = 1 + bake x (min(s, 1) - 1)
inline float rowVbake(float bake, float s) { return 1.0f + bake * (std::min(s, 1.0f) - 1.0f); }
// the diffuse albedo: a (1 - F0) on metal rows, a elsewhere (Q22(2) metal)
inline V3 diffuseAlbedo(V3 a, float f0, float metal) { return metal > 0.5f ? a * (1.0f - f0) : a; }

// a fixed row's specular fields (Q16, Q22(2) table): the tint e48..56 (specularGroupIntensity by type mod 4, white on
// the forced rows) and the desaturation e68 ((ToGray0, ToGray1, 0, 0) by type mod 4); the custom rows 27-29 as type
// 0; neon 9/10 by the scene params (0 in every set); characters 14/15 forced white, TG0. Rows 7, 8, 16-20 (items,
// starstone, effects) are not the room's G-buffer's: their item / effect keys are not read here
bool rowWhiteTint(int row);
inline void rowSpec(int i, const float group[4], const float gray[2], float& tint, float& desat) {
  tint = 1.0f;
  desat = 0.0f;
  if (i <= 0 || i >= 30) {
    desat = i <= 0 ? gray[0] : 0.0f; // (id 0: forced white, TG0; own rows: their own ext values)
    return;
  }
  if (i == 9 || i == 10) {
    tint = 0.0f; // (sceneParams (0, 0, 0, 0) in every set)
    return;
  }
  const int type = i >= 27 || i == 14 || i == 15 ? 0 : i / 3; // (characters: type 0 per frame)
  const int t4 = type % 4;
  const bool white = rowWhiteTint(i) || i == 15;
  tint = white ? 1.0f : group[t4];
  desat = t4 < 2 ? gray[t4] : 0.0f;
}

// rows whose specular tint is forced white (Q16)
inline bool rowWhiteTint(int row) { // (declared above)
  switch (row) {
  case 0: case 2: case 12: case 14: case 24: case 26: case 27: case 29:
    return true;
  default:
    return false;
  }
}

// ---- albedo (Q18, Q20c, Q20d) ----
// the pattern lerp: p = _p0.r at raw UV3, k = contrast_param.x; albedo = lerp(#h5c250355f2b03fec, _a0, S)
inline float patternS(float p, float k) {
  const float f = p < 0.5f ? p : 1.0f - p;
  const float c = 0.5f * std::pow(2.0f * f, k);
  return p < 0.5f ? c : 1.0f - c;
}
inline V3 patternAlbedo(V3 a0, V3 param1v, float p, float k) { return mix(param1v, a0, patternS(p, k)); }
// the paper edge: option #h25f054ccbc96bbe4, vertex _u2.x >= 0.5 (Q20c)
inline bool edgePixel(bool useEdge, float u2x) { return useEdge && u2x >= 0.5f; }

// ---- the shadow chain (Q1, Q4, Q7, Q10, 2.3, 5.3) ----
// realtime visibility from the cascade's p (1 lit); darkness in percent
inline float vrt(float p, float darkness) { return 1.0f - darkness / 100.0f * (1.0f - p); }
// the receive's w; nl is N.L unclamped (the sun part takes max(0, nl): Q7 back faces w = 1)
// the SSAO (Q30-3): the radius in pixels at 900 lines (z the view depth in the remake's units, c (ix & 1) + (iy & 1)),
// scaled by `scale` (height / 900 above 900 lines: the spec's advice); one tap's share (n . dir - bias over 1 + 5 d^2,
// d in the remake's units); the result from the taps' sum
inline float ssaoRadiusPx(float z, float radius, int c, float scale) {
  return std::max(26.08f * scale * radius * (1.0f / (1.0f + 0.005f * z * z) + 0.1f * float(c)), 12.0f * scale);
}
inline float ssaoTap(V3 n, V3 p, V3 q, float bias) {
  const V3 dv = q - p;
  const float d = len(dv);
  if (d <= 0.0f) {
    return 0.0f;
  }
  return std::max(0.0f, dot(n, dv * (1.0f / d)) - bias) / (1.0f + 5.0f * d * d);
}
inline float ssaoOf(float sum, float power) {
  const float a = std::clamp(1.0f - 0.1f * sum, 0.0f, 1.0f);
  return std::pow(a, 2.0f * power);
}
// the 5 centres (x the radius) and each one's 4 taps (texels, x the scale)
constexpr float kSsaoCentre[5][2] = {{0, 0}, {-0.5f, 0}, {0, 0.5f}, {0.5f, 0}, {0, -0.5f}};
constexpr float kSsaoTap[4][2] = {{4, 0}, {-4, 0}, {0, 4}, {0, -4}};
// the G-buffer's stencil bits (Q30-3, Q30-4): 0x01 no sun shadow (w 1), 0x08 after reflection, 0x40 a paper card
// (it receives the SSAO)
constexpr unsigned kStNoSunShadow = 0x01, kStAr = 0x08, kStPaper = 0x40;
inline float receiveWSt(unsigned st, float ssao, float nl, float p, float toOcclusion);
inline float receiveW(float ssao, float nl, float p, float toOcclusion) {
  return 1.0f - std::max(1.0f - ssao, std::max(nl, 0.0f) * (1.0f - p) * toOcclusion / 100.0f);
}
inline float receiveWSt(unsigned st, float ssao, float nl, float p, float toOcclusion) {
  return (st & kStNoSunShadow) != 0 ? 1.0f : receiveW(ssao, nl, p, toOcclusion);
}
inline float bakeVis(float g, float l) { return std::min(g + l, 1.0f); } // Q1 (boost 0)
inline float vSun(float vb, float vr, float ratio) { return mix(std::min(vb, vr), vb * vr, ratio); }
// the diffuse IBL's weight q (k = dynShadowDiffIbl, kexp its exponent)
inline float iblQ(float k, float kexp, float nl) {
  return std::pow(std::max(0.0f, (k - 1.0f) + (2.0f - k) * (0.5f * nl + 0.5f)), kexp);
}
inline float vIbl(float vb, float vr, float q, float ratio) {
  const float s = 1.0f + q * (vr - 1.0f);
  return mix(std::min(vb, s), vb * s, ratio);
}
// VSM (Q7): one filtered moment pair, Chebyshev with min variance 1e-4
inline float chebyshev(float d, float m1, float m2) {
  if (d <= m1) {
    return 1.0f;
  }
  const float var = std::max(m2 - m1 * m1, 1e-4f);
  const float t = d - m1;
  return var / (var + t * t);
}
// depthDiffDarkness (Q10): t0 clamped on the CPU; the fade only when t1 > 0 and p < 1
inline float ddClampT0(float t0, float t1) { return std::max(0.0f, std::min(t0, t1 - 0.001f)); }
inline float depthDiffFade(float p, float dist, float t0, float t1) {
  if (!(t1 > 0.0f) || p >= 1.0f) {
    return p;
  }
  const float f = sat((dist - t0) / (t1 - t0));
  return p + f * (1.0f - p);
}
// the VSM blur's 7 taps (Q7): weights for offsets 0, +-1, +-2, +-3
constexpr float kVsmBlur[4] = {0.196f, 0.179f, 0.136f, 0.087f};
// cascade splits (Q21-7): auto = rate x log + (1 - rate) x uniform over [n, f]
inline float autoSplit(float n, float f, float rate, int i, int count) {
  const float t = float(i) / float(count);
  const float lg = n * std::pow(f / n, t);
  const float un = n + (f - n) * t;
  return rate * lg + (1.0f - rate) * un;
}

// ---- the characters' baked shade b (Q30-2) ----
// steps 1-5: s the shadowLight sample (trilinear, raw), P giShadowGain (x 1: the set has it; negated with
// AsBright), the enhance curve's EL / EH raw, Ipera peraCharaProbeShadowIntensity
inline float shadeB(float sample, float giShadow, bool asBright, float el, float eh, float ipera) {
  const float s = sat(sample);
  const float P = asBright ? -giShadow : giShadow;
  const float I = std::fabs(P);
  const float x = P >= 0.0f ? sat(1.0f - I * (1.0f - s)) : sat(I * s);
  const float lraw = x + el * (x * x - x);
  const float L = lraw + std::max(0.0f, el - 1.0f) * (x * x * x * x - lraw);
  const float y = 1.0f - x;
  const float hraw = y + eh * (y * y - y);
  const float H = hraw + std::max(0.0f, eh - 1.0f) * (y * y * y * y - hraw);
  const float cl = 0.25f * sat(el - 1.0f), ch = 0.25f * sat(eh - 1.0f);
  const float tt = sat((x - cl) / (1.0f - cl - ch));
  const float t = tt * tt * (3.0f - 2.0f * tt);
  const float r = L + t * (1.0f - L - H);
  return 1.0f + ipera * (r - 1.0f);
}
// steps 6-7: stored in target 2's z (8 bits) with W = BufferLevel / 255 when hiLumGain is not 0, and
// recovered by the light pass: min((1 - z) / (1 - W), 1) (x e4 toward 1 by the row)
inline float shadeZ(float b, float W) {
  const float z = sat(W * (1.0f - std::max(0.0f, b - 1.0f)) + (1.0f - W) * std::max(0.0f, 1.0f - b));
  return std::nearbyint(z * 255.0f) / 255.0f;
}
inline float shadeVbake(float z, float W) { return std::min((1.0f - z) / std::max(1.0f - W, 1e-6f), 1.0f); }

// ---- paper cards (Q30-1) ----
// a card's hard cut: kept where the filtered alpha (LOD bias -0.5) is over #hf0542e314070be61 (0.5; 0 in seven materials)
inline bool paperKeep(float a, float ref) { return a > ref; }
// an eye's coverage (#hf5b8b1e1aeb390c7, albedo only): f the texture's LOD; <= 0 discarded
inline float eyeCoverage(float a, float f) {
  const float ap = sat(a * (1.0f + 0.25f * std::max(f, 0.0f)));
  const float w = 0.45f / std::max(1.0f - f, 1.0f) + 0.05f;
  return sat((ap - 0.5f + w) / (2.0f * w));
}

// ---- forward translucents (Q29) ----
// the blend classes: over (trans, blend, #hf5b8b1e1aeb390c7), added (transadd and any other string), multiplied, addmul
enum FwdBlend { kFwdOver = 0, kFwdAdd = 1, kFwdMul = 2, kFwdAddMul = 3 };
// the sort's first key: addmul, then blend, then trans / mul / #hf5b8b1e1aeb390c7 (transadd with them)
inline int fwdRank(int cls, bool blendString) { return cls == kFwdAddMul ? 0 : blendString ? 1 : 2; }
// depth written by blend and addmul only
inline bool fwdDepthWrite(int cls, bool blendString) { return cls == kFwdAddMul || blendString; }
// unlit programs (#hea2439f0fe8bcdf7 0): mix(a e40, a (1 + emission.x), e36)
inline V3 fwdUnlit(V3 a, float e40, float emission, float e36) { return mix(a * e40, a * (1.0f + emission), e36); }
// the lit programs' sun: 0.75 x sun x (0.5 nl + 0.5)^2 (nl clamped at 0) x a x e24, x p raw with apply_shadow
inline V3 fwdSun(V3 sunRgb, float nl, V3 a, float e24, float p) {
  const float hl = 0.5f * std::max(nl, 0.0f) + 0.5f;
  return sunRgb * a * (0.75f * hl * hl * e24 * p);
}
// its GGX lobe (Q31 1): s = sat(F D' Vis / pi): F0' = F0 x e28 inside Schlick, F90 sat(25 F0'), alpha
// max(r, 0.04)^2, D' GGX without its 1/pi, Smith-joint with nl' = sat(nl) + 1e-5, nv' = sat(|N.V|) + 1e-5
inline float fwdLobe(V3 n, V3 v, V3 l, float f0, float rough, float e28) {
  const V3 h = norm(v + l);
  const float nl = sat(dot(n, l)) + 1e-5f, nv = sat(std::fabs(dot(n, v))) + 1e-5f;
  const float nh = sat(dot(n, h)), vh = sat(dot(v, h));
  const float r = std::max(rough, 0.04f), al = r * r, a2 = al * al;
  const float den = nh * nh * (a2 - 1.0f) + 1.0f;
  const float d = a2 / (den * den);
  const float vis = 0.5f / (nl * (al + nv * (1.0f - al)) + nv * (al + nl * (1.0f - al)));
  const float fz = f0 * e28, f90 = sat(25.0f * fz);
  const float f = fz + (f90 - fz) * std::pow(1.0f - vh, 5.0f);
  return sat(f * d * vis / 3.14159265f);
}
// the lobe as lit (Q31 1 steps 6-8): x nlc x Env1 / pi (the sun's colour is the caller's) / max(A_tex, 0.01)
inline float fwdLobeTerm(V3 n, V3 v, V3 l, float f0, float rough, float e28, float aTex) {
  return fwdLobe(n, v, l, f0, rough, e28) * std::max(dot(n, l), 0.0f) * 3.14159265f / std::max(aTex, 0.01f);
}
// the forward visibilities (Q31 1, 2): g the bake's sun; V_sun g, or with apply_shadow mix(min(g, p), g p, ratio)
// (p raw); V_ibl the deferred form with g as Vbake and V_sun as Vrt; V_spec min(g, 1 + qR (V_sun - 1)); each
// applied as 1 + ShadowColor (V - 1) (no lift)
inline float fwdVsun(float g, float p, bool shadow, float ratio) {
  return shadow ? mix(std::min(g, p), g * p, ratio) : g;
}
inline float fwdVibl(float g, float vsun, float q, float ratio) {
  const float si = 1.0f + q * (vsun - 1.0f);
  return mix(std::min(g, si), g * si, ratio);
}
inline float fwdVspec(float g, float vsun, float qr) { return std::min(g, 1.0f + qr * (vsun - 1.0f)); }
inline float fwdShade(float shadowColour, float v) { return 1.0f + shadowColour * (v - 1.0f); }
// the shadow factor per channel, forward and deferred alike: F = 1 + SC (V - 1) + step(V >= t) (max(BS, 1) - 1)
// ((V - t) / (1 - t))^3, t = min(brightStart, 0.99); the specular IBL's without the lift
inline V3 shadeF(const float sc[3], float bs, float t, float v, bool lift) {
  float l = 0.0f;
  if (lift && v >= t) {
    const float c = (v - t) / (1.0f - t);
    l = (std::max(bs, 1.0f) - 1.0f) * c * c * c;
  }
  return V3{1.0f + sc[0] * (v - 1.0f) + l, 1.0f + sc[1] * (v - 1.0f) + l, 1.0f + sc[2] * (v - 1.0f) + l};
}
// the classes' blends over the frame (linear, before the exposure)
inline V3 fwdBlend(int cls, V3 src, float a, V3 dst) {
  switch (cls) {
  case kFwdAdd: return src * a + dst;
  case kFwdMul: return dst * src;
  case kFwdAddMul: return src * a + dst * src;
  default: return src * a + dst * (1.0f - a);
  }
}

// ---- the sun's cascades (Q26b, Q27) ----
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
// a 4 x 4 matrix by rows, points as columns: p' = M p
struct M4 {
  float m[4][4]{};
};
inline M4 m4Id() {
  M4 r;
  for (int i = 0; i < 4; i++) {
    r.m[i][i] = 1.0f;
  }
  return r;
}
inline M4 operator*(const M4& a, const M4& b) {
  M4 r;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      float s = 0.0f;
      for (int k = 0; k < 4; k++) {
        s += a.m[i][k] * b.m[k][j];
      }
      r.m[i][j] = s;
    }
  }
  return r;
}
inline void xform(const M4& a, V3 p, float o[4]) {
  for (int i = 0; i < 4; i++) {
    o[i] = a.m[i][0] * p.x + a.m[i][1] * p.y + a.m[i][2] * p.z + a.m[i][3];
  }
}
inline V3 xformDiv(const M4& a, V3 p) {
  float o[4];
  xform(a, p, o);
  return {o[0] / o[3], o[1] / o[3], o[2] / o[3]};
}
// (Gauss-Jordan, partial pivoting; false when singular)
inline bool inverse(const M4& a, M4& out) {
  double t[4][8];
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      t[i][j] = a.m[i][j];
      t[i][j + 4] = i == j ? 1.0 : 0.0;
    }
  }
  for (int c = 0; c < 4; c++) {
    int p = c;
    for (int r = c + 1; r < 4; r++) {
      if (std::fabs(t[r][c]) > std::fabs(t[p][c])) {
        p = r;
      }
    }
    if (std::fabs(t[p][c]) < 1e-20) {
      return false;
    }
    for (int j = 0; j < 8; j++) {
      std::swap(t[c][j], t[p][j]);
    }
    const double d = t[c][c];
    for (int j = 0; j < 8; j++) {
      t[c][j] /= d;
    }
    for (int r = 0; r < 4; r++) {
      if (r != c) {
        const double f = t[r][c];
        for (int j = 0; j < 8; j++) {
          t[r][j] -= f * t[c][j];
        }
      }
    }
  }
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      out.m[i][j] = float(t[i][j + 4]);
    }
  }
  return true;
}
// LookAt(eye, target, up), right-handed (Q26b 1): z = normalize(eye - target), x = normalize(up x z), y = z x x
inline M4 lookAt(V3 eye, V3 target, V3 up) {
  const V3 z = norm(eye - target), x = norm(cross(up, z)), y = cross(z, x);
  M4 r = m4Id();
  const V3 ax[3] = {x, y, z};
  for (int i = 0; i < 3; i++) {
    r.m[i][0] = ax[i].x;
    r.m[i][1] = ax[i].y;
    r.m[i][2] = ax[i].z;
    r.m[i][3] = -dot(ax[i], eye);
  }
  return r;
}
// the cascade light's travel from an azimuth and altitude in degrees (Q26b 1: gor_01's 350 / 65 travels
// (0.073, -0.906, 0.416))
inline V3 shadowTravel(float azDeg, float altDeg) {
  const float a = azDeg * 3.14159265f / 180.0f, e = altDeg * 3.14159265f / 180.0f;
  return norm(v3(-std::sin(a) * std::cos(e), -std::sin(e), std::cos(a) * std::cos(e)));
}
// the light view's up (Q26b 1): the camera's forward; within 5 degrees of the light, the world axis along which L
// has the smallest absolute component
inline V3 lightUp(V3 camDir, V3 L) {
  if (std::fabs(dot(camDir, L)) > 0.99619f) {
    const float ax = std::fabs(L.x), ay = std::fabs(L.y), az = std::fabs(L.z);
    return ax <= ay && ax <= az ? v3(1, 0, 0) : ay <= az ? v3(0, 1, 0) : v3(0, 0, 1);
  }
  return camDir;
}
// the warp's adjust (Q26b 2)
inline float warpAdjust(V3 camDir, V3 L) {
  const float c = std::fabs(dot(camDir, L));
  return c >= 0.9f ? (c - 0.9f) / 0.1f * 20.0f + 1.0f : 1.0f;
}

// the presets (Q27 b): extrude, near, far, rate; receiver bias, fit scene box, fit caster box, map box. Q28-5: the
// receiver-bias and fit-caster-box flags are never read (the bias always applies); the map box is tested first
struct ShadowPreset {
  float extrude, near, far, rate;
  bool recvBias, fitScene, fitCaster, mapBox;
};
constexpr ShadowPreset kShadowPresets[21] = {
    {2.5f, 1, 100, 0.5f, true, true, false, false},    // 0 Manual
    {2.5f, 5, 400, 0.4f, false, true, false, false},   // 1 BattleM
    {2.5f, 12, 200, 0.5f, true, true, false, false},   // 2 FieldSS
    {2.5f, 5, 200, 0.25f, true, true, false, false},   // 3 FieldS
    {2.5f, 5, 300, 0.25f, true, true, false, false},   // 4 FieldM
    {2.5f, 5, 400, 0.25f, true, true, false, false},   // 5 FieldL
    {2.5f, 5, 500, 0.25f, true, true, false, false},   // 6 FieldLL
    {2.5f, 5, 630, 0.0f, true, true, false, false},    // 7 FieldLLL
    {2.5f, 12, 200, 0.5f, false, true, false, false},  // 8 FieldSS-
    {2.5f, 5, 200, 0.25f, false, true, false, false},  // 9 FieldS-
    {2.5f, 12, 200, 0.5f, false, false, false, false}, // 10 FieldSS--
    {40.0f, 5, 500, 0.25f, true, false, false, false}, // 11 FieldLL+-
    {2.5f, 12, 200, 0.5f, false, true, false, true},   // 12 FixedVolume
    {2.5f, 10, 300, 0.25f, true, true, true, false},   // 13 DokuroIsland
    {2.5f, 5, 100, 0.5f, false, true, false, false},   // 14 Event1
    {2.5f, 5, 400, 1.0f, false, true, false, false},   // 15 Event2
    {40.0f, 5, 630, 0.4f, true, true, false, false},   // 16 DesertDay
    {64.0f, 5, 400, 0.25f, true, true, false, false},  // 17 W2G1Dokan
    {42.0f, 5, 400, 0.25f, true, true, false, false},  // 18 W2G2DownRiver
    {16.0f, 5, 300, 0.7f, true, false, false, false},  // 19 LastBtlSideView
    {2.5f, 1, 600, 0.25f, false, true, false, false},  // 20 BattleMap(New)
};
// the battle preset's fixed box (Q27 a): centre and size
constexpr float kBattleBoxCentre[3] = {0, 16, -10}, kBattleBoxSize[3] = {71, 40.8f, 40};

// the splits (Q27 b) from /depthShadow/flags, far and params: the three ranges, the extrude, the preset (its
// flags), whether casters nearer the light are clamped (else clipped: splitsManually)
struct Splits {
  float range[3]{};
  float extrude = 0;
  int preset = 0;
  bool clamp = true;
};
inline Splits shadowSplits(const float flags[4], const float far[4], const float params[4]) {
  Splits s;
  s.preset = flags[0] == 0.0f ? 3 : std::clamp(int(flags[3]), 0, 20);
  const ShadowPreset& t = kShadowPresets[s.preset];
  float n = t.near, f = t.far, rate = t.rate;
  bool autoSplit_ = true, manualSplits = false;
  s.extrude = t.extrude;
  if (s.preset == 0) {
    n = params[0], f = params[1], rate = params[2], s.extrude = params[3];
    autoSplit_ = flags[2] > 0.0f;
    manualSplits = flags[1] > 0.0f;
  }
  if (autoSplit_) {
    s.range[0] = n, s.range[1] = autoSplit(n, f, rate, 1, 2), s.range[2] = f;
  } else {
    s.range[0] = 0.0f, s.range[1] = far[0], s.range[2] = far[1];
  }
  s.clamp = !manualSplits;
  return s;
}
// the slices (Q26b 2, Q27 b): cascade 0 range[0]..range[1] + 0.5, cascade 1 range[1] - 0.5..range[2] + 0.5; their
// near distance for the warp's n_opt is the slice's own
inline void sliceOf(const Splits& s, int c, float& a, float& b) {
  a = c == 0 ? s.range[0] : s.range[1] - 0.5f;
  b = c == 0 ? s.range[1] + 0.5f : s.range[2] + 0.5f;
}

// (each cascade's light fit: port/include/port/remake_casc_math.h)

// the maps' sizes (Q28-1) from /depthShadow/shadowMapSizeSet (default 11): the row max(6, set) gives each
// cascade's caster depth; the blur's side is max(cascade 0's depth / 2, 256); the final map keeps the depth's size
// (an up-scale after the blur) where the depth differs from the blur's side and the row is 9-12 (cascade 0) or 5
// and 7-12 (cascade 1), else the blur's side. Depth to moments: a copy at the same size, else a 2 x 2 gather
inline void shadowMapSizes(int set, int c, int& depth, int& blur, int& fin) {
  const int row = std::max(6, set);
  static constexpr int kDepth[6][2] = {{1024, 1024}, {1024, 768}, {1024, 512}, {512, 512}, {512, 256}, {256, 256}};
  const int r = std::clamp(row, 6, 11) - 6;
  depth = kDepth[r][c];
  blur = std::max(kDepth[r][0] / 2, 256);
  const bool keep = c == 0 ? row >= 9 && row <= 12 : row == 5 || (row >= 7 && row <= 12);
  fin = depth != blur && keep ? depth : blur;
}

// the depth to moments pass (Q26b 3): m = min(D + 0.001 + extNewMethod (extShadowBias - 0.001), 1), with m^2
inline float momentOf(float D, float extNew, float extBias) {
  return std::min(D + 0.001f + extNew * (extBias - 0.001f), 1.0f);
}
// the receiver's depth (Q26b 5): sat(z / w + bias)
inline float receiverDepth(float zw, float bias) { return sat(zw + bias); }
// the cascade pick (Q26b 5) by the view depth before the normal offset (-zv, the remake's units): 0, 1, or -1 (lit);
// blend: cascade 0's weight toward cascade 1 (only with cascadeBorderBlendBand > 0); fade: cascade 1's toward lit
inline int cascadePick(float depth, float split0, float split1, float band, float blendBand, float& blend,
                       float& fade) {
  blend = 0.0f, fade = 0.0f;
  if (depth < split0) {
    if (blendBand > 0.0f) {
      blend = sat((depth - (split0 - band)) / band);
    }
    return 0;
  }
  if (depth < split1) {
    fade = sat((depth - (split1 - band)) / band);
    return 1;
  }
  return -1;
}

// ---- ambient occlusion (Q1, 2.2 step 9) ----
inline V3 aoT(float w, float o, V3 albedo, float aoAlbedoMix) {
  const float ao = std::min(w, o);
  return mix(v3(ao), v3(1.0f), v3(sat(albedo.x * aoAlbedoMix), sat(albedo.y * aoAlbedoMix), sat(albedo.z * aoAlbedoMix)));
}

// ---- probe GI (4.2) ----
struct Probe4 {
  V3 a0, a1, a2, a3; // axis0..2 (tilted up), #h6e6ab9630c0ec725 (from below)
};
inline V3 probeIrr(const Probe4& pr, V3 n) {
  const float s6 = 1.0f / std::sqrt(6.0f), s3 = 1.0f / std::sqrt(3.0f), s2 = 1.0f / std::sqrt(2.0f);
  const float d0 = -s6 * n.x + s3 * n.y - s2 * n.z;
  const float d1 = -s6 * n.x + s3 * n.y + s2 * n.z;
  const float d2 = 2.0f * s6 * n.x + s3 * n.y;
  const float w0 = d0 * sat(d0), w1 = d1 * sat(d1), w2 = d2 * sat(d2), wd = 0.5f - 0.5f * n.y;
  return pr.a0 * w0 + pr.a1 * w1 + pr.a2 * w2 + pr.a3 * wd;
}
inline V3 giSaturate(V3 c, float s) {
  const float M = std::max(c.x, std::max(c.y, c.z));
  if (s < 0.0f) {
    return mix(c, v3(M), -s);
  }
  if (s > 0.0f) {
    const float m = std::min(c.x, std::min(c.y, c.z));
    const float k = M / std::max(M - m, 1e-4f);
    return mix(c, (c - v3(m)) * k, s);
  }
  return c;
}

// ---- the lit sum (Q4, 2.2 steps 4-10) ----
struct Terms {
  V3 sun, gi, ibl, emission, lamps, add;
};
// the sun: dA x k x overall x wrap x sunColour x F_sun; k = (1/pi)(1 - h/4) with the CPU's sunColour x pi (Q4: net
// plain sunColour at h = 0)
inline float nlWrap(float nl, float h) {
  const float c = std::max(nl, 0.0f);
  const float hl = 0.5f * c + 0.5f;
  return mix(c, hl * hl, h);
}
inline V3 sunTerm(V3 dA, V3 sunColour, float nl, float h, float overall, float fSun) {
  return dA * sunColour * ((1.0f - h / 4.0f) * overall * nlWrap(nl, h) * fSun);
}
inline V3 emissionTerm(float e, V3 dA, V3 f0c, float metal) { return 10.0f * e * mix(dA, f0c, metal); }
inline V3 litSum(const Terms& t, float boostB, float overall) {
  return t.sun * boostB + t.emission + (t.gi + t.ibl) * overall + t.lamps + t.add;
}
inline V3 outColour(V3 albedo, V3 aot, float unlitScale, V3 lit, float ratio) {
  return mix(albedo * aot * unlitScale, aot * lit, ratio);
}

// ---- specular (Q16, 4.5) ----
inline V3 f0c(float f0, V3 albedo, float e0) { return v3(f0) * mix(v3(1.0f), albedo, e0); }
inline float f90(V3 F0c, float e0) { return mix(sat(16.5f * (F0c.x + F0c.y + F0c.z)), 1.0f, e0); }
// the split sum's directional albedo for F0 0 (A) and 1 (B): Karis's analytic fit (the pass's dfg)
inline void dfgKaris(float nv, float rough, float& A, float& B) {
  const float c0[4] = {-1.0f, -0.0275f, -0.572f, 0.022f}, c1[4] = {1.0f, 0.0425f, 1.04f, -0.04f};
  float r[4];
  for (int i = 0; i < 4; i++) {
    r[i] = rough * c0[i] + c1[i];
  }
  const float a004 = std::min(r[0] * r[0], std::exp2(-9.28f * nv)) * r[0] + r[1];
  const float abx = -1.04f * a004 + r[2], aby = 1.04f * a004 + r[3];
  A = aby;
  B = abx + aby;
}
inline V3 specE(float f90v, V3 F0c, float A, float B) { return f90v * (v3(A) + F0c * (B - A)); }
inline V3 specM(V3 F0c, float B) { return v3(1.0f) + F0c * (1.0f / B - 1.0f); }
inline V3 specDesat(V3 L, float t) { return L + t * (v3(0.33f * (L.x + L.y + L.z)) - L); }
// SSR resolve blur radius (Q16-4)
inline float ssrRadius(float bmin, float bmax, float inc, float rho, float d, float z) {
  return std::min((bmin + rho * (bmax - bmin) + rho * inc * d) / std::max(0.02f * z, 1.0f), 1.0f);
}
// taps of the blur: n = max(s x bufW / 100, 2) texels, s = r x blurSizeMax (%), delta = max(n / count, 1); taps at k x
// delta both ways while k x delta <= n/2 + 0.1 (the middle counted once)
inline int ssrTaps(float r, float blurSizeMax, int bufW, int count) {
  const float s = r * blurSizeMax;
  const float n = std::max(s * float(bufW) / 100.0f, 2.0f);
  const float delta = std::max(n / float(count), 1.0f);
  int k = 0;
  while (float(k + 1) * delta <= n / 2.0f + 0.1f) {
    k++;
  }
  return 2 * k + 1;
}
inline float ssrTapWeight(float x, float n) { return 1.0f - smoothstep(0.0f, 0.8f * n, x); } // Q21
inline float ssrRayZFade(float t) { return std::max(0.3f * (1.0f - 0.9f * std::fabs(t)), 0.01f); } // Q21

// the sun lobe in the ssr_blend resolve (Q19c): GGX D (incl. 1/pi, rho floor 0.04, alpha = rho^2), height-correlated
// Smith Vis, Schlick F with f90 = sat(25 F0 e28); f = clamp(F D Vis, 0, 1) before N.L
struct Lobe {
  float nh, vh, alpha, dPi, vis, F, f;
};
inline Lobe sunLobeParts(V3 n, V3 v, V3 l, float F0, float rho, float e28) {
  Lobe o{};
  const V3 h = norm(v + l);
  const float nl = std::max(dot(n, l), 0.0f) + 1e-5f;
  const float nv = std::max(dot(n, v), 0.0f) + 1e-5f;
  o.nh = sat(dot(n, h));
  o.vh = sat(dot(v, h));
  const float r = std::max(rho, 0.04f);
  o.alpha = r * r;
  const float a2 = o.alpha * o.alpha;
  const float den = o.nh * o.nh * (a2 - 1.0f) + 1.0f;
  o.dPi = a2 / (den * den); // D x pi
  const float a = o.alpha;
  o.vis = 0.5f / (nl * (a + nv * (1.0f - a)) + nv * (a + nl * (1.0f - a)));
  const float f90v = sat(25.0f * F0 * e28);
  o.F = F0 + (f90v - F0) * std::pow(1.0f - o.vh, 5.0f);
  o.f = sat(o.F * (o.dPi / 3.14159265f) * o.vis);
  return o;
}
// lobe = f x N.L x (sunColour x pi) x min(Vbake, Vrt) x shadowColour x (1 - w)
inline V3 sunLobe(const Lobe& lb, float nl, V3 sunColour, float vbake, float vr, V3 shadowColour, float wSsr) {
  return sunColour * shadowColour * (lb.f * std::max(nl, 0.0f) * 3.14159265f * std::min(vbake, vr) * (1.0f - wSsr));
}

// ---- tone (Q4 tone section, Q14, Q21) ----
struct Gt {
  float P = 2.0f, a = 1.0f, m = 0.22f, l = 0.4f, c = 1.0f, b = 0.0f;
};
inline float gt(float x, const Gt& g) {
  x = std::max(x, 0.0f);
  const float m = std::max(g.m, 1e-4f);
  const float l0 = (g.P - m) * g.l / g.a;
  const float S0 = m + l0, S1 = m + g.a * l0;
  const float C2 = std::max(g.P - S1, 1e-6f);
  const float CP = -(g.a * g.P / C2) / g.P;
  const float T = m * std::pow(std::max(x / m, 1e-8f), g.c) + g.b;
  const float L = m + g.a * (x - m);
  const float S = g.P - C2 * std::exp(CP * (x - S0));
  const float q = sat(x / m);
  const float w0 = 1.0f - q * q * (3.0f - 2.0f * q);
  const float w2 = x >= S0 ? 1.0f : 0.0f;
  const float w1 = 1.0f - w0 - w2;
  return sat(T * w0 + L * w1 + S * w2);
}
inline float exposed(float x, float bias) { return x * std::pow(2.0f, bias); }
// vignette type 0 (Q21): d = 1.414 |(u - .5, (v - .5) k)|, t = clamp((radius - d) / softness), t^2 (3 - 2t)
// the dither (Q24): h = fract(sin(12.9898 u + 78.233 v) x 43758.5469) at the frame uv, (h - 0.5) x ditherIntensity
// added to d before the smoothstep (type 0 only)
inline float vignetteDither(float u, float v) {
  const float x = std::sin(12.9898f * u + 78.233f * v) * 43758.5469f;
  return x - std::floor(x);
}
inline float vignette0(float u, float v, float k, float radius, float softness, float dither = 0.0f) {
  const float dx = u - 0.5f, dy = (v - 0.5f) * k;
  const float d = 1.414f * std::sqrt(dx * dx + dy * dy) + (vignetteDither(u, v) - 0.5f) * dither;
  const float t = sat((radius - d) / softness);
  return t * t * (3.0f - 2.0f * t);
}

// the aurora sheets' t2 (Q18, Q20b): the 8x4 two-tone _d0 read at constant UVs, (0.25, 0.5) the ground and (0.75,
// 0.5) the leaf, mip 0, RG only, mixed by the binary leaf alpha; values are the t2 bytes (R, 255 - g) / 255
constexpr float kAuroraGroundUv[2] = {0.25f, 0.5f}, kAuroraLeafUv[2] = {0.75f, 0.5f};
inline void auroraT2(float groundR, float groundG, float leafR, float leafG, float leafAlpha, float& r, float& g) {
  r = mix(groundR, leafR, leafAlpha);
  g = mix(groundG, leafG, leafAlpha);
}

// ---- tracing-paper leaves (Q8, Q9, Q11, Q12, Q21-5) ----
inline float leafFalloff(float d, float f1, float f2, float f3) { return 1.0f / (f1 + f2 * std::fabs(d) + f3 * d * d); }
// the layer pass (Q8): green cleared 1, alpha cleared 1, cards front to back; returns the new (green, alpha)
inline void leafLayer(float& green, float& alpha, float coverage, float gByte, float layerAlphaScale) {
  const float t = gByte / 255.0f * layerAlphaScale;
  green = sat(green - t * (1.0f - alpha));
  alpha = alpha * (1.0f - coverage);
}
// sun shading off (Q9): clamp(albedo x lights) + albedo (1 + emission.x)
inline V3 leafOutNoSun(V3 albedo, V3 lights, float emissionX) {
  const V3 c = albedo * lights;
  return v3(sat(c.x), sat(c.y), sat(c.z)) + albedo * (1.0f + emissionX);
}
// the back light's thickness weight (Q8)
inline float leafBackWeight(float g, float maxLayerAlpha) { return std::max(g, 1.0f - maxLayerAlpha); }

} // namespace rdm

#endif
