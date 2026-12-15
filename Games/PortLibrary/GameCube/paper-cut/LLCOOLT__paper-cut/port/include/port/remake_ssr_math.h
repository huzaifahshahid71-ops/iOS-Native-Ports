#ifndef PORT_REMAKE_SSR_MATH_H
#define PORT_REMAKE_SSR_MATH_H
// The remake look's screen-space reflection on the deferred path: its per-pixel formulas as plain C++ (header only,
// no state). The WGSL of the trace, fill and blur (port/settings/features/room_refl.cpp, kSsrShader) and the resolve
// terms of the light pass (port/settings/features/room_deferred.cpp) mirror these line for line;
// tests/port/remake_ssr_test.inc checks them against the remake's worked floor pixel. Lengths are world (map) units
// unless a name says "px" (traced-buffer pixels); view space looks down -z.
#include <algorithm>
#include <cmath>

namespace rssr {

inline float sat(float x) { return std::clamp(x, 0.0f, 1.0f); }
inline float mix(float a, float b, float t) { return a + (b - a) * t; }
inline float smoothstep(float e0, float e1, float x) {
  const float t = sat((x - e0) / (e1 - e0));
  return t * t * (3.0f - 2.0f * t);
}

// ---- where it runs: the traced size (bufferDiv, bufferDivY; 0 = bufferDiv) ----
inline int tracedW(int w, float div) { return int(std::ceil(float(w) / std::max(div, 1.0f))); }
inline int tracedH(int h, float div, float divY) {
  return int(std::ceil(float(h) / std::max(divY > 0.0f ? divY : div, 1.0f)));
}

// ---- the mark (ssr_mask): ny' = mix(ny, |ny|, normalYAbs) >= normalYThreshold and Rz < rayZThreshold (hard cuts) ----
inline float upOf(float ny, float nyAbs) { return mix(ny, std::fabs(ny), nyAbs); }
inline bool marked(float ny, float nyAbs, float thr, float rz, float rayZ) {
  return upOf(ny, nyAbs) >= thr && rz < rayZ;
}

// ---- the trace's setup: the normal snapped to up past 0.999962; R pushed off the surface so R.N >= 0.1 ----
constexpr float kSnapUp = 0.999962f;
inline float pushOff(float rn) { return std::max(0.0f, 0.1f - rn); } // (R += N x this, then R normalised)

// ---- the ray lengths: min(side + (len - side)|Ny|, len) / max(N.V, 0.05), each key floored at 0.01 ----
inline float rayLength(float len, float side, float ny, float nv) {
  len = std::max(len, 0.01f);
  side = std::max(side, 0.01f);
  return std::min(side + (len - side) * std::fabs(ny), len) / std::max(nv, 0.05f);
}
// cut so the end stays in front of the near plane and nearer than 0.9 far (view z of the start pz < 0, of R rz), at
// least 0.001
inline float rayCut(float L, float pz, float rz, float nearZ, float farZ) {
  if (rz > 1e-6f) {
    L = std::min(L, (-nearZ - pz) / rz);
  } else if (rz < -1e-6f && farZ > 0.0f) {
    L = std::min(L, (0.9f * farZ + pz) / -rz);
  }
  return std::max(L, 0.001f);
}

// ---- the march (traced px): the near point, the strides, the loop limit ----
struct March {
  float nearPx, strideShort, strideLong, startPx;
};
// E: the ray's projected length along the major axis; strideNearLength and startStep are world lengths over the raw
// rayMaxLength_short key
inline March march(float E, float strideNearLength, float rayShort, float strideShort, float strideLong,
                   float stepLoopLimit, float startStep) {
  March m{};
  const float k = 1.0f / std::max(rayShort, 0.01f);
  m.nearPx = std::min(E * strideNearLength * k, E);
  m.strideShort = std::max(strideShort, 1.0f);
  m.strideLong = std::max(strideLong, 1.0f);
  const float count = m.nearPx / m.strideShort + (E - m.nearPx) / m.strideLong;
  const float limit = std::max(stepLoopLimit, 1.0f);
  if (count > limit) {
    m.strideShort *= count / limit;
    m.strideLong *= count / limit;
  }
  m.startPx = E * startStep * k;
  return m;
}
inline float stepCap(float hideShortStep) { return hideShortStep > 0.0f ? hideShortStep : 100.0f; }
// the binary refinement after a hit: this many halvings (the remake's count isn't known; 4 to 5 stated)
constexpr int kRefineSteps = 5;

// ---- the hit: thickness test on view depths (positive): the ray behind the scene by at most the thickness ----
inline bool hitTest(float rayDepth, float sceneDepth, float thickness) {
  const float d = rayDepth - sceneDepth;
  return d >= 0.0f && d <= thickness;
}

// ---- the hit weight a: the length fade x the screen's top-edge fade (v 0 at the bottom, 1 at the top) ----
inline float lengthFade(float dist, float L, float lf) {
  return 1.0f - smoothstep(0.0f, 1.0f, sat((dist / std::max(L, 1e-6f) - lf) / std::max(1.0f - lf, 1e-4f)));
}
inline float screenFade(float vHit, float vPix, float range) {
  return sat((1.0f - vHit) / std::max(std::min(1.0f - vPix, range), 0.0001f));
}

// ---- the colour: I(dist) = end + (begin - end) mix(u^2, u, linearRatio), u = 1 - clamp(dist / max(distance, 0.1)) ----
inline float intensity(float dist, float begin, float end, float distance, float linearRatio) {
  const float u = 1.0f - sat(dist / std::max(distance, 0.1f));
  return end + (begin - end) * mix(u * u, u, linearRatio);
}
inline float sideFace(float brightness, bool sideOn) { return sideOn ? brightness : 1.0f; }
// the store: rgb / max(colorRange, 0.1) into 8 bits; the resolve reads it back x colorRange
inline float storeScale(float colorRange) { return 1.0f / std::max(colorRange, 0.1f); }

// ---- the radius: min((Bmin + rho (Bmax - Bmin) + rho Inc dist) / max(0.02 z, 1), 1); z the positive view depth ----
inline float radius(float bmin, float bmax, float inc, float rho, float dist, float z) {
  return std::min((bmin + rho * (bmax - bmin) + rho * inc * dist) / std::max(0.02f * z, 1.0f), 1.0f);
}

// ---- the blur (one direction): s = min(r0 x blurSizeMax, 10) % of the buffer's width (vertical: 16/9 its height) ----
inline float blurN(float r0, float blurSizeMax, float size, bool vertical) {
  const float s = std::min(r0 * blurSizeMax, 10.0f);
  return std::max(s / 100.0f * (vertical ? 16.0f / 9.0f : 1.0f) * size, 2.0f);
}
inline float blurDelta(float n, float countMax) { return std::max(n / std::max(countMax, 1.0f), 1.0f); }
// pairs at +-k delta for k >= 1 while k delta <= n / 2 + 0.1
inline int blurPairs(float n, float delta) {
  int k = 0;
  while (float(k + 1) * delta <= n / 2.0f + 0.1f) {
    k++;
  }
  return k;
}
inline float blurFalloff(float x, float n) { return 1.0f - smoothstep(0.0f, 0.8f * n, x); }
inline float blurColourWeight(float w, float a) { return w * (0.999f * a + 0.001f); }

// ---- the resolve's fades ----
inline float nFade(float upPrime, float thr) { return sat(20.0f * (upPrime - thr)); }
inline float rzInv(float t) {
  return 1.0f / (std::max(t, -0.999f) - std::max(t - std::max(0.3f * (1.0f - 0.9f * std::fabs(t)), 0.01f), -1.0f));
}
inline float zFade(float t, float rz) { return sat((t - rz) * rzInv(t)); }

// ---- the resolve's mix, one channel (D = directColorRatio, <= 0 sent as -1). base = E M desat(IBL); EM = E M;
// S the traced colour; f90p = f90 mixed to 1 by metal; desatS = S through the IBL's desaturation (the D <= 0 mode);
// lobe the sun lobe; out = aoT x (spec + (1 - w) lobe) ----
inline float resolve(float D, float w, float base, float EM, float S, float desatS, float f90p, float lobe,
                     float aoT) {
  const float spec = D > 0.0f ? (1.0f - w) * base + w * ((1.0f - D) * EM * S + D * f90p * S)
                              : (1.0f - w) * base + w * EM * desatS;
  return aoT * (spec + (1.0f - w) * lobe);
}

// ---- the end-of-pass stencil filter: bits 0..3 zeroed; the after-reflection redraw puts back 0x08 and (its own
// shadow receiver) 0x01 on its pixels ----
inline unsigned stencilAfter(unsigned st) { return (st & 0x08u) != 0u ? (st & 0xF9u) : (st & 0xF0u); }

} // namespace rssr

#endif
