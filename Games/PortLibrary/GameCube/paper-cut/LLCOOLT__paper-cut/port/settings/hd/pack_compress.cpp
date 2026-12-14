// Texture packs compressed for the GPU: the ASTC 4x4 block encoder and the DDS writers (pack_compress.h). Written
// from the Khronos Data Format Specification's ASTC chapter; checked against remake_tex.cpp's decoder by
// tests/port/pack_tool.cpp.
#include "pack_compress.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace hd {
namespace {

struct Bits {
  uint8_t b[16] = {};
  void put(int at, int n, uint32_t v) {
    for (int i = 0; i < n; i++) {
      if ((v >> i & 1) != 0) {
        b[(at + i) >> 3] |= uint8_t(1u << ((at + i) & 7));
      }
    }
  }
  bool get(int at) const { return (b[at >> 3] >> (at & 7) & 1) != 0; }
};

// the weight levels as the decoder unquantises them (0..64): 8 levels (3 bits) and 5 (a quint, no bits)
const int kLevels8[8] = {0, 9, 18, 27, 37, 46, 55, 64};
const int kLevels5[5] = {0, 16, 32, 48, 64};

// a quint triple's 7 bits (the decoder's table read backwards): the first found for each triple
struct QuintTable {
  uint8_t q[5][5][5];
  QuintTable() {
    std::memset(q, 0xFF, sizeof(q));
    for (int Q = 127; Q >= 0; Q--) { // (down: the smallest Q that decodes to a triple is kept)
      int t[3];
      const auto bit = [&](int k) { return Q >> k & 1; };
      if ((Q >> 1 & 3) == 3 && (Q >> 5 & 3) == 0) {
        const int n0 = 1 - bit(0);
        t[2] = bit(0) << 2 | (bit(4) & n0) << 1 | (bit(3) & n0);
        t[1] = t[0] = 4;
      } else {
        int C;
        if ((Q >> 1 & 3) == 3) {
          t[2] = 4;
          C = (Q >> 3 & 3) << 3 | (~(Q >> 5) & 3) << 1 | bit(0);
        } else {
          t[2] = Q >> 5 & 3;
          C = Q & 0x1F;
        }
        if ((C & 7) == 5) {
          t[1] = 4;
          t[0] = C >> 3 & 3;
        } else {
          t[1] = C >> 3 & 3;
          t[0] = C & 7;
        }
      }
      if (t[0] < 5 && t[1] < 5 && t[2] < 5) {
        q[t[0]][t[1]][t[2]] = uint8_t(Q);
      }
    }
  }
};
const QuintTable kQuints;

int decoded(int e0, int e1, int w) {
  const int c0 = e0 << 8 | e0, c1 = e1 << 8 | e1;
  return ((c0 * (64 - w) + c1 * w + 32) >> 6) >> 8;
}

struct Fit {
  int e[2][4] = {};
  int w[16] = {}; // level indices
  double err = 1e300;
};

// the best level for each texel given the endpoints (exactly as decoded), and the total squared error
double assign(const uint8_t px[16][4], int channels, const int* levels, int nLevels, Fit& f) {
  double total = 0;
  for (int i = 0; i < 16; i++) {
    int best = 0;
    long bestErr = 0x7FFFFFFF;
    for (int l = 0; l < nLevels; l++) {
      long err = 0;
      for (int c = 0; c < channels; c++) {
        const int d = decoded(f.e[0][c], f.e[1][c], levels[l]) - int(px[i][c]);
        err += long(d) * d;
      }
      if (err < bestErr) {
        bestErr = err;
        best = l;
      }
    }
    f.w[i] = best;
    total += double(bestErr);
  }
  f.err = total;
  return total;
}

// the decoder swaps (and blue-contracts) a pair whose second colour sums lower than its first: kept in order, the
// weights turned round
void order(Fit& f, int nLevels) {
  if (f.e[1][0] + f.e[1][1] + f.e[1][2] < f.e[0][0] + f.e[0][1] + f.e[0][2]) {
    for (int c = 0; c < 4; c++) {
      std::swap(f.e[0][c], f.e[1][c]);
    }
    for (int& w : f.w) {
      w = nLevels - 1 - w;
    }
  }
}

int clampByte(double v) { return int(std::clamp(std::lround(v), 0L, 255L)); }

Fit fitBlock(const uint8_t px[16][4], int channels, const int* levels, int nLevels) {
  double mean[4] = {};
  for (int i = 0; i < 16; i++) {
    for (int c = 0; c < channels; c++) {
      mean[c] += px[i][c] / 16.0;
    }
  }
  double cov[4][4] = {};
  for (int i = 0; i < 16; i++) {
    for (int a = 0; a < channels; a++) {
      for (int b = 0; b < channels; b++) {
        cov[a][b] += (px[i][a] - mean[a]) * (px[i][b] - mean[b]);
      }
    }
  }
  double axis[4] = {1, 1, 1, 1};
  for (int it = 0; it < 12; it++) {
    double next[4] = {};
    for (int a = 0; a < channels; a++) {
      for (int b = 0; b < channels; b++) {
        next[a] += cov[a][b] * axis[b];
      }
    }
    double len = 0;
    for (int c = 0; c < channels; c++) {
      len += next[c] * next[c];
    }
    if (len < 1e-12) {
      break;
    }
    len = std::sqrt(len);
    for (int c = 0; c < channels; c++) {
      axis[c] = next[c] / len;
    }
  }
  double tmin = 1e30, tmax = -1e30;
  for (int i = 0; i < 16; i++) {
    double t = 0;
    for (int c = 0; c < channels; c++) {
      t += (px[i][c] - mean[c]) * axis[c];
    }
    tmin = std::min(tmin, t);
    tmax = std::max(tmax, t);
  }
  Fit best;
  Fit f;
  for (int c = 0; c < 4; c++) {
    f.e[0][c] = c < channels ? clampByte(mean[c] + tmin * axis[c]) : 255;
    f.e[1][c] = c < channels ? clampByte(mean[c] + tmax * axis[c]) : 255;
  }
  order(f, nLevels);
  assign(px, channels, levels, nLevels, f);
  best = f;
  // least squares on the endpoints with the weights held, then the weights again: twice
  for (int it = 0; it < 2; it++) {
    double aa = 0, ab = 0, bb = 0, ax[4] = {}, bx[4] = {};
    for (int i = 0; i < 16; i++) {
      const double t = levels[f.w[i]] / 64.0, s = 1.0 - t;
      aa += s * s;
      ab += s * t;
      bb += t * t;
      for (int c = 0; c < channels; c++) {
        ax[c] += s * px[i][c];
        bx[c] += t * px[i][c];
      }
    }
    const double det = aa * bb - ab * ab;
    if (std::fabs(det) < 1e-9) {
      break;
    }
    Fit g = f;
    for (int c = 0; c < channels; c++) {
      g.e[0][c] = clampByte((ax[c] * bb - bx[c] * ab) / det);
      g.e[1][c] = clampByte((bx[c] * aa - ax[c] * ab) / det);
    }
    order(g, nLevels);
    assign(px, channels, levels, nLevels, g);
    if (g.err >= best.err) {
      break;
    }
    best = f = g;
  }
  return best;
}

void put32(std::vector<uint8_t>& v, uint32_t x) {
  for (int i = 0; i < 4; i++) {
    v.push_back(uint8_t(x >> (i * 8)));
  }
}

// a DX10 DDS header for the chain (block 0: uncompressed RGBA8)
void ddsHeader(std::vector<uint8_t>& f, const Image& img, size_t levels, uint32_t dxgi, bool blocks) {
  put32(f, 0x20534444u); // "DDS "
  put32(f, 124);
  put32(f, 0x1 | 0x2 | 0x4 | 0x1000 | 0x20000 | (blocks ? 0x80000 : 0x8));
  put32(f, uint32_t(img.h));
  put32(f, uint32_t(img.w));
  put32(f, blocks ? uint32_t((img.w + 3) / 4 * ((img.h + 3) / 4) * 16) : uint32_t(img.w * 4));
  put32(f, 0);
  put32(f, uint32_t(levels));
  for (int i = 0; i < 11; i++) {
    put32(f, 0);
  }
  put32(f, 32);
  put32(f, 0x4);         // FourCC
  put32(f, 0x30315844u); // "DX10"
  for (int i = 0; i < 5; i++) {
    put32(f, 0);
  }
  put32(f, 0x1000 | (levels > 1 ? 0x8 | 0x400000 : 0));
  for (int i = 0; i < 4; i++) {
    put32(f, 0);
  }
  put32(f, dxgi);
  put32(f, 3); // a 2D texture
  put32(f, 0);
  put32(f, 1);
  put32(f, 0);
}

} // namespace

void encodeAstc4x4Block(const uint8_t px[16][4], uint8_t out[16]) {
  bool same = true, opaque = true;
  for (int i = 0; i < 16; i++) {
    same = same && std::memcmp(px[i], px[0], 4) == 0;
    opaque = opaque && px[i][3] == 255;
  }
  Bits blk;
  if (same) {
    // void extent, LDR: mode 0x1FC, the reserved bits and the extent's coordinates all ones (no extent), then
    // the colour as four UNORM16
    blk.put(0, 9, 0x1FC);
    for (int k = 10; k < 64; k++) {
      blk.put(k, 1, 1);
    }
    for (int c = 0; c < 4; c++) {
      blk.put(64 + c * 16, 16, uint32_t(px[0][c]) * 257u);
    }
    std::memcpy(out, blk.b, 16);
    return;
  }
  // block mode: a 4x4 weight grid (A = 2, B = 0), one plane, low precision; R (bits 4, 0, 1) picks the weights'
  // range: 7 = 8 levels (3 bits each, 48 bits), 5 = 5 levels (quints, 38 bits). The colour then has 63 or 73 bits:
  // 6 or 8 values of 8 bits fit, so the decoder takes the 256 range.
  const int channels = opaque ? 3 : 4;
  const int* levels = opaque ? kLevels8 : kLevels5;
  const int nLevels = opaque ? 8 : 5;
  const Fit f = fitBlock(px, channels, levels, nLevels);
  const int r = opaque ? 7 : 5;
  const uint32_t mode = uint32_t((r >> 1 & 1) | (r >> 2 & 1) << 1 | (r & 1) << 4 | 2 << 5);
  blk.put(0, 11, mode);
  blk.put(11, 2, 0);                    // one partition
  blk.put(13, 4, opaque ? 8u : 12u);    // CEM 8: RGB direct; 12: RGBA direct
  for (int c = 0, at = 17; c < channels; c++, at += 16) { // v0 v1 = red's pair, then green's, blue's, alpha's
    blk.put(at, 8, uint32_t(f.e[0][c]));
    blk.put(at + 8, 8, uint32_t(f.e[1][c]));
  }
  // the weights' stream, then written from the block's top bit down
  Bits s;
  int len = 0;
  if (opaque) {
    for (int i = 0; i < 16; i++) {
      s.put(len, 3, uint32_t(f.w[i]));
      len += 3;
    }
  } else {
    for (int i = 0; i < 16; i += 3) {
      const int q0 = f.w[i], q1 = i + 1 < 16 ? f.w[i + 1] : 0, q2 = i + 2 < 16 ? f.w[i + 2] : 0;
      const uint32_t Q = kQuints.q[q0][q1][q2];
      const int n = i + 3 <= 16 ? 7 : 3; // (16 = five triples and one: its 3 bits, the rest zeros)
      s.put(len, n, Q);
      len += n;
    }
  }
  for (int k = 0; k < len; k++) {
    if (s.get(k)) {
      blk.put(127 - k, 1, 1);
    }
  }
  std::memcpy(out, blk.b, 16);
}

std::vector<uint8_t> encodeDdsAstc(const Image& img, bool cutout, int maxLevels) {
  std::vector<uint8_t> f;
  if (img.w % 4 != 0 || img.h % 4 != 0 || img.w == 0 || img.h == 0) {
    return f;
  }
  const std::vector<Image> chain = mipChain(img, cutout, maxLevels);
  ddsHeader(f, img, chain.size(), 134, true); // DXGI_FORMAT_ASTC_4X4_UNORM
  for (const Image& m : chain) {
    const int bw = (m.w + 3) / 4, bh = (m.h + 3) / 4;
    for (int by = 0; by < bh; by++) {
      for (int bx = 0; bx < bw; bx++) {
        uint8_t px[16][4], block[16];
        for (int t = 0; t < 16; t++) {
          std::memcpy(px[t], m.at(std::min(bx * 4 + (t & 3), m.w - 1), std::min(by * 4 + (t >> 2), m.h - 1)), 4);
        }
        encodeAstc4x4Block(px, block);
        f.insert(f.end(), block, block + 16);
      }
    }
  }
  return f;
}

std::vector<uint8_t> encodeDdsRgba(const Image& img) {
  std::vector<uint8_t> f;
  if (img.w == 0 || img.h == 0) {
    return f;
  }
  const std::vector<Image> chain = mipChain(img);
  ddsHeader(f, img, chain.size(), 28, false); // DXGI_FORMAT_R8G8B8A8_UNORM
  for (const Image& m : chain) {
    f.insert(f.end(), m.px.begin(), m.px.end());
  }
  return f;
}

} // namespace hd
