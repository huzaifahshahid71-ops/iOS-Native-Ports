// Unlimited save files and settings per save file (port/include/port/save_files.h).
//
// The library: every save the game writes into one of the memory card's four
// files is also kept here, as that slot's GameCube image, under the save
// file's own id:
//   <user>/Save files/<JAP|USA|EUR>/<id>/save.bin   the slot (0x4000 bytes)
//                                       /info.txt   name=<the player's name for it>
//                                       /thumb.bmp  where it was saved
// The id lives in the slot itself, in Paper Cut's block (cardsave_pc.h), so it
// travels with the card: a file loaded and saved again updates its own entry;
// a copy (the file select's Copy) is a new file. Any entry goes back into one
// of the card's files (the save there kept in the library first), the card
// staying a .gci Dolphin reads; Dolphin and the GameCube ignore the block.
//
// Settings per save file: the difficulty, the Enhancements (Gameplay+) and
// the challenge rules are written into the same block at each save and set
// again when that file is loaded (cardCopy2Main), so each file plays by its own
// rules; display, sound and controls stay global. The block is part of the
// card's bytes, which online's setup sends to the guest, and both games load
// the file in the same frame: the same settings on both sides.
//
// Since 0.6.0 the file also keeps its hero (Play as), Mirror mode,
// Director's Cut and the remake's rules (one packed line), and the run it plays in: the built-in randomizer's game
// and the Archipelago seed file, stamped at a new file's first save. Loading a file whose run is not this start's
// starts the game again into it. A file saved before (no line for a setting) takes the device's value at its first
// load and keeps it from its next save; a file from before with no run follows the Randomizer switch as it did.
#include "port/adventure_setup.h"
#include "port/area_maps.h"
#include "port/cardsave_pc.h"
#include "port/coop_partners.h"
#include "port/mod_notes.h"
#include "port/play_together.h" // (Relay playthrough: its lines in the block)
#include "../mod_sets.h"
#include "port/pause_forms.h"
#include "port/restart.h"
#include "port/resume.h"
#include "port/save_convert.h"
#include "port/save_files.h"
#include "port/save_transfer.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/together.h"
#include "port/tr.h"
#include "port/ui_click.h"
#include "../settings_ui.h" // portui::button
extern "C" {
#include "port/dojo.h"
#include "port/gameplus.h"
#include "port/party.h"
#include "port/replay.h"
#include "port/luigi.h"
int seqGetSeq(void);  // seqdrv.c (0 the logos, 1 the title, 2 the field, 3 a map change, 4 a battle, 5 a game over)
void portSaveStateNotice(const char* text); // port/include/port/savestate.h
const char* portApRunSeed(void);            // port/archipelago/ttyd_ap.h
void portSettingsOpenAt(const char* tab);   // port/settings/settings_ui.cpp: the full page on "Tab/Page"
}
#include "../file_util.h"
#include "../launcher_shot.h"
#include "../../archipelago/ttyd_rando.h" // (Adventure setup: the randomizer's settings against this run's)
#include <SDL3/SDL.h>
#include <aurora/imgui.h>
#include <aurora/picture.h>
#include <imgui.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <map>
#include <string>
#include <vector>

namespace {

constexpr size_t kSlot = PORT_CARD_SLOT_SIZE, kGciHeader = 0x40, kMeta = PORT_CARD_META_SIZE;

// the settings that belong to each save file: the Enhancements (gameplus_pc.c,
// gameplus2_pc.c; Play as Luigi stays the player's), difficulty and the
// challenge rules (challenge_pc.c, the Challenges tab's rules)
const char* const kPerFile[] = {
    "quick_swap", "bigger_bag", "partner_revive", "levelup_dpad", "heal_all_partners", "shared_partner_hp", "save_no_prompt",
    "difficulty", "difficulty_enemy_hp", "difficulty_enemy_attack", "ac_attack_assist", "ac_guard_assist",
    "remake_balance", "fast_battle_menus", "gameover_retry", "skip_scenes", "fast_travel", "new_game_plus",
    "pit_plus", "glitz_pit_kind", "battle_popups", "free_tattle", "new_game_plus_from", "badge_loadouts",
    "storage_anywhere", "walk_boost", "walk_boost_speed", "coin_multiplier", "exp_multiplier",
    "collectible_tracker", "fast_field_text", "sell_helper", "challenge_ohko", "challenge_guard",
    "challenge_commands", "challenge_no_battle_items", "remix_enemies", "remix_badge_draft", "remix_seed",
    "coin_cap", "full_bag_use", "levelup_heal_party", // (qol_pc.c)
    "stat_caps", // (gameplus_pc.c, 0.6.0)
    "remix2_fights", "remix2_traits", "remix2_bosses", // (remix2.cpp, 0.6.0)
    // (Adventure setup's step 2, 0.6.0: the hero, the world turned round, the cut content put back. Play as's key
    // is still playable_luigi: gameplus.cpp)
    "playable_luigi", "mirror_mode", "directors_cut",
    "luigi_partners", // (luigi_partners.cpp, 0.7.0: on the Adventure tab, so the file's)
};

// the remake's rules (remake_rules.inc, Settings > Remake rules), per file since 0.6.0: too many for a line each in
// the block's 2032 bytes, so one line holds them all, a digit each in the list's order (kRemakeLine, below)
const char* const kRemakeKeys[] = {
#define REMAKE_RULE(key, value) key,
#include "remake_rules.inc"
#undef REMAKE_RULE
};
constexpr int kRemakeCount = static_cast<int>(sizeof(kRemakeKeys) / sizeof(kRemakeKeys[0]));

bool inPerFile(const char* key) {
  for (const char* k : kPerFile) {
    if (std::strcmp(k, key) == 0) {
      return true;
    }
  }
  return false;
}

// every setting kept per file: kPerFile's (a line each), then the remake's rules not among them (the packed line)
const std::vector<const char*>& allKeys() {
  static const std::vector<const char*> keys = [] {
    std::vector<const char*> v(std::begin(kPerFile), std::end(kPerFile));
    for (const char* k : kRemakeKeys) {
      if (!inPerFile(k) && std::find_if(v.begin(), v.end(), [&](const char* o) { return !std::strcmp(o, k); }) == v.end()) {
        v.push_back(k);
      }
    }
    return v;
  }();
  return keys;
}

// The packed line: "s.remake_rules_060=<hash>:<digits>", a digit for each of remake_rules.inc's first n keys (n the
// digits' count; "-" for one with no value to keep), hash naming those n keys (FNV-1a of their names), so a list
// that changed order or names is never read with the wrong keys: then the device's values stay. The list only grows
// at its end, so a file written by an older list still reads its own first n.
constexpr const char* kRemakeLine = "s.remake_rules_060";

uint32_t remakeHash(int n) {
  uint32_t h = 2166136261u;
  for (int i = 0; i < n && i < kRemakeCount; i++) {
    for (const char* p = kRemakeKeys[i]; *p != '\0'; p++) {
      h = (h ^ static_cast<unsigned char>(*p)) * 16777619u;
    }
    h = (h ^ '\n') * 16777619u;
  }
  return h;
}

// the per-file settings 0.5.0 added: a file saved before has none of their lines
bool newIn050(const char* key) {
  return !std::strcmp(key, "coin_cap") || !std::strcmp(key, "full_bag_use") || !std::strcmp(key, "levelup_heal_party") ||
         !std::strcmp(key, "stat_caps") || // (0.6.0's: a file saved before has the original caps)
         !std::strncmp(key, "remix2_", 7); // (0.6.0's Remix: a file saved before played without its parts)
}

int* sLibrary; // keep every save in the library
int* sPerFile; // settings per save file

const char* regionDir() {
  const char r = PORT_GAME_ID[3];
  return r == 'J' ? "JAP" : r == 'P' ? "EUR" : "USA";
}

std::string libraryDir() { return std::string(portSettingsUserPath()) + "/Save files/" + regionDir(); }
std::string entryDir(const std::string& id) { return libraryDir() + "/" + id; }

std::string cardPath() {
  char name[64];
  portSaveFileName(PORT_GAME_ID[3], name, sizeof(name));
  return portSavesCardDir(PORT_GAME_ID[3]) + "/" + name;
}

using portfile::readAll;

using portfile::writeAll;

// --- the block's lines ---

std::string lineOf(const std::string& text, const std::string& key) {
  const std::string at = "\n" + key + "=";
  const size_t p = text.find(at);
  if (p == std::string::npos) {
    return {};
  }
  const size_t from = p + at.size(), end = text.find('\n', from);
  return text.substr(from, end == std::string::npos ? std::string::npos : end - from);
}

std::string remakeValue(const std::string& block, const char* key) {
  const std::string line = lineOf(block, kRemakeLine);
  const size_t colon = line.find(':');
  if (colon == std::string::npos) {
    return {};
  }
  const std::string digits = line.substr(colon + 1);
  const int n = static_cast<int>(digits.size());
  char want[16];
  std::snprintf(want, sizeof(want), "%08x", static_cast<unsigned>(remakeHash(n)));
  if (n > kRemakeCount || line.compare(0, colon, want) != 0) {
    return {}; // (another list's: its keys aren't known here)
  }
  for (int i = 0; i < n; i++) {
    if (std::strcmp(kRemakeKeys[i], key) == 0) {
      return digits[i] >= '0' && digits[i] <= '9' ? std::string(1, digits[i]) : std::string();
    }
  }
  return {};
}

// a per-file setting's value as a file's block has it ("" none): its own line, or the remake rules' packed line
std::string fileValue(const std::string& block, const char* key) {
  const std::string v = lineOf(block, std::string("s.") + key);
  return !v.empty() || inPerFile(key) ? v : remakeValue(block, key);
}

std::string newId() {
  SDL_Time now = 0;
  SDL_GetCurrentTime(&now);
  char id[32];
  std::snprintf(id, sizeof(id), "%012llx%04x", static_cast<unsigned long long>(now / 1000000) & 0xFFFFFFFFFFFFull,
                static_cast<unsigned>(SDL_rand_bits() & 0xFFFF));
  return id;
}

bool validId(const std::string& id) {
  return !id.empty() && id.size() <= 24 &&
         std::all_of(id.begin(), id.end(), [](char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'); });
}

std::string sLoadedId; // the save file being played (loaded or saved in play; cleared at the title)

// a game frame in play (the field, a map change, a battle, a game over): the file loaded is the one played
bool inPlay() {
  const int seq = seqGetSeq();
  return seq >= 2 && seq <= 5;
}

std::map<std::string, std::map<std::string, int>>& since(); // (a file's settings changed since its last save, below)
// (since()'s name for the changes made with no file played: below)
constexpr const char* kMenuId = "menu";
void sinceWrite();

// --- Adventure setup's record (port/include/port/adventure_setup.h) ---
// What a file was started with (the page's choices: adv_style, adv_hero, adv_twists, adv_diff), lines of the file's
// own block: the page hands them over at Begin (portAdventureRecord), the new file's first save writes them, every
// later save and a copy keep them. Never in settings.txt.
std::string sAdvPending[4]; // a slot's record waiting for its new file's first save

// a block's adv_ lines, each with its line end
std::string advLines(const std::string& block) {
  std::string lines;
  size_t at = block.find('\n');
  while (at != std::string::npos && at + 1 < block.size()) {
    const size_t end = block.find('\n', at + 1);
    const std::string line = block.substr(at + 1, end == std::string::npos ? std::string::npos : end - at - 1);
    if (line.rfind("adv_", 0) == 0) {
      lines += line + "\n";
    }
    at = end;
  }
  return lines;
}

// --- the file's run: the randomizer and the Archipelago seed it plays in (Adventure setup, step 2) ---
// Two lines of the block, "run.rando=<the built-in randomizer's permalink, or ->" and "run.ap=<the Archipelago seed
// file, or ->", stamped by a new file's first save with what this start applied and kept as they are by every later
// save and a copy: a file plays in one run all its life. Both apply only at a start, so loading a file whose run is
// not this start's writes <library>/next_run.txt and starts the game again (or, where it can't, asks for the app to
// be closed and opened again): the next start reads it before either applies, plays that run instead of the
// player's (randomizer.json and archipelago.json stay as they are) and loads the file by itself.
// A file with no run lines (saved before 0.6.0, in Dolphin, or online) follows the Randomizer switch as it did,
// until the one question is answered (decision 5): which file from before is the randomizer file. That file then
// plays the randomizer the switch had; the others play without it.
int sLoadedSlot = -1;           // the card file last loaded (0-3): its saves are never a new file's first
bool sFirstLoad = true;         // no file loaded yet in this run (the start's own $TTYD_LOAD_SAVE)
std::string sRunForId;          // this start was made for that file (next_run.txt): no second start for it
std::string sRunAp;             // ... and its Archipelago seed file ("" none), when sRunApSet
bool sRunApSet = false;

std::string nextRunPath() { return libraryDir() + "/next_run.txt"; }
std::string nextRunGci() { return libraryDir() + "/next_run.gci"; }
std::string legacyPath() { return libraryDir() + "/randomizer_files.txt"; }

// the run this start applied
std::string runRandoNow() {
  bool booted = false;
  const std::string link = portRandoPermalinkOf(portRandoRunText(&booted));
  return link.empty() ? std::string("-") : link;
}
std::string runApNow() {
  const char* seed = portApRunSeed();
  return seed != nullptr && seed[0] != '\0' ? std::string(seed) : std::string("-");
}

// a session's or a recording's run, not the player's: nothing stamped nor checked
bool runShared() {
  return portRandoShared() || portReplayActive() || portStateSyncLinked() || portDojoActive() ||
         portDailyRulesInPlace();
}

// the one question's state (randomizer_files.txt): asked (answered, or nothing to ask), and the file it named
struct Legacy {
  bool asked = false;
  std::string id, link;
};
Legacy legacyRead() {
  Legacy l;
  const std::vector<uint8_t> bytes = readAll(legacyPath());
  const std::string text = "\n" + std::string(bytes.begin(), bytes.end());
  l.asked = text.find("\nasked") != std::string::npos;
  const std::string file = lineOf(text, "file");
  const size_t space = file.find(' ');
  if (space != std::string::npos && validId(file.substr(0, space))) {
    l.id = file.substr(0, space);
    l.link = file.substr(space + 1);
  }
  return l;
}
void legacyWrite(const std::string& id, const std::string& link) {
  std::string text = "# Paper Cut: which save file from before 0.6.0 is the randomizer file (asked once)\nasked\n";
  if (validId(id) && !link.empty()) {
    text += "file=" + id + " " + link + "\n";
  }
  SDL_CreateDirectory(libraryDir().c_str());
  writeAll(legacyPath(), text.data(), text.size());
}

// the player's own randomizer (randomizer.json): its permalink, "-" when off or Paper Cut's open world
std::string deviceRando() {
  const PortRandoSettings* s = portRandoSettings(portSettingsUserPath());
  return s != nullptr && s->enabled && !s->openWorld && s->seed[0] != '\0' ? std::string(portRandoPermalink())
                                                                          : std::string("-");
}

// a save's run lines: the file's own (kept), a new file's first save (this start's), the file from before the one
// question named (its randomizer), or none
std::string runLinesFor(const std::string& old, bool newFile) {
  const std::string rando = lineOf(old, "run.rando"), ap = lineOf(old, "run.ap");
  if (!rando.empty() || !ap.empty()) {
    // (as they are: a file from before that the question named has no run.ap, and its seed file stays the switch's)
    return (rando.empty() ? std::string() : "run.rando=" + rando + "\n") + (ap.empty() ? std::string() : "run.ap=" + ap + "\n");
  }
  if (!*sPerFile || runShared()) {
    return {}; // (Settings per save file off: the run is the switch's, as before)
  }
  if (newFile) {
    const std::string seed = runApNow();
    return "run.rando=" + runRandoNow() + "\nrun.ap=" + (seed.size() <= 200 ? seed : std::string("-")) + "\n";
  }
  const Legacy l = legacyRead();
  if (l.asked && !l.id.empty() && l.id == lineOf(old, "id")) {
    return "run.rando=" + l.link + "\n"; // (its seed file, if any, as the switch has it: no run.ap line)
  }
  return {};
}

bool perFileValue(const char* key, int* value); // (below)

// piece (whole lines) onto a block when it fits whole: the block's end must never cut a line
void appendWhole(std::string& text, const std::string& piece, int cap) {
  if (text.size() + piece.size() < static_cast<size_t>(cap)) {
    text += piece;
  } else {
    std::printf("[s5] block full: %d bytes left, %d not kept\n", cap - static_cast<int>(text.size()),
                static_cast<int>(piece.size()));
  }
}

// gPortCardExtraForSave: the block for a save (or a copy) into slot
void extraForSave(int slot, const char* oldText, int copy, char* out, int cap) {
  const std::string old = oldText != nullptr ? oldText : "";
  std::string id = lineOf(old, "id");
  if (copy || !validId(id)) {
    id = newId();
  }
  std::string text = PORT_CARD_EXTRA_MAGIC;
  text += "id=" + id + "\n";
  if (copy) {
    // the copy plays as the file it came from
    size_t at = old.find('\n');
    while (at != std::string::npos && at + 1 < old.size()) {
      const size_t end = old.find('\n', at + 1);
      const std::string line = old.substr(at + 1, end == std::string::npos ? std::string::npos : end - at - 1);
      if (line.rfind("s.", 0) == 0 || line.rfind("char=", 0) == 0 || line.rfind("adv_", 0) == 0 ||
          line.rfind("run.", 0) == 0 || line.rfind("coop.", 0) == 0 || line.rfind("relay.", 0) == 0) {
        // (and what it was started with: Adventure setup's record, the run it plays in, co-op players' own levels,
        // a relay's record)
        text += line + "\n";
      }
      at = end;
    }
    // and its settings changed since its last save, as it is played now
    const auto from = since().find(lineOf(old, "id"));
    if (from != since().end()) {
      const std::map<std::string, int> changed = from->second;
      since()[id] = changed;
      sinceWrite();
    }
    portModNotesCopied(lineOf(old, "id").c_str(), id.c_str()); // (the mods it was played with: mod_notes.h)
  } else {
    // who was played (Play as)
    static const char* const kChar[] = {"mario", "luigi", "peach", "bowser"};
    const int pick = portPlayAs(); // (luigi_pc.c: none while Brothers mode is on)
    const int count = static_cast<int>(sizeof(kChar) / sizeof(kChar[0]));
    text += std::string("char=") + kChar[pick > 0 && pick < count ? pick : 0] + "\n";
    if (*sPerFile) {
      for (const char* key : kPerFile) {
        int own = 0;
        const int held = portStateSyncRuleOwn(key, &own);
        if (held == 2) {
          continue; // (a session's rule the player has no value of: never the host's into the player's save)
        }
        if (const int* v = portSettingsFind(key)) {
          text += std::string("s.") + key + "=" + std::to_string(held == 1 ? own : *v) + "\n";
        }
      }
      // the remake's rules, one digit each (kRemakeLine)
      std::string digits;
      for (const char* key : kRemakeKeys) {
        int own = 0, v = 0;
        const int held = portStateSyncRuleOwn(key, &own);
        const bool has = held == 1 ? (v = own, true) : held == 0 && perFileValue(key, &v);
        digits += has && v >= 0 && v <= 9 ? static_cast<char>('0' + v) : '-';
      }
      char hash[16];
      std::snprintf(hash, sizeof(hash), "%08x", static_cast<unsigned>(remakeHash(kRemakeCount)));
      appendWhole(text, std::string(kRemakeLine) + "=" + hash + ":" + digits + "\n", cap);
    }
    // the run it plays in: the randomizer and the Archipelago seed (a new file's first save stamps this start's)
    // (a new file: a slot with no block before, not the file loaded: a GameCube or Dolphin save has no block either)
    const bool newFile = !copy && !validId(lineOf(old, "id")) && slot != sLoadedSlot; // (saved at its name entry)
    const std::string run = runLinesFor(old, newFile);
    if (!run.empty()) {
      appendWhole(text, run, cap);
      if (lineOf(old, "run.rando").empty() && lineOf(old, "run.ap").empty()) {
        std::printf("[s5] file %s: its run stamped (%s): rando %s, ap %s\n", id.c_str(),
                    newFile ? "a new file" : "the question's file", lineOf("\n" + run, "run.rando").c_str(),
                    lineOf("\n" + run, "run.ap").c_str());
      }
    }
    {
      // what the file was started with (Adventure setup): a new file's record with its first save, then kept as
      // it is. After the settings, and only whole: the block's end must never cut a per-file setting for it
      std::string adv;
      if (slot >= 0 && slot < 4 && !sAdvPending[slot].empty()) {
        adv = sAdvPending[slot];
        sAdvPending[slot].clear();
        std::printf("[s3] adventure: file %d's record written with its first save\n", slot + 1);
      } else {
        adv = advLines(old);
      }
      if (!adv.empty() && text.size() + adv.size() < static_cast<size_t>(cap)) {
        text += adv;
      }
    }
    {
      // co-op players' own levels and stats (port/coop_partners.h): last, whole lines (a build before them ignores them)
      char coop[256];
      if (portCoopPartnersSaveLines(coop, static_cast<int>(sizeof(coop))) > 0) {
        appendWhole(text, coop, cap);
      }
    }
    {
      // a relay's record (port/play_together.h): who played each part of each chapter; whole lines, last
      char relay[1024];
      if (portRelaySaveLines(old.c_str(), id.c_str(), relay, static_cast<int>(sizeof(relay))) > 0) {
        appendWhole(text, relay, cap);
      }
    }
    std::printf("[savefiles] file %s saved %s\n", id.c_str(),
                *sPerFile ? "with its own settings" : "without settings (settings per file off)");
    portModNotesSaved(id.c_str()); // (the mods on now: mod_notes.h)
    portModSetsSaved(id.c_str());  // (the mod set in use: mod_sets.h)
    if (*sPerFile && (since().erase(id) + since().erase(kMenuId)) != 0) {
      sinceWrite(); // (its block has them now; and a new file's first save has the ones made with no file played)
    }
    if (inPlay()) {
      sLoadedId = id; // (the game played is this file now: a new file's first save, or another slot's)
    }
  }
  if (static_cast<int>(text.size()) >= cap) {
    text.resize(static_cast<size_t>(cap - 1));
  }
  std::printf("[s5] block for file %s: %d of %d bytes, %s\n", id.c_str(), static_cast<int>(text.size()), cap,
              text.find("\nrun.") != std::string::npos ? "with its run" : "no run (the switch's)");
  std::memcpy(out, text.c_str(), text.size() + 1);
}


// --- a file's settings changed since its last save ---
// Its block holds the settings as the file was last saved, and loading it sets them again. Before 0.6.0 a per-file
// setting changed while the file was played, with no save since (the game saves only at Save Blocks, and quitting
// after a change is common), came back as the file had it at the next load: "my settings change between starts".
// The changes made while a file is played are now kept by its id in <library>/settings_since_save.txt until its next
// save, and a load sets them over the block's.
std::map<std::string, std::map<std::string, int>> sSince; // file id -> key -> value
bool sSinceRead = false;
std::map<std::string, int> sSeen; // the per-file settings as last looked at (a load's, a settings write's)
bool sApplying = false;           // a load setting its file's own (not the player's change)

std::string sincePath() { return libraryDir() + "/settings_since_save.txt"; }

// the changes made with no file played (the launcher's Settings tab, the title screen, the file select): kept
// under this name instead of a file's id, set over the block of the next file loaded, then kept for that file
// until its next save. Before, a per-file setting changed in the launcher was set back by the first file loaded
// (its block's value won): "I change a setting on the launcher, then the game doesn't take it". (kMenuId, above)

// a per-file setting's value now: declared, or only read from settings.txt so far
bool perFileValue(const char* key, int* value) {
  if (const int* v = portSettingsFind(key)) {
    *value = *v;
    return true;
  }
  return portSettingsExtraRaw(key, value) != 0;
}

std::map<std::string, std::map<std::string, int>>& since() {
  // (read once the user folder is known: settings.txt loaded)
  if (!sSinceRead && portSettingsUserPath() != nullptr && portSettingsUserPath()[0] != '\0') {
    sSinceRead = true;
    size_t size = 0;
    if (char* data = static_cast<char*>(SDL_LoadFile(sincePath().c_str(), &size))) {
      const std::string text(data, size);
      SDL_free(data);
      size_t at = 0;
      while (at < text.size()) {
        size_t end = text.find('\n', at);
        end = end == std::string::npos ? text.size() : end;
        char id[32], key[64];
        int v = 0;
        const std::string line = text.substr(at, end - at);
        if (line[0] != '#' && std::sscanf(line.c_str(), "%31s %63s %d", id, key, &v) == 3 &&
            (validId(id) || std::strcmp(id, kMenuId) == 0)) {
          sSince[id][key] = v;
        }
        at = end + 1;
      }
    }
  }
  return sSince;
}

void sinceWrite() {
  std::string text = "# Paper Cut: settings per save file changed since that file's last save (file id, key, value)\n";
  bool any = false;
  for (const auto& file : since()) {
    for (const auto& kv : file.second) {
      text += file.first + " " + kv.first + " " + std::to_string(kv.second) + "\n";
      any = true;
    }
  }
  if (!any) {
    SDL_RemovePath(sincePath().c_str());
    return;
  }
  SDL_CreateDirectory(libraryDir().c_str());
  writeAll(sincePath(), text.data(), text.size());
}

void seeNow() {
  for (const char* key : allKeys()) {
    int v = 0;
    if (perFileValue(key, &v)) {
      sSeen[key] = v;
    }
  }
}

// the changes made with no file played, now the loaded file's (kept for it until its next save): true when any
bool menuChangesTaken() {
  const auto menu = since().find(kMenuId);
  if (menu == since().end()) {
    return false;
  }
  const std::map<std::string, int> changed = menu->second;
  since().erase(kMenuId);
  if (validId(sLoadedId)) {
    for (const auto& kv : changed) {
      since()[sLoadedId][kv.first] = kv.second;
    }
  }
  sinceWrite();
  return true;
}

// the randomizer's settings as a new file would be stamped with them: off, or on with its permalink
std::string advRandoNow() {
  const PortRandoSettings* s = portRandoSettings(portSettingsUserPath());
  return s != nullptr && s->enabled ? std::string("1") + portRandoPermalink() : std::string("0");
}
std::string sAdvRandoAtStart; // advRandoNow() as the game reached its title: what this run started with
bool sAdvRandoKnown = false;

// the title (or the logos): no file is being played
void watchTitle(int) {
  const int seq = seqGetSeq();
  if ((seq == 0 || seq == 1) && !sLoadedId.empty()) {
    sLoadedId.clear();
  }
  if (seq == 0 || seq == 1) {
    for (std::string& pending : sAdvPending) {
      pending.clear(); // (Adventure setup: a new file that never had its first save)
    }
  }
  if (!sAdvRandoKnown && seq >= 1 && portSettingsUserPath() != nullptr && portSettingsUserPath()[0] != '\0') {
    sAdvRandoKnown = true; // (the game has started: the randomizer applied what it had then)
    sAdvRandoAtStart = advRandoNow();
  }
}

extern "C" int portConsoleAccurateCovers(const char* key); // console_accurate.cpp

// A file loaded (slot 0-3, its block): the run it plays in against this start's. When they differ, the next start
// is made for it (next_run.txt) and asked for now: a restart where this program can start itself again, else the
// player is asked to close and open the app again (the file then loads by itself).
void runCheck(int slot, const std::string& text) {
  const bool first = sFirstLoad;
  sFirstLoad = false;
  if (!*sPerFile || runShared() || slot < 0 || slot > 3) {
    return;
  }
  const std::string id = lineOf(text, "id");
  std::string wantRando = lineOf(text, "run.rando"), wantAp = lineOf(text, "run.ap");
  const char* whose = "its own";
  if (wantRando.empty() && wantAp.empty()) {
    // a file from before 0.6.0 (or Dolphin's): the one question's answer, else the switch as before
    const Legacy l = legacyRead();
    if (!l.asked) {
      std::printf("[s5] file %d: from before, follows the Randomizer switch as before (not asked yet)\n", slot + 1);
      std::fflush(stdout);
      static bool sTold = false;
      if (!sTold && runRandoNow() != "-") {
        sTold = true;
        portSaveStateNotice(portTr("Which file is your randomizer file? Settings, Saves, Save files asks once."));
      }
      return;
    }
    wantRando = !l.id.empty() && l.id == id ? l.link : std::string("-");
    whose = !l.id.empty() && l.id == id ? "the question's" : "from before, none";
  }
  const std::string haveRando = runRandoNow(), haveAp = runApNow();
  const bool randoOk = wantRando.empty() || wantRando == haveRando, apOk = wantAp.empty() || wantAp == haveAp;
  if (randoOk && apOk) {
    std::printf("[s5] file %d: its run is this start's (randomizer %s, seed file %s)\n", slot + 1, haveRando.c_str(),
                haveAp.c_str());
    std::fflush(stdout);
    SDL_RemovePath(nextRunPath().c_str()); // (a start asked for another file before, never made: not this one's now)
    SDL_RemovePath(nextRunGci().c_str());  // (and the file it would have loaded: read by now)
    return;
  }
  if (validId(id) && id == sRunForId) {
    // this start was made for it and still differs (its seed can't be made, its seed file is gone): played as it is
    std::printf("[s5] file %d: its run (%s) could not be made at this start: played in this one (%s)\n", slot + 1,
                wantRando.c_str(), haveRando.c_str());
    std::fflush(stdout);
    portSaveStateNotice(portTr("This file's randomizer could not be started: it plays without it now."));
    return;
  }
  std::string next = "# Paper Cut: the next start is made for this save file (save_files.cpp), then this is deleted\n";
  next += "id=" + id + "\nslot=" + std::to_string(slot) + "\n";
  if (!wantRando.empty()) {
    next += "rando=" + wantRando + "\n";
  }
  if (!wantAp.empty()) {
    next += "ap=" + wantAp + "\n";
  }
  const char* load = SDL_getenv("TTYD_LOAD_SAVE");
  SDL_CreateDirectory(libraryDir().c_str());
  if (first && load != nullptr && load[0] != '\0') {
    next += "load=" + std::string(load) + "\n"; // (the start's own save: the launcher's Continue, its newer play)
  } else {
    // the file as the card has it (just loaded from there), alone in a card file of its own for the next start's
    // save warp, which reads it as $TTYD_LOAD_SAVE does: the card itself isn't read yet at the title
    const std::vector<uint8_t> gci = readAll(cardPath());
    const size_t at = kGciHeader + kMeta + static_cast<size_t>(slot) * kSlot;
    if (gci.size() < at + kSlot) {
      std::printf("[s5] file %d: the card can't be read: played in this start's run\n", slot + 1);
      return;
    }
    std::vector<uint8_t> one(gci.begin(), gci.begin() + static_cast<long>(kGciHeader + kMeta));
    one.insert(one.end(), gci.begin() + static_cast<long>(at), gci.begin() + static_cast<long>(at + kSlot));
    if (!writeAll(nextRunGci(), one.data(), one.size())) {
      std::printf("[s5] file %d: next_run.gci could not be written: played in this start's run\n", slot + 1);
      return;
    }
    next += "load=" + nextRunGci() + "\n";
  }
  if (!writeAll(nextRunPath(), next.data(), next.size())) {
    std::printf("[s5] file %d: next_run.txt could not be written: played in this start's run\n", slot + 1);
    return;
  }
  std::printf("[s5] file %d plays in %s run (randomizer %s, seed file %s), this start's is %s, %s: %s\n", slot + 1,
              whose, wantRando.empty() ? "as the switch" : wantRando.c_str(), wantAp.empty() ? "as set" : wantAp.c_str(),
              haveRando.c_str(), haveAp.c_str(), portRestartSupported() ? "starting again" : "the app to be reopened");
  std::fflush(stdout);
  if (portRestartSupported()) {
    portSaveStateNotice(portTr("This file has its own randomizer: starting the game again for it."));
    portRestartRequest(PORT_RESTART_KEEP);
  } else {
    portSaveStateNotice(portTr("This file has its own randomizer: close the app and open it again to play it."));
  }
}

// gPortCardExtraPlaying: a file loaded with the settings kept as they are (quick resume's Continue, a warp): the
// file being played, for the changes made while it is
void extraApply(int slot, const char* textC); // (below)
void extraPlaying(int slot, const char* textC) {
  static bool sRunFileLoaded = false;
  portCoopPartnersLoadBlock(textC); // (co-op players' own levels: the slot's, level 1 when it has none)
  portRelayFileLoaded(slot, textC);  // (a relay's record: the file's)
  if (!sRunFileLoaded && !sRunForId.empty() && lineOf(textC != nullptr ? textC : "", "id") == sRunForId) {
    // the file this start was made for, loaded by its warp: its own settings set, as the file select's load does
    sRunFileLoaded = true;
    extraApply(slot, textC);
    return;
  }
  sLoadedId = lineOf(textC != nullptr ? textC : "", "id");
  sLoadedSlot = slot;
  portModNotesLoaded(sLoadedId.c_str()); // (a mod it was played with missing or changed: said once)
  portModSetsLoaded(sLoadedId.c_str());  // (made with another mod set: said once, mod_sets.h)
  menuChangesTaken(); // (in effect already: the settings are kept as they are)
  seeNow();
  runCheck(slot, textC != nullptr ? textC : "");
}

// what a load set, for the tests (the 0.6.0 per-file settings as they are now)
void loadedSay(int slot) {
  int hero = 0, mirror = 0, cut = 0, rules = 0, have = 0;
  perFileValue("playable_luigi", &hero);
  perFileValue("mirror_mode", &mirror);
  perFileValue("directors_cut", &cut);
  for (const char* key : kRemakeKeys) {
    int v = 0;
    have += perFileValue(key, &v) ? 1 : 0;
    rules += v != 0 ? 1 : 0;
  }
  std::printf("[s5] file %d loaded: hero %d, mirror %d, director's cut %d, remake rules %d of %d on\n", slot + 1, hero,
              mirror, cut, rules, have);
  std::fflush(stdout);
}

// gPortCardExtraApply: a file loaded; its own settings set again
void extraApply(int slot, const char* textC) {
  const std::string text = textC != nullptr ? textC : "";
  portCoopPartnersLoadBlock(text.c_str()); // (co-op players' own levels: the file's, level 1 when it has none)
  portRelayFileLoaded(slot, text.c_str());  // (a relay's record: the file's)
  sLoadedId = lineOf(text, "id");
  sLoadedSlot = slot;
  portModNotesLoaded(sLoadedId.c_str()); // (a mod it was played with missing or changed: said once)
  portModSetsLoaded(sLoadedId.c_str());  // (made with another mod set: said once, mod_sets.h)
  if (!*sPerFile || text.find("\ns.") == std::string::npos) {
    menuChangesTaken(); // (in effect already)
    seeNow();
    loadedSay(slot);
    runCheck(slot, text);
    return; // a file saved before this (or elsewhere): the settings as they are
  }
  const auto menu = since().find(kMenuId);
  const std::map<std::string, int> changedInMenu = menu != since().end() ? menu->second : std::map<std::string, int>{};
  const auto found = since().find(sLoadedId);
  std::map<std::string, int> changedSince = found != since().end() ? found->second : std::map<std::string, int>{};
  for (const auto& kv : changedInMenu) {
    changedSince[kv.first] = kv.second; // (the launcher's or the title's, the newest: over the file's own)
  }
  bool changed = false;
  for (const char* key : allKeys()) {
    std::string v = fileValue(text, key);
    if (std::strcmp(key, "playable_luigi") == 0 && std::atoi(v.c_str()) >= PORT_PLAY_AS_COUNT) {
      v = "0"; // (a pick an older build saved that no build offers now: Mario)
    }
    int* now = portSettingsFind(key);
    const auto mine = changedSince.find(key);
    if (mine != changedSince.end()) {
      v = std::to_string(mine->second); // (changed while it was played, not saved since)
      std::printf("[savefiles] file %s: %s=%s, as changed since its last save\n", sLoadedId.c_str(), key, v.c_str());
    }
    if (v.empty() && newIn050(key)) {
      // a file with per-file settings saved before 0.5.0 had these, played on what they were then (their
      // defaults): not the last file's or a session's left in memory
      int def = 0;
      if (portSettingsExtraDefault(key, &def)) {
        v = std::to_string(def);
      }
    }
    if (v.empty() || now == nullptr || portConsoleAccurateCovers(key)) {
      continue; // (console-accurate mode's locked ones stay its originals: console_accurate.cpp)
    }
    if (portStateSyncRuleSetOwn(key, std::atoi(v.c_str()))) {
      changed = true; // (a session's rule: the file's value is the player's own after it, the host's now)
      continue;
    }
    if (std::to_string(*now) == v) {
      continue;
    }
    portSettingsSetKey(key, v.c_str());
    changed = true;
  }
  if (!changedInMenu.empty()) {
    std::printf("[savefiles] file %s: %d setting(s) changed with no file played set over its own\n",
                sLoadedId.c_str(), static_cast<int>(changedInMenu.size()));
    menuChangesTaken();
  }
  if (changed) {
    sApplying = true;
    portSettingsSave();
    sApplying = false;
  }
  seeNow();
  loadedSay(slot);
  runCheck(slot, text);
}

// a settings write (settings_aurora.c's portSettingsSave): the per-file settings changed while a loaded file is
// played are kept for it until its next save. Not a load's own, not a session's rules (the host's, online), not
// a replay's or the daily's or the dojo's settings for their run, not console-accurate mode's originals.
// The per-file settings as settings.txt had them when the game last wrote it (<user>/settings_per_file_seen.txt,
// "key=value" lines): a start that finds settings.txt saying otherwise was changed outside the game, by
// RecompLauncher's settings page (recomplauncher.json: Difficulty), and under it that change is taken as one made in
// the launcher with no file played (kMenuId below), so the next file loaded plays with it rather than its block's.
std::string seenPath() { return std::string(portSettingsUserPath()) + "/settings_per_file_seen.txt"; }

// "key=value" lines of a file, the per-file settings' only
std::map<std::string, int> perFileLines(const std::string& path) {
  std::map<std::string, int> out;
  const std::vector<uint8_t> bytes = readAll(path);
  const std::string text(bytes.begin(), bytes.end());
  size_t at = 0;
  while (at < text.size()) {
    const size_t end = std::min(text.find('\n', at), text.size());
    std::string line = text.substr(at, end - at);
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    const size_t eq = line.find('=');
    if (!line.empty() && line[0] != '#' && eq != std::string::npos) {
      const std::string key = line.substr(0, eq);
      for (const char* k : allKeys()) {
        if (key == k) {
          out[key] = std::atoi(line.c_str() + eq + 1);
          break;
        }
      }
    }
    at = end + 1;
  }
  return out;
}

std::map<std::string, int> settingsFileLines() {
  return perFileLines(std::string(portSettingsUserPath()) + "/settings.txt");
}

void seenWrite(const std::map<std::string, int>& seen) {
  std::string text = "# Paper Cut: the per-file settings as settings.txt had them at the game's last write\n";
  for (const auto& kv : seen) {
    text += kv.first + "=" + std::to_string(kv.second) + "\n";
  }
  writeAll(seenPath(), text.data(), text.size(), portfile::kNoSync);
}

// at the load (settings.txt just read, nothing written yet): changes made outside the game since its last write,
// under RecompLauncher, kept for the next file loaded
void outsideChanges(const std::map<std::string, int>& file) {
  const char* launcher = SDL_getenv("RECOMPLAUNCHER");
  if (launcher == nullptr || std::strcmp(launcher, "1") != 0 || !*sPerFile || portReplayActive()) {
    return;
  }
  const std::map<std::string, int> written = perFileLines(seenPath());
  if (written.empty()) {
    return; // (no write seen yet: nothing to tell a change against)
  }
  bool any = false;
  for (const auto& kv : file) {
    const auto before = written.find(kv.first);
    if (before != written.end() && before->second == kv.second) {
      continue;
    }
    since()[kMenuId][kv.first] = kv.second;
    std::printf("[savefiles] settings.txt changed outside the game (RecompLauncher): %s=%d kept for the next file "
                "loaded\n",
                kv.first.c_str(), kv.second);
    any = true;
  }
  if (any) {
    std::fflush(stdout);
    sinceWrite();
  }
}

// settings.txt as the game has it now, against what it had at the game's last write
void fileSeen() {
  static bool sLooked = false;
  static std::map<std::string, int> sFile;
  const std::map<std::string, int> file = settingsFileLines();
  if (!sLooked) {
    sLooked = true;
    outsideChanges(file);
    sFile = perFileLines(seenPath());
  }
  if (file != sFile) {
    sFile = file;
    seenWrite(file);
  }
}

void settingsWritten() {
  std::map<std::string, int> was = sSeen;
  seeNow();
  fileSeen(); // (RecompLauncher's changes to settings.txt: outsideChanges)
  if (sApplying || !*sPerFile || portReplayActive() || portDojoActive() || portDailyRulesInPlace()) {
    return;
  }
  // no file played (the launcher, the title, the file select): kept for the next file loaded
  const std::string id = sLoadedId.empty() || !validId(sLoadedId) || !inPlay() ? std::string(kMenuId) : sLoadedId;
  bool any = false;
  for (const char* key : allKeys()) {
    const auto now = sSeen.find(key), before = was.find(key);
    int own = 0;
    if (now == sSeen.end() || before == was.end() || now->second == before->second ||
        portStateSyncRuleOwn(key, &own) != 0 || portConsoleAccurateCovers(key)) {
      continue;
    }
    since()[id][key] = now->second;
    if (id == kMenuId) {
      std::printf("[savefiles] no file played: %s=%d kept for the next file loaded\n", key, now->second);
    } else {
      std::printf("[savefiles] file %s: %s=%d kept for it until its next save\n", id.c_str(), key, now->second);
    }
    any = true;
  }
  if (any) {
    std::fflush(stdout);
    sinceWrite();
  }
}

// --- the library ---

bool sDirty = true; // the list to read again

// the thumbnail: the picture as shown when the game saved, made small on the
// capture's thread and written there
struct ThumbJob {
  std::string path;
};

void SDLCALL thumbRead(void* user, const unsigned char* rgba, unsigned int w, unsigned int h) {
  ThumbJob* job = static_cast<ThumbJob*>(user);
  if (rgba != nullptr && w > 0 && h > 0) {
    const int tw = 192, th = std::max(1, std::min(144, static_cast<int>(192ull * h / w)));
    SDL_Surface* s = SDL_CreateSurface(tw, th, SDL_PIXELFORMAT_RGB24);
    if (s != nullptr) {
      for (int y = 0; y < th; y++) {
        uint8_t* row = static_cast<uint8_t*>(s->pixels) + static_cast<size_t>(y) * s->pitch;
        for (int x = 0; x < tw; x++) {
          // a box filter over the source pixels under this one
          const unsigned x0 = x * w / tw, x1 = std::max(x0 + 1, (x + 1) * w / tw);
          const unsigned y0 = y * h / th, y1 = std::max(y0 + 1, (y + 1) * h / th);
          unsigned sum[3] = {0, 0, 0}, n = 0;
          for (unsigned sy = y0; sy < y1; sy += 2) {
            for (unsigned sx = x0; sx < x1; sx += 2) {
              const unsigned char* p = rgba + (static_cast<size_t>(sy) * w + sx) * 4;
              sum[0] += p[0];
              sum[1] += p[1];
              sum[2] += p[2];
              n++;
            }
          }
          for (int c = 0; c < 3; c++) {
            row[x * 3 + c] = static_cast<uint8_t>(sum[c] / std::max(n, 1u));
          }
        }
      }
      SDL_SaveBMP(s, job->path.c_str());
      SDL_DestroySurface(s);
      sDirty = true;
    }
  }
  delete job;
}

bool keepImage(const std::string& id, const uint8_t* image) {
  const std::string dir = entryDir(id);
  SDL_CreateDirectory(dir.c_str());
  if (!writeAll(dir + "/save.bin", image, kSlot)) {
    std::fprintf(stderr, "save files: can't write %s: %s\n", dir.c_str(), SDL_GetError());
    return false;
  }
  sDirty = true;
  return true;
}

// gPortCardSlotWritten: a save into the card's file slot, kept in the library
void slotWritten(int slot, const uint8_t* image) {
  (void)slot;
  if (!*sLibrary || portReplayPlaying()) {
    if (!*sLibrary) {
      std::printf("[savefiles] slot %d: not kept (Keep every save file is off)\n", slot);
    }
    return; // a playback writes nothing of its own
  }
  PortSaveInfo info;
  const char* extra = portCardImageExtra(image);
  const std::string id = extra != nullptr ? lineOf(extra, "id") : std::string();
  if (!validId(id) || !portSaveImageInfo(image, &info)) {
    return; // an erase, or a copy's empty slot
  }
  if (!keepImage(id, image)) {
    return;
  }
  std::printf("[savefiles] slot %d: file %s kept in the library\n", slot, id.c_str());
  ThumbJob* job = new ThumbJob{entryDir(id) + "/thumb.bmp"};
  if (!aurora_capture_picture(thumbRead, job)) {
    delete job; // a screenshot is being taken: the thumbnail from before stays
  }
}

struct Entry {
  std::string id, name;
  PortSaveInfo info;
  std::string character;
  SDL_Time modified = 0;
  int cardFile = -1; // in the card's File 1-4 (0-3) now
};

std::vector<Entry> sEntries;
std::string sStatus;

std::string infoName(const std::string& id) {
  const std::vector<uint8_t> bytes = readAll(entryDir(id) + "/info.txt");
  const std::string text = "\n" + std::string(bytes.begin(), bytes.end());
  std::string name = lineOf(text, "name");
  if (!name.empty() && name.back() == '\r') {
    name.pop_back();
  }
  return name;
}

// the card's four files' ids (empty where none or not a save)
std::vector<std::string> cardIds(const std::vector<uint8_t>& gci) {
  std::vector<std::string> ids(4);
  for (int i = 0; i < 4; i++) {
    const size_t at = kGciHeader + kMeta + i * kSlot;
    if (gci.size() >= at + kSlot) {
      if (const char* extra = portCardImageExtra(gci.data() + at)) {
        ids[i] = lineOf(extra, "id");
      }
    }
  }
  return ids;
}

void readList() {
  sDirty = false;
  sEntries.clear();
  const std::string dir = libraryDir();
  const std::vector<std::string> ids = cardIds(readAll(cardPath()));
  int count = 0;
  char** found = SDL_GlobDirectory(dir.c_str(), "*", 0, &count);
  for (int i = 0; found != nullptr && i < count; i++) {
    const std::string id = found[i];
    SDL_PathInfo pi;
    if (!validId(id) || !SDL_GetPathInfo((dir + "/" + id + "/save.bin").c_str(), &pi)) {
      continue;
    }
    const std::vector<uint8_t> image = readAll(dir + "/" + id + "/save.bin");
    Entry e;
    e.id = id;
    e.modified = pi.modify_time;
    if (image.size() != kSlot || !portSaveImageInfo(image.data(), &e.info)) {
      continue;
    }
    const char* extra = portCardImageExtra(image.data());
    e.character = extra != nullptr ? lineOf(extra, "char") : std::string();
    e.name = infoName(id);
    for (int k = 0; k < 4; k++) {
      if (ids[k] == id) {
        e.cardFile = k;
      }
    }
    sEntries.push_back(e);
  }
  SDL_free(found);
  std::sort(sEntries.begin(), sEntries.end(), [](const Entry& a, const Entry& b) { return a.modified > b.modified; });
}

// a card slot's save not in the library yet, kept there with a new id
// (written into the image's block), or newer than the library's copy of
// its id, kept over it; returns the id ("" for none)
std::string adopt(std::vector<uint8_t>& gci, int file) {
  const size_t at = kGciHeader + kMeta + file * kSlot;
  PortSaveInfo info;
  if (gci.size() < at + kSlot || !portSaveImageInfo(gci.data() + at, &info)) {
    return {};
  }
  const char* extra = portCardImageExtra(gci.data() + at);
  std::string id = extra != nullptr ? lineOf(extra, "id") : std::string();
  SDL_PathInfo pi;
  if (validId(id) && SDL_GetPathInfo((entryDir(id) + "/save.bin").c_str(), &pi)) {
    // there already; but the card's may be the newer (saved while Keep every save file was off, or its
    // keep failed): then the library takes it, so nothing put over the card brings back the older one
    const std::vector<uint8_t> kept = readAll(entryDir(id) + "/save.bin");
    PortSaveInfo old;
    const bool unreadable = kept.size() != kSlot || !portSaveImageInfo(kept.data(), &old);
    const bool newer = unreadable || (info.saveCount != old.saveCount ? info.saveCount > old.saveCount
                                                                      : info.saveTime > old.saveTime);
    if (newer && (kept.size() != kSlot || std::memcmp(kept.data(), gci.data() + at, kSlot) != 0) &&
        keepImage(id, gci.data() + at)) {
      std::printf("[savefiles] file %d: the card's newer save kept over the library's (id %s)\n", file + 1,
                  id.c_str());
      std::fflush(stdout);
    }
    return id;
  }
  std::string text = extra != nullptr ? std::string(extra) : std::string(PORT_CARD_EXTRA_MAGIC);
  if (!validId(id)) {
    id = newId();
    text = PORT_CARD_EXTRA_MAGIC + ("id=" + id + "\n") + text.substr(sizeof(PORT_CARD_EXTRA_MAGIC) - 1);
  }
  std::vector<uint8_t> image(gci.begin() + long(at), gci.begin() + long(at + kSlot));
  std::memset(image.data() + PORT_CARD_EXTRA_AT, 0, PORT_CARD_EXTRA_SIZE);
  std::memcpy(image.data() + PORT_CARD_EXTRA_AT, text.c_str(), std::min(text.size(), size_t(PORT_CARD_EXTRA_SIZE - 1)));
  // the card's copy carries the id too (main and backup), so its next save updates this entry
  std::memcpy(gci.data() + at, image.data(), kSlot);
  if (gci.size() >= at + 4 * kSlot + kSlot) {
    std::memcpy(gci.data() + at + 4 * kSlot, image.data(), kSlot);
  }
  return keepImage(id, image.data()) ? id : std::string();
}

// the card's saves the library hasn't got, added
int adoptAll() {
  std::vector<uint8_t> gci = readAll(cardPath());
  const std::vector<std::string> before = cardIds(gci);
  int added = 0;
  for (int k = 0; k < 4; k++) {
    SDL_PathInfo pi;
    const bool had = validId(before[k]) && SDL_GetPathInfo((entryDir(before[k]) + "/save.bin").c_str(), &pi);
    if (!had && !adopt(gci, k).empty()) {
      added++;
    }
  }
  return added;
}

// The library's file id put into the card's file (0-3): what waits for the
// card when the game runs (written once it isn't writing, then a restart)
struct Placing {
  std::string id;
  int file = 0;
} sPlacing;

// The records kept beside the card by its file's number (achievements, stats, area maps and
// their copy as of the card's save, stickers, Paper Mario dishes cooked, the Enhancements' loadouts and tracks heard, a chapter replay's kept state): they
// leave the card with the save that goes to the library, in its entry's slot/ folder, and come
// back with it, so a file put in place never takes over (or resets) the records of the one it
// replaces. In the user folder, then their names in the entry.
struct SlotRecord {
  std::string path, kept;
};
std::vector<SlotRecord> slotRecords(int file) {
  const std::string user = portSettingsUserPath(), game = PORT_GAME_ID, n = std::to_string(file + 1);
  const char r = PORT_GAME_ID[3];
  const std::string v = r == 'J' ? "jp" : r == 'P' ? "eu" : "us";
  return {
      {user + "/Achievements/" + game + "/file" + n + ".txt", "achievements.txt"},       // achievements_pc.c
      {user + "/Stats/" + game + "/file" + n + ".txt", "stats.txt"},                     // stats_pc.c
      {user + "/AreaMaps/" + game + "/file" + n + ".txt", "area_maps.txt"},              // area_maps_pc.c
      {user + "/AreaMaps/" + game + "/file" + n + ".saved.txt", "area_maps.saved.txt"},  // (as of the card's save)
      {user + "/Stickers/" + game + "/file" + n + ".txt", "stickers.txt"},               // sticker_pc.c
      {user + "/Recipes/" + game + "/file" + n + ".txt", "recipes.txt"},                 // pm64_food_pc.c
      {user + "/gameplus_" + v + "_file" + n + ".txt", "gameplus.txt"},                  // gameplus2_pc.c
      {user + "/journal_" + v + "_file" + n + ".txt", "journal.txt"},                    // journal_quests_aurora.c
      {user + "/chapter_replay_" + std::to_string(file) + ".bin", "chapter_replay.bin"}, // chapters_aurora.c
  };
}

bool isFile(const std::string& path) {
  SDL_PathInfo pi;
  return SDL_GetPathInfo(path.c_str(), &pi) && pi.type == SDL_PATHTYPE_FILE;
}

// file's records: out's (the save leaving; "" when none could be kept) into its entry, in's
// (the save put there) from its entry
void swapSlotRecords(const std::string& out, const std::string& in, int file) {
  if (out == in) {
    return;
  }
  for (const SlotRecord& r : slotRecords(file)) {
    // (a record's backup, "<record>.prev" (achievements_pc.c): read in its place when the record itself is gone,
    // so it goes with the save leaving too, and never stays to be read back into the save put there)
    const std::string backup = r.path + ".prev";
    const bool here = isFile(r.path), backedUp = !here && isFile(backup);
    if (!out.empty()) {
      const std::string dir = entryDir(out) + "/slot", kept = dir + "/" + r.kept;
      if (here || backedUp) {
        std::vector<uint8_t> bytes = readAll(here ? r.path : backup);
        if (bytes.empty() && here && isFile(backup)) {
          bytes = readAll(backup); // (an emptied record: its backup is the one kept)
        }
        SDL_CreateDirectory(dir.c_str());
        if (!writeAll(kept, bytes.data(), bytes.size())) {
          std::fprintf(stderr, "save files: can't keep %s: %s\n", r.path.c_str(), SDL_GetError());
          continue; // left where it is
        }
      } else {
        SDL_RemovePath(kept.c_str()); // none now: none kept from before either
      }
    } else if (here || backedUp) {
      // no entry to keep them in (the slot's save couldn't be read): kept beside, not lost
      SDL_RemovePath((r.path + ".bak").c_str());
      SDL_RenamePath((here ? r.path : backup).c_str(), (r.path + ".bak").c_str());
    }
    SDL_RemovePath(backup.c_str()); // (the save put there writes its own with its next change)
    const std::string from = entryDir(in) + "/slot/" + r.kept;
    if (isFile(from)) {
      const std::vector<uint8_t> bytes = readAll(from);
      SDL_CreateDirectory(r.path.substr(0, r.path.find_last_of('/')).c_str());
      writeAll(r.path, bytes.data(), bytes.size());
    } else {
      SDL_RemovePath(r.path.c_str()); // a file with no records yet starts its own
    }
  }
}

bool removeEntry(const std::string& id);

bool place(const std::string& id, int file) {
  std::vector<uint8_t> gci = readAll(cardPath());
  const std::vector<uint8_t> image = readAll(entryDir(id) + "/save.bin");
  const size_t at = kGciHeader + kMeta + file * kSlot;
  if (gci.size() < at + 4 * kSlot + kSlot) {
    sStatus = "The memory card has no save file yet: start a game and save once first.";
    return false;
  }
  if (image.size() != kSlot) {
    sStatus = "That save file can't be read.";
    return false;
  }
  // An id is one save file's: one already in another of the card's files goes in as a copy with an id of
  // its own (as the file select's Copy makes one), so the two files never save over one library entry.
  // The copy starts with the records that file has now (achievements, stats, maps, stickers).
  int otherFile = -1;
  {
    const std::vector<std::string> ids = cardIds(gci);
    for (int k = 0; k < 4; k++) {
      if (k != file && ids[k] == id) {
        otherFile = k;
      }
    }
  }
  std::string placed = id;
  std::vector<uint8_t> copy = image;
  if (otherFile >= 0) {
    char block[PORT_CARD_EXTRA_SIZE];
    const char* old = portCardImageExtra(image.data());
    block[0] = '\0';
    extraForSave(file, old != nullptr ? old : "", 1, block, static_cast<int>(sizeof(block)));
    std::memset(copy.data() + PORT_CARD_EXTRA_AT, 0, PORT_CARD_EXTRA_SIZE);
    std::memcpy(copy.data() + PORT_CARD_EXTRA_AT, block,
                std::min(std::strlen(block), static_cast<size_t>(PORT_CARD_EXTRA_SIZE - 1)));
    placed = lineOf(block, "id");
    if (!validId(placed) || placed == id || !keepImage(placed, copy.data())) {
      sStatus = "Could not keep it in Save files.";
      return false;
    }
    for (const char* f : {"/info.txt", "/thumb.bmp"}) {
      const std::vector<uint8_t> bytes = readAll(entryDir(id) + f);
      if (!bytes.empty()) {
        writeAll(entryDir(placed) + f, bytes.data(), bytes.size());
      }
    }
    const std::vector<SlotRecord> from = slotRecords(otherFile), to = slotRecords(file);
    SDL_CreateDirectory((entryDir(placed) + "/slot").c_str());
    for (size_t r = 0; r < from.size() && r < to.size(); r++) {
      if (isFile(from[r].path)) {
        const std::vector<uint8_t> bytes = readAll(from[r].path);
        writeAll(entryDir(placed) + "/slot/" + to[r].kept, bytes.data(), bytes.size());
      }
    }
  }
  const std::string out = adopt(gci, file); // the save there now stays in the library
  if (out == id && otherFile < 0) {
    // the same save file back into its own file: the library's copy as adopt left it (the card's, when
    // that was the newer), never an older one over newer progress
    const std::vector<uint8_t> now = readAll(entryDir(id) + "/save.bin");
    if (now.size() == kSlot) {
      copy = now;
    }
  }
  std::memcpy(gci.data() + at, copy.data(), kSlot);
  std::memcpy(gci.data() + at + 4 * kSlot, copy.data(), kSlot);
  std::string why;
  char name[64];
  portSaveFileName(PORT_GAME_ID[3], name, sizeof(name));
  if (!portSavesWriteFile(PORT_GAME_ID[3], name, gci, why)) {
    sStatus = portTrf("Could not write the memory card: %s", why.c_str());
    if (placed != id) {
      removeEntry(placed);
    }
    return false;
  }
  swapSlotRecords(out, placed, file); // and the records by the file's number with it
  portResumeForget(PORT_GAME_ID, file); // (Continue would bring the file there before back)
  char text[160];
  if (placed != id) {
    std::snprintf(text, sizeof(text),
                  portTr("Put a copy in File %d (it is in File %d too: each file now saves on its own)."), file + 1,
                  otherFile + 1);
    std::printf("[save files] id %s is in File %d: a copy (id %s) put in File %d\n", id.c_str(), otherFile + 1,
                placed.c_str(), file + 1);
    std::fflush(stdout);
  } else {
    std::snprintf(text, sizeof(text), portTr("Put in File %d."), file + 1);
  }
  std::printf("[savefiles] file %s put in File %d of the card\n", id.c_str(), file + 1);
  std::fflush(stdout);
  sStatus = text;
  sDirty = true;
  return true;
}

// true once its folder is gone (the page says when it isn't)
bool removeEntry(const std::string& id) {
  const std::string dir = entryDir(id);
  for (const char* f : {"/save.bin", "/info.txt", "/thumb.bmp"}) {
    SDL_RemovePath((dir + f).c_str());
  }
  for (const SlotRecord& r : slotRecords(0)) {
    SDL_RemovePath((dir + "/slot/" + r.kept).c_str());
  }
  SDL_RemovePath((dir + "/slot").c_str());
  SDL_RemovePath(dir.c_str());
  sDirty = true;
  return !SDL_GetPathInfo(dir.c_str(), nullptr);
}

// --- thumbnails for the page ---

struct Thumb {
  SDL_Time modified = -1;
  ImTextureID tex{};
  int w = 0, h = 0;
  Uint64 looked = 0; // (when its file was last looked at: every entry's, every frame, was a disk stat each)
  bool there = false;
};
std::map<std::string, Thumb> sThumbs;

const Thumb* thumbOf(const std::string& id) {
  Thumb& t = sThumbs[id];
  const Uint64 now = SDL_GetTicks();
  if (t.looked != 0 && now - t.looked < 2000) {
    return t.there && t.w > 0 ? &t : nullptr;
  }
  t.looked = now;
  const std::string path = entryDir(id) + "/thumb.bmp";
  SDL_PathInfo pi;
  t.there = SDL_GetPathInfo(path.c_str(), &pi);
  if (!t.there) {
    return nullptr;
  }
  if (t.modified != pi.modify_time) {
    t.modified = pi.modify_time; // (Aurora keeps a texture for the run: one per change)
    SDL_Surface* s = SDL_LoadBMP(path.c_str());
    SDL_Surface* rgba = s != nullptr ? SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32) : nullptr;
    if (rgba != nullptr && rgba->pitch == rgba->w * 4) {
      t.tex = aurora_imgui_add_texture(static_cast<uint32_t>(rgba->w), static_cast<uint32_t>(rgba->h), rgba->pixels);
      launcherShotTexture(t.tex, rgba->w, rgba->h, rgba->pixels); // (so the UI captures draw it too)
      t.w = rgba->w;
      t.h = rgba->h;
    }
    SDL_DestroySurface(rgba);
    SDL_DestroySurface(s);
  }
  return t.w > 0 ? &t : nullptr;
}

std::string playTime(long long seconds) {
  char text[32];
  std::snprintf(text, sizeof(text), "%lld:%02lld", seconds / 3600, (seconds / 60) % 60);
  return text;
}

std::string savedDate(long long gcSeconds) {
  // OSTime counts from 2000-01-01; SDL_Time from 1970-01-01
  const SDL_Time t = static_cast<SDL_Time>(gcSeconds + 946684800ll) * 1000000000ll;
  SDL_DateTime dt;
  if (gcSeconds <= 0 || !SDL_TimeToDateTime(t, &dt, false)) {
    return {};
  }
  char text[40];
  std::snprintf(text, sizeof(text), "%04d-%02d-%02d %02d:%02d", dt.year, dt.month, dt.day, dt.hour, dt.minute);
  return text;
}

const char* chapterName(int chapter) {
  static const char* const kNames[] = {"Prologue",  "Chapter 1", "Chapter 2", "Chapter 3", "Chapter 4",
                                       "Chapter 5", "Chapter 6", "Chapter 7", "Chapter 8", "The end"};
  return portTr(kNames[std::clamp(chapter, 0, 9)]);
}

// The one question (decision 5), at the top of Saves > Save files while it waits: which of the card's files from
// before 0.6.0 is the randomizer file. Each file with an id and no run of its own has a button, and None of them.
// the card's file i (0-3) can be named by the one question: a file from before with an id and no run of its own
// (the running game's card, or before it has read it the card file, gci)
bool randoFileEligible(int i, const std::vector<uint8_t>& gci) {
  const char* live = portCardSlotExtra(i);
  std::string block = live != nullptr ? std::string(live) : std::string();
  if (block.empty()) {
    const size_t at = kGciHeader + kMeta + static_cast<size_t>(i) * kSlot;
    const char* extra = gci.size() >= at + kSlot ? portCardImageExtra(gci.data() + at) : nullptr;
    block = extra != nullptr ? std::string(extra) : std::string();
  }
  return validId(lineOf(block, "id")) && lineOf(block, "run.rando").empty() && lineOf(block, "run.ap").empty();
}

void randoQuestion() {
  if (!portSaveFilesRandoAsking()) {
    return;
  }
  ImGui::TextWrapped("%s", portTr("The randomizer now stays with the file it was started with. Which file is your "
                                  "randomizer file? The others play without it."));
  const std::vector<uint8_t> gci = readAll(cardPath());
  bool any = false;
  for (int i = 0; i < 4; i++) {
    if (!randoFileEligible(i, gci)) {
      continue; // (no file from before there, or one with a run of its own)
    }
    char label[48];
    std::snprintf(label, sizeof(label), "%s##rando_file%d", portTr(i == 0 ? "File 1" : i == 1 ? "File 2" : i == 2 ? "File 3" : "File 4"), i);
    if (any) {
      portui::sameLineOrButton(label);
    }
    any = true;
    if (portui::button(label)) {
      portSaveFilesRandoAnswer(i);
    }
  }
  const char* none = portTrLabel("None of them##rando_file_none");
  if (any) {
    portui::sameLineOrButton(none);
  }
  if (portui::button(none)) {
    portSaveFilesRandoAnswer(-1);
  }
  ImGui::Separator();
}

void librarySection(int inGame) {
  static Uint64 sRead;
  static std::string sConfirm, sRenaming;
  static char sName[64];
  static int sFile = 0;
  if (sDirty || SDL_GetTicks() - sRead > 5000) {
    readList();
    sRead = SDL_GetTicks();
  }
  randoQuestion();
  if (portui::button(portTrLabel("Add the card's saves to the library##library_add"))) {
    const int added = adoptAll();
    char text[96];
    std::snprintf(text, sizeof(text), portTr("%d added."), added);
    sStatus = text;
    // (the card's own copy gets its id at its next save)
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 7);
  const char* files[] = {"File 1", "File 2", "File 3", "File 4"};
  const char* filesTr[4];
  for (int i = 0; i < 4; i++) {
    filesTr[i] = portTr(files[i]);
  }
  ImGui::SameLine();
  ImGui::Combo(portTrLabel("Play in"), &sFile, filesTr, 4);
  const bool locked = inGame && !portRestartSupported();
  if (sEntries.empty()) {
    ImGui::TextDisabled("%s", portTr("No save files yet: each save the game writes is kept here."));
  }
  const float thumbH = ImGui::GetFontSize() * 4.5f;
  for (const Entry& e : sEntries) {
    ImGui::PushID(e.id.c_str());
    ImGui::Separator();
    if (const Thumb* t = thumbOf(e.id)) {
      ImGui::Image(t->tex, ImVec2(thumbH * t->w / t->h, thumbH));
    } else {
      ImGui::Dummy(ImVec2(thumbH * 4 / 3, thumbH));
    }
    ImGui::SameLine();
    ImGui::BeginGroup();
    const std::string title = !e.name.empty() ? e.name : e.info.name;
    ImGui::TextUnformatted(title.c_str());
    ImGui::TextDisabled("%s  ·  %s %d  ·  %s  ·  %s", chapterName(e.info.chapter), portTr("Level"), e.info.level,
                        playTime(e.info.seconds).c_str(),
                        portTr(e.character == "luigi"    ? "Luigi"
                               : e.character == "peach"  ? "Peach"
                               : e.character == "bowser" ? "Bowser"
                                                         : "Mario"));
    const std::string date = savedDate(e.info.saveTime);
    if (e.cardFile >= 0) {
      ImGui::TextDisabled(portTr("Saved %s on %s · in File %d"), date.c_str(), e.info.map, e.cardFile + 1);
    } else {
      ImGui::TextDisabled(portTr("Saved %s on %s"), date.c_str(), e.info.map);
    }
    ImGui::BeginDisabled(locked || portRestartWaiting());
    const bool confirmPlace = sConfirm == "p" + e.id;
    char label[96];
    std::snprintf(label, sizeof(label), "%s##place",
                  portTr(confirmPlace ? (inGame ? "Replace that file and restart" : "Replace that file")
                                      : (inGame ? "Play in that file and restart" : "Play in that file")));
    if (portui::button(label, true)) {
      if (!confirmPlace) {
        sConfirm = "p" + e.id;
      } else {
        sConfirm.clear();
        std::printf("[savefiles] file %s: Play in File %d%s\n", e.id.c_str(), sFile + 1, inGame ? " (and restart)" : "");
        if (inGame) {
          sPlacing = Placing{e.id, sFile};
          portRestartRequestWith(0, [] { return place(sPlacing.id, sPlacing.file) ? 1 : 0; });
        } else {
          place(e.id, sFile);
        }
      }
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (portui::button(portTrLabel("Rename"), true)) {
      sRenaming = e.id;
      std::snprintf(sName, sizeof(sName), "%s", title.c_str());
    }
    ImGui::SameLine();
    const bool confirmDelete = sConfirm == "d" + e.id;
    if (portui::button(portTrLabel(confirmDelete ? "Delete it for good" : "Delete"), true)) {
      if (!confirmDelete) {
        sConfirm = "d" + e.id;
      } else {
        sConfirm.clear();
        sStatus = removeEntry(e.id) ? "Deleted." : "It couldn't be deleted: is the folder open elsewhere?";
        std::printf("[savefiles] file %s: %s\n", e.id.c_str(), sStatus.c_str());
      }
    }
    if (confirmDelete && e.cardFile >= 0) {
      ImGui::TextDisabled(portTr("It stays in File %d of the memory card."), e.cardFile + 1);
    }
    if (sRenaming == e.id) {
      ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12);
      const bool enter = ImGui::InputText("##name", sName, sizeof(sName), ImGuiInputTextFlags_EnterReturnsTrue);
      ImGui::SameLine();
      if (portui::button(portTrLabel("Save##name"), true) || enter) {
        if (portUiClickValue()[0] != '\0') { // (a test's click: the name typed)
          std::snprintf(sName, sizeof(sName), "%s", portUiClickValue());
        }
        const std::string text = std::string("name=") + sName + "\n";
        sStatus = writeAll(entryDir(e.id) + "/info.txt", text.data(), text.size()) ? "Renamed."
                                                                                     : "The name couldn't be saved.";
        std::printf("[savefiles] file %s named \"%s\": %s\n", e.id.c_str(), sName, sStatus.c_str());
        sRenaming.clear();
        sDirty = true;
      }
    }
    ImGui::EndGroup();
    ImGui::PopID();
  }
  if (locked) {
    ImGui::TextDisabled("%s", portTr("Put a file in the memory card from the launcher, before the game starts."));
  } else if (portRestartWaiting()) {
    ImGui::TextDisabled("%s", portTr("Restarting when the game has finished saving..."));
  }
  if (!sStatus.empty()) {
    ImGui::TextUnformatted(portTr(sStatus.c_str()));
  }
}

// Co-op copies (port/include/port/statesync.h portCoopCopyList): the copies of a host's adventure kept while
// playing together online, <user>/coop. Each: the host, the room, when it was last kept, where its story is;
// Keep as a file (into an empty file of the card, as the launcher's offer does: a file of its own, also kept
// in the library) and Delete (asked first). The card is written itself, so not while the game runs it.
void coopSection(int inGame) {
  static Uint64 sRead;
  static std::vector<PortCoopCopyInfo> sCopies;
  static std::vector<PortSaveInfo> sInfo;
  static std::string sConfirm, sSaid;
  static bool sTested;
  if (!sTested) {
    // tests: $TTYD_COOP_COPY (a slot image or a .gci) kept as a copy from $TTYD_COOP_COPY_HOST, once
    sTested = true;
    if (const char* path = SDL_getenv("TTYD_COOP_COPY")) {
      std::vector<uint8_t> data = readAll(path);
      const size_t at = data.size() > kSlot ? kGciHeader + kMeta : 0;
      const char* host = SDL_getenv("TTYD_COOP_COPY_HOST");
      if (data.size() >= at + kSlot) {
        std::printf("[together] test co-op copy for Save files: %s\n",
                    portCoopCopyWrite(host != nullptr ? host : "Host", "TEST", data.data() + at, kSlot) ? "kept"
                                                                                                         : "not a save");
        std::fflush(stdout);
      }
    }
  }
  // the card's empty files (a copy goes into one, never over a save): read with the copies, not every frame (the
  // whole card each time, 136 KB)
  static int sFreeFile = -1;
  static bool sCard;
  if (sRead == 0 || SDL_GetTicks() - sRead > 3000) {
    sRead = SDL_GetTicks();
    {
      const std::vector<uint8_t> gci = readAll(cardPath());
      sCard = gci.size() >= kGciHeader + kMeta + 4 * kSlot;
      sFreeFile = -1;
      for (int f = 0; f < 4 && sFreeFile < 0; f++) {
        const size_t at = kGciHeader + kMeta + static_cast<size_t>(f) * kSlot;
        PortSaveInfo info;
        if (gci.size() >= at + kSlot && !portSaveImageInfo(gci.data() + at, &info)) {
          sFreeFile = f;
        }
      }
    }
    sCopies.assign(32, PortCoopCopyInfo{});
    sCopies.resize(static_cast<size_t>(std::max(0, portCoopCopyList(sCopies.data(), 32))));
    sInfo.assign(sCopies.size(), PortSaveInfo{});
    std::vector<uint8_t> image(kSlot);
    for (size_t i = 0; i < sCopies.size(); i++) {
      if (portCoopCopyRead(sCopies[i].file, image.data())) {
        portSaveImageInfo(image.data(), &sInfo[i]);
      }
    }
    static bool sLogged;
    if (!sLogged && !sCopies.empty()) {
      sLogged = true;
      std::printf("[together] Save files: %d co-op copies listed (the newest from %s)\n",
                  static_cast<int>(sCopies.size()), sCopies[0].host);
      std::fflush(stdout);
    }
  }
  if (sCopies.empty()) {
    ImGui::TextDisabled("%s", portTr("None yet: playing together online as a guest keeps a copy of the host's "
                                     "adventure here."));
  }
  const int freeFile = sFreeFile;
  const bool card = sCard;
  for (size_t i = 0; i < sCopies.size(); i++) {
    const PortCoopCopyInfo& c = sCopies[i];
    const PortSaveInfo& info = sInfo[i];
    ImGui::PushID(c.file);
    ImGui::Separator();
    char text[200];
    std::snprintf(text, sizeof(text), portTr("With %s, room %s"), c.host, c.room);
    ImGui::TextUnformatted(text);
    const SDL_Time t = static_cast<SDL_Time>(c.mtime) * 1000000000ll;
    SDL_DateTime dt;
    char when[40] = "";
    if (c.mtime > 0 && SDL_TimeToDateTime(t, &dt, true)) {
      std::snprintf(when, sizeof(when), "%04d-%02d-%02d %02d:%02d", dt.year, dt.month, dt.day, dt.hour, dt.minute);
    }
    if (info.valid) {
      ImGui::TextDisabled("%s  ·  %s %d  ·  %s  ·  %s", chapterName(info.chapter), portTr("Level"), info.level,
                          portAreaPlaceName(info.map), when);
    } else {
      ImGui::TextDisabled("%s", when);
    }
    if (c.taken) {
      ImGui::SameLine();
      ImGui::TextDisabled("%s", portTr("(kept in a file already)"));
    }
    ImGui::BeginDisabled(inGame || freeFile < 0 || !info.valid);
    if (ImGui::SmallButton(portTrLabel("Keep as a file"))) {
      std::vector<uint8_t> image(kSlot);
      char why[192];
      if (portCoopCopyRead(c.file, image.data()) && portSaveFilesPutImage(image.data(), freeFile, why, sizeof(why))) {
        portCoopCopyMarkTaken(c.file);
        std::snprintf(text, sizeof(text), portTr("Kept in File %d."), freeFile + 1);
        sSaid = text;
        sRead = 0;
      } else {
        sSaid = portTr("That save file can't be read.");
      }
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    const bool confirm = sConfirm == c.file;
    if (ImGui::SmallButton(portTrLabel(confirm ? "Delete it for good" : "Delete"))) {
      if (!confirm) {
        sConfirm = c.file;
      } else {
        sConfirm.clear();
        const bool gone = portCoopCopyDelete(c.file) != 0;
        sSaid = portTr(gone ? "Deleted." : "It couldn't be deleted: is the folder open elsewhere?");
        std::printf("[together] Save files: the co-op copy %s %s\n", c.file, gone ? "deleted" : "not deleted");
        std::fflush(stdout);
        sRead = 0;
      }
    }
    ImGui::PopID();
  }
  if (!sCopies.empty() && inGame) {
    ImGui::TextDisabled("%s", portTr("Keep one as a file from the launcher, before the game starts."));
  } else if (!sCopies.empty() && !card) {
    ImGui::TextDisabled("%s", portTr("The memory card has no save file yet: start a game and save once first."));
  } else if (!sCopies.empty() && freeFile < 0) {
    ImGui::TextDisabled("%s", portTr("No empty file on the memory card: delete one first."));
  }
  if (!sSaid.empty()) {
    ImGui::TextUnformatted(sSaid.c_str());
  }
}

// The Start menu's Save files (Saves > Saving): the one question while it waits, by the game's own rows (controller,
// keys, mouse and touch alike), then its row that opens the whole library on the full page, as before
enum { kAskNone = 4, kAskLibrary = 5 };
const char* const kFileNames[] = {"File 1", "File 2", "File 3", "File 4"};

int askRows(PortPauseRow* out, int max) {
  int n = 0;
  if (portSaveFilesRandoAsking() && max > 6) {
    out[n++] = PortPauseRow{"Which file is your randomizer file?",
                            "The randomizer now stays with the file it was started with. Which file is your "
                            "randomizer file? The others play without it.",
                            {}, {}, nullptr, -1, PORT_PAUSE_ROW_HEADING};
    const std::vector<uint8_t> gci = readAll(cardPath());
    for (int i = 0; i < 4; i++) {
      if (randoFileEligible(i, gci)) {
        out[n++] = PortPauseRow{kFileNames[i], "That file keeps the randomizer; the switch turns off for new files.",
                                {}, {}, "Pick", i, PORT_PAUSE_ROW_CONFIRM};
      }
    }
    out[n++] = PortPauseRow{"None of them", "Every file from before plays without the randomizer.", {}, {}, "Pick",
                            kAskNone, PORT_PAUSE_ROW_CONFIRM};
  }
  if (n < max) {
    out[n++] = PortPauseRow{"Save files",
                            "Opens Paper Cut's full settings page on this category: this one isn't in the Start menu.",
                            {}, {}, nullptr, kAskLibrary, 0};
  }
  return n;
}

const char* askAct(int id, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (id == kAskLibrary) {
    portSettingsOpenAt("Saves/Saving");
    return nullptr;
  }
  if (runShared()) {
    return "Not during online play or a replay";
  }
  if (id < 0 || id > kAskNone || !portSaveFilesRandoAsking()) {
    return nullptr;
  }
  std::printf("[s5] the question answered in the Start menu: %s\n", id == kAskNone ? "none of them" : kFileNames[id]);
  if (!portSaveFilesRandoAnswer(id == kAskNone ? -1 : id)) {
    return "That file has no Paper Cut id yet: save it once, then pick it.";
  }
  return id == kAskNone ? "Every file from before plays without the randomizer." : "That file keeps the randomizer.";
}

const PortPauseForm kAskForm = {"Saves", "Save files", askRows, askAct, 0};

struct SaveFiles {
  SaveFiles() {
    portPauseAddForm(&kAskForm);
    sLibrary = portSettingsDeclare("save_library", 1, 0, 1);
    sPerFile = portSettingsDeclare("settings_per_file", 1, 0, 1);
    gPortCardExtraForSave = extraForSave;
    gPortCardExtraApply = extraApply;
    gPortCardExtraPlaying = extraPlaying;
    gPortCardSlotWritten = slotWritten;
    portSettingsAddOverlay(watchTitle, nullptr);
    portSettingsAddToggle("Saves", "Keep every save file",
                          "Each save the game writes is also kept in the library below, with a picture of where it "
                          "was made, so there is no limit of four files.",
                          0, "save_library", "unlimited save files library slots named thumbnail");
    portSettingsAddToggle("Saves", "Settings per save file",
                          "The difficulty, the helpers and the challenge rules are saved with each file and come "
                          "back when it is loaded. Display, sound and controls stay the same for every file.",
                          PORT_SETTING_CHANGES_PLAY, "settings_per_file",
                          "per file save difficulty challenge enhancements gameplay+");
    portSettingsAddSection("Saves", "Save files", nullptr, 0, librarySection,
                           "unlimited save files library slots named thumbnail chapter play time");
    portSettingsAddSection("Saves", "Co-op copies", nullptr, 0, coopSection,
                           "co-op copies online together host guest adventure copy keep delete");
  }
} sSaveFiles;

} // namespace

extern "C" const char* portSaveFilesPerFileKeyAt(int i) {
  if (sPerFile == nullptr || *sPerFile == 0) {
    return nullptr; // (Settings per save file off: none follows the file)
  }
  return i >= 0 && i < static_cast<int>(allKeys().size()) ? allKeys()[static_cast<size_t>(i)] : nullptr;
}

// --- Adventure setup (port/include/port/adventure_setup.h): the record, the chips, the randomizer's restart ---

extern "C" void portAdventureRecord(int slot, const char* lines) {
  if (slot < 0 || slot > 3) {
    return;
  }
  sAdvPending[slot].clear();
  if (lines == nullptr || lines[0] == '\0') {
    return;
  }
  // (its own lines only, whole, and short: the block has 2032 bytes for the id, the settings and this)
  const std::string kept = advLines(std::string("\n") + lines);
  if (kept.size() <= 240) {
    sAdvPending[slot] = kept;
  }
}

extern "C" int portAdventureRandoPending(void) {
  if (portRandoShared()) {
    return 0; // (a session's settings are the host's: nothing of this player's to restart for)
  }
  if (!sRunForId.empty()) {
    return deviceRando() != runRandoNow() ? 1 : 0; // (a start made for a file's own: a new file starts in the player's)
  }
  if (!sAdvRandoKnown) {
    return 0;
  }
  return advRandoNow() != sAdvRandoAtStart ? 1 : 0;
}

namespace {

struct AdvChips {
  std::string shown[4], name[4], rest[4];
  std::string disk; // the card file's block, before the game runs the card
  Uint64 read = 0;
  bool diskRead = false;
};
AdvChips sAdvChips[4];

// slot's block: the running game's card, or before the game starts (the launcher) the card file itself, looked at
// every two seconds
std::string advBlock(int slot) {
  const char* live = portCardSlotExtra(slot);
  if (live != nullptr && live[0] != '\0') {
    return live;
  }
  if (seqGetSeq() != 0) {
    return {}; // (the game has read its card: an empty file, or a save with no block)
  }
  AdvChips& c = sAdvChips[slot];
  const Uint64 now = SDL_GetTicks();
  if (!c.diskRead || now - c.read > 2000) {
    c.diskRead = true;
    c.read = now;
    c.disk.clear();
    const std::vector<uint8_t> gci = readAll(cardPath());
    const size_t at = kGciHeader + kMeta + static_cast<size_t>(slot) * kSlot;
    PortSaveInfo info;
    if (gci.size() >= at + kSlot && portSaveImageInfo(gci.data() + at, &info)) {
      if (const char* extra = portCardImageExtra(gci.data() + at)) {
        c.disk = extra;
      }
    }
  }
  return c.disk;
}

} // namespace

extern "C" int portAdventureChipParts(int slot, const char** shown, const char** names, const char** rests, int max) {
  if (slot < 0 || slot > 3 || max <= 0) {
    return 0;
  }
  const std::string block = advBlock(slot);
  // (a mod the file was played with missing or changed: its warning first, before the file is loaded; mod_notes.h)
  const char* modChip = block.empty() ? nullptr : portModNotesChip(lineOf(block, "id").c_str());
  if (block.empty() || (block.find("\nadv_") == std::string::npos && modChip == nullptr)) {
    return 0; // (a file not started through the page: no chips)
  }
  AdvChips& c = sAdvChips[slot];
  int n = 0;
  // a chip: its name in the menu language (a hero's name as it is, whoever is played now), then what follows it
  // as it is (a seed)
  auto add = [&](const std::string& name, const std::string& rest) {
    if (name.empty() || n >= 4 || n >= max) {
      return;
    }
    c.name[n] = name;
    c.rest[n] = rest;
    c.shown[n] = std::string(portTrNoPlayAs(name.c_str())) + (rest.empty() ? std::string() : " " + rest);
    n++;
  };
  if (modChip != nullptr) {
    add(modChip, std::string());
  }
  const std::string hero = lineOf(block, "adv_hero");
  if (hero != "Mario") {
    add(hero, std::string());
  }
  add(lineOf(block, "adv_style"), std::string());
  const std::string twists = lineOf(block, "adv_twists");
  size_t at = 0;
  while (at < twists.size()) {
    size_t end = twists.find(',', at);
    end = end == std::string::npos ? twists.size() : end;
    const std::string twist = twists.substr(at, end - at);
    const size_t colon = twist.find(':');
    add(twist.substr(0, colon), colon == std::string::npos ? std::string() : twist.substr(colon + 1));
    at = end + 1;
  }
  for (int i = 0; i < n; i++) {
    if (shown != nullptr) {
      shown[i] = c.shown[i].c_str();
    }
    if (names != nullptr) {
      names[i] = c.name[i].c_str();
    }
    if (rests != nullptr) {
      rests[i] = c.rest[i].c_str();
    }
  }
  return n;
}

extern "C" int portSaveFilesFurthest(int* story, unsigned* partners, int* luigiTalk) {
  *story = 0;
  *partners = 0;
  *luigiTalk = 0;
  const std::vector<uint8_t> gci = readAll(cardPath());
  int found = 0;
  for (int slot = 0; slot < 4; slot++) {
    const size_t at = kGciHeader + kMeta + static_cast<size_t>(slot) * kSlot;
    PortSaveInfo info;
    if (gci.size() < at + kSlot || !portSaveImageInfo(gci.data() + at, &info)) {
      continue;
    }
    found = 1;
    *story = std::max(*story, info.story);
    *partners |= info.partners;
    *luigiTalk |= info.luigiTalk;
  }
  return found;
}

extern "C" int portSaveFilesLatest(PortSaveInfo* out) {
  std::memset(out, 0, sizeof(*out));
  const std::vector<uint8_t> gci = readAll(cardPath());
  int found = -1;
  for (int slot = 0; slot < 4; slot++) {
    const size_t at = kGciHeader + kMeta + static_cast<size_t>(slot) * kSlot;
    PortSaveInfo info;
    if (gci.size() < at + kSlot || !portSaveImageInfo(gci.data() + at, &info)) {
      continue;
    }
    if (found < 0 || info.saveTime > out->saveTime) {
      *out = info;
      found = slot;
    }
  }
  return found;
}

extern "C" const char* portSaveFilesSlotId(int slot) {
  static std::string sIds[4];
  if (slot < 0 || slot > 3) {
    return "";
  }
  sIds[slot] = lineOf(advBlock(slot), "id");
  if (sIds[slot].empty()) {
    // (in play with no file loaded yet, a warp's start: the card file itself, read every two seconds at most)
    static std::string sDisk[4];
    static Uint64 sRead[4];
    const Uint64 now = SDL_GetTicks();
    if (sRead[slot] == 0 || now - sRead[slot] > 2000) {
      sRead[slot] = now;
      sDisk[slot].clear();
      const std::vector<uint8_t> gci = readAll(cardPath());
      const size_t at = kGciHeader + kMeta + static_cast<size_t>(slot) * kSlot;
      PortSaveInfo info;
      if (gci.size() >= at + kSlot && portSaveImageInfo(gci.data() + at, &info)) {
        if (const char* extra = portCardImageExtra(gci.data() + at)) {
          sDisk[slot] = lineOf(extra, "id");
        }
      }
    }
    sIds[slot] = sDisk[slot];
  }
  return sIds[slot].c_str();
}

extern "C" int portAdventureChips(int slot, const char** out, int max) {
  return portAdventureChipParts(slot, out, nullptr, nullptr, max);
}

// The guest's co-op save copy (port/include/port/together.h), from the launcher: the image into the card's
// file as a file of its own (a new id, the copy's own settings, as the file select's Copy makes one), kept in
// the library too; the save there before kept in the library first, and the records by the file's number go
// with it (place's). Writes the card file itself: the game isn't running it yet.
extern "C" int portSaveFilesPutImage(const unsigned char* src, int file, char* why, int cap) {
  auto fail = [&](const char* text) {
    std::snprintf(why, static_cast<size_t>(cap), "%s", text);
    return 0;
  };
  PortSaveInfo info;
  if (src == nullptr || file < 0 || file > 3 || !portSaveImageInfo(src, &info)) {
    return fail("That save file can't be read.");
  }
  std::vector<uint8_t> gci = readAll(cardPath());
  const size_t at = kGciHeader + kMeta + static_cast<size_t>(file) * kSlot;
  if (gci.size() < at + 4 * kSlot + kSlot) {
    return fail("The memory card has no save file yet: start a game and save once first.");
  }
  std::vector<uint8_t> image(src, src + kSlot);
  char block[PORT_CARD_EXTRA_SIZE];
  const char* old = portCardImageExtra(src);
  block[0] = '\0';
  extraForSave(file, old != nullptr ? old : "", 1, block, static_cast<int>(sizeof(block)));
  std::memset(image.data() + PORT_CARD_EXTRA_AT, 0, PORT_CARD_EXTRA_SIZE);
  std::memcpy(image.data() + PORT_CARD_EXTRA_AT, block,
              std::min(std::strlen(block), static_cast<size_t>(PORT_CARD_EXTRA_SIZE - 1)));
  const std::string id = lineOf(block, "id");
  if (!validId(id) || !keepImage(id, image.data())) {
    return fail("Could not keep it in Save files.");
  }
  const std::string out = adopt(gci, file); // the save there now stays in the library
  std::memcpy(gci.data() + at, image.data(), kSlot);
  std::memcpy(gci.data() + at + 4 * kSlot, image.data(), kSlot);
  std::string problem;
  char name[64];
  portSaveFileName(PORT_GAME_ID[3], name, sizeof(name));
  if (!portSavesWriteFile(PORT_GAME_ID[3], name, gci, problem)) {
    return fail("Could not write the memory card.");
  }
  swapSlotRecords(out, id, file);
  portResumeForget(PORT_GAME_ID, file);
  std::printf("[together] co-op copy put into file %d (save files id %s)\n", file + 1, id.c_str());
  std::fflush(stdout);
  return 1;
}

// settings_aurora.c's portSettingsSave, after each write (port/include/port/save_files.h)
extern "C" void portSaveFilesSettingsWritten(void) {
  settingsWritten();
}

// --- a save file's own run at start, and the one question (port/include/port/save_files.h) ---

extern "C" void portSaveFilesRunBoot(void) {
  static bool sDone = false;
  if (sDone || portSettingsUserPath() == nullptr || portSettingsUserPath()[0] == '\0') {
    return;
  }
  sDone = true;
  if (portReplayActive() || portRandoShared()) {
    return; // (a recording's or a session's start: their own run, and the question waits for the player's own)
  }
  // the one question, at the first start after 0.6.0: nothing to ask with the randomizer off
  SDL_PathInfo info;
  if (!SDL_GetPathInfo(legacyPath().c_str(), &info)) {
    if (deviceRando() == "-") {
      legacyWrite({}, {});
      std::printf("[s5] the randomizer is off: files from before play without it (nothing to ask)\n");
    } else {
      std::printf("[s5] the randomizer is on: which file from before is the randomizer file is asked (Saves)\n");
    }
  }
  const std::vector<uint8_t> bytes = readAll(nextRunPath());
  if (bytes.empty()) {
    return;
  }
  SDL_RemovePath(nextRunPath().c_str()); // (once: a start after this one is the player's own again)
  const char* load = SDL_getenv("TTYD_LOAD_SAVE");
  if (load != nullptr && load[0] != '\0') {
    std::printf("[s5] next_run.txt dropped: this start loads a save of its own\n");
    return;
  }
  const std::string text = "\n" + std::string(bytes.begin(), bytes.end());
  const std::string id = lineOf(text, "id"), slotText = lineOf(text, "slot"), rando = lineOf(text, "rando"),
                    ap = lineOf(text, "ap"), path = lineOf(text, "load");
  const int slot = slotText.size() == 1 && slotText[0] >= '0' && slotText[0] <= '3' ? slotText[0] - '0' : -1;
  if (slot < 0 || !validId(id)) {
    std::printf("[s5] next_run.txt is not one: dropped\n");
    return;
  }
  if (!rando.empty() && !portRandoFileRun(rando)) {
    std::printf("[s5] next_run.txt: '%s' is not a permalink: the randomizer as the switch has it\n", rando.c_str());
  }
  if (!ap.empty()) {
    sRunAp = ap == "-" ? std::string() : ap;
    sRunApSet = true;
  }
  sRunForId = id;
  if (!path.empty()) {
    portWarpRequestResume(path.c_str(), slot);
  } else {
    // (no save to warp from: the run is in place, the player picks the file; the card isn't read yet at the title,
    // so the card file's own slot can't be continued from here)
    std::printf("[s5] next_run.txt names no save: file %d is picked from the file select\n", slot + 1);
  }
  std::printf("[s5] this start is file %d's (randomizer %s, seed file %s): it loads at the title\n", slot + 1,
              rando.empty() ? "as the switch" : rando.c_str(), ap.empty() ? "as set" : ap.c_str());
  std::fflush(stdout);
}

extern "C" const char* portSaveFilesRunApSeed(void) {
  return sRunApSet ? sRunAp.c_str() : nullptr;
}

extern "C" int portSaveFilesRandoAsking(void) {
  return portSettingsUserPath() != nullptr && portSettingsUserPath()[0] != '\0' && !legacyRead().asked &&
                 deviceRando() != "-"
             ? 1
             : 0;
}

extern "C" int portSaveFilesRandoAnswer(int file) {
  std::string id;
  if (file >= 0 && file <= 3) {
    // (the running game's card, or before it has read it the card file itself)
    const char* live = portCardSlotExtra(file);
    id = live != nullptr && live[0] != '\0' ? lineOf(live, "id") : cardIds(readAll(cardPath()))[static_cast<size_t>(file)];
    if (!validId(id)) {
      return 0; // (no file from before there: it gets its id at its next save)
    }
  }
  const std::string link = deviceRando();
  legacyWrite(id, link);
  if (PortRandoSettings* s = portRandoSettings(portSettingsUserPath()); s != nullptr && link != "-") {
    s->enabled = 0; // (the switch is for new files now: the file named keeps the randomizer it had)
    portRandoSaveSettings();
  }
  std::printf("[s5] the randomizer file from before: %s (%s); the Randomizer switch is off for new files\n",
              id.empty() ? "none" : id.c_str(), link.c_str());
  std::fflush(stdout);
  return 1;
}
