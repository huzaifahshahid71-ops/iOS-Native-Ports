// Remake Wardrobe tint (remake_tint.h): the Wardrobe's colours on the remake's character models, recoloured in memory
// from the player's own remake textures. The part rules are remake_tint_table.inc; the colour moves as cosmetics.cpp
// moves the GameCube's (the hue turned, the saturation scaled, the lightness offset with the dark edges kept), so a
// part keeps the remake's shading and highlights in its new colour. Nothing is written to disk.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "remake_tint.h"

#include "remake_tex.h"

#include "port/cosmetics.h"
#include "port/remake_names.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <array>
#include <map>
#include <memory>
#include <set>
#include <unordered_map>
#include <vector>

namespace rtint {
namespace {

#define TLOG(...) (std::printf("[remake3d] tint: " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

struct Hsl {
  float h, s, l; // h in degrees
};

struct Region {
  const char* model;
  int slot;
  float hue, half, soft, satMin, lMin, lMax;
  Hsl ref;
  const char* only;
  const char* never;
  const char* differs;
  float satMax;
  bool grey; // a part of no colour of its own: the new colour's hue and saturation whole, its shading kept
};
struct Ink {
  const char* model;
  int slot;
  float lMax, band, step;
  const char* never;
  const char* seeds; // the model's own ink colours ("r,g,b;r,g,b"): a line starts only near one ("": any dark)
};

#define REGION(m, s, hu, ha, so, sm, lmin, lmax, rh, rs, rl, on, nv, df, smax)                                        \
  Region{m, s, hu, ha, so, sm, lmin, lmax, Hsl{rh, rs, rl}, on, nv, df, smax, false},
#define GREY(m, s, lmin, lmax, smax, rl, on, nv)                                                                       \
  Region{m, s, 0.f, 180.f, 0.f, 0.f, lmin, lmax, Hsl{0.f, 0.f, rl}, on, nv, "", smax, true},
#define INK(m, s, l, b, st, nv, sd)
const Region kRegions[] = {
#include "remake_tint_table.inc"
};
#undef REGION
#undef GREY
#undef INK
#define REGION(m, s, hu, ha, so, sm, lmin, lmax, rh, rs, rl, on, nv, df, smax)
#define GREY(m, s, lmin, lmax, smax, rl, on, nv)
#define INK(m, s, l, b, st, nv, sd) Ink{m, s, l, b, st, nv, sd},
const Ink kInks[] = {
#include "remake_tint_table.inc"
};
#undef REGION
#undef GREY
#undef INK

// ---------------------------------------------------------------------------- colour (as cosmetics.cpp's) ---

Hsl toHsl(float r, float g, float b) {
  const float mx = std::max(r, std::max(g, b)), mn = std::min(r, std::min(g, b));
  Hsl o{0.f, 0.f, (mx + mn) * 0.5f};
  const float d = mx - mn;
  if (d > 1e-5f) {
    o.s = o.l > 0.5f ? d / (2.f - mx - mn) : d / (mx + mn);
    if (mx == r) {
      o.h = (g - b) / d + (g < b ? 6.f : 0.f);
    } else if (mx == g) {
      o.h = (b - r) / d + 2.f;
    } else {
      o.h = (r - g) / d + 4.f;
    }
    o.h *= 60.f;
  }
  return o;
}

float hueToRgb(float p, float q, float t) {
  t -= std::floor(t);
  if (t < 1.f / 6.f) {
    return p + (q - p) * 6.f * t;
  }
  if (t < 0.5f) {
    return q;
  }
  if (t < 2.f / 3.f) {
    return p + (q - p) * (2.f / 3.f - t) * 6.f;
  }
  return p;
}

void toRgb(const Hsl& c, float* rgb) {
  if (c.s <= 1e-5f) {
    rgb[0] = rgb[1] = rgb[2] = c.l;
    return;
  }
  const float q = c.l < 0.5f ? c.l * (1.f + c.s) : c.l + c.s - c.l * c.s;
  const float p = 2.f * c.l - q;
  const float h = c.h / 360.f;
  rgb[0] = hueToRgb(p, q, h + 1.f / 3.f);
  rgb[1] = hueToRgb(p, q, h);
  rgb[2] = hueToRgb(p, q, h - 1.f / 3.f);
}

float hueDelta(float a, float b) {
  float d = std::fmod(a - b, 360.f);
  if (d > 180.f) {
    d -= 360.f;
  } else if (d < -180.f) {
    d += 360.f;
  }
  return d;
}

float ramp(float x, float from, float to) { return std::clamp((x - from) / (to - from), 0.f, 1.f); }

float weight(const Region& r, const Hsl& p) {
  const float dh = std::fabs(hueDelta(p.h, r.hue));
  const float wh = r.grey ? 1.f : 1.f - ramp(dh, r.half, r.half + r.soft);
  if (wh <= 0.f) {
    return 0.f;
  }
  const float wl = r.lMax < 1.f ? 1.f - ramp(p.l, r.lMax, r.lMax + 0.04f) : 1.f;
  const float ws = r.satMax < 1.f ? 1.f - ramp(p.s, r.satMax, r.satMax + 0.08f) : 1.f;
  return wh * wl * ws * ramp(p.s, r.satMin - 0.1f, r.satMin) * ramp(p.l, r.lMin - 0.06f, r.lMin);
}

Hsl shift(const Region& r, const Hsl& p, const Hsl& to) {
  const float moved = std::clamp(to.l + (p.l - r.ref.l) * 0.8f, 0.f, 1.f);
  const float keep = 1.f - ramp(p.l, 0.2f, 0.45f);
  Hsl o;
  if (r.grey) {
    return Hsl{to.h, to.s, std::min(moved, moved + (p.l - moved) * keep)};
  }
  o.h = to.h + hueDelta(p.h, r.ref.h) * 0.25f;
  o.s = std::clamp(to.s * (0.7f + 0.3f * std::min(p.s / r.ref.s, 1.5f)), 0.f, 1.f);
  o.l = std::min(moved, moved + (p.l - moved) * keep);
  return o;
}

Hsl rgbHsl(int rgb) {
  return toHsl(float((rgb >> 16) & 255) / 255.f, float((rgb >> 8) & 255) / 255.f, float(rgb & 255) / 255.f);
}

// ---------------------------------------------------------------------------------------------- the rules ---

// a row's model path's code ("character/pera/MAR" -> "MAR")
std::string codeOf(const std::string& rowModel) {
  const size_t s = rowModel.find_last_of('/');
  return s == std::string::npos ? rowModel : rowModel.substr(s + 1);
}

// a texture's name begins with one of the ';'-separated prefixes (its full name, or the short one after its first
// '_': "<code>_Eye.001" in a material is "Eye.001" in the set)
// a list's entries: "Prefix" (the texture whole) or "Prefix@x0,y0,x1,y1" (a box of it, 0..1 across and down)
struct Entry {
  std::string prefix;
  bool box = false;
  float x0 = 0.f, y0 = 0.f, x1 = 1.f, y1 = 1.f;
};
// (the table's lists hold the remake's names as keys: made names again here, parsed again while they aren't known)
const std::vector<Entry>& entries(const char* list) {
  static std::unordered_map<const char*, std::pair<bool, std::vector<Entry>>> parsed;
  auto it = parsed.find(list);
  if (it != parsed.end() && it->second.first) {
    return it->second.second;
  }
  const char* names = list != nullptr ? rtNameOf(list) : "";
  std::vector<Entry> out;
  for (const char* p = names != nullptr ? names : ""; *p != '\0';) {
    const char* e = std::strchr(p, ';');
    const std::string one = e != nullptr ? std::string(p, size_t(e - p)) : std::string(p);
    p = e != nullptr ? e + 1 : p + one.size();
    if (one.empty()) {
      continue;
    }
    Entry en;
    const size_t at = one.find('@');
    en.prefix = one.substr(0, at);
    if (at != std::string::npos) {
      en.box = std::sscanf(one.c_str() + at + 1, "%f,%f,%f,%f", &en.x0, &en.y0, &en.x1, &en.y1) == 4;
    }
    out.push_back(en);
  }
  auto& slot = parsed[list];
  slot.first = !rtNameHasKey(names);
  slot.second = std::move(out);
  return slot.second;
}

bool prefixed(const std::string& name, const std::string& p) {
  const size_t u = name.find('_');
  const std::string alt = u == std::string::npos ? name : name.substr(u + 1);
  return !p.empty() && (name.compare(0, p.size(), p) == 0 || alt.compare(0, p.size(), p) == 0);
}

// a texture's name begins with one of the list's whole entries (its full name, or the short one after its first
// '_': "<code>_Eye.001" in a material is "Eye.001" in the set)
bool named(const std::string& name, const char* list) {
  for (const Entry& e : entries(list)) {
    if (!e.box && prefixed(name, e.prefix)) {
      return true;
    }
  }
  return false;
}

// the list's boxes on texture name
std::vector<const Entry*> boxes(const std::string& name, const char* list) {
  std::vector<const Entry*> out;
  for (const Entry& e : entries(list)) {
    if (e.box && prefixed(name, e.prefix)) {
      out.push_back(&e);
    }
  }
  return out;
}

bool inBox(const std::vector<const Entry*>& b, float u, float v) {
  for (const Entry* e : b) {
    if (u >= e->x0 && u < e->x1 && v >= e->y0 && v < e->y1) {
      return true;
    }
  }
  return false;
}

// the model's own ink colours ("r,g,b;r,g,b")
std::vector<std::array<int, 3>> seedColours(const char* list) {
  std::vector<std::array<int, 3>> out;
  for (const Entry& e : entries(list)) {
    std::array<int, 3> c{};
    if (std::sscanf(e.prefix.c_str(), "%d,%d,%d", &c[0], &c[1], &c[2]) == 3) {
      out.push_back(c);
    }
  }
  return out;
}

bool tinting() {
  static const bool on = [] {
    const char* e = std::getenv("TTYD_REMAKE_TINT");
    return e == nullptr || e[0] != '0';
  }();
  return on;
}

// ------------------------------------------------------------ the remake's alternate sets (Mario's emblems) ---

struct AltSet {
  std::vector<uint8_t> raw;
  std::vector<rtex::Bntx> bntx;
  std::unordered_map<std::string, std::unique_ptr<hd::Image>> decoded; // (null: not in the set)
};
std::map<std::string, std::unique_ptr<AltSet>> sAlt;

// texture `name` of the set "<rowModel>.<letter>.bntx.zst", decoded once (nullptr: no such set or texture)
const hd::Image* altImage(const std::string& root, const std::string& rowModel, const char* letter,
                          const std::string& name) {
  const std::string path = root + "/" + rtNameOf(rowModel.c_str()) + "." + letter + ".bntx.zst";
  auto it = sAlt.find(path);
  if (it == sAlt.end()) {
    auto a = std::make_unique<AltSet>();
    if (rtex::readFile(path, a->raw)) {
      for (size_t off : rtex::findBntx(a->raw.data(), a->raw.size())) {
        rtex::Bntx b;
        std::string err;
        if (rtex::parseBntx(a->raw.data() + off, a->raw.size() - off, b, err)) {
          a->bntx.push_back(b);
        }
      }
    }
    if (a->bntx.empty()) {
      TLOG("no set %s.%s: its parts are found by colour alone", rowModel.c_str(), letter);
    }
    it = sAlt.emplace(path, std::move(a)).first;
  }
  AltSet& a = *it->second;
  auto d = a.decoded.find(name);
  if (d != a.decoded.end()) {
    return d->second.get();
  }
  std::unique_ptr<hd::Image> im;
  const size_t u = name.find('_');
  const std::string alt = u == std::string::npos ? name : name.substr(u + 1);
  for (int pass = 0; pass < 2 && !im; pass++) {
    const std::string& want = pass == 0 ? name : alt;
    for (const auto& b : a.bntx) {
      for (const auto& t : b.textures) {
        if (t.name != want || im) {
          continue;
        }
        auto one = std::make_unique<hd::Image>();
        std::string err;
        if (rtex::decodeTexture(b, t, *one, err)) {
          if (t.format == 0x0B01) {
            // (as remake_3d.cpp's texture(): an uncompressed colour encoded for the screen)
            for (size_t k = 0; k + 3 < one->px.size(); k += 4) {
              for (int c = 0; c < 3; c++) {
                const float l = float(one->px[k + size_t(c)]) / 255.0f;
                const float s = l <= 0.0031308f ? l * 12.92f : 1.055f * std::pow(l, 1.0f / 2.4f) - 0.055f;
                one->px[k + size_t(c)] = uint8_t(std::clamp(int(s * 255.0f + 0.5f), 0, 255));
              }
            }
          }
          im = std::move(one);
        }
      }
    }
  }
  const hd::Image* r = im.get();
  a.decoded.emplace(name, std::move(im));
  return r;
}

// ------------------------------------------------------------------------------------------------ the ink ---

// the outline's weight for each texel of px (w x h RGBA; 0 none): ink 1, the blend beside it as near as it is
std::vector<float> inkWeights(const Ink& k, const std::vector<uint8_t>& px, int w, int h) {
  const size_t n = size_t(w) * size_t(h);
  std::vector<float> out(n, 0.f);
  std::vector<int> depth(n, -1);
  std::vector<uint8_t> seed(n * 3, 0);
  std::vector<size_t> q;
  auto clear = [&](size_t i) { return px[i * 4 + 3] < 128; };
  auto light = [&](size_t i) {
    const uint8_t* p = &px[i * 4];
    const int mx = std::max(p[0], std::max(p[1], p[2])), mn = std::min(p[0], std::min(p[1], p[2]));
    return float(mx + mn) / 510.f;
  };
  auto dist = [&](size_t i, const uint8_t* s) {
    const uint8_t* p = &px[i * 4];
    const float dr = float(p[0]) - s[0], dg = float(p[1]) - s[1], db = float(p[2]) - s[2];
    return std::sqrt(dr * dr + dg * dg + db * db);
  };
  // 1. the silhouette: an opaque texel beside a clear one (or the edge), dark enough to be ink, and near one of the
  //    model's own ink colours when it lists them (Mario's: not the hammer's wood-brown line in his pose pictures)
  const std::vector<std::array<int, 3>> seeds = seedColours(k.seeds);
  auto inkColour = [&](size_t i) {
    if (seeds.empty()) {
      return true;
    }
    for (const auto& c : seeds) {
      const uint8_t s[3] = {uint8_t(c[0]), uint8_t(c[1]), uint8_t(c[2])};
      if (dist(i, s) < 24.f) {
        return true;
      }
    }
    return false;
  };
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      const size_t i = size_t(y) * size_t(w) + size_t(x);
      if (clear(i) || light(i) >= k.lMax || !inkColour(i)) {
        continue;
      }
      const bool edge = x == 0 || y == 0 || x == w - 1 || y == h - 1 || clear(i - 1) || clear(i + 1) ||
                        clear(i - size_t(w)) || clear(i + size_t(w));
      if (edge) {
        depth[i] = 0;
        std::memcpy(&seed[i * 3], &px[i * 4], 3);
        q.push_back(i);
      }
    }
  }
  // 2. inward over the ink's own colour, as deep as the line is thick
  const int band = std::max(2, int(std::lround(k.band * float(std::max(w, h)))));
  for (size_t at = 0; at < q.size(); at++) {
    const size_t i = q[at];
    if (depth[i] >= band - 1) {
      continue;
    }
    const int x = int(i % size_t(w)), y = int(i / size_t(w));
    const int nx[4] = {x - 1, x + 1, x, x}, ny[4] = {y, y, y - 1, y + 1};
    for (int d = 0; d < 4; d++) {
      if (nx[d] < 0 || ny[d] < 0 || nx[d] >= w || ny[d] >= h) {
        continue;
      }
      const size_t j = size_t(ny[d]) * size_t(w) + size_t(nx[d]);
      if (depth[j] >= 0 || clear(j) || dist(j, &seed[i * 3]) >= k.step) {
        continue;
      }
      depth[j] = depth[i] + 1;
      std::memcpy(&seed[j * 3], &seed[i * 3], 3);
      q.push_back(j);
    }
  }
  // 3. the ink whole; an opaque texel beside it as much as it is near the ink's colour; the soft rim outside it
  //    (partly clear texels) whole
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      const size_t i = size_t(y) * size_t(w) + size_t(x);
      if (depth[i] >= 0) {
        out[i] = 1.f;
        continue;
      }
      if (px[i * 4 + 3] == 0) {
        continue;
      }
      const int nx[4] = {x - 1, x + 1, x, x}, ny[4] = {y, y, y - 1, y + 1};
      for (int d = 0; d < 4; d++) {
        if (nx[d] < 0 || ny[d] < 0 || nx[d] >= w || ny[d] >= h) {
          continue;
        }
        const size_t j = size_t(ny[d]) * size_t(w) + size_t(nx[d]);
        if (depth[j] < 0) {
          continue;
        }
        out[i] = clear(i) ? 1.f : std::clamp(1.f - (dist(i, &seed[j * 3]) - k.step) / 60.f, 0.f, 1.f);
        break;
      }
    }
  }
  return out;
}

// ------------------------------------------------------------------------------------- the rules of a draw ---

// a rule's model is the code, or a family of them ("YOSB*": Yoshi in each of his colours); either may hold keys
bool modelIs(const std::string& codeIn, const char* modelIn) {
  const std::string code = rtNameOf(codeIn.c_str());
  const char* model = rtNameOf(modelIn);
  const size_t m = std::strlen(model);
  if (m > 0 && model[m - 1] == '*') {
    return code.compare(0, m - 1, model, m - 1) == 0;
  }
  return code == model;
}

// the code as the table and the logs name it: the table's key where a rule names it so
std::string shownCode(const std::string& code) {
  if (rtNameHasKey(code.c_str())) {
    return code;
  }
  for (const Region& r : kRegions) {
    if (rtNameHasKey(r.model) && modelIs(code, r.model)) {
      return r.model;
    }
  }
  for (const Ink& k : kInks) {
    if (rtNameHasKey(k.model) && modelIs(code, k.model)) {
      return k.model;
    }
  }
  return code;
}

bool outlineSlot(int s) { return s >= PORT_COSMETIC_MARIO_OUTLINE && s <= PORT_COSMETIC_YOSHI_OUTLINE; }

// the generic rule of a slot no rule of the model's covers: the GameCube part's own region (cosmetics.cpp), its
// hue a little wider and its saturation a little lower for the remake's painted shading (never the eyes, mouths
// or the title shadow); an outline slot's, the usual ink. nullptr: none (a slot of no model's part)
const Region* genericRegion(int s) {
  static std::unique_ptr<Region> made[kSlots];
  static bool tried[kSlots];
  if (s < 0 || s >= kSlots || outlineSlot(s)) {
    return nullptr;
  }
  if (!tried[s]) {
    tried[s] = true;
    float v[PORT_COSMETIC_PART_N];
    if (portCosmeticsSlotPart(s, v) != 0) {
      const bool grey = v[10] != 0.f;
      made[s] = std::make_unique<Region>(Region{"*", s, v[0], grey ? 180.f : v[1] + 4.f, v[2], v[3] * 0.8f, v[4],
                                                v[5], Hsl{v[6], v[7], v[8]}, "", "Eye;#hc9c371f95c92bc7c;Title", "", v[9],
                                                grey});
    }
  }
  return made[s].get();
}
const Ink* genericInk(int s) {
  static const Ink ink{"*", -1, 0.3f, 0.07f, 18.f, "Eye;#hc9c371f95c92bc7c;Title;Shadow", ""};
  static std::unique_ptr<Ink> made[kSlots];
  if (s < 0 || s >= kSlots || !outlineSlot(s)) {
    return nullptr;
  }
  if (!made[s]) {
    made[s] = std::make_unique<Ink>(ink);
    made[s]->slot = s;
  }
  return made[s].get();
}

// the rules a draw of the model `code` in colours wears: the model's own for each slot it has them for, the
// generic rule for every other slot set (logged once for the model and slot: the remake's model wears it, never
// the GameCube's)
// ($TTYD_REMAKE_TINT_GENERIC=1, tests: every slot by the generic rule, the table's rules left out)
void rulesFor(const std::string& code, const int* colours, std::vector<const Region*>& regions,
              std::vector<const Ink*>& inks) {
  static const bool genericOnly = [] {
    const char* e = std::getenv("TTYD_REMAKE_TINT_GENERIC");
    return e != nullptr && e[0] == '1';
  }();
  for (int s = 0; s < kSlots; s++) {
    if (colours[s] < 0) {
      continue;
    }
    bool ruled = false;
    for (const Region& r : kRegions) {
      if (!genericOnly && r.slot == s && modelIs(code, r.model)) {
        regions.push_back(&r);
        ruled = true;
      }
    }
    for (const Ink& k : kInks) {
      if (!genericOnly && k.slot == s && modelIs(code, k.model)) {
        inks.push_back(&k);
        ruled = true;
      }
    }
    if (ruled) {
      continue;
    }
    const Region* g = genericRegion(s);
    const Ink* gi = genericInk(s);
    if (g != nullptr) {
      regions.push_back(g);
    }
    if (gi != nullptr) {
      inks.push_back(gi);
    }
    static std::set<std::string> logged;
    if (logged.insert(code + "/" + std::to_string(s)).second) {
      if (g != nullptr || gi != nullptr) {
        TLOG("warning: %s has no rule for Wardrobe slot %d (%s): the generic rule (by the GameCube part's colour) "
             "tints the remake's model",
             shownCode(code).c_str(), s, portCosmeticsSlotLabel(s));
      } else {
        TLOG("warning: %s has no rule for Wardrobe slot %d (%s) and no part to find it by: the remake's model "
             "without it",
             shownCode(code).c_str(), s, portCosmeticsSlotLabel(s));
      }
    }
  }
}

} // namespace

bool covers(const std::string& rowModel, const int* colours) {
  if (!tinting()) {
    return false;
  }
  // (every slot is worn on the remake's model: a slot with no rule of its own takes the generic one, logged once)
  std::vector<const Region*> regions;
  std::vector<const Ink*> inks;
  rulesFor(codeOf(rowModel), colours, regions, inks);
  return true;
}

std::string key(const std::string& rowModel, const int* colours) {
  std::vector<const Region*> regions;
  std::vector<const Ink*> inks;
  rulesFor(codeOf(rowModel), colours, regions, inks);
  std::string k;
  char one[24];
  auto add = [&](int s) {
    if (s >= 0 && s < kSlots && colours[s] >= 0) {
      std::snprintf(one, sizeof(one), "%d:%06X,", s, unsigned(colours[s]));
      if (k.find(one) == std::string::npos) {
        k += one;
      }
    }
  };
  for (const Region* r : regions) {
    add(r->slot);
  }
  for (const Ink* i : inks) {
    add(i->slot);
  }
  return k;
}

bool apply(const std::string& root, const std::string& rowModel, const std::string& name, std::vector<uint8_t>& rgba,
           int w, int h, const int* colours) {
  const std::string code = codeOf(rowModel);
  const size_t n = size_t(w) * size_t(h);
  if (w <= 0 || h <= 0 || rgba.size() < n * 4) {
    return false;
  }
  std::vector<const Region*> all;
  std::vector<const Ink*> inks;
  rulesFor(code, colours, all, inks);
  std::vector<const Region*> regions;
  for (const Region* r : all) {
    if (!named(name, r->never) && (r->only[0] == '\0' || named(name, r->only) || !boxes(name, r->only).empty())) {
      regions.push_back(r);
    }
  }
  const Ink* ink = nullptr;
  for (const Ink* k : inks) {
    if (!named(name, k->never)) {
      ink = k;
    }
  }
  if (regions.empty() && ink == nullptr) {
    return false;
  }
  const std::vector<uint8_t> was = rgba;
  bool changed = false;
  std::vector<int> which(n, -1); // (each texel's part: its index in regions, -1 none)
  if (!regions.empty()) {
    std::vector<Hsl> hsl(n);
    for (size_t i = 0; i < n; i++) {
      hsl[i] = toHsl(float(was[i * 4]) / 255.f, float(was[i * 4 + 1]) / 255.f, float(was[i * 4 + 2]) / 255.f);
    }
    std::vector<float> best(n, 0.f);
    std::vector<Hsl> from(n); // (the colour the winning part moves from: the texel's, or the model's own set's)
    for (size_t ri = 0; ri < regions.size(); ri++) {
      const Region& r = *regions[ri];
      const hd::Image* alt = nullptr;
      const hd::Image* own = nullptr;
      if (r.differs[0] != '\0') {
        alt = altImage(root, rowModel, r.differs, name);
        if (alt == nullptr || alt->w <= 0 || alt->h <= 0) {
          continue; // (not in the set: the part isn't on this texture)
        }
        // the model's own set ("<model>.M"): the part is where it differs from the alternate one, and moves from its
        // colour, whichever set is drawn (Mario's emblem rows draw MAR.L, MAR.W or MAR.WL: the Wardrobe's colour
        // still wins over the emblem's there, as on the GameCube)
        own = altImage(root, rowModel, "M", name);
        if (own != nullptr && (own->w <= 0 || own->h <= 0)) {
          own = nullptr;
        }
      }
      // (only a box of the texture: Peach's crown on her hair's texture; or never a box of it)
      const bool whole = r.only[0] == '\0' || named(name, r.only);
      const std::vector<const Entry*> onlyBox = whole ? std::vector<const Entry*>{} : boxes(name, r.only);
      const std::vector<const Entry*> neverBox = boxes(name, r.never);
      for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
          const size_t i = size_t(y) * size_t(w) + size_t(x);
          if (was[i * 4 + 3] == 0) {
            continue;
          }
          const float u = (float(x) + 0.5f) / float(w), v = (float(y) + 0.5f) / float(h);
          if ((!whole && !inBox(onlyBox, u, v)) || inBox(neverBox, u, v)) {
            continue;
          }
          const uint8_t* px = &was[i * 4];
          Hsl hp = hsl[i];
          if (own != nullptr) {
            px = own->at(std::min(x * own->w / w, own->w - 1), std::min(y * own->h / h, own->h - 1));
            hp = toHsl(float(px[0]) / 255.f, float(px[1]) / 255.f, float(px[2]) / 255.f);
          }
          float wt = weight(r, hp);
          if (wt <= 0.f) {
            continue;
          }
          if (alt != nullptr) {
            // (the alternate set at the same place: the drawn texture may be scaled or padded from the set's size)
            const int ax = std::min(x * alt->w / w, alt->w - 1), ay = std::min(y * alt->h / h, alt->h - 1);
            const uint8_t* o = alt->at(ax, ay);
            const int d =
                std::abs(int(px[0]) - int(o[0])) + std::abs(int(px[1]) - int(o[1])) + std::abs(int(px[2]) - int(o[2]));
            wt *= ramp(float(d), 20.f, 50.f);
          }
          if (wt > best[i]) {
            best[i] = wt;
            which[i] = int(ri);
            from[i] = hp;
          }
        }
      }
    }
    std::vector<Hsl> to(regions.size());
    for (size_t ri = 0; ri < regions.size(); ri++) {
      to[ri] = rgbHsl(colours[regions[ri]->slot]);
    }
    for (size_t i = 0; i < n; i++) {
      if (which[i] < 0) {
        continue;
      }
      float rgb[3];
      toRgb(shift(*regions[size_t(which[i])], from[i], to[size_t(which[i])]), rgb);
      const float wt = best[i];
      for (int c = 0; c < 3; c++) {
        const float v = float(was[i * 4 + size_t(c)]) * (1.f - wt) + rgb[c] * 255.f * wt;
        rgba[i * 4 + size_t(c)] = uint8_t(std::clamp(int(v + 0.5f), 0, 255));
      }
      changed = true;
    }
  }
  if (ink != nullptr) {
    // (found on the texture as the remake has it, laid over the parts as they are now)
    const std::vector<float> wv = inkWeights(*ink, was, w, h);
    const int c = colours[ink->slot];
    const float col[3] = {float((c >> 16) & 255), float((c >> 8) & 255), float(c & 255)};
    // (Auto, PORT_COSMETIC_INK_AUTO: each texel of the line in the shade of the part nearest it, as cosmetics.cpp's
    // ink pass does: the cap's line the cap's; nearest a part in no colour of the Wardrobe's, the remake's own ink;
    // no part near, the outline's one colour)
    const bool perPart = (c & PORT_COSMETIC_INK_AUTO) != 0;
    std::vector<int> regionInk(regions.size(), -1);
    for (size_t ri = 0; perPart && ri < regions.size(); ri++) {
      regionInk[ri] = portCosmeticsAutoInk(ink->slot, regions[ri]->slot, colours[regions[ri]->slot]);
    }
    // (the part nearest each texel of the line: grown in from the parts' texels over the line, the parts in a colour
    // first, so at the same distance theirs wins; -1 a part in none, -2 none within reach)
    std::vector<int> nearest(n, -2);
    if (perPart) {
      const int reach = std::max(4, int(std::lround(ink->band * float(std::max(w, h)))) + 3);
      std::vector<int> depth(n, 0);
      std::vector<size_t> queue;
      for (int pass = 0; pass < 2; pass++) {
        for (size_t i = 0; i < n; i++) {
          if (wv[i] > 0.f || was[i * 4 + 3] < 128) {
            continue;
          }
          const int r = which[i] >= 0 && regionInk[size_t(which[i])] >= 0 ? which[i] : -1;
          if ((r >= 0) == (pass == 0)) {
            nearest[i] = r;
            queue.push_back(i);
          }
        }
      }
      for (size_t q = 0; q < queue.size(); q++) {
        const size_t at = queue[q];
        if (depth[at] >= reach) {
          continue;
        }
        const int x = int(at % size_t(w)), y = int(at / size_t(w));
        for (int dy = -1; dy <= 1; dy++) {
          for (int dx = -1; dx <= 1; dx++) {
            const int nx = x + dx, ny = y + dy;
            if ((dx == 0 && dy == 0) || nx < 0 || ny < 0 || nx >= w || ny >= h) {
              continue;
            }
            const size_t m = size_t(ny) * size_t(w) + size_t(nx);
            if (wv[m] > 0.f && nearest[m] == -2) {
              nearest[m] = nearest[at];
              depth[m] = depth[at] + 1;
              queue.push_back(m);
            }
          }
        }
      }
    }
    auto partInk = [&](size_t i) {
      return nearest[i] == -2 ? (c & 0xFFFFFF) : nearest[i] >= 0 ? regionInk[size_t(nearest[i])] : -1;
    };
    // (and never a box of the texture: a line that is a face's detail, not the body's outline, Flurrie's eye
    // openings in her Face card)
    const std::vector<const Entry*> neverBox = boxes(name, ink->never);
    for (size_t i = 0; i < n; i++) {
      if (wv[i] <= 0.f) {
        continue;
      }
      if (!neverBox.empty() &&
          inBox(neverBox, (float(i % size_t(w)) + 0.5f) / float(w), (float(i / size_t(w)) + 0.5f) / float(h))) {
        continue;
      }
      float one[3] = {col[0], col[1], col[2]};
      if (perPart) {
        const int pc = partInk(i);
        if (pc < 0) {
          continue; // (the remake's own ink)
        }
        one[0] = float((pc >> 16) & 255);
        one[1] = float((pc >> 8) & 255);
        one[2] = float(pc & 255);
      }
      for (int k = 0; k < 3; k++) {
        const float v = float(rgba[i * 4 + size_t(k)]) * (1.f - wv[i]) + one[k] * wv[i];
        rgba[i * 4 + size_t(k)] = uint8_t(std::clamp(int(v + 0.5f), 0, 255));
      }
      changed = true;
    }
  }
  return changed;
}

} // namespace rtint
