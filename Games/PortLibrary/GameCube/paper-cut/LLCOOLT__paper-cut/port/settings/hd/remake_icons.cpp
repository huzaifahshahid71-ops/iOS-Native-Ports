// Remake icons: the table, the fit and the set writer (remake_icons.h).
#include "remake_icons.h"
#include "remake_tex.h"
#include "remake_ui.h" // uiName: the tables' remake names are keys (port/remake_names.h)

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <unordered_map>

namespace rtex {

namespace {

namespace fs = std::filesystem;

const IconRow kTable[] = {
#include "remake_icons_table.inc"
};

uint16_t be16(const uint8_t* p) { return uint16_t(p[0] << 8 | p[1]); }

fs::path u8path(const std::string& s) { return fs::path(std::u8string(s.begin(), s.end())); }

bool writeFileAtomic(const std::string& path, const std::vector<uint8_t>& bytes) {
  const std::string tmp = path + ".tmp";
  {
    std::ofstream f(u8path(tmp), std::ios::binary | std::ios::trunc);
    if (!f) {
      return false;
    }
    f.write(reinterpret_cast<const char*>(bytes.data()), std::streamsize(bytes.size()));
    f.close(); // (on a full disk only the close fails: never renamed over the good file then)
    if (!f) {
      std::error_code rm;
      fs::remove(u8path(tmp), rm);
      return false;
    }
  }
  std::error_code ec;
  fs::rename(u8path(tmp), u8path(path), ec);
  return !ec;
}

struct Box {
  int x0 = 0, y0 = 0, x1 = 0, y1 = 0; // [x0, x1) x [y0, y1)
  int w() const { return x1 - x0; }
  int h() const { return y1 - y0; }
};
// the box of the texels with some alpha (the whole image if none)
Box subject(const hd::Image& img, int threshold) {
  Box b{img.w, img.h, 0, 0};
  for (int y = 0; y < img.h; y++) {
    for (int x = 0; x < img.w; x++) {
      if (img.at(x, y)[3] > threshold) {
        b.x0 = std::min(b.x0, x);
        b.y0 = std::min(b.y0, y);
        b.x1 = std::max(b.x1, x + 1);
        b.y1 = std::max(b.y1, y + 1);
      }
    }
  }
  if (b.x1 <= b.x0 || b.y1 <= b.y0) {
    return Box{0, 0, img.w, img.h};
  }
  return b;
}

// premultiplied bilinear sample of img at (x, y) in texel units (texel centres at +0.5), transparent outside
void sample(const hd::Image& img, float x, float y, float acc[4]) {
  x -= 0.5f;
  y -= 0.5f;
  const int x0 = int(std::floor(x)), y0 = int(std::floor(y));
  const float tx = x - float(x0), ty = y - float(y0);
  for (int k = 0; k < 4; k++) {
    const int xx = x0 + (k & 1), yy = y0 + (k >> 1);
    if (xx < 0 || yy < 0 || xx >= img.w || yy >= img.h) {
      continue;
    }
    const float w = ((k & 1) ? tx : 1.f - tx) * ((k >> 1) ? ty : 1.f - ty);
    const uint8_t* p = img.at(xx, yy);
    const float a = float(p[3]) / 255.f;
    acc[0] += w * float(p[0]) * a;
    acc[1] += w * float(p[1]) * a;
    acc[2] += w * float(p[2]) * a;
    acc[3] += w * float(p[3]);
  }
}

} // namespace

std::vector<std::pair<int, std::vector<int>>> iconUsers(const uint8_t* bin, size_t size, int tplCount) {
  std::vector<std::pair<int, std::vector<int>>> out;
  if (size < 2) {
    return out;
  }
  const int count = be16(bin);
  if (size_t(2 + count * 2) > size) {
    return out;
  }
  for (int id = 0; id < count; id++) {
    const size_t off = be16(bin + 2 + id * 2);
    if (off + 8 > size) {
      continue;
    }
    const int frames = be16(bin + off + 6);
    std::vector<int> tpls;
    for (int f = 0; f < frames && off + 8 + size_t(f) * 4 + 4 <= size; f++) {
      const int t = be16(bin + off + 8 + f * 4);
      if (t < tplCount && std::find(tpls.begin(), tpls.end(), t) == tpls.end()) {
        tpls.push_back(t);
      }
    }
    if (!tpls.empty()) {
      out.emplace_back(id, std::move(tpls));
    }
  }
  return out;
}

const IconRow* iconTable(int& count) {
  count = int(sizeof(kTable) / sizeof(kTable[0]));
  return kTable;
}

namespace {
// the remake's own icons for items whose picture others share (its item table: each item's icon); the item each
// shared picture's table row keeps is not here (key_gon_04, key_souko)
const ItemPickRow kPicks[] = {
    {"in_key_gon_03", "tex1_40x40_b7084e01e8137675_14", "#hc0f5702d4432f00f"},
    {"in_key_gon_05", "tex1_40x40_b7084e01e8137675_14", "#hc0f56e2d4432eca9"},
    {"in_key_gon_12", "tex1_40x40_b7084e01e8137675_14", "#hc0f8792d44353531"},
    {"in_key_arena", "tex1_40x40_06c414f2f1b6c6f9_14", "#h8fbcaee7682fbee7"},
    {"in_key_nanika", "tex1_40x40_06c414f2f1b6c6f9_14", "#h8fbcafe7682fc09a"},
    {"in_key_karon", "tex1_40x40_b96c56909dc6eb01_14", "#h9c6dde7668087c9c"},
    {"in_key_stg8_normal_1", "tex1_40x40_b96c56909dc6eb01_14", "#h9c66ed766802776b"},
    {"in_key_stg8_normal_2", "tex1_40x40_b96c56909dc6eb01_14", "#h9c66f3766802819d"},
};
} // namespace

const ItemPickRow* itemPicks(int& count) {
  count = int(sizeof(kPicks) / sizeof(kPicks[0]));
  return kPicks;
}

int iconScale(int w, int h) { return std::max(w, h) > 64 ? 2 : 4; }

hd::Image fitIcon(const hd::Image& game, const hd::Image& remake, int scale, bool stretch) {
  hd::Image out;
  out.resize(game.w * scale, game.h * scale);
  // (the boxes of the solid parts: the game's icons have a soft dark rim the remake's don't)
  const Box gb = subject(game, 128), rb = subject(remake, 128);
  const float tw = float(gb.w() * scale), th = float(gb.h() * scale);
  const float cx = (float(gb.x0) + float(gb.w()) * 0.5f) * float(scale);
  const float cy = (float(gb.y0) + float(gb.h()) * 0.5f) * float(scale);
  // the longest sides matched, kept inside the picture (stretch: each side to the box's)
  float f = std::max(tw, th) / float(std::max(rb.w(), rb.h()));
  f = std::min({f, float(out.w) / float(rb.w()), float(out.h) / float(rb.h())});
  const float fx = stretch ? tw / float(rb.w()) : f, fy = stretch ? th / float(rb.h()) : f;
  // centred on the game's subject, moved in where it would cross the picture's edge
  float ox = cx - float(rb.w()) * fx * 0.5f, oy = cy - float(rb.h()) * fy * 0.5f;
  ox = std::clamp(ox, 0.f, std::max(0.f, float(out.w) - float(rb.w()) * fx));
  oy = std::clamp(oy, 0.f, std::max(0.f, float(out.h) - float(rb.h()) * fy));
  // supersampled (the remake's art is usually larger than what is made: a box over the footprint)
  const int ss = std::clamp(int(std::ceil(1.f / std::min(fx, fy))) + 1, 2, 6);
  for (int y = 0; y < out.h; y++) {
    for (int x = 0; x < out.w; x++) {
      float acc[4] = {0, 0, 0, 0};
      for (int sy = 0; sy < ss; sy++) {
        for (int sx = 0; sx < ss; sx++) {
          const float px = float(x) + (float(sx) + 0.5f) / float(ss), py = float(y) + (float(sy) + 0.5f) / float(ss);
          sample(remake, float(rb.x0) + (px - ox) / fx, float(rb.y0) + (py - oy) / fy, acc);
        }
      }
      const float n = float(ss * ss);
      uint8_t* p = out.at(x, y);
      const float a = acc[3] / n;
      if (a < 0.5f) {
        p[0] = p[1] = p[2] = p[3] = 0;
        continue;
      }
      const float inv = 255.f / a;
      for (int c = 0; c < 3; c++) {
        p[c] = uint8_t(std::clamp(acc[c] / n * inv + 0.5f, 0.f, 255.f));
      }
      p[3] = uint8_t(std::clamp(a + 0.5f, 0.f, 255.f));
    }
  }
  return out;
}

const char* catFolder(int cat) {
  static const char* const kNames[kCatCount] = {"items", "hud", "battle"};
  return cat >= 0 && cat < kCatCount ? kNames[cat] : "items";
}

namespace {

// the remake's files' textures, each file read once and each texture decoded once
struct RemakeFiles {
  const RemakeReader& read;
  struct File {
    std::vector<uint8_t> bytes;
    std::vector<Bntx> sets;
  };
  std::unordered_map<std::string, File> files;
  std::unordered_map<std::string, hd::Image> images;

  // 0 decoded, 1 not in the remake's files, 2 failed
  // (path and name as the tables have them: keys, made the player's names here)
  int get(const std::string& committedPath, const std::string& committedName, hd::Image& out) {
    const std::string path = uiName(committedPath), name = uiName(committedName);
    const std::string id = path + "|" + name;
    if (const auto it = images.find(id); it != images.end()) {
      out = it->second;
      return 0;
    }
    auto f = files.find(path);
    if (f == files.end()) {
      File nf;
      if (read(path, nf.bytes)) {
        for (size_t o : findBntx(nf.bytes.data(), nf.bytes.size())) {
          Bntx b;
          std::string err;
          if (parseBntx(nf.bytes.data() + o, nf.bytes.size() - o, b, err)) {
            nf.sets.push_back(b);
          }
        }
      }
      f = files.emplace(path, std::move(nf)).first;
      // (the sets point into the bytes: moved with the vector's buffer, so still valid)
    }
    for (const Bntx& b : f->second.sets) {
      for (const Texture& t : b.textures) {
        if (t.name == name) {
          std::string err;
          if (!decodeTexture(b, t, out, err)) {
            return 2;
          }
          images.emplace(id, out);
          return 0;
        }
      }
    }
    return 1;
  }
};

// alpha-over: src over dst, both straight alpha
void over(hd::Image& dst, const hd::Image& src) {
  for (int y = 0; y < dst.h && y < src.h; y++) {
    for (int x = 0; x < dst.w && x < src.w; x++) {
      const uint8_t* s = src.at(x, y);
      uint8_t* d = dst.at(x, y);
      const int a = s[3];
      if (a == 0) {
        continue;
      }
      const int da = d[3] * (255 - a) / 255, oa = a + da;
      for (int c = 0; c < 3; c++) {
        d[c] = uint8_t((s[c] * a + d[c] * da) / std::max(1, oa));
      }
      d[3] = uint8_t(std::min(255, oa));
    }
  }
}

// the remake's HP faces are drawn in soft crayon (low contrast, bright): beside the game's own Mario face, and with
// the paper rim round them, they read washed out, almost white. Brought to the game's picture of the same partner:
// its brightness spread (x1..1.6) and colour strength (x1..1.8) taken from the game's, and the middle lowered by up to
// 40 levels toward the game's (never raised); judged on the solid texels only (alpha >= 128).
struct Tone {
  float y = 0, spread = 0, chroma = 0;
};
Tone toneOf(const hd::Image& img) {
  double sy = 0, syy = 0, sc = 0;
  int n = 0;
  for (int y = 0; y < img.h; y++) {
    for (int x = 0; x < img.w; x++) {
      const uint8_t* p = img.at(x, y);
      if (p[3] < 128) {
        continue;
      }
      const double l = 0.299 * p[0] + 0.587 * p[1] + 0.114 * p[2];
      const double r = p[0] - l, g = p[1] - l, b = p[2] - l;
      sy += l;
      syy += l * l;
      sc += std::sqrt(r * r + g * g + b * b);
      n++;
    }
  }
  Tone t;
  if (n > 0) {
    t.y = float(sy / n);
    t.spread = float(std::sqrt(std::max(0.0, syy / n - (sy / n) * (sy / n))));
    t.chroma = float(sc / n);
  }
  return t;
}
void toneLike(hd::Image& img, const hd::Image& game) {
  const Tone r = toneOf(img), g = toneOf(game);
  if (r.spread <= 1.f || r.chroma <= 1.f || g.spread <= 1.f) {
    return;
  }
  const float k = std::clamp(g.spread / r.spread, 1.f, 1.6f), s = std::clamp(g.chroma / r.chroma, 1.f, 1.8f);
  const float mid = r.y + std::clamp(g.y - r.y, -40.f, 0.f);
  for (int y = 0; y < img.h; y++) {
    for (int x = 0; x < img.w; x++) {
      uint8_t* p = img.at(x, y);
      if (p[3] == 0) {
        continue;
      }
      const float l = 0.299f * p[0] + 0.587f * p[1] + 0.114f * p[2], l2 = mid + (l - r.y) * k;
      for (int c = 0; c < 3; c++) {
        p[c] = uint8_t(std::clamp(l2 + (float(p[c]) - l) * s + 0.5f, 0.f, 255.f));
      }
    }
  }
}

// a paper cut-out rim round a picture made at scale (the game's HP faces have one; the remake's, drawn on its bar,
// don't, and read washed out over the field): the picture made smaller about its middle to leave room, a white rim
// 2 game px wide under it and a 1 px grey edge outside that
hd::Image withRim(const hd::Image& img, int scale) {
  const float rw = 2.f * float(scale), rg = 1.f * float(scale), R = rw + rg;
  const Box b = subject(img, 128);
  const float cx = (float(b.x0) + float(b.x1)) * 0.5f, cy = (float(b.y0) + float(b.y1)) * 0.5f;
  const float k = std::max(0.5f, 1.f - 2.f * R / float(std::max(b.w(), b.h())));
  hd::Image face;
  face.resize(img.w, img.h);
  for (int y = 0; y < img.h; y++) {
    for (int x = 0; x < img.w; x++) {
      float acc[4] = {0, 0, 0, 0};
      for (int s = 0; s < 4; s++) { // (2 x 2 samples)
        const float px = float(x) + 0.25f + 0.5f * float(s & 1), py = float(y) + 0.25f + 0.5f * float(s >> 1);
        sample(img, cx + (px - cx) / k, cy + (py - cy) / k, acc);
      }
      uint8_t* p = face.at(x, y);
      const float a = acc[3] / 4.f;
      if (a < 0.5f) {
        p[0] = p[1] = p[2] = p[3] = 0;
        continue;
      }
      for (int c = 0; c < 3; c++) {
        p[c] = uint8_t(std::clamp(acc[c] / 4.f * 255.f / a + 0.5f, 0.f, 255.f));
      }
      p[3] = uint8_t(std::clamp(a + 0.5f, 0.f, 255.f));
    }
  }
  // the rim: by each pixel's distance to the face's solid part
  hd::Image out;
  out.resize(img.w, img.h);
  const int Ri = int(std::ceil(R)) + 1;
  for (int y = 0; y < img.h; y++) {
    for (int x = 0; x < img.w; x++) {
      float d2 = R * R + 1.f;
      for (int dy = -Ri; dy <= Ri; dy++) {
        for (int dx = -Ri; dx <= Ri; dx++) {
          const int xx = x + dx, yy = y + dy;
          if (xx >= 0 && yy >= 0 && xx < img.w && yy < img.h && face.at(xx, yy)[3] >= 128) {
            d2 = std::min(d2, float(dx * dx + dy * dy));
          }
        }
      }
      const float d = std::sqrt(d2);
      uint8_t* o = out.at(x, y);
      const float a = std::clamp(R + 0.5f - d, 0.f, 1.f);
      const float g = std::clamp(d - rw + 0.5f, 0.f, 1.f); // (0 white .. 1 grey)
      for (int c = 0; c < 3; c++) {
        o[c] = uint8_t(std::clamp(246.f + (110.f - 246.f) * g + 0.5f, 0.f, 255.f));
      }
      o[3] = uint8_t(std::clamp(a * 255.f + 0.5f, 0.f, 255.f));
    }
  }
  over(out, face);
  return out;
}

// the remake's status icon in its bubble, where the game's picture is both: the bubble filling the game's subject
// box, the icon over the bubble's body (above its tail)
hd::Image fitComposite(const hd::Image& game, const hd::Image& bubble, const hd::Image& icon, int scale) {
  hd::Image out = fitIcon(game, bubble, scale, true);
  const Box b = subject(out, 128);
  const int inset = std::max(1, b.w() / 8);
  hd::Image room; // (a box to fit the icon into: the body, inset)
  room.resize(out.w, out.h);
  for (int y = b.y0 + inset; y < b.y0 + b.h() * 4 / 5 - inset / 2; y++) {
    for (int x = b.x0 + inset; x < b.x1 - inset; x++) {
      room.at(x, y)[3] = 255;
    }
  }
  over(out, fitIcon(room, icon, 1, false));
  return out;
}

} // namespace

IconSetResult makeIconSet(const std::vector<std::vector<uint8_t>>& discTpls, const RemakeReader& read,
                          const std::string& dir, bool dds, const std::function<bool(int, int)>& progress) {
  IconSetResult r;
  // the disc's pictures by texture-pack name
  struct Pic {
    const std::vector<uint8_t>* tpl;
    hd::TplImage t;
  };
  std::unordered_map<std::string, Pic> pics;
  for (const std::vector<uint8_t>& tpl : discTpls) {
    for (const hd::TplImage& t : hd::parseTpl(tpl.data(), tpl.size())) {
      const size_t bytes = hd::gxBaseSize(t.w, t.h, t.format);
      if (bytes == 0 || t.dataOffset + bytes > tpl.size()) {
        continue;
      }
      hd::Source s;
      s.w = t.w;
      s.h = t.h;
      s.format = t.format;
      s.hash = hd::hashTexels(tpl.data() + t.dataOffset, bytes);
      pics.emplace(hd::keyName(s), Pic{&tpl, t});
    }
  }
  if (pics.empty()) {
    r.error = "the disc's icons weren't read";
    return r;
  }
  std::error_code ec;
  for (int c = 0; c < kCatCount; c++) {
    fs::create_directories(u8path(dir + "/" + catFolder(c)), ec);
  }
  std::ofstream manifest(u8path(dir + "/manifest.txt"), std::ios::trunc);
  if (!manifest) {
    r.error = "the folder can't be written";
    return r;
  }
  RemakeFiles remake{read, {}, {}};
  int count = 0;
  const IconRow* rows = iconTable(count);
  for (int i = 0; i < count; i++) {
    const IconRow& row = rows[i];
    const std::string file = row.file != nullptr ? row.file : kIconFile;
    const auto pic = pics.find(row.key);
    hd::Image game, img, under;
    int got = 1;
    if (pic == pics.end()) {
      r.notOnDisc++;
    } else if ((got = remake.get(file, row.remake, img)) == 0 &&
               (row.under == nullptr || (got = remake.get(file, row.under, under)) == 0)) {
      const hd::TplImage& t = pic->second.t;
      const std::vector<uint8_t>& tpl = *pic->second.tpl;
      std::vector<uint8_t> out;
      if (hd::decodeGx(tpl.data() + t.dataOffset, hd::gxBaseSize(t.w, t.h, t.format), t.w, t.h, t.format, game)) {
        const int scale = iconScale(t.w, t.h);
        hd::Image fit = row.under != nullptr ? fitComposite(game, under, img, scale)
                                             : fitIcon(game, img, scale, row.stretch != 0);
        if (row.rim != 0) {
          toneLike(fit, game);
          fit = withRim(fit, scale);
        }
        out = dds ? hd::encodeDdsBc7(fit) : std::vector<uint8_t>{};
        if (out.empty()) { // (a side not a multiple of 4: PNG)
          out = hd::encodePng(fit);
        }
      }
      const bool isDds = out.size() > 4 && out[0] == 'D' && out[1] == 'D' && out[2] == 'S';
      const std::string path = dir + "/" + catFolder(row.cat) + "/" + row.key + (isDds ? ".dds" : ".png");
      if (!out.empty() && writeFileAtomic(path, out)) {
        manifest << row.key << " done " << row.remake << '\n';
        r.made++;
      } else {
        manifest << row.key << " fail " << row.remake << '\n';
        r.failed++;
      }
    } else if (got == 1) {
      manifest << row.key << " missing " << row.remake << '\n';
      r.missing++;
    } else {
      manifest << row.key << " fail " << row.remake << '\n';
      r.failed++;
    }
    if (progress && !progress(i + 1, count)) {
      r.error = "stopped";
      break;
    }
  }
  // the per-item picks (itemPicks): PNG, as the game draws them itself (portRemakeIconPickTex), fitted like their row
  int picks = 0;
  const ItemPickRow* pickRows = itemPicks(picks);
  fs::create_directories(u8path(dir + "/picks"), ec);
  for (int i = 0; i < picks && r.error.empty(); i++) {
    const ItemPickRow& row = pickRows[i];
    const auto pic = pics.find(row.key);
    hd::Image game, img;
    int got = 1;
    std::vector<uint8_t> out;
    if (pic != pics.end() && (got = remake.get(kIconFile, row.remake, img)) == 0) {
      const hd::TplImage& t = pic->second.t;
      const std::vector<uint8_t>& tpl = *pic->second.tpl;
      if (hd::decodeGx(tpl.data() + t.dataOffset, hd::gxBaseSize(t.w, t.h, t.format), t.w, t.h, t.format, game)) {
        out = hd::encodePng(fitIcon(game, img, iconScale(t.w, t.h), false));
      }
    }
    const std::string name = "pick" + std::to_string(i);
    if (!out.empty() && writeFileAtomic(dir + "/picks/" + std::to_string(i) + ".png", out)) {
      manifest << name << " done " << row.remake << '\n';
      r.made++;
    } else if (pic == pics.end()) {
      r.notOnDisc++;
    } else if (got == 1) {
      manifest << name << " missing " << row.remake << '\n';
      r.missing++;
    } else {
      manifest << name << " fail " << row.remake << '\n';
      r.failed++;
    }
  }
  manifest.flush();
  return r;
}

namespace {
const TattleRow kTattle[] = {
#include "remake_tattle_table.inc"
};
} // namespace

const TattleRow* tattleTable(int& count) {
  count = int(sizeof(kTattle) / sizeof(kTattle[0]));
  return kTattle;
}

IconSetResult makeTattleSet(const RemakeReader& read, const std::string& dir,
                            const std::function<bool(int, int)>& progress) {
  IconSetResult r;
  std::vector<uint8_t> bytes;
  Bntx bntx;
  std::string err;
  if (!read(kTattleFile, bytes)) {
    r.error = "the remake's Tattle pictures weren't read";
    return r;
  }
  const auto offs = findBntx(bytes.data(), bytes.size());
  if (offs.empty() || !parseBntx(bytes.data() + offs[0], bytes.size() - offs[0], bntx, err)) {
    r.error = err.empty() ? "no pictures" : err;
    return r;
  }
  std::error_code ec;
  fs::create_directories(u8path(dir), ec);
  std::ofstream manifest(u8path(dir + "/manifest.txt"), std::ios::trunc);
  if (!manifest) {
    r.error = "the folder can't be written";
    return r;
  }
  int count = 0;
  const TattleRow* rows = tattleTable(count);
  std::unordered_map<int, std::vector<uint8_t>> made; // a picture's file (one picture serves several kinds)
  for (int i = 0; i < count; i++) {
    const TattleRow& row = rows[i];
    auto m = made.find(row.picture);
    if (m == made.end()) {
      std::vector<uint8_t> file;
      const std::string name = std::to_string(row.picture);
      for (const Texture& t : bntx.textures) {
        hd::Image img;
        if (t.name != name || !decodeTexture(bntx, t, img, err)) {
          continue;
        }
        // cropped to the enemy (a margin kept), at most kTattleSide a side
        Box b = subject(img, 8);
        const int pad = std::max(2, std::max(b.w(), b.h()) / 64);
        b.x0 = std::max(0, b.x0 - pad);
        b.y0 = std::max(0, b.y0 - pad);
        b.x1 = std::min(img.w, b.x1 + pad);
        b.y1 = std::min(img.h, b.y1 + pad);
        hd::Image c = hd::crop(img, b.x0, b.y0, b.w(), b.h());
        const int side = std::max(c.w, c.h);
        if (side > kTattleSide) {
          hd::Image frame; // (fitIcon's supersampled resize: stretched into a full frame of the new size)
          frame.resize(std::max(4, c.w * kTattleSide / side), std::max(4, c.h * kTattleSide / side));
          std::fill(frame.px.begin(), frame.px.end(), uint8_t(255));
          c = fitIcon(frame, c, 1, true);
        }
        file = hd::encodePng(c);
        break;
      }
      m = made.emplace(row.picture, std::move(file)).first;
    }
    if (m->second.empty()) {
      manifest << row.kind << " missing " << row.picture << '\n';
      r.missing++;
    } else if (writeFileAtomic(dir + "/" + std::to_string(row.kind) + ".png", m->second)) {
      manifest << row.kind << " done " << row.picture << '\n';
      r.made++;
    } else {
      manifest << row.kind << " fail " << row.picture << '\n';
      r.failed++;
    }
    if (progress && !progress(i + 1, count)) {
      r.error = "stopped";
      break;
    }
  }
  manifest.flush();
  return r;
}

} // namespace rtex
