// The remake look's character passes (port/include/port/remake_chars_math.h) against the remake's stated worked
// numbers: the player's silhouette, the stencil shadows (gor_01's save block), the model fade. Included by
// remake_deferred_test.cpp after its check helpers (near, yes); test_chars() is called from its main().
#include "port/remake_chars_math.h"

static void test_chars() {
  using rdm::V3;
  using rdm::v3;
  // ---- the player's silhouette (0xc0) ----
  {
    float c[3];
    rchm::silColour(c);
    near("sil colour R (sRGB 45)", c[0], 0.0262412, 2e-6);
    near("sil colour G (sRGB 30)", c[1], 0.0129830, 2e-6);
    near("sil colour B (sRGB 20)", c[2], 0.0069954, 2e-6);
    near("sil k = 1 - 0.98^6", rchm::silK(), 0.1141576, 2e-6);
    // fully behind a wall (V 0, target 1), from E 0 after EnableSilhouette: E_n = 1 - (1 - k)^n
    rchm::SilState s;
    s.E = 0.0f;
    const int at[4] = {1, 5, 10, 30};
    const double wantE[4] = {0.1142, 0.4545, 0.7024, 0.9737}, wantA[4] = {0.0856, 0.3409, 0.5268, 0.7302};
    int n = 0;
    for (int k = 0; k < 4; k++) {
      while (n < at[k]) {
        rchm::silCalc(s, 0.0f);
        n++;
      }
      near("sil E after n calcs", s.E, wantE[k], 6e-5);
      near("sil alpha 0.75 E", rchm::kSilAlpha * s.E, wantA[k], 6e-5);
    }
    // a wall pixel (0.50, 0.40, 0.30) under E = 1
    const V3 w = rchm::silFill(v3(0.50f, 0.40f, 0.30f), 1.0f, 1.0f);
    near("sil wall R", w.x, 0.14468, 6e-6);
    near("sil wall G", w.y, 0.10974, 6e-6);
    near("sil wall B", w.z, 0.08025, 6e-6);
    // 0.5% visible: the target 0.5; from 1% visible it is 0 and E decays 1 -> 0.886 -> 0.298 (10) -> 0.026 (30)
    rchm::SilState h;
    rchm::silCalc(h, 0.005f);
    near("sil 0.5% visible step", h.E, 1.0 + rchm::silK() * (0.5 - 1.0), 1e-6);
    rchm::SilState d;
    rchm::silCalc(d, 0.01f);
    near("sil decay 1 calc", d.E, 0.886, 6e-4);
    for (int k = 1; k < 10; k++) {
      rchm::silCalc(d, 0.01f);
    }
    near("sil decay 10 calcs", d.E, 0.298, 6e-4);
    for (int k = 10; k < 30; k++) {
      rchm::silCalc(d, 0.01f);
    }
    near("sil decay 30 calcs", d.E, 0.026, 6e-4);
    // behind a paper character (rows 14 / 15): e76 0, the pixel unchanged
    const V3 pp = rchm::silFill(v3(0.5f, 0.4f, 0.3f), 1.0f, rchm::silE76(14));
    yes("sil over paper unchanged", pp.x == 0.5f && pp.y == 0.4f && pp.z == 0.3f && rchm::silE76(15) == 0.0f);
    yes("sil row 0 tinted", rchm::silE76(0) == 1.0f);
    near("sil V none counted", rchm::silVisibility(0, 0), 0.0, 0.0);
    // FixPlayerSilhouette(false) from 3: two more frozen calcs
    rchm::SilState f;
    f.E = 0.3f;
    f.fix = 2;
    rchm::silCalc(f, 0.0f);
    rchm::silCalc(f, 0.0f);
    near("sil fix 2 frozen", f.E, 0.3, 1e-7);
    rchm::silCalc(f, 0.0f);
    yes("sil fix resumes", f.E > 0.3f);
  }
  // ---- the stencil shadows: gor_01's save block (#h4576ff9f3cc2ea2e, #h46f2b76b02ba15dc: rounded box (10, 0.5, 0.8, 0.5),
  // bind scale 2.5, at (18.5, 5.5, -60.5): world T (18.5, 6.75, -60.5)) ----
  {
    rchm::Caster c;
    c.X[0] = 2.5f;
    c.Y[1] = 2.5f;
    c.Z[2] = 2.5f;
    c.T[0] = 18.5f;
    c.T[1] = 6.75f;
    c.T[2] = -60.5f;
    c.kind = rchm::kRichBox;
    c.len = 10.0f;
    c.dark = 0.5f;
    c.blur = 0.8f;
    c.radius = 0.5f;
    float lo[3], hi[3];
    rchm::ssAabb(c, lo, hi);
    near("ss cull box y min", lo[1], -4.5, 1e-5);
    near("ss cull box y max", hi[1], 8.0, 1e-5);
    near("ss cube x min", lo[0], 17.25, 1e-5);
    near("ss cube z max", hi[2], -59.25, 1e-5);
    const rchm::Instance in = rchm::ssInstance(c, 0.0f);
    const float wantP[4] = {18.5f, -60.5f, 1.25f, 1.25f}, wantP2[4] = {0.5f, 10.0f, 1.0f, 0.0f},
                wantP3[4] = {0.4f, 2.5f, 0.5f, 0.0f};
    for (int k = 0; k < 4; k++) {
      near("ss P", in.P[k], wantP[k], 1e-5);
      near("ss P2", in.P2[k], wantP2[k], 1e-5);
      near("ss P3", in.P3[k], wantP3[k], 1e-5);
    }
    // the volume: the top face stays at 8.0, the bottom and side faces drop by 10
    yes("ss up face drop O", rchm::ssVertexDrop(2.5f, 0, in.E, in.O) == 0.0f);
    near("ss side face drop", rchm::ssVertexDrop(0.0f, 0, in.E, in.O), 10.0, 0.0);
    near("ss bottom face drop", rchm::ssVertexDrop(-2.5f, 1, in.E, in.O), 10.0, 0.0);
    near("ss bottom (B)", rchm::ssBottom(6.75f, 8.0f), 5.5, 1e-6);
    // floor pixels at y 0 (the collision's Ground)
    const float B = 5.5f;
    const float a1 = rchm::ssAlpha(in, 19.0f, 0.0f, -60.0f, B);
    near("ss (19.0, -60.0) a0", a1, 0.5, 1e-6);
    near("ss (19.0, -60.0) A", rchm::ssStore(a1), 128.0 / 255.0, 1e-6);
    const float a2 = rchm::ssAlpha(in, 19.70f, 0.0f, -60.5f, B);
    near("ss (19.70, -60.5) a0", a2, 0.1172, 1e-4);
    near("ss (19.70, -60.5) A", rchm::ssStore(a2), 30.0 / 255.0, 1e-6);
    const float a3 = rchm::ssAlpha(in, 19.60f, 0.0f, -59.40f, B);
    near("ss (19.60, -59.40) a0", a3, 0.0125, 1e-4);
    near("ss (19.60, -59.40) A", rchm::ssStore(a3), 3.0 / 255.0, 1e-6);
    const V3 lit = rchm::ssComposite(v3(0.40f, 0.35f, 0.30f), rchm::ssStore(a1));
    near("ss composite R", lit.x, 0.1992, 1e-4);
    near("ss composite G", lit.y, 0.1743, 1e-4);
    near("ss composite B", lit.z, 0.1494, 1e-4);
    // an item's 2-unit inverted record: the end fade g = 1 (P2.y < 0), full at the caster's bottom
    rchm::Caster it = c;
    it.len = -rchm::kSsItemLength;
    const rchm::Instance ii = rchm::ssInstance(it, 0.0f);
    near("ss item no fade at the bottom", rchm::ssAlpha(ii, 19.0f, B, -60.0f, B), 0.5, 1e-6);
    near("ss item faded out 2 below", rchm::ssAlpha(ii, 19.0f, B - 2.0f, -60.0f, B), 0.0, 1e-6);
    // the near-plane offset: 0 with the camera far away; O = max.y - c.y when the camera touches the box
    const float far0[3] = {18.5f, 30.0f, 0.0f}, farC[3] = {18.6f, 29.9f, 0.0f};
    near("ss O far", rchm::ssNearOffset(lo, hi, far0, farC), 0.0, 0.0);
    const float n0[3] = {18.5f, 8.05f, -60.5f}, nc[3] = {18.6f, 8.2f, -60.5f};
    near("ss O touching (raised)", rchm::ssNearOffset(lo, hi, n0, nc), 8.0 - 8.2, 1e-5);
    // the cube: 108 indices; extruded (sides and bottom by E, the top by 0) every triangle of area faces out
    const rchm::CubeMesh m = rchm::ssCube();
    bool outward = true, indexed = true;
    int areas = 0;
    float P[24][3];
    for (int v = 0; v < 24; v++) {
      const float* q = &m.v[size_t(v) * 7];
      const float ny = m.v[size_t(v) * 7 + 5];
      const float drop = rchm::ssVertexDrop(ny, 0, 3.0f, 0.0f);
      P[v][0] = q[0];
      P[v][1] = q[1] - drop;
      P[v][2] = q[2];
    }
    for (size_t t = 0; t < 108; t += 3) {
      for (int k = 0; k < 3; k++) {
        indexed = indexed && m.idx[t + size_t(k)] < 24;
      }
      if (!indexed) {
        break;
      }
      const float* p0 = P[m.idx[t]];
      const float* p1 = P[m.idx[t + 1]];
      const float* p2 = P[m.idx[t + 2]];
      const V3 e1 = v3(p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]);
      const V3 e2 = v3(p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2]);
      const V3 nn = v3(e1.y * e2.z - e1.z * e2.y, e1.z * e2.x - e1.x * e2.z, e1.x * e2.y - e1.y * e2.x);
      if (rdm::len(nn) < 1e-6f) {
        continue;
      }
      areas++;
      // (the volume spans y 0.5 .. -3.5: its middle (0, -1.5, 0))
      const V3 mid = v3((p0[0] + p1[0] + p2[0]) / 3.0f, (p0[1] + p1[1] + p2[1]) / 3.0f + 1.5f,
                        (p0[2] + p1[2] + p2[2]) / 3.0f);
      outward = outward && rdm::dot(nn, mid) > 0.0f;
    }
    yes("ss cube indices", indexed);
    yes("ss extruded volume faces out", outward && areas == 12 + 8);
  }
  // ---- the model fade (0x88) ----
  {
    // fade-out from type 0: rate and f per calc (f = 1 - (1 - v)^2.2), the end at calc 8 (NEAR_HIDE)
    rchm::Fade s;
    rchm::fadeStart(s, 2);
    const double wantRate[7] = {0.10334, 0.08668, 0.07002, 0.05336, 0.03670, 0.02004, 0.00338};
    const double wantF[7] = {0.98701, 0.94033, 0.85440, 0.72583, 0.55206, 0.33101, 0.06092};
    for (int k = 0; k < 7; k++) {
      rchm::fadeCalc(s);
      near("fade out rate", s.rate, wantRate[k], 2e-5);
      near("fade out f", s.f, wantF[k], 6e-5);
    }
    rchm::fadeCalc(s);
    yes("fade out ends hidden at calc 8", s.type == 0 && s.nearHide && s.f == 0.0f);
    // fade-in from type 0: f = n 0.01666 / 0.12, type 0 and f 1 at calc 8
    rchm::Fade i;
    rchm::fadeStart(i, 1);
    const double wantIn[7] = {0.13883, 0.27767, 0.41650, 0.55533, 0.69417, 0.83300, 0.97183};
    for (int k = 0; k < 7; k++) {
      rchm::fadeCalc(i);
      near("fade in f", i.f, wantIn[k], 6e-5);
    }
    rchm::fadeCalc(i);
    yes("fade in ends at calc 8", i.type == 0 && !i.nearHide && i.f == 1.0f);
    // gor_01's house door, calc 4 of the fade-out: pera, alpha f; C (0.80, 0.60, 0.40) over (0.20, 0.30, 0.50)
    const float a = rchm::fadeAlpha(0, 0.72583f, 0.0f, 1.0f, 1.0f);
    const V3 r = rchm::fadeResolve(v3(0.80f, 0.60f, 0.40f), a, v3(0.20f, 0.30f, 0.50f));
    near("fade resolve R", r.x, 0.6355, 1e-4);
    near("fade resolve G", r.y, 0.5178, 1e-4);
    near("fade resolve B", r.z, 0.4274, 1e-4);
    // type 4: the material's own opacity
    near("fade type 4 alpha", rchm::fadeAlpha(0, 0.3f, 1.0f, 1.0f, 0.6f), 0.6, 1e-7);
    // the GameCube's alpha falling from opaque starts the same fade-out (the spec's table at calc 4)
    rchm::FadeDriver d;
    rchm::fadeDrive(d, 1.0f);
    bool shown = true;
    for (int k = 0; k < 4; k++) {
      shown = rchm::fadeDrive(d, 0.5f) && shown;
    }
    near("fade from the GameCube's alpha, calc 4", d.s.f, 0.72583, 6e-5);
    yes("fade from the GameCube's alpha shown", shown);
  }
}
