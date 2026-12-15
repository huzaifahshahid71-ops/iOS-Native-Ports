// Levels as codes and files (port/include/port/levels.h, docs/MAP_EDITOR.md "Levels"):
//
//   PCLEVEL1:<base64url of [the level's bytes' length, 2 bytes][the bytes and their check, deflated]>
//
// The bytes name only the game's own: its rooms (the area maps' list), its mobjs by kind, its items by number,
// its enemies by their room's own battles, its characters from a fixed list, its music by name, its lights by
// number. Everything read is checked before it is used: a code cut short, damaged, from a newer release, or
// naming something the game doesn't have is refused with a plain message, never half read. A level too big for a
// code to paste (PORT_LEVEL_CODE_MAX) is shared as its file, <user>/levels/<id>.pclevel, which holds the same text.
#include "port/levels.h"
#include "port/area_maps.h"
#include "port/code64.h"
#include "port/settings.h"

#include "../file_util.h"

#include <SDL3/SDL.h>
#include <zlib.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

constexpr char kPrefix[] = "PCLEVEL1:";
constexpr int kVersion = 1;
constexpr size_t kRawMax = 32768; // (a level's bytes at most: 8 rooms of 96 things fit well under it)

unsigned crc16(const uint8_t* b, size_t n) {
  unsigned crc = 0xFFFF;
  for (size_t i = 0; i < n; i++) {
    crc ^= unsigned(b[i]) << 8;
    for (int k = 0; k < 8; k++) {
      crc = (crc & 0x8000) ? ((crc << 1) ^ 0x1021) : (crc << 1);
      crc &= 0xFFFF;
    }
  }
  return crc;
}

struct Writer {
  std::vector<uint8_t> b;
  void u8(int v) { b.push_back(uint8_t(v & 0xFF)); }
  void u16(int v) {
    u8(v >> 8);
    u8(v);
  }
  void s16(int v) { u16(int(uint16_t(int16_t(std::clamp(v, -32768, 32767))))); }
  void str(const std::string& s) {
    const size_t n = std::min<size_t>(s.size(), 255);
    u8(int(n));
    b.insert(b.end(), s.begin(), s.begin() + long(n));
  }
};

struct Reader {
  const uint8_t* p;
  size_t n, at = 0;
  bool ok = true;
  int u8() {
    if (at >= n) {
      ok = false;
      return 0;
    }
    return p[at++];
  }
  int u16() {
    const int a = u8();
    return (a << 8) | u8();
  }
  int s16() { return int(int16_t(uint16_t(u16()))); }
  std::string str(size_t max) {
    const size_t len = size_t(u8());
    if (!ok || len > max || at + len > n) {
      ok = false;
      return {};
    }
    std::string s(reinterpret_cast<const char*>(p + at), len);
    at += len;
    return s;
  }
};

// well-formed UTF-8 with no control characters (but a line break where lines are allowed)
bool cleanUtf8(const std::string& s, bool lines) {
  for (size_t i = 0; i < s.size();) {
    const unsigned char c = static_cast<unsigned char>(s[i]);
    int more = 0;
    if (c < 0x20) {
      if (!(lines && c == '\n')) {
        return false;
      }
    } else if (c == 0x7F) {
      return false;
    } else if (c >= 0x80) {
      if ((c & 0xE0) == 0xC0 && c >= 0xC2) {
        more = 1;
      } else if ((c & 0xF0) == 0xE0) {
        more = 2;
      } else if ((c & 0xF8) == 0xF0 && c <= 0xF4) {
        more = 3;
      } else {
        return false;
      }
    }
    i++;
    for (int k = 0; k < more; k++, i++) {
      if (i >= s.size() || (static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) {
        return false;
      }
    }
  }
  return true;
}

// a name of letters, digits, _ and - (an id, an entrance)
bool plainName(const std::string& s, size_t max) {
  if (s.empty() || s.size() > max) {
    return false;
  }
  for (const char c : s) {
    if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_' && c != '-') {
      return false;
    }
  }
  return true;
}

// a room's own thing's name (a collision object, a model, a mobj, an NPC): printable, no tags
bool targetName(const std::string& s, size_t max) {
  return !s.empty() && s.size() <= max && cleanUtf8(s, false) && s.find('<') == std::string::npos &&
         s.find('>') == std::string::npos;
}

bool gameRoom(const std::string& room) {
  for (int i = 0; i < portAreaRoomCount; i++) {
    if (room == portAreaRooms[i].map) {
      return true;
    }
  }
  return false;
}

int safeModel(const char* model) {
  for (int i = 0; const char* m = portMapEditsSafeModel(i); i++) {
    if (std::strcmp(m, model) == 0) {
      return i;
    }
  }
  return -1;
}

bool hasLink(int type) { return type == PORT_MT_PIPE || type == PORT_MT_ZONE || type == PORT_MT_JUMP_STAND || type == PORT_MT_EXIT; }
bool hasItem(int type) {
  return type == PORT_MT_BLOCK || type == PORT_MT_BADGE_BLOCK || type == PORT_MT_BRICK || type == PORT_MT_HIDDEN_BLOCK ||
         type == PORT_MT_ITEM;
}
bool hasSay(int type) { return type == PORT_MT_SIGN || type == PORT_MT_NPC; }

void writeThing(Writer& w, const PortMapThing& t) {
  const bool say = hasSay(t.type) && t.say[0] != '\0';
  w.u8(t.type);
  w.u8((t.hidden ? 1 : 0) | (t.id[0] ? 2 : 0) | (say ? 4 : 0));
  if (portMapThingHasPos(t.type)) {
    w.s16(int(std::lround(t.pos[0])));
    w.s16(int(std::lround(t.pos[1])));
    w.s16(int(std::lround(t.pos[2])));
    w.u8(int(std::lround(std::fmod(std::fmod(t.ry, 360.f) + 360.f, 360.f) * 256.f / 360.f)) & 0xFF);
  }
  if (t.id[0]) {
    w.str(t.id);
  }
  if (hasLink(t.type)) {
    w.str(t.to);
    w.str(t.entrance);
  }
  if (portMapThingTargets(t.type) || t.type == PORT_MT_MUSIC || t.type == PORT_MT_ENEMY) {
    w.str(t.target);
  }
  if (hasItem(t.type) || t.type == PORT_MT_HEART_BLOCK || t.type == PORT_MT_JUMP_STAND) {
    w.u16(t.arg);
  }
  if (t.type == PORT_MT_ZONE || t.type == PORT_MT_GOAL) {
    w.u16(int(std::lround(t.radius)));
  }
  if (t.type == PORT_MT_ENEMY || t.type == PORT_MT_LIGHT) {
    w.u8(t.arg);
  }
  if (t.type == PORT_MT_SWITCH) {
    w.str(t.shows[0]);
  }
  if (t.type == PORT_MT_NPC) {
    w.u8(std::max(0, safeModel(t.model)));
    w.u8(t.shopCount);
    for (int k = 0; k < t.shopCount && k < PORT_MT_SHOP_MAX; k++) {
      w.u16(t.shop[k]);
    }
  }
  if (say) {
    w.str(portLevelCleanSay(t.say));
  }
}

void copyTo(char* out, size_t size, const std::string& s) { std::snprintf(out, size, "%s", s.c_str()); }

// false when the bytes run out or a count is past its limit (what's read is checked afterwards)
bool readThing(Reader& r, PortMapThing& t, std::string& why) {
  const int type = r.u8();
  if (!r.ok) {
    return false;
  }
  if (type < 0 || type >= PORT_MT_COUNT) {
    why = "The level has a thing this version of Paper Cut doesn't know.";
    return false;
  }
  portMapThingInit(&t, type);
  const int flags = r.u8();
  t.hidden = (flags & 1) != 0;
  if (portMapThingHasPos(type)) {
    t.pos[0] = float(r.s16());
    t.pos[1] = float(r.s16());
    t.pos[2] = float(r.s16());
    t.ry = float(r.u8()) * 360.f / 256.f;
  }
  if (flags & 2) {
    copyTo(t.id, sizeof(t.id), r.str(sizeof(t.id) - 1));
  }
  if (hasLink(type)) {
    copyTo(t.to, sizeof(t.to), r.str(sizeof(t.to) - 1));
    copyTo(t.entrance, sizeof(t.entrance), r.str(sizeof(t.entrance) - 1));
  }
  if (portMapThingTargets(type) || type == PORT_MT_MUSIC || type == PORT_MT_ENEMY) {
    copyTo(t.target, sizeof(t.target), r.str(sizeof(t.target) - 1));
  }
  if (hasItem(type) || type == PORT_MT_HEART_BLOCK || type == PORT_MT_JUMP_STAND) {
    t.arg = r.u16();
  }
  if (type == PORT_MT_ZONE || type == PORT_MT_GOAL) {
    t.radius = float(r.u16());
  }
  if (type == PORT_MT_ENEMY || type == PORT_MT_LIGHT) {
    t.arg = r.u8();
  }
  if (type == PORT_MT_SWITCH) {
    copyTo(t.shows[0], sizeof(t.shows[0]), r.str(sizeof(t.shows[0]) - 1));
  }
  if (type == PORT_MT_NPC) {
    const char* model = portMapEditsSafeModel(r.u8());
    if (model == nullptr) {
      why = "The level has a character Paper Cut doesn't let levels place.";
      return false;
    }
    copyTo(t.model, sizeof(t.model), model);
    t.shopCount = r.u8();
    if (t.shopCount > PORT_MT_SHOP_MAX) {
      why = "The level's code is damaged.";
      return false;
    }
    for (int k = 0; k < t.shopCount; k++) {
      t.shop[k] = r.u16();
    }
  }
  if (flags & 4) {
    copyTo(t.say, sizeof(t.say), r.str(PORT_LEVEL_SAY - 1));
  }
  return r.ok;
}

} // namespace

std::string portLevelCleanSay(const std::string& say) {
  std::string out;
  for (size_t i = 0; i < say.size();) {
    const unsigned char c = static_cast<unsigned char>(say[i]);
    if (c == '<') {
      const size_t close = say.find('>', i);
      if (close != std::string::npos) {
        const std::string tag = say.substr(i, close - i + 1);
        if (tag == "<p>" || tag == "<k>") {
          out += tag; // (a new box after A; a wait for A: the game's own)
        }
        i = close + 1;
        continue;
      }
      i++;
      continue;
    }
    if ((c < 0x20 && c != '\n') || c == 0x7F) {
      i++;
      continue;
    }
    out += char(c);
    i++;
  }
  // cut at the limit, on a character's start
  if (out.size() > PORT_LEVEL_SAY - 1) {
    size_t cut = PORT_LEVEL_SAY - 1;
    while (cut > 0 && (static_cast<unsigned char>(out[cut]) & 0xC0) == 0x80) {
      cut--;
    }
    out.resize(cut);
  }
  if (!cleanUtf8(out, true)) {
    return {};
  }
  return out;
}

std::string portLevelCheck(const PortLevel& level) {
  if (level.name.size() >= PORT_LEVEL_NAME || !cleanUtf8(level.name, false)) {
    return "The level's name is too long or has characters that can't be shown.";
  }
  if (level.story < 0 || level.story > PORT_LEVEL_STORY_MAX || level.goal < 0 || level.goal >= PORT_LEVEL_GOAL_COUNT ||
      level.goalCount < 0 || level.goalCount > PORT_LEVEL_COUNT_MAX || level.timeLimit < 0 ||
      level.timeLimit > PORT_LEVEL_TIME_MAX) {
    return "The level's goal or timer is out of range.";
  }
  if (level.rooms.empty() || level.rooms.size() > PORT_LEVEL_ROOMS) {
    return "A level has 1 to 8 rooms.";
  }
  int starts = 0, goals = 0;
  for (size_t i = 0; i < level.rooms.size(); i++) {
    const auto& [room, things] = level.rooms[i];
    if (!gameRoom(room)) {
      return "The level names a room the game doesn't have.";
    }
    for (size_t k = 0; k < i; k++) {
      if (level.rooms[k].first == room) {
        return "The level's code is damaged.";
      }
    }
    if (things.size() > PORT_LEVEL_ROOM_THINGS) {
      return "A room of the level has too many things (96 at most).";
    }
    for (const PortMapThing& t : things) {
      char why[128];
      if (!portMapThingCheck(&t, why, int(sizeof(why)))) {
        return "The level has something the game doesn't have (an item, a number out of range).";
      }
      // (things in a level have no story conditions or saved flags: a level never writes the file)
      if (t.flagKind != PORT_MT_FLAG_NONE || t.story != 0 || t.storyBelow != 0 || t.gswf >= 0 || t.gswfOff >= 0 ||
          t.gsw >= 0 || t.usesGsw >= 0 || t.setting >= 0 || t.text[0] != '\0') {
        return "The level has something the game doesn't have (an item, a number out of range).";
      }
      if (t.id[0] != '\0' && !plainName(t.id, sizeof(t.id) - 1)) {
        return "The level's code is damaged.";
      }
      if (hasLink(t.type) && (t.to[0] != '\0' || t.type != PORT_MT_JUMP_STAND)) {
        if (!gameRoom(t.to) || !plainName(t.entrance, sizeof(t.entrance) - 1)) {
          return "A pipe or door of the level leads to a room the game doesn't have.";
        }
      }
      if (portMapThingTargets(t.type) && !targetName(t.target, sizeof(t.target) - 1)) {
        return "The level's code is damaged.";
      }
      if (t.type == PORT_MT_ENEMY && t.target[0] != '\0' && !cleanUtf8(t.target, false)) {
        return "The level's code is damaged.";
      }
      if (t.type == PORT_MT_MUSIC && portMapEditsMusicFind(t.target) < 0) {
        return "The level has music the game doesn't have.";
      }
      if (t.type == PORT_MT_NPC && safeModel(t.model) < 0) {
        return "The level has a character Paper Cut doesn't let levels place.";
      }
      if (t.type == PORT_MT_SWITCH && t.shows[0][0] != '\0' && !plainName(t.shows[0], sizeof(t.shows[0]) - 1)) {
        return "The level's code is damaged.";
      }
      if (hasSay(t.type) && portLevelCleanSay(t.say) != t.say) {
        return "A sign's or a character's words have characters or tags a level can't have.";
      }
      starts += t.type == PORT_MT_START;
      goals += t.type == PORT_MT_GOAL;
    }
  }
  if (starts > 1) {
    return "The level has more than one start.";
  }
  if (goals > 1) {
    return "The level has more than one goal spot.";
  }
  return {};
}

std::string portLevelPlayCheck(const PortLevel& level) {
  std::string why = portLevelCheck(level);
  if (!why.empty()) {
    return why;
  }
  int starts = 0, goals = 0, enemies = 0;
  for (const auto& room : level.rooms) {
    for (const PortMapThing& t : room.second) {
      starts += t.type == PORT_MT_START;
      goals += t.type == PORT_MT_GOAL;
      enemies += t.type == PORT_MT_ENEMY;
    }
  }
  if (starts == 0) {
    return "The level has no start: place one.";
  }
  if ((level.goal == PORT_LEVEL_GOAL_COINS || level.goal == PORT_LEVEL_GOAL_ITEMS) && level.goalCount < 1) {
    return "Choose how many to collect.";
  }
  if (level.goal == PORT_LEVEL_GOAL_SURVIVE && level.timeLimit < 1) {
    return "Set a timer to last out.";
  }
  if (level.goal == PORT_LEVEL_GOAL_REACH && goals == 0) {
    return "The level's goal is a spot to reach: place the goal.";
  }
  if (level.goal == PORT_LEVEL_GOAL_DEFEAT && enemies == 0) {
    return "The level's goal is to beat every enemy: place one.";
  }
  return {};
}

std::string portLevelEncode(const PortLevel& level) {
  if (!portLevelCheck(level).empty()) {
    return {};
  }
  Writer w;
  w.u8(kVersion);
  w.str(level.name);
  w.u16(level.story);
  w.u8(level.goal);
  w.u16(level.goalCount);
  w.u16(level.timeLimit);
  w.u8(int(level.rooms.size()));
  for (const auto& [room, things] : level.rooms) {
    w.str(room);
    w.u8(int(things.size()));
    for (const PortMapThing& t : things) {
      writeThing(w, t);
    }
  }
  const unsigned crc = crc16(w.b.data(), w.b.size());
  w.u16(int(crc));
  if (w.b.size() > kRawMax) {
    return {};
  }
  uLongf packedLen = compressBound(uLong(w.b.size()));
  std::vector<uint8_t> packed(size_t(packedLen) + 2);
  packed[0] = uint8_t(w.b.size() >> 8);
  packed[1] = uint8_t(w.b.size() & 0xFF);
  if (compress2(packed.data() + 2, &packedLen, w.b.data(), uLong(w.b.size()), 9) != Z_OK) {
    return {};
  }
  packed.resize(size_t(packedLen) + 2);
  std::string out(packed.size() * 4 / 3 + 8, '\0');
  const int n = portCode64Encode(packed.data(), int(packed.size()), out.data(), int(out.size()));
  if (n < 0) {
    return {};
  }
  out.resize(size_t(n));
  return std::string(kPrefix) + out;
}

bool portLevelDecode(const std::string& text, PortLevel& out, std::string& why) {
  const size_t at = text.find(kPrefix);
  if (at == std::string::npos) {
    why = text.find("PCLEVEL") != std::string::npos ? "The level is from a newer Paper Cut: update to play it."
                                                    : "That isn't a level code.";
    return false;
  }
  // (the code ends at the first character that isn't one of the code's; a code of more than its file's limit is
  // no level: the raw bytes are at most kRawMax, deflated never much bigger)
  std::string body = text.substr(at + std::strlen(kPrefix));
  if (body.size() > kRawMax * 2) {
    why = "The level is too big.";
    return false;
  }
  std::vector<uint8_t> packed(body.size() + 4);
  const int n = portCode64Decode(body.c_str(), packed.data(), int(packed.size()));
  if (n < 3) {
    why = "The level's code is damaged (it may be cut short).";
    return false;
  }
  const size_t rawLen = (size_t(packed[0]) << 8) | packed[1];
  if (rawLen < 12 || rawLen > kRawMax) {
    why = "The level's code is damaged (it may be cut short).";
    return false;
  }
  std::vector<uint8_t> raw(rawLen);
  uLongf got = uLongf(rawLen);
  if (uncompress(raw.data(), &got, packed.data() + 2, uLong(n - 2)) != Z_OK || got != rawLen) {
    why = "The level's code is damaged (it may be cut short).";
    return false;
  }
  if (crc16(raw.data(), rawLen - 2) != ((unsigned(raw[rawLen - 2]) << 8) | raw[rawLen - 1])) {
    why = "The level's code is damaged (it may be cut short).";
    return false;
  }
  Reader r{raw.data(), rawLen - 2};
  PortLevel level;
  const int version = r.u8();
  if (version != kVersion) {
    why = version > kVersion ? "The level is from a newer Paper Cut: update to play it." : "That isn't a level code.";
    return false;
  }
  level.name = r.str(PORT_LEVEL_NAME - 1);
  level.story = r.u16();
  level.goal = r.u8();
  level.goalCount = r.u16();
  level.timeLimit = r.u16();
  const int rooms = r.u8();
  if (!r.ok || rooms < 1 || rooms > PORT_LEVEL_ROOMS) {
    why = r.ok ? "A level has 1 to 8 rooms." : "The level's code is damaged.";
    return false;
  }
  for (int i = 0; i < rooms; i++) {
    std::string room = r.str(15);
    const int count = r.u8();
    if (!r.ok || count > PORT_LEVEL_ROOM_THINGS) {
      why = r.ok ? "A room of the level has too many things (96 at most)." : "The level's code is damaged.";
      return false;
    }
    std::vector<PortMapThing> things(static_cast<size_t>(count));
    for (int k = 0; k < count; k++) {
      if (!readThing(r, things[size_t(k)], why)) {
        if (why.empty()) {
          why = "The level's code is damaged.";
        }
        return false;
      }
    }
    level.rooms.emplace_back(std::move(room), std::move(things));
  }
  if (!r.ok || r.at != r.n) {
    why = "The level's code is damaged.";
    return false;
  }
  why = portLevelCheck(level);
  if (!why.empty()) {
    return false;
  }
  out = std::move(level);
  return true;
}

// --- files ---

std::string portLevelsDir() {
  const std::string dir = portfile::join(portSettingsUserPath(), "levels");
  SDL_CreateDirectory(dir.c_str());
  return dir;
}

std::vector<std::string> portLevelList() {
  std::vector<std::pair<SDL_Time, std::string>> found;
  const std::string dir = portLevelsDir();
  int n = 0;
  char** names = SDL_GlobDirectory(dir.c_str(), "*.pclevel", 0, &n);
  for (int i = 0; names != nullptr && i < n && i < 1000; i++) {
    std::string id = names[i];
    id.resize(id.size() - std::strlen(".pclevel"));
    SDL_PathInfo info{};
    SDL_GetPathInfo((dir + "/" + names[i]).c_str(), &info);
    found.emplace_back(info.modify_time, id);
  }
  SDL_free(names);
  std::sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
  std::vector<std::string> ids;
  for (auto& f : found) {
    ids.push_back(std::move(f.second));
  }
  return ids;
}

bool portLevelLoad(const std::string& id, PortLevel& out, std::string& why) {
  if (!plainName(id, 39)) {
    why = "That level's file isn't one.";
    return false;
  }
  const std::string text = portfile::readFile(portLevelsDir() + "/" + id + ".pclevel");
  if (text.empty()) {
    why = "That level's file couldn't be read.";
    return false;
  }
  return portLevelDecode(text, out, why);
}

bool portLevelSave(const std::string& id, const PortLevel& level) {
  const std::string code = portLevelEncode(level);
  if (code.empty() || !plainName(id, 39)) {
    return false;
  }
  const std::string text = code + "\n";
  return portfile::writeAll(portLevelsDir() + "/" + id + ".pclevel", text.data(), text.size());
}

bool portLevelRemove(const std::string& id) {
  return plainName(id, 39) && SDL_RemovePath((portLevelsDir() + "/" + id + ".pclevel").c_str());
}

std::string portLevelNewId(const std::string& name) {
  std::string base;
  for (const char c : name) {
    if (std::isalnum(static_cast<unsigned char>(c))) {
      base += char(std::tolower(static_cast<unsigned char>(c)));
    } else if (!base.empty() && base.back() != '-') {
      base += '-';
    }
    if (base.size() >= 24) {
      break;
    }
  }
  while (!base.empty() && base.back() == '-') {
    base.pop_back();
  }
  if (base.empty()) {
    base = "level";
  }
  const std::vector<std::string> ids = portLevelList();
  std::string id = base;
  for (int k = 2; std::find(ids.begin(), ids.end(), id) != ids.end() && k < 1000; k++) {
    id = base + "-" + std::to_string(k);
  }
  return id;
}

void portLevelPush(const PortLevel& level) {
  portMapEditsLevelClear();
  for (const auto& [room, things] : level.rooms) {
    for (const PortMapThing& t : things) {
      portMapEditsLevelAdd(room.c_str(), &t);
    }
  }
  portMapEditsLevelOn(1);
}

PortLevelRules portLevelRulesOf(const PortLevel& level, const std::string& id) {
  PortLevelRules r{};
  copyTo(r.name, sizeof(r.name), level.name);
  copyTo(r.id, sizeof(r.id), id);
  r.story = level.story;
  r.goal = level.goal;
  r.goalCount = level.goalCount;
  r.timeLimit = level.timeLimit;
  return r;
}

// --- tests: $TTYD_LEVEL_FUZZ ---

namespace {

uint32_t sRand = 0x9E3779B9u;
uint32_t next() {
  sRand ^= sRand << 13;
  sRand ^= sRand >> 17;
  sRand ^= sRand << 5;
  return sRand;
}

PortLevel sample() {
  PortLevel l;
  l.name = "Fuzz";
  l.goal = PORT_LEVEL_GOAL_COINS;
  l.goalCount = 3;
  l.timeLimit = 90;
  std::vector<PortMapThing> things;
  PortMapThing t;
  portMapThingInit(&t, PORT_MT_START);
  things.push_back(t);
  for (int i = 0; i < 4; i++) {
    portMapThingInit(&t, PORT_MT_COIN);
    t.pos[0] = float(40 * i);
    things.push_back(t);
  }
  portMapThingInit(&t, PORT_MT_SIGN);
  std::snprintf(t.say, sizeof(t.say), "%s", "Collect the coins!<p>Go!");
  things.push_back(t);
  portMapThingInit(&t, PORT_MT_PIPE);
  std::snprintf(t.to, sizeof(t.to), "%s", "gor_01");
  std::snprintf(t.entrance, sizeof(t.entrance), "%s", "w_bero");
  things.push_back(t);
  portMapThingInit(&t, PORT_MT_LIGHT);
  t.arg = PORT_MT_LIGHT_DUSK;
  things.push_back(t);
  l.rooms.emplace_back("gor_01", things);
  return l;
}

} // namespace

int portLevelFuzz(int n) {
  const PortLevel base = sample();
  const std::string code = portLevelEncode(base);
  PortLevel back;
  std::string why;
  const bool round = !code.empty() && portLevelDecode(code, back, why) && portLevelEncode(back) == code;
  std::printf("[levels] round trip: %s (%d chars)%s%s\n", round ? "ok" : "FAILED", int(code.size()),
              why.empty() ? "" : ": ", why.c_str());
  int taken = 0, unsafe = 0;
  for (int i = 0; i < n; i++) {
    std::string bad = code;
    switch (next() % 6) {
    case 0: // characters changed
      for (int k = 0, m = 1 + int(next() % 4); k < m && bad.size() > 10; k++) {
        bad[9 + next() % (bad.size() - 9)] = "ABCxyz019-_"[next() % 11];
      }
      break;
    case 1: bad.resize(9 + next() % (bad.size() - 9)); break; // cut short
    case 2: { // random text
      bad.assign(next() % 300, ' ');
      for (char& c : bad) {
        c = char(32 + next() % 95);
      }
      if (next() % 2) {
        bad = "PCLEVEL1:" + bad;
      }
      break;
    }
    default: { // random bytes, packed and checked as a code's are: the reading and the checks have it
      std::vector<uint8_t> raw(8 + next() % 400);
      for (uint8_t& b : raw) {
        b = uint8_t(next());
      }
      if (next() % 2) {
        raw[0] = kVersion; // (past the version: the rest is what's read)
      }
      const unsigned crc = crc16(raw.data(), raw.size());
      raw.push_back(uint8_t(crc >> 8));
      raw.push_back(uint8_t(crc));
      uLongf len = compressBound(uLong(raw.size()));
      std::vector<uint8_t> packed(size_t(len) + 2);
      packed[0] = uint8_t(raw.size() >> 8);
      packed[1] = uint8_t(raw.size());
      compress2(packed.data() + 2, &len, raw.data(), uLong(raw.size()), 6);
      packed.resize(size_t(len) + 2);
      std::string text(packed.size() * 2 + 8, '\0');
      text.resize(size_t(portCode64Encode(packed.data(), int(packed.size()), text.data(), int(text.size()))));
      bad = std::string(kPrefix) + text;
      break;
    }
    }
    PortLevel got;
    std::string reason;
    if (portLevelDecode(bad, got, reason)) {
      taken++;
      unsafe += portLevelCheck(got).empty() ? 0 : 1;
    } else if (reason.empty()) {
      unsafe++; // (a refusal always says why)
    }
  }
  std::printf("[levels] fuzz: %d codes, %d refused, %d taken, %d unsafe\n", n, n - taken, taken, unsafe);
  std::fflush(stdout);
  return unsafe;
}
