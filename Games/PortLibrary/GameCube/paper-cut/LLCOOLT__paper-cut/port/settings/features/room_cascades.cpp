// The remake look's sun cascades, the game thread's part (port/include/port/room_cascades.h). Per frame, as the
// remake does it: the splits from the set's /depthShadow/ flags, far and params; the camera's eye and its frustum's
// corner rays in the remake room's units; the scene box (the set's fixed box, else the box of this frame's sun
// casters), clipping only where the preset fits it; per cascade the light fit (remake_casc_math.h calcLiSPSM: the
// slice clipped by the scene box, extruded toward the light, warped, onto the unit cube); then each caster drawn
// into a cascade unless its whole sphere lies outside that cascade's light frustum.
#include "port/room_cascades.h"

#include <algorithm>
#include <cmath>

#include "port/remake_casc_math.h"

namespace rcas {
namespace {

using rdm::M4;
using rdm::V3;
using rdm::v3;

M4 rowsOf(const float m[3][4]) {
  M4 r = rdm::m4Id();
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      r.m[i][j] = m[i][j];
    }
  }
  return r;
}
V3 minOf(V3 a, V3 b) { return v3(std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)); }
V3 maxOf(V3 a, V3 b) { return v3(std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)); }

} // namespace

void fit(const rdef::Light::Shadow& sh, const float viewToRoomPos[3][4], const float proj[16],
         const std::vector<Caster>& casters, Frame& out) {
  using namespace rdm;
  out = Frame{};
  out.cast.assign(casters.size(), 0);
  out.sp = shadowSplits(sh.flags, sh.far, sh.params);
  const ShadowPreset& pre = kShadowPresets[out.sp.preset];
  const M4 vr = rowsOf(viewToRoomPos);
  out.viewToRoom = vr;
  // the camera: its eye and forward in the room (the room's units per view unit from the forward's length)
  const V3 eye = v3(vr.m[0][3], vr.m[1][3], vr.m[2][3]);
  const V3 fwd = v3(-vr.m[0][2], -vr.m[1][2], -vr.m[2][2]);
  out.units = len(fwd);
  if (!(out.units > 0.0f)) {
    return;
  }
  const V3 camDir = fwd * (1.0f / out.units);
  // the frustum's corner rays (bottom left, bottom right, top right, top left), each to a depth of 1 along the
  // camera, from the projection the scene drew with
  M4 pr;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      pr.m[i][j] = proj[i * 4 + j];
    }
  }
  M4 pinv;
  if (pr.m[3][2] == 0.0f || !inverse(pr, pinv)) {
    return; // (an orthographic camera: no slices)
  }
  rcm::FitIn in;
  const float nx[4] = {-1, 1, 1, -1}, ny[4] = {-1, -1, 1, 1};
  for (int i = 0; i < 4; i++) {
    const V3 a = xformDiv(pinv, v3(nx[i], ny[i], 0.5f));
    if (!(a.z < 0.0f)) {
      return;
    }
    const V3 rv = a * (1.0f / -a.z);
    in.rays[i] = v3(vr.m[0][0] * rv.x + vr.m[0][1] * rv.y + vr.m[0][2] * rv.z,
                    vr.m[1][0] * rv.x + vr.m[1][1] * rv.y + vr.m[1][2] * rv.z,
                    vr.m[2][0] * rv.x + vr.m[2][1] * rv.y + vr.m[2][2] * rv.z) *
                 (1.0f / out.units);
  }
  // the casters in the room: each one's box corners through its model-view and the view's way into the room; the
  // box of them all (the scene box when the set has no fixed one) and a sphere about each
  struct Sphere {
    V3 c;
    float r;
    bool ok;
  };
  std::vector<Sphere> spheres(casters.size(), Sphere{v3(0), 0.0f, false});
  V3 cmin = v3(3e38f), cmax = v3(-3e38f);
  bool any = false;
  for (size_t i = 0; i < casters.size(); i++) {
    const Caster& cr = casters[i];
    if (cr.mv == nullptr) {
      continue;
    }
    const M4 m = vr * rowsOf(cr.mv);
    V3 lo = v3(3e38f), hi = v3(-3e38f);
    for (int k = 0; k < 8; k++) {
      const V3 q = xformDiv(m, v3((k & 1) ? cr.hi[0] : cr.lo[0], (k & 2) ? cr.hi[1] : cr.lo[1],
                                  (k & 4) ? cr.hi[2] : cr.lo[2]));
      lo = minOf(lo, q);
      hi = maxOf(hi, q);
    }
    cmin = minOf(cmin, lo);
    cmax = maxOf(cmax, hi);
    spheres[i] = {(lo + hi) * 0.5f, len(hi - lo) * 0.5f, true};
    any = true;
  }
  // the scene box (Q27 a): the fixed box, else the casters' (the map's collision box is not had: the casters')
  V3 bmin = cmin, bmax = cmax;
  bool box = any;
  if (sh.box == 1) {
    bmin = v3(sh.boxMin[0], sh.boxMin[1], sh.boxMin[2]);
    bmax = v3(sh.boxMax[0], sh.boxMax[1], sh.boxMax[2]);
    box = true;
    out.fixedBox = true;
  }
  out.clip = pre.fitScene && box;
  in.eye = eye;
  in.camDir = camDir;
  in.clip = out.clip;
  in.bmin = bmin;
  in.bmax = bmax;
  in.L = norm(v3(sh.travel[0], sh.travel[1], sh.travel[2]));
  in.extrude = out.sp.extrude;
  in.warp = sh.extNew == 0.0f;
  for (int c = 0; c < 2; c++) {
    sliceOf(out.sp, c, in.a, in.b);
    in.sliceNear = in.a;
    const rcm::Fit f = rcm::calcLiSPSM(in);
    Cascade& k = out.c[c];
    if (!f.on || !inverse(f.m, k.roomInv)) {
      continue;
    }
    k.on = true;
    k.room = f.m;
    k.warped = f.warped;
    k.nOpt = f.n.n;
    out.ok = true;
    // each caster whole against the light's frustum (Q27 a: its sphere, no submesh culling)
    rcm::Plane pl[6];
    rcm::frustumPlanes(f.m, pl);
    for (size_t i = 0; i < spheres.size(); i++) {
      if (spheres[i].ok && !rcm::sphereOutside(pl, spheres[i].c, spheres[i].r)) {
        out.cast[i] |= uint8_t(1u << c);
      }
    }
  }
}

} // namespace rcas
