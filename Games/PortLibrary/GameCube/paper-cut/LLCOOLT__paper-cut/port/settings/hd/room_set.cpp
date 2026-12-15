// Remake maps, the room's light set: our own reader of the player's settings files and our own channel light
// (room_set.h). The files' layout comes from our own look at the player's files: a text file, a hex count of sets,
// that many "<set>:<size>" index lines, then each set as a "<set>" line followed by "<key>:<value>" lines (a value is
// an integer, a float's bits as 0x..., a list of decimals, or a string). Sets are named by the CRC-32 of their
// names, and every key is the CRC-32 of its path ("/" + its block + "/" + its name). The sub-params file keeps twelve
// slots a set, each slot the same run of names (one key number per slot and role, the same in every set), so the
// slot keys are found from the first slot's by that rule (slotMap).
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "room_set.h"
#include "room_params.h"

#include "remake_tex.h"
#include "remake_ahead.h"
#include "port/remake_names.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <deque>
#include <future>
#include <map>
#include <set>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace fs = std::filesystem;

#define RSLOG(...) (std::printf("[remake3d] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

namespace rset {

namespace {

// ---- the keys: the 32-bit numbers the set files store (file-format identifiers), by the role we give each ----
// (remake_shader_lint.py lets these numbers stand in this file only: they are the file's own key numbers)
// the room sets
constexpr uint32_t kSunUp = 0x51debc92u, kSunTurn = 0xdc24eacdu, kSunRgb = 0x3708a746u;
constexpr uint32_t kSkyTint = 0x8b1d00f2u, kSkyGain = 0x7c289a23u, kFlat = 0x5a3bec59u, kBounce = 0x5a2f08edu;
constexpr uint32_t kStops = 0x2caa701fu, kCube = 0xc8327726u, kShade = 0x4adffd00u;
constexpr uint32_t kShadowA = 0xee69d8a5u, kShadowB = 0xd185da40u, kShadowOwn = 0xcdcf68eau;
constexpr uint32_t kShadowUp = 0xb6f88c4du, kShadowTurn = 0x423932c3u, kShadowDark = 0x9a5c1f92u;
constexpr uint32_t kPaperOn = 0x0d593a67u, kPaperOwn = 0x672eb21eu, kPaperUp = 0x7adc514bu;
constexpr uint32_t kPaperTurn = 0x6a93a177u, kPaperFace = 0xe139cdbau, kPaperLimit = 0x2c9cce2eu;
constexpr uint32_t kFogShown = 0xa058998bu, kFogDist = 0x4baacaffu, kFogNear = 0x28de97b8u, kFogFar = 0x442430a5u;
constexpr uint32_t kFogRgb = 0xa70ec531u, kFogGain = 0x7dbe844du, kFogLaid = 0x6ac5fcf0u;
constexpr uint32_t kBloomShown = 0x80dae758u, kBloomCut = 0x62defc2cu, kBloomGain = 0x60166e28u;
constexpr uint32_t kVigShown = 0x54a61759u, kVigSize = 0x998eef27u, kVigSoft = 0xb0294ae9u, kVigRound = 0x6215796au;
// the characters' sets
constexpr uint32_t kChIndirect = 0x05ba4124u, kChDirect = 0xdd91c2b1u, kChLit = 0x29d784a8u, kChFloor = 0x3e17c777u;
constexpr uint32_t kChWrap = 0xfcd12393u, kChAddOn = 0xaa614455u, kChAdd = 0x1588f5bcu;
// the first slot's keys of the sub-params roles we take (found by comparing each slot's values with its set's over
// the player's files: the same units and the same values where a slot keeps its set's light)
constexpr uint32_t kSlotSunUp = 0xffcf366cu, kSlotSunTurn = 0x1cc45e25u, kSlotSunRgb = 0x8ae5cfb1u;
constexpr uint32_t kSlotSkyTint = 0x6f5f9353u, kSlotSkyGain = 0x2cb271d3u, kSlotFlat = 0x42afcfa4u;
constexpr uint32_t kSlotBounce = 0x794b823au, kSlotStops = 0x60f1a557u, kSlotCube = 0x1c99eb5bu;
constexpr uint32_t kSlotPlace = 0x56822107u, kSlotFogNear = 0x3c45c2b5u, kSlotFogFar = 0xf2d59a24u;
constexpr uint32_t kSlotFogRgb = 0xb998ef05u, kSlotFogGain = 0xea393872u;
constexpr int kSlots = 12;

// the files, by the keys of their names (port/remake_names.h): the settings folder's three, the cube maps' folder
constexpr uint64_t kRoomFile = 0xfe391a344bd886c6ull, kSubFile = 0x20e608ca1248b2d1ull;
constexpr uint64_t kCharFile = 0xd6847445d6670d4eull, kCubeDir = 0x2b9207192bc8987aull;
constexpr uint64_t kItemFile = 0x0750d4edda95fd80ull;

struct File {
  bool read = false;
  std::unordered_map<uint32_t, Entries> sets;
};

uint32_t hexOf(const std::string& s) { return uint32_t(std::strtoul(s.c_str(), nullptr, 16)); }

void parse(const std::vector<uint8_t>& bytes, File& f) {
  std::string t(bytes.begin(), bytes.end());
  if (t.size() >= 3 && uint8_t(t[0]) == 0xEF && uint8_t(t[1]) == 0xBB && uint8_t(t[2]) == 0xBF) {
    t.erase(0, 3);
  }
  size_t at = 0;
  auto line = [&](std::string& out) {
    if (at >= t.size()) {
      return false;
    }
    size_t e = t.find('\n', at);
    if (e == std::string::npos) {
      e = t.size();
    }
    out.assign(t, at, e - at);
    if (!out.empty() && out.back() == '\r') {
      out.pop_back();
    }
    at = e + 1;
    return true;
  };
  std::string l;
  if (!line(l)) {
    return;
  }
  const uint32_t count = hexOf(l);
  for (uint32_t i = 0; i < count && line(l); i++) {
  }
  Entries* cur = nullptr;
  while (line(l)) {
    if (l.empty()) {
      continue;
    }
    const size_t c = l.find(':');
    if (c == std::string::npos) {
      cur = &f.sets[hexOf(l)];
      continue;
    }
    if (cur != nullptr) {
      cur->emplace_back(hexOf(l.substr(0, c)), l.substr(c + 1));
    }
  }
}

// a file of a folder whose name has the key (the folder listed once)
std::string fileByKey(const fs::path& dir, uint64_t key, bool folders = false) {
  static std::map<std::pair<std::string, uint64_t>, std::string> found;
  static std::mutex mu; // (the reflection cubes read ahead on the worker look files up too: cubeLevelsAhead)
  std::lock_guard<std::mutex> lk(mu);
  const auto id = std::make_pair(dir.string(), key);
  if (const auto it = found.find(id); it != found.end()) {
    return it->second;
  }
  std::string hit;
  std::error_code ec;
  for (const rtex::Entry& e : rtex::listDir(dir.string())) {
    const std::string n = e.name;
    if (e.folder != folders) {
      continue;
    }
    if (rtNameHash(n.c_str(), n.size()) == key) {
      hit = (dir / e.name).string();
      break;
    }
  }
  found[id] = hit;
  return hit;
}

File& fileFor(const std::string& root, uint64_t key) {
  static std::map<std::pair<std::string, uint64_t>, std::unique_ptr<File>> files;
  auto& f = files[{root, key}];
  if (f == nullptr) {
    f = std::make_unique<File>();
  }
  if (!f->read) {
    f->read = true;
    const std::string p = fileByKey(fs::path(root) / "graphics" / "settings", key);
    std::vector<uint8_t> bytes;
    if (!p.empty() && rtex::readFile(p, bytes)) {
      parse(bytes, *f);
      RSLOG("light set file %s: %zu sets", fs::path(p).filename().string().c_str(), f->sets.size());
    }
  }
  return *f;
}

const Entries* setOf(const std::string& root, uint64_t file, const std::string& name) {
  File& f = fileFor(root, file);
  const auto it = f.sets.find(crc(name.c_str()));
  return it == f.sets.end() ? nullptr : &it->second;
}

// ---- values ----
bool isBits(const std::string& v) { return v.size() > 2 && v[0] == '0' && (v[1] == 'x' || v[1] == 'X'); }
float num(const std::string& v) {
  if (isBits(v)) {
    const uint32_t b = hexOf(v.substr(2));
    float f;
    std::memcpy(&f, &b, 4);
    return std::isfinite(f) ? f : 0.0f;
  }
  return std::strtof(v.c_str(), nullptr);
}
bool flag(const std::string& v) { return num(v) != 0.0f; }
int list(const std::string& v, float* out, int max) {
  int n = 0;
  const char* p = v.c_str();
  while (n < max && *p != '\0') {
    char* e = nullptr;
    const float f = std::strtof(p, &e);
    if (e == p) {
      break;
    }
    out[n++] = f;
    p = *e == ',' ? e + 1 : e;
  }
  return n;
}
void rgb(const std::string& v, float out[3]) {
  float c[3];
  if (list(v, c, 3) == 3) {
    std::copy(c, c + 3, out);
  }
}

// ---- the diffuse cube: the mean of its six faces' top level (a box filter of the cube), and each face kept at
// kCubeCells x kCubeCells (box filtered) for a fetch at a normal (cubeAt) ----
float f11(uint32_t v, int mant) { // (an unsigned small float: 5 exponent bits over `mant` mantissa bits)
  const uint32_t e = (v >> mant) & 0x1F, m = v & ((1u << mant) - 1u);
  if (e == 0) {
    return std::ldexp(float(m) / float(1u << mant), -14);
  }
  if (e == 31) {
    return 0.0f;
  }
  return std::ldexp(1.0f + float(m) / float(1u << mant), int(e) - 15);
}
constexpr int kCubeCells = 8;
struct CubeFaces {
  bool ok = false;
  float rgb[6][kCubeCells][kCubeCells][3] = {};
};
std::map<std::string, CubeFaces>& cubeFaces() {
  static std::map<std::string, CubeFaces> faces;
  return faces;
}
} // namespace

// the IBL group's files in the game's search order (the texture library's lists): Common.bntx (start-up), then the
// course's (<course>.bntx: the set's first word) and the room's (<map>.bntx: its first two words), the first hit wins
std::vector<std::string> iblFiles(const std::string& set) {
  std::vector<std::string> out{"Common"};
  const size_t a = set.find('_'), b = a == std::string::npos ? a : set.find('_', a + 1);
  if (a != std::string::npos && a > 0) {
    out.push_back(set.substr(0, a));
  }
  const std::string room = b == std::string::npos ? set : set.substr(0, b);
  if (!room.empty() && std::find(out.begin(), out.end(), room) == out.end()) {
    out.push_back(room);
  }
  return out;
}
// an IBL slot's cube name as the environment sets it (0 specular, 1 diffuse, 2 metal): the name as read; an empty
// diffuse the specular name with its first "Specular-CC" made "Diffuse-CC"; an empty metal (or specular) the specular
// name. (A name not found then falls back by iblFallback)
std::string iblName(const std::string& spec, const std::string& diff, const std::string& metal, int slot) {
  if (slot == 0) {
    return spec;
  }
  const std::string& n = slot == 1 ? diff : metal;
  if (!n.empty()) {
    return n;
  }
  std::string d = spec;
  if (slot == 1) {
    const size_t at = d.find("Specular-CC");
    if (at != std::string::npos) {
      d.replace(at, 11, "Diffuse-CC");
    }
  }
  return d;
}
// the fallback for a name not found, by slot: Env0_Specular-CC, env0Diffuse-CC, nok_01_Specular-CC (all in Common)
const char* iblFallback(int slot) {
  return slot == 1 ? "env0Diffuse-CC" : slot == 2 ? "nok_01_Specular-CC" : "Env0_Specular-CC";
}

// the IBL texture files (graphics/textures/ibl/<Common|area|room>.bntx.zst), unpacked, kept while a hold is on
// (IblHold: a room's light state load, a cube read ahead): every cube looked up read and unpacked its group's files
// again (Common, the area's, the room's: 7-14 MB packed each), about 300 ms a house's look and 1.3 s its cubes on a
// loaded PC, 3-8 s a room change. With no hold, read each time as before (and nothing kept)
struct IblCache {
  std::mutex mu;
  int holds = 0;
  std::map<std::string, std::shared_ptr<const std::vector<uint8_t>>> files;
};
IblCache& iblCache() {
  static IblCache* const c = new IblCache; // (leaked on purpose: the worker may outlive the statics at exit)
  return *c;
}

std::shared_ptr<const std::vector<uint8_t>> iblBytes(const std::string& path) {
  IblCache& c = iblCache();
  {
    std::lock_guard<std::mutex> lk(c.mu);
    if (const auto it = c.files.find(path); it != c.files.end()) {
      return it->second;
    }
  }
  auto bytes = std::make_shared<std::vector<uint8_t>>();
  if (!rtex::readFile(path, *bytes)) {
    return nullptr;
  }
  static const bool off = [] { // ($TTYD_REMAKE_IBLCACHE=0: read each time, as before)
    const char* e = std::getenv("TTYD_REMAKE_IBLCACHE");
    return e != nullptr && e[0] == '0';
  }();
  std::lock_guard<std::mutex> lk(c.mu);
  if (!off && c.holds > 0 && c.files.size() < 6) {
    c.files[path] = bytes; // (a group's three, and the next room's while the last room's reads finish)
  }
  return bytes;
}

namespace {
// the texture names each IBL file holds, once it was read (12-05): a cube looked up for a room read and unpacked every
// file of its group in turn until one held it, Common's 15 MB first, for each room's new cubes (60 to 470 ms a room on
// a PC). A file known not to hold the name is passed over; one never read yet is read as before
std::mutex sIblNamesMu;
std::map<std::string, std::set<std::string>> sIblNames;
bool iblLacks(const std::string& path, const std::string& name) {
  std::lock_guard<std::mutex> lk(sIblNamesMu);
  const auto it = sIblNames.find(path);
  return it != sIblNames.end() && it->second.count(name) == 0;
}
void iblNoteNames(const std::string& path, const rtex::Bntx& b) {
  std::lock_guard<std::mutex> lk(sIblNamesMu);
  if (sIblNames.count(path) != 0) {
    return;
  }
  std::set<std::string>& names = sIblNames[path];
  for (const rtex::Texture& tx : b.textures) {
    names.insert(tx.name);
  }
}

} // namespace

namespace {

bool cubeMean(const std::string& root, const std::string& set, const std::string& name, float out[3]) {
  static std::map<std::string, std::pair<bool, std::array<float, 3>>> cache;
  if (const auto it = cache.find(name); it != cache.end()) {
    std::copy(it->second.second.begin(), it->second.second.end(), out);
    return it->second.first;
  }
  auto& slotC = cache[name];
  slotC = {false, {0, 0, 0}};
  CubeFaces& cf = cubeFaces()[name];
  cf = CubeFaces{};
  double cell[6][kCubeCells][kCubeCells][3] = {};
  int cellN[6][kCubeCells][kCubeCells] = {};
  const std::string dir = fileByKey(fs::path(root) / "graphics" / "textures", kCubeDir, true);
  if (dir.empty() || name.empty()) {
    return false;
  }
  // which file holds it: the game's IBL search order (iblFiles: Common, the course's, the room's)
  for (const std::string& t : iblFiles(set)) {
    const std::string path = (fs::path(dir) / (t + ".bntx.zst")).string();
    if (iblLacks(path, name)) {
      continue; // (read before: not there)
    }
    const std::shared_ptr<const std::vector<uint8_t>> file = iblBytes(path);
    if (!file) {
      continue;
    }
    const std::vector<uint8_t>& bytes = *file;
    rtex::Bntx b;
    std::string err;
    if (!rtex::parseBntx(bytes.data(), bytes.size(), b, err)) {
      continue;
    }
    iblNoteNames(path, b);
    for (const rtex::Texture& tx : b.textures) {
      if (tx.name != name || tx.mipOffsets.empty() || tx.arrays < 1) {
        continue;
      }
      // the top level of each face (4 bytes a texel, block-linear: its GOBs undone with the texture's block height)
      const int w = tx.w, h = tx.h;
      if (w <= 0 || h <= 0 || w > 1024 || h > 1024) {
        continue;
      }
      const size_t layer = tx.dataSize / size_t(tx.arrays);
      double acc[3] = {0, 0, 0};
      int n = 0;
      for (int f = 0; f < std::min(tx.arrays, 6); f++) {
        const size_t off = tx.dataOffset + size_t(f) * layer;
        if (off >= bytes.size()) {
          continue;
        }
        const std::vector<uint8_t> lin =
            rtex::deswizzle(bytes.data() + off, bytes.size() - off, w, h, 4, tx.blockHeightLog2);
        for (int i = 0; i + 4 <= int(lin.size()) && i < w * h * 4; i += 4) {
          uint32_t v;
          std::memcpy(&v, &lin[size_t(i)], 4);
          const float c[3] = {f11(v & 0x7FF, 6), f11((v >> 11) & 0x7FF, 6), f11((v >> 22) & 0x3FF, 5)};
          const int px = (i / 4) % w, py = (i / 4) / w;
          const int cx = std::min(px * kCubeCells / w, kCubeCells - 1), cy = std::min(py * kCubeCells / h, kCubeCells - 1);
          for (int k = 0; k < 3; k++) {
            acc[k] += c[k];
            cell[f][cy][cx][k] += c[k];
          }
          cellN[f][cy][cx]++;
          n++;
        }
      }
      if (n == 0) {
        continue;
      }
      for (int k = 0; k < 3; k++) {
        slotC.second[size_t(k)] = out[k] = float(acc[k] / double(n));
      }
      slotC.first = true;
      // (the faces as read, +X -X +Y -Y +Z -Z; a face not there takes the mean)
      for (int f = 0; f < 6; f++) {
        for (int y = 0; y < kCubeCells; y++) {
          for (int x = 0; x < kCubeCells; x++) {
            for (int k = 0; k < 3; k++) {
              cf.rgb[f][y][x][k] = cellN[f][y][x] > 0 ? float(cell[f][y][x][k] / double(cellN[f][y][x])) : out[k];
            }
          }
        }
      }
      cf.ok = true;
      RSLOG("light cube %s (%s): mean %.3f %.3f %.3f", name.c_str(), t.c_str(), out[0], out[1], out[2]);
      return true;
    }
  }
  RSLOG("light cube %s: not found", name.c_str());
  return false;
}

Set sNow;

// a set whose own diffuse cube isn't in the player's files (aji_00_IBL_Diffuse-CC) takes a neutral grey for its
// mean (ours: 0.45, about the shared cubes' level), so its sky still lights the room (with none, aji_00's 1.43 sky
// gave nothing and its ceiling drew black)
bool cubeShared(const std::string& root, const std::string& set, float out[3]) {
  (void)root;
  for (int k = 0; k < 3; k++) {
    out[k] = 0.45f;
  }
  RSLOG("light cube for %s: none of its own, a neutral one", set.c_str());
  return true;
}

void apply(Set& s, uint32_t key, const std::string& v, float& skyGain, bool& shA, bool& shB) {
  switch (key) {
  case kSunUp: s.sunUp = num(v), s.sunSet = true; break;
  case kSunTurn: s.sunTurn = num(v), s.sunSet = true; break;
  case kSunRgb: rgb(v, s.sunRgb); break;
  case kSkyTint: rgb(v, s.skyRgb); break;
  case kSkyGain: skyGain = num(v); break;
  case kFlat: rgb(v, s.flat); break;
  case kBounce: s.bounce = num(v); break;
  case kStops: s.stops = num(v); break;
  case kShade: s.shade = std::max(0.0f, num(v)); break;
  case kShadowA: shA = flag(v); break;
  case kShadowB: shB = flag(v); break;
  case kShadowOwn: s.shadowOwn = flag(v); break;
  case kShadowUp: s.shadowUp = num(v); break;
  case kShadowTurn: s.shadowTurn = num(v); break;
  case kShadowDark: s.shadowDark = std::clamp(num(v) / 100.0f, 0.0f, 1.0f); break;
  case kPaperOn: s.paper = flag(v); break;
  case kPaperOwn: s.paperOwn = flag(v); break;
  case kPaperUp: s.paperUp = num(v); break;
  case kPaperTurn: s.paperTurn = num(v); break;
  case kPaperFace: s.paperFace = flag(v); break;
  case kPaperLimit: s.paperLimit = num(v); break;
  case kBloomCut: s.bloomCut = num(v); break;
  case kBloomGain: s.bloomGain = std::clamp(num(v), 0.0f, 1.0f); break;
  case kVigShown: s.vignette = flag(v); break;
  case kVigSize: s.vigSize = num(v); break;
  case kVigSoft: s.vigSoft = num(v); break;
  case kVigRound: s.vigRound = flag(v); break;
  default: break;
  }
}

void readChars(const std::string& root, Set& s) {
  // the characters' set: "P_" and the set's name, else its room's
  std::string room = s.name;
  const Entries* e = setOf(root, kCharFile, "P_" + room);
  if (e == nullptr) {
    const size_t a = room.find('_'), b = a == std::string::npos ? a : room.find('_', a + 1);
    if (b != std::string::npos) {
      e = setOf(root, kCharFile, "P_" + room.substr(0, b));
    }
  }
  if (e == nullptr) {
    return;
  }
  s.chars = true;
  bool addOn = false;
  float add[3] = {0, 0, 0};
  for (const auto& [k, v] : *e) {
    switch (k) {
    case kChIndirect: s.chIndirect = num(v); break;
    case kChDirect: s.chDirect = num(v); break;
    case kChLit: s.chLit = std::clamp(num(v) / 100.0f, 0.0f, 1.0f); break;
    case kChFloor: s.chFloor = num(v); break;
    case kChWrap: s.chWrap = std::clamp(num(v), 0.0f, 1.0f); break;
    case kChAddOn: addOn = flag(v); break;
    case kChAdd: rgb(v, add); break;
    default: break;
    }
  }
  for (int k = 0; k < 3; k++) {
    s.chAdd[k] = addOn ? add[k] : 0.0f;
  }
}

// the CRC-32's register after s (from its start value, before the last inversion), and r run on over n zero bytes
uint32_t crcReg(const char* s) {
  uint32_t c = 0xFFFFFFFFu;
  for (; *s != '\0'; s++) {
    c ^= uint8_t(*s);
    for (int k = 0; k < 8; k++) {
      c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
  }
  return c;
}
uint32_t crcZeros(uint32_t c, int n) {
  for (int i = 0; i < n * 8; i++) {
    c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
  }
  return c;
}

// the sub-params file's slot keys: key -> (its first slot's key, its slot). A category's key is the CRC-32 of its
// path, "/C<n>/" and the value's name, so two slots' keys for one name differ only by what their prefixes leave in
// the CRC's register, run on over the name's length: from the first slot's key and that length every slot's key
// follows. The length is the one under which another slot's key is in the set (found once a key, then kept). A
// set holds its entries sorted by the whole path, so the runs stand C1, C10, C11, C12, C2 .. C9 in the file: the
// first run is C1's. A "default" category is a slot of its own (index kSlots, after C9 in the file's order) and
// never one of C1..C12: a set whose first key has a "/default/" twin is taken as 13 runs. $TTYD_REMAKE_SLOTNAMES=0:
// the slots by the runs' order (run n = slot n), as before
using SlotMap = std::unordered_map<uint32_t, std::pair<uint32_t, int>>;
const SlotMap& slotMap(const std::string& root) {
  static std::map<std::string, SlotMap> maps;
  const auto it = maps.find(root);
  if (it != maps.end()) {
    return it->second;
  }
  static const bool byRuns = std::getenv("TTYD_REMAKE_SLOTNAMES") != nullptr && std::getenv("TTYD_REMAKE_SLOTNAMES")[0] == '0';
  constexpr int kMaxName = 96;
  // (each slot's prefix register against the first's, run on over 0..kMaxName name bytes)
  static const std::vector<std::array<uint32_t, kSlots + 1>> delta = [] {
    std::vector<std::array<uint32_t, kSlots + 1>> d(kMaxName + 1);
    const uint32_t first = crcReg("/C1/");
    for (int s = 0; s <= kSlots; s++) {
      uint32_t c = first ^ crcReg(s == kSlots ? "/default/" : ("/C" + std::to_string(s + 1) + "/").c_str());
      for (int n = 0; n <= kMaxName; n++) {
        d[size_t(n)][size_t(s)] = c;
        c = crcZeros(c, 1);
      }
    }
    return d;
  }();
  std::unordered_map<uint32_t, int> nameLen; // a first slot's key -> its name's length (-1: none found)
  SlotMap& m = maps[root];
  int named = 0, moved = 0, unnamed = 0, withDefault = 0;
  for (const auto& [set, e] : fileFor(root, kSubFile).sets) {
    if (e.empty()) {
      continue;
    }
    std::unordered_map<uint32_t, size_t> at; // key -> its place in the set
    for (size_t i = 0; i < e.size(); i++) {
      at.emplace(e[i].first, i);
    }
    // (13 runs when the first key, C1's, has its "/default/" twin under the name length its C slots give)
    int slots = kSlots;
    if (!byRuns) {
      const uint32_t f = e[0].first;
      for (int n = 1; n <= kMaxName; n++) {
        bool c = false;
        for (int s = 1; s < kSlots && !c; s++) {
          c = at.count(f ^ delta[size_t(n)][size_t(s)]) != 0;
        }
        if (c) {
          slots = at.count(f ^ delta[size_t(n)][size_t(kSlots)]) != 0 ? kSlots + 1 : kSlots;
          break;
        }
      }
    }
    if (e.size() % size_t(slots) != 0) {
      continue;
    }
    withDefault += slots > kSlots ? 1 : 0;
    const size_t run = e.size() / size_t(slots);
    for (size_t j = 0; j < run; j++) {
      const uint32_t f = e[j].first;
      int len = -1;
      if (!byRuns) {
        const auto known = nameLen.find(f);
        if (known != nameLen.end()) {
          len = known->second;
        } else {
          for (int n = 1; n <= kMaxName && len < 0; n++) {
            for (int s = 1; s < kSlots && len < 0; s++) {
              len = at.count(f ^ delta[size_t(n)][size_t(s)]) != 0 ? n : -1;
            }
          }
          if (len >= 0) {
            nameLen.emplace(f, len);
          }
        }
      }
      for (int s = 0; s < slots; s++) {
        if (len < 0) {
          m.emplace(e[size_t(s) * run + j].first, std::make_pair(f, s)); // (no name found: the run's order)
          continue;
        }
        const uint32_t k = f ^ delta[size_t(len)][size_t(s)];
        const auto p = at.find(k);
        if (p != at.end() && m.emplace(k, std::make_pair(f, s)).second && p->second != size_t(s) * run + j) {
          moved++;
        }
      }
      (len < 0 ? unnamed : named)++;
    }
  }
  RSLOG("sub-params slots: %d keys by their names (%d slot keys away from the runs' order), %d by the runs; %d sets "
        "with a default category of their own",
        named, moved, unnamed, withDefault);
  return m;
}
int slotIndex(const std::string& slot) {
  if (slot.size() < 2 || (slot[0] != 'C' && slot[0] != 'c')) {
    return -1;
  }
  const int n = std::atoi(slot.c_str() + 1);
  return n >= 1 && n <= kSlots ? n - 1 : -1;
}

} // namespace

const Entries* raw(const std::string& root, Src file, uint32_t setCrc) {
  if (root.empty()) {
    return nullptr;
  }
  const uint64_t key = file == Src::Room ? kRoomFile : file == Src::Sub ? kSubFile : file == Src::Chara ? kCharFile
                                                                                                      : kItemFile;
  File& f = fileFor(root, key);
  const auto it = f.sets.find(setCrc);
  return it == f.sets.end() ? nullptr : &it->second;
}

bool slotKey(const std::string& root, uint32_t key, uint32_t& first, int& slotIndex) {
  const SlotMap& m = slotMap(root);
  const auto it = m.find(key);
  if (it == m.end()) {
    return false;
  }
  first = it->second.first;
  slotIndex = it->second.second;
  return true;
}

float value(const std::string& v) { return num(v); }
int values(const std::string& v, float* out, int max) { return list(v, out, max); }

uint32_t crc(const char* s) { return ~crcReg(s); }

const Set& now() { return sNow; }
void clear() { sNow = Set{}; }
void put(const Set& s) { sNow = s; }

bool has(const std::string& root, const std::string& name) {
  return !root.empty() && setOf(root, kRoomFile, name) != nullptr;
}

namespace {
// a way toward a light (the remake room's axes) as the set's height and turn (dirFrom in remake_3d.cpp turns them
// back: x = cos(up) sin(turn), y = sin(up), z = cos(up) cos(turn))
void upTurn(const float t[3], float& up, float& turn) {
  up = std::asin(std::clamp(t[1], -1.0f, 1.0f)) * 180.0f / 3.14159265f;
  turn = std::atan2(t[0], t[2]) * 180.0f / 3.14159265f;
}
void upTurnOf(float az, float alt, float& up, float& turn) {
  float tr[3];
  rprm::sunDir(az, alt, tr);
  const float t[3] = {-tr[0], -tr[1], -tr[2]};
  upTurn(t, up, turn);
}
} // namespace

// the set's light from the remake's own view of it (room_params.h): the live block and the room's switches and blocks
// decide the sun (its own, or the probes' baked one), the sky and ambient, the probes' strength, the exposure, the
// shadows, the paper shadow light, fog, bloom, the vignette and the characters
void adopt(const std::string& root, Set& s) {
  const rprm::Room& r = rprm::room();
  if (!r.ok || r.name != s.name) {
    return;
  }
  const rprm::Block& b = rprm::live();
  float toward[3], sun[3];
  rprm::sunNow(toward, sun);
  upTurn(toward, s.sunUp, s.sunTurn);
  s.sunSet = true;
  std::copy(sun, sun + 3, s.sunRgb);
  for (int k = 0; k < 3; k++) {
    s.skyRgb[k] = b.diffIbl[k] * b.diffExp;
    s.flat[k] = b.ambient[k];
  }
  if (const std::string dn = iblName(b.iblSpec, b.iblDiff, b.iblMetal, 1); !dn.empty()) {
    s.cube = cubeMean(root, s.name, dn, s.cubeRgb) || cubeShared(root, s.name, s.cubeRgb);
    s.cubeName = dn;
  }
  s.bounce = b.indirect;
  s.shade = 0.0f; // (the key once read as a lift of the probes is the dynamic shadow's share on the diffuse cube)
  s.stops = b.exposure;
  // the sun shadow: the event's shadow light first, else the cascades' own direction, else the sun's; how dark: the
  // live block's percentage
  // (env/dynShadowOn is the lamps' shadows alone: tou_02's 0 left its cascades on in the remake)
  s.shadow = b.sunShadow;
  s.shadowOwn = r.evShadow || r.dsOwnDir;
  if (r.evShadow) {
    upTurnOf(r.evShadowAz, r.evShadowAlt, s.shadowUp, s.shadowTurn);
  } else if (r.dsOwnDir) {
    upTurnOf(r.dsAz, r.dsAlt, s.shadowUp, s.shadowTurn);
  }
  s.shadowDark = std::clamp(b.sunShadowDark / 100.0f, 0.0f, 1.0f);
  // the paper characters' shadow light
  s.paper = r.psVisible;
  s.paperOwn = b.psOwnDir;
  if (s.paperOwn) {
    upTurnOf(b.psAz, b.psAlt, s.paperUp, s.paperTurn);
  }
  s.paperFace = b.psTowardEye;
  s.paperLimit = b.psLimit;
  // fog: the room's switches decide whether, the live block what (blend 0 adds the fog's colour, else it lays over)
  s.fog = r.fogVisible && b.fogVisible && r.fogDistOn && b.fogDistEnd > b.fogDistStart;
  s.fogNear = b.fogDistStart;
  s.fogFar = b.fogDistEnd;
  for (int k = 0; k < 3; k++) {
    s.fogRgb[k] = b.fogRgb[k] * b.fogIntensity;
  }
  s.fogLaid = r.fogMode != 0.0f;
  // bloom: drawn while the block's fourth value is above 0 and the room shows it; its threshold, its blend factor
  // (the live block's bloomCfg w: the room's visible switch seeds it, a category's own w overrides it, gor_01's
  // houses bloom with the room's off; 1 step 2, 7.4)
  s.bloom = b.bloom[3] > 0.0f;
  s.bloomCut = b.bloom[0];
  s.bloomGain = s.bloom ? std::clamp(b.bloom[2], 0.0f, 1.0f) : 0.0f;
  s.vignette = r.vigVisible;
  s.vigSize = r.vigRadius;
  s.vigSoft = r.vigSoft;
  s.vigRound = r.vigEllipse;
  // the characters
  const rprm::Chara c = rprm::charaNow();
  s.chars = true;
  s.chIndirect = c.indirect;
  s.chDirect = c.direct;
  s.chLit = std::clamp(c.ratio / 100.0f, 0.0f, 1.0f);
  s.chFloor = c.emission;
  s.chWrap = std::clamp(c.shading, 0.0f, 1.0f);
  for (int k = 0; k < 3; k++) {
    s.chAdd[k] = c.addOn ? c.add[k] : 0.0f;
  }
}

void adoptNow(const std::string& root) { adopt(root, sNow); }

bool fallbackOn() {
  static const bool on = [] {
    const char* e = std::getenv("TTYD_REMAKE_SETFALLBACK");
    return e == nullptr || e[0] != '0';
  }();
  return on;
}

bool read(const std::string& root, const std::string& name) {
  const Entries* e = root.empty() ? nullptr : setOf(root, kRoomFile, name);
  if (e == nullptr && !root.empty() && fallbackOn()) {
    // a name with no set of its own loads the default set (its name's CRC-32 below), the name kept as the set's
    e = raw(root, Src::Room, 0xeb86e70au);
    if (e != nullptr) {
      RSLOG("light set %s: none of its own, the default set's values", name.c_str());
    }
  }
  if (e == nullptr) {
    return false;
  }
  Set s;
  s.ok = true;
  s.name = name;
  float skyGain = 1.0f;
  bool shA = true, shB = true, fogShown = false, fogDist = true, bloomShown = false;
  float fogGain = 1.0f, fogRgb[3] = {0, 0, 0};
  std::string cube;
  for (const auto& [k, v] : *e) {
    switch (k) {
    case kFogShown: fogShown = flag(v); break;
    case kFogDist: fogDist = flag(v); break;
    case kFogNear: s.fogNear = num(v); break;
    case kFogFar: s.fogFar = num(v); break;
    case kFogRgb: rgb(v, fogRgb); break;
    case kFogGain: fogGain = num(v); break;
    case kFogLaid: s.fogLaid = flag(v); break;
    case kBloomShown: bloomShown = flag(v); break;
    case kCube: cube = v; break;
    default: apply(s, k, v, skyGain, shA, shB); break;
    }
  }
  for (int k = 0; k < 3; k++) {
    s.skyRgb[k] *= skyGain;
    s.fogRgb[k] = fogRgb[k] * fogGain;
  }
  s.shadow = shA; // (shB, env/dynShadowOn: the lamps' shadows, not the sun's)
  (void)shB;
  s.fog = fogShown && fogDist && s.fogFar > s.fogNear;
  s.bloom = bloomShown;
  if (!s.bloom) {
    s.bloomGain = 0.0f;
  } else if (s.bloomGain <= 0.0f) {
    s.bloomGain = 0.35f; // (ours: the sets keep no strength we read; a soft glow)
  }
  s.cube = cubeMean(root, name, cube, s.cubeRgb) || cubeShared(root, name, s.cubeRgb);
  s.cubeName = cube;
  readChars(root, s);
  sNow = s;
  // the remake's own view of the set (room_params.h): its switches, blocks and categories over the live light
  rprm::load(root, name);
  rprm::loadChara(root, name);
  adopt(root, sNow);
  s = sNow;
  RSLOG("light set %s: sun %.0f/%.0f (%.2f %.2f %.2f), sky %.2f %.2f %.2f%s, flat %.2f, bounce %.2f, %+.1f stops, "
        "shadow %s, fog %s, bloom %s %.2f",
        name.c_str(), s.sunUp, s.sunTurn, s.sunRgb[0], s.sunRgb[1], s.sunRgb[2], s.skyRgb[0], s.skyRgb[1],
        s.skyRgb[2], s.cube ? "" : " (no cube)", s.flat[1], s.bounce, s.stops, s.shadow ? "on" : "off",
        s.fog ? "on" : "off", s.bloom ? "on" : "off", s.bloomCut);
  return true;
}

bool slot(const std::string& root, const std::string& slotName) {
  const int want = slotIndex(slotName);
  if (want < 0 || !sNow.ok || root.empty()) {
    return false;
  }
  const Entries* e = setOf(root, kSubFile, sNow.name + "_Sub");
  if (e == nullptr) {
    return false;
  }
  const SlotMap& m = slotMap(root);
  Set s = sNow;
  float skyGain = 1.0f, skyTint[3] = {-1, -1, -1}, fogGain = -1.0f, fogRgb[3] = {-1, -1, -1};
  bool any = false;
  std::string cube;
  for (const auto& [k, v] : *e) {
    const auto it = m.find(k);
    if (it == m.end() || it->second.second != want) {
      continue;
    }
    any = true;
    switch (it->second.first) {
    case kSlotSunUp: s.sunUp = num(v), s.sunSet = true; break;
    case kSlotSunTurn: s.sunTurn = num(v), s.sunSet = true; break;
    case kSlotSunRgb: rgb(v, s.sunRgb); break;
    case kSlotSkyTint: rgb(v, skyTint); break;
    case kSlotSkyGain: skyGain = num(v); break;
    case kSlotFlat: rgb(v, s.flat); break;
    case kSlotBounce: s.bounce = num(v); break;
    case kSlotStops: s.stops = num(v); break;
    case kSlotCube: cube = v; break;
    case kSlotFogNear: s.fogNear = num(v); break;
    case kSlotFogFar: s.fogFar = num(v); break;
    case kSlotFogRgb: rgb(v, fogRgb); break;
    case kSlotFogGain: fogGain = num(v); break;
    default: break;
    }
  }
  if (!any) {
    return false;
  }
  if (skyTint[0] >= 0.0f) {
    for (int k = 0; k < 3; k++) {
      s.skyRgb[k] = skyTint[k] * skyGain;
    }
  }
  // (a slot's fog colour of pure magenta is an unset one in the player's files: the set's fog stays)
  const bool fogUnset = fogRgb[0] == 1.0f && fogRgb[1] == 0.0f && fogRgb[2] == 1.0f;
  if (fogRgb[0] >= 0.0f && !fogUnset && s.fog) {
    for (int k = 0; k < 3; k++) {
      s.fogRgb[k] = fogRgb[k] * (fogGain >= 0.0f ? fogGain : 1.0f);
    }
  }
  if (!cube.empty()) {
    s.cube = cubeMean(root, s.name, cube, s.cubeRgb) || cubeShared(root, s.name, s.cubeRgb);
    s.cubeName = cube;
  }
  s.slot = slotName;
  sNow = s;
  rprm::toCategory(slotName, 0.0f, 0);
  if (rprm::target() != slotName) {
    // (the set's slot keys are read but the render params found no such category: their live block, the indirect
    // light, fog and exposure the room draws with, stays the set's own)
    RSLOG("light set %s: slot %s has no render params category: the live values stay %s", s.name.c_str(),
          slotName.c_str(), rprm::target().c_str());
  }
  adopt(root, sNow);
  return true;
}

std::string slotAt(const std::string& root, const std::string& place) {
  if (!sNow.ok || root.empty() || place.empty()) {
    return {};
  }
  const Entries* e = setOf(root, kSubFile, sNow.name + "_Sub");
  if (e == nullptr) {
    return {};
  }
  const SlotMap& m = slotMap(root);
  int best = kSlots;
  for (const auto& [k, v] : *e) {
    const auto it = m.find(k);
    if (it != m.end() && it->second.first == kSlotPlace && v == place) {
      best = std::min(best, it->second.second);
    }
  }
  return best < kSlots ? "C" + std::to_string(best + 1) : std::string();
}

// ---- the channel light ----
namespace {
// the remake's tone: the live block's GT curve on the exposed light (room_params.h tone), its 0..1 result linear, then
// the sRGB encode the remake's last pass makes
float encode(float x) {
  x = std::clamp(x, 0.0f, 1.0f);
  return x <= 0.0031308f ? 12.92f * x : 1.055f * std::pow(x, 1.0f / 2.4f) - 0.055f;
}
float curve(float x) { return rprm::tone(rprm::live().tone, x); }

float tune(const char* name, float def) {
  const char* e = std::getenv(name);
  return e != nullptr && e[0] != '\0' ? std::strtof(e, nullptr) : def;
}
// ours, by eye against reference stills: an exposure bias (stops) over the set's, the sun's gain, and
// the wrap of the sun's lit side (w: N.L -> (N.L + w) / (1 + w), GX's line through the ambient end). $TTYD_RL_EXPO,
// $TTYD_RL_SUN, $TTYD_RL_WRAP override them for tuning
const float kExpoBias = tune("TTYD_RL_EXPO", 0.0f);
const float kSunGain = tune("TTYD_RL_SUN", 1.0f);
const float kSunWrap = std::clamp(tune("TTYD_RL_WRAP", 0.0f), 0.0f, 1.0f);

// ours: the share of a set's shade that lifts its probes' light (x1.8 at gor_01's and the stages' 2), and the
// exposure bias, by eye against the approved stills; $TTYD_RL_SHADE, $TTYD_RL_EXPO for tuning
const float kShadeShare = tune("TTYD_RL_SHADE", 0.4f);
} // namespace

// the set's indirect strength times the probes ($TTYD_RL_BOUNCEPOW=<p>: to that power, for tuning)
float probeGain(const Set& s) {
  static const float pw = tune("TTYD_RL_BOUNCEPOW", 1.0f); // (the indirect strength multiplies the probes as it is)
  const float b = pw == 1.0f ? s.bounce : std::pow(std::max(s.bounce, 0.0f), pw);
  return b * (1.0f + kShadeShare * s.shade);
}

// the diffuse cube at a normal (the remake room's axes): the normal turned about X by -the vertical turn, then about
// Y by the horizontal turn (degrees), z flipped, then the face it points into, its cells between their centres. The
// turns' senses (right-handed) and the faces' layout (the usual cube order and axes) are ours, inferred
bool cubeAt(const Set& s, float rotH, float rotV, const float n[3], float out[3]) {
  if (!s.cube || s.cubeName.empty()) {
    return false;
  }
  const auto it = cubeFaces().find(s.cubeName);
  if (it == cubeFaces().end() || !it->second.ok) {
    return false;
  }
  const CubeFaces& cf = it->second;
  constexpr float kDeg = 3.14159265f / 180.0f;
  const float cv = std::cos(-rotV * kDeg), sv = std::sin(-rotV * kDeg);
  const float y1 = n[1] * cv - n[2] * sv, z1 = n[1] * sv + n[2] * cv;
  const float ch = std::cos(rotH * kDeg), sh = std::sin(rotH * kDeg);
  const float x = n[0] * ch + z1 * sh, y = y1, z = -(-n[0] * sh + z1 * ch);
  const float ax = std::fabs(x), ay = std::fabs(y), az = std::fabs(z);
  int f;
  float sc, tc, ma;
  if (ax >= ay && ax >= az) {
    f = x >= 0.0f ? 0 : 1, ma = ax, sc = x >= 0.0f ? -z : z, tc = -y;
  } else if (ay >= az) {
    f = y >= 0.0f ? 2 : 3, ma = ay, sc = x, tc = y >= 0.0f ? z : -z;
  } else {
    f = z >= 0.0f ? 4 : 5, ma = az, sc = z >= 0.0f ? x : -x, tc = -y;
  }
  if (ma < 1e-6f) {
    return false;
  }
  const float u = std::clamp((sc / ma + 1.0f) * 0.5f * kCubeCells - 0.5f, 0.0f, float(kCubeCells - 1));
  const float v = std::clamp((tc / ma + 1.0f) * 0.5f * kCubeCells - 0.5f, 0.0f, float(kCubeCells - 1));
  const int u0 = int(u), v0 = int(v), u1 = std::min(u0 + 1, kCubeCells - 1), v1 = std::min(v0 + 1, kCubeCells - 1);
  const float fu = u - float(u0), fv = v - float(v0);
  for (int k = 0; k < 3; k++) {
    const float a = cf.rgb[f][v0][u0][k] + (cf.rgb[f][v0][u1][k] - cf.rgb[f][v0][u0][k]) * fu;
    const float b = cf.rgb[f][v1][u0][k] + (cf.rgb[f][v1][u1][k] - cf.rgb[f][v1][u0][k]) * fu;
    out[k] = a + (b - a) * fv;
  }
  return true;
}

// cubeLevels as read last, a few kept (a house's light state takes its own cubes: read on the frame Mario walked in,
// the remake look's light state read ahead them, on the worker while the room is up: cubeLevelsAhead).
// $TTYD_REMAKE_CUBECACHE=0: read every time
struct CubeKept {
  bool ok = false;
  int size = 0, mips = 0;
  std::vector<uint32_t> texels;
};
std::mutex sCubeMu;
std::map<std::string, std::shared_future<std::shared_ptr<const CubeKept>>> sCubeKept;
std::deque<std::string> sCubeOrder; // (oldest first: the kept ones past kCubeKeep let go)
constexpr size_t kCubeKeep = 32;     // (a room's and its houses' handful: 3 a light state)
void cubeKeep(const std::string& key, std::shared_future<std::shared_ptr<const CubeKept>> f) {
  sCubeKept[key] = std::move(f);
  sCubeOrder.push_back(key);
  while (sCubeOrder.size() > kCubeKeep) {
    sCubeKept.erase(sCubeOrder.front()); // (a waiter holds its own copy of the future)
    sCubeOrder.pop_front();
  }
}

// (the reflection stage, remake_3d_refl.inc) a cube's every level, found as cubeMean finds it: the faces' texels as
// stored (R11G11B10 bits), block-linear undone level by level (each level's block height shrinking as the Tegra
// layout picks it), face by face, each face's levels from the largest
static bool cubeLevelsRead(const std::string& root, const std::string& set, const std::string& name, int& size, int& mips,
                           std::vector<uint32_t>& texels) {
  texels.clear();
  size = mips = 0;
  const std::string dir = fileByKey(fs::path(root) / "graphics" / "textures", kCubeDir, true);
  if (dir.empty() || name.empty()) {
    return false;
  }
  for (const std::string& t : iblFiles(set)) {
    const std::string path = (fs::path(dir) / (t + ".bntx.zst")).string();
    if (iblLacks(path, name)) {
      continue; // (read before: not there)
    }
    const std::shared_ptr<const std::vector<uint8_t>> file = iblBytes(path);
    if (!file) {
      continue;
    }
    const std::vector<uint8_t>& bytes = *file;
    rtex::Bntx b;
    std::string err;
    if (!rtex::parseBntx(bytes.data(), bytes.size(), b, err)) {
      continue;
    }
    iblNoteNames(path, b);
    for (const rtex::Texture& tx : b.textures) {
      if (tx.name != name || tx.mipOffsets.empty() || tx.arrays < 6 || tx.w != tx.h || tx.w <= 0 || tx.w > 1024 ||
          tx.tileMode != 0) {
        continue;
      }
      const int n = std::max(1, std::min<int>(tx.mips, int(tx.mipOffsets.size())));
      const size_t layer = tx.dataSize / size_t(tx.arrays);
      std::vector<uint32_t> out;
      bool ok = true;
      for (int f = 0; f < 6 && ok; f++) {
        for (int m = 0; m < n && ok; m++) {
          const int s = std::max(1, tx.w >> m);
          int bh = tx.blockHeightLog2;
          if (m > 0) {
            while (bh > 0 && s <= (1 << (bh - 1)) * 8) {
              bh--;
            }
          }
          const size_t off = tx.mipOffsets[size_t(m)] + size_t(f) * layer;
          if (off >= bytes.size()) {
            ok = false;
            break;
          }
          const std::vector<uint8_t> lin = rtex::deswizzle(bytes.data() + off, bytes.size() - off, s, s, 4, bh);
          if (lin.size() < size_t(s) * size_t(s) * 4) {
            ok = false;
            break;
          }
          const size_t at = out.size();
          out.resize(at + size_t(s) * size_t(s));
          std::memcpy(out.data() + at, lin.data(), size_t(s) * size_t(s) * 4);
        }
      }
      if (!ok) {
        continue;
      }
      size = tx.w;
      mips = n;
      texels = std::move(out);
      RSLOG("reflection cube %s (%s): %d px, %d levels", name.c_str(), t.c_str(), size, mips);
      return true;
    }
  }
  RSLOG("reflection cube %s: not found", name.c_str());
  return false;
}

bool cubeLevels(const std::string& root, const std::string& set, const std::string& name, int& size, int& mips,
                std::vector<uint32_t>& texels) {
  static const bool off = [] {
    const char* e = std::getenv("TTYD_REMAKE_CUBECACHE");
    return e != nullptr && e[0] == '0';
  }();
  if (off) {
    return cubeLevelsRead(root, set, name, size, mips, texels);
  }
  const std::string key = root + "|" + set + "|" + name;
  std::shared_future<std::shared_ptr<const CubeKept>> f;
  {
    std::lock_guard<std::mutex> lk(sCubeMu);
    if (const auto it = sCubeKept.find(key); it != sCubeKept.end()) {
      f = it->second;
    }
  }
  if (!f.valid()) {
    // (not read ahead: read here, as before)
    auto k = std::make_shared<CubeKept>();
    k->ok = cubeLevelsRead(root, set, name, k->size, k->mips, k->texels);
    std::promise<std::shared_ptr<const CubeKept>> pr;
    pr.set_value(k);
    f = pr.get_future().share();
    std::lock_guard<std::mutex> lk(sCubeMu);
    cubeKeep(key, f);
  }
  // (one read ahead and still on the worker: waited for, not read twice)
  const std::shared_ptr<const CubeKept> k = f.get();
  size = k->size;
  mips = k->mips;
  texels = k->texels;
  return k->ok;
}

IblHold::IblHold() {
  std::lock_guard<std::mutex> lk(iblCache().mu);
  iblCache().holds++;
}
IblHold::~IblHold() {
  IblCache& c = iblCache();
  std::lock_guard<std::mutex> lk(c.mu);
  if (--c.holds == 0) {
    c.files.clear();
  }
}

void cubeLevelsAhead(const std::string& root, const std::string& set, const std::string& name) {
  static const bool off = [] {
    const char* e = std::getenv("TTYD_REMAKE_CUBECACHE");
    return e != nullptr && e[0] == '0';
  }();
  if (off || name.empty()) {
    return;
  }
  const std::string key = root + "|" + set + "|" + name;
  auto pr = std::make_shared<std::promise<std::shared_ptr<const CubeKept>>>();
  {
    std::lock_guard<std::mutex> lk(sCubeMu);
    if (sCubeKept.count(key) != 0) {
      return;
    }
    cubeKeep(key, pr->get_future().share());
  }
  auto hold = std::make_shared<IblHold>(); // (the group's files kept from now until the read is done)
  rahead::run([pr, root, set, name, hold] {
    auto k = std::make_shared<CubeKept>();
    k->ok = cubeLevelsRead(root, set, name, k->size, k->mips, k->texels);
    pr->set_value(k);
  });
}

float exposure() { return std::exp2(std::clamp((sNow.ok ? sNow.stops : 0.0f) + kExpoBias, -4.0f, 4.0f)); }

float shown(float hdr) { return encode(curve(hdr * exposure())); }

namespace {
float sHead = 1.0f;
bool sunCap() {
  static const bool on = tune("TTYD_RL_SUNCAP", 1.0f) > 0.5f; // ($TTYD_RL_SUNCAP=0: the sun takes the headroom too)
  // (ours, not the remake's: a remake room's sun takes the headroom as its spec gives it. $TTYD_RL_SUNCAP=2: capped
  // there too)
  static const bool remakeToo = tune("TTYD_RL_SUNCAP", 1.0f) > 1.5f;
  return on && (remakeToo || !rprm::room().ok);
}
}
void setHeadroom(float h) { sHead = std::max(h, 1.0f); }
float headroom() { return sHead; }
float shownGx(float hdr) {
  if (sHead <= 1.0f) {
    return shown(hdr);
  }
  // (the gamma'd light without the knee, then a soft shoulder from 0.9 toward the headroom: under 0.9 as shown())
  const float e = std::exp2(std::clamp((sNow.ok ? sNow.stops : 0.0f) + kExpoBias, -4.0f, 4.0f));
  float v = hdr * e <= 1.0f ? encode(hdr * e) : std::pow(hdr * e, 1.0f / 2.4f); // (the encode, past 1 as its power)
  constexpr float kS = 0.9f;
  // (a remake room: no shoulder, the light carried as it is up to the headroom, which is wider there: the HDR frame's
  // tone curve rolls the highlights off, as the remake's; the shoulder lost a sunlit face's light past 0.9 (gor_01's
  // lit floor x0.61). $TTYD_RL_SHOULDER=1: the shoulder there too)
  static const bool shoulderAll = tune("TTYD_RL_SHOULDER", 0.0f) > 0.5f;
  if (rprm::room().ok && !shoulderAll) {
    return std::min(v, sHead) / sHead;
  }
  if (v > kS) {
    const float r = sHead - kS;
    v = kS + r * (1.0f - std::exp(-(v - kS) / r));
  }
  return v / sHead;
}

void channel(const float a[3], const float s[3], GXColor& amb, GXColor& diff) {
  uint8_t ac[3], dc[3];
  for (int k = 0; k < 3; k++) {
    const float sun = std::max(s[k], 0.0f) * kSunGain;
    const float lo = shownGx(a[k] + sun * kSunWrap / (1.0f + kSunWrap));
    float hi = shownGx(a[k] + sun);
    if (sHead > 1.0f && sunCap()) {
      // (the headroom is the ambient's: the sun lifts a face up to full as before, past it only where the ambient
      // already is; with the sun in it too, the day rooms' lit floors blew out: tik_00, pik_00, tou_02)
      hi = std::min(hi, std::max(lo, 1.0f / sHead));
    }
    ac[k] = uint8_t(std::clamp(lo, 0.0f, 1.0f) * 255.0f + 0.5f);
    dc[k] = uint8_t(std::clamp(hi - lo, 0.0f, 1.0f) * 255.0f + 0.5f);
  }
  amb = GXColor{ac[0], ac[1], ac[2], 0xFF};
  diff = GXColor{dc[0], dc[1], dc[2], 0xFF};
}

float bloomShown() { return sNow.ok && sNow.bloom ? shown(sNow.bloomCut) : 1.0f; }

bool skyColour(float out[3]) {
  if (!sNow.ok) {
    return false;
  }
  for (int k = 0; k < 3; k++) {
    out[k] = (sNow.cube ? sNow.skyRgb[k] * sNow.cubeRgb[k] : 0.0f) + sNow.flat[k];
  }
  return sNow.cube || sNow.flat[0] + sNow.flat[1] + sNow.flat[2] > 0.0f;
}

} // namespace rset
