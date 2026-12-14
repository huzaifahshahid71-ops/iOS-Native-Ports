// An Archipelago seed's enemy and boss randomizers: the client's side
// (ap_enemies.h; the game's, port/src/common/ap_enemies_pc.c). Written from
// the TTYD apworld's public sources (MIT: its tables, Enemy.py's and
// Boss.py's grouping rules, Rom.py's enemies.bin and bosses.bin layout) and
// the decomp; nothing here comes from the TTYD AP mod.
//
// Each table fight is found in the executable by name, in every REL that
// defines it (rel_<rel>__btlgrp_..., as game_names.cpp finds a REL's
// globals), with the group whose units set its stats and the units' kinds'
// fixed-damage weapons (their attack), then handed to the game's side.
#include "ap_enemies.h"

#include "ap_log.h"
#include "ttyd_ap_enemies.h"
#include "port/ap_enemies.h"

#include <cctype>
#include <cstddef>
#include <cstring>
#include <iterator>
#include <random>
#include <set>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <dlfcn.h>
#endif

using port_json::Json;

namespace {

static_assert(TTYD_AP_ENEMY_MAX_UNITS <= PORT_AP_ENEMIES_UNITS, "a lineup the game's side can't hold");

constexpr int kEncounters = int(std::size(kTtydApEncounters));
constexpr int kBosses = int(std::size(kTtydApBosses));

using Lineup = std::vector<uint8_t>;

void* findExport(const std::string& name) {
#ifdef _WIN32
  return reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(nullptr), name.c_str()));
#else
  return dlsym(RTLD_DEFAULT, name.c_str());
#endif
}

// a REL's global: rel_<rel>__name
void* relGlobal(const std::string& rel, const std::string& name) {
  return findExport("rel_" + rel + "__" + name);
}

// a REL file's static: through the pointer the build exports for it (as game_names.cpp reads them)
void* relStatic(const std::string& rel, const std::string& path, const std::string& name) {
  std::string id = path.substr(0, path.size() - 2); // (".c")
  for (char& c : id) c = std::isalnum(static_cast<unsigned char>(c)) ? c : '_';
  void* p = findExport("rel_" + rel + "__port_static__" + id + "__" + name);
  return p != nullptr ? *static_cast<void* const*>(p) : nullptr;
}

std::vector<std::string> words(const char* s) {
  std::vector<std::string> out;
  std::string w;
  for (; s != nullptr && *s != '\0'; s++) {
    if (*s == ' ') {
      if (!w.empty()) out.push_back(w);
      w.clear();
    } else {
      w += *s;
    }
  }
  if (!w.empty()) out.push_back(w);
  return out;
}

// the REL names the game's side keeps (pointers that last)
const char* relName(const std::string& rel) {
  static std::set<std::string> names;
  return names.insert(rel).first->c_str();
}

int option(const Json& j, const char* key, int fallback) {
  const Json* v = j.get(key);
  if (v == nullptr) return fallback;
  if (v->type == Json::Bool) return v->b ? 1 : 0;
  if (v->type == Json::Number) return int(v->n);
  return fallback;
}

Lineup vanilla(const uint8_t* ids, int count) {
  return Lineup(ids, ids + count);
}

struct Options {
  int enemyRando = 0, formations = 0, enemyStats = 0, bossRando = 0, bossStats = 1, bossNerfs = 1;
};

// The lineups to the game's side: every table group (each REL's copy), changed or not, then the
// units' weapons; on when any fight changed.
void apply(const std::vector<Lineup>& enemies, const std::vector<int>& statsFrom, const std::vector<Lineup>& bosses,
           const Options& o, const char* what) {
  portApEnemiesClear();
  portApEnemiesSetOptions(o.enemyRando, o.formations, o.enemyStats, o.bossRando, o.bossStats, o.bossNerfs);
  int found = 0, missing = 0;
  auto add = [&](const char* name, const char* rels, bool boss, const Lineup& ids, const TtydApEncounter* stats,
                 const uint8_t* tableIds, int tableCount) {
    for (const std::string& rel : words(rels)) {
      void* group = relGlobal(rel, name);
      if (group == nullptr) {
        missing++;
        continue;
      }
      void* from = group;
      if (stats != nullptr) {
        // the stats' group in this REL, else in the first that has it
        from = relGlobal(rel, stats->name);
        for (const std::string& r : words(stats->rels)) {
          if (from == nullptr) from = relGlobal(r, stats->name);
        }
        if (from == nullptr) from = group;
      }
      found += portApEnemiesAddFight(static_cast<BattleGroupSetup*>(group), name, relName(rel), boss ? 1 : 0,
                                     ids.data(), int(ids.size()), static_cast<const BattleGroupSetup*>(from),
                                     tableIds, tableCount);
    }
  };
  for (int i = 0; i < kEncounters; i++) {
    const TtydApEncounter& e = kTtydApEncounters[i];
    const int src = statsFrom[i];
    add(e.name, e.rels, false, enemies[i], src != i ? &kTtydApEncounters[src] : nullptr, e.ids, e.count);
  }
  for (int i = 0; i < kBosses; i++) {
    const TtydApBoss& b = kTtydApBosses[i];
    add(b.name, b.rels, true, bosses[i], nullptr, b.ids, b.count);
  }
  // the units' attacks: their fixed-damage weapons
  int kinds = 0;
  for (const TtydApUnitFile& f : kTtydApUnitFiles) {
    std::vector<const void*> weapons;
    for (const std::string& w : words(f.weapons)) {
      void* p = w.compare(0, 2, "s:") == 0 ? relStatic(f.rel, f.path, w.substr(2)) : relGlobal(f.rel, w.substr(2));
      if (p != nullptr) weapons.push_back(p);
    }
    for (const std::string& k : words(f.kinds)) {
      if (void* kind = relGlobal(f.rel, k)) {
        portApEnemiesAddWeapons(kind, weapons.data(), int(weapons.size()));
        kinds++;
      }
    }
  }
  const int changed = portApEnemiesCommit();
  portApLog("archipelago: enemies (%s): %d fights changed; %d table groups found, %d not in this build, %d unit kinds",
            what, changed, found, missing, kinds);
}

// --- a seed file's ---

// enemies.bin / bosses.bin (Rom.py): a big-endian count, then each fight's units (a count byte, the
// ids); enemies.bin may end in "EFM1" and a big-endian source fight per fight (singular formations:
// the formation whose units set the stats). Then padding.
bool readLineups(const std::vector<uint8_t>& b, int expect, std::vector<Lineup>& out, std::vector<int>* sources,
                 std::string& why) {
  if (b.size() < 2) {
    why = "too short";
    return false;
  }
  const int n = (b[0] << 8) | b[1];
  if (n != expect) {
    why = std::to_string(n) + " fights, the table has " + std::to_string(expect);
    return false;
  }
  size_t p = 2;
  std::vector<Lineup> lineups(n);
  for (int i = 0; i < n; i++) {
    const int c = p < b.size() ? b[p++] : 0;
    if (c <= 0 || c > TTYD_AP_ENEMY_MAX_UNITS || p + size_t(c) > b.size()) {
      why = "fight " + std::to_string(i) + " has " + std::to_string(c) + " units";
      return false;
    }
    lineups[i].assign(b.begin() + p, b.begin() + p + c);
    p += size_t(c);
  }
  if (sources != nullptr && p + 4 <= b.size() && std::memcmp(&b[p], "EFM1", 4) == 0) {
    p += 4;
    if (p + 2 * size_t(n) > b.size()) {
      why = "a short EFM1 trailer";
      return false;
    }
    for (int i = 0; i < n; i++, p += 2) {
      const int src = (b[p] << 8) | b[p + 1];
      (*sources)[i] = src < n ? src : i;
    }
  }
  out = std::move(lineups);
  return true;
}

// --- a server's seed: Enemy.py's and Boss.py's draws (vanilla_groups) ---

uint32_t drawSeed(const char* what, const std::string& seedName, int slot) {
  uint64_t h = 1469598103934665603ull;
  const std::string text = std::string(what) + "|" + seedName + "|" + std::to_string(slot);
  for (unsigned char c : text) h = (h ^ c) * 1099511628211ull;
  return uint32_t(h ^ (h >> 32));
}

// random.shuffle's walk, on mt19937's numbers (the same on every platform, unlike std::shuffle)
void shuffleGroups(std::vector<Lineup>& v, std::mt19937& rng) {
  for (size_t i = v.size(); i > 1; i--) {
    const size_t j = size_t(rng() % uint32_t(i));
    std::swap(v[i - 1], v[j]);
  }
}

// each fight of `fights` takes the first group of its size from its bucket
void dealBySize(const std::vector<int>& fights, std::vector<Lineup>& bucket, std::vector<Lineup>& out) {
  for (int f : fights) {
    for (size_t g = 0; g < bucket.size(); g++) {
      if (bucket[g].size() == out[f].size()) {
        out[f] = std::move(bucket[g]);
        bucket.erase(bucket.begin() + std::ptrdiff_t(g));
        break;
      }
    }
  }
}

} // namespace

bool apEnemiesFromSeedFiles(const std::vector<uint8_t>& enemiesBin, const std::vector<uint8_t>& bossesBin,
                            const Json& options) {
  std::vector<Lineup> enemies(kEncounters), bosses(kBosses);
  std::vector<int> sources(kEncounters);
  for (int i = 0; i < kEncounters; i++) {
    enemies[i] = vanilla(kTtydApEncounters[i].ids, kTtydApEncounters[i].count);
    sources[i] = i;
  }
  for (int i = 0; i < kBosses; i++) bosses[i] = vanilla(kTtydApBosses[i].ids, kTtydApBosses[i].count);
  std::string why;
  if (!enemiesBin.empty() && !readLineups(enemiesBin, kEncounters, enemies, &sources, why)) {
    portApLog("archipelago: enemies.bin doesn't fit this client's enemy table (%s): the fights stay as they are",
              why.c_str());
    apEnemiesOff();
    return false;
  }
  if (!bossesBin.empty() && !readLineups(bossesBin, kBosses, bosses, nullptr, why)) {
    portApLog("archipelago: bosses.bin doesn't fit this client's boss table (%s): the fights stay as they are",
              why.c_str());
    apEnemiesOff();
    return false;
  }
  Options o;
  o.enemyRando = option(options, "enemy_randomizer", 0);
  o.formations = option(options, "enemy_formations", 0);
  o.enemyStats = option(options, "enemy_stat_scaling", 0);
  o.bossRando = option(options, "boss_randomizer", 0);
  o.bossStats = option(options, "boss_stat_scaling", 1);
  o.bossNerfs = option(options, "boss_scaling_nerfs", 1);
  apply(enemies, sources, bosses, o, "the seed file's");
  return true;
}

void apEnemiesFromSlotData(const Json& slotData, const std::string& seedName, int slot) {
  Options o;
  o.enemyRando = option(slotData, "enemy_randomizer", 0);
  o.formations = option(slotData, "enemy_formations", 0); // (as the apworld reads its own slot data)
  o.bossRando = option(slotData, "boss_randomizer", 0);
  const bool noIntermissions = option(slotData, "disable_intermissions", 0) != 0;
  // (the stat scaling options aren't in the slot data: their defaults)
  std::vector<Lineup> enemies(kEncounters), bosses(kBosses);
  std::vector<int> sources(kEncounters);
  for (int i = 0; i < kEncounters; i++) {
    enemies[i] = vanilla(kTtydApEncounters[i].ids, kTtydApEncounters[i].count);
    sources[i] = i;
  }
  for (int i = 0; i < kBosses; i++) bosses[i] = vanilla(kTtydApBosses[i].ids, kTtydApBosses[i].count);

  if (o.enemyRando == 1 || o.enemyRando == 2) {
    std::mt19937 rng(drawSeed("enemies", seedName, slot));
    const bool singular = o.formations == 1;
    // the buckets: by the apworld's REL (within_chapter), in the order they first come, or one
    std::vector<std::string> keys;
    std::vector<std::vector<int>> members;
    for (int i = 0; i < kEncounters; i++) {
      if (singular && kTtydApEncounters[i].formation != 1) continue;
      const std::string key = o.enemyRando == 1 ? kTtydApEncounters[i].rel : "__ALL__";
      size_t k = 0;
      while (k < keys.size() && keys[k] != key) k++;
      if (k == keys.size()) {
        keys.push_back(key);
        members.emplace_back();
      }
      members[k].push_back(i);
    }
    for (const std::vector<int>& m : members) {
      std::vector<Lineup> groups;
      for (int i : m) groups.push_back(enemies[i]);
      shuffleGroups(groups, rng);
      dealBySize(m, groups, enemies);
    }
    if (singular) {
      // every later formation fights its first formation's lineup, which sets its stats too (EFM1)
      for (int i = 0; i < kEncounters; i++) {
        sources[i] = kTtydApEncounters[i].first;
        if (kTtydApEncounters[i].formation != 1) enemies[i] = enemies[sources[i]];
      }
    }
  }
  if (o.bossRando >= 1 && o.bossRando <= 3) {
    std::mt19937 rng(drawSeed("bosses", seedName, slot));
    std::vector<int> pool;
    for (int i = 0; i < kBosses; i++) {
      const TtydApBoss& b = kTtydApBosses[i];
      if ((o.bossRando == 1 && b.mini) || (o.bossRando == 2 && !b.mini)) continue;
      if (noIntermissions && std::strcmp(b.name, "btlgrp_muj_muj_kanbu") == 0) continue;
      pool.push_back(i);
    }
    std::vector<Lineup> groups;
    for (int i : pool) groups.push_back(bosses[i]);
    shuffleGroups(groups, rng);
    dealBySize(pool, groups, bosses);
  }
  apply(enemies, sources, bosses, o, "drawn for the server's seed");
}

void apEnemiesOff() {
  portApEnemiesClear();
}
