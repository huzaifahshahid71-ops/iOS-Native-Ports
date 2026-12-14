// Remake effects (port/include/port/remake_fx.h): the Switch remake's particle sets read at run time from the folder
// the player extracted from their own copy (effect/particle/<FILE>.ptcl.zst, VFXB), run on the CPU and drawn
// through GX as camera-facing or flat quads. The particle sets' own shaders are not used: each
// emitter's own numbers drive a plain particle system: emission, volume, velocity, gravity, air resistance, spin,
// key-framed colour, alpha and scale, UV atlases, blend and depth. Written from the layouts in the player's files
// (the remake's own effect files) and the field names of the MIT-licensed EffectLibrary; no code
// copied. Names and numbers only in the repository.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "remake_fx.h"

#include "remake_tex.h"
#include "room_params.h" // (the room's light: an effect on the HDR path takes its exposure and tone curve)
#include "room_set.h"
#include "room_lamps.h" // (the effects' own lamps join the room's: effectLampsFeed)
#if __has_include("remake_perf.h")
#include "remake_perf.h" // (the remake look's quality tier: Light thins the room's ambient effects)
#define REMAKE_FX_HAS_TIER 1
#endif

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

#include <dolphin/gx.h>
#include <dolphin/mtx.h>

#include "port/remake_music.h"
#include "port/remake_look.h" // portRemakeRoomLight: the room light's tier (its soft fades at Full)
#include "port/room_light.h"  // portRoomLightGlowLevelAlpha: a glowing deferred particle's mark
extern "C" int portRemake3dLightWanted(void); // remake_3d_api/room_light.inc: a remake room lit this frame
#include "port/remake_elf.h"
#include "port/remake_names.h"
#include "port/remake_theatre.h" // portRemake3dRoomActive: the upright quads' pivot rule over a remake room

namespace fs = std::filesystem;

namespace {

#define FLOG(...) (std::printf("[remakefx] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

bool envOn(const char* k) {
  const char* v = std::getenv(k);
  return v != nullptr && v[0] == '1';
}

float envF(const char* k, float def) {
  const char* v = std::getenv(k);
  return v != nullptr && v[0] != '\0' ? float(std::atof(v)) : def;
}

// said once per text (missing sets, emitter kinds not drawn)
void sayOnce(const std::string& s) {
  static std::set<std::string> said;
  if (said.insert(s).second) {
    FLOG("%s", s.c_str());
  }
}

// the size of one remake unit in GameCube units (the rooms' fitted scale) and remake frames per GameCube frame (the
// remake runs its effects at 30 fps, the GameCube at 60): guesses for the first captures
float unitScale() {
  static const float s = envF("TTYD_REMAKE_FX_SCALE", 9.9f);
  return s;
}
float frameRate() {
  static const float r = envF("TTYD_REMAKE_FX_RATE", 0.5f);
  return r;
}
// the effect models (the damage star, the recovery heart and flower) times this over the unit (a guess for the
// first captures)
float modelScale() {
  static const float s = envF("TTYD_REMAKE_FX_MODEL_SCALE", 1.0f);
  return s;
}
// the remake's own per-set scale (its effect data file in data/: the set table, a 0x98-byte record per set, scale xyz at
// +0x6C, uniform in every case). Only 15 of its 1159 sets are not 1, so the unit above stays the size of a remake
// unit. Sets flagged for the 2D layer (+0x68 bit 0x100: the Star Points, Starpower, Bingo_kirakira, the _2D sets) or the
// screen (0x200: Starstone_Get, the sunlight flares) carry 30 to 50 there, a screen-space size: drawn in the world
// here, they keep 1. The record's translate (+0x78) and rotate (+0x88) are left out: they are offsets from the node
// the remake attaches a set to (the hammer smoke's -90 degrees would turn its rising smoke into the screen), which
// the GameCube spawn point already stands in for ($TTYD_REMAKE_FX_SET_SCALE=0: every set at 1).
// Read at run time from the player's file (an AArch64 relocatable object: the record's name pointer at +0 is a
// RELA entry into .rodata.str1.1, so the name is that string section at the relocation's addend)
const std::string& root();
uint32_t rd32(const uint8_t* p);
uint64_t rd64(const uint8_t* p);
float rdf(const uint8_t* p);

std::unordered_map<std::string, float> loadSetScales() {
  std::unordered_map<std::string, float> out;
  const std::string& rt = root();
  std::vector<uint8_t> d;
  if (rt.empty() || !rtex::readFile((fs::path(rt) / "data" / rtNameOf("#h4f59d74f1f20b123.elf.zst")).string(), d)) {
    FLOG("the effect data not readable: every set at scale 1");
    return out;
  }
  const size_t n = d.size();
  auto bad = [&]() {
    FLOG("the effect data: not the expected layout, every set at scale 1");
    return std::unordered_map<std::string, float>{};
  };
  if (n < 0x40 || std::memcmp(d.data(), "\x7f" "ELF", 4) != 0 || d[4] != 2 || d[5] != 1) {
    return bad();
  }
  const uint64_t shoff = rd64(&d[0x28]);
  const uint32_t shentsize = rd32(&d[0x3A]) & 0xFFFF;
  const uint32_t shnum = rd32(&d[0x3C]) & 0xFFFF;
  if (shentsize < 0x40 || shoff > n || uint64_t(shnum) * shentsize > n - shoff) {
    return bad();
  }
  struct Sec {
    uint32_t type, link, info;
    uint64_t off, size;
  };
  std::vector<Sec> sh(shnum);
  for (uint32_t i = 0; i < shnum; i++) {
    const uint8_t* s = &d[shoff + uint64_t(i) * shentsize];
    sh[i] = {rd32(s + 4), rd32(s + 0x28), rd32(s + 0x2C), rd64(s + 0x18), rd64(s + 0x20)};
    if (sh[i].type != 8 && (sh[i].off > n || sh[i].size > n - sh[i].off)) { // (8: NOBITS)
      return bad();
    }
  }
  // a NUL-ended name inside a section, or null
  auto cstr = [&](const Sec& s, uint64_t at) -> const char* {
    if (at >= s.size) {
      return nullptr;
    }
    const char* p = reinterpret_cast<const char*>(&d[s.off + at]);
    return strnlen(p, size_t(s.size - at)) < size_t(s.size - at) ? p : nullptr;
  };
  // the symbol eft::data::s_data and its count eft::data::s_dataCount
  int dataSec = -1;
  uint64_t dataOff = 0;
  uint32_t count = 0;
  for (const Sec& s : sh) {
    if (s.type != 2 || s.link >= shnum) { // SYMTAB
      continue;
    }
    for (uint64_t o = 0; o + 24 <= s.size; o += 24) {
      const uint8_t* y = &d[s.off + o];
      const uint32_t shndx = rd32(y + 6) & 0xFFFF;
      const char* name = cstr(sh[s.link], rd32(y));
      if (name == nullptr || shndx >= shnum) {
        continue;
      }
      const uint64_t val = rd64(y + 8);
      if (rtNameEq("#hf395c34e3ce1b763", name)) {
        dataSec = int(shndx);
        dataOff = val;
      } else if (rtNameEq("#h21775818352c1d0e", name) && val + 4 <= sh[shndx].size) {
        count = rd32(&d[sh[shndx].off + val]);
      }
    }
  }
  constexpr uint64_t kRec = 0x98;
  if (dataSec < 0 || count == 0 || dataOff > sh[dataSec].size || count * kRec > sh[dataSec].size - dataOff) {
    return bad();
  }
  // the name pointers: RELA entries against the record section (sh_info) at a record's +0
  for (const Sec& r : sh) {
    if (r.type != 4 || r.info != uint32_t(dataSec) || r.link >= shnum) { // RELA
      continue;
    }
    const Sec& syms = sh[r.link];
    for (uint64_t o = 0; o + 24 <= r.size; o += 24) {
      const uint8_t* e = &d[r.off + o];
      const uint64_t at = rd64(e);
      if (at < dataOff || (at - dataOff) % kRec != 0 || at - dataOff >= count * kRec) {
        continue;
      }
      const uint64_t symIdx = rd64(e + 8) >> 32;
      if (symIdx * 24 + 24 > syms.size) {
        continue;
      }
      const uint8_t* y = &d[syms.off + symIdx * 24];
      const uint32_t shndx = rd32(y + 6) & 0xFFFF;
      if (shndx >= shnum) {
        continue;
      }
      const char* name = cstr(sh[shndx], rd64(y + 8) + rd64(e + 16));
      if (name == nullptr) {
        continue;
      }
      const uint8_t* rec = &d[sh[dataSec].off + at];
      const uint32_t flags = rd32(rec + 0x68);
      const float s = rdf(rec + 0x6C); // (x; y and z are the same in every record)
      // the 2D-layer (0x100) and screen (0x200) sets' sizes are screen sizes: in the world they keep 1
      if ((flags & 0x300) == 0 && s > 0.0f && s != 1.0f) {
        out[name] = s;
      }
    }
  }
  FLOG("the effect data: %u sets, %zu with their own scale", count, out.size());
  return out;
}

float setScale(const std::string& set) {
  static const bool on = envF("TTYD_REMAKE_FX_SET_SCALE", 1.0f) != 0.0f;
  if (!on) {
    return 1.0f;
  }
  static const std::unordered_map<std::string, float> scales = loadSetScales();
  auto it = scales.find(set);
  return it != scales.end() ? it->second : 1.0f;
}
// stage sets: the remake places the set's emitters on the battle stage itself (Kirakira's shower pours from x -15,
// y 30 remake units across to the enemies) and starts it once, where the GameCube makes one small effect per star
// (Shooting Star: 60 sstar_n64 from random places). Started at the stage's centre, never following, and later
// GameCube effects of the run take the live set over instead of starting more, so it ends with the last of them
// (the anchor census, fx7/census.py: spread > 300 units on a per-star row). $TTYD_REMAKE_FX_STAGE=0: one set per
// effect at its place, as before
bool stageSet(const std::string& set) {
  static const char* const kStage[] = {"#h96df17d49e4d2639", "#h4a21d1bc68a93b63"};
  static const bool on = envF("TTYD_REMAKE_FX_STAGE", 1.0f) != 0.0f;
  if (on) {
    for (const char* k : kStage) {
      if (rtNameEq(k, set.c_str())) {
        return true;
      }
    }
  }
  return false;
}

// the battle stage's dry ice: the remake's left and right fogs (the stage script plays these two for the GameCube's
// one fog over the whole stage, remake_fx_nozle_pc.c)
bool dryIceSet(const std::string& set) {
  static const char* const kDryIce[] = {"#h4f89552abaeb0f71", "#h4f895f2abaeb206f"};
  for (const char* k : kDryIce) {
    if (rtNameEq(k, set.c_str())) {
      return true;
    }
  }
  return false;
}
// our gain on a set: 3 on the dry ice (ours, by eye on hei_03). $TTYD_REMAKE_FX_DRYICE_GAIN: every dry-ice set's gain
float setGain(const std::string& set) {
  static const float forced = envF("TTYD_REMAKE_FX_DRYICE_GAIN", -1.0f);
  if (!dryIceSet(set)) {
    return 1.0f;
  }
  return forced >= 0.0f ? forced : 3.0f;
}

// the stage dry ice's own timings (its sets, dryIceSet): each emitter a point at the set's origin sending out one
// particle at a time over the whole sphere, every 100 frames (the side fogs' puffs every 80 to 120), living 100 frames
// (the puffs 350, give or take 20); an emitter whose particles are infinite (each fog's two wide, low cards) keeps its
// one card for the fog's whole life. The set runs until the game stops it, its emitters' one-time flag aside (it was
// freed once the first cards died: the bank showed for 100 frames, then only the puffs); its alpha in over its
// first 50 frames and out over 50 once it stops. REMAKE_GAP(11.3): the particles' size, speed and spread are not
// settled: ours as the emitters' own fields read (velocity, scale, their random parts).
// $TTYD_REMAKE_FX_DRYICE_TIMES=0: the emitters' own fields as read, as before
constexpr float kDryFade = 50.0f;
bool dryIceTimed(const std::string& set) {
  static const bool on = envF("TTYD_REMAKE_FX_DRYICE_TIMES", 1.0f) != 0.0f;
  return on && dryIceSet(set);
}
struct Emitter;
bool dryIceLong(const Emitter& e); // (with the emitter, below)

// a PROP row's fit: the GameCube model's height and middle (its own units, at the effect's scale 1) that the
// remake model is sized and placed to. remakeUnit: sized by the remake's own unit instead (unitScale, the stage's
// proportions: its props are made to the remake's stage), the model's own y `base` on the GameCube point (its
// animations stand it up from there). once: the model's animation plays through one time and the model stays for
// it after the GameCube effect has ended (the Refund coin's hop is 30 remake frames, the GameCube coins 14 frames)
struct PropFit {
  float height, middle;
  bool remakeUnit = false;
  float base = 0;
  bool once = false;
};
PropFit propFit(const char* func, int type) {
  // eff_starstone: diamond_1's y runs -16072..19362 (s16, 11 fraction bits) times the work's 1.5 x scale
  if (std::strcmp(func, "effStarStoneEntry") == 0) {
    return {(19362.0f + 16072.0f) / 2048.0f * 1.5f, (19362.0f - 16072.0f) / 2048.0f * 0.5f * 1.5f};
  }
  // the stage's falling props (eff_fall: the caterpillar, fork, tub, bucket; Mobj_Stg*_btl): their origin on the
  // floor, their C1_Hit_C2 animations land, bounce and roll them from there (eff_fall.c's hook picks the animation)
  if (std::strcmp(func, "effFallEntry") == 0 && (type == 1 || type == 2 || type == 4 || type == 5)) {
    return {0.0f, 0.0f, true, 0.0f, false};
  }
  // the spotlight: its cover hangs to y -1.2 below the origin, so the origin stands that far over the floor
  if (std::strcmp(func, "effFallEntry") == 0 && type == 8) {
    return {0.0f, 0.0f, true, -1.2f, false};
  }
  // the meteor's and Bowser's C1 are their whole act (199 and 420 remake frames, the GameCube's about 165 and 410
  // GameCube frames): played once through from the floor point, past the GameCube effect's end
  if (std::strcmp(func, "effFallEntry") == 0 && (type == 6 || type == 7)) {
    return {0.0f, 0.0f, true, 0.0f, true};
  }
  // the Refund coin (item/Item_Coin): C1_M_Touch lifts the coin from y 2.85 to 7.15 and turns it once, so its start
  // is on the GameCube coin's middle and it hops up from there
  if (std::strcmp(func, "effCoinN64Entry") == 0) {
    return {0.0f, 0.0f, true, 2.85f, true};
  }
  return {20.0f, 10.0f};
}

// the remake model swaps (PROP and BACKDROP rows), each with its own way back to the GameCube look for an A/B:
// $TTYD_REMAKE_FX_PROP_WORM=0 the big caterpillar, _PROP_STAGE=0 the fork, tub and bucket, _COIN=0 the Refund
// coin (with its Coin_Get set), _SUBSPACE=0 the item-get backdrops (partner intro, Crystal Star, key items). Off:
// none of the effect's rows start, so the GameCube effect draws as it did
bool swapOff(const char* func, int type) {
  struct Swap {
    const char* entry;
    int type; // -1 any
    const char* env;
  };
  static const Swap kSwaps[] = {{"effFallEntry", 1, "TTYD_REMAKE_FX_PROP_WORM"},
                                {"effFallEntry", 2, "TTYD_REMAKE_FX_PROP_STAGE"},
                                {"effFallEntry", 4, "TTYD_REMAKE_FX_PROP_STAGE"},
                                {"effFallEntry", 5, "TTYD_REMAKE_FX_PROP_STAGE"},
                                {"effFallEntry", 6, "TTYD_REMAKE_FX_PROP_STAGE"},
                                {"effFallEntry", 7, "TTYD_REMAKE_FX_PROP_STAGE"},
                                {"effFallEntry", 8, "TTYD_REMAKE_FX_PROP_STAGE"},
                                {"effCoinN64Entry", -1, "TTYD_REMAKE_FX_COIN"},
                                {"effItemGetEntry", 0, "TTYD_REMAKE_FX_SUBSPACE"},
                                {"effItemGetEntry", 1, "TTYD_REMAKE_FX_SUBSPACE"},
                                {"effItemGetEntry", 3, "TTYD_REMAKE_FX_SUBSPACE"}};
  for (const Swap& k : kSwaps) {
    if (std::strcmp(k.entry, func) == 0 && (k.type == -1 || k.type == type)) {
      return envF(k.env, 1.0f) == 0.0f;
    }
  }
  return false;
}

// burst effects: the GameCube makes one small effect per piece in a single frame, where the remake starts its set
// once (the Yux barriers and Grodus's: 20 glass_n64 2 shards around the unit; their remake units name
// enBRA_BTL_Barrier_Break once). The pieces made before the set's first tick join it: it stands at
// their mean (the unit) and never follows, and the last piece holds it, so it ends with them.
// $TTYD_REMAKE_FX_BURST=0: one set per piece, as before
bool burstSet(const char* func, int type) {
  struct Burst {
    const char* entry;
    int type; // -1 any
  };
  static const Burst kBurst[] = {{"effGlassN64Entry", 2}, {"effMist2Entry", 0}}; // (tik_05's six door puffs)
  static const bool on = envF("TTYD_REMAKE_FX_BURST", 1.0f) != 0.0f;
  if (on) {
    for (const Burst& k : kBurst) {
      if (std::strcmp(k.entry, func) == 0 && (k.type == -1 || k.type == type)) {
        return true;
      }
    }
  }
  return false;
}

// top-anchored effects: the GameCube spawns them at the top of their fall, where the remake's set stands on the
// ground and raises its own emitters (hokori_n64: every caller, Earthquake's (0, 300, 0) and the field rooms' 200 to
// 300, is the ceiling, and EVT_S0_024_Dust pours from 248 up, so the dust began 248 above the GameCube's own and the
// Earthquake's off the top). The set is lowered by its highest emitter, so its fall starts at the GameCube point. Not
// the stage falls (eff_fall: the GameCube point is the floor, the caterpillars' +188 already right).
// $TTYD_REMAKE_FX_TOP=0: placed at the GameCube point, as before
bool topAnchored(const char* func, int type) {
  struct Top {
    const char* entry;
    int type; // -1 any
  };
  static const Top kTop[] = {{"effHokoriN64Entry", 0}, {"effHokoriN64Entry", 1}};
  static const bool on = envF("TTYD_REMAKE_FX_TOP", 1.0f) != 0.0f;
  if (on) {
    for (const Top& k : kTop) {
      if (std::strcmp(k.entry, func) == 0 && (k.type == -1 || k.type == type)) {
        return true;
      }
    }
  }
  return false;
}

// distortion emitters (Dst_*, Distortion, the refraction pass, the status icons' heat shimmer): the picture behind is
// copied (portRemakeFxScreen) and drawn back through the particle shifted by its texture's two channels (128 none),
// at most this many screen pixels; the remake's own strength is in its shader, not the dump, so a guess.
// $TTYD_REMAKE_FX_DISTORT=0 leaves them out, as before
float distortPx() {
  static const float px = envF("TTYD_REMAKE_FX_DISTORT", 6.0f);
  return px;
}

// a texture name that is a distortion map (efft_*_dst01, *_dstloop, *distortion*, *_flow02, *_nml)
bool isWarpMap(const std::string& n) {
  return n.find("dst") != std::string::npos || n.find("distortion") != std::string::npos ||
         n.find("flow") != std::string::npos || n.find("nml") != std::string::npos;
}

// warp emitters (Emitter::warp): texture 1 shifted by texture 0's two channels, at most this many of its texels (a
// guess: the shader is the remake's); $TTYD_REMAKE_FX_WARP=0 draws texture 1 unshifted, -1 the old way (texture 0)
float warpTexels() {
  static const float t = envF("TTYD_REMAKE_FX_WARP", 6.0f);
  return t;
}

// when the GameCube effect ends first, its sets fade out over this many remake frames (0: their particles finish)
float stopFade() {
  static const float f = envF("TTYD_REMAKE_FX_FADE", 15.0f);
  return f;
}

// the extracted folder: the same search as remake_3d.cpp's ($TTYD_REMAKE_ROOT, else the remake music's folder or a
// parent of it)
const std::string& root() {
  static std::string r;
  static bool looked = false;
  if (looked) {
    return r;
  }
  looked = true;
  if (rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) { // (another remake release: nothing loaded, as remake_3d's root)
    return r;
  }
  for (const std::string& t : rtex::rootTries()) { // (a folder picked on Android too: remake_tex.h)
    const fs::path p(t);
    if (rtex::isDir((p / "effect" / "particle").string())) {
      r = p.string();
      FLOG("folder %s", r.c_str());
      return r;
    }
  }
  FLOG("no remake folder with effect/particle found");
  return r;
}

uint32_t rd32(const uint8_t* p) {
  uint32_t v;
  std::memcpy(&v, p, 4);
  return v;
}
int32_t rdi(const uint8_t* p) { return int32_t(rd32(p)); }
uint64_t rd64(const uint8_t* p) {
  uint64_t v;
  std::memcpy(&v, p, 8);
  return v;
}
float rdf(const uint8_t* p) {
  float v;
  std::memcpy(&v, p, 4);
  return std::isfinite(v) ? v : 0.0f;
}
void rdf3(const uint8_t* p, float* out) {
  for (int i = 0; i < 3; i++) {
    out[i] = rdf(p + i * 4);
  }
}

// a small fast random source, 0..1
uint32_t sRng = 0x2545F491u;
float rnd01() {
  sRng ^= sRng << 13;
  sRng ^= sRng >> 17;
  sRng ^= sRng << 5;
  return float(sRng >> 8) * (1.0f / 16777216.0f);
}
float rndPm() { return rnd01() * 2.0f - 1.0f; }

// ------------------------------------------------------------------------------------------------- the table ---

enum { FX_ANY, FX_FIELD, FX_BATTLE };
// FX_SCRIPT: settled by reading the scripts (fx #8) and drawn like FX_LIKELY; $TTYD_REMAKE_FX_SCRIPT=0 leaves them out for
// an A/B against the rows before (they become FX_LIKELY once a capture agrees)
// FX_UNREACH: a guess no game script or code ever reaches (no caller, or every caller has a more specific row);
// FX_PORTONLY: a guess only the port's own additions reach (the PM64 bosses and partners), so nothing in the game
// settles it. Both draw only with $TTYD_REMAKE_FX_GUESS=1, as guesses do; they keep the open-guess count honest.
enum { FX_SURE, FX_LIKELY, FX_GUESS, FX_SCRIPT, FX_UNREACH, FX_PORTONLY };
enum { kRowSet, kRowModel, kRowNone, kRowProp, kRowHide, kRowBackdrop };

struct Row {
  const char* entry;
  int type, where;
  const char* area;
  const char* file;
  const char* set;
  int how, kind;
  const char* anim = ""; // a PROP row: the animation that poses the model (its visibility picks the part)
};

const Row kRows[] = {
#define REMAKE_FX(entry, type, where, area, file, set, how) {entry, type, where, area, file, set, how, kRowSet},
#define REMAKE_FX_MODEL(entry, type, where, model, how) {entry, type, where, "", "CMN", model, how, kRowModel},
#define REMAKE_FX_NONE(entry, type, why) {entry, type, FX_ANY, "", "", "", FX_SURE, kRowNone},
#define REMAKE_FX_PROP(entry, type, where, area, path, model, anim, how) {entry, type, where, area, path, model, how, kRowProp, anim},
// the remake draws nothing for this effect (its look is part of another set): the GameCube effect is hidden, no set
#define REMAKE_FX_HIDE(entry, type, where, area, how) {entry, type, where, area, "", "", how, kRowHide},
// a remake model drawn over the whole view behind the effect, in its camera's space (the item-get backdrop); the
// variant names its Main_Albedo_ colour ("Party")
#define REMAKE_FX_BACKDROP(entry, type, where, area, path, model, variant, how) {entry, type, where, area, path, model, how, kRowBackdrop, variant},
// a status landing (remake_fx_pc.c turns the N64 stamp battle_damage makes for it into "@status", the status as type)
// and its failure ("@status_miss": the chance roll missed, portRemakeFxStatusMiss) when the row names a _Miss set
#define REMAKE_FX_STATUS(status, set, miss, how)                                                                    \
  {"@status", status, FX_BATTLE, "", "CMN", set, how, kRowSet},                                                   \
      {"@status_miss", status, FX_BATTLE, "", "CMN", miss, how, (miss)[0] != '\0' ? kRowSet : kRowNone},
#include "../../src/common/remake_3d_fx.inc"
#undef REMAKE_FX
#undef REMAKE_FX_MODEL
#undef REMAKE_FX_NONE
#undef REMAKE_FX_PROP
#undef REMAKE_FX_HIDE
#undef REMAKE_FX_BACKDROP
#undef REMAKE_FX_STATUS
};

// a row with its keys made the player's names (at use: they are known only once the player's files are read)
Row named(const Row& r) {
  Row o = r;
  o.file = rtNameOf(r.file);
  o.set = rtNameOf(r.set);
  o.anim = rtNameOf(r.anim);
  return o;
}

// ------------------------------------------------------------------------------------------- the emitters ---

struct Key {
  float v[3], t;
};
struct Keys {
  int n = 0;
  Key k[8];
};

// linear between keys, held before the first and after the last; no keys: 1
void keysAt(const Keys& ks, float t, float out[3]) {
  if (ks.n <= 0) {
    out[0] = out[1] = out[2] = 1.0f;
    return;
  }
  const Key* k = ks.k;
  if (ks.n == 1 || t <= k[0].t) {
    std::memcpy(out, k[0].v, sizeof(float) * 3);
    return;
  }
  for (int i = 1; i < ks.n; i++) {
    if (t <= k[i].t) {
      const float span = k[i].t - k[i - 1].t;
      const float f = span > 1e-6f ? (t - k[i - 1].t) / span : 1.0f;
      for (int c = 0; c < 3; c++) {
        out[c] = k[i - 1].v[c] + (k[i].v[c] - k[i - 1].v[c]) * f;
      }
      return;
    }
  }
  std::memcpy(out, k[ks.n - 1].v, sizeof(float) * 3);
}

// the volume types (eft's order): point, circle, circle in equal steps, filled circle, sphere, sphere in equal
// steps (two tables), filled sphere, cylinder, filled cylinder, box, filled box, line, line in equal steps,
// rectangle, primitive
enum Volume {
  kPoint, kCircle, kCircleDiv, kCircleFill, kSphere, kSphereDiv, kSphereDiv64, kSphereFill, kCylinder,
  kCylinderFill, kBox, kBoxFill, kLine, kLineDiv, kRectangle, kPrimitive,
};
// the particle shapes (eft's order): billboard, complex billboard, Y billboard, polygon XY, polygon XZ,
// velocity-look, velocity-look polygon, Y billboard parallel to the view. 0-6 fit the files' use (5 and 6 carry
// velocity, 4 holds the decals and ground ripples); 7 holds upright flames, glows and the stopwatch meshes, and is
// not the stripes: those are any shape with an EP02/03/04 section
enum Shape { kBill, kBillComplex, kBillY, kPolyXY, kPolyXZ, kVelLook, kVelLookPoly, kBillYParallel };
// how a particle follows its set's moves (eft: SRT, none, translation only)
enum Follow { kFollowAll, kFollowNone, kFollowTrans };

// one texture slot's pattern and UV animation (pattern 0x110 + 0x90i, UV anim 0x2C0 + 0x50i, flags 0xA50 + 0x10i)
struct UvAnim {
  int patType = 0;
  bool scroll = false, scaleAnim = false, invU = false, invV = false;
  int patNum = 1;
  float patFreq = 1;
  int patTable[32] = {};
  float scrollAdd[2] = {}, scrollInit[2] = {}, scrollRnd[2] = {}, uvsAdd[2] = {}, uvsInit[2] = {1, 1},
        uvsRnd[2] = {}, uvScale[2] = {1, 1};
  int div[2] = {1, 1};
  int rep[2] = {1, 1}; // the slot's repetition (flags byte 4: 0 1x1, 1 2x1, 2 1x2, 3 2x2; see readUvAnim)
  // the slot's UV rotation (flags byte 2; uv + 0x30 add a frame, + 0x34 start, + 0x38 random, radians; readUvAnim)
  bool rotOn = false;
  float rotAdd = 0, rotInit = 0, rotRnd = 0;
};

struct Emitter {
  std::string name;
  bool draw = true; // the emitter's own particles drawn (parents of a balloon only carry their children)
  uint32_t callback = 0; // the game's callback id (@0x960): 4/1/5 point lights, 2 spotlights (readEmitter)
  uint32_t path = 0;     // its draw path id (@0x764; pathClass)
  bool distort = false; // its shader bends the picture behind it (the distortion kind, the refraction pass):
                        // drawn as the screen copy shifted by its texture (gxDistort)
  bool warp = false; // a custom shader whose texture 0 is a distortion map bending texture 1, the look itself (the
                     // candles' and torches' flames, the status icons' backgrounds): texture 1 drawn, shifted
                     // by texture 0 (gxWarp)
  // a warp emitter's own strength, u and v (floats @0x100/0x104, in texture-1 UV units): set on every custom-shader
  // emitter whose texture 0 is a distortion map and on no other (las candles 0.075/0.1, cores 0.05/0.03, the
  // Fire Flower's head 0.05, fireball 0.1, sparks 0.3, Burn's flame 0.363/0.25, the status icons 0.018). 0: none read
  float warpStr[2] = {};
  std::string skip; // why it isn't run (the attribute section not drawn yet, "EP05"), "" when it is
  uint64_t meshId = 0; // a G3NT primitive (the file's BFRES model) drawn per particle; 0: a quad
  int stripe = 0, stripePoints = 8; // a trail (EP02/EP03) through each particle's last places, how many kept;
                                    // 4: EP04, one ribbon joining the emitter's particles
  // a trail's alpha at its head (the particle) and its tail: the EP02 floats at +0x1C/+0x20, EP03 +0x20/+0x24 (1/1 on
  // most; Hit_Explosion's and Bob-omb's Trail 1/0, Fireflower's fire trail 0/1). Unread: 1/0, the old guess
  float stripeA0 = 1.0f, stripeA1 = 0.0f;
  int follow = kFollowAll;
  int shaderKind = 0; // 0 normal, 1 distortion, 2 custom
  bool rotAxis[3] = {true, true, true}; // the axes the particle may turn about
  std::vector<Emitter> children;
  // colour, alpha, scale over life
  Keys c0, a0, c1, a1, scale;
  uint8_t colType[4] = {}; // colour0, colour1, alpha0, alpha1: 0 fixed, 1 random key, 2/3 keys
  float col0[4] = {1, 1, 1, 1}, col1[4] = {1, 1, 1, 1};
  float colorScale = 1.0f;
  bool loop[5] = {};
  int loopRate[5] = {};
  // motion
  float grav[3] = {0, -1, 0}, gravScale = 0, air = 1;
  bool worldGrav = false, worldVel = false;
  float velAll = 0, velDirScale = 0, velDir[3] = {0, 1, 0}, velDiffusion = 0, velRnd = 0;
  float rotInit[3] = {}, rotInitRnd[3] = {}, rotAdd[3] = {}, rotRegist = 1, rotAddRnd[3] = {};
  bool rotRev[3] = {};
  int rotType = 0;
  // byte 0x8AC (0 to 3): the quad's pivot. 2 is its bottom edge: Sleepy Sheep's sheep carry 2 and run at the floor
  // (y 0), and drawn from their bottom edge they stand on it (capture r60_fx7). 0, 1 and 3 stay centred, and so do
  // the camera-facing shapes (drawInst: only polygon XY quads stand on their edge)
  // $TTYD_REMAKE_FX_PIVOT=N tests another value as the bottom pivot (-1: none)
  int pivot = 0;
  // over a remake room (11.2, the notes' F10): byte 0x8AC is the particle's camera-offset mode (0 its depth only, 1
  // the place toward the eye, 2 none, 3 toward the eye at the same screen size) by the distance at 0xD8, and the
  // quad's pivot is 0xD0 / 0xD4 (half of it added to the -0.5..0.5 corners before scale, turn and billboard)
  float camOffset = 0.0f, pivotXY[2] = {0.0f, 0.0f};
  // the emitter's place in its set
  float trans[3] = {}, transRnd[3] = {}, rot[3] = {}, rotRnd[3] = {}, emScale[3] = {1, 1, 1};
  float ec0[4] = {1, 1, 1, 1}, ec1[4] = {1, 1, 1, 1};
  // emission
  bool oneTime = true;
  int start = 0, duration = 1, interval = 0;
  float rate = 1, rateRnd = 0, posRnd = 0;
  int volume = kPoint;
  float sweepLong = 6.2831853f, sweepLat = 3.1415927f, sweepStart = 0;
  bool sweepStartRnd = false;
  float caliber = 1, lineCenter = 0, lineLength = 1;
  float radius[3] = {1, 1, 1};
  int sphereTbl = 0, sphereTbl64 = 0, divCircle = 0, divCircleRnd = 0, divLine = 0, divLineRnd = 0;
  // particles
  bool infinite = false;
  int shape = kBill, life = 30, lifeRnd = 0;
  float pScale[3] = {1, 1, 1}, pScaleRnd[3] = {};
  // render state
  bool blend = true, depthTest = true, depthWrite = false, alphaTest = false;
  bool target1 = true; // byte 0x898: the second colour target blended too (readEmitter)
  int depthFunc = 3, alphaFunc = 4, blendType = 0;
  float alphaRef = 0;
  int colorMode = 1, alphaMode = 0;
  // texture 0 and its animation
  uint64_t texId = ~0ull;
  uint64_t tex1Id = ~0ull; // sampler 1 (a custom shader's second texture)
  // a normal-shader emitter's second texture (fileFor: texture 1 named, not a warp or distortion): combined with
  // texture 0 before the colours, by the combiner's texture-1 blends (bytes 0x8FA colour, 0x8FD alpha: 0 multiply,
  // 1 add, 2 subtract), on slot 1's own UV animation (uvA[1]). $TTYD_REMAKE_FX_TEX2=0: texture 0 alone, as before
  bool tex2 = false;
  int tex1Blend = 0, tex1ABlend = 0;
  // where each texture slot's alpha comes from (combiner bytes 0x903 slot 0, 0x904 slot 1): 0 the texture's own
  // alpha. Our census of the player's files: the battle stage's dry ice (CMN Dryice_Loop_L/_R) carries 2 there, and
  // its smoke textures keep their mask in the colour channels over an opaque alpha. 2 is honoured as "alpha from the
  // texture's red" (texFor's alphaFromRed); the other values (1, 3, 4, on a few hundred emitters) draw as 0.
  // The third (byte 0x905) is the primitive's (a mesh emitter's own). Our census: 2 there marks 27 mesh emitters, all
  // volumes seen through (jin's stained-glass light shafts, light cones, glow rings and spheres, ice prisms, fades);
  // the added ones (blend 1) take our soft edge in drawInst (their alpha fades where the surface turns edge-on)
  int alpha0In = 0, alpha1In = 0, alphaPrimIn = 0;
  int wrap1U = 1, wrap1V = 1;
  bool nearest1 = false;
  // sampler 2 (@0xA30): a warp emitter's mask (win_00's Mirage: efft_win_env_miragemask, BC7 sRGB), its red the
  // haze's alpha on the mesh's own UV (its scale kept at 1, its scroll from slot 2's UV block: Q36c 1.2)
  uint64_t tex2Id = ~0ull;
  int wrap2U = 1, wrap2V = 1;
  bool mask = false; // (the warp draws with it: fileFor)
  float maskScroll[2] = {};
  bool plainTex = false; // a plain white square texture, the colour is the whole look (fileFor)
  // a lit emitter (readEmitters, the CSDP section): its solid meshes on the plain texture are shaded and brightened by
  // litGain per channel (drawInst's mesh path). Off and 1 on every emitter the census found unlit
  bool litMesh = false;
  float litGain[3] = {1, 1, 1};
  // the custom-shader parameters' first floats as read (CSDP; 0 when the emitter has none): a deferred particle's F0
  // is float 0, its roughness from float 1, its emission (and bloom strength) float 3 x 0.1 in the G-buffer's emission
  // channel, which the lighting takes x 10 (deferredEmission)
  float csdp[4] = {};
  // the emitter's lamp (its custom action, picked by the callback number @0x960: 1 a point at the emitter, 2 a spot
  // at it, 4 a point on each particle, 5 a spot on each): flags (bit 0 the radii and cones follow the scale, bit 1
  // the colour the particle's, bit 2 the brightness its alpha or fade, bit 3 a point's shadow), intensity, colour,
  // inner and outer radius (remake units), a spot's inner and outer cone (full angles, degrees) and its aim (degrees
  // about x, then y, then z). ok: read (readLampAction)
  struct LampAct {
    bool ok = false;
    uint32_t flags = 0;
    float intensity = 1, rgb[3] = {1, 1, 1}, inner = 1, outer = 5, coneIn = 20, coneOut = 40, aim[3] = {};
  } lamp;
  int wrapU = 1, wrapV = 1;
  bool nearest = false;
  int patType = 0;
  bool uvScroll = false, uvScaleAnim = false, invRandU = false, invRandV = false;
  int patNum = 1;
  float patFreq = 1;
  int patTable[32] = {};
  float scrollAdd[2] = {}, scrollInit[2] = {}, scrollRnd[2] = {}, uvsAdd[2] = {}, uvsInit[2] = {1, 1},
        uvsRnd[2] = {}, uvScale[2] = {1, 1};
  int div[2] = {1, 1};
  int rep[2] = {1, 1}; // how many times the picture repeats across the particle, u and v (UvAnim::rep)
  bool uvRotOn = false; // the picture's UV rotation (UvAnim::rotOn, rotAdd, rotInit, rotRnd)
  float uvRotAdd = 0, uvRotInit = 0, uvRotRnd = 0;
  // the slots' own animations as read; the fields above are slot 0's, or slot 1's on a warp emitter (texture 1 is
  // its picture), whose map (texture 0) then runs on uvA[0]: the candle flames' dst01 rolls up through a still flame
  UvAnim uvA[2];
  // a child's inheritance from its parent particle
  bool inhVel = false, inhScale = false, inhAlpha0 = false, inhColor0 = false;
  float inhVelRate = 1, inhScaleRate = 1;
};

// a dry-ice emitter of each fog's two drifting puffs: their own life, 350, against the cards' 100 (by the data)
bool dryIceLong(const Emitter& e) { return e.life > 150; }

// target 0's blend enable (F11): byte 0x898 over a remake room (TTYD_REMAKE_FX_BLEND_OWN=0: always blended there
// too), always blended over the GameCube's rooms (Emitter::blend, as 0.6.0)
bool blended(const Emitter& e) {
  static const bool own = std::getenv("TTYD_REMAKE_FX_BLEND_OWN") == nullptr ||
                          std::getenv("TTYD_REMAKE_FX_BLEND_OWN")[0] != '0';
  return own && portRemake3dRoomActive() != 0 ? e.target1 : e.blend;
}
// the second target's alpha blend (F11): byte 0x898 on paths 3, 8, 11, 12 and 16 only (not drawn by ours)
bool blendsTarget1(const Emitter& e) {
  return e.target1 && (e.path == 3 || e.path == 8 || e.path == 11 || e.path == 12 || e.path == 16);
}

constexpr size_t kEmtrSize = 0xAC0;

void readKeys(const uint8_t* p, uint32_t count, Keys& ks) {
  ks.n = int(std::min<uint32_t>(count, 8));
  for (int i = 0; i < ks.n; i++) {
    rdf3(p + i * 16, ks.k[i].v);
    ks.k[i].t = rdf(p + i * 16 + 12);
  }
}

// texture slot i's pattern and UV animation
UvAnim readUvAnim(const uint8_t* b, int i) {
  UvAnim a;
  const uint8_t* fl = b + 0xA50 + i * 0x10;
  a.patType = fl[0];
  a.scroll = fl[1] != 0;
  a.scaleAnim = fl[3] != 0;
  a.invU = fl[5] != 0;
  a.invV = fl[6] != 0;
  // byte 4: the repetition. Every quarter texture carries 3 on mirror wrap (the glare texture in 188 CMN emitter slots,
  // cross_glare01, glare_margin01/02, the starstone and coin kirakira): the bright corner mirrored into a round glow
  // in the particle's middle. Drawn 1x1, each was a square with one bright corner (the Fire Flower's fireballs and
  // sparks, r60_fx10's hard square flame pieces). 1 (2x1: curveline01, kirakira_trail01), 2 (1x2:
  // gradation_flat01). $TTYD_REMAKE_FX_REPEAT=0: 1x1 everywhere, as before
  static const bool repOn = envF("TTYD_REMAKE_FX_REPEAT", 1.0f) != 0.0f;
  if (repOn && fl[4] <= 3) {
    a.rep[0] = fl[4] & 1 ? 2 : 1;
    a.rep[1] = fl[4] & 2 ? 2 : 1;
  }
  // byte 2: the UV rotation, with uv + 0x30 its turn a frame, + 0x34 its start, + 0x38 its random spread (radians).
  // Off, the slots keep the editor's leftovers (-0.105 a frame, 2 pi random on 471 CMN slots with the byte 0); on,
  // the starts are pi and pi/2 (las candle Glow's fireflower_core01 at pi: its bright arc on top), the turns 0.017 to
  // 0.175, the spread 2 pi on random-faced glares. $TTYD_REMAKE_FX_UVROT=0: no rotation, as before
  static const bool rotOn = envF("TTYD_REMAKE_FX_UVROT", 1.0f) != 0.0f;
  if (rotOn && fl[2] != 0) {
    a.rotOn = true;
    a.rotAdd = rdf(b + 0x2C0 + i * 0x50 + 0x30);
    a.rotInit = rdf(b + 0x2C0 + i * 0x50 + 0x34);
    a.rotRnd = rdf(b + 0x2C0 + i * 0x50 + 0x38);
  }
  const uint8_t* pt = b + 0x110 + i * 0x90;
  a.patNum = std::clamp(int(rdf(pt)), 1, 32);
  a.patFreq = std::max(rdf(pt + 4), 1e-3f);
  for (int k = 0; k < 32; k++) {
    a.patTable[k] = rdi(pt + 0x10 + k * 4);
  }
  const uint8_t* uv = b + 0x2C0 + i * 0x50;
  for (int c = 0; c < 2; c++) {
    a.scrollAdd[c] = rdf(uv + 0x00 + c * 4);
    a.scrollInit[c] = rdf(uv + 0x08 + c * 4);
    a.scrollRnd[c] = rdf(uv + 0x10 + c * 4);
    a.uvsAdd[c] = rdf(uv + 0x18 + c * 4);
    a.uvsInit[c] = rdf(uv + 0x20 + c * 4);
    a.uvsRnd[c] = rdf(uv + 0x28 + c * 4);
    a.uvScale[c] = rdf(uv + 0x40 + c * 4);
    a.div[c] = std::clamp(int(rdf(uv + 0x48 + c * 4) + 0.5f), 1, 64);
    if (a.uvScale[c] == 0.0f) {
      a.uvScale[c] = 1.0f;
    }
    if (a.uvsInit[c] == 0.0f) {
      a.uvsInit[c] = 1.0f;
    }
  }
  return a;
}

// the emitter's picture (its texture coordinate 0) runs on slot a
void applyUvAnim(Emitter& e, const UvAnim& a) {
  e.patType = a.patType;
  e.uvScroll = a.scroll;
  e.uvScaleAnim = a.scaleAnim;
  e.invRandU = a.invU;
  e.invRandV = a.invV;
  e.patNum = a.patNum;
  e.patFreq = a.patFreq;
  std::memcpy(e.patTable, a.patTable, sizeof e.patTable);
  for (int c = 0; c < 2; c++) {
    e.scrollAdd[c] = a.scrollAdd[c];
    e.scrollInit[c] = a.scrollInit[c];
    e.scrollRnd[c] = a.scrollRnd[c];
    e.uvsAdd[c] = a.uvsAdd[c];
    e.uvsInit[c] = a.uvsInit[c];
    e.uvsRnd[c] = a.uvsRnd[c];
    e.uvScale[c] = a.uvScale[c];
    e.div[c] = a.div[c];
    e.rep[c] = a.rep[c];
  }
  e.uvRotOn = a.rotOn;
  e.uvRotAdd = a.rotAdd;
  e.uvRotInit = a.rotInit;
  e.uvRotRnd = a.rotRnd;
}

// one EMTR's binary (offsets from its start; the table in REMAKE_3D_PROTOTYPE.md "E1")
void readEmitter(const uint8_t* b, Emitter& e) {
  char nm[65] = {};
  std::memcpy(nm, b + 0x10, 64);
  e.name = nm;
  readKeys(b + 0x3C0, rd32(b + 0x60), e.c0);
  readKeys(b + 0x440, rd32(b + 0x64), e.a0);
  readKeys(b + 0x4C0, rd32(b + 0x68), e.c1);
  readKeys(b + 0x540, rd32(b + 0x6C), e.a1);
  readKeys(b + 0x600, rd32(b + 0x70), e.scale);
  e.warpStr[0] = std::fabs(rdf(b + 0x100));
  e.warpStr[1] = std::fabs(rdf(b + 0x104));
  e.colorScale = rdf(b + 0x3B0);
  if (e.colorScale <= 0.0f) {
    e.colorScale = 1.0f;
  }
  // emitter info
  e.draw = b[0x750] != 0;
  e.follow = b[0x753] <= 2 ? b[0x753] : kFollowAll;
  // the shader kind (0 normal, 1 distortion, 2 the custom one: drawn as normal)
  // REMAKE_GAP(11.2): the custom shader's id (0 none, else its callback set: 1 the shadow emitters, 2 and 3 most
  // others, 7 the camera-driven texture scroll) is not read. Only id 7 scrolls its texture by the camera eye's travel
  // (six rates and a follow factor, each offset wrapped to 0..1), and only 13 sunlight and lens-flare shafts carry it;
  // ours scroll nothing by the camera, so no other emitter may take that scroll when it is added
  e.shaderKind = b[0x910];
  if (b[0x910] == 1) {
    e.distort = true;
  }
  // the draw path (u32 @0x764): 1 is the shadow pass (the sheep's, the beams', the flowers' and Yoshi's shadows: a
  // silhouette cast on the stage, never seen itself) and 12 the distortion pass (refraction, Dst_*). Drawn in the
  // main pass, a shadow emitter wrote depth over its own sheep and hid them (r60_fx3): both are left out
  {
    uint32_t path;
    std::memcpy(&path, b + 0x764, sizeof path);
    e.path = path;
    if (path == 1) {
      e.draw = false;
    } else if (path == 12) {
      e.distort = true;
    }
    if (e.distort && distortPx() <= 0.0f) {
      e.draw = false; // ($TTYD_REMAKE_FX_DISTORT=0: left out, as before)
    }
  }
  rdf3(b + 0x770, e.trans);
  rdf3(b + 0x77C, e.transRnd);
  rdf3(b + 0x788, e.rot);
  rdf3(b + 0x794, e.rotRnd);
  rdf3(b + 0x7A0, e.emScale);
  for (int i = 0; i < 4; i++) {
    e.ec0[i] = rdf(b + 0x7AC + i * 4);
    e.ec1[i] = rdf(b + 0x7BC + i * 4);
  }
  // inheritance (children)
  e.inhVel = b[0x7D8] != 0;
  e.inhScale = b[0x7D9] != 0;
  e.inhColor0 = b[0x7DC] != 0;
  e.inhAlpha0 = b[0x7DE] != 0;
  e.inhVelRate = rdf(b + 0x7E8);
  e.inhScaleRate = rdf(b + 0x7EC);
  // emission
  e.oneTime = b[0x7F0] != 0;
  e.worldGrav = b[0x7F1] != 0;
  e.worldVel = b[0x7F3] != 0;
  e.start = rdi(b + 0x7F4);
  e.duration = rdi(b + 0x7FC);
  e.rate = rdf(b + 0x800);
  e.rateRnd = rdf(b + 0x804);
  e.interval = rdi(b + 0x808);
  e.posRnd = rdf(b + 0x810);
  e.gravScale = rdf(b + 0x814);
  rdf3(b + 0x818, e.grav);
  e.air = rdf(b + 0xC0);
  if (e.air <= 0.0f || e.air > 1.0f) {
    e.air = 1.0f;
  }
  // volume
  e.volume = b[0x838];
  e.sweepStartRnd = b[0x839] != 0;
  e.sphereTbl = b[0x83C];
  e.sphereTbl64 = b[0x83D];
  e.sweepLong = rdf(b + 0x840);
  e.sweepLat = rdf(b + 0x844);
  e.sweepStart = rdf(b + 0x848);
  e.caliber = rdf(b + 0x850);
  e.lineCenter = rdf(b + 0x854);
  e.lineLength = rdf(b + 0x858);
  float form[3];
  rdf3(b + 0x85C, e.radius);
  rdf3(b + 0x868, form);
  for (int i = 0; i < 3; i++) {
    e.radius[i] *= form[i];
  }
  e.divCircle = rdi(b + 0x880);
  e.divCircleRnd = rdi(b + 0x884);
  e.divLine = rdi(b + 0x888);
  e.divLineRnd = rdi(b + 0x88C);
  // render state. Byte 0x898 is the emitter's blend enable (F11): target 0 blends with the 0x89e preset while it is
  // set, else draws unblended (the preset ignored); with it set, paths 3, 8, 11, 12 and 16 also alpha-blend the second
  // target (the bloom mask's, which ours has not). Over the GameCube's rooms target 0 still always blends, as in
  // 0.6.0 (blended(): the byte over remake rooms). $TTYD_REMAKE_FX_BLEND_ALWAYS=0: the byte everywhere
  e.target1 = b[0x898] != 0;
  static const bool blendAlways = envF("TTYD_REMAKE_FX_BLEND_ALWAYS", 1.0f) != 0.0f;
  e.blend = blendAlways || e.target1;
  e.depthTest = b[0x899] != 0;
  e.depthFunc = b[0x89A] & 7;
  e.depthWrite = b[0x89B] != 0;
  e.alphaTest = b[0x89C] != 0;
  e.alphaFunc = b[0x89D] & 7;
  e.blendType = b[0x89E];
  e.alphaRef = rdf(b + 0x8A0);
  // particle
  e.infinite = b[0x8A8] != 0;
  e.shape = b[0x8AA];
  e.rotType = b[0x8AB];
  e.pivot = b[0x8AC];
  e.camOffset = rdf(b + 0xD8);
  e.pivotXY[0] = rdf(b + 0xD0);
  e.pivotXY[1] = rdf(b + 0xD4);
  e.rotRev[0] = b[0x8AD] != 0;
  e.rotRev[1] = b[0x8AE] != 0;
  e.rotRev[2] = b[0x8AF] != 0;
  // the axes it turns about (values left on the others are the editor's leftovers)
  for (int i = 0; i < 3; i++) {
    e.rotAxis[i] = b[0x8B0 + i] != 0;
  }
  e.life = std::max(1, rdi(b + 0x8B8));
  e.lifeRnd = rdi(b + 0x8BC);
  for (int i = 0; i < 5; i++) {
    e.loop[i] = b[0x8D8 + i] != 0;
    e.loopRate[i] = rdi(b + 0x8E4 + i * 4);
  }
  const uint64_t mesh = rd64(b + 0x8C8);
  // combiner: colour and alpha processes
  e.colorMode = b[0x8F8];
  e.alphaMode = b[0x8F9];
  e.tex1Blend = b[0x8FA];
  e.tex1ABlend = b[0x8FD];
  e.alpha0In = b[0x903];
  e.alpha1In = b[0x904];
  e.alphaPrimIn = b[0x905];
  // velocity
  e.velAll = rdf(b + 0x964);
  e.velDirScale = rdf(b + 0x968);
  rdf3(b + 0x96C, e.velDir);
  e.velDiffusion = rdf(b + 0x978);
  // the random parts of the speed and the size are percentages (our census of the player's files: 0 on most
  // emitters, else 10, 20, 30, 50, 60 ... up to 100; the life's random is too, emit). Taken as fractions, every one
  // of them ran 0 to 100%: a dry-ice puff of 8 came out anywhere from nothing to full size, a spark at any speed
  // down to none. $TTYD_REMAKE_FX_RNDPCT=0: as fractions, as before
  static const bool pct = envF("TTYD_REMAKE_FX_RNDPCT", 1.0f) != 0.0f;
  const float rndUnit = pct ? 0.01f : 1.0f;
  e.velRnd = std::clamp(rdf(b + 0x98C) * rndUnit, 0.0f, 1.0f);
  // colour
  std::memcpy(e.colType, b + 0x99C, 4);
  for (int i = 0; i < 4; i++) {
    e.col0[i] = rdf(b + 0x9A0 + i * 4);
    e.col1[i] = rdf(b + 0x9B0 + i * 4);
  }
  rdf3(b + 0x9C0, e.pScale);
  rdf3(b + 0x9CC, e.pScaleRnd);
  for (float& r : e.pScaleRnd) {
    r = std::isfinite(r) ? std::clamp(r * rndUnit, 0.0f, 1.0f) : 0.0f;
  }
  // spin
  rdf3(b + 0x700, e.rotInit);
  rdf3(b + 0x710, e.rotInitRnd);
  rdf3(b + 0x720, e.rotAdd);
  e.rotRegist = rdf(b + 0x72C);
  if (e.rotRegist <= 0.0f || e.rotRegist > 1.0f) {
    e.rotRegist = 1.0f;
  }
  rdf3(b + 0x730, e.rotAddRnd);
  // sampler 0 and its animation
  e.texId = rd64(b + 0x9F0);
  e.wrapU = b[0x9F8];
  e.wrapV = b[0x9F9];
  e.nearest = b[0x9FA] == 1;
  // sampler 1 (the same 0x20-byte layout)
  e.tex1Id = rd64(b + 0xA10);
  e.wrap1U = b[0xA18];
  e.wrap1V = b[0xA19];
  e.nearest1 = b[0xA1A] == 1;
  e.tex2Id = rd64(b + 0xA30);
  e.wrap2U = b[0xA38];
  e.wrap2V = b[0xA39];
  {
    const UvAnim m2 = readUvAnim(b, 2);
    e.maskScroll[0] = m2.scrollAdd[0];
    e.maskScroll[1] = m2.scrollAdd[1];
  }
  e.uvA[0] = readUvAnim(b, 0);
  e.uvA[1] = readUvAnim(b, 1);
  applyUvAnim(e, e.uvA[0]);
  // the spin on the axes it doesn't turn about: none
  for (int i = 0; i < 3; i++) {
    if (!e.rotAxis[i]) {
      e.rotInit[i] = e.rotInitRnd[i] = e.rotAdd[i] = e.rotAddRnd[i] = 0.0f;
      e.rotRev[i] = false;
    }
  }
  // a mesh per particle (the file's G3PR primitive); stripes (EP02/03/04 sections) are marked by readEmitters
  if (mesh != 0 && mesh != ~0ull) {
    e.meshId = mesh;
  }
  // the game's callback (u32 @0x960): 0 on 5112 emitters; 4 on 51 point lights (every Hit_* burst, Kirakira,
  // Spark_Damage), 1 and 5 on Light/point lights, 2 on spot lights and the light-shaft cones. A callback emitter drawn as
  // a plain quad (no primitive) is the remake's light source: its gradation_flat01 quad stood over every fire hit as a
  // hard-edged yellow square (r66_fx17 st_burn 30). Left out; the shafts and cones (primitives) still draw.
  // $TTYD_REMAKE_FX_LIGHTQUAD=1: drawn, as before
  {
    static const bool lightQuads = envF("TTYD_REMAKE_FX_LIGHTQUAD", 0.0f) != 0.0f;
    e.callback = rd32(b + 0x960);
    if (e.callback != 0 && e.meshId == 0 && !lightQuads) {
      e.draw = false;
    }
  }
}

// ------------------------------------------------------------------------------------------------ the files ---

struct FxTex {
  std::vector<uint8_t> gx;
  GXTexObj obj{};
  bool ok = false;
  int w = 0, h = 0; // as uploaded (the texel units of an indirect offset)
};

struct PtclFile {
  std::string name;
  std::vector<uint8_t> raw;
  std::unordered_map<std::string, std::vector<Emitter>> sets;
  std::unordered_map<uint64_t, std::string> texNames;
  rtex::Bntx bntx;
  std::unordered_map<std::string, size_t> bntxIndex;
  std::map<std::string, std::unique_ptr<FxTex>> tex;
  // the primitives: G3NT id -> the model's index in the G3PR's BFRES (one model per id, in order), the BFRES's
  // place in raw, and the meshes read so far (null: unreadable)
  std::unordered_map<uint64_t, int> meshIndex;
  size_t g3At = 0, g3Size = 0;
  std::map<int, std::unique_ptr<rfx3d::Mesh>> meshes;
};

struct Sec {
  char magic[5] = {};
  uint32_t size = 0, child = ~0u, next = ~0u, attr = ~0u, bin = 0;
  uint16_t childCount = 0;
};

bool secAt(const std::vector<uint8_t>& d, size_t o, Sec& s) {
  if (o + 0x20 > d.size()) {
    return false;
  }
  std::memcpy(s.magic, d.data() + o, 4);
  s.size = rd32(&d[o + 4]);
  s.child = rd32(&d[o + 8]);
  s.next = rd32(&d[o + 0xC]);
  s.attr = rd32(&d[o + 0x10]);
  s.bin = rd32(&d[o + 0x14]);
  std::memcpy(&s.childCount, &d[o + 0x1C], 2);
  return true;
}

// an emitter's custom-action block (the CADP section at `at`, `n` bytes) as its lamp (Emitter::lamp): the action type
// 100 (a lamp, point or spot alike), the flags, then intensity, colour rgb, inner and outer radius, a spot's inner and
// outer cone and its aim x, y, z. REMAKE_GAP(3.1): the fields' order is known, not their places or their types;
// ours: one after another from the block's start, the type and flags as integers or as floats (both are tried), and
// anything else (another type, a value out of reach) leaves the emitter without a lamp. $TTYD_REMAKE_FX_LOG_EMITTERS=1
// logs what was read (#he25c68833ea5587a's should read flags 4, intensity 8, colour 1 / 0.7 / 0.4, radii 2 / 8)
void readLampAction(const std::vector<uint8_t>& d, size_t at, size_t n, Emitter& e) {
  constexpr size_t kFields = 13; // type, flags, intensity, rgb, inner, outer, cone in, cone out, aim xyz
  if (n < 9 * 4 || at + std::min(n, kFields * 4) > d.size()) {
    return;
  }
  const uint32_t t = rd32(&d[at]);
  const bool ints = t == 100u, floats = !ints && rdf(&d[at]) == 100.0f;
  if (!ints && !floats) {
    return;
  }
  const uint32_t flags = ints ? rd32(&d[at + 4]) : uint32_t(std::max(0.0f, rdf(&d[at + 4])));
  float v[kFields - 2] = {0, 0, 0, 0, 0, 0, 20, 40, 0, 0, 0};
  const size_t have = std::min(kFields, n / 4);
  for (size_t i = 2; i < have; i++) {
    v[i - 2] = rdf(&d[at + i * 4]);
    if (!std::isfinite(v[i - 2])) {
      return;
    }
  }
  if (flags > 0xFF || v[0] < 0.0f || v[0] > 1000.0f || v[4] < 0.0f || v[5] <= 0.0f || v[5] > 10000.0f) {
    return;
  }
  Emitter::LampAct& l = e.lamp;
  l.ok = true;
  l.flags = flags;
  l.intensity = v[0];
  for (int c = 0; c < 3; c++) {
    l.rgb[c] = std::max(0.0f, v[1 + c]);
    l.aim[c] = v[8 + c];
  }
  l.inner = v[4];
  l.outer = v[5];
  l.coneIn = std::clamp(v[6], 0.0f, 179.0f);
  l.coneOut = std::clamp(v[7], 0.0f, 179.0f);
}

// an EMTR chain from offset t: each emitter, its attribute kinds (stripes skipped) and its child emitters
void readEmitters(const std::vector<uint8_t>& d, size_t t, std::vector<Emitter>& out, int depth) {
  for (int guard = 0; guard < 256; guard++) {
    Sec s;
    if (!secAt(d, t, s) || std::memcmp(s.magic, "EMTR", 4) != 0 || t + s.bin + kEmtrSize > d.size()) {
      return;
    }
    Emitter e;
    readEmitter(d.data() + t + s.bin, e);
    if (s.attr != ~0u) {
      size_t a = t + s.attr;
      for (int g2 = 0; g2 < 64; g2++) {
        Sec as;
        if (!secAt(d, a, as)) {
          break;
        }
        // stripes: EP02 (a trail: its points at +0x14) and EP03 (the fuller trail: points at +0x18) drawn as a
        // ribbon through each particle's last places; EP04 (one ribbon joining the emitter's particles) not yet
        // (the point counts are floats: 4 and 6 in EP02, 4 to 20 in EP03); EP04 (Warp's Dust and Line only) is the
        // connection stripe: one ribbon through all the emitter's live particles, oldest first, from the emitter's
        // place when only one is alive (its fields, 2/4/2 at +0x10..0x18, 4 at +0x24, 0.8 at +0x34, not read yet)
        if (std::memcmp(as.magic, "EP02", 4) == 0 || std::memcmp(as.magic, "EP03", 4) == 0) {
          const size_t at = a + as.bin + (as.magic[3] == '2' ? 0x14 : 0x18);
          if (as.bin != ~0u && at + 4 <= d.size()) {
            e.stripe = as.magic[3] - '0';
            const float n = rdf(&d[at]);
            e.stripePoints = std::isfinite(n) ? std::clamp(int(n + 0.5f), 2, 32) : 8;
            // its head and tail alphas (stripeA0/A1); $TTYD_REMAKE_FX_STRIPE_ALPHA=0: 1 to 0, the old guess
            static const bool stripeAlpha = envF("TTYD_REMAKE_FX_STRIPE_ALPHA", 1.0f) != 0.0f;
            const size_t aAt = at + 8;
            if (stripeAlpha && aAt + 8 <= d.size()) {
              const float a0 = rdf(&d[aAt]), a1 = rdf(&d[aAt + 4]);
              if (std::isfinite(a0) && std::isfinite(a1) && a0 >= 0.0f && a0 <= 1.0f && a1 >= 0.0f && a1 <= 1.0f) {
                e.stripeA0 = a0;
                e.stripeA1 = a1;
              }
            }
          }
        } else if (std::memcmp(as.magic, "EP04", 4) == 0) {
          e.stripe = 4;
        } else if (std::memcmp(as.magic, "CSDP", 4) == 0) {
          // the custom-shader parameters, on 3732 of 5195 emitters. Our census: in the 25-float form (100 bytes) two
          // RGB colours sit at floats 16-18 and 20-22, each with an on/off float (23, 24: -1 off, 1 on). 1823 emitters
          // carry the same all-off payload; the ones with a colour switched on are the solid stars (Star_Switch,
          // Star_Norotate, Star_Kick, Kirakira's forward stars) and a few water meshes. A lit emitter's mesh takes
          // 1 + the switched-on colours as its gain (our model: the mesh's own colour as the base, the colours added
          // over it), clamped to kLitGainMin..kLitGainMax (ours: no black-out, no blow-out from odd data)
          constexpr size_t kFloats = 25;
          constexpr float kLitGainMin = 0.5f, kLitGainMax = 2.5f;
          const size_t at = a + as.bin;
          if (as.bin != ~0u && as.size >= as.bin + 16 && at + 16 <= d.size()) {
            for (int i = 0; i < 4; i++) {
              const float v = rdf(&d[at + size_t(i) * 4]);
              e.csdp[i] = std::isfinite(v) ? v : 0.0f;
            }
          }
          if (as.bin != ~0u && as.size >= as.bin + kFloats * 4 && at + kFloats * 4 <= d.size()) {
            float f[kFloats];
            bool finite = true;
            for (size_t i = 0; i < kFloats; i++) {
              f[i] = rdf(&d[at + i * 4]);
              finite = finite && std::isfinite(f[i]);
            }
            const bool onA = finite && f[23] > 0.0f, onB = finite && f[24] > 0.0f;
            if (onA || onB) {
              e.litMesh = true;
              for (int c = 0; c < 3; c++) {
                const float g = 1.0f + (onA ? f[16 + c] : 0.0f) + (onB ? f[20 + c] : 0.0f);
                e.litGain[c] = std::clamp(g, kLitGainMin, kLitGainMax);
              }
            }
          }
        } else if (std::memcmp(as.magic, "CADP", 4) == 0 && as.bin != ~0u) {
          readLampAction(d, a + as.bin, as.size > as.bin ? as.size - as.bin : 0, e);
        } else if (std::memcmp(as.magic, "EP0", 3) == 0 && e.skip.empty() && e.draw) {
          e.skip = std::string(as.magic, 4); // (the section's name: the census and the not-drawn notes say which)
        }
        if (as.next == ~0u) {
          break;
        }
        a += as.next;
      }
    }
    if (s.child != ~0u && depth == 0) {
      readEmitters(d, t + s.child, e.children, depth + 1);
    }
    out.push_back(std::move(e));
    if (s.next == ~0u) {
      return;
    }
    t += s.next;
  }
}

bool parsePtcl(PtclFile& f) {
  const auto& d = f.raw;
  if (d.size() < 0x40 || std::memcmp(d.data(), "VFXB", 4) != 0) {
    return false;
  }
  uint16_t first;
  std::memcpy(&first, &d[0x16], 2);
  size_t o = first;
  for (int guard = 0; guard < 16; guard++) {
    Sec s;
    if (!secAt(d, o, s)) {
      break;
    }
    if (std::memcmp(s.magic, "ESTA", 4) == 0 && s.child != ~0u) {
      size_t e = o + s.child;
      for (int i = 0; i < s.childCount; i++) {
        Sec es;
        if (!secAt(d, e, es) || std::memcmp(es.magic, "ESET", 4) != 0 || e + 0x30 + 64 > d.size()) {
          break;
        }
        char nm[65] = {};
        std::memcpy(nm, &d[e + 0x30], 64);
        std::vector<Emitter>& set = f.sets[nm];
        if (es.child != ~0u) {
          readEmitters(d, e + es.child, set, 0);
        }
        if (es.next == ~0u) {
          break;
        }
        e += es.next;
      }
    } else if (std::memcmp(s.magic, "G3PR", 4) == 0) {
      // the primitives: a BFRES, and the id list (G3NT: u64 id, u32 next (0: last), ...)
      Sec gs;
      if (s.bin != ~0u && o + s.bin < d.size()) {
        f.g3At = o + s.bin;
        f.g3Size = std::min<size_t>(d.size() - f.g3At, s.size > s.bin ? s.size - s.bin : d.size() - f.g3At);
      }
      if (s.child != ~0u && secAt(d, o + s.child, gs) && std::memcmp(gs.magic, "G3NT", 4) == 0) {
        size_t g = o + s.child + gs.bin;
        for (int n = 0; n < 4096 && g + 12 <= d.size(); n++) {
          f.meshIndex[rd64(&d[g])] = n;
          const uint32_t nx = rd32(&d[g + 8]);
          if (nx == 0) {
            break;
          }
          g += nx;
        }
      }
    } else if (std::memcmp(s.magic, "GRTF", 4) == 0) {
      // the textures: a whole BNTX, and the id -> name list (GTNT)
      std::string err;
      if (o + s.bin < d.size() && rtex::parseBntx(d.data() + o + s.bin, d.size() - (o + s.bin), f.bntx, err)) {
        for (size_t i = 0; i < f.bntx.textures.size(); i++) {
          f.bntxIndex[f.bntx.textures[i].name] = i;
        }
      } else {
        FLOG("%s: textures unreadable (%s)", f.name.c_str(), err.c_str());
      }
      Sec gs;
      if (s.child != ~0u && secAt(d, o + s.child, gs) && std::memcmp(gs.magic, "GTNT", 4) == 0) {
        size_t g = o + s.child + gs.bin;
        for (int n = 0; n < 8192 && g + 16 <= d.size(); n++) {
          const uint64_t id = rd64(&d[g]);
          const uint32_t nx = rd32(&d[g + 8]);
          const int32_t len = rdi(&d[g + 12]);
          if (len > 0 && g + 16 + size_t(len) <= d.size()) {
            f.texNames[id] = std::string(reinterpret_cast<const char*>(&d[g + 16]),
                                         strnlen(reinterpret_cast<const char*>(&d[g + 16]), size_t(len)));
          }
          if (nx == 0) {
            break;
          }
          g += nx;
        }
      }
    }
    if (s.next == ~0u) {
      break;
    }
    o += s.next;
  }
  return !f.sets.empty();
}

std::map<std::string, std::unique_ptr<PtclFile>> sFiles; // by file name; null: tried and missing

PtclFile* fileFor(const std::string& name) {
  auto it = sFiles.find(name);
  if (it != sFiles.end()) {
    return it->second.get();
  }
  std::unique_ptr<PtclFile> f;
  const std::string& rt = root();
  if (!rt.empty()) {
    f = std::make_unique<PtclFile>();
    f->name = name;
    const fs::path p = fs::path(rt) / "effect" / "particle" / (name + ".ptcl.zst");
    if (!rtex::readFile(p.string(), f->raw) || !parsePtcl(*f)) {
      FLOG("%s: unreadable or not a VFXB file", p.string().c_str());
      f.reset();
    } else {
      // custom-shader emitters whose first texture is a distortion map (the status icons' backgrounds: a heat shimmer
      // behind the icon) bend the picture behind them; drawn as normal they are a dark striped box. Left out
      std::function<void(std::vector<Emitter>&)> dropDistort = [&](std::vector<Emitter>& v) {
        for (Emitter& e : v) {
          auto nm = f->texNames.find(e.texId);
          if (e.shaderKind == 2 && nm != f->texNames.end() && isWarpMap(nm->second)) {
            if (f->texNames.count(e.tex1Id) != 0 && warpTexels() >= 0.0f) {
              e.warp = true; // (the icons' backgrounds: a distortion map bending efft_cmn_btl_condition_*)
              // (a third texture named a mask: alpha x its red on the mesh's own UV, Q36c 1.3 step 3-4;
              // $TTYD_REMAKE_FX_WARPMASK=0: none, as before)
              static const bool maskOn = envF("TTYD_REMAKE_FX_WARPMASK", 1.0f) != 0.0f;
              const auto m2 = f->texNames.find(e.tex2Id);
              e.mask = maskOn && m2 != f->texNames.end() && m2->second.find("mask") != std::string::npos;
              applyUvAnim(e, e.uvA[1]); // the picture is texture 1, on its own animation (still, on the candles)
            } else if (nm->second.find("distortion") != std::string::npos) {
              e.draw = false; // (no texture 1: drawn as is it was a dark striped box)
            }
          }
          e.plainTex = nm != f->texNames.end() && rtNameEq("#h8575b35d3efa0a80", nm->second.c_str());
          static const bool tex2On = envF("TTYD_REMAKE_FX_TEX2", 1.0f) != 0.0f;
          e.tex2 = tex2On && e.draw && e.shaderKind == 0 && !e.warp && !e.distort && e.meshId == 0 &&
                   e.tex1Id != 0 && f->texNames.count(e.tex1Id) != 0 && e.tex1Blend <= 2 && e.tex1ABlend <= 2;
          dropDistort(e.children);
        }
      };
      size_t ems = 0;
      for (auto& s : f->sets) {
        ems += s.second.size();
        dropDistort(s.second);
      }
      FLOG("%s: %zu sets, %zu top emitters, %zu textures", name.c_str(), f->sets.size(), ems, f->texNames.size());
    }
  }
  PtclFile* r = f.get();
  sFiles[name] = std::move(f);
  return r;
}

// ---------------------------------------------------------------------------------------------- the census ---
// $TTYD_REMAKE_FX_CENSUS=1: one line per GameCube effect (entry function, type, room) the first time it spawns, saying
// what the remake draws for it: FULL (its sets whole, the GameCube effect hidden), PARTIAL (a set with emitters left
// out, or a row the build doesn't draw: the GameCube effect stays beside it), GC (no remake set: the GameCube effect),
// HIDDEN (no set and the GameCube effect hidden on purpose). =2 also lists every table row's sets once at the first
// spawn (each file read), FULL/PARTIAL by what the drawer leaves out. Grep "[remakefx] census".

// what a set draws of itself: emitters in all, left out (attribute sections not drawn yet; their children with them),
// and dropped on purpose (light-source quads: the remake's point lights; distortion maps with no picture)
struct SetCover {
  int all = 0, left = 0, lights = 0, noPic = 0;
  int tex2 = 0; // drawn with a second texture the drawer doesn't use (not a warp's picture): the dissolve/blend kind
  std::string why;
};

int emitterCount(const std::vector<Emitter>& v) {
  int n = 0;
  for (const Emitter& e : v) {
    n += 1 + emitterCount(e.children);
  }
  return n;
}

void coverOf(const std::vector<Emitter>& v, SetCover& c) {
  for (const Emitter& e : v) {
    if (!e.skip.empty()) {
      const int n = 1 + emitterCount(e.children);
      c.all += n;
      c.left += n;
      if (c.why.find(e.skip) == std::string::npos) {
        c.why += (c.why.empty() ? "" : ",") + e.skip;
      }
      continue;
    }
    c.all++;
    if (!e.draw && e.callback != 0 && e.meshId == 0) {
      c.lights++;
    } else if (!e.draw && e.shaderKind == 2) {
      c.noPic++;
    } else if (e.draw && e.tex1Id != ~0ull && e.tex1Id != 0 && !e.warp && !e.distort) {
      c.tex2++;
    }
    coverOf(e.children, c);
  }
}

std::string coverText(const std::string& set, const SetCover& c) {
  std::string t = set + " " + std::to_string(c.all - c.left) + "/" + std::to_string(c.all);
  if (c.left > 0) {
    t += " (left out: " + c.why + ")";
  }
  if (c.lights > 0) {
    t += " lights " + std::to_string(c.lights);
  }
  if (c.noPic > 0) {
    t += " no-picture " + std::to_string(c.noPic);
  }
  if (c.tex2 > 0) {
    t += " second-texture " + std::to_string(c.tex2);
  }
  return t;
}

int censusLevel() {
  static const int lv = int(envF("TTYD_REMAKE_FX_CENSUS", 0.0f));
  return lv;
}

void censusSay(const char* func, int type, const char* area, const char* verdict, const std::string& detail) {
  std::string room = area != nullptr ? area : "";
  room = room.substr(0, room.find('@'));
  static std::set<std::string> seen;
  if (!seen.insert(std::string(func) + "|" + std::to_string(type) + "|" + room + "|" + verdict).second) {
    return;
  }
  FLOG("census %s %d %s -> %s %s", func, type, room.empty() ? "-" : room.c_str(), verdict, detail.c_str());
}

// =2: every table row once (the sets as the drawer reads them; no spawn needed), then the totals
void censusTable() {
  static bool done = false;
  if (done || censusLevel() < 2) {
    return;
  }
  done = true;
  int full = 0, part = 0, missing = 0, other = 0;
  for (const Row& row : kRows) {
    const Row r = named(row);
    const char* how = r.how == FX_SURE     ? "sure"
                      : r.how == FX_LIKELY ? "likely"
                      : r.how == FX_SCRIPT ? "script"
                      : r.how == FX_GUESS  ? "guess"
                      : r.how == FX_UNREACH ? "unreach"
                                            : "portonly";
    if (r.kind != kRowSet) {
      other++;
      FLOG("census-row %s %d %s [%s] %s %s", r.entry, r.type, r.area[0] != '\0' ? r.area : "-", how,
           r.kind == kRowNone    ? "NONE"
           : r.kind == kRowHide  ? "HIDE"
           : r.kind == kRowModel ? "MODEL"
           : r.kind == kRowProp  ? "PROP"
                                 : "BACKDROP",
           r.set);
      continue;
    }
    PtclFile* f = fileFor(r.file);
    auto it = f != nullptr ? f->sets.find(r.set) : decltype(f->sets.end()){};
    if (f == nullptr || it == f->sets.end()) {
      missing++;
      FLOG("census-row %s %d %s [%s] NOSET %s/%s", r.entry, r.type, r.area[0] != '\0' ? r.area : "-", how, r.file,
           r.set);
      continue;
    }
    SetCover c;
    coverOf(it->second, c);
    (c.left > 0 ? part : full)++;
    FLOG("census-row %s %d %s [%s] %s %s", r.entry, r.type, r.area[0] != '\0' ? r.area : "-", how,
         c.left > 0 ? "PARTIAL" : "FULL", coverText(r.set, c).c_str());
  }
  FLOG("census-rows: %d set rows full, %d partial, %d sets missing, %d other rows (none/hide/model/prop/backdrop)", full,
       part, missing, other);
}

// emitter e's primitive (the file's G3PR model for its id), read once; null: none or unreadable
const rfx3d::Mesh* meshFor(PtclFile& f, uint64_t id) {
  auto mi = f.meshIndex.find(id);
  if (mi == f.meshIndex.end() || f.g3Size == 0) {
    return nullptr;
  }
  auto it = f.meshes.find(mi->second);
  if (it != f.meshes.end()) {
    return it->second.get();
  }
  auto m = std::make_unique<rfx3d::Mesh>();
  if (!rfx3d::mesh(f.raw.data() + f.g3At, f.g3Size, mi->second, *m) || m->idx.size() > 65535) {
    sayOnce(f.name + ": primitive " + std::to_string(mi->second) + " unreadable");
    m.reset();
  }
  const rfx3d::Mesh* r = m.get();
  f.meshes[mi->second] = std::move(m);
  return r;
}

// RGBA8 in GX's tiled layout (4x4 blocks, AR then GB), resampled to w x h
void tileRgba8(const hd::Image& im, int w, int h, std::vector<uint8_t>& out) {
  const int tw = (w + 3) & ~3, th = (h + 3) & ~3;
  out.assign(size_t(tw) * size_t(th) * 4, 0);
  size_t o = 0;
  for (int by = 0; by < th; by += 4) {
    for (int bx = 0; bx < tw; bx += 4) {
      uint8_t* ar = &out[o];
      uint8_t* gb = &out[o + 32];
      for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
          const int sx = std::min(bx + x, w - 1) * im.w / w, sy = std::min(by + y, h - 1) * im.h / h;
          const uint8_t* px = im.px.data() + (size_t(sy) * size_t(im.w) + size_t(sx)) * 4;
          const int k = (y * 4 + x) * 2;
          ar[k] = px[3];
          ar[k + 1] = px[0];
          gb[k] = px[1];
          gb[k + 1] = px[2];
        }
      }
      o += 64;
    }
  }
}

GXTexWrapMode gxWrap(int w) {
  switch (w) {
  case 0:
  case 3:
    return GX_MIRROR;
  case 2:
    return GX_CLAMP;
  default:
    return GX_REPEAT;
  }
}

// emitter e's texture 0 as a GX texture (alpha from red when its alpha process reads the red channel); null: none
// mode 'd': a distortion map's two channels for GX's indirect lookup, which reads s from alpha and t from blue:
// red to alpha, and to blue the second channel (alpha where the texture has one, as the one- and two-channel maps
// decode R,R,R,R and R,R,R,G; else green)
FxTex* texFor(PtclFile& f, const Emitter& e, bool alphaFromRed, char mode = 0, int slot = 0) {
  auto nm = f.texNames.find(slot == 2 ? e.tex2Id : slot == 1 ? e.tex1Id : e.texId);
  if (nm == f.texNames.end()) {
    return nullptr;
  }
  const int wrapU = slot == 2 ? e.wrap2U : slot == 1 ? e.wrap1U : e.wrapU;
  const int wrapV = slot == 2 ? e.wrap2V : slot == 1 ? e.wrap1V : e.wrapV;
  const bool nearest = slot == 1 ? e.nearest1 : slot == 2 ? false : e.nearest;
  const std::string key = nm->second + "|" + char('0' + wrapU) + char('0' + wrapV) +
                          (mode == 'd' ? "d" : mode == 'm' ? "m" : alphaFromRed ? "r" : "a") + (nearest ? "n" : "l");
  auto it = f.tex.find(key);
  if (it != f.tex.end()) {
    return it->second->ok ? it->second.get() : nullptr;
  }
  auto t = std::make_unique<FxTex>();
  auto bi = f.bntxIndex.find(nm->second);
  if (bi != f.bntxIndex.end()) {
    hd::Image im;
    std::string err;
    if (rtex::decodeTexture(f.bntx, f.bntx.textures[bi->second], im, err)) {
      if (mode == 'd') {
        bool opaque = true;
        for (size_t i = 0; i + 3 < im.px.size() && opaque; i += 4) {
          opaque = im.px[i + 3] == 0xFF;
        }
        for (size_t i = 0; i + 3 < im.px.size(); i += 4) {
          const uint8_t sOff = im.px[i], tOff = opaque ? im.px[i + 1] : im.px[i + 3];
          im.px[i] = 0xFF;
          im.px[i + 1] = 0x80;
          im.px[i + 2] = tOff;
          im.px[i + 3] = sOff;
        }
      } else if (mode == 'm') {
        // (a mask: its red, decoded to linear as its sRGB view gives it, into alpha; the colour white)
        const bool srgb = (f.bntx.textures[bi->second].format & 0xFF) == 6;
        for (size_t i = 0; i + 3 < im.px.size(); i += 4) {
          const float v = float(im.px[i]) / 255.0f;
          const float l = !srgb ? v : v <= 0.04045f ? v / 12.92f : std::pow((v + 0.055f) / 1.055f, 2.4f);
          im.px[i] = im.px[i + 1] = im.px[i + 2] = 0xFF;
          im.px[i + 3] = uint8_t(std::clamp(int(l * 255.0f + 0.5f), 0, 255));
        }
      } else if (alphaFromRed) {
        for (size_t i = 0; i + 3 < im.px.size(); i += 4) {
          im.px[i + 3] = im.px[i];
        }
      }
      // (diagnosis: $TTYD_REMAKE_FX_TEXDUMP=<folder> writes each picture as drawn, <name>_<key>.png; local only)
      if (const char* dumpDir = std::getenv("TTYD_REMAKE_FX_TEXDUMP"); dumpDir != nullptr && dumpDir[0] != '\0') {
        std::string fn = nm->second + "_" + key.substr(nm->second.size() + 1) + ".png";
        std::replace(fn.begin(), fn.end(), '|', '_');
        const std::vector<uint8_t> png = hd::encodePng(im);
        if (FILE* fp = std::fopen((std::string(dumpDir) + "/" + fn).c_str(), "wb")) {
          std::fwrite(png.data(), 1, png.size(), fp);
          std::fclose(fp);
        }
      }
      int w = im.w, h = im.h;
      while (w > 512 || h > 512) {
        w = (w + 1) / 2;
        h = (h + 1) / 2;
      }
      tileRgba8(im, w, h, t->gx);
      t->w = (w + 3) & ~3;
      t->h = (h + 3) & ~3;
      GXInitTexObj(&t->obj, t->gx.data(), u16((w + 3) & ~3), u16((h + 3) & ~3), GX_TF_RGBA8, gxWrap(wrapU),
                   gxWrap(wrapV), GX_FALSE);
      const GXTexFilter flt = nearest ? GX_NEAR : GX_LINEAR;
      GXInitTexObjLOD(&t->obj, flt, flt, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
      t->ok = true;
    } else {
      sayOnce(f.name + ": texture " + nm->second + ": " + err);
    }
  } else {
    sayOnce(f.name + ": no texture " + nm->second);
  }
  FxTex* r = t->ok ? t.get() : nullptr;
  f.tex[key] = std::move(t);
  return r;
}

// a 4x4 white texture for emitters without one
FxTex* whiteTex() {
  static FxTex t;
  if (!t.ok) {
    hd::Image im;
    im.resize(4, 4);
    std::fill(im.px.begin(), im.px.end(), uint8_t(0xFF));
    tileRgba8(im, 4, 4, t.gx);
    GXInitTexObj(&t.obj, t.gx.data(), 4, 4, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&t.obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    t.ok = true;
  }
  return &t;
}

// ---------------------------------------------------------------------------------------------- the sets ---

using M3 = std::array<float, 9>; // row-major 3x3

M3 m3Id() { return {1, 0, 0, 0, 1, 0, 0, 0, 1}; }
M3 m3Mul(const M3& a, const M3& b) {
  M3 r{};
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      r[i * 3 + j] = a[i * 3] * b[j] + a[i * 3 + 1] * b[3 + j] + a[i * 3 + 2] * b[6 + j];
    }
  }
  return r;
}
// rotate about X, then Y, then Z (radians) (the order is a guess)
M3 m3Euler(const float r[3]) {
  const float cx = std::cos(r[0]), sx = std::sin(r[0]), cy = std::cos(r[1]), sy = std::sin(r[1]),
              cz = std::cos(r[2]), sz = std::sin(r[2]);
  const M3 rx = {1, 0, 0, 0, cx, -sx, 0, sx, cx};
  const M3 ry = {cy, 0, sy, 0, 1, 0, -sy, 0, cy};
  const M3 rz = {cz, -sz, 0, sz, cz, 0, 0, 0, 1};
  return m3Mul(rz, m3Mul(ry, rx));
}
void m3Apply(const M3& m, const float v[3], float out[3]) {
  const float x = v[0], y = v[1], z = v[2];
  out[0] = m[0] * x + m[1] * y + m[2] * z;
  out[1] = m[3] * x + m[4] * y + m[5] * z;
  out[2] = m[6] * x + m[7] * y + m[8] * z;
}

struct Particle {
  float pos[3], vel[3];
  float age = 0, life = 1;
  float rot[3], rotAdd[3];
  float scale[3];
  float inhAlpha = 1, inhScale = 1;
  float inhColor[3] = {1, 1, 1};
  int key[4] = {}; // random colour keys: colour0, colour1, alpha0, alpha1
  int cell = 0;
  float scroll[2] = {}, uvs[2] = {};
  float wScroll[2] = {}, wUvs[2] = {}; // a warp emitter's map (texture 0, uvA[0]): its random start
  float uvRot = 0, wRot = 0; // the picture's and a warp map's random UV rotation start
  bool flipU = false, flipV = false;
  std::vector<float> hist; // a stripe's places, newest first (xyz each)
  uint32_t seq = 0;        // emission order in its instance (EP04 joins the particles in this order)
};

// one emitter running in a set (a child emitter runs once for the set, fed by its parent's particles)
struct Inst {
  const Emitter* em = nullptr;
  int parent = -1;        // the parent's index in the set (children)
  std::vector<int> kids;  // child instances
  M3 rot = m3Id();        // emitter rotation (for flat particles and the volume)
  float at[3] = {};       // emitter place (world; a child's offset from its parent particle)
  float time = 0;         // remake frames since the set started
  float rateAcc = 0;
  float nextEmit = -1; // a timed emitter's next emission (the dry ice's, dryIceTimed; -1 not yet)
  uint32_t emitted = 0; // particles made so far (their seq)
  std::vector<Particle> ps;
};

struct FxSet {
  unsigned id = 0;
  const void* effect = nullptr;
  bool battle = false, stopped = false;
  bool anchored = false; // a stage set (stageSet): at the stage's centre, never following its effect
  int pieces = 0;        // a burst set (burstSet): the GameCube pieces joined so far (its origin is their mean)
  bool gcToo = false;    // drawn in part: the GameCube effect draws beside it (a burst's later pieces too)
  float time = 0, stopTime = 0; // remake frames since it started; when its effect ended
  float origin[3] = {};
  float drop = 0; // a top-anchored effect (topAnchored): the set stands this far below the GameCube point
  float scale = 1; // GameCube units per remake unit, the effect's scale included
  PtclFile* file = nullptr;
  std::string name;
  std::vector<Inst> insts;
  // a MODEL row: CMN.bfres's animated model at the origin, facing the camera; its animations' stem
  // (the damage star's: Star01..03 by the number's digits, Star_Num01..06 one digit each) and the number shown
  void* model = nullptr;
  std::string stem;
  int number = -1;
  // a PROP row (the Crystal Stars): the model stands upright, turned about y by the effect's own yaw, for as long
  // as the effect lives; portRemakeFxPose updates it each frame
  bool prop = false;
  float yaw = 0;           // degrees (the GameCube's rotY)
  float alpha = 1;         // the effect's own alpha
  bool propHidden = false; // the model isn't drawn now (the GameCube draws in its place)
  bool offWorld = false;   // the effect draws in another camera (a menu's): nothing of the set draws
  // portRemakeFxTurn: the turn the whole set stands at (about its origin: emitters, places, velocities)
  M3 turn = m3Id();
  // the room's record it stands on (rfx3d::roomFx index, -1 none): drawn for the room alone (ambient, no GameCube
  // effect), or a GameCube effect's that claimed the record
  int rec = -1;
  bool ambient = false;
  // a prop whose effect picks its animation (portRemakeFxPropAnim: the stage's falling props): when the current one
  // began, and the one that follows it once it ends (C1_Hit_C2, then C2); animSet: a one-time animation holds its
  // last frame instead of looping
  float animStart = 0;
  std::string then;
  bool animSet = false;
  bool once = false;   // PropFit::once: ends with its animation, not its effect
  bool pinned = false; // stays where it is (its animation moves it now: a landed prop's bounce and roll)
  // a BACKDROP row (the item-get backdrop, mobj/common/Mobj_SubspaceBG): drawn in its camera's space so it fills
  // the view behind the effect's point, in the effect's own camera (itemget's work->camera: 5 over the world, the
  // partner and Mario on 7 in front of it), with the variant its use names ("_party": the party colour)
  bool backdrop = false;
  std::string variant;
  int cam = 4; // the camera the set draws in (CAMERA_3D)
};

// the model's animations for its number: the stem's own (no number), or StemNN with NN digits plus one digit
// animation per place (held at the digit), ones first: 1 digit Num01; 2 digits Num02 ones, Num03 tens; 3 digits
// Num04 ones, Num05 tens, Num06 hundreds (the Nums groups' places in the model, right to left)
int modelAnims(const FxSet& s, std::string* names, float* frames) {
  const int n = std::min(s.number, 999);
  if (n <= 0) {
    names[0] = s.stem;
    frames[0] = s.time;
    if (s.prop) {
      // (a prop runs as long as its effect: its animation loops, unless it is a one-time one the effect or the row
      // picked, which holds its last frame)
      const float len = rfx3d::fxAnimFrames(s.model, s.stem.c_str());
      const float t = s.time - s.animStart;
      const bool hold = (s.once || s.animSet) && !rfx3d::fxAnimLoops(s.model, s.stem.c_str());
      frames[0] = len <= 0.0f ? 0.0f : hold ? std::min(t, len) : std::fmod(t, len);
    }
    return 1;
  }
  const int digits = n >= 100 ? 3 : n >= 10 ? 2 : 1;
  static const int kFirst[4] = {0, 1, 2, 4};
  char buf[16];
  std::snprintf(buf, sizeof buf, "%02d", digits);
  names[0] = s.stem + buf;
  frames[0] = s.time;
  int v = n;
  for (int k = 0; k < digits; k++, v /= 10) {
    std::snprintf(buf, sizeof buf, "%s%02d", rtNameOf("#hc94a8c42c0479d46"), kFirst[digits] + k);
    names[1 + k] = s.stem + buf;
    frames[1 + k] = float(v % 10);
  }
  return 1 + digits;
}

// the model's animation has ended
bool modelDone(const FxSet& s) {
  std::string names[4];
  float frames[4];
  modelAnims(s, names, frames);
  const float len = rfx3d::fxAnimFrames(s.model, names[0].c_str());
  return len <= 0.0f || s.time >= len;
}

std::vector<std::unique_ptr<FxSet>> sSets;
unsigned sNextId = 1;
std::string sArea;
constexpr size_t kMaxParticles = 1024; // per emitter instance

int sphereDivCount(const Emitter& e) {
  static const int t[] = {2, 3, 4, 6, 8, 12, 20, 32};
  if (e.volume == kSphereDiv64) {
    return std::clamp(e.sphereTbl64 + 2, 2, 64); // (the 64 table's counts: a guess)
  }
  return t[std::clamp(e.sphereTbl, 0, 7)];
}

// how many particles one emission makes
// A line in equal steps makes one particle per emission at the next step (at the emitter's rate) instead of one at
// every step. The every-step reading made Shooting Star's Kirakira 5 stars a row every 3 frames (300 for the
// GameCube's 60), a solid khaki wall over the stage; one per emission (r60_fx9ab variant C) gives
// separate falling stars. On by default; $TTYD_REMAKE_FX_LINE_ONE=0 brings back the old reading for an A/B
bool lineOne(const Emitter& e) {
  static const bool on = envF("TTYD_REMAKE_FX_LINE_ONE", 1.0f) != 0.0f;
  return on && e.volume == kLineDiv && e.divLine > 1;
}

int emitCount(const Emitter& e, Inst& in) {
  int n;
  switch (lineOne(e) ? int(kLine) : e.volume) {
  case kCircleDiv:
    n = std::max(1, e.divCircle);
    if (e.divCircleRnd > 0) {
      n -= int(rnd01() * float(n) * float(e.divCircleRnd) / 100.0f);
    }
    return std::max(1, n);
  case kLineDiv:
    n = std::max(1, e.divLine);
    if (e.divLineRnd > 0) {
      n -= int(rnd01() * float(n) * float(e.divLineRnd) / 100.0f);
    }
    return std::max(1, n);
  case kSphereDiv:
  case kSphereDiv64:
    return sphereDivCount(e);
  default:
    in.rateAcc += std::max(0.0f, e.rate + rnd01() * e.rateRnd);
    n = int(in.rateAcc);
    in.rateAcc -= float(n);
    return n;
  }
}

void randDir(float out[3]) {
  const float z = rndPm(), a = rnd01() * 6.2831853f, r = std::sqrt(std::max(0.0f, 1.0f - z * z));
  out[0] = r * std::cos(a);
  out[1] = z;
  out[2] = r * std::sin(a);
}

// particle i of n: its place in the emitter's volume (emitter space, radius applied) and the outward direction
void volumePoint(const Emitter& e, int i, int n, float pos[3], float dir[3]) {
  const float* R = e.radius;
  float a = e.sweepStart + (e.sweepStartRnd ? rnd01() * 6.2831853f : 0.0f);
  pos[0] = pos[1] = pos[2] = 0.0f;
  switch (e.volume) {
  case kCircle:
  case kCircleDiv:
  case kCircleFill:
  case kCylinder:
  case kCylinderFill: {
    a += e.volume == kCircleDiv ? e.sweepLong * float(i) / float(std::max(1, n)) : rnd01() * e.sweepLong;
    float r = 1.0f;
    if (e.volume == kCircleFill || e.volume == kCylinderFill) {
      r = std::sqrt(rnd01());
    }
    dir[0] = std::sin(a);
    dir[1] = 0.0f;
    dir[2] = std::cos(a);
    pos[0] = dir[0] * R[0] * r;
    pos[2] = dir[2] * R[2] * r;
    if (e.volume == kCylinder || e.volume == kCylinderFill) {
      pos[1] = rndPm() * R[1];
    }
    return;
  }
  case kSphere:
  case kSphereFill:
  case kSphereDiv:
  case kSphereDiv64: {
    if (e.volume == kSphereDiv || e.volume == kSphereDiv64) {
      // n points spread evenly (golden-angle spiral)
      const float y = 1.0f - 2.0f * (float(i) + 0.5f) / float(std::max(1, n));
      const float r = std::sqrt(std::max(0.0f, 1.0f - y * y)), t = float(i) * 2.3999632f;
      dir[0] = r * std::cos(t);
      dir[1] = y;
      dir[2] = r * std::sin(t);
    } else {
      // longitude within the sweep, latitude from the top down to sweepLat
      const float lon = a + rnd01() * e.sweepLong;
      const float cosLat = 1.0f - rnd01() * (1.0f - std::cos(std::min(e.sweepLat, 3.1415927f)));
      const float sinLat = std::sqrt(std::max(0.0f, 1.0f - cosLat * cosLat));
      dir[0] = sinLat * std::sin(lon);
      dir[1] = cosLat;
      dir[2] = sinLat * std::cos(lon);
    }
    const float r = e.volume == kSphereFill ? std::cbrt(rnd01()) : 1.0f;
    for (int c = 0; c < 3; c++) {
      pos[c] = dir[c] * R[c] * r;
    }
    return;
  }
  case kBox:
  case kBoxFill: {
    for (int c = 0; c < 3; c++) {
      pos[c] = rndPm() * R[c];
    }
    if (e.volume == kBox) { // on a face
      const int f = int(rnd01() * 3.0f) % 3;
      pos[f] = (rnd01() < 0.5f ? -1.0f : 1.0f) * R[f];
    }
    break;
  }
  case kLine:
  case kLineDiv: {
    const float f = e.volume == kLineDiv && n > 1 ? float(i) / float(n - 1) - 0.5f : rnd01() - 0.5f;
    pos[2] = e.lineCenter + f * e.lineLength * R[2]; // (along z: a guess)
    break;
  }
  case kRectangle:
    pos[0] = rndPm() * R[0];
    pos[2] = rndPm() * R[2];
    break;
  default:
    break;
  }
  const float l = std::sqrt(pos[0] * pos[0] + pos[1] * pos[1] + pos[2] * pos[2]);
  if (l > 1e-5f) {
    for (int c = 0; c < 3; c++) {
      dir[c] = pos[c] / l;
    }
  } else {
    randDir(dir);
  }
}

void colourOf(const Emitter& e, const Particle& p, int which, float t, float out[3]);

// n new particles of instance `in`: at the emitter (top level) or at parent particle `par` (of emitter parEm)
void emit(FxSet& s, Inst& in, int n, const Particle* par, const Emitter* parEm) {
  const Emitter& e = *in.em;
  const float S = s.scale * (par != nullptr && e.inhScale ? par->inhScale * e.inhScaleRate : 1.0f);
  const bool dry = par == nullptr && dryIceTimed(s.name);
  for (int i = 0; i < n && in.ps.size() < kMaxParticles; i++) {
    Particle p;
    float lp[3], dir[3];
    if (dry) { // (a point at the origin, sent out anywhere over the sphere: dryIceTimed)
      lp[0] = lp[1] = lp[2] = 0.0f;
      randDir(dir);
    } else if (lineOne(e)) {
      volumePoint(e, int(in.emitted % unsigned(e.divLine)), e.divLine, lp, dir);
    } else {
      volumePoint(e, i, n, lp, dir);
    }
    if (e.posRnd > 0.0f) {
      float d[3];
      randDir(d);
      for (int c = 0; c < 3; c++) {
        lp[c] += d[c] * e.posRnd * rnd01();
      }
    }
    // velocity: outward, plus the designated direction (spread by the diffusion angle), less a random share
    float v[3];
    float dd[3] = {e.velDir[0], e.velDir[1], e.velDir[2]};
    if (e.velDiffusion > 0.0f) {
      float r[3];
      randDir(r);
      const float k = std::sin(std::min(e.velDiffusion, 3.1415927f) * 0.5f) * rnd01();
      for (int c = 0; c < 3; c++) {
        dd[c] += r[c] * k;
      }
    }
    const float keep = 1.0f - rnd01() * e.velRnd; // (0..1: readEmitter)
    for (int c = 0; c < 3; c++) {
      v[c] = (dir[c] * e.velAll + dd[c] * e.velDirScale) * keep;
      lp[c] *= e.emScale[c];
    }
    float wp[3], wv[3];
    m3Apply(in.rot, lp, wp);
    if (e.worldVel) {
      m3Apply(s.turn, v, wv); // (the set's own turn, portRemakeFxTurn: identity unless turned)
    } else {
      m3Apply(in.rot, v, wv);
    }
    const float* base = par != nullptr ? par->pos : s.origin;
    for (int c = 0; c < 3; c++) {
      p.pos[c] = base[c] + (in.at[c] + wp[c]) * S;
      p.vel[c] = wv[c] * S;
      if (par != nullptr && e.inhVel) {
        p.vel[c] += par->vel[c] * e.inhVelRate;
      }
    }
    p.life = e.infinite ? 1e9f : std::max(1.0f, float(e.life) * (1.0f - rnd01() * float(e.lifeRnd) / 100.0f));
    if (dry && !e.infinite) { // (an infinite card stays for the fog's life: dryIceTimed)
      p.life = dryIceLong(e) ? 350.0f + 20.0f * rndPm() : 100.0f;
    }
    // (one size draw a particle for all three axes: a puff keeps its shape, smaller or larger, not squashed)
    const float sizeRnd = rnd01();
    for (int c = 0; c < 3; c++) {
      float r0 = e.rotInit[c] + rnd01() * e.rotInitRnd[c];
      float ra = e.rotAdd[c] + rnd01() * e.rotAddRnd[c];
      if (e.rotRev[c] && rnd01() < 0.5f) {
        r0 = -r0;
        ra = -ra;
      }
      p.rot[c] = r0;
      p.rotAdd[c] = ra;
      p.scale[c] = e.pScale[c] * (1.0f - sizeRnd * e.pScaleRnd[c]);
    }
    p.inhScale = S / s.scale;
    if (par != nullptr && parEm != nullptr) {
      // the parent particle's alpha and colour now
      const float t = std::clamp(par->age / par->life, 0.0f, 1.0f);
      float pa[3], pc[3];
      if (e.inhAlpha0) {
        colourOf(*parEm, *par, 2, t, pa);
        p.inhAlpha = pa[0] * parEm->ec0[3] * par->inhAlpha;
      }
      if (e.inhColor0) {
        colourOf(*parEm, *par, 0, t, pc);
        for (int c = 0; c < 3; c++) {
          p.inhColor[c] = pc[c] * parEm->ec0[c] * par->inhColor[c];
        }
      }
    }
    const Keys* ks[4] = {&e.c0, &e.c1, &e.a0, &e.a1};
    for (int k = 0; k < 4; k++) {
      p.key[k] = ks[k]->n > 0 ? int(rnd01() * float(ks[k]->n)) % ks[k]->n : 0;
    }
    if (e.patType == 4) {
      p.cell = e.patNum > 1 ? e.patTable[int(rnd01() * float(e.patNum)) % e.patNum]
                            : int(rnd01() * float(e.div[0] * e.div[1]));
    }
    for (int c = 0; c < 2; c++) {
      p.scroll[c] = rndPm() * e.scrollRnd[c];
      p.uvs[c] = rndPm() * e.uvsRnd[c];
      if (e.warp || e.tex2) { // (the second coordinate's: a warp's map on slot 0, a second texture on slot 1)
        const UvAnim& ua = e.uvA[e.warp ? 0 : 1];
        p.wScroll[c] = rndPm() * ua.scrollRnd[c];
        p.wUvs[c] = rndPm() * ua.uvsRnd[c];
      }
    }
    p.uvRot = e.uvRotOn ? rndPm() * e.uvRotRnd : 0.0f;
    {
      const UvAnim& ua = e.uvA[e.warp ? 0 : 1];
      p.wRot = (e.warp || e.tex2) && ua.rotOn ? rndPm() * ua.rotRnd : 0.0f;
    }
    p.flipU = e.invRandU && rnd01() < 0.5f;
    p.flipV = e.invRandV && rnd01() < 0.5f;
    if (e.stripe == 2 || e.stripe == 3) {
      p.hist.assign(p.pos, p.pos + 3);
    }
    p.seq = in.emitted++;
    in.ps.push_back(p);
  }
}

// emission events of emitter e in [t0, t1) (its own frames: the set's, or the parent particle's age)
int events(const Emitter& e, float t0, float t1, bool stopped) {
  if (stopped) {
    return 0;
  }
  const float step = float(std::max(1, e.interval)); // (interval 0 and 1: every frame; a guess)
  const float s = float(std::max(0, e.start));
  const float end = e.oneTime ? s + float(std::max(1, e.duration)) : 1e30f;
  float k = std::ceil((std::max(t0, s) - s) / step);
  int n = 0;
  for (float f = s + k * step; f < t1 && f < end && n < 64; f = s + (++k) * step) {
    n++;
  }
  return n;
}

// the set's emitters: top ones placed once, children after their parent; returns how many child emitters it
// left out (meshes, stripes)
int addInst(FxSet& s, const Emitter& e, int parent, const M3& parentRot) {
  Inst in;
  in.em = &e;
  in.parent = parent;
  float r[3];
  for (int c = 0; c < 3; c++) {
    r[c] = e.rot[c] + rndPm() * e.rotRnd[c];
    in.at[c] = e.trans[c] + rndPm() * e.transRnd[c];
  }
  float at[3];
  m3Apply(parentRot, in.at, at);
  std::memcpy(in.at, at, sizeof(at));
  in.rot = m3Mul(parentRot, m3Euler(r));
  const int me = int(s.insts.size());
  s.insts.push_back(in);
  if (parent >= 0) {
    s.insts[size_t(parent)].kids.push_back(me);
  }
  int skipped = 0;
  for (const Emitter& c : e.children) {
    if (!c.skip.empty()) {
      sayOnce(s.name + "/" + e.name + "/" + c.name + ": " + c.skip + " emitter not drawn yet");
      skipped++;
      continue;
    }
    skipped += addInst(s, c, me, s.insts[size_t(me)].rot);
  }
  return skipped;
}

void stepSet(FxSet& s, float dt) {
  s.time += dt;
  const bool dry = dryIceTimed(s.name);
  for (size_t ii = 0; ii < s.insts.size(); ii++) {
    Inst& in = s.insts[ii];
    const Emitter& e = *in.em;
    // the top emitters emit on the set's clock (the dry ice's on its own timings, one particle each time)
    if (in.parent < 0 && dry) {
      if (in.nextEmit < 0.0f) {
        in.nextEmit = float(std::max(0, e.start));
      }
      for (int k = 0; !s.stopped && in.nextEmit < in.time + dt && k < 8; k++) {
        if (e.infinite && !in.ps.empty()) { // (its one card still standing: no second over it)
          in.nextEmit = in.time + dt;
          break;
        }
        emit(s, in, 1, nullptr, nullptr);
        in.nextEmit += dryIceLong(e) ? 80.0f + 40.0f * rnd01() : 100.0f;
      }
    } else if (in.parent < 0) {
      const int ev = events(e, in.time, in.time + dt, s.stopped);
      for (int k = 0; k < ev; k++) {
        emit(s, in, emitCount(e, in), nullptr, nullptr);
      }
    }
    in.time += dt;
    float g[3] = {};
    if (e.gravScale != 0.0f) {
      float gl[3] = {e.grav[0] * e.gravScale, e.grav[1] * e.gravScale, e.grav[2] * e.gravScale};
      if (e.worldGrav) {
        std::memcpy(g, gl, sizeof(g));
      } else {
        m3Apply(in.rot, gl, g);
      }
    }
    const float airK = e.air < 1.0f ? std::pow(e.air, dt) : 1.0f;
    const float regK = e.rotRegist < 1.0f ? std::pow(e.rotRegist, dt) : 1.0f;
    for (size_t pi = 0; pi < in.ps.size();) {
      Particle& p = in.ps[pi];
      const float t0 = p.age;
      p.age += dt;
      // (a dry-ice card stays through the set's fade-out once stopped: setDone ends it)
      if (p.age >= p.life || (s.stopped && e.infinite && !dry)) {
        in.ps[pi] = in.ps.back();
        in.ps.pop_back();
        continue;
      }
      for (int c = 0; c < 3; c++) {
        p.vel[c] = (p.vel[c] + g[c] * s.scale * dt) * airK;
        p.pos[c] += p.vel[c] * dt;
        p.rot[c] += p.rotAdd[c] * dt;
        p.rotAdd[c] *= regK;
      }
      // a stripe keeps a place each remake frame (its head is always where the particle is)
      if ((e.stripe == 2 || e.stripe == 3) && !p.hist.empty()) {
        if (std::floor(p.age) != std::floor(t0)) {
          p.hist.insert(p.hist.begin(), p.pos, p.pos + 3);
          if (p.hist.size() > size_t(e.stripePoints) * 3) {
            p.hist.resize(size_t(e.stripePoints) * 3);
          }
        } else {
          std::memcpy(p.hist.data(), p.pos, sizeof(float) * 3);
        }
      }
      // children emit from this particle on its own clock
      for (int k : in.kids) {
        Inst& ch = s.insts[size_t(k)];
        const int ev = events(*ch.em, t0, p.age, false);
        for (int j = 0; j < ev; j++) {
          const Particle copy = in.ps[pi]; // (emit may grow another instance's list, never this one's)
          emit(s, ch, emitCount(*ch.em, ch), &copy, &e);
        }
      }
      pi++;
    }
  }
}

// a prop's animation step: a one-time animation that has ended hands over to the one picked to follow it
void propStep(FxSet& s) {
  if (!s.prop || s.then.empty() || s.model == nullptr || rfx3d::fxAnimLoops(s.model, s.stem.c_str())) {
    return;
  }
  if (s.time - s.animStart >= rfx3d::fxAnimFrames(s.model, s.stem.c_str())) {
    s.stem = s.then;
    s.then.clear();
    s.animStart = s.time;
  }
}

// nothing left: every particle gone and no top emitter will emit again
bool setDone(const FxSet& s) {
  if (s.prop && s.once && s.model != nullptr) {
    // (its animation once through, whenever its effect ended)
    return s.time - s.animStart >= std::max(0.0f, rfx3d::fxAnimFrames(s.model, s.stem.c_str()));
  }
  const float sf = dryIceTimed(s.name) ? kDryFade : stopFade(); // (the dry ice fades out over its own 50 frames)
  if (s.stopped && sf > 0.0f && s.time - s.stopTime >= sf) {
    return true;
  }
  if (dryIceTimed(s.name) && !s.stopped) {
    return false; // (it emits on its own clock until the fog ends, whatever its emitters' one-time flag says)
  }
  if (s.model != nullptr && !s.stopped && (s.prop || !modelDone(s))) {
    return false;
  }
  for (const Inst& in : s.insts) {
    if (!in.ps.empty()) {
      return false;
    }
    if (in.parent < 0 && !s.stopped) {
      const Emitter& e = *in.em;
      if (!e.oneTime || in.time < float(std::max(0, e.start) + std::max(1, e.duration))) {
        return false;
      }
    }
  }
  return true;
}

// ------------------------------------------------------------------------------------------------ drawing ---

// soft particles by depth slices (the room light's soft fades, port/include/port/room_light.h): an emitter drawn in
// sSlices copies, each pushed farther from the eye by a step, so where a wall or the floor stands close behind a
// particle fewer copies pass the depth test and it fades out over the slices' reach instead of ending in a hard line.
// A textbook stand-in for a soft particle's depth fade (Lorach, "Soft Particles", NVIDIA 2007) for draws that can't
// read the depth. Each copy's alpha is the share that adds back up to the particle's own: a / n added, or
// 1 - (1 - a)^(1/n) laid over. 1: one plain draw
int sSlices = 1;
bool sSliceAdd = false;

float sliceAlpha(float a) {
  if (sSlices <= 1) {
    return a;
  }
  a = std::clamp(a, 0.0f, 1.0f);
  return sSliceAdd ? a / float(sSlices) : 1.0f - std::pow(1.0f - a, 1.0f / float(sSlices));
}

// a mesh seen through (alpha from the primitive's red, added: jin's stained-glass light shafts, light cones and
// glow rings, readEmitter's alphaPrimIn): soft-faded where it meets the floor or a wall like the particles, so a
// shaft standing in the floor has no hard ellipse at its foot (drawn in sMeshSlices copies over kMeshReach)
bool seeThroughMesh(const Emitter& e) {
  return e.meshId != 0 && e.alphaPrimIn == 2 && e.blendType == 1;
}

GXColor toColor(const float c[3], float a) {
  auto u = [](float v) { return u8(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f); };
  return GXColor{u(c[0]), u(c[1]), u(c[2]), u(a)};
}

// an emitter's colours (fixed, keys, colour scale) are linear: the remake samples its textures as sRGB (the glare texture
// is BC3 sRGB, format 0x1C06) and lights, blends and tone-maps in linear light before writing sRGB. Its textures are
// decoded here as stored, in display values, so a colour that multiplies them goes to display values too (x^(1/2.2),
// after the colour scale, before the clamp). Drawn raw, Shooting Star's stars (0.55 0.5 0.18 x 1.1) were khaki where
// the remake's are light gold (r60_fx7ab), and every mid colour was darker and duller than the remake's. Alpha stays
// linear. $TTYD_REMAKE_FX_LINEAR=0: colours as stored, as before
void toDisplay(float c[3]) {
  static const bool on = envF("TTYD_REMAKE_FX_LINEAR", 1.0f) != 0.0f;
  if (on) {
    for (int i = 0; i < 3; i++) {
      c[i] = c[i] > 0.0f ? std::pow(c[i], 1.0f / 2.2f) : 0.0f;
    }
  }
}

// the draw path's pass: into the G-buffer (deferred, lit like geometry), the HDR frame before bloom and
// the tone curve (forward), the LDR image after it (after-post, pre-HUD: drawn as is), the fake-shadow pass, or the
// distortion (refraction) pass. By the path id (u32 @0x764, one bit per path in each effect pass's mask):
//   2, 6 deferred; 7 deferred, only on the effect-mask meshes; 9 the fake shadow (it overwrites the baked shadow of
//   effect-mask surfaces in the G-buffer, draws nothing of its own); 1 an extra caster of the sun's shadow map
//   (nothing seen); 15 forward before the reflections; 11 the silhouette (only behind geometry); 16 forward, only on
//   the effect-mask meshes; 8 forward before the translucent models; 0, 3, 10 forward after them; 12 the same, its
//   second pass (heat haze, refraction: our distortion pass); 4 after the tone curve; 14 the 2D layer before the
//   HUD; 13 and 5 the 2D layers. Forward and deferred go through the frame's exposure and tone curve; 4, 14, 13 and
//   5 are drawn as they are. Lower priority draws first (pathPriority).
// REMAKE_GAP(11.2): ours draw every path forward in one pass: deferred ones unlit (deferredEmission), the masked
// paths 7 and 16 everywhere (the remake does that too where a room has no mask meshes), the silhouette path as
// forward, the after-post and 2D ones into the HDR frame without the exposure (still under the tone curve where the
// pixel is marked lit). Path 10 moves to path 8 while the room's fix-pre-model switch is on, to 3 on a distribute
// request: ours keep 10. Passes holding paths 3, 8, 11 or 12 hand the room's tiled lamp list to their particles
// (forward effects lit by the room's point and spot lamps): our room light has no tiled lamp list and the particles
// draw unlit. $TTYD_REMAKE_FX_PATHS=0: every id but 1 and 12 forward, as before.
// $TTYD_REMAKE_FX_PATH_LDR / $TTYD_REMAKE_FX_PATH_DEFERRED=<id>,<id>..: those ids taken as after-post / deferred, for
// checks. $TTYD_REMAKE_FX_PATH_LOG=1: each id's first emitter logged
extern "C" int portRemake3dRoomActive(void); // (remake_3d.cpp: a remake room or stage drawn, the rooms on)
enum PathClass { kPathForward, kPathDeferred, kPathAfterPost, kPathShadow, kPathDistort, kPathFakeShadow };
bool idIn(const char* list, uint32_t id) {
  for (const char* q = list; q != nullptr && *q != '\0';) {
    char* end = nullptr;
    const unsigned long v = std::strtoul(q, &end, 10);
    if (end == q) {
      break;
    }
    if (v == id) {
      return true;
    }
    q = *end == ',' ? end + 1 : end;
  }
  return false;
}
PathClass pathClass(uint32_t id) {
  static const char* const ldr = std::getenv("TTYD_REMAKE_FX_PATH_LDR");
  static const char* const deferred = std::getenv("TTYD_REMAKE_FX_PATH_DEFERRED");
  if (id == 1) {
    return kPathShadow;
  }
  if (id == 12) {
    return kPathDistort;
  }
  if (idIn(ldr, id)) {
    return kPathAfterPost;
  }
  if (idIn(deferred, id)) {
    return kPathDeferred;
  }
  static const bool table = envF("TTYD_REMAKE_FX_PATHS", 1.0f) != 0.0f;
  if (table) {
    switch (id) {
    case 2:
    case 6:
    case 7:
      return kPathDeferred;
    case 9:
      return kPathFakeShadow;
    case 4:
    case 5:
    case 13:
    case 14:
      return kPathAfterPost;
    default:
      break;
    }
  }
  return kPathForward;
}
// a path's priority in the frame (lower first): deferred 0x2f, the sun shadow's caster 0x30, forward before the
// reflections 0x5f, the silhouette, masked forward and before the translucent models 0x80, forward 0x8f, after the
// tone curve and the 2D layer before the HUD 0xcf, the 2D layers 0xdf / 0xe8. Unknown ids: forward's
int pathPriority(uint32_t id) {
  switch (id) {
  case 2:
  case 6:
  case 7:
  case 9:
    return 0x2f;
  case 1:
    return 0x30;
  case 15:
    return 0x5f;
  case 8:
  case 11:
  case 16:
    return 0x80;
  case 4:
  case 14:
    return 0xcf;
  case 13:
    return 0xdf;
  case 5:
    return 0xe8;
  default:
    return 0x8f;
  }
}
// the room's light is on (a remake room or stage drawn with its own parameters): an emitter on a deferred or forward
// path takes the frame's exposure (rset::exposure), as the remake's HDR frame gives it; an after-post one is drawn as
// is. The GT curve isn't laid on its colours: they are a vertex's ends of a ramp the texture mixes per pixel, and the
// curve on each end (both near 1 for an HDR flame) made the mix white: las_29's candle Fire came out as white eggs,
// the cream egg hdrScale had fixed. Outside the remake rooms nothing changes (toDisplay, hdrScale).
// The exposure is laid on once, here, as the remake's tone map gives it to the frame: no particle program of the
// remake exposes its own colour, and our HDR frame's tone step exposes only the bloom again, never the drawn pixels.
// So an emitter's HDR colour (tou_02's chandelier glare, (2.0, 1.803, 1.0)) is its colour times the exposure, no more
bool toneRouted(const Emitter& e) {
  static const bool log = envF("TTYD_REMAKE_FX_PATH_LOG", 0.0f) != 0.0f;
  if (log) {
    static std::set<uint32_t> seen;
    if (seen.insert(e.path).second) {
      FLOG("draw path %u: first on %s (%s)", e.path, e.name.c_str(),
           pathClass(e.path) == kPathAfterPost   ? "after-post"
           : pathClass(e.path) == kPathDeferred  ? "deferred"
           : pathClass(e.path) == kPathFakeShadow ? "fake shadow"
                                                  : "forward");
    }
  }
  if (!rprm::room().ok || !rset::now().ok || e.distort || portRemake3dRoomActive() == 0) {
    return false;
  }
  const PathClass c = pathClass(e.path);
  return c == kPathForward || c == kPathDeferred;
}

// a deferred particle's (paths 2, 6, 7: written into the G-buffer and lit like a surface) light, ours drawn forward:
// its colour stands for the lit albedo, and its emission (custom-shader float 3 x 0.1 in the emission channel, x 10 in
// the lighting: float 3 x albedo) is added over it, so the colour goes up by 1 + float 3, past white where it glows
// (the TEV scale carries it, hdrScale; the glow mark, deferredGlowLevel, gives the frame's bloom the rest). 1: not a
// deferred particle in a lit remake room. REMAKE_GAP(11.2): the room's lighting of the particle (ours: unlit), its F0
// (float 0) and roughness (float 1), and its extra-material id (18 effect non-metal, 19 metal, 20 other, by the
// emitter's shader-variation selector, which is not read; rows 18-20 then take the room's effect intensity and
// exposure). $TTYD_REMAKE_FX_DEFERRED_EMIT=0: no emission, as before
float deferredEmission(const Emitter& e) {
  static const bool on = envF("TTYD_REMAKE_FX_DEFERRED_EMIT", 1.0f) != 0.0f;
  if (!on || pathClass(e.path) != kPathDeferred || !toneRouted(e)) {
    return 1.0f;
  }
  return 1.0f + std::clamp(e.csdp[3], 0.0f, 10.0f); // (the emission channel's cap: 10)
}
// the deferred particle's glow level for the frame's glow mark (portRoomLightGlowLevelAlpha), as a glowing surface's
// (lightMark in remake_3d.cpp: emission over 0.25, levels at 1, 2, 4 and past); 0 none
int deferredGlowLevel(const Emitter& e) {
  const float em = deferredEmission(e) - 1.0f;
  return em <= 0.25f ? 0 : em <= 1.0f ? 1 : em <= 2.0f ? 2 : em <= 4.0f ? 3 : 4;
}

// an HDR emitter: one whose colours, times its colour scale, pass 1 (las_FLD_Candle's Fire: (1, 0.444, 0.246) and
// (1, 0.111, 0) x 4; the Core x 2). Its two colours were clamped to 1 per vertex before the texture mixed them, so
// both ends of the Fire's ramp came out near white and the flame was a cream egg: the remake mixes per pixel and
// tone-maps, its middles white-yellow and its edges a deep orange (a gallery picture). Here the vertex colours go
// down by the TEV scale returned (2 or 4), stay linear (the edge's (4, 0.44, 0) saturates to (1, 0.44, 0), not
// x^(1/2.2)'s (1, 0.69, 0)), and the combiner scales the mixed colour back up before its clamp. 1: not HDR, colours as
// toDisplay makes them. $TTYD_REMAKE_FX_HDR=0: per-vertex clamps everywhere, as before
int hdrScale(const Emitter& e) {
  static const bool on = envF("TTYD_REMAKE_FX_HDR", 1.0f) != 0.0f;
  if (!on) {
    return 1;
  }
  float m = 0.0f;
  for (int c = 0; c < 3; c++) {
    m = std::max({m, e.col0[c] * e.ec0[c], e.col1[c] * e.ec1[c]});
  }
  for (const Keys* k : {&e.c0, &e.c1}) {
    for (int i = 0; i < k->n; i++) {
      for (int c = 0; c < 3; c++) {
        m = std::max(m, k->k[i].v[c]);
      }
    }
  }
  m *= e.colorScale * (toneRouted(e) ? rset::exposure() * deferredEmission(e) : 1.0f); // (the exposure: toneRouted)
  return m <= 1.001f ? 1 : m <= 2.0f ? 2 : 4;
}

// a warp emitter's (the custom fire shader's: las candles, Fire Flower head/fireball/sparks, Hit_Fire's disk) alpha:
// the texture's alpha x its constant alpha 0 x the particle's own, clamped. The colour scale never touches the alpha
// (it lifts only the colours; the warp's alpha used to take it too, x 4 on the candles' Fire, so the egg stood solid
// and its pale heart (C0 x 4 clamped: (1, 1, 0.86)) filled it, las_29's flames pale yellow-white, not orange). An
// alpha 0 over 1 sharpens the edge (the candles' blue ring flame's 2.0: texels at 0.5 already opaque): the TEV's
// alpha scale (2 or 4) carries it, and the vertex alpha, which holds alpha 0 already, goes down by that scale
// (warpAlphaRest). $TTYD_REMAKE_FX_WARPALPHA=0: no sharpening
float warpAlpha(const Emitter& e) {
  static const bool on = envF("TTYD_REMAKE_FX_WARPALPHA", 1.0f) != 0.0f;
  const float a0 = e.colType[2] == 0 ? e.col0[3] : 1.0f; // (a constant alpha 0; keyed alphas stay as they are)
  return on && e.warp && a0 >= 2.0f ? (a0 >= 4.0f ? 4.0f : 2.0f) : 1.0f;
}
float warpAlphaRest(const Emitter& e) { return 1.0f / warpAlpha(e); }

// an HDR emitter (hdrScale > 1) blended by its alpha (preset 0): the remake blends its colour, past white, into its
// HDR frame and tone-maps after, so a half see-through part of it still reads saturated where its colour is past 1:
// las_29's candle Fire is lerp(C1, C0, texture) x 4 with the texture's alpha, at its heart (4, 1.6, 0.86) x 0.87, at
// its rim (4, 0.84, 0.3) x 0.3, an orange flame with a yellow-white heart. Clamped first and then blended, ours was a
// cream heart and a dim brown rim. So such an emitter is drawn premultiplied: the mixed colour times its alpha, then up
// by hdrScale and clamped (gxPremul, the last stage), blended one / one minus alpha. $TTYD_REMAKE_FX_PREMUL=0: clamped
// first, as before
bool hdrPremul(const Emitter& e) {
  static const bool on = envF("TTYD_REMAKE_FX_PREMUL", 1.0f) != 0.0f;
  return on && !e.distort && blended(e) && (e.blendType == 0 || e.blendType > 4) && hdrScale(e) > 1;
}
// the premultiplying stage (hdrPremul), after every other one: stage `at` (the stages before it counted by the caller)
void gxPremul(const Emitter& e, int at) {
  const GXTevStageID st = GXTevStageID(GX_TEVSTAGE0 + at);
  const int hs = hdrScale(e);
  GXSetNumTevStages(u8(at + 1));
  GXSetTevOrder(st, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
  GXSetTevColorIn(st, GX_CC_ZERO, GX_CC_CPREV, GX_CC_APREV, GX_CC_ZERO);
  GXSetTevAlphaIn(st, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXSetTevColorOp(st, GX_TEV_ADD, GX_TB_ZERO, hs == 4 ? GX_CS_SCALE_4 : hs == 2 ? GX_CS_SCALE_2 : GX_CS_SCALE_1,
                  GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(st, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(st);
  GXSetTevSwapMode(st, GX_TEV_SWAP0, GX_TEV_SWAP0);
}

// a colour or alpha of particle p at life t: fixed, one random key, or the keys
void colourOf(const Emitter& e, const Particle& p, int which, float t, float out[3]) {
  const Keys* ks[4] = {&e.c0, &e.c1, &e.a0, &e.a1};
  const float* fixed = which == 0 || which == 2 ? e.col0 : e.col1;
  const int type = e.colType[which];
  const int loopIdx[4] = {0, 2, 1, 3};
  float tt = t;
  const int li = loopIdx[which];
  if (e.loop[li] && e.loopRate[li] > 0) {
    tt = std::fmod(p.age, float(e.loopRate[li])) / float(e.loopRate[li]);
  }
  if (type == 0 || ks[which]->n == 0) {
    if (which >= 2) {
      out[0] = out[1] = out[2] = fixed[3];
    } else {
      std::memcpy(out, fixed, sizeof(float) * 3);
    }
  } else if (type == 1) {
    std::memcpy(out, ks[which]->k[p.key[which] % ks[which]->n].v, sizeof(float) * 3);
  } else {
    keysAt(*ks[which], tt, out);
  }
}

// the texture cell (atlas column/row) of particle p
int cellOf(const Emitter& e, const Particle& p, float t) {
  int idx;
  switch (e.patType) {
  case 1:
    idx = std::min(int(t * float(e.patNum)), e.patNum - 1);
    return e.patTable[std::max(0, idx)];
  case 2:
    idx = std::min(int(p.age / e.patFreq), e.patNum - 1);
    return e.patTable[std::max(0, idx)];
  case 3:
    idx = int(p.age / e.patFreq) % e.patNum;
    return e.patTable[std::max(0, idx)];
  case 4:
    return p.cell;
  default:
    return 0;
  }
}

void gxSetup(const Emitter& e, FxTex* tex, FxTex* tex1 = nullptr) {
  const bool two = tex1 != nullptr; // (e.tex2 and its texture read: drawInst)
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR1, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
  GXSetNumChans(2);
  GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
  GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
  GXSetNumTexGens(two ? 2 : 1);
  GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetNumIndStages(0);
  GXLoadTexObj(&tex->obj, GX_TEXMAP0);
  // the texture the colour stages read: texture 0, or with a second texture the two combined into register 2 by two
  // stages first (texture 1 to register 1; texture 0 with it, by the combiner's texture-1 blends)
  GXTevStageID st0 = GX_TEVSTAGE0, st1 = GX_TEVSTAGE1;
  GXTevColorArg tc = GX_CC_TEXC;
  GXTevAlphaArg ta = GX_CA_TEXA;
  GXTexCoordID tco = GX_TEXCOORD0;
  GXTexMapID tmap = GX_TEXMAP0;
  if (two) {
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY);
    GXLoadTexObj(&tex1->obj, GX_TEXMAP1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG1);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG1);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    // multiply: 0 + tex0 x c1; add: tex0 + c1; subtract: tex0 - c1
    if (e.tex1Blend == 0) {
      GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C1, GX_CC_ZERO);
    } else {
      GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_C1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    }
    if (e.tex1ABlend == 0) {
      GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A1, GX_CA_ZERO);
    } else {
      GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_A1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    }
    GXSetTevColorOp(GX_TEVSTAGE1, e.tex1Blend == 2 ? GX_TEV_SUB : GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE,
                    GX_TEVREG2);
    GXSetTevAlphaOp(GX_TEVSTAGE1, e.tex1ABlend == 2 ? GX_TEV_SUB : GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE,
                    GX_TEVREG2);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    st0 = GX_TEVSTAGE2;
    st1 = GX_TEVSTAGE3;
    tc = GX_CC_C2;
    ta = GX_CA_A2;
    tco = GX_TEXCOORD_NULL;
    tmap = GX_TEXMAP_NULL;
  }

  // the combiner: colour = C0 (0), C0 x tex (1), C0 x tex + C1 x (1 - tex) (2), C0 x tex + C1 (3); alpha = tex x A0
  // (0), (tex - (1 - A0)) x 2 (1), tex x A0 x A1 (4); 2 and 3 read the texture's red (the texture made so)
  const int cm = e.colorMode, am = e.alphaMode == 2 ? 0 : e.alphaMode == 3 ? 1 : e.alphaMode;
  GXSetNumTevStages(two ? 4 : 2);
  // stage 0: the C1 part (vertex colour 1)
  GXSetTevOrder(st0, tco, tmap, GX_COLOR1A1);
  if (cm == 2) {
    GXSetTevColorIn(st0, GX_CC_RASC, GX_CC_ZERO, tc, GX_CC_ZERO);
  } else if (cm == 3) {
    GXSetTevColorIn(st0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
  } else {
    GXSetTevColorIn(st0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
  }
  if (am == 4) {
    GXSetTevAlphaIn(st0, GX_CA_ZERO, ta, GX_CA_RASA, GX_CA_ZERO);
  } else {
    GXSetTevAlphaIn(st0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, ta);
  }
  GXSetTevColorOp(st0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(st0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(st0);
  GXSetTevSwapMode(st0, GX_TEV_SWAP0, GX_TEV_SWAP0);
  // stage 1: the C0 part (vertex colour 0) on top
  GXSetTevOrder(st1, tco, tmap, GX_COLOR0A0);
  if (cm == 0) {
    GXSetTevColorIn(st1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
  } else {
    GXSetTevColorIn(st1, GX_CC_ZERO, GX_CC_RASC, tc, GX_CC_CPREV);
  }
  // an HDR emitter's mixed colour back up by its scale, then clamped (hdrScale); premultiplied, the last stage does
  // that after the alpha (hdrPremul)
  const bool premul = hdrPremul(e);
  const int hs = premul ? 1 : hdrScale(e);
  GXSetTevColorOp(st1, GX_TEV_ADD, GX_TB_ZERO, hs == 4 ? GX_CS_SCALE_4 : hs == 2 ? GX_CS_SCALE_2 : GX_CS_SCALE_1,
                  GX_TRUE, GX_TEVPREV);
  if (am == 1 || am == 3) {
    GXSetTevKAlphaSel(st1, GX_TEV_KASEL_1);
    GXSetTevAlphaIn(st1, GX_CA_KONST, GX_CA_ZERO, GX_CA_RASA, GX_CA_APREV);
    GXSetTevAlphaOp(st1, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
  } else {
    GXSetTevAlphaIn(st1, GX_CA_ZERO, GX_CA_RASA, GX_CA_APREV, GX_CA_ZERO);
    // a warp emitter's alpha up by its colour scale (warpAlpha): the part over 4/2 rides on the vertex alpha
    const float wa = warpAlpha(e);
    GXSetTevAlphaOp(st1, GX_TEV_ADD, GX_TB_ZERO,
                    wa >= 4.0f ? GX_CS_SCALE_4 : wa >= 2.0f ? GX_CS_SCALE_2 : GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  }
  GXSetTevDirect(st1);
  GXSetTevSwapMode(st1, GX_TEV_SWAP0, GX_TEV_SWAP0);

  // blend (0 alpha, 1 add, 2 subtract, 3 multiply, 4 screen), depth (tested; written only when not blended)
  const GXCompare depthFn = GXCompare(e.depthFunc);
  if (!blended(e)) {
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetAlphaCompare(e.alphaTest ? GXCompare(e.alphaFunc) : GX_ALWAYS,
                      u8(std::clamp(e.alphaRef, 0.0f, 1.0f) * 255.0f), GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(e.depthTest ? GX_TRUE : GX_FALSE, depthFn, e.depthWrite ? GX_TRUE : GX_FALSE);
  } else {
    switch (e.blendType) {
    case 1:
      GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
      break;
    case 2:
      GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
      break;
    case 3:
      GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_ZERO, GX_LO_CLEAR);
      break;
    case 4:
      GXSetBlendMode(GX_BM_BLEND, GX_BL_INVDSTCLR, GX_BL_ONE, GX_LO_CLEAR);
      break;
    default:
      GXSetBlendMode(GX_BM_BLEND, premul ? GX_BL_ONE : GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
      break;
    }
    if (e.alphaTest) {
      GXSetAlphaCompare(GXCompare(e.alphaFunc), u8(std::clamp(e.alphaRef, 0.0f, 1.0f) * 255.0f), GX_AOP_AND,
                        GX_ALWAYS, 0);
    } else {
      GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    }
    // (written only by an emitter without byte 0x898 that asks for it, as when those drew opaque)
    GXSetZMode(e.depthTest ? GX_TRUE : GX_FALSE, depthFn, !e.target1 && e.depthWrite ? GX_TRUE : GX_FALSE);
  }
  GXSetZCompLoc(GX_FALSE);
  GXSetCullMode(GX_CULL_NONE);
  GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, GXColor{0xFF, 0xFF, 0xFF, 0xFF});
}

// a distortion emitter (after gxSetup): stage 0 draws the screen copy where the particle stands (texture coordinate 1
// from the position through the copy's frustum and the view), shifted by the offsets texture through indirect
// stage 0 (texture coordinate 0, the particle's own); stage 1 keeps the particle's alpha (its keys, the set's fade),
// so the bent picture blends in and out with it. Never written to depth
// The bend: the emitter's own strength (warpStr, as on a warp emitter: 0x100/0x104, in the particle's UV units; Nancy's
// Dst 0.015/0.01, Icebreath's breath sheet 0.4/0.2) as (map x 2 - 1) x strength of the particle's width on screen, in the
// copy's texels. One size per instance: its particles' mean place (at) and half width (half, world units), through
// the copy's frustum. Before, every distortion moved at most distortPx() screen pixels.
// $TTYD_REMAKE_FX_DISTORTSTR=0: that fixed bend, as before
bool gxDistort(PtclFile& f, const Emitter& e, float (*view)[4], const float at[3], float half) {
  GXTexObj screen;
  float fr[3][4];
  FxTex* off = texFor(f, e, false, 'd');
  if (off == nullptr || !portRemakeFxScreen(&screen, fr)) {
    return false;
  }
  Mtx tm;
  PSMTXConcat(fr, view, tm);
  GXSetNumTexGens(2);
  GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXLoadTexMtxImm(tm, GX_TEXMTX0, GX_MTX3x4);
  GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0);
  GXLoadTexObj(&screen, GX_TEXMAP1);
  GXLoadTexObj(&off->obj, GX_TEXMAP2);
  GXSetNumIndStages(1);
  GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD0, GX_TEXMAP2);
  GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
  float ku = std::clamp(distortPx() / 127.0f, 0.0f, 0.99f), kv = ku;
  s8 exp = 0;
  static const bool ownStr = envF("TTYD_REMAKE_FX_DISTORTSTR", 1.0f) != 0.0f;
  if (ownStr && half > 0.0f && (e.warpStr[0] > 0.0f || e.warpStr[1] > 0.0f)) {
    // the particle's full width across, then up, in the copy's 0..1 (after the divide), times its texels
    auto st = [&](const float w[3], float& s, float& t) {
      const float q = tm[2][0] * w[0] + tm[2][1] * w[1] + tm[2][2] * w[2] + tm[2][3];
      const float qq = std::fabs(q) > 1e-4f ? q : 1e-4f;
      s = (tm[0][0] * w[0] + tm[0][1] * w[1] + tm[0][2] * w[2] + tm[0][3]) / qq;
      t = (tm[1][0] * w[0] + tm[1][1] * w[1] + tm[1][2] * w[2] + tm[1][3]) / qq;
    };
    const float L = 2.0f * half;
    const float px[3] = {at[0] + view[0][0] * L, at[1] + view[0][1] * L, at[2] + view[0][2] * L};
    const float py[3] = {at[0] + view[1][0] * L, at[1] + view[1][1] * L, at[2] + view[1][2] * L};
    float s0, t0, s1, t1, s2, t2;
    st(at, s0, t0);
    st(px, s1, t1);
    st(py, s2, t2);
    const float du = std::hypot(s1 - s0, t1 - t0), dv = std::hypot(s2 - s0, t2 - t0);
    ku = e.warpStr[0] * du * float(GXGetTexObjWidth(&screen)) / 127.5f;
    kv = e.warpStr[1] * dv * float(GXGetTexObjHeight(&screen)) / 127.5f;
    while ((ku > 0.99f || kv > 0.99f) && exp < 5) {
      ku *= 0.5f;
      kv *= 0.5f;
      exp++;
    }
    ku = std::min(ku, 0.99f);
    kv = std::min(kv, 0.99f);
  }
  float im[2][3] = {{ku, 0.0f, 0.0f}, {0.0f, kv, 0.0f}};
  GXSetIndTexMtx(GX_ITM_0, im, exp);
  GXSetNumTevStages(2);
  GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
  GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
  GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
  GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
  GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
  GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
  GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(GX_TEVSTAGE1);
  GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
  GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
  GXSetZMode(e.depthTest ? GX_TRUE : GX_FALSE, GXCompare(e.depthFunc), GX_FALSE);
  return true;
}

// a warp emitter (after gxSetup with texture 1): both stages read texture 1 (texture coordinate 0, on slot 1's
// animation) shifted by texture 0's offsets through indirect stage 0 (texture coordinate 1, a second coordinate per
// vertex on slot 0's own animation: the map scrolls and stretches under the flame, so the bend moves). False: drawn
// unshifted, one coordinate per vertex
bool gxWarp(PtclFile& f, const Emitter& e, const FxTex* main) {
  FxTex* off = texFor(f, e, false, 'd', 0);
  if (off == nullptr || warpTexels() <= 0.0f) {
    return false;
  }
  GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
  GXSetNumTexGens(2);
  GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY);
  GXLoadTexObj(&off->obj, GX_TEXMAP2);
  GXSetNumIndStages(1);
  GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
  GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
  // the bend: the emitter's own strength (warpStr, texture-1 UV units) as the most the picture moves, (map x 2 - 1)
  // x strength, in texels of the picture as uploaded; the matrix's 2^exp carries what its +-1 entries cannot. Before,
  // every warp moved at most warpTexels() texels (6 of the candles' 256: the flame stood as its still egg, r60_fx10).
  // $TTYD_REMAKE_FX_WARPSTR=0: that fixed bend, as before
  static const bool ownStr = envF("TTYD_REMAKE_FX_WARPSTR", 1.0f) != 0.0f;
  float ku = std::clamp(warpTexels() / 127.0f, 0.0f, 0.99f), kv = ku;
  s8 exp = 0;
  if (ownStr && main != nullptr && main->w > 0 && main->h > 0 && (e.warpStr[0] > 0.0f || e.warpStr[1] > 0.0f)) {
    ku = e.warpStr[0] * float(main->w) / 127.5f;
    kv = e.warpStr[1] * float(main->h) / 127.5f;
    while ((ku > 0.99f || kv > 0.99f) && exp < 5) {
      ku *= 0.5f;
      kv *= 0.5f;
      exp++;
    }
    ku = std::min(ku, 0.99f);
    kv = std::min(kv, 0.99f);
  }
  float im[2][3] = {{ku, 0.0f, 0.0f}, {0.0f, kv, 0.0f}};
  GXSetIndTexMtx(GX_ITM_0, im, exp);
  GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
  GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
  return true;
}

// a distortion or warp emitter left its indirect stage on: the next draws go back to direct
void gxDistortEnd() {
  GXSetNumIndStages(0);
  GXSetTevDirect(GX_TEVSTAGE0);
  GXSetTevDirect(GX_TEVSTAGE1);
}

void norm3(float v[3]) {
  const float l = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
  if (l > 1e-6f) {
    v[0] /= l;
    v[1] /= l;
    v[2] /= l;
  }
}
void cross3(const float a[3], const float b[3], float o[3]) {
  o[0] = a[1] * b[2] - a[2] * b[1];
  o[1] = a[2] * b[0] - a[0] * b[2];
  o[2] = a[0] * b[1] - a[1] * b[0];
}

// a particle's axes in the world (its quad's or mesh's x, y and z) for its shape: camera-facing (spun about the
// view axis; complex billboards and meshes turn on all three), Y-facing, flat on the emitter (XY or XZ), or along
// its velocity
void axesOf(const Emitter& e, const Inst& in, const Particle& p, const float right[3], const float up[3],
            const float back[3], bool mesh, float ax[3], float ay[3], float az[3]) {
  auto fromM3 = [&](const M3& m, bool xz) {
    const float x[3] = {1, 0, 0}, y[3] = {0, 1, 0}, z[3] = {0, 0, 1}, nz[3] = {0, -1, 0};
    m3Apply(m, x, ax);
    m3Apply(m, xz ? z : y, ay);
    m3Apply(m, xz ? nz : z, az);
  };
  const float spinZ[3] = {0.0f, 0.0f, p.rot[2]};
  switch (e.shape) {
  case kBillY:
  case kBillYParallel: {
    float rh[3] = {right[0], 0.0f, right[2]};
    norm3(rh);
    const float yy[3] = {0.0f, 1.0f, 0.0f};
    float bh[3];
    cross3(rh, yy, bh);
    const M3 base = {rh[0], 0.0f, bh[0], rh[1], 1.0f, bh[1], rh[2], 0.0f, bh[2]};
    fromM3(m3Mul(base, m3Euler(mesh ? p.rot : spinZ)), false);
    return;
  }
  case kPolyXY:
  case kPolyXZ:
    fromM3(m3Mul(in.rot, m3Euler(p.rot)), e.shape == kPolyXZ);
    return;
  case kVelLook:
  case kVelLookPoly: {
    const float l = std::sqrt(p.vel[0] * p.vel[0] + p.vel[1] * p.vel[1] + p.vel[2] * p.vel[2]);
    if (l > 1e-5f) {
      for (int c = 0; c < 3; c++) {
        ay[c] = p.vel[c] / l;
      }
      cross3(ay, back, ax);
      norm3(ax);
      cross3(ax, ay, az);
      return;
    }
    break;
  }
  default:
    break;
  }
  const M3 cam = {right[0], up[0], back[0], right[1], up[1], back[1], right[2], up[2], back[2]};
  fromM3(m3Mul(cam, m3Euler(mesh || e.shape == kBillComplex ? p.rot : spinZ)), false);
}

// a flame's halo (ours): the remake's flames are bright past white (an HDR emitter, hdrScale > 1) and its frame blooms
// round them; ours clamp at white and stood as flat white tongues with no glow around them (las_29's candles, the
// rmlight audit 11-26). So each particle of a flame's brightest layer (a warp emitter whose colours reach 4x: the
// candles' and torches' Fire, not their Core) gets a soft glow behind it: a camera-facing quad kHaloSize times the
// flame's half width, a smooth round falloff (haloTex: (1 - r^2)^2), added in the flame's own hue (its colour 0
// scaled to its brightest channel, through the display curve) times kHaloStrength and the particle's alpha.
// kHaloSize 2.5 and kHaloStrength 0.1 are ours, by eye against the GameCube's candle glow (0.3 washed las_29 pink).
// $TTYD_REMAKE_FX_HALO=0: no halo
FxTex* haloTex() {
  static FxTex t;
  if (!t.ok) {
    constexpr int kN = 64;
    hd::Image im;
    im.resize(kN, kN);
    for (int y = 0; y < kN; y++) {
      for (int x = 0; x < kN; x++) {
        const float u = (float(x) + 0.5f) / kN * 2.0f - 1.0f, v = (float(y) + 0.5f) / kN * 2.0f - 1.0f;
        const float r2 = std::min(1.0f, u * u + v * v);
        const uint8_t a = uint8_t(std::lround(255.0f * (1.0f - r2) * (1.0f - r2)));
        uint8_t* px = &im.px[size_t(y * kN + x) * 4];
        px[0] = px[1] = px[2] = a; // (added: the colour carries the falloff)
        px[3] = a;
      }
    }
    tileRgba8(im, kN, kN, t.gx);
    GXInitTexObj(&t.obj, t.gx.data(), kN, kN, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&t.obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    t.w = t.h = kN;
    t.ok = true;
  }
  return &t;
}

// the pivot value that stands an upright Y quad on its bottom edge: 3 over a remake room (its flames by their own
// pivots), 2 over the GameCube's rooms, as the remake look has always drawn them there (its candles over their GameCube
// sconces). $TTYD_REMAKE_FX_PIVOT_BILLY_VAL=<n>: that value in every room
int billyBottomPivot() {
  static const int forced = int(envF("TTYD_REMAKE_FX_PIVOT_BILLY_VAL", -1.0f));
  return forced >= 0 ? forced : portRemake3dRoomActive() ? 3 : 2;
}

void drawHalo(const FxSet& s, const Inst& in, float (*view)[4]) {
  const Emitter& e = *in.em;
  static const bool haloOn = envF("TTYD_REMAKE_FX_HALO", 1.0f) != 0.0f;
  if (!haloOn || !e.draw || !e.warp || e.distort || in.ps.empty() || hdrScale(e) < 4) {
    return;
  }
  constexpr float kHaloSize = 2.5f, kHaloStrength = 0.1f;
  FxTex* tex = haloTex();
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
  GXSetNumChans(1);
  GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
  GXSetNumTexGens(1);
  GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetNumIndStages(0);
  GXLoadTexObj(&tex->obj, GX_TEXMAP0);
  GXSetNumTevStages(1);
  GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
  GXSetTevDirect(GX_TEVSTAGE0);
  GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
  GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
  GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
  GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
  GXSetCullMode(GX_CULL_NONE);
  const float right[3] = {view[0][0], view[0][1], view[0][2]}, up[3] = {view[1][0], view[1][1], view[1][2]};
  // (a flame standing on its bottom edge: drawInst's lift)
  static const bool liftBillY = envF("TTYD_REMAKE_FX_PIVOT_BILLY", 1.0f) != 0.0f;
  const bool lifted = liftBillY && e.pivot == billyBottomPivot() && e.shape == kBillY;
  const size_t n = std::min<size_t>(in.ps.size(), 4000);
  GXBegin(GX_QUADS, GX_VTXFMT7, u16(n * 4));
  for (size_t i = 0; i < n; i++) {
    const Particle& p = in.ps[i];
    const float t = e.infinite ? 0.5f : std::clamp(p.age / p.life, 0.0f, 1.0f);
    float c[3];
    colourOf(e, p, 0, t, c);
    const float top = std::max({c[0], c[1], c[2], 1e-4f});
    for (float& v : c) {
      v /= top;
    }
    toDisplay(c);
    const float a = std::clamp(p.inhAlpha, 0.0f, 1.0f) * kHaloStrength;
    const GXColor k = {u8(std::clamp(c[0] * a, 0.0f, 1.0f) * 255.0f), u8(std::clamp(c[1] * a, 0.0f, 1.0f) * 255.0f),
                       u8(std::clamp(c[2] * a, 0.0f, 1.0f) * 255.0f), 0xFF};
    const float hx = 0.5f * p.scale[0] * s.scale * p.inhScale, hy = 0.5f * p.scale[1] * s.scale * p.inhScale;
    const float r = kHaloSize * std::max(hx, hy);
    const float cy = lifted ? hy : 0.0f; // (the flame's middle)
    const float mid[3] = {p.pos[0], p.pos[1] + cy, p.pos[2]};
    static const float kC[4][2] = {{-1, 1}, {1, 1}, {1, -1}, {-1, -1}};
    for (int q = 0; q < 4; q++) {
      GXPosition3f32(mid[0] + (right[0] * kC[q][0] + up[0] * kC[q][1]) * r,
                     mid[1] + (right[1] * kC[q][0] + up[1] * kC[q][1]) * r,
                     mid[2] + (right[2] * kC[q][0] + up[2] * kC[q][1]) * r);
      GXColor4u8(k.r, k.g, k.b, k.a);
      GXTexCoord2f32(kC[q][0] * 0.5f + 0.5f, 0.5f - kC[q][1] * 0.5f);
    }
  }
  GXEnd();
}

void drawInst(const FxSet& s, const Inst& in, float (*view)[4], float (*posView)[4]) {
  const Emitter& e = *in.em;
  if (!e.draw || in.ps.empty()) {
    return;
  }
  // the eye in the particles' space (the camera offset's: -R^T t of the positions' view)
  float eye[3] = {0.0f, 0.0f, 0.0f};
  const bool eyeOk = posView != nullptr;
  if (eyeOk) {
    for (int c = 0; c < 3; c++) {
      eye[c] = -(posView[0][c] * posView[0][3] + posView[1][c] * posView[1][3] + posView[2][c] * posView[2][3]);
    }
  }
  // (the fake-shadow path writes only the baked shadow of the G-buffer under it, which ours has not: nothing drawn.
  // REMAKE_GAP(11.2): that darkening of effect-mask surfaces; no shipped emitter uses the path)
  if (pathClass(e.path) == kPathFakeShadow) {
    return;
  }
  const rfx3d::Mesh* mesh = e.meshId != 0 ? meshFor(*s.file, e.meshId) : nullptr;
  if (e.meshId != 0 && mesh == nullptr) {
    return;
  }
  // texture 0's alpha from its red: the alpha processes 2 and 3 (gxSetup), or slot 0's alpha source 2 (Emitter::
  // alpha0In). A warp emitter's slot 0 is its distortion map, its picture slot 1: slot 0's source leaves it alone
  constexpr int kAlphaFromRed = 2;
  const bool red = e.alphaMode == 2 || e.alphaMode == 3 || (!e.warp && e.alpha0In == kAlphaFromRed);
  FxTex* tex1 = e.tex2 ? texFor(*s.file, e, e.alpha1In == kAlphaFromRed, 0, 1) : nullptr;
  FxTex* tex = texFor(*s.file, e, red, 0, e.warp ? 1 : 0);
  if (tex == nullptr) {
    tex = whiteTex();
  }
  gxSetup(e, tex, tex1);
  const bool tex2On = tex1 != nullptr;
  const int hs = e.distort ? 1 : hdrScale(e); // (a distortion draws the screen copy, not its colours)
  const bool toned = toneRouted(e);
  const float emit = toned ? deferredEmission(e) : 1.0f;
  // a glowing deferred particle marks the frame as a glowing surface does (its glow level in the frame's alpha),
  // then the camera's alpha writes go back (the 3D cameras 4, 5 and 7 draw with them off)
  struct GlowMark {
    int cam = -1;
    ~GlowMark() {
      if (cam >= 0) {
        GXSetDstAlpha(GX_DISABLE, 0);
        GXSetAlphaUpdate(cam == 4 || cam == 5 || cam == 7 ? GX_FALSE : GX_TRUE);
      }
    }
  } glowMark;
  if (const int lv = toned ? deferredGlowLevel(e) : 0; lv > 0) {
    GXSetAlphaUpdate(GX_TRUE);
    GXSetDstAlpha(GX_ENABLE, portRoomLightGlowLevelAlpha(lv));
    glowMark.cam = s.cam;
  }
  // the rest of a warp emitter's alpha scale (warpAlpha; not on the subtract alpha modes 1 and 3, which gxSetup
  // leaves at x 1)
  const float waRest = e.alphaMode == 1 || e.alphaMode == 3 ? 1.0f : warpAlphaRest(e);
  // a distortion's one size: its particles' mean place and half width (their scale, the set's, inherited; not keys)
  float dAt[3] = {}, dHalf = 0.0f;
  if (e.distort) {
    for (const Particle& p : in.ps) {
      for (int c = 0; c < 3; c++) {
        dAt[c] += p.pos[c];
      }
      dHalf += 0.25f * (p.scale[0] + p.scale[1]) * s.scale * p.inhScale;
    }
    const float n = float(in.ps.size());
    for (float& v : dAt) {
      v /= n;
    }
    dHalf /= n;
  }
  if (e.distort && !gxDistort(*s.file, e, view, dAt, dHalf)) {
    return;
  }
  const bool warpOn = e.warp && gxWarp(*s.file, e, tex);
  // a warp's mask (Emitter::mask): a third coordinate (the mesh's own UV, scrolled by slot 2's rate), the mask on
  // map 3, one more stage: alpha x the mask's (linear) red, the colour as it is
  FxTex* maskTex = warpOn && e.mask && mesh != nullptr ? texFor(*s.file, e, false, 'm', 2) : nullptr;
  if (maskTex != nullptr) {
    GXSetVtxDesc(GX_VA_TEX2, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_TEX2, GX_TEX_ST, GX_F32, 0);
    GXSetNumTexGens(3);
    GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX2, GX_IDENTITY);
    GXLoadTexObj(&maskTex->obj, GX_TEXMAP3);
    GXSetNumTevStages(3);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP3, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
  }
  if (hdrPremul(e)) { // (after the texture stages and the warp's mask)
    gxPremul(e, (tex2On ? 4 : 2) + (maskTex != nullptr ? 1 : 0));
  }
  struct DistortEnd {
    bool on;
    ~DistortEnd() {
      if (on) {
        gxDistortEnd();
      }
    }
  } distortEnd{e.distort || e.warp};
  // the camera's axes in the world (rows of the view's rotation)
  const float right[3] = {view[0][0], view[0][1], view[0][2]}, up[3] = {view[1][0], view[1][1], view[1][2]},
              back[3] = {view[2][0], view[2][1], view[2][2]};
  float fade = s.stopped && stopFade() > 0.0f ? std::clamp(1.0f - (s.time - s.stopTime) / stopFade(), 0.0f, 1.0f)
                                              : 1.0f;
  if (dryIceTimed(s.name)) { // (in over its first 50 frames, out over 50 once stopped: dryIceTimed)
    fade = std::clamp(s.time / kDryFade, 0.0f, 1.0f) *
           (s.stopped ? std::clamp(1.0f - (s.time - s.stopTime) / kDryFade, 0.0f, 1.0f) : 1.0f);
  }
  const size_t n = std::min<size_t>(in.ps.size(), mesh != nullptr ? 2000 : 16000);
  const bool batched = mesh == nullptr && e.stripe == 0; // all quads in one begin; meshes and stripes each their own
  const float gain = setGain(s.name); // (our HDR stand-in, setGain)
  // the room light pass multiplies every pixel of the 3D scene by the light's headroom (rset::headroom: the lit draws
  // went to GX at 1/h of their light), the effects drawn into it before the pass too: an effect took x h on top of its
  // own colour (tou_02's added floor beams at 1.5 x). So its colours go in at 1/h, as the unlit shapes' do. Not a
  // multiply (blend 3: the frame times it, already at 1/h). $TTYD_REMAKE_FX_HEADROOM=0: x 1, as before
  static const bool headroomOn = envF("TTYD_REMAKE_FX_HEADROOM", 1.0f) != 0.0f;
  const float hrDiv = headroomOn && s.cam == 4 && !e.distort && !(blended(e) && e.blendType == 3) &&
                              rset::headroom() > 1.0f
                          ? 1.0f / rset::headroom()
                          : 1.0f;
  if (batched) {
    GXBegin(GX_QUADS, GX_VTXFMT7, u16(n * 4));
  }
  // meshes and stripes: their particles' primitives in as few begins as fit a draw's 16-bit count, not one begin
  // (one draw) a particle. The level-up's confetti (a new set every 20 frames while the stat is picked, about nine
  // standing, each a paper mesh a particle) made thousands of draws a frame and the frame rate fell to almost
  // nothing. Same vertices in the same order: the picture is unchanged
  auto vertsOf = [&](const Particle& p) -> size_t {
    if (e.stripe != 0) {
      const size_t np = p.hist.size() / 3;
      return np < 2 ? 0 : (np - 1) * 4;
    }
    return mesh != nullptr ? mesh->idx.size() : 0;
  };
  size_t partLeft = 0; // vertices the open begin still takes
  bool partOpen = false;
  auto partBegin = [&](size_t i) {
    const size_t v = vertsOf(in.ps[i]);
    if (v == 0 || partLeft >= v) {
      partLeft -= v;
      return;
    }
    if (partOpen) {
      GXEnd();
    }
    size_t total = 0;
    for (size_t j = i; j < n; j++) {
      const size_t vj = vertsOf(in.ps[j]);
      if (total + vj > 0xFFFF) {
        break;
      }
      total += vj;
    }
    total = std::max(total, v);
    GXBegin(e.stripe != 0 ? GX_QUADS : GX_TRIANGLES, GX_VTXFMT7, u16(total));
    partOpen = true;
    partLeft = total - v;
  };
  // EP04: the ribbon's points (each live particle's place, half width and colours), joined after the loop
  struct ConnPoint {
    uint32_t seq;
    float pos[3], half;
    GXColor c0, c1;
  };
  std::vector<ConnPoint> conn;
  for (size_t i = 0; i < n; i++) {
    const Particle& p = in.ps[i];
    // an infinite particle (one candle flame for the room's life) runs its keys over its life (e.life) and, when its
    // alpha keys end where they start (las_FLD_Candle's Glow: 0, 0.58, 0.05, 0.52, 0 over 10 frames), again and
    // again; held at the last otherwise. Before, its keys stood at their start for good (the Glow at alpha 0)
    float t;
    if (e.infinite) {
      const float life = float(std::max(1, e.life));
      const bool cycle = e.a0.n > 1 && e.a0.k[0].v[0] == e.a0.k[e.a0.n - 1].v[0];
      t = cycle ? std::fmod(p.age, life) / life : std::clamp(p.age / life, 0.0f, 1.0f);
    } else {
      t = std::clamp(p.age / p.life, 0.0f, 1.0f);
    }
    float c0[3], c1[3], a0[3], a1[3], sk[3];
    colourOf(e, p, 0, t, c0);
    colourOf(e, p, 1, t, c1);
    colourOf(e, p, 2, t, a0);
    colourOf(e, p, 3, t, a1);
    float ts = t;
    if (e.loop[4] && e.loopRate[4] > 0) {
      ts = std::fmod(p.age, float(e.loopRate[4])) / float(e.loopRate[4]);
    }
    keysAt(e.scale, ts, sk);
    for (int c = 0; c < 3; c++) {
      c0[c] *= e.colorScale * e.ec0[c] * p.inhColor[c] * gain * hrDiv;
      c1[c] *= e.colorScale * e.ec1[c] * hrDiv;
    }
    const float lin0[3] = {c0[0], c0[1], c0[2]}; // (a lit mesh lights it before the display curve)
    if (toned) { // the HDR frame's exposure (toneRouted), then as any emitter: the ramp mixed per pixel
      const float ex = rset::exposure() * emit; // (a deferred particle's emission over its colour: deferredEmission)
      for (int c = 0; c < 3; c++) {
        c0[c] *= ex;
        c1[c] *= ex;
      }
    }
    if (hs > 1) { // HDR: linear, down by the combiner's scale (hdrScale)
      for (int c = 0; c < 3; c++) {
        c0[c] /= float(hs);
        c1[c] /= float(hs);
      }
    } else {
      toDisplay(c0);
      toDisplay(c1);
    }
    const GXColor k0 = toColor(c0, sliceAlpha(a0[0] * e.ec0[3] * p.inhAlpha * fade * waRest * gain)),
                  k1 = toColor(c1, a1[0] * e.ec1[3]);
    // a quad spans -0.5..0.5 of the particle's scale; a mesh is drawn at its own size times the scale
    const float half = mesh != nullptr ? 1.0f : 0.5f;
    const float sx = p.scale[0] * sk[0] * s.scale * p.inhScale * half,
                sy = p.scale[1] * sk[1] * s.scale * p.inhScale * half,
                sz = p.scale[2] * sk[2] * s.scale * p.inhScale * half;
    float ax[3], ay[3], az[3];
    axesOf(e, in, p, right, up, back, mesh != nullptr, ax, ay, az);
    // $TTYD_REMAKE_FX_LOG_DRAW=<part of an emitter's name>: its particles as drawn, every 30th frame of the set
    if (static const char* const kTrace = std::getenv("TTYD_REMAKE_FX_LOG_DRAW");
        kTrace != nullptr && e.name.find(kTrace) != std::string::npos && int(in.time) % 30 == 0 && i < 2) {
      FLOG("draw %s t%.0f #%zu/%zu age %.0f at %.0f %.0f %.0f half %.1f %.1f rgba %d %d %d %d atest %d f%d ref %.2f",
           e.name.c_str(), in.time, i, n, p.age, p.pos[0], p.pos[1], p.pos[2], sx, sy, k0.r, k0.g, k0.b, k0.a,
           e.alphaTest ? 1 : 0, e.alphaFunc, e.alphaRef);
    }
    // once a room, each added emitter as first drawn (its preset byte at 0x89e, the blend taken, its alpha and colour
    // as read and as sent, the exposure, headroom and TEV scale on it, a mesh's alpha source and vertex colour range).
    // $TTYD_REMAKE_FX_BLEND_LOG=0: none; =2: every emitter, not only the added ones
    if (static const int blendLog = int(envF("TTYD_REMAKE_FX_BLEND_LOG", 1.0f));
        i == 0 && blendLog > 0 && (blendLog >= 2 || e.blendType == 1) && rprm::room().ok) {
      static std::string logRoom;
      static std::set<std::string> logged;
      if (logRoom != rprm::room().name) {
        logRoom = rprm::room().name;
        logged.clear();
      }
      if (logged.insert(s.name + "|" + e.name).second) {
        static const char* const kBlendName[] = {"alpha", "add", "subtract", "multiply", "screen"};
        const char* bn = !blended(e)                                ? "none"
                         : e.blendType >= 1 && e.blendType <= 4      ? kBlendName[e.blendType]
                         : hdrPremul(e)                              ? "alpha, premultiplied"
                                                                     : "alpha";
        int lo[4] = {255, 255, 255, 255}, hi[4] = {};
        if (mesh != nullptr) {
          for (size_t q = 0; q + 3 < mesh->clr.size(); q += 4) {
            for (int c = 0; c < 4; c++) {
              lo[c] = std::min<int>(lo[c], mesh->clr[q + c]);
              hi[c] = std::max<int>(hi[c], mesh->clr[q + c]);
            }
          }
        }
        FLOG("blend %s: %s/%s path %u preset %d (on %d, target1 %d) as %s; alpha %.3f (key %.3f x %.3f), colour %.3f "
             "%.3f %.3f (scale %.2f), exposure %.3f, headroom 1/%.2f, tev x%d, sent %d %d %d %d; mesh %d alpha src "
             "tex %d prim %d, vertex rgba %d..%d %d..%d %d..%d %d..%d; slices %d",
             logRoom.c_str(), s.name.c_str(), e.name.c_str(), e.path, e.blendType, blended(e) ? 1 : 0, e.target1 ? 1 : 0,
             bn, a0[0] * e.ec0[3], a0[0], e.ec0[3], lin0[0] / std::max(hrDiv * gain, 1e-6f),
             lin0[1] / std::max(hrDiv * gain, 1e-6f), lin0[2] / std::max(hrDiv * gain, 1e-6f), e.colorScale,
             toned ? rset::exposure() * emit : 1.0f, 1.0f / hrDiv, hs, k0.r, k0.g, k0.b, k0.a, mesh != nullptr ? 1 : 0,
             e.alpha0In, e.alphaPrimIn, mesh != nullptr && !mesh->clr.empty() ? lo[0] : -1, hi[0], lo[1], hi[1], lo[2],
             hi[2], lo[3], hi[3], sSlices);
      }
    }
    // the texture cell and its animation
    const int cell = std::max(0, cellOf(e, p, t));
    const float cw = 1.0f / float(e.div[0]), chh = 1.0f / float(e.div[1]);
    const float u0 = float(cell % e.div[0]) * cw, v0 = float((cell / e.div[0]) % e.div[1]) * chh;
    float su = e.uvScale[0], sv = e.uvScale[1], ou = 0.0f, ov = 0.0f;
    if (e.uvScaleAnim) {
      su *= e.uvsInit[0] + e.uvsAdd[0] * p.age + p.uvs[0];
      sv *= e.uvsInit[1] + e.uvsAdd[1] * p.age + p.uvs[1];
    }
    if (e.uvScroll) {
      ou = e.scrollInit[0] + e.scrollAdd[0] * p.age + p.scroll[0];
      ov = e.scrollInit[1] + e.scrollAdd[1] * p.age + p.scroll[1];
    }
    // the picture's UV rotation now (UvAnim::rotOn: start, its random part, a turn a frame); none in an atlas cell
    const float uvRot = e.uvRotOn && e.div[0] == 1 && e.div[1] == 1
                            ? e.uvRotInit + p.uvRot + e.uvRotAdd * p.age
                            : 0.0f;
    auto uvOf = [&](float s01, float t01, float& uu, float& vv) {
      if (p.flipU) {
        s01 = 1.0f - s01;
      }
      if (p.flipV) {
        t01 = 1.0f - t01;
      }
      // the repetition spans the particle 0..2 on a 2 (the mirror wrap's middle at its middle); not inside an atlas
      // cell, which it would run out of
      const float ru = e.div[0] == 1 ? float(e.rep[0]) : 1.0f, rv = e.div[1] == 1 ? float(e.rep[1]) : 1.0f;
      float lu = (s01 - 0.5f) * su, lv = (t01 - 0.5f) * sv;
      if (uvRot != 0.0f) { // turned about the particle's middle (not inside an atlas cell, as the repetition)
        const float c = std::cos(uvRot), s = std::sin(uvRot), r0 = lu;
        lu = c * r0 - s * lv;
        lv = s * r0 + c * lv;
      }
      uu = u0 + cw * ru * (lu + 0.5f) + ou;
      vv = v0 + chh * rv * (lv + 0.5f) + ov;
    };
    // a warp emitter's map coordinate (texture 0 on its own animation, uvA[0]), after the picture's: the candles'
    // dst01 at 0.4 of its height, scrolled 0.01 a frame in v from a random start; a second texture's the same way on
    // slot 1's animation (uvA[1])
    const UvAnim& wa = e.uvA[tex2On ? 1 : 0];
    const bool second = warpOn || tex2On;
    float wsu = wa.uvScale[0], wsv = wa.uvScale[1], wou = 0.0f, wov = 0.0f;
    if (second) {
      if (wa.scaleAnim) {
        wsu *= wa.uvsInit[0] + wa.uvsAdd[0] * p.age + p.wUvs[0];
        wsv *= wa.uvsInit[1] + wa.uvsAdd[1] * p.age + p.wUvs[1];
      }
      if (wa.scroll) {
        wou = wa.scrollInit[0] + wa.scrollAdd[0] * p.age + p.wScroll[0];
        wov = wa.scrollInit[1] + wa.scrollAdd[1] * p.age + p.wScroll[1];
      }
    }
    auto uv1Of = [&](float s01, float t01, float& uu, float& vv) {
      // a normal emitter's second texture runs v the other way up: the stage dry ice's mask
      // (its alpha texture: solid for v 0..0.56, gone by 0.7) is a fog bank whose solid foot sits in
      // the floor (pivot at the bottom, soft-faded into it) and whose top thins out. Read top-down it was a hard
      // straight edge in the air over the stage (rfxe15 vs rfxe_flip2). A finding from that mask, not the library's
      // code. $TTYD_REMAKE_FX_TEX2FLIPV=0: as slot 0, as before
      static const bool tex2FlipV = envF("TTYD_REMAKE_FX_TEX2FLIPV", 1.0f) != 0.0f;
      if (tex2On && tex2FlipV) {
        t01 = 1.0f - t01;
      }
      float lu = (s01 - 0.5f) * wsu, lv = (t01 - 0.5f) * wsv;
      if (wa.rotOn) {
        const float a = wa.rotInit + p.wRot + wa.rotAdd * p.age, c = std::cos(a), s = std::sin(a), r0 = lu;
        lu = c * r0 - s * lv;
        lv = s * r0 + c * lv;
      }
      uu = float(wa.rep[0]) * (lu + 0.5f) + wou;
      vv = float(wa.rep[1]) * (lv + 0.5f) + wov;
    };
    auto texOut = [&](float s01, float t01) {
      float uu, vv;
      uvOf(s01, t01, uu, vv);
      GXTexCoord2f32(uu, vv);
      if (second) {
        uv1Of(s01, t01, uu, vv);
        GXTexCoord2f32(uu, vv);
      }
      if (maskTex != nullptr) {
        GXTexCoord2f32(s01 - e.maskScroll[0] * p.age, t01 - e.maskScroll[1] * p.age);
      }
    };
    if (e.stripe == 4) {
      conn.push_back({p.seq, {p.pos[0], p.pos[1], p.pos[2]}, sx, k0, k1});
      continue;
    }
    if (e.stripe != 0) {
      // a ribbon through the particle's last places, facing the camera, as wide as the particle; the texture's u
      // runs head to tail; its alpha from the head's to the tail's (stripeA0/A1, the EP02/EP03 floats)
      const size_t np = p.hist.size() / 3;
      if (np < 2) {
        continue;
      }
      // the trail textures are drawn upright (Shooting Star's sparkle trail: tapered streaks, narrow
      // and soft at the top, wide and solid at the bottom, side by side across u), so v runs along the ribbon, the
      // particle's end at v 1, and u across it. Along u, the old reading, the streaks' hard sides lay across the
      // ribbon and the solid middle filled it: hard-edged translucent rectangles (r60_fx9ab). A guess from the
      // texture's shape until a capture agrees; $TTYD_REMAKE_FX_STRIPE_V=0: u along the ribbon, as before
      static const bool stripeV = envF("TTYD_REMAKE_FX_STRIPE_V", 1.0f) != 0.0f;
      partBegin(i);
      auto edge = [&](size_t k, float side[3]) {
        const float* a = &p.hist[(k > 0 ? k - 1 : k) * 3];
        const float* b = &p.hist[(k + 1 < np ? k + 1 : k) * 3];
        float dir[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
        norm3(dir);
        cross3(dir, back, side);
        norm3(side);
      };
      for (size_t k = 0; k + 1 < np; k++) {
        float s0[3], s1[3];
        edge(k, s0);
        edge(k + 1, s1);
        const float* q0 = &p.hist[k * 3];
        const float* q1 = &p.hist[(k + 1) * 3];
        const float f0 = float(k) / float(np - 1), f1 = float(k + 1) / float(np - 1);
        // head alpha to tail alpha along the ribbon (Emitter::stripeA0/A1)
        const float headA = e.stripeA0, tailA = e.stripeA1;
        const u8 al0 = u8(float(k0.a) * (headA + (tailA - headA) * f0));
        const u8 al1 = u8(float(k0.a) * (headA + (tailA - headA) * f1));
        const float* qs[4] = {q0, q1, q1, q0};
        const float* ss[4] = {s0, s1, s1, s0};
        const float sg[4] = {1, 1, -1, -1}, ff[4] = {f0, f1, f1, f0};
        const u8 als[4] = {al0, al1, al1, al0};
        for (int v = 0; v < 4; v++) {
          GXPosition3f32(qs[v][0] + ss[v][0] * sx * sg[v], qs[v][1] + ss[v][1] * sx * sg[v],
                         qs[v][2] + ss[v][2] * sx * sg[v]);
          GXColor4u8(k0.r, k0.g, k0.b, als[v]);
          GXColor4u8(k1.r, k1.g, k1.b, k1.a);
          if (stripeV) {
            texOut(sg[v] > 0 ? 0.0f : 1.0f, 1.0f - ff[v]);
          } else {
            texOut(ff[v], sg[v] > 0 ? 0.0f : 1.0f);
          }
        }
      }
      continue;
    }
    if (mesh != nullptr) {
      // the primitive, its vertex colours over colour 0
      const size_t ni = mesh->idx.size();
      const bool vc = !mesh->clr.empty();
      // a solid primitive on the plain white texture (Shooting Star's bevelled stars, the water drops, the paper
      // confetti) is one flat colour here; the remake's custom shader lights it, so drawn flat it read as a cut-out
      // silhouette (r60_fx7ab). Lit from the eye, both sides: full colour where a face looks at the camera, 45% at
      // the bevels' edges. $TTYD_REMAKE_FX_MESH_SHADE=0: flat, as before
      static const bool shadeOn = envF("TTYD_REMAKE_FX_MESH_SHADE", 1.0f) != 0.0f;
      const bool shade = shadeOn && e.plainTex && mesh->nrm.size() >= mesh->pos.size();
      // a lit emitter's mesh (Emitter::litMesh): its colour lit in linear light, brightened by its gain and shaded by
      // the eye light, then put through the display curve (light gold faces on Shooting Star's stars, darker bevels)
      const bool litPath = shade && e.litMesh;
      // an added see-through volume (Emitter::alphaPrimIn 2, blend 1: the light shafts, cones, glow rings): our soft
      // edge, its alpha eased to 0 over the last stretch before the surface turns edge-on (a smoothstep of |N.V| over
      // 0..kEdgeWidth), so a shaft fades out at its sides as a beam of light does instead of ending in a hard box
      // outline (jin_00's stained-glass shafts), and keeps its full glow inside. kEdgeWidth is ours, by eye: 0.6 with N.V to
      // each vertex's own eye ray (a power curve over the whole face, 11-26's first try, took a third of the shaft's
      // light; kInnerGlow gives it back). $TTYD_REMAKE_FX_EDGE=0:
      // no fade
      static const bool edgeOn = envF("TTYD_REMAKE_FX_EDGE", 1.0f) != 0.0f;
      static const float kEdgeWidth = envF("TTYD_REMAKE_FX_EDGE_WIDTH", 0.6f);
      static const float kInnerGlow = envF("TTYD_REMAKE_FX_EDGE_GLOW", 1.6f);
      const bool edgeFade = edgeOn && e.alphaPrimIn == kAlphaFromRed && e.blendType == 1 &&
                            mesh->nrm.size() >= mesh->pos.size();
      // the eye (the view's inverse): the fade reads each vertex's own way to the eye, since a shaft well off the
      // middle of a perspective view is seen from the side (jin_00's outer shafts, 30 degrees off: their side walls,
      // edge-on to the view's axis, faced the eye and drew a hard bright line)
      float eye[3];
      for (int c = 0; c < 3; c++) {
        eye[c] = -(view[0][c] * view[0][3] + view[1][c] * view[1][3] + view[2][c] * view[2][3]);
      }
      // a normal goes through the mesh's scale inverted (a shaft stretched along one axis keeps its walls' normals
      // square to the walls): drawn with the scale itself, a tall thin shaft's side walls turned toward the eye
      const float isx = sx != 0.0f ? 1.0f / sx : 0.0f, isy = sy != 0.0f ? 1.0f / sy : 0.0f, isz = sz != 0.0f ? 1.0f / sz : 0.0f;
      // the primitive's alpha from its red (Emitter::alphaPrimIn 2, as a texture slot's source 2 reads its red): its
      // own alpha channel was taken, so the shafts' fade along the primitive never reached the draw.
      // $TTYD_REMAKE_FX_PRIM_RED=0: its alpha channel, as before
      static const bool primRedOn = envF("TTYD_REMAKE_FX_PRIM_RED", 1.0f) != 0.0f;
      const int primA = primRedOn && e.alphaPrimIn == kAlphaFromRed ? 0 : 3;
      partBegin(i);
      for (size_t k = 0; k < ni; k++) {
        const size_t v = mesh->idx[k];
        const float* q = &mesh->pos[v * 3];
        const float lx = q[0] * sx, ly = q[1] * sy, lz = q[2] * sz;
        const float wp[3] = {p.pos[0] + ax[0] * lx + ay[0] * ly + az[0] * lz, p.pos[1] + ax[1] * lx + ay[1] * ly + az[1] * lz,
                             p.pos[2] + ax[2] * lx + ay[2] * ly + az[2] * lz};
        GXPosition3f32(wp[0], wp[1], wp[2]);
        float lit = 1.0f;
        if (shade) {
          const float* nn = &mesh->nrm[v * 3];
          float wn[3];
          for (int c = 0; c < 3; c++) {
            wn[c] = ax[c] * nn[0] * isx + ay[c] * nn[1] * isy + az[c] * nn[2] * isz;
          }
          norm3(wn);
          lit = 0.45f + 0.55f * std::fabs(wn[0] * back[0] + wn[1] * back[1] + wn[2] * back[2]);
        }
        float edge = 1.0f;
        if (edgeFade) {
          const float* nn = &mesh->nrm[v * 3];
          float wn[3];
          for (int c = 0; c < 3; c++) {
            wn[c] = ax[c] * nn[0] * isx + ay[c] * nn[1] * isy + az[c] * nn[2] * isz;
          }
          norm3(wn);
          float toEye[3] = {eye[0] - wp[0], eye[1] - wp[1], eye[2] - wp[2]};
          norm3(toEye);
          const float f = std::min(1.0f, std::fabs(wn[0] * toEye[0] + wn[1] * toEye[1] + wn[2] * toEye[2]) / kEdgeWidth);
          // the faces the fade dims gave a share of the shaft's light: the faces seen through it carry that share
          // back (kInnerGlow, ours: jin_00's shafts as bright as before the fade), clamped at full alpha below
          // (in a lit remake room the emitter's own alpha is the most it shows, as the remake draws it: tou_02's
          // floor beams at 0.64, lifted to full by the glow they stood near opaque. $TTYD_REMAKE_FX_OWN_ALPHA=0: the
          // glow there too)
          static const bool ownAlpha = envF("TTYD_REMAKE_FX_OWN_ALPHA", 1.0f) != 0.0f;
          edge = f * f * (3.0f - 2.0f * f) * (ownAlpha && toned ? 1.0f : kInnerGlow);
        }
        if (litPath) {
          float lc[3];
          for (int c = 0; c < 3; c++) {
            lc[c] = std::min(1.0f, lin0[c] * e.litGain[c] * lit);
          }
          toDisplay(lc);
          const uint8_t* m = vc ? &mesh->clr[v * 4] : nullptr;
          const float mr = m ? m[0] / 255.0f : 1.0f, mg = m ? m[1] / 255.0f : 1.0f, mb = m ? m[2] / 255.0f : 1.0f;
          const float ma = m ? m[primA] / 255.0f : 1.0f;
          GXColor4u8(u8(std::min(1.0f, lc[0] * mr) * 255.0f), u8(std::min(1.0f, lc[1] * mg) * 255.0f),
                     u8(std::min(1.0f, lc[2] * mb) * 255.0f), u8(float(k0.a) * ma));
        } else if (vc) {
          const uint8_t* m = &mesh->clr[v * 4];
          GXColor4u8(u8(k0.r * m[0] / 255 * lit), u8(k0.g * m[1] / 255 * lit), u8(k0.b * m[2] / 255 * lit),
                     u8(std::min(255.0f, k0.a * m[primA] / 255 * edge)));
        } else {
          GXColor4u8(u8(k0.r * lit), u8(k0.g * lit), u8(k0.b * lit), u8(std::min(255.0f, k0.a * edge)));
        }
        GXColor4u8(k1.r, k1.g, k1.b, k1.a);
        texOut(mesh->uv[v * 2], mesh->uv[v * 2 + 1]);
      }
      continue;
    }
    static const float kCorner[4][2] = {{-1, 1}, {1, 1}, {1, -1}, {-1, -1}};
    static const int pivotBottom = int(envF("TTYD_REMAKE_FX_PIVOT", 2.0f));
    // only the upright world polygons (polygon XY: the sheep, Lecturer_Wall's walls) stand on their bottom edge.
    // 2 is the commonest value of the byte (1467 of 2698 emitters in CMN/MAR/EMY/NPC), on glows, sparkles and point
    // lights that are centred: Condition_*'s icon (0) and its shrinking copy (2, the same texture, its
    // child) must overlap, and lifted, the copy rose half its size off the icon and every status's 146-unit Light
    // glare sat 73 units above its unit (fx #7's pivot census, fx7/piv.py). $TTYD_REMAKE_FX_PIVOT_ALL=1: every shape
    static const bool pivotAll = envOn("TTYD_REMAKE_FX_PIVOT_ALL");
    // the upright Y billboards too, but by their own pivot value: for these 3 is the bottom (the torches' and the
    // bubble fires' Fire, Core and Glow, whose own offset lifts the flame's base off the locator, and the Fire_Under /
    // Fire_Top pairs) and 2 the middle (the las candles' Fire/Core/Glow sit at 0 or -0.2 on the prop's flame locator
    // so the flame's middle is the wick, the heart and flower stacks 2 and 4 apart, the dust, the sparkles). Raised on
    // 2 like the polygons, every candle's flame floated a flame's height over its wick (las_29), and jin_04's dust
    // rose as far again. The status icons (shape 0) stay centred.
    // REMAKE_GAP(11.2): the pivot byte's values are read off these emitters (3 only on flames with a base offset),
    // not from the particle shader's own pivot table.
    // $TTYD_REMAKE_FX_PIVOT_BILLY=0: centred; $TTYD_REMAKE_FX_PIVOT_BILLY_VAL=<n>: the pivot value that lifts them
    // (2: the first try, which lifted the candles)
    static const bool liftBillY = envF("TTYD_REMAKE_FX_PIVOT_BILLY", 1.0f) != 0.0f;
    const int billyBottom = billyBottomPivot();
    float lift = ((e.pivot == pivotBottom && (pivotAll || e.shape == kPolyXY)) ||
                  (liftBillY && e.shape == kBillY && e.pivot == billyBottom))
                     ? 1.0f
                     : 0.0f;
    // over a remake room the pivot is the emitter's own (0xD0 / 0xD4: the candles' Fire 0.4 stands it 0.2 of its
    // height up), and the camera offset moves it toward the eye; the GameCube's rooms keep the byte's lift as before.
    // $TTYD_REMAKE_FX_PIVOT_OWN=0: the byte's lift in remake rooms too
    static const bool ownPivot = envF("TTYD_REMAKE_FX_PIVOT_OWN", 1.0f) != 0.0f;
    const bool own = ownPivot && portRemake3dRoomActive() != 0;
    float pivX = 0.0f, at[3] = {p.pos[0], p.pos[1], p.pos[2]}, ksz = 1.0f;
    if (own) {
      lift = e.pivotXY[1];
      pivX = e.pivotXY[0];
      if (e.pivot != 2 && e.camOffset != 0.0f && eyeOk) {
        float to[3] = {eye[0] - at[0], eye[1] - at[1], eye[2] - at[2]};
        const float dist = std::sqrt(to[0] * to[0] + to[1] * to[1] + to[2] * to[2]);
        if (dist > 1e-3f) {
          const float nd = std::max(dist - e.camOffset * s.scale, 1e-3f);
          for (int c = 0; c < 3; c++) {
            at[c] += to[c] / dist * (dist - nd);
          }
          // (modes 0 and 3 keep the screen size: 0 moves only the depth, which a quad scaled by the distances matches
          // on screen; 1 really comes nearer)
          ksz = e.pivot == 1 ? 1.0f : nd / dist;
        }
      }
    }
    // (diagnosis: once an emitter, an upright flame's quad against its set's place: the particle's rise off the set
    // (the emitter's offset and its motion so far), its half height, and so where its foot and middle stand over the
    // set's place: a flame over a candle's wick should stand on it. $TTYD_REMAKE_FX_LIFT_LOG=0: none)
    if (e.shape == kBillY) {
      static const bool liftLogOff = envF("TTYD_REMAKE_FX_LIFT_LOG", 1.0f) == 0.0f;
      static std::set<std::string> liftLogged;
      if (!liftLogOff && liftLogged.size() < 256 && liftLogged.insert(e.name).second) {
        const float rise = p.pos[1] - s.origin[1];
        FLOG("upright quad %s: %s, %.2f over its set's place (x %.2f z %.2f off), half height %.2f: foot %+.2f, middle "
             "%+.2f",
             e.name.c_str(), lift > 0.0f ? "lifted onto its foot" : "centred", rise, p.pos[0] - s.origin[0],
             p.pos[2] - s.origin[2], std::fabs(ay[1] * sy), rise + std::fabs(ay[1] * sy) * (lift - 1.0f),
             rise + std::fabs(ay[1] * sy) * lift);
      }
    }
    for (int k = 0; k < 4; k++) {
      const float cx = kCorner[k][0], cy = kCorner[k][1];
      const float lx = (cx + pivX) * ksz, ly = (cy + lift) * ksz;
      GXPosition3f32(at[0] + ax[0] * sx * lx + ay[0] * sy * ly, at[1] + ax[1] * sx * lx + ay[1] * sy * ly,
                     at[2] + ax[2] * sx * lx + ay[2] * sy * ly);
      GXColor4u8(k0.r, k0.g, k0.b, k0.a);
      GXColor4u8(k1.r, k1.g, k1.b, k1.a);
      texOut(cx * 0.5f + 0.5f, 0.5f - cy * 0.5f);
    }
  }
  if (partOpen) {
    GXEnd();
  }
  if (e.stripe == 4 && !conn.empty()) {
    // the connection stripe: oldest particle to newest, facing the camera, each point as wide as its particle; a
    // lone particle joins the emitter's place (a guess: Warp's Dust emits one). u runs along it, v across, in the
    // first atlas cell
    std::sort(conn.begin(), conn.end(), [](const ConnPoint& a, const ConnPoint& b) { return a.seq < b.seq; });
    if (conn.size() == 1 && in.parent < 0) {
      ConnPoint o = conn[0];
      for (int c = 0; c < 3; c++) {
        o.pos[c] = s.origin[c] + in.at[c] * s.scale;
      }
      conn.insert(conn.begin(), o);
    }
    const size_t np = conn.size();
    if (np >= 2) {
      const float cw = 1.0f / float(std::max(1, e.div[0])), chh = 1.0f / float(std::max(1, e.div[1]));
      GXBegin(GX_QUADS, GX_VTXFMT7, u16((np - 1) * 4));
      auto side = [&](size_t k, float out[3]) {
        const float* a = conn[k + 1 < np ? k + 1 : k].pos;
        const float* b = conn[k > 0 ? k - 1 : k].pos;
        float dir[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
        norm3(dir);
        cross3(dir, back, out);
        norm3(out);
      };
      for (size_t k = 0; k + 1 < np; k++) {
        float s0[3], s1[3];
        side(k, s0);
        side(k + 1, s1);
        const ConnPoint* q[4] = {&conn[k], &conn[k + 1], &conn[k + 1], &conn[k]};
        const float* ss[4] = {s0, s1, s1, s0};
        const float sg[4] = {1, 1, -1, -1};
        const float f[4] = {float(k) / float(np - 1), float(k + 1) / float(np - 1), float(k + 1) / float(np - 1),
                            float(k) / float(np - 1)};
        for (int v = 0; v < 4; v++) {
          const float w = q[v]->half * sg[v];
          GXPosition3f32(q[v]->pos[0] + ss[v][0] * w, q[v]->pos[1] + ss[v][1] * w, q[v]->pos[2] + ss[v][2] * w);
          GXColor4u8(q[v]->c0.r, q[v]->c0.g, q[v]->c0.b, q[v]->c0.a);
          GXColor4u8(q[v]->c1.r, q[v]->c1.g, q[v]->c1.b, q[v]->c1.a);
          GXTexCoord2f32(f[v] * cw, (sg[v] > 0 ? 0.0f : 1.0f) * chh);
          if (warpOn || tex2On) {
            GXTexCoord2f32(f[v], sg[v] > 0 ? 0.0f : 1.0f);
          }
        }
      }
      GXEnd();
    }
  }
  if (batched) {
    GXEnd();
  }
}

// files kept: the shared ones and the current area's (an area file goes when no set uses it)
void areaChanged(const std::string& area) {
  for (auto it = sFiles.begin(); it != sFiles.end();) {
    const std::string& n = it->first;
    const bool shared = n == "CMN" || n == "MAR" || n == "NPC" || n == "EMY" || n == "sys";
    bool used = false;
    for (const auto& s : sSets) {
      used = used || (it->second && s->file == it->second.get());
    }
    if (!shared && n != area && !used) {
      if (it->second) {
        FLOG("freed %s", n.c_str());
      }
      it = sFiles.erase(it);
    } else {
      ++it;
    }
  }
}

// ------------------------------------------------------------------------ the room's own effects (ambient) ---
// The remake places about a thousand effects in its rooms itself (its room effect files in data/map/<room>/, rfx3d::roomFx:
// las's candles, the pik and gon lightshafts, eki's lamp dust, kpa's chandeliers, dou's leaks, bom's snow, nok's
// butterflies, gor's puddles). Each record no GameCube effect stands for runs here as a set of its own, at its place,
// turn and size, for as long as the room is up. A GameCube field effect whose row draws a set the room places claims
// a record of it instead (roomClaim): the nearest one within $TTYD_REMAKE_FX_ROOMPLACE units, else (ambient on) the
// nearest one left anywhere in the room, and takes over its running set, so nothing draws twice and the GameCube's
// own story (the candles it lights, the snow it starts) keeps that record's life. A record a GameCube effect has
// claimed stays its own for the room, even after the effect ends.
// $TTYD_REMAKE_FX_AMBIENT: 0 off (the game's half), 2 every record (the story holds of portRemakeFxAmbientGate left
// out); $TTYD_REMAKE_FX_AMBIENT_MAX: at most this many ambient sets in a room (default by the remake quality: High
// all, Balanced 128, Light 48, Light also every other record of a set placed four times or more)
struct AmbRec {
  bool claimedOnce = false; // a GameCube effect claimed it: never ambient again in this room
  bool thinned = false;     // left out (the quality's thinning, the cap, or a set that can't be drawn)
};
std::vector<AmbRec> sAmb;
unsigned sAmbGen = 0;
bool sAmbOn = false;
int sAmbWait = 0; // GameCube frames to the next look at the records (their gates)

int ambientMode() {
  static const int m = int(envF("TTYD_REMAKE_FX_AMBIENT", 1.0f));
  return m;
}

int qualityTier() {
#ifdef REMAKE_FX_HAS_TIER
  return rperf::tier();
#else
  return 0;
#endif
}

// the record's turn: the room's yaw (its fit), then the record's own x, y, z (the emitters' order)
// (on a placed object's joint: the joint's turn in the world, which holds the room's and the object's, then the
// record's own; $TTYD_REMAKE_FX_JOINTTURN=0: the room's yaw alone, as before)
M3 recRot(const rfx3d::RoomFx& f) {
  const float k = 3.14159265f / 180.0f;
  const float yaw[3] = {0.0f, f.yaw * k, 0.0f};
  const float own[3] = {f.rot[0] * k, f.rot[1] * k, f.rot[2] * k};
  static const bool jointTurnOff = envF("TTYD_REMAKE_FX_JOINTTURN", 1.0f) == 0.0f;
  if (f.onJoint && !jointTurnOff) {
    M3 j;
    std::copy(f.turn, f.turn + 9, j.begin());
    return m3Mul(j, m3Euler(own));
  }
  return m3Mul(m3Euler(yaw), m3Euler(own));
}

// the live set standing on record `i`, or null
FxSet* recSet(int i) {
  for (auto& s : sSets) {
    if (s->rec == i && !s->stopped) {
      return s.get();
    }
  }
  return nullptr;
}

void ambientStop(FxSet& s) {
  s.stopped = true;
  s.stopTime = s.time;
  s.rec = -1;
}

// a new room's records: the last room's ambient sets end, every record's state starts again
void ambientSync() {
  const unsigned gen = rfx3d::roomFxGen();
  if (gen == sAmbGen) {
    return;
  }
  sAmbGen = gen;
  for (auto& s : sSets) {
    if (s->ambient && !s->stopped) {
      ambientStop(*s);
    }
    s->rec = -1; // (indices into the old list)
  }
  const std::vector<rfx3d::RoomFx>& fx = rfx3d::roomFx();
  sAmb.assign(fx.size(), AmbRec{});
  sAmbWait = 0;
  // the remake look is all or nothing: no quality tier leaves a room's remake effects out, so
  // every record is kept at every tier. $TTYD_REMAKE_FX_THIN=1 brings back the old thinning (Light every other record
  // of a set placed four times or more; Balanced and Light capping the room's ambient sets); FX_AMBIENT_MAX still caps
  static const bool thin = envOn("TTYD_REMAKE_FX_THIN");
  const int tier = thin ? qualityTier() : 0;
  std::map<std::string, int> per, seen;
  for (const rfx3d::RoomFx& f : fx) {
    per[f.set]++;
  }
  static const int capEnv = int(envF("TTYD_REMAKE_FX_AMBIENT_MAX", -1.0f));
  const int cap = capEnv >= 0 ? capEnv : tier >= 2 ? 48 : tier == 1 ? 128 : 1 << 30;
  int kept = 0;
  for (size_t i = 0; i < fx.size(); i++) {
    const int nth = seen[fx[i].set]++;
    if (tier >= 2 && per[fx[i].set] >= 4 && nth % 2 == 1) {
      sAmb[i].thinned = true;
    } else if (kept >= cap) {
      sAmb[i].thinned = true;
    } else {
      kept++;
    }
  }
  if (!fx.empty() && envOn("TTYD_REMAKE_FX_LOG")) {
    FLOG("room effects: %zu records, %d kept at quality tier %d", fx.size(), kept, tier);
  }
}

// the room's record a GameCube field effect of set `set` at x, y, z stands for: the nearest record of the set that no
// other GameCube effect holds, within reach, else (ambient on) the nearest left anywhere in the room; -1 none (the
// effect draws at its own place). $TTYD_REMAKE_FX_ROOMPLACE=0: none ever
int roomClaim(const std::string& set, float x, float y, float z) {
  static const float reach = envF("TTYD_REMAKE_FX_ROOMPLACE", 60.0f);
  ambientSync();
  if (!(reach > 0.0f)) {
    return -1;
  }
  const std::vector<rfx3d::RoomFx>& fx = rfx3d::roomFx();
  int best = -1, nearest = -1;
  float bd = reach * reach, nd = 3.0e38f;
  for (size_t i = 0; i < fx.size(); i++) {
    const rfx3d::RoomFx& f = fx[i];
    if (f.set != set) {
      continue;
    }
    const FxSet* live = recSet(int(i));
    if (live != nullptr && !live->ambient) {
      continue; // (another GameCube effect's)
    }
    const float dx = f.pos[0] - x, dy = f.pos[1] - y, dz = f.pos[2] - z, d = dx * dx + dy * dy + dz * dz;
    if (d < bd) {
      bd = d;
      best = int(i);
    }
    if (d < nd) {
      nd = d;
      nearest = int(i);
    }
  }
  if (best < 0 && sAmbOn && ambientMode() != 0) {
    best = nearest;
  }
  if (best >= 0 && size_t(best) < sAmb.size()) {
    sAmb[size_t(best)].claimedOnce = true;
  }
  return best;
}

// whether the room places set `set` (a GameCube row the room settles: drawn even as a guess)
bool roomHasSet(const std::string& set) {
  for (const rfx3d::RoomFx& f : rfx3d::roomFx()) {
    if (f.set == set) {
      return true;
    }
  }
  return false;
}

// the set's file: the one its name says (Eff_las_... in las), else the room's area's, else CMN's
PtclFile* recFile(const std::string& set, const std::vector<Emitter>** out) {
  std::vector<std::string> names;
  if (set.size() > 8 && set.compare(0, 4, "Eff_") == 0 && set[7] == '_') {
    names.push_back(set.substr(4, 3));
  }
  names.push_back(sArea);
  names.push_back("CMN");
  for (const std::string& n : names) {
    if (n.empty()) {
      continue;
    }
    PtclFile* f = fileFor(n);
    if (f == nullptr) {
      continue;
    }
    auto it = f->sets.find(set);
    if (it != f->sets.end()) {
      *out = &it->second;
      return f;
    }
  }
  return nullptr;
}

// record `i` starts as an ambient set; false: it can't be drawn
bool ambientStart(int i) {
  const rfx3d::RoomFx& f = rfx3d::roomFx()[size_t(i)];
  const std::vector<Emitter>* set = nullptr;
  PtclFile* file = recFile(f.set, &set);
  if (file == nullptr) {
    sayOnce("room effect " + f.name + ": no set " + f.set);
    return false;
  }
  auto s = std::make_unique<FxSet>();
  s->id = sNextId++;
  if (sNextId == 0) {
    sNextId = 1;
  }
  s->anchored = true;
  s->scale = unitScale() * f.scale;
  std::memcpy(s->origin, f.pos, sizeof s->origin);
  s->file = file;
  s->name = f.set;
  s->rec = i;
  s->ambient = true;
  const M3 rot = recRot(f);
  for (const Emitter& e : *set) {
    if (!e.skip.empty()) {
      sayOnce(s->name + "/" + e.name + ": " + e.skip + " emitter not drawn yet");
      continue;
    }
    addInst(*s, e, -1, rot);
  }
  if (s->insts.empty()) {
    return false;
  }
  if (envOn("TTYD_REMAKE_FX_LOG")) {
    FLOG("room effect %s (%s) at %.0f %.0f %.0f x%.2f", f.name.c_str(), f.set.c_str(), f.pos[0], f.pos[1], f.pos[2],
         f.scale);
  }
  sSets.push_back(std::move(s));
  return true;
}

void moveSet(FxSet& s, float x, float y, float z); // (below)

// once a field frame: the records start and stop by their gates (every half second), and a set that both a GameCube
// effect and the room draw is logged
void ambientStep() {
  ambientSync();
  {
    // (a record on a placed object's joint: its set, ambient or a GameCube effect's, stays on the joint as the object
    // is drawn now, rfx3d::RoomFx::onJoint)
    const std::vector<rfx3d::RoomFx>& fx = rfx3d::roomFx();
    for (auto& s : sSets) {
      if (!s->stopped && !s->battle && s->rec >= 0 && size_t(s->rec) < fx.size() && fx[size_t(s->rec)].onJoint) {
        const float* p = fx[size_t(s->rec)].pos;
        moveSet(*s, p[0], p[1] + s->drop, p[2]);
      }
    }
  }
  const bool on = sAmbOn && ambientMode() != 0;
  if (!on) {
    for (auto& s : sSets) {
      if (s->ambient && !s->stopped) {
        ambientStop(*s);
      }
    }
    return;
  }
  const std::vector<rfx3d::RoomFx>& fx = rfx3d::roomFx();
  // (each frame: a record the room no longer shows, a house's inside with Mario out of it, or any while the map is
  // blended black, stops at once rather than at the next half-second gate)
  for (size_t i = 0; i < fx.size() && i < sAmb.size(); i++) {
    if (FxSet* live = recSet(int(i)); live != nullptr && live->ambient && !live->stopped && !rfx3d::roomFxShown(i)) {
      ambientStop(*live);
    }
  }
  if (sAmbWait-- > 0) {
    return;
  }
  sAmbWait = 30;
  for (size_t i = 0; i < fx.size() && i < sAmb.size(); i++) {
    if (sAmb[i].claimedOnce || sAmb[i].thinned) {
      continue;
    }
    const bool want = rfx3d::roomFxShown(i) &&
                      (ambientMode() == 2 || portRemakeFxAmbientGate(fx[i].name.c_str(), fx[i].set.c_str()) != 0);
    FxSet* live = recSet(int(i));
    if (want && live == nullptr) {
      if (!ambientStart(int(i))) {
        sAmb[i].thinned = true;
      }
    } else if (!want && live != nullptr && live->ambient) {
      ambientStop(*live);
    }
  }
  // a GameCube effect drawing, at its own place, a set the room places too (every record already held): said once
  for (const auto& s : sSets) {
    if (!s->battle && !s->stopped && s->rec < 0 && s->model == nullptr && roomHasSet(s->name)) {
      sayOnce("room " + sArea + ": " + s->name + " drawn by a GameCube effect and by the room (no record left)");
    }
  }
}

} // namespace

extern "C" {

// a row's area against the map ("las_29"): -1 no match; 0 any area; 2 the area prefix ("las": the map's first three
// letters before an underscore, so "tou" for tou2_01 as before); 4 the room itself (a row naming "las_29"); 6 a scene
// of it (a row naming "muj_20@prologue": the room and the entrance it was entered by, which the game side passes as
// "room@entrance"; above a room row even with its field/battle point)
static int areaScore(const char* rowArea, const char* room) {
  if (rowArea[0] == '\0') {
    return 0;
  }
  const char* at = std::strchr(room, '@');
  const size_t roomLen = at != nullptr ? (size_t)(at - room) : std::strlen(room);
  if (std::strchr(rowArea, '@') != nullptr) {
    return std::strcmp(rowArea, room) == 0 ? 6 : -1;
  }
  if (std::strchr(rowArea, '_') != nullptr) {
    return std::strlen(rowArea) == roomLen && std::strncmp(rowArea, room, roomLen) == 0 ? 4 : -1;
  }
  char prefix[4];
  int i = 0;
  for (; i < 3 && room[i] != '\0' && room[i] != '_' && room[i] != '@'; i++) {
    prefix[i] = room[i];
  }
  prefix[i] = '\0';
  return std::strcmp(rowArea, prefix) == 0 ? 2 : -1;
}

// a matching row's rank: exact type before -1, then room, then area, then field/battle
static int rowScore(int rowType, int rowWhere, int areaPts) {
  return (rowType != -1 ? 8 : 0) + areaPts + (rowWhere != FX_ANY ? 1 : 0);
}

} // extern "C"

namespace {
// (the aimed sets' table, by portRemakeFxTurn below)
float setLead(const std::string& name);
int setAxis(const std::string& name);
} // namespace

extern "C" {

int portRemakeFxSpawn(const char* func, int type, int inBattle, const char* area, float x, float y, float z,
                      float scale, const void* effect) {
  // the most specific rows: exact type before -1, then room, then area, then field/battle
  if (area == nullptr) {
    area = "";
  }
  if (swapOff(func, type)) {
    return 0; // (a model swap's env revert: the GameCube look, no rows)
  }
  int best = -1;
  for (const Row& r : kRows) {
    if (std::strcmp(r.entry, func) != 0 || (r.type != -1 && r.type != type)) {
      continue;
    }
    if ((r.where == FX_FIELD && inBattle) || (r.where == FX_BATTLE && !inBattle)) {
      continue;
    }
    const int ap = areaScore(r.area, area);
    if (ap < 0) {
      continue;
    }
    best = std::max(best, rowScore(r.type, r.where, ap));
  }
  const bool census = censusLevel() > 0;
  censusTable();
  if (best < 0) {
    if (census) {
      censusSay(func, type, area, "GC", "(no row)");
    }
    return 0;
  }
  // effects whose GameCube draw shows a number or a picture their remake rows don't (FP damage's flower, the N64
  // heart; Mystery's roulette, naniga: the reel of item pictures and the item it lands on, which its set's
  // particles don't show; the LEVEL UP! word, which the remake draws as UI beside its set's lines:
  // hidden with the row, a level-up showed only the lines): the GameCube effect keeps drawing beside the set
  struct Keep {
    const char* entry;
    int type;
  };
  static const Keep kKeepGc[] = {{"effDamageStarEntry", 1},
                                 {"effRecoverHeartN64Entry", -1},
                                 {"effNanigaEntry", -1},
                                 {"effLevelupEntry", -1}};
  bool keepGc = false;
  for (const Keep& k : kKeepGc) {
    keepGc = keepGc || (std::strcmp(k.entry, func) == 0 && (k.type == -1 || k.type == type));
  }
  static const bool scriptRows = envF("TTYD_REMAKE_FX_SCRIPT", 1.0f) != 0.0f;
  static const bool guesses = envOn("TTYD_REMAKE_FX_GUESS"), log = envOn("TTYD_REMAKE_FX_LOG"),
                    hidePartial = envOn("TTYD_REMAKE_FX_HIDE_PARTIAL");
  const size_t before = sSets.size();
  int drawn = 0;
  const FxSet* rekeyed = nullptr; // a stage set this effect took over (it stays)
  bool partial = envOn("TTYD_REMAKE_FX_BOTH") || keepGc;
  std::string cz = keepGc ? "(GameCube kept for its number/picture) " : ""; // (the census line's detail)
  for (const Row& row : kRows) {
    if (std::strcmp(row.entry, func) != 0 || (row.type != -1 && row.type != type)) {
      continue;
    }
    const int ap = areaScore(row.area, area);
    if ((row.where == FX_FIELD && inBattle) || (row.where == FX_BATTLE && !inBattle) || ap < 0) {
      continue;
    }
    const Row r = named(row); // (its keys the player's names; the log lines below name the row by its keys)
    if (rowScore(r.type, r.where, ap) != best) {
      continue;
    }
    // (a guess the room settles: it places the row's set itself, as bom's snow and hei's butterflies)
    const bool settled = !inBattle && r.kind == kRowSet && roomHasSet(r.set);
    const bool guessLike = r.how == FX_GUESS || r.how == FX_UNREACH || r.how == FX_PORTONLY;
    if (r.kind == kRowNone || (guessLike && !guesses && !settled) ||
        (r.how == FX_SCRIPT && !scriptRows && !settled)) {
      partial = true;
      if (census) {
        cz += r.kind == kRowNone ? std::string("(none row) ") : std::string(r.set) + " (guess/unreachable, off) ";
      }
      continue;
    }
    if (r.kind == kRowHide) {
      // nothing to draw, and the GameCube effect hidden (counted as drawn: spawn answers 1 unless another row keeps it)
      if (log) {
        FLOG("%s type %d -> hidden (no remake set)", func, type);
      }
      drawn++;
      cz += "(hide row) ";
      continue;
    }
    if (r.kind == kRowBackdrop) {
      // the item-get backdrop (mobj/common/Mobj_SubspaceBG, a 120 x 40 cyclorama: floor, curve, back wall): drawn
      // in its camera's space over the whole view at the effect's depth (portRemakeFxDraw), its colour picked by
      // the row's variant (our pick by use: the lecture's, a chapter's end, an important item's): the colour
      // pattern's Main_Albedo_<variant>
      void* m = rfx3d::fxModel(r.file, r.set);
      if (m == nullptr) {
        sayOnce(std::string(r.file) + ": no model " + r.set + " (the GameCube effect stays)");
        partial = true;
        cz += std::string("no model ") + r.set + " ";
        continue;
      }
      auto s = std::make_unique<FxSet>();
      s->id = sNextId++;
      if (sNextId == 0) {
        sNextId = 1;
      }
      s->effect = effect;
      s->battle = inBattle != 0;
      s->prop = true;
      s->backdrop = true;
      s->origin[0] = x;
      s->origin[1] = y;
      s->origin[2] = z;
      s->name = std::string(r.file) + "#" + r.set;
      s->model = m;
      s->stem = ""; // (its rest pose: its C1..C3 are empty)
      s->variant = "_";
      for (const char* c = r.anim; *c != '\0'; c++) {
        s->variant += char(*c >= 'A' && *c <= 'Z' ? *c - 'A' + 'a' : *c);
      }
      if (log) {
        FLOG("%s type %d -> backdrop %s %s at %.0f %.0f %.0f", func, type, row.set, row.anim, x, y, z);
      }
      sSets.push_back(std::move(s));
      drawn++;
      cz += std::string("backdrop ") + r.set + " ";
      continue;
    }
    if (r.kind == kRowProp) {
      // a remake model the effect stands for (the Crystal Star: its item model, one star per visibility
      // animation), sized to the GameCube's own model: its height fitted to the GameCube mesh's (17.3 units at
      // the effect's scale 1, eff_starstone.c's diamond tables), its middle on the GameCube mesh's middle
      void* m = rfx3d::fxModel(r.file, r.set);
      float lo = 0.0f, hi = 0.0f;
      if (m == nullptr || !rfx3d::fxModelYRange(m, &lo, &hi) || hi - lo <= 0.0f ||
          rfx3d::fxAnimFrames(m, r.anim) < 0.0f) {
        sayOnce(std::string(r.file) + ": no model " + r.set + " / " + r.anim + " (the GameCube effect stays)");
        partial = true;
        cz += std::string("no model ") + r.set + " ";
        continue;
      }
      auto s = std::make_unique<FxSet>();
      s->id = sNextId++;
      if (sNextId == 0) {
        sNextId = 1;
      }
      s->effect = effect;
      s->battle = inBattle != 0;
      s->prop = true;
      const PropFit fit = propFit(func, type);
      const float k = scale > 0.0f ? scale : 1.0f;
      if (fit.remakeUnit) {
        // (the remake's own size: one remake unit is unitScale GameCube units, as its sets are drawn)
        s->scale = unitScale() * modelScale() * k;
        s->drop = fit.base * s->scale;
      } else {
        s->scale = fit.height * k / (hi - lo);
        s->drop = (lo + hi) * 0.5f * s->scale - fit.middle * k;
      }
      s->once = fit.once;
      s->origin[0] = x;
      s->origin[1] = y - s->drop;
      s->origin[2] = z;
      s->name = std::string(r.file) + "#" + r.set;
      s->model = m;
      s->stem = r.anim;
      if (log) {
        FLOG("%s type %d -> prop %s %s at %.0f %.0f %.0f", func, type, row.set, row.anim, x, y, z);
      }
      sSets.push_back(std::move(s));
      drawn++;
      cz += std::string("prop ") + r.set + " ";
      continue;
    }
    if (r.kind == kRowModel) {
      // CMN.bfres's model, its animations named EffAm_<the model's name after EffAm_CMN_GEN_>
      void* m = rfx3d::fxModel("effect/particle/CMN", r.set);
      const std::string nm = r.set;
      const size_t at = nm.find("_GEN_");
      if (m == nullptr || at == std::string::npos) {
        sayOnce(nm + ": no such effect model (the GameCube effect stays)");
        partial = true;
        cz += "no model " + nm + " ";
        continue;
      }
      auto s = std::make_unique<FxSet>();
      s->id = sNextId++;
      if (sNextId == 0) {
        sNextId = 1;
      }
      s->effect = effect;
      s->battle = inBattle != 0;
      s->origin[0] = x;
      s->origin[1] = y;
      s->origin[2] = z;
      s->scale = unitScale() * modelScale() * (scale > 0.0f ? scale : 1.0f);
      s->name = nm;
      s->model = m;
      s->stem = "EffAm_" + nm.substr(at + 5);
      if (log) {
        FLOG("%s type %d -> model %s at %.0f %.0f %.0f", func, type, row.set, x, y, z);
      }
      sSets.push_back(std::move(s));
      drawn++;
      cz += "model " + nm + " ";
      continue;
    }
    PtclFile* f = fileFor(r.file);
    const std::vector<Emitter>* set = nullptr;
    if (f != nullptr) {
      auto it = f->sets.find(r.set);
      set = it != f->sets.end() ? &it->second : nullptr;
    }
    if (set == nullptr) {
      sayOnce(std::string(r.file) + ": no set " + r.set);
      partial = true;
      cz += std::string("no set ") + r.file + "/" + r.set + " ";
      continue;
    }
    if (census) {
      SetCover c;
      coverOf(*set, c);
      cz += coverText(r.set, c) + " ";
    }
    const bool stage = stageSet(r.set);
    if (stage) {
      // one set for the whole run of GameCube effects: a later one takes the live set over (it ends with the last)
      FxSet* live = nullptr;
      for (auto& o : sSets) {
        if (live == nullptr && o->name == r.set && !o->stopped && o->battle == (inBattle != 0)) {
          live = o.get();
        }
      }
      if (live != nullptr) {
        live->effect = effect;
        rekeyed = live;
        drawn++;
        cz += std::string("(joins the live ") + r.set + ") ";
        continue;
      }
    }
    const bool burst = !stage && burstSet(func, type);
    if (burst) {
      // a piece of a burst whose set hasn't ticked yet: it joins that set (moved to the pieces' mean)
      FxSet* live = nullptr;
      for (auto& o : sSets) {
        if (live == nullptr && o->name == r.set && o->pieces > 0 && o->time == 0.0f && !o->stopped &&
            o->battle == (inBattle != 0)) {
          live = o.get();
        }
      }
      if (live != nullptr) {
        const float k = 1.0f / float(live->pieces + 1);
        const float at[3] = {x, y - live->drop, z};
        for (int c = 0; c < 3; c++) {
          live->origin[c] += (at[c] - live->origin[c]) * k; // (no particles yet: nothing else moves)
        }
        live->pieces++;
        live->effect = effect;
        partial = partial || live->gcToo;
        rekeyed = live;
        drawn++;
        cz += std::string("(a piece of the live ") + r.set + ") ";
        continue;
      }
    }
    // the room places this set itself: the effect stands for one of its records (roomClaim), and takes over the
    // record's running ambient set when it has one
    const int recI = !stage && !burst && !inBattle ? roomClaim(r.set, x, y, z) : -1;
    const rfx3d::RoomFx* placed = recI >= 0 ? &rfx3d::roomFx()[size_t(recI)] : nullptr;
    if (recI < 0 && !stage && !burst && !inBattle && sAmbOn && ambientMode() != 0 &&
        envF("TTYD_REMAKE_FX_ROOMPLACE", 60.0f) > 0.0f && roomHasSet(r.set)) {
      // every record of the set already has its GameCube effect: the room's own count is the remake's, so this one
      // draws nothing (its GameCube draw goes too)
      drawn++;
      cz += std::string("(the room's own ") + r.set + " records) ";
      if (log) {
        FLOG("%s type %d -> %s: the room's records are all held, not drawn", func, type, r.set);
      }
      continue;
    }
    if (FxSet* amb = recI >= 0 ? recSet(recI) : nullptr; amb != nullptr && amb->ambient) {
      amb->effect = effect;
      amb->ambient = false;
      rekeyed = amb;
      drawn++;
      cz += std::string("(the room's running ") + r.set + ") ";
      if (log) {
        FLOG("%s type %d -> %s: the room's %s, already burning", func, type, r.set, placed->name.c_str());
      }
      continue;
    }
    // a field effect with no place of its own (spawned at the world's origin: the snowfall, a volume the GameCube
    // keeps round the camera) and no record of the remake's room to stand on: on the GameCube room (Remake rooms
    // off, or a room the remake hasn't) the remake's set would burn at 0,0,0, out of sight, while the GameCube's
    // weather was hidden: bom_01 had no snow at all. The GameCube effect stays; the remake's set draws only where
    // its room places it. $TTYD_REMAKE_FX_NOPLACE=0: as before
    static const bool noPlaceGc = envF("TTYD_REMAKE_FX_NOPLACE", 1.0f) != 0.0f;
    if (noPlaceGc && placed == nullptr && !stage && !burst && !inBattle && x == 0.0f && y == 0.0f && z == 0.0f) {
      partial = true;
      cz += std::string("(no place and no room record: GameCube) ");
      sayOnce(std::string(func) + " type " + std::to_string(type) + " -> the GameCube's (no place of its own and no " +
              "remake room record for " + row.set + ")");
      continue;
    }
    auto s = std::make_unique<FxSet>();
    s->id = sNextId++;
    if (sNextId == 0) {
      sNextId = 1;
    }
    s->effect = effect;
    s->battle = inBattle != 0;
    s->anchored = stage || burst;
    s->pieces = burst ? 1 : 0;
    s->scale = unitScale() * setScale(r.set) * (scale > 0.0f ? scale : 1.0f);
    if (placed != nullptr) {
      // the remake places this set itself in this room: at its record, its size (las_02's sconce flames at the
      // candlestick's fire locator, x2.4, where the GameCube's sat 7 units under each hi<N> part, up to 31 aside)
      s->scale = unitScale() * placed->scale;
      s->anchored = true; // (the GameCube effect's moves don't carry it off the record)
      s->rec = recI;
    } else if (!stage && topAnchored(func, type)) {
      float top = 0.0f;
      for (const Emitter& e : *set) {
        top = std::max(top, e.trans[1]);
      }
      s->drop = top * s->scale;
    }
    s->origin[0] = stage ? 0.0f : placed != nullptr ? placed->pos[0] : x;
    s->origin[1] = stage ? 0.0f : placed != nullptr ? placed->pos[1] : y - s->drop;
    s->origin[2] = stage ? 0.0f : placed != nullptr ? placed->pos[2] : z;
    s->file = f;
    s->name = r.set;
    int skipped = 0;
    for (const Emitter& e : *set) {
      if (!e.skip.empty()) {
        sayOnce(s->name + "/" + e.name + ": " + e.skip + " emitter not drawn yet");
        skipped++;
        continue;
      }
      skipped += addInst(*s, e, -1, placed != nullptr ? recRot(*placed) : m3Id());
    }
    if (s->insts.empty()) {
      partial = true;
      continue;
    }
    if (const float lead = setLead(s->name); lead != 0.0f && envF("TTYD_REMAKE_FX_TURN", 1.0f) != 0.0f) {
      // an aimed set whose source stands back along its axis: its top emitters moved forward onto the effect's
      // point (the turn then carries them round with the rest)
      const int axis = setAxis(s->name), ax = std::abs(axis) - 1;
      for (Inst& in : s->insts) {
        if (in.parent < 0 && ax >= 0) {
          in.at[ax] += (axis < 0 ? -1.0f : 1.0f) * lead;
        }
      }
    }
    // a set drawn in part (its meshes or stripes left out) keeps the GameCube effect too, unless asked
    if (skipped > 0 && !hidePartial) {
      partial = true;
      s->gcToo = true;
    }
    if (log) {
      FLOG("%s type %d -> %s/%s (%zu emitters) at %.0f %.0f %.0f x%.2f", func, type, r.file, r.set, s->insts.size(),
           x, y, z, scale);
      if (envOn("TTYD_REMAKE_FX_LOG_EMITTERS")) {
        for (const Emitter& e : *set) {
          auto tn = f->texNames.find(e.texId);
          FLOG("  emitter %s: draw %d mesh %llx shape %d blend %d/%d depth %d/%d atest %d colour %d alpha %d in %d/%d "
               "tex %s at %.1f %.1f %.1f scale %.2f %.2f %.2f follow %d",
               e.name.c_str(), e.draw ? 1 : 0, (unsigned long long)e.meshId, e.shape, e.blend ? 1 : 0, e.blendType,
               e.depthTest ? 1 : 0, e.depthWrite ? 1 : 0, e.alphaTest ? 1 : 0, e.colorMode, e.alphaMode, e.alpha0In,
               e.alpha1In, tn != f->texNames.end() ? tn->second.c_str() : "-", e.trans[0], e.trans[1], e.trans[2],
               e.emScale[0], e.emScale[1], e.emScale[2], e.follow);
          FLOG("    once %d start %d duration %d interval %d rate %.2f life %d infinite %d volume %d radius %.1f %.1f %.1f "
               "size %.2f %.2f ec0 %.2f %.2f %.2f %.2f col0 %.2f %.2f %.2f %.2f alpha keys %d/%d skip '%s' rot %.2f %.2f %.2f "
               "rotInit %.2f %.2f %.2f rnd %.2f %.2f %.2f rotType %d",
               e.oneTime ? 1 : 0, e.start, e.duration, e.interval, e.rate, e.life, e.infinite ? 1 : 0, e.volume,
               e.radius[0], e.radius[1], e.radius[2], e.pScale[0], e.pScale[1], e.ec0[0], e.ec0[1], e.ec0[2], e.ec0[3],
               e.col0[0], e.col0[1], e.col0[2], e.col0[3], e.colType[2], e.colType[3], e.skip.c_str(), e.rot[0],
               e.rot[1], e.rot[2], e.rotInit[0], e.rotInit[1], e.rotInit[2], e.rotInitRnd[0], e.rotInitRnd[1],
               e.rotInitRnd[2], e.rotType);
          if (e.lamp.ok) {
            FLOG("    lamp: kind %u flags %u intensity %.2f colour %.2f %.2f %.2f radii %.2f %.2f cones %.1f %.1f "
                 "aim %.1f %.1f %.1f path %u",
                 e.callback, e.lamp.flags, e.lamp.intensity, e.lamp.rgb[0], e.lamp.rgb[1], e.lamp.rgb[2], e.lamp.inner,
                 e.lamp.outer, e.lamp.coneIn, e.lamp.coneOut, e.lamp.aim[0], e.lamp.aim[1], e.lamp.aim[2], e.path);
          }
        }
      }
    }
    sSets.push_back(std::move(s));
    drawn++;
  }
  if (drawn > 0) {
    // an inner entry function's sets for the same effect give way to these
    for (size_t i = 0; i < before; i++) {
      if (sSets[i]->effect == effect && sSets[i].get() != rekeyed) {
        sSets[i]->stopped = true;
        sSets[i]->stopTime = sSets[i]->time;
        sSets[i]->effect = nullptr;
      }
    }
  }
  if (census) {
    const bool hiddenOnly = drawn > 0 && sSets.size() == before && rekeyed == nullptr && !partial;
    censusSay(func, type, area, drawn == 0 ? "GC" : partial ? "PARTIAL" : hiddenOnly ? "HIDDEN" : "FULL", cz);
  }
  return drawn == 0 ? 0 : partial ? 2 : 1;
}

void portRemakeFxAmbient(int on) {
  sAmbOn = on != 0;
}

void portRemakeFxNumber(const void* effect, int number) {
  for (auto& s : sSets) {
    if (s->effect == effect) {
      s->number = number;
    }
  }
}

} // extern "C"

namespace {
// a set's origin to x, y, z: the particles out already go along unless their emitter leaves them where they were made
void moveSet(FxSet& s, float x, float y, float z) {
  const float d[3] = {x - s.origin[0], y - s.drop - s.origin[1], z - s.origin[2]};
  if (d[0] == 0.0f && d[1] == 0.0f && d[2] == 0.0f) {
    return;
  }
  s.origin[0] = x;
  s.origin[1] = y - s.drop;
  s.origin[2] = z;
  for (Inst& in : s.insts) {
    if (in.em->follow == kFollowNone) {
      continue;
    }
    for (Particle& p : in.ps) {
      for (int c = 0; c < 3; c++) {
        p.pos[c] += d[c];
      }
      for (size_t k = 0; k < p.hist.size(); k++) {
        p.hist[k] += d[k % 3];
      }
    }
  }
}
} // namespace

extern "C" {

void portRemakeFxPlace(const void* effect, int nth, float x, float y, float z) {
  int k = 0;
  for (auto& s : sSets) {
    if (s->effect != effect || s->stopped) {
      continue;
    }
    if (k++ != nth) {
      continue;
    }
    moveSet(*s, x, y, z);
    s->pinned = true;
    return;
  }
}

void portRemakeFxMove(const void* effect, float x, float y, float z) {
  for (auto& s : sSets) {
    if (s->effect != effect || s->anchored || s->pinned) {
      continue;
    }
    moveSet(*s, x, y, z);
  }
}

} // extern "C"

namespace {
// fx writer: the way each aimed set blows or points in its own space (1 +x, -1 -x, 2 +y, -2 -y, 3 +z, -3 -z),
// read from the ptcl data (each emitter's velDir turned by its rot, as addInst/emit do, summed; a beam by where its
// line stands). portRemakeFxTurnTo brings this axis onto the GameCube effect's own forward before the effect's frame
// turns it. Sets not listed are taken as authored along the GameCube effect's forward (its frame alone)
struct SetAxis {
  const char* set;
  int axis;
  // where the set's source stands back along its axis, in set units (Grodus's beam: its Head at -8): the set's top
  // emitters are moved forward by this at spawn, so the source sits on the effect's point (setLead)
  float lead = 0.0f;
};
const SetAxis kSetAxis[] = {
    // Hooktail's, Gloomtail's poison and Bonetail's breaths: the mouth (Lct_EF2) emitters stand turned -170 degrees
    // about z, so their velDir -x blows +x in the set (the remake's mouth bone turns them back); the GameCube's
    // breath blows -x at yaw 0
    {"#h81b4fc6dce2910ee", 1},
    {"#he5fd5b22f193c279", 1},
    {"#h544fab80ed87c339", 1}, // (Sparkle and Ice flow +x; its distortion and breath sheets stand 5 degrees off +y)
    {"#hcbb4726ba811940a", 1},
    {"#h6622e134c94768b5", 1},
    {"#h141f64a70323bef2", 1},
    // Gloomtail's Mega Breath: the warheads at -3, the end sparks at -15 and -20, everything flowing -x
    {"#h72da5f0895c38eab", -1},
    // Bowser's (field and battle): every emitter's velDir -x, unturned
    {"#h830f6ec86cba20c5", -1},
    {"#h408ee307158fb72d", -1},
    // Flurrie's gust (field and Gale Force): its smoke emitters flow -x
    {"#h70c2d368f26c3b58", -1},
    {"#h91a5294809cdb97c", -1},
    // the Shadow Sirens' beam: its line and its glow stand at +4.25 x
    {"#hd0858a70bba90706", 1},
    // Grodus's ice beam: its particles and glow flow +x from the Head at -8 (moved onto his staff: lead 8); the
    // blizzard bursts at +2
    {"#h34e03c222cc7d946", 1, 8.0f},
    // the ice breath (eff_ibuki): Sparkle flows +x
    {"#hdadff732b7a09f7e", 1},
    // Mario's run dust: its puffs drift +x
    {"#hab3be7b2ce7daa19", 1},
    // the stage nozzles' fire and blast rise +y (the GameCube nozzle model's axis at no turn)
    {"#hc2833f4264664cdf", 2},
    {"#h829a9811b2c86fba", 2},
};
float setLead(const std::string& name) {
  for (const SetAxis& a : kSetAxis) {
    if (rtNameEq(a.set, name.c_str())) {
      return a.lead;
    }
  }
  return 0.0f;
}
int setAxis(const std::string& name) {
  for (const SetAxis& a : kSetAxis) {
    if (rtNameEq(a.set, name.c_str())) {
      return a.axis;
    }
  }
  return 0;
}
// the turn taking unit axis `from` onto unit axis `to` (codes as kSetAxis). Opposite axes are a mirror along that
// axis, not a half turn, so the side toward the camera stays where it is (as the GameCube mirrors its own draws)
M3 axisAlign(int from, int to) {
  if (from == 0 || to == 0 || from == to) {
    return m3Id();
  }
  const int fa = std::abs(from) - 1, ta = std::abs(to) - 1;
  if (fa == ta) {
    M3 m = m3Id();
    m[size_t(fa * 4)] = -1.0f;
    return m;
  }
  float f[3] = {0, 0, 0}, t[3] = {0, 0, 0};
  f[fa] = from > 0 ? 1.0f : -1.0f;
  t[ta] = to > 0 ? 1.0f : -1.0f;
  // a quarter turn about k = f x t (perpendicular unit axes): R v = k x v + (k . v) k
  const float k[3] = {f[1] * t[2] - f[2] * t[1], f[2] * t[0] - f[0] * t[2], f[0] * t[1] - f[1] * t[0]};
  return {k[0] * k[0],         -k[2] + k[0] * k[1], k[1] + k[0] * k[2], k[2] + k[1] * k[0], k[1] * k[1],
          -k[0] + k[1] * k[2], -k[1] + k[2] * k[0], k[0] + k[2] * k[1], k[2] * k[2]};
}

// one set to stand at turn `want` about its origin (emitters, particles, velocities, trails)
void turnSet(FxSet& s, const M3& want) {
  float diff = 0.0f;
  for (size_t i = 0; i < 9; i++) {
    diff = std::max(diff, std::fabs(want[i] - s.turn[i]));
  }
  if (diff < 1e-5f) {
    return; // (already there: an effect re-aimed every frame mostly holds still)
  }
  // from the turn it stands at to the new one (each turn orthonormal, mirrors too: its inverse is its transpose)
  const M3& t = s.turn;
  const M3 back = {t[0], t[3], t[6], t[1], t[4], t[7], t[2], t[5], t[8]};
  const M3 d = m3Mul(want, back);
  s.turn = want;
  for (Inst& in : s.insts) {
    float v[3];
    in.rot = m3Mul(d, in.rot);
    m3Apply(d, in.at, v);
    std::memcpy(in.at, v, sizeof v);
    for (Particle& p : in.ps) {
      float r[3] = {p.pos[0] - s.origin[0], p.pos[1] - s.origin[1], p.pos[2] - s.origin[2]};
      m3Apply(d, r, v);
      for (int k = 0; k < 3; k++) {
        p.pos[k] = s.origin[k] + v[k];
      }
      m3Apply(d, p.vel, v);
      std::memcpy(p.vel, v, sizeof v);
      for (size_t h = 0; h + 2 < p.hist.size(); h += 3) {
        float hr[3] = {p.hist[h] - s.origin[0], p.hist[h + 1] - s.origin[1], p.hist[h + 2] - s.origin[2]};
        m3Apply(d, hr, v);
        for (int k = 0; k < 3; k++) {
          p.hist[h + size_t(k)] = s.origin[k] + v[k];
        }
      }
    }
  }
}

// the sets a turn applies to: particle sets of this effect, not models, props, a room record's own set (it keeps
// the room's turn) or a stage-wide set (its origin is the stage's, not the effect's)
bool turnable(const FxSet& s, const void* effect) {
  return s.effect == effect && !s.prop && s.model == nullptr && s.rec < 0 && !stageSet(s.name);
}

} // namespace

extern "C" {

void portRemakeFxTurn(const void* effect, float yawDeg, int mirrorZ) {
  // the new turn: a mirror in z (first), then yawDeg about y as PSMTXRotRad 'y' turns (x toward -z)
  const float a = yawDeg * 0.017453292f, c = std::cos(a), sn = std::sin(a);
  const float mz = mirrorZ != 0 ? -1.0f : 1.0f;
  const M3 want = {c, 0.0f, sn * mz, 0.0f, 1.0f, 0.0f, -sn, 0.0f, c * mz};
  for (auto& s : sSets) {
    if (turnable(*s, effect)) {
      turnSet(*s, want);
    }
  }
}

void portRemakeFxTurnTo(const void* effect, const float frame[9], int gcAxis) {
  M3 m;
  for (size_t i = 0; i < 9; i++) {
    m[i] = frame[i];
  }
  for (auto& s : sSets) {
    if (turnable(*s, effect)) {
      turnSet(*s, m3Mul(m, axisAlign(setAxis(s->name), gcAxis)));
    }
  }
}

void portRemakeFxPose(const void* effect, float yawDeg, float alpha, int showModel, int inWorld) {
  for (auto& s : sSets) {
    if (s->effect != effect) {
      continue;
    }
    s->offWorld = inWorld == 0;
    if (s->prop) {
      s->yaw = yawDeg;
      s->alpha = alpha;
      s->propHidden = showModel == 0;
    }
  }
}

void portRemakeFxPropAnim(const void* effect, const char* anim, const char* then, int pin) {
  for (auto& s : sSets) {
    if (s->effect != effect || !s->prop || s->backdrop || s->model == nullptr || anim == nullptr) {
      continue;
    }
    if (rfx3d::fxAnimFrames(s->model, anim) < 0.0f) {
      continue; // (no such animation: the current one goes on)
    }
    s->animSet = true;
    if (s->stem != anim) {
      s->stem = anim;
      s->animStart = s->time;
      s->then = then != nullptr && rfx3d::fxAnimFrames(s->model, then) >= 0.0f ? then : "";
    }
    s->pinned = pin != 0;
  }
}

void portRemakeFxBackdrop(const void* effect, int cam, float alpha) {
  for (auto& s : sSets) {
    // (the effect's other sets too, the Crystal Star's Starstone_Get: in the backdrop's camera they draw over it,
    // where the GameCube's own sparkles drew)
    if (s->effect == effect) {
      s->cam = cam;
      if (s->backdrop) {
        s->alpha = alpha;
      }
    }
  }
}

int portRemakeFxCamOf(unsigned id) {
  for (const auto& s : sSets) {
    if (s->id == id) {
      return s->cam;
    }
  }
  return 4;
}

namespace {
float sProjX = 0.0f, sProjY = 0.0f; // the drawing camera's projection scale (portRemakeFxProj)
bool sTickBattle = false;           // the last tick's scene (the lights give that scene's sets)

// the effects' lamps (Emitter::lamp) this frame, into the room's lamp list (rlamp::effectLamps): an emitter whose
// callback is 1 or 2 makes one point or spot at the emitter's place, 4 or 5 one on each live particle, named
// "emt.<set>.<n>" (n from 1 for the emitter's own, the particle's emission number + 1 for a particle's). Only sets of
// the scene running (a battle's or the field's: the topmost), drawn in the world and shown, and only while the
// emitter still has particles or will emit. Flag bit 0: the radii (and a spot's cones) follow the scale (the set's,
// times the particle's at its age), each at least 1 remake unit; bit 1: the colour times the particle's; bit 2: the
// brightness times the particle's alpha (a particle's) or the set's fade (an emitter's). A spot's beam: local -z
// after its aim (x, then y, then z) through the emitter's turn, or the particle's own.
// REMAKE_GAP(3.1): the aim's order of turns is the likely one, not a settled one; a point's shadow (bit 3, no shipped
// emitter sets it) is not drawn; a set's scale stands for the emitter matrix's axis lengths; at most kMaxFxLamps
// (ours) a frame, the first found. $TTYD_REMAKE_FX_LAMPS=0: no effect lamps
constexpr size_t kMaxFxLamps = 64;
void effectLampsFeed(bool battle) {
  static const bool on = envF("TTYD_REMAKE_FX_LAMPS", 1.0f) != 0.0f;
  std::vector<rlamp::FxLamp> out;
  if (!on) {
    rlamp::effectLamps(out);
    return;
  }
  constexpr float kDeg = 3.14159265f / 180.0f;
  auto beam = [&](const M3& basis, const Emitter::LampAct& l, float dir[3]) {
    const float r[3] = {l.aim[0] * kDeg, l.aim[1] * kDeg, l.aim[2] * kDeg};
    const float z[3] = {0, 0, 1};
    float d[3];
    m3Apply(m3Mul(basis, m3Euler(r)), z, d);
    for (int c = 0; c < 3; c++) {
      dir[c] = -d[c];
    }
  };
  for (const auto& sp : sSets) {
    const FxSet& s = *sp;
    if (s.battle != battle || s.offWorld || (s.rec >= 0 && !rfx3d::roomFxShown(size_t(s.rec)))) {
      continue;
    }
    const float fade = s.stopped && stopFade() > 0.0f ? std::clamp(1.0f - (s.time - s.stopTime) / stopFade(), 0.0f, 1.0f)
                                                      : 1.0f;
    for (size_t ii = 0; ii < s.insts.size() && out.size() < kMaxFxLamps; ii++) {
      const Inst& in = s.insts[ii];
      const Emitter& e = *in.em;
      const uint32_t kind = e.callback;
      if (!e.lamp.ok || (kind != 1 && kind != 2 && kind != 4 && kind != 5)) {
        continue;
      }
      const Emitter::LampAct& l = e.lamp;
      const bool spot = kind == 2 || kind == 5;
      const bool emitting = in.parent < 0 && !s.stopped &&
                            (!e.oneTime || in.time < float(std::max(0, e.start) + std::max(1, e.duration)));
      char nm[160];
      if (kind == 1 || kind == 2) {
        if (in.ps.empty() && !emitting) {
          continue; // (the emitter is done)
        }
        rlamp::FxLamp f;
        std::snprintf(nm, sizeof nm, "emt.%s.1@%u/%zu", s.name.c_str(), s.id, ii);
        f.name = nm;
        f.spot = spot;
        const float* base = s.origin;
        for (int c = 0; c < 3; c++) {
          f.pos[c] = base[c] + in.at[c] * s.scale;
          f.rgb[c] = l.rgb[c];
        }
        const float k = l.flags & 1u ? s.scale : unitScale(); // (bit 0: with the set's scale)
        f.inner = std::max(l.inner * k, unitScale());
        f.outer = std::max(l.outer * k, unitScale());
        f.coneIn = l.coneIn;
        f.coneOut = l.coneOut;
        f.intensity = l.intensity * (l.flags & 4u ? fade * std::clamp(s.alpha, 0.0f, 1.0f) : 1.0f);
        if (spot) {
          beam(in.rot, l, f.dir);
        }
        out.push_back(std::move(f));
        continue;
      }
      for (const Particle& p : in.ps) {
        if (out.size() >= kMaxFxLamps) {
          break;
        }
        const float t = e.infinite ? 0.5f : std::clamp(p.age / p.life, 0.0f, 1.0f);
        rlamp::FxLamp f;
        std::snprintf(nm, sizeof nm, "emt.%s.%u@%u/%zu", s.name.c_str(), p.seq + 1, s.id, ii);
        f.name = nm;
        f.spot = spot;
        std::copy(p.pos, p.pos + 3, f.pos);
        float sk[3];
        keysAt(e.scale, t, sk);
        const float ps = std::fabs(p.scale[0] * sk[0] * p.inhScale); // (the particle's scale, x)
        const float k = l.flags & 1u ? s.scale : unitScale();
        const float g = l.flags & 1u ? ps : 1.0f;
        f.inner = std::max(l.inner * g, 1.0f) * k;
        f.outer = std::max(l.outer * g, 1.0f) * k;
        f.coneIn = l.flags & 1u ? std::min(std::max(l.coneIn * ps, 1.0f), 179.0f) : l.coneIn;
        f.coneOut = l.flags & 1u ? std::min(std::max(l.coneOut * ps, 1.0f), 179.0f) : l.coneOut;
        float c0[3] = {1, 1, 1}, a0[3] = {1, 1, 1};
        if (l.flags & 2u) {
          colourOf(e, p, 0, t, c0);
        }
        for (int c = 0; c < 3; c++) {
          f.rgb[c] = l.rgb[c] * (l.flags & 2u ? c0[c] * e.ec0[c] * e.colorScale : 1.0f);
        }
        if (l.flags & 4u) {
          colourOf(e, p, 2, t, a0);
        }
        f.intensity = l.intensity * (l.flags & 4u ? std::clamp(a0[0] * e.ec0[3] * p.inhAlpha * fade, 0.0f, 1.0f) : 1.0f);
        if (spot) {
          beam(m3Mul(in.rot, m3Euler(p.rot)), l, f.dir);
        }
        out.push_back(std::move(f));
      }
    }
  }
  rlamp::effectLamps(out);
}
}

void portRemakeFxProj(float sx, float sy) {
  sProjX = sx;
  sProjY = sy;
}

void portRemakeFxStop(const void* effect) {
  for (auto& s : sSets) {
    if (s->effect == effect) {
      s->stopped = true;
      s->stopTime = s->time;
      s->effect = nullptr;
    }
  }
}

int portRemakeFxTick(const char* area, int inBattle, unsigned* ids, float* centres, int max) {
  sTickBattle = inBattle != 0;
  if (area != nullptr && sArea != area) {
    sArea = area;
    areaChanged(sArea);
  }
  if (inBattle == 0) {
    ambientStep(); // (the room's own effects: they wait in a battle, as the field's do)
  }
  struct LampsOut { // (the effect lamps of what is left after the step, however the tick ends)
    bool battle;
    ~LampsOut() { effectLampsFeed(battle); }
  } lampsOut{inBattle != 0};
  if (sSets.empty()) {
    return 0;
  }
  const float dt = frameRate();
  int n = 0;
  for (size_t i = 0; i < sSets.size();) {
    FxSet& s = *sSets[i];
    if (s.battle != (inBattle != 0)) {
      i++;
      continue; // the other mode's: waits, as its GameCube effect does
    }
    stepSet(s, dt);
    propStep(s);
    if (setDone(s)) {
      sSets.erase(sSets.begin() + long(i));
      continue;
    }
    if (n < max && !s.offWorld) {
      ids[n] = s.id;
      std::memcpy(centres + n * 3, s.origin, sizeof(float) * 3);
      n++;
    }
    i++;
  }
  return n;
}

void portRemakeFxDraw(unsigned id, float (*view)[4]) {
  for (const auto& s : sSets) {
    if (s->id != id) {
      continue;
    }
    if (s->rec >= 0 && !rfx3d::roomFxShown(size_t(s->rec))) {
      // (a room record a GameCube effect holds, as muj_01's effSunlightN64Entry holds its sunlight record: left out
      // with the room's own while the map is blended black, rfx3d::roomFxShown)
      return;
    }
    // drawn a little nearer the camera than it stands (the anchor class): sets spawned on a unit (a hit, a status,
    // the damage star) sit at its centre, in the plane of its paper sprite, and camera-facing quads tilted out of
    // that plane went behind the sprite: the hammer's Hit_Hanyou showed only as streaks round the Goomba's edges
    // (r60_fx5). The whole set's view space is scaled about the eye so its depth drops by $TTYD_REMAKE_FX_NUDGE
    // GameCube units (15; 0 off) while every vertex keeps its place on the screen (x/z and y/z unchanged); the
    // GameCube's own status stamps stand 10 in front of their unit for the same reason
    float nearView[3][4];
    std::memcpy(nearView, view, sizeof nearView);
    {
      static const float nudge = envF("TTYD_REMAKE_FX_NUDGE", 15.0f);
      const float d = -(view[2][0] * s->origin[0] + view[2][1] * s->origin[1] + view[2][2] * s->origin[2] +
                        view[2][3]);
      if (nudge > 0.0f && d > 2.0f * nudge) {
        const float k = 1.0f - nudge / d;
        for (int i = 0; i < 3; i++) {
          for (int j = 0; j < 4; j++) {
            nearView[i][j] *= k;
          }
        }
      }
    }
    if (s->model != nullptr && s->backdrop) {
      // the backdrop over the whole view, square to the camera (the model's +z to the eye): its back wall's
      // middle (y 20 of 0..40, z -36) at the view's centre at the effect's depth, sized so the wall covers the
      // view's height and width there (5% over). The curve and floor run below the view toward the eye, so no
      // edge shows; what stands nearer (the partner and Mario, on camera 7 for the lecture) draws over it
      const float d0 = -(view[2][0] * s->origin[0] + view[2][1] * s->origin[1] + view[2][2] * s->origin[2] +
                         view[2][3]);
      const float d = d0 > 50.0f ? d0 : 1000.0f;
      const float sx = sProjX > 0.0f ? sProjX : 2.4f, sy = sProjY > 0.0f ? sProjY : 4.5f;
      const float k = std::max(d / sy / 20.0f, d / sx / 60.0f) * 1.05f;
      // model to view: k, then (0, -20k, 36k - d); to world through the view's inverse (rotation R, move t):
      // place = R^T (M - t)
      const float mt[3] = {-view[0][3], -20.0f * k - view[1][3], 36.0f * k - d - view[2][3]};
      float place[3][4];
      for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
          place[i][j] = view[j][i] * k;
        }
        place[i][3] = view[0][i] * mt[0] + view[1][i] * mt[1] + view[2][i] * mt[2];
      }
      const float fade = s->stopped && stopFade() > 0.0f
                             ? std::clamp(1.0f - (s->time - s->stopTime) / stopFade(), 0.0f, 1.0f)
                             : 1.0f;
      const unsigned char tint[4] = {0xFF, 0xFF, 0xFF, u8(std::clamp(fade * s->alpha, 0.0f, 1.0f) * 255.0f)};
      const char* nm[1] = {""};
      const float fr[1] = {0.0f};
      rfx3d::fxModelDraw(s->model, nm, fr, 1, place, view, tint, s->variant.c_str());
    } else if (s->model != nullptr && s->prop) {
      // upright, turned about y by the effect's yaw (PSMTXRotRad 'y', as the GameCube draws its own)
      if (!s->propHidden) {
        const float a = s->yaw * 0.017453292f, c = std::cos(a) * s->scale, sn = std::sin(a) * s->scale;
        float place[3][4] = {{c, 0.0f, sn, s->origin[0]}, {0.0f, s->scale, 0.0f, s->origin[1]},
                             {-sn, 0.0f, c, s->origin[2]}};
        const char* nm[1] = {s->stem.c_str()};
        std::string names[4];
        float frames[4];
        modelAnims(*s, names, frames);
        const float fade = s->stopped && !s->once && stopFade() > 0.0f
                               ? std::clamp(1.0f - (s->time - s->stopTime) / stopFade(), 0.0f, 1.0f)
                               : 1.0f;
        const unsigned char tint[4] = {0xFF, 0xFF, 0xFF, u8(std::clamp(fade * s->alpha, 0.0f, 1.0f) * 255.0f)};
        rfx3d::fxModelDraw(s->model, nm, frames, 1, place, view, tint);
      }
    } else if (s->model != nullptr) {
      // the model faces the camera at the origin (the view's rotation turned back), sized by the unit
      std::string names[4];
      float frames[4];
      const int n = modelAnims(*s, names, frames);
      const char* nm[4];
      for (int k = 0; k < n; k++) {
        nm[k] = names[k].c_str();
      }
      if (n > 1) {
        // (once a number: its digits' animations found, or the star draws its blank face: the digits' names are
        // part keys, "#hc94a8c42c0479d46", which the names only answer from remake_names_pc.c's addParts)
        static std::vector<int> sLogged;
        if (std::find(sLogged.begin(), sLogged.end(), s->number) == sLogged.end() && sLogged.size() < 64) {
          sLogged.push_back(s->number);
          int found = 0;
          for (int k = 1; k < n; k++) {
            found += rfx3d::fxAnimFrames(s->model, nm[k]) >= 0.0f ? 1 : 0;
          }
          std::printf("[remake fx] number %d: %d of %d digit animations found%s\n", s->number, found, n - 1,
                      found == n - 1 ? "" : " (MISSING: the digits draw blank)");
          portLogFlushSoon();
        }
      }
      float place[3][4];
      for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
          place[i][j] = view[j][i] * s->scale;
        }
        place[i][3] = s->origin[i];
      }
      const float fade = s->stopped && stopFade() > 0.0f
                             ? std::clamp(1.0f - (s->time - s->stopTime) / stopFade(), 0.0f, 1.0f)
                             : 1.0f;
      const unsigned char tint[4] = {0xFF, 0xFF, 0xFF, u8(fade * 255.0f)};
      // (the models keep the plain view: they already draw whole in front of their unit, and their lighting reads
      // the view's normals)
      rfx3d::fxModelDraw(s->model, nm, frames, n, place, view, tint);
    }
    GXLoadPosMtxImm(nearView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    // the soft fades (sSlices) with the room light at Full: 3 copies over 24 GameCube units (ours, by eye), each a
    // scale about the eye (its place on the screen kept, its depth pushed back by the step at the set's distance)
    static const bool softOff = std::getenv("TTYD_RMLIGHT_NOSOFT") != nullptr;
    const bool soft = !softOff && portRemakeRoomLight() == 0 && portRemake3dLightWanted() != 0;
    const float setDepth = -(view[2][0] * s->origin[0] + view[2][1] * s->origin[1] + view[2][2] * s->origin[2] +
                             view[2][3]);
    // the emitters by their paths' priority (pathPriority: the deferred ones, then forward before the translucent
    // models, then forward, then after the tone curve), the set's own order within one priority.
    // $TTYD_REMAKE_FX_PATHORDER=0: the set's order alone, as before
    static const bool pathOrder = envF("TTYD_REMAKE_FX_PATHORDER", 1.0f) != 0.0f;
    std::vector<const Inst*> order;
    order.reserve(s->insts.size());
    for (const Inst& in : s->insts) {
      order.push_back(&in);
    }
    if (pathOrder) {
      std::stable_sort(order.begin(), order.end(), [](const Inst* a, const Inst* b) {
        return pathPriority(a->em->path) < pathPriority(b->em->path);
      });
    }
    for (const Inst* inp : order) {
      const Inst& in = *inp;
      const Emitter& e = *in.em;
      static const bool meshSoftOn = envF("TTYD_REMAKE_FX_MESH_SOFT", 1.0f) != 0.0f;
      const bool meshSoft = meshSoftOn && seeThroughMesh(e);
      const bool sliced = soft && setDepth > 60.0f && blended(e) && e.depthTest && !e.distort && !e.warp &&
                          (e.meshId == 0 || meshSoft) && (e.blendType == 0 || e.blendType == 1) &&
                          e.alphaMode != 1 && e.alphaMode != 3;
      if (!sliced) {
        drawHalo(*s, in, view);
        drawInst(*s, in, view, nearView);
        continue;
      }
      // a see-through mesh (a shaft many times a particle's size, its foot a long cut across the floor): more copies
      // over a longer reach, ours by eye on jin_00 ($TTYD_REMAKE_FX_MESH_SOFT=0: drawn once, as before)
      static const float meshReach = envF("TTYD_REMAKE_FX_MESH_REACH", 60.0f);
      const int kSlices = meshSoft ? 5 : 3;
      const float kReach = meshSoft ? meshReach : 24.0f;
      sSlices = kSlices;
      sSliceAdd = e.blendType == 1;
      for (int k = 0; k < kSlices; k++) {
        const float g = 1.0f + kReach * float(k) / float(kSlices) / setDepth;
        float sv[3][4];
        for (int i = 0; i < 3; i++) {
          for (int j = 0; j < 4; j++) {
            sv[i][j] = nearView[i][j] * g;
          }
        }
        GXLoadPosMtxImm(sv, GX_PNMTX0);
        drawInst(*s, in, view, sv);
      }
      sSlices = 1;
      GXLoadPosMtxImm(nearView, GX_PNMTX0);
    }
    return;
  }
}

} // extern "C"

namespace rfx3d {
std::string dumpEmitters() {
  std::string o;
  std::set<std::string> seen;
  char b[512];
  for (const auto& sp : sSets) {
    const FxSet& s = *sp;
    if (s.file == nullptr) {
      continue;
    }
    const auto it = s.file->sets.find(s.name);
    if (it == s.file->sets.end() || !seen.insert(s.file->name + "/" + s.name).second) {
      continue;
    }
    for (const Emitter& e : it->second) {
      std::snprintf(b, sizeof b,
                    "%s{\"file\": \"%s\", \"set\": \"%s\", \"emitter\": \"%s\", \"path\": %u, \"drawn\": %d, "
                    "\"blend_on\": %d, \"blend_target1\": %d, \"blend_preset\": %d, \"depth_test\": %d, \"depth_write\": %d, "
                    "\"color_scale\": %.6g, \"alpha_src0\": %d, \"alpha_src1\": %d, \"offset_mode\": %d, \"offset\": %.6g, \"pivot\": [%.6g, %.6g]}",
                    o.empty() ? "" : ", ", s.file->name.c_str(), s.name.c_str(), e.name.c_str(), e.path,
                    e.draw ? 1 : 0, blended(e) ? 1 : 0, blendsTarget1(e) ? 1 : 0, e.blendType, e.depthTest ? 1 : 0,
                    e.depthWrite ? 1 : 0, e.colorScale, e.alpha0In, e.alpha1In, e.pivot, e.camOffset, e.pivotXY[0], e.pivotXY[1]);
      o += b;
    }
  }
  return o;
}
} // namespace rfx3d
