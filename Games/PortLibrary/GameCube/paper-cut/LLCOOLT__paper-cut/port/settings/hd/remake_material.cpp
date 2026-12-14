// Remake maps and models: the remake's material animations and its water's look (remake_material.h).
//
// What the player's files hold (read on the device; names and numbers only here):
// - Each material's shader parameters (FMAT +0x50: 0x20-byte entries, name @8, size @0x11, value offset @0x12 into
//   the values at +0x60, count @0x9E). The ones that move things are the first texture SRT (mode, scale xy, turn, move xy: the
//   colour texture's UV transform, Maya mode), emission (x: how much the texture shows unlit) and opacity (x).
// - Material animations (FMAA, 0x70 each, count @0xE4, array @0x68): per material (0x40 each: parameter infos @8,
//   curves @0x18, constants @0x20, parameter count @0x32), per parameter (0x18: curves from @8, float curves @0xA,
//   int curves @0xC, constants from @0xE, count @0x10); a curve's target is the byte offset in the parameter
//   (the first texture SRT: 0x10 move x, 0x14 move y). 549 files carry them; the ones that loop on their own are named C1 (720
//   curves: rivers, waves, the sea town's swell, conveyors, monitors), SRT (the save block's rainbow), scrolls and
//   texture scrolls. Some objects hold one static set per room (the save block's glow, "gon_05", "las_27").
// - Water with no curves (a river object's C1 is 2400 frames of its wave cut-outs turning and nothing else; the
//   rooms' own oceans): the remake's base and forward shaders take no time (their only UV inputs are the four texture SRTs),
//   so it doesn't scroll them either. Its water reads as wet from its own lighting: forward shading with specular
//   IBL and screen-space reflections (the IBL option, the SSR option, transmission), which GX can't do.
//
// What this draws, in GX (TEV stages after the drawer's own):
// - the first texture SRT (static and animated) as texture matrix 0 on the colour texture's coordinates.
// - emission as a blend towards the unlit texture; opacity (animated) times the alpha.
// - The remake's water ("Water", "River", "Ocean", "Wave", ...): a Fresnel sheen and the sun's glint from the view
//   direction (a normalized position texgen against the surface's mean normal, through a small made-up ramp), and
//   moving sparkles (a made-up sparkle texture on the surface's UVs, scrolled), more see-through looking down for
//   the blended kinds. Water that the remake doesn't scroll gets a small sway of its UVs instead of a flow (its
//   flow direction isn't in the files). $TTYD_REMAKE_WATER_LOOK="fresnel glint sparkle sway floor" (0..1, 0 off);
//   $TTYD_REMAKE_WATER_SCROLL="u v" (UV per second) gives unscrolled water a flow instead, for captures;
//   $TTYD_REMAKE_WATER_TEXGEN=vertex and $TTYD_REMAKE_WATER_SPARKLE=0 bring back the first sheen (per vertex) and
//   sparkles (on the UVs) for A/B; $TTYD_REMAKE_WATER_SPARKLE=<game units> sizes the sparkles' tile (80);
//   $TTYD_REMAKE_NOMATANIM=1 turns all of this off.
// - Emission's y (yuu's electric tiles pulse it) multiplies x; animated emission past 1 (las_10's star tiles, to 4)
//   adds the texture again on top. The loops that play on their own: ambientName(); a still "C1" set is the
//   resting state.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "remake_material.h"
#include "room_params.h"
#include "room_set.h"
#include "port/remake_names.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include <dolphin/mtx.h>

extern "C" int portRemake3dRoomActive(void); // (remake_3d.cpp: a remake room or stage drawn)

namespace rmat {
namespace {

#define MLOG(...) (std::printf("[remake3d] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

bool envOn(const char* k) {
  const char* v = std::getenv(k);
  return v != nullptr && v[0] == '1';
}

struct Rd {
  const uint8_t* d = nullptr;
  size_t n = 0;
  bool ok(uint64_t o, size_t k) const { return o + k <= n; }
  uint8_t u8(uint64_t o) const { return ok(o, 1) ? d[o] : 0; }
  uint16_t u16(uint64_t o) const { return ok(o, 2) ? uint16_t(d[o] | d[o + 1] << 8) : 0; }
  uint32_t u32(uint64_t o) const { return ok(o, 4) ? uint32_t(u16(o)) | uint32_t(u16(o + 2)) << 16 : 0; }
  uint64_t u64(uint64_t o) const { return ok(o, 8) ? uint64_t(u32(o)) | uint64_t(u32(o + 4)) << 32 : 0; }
  float f32(uint64_t o) const {
    const uint32_t v = u32(o);
    float f;
    std::memcpy(&f, &v, 4);
    return f;
  }
  std::string str(uint64_t o) const {
    if (o == 0 || !ok(o, 2)) {
      return {};
    }
    const uint16_t k = u16(o);
    return ok(o + 2, k) ? std::string(reinterpret_cast<const char*>(d + o + 2), k) : std::string();
  }
  std::vector<std::string> dict(uint64_t o) const {
    std::vector<std::string> v;
    if (o == 0) {
      return v;
    }
    const uint32_t c = u32(o + 4);
    for (uint32_t i = 0; i < c && i < 4096; i++) {
      v.push_back(str(u64(o + 8 + 16 * (i + 1) + 8)));
    }
    return v;
  }
};

// a curve (the BFRES animation curve: frames, then per key its coefficients: cubic 4, linear 2, else 1)
struct Curve {
  int target = 0, kind = 0;
  float start = 0, end = 0;
  std::vector<float> frames, coef;
  float eval(float f) const {
    const int nk = int(frames.size());
    if (nk == 0) {
      return 0;
    }
    if (kind == 2 || kind == 5 || kind == 7) { // baked: a value a frame
      int i = int(f - start);
      i = i < 0 ? 0 : i >= nk ? nk - 1 : i;
      return coef[size_t(i)];
    }
    const int per = kind == 0 ? 4 : kind == 1 ? 2 : 1;
    int i = 0;
    while (i + 1 < nk && frames[size_t(i + 1)] <= f) {
      i++;
    }
    const float* c = &coef[size_t(i) * size_t(per)];
    if (per == 1) {
      return c[0];
    }
    const float f0 = frames[size_t(i)], f1 = i + 1 < nk ? frames[size_t(i + 1)] : end;
    float t = f1 > f0 ? (f - f0) / (f1 - f0) : 0.0f;
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    return per == 2 ? c[0] + c[1] * t : c[0] + t * (c[1] + t * (c[2] + t * c[3]));
  }
};

Curve readCurve(const Rd& r, uint64_t o) {
  Curve c;
  const uint64_t fr = r.u64(o), ky = r.u64(o + 8);
  const uint16_t fl = r.u16(o + 0x10), nk = r.u16(o + 0x12);
  c.target = int(r.u32(o + 0x14));
  c.start = r.f32(o + 0x18);
  c.end = r.f32(o + 0x1C);
  c.kind = (fl >> 4) & 7;
  const int ft = fl & 3, kt = (fl >> 2) & 3;
  const bool isInt = c.kind >= 4;
  float scale = r.f32(o + 0x20);
  const float offset = r.f32(o + 0x24);
  const int ioffset = int(r.u32(o + 0x24));
  if (!isInt && scale == 0.0f) {
    scale = 1.0f;
  }
  const bool baked = c.kind == 2 || c.kind == 5 || c.kind == 7;
  for (int i = 0; i < nk; i++) {
    float f = 0;
    if (!baked) {
      f = ft == 0 ? r.f32(fr + 4 * uint64_t(i))
          : ft == 1 ? float(int16_t(r.u16(fr + 2 * uint64_t(i)))) / 32.0f
                    : float(r.u8(fr + uint64_t(i)));
    }
    c.frames.push_back(f);
  }
  const int per = c.kind == 0 ? 4 : c.kind == 1 ? 2 : 1;
  for (int i = 0; i < nk * per; i++) {
    float v;
    if (c.kind == 6 || c.kind == 7) {
      v = float((r.u8(ky + uint64_t(i >> 3)) >> (i & 7)) & 1);
    } else if (isInt) {
      const int raw = kt == 0   ? int(r.u32(ky + 4 * uint64_t(i)))
                      : kt == 1 ? int(int16_t(r.u16(ky + 2 * uint64_t(i))))
                                : int(int8_t(r.u8(ky + uint64_t(i))));
      v = float(raw + ioffset);
    } else {
      const float raw = kt == 0   ? r.f32(ky + 4 * uint64_t(i))
                        : kt == 1 ? float(int16_t(r.u16(ky + 2 * uint64_t(i))))
                                  : float(int8_t(r.u8(ky + uint64_t(i))));
      v = raw * scale + ((i % per) == 0 ? offset : 0.0f);
    }
    c.coef.push_back(v);
  }
  return c;
}

enum Param { kSrt, kEmission, kOpacity };
enum Kind { kPlain, kWater, kLava };

// one material's values: the first texture SRT (scale xy, turn, move xy), emission x, opacity x
struct Values {
  float srt[5] = {1, 1, 0, 0, 0};
  float emission = 0, emissionY = 0, opacity = 1; // (emission unclamped: animated ones run past 1, las_10's to 4)
  bool emissionSet = false; // (the material has the parameter)
};

struct Track {
  int mat = -1;
  Param param = kSrt;
  std::vector<Curve> curves;              // by target (byte offset in the parameter)
  std::vector<std::pair<int, float>> fix; // constants: target, value
};
struct MatAnim {
  std::string name;
  float frames = 0;
  bool loop = false;
  std::vector<Track> tracks;
};
struct MatInfo {
  std::string name;
  Values base;
  Kind kind = kPlain;
  bool srtStatic = false;  // a first texture SRT other than identity
  bool scrolled = false;   // an ambient animation moves its first texture SRT
  bool animated = false;   // some animation touches it
  bool emitY = false;      // an animation moves emission's y: the glow is x times y
  bool emitAnim = false;   // an animation moves its emission (a curve): past 1 it glows over its texture
  bool ssr = false;        // the SSR option: the screen-space reflection (its fallback: the specular cube)
  bool starPlane = false;  // the twinkling star floor's program (las_10..18's tiles)
  float starMean = -1.0f;  // its loop's glow as that program shows it, the mean over the loop (-1: none)
  float starSq = 0.0f;     // the mean of that glow squared: the stars' own self-light (the glow x the glow's mix)
  mutable bool starLogged = false; // (its line in the log, once a room)
};

void put(Values& v, Param p, int target, float x) {
  switch (p) {
  case kSrt:
    // texsrt: mode @0, scale x @4, y @8, turn @0xC, move x @0x10, y @0x14
    if (target >= 4 && target <= 0x14 && (target & 3) == 0) {
      v.srt[(target - 4) / 4] = x;
    }
    break;
  case kEmission:
    if (target == 0) {
      v.emission = x;
    } else if (target == 4) {
      v.emissionY = x; // (the emission program's blend: yuu's electric tiles pulse it, x holding the strength)
    }
    break;
  case kOpacity:
    if (target == 0) {
      v.opacity = x;
    }
    break;
  }
}

// a material name's water or lava word (CamelCase: the word ends where a lower-case letter doesn't follow)
bool hasWord(const std::string& s, const char* w) {
  const size_t n = std::strlen(w);
  for (size_t at = s.find(w); at != std::string::npos; at = s.find(w, at + 1)) {
    const char next = at + n < s.size() ? s[at + n] : '\0';
    if (!(next >= 'a' && next <= 'z')) {
      return true;
    }
  }
  return false;
}

Kind kindOf(const std::string& mat, const std::string& archive) {
  if (archive == "decal" || mat.find("Shadow") != std::string::npos || mat.find("Decal") != std::string::npos ||
      mat.find("Floor") != std::string::npos || mat.find("Cover") != std::string::npos) {
    return kPlain;
  }
  for (const char* w : {"Lava", "Magma"}) {
    if (hasWord(mat, w)) {
      return kLava;
    }
  }
  // (English words: a compound name holding one of them as a word matches it)
  for (const char* w : {"Water", "Waterfall", "River", "Ocean", "Sea", "Wave", "Pond", "Puddle", "Lake", "Fountain",
                        "Liquid"}) {
    if (hasWord(mat, w)) {
      return kWater;
    }
  }
  return kPlain;
}

// the loops that play on their own (an object's resting state; C2.. and *_Impact etc. are states the scripts pick):
// C1 (147 files), the save block's SRT, the scrolls, aji's floor gradient and monitor. (a wave loop, a 30-frame decal
// flicker on battle stages, answers a stage shake: not played)
bool ambientName(const std::string& n) {
  for (const char* k : {"C1", "SRT", "#hd2a3170310c14aab", "#hea937d788ced0ead", "#hea937a788ced0994", "#h401ffa52c68139a2", "#h45a8fbf1ea60e176"}) {
    if (rtNameEq(k, n.c_str())) {
      return true;
    }
  }
  return false;
}

} // namespace

struct Mats {
  std::string file;
  std::vector<MatInfo> mats;
  std::vector<MatAnim> anims;
  std::vector<int> ambient; // the loops that play on their own (ambientName)
  int rest = -1;            // a still "C1" (constants only): the resting state's values
  bool idleBones = false; // its looping C1 moves bones (the drawer plays it): no sway of ours on top
  std::vector<std::array<float, 3>> shapeNrm; // per shape: its mean normal (bone space), once asked
  std::vector<uint8_t> shapeNrmOk;
};

std::shared_ptr<Mats> load(const uint8_t* raw, size_t size, const std::string& file) {
  if (envOn("TTYD_REMAKE_NOMATANIM") || raw == nullptr || size < 0x100 || std::memcmp(raw, "FRES    ", 8) != 0) {
    return nullptr;
  }
  const Rd r{raw, size};
  const uint64_t mdl = r.u64(0x28);
  if (r.u16(0xDC) < 1 || !r.ok(mdl, 0x78) || std::memcmp(raw + mdl, "FMDL", 4) != 0) {
    return nullptr;
  }
  auto m = std::make_shared<Mats>();
  m->file = file;
  bool any = false;
  const uint64_t matArr = r.u64(mdl + 0x38);
  const uint16_t nMats = r.u16(mdl + 0x6C);
  for (int i = 0; i < nMats; i++) {
    const uint64_t o = matArr + uint64_t(i) * 0xA8;
    MatInfo mi;
    mi.name = r.str(r.u64(o + 8));
    const uint64_t sa = r.u64(o + 0x20);
    mi.kind = kindOf(mi.name, sa != 0 ? r.str(r.u64(sa)) : std::string());
    mi.starPlane = sa != 0 && rtNameEq("#hcfae8bfd45cf2e55", r.str(r.u64(sa + 8)).c_str());
    // the look of water is the remake's own only where its shader reflects (forward programs with
    // the IBL option or the SSR option: 69 of the 354 water-named materials); the rest (base/base: rivers,
    // waves, cave water, the sea town's swell) are painted paper drawn as plain surfaces, with only their own
    // material animations. Lava likewise (one base/base material): no made-up glow or creep.
    // $TTYD_REMAKE_WATER_ALL=1 gives every water-named material the sheen again (the old way).
    static const bool waterAll = envOn("TTYD_REMAKE_WATER_ALL");
    if (mi.kind != kPlain && !waterAll) {
      bool reflects = false;
      if (sa != 0) {
        const auto keys = r.dict(r.u64(sa + 0x38));
        const uint64_t vals = r.u64(sa + 0x30);
        for (size_t k = 0; k < keys.size() && k < r.u16(sa + 0x46); k++) {
          if ((rtNameEq("#h5dfc146724dbe28b", keys[k].c_str()) || rtNameEq("#he53cf6558e2638b4", keys[k].c_str())) &&
              r.str(r.u64(vals + 8 * k)) == "1") {
            reflects = true;
            mi.ssr = mi.ssr || rtNameEq("#he53cf6558e2638b4", keys[k].c_str());
          }
        }
      }
      if (!reflects || mi.kind == kLava) {
        mi.kind = kPlain;
      }
    }
    const uint64_t pa = r.u64(o + 0x50), pv = r.u64(o + 0x60);
    const uint16_t np = r.u16(o + 0x9E);
    for (int k = 0; k < np && k < 256; k++) {
      const uint64_t e = pa + uint64_t(k) * 0x20;
      const std::string pn = r.str(r.u64(e + 8));
      const uint64_t at = pv + r.u16(e + 0x12);
      if (rtNameEq("#h6a3ba1e1d88d7153", pn.c_str()) && r.u8(e + 0x11) >= 24) {
        for (int c = 0; c < 5; c++) {
          mi.base.srt[c] = r.f32(at + 4 + 4 * uint64_t(c));
        }
      } else if (pn == "emission" && (sa == 0 || r.str(r.u64(sa)) != "chara")) { // (characters: paper, unlit)
        mi.base.emission = std::max(r.f32(at), 0.0f);
        mi.base.emissionSet = true;
        mi.base.emissionY = r.u8(e + 0x11) >= 8 ? r.f32(at + 4) : 0.0f;
      } else if (pn == "opacity") {
        mi.base.opacity = std::clamp(r.f32(at), 0.0f, 1.0f);
      }
    }
    // (diagnosis: $TTYD_REMAKE_MATOPTS=<material name part>: that material's shader options and its emission)
    if (const char* want = std::getenv("TTYD_REMAKE_MATOPTS"); want != nullptr && mi.name.find(want) != std::string::npos) {
      std::string opts;
      if (sa != 0) {
        const auto keys = r.dict(r.u64(sa + 0x38));
        const uint64_t vals = r.u64(sa + 0x30);
        for (size_t k = 0; k < keys.size() && k < r.u16(sa + 0x46); k++) {
          opts += " " + keys[k] + "=" + r.str(r.u64(vals + 8 * k));
        }
      }
      std::string params;
      for (int k = 0; k < np && k < 256; k++) {
        const uint64_t e = pa + uint64_t(k) * 0x20;
        const uint64_t at = pv + r.u16(e + 0x12);
        params += " " + r.str(r.u64(e + 8)) + "(" + std::to_string(int(r.u8(e + 0x11))) + ")=" + std::to_string(r.f32(at));
      }
      // render infos (0x18 each: name, data, count u16 @0x10, type u8 @0x12: 0 int, 1 float, 2 string)
      std::string infos;
      const uint64_t ri = r.u64(o + 0x10);
      for (int k = 0; k < r.u16(o + 0x9A) && k < 64; k++) {
        const uint64_t e = ri + uint64_t(k) * 0x18;
        const int type = r.u8(e + 0x12);
        const uint64_t dat = r.u64(e + 8);
        infos += " " + r.str(r.u64(e)) + "=" +
                 (r.u16(e + 0x10) < 1 ? std::string("-")
                  : type == 2         ? r.str(r.u64(dat))
                  : type == 1         ? std::to_string(r.f32(dat))
                                      : std::to_string(int(r.u32(dat))));
      }
      MLOG("matopts %s %s: program %s; emission %.3f;%s |%s ||%s", file.c_str(), mi.name.c_str(),
           sa != 0 ? r.str(r.u64(sa)).c_str() : "-", mi.base.emission, opts.c_str(), params.c_str(), infos.c_str());
    }
    const float* s = mi.base.srt;
    mi.srtStatic = s[0] != 1.0f || s[1] != 1.0f || s[2] != 0.0f || s[3] != 0.0f || s[4] != 0.0f;
    any = any || mi.srtStatic || mi.base.emission > 0.0f || mi.base.opacity < 0.999f || mi.kind != kPlain;
    m->mats.push_back(std::move(mi));
  }
  // skeletal animations (FSKA, 0x50 each, count @0xE2, array @0x58): a looping C1 with bone tracks
  for (int i = 0; i < r.u16(0xE2); i++) {
    const uint64_t o = r.u64(0x58) + uint64_t(i) * 0x50;
    if (r.str(r.u64(o + 8)) == "C1" && (r.u32(o + 4) & 4) != 0 && r.u32(o + 0x40) > 1 && r.u16(o + 0x4C) > 0) {
      m->idleBones = true;
    }
  }
  auto matIndex = [&](const std::string& n) {
    for (size_t i = 0; i < m->mats.size(); i++) {
      if (m->mats[i].name == n) {
        return int(i);
      }
    }
    return -1;
  };
  const uint16_t nMaa = r.u16(0xE4);
  const uint64_t maaArr = r.u64(0x68);
  for (int i = 0; i < nMaa; i++) {
    const uint64_t o = maaArr + uint64_t(i) * 0x70;
    MatAnim a;
    a.name = r.str(r.u64(o + 8));
    a.frames = float(r.u32(o + 0x58));
    a.loop = (r.u32(o + 4) & 4) != 0;
    const uint64_t md = r.u64(o + 0x28);
    for (int k = 0; k < r.u16(o + 0x62); k++) {
      const uint64_t mo = md + uint64_t(k) * 0x40;
      const int mat = matIndex(r.str(r.u64(mo)));
      const uint64_t pi = r.u64(mo + 8), cv = r.u64(mo + 0x18), cs = r.u64(mo + 0x20);
      if (mat < 0 || pi == 0) {
        continue;
      }
      for (int j = 0; j < r.u16(mo + 0x32) && j < 64; j++) {
        const uint64_t po = pi + uint64_t(j) * 0x18;
        const std::string pn = r.str(r.u64(po));
        Track t;
        t.mat = mat;
        if (rtNameEq("#h6a3ba1e1d88d7153", pn.c_str())) {
          t.param = kSrt;
        } else if (pn == "emission") {
          t.param = kEmission;
        } else if (pn == "opacity") {
          t.param = kOpacity;
        } else {
          continue; // the other texture SRTs, 1..3 (other UV sets; not drawn here)
        }
        const int bc = r.u16(po + 8), nc = r.u16(po + 0xA) + r.u16(po + 0xC);
        const int bk = r.u16(po + 0xE), nk = r.u16(po + 0x10);
        for (int c = 0; c < nc && cv != 0 && c < 16; c++) {
          t.curves.push_back(readCurve(r, cv + uint64_t(bc + c) * 0x30));
        }
        for (int c = 0; c < nk && cs != 0 && c < 16; c++) {
          const uint64_t co = cs + uint64_t(bk + c) * 8;
          t.fix.emplace_back(int(r.u32(co)), r.f32(co + 4));
        }
        if (t.curves.empty() && t.fix.empty()) {
          continue;
        }
        m->mats[size_t(mat)].animated = true;
        a.tracks.push_back(std::move(t));
      }
    }
    if (a.tracks.empty()) {
      continue;
    }
    any = true;
    if (!a.loop && a.frames <= 1.0f && a.name == "C1") {
      m->rest = int(m->anims.size());
    }
    if (a.loop && a.frames > 1.0f && ambientName(a.name)) {
      m->ambient.push_back(int(m->anims.size()));
      for (const Track& t : a.tracks) {
        MatInfo& mi = m->mats[size_t(t.mat)];
        if (t.param == kSrt && !t.curves.empty()) {
          mi.scrolled = true;
        }
        // (emission's flags from the loops that play only: a script state or a one-shot that moves y would
        // otherwise turn its material's resting glow x into x times its resting y, often 0)
        if (t.param == kEmission) {
          for (const Curve& c : t.curves) {
            mi.emitY = mi.emitY || c.target == 4;
            mi.emitAnim = true;
            // the star floor's program (12.7): its loop's glow taken at every frame (up to 256), each frame's
            // remapped between the loop's least and most and eased (smoothstep): 0..1, the self-light the stars
            // get. REMAKE_GAP(12.7): the program starts each tile at its own random frame and brightness step; one
            // draw here has one value for all, so the mean over the loop stands in (the floor as a whole glows as
            // the remake's average does, never pulsing as one)
            if (mi.starPlane && c.target == 0) {
              const int n = std::clamp(int(a.frames), 1, 256);
              std::vector<float> e(size_t(n), 0.0f);
              for (int f = 0; f < n; f++) {
                e[size_t(f)] = c.eval(float(f) * a.frames / float(n));
              }
              const auto [lo, hi] = std::minmax_element(e.begin(), e.end());
              const float span = *hi - *lo;
              double sum = 0.0, sq = 0.0;
              for (const float x : e) {
                const float u = span > 1e-6f ? std::clamp((x - *lo) / span, 0.0f, 1.0f) : 0.0f;
                const float g = u * u * (3.0f - 2.0f * u);
                sum += double(g);
                sq += double(g * g);
              }
              mi.starMean = float(sum / double(n));
              mi.starSq = float(sq / double(n));
            }
          }
        }
      }
    }
    m->anims.push_back(std::move(a));
  }
  if (any && envOn("TTYD_REMAKE_MODEL_LOG")) {
    // one line a model, so a capture shows what played: its loops, and how many materials scroll, glow or are water
    int scrolled = 0, emit = 0, water = 0, lava = 0;
    std::string loops;
    for (const MatInfo& mi : m->mats) {
      scrolled += mi.scrolled ? 1 : 0;
      emit += mi.emitAnim || mi.base.emission > 0.0f ? 1 : 0;
      water += mi.kind == kWater ? 1 : 0;
      lava += mi.kind == kLava ? 1 : 0;
    }
    for (const int i : m->ambient) {
      loops += (loops.empty() ? "" : ",") + m->anims[size_t(i)].name;
    }
    MLOG("materials %s: loops [%s]%s, %d scrolled, %d glowing, %d water, %d lava%s", file.c_str(), loops.c_str(),
         m->rest >= 0 ? " + resting C1" : "", scrolled, emit, water, lava, m->idleBones ? ", bones idle" : "");
  }
  return any ? m : nullptr;
}

namespace {

// the water's look, $TTYD_REMAKE_WATER_LOOK="fresnel glint sparkle sway floor"
struct Look {
  // (floor: the glint's level away from the sun, so the sparkles show all over (r60_water: at 0 they only showed
  // inside the glint, i.e. hardly ever))
  float fresnel = 0.5f, glint = 0.55f, sparkle = 0.7f, sway = 1.0f, floor = 0.25f;
  float scroll[2] = {0, 0};
  bool scrollSet = false;
  bool perVertex = false;    // $TTYD_REMAKE_WATER_TEXGEN=vertex: the sheen worked out per vertex (the first way)
  float sparkleSize = 80.0f; // $TTYD_REMAKE_WATER_SPARKLE: the sparkles' tile in game units (0: on the UVs)
};
const Look& look() {
  static Look l;
  static bool read = false;
  if (!read) {
    read = true;
    if (const char* e = std::getenv("TTYD_REMAKE_WATER_LOOK"); e != nullptr) {
      std::sscanf(e, "%f %f %f %f %f", &l.fresnel, &l.glint, &l.sparkle, &l.sway, &l.floor);
    }
    if (const char* e = std::getenv("TTYD_REMAKE_WATER_SCROLL"); e != nullptr) {
      l.scrollSet = std::sscanf(e, "%f %f", &l.scroll[0], &l.scroll[1]) >= 1;
    }
    if (const char* e = std::getenv("TTYD_REMAKE_WATER_TEXGEN"); e != nullptr) {
      l.perVertex = std::strcmp(e, "vertex") == 0;
    }
    if (const char* e = std::getenv("TTYD_REMAKE_WATER_SPARKLE"); e != nullptr) {
      std::sscanf(e, "%f", &l.sparkleSize);
    }
  }
  return l;
}

// GX textures made here: the sheen ramp (u: how squarely the surface faces the eye, as the Fresnel term in alpha;
// v: how near the eye's ray off the surface runs to the light, as the glint in colour) and the sparkles
struct Made {
  std::vector<uint8_t> rampPx, sparklePx;
  GXTexObj ramp, sparkle;
  bool ok = false;
};

void tileRgba8(const std::vector<uint8_t>& px, int w, int h, std::vector<uint8_t>& out) {
  out.assign(size_t(w) * size_t(h) * 4, 0);
  size_t o = 0;
  for (int by = 0; by < h; by += 4) {
    for (int bx = 0; bx < w; bx += 4) {
      for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
          const uint8_t* p = &px[(size_t(by + y) * size_t(w) + size_t(bx + x)) * 4];
          const size_t k = size_t(y * 4 + x) * 2;
          out[o + k] = p[3];
          out[o + k + 1] = p[0];
          out[o + 32 + k] = p[1];
          out[o + 32 + k + 1] = p[2];
        }
      }
      o += 64;
    }
  }
}

void tileI8(const std::vector<uint8_t>& px, int w, int h, std::vector<uint8_t>& out) {
  out.assign(size_t(w) * size_t(h), 0);
  size_t o = 0;
  for (int by = 0; by < h; by += 4) {
    for (int bx = 0; bx < w; bx += 8) {
      for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 8; x++) {
          out[o++] = px[size_t(by + y) * size_t(w) + size_t(bx + x)];
        }
      }
    }
  }
}

// the strengths are baked in (the look is read once): the ramp's alpha is the Fresnel weight times its strength,
// its colour the glint times its; the sparkle texture is the broad glint's floor plus the dots times theirs
Made& made() {
  static Made m;
  if (m.ok) {
    return m;
  }
  const Look& lk = look();
  constexpr int kR = 64;
  std::vector<uint8_t> px(size_t(kR) * kR * 4);
  for (int y = 0; y < kR; y++) {
    for (int x = 0; x < kR; x++) {
      const float u = float(x) / float(kR - 1); // cos of the angle to the surface's normal
      const float v = float(y) / float(kR - 1); // 0.5 + 0.5 * (the reflected ray . the light)
      const float f = 0.04f + 0.96f * std::pow(1.0f - u, 5.0f);   // Schlick, water's F0
      const float a = std::clamp((f - 0.04f) * 1.6f + 0.12f, 0.0f, 1.0f);
      const float rv = std::clamp(v * 2.0f - 1.0f, 0.0f, 1.0f);
      const float g = std::pow(rv, 24.0f) + 0.35f * std::pow(rv, 4.0f) + lk.floor; // tight glint, broad sheen, floor
      uint8_t* p = &px[(size_t(y) * kR + size_t(x)) * 4];
      p[0] = p[1] = p[2] = uint8_t(std::clamp(g * lk.glint, 0.0f, 1.0f) * 255.0f + 0.5f);
      p[3] = uint8_t(std::clamp(a * lk.fresnel, 0.0f, 1.0f) * 255.0f + 0.5f);
    }
  }
  tileRgba8(px, kR, kR, m.rampPx);
  GXInitTexObj(&m.ramp, m.rampPx.data(), kR, kR, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
  GXInitTexObjLOD(&m.ramp, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
  // sparkles: soft dots at random places (a fixed seed), wrapping at the edges
  constexpr int kS = 128;
  std::vector<float> acc(size_t(kS) * kS, 0.0f);
  uint32_t seed = 0x9E3779B9u;
  auto rnd = [&seed]() {
    seed = seed * 1664525u + 1013904223u;
    return float(seed >> 8) / float(1u << 24);
  };
  for (int d = 0; d < 90; d++) {
    const float cx = rnd() * kS, cy = rnd() * kS, rad = 1.2f + rnd() * 2.3f, k = 0.55f + rnd() * 0.45f;
    for (int y = -6; y <= 6; y++) {
      for (int x = -6; x <= 6; x++) {
        const int px2 = (int(cx) + x + kS) % kS, py2 = (int(cy) + y + kS) % kS;
        const float dx = float(int(cx) + x) - cx, dy = float(int(cy) + y) - cy;
        // a four-pointed twinkle: a round core and thin arms along the axes
        const float r2 = (dx * dx + dy * dy) / (rad * rad);
        const float core = std::exp(-r2 * 2.5f);
        const float arms = std::exp(-std::fabs(dx) * 1.8f) * std::exp(-dy * dy / (rad * rad) * 0.6f) +
                           std::exp(-std::fabs(dy) * 1.8f) * std::exp(-dx * dx / (rad * rad) * 0.6f);
        acc[size_t(py2) * kS + size_t(px2)] += k * (core + 0.25f * arms * std::exp(-r2 * 0.3f));
      }
    }
  }
  std::vector<uint8_t> sp(size_t(kS) * kS);
  for (size_t i = 0; i < sp.size(); i++) {
    sp[i] = uint8_t(std::clamp(0.35f + 0.65f * lk.sparkle * acc[i], 0.0f, 1.0f) * 255.0f + 0.5f);
  }
  tileI8(sp, kS, kS, m.sparklePx);
  GXInitTexObj(&m.sparkle, m.sparklePx.data(), kS, kS, GX_TF_I8, GX_REPEAT, GX_REPEAT, GX_FALSE);
  GXInitTexObjLOD(&m.sparkle, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
  m.ok = true;
  return m;
}

// this draw's values per material (only for a model that has any), and the drawer's setup to put back
struct Cur {
  const Mats* m = nullptr;
  std::vector<Values> v;
  float idle = 0; // the idle clock, seconds
  int base = 1;
  int minGens = 1; // texture coordinates the material system keeps (its baked map's TEXCOORD3: baseStages())
  GXColor post{0xFF, 0xFF, 0xFF, 0xFF};
  float light[3] = {0, 1, 0};
  bool dirty = false; // the last shape changed the drawer's setup
  int nowStages = 1, nowGens = 1; // the stages and texture coordinates set for the shape now (current())
};
Cur sCur;

void applyAnim(const Mats& m, const MatAnim& a, float frame, std::vector<Values>& v) {
  float f = frame;
  if (a.frames > 0.0f) {
    f = a.loop ? std::fmod(std::max(f, 0.0f), a.frames) : std::clamp(f, 0.0f, a.frames);
  }
  for (const Track& t : a.tracks) {
    if (t.mat < 0 || size_t(t.mat) >= v.size()) {
      continue;
    }
    for (const auto& [target, x] : t.fix) {
      put(v[size_t(t.mat)], t.param, target, x);
    }
    for (const Curve& c : t.curves) {
      put(v[size_t(t.mat)], t.param, c.target, c.eval(f));
    }
  }
  (void)m;
}

GXColor scaled(GXColor c, float k, GXColor post) {
  auto ch = [k](int a, int p) { return uint8_t(std::clamp(int(float(a) * k * float(p) / 255.0f + 0.5f), 0, 255)); };
  return GXColor{ch(c.r, post.r), ch(c.g, post.g), ch(c.b, post.b), c.a};
}

void plain() {
  GXSetNumTexGens(u8(std::max(1, sCur.minGens)));
  GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetNumTevStages(u8(sCur.base));
  sCur.nowStages = sCur.base;
  sCur.nowGens = std::max(1, sCur.minGens);
  sCur.dirty = false;
}

void stageCommon(int st) {
  GXSetTevDirect(GXTevStageID(st));
  GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP0);
}

} // namespace

void begin(const Mats* m, const char* anim, float frame, float idleFrame, const char* room, int baseStages,
           GXColor post, const float lightView[3]) {
  sCur.m = m;
  sCur.base = std::max(1, baseStages);
  sCur.minGens = 1;
  sCur.post = post;
  sCur.idle = idleFrame / 30.0f;
  if (lightView != nullptr) {
    std::memcpy(sCur.light, lightView, sizeof sCur.light);
  }
  sCur.dirty = false;
  if (m == nullptr) {
    return;
  }
  sCur.v.resize(m->mats.size());
  for (size_t i = 0; i < m->mats.size(); i++) {
    sCur.v[i] = m->mats[i].base;
  }
  // the room's own set (a static one named for the room), the resting state, the object's idle loops, then what
  // its pose plays
  if (room != nullptr && room[0] != '\0') {
    for (const MatAnim& a : m->anims) {
      if (!a.loop && a.name == room) {
        applyAnim(*m, a, 0.0f, sCur.v);
      }
    }
  }
  if (m->rest >= 0) {
    applyAnim(*m, m->anims[size_t(m->rest)], 0.0f, sCur.v);
  }
  for (const int a : m->ambient) {
    applyAnim(*m, m->anims[size_t(a)], idleFrame, sCur.v);
  }
  if (anim != nullptr) {
    for (size_t i = 0; i < m->anims.size(); i++) {
      const bool amb = std::find(m->ambient.begin(), m->ambient.end(), int(i)) != m->ambient.end();
      if (!amb && int(i) != m->rest && m->anims[i].name == anim) {
        applyAnim(*m, m->anims[i], frame, sCur.v);
      }
    }
  }
}

float sLastEmission = 0.0f; // (lastEmission)
bool sLastEmissionSet = false;
float sLastEmitX = 0.0f, sLastEmitY = 0.0f; // (lastEmissionXY: the two values raw, as animated)
float sLastSrt[2][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}}; // (lastSrt)
bool sLastSrtOn = false;

void shape(const Mats* m, int mat, int shapeIndex, const float (*mv)[4], const float* nrm, size_t nrmCount,
           bool trans) {
  sLastEmission = 0.0f;
  sLastEmitX = sLastEmitY = 0.0f;
  sLastSrtOn = false;
  if (m == nullptr || m != sCur.m || mat < 0 || size_t(mat) >= m->mats.size()) {
    if (sCur.dirty) {
      plain();
    }
    return;
  }
  const MatInfo& mi = m->mats[size_t(mat)];
  const Values& v = sCur.v[size_t(mat)];
  const Look& lk = look();
  const bool water = mi.kind == kWater && (lk.fresnel > 0.0f || lk.glint > 0.0f || lk.sparkle > 0.0f);
  const bool lava = mi.kind == kLava;
  float srt[5];
  std::memcpy(srt, v.srt, sizeof srt);
  const float t = sCur.idle;
  if ((mi.kind != kPlain) && !mi.scrolled) {
    if (lk.scrollSet) {
      srt[3] += lk.scroll[0] * t;
      srt[4] += lk.scroll[1] * t;
    } else if (lava) {
      srt[3] += 0.004f * t; // lava creeps
      srt[4] += 0.011f * t;
    } else if (!m->idleBones) {
      // no flow in the files (and no idle loop moving it): a slow sway of the surface, two periods so it never repeats exactly
      srt[3] += lk.sway * 0.012f * std::sin(t * 0.83f);
      srt[4] += lk.sway * 0.016f * std::sin(t * 0.61f + 1.3f);
    }
  }
  const bool srtOn = srt[0] != 1.0f || srt[1] != 1.0f || srt[2] != 0.0f || srt[3] != 0.0f || srt[4] != 0.0f;
  // emission: x, or x times y where an animation moves y (yuu's electric tiles: x 3.5-5 the strength, y 0..1 the pulse)
  float emission = mi.emitY ? std::min(v.emission, 1.0f) * std::clamp(v.emissionY, 0.0f, 1.0f) : v.emission;
  if (lava) {
    emission = std::max(emission, 0.45f + 0.15f * std::sin(t * 1.7f)); // its own glow, breathing
  }
  // the star floor (12.7): its loop's raw glow (las_10's runs to 4: x 4 its colour over its light, the floor white)
  // is not the self-light; the program's eased 0..1 is (its mean over the loop, starMean), a tenth kept and x 10 at
  // the light. REMAKE_GAP(12.7): the program's per-tile frame and brightness step (its _FM map) are not drawn; its mix
  // of the albedo toward that map below ($TTYD_REMAKE_STARPLANE=0: the raw glow, the earlier way)
  static const bool starOff = std::getenv("TTYD_REMAKE_STARPLANE") != nullptr &&
                              std::getenv("TTYD_REMAKE_STARPLANE")[0] == '0';
  const bool star = mi.starPlane && mi.starMean >= 0.0f && !starOff;
  if (star) {
    emission = mi.starMean;
  }
  // (12.7) where the program's mix is: the albedo goes toward the star map by the glow, so the self-light is the glow
  // x that mix: on the mean, the tiles' own colour x (1 - the mean glow) and the stars' x the glow squared (starSq),
  // through the stars alone (the texture's bright parts, (tex - 0.5) x 2, the star map's stand-in). The floor's own
  // whole-tile self-light (the glow x its rest, about a tenth) is left out: added after the display step it showed
  // as about a third of white over the whole floor. Lit as a normal surface (12.7), so no glow mark: the pass no
  // longer gathers a glow off every floor pixel nor drops its sun shadow. REMAKE_GAP(12.7): the star map itself
  // (Cmn_las_StarTileA1_FM) and the per-tile frame and step are not drawn. $TTYD_REMAKE_STARMASK=0: the mean glow
  // over the whole tile as the round before; $TTYD_REMAKE_STARLIT=0: the floor marked as glowing again
  static const bool maskOff = std::getenv("TTYD_REMAKE_STARMASK") != nullptr &&
                              std::getenv("TTYD_REMAKE_STARMASK")[0] == '0';
  static const bool starLitOff = std::getenv("TTYD_REMAKE_STARLIT") != nullptr &&
                                 std::getenv("TTYD_REMAKE_STARLIT")[0] == '0';
  const bool starRoom = star && rprm::room().ok && rset::now().ok && portRemake3dRoomActive() != 0;
  static const bool sumOff = std::getenv("TTYD_REMAKE_EMIT10") != nullptr && std::getenv("TTYD_REMAKE_EMIT10")[0] == '0';
  const bool starMask = starRoom && !maskOff && !sumOff; // (the room's sum only: emitAdd below)
  const int starKeep = starMask ? std::clamp(int(mi.starMean * 8.0f + 0.5f), 0, 7) : 0; // (eighths taken off)
  if (starMask) {
    emission = mi.starSq;
  }
  sLastEmission = starRoom && !starLitOff ? 0.0f : emission;
  sLastEmissionSet = v.emissionSet;
  sLastEmitX = std::clamp(v.emission, 0.0f, 10.0f);
  sLastEmitY = std::clamp(v.emissionY, 0.0f, 1.0f);
  const bool emitOn = emission > 0.004f || v.opacity < 0.999f;
  if (!srtOn && !emitOn && !water) {
    if (sCur.dirty) {
      plain();
    }
    return;
  }
  sCur.dirty = true;
  int gens = 1, st = sCur.base;
  // the colour texture's UV transform (texsrt, Maya mode: u' = u - move x, v' = v + move y, about the middle)
  if (srtOn) {
    const float c = std::cos(srt[2]), s = std::sin(srt[2]), sx = srt[0], sy = srt[1];
    Mtx tm = {{sx * c, sx * s, 0.0f, sx * ((-0.5f * c) - (0.5f * s - 0.5f) - srt[3])},
              {-sy * s, sy * c, 0.0f, sy * ((0.5f * s) - (0.5f * c + 0.5f) + srt[4]) + 1.0f},
              {0.0f, 0.0f, 1.0f, 0.0f}};
    GXLoadTexMtxImm(tm, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    std::memcpy(sLastSrt, tm, sizeof sLastSrt);
    sLastSrtOn = true;
  } else {
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  }
  // emission: towards the unlit texture; opacity: times the alpha. In a remake room with its parameters read, the
  // remake's own sum instead: the lit colour + the emission x the albedo (the material's emission is the self-light:
  // its first value, the remake's channel keeping a tenth of it and its light multiplying by 10, so 10 at most; not
  // boosted by the bake's headroom), shown as the room's light shows it (rset::shownGx), up to 4 on the drawn colour
  // (the HDR frame gives the light past it back by the glow mark's level) ($TTYD_REMAKE_EMIT10=0: the blend)
  static const bool addOff = std::getenv("TTYD_REMAKE_EMIT10") != nullptr && std::getenv("TTYD_REMAKE_EMIT10")[0] == '0';
  const bool emitAdd = !addOff && rprm::room().ok && rset::now().ok && portRemake3dRoomActive() != 0;
  if (emitOn) {
    const float e = emitAdd ? std::clamp(rset::shownGx(std::clamp(emission, 0.0f, 10.0f)), 0.0f, 4.0f) * 0.25f
                            : std::clamp(emission, 0.0f, 1.0f);
    const uint8_t ek = uint8_t(e * 255.0f + 0.5f);
    GXSetTevColor(GX_TEVREG1, GXColor{ek, ek, ek, uint8_t(std::clamp(v.opacity, 0.0f, 1.0f) * 255.0f + 0.5f)});
    // the texture again, times the post colour (the room's scripted darkness) through the konst
    GXSetTevKColor(GX_KCOLOR3, scaled(GXColor{0xFF, 0xFF, 0xFF, 0xFF}, 1.0f, sCur.post));
    GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevKColorSel(GXTevStageID(st), GX_TEV_KCSEL_K3);
    // stage A: REG2 = texture x post colour
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    if (emitAdd) {
      stageCommon(st);
      st++;
      if (starMask) {
        // (the star floor) REG2 = (REG2 - 0.5) x 2: the stars alone
        GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C2);
        GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_SUBHALF, GX_CS_SCALE_2, GX_TRUE, GX_TEVREG2);
        GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        stageCommon(st);
        st++;
      }
      // (the room's sum) REG2 = REG2 x the emission (REG1, a quarter of it, x 4)
      GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_C2, GX_CC_C1, GX_CC_ZERO);
      GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
      GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_4, GX_TRUE, GX_TEVREG2);
      GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }
    GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    stageCommon(st);
    st++;
    // stage B: lerp(lit, unlit, emission) (the room's sum: lit + REG2); alpha times opacity
    GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(GXTevStageID(st), emitAdd ? GX_CC_C2 : GX_CC_CPREV, emitAdd ? GX_CC_ZERO : GX_CC_C2,
                    emitAdd ? GX_CC_ZERO : GX_CC_C1, emitAdd ? GX_CC_CPREV : GX_CC_ZERO);
    if (emitAdd && starMask && starKeep > 0) {
      // (the star floor) lit x (1 - the mean glow, in eighths: the konst's fixed fractions) + REG2
      static const GXTevKColorSel kOff[8] = {GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_4, GX_TEV_KCSEL_3_8,
                                             GX_TEV_KCSEL_1_2, GX_TEV_KCSEL_5_8, GX_TEV_KCSEL_3_4, GX_TEV_KCSEL_7_8};
      GXSetTevKColorSel(GXTevStageID(st), kOff[starKeep]);
      GXSetTevColorIn(GXTevStageID(st), GX_CC_CPREV, GX_CC_ZERO, GX_CC_KONST, GX_CC_C2);
    }
    GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_APREV, GX_CA_A1, GX_CA_ZERO);
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    stageCommon(st);
    st++;
    if (starMask && !mi.starLogged) {
      // (a line a room: the floor's glow and what multiplies it on its way to the frame)
      mi.starLogged = true;
      MLOG("star floor %s: loop glow mean %.3f (eased 0..1), squared %.3f; self-light %.3f on the stars (x 0.1 kept, "
           "x 10 at the light: x 1), shown %.3f of the headroom's white (exposure x %.2f, headroom %.2f; the pass x "
           "the headroom back), lit colour x %.3f, glow mark %s",
           mi.name.c_str(), mi.starMean, mi.starSq, emission, rset::shownGx(emission), rset::exposure(),
           rset::headroom(), 1.0f - float(starKeep) / 8.0f, sLastEmission > 0.25f ? "yes" : "no");
    }
    // stage C (animated emission past 1, as las_10's star tiles run to 4): the texture's bright parts again on top,
    // a quarter per unit over 1, in eighths (the TEV's fixed konst fractions; no register left). Only the bright
    // parts: the remake lights just the stars through a mask (Cmn_las_StarTileA1_FM), not the whole tile, so the
    // mask here is the texture itself, (tex - 0.5) x 2 (the stars white, the tiles' blue-grey ~0)
    const int eighths = mi.emitAnim && !emitAdd ? std::clamp(int((emission - 1.0f) * 0.25f * 8.0f + 0.5f), 0, 8) : 0;
    if (eighths > 0) {
      static const GXTevKColorSel kFrac[9] = {GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_4,
                                              GX_TEV_KCSEL_3_8, GX_TEV_KCSEL_1_2, GX_TEV_KCSEL_5_8,
                                              GX_TEV_KCSEL_3_4, GX_TEV_KCSEL_7_8, GX_TEV_KCSEL_1};
      // REG2 = (REG2 - 0.5) x 2
      GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C2);
      GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
      GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_SUBHALF, GX_CS_SCALE_2, GX_TRUE, GX_TEVREG2);
      GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      stageCommon(st);
      st++;
      GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevKColorSel(GXTevStageID(st), kFrac[eighths]);
      GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_C2, GX_CC_KONST, GX_CC_CPREV);
      GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
      GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      stageCommon(st);
      st++;
    }
  }
  if (water) {
    Made& mk = made();
    // the surface's facing, in view space: its mean normal (bone space) through the model-view
    Mats& mm = const_cast<Mats&>(*m);
    float n[3] = {0, 1, 0};
    if (shapeIndex >= 0) {
      if (mm.shapeNrm.size() <= size_t(shapeIndex)) {
        mm.shapeNrm.resize(size_t(shapeIndex) + 1);
        mm.shapeNrmOk.resize(size_t(shapeIndex) + 1, 0);
      }
      if (!mm.shapeNrmOk[size_t(shapeIndex)]) {
        float a[3] = {0, 0, 0};
        for (size_t i = 0; nrm != nullptr && i < nrmCount; i++) {
          for (int k = 0; k < 3; k++) {
            a[k] += nrm[i * 3 + size_t(k)];
          }
        }
        const float l = std::sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
        mm.shapeNrm[size_t(shapeIndex)] = l > 1e-4f ? std::array<float, 3>{a[0] / l, a[1] / l, a[2] / l}
                                                    : std::array<float, 3>{0.0f, 1.0f, 0.0f};
        mm.shapeNrmOk[size_t(shapeIndex)] = 1;
      }
      std::memcpy(n, mm.shapeNrm[size_t(shapeIndex)].data(), sizeof n);
    }
    float nv[3];
    for (int r = 0; r < 3; r++) {
      nv[r] = mv[r][0] * n[0] + mv[r][1] * n[1] + mv[r][2] * n[2];
    }
    const float nl = std::sqrt(nv[0] * nv[0] + nv[1] * nv[1] + nv[2] * nv[2]);
    for (float& c : nv) {
      c = nl > 1e-6f ? c / nl : c;
    }
    const float* L = sCur.light;
    const float nL = nv[0] * L[0] + nv[1] * L[1] + nv[2] * L[2];
    const float R[3] = {L[0] - 2.0f * nL * nv[0], L[1] - 2.0f * nL * nv[1], L[2] - 2.0f * nL * nv[2]};
    // texcoord 1: u = the cosine between the normal and the eye's direction to the point, v = 0.5 + 0.5 * the
    // cosine between that direction and the light mirrored in the surface.
    if (lk.perVertex) {
      // (the first way: the view-space position normalized per vertex; on a big sheet of water (muj_00's sea is
      // 790 units across) the few far-apart vertices all come out alike and the whole sheet one flat colour)
      Mtx pos;
      for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++) {
          pos[r][c] = mv[r][c];
        }
      }
      GXLoadTexMtxImm(pos, GX_TEXMTX1, GX_MTX3x4);
      Mtx post = {{-nv[0], -nv[1], -nv[2], 0.0f},
                  {0.5f * R[0], 0.5f * R[1], 0.5f * R[2], 0.5f},
                  {0.0f, 0.0f, 0.0f, 1.0f}};
      GXLoadTexMtxImm(post, GX_PTTEXMTX0, GX_MTX3x4);
      GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1, GX_TRUE, GX_PTTEXMTX0);
    } else {
      // per pixel, projectively: s = -n.p, t = 0.5 R.p + 0.5 q, q = the depth (-p.z), divided per pixel; the eye's
      // direction is p / |p|, and p / q differs from it only by the angle off the view's axis
      Mtx pm;
      for (int c = 0; c < 4; c++) {
        const float px = mv[0][c], py = mv[1][c], pz = mv[2][c];
        pm[0][c] = -(nv[0] * px + nv[1] * py + nv[2] * pz);
        pm[1][c] = 0.5f * (R[0] * px + R[1] * py + R[2] * pz) - 0.5f * pz;
        pm[2][c] = -pz;
      }
      GXLoadTexMtxImm(pm, GX_TEXMTX1, GX_MTX3x4);
      GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    }
    // texcoord 2: the sparkles, drifting two ways: on the surface itself, a tile every lk.sparkleSize game units
    // (the model's units times the model-view's scale), or the first way, on its own UVs four times as fine (which
    // on a big sheet made each dot metres wide)
    const float du = 0.021f * t + 0.004f * std::sin(t * 0.9f), dv = -0.013f * t + 0.005f * std::sin(t * 0.7f + 2.0f);
    if (lk.sparkleSize > 0.0f) {
      const float sc = std::sqrt(mv[0][0] * mv[0][0] + mv[1][0] * mv[1][0] + mv[2][0] * mv[2][0]);
      const float k = sc / lk.sparkleSize;
      // two axes along the surface (its mean normal n, model space)
      const bool flat = std::fabs(n[1]) >= 0.9f;
      const float up[3] = {flat ? 1.0f : 0.0f, flat ? 0.0f : 1.0f, 0.0f};
      float a[3] = {up[1] * n[2] - up[2] * n[1], up[2] * n[0] - up[0] * n[2], up[0] * n[1] - up[1] * n[0]};
      const float al = std::sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
      for (float& c : a) {
        c = al > 1e-6f ? c / al : c;
      }
      const float b[3] = {n[1] * a[2] - n[2] * a[1], n[2] * a[0] - n[0] * a[2], n[0] * a[1] - n[1] * a[0]};
      Mtx sm = {{a[0] * k, a[1] * k, a[2] * k, du}, {b[0] * k, b[1] * k, b[2] * k, dv}, {0.0f, 0.0f, 0.0f, 1.0f}};
      GXLoadTexMtxImm(sm, GX_TEXMTX2, GX_MTX2x4);
      GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX2);
    } else {
      const float k = 4.0f;
      Mtx sm = {{k, 0.0f, 0.0f, du}, {0.0f, k, 0.0f, dv}, {0.0f, 0.0f, 1.0f, 0.0f}};
      GXLoadTexMtxImm(sm, GX_TEXMTX2, GX_MTX2x4);
      GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2);
    }
    gens = 3;
    GXLoadTexObj(&mk.ramp, GX_TEXMAP1);
    GXLoadTexObj(&mk.sparkle, GX_TEXMAP2);
    // the sheen's colour: the sky's (a pale blue); the glint's: white; both times the room's post colour.
    // (Registers: REG0 is the water's own; REG1 and REG2 are emission's, K0 the drawer's post stage's)
    // A screen-space reflection's water (the SSR option: dou_00's cave pool, the sewers' waterways, the puddles): the
    // port has no screen-space reflection, so the sheen is the environment colour a reflection that finds nothing
    // takes (ours, the textbook fallback): the room set's sky (rset::skyColour), shown (gamma 2.2, clamped).
    // ours: a clear sky's blue by default (the set's sky, tint x the diffuse cube's mean, came out warm in gor_01:
    // its tint is the sun's); $TTYD_REMAKE_SSRSKY=1: the set's sky
    static const bool ssrSkyOff = [] {
      const char* e = std::getenv("TTYD_REMAKE_SSRSKY");
      return e == nullptr || e[0] != '1';
    }();
    GXColor sheen{0x4A, 0x9E, 0xE3, 0xFF};
    float sky[3];
    if (mi.ssr && !ssrSkyOff && rset::skyColour(sky)) {
      for (int k = 0; k < 3; k++) {
        const uint8_t v = uint8_t(std::clamp(std::pow(std::clamp(sky[k], 0.0f, 1.0f), 1.0f / 2.2f), 0.0f, 1.0f) * 255.0f + 0.5f);
        (k == 0 ? sheen.r : k == 1 ? sheen.g : sheen.b) = v;
      }
    }
    GXSetTevKColor(GX_KCOLOR1, scaled(sheen, 1.0f, sCur.post));
    GXSetTevKColor(GX_KCOLOR2, scaled(GXColor{0xFF, 0xFF, 0xF4, 0xFF}, 1.0f, sCur.post));
    // PREV = lerp(PREV, sky, the Fresnel weight); blended water: alpha = lerp(alpha, 1, it) (less see-through
    // where it's seen edge-on)
    // (a sheet painted to be seen unlit, emission 1 and more: muj_00's ocean, whose texture already lightens to
    // the horizon, takes no Fresnel sky of ours: it drew a hard cyan band at the horizon)
    if (emission < 0.999f) {
      GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
      GXSetTevKColorSel(GXTevStageID(st), GX_TEV_KCSEL_K1);
      GXSetTevKAlphaSel(GXTevStageID(st), GX_TEV_KASEL_1);
      GXSetTevColorIn(GXTevStageID(st), GX_CC_CPREV, GX_CC_KONST, GX_CC_TEXA, GX_CC_ZERO);
      if (trans) {
        GXSetTevAlphaIn(GXTevStageID(st), GX_CA_APREV, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
      } else {
        GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
      }
      GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      stageCommon(st);
      st++;
    }
    // REG0 = the sparkle texture (the broad glint's floor and the dots) x white
    GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR_NULL);
    GXSetTevKColorSel(GXTevStageID(st), GX_TEV_KCSEL_K2);
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
    GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    stageCommon(st);
    st++;
    // PREV += the glint (the ramp's colour, where the eye's ray off the water meets the light) x REG0
    GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_CPREV);
    GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    stageCommon(st);
    st++;
  }
  GXSetNumTexGens(u8(std::max(gens, sCur.minGens)));
  GXSetNumTevStages(u8(st));
  sCur.nowStages = st;
  sCur.nowGens = std::max(gens, sCur.minGens);
}

void baseStages(int stages, int texGens) {
  sCur.base = std::max(1, stages);
  sCur.minGens = std::max(1, texGens);
  sCur.nowStages = sCur.base;
  sCur.nowGens = sCur.minGens;
}


float opacityAt(const Mats* m, const char* anim, float frame, float* frames) {
  if (frames != nullptr) {
    *frames = 0.0f;
  }
  if (m == nullptr || anim == nullptr) {
    return 1.0f;
  }
  std::vector<Values> v(m->mats.size());
  for (size_t i = 0; i < m->mats.size(); i++) {
    v[i] = m->mats[i].base;
  }
  float least = 1.0f;
  for (const MatAnim& a : m->anims) {
    if (a.name != anim) {
      continue;
    }
    if (frames != nullptr) {
      *frames = a.frames;
    }
    applyAnim(*m, a, std::min(frame, a.frames), v);
    for (const Track& t : a.tracks) {
      if (t.param == kOpacity && t.mat >= 0 && size_t(t.mat) < v.size()) {
        least = std::min(least, std::clamp(v[size_t(t.mat)].opacity, 0.0f, 1.0f));
      }
    }
  }
  return least;
}

float matOpacityAt(const Mats* m, const char* anim, int mat) {
  if (m == nullptr || anim == nullptr || mat < 0 || size_t(mat) >= m->mats.size()) {
    return -1.0f;
  }
  for (const MatAnim& a : m->anims) {
    if (!rtNameEq(anim, a.name.c_str())) {
      continue;
    }
    std::vector<Values> v(m->mats.size());
    for (size_t i = 0; i < m->mats.size(); i++) {
      v[i] = m->mats[i].base;
    }
    applyAnim(*m, a, a.frames, v);
    for (const Track& t : a.tracks) {
      if (t.param == kOpacity && t.mat == mat) {
        return std::clamp(v[size_t(mat)].opacity, 0.0f, 1.0f);
      }
    }
    return 1.0f;
  }
  return -1.0f;
}

void current(int& stages, int& texGens) {
  stages = sCur.nowStages;
  texGens = sCur.nowGens;
}

float lastEmission() { return sLastEmission; }
bool lastEmissionSet() { return sLastEmissionSet; }
void lastEmissionXY(float& x, float& y) {
  x = sLastEmitX;
  y = sLastEmitY;
}
bool lastSrt(float out[2][4]) {
  std::memcpy(out, sLastSrt, sizeof sLastSrt);
  return sLastSrtOn;
}

void end() {
  if (sCur.dirty) {
    plain();
  }
  sCur.m = nullptr;
}

// ------------------------------------------------------------------------------------- the room's water ---
namespace {

// a GameCube part that is the room's water: "mizu", "sui", "umi", "nami", "kawa" as a word of its name
bool gcWater(const char* part) {
  std::string s(part);
  for (char& c : s) {
    c = char(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c);
  }
  for (const char* w : {"mizu", "sui", "umi", "nami", "kawa"}) {
    const size_t n = std::strlen(w);
    for (size_t at = s.find(w); at != std::string::npos; at = s.find(w, at + 1)) {
      const bool startOk = at == 0 || s[at - 1] == '_' || (s[at - 1] >= '0' && s[at - 1] <= '9');
      const char e = at + n < s.size() ? s[at + n] : '\0';
      const bool endOk = e == '\0' || e == '_' || (e >= '0' && e <= '9');
      if (startOk && endOk) {
        return true;
      }
    }
  }
  return false;
}

// a remake placement (data_Mobj record name) that is water
bool remakeWater(const char* rec) {
  const std::string s(rec);
  for (const char* w : {"Water", "River", "Sea", "Wave", "Ocean", "Pond", "Fountain", "Overflow", "Horizon"}) {
    if (hasWord(s, w)) {
      return true;
    }
  }
  return false;
}

// per room: whose water draws (judged on captures; rooms not listed keep the room packets' choices)
struct WaterPick {
  const char* room;
  bool remake; // the remake's water placements, the GameCube's water parts left out
};
const WaterPick kWaterPicks[] = {
    // the remake's sea and wave strips, the GameCube's sea left out (the bar is the remake's own look;
    // with both drawn, the strips stood as pale quads on the GameCube's sea)
    {"muj_00", true},
    // the Pirate's Grotto: every room with a room-wide remake water sheet (the cave water sheets, A..K, plus the L/M strips
    // and WaveCave rows). The kept GameCube water (s0x_sui*, S_nami*) drew over the remake's rock: dou_12's arches
    // and back walls came out the GameCube water's blue and bubble picture (r3dscore_b2), where the
    // remake (and the offline reference render, which draws only the remake's water) shows its grey-brown stone.
    // $TTYD_REMAKE_WATER=gc puts the GameCube's back for A/B
    {"dou_00", true},
    {"dou_02", true},
    {"dou_03", true},
    {"dou_04", true},
    {"dou_05", true},
    {"dou_07", true},
    {"dou_08", true},
    {"dou_09", true},
    {"dou_10", true},
    {"dou_11", true},
    {"dou_12", true},
    {nullptr, false},
};

int waterMode(const char* room) {
  // 0: as the room packets set it, 1: the GameCube's, 2: the remake's
  if (const char* e = std::getenv("TTYD_REMAKE_WATER"); e != nullptr && e[0] != '\0') {
    return std::strcmp(e, "gc") == 0 ? 1 : std::strcmp(e, "remake") == 0 ? 2 : 0;
  }
  for (const WaterPick* p = kWaterPicks; room != nullptr && p->room != nullptr; p++) {
    if (std::strcmp(p->room, room) == 0) {
      return p->remake ? 2 : 1;
    }
  }
  return 0;
}

} // namespace

bool isGcWater(const char* part) { return part != nullptr && gcWater(part); }
bool isRemakeWater(const char* name) { return name != nullptr && remakeWater(name); }

bool keepGc(const char* room, const char* part) {
  return part == nullptr || waterMode(room) != 2 || !gcWater(part);
}

bool claimRemake(const char* room, const char* record) {
  return record == nullptr || waterMode(room) != 2 || !remakeWater(record);
}

bool dropRemake(const char* room, const char* model) {
  return model != nullptr && waterMode(room) == 1 && remakeWater(model);
}

} // namespace rmat
