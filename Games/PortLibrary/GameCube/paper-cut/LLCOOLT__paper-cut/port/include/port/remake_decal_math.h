#ifndef PORT_REMAKE_DECAL_MATH_H
#define PORT_REMAKE_DECAL_MATH_H
// The remake look's deferred decals as plain C++ (header only): the decal's volume (the renderer's own unit box
// placed by its bone, never the decal shape's mesh), the G-buffer point back into that box, the box's x and z
// through the #h0e31ec3668d93a34 rect as the picture's UV, the rejections (outside the box, zero alpha, the facing of
// paste type 1), the distance ramp's coordinate, the camera-inside test, the screen rect the pass rasterises, and
// the stencil tables by the decal's exclusion kind for the main pass and the after-reflection re-run. The WGSL in
// port/settings/features/room_decal.inc mirrors these line for line; tests/port/remake_decal_test.inc checks them
// against the remake's stated worked pixel. Stencil tests are named (Equal, Less), never numbered.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace rdcl {

struct V3 {
  float x = 0, y = 0, z = 0;
};
inline V3 v3(float x, float y, float z) { return V3{x, y, z}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float sat(float x) { return std::clamp(x, 0.0f, 1.0f); }

// a 3x4 affine, rows: p' = M (p, 1) (the GameCube's Mtx layout, column vectors)
struct A34 {
  float m[3][4]{};
};
inline V3 apply(const A34& a, V3 p) {
  return v3(a.m[0][0] * p.x + a.m[0][1] * p.y + a.m[0][2] * p.z + a.m[0][3],
            a.m[1][0] * p.x + a.m[1][1] * p.y + a.m[1][2] * p.z + a.m[1][3],
            a.m[2][0] * p.x + a.m[2][1] * p.y + a.m[2][2] * p.z + a.m[2][3]);
}

// ---------------------------------------------------------------------------------------- the volume ---
// B = S W_bone (row vectors), S = diag(DP[1], DP[3], DP[2]): in column vectors the bone's matrix (its model-view
// here: the view x place x the bone's world, so the box lands in view space like the G-buffer's points) with its x
// column scaled by DP[1], its y column by DP[3] and its z column by DP[2]; the translation as it is. DP[0] isn't read
inline A34 boxMatrix(const float bone[3][4], float dp1, float dp2, float dp3) {
  A34 b;
  for (int r = 0; r < 3; r++) {
    b.m[r][0] = bone[r][0] * dp1;
    b.m[r][1] = bone[r][1] * dp3;
    b.m[r][2] = bone[r][2] * dp2;
    b.m[r][3] = bone[r][3];
  }
  return b;
}
// the full affine inverse of B (false: singular, the decal not drawn)
inline bool inverse(const A34& a, A34& o) {
  const float(*m)[4] = a.m;
  const float c00 = m[1][1] * m[2][2] - m[1][2] * m[2][1];
  const float c01 = m[1][2] * m[2][0] - m[1][0] * m[2][2];
  const float c02 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
  const float det = m[0][0] * c00 + m[0][1] * c01 + m[0][2] * c02;
  if (!(std::fabs(det) > 1e-30f)) {
    return false;
  }
  const float k = 1.0f / det;
  o.m[0][0] = c00 * k;
  o.m[0][1] = (m[0][2] * m[2][1] - m[0][1] * m[2][2]) * k;
  o.m[0][2] = (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * k;
  o.m[1][0] = c01 * k;
  o.m[1][1] = (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * k;
  o.m[1][2] = (m[0][2] * m[1][0] - m[0][0] * m[1][2]) * k;
  o.m[2][0] = c02 * k;
  o.m[2][1] = (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * k;
  o.m[2][2] = (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * k;
  for (int r = 0; r < 3; r++) {
    o.m[r][3] = -(o.m[r][0] * m[0][3] + o.m[r][1] * m[1][3] + o.m[r][2] * m[2][3]);
  }
  return true;
}
// the box's eight corners in its own space: x, z in +-0.5, y from 0 (the top face, the bone's origin) down to -1
inline V3 corner(int k) { return v3((k & 1) ? 0.5f : -0.5f, (k & 2) ? 0.0f : -1.0f, (k & 4) ? 0.5f : -0.5f); }

// ------------------------------------------------------------------------- the depth back to box space ---
// a 4x4 as the shaders take the projection: clip = M (v, 1), M[i][j] = p[i * 4 + j]
inline void mul4(const float p[16], const float v[4], float o[4]) {
  for (int i = 0; i < 4; i++) {
    o[i] = p[i * 4 + 0] * v[0] + p[i * 4 + 1] * v[1] + p[i * 4 + 2] * v[2] + p[i * 4 + 3] * v[3];
  }
}
// the general 4x4 inverse (false: singular)
inline bool inverse4(const float m[16], float o[16]) {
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
  if (!(std::fabs(det) > 1e-30f)) {
    return false;
  }
  for (int i = 0; i < 16; i++) {
    o[i] = inv[i] / det;
  }
  return true;
}
// the G-buffer point: NDC (x, y) and the depth as NDC z (a 0..1 range, used directly, no 2d - 1), through the
// inverse projection, divided
inline V3 viewAt(const float invProj[16], float nx, float ny, float d) {
  const float h[4] = {nx, ny, d, 1.0f};
  float o[4];
  mul4(invProj, h, o);
  return v3(o[0] / o[3], o[1] / o[3], o[2] / o[3]);
}

// ----------------------------------------------------------------------------------- box to the UV ---
// c10[55] = (DP6 - DP4, DP7 - DP5, DP4, DP5) from DP[4..7]
inline void rectOf(const float dp4to7[4], float c[4]) {
  c[0] = dp4to7[2] - dp4to7[0];
  c[1] = dp4to7[3] - dp4to7[1];
  c[2] = dp4to7[0];
  c[3] = dp4to7[1];
}
// u0 = q.x + 0.5, v0 = q.z + 0.5 (box y unused, no axis flipped); u1 = u0 c.x + c.z, v1 = v0 c.y + c.w. texsrt0
// dropped: the identity in all the shipped data
inline void uvOf(V3 q, const float c[4], float& u, float& v) {
  u = (q.x + 0.5f) * c[0] + c[2];
  v = (q.z + 0.5f) * c[1] + c[3];
}

// --------------------------------------------------------------------------------------- rejection ---
// outside: |q.x| > 0.5, |q.y + 0.5| > 0.5 or |q.z| > 0.5 (a point exactly on a face kept; no feather)
inline bool inside(V3 q) {
  return std::fabs(q.x) <= 0.5f && std::fabs(q.y + 0.5f) <= 0.5f && std::fabs(q.z) <= 0.5f;
}
// paste type 1: alpha x saturate(N . A)^2, A the box's +y as a normal (the inverse transpose of B's linear part on
// +y: row 1 of B^-1), normalised; N the G-buffer's view normal
inline V3 boxUp(const A34& inv) {
  const V3 a = v3(inv.m[1][0], inv.m[1][1], inv.m[1][2]);
  const float l = std::sqrt(dot(a, a));
  return l > 0.0f ? v3(a.x / l, a.y / l, a.z / l) : v3(0, 1, 0);
}
inline float facing(V3 n, V3 a) {
  const float f = sat(dot(n, a));
  return f * f;
}
// use_distance_atten: alpha x _p0.r sampled at (|q.y|, 0.5) (0 at the top face, 1 at the bottom)
inline float attenU(V3 q) { return std::fabs(q.y); }
// the zero-alpha discard: exactly 0 (no #hf0542e314070be61, no threshold)
inline bool keeps(float a) { return a != 0.0f; }
// slot [0] (base): t0.rgb = a tex + (1 - a) old; O' = a + O (1 - a)
inline V3 overRgb(V3 tex, V3 old, float a) {
  return v3(a * tex.x + (1 - a) * old.x, a * tex.y + (1 - a) * old.y, a * tex.z + (1 - a) * old.z);
}
inline float raiseO(float o, float a) { return a + o * (1 - a); }

// ------------------------------------------------------------------- the camera inside the box (the quirk) ---
// the eye (the view's origin) in box space within the box grown by the near distance x 1.01 (view units, turned
// into each axis's box units by that axis's length) plus its own half-extent 0.5. A correct-looking remake: every
// kind then draws a screen-covering pass
inline bool cameraInside(const A34& b, const A34& inv, float nearDist) {
  const V3 e = apply(inv, v3(0, 0, 0));
  const float g = nearDist * 1.01f;
  float len[3];
  for (int c = 0; c < 3; c++) {
    len[c] = std::sqrt(b.m[0][c] * b.m[0][c] + b.m[1][c] * b.m[1][c] + b.m[2][c] * b.m[2][c]);
  }
  const float gx = len[0] > 0.0f ? g / len[0] : 1e30f;
  const float gy = len[1] > 0.0f ? g / len[1] : 1e30f;
  const float gz = len[2] > 0.0f ? g / len[2] : 1e30f;
  return std::fabs(e.x) <= 0.5f + gx && std::fabs(e.y + 0.5f) <= 0.5f + gy && std::fabs(e.z) <= 0.5f + gz;
}

// ------------------------------------------------------------------------- the screen rect and the cull ---
// the box's 8 corners in clip space: culled when every corner lies outside one side of the frustum (x, y against
// w, or all behind the eye); else the NDC rect around them, the whole screen when any corner is nearer than the near
// distance (its projection can't bound it). The per-pixel box test decides what's painted; the rect is only a
// superset of the box's footprint. Returns false: culled
inline bool screenRect(const A34& b, const float proj[16], float nearDist, float rect[4], bool& full) {
  int out[5] = {0, 0, 0, 0, 0};
  float lo[2] = {1e30f, 1e30f}, hi[2] = {-1e30f, -1e30f};
  full = false;
  for (int k = 0; k < 8; k++) {
    const V3 v = apply(b, corner(k));
    const float h[4] = {v.x, v.y, v.z, 1.0f};
    float c[4];
    mul4(proj, h, c);
    out[0] += c[0] < -c[3];
    out[1] += c[0] > c[3];
    out[2] += c[1] < -c[3];
    out[3] += c[1] > c[3];
    out[4] += c[3] <= 0.0f;
    if (c[3] < nearDist) {
      full = true;
    } else {
      for (int i = 0; i < 2; i++) {
        lo[i] = std::min(lo[i], c[i] / c[3]);
        hi[i] = std::max(hi[i], c[i] / c[3]);
      }
    }
  }
  for (int s = 0; s < 5; s++) {
    if (out[s] == 8) {
      return false;
    }
  }
  if (full) {
    rect[0] = rect[1] = -1.0f;
    rect[2] = rect[3] = 1.0f;
  } else {
    rect[0] = std::clamp(lo[0], -1.0f, 1.0f);
    rect[1] = std::clamp(lo[1], -1.0f, 1.0f);
    rect[2] = std::clamp(hi[0], -1.0f, 1.0f);
    rect[3] = std::clamp(hi[1], -1.0f, 1.0f);
  }
  return true;
}
// the frame's cap: at most 80 decals, in gather order
constexpr int kMaxDecals = 80;

// ------------------------------------------------------------------------------------- the stencil ---
// the G-buffer's stencil bits (REPLACE from the element flags): 0x80 the map model, 0x40 a paper character, 0x08 after
// reflection; an obj is a pixel with neither 0x80 nor 0x40. 0x20 is ours: a decal receiver's pixel (its bone's mask
// word), for the receiver-only decals
constexpr unsigned kStMap = 0x80, kStPaper = 0x40, kStReceiver = 0x20, kStAr = 0x08;
// the exclusion states by the remake's table's slot: [0] none, [3] map, [4] obj, [5] chara, [6] map + obj, [7] map +
// chara, [8] obj + chara; ours: 9 receiver only (#h0e31ec3668d93a34 kind 1, the receive-mask pass: main only), 10 forward
// only (kind 2: not a deferred decal)
enum State : int {
  kNone = 0,
  kExMap = 3,
  kExObj = 4,
  kExChara = 5,
  kExMapObj = 6,
  kExMapChara = 7,
  kExObjChara = 8,
  kReceiver = 9,
  kForward = 10,
};
// #h0e31ec3668d93a34 kind (float 11) -> the state: 0 obj + chara, 1 receiver only, 2 forward only, 3 none, 4 map, 5 its own
// Decal_Exclude_Map / _Obj / _Chara (all three: the receiver pass only)
inline int stateOf(int kind, bool exMap, bool exObj, bool exChara) {
  switch (kind) {
  case 0:
    return kExObjChara;
  case 1:
    return kReceiver;
  case 2:
    return kForward;
  case 4:
    return kExMap;
  case 5: {
    const int m = (exMap ? 1 : 0) | (exObj ? 2 : 0) | (exChara ? 4 : 0);
    static const int kBy[8] = {kNone, kExMap, kExObj, kExMapObj, kExChara, kExMapChara, kExObjChara, kReceiver};
    return kBy[m];
  }
  default:
    return kNone;
  }
}
// the main pass: the table with ref 0 and no 0x08 in the read masks; Equal tests (st & mask) == ref, Less
// ref < (st & mask)
inline bool passMainTable(int state, unsigned st) {
  switch (state) {
  case kNone:
    return true;
  case kExMap:
    return (st & 0x80u) == 0u;
  case kExObj:
    return 0u < (st & 0xc0u); // (Less)
  case kExChara:
    return (st & 0x40u) == 0u;
  case kExMapObj:
    return (st & 0xc0u) == 0x40u;
  case kExMapChara:
    return (st & 0xc0u) == 0u;
  case kExObjChara:
    return (st & 0xc0u) == 0x80u;
  case kReceiver:
    return (st & kStReceiver) != 0u;
  default:
    return false;
  }
}
// the after-reflection re-run (AR_DeferredDecal): read masks with 0x08, ref 0x08 (0x48 / 0x88 for [6] / [8]). The
// exclude-obj state [4] is a Less test, 8 < (st & 0xc8), which also passes the non-AR map and character pixels (the
// remake applies such a decal twice there): `exact` copies that; else it is the AR pixels that are map or chara.
// Receiver-only and forward-only decals have no re-run
inline bool passArTable(int state, unsigned st, bool exact) {
  switch (state) {
  case kNone:
    return (st & 0x08u) == 0x08u;
  case kExMap:
    return (st & 0x88u) == 0x08u;
  case kExObj:
    return exact ? 8u < (st & 0xc8u) : (st & 0x08u) != 0u && (st & 0xc0u) != 0u;
  case kExChara:
    return (st & 0x48u) == 0x08u;
  case kExMapObj:
    return (st & 0xc8u) == 0x48u;
  case kExMapChara:
    return (st & 0xc8u) == 0x08u;
  case kExObjChara:
    return (st & 0xc8u) == 0x88u;
  default:
    return false;
  }
}
// our single G-buffer holds the AR surfaces beside the rest: a pixel with 0x08 is painted only by the AR re-run's
// table (no after-grass decal reaches it), every other pixel only by the main table
inline bool passPixel(int state, unsigned st, bool afterGrass) {
  if ((st & kStAr) != 0u) {
    return !afterGrass && passArTable(state, st, false);
  }
  return passMainTable(state, st);
}

} // namespace rdcl

#endif
