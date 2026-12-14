#ifndef PORT_REMAKE_CASC_MATH_H
#define PORT_REMAKE_CASC_MATH_H
// The remake look's sun cascades: each cascade's light fit, as the remake does it. The remake's fit is the public
// light space perspective shadow map (LiSPSM, Wimmer et al. 2004) in the shape OGRE's LiSPSMShadowCameraSetup gives
// it over its FocusedShadowCameraSetup, with the convex body clip of OGRE's ConvexBody::clip; this is that public
// algorithm written afresh, fed the remake's own inputs: the camera eye, the cascade's slice of the camera frustum
// (cascade 0 range0 .. range1 + 0.5, cascade 1 range1 - 0.5 .. range2 + 0.5), the scene box, the extrusion toward
// the light (2.5 in the presets), the warp's n_opt = adjust sqrt(z0 z1) + the slice's near, and the remake's final
// mapping (x, y, z) -> (x, z, y / 2 + 1 / 2) with the map's depth 0..1 increasing away from the light.
// Header only, no state; tests/port/remake_casc_test.inc checks it. Points and matrices are rdm's (rows, points as
// columns), all in the remake room's units.
#include "port/remake_deferred_math.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>
#include <vector>

namespace rcm {

using rdm::cross;
using rdm::dot;
using rdm::len;
using rdm::M4;
using rdm::m4Id;
using rdm::norm;
using rdm::V3;
using rdm::v3;
using rdm::xformDiv;

constexpr float kFltEps = 1.1920929e-7f; // (FLT_EPSILON: a ray parallel to a plane misses it)
constexpr float kPosTol = 1e-3f;         // (two points the same: each axis within this)

// --------------------------------------------------------------------------------------------- planes ---
// a plane n . p + d = 0 (n unit); its negative side is the inside a clip keeps
struct Plane {
  V3 n;
  float d = 0;
};
inline Plane planeThrough(V3 n, V3 p) { return {n, -dot(n, p)}; }
inline float distance(const Plane& pl, V3 p) { return dot(pl.n, p) + pl.d; }
enum class Side { None, Positive, Negative };
inline Side sideOf(const Plane& pl, V3 p) {
  const float d = distance(pl, p);
  return d < 0.0f ? Side::Negative : d > 0.0f ? Side::Positive : Side::None;
}
// a ray from o along the unit dir against a plane: no hit when the ray runs along the plane or points away
inline bool rayPlane(V3 o, V3 dir, const Plane& pl, float& t) {
  const float den = dot(pl.n, dir);
  if (std::fabs(den) < kFltEps) {
    return false;
  }
  t = -(dot(pl.n, o) + pl.d) / den;
  return t >= 0.0f;
}
inline bool samePoint(V3 a, V3 b) {
  return std::fabs(a.x - b.x) <= kPosTol && std::fabs(a.y - b.y) <= kPosTol && std::fabs(a.z - b.z) <= kPosTol;
}
// a plane through a transform M (points p' = M p): the plane's row times M's inverse (false: M not invertible)
inline bool transformPlane(const M4& m, const Plane& pl, Plane& out) {
  M4 inv;
  if (!rdm::inverse(m, inv)) {
    return false;
  }
  const float p[4] = {pl.n.x, pl.n.y, pl.n.z, pl.d};
  float q[4];
  for (int j = 0; j < 4; j++) {
    q[j] = p[0] * inv.m[0][j] + p[1] * inv.m[1][j] + p[2] * inv.m[2][j] + p[3] * inv.m[3][j];
  }
  const float l = len(v3(q[0], q[1], q[2]));
  if (!(l > 0.0f)) {
    return false;
  }
  out = {v3(q[0] / l, q[1] / l, q[2] / l), q[3] / l};
  return true;
}

// --------------------------------------------------------------------------------------- convex body ---
// a convex body as its faces, each a convex polygon of its corners in order
using Poly = std::vector<V3>;
struct Body {
  std::vector<Poly> polys;
};
// a polygon's repeated neighbours removed (each against the next, around)
inline void removeDuplicates(Poly& p) {
  for (size_t i = 0; i < p.size(); i++) {
    if (p.size() > 1 && samePoint(p[i], p[(i + 1) % p.size()])) {
      p.erase(p.begin() + long(i));
      i--;
    }
  }
}
// the slice of the camera's frustum between view depths a and b: eye the camera's eye, rays its four corner rays
// (bottom left, bottom right, top right, top left) each reaching a depth of 1 along the camera. The near and far
// faces, then left, right, bottom, top, every face wound the same way (a = 0: the near face is the eye alone)
inline Body sliceBody(V3 eye, const V3 rays[4], float a, float b) {
  // the corners: near top right, top left, bottom left, bottom right, then the same at far
  const V3 dirs[4] = {rays[2], rays[3], rays[0], rays[1]};
  V3 c[8];
  for (int i = 0; i < 4; i++) {
    c[i] = eye + dirs[i] * a;
    c[i + 4] = eye + dirs[i] * b;
  }
  Body body;
  const int f[6][4] = {{0, 1, 2, 3}, {5, 4, 7, 6}, {5, 6, 2, 1}, {4, 0, 3, 7}, {7, 3, 2, 6}, {4, 5, 1, 0}};
  for (const auto& q : f) {
    body.polys.push_back({c[q[0]], c[q[1]], c[q[2]], c[q[3]]});
  }
  return body;
}
// the body clipped by a plane, keeping its negative side: each face clipped (the points inside kept, an edge
// crossing the plane cut where it crosses), the faces left with fewer than three corners dropped, and the cut's
// edges joined into the closing face
inline void clip(Body& body, const Plane& pl) {
  if (body.polys.empty()) {
    return;
  }
  std::vector<Poly> cur;
  cur.swap(body.polys);
  std::vector<std::pair<V3, V3>> edges;
  for (const Poly& p : cur) {
    const size_t n = p.size();
    if (n < 3) {
      continue;
    }
    Poly out, cut;
    std::vector<Side> side(n);
    for (size_t i = 0; i < n; i++) {
      side[i] = sideOf(pl, p[i]);
    }
    for (size_t i = 0; i < n; i++) {
      const size_t j = (i + 1) % n;
      const bool inI = side[i] != Side::Positive, inJ = side[j] != Side::Positive;
      if (inI && inJ) {
        out.push_back(p[j]);
      } else if (inI && !inJ) {
        // inside to outside: the crossing
        float t = 0;
        const V3 dir = norm(p[j] - p[i]);
        if (rayPlane(p[i], dir, pl, t)) {
          const V3 x = p[i] + dir * t;
          out.push_back(x);
          cut.push_back(x);
        }
      } else if (!inI && inJ) {
        // outside to inside: the crossing, then the next corner
        float t = 0;
        const V3 dir = norm(p[i] - p[j]);
        if (rayPlane(p[j], dir, pl, t)) {
          const V3 x = p[j] + dir * t;
          out.push_back(x);
          cut.push_back(x);
        }
        out.push_back(p[j]);
      }
    }
    if (out.size() >= 3) {
      removeDuplicates(out);
      if (out.size() >= 3) {
        body.polys.push_back(out);
      }
    }
    if (cut.size() == 2) {
      edges.emplace_back(cut[0], cut[1]);
    }
  }
  // the closing face: the cut edges joined end to end (every corner shared by two of them), wound to face along
  // the plane's normal
  if (edges.size() < 3) {
    return;
  }
  auto take = [&edges](V3 at, V3& next) {
    for (size_t i = 0; i < edges.size(); i++) {
      if (samePoint(edges[i].first, at)) {
        next = edges[i].second;
      } else if (samePoint(edges[i].second, at)) {
        next = edges[i].first;
      } else {
        continue;
      }
      edges.erase(edges.begin() + long(i));
      return true;
    }
    return false;
  };
  const V3 first = edges[0].first, second = edges[0].second;
  edges.erase(edges.begin());
  V3 next;
  if (!take(second, next)) {
    return;
  }
  Poly closing;
  V3 at;
  if (dot(pl.n, cross(first - second, next - second)) > 0.0f) {
    closing = {next, second, first};
    at = first;
  } else {
    closing = {first, second, next};
    at = next;
  }
  while (!edges.empty()) {
    if (!take(at, next)) {
      break; // (a degenerate cut)
    }
    if (!edges.empty()) {
      at = next;
      closing.push_back(next);
    }
  }
  body.polys.push_back(closing);
}
// the body clipped by a box: its six planes, facing out (front, back, left, right, bottom, top)
inline void clip(Body& body, V3 bmin, V3 bmax) {
  clip(body, planeThrough(v3(0, 0, 1), bmax));
  clip(body, planeThrough(v3(0, 0, -1), bmin));
  clip(body, planeThrough(v3(-1, 0, 0), bmin));
  clip(body, planeThrough(v3(1, 0, 0), bmax));
  clip(body, planeThrough(v3(0, -1, 0), bmin));
  clip(body, planeThrough(v3(0, 1, 0), bmax));
}
// the body's corners, each once
inline std::vector<V3> pointsOf(const Body& body) {
  std::vector<V3> out;
  for (const Poly& p : body.polys) {
    for (const V3& v : p) {
      bool seen = false;
      for (const V3& o : out) {
        seen = seen || samePoint(o, v);
      }
      if (!seen) {
        out.push_back(v);
      }
    }
  }
  return out;
}
// body B: every corner of the body and the same corner moved dist along toLight
inline std::vector<V3> extruded(const Body& body, float dist, V3 toLight) {
  std::vector<V3> out;
  for (const Poly& p : body.polys) {
    for (const V3& v : p) {
      out.push_back(v);
      out.push_back(v + toLight * dist);
    }
  }
  return out;
}

// --------------------------------------------------------------------------------------------- LiSPSM ---
// a view matrix at pos looking along the unit dir with up (x = dir x up, y = x x dir, z = -dir)
inline M4 viewMatrix(V3 pos, V3 dir, V3 up) {
  const V3 x = norm(cross(dir, up)), y = norm(cross(x, dir));
  M4 r = m4Id();
  const V3 ax[3] = {x, y, dir * -1.0f};
  for (int i = 0; i < 3; i++) {
    r.m[i][0] = ax[i].x;
    r.m[i][1] = ax[i].y;
    r.m[i][2] = ax[i].z;
    r.m[i][3] = -dot(ax[i], pos);
  }
  return r;
}
// the light's light space: (x, y, z) -> (x, -z, y), so the light looks down -y (its near side is +y)
inline M4 normalToLightSpace() {
  M4 r;
  r.m[0][0] = 1, r.m[1][2] = -1, r.m[2][1] = 1, r.m[3][3] = 1;
  return r;
}
// the remake's final mapping, after the unit cube: (x, y, z) -> (x, z, y / 2 + 1 / 2)
inline M4 finalMapping() {
  M4 r;
  r.m[0][0] = 1, r.m[1][2] = 1, r.m[2][1] = 0.5f, r.m[2][3] = 0.5f, r.m[3][3] = 1;
  return r;
}
// the camera's view z of a room point (looking down -z: negative ahead)
inline float viewZ(V3 p, V3 eye, V3 camDir) { return -dot(p - eye, camDir); }
// the point of the clipped slice nearest the camera (the largest view z); the room's origin when there is none
inline V3 nearCameraPoint(const std::vector<V3>& lvs, V3 eye, V3 camDir) {
  if (lvs.empty()) {
    return v3(0);
  }
  size_t best = 0;
  for (size_t i = 1; i < lvs.size(); i++) {
    if (viewZ(lvs[i], eye, camDir) > viewZ(lvs[best], eye, camDir)) {
      best = i;
    }
  }
  return lvs[best];
}
// the camera's direction projected into the map's plane in light space: from the near point e one unit along the
// camera, y dropped; (0, 0, -1) when that is shorter than 0.001
inline V3 lsProjViewDir(const M4& lightSpace, V3 e, V3 camDir) {
  V3 d = xformDiv(lightSpace, e + camDir) - xformDiv(lightSpace, e);
  d.y = 0.0f;
  return len(d) < 0.001f ? v3(0, 0, -1) : norm(d);
}
// z0 in light space: the camera's plane through e (normal camDir) taken into light space, met by the ray from
// (e.x, 0, zMax) along +y, else along -y; (0, 0, 0) when both miss
inline V3 z0LightSpace(const M4& lightSpace, V3 e, float zMax, V3 camDir) {
  const V3 els = xformDiv(lightSpace, e);
  Plane pl;
  if (!transformPlane(lightSpace, planeThrough(camDir, e), pl)) {
    return v3(0);
  }
  const V3 o = v3(els.x, 0.0f, zMax);
  float t = 0;
  if (rayPlane(o, v3(0, 1, 0), pl, t)) {
    return o + v3(0, 1, 0) * t;
  }
  if (rayPlane(o, v3(0, -1, 0), pl, t)) {
    return o + v3(0, -1, 0) * t;
  }
  return v3(0);
}
// the warp's n: z1 is z0 with its light-space z bodyB's least; both back into the room and into the camera's view;
// 0 (no warp) when their view z differ in sign; else adjust sqrt(z0 z1) + the slice's near
struct NOpt {
  float n = 0;
  V3 z0, z1;         // (light space)
  float d0 = 0, d1 = 0; // (their view z)
};
inline NOpt nOpt(const M4& lightSpace, float zMin, float zMax, V3 e, V3 eye, V3 camDir, float adjust,
                 float sliceNear) {
  NOpt r;
  M4 inv;
  if (!rdm::inverse(lightSpace, inv)) {
    return r;
  }
  r.z0 = z0LightSpace(lightSpace, e, zMax, camDir);
  r.z1 = v3(r.z0.x, r.z0.y, zMin);
  r.d0 = viewZ(xformDiv(inv, r.z0), eye, camDir);
  r.d1 = viewZ(xformDiv(inv, r.z1), eye, camDir);
  if ((r.d0 < 0.0f && r.d1 > 0.0f) || (r.d1 < 0.0f && r.d0 > 0.0f)) {
    return r;
  }
  r.n = adjust * std::sqrt(r.d0 * r.d1) + sliceNear;
  return r;
}
// a frustum's projection (left, right, bottom, top at the near distance)
inline M4 frustumProjection(float l, float r, float b, float t, float n, float f) {
  M4 p;
  p.m[0][0] = 2.0f * n / (r - l);
  p.m[0][2] = (r + l) / (r - l);
  p.m[1][1] = 2.0f * n / (t - b);
  p.m[1][2] = (t + b) / (t - b);
  p.m[2][2] = -(f + n) / (f - n);
  p.m[2][3] = -2.0f * f * n / (f - n);
  p.m[3][2] = -1.0f;
  return p;
}
// the box of points through m (each divided by its w)
inline void boxOf(const M4& m, const std::vector<V3>& pts, V3& lo, V3& hi) {
  lo = v3(3e38f), hi = v3(-3e38f);
  for (const V3& p : pts) {
    const V3 q = xformDiv(m, p);
    lo = v3(std::min(lo.x, q.x), std::min(lo.y, q.y), std::min(lo.z, q.z));
    hi = v3(std::max(hi.x, q.x), std::max(hi.y, q.y), std::max(hi.z, q.z));
  }
}
// the points' box through m onto the unit cube -1..1 (an empty axis kept from dividing by 0)
inline M4 unitCube(const M4& m, const std::vector<V3>& pts) {
  V3 lo, hi;
  boxOf(m, pts, lo, hi);
  M4 s = m4Id();
  const float l3[3] = {lo.x, lo.y, lo.z}, h3[3] = {hi.x, hi.y, hi.z};
  for (int i = 0; i < 3; i++) {
    const float ext = std::max(h3[i] - l3[i], kFltEps);
    s.m[i][i] = 2.0f / ext;
    s.m[i][3] = -(h3[i] + l3[i]) / ext;
  }
  return s;
}

// one cascade's fit. eye, camDir (unit) the camera's; rays its corner rays (bottom left, bottom right, top right, top
// left, each to a depth of 1 along camDir); a..b the slice's view depths, sliceNear its near for n_opt; the scene
// box (clip: the preset fits it); L the light's travel (unit); extrude toward the light; warp (extNewMethod 0)
struct FitIn {
  V3 eye, camDir;
  V3 rays[4];
  float a = 0, b = 0, sliceNear = 0;
  bool clip = false;
  V3 bmin, bmax;
  V3 L;
  float extrude = 0;
  bool warp = true;
};
struct Fit {
  M4 m;              // a room point to the map's clip: u = x / w 0.5 + 0.5, v = y / w 0.5 + 0.5, depth z / w
  bool on = false;   // (false: nothing of the slice in the scene box)
  bool warped = false;
  float adjust = 1;
  NOpt n;            // (the warp's numbers, n.n 0: none)
  V3 nearPoint;      // the clipped slice's point nearest the camera
  M4 lightView;      // LookAt(eye, eye + L, up)
  M4 lightSpace;     // the light view, (x, -z, y), turned so the camera's direction is -z (before the warp)
  std::vector<V3> lvs, bodyB; // the clipped slice's corners; with each extruded toward the light
};
inline Fit calcLiSPSM(const FitIn& in) {
  Fit r;
  // the standard map: the light view from the eye
  r.lightView = viewMatrix(in.eye, in.L, rdm::lightUp(in.camDir, in.L));
  // the slice clipped by the scene box; body B, it and each point moved toward the light
  Body body = sliceBody(in.eye, in.rays, in.a, in.b);
  if (in.clip) {
    clip(body, in.bmin, in.bmax);
  }
  r.lvs = pointsOf(body);
  r.bodyB = extruded(body, in.extrude, in.L * -1.0f);
  if (r.lvs.empty() || r.bodyB.empty()) {
    return r;
  }
  // light space, turned so the camera's projected direction is -z, up +y
  M4 proj = normalToLightSpace();
  r.nearPoint = nearCameraPoint(r.lvs, in.eye, in.camDir);
  const V3 vd = lsProjViewDir(proj * r.lightView, r.nearPoint, in.camDir);
  proj = viewMatrix(v3(0), vd, v3(0, 1, 0)) * proj;
  r.lightSpace = proj * r.lightView;
  // the warp
  r.adjust = rdm::warpAdjust(in.camDir, in.L);
  if (in.warp) {
    V3 lo, hi;
    boxOf(r.lightSpace, r.bodyB, lo, hi);
    r.n = nOpt(r.lightSpace, lo.z, hi.z, r.nearPoint, in.eye, in.camDir, r.adjust, in.sliceNear);
    if (r.n.n > 0.0f) {
      // the projection's centre n behind the near side of B, over the near point; near n + depth, far n
      const V3 e = xformDiv(r.lightSpace, r.nearPoint);
      M4 tr = m4Id();
      tr.m[0][3] = -e.x, tr.m[1][3] = -e.y, tr.m[2][3] = -(hi.z + r.n.n);
      const float d = std::fabs(hi.z - lo.z);
      proj = frustumProjection(-1, 1, -1, 1, r.n.n + d, r.n.n) * tr * proj;
      r.warped = true;
    }
  }
  // body B onto the unit cube, then the remake's mapping
  proj = unitCube(proj * r.lightView, r.bodyB) * proj;
  r.m = finalMapping() * proj * r.lightView;
  r.on = true;
  return r;
}

// the map's frustum in the room: -w <= x, y <= w and 0 <= z <= w of m, as planes facing out (a point inside has
// every distance <= 0)
inline void frustumPlanes(const M4& m, Plane out[6]) {
  auto row = [&m](int i) { return std::array<float, 4>{m.m[i][0], m.m[i][1], m.m[i][2], m.m[i][3]}; };
  const auto w = row(3);
  std::array<float, 4> q[6];
  for (int i = 0; i < 2; i++) {
    const auto a = row(i);
    for (int k = 0; k < 4; k++) {
      q[i * 2][k] = w[k] + a[k];
      q[i * 2 + 1][k] = w[k] - a[k];
    }
  }
  const auto z = row(2);
  for (int k = 0; k < 4; k++) {
    q[4][k] = z[k];
    q[5][k] = w[k] - z[k];
  }
  for (int i = 0; i < 6; i++) {
    // (inside where q . (p, 1) >= 0: flipped to face out)
    const V3 n = v3(-q[i][0], -q[i][1], -q[i][2]);
    const float l = len(n);
    out[i] = l > 0.0f ? Plane{n * (1.0f / l), -q[i][3] / l} : Plane{v3(0), -1.0f};
  }
}
// a sphere wholly outside the frustum (beyond one plane by more than its radius)
inline bool sphereOutside(const Plane pl[6], V3 c, float r) {
  for (int i = 0; i < 6; i++) {
    if (distance(pl[i], c) > r) {
      return true;
    }
  }
  return false;
}

} // namespace rcm

#endif
