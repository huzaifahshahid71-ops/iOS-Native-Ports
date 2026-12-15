// (included by tests/port/remake_deferred_test.cpp inside its namespace: near(), yes()) The coatings, the character
// images and the soap-film bubble (port/include/port/remake_coat_math.h) against the stated worked numbers only.
#include "port/remake_coat_math.h"

static void test_coat() {
  using namespace rcoatm;
  // the coating's worked #hc92ff263651d686f pixel in gor_01: n (0, 0, 1), V (0, 0, 1), t0 (1, 0, 0), the tangent texel (1, 0)
  const V3 n = v3(0, 0, 1), V = v3(0, 0, 1), t0 = v3(1, 0, 0);
  const V3 t = coatTangent(t0, 1.0f, n, true, 1.0f, 0.0f);
  near("coat t = t0 at texel (1, 0) x", t.x, 1.0, 1e-6);
  near("coat t = t0 at texel (1, 0) z", t.z, 0.0, 1e-6);
  // 1. FakeView 0.5: A = 0.785, theta 0 (the acos at 1), wgt 1, Vf = (0, 0.707, 0.707)
  near("coat acos(1)", acosPoly(1.0f), 0.0, 1e-6);
  const V3 vf = fakeView(n, V, t0, 0.5f);
  near("coat Vf x", vf.x, 0.0, 1e-5);
  near("coat Vf y", vf.y, 0.707, 1e-3);
  near("coat Vf z", vf.z, 0.707, 1e-3);
  // 2. b = (0, 1, 0); s 0.941 >= 0: aDir b; bent (0, 0, 0.707); Nb (0, 0, 1)
  const V3 b = cross(n, t);
  near("coat b y", b.y, 1.0, 1e-6);
  const V3 nb = bentNormal(n, t, b, vf, 0.941f);
  near("coat Nb x", nb.x, 0.0, 1e-5);
  near("coat Nb y", nb.y, 0.0, 1e-5);
  near("coat Nb z", nb.z, 1.0, 1e-5);
  // 3. R = (0, -0.707, 0.707); r 0.2: the weight 0.979; D1 = (0, -0.692, 0.713)
  const V3 R = coatReflect(nb, vf);
  near("coat R y", R.y, -0.707, 1e-3);
  near("coat R z", R.z, 0.707, 1e-3);
  near("coat dominant weight r 0.2", dominantW(0.2f), 0.979, 1e-3);
  const V3 d1 = dominantDir(nb, vf, 0.2f);
  near("coat D1 y", d1.y, -0.692, 1e-3);
  near("coat D1 z", d1.z, 0.713, 1e-3);
  // 4. the metal turn V = 70 degrees: the lookup (0, 0.4335, -0.894)
  const V3 look = metalLookup(v3(0.0f, -0.692f, 0.713f), 0.0f, 70.0f * 0.0174532925f);
  near("coat lookup x", look.x, 0.0, 1e-6);
  near("coat lookup y", look.y, 0.4335, 1e-3);
  near("coat lookup z", look.z, -0.894, 1e-3);
  // 5. C (0.725, 0.741, 0.831) x exposure 2 = L1 (1.450, 1.482, 1.662); no tint (e48 1, e72 0, e68 0)
  const V3 l1 = coatL1(v3(0.725f, 0.741f, 0.831f), v3(2.0f), 1.0f, v3(1.0f), 0.0f);
  near("coat L1 r", l1.x, 1.450, 1e-3);
  near("coat L1 g", l1.y, 1.482, 1e-3);
  near("coat L1 b", l1.z, 1.662, 1e-3);
  // 6. a sRGB (0.71, 0.929, 0.118) -> linear (0.462, 0.846, 0.013); F0 = 0.996 a = (0.460, 0.843, 0.013)
  const V3 a = v3(rdm::srgbDecode(0.71f), rdm::srgbDecode(0.929f), rdm::srgbDecode(0.118f));
  near("coat a r", a.x, 0.462, 1e-3);
  near("coat a g", a.y, 0.846, 1e-3);
  near("coat a b", a.z, 0.013, 1e-3);
  const V3 f0 = a * 0.996f;
  near("coat F0 r", f0.x, 0.460, 1e-3);
  near("coat F0 g", f0.y, 0.843, 1e-3);
  // 7. (A, B) = (0.0029, 0.9966): E = (0.460, 0.8406, 0.0158), energy (1.0016, 1.0029, 1.0000), IBLa (0.668, 1.249,
  // 0.026)
  const V3 e = coatEnergy(v3(0.460f, 0.843f, 0.013f), 0.0029f, 0.9966f);
  near("coat E r", e.x, 0.460, 1e-3);
  near("coat E g", e.y, 0.8406, 1e-3);
  near("coat E b", e.z, 0.0158, 1e-3);
  const V3 ms = coatMs(v3(0.460f, 0.843f, 0.013f), 0.9966f);
  near("coat energy r", ms.x, 1.0016, 1e-4);
  near("coat energy g", ms.y, 1.0029, 1e-4);
  near("coat energy b", ms.z, 1.0000, 1e-4);
  const V3 ibl = coatIbl(v3(1.450f, 1.482f, 1.662f), v3(0.460f, 0.843f, 0.013f), 0.0029f, 0.9966f);
  near("coat IBLa r", ibl.x, 0.668, 2e-3);
  near("coat IBLa g", ibl.y, 1.249, 2e-3);
  near("coat IBLa b", ibl.z, 0.026, 1e-3);
  // 8. DSI 0: no sun term; param_0f 0: the sweep multiplier 1
  const Alphas al = coatAlphas(0.2f, 0.941f);
  const V3 sun = anisoSun(n, t, b, vf, norm(v3(0.3f, 0.5f, 0.8f)), f0, al, 0.0f, v3(3.14159265f));
  near("coat DSI 0 sun", len(sun), 0.0, 1e-7);
  Sweep sw;
  near("coat sweep param_0f 0", sweepMul(sw, 2.0f, n, vf), 1.0, 0);
  // the roughness floors: alpha = max(r, 0.04)^2, alpha_t / alpha_b at least 0.002
  near("coat alpha r 0.2", al.a, 0.04, 1e-7);
  near("coat alpha_b floor", coatAlphas(0.2f, 1.0f).ab, 0.002, 1e-7);

  // the partner / NPC image (pera_combine_shading): a (0.8, 0.6, 0.4), row 14 defaults (e24 1, e44 0.5, e60 0.85,
  // e36 1), nlc 0.7 (wrap 0.71125), sun colour 1, V_sun 1; GI 0.3; ambient 0; diffuse IBL 0.2; self 0:
  // lit = a 1.0773 = (0.862, 0.646, 0.431), RGBA8 (220, 165, 110)
  near("pera wrap 0.7", peraWrap(0.7f, 0.5f), 0.71125, 1e-6);
  PeraIn pin;
  pin.a = v3(0.8f, 0.6f, 0.4f);
  pin.nlc = 0.7f;
  pin.env1 = v3(3.14159265f);
  pin.giIrr = v3(0.3f);
  pin.iblIrr = v3(0.2f);
  const V3 lit = peraCombineLit(pin);
  near("pera lit r", lit.x, 0.862, 1e-3);
  near("pera lit g", lit.y, 0.646, 1e-3);
  near("pera lit b", lit.z, 0.431, 1e-3);
  yes("pera lit RGBA8", int(lit.x * 255.0f + 0.5f) == 220 && int(lit.y * 255.0f + 0.5f) == 165 &&
                            int(lit.z * 255.0f + 0.5f) == 110);
  // the model_fade worked sun (the same sun): a 0.6, e44 0.5, nlc 0.5 -> wrap 0.53125, sun 0.2789
  near("pera wrap 0.5", peraWrap(0.5f, 0.5f), 0.53125, 1e-6);
  PeraIn s2;
  s2.a = v3(0.6f);
  s2.nlc = 0.5f;
  s2.env1 = v3(3.14159265f);
  near("pera sun 0.6", peraCombineLit(s2).x, 0.2789, 1e-4);
  // the Mario image's mapping: 256 x 256 over 5 x 5.8 about (0, 2.9): a texel 0.0195 x 0.0227; the feet (0, 0) at
  // v 1, the head top (y 5.8) at v 0, x 0 at u 0.5, Flip 1 - u; the mips 256, 128, 64, 32
  near("core texel w", 5.0 / 256.0, 0.0195, 1e-4);
  near("core texel h", 5.8 / 256.0, 0.0227, 1e-4);
  float u = 0, v = 0;
  coreUv(0.0f, 0.0f, 5.0f, 5.8f, 0.0f, 2.9f, false, u, v);
  near("core feet v", v, 1.0, 1e-6);
  near("core x 0 u", u, 0.5, 1e-6);
  coreUv(0.0f, 5.8f, 5.0f, 5.8f, 0.0f, 2.9f, false, u, v);
  near("core head v", v, 0.0, 1e-6);
  coreUv(1.0f, 2.9f, 5.0f, 5.8f, 0.0f, 2.9f, true, u, v);
  near("core flip u", u, 1.0 - (0.5 + 1.0 / 5.0), 1e-6);
  yes("core mips", (256 >> 1) == 128 && (256 >> 2) == 64 && (256 >> 3) == 32);
  yes("core sizes", coreSize(true, false) == 256 && coreSize(false, true) == 128 && coreSize(false, false) == 0);
  float vw = 0, vh = 0;
  slitVolume(1, vw, vh);
  yes("slit bellows 4.25 x 4.25", vw == 4.25f && vh == 4.25f);
  slitVolume(2, vw, vh);
  yes("slit roll 5 x 5.382", vw == 5.0f && vh == 5.382f);

  // the bubble: a horizontal right axis (the correction: spherical, not cylindrical)
  const Basis bb = bubbleBasis(v3(3.0f, 5.0f, 4.0f), v3(0.0f));
  near("bubble R horizontal", bb.r.y, 0.0, 1e-7);
  near("bubble U unit", len(bb.u), 1.0, 1e-5);
  near("bubble U across F", dot(bb.u, bb.f), 0.0, 1e-5);
  yes("bubble U tilts toward an eye above", bb.u.y < 1.0f - 1e-3f);
  // the aurora u: theta spans 60-120 degrees: [1/6, 1/3] on the right half, [2/3, 5/6] on the left (the program's
  // acos)
  near("bubble u right low", auroraU(0.1f, -0.5f), 1.0 / 6.0, 0.01);
  near("bubble u right high", auroraU(0.1f, 0.5f), 1.0 / 3.0, 0.01);
  near("bubble u left", auroraU(-0.1f, -0.5f), 5.0 / 6.0, 0.01);
  near("bubble u left high", auroraU(-0.1f, 0.5f), 2.0 / 3.0, 0.01);
  // the fbm's weights: (32 + 16 + 8 + 4 + 2) / 63 over noise in [0, 1)
  const float fb = bubbleFbm(v3(0.3f, 1.7f, 2.2f));
  yes("bubble fbm range", fb >= 0.0f && fb < 1.0f);
}
