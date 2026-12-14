// HD textures: the parts that need no GPU and no game (hd_core.h).
#include "hd_core.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>

#include <xxhash.h>
#include <zlib.h>

namespace hd {
namespace {

uint32_t be32(const uint8_t* p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; }
uint16_t be16(const uint8_t* p) { return uint16_t(p[0] << 8 | p[1]); }
uint32_t le32(const uint8_t* p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }

struct Block {
  int w, h, bpp;
};
bool blockOf(int format, Block& b) {
  switch (format) {
  case kI4:
  case kCMPR:
    b = {8, 8, 4};
    return true;
  case kI8:
  case kIA4:
    b = {8, 4, 8};
    return true;
  case kIA8:
  case kRGB565:
  case kRGB5A3:
    b = {4, 4, 16};
    return true;
  case kRGBA8:
    b = {4, 4, 32};
    return true;
  default:
    return false;
  }
}

void rgb565(uint16_t v, uint8_t* o) {
  const int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
  o[0] = uint8_t(r << 3 | r >> 2);
  o[1] = uint8_t(g << 2 | g >> 4);
  o[2] = uint8_t(b << 3 | b >> 2);
  o[3] = 255;
}

void rgb5a3(uint16_t v, uint8_t* o) {
  if (v & 0x8000) {
    const int r = (v >> 10) & 31, g = (v >> 5) & 31, b = v & 31;
    o[0] = uint8_t(r << 3 | r >> 2);
    o[1] = uint8_t(g << 3 | g >> 2);
    o[2] = uint8_t(b << 3 | b >> 2);
    o[3] = 255;
  } else {
    const int a = (v >> 12) & 7;
    o[0] = uint8_t(((v >> 8) & 15) * 17);
    o[1] = uint8_t(((v >> 4) & 15) * 17);
    o[2] = uint8_t((v & 15) * 17);
    o[3] = uint8_t(a << 5 | a << 2 | a >> 1);
  }
}

uint8_t clampByte(float v) { return uint8_t(v <= 0.f ? 0.f : v >= 255.f ? 255.f : v + 0.5f); }
uint8_t clampByte(double v) { return uint8_t(v <= 0.0 ? 0.0 : v >= 255.0 ? 255.0 : v + 0.5); }

int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

// a coordinate past an edge, by the wrap mode
int wrapCoord(int v, int n, int mode) {
  if (n <= 1) {
    return 0;
  }
  if (mode == kRepeat) {
    v %= n;
    return v < 0 ? v + n : v;
  }
  if (mode == kMirror) {
    const int period = 2 * n;
    v %= period;
    v = v < 0 ? v + period : v;
    return v < n ? v : period - 1 - v;
  }
  return clampi(v, 0, n - 1);
}

// Keys's cubic, a = -0.5 (smooth; the demo's alpha) or -0.75 (ncnn's resize)
float cubic(float x, float a) {
  x = std::fabs(x);
  if (x <= 1.f) {
    return ((a + 2.f) * x - (a + 3.f)) * x * x + 1.f;
  }
  if (x < 2.f) {
    return ((x - 5.f) * x + 8.f) * x * a - 4.f * a;
  }
  return 0.f;
}

} // namespace

// ---------------------------------------------------------------- TPL, GX

std::vector<TplImage> parseTpl(const uint8_t* data, size_t size) {
  std::vector<TplImage> out;
  if (data == nullptr || size < 12 || be32(data) != 0x0020AF30) {
    return out;
  }
  const uint32_t count = be32(data + 4), table = be32(data + 8);
  if (count == 0 || count > 4096 || size_t(table) + size_t(count) * 8 > size) {
    return out;
  }
  for (uint32_t i = 0; i < count; i++) {
    const uint32_t img = be32(data + table + i * 8);
    if (size_t(img) + 0x24 > size) {
      continue;
    }
    TplImage t;
    t.h = be16(data + img);
    t.w = be16(data + img + 2);
    t.format = int(be32(data + img + 4));
    t.dataOffset = be32(data + img + 8);
    t.wrapS = int(be32(data + img + 12));
    t.wrapT = int(be32(data + img + 16));
    t.maxLod = data[img + 0x22];
    // the image header: min filter at 0x18 (GX_NEAR 0, GX_LINEAR 1, the mip ones 2-5), LOD bias at 0x20, edge
    // LOD, min LOD and max LOD bytes at 0x24-0x26; the levels the game samples
    const uint32_t minFilter = be32(data + img + 0x18);
    t.levels = minFilter >= 2 && minFilter <= 5 ? std::clamp(int(data[img + 0x26]) + 1, 1, 12) : 1;
    const size_t bytes = gxBaseSize(t.w, t.h, t.format);
    if (t.w == 0 || t.h == 0 || bytes == 0 || size_t(t.dataOffset) + bytes > size) {
      continue;
    }
    t.wrapS = t.wrapS > 2 ? 0 : t.wrapS;
    t.wrapT = t.wrapT > 2 ? 0 : t.wrapT;
    out.push_back(t);
  }
  return out;
}

size_t gxBaseSize(int w, int h, int format) {
  Block b;
  if (w <= 0 || h <= 0 || !blockOf(format, b)) {
    return 0;
  }
  const size_t bx = size_t((w + b.w - 1) / b.w), by = size_t((h + b.h - 1) / b.h);
  return bx * by * size_t(b.w * b.h * b.bpp / 8);
}

bool decodeGx(const uint8_t* data, size_t size, int w, int h, int format, Image& out) {
  Block b;
  if (!blockOf(format, b) || size < gxBaseSize(w, h, format)) {
    return false;
  }
  out.resize(w, h);
  const int bxn = (w + b.w - 1) / b.w, byn = (h + b.h - 1) / b.h;
  const uint8_t* p = data;
  auto put = [&](int x, int y, const uint8_t* c) {
    if (x < w && y < h) {
      std::memcpy(out.at(x, y), c, 4);
    }
  };
  for (int by = 0; by < byn; by++) {
    for (int bx = 0; bx < bxn; bx++) {
      const int x0 = bx * b.w, y0 = by * b.h;
      if (format == kCMPR) {
        for (int sb = 0; sb < 4; sb++) {
          uint8_t pal[4][4];
          const uint16_t c0 = be16(p), c1 = be16(p + 2);
          rgb565(c0, pal[0]);
          rgb565(c1, pal[1]);
          for (int k = 0; k < 3; k++) {
            if (c0 > c1) {
              pal[2][k] = uint8_t((2 * pal[0][k] + pal[1][k]) / 3);
              pal[3][k] = uint8_t((pal[0][k] + 2 * pal[1][k]) / 3);
            } else {
              pal[2][k] = uint8_t((pal[0][k] + pal[1][k]) / 2);
              pal[3][k] = 0;
            }
          }
          pal[2][3] = 255;
          pal[3][3] = c0 > c1 ? 255 : 0;
          const uint32_t bits = be32(p + 4);
          p += 8;
          const int sx = x0 + (sb & 1) * 4, sy = y0 + (sb >> 1) * 4;
          for (int i = 0; i < 16; i++) {
            put(sx + i % 4, sy + i / 4, pal[(bits >> (30 - 2 * i)) & 3]);
          }
        }
        continue;
      }
      if (format == kRGBA8) {
        for (int i = 0; i < 16; i++) {
          const uint8_t c[4] = {p[2 * i + 1], p[32 + 2 * i], p[33 + 2 * i], p[2 * i]};
          put(x0 + i % 4, y0 + i / 4, c);
        }
        p += 64;
        continue;
      }
      for (int i = 0; i < b.w * b.h; i++) {
        uint8_t c[4];
        if (format == kI4) {
          const int v = (p[i / 2] >> ((i & 1) ? 0 : 4)) & 15;
          c[0] = c[1] = c[2] = c[3] = uint8_t(v * 17);
        } else if (format == kI8) {
          c[0] = c[1] = c[2] = c[3] = p[i];
        } else if (format == kIA4) {
          c[0] = c[1] = c[2] = uint8_t((p[i] & 15) * 17);
          c[3] = uint8_t((p[i] >> 4) * 17);
        } else if (format == kIA8) {
          c[0] = c[1] = c[2] = p[2 * i + 1];
          c[3] = p[2 * i];
        } else if (format == kRGB565) {
          rgb565(be16(p + 2 * i), c);
        } else {
          rgb5a3(be16(p + 2 * i), c);
        }
        put(x0 + i % b.w, y0 + i / b.w, c);
      }
      p += b.w * b.h * b.bpp / 8;
    }
  }
  return true;
}

uint64_t hashTexels(const uint8_t* data, size_t size) { return XXH64(data, size, 0); }

std::string keyName(const Source& s) {
  char name[96];
  std::snprintf(name, sizeof(name), "tex1_%dx%d_%016llx_%d", s.w, s.h, static_cast<unsigned long long>(s.hash),
                s.format);
  return name;
}

// ---------------------------------------------------------------- classes

int classify(const Source& s, const Image& rgba, std::string& why, bool& pixelArt) {
  pixelArt = s.origin == kPm64;
  const int maxSide = std::max(s.w, s.h), minSide = std::min(s.w, s.h);
  if (maxSide <= 16) {
    why = "tiny";
    return kSkip;
  }
  if (minSide < 8 || maxSide > 8 * minSide) {
    why = "ramp or strip";
    return kSkip;
  }
  if (s.origin == kTtyd && (s.format == kI4 || s.format == kI8 || s.format == kIA4 || s.format == kIA8)) {
    why = "intensity (effect or mask)";
    return kSkip;
  }
  if (s.origin == kTtyd) {
    // text in textures (window and menu captions, the title's logo) and effect sheets: a network invents letter
    // shapes and changes an effect's maths, not its looks
    static const char* const kText[] = {"w/", "mariost.tpl", "fade.tpl", "env.tpl"};
    for (const char* t : kText) {
      if (s.path.compare(0, std::strlen(t), t) == 0) {
        why = "text or effect art";
        return kSkip;
      }
    }
  }
  // the opaque texels' colours: few (16 or less) is pixel art
  if (!pixelArt) {
    std::vector<uint32_t> colours;
    for (size_t i = 0; i < rgba.px.size() && colours.size() <= 16; i += 4) {
      if (rgba.px[i + 3] == 0) {
        continue;
      }
      uint32_t c;
      std::memcpy(&c, &rgba.px[i], 4);
      if (std::find(colours.begin(), colours.end(), c) == colours.end()) {
        colours.push_back(c);
      }
    }
    pixelArt = colours.size() <= 16;
  }
  why.clear();
  return kNeural;
}

// ---------------------------------------------------------------- pre- and post-processing

bool binaryAlpha(const Image& img) {
  for (size_t i = 3; i < img.px.size(); i += 4) {
    if (img.px[i] != 0 && img.px[i] != 255) {
      return false;
    }
  }
  return true;
}

bool hasTransparency(const Image& img) {
  for (size_t i = 3; i < img.px.size(); i += 4) {
    if (img.px[i] != 255) {
      return true;
    }
  }
  return false;
}

void bleed(Image& img) {
  const int w = img.w, h = img.h;
  std::vector<uint8_t> known(size_t(w) * size_t(h));
  double sum[3] = {0, 0, 0};
  size_t opaque = 0;
  for (size_t i = 0; i < known.size(); i++) {
    known[i] = img.px[i * 4 + 3] >= 8;
    if (known[i]) {
      for (int k = 0; k < 3; k++) {
        sum[k] += img.px[i * 4 + k];
      }
      opaque++;
    }
  }
  if (opaque == known.size()) {
    return;
  }
  for (int pass = 0; pass < 8; pass++) {
    std::vector<uint8_t> next = known;
    bool grew = false;
    for (int y = 0; y < h; y++) {
      for (int x = 0; x < w; x++) {
        const size_t i = size_t(y) * size_t(w) + size_t(x);
        if (known[i]) {
          continue;
        }
        int acc[3] = {0, 0, 0}, n = 0;
        for (int dy = -1; dy <= 1; dy++) {
          for (int dx = -1; dx <= 1; dx++) {
            const int nx = x + dx, ny = y + dy;
            if (nx < 0 || ny < 0 || nx >= w || ny >= h) {
              continue;
            }
            const size_t j = size_t(ny) * size_t(w) + size_t(nx);
            if (known[j]) {
              for (int k = 0; k < 3; k++) {
                acc[k] += img.px[j * 4 + k];
              }
              n++;
            }
          }
        }
        if (n > 0) {
          for (int k = 0; k < 3; k++) {
            img.px[i * 4 + k] = uint8_t((acc[k] + n / 2) / n);
          }
          next[i] = 1;
          grew = true;
        }
      }
    }
    known.swap(next);
    if (!grew) {
      break;
    }
  }
  for (size_t i = 0; i < known.size(); i++) {
    if (!known[i]) {
      for (int k = 0; k < 3; k++) {
        img.px[i * 4 + k] = opaque > 0 ? uint8_t(sum[k] / double(opaque) + 0.5) : 0;
      }
    }
  }
}

Image pad(const Image& img, int p, int wrapS, int wrapT) {
  Image out;
  out.resize(img.w + 2 * p, img.h + 2 * p);
  for (int y = 0; y < out.h; y++) {
    const int sy = wrapCoord(y - p, img.h, wrapT);
    for (int x = 0; x < out.w; x++) {
      std::memcpy(out.at(x, y), img.at(wrapCoord(x - p, img.w, wrapS), sy), 4);
    }
  }
  return out;
}

Image crop(const Image& img, int x0, int y0, int w, int h) {
  Image out;
  out.resize(w, h);
  for (int y = 0; y < h; y++) {
    std::memcpy(out.at(0, y), img.at(x0, y0 + y), size_t(w) * 4);
  }
  return out;
}

void scaleAlpha(const Image& src, Image& out, bool binary) {
  const float sx = float(src.w) / float(out.w), sy = float(src.h) / float(out.h);
  for (int y = 0; y < out.h; y++) {
    const float fy = (float(y) + 0.5f) * sy - 0.5f;
    const int iy = int(std::floor(fy));
    float wy[4];
    for (int k = 0; k < 4; k++) {
      wy[k] = cubic(fy - float(iy - 1 + k), -0.5f);
    }
    for (int x = 0; x < out.w; x++) {
      const float fx = (float(x) + 0.5f) * sx - 0.5f;
      const int ix = int(std::floor(fx));
      float acc = 0.f, wsum = 0.f;
      for (int ky = 0; ky < 4; ky++) {
        const int yy = clampi(iy - 1 + ky, 0, src.h - 1);
        for (int kx = 0; kx < 4; kx++) {
          const float wgt = wy[ky] * cubic(fx - float(ix - 1 + kx), -0.5f);
          acc += wgt * float(src.at(clampi(ix - 1 + kx, 0, src.w - 1), yy)[3]);
          wsum += wgt;
        }
      }
      const float a = wsum != 0.f ? acc / wsum : 0.f;
      out.at(x, y)[3] = binary ? (a >= 127.5f ? 255 : 0) : clampByte(a);
    }
  }
  if (binary) {
    keepCentres(src, out);
  }
}

// a cut-out's source texels kept at their centres (each source texel's middle half, at 4x its middle 2x2): a
// diagonal blade one texel wide, which bicubic or the network cuts between its corners, stays whole
void keepCentres(const Image& src, Image& out) {
  if (src.w <= 0 || out.w % src.w != 0 || out.w / src.w < 4) {
    return;
  }
  const int s = out.w / src.w, lo = s / 4, hi = s - s / 4;
  for (int y = 0; y < src.h; y++) {
    for (int x = 0; x < src.w; x++) {
      const uint8_t a = src.at(x, y)[3] >= 128 ? 255 : 0;
      for (int yy = lo; yy < hi; yy++) {
        for (int xx = lo; xx < hi; xx++) {
          out.at(x * s + xx, y * s + yy)[3] = a;
        }
      }
    }
  }
}

Image halveBicubic(const Image& img) {
  static const float kTap[4] = {-0.09375f, 0.59375f, 0.59375f, -0.09375f}; // a = -0.75 at the half
  Image tmp, out;
  tmp.resize(img.w / 2, img.h);
  for (int y = 0; y < img.h; y++) {
    for (int x = 0; x < tmp.w; x++) {
      for (int k = 0; k < 4; k++) {
        float acc = 0.f;
        for (int t = 0; t < 4; t++) {
          acc += kTap[t] * float(img.at(clampi(2 * x - 1 + t, 0, img.w - 1), y)[k]);
        }
        tmp.at(x, y)[k] = clampByte(acc);
      }
    }
  }
  out.resize(tmp.w, img.h / 2);
  for (int y = 0; y < out.h; y++) {
    for (int x = 0; x < out.w; x++) {
      for (int k = 0; k < 4; k++) {
        float acc = 0.f;
        for (int t = 0; t < 4; t++) {
          acc += kTap[t] * float(tmp.at(x, clampi(2 * y - 1 + t, 0, tmp.h - 1))[k]);
        }
        out.at(x, y)[k] = clampByte(acc);
      }
    }
  }
  return out;
}

Image networkInput(const Image& rgba, int wrapS, int wrapT) {
  Image rgb = rgba;
  bleed(rgb);
  for (size_t i = 3; i < rgb.px.size(); i += 4) {
    rgb.px[i] = 255;
  }
  return pad(rgb, kPad, wrapS, wrapT);
}

Image alphaNetworkInput(const Image& rgba, int wrapS, int wrapT) {
  Image grey = rgba;
  for (size_t i = 0; i < grey.px.size(); i += 4) {
    const uint8_t a = grey.px[i + 3];
    grey.px[i] = grey.px[i + 1] = grey.px[i + 2] = a;
    grey.px[i + 3] = 255;
  }
  return pad(grey, kPad, wrapS, wrapT);
}

namespace {
// Lanczos-3 weight
float lanczos3(float x) {
  x = std::fabs(x);
  if (x < 1e-6f) {
    return 1.f;
  }
  if (x >= 3.f) {
    return 0.f;
  }
  const float px = 3.14159265f * x;
  return 3.f * std::sin(px) * std::sin(px / 3.f) / (px * px);
}
// luma of an image box-downscaled by f (RGB only), as floats
std::vector<float> lumaDown(const Image& img, int f) {
  const int w = img.w / f, h = img.h / f;
  std::vector<float> out(size_t(w) * size_t(h));
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      float acc = 0.f;
      for (int yy = 0; yy < f; yy++) {
        for (int xx = 0; xx < f; xx++) {
          const uint8_t* p = img.at(x * f + xx, y * f + yy);
          acc += 0.299f * p[0] + 0.587f * p[1] + 0.114f * p[2];
        }
      }
      out[size_t(y) * size_t(w) + size_t(x)] = acc / float(f * f);
    }
  }
  return out;
}
// |Laplacian| of a w x h luma at (x, y), clamped at the edges
float laplace(const std::vector<float>& l, int w, int h, int x, int y) {
  const auto at = [&](int xx, int yy) { return l[size_t(clampi(yy, 0, h - 1)) * size_t(w) + size_t(clampi(xx, 0, w - 1))]; };
  return std::fabs(4.f * at(x, y) - at(x - 1, y) - at(x + 1, y) - at(x, y - 1) - at(x, y + 1));
}
} // namespace

Image lanczosUp(const Image& rgba, int wrapS, int wrapT, int scale) {
  constexpr int p = 3;
  Image rgb = rgba;
  bleed(rgb);
  const Image src = pad(rgb, p, wrapS, wrapT);
  const int ow = rgba.w * scale, oh = rgba.h * scale;
  // the taps of an output column (row): the six source texels round its centre, from the padded image
  struct Taps {
    int first;
    float w[6];
  };
  const auto taps = [scale](int o) {
    Taps t;
    const float u = (float(o) + 0.5f) / float(scale) - 0.5f;
    const int i = int(std::floor(u));
    t.first = i - 2 + p;
    float sum = 0.f;
    for (int k = 0; k < 6; k++) {
      t.w[k] = lanczos3(u - float(i - 2 + k));
      sum += t.w[k];
    }
    for (float& v : t.w) {
      v /= sum;
    }
    return t;
  };
  std::vector<float> tmp(size_t(ow) * size_t(src.h) * 3);
  for (int x = 0; x < ow; x++) {
    const Taps t = taps(x);
    for (int y = 0; y < src.h; y++) {
      float acc[3] = {0, 0, 0};
      for (int k = 0; k < 6; k++) {
        const uint8_t* q = src.at(t.first + k, y);
        for (int c = 0; c < 3; c++) {
          acc[c] += t.w[k] * float(q[c]);
        }
      }
      for (int c = 0; c < 3; c++) {
        tmp[(size_t(y) * size_t(ow) + size_t(x)) * 3 + size_t(c)] = acc[c];
      }
    }
  }
  Image out;
  out.resize(ow, oh);
  for (int y = 0; y < oh; y++) {
    const Taps t = taps(y);
    for (int x = 0; x < ow; x++) {
      float acc[3] = {0, 0, 0};
      for (int k = 0; k < 6; k++) {
        const float* q = &tmp[(size_t(t.first + k) * size_t(ow) + size_t(x)) * 3];
        for (int c = 0; c < 3; c++) {
          acc[c] += t.w[k] * q[c];
        }
      }
      uint8_t* d = out.at(x, y);
      for (int c = 0; c < 3; c++) {
        d[c] = clampByte(acc[c]);
      }
      d[3] = 255;
    }
  }
  return out;
}

int ruleFor(const std::string& path) {
  // (disc path starts; the automatic detail measure decides the rest, block by block)
  static const struct {
    const char* start;
    int rule;
  } kRules[] = {
      {"a/", kRuleNetwork}, // characters: painted, outlined art the network was made for
  };
  for (const auto& r : kRules) {
    if (path.compare(0, std::strlen(r.start), r.start) == 0) {
      return r.rule;
    }
  }
  return kRuleAuto;
}

Made networkOutput(const Image& rgba, Image up4, Image alphaUp4, int wrapS, int wrapT, int scale, bool binary,
                   int rule) {
  Made m;
  if (scale == 2) {
    up4 = halveBicubic(up4);
    if (alphaUp4.w > 0) {
      alphaUp4 = halveBicubic(alphaUp4);
    }
  }
  Image& out = up4;
  const int s = scale, w = rgba.w, h = rgba.h;
  // colour: the network's share block by block (8x8 source texels), from how much of Lanczos' detail it keeps
  m.how = "animevideov3";
  if (rule != kRuleNetwork) {
    const Image lz = lanczosUp(rgba, wrapS, wrapT, s);
    std::vector<float> share;
    const int bs = 8, bw = (w + bs - 1) / bs, bh = (h + bs - 1) / bs;
    share.assign(size_t(bw) * size_t(bh), 1.f);
    double netSum = 0, lzSum = 0;
    if (rule == kRuleLanczos) {
      share.assign(share.size(), 0.f);
      lzSum = 1;
    } else {
      const std::vector<float> ln = lumaDown(out, s), ll = lumaDown(lz, s);
      for (int by = 0; by < bh; by++) {
        for (int bx = 0; bx < bw; bx++) {
          double en = 0, el = 0;
          int n = 0;
          for (int y = by * bs; y < std::min(h, by * bs + bs); y++) {
            for (int x = bx * bs; x < std::min(w, bx * bs + bs); x++) {
              if (rgba.at(x, y)[3] < 128) {
                continue;
              }
              en += laplace(ln, w, h, x, y);
              el += laplace(ll, w, h, x, y);
              n++;
            }
          }
          netSum += en;
          lzSum += el;
          // flat blocks (little detail to lose) stay the network's
          if (n == 0 || el / n < 3.0) {
            continue;
          }
          const double r = en / el;
          share[size_t(by) * size_t(bw) + size_t(bx)] = float(std::clamp((r - 0.5) / 0.3, 0.0, 1.0));
        }
      }
    }
    m.kept = lzSum > 0 ? netSum / lzSum : 1.0;
    double mean = 0;
    for (float v : share) {
      mean += v;
    }
    mean /= double(share.size());
    if (mean < 0.999) {
      // the shares between block centres bilinear, so no block edge shows
      for (int y = 0; y < h * s; y++) {
        const float fy = (float(y) + 0.5f) / float(s * bs) - 0.5f;
        const int y0 = int(std::floor(fy));
        const float ty = fy - float(y0);
        for (int x = 0; x < w * s; x++) {
          const float fx = (float(x) + 0.5f) / float(s * bs) - 0.5f;
          const int x0 = int(std::floor(fx));
          const float tx = fx - float(x0);
          const auto sh = [&](int bx, int by) {
            return share[size_t(clampi(by, 0, bh - 1)) * size_t(bw) + size_t(clampi(bx, 0, bw - 1))];
          };
          const float k = (sh(x0, y0) * (1.f - tx) + sh(x0 + 1, y0) * tx) * (1.f - ty) +
                          (sh(x0, y0 + 1) * (1.f - tx) + sh(x0 + 1, y0 + 1) * tx) * ty;
          if (k >= 0.999f) {
            continue;
          }
          uint8_t* d = out.at(x, y);
          const uint8_t* l = lz.at(x, y);
          for (int c = 0; c < 3; c++) {
            d[c] = clampByte(float(d[c]) * k + float(l[c]) * (1.f - k));
          }
        }
      }
      char how[48];
      std::snprintf(how, sizeof(how), mean <= 0.001 ? "lanczos" : "blend=%.2f", mean);
      m.how = how;
    }
  }
  // alpha
  if (alphaUp4.w != out.w || alphaUp4.h != out.h) {
    scaleAlpha(rgba, out, binary);
  } else {
    for (int y = 0; y < h * s; y++) {
      const int sy = y / s;
      for (int x = 0; x < w * s; x++) {
        const int sx = x / s;
        // within a texel of the source's edge only: inside (all 3x3 opaque) and outside (all clear) stay so
        int lo = 255, hi = 0;
        for (int dy = -1; dy <= 1; dy++) {
          for (int dx = -1; dx <= 1; dx++) {
            const int a = rgba.at(wrapCoord(sx + dx, w, wrapS), wrapCoord(sy + dy, h, wrapT))[3];
            lo = std::min(lo, a);
            hi = std::max(hi, a);
          }
        }
        const uint8_t* g = alphaUp4.at(x, y);
        int a = (int(g[0]) + int(g[1]) + int(g[2]) + 1) / 3;
        a = std::clamp(a, lo, hi);
        out.at(x, y)[3] = binary ? (a >= 128 ? 255 : 0) : uint8_t(a);
      }
    }
    if (binary) {
      keepCentres(rgba, out);
    }
  }
  m.img = std::move(out);
  return m;
}

// ---------------------------------------------------------------- classic scalers

Image mmpx2(const Image& img) {
  const int w = img.w, h = img.h;
  Image out;
  out.resize(w * 2, h * 2);
  auto src = [&](int x, int y) {
    uint32_t c;
    std::memcpy(&c, img.at(clampi(x, 0, w - 1), clampi(y, 0, h - 1)), 4);
    return c;
  };
  // brightness, a transparent texel counted brightest (the paper's luma)
  auto luma = [&](int x, int y) {
    const uint8_t* p = img.at(clampi(x, 0, w - 1), clampi(y, 0, h - 1));
    return (uint32_t(p[0]) + p[1] + p[2] + 1) * (256u - p[3]);
  };
  auto any3 = [](uint32_t e, uint32_t a, uint32_t b, uint32_t c) { return e == a || e == b || e == c; };
  auto all4 = [](uint32_t e, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    return e == a && e == b && e == c && e == d;
  };
  auto all2 = [](uint32_t e, uint32_t a, uint32_t b) { return e == a && e == b; };
  auto all3 = [](uint32_t e, uint32_t a, uint32_t b, uint32_t c) { return e == a && e == b && e == c; };
  auto none4 = [](uint32_t e, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    return e != a && e != b && e != c && e != d;
  };
  auto none2 = [](uint32_t e, uint32_t a, uint32_t b) { return e != a && e != b; };
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      const uint32_t A = src(x - 1, y - 1), B = src(x, y - 1), C = src(x + 1, y - 1);
      const uint32_t D = src(x - 1, y), E = src(x, y), F = src(x + 1, y);
      const uint32_t G = src(x - 1, y + 1), H = src(x, y + 1), I = src(x + 1, y + 1);
      uint32_t J = E, K = E, L = E, M = E;
      if (!(A == E && B == E && C == E && D == E && F == E && G == E && H == E && I == E)) {
        const uint32_t P = src(x, y - 2), S = src(x, y + 2), Q = src(x - 2, y), R = src(x + 2, y);
        const uint32_t Bl = luma(x, y - 1), Dl = luma(x - 1, y), El = luma(x, y), Fl = luma(x + 1, y),
                       Hl = luma(x, y + 1);
        // 1:1 slopes
        if ((D == B && D != H && D != F) && (El >= Dl || E == A) && any3(E, A, C, G) &&
            (El < Dl || A != D || E != P || E != Q)) {
          J = D;
        }
        if ((B == F && B != D && B != H) && (El >= Bl || E == C) && any3(E, A, C, I) &&
            (El < Bl || C != B || E != P || E != R)) {
          K = B;
        }
        if ((H == D && H != F && H != B) && (El >= Hl || E == G) && any3(E, A, G, I) &&
            (El < Hl || G != H || E != S || E != Q)) {
          L = H;
        }
        if ((F == H && F != B && F != D) && (El >= Fl || E == I) && any3(E, C, G, I) &&
            (El < Fl || I != H || E != R || E != S)) {
          M = F;
        }
        // intersections
        if (E != F && all4(E, C, I, D, Q) && all2(F, B, H) && F != src(x + 3, y)) {
          K = M = F;
        }
        if (E != D && all4(E, A, G, F, R) && all2(D, B, H) && D != src(x - 3, y)) {
          J = L = D;
        }
        if (E != H && all4(E, G, I, B, P) && all2(H, D, F) && H != src(x, y + 3)) {
          L = M = H;
        }
        if (E != B && all4(E, A, C, H, S) && all2(B, D, F) && B != src(x, y - 3)) {
          J = K = B;
        }
        // 2:1 slopes, steep
        if (Bl < El && all4(E, G, H, I, S) && none4(E, A, D, C, F)) {
          J = K = B;
        }
        if (Hl < El && all4(E, A, B, C, P) && none4(E, D, G, I, F)) {
          L = M = H;
        }
        if (Fl < El && all4(E, A, D, G, Q) && none4(E, B, C, I, H)) {
          K = M = F;
        }
        if (Dl < El && all4(E, C, F, I, R) && none4(E, B, A, G, H)) {
          J = L = D;
        }
        // 2:1 slopes, shallow
        if (H != B) {
          if (H != A && H != E && H != C) {
            if (all3(H, G, F, R) && none2(H, D, src(x + 2, y - 1))) {
              L = M;
            }
            if (all3(H, I, D, Q) && none2(H, F, src(x - 2, y - 1))) {
              M = L;
            }
          }
          if (B != I && B != G && B != E) {
            if (all3(B, A, F, R) && none2(B, D, src(x + 2, y + 1))) {
              J = K;
            }
            if (all3(B, C, D, Q) && none2(B, F, src(x - 2, y + 1))) {
              K = J;
            }
          }
        }
        if (F != D) {
          if (D != I && D != E && D != C) {
            if (all3(D, A, H, S) && none2(D, B, src(x + 1, y + 2))) {
              J = L;
            }
            if (all3(D, G, B, P) && none2(D, H, src(x + 1, y - 2))) {
              L = J;
            }
          }
          if (F != E && F != A && F != G) {
            if (all3(F, C, H, S) && none2(F, B, src(x - 1, y + 2))) {
              K = M;
            }
            if (all3(F, I, B, P) && none2(F, H, src(x - 1, y - 2))) {
              M = K;
            }
          }
        }
      }
      std::memcpy(out.at(2 * x, 2 * y), &J, 4);
      std::memcpy(out.at(2 * x + 1, 2 * y), &K, 4);
      std::memcpy(out.at(2 * x, 2 * y + 1), &L, 4);
      std::memcpy(out.at(2 * x + 1, 2 * y + 1), &M, 4);
    }
  }
  return out;
}

namespace {
struct Texel {
  float r, g, b, a; // premultiplied
};
Texel loadTexel(const Image& img, int x, int y) {
  const uint8_t* p = img.at(clampi(x, 0, img.w - 1), clampi(y, 0, img.h - 1));
  const float a = float(p[3]) / 255.f;
  return {float(p[0]) / 255.f * a, float(p[1]) / 255.f * a, float(p[2]) / 255.f * a, a};
}
float texelDiff(Texel x, Texel y) {
  return std::fabs(x.r - y.r) + std::fabs(x.g - y.g) + std::fabs(x.b - y.b) + std::fabs(x.a - y.a);
}
Texel mix4(Texel p, float wp, Texel h, float wh, Texel v, float wv, Texel d, float wd) {
  return {p.r * wp + h.r * wh + v.r * wv + d.r * wd, p.g * wp + h.g * wh + v.g * wv + d.g * wd,
          p.b * wp + h.b * wh + v.b * wv + d.b * wd, p.a * wp + h.a * wh + v.a * wv + d.a * wd};
}
void storeTexel(uint8_t* out, Texel t) {
  if (t.a <= 1.f / 512.f) {
    out[0] = out[1] = out[2] = out[3] = 0;
    return;
  }
  out[0] = clampByte(t.r / t.a * 255.f);
  out[1] = clampByte(t.g / t.a * 255.f);
  out[2] = clampByte(t.b / t.a * 255.f);
  out[3] = clampByte(t.a * 255.f);
}
} // namespace

Image edge2(const Image& img) {
  Image out;
  out.resize(img.w * 2, img.h * 2);
  for (int y = 0; y < img.h; y++) {
    for (int x = 0; x < img.w; x++) {
      const Texel p = loadTexel(img, x, y);
      for (int q = 0; q < 4; q++) {
        const int dx = q & 1, dy = q >> 1;
        const int sx = dx ? 1 : -1, sy = dy ? 1 : -1;
        const Texel hh = loadTexel(img, x + sx, y), vv = loadTexel(img, x, y + sy), dd = loadTexel(img, x + sx, y + sy);
        const float dPD = texelDiff(p, dd), dHV = texelDiff(hh, vv);
        Texel t = mix4(p, 9.f / 16, hh, 3.f / 16, vv, 3.f / 16, dd, 1.f / 16);
        if (dPD > 0.08f && dHV < dPD * 0.5f) {
          const float k = (1.f - 2.f * dHV / dPD) * 0.5f;
          const Texel edge = mix4(p, 0.5f, hh, 0.25f, vv, 0.25f, dd, 0.f);
          t = mix4(t, 1.f - k, edge, k, dd, 0.f, dd, 0.f);
        }
        storeTexel(out.at(x * 2 + dx, y * 2 + dy), t);
      }
    }
  }
  return out;
}

Image classicUp(const Image& src, int scale, bool pixelArt) {
  if (pixelArt) {
    // pixel art keeps its exact colours and its own crisp alpha
    Image up = mmpx2(src);
    return scale == 4 ? mmpx2(up) : up;
  }
  Image rgb = src;
  bleed(rgb);
  for (size_t i = 3; i < rgb.px.size(); i += 4) {
    rgb.px[i] = 255;
  }
  Image up = edge2(rgb);
  if (scale == 4) {
    up = edge2(up);
  }
  scaleAlpha(src, up, binaryAlpha(src));
  return up;
}

// ---------------------------------------------------------------- quality

Quality check(const Image& src, const Image& up, bool binary) {
  Quality q;
  if (src.w <= 0 || up.w % src.w != 0 || up.h % src.h != 0 || up.w / src.w != up.h / src.h) {
    q.why = "size";
    return q;
  }
  const int f = up.w / src.w;
  const float inv = 1.f / float(f * f);
  Image down;
  down.resize(src.w, src.h);
  for (int y = 0; y < src.h; y++) {
    for (int x = 0; x < src.w; x++) {
      float acc[4] = {0, 0, 0, 0};
      for (int yy = 0; yy < f; yy++) {
        for (int xx = 0; xx < f; xx++) {
          const uint8_t* p = up.at(x * f + xx, y * f + yy);
          const float a = float(p[3]) / 255.f;
          for (int k = 0; k < 3; k++) {
            acc[k] += float(p[k]) * a;
          }
          acc[3] += float(p[3]);
        }
      }
      uint8_t* d = down.at(x, y);
      const float a = acc[3] * inv;
      for (int k = 0; k < 3; k++) {
        d[k] = clampByte(a > 0.f ? acc[k] * inv / (a / 255.f) : 0.f);
      }
      d[3] = clampByte(a);
    }
  }
  double mse = 0;
  int lineS = 0, lineBoth = 0, lineEither = 0, aBoth = 0, aEither = 0;
  for (int y = 0; y < src.h; y++) {
    for (int x = 0; x < src.w; x++) {
      const uint8_t* s = src.at(x, y);
      const uint8_t* d = down.at(x, y);
      const double sa = s[3] / 255.0, da = d[3] / 255.0;
      for (int k = 0; k < 3; k++) {
        const double e = double(s[k]) * sa - double(d[k]) * da;
        mse += e * e;
      }
      const bool so = s[3] >= 128, dop = d[3] >= 128;
      aBoth += so && dop;
      aEither += so || dop;
      if (dop && !so) {
        // a new opaque texel: an island if no source texel near it is opaque
        bool near = false;
        for (int dy = -1; dy <= 1 && !near; dy++) {
          for (int dx = -1; dx <= 1 && !near; dx++) {
            near = src.at(clampi(x + dx, 0, src.w - 1), clampi(y + dy, 0, src.h - 1))[3] >= 128;
          }
        }
        q.islands += !near;
      }
      const bool sl = so && (s[0] * 77 + s[1] * 150 + s[2] * 29) < 64 * 256;
      const bool dl = dop && (d[0] * 77 + d[1] * 150 + d[2] * 29) < 64 * 256;
      lineS += sl;
      lineBoth += sl && dl;
      lineEither += sl || dl;
    }
  }
  mse /= double(src.w) * double(src.h) * 3.0;
  q.psnr = mse > 0 ? 10.0 * std::log10(255.0 * 255.0 / mse) : 99.0;
  q.alphaIoU = binary && aEither > 0 ? double(aBoth) / double(aEither) : 1.0;
  q.lineIoU = lineS >= 24 && lineEither > 0 ? double(lineBoth) / double(lineEither) : 1.0;
  // bounds tuned on the disc's characters, maps and icons (the manifest logs every rejection for more tuning)
  if (q.psnr < 26.0) {
    q.why = "colour";
  } else if (q.alphaIoU < 0.95) {
    q.why = "alpha";
  } else if (q.islands > 0) {
    q.why = "islands";
  } else if (q.lineIoU < 0.8) {
    q.why = "outline";
  } else {
    q.ok = true;
  }
  return q;
}

bool outlineNoWorse(const std::string& path, const Image& src, const Quality& q, int scale, bool pixelArt,
                    bool binary) {
  if (q.ok || q.why != "outline" || (path.rfind("m/", 0) != 0 && path.rfind("b/", 0) != 0)) {
    return false;
  }
  const Quality qc = check(src, classicUp(src, scale, pixelArt), binary);
  return qc.lineIoU <= q.lineIoU + 0.02;
}

// ---------------------------------------------------------------- the network

bool Weights::parse(const uint8_t* data, size_t size, std::string& err) {
  layers.clear();
  if (data == nullptr || size < 24 || std::memcmp(data, "PCSR", 4) != 0) {
    err = "not a weights file";
    return false;
  }
  uint32_t h = 0x811C9DC5u;
  for (size_t i = 0; i + 4 < size; i++) {
    h = (h ^ data[i]) * 0x01000193u;
  }
  if (h != le32(data + size - 4)) {
    err = "the weights file is damaged";
    return false;
  }
  fnv = h;
  const uint32_t version = le32(data + 4), count = le32(data + 8);
  scale = int(le32(data + 12));
  features = int(le32(data + 16));
  if (version != 1 || count == 0 || count > 64 || scale != 4) {
    err = "an unknown weights version";
    return false;
  }
  size_t o = 20;
  int lastOut = 3;
  for (uint32_t l = 0; l < count; l++) {
    if (o + 12 > size - 4) {
      err = "the weights file is short";
      return false;
    }
    Layer layer;
    layer.in = int(le32(data + o));
    layer.out = int(le32(data + o + 4));
    layer.prelu = le32(data + o + 8) != 0;
    o += 12;
    const size_t n = size_t(layer.in) * size_t(layer.out) * 9;
    const size_t need = n * 2 + size_t(layer.out) * 4 * (layer.prelu ? 2 : 1);
    if (layer.in != lastOut || layer.out <= 0 || layer.out > 256 || o + need > size - 4) {
      err = "the weights file's layers don't fit";
      return false;
    }
    layer.w.resize(n);
    for (size_t i = 0; i < n; i++) {
      // fp16 to float
      const uint16_t v = uint16_t(data[o + i * 2] | data[o + i * 2 + 1] << 8);
      const uint32_t sign = uint32_t(v & 0x8000) << 16;
      int exp = (v >> 10) & 31;
      uint32_t man = v & 0x3FF, bits;
      if (exp == 0) {
        if (man == 0) {
          bits = sign;
        } else {
          exp = 1;
          while (!(man & 0x400)) {
            man <<= 1;
            exp--;
          }
          man &= 0x3FF;
          bits = sign | uint32_t(exp + 112) << 23 | man << 13;
        }
      } else if (exp == 31) {
        bits = sign | 0x7F800000u | man << 13;
      } else {
        bits = sign | uint32_t(exp + 112) << 23 | man << 13;
      }
      std::memcpy(&layer.w[i], &bits, 4);
    }
    o += n * 2;
    layer.bias.resize(size_t(layer.out));
    std::memcpy(layer.bias.data(), data + o, size_t(layer.out) * 4);
    o += size_t(layer.out) * 4;
    if (layer.prelu) {
      layer.slope.resize(size_t(layer.out));
      std::memcpy(layer.slope.data(), data + o, size_t(layer.out) * 4);
      o += size_t(layer.out) * 4;
    }
    lastOut = layer.out;
    layers.push_back(std::move(layer));
  }
  if (lastOut != 3 * scale * scale) {
    err = "the weights file's last layer isn't the picture";
    return false;
  }
  return true;
}

Image runCpu(const Weights& wts, const Image& rgb) {
  const int w = rgb.w, h = rgb.h, plane = w * h;
  std::vector<float> x(size_t(plane) * 3), input;
  for (int i = 0; i < plane; i++) {
    for (int k = 0; k < 3; k++) {
      x[size_t(k) * size_t(plane) + size_t(i)] = float(rgb.px[size_t(i) * 4 + size_t(k)]) / 255.f;
    }
  }
  input = x;
  for (const Layer& l : wts.layers) {
    std::vector<float> y(size_t(l.out) * size_t(plane));
    for (int o = 0; o < l.out; o++) {
      float* dst = &y[size_t(o) * size_t(plane)];
      std::fill(dst, dst + plane, l.bias[size_t(o)]);
      for (int c = 0; c < l.in; c++) {
        const float* src = &x[size_t(c) * size_t(plane)];
        const float* k = &l.w[(size_t(o) * size_t(l.in) + size_t(c)) * 9];
        for (int yy = 0; yy < h; yy++) {
          for (int ky = 0; ky < 3; ky++) {
            const int sy = yy + ky - 1;
            if (sy < 0 || sy >= h) {
              continue;
            }
            for (int kx = 0; kx < 3; kx++) {
              const float kv = k[ky * 3 + kx];
              const int x0 = std::max(0, 1 - kx), x1 = std::min(w, w + 1 - kx);
              for (int xx = x0; xx < x1; xx++) {
                dst[yy * w + xx] += kv * src[sy * w + xx + kx - 1];
              }
            }
          }
        }
      }
      if (l.prelu) {
        const float s = l.slope[size_t(o)];
        for (int i = 0; i < plane; i++) {
          dst[i] = dst[i] < 0.f ? dst[i] * s : dst[i];
        }
      }
    }
    x.swap(y);
  }
  const int r = wts.scale;
  Image out;
  out.resize(w * r, h * r);
  for (int yy = 0; yy < h * r; yy++) {
    for (int xx = 0; xx < w * r; xx++) {
      const int sx = xx / r, sy = yy / r, sub = (yy % r) * r + (xx % r);
      uint8_t* p = out.at(xx, yy);
      for (int c = 0; c < 3; c++) {
        const float v = x[size_t(c * r * r + sub) * size_t(plane) + size_t(sy * w + sx)] +
                        input[size_t(c) * size_t(plane) + size_t(sy * w + sx)];
        p[c] = clampByte(std::clamp(v, 0.f, 1.f) * 255.f);
      }
      p[3] = 255;
    }
  }
  return out;
}

// ---------------------------------------------------------------- files

namespace {
// a level's alpha (box-averaged) thresholded so it covers the share the top level does (Castano's coverage kept
// for alpha-tested mips), binary again: whatever reference the game's alpha test uses, it sees the same cover
void keepCover(Image& level, double cover) {
  const size_t n = level.px.size() / 4;
  if (n == 0) {
    return;
  }
  int hist[256] = {};
  for (size_t i = 0; i < n; i++) {
    hist[level.px[i * 4 + 3]]++;
  }
  // the threshold t (1..255) whose texels with alpha >= t come nearest the cover
  const double want = cover * double(n);
  double above = 0, best = 1e30;
  int t = 128;
  for (int v = 255; v >= 1; v--) {
    above += double(hist[v]);
    if (std::fabs(above - want) < best) {
      best = std::fabs(above - want);
      t = v;
    }
  }
  for (size_t i = 0; i < n; i++) {
    level.px[i * 4 + 3] = level.px[i * 4 + 3] >= t ? 255 : 0;
  }
}
} // namespace

int hdLevels(const Source& s, int scale) {
  int extra = 0;
  for (int k = scale; k > 1; k /= 2) {
    extra++;
  }
  return std::max(1, s.levels) + extra;
}

std::vector<Image> mipChain(const Image& img, bool cutout, int maxLevels) {
  std::vector<Image> chain{img};
  double cover = 0;
  if (cutout) {
    size_t on = 0;
    for (size_t i = 3; i < img.px.size(); i += 4) {
      on += img.px[i] >= 128;
    }
    cover = img.px.empty() ? 0 : double(on) / double(img.px.size() / 4);
    cutout = cover > 0 && cover < 1;
  }
  // (each level whole 4x4 blocks: Aurora refuses a BC level that isn't, e.g. 160 -> ... 10 -> 5, 232 -> 116 -> 58)
  while ((maxLevels <= 0 || int(chain.size()) < maxLevels) && std::min(chain.back().w, chain.back().h) >= 8 &&
         chain.back().w % 8 == 0 && chain.back().h % 8 == 0) {
    const Image& a = chain.back();
    Image b;
    b.resize(a.w / 2, a.h / 2);
    for (int y = 0; y < b.h; y++) {
      for (int x = 0; x < b.w; x++) {
        float acc[4] = {0, 0, 0, 0};
        for (int k = 0; k < 4; k++) {
          const uint8_t* p = a.at(x * 2 + (k & 1), y * 2 + (k >> 1));
          for (int c = 0; c < 3; c++) {
            acc[c] += float(p[c]) * float(p[3]);
          }
          acc[3] += float(p[3]);
        }
        uint8_t* d = b.at(x, y);
        for (int c = 0; c < 3; c++) {
          d[c] = acc[3] > 0.f ? clampByte(acc[c] / acc[3]) : 0;
        }
        if (cutout && acc[3] <= 0.f) {
          // (a clear texel keeps its neighbours' bled colour: filtering at a cut edge pulls in no black)
          for (int c = 0; c < 3; c++) {
            float plain = 0.f;
            for (int k = 0; k < 4; k++) {
              plain += float(a.at(x * 2 + (k & 1), y * 2 + (k >> 1))[c]);
            }
            d[c] = clampByte(plain / 4.f);
          }
        }
        d[3] = clampByte(acc[3] / 4.f);
      }
    }
    if (cutout) {
      keepCover(b, cover);
    }
    chain.push_back(std::move(b));
  }
  return chain;
}

namespace {

constexpr int kBc7Weights[16] = {0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64};

struct Bits128 {
  uint64_t v[2] = {0, 0};
  int pos = 0;
  void put(uint32_t value, int n) {
    for (int i = 0; i < n; i++, pos++) {
      if (value >> i & 1) {
        v[pos >> 6] |= uint64_t(1) << (pos & 63);
      }
    }
  }
};

uint32_t getBits(const uint8_t* b, int& pos, int n) {
  uint32_t v = 0;
  for (int i = 0; i < n; i++, pos++) {
    v |= uint32_t(b[pos >> 3] >> (pos & 7) & 1) << i;
  }
  return v;
}

int interp(int e0, int e1, int w) { return ((64 - w) * e0 + w * e1 + 32) >> 6; }

// endpoints to 7 bits and a shared p-bit each: the 8-bit values
void quantize(const float e[4], int out[4], int& pbit) {
  float best = 1e30f;
  for (int p = 0; p < 2; p++) {
    int q[4];
    float err = 0.f;
    for (int c = 0; c < 4; c++) {
      const int v = clampi(int(std::lround((e[c] - float(p)) / 2.f)), 0, 127);
      q[c] = v << 1 | p;
      err += (float(q[c]) - e[c]) * (float(q[c]) - e[c]);
    }
    if (err < best) {
      best = err;
      pbit = p;
      std::memcpy(out, q, sizeof(q));
    }
  }
}

// indices for endpoints a, b: the total squared error
int assign(const uint8_t px[16][4], const int a[4], const int b[4], int idx[16]) {
  int pal[16][4];
  for (int i = 0; i < 16; i++) {
    for (int c = 0; c < 4; c++) {
      pal[i][c] = interp(a[c], b[c], kBc7Weights[i]);
    }
  }
  int total = 0;
  for (int t = 0; t < 16; t++) {
    int best = 1 << 30;
    for (int i = 0; i < 16; i++) {
      int e = 0;
      for (int c = 0; c < 4; c++) {
        const int d = int(px[t][c]) - pal[i][c];
        e += d * d;
      }
      if (e < best) {
        best = e;
        idx[t] = i;
      }
    }
    total += best;
  }
  return total;
}

void encodeBc7Block(const uint8_t px[16][4], uint8_t out[16]) {
  // the principal axis of the 16 colours (RGBA), by power iteration
  float mean[4] = {0, 0, 0, 0};
  for (int t = 0; t < 16; t++) {
    for (int c = 0; c < 4; c++) {
      mean[c] += float(px[t][c]) / 16.f;
    }
  }
  float cov[4][4] = {};
  for (int t = 0; t < 16; t++) {
    float d[4];
    for (int c = 0; c < 4; c++) {
      d[c] = float(px[t][c]) - mean[c];
    }
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        cov[i][j] += d[i] * d[j];
      }
    }
  }
  float axis[4] = {1, 1, 1, 1};
  for (int it = 0; it < 8; it++) {
    float n[4] = {0, 0, 0, 0}, len = 0.f;
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        n[i] += cov[i][j] * axis[j];
      }
      len += n[i] * n[i];
    }
    if (len < 1e-12f) {
      break;
    }
    len = 1.f / std::sqrt(len);
    for (int i = 0; i < 4; i++) {
      axis[i] = n[i] * len;
    }
  }
  float tmin = 1e30f, tmax = -1e30f;
  for (int t = 0; t < 16; t++) {
    float d = 0.f;
    for (int c = 0; c < 4; c++) {
      d += (float(px[t][c]) - mean[c]) * axis[c];
    }
    tmin = std::min(tmin, d);
    tmax = std::max(tmax, d);
  }
  float e0[4], e1[4];
  for (int c = 0; c < 4; c++) {
    e0[c] = std::clamp(mean[c] + tmin * axis[c], 0.f, 255.f);
    e1[c] = std::clamp(mean[c] + tmax * axis[c], 0.f, 255.f);
  }
  int a[4], b[4], pa = 0, pb = 0, idx[16];
  quantize(e0, a, pa);
  quantize(e1, b, pb);
  int err = assign(px, a, b, idx);
  // one least-squares refit of the endpoints to the indices
  {
    float aa = 0, ab = 0, bb = 0, ax[4] = {0, 0, 0, 0}, bx[4] = {0, 0, 0, 0};
    for (int t = 0; t < 16; t++) {
      const float wt = float(kBc7Weights[idx[t]]) / 64.f, wa = 1.f - wt;
      aa += wa * wa;
      ab += wa * wt;
      bb += wt * wt;
      for (int c = 0; c < 4; c++) {
        ax[c] += wa * float(px[t][c]);
        bx[c] += wt * float(px[t][c]);
      }
    }
    const float det = aa * bb - ab * ab;
    if (std::fabs(det) > 1e-6f) {
      float f0[4], f1[4];
      for (int c = 0; c < 4; c++) {
        f0[c] = std::clamp((ax[c] * bb - bx[c] * ab) / det, 0.f, 255.f);
        f1[c] = std::clamp((bx[c] * aa - ax[c] * ab) / det, 0.f, 255.f);
      }
      int a2[4], b2[4], pa2 = 0, pb2 = 0, idx2[16];
      quantize(f0, a2, pa2);
      quantize(f1, b2, pb2);
      const int err2 = assign(px, a2, b2, idx2);
      if (err2 < err) {
        std::memcpy(a, a2, sizeof(a));
        std::memcpy(b, b2, sizeof(b));
        std::memcpy(idx, idx2, sizeof(idx));
        pa = pa2;
        pb = pb2;
      }
    }
  }
  // the first index's top bit is implied 0: swap the endpoints if it isn't
  if (idx[0] & 8) {
    for (int c = 0; c < 4; c++) {
      std::swap(a[c], b[c]);
    }
    std::swap(pa, pb);
    for (int& i : idx) {
      i = 15 - i;
    }
  }
  Bits128 bits;
  bits.put(1u << 6, 7); // mode 6
  for (int c = 0; c < 4; c++) {
    bits.put(uint32_t(a[c] >> 1), 7);
    bits.put(uint32_t(b[c] >> 1), 7);
  }
  bits.put(uint32_t(pa), 1);
  bits.put(uint32_t(pb), 1);
  bits.put(uint32_t(idx[0]), 3);
  for (int t = 1; t < 16; t++) {
    bits.put(uint32_t(idx[t]), 4);
  }
  for (int i = 0; i < 16; i++) {
    out[i] = uint8_t(bits.v[i >> 3] >> ((i & 7) * 8));
  }
}

void put32(std::vector<uint8_t>& v, uint32_t x) {
  for (int i = 0; i < 4; i++) {
    v.push_back(uint8_t(x >> (i * 8)));
  }
}
void putBe32(std::vector<uint8_t>& v, uint32_t x) {
  for (int i = 3; i >= 0; i--) {
    v.push_back(uint8_t(x >> (i * 8)));
  }
}

} // namespace

bool decodeBc7Block(const uint8_t* block, uint8_t out[16][4]) {
  if ((block[0] & 0x7F) != 0x40) {
    return false;
  }
  int pos = 7, e[2][4];
  for (int c = 0; c < 4; c++) {
    e[0][c] = int(getBits(block, pos, 7)) << 1;
    e[1][c] = int(getBits(block, pos, 7)) << 1;
  }
  const int p0 = int(getBits(block, pos, 1)), p1 = int(getBits(block, pos, 1));
  for (int c = 0; c < 4; c++) {
    e[0][c] |= p0;
    e[1][c] |= p1;
  }
  for (int t = 0; t < 16; t++) {
    const int i = int(getBits(block, pos, t == 0 ? 3 : 4));
    for (int c = 0; c < 4; c++) {
      out[t][c] = uint8_t(interp(e[0][c], e[1][c], kBc7Weights[i]));
    }
  }
  return true;
}

std::vector<uint8_t> encodeDdsBc7(const Image& img, bool cutout, int maxLevels) {
  std::vector<uint8_t> f;
  if (img.w % 4 != 0 || img.h % 4 != 0 || img.w == 0 || img.h == 0) {
    return f;
  }
  const std::vector<Image> chain = mipChain(img, cutout, maxLevels);
  put32(f, 0x20534444u); // "DDS "
  put32(f, 124);
  put32(f, 0x1 | 0x2 | 0x4 | 0x1000 | 0x20000 | 0x80000); // caps, height, width, pixel format, mip count, linear size
  put32(f, uint32_t(img.h));
  put32(f, uint32_t(img.w));
  put32(f, uint32_t(img.w / 4 * img.h / 4 * 16));
  put32(f, 0);
  put32(f, uint32_t(chain.size()));
  for (int i = 0; i < 11; i++) {
    put32(f, 0);
  }
  put32(f, 32);          // pixel format: size
  put32(f, 0x4);         // FourCC
  put32(f, 0x30315844u); // "DX10"
  for (int i = 0; i < 5; i++) {
    put32(f, 0);
  }
  put32(f, 0x1000 | (chain.size() > 1 ? 0x8 | 0x400000 : 0)); // texture, complex, mipmap
  for (int i = 0; i < 4; i++) {
    put32(f, 0);
  }
  put32(f, 98); // DXGI_FORMAT_BC7_UNORM
  put32(f, 3);  // a 2D texture
  put32(f, 0);
  put32(f, 1);
  put32(f, 0);
  for (const Image& m : chain) {
    const int bw = (m.w + 3) / 4, bh = (m.h + 3) / 4;
    for (int by = 0; by < bh; by++) {
      for (int bx = 0; bx < bw; bx++) {
        uint8_t px[16][4], block[16];
        for (int t = 0; t < 16; t++) {
          std::memcpy(px[t], m.at(std::min(bx * 4 + (t & 3), m.w - 1), std::min(by * 4 + (t >> 2), m.h - 1)), 4);
        }
        encodeBc7Block(px, block);
        f.insert(f.end(), block, block + 16);
      }
    }
  }
  return f;
}

std::vector<uint8_t> encodePng(const Image& img) {
  std::vector<uint8_t> raw;
  raw.reserve((size_t(img.w) * 4 + 1) * size_t(img.h));
  for (int y = 0; y < img.h; y++) {
    raw.push_back(1); // Sub
    const uint8_t* row = img.at(0, y);
    for (int i = 0; i < img.w * 4; i++) {
      raw.push_back(uint8_t(row[i] - (i >= 4 ? row[i - 4] : 0)));
    }
  }
  uLongf zsize = compressBound(uLong(raw.size()));
  std::vector<uint8_t> z(zsize);
  if (compress2(z.data(), &zsize, raw.data(), uLong(raw.size()), 6) != Z_OK) {
    return {};
  }
  z.resize(zsize);
  std::vector<uint8_t> f = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
  auto chunk = [&](const char* type, const std::vector<uint8_t>& data) {
    putBe32(f, uint32_t(data.size()));
    const size_t at = f.size();
    f.insert(f.end(), type, type + 4);
    f.insert(f.end(), data.begin(), data.end());
    putBe32(f, uint32_t(crc32(0, f.data() + at, uInt(f.size() - at))));
  };
  std::vector<uint8_t> ihdr;
  putBe32(ihdr, uint32_t(img.w));
  putBe32(ihdr, uint32_t(img.h));
  ihdr.insert(ihdr.end(), {8, 6, 0, 0, 0});
  chunk("IHDR", ihdr);
  chunk("IDAT", z);
  chunk("IEND", {});
  return f;
}

bool decodeFile(const std::vector<uint8_t>& bytes, Image& out) {
  if (bytes.size() >= 148 && le32(bytes.data()) == 0x20534444u) {
    const int h = int(le32(bytes.data() + 12)), w = int(le32(bytes.data() + 16));
    if (le32(bytes.data() + 84) != 0x30315844u || le32(bytes.data() + 128) != 98 || w <= 0 || h <= 0 ||
        w > 16384 || h > 16384) {
      return false;
    }
    const int bw = (w + 3) / 4, bh = (h + 3) / 4;
    if (bytes.size() < 148 + size_t(bw) * size_t(bh) * 16) {
      return false;
    }
    out.resize(w, h);
    const uint8_t* b = bytes.data() + 148;
    for (int by = 0; by < bh; by++) {
      for (int bx = 0; bx < bw; bx++, b += 16) {
        uint8_t px[16][4];
        if (!decodeBc7Block(b, px)) {
          return false;
        }
        for (int t = 0; t < 16; t++) {
          const int x = bx * 4 + (t & 3), y = by * 4 + (t >> 2);
          if (x < w && y < h) {
            std::memcpy(out.at(x, y), px[t], 4);
          }
        }
      }
    }
    return true;
  }
  if (bytes.size() < 33 || bytes[0] != 0x89 || bytes[1] != 'P') {
    return false;
  }
  size_t o = 8;
  int w = 0, h = 0;
  std::vector<uint8_t> z;
  while (o + 12 <= bytes.size()) {
    const uint32_t len = be32(&bytes[o]);
    if (o + 12 + len > bytes.size()) {
      return false;
    }
    const uint8_t* type = &bytes[o + 4];
    const uint8_t* data = &bytes[o + 8];
    if (std::memcmp(type, "IHDR", 4) == 0 && len >= 13) {
      w = int(be32(data));
      h = int(be32(data + 4));
      if (data[8] != 8 || data[9] != 6 || data[12] != 0 || w <= 0 || h <= 0 || w > 16384 || h > 16384) {
        return false; // only RGBA8, not interlaced (what encodePng writes)
      }
    } else if (std::memcmp(type, "IDAT", 4) == 0) {
      z.insert(z.end(), data, data + len);
    }
    o += 12 + len;
  }
  if (w == 0) {
    return false;
  }
  const size_t stride = size_t(w) * 4;
  std::vector<uint8_t> raw((stride + 1) * size_t(h));
  uLongf rawSize = uLongf(raw.size());
  if (uncompress(raw.data(), &rawSize, z.data(), uLong(z.size())) != Z_OK || rawSize != raw.size()) {
    return false;
  }
  out.resize(w, h);
  for (int y = 0; y < h; y++) {
    const uint8_t filter = raw[size_t(y) * (stride + 1)];
    const uint8_t* in = &raw[size_t(y) * (stride + 1) + 1];
    uint8_t* row = out.at(0, y);
    const uint8_t* up = y > 0 ? out.at(0, y - 1) : nullptr;
    for (size_t i = 0; i < stride; i++) {
      const int a = i >= 4 ? row[i - 4] : 0, b = up != nullptr ? up[i] : 0,
                c = i >= 4 && up != nullptr ? up[i - 4] : 0;
      int v = in[i];
      switch (filter) {
      case 1:
        v += a;
        break;
      case 2:
        v += b;
        break;
      case 3:
        v += (a + b) / 2;
        break;
      case 4: {
        const int p = a + b - c, pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
        v += pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
        break;
      }
      default:
        break;
      }
      row[i] = uint8_t(v);
    }
  }
  return true;
}

void compare(const Image& a, const Image& b, double& psnr, int& maxDiff, int border) {
  double mse = 0;
  size_t n = 0;
  maxDiff = 0;
  for (int y = border; y < std::min(a.h, b.h) - border; y++) {
    for (int x = border; x < std::min(a.w, b.w) - border; x++) {
      for (int k = 0; k < 3; k++) {
        const int d = std::abs(int(a.at(x, y)[k]) - int(b.at(x, y)[k]));
        maxDiff = std::max(maxDiff, d);
        mse += double(d) * double(d);
        n++;
      }
    }
  }
  mse = n > 0 ? mse / double(n) : 0;
  psnr = mse > 0 ? 10.0 * std::log10(255.0 * 255.0 / mse) : 99.0;
}

} // namespace hd
