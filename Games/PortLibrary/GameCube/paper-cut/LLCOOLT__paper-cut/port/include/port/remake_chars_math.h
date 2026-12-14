#ifndef PORT_REMAKE_CHARS_MATH_H
#define PORT_REMAKE_CHARS_MATH_H
// The remake look's character passes on the deferred path, as plain C++ (header only): the player's silhouette
// behind the map, the small objects' straight-down stencil shadows, and the whole-model fade. The WGSL in
// port/settings/features/room_chars.inc mirrors these line for line; tests/port/remake_chars_test.inc checks them
// against the remake's stated worked numbers. Stencil ops are named, never numbered.
#include "port/remake_deferred_math.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace rchm {

using rdm::sat;

// ======================================================================================= the player's silhouette ===
// the fill colour: sRGB (45, 30, 20) decoded to linear; its strength 0.75 x E
inline void silColour(float c[3]) {
  c[0] = rdm::byteDecode(45);
  c[1] = rdm::byteDecode(30);
  c[2] = rdm::byteDecode(20);
}
constexpr float kSilAlpha = 0.75f;
// the visibility thresholds (Tb, Te) and the fade's time R (seconds) at the game's 30 calcs a second
constexpr float kSilTb = 0.0f, kSilTe = 0.01f, kSilR = 0.2f;
// the per-calc rate k = 1 - 0.98^(R x 30)
inline float silK() { return 1.0f - std::pow(0.98f, kSilR * 30.0f); }
// the visible share V of the field player's samples: the largest shape's visible count over it plus the largest
// shape's hidden count (maxima, not sums), at most 1; 0 when nothing was counted
inline float silVisibility(uint32_t visMax, uint32_t hidMax) {
  const uint32_t t = visMax + hidMax;
  return t == 0 ? 0.0f : std::min(float(visMax) / float(t), 1.0f);
}
// the fade's state: E (starts 1), the fade-in hold (m_FadeState), the fix mode (0 run, 1 / 2 count down, 3 frozen)
struct SilState {
  float E = 1.0f;
  int fadeState = 0;
  int fix = 0;
  bool hidden = false; // (hidden by script or the Stop state: nothing drawn)
};
// one calc (Silhouette::calc): the fix first, then the target from V, the step toward it
inline void silCalc(SilState& s, float V) {
  if (s.fix == 1 || s.fix == 2) {
    s.fix--;
    return;
  }
  if (s.fix == 3) {
    return;
  }
  const float a = s.fadeState < 1 ? V : 1.0f;
  const float t = sat((a - kSilTb) / (kSilTe - kSilTb));
  s.E = s.E + silK() * ((1.0f - t) - s.E);
  if (s.fadeState > 0) {
    s.fadeState--;
  }
}
// EnableSilhouette after a hide (and the Stop state's exit): a = 1, E = 0, two held calcs, then shown
inline void silShow(SilState& s) {
  if (s.hidden) {
    s.E = 0.0f;
    s.fadeState = 2;
    s.hidden = false;
  }
}
// the occluder's factor f (the extra-material float e76): 1 where the G-buffer row is 0, else 0 for the paper rows
// 14 / 15 (NoLighting) and 1 for the lit rows
inline float silE76(int row) { return row == 0 ? 1.0f : (row == 14 || row == 15) ? 0.0f : 1.0f; }
// the fill over the tonemapped pixel: dst' = C 0.75 E f + dst (1 - 0.75 E f)
inline rdm::V3 silFill(rdm::V3 dst, float E, float f) {
  float c[3];
  silColour(c);
  const float a = kSilAlpha * E * f;
  return rdm::v3(c[0] * a + dst.x * (1.0f - a), c[1] * a + dst.y * (1.0f - a), c[2] * a + dst.z * (1.0f - a));
}

// ===================================================================================== the stencil shadows (0x68) ===
// the kinds by the bone's #h9b7aa806d546a3e9: 2 ellipse, 3 box (the volume's own flat darkness: no asset uses it), 4 circle,
// 5 the rounded box
enum Kind : int { kEllipse = 2, kBox = 3, kCircle = 4, kRichBox = 5 };
// the bone's StencilShadowParams when it has none: length, darkness, blur, radius
constexpr float kSsDefault[4] = {6.0f, 0.5f, 0.5f, 0.0f};
constexpr float kSsDarkness = 0.5f; // (the object's own m_Darkness, the box kind's)
// a field item's records: length 2, the end fade on (inverted); a script length is clamped 0.5..1000
constexpr float kSsItemLength = 2.0f;
inline float ssLengthClamp(float l) { return std::clamp(l, 0.5f, 1000.0f); }

// one caster record this frame: its bone's world matrix (columns X, Y, Z, translation T; world = the remake room's
// axes, y up), its kind and values; len signed (negative: inverted, the end fade)
struct Caster {
  float X[3]{}, Y[3]{}, Z[3]{}, T[3]{};
  int kind = kRichBox;
  float len = 6.0f, dark = 0.5f, blur = 0.5f, radius = 0.0f;
};
// its instance as the volume and footprint programs read it: the 3x4 matrix (rows of [X Y Z T]) and P, P2, P3, plus
// the extrusion E (|length| for the rich kinds, the signed length for the box) and the near-plane offset O
struct Instance {
  float m[3][4]{};
  float P[4]{}, P2[4]{}, P3[4]{};
  float E = 0.0f, O = 0.0f;
  int kind = kRichBox;
};
// the cull box: the 8 corners T +- X/2 +- Y/2 +- Z/2, its bottom lowered by |length|
inline void ssAabb(const Caster& c, float lo[3], float hi[3]) {
  for (int k = 0; k < 3; k++) {
    const float e = 0.5f * (std::fabs(c.X[k]) + std::fabs(c.Y[k]) + std::fabs(c.Z[k]));
    lo[k] = c.T[k] - e;
    hi[k] = c.T[k] + e;
  }
  lo[1] -= std::fabs(c.len);
}
// the near-plane fix: n0 the near plane's centre, nc its bottom-right corner (both world); when the box is within
// |nc - n0| of n0, O = max.y - nc.y (negative raises the top face to the corner), else 0
inline float ssNearOffset(const float lo[3], const float hi[3], const float n0[3], const float nc[3]) {
  float d2 = 0.0f, r2 = 0.0f;
  for (int k = 0; k < 3; k++) {
    const float q = std::clamp(n0[k], lo[k], hi[k]) - n0[k];
    d2 += q * q;
    r2 += (nc[k] - n0[k]) * (nc[k] - n0[k]);
  }
  return d2 <= r2 ? hi[1] - nc[1] : 0.0f;
}
// a, b, u: half the largest horizontal projection of an axis (ties: X over Y, then Z only if strictly larger), its
// normalised (x, z), half the largest extent across u
inline void ssAxes(const Caster& c, float& a, float& b, float u[2]) {
  const float* ax[3] = {c.X, c.Y, c.Z};
  float L[3];
  for (int i = 0; i < 3; i++) {
    L[i] = std::sqrt(ax[i][0] * ax[i][0] + ax[i][2] * ax[i][2]);
  }
  int w = L[1] > L[0] ? 1 : 0;
  if (L[2] > L[w]) {
    w = 2;
  }
  const float lw = L[w];
  u[0] = lw > 0.0f ? ax[w][0] / lw : 1.0f;
  u[1] = lw > 0.0f ? ax[w][2] / lw : 0.0f;
  a = 0.5f * lw;
  float bm = 0.0f;
  for (int i = 0; i < 3; i++) {
    bm = std::max(bm, std::fabs(ax[i][0] * u[1] - ax[i][2] * u[0]));
  }
  b = 0.5f * bm;
}
inline Instance ssInstance(const Caster& c, float O) {
  Instance in;
  in.kind = c.kind;
  for (int r = 0; r < 3; r++) {
    in.m[r][0] = c.X[r];
    in.m[r][1] = c.Y[r];
    in.m[r][2] = c.Z[r];
    in.m[r][3] = c.T[r];
  }
  in.O = O;
  in.E = c.kind == kBox ? c.len : std::fabs(c.len);
  const float blurInv = c.blur > 1e-4f ? 1.0f / c.blur : 0.0f;
  if (c.kind == kBox) {
    const float p[4] = {c.len, O, 0.0f, 1.0f};
    std::copy(p, p + 4, in.P);
    return in;
  }
  if (c.kind == kCircle) {
    const float lx = std::sqrt(c.X[0] * c.X[0] + c.X[1] * c.X[1] + c.X[2] * c.X[2]);
    const float lz = std::sqrt(c.Z[0] * c.Z[0] + c.Z[1] * c.Z[1] + c.Z[2] * c.Z[2]);
    const float p[4] = {c.T[0], c.T[2], lx > 0.0f ? 1.0f / (0.5f * lx) : 0.0f, lz > 0.0f ? 1.0f / (0.5f * lz) : 0.0f};
    const float p2[4] = {c.dark, c.len, 0.0f, 0.0f};
    const float p3[4] = {1.0f - c.blur, blurInv, 1.0f, O};
    std::copy(p, p + 4, in.P);
    std::copy(p2, p2 + 4, in.P2);
    std::copy(p3, p3 + 4, in.P3);
    return in;
  }
  float a, b, u[2];
  ssAxes(c, a, b, u);
  if (c.kind == kEllipse) {
    const float p[4] = {c.T[0], c.T[2], b > 0.0f ? 1.0f / b : 0.0f, a > 0.0f ? b / a : 0.0f};
    const float p2[4] = {c.dark, c.len, u[0], u[1]};
    const float p3[4] = {1.0f - c.blur, blurInv, 1.0f, O};
    std::copy(p, p + 4, in.P);
    std::copy(p2, p2 + 4, in.P2);
    std::copy(p3, p3 + 4, in.P3);
    return in;
  }
  // the rounded box: (T.x, T.z, hb = b, ha = a); r = min(ha, hb, radius); w = blur r
  const float r = std::min(std::min(a, b), c.radius);
  const float w = c.blur * r;
  const float p[4] = {c.T[0], c.T[2], b, a};
  const float p2[4] = {c.dark, c.len, u[0], u[1]};
  std::copy(p, p + 4, in.P);
  std::copy(p2, p2 + 4, in.P2);
  if (w > 0.0f) {
    const float p3[4] = {w, 1.0f / w, r, O};
    std::copy(p3, p3 + 4, in.P3);
  } else {
    const float p3[4] = {0.0f, 0.0f, r, O};
    std::copy(p3, p3 + 4, in.P3);
  }
  return in;
}
// the volume's vertex (pass 0 and the rich pass 1): Nw.y of its face's normal through the matrix, unnormalised;
// d = -Nw.y >= 0 (down or sideways) drops by E, an up face by O; pass 1 drops a d == 0 face by both
inline float ssVertexDrop(float nwY, int pass, float E, float O) {
  const float d = -nwY;
  if (pass == 1 && d == 0.0f) {
    return E + O;
  }
  return d >= 0.0f ? E : O;
}
// the caster's bottom (B = T.y - |y - T.y|, the vertex's y before its drop)
inline float ssBottom(float ty, float y) { return ty - std::fabs(y - ty); }
// the footprint, pass 1 (B.7): a world point (X, Y, Z) below the caster, its bottom B
inline float ssAlpha(const Instance& in, float X, float Y, float Z, float B) {
  const float q[2] = {X - in.P[0], Z - in.P[1]};
  const float h = std::max(0.0f, B - Y);
  const float L1 = std::max(std::fabs(in.P2[1]), 1e-4f);
  const float Lc = std::min(L1, 2.0f);
  const float f = sat((h - (L1 - Lc)) / Lc);
  const float g = in.P2[1] < 0.0f ? 1.0f : 0.0f;
  const float D = in.P2[0];
  float a0 = 0.0f;
  if (in.kind == kRichBox) {
    const float u[2] = {in.P2[2], in.P2[3]};
    const float s = q[0] * u[0] + q[1] * u[1];
    const float px = q[0] - s * u[0], pz = q[1] - s * u[1];
    const float p = std::sqrt(px * px + pz * pz);
    const float r = in.P3[2], w = in.P3[0];
    const float dx = std::max(std::fabs(s) - (in.P[3] - r), 0.0f);
    const float dy = std::max(p - (in.P[2] - r), 0.0f);
    const float dl = std::sqrt(dx * dx + dy * dy);
    if (w > 0.0f) {
      const float e = sat((dl - (r - w)) / w);
      a0 = D * (1.0f - e * e);
    } else {
      a0 = dl <= r ? D : 0.0f;
    }
  } else {
    float e;
    if (in.kind == kEllipse) {
      const float u[2] = {in.P2[2], in.P2[3]};
      const float s = q[0] * u[0] + q[1] * u[1];
      const float vx = q[0] - s * u[0], vz = q[1] - s * u[1];
      const float k = in.P[3]; // (b / a)
      const float ex = vx + s * u[0] * k, ez = vz + s * u[1] * k;
      e = sat(std::sqrt(ex * ex + ez * ez) * in.P[2]);
    } else {
      e = sat(std::sqrt(q[0] * q[0] + q[1] * q[1]) * in.P[2]);
    }
    a0 = e * e >= in.P3[0] ? D * (1.0f - e * e) * in.P3[1] : D;
  }
  return a0 * (1.0f - g * f);
}
// the mask's 8-bit store, then the composite: lit (1 - A)
inline float ssStore(float a) { return std::round(sat(a) * 255.0f) / 255.0f; }
inline rdm::V3 ssComposite(rdm::V3 lit, float A) { return lit * (1.0f - A); }

// the volume's mesh: a unit cube +-0.5, 24 vertices (4 a face, each with its face normal), 108 indices: the 12 face
// triangles, then 24 triangles of zero-area quads along the 12 edges (closing the volume once the faces part).
// Faces wind counter-clockwise seen from outside (right-handed, y up)
struct CubeMesh {
  std::array<float, 24 * 7> v{}; // position xyz w(1), normal xyz
  std::array<uint32_t, 108> idx{};
};
inline CubeMesh ssCube() {
  CubeMesh m;
  // per face: its normal n and tangents t, b with t x b = n
  const float F[6][3][3] = {
      {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}},  {{-1, 0, 0}, {0, 0, 1}, {0, 1, 0}}, {{0, 1, 0}, {0, 0, 1}, {1, 0, 0}},
      {{0, -1, 0}, {1, 0, 0}, {0, 0, 1}}, {{0, 0, 1}, {1, 0, 0}, {0, 1, 0}},  {{0, 0, -1}, {0, 1, 0}, {1, 0, 0}},
  };
  const float cs[4][2] = {{-0.5f, -0.5f}, {0.5f, -0.5f}, {0.5f, 0.5f}, {-0.5f, 0.5f}};
  float pos[24][3];
  for (int f = 0; f < 6; f++) {
    for (int c = 0; c < 4; c++) {
      const int i = f * 4 + c;
      for (int k = 0; k < 3; k++) {
        pos[i][k] = 0.5f * F[f][0][k] + cs[c][0] * F[f][1][k] + cs[c][1] * F[f][2][k];
        m.v[size_t(i) * 7 + size_t(k)] = pos[i][k];
        m.v[size_t(i) * 7 + 4 + size_t(k)] = F[f][0][k];
      }
      m.v[size_t(i) * 7 + 3] = 1.0f;
    }
  }
  size_t n = 0;
  for (int f = 0; f < 6; f++) {
    const uint32_t b = uint32_t(f * 4);
    const uint32_t t[6] = {b, b + 1, b + 2, b, b + 2, b + 3};
    for (uint32_t x : t) {
      m.idx[n++] = x;
    }
  }
  auto same = [&](int i, int j) {
    return pos[i][0] == pos[j][0] && pos[i][1] == pos[j][1] && pos[i][2] == pos[j][2];
  };
  // each edge once: face A's directed edge p -> q, face B's q -> p; the quad A_q, A_p, B_p, B_q
  for (int fa = 0; fa < 6; fa++) {
    for (int c = 0; c < 4; c++) {
      const int ap = fa * 4 + c, aq = fa * 4 + (c + 1) % 4;
      for (int fb = fa + 1; fb < 6; fb++) {
        int bp = -1, bq = -1;
        for (int d = 0; d < 4; d++) {
          if (same(fb * 4 + d, ap)) {
            bp = fb * 4 + d;
          }
          if (same(fb * 4 + d, aq)) {
            bq = fb * 4 + d;
          }
        }
        if (bp >= 0 && bq >= 0 && n + 6 <= m.idx.size()) {
          const uint32_t t[6] = {uint32_t(aq), uint32_t(ap), uint32_t(bp), uint32_t(aq), uint32_t(bp), uint32_t(bq)};
          for (uint32_t x : t) {
            m.idx[n++] = x;
          }
        }
      }
    }
  }
  return m;
}

// =========================================================================================== the model fade (0x88) ===
// the fade types: 0 none (drawn, or hidden at NEAR_HIDE), 1 in, 2 out, 3 locked, 4 drawn through the fade pass at its
// own opacity
struct Fade {
  int type = 0, prev = 0;
  float rate = 0.0f, step = 0.0f;
  bool nearHide = false;
  float f = 1.0f, t4 = 0.0f; // (the constants this calc: [0] f, [1] the type-4 flag)
};
constexpr float kFadeStep = 0.12f;
constexpr float kFadeD = 0.01666f; // (an f32 constant: frameRate 1 x 0.01666 a calc, not 1/60)
inline void fadeStart(Fade& s, int type) {
  if (s.type == 3) {
    return;
  }
  s.prev = s.type;
  s.type = type;
  if (type == 2) {
    s.step = kFadeStep;
    if (s.prev == 0) {
      s.rate = kFadeStep;
      s.nearHide = true;
    }
  } else if (type == 1) {
    s.step = kFadeStep;
    if (s.prev == 0) {
      s.rate = 0.0f;
    }
  }
}
// one calc (ModelFadeComponent::calcFade)
inline void fadeCalc(Fade& s, float frameRate = 1.0f) {
  const float d = frameRate * kFadeD;
  if (s.type == 3) {
    return;
  }
  const bool t4 = s.type == 4;
  if (s.type == 2) {
    s.rate -= d;
  } else if (s.type == 1) {
    s.rate += d;
  }
  if (s.type == 1 || s.type == 2) {
    if (s.rate < 0.0f) {
      s.rate = 0.0f;
      s.type = 0;
    } else if (s.rate >= s.step) {
      s.rate = s.step;
      s.type = 0;
      s.nearHide = false;
    }
  }
  float f;
  if (s.type == 0) {
    f = s.nearHide ? 0.0f : 1.0f;
  } else {
    f = s.step <= 1.1920929e-7f ? 1.0f : sat(s.rate / s.step);
    if (s.type == 2) {
      f = 1.0f - std::pow(1.0f - f, 2.2f);
    }
  }
  s.f = f;
  s.t4 = t4 ? 1.0f : 0.0f;
}
// SetModelFadeToDefault
inline void fadeDefault(Fade& s) {
  s.type = 0;
  s.nearHide = false;
}
// the element programs' alpha (slot 11 holds f and the type-4 flag): 0 chara_pera / chara_mario, 1 the generic base
// and base_translucency, 2 forward_base. a0 = the albedo's alpha, op = the material's opacity
inline float fadeAlpha(int program, float f, float t4, float a0, float op) {
  if (program == 0) {
    return rdm::mix(f, op, t4);
  }
  if (program == 1) {
    return rdm::mix(f, a0 * op, t4);
  }
  return rdm::mix(a0 * op * f, a0 * op, t4);
}
// the resolve: lit' = T.rgb T.a + lit (1 - T.a), T.a not clamped (it can pass 1)
inline rdm::V3 fadeResolve(rdm::V3 T, float Ta, rdm::V3 lit) { return T * Ta + lit * (1.0f - Ta); }

// the GameCube's own alpha on a character (its pose's script colour, the map's blend) mapped onto the remake's fade:
// a fall from opaque starts the fade-out, a rise (or a return after the fade-out ended) the fade-in; a character first
// seen see-through, or still see-through when the fade-out ends, draws through the fade pass at that alpha (type 4,
// its opacity the GameCube's alpha). One step a calc
struct FadeDriver {
  Fade s;
  float prevA = 1.0f;
  float opacity = 1.0f; // (type 4's opacity)
  bool seen = false;
};
// whether the character is drawn at all this calc (false: hidden after its fade-out)
inline bool fadeDrive(FadeDriver& d, float a) {
  a = sat(a);
  constexpr float kOpaque = 1.0f - 0.5f / 255.0f, kGone = 0.5f / 255.0f;
  if (!d.seen) {
    d.seen = true;
    d.prevA = a;
    if (a < kOpaque) {
      d.s.type = 4;
      d.opacity = a;
    }
    fadeCalc(d.s);
    return a > kGone;
  }
  const bool hidden = d.s.type == 0 && d.s.nearHide;
  if (d.s.type == 4) {
    if (a >= kOpaque) {
      d.s.type = 0;
      d.s.nearHide = false;
    } else {
      d.opacity = a;
    }
  } else if (a < kOpaque && d.prevA >= kOpaque && (d.s.type == 0 || d.s.type == 1) && !hidden) {
    fadeStart(d.s, 2);
  } else if ((d.s.type == 2 || hidden) && a > d.prevA + 1e-6f) {
    fadeStart(d.s, 1);
  } else if (hidden && a >= kOpaque) {
    fadeStart(d.s, 1);
  }
  fadeCalc(d.s);
  if (d.s.type == 0 && d.s.nearHide && a > kGone && a < kOpaque && d.prevA <= a + 1e-6f && d.s.prev == 2) {
    // (the fade-out over, the GameCube's character still see-through and steady: at its own alpha)
    d.s.type = 4;
    d.s.nearHide = false;
    d.opacity = a;
    fadeCalc(d.s);
  }
  d.prevA = a;
  if (a <= kGone) {
    return d.s.type == 2 || d.s.type == 1; // (the GameCube's gone: the remake's fade-out still plays)
  }
  return !(d.s.type == 0 && d.s.nearHide);
}

} // namespace rchm

#endif
