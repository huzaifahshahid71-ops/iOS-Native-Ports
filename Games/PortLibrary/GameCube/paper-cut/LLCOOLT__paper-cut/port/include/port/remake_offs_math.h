#ifndef PORT_REMAKE_OFFS_MATH_H
#define PORT_REMAKE_OFFS_MATH_H
// The remake look's off-screen fades: the pipe link's drop shadow (the off-screen scene's light view, its blur, the
// receivers' shadow test, the sheet's light and the backdrop) and the stage curtain's planar shadow (its casters'
// minimum and the receivers' multiply, in the order of the shapes' trailing numbers). Plain C++, header only, no
// state; the WGSL in port/settings/features/room_curtain.cpp mirrors the curtain's part line for line, and
// tests/port/remake_offs_test.inc checks every function against the worked numbers the remake's behaviour gives.
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>

namespace roffm {

struct V3 {
  float x = 0, y = 0, z = 0;
};
inline V3 v3(float a, float b, float c) { return {a, b, c}; }
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline V3 norm(V3 a) {
  const float l = std::sqrt(dot(a, a));
  return l > 0 ? a * (1.0f / l) : a;
}
inline float sat(float x) { return std::clamp(x, 0.0f, 1.0f); }
inline float mix(float a, float b, float t) { return a + (b - a) * t; }
constexpr float kPi = 3.14159265358979f;
inline float rad(float deg) { return deg * kPi / 180.0f; }

// a 4x4, rows: clip = M * (x, y, z, 1)
struct M4 {
  float m[4][4]{};
};
inline M4 mul(const M4& a, const M4& b) {
  M4 r;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      float s = 0;
      for (int k = 0; k < 4; k++) {
        s += a.m[i][k] * b.m[k][j];
      }
      r.m[i][j] = s;
    }
  }
  return r;
}
struct V4 {
  float x = 0, y = 0, z = 0, w = 0;
};
inline V4 apply(const M4& a, V3 p) {
  const float v[4] = {p.x, p.y, p.z, 1.0f};
  float o[4];
  for (int i = 0; i < 4; i++) {
    o[i] = a.m[i][0] * v[0] + a.m[i][1] * v[1] + a.m[i][2] * v[2] + a.m[i][3] * v[3];
  }
  return {o[0], o[1], o[2], o[3]};
}

// ------------------------------------------------------------------------------- the pipe link's light ---
// the drop light's travel direction from its azimuth and altitude (degrees): normalize(-sin az cos alt, -sin alt,
// cos az cos alt). The reverse-light switch (the cloud event's) takes 360 - az first
inline V3 lightDir(float azDeg, float altDeg, bool reverse = false) {
  const float az = rad(reverse ? 360.0f - azDeg : azDeg), alt = rad(altDeg);
  return norm(v3(-std::sin(az) * std::cos(alt), -std::sin(alt), std::cos(az) * std::cos(alt)));
}
// the light view's distance from the origin (the fit branch, the live one): cameraOffset + 540 / tan(fovy / 2),
// the distance at which the off-screen camera's frustum is 1080 units tall
inline float fitDistance(float fovyDeg, float cameraOffset) {
  return cameraOffset + 540.0f / std::tan(rad(fovyDeg) * 0.5f);
}
// its eye: k units up the light from the world origin, E = -k D
inline V3 fitEye(V3 d, float k) { return norm(d) * -k; }
// right-handed look-at (eye, target, up), view space looking down -z
inline M4 lookAtRH(V3 eye, V3 target, V3 up) {
  const V3 f = norm(target - eye);
  const V3 s = norm(cross(f, up));
  const V3 u = cross(s, f);
  M4 v;
  v.m[0][0] = s.x, v.m[0][1] = s.y, v.m[0][2] = s.z, v.m[0][3] = -dot(s, eye);
  v.m[1][0] = u.x, v.m[1][1] = u.y, v.m[1][2] = u.z, v.m[1][3] = -dot(u, eye);
  v.m[2][0] = -f.x, v.m[2][1] = -f.y, v.m[2][2] = -f.z, v.m[2][3] = dot(f, eye);
  v.m[3][3] = 1.0f;
  return v;
}
// right-handed perspective, depth in [0, 1], no off-centre terms: x / (A t), y / t, z = -f/(f-n) z_v - n f/(f-n),
// w = -z_v
inline M4 perspectiveRH01(float fovyDeg, float aspect, float n, float f) {
  const float t = std::tan(rad(fovyDeg) * 0.5f);
  M4 p;
  p.m[0][0] = 1.0f / (aspect * t);
  p.m[1][1] = 1.0f / t;
  p.m[2][2] = -f / (f - n);
  p.m[2][3] = -n * f / (f - n);
  p.m[3][2] = -1.0f;
  return p;
}
// the stored (non-linear) depth of a point zeta units in front of the light's eye: (f/(f-n)) (1 - n/zeta)
inline float storedDepth(float zeta, float n, float f) { return (f / (f - n)) * (1.0f - n / zeta); }
// the drop-shadow view-projection: the off-screen camera's own frustum (fovy, aspect), moved k up the light to look
// at the origin, up +Y, perspective between the params' near and far
inline M4 dropViewProj(V3 d, float fovyDeg, float aspect, float cameraOffset, float n, float f) {
  const V3 eye = fitEye(d, fitDistance(fovyDeg, cameraOffset));
  return mul(perspectiveRH01(fovyDeg, aspect, n, f), lookAtRH(eye, v3(0, 0, 0), v3(0, 1, 0)));
}
// a world point's place in the drop view: uv (no y flip) and the depth z_s = sat(row 2 . P / w)
struct DropTap {
  float u = 0, v = 0, z = 0;
};
inline DropTap dropTap(const M4& vp, V3 p) {
  const V4 c = apply(vp, p);
  DropTap t;
  t.u = c.x / c.w * 0.5f + 0.5f;
  t.v = c.y / c.w * 0.5f + 0.5f;
  t.z = sat(c.z / c.w);
  return t;
}

// ------------------------------------------------------------------------------------------- the blur ---
// the blur's weights: w_i = I exp(-(B i)^2), i = 0..n-1 (n at most 12), normalised by w_0 + 2 sum_{i>=1} w_i.
// Returns n (clamped); raw gets the weights before the normalisation when given
inline int blurWeights(int n, float intensity, float bias, float out[12], float raw[12] = nullptr) {
  n = std::clamp(n, 1, 12);
  float w = 0;
  for (int i = 0; i < n; i++) {
    const float b = bias * float(i);
    out[i] = intensity * std::exp(-(b * b));
    if (raw != nullptr) {
      raw[i] = out[i];
    }
    w += i == 0 ? out[i] : 2.0f * out[i];
  }
  for (int i = 0; i < n; i++) {
    out[i] /= w;
  }
  return n;
}
// the caster's stored value: d + 0.001 (d = clip z / w), only .x kept (R8 and the D16 both clamp to 0..1)
inline float casterStore(float d) { return sat(d + 0.001f); }
// one blur pass over a row of taps d[-(n-1)..n-1] (centre at d[n-1]) of stored depths, each min(d + 0.001, 1)
// already applied: when the centre and both outer taps are equal, (1 - d, 0); else (1 - m1, m2 - m1^2) with the
// moments weighted by w_|k|. Only .x survives (the target is single-channel: the variance is dropped)
inline float blurPassX(const float* d, int n, const float* w) {
  const float c = d[n - 1], lo = d[0], hi = d[2 * n - 2];
  if (c == lo && c == hi) {
    return 1.0f - c;
  }
  float m1 = 0;
  for (int k = -(n - 1); k <= n - 1; k++) {
    m1 += w[std::abs(k)] * d[k + n - 1];
  }
  return 1.0f - m1;
}

// ------------------------------------------------------------------------- the shadow tests (Chebyshev) ---
// the variance floor: 1e-4 in every program here (the full-screen receiver's m0, the sheet's m2, the backdrop's)
constexpr float kVarFloor = 1e-4f;
// the shadow term from the blurred map's (x, y) at a receiver depth t: mean = 1 - x; s = 1 when mean is 1 or t <=
// mean; else var = max(min(y, 1), floor), p = var / (var + (t - mean)^2), s = sat((max(p, 0) - a) / (1 - a)), a =
// dropShadowAmount
inline float shadowTerm(float x, float y, float t, float a, float floor = kVarFloor) {
  const float mean = 1.0f - x;
  if (mean == 1.0f) {
    return 1.0f;
  }
  const float var = std::max(std::min(y, 1.0f), floor);
  if (t <= mean) {
    return 1.0f;
  }
  const float dz = t - mean;
  const float p = var / (var + dz * dz);
  return sat((std::max(p, 0.0f) - a) / (1.0f - a));
}
// the full-screen receiver's depth: z formed, then t_r = z + (1 - z), which is always 1
inline float receiverDepth(float z) { return z + (1.0f - z); }
// the distance-fade variant's correction from the R8 caster map c: g = maxCorr (1 - Dk) / Dk, s <- (s + g) c^2 - g
inline float fadeCorrect(float s, float c, float maxCorr, float dk) {
  const float g = maxCorr * (1.0f - dk) / dk;
  return (s + g) * c * c - g;
}
// the receivers' factor (full-screen receiver and backdrop): C + (1 - C) (1 - Dk (1 - s)) per channel
inline float shadowFactor(float s, float dk, float c) { return c + (1.0f - c) * (1.0f - dk * (1.0f - s)); }
inline V3 shadowFactor(float s, float dk, V3 c) {
  return v3(shadowFactor(s, dk, c.x), shadowFactor(s, dk, c.y), shadowFactor(s, dk, c.z));
}

// ------------------------------------------------------------------------------------ the pipe's sheet ---
// the light's facing ratio: q = min(max(-N.D, 0.001) / max(-D.z, 0.001), 1); q' = sat((q - a) / (1 - a))
inline float sheetFacing(V3 n, V3 d, float a) {
  const float q = std::min(std::max(-dot(n, d), 0.001f) / std::max(-d.z, 0.001f), 1.0f);
  return sat((q - a) / (1.0f - a));
}
// the sheet's light: F = min(max(q', 1 - Dk), (1 - Dk) + Dk s)
inline float sheetLight(float q1, float s, float dk) {
  return std::min(std::max(q1, 1.0f - dk), (1.0f - dk) + dk * s);
}
// the specular's fade by the WORLD position's z: sat((|P.z| - 1) / 99), 0 within a unit of the z = 0 plane
inline float sheetSpecFade(float pz) { return sat((std::fabs(pz) - 1.0f) / 99.0f); }
// the roughness floor: max(1 - gloss, 0.04)
inline float sheetRough(float gloss) { return std::max(1.0f - gloss, 0.04f); }
// the output: (base + spec) (C + (1 - C) F)
inline V3 sheetOut(V3 base, V3 spec, float f, V3 c) {
  return (base + spec) * v3(c.x + (1 - c.x) * f, c.y + (1 - c.y) * f, c.z + (1 - c.z) * f);
}
// the edge colour's sRGB to linear (the exact curve)
inline float srgbToLinear(float c) {
  return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
}

// ------------------------------------------------------------------------------------- the backdrop ---
// the backdrop (apply_shadow on): its own depth z_s against the map, f = (1 - Dk) + Dk s, F = C + (1 - C) f; with the
// distance fade, s corrected by the caster map first. out = A.rgb F, its depth fixed at 0.999
inline float backdropFactor(float x, float y, float zs, float a, float dk, float c, bool fade = false,
                            float casterR = 1.0f, float maxCorr = 0.6f) {
  float s = shadowTerm(x, y, zs, a);
  if (fade) {
    s = fadeCorrect(s, casterR, maxCorr, dk);
  }
  const float f = (1.0f - dk) + dk * s;
  return c + (1.0f - c) * f;
}
constexpr float kBackdropDepth = 0.999f;

// ------------------------------------------------------------------------- the pipe link's parameters ---
// what the drop shadow and the off-screen scene use for the pipe link: the pipe sheet's capture entry (the common
// set, never a room's) replaces every room key. The stated remake values
struct CaptureParams {
  float azimuth = 170, altitude = 4;
  int resolutionLevel = 1; // 0: a 180 x 180 view, 1: 720 x 720
  bool enableShadow = true, enableFrameBufferShadow = false, useSceneShadowOffset = true;
  float darkness = 0.9f, maxDarknessCorrection = 0.6f, amount = 0.0f;
  float shadowColor[3] = {0, 0, 0};
  int blurSamples = 4;
  float blurGain = 1.5f, blurBias = 0.6f;
  float near_ = 800, far_ = 1584, cameraOffset = 0;
  bool useDistanceFade = false;
  float fadeStart = 0, fadeEnd = 10;
  bool useHalfBlur = true, useRangeCheck = true;
  float lightingBlendRate = 1.0f;
  // the off-screen scene's
  float edgeColor[3] = {1, 1, 1}, dirLightColor[3] = {1, 1, 1};
  float reflectance = 0.1f, glossiness = 0.2f, opacity = 1.0f;
  bool useDetailParam = true;
};
inline CaptureParams pipeParams() { return CaptureParams{}; }
// the off-screen camera (perspective): fovy 40, 16:9, eye z = 540 / tan 20; the pipe link overwrites its near and far
// with 300 and 5000
constexpr float kOffFovy = 40.0f, kOffAspect = 16.0f / 9.0f, kPipeCamNear = 300.0f, kPipeCamFar = 5000.0f;
inline float offCameraZ() { return 540.0f / std::tan(rad(kOffFovy) * 0.5f); }
// the drop view's side by resolution level
inline int dropViewSize(int level) { return level <= 0 ? 180 : 720; }

// the pipe link's sheet for a fade: dir 0 up, 1 down, 2 left, 3 right; out (closing) or in (opening). The sheet's side
// letter is the opposite of the fade's direction (up -> D, down -> U, left -> R, right -> L)
inline char sheetSide(int dir) {
  static const char kSide[4] = {'D', 'U', 'R', 'L'};
  return dir >= 0 && dir < 4 ? kSide[dir] : '?';
}

// ---------------------------------------------------------------------------- the curtain's planar shadow ---
// a planar-shadow shape's order: the integer after the last '_' of its name, the name first cut at its "__"
// material suffix (stoi: leading digits; -1 when there are none)
inline int sortIndex(const char* name) {
  if (name == nullptr) {
    return -1;
  }
  size_t n = std::strlen(name);
  if (const char* cut = std::strstr(name, "__")) {
    n = size_t(cut - name);
  }
  size_t us = n;
  for (size_t i = n; i > 0; i--) {
    if (name[i - 1] == '_') {
      us = i - 1;
      break;
    }
  }
  if (us == n) {
    return -1;
  }
  size_t i = us + 1;
  if (i < n && (name[i] == '+' || name[i] == '-')) {
    i++;
  }
  if (i >= n || name[i] < '0' || name[i] > '9') {
    return -1;
  }
  int v = 0;
  for (; i < n && name[i] >= '0' && name[i] <= '9'; i++) {
    v = v * 10 + (name[i] - '0');
  }
  return name[us + 1] == '-' ? -v : v;
}
// how many casters a receiver of order `recv` sees: the casters before it in ascending order (orders below its own;
// shapes that share an order are all receivers or all casters, so ties never matter). 0: never shadowed
inline int castersBefore(const int* casterOrders, int nCasters, int recv) {
  int c = 0;
  for (int i = 0; i < nCasters; i++) {
    c += casterOrders[i] < recv ? 1 : 0;
  }
  return c;
}
// the target after a run of casters at one pixel: cleared to 1, each caster's red kept by the minimum
inline float casterMin(const float* reds, int n) {
  float r = 1.0f;
  for (int i = 0; i < n; i++) {
    r = std::min(r, reds[i]);
  }
  return r;
}
// a receiver's pixel after the multiply: frame x r (the target's red at that pixel)
inline V3 receiverOut(V3 frame, float r) { return frame * r; }
// the casters' colour when their pictures can't be read: the upper swags' plateau and the side shadows'
constexpr float kUpperShadowR = 0.75f, kSideShadowR = 0.58f;

} // namespace roffm

#endif
