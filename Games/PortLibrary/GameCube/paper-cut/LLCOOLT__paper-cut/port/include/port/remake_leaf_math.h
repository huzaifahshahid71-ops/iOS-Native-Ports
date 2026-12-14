// The remake look's tracing-paper leaves (the canopy cards): their own forward light, as the remake draws them after
// the light pass and the forward opaque draws, before the bloom. Header-only; the CPU side of the deferred path's
// leaf picture (remake_3d.cpp leafRamp) and its check (room_deferred.cpp checkFwdTap) both use it.
//
// Each layer group has a box (remake room units). Its layer lights sit on the box's faces: the front one at
// z = zmax - absorption shining down -z, the back one at z = zmin + absorptionPower shining up +z, the added ones at
// y = ymax - offset0 (shining down) and y = ymin + offset1 (shining up). Each gives colour x intensity /
// (f1 + f2 |d| + f3 d^2), d the signed distance from its plane along its way, per pixel. The back one is weighted by
// the layer's thickness, at least 1 - maxLayerAlpha. Then:
//   sun shading off: clamp(albedo x lights, 0, 1) + albedo x (1 + emission.x)
//   sun shading on:  clamp(albedo x lights, 0, 1) + albedo x (probes + diffuse IBL + half-Lambert-squared sun +
//                    emission.x)
// The light depends on y and z alone, so the deferred path draws it from pictures over (y, z) of the group's box,
// read at each fragment's room position. The thickness g comes from the layer pass, drawn first: a buffer cleared
// to green 1, alpha 1, the cards front to back, each (c = _a0's A x opacity, t = _a0's G byte / 255 x
// layerAlphaScale) taking green to clamp(green - t (1 - alpha), 0, 1) and alpha to alpha (1 - c): the first card at
// a pixel never lowers it (rdm::leafLayer). So the deferred path keeps two pictures, the front part (front and added
// lights) and the back light, each x the albedo, and a constant rest; per pixel
//   clamp(front + back x max(g, 1 - maxLayerAlpha), 0, 1) + rest
#ifndef PORT_REMAKE_LEAF_MATH_H
#define PORT_REMAKE_LEAF_MATH_H

#include <algorithm>
#include <cmath>
#include <cstdint>

#include "port/remake_deferred_math.h"

namespace rlf {

using rdm::V3;
using rdm::v3;

struct Layer {
  float zlo = 0, zhi = 0, ylo = 0, yhi = 0; // the group's box (remake room)
  float front[3]{}, frontAtt[3]{1, 0, 0}, absorb = 0;   // (colour x intensity)
  float back[3]{}, backAtt[3]{1, 0, 0}, absorbPow = 0;  // (colour x intensity)
  bool addOn[2]{false, false};
  float add[2][3]{}, addAtt[2][3]{{1, 0, 0}, {1, 0, 0}}, addOff[2]{0, 0}; // (colour x intensity)
  float albedo[3]{0.617f, 0.617f, 0.617f}; // _a0's red (206, linear) x albedoMulColor (linear)
  float maxLayerAlpha = 0.7f;
  bool sun = false;   // the material's sun shading option
  float rest[3]{};    // sun shading on: probes + diffuse IBL + sun x half-Lambert squared (not yet x the albedo)
  float emission = 0; // the material's emission.x
};

// one light's falloff along its way: 1 / (f1 + f2 |d| + f3 d^2) (rdm::leafFalloff, its denominator kept off 0)
inline float fall(float d, const float f[3]) {
  return 1.0f / std::max(f[0] + f[1] * std::fabs(d) + f[2] * d * d, 1e-4f);
}
// the lights' sum at (y, z); g the layer's thickness there (1: a single card)
inline V3 lights(const Layer& L, float y, float z, float g = 1.0f) {
  const float dF = (L.zhi - L.absorb) - z;
  const float dB = z - (L.zlo + L.absorbPow);
  const float dA[2] = {(L.yhi - L.addOff[0]) - y, y - (L.ylo + L.addOff[1])};
  const float fF = fall(dF, L.frontAtt);
  const float fB = fall(dB, L.backAtt) * rdm::leafBackWeight(g, L.maxLayerAlpha);
  V3 s = v3(L.front[0], L.front[1], L.front[2]) * fF + v3(L.back[0], L.back[1], L.back[2]) * fB;
  for (int i = 0; i < 2; i++) {
    if (L.addOn[i]) {
      s = s + v3(L.add[i][0], L.add[i][1], L.add[i][2]) * fall(dA[i], L.addAtt[i]);
    }
  }
  return s;
}

// the card's colour at (y, z): linear, before the exposure
inline V3 out(const Layer& L, float y, float z, float g = 1.0f) {
  const V3 a = v3(L.albedo[0], L.albedo[1], L.albedo[2]);
  if (!L.sun) {
    return rdm::leafOutNoSun(a, lights(L, y, z, g), L.emission);
  }
  const V3 c = a * lights(L, y, z, g);
  return v3(rdm::sat(c.x), rdm::sat(c.y), rdm::sat(c.z)) +
         a * (v3(L.rest[0], L.rest[1], L.rest[2]) + v3(L.emission));
}

// the deferred path's leaf picture: kN x kN texels over the box, rows down y (ylo first), columns across z (zlo first),
// each the colour at its texel's middle / kScale, sRGB-encoded (an RGBA8 sRGB texture: the shader's fetch x kScale)
constexpr int kN = 64;
constexpr float kScale = 2.0f;
inline void picture(const Layer& L, uint8_t* rgba) {
  for (int iy = 0; iy < kN; iy++) {
    const float y = L.ylo + (L.yhi - L.ylo) * (float(iy) + 0.5f) / float(kN);
    for (int iz = 0; iz < kN; iz++) {
      const float z = L.zlo + (L.zhi - L.zlo) * (float(iz) + 0.5f) / float(kN);
      const V3 c = out(L, y, z);
      uint8_t* q = rgba + (size_t(iy) * kN + size_t(iz)) * 4;
      const float ch[3] = {c.x, c.y, c.z};
      for (int k = 0; k < 3; k++) {
        q[k] = uint8_t(rdm::srgbEncode(ch[k] / kScale) * 255.0f + 0.5f);
      }
      q[3] = 0xFF;
    }
  }
}
// the layer pass's split: the front part (the front light and the added ones) and the back light, unweighted
inline V3 frontPart(const Layer& L, float y, float z) {
  Layer f = L;
  f.back[0] = f.back[1] = f.back[2] = 0.0f;
  return lights(f, y, z);
}
inline V3 backPart(const Layer& L, float z) {
  return v3(L.back[0], L.back[1], L.back[2]) * fall(z - (L.zlo + L.absorbPow), L.backAtt);
}
// the constant rest after the clamp: albedo x (1 + emission) with sun shading off, albedo x (probes + IBL + sun +
// emission) with it on
inline V3 rest(const Layer& L) {
  const V3 a = v3(L.albedo[0], L.albedo[1], L.albedo[2]);
  return L.sun ? a * (v3(L.rest[0], L.rest[1], L.rest[2]) + v3(L.emission)) : a * (1.0f + L.emission);
}
// the card's colour from the split: clamp(front + back x the thickness weight) + rest (= out(L, y, z, g))
inline V3 outSplit(const V3& front, const V3& back, const V3& rst, float g, float maxLayerAlpha) {
  const V3 c = front + back * rdm::leafBackWeight(g, maxLayerAlpha);
  return v3(rdm::sat(c.x), rdm::sat(c.y), rdm::sat(c.z)) + rst;
}
// the deferred path's two pictures (as picture(): kN x kN, / kScale, sRGB): albedo x the front part, albedo x the
// back light
inline void pictures(const Layer& L, uint8_t* front, uint8_t* back) {
  const V3 a = v3(L.albedo[0], L.albedo[1], L.albedo[2]);
  for (int iy = 0; iy < kN; iy++) {
    const float y = L.ylo + (L.yhi - L.ylo) * (float(iy) + 0.5f) / float(kN);
    for (int iz = 0; iz < kN; iz++) {
      const float z = L.zlo + (L.zhi - L.zlo) * (float(iz) + 0.5f) / float(kN);
      const V3 f = a * frontPart(L, y, z), b = a * backPart(L, z);
      const float ch[2][3] = {{f.x, f.y, f.z}, {b.x, b.y, b.z}};
      uint8_t* q[2] = {front + (size_t(iy) * kN + size_t(iz)) * 4, back + (size_t(iy) * kN + size_t(iz)) * 4};
      for (int p = 0; p < 2; p++) {
        for (int k = 0; k < 3; k++) {
          q[p][k] = uint8_t(rdm::srgbEncode(std::min(ch[p][k] / kScale, 1.0f)) * 255.0f + 0.5f);
        }
        q[p][3] = 0xFF;
      }
    }
  }
}
// the picture's coordinates of a room point: (s across z, t down y), 0..1 over the box
inline void pictureUv(const Layer& L, float y, float z, float& s, float& t) {
  s = (z - L.zlo) / std::max(L.zhi - L.zlo, 1e-3f);
  t = (y - L.ylo) / std::max(L.yhi - L.ylo, 1e-3f);
}

} // namespace rlf

#endif
