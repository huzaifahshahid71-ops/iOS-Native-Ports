// Console-accurate mode (port/include/port/toggles.h): one switch that puts
// the game back as the GameCube plays it. Turned on, every setting marked
// "changes play" (each feature's, and Run speed), and the ones that change the
// game's timing without being marked (Text speed, Faster text outside battle,
// Menu speed, Rewind), and the fun toggles, go back to the original game's value, and the page
// locks them while it is on. Their values as they were are kept in
// <user>/console_accurate.txt, and come back when it is turned off. The
// speedrun glitches are the game's own (Paper Cut never patches them out), so
// they are all there. Races and leaderboards ask portConsoleAccurate().
//
// Online, the host's settings travel as a whole: a guest gets its values and
// its switch together, and keeps none of them in console_accurate.txt. Online
// and in replays the once-a-second check doesn't run (it goes by the clock, so
// each game would put a setting back on another frame), and a save file's own
// settings (save_files.cpp) leave the locked ones alone, on every side alike.
#include "port/presets.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/toggles.h"
#include "port/tr.h"
#include <SDL3/SDL.h>
#include "../file_util.h"
#include <imgui.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

extern "C" int portSettingsPlayKeys(const char** keys, int max); // settings_ui.cpp

namespace {

constexpr const char* kLabel = "Console-accurate mode";

// timing settings not marked "changes play", and the original game's value
// where it isn't the setting's default
struct Forced {
  const char* key;
  int original; // -1: the default
};
constexpr Forced kForced[] = {
    {"text_speed", 0},
    {"fast_field_text", 0},
    {"skip_any_scene", 0}, // (scene_skip.cpp)
    {"text_hold_skip", 0},
    {"menu_speed", 0}, // (its default is Fast)
    {"luigi_high_jump", 0}, // (on by default: it acts only while Luigi is the pick)
    {"easy_first_strike", 0},
    {"field_trials", 0},
    {"rewind", 0},
    {"text_fixes", 0}, // (on by default: the original English text as it shipped; text_fixes.cpp)
    {"grodus_reply_fix", 0}, // (on by default: the original's swapped replies take each other's time; grodus_reply.cpp)
    // the fun toggles that only change the picture or the sound (moon gravity is marked)
    {"fun_big_heads", 0},
    {"fun_spin", 0},
    {"fun_cool", 0},
};

// The remake's look and sound: its models and effects, rooms, battle stages, lighting and post
// look, 2D sets and soundtrack. While it is on they are held off as the live toggle's GameCube look holds them
// (portRemakeLookHeld, remake_toggle_pc.c), not put back: their values never change (online a guest's are never
// kept, so a put-back one would be lost), and its rows are locked with their own reason. A remake part added later
// (its sound effects, its movies) reads portRemakeLookHeld and goes here.
constexpr const char* kRemakeLook[] = {"remake_look", "remake_menus", "remake_rooms", "remake_models_on",  "remake_maps_on",        "texture_remake_icons",
                                       "texture_remake_ui", "texture_remake_hud",    "texture_remake_battle",
                                       "texture_remake_tattle", "remake_music"};
constexpr const char* kRemakeNote = "Console-accurate mode is on: the GameCube's look and sound, no remake.";

bool remakeKey(const char* key) {
  for (const char* k : kRemakeLook) {
    if (key != nullptr && std::strcmp(key, k) == 0) {
      return true;
    }
  }
  return false;
}

int* sOn;

std::string savedFile() { return std::string(portSettingsUserPath()) + "/console_accurate.txt"; }

std::vector<std::string> lockedKeys() {
  const char* keys[256];
  const int n = portSettingsPlayKeys(keys, 256);
  std::vector<std::string> out;
  for (int i = 0; i < n; i++) {
    if (std::strcmp(keys[i], "console_accurate") != 0) {
      out.push_back(keys[i]);
    }
  }
  for (const Forced& f : kForced) {
    out.push_back(f.key);
  }
  // and every key a setup puts in place (0.7.0): Console-accurate mode is Classic, locked (the original game's values:
  // Classic's, never a helper's default)
  static const char* cKeys[1024];
  static int cValues[1024];
  const int c = portSetupClassicValues(cKeys, cValues, 1024);
  for (int i = 0; i < c; i++) {
    if (std::find(out.begin(), out.end(), cKeys[i]) == out.end()) {
      out.push_back(cKeys[i]);
    }
  }
  return out;
}

// a setting's value now, by key (a declared one, or one of the fixed fields here)
bool valueOf(const std::string& key, int* v) {
  if (const int* p = portSettingsFind(key.c_str())) {
    *v = *p;
    return true;
  }
  PortSettings* s = portSettings();
  if (key == "text_speed") {
    *v = s->textSpeed;
  } else if (key == "run_speed") {
    *v = s->runSpeed;
  } else {
    return false;
  }
  return true;
}

int originalOf(const std::string& key, const std::map<std::string, int>& classic) {
  for (const Forced& f : kForced) {
    if (key == f.key && f.original >= 0) {
      return f.original;
    }
  }
  // Classic's value where a setup names the key (a helper on by default, quick moves, side jobs: off on the console)
  const auto it = classic.find(key);
  if (it != classic.end()) {
    return it->second;
  }
  int v = 0;
  if (!portSettingsDefault(key.c_str(), &v)) {
    v = 0;
  }
  return v;
}

// the locked settings at the original's values; returns how many were changed
int putBack() {
  int changed = 0;
  std::map<std::string, int> classic;
  {
    static const char* keys[1024];
    static int values[1024];
    const int c = portSetupClassicValues(keys, values, 1024);
    for (int i = 0; i < c; i++) {
      classic[keys[i]] = values[i];
    }
  }
  for (const std::string& key : lockedKeys()) {
    int now = 0;
    const int want = originalOf(key, classic);
    if (valueOf(key, &now) && now != want) {
      portSettingsSetKey(key.c_str(), std::to_string(want).c_str());
      changed++;
      // which one (GitHub #86: a value something keeps changing back would apply the settings each second; the
      // log then names it): each key the first time a run, however many the mode holds, and 20 more after that
      static std::map<std::string, int> sTold;
      static int sAgain;
      int& told = sTold[key];
      if (told == 0 || sAgain < 20) {
        if (told != 0) {
          sAgain++;
        }
        told = 1;
        std::printf("[console] put back %s=%d (was %d)\n", key.c_str(), want, now);
        std::fflush(stdout);
      }
    }
  }
  return changed;
}

// the values console-accurate mode is about to put back, kept for turning it off
void keepValues() {
  std::string text = "# Paper Cut: the settings console-accurate mode put back, restored when it is turned off\n";
  for (const std::string& key : lockedKeys()) {
    int v = 0;
    if (valueOf(key, &v)) {
      text += key + "=" + std::to_string(v) + "\n";
    }
  }
  portfile::writeAll(savedFile(), text.data(), text.size());
}

void turnOn() {
  keepValues();
  const int changed = putBack();
  *sOn = 1;
  std::printf("[console] console-accurate mode on: %d settings back at the original's, %d locked\n", changed,
              (int)lockedKeys().size());
  std::fflush(stdout);
  portSettingsApply();
  portSettingsSave();
}

void turnOff() {
  size_t size = 0;
  char* data = static_cast<char*>(SDL_LoadFile(savedFile().c_str(), &size));
  *sOn = 0;
  std::printf("[console] console-accurate mode off: %s\n", data != nullptr ? "the kept settings back" : "nothing kept");
  std::fflush(stdout);
  if (data != nullptr) {
    std::string text(data, size);
    SDL_free(data);
    size_t at = 0;
    while (at < text.size()) {
      size_t end = text.find('\n', at);
      if (end == std::string::npos) {
        end = text.size();
      }
      std::string line = text.substr(at, end - at);
      at = end + 1;
      if (!line.empty() && line.back() == '\r') {
        line.pop_back();
      }
      const size_t eq = line.find('=');
      if (line.empty() || line[0] == '#' || eq == std::string::npos) {
        continue;
      }
      portSettingsSetKey(line.substr(0, eq).c_str(), line.substr(eq + 1).c_str());
    }
    SDL_RemovePath(savedFile().c_str());
  }
  portSettingsApply();
  portSettingsSave();
}

void section(int) {
  bool on = *sOn != 0;
  if (ImGui::Checkbox(portTrLabel("Console-accurate mode##console_accurate"), &on)) {
    if (on) {
      turnOn();
    } else {
      turnOff();
    }
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("The game as the GameCube plays it: every setting that changes play goes back to the "
                                  "original and is locked, with Text speed, Menu speed and Rewind. The speedrun "
                                  "glitches are the game's own and all still there. Turned off, your settings come "
                                  "back as they were. Races and leaderboards can require it."));
  ImGui::PopStyleColor();
}

// once a second while it is on: anything that changed a locked setting since
// (a preset, a mode's own change) is put back
void tick(int) {
  static Uint64 sNext;
  // (online, as the header says: a guest's values are the host's, never kept in
  // console_accurate.txt, and nothing is put back by this game's own clock)
  if (sOn == nullptr || *sOn == 0 || SDL_GetTicks() < sNext || portReplayActive() || portStateSyncOn()) {
    return;
  }
  sNext = SDL_GetTicks() + 1000;
  // turned on some other way than its switch (settings.txt, a preset or a
  // challenge code, TTYD_SET_): the values are kept first, as the switch keeps
  // them, so turning it off brings them back.
  static bool sKept = false;
  if (!sKept) {
    sKept = true;
    if (!SDL_GetPathInfo(savedFile().c_str(), nullptr)) {
      keepValues();
    }
  }
  if (putBack() > 0) {
    portSettingsApply();
  }
}

const bool sAdded = [] {
  sOn = portSettingsDeclare("console_accurate", 0, 0, 1);
  portSettingsAddSection("Gameplay", kLabel, nullptr, PORT_SETTING_CHANGES_PLAY, section,
                         "console accurate original gamecube vanilla speedrun glitches race leaderboard authentic");
  portSettingsAddOverlay(tick, nullptr);
  return true;
}();

bool forcedKey(const char* key) {
  for (const Forced& f : kForced) {
    if (std::strcmp(key, f.key) == 0) {
      return true;
    }
  }
  // (and Classic's keys: a setup's content switches not marked "changes play", locked too. Read again now and then)
  static std::map<std::string, int> sClassic;
  static Uint64 sAt;
  if (sClassic.empty() || SDL_GetTicks() - sAt > 2000) {
    static const char* keys[1024];
    static int values[1024];
    const int c = portSetupClassicValues(keys, values, 1024);
    sClassic.clear();
    for (int i = 0; i < c; i++) {
      sClassic[keys[i]] = values[i];
    }
    sAt = SDL_GetTicks();
  }
  return sClassic.count(key) != 0 || std::strcmp(key, "run_speed") == 0;
}

} // namespace

// The settings page's item (settings_ui.cpp drawItem): drawn disabled while on.
extern "C" int portConsoleAccurateLocked(unsigned flags, const char* key, const char* label) {
  if (sOn == nullptr || *sOn == 0 || (label != nullptr && std::strcmp(label, kLabel) == 0) ||
      (key != nullptr && std::strcmp(key, "console_accurate") == 0)) {
    return 0;
  }
  return (flags & PORT_SETTING_CHANGES_PLAY) != 0 || (key != nullptr && (forcedKey(key) || remakeKey(key)));
}

// Why a row it locks is off, in English for portTr / portTrGame: the remake look's rows say so (settings_ui.cpp by
// the row's key, pause_settings_aurora.c by its value's address; either may be NULL), the rest the general line.
extern "C" const char* portConsoleAccurateWhy(const char* key, const int* value) {
  bool remake = remakeKey(key);
  for (const char* k : kRemakeLook) {
    remake = remake || (value != nullptr && portSettingsFind(k) == value);
  }
  // the Soundtrack row (music.cpp's choice of the music settings, the remake's among them): locked too, so no
  // choice of it looks live while the game's own music plays
  remake = remake || (value != nullptr && portSettingsChoiceOfValue("soundtrack") == value);
  return remake && sOn != nullptr && *sOn != 0 ? kRemakeNote : nullptr;
}

// A save file's own settings (save_files.cpp): a key it locks, left as it is while it is on
extern "C" int portConsoleAccurateCovers(const char* key) {
  if (sOn == nullptr || *sOn == 0 || key == nullptr) {
    return 0;
  }
  for (const std::string& k : lockedKeys()) {
    if (k == key) {
      return 1;
    }
  }
  return 0;
}

// The Start menu's Settings tab (pause_settings_aurora.c): a control, by its value, can't change.
extern "C" int portConsoleAccurateLockedValue(unsigned flags, const int* value) {
  if (sOn == nullptr || *sOn == 0 || value == sOn) {
    return 0;
  }
  if (flags & PORT_SETTING_CHANGES_PLAY) {
    return 1;
  }
  for (const Forced& f : kForced) {
    if (portSettingsFind(f.key) == value) {
      return 1;
    }
  }
  if (portConsoleAccurateWhy(nullptr, value) != nullptr) {
    return 1; // (the remake look's rows: held off, their values kept)
  }
  return value == &portSettings()->textSpeed || value == &portSettings()->runSpeed;
}
