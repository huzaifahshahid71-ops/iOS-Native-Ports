// Mod sets (port/settings/mod_sets.h): the mods on now kept under a name, and switched to in one press.
#include "../mod_manager.h"
#include "../mod_sets.h"
#include "../settings_ui.h"
#include "../file_util.h"

#include "port/discover.h"
#include "port/labs.h"
#include "port/mods.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace {

struct Set {
  std::string name;
  std::vector<std::string> ids; // in the list's order when it was kept
};

bool on() { return portLabOn("mod_sets") != 0; }

std::string path() { return std::string(portSettingsUserPath()) + "/mod_sets.txt"; }

std::vector<Set> sSets;
std::map<std::string, std::string> sFiles; // save file id -> set name
bool sRead;

std::vector<std::string> split(const std::string& s, char by) {
  std::vector<std::string> out;
  for (size_t p = 0;;) {
    const size_t at = s.find(by, p);
    out.push_back(s.substr(p, at == std::string::npos ? std::string::npos : at - p));
    if (at == std::string::npos) {
      return out;
    }
    p = at + 1;
  }
}

void read() {
  if (sRead || portSettingsUserPath() == nullptr) {
    return;
  }
  sRead = true;
  size_t size = 0;
  char* text = static_cast<char*>(SDL_LoadFile(path().c_str(), &size));
  if (text == nullptr) {
    return;
  }
  const std::string all(text, size);
  SDL_free(text);
  for (std::string line : split(all, '\n')) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    const std::vector<std::string> parts = split(line, '\t');
    if (parts.size() == 3 && parts[0] == "set" && !parts[1].empty()) {
      Set s{parts[1], {}};
      for (const std::string& id : split(parts[2], ',')) {
        if (!id.empty()) {
          s.ids.push_back(id);
        }
      }
      sSets.push_back(std::move(s));
    } else if (parts.size() == 3 && parts[0] == "file" && !parts[1].empty()) {
      sFiles[parts[1]] = parts[2];
    }
  }
}

void write() {
  std::string text;
  for (const Set& s : sSets) {
    text += "set\t" + s.name + "\t";
    for (size_t i = 0; i < s.ids.size(); i++) {
      text += (i ? "," : "") + s.ids[i];
    }
    text += "\n";
  }
  for (const auto& [file, set] : sFiles) {
    text += "file\t" + file + "\t" + set + "\n";
  }
  portfile::writeAll(path(), text); // (whole or not at all: a full disk keeps the old sets)
}

// a name or id as the file keeps it: no tabs, commas or line breaks
std::string clean(std::string s, bool id) {
  for (char& c : s) {
    if (c == '\t' || c == '\n' || c == '\r' || (id && c == ',')) {
      c = ' ';
    }
  }
  while (!s.empty() && s.back() == ' ') {
    s.pop_back();
  }
  while (!s.empty() && s.front() == ' ') {
    s.erase(s.begin());
  }
  return s.substr(0, 60);
}

// the player's own mods (not Paper Cut's built-in ones), as a set takes them
bool counted(const PortModInfo* m) { return m != nullptr && m->folder != nullptr && m->folder[0] != '\0'; }

std::vector<std::string> onNow() {
  std::vector<std::string> ids;
  for (int i = 0; i < portModsCount(); i++) {
    const PortModInfo* m = portModsGet(i);
    if (counted(m) && m->enabled) {
      ids.push_back(clean(m->id, true));
    }
  }
  return ids;
}

Set* find(const std::string& name) {
  for (Set& s : sSets) {
    if (s.name == name) {
      return &s;
    }
  }
  return nullptr;
}

// the set whose mods are exactly the ones on now (the first such), or ""
std::string inUse() {
  std::vector<std::string> now = onNow();
  std::sort(now.begin(), now.end());
  for (const Set& s : sSets) {
    std::vector<std::string> ids = s.ids;
    std::sort(ids.begin(), ids.end());
    if (ids == now) {
      return s.name;
    }
  }
  return {};
}

std::string joined(const std::vector<std::string>& names) {
  std::string out;
  for (const std::string& n : names) {
    out += (out.empty() ? "" : ", ") + n;
  }
  return out;
}

std::string sSaid; // the last result (translated), under the fold
bool sSaidBad;

void keep(const std::string& name) {
  read();
  Set* s = find(name);
  if (s == nullptr) {
    sSets.push_back(Set{name, {}});
    s = &sSets.back();
  }
  s->ids = onNow();
  write();
  std::printf("[modsets] kept '%s': %zu mods\n", name.c_str(), s->ids.size());
  std::fflush(stdout);
  sSaid = portTrf("Kept the mods on now as \"%s\".", name.c_str());
  sSaidBad = false;
}

// the set's mods on, every other mod of the player's off; what isn't installed said
void use(const std::string& name) {
  read();
  const Set* s = find(name);
  if (s == nullptr) {
    return;
  }
  if (portStateSyncOn()) {
    sSaid = portTr("Not while playing online: every player needs the same mods.");
    sSaidBad = true;
    return;
  }
  const std::set<std::string> want(s->ids.begin(), s->ids.end());
  std::set<std::string> found;
  unsigned kinds = 0;
  int changed = 0;
  bool code = false;
  for (int i = 0; i < portModsCount(); i++) {
    const PortModInfo* m = portModsGet(i);
    if (!counted(m)) {
      continue;
    }
    const std::string id = clean(m->id, true);
    const bool should = want.count(id) != 0;
    found.insert(id);
    if ((m->enabled != 0) != should) {
      kinds |= m->kinds;
      code = code || (m->kinds & PORT_MOD_KIND_CODE) != 0;
      portModsSetEnabled(i, should ? 1 : 0);
      changed++;
    }
  }
  if (kinds != 0) {
    modmgr::listChanged(kinds);
  }
  std::vector<std::string> missing;
  for (const std::string& id : s->ids) {
    if (found.count(id) == 0) {
      missing.push_back(id);
    }
  }
  std::printf("[modsets] use '%s': %d changed, missing [%s]\n", name.c_str(), changed, joined(missing).c_str());
  std::fflush(stdout);
  sSaid = portTrf("Using \"%s\": %d mods turned on or off.", name.c_str(), changed);
  if (code) {
    sSaid += std::string(" ") + portTr("A mod with code starts or stops at the next start.");
  }
  if (!missing.empty()) {
    sSaid += std::string(" ") + portTrf("Not installed: %s", joined(missing).c_str());
  }
  sSaidBad = !missing.empty();
  portDiscoverUsed("mod_sets");
}

// the set's list as text to share: its name, then each mod's name, version and id (never the mods)
std::string listText(const Set& s) {
  std::string text = "Paper Cut mod set: " + s.name + "\n";
  for (const std::string& id : s.ids) {
    std::string name = id, version;
    for (int i = 0; i < portModsCount(); i++) {
      const PortModInfo* m = portModsGet(i);
      if (m != nullptr && clean(m->id, true) == id) {
        name = m->name != nullptr && m->name[0] != '\0' ? m->name : id;
        version = m->version != nullptr ? m->version : "";
      }
    }
    text += "- " + name + (version.empty() ? "" : " " + version) + " [" + id + "]\n";
  }
  return text;
}

// a shared list read back: its name and the ids in [brackets], one a line
bool fromText(const std::string& text, Set& out) {
  bool named = false;
  for (std::string line : split(text, '\n')) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    const std::string head = "Paper Cut mod set: ";
    if (line.rfind(head, 0) == 0) {
      out.name = clean(line.substr(head.size()), false);
      named = !out.name.empty();
      continue;
    }
    const size_t open = line.rfind('['), close = line.rfind(']');
    if (line.rfind("- ", 0) == 0 && open != std::string::npos && close != std::string::npos && close > open + 1) {
      out.ids.push_back(clean(line.substr(open + 1, close - open - 1), true));
    }
  }
  return named;
}

char sName[64];
int sPicked = -1;

// a set kept is the one picked (its Use and Copy the list at hand)
void keepAndPick(const std::string& name) {
  keep(name);
  sPicked = -1;
  for (size_t i = 0; i < sSets.size(); i++) {
    if (sSets[i].name == name) {
      sPicked = int(i);
      std::snprintf(sName, sizeof(sName), "%s", name.c_str());
    }
  }
}
std::string sConfirmDelete;

void fold(bool inLauncher, float scale, bool (*button)(const char*, bool)) {
  (void)scale;
  read();
  static bool sTests;
  if (!sTests) {
    sTests = true;
    if (const char* n = SDL_getenv("TTYD_MOD_SET_SAVE"); n != nullptr && n[0] != '\0') {
      // ("A|B": several sets kept, none left picked: a test's click picks one)
      const std::string names = n;
      if (names.find('|') == std::string::npos) {
        keepAndPick(clean(n, false));
      } else {
        size_t from = 0;
        while (from <= names.size()) {
          const size_t bar = std::min(names.find('|', from), names.size());
          const std::string one = clean(names.substr(from, bar - from), false);
          if (!one.empty()) {
            keep(one);
          }
          from = bar + 1;
        }
        sPicked = -1;
        sName[0] = '\0';
      }
    }
    if (const char* n = SDL_getenv("TTYD_MOD_SET_USE"); n != nullptr && n[0] != '\0') {
      use(clean(n, false));
    }
  }
  const std::string now = inUse();
  std::string head = std::string(portTr("Mod sets")) + "  ·  " +
                     (now.empty() ? std::string(portTr("none in use")) : portTrf("in use: %s", now.c_str()));
  if (portExperimental("mod_sets")) {
    head += std::string(" (") + portTr(PORT_EXPERIMENTAL_WORD) + ")";
  }
  const bool open = ImGui::CollapsingHeader((head + "###modsets").c_str());
  portui::notePlaceHere("Mod sets"); // (tests: "srow:Mod_sets", then "srow:Mod_sets/Set_1", "srow:Mod_sets/Use")
  if (!open) {
    return;
  }
  ImGui::PushID("modsets");
  portui::hint("Keep the mods on now under a name, then switch to it in one press: Use turns its mods on and the "
               "others off. A save remembers the set it was made with.");
  for (int i = 0; i < int(sSets.size()); i++) {
    const Set& s = sSets[size_t(i)];
    ImGui::PushID(i);
    const bool isNow = s.name == now;
    const std::string label = s.name + "  (" + std::to_string(s.ids.size()) + ")" +
                              (isNow ? std::string("  ·  ") + portTr("in use") : std::string());
    // (no AllowOverlap: nothing is drawn over the row, and with it a tap or a click where the pointer had only
    // just arrived never picked it, Dear ImGui wanting the row hovered the frame before)
    if (ImGui::Selectable(label.c_str(), sPicked == i)) {
      sPicked = i;
      std::snprintf(sName, sizeof(sName), "%s", s.name.c_str());
      std::printf("[modsets] picked '%s' (set %d)\n", s.name.c_str(), i + 1);
      std::fflush(stdout);
    }
    portui::notePlaceHere(("Mod sets/Set " + std::to_string(i + 1)).c_str());
    ImGui::PopID();
  }
  if (sSets.empty()) {
    portui::hint("No sets yet: turn on the mods you want together, name them below and press Keep as a set.");
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
  ImGui::InputText(portTrLabel("Set name"), sName, sizeof(sName));
  const std::string name = clean(sName, false);
  if (button(portTrLabel("Keep as a set"), false) && !name.empty()) {
    keepAndPick(name);
  }
  const Set* picked = sPicked >= 0 && sPicked < int(sSets.size()) ? &sSets[size_t(sPicked)] : nullptr;
  if (picked != nullptr) {
    ImGui::SameLine();
    if (button(portTrLabel("Use"), true)) {
      use(picked->name);
    }
    portui::notePlaceHere("Mod sets/Use");
    ImGui::SameLine();
    if (button(portTrLabel("Copy the list"), false)) {
      ImGui::SetClipboardText(listText(*picked).c_str());
      sSaid = portTr("The set's list is on the clipboard: mod names only, never the mods.");
      sSaidBad = false;
    }
    ImGui::SameLine();
    if (sConfirmDelete == picked->name) {
      if (button(portTrLabel("Delete it for good"), false)) {
        const std::string gone = picked->name;
        sSets.erase(sSets.begin() + sPicked);
        sPicked = -1;
        sConfirmDelete.clear();
        write();
        std::printf("[modsets] deleted '%s'\n", gone.c_str());
        std::fflush(stdout);
      }
    } else if (button(portTrLabel("Delete set"), false)) {
      sConfirmDelete = picked->name;
    }
  }
  if (button(portTrLabel("Paste a list"), false)) {
    const char* clip = SDL_GetClipboardText();
    Set s;
    if (clip != nullptr && fromText(clip, s)) {
      std::vector<std::string> missing;
      for (const std::string& id : s.ids) {
        bool have = false;
        for (int i = 0; i < portModsCount(); i++) {
          have = have || (counted(portModsGet(i)) && clean(portModsGet(i)->id, true) == id);
        }
        if (!have) {
          missing.push_back(id);
        }
      }
      if (Set* old = find(s.name)) {
        old->ids = s.ids;
      } else {
        sSets.push_back(s);
      }
      write();
      std::printf("[modsets] pasted '%s': %zu mods, missing [%s]\n", s.name.c_str(), s.ids.size(),
                  joined(missing).c_str());
      std::fflush(stdout);
      sSaid = portTrf("Added the set \"%s\".", s.name.c_str());
      if (!missing.empty()) {
        sSaid += std::string(" ") + portTrf("Not installed: %s", joined(missing).c_str());
      }
      sSaidBad = !missing.empty();
    } else {
      sSaid = portTr("The clipboard has no mod set's list (it starts \"Paper Cut mod set:\").");
      sSaidBad = true;
    }
    if (clip != nullptr) {
      SDL_free(const_cast<char*>(clip));
    }
  }
  if (!sSaid.empty()) {
    ImGui::TextColored(sSaidBad ? ImVec4(0.70f, 0.42f, 0.02f, 1.0f) : ImVec4(0.18f, 0.48f, 0.20f, 1.0f), "%s",
                       sSaid.c_str());
  }
  (void)inLauncher;
  ImGui::PopID();
}

// the settings page: inside Games and mods > Mods
void section(int) {
  if (on()) {
    fold(false, 1.f, [](const char* label, bool) { return ImGui::Button(label); });
  }
}

const bool sAdded = [] {
  portSettingsAddSection("Mods", "Mod sets", nullptr, 0, section,
                         "mod sets set profile switch preset group named loadout share list hd hard mode");
  portSettingsSetInside("Mod sets", "Mods");
  return true;
}();

std::set<std::string> sWarned; // files whose load said so already this run

} // namespace

namespace modsets {
void draw(bool inLauncher, float scale, bool (*button)(const char* label, bool primary)) {
  if (on()) {
    fold(inLauncher, scale, button);
  }
}
} // namespace modsets

extern "C" void portModSetsSaved(const char* fileId) {
  if (!on() || fileId == nullptr || fileId[0] == '\0') {
    return;
  }
  read();
  const std::string now = inUse();
  const auto it = sFiles.find(fileId);
  if ((it == sFiles.end() && now.empty()) || (it != sFiles.end() && it->second == now)) {
    return; // (nothing new)
  }
  if (now.empty()) {
    sFiles.erase(fileId);
  } else {
    sFiles[fileId] = now;
  }
  write();
  std::printf("[modsets] file %s saved with the set '%s'\n", fileId, now.c_str());
  std::fflush(stdout);
}

extern "C" void portModSetsLoaded(const char* fileId) {
  if (!on() || fileId == nullptr || fileId[0] == '\0' || !sWarned.insert(fileId).second) {
    return;
  }
  read();
  const auto it = sFiles.find(fileId);
  if (it == sFiles.end() || it->second == inUse() || find(it->second) == nullptr) {
    return;
  }
  const std::string shown = portTrf("This file was played with the mod set \"%s\": Mods, Mod sets, Use.",
                                    it->second.c_str());
  portSaveStateNoticeMade(shown.c_str(),
                          ("This file was played with the mod set \"" + it->second + "\": Mods, Mod sets, Use.").c_str());
  std::printf("[modsets] file %s loaded: made with '%s', in use '%s'\n", fileId, it->second.c_str(), inUse().c_str());
  std::fflush(stdout);
}
