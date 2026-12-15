// Remake maps, the room's lamps (room_lamps.h): our own reader and light. The lamp file is a BFRES holding scene
// animations, each a list of light animations; the layout below is the public BFRES format (scene and light
// animations, animation curves), confirmed by our own look at the player's files:
//   file: +0x98 the scene array, +0xA0 its dictionary (a dictionary's entry count at +4); offsets are from the file's
//         start, strings a u16 length and the bytes;
//   scene (0x60 bytes): +0x08 its name, +0x28 the light array, +0x30 its dictionary;
//   light (0x58 bytes): +0x04 flags, +0x08 name, +0x10 curves, +0x18 base values, +0x20 user data, +0x30 its kind's
//         name ("point", "spot"), +0x50 the user data count, +0x52 the curve count. Flags bit 2: looping; bits 9..15:
//         which base values are stored, in order (on, place, aim, distance falloff, angle falloff, colour, colour 2);
//   curve (0x30 bytes): +0x00 frames, +0x08 keys, +0x10 flags (frame type, key type, curve kind), +0x12 key count,
//         +0x14 the value it drives (a byte offset into the full value block), +0x18 start, +0x1C end frame, +0x20
//         scale, +0x24 offset;
//   user data (0x40 bytes): +0x00 name, +0x08 values, +0x10 count, +0x14 type (0 int, 1 float, 2 string). The
//         float list "LightParams" holds the lamp's strength, the start and end of its reach and its spot cone.
// What the lamps' x means where something else places them (a bone, a placed object) is our reading of the data:
// those lamps sit at x 0 or 1 with their other place values 0 (bones) or the room's (objects), and their curves drive
// that x up and down as torches flicker, so there it is a dimmer.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "room_lamps.h"
#include "room_set.h"
#include "room_params.h"

#include "remake_3d_stage.h"
#include "remake_tex.h"
#include "port/remake_names.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace fs = std::filesystem;

extern "C" int portRemakeLampCap(void); // (remake_perf.cpp: the lamps lit at once at the room's tier)

#define RLLOG(...) (std::printf("[remake3d] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

namespace rlamp {

namespace {

constexpr uint64_t kLampSuffix = 0x4ee10c4282370a5full; // (the lamp file's suffix, by its key)
constexpr uint64_t kLevelUp = 0x5049dbcfb4193d38ull;    // (the battle's level-up spot file, by its key)
constexpr uint64_t kLvSelect = 0x93c89b30bee368e2ull;   // (the level-up's three select lamps' object, by its key)
const char* const kBonePrefix = "Lct_";                 // (a lamp's bone, and a placed object's lamp, by this word)

// a gain over the lamps' light ($TTYD_RL_LAMP=<x>: tuning; 1 as the remake's)
const float kGain = [] {
  const char* e = std::getenv("TTYD_RL_LAMP");
  return e != nullptr && e[0] >= '0' && e[0] <= '9' ? std::strtof(e, nullptr) : 1.0f;
}();
constexpr int kMaxList = 512; // the lamps one frame takes at most: points first, then spots
// ours: a spot's cone at least this wide (degrees, half angle): GX lights per vertex, and a narrow cone between the
// vertices of a big face lights nothing
constexpr float kMinCone = 12.0f;
constexpr int kMaxGx = 7;           // GX_LIGHT1..7 (GX_LIGHT0 is the sun)
constexpr float kFadeStep = 1.0f / 12.0f; // ours: a lamp eases in or out of the set over 12 frames (0.2 s)
constexpr float kPeakKeep = 0.97f;  // ours: the held rank falls 3% a frame, so a flicker's dips don't drop a lamp
constexpr float kStay = 1.25f;      // ours: a lit lamp keeps its place until another outranks it by a quarter

struct Rd {
  const std::vector<uint8_t>& d;
  bool ok(uint64_t o, size_t n) const { return o + n <= d.size(); }
  uint8_t u8(uint64_t o) const { return ok(o, 1) ? d[o] : 0; }
  uint16_t u16(uint64_t o) const { return ok(o, 2) ? uint16_t(d[o] | d[o + 1] << 8) : 0; }
  uint32_t u32(uint64_t o) const { return ok(o, 4) ? uint32_t(u16(o)) | uint32_t(u16(o + 2)) << 16 : 0; }
  uint64_t u64(uint64_t o) const { return ok(o, 8) ? uint64_t(u32(o)) | uint64_t(u32(o + 4)) << 32 : 0; }
  float f32(uint64_t o) const {
    const uint32_t v = u32(o);
    float f;
    std::memcpy(&f, &v, 4);
    return std::isfinite(f) ? f : 0.0f;
  }
  std::string str(uint64_t o) const {
    if (o == 0 || !ok(o, 2)) {
      return {};
    }
    const uint16_t n = u16(o);
    return ok(o + 2, n) ? std::string(reinterpret_cast<const char*>(d.data() + o + 2), n) : std::string();
  }
  uint32_t dictCount(uint64_t o) const { return o == 0 ? 0 : u32(o + 4); }
};

// the value block a light animates (float slots): 0 on, 1-3 place, 4-6 aim, 7-8 distance, 9-10 angle, 11-13 colour,
// 14-16 colour 2
constexpr int kSlots = 17;
constexpr int kPlace = 1, kAim = 4, kColour = 11;
const int kGroup[7][2] = {{0, 1}, {1, 3}, {4, 3}, {7, 2}, {9, 2}, {11, 3}, {14, 3}};

struct Curve {
  int slot = 0, per = 1;
  float start = 0, end = 0;
  std::vector<float> frames, keys;
  float at(float f, bool loop) const {
    const size_t n = frames.size();
    if (n == 0) {
      return 0.0f;
    }
    if (loop && end > start) {
      f = start + std::fmod(std::fmod(f - start, end - start) + (end - start), end - start);
    }
    size_t i = 0;
    if (f <= frames[0]) {
      f = frames[0];
    } else if (f >= frames[n - 1]) {
      i = n - 1;
      f = frames[n - 1];
    } else {
      while (i + 1 < n && frames[i + 1] <= f) {
        i++;
      }
    }
    const float* c = &keys[i * size_t(per)];
    if (per == 1) {
      return c[0];
    }
    const float span = i + 1 < n ? frames[i + 1] - frames[i] : 0.0f;
    const float t = span > 0.0f ? (f - frames[i]) / span : 0.0f;
    return per == 2 ? c[0] + c[1] * t : c[0] + t * (c[1] + t * (c[2] + t * c[3])); // (Hermite, in power form)
  }
};

// a lamp's parameter list as its kind lays it out (light file: point and spot; a model's bone: pointLight and
// spotLight). Entries the list leaves out keep these
struct Params {
  float intensity = 1.0f, inner = 1.0f, outer = 5.0f; // its strength; the knee and the end of its reach
  float coneIn = 20.0f, coneOut = 80.0f;             // a spot's cone (degrees)
  // REMAKE_GAP(5.3): a casting lamp's shadow (two slots: slot 0 the receiver's y, slot 1 its z; a point's dual
  // paraboloid, a spot's moments) is not drawn: the light pass lights the lamps per pixel but has no lamp shadow
  // maps yet. For when it does: a point's map holds (d + 0.001, (d + 0.001)^2) of its depth over its range, its
  // halves overlapping by 0.02; a spot's depth and its receiver both take 0.01 more on the distance; no hardware or
  // slope bias, each material's own cull. The flag is read for it
  bool shadow = false;    // casts a lamp shadow
  // REMAKE_GAP(3.7): the cookie (one cube map for every cookie lamp, black inside the near cut) is not drawn: it
  // multiplies each lamp per pixel, and our lamps light per vertex (the light pass would need the lamp list and the
  // cube bound); the flag and the near cut are read for it
  bool cookie = false;    // a cookie lamp (points: the cookie by its bone's matrix)
  float cookieNear = 0;   // the cookie's near cut (world units; the file keeps it x10)
  bool probeScale = true; // scaled by the probes' lamp scale
  bool darkFlame = false; // a dark-flame lamp (points): no light while the room's dark flame is on
  // diffuse off: its front colour is zero, so neither its diffuse nor its highlight lights (only the back term,
  // from the unchanged colour)
  bool noDiffuse = false;
  bool shaderFlag = false; // the channel flag (1 or more): doesn't light the characters, lights everything else
  float wrap = 1.0f, specScale = 1.0f; // the wrap weight (1: full wrap) and the lamp's specular scale
  bool back = true;       // has a back (transmission) colour
  float rgb[3] = {1, 1, 1}; // (bones: the list's own colour)
};
// a light file's list: point [0] intensity [1] inner [2] outer [3] shadow [4] cookie lamp [5] cookie near cut (x10)
// [6] probe scale [7] dark flame [8] no diffuse [9] channel flag [10] wrap weight [11] specular scale [12] back (0: has
// a back colour); spot [0] intensity [1..2] cone in/out [3] inner [4] outer [5] shadow [6] no diffuse [7] probe
// scale [8] channel flag [9] wrap weight [10] specular scale [11] back. Spots are never cookie or dark-flame lamps
Params paramsOf(bool spot, const float* v, int n) {
  Params p;
  auto at = [&](int i, float def) { return i < n ? v[i] : def; };
  if (!spot) {
    p.intensity = at(0, p.intensity), p.inner = at(1, p.inner), p.outer = at(2, p.outer);
    p.shadow = at(3, 0) != 0.0f;
    p.cookie = at(4, 0) != 0.0f;
    p.cookieNear = at(5, 0) / 10.0f;
    p.probeScale = at(6, 1) > 0.0f;
    p.darkFlame = at(7, 0) != 0.0f;
    p.noDiffuse = at(8, 0) != 0.0f;
    p.shaderFlag = at(9, 0) >= 1.0f;
    p.wrap = at(10, 1), p.specScale = at(11, 1);
    p.back = at(12, 0) == 0.0f;
  } else {
    p.intensity = at(0, p.intensity), p.coneIn = at(1, p.coneIn), p.coneOut = at(2, p.coneOut);
    p.inner = at(3, p.inner), p.outer = at(4, p.outer);
    p.shadow = at(5, 0) != 0.0f;
    p.noDiffuse = at(6, 0) != 0.0f;
    p.probeScale = at(7, 1) > 0.0f;
    p.shaderFlag = at(8, 0) >= 1.0f;
    p.wrap = at(9, 1), p.specScale = at(10, 1);
    p.back = at(11, 0) == 0.0f;
  }
  return p;
}
// a bone's list: pointLight [0..2] colour [3] intensity [4] inner [5] outer [6] shadow; spotLight [0..2] colour
// [3] intensity [4..5] cone in/out [6] inner [7] outer [8] shadow. The colour takes the intensity
[[maybe_unused]] Params boneParamsOf(bool spot, const float* v, int n) {
  Params p;
  auto at = [&](int i, float def) { return i < n ? v[i] : def; };
  for (int k = 0; k < 3; k++) {
    p.rgb[k] = at(k, 1.0f);
  }
  p.intensity = at(3, 1.0f);
  for (float& c : p.rgb) {
    c *= p.intensity;
  }
  if (!spot) {
    p.inner = at(4, p.inner), p.outer = at(5, p.outer), p.shadow = at(6, 0) != 0.0f;
  } else {
    p.coneIn = at(4, p.coneIn), p.coneOut = at(5, p.coneOut);
    p.inner = at(6, p.inner), p.outer = at(7, p.outer), p.shadow = at(8, 0) != 0.0f;
  }
  return p;
}

struct Lamp {
  std::string name;
  bool spot = false, loop = false;
  float base[kSlots] = {};
  float strength = 1.0f, start = 0.0f, end = 10.0f, cone = 30.0f;
  Params prm;          // its list, as its kind lays it out
  bool fromFile = true; // a light file's (else a bone's: scaled by the probes' lamp scale even without probes)
  bool fx = false;      // an effect's (effectLamps: placed by the effect each frame, not by place)
  std::vector<Curve> curves;
  // placed by a bone, the file's own table or an object (the dimmer is then its x)
  bool byBone = false, byHost = false, byTable = false;
  // a placed object's (objectLamps): on its bone, given in the GameCube's world each frame the object draws
  bool byObj = false;
  std::string obj;
  unsigned objFrame = 0;
  bool objSeen = false; // (objFrame set at least once: never seen, never lit)
  int boneAt = -1; // (the bone it follows, by the bone matrices' index)
  float bone[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
  float hostX = 0.0f;
  float tablePos[3] = {}, tableDir[3] = {0, -1, 0}; // (its table record: the place and a spot's beam, room units)
  // this frame, the GameCube world
  float val[kSlots] = {};
  float pos[3] = {}, dir[3] = {0, -1, 0}, rgb[3] = {}, bright = 0.0f, reach = 1.0f, knee = 1.0f;
  float anim = 1.0f; // (this frame's animated intensity: the parity dump's)
  // the stable choice
  float rank = 0.0f, fade = 0.0f;
  bool chosen = false;
};

std::string sRoom, sRoot;
std::vector<Lamp> sAll;
std::set<std::string> sObjRead; // (the placed objects whose lamp files objectLamps read this room)
// (each model's lamp file as read this room, by its path: a room's many copies of one object (gor_03's lamps and
// crates) read and parsed it once each, 1.7 s of the room's first frame on a PC, 12-05)
std::map<std::string, std::pair<std::vector<Lamp>, std::string>> sObjFiles;
std::function<bool(int, float[12])> sBoneAt; // (bindBones: the room model's bone matrices now)
// the lamp file's own table of placed lamps (its first embedded file): version, count, then 0x60-byte records of a
// name (32 bytes), a kind (1 point, 2 spot), a place (x, y, z, room units) and a spot's azimuth and altitude
// (degrees). REMAKE_GAP(3.1): the fields' byte places are our reading of that order (each 4 bytes, packed after the
// name); a table that doesn't read so is left out and the lamps are placed as before (bindHosts)
struct TableRec {
  std::string name;
  int kind = 1;
  float pos[3] = {}, az = 0.0f, alt = 0.0f;
};
std::vector<TableRec> sTable;
// the lamps placed as the remake places them: by their bones and the file's table (read, or none in the file), the
// others unlit; false (a table that didn't read, or $TTYD_REMAKE_LAMPTABLE=0): as before, by placed objects and
// the file's own place values
bool sTableRead = false;
// a scene just loaded: the lamps take their place in GX's set at once (a scene switch snaps; the remake's smooth
// changes are scenes of their own, a transition authored in the file)
bool sSnap = false;
int sFxCount = 0; // (the effects' lamps in sAll: effectLamps)
uint32_t sMask = 0;
bool sAny = false;
// the level-up spot (a battle's): its offset from where it aims, in the theatre's units, and its colour and strength
bool sLvRead = false, sLvHave = false, sLvNow = false;
float sLvOff[3] = {0, 12, 0}, sLvRgb[3] = {1, 1, 1}, sLvStrength = 3.0f, sLvCone = 20.0f;
// the level-up's select lamps: one object a block, at x -11, 0, 11.5 (y 8, z 0) in the theatre's units,
// each playing the object's light animations C1 (dark), C1_ON_C2, C2 (lit), C2_OFF_C1; a one-shot settles to its end
enum LvScene { kLvC1, kLvOn, kLvC2, kLvOff, kLvScenes };
const char* const kLvSceneName[kLvScenes] = {"C1", "C1_ON_C2", "C2", "C2_OFF_C1"};
constexpr float kLvSelectX[3] = {-11.0f, 0.0f, 11.5f}, kLvSelectY = 8.0f, kLvSelectZ = 0.0f;
bool sLvSelRead = false, sLvSelHave = false, sLvSelNow = false;
std::vector<Lamp> sLvSel[kLvScenes]; // (each scene's lamps)
float sLvSelEnd[kLvScenes] = {};      // (each scene's last frame)
struct LvSelLamp {
  int scene = kLvC1;
  double t0 = 0.0; // (when the scene began, seconds)
};
LvSelLamp sLvSelState[3];
std::deque<unsigned> sChanges; // (frames of the set's changes, the last 10 s)
unsigned sFrame = 0;

bool envOn(const char* k) {
  const char* e = std::getenv(k);
  return e != nullptr && e[0] == '1';
}

// diffuse off and the channel flag as the remake reads them ($TTYD_REMAKE_LAMPDIFFOFF=0, $TTYD_REMAKE_LAMPCHAN=0:
// read but not used, as before)
bool diffOff() {
  static const bool on = [] {
    const char* e = std::getenv("TTYD_REMAKE_LAMPDIFFOFF");
    return e == nullptr || e[0] != '0';
  }();
  return on;
}
bool chanFlag() {
  static const bool on = [] {
    const char* e = std::getenv("TTYD_REMAKE_LAMPCHAN");
    return e == nullptr || e[0] != '0';
  }();
  return on;
}

std::string suffixIn(const fs::path& dir) {
  static std::map<std::string, std::string> found;
  if (const auto it = found.find(dir.string()); it != found.end()) {
    return it->second;
  }
  std::string hit;
  std::error_code ec;
  for (const rtex::Entry& e : rtex::listDir(dir.string())) {
    std::string n = e.name;
    if (n.size() < 5 || n.compare(n.size() - 4, 4, ".zst") != 0) {
      continue;
    }
    n.resize(n.size() - 4);
    const size_t dot = n.find('.');
    if (dot != std::string::npos && rtNameHash(n.c_str() + dot + 1, n.size() - dot - 1) == kLampSuffix) {
      hit = n.substr(dot); // (".<suffix>")
      break;
    }
  }
  found[dir.string()] = hit;
  return hit;
}

// the lights of one scene (`want`: its name; empty: by the rules in room_lamps.h)
void readScenes(const std::vector<uint8_t>& bytes, const std::string& state, std::vector<Lamp>& out,
                std::string& chosen, bool exact = false) {
  const Rd r{bytes};
  if (!r.ok(0, 0xA8) || std::memcmp(bytes.data(), "FRES", 4) != 0) {
    return;
  }
  const uint64_t arr = r.u64(0x98);
  const uint32_t n = std::min<uint32_t>(r.dictCount(r.u64(0xA0)), 256);
  std::vector<std::string> names;
  for (uint32_t i = 0; i < n; i++) {
    const uint64_t s = arr + uint64_t(i) * 0x60;
    names.push_back(r.ok(s, 4) && std::memcmp(bytes.data() + s, "FSCN", 4) == 0 ? r.str(r.u64(s + 8)) : std::string());
  }
  int pick = -1;
  if (exact) {
    for (uint32_t i = 0; i < n && pick < 0; i++) {
      pick = names[i] == state || rtNameEq(state.c_str(), names[i].c_str()) ? int(i) : -1; // (a name or its key)
    }
    if (pick < 0) {
      return;
    }
  }
  if (const char* e = std::getenv("TTYD_REMAKE_LAMPSCENE"); !exact && e != nullptr && e[0] != '\0') {
    for (uint32_t i = 0; i < n && pick < 0; i++) {
      pick = names[i] == e ? int(i) : -1;
    }
    if (pick < 0 && e[0] >= '0' && e[0] <= '9' && std::atoi(e) < int(n)) {
      pick = std::atoi(e);
    }
  }
  if (pick < 0 && !state.empty()) {
    const std::string tail = "_" + state;
    for (uint32_t i = 0; i < n && pick < 0; i++) {
      const std::string& s = names[i];
      pick = s.size() > tail.size() && s.compare(s.size() - tail.size(), tail.size(), tail) == 0 ? int(i) : -1;
    }
  }
  // with no state's scene: the file's first (it plays as the model is made; scripts switch it after).
  // $TTYD_REMAKE_LAMPSCENE0=0: the first whose name doesn't say off, as before
  static const bool first = [] {
    const char* e = std::getenv("TTYD_REMAKE_LAMPSCENE0");
    return e == nullptr || e[0] != '0';
  }();
  if (first && pick < 0 && n > 0 && !names[0].empty()) {
    pick = 0;
  }
  for (uint32_t i = 0; i < n && pick < 0; i++) {
    std::string low = names[i];
    std::transform(low.begin(), low.end(), low.begin(), [](char c) { return char(std::tolower(uint8_t(c))); });
    pick = !names[i].empty() && low.find("off") == std::string::npos ? int(i) : -1;
  }
  if (pick < 0) {
    return;
  }
  chosen = names[size_t(pick)];
  const uint64_t sc = arr + uint64_t(pick) * 0x60;
  const uint64_t la = r.u64(sc + 0x28);
  const uint32_t nl = std::min<uint32_t>(r.dictCount(r.u64(sc + 0x30)), 4096);
  for (uint32_t j = 0; j < nl; j++) {
    const uint64_t L = la + uint64_t(j) * 0x58;
    if (!r.ok(L, 0x58) || std::memcmp(bytes.data() + L, "FLIT", 4) != 0) {
      continue;
    }
    Lamp l;
    const uint16_t fl = r.u16(L + 4);
    l.loop = (fl & 4) != 0;
    l.name = r.str(r.u64(L + 8));
    l.spot = r.str(r.u64(L + 0x30)) == "spot";
    l.base[0] = 1.0f;
    l.base[11] = l.base[12] = l.base[13] = 1.0f;
    uint64_t b = r.u64(L + 0x18);
    for (int g = 0; g < 7; g++) {
      if ((fl & (1u << (9 + g))) == 0) {
        continue;
      }
      for (int q = 0; q < kGroup[g][1]; q++, b += 4) {
        l.base[kGroup[g][0] + q] = g == 0 ? float(r.u32(b)) : r.f32(b);
      }
    }
    // the user data: the lamp's parameter list (paramsOf), and its on switch in this scene (an int, 1 when absent)
    const uint64_t ud = r.u64(L + 0x20);
    bool enabled = true;
    for (uint32_t q = 0; q < r.u16(L + 0x50) && q < 32; q++) {
      const uint64_t U = ud + uint64_t(q) * 0x40;
      const std::string un = r.str(r.u64(U));
      if ((un == "Enable" || un == "Enabled") && r.u32(U + 0x14) == 0 && r.u32(U + 0x10) >= 1) {
        enabled = r.u32(r.u64(U + 8)) != 0;
        continue;
      }
      if (un != "LightParams" || r.u32(U + 0x14) != 1) {
        continue;
      }
      const uint64_t v = r.u64(U + 8);
      const uint32_t cnt = std::min<uint32_t>(r.u32(U + 0x10), 32);
      float vals[32];
      for (uint32_t i = 0; i < cnt; i++) {
        vals[i] = r.f32(v + 4 * i);
      }
      l.prm = paramsOf(l.spot, vals, int(cnt));
      l.strength = std::max(0.0f, l.prm.intensity);
      l.start = std::max(0.0f, l.prm.inner);
      l.end = std::max(l.start + 0.01f, l.prm.outer);
      l.cone = l.spot ? l.prm.coneOut * 0.5f : l.cone; // (half the cone: the list gives the whole angle)
    }
    if (!enabled) {
      continue; // (off in this scene)
    }
    // the curves
    const uint64_t ca = r.u64(L + 0x10);
    for (int q = 0; q < r.u8(L + 0x52); q++) {
      const uint64_t C = ca + uint64_t(q) * 0x30;
      const uint16_t cf = r.u16(C + 0x10), nk = r.u16(C + 0x12);
      const uint32_t tgt = r.u32(C + 0x14);
      const int ft = cf & 3, kt = (cf >> 2) & 3, kind = (cf >> 4) & 7;
      if (nk == 0 || nk > 4096 || (tgt & 3) != 0 || tgt / 4 >= uint32_t(kSlots) || ft == 3 || kt == 3 || kind > 2) {
        continue;
      }
      Curve c;
      c.slot = int(tgt / 4);
      c.per = kind == 0 ? 4 : kind == 1 ? 2 : 1;
      c.start = r.f32(C + 0x18);
      c.end = r.f32(C + 0x1C);
      const float scale = r.f32(C + 0x20), offset = r.f32(C + 0x24);
      const uint64_t fa = r.u64(C), ka = r.u64(C + 8);
      for (uint32_t k = 0; k < nk; k++) {
        c.frames.push_back(ft == 0 ? r.f32(fa + 4 * k) : ft == 1 ? float(int16_t(r.u16(fa + 2 * k))) / 32.0f
                                                                  : float(r.u8(fa + k)));
      }
      for (uint32_t k = 0; k < uint32_t(nk) * uint32_t(c.per); k++) {
        float v = kt == 0 ? r.f32(ka + 4 * k) : kt == 1 ? float(int16_t(r.u16(ka + 2 * k))) : float(int8_t(r.u8(ka + k)));
        v *= scale;
        if (k % uint32_t(c.per) == 0) {
          v += offset;
        }
        c.keys.push_back(v);
      }
      l.curves.push_back(std::move(c));
    }
    std::copy(l.base, l.base + kSlots, l.val);
    out.push_back(std::move(l));
  }
}

// the lamp file's table (sTable): its first embedded file (the file's embedded-file array at +0xB8, each 0x10 bytes:
// the data's offset, its size). 1: one read whole; 0: the file has none; -1: one that doesn't read as we read it
int readTable(const std::vector<uint8_t>& bytes, std::vector<TableRec>& out) {
  out.clear();
  const Rd r{bytes};
  if (!r.ok(0, 0xC8) || std::memcmp(bytes.data(), "FRES", 4) != 0 || r.dictCount(r.u64(0xC0)) == 0) {
    return 0;
  }
  const uint64_t e = r.u64(0xB8);
  const uint64_t at = r.u64(e), size = r.u32(e + 8);
  if (e == 0 || !r.ok(at, size) || size < 8) {
    return -1;
  }
  const uint32_t n = r.u32(at + 4);
  if (n > 4096 || 8 + uint64_t(n) * 0x60 > size) {
    return -1;
  }
  for (uint32_t i = 0; i < n; i++) {
    const uint64_t q = at + 8 + uint64_t(i) * 0x60;
    TableRec t;
    const char* c = reinterpret_cast<const char*>(bytes.data() + q);
    t.name.assign(c, strnlen(c, 32));
    t.kind = int(r.u32(q + 0x20));
    for (int k = 0; k < 3; k++) {
      t.pos[k] = r.f32(q + 0x24 + 4 * k);
    }
    t.az = r.f32(q + 0x30);
    t.alt = r.f32(q + 0x34);
    if (t.name.empty() || (t.kind != 1 && t.kind != 2) || std::fabs(t.alt) > 360.0f || std::fabs(t.az) > 3600.0f) {
      out.clear();
      return -1; // (not the layout we read: left out whole)
    }
    out.push_back(std::move(t));
  }
  return 1;
}

float luma(const float c[3]) { return 0.2126f * c[0] + 0.7152f * c[1] + 0.0722f * c[2]; }
// ours, against the approved stills: a lamp's strength 3 is full light, its brightness grows as the root of it
// a lamp's light in the list: its intensity x its animated intensity x pi, times the probes' lamp scale (scale over
// reference) when it scales with probes and probes are loaded (a bone's own lamp always: over 160 without probes),
// then as our channel shows that much light (rset::shownGx, back to the headroom's units)
float brightOf(float strength, bool probeScale = true, bool boneLamp = false) {
  float e = std::max(strength, 0.0f) * 3.14159265f * kGain;
  if (probeScale && (rprm::probes().ok || boneLamp)) {
    e *= rprm::lampScale();
  }
  return rset::shownGx(e) * rset::headroom();
}

void levelUpRead() {
  if (sLvRead) {
    return;
  }
  sLvRead = true;
  if (sRoot.empty()) {
    sLvRead = false; // (asked again once a load has given the folder)
    return;
  }
  const fs::path dir = fs::path(sRoot) / "mobj" / "battle";
  const std::string suffix = suffixIn(dir);
  std::error_code ec;
  if (suffix.empty()) {
    return;
  }
  for (const rtex::Entry& e : rtex::listDir(dir.string())) {
    const std::string n = e.name;
    const size_t dot = n.find('.');
    if (dot == std::string::npos || rtNameHash(n.c_str(), dot) != kLevelUp || n.find(suffix) != dot) {
      continue;
    }
    std::vector<uint8_t> bytes;
    if (!rtex::readFile((dir / e.name).string(), bytes)) {
      return;
    }
    std::vector<Lamp> ls;
    std::string sc;
    readScenes(bytes, "", ls, sc);
    for (const Lamp& l : ls) {
      if (!l.spot) {
        continue;
      }
      for (int k = 0; k < 3; k++) {
        sLvOff[k] = l.base[kPlace + k] - l.base[kAim + k];
        sLvRgb[k] = l.base[kColour + k];
      }
      sLvStrength = l.strength;
      sLvCone = std::max(l.cone, kMinCone);
      sLvHave = true;
      RLLOG("lamps: level-up spot read (%s)", l.name.c_str());
      return;
    }
  }
}

void levelUpSelectRead() {
  if (sLvSelRead) {
    return;
  }
  if (sRoot.empty()) {
    return; // (asked again once a load has given the folder)
  }
  sLvSelRead = true;
  const fs::path dir = fs::path(sRoot) / "mobj" / "battle";
  const std::string suffix = suffixIn(dir);
  std::error_code ec;
  if (suffix.empty() || envOn("TTYD_REMAKE_LVSELECT_OFF")) {
    return;
  }
  for (const rtex::Entry& e : rtex::listDir(dir.string())) {
    const std::string n = e.name;
    const size_t dot = n.find('.');
    if (dot == std::string::npos || rtNameHash(n.c_str(), dot) != kLvSelect || n.find(suffix) != dot) {
      continue;
    }
    std::vector<uint8_t> bytes;
    if (!rtex::readFile((dir / e.name).string(), bytes)) {
      return;
    }
    int have = 0;
    for (int k = 0; k < kLvScenes; k++) {
      std::string sc;
      readScenes(bytes, kLvSceneName[k], sLvSel[k], sc, true);
      for (const Lamp& l : sLvSel[k]) {
        for (const Curve& c : l.curves) {
          sLvSelEnd[k] = std::max(sLvSelEnd[k], std::max(c.end, c.frames.empty() ? 0.0f : c.frames.back()));
        }
      }
      have += sLvSel[k].empty() ? 0 : 1;
    }
    sLvSelHave = have == kLvScenes;
    RLLOG("lamps: level-up select lamps read (%d of %d scenes)", have, int(kLvScenes));
    return;
  }
}

double nowSeconds() {
  return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

// the select lamps' scenes from the blocks' state: shown, the block picked (-1 none yet)
void levelUpSelectStep(bool shown, int sel) {
  const double now = nowSeconds();
  for (int i = 0; i < 3; i++) {
    LvSelLamp& s = sLvSelState[i];
    if (!shown) {
      s = LvSelLamp{};
      continue;
    }
    const float f = float((now - s.t0) * 60.0);
    if (s.scene == kLvOn && f >= sLvSelEnd[kLvOn]) {
      s.scene = kLvC2, s.t0 = now;
    } else if (s.scene == kLvOff && f >= sLvSelEnd[kLvOff]) {
      s.scene = kLvC1, s.t0 = now;
    }
    const bool on = i == sel;
    if (on && (s.scene == kLvC1 || s.scene == kLvOff)) {
      s.scene = kLvOn, s.t0 = now;
    } else if (!on && (s.scene == kLvC2 || s.scene == kLvOn)) {
      s.scene = kLvOff, s.t0 = now;
    }
  }
}

} // namespace

namespace {
// a room's lamps as one light state reads them (load): kept for the room, so a house's state switches without reading
// and parsing the room's lamp file on the frame Mario walks in (on a phone, entering a building held
// frames); prefetch fills it while the room loads. Cleared with a new room. $TTYD_REMAKE_LAMPCACHE=0: read every time
struct Parsed {
  bool ok = false;
  std::vector<Lamp> all;
  std::vector<TableRec> table;
  int tableRes = -1;
  std::string scene;
};
std::string sCacheRoom;
std::map<std::string, Parsed> sCache; // by state and scene
unsigned sFileReads = 0; // (the lamp file read and parsed: fileReads)
bool sRoomLamps = false;   // (a light state of this room read so far has lamps: anyHeld)
std::string sLampsRoomName;    // (that room)

bool cacheOn() {
  static const bool on = [] {
    const char* e = std::getenv("TTYD_REMAKE_LAMPCACHE");
    return e == nullptr || e[0] != '0';
  }();
  return on;
}

// the room's lamp file read as `state` (and `scene0`) wants it; the cached one when there
const Parsed& parsed(const std::string& root, const std::string& room, const std::string& state,
                     const std::string& scene0) {
  if (sCacheRoom != root + "|" + room) {
    sCacheRoom = root + "|" + room;
    sCache.clear();
    sRoomLamps = false;
    sLampsRoomName = room;
  }
  const std::string key = state + "|" + scene0;
  if (const auto it = sCache.find(key); it != sCache.end() && cacheOn()) {
    return it->second;
  }
  Parsed p;
  sFileReads++;
  const fs::path dir = fs::path(root) / "map" / "field";
  const std::string suffix = suffixIn(dir);
  std::vector<uint8_t> bytes;
  if (!suffix.empty() && rtex::readFile((dir / (room + suffix + ".zst")).string(), bytes)) {
    p.ok = true;
    if (!scene0.empty()) {
      readScenes(bytes, scene0, p.all, p.scene, true); // (the scene the room's script would switch to, by its name)
    }
    if (p.all.empty()) {
      readScenes(bytes, state, p.all, p.scene);
    }
    // the file's own table of lamp places ($TTYD_REMAKE_LAMPTABLE=0: not read, the lamps placed as before)
    static const bool tableOff = [] {
      const char* e = std::getenv("TTYD_REMAKE_LAMPTABLE");
      return e != nullptr && e[0] == '0';
    }();
    p.tableRes = tableOff ? -1 : readTable(bytes, p.table);
    if (p.tableRes < 0) {
      p.table.clear();
    }
  }
  sRoomLamps = sRoomLamps || !p.all.empty();
  return sCache[key] = std::move(p);
}
} // namespace

unsigned fileReads() { return sFileReads; }

void prefetch(const std::string& root, const std::string& room, const std::string& state, const std::string& scene0) {
  if (room.empty() || root.empty() || envOn("TTYD_REMAKE_LAMPSOFF") || !cacheOn()) {
    return;
  }
  (void)parsed(root, room, state, scene0);
}

void load(const std::string& root, const std::string& room, const std::string& state, const std::string& scene0) {
  sAll.clear();
  sObjRead.clear();
  sObjFiles.clear();
  sSnap = true;
  sFxCount = 0; // (the effects hand theirs in again next frame)
  sMask = 0;
  sRoom = room;
  sRoot = root;
  sChanges.clear();
  if (room.empty() || root.empty() || envOn("TTYD_REMAKE_LAMPSOFF")) {
    sAny = false;
    return;
  }
  const Parsed& p = parsed(root, room, state, scene0);
  if (!p.ok) {
    sAny = false;
    return;
  }
  const std::string& scene = p.scene;
  sAll = p.all;
  sTable = p.table;
  const int table = p.tableRes;
  sTableRead = table >= 0;
  int animated = 0;
  for (const Lamp& l : sAll) {
    animated += l.curves.empty() ? 0 : 1;
  }
  sAny = !sAll.empty();
  RLLOG("lamps %s: %zu loaded, %d animated (scene %s), table %s (%zu records)", room.c_str(), sAll.size(), animated,
        scene.c_str(), table > 0 ? "read" : table == 0 ? "none" : "not read", sTable.size());
  if (envOn("TTYD_RL_LAMPLOG")) {
    for (const Lamp& l : sAll) {
      RLLOG("lamp %s: %s rgb %.2f %.2f %.2f strength %.2f reach %.1f..%.1f cone %.1f at %.1f %.1f %.1f aim %.1f %.1f %.1f on %.0f",
            l.name.c_str(), l.spot ? "spot" : "point", l.base[kColour], l.base[kColour + 1], l.base[kColour + 2],
            l.strength, l.start, l.end, l.cone, l.base[kPlace], l.base[kPlace + 1], l.base[kPlace + 2], l.base[kAim],
            l.base[kAim + 1], l.base[kAim + 2], l.base[0]);
    }
  }
}

int bindBones(const std::function<int(const std::string&)>& find, const std::function<bool(int, float[12])>& at) {
  int n = 0;
  sBoneAt = at;
  for (Lamp& l : sAll) {
    float m[12];
    const int b = l.byHost || l.byTable || l.byObj ? -1 : find(kBonePrefix + l.name);
    if (b >= 0 && at(b, m)) {
      std::memcpy(l.bone, m, sizeof(m));
      l.boneAt = b;
      l.byBone = true;
      n++;
    }
  }
  if (n > 0) {
    RLLOG("lamps %s: %d on the room's bones", sRoom.c_str(), n);
  }
  return n;
}

int objectLamps(const std::string& record, const std::string& model, const std::function<int(const std::string&)>& find,
                const std::function<bool(int, float[12])>& at, bool subOff) {
  if (sRoom.empty() || envOn("TTYD_REMAKE_LAMPSOFF") || envOn("TTYD_REMAKE_OBJLAMPSOFF")) {
    return 0;
  }
  if (sObjRead.insert(record).second) {
    // (first seen this room: its model's lamp file, scene 0's light animations (Q32 2.1: the scene-0 animation whose
    // name is the lamp's key); a light with no bone of its name on the model is never created (source A: the table
    // of world places, source B, is the room file's))
    const fs::path mp(model);
    const std::string suffix = suffixIn(mp.parent_path());
    std::vector<Lamp> got;
    std::string scene;
    if (!suffix.empty()) {
      const std::string file = model + suffix + ".zst";
      auto it = sObjFiles.find(file);
      if (it == sObjFiles.end()) {
        std::vector<uint8_t> bytes;
        std::pair<std::vector<Lamp>, std::string> read;
        if (rtex::readFile(file, bytes)) {
          readScenes(bytes, std::string(), read.first, read.second);
        }
        it = sObjFiles.emplace(file, std::move(read)).first;
      }
      got = it->second.first;
      scene = it->second.second;
    }
    int on = 0;
    for (Lamp& l : got) {
      const int b = find(kBonePrefix + l.name);
      if (b < 0) {
        continue;
      }
      l.byObj = true;
      l.obj = record;
      l.boneAt = b;
      l.name = record + "/" + l.name;
      sAll.push_back(std::move(l));
      on++;
    }
    if (!got.empty()) {
      RLLOG("lamps %s: %s's own file, %zu lights (scene %s), %d on its bones", sRoom.c_str(), record.c_str(),
            got.size(), scene.c_str(), on);
    }
    sAny = sAny || on > 0;
  }
  int n = 0;
  for (Lamp& l : sAll) {
    // (sub-multiplier 0: out of the list, as an object not drawn)
    if (l.byObj && l.obj == record && !subOff && at(l.boneAt, l.bone)) {
      l.objFrame = sFrame;
      l.objSeen = true;
      n++;
    }
  }
  return n;
}

namespace {
// a placed record is the lamp's object: its name (past a "Mobj_" the records may carry) is the object's, or the
// object's followed by a number or "_" (its copies); "LampE" is not "LampEGapA"
bool hostIs(const std::string& record, const std::string& object) {
  const size_t from = record.compare(0, 5, "Mobj_") == 0 ? 5 : 0;
  if (record.size() < from + object.size() || record.compare(from, object.size(), object) != 0) {
    return false;
  }
  const size_t next = from + object.size();
  return next == record.size() || record[next] == '_' || (record[next] >= '0' && record[next] <= '9');
}
} // namespace

int bindHosts(const std::vector<Host>& hosts) {
  int n = 0;
  if (sTableRead) {
    // the file's table: a lamp named as a record (and on no bone: the bone lamp wins, its record is never used) sits
    // at the record's place as given, a spot beamed by its azimuth A and altitude E along (-sin A cos E, -sin E,
    // cos A cos E) (altitude 90 straight down). It never moves and never hides with a model. A light with neither
    // a bone nor a record lights nothing. REMAKE_GAP(3.1): a record without a light of its name makes no lamp here
    std::map<std::string, const TableRec*> byName;
    for (const TableRec& t : sTable) {
      byName.emplace(t.name, &t);
    }
    for (Lamp& l : sAll) {
      const auto it = byName.find(l.name);
      if (l.byBone || it == byName.end()) {
        continue;
      }
      const TableRec& t = *it->second;
      const float A = t.az * 3.14159265f / 180.0f, E = t.alt * 3.14159265f / 180.0f;
      std::copy(t.pos, t.pos + 3, l.tablePos);
      l.tableDir[0] = -std::sin(A) * std::cos(E);
      l.tableDir[1] = -std::sin(E);
      l.tableDir[2] = std::cos(A) * std::cos(E);
      l.byTable = true;
      n++;
    }
    int loose = 0;
    for (const Lamp& l : sAll) {
      loose += l.byBone || l.byTable ? 0 : 1;
    }
    RLLOG("lamps %s: %d at the table's places, %d with no bone or record (unlit)", sRoom.c_str(), n, loose);
    return n;
  }
  const std::string mark = std::string("_") + kBonePrefix;
  // the hosts by x, so a group of like lamps (the same object, kind and place values: rsh_04's spotLight_C1..C3)
  // take one host each in their names' order; else three lamps sat on one host, three times as bright
  std::vector<size_t> byX(hosts.size());
  for (size_t i = 0; i < byX.size(); i++) {
    byX[i] = i;
  }
  std::stable_sort(byX.begin(), byX.end(), [&](size_t a, size_t b) { return hosts[a].pos[0] < hosts[b].pos[0]; });
  std::vector<size_t> order(sAll.size());
  for (size_t i = 0; i < order.size(); i++) {
    order[i] = i;
  }
  std::stable_sort(order.begin(), order.end(), [](size_t a, size_t b) { return sAll[a].name < sAll[b].name; });
  std::map<std::string, std::vector<bool>> used; // (group -> hosts taken)
  for (size_t li : order) {
    Lamp& l = sAll[li];
    const size_t at = l.name.find(mark);
    if (at == std::string::npos || at == 0) {
      continue;
    }
    const std::string object = l.name.substr(0, at);
    char key[160];
    std::snprintf(key, sizeof(key), "%s|%d|%.2f|%.2f", object.c_str(), l.spot ? 1 : 0, l.base[kPlace + 1],
                  l.base[kPlace + 2]);
    std::vector<bool>& taken = used[key];
    taken.resize(hosts.size(), false);
    const Host* best = nullptr;
    size_t bestI = 0;
    float bd = 1e30f;
    for (int pass = 0; pass < 2 && best == nullptr; pass++) {
      for (size_t i : byX) {
        const Host& h = hosts[i];
        if (!hostIs(h.record, object) || (pass == 0 && taken[i])) {
          continue;
        }
        const float d = std::fabs(h.pos[1] - l.base[kPlace + 1]) + std::fabs(h.pos[2] - l.base[kPlace + 2]);
        if (d < bd - 1e-3f) {
          bd = d;
          best = &h;
          bestI = i;
        }
      }
    }
    if (best != nullptr) {
      taken[bestI] = true;
      l.byHost = true;
      l.hostX = best->pos[0];
      n++;
    }
  }
  if (n > 0) {
    RLLOG("lamps %s: %d on placed objects", sRoom.c_str(), n);
  } else if (!hosts.empty()) {
    for (const Lamp& l : sAll) {
      const size_t at = l.name.find(mark);
      if (at != std::string::npos && at != 0) {
        RLLOG("lamps %s: no placed object for %s (%zu records, the first %s)", sRoom.c_str(), l.name.c_str(),
              hosts.size(), hosts.front().record.c_str());
        break;
      }
    }
  }
  return n;
}

void place(const Mtx m, float k, float frame, const float (*fixed)[4]) {
  sFrame++;
  static const bool still = envOn("TTYD_REMAKE_LAMPFREEZE");
  // (the old bone aim, down the bone's -y: $TTYD_REMAKE_LAMPAIMY=1)
  static const bool aimY = envOn("TTYD_REMAKE_LAMPAIMY");
  for (Lamp& l : sAll) {
    if (l.fx) {
      continue; // (an effect's: effectLamps placed it)
    }
    std::copy(l.base, l.base + kSlots, l.val);
    if (!still) {
      for (const Curve& c : l.curves) {
        l.val[c.slot] = c.at(frame, l.loop);
      }
    }
    float p[3] = {l.val[kPlace], l.val[kPlace + 1], l.val[kPlace + 2]};
    float aim[3] = {l.val[kAim], l.val[kAim + 1], l.val[kAim + 2]};
    float dim = 1.0f;
    const float (*to)[4] = m;
    if (l.byObj) {
      // (a placed object's lamp on its bone, the GameCube's world: its curve's x the dimmer as a bone lamp's; the
      // object not drawn last frame: hidden with it)
      dim = l.objSeen && l.objFrame + 1 >= sFrame ? std::clamp(p[0], 0.0f, 100.0f) : 0.0f;
      const float* b = l.bone;
      for (int q = 0; q < 3; q++) {
        p[q] = b[q * 4 + 3];
      }
      for (int q = 0; q < 3; q++) {
        aim[q] = p[q] - b[q * 4 + (aimY ? 1 : 2)];
      }
      static const Mtx ident = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}};
      to = ident;
    } else if (l.byBone || l.byHost || l.byTable) {
      // the animated intensity: its curve's x (a light's place values are never its place: its bone or its table
      // record places it; its animation writes only its colour and intensity)
      dim = std::clamp(p[0], 0.0f, 100.0f);
      if (l.byBone) {
        // (its bone now: the room's moving parts carry their lamps. REMAKE_GAP(3.1): a hidden bone doesn't hide its
        // lamp here, our bones have no visibility of their own)
        float bm[12];
        if (l.boneAt >= 0 && sBoneAt && sBoneAt(l.boneAt, bm)) {
          std::memcpy(l.bone, bm, sizeof(bm));
        }
        const float* b = l.bone;
        for (int q = 0; q < 3; q++) {
          p[q] = b[q * 4 + 3];
        }
        // (a spot on a bone beams along its bone's local -z)
        for (int q = 0; q < 3; q++) {
          aim[q] = p[q] - b[q * 4 + (aimY ? 1 : 2)];
        }
      } else if (l.byTable) {
        // (its record's place as given: never moved, never hidden with a model)
        for (int q = 0; q < 3; q++) {
          p[q] = l.tablePos[q];
          aim[q] = p[q] + l.tableDir[q];
        }
        if (fixed != nullptr) {
          to = fixed;
        }
      } else {
        aim[0] += l.hostX - p[0];
        p[0] = l.hostX;
      }
    } else if (sTableRead) {
      dim = 0.0f; // (no bone and no record: lights nothing)
    }
    if (l.val[0] == 0.0f) {
      dim = 0.0f;
    }
    Vec a = {p[0], p[1], p[2]}, w;
    PSMTXMultVec(to, &a, &w);
    Vec t = {aim[0], aim[1], aim[2]}, tw;
    PSMTXMultVec(to, &t, &tw);
    l.pos[0] = w.x, l.pos[1] = w.y, l.pos[2] = w.z;
    // (a check that a bone lamp stands at its bone: the first six of a room, once, the bone's place in the model
    // and where it lands in the world with the room's fit. $TTYD_REMAKE_LAMPBONELOG=0: not logged)
    if (l.byBone) {
      static const bool boneLogOff = [] {
        const char* e = std::getenv("TTYD_REMAKE_LAMPBONELOG");
        return e != nullptr && e[0] == '0';
      }();
      static std::string boneLogRoom;
      static int boneLogged = 0;
      if (boneLogRoom != sRoom) {
        boneLogRoom = sRoom;
        boneLogged = 0;
      }
      if (!boneLogOff && boneLogged < 6) {
        boneLogged++;
        RLLOG("lamp bone %s %s: bone %.2f %.2f %.2f (model) -> %.1f %.1f %.1f (world, x%.1f)", sRoom.c_str(),
              l.name.c_str(), p[0], p[1], p[2], w.x, w.y, w.z, k);
      }
    }
    const float d[3] = {tw.x - w.x, tw.y - w.y, tw.z - w.z};
    const float dl = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (dl > 1e-5f) {
      for (int q = 0; q < 3; q++) {
        l.dir[q] = d[q] / dl;
      }
    }
    l.anim = dim;
    l.bright = brightOf(l.strength * dim, l.prm.probeScale, !l.fromFile);
    if (l.prm.darkFlame && !l.spot && rprm::room().darkFlame) {
      l.bright = 0.0f; // (a dark-flame lamp gives no light while the room's dark flame is on: it recolours instead)
    }
    for (int q = 0; q < 3; q++) {
      l.rgb[q] = std::clamp(l.val[kColour + q], 0.0f, 1.0f); // (its colour curve, each part 0..1)
    }
    // the radii as the lamp list keeps them: the outer 0.02..200 (spots 0.02..1000), the inner 0.01..outer - 0.01
    const float outerR = std::clamp(l.end, 0.02f, l.spot ? 1000.0f : 200.0f);
    const float innerR = std::clamp(l.start, 0.01f, std::max(outerR - 0.01f, 0.01f));
    l.reach = outerR * k;
    l.knee = innerR * k;
  }
}

bool held() {
  static const bool off = [] {
    const char* e = std::getenv("TTYD_REMAKE_LAMPHOLD");
    return e != nullptr && e[0] == '0';
  }();
  return !off;
}
bool any() { return sAny || sLvNow || sLvSelNow || sFxCount > 0; }
bool anyHeld() { return any() || (sRoomLamps && sRoom == sLampsRoomName); }

void effectLamps(const std::vector<FxLamp>& in) {
  std::map<std::string, const FxLamp*> want;
  for (const FxLamp& f : in) {
    want[f.name] = &f;
  }
  auto fill = [](Lamp& l, const FxLamp& f) {
    l.name = f.name;
    l.spot = f.spot;
    std::copy(f.pos, f.pos + 3, l.pos);
    const float dl = std::sqrt(f.dir[0] * f.dir[0] + f.dir[1] * f.dir[1] + f.dir[2] * f.dir[2]);
    for (int q = 0; q < 3; q++) {
      l.dir[q] = dl > 1e-5f ? f.dir[q] / dl : (q == 1 ? -1.0f : 0.0f);
      l.rgb[q] = std::clamp(f.rgb[q], 0.0f, 1.0f);
    }
    l.strength = f.intensity;
    l.bright = brightOf(f.intensity);
    // (the radii as the list keeps them, as place's)
    l.reach = std::clamp(f.outer, 0.02f, f.spot ? 1000.0f : 200.0f);
    l.knee = std::clamp(f.inner, 0.01f, std::max(l.reach - 0.01f, 0.01f));
    l.prm.coneIn = f.coneIn;       // (full: toGx halves it)
    l.cone = f.coneOut * 0.5f;     // (half)
  };
  size_t kept = 0;
  for (size_t i = 0; i < sAll.size();) {
    Lamp& l = sAll[i];
    if (!l.fx) {
      i++;
      continue;
    }
    auto it = want.find(l.name);
    if (it == want.end()) {
      sAll.erase(sAll.begin() + long(i));
      continue;
    }
    fill(l, *it->second); // (its rank and fade kept)
    want.erase(it);
    kept++;
    i++;
  }
  for (const FxLamp& f : in) {
    if (want.count(f.name) != 0) {
      Lamp l;
      l.fx = true;
      fill(l, f);
      sAll.push_back(std::move(l));
      want.erase(f.name);
      kept++;
    }
  }
  sFxCount = int(kept);
}
uint32_t mask() { return sMask; }

namespace {
bool sInPass = false;
bool lampPassOn() {
  static const bool on = [] {
    const char* e = std::getenv("TTYD_REMAKE_LAMPPASS");
    return e == nullptr || e[0] != '0';
  }();
  return on;
}
} // namespace

void passNext(bool on) { sInPass = on && lampPassOn(); }
bool inPass() { return sInPass; }

int passLamps(const Mtx view, float (*out)[16], int max) {
  if (!lampPassOn() || max <= 0) {
    return 0;
  }
  struct Near {
    float d;
    const Lamp* l;
    float v[3];
  };
  std::vector<Near> list;
  for (const Lamp& l : sAll) {
    // (in the list: lit, and with a front light: diffuse off lights only the back term, which the pass has not)
    if (l.bright <= 0.0f || l.strength <= 0.0f || (l.prm.noDiffuse && diffOff())) {
      continue;
    }
    Vec p = {l.pos[0], l.pos[1], l.pos[2]}, pv;
    PSMTXMultVec(view, &p, &pv);
    if (pv.z - l.reach > 0.0f) {
      continue; // (all of its reach behind the eye)
    }
    const float d = std::sqrt(pv.x * pv.x + pv.y * pv.y + pv.z * pv.z) - l.reach;
    list.push_back(Near{d, &l, {pv.x, pv.y, pv.z}});
  }
  // REMAKE_GAP(3.4): the remake takes up to 512 lamps and culls them per screen tile; here the nearest `max`
  std::stable_sort(list.begin(), list.end(), [](const Near& a, const Near& b) { return a.d < b.d; });
  int n = 0;
  for (const Near& e : list) {
    if (n >= max) {
      break;
    }
    const Lamp& l = *e.l;
    float* o = out[n++];
    std::copy(e.v, e.v + 3, o);
    o[3] = 1.0f / std::max(l.knee, 1e-3f); // (1 / the inner radius)
    for (int k = 0; k < 3; k++) {
      o[4 + k] = l.rgb[k] * l.bright;
    }
    // (a cookie lamp's near cut: black nearer than it. REMAKE_GAP(3.7): the cookie's cube itself is not bound in the
    // pass; white stands in for it)
    o[7] = l.prm.cookie && !l.spot ? l.prm.cookieNear * (l.reach / std::max(l.end, 1e-3f)) : 0.0f;
    // the cone's axis toward the lamp (the beam's way turned round), in view space; a point's cone: none
    Vec dw = {-l.dir[0], -l.dir[1], -l.dir[2]}, dv;
    PSMTXMultVecSR(view, &dw, &dv);
    o[8] = dv.x, o[9] = dv.y, o[10] = dv.z;
    const float outerHalf = std::clamp(l.cone, 0.0f, 90.0f) * 3.14159265f / 180.0f;
    const float innerHalf = std::clamp(l.prm.coneIn * 0.5f, 0.0f, std::clamp(l.cone, 0.0f, 90.0f)) * 3.14159265f / 180.0f;
    o[11] = l.spot ? std::cos(outerHalf) : -2.0f;
    o[12] = l.spot ? std::cos(innerHalf) : 2.0f;
    o[13] = l.reach;
    o[14] = std::clamp(l.prm.wrap, 0.0f, 1.0f);
    o[15] = std::max(l.prm.specScale, 0.0f);
  }
  return n;
}

// the level-up's lamps this frame (Mario's spot, the select lamps) for the deferred path's list (dumpLamps): in a
// battle that takes the deferred pass the stage, the blocks and the units are lit per pixel there, so the lamps GX
// loads below must be in its list too, or the level-up's spotlights went dark on everything the pass lights. Places
// in the GameCube's world; reach and radii in the theatre's units (the world / 10), as a room's lamps' in its own
std::vector<DumpLamp> sLvDump;

uint32_t toGx(const Mtx view) {
  sMask = 0;
  sLvDump.clear();
  levelUpRead();
  levelUpSelectRead();
  float mario[3], alpha = 0.0f;
  const bool lvUp = portRemakeLvUpSpot(mario, &alpha) != 0 && alpha > 0.0f && sLvHave;
  sLvNow = lvUp;
  int lvSel = -1;
  const bool lvShown = sLvSelHave && portLvupLampState(&lvSel) != 0;
  levelUpSelectStep(lvShown, lvSel);
  sLvSelNow = lvShown;
  if (sAll.empty() && !lvUp && !lvShown) {
    return 0;
  }
  const int cap = std::clamp(portRemakeLampCap(), 0, kMaxGx);
  int slot = 1;
  const float hd = rset::headroom(); // (the light's headroom: GX takes the colour at 1/hd, the pass gives it back)
  // coneIn, coneOut: half angles (degrees); knee: the inner radius, reach: the outer (GameCube units)
  auto load = [&](const float pos[3], const float dir[3], bool spot, float coneIn, float coneOut, float knee,
                  float reach, const float rgb[3], float b) {
    if (slot > cap) { // (the room's lamp cap, at most GX's 7: the level-up and select lamps count toward it too)
      return;
    }
    GXLightObj lo;
    uint8_t c[3];
    for (int k = 0; k < 3; k++) {
      c[k] = uint8_t(std::clamp(rgb[k] * std::min(b, hd) / hd, 0.0f, 1.0f) * 255.0f + 0.5f); // (hd: rset::headroom)
    }
    GXInitLightColor(&lo, GXColor{c[0], c[1], c[2], 0xFF});
    Vec p = {pos[0], pos[1], pos[2]}, pv;
    PSMTXMultVec(view, &p, &pv);
    GXInitLightPos(&lo, pv.x, pv.y, pv.z);
    Vec dv0 = {dir[0], dir[1], dir[2]}, dv;
    PSMTXMultVecSR(view, &dv0, &dv);
    GXInitLightDir(&lo, dv.x, dv.y, dv.z);
    // the remake's falloff: a windowed inverse square, max(0, 1 / (1 + (d / inner)^2) - S) / (1 - S), S its value at
    // the outer radius (about a half at the inner radius, 0 at the outer). GX's distance terms take the inverse square
    // (k0 1, k2 1 / inner^2); the window to 0 at the outer radius they can't (the pools do)
    (void)reach;
    const float r = 1.0f / std::max(knee, 0.01f);
    const float k2 = r * r;
    const float k0 = b > hd ? hd / b : 1.0f; // (past full: the colour stays, the light's near term carries it)
    if (spot) {
      // the cone: full inside half the inner angle, none past half the outer (GX's angle terms: a straight ramp in
      // cos where the remake's is that ramp squared; both cones at least kMinCone: GX lights per vertex)
      const float outer = std::cos(std::max(coneOut, kMinCone) * 3.14159265f / 180.0f);
      const float inner = std::cos(std::min(std::max(coneIn, 0.0f), std::max(coneOut, kMinCone)) * 3.14159265f / 180.0f);
      const float a1 = 1.0f / std::max(inner - outer, 1e-3f);
      GXInitLightAttn(&lo, -outer * a1, a1, 0.0f, k0, 0.0f, k2);
    } else {
      GXInitLightAttn(&lo, 1.0f, 0.0f, 0.0f, k0, 0.0f, k2);
    }
    const GXLightID id = GXLightID(GX_LIGHT0 << slot);
    GXLoadLightObjImm(&lo, id);
    sMask |= uint32_t(id);
    slot++;
  };
  if (lvUp) {
    const float at[3] = {mario[0] + sLvOff[0] * 10.0f, mario[1] + sLvOff[1] * 10.0f, mario[2] + sLvOff[2] * 10.0f};
    float d[3] = {mario[0] - at[0], mario[1] - at[1], mario[2] - at[2]};
    const float dl = std::max(std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]), 1e-3f);
    for (float& v : d) {
      v /= dl;
    }
    load(at, d, true, sLvCone * 0.6f, sLvCone, dl, dl * 2.0f, sLvRgb, brightOf(sLvStrength) * std::clamp(alpha, 0.0f, 1.0f));
    DumpLamp dl0;
    dl0.name = "lvup_light_mar";
    dl0.spot = true;
    std::copy(at, at + 3, dl0.pos);
    std::copy(d, d + 3, dl0.dir);
    std::copy(sLvRgb, sLvRgb + 3, dl0.rgb);
    dl0.intensity = sLvStrength;
    dl0.anim = std::clamp(alpha, 0.0f, 1.0f);
    dl0.inner = std::clamp(dl / 10.0f, 0.01f, 999.0f);
    dl0.outer = std::clamp(dl * 2.0f / 10.0f, dl0.inner + 0.01f, 1000.0f);
    dl0.coneIn = sLvCone * 0.6f * 2.0f; // (full angles, as dumpLamps gives them)
    dl0.coneOut = sLvCone * 2.0f;
    dl0.linear = std::max(dl0.intensity * dl0.anim, 0.0f) * 3.14159265f * kGain;
    dl0.lit = dl0.linear > 0.0f;
    sLvDump.push_back(dl0);
  }
  int lvLamps = 0;
  if (lvShown) {
    // the select lamps: each object's lamps in its scene at its frame, placed as the objects stand (the theatre's
    // units, the world x 10); the place's x is the lamp's dimmer, as a placed object's lamp's. REMAKE_GAP(3.2): a
    // light-file lamp's place comes from its model's bone of the same name, not yet found here; the file's own place
    // y, z and aim stand in
    const double now = nowSeconds();
    for (int i = 0; i < 3; i++) {
      const LvSelLamp& st = sLvSelState[i];
      const float f = float((now - st.t0) * 60.0);
      for (const Lamp& l0 : sLvSel[st.scene]) {
        float v[kSlots];
        std::copy(l0.base, l0.base + kSlots, v);
        for (const Curve& c : l0.curves) {
          v[c.slot] = c.at(f, false);
        }
        const float dim = v[0] == 0.0f ? 0.0f : std::clamp(v[kPlace], 0.0f, 100.0f);
        const float b = brightOf(l0.strength * dim, l0.prm.probeScale, false);
        if (b <= 0.0f) {
          continue;
        }
        const float at[3] = {kLvSelectX[i] * 10.0f, (kLvSelectY + v[kPlace + 1]) * 10.0f,
                             (kLvSelectZ + v[kPlace + 2]) * 10.0f};
        float d[3] = {(v[kAim] - v[kPlace]) * 10.0f, (v[kAim + 1] - v[kPlace + 1]) * 10.0f,
                      (v[kAim + 2] - v[kPlace + 2]) * 10.0f};
        const float dl = std::max(std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]), 1e-3f);
        for (float& q : d) {
          q /= dl;
        }
        const float rgb[3] = {std::clamp(v[kColour], 0.0f, 1.0f), std::clamp(v[kColour + 1], 0.0f, 1.0f),
                              std::clamp(v[kColour + 2], 0.0f, 1.0f)};
        const float outerR = std::clamp(l0.end, 0.02f, 1000.0f);
        const float innerR = std::clamp(l0.start, 0.01f, std::max(outerR - 0.01f, 0.01f));
        load(at, d, l0.spot, l0.prm.coneIn * 0.5f, l0.cone, innerR * 10.0f, outerR * 10.0f, rgb, b);
        lvLamps++;
        DumpLamp ds;
        ds.name = l0.name;
        ds.spot = l0.spot;
        std::copy(at, at + 3, ds.pos);
        std::copy(d, d + 3, ds.dir);
        std::copy(rgb, rgb + 3, ds.rgb);
        ds.intensity = l0.strength;
        ds.anim = dim; // (the place's x: the lamp's dimmer, as b above)
        ds.scale = l0.prm.probeScale && rprm::probes().ok ? rprm::lampScale() : 1.0f;
        ds.inner = innerR;
        ds.outer = outerR;
        ds.coneIn = l0.prm.coneIn;
        ds.coneOut = l0.spot ? l0.cone * 2.0f : 0.0f;
        ds.wrap = l0.prm.wrap, ds.spec = l0.prm.specScale;
        ds.noDiffuse = l0.prm.noDiffuse, ds.channel = l0.prm.shaderFlag, ds.back = l0.prm.back;
        ds.linear = std::max(ds.intensity * ds.anim, 0.0f) * 3.14159265f * kGain * ds.scale;
        ds.lit = ds.linear > 0.0f;
        sLvDump.push_back(ds);
      }
    }
  }
  // the stable choice, once a frame (the first lit draw's): rank by the light each lamp gives the middle of the view
  static unsigned chosenAt = ~0u;
  if (chosenAt != sFrame) {
    chosenAt = sFrame;
    float mid[3];
    if (portRemakePlayerPos(mid) == 0) {
      // (no player: a point ahead of the eye)
      Mtx inv;
      PSMTXInverse(view, inv);
      Vec ahead = {0.0f, 0.0f, -300.0f}, w;
      PSMTXMultVec(inv, &ahead, &w);
      mid[0] = w.x, mid[1] = w.y, mid[2] = w.z;
    }
    const int want = std::max(0, cap - (lvUp ? 1 : 0) - lvLamps);
    // the frame's lamp list: every point, then every spot, until 512, leaving out lamps at no light. GX then takes
    // the strongest few of it at the view (its 7 lights: ours), the pools the rest
    std::vector<bool> listed(sAll.size(), false);
    int inList = 0;
    for (int kind = 0; kind < 2; kind++) {
      for (size_t i = 0; i < sAll.size() && inList < kMaxList; i++) {
        const Lamp& l = sAll[i];
        // (a lamp with its diffuse off has no front light: GX takes none of it)
        if (l.spot == (kind == 1) && l.bright > 0.0f && l.strength > 0.0f && !(l.prm.noDiffuse && diffOff())) {
          listed[i] = true;
          inList++;
        }
      }
    }
    std::vector<int> order;
    for (size_t i = 0; i < sAll.size(); i++) {
      Lamp& l = sAll[i];
      const float d[3] = {l.pos[0] - mid[0], l.pos[1] - mid[1], l.pos[2] - mid[2]};
      const float q = (d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) / (4.0f * l.reach * l.reach);
      // (a lamp out of the list: hidden, or at no light; a script turns lamps off that way. An event's lamp,
      // ..._Evt<n>, is in it at its file's light: the scripts zero them only inside their close-ups)
      const float score = listed[i] ? l.bright * luma(l.rgb) / (1.0f + q) : 0.0f;
      l.rank = held() ? std::max(score, l.rank * kPeakKeep) : score;
      if (l.rank > 1e-4f) {
        order.push_back(int(i));
      }
    }
    auto key = [&](int i) { return sAll[size_t(i)].rank * (sAll[size_t(i)].chosen && held() ? kStay : 1.0f); };
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return key(a) > key(b); });
    bool changed = false;
    std::vector<bool> pick(sAll.size(), false);
    for (size_t r = 0; r < order.size() && int(r) < want; r++) {
      pick[size_t(order[r])] = true;
    }
    for (size_t i = 0; i < sAll.size(); i++) {
      Lamp& l = sAll[i];
      if (pick[i] != l.chosen) {
        changed = true;
      }
      l.chosen = pick[i];
      l.fade = held() && !sSnap ? std::clamp(l.fade + (l.chosen ? kFadeStep : -kFadeStep), 0.0f, 1.0f)
                                : (l.chosen ? 1.0f : 0.0f);
    }
    sSnap = false;
    if (changed) {
      sChanges.push_back(sFrame);
      while (!sChanges.empty() && sFrame - sChanges.front() > 600u) {
        sChanges.pop_front();
      }
      int n = 0;
      for (const Lamp& l : sAll) {
        n += l.chosen ? 1 : 0;
      }
      std::string names;
      for (const Lamp& l : sAll) {
        if (l.chosen && names.size() < 400) {
          names += " " + l.name;
        }
      }
      RLLOG("lamps %s: set of %d (%zu changes in 10 s):%s", sRoom.c_str(), n, sChanges.size(), names.c_str());
      if (sChanges.size() > 6) {
        RLLOG("lamps %s: set churn", sRoom.c_str());
        sChanges.clear();
      }
    }
  }
  // the chosen ones, then those still fading out while slots are free (none while the pass lights them per pixel:
  // the choice above still runs, a character's lamp light takes its share from it)
  for (int pass = 0; pass < (sInPass ? 0 : 2); pass++) {
    for (const Lamp& l : sAll) {
      if ((pass == 0) != l.chosen || l.fade <= 0.0f || l.bright <= 0.0f) {
        continue;
      }
      const float e = l.fade * l.fade * (3.0f - 2.0f * l.fade);
      load(l.pos, l.dir, l.spot, l.prm.coneIn * 0.5f, l.cone, l.knee, l.reach, l.rgb, l.bright * e);
    }
  }
  return sMask;
}

namespace {
bool poolCone() { // ($TTYD_RL_POOLCONE=1: tuning)
  static const bool on = envOn("TTYD_RL_POOLCONE");
  return on;
}
} // namespace

int pools(const float lo[3], const float hi[3], Pool* out, int max, bool chars) {
  struct Hit {
    float score;
    const Lamp* l;
  };
  std::vector<Hit> hits;
  for (const Lamp& l : sAll) {
    if (l.bright <= 0.0f || (held() && l.fade <= 0.0f && !l.chosen)) {
      continue;
    }
    // (the channel flag: not the characters; diffuse off: only a character's back term takes it)
    if ((chars && l.prm.shaderFlag && chanFlag()) || (!chars && l.prm.noDiffuse && diffOff())) {
      continue;
    }
    float d2 = 0.0f;
    for (int k = 0; k < 3; k++) {
      const float c = std::clamp(l.pos[k], lo[k], hi[k]);
      d2 += (l.pos[k] - c) * (l.pos[k] - c);
    }
    if (d2 > l.reach * l.reach) {
      continue;
    }
    const float e = held() ? l.fade * l.fade * (3.0f - 2.0f * l.fade) : 1.0f;
    // (the remake's windowed inverse square at the box)
    const float r2 = 1.0f / (l.knee * l.knee), S = 1.0f / (1.0f + l.reach * l.reach * r2);
    const float att = std::max(0.0f, 1.0f / (1.0f + d2 * r2) - S) / std::max(1.0f - S, 1e-4f);
    hits.push_back({l.bright * e * luma(l.rgb) * att, &l});
  }
  std::sort(hits.begin(), hits.end(), [](const Hit& a, const Hit& b) { return a.score > b.score; });
  int n = 0;
  for (const Hit& h : hits) {
    if (n >= max) {
      break;
    }
    Pool& p = out[n++];
    std::copy(h.l->pos, h.l->pos + 3, p.p);
    p.end = h.l->reach;
    if (h.l->spot && poolCone()) {
      // (a spot's pool: the disc its cone lights at its reach, not a ball of its whole reach)
      p.end = std::max(h.l->reach * std::tan(std::clamp(std::max(h.l->cone, kMinCone), 1.0f, 80.0f) * 3.14159265f / 180.0f), 1.0f);
    }
    const float e = held() ? h.l->fade * h.l->fade * (3.0f - 2.0f * h.l->fade) : 1.0f;
    for (int k = 0; k < 3; k++) {
      p.rgb[k] = std::clamp(h.l->rgb[k] * h.l->bright * e, 0.0f, 1.0f);
    }
    p.score = h.score;
    p.front = h.l->prm.noDiffuse && diffOff() ? 0.0f : 1.0f;
  }
  return n;
}

void dumpLamps(std::vector<DumpLamp>& out) {
  out.clear();
  for (const Lamp& l : sAll) {
    DumpLamp d;
    d.name = l.name;
    d.spot = l.spot, d.fx = l.fx, d.bone = l.byBone, d.table = l.byTable, d.host = l.byHost;
    std::copy(l.pos, l.pos + 3, d.pos);
    std::copy(l.dir, l.dir + 3, d.dir);
    std::copy(l.rgb, l.rgb + 3, d.rgb);
    d.intensity = l.strength;
    d.anim = l.fx ? 1.0f : l.anim;
    d.scale = l.prm.probeScale && (rprm::probes().ok || !l.fromFile) ? rprm::lampScale() : 1.0f;
    d.linear = std::max(l.strength * d.anim, 0.0f) * 3.14159265f * kGain * d.scale;
    d.inner = std::clamp(l.start, 0.01f, std::max(std::clamp(l.end, 0.02f, l.spot ? 1000.0f : 200.0f) - 0.01f, 0.01f));
    d.outer = std::clamp(l.end, 0.02f, l.spot ? 1000.0f : 200.0f);
    d.coneIn = l.prm.coneIn, d.coneOut = l.spot ? l.cone * 2.0f : 0.0f;
    d.wrap = l.prm.wrap, d.spec = l.prm.specScale;
    d.shadow = l.prm.shadow, d.noDiffuse = l.prm.noDiffuse, d.channel = l.prm.shaderFlag, d.back = l.prm.back;
    d.darkFlame = l.prm.darkFlame;
    d.cookie = l.prm.cookie && !l.spot;
    d.cookieNear = l.prm.cookieNear * 10.0f; // (paramsOf keeps it / 10)
    d.lit = l.bright > 0.0f && l.strength > 0.0f;
    out.push_back(d);
  }
  // (the level-up's lamps, as toGx loaded them this frame; $TTYD_REMAKE_LVDEFERRED=0: left to GX alone, as before)
  static const bool lvOff = [] {
    const char* e = std::getenv("TTYD_REMAKE_LVDEFERRED");
    return e != nullptr && e[0] == '0';
  }();
  if (!lvOff) {
    out.insert(out.end(), sLvDump.begin(), sLvDump.end());
  }
}

} // namespace rlamp
