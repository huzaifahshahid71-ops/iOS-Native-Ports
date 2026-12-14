// The remake look's lamps (port/include/port/remake_lamps_math.h) against the worked pixels of the lamps notes
// only: one point lamp, one spot lamp, a lamp with specular (each input is a number the notes state; the receiving
// surfaces are the notes' own picks). #included by remake_deferred_test.cpp, which calls test_lamps() and owns the
// check helpers (near, yes).
#include "port/remake_lamps_math.h"

static void test_lamps() {
  using namespace rlm;
  // 10.1: a point lamp at (-50.03, 7.05, 8.31): intensity 5, inner 2, outer 8, scales-with-probes off, wrap 0,
  // specular 0, back surface applies; colour (1, 0.5, 0.282), anim 1
  {
    Lamp l;
    l.pos = v3(-50.03f, 7.05f, 8.31f);
    l.rgb = v3(1.0f, 0.5f, 0.282f);
    l.intensity = 5.0f, l.inner = 2.0f, l.outer = 8.0f, l.wrap = 0.0f, l.spec = 0.0f;
    const Rec r = record(l, lampK(l), -1, 0);
    near("lamps 10.1 r", r.invInner, 0.5, 1e-7);
    near("lamps 10.1 S", r.S, 0.0588235, 1e-6);
    near("lamps 10.1 colour r", r.col.x, 15.708, 5e-4);
    near("lamps 10.1 colour g", r.col.y, 7.854, 5e-4);
    near("lamps 10.1 colour b", r.col.z, 4.430, 5e-4);
    near("lamps 10.1 culling radius", r.cull, 8.0, 1e-6);
    yes("lamps 10.1 no shadow", r.shadowType == 3);
    near("lamps 10.1 att", att(4.0f, r.invInner, r.S), 0.15, 1e-6);
    Px p;
    p.P = v3(-50.03f, 3.05f, 8.31f);
    p.N = v3(0, 1, 0);
    p.V = v3(0, 1, 0);
    p.a = p.dA = v3(0.5f);
    const V3 o = lampsDeferred({r}, p, 1.0f, 1.0f, false);
    near("lamps 10.1 deferred r", o.x, 0.375, 1e-5);
    near("lamps 10.1 deferred g", o.y, 0.1875, 1e-5);
    near("lamps 10.1 deferred b", o.z, 0.10575, 1e-4);
    // (its back term: the floor faces the lamp, the rows' default e20 = e16 = 0 leave none)
    near("lamps 10.1 back none", lampDeferred(r, p, 1, 1, 1).back.x, 0.0, 1e-9);
    const V3 f = lampsForward({r}, p.P, p.N, p.V, v3(0.5f), 0.0f, 1.0f, 1.0f, 1.0f);
    near("lamps 10.1 forward r", f.x, 0.28125, 1e-5);
    near("lamps 10.1 forward g", f.y, 0.140625, 1e-5);
    near("lamps 10.1 forward b", f.z, 0.07931, 1e-4);
  }
  // 10.2: a spot at (-50.03, 10.13, 6.41), azimuth 0, altitude 70; intensity 5, cones 20 / 70, radii 6 / 14,
  // wrap 0, specular 0; colour (0.7, 0.7, 1.0)
  {
    Lamp l;
    l.spot = true;
    l.pos = v3(-50.03f, 10.13f, 6.41f);
    l.travel = spotTravel(0.0f, 70.0f);
    near("lamps 10.2 travel x", l.travel.x, 0.0, 1e-6);
    near("lamps 10.2 travel y", l.travel.y, -0.939693, 1e-5);
    near("lamps 10.2 travel z", l.travel.z, 0.342020, 1e-5);
    l.rgb = v3(0.7f, 0.7f, 1.0f);
    l.intensity = 5.0f, l.coneIn = 20.0f, l.coneOut = 70.0f, l.inner = 6.0f, l.outer = 14.0f;
    l.wrap = 0.0f, l.spec = 0.0f;
    const Rec r = record(l, lampK(l), -1, 0);
    near("lamps 10.2 axis y", r.axis.y, 0.939693, 1e-5);
    near("lamps 10.2 axis z", r.axis.z, -0.342020, 1e-5);
    near("lamps 10.2 innerCos", r.cosIn, 0.984808, 1e-5);
    near("lamps 10.2 outerCos", r.outerCos, 0.819152, 1e-5);
    near("lamps 10.2 r", r.invInner, 1.0 / 6.0, 1e-7);
    near("lamps 10.2 S", r.S, 0.155172, 1e-5);
    near("lamps 10.2 colour r", r.col.x, 10.996, 5e-4);
    near("lamps 10.2 colour b", r.col.z, 15.708, 5e-4);
    near("lamps 10.2 culling radius", r.cull, 10.432, 5e-4);
    const V3 cc = cullCentre(r);
    near("lamps 10.2 culling centre y", cc.y, 0.327, 5e-4);
    near("lamps 10.2 culling centre z", cc.z, 9.978, 5e-4);
    const V3 L = norm(v3(0.0f, 0.707107f, -0.707107f));
    near("lamps 10.2 c", dot(L, r.axis), 0.906308, 1e-5);
    near("lamps 10.2 spot", spotCone(dot(L, r.axis), r.cosIn, r.outerCos), 0.276808, 1e-5);
    near("lamps 10.2 att", att(8.0f, r.invInner, r.S), 0.242449, 1e-5);
    Px p;
    p.P = v3(-50.03f, 4.4731f, 12.0669f);
    p.N = v3(0, 1, 0);
    p.V = v3(0, 1, 0);
    p.a = p.dA = v3(0.5f);
    near("lamps 10.2 diffTerm", diffTerm(dot(p.N, L), r.invInner, 8.0f, r.wrap), 0.707107, 1e-5);
    const V3 o = lampsDeferred({r}, p, 1.0f, 1.0f, false);
    near("lamps 10.2 deferred r", o.x, 0.08305, 5e-5);
    near("lamps 10.2 deferred g", o.y, 0.08305, 5e-5);
    near("lamps 10.2 deferred b", o.z, 0.11864, 5e-5);
  }
  // 10.3: a bone lamp with specular: intensity 4, inner 7, outer 8, scales with probes (12.1875 / 11.43), wrap 1,
  // specular 1, back surface off; colour (1, 0.285, 0.071); a floor 3 below, V = (0, 0.707107, 0.707107), rough 0.5,
  // F0 0.04, dA 0.5, id 0
  {
    Lamp l;
    l.pos = v3(0.0f, 3.0f, 0.0f);
    l.rgb = v3(1.0f, 0.285f, 0.071f);
    l.intensity = 4.0f, l.inner = 7.0f, l.outer = 8.0f, l.wrap = 1.0f, l.spec = 1.0f, l.back = false;
    l.probeFactor = 12.1875f / 11.43f;
    near("lamps 10.3 probe factor", l.probeFactor, 1.066273, 1e-6);
    const Rec r = record(l, lampK(l), -1, 0);
    near("lamps 10.3 colour r", r.col.x, 13.399, 5e-4);
    near("lamps 10.3 colour g", r.col.y, 3.819, 5e-4);
    near("lamps 10.3 colour b", r.col.z, 0.951, 5e-4);
    near("lamps 10.3 S", r.S, 0.433628, 1e-5);
    near("lamps 10.3 att", att(3.0f, r.invInner, r.S), 0.726024, 1e-5);
    near("lamps 10.3 D_V", dvTerm(0.5f, 0.923880f, 0.923880f), 0.145974, 1e-5);
    Px p;
    p.P = v3(0.0f);
    p.N = v3(0, 1, 0);
    p.V = norm(v3(0.0f, 0.707107f, 0.707107f));
    p.a = p.dA = v3(0.5f);
    p.F0 = 0.04f;
    p.F0c = v3(0.04f);
    p.rough = 0.5f;
    const V3 o = lampsDeferred({r}, p, 1.0f, 1.0f, false);
    near("lamps 10.3 deferred r", o.x, 1.6051, 2e-4);
    near("lamps 10.3 deferred g", o.y, 0.4574, 2e-4);
    near("lamps 10.3 deferred b", o.z, 0.1140, 2e-4);
  }
}
