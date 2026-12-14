// Remake menus and windows: the recipes, the table and the set writer (remake_ui.h).
#include "remake_ui.h"
#include "remake_font.h"
#include "remake_guard_mark.h"
#include "remake_tex.h"

#include "port/remake_names.h" // the tables' remake names are keys: uiName at each use

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

namespace rtex {

namespace {

namespace fs = std::filesystem;

const UiRow kTable[] = {
#include "remake_ui_table.inc"
};

// the lettering's styles (UiWordStyleId order): font, colours' file, face, outline, side, picture behind, margin
const UiWordStyle kWordStyles[kWsCount] = {
    // the status bar's digits: the game's own white and dark, flat like the game's
    {"font/MARIO-Outline.bffnt.zst", nullptr, "=light", "=dark", 0, nullptr, 0},
    // the ratings, in the remake's ramps for each (Nice blue, Good green, Great orange, Wonderful red, Excellent gold)
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h75df973e2572d01b.bfres.zst", "#haba66ddc6851cbce.1", "#h4326143988066b0d.1", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h75df973e2572d01b.bfres.zst", "#haba66ddc6851cbce.2", "#h4326143988066b0d.2", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h75df973e2572d01b.bfres.zst", "#haba66ddc6851cbce.3", "#h4326143988066b0d.3", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h75df973e2572d01b.bfres.zst", "#haba66ddc6851cbce.4", "#h4326143988066b0d.4", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h75df973e2572d01b.bfres.zst", "#haba66ddc6851cbce.5", "#h4326143988066b0d.5", 6, nullptr, 0},
    // Lucky: the remake's ramp, the game's dark outline
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#hda2e6d6b974aec08.bfres.zst", "#h05ec8a56d49dc5b5", "=dark", 6, nullptr, 0},
    // Danger! and Peril!: white words outlined in their sign's own colour, darkened
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h4c3c109356706e9a.bfres.zst", "#ffffff", "=back", 4, "#h7055e8d5a7f773ca", 12},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h4c3c109356706e9a.bfres.zst", "#ffffff", "=back", 4, "#h7055e4d5a7f76cfe", 20},
    // Press Start: the remake's title ramp, the game's dark outline
    {"font/MARIO-Outline.bffnt.zst", "ui/demo/#h530995c441a7f79c.bfres.zst", "TxtColor_Start", "=dark", 0, nullptr, 0},
    // the level-up stat letters: the remake's HP pink, FP orange and BP green, the game's dark outline
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#hd9ed391e0e2450f1.bfres.zst", "#hed531191949fc6a1", "=dark", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#hd9ed391e0e2450f1.bfres.zst", "#hed4c4591949a004f", "=dark", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#hd9ed391e0e2450f1.bfres.zst", "#hed3e0d91948d63cb", "=dark", 6, nullptr, 0},
    // LEVEL UP!: the remake's gold and its own edge
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h6104ace1f05c4d27.bfres.zst", "#hf6c163bdc0fbfd24", "#h139cc330943cc398", 6, nullptr, 0},
    // the Star Points won: the remake's green
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/Result_Layout.bfres.zst", "#h558b496de864b1ac", "=dark", 6, nullptr, 0},
    // Stylish: the remake's pink
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h69d2a55254e4904e.bfres.zst", "#h604de662ad8f9f6b", "=dark", 6, nullptr, 0},
    // BINGO!: the remake's slot ramp and outline
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#he8a911dbd44909ec.bfres.zst", "#haf4052fc6ec56143", "#hfc3ebdae5ac78b96", 6, nullptr, 0},
    // END OF CHAPTER: white face, black edge, as the game's (its draw lays the rainbow on the face, the remake's
    // rainbow with the remake set: effect.tpl's niji row in the table)
    {"font/MARIO-Outline.bffnt.zst", nullptr, "#ffffff", "#000000", 0, nullptr, 0},
    // the Parlor's countdown and calls: the remake's ramps for each
    {"font/MARIO-Outline.bffnt.zst", "ui/shop/#h4333c21adba054a7.bfres.zst", "#h4333c21adba054a7.3", "=dark", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/shop/#h4333c21adba054a7.bfres.zst", "#h4333c21adba054a7.2", "=dark", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/shop/#h4333c21adba054a7.bfres.zst", "#h4333c21adba054a7.1", "=dark", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/shop/#h4333c21adba054a7.bfres.zst", "#h826495083d92daf4", "=dark", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/shop/#h4333c21adba054a7.bfres.zst", "#hecb8245b15645d37", "=dark", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/shop/#h4333c21adba054a7.bfres.zst", "#h00de44b51214a84f", "=dark", 6, nullptr, 0},
    // a drop shadow's mask: the letters' whole shape (with the side the coloured ones have), white
    {"font/MARIO-Outline.bffnt.zst", nullptr, "#ffffff", "#ffffff", 6, nullptr, 0},
    // a guard's rating (Nice's letters) in the remake's guard green, a Superguard's (Great's) in its purple, the
    // game's dark outline (the guard ratings' file has no edge ramps)
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h161f6f7353c6afb4.bfres.zst", "#h7ae10bb5907badc7.1", "=dark", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h161f6f7353c6afb4.bfres.zst", "#h7ae10bb5907badc7.2", "=dark", 6, nullptr, 0},
    // own words (no game piece to take a dark from: Paper Cut's dark brown edge): BOSS BONUS in the remake's gold
    // ramp; Clock Out's labels in the remake's bands for each (Party pink, Enemy purple, Audience blue), edged white
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/Result_Layout.bfres.zst", "#h7dda6515da53e3b5", "#3a2208", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h8e40ff9e143816fe.bfres.zst", "#hf3d60b06a4747e63", "#ffffff", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h8e40ff9e143816fe.bfres.zst", "#h72ef45b5a28e3fef", "#ffffff", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", "ui/battle/#h8e40ff9e143816fe.bfres.zst", "#hab6c078f2721b967", "#ffffff", 6, nullptr, 0},
    // the boss bonus title's shadow (its shadow pane's material has no colour of its own): the same letters
    // and side, black (drawn half see-through under the title)
    {"font/MARIO-Outline.bffnt.zst", nullptr, "#000000", "#000000", 6, nullptr, 0},
    // the heart block's price (its price pane's material is plain white): white digits with Paper Cut's own deep teal
    // edge, so they read on the balloon's teal
    {"font/MARIO-Outline.bffnt.zst", nullptr, "#ffffff", "#1d5866", 6, nullptr, 0},
    // the shops' digits (Info_Shop Mt_Txt_Num, 0.965 grey-white; the edge is its shadow material's 0.18 grey, which is
    // also drawn as the drop shadow) and the points plate's title (its title material plain white, the same edge)
    {"font/MARIO-Outline.bffnt.zst", nullptr, "#f6f6f6", "#2e2e2e", 6, nullptr, 0},
    {"font/MARIO-Outline.bffnt.zst", nullptr, "#ffffff", "#2e2e2e", 6, nullptr, 0},
    // the title's credit line (its pane plain white), flat, with the shops' grey edge so it reads on the sky
    {"font/MARIO-Outline.bffnt.zst", nullptr, "#ffffff", "#2e2e2e", 0, nullptr, 0},
};
const UiWord kWords[] = {
#include "remake_ui_words.inc"
};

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
  float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
};
// the solid parts' box (alpha above half)
Box subject(const hd::Image& img) {
  int x0 = img.w, y0 = img.h, x1 = 0, y1 = 0;
  for (int y = 0; y < img.h; y++) {
    for (int x = 0; x < img.w; x++) {
      if (img.at(x, y)[3] >= 128) {
        x0 = std::min(x0, x);
        y0 = std::min(y0, y);
        x1 = std::max(x1, x + 1);
        y1 = std::max(y1, y + 1);
      }
    }
  }
  if (x1 <= x0 || y1 <= y0) {
    return Box{0, 0, float(img.w), float(img.h)};
  }
  return Box{float(x0), float(y0), float(x1), float(y1)};
}

// one axis of a warp: the made picture's coordinate to the remake's, linear between knots (and past the ends)
struct Axis {
  std::vector<std::pair<float, float>> k; // (made, remake), made increasing
  float map(float d) const {
    size_t i = 1;
    while (i + 1 < k.size() && d > k[i].first) {
      i++;
    }
    const auto& a = k[i - 1];
    const auto& b = k[i];
    const float span = b.first - a.first;
    return span <= 1e-6f ? b.second : a.second + (d - a.first) * (b.second - a.second) / span;
  }
  float stretch() const { // the largest remake-per-made ratio (how much is shrunk)
    float m = 1.f;
    for (size_t i = 1; i < k.size(); i++) {
      const float span = k[i].first - k[i - 1].first;
      if (span > 1e-6f) {
        m = std::max(m, std::fabs(k[i].second - k[i - 1].second) / span);
      }
    }
    return m;
  }
};
Axis linear(float d0, float d1, float s0, float s1) { return Axis{{{d0, s0}, {d1, s1}}}; }
// rounded ends kept: cap (made units) at each end maps to srcCap of the remake's, the middle stretched
Axis sliced(float d0, float d1, float s0, float s1, float cap, float srcCap) {
  cap = std::min(cap, (d1 - d0) * 0.5f);
  srcCap = std::min(srcCap, (s1 - s0) * 0.5f);
  return Axis{{{d0, s0}, {d0 + cap, s0 + srcCap}, {d1 - cap, s1 - srcCap}, {d1, s1}}};
}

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

// the made picture (w x h), each pixel supersampled over its footprint in the remake's
hd::Image warp(const hd::Image& src, int w, int h, const Axis& ax, const Axis& ay) {
  hd::Image out;
  out.resize(w, h);
  const int ssx = std::clamp(int(std::ceil(ax.stretch())) + 1, 2, 6);
  const int ssy = std::clamp(int(std::ceil(ay.stretch())) + 1, 2, 6);
  std::vector<float> sx(size_t(w) * size_t(ssx)), sy(size_t(h) * size_t(ssy));
  for (int x = 0; x < w; x++) {
    for (int s = 0; s < ssx; s++) {
      sx[size_t(x * ssx + s)] = ax.map(float(x) + (float(s) + 0.5f) / float(ssx));
    }
  }
  for (int y = 0; y < h; y++) {
    for (int s = 0; s < ssy; s++) {
      sy[size_t(y * ssy + s)] = ay.map(float(y) + (float(s) + 0.5f) / float(ssy));
    }
  }
  const float n = float(ssx * ssy);
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      float acc[4] = {0, 0, 0, 0};
      for (int j = 0; j < ssy; j++) {
        for (int i = 0; i < ssx; i++) {
          sample(src, sx[size_t(x * ssx + i)], sy[size_t(y * ssy + j)], acc);
        }
      }
      uint8_t* p = out.at(x, y);
      const float a = acc[3] / n;
      if (a < 1.f) {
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

// a running box filter along rows (horizontal) or columns of a float plane
void boxPass(std::vector<float>& v, int w, int h, int r, bool horizontal, bool minimum) {
  std::vector<float> out(v.size());
  const int n = horizontal ? w : h, lines = horizontal ? h : w;
  for (int l = 0; l < lines; l++) {
    auto at = [&](int i) -> float& {
      return horizontal ? v[size_t(l) * size_t(w) + size_t(i)] : v[size_t(i) * size_t(w) + size_t(l)];
    };
    auto put = [&](int i) -> float& {
      return horizontal ? out[size_t(l) * size_t(w) + size_t(i)] : out[size_t(i) * size_t(w) + size_t(l)];
    };
    if (minimum) { // (a min filter; radius small enough for the plain loop)
      for (int i = 0; i < n; i++) {
        float m = 1.f;
        for (int j = std::max(0, i - r); j <= std::min(n - 1, i + r) && m > 0.f; j++) {
          m = std::min(m, at(j));
        }
        if (i - r < 0 || i + r >= n) {
          m = 0.f; // (past the picture counts as outside)
        }
        put(i) = m;
      }
    } else {
      double sum = 0;
      for (int j = -r; j <= r; j++) {
        sum += at(std::clamp(j, 0, n - 1));
      }
      for (int i = 0; i < n; i++) {
        put(i) = float(sum / double(2 * r + 1));
        sum += at(std::clamp(i + r + 1, 0, n - 1)) - at(std::clamp(i - r, 0, n - 1));
      }
    }
  }
  v.swap(out);
}

hd::Image scaledGame(const hd::Image& game, int scale) {
  hd::Image out;
  out.resize(game.w * scale, game.h * scale);
  return out;
}

} // namespace

std::string uiName(const char* s) {
  if (s == nullptr) {
    return {};
  }
  if (!rtNameHasKey(s)) {
    return s;
  }
  // (each key kept once, so rtNameOf, which keeps its answers by address, is asked with a lasting string)
  static std::mutex lock;
  static std::unordered_set<std::string> keys;
  auto isKey = [](const char* p) {
    if (p[0] != '#' || p[1] != 'h') {
      return false;
    }
    for (int i = 2; i < 18; i++) {
      if (!((p[i] >= '0' && p[i] <= '9') || (p[i] >= 'a' && p[i] <= 'f'))) {
        return false;
      }
    }
    return true;
  };
  std::string out;
  for (size_t i = 0; s[i] != '\0';) {
    if (isKey(s + i)) {
      const char* key;
      {
        std::lock_guard<std::mutex> hold(lock);
        key = keys.emplace(s + i, size_t(18)).first->c_str();
      }
      out += rtNameOf(key);
      i += 18;
    } else {
      out += s[i++];
    }
  }
  return out;
}

const UiRow* uiTable(int& count) {
  count = int(sizeof(kTable) / sizeof(kTable[0]));
  return kTable;
}

const UiWordStyle& uiWordStyle(int style) { return kWordStyles[std::clamp(style, 0, kWsCount - 1)]; }

const UiWord* uiWords(int& count) {
  count = int(sizeof(kWords) / sizeof(kWords[0]));
  return kWords;
}

std::vector<std::string> uiDiscFiles() {
  std::vector<std::string> out;
  for (const UiRow& r : kTable) {
    if (std::find(out.begin(), out.end(), r.disc) == out.end()) {
      out.emplace_back(r.disc);
    }
  }
  for (const UiWord& w : kWords) {
    if (std::find(out.begin(), out.end(), w.disc) == out.end()) {
      out.emplace_back(w.disc);
    }
  }
  return out;
}

void meanColour(const hd::Image& img, uint8_t rgb[3]) {
  double acc[4] = {0, 0, 0, 0};
  for (int y = 0; y < img.h; y++) {
    for (int x = 0; x < img.w; x++) {
      const uint8_t* p = img.at(x, y);
      const double a = p[3] >= 128 ? double(p[3]) : 0.0;
      acc[0] += p[0] * a;
      acc[1] += p[1] * a;
      acc[2] += p[2] * a;
      acc[3] += a;
    }
  }
  for (int c = 0; c < 3; c++) {
    rgb[c] = acc[3] > 0 ? uint8_t(std::clamp(acc[c] / acc[3] + 0.5, 0.0, 255.0)) : 0;
  }
}

// the average colour well inside the picture's shape (its outline left out): what flattenInside evens a balloon to
void insideColour(const hd::Image& img, uint8_t rgb[3]) {
  const int w = img.w, h = img.h;
  std::vector<float> m(size_t(w) * size_t(h));
  for (int i = 0; i < w * h; i++) {
    m[size_t(i)] = img.px[size_t(i) * 4 + 3] >= 250 ? 1.f : 0.f;
  }
  const int radius = std::max(4, std::min(w, h) / 16);
  boxPass(m, w, h, radius, true, true);
  boxPass(m, w, h, radius, false, true);
  double acc[3] = {0, 0, 0}, n = 0;
  for (int i = 0; i < w * h; i++) {
    if (m[size_t(i)] > 0.5f) {
      for (int c = 0; c < 3; c++) {
        acc[c] += img.px[size_t(i) * 4 + size_t(c)];
      }
      n++;
    }
  }
  if (n == 0) {
    meanColour(img, rgb);
    return;
  }
  for (int c = 0; c < 3; c++) {
    rgb[c] = uint8_t(std::clamp(acc[c] / n + 0.5, 0.0, 255.0));
  }
}

void fillShape(hd::Image& img, const uint8_t rgb[3]) {
  for (size_t i = 0; i < img.px.size(); i += 4) {
    std::memcpy(&img.px[i], rgb, 3);
  }
}

void flattenInside(hd::Image& img, int radius) {
  const int w = img.w, h = img.h;
  std::vector<float> m(size_t(w) * size_t(h));
  for (int i = 0; i < w * h; i++) {
    m[size_t(i)] = img.px[size_t(i) * 4 + 3] >= 250 ? 1.f : 0.f;
  }
  boxPass(m, w, h, radius, true, true);
  boxPass(m, w, h, radius, false, true);
  double acc[3] = {0, 0, 0}, n = 0;
  for (int i = 0; i < w * h; i++) {
    if (m[size_t(i)] > 0.5f) {
      for (int c = 0; c < 3; c++) {
        acc[c] += img.px[size_t(i) * 4 + size_t(c)];
      }
      n++;
    }
  }
  if (n == 0) {
    return;
  }
  const int r2 = std::max(1, radius / 2);
  boxPass(m, w, h, r2, true, false);
  boxPass(m, w, h, r2, false, false);
  for (int i = 0; i < w * h; i++) {
    const float t = std::clamp(m[size_t(i)], 0.f, 1.f);
    for (int c = 0; c < 3; c++) {
      uint8_t& p = img.px[size_t(i) * 4 + size_t(c)];
      p = uint8_t(std::clamp(float(p) + (float(acc[c] / n) - float(p)) * t + 0.5f, 0.f, 255.f));
    }
  }
}

hd::Image fitStretch(const hd::Image& game, const hd::Image& remake, int scale) {
  const Box g = subject(game), r = subject(remake);
  const float s = float(scale);
  return warp(remake, game.w * scale, game.h * scale, linear(g.x0 * s, g.x1 * s, r.x0, r.x1),
              linear(g.y0 * s, g.y1 * s, r.y0, r.y1));
}

hd::Image fitWide(const hd::Image& game, const hd::Image& remake, int scale, int wide) {
  const Box g = subject(game), r = subject(remake);
  const float sx = float(scale * wide), sy = float(scale);
  return warp(remake, game.w * scale * wide, game.h * scale, linear(g.x0 * sx, g.x1 * sx, r.x0, r.x1),
              linear(g.y0 * sy, g.y1 * sy, r.y0, r.y1));
}

hd::Image fitPill(const hd::Image& game, const hd::Image& remake, int scale) {
  const Box g = subject(game), r = subject(remake);
  const float s = float(scale);
  const float k = (g.y1 - g.y0) * s / (r.y1 - r.y0); // made per remake, kept the same across so the ends stay round
  const float srcCap = (r.y1 - r.y0) * 0.5f;
  return warp(remake, game.w * scale, game.h * scale, sliced(g.x0 * s, g.x1 * s, r.x0, r.x1, srcCap * k, srcCap),
              linear(g.y0 * s, g.y1 * s, r.y0, r.y1));
}

hd::Image fitNine(const hd::Image& game, const hd::Image& remake, int scale) {
  // the game draws the picture's thirds: its corners into each corner (the frame's curve), the middle stretched
  const Box g = subject(game), r = subject(remake);
  const float s = float(scale), third = float(game.w) * s / 3.f;
  const float srcCap = std::min(r.x1 - r.x0, r.y1 - r.y0) * 0.22f; // (the remake frame's corner and rim)
  hd::Image out = warp(remake, game.w * scale, game.h * scale,
                       sliced(g.x0 * s, g.x1 * s, r.x0, r.x1, third - g.x0 * s, srcCap),
                       sliced(g.y0 * s, g.y1 * s, r.y0, r.y1, third - g.y0 * s, srcCap));
  flattenInside(out, std::max(2, int(third * 0.4f)));
  return out;
}

void paintOut(hd::Image& img, const int box[4]) {
  const int x0 = std::clamp(box[0], 0, img.w), x1 = std::clamp(box[2], 0, img.w);
  const int y0 = std::clamp(box[1], 0, img.h), y1 = std::clamp(box[3], 0, img.h);
  if (x1 <= x0 || y1 <= y0) {
    return;
  }
  for (int y = y0; y < y1; y++) {
    // the paint either side (a side outside the picture or the outline: the other side's alone)
    const uint8_t* l = x0 > 0 && img.at(x0 - 1, y)[3] >= 200 ? img.at(x0 - 1, y) : nullptr;
    const uint8_t* r = x1 < img.w && img.at(x1, y)[3] >= 200 ? img.at(x1, y) : nullptr;
    if (l == nullptr && r == nullptr) {
      continue;
    }
    uint8_t lc[3], rc[3];
    std::memcpy(lc, l != nullptr ? l : r, 3);
    std::memcpy(rc, r != nullptr ? r : l, 3);
    for (int x = x0; x < x1; x++) {
      const float t = float(x - x0 + 1) / float(x1 - x0 + 1);
      uint8_t* p = img.at(x, y);
      for (int c = 0; c < 3; c++) {
        p[c] = uint8_t(std::clamp(float(lc[c]) + (float(rc[c]) - float(lc[c])) * t + 0.5f, 0.f, 255.f));
      }
    }
  }
}

void recolour(hd::Image& img, const uint8_t rgb[3]) {
  uint8_t mean[3];
  meanColour(img, mean);
  for (size_t i = 0; i < img.px.size(); i += 4) {
    for (int c = 0; c < 3; c++) {
      const float k = mean[c] > 0 ? float(rgb[c]) / float(mean[c]) : 1.f;
      img.px[i + size_t(c)] = uint8_t(std::clamp(float(img.px[i + size_t(c)]) * k + 0.5f, 0.f, 255.f));
    }
  }
}

hd::Image fitPlate(const hd::Image& game, const hd::Image& remake, int scale) {
  // (the same as a stretch: the remake's outline onto the game piece's; a plate's words are drawn over it)
  return fitStretch(game, remake, scale);
}

hd::Image fitMask(const hd::Image& game, const hd::Image& remake, int scale) {
  // the whole piece: the label drawn through it is fitted whole too (its pictures are opaque to the edges)
  const Box r = subject(remake);
  const float s = float(scale);
  hd::Image out = warp(remake, game.w * scale, game.h * scale, linear(0.f, float(game.w) * s, r.x0, r.x1),
                       linear(0.f, float(game.h) * s, r.y0, r.y1));
  for (size_t i = 0; i < out.px.size(); i += 4) {
    // white at the shape's alpha; the colour channels too, for a draw that takes the mask's intensity
    const uint8_t a = out.px[i + 3];
    out.px[i] = out.px[i + 1] = out.px[i + 2] = a;
  }
  return out;
}

hd::Image fitChannel(const hd::Image& game, const hd::Image& remake, int channel, int scale) {
  // both shapes as alpha (the dark part), so the outline fit (subject) finds the shape, not the white round it
  hd::Image g = game, r;
  for (size_t i = 0; i < g.px.size(); i += 4) {
    g.px[i + 3] = uint8_t(255 - g.px[i]); // (an I4 piece decodes to its intensity in every channel)
  }
  const int c = std::clamp(channel, 0, 3);
  r.resize(remake.w, remake.h);
  for (size_t i = 0; i < r.px.size(); i += 4) {
    r.px[i] = r.px[i + 1] = r.px[i + 2] = 255;
    r.px[i + 3] = uint8_t(255 - remake.px[i + size_t(c)]);
  }
  hd::Image out = fitStretch(g, r, scale);
  for (size_t i = 0; i < out.px.size(); i += 4) {
    const uint8_t v = uint8_t(255 - out.px[i + 3]);
    out.px[i] = out.px[i + 1] = out.px[i + 2] = out.px[i + 3] = v;
  }
  return out;
}

hd::Image cutRows(const hd::Image& img, int y0, int y1) {
  y0 = std::clamp(y0, 0, img.h);
  y1 = std::clamp(y1, y0, img.h);
  hd::Image out;
  out.resize(img.w, img.h - (y1 - y0));
  const size_t row = size_t(img.w) * 4;
  for (int y = 0, o = 0; y < img.h; y++) {
    if (y >= y0 && y < y1) {
      continue;
    }
    std::memcpy(out.at(0, o++), img.at(0, y), row);
  }
  return out;
}

void fillHoles(hd::Image& img, const hd::Image& back) {
  // the see-through parts not reached from the picture's edge: a window's insides
  const int w = img.w, h = img.h;
  std::vector<uint8_t> outside(size_t(w) * size_t(h), 0);
  std::vector<int> stack;
  auto push = [&](int x, int y) {
    const size_t i = size_t(y) * size_t(w) + size_t(x);
    if (!outside[i] && img.at(x, y)[3] < 128) {
      outside[i] = 1;
      stack.push_back(int(i));
    }
  };
  for (int x = 0; x < w; x++) {
    push(x, 0);
    push(x, h - 1);
  }
  for (int y = 0; y < h; y++) {
    push(0, y);
    push(w - 1, y);
  }
  while (!stack.empty()) {
    const int i = stack.back();
    stack.pop_back();
    const int x = i % w, y = i / w;
    if (x > 0) push(x - 1, y);
    if (x + 1 < w) push(x + 1, y);
    if (y > 0) push(x, y - 1);
    if (y + 1 < h) push(x, y + 1);
  }
  int x0 = w, y0 = h, x1 = 0, y1 = 0;
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      if (!outside[size_t(y) * size_t(w) + size_t(x)] && img.at(x, y)[3] < 128) {
        x0 = std::min(x0, x);
        y0 = std::min(y0, y);
        x1 = std::max(x1, x + 1);
        y1 = std::max(y1, y + 1);
      }
    }
  }
  if (x1 <= x0 || y1 <= y0 || back.w <= 0 || back.h <= 0) {
    return;
  }
  // back (its outline) stretched over the holes' box (a little past it, under the frame's inner edge), the
  // picture over it
  x0 = std::max(0, x0 - 4);
  y0 = std::max(0, y0 - 4);
  x1 = std::min(w, x1 + 4);
  y1 = std::min(h, y1 + 4);
  const Box r = subject(back);
  const hd::Image b = warp(back, x1 - x0, y1 - y0, linear(0.f, float(x1 - x0), r.x0, r.x1),
                           linear(0.f, float(y1 - y0), r.y0, r.y1));
  for (int y = y0; y < y1; y++) {
    for (int x = x0; x < x1; x++) {
      if (outside[size_t(y) * size_t(w) + size_t(x)]) {
        continue;
      }
      uint8_t* p = img.at(x, y);
      const uint8_t* q = b.at(x - x0, y - y0);
      const float a = p[3] / 255.f, qa = q[3] / 255.f, oa = a + qa * (1.f - a);
      if (oa <= 0.f) {
        continue;
      }
      for (int c = 0; c < 3; c++) {
        p[c] = uint8_t(std::clamp((p[c] * a + q[c] * qa * (1.f - a)) / oa + 0.5f, 0.f, 255.f));
      }
      p[3] = uint8_t(std::clamp(oa * 255.f + 0.5f, 0.f, 255.f));
    }
  }
}

// The Tattle log's sheet (the remake's, 1880 x 1040) has dark blurred strokes
// painted into it: down its left cloth, across the foot of the book's pages, and down through the cover's foot
// (the remake covers those places with its own panes; Paper Cut draws its pages there). Made clean:
// - the left side, under the book and right of it: the badge and recipe logs' sheet (list: the same
//   cloth and frame), its light name bar on the left (rows 618-700) covered by its own cloth 126 rows up, blended
//   into the rows round it;
// - the pages under the last line, to the curl: each column's own page between its last two lines (back and
//   forth), shaded down the page as a clean column (x 1700) is;
// - the curl and the cover's foot: the same row from the clean right part (the left page's as the right's
//   mirrored about the spine, x 1150), the spine's own V kept, its sides blended.
// Any other size (another dump) is left as it is.
void cleanTattleSheet(hd::Image& img, const hd::Image& list) {
  constexpr int W = 1880, H = 1040, BX0 = 470, BX1 = 1840, BY1 = 860, SPINE2 = 2300;
  if (img.w != W || img.h != H || list.w != W || list.h != H) {
    return;
  }
  auto copyPx = [](uint8_t* d, const uint8_t* s) { std::memcpy(d, s, 4); };
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      if (x < BX0 || x >= BX1 || y >= BY1) {
        copyPx(img.at(x, y), list.at(x, y));
      }
    }
  }
  // (the name bar: rows 618-700 from 126 up, the difference at its top and foot (smoothed 21 wide) faded across)
  {
    constexpr int Y0 = 618, Y1 = 700, UP = 126, R = 10;
    const hd::Image s = img;
    std::vector<float> dT(size_t(BX0) * 3), dB(size_t(BX0) * 3);
    for (int x = 0; x < BX0; x++) {
      for (int c = 0; c < 3; c++) {
        float t = 0.f, b = 0.f;
        for (int k = 0; k < 3; k++) {
          t += float(s.at(x, Y0 - 3 + k)[c]) - float(s.at(x, Y0 + k - UP)[c]);
          b += float(s.at(x, Y1 + k)[c]) - float(s.at(x, Y1 - 3 + k - UP)[c]);
        }
        dT[size_t(x) * 3 + c] = t / 3.f;
        dB[size_t(x) * 3 + c] = b / 3.f;
      }
    }
    auto smooth = [&](std::vector<float>& v) {
      std::vector<float> o(v.size());
      for (int x = 0; x < BX0; x++) {
        for (int c = 0; c < 3; c++) {
          float sum = 0.f;
          for (int k = -R; k <= R; k++) {
            sum += v[size_t(std::clamp(x + k, 0, BX0 - 1)) * 3 + c];
          }
          o[size_t(x) * 3 + c] = sum / float(2 * R + 1);
        }
      }
      v.swap(o);
    };
    smooth(dT);
    smooth(dB);
    for (int y = Y0; y < Y1; y++) {
      const float t = (float(y - Y0) + 0.5f) / float(Y1 - Y0);
      for (int x = 0; x < BX0; x++) {
        const uint8_t* q = s.at(x, y - UP);
        uint8_t* p = img.at(x, y);
        for (int c = 0; c < 3; c++) {
          const float d = dT[size_t(x) * 3 + c] * (1.f - t) + dB[size_t(x) * 3 + c] * t;
          p[c] = uint8_t(std::clamp(float(q[c]) + d + 0.5f, 0.f, 255.f));
        }
        p[3] = q[3];
      }
    }
  }
  // (the pages under the last line: rows 630-677 back and forth, shaded as column 1700 is)
  {
    constexpr int A = 630, N = 48, Y0 = 690, Y1 = 788, X0 = BX0 + 30, X1 = 1810, REF = 1700;
    const hd::Image s = img;
    for (int y = Y0; y < Y1; y++) {
      const int m = y % (2 * N);
      const int r = A + (m < N ? m : 2 * N - 1 - m);
      for (int x = X0; x < X1; x++) {
        const uint8_t* q = s.at(x, r);
        uint8_t* p = img.at(x, y);
        for (int c = 0; c < 3; c++) {
          const float d = float(s.at(REF, y)[c]) - float(s.at(REF, r)[c]);
          p[c] = uint8_t(std::clamp(float(q[c]) + d + 0.5f, 0.f, 255.f));
        }
        p[3] = q[3];
      }
    }
  }
  // (the curl and the cover's foot)
  {
    const hd::Image s = img;
    for (int x = BX0; x < 1600; x++) {
      if (x >= 1100 && x < 1200) {
        continue;
      }
      const int sx = x < 700    ? SPINE2 - x
                     : x < 1100 ? 1600 + (x - 700) % 160
                     : x < 1440 ? 1600 + (x - 1220) % 160
                                : x + 150;
      float w = 1.f;
      if (x >= 1080 && x < 1100) {
        w = float(1100 - x) / 20.f;
      } else if (x >= 1200 && x < 1220) {
        w = float(x - 1200 + 1) / 20.f;
      }
      const int y0 = x < BX0 + 30 ? 690 : 788;
      for (int y = y0; y < BY1; y++) {
        const uint8_t* a = s.at(x, y);
        const uint8_t* b = s.at(sx, y);
        uint8_t* p = img.at(x, y);
        for (int c = 0; c < 4; c++) {
          p[c] = uint8_t(std::clamp(float(a[c]) * (1.f - w) + float(b[c]) * w + 0.5f, 0.f, 255.f));
        }
      }
    }
  }
}

hd::Image fitCell(const hd::Image& game, const hd::Image& remake, const int box[4], int scale) {
  const Box r = subject(remake);
  const float s = float(scale);
  return warp(remake, game.w * scale, game.h * scale, linear(float(box[0]) * s, float(box[2]) * s, r.x0, r.x1),
              linear(float(box[1]) * s, float(box[3]) * s, r.y0, r.y1));
}

bool fitBalloon(const hd::Image game[4], const hd::Image& remake, int scale, int flat, hd::Image out[4]) {
  // the game's design: left end 0-72, the top 72-488 x 0-40 (its last row stretched down to 136), the bottom
  // 72-488 x 136-176, the right end 488-560 (windowdrv.c, _windowDispGX_Message and windowDispGX_Kanban)
  static const int kRect[4][4] = {{0, 0, 72, 176}, {488, 0, 560, 176}, {72, 0, 488, 40}, {72, 136, 488, 176}};
  hd::Image canvas;
  canvas.resize(560, 176);
  for (int p = 0; p < 4; p++) {
    const int rw = kRect[p][2] - kRect[p][0], rh = kRect[p][3] - kRect[p][1];
    if (game[p].w != rw || game[p].h != rh) {
      return false;
    }
    for (int y = 0; y < rh; y++) {
      std::memcpy(canvas.at(kRect[p][0], kRect[p][1] + y), game[p].at(0, y), size_t(rw) * 4);
    }
  }
  for (int y = 40; y < 136; y++) { // (the top's stretched last row)
    std::memcpy(canvas.at(72, y), canvas.at(72, 39), 416 * 4);
  }
  const Box g = subject(canvas), r = subject(remake);
  const float s = float(scale);
  hd::Image made = warp(remake, 560 * scale, 176 * scale, linear(g.x0 * s, g.x1 * s, r.x0, r.x1),
                        linear(g.y0 * s, g.y1 * s, r.y0, r.y1));
  if (flat == 2) {
    flattenPaper(made, 3 * scale);
  } else if (flat != 0) {
    flattenInside(made, 10 * scale);
  }
  for (int p = 0; p < 4; p++) {
    out[p] = hd::crop(made, kRect[p][0] * scale, kRect[p][1] * scale, (kRect[p][2] - kRect[p][0]) * scale,
                      (kRect[p][3] - kRect[p][1]) * scale);
  }
  return true;
}

namespace {

// the per-channel median of a box's opaque pixels; false when it has none
bool medianRgb(const hd::Image& img, int x0, int y0, int x1, int y1, float out[3]) {
  std::vector<uint8_t> ch[3];
  for (int y = std::max(0, y0); y < std::min(img.h, y1); y++) {
    for (int x = std::max(0, x0); x < std::min(img.w, x1); x++) {
      const uint8_t* p = img.at(x, y);
      if (p[3] >= 250) {
        for (int c = 0; c < 3; c++) {
          ch[c].push_back(p[c]);
        }
      }
    }
  }
  if (ch[0].empty()) {
    return false;
  }
  for (int c = 0; c < 3; c++) {
    std::nth_element(ch[c].begin(), ch[c].begin() + ptrdiff_t(ch[c].size() / 2), ch[c].end());
    out[c] = float(ch[c][ch[c].size() / 2]);
  }
  return true;
}

float lum(const uint8_t* p) { return (float(p[0]) + float(p[1]) + float(p[2])) / 3.f; }

// the colour (not premultiplied) and alpha at (x, y), bilinear
void sampleAt(const hd::Image& img, float x, float y, float out[4]) {
  float acc[4] = {0, 0, 0, 0};
  sample(img, x, y, acc);
  for (int c = 0; c < 3; c++) {
    out[c] = acc[3] >= 1.f ? acc[c] * 255.f / acc[3] : 0.f;
  }
  out[3] = acc[3];
}

// rows that are a rule (darker than the rows 3 above and below, across most of x0..x1), as runs (first, last)
std::vector<std::pair<int, int>> ruleRows(const hd::Image& img, int x0, int x1) {
  std::vector<std::pair<int, int>> runs;
  x0 = std::clamp(x0, 0, img.w);
  x1 = std::clamp(x1, x0, img.w);
  for (int y = 3; y + 3 < img.h; y++) {
    int n = 0;
    for (int x = x0; x < x1; x++) {
      const float l = lum(img.at(x, y));
      n += l < lum(img.at(x, y - 3)) - 4.f && l < lum(img.at(x, y + 3)) - 4.f;
    }
    if (x1 > x0 && n * 10 > (x1 - x0) * 4) {
      if (!runs.empty() && runs.back().second == y - 1) {
        runs.back().second = y;
      } else {
        runs.emplace_back(y, y);
      }
    }
  }
  return runs;
}

// the system window's frame in the remake's picture: its outer and inner edge on each side (outer: first solid
// pixel; inner: first pixel of the blue inside), along the middle row and column
struct SysEdges {
  int lo = 0, li = 0, to = 0, ti = 0, ro = 0, ri = 0, bo = 0, bi = 0;
};
bool insideBlue(const uint8_t* p) { return p[3] >= 128 && int(p[2]) > int(p[0]) + 40; }
bool sysEdges(const hd::Image& img, SysEdges& e) {
  if (img.w < 64 || img.h < 64) {
    return false;
  }
  auto scan = [&](bool row, bool reverse, int& outer, int& inner) {
    const int n = row ? img.w : img.h;
    outer = inner = -1;
    for (int k = 0; k < n; k++) {
      const int i = reverse ? n - 1 - k : k;
      const uint8_t* p = row ? img.at(i, img.h / 2) : img.at(img.w / 2, i);
      if (outer < 0 && p[3] >= 128) {
        outer = i;
      }
      if (outer >= 0 && insideBlue(p)) {
        inner = i;
        return;
      }
    }
  };
  scan(true, false, e.lo, e.li);
  scan(false, false, e.to, e.ti);
  scan(true, true, e.ro, e.ri);
  scan(false, true, e.bo, e.bi);
  return e.lo >= 0 && e.li > e.lo && e.to >= 0 && e.ti > e.to && e.ri < e.ro && e.bi < e.bo && e.li < e.ri &&
         e.ti < e.bi && e.ri - e.li > 200 && e.bi - e.ti > 100;
}

// the game's system window frame: its outer and inner edge, px in from a corner piece's outer side
constexpr float kSysOut = 12.f, kSysIn = 20.f;
// a corner's game px (from its outer side) to the remake's: the frames' outer edges and thicknesses matched
float sysMap(float u, float outer, float inner) {
  return outer + (u - kSysOut) * (inner - outer) / (kSysIn - kSysOut);
}

// the Pearson correlation of a plane with itself moved by (dx, dy), over where they overlap
double selfCorrelation(const std::vector<float>& v, int w, int h, int dx, int dy) {
  double sa = 0, sb = 0, saa = 0, sbb = 0, sab = 0, n = 0;
  for (int y = 0; y + dy < h; y++) {
    for (int x = 0; x + dx < w; x++) {
      const double a = v[size_t(y) * size_t(w) + size_t(x)], b = v[size_t(y + dy) * size_t(w) + size_t(x + dx)];
      sa += a;
      sb += b;
      saa += a * a;
      sbb += b * b;
      sab += a * b;
      n++;
    }
  }
  if (n < 16) {
    return -1;
  }
  const double cov = sab - sa * sb / n, va = saa - sa * sa / n, vb = sbb - sb * sb / n;
  return va > 0 && vb > 0 ? cov / std::sqrt(va * vb) : -1;
}

} // namespace

void flattenPaper(hd::Image& img, int inset) {
  const int w = img.w, h = img.h;
  float paper[3];
  if (!medianRgb(img, w / 3, h / 3, 2 * w / 3, 2 * h / 3, paper)) {
    return;
  }
  std::vector<float> m(size_t(w) * size_t(h));
  for (int i = 0; i < w * h; i++) {
    const uint8_t* p = &img.px[size_t(i) * 4];
    float d = 0;
    for (int c = 0; c < 3; c++) {
      d += (float(p[c]) - paper[c]) * (float(p[c]) - paper[c]);
    }
    m[size_t(i)] = p[3] >= 250 && d < 40.f * 40.f ? 1.f : 0.f;
  }
  boxPass(m, w, h, inset, true, true);
  boxPass(m, w, h, inset, false, true);
  boxPass(m, w, h, inset, true, false);
  boxPass(m, w, h, inset, false, false);
  for (int i = 0; i < w * h; i++) {
    const float t = std::clamp(m[size_t(i)], 0.f, 1.f);
    for (int c = 0; c < 3; c++) {
      uint8_t& p = img.px[size_t(i) * 4 + size_t(c)];
      p = uint8_t(std::clamp(float(p) + (paper[c] - float(p)) * t + 0.5f, 0.f, 255.f));
    }
  }
}

hd::Image fitTec(const hd::Image& game, const hd::Image& remake, int scale) {
  // the window as the game draws it: the strip's 24 px, its last column out to 536, the strip mirrored after
  const int gw = game.w, W = 560, H = game.h;
  hd::Image canvas;
  canvas.resize(W, H);
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      const int sx = x < gw ? x : x < W - gw ? gw - 1 : W - 1 - x;
      std::memcpy(canvas.at(x, y), game.at(std::clamp(sx, 0, gw - 1), y), 4);
    }
  }
  const Box g = subject(canvas), r = subject(remake);
  const float s = float(scale);
  const hd::Image made = warp(remake, W * scale, H * scale, linear(g.x0 * s, g.x1 * s, r.x0, r.x1),
                              linear(g.y0 * s, g.y1 * s, r.y0, r.y1));
  const int mh = H * scale, strip = gw * scale;
  // each row's inside colour: its median across the middle (the remake's sheen is at the top left)
  std::vector<float> mid(static_cast<size_t>(mh) * 3);
  std::vector<uint8_t> has(static_cast<size_t>(mh));
  for (int y = 0; y < mh; y++) {
    has[size_t(y)] = medianRgb(made, 200 * scale, y, 500 * scale, y + 1, &mid[size_t(y) * 3]);
  }
  // where the frame ends: the first column (past the outline) whose colours down the rows match the middle's
  std::vector<float> d(static_cast<size_t>(strip), 255.f);
  for (int x = 0; x < strip; x++) {
    double sum = 0, n = 0;
    for (int y = 0; y < mh; y++) {
      const uint8_t* p = made.at(x, y);
      if (has[size_t(y)] && p[3] >= 250) {
        for (int c = 0; c < 3; c++) {
          sum += std::fabs(float(p[c]) - mid[size_t(y) * 3 + size_t(c)]);
        }
        n += 3;
      }
    }
    if (n > 0) {
      d[size_t(x)] = float(sum / n);
    }
  }
  int inner = 16 * scale;
  for (int x = 4 * scale; x < strip; x++) {
    bool rest = d[size_t(x)] < 6.f;
    for (int k = x; k < strip && rest; k++) {
      rest = d[size_t(k)] < 10.f;
    }
    if (rest) {
      inner = x;
      break;
    }
  }
  hd::Image out = hd::crop(made, 0, 0, strip, mh);
  for (int y = 0; y < mh; y++) {
    if (!has[size_t(y)]) {
      continue;
    }
    for (int x = inner; x < strip; x++) {
      const float t = std::min(1.f, float(x - inner + 1) / float(3 * scale));
      uint8_t* p = out.at(x, y);
      for (int c = 0; c < 3; c++) {
        p[c] = uint8_t(std::clamp(float(p[c]) + (mid[size_t(y) * 3 + size_t(c)] - float(p[c])) * t + 0.5f, 0.f, 255.f));
      }
    }
  }
  return out;
}

hd::Image fitDiary(const hd::Image& game, const hd::Image& remake, int scale) {
  hd::Image made = fitStretch(game, remake, scale);
  const auto gameRules = ruleRows(game, game.w * 100 / 560, game.w * 460 / 560);
  const auto rules = ruleRows(made, made.w * 150 / 560, made.w * 410 / 560);
  if (gameRules.empty() || rules.empty()) {
    return made;
  }
  // the remake's rule paint (how much darker than the paper beside it) and width
  std::vector<float> dk[3];
  std::vector<int> width;
  for (const auto& [y0, y1] : rules) {
    if (y0 < 2 || y1 + 2 >= made.h) {
      continue;
    }
    double acc[3] = {0, 0, 0}, n = 0;
    for (int x = 0; x < made.w; x++) {
      if (made.at(x, y0 - 2)[3] < 250 || made.at(x, y1 + 2)[3] < 250) {
        continue;
      }
      for (int y = y0; y <= y1; y++) {
        for (int c = 0; c < 3; c++) {
          acc[c] += float(made.at(x, y)[c]) - (float(made.at(x, y0 - 2)[c]) + float(made.at(x, y1 + 2)[c])) / 2.f;
        }
        n++;
      }
    }
    if (n > 0) {
      for (int c = 0; c < 3; c++) {
        dk[c].push_back(float(acc[c] / n));
      }
      width.push_back(y1 - y0 + 1);
    }
  }
  if (width.empty()) {
    return made;
  }
  float paint[3];
  for (int c = 0; c < 3; c++) {
    std::nth_element(dk[c].begin(), dk[c].begin() + ptrdiff_t(dk[c].size() / 2), dk[c].end());
    paint[c] = dk[c][dk[c].size() / 2];
  }
  std::nth_element(width.begin(), width.begin() + ptrdiff_t(width.size() / 2), width.end());
  const int rw = std::max(1, width[width.size() / 2]);
  // the remake's rules taken out: their rows (and a little round them) blended from the rows outside
  for (const auto& [r0, r1] : rules) {
    const int a = r0 - 2, b = r1 + 3;
    if (a < 1 || b + 1 >= made.h) {
      continue;
    }
    for (int y = a; y <= b; y++) {
      const float t = float(y - a + 1) / float(b - a + 2);
      for (int x = 0; x < made.w; x++) {
        uint8_t* p = made.at(x, y);
        const uint8_t* up = made.at(x, a - 1);
        const uint8_t* down = made.at(x, b + 1);
        for (int c = 0; c < 3; c++) {
          p[c] = uint8_t(std::clamp(float(up[c]) * (1.f - t) + float(down[c]) * t + 0.5f, 0.f, 255.f));
        }
      }
    }
  }
  // drawn back where the game's are, edge to edge as the remake's
  for (const auto& [g0, g1] : gameRules) {
    const int yc = int(std::lround((g0 + g1) * 0.5f * float(scale)));
    for (int y = yc - rw / 2; y < yc - rw / 2 + rw; y++) {
      if (y < 0 || y >= made.h) {
        continue;
      }
      for (int x = 0; x < made.w; x++) {
        uint8_t* p = made.at(x, y);
        if (p[3] >= 250) {
          for (int c = 0; c < 3; c++) {
            p[c] = uint8_t(std::clamp(float(p[c]) + paint[c] + 0.5f, 0.f, 255.f));
          }
        }
      }
    }
  }
  return made;
}

bool fitSysCorners(const hd::Image& remake, int scale, bool frame, hd::Image out[4]) {
  SysEdges e;
  if (!sysEdges(remake, e)) {
    return false;
  }
  const int n = 32 * scale, ss = 4;
  for (int p = 0; p < 4; p++) {
    // top left, bottom left, top right, bottom right (the game's 42-45 and 46-49)
    const bool left = p < 2, top = p == 0 || p == 2;
    const float outX = left ? float(e.lo) : float(e.ro + 1), inX = left ? float(e.li) : float(e.ri + 1);
    const float outY = top ? float(e.to) : float(e.bo + 1), inY = top ? float(e.ti) : float(e.bi + 1);
    hd::Image& img = out[p];
    img.resize(n, n);
    for (int py = 0; py < n; py++) {
      for (int px = 0; px < n; px++) {
        // game px from the window's outside, this pixel's near side
        const float u0 = float(left ? px : n - 1 - px) / float(scale), v0 = float(top ? py : n - 1 - py) / float(scale);
        float acc[4] = {0, 0, 0, 0};
        for (int j = 0; j < ss; j++) {
          for (int i = 0; i < ss; i++) {
            const float u = u0 + (float(i) + 0.5f) / float(ss * scale), v = v0 + (float(j) + 0.5f) / float(ss * scale);
            sample(remake, sysMap(u, outX, inX), sysMap(v, outY, inY), acc);
          }
        }
        const float a = acc[3] / float(ss * ss);
        float c[3];
        for (int k = 0; k < 3; k++) {
          c[k] = acc[3] >= 1.f ? acc[k] * 255.f / acc[3] : 0.f;
        }
        uint8_t* o = img.at(px, py);
        if (!frame) {
          o[0] = o[1] = o[2] = 255;
          o[3] = uint8_t(std::clamp(a + 0.5f, 0.f, 255.f));
          continue;
        }
        const float uc = u0 + 0.5f / float(scale), vc = v0 + 0.5f / float(scale);
        const float ix = sysMap(uc, outX, inX), iy = sysMap(vc, outY, inY);
        const float dx = left ? ix - inX : inX - ix, dy = top ? iy - inY : inY - iy;
        // the frame: outside the inside's edges, what isn't the blue inside; past both edges (the corner, where the
        // remake has its accent stripe, which would run along the clamped edges, and a square inner corner) only a
        // rounded inner corner as the game's, in the frame's paint at its inner edge
        constexpr float kR = 10.f;
        const bool blue = a > 128.f && c[2] > c[0] + 40.f;
        float fa = 0.f, alpha = a;
        bool rounding = false;
        if (dx < 0.f || dy < 0.f) {
          fa = blue ? 0.f : 1.f;
        } else if (dx < kR && dy < kR) {
          fa = std::clamp(std::hypot(kR - dx, kR - dy) - kR + 0.5f, 0.f, 1.f);
          rounding = true;
          alpha = 255.f; // (the frame is opaque there)
          float side[4];
          sampleAt(remake, left ? inX - 2.f : inX + 1.f, float(remake.h) / 2.f, side);
          for (int k = 0; k < 3; k++) {
            c[k] = side[k];
          }
        }
        if (fa > 0.f && !rounding) {
          // the straight edges painted as that side's middle (no sheen, no fall-off), so each clamped edge
          // meets the next corner in the same paint
          const float tv = std::clamp((vc - 20.f) / 6.f, 0.f, 1.f), tu = std::clamp((uc - 20.f) / 6.f, 0.f, 1.f);
          if (tv > 0.f) {
            float side[4];
            sampleAt(remake, ix, float(remake.h) / 2.f, side);
            for (int k = 0; k < 3; k++) {
              c[k] += (side[k] - c[k]) * tv;
            }
          }
          if (tu > 0.f) {
            float side[4];
            sampleAt(remake, float(remake.w) / 2.f, iy, side);
            for (int k = 0; k < 3; k++) {
              c[k] += (side[k] - c[k]) * tu;
            }
          }
        }
        for (int k = 0; k < 3; k++) {
          o[k] = uint8_t(std::clamp(c[k] + 0.5f, 0.f, 255.f));
        }
        o[3] = uint8_t(std::clamp(alpha * fa + 0.5f, 0.f, 255.f));
      }
    }
  }
  return true;
}

hd::Image fitSysTile(const hd::Image& game, const hd::Image& remake, int scale) {
  SysEdges e;
  if (!sysEdges(remake, e)) {
    return {};
  }
  const int iw = e.ri - e.li, ih = e.bi - e.ti;
  // the pattern's period: the plane's best match with itself moved, on a quarter-size copy past the sheen (top
  // left) first, then to the pixel
  const int rx0 = e.li + iw * 26 / 100, rx1 = e.ri - 15, ry0 = e.ti + 15, ry1 = e.bi - 15;
  const int qw = (rx1 - rx0) / 4, qh = (ry1 - ry0) / 4;
  if (qw < 40 || qh < 30) {
    return {};
  }
  std::vector<float> q(size_t(qw) * size_t(qh)), f(size_t(rx1 - rx0) * size_t(ry1 - ry0));
  for (int y = 0; y < ry1 - ry0; y++) {
    for (int x = 0; x < rx1 - rx0; x++) {
      f[size_t(y) * size_t(rx1 - rx0) + size_t(x)] = lum(remake.at(rx0 + x, ry0 + y));
    }
  }
  for (int y = 0; y < qh; y++) {
    for (int x = 0; x < qw; x++) {
      float s = 0;
      for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 4; i++) {
          s += f[size_t(y * 4 + j) * size_t(rx1 - rx0) + size_t(x * 4 + i)];
        }
      }
      q[size_t(y) * size_t(qw) + size_t(x)] = s / 16.f;
    }
  }
  int px = 0, py = 0, sx = 0;
  double best = -2;
  for (int dx = 15; dx < qw / 2; dx++) {
    const double c = selfCorrelation(q, qw, qh, dx, 0);
    if (c > best) {
      best = c;
      px = dx;
    }
  }
  best = -2;
  for (int dy = 12; dy < qh - 10; dy++) {
    for (const int shift : {0, px / 2}) {
      const double c = selfCorrelation(q, qw, qh, shift, dy);
      if (c > best) {
        best = c;
        py = dy;
        sx = shift;
      }
    }
  }
  if (px == 0 || py == 0) {
    return {};
  }
  const int fw = rx1 - rx0, fh = ry1 - ry0;
  int Px = px * 4, Py = py * 4;
  best = -2;
  for (int dx = px * 4 - 6; dx <= px * 4 + 6; dx++) {
    const double c = selfCorrelation(f, fw, fh, dx, 0);
    if (c > best) {
      best = c;
      Px = dx;
    }
  }
  best = -2;
  const int Sx = sx == 0 ? 0 : Px / 2;
  for (int dy = py * 4 - 6; dy <= py * 4 + 6; dy++) {
    const double c = selfCorrelation(f, fw, fh, Sx, dy);
    if (c > best) {
      best = c;
      Py = dy;
    }
  }
  const int th = Sx == 0 ? Py : 2 * Py;
  const int x0 = (e.li + e.ri - Px) / 2 + Px / 3, y0 = (e.ti + e.bi - th) / 2;
  if (x0 < e.li + 4 || x0 + Px + 2 > e.ri || y0 < e.ti + 4 || y0 + th + 2 > e.bi) {
    return {};
  }
  // the window's light taken out (brighter at the top, a sheen at the top left): each channel over the inside,
  // past the sheen, fitted by a + b x + c y + d y^2, and the period divided by it so the tile repeats without a step
  double ata[3][4][4] = {}, atb[3][4] = {}, mean[3] = {0, 0, 0}, cnt = 0;
  for (int y = e.ti + 15; y < e.bi - 15; y += 2) {
    for (int x = e.li + 15; x < e.ri - 15; x += 2) {
      if (x < e.li + iw * 28 / 100 && y < e.ti + ih * 42 / 100) {
        continue;
      }
      const double X[4] = {1.0, double(x) / remake.w, double(y) / remake.h, std::pow(double(y) / remake.h, 2)};
      const uint8_t* p = remake.at(x, y);
      for (int c = 0; c < 3; c++) {
        for (int i = 0; i < 4; i++) {
          for (int j = 0; j < 4; j++) {
            ata[c][i][j] += X[i] * X[j];
          }
          atb[c][i] += X[i] * p[c];
        }
        mean[c] += p[c];
      }
      cnt++;
    }
  }
  double coef[3][4];
  for (int c = 0; c < 3; c++) {
    // Gaussian elimination with partial pivoting
    double m[4][5];
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        m[i][j] = ata[c][i][j];
      }
      m[i][4] = atb[c][i];
    }
    for (int col = 0; col < 4; col++) {
      int piv = col;
      for (int r = col + 1; r < 4; r++) {
        if (std::fabs(m[r][col]) > std::fabs(m[piv][col])) {
          piv = r;
        }
      }
      for (int j = 0; j < 5; j++) {
        std::swap(m[col][j], m[piv][j]);
      }
      if (std::fabs(m[col][col]) < 1e-12) {
        return {};
      }
      for (int r = 0; r < 4; r++) {
        if (r != col) {
          const double k = m[r][col] / m[col][col];
          for (int j = col; j < 5; j++) {
            m[r][j] -= k * m[col][j];
          }
        }
      }
    }
    for (int i = 0; i < 4; i++) {
      coef[c][i] = m[i][4] / m[i][i];
    }
    mean[c] /= std::max(1.0, cnt);
  }
  hd::Image flat = remake;
  for (int y = y0 - 2; y < y0 + th + 2; y++) {
    for (int x = x0 - 2; x < x0 + Px + 2; x++) {
      const double X[4] = {1.0, double(x) / remake.w, double(y) / remake.h, std::pow(double(y) / remake.h, 2)};
      uint8_t* p = flat.at(x, y);
      for (int c = 0; c < 3; c++) {
        const double fit = coef[c][0] * X[0] + coef[c][1] * X[1] + coef[c][2] * X[2] + coef[c][3] * X[3];
        p[c] = uint8_t(std::clamp(double(p[c]) * mean[c] / std::max(1.0, fit) + 0.5, 0.0, 255.0));
      }
    }
  }
  hd::Image out = warp(flat, game.w * scale, game.h * scale, linear(0.f, float(game.w * scale), float(x0), float(x0 + Px)),
                       linear(0.f, float(game.h * scale), float(y0), float(y0 + th)));
  for (size_t i = 3; i < out.px.size(); i += 4) {
    out.px[i] = 255;
  }
  return out;
}

hd::Image fitContain(const hd::Image& game, const hd::Image& remake, int scale) {
  const Box g = subject(game), r = subject(remake);
  const float s = float(scale);
  const float rw = r.x1 - r.x0, rh = r.y1 - r.y0;
  const float k = std::min((g.x1 - g.x0) / rw, (g.y1 - g.y0) / rh); // game px per remake px
  const float cx = (g.x0 + g.x1) * 0.5f, cy = (g.y0 + g.y1) * 0.5f;
  return warp(remake, game.w * scale, game.h * scale, linear((cx - rw * k * 0.5f) * s, (cx + rw * k * 0.5f) * s, r.x0, r.x1),
              linear((cy - rh * k * 0.5f) * s, (cy + rh * k * 0.5f) * s, r.y0, r.y1));
}

// a picture with its shadow painted in (near-black, see-through), turned to face the other way: the game draws it
// mirrored for one side, so a painted shadow would fall on opposite sides (the Party page's swap arrows)
hd::Image unshadowMirror(const hd::Image& remake) {
  hd::Image out;
  out.resize(remake.w, remake.h);
  for (int y = 0; y < remake.h; y++) {
    for (int x = 0; x < remake.w; x++) {
      const uint8_t* p = remake.at(remake.w - 1 - x, y);
      uint8_t* q = out.at(x, y);
      for (int c = 0; c < 4; c++) {
        q[c] = p[c];
      }
      if (lum(p) < 60.f) {
        q[3] = 0;
      }
    }
  }
  return out;
}

hd::Image fitPage(const hd::Image& remake, int scale) {
  const int W = 570 * scale, H = 320 * scale;
  const Box r = subject(remake);
  const hd::Image page = warp(remake, W, H, linear(0.f, float(W), r.x0, r.x1), linear(0.f, float(H), r.y0, r.y1));
  std::vector<float> l(static_cast<size_t>(W) * size_t(H));
  for (int i = 0; i < W * H; i++) {
    const uint8_t* p = &page.px[size_t(i) * 4];
    l[size_t(i)] = 0.299f * p[0] + 0.587f * p[1] + 0.114f * p[2];
  }
  auto median = [&](int x0, int y0, int x1, int y1) {
    std::vector<float> v;
    for (int y = y0; y < y1; y++) {
      for (int x = x0; x < x1; x++) {
        if (page.at(x, y)[3] > 250) {
          v.push_back(l[size_t(y) * size_t(W) + size_t(x)]);
        }
      }
    }
    if (v.empty()) {
      return 0.f;
    }
    std::nth_element(v.begin(), v.begin() + ptrdiff_t(v.size() / 2), v.end());
    return v[v.size() / 2];
  };
  // the paper (the middle) and the dark band at the foot
  const float paper = median(W / 3, H / 3, 2 * W / 3, 2 * H / 3);
  const float band = median(W / 3, H * 95 / 100, 2 * W / 3, H * 98 / 100);
  // the paper at the game's middle shade (about 0.62 of the way from its dark to its light one), the band at the
  // dark one; lighter than the paper up to the light one, the gloss past it towards white. The pattern (about 28
  // lighter than the paper) reaches the light one as the game's pattern does: at 40 it read fainter than the game's
  constexpr float kMid = 0.62f, kLight = 22.f;
  hd::Image out;
  out.resize(W, H);
  for (int i = 0; i < W * H; i++) {
    const float L = l[size_t(i)];
    const float g = L <= paper ? kMid * (L - band) / std::max(paper - band, 1.f)
                               : kMid + (1.f - kMid) * (L - paper) / kLight;
    uint8_t* o = &out.px[size_t(i) * 4];
    o[0] = uint8_t(std::clamp(g, 0.f, 1.f) * 255.f + 0.5f);
    o[1] = uint8_t(std::clamp((g - 1.f) / 0.6f, 0.f, 1.f) * 255.f + 0.5f);
    o[2] = 0;
    o[3] = page.px[size_t(i) * 4 + 3];
  }
  return out;
}

bool fitBox(const hd::Image& remake, hd::Image& field, hd::Image& dots) {
  const int w = remake.w, h = remake.h;
  if (w < 400 || h < 300) {
    return false;
  }
  std::vector<float> l(size_t(w) * size_t(h));
  for (int i = 0; i < w * h; i++) {
    l[size_t(i)] = lum(&remake.px[size_t(i) * 4]);
  }
  // the dots' repeat: the middle's best match with itself moved across, then down (straight or by half a repeat)
  const int mx0 = w / 4, my0 = h / 4, mw = w / 2, mh = h / 2;
  std::vector<float> mid(size_t(mw) * size_t(mh));
  for (int y = 0; y < mh; y++) {
    for (int x = 0; x < mw; x++) {
      mid[size_t(y) * size_t(mw) + size_t(x)] = l[size_t(my0 + y) * size_t(w) + size_t(mx0 + x)];
    }
  }
  int px = 0, py = 0, sx = 0;
  double best = -2;
  for (int dx = 12; dx < std::min(96, mw / 2); dx++) {
    const double c = selfCorrelation(mid, mw, mh, dx, 0);
    if (c > best + 0.01) { // (the first of equal matches: one repeat, not two)
      best = c;
      px = dx;
    }
  }
  if (px == 0 || best < 0.8) {
    return false;
  }
  best = -2;
  for (int dy = 6; dy < std::min(96, mh / 2); dy++) {
    for (const int shift : {0, px / 2}) {
      const double c = selfCorrelation(mid, mw, mh, shift, dy);
      if (c > best + 0.01) {
        best = c;
        py = dy;
        sx = shift;
      }
    }
  }
  if (py == 0 || best < 0.8) {
    return false;
  }
  const int th = sx == 0 ? py : 2 * py;
  // the cloth's light without its dots: the mean over one repeat round each pixel
  std::vector<float> low = l;
  boxPass(low, w, h, px / 2, true, false);
  boxPass(low, w, h, th / 2, false, false);
  auto median = [](std::vector<float> v) {
    if (v.empty()) {
      return 1.f;
    }
    std::nth_element(v.begin(), v.begin() + ptrdiff_t(v.size() / 2), v.end());
    return std::max(v[v.size() / 2], 1.f);
  };
  // the inner shadow: down from the top along the middle columns and in from the left along the middle rows, each
  // against the light just past it, a quarter lighter than the remake's (the box is pale; its text dark)
  constexpr float kDepth = 0.75f;
  float top[kUiBoxField], left[kUiBoxField];
  std::vector<float> ref;
  for (int x = w / 4; x < 3 * w / 4; x++) {
    for (int y = kUiBoxField + 32; y < kUiBoxField + 48; y++) {
      ref.push_back(low[size_t(y) * size_t(w) + size_t(x)]);
    }
  }
  const float topRef = median(ref);
  ref.clear();
  for (int y = h / 3; y < 2 * h / 3; y++) {
    for (int x = kUiBoxField + 32; x < kUiBoxField + 48; x++) {
      ref.push_back(low[size_t(y) * size_t(w) + size_t(x)]);
    }
  }
  const float leftRef = median(ref);
  for (int k = 0; k < kUiBoxField; k++) {
    std::vector<float> row, col;
    for (int x = w / 4; x < 3 * w / 4; x++) {
      row.push_back(low[size_t(k) * size_t(w) + size_t(x)]);
    }
    for (int y = h / 3; y < 2 * h / 3; y++) {
      col.push_back(low[size_t(y) * size_t(w) + size_t(k)]);
    }
    top[k] = 1.f - kDepth * (1.f - std::min(1.f, median(row) / topRef));
    left[k] = 1.f - kDepth * (1.f - std::min(1.f, median(col) / leftRef));
  }
  field.resize(kUiBoxField, kUiBoxField);
  for (int y = 0; y < kUiBoxField; y++) {
    for (int x = 0; x < kUiBoxField; x++) {
      const uint8_t v = uint8_t(std::clamp(std::min(top[y], left[x]) * 255.f + 0.5f, 0.f, 255.f));
      uint8_t* o = field.at(x, y);
      o[0] = o[1] = o[2] = v;
      o[3] = 255;
    }
  }
  // one repeat from the middle, its light against the cloth's round it, about a third as strong as the remake's
  // (on a pale box, as strong read as a pattern over the words)
  constexpr float kDots = 0.35f;
  hd::Image raw;
  raw.resize(px, th);
  for (int y = 0; y < th; y++) {
    for (int x = 0; x < px; x++) {
      const size_t at = size_t(h / 2 + y) * size_t(w) + size_t(w / 2 + x);
      const float d = 1.f + kDots * (l[at] / std::max(low[at], 1.f) - 1.f);
      uint8_t* o = raw.at(x, y);
      o[0] = o[1] = o[2] = uint8_t(std::clamp(d * 128.f + 0.5f, 0.f, 255.f));
      o[3] = 255;
    }
  }
  dots = px == kUiBoxDots && th == kUiBoxDots
             ? raw
             : warp(raw, kUiBoxDots, kUiBoxDots, linear(0.f, float(kUiBoxDots), 0.f, float(px)),
                    linear(0.f, float(kUiBoxDots), 0.f, float(th)));
  return true;
}

hd::Image fitWaza(const hd::Image& remake) {
  // the panel (its solid part), its bands down the middle column (the rim's few light rows skipped), the shadow under
  int x0 = remake.w, y0 = remake.h, x1 = 0, y1 = 0;
  for (int y = 0; y < remake.h; y++) {
    for (int x = 0; x < remake.w; x++) {
      if (remake.at(x, y)[3] >= 250) {
        x0 = std::min(x0, x);
        y0 = std::min(y0, y);
        x1 = std::max(x1, x + 1);
        y1 = std::max(y1, y + 1);
      }
    }
  }
  if (x1 - x0 < 64 || y1 - y0 < 64) {
    return {};
  }
  const int cx = (x0 + x1) / 2;
  auto medianLum = [&](int ya, int yb) {
    std::vector<float> v;
    for (int y = std::max(ya, 0); y < std::min(yb, remake.h); y++) {
      v.push_back(lum(remake.at(cx, y)));
    }
    if (v.empty()) {
      return 0.f;
    }
    std::nth_element(v.begin(), v.begin() + ptrdiff_t(v.size() / 2), v.end());
    return v[v.size() / 2];
  };
  const float band = medianLum(y0 + 4, y0 + 20);
  const float paper = medianLum((y0 + y1) / 2 - 20, (y0 + y1) / 2 + 20);
  if (paper - band < 40.f) {
    return {};
  }
  const float mid = (band + paper) * 0.5f;
  int head = y0 + 6, foot = y1 - 7;
  while (head < y1 && lum(remake.at(cx, head)) < mid) {
    head++;
  }
  while (foot > head && lum(remake.at(cx, foot)) < mid) {
    foot--;
  }
  foot++;
  if (head - y0 < 8 || y1 - foot < 8 || foot - head < 64) {
    return {};
  }
  const int shadow = std::min(remake.h, y1 + 32);
  // the selection mark painted into its first row (the remake's cursor: a blue pill) taken out
  hd::Image src = remake;
  int bx0 = src.w, by0 = src.h, bx1 = 0, by1 = 0;
  for (int y = head; y < foot; y++) {
    for (int x = x0; x < x1; x++) {
      const uint8_t* p = src.at(x, y);
      if (p[3] > 200 && int(p[2]) > int(p[0]) + 20) {
        bx0 = std::min(bx0, x);
        by0 = std::min(by0, y);
        bx1 = std::max(bx1, x + 1);
        by1 = std::max(by1, y + 1);
      }
    }
  }
  if (bx1 > bx0) {
    const int box[4] = {bx0 - 3, by0 - 3, bx1 + 3, by1 + 3};
    paintOut(src, box);
  }
  const Axis ay{{{0.f, float(y0)},
                 {float(kUiWazaHead), float(head)},
                 {float(kUiWazaFoot), float(foot)},
                 {float(kUiWazaEnd), float(y1)},
                 {float(kUiWazaH), float(shadow)}}};
  hd::Image out = warp(src, kUiWazaW, kUiWazaH, linear(0.f, float(kUiWazaW), float(x0), float(x1)), ay);
  // the light as two ramps: up to the band (red, 128 the band), the band to white (green)
  for (size_t k = 0; k < out.px.size(); k += 4) {
    uint8_t* p = &out.px[k];
    const float L = lum(p);
    const float r = L <= band ? 0.5f * L / std::max(band, 1.f) : 0.5f;
    const float g = L <= band ? 0.f : (L - band) / std::max(255.f - band, 1.f);
    p[0] = uint8_t(std::clamp(r, 0.f, 1.f) * 255.f + 0.5f);
    p[1] = uint8_t(std::clamp(g, 0.f, 1.f) * 255.f + 0.5f);
    p[2] = 0;
  }
  return out;
}

hd::Image fitSort(const hd::Image& remake) {
  // the window (its solid part: the remake's runs off the screen's left, as the game's slides in from it), its foot
  // band a third of the way across, its rounded corner and the shadow right of it and under it
  int y0 = remake.h, x1 = 0, y1 = 0;
  for (int y = 0; y < remake.h; y++) {
    for (int x = 0; x < remake.w; x++) {
      if (remake.at(x, y)[3] >= 250) {
        y0 = std::min(y0, y);
        x1 = std::max(x1, x + 1);
        y1 = std::max(y1, y + 1);
      }
    }
  }
  if (x1 < 128 || y1 - y0 < 128) {
    return {};
  }
  const int cx = x1 / 3;
  auto medianLum = [&](int ya, int yb) {
    std::vector<float> v;
    for (int y = std::max(ya, 0); y < std::min(yb, remake.h); y++) {
      v.push_back(lum(remake.at(cx, y)));
    }
    if (v.empty()) {
      return 0.f;
    }
    std::nth_element(v.begin(), v.begin() + ptrdiff_t(v.size() / 2), v.end());
    return v[v.size() / 2];
  };
  const float paper = medianLum((y0 + y1) / 2 - 20, (y0 + y1) / 2 + 20);
  const float band = medianLum(y1 - 20, y1 - 6);
  if (paper - band < 20.f) {
    return {};
  }
  const float mid = (paper + band) * 0.5f;
  int foot = y1 - 7;
  while (foot > y0 && lum(remake.at(cx, foot)) < mid) {
    foot--;
  }
  foot++;
  if (y1 - foot < 8 || foot - y0 < 96) {
    return {};
  }
  const Axis ax{{{0.f, 0.f},
                 {float(kUiSortCorner), float(x1 - 40)},
                 {float(kUiSortRight), float(x1)},
                 {float(kUiSortW), float(std::min(remake.w, x1 + 38))}}};
  const Axis ay{{{0.f, float(y0)},
                 {float(kUiSortTop), float(y0 + 40)},
                 {float(kUiSortFoot), float(foot)},
                 {float(kUiSortEnd), float(y1)},
                 {float(kUiSortH), float(std::min(remake.h, y1 + 38))}}};
  return warp(remake, kUiSortW, kUiSortH, ax, ay);
}

hd::Image fitNamePlate(const hd::Image& remake) {
  // the page (the box's edge) and the pill (its middle row's middle) by their light; the pill's box from the rows and
  // columns mostly lighter than half way (the page's pattern is lighter than the page too, but only here and there)
  const int w = remake.w, h = remake.h;
  if (w < 64 || h < 16) {
    return {};
  }
  std::vector<float> edge, middle;
  for (int x = 0; x < w; x++) {
    edge.push_back(lum(remake.at(x, 0)));
    edge.push_back(lum(remake.at(x, h - 1)));
  }
  for (int x = w / 3; x < 2 * w / 3; x++) {
    middle.push_back(lum(remake.at(x, h / 2)));
  }
  std::nth_element(edge.begin(), edge.begin() + ptrdiff_t(edge.size() / 2), edge.end());
  std::nth_element(middle.begin(), middle.begin() + ptrdiff_t(middle.size() / 2), middle.end());
  const float page = edge[edge.size() / 2], pill = middle[middle.size() / 2];
  if (pill - page < 24.f) {
    return {};
  }
  const float cut = page + 0.6f * (pill - page);
  auto light = [&](int x, int y) { return lum(remake.at(x, y)) > cut; };
  int y0 = -1, y1 = -1;
  for (int y = 0; y < h; y++) {
    int n = 0;
    for (int x = 0; x < w; x++) {
      n += light(x, y) ? 1 : 0;
    }
    if (n * 2 > w) {
      y0 = y0 < 0 ? y : y0;
      y1 = y + 1;
    }
  }
  if (y0 < 0 || y1 - y0 < 8) {
    return {};
  }
  int x0 = -1, x1 = -1;
  for (int x = 0; x < w; x++) {
    int n = 0;
    for (int y = y0; y < y1; y++) {
      n += light(x, y) ? 1 : 0;
    }
    if (n * 5 > (y1 - y0) * 2) { // (its rounded ends: under half the height near the tips)
      x0 = x0 < 0 ? x : x0;
      x1 = x + 1;
    }
  }
  if (x0 < 0 || x1 - x0 < 2 * (y1 - y0)) {
    return {};
  }
  // the inside sampled a pixel in from the edge (the edge is part page), the shape drawn round: a stadium
  hd::Image out = warp(remake, kUiNameW, kUiNameH, linear(0.f, float(kUiNameW), float(x0) + 1.f, float(x1) - 1.f),
                       linear(0.f, float(kUiNameH), float(y0) + 1.f, float(y1) - 1.f));
  const float r = kUiNameH * 0.5f;
  for (int y = 0; y < kUiNameH; y++) {
    for (int x = 0; x < kUiNameW; x++) {
      const float cx = float(x) + 0.5f, cy = float(y) + 0.5f;
      const float dx = std::max({r - cx, 0.f, cx - (float(kUiNameW) - r)});
      const float dist = std::sqrt(dx * dx + (cy - r) * (cy - r));
      uint8_t* p = out.at(x, y);
      p[3] = uint8_t(std::clamp(r - dist + 0.5f, 0.f, 1.f) * 255.f + 0.5f);
    }
  }
  return out;
}

bool materialColour(const uint8_t* d, size_t size, const char* material, const char* param, uint8_t rgb[3]) {
  // FRES (version 9/10): each material ("FMAT") has its name at +8, its shader parameters at +0x50 (0x20 each: the
  // name at +8, type, size and offset into the values at +0x10), their dictionary at +0x58 (count at +4) and their
  // values at +0x60; a name is a 16-bit length and the letters
  auto u64 = [&](size_t o) -> uint64_t {
    uint64_t v = 0;
    if (o + 8 <= size) {
      std::memcpy(&v, d + o, 8);
    }
    return v;
  };
  auto named = [&](uint64_t o, const char* want) {
    const size_t n = std::strlen(want);
    return o + 2 + n <= size && size_t(d[o] | (d[o + 1] << 8)) == n && std::memcmp(d + o + 2, want, n) == 0;
  };
  for (size_t m = 0; m + 0x68 <= size; m += 8) {
    if (std::memcmp(d + m, "FMAT", 4) != 0 || !named(u64(m + 8), material)) {
      continue;
    }
    const uint64_t params = u64(m + 0x50), dict = u64(m + 0x58), values = u64(m + 0x60);
    if (dict + 8 > size) {
      return false;
    }
    uint32_t count = 0;
    std::memcpy(&count, d + dict + 4, 4);
    for (uint32_t i = 0; i < count && i < 256; i++) {
      const uint64_t e = params + uint64_t(i) * 0x20;
      if (e + 0x14 > size || !named(u64(e + 8), param)) {
        continue;
      }
      const unsigned bytes = d[e + 0x11], at = unsigned(d[e + 0x12] | (d[e + 0x13] << 8));
      if (bytes < 12 || values + at + 12 > size) {
        return false;
      }
      for (int c = 0; c < 3; c++) {
        float f = 0;
        std::memcpy(&f, d + values + at + size_t(c) * 4, 4);
        if (!(f >= 0.f && f <= 1.f)) {
          return false;
        }
        rgb[c] = uint8_t(f * 255.f + 0.5f);
      }
      return true;
    }
    return false;
  }
  return false;
}

// the game piece's light or dark colour: the mean of its solid texels' lightest (darkest) quarter
static void toneColour(const hd::Image& img, bool light, uint8_t rgb[3]) {
  std::vector<std::pair<float, size_t>> solid;
  for (size_t k = 0; k + 3 < img.px.size(); k += 4) {
    if (img.px[k + 3] >= 128) {
      solid.emplace_back(lum(&img.px[k]), k);
    }
  }
  if (solid.empty()) {
    rgb[0] = rgb[1] = rgb[2] = light ? 255 : 0;
    return;
  }
  std::sort(solid.begin(), solid.end());
  const size_t n = std::max<size_t>(1, solid.size() / 4);
  double acc[3] = {0, 0, 0};
  for (size_t i = 0; i < n; i++) {
    const size_t k = solid[light ? solid.size() - 1 - i : i].second;
    for (int c = 0; c < 3; c++) {
      acc[c] += img.px[k + size_t(c)];
    }
  }
  for (int c = 0; c < 3; c++) {
    rgb[c] = uint8_t(std::clamp(acc[c] / double(n) + 0.5, 0.0, 255.0));
  }
}

// a word over a picture: fitted whole inside the picture's solid box less pad hundredths on each side, centred
static hd::Image onBack(const hd::Image& back, const hd::Image& word, int pad) {
  const Box b = subject(back), wb = subject(word);
  const float m = float(std::clamp(pad, 0, 40)) / 100.f;
  const float bw = (b.x1 - b.x0) * (1.f - 2.f * m), bh = (b.y1 - b.y0) * (1.f - 2.f * m);
  const float ww = wb.x1 - wb.x0, wh = wb.y1 - wb.y0;
  const float k = std::min(bw / std::max(1.f, ww), bh / std::max(1.f, wh));
  const float cx = (b.x0 + b.x1) * 0.5f, cy = (b.y0 + b.y1) * 0.5f;
  const hd::Image placed = warp(word, back.w, back.h, linear(cx - ww * k * 0.5f, cx + ww * k * 0.5f, wb.x0, wb.x1),
                                linear(cy - wh * k * 0.5f, cy + wh * k * 0.5f, wb.y0, wb.y1));
  hd::Image out = back;
  for (size_t i = 0; i + 3 < out.px.size(); i += 4) {
    const float a = placed.px[i + 3] / 255.f, under = out.px[i + 3] / 255.f;
    const float outA = a + under * (1.f - a);
    for (int c = 0; c < 3; c++) {
      const float v = outA > 0 ? (placed.px[i + c] * a + out.px[i + c] * under * (1.f - a)) / outA : 0.f;
      out.px[i + size_t(c)] = uint8_t(std::clamp(v + 0.5f, 0.f, 255.f));
    }
    out.px[i + 3] = uint8_t(std::clamp(outA * 255.f + 0.5f, 0.f, 255.f));
  }
  return out;
}

// The remake's message file (MSBT, UTF-16 either way round): each label's text as UTF-8, its tags left out (a tag
// is 0x0E group, type, size and that many bytes; a closing tag 0x0F group, type). False if it isn't one
static bool msbtTexts(const std::vector<uint8_t>& d, std::map<std::string, std::string>& out) {
  if (d.size() < 0x20 || std::memcmp(d.data(), "MsgStdBn", 8) != 0 || d[0x0C] != 1) {
    return false;
  }
  const bool big = d[8] == 0xFE && d[9] == 0xFF;
  auto u16 = [&](size_t o) -> uint32_t {
    return o + 2 <= d.size() ? (big ? uint32_t(d[o] << 8 | d[o + 1]) : uint32_t(d[o] | d[o + 1] << 8)) : 0u;
  };
  auto u32 = [&](size_t o) -> uint32_t { return big ? u16(o) << 16 | u16(o + 2) : u16(o) | u16(o + 2) << 16; };
  std::map<uint32_t, std::string> labels;
  std::vector<std::string> texts;
  size_t at = 0x20;
  for (uint32_t s = 0, n = u16(0x0E); s < n && at + 16 <= d.size(); s++) {
    const size_t size = u32(at + 4), body = at + 16;
    if (body + size > d.size()) {
      break;
    }
    if (std::memcmp(&d[at], "LBL1", 4) == 0) {
      for (uint32_t g = 0, groups = u32(body); g < groups && body + 12 + g * 8 <= body + size; g++) {
        size_t p = body + u32(body + 8 + g * 8);
        for (uint32_t i = 0, count = u32(body + 4 + g * 8); i < count && p < body + size; i++) {
          const size_t len = d[p];
          if (p + 1 + len + 4 > body + size) {
            break;
          }
          labels[u32(p + 1 + len)] = std::string(reinterpret_cast<const char*>(&d[p + 1]), len);
          p += 1 + len + 4;
        }
      }
    } else if (std::memcmp(&d[at], "TXT2", 4) == 0) {
      const uint32_t count = u32(body);
      for (uint32_t i = 0; i < count && body + 8 + i * 4 <= body + size; i++) {
        const size_t from = body + u32(body + 4 + i * 4);
        const size_t to = i + 1 < count ? body + u32(body + 8 + i * 4) : body + size;
        std::string t;
        for (size_t p = from; p + 2 <= to && p + 2 <= d.size();) {
          uint32_t c = u16(p);
          p += 2;
          if (c == 0) {
            break;
          }
          if (c == 0x0E) {
            p += 6 + u16(p + 4);
            continue;
          }
          if (c == 0x0F) {
            p += 4;
            continue;
          }
          if (c >= 0xD800 && c < 0xDC00 && p + 2 <= to) {
            c = 0x10000 + ((c - 0xD800) << 10) + (u16(p) - 0xDC00);
            p += 2;
          }
          if (c < 0x80) {
            t += char(c);
          } else if (c < 0x800) {
            t += char(0xC0 | c >> 6);
            t += char(0x80 | (c & 0x3F));
          } else if (c < 0x10000) {
            t += char(0xE0 | c >> 12);
            t += char(0x80 | (c >> 6 & 0x3F));
            t += char(0x80 | (c & 0x3F));
          } else {
            t += char(0xF0 | c >> 18);
            t += char(0x80 | (c >> 12 & 0x3F));
            t += char(0x80 | (c >> 6 & 0x3F));
            t += char(0x80 | (c & 0x3F));
          }
        }
        texts.push_back(std::move(t));
      }
    }
    at = (body + size + 15) & ~size_t(15);
  }
  for (const auto& l : labels) {
    if (l.first < texts.size()) {
      out[l.second] = texts[l.first];
    }
  }
  return !out.empty();
}

UiSetResult makeUiSet(const UiReader& disc, const UiReader& remake, const std::string& dir, bool dds,
                      const std::function<bool(int, int)>& progress) {
  UiSetResult r;
  // the game's pieces by texture-pack name
  std::unordered_map<std::string, hd::Image> pieces;
  std::unordered_map<std::string, std::string> guardKeys; // a CMPR piece's name -> its guards' copy's
  for (const std::string& path : uiDiscFiles()) {
    std::vector<uint8_t> tpl;
    if (!disc(path, tpl)) {
      continue;
    }
    for (const hd::TplImage& t : hd::parseTpl(tpl.data(), tpl.size())) {
      const size_t bytes = hd::gxBaseSize(t.w, t.h, t.format);
      if (bytes == 0 || t.dataOffset + bytes > tpl.size()) {
        continue;
      }
      hd::Source src;
      src.w = t.w;
      src.h = t.h;
      src.format = t.format;
      src.hash = hd::hashTexels(tpl.data() + t.dataOffset, bytes);
      hd::Image img;
      if (hd::decodeGx(tpl.data() + t.dataOffset, bytes, t.w, t.h, t.format, img)) {
        // (a CMPR piece's guards' copy, remake_guard_mark.h: its own texture-pack name, for the guards' ratings)
        if (t.format == 0xE) {
          std::vector<uint8_t> copy(tpl.data() + t.dataOffset, tpl.data() + t.dataOffset + bytes);
          if (portRemakeGuardMark(copy.data(), int(copy.size()))) {
            hd::Source marked = src;
            marked.hash = hd::hashTexels(copy.data(), bytes);
            guardKeys.emplace(hd::keyName(src), hd::keyName(marked));
          }
        }
        pieces.emplace(hd::keyName(src), std::move(img));
      }
    }
  }
  if (pieces.empty()) {
    r.error = "the disc's windows weren't read";
    return r;
  }
  std::error_code ec;
  fs::create_directories(u8path(dir), ec);
  std::ofstream manifest(u8path(dir + "/manifest.txt"), std::ios::trunc);
  if (!manifest) {
    r.error = "the folder can't be written";
    return r;
  }
  // the remake's files, read once each, and their textures decoded once each
  struct File {
    std::vector<uint8_t> bytes;
    Bntx bntx;
    bool ok = false;
  };
  std::map<std::string, std::unique_ptr<File>> files;
  std::map<std::string, hd::Image> decoded;
  // (file and name as the table has them: keys, made the player's names here)
  auto texture = [&](const char* committedFile, const char* committedName, hd::Image& out) -> bool {
    const std::string file = uiName(committedFile), name = uiName(committedName);
    auto f = files.find(file);
    if (f == files.end()) {
      auto nf = std::make_unique<File>();
      if (remake(file, nf->bytes)) {
        std::string err;
        const auto offs = findBntx(nf->bytes.data(), nf->bytes.size());
        nf->ok = !offs.empty() &&
                 parseBntx(nf->bytes.data() + offs[0], nf->bytes.size() - offs[0], nf->bntx, err);
      }
      f = files.emplace(file, std::move(nf)).first;
    }
    if (!f->second->ok) {
      return false;
    }
    const std::string id = file + ":" + name;
    if (auto d = decoded.find(id); d != decoded.end()) {
      out = d->second;
      return true;
    }
    for (const Texture& t : f->second->bntx.textures) {
      std::string err;
      if (t.name == name && decodeTexture(f->second->bntx, t, out, err)) {
        decoded.emplace(id, out);
        return true;
      }
    }
    return false;
  };
  auto write = [&](const char* key, const hd::Image& img) -> bool {
    std::vector<uint8_t> file = dds ? hd::encodeDdsBc7(img) : std::vector<uint8_t>{};
    if (file.empty()) {
      file = hd::encodePng(img);
    }
    const bool isDds = file.size() > 4 && file[0] == 'D' && file[1] == 'D' && file[2] == 'S';
    return !file.empty() && writeFileAtomic(dir + "/" + key + (isDds ? ".dds" : ".png"), file);
  };
  int count = 0, words = 0;
  const UiRow* rows = uiTable(count);
  const UiWord* wordRows = uiWords(words);
  for (int i = 0; i < count; i++) {
    const UiRow& row = rows[i];
    const int n = row.recipe == kUiBalloon || row.recipe == kUiSysShape || row.recipe == kUiSysFrame ? 4 : 1;
    hd::Image game[4];
    bool onDisc = true;
    for (int p = 0; p < n; p++) {
      const auto it = pieces.find(row.keys[p]);
      if (it == pieces.end()) {
        onDisc = false;
        break;
      }
      game[p] = it->second;
    }
    hd::Image src;
    if (!onDisc) {
      r.notOnDisc++;
    } else if (!texture(row.file, row.tex, src)) {
      for (int p = 0; p < n; p++) {
        manifest << row.keys[p] << " missing " << row.tex << '\n';
      }
      r.missing++;
    } else {
      bool ok = true;
      if (row.recipe == kUiPlate || row.recipe == kUiNamePlate || row.recipe == kUiOwn) {
        if (row.recipe != kUiOwn) {
          for (const auto& box : row.paint) {
            paintOut(src, box);
          }
        }
        if (row.crop[2] > row.crop[0] && row.crop[3] > row.crop[1]) {
          src = hd::crop(src, row.crop[0], row.crop[1], row.crop[2] - row.crop[0], row.crop[3] - row.crop[1]);
        }
      }
      if (row.recipe == kUiOwn) {
        // (rows paint[0][1] to paint[0][3] of the cut taken out, the rows either side joined; fill drawn in holes)
        if (row.paint[0][3] > row.paint[0][1]) {
          src = cutRows(src, row.paint[0][1], row.paint[0][3]);
        }
        if (row.fill != nullptr) {
          hd::Image back;
          ok = texture(row.file, row.fill, back);
          if (ok) {
            fillHoles(src, back);
          }
        }
      }
      // (a tile's colour is moved after it is cut: the remake's whole window has its frame in it too)
      const bool recolourAfter = row.recipe == kUiSysTile;
      if (row.fill != nullptr && std::strcmp(row.fill, "~game") == 0) {
        if (!recolourAfter) {
          uint8_t rgb[3];
          meanColour(game[0], rgb);
          recolour(src, rgb);
        }
      } else if (row.fill != nullptr && row.recipe != kUiNamePlate && row.recipe != kUiOwn) {
        uint8_t rgb[3];
        hd::Image from;
        if (std::strcmp(row.fill, "=game") == 0) {
          from = game[0]; // (a balloon's: its left end has the layer's colour)
          meanColour(from, rgb);
        } else if (row.fill[0] == '^') {
          ok = texture(row.file, row.fill + 1, from);
          insideColour(from, rgb);
        } else {
          ok = texture(row.file, row.fill, from);
          meanColour(from, rgb);
        }
        fillShape(src, rgb);
      }
      hd::Image made[4];
      switch (row.recipe) {
        case kUiBalloon:
          ok = ok && fitBalloon(game, src, kUiScale, row.flat, made);
          break;
        case kUiTec:
          made[0] = fitTec(game[0], src, kUiScale);
          break;
        case kUiDiary:
          made[0] = fitDiary(game[0], src, kUiScale);
          break;
        case kUiSysTile:
          made[0] = fitSysTile(game[0], src, kUiScale);
          ok = ok && made[0].w > 0;
          if (ok && row.fill != nullptr && std::strcmp(row.fill, "~game") == 0) {
            // the game's colour, lit by the remake's light (its cloth and pattern a little stronger): moving each
            // channel on its own pushed a blue's dark green up into a glare
            uint8_t rgb[3];
            meanColour(game[0], rgb);
            double mean = 0;
            for (size_t k = 0; k < made[0].px.size(); k += 4) {
              mean += lum(&made[0].px[k]);
            }
            mean /= std::max<double>(1.0, double(made[0].px.size() / 4));
            for (size_t k = 0; k < made[0].px.size(); k += 4) {
              const float d = std::clamp(1.5f * (lum(&made[0].px[k]) - float(mean)) / std::max(1.f, float(mean)), -1.f, 1.f);
              for (int c = 0; c < 3; c++) {
                const float v = d > 0 ? rgb[c] + (255.f - rgb[c]) * d * float(mean) / std::max(1.f, 255.f - float(mean))
                                      : rgb[c] * (1.f + d);
                made[0].px[k + size_t(c)] = uint8_t(std::clamp(v + 0.5f, 0.f, 255.f));
              }
            }
          }
          break;
        case kUiContain:
          made[0] = fitContain(game[0], row.flat ? unshadowMirror(src) : src, kUiScale);
          break;
        case kUiPage:
          made[0] = fitPage(src, kUiScale);
          break;
        case kUiBox:
          ok = ok && fitBox(src, made[0], made[1]);
          break;
        case kUiWaza:
          made[0] = fitWaza(src);
          ok = ok && made[0].w > 0;
          break;
        case kUiSort:
          made[0] = fitSort(src);
          ok = ok && made[0].w > 0;
          break;
        case kUiNamePlate: {
          made[0] = fitNamePlate(src);
          uint8_t rgb[3] = {0, 0, 0};
          const auto f = files.find(uiName(row.file));
          ok = ok && made[0].w > 0 && row.fill != nullptr && f != files.end() && f->second->ok &&
               materialColour(f->second->bytes.data(), f->second->bytes.size(), uiName(row.fill).c_str(), "diffuse", rgb);
          made[1].resize(4, 4);
          for (size_t k = 0; k < made[1].px.size(); k += 4) {
            made[1].px[k] = rgb[0];
            made[1].px[k + 1] = rgb[1];
            made[1].px[k + 2] = rgb[2];
            made[1].px[k + 3] = 255;
          }
          break;
        }
        case kUiSysShape:
        case kUiSysFrame:
          ok = ok && fitSysCorners(src, kUiScale, row.recipe == kUiSysFrame, made);
          break;
        case kUiStretch:
          if (row.flat < 0) {
            // (flat -1: the remake's picture turned to face the game's way, a balloon's tail on the game's side)
            hd::Image turned;
            turned.resize(src.w, src.h);
            for (int y = 0; y < src.h; y++) {
              for (int x = 0; x < src.w; x++) {
                std::memcpy(turned.at(x, y), src.at(src.w - 1 - x, y), 4);
              }
            }
            src = std::move(turned);
          }
          made[0] = fitStretch(game[0], src, kUiScale);
          break;
        case kUiWide:
          made[0] = fitWide(game[0], src, kUiScale, std::clamp(row.flat, 1, 64));
          break;
        case kUiPill:
          made[0] = fitPill(game[0], src, kUiScale);
          break;
        case kUiPlate:
          made[0] = fitPlate(game[0], src, kUiScale);
          break;
        case kUiMask:
          made[0] = fitMask(game[0], src, kUiScale);
          break;
        case kUiChannel:
          made[0] = fitChannel(game[0], src, row.flat, kUiScale);
          break;
        case kUiCell:
          ok = ok && row.crop[2] > row.crop[0] && row.crop[3] > row.crop[1];
          if (row.flat < 0) {
            // (flat -1: the remake's picture turned to face the other way: a piece the game draws mirrored)
            hd::Image turned;
            turned.resize(src.w, src.h);
            for (int y = 0; y < src.h; y++) {
              for (int x = 0; x < src.w; x++) {
                std::memcpy(turned.at(x, y), src.at(src.w - 1 - x, y), 4);
              }
            }
            src = std::move(turned);
          }
          made[0] = fitCell(game[0], src, row.crop, kUiScale);
          break;
        case kUiOwn:
          ok = ok && row.own != nullptr;
          made[0] = src;
          if (ok && std::strcmp(row.own, "log_enemy_sheet") == 0) {
            hd::Image list;
            if (texture("ui/menu/#h746f3078e5e8021f.bfres.zst", "#hd26d6ce51469a316", list)) {
              cleanTattleSheet(made[0], list);
            }
          }
          if (row.flat < 0) {
            // (flat -1 to -4: a mask texture whose shape is in one channel (R, G, B, A), the remake's material
            // colouring it: made white with that channel as its alpha, the draw tints it)
            const size_t c = size_t(std::clamp(-row.flat - 1, 0, 3));
            for (size_t i = 0; i < made[0].px.size(); i += 4) {
              const uint8_t a = made[0].px[i + c];
              made[0].px[i] = made[0].px[i + 1] = made[0].px[i + 2] = 255;
              made[0].px[i + 3] = a;
            }
          }
          break;
        default:
          made[0] = fitNine(game[0], src, kUiScale);
          break;
      }
      if (ok && row.flat > 0 && row.recipe != kUiBalloon && row.recipe != kUiNine && row.recipe != kUiContain &&
          row.recipe != kUiWide && row.recipe != kUiChannel) {
        flattenInside(made[0], 6 * kUiScale);
      }
      // (the page's, the moves panel's, the sort window's, the name plate's and the boxes' pictures are Paper Cut's
      // own: by their own names, which no texture pack key matches)
      const int outputs = row.recipe == kUiBox || row.recipe == kUiNamePlate ? 2 : n;
      for (int p = 0; p < outputs; p++) {
        const char* name = row.recipe == kUiPage   ? kUiPageName
                           : row.recipe == kUiWaza ? kUiWazaName
                           : row.recipe == kUiSort ? kUiSortName
                           : row.recipe == kUiNamePlate ? (p == 0 ? kUiNameName : kUiNameTextName)
                           : row.recipe == kUiBox  ? (p == 0 ? kUiBoxName : kUiBoxDotsName)
                           : row.recipe == kUiOwn && row.own != nullptr ? row.own
                                                   : row.keys[p];
        if (ok && write(name, made[p])) {
          manifest << name << " done " << row.tex << '\n';
          r.made++;
        } else {
          manifest << name << " fail " << row.tex << '\n';
          r.failed++;
        }
      }
    }
    if (progress && !progress(i + 1, count + words)) {
      r.error = "stopped";
      break;
    }
  }
  // the lettering: each of the game's words, letters and digits written in the remake's font, coloured as its
  // style says, fitted whole into the game piece's outline
  std::map<std::string, std::unique_ptr<Font>> fonts;
  // a word's text: as the row has it, or "@<file under msg/>#<label>", the remake's own wording read from its
  // message file here (none of the remake's text is in Paper Cut); "" when the file or the label is missing
  std::map<std::string, std::map<std::string, std::string>> msgFiles;
  auto wordText = [&](const char* committed) -> std::string {
    if (committed[0] != '@') {
      return committed;
    }
    const std::string named = uiName(committed); // (the file and label are keys in the table)
    const char* text = named.c_str();
    const char* hash = std::strchr(text, '#');
    if (hash == nullptr) {
      return {};
    }
    const std::string file(text + 1, hash);
    auto m = msgFiles.find(file);
    if (m == msgFiles.end()) {
      std::vector<uint8_t> bytes;
      std::map<std::string, std::string> labels;
      if (remake("msg/" + file, bytes) || remake("msg/" + file + ".zst", bytes)) {
        msbtTexts(bytes, labels);
      }
      m = msgFiles.emplace(file, std::move(labels)).first;
    }
    // ("#<label>:<n>": the label's line n alone, counted from 0)
    std::string label = hash + 1;
    int line = -1;
    if (const size_t colon = label.rfind(':'); colon != std::string::npos) {
      line = std::atoi(label.c_str() + colon + 1);
      label.resize(colon);
    }
    const auto t = m->second.find(label);
    if (t == m->second.end()) {
      return {};
    }
    if (line < 0) {
      return t->second;
    }
    size_t at = 0;
    for (int n = 0; n < line && at != std::string::npos; n++) {
      at = t->second.find('\n', at);
      at = at == std::string::npos ? at : at + 1;
    }
    if (at == std::string::npos) {
      return {};
    }
    const size_t end = t->second.find('\n', at);
    return t->second.substr(at, end == std::string::npos ? std::string::npos : end - at);
  };
  for (int j = 0; j < words && r.error.empty(); j++) {
    // (Nice's and Great's letters twice: the second time in the guards' colours, under the name of the guards' copy
    // of the letter, guardKeys: battle_damage.c draws a guard's rating from that copy)
    const int guardStyle = wordRows[j].style == kWsNice ? kWsGuard : wordRows[j].style == kWsGreat ? kWsSuperguard : -1;
    for (int pass = 0; pass < (guardStyle >= 0 ? 2 : 1); pass++) {
      UiWord w = wordRows[j];
      std::string outKey = w.key;
      if (pass == 1) {
        const auto g = guardKeys.find(w.key);
        if (g == guardKeys.end()) {
          break;
        }
        w.style = guardStyle;
        outKey = g->second;
      }
      const UiWordStyle& st = uiWordStyle(w.style);
      // (an own word: a blank piece of its size stands in for the game's)
      hd::Image ownPiece;
      if (w.ownW > 0 && w.ownH > 0) {
        ownPiece.resize(w.ownW, w.ownH);
      }
      const auto it = ownPiece.w > 0 ? pieces.end() : pieces.find(w.key);
      if (ownPiece.w == 0 && it == pieces.end()) {
        r.notOnDisc++;
      } else {
        auto f = fonts.find(st.font);
        if (f == fonts.end()) {
          auto nf = std::make_unique<Font>();
          std::vector<uint8_t> bytes;
          std::string err;
          if (!remake(st.font, bytes) || !parseFont(std::move(bytes), *nf, err)) {
            nf.reset();
          }
          f = fonts.emplace(st.font, std::move(nf)).first;
        }
        const hd::Image& game = ownPiece.w > 0 ? ownPiece : it->second;
        hd::Image back, fillRamp, edgeRamp;
        uint8_t fillRgb[3] = {255, 255, 255}, edgeRgb[3] = {0, 0, 0};
        bool ok = f->second != nullptr;
        if (ok && st.back != nullptr) {
          ok = st.file != nullptr && texture(st.file, st.back, back);
        }
        auto colourOf = [&](const char* spec, hd::Image& ramp, uint8_t rgb[3]) -> bool {
          if (spec == nullptr) {
            return true;
          }
          if (std::strcmp(spec, "=light") == 0 || std::strcmp(spec, "=dark") == 0) {
            toneColour(game, spec[1] == 'l', rgb);
            return true;
          }
          if (std::strcmp(spec, "=back") == 0) {
            if (back.w == 0) {
              return false;
            }
            meanColour(back, rgb);
            for (int c = 0; c < 3; c++) {
              rgb[c] = uint8_t(float(rgb[c]) * 0.45f);
            }
            return true;
          }
          if (spec[0] == '#' && spec[1] != 'h') { // ("#rrggbb"; "#h...": a texture's name kept as a key)
            const unsigned long v = std::strtoul(spec + 1, nullptr, 16);
            rgb[0] = uint8_t(v >> 16);
            rgb[1] = uint8_t(v >> 8);
            rgb[2] = uint8_t(v);
            return true;
          }
          return st.file != nullptr && texture(st.file, spec, ramp);
        };
        ok = ok && colourOf(st.fill, fillRamp, fillRgb) && colourOf(st.edge, edgeRamp, edgeRgb);
        // (cells: each character its own line, fitted into its own even cell of the piece)
        const std::string said = wordText(w.text);
        const std::u32string text = utf32(said.c_str());
        ok = ok && !text.empty();
        const int cells = w.cells > 0 ? w.cells : 1;
        std::vector<FontLine> lines(w.cells > 0 ? text.size() : 1);
        for (size_t c = 0; ok && c < lines.size(); c++) {
          ok = drawLine(*f->second, w.cells > 0 ? text.substr(c, 1) : text, lines[c]);
        }
        ok = ok && (w.cells <= 0 || int(text.size()) == cells) && game.w >= cells;
        if (!ok) {
          manifest << outKey << " missing " << st.font << '\n';
          r.missing++;
        } else {
          hd::Image made;
          if (w.cells <= 0) {
            hd::Image word = colourLine(lines[0], fillRamp, fillRgb, edgeRamp, edgeRgb, st.thick * lines[0].h / 100);
            if (back.w > 0) {
              word = onBack(back, word, st.pad);
            }
            made = fitContain(game, word, kUiScale);
          } else {
            made.resize(game.w * kUiScale, game.h * kUiScale);
            for (int c = 0; c < cells; c++) {
              const int x0 = game.w * c / cells, x1 = game.w * (c + 1) / cells;
              const hd::Image cellGame = hd::crop(game, x0, 0, x1 - x0, game.h);
              const hd::Image glyph =
                  colourLine(lines[size_t(c)], fillRamp, fillRgb, edgeRamp, edgeRgb, st.thick * lines[size_t(c)].h / 100);
              const hd::Image cell = fitContain(cellGame, glyph, kUiScale);
              for (int y = 0; y < cell.h && y < made.h; y++) {
                for (int x = 0; x < cell.w && x0 * kUiScale + x < made.w; x++) {
                  std::memcpy(made.at(x0 * kUiScale + x, y), cell.at(x, y), 4);
                }
              }
            }
          }
          if (made.w > 0 && write(outKey.c_str(), made)) {
            manifest << outKey << " done " << st.font << '\n';
            r.made++;
          } else {
            manifest << outKey << " fail " << st.font << '\n';
            r.failed++;
          }
        }
      }
    }
    if (progress && !progress(count + j + 1, count + words)) {
      r.error = "stopped";
      break;
    }
  }
  // the Journal's world map (remake_worldmap.inc): the remake's own pictures, each made at its size there (Paper
  // Cut draws them where the remake's map puts them: port/src/aurora/remake_worldmap_aurora.c). A file the remake
  // folder lacks (an older dump) leaves them out: the game's map is drawn
  if (r.error.empty()) {
    struct WorldMapPic {
      const char *id, *file, *tex;
      int w, h;
      int cut[4]; // (WM_CUT: the part of the remake's picture; all 0: the whole)
    };
    static const WorldMapPic kWorldMap[] = {
#define WM_PIC(id, file, tex, w, h) {#id, file, tex, w, h, {0, 0, 0, 0}},
#define WM_CUT(id, file, tex, w, h, x0, y0, x1, y1) {#id, file, tex, w, h, {x0, y0, x1, y1}},
#include "remake_worldmap.inc"
#undef WM_CUT
#undef WM_PIC
    };
    for (const WorldMapPic& pic : kWorldMap) {
      const std::string name = std::string(kUiWorldMapPrefix) + pic.id;
      hd::Image src;
      if (!texture(pic.file, pic.tex, src)) {
        manifest << name << " missing " << pic.tex << '\n';
        r.missing++;
        continue;
      }
      const bool cut = pic.cut[2] > pic.cut[0] && pic.cut[3] > pic.cut[1];
      const hd::Image made =
          warp(src, pic.w, pic.h, linear(0.f, float(pic.w), cut ? float(pic.cut[0]) : 0.f, cut ? float(pic.cut[2]) : float(src.w)),
               linear(0.f, float(pic.h), cut ? float(pic.cut[1]) : 0.f, cut ? float(pic.cut[3]) : float(src.h)));
      if (write(name.c_str(), made)) {
        manifest << name << " done " << pic.tex << '\n';
        r.made++;
      } else {
        manifest << name << " fail " << pic.tex << '\n';
        r.failed++;
      }
    }
  }
  manifest.flush();
  return r;
}

} // namespace rtex
