// Mod notes on save files (port/include/port/mod_notes.h): the mods each save was made with, and a warning on the
// file's card when one of them is missing or changed.
//
//   <user>/mod_notes.txt   "<file id>\t<mod id>\t<version>\t<s|o>\t<name>" a line (s: it changes the game; o: a
//                          look of the player's own, a texture or language pack); "<file id>\t-" for a save made
//                          with no mods on
#include "port/mod_notes.h"
#include "port/labs.h"
#include "port/mods.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"
#include "../file_util.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace {

struct Note {
  std::string id, version, name;
  bool shared = true; // it changes the game (online's PORT_MOD_ONLINE_SHARED or LUA): only those are warned about
};

int* sOn; // the setting mod_notes

bool on() { return sOn != nullptr && *sOn != 0 && portLabOn("mod_notes") != 0; }

std::string path() { return std::string(portSettingsUserPath()) + "/mod_notes.txt"; }

std::map<std::string, std::vector<Note>>& notes() {
  static std::map<std::string, std::vector<Note>> sNotes;
  static bool sRead;
  if (sRead || portSettingsUserPath() == nullptr) {
    return sNotes;
  }
  sRead = true;
  size_t size = 0;
  char* text = static_cast<char*>(SDL_LoadFile(path().c_str(), &size));
  if (text == nullptr) {
    return sNotes;
  }
  const std::string all(text, size);
  SDL_free(text);
  size_t at = 0;
  while (at < all.size()) {
    size_t end = all.find('\n', at);
    end = end == std::string::npos ? all.size() : end;
    std::string line = all.substr(at, end - at);
    at = end + 1;
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    std::vector<std::string> parts;
    for (size_t p = 0;;) {
      const size_t tab = line.find('\t', p);
      parts.push_back(line.substr(p, tab == std::string::npos ? std::string::npos : tab - p));
      if (tab == std::string::npos) {
        break;
      }
      p = tab + 1;
    }
    if (parts.size() == 2 && parts[1] == "-" && !parts[0].empty()) {
      sNotes[parts[0]]; // (made with no mods)
    } else if (parts.size() == 5 && !parts[0].empty() && !parts[1].empty()) {
      sNotes[parts[0]].push_back(Note{parts[1], parts[2], parts[4], parts[3] != "o"});
    }
  }
  return sNotes;
}

void write() {
  std::string text;
  for (const auto& [file, list] : notes()) {
    if (list.empty()) {
      text += file + "\t-\n";
    }
    for (const Note& n : list) {
      text += file + "\t" + n.id + "\t" + n.version + "\t" + (n.shared ? "s" : "o") + "\t" + n.name + "\n";
    }
  }
  portfile::writeAll(path(), text); // (whole or not at all: a full disk keeps the old notes)
}

// a mod's own words in the file: no tabs or line breaks
std::string clean(const char* text) {
  std::string out = text != nullptr ? text : "";
  for (char& c : out) {
    if (c == '\t' || c == '\n' || c == '\r') {
      c = ' ';
    }
  }
  return out;
}

// the mods in use now: on, usable, not Paper Cut's own built-in ones; none in safe mode
std::vector<Note> inUse() {
  std::vector<Note> out;
  if (portModsSafeMode() || SDL_getenv("TTYD_NO_MODS") != nullptr) {
    return out;
  }
  for (int i = 0; i < portModsCount(); i++) {
    const PortModInfo* m = portModsGet(i);
    if (m == nullptr || !m->enabled || m->error != nullptr || m->folder == nullptr || m->folder[0] == '\0') {
      continue;
    }
    out.push_back(Note{clean(m->id), clean(m->version), clean(m->name), m->online != PORT_MOD_ONLINE_OWN});
  }
  return out;
}

struct State {
  std::vector<std::string> missing, changed; // names
};

// the file's game-changing mods against the ones in use now
State stateOf(const std::string& fileId) {
  State s;
  const auto it = notes().find(fileId);
  if (it == notes().end()) {
    return s;
  }
  const std::vector<Note> now = inUse();
  for (const Note& n : it->second) {
    if (!n.shared) {
      continue;
    }
    const Note* found = nullptr;
    for (const Note& m : now) {
      if (m.id == n.id) {
        found = &m;
        break;
      }
    }
    if (found == nullptr) {
      s.missing.push_back(n.name.empty() ? n.id : n.name);
    } else if (found->version != n.version) {
      s.changed.push_back(n.name.empty() ? n.id : n.name);
    }
  }
  return s;
}

std::string joined(const std::vector<std::string>& names) {
  std::string out;
  for (const std::string& n : names) {
    out += (out.empty() ? "" : ", ") + n;
  }
  return out;
}

// Saves > Saving > Mod notes, under its switch: the card's four files and their notes
void below(int inGame) {
  (void)inGame;
  if (!on()) {
    return;
  }
  bool any = false;
  for (int slot = 0; slot < 4; slot++) {
    const char* id = portSaveFilesSlotId(slot);
    const auto it = id != nullptr && id[0] != '\0' ? notes().find(id) : notes().end();
    if (it == notes().end()) {
      continue;
    }
    any = true;
    std::vector<std::string> names;
    for (const Note& n : it->second) {
      names.push_back(n.version.empty() ? n.name : n.name + " " + n.version);
    }
    portui::hintText(names.empty() ? portTrf("File %d: played with no mods.", slot + 1)
                                   : portTrf("File %d: played with %s.", slot + 1, joined(names).c_str()));
    const State s = stateOf(id);
    static std::string sSaid[4];
    if (const std::string now = joined(names) + "|" + joined(s.missing) + "|" + joined(s.changed); now != sSaid[slot]) {
      sSaid[slot] = now; // (tests: said once for each change)
      std::printf("[modnotes] page: file %d: mods [%s], missing [%s], changed [%s]\n", slot + 1, joined(names).c_str(),
                  joined(s.missing).c_str(), joined(s.changed).c_str());
      std::fflush(stdout);
    }
    if (!s.missing.empty()) {
      ImGui::TextColored(ImVec4(0.78f, 0.16f, 0.14f, 1.0f), "%s", portTrf("Missing or off now: %s", joined(s.missing).c_str()));
    }
    if (!s.changed.empty()) {
      ImGui::TextColored(ImVec4(0.70f, 0.42f, 0.02f, 1.0f), "%s", portTrf("Another version now: %s", joined(s.changed).c_str()));
    }
  }
  if (!any) {
    portui::hint("No file on the card has notes yet: they are made as you save.");
  }
}

const bool sAdded = [] {
  sOn = portSettingsDeclare("mod_notes", 1, 0, 1);
  portSettingsAddToggle("Saves", "Mod notes",
                        "Each save keeps which mods were on. A file's card in the file select warns when one of its "
                        "mods is missing or changed.",
                        0, "mod_notes", "mods save file missing changed warn version notes");
  portSettingsSetInside("Mod notes", "Save files"); // (in the Save files panel: Saving's page is full)
  portSettingsSetBelow("mod_notes", below);
  return true;
}();

std::set<std::string> sWarned; // files whose load said so already this run

} // namespace

extern "C" void portModNotesSaved(const char* fileId) {
  if (!on() || fileId == nullptr || fileId[0] == '\0') {
    return;
  }
  std::vector<Note> now = inUse();
  if (const auto it = notes().find(fileId); it != notes().end()) {
    bool same = it->second.size() == now.size();
    for (size_t i = 0; same && i < now.size(); i++) {
      same = it->second[i].id == now[i].id && it->second[i].version == now[i].version;
    }
    if (same) {
      return; // (nothing new: the file isn't written again)
    }
  }
  const int count = int(now.size());
  notes()[fileId] = std::move(now);
  write();
  std::printf("[modnotes] file %s saved with %d mods\n", fileId, count);
  std::fflush(stdout);
}

extern "C" void portModNotesCopied(const char* fromId, const char* toId) {
  if (fromId == nullptr || toId == nullptr || toId[0] == '\0') {
    return;
  }
  const auto it = notes().find(fromId);
  if (it == notes().end()) {
    return;
  }
  const std::vector<Note> copy = it->second;
  notes()[toId] = copy;
  write();
  std::printf("[modnotes] file %s: notes copied from %s\n", toId, fromId);
  std::fflush(stdout);
}

extern "C" const char* portModNotesChip(const char* fileId) {
  if (!on() || fileId == nullptr || fileId[0] == '\0') {
    return nullptr;
  }
  const State s = stateOf(fileId);
  return !s.missing.empty() ? "Mods missing" : !s.changed.empty() ? "Mods changed" : nullptr;
}

extern "C" void portModNotesLoaded(const char* fileId) {
  if (!on() || fileId == nullptr || fileId[0] == '\0' || !sWarned.insert(fileId).second) {
    return;
  }
  const State s = stateOf(fileId);
  if (s.missing.empty() && s.changed.empty()) {
    return;
  }
  const std::string missing = joined(s.missing), changed = joined(s.changed);
  std::string shown, english;
  if (!s.missing.empty()) {
    shown = portTrf("Played with mods missing or off now: %s", missing.c_str());
    english = "Played with mods missing or off now: " + missing;
  } else {
    shown = portTrf("Played with other versions of mods: %s", changed.c_str());
    english = "Played with other versions of mods: " + changed;
  }
  portSaveStateNoticeMade(shown.c_str(), english.c_str());
  std::printf("[modnotes] file %s loaded: missing [%s], changed [%s]\n", fileId, missing.c_str(), changed.c_str());
  std::fflush(stdout);
}
