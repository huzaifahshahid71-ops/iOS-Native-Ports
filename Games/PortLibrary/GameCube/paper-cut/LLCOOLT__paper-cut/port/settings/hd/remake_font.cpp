// Remake fonts: the FFNT reader and the text drawing (remake_font.h). Plain C++, no game and no GPU.
#include "remake_font.h"

#include "remake_tex.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace rtex {

namespace {

uint16_t le16(const std::vector<uint8_t>& d, size_t o) { return uint16_t(d[o] | d[o + 1] << 8); }
uint32_t le32(const std::vector<uint8_t>& d, size_t o) {
  return uint32_t(d[o]) | uint32_t(d[o + 1]) << 8 | uint32_t(d[o + 2]) << 16 | uint32_t(d[o + 3]) << 24;
}

// the sheets' texture (one BNTX texture, a layer per sheet)
bool sheetTexture(const Font& f, Bntx& b, std::string& err) {
  if (f.bntxAt >= f.bytes.size() || !parseBntx(f.bytes.data() + f.bntxAt, f.bytes.size() - f.bntxAt, b, err)) {
    if (err.empty()) {
      err = "no sheets";
    }
    return false;
  }
  if (b.textures.empty()) {
    err = "no sheets";
    return false;
  }
  return true;
}

// one sheet decoded into (ink, cover) pairs, top row first; false if it can't be read
bool decodeSheet(Font& f, int k) {
  if (k < 0 || k >= f.sheets) {
    return false;
  }
  if (f.decoded.size() < size_t(f.sheets)) {
    f.decoded.resize(size_t(f.sheets));
  }
  if (!f.decoded[size_t(k)].empty()) {
    return true;
  }
  Bntx b;
  std::string err;
  if (!sheetTexture(f, b, err)) {
    return false;
  }
  Texture t = b.textures[0];
  t.dataOffset += size_t(k) * f.sheetStride;
  hd::Image img;
  if (t.dataOffset >= b.size || !decodeTexture(b, t, img, err) || img.w != f.sheetW || img.h != f.sheetH) {
    return false;
  }
  // with the fonts' channel mapping applied, red is the face (white for a font without an outline) and alpha the
  // whole letter; without one, the first channel is the letter (and the second, if any, the whole letter). The
  // image is stored upside down
  const bool mapped = t.compSel != 0 && t.compSel != 0x05040302u;
  const bool two = (t.format >> 8) == kBC5;
  std::vector<uint8_t>& out = f.decoded[size_t(k)];
  out.resize(size_t(img.w) * size_t(img.h) * 2);
  for (int y = 0; y < img.h; y++) {
    const uint8_t* src = img.at(0, img.h - 1 - y);
    uint8_t* dst = &out[size_t(y) * size_t(img.w) * 2];
    for (int x = 0; x < img.w; x++) {
      const uint8_t* s = src + x * 4;
      dst[x * 2] = mapped ? s[0] : two ? s[0] : 255;
      dst[x * 2 + 1] = mapped ? s[3] : two ? s[1] : s[0];
    }
  }
  return true;
}

void sampleBilinear(const hd::Image& img, float u, float v, float out[3]) {
  const float x = std::clamp(u, 0.f, 1.f) * float(img.w - 1), y = std::clamp(v, 0.f, 1.f) * float(img.h - 1);
  const int x0 = int(x), y0 = int(y);
  const int x1 = std::min(x0 + 1, img.w - 1), y1 = std::min(y0 + 1, img.h - 1);
  const float fx = x - float(x0), fy = y - float(y0);
  for (int c = 0; c < 3; c++) {
    const float a = img.at(x0, y0)[c] * (1 - fx) + img.at(x1, y0)[c] * fx;
    const float b = img.at(x0, y1)[c] * (1 - fx) + img.at(x1, y1)[c] * fx;
    out[c] = a * (1 - fy) + b * fy;
  }
}

} // namespace

bool parseFont(std::vector<uint8_t> bytes, Font& f, std::string& err) {
  f = Font{};
  const std::vector<uint8_t>& d = bytes;
  if (d.size() < 0x14 || std::memcmp(d.data(), "FFNT", 4) != 0 || d[4] != 0xFF || d[5] != 0xFE) {
    err = "not a little-endian FFNT font";
    return false;
  }
  // the sections, by their tags
  size_t finf = 0, krng = 0;
  for (size_t at = le16(d, 6); at + 8 <= d.size();) {
    const uint32_t size = le32(d, at + 4);
    if (std::memcmp(&d[at], "FINF", 4) == 0) {
      finf = at + 8;
    } else if (std::memcmp(&d[at], "KRNG", 4) == 0) {
      krng = at + 8;
    } else if (std::memcmp(&d[at], "TGLP", 4) != 0 && std::memcmp(&d[at], "CWDH", 4) != 0 &&
               std::memcmp(&d[at], "CMAP", 4) != 0) {
      break;
    }
    if (size < 8) {
      break;
    }
    at += size;
  }
  if (finf == 0 || finf + 0x18 > d.size()) {
    err = "no font information";
    return false;
  }
  // FINF: type, height, width, ascent, line feed, the default glyph, its widths, the encoding, then where the glyph
  // table, the first widths range and the first character map are (each its section's data)
  f.ascent = d[finf + 3];
  f.lineFeed = le16(d, finf + 4);
  f.defaultGlyph = le16(d, finf + 6);
  f.defaultWidth = FontGlyph{int8_t(d[finf + 8]), d[finf + 9], d[finf + 10]};
  const size_t tglp = le32(d, finf + 12);
  size_t cwdh = le32(d, finf + 16), cmap = le32(d, finf + 20);
  if (tglp + 0x1C > d.size()) {
    err = "no glyph table";
    return false;
  }
  // TGLP: cell size, sheet count, widest glyph, a sheet's size, the baseline, the sheets' format, cells per row,
  // rows per sheet, the sheet's size in texels, where the sheets are
  f.cellW = d[tglp];
  f.cellH = d[tglp + 1];
  f.sheets = d[tglp + 2];
  f.baseline = le16(d, tglp + 8);
  const int fmt = le16(d, tglp + 10);
  f.perRow = le16(d, tglp + 12);
  f.rows = le16(d, tglp + 14);
  f.sheetW = le16(d, tglp + 16);
  f.sheetH = le16(d, tglp + 18);
  f.bntxAt = le32(d, tglp + 20);
  f.outlined = fmt == 13; // two channels (BC5): the face and the whole letter
  if (f.cellW == 0 || f.cellH == 0 || f.sheets == 0 || f.perRow == 0 || f.rows == 0 ||
      f.perRow * (f.cellW + 1) > f.sheetW || f.rows * (f.cellH + 1) > f.sheetH) {
    err = "glyph table out of range";
    return false;
  }
  // widths: a chain of ranges (first glyph, last glyph, the next range), three bytes per glyph
  for (int guard = 0; cwdh != 0 && cwdh + 8 <= d.size() && guard < 4096; guard++) {
    const int first = le16(d, cwdh), last = le16(d, cwdh + 2);
    const size_t next = le32(d, cwdh + 4);
    for (int g = first; g <= last && cwdh + 8 + size_t(g - first) * 3 + 3 <= d.size(); g++) {
      const size_t o = cwdh + 8 + size_t(g - first) * 3;
      f.widths[g] = FontGlyph{int8_t(d[o]), d[o + 1], d[o + 2]};
    }
    cwdh = next;
  }
  // character maps: a chain of ranges (first and last character, how, the next range): 0 direct (the first glyph,
  // then in order), 1 a table (a glyph per character, 0xFFFF none), 2 a list of (character, glyph) pairs
  for (int guard = 0; cmap != 0 && cmap + 16 <= d.size() && guard < 4096; guard++) {
    const uint32_t first = le32(d, cmap), last = le32(d, cmap + 4);
    const int how = le16(d, cmap + 8);
    const size_t next = le32(d, cmap + 12), at = cmap + 16;
    if (how == 0 && at + 2 <= d.size() && last >= first && last - first < 0x110000) {
      const int base = le16(d, at);
      for (uint32_t c = first; c <= last; c++) {
        f.glyphOf[c] = base + int(c - first);
      }
    } else if (how == 1 && last >= first && at + size_t(last - first + 1) * 2 <= d.size()) {
      for (uint32_t c = first; c <= last; c++) {
        const int g = le16(d, at + size_t(c - first) * 2);
        if (g != 0xFFFF) {
          f.glyphOf[c] = g;
        }
      }
    } else if (how == 2 && at + 4 <= d.size()) {
      const int n = le16(d, at);
      for (int i = 0; i < n && at + 4 + size_t(i) * 8 + 8 <= d.size(); i++) {
        f.glyphOf[le32(d, at + 4 + size_t(i) * 8)] = le16(d, at + 8 + size_t(i) * 8);
      }
    }
    cmap = next;
  }
  // kerning (optional): first characters (count, then character and where its list is, from the section's data),
  // each list a count then (second character, amount) pairs
  if (krng != 0 && krng + 4 <= d.size()) {
    const uint32_t n = le32(d, krng);
    for (uint32_t i = 0; i < n && krng + 4 + size_t(i) * 8 + 8 <= d.size(); i++) {
      const uint32_t first = le32(d, krng + 4 + size_t(i) * 8);
      const size_t list = krng + le32(d, krng + 8 + size_t(i) * 8);
      if (list + 4 > d.size()) {
        continue;
      }
      const uint32_t m = le32(d, list);
      for (uint32_t j = 0; j < m && list + 4 + size_t(j) * 8 + 8 <= d.size(); j++) {
        const uint32_t second = le32(d, list + 4 + size_t(j) * 8);
        f.kerning[{first, second}] = int16_t(le16(d, list + 8 + size_t(j) * 8));
      }
    }
  }
  f.bytes = std::move(bytes);
  // the sheets: one BNTX texture, a layer per sheet
  Bntx b;
  if (!sheetTexture(f, b, err)) {
    return false;
  }
  const Texture& t = b.textures[0];
  int bw, bh, bpb;
  if (!fmtBlock(t.format, bw, bh, bpb) || t.w != f.sheetW || t.h != f.sheetH || t.arrays < f.sheets) {
    err = "sheets not as the glyph table says";
    return false;
  }
  f.sheetStride = t.arrays > 0 ? t.dataSize / size_t(t.arrays) : 0;
  if (f.sheetStride < size_t((t.w + bw - 1) / bw) * size_t((t.h + bh - 1) / bh) * size_t(bpb)) {
    err = "sheets too small";
    return false;
  }
  return true;
}

bool fontHas(const Font& f, uint32_t ch) { return f.glyphOf.count(ch) != 0; }

bool drawLine(Font& f, const std::u32string& text, FontLine& out) {
  out = FontLine{};
  struct Placed {
    int glyph, x;
    FontGlyph w;
  };
  std::vector<Placed> placed;
  int pen = 0, minX = 0, maxX = 0;
  char32_t prev = 0;
  for (const char32_t c : text) {
    const auto it = f.glyphOf.find(uint32_t(c));
    if (it == f.glyphOf.end()) {
      return false;
    }
    if (prev != 0) {
      if (const auto k = f.kerning.find({uint32_t(prev), uint32_t(c)}); k != f.kerning.end()) {
        pen += k->second;
      }
    }
    const auto wi = f.widths.find(it->second);
    const FontGlyph w = wi != f.widths.end() ? wi->second : f.defaultWidth;
    placed.push_back(Placed{it->second, pen + w.left, w});
    minX = std::min(minX, pen + w.left);
    maxX = std::max({maxX, pen + w.left + int(w.width), pen + int(w.advance)});
    pen += w.advance;
    prev = c;
  }
  if (placed.empty() || maxX <= minX) {
    return false;
  }
  out.w = maxX - minX;
  out.h = f.cellH;
  out.ink.assign(size_t(out.w) * size_t(out.h), 0.f);
  out.cover.assign(out.ink.size(), 0.f);
  const int perSheet = f.perRow * f.rows;
  for (const Placed& p : placed) {
    const int sheet = p.glyph / perSheet, q = p.glyph % perSheet;
    if (!decodeSheet(f, sheet)) {
      return false;
    }
    const std::vector<uint8_t>& s = f.decoded[size_t(sheet)];
    const int cx = (q % f.perRow) * (f.cellW + 1) + 1, cy = (q / f.perRow) * (f.cellH + 1) + 1;
    const int gw = std::min(int(p.w.width), f.cellW);
    for (int y = 0; y < f.cellH && cy + y < f.sheetH; y++) {
      for (int x = 0; x < gw && cx + x < f.sheetW; x++) {
        const int ox = p.x - minX + x;
        if (ox < 0 || ox >= out.w) {
          continue;
        }
        const uint8_t* t = &s[(size_t(cy + y) * size_t(f.sheetW) + size_t(cx + x)) * 2];
        const float a = t[1] / 255.f, ink = t[0] / 255.f;
        const size_t o = size_t(y) * size_t(out.w) + size_t(ox);
        // a letter over the one before it (kerned letters overlap)
        out.ink[o] = ink * a + out.ink[o] * (1 - a);
        out.cover[o] = std::max(out.cover[o], a);
      }
    }
  }
  return true;
}

hd::Image colourLine(const FontLine& line, const hd::Image& fill, const uint8_t fillRgb[3], const hd::Image& edge,
                     const uint8_t edgeRgb[3], int thick) {
  hd::Image out;
  thick = std::max(0, thick);
  out.resize(line.w, line.h + thick);
  if (line.w <= 0 || line.h <= 0) {
    return out;
  }
  auto cover = [&](int x, int y) -> float {
    return x < 0 || y < 0 || x >= line.w || y >= line.h ? 0.f : line.cover[size_t(y) * size_t(line.w) + size_t(x)];
  };
  for (int y = 0; y < out.h; y++) {
    for (int x = 0; x < out.w; x++) {
      const float u = line.w > 1 ? float(x) / float(line.w - 1) : 0.f;
      const float v = float(std::min(y, line.h - 1)) / float(std::max(1, line.h - 1));
      float fc[3] = {float(fillRgb[0]), float(fillRgb[1]), float(fillRgb[2])};
      float ec[3] = {float(edgeRgb[0]), float(edgeRgb[1]), float(edgeRgb[2])};
      if (fill.w > 0 && fill.h > 0) {
        sampleBilinear(fill, u, v, fc);
      }
      if (edge.w > 0 && edge.h > 0) {
        sampleBilinear(edge, u, v, ec);
      }
      // the letters' side: the letter seen thick pixels further down, darker
      float side = 0;
      for (int k = 1; k <= thick; k++) {
        side = std::max(side, cover(x, y - k));
      }
      const float a = cover(x, y);
      const float ink = y < line.h ? line.ink[size_t(y) * size_t(line.w) + size_t(x)] : 0.f;
      float rgb[3];
      for (int c = 0; c < 3; c++) {
        const float letter = ec[c] + (fc[c] - ec[c]) * ink;
        const float sideC = ec[c] * 0.55f;
        // the letter over its side
        const float outA = a + side * (1 - a);
        rgb[c] = outA > 0 ? (letter * a + sideC * side * (1 - a)) / outA : 0.f;
      }
      const float outA = a + side * (1 - a);
      uint8_t* p = out.at(x, y);
      for (int c = 0; c < 3; c++) {
        p[c] = uint8_t(std::clamp(rgb[c] + 0.5f, 0.f, 255.f));
      }
      p[3] = uint8_t(std::clamp(outA * 255.f + 0.5f, 0.f, 255.f));
    }
  }
  return out;
}

std::u32string utf32(const char* s) {
  std::u32string out;
  const auto* p = reinterpret_cast<const unsigned char*>(s);
  while (p != nullptr && *p != 0) {
    uint32_t c = *p++;
    int more = 0;
    if (c >= 0xF0) {
      c &= 0x07;
      more = 3;
    } else if (c >= 0xE0) {
      c &= 0x0F;
      more = 2;
    } else if (c >= 0xC0) {
      c &= 0x1F;
      more = 1;
    }
    for (; more > 0 && (*p & 0xC0) == 0x80; more--) {
      c = c << 6 | (*p++ & 0x3F);
    }
    out.push_back(char32_t(c));
  }
  return out;
}

} // namespace rtex
