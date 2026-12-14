#ifndef PORT_REMAKE_NMAP_MATH_H
#define PORT_REMAKE_NMAP_MATH_H
// The remake look's normal maps (use_normal_map): the vertex tangent (_t0, R8G8B8A8 SNORM: xyz the tangent, w the
// handedness), the BC5 SNORM normal texel read as -1..1 as sampled (no x 2 - 1), the bent normal
// n = nx T + ny B + nz N with B = cross(N, T) w and nz = sqrt(sat(1 - nx^2 - ny^2)), N and T each normalised on its
// own and n NOT normalised after; the normal map's UV (use_normal_uv 1: UV0 through texsrt2, 0: UV1 through
// #h6a3ba0e1d88d6fa0) as a 2x3 (u' = u m0 + v m2 + m4, v' = u m1 + v m3 + m5); and the deferred G-buffer's t1 encode of n in
// view space (xy = n.xy / sqrt(2 |n.z| + 2) 0.5 + 0.5, z's sign in the 2-bit alpha, which also carries the
// after-reflection bit: remake_deferred_math.h packT1a). Plain C++, header only, no state; the WGSL in
// port/settings/features/room_deferred.cpp (fs_main, fwd_shade) mirrors it line for line, and
// tests/port/remake_nmap_test.inc checks it against the remake's worked texel.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace rnmm {

struct V3 {
  float x = 0, y = 0, z = 0;
};
inline V3 v3(float a, float b, float c) { return {a, b, c}; }
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline V3 norm(V3 a) {
  const float l = std::sqrt(dot(a, a));
  return l > 0 ? a * (1.0f / l) : a;
}
inline float sat(float x) { return std::clamp(x, 0.0f, 1.0f); }

// an SNORM8 component (the tangent's, a BC5 SNORM endpoint): b / 127, -128 read as -1
inline float snorm8(int8_t b) { return std::max(float(b) / 127.0f, -1.0f); }
// the tangent's handedness as the pixel takes it: the interpolated w's sign (+1 at 0)
inline float handedness(float w) { return w < 0.0f ? -1.0f : 1.0f; }

// the bent normal (pixel stage steps 1-5): nI, tI the interpolated normal and tangent, w the handedness,
// (nx, ny) the texel as sampled (-1..1)
inline float nmZ(float nx, float ny) { return std::sqrt(sat(1.0f - nx * nx - ny * ny)); }
inline V3 perturb(V3 nI, V3 tI, float w, float nx, float ny) {
  const V3 n = norm(nI);
  const V3 t = norm(tI);
  const V3 b = cross(n, t) * w;
  return t * nx + b * ny + n * nmZ(nx, ny);
}

// a texsrt parameter (mode, scale x, y, rotation, translation x, y) as the 2x3 the shader applies: the same matrix
// our colour texture's texsrt0 takes (remake_material.cpp, the Maya mode), m0..m5 so that
// u' = u m0 + v m2 + m4, v' = u m1 + v m3 + m5
inline void srtMatrix(float sx, float sy, float rot, float tx, float ty, float m[6]) {
  const float c = std::cos(rot), s = std::sin(rot);
  m[0] = sx * c;
  m[2] = sx * s;
  m[4] = sx * ((-0.5f * c) - (0.5f * s - 0.5f) - tx);
  m[1] = -sy * s;
  m[3] = sy * c;
  m[5] = sy * ((0.5f * s) - (0.5f * c + 0.5f) + ty) + 1.0f;
}
inline void srtApply(const float m[6], float u, float v, float& uo, float& vo) {
  uo = u * m[0] + v * m[2] + m[4];
  vo = u * m[1] + v * m[3] + m[5];
}
// the normal map's UV: use_normal_uv 1 UV0 (through texsrt2), 0 UV1 (through #h6a3ba0e1d88d6fa0); m the chosen one's 2x3
inline void nmUv(bool useUv0, const float m[6], const float uv0[2], const float uv1[2], float out[2]) {
  const float* s = useUv0 ? uv0 : uv1;
  srtApply(m, s[0], s[1], out[0], out[1]);
}

// one BC5 SNORM block (16 bytes: x's 8, then y's) to its 16 texels' (x, y) as SNORM8, row-major: each channel's two
// endpoints (-128 read as -127), 6 steps between them when the first is the larger, else 4 and the ends -127 and
// 127 (the public BC4/BC5 signed rule). For a device that samples no BC format: uploaded as RGBA8 SNORM
inline void bc5sBlock(const uint8_t* blk, int8_t out[16][2]) {
  for (int c = 0; c < 2; c++) {
    const uint8_t* b = blk + 8 * c;
    float a[8];
    a[0] = float(std::max(int(int8_t(b[0])), -127));
    a[1] = float(std::max(int(int8_t(b[1])), -127));
    if (a[0] > a[1]) {
      for (int i = 1; i < 7; i++) {
        a[i + 1] = (float(7 - i) * a[0] + float(i) * a[1]) / 7.0f;
      }
    } else {
      for (int i = 1; i < 5; i++) {
        a[i + 1] = (float(5 - i) * a[0] + float(i) * a[1]) / 5.0f;
      }
      a[6] = -127.0f;
      a[7] = 127.0f;
    }
    uint64_t bits = 0;
    for (int i = 0; i < 6; i++) {
      bits |= uint64_t(b[2 + i]) << (8 * i);
    }
    for (int i = 0; i < 16; i++) {
      out[i][c] = int8_t(std::lround(a[(bits >> (3 * i)) & 7]));
    }
  }
}

// the deferred G-buffer's t1 xy of the (view-space, not normalised) bent normal; its alpha: z's sign with the AR bit
// (remake_deferred_math.h packT1a(n.z < 0, ar))
inline void t1xy(V3 n, float out[2]) {
  const float k = 1.0f / std::sqrt(8.0f * std::fabs(n.z) + 8.0f); // (= 0.5 / sqrt(2 |z| + 2))
  out[0] = n.x * k + 0.5f;
  out[1] = n.y * k + 0.5f;
}

} // namespace rnmm

#endif
