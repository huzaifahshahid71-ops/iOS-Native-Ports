// The remake look's post chain (port/include/port/remake_post_math.h) against the worked numbers its behaviour notes
// state, nothing else. Include at file scope after remake_deferred_test.cpp's helpers (near, yes), before main, and
// call test_post() from main.
#include "port/remake_post_math.h"

static void test_post() {
  // ---- the fog: gon_10's worked pixel (distance 200-450 ^1, height type 1 0-300 ^1, clip -500, default axis)
  {
    rpost::FogParams p;
    p.distOn = true, p.heightOn = true;
    p.distStart = 200, p.distEnd = 450, p.distExp = 1;
    p.heightStartType = 1, p.heightStart = 0, p.heightEnd = 300, p.heightExp = 1;
    p.farZClip = -500;
    p.color[0] = 0.010012f, p.color[1] = 0.050008f, p.color[2] = 0.169994f;
    p.intensity = 0.7999f;
    const float eye[3] = {0, 80, 0};
    const rpost::FogRows f = rpost::fogRows(p, eye);
    // the default direction is the identity: h = world Y, c = world Z
    auto is = [](float a, float b) { return std::fabs(a - b) < 1e-6f; };
    yes("fog default axis identity", is(f.r[4][0], 1) && is(f.r[5][1], 1) && is(f.r[6][2], 1) && is(f.r[4][1], 0) &&
                                         is(f.r[5][2], 0) && is(f.r[6][0], 0));
    const float P[3] = {100, 60, -300};
    const float dx = P[0] - eye[0], dy = P[1] - eye[1], dz = P[2] - eye[2];
    near("fog gon_10 dist", std::sqrt(dx * dx + dy * dy + dz * dz), 316.860, 0.001);
    near("fog gon_10 r", rpost::sat(f.r[0][0] + f.r[0][1] * 316.860f), 0.53256, 1e-5);
    near("fog gon_10 Ad", rpost::fogDist(f, P, eye), 0.46744, 1e-5);
    near("fog gon_10 Ah", rpost::fogHeight(f, P), 0.2, 1e-6);
    near("fog gon_10 A", rpost::fogAmount(f, 3, P, eye), 0.46744, 1e-5);
    const float a = rpost::fogAmount(f, 3, P, eye);
    const float src[3] = {p.color[0] * p.intensity, p.color[1] * p.intensity, p.color[2] * p.intensity};
    near("fog gon_10 src r", src[0], 0.0080086, 2e-7);
    near("fog gon_10 src g", src[1], 0.0400014, 2e-7);
    near("fog gon_10 src b", src[2], 0.1359782, 2e-7);
    near("fog gon_10 gain r", rpost::fogApply(0, src[0], a, false), 0.0037435, 2e-7);
    near("fog gon_10 gain g", rpost::fogApply(0, src[1], a, false), 0.0186982, 2e-7);
    near("fog gon_10 gain b", rpost::fogApply(0, src[2], a, false), 0.0635614, 3e-7);
    // at z = -520 the clip drops the height part: A = Ad
    const float Q[3] = {100, 60, -520};
    near("fog gon_10 clip flag 0", rpost::fogHeight(f, Q), 0.0, 0);
    near("fog gon_10 clip A = Ad", rpost::fogAmount(f, 3, Q, eye), rpost::fogDist(f, Q, eye), 1e-7);
  }
  {
    // tou_10, blend 1: colour 1, intensity 1, 75-300 ^2; at 187.5 A = 0.25, out = 0.75 scene + 0.25
    rpost::FogParams p;
    p.distOn = true, p.distStart = 75, p.distEnd = 300, p.distExp = 2, p.blend = 1;
    const float eye[3] = {0, 0, 0}, P[3] = {187.5f, 0, 0};
    const rpost::FogRows f = rpost::fogRows(p, eye);
    near("fog tou_10 A", rpost::fogAmount(f, 1, P, eye), 0.25, 1e-6);
    near("fog tou_10 lerp", rpost::fogApply(0.4f, 1.0f, 0.25f, true), 0.75 * 0.4 + 0.25, 1e-6);
  }
  // InverseRange: 1 under a unit range
  near("fog inverse range < 1", rpost::inverseRange(10, 10.5f), 1.0, 0);
  {
    // the height frame (M): u = (-dx, dy, -dz), v = (-dx dz (1 - dy) / s2, dz, dy + dx^2 (1 - dy) / s2); 8122764a (az
    // 90, alt 0): u = +X, v = Z
    float r[3][4];
    rpost::fogRotation(90, 0, r);
    near("fog 8122764a u.x", r[1][0], 1, 1e-5);
    near("fog 8122764a u.y", r[1][1], 0, 1e-5);
    near("fog 8122764a u.z", r[1][2], 0, 1e-5);
    near("fog 8122764a v.x", r[2][0], 0, 1e-5);
    near("fog 8122764a v.z", r[2][2], 1, 1e-5);
    // an oblique axis against the stated closed form
    rpost::fogRotation(30, -50, r);
    const float d2r = 3.14159265f / 180.0f;
    const float ddx = -std::sin(30 * d2r) * std::cos(-50 * d2r), ddy = -std::sin(-50 * d2r),
                ddz = std::cos(30 * d2r) * std::cos(-50 * d2r);
    const float s2 = ddx * ddx + ddz * ddz;
    near("fog u oblique x", r[1][0], -ddx, 1e-5);
    near("fog u oblique y", r[1][1], ddy, 1e-5);
    near("fog u oblique z", r[1][2], -ddz, 1e-5);
    near("fog v oblique x", r[2][0], -ddx * ddz * (1 - ddy) / s2, 1e-5);
    near("fog v oblique y", r[2][1], ddz, 1e-5);
    near("fog v oblique z", r[2][2], ddy + ddx * ddx * (1 - ddy) / s2, 1e-5);
  }
  // ---- the depth of field: moo_00 (near 0..0, far 30..300, blur 4; camera 1..1000)
  {
    float r0[4], r1[4];
    rpost::dofRows(0, 0, 30, 300, 4, 1, 1000, r0, r1);
    near("dof moo_00 row0.y", r0[1], 10, 1e-5);
    near("dof moo_00 row0.w", r0[3], 0.0037037, 1e-7);
    near("dof moo_00 row1.w", r1[3], 42.426, 0.001);
    near("dof moo_00 coc at 165", rpost::dofCoc(165, r0), 0.5, 1e-6);
    near("dof moo_00 coc at 25", rpost::dofCoc(25, r0), 0.0, 0);
    near("dof moo_00 reach", rpost::dofReach(0.5f, 4), 1.0, 0);
    // taps 2 and 4 farther than the middle, taps 1 and 3 coc 0.5 and 0: weights (0.5, 1, 0, 1), / 3.5
    const float w[4] = {rpost::dofWeight(0.1f, 0.5f, 0.2f), rpost::dofWeight(0.3f, 0.0f, 0.2f),
                        rpost::dofWeight(0.1f, 0.0f, 0.2f), rpost::dofWeight(0.3f, 0.5f, 0.2f)};
    near("dof weight 1", w[0], 0.5, 0);
    near("dof weight 2", w[1], 1.0, 0);
    near("dof weight 3", w[2], 0.0, 0);
    near("dof weight 4", w[3], 1.0, 0);
    near("dof denominator", 1 + w[0] + w[1] + w[2] + w[3], 3.5, 0);
    // the key: d 0 is near / far, d 1 is 1
    near("dof key at d 1", rpost::dofKey(1, 1, 1000), 1.0, 1e-6);
    // the far-only box: marked past 0.70711 farStart on any world axis
    const float E[3] = {0, 0, 0}, in[3] = {50, 10, 0}, out[3] = {60, 10, 0};
    yes("dof box inside", !rpost::dofBoxMarked(in, E, 80));
    yes("dof box past", rpost::dofBoxMarked(out, E, 80));
  }
  // ---- bloom: the bright pass (D9: E 2, T 1, P 0.3, n 0), the blur weights
  {
    rpost::Bright b;
    b.T = 1, b.P = 0.3f;
    const float c = 1.0f * 2.0f; // (exposed)
    near("bloom D9 inside", c * rpost::lumScale(b, rpost::lum(c, c, c), 0, 0), 0.6, 1e-6);
    const float o = 0.1f * 2.0f;
    near("bloom D9 outside", o * rpost::lumScale(b, rpost::lum(o, o, o), 0, 0), 0.0, 0);
    near("bloom D9 composite centre", 1.0 + 0.3 * 0.6, 1.18, 1e-9);
    near("bloom D9 max combine", std::max(0.6, 0.3 * 0.6), 0.6, 0);
    // bloomWanted 0 drops the normal bright pass; the mesh mask m 1 keeps it, at Tc and P Pc
    b.enable = false;
    near("bloom bloomWanted 0", rpost::lumScale(b, 2, 0, 0), 0.0, 0);
    b.Tc = 0.3f, b.Pc = 2.0f;
    near("bloom mesh mask power", rpost::lumScale(b, 0.5f, 0, 1), 0.3 * 2.0, 1e-6);
    // isMaskBinarization: n >= 0.0001 is 1
    b.enable = true, b.binarize = true;
    near("bloom binarised mask", rpost::lumScale(b, 2, 0.0002f, 0), 0.0, 0);
    near("bloom luma", rpost::lum(1, 1, 1), 1.000001, 1e-6);
    float centre;
    rpost::LinTap side[3];
    yes("bloom k<=1 fetches", rpost::bloomTaps(1, centre, side) == 2);
    near("bloom 9 centre", centre, 0.2270270, 1e-7);
    near("bloom 9 off 1", side[0].offset, 1.3846154, 1e-6);
    near("bloom 9 w 1", side[0].weight, 0.3162162, 1e-7);
    near("bloom 9 off 2", side[1].offset, 3.2307692, 1e-6);
    near("bloom 9 w 2", side[1].weight, 0.0702703, 1e-7);
    yes("bloom k>=2 fetches", rpost::bloomTaps(2, centre, side) == 3);
    near("bloom 13 centre", centre, 0.1964826, 1e-7);
    near("bloom 13 off 1", side[0].offset, 1.4117647, 1e-6);
    near("bloom 13 w 1", side[0].weight, 0.2969070, 1e-7);
    near("bloom 13 off 2", side[1].offset, 3.2941176, 1e-6);
    near("bloom 13 w 2", side[1].weight, 0.0944704, 1e-7);
    near("bloom 13 off 3", side[2].offset, 5.1764706, 1e-6);
    near("bloom 13 w 3", side[2].weight, 0.0103814, 1e-7);
    // D9's columns at E 2, the GT identity there: the tone-mapped value and its 8-bit sRGB
    const float d9[6][2] = {{0.33903f, 157.4f}, {0.27060f, 142.0f}, {0.21923f, 128.9f},
                            {0.20415f, 124.7f}, {0.20062f, 123.7f}, {0.2f, 123.5f}};
    for (const auto& r : d9) {
      near("bloom D9 8-bit", rpost::srgbEncode(r[0]) * 255.0f, r[1], 0.07);
    }
  }
  // ---- the tone map: gor_01's constants, E7
  {
    rpost::Gt g;
    g.P = 2, g.a = 1, g.m = 0.22f, g.l = 0.4f, g.c = 1, g.b = 0;
    const rpost::GtK k = rpost::gtK(g);
    near("gt l0", k.l0, 0.712, 1e-6);
    near("gt S0", k.S0, 0.932, 1e-6);
    near("gt S1", k.S1, 0.932, 1e-6);
    near("gt P - S1", k.C2, 1.068, 1e-6);
    near("gt CP", k.CP, -0.936330, 1e-6);
    near("gt identity below S0", rpost::gt(0.5f, g), 0.5, 1e-6);
    near("gt reaches 1 at 1.00226", rpost::gt(1.00226f, g), 1.0, 2e-5);
    near("exposure 0.5", rpost::exposure(0.5f), 1.41421, 1e-5);
    const float hdr[3] = {0.30f, 0.15f, 0.05f};
    const float e10[3] = {699, 509, 302}, srgb[3] = {0.68308f, 0.49793f, 0.29484f};
    const float e8c[3] = {127.2f, 91.8f, 52.9f};
    const float u0 = 0.5f / 1600.0f, v0 = 0.5f / 900.0f;
    const float vc = rpost::vignette0(u0, v0, 1, 1.4f, 0.8f, 0);
    near("vignette gor_01 corner", vc, 0.50191, 2e-5);
    near("vignette gor_01 centre", rpost::vignette0(0.5f, 0.5f, 1, 1.4f, 0.8f, 0), 1.0, 0);
    near("vignette 1 to uv radius 0.424", rpost::vignette0(0.5f + 0.4242f, 0.5f, 1, 1.4f, 0.8f, 0), 1.0, 1e-4);
    for (int c = 0; c < 3; c++) {
      const float x = rpost::gt(hdr[c] * rpost::exposure(0.5f), g);
      near("E7 default sRGB", rpost::srgbEncode(x), srgb[c], 2e-5);
      near("E7 default 10-bit", std::round(rpost::srgbEncode(x) * 1023.0f), e10[c], 0);
      near("E7 corner 8-bit", rpost::srgbEncode(x * vc) * 255.0f, e8c[c], 0.06);
    }
    const float c1[3] = {1, 0.79774f, 0.48453f}, c1e[3] = {1023, 816, 496}, c1c[3] = {187.8f, 149.1f, 89.2f};
    for (int c = 0; c < 3; c++) {
      const float x = rpost::gt(hdr[c] * rpost::exposure(2.0f), g);
      near("E7 C1 sRGB", rpost::srgbEncode(x), c1[c], 2e-5);
      near("E7 C1 10-bit", std::round(rpost::srgbEncode(x) * 1023.0f), c1e[c], 0);
      near("E7 C1 corner 8-bit", rpost::srgbEncode(x * vc) * 255.0f, c1c[c], 0.06);
    }
  }
  // ---- the pre-HUD filter: brightness levels, the sharpen's step
  {
    near("brightness s at -4", rpost::brightnessS(-4), 1.25, 1e-7);
    near("brightness s at 0", rpost::brightnessS(0), 1.0, 1e-7);
    near("brightness s at +4", rpost::brightnessS(4), 0.75, 1e-7);
    near("brightness identity at s 1", rpost::brightness(0.37f, 1.0f), 0.37, 1e-7);
    near("sharpen dark halo", rpost::sat(rpost::sharpen(0.2f, 0.2f, 0.8f, 0.2f, 0.2f)), 0.0, 0);
    near("sharpen dark halo raw", rpost::sharpen(0.2f, 0.2f, 0.8f, 0.2f, 0.2f), -0.1, 1e-6);
    near("sharpen bright side raw", rpost::sharpen(0.8f, 0.2f, 0.8f, 0.8f, 0.8f), 1.1, 1e-6);
    near("sharpen bright side", rpost::srgbEncode(rpost::sharpen(0.8f, 0.2f, 0.8f, 0.8f, 0.8f)), 1.0, 0);
  }
  // ---- FXAA: the 1:2 staircase (value 1 where col >= 2 row - 15), the pixel (10, 13) and its checks
  {
    auto img = [](int x, int y) { return x >= 2 * y - 15 ? 1.0f : 0.0f; };
    auto fetch = [&](float fx, float fy, float o[3]) {
      const float x = fx - 0.5f, y = fy - 0.5f;
      const int ix = int(std::floor(x)), iy = int(std::floor(y));
      const float tx = x - float(ix), ty = y - float(iy);
      const float v = (img(ix, iy) * (1 - tx) + img(ix + 1, iy) * tx) * (1 - ty) +
                      (img(ix, iy + 1) * (1 - tx) + img(ix + 1, iy + 1) * tx) * ty;
      o[0] = o[1] = o[2] = v;
    };
    float c[3];
    fetch(10.75f, 13.75f, c);
    near("fxaa L++", c[0], 0.1875, 1e-6);
    fetch(10.75f, 12.75f, c);
    near("fxaa L+-", c[0], 0.8125, 1e-6);
    fetch(9.75f, 12.75f, c);
    near("fxaa L--", c[0], 0.75, 1e-6);
    float o[3];
    rpost::fxaa(fetch, 10.5f, 13.5f, o);
    near("fxaa (10, 13)", o[0], 0.37017, 2e-5);
    near("fxaa (10, 13) 10-bit", std::round(o[0] * 1023.0f), 379, 0);
    rpost::fxaa(fetch, 10.5f, 12.5f, o);
    near("fxaa (10, 12)", o[0], 0.938, 0.0006);
    rpost::fxaa(fetch, 11.5f, 13.5f, o);
    near("fxaa (11, 13)", o[0], 0.741, 0.0006);
    rpost::fxaa(fetch, 11.5f, 14.5f, o);
    near("fxaa (11, 14)", o[0], 0.054, 0.0006);
    // a straight vertical edge: the taps run along it, the output is the input
    auto edge = [](float fx, float, float e[3]) {
      const float x = fx - 0.5f;
      const int ix = int(std::floor(x));
      const float tx = x - float(ix);
      auto v = [](int i) { return i >= 10 ? 1.0f : 0.0f; };
      e[0] = e[1] = e[2] = v(ix) * (1 - tx) + v(ix + 1) * tx;
    };
    rpost::fxaa(edge, 9.5f, 5.5f, o);
    near("fxaa vertical edge", o[0], 0.0, 1e-6);
    rpost::fxaa(edge, 10.5f, 5.5f, o);
    near("fxaa vertical edge right", o[0], 1.0, 1e-6);
    auto flat = [](float, float, float e[3]) { e[0] = e[1] = e[2] = 0.4f; };
    rpost::fxaa(flat, 3.5f, 3.5f, o);
    near("fxaa flat", o[0], 0.4, 1e-6);
  }
}
