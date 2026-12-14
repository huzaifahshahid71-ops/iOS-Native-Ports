// Where the game's things are (port/include/port/game_tables.h): the randomizer's generated tables read as the
// game itself has them (each location's vanilla item, each battle group's units), for the album, the Tattle
// heads-up and the field studies. No settings of its own; here as the one C++ place that has the tables'
// version macros and links into every build with the Start menu.
#include "port/game_tables.h"

#include "../../archipelago/ttyd_ap_data.h"
#include "../../archipelago/ttyd_ap_enemies.h"

#include <cstdio>
#include <cstring>

namespace {

constexpr int kLocations = int(sizeof(kTtydApLocations) / sizeof(kTtydApLocations[0]));
constexpr int kEncounters = int(sizeof(kTtydApEncounters) / sizeof(kTtydApEncounters[0]));
constexpr int kBosses = int(sizeof(kTtydApBosses) / sizeof(kTtydApBosses[0]));

// the location's own way of giving its item, from the symbol of the place the item sits in the area's code
int kindOf(const TtydApLocation& l) {
  if (l.flags & TTYD_AP_SHOP) {
    return PORT_WHERE_SHOP;
  }
  if (l.count == 0) {
    return PORT_WHERE_FOUND;
  }
  const char* s = kTtydApTargets[l.first].name;
  const char* at = std::strstr(s, "::");
  s = at != nullptr ? at + 2 : s;
  if (std::strstr(s, "goods") != nullptr) {
    return PORT_WHERE_SHOP;
  }
  if (std::strstr(s, "box") != nullptr || std::strstr(s, "treasure") != nullptr) {
    return PORT_WHERE_CHEST;
  }
  if (std::strstr(s, "kusa") != nullptr || std::strstr(s, "ueki") != nullptr || std::strstr(s, "ki_data") != nullptr ||
    std::strstr(s, "yashi") != nullptr) {
    return PORT_WHERE_PLANT;
  }
  if (std::strstr(s, "talk") != nullptr || std::strstr(s, "_dt") != nullptr || std::strstr(s, "catch") != nullptr) {
    return PORT_WHERE_GIFT;
  }
  return PORT_WHERE_FOUND;
}

bool usable(const TtydApLocation& l, int item) {
  return l.vanilla == item && l.name != nullptr && l.name[0] != '\0' && !(l.flags & TTYD_AP_TATTLE);
}

bool inGroup(const uint8_t* ids, int count, int unit) {
  for (int k = 0; k < count && k < TTYD_AP_ENEMY_MAX_UNITS; k++) {
    if (ids[k] == unit) {
      return true;
    }
  }
  return false;
}

} // namespace

extern "C" {

int portItemWhereCount(int item) {
  int n = 0;
  for (int i = 0; i < kLocations; i++) {
    n += usable(kTtydApLocations[i], item) ? 1 : 0;
  }
  return n;
}

int portItemWhereAt(int item, int n, PortItemWhere* out) {
  for (int i = 0; i < kLocations; i++) {
    const TtydApLocation& l = kTtydApLocations[i];
    if (!usable(l, item) || n-- > 0) {
      continue;
    }
    static char sRegion[8][96]; // (the room's name: the location's up to its ':'; a few kept for the callers)
    static int sNext;
    char* region = sRegion[sNext++ % 8];
    const char* colon = std::strchr(l.name, ':');
    const size_t len = colon != nullptr ? size_t(colon - l.name) : std::strlen(l.name);
    std::snprintf(region, sizeof(sRegion[0]), "%.*s", int(len < 95 ? len : 95), l.name);
    out->region = region;
    out->area[0] = '\0';
    if (l.count > 0) {
      const TtydApTarget& t = kTtydApTargets[l.first];
      const char* a = t.area != nullptr && t.area[0] != '\0' ? t.area : nullptr;
      if (a == nullptr && std::strstr(t.name, "::") != nullptr && std::strlen(t.name) > 3 && t.name[3] == '_') {
        a = t.name; // (the room's own name: "tik_00::goods_list")
      }
      if (a != nullptr) {
        std::snprintf(out->area, sizeof(out->area), "%.3s", a);
      }
    }
    out->kind = kindOf(l);
    // (a shop's flag is the randomizer's own, never the game's: a purchase sets nothing)
    out->flagKind = out->kind == PORT_WHERE_SHOP ? -1 : l.gswType;
    out->flagIndex = l.gswOffset;
    out->flagValue = l.gswValue;
    return 1;
  }
  return 0;
}

int portEnemyOneTime(int unit) {
  if (unit <= 0) {
    return 0;
  }
  for (int b = 0; b < kBosses; b++) {
    if (inGroup(kTtydApBosses[b].ids, kTtydApBosses[b].count, unit)) {
      return 1;
    }
  }
  for (int e = 0; e < kEncounters; e++) {
    const TtydApEncounter& c = kTtydApEncounters[e];
    if (inGroup(c.ids, c.count, unit) && std::strcmp(c.rel, "tou") != 0) {
      return 0; // (an ordinary fight somewhere: met again)
    }
  }
  // (the Glitz Pit's ring alone, or no ordinary fight at all: a boss's partner, a part of one)
  return 1;
}

const char* portEnemyFightArea(int unit) {
  const char* ring = nullptr;
  const char* pit = nullptr;
  if (unit <= 0) {
    return nullptr;
  }
  for (int e = 0; e < kEncounters; e++) {
    const TtydApEncounter& c = kTtydApEncounters[e];
    if (!inGroup(c.ids, c.count, unit)) {
      continue;
    }
    if (std::strcmp(c.rel, "tou") == 0) {
      ring = ring != nullptr ? ring : c.rel;
    } else if (std::strcmp(c.rel, "jon") == 0) {
      pit = pit != nullptr ? pit : c.rel;
    } else {
      return c.rel; // (the field's first: its own area's table)
    }
  }
  return ring != nullptr ? ring : pit;
}

} // extern "C"
