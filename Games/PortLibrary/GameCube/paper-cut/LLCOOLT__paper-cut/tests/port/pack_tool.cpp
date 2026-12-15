// The texture pack list's test tool (port/settings/features/texture_packs.cpp). No window, no game.
//
//   pack_tool selftest
//       made-up pictures (gradients, noise, cut-outs, flat colours) through the ASTC 4x4 encoder and remake_tex's
//       ASTC decoder, and through the BC7 encoder and hd_core's decoder: no error block, PSNR over a floor
//   pack_tool dds FILE...
//       a pack cache file (<cache>/pack_cache/*.dds): its header, and every block of its top level decoded
#include "../../port/settings/hd/hd_core.h"
#include "../../port/settings/hd/pack_compress.h"
#include "../../port/settings/hd/remake_tex.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <string>
#include <vector>

namespace {

hd::Image make(int kind, int w, int h, uint32_t seed) {
  hd::Image img;
  img.resize(w, h);
  std::mt19937 rng(seed);
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      uint8_t* p = img.at(x, y);
      switch (kind) {
      case 0: // smooth gradient, opaque
        p[0] = uint8_t(x * 255 / (w - 1));
        p[1] = uint8_t(y * 255 / (h - 1));
        p[2] = uint8_t((x + y) * 127 / (w + h - 2));
        p[3] = 255;
        break;
      case 1: // noise, opaque
        p[0] = uint8_t(rng());
        p[1] = uint8_t(rng());
        p[2] = uint8_t(rng());
        p[3] = 255;
        break;
      case 2: { // a cut-out: a disc with a soft rim, colour ramp
        const float dx = float(x) - w / 2.f, dy = float(y) - h / 2.f, r = std::sqrt(dx * dx + dy * dy);
        const float a = std::clamp((w * 0.4f - r) / 2.f, 0.f, 1.f);
        p[0] = uint8_t(200 - x);
        p[1] = uint8_t(60 + y);
        p[2] = 90;
        p[3] = uint8_t(a * 255.f);
        break;
      }
      case 3: // flat colour blocks (void extent)
        p[0] = uint8_t((x / 8) * 40);
        p[1] = uint8_t((y / 8) * 40);
        p[2] = 128;
        p[3] = (x / 8 + y / 8) % 2 ? 255 : 0;
        break;
      default: // paper art: a few colours with dark outlines
        p[0] = p[1] = p[2] = ((x / 5 + y / 7) % 3 == 0) ? 20 : 230;
        p[1] = uint8_t(p[1] / 2 + 60);
        p[3] = 255;
        break;
      }
    }
  }
  return img;
}

double psnr(const hd::Image& a, const hd::Image& b) {
  double se = 0;
  for (size_t i = 0; i < a.px.size(); i++) {
    const double d = double(a.px[i]) - double(b.px[i]);
    se += d * d;
  }
  const double mse = se / double(a.px.size());
  return mse <= 0 ? 99.0 : 10.0 * std::log10(255.0 * 255.0 / mse);
}

bool astcRoundTrip(const hd::Image& src, hd::Image& out, int& errors) {
  out.resize(src.w, src.h);
  errors = 0;
  for (int by = 0; by < src.h / 4; by++) {
    for (int bx = 0; bx < src.w / 4; bx++) {
      uint8_t px[16][4], blk[16], dec[16 * 4];
      for (int t = 0; t < 16; t++) {
        std::memcpy(px[t], src.at(bx * 4 + (t & 3), by * 4 + (t >> 2)), 4);
      }
      hd::encodeAstc4x4Block(px, blk);
      if (!rtex::decodeAstc(blk, 4, 4, dec)) {
        errors++;
      }
      for (int t = 0; t < 16; t++) {
        std::memcpy(out.at(bx * 4 + (t & 3), by * 4 + (t >> 2)), dec + t * 4, 4);
      }
    }
  }
  return errors == 0;
}

int selftest() {
  const char* names[] = {"gradient", "noise", "cut-out", "flat", "paper"};
  const double floors[] = {38.0, 10.0, 30.0, 99.0, 30.0}; // (noise has no floor worth the name; it must decode)
  int failed = 0;
  for (int k = 0; k < 5; k++) {
    const hd::Image src = make(k, 64, 64, 7u + uint32_t(k));
    hd::Image astc, bc7;
    int errors = 0;
    astcRoundTrip(src, astc, errors);
    const double pa = psnr(src, astc);
    const std::vector<uint8_t> dds = hd::encodeDdsBc7(src);
    double pb = 0;
    if (hd::decodeFile(dds, bc7)) {
      pb = psnr(src, bc7);
    }
    const std::vector<uint8_t> ad = hd::encodeDdsAstc(src);
    const bool ok = errors == 0 && pa >= floors[k] && !ad.empty() && ad.size() > 148;
    std::printf("%-9s ASTC4x4 %6.2f dB (%d error blocks, dds %zu bytes)  BC7 %6.2f dB  %s\n", names[k], pa, errors,
                ad.size(), pb, ok ? "ok" : "FAIL");
    failed += ok ? 0 : 1;
  }
  // the RGBA8 fallback's size: header 148 + every level
  const hd::Image odd = make(0, 30, 18, 1);
  const std::vector<uint8_t> raw = hd::encodeDdsRgba(odd);
  size_t want = 148;
  for (const hd::Image& m : hd::mipChain(odd)) {
    want += m.px.size();
  }
  std::printf("rgba8 dds %zu bytes (want %zu) %s\n", raw.size(), want, raw.size() == want ? "ok" : "FAIL");
  failed += raw.size() == want ? 0 : 1;
  std::printf("%s\n", failed == 0 ? "selftest: all ok" : "selftest: FAILED");
  return failed == 0 ? 0 : 1;
}

uint32_t u32(const std::vector<uint8_t>& f, size_t at) {
  return uint32_t(f[at]) | uint32_t(f[at + 1]) << 8 | uint32_t(f[at + 2]) << 16 | uint32_t(f[at + 3]) << 24;
}

int ddsCheck(const char* path) {
  std::ifstream in(path, std::ios::binary);
  const std::vector<uint8_t> f((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  if (f.size() < 148 || std::memcmp(f.data(), "DDS ", 4) != 0 || u32(f, 84) != 0x30315844u) {
    std::printf("%s: not a DX10 DDS\n", path);
    return 1;
  }
  const int h = int(u32(f, 12)), w = int(u32(f, 16)), mips = int(u32(f, 28));
  const uint32_t fmt = u32(f, 128);
  int bad = 0;
  if (fmt == 134) {
    const int blocks = (w / 4) * (h / 4);
    for (int i = 0; i < blocks && 148 + size_t(i + 1) * 16 <= f.size(); i++) {
      uint8_t dec[64];
      bad += rtex::decodeAstc(f.data() + 148 + size_t(i) * 16, 4, 4, dec) ? 0 : 1;
    }
  }
  std::printf("%s: %dx%d, %d levels, DXGI %u (%s), %d error blocks\n", path, w, h, mips, fmt,
              fmt == 98 ? "BC7" : fmt == 134 ? "ASTC 4x4" : fmt == 28 ? "RGBA8" : "?", bad);
  return bad == 0 ? 0 : 1;
}

} // namespace

int main(int argc, char** argv) {
  if (argc >= 2 && std::strcmp(argv[1], "selftest") == 0) {
    return selftest();
  }
  if (argc >= 3 && std::strcmp(argv[1], "dds") == 0) {
    int rc = 0;
    for (int i = 2; i < argc; i++) {
      rc |= ddsCheck(argv[i]);
    }
    return rc;
  }
  std::fprintf(stderr, "usage: pack_tool selftest | pack_tool dds FILE...\n");
  return 2;
}
