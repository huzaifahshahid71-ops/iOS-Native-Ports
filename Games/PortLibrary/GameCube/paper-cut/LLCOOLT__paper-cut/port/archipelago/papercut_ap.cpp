// Paper Cut's own Archipelago world, the game side (papercut_ap.h). Written from Archipelago's network protocol
// documentation and Paper Cut's own code; the ids are papercut_ap_data.h's (tools/port/gen_papercut_ap.py).
#include "papercut_ap.h"

#include "ap_native_session.h"
#include "papercut_ap_data.h"
#include "ttyd_ap.h"
#include "port/ap_native.h"
#include "port/labs.h"
#include "port/mode_leave.h"
#include "port/practice.h"
#include "port/save_words.h"
#include "port/special_places.h"
#include "port/tr.h"

#include <SDL3/SDL.h>

#include <cmath>
#include <cstdint>
#include <string>

static_assert(int(PCAP_MODE) == int(PORT_PCAP_MODE) && int(PCAP_SPECIAL) == int(PORT_PCAP_SPECIAL) &&
                  int(PCAP_PM64) == int(PORT_PCAP_PM64) && int(PCAP_PIXL) == int(PORT_PCAP_PIXL) &&
                  int(PCAP_LUIGI) == int(PORT_PCAP_LUIGI),
              "the kinds: tools/port/gen_papercut_ap.py and port/include/port/ap_native.h");

namespace port_pcap {

namespace {

enum Goal { kShadowQueen = 0, kCredits = 1, kAchievements = 2 };

struct State {
  bool on = false;
  int goal = kShadowQueen;
  int goalCount = 0;
  unsigned gated = 0;       // 1 << PORT_PCAP_*: the kinds the slot's items open
  bool goalSent = false;
  std::set<int64_t> sent;   // locations sent (and the server's checked)
  int giveWait = 0;         // game frames before the next item (one notice at a time)
  uint32_t fullAt = UINT32_MAX;
  int scanWait = 0;         // game frames before the checks are looked at again
  unsigned key = 0;         // the slot (its seed's and slot's hash): the file it plays keeps it (portPcApBind)
  bool refusedTold = false; // the file in play is another slot's: said once (until a file of this slot's)
} s;

const PcApItem* itemById(int64_t id) {
  for (const PcApItem& i : kPcApItems) {
    if (i.id == id) return &i;
  }
  return nullptr;
}

// the slot as a file keeps it: FNV-1a of the seed's name and the slot's number (never 0: no slot)
unsigned slotKey(const std::string& seed, int slot) {
  uint32_t h = 2166136261u;
  const std::string text = seed + "/" + std::to_string(slot);
  for (unsigned char c : text) h = (h ^ c) * 16777619u;
  return h != 0 ? h : 1;
}

// an achievement done on this file: earned, or (with the achievements switched off, or the practice tools used
// since the file was loaded: nothing is earned then) its progress at its goal, as the game's memory says
bool achievementDone(const char* id) {
  const int i = portAchievementFind(id);
  if (i < 0) return false;
  if (portAchievementEarned(i) != nullptr) return true;
  int goal = 0;
  const int have = portAchievementProgress(i, &goal);
  return goal > 0 && have >= goal;
}

bool isUnlock(const PcApItem& i) {
  return i.kind == PCAP_MODE || i.kind == PCAP_SPECIAL || i.kind == PCAP_PM64 || i.kind == PCAP_PIXL ||
         i.kind == PCAP_LUIGI;
}

void giveItems(port_ap::Client& client, const std::vector<port_ap::NetworkItem>& items) {
  // the file's own count of the slot's items given (port/include/port/save_words.h's PCAP_RECEIVED: never the TTYD
  // slot's count, which a TTYD slot's file keeps)
  uint32_t index = portPcApReceived();
  if (s.giveWait > 0) s.giveWait--;
  if (index >= items.size() || s.giveWait > 0) return;
  const port_ap::NetworkItem& item = items[index];
  const PcApItem* row = itemById(item.item);
  if (row == nullptr) { // (the apworld is newer than this build's table)
    SDL_Log("archipelago: Paper Cut item %lld isn't one this build knows; passed over", (long long)item.item);
    portPcApSetReceived(index + 1);
    return;
  }
  // the server's name; with none (its DataPackage had no Paper Cut names) the pouch item's own, else the build's
  // row ("Mode: Boss rush"), never the bare id. Asked before the give (a progressive item's tier)
  int icon = PORT_ICON_AP;
  std::string name = port_ap_native::itemShown(client, item.item, row->rom, &icon);
  if (port_ap_native::unnamed(name, item.item)) {
    name = portTr(row->name);
  }
  if (isUnlock(*row)) {
    portPcApUnlock(row->kind, row->index);
  } else {
    if (!portApNativeCanGive()) return; // (Mario in the field with control: the pouch's give and its notice)
    if (row->rom <= 0 || !portApNativeGive(row->rom)) {
      if (s.fullAt != index) {
        s.fullAt = index;
        port_ap_native::notice(portTrf("No room for %s: it comes once there's room.", name.c_str()), icon);
      }
      s.giveWait = 120; // (2 s at 60 Hz)
      return;
    }
  }
  s.fullAt = UINT32_MAX;
  index++;
  portPcApSetReceived(index);
  s.giveWait = 42; // (0.7 s at 60 Hz: one notice at a time, readable)
  if (item.player != client.slot()) {
    port_ap_native::notice(portTrf("Received %s from %s.", name.c_str(), client.playerName(item.player).c_str()),
                           icon);
  } else {
    port_ap_native::notice(portTrf("Received %s.", name.c_str()), icon);
  }
  SDL_Log("archipelago: Paper Cut: gave %s (%u of %u)", row->name, index, unsigned(items.size()));
}

void checkLocations(port_ap::Client& client) {
  std::vector<int64_t> found;
  const int visiting = portSpecialVisiting();
  for (const PcApLocation& l : kPcApLocations) {
    if (s.sent.count(l.id) || !client.missingLocations().count(l.id)) continue;
    const bool done = l.kind == PCAP_LOC_ACHIEVEMENT ? achievementDone(l.tag) : visiting == l.index;
    if (done) {
      found.push_back(l.id);
      s.sent.insert(l.id);
      SDL_Log("archipelago: Paper Cut: checked %s", l.name);
    }
  }
  if (!found.empty()) client.checkLocations(found);
}

void checkGoal(port_ap::Client& client) {
  if (s.goalSent) return;
  bool done = false;
  if (s.goal == kShadowQueen) {
    done = achievementDone("chapter8");
  } else if (s.goal == kCredits) {
    done = achievementDone("credits");
  } else {
    int n = 0;
    for (const PcApLocation& l : kPcApLocations) {
      if (l.kind == PCAP_LOC_ACHIEVEMENT && (s.sent.count(l.id) || client.checkedLocations().count(l.id))) n++;
    }
    done = s.goalCount > 0 && n >= s.goalCount;
  }
  if (done) {
    s.goalSent = true;
    client.goal();
    SDL_Log("archipelago: Paper Cut: the goal is reached");
  }
}

} // namespace

bool on() { return s.on; }

void reset() { s = State{}; }

void connected(port_ap::Client& client, const port_json::Json& slotData, const std::set<int64_t>& checked) {
  s = State{};
  s.on = true;
  s.sent = checked;
  s.key = slotKey(client.seedName(), client.slot());
  // a whole number the slot data gives, or otherwise (missing, not a number, NaN, a fraction or out of int's
  // range: a double cast to int there is undefined)
  auto num = [&](const char* key, int otherwise) {
    const port_json::Json* v = slotData.get(key);
    if (v == nullptr || v->type != port_json::Json::Number || !std::isfinite(v->n) || v->n < -1e9 || v->n > 1e9 ||
        v->n != std::floor(v->n)) {
      return otherwise;
    }
    return int(v->n);
  };
  s.goal = num("goal", kShadowQueen);
  s.goalCount = num("achievement_goal", 0);
  int achievements = 0;
  for (const PcApLocation& l : kPcApLocations) {
    if (l.kind == PCAP_LOC_ACHIEVEMENT) achievements++;
  }
  // (a goal this build can't finish is never taken silently: the slot plays to the Shadow Queen instead, said)
  if (s.goal != kShadowQueen && s.goal != kCredits && s.goal != kAchievements) {
    SDL_Log("archipelago: Paper Cut: the slot's goal %d isn't one this build knows: the Shadow Queen instead",
            s.goal);
    port_ap_native::notice(portTrf("This slot's goal isn't one this version knows: beat the Shadow Queen instead."));
    s.goal = kShadowQueen;
    s.goalCount = 0;
  } else if (s.goal == kAchievements && (s.goalCount <= 0 || achievements == 0)) {
    SDL_Log("archipelago: Paper Cut: the slot's achievement goal (%d) can't be reached: the Shadow Queen instead",
            s.goalCount);
    port_ap_native::notice(portTrf("This slot's achievement goal can't be reached: beat the Shadow Queen instead."));
    s.goal = kShadowQueen;
    s.goalCount = 0;
  } else if (s.goal == kAchievements && s.goalCount > achievements) {
    SDL_Log("archipelago: Paper Cut: the slot's achievement goal (%d) is more than this build has (%d): all of them",
            s.goalCount, achievements);
    port_ap_native::notice(portTrf("This slot's goal asks for more achievements than this version has: %d instead.",
                                   achievements));
    s.goalCount = achievements;
  }
  if (num("modes_as_items", 1)) s.gated |= 1u << PORT_PCAP_MODE;
  if (num("special_places", 1)) s.gated |= 1u << PORT_PCAP_SPECIAL;
  if (num("paper_mario_64", 0)) s.gated |= 1u << PORT_PCAP_PM64;
  if (num("super_paper_mario", 0)) s.gated |= 1u << PORT_PCAP_PIXL;
  if (num("luigis_partners", 0)) s.gated |= 1u << PORT_PCAP_LUIGI;
  const int tables = int(sizeof(kPcApItems) / sizeof(kPcApItems[0])) * 1000 +
                     int(sizeof(kPcApLocations) / sizeof(kPcApLocations[0]));
  if (num("tables", tables) != tables) {
    SDL_Log("archipelago: Paper Cut: the slot's apworld has other tables than this build's (%d, %d here): its "
            "newer items and checks are passed over",
            num("tables", 0), tables);
  }
  SDL_Log("archipelago: Paper Cut's own world: goal %d (%d), gated kinds 0x%X, %d checked", s.goal, s.goalCount,
          s.gated, int(checked.size()));
  (void)client;
}

void frame(port_ap::Client& client, const std::vector<port_ap::NetworkItem>& items) {
  if (!s.on || !portApInFile()) return;
  // Only a file this slot plays: one no slot played yet becomes its own; a file of another slot's (another Paper Cut
  // slot's, a TTYD slot's) is never marked, filled or checked from (its own slot's items and gates are its own)
  if (!portPcApBind(s.key)) {
    if (!s.refusedTold) {
      s.refusedTold = true;
      SDL_Log("archipelago: Paper Cut: the file in play is another slot's: nothing given or checked on it");
      port_ap_native::notice(portTrf("This file plays another Archipelago slot: load this slot's file or start a "
                                     "new one."));
    }
    return;
  }
  s.refusedTold = false;
  portPcApMarkFile(s.gated); // (the file in play is this slot's: its gates hold, connected or not, from now on)
  if (portModeLeaveLabel() == nullptr) giveItems(client, items); // (a mode's run lends its own pouch: items wait)
  if (portModeLeaveLabel() == nullptr) portPcApLuigiFrame();      // (a Luigi's partner found joins once he can)
  if (s.scanWait > 0) {
    s.scanWait--;
    return;
  }
  s.scanWait = 30; // (twice a second: an achievement's check needs no frame of its own)
  checkLocations(client);
  checkGoal(client);
}

} // namespace port_pcap
