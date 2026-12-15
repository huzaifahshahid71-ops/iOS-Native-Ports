// The randomizer's check tracker (port/include/port/rando_tracker.h): the
// places the seed shuffled, by area, from the generator's own tracking
// (rando_gen.cpp's track) over this file's open world or this run's seed.
// Then the finds' importance and the seeds played (port/include/port/rando_seeds.h).
#include "port/rando_tracker.h"
#include "port/open_world.h"
#include "open_world_file.h"
#include "rando_gen.h"
#include "ttyd_ap.h"
#include "ttyd_ap_data.h"
#include "ttyd_rando.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/rando_seeds.h"
#include "port/settings.h"
#include "port/item_wheel.h"
#include "port/move_items.h"
#include "port/discover.h"
#include "port/tr.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {

struct Place {
  std::string room, name;
  int state;
  int location; // kTtydApLocations index
};

struct Area {
  PortTrackerArea info;
  std::string name;
  std::vector<Place> places;
};

std::vector<Area> sAreas;
bool sAvailable = false, sLogic = false;

// The seed in play: this file's open world, else this run's
bool seedInPlay(ttyd_rando::Options& o, std::vector<ttyd_rando::Placement>& placements,
                std::vector<std::pair<int, int>>& moves) {
  if (portOpenApFile()) return false; // (an Archipelago file: the server's seed, the Start menu's tracker)
  if (portOpenOn()) {
    portOpenFileOptions(o);
    const ttyd_rando::Result r = ttyd_rando::generate(o);
    if (!r.ok) return false;
    placements = r.placements;
    moves = r.moves;
    return true;
  }
  return portRandoRunSeed(o, placements);
}

// (made again only when the seed changes: the generator takes a while; a
// file's seed that can't be made is kept too, or every refresh would try it
// again, up to the generator's every try)
struct Cache {
  ttyd_rando::Options o;
  std::vector<ttyd_rando::Placement> placements;
  std::vector<std::pair<int, int>> moves; // (the open world's: Partner moves)
  bool open = false, ok = false;
} sCache;

bool cached(ttyd_rando::Options& o, std::vector<ttyd_rando::Placement>& placements) {
  if (portOpenOn()) {
    ttyd_rando::Options now;
    portOpenFileOptions(now);
    const ttyd_rando::Options& c = sCache.o;
    if (sCache.open && c.seed == now.seed && c.pools == now.pools && c.goalStars == now.goalStars && c.goalShines == now.goalShines &&
        c.pcLogic == now.pcLogic && c.logicLevel == now.logicLevel && c.tricks == now.tricks && c.extra == now.extra &&
        c.entrances == now.entrances) {
      o = sCache.o;
      placements = sCache.placements;
      return sCache.ok;
    }
  } else if (!sCache.open && sCache.ok) {
    o = sCache.o;
    placements = sCache.placements;
    return true;
  }
  sCache = Cache();
  sCache.open = portOpenOn() != 0;
  sCache.ok = seedInPlay(sCache.o, sCache.placements, sCache.moves);
  o = sCache.o;
  placements = sCache.placements;
  return sCache.ok;
}

// --- Why can I reach this? (ttyd_rando::why) ---
// Worked out on a thread of its own, one place at a time: each try is a sweep of the logic, and a place with
// many items in hand takes dozens. The last refresh's seed and state are its inputs; its answers are kept by
// place until the state changes (a refresh with other items in hand or other places found).
struct WhyInputs {
  ttyd_rando::Options o;
  std::vector<ttyd_rando::Placement> placements;
  std::vector<int64_t> held;
  std::vector<int> found;
};
struct WhyDone {
  const WhyInputs* in;
  int location;
  ttyd_rando::Why why;
};
struct WhyShared {
  std::mutex lock;                     // everything below
  std::shared_ptr<const WhyInputs> in; // the last refresh's
  std::vector<WhyDone> done;           // (kept by place for these inputs)
};
// Heap-allocated so detached worker threads never touch destroyed statics on exit().
WhyShared& sWhyShared = *new WhyShared;
std::mutex& sWhyLock = sWhyShared.lock;
std::shared_ptr<const WhyInputs>& sWhyIn = sWhyShared.in;
std::vector<WhyDone>& sWhyDone = sWhyShared.done;
bool sWhyBusy = false;

void whyInputs(const ttyd_rando::Options& o, const std::vector<ttyd_rando::Placement>& placements,
               const std::vector<int64_t>& held, const std::vector<int>& found) {
  std::lock_guard<std::mutex> hold(sWhyLock);
  if (sWhyIn && sWhyIn->held == held && sWhyIn->found == found && sWhyIn->placements.size() == placements.size() &&
      sWhyIn->o.seed == o.seed && sWhyIn->o.extra == o.extra && sWhyIn->o.tricks == o.tricks &&
      sWhyIn->o.logicLevel == o.logicLevel && sWhyIn->o.entrances == o.entrances && sWhyIn->o.logic == o.logic) {
    return; // (the same state: the answers stand)
  }
  auto in = std::make_shared<WhyInputs>();
  in->o = o;
  in->placements = placements;
  in->held = held;
  in->found = found;
  sWhyIn = in;
  sWhyDone.clear(); // (a running job's answer is for the old inputs: dropped when it lands)
}

// the answer for a place now (true), or false while it is worked out (one started if none is running)
bool whyOf(int location, ttyd_rando::Why& out) {
  std::lock_guard<std::mutex> hold(sWhyLock);
  if (!sWhyIn) return false;
  for (const WhyDone& d : sWhyDone) {
    if (d.in == sWhyIn.get() && d.location == location) {
      out = d.why;
      return true;
    }
  }
  if (sWhyBusy) return false;
  sWhyBusy = true;
  std::shared_ptr<const WhyInputs> in = sWhyIn;
  std::thread([in, location] {
    ttyd_rando::Why w = ttyd_rando::why(in->o, in->placements, in->held, in->found, location);
    std::lock_guard<std::mutex> hold(sWhyLock);
    sWhyBusy = false;
    if (in != sWhyIn) return; // (the state moved on meanwhile)
    sWhyDone.push_back({in.get(), location, std::move(w)});
  }).detach();
  return false;
}

// An item's name for the reason: the game's own text (its encoding), as the pause menus show it
std::string whyItemName(int64_t id, int count) {
  char buf[96];
  if (id == 0) { // the Crystal Stars
    std::snprintf(buf, sizeof(buf), portTrGame(count == 1 ? "%d Crystal Star" : "%d Crystal Stars"), count);
    return buf;
  }
  if (const int p = ttyd_rando::partnerOf(id); p > 0) {
    return portMoveItemsPartner(ttyd_rando::moveIndex(p, 0)); // (the party's names, Yoshi's as he was named)
  }
  const char* name = ttyd_rando::itemName(id);
  int rom = 0;
  if (std::strcmp(name, "Progressive Hammer") == 0) {
    rom = count >= 2 ? 0x0B : 0x0A; // the Ultra, the Super Hammer
    count = 1;
  } else if (std::strcmp(name, "Progressive Boots") == 0) {
    rom = count >= 2 ? 0x08 : 0x07; // the Ultra, the Super Boots
    count = 1;
  } else {
    rom = ttyd_rando::gameItemOf(id);
  }
  std::string out;
  if (rom > 0 && rom < 0x200) {
    out = portItemNameText(rom);
  } else {
    char game[96];
    portTextForGame(name, game, sizeof(game));
    out = game;
  }
  if (count > 1) {
    std::snprintf(buf, sizeof(buf), " x%d", count);
    out += buf;
  }
  return out;
}

} // namespace

std::vector<std::pair<int, int>> portRandoFileMoves() {
  if (!portOpenOn() || portOpenApFile()) return {};
  ttyd_rando::Options now;
  portOpenFileOptions(now);
  if (!(now.extra & ttyd_rando::kExtraMoves)) return {}; // (no seed made for a file without them)
  ttyd_rando::Options o;
  std::vector<ttyd_rando::Placement> placements;
  if (!cached(o, placements)) return {};
  return sCache.moves;
}

extern "C" {

int portTrackerRefresh(void) {
  sAreas.clear();
  sAvailable = false;
  sLogic = false;
  if (!portApInFile()) return 0;
  ttyd_rando::Options o;
  std::vector<ttyd_rando::Placement> placements;
  if (!cached(o, placements)) return 0;
  std::vector<int64_t> held;
  std::vector<int> found;
  portOpenFileState(placements, held, found);
  const std::vector<ttyd_rando::Tracked> t = ttyd_rando::track(o, placements, held, found);
  whyInputs(o, placements, held, found);
  sLogic = o.logicLevel != ttyd_rando::kNoLogic && (o.logic == ttyd_rando::kPaperCut || o.logic == ttyd_rando::kOpenWorld);
  std::vector<int> order; // areas in the logic's region order
  for (const ttyd_rando::Tracked& k : t) {
    if (std::find(order.begin(), order.end(), k.region) == order.end()) order.push_back(k.region);
  }
  std::sort(order.begin(), order.end());
  for (int region : order) {
    Area a;
    a.name = ttyd_rando::regionName(region);
    a.info = {nullptr, 0, 0, 0};
    for (const ttyd_rando::Tracked& k : t) {
      if (k.region != region) continue;
      const std::string full = kTtydApLocations[k.location].name;
      const size_t colon = full.find(": ");
      Place p;
      p.room = colon == std::string::npos ? std::string() : full.substr(0, colon);
      p.name = colon == std::string::npos ? full : full.substr(colon + 2);
      p.state = k.found ? PORT_TRACKER_FOUND : k.reachable ? PORT_TRACKER_REACHABLE : PORT_TRACKER_LOCKED;
      p.location = k.location;
      a.info.total++;
      a.info.found += k.found;
      a.info.reachable += !k.found && k.reachable;
      a.places.push_back(p);
    }
    sAreas.push_back(std::move(a));
  }
  for (Area& a : sAreas) a.info.name = a.name.c_str();
  sAvailable = !sAreas.empty();
  if (sAvailable && sLogic) portDiscoverReady("rando_why"); // (Why can I reach this?: there to try now)
  return sAvailable ? 1 : 0;
}

int portTrackerAvailable(void) { return sAvailable ? 1 : 0; }
int portTrackerHasLogic(void) { return sLogic ? 1 : 0; }
int portTrackerAreaCount(void) { return int(sAreas.size()); }

const PortTrackerArea* portTrackerArea(int i) {
  return i >= 0 && size_t(i) < sAreas.size() ? &sAreas[size_t(i)].info : nullptr;
}

int portTrackerPlaceCount(int area) {
  return area >= 0 && size_t(area) < sAreas.size() ? int(sAreas[size_t(area)].places.size()) : 0;
}

static const Place* placeAt(int area, int i) {
  if (area < 0 || size_t(area) >= sAreas.size()) return nullptr;
  const std::vector<Place>& p = sAreas[size_t(area)].places;
  return i >= 0 && size_t(i) < p.size() ? &p[size_t(i)] : nullptr;
}

const char* portTrackerPlaceName(int area, int i) {
  const Place* p = placeAt(area, i);
  return p != nullptr ? p->name.c_str() : "";
}

const char* portTrackerPlaceRoom(int area, int i) {
  const Place* p = placeAt(area, i);
  return p != nullptr ? p->room.c_str() : "";
}

int portTrackerPlaceState(int area, int i) {
  const Place* p = placeAt(area, i);
  return p != nullptr ? p->state : PORT_TRACKER_LOCKED;
}

const char* portTrackerPlaceWhy(int area, int i, int game) {
  static std::string text;
  static char utf8[512];
  const Place* p = placeAt(area, i);
  if (p == nullptr || !sLogic) return nullptr;
  if (p->state == PORT_TRACKER_LOCKED) {
    text = portTrGame("Not reachable yet with what Mario holds.");
  } else if (p->state == PORT_TRACKER_FOUND) {
    text = portTrGame("Found.");
  } else {
    ttyd_rando::Why w;
    if (!whyOf(p->location, w)) return nullptr;
    if (!w.reachable) {
      text = portTrGame("Not reachable yet with what Mario holds.");
    } else if (w.items.empty() && w.tricks.empty()) {
      text = portTrGame("Open from the start: nothing needed.");
    } else {
      std::string list;
      for (size_t k = 0; k < w.items.size(); k++) {
        if (k > 0) list += ", ";
        list += whyItemName(w.items[k].first, w.items[k].second);
      }
      if (!list.empty()) text = std::string(portTrGame("Reachable with:")) + " " + list + ".";
      else text = portTrGame("Reachable with nothing in hand.");
      for (const std::string& t : w.tricks) {
        char game[96];
        portTextForGame(t.c_str(), game, sizeof(game));
        text += std::string(" ") + portTrGame("Trick:") + " " + game + ".";
      }
    }
    portDiscoverUsed("rando_why");
  }
  portTextFromGame(text.c_str(), utf8, sizeof(utf8));
  static int sLogged = -1;
  static std::string sLoggedText;
  if (p->location != sLogged || sLoggedText != utf8) { // (tests: each reason once, as it is shown)
    sLogged = p->location;
    sLoggedText = utf8;
    std::printf("[tracker] why %s: %s\n", kTtydApLocations[p->location].name, utf8);
    std::fflush(stdout);
  }
  return game ? text.c_str() : utf8;
}

int portTrackerTotals(int* found, int* reachable) {
  int total = 0, f = 0, r = 0;
  for (const Area& a : sAreas) {
    total += a.info.total;
    f += a.info.found;
    r += a.info.reachable;
  }
  if (found != nullptr) *found = f;
  if (reachable != nullptr) *reachable = r;
  return total;
}

} // extern "C"

// --- Importance colours (port/include/port/rando_seeds.h): the seed in play's places found since the last look ---

namespace {

struct Finds {
  bool primed = false;           // the found set read once (what was found before isn't new)
  std::string seed;              // the seed it was read for
  std::vector<int> locations;    // the shuffled places (kTtydApLocations indexes)
  std::vector<int64_t> items;    // what each holds
  std::vector<char> found;       // as last seen
  unsigned pools = 0;
  int logic = 0, shines = 0;
} sFinds;

// what an item means for the seed (PORT_RANDO_*): as Archipelago classifies, by what the logic counts on
int kindOf(int64_t item, int logic, int shines) {
  static const int64_t kShine = ttyd_rando::itemByName("Shine Sprite");
  if (logic == ttyd_rando::kPaperCut || logic == ttyd_rando::kOpenWorld) {
    if (ttyd_rando::partnerOf(item) != 0 || ttyd_rando::paperCutPoolOf(item) == ttyd_rando::kKeyItems) {
      return PORT_RANDO_NEEDED;
    }
    if (shines > 0 && item == kShine) return PORT_RANDO_NEEDED;
  }
  const unsigned pool = ttyd_rando::poolOf(item);
  if (pool == ttyd_rando::kBadges || pool == ttyd_rando::kStarPieces || pool == ttyd_rando::kShineSprites) {
    return PORT_RANDO_USEFUL;
  }
  return PORT_RANDO_FILLER;
}

} // namespace

extern "C" {

void portRandoFindsForget(void) { sFinds.primed = false; }

// (0 for a partner or a bundle of coins: their romIds are the AP mod's stand-ins, not the game's items; a stand-in's
// name in the game's table read "Bobbery" for 10 Coins)
int portRandoGameItem(long long item) {
  const std::string name = ttyd_rando::itemName(item);
  if (ttyd_rando::partnerOf(item) != 0 || (name.size() > 4 && name.compare(name.size() - 4, 4, "Coin") == 0) ||
      (name.size() > 5 && name.compare(name.size() - 5, 5, "Coins") == 0)) {
    return 0;
  }
  return ttyd_rando::gameItemOf(item);
}

const char* portRandoItemApName(long long item) { return ttyd_rando::itemName(item); }

int portRandoNewFinds(long long* items, int* kinds, int max) {
  if (!portApInFile() || portOpenApFile()) {
    sFinds.primed = false;
    return 0;
  }
  ttyd_rando::Options o;
  std::vector<ttyd_rando::Placement> placements;
  if (!cached(o, placements)) {
    sFinds.primed = false;
    return 0;
  }
  const std::string key = o.seed + "/" + std::to_string(o.pools) + "/" + std::to_string(o.logic) + "/" +
                          std::to_string(o.goalShines) + "/" + std::to_string(placements.size());
  if (!sFinds.primed || sFinds.seed != key) {
    sFinds = Finds();
    sFinds.seed = key;
    sFinds.logic = o.logic;
    sFinds.shines = o.goalShines;
    for (const ttyd_rando::Placement& p : placements) {
      if (!p.shuffled || p.location < 0 || p.location >= int(sizeof(kTtydApLocations) / sizeof(kTtydApLocations[0])) ||
          kTtydApLocations[p.location].gswOffset == 0) {
        continue;
      }
      sFinds.locations.push_back(p.location);
      sFinds.items.push_back(p.item);
    }
    sFinds.found.assign(sFinds.locations.size(), 0);
  }
  int n = 0;
  for (size_t k = 0; k < sFinds.locations.size(); k++) {
    const TtydApLocation& l = kTtydApLocations[sFinds.locations[k]];
    const char now = portOpenPlaceFound(l.gswType, l.gswOffset, l.gswValue) != 0;
    if (now && !sFinds.found[k] && sFinds.primed && n < max) {
      items[n] = sFinds.items[k];
      kinds[n] = kindOf(sFinds.items[k], sFinds.logic, sFinds.shines);
      n++;
    }
    sFinds.found[k] = now;
  }
  sFinds.primed = true;
  return n;
}

} // extern "C"

// --- Seeds you've played (port/include/port/rando_seeds.h): <user>/randomizer/played.txt ---

namespace {

std::mutex sPlayedLock; // (the page reads on its thread, the game writes on its own)
std::vector<PortRandoPlayed> sPlayed; // oldest first
bool sPlayedRead = false;

std::string playedPath() { return std::string(portSettingsUserPath()) + "/randomizer/played.txt"; }

// one line a seed and file: first <tab> last <tab> link <tab> open <tab> slot <tab> chapters <tab> stars <tab>
// finished <tab> seconds
void playedRead() {
  if (sPlayedRead) return;
  sPlayedRead = true;
  FILE* f = portFopen(playedPath().c_str(), "r");
  if (f == nullptr) return;
  char line[400];
  while (std::fgets(line, sizeof(line), f) != nullptr) {
    if (line[0] == '#') continue;
    PortRandoPlayed p{};
    char first[16] = {}, link[100] = {};
    if (std::sscanf(line, "%15[^\t]\t%lld\t%99[^\t]\t%d\t%d\t%d\t%d\t%d\t%d", first, &p.last, link, &p.open, &p.slot,
                    &p.chapters, &p.stars, &p.finished, &p.seconds) == 9) {
      std::snprintf(p.first, sizeof(p.first), "%s", first);
      std::snprintf(p.link, sizeof(p.link), "%s", link);
      sPlayed.push_back(p);
    }
  }
  std::fclose(f);
}

void playedWrite() {
  const std::string dir = std::string(portSettingsUserPath()) + "/randomizer";
  portMkdir(dir.c_str());
  const std::string path = playedPath();
  FILE* f = portFileWriteOpen(path.c_str(), "w");
  if (f == nullptr) return;
  std::fprintf(f, "# Paper Cut's seeds played (port/include/port/rando_seeds.h): first, last, permalink, open world, "
                  "file, chapters, stars, finished, seconds\n");
  for (const PortRandoPlayed& p : sPlayed) {
    std::fprintf(f, "%s\t%lld\t%s\t%d\t%d\t%d\t%d\t%d\t%d\n", p.first, p.last, p.link, p.open, p.slot, p.chapters,
                 p.stars, p.finished, p.seconds);
  }
  portFileWriteCloseQuick(f, path.c_str());
}

} // namespace

extern "C" {

int portRandoPlayedCount(void) {
  std::lock_guard<std::mutex> hold(sPlayedLock);
  playedRead();
  return int(sPlayed.size());
}

int portRandoPlayedAt(int i, PortRandoPlayed* out) {
  std::lock_guard<std::mutex> hold(sPlayedLock);
  playedRead();
  if (i < 0 || size_t(i) >= sPlayed.size() || out == nullptr) return 0;
  *out = sPlayed[sPlayed.size() - 1 - size_t(i)]; // (newest first)
  return 1;
}

void portRandoPlayedNote(const PortRandoPlayed* now) {
  if (now == nullptr || now->link[0] == '\0') return;
  std::lock_guard<std::mutex> hold(sPlayedLock);
  playedRead();
  for (size_t k = 0; k < sPlayed.size(); k++) {
    PortRandoPlayed& p = sPlayed[k];
    if (std::strcmp(p.link, now->link) != 0 || p.slot != now->slot) continue;
    const bool same = p.chapters == now->chapters && p.stars == now->stars && p.finished == now->finished &&
                      p.seconds / 60 == now->seconds / 60;
    PortRandoPlayed kept = p;
    kept.chapters = now->chapters; // (the file's own: a save loaded from before goes back too)
    kept.stars = now->stars;
    kept.finished = now->finished;
    kept.seconds = now->seconds;
    kept.last = now->last;
    if (same && k + 1 == sPlayed.size()) return; // (nothing to write: the same minute, the newest already)
    sPlayed.erase(sPlayed.begin() + std::ptrdiff_t(k));
    sPlayed.push_back(kept); // (played last: the newest)
    playedWrite();
    return;
  }
  sPlayed.push_back(*now);
  while (sPlayed.size() > PORT_RANDO_PLAYED_MAX) sPlayed.erase(sPlayed.begin());
  playedWrite();
}

} // extern "C"
