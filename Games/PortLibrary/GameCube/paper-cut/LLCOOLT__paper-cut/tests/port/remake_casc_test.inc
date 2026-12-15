// The remake look's sun cascades: each cascade's light fit (port/include/port/remake_casc_math.h). The worked numbers
// are the lighting notes' (gor_01's light 350 / 65, its fixed box, its slices, the unwarped near side's heights);
// the rest are geometric checks of the convex body clip and the LiSPSM fit that need no remake data: the clipped
// body inside both the box and the slice and holding every point of their intersection, body B mapped onto the unit
// cube exactly, the map's depth increasing along the light, the warp's n from its own z0 and z1.
// Included by tests/port/remake_deferred_test.cpp after its check helpers (near, yes); main() calls test_casc().
#include "port/remake_casc_math.h"

#include <cmath>
#include <cstdio>
#include <vector>

namespace casc_test {

using rdm::V3;
using rdm::v3;

// a box's body: its six faces, each wound the same way
inline rcm::Body boxBody(V3 a, V3 b) {
  const V3 k[8] = {v3(a.x, a.y, a.z), v3(b.x, a.y, a.z), v3(b.x, b.y, a.z), v3(a.x, b.y, a.z),
                   v3(a.x, a.y, b.z), v3(b.x, a.y, b.z), v3(b.x, b.y, b.z), v3(a.x, b.y, b.z)};
  const int f[6][4] = {{0, 3, 2, 1}, {4, 5, 6, 7}, {0, 1, 5, 4}, {1, 2, 6, 5}, {2, 3, 7, 6}, {3, 0, 4, 7}};
  rcm::Body body;
  for (const auto& q : f) {
    body.polys.push_back({k[q[0]], k[q[1]], k[q[2]], k[q[3]]});
  }
  return body;
}
// whether p lies inside the convex body (every face's plane, faced away from the body's middle, within tol)
inline bool insideBody(const rcm::Body& body, V3 p, float tol) {
  const std::vector<V3> pts = rcm::pointsOf(body);
  V3 mid = v3(0);
  for (const V3& q : pts) {
    mid = mid + q;
  }
  mid = mid * (1.0f / float(pts.size()));
  for (const rcm::Poly& f : body.polys) {
    V3 n = v3(0);
    for (size_t i = 0; i < f.size(); i++) {
      const V3 a = f[i], b = f[(i + 1) % f.size()];
      n = n + v3((a.y - b.y) * (a.z + b.z), (a.z - b.z) * (a.x + b.x), (a.x - b.x) * (a.y + b.y));
    }
    if (rdm::len(n) < 1e-6f) {
      continue;
    }
    n = rdm::norm(n);
    if (rdm::dot(n, mid - f[0]) > 0.0f) {
      n = n * -1.0f;
    }
    if (rdm::dot(n, p - f[0]) > tol) {
      return false;
    }
  }
  return true;
}
inline V3 mapUvd(const rdm::M4& m, V3 p, float& w) {
  float o[4];
  rdm::xform(m, p, o);
  w = o[3];
  return v3(o[0] / o[3] * 0.5f + 0.5f, o[1] / o[3] * 0.5f + 0.5f, o[2] / o[3]);
}

} // namespace casc_test

static void test_casc() {
  using casc_test::boxBody;
  using casc_test::insideBody;
  using casc_test::mapUvd;
  using rdm::V3;
  using rdm::v3;

  // the convex body clip: a unit cube cut at x = 0.5 keeps its five faces' halves and gains the closing face
  {
    rcm::Body b = boxBody(v3(0), v3(1));
    rcm::clip(b, rcm::planeThrough(v3(1, 0, 0), v3(0.5f, 0, 0)));
    const std::vector<V3> p = rcm::pointsOf(b);
    bool ok = p.size() == 8;
    for (const V3& q : p) {
      ok = ok && q.x <= 0.5f + 1e-6f && q.x >= 0.0f && q.y >= 0.0f && q.y <= 1.0f && q.z >= 0.0f && q.z <= 1.0f;
    }
    yes("clip: cube cut at x 0.5, 8 corners inside", ok);
    yes("clip: cube cut keeps 6 faces (5 + the closing one)", b.polys.size() == 6);
    bool cap = false;
    for (const rcm::Poly& f : b.polys) {
      bool on = f.size() == 4;
      for (const V3& q : f) {
        on = on && std::fabs(q.x - 0.5f) < 1e-6f;
      }
      cap = cap || on;
    }
    yes("clip: the closing face lies on the plane", cap);
  }
  // an oblique cut x + y + z <= 0.5 leaves the corner's tet: 4 corners, 4 faces
  {
    rcm::Body b = boxBody(v3(0), v3(1));
    rcm::clip(b, rcm::planeThrough(rdm::norm(v3(1, 1, 1)), v3(0.5f, 0, 0)));
    const std::vector<V3> p = rcm::pointsOf(b);
    bool ok = p.size() == 4;
    for (const V3& q : p) {
      ok = ok && q.x + q.y + q.z <= 0.5f + 1e-5f;
    }
    yes("clip: the corner's tet", ok && b.polys.size() == 4);
    // a plane missing the body keeps it whole; one beyond it empties it
    rcm::Body w = boxBody(v3(0), v3(1));
    rcm::clip(w, rcm::planeThrough(v3(1, 0, 0), v3(2, 0, 0)));
    yes("clip: a plane past the body keeps it", rcm::pointsOf(w).size() == 8 && w.polys.size() == 6);
    rcm::clip(w, rcm::planeThrough(v3(-1, 0, 0), v3(2, 0, 0)));
    yes("clip: a plane before the body empties it", w.polys.empty());
  }

  // gor_01 (the notes' Q26b 6, Q27): light 350 / 65, the fixed box x -45..45, y 0..4, z -105..5, cascade 0 fitted to
  // view depths 0..160.5 and extruded 2.5. Our own camera (no capture's): from (0, 30, 40) toward the box's middle,
  // 60 degrees high at 16:9
  const V3 L = rdm::shadowTravel(350.0f, 65.0f);
  const V3 bmin = v3(-45, 0, -105), bmax = v3(45, 4, 5);
  const V3 eye = v3(0, 30, 40), fwd = rdm::norm(v3(0, 2, -50) - eye);
  const V3 right = rdm::norm(rdm::cross(fwd, v3(0, 1, 0))), up = rdm::cross(right, fwd);
  const float ty = std::tan(30.0f * 3.14159265f / 180.0f), tx = ty * 16.0f / 9.0f;
  rcm::FitIn in;
  in.eye = eye;
  in.camDir = fwd;
  in.rays[0] = fwd - right * tx - up * ty;
  in.rays[1] = fwd + right * tx - up * ty;
  in.rays[2] = fwd + right * tx + up * ty;
  in.rays[3] = fwd - right * tx + up * ty;
  in.a = 0.0f, in.b = 160.5f, in.sliceNear = 0.0f;
  in.clip = true;
  in.bmin = bmin, in.bmax = bmax;
  in.L = L;
  in.extrude = 2.5f;
  in.warp = true;
  auto inSlice = [&](V3 p, float a, float b, float tol) {
    const V3 q = p - eye;
    const float dz = rdm::dot(q, fwd);
    return dz >= a - tol && dz <= b + tol && std::fabs(rdm::dot(q, right)) <= dz * tx + tol &&
           std::fabs(rdm::dot(q, up)) <= dz * ty + tol;
  };
  auto inBox = [&](V3 p, float tol) {
    return p.x >= bmin.x - tol && p.x <= bmax.x + tol && p.y >= bmin.y - tol && p.y <= bmax.y + tol &&
           p.z >= bmin.z - tol && p.z <= bmax.z + tol;
  };
  // the light view: the eye at its origin, the light's travel its -z (right-handed)
  {
    const rcm::Fit f = rcm::calcLiSPSM(in);
    const V3 o = rdm::xformDiv(f.lightView, eye), t = rdm::xformDiv(f.lightView, eye + L);
    near("lispsm: light view eye at the origin", rdm::len(o), 0.0, 1e-4);
    near("lispsm: light view travel along -z", rdm::len(t - v3(0, 0, -1)), 0.0, 1e-5);
  }
  // the slice clipped by the box: its corners in both, and every point of their intersection in it
  rcm::Body body = rcm::sliceBody(eye, in.rays, in.a, in.b);
  rcm::clip(body, bmin, bmax);
  {
    const std::vector<V3> p = rcm::pointsOf(body);
    bool ok = p.size() >= 4;
    for (const V3& q : p) {
      ok = ok && inBox(q, 1e-3f) && inSlice(q, in.a, in.b, 1e-2f);
    }
    yes("clip: the slice's corners in the box and the slice", ok);
    int inside = 0;
    bool held = true;
    for (int i = 0; i <= 18; i++) {
      for (int j = 0; j <= 4; j++) {
        for (int k = 0; k <= 22; k++) {
          const V3 q = v3(bmin.x + 90.0f * float(i) / 18.0f, bmin.y + 4.0f * float(j) / 4.0f,
                          bmin.z + 110.0f * float(k) / 22.0f);
          if (!inSlice(q, in.a, in.b, 0.0f)) {
            continue;
          }
          inside++;
          held = held && insideBody(body, q, 1e-2f);
        }
      }
    }
    yes("clip: the body holds the slice's points in the box", held && inside > 100);
  }
  // the warped fit (the camera far from the light: adjust 1)
  const rcm::Fit c0 = rcm::calcLiSPSM(in);
  yes("lispsm: gor_01 cascade 0 on", c0.on);
  yes("lispsm: gor_01 cascade 0 warped", c0.warped && c0.n.n > 0.0f);
  near("lispsm: adjust 1 away from the light", c0.adjust, 1.0, 0);
  // n_opt = adjust sqrt(z0 z1) + the slice's near (0 here); z0 on the camera's plane through the near point; z1 is z0
  // with only its light-space z replaced by B's least (Q28-2)
  near("lispsm: n_opt = sqrt(z0 z1)", c0.n.n, std::sqrt(double(c0.n.d0) * double(c0.n.d1)), 1e-3);
  near("lispsm: z0 on the camera plane through the near point", c0.n.d0, rcm::viewZ(c0.nearPoint, eye, fwd), 1e-2);
  {
    rdm::V3 lo, hi;
    rcm::boxOf(c0.lightSpace, c0.bodyB, lo, hi);
    yes("lispsm: z1 shares z0's x and y", c0.n.z1.x == c0.n.z0.x && c0.n.z1.y == c0.n.z0.y);
    near("lispsm: z1 at B's least z", c0.n.z1.z, lo.z, 1e-5);
    near("lispsm: z0 at B's most z", c0.n.z0.z, hi.z, 1e-5);
  }
  // the near point: the clipped slice's point of least view depth
  {
    float best = 3e38f;
    for (const V3& q : c0.lvs) {
      best = std::min(best, rdm::dot(q - eye, fwd));
    }
    near("lispsm: the near point nearest the camera", rdm::dot(c0.nearPoint - eye, fwd), best, 1e-4);
  }
  // body B onto the unit cube exactly (warped and not): every point inside, each axis reaching 0 and 1; the box's
  // points in the slice (each also moved 2.5 toward the light) in the map; the depth growing along the light
  in.warp = false;
  const rcm::Fit u0 = rcm::calcLiSPSM(in);
  in.warp = true;
  yes("lispsm: no warp when off", u0.on && !u0.warped);
  for (const rcm::Fit* f : {&c0, &u0}) {
    const char* tag = f->warped ? "warped" : "unwarped";
    V3 lo = v3(3e38f), hi = v3(-3e38f);
    bool front = true;
    for (const V3& q : f->bodyB) {
      float w = 0;
      const V3 m = mapUvd(f->m, q, w);
      front = front && w > 0.0f;
      lo = v3(std::min(lo.x, m.x), std::min(lo.y, m.y), std::min(lo.z, m.z));
      hi = v3(std::max(hi.x, m.x), std::max(hi.y, m.y), std::max(hi.z, m.z));
    }
    char what[96];
    std::snprintf(what, sizeof what, "lispsm %s: B in front of the projection", tag);
    yes(what, front);
    std::snprintf(what, sizeof what, "lispsm %s: B's box is the unit cube", tag);
    near(what, std::fabs(lo.x) + std::fabs(lo.y) + std::fabs(lo.z) + std::fabs(hi.x - 1.0f) + std::fabs(hi.y - 1.0f) +
                   std::fabs(hi.z - 1.0f),
         0.0, 1e-3);
    int inside = 0, outside = 0;
    bool deeper = true;
    for (int i = 0; i <= 8; i++) {
      for (int j = 0; j <= 4; j++) {
        for (int k = 0; k <= 10; k++) {
          const V3 p = v3(bmin.x + 90.0f * float(i) / 8.0f, bmin.y + float(j), bmin.z + 11.0f * float(k));
          if (!inSlice(p, in.a, in.b, 0.0f)) {
            continue;
          }
          for (const V3 t : {p, p - L * 2.5f}) {
            float w = 0;
            const V3 m = mapUvd(f->m, t, w);
            const bool in01 = w > 0.0f && m.x > -1e-4f && m.x < 1.0001f && m.y > -1e-4f && m.y < 1.0001f &&
                              m.z > -1e-4f && m.z < 1.0001f;
            (in01 ? inside : outside)++;
          }
          float w0 = 0, w1 = 0;
          if (mapUvd(f->m, p + L * 0.5f, w1).z <= mapUvd(f->m, p, w0).z) {
            deeper = false;
          }
        }
      }
    }
    std::snprintf(what, sizeof what, "lispsm %s: the box's points in the slice in the map", tag);
    yes(what, inside > 50 && outside == 0);
    std::snprintf(what, sizeof what, "lispsm %s: depth increases along the light's travel", tag);
    yes(what, deeper);
  }
  // Q28-7: unwarped, the near side is the plane across the light through the most lightward fitted point, gor_01's
  // box corner (-45, 4, -105) moved 2.5 toward the light: height (53.09 + 0.073x + 0.416z) / 0.906, so 6.8 over
  // (-45, -105), 35.6 over the box's middle, 64.5 over (45, 5)
  {
    yes("Q28-7 the corner in the slice", inSlice(v3(-45, 4, -105), in.a, in.b, 0.0f));
    float w = 0;
    const V3 o = v3(0, 0, -50);
    const float d0 = mapUvd(u0.m, o, w).z;
    const float gx = mapUvd(u0.m, o + v3(1, 0, 0), w).z - d0, gy = mapUvd(u0.m, o + v3(0, 1, 0), w).z - d0,
                gz = mapUvd(u0.m, o + v3(0, 0, 1), w).z - d0;
    auto height = [&](float x, float z) { return -(d0 + gx * (x - o.x) + gz * (z - o.z)) / gy; };
    near("Q28-7 near side over (-45, -105)", height(-45, -105), 6.8, 0.1);
    near("Q28-7 near side over the middle", height(0, -50), 35.6, 0.1);
    near("Q28-7 near side over (45, 5)", height(45, 5), 64.5, 0.1);
    // across the light the depth doesn't change (the near side is perpendicular to the light, not level)
    const V3 across = rdm::norm(rdm::cross(L, v3(1, 0, 0)));
    near("Q28-7 depth flat across the light", mapUvd(u0.m, o + across * 10.0f, w).z - d0, 0.0, 1e-4);
    // a point toward the light past the near side: before it (depth < 0, a caster there clamped)
    yes("Q28-7 before the near side", mapUvd(u0.m, v3(0, 4, -50) - L * 60.0f, w).z < 0.0f);
  }
  // cascade 1 of gor_01: slice 159.5..250.5, its own near 159.5 in n_opt
  {
    rcm::FitIn i1 = in;
    i1.a = 159.5f, i1.b = 250.5f, i1.sliceNear = 159.5f;
    const rcm::Fit c1 = rcm::calcLiSPSM(i1);
    if (c1.on && c1.warped) {
      near("lispsm: cascade 1 n_opt = sqrt(z0 z1) + 159.5", c1.n.n,
           std::sqrt(double(c1.n.d0) * double(c1.n.d1)) + 159.5, 1e-2);
    } else {
      yes("lispsm: cascade 1 (beyond the box, or unwarped)", !c1.on || !c1.warped);
    }
  }
  // the camera along the light (within 5 degrees): up falls back, adjust (|c| - 0.9) / 0.1 x 20 + 1 = 21, still a fit
  {
    rcm::FitIn i2 = in;
    i2.eye = v3(0, 2, -50) - L * 80.0f;
    i2.camDir = L;
    const V3 r2 = rdm::norm(rdm::cross(L, v3(1, 0, 0))), u2 = rdm::cross(r2, L);
    i2.rays[0] = L - r2 * tx - u2 * ty;
    i2.rays[1] = L + r2 * tx - u2 * ty;
    i2.rays[2] = L + r2 * tx + u2 * ty;
    i2.rays[3] = L - r2 * tx + u2 * ty;
    const rcm::Fit f = rcm::calcLiSPSM(i2);
    near("lispsm: adjust along the light", f.adjust, 21.0, 1e-3);
    yes("lispsm: a fit along the light", f.on);
    bool ok = true;
    for (const V3& q : f.bodyB) {
      float w = 0;
      const V3 m = mapUvd(f.m, q, w);
      ok = ok && w > 0.0f && m.x > -1e-3f && m.x < 1.001f && m.y > -1e-3f && m.y < 1.001f && m.z > -1e-3f &&
           m.z < 1.001f;
    }
    yes("lispsm: along the light, B in the map", ok);
  }
  // a box outside the slice: no fit
  {
    rcm::FitIn i3 = in;
    i3.bmin = v3(500, 0, 500), i3.bmax = v3(510, 4, 510);
    yes("lispsm: empty slice", !rcm::calcLiSPSM(i3).on);
  }
  // the casters' cull (Q27 a: the whole sphere against the light's frustum): the box's middle drawn; a sphere far off
  // the footprint, or wholly toward the light past the near side, not
  {
    rcm::Plane pl[6];
    rcm::frustumPlanes(c0.m, pl);
    yes("cull: the box's middle drawn", !rcm::sphereOutside(pl, v3(0, 2, -50), 1.0f));
    yes("cull: a sphere off the footprint", rcm::sphereOutside(pl, v3(500, 2, 500), 5.0f));
    yes("cull: a sphere past the near side", rcm::sphereOutside(pl, v3(0, 2, -50) - L * 200.0f, 5.0f));
    yes("cull: a sphere reaching in drawn", !rcm::sphereOutside(pl, v3(60, 2, -50), 20.0f));
  }
}
