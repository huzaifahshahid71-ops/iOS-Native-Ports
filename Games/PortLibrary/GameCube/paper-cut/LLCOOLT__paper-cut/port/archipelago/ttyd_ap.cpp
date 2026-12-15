// Archipelago for TTYD (port/archipelago/ttyd_ap.h).
//
// After the TTYD apworld (github.com/jamesbrq/ArchipelagoTTYD, MIT License,
// Copyright (c) 2025 jamesbrq): its patcher (Rom.py: the options block, the
// item placements and their rules, the seed's files) and its client
// (TTYDClient.py: the received-item mailbox, the flag ring, location checks,
// DeathLink, the goal), here applied to the PC build directly instead of a
// disc image and Dolphin's memory. Where the GameCube kept a value big-endian
// in memory the TTYD AP mod reads, the PC keeps it native (the mod, ported,
// reads it natively).
#include "ttyd_ap.h"
#include "ttyd_ap_data.h"
#include "ap_client.h"
#include "ap_enemies.h"
#include "ap_native_session.h"
#include "papercut_ap.h"
#include "papercut_ap_data.h"
#include "../settings/file_util.h"
#include "port/mode_leave.h"
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/ap_native.h"
#include "port/tr.h"
#include "rando_gen.h"
#include "ttyd_rando.h"
#include "port/open_world.h"
#include "port/pm64.h"
#include "port/move_items.h"
#include "port/save_files.h"
#include "port/save_words.h"
#include "port/settings.h"

#include "port/json.h"
#include "port/mods.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <deque>
#include <map>
#include <memory>
#include <random>
#include <set>
#include <string>
#include <vector>

extern "C" uint32_t portGcLowMem[]; // port/src/aurora/sdk_aurora.c

using port_json::Json;

namespace {

constexpr const char* kGame = "Paper Mario: The Thousand-Year Door";
constexpr int kRemoteItem = 0x71; // another world's item, or a remote one
constexpr uint8_t kSeedKey[16] = {0xA5, 0x1C, 0x7E, 0x33, 0xC9, 0x58, 0xE2, 0x0F,
                                  0x96, 0x41, 0xDB, 0x6A, 0x24, 0xB7, 0x5D, 0xF0}; // Data.py's SEED_OBFUSCATION_KEY

// GameCube low memory (portGcLowMem), as the mod uses it
constexpr uint32_t kReceivedLength = 0x0FFC;     // u32: a batch waiting
constexpr uint32_t kReceivedItems = 0x1000;      // u16 x 15
constexpr uint32_t kProtocol = 0x31F8;           // u32
constexpr uint32_t kSaveLoaded = 0x3228;         // u8
constexpr uint32_t kKillMario = 0x323F;          // u8: a DeathLink in
constexpr uint32_t kMarioDied = 0x3240;          // u8: a death out
constexpr uint32_t kStarCount = 0x323B;          // u8
constexpr uint32_t kFlagRing = 0x4600;           // u16 head, u16 tail, u16 x 64
constexpr uint32_t kSenderRing = 0x4700;         // 16 x 16 bytes
constexpr int kFlagRingCapacity = 64;
// GSWs the mod keeps (port/include/port/save_words.h: every port feature's words)
constexpr int kReceivedIndexGsw = PORT_GSW_AP_RECEIVED_FIRST; // u32 in GSW bytes 1792..1795
constexpr int kDirtyGsw = PORT_GSW_AP_DIRTY_FIRST;            // 1696
constexpr int kDirtyItemReplay = 0x10;
constexpr int kGoalGsw = PORT_GSW_AP_LOCATIONS_FIRST + 8;     // 1708: the goal's count (goal 1)
constexpr int kRecipeFlagFirst = 6400, kRecipeFlagLast = 6456; // the recipes cooked (goal 4)
constexpr int kEverObtainedFlagBase = PORT_GSWF_AP_EVER_FIRST; // 6600 + the item's id
constexpr int kCounterGsw = PORT_GSW_AP_COUNTERS_FIRST;       // 1801..1805
const std::map<int, int> kEverObtainedCounters = {
    {125, kCounterGsw}, {38, kCounterGsw + 1}, {12, kCounterGsw + 2}, {46, kCounterGsw + 3}, {73, kCounterGsw + 4}};
static_assert(kReceivedIndexGsw + 3 <= PORT_GSW_AP_RECEIVED_LAST && kCounterGsw + 4 <= PORT_GSW_AP_COUNTERS_LAST &&
                  kGoalGsw <= PORT_GSW_AP_LOCATIONS_LAST && kRecipeFlagFirst >= PORT_GSWF_AP_LOCATIONS_FIRST &&
                  kRecipeFlagLast <= PORT_GSWF_AP_LOCATIONS_LAST && kEverObtainedFlagBase + 255 <= PORT_GSWF_AP_EVER_LAST,
              "the AP mod's words: port/include/port/save_words.h");

uint8_t* low(uint32_t offset) { return reinterpret_cast<uint8_t*>(portGcLowMem) + offset; }
template <typename T>
T& lowAs(uint32_t offset) {
  return *reinterpret_cast<T*>(low(offset));
}

const TtydApItem* itemById(int64_t id) {
  for (const TtydApItem& i : kTtydApItems) {
    if (i.id == id) return &i;
  }
  return nullptr;
}

const TtydApLocation* locationById(int64_t id) {
  for (const TtydApLocation& l : kTtydApLocations) {
    if (l.id == id) return &l;
  }
  return nullptr;
}

const TtydApLocation* locationByName(const std::string& name) {
  for (const TtydApLocation& l : kTtydApLocations) {
    if (name == l.name) return &l;
  }
  return nullptr;
}

std::string sUserPath;
std::string sSettingsPath;

// --- the seed ---
struct Seed {
  bool loaded = false;
  bool builtIn = false; // the built-in randomizer's (ttyd_rando.h), not an .apttyd
  std::string file, error;
  Json options;
  std::string seedName, playerName;
  int player = 0;
  // location name -> (item id, player, price); fallback: location -> item id
  std::map<std::string, std::tuple<int64_t, int, int>> placements;
  std::map<std::string, int64_t> fallbacks;
  std::vector<uint8_t> enemiesBin, bossesBin; // the seed file's lineups (the enemy and boss randomizers)
} sSeed;

int option(const char* key, int fallback) {
  const Json* v = sSeed.options.get(key);
  return v != nullptr && v->type == Json::Number ? int(v->n) : v != nullptr && v->type == Json::Bool ? int(v->b) : fallback;
}

// An option of the seed's: the seed file's options.json key, or (a server's seed, whose options are the
// slot data) the slot data's own name for it where the apworld names it otherwise
int optionOr(const char* key, const char* slotKey, int fallback) {
  const int v = option(key, INT32_MIN);
  return v != INT32_MIN ? v : slotKey != nullptr ? option(slotKey, fallback) : fallback;
}

bool readJson(const std::string& member, Json& out) {
  std::vector<uint8_t> bytes;
  std::string why;
  return portModsReadZip(sSeed.file, member, bytes) && port_json::parseJson(bytes, out, why);
}

// Rom.py's _is_infinitely_repurchasable
bool repurchasable(int rom, int limitMode, int cls) {
  switch (limitMode) {
  case 3: return false;           // limited
  case 0: return cls != 1;        // infinite: all but progression
  case 1: return rom >= 0x80 && rom <= 0xEB;  // consumables and recipes
  case 2: return rom >= 0xF0 && rom <= 0x148; // badges
  }
  return false;
}

bool modInstalled(); // (below)

// The game's item the apworld's rom id is without the mod: its Battle Trunk Pack's 0x51 is the game's
// Briefcase (which the apworld's own Briefcase, 0x150, gives), so the pack is an unused key item here
// (port/include/port/ap_native.h)
int nativeRom(int rom) { return rom == PORT_AP_ROM_TRUNK_PACK && !modInstalled() ? PORT_AP_TRUNK_PACK_HELD : rom; }

// The rom id a placement gives (Rom.py's patch_items)
int romIdOf(const TtydApLocation& loc, int64_t item, int player) {
  if (player != sSeed.player) {
    return kRemoteItem;
  }
  const TtydApItem* it = itemById(item);
  int rom = it != nullptr ? nativeRom(it->romId) : 0;
  if (option("remote_items", 0) == 1 && rom != 0) {
    const bool shop = (loc.flags & TTYD_AP_SHOP) != 0;
    if (!(shop && repurchasable(rom, option("shop_purchase_limit", 1), it->cls))) {
      rom = kRemoteItem;
    }
  }
  return rom;
}

// A value into a target: a script word (EvtWord), a table's s32, or a u16
// of the mod's low-memory tables.
void writeTarget(const TtydApTarget& t, int value) {
  if (t.kind == TTYD_AP_LOWMEM) {
    if (t.width == 2) {
      lowAs<uint16_t>(t.offset) = uint16_t(value);
    } else {
      lowAs<uint32_t>(t.offset) = uint32_t(value);
    }
    return;
  }
  if (t.name[0] == '\0') return; // (not placed on this version: kTtydApUnmapped)
  std::string why;
  uint8_t* base = static_cast<uint8_t*>(portModsGameAddress(t.name, why));
  if (base == nullptr) {
    SDL_Log("archipelago: %s: %s", t.name, why.c_str());
    return;
  }
  if (t.kind == TTYD_AP_SCRIPT) {
    *reinterpret_cast<intptr_t*>(base + t.offset) = value;
  } else {
    *reinterpret_cast<int32_t*>(base + t.offset) = value;
  }
}

// A target's value now (a script word or a table's s32); false when it isn't in this build
bool readTarget(const TtydApTarget& t, long long& value) {
  if (t.kind == TTYD_AP_LOWMEM || t.name[0] == '\0') return false;
  std::string why;
  const uint8_t* base = static_cast<const uint8_t*>(portModsGameAddress(t.name, why));
  if (base == nullptr) return false;
  value = t.kind == TTYD_AP_SCRIPT ? (long long)*reinterpret_cast<const intptr_t*>(base + t.offset)
                                   : (long long)*reinterpret_cast<const int32_t*>(base + t.offset);
  return true;
}

// Without the TTYD AP mod (docs/ARCHIPELAGO.md) only a place that holds the game's own item there
// (or the seed's, written before) gets the seed's item: a word the mod's own code reads otherwise
// is left as the disc has it, and that location's item comes from the server. The locations
// placed so, whose items the game gives itself.
bool sNativePlace;
std::set<int64_t> sNativePlaced;

// Whether a target may take an item: a script word only when the game's own script has an item
// there (ttyd_rando::scriptWordIsItem). The apworld points some places at words the TTYD AP mod's
// reworked scenes read; in the game's own script they are something else (Goombella's joining
// scene's camera curve: an item id there made the camera call it as a function, a crash right after
// the opening). Those stay as the disc has them; the server still sends their items.
// Both ways of playing ask it first, with the mod and without (the "any order, no mod" Lab): without
// the mod a word was taken when it held the game's own item or the seed's, and Mayor Dour's trouble
// pays 30 coins (evt_sub_get_coin's count, 30: Card Key 2's id), so a seed's Card Key 2 there was
// "placed" in that count and taken for an item the game gives itself there (givenInGame); the same
// for Vivian's joining scene's word (6: Progressive Boots).
bool takesItem(const TtydApLocation& loc, const TtydApTarget& t) {
  if (t.kind != TTYD_AP_SCRIPT || t.price || t.name[0] == '\0') return true;
  std::string why;
  const uint8_t* base = static_cast<const uint8_t*>(portModsGameAddress(t.name, why));
  if (base == nullptr) return true; // (writeTarget logs it)
  const long long now = (long long)*reinterpret_cast<const intptr_t*>(base + t.offset);
  if (ttyd_rando::scriptWordIsItem(loc, now)) return true;
  // the apworld's Briefcase (its own item, 0x150) where the game's scene hands over the game's (Zip Toad's catch,
  // rsh_02's evt_toron_catch2): the game's item there, so the seed's goes in its place (0x150 itself is given
  // as the game's Briefcase: ap_native_game_pc.c's special)
  if (loc.vanilla == PORT_AP_ROM_BRIEFCASE && now == PORT_AP_BRIEFCASE_GAME) return true;
  static std::set<std::string> told;
  if (told.insert(loc.name).second) {
    SDL_Log("archipelago: %s: %s+0x%X holds %lld, not an item: left as the game has it", loc.name, t.name,
            unsigned(t.offset), now);
  }
  return false;
}

bool modInstalled(); // (below)

bool isScenePlace(const char* name);        // (below: kScenePlaces)
bool locationDone(const TtydApLocation& l); // (below)
bool inPrologue();                          // (below: the prologue's way to the door)
constexpr int kPrologueEnd = 21; // STORY_STG0_19_BLOOPER_BATTLE: the open world begins after the prologue
constexpr const char* kPrologueKey = "Rogueport Sewers Black Key Room: Black Key";
constexpr const char* kPrologueChest = "Rogueport Sewers Black Chest Room: Plane Mode";
constexpr int kGswfBlackChestOpened = 1352; // GSWF_TIK19_BLACK_CHEST_OPENED

// The seed's items in an area's data (nullptr: the DOL's, at start)
void place(const char* area) {
  int written = 0, kept = 0;
  for (const auto& [name, p] : sSeed.placements) {
    const TtydApLocation* loc = locationByName(name);
    if (loc == nullptr) continue;
    // a scene's place given already by the apworld's rule (apScenePlaces): its scene, if it plays after all,
    // gives the game's own item, which its story goes on with
    if (sNativePlace && area != nullptr && isScenePlace(loc->name) && locationDone(*loc)) continue;
    // the prologue's Black Key, the game's own while the prologue lasts (inPrologue: the way to the door)
    if (sNativePlace && area != nullptr && inPrologue() && std::strcmp(loc->name, kPrologueKey) == 0) {
      SDL_Log("archipelago: %s: the game's own while the prologue lasts (its black chest, the way to the door)",
              loc->name);
      continue;
    }
    const auto [item, player, price] = p;
    const int rom = romIdOf(*loc, item, player);
    if (area == nullptr && (loc->flags & TTYD_AP_TATTLE)) {
      // the tattle table, by unit (Rom.py: 0xB00 + 2 * (unit - 1))
      for (const TtydApTattle& t : kTtydApTattles) {
        if (t.location == loc->id) {
          lowAs<uint16_t>(0x3B00 + (t.unit - 1) * 2) = uint16_t(rom);
        }
      }
      continue;
    }
    for (int i = loc->first; i < loc->first + loc->count; i++) {
      const TtydApTarget& t = kTtydApTargets[i];
      if (area == nullptr ? t.area[0] != '\0' : strcmp(t.area, area) != 0) continue;
      if (!takesItem(*loc, t)) continue; // (with the mod or without: never a word that isn't an item)
      if (sNativePlace && !t.price && t.kind != TTYD_AP_LOWMEM) {
        long long now = 0;
        // a script's word takesItem passed is the game's item there (another numbered key, a coin, a Shine
        // Sprite block's empty word: scriptWordIsItem), as Paper Cut's open world writes it; a table's only
        // when it holds the game's own item
        if (!readTarget(t, now) || (t.kind != TTYD_AP_SCRIPT && now != loc->vanilla && now != rom)) {
          kept++;
          continue;
        }
        sNativePlaced.insert(loc->id);
      }
      if (area != nullptr && t.kind == TTYD_AP_SCRIPT && !t.price && loc->gswType == 1 &&
          loc->gswOffset >= PORT_GSWF_AP_LOCATIONS_FIRST && loc->gswOffset <= PORT_GSWF_AP_LOCATIONS_LAST &&
          rom != kRemoteItem && !modInstalled()) {
        // a place the game gives anew (a bush's leaf each visit), which the mod makes once by its own
        // flag: without the mod, the game's side does (GitHub #106; port/include/port/ap_native.h). Not
        // another world's item (0x71 puts nothing in the pouch): a place whose flag the server already set
        // keeps giving that, never the disc's item
        std::string why;
        if (uint8_t* base = static_cast<uint8_t*>(portModsGameAddress(t.name, why))) {
          const intptr_t* word = reinterpret_cast<const intptr_t*>(base + t.offset);
          if (*word != rom) portApOnceAdd(area, word, loc->gswOffset, rom, int(*word));
        }
      }
      if (area != nullptr && t.kind == TTYD_AP_DATA && !t.price && (loc->flags & TTYD_AP_SHOP) && loc->gswType == 1 &&
          loc->gswOffset >= PORT_GSWF_AP_LOCATIONS_FIRST && loc->gswOffset <= PORT_GSWF_AP_LOCATIONS_LAST &&
          !modInstalled()) {
        // a shop's shelf sells its item again and again: a one-off one there (Rom.py's
        // _is_infinitely_repurchasable says no; another world's always) is sold out once bought, as the
        // mod has it (GitHub #106; evt_shop.c asks portApOnceSoldOut)
        const TtydApItem* it = itemById(item);
        if (rom == kRemoteItem || it == nullptr || !repurchasable(rom, option("shop_purchase_limit", 1), it->cls)) {
          std::string why;
          if (uint8_t* base = static_cast<uint8_t*>(portModsGameAddress(t.name, why))) {
            const int32_t* word = reinterpret_cast<const int32_t*>(base + t.offset);
            portApOnceAdd(area, word, loc->gswOffset, rom, int(*word));
          }
        }
      }
      writeTarget(t, t.price ? (rom == kRemoteItem ? 20 : price) : rom);
      written++;
    }
  }
  if (kept) {
    SDL_Log("archipelago: %s: %d places left as they are (the TTYD AP mod's)", area != nullptr ? area : "the DOL's tables",
            kept);
  }
  for (const auto& [name, item] : sSeed.fallbacks) {
    const TtydApLocation* loc = locationByName(name);
    const TtydApItem* it = itemById(item);
    if (loc == nullptr || it == nullptr) continue;
    for (int i = loc->first; i < loc->first + loc->count; i++) {
      const TtydApTarget& t = kTtydApTargets[i];
      if (t.price || (area == nullptr ? t.area[0] != '\0' : strcmp(t.area, area) != 0)) continue;
      if (!takesItem(*loc, t)) continue;
      long long now = 0;
      if (sNativePlace && t.kind != TTYD_AP_LOWMEM &&
          (!readTarget(t, now) || (now != loc->vanilla && now != it->romId))) {
        continue;
      }
      writeTarget(t, it->romId);
      written++;
    }
  }
  if (written) {
    SDL_Log("archipelago: %s: %d placements", area != nullptr ? area : "the DOL's tables", written);
  }
}

// Rom.py's patch_mod: the options block the mod reads (RAM 0x800031F8...),
// native where it was big-endian
void writeOptions() {
  lowAs<uint32_t>(kProtocol) = 3;
  const std::string name = sSeed.playerName.substr(0, 0x10);
  *low(0x31FF) = uint8_t(name.size());
  memcpy(low(0x3200), name.data(), name.size());
  for (int i = 0; i < 16; i++) {
    *low(0x3210 + i) = uint8_t((i < int(sSeed.seedName.size()) ? sSeed.seedName[i] : 0) ^ kSeedKey[i]);
  }
  struct Byte {
    uint32_t at;
    const char* key;
    int fallback;
  };
  static const Byte kBytes[] = {
      {0x3220, "palace_stars", 7},        {0x3221, "starting_partner", 1},   {0x3222, "yoshi_color", 0},
      {0x3229, "palace_skip", 0},         {0x322A, "westside", 0},           {0x322B, "peekaboo", 0},
      {0x322C, "intermissions", 0},       {0x322D, "starting_hp", 10},       {0x322E, "starting_fp", 5},
      {0x322F, "starting_bp", 3},         {0x3230, "full_run_bar", 0},       {0x3238, "tattlesanity", 0},
      {0x3239, "fast_travel", 0},         {0x323A, "succeed_conditions", 0}, {0x323C, "cutscene_skip", 0},
      {0x323D, "remote_items", 0},        {0x323E, "starting_level", 1},     {0x3241, "music", 0},
      {0x3242, "block_visibility", 1},    {0x3243, "first_attack", 0},       {0x3248, "goal_stars", 7},
      {0x3249, "goal", 1},                {0x324A, "star_shuffle", 1},       {0x324B, "dazzle_rewards", 3},
      {0x324D, "shop_purchase_limit", 1}, {0x324E, "grubba_bribe_direction", 2}, {0x324F, "grubba_bribe_cost", 20},
      {0x3250, "blue_pipe_toggle", 1},    {0x3251, "enemy_randomizer", 0},   {0x3252, "enemy_stat_scaling", 0},
      {0x3258, "badge_bp", 0},            {0x3259, "badge_fp", 0},           {0x325A, "partner_fp", 0},
      {0x325B, "boss_randomizer", 0},     {0x3280, "boss_stat_scaling", 0},  {0x3282, "moon_speed", 0},
      {0x3283, "troubles", 0},            {0x3284, "boss_scaling_nerfs", 0}, {0x3285, "cooksanity", 0},
      {0x3286, "goal_recipes_range", 0},  {0x3287, "epilogue_skip", 0},      {0x328C, "rta_timer", 1},
      {0x328D, "in_game_tracker", 1},     {0x328E, "mirror_mode", 0},        {0x328F, "panel_hints", 0},
  };
  for (const Byte& b : kBytes) {
    *low(b.at) = uint8_t(option(b.key, b.fallback));
  }
  *low(0x3223) = 1;
  *low(0x3281) = 0; // not "console mode": the PC has the memory
  // the Yoshi name's address (a pointer the mod follows), and the name
  lowAs<uint32_t>(0x3224) = 0x80003260; // the mod's code turns it into portGcLowMem's (TTYD_GC_ADDR)
  std::string yoshi = "Yoshi";
  if (const Json* y = sSeed.options.get("yoshi_name"); y != nullptr && y->type == Json::String) yoshi = y->s;
  yoshi = yoshi.substr(0, 8);
  memset(low(0x3260), 0, 9);
  memcpy(low(0x3260), yoshi.data(), yoshi.size());
  if (const Json* chapters = sSeed.options.get("required_chapters"); chapters != nullptr) {
    uint32_t at = 0x3231; // (seven bytes, 0x3231..0x3237: a seed file's longer list stops there)
    for (const Json& c : chapters->items) {
      if (at > 0x3237) break;
      *low(at++) = uint8_t(c.n);
    }
  }
  std::mt19937 rng(uint32_t(option("seed", 0) + option("player", 0)));
  for (int i = 0; i < 4; i++) *low(0x3244 + i) = uint8_t(rng());
  const int64_t generated = option("generation_time", int(std::time(nullptr)));
  lowAs<uint32_t>(0x3288) = uint32_t(std::max<int64_t>(0, generated - 946684800));
  lowAs<uint16_t>(0x3290) = uint16_t(option("experience_multiplier", 1));
}

// sell prices under every AP shop's buy price (Rom.py: never raised)
void lowerSellPrices() {
  // the apworld's item_prices are the shops' buy prices of placed items: the
  // seed's own prices here
  std::map<int, int> buy;
  for (const auto& [name, p] : sSeed.placements) {
    const TtydApLocation* loc = locationByName(name);
    const auto [item, player, price] = p;
    const TtydApItem* it = itemById(item);
    if (loc == nullptr || it == nullptr || !(loc->flags & TTYD_AP_SHOP) || player != sSeed.player) continue;
    if (it->romId >= 0x80 && it->romId <= 0x148 && price > 0) {
      buy[it->romId] = buy.count(it->romId) ? std::min(buy[it->romId], price) : price;
    }
  }
  for (const auto& [rom, price] : buy) {
    const int sell = std::max(1, std::min(portApSellPrice(rom), price / 2));
    if (sell < portApSellPrice(rom)) portApSetSellPrice(rom, sell);
  }
}

// The mod's own messages (msg/US/mod.txt), which the patcher takes from the
// apworld rather than the seed: from the installed ttyd.apworld, if there is
// one ($TTYD_APWORLD_FILE, beside the seed, or Archipelago's custom_worlds).
void loadApworldFiles(const std::string& seed) {
  std::vector<std::string> worlds;
  if (const char* env = getenv("TTYD_APWORLD_FILE")) worlds.push_back(env);
  const size_t slash = seed.find_last_of("/\\");
  worlds.push_back((slash == std::string::npos ? std::string() : seed.substr(0, slash + 1)) + "ttyd.apworld");
#ifdef _WIN32
  if (const char* pd = getenv("ProgramData")) worlds.push_back(std::string(pd) + "\\Archipelago\\custom_worlds\\ttyd.apworld");
#endif
  if (const char* home = getenv("HOME")) worlds.push_back(std::string(home) + "/Archipelago/custom_worlds/ttyd.apworld");
  for (const std::string& world : worlds) {
    std::vector<uint8_t> bytes;
    if (portModsReadZip(world, "ttyd/data/mod.txt", bytes) || portModsReadZip(world, "data/mod.txt", bytes)) {
      bytes.resize((bytes.size() + 31) & ~size_t(31));
      portModsSetHostFile("/msg/US/mod.txt", bytes.data(), bytes.size());
      SDL_Log("archipelago: the mod's messages from %s", world.c_str());
      return;
    }
  }
}

bool loadSeed(const std::string& file) {
  sSeed = Seed{};
  sSeed.file = file;
  apEnemiesOff();
  if (!readJson("options.json", sSeed.options)) {
    sSeed.error = "can't read " + file + " (options.json)";
    return false;
  }
  sSeed.seedName = sSeed.options.str("seed_name");
  sSeed.playerName = sSeed.options.str("player_name");
  sSeed.player = option("player", 0);
  Json locations, fallbacks;
  if (readJson("locations.json", locations)) {
    for (const auto& [name, v] : locations.fields) {
      if (v.items.size() >= 3) {
        sSeed.placements[name] = {int64_t(v.items[0].n), int(v.items[1].n), int(v.items[2].n)};
      }
    }
  }
  if (readJson("fallback_locations.json", fallbacks)) {
    for (const auto& [name, v] : fallbacks.fields) sSeed.fallbacks[name] = int64_t(v.n);
  }
  // the seed's files, where the patcher puts them on the disc
  static const std::pair<const char*, const char*> kFiles[] = {
      {"enemies.bin", "/mod/enemies.bin"}, {"bosses.bin", "/mod/bosses.bin"},
      {"tracker.bin", "/mod/tracker.bin"}, {"desc.txt", "/msg/US/desc.txt"}};
  for (const auto& [member, disc] : kFiles) {
    std::vector<uint8_t> bytes;
    if (portModsReadZip(file, member, bytes)) {
      if (std::strcmp(member, "enemies.bin") == 0) sSeed.enemiesBin = bytes;
      if (std::strcmp(member, "bosses.bin") == 0) sSeed.bossesBin = bytes;
      bytes.resize((bytes.size() + 31) & ~size_t(31)); // read in 32-byte units, as from the disc
      portModsSetHostFile(disc, bytes.data(), bytes.size());
    }
  }
  loadApworldFiles(file);
  sSeed.loaded = true;
  return true;
}

// The built-in randomizer's seed (ttyd_rando.h), when no .apttyd is chosen:
// its placements applied as a seed's are. In the open world it is a solo
// seed for the TTYD AP mod (every item this player's own, given where it
// lies, so no server is needed): the options block the apworld's defaults,
// with the shuffle's settings.
// The built-in randomizer's Paper Mario 64 partners (ttyd_rando.h's pm64, rando_gen.h's kExtraPm64): the places
// that hold one, each found with its own item; pm64Frame lets the partner join then.
std::vector<std::pair<int, int>> sPm64; // kTtydApLocations index, partner (port/pm64.h's ids)
// The built-in randomizer's partner moves (rando_gen.h's kExtraMoves): the places that teach one (movesFrame)
std::vector<std::pair<int, int>> sMoves; // kTtydApLocations index, move (rando_gen.h's moveIndex)

void startBuiltIn() {
  PortRandoRun run;
  sPm64.clear();
  sMoves.clear();
  if (!portRandoStartRun(sUserPath.c_str(), run)) return;
  sPm64 = run.pm64;
  sMoves = run.moves;
  if (!sMoves.empty()) SDL_Log("randomizer: the partners' moves wait at %d places", int(sMoves.size()));
  if (!sPm64.empty()) SDL_Log("randomizer: the Paper Mario 64 partners wait at %d places", int(sPm64.size()));
  apEnemiesOff();
  sSeed = Seed{};
  sSeed.loaded = true;
  sSeed.builtIn = true;
  sSeed.seedName = run.seed;
  sSeed.playerName = "Mario";
  sSeed.player = 1;
  for (const auto& [loc, item] : run.placements) {
    // (a shop's shelf, in the shop stock: its new item's own price)
    const TtydApItem* it = itemById(item);
    const int price = (kTtydApLocations[loc].flags & TTYD_AP_SHOP) && it != nullptr ? portApBuyPrice(it->romId) : 0;
    sSeed.placements[kTtydApLocations[loc].name] = {item, sSeed.player, price};
  }
  if (run.openWorld) {
    using port_json::number;
    std::vector<port_json::JsonField> o = {
        {"seed_name", port_json::string(run.seed)},
        {"player_name", port_json::string(sSeed.playerName)},
        {"player", number(sSeed.player)},
        {"seed", number(double(ttyd_rando::seedHash(run.seed) & 0x7FFFFFFF))},
        {"generation_time", number(double(std::time(nullptr)))},
        {"required_chapters", port_json::array({number(1), number(2), number(3), number(4), number(5), number(6), number(7)})},
    };
    static const std::pair<const char*, int> kValues[] = {
        {"palace_stars", 7}, {"goal_stars", 7}, {"goal", 1}, {"starting_partner", 1}, {"star_shuffle", 1},
        {"dazzle_rewards", 1}, {"palace_skip", 0}, {"westside", 0}, {"intermissions", 1}, {"cutscene_skip", 1},
        {"fast_travel", 1}, {"in_game_tracker", 0}, {"tattlesanity", 0}, {"cooksanity", 0}, {"troubles", 0},
        {"remote_items", 0}, {"shop_purchase_limit", 1}, {"blue_pipe_toggle", 1}, {"block_visibility", 1},
        {"experience_multiplier", 100}, {"starting_hp", 10}, {"starting_fp", 5}, {"starting_bp", 3},
        {"starting_level", 1}, {"enemy_randomizer", 0}, {"boss_randomizer", 0}, {"rta_timer", 0},
    };
    for (const auto& [key, value] : kValues) o.push_back({key, number(value)});
    sSeed.options = port_json::object(std::move(o));
    writeOptions();
    loadApworldFiles(sUserPath + "/");
  }
  place(nullptr);
}

// --- the connection ---
struct Session {
  std::unique_ptr<port_ap::Client> client;
  Json slotData;
  std::vector<port_ap::NetworkItem> items; // the slot's, all of them
  std::set<int64_t> sent;                  // locations sent
  std::set<int> pushedFlags;
  std::string lastRoom;
  bool goalSent = false, deathFromServer = false;
  std::string status = "off";
  port_ap::Settings settings;    // the connection's, for connecting again
  std::set<int64_t> nativeFound; // locations found by what the game gave (no flag of the game's for them)
  bool native = false;           // the game's side is the client's own (no TTYD AP mod)
  bool deathLink = false;        // DeathLink on for this connection
  bool goalUnsupported = false;  // (said once)
  // hints (the server's "Hint" lines) about this slot: its items in others' worlds, others' in its places
  struct Hint {
    port_ap::NetworkItem item; // its player: the slot whose place holds it
    int receiving = 0;
    bool found = false;
    std::string text;
  };
  std::vector<Hint> hints;
  std::deque<std::string> messages; // the server's lines, the last 200
} sSession;

// The built-in client gives the items itself unless the TTYD AP mod is there (a code mod whose
// id or name says so): docs/ARCHIPELAGO.md. $TTYD_AP_NO_MOD (tests) stands in for the mod: the
// mod's side of the session (its mailbox, its flags) without the mod
bool modInstalled() {
  if (getenv("TTYD_AP_NO_MOD") != nullptr) return true;
  for (int i = 0; i < portModsCount(); i++) {
    const PortModInfo* m = portModsGet(i);
    if (m == nullptr || !m->enabled || m->code == 0) continue;
    std::string id = std::string(m->id ? m->id : "") + " " + (m->name ? m->name : "");
    std::transform(id.begin(), id.end(), id.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    if (id.find("ttydap") != std::string::npos || id.find("ttyd ap") != std::string::npos) return true;
  }
  return false;
}

std::string sLastArea;      // the area whose code is linked now
bool sServerSeed;           // no seed file: the placements come from the server (LocationScouts)
int sDeathLinkSetting = -1; // archipelago.json "deathlink": -1 as the slot's options say, 0 off, 1 on

// The prologue's places whose check the apworld reads from the TTYD AP mod's own counter (GSW 1700, its Rogueport
// steps: Goombella's joining at 7, Professor Frankly's Power Smash at 17). Without the mod nothing sets it, and the
// two share it, so a find was kept for the session only (markFound) and Goombella's scene had no hook at all: her
// check never went out, and a prologue played offline lost Power Smash's for good. The game's own story says
// instead (GSW 0 as the file keeps it): her joining (STORY_STG0_07_GOOMBELLA_JOINS, gor_01) and the badge lecture
// done (STORY_STG0_17_BADGE_TUTORIAL, set once gor_02's kurihakase_lecture_badge handed it over). Their items come
// from the server as any other's (Goombella's place holds the slot's starting partner).
struct StoryPlace {
  const char* location;
  int story;
};
constexpr StoryPlace kStoryPlaces[] = {
    {"Rogueport Center: Goombella", 7},
    {"Rogueport Eastside: Power Smash", 20},
};

bool storyPlaceDone(const TtydApLocation& l) {
  if (!sSession.native) return false;
  for (const StoryPlace& p : kStoryPlaces) {
    if (std::strcmp(p.location, l.name) == 0) return portApNativeStoryRaw() >= p.story;
  }
  return false;
}

// The prologue's way to the Thousand-Year Door (Professor Frankly's walk there, the map, the badge lecture, Dazzle):
// tik_04's Black Key opens tik_19's black chest, whose Plane Mode flies Mario across to the door (STORY_STG0_13). The
// apworld has no prologue (its Rogueport and sewers are open from the start), so a seed puts anything at those two
// places, and the prologue the game plays without the mod could never be finished: the key's word gave the seed's
// item and the chest the seed's, no plane, Frankly left waiting (a 0.6.0 report). While the file is in its prologue
// the two give the game's own (the place's flag still checks it, and its item comes from the server); Mario keeps
// the prologue's Plane Mode.
// (kPrologueEnd, kPrologueKey, kPrologueChest: above, with place())

bool inPrologue() { return sSession.native && portApNativeStoryRaw() < kPrologueEnd; }

// a location's check: the game's flag (or GSW) for it, a tattle's, or found by what the game gave
bool locationDone(const TtydApLocation& l) {
  if (sSession.nativeFound.count(l.id)) return true;
  if (storyPlaceDone(l)) return true;
  // the prologue's chest, opened as the game has it (inPrologue): its own flag, the mod's, is never set then
  if (sSession.native && std::strcmp(l.name, kPrologueChest) == 0 && portApGswfGet(kGswfBlackChestOpened)) return true;
  if (l.gswOffset == 0) return false;
  if (l.flags & TTYD_AP_TATTLE) {
    for (const TtydApTattle& t : kTtydApTattles) {
      if (t.location == l.id && portApGswfGet(0x117A + t.unit)) return true;
    }
    return false;
  }
  return l.gswType == 0 ? portApGswGet(l.gswOffset) >= l.gswValue : portApGswfGet(l.gswOffset) != 0;
}

// the TTYD AP mod's own flags (port/include/port/save_words.h): without the mod nothing sets them
bool modFlag(const TtydApLocation& l) {
  return (l.gswType == 1 && l.gswOffset >= PORT_GSWF_AP_LOCATIONS_FIRST && l.gswOffset <= PORT_GSWF_AP_LOCATIONS_LAST) ||
         (l.gswType == 0 && l.gswOffset >= PORT_GSW_AP_LOCATIONS_FIRST && l.gswOffset <= PORT_GSW_AP_LOCATIONS_LAST);
}
// The game's side of a session is the TTYD AP mod (a code mod): without it nothing gives the
// received items or says a file is loaded, so nothing is ever sent or received. Said plainly on the
// status line and in the log, not left to look like a working connection.
constexpr const char* kNoModText =
    "no enabled code mod looks like the TTYD AP mod (Mods tab): it gives the items and runs the checks, "
    "so nothing is sent or received without it";
bool modSide() { return getenv("TTYD_AP_NO_MOD") != nullptr || portRandoApModFound() != 0; }

// a file is being played: the mod says so (0x3228); for tests without the
// mod, TTYD_AP_NO_MOD: whenever the game's sequence is a file's
bool saveLoaded() {
  if (sSession.native) return portApInFile() != 0;
  if (*low(kSaveLoaded) == 1) return true;
  static const bool noMod = getenv("TTYD_AP_NO_MOD") != nullptr;
  return noMod && portApInFile();
}

uint32_t& receivedIndex() { return *reinterpret_cast<uint32_t*>(portApGswBytes() + kReceivedIndexGsw); }

int romOf(const port_ap::NetworkItem& item) {
  const TtydApItem* it = itemById(item.item);
  return it != nullptr ? it->romId : 0;
}

// TTYDClient.receive_items: the next batch into the mailbox, once the mod
// took the last
void receiveItems() {
  auto& s = sSession;
  if (lowAs<uint32_t>(kReceivedLength) != 0) return;
  const uint32_t index = receivedIndex();
  if (index > s.items.size()) return;
  const uint32_t n = std::min<uint32_t>(uint32_t(s.items.size()) - index, 15);
  if (n == 0) return;
  portApGswBytes()[kDirtyGsw] |= kDirtyItemReplay;
  std::map<std::string, int> senders;
  for (uint32_t i = 0; i < n; i++) {
    const port_ap::NetworkItem& item = s.items[index + i];
    uint16_t packed = uint16_t(romOf(item) & 0x1FF);
    const int cls = (item.flags & 0b100) ? 3 : (item.flags & 0b001) ? 2 : (item.flags & 0b010) ? 1 : 0;
    packed |= uint16_t(cls << 14);
    if (item.player != s.client->slot()) {
      const std::string name = s.client->playerName(item.player);
      if (!senders.count(name)) {
        const int slot = int(senders.size());
        senders[name] = slot;
        std::string safe;
        for (char c : name) safe += c == '<' ? '(' : c == '>' ? ')' : (c >= ' ' && c < 0x7F) ? c : '?';
        safe = safe.substr(0, 15);
        memset(low(kSenderRing + slot * 16), 0, 16);
        memcpy(low(kSenderRing + slot * 16), safe.data(), safe.size());
      }
      packed |= uint16_t(0x2000 | (senders[name] << 9));
    } else if (item.location >= -1) {
      packed |= uint16_t(0x2000 | (15 << 9)); // own item: announced, "no sender"
    }
    lowAs<uint16_t>(kReceivedItems + i * 2) = packed;
  }
  lowAs<uint32_t>(kReceivedLength) = n;
  SDL_Log("archipelago: %u items to the game (from %u)", n, index);
}

bool pushFlag(int flag) {
  uint16_t& head = lowAs<uint16_t>(kFlagRing);
  const uint16_t tail = lowAs<uint16_t>(kFlagRing + 2);
  if (uint16_t(head - tail) >= kFlagRingCapacity) return false;
  lowAs<uint16_t>(kFlagRing + 4 + (head % kFlagRingCapacity) * 2) = uint16_t(flag);
  head = uint16_t(head + 1);
  return true;
}

// the items the mod has applied (it advances the index, then clears the batch)
std::vector<port_ap::NetworkItem> applied() {
  if (lowAs<uint32_t>(kReceivedLength) != 0) return {};
  const uint32_t index = std::min<uint32_t>(receivedIndex(), uint32_t(sSession.items.size()));
  return std::vector<port_ap::NetworkItem>(sSession.items.begin(), sSession.items.begin() + index);
}

void pushFlags() {
  auto& s = sSession;
  auto push = [&](int flag) {
    if (flag <= 0 || s.pushedFlags.count(flag)) return true;
    if (portApGswfGet(flag)) {
      s.pushedFlags.insert(flag);
      return true;
    }
    if (!pushFlag(flag)) return false;
    s.pushedFlags.insert(flag);
    return true;
  };
  // remote items: the flags of the slot's checked locations (set_received_item_flags)
  const Json* remote = s.slotData.get("remote_items");
  if (remote != nullptr && remote->n != 0) {
    for (int64_t id : s.sent) {
      for (const TtydApLocation& l : kTtydApLocations) {
        if (l.id != id || l.gswType != 1) continue;
        int flag = l.gswOffset;
        if (l.flags & TTYD_AP_TATTLE) {
          for (const TtydApTattle& t : kTtydApTattles) {
            if (t.location == id) {
              flag = 0x117A + t.unit;
              break;
            }
          }
        }
        if (!push(flag)) return;
      }
    }
  }
  // ingredient unlocks, the ever-obtained ledger (set_ever_obtained_flags)
  std::map<int, int> counts;
  for (const port_ap::NetworkItem& item : applied()) {
    const int rom = romOf(item);
    if (rom < 1 || rom > 255) continue;
    counts[rom]++;
    if (!push(kEverObtainedFlagBase + rom)) return;
  }
  for (const auto& [rom, gsw] : kEverObtainedCounters) {
    const int received = std::min(counts[rom], 255);
    if (received > portApGswGet(gsw)) portApGswSet(gsw, received);
  }
}

void checkLocations() {
  auto& s = sSession;
  std::vector<int64_t> found;
  for (const TtydApLocation& l : kTtydApLocations) {
    if (s.sent.count(l.id)) continue;
    if (locationDone(l)) found.push_back(l.id);
  }
  if (!found.empty()) {
    s.sent.insert(found.begin(), found.end());
    s.client->checkLocations(found);
    SDL_Log("archipelago: %d location(s) checked", int(found.size()));
  }
}

void checkGoal() {
  auto& s = sSession;
  if (s.goalSent) return;
  const int goal = int(s.slotData.get("goal") ? s.slotData.get("goal")->n : 0);
  bool done = false;
  if (goal == 1) {
    done = portApGswGet(kGoalGsw) >= 18;
  } else if (goal == 2) {
    const int stars = *low(kStarCount);
    done = stars <= 7 && stars >= int(s.slotData.get("goal_stars") ? s.slotData.get("goal_stars")->n : 7);
  } else if (goal == 4) {
    int n = 0;
    for (int f = kRecipeFlagFirst; f <= kRecipeFlagLast; f++) n += portApGswfGet(f);
    done = n >= int(s.slotData.get("goal_recipes_range") ? s.slotData.get("goal_recipes_range")->n : 57);
  } else {
    done = portApGswfGet(5085) != 0;
  }
  if (done) {
    s.goalSent = true;
    s.client->goal();
  }
}

// The goal without the mod, from the game's own state (the apworld's goal option: 1 the Shadow
// Queen, 2 Crystal Stars, 3 Bonetail, 4 recipes)
void checkGoalNative() {
  auto& s = sSession;
  if (s.goalSent) return;
  const int goal = int(s.slotData.get("goal") ? s.slotData.get("goal")->n : 1);
  bool done = false;
  if (goal == 1) {
    done = portApNativeStory() >= 402; // STORY_STG8_END_AFTER_THE_BATTLE: she's beaten
  } else if (goal == 2) {
    done = portApNativeStars() >= int(s.slotData.get("goal_stars") ? s.slotData.get("goal_stars")->n : 7);
  } else if (goal == 3) {
    done = portApGswfGet(5085) != 0; // GSWF_JON_BONETAIL_DEFEATED
  } else if (goal == 4) {
    // the recipes goal: Zess T.'s dishes cooked, as the Journal's recipe log counts them
    done = portApNativeRecipesCooked() >= optionOr("goal_recipes_range", nullptr, 30);
  } else if (!s.goalUnsupported) {
    s.goalUnsupported = true;
    SDL_Log("archipelago: the goal %d isn't one this build knows; the goal won't be reported", goal);
  }
  if (done) {
    s.goalSent = true;
    s.client->goal();
    SDL_Log("archipelago: goal reached");
  }
}

// --- chapters in any order (docs/ARCHIPELAGO.md; port/include/port/open_world.h, portOpenApFile) ---
// A file started while the built-in client plays a server's seed is an open-world file: each chapter's story
// runs on its own and opens by what the apworld's logic asks (the game's side, open_world_pc.c; the two
// checked against each other by tools/port/ap_open_check.py). (kPrologueEnd: above)

bool apOpenSession() {
  const auto& s = sSession;
  return s.client && s.native && s.slotData.get("goal") != nullptr;
}

// the file's seed text: the room's seed and this slot
std::string apOpenSeed() {
  return "AP " + sSession.client->seedName() + " " + std::to_string(sSession.client->slot());
}

// The Thousand-Year Door's Crystal Stars (Regions.py): the palace's (Rogueport -> Palace of Shadow,
// StateLogic.palace with palace_stars), or with the palace skip the goal's (Rogueport -> Shadow Queen, the
// palace left out). The apworld keeps the palace's at most the goal's.
int apDoorStars() {
  const int goal = std::clamp(optionOr("goal_stars", nullptr, 7), 1, 7);
  const int palace = std::clamp(optionOr("palace_stars", nullptr, goal), 1, 7);
  return optionOr("palace_skip", nullptr, 0) ? goal : std::min(palace, goal);
}

// a new file (open_world_pc.c's portOpenNewFile): this session's open world
int apOpenArm(char* seed, int seedMax, int* doorStars) {
  if (!apOpenSession()) return 0;
  snprintf(seed, size_t(seedMax), "%s", apOpenSeed().c_str());
  *doorStars = apDoorStars();
  return 1;
}

// A file in play: one still in its prologue (connected after it was started) becomes this session's open
// world; one of another seed's is said once (its chapters keep their own stories either way)
void apOpenFile() {
  static std::string sSaid;
  if (!apOpenSession()) return;
  if (!portOpenOn()) {
    if (portApNativeStory() < kPrologueEnd) {
      portOpenApStamp(apOpenSeed().c_str(), apDoorStars());
      SDL_Log("archipelago: this file plays the chapters in any order (the server's seed)");
    }
    return;
  }
  const std::string seed = portOpenFileSeed();
  if (seed != apOpenSeed() && sSaid != seed) {
    sSaid = seed;
    SDL_Log("archipelago: this file's open world is '%s', not this room's ('%s')", seed.c_str(), apOpenSeed().c_str());
  }
}

// The places of scenes an Archipelago file never plays, checked by the client once Mario is in one of their
// rooms (rooms: map name prefixes, comma-separated) and the apworld's own rule for the place holds with what
// this slot holds (ttyd_rando::apRuleHolds); a chapter's place only once its story is at `after` or past it
// (the scene was gone past without playing). Its item is then the server's to give, as any other.
struct ScenePlace {
  const char* location;
  const char* rooms;
  int chapter;
  int after;
};
const ScenePlace kScenePlaces[] = {
    // Rogueport's scenes after a chapter (its story stays at the prologue's end: open_world_pc.c)
    {"Rogueport Westside: Blimp Ticket", "gor_03", 0, 0},          // Don Pianta, after the second chapter
    {"Rogueport Center: Old Letter", "gor_01", 0, 0},              // Podley, after the fourth
    {"Rogueport Westside: Train Ticket", "gor_03", 0, 0},          // Don Pianta, after the fifth's ring chain
    {"Rogueport Eastside: Wedding Ring", "gor_02", 0, 0},          // that chain's
    {"Rogueport Westside: Frankie's Trouble Reward", "gor_03", 0, 0},
    {"Keelhaul Key Grotto Entrance: Wedding Ring", "muj_05", 0, 0}, // the lost ring, in that chain only
    // the troubles Rogueport's board posts after a chapter (troublesanity)
    {"Rogueport Center: Plenn T's Trouble Reward", "gor_", 0, 0},
    {"Rogueport Westside: Lahla's Trouble Reward", "gor_", 0, 0},
    {"Rogueport Sewers Pit Entrance: Pine T. Jr's Trouble Reward", "tik_", 0, 0},
    {"Rogueport Sewers Merlee's House: Merlee's Trouble Reward", "tik_", 0, 0},
    {"Rogueport Center: Ms. Mowz", "gor_", 0, 0},
    {"Rogueport Center: Ms. Mowz's Trouble Reward", "gor_", 0, 0},
    {"Rogueport Center: Zess T.'s Trouble Reward", "gor_", 0, 0},
    // a chapter's place the game gives only in its story's own order (pc_world.h's places, from the decomp's
    // scripts), which the apworld asks only its own rule of (json/rules.json): checked and given in its area once
    // that rule holds, so it is there exactly when the apworld says (tools/port/ap_open_check.py proves it)
    {"Boggly Woods Flurrie's House: Flurrie", "win_,mri_", 0, 0},   // her house's scene (win_04), or the gust's way
    {"Glitzville Main Square: Storage Key 1", "tou_", 0, 0},         // the Glitz Pit's story, fight by fight
    {"Glitzville Lobby: Storage Key 2", "tou_", 0, 0},
    {"Glitzville Major-League Room: Champ's Belt", "tou_", 0, 0},
    {"Glitzville Arena: Gold Star", "tou_", 0, 0},
    {"Twilight Town Leftside: Superbombomb", "usu_,gra_,jin_", 0, 0}, // after Doopliss's first battle
    {"Twilight Town Leftside: Vivian", "usu_,gra_,jin_", 0, 0},       // once the Superbombomb rolled away
    {"Creepy Steeple Parrot Room: The Letter \"p\"", "jin_", 0, 0},  // the parrot's room, hers to hide in
    {"Creepy Steeple Parrot Room: Steeple Key 2", "jin_", 0, 0},
    {"Creepy Steeple Parrot Room: Mr. Softener", "jin_", 0, 0},
    {"Creepy Steeple Parrot Room: Power Plus", "jin_", 0, 0},
    {"Creepy Steeple Upper Room: Ruby Star", "jin_", 0, 0},          // Doopliss named
    {"Keelhaul Key Town: Chuckola Cola", "muj_", 0, 0},              // Flavio's trade
    {"Keelhaul Key Grotto Entrance: Bobbery", "muj_", 0, 0},         // his rescue, after the cola
    {"Keelhaul Key Grotto Entrance: Skull Gem", "muj_", 0, 0},       // after Bobbery joined
    {"Excess Express Storage Car: Ragged Diary", "rsh_", 0, 0},      // the night's scenes, in their order
    {"Excess Express Middle Passenger Car: Blanket", "rsh_", 0, 0},
    {"Excess Express Front Passenger Car: Vital Paper", "rsh_", 0, 0},
    {"Poshley Heights Station: Goldbob Guide", "pik_,bom_", 0, 0},   // the go-ahead, during the hunt
};

bool isScenePlace(const char* name) {
  for (const ScenePlace& p : kScenePlaces) {
    if (std::strcmp(p.location, name) == 0) return true;
  }
  return false;
}

bool inRooms(const std::string& room, const char* rooms) {
  for (const char* p = rooms; *p != '\0';) {
    const char* end = std::strchr(p, ',');
    const size_t n = end != nullptr ? size_t(end - p) : std::strlen(p);
    if (n > 0 && room.compare(0, n, p, n) == 0) return true;
    p += n + (end != nullptr ? 1 : 0);
  }
  return false;
}

int apPlaceGive(long long place); // (below)

void apScenePlaces() {
  auto& s = sSession;
  static Uint64 sNext;
  const Uint64 now = SDL_GetTicks();
  if (!portOpenApFile() || !s.client || now < sNext) return;
  sNext = now + 500;
  const std::string room = portApMapName();
  std::vector<int64_t> held, reached(s.sent.begin(), s.sent.end()), found;
  for (const port_ap::NetworkItem& i : s.items) held.push_back(i.item);
  for (const ScenePlace& p : kScenePlaces) {
    const TtydApLocation* loc = locationByName(p.location);
    if (loc == nullptr || s.sent.count(loc->id) || !s.client->missingLocations().count(loc->id)) continue;
    if (!inRooms(room, p.rooms) || (p.chapter != 0 && portOpenChapterStory(p.chapter) < p.after)) continue;
    if (ttyd_rando::apRuleHolds(loc->id, held, reached) != 1) continue;
    found.push_back(loc->id);
    SDL_Log("archipelago: %s: its scene doesn't play in this world; checked here (%s)", p.location, room.c_str());
    const auto pl = sSeed.placements.find(loc->name);
    if (pl != sSeed.placements.end() && s.native && portApNativeCanGive()) {
      apPlaceGive(loc->id); // (the game gives its item here itself, as the scene would have: no server round trip)
      // its scene's words in this area the game's own again: a scene that plays after all goes on with them
      for (int i = loc->first; i < loc->first + loc->count; i++) {
        const TtydApTarget& t = kTtydApTargets[i];
        if (t.kind == TTYD_AP_SCRIPT && !t.price && std::strcmp(t.area, sLastArea.c_str()) == 0 && takesItem(*loc, t)) {
          writeTarget(t, loc->vanilla);
        }
      }
    } else if (pl != sSeed.placements.end() && std::get<1>(pl->second) != s.client->slot()) {
      port_ap_native::notice(portTrf("Found %s for %s.",
                                     s.client->itemName(std::get<0>(pl->second), std::get<1>(pl->second)).c_str(),
                                     s.client->playerName(std::get<1>(pl->second)).c_str()));
    }
  }
  if (!found.empty()) {
    s.sent.insert(found.begin(), found.end());
    s.client->checkLocations(found);
    SDL_Log("archipelago: %d location(s) checked", int(found.size()));
  }
}

// a place's target is in the area Mario is in (or the DOL's tables)
bool inArea(const TtydApLocation& loc) {
  for (int i = loc.first; i < loc.first + loc.count; i++) {
    if (strcmp(kTtydApTargets[i].area, sLastArea.c_str()) == 0) return true;
  }
  return false;
}

// the item the game gives at a place: the seed's where it was written, else the disc's own
int givenAt(const TtydApLocation& loc, int64_t placed, int player) {
  return sNativePlaced.count(loc.id) ? romIdOf(loc, placed, player) : loc.vanilla;
}

// The game gave an item (pouchGetItem) with no mod. Its place is the pickup's own source when the
// game's side knows it (port/include/port/ap_native.h: the field item's saved flag or the script
// word that made it, the shelf a shop sold it from, the word an NPC's event read): never the
// item's kind alone, since two places in one area can give the same item (two Star Pieces, a
// shop's two Mushrooms), and the first by kind took the other's check. With no source, only an
// item no other unchecked place in the area gives is taken by kind. A location whose check only
// the mod's flag would show is found so; another world's item (the remote one) is nothing in the
// pouch, and its finder is told whose it was.
void onPickup(int item, long long source) {
  auto& s = sSession;
  if (!sSeed.loaded || sLastArea.empty() || portPcApOtherSlots()) return; // (a Paper Cut slot's file: none of ours)
  const TtydApLocation* loc = nullptr;
  int64_t placed = 0;
  int player = 0;
  if (source >= 0) {
    const TtydApLocation* l = locationById(source);
    const auto p = l != nullptr ? sSeed.placements.find(l->name) : sSeed.placements.end();
    if (p != sSeed.placements.end() && givenAt(*l, std::get<0>(p->second), std::get<1>(p->second)) == item) {
      loc = l;
      placed = std::get<0>(p->second);
      player = std::get<1>(p->second);
    } else if (l != nullptr) {
      SDL_Log("archipelago: 0x%X came from %s, whose item is another: not its check", item, l->name);
    }
  }
  if (loc == nullptr) {
    int matches = 0;
    for (const auto& [name, p] : sSeed.placements) {
      const TtydApLocation* l = locationByName(name);
      if (l == nullptr || !modFlag(*l) || locationDone(*l) || s.sent.count(l->id) || !inArea(*l)) continue;
      if (givenAt(*l, std::get<0>(p), std::get<1>(p)) != item) continue;
      if (matches++ == 0) {
        loc = l;
        placed = std::get<0>(p);
        player = std::get<1>(p);
      }
    }
    if (matches > 1) {
      SDL_Log("archipelago: 0x%X: %d places in %s give it and its source isn't known: none taken", item, matches,
              sLastArea.c_str());
      return;
    }
  }
  if (loc == nullptr) return;
  if (modFlag(*loc) && !locationDone(*loc) && !s.sent.count(loc->id)) {
    if (loc->gswType == 1) {
      portApGswfSet(loc->gswOffset); // (kept in the save, as the mod keeps it)
    } else {
      s.nativeFound.insert(loc->id); // (a counter the mod keeps: the server keeps the check)
    }
    SDL_Log("archipelago: picked up 0x%X: %s%s", item, loc->name, source >= 0 ? " (by its source)" : "");
  }
  if (item == kRemoteItem && s.client) {
    port_ap_native::notice(portTrf("Found %s for %s.", s.client->itemName(placed, player).c_str(),
                                   s.client->playerName(player).c_str()));
  }
}

// --- where items come from (port/include/port/ap_native.h): the area's places by their words ---
std::vector<unsigned long long> sWatchAddr;
std::vector<long long> sWatchLoc;

long long placeByFlag(int gswf) {
  const TtydApLocation* best = nullptr;
  for (const TtydApLocation& l : kTtydApLocations) {
    if (l.gswType != 1 || l.gswOffset != gswf || (l.flags & TTYD_AP_TATTLE)) continue;
    if (best == nullptr || (!inArea(*best) && inArea(l))) best = &l;
  }
  return best != nullptr ? best->id : -1;
}

// The area's places' words (script words and shop shelves; the DOL's tables too), sorted, for the
// game's side to find a pickup's place; again whenever the area or the placements change
void watchArea() {
  sWatchAddr.clear();
  sWatchLoc.clear();
  if (!portApNativeOn() || !sSeed.loaded) {
    portApNativeWatch(nullptr, nullptr, 0, nullptr);
    return;
  }
  std::vector<std::pair<unsigned long long, long long>> words;
  std::string why;
  for (const TtydApLocation& l : kTtydApLocations) {
    for (int i = l.first; i < l.first + l.count; i++) {
      const TtydApTarget& t = kTtydApTargets[i];
      if (t.price || t.kind == TTYD_AP_LOWMEM || t.name[0] == '\0') continue;
      if (t.area[0] != '\0' && strcmp(t.area, sLastArea.c_str()) != 0) continue;
      const uint8_t* base = static_cast<const uint8_t*>(portModsGameAddress(t.name, why));
      if (base == nullptr) continue;
      words.push_back({reinterpret_cast<uintptr_t>(base + t.offset), l.id});
    }
  }
  std::sort(words.begin(), words.end());
  for (const auto& [a, l] : words) {
    sWatchAddr.push_back(a);
    sWatchLoc.push_back(l);
  }
  portApNativeWatch(sWatchAddr.data(), sWatchLoc.data(), int(sWatchAddr.size()), placeByFlag);
}

// Another world's item as the game shows it (a field item, a shop shelf): its name with whose
// it is, and a help line, in the game's encoding; kept by place, so the game can hold the pointer
const char* remoteText(long long location, int help) {
  static std::map<std::pair<long long, int>, std::string> sTexts;
  auto& s = sSession;
  const TtydApLocation* loc = locationById(location);
  if (loc == nullptr || !s.client) return nullptr;
  const auto p = sSeed.placements.find(loc->name);
  if (p == sSeed.placements.end()) return nullptr;
  const auto [placed, player, price] = p->second;
  const std::string item = s.client->itemName(placed, player);
  const std::string who = s.client->playerName(player);
  std::string text;
  if (help) {
    const std::string game = s.client->slotGame(player);
    text = game.empty() ? portTrf("An item from another world: %s's. Picking it up sends it to them.", who.c_str())
                        : portTrf("An item from another world: %s's, for %s. Picking it up sends it to them.",
                                  who.c_str(), game.c_str());
  } else {
    text = portTrf("%s's %s", who.c_str(), item.c_str());
  }
  char game[256];
  portTextForGame(text.c_str(), game, sizeof(game));
  if (help) {
    char wrapped[320];
    portPauseWrapCols(game, wrapped, sizeof(wrapped), 34); // (the help box's lines, as the game's descriptions)
    snprintf(game, sizeof(game), "%s", wrapped);
  }
  std::string& kept = sTexts[{location, help}];
  if (kept != game) {
    kept = game; // (the same text keeps its buffer)
    if (!help) SDL_Log("archipelago: %s's item shows as \"%s\"", loc->name, text.c_str());
  }
  return kept.c_str();
}

// the game gave this location's item itself: its place is in the game's data, it was this
// slot's own item (not the remote one) and the location is checked
bool givenInGame(int64_t id) {
  const TtydApLocation* loc = locationById(id);
  if (loc == nullptr || (loc->flags & TTYD_AP_TATTLE) || !locationDone(*loc)) return false;
  const auto p = sSeed.placements.find(loc->name);
  if (p == sSeed.placements.end()) return false;
  const auto [placed, player, price] = p->second;
  return romIdOf(*loc, placed, player) != kRemoteItem && sNativePlaced.count(loc->id) != 0;
}

// --- places the game gives in scenes of its own (port/include/port/ap_native.h, PortApPlaces) ---
// The apworld's places whose item isn't at a word of the game's item (its tables in the TTYD AP mod's low memory,
// a trouble's coin count, a partner's joining scene, a black chest's scene, the Whacka, the Boo's gift): the game's
// side asks for them by what it knows of them, and gives the seed's item there itself. Their meaning is the
// apworld's (its names, rules and Data.py tables: Dazzle's dazzle_counts, the trunks' and recipes' rules) and the
// decomp's (where the game gives them); nothing of the TTYD AP mod's.

// A location's check, kept: its flag (a GSWF), or a GSW of its own (one no other location reads: the troubles'), or
// only this session's (a counter several share, as the chapters' are: the server keeps the check)
void markFound(const TtydApLocation& loc) {
  sSession.nativeFound.insert(loc.id);
  if (loc.gswOffset == 0) return;
  if (loc.gswType == 1) {
    portApGswfSet(loc.gswOffset);
    return;
  }
  int sharing = 0;
  for (const TtydApLocation& l : kTtydApLocations) sharing += l.gswType == 0 && l.gswOffset == loc.gswOffset;
  if (sharing == 1 && portApGswGet(loc.gswOffset) < loc.gswValue) portApGswSet(loc.gswOffset, loc.gswValue);
}

// a chapter's story done (the trunks' rule: "can_reach Glitzville Arena: Gold Star", chapter 3's fight won)
bool chapterDone(int chapter) {
  static const int kDone[] = {0, 63, 119, 172, 219, 268, 346, 377}; // open_world_pc.c's kChapterDone
  if (chapter < 1 || chapter > 7) return false;
  return (portOpenOn() ? portOpenChapterStory(chapter) : portApGswGet(0)) >= kDone[chapter];
}

const char* const kPartnerPlaces[8] = {"",
                                       "Rogueport Center: Goombella",
                                       "Petal Meadows Bridge Room: Koops",
                                       "Keelhaul Key Grotto Entrance: Bobbery",
                                       "Glitzville Minor-League Room: Yoshi",
                                       "Boggly Woods Flurrie's House: Flurrie",
                                       "Twilight Town Leftside: Vivian",
                                       "Rogueport Center: Ms. Mowz"};

long long apPlaceOf(int kind, int key) {
  if (!sSession.native || !sSeed.loaded) return -1;
  std::string name;
  switch (kind) {
  case PORT_AP_PLACE_DAZZLE:
    if (key < 0 || key > 14) return -1;
    name = "Rogueport Sewers Town: Dazzle Item " + std::to_string(key + 1);
    break;
  case PORT_AP_PLACE_TRUNKS:
    if (key < 0 || key > 19 || !chapterDone(3)) return -1;
    name = "Glitzville Storage Room: Battle Trunks " + std::to_string(key + 1);
    break;
  case PORT_AP_PLACE_COOK:
    for (const TtydApLocation& l : kTtydApLocations) {
      if (l.vanilla == key && std::strncmp(l.name, "Rogueport Center: Cook ", 23) == 0) {
        name = l.name;
        break;
      }
    }
    if (name.empty() || !optionOr("cooksanity", nullptr, 0)) return -1;
    break;
  case PORT_AP_PLACE_WHACKA:
    if (key < 0 || key > 7) return -1;
    name = "Keelhaul Key Landing Site: Whacka Bump " + std::to_string(key + 1);
    break;
  case PORT_AP_PLACE_PARTNER:
    if (key < 1 || key > 7) return -1;
    name = kPartnerPlaces[key];
    break;
  case PORT_AP_PLACE_CHEST: {
    static const char* const kChests[] = {"Hooktail's Castle Prison Entrance: Paper Mode",
                                          "Twilight Town Rightside: Tube Mode",
                                          "Rogueport Sewers Black Chest Room: Plane Mode",
                                          "Pirate's Grotto Chest Boat: Boat Mode"};
    if (key < 2 || key > 5) return -1;
    name = kChests[key - 2];
    if (name == kPrologueChest && inPrologue()) { // (the prologue's own curse: the plane to the door)
      SDL_Log("archipelago: %s: the game's own while the prologue lasts (the way to the door)", kPrologueChest);
      return -1;
    }
    break;
  }
  case PORT_AP_PLACE_BOO:
    name = "Creepy Steeple Boo Chest Room: Ultra Shroom";
    break;
  default:
    return -1;
  }
  const TtydApLocation* loc = locationByName(name);
  if (loc == nullptr || !sSeed.placements.count(loc->name)) return -1;
  return loc->id;
}

// the seed's item there as the game gives it (the place is then the game's to give: its item from the server is
// passed over once the place is checked, givenInGame)
int apPlaceItem(long long place) {
  const TtydApLocation* loc = locationById(place);
  if (loc == nullptr) return 0;
  const auto p = sSeed.placements.find(loc->name);
  if (p == sSeed.placements.end()) return 0;
  const auto [item, player, price] = p->second;
  sNativePlaced.insert(loc->id);
  return romIdOf(*loc, item, player);
}

int apPlaceGive(long long place) {
  const TtydApLocation* loc = locationById(place);
  const int rom = apPlaceItem(place);
  if (loc == nullptr || rom <= 0) return 0;
  const auto [item, player, price] = sSeed.placements[loc->name];
  markFound(*loc);
  // (the server's name; this game's own item with none, never the bare id. Asked before the give: a progressive
  // item's tier)
  int icon = PORT_ICON_AP;
  std::string name;
  if (rom != kRemoteItem && sSession.client) {
    name = port_ap_native::itemShown(*sSession.client, item, rom, &icon);
  } else if (sSession.client) {
    name = sSession.client->itemName(item, player);
  } else {
    char own[96] = {};
    // (another world's: the seed's name for it, never the game's item at its id)
    const int ownIcon = rom != kRemoteItem ? portApItemShown(rom, own, int(sizeof(own))) : -1;
    name = own[0] != '\0' ? std::string(own) : std::string(ttyd_rando::itemName(item));
    icon = ownIcon >= 0 ? ownIcon : PORT_ICON_AP;
  }
  if (rom == kRemoteItem) {
    port_ap_native::notice(portTrf("Found %s for %s.", name.c_str(),
                                   sSession.client ? sSession.client->playerName(player).c_str() : "?"),
                           PORT_ICON_AP);
  } else if (portApNativeGive(rom)) {
    port_ap_native::notice(portTrf("Found %s.", name.c_str()), icon);
  } else {
    sNativePlaced.erase(loc->id); // (the server's copy comes once there's room)
    port_ap_native::notice(portTrf("No room for %s: it comes once there's room.", name.c_str()), icon);
  }
  SDL_Log("archipelago: %s: the game gives 0x%X here (%s)", loc->name, unsigned(rom), name.c_str());
  return 1;
}

int apPlaceFlag(long long place) {
  const TtydApLocation* loc = locationById(place);
  return loc != nullptr && loc->gswType == 1 && loc->gswOffset != 0 ? loc->gswOffset : -1;
}

// the game pays coins there (the apworld's "10 Coins" at a trouble's count, the Excess Express madam's)
int apPlaceCoins(long long place) {
  const TtydApLocation* loc = locationById(place);
  return loc != nullptr && loc->vanilla == 0x53 ? 1 : 0;
}

// the place's item given by the game itself in its own scene (a partner's joining, a black chest's curse): checked
int apPlaceFound(long long place) {
  const TtydApLocation* loc = locationById(place);
  if (loc == nullptr || apPlaceItem(place) <= 0) return 0;
  markFound(*loc);
  SDL_Log("archipelago: %s: its scene gives its own item", loc->name);
  return 1;
}

// the place is checked already (its scene playing after all: it gives nothing of the seed's again)
int apPlaceDone(long long place) {
  const TtydApLocation* loc = locationById(place);
  return loc != nullptr && locationDone(*loc) ? 1 : 0;
}

const PortApPlaces kPlaces = {apPlaceOf, apPlaceItem, apPlaceGive, apPlaceFlag, apPlaceCoins, apPlaceFound, apPlaceDone};

// A TTYD slot never plays a Paper Cut slot's file (its own items, gates and count: papercut_ap.cpp): nothing is
// given, checked or marked on one, and a notice says so once
bool otherSlotsFile() {
  static bool told;
  if (!portPcApOtherSlots()) {
    told = false;
    return false;
  }
  if (!told) {
    told = true;
    SDL_Log("archipelago: the file in play is a Paper Cut slot's: nothing given or checked on it");
    port_ap_native::notice(portTrf("This file plays a Paper Cut Archipelago slot: load this slot's file or start a "
                                   "new one."));
  }
  return true;
}

// The file in play is one with Paper Mario 64 partners to find: only they are gated (port/include/port/ap_native.h's
// portPcApLocked, the same gate a Paper Cut Archipelago slot's file uses), each until its place is found
void pm64Frame() {
  if (sPm64.empty() || !portApInFile() || portPcApOtherSlots()) return;
  portPcApMarkFile(1u << PORT_PCAP_PM64);
  for (const auto& [index, partner] : sPm64) {
    if (!portPcApLocked(PORT_PCAP_PM64, partner) || !locationDone(kTtydApLocations[index])) continue;
    portPcApUnlock(PORT_PCAP_PM64, partner);
    const char* name = portPm64PartnerName(partner);
    port_ap_native::notice(portTrf("Found %s (Paper Mario 64).", name != nullptr ? name : "?"));
    SDL_Log("randomizer: partner %d found at %s", partner, kTtydApLocations[index].name);
  }
}

// Partner moves as items (port/include/port/move_items.h): the file in play is a seed's whose partners' rank-up moves
// are found (the classic randomizer's run, or this open-world file's own seed): it is marked, and each move whose
// place is found now is learned, with a notice. A few times a second: the places' flags are all it reads.
void movesFrame() {
  static unsigned tick;
  if (++tick % 15 != 0 || !portApInFile() || portPcApOtherSlots()) return;
  std::vector<std::pair<int, int>> moves;
  const bool open = portOpenOn() && !portOpenApFile();
  if (open) {
    moves = portRandoFileMoves();
  } else if (sSeed.builtIn) {
    moves = sMoves;
  }
  if (moves.empty()) return;
  portMoveItemsMark();
  for (const auto& [index, move] : moves) {
    const TtydApLocation& l = kTtydApLocations[index];
    if (portMoveItemsKnown(move)) continue;
    const bool found = open ? l.gswOffset != 0 && portOpenPlaceFound(l.gswType, l.gswOffset, l.gswValue) != 0
                            : locationDone(l);
    if (!found || !portMoveItemsLearn(move)) continue;
    char who[64], what[64];
    portTextFromGame(portMoveItemsPartner(move), who, sizeof(who));
    portTextFromGame(portMoveItemsName(move), what, sizeof(what));
    port_ap_native::notice(portTrf("%s learned %s!", who, what));
    SDL_Log("randomizer: %s's %s learned at %s", ttyd_rando::movePartnerName(move), ttyd_rando::moveName(move), l.name);
  }
}

void checkDeath() {
  auto& s = sSession;
  uint8_t& died = *low(kMarioDied);
  if (died == 1) {
    died = 0;
    if (!s.deathFromServer) {
      s.client->sendDeathLink(s.client->playerName(s.client->slot()) + " had no life shrooms.");
    }
    s.deathFromServer = false;
  }
}

// The seed's game rules without the mod (the apworld's Options.py; docs/ARCHIPELAGO.md, "Game
// options"), each frame a file is played: the intermissions skipped and the palace skip (the game's
// side reads them at its map changes), the Westside open, and the starting stats once a new file.
// A server's seed has only the slot data's options: the starting stats aren't in it, so they're
// the game's own there.
// The seed's options that are Paper Cut's own settings too (Mirror mode, Music shuffle, Fast travel, Skip scenes): held
// at the seed's value while the session plays (settings.txt keeps the player's), then the player's again
struct RunHold {
  const char* key;
  int was;
  bool mine;
};
RunHold sRunHolds[] = {{"mirror_mode", 0, false},
                       {"music_shuffle", 0, false},
                       {"music_volume", 0, false},
                       {"fast_travel", 0, false},
                       {"skip_scenes", 0, false}};

void holdSetting(RunHold& h, int want) {
  int* v = portSettingsFind(h.key);
  if (v == nullptr) return;
  if (want < 0) { // (released)
    if (!h.mine) return;
    h.mine = false;
    if (portSettingsExtraHeld(h.key)) {
      char text[16];
      std::snprintf(text, sizeof(text), "%d", h.was);
      portSettingsExtraSaveAs(h.key, 0, h.was);
      portSettingsExtraForce(h.key, text);
    }
    return;
  }
  if (*v == want) return;
  if (!h.mine) {
    h.was = *v;
    h.mine = !portSettingsExtraHeld(h.key);
  }
  portSettingsExtraHoldRun(h.key, want);
  SDL_Log("archipelago: %s held at %d for the session (the seed's)", h.key, want);
}

void releaseRunHolds() {
  for (RunHold& h : sRunHolds) holdSetting(h, -1);
}

// the seed's number, for what it deals out itself (the badge and partner costs): the seed file's, else its name's
unsigned seedNumber() {
  const int n = option("seed", INT32_MIN);
  if (n != INT32_MIN) return unsigned(n);
  unsigned h = 2166136261u;
  for (const char c : sSeed.seedName) h = (h ^ uint8_t(c)) * 16777619u;
  return h;
}

void applyRules() {
  portApNativeRules(optionOr("intermissions", "disable_intermissions", 1), optionOr("palace_skip", nullptr, 0));
  // the apworld's game options without the mod (Options.py; docs/ARCHIPELAGO.md, "Game options"): a seed file's
  // options.json has them all (Rom.py's names); a server's seed only what the slot data carries, the rest the game's
  portApNativeSetOption(PORT_AP_OPT_PEEKABOO, optionOr("peekaboo", nullptr, 0));
  portApNativeSetOption(PORT_AP_OPT_FULL_RUN_BAR, optionOr("full_run_bar", nullptr, 0));
  portApNativeSetOption(PORT_AP_OPT_FIRST_ATTACK, optionOr("first_attack", nullptr, 0));
  portApNativeSetOption(PORT_AP_OPT_MOON_SPEED, optionOr("moon_speed", nullptr, 0));
  portApNativeSetOption(PORT_AP_OPT_SUCCEED_CONDITIONS, optionOr("succeed_conditions", nullptr, 0));
  portApNativeSetOption(PORT_AP_OPT_EXP_PERCENT, optionOr("experience_multiplier", nullptr, 100));
  portApNativeSetOption(PORT_AP_OPT_BLUE_PIPES, optionOr("blue_pipe_toggle", "blue_pipe_toggle", 1));
  portApNativeSetOption(PORT_AP_OPT_EPILOGUE_SKIP, optionOr("epilogue_skip", nullptr, 0));
  portApNativeSetOption(PORT_AP_OPT_BLOCKS_VISIBLE, optionOr("block_visibility", nullptr, 0));
  portApNativeSetOption(PORT_AP_OPT_PANEL_HINTS, optionOr("panel_hints", nullptr, 0));
  portApNativeCosts(seedNumber(), optionOr("badge_bp", nullptr, 0), optionOr("badge_fp", nullptr, 0),
                    optionOr("partner_fp", nullptr, 0), optionOr("first_attack", nullptr, 0));
  portApNativeBlocksFrame();
  portApNativePanelsFrame();
  {
    const int yoshiColor = optionOr("yoshi_color", "yoshi_color", -1);
    std::string yoshiName;
    if (const Json* y = sSeed.options.get("yoshi_name"); y != nullptr && y->type == Json::String) yoshiName = y->s;
    portApNativeYoshi(yoshiColor, yoshiName.empty() ? nullptr : yoshiName.c_str());
  }
  // Paper Cut's own settings that are these options (-1: not the seed's to say, the player's own)
  const int music = optionOr("music", nullptr, -1); // (0 normal, 1 silent, 2 randomized)
  holdSetting(sRunHolds[0], optionOr("mirror_mode", nullptr, 0) ? 1 : -1);
  holdSetting(sRunHolds[1], music == 2 ? 1 : -1);
  holdSetting(sRunHolds[2], music == 1 ? 0 : -1);
  // Fast travel whatever the seed says: it is the one-way trips' way back (Flavio's ship, the train's first ride,
  // the cannon), which the apworld's logic takes as free to come back from (pc_world.h's trips; open_world_trips.cpp)
  holdSetting(sRunHolds[3], portOpenApFile() || optionOr("fast_travel", nullptr, 0) ? 1 : -1);
  holdSetting(sRunHolds[4], optionOr("cutscene_skip", "cutscene_skip", 0) ? 2 : -1);
  portApNativeTroubles(optionOr("troubles", "troublesanity", 0)); // (its packs stand for two troubles' batches)
  if (optionOr("westside", nullptr, 0)) portApNativeOpenWestside();
  portApNativeSetOption(PORT_AP_OPT_COOKSANITY, optionOr("cooksanity", nullptr, 0));
  if (portApNativeCanGive()) {
    portApNativeStartFile(option("starting_hp", 0), option("starting_fp", -1), option("starting_bp", -1),
                          option("starting_level", 0), option("starting_coins", -1));
  }
}

std::string sNextSeed; // the seed the settings name, for the next start
std::string sRunSeed;  // the seed file this start loaded ("" none): a new file's own (port/save_files.h)
std::string sServer, sSlot, sPassword;

void writeSettings(const std::string& server, const std::string& slot, const std::string& password) {
  sServer = server;
  sSlot = slot;
  sPassword = password;
  const Json j = port_json::object({{"seed", port_json::string(sNextSeed)},
                                    {"server", port_json::string(server)},
                                    {"slot", port_json::string(slot)},
                                    {"password", port_json::string(password)},
                                    {"deathlink", port_json::number(sDeathLinkSetting)}});
  portfile::writeAll(sSettingsPath, port_json::dump(j)); // (whole or not at all: the old file stays on a full disk)
}

} // namespace

extern "C" {

void portApInit(const char* userPath) {
  portSaveFilesRunBoot(); // (a start for a save file's own randomizer and seed: before either applies)
  portRandoBoot(); // (online's setup and replays: the classic randomizer applied, or not, now)
  sUserPath = userPath;
  portRandoApplySound(userPath); // (the randomizer's music and sound shuffle, the sound editor: cosmetic)
  sSettingsPath = sUserPath + "/archipelago.json";
  portModeSetLocked(portPcApModeLocked); // (a Paper Cut slot's file: its modes once found, papercut_ap.h)
  // a seed by environment (tests) or the settings
  Json settings;
  std::vector<uint8_t> bytes;
  size_t size = 0;
  if (void* data = SDL_LoadFile(sSettingsPath.c_str(), &size)) {
    bytes.assign(static_cast<uint8_t*>(data), static_cast<uint8_t*>(data) + size);
    SDL_free(data);
    std::string why;
    port_json::parseJson(bytes, settings, why);
  }
  if (getenv("TTYD_AP_VERIFY") != nullptr) {
    portApVerifyTargets(); // (ap_verify.cpp: headless too)
  }
  portApNativeSetPickup(onPickup);
  portApNativeSetRemoteText(remoteText);
  portApNativeSetOpenArm(apOpenArm); // (a new file: this session's open world, chapters in any order)
  portApNativeSetPlaces(&kPlaces);    // (the places the game gives in scenes of its own)
  if (const Json* d = settings.get("deathlink"); d != nullptr && d->type == Json::Number) sDeathLinkSetting = int(d->n);
  std::string seed = settings.str("seed");
  sNextSeed = seed;
  sServer = settings.str("server");
  sSlot = settings.str("slot");
  sPassword = settings.str("password");
  if (const char* env = getenv("TTYD_AP_SEED")) seed = env;
  if (const char* own = portSaveFilesRunApSeed()) seed = own; // (a save file's own seed for this start; "": none)
  if (seed.empty()) {
    // no seed file: with a server, the seed is the server's (its placements by LocationScouts)
    std::string server = settings.str("server");
    if (const char* env = getenv("TTYD_AP_SERVER")) server = env;
    if (!server.empty() && portLabOn("archipelago")) { // (a Lab: port/include/port/labs.h)
      sServerSeed = true;
      std::string slot = sSlot;
      if (const char* env = getenv("TTYD_AP_SLOT")) slot = env;
      SDL_Log("archipelago: no seed file; the server's seed");
      portApConnect(server.c_str(), slot.c_str(), sPassword.c_str());
      return;
    }
    startBuiltIn();
    return;
  }
  if (!loadSeed(seed)) {
    SDL_Log("archipelago: %s", sSeed.error.c_str());
    return;
  }
  sRunSeed = seed;
  sNativePlace = portLabOn("archipelago") && !modInstalled(); // (a seed file without the mod: only the places the game reads as items)
  if (sNativePlace) {
    apEnemiesFromSeedFiles(sSeed.enemiesBin, sSeed.bossesBin, sSeed.options); // (the mod's own otherwise)
  }
  writeOptions();
  place(nullptr);
  lowerSellPrices();
  SDL_Log("archipelago: seed %s, %s (%d placements)", sSeed.seedName.c_str(), sSeed.playerName.c_str(),
          int(sSeed.placements.size()));
  std::string server = settings.str("server");
  if (const char* env = getenv("TTYD_AP_SERVER")) server = env;
  if (!server.empty()) {
    portApConnect(server.c_str(), settings.str("slot").empty() ? sSeed.playerName.c_str() : settings.str("slot").c_str(),
                  settings.str("password").c_str());
  }
}

void portApAreaLinked(const char* area) {
  sLastArea = area != nullptr ? area : "";
  if (sSeed.loaded) place(area);
  watchArea(); // (the area's places, for the pickups' sources)
  portOpenAreaLinked(area); // an open-world file's own items, over a run's (port/open_world.h)
}

// a session connected once and not ended by the player (nor refused): still on while it connects again
// (portApSessionLive)
static bool sEverConnected = false;

void portApConnect(const char* server, const char* slot, const char* password) {
  auto& s = sSession;
  sEverConnected = false;
  if ((!sSeed.loaded || sSeed.builtIn) && portLabOn("archipelago")) {
    sServerSeed = true; // (no seed file in play: the server's seed, over the built-in randomizer's)
  }
  port_ap_native::reconnectReset();
  port_pcap::reset();
  port_ap::Client::Callbacks cb;
  cb.connected = [](const Json& data, const std::set<int64_t>& checked) {
    auto& s = sSession;
    sEverConnected = true;
    s.slotData = data;
    s.sent = checked;
    s.pushedFlags.clear();
    s.goalSent = false;
    port_ap_native::reconnectReset();
    if (s.client->game() == PCAP_GAME) {
      // a slot of Paper Cut's own world (papercut_ap.h): none of TTYD's seed, placements or game side
      s.native = false;
      sNativePlace = false;
      sServerSeed = false;
      portApNativeSet(0);
      s.hints.clear();
      const Json* dl = data.get("death_link");
      s.deathLink = sDeathLinkSetting == 1 || (sDeathLinkSetting < 0 && dl != nullptr && dl->n != 0);
      if (s.deathLink) s.client->setTags({"AP", "DeathLink"});
      port_pcap::connected(*s.client, data, checked);
      return;
    }
    s.native = portLabOn("archipelago") && !modInstalled();
    sNativePlace = s.native;
    portApNativeSet(s.native);
    SDL_Log("archipelago: %s", s.native ? "the game's side built in" : "the game's side is the TTYD AP mod");
    if (!s.native && !modSide()) {
      SDL_Log("archipelago: %s", kNoModText);
    }
    s.hints.clear();
    // $TTYD_AP_SAY (tests): the Start menu page's commands, as its rows send them ("!hint X;!getitem Y")
    if (const char* say = getenv("TTYD_AP_SAY")) {
      std::string all = say;
      for (size_t at = 0; at <= all.size();) {
        const size_t end = std::min(all.find(';', at), all.size());
        if (end > at) s.client->say(all.substr(at, end - at));
        at = end + 1;
      }
    }
    // DeathLink: as the slot's options say, unless the settings say
    const Json* dl = data.get("death_link");
    s.deathLink = sDeathLinkSetting == 1 || (sDeathLinkSetting < 0 && dl != nullptr && dl->n != 0);
    if (s.deathLink) s.client->setTags({"AP", "DeathLink"});
    if (sServerSeed) {
      // the seed is the server's: the slot's options, then every location's item (LocationInfo)
      sSeed = Seed{};
      sSeed.options = data;
      sSeed.player = s.client->slot();
      sSeed.playerName = s.settings.slot;
      sSeed.seedName = s.client->seedName();
      std::vector<int64_t> all(s.client->missingLocations().begin(), s.client->missingLocations().end());
      all.insert(all.end(), checked.begin(), checked.end());
      s.client->scout(all);
      SDL_Log("archipelago: asking the server for %d locations' items", int(all.size()));
      if (s.native) {
        apEnemiesFromSlotData(data, sSeed.seedName, s.client->slot()); // (the mod's own otherwise)
        // The apworld's slot data carries the options its own client needs (the goal, the sanities, the skips),
        // not the ones only its patch file has (__init__.py's fill_slot_data vs Rom.py's options.json): Full Run
        // Bar, Permanent Peekaboo, 0 BP First Attack, the Experience Multiplier, the badge and partner costs,
        // Block Visibility, the starting stats and the rest stay the game's own. Said once, with the way to
        // have them: the slot's .apttyd chosen as the seed (its options.json has every one)
        if (data.get("full_run_bar") == nullptr && data.get("experience_multiplier") == nullptr) {
          SDL_Log("archipelago: the slot data has no patch-file options (full_run_bar, peekaboo, first_attack, "
                  "experience_multiplier, badge costs, block_visibility, starting stats): the game's own until "
                  "the slot's .apttyd is chosen as the seed");
          port_ap_native::notice(portTrf("Some of this seed's options (Full Run Bar, Permanent Peekaboo and "
                                         "more) are only in its .apttyd file: choose it as the seed in "
                                         "the settings' Archipelago tab, then start again."));
        }
      }
    }
    watchArea();
    // remote items, then: the server sends this slot's own finds too
    if (const Json* r = data.get("remote_items"); r != nullptr && r->n != 0) {
      // (items_handling is fixed at connect: 0b111 covers both)
    }
  };
  cb.items = [](int index, const std::vector<port_ap::NetworkItem>& items) {
    auto& v = sSession.items;
    if (index == 0) v.clear();
    if (size_t(index) <= v.size()) {
      v.resize(index);
      v.insert(v.end(), items.begin(), items.end());
    }
  };
  cb.print = [](const std::string& text) {
    SDL_Log("archipelago: %s", text.c_str());
    auto& m = sSession.messages;
    m.push_back(text);
    while (m.size() > 200) m.pop_front();
  };
  cb.hint = [](const port_ap::NetworkItem& item, int receiving, bool found, const std::string& text) {
    auto& s = sSession;
    if (!s.client || (receiving != s.client->slot() && item.player != s.client->slot())) return;
    for (auto& h : s.hints) {
      if (h.item.location == item.location && h.item.player == item.player) {
        h.found = found; // (the same hint again: whether it's found now)
        return;
      }
    }
    s.hints.push_back({item, receiving, found, text});
    SDL_Log("archipelago: hint: %s", text.c_str());
  };
  cb.deathLink = [](const std::string& source, const std::string& cause) {
    if (sSession.native || port_pcap::on()) {
      port_ap_native::deathLinkIn(source, cause);
      return;
    }
    SDL_Log("archipelago: DeathLink from %s: %s", source.c_str(), cause.c_str());
    sSession.deathFromServer = true;
    *low(kKillMario) = 1;
  };
  cb.locationInfo = [](const std::vector<port_ap::NetworkItem>& items) {
    if (!sServerSeed) return;
    int n = 0;
    for (const port_ap::NetworkItem& i : items) {
      const TtydApLocation* loc = locationById(i.location);
      if (loc == nullptr || loc->name[0] == '\0') continue;
      const TtydApItem* it = itemById(i.item);
      const int price = i.player == sSeed.player && it != nullptr ? portApBuyPrice(it->romId) : 20;
      sSeed.placements[loc->name] = {i.item, i.player, price > 0 ? price : 20};
      n++;
    }
    sSeed.loaded = true;
    if (!sSession.native) writeOptions(); // (the mod reads the slot's options where a seed file puts them)
    place(nullptr);
    if (!sLastArea.empty()) place(sLastArea.c_str()); // (the area Mario is in: written again)
    watchArea();
    SDL_Log("archipelago: the server's seed: %d placements", n);
  };
  s.client = std::make_unique<port_ap::Client>(cb);
  port_ap::Settings settings;
  settings.server = server;
  settings.slot = slot;
  settings.password = password;
  settings.game = kGame;
  settings.otherGames = {PCAP_GAME}; // (a slot of Paper Cut's own world: papercut_ap.h)
  settings.itemsHandling = 0b111;
  settings.tags = {"AP"};
  settings.uuid = port_ap_native::uuid(sUserPath);
  s.settings = settings;
  s.client->start(settings);
  writeSettings(server, slot, password);
}

void portApSetSeed(const char* path) {
  sNextSeed = path;
  writeSettings(sServer, sSlot, sPassword);
}

const char* portApSeedPath(void) { return sNextSeed.c_str(); }

const char* portApRunSeed(void) { return sRunSeed.c_str(); }

const char* portApSlotName(void) { return sSeed.loaded && !sSeed.builtIn ? sSeed.playerName.c_str() : ""; }

void portApDisconnect(void) {
  sEverConnected = false;
  if (sSession.client) sSession.client->stop();
}

void portApSetDeathLink(int mode) {
  sDeathLinkSetting = mode < 0 ? -1 : mode > 0 ? 1 : 0;
  writeSettings(sServer, sSlot, sPassword);
}

int portApDeathLink(void) { return sDeathLinkSetting; }

const char* portApServer(void) { return sServer.c_str(); }

const char* portApSlot(void) { return sSlot.c_str(); }

const char* portApPassword(void) { return sPassword.c_str(); }

int portApConnected(void) {
  return sSession.client && sSession.client->status() == port_ap::Status::Connected ? 1 : 0;
}

int portApSessionLive(void) {
  // connected, or connected before and connecting again (portApFrame's reconnectDue): a state put back meanwhile
  // would roll the file's received index back, and the server's items sent again on the reconnect given twice
  if (!sSession.client || !sEverConnected) return 0;
  const port_ap::Status st = sSession.client->status();
  if (st == port_ap::Status::Off || (st == port_ap::Status::Failed && sSession.client->refused())) return 0;
  return 1;
}

// the client's status (ap_client.cpp, set on its own thread in English) in the menu language, here on the game's:
// its fixed words looked up, the server's address, the slot's name and the server's own reason kept as they are
// (J1 #3, r70_apgrad: "connected as Mario", "the server refused: ..." stayed English in every language)
// The words looked up either for Paper Cut's own pages (portTr: UTF-8) or for the game's font (portTrGame: the
// release's encoding, Shift-JIS with the JP font's own kana on the Japanese one, where a UTF-8 line with a kanji its
// font lacks turned whole into '?'s); a %s filled in (an address, a slot's name, a seed's) goes into the same
// encoding.
struct StatusTr {
  bool game;
  std::string tr(const char* english) const { return game ? portTrGame(english) : portTr(english); }
  std::string arg(const std::string& utf8) const {
    if (!game) return utf8;
    char out[256];
    portTextForGame(utf8.c_str(), out, sizeof(out));
    return out;
  }
  std::string f(const char* english, const std::string& a, const std::string* b = nullptr) const {
    if (!game) {
      return b != nullptr ? portTrf(english, a.c_str(), b->c_str()) : portTrf(english, a.c_str());
    }
    const std::string fmt = tr(english), x = arg(a), y = b != nullptr ? arg(*b) : std::string();
    char out[512];
    if (b != nullptr) {
      std::snprintf(out, sizeof(out), fmt.c_str(), x.c_str(), y.c_str());
    } else {
      std::snprintf(out, sizeof(out), fmt.c_str(), x.c_str());
    }
    return out;
  }
};

static std::string trClientStatus(const std::string& m, const StatusTr& t) {
  static const struct {
    const char* prefix;
    const char* format;
  } kStatus[] = {
      {"connected as ", "connected as %s"},
      {"the server refused: ", "the server refused: %s"},
      {"connecting to ", "connecting to %s"},
  };
  const std::string whole = t.tr(m.c_str());
  if (whole != m) {
    return whole; // ("connecting to a server isn't in the browser yet": a whole text of its own)
  }
  if (m.rfind("can't connect to ", 0) == 0) {
    const size_t at = m.find(": ", 17);
    if (at != std::string::npos) {
      const std::string why = m.substr(at + 2);
      return t.f("can't connect to %s: %s", m.substr(17, at - 17), &why);
    }
  }
  for (const auto& k : kStatus) {
    const size_t n = strlen(k.prefix);
    if (m.compare(0, n, k.prefix) == 0) {
      std::string rest = m.substr(n);
      if (rest == "no reason given") {
        return t.f(k.format, t.tr("no reason given"));
      }
      return t.f(k.format, rest);
    }
  }
  return t.arg(m);
}

static std::string apStatus(const StatusTr& t) {
  std::string text;
  if (sServerSeed && sSession.client) {
    text = trClientStatus(sSession.client->message(), t);
  } else if (sSeed.builtIn) {
    text = t.f("the built-in randomizer's %s (no server)", portRandoActive());
  } else if (!sSeed.loaded) {
    text = sSeed.error.empty() ? t.tr("no seed") : t.tr(sSeed.error.c_str());
  } else if (!sSession.client) {
    text = t.f("seed %s (%s), not connected", sSeed.seedName, &sSeed.playerName);
  } else {
    text = trClientStatus(sSession.client->message(), t);
    if (!sSession.native && !modSide()) { // (the built-in side needs no mod)
      text += std::string(" - ") + t.tr(kNoModText);
    }
  }
  return text;
}

const char* portApStatus(void) {
  static std::string text;
  text = apStatus(StatusTr{false});
  return text.c_str();
}

const char* portApStatusGame(void) {
  static std::string text;
  text = apStatus(StatusTr{true});
  return text.c_str();
}

void portApLauncherFrame(void) {
  if (sSession.client) sSession.client->pollJoin();
}

void portApFrame(void) {
  auto& s = sSession;
  if (sSeed.builtIn) pm64Frame();
  movesFrame();
  if (!s.client) return;
  s.client->poll();
  // a dropped connection is made again by itself; one that never connected stays failed, its reason shown
  // (tried again every few seconds, it read "connecting" for good, the reason up only between tries)
  if (sEverConnected && port_ap_native::reconnectDue(*s.client)) {
    s.client->start(s.settings); // (the connection dropped: again, as it was)
    return;
  }
  if (s.client->status() != port_ap::Status::Connected || !s.native) releaseRunHolds(); // (the player's own again)
  if (s.client->status() != port_ap::Status::Connected) return;
  if (port_pcap::on()) {
    port_ap_native::deathLinkFrame(*s.client, s.deathLink, portModeLeaveLabel() == nullptr);
    port_pcap::frame(*s.client, s.items);
    return;
  }
  if (s.native) {
    // DeathLink every frame, before the file's gate below: a Game Over is a sequence of its own
    // (SEQ_GAME_OVER is no file's), so behind that gate it was never seen: no death went out, and
    // a death taken in stayed "ours" and swallowed the next real one. While a mode of Paper Cut's
    // runs (a roguelike run, a challenge) its losses are its own: none goes out, none comes in.
    port_ap_native::deathLinkFrame(*s.client, s.deathLink, portModeLeaveLabel() == nullptr);
  }
  if (!saveLoaded()) return;
  if (otherSlotsFile()) return; // (a Paper Cut slot's file: none of this slot's)
  if (s.native) {
    port_ap_native::Lookups lookups;
    lookups.romOf = [](int64_t item) { return nativeRom(romOf(port_ap::NetworkItem{item, 0, 0, 0})); };
    lookups.givenInGame = givenInGame;
    if (portModeLeaveLabel() == nullptr) { // (a mode's run lends its own pouch: items wait until it's over)
      apOpenFile();
      applyRules();
      port_ap_native::giveItems(*s.client, s.items, receivedIndex(), lookups);
    }
    checkLocations();
    if (portModeLeaveLabel() == nullptr) apScenePlaces();
    checkGoalNative();
  } else {
    receiveItems();
    pushFlags();
    checkLocations();
    checkGoal();
    checkDeath();
  }
  const std::string room = portApMapName();
  if (room != s.lastRoom) {
    s.lastRoom = room;
    s.client->setValue("ttyd_room_" + std::to_string(0) + "_" + std::to_string(s.client->slot()), port_json::string(room));
  }
}

} // extern "C"

// --- the session, for the Start menu's tracker and hints (ap_native_session.h) ---
namespace port_ap_native {

port_ap::Client* sessionClient() { return sSession.client.get(); }

const std::set<int64_t>& sessionChecked() { return sSession.sent; }

bool sessionPlacement(int64_t location, int64_t& item, int& player) {
  const TtydApLocation* loc = locationById(location);
  if (loc == nullptr) return false;
  const auto p = sSeed.placements.find(loc->name);
  if (p == sSeed.placements.end()) return false;
  item = std::get<0>(p->second);
  player = std::get<1>(p->second);
  return true;
}

std::vector<HintLine> sessionHints() {
  std::vector<HintLine> out;
  for (const auto& h : sSession.hints) out.push_back({h.text, h.found});
  return out;
}

std::vector<std::string> sessionMessages() {
  return std::vector<std::string>(sSession.messages.begin(), sSession.messages.end());
}

std::string locationName(int64_t location) {
  const TtydApLocation* loc = locationById(location);
  if (loc != nullptr && loc->name[0] != '\0') return loc->name;
  port_ap::Client* c = sessionClient();
  return c != nullptr ? c->locationName(location, c->slot()) : "location " + std::to_string(location);
}

} // namespace port_ap_native
