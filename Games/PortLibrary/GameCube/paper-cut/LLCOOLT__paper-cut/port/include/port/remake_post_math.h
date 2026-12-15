// The remake look's post chain after the light (room_post.cpp, room_light.cpp's bloom): the screen fog, the depth
// of field, the bloom's bright pass and blur weights, the GT tone curve, the vignette, the pre-HUD brightness,
// sharpen and sRGB encode, and FXAA. Header-only C++; the WGSL in room_post.cpp and room_light.cpp mirrors it line
// for line. Unit tests: tests/port/remake_post_test.inc. Every formula is the remake's as its behaviour notes state
// it; nothing here is the remake's data.
#pragma once

#include <algorithm>
#include <cmath>

namespace rpost {

inline float sat(float x) { return std::min(std::max(x, 0.0f), 1.0f); }

// x^e computed as exp2(e log2 x) (0 at x = 0 for e > 0)
inline float powe(float x, float e) {
  if (x <= 0.0f) {
    return e > 0.0f ? 0.0f : 1.0f;
  }
  return std::exp2(e * std::log2(x));
}

// ---------------------------------------------------------------------------------------------- the fog ---

// 1 when |b - a| < 1, else 1 / (b - a)
inline float inverseRange(float a, float b) { return std::fabs(b - a) < 1.0f ? 1.0f : 1.0f / (b - a); }

// the fog's keys (remake units, degrees)
struct FogParams {
  bool distOn = false, heightOn = false;
  float distStart = 0.0f, distEnd = 100.0f, distExp = 2.0f;
  int heightStartType = 0; // 0: heights from the eye's Y, else world heights
  float heightStart = 0.0f, heightEnd = 0.0f, heightExp = 2.0f;
  float farZClip = -500.0f, azimuth = 0.0f, altitude = -90.0f;
  float color[3] = {1, 1, 1};
  float intensity = 1.0f;
  float blend = 0.0f; // 0: added, else laid over
};

// the program bits: 1 the distance part, 2 the height part
inline int fogBits(const FogParams& p) { return (p.distOn ? 1 : 0) | (p.heightOn ? 2 : 0); }

// the height axis's frame: dir = normalise(-sin az cos alt, -sin alt, cos az cos alt); q the shortest turn from +Y to
// dir (a half turn about X when dir is -Y); rows 4..6 the transpose of q's row-form matrix (row 1 = dir), w 0. Row
// 5 is then the height axis (-dx, dy, -dz) and row 6 the clip axis
inline void fogRotation(float azDeg, float altDeg, float rows[3][4]) {
  const float d2r = 3.14159265358979f / 180.0f;
  const float az = azDeg * d2r, alt = altDeg * d2r;
  float d[3] = {-std::sin(az) * std::cos(alt), -std::sin(alt), std::cos(az) * std::cos(alt)};
  const float n = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
  for (float& c : d) {
    c = n > 0.0f ? c / n : 0.0f;
  }
  // R (column form) takes +Y to d: R = I + [k]x + [k]x^2 / (1 + dy), k = Y x d = (dz, 0, -dx)
  float R[3][3];
  if (d[1] <= -0.999999f) {
    const float h[3][3] = {{1, 0, 0}, {0, -1, 0}, {0, 0, -1}};
    std::copy(&h[0][0], &h[0][0] + 9, &R[0][0]);
  } else {
    const float kx = d[2], kz = -d[0], s = 1.0f / (1.0f + d[1]);
    const float K[3][3] = {{0, -kz, 0}, {kz, 0, -kx}, {0, kx, 0}};
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        float k2 = 0.0f;
        for (int m = 0; m < 3; m++) {
          k2 += K[i][m] * K[m][j];
        }
        R[i][j] = (i == j ? 1.0f : 0.0f) + K[i][j] + k2 * s;
      }
    }
  }
  // the row-form matrix's rows are R's columns; its transpose's rows are R's rows
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      rows[i][j] = R[i][j];
    }
    rows[i][3] = 0.0f;
  }
}

// the fog block's rows 0..6: (distEnd iD, -iD, distExp, 2); (heightEnd iH, -iH, heightExp, base); (farZClip, 0, 0, 0);
// (colour, intensity); the height frame. base: the eye's Y at start type 0, else 0
struct FogRows {
  float r[7][4];
};
inline FogRows fogRows(const FogParams& p, const float eye[3]) {
  FogRows f{};
  const float iD = inverseRange(p.distStart, p.distEnd);
  const float iH = inverseRange(p.heightStart, p.heightEnd);
  const float r0[4] = {p.distEnd * iD, -iD, p.distExp, 2.0f};
  const float r1[4] = {p.heightEnd * iH, -iH, p.heightExp, p.heightStartType == 0 ? eye[1] : 0.0f};
  const float r2[4] = {p.farZClip, 0.0f, 0.0f, 0.0f};
  const float r3[4] = {p.color[0], p.color[1], p.color[2], p.intensity};
  std::copy(r0, r0 + 4, f.r[0]);
  std::copy(r1, r1 + 4, f.r[1]);
  std::copy(r2, r2 + 4, f.r[2]);
  std::copy(r3, r3 + 4, f.r[3]);
  float rot[3][4];
  fogRotation(p.azimuth, p.altitude, rot);
  for (int i = 0; i < 3; i++) {
    std::copy(rot[i], rot[i] + 4, f.r[4 + i]);
  }
  return f;
}

inline float dot4(const float r[4], const float P[3]) { return r[0] * P[0] + r[1] * P[1] + r[2] * P[2] + r[3]; }

// the distance part at P: r = sat((distEnd - |P - eye|) iD); e >= 0: (1 - r)^e, else 1 - r^|e|
inline float fogDist(const FogRows& f, const float P[3], const float eye[3]) {
  const float dx = P[0] - eye[0], dy = P[1] - eye[1], dz = P[2] - eye[2];
  const float dist = std::sqrt(dx * dx + dy * dy + dz * dz);
  const float r = sat(f.r[0][0] + f.r[0][1] * dist);
  const float e = f.r[0][2];
  return e >= 0.0f ? powe(1.0f - r, e) : 1.0f - powe(r, -e);
}

// the height part: rh = sat((heightEnd - (h - base)) iH), (1 - rh)^heightExp, x 1 where the clip axis c >= farZClip
inline float fogHeight(const FogRows& f, const float P[3]) {
  const float h = dot4(f.r[5], P);
  const float c = dot4(f.r[6], P);
  const float rh = sat(f.r[1][0] + f.r[1][1] * (h - f.r[1][3]));
  const float ah = powe(1.0f - rh, f.r[1][2]);
  return c >= f.r[2][0] ? ah : 0.0f;
}

// the amount A: distance only Ad; height only flag Ah; both 1 - min(1 - Ad, 1 - flag Ah); neither 0
inline float fogAmount(const FogRows& f, int bits, const float P[3], const float eye[3]) {
  const float ad = (bits & 1) != 0 ? fogDist(f, P, eye) : 0.0f;
  const float ah = (bits & 2) != 0 ? fogHeight(f, P) : 0.0f;
  if (bits == 3) {
    return 1.0f - std::min(1.0f - ad, 1.0f - ah);
  }
  return bits == 1 ? ad : bits == 2 ? ah : 0.0f;
}

// one channel after the fog: blend 0 dst + src A, else src A + dst (1 - A); src = colour x intensity (flat)
inline float fogApply(float dst, float src, float a, bool lerp) { return lerp ? src * a + dst * (1.0f - a) : dst + src * a; }

// ---------------------------------------------------------------------------------- the depth of field ---

// row 0 (nearStart, 1 / max(nearEnd - nearStart, 0.1), farStart, 1 / max(farEnd - farStart, 0.1)); row 1 (camera
// near, camera far, blurSize, farStart x 1.4142)
inline void dofRows(float nearStart, float nearEnd, float farStart, float farEnd, float blur, float camNear,
                    float camFar, float r0[4], float r1[4]) {
  r0[0] = nearStart;
  r0[1] = 1.0f / std::max(nearEnd - nearStart, 0.1f);
  r0[2] = farStart;
  r0[3] = 1.0f / std::max(farEnd - farStart, 0.1f);
  r1[0] = camNear;
  r1[1] = camFar;
  r1[2] = blur;
  r1[3] = farStart * 1.4142f;
}

// coc = sat(1 - near term + far term), near term sat((dist - nearStart) row0.y), far term sat((dist - farStart) row0.w)
inline float dofCoc(float dist, const float r0[4]) {
  const float nearT = sat((dist - r0[0]) * r0[1]);
  const float farT = sat((dist - r0[2]) * r0[3]);
  return sat(1.0f - nearT + farT);
}

// the key: near / (far - d (far - near)) for depth d 0..1 (the view depth over the far: linear in it)
inline float dofKey(float d, float camNear, float camFar) { return camNear / (camFar - d * (camFar - camNear)); }

// the far-only box: the pixel takes the blur where its largest world-axis distance from the eye passes farStart x
// 0.70711 (the unit cube's half side x farStart x 1.4142)
inline bool dofBoxMarked(const float P[3], const float E[3], float farStart) {
  const float m = std::max(std::fabs(P[0] - E[0]), std::max(std::fabs(P[1] - E[1]), std::fabs(P[2] - E[2])));
  return m > 0.70711f * farStart;
}

// a tap's weight: 1 when its key lies past the middle's, else its own coc
inline float dofWeight(float ki, float ci, float k0) { return ki > k0 ? 1.0f : ci; }

// the taps' reach: 0.5 x coc x blurSize (remake pixels of 1600 x 900) x the tap's offset
inline float dofReach(float coc, float blur) { return 0.5f * coc * blur; }

// the two blurs' taps (y along +v, v 0 at the bottom)
inline const float (*dofTaps(int blur))[2] {
  static const float a[4][2] = {{-0.349406f, 0.508148f}, {0.501221f, 0.673175f}, {0.017432f, -0.655199f},
                                {-0.700710f, -0.269722f}};
  static const float b[4][2] = {{-0.495249f, 0.388929f}, {0.472044f, 0.697767f}, {-0.092758f, -0.432030f},
                                {-0.517761f, -0.589602f}};
  return blur == 0 ? a : b;
}

// ---------------------------------------------------------------------------------------------- bloom ---

inline float lum(float r, float g, float b) { return 0.298912f * r + 0.586611f * g + 0.114478f * b; }

// the bright pass on exposed light c (one channel's factor): kept when L > T' (T' = T + m (Tc - T)) and the pass
// runs (bloomWanted, or the mesh mask m 1), out c x P' x (1 - n), P' = P + m (P Pc - P); n binarised (>= 0.0001) on
// the set's isMaskBinarization
struct Bright {
  float T = 1, P = 1, Tc = 1, Pc = 1;
  bool enable = true, binarize = false;
};
inline float lumScale(const Bright& b, float L, float n, float m) {
  if (b.binarize) {
    n = n >= 0.0001f ? 1.0f : 0.0f;
  }
  const float t = b.T + m * (b.Tc - b.T);
  const float p = b.P + m * (b.P * b.Pc - b.P);
  if (!(b.enable || m >= 1.0f) || !(L > t)) {
    return 0.0f;
  }
  return p * (1.0f - n);
}

// a blur's taps folded into linear fetches (k <= 1: binomial row 12 less its two outer coefficients a side, /4070,
// 9 taps in 5 fetches; k >= 2: row 16 so, /65502, 13 taps in 7): the centre's weight and each side's fetches
// (offset, weight); returns the fetches a side
struct LinTap {
  float offset, weight;
};
inline int bloomTaps(int k, float& centre, LinTap side[3]) {
  static const double r12[9] = {66, 220, 495, 792, 924, 792, 495, 220, 66};
  static const double r16[13] = {120, 560, 1820, 4368, 8008, 11440, 12870, 11440, 8008, 4368, 1820, 560, 120};
  const double* w = k <= 1 ? r12 : r16;
  const int n = k <= 1 ? 9 : 13, half = n / 2;
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += w[i];
  }
  centre = float(w[half] / sum);
  int s = 0;
  for (int i = 1; i + 1 <= half; i += 2, s++) {
    const double a = w[half + i], b = w[half + i + 1];
    side[s] = {float((a * i + b * (i + 1)) / (a + b)), float((a + b) / sum)};
  }
  return s;
}

// ------------------------------------------------------------------------------------- the tone map ---

struct Gt {
  float P = 1.0f, a = 1.0f, m = 0.22f, l = 0.4f, c = 1.33f, b = 0.0f, exponent = 1.0f;
};
// the curve's CPU constants: l0 = (P - m) l / a, S0 = m + l0, S1 = m + a l0, CP = -a / (P - S1)
struct GtK {
  float l0, S0, S1, C2, CP;
};
inline GtK gtK(const Gt& g) {
  GtK k{};
  k.l0 = (g.P - g.m) * g.l / g.a;
  k.S0 = g.m + k.l0;
  k.S1 = g.m + g.a * k.l0;
  k.C2 = g.P - k.S1;
  k.CP = -g.a / k.C2;
  return k;
}
// one channel of exposed light x (already x E) through the GT curve, clamped 0..1
inline float gt(float x, const Gt& g) {
  if (std::fabs(g.exponent - 1.0f) >= 0.001f) {
    x = powe(std::fabs(x), g.exponent);
  }
  const GtK k = gtK(g);
  const float t = sat(x / g.m);
  const float w0 = 1.0f - t * t * (3.0f - 2.0f * t);
  const float w2 = x >= k.S0 ? 1.0f : 0.0f;
  const float w1 = 1.0f - w0 - w2;
  const float T = g.m * powe(std::fabs(x / g.m), g.c) + g.b;
  const float L = g.m + g.a * (x - g.m);
  const float S = g.P - k.C2 * std::exp(k.CP * (x - k.S0));
  return sat(T * w0 + L * w1 + S * w2);
}

inline float exposure(float bias) { return std::exp2(bias); }

// the vignette: type 0 smoothstep(sat((R - d) / s)), d = 1.414 sqrt((u - 0.5)^2 + ((v - 0.5) k)^2) + (h - 0.5) D,
// h the fixed per-pixel dither; other types 1 / (1 + r^2)^2, r = falloff |2 (uv - 0.5)|
inline float vignetteDither(float u, float v) {
  const float s = std::sin(12.9898f * u + 78.233f * v) * 43758.5469f;
  return s - std::floor(s);
}
inline float vignette0(float u, float v, float k, float R, float s, float D) {
  const float du = u - 0.5f, dv = (v - 0.5f) * k;
  const float d = 1.414f * std::sqrt(du * du + dv * dv) + (vignetteDither(u, v) - 0.5f) * D;
  const float t = sat((R - d) / s);
  return t * t * (3.0f - 2.0f * t);
}
inline float vignetteNatural(float u, float v, float falloff) {
  const float du = 2.0f * (u - 0.5f), dv = 2.0f * (v - 0.5f);
  const float r = falloff * std::sqrt(du * du + dv * dv);
  return 1.0f / ((1.0f + r * r) * (1.0f + r * r));
}

// ---------------------------------------------------------------------------- the pre-HUD filter ---

// the brightness strength for the player's level -4..+4: 1.25 - 0.0625 (level + 4)
inline float brightnessS(int level) { return 1.25f - 0.0625f * float(std::clamp(level, -4, 4) + 4); }
// the curve on one channel: s >= 1 x + k (x^2 - x), t = s - 1, k = t + (t (2 - t) - t) 0.7; s < 1 x + k (sqrt x - x),
// t = 1 - s, k = 2 t^2 (3 - 2 t)
inline float brightness(float x, float s) {
  if (s >= 1.0f) {
    const float t = std::max(s - 1.0f, 0.0f);
    const float k = t + (t * (2.0f - t) - t) * 0.7f;
    return x + k * (x * x - x);
  }
  const float t = std::max(1.0f - s, 0.0f);
  const float k = 2.0f * t * t * (3.0f - 2.0f * t);
  return x + k * (std::sqrt(std::max(x, 0.0f)) - x);
}
// the sharpen: S C - ((S - 1) / 4) (L + R + U + D), S = 3
inline float sharpen(float c, float l, float r, float u, float d) { return 3.0f * c - 0.5f * (l + r + u + d); }
// the exact sRGB encode, then the UNORM store's clamp
inline float srgbEncode(float o) {
  const float e = o < 0.0031308f ? 12.92f * o : 1.055f * std::pow(std::fabs(o), 1.0f / 2.4f) - 0.055f;
  return sat(e);
}

// --------------------------------------------------------------------------------------------- FXAA ---

// one pixel of the console FXAA (program 2) at pixel centre (px, py) in texels (t = 1 texel), fetch(x, y, rgb) a
// bilinear clamped fetch at texel coordinates (centres at i + 0.5)
template <class Fetch> inline void fxaa(const Fetch& fetch, float px, float py, float out[3]) {
  auto L = [](const float c[3]) { return lum(c[0], c[1], c[2]); };
  float cpp[3], cmp[3], cpm[3], cmm[3], M[3];
  const float zx = px - 0.75f, zy = py - 0.75f;
  fetch(zx + 1.0f, zy + 1.0f, cpp);
  fetch(zx, zy + 1.0f, cmp);
  fetch(zx + 1.0f, zy, cpm);
  fetch(zx, zy, cmm);
  fetch(px, py, M);
  const float lpp = L(cpp), lmp = L(cmp), lpm = L(cpm), lmm = L(cmm), lm = L(M);
  const float lo = std::min(lm, std::min(std::min(lpp, lmp), std::min(lpm, lmm)));
  const float hi = std::max(lm, std::max(std::max(lpp, lmp), std::max(lpm, lmm)));
  if (hi - lo < 0.0833f) {
    std::copy(M, M + 3, out);
    return;
  }
  const float dx = (lpp + lmp) - (lpm + lmm);
  const float dy = (lmp + lmm) - (lpp + lpm);
  const float reduce = std::max(0.03125f * (lpp + lmp + lpm + lmm), 0.0078125f);
  const float s = 1.0f / (std::min(std::fabs(dx), std::fabs(dy)) + reduce);
  const float Dx = std::clamp(dx * s, -8.0f, 8.0f), Dy = std::clamp(dy * s, -8.0f, 8.0f);
  float a0[3], a1[3], b0[3], b1[3], A[3], B[3];
  fetch(px + 0.1666f * Dx, py + 0.1666f * Dy, a0);
  fetch(px - 0.1666f * Dx, py - 0.1666f * Dy, a1);
  fetch(px - 0.5f * Dx, py - 0.5f * Dy, b0);
  fetch(px + 0.5f * Dx, py + 0.5f * Dy, b1);
  for (int c = 0; c < 3; c++) {
    A[c] = 0.5f * (a0[c] + a1[c]);
    B[c] = 0.5f * A[c] + 0.25f * (b0[c] + b1[c]);
  }
  const float lb = L(B);
  const float* r = lb < lo || lb > hi ? A : B;
  std::copy(r, r + 3, out);
}

} // namespace rpost
