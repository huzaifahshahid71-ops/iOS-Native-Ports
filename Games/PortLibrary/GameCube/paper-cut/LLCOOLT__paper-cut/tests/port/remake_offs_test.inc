// The remake look's off-screen fades (port/include/port/remake_offs_math.h) against the worked numbers of the
// remake's behaviour: the pipe link's drop-shadow view (D, k, E, the stored depths), its blur weights, the
// receivers' and the backdrop's shadow (F = 0.1 + 0.9 s), the sheet's light, and the stage curtain's planar shadow
// (the order rule, the casters each receiver sees, the worked pixel). Included by remake_deferred_test.cpp, after
// its check helpers (near, yes); test_offs() is called from its main().
#include "port/remake_offs_math.h"

static void test_offs() {
  // (named one by one: the including test has another namespace's V3, M4, v3 ... in scope)
  using roffm::V3, roffm::M4, roffm::DropTap, roffm::CaptureParams, roffm::lightDir, roffm::fitDistance,
      roffm::offCameraZ, roffm::fitEye, roffm::storedDepth, roffm::dropViewProj, roffm::dropTap, roffm::v3,
      roffm::lookAtRH, roffm::dropViewSize, roffm::blurWeights, roffm::casterStore, roffm::blurPassX,
      roffm::kVarFloor, roffm::receiverDepth, roffm::shadowTerm, roffm::sheetLight, roffm::sheetOut,
      roffm::sheetFacing, roffm::sheetSpecFade, roffm::sheetRough, roffm::srgbToLinear, roffm::backdropFactor,
      roffm::shadowFactor, roffm::kBackdropDepth, roffm::fadeCorrect, roffm::pipeParams, roffm::kPipeCamNear,
      roffm::kPipeCamFar, roffm::sheetSide, roffm::sortIndex, roffm::castersBefore, roffm::casterMin,
      roffm::receiverOut, roffm::kUpperShadowR, roffm::kSideShadowR;
  // the drop light: az 170, alt 4 -> D = (-0.1732, -0.0698, -0.9824)
  const V3 d = lightDir(170.0f, 4.0f);
  near("offs D.x", d.x, -0.1732, 5e-4);
  near("offs D.y", d.y, -0.0698, 5e-4);
  near("offs D.z", d.z, -0.9824, 5e-4);
  // the reverse-light switch: az 360 - 170 = 190 mirrors x
  near("offs reverse D.x", lightDir(170.0f, 4.0f, true).x, 0.1732, 5e-4);
  // the fit: k = 540 / tan 20 = 1483.64 (cameraOffset 0); E = -k D = (257.0, 103.6, 1457.5)
  const float k = fitDistance(40.0f, 0.0f);
  near("offs k", k, 1483.64, 0.01);
  near("offs off-camera z", offCameraZ(), 1483.64, 0.01);
  const V3 e = fitEye(d, k);
  near("offs E.x", e.x, 257.0, 0.1);
  near("offs E.y", e.y, 103.6, 0.15); // (the worked value rounds D.y to 0.0698 first)
  near("offs E.z", e.z, 1457.5, 0.1);
  near("offs k + offset", fitDistance(40.0f, 25.0f), 1508.64, 0.01);
  // f / (f - n) = 1584 / 784 = 2.02041; stored depths: origin 0.9310, 100 toward the light 0.8522, 100 beyond ~1.0
  near("offs f/(f-n)", 1584.0 / 784.0, 2.02041, 1e-5);
  near("offs depth origin", storedDepth(k, 800.0f, 1584.0f), 0.9310, 5e-4);
  near("offs depth toward", storedDepth(k - 100.0f, 800.0f, 1584.0f), 0.8522, 5e-4);
  near("offs depth beyond", storedDepth(k + 100.0f, 800.0f, 1584.0f), 1.0, 1e-3);
  // the same through the whole view-projection (perspective, looking at the origin, up +Y)
  const M4 vp = dropViewProj(d, 40.0f, 16.0f / 9.0f, 0.0f, 800.0f, 1584.0f);
  const DropTap o = dropTap(vp, v3(0, 0, 0));
  near("offs VP origin depth", o.z, 0.9310, 5e-4);
  near("offs VP origin u", o.u, 0.5, 1e-5);
  near("offs VP origin v", o.v, 0.5, 1e-5);
  near("offs VP toward depth", dropTap(vp, d * -100.0f).z, 0.8522, 5e-4);
  // the half-extents at the origin: 960 x 540 across the view's own axes
  const M4 view = lookAtRH(e, v3(0, 0, 0), v3(0, 1, 0));
  const V3 right = v3(view.m[0][0], view.m[0][1], view.m[0][2]);
  const V3 up = v3(view.m[1][0], view.m[1][1], view.m[1][2]);
  near("offs half width", dropTap(vp, right * 960.0f).u, 1.0, 1e-4);
  near("offs half height", dropTap(vp, up * 540.0f).v, 1.0, 1e-4);
  yes("offs view sizes", dropViewSize(0) == 180 && dropViewSize(1) == 720);
  // the blur (n 4, I 1.5, B 0.6): raw 1.5, 1.0465, 0.3554, 0.05874; W 4.4213; normalised 0.3393 0.2367 0.0804 0.0133
  float w[12], raw[12];
  yes("offs blur n", blurWeights(4, 1.5f, 0.6f, w, raw) == 4);
  near("offs raw 0", raw[0], 1.5, 1e-4);
  near("offs raw 1", raw[1], 1.0465, 1e-4);
  near("offs raw 2", raw[2], 0.3554, 1e-4);
  near("offs raw 3", raw[3], 0.05874, 1e-5);
  near("offs W", raw[0] + 2.0 * (raw[1] + raw[2] + raw[3]), 4.4213, 1e-4);
  near("offs w0", w[0], 0.3393, 1e-4);
  near("offs w1", w[1], 0.2367, 1e-4);
  near("offs w2", w[2], 0.0804, 1e-4);
  near("offs w3", w[3], 0.0133, 1e-4);
  near("offs weights sum", w[0] + 2.0 * (w[1] + w[2] + w[3]), 1.0, 1e-5);
  // a caster texel at d 0.40: stored 0.401; a flat row gives x 0.599 (mean 0.401) after the pass
  near("offs caster store", casterStore(0.40f), 0.401, 1e-6);
  const float flat[7] = {0.401f, 0.401f, 0.401f, 0.401f, 0.401f, 0.401f, 0.401f};
  near("offs flat pass x", blurPassX(flat, 4, w), 0.599, 1e-6);
  // the receivers' floor 1e-4 (m0); the full-screen receiver's depth is always 1
  near("offs m0", kVarFloor, 1e-4, 1e-9);
  near("offs t_r", receiverDepth(0.37f), 1.0, 0);
  // the sheet (Dk 0.9, a 0): self-shadowed (z_s 0.55 > mean 0.401) -> s ~0, F 0.1; base (0.6, 0.5, 0.4) -> (0.06,
  // 0.05, 0.04); unshadowed, q' 0.8 -> F 0.8 -> (0.48, 0.40, 0.32)
  const float sSelf = shadowTerm(0.599f, 0.0f, 0.55f, 0.0f);
  near("offs self s", sSelf, 0.0, 0.01);
  const float fSelf = sheetLight(0.8f, sSelf, 0.9f);
  near("offs self F", fSelf, 0.1, 0.01);
  // (with s taken as 0, as the worked frame does)
  const V3 outSelf = sheetOut(v3(0.6f, 0.5f, 0.4f), v3(0, 0, 0), sheetLight(0.8f, 0.0f, 0.9f), v3(0, 0, 0));
  near("offs self out r", outSelf.x, 0.06, 0.001);
  near("offs self out g", outSelf.y, 0.05, 0.001);
  near("offs self out b", outSelf.z, 0.04, 0.001);
  const float fLit = sheetLight(0.8f, 1.0f, 0.9f);
  near("offs lit F", fLit, 0.8, 1e-6);
  const V3 outLit = sheetOut(v3(0.6f, 0.5f, 0.4f), v3(0, 0, 0), fLit, v3(0, 0, 0));
  near("offs lit out r", outLit.x, 0.48, 1e-5);
  near("offs lit out g", outLit.y, 0.40, 1e-5);
  near("offs lit out b", outLit.z, 0.32, 1e-5);
  // s = 1 when the receiver is in front (t <= mean) and where nothing was drawn (mean 1)
  near("offs s in front", shadowTerm(0.599f, 0.0f, 0.30f, 0.0f), 1.0, 0);
  near("offs s nothing", shadowTerm(0.0f, 0.0f, 0.9f, 0.0f), 1.0, 0);
  // q = min(max(-N.D, 0.001) / 0.9824, 1): facing the light 1; turned away 0.001 / 0.9824
  near("offs q facing", sheetFacing(d * -1.0f, d, 0.0f), 1.0, 1e-6);
  near("offs q away", sheetFacing(d, d, 0.0f), 0.001 / 0.9824, 1e-6);
  // the specular's fade by the world z: 0 within 1 unit, 1 at 100, 0.5 at 50.5
  near("offs spec fade 1", sheetSpecFade(1.0f), 0.0, 0);
  near("offs spec fade 100", sheetSpecFade(-100.0f), 1.0, 1e-6);
  near("offs spec fade 50.5", sheetSpecFade(50.5f), 0.5, 1e-6);
  near("offs rough floor", sheetRough(0.99f), 0.04, 1e-7);
  near("offs edge linear 1", srgbToLinear(1.0f), 1.0, 1e-6);
  // the backdrop (Dk 0.9, a 0, C 0): F = 0.1 + 0.9 s; shadowed 0.1, unshadowed 1
  near("offs backdrop shadowed", backdropFactor(0.599f, 0.0f, 0.55f, 0.0f, 0.9f, 0.0f), 0.1, 0.01);
  near("offs backdrop lit", backdropFactor(0.599f, 0.0f, 0.30f, 0.0f, 0.9f, 0.0f), 1.0, 1e-6);
  near("offs F = 0.1 + 0.9 s", shadowFactor(0.5f, 0.9f, 0.0f), 0.55, 1e-6);
  near("offs backdrop depth", kBackdropDepth, 0.999, 1e-7);
  // a non-pipe receiver in a room's default set (Dk 0.8, a 0.36, C 0): a shadowed 0.5 -> 0.10; unshadowed stays
  near("offs fld shadowed", 0.5 * shadowFactor(0.0f, 0.8f, 0.0f), 0.10, 1e-6);
  near("offs fld lit", 0.5 * shadowFactor(1.0f, 0.8f, 0.0f), 0.5, 1e-6);
  // the distance fade's correction with c 1 is the identity
  near("offs fade c 1", fadeCorrect(0.3f, 1.0f, 0.75f, 0.25f), 0.3, 1e-6);
  // the pipe link's parameters replace the room's
  const CaptureParams pp = pipeParams();
  yes("offs pipe params", pp.darkness == 0.9f && pp.amount == 0.0f && !pp.enableFrameBufferShadow &&
                              pp.near_ == 800.0f && pp.far_ == 1584.0f && pp.blurSamples == 4);
  yes("offs pipe camera", kPipeCamNear == 300.0f && kPipeCamFar == 5000.0f);
  // the sheet's side letter is the opposite of the fade's direction
  yes("offs sheet sides", sheetSide(0) == 'D' && sheetSide(1) == 'U' && sheetSide(2) == 'R' && sheetSide(3) == 'L');

  // the curtain's order: the integer after the last '_', the name cut at "__" first
  yes("offs order 0", sortIndex("PanelA1_0") == 0);
  yes("offs order shadow", sortIndex("PanelA1_Shadow_2") == 2);
  yes("offs order 20", sortIndex("SideShadowL_20") == 20);
  yes("offs order cut", sortIndex("PanelA2_4__Mt_Panel_7") == 4);
  yes("offs order none", sortIndex("Panel") == -1 && sortIndex("Panel_x") == -1);
  // the curtain's layout: casters at 2, 5, 8, 11, 14, 17, 20; receivers at the others
  const int casters[7] = {2, 5, 8, 11, 14, 17, 20};
  yes("offs tier 1 never shadowed", castersBefore(casters, 7, 0) == 0 && castersBefore(casters, 7, 1) == 0);
  yes("offs tier 2 sees index 2 only", castersBefore(casters, 7, 3) == 1 && castersBefore(casters, 7, 4) == 1);
  yes("offs tier 3", castersBefore(casters, 7, 6) == 2 && castersBefore(casters, 7, 7) == 2);
  yes("offs right side sees the 9 upper", castersBefore(casters, 7, 15) == 5 && castersBefore(casters, 7, 16) == 5);
  yes("offs left side sees the right shadow too", castersBefore(casters, 7, 18) == 6 && castersBefore(casters, 7, 19) == 6);
  bool lastRead = false;
  for (int r = 0; r <= 20; r++) {
    lastRead = lastRead || castersBefore(casters, 7, r) == 7;
  }
  yes("offs the last caster is read by nothing", !lastRead);
  // the casters' minimum, cleared to 1
  const float reds[3] = {0.9f, 0.745f, 0.8f};
  near("offs caster min", casterMin(reds, 3), 0.745, 1e-7);
  near("offs caster min none", casterMin(reds, 0), 1.0, 0);
  // the worked pixel: (0.60, 0.10, 0.10) under the upper plateau 0.745 -> (0.447, 0.075, 0.075)
  const V3 px = receiverOut(v3(0.60f, 0.10f, 0.10f), 0.745f);
  near("offs curtain r", px.x, 0.447, 5e-4);
  near("offs curtain g", px.y, 0.075, 6e-4);
  near("offs curtain b", px.z, 0.075, 6e-4);
  near("offs curtain uncovered", receiverOut(v3(0.60f, 0.10f, 0.10f), 1.0f).x, 0.60, 1e-6);
  yes("offs fallbacks", kUpperShadowR == 0.75f && kSideShadowR == 0.58f);
}
