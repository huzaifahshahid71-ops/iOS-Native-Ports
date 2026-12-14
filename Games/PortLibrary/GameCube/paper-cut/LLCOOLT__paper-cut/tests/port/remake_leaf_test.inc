// The remake look's tracing-paper leaves (port/include/port/remake_leaf_math.h) against the lighting notes' worked
// numbers: mri_01's corrected group-1 front card and the win_00 #hbf8c3c0d493fa0c2 sum. Included by remake_deferred_test.cpp after
// its check helpers (near, yes); test_leaf() is called from its main().
#include "port/remake_leaf_math.h"

static void test_leaf() {
  // mri_01 group 1 (LeafMriA_1 + LeafMriB_1): z -11.75..-9.50, y 10.57..30.15; front plane z -9.50, back plane z -11.45,
  // top light y 30.15, bottom y 10.57. Lights (colour x intensity): front (15, 25, 25), back (0, 0, 20) falloff
  // (1, 0, 24), added 0 (0.2, 1, 0.4) x 20 falloff (1, 0, 0.02), added 1 (0.5, 1, 1) x 50 falloff (1, 0, 0.08);
  // albedo (0.017, 0.019, 0.029); maxLayerAlpha 0.5; sun shading off, emission 0
  rlf::Layer L;
  L.zlo = -11.75f, L.zhi = -9.50f, L.ylo = 10.57f, L.yhi = 30.15f;
  const float front[3] = {15, 25, 25}, back[3] = {0, 0, 20};
  const float add0[3] = {0.2f * 20, 1 * 20, 0.4f * 20}, add1[3] = {0.5f * 50, 1 * 50, 1 * 50};
  const float alb[3] = {0.017f, 0.019f, 0.029f};
  for (int k = 0; k < 3; k++) {
    L.front[k] = front[k], L.back[k] = back[k], L.add[0][k] = add0[k], L.add[1][k] = add1[k], L.albedo[k] = alb[k];
  }
  const float fa[3] = {1, 1, 0}, ba[3] = {1, 0, 24}, a0[3] = {1, 0, 0.02f}, a1[3] = {1, 0, 0.08f};
  for (int k = 0; k < 3; k++) {
    L.frontAtt[k] = fa[k], L.backAtt[k] = ba[k], L.addAtt[0][k] = a0[k], L.addAtt[1][k] = a1[k];
  }
  L.absorb = 0.0f;     // (front plane at zmax)
  L.absorbPow = 0.30f; // (back plane z -11.45 = zmin + 0.30)
  L.addOn[0] = L.addOn[1] = true;
  L.maxLayerAlpha = 0.5f;
  L.sun = false;
  // the front card, z -9.5, a pixel at y 20
  const rdm::V3 s = rlf::lights(L, 20.0f, -9.5f);
  near("leaf Q12 sum r", s.x, 19.4, 0.05);
  near("leaf Q12 sum g", s.y, 37.7, 0.05);
  near("leaf Q12 sum b", s.z, 34.0, 0.05);
  const rdm::V3 o = rlf::out(L, 20.0f, -9.5f);
  near("leaf Q12 out r", o.x, 0.34, 0.01);
  near("leaf Q12 out g", o.y, 0.73, 0.01);
  near("leaf Q12 out b", o.z, 1.0, 0.02);
  near("leaf fall = rdm::leafFalloff", rlf::fall(1.95f, ba), rdm::leafFalloff(1.95f, 1, 0, 24), 1e-7);
  // the picture: the fragment's room (z, y) to its coordinates (the shader's mapping), and a texel's middle holds
  // out() there within 8-bit sRGB of the light / kScale
  float u = 0, v = 0;
  rlf::pictureUv(L, 20.0f, -9.5f, u, v);
  near("leaf uv s (front plane: the box's far side)", u, 1.0, 1e-5);
  near("leaf uv t", v, (20.0 - 10.57) / (30.15 - 10.57), 1e-5);
  static uint8_t px[rlf::kN * rlf::kN * 4];
  rlf::picture(L, px);
  const int iy = 31, iz = 63;
  const float ty = L.ylo + (L.yhi - L.ylo) * (iy + 0.5f) / rlf::kN, tz = L.zlo + (L.zhi - L.zlo) * (iz + 0.5f) / rlf::kN;
  const rdm::V3 want = rlf::out(L, ty, tz);
  const uint8_t* q = px + (size_t(iy) * rlf::kN + iz) * 4;
  near("leaf picture r", rdm::byteDecode(q[0]) * rlf::kScale, want.x, 0.01 * want.x + 0.002);
  near("leaf picture g", rdm::byteDecode(q[1]) * rlf::kScale, want.y, 0.01 * want.y + 0.002);
  near("leaf picture b", rdm::byteDecode(q[2]) * rlf::kScale, want.z, 0.01 * want.z + 0.002);
  yes("leaf picture alpha", q[3] == 0xFF);
  // win_00's #hbf8c3c0d493fa0c2 (Q5, sun shading on): the back light (1, 1, 0.7) x 15 at falloff 1/10 (factors 1, 1, 0: d = 9)
  const float wa[3] = {1, 1, 0};
  near("leaf Q8 x15 at 1/10", 15.0f * rlf::fall(9.0f, wa), 1.5, 1e-6);
  // ... and the worked sum: the layer lights' term (0.99, 1.00, 0.83) + GI (0.094, 0.22, 0.10) + diffuse IBL (0.14,
  // 0.13, 0.09) + sun (0.058, 0.046, 0.023) = (1.28, 1.40, 1.05): an albedo of the lights' term under one unit light
  // at its plane, the other three as the rest x that albedo
  rlf::Layer W;
  W.zlo = 0.0f, W.zhi = 1.0f, W.ylo = 0.0f, W.yhi = 1.0f;
  const float term[3] = {0.99f, 1.00f, 0.83f};
  const float gi[3] = {0.094f, 0.22f, 0.10f}, ibl[3] = {0.14f, 0.13f, 0.09f}, sun[3] = {0.058f, 0.046f, 0.023f};
  for (int k = 0; k < 3; k++) {
    W.front[k] = 1.0f;
    W.frontAtt[k] = k == 0 ? 1.0f : 0.0f;
    W.albedo[k] = term[k];
    W.rest[k] = (gi[k] + ibl[k] + sun[k]) / term[k];
  }
  W.sun = true;
  const rdm::V3 w = rlf::out(W, 0.5f, 1.0f);
  near("leaf Q5 sum r", w.x, 1.28, 0.01);
  near("leaf Q5 sum g", w.y, 1.40, 0.01);
  near("leaf Q5 sum b", w.z, 1.05, 0.01);
  // the layer pass's split (the deferred path's two pictures): clamp(front + back x max(g, 1 - maxLayerAlpha)) + the
  // rest is out() at that thickness; win_00's keys (Q8): front (0.1, 0.2, 0.3) x 2 at zmax + 1, back (1, 1, 0.7) x 15
  // at zmin - 9, factors (1, 1, 0), maxLayerAlpha 0.7 (g never weighs the back light under 0.3)
  rlf::Layer S;
  S.zlo = -12.9f, S.zhi = -12.3f, S.ylo = 0.0f, S.yhi = 10.0f;
  const float fr[3] = {0.1f, 0.2f, 0.3f}, bk[3] = {1.0f, 1.0f, 0.7f};
  for (int k = 0; k < 3; k++) {
    S.front[k] = fr[k] * 2.0f, S.back[k] = bk[k] * 15.0f;
    S.frontAtt[k] = S.backAtt[k] = k < 2 ? 1.0f : 0.0f;
  }
  S.absorb = -1.0f, S.absorbPow = -9.0f, S.maxLayerAlpha = 0.7f;
  const float gs[3] = {1.0f, 0.5f, 0.0f};
  for (float g : gs) {
    const rdm::V3 a = rlf::out(S, 5.0f, -12.6f, g);
    const rdm::V3 al = v3(S.albedo[0], S.albedo[1], S.albedo[2]);
    const rdm::V3 b = rlf::outSplit(al * rlf::frontPart(S, 5.0f, -12.6f), al * rlf::backPart(S, -12.6f), rlf::rest(S),
                                    g, S.maxLayerAlpha);
    near("leaf split r", b.x, a.x, 1e-5);
    near("leaf split g", b.y, a.y, 1e-5);
    near("leaf split b", b.z, a.z, 1e-5);
  }
  // the layer rule (Q8): the first card never lowers green; the second, behind coverage 0.56, by t (1 - 0.44)
  float gr = 1.0f, ga = 1.0f;
  rdm::leafLayer(gr, ga, 0.56f, 255.0f, 0.7f);
  near("leaf layer first g", gr, 1.0, 1e-6);
  near("leaf layer first a", ga, 0.44, 1e-6);
  rdm::leafLayer(gr, ga, 0.56f, 255.0f, 0.7f);
  near("leaf layer second g", gr, 1.0 - 0.7 * 0.56, 1e-6);
}
