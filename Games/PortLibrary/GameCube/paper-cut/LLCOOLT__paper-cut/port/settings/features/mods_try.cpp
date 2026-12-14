// Try a mod without installing it (port/settings/mods_try.h): installs that last one session.
#include "../mod_manager.h"
#include "../mods_try.h"
#include "../file_util.h"

#include "port/labs.h"
#include "port/mods.h"
#include "port/offscreen.h"
#include "port/settings.h"

#include <SDL3/SDL.h>

#include <cstdio>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace {

// this start's token: a mod tried under another one is from an earlier session
const std::string& session() {
  static const std::string sToken = [] {
    char text[48];
    SDL_Time now = 0;
    SDL_GetCurrentTime(&now);
    std::snprintf(text, sizeof(text), "%llx-%llx", static_cast<unsigned long long>(now),
                  static_cast<unsigned long long>(SDL_GetTicksNS()));
    return std::string(text);
  }();
  return sToken;
}

std::string listPath(const char* userPath) { return std::string(userPath) + "/mods_trial.txt"; }

struct Line {
  std::string session, folder, id;
};

std::vector<Line> readList(const char* userPath) {
  std::vector<Line> out;
  size_t size = 0;
  char* text = static_cast<char*>(SDL_LoadFile(listPath(userPath).c_str(), &size));
  if (text == nullptr) {
    return out;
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
    const size_t a = line.find('\t'), b = a == std::string::npos ? a : line.find('\t', a + 1);
    if (b != std::string::npos && a > 0 && b > a + 1) {
      out.push_back(Line{line.substr(0, a), line.substr(a + 1, b - a - 1), line.substr(b + 1)});
    }
  }
  return out;
}

void writeList(const char* userPath, const std::vector<Line>& lines) {
  std::string text;
  for (const Line& l : lines) {
    text += l.session + "\t" + l.folder + "\t" + l.id + "\n";
  }
  if (lines.empty()) {
    SDL_RemovePath(listPath(userPath).c_str());
  } else {
    portfile::writeAll(listPath(userPath), text); // (whole or not at all: a full disk keeps the old list)
  }
}

// the folders (their names in the mods folder) tried this session
std::set<std::string>& trials() {
  static std::set<std::string> sTrials;
  return sTrials;
}

// a folder name safe to join to the mods folder: one part, no way out of it
bool plainName(const std::string& name) {
  return !name.empty() && name != "." && name != ".." && name.find('/') == std::string::npos &&
         name.find('\\') == std::string::npos && name.find(':') == std::string::npos;
}

// portModsSetBeforeScan: the mods tried in an earlier session go to mods_old (kept, as Remove keeps them)
void trialsEnd(const char* userPath) {
  static bool sDone;
  if (sDone || userPath == nullptr) {
    return;
  }
  sDone = true;
  const std::vector<Line> lines = readList(userPath);
  if (lines.empty()) {
    return;
  }
  std::vector<Line> keep;
  const std::string mods = std::string(userPath) + "/mods", old = std::string(userPath) + "/mods_old";
  for (const Line& l : lines) {
    if (l.session == session()) {
      keep.push_back(l);
      continue;
    }
    const std::string from = mods + "/" + l.folder;
    if (!plainName(l.folder) || !SDL_GetPathInfo(from.c_str(), nullptr)) {
      continue; // (gone already: removed or moved by the player)
    }
    SDL_CreateDirectory(old.c_str());
    std::string to = old + "/" + l.folder;
    for (int n = 2; SDL_GetPathInfo(to.c_str(), nullptr); n++) {
      const size_t dot = l.folder.rfind('.');
      const bool file = dot != std::string::npos && dot > 0;
      to = old + "/" + (file ? l.folder.substr(0, dot) : l.folder) + " (" + std::to_string(n) + ")" +
           (file ? l.folder.substr(dot) : "");
    }
    const bool moved = SDL_RenamePath(from.c_str(), to.c_str());
    std::printf("[modtry] tried last time: %s %s\n", l.id.c_str(),
                moved ? "moved to mods_old" : (std::string("NOT moved: ") + SDL_GetError()).c_str());
    if (!moved) {
      keep.push_back(l); // (a file of it open: tried again at the next start)
    }
  }
  std::fflush(stdout);
  writeList(userPath, keep);
}

const bool sHooked = [] {
  portModsSetBeforeScan(trialsEnd);
  return true;
}();

struct Pending {
  std::string id, name;
  uint64_t at = 0; // SDL ticks: given up on a while after the installs finished without it
};
std::mutex sLock;
std::vector<std::string> sPicked; // the dialog's choices (its own thread), tried on the UI's
std::vector<Pending> sPending;
std::string sSaid; // English

void picked(void*, const char* const* files, int) {
  if (files == nullptr || files[0] == nullptr) {
    return;
  }
  std::lock_guard lock(sLock);
  sPicked.emplace_back(files[0]);
}

const PortModInfo* modById(const std::string& id) {
  for (int i = 0; i < portModsCount(); i++) {
    if (const PortModInfo* m = portModsGet(i); m != nullptr && id == m->id) {
      return m;
    }
  }
  return nullptr;
}

} // namespace

namespace modtry {

bool available() { return portLabOn("mod_try") != 0; }

void pickFiles() {
  static const SDL_DialogFileFilter kFilters[] = {
#if PORT_RAR
      {"Mods (.ttydmod, .zip, .7z, .rar, .lua)", "ttydmod;zip;7z;rar;lua"},
#else
      {"Mods (.ttydmod, .zip, .7z, .lua)", "ttydmod;zip;7z;lua"},
#endif
      {"All files", "*"},
  };
  portShowOpenFileDialog(picked, nullptr, SDL_GetKeyboardFocus(), kFilters, 2, nullptr, false);
}

bool tryPath(const std::string& path, std::string* why) {
  const auto refuse = [&](const char* text) {
    sSaid = text;
    if (why != nullptr) {
      *why = text;
    }
    std::printf("[modtry] not tried: %s (%s)\n", path.c_str(), text);
    std::fflush(stdout);
    return false;
  };
  const modmgr::Recognised r = modmgr::recognise(path);
  if (!r.ok) {
    return refuse(r.why.empty() ? "That isn't a mod Paper Cut knows." : r.why.c_str());
  }
  switch (r.kind) {
  case modmgr::kRecognisedModFolder: return refuse("A folder of several mods: try them one at a time.");
  case modmgr::kRecognisedTexture: return refuse("One texture isn't a mod: add it to a texture pack.");
  case modmgr::kRecognisedCodes: return refuse("A cheat code list becomes settings: install it instead.");
  case modmgr::kRecognisedCharPack: return refuse("A character pack is read as the game starts: install it instead.");
  default: break;
  }
  if (r.id.empty()) {
    return refuse("That isn't a mod Paper Cut knows.");
  }
  if (modById(r.id) != nullptr) {
    return refuse("It's installed already.");
  }
  {
    std::lock_guard lock(sLock);
    sPending.push_back(Pending{r.id, r.name, SDL_GetTicks()});
  }
  sSaid = "Trying it: it goes when Paper Cut closes. Keep it to install it for good.";
  std::printf("[modtry] try %s (%s)\n", r.name.c_str(), r.id.c_str());
  std::fflush(stdout);
  modmgr::install(path);
  return true;
}

void tick() {
  if (!available()) {
    return;
  }
  const char* user = portSettingsUserPath();
  static bool sTestDone;
  if (!sTestDone) {
    sTestDone = true;
    if (const char* p = SDL_getenv("TTYD_MOD_TRY"); p != nullptr && *p != '\0' && user != nullptr) {
      tryPath(std::string(user) + "/" + p);
    }
  }
  std::vector<std::string> picks;
  {
    std::lock_guard lock(sLock);
    picks.swap(sPicked);
  }
  for (const std::string& p : picks) {
    tryPath(p);
  }
  std::vector<Pending> pending;
  {
    std::lock_guard lock(sLock);
    pending.swap(sPending);
  }
  if (pending.empty() || user == nullptr) {
    return;
  }
  const bool busy = modmgr::progress().busy;
  std::vector<Pending> still;
  for (const Pending& p : pending) {
    const PortModInfo* m = modById(p.id);
    if (m != nullptr && m->folder != nullptr && plainName(m->folder)) {
      std::vector<Line> lines = readList(user);
      lines.push_back(Line{session(), m->folder, p.id});
      writeList(user, lines);
      trials().insert(m->folder);
      std::printf("[modtry] trying %s (%s): goes at the next start\n", p.id.c_str(), m->folder);
    } else if (!busy && SDL_GetTicks() - p.at > 3000) {
      std::printf("[modtry] %s: not installed, so not tried\n", p.id.c_str()); // (its install's line says why)
    } else {
      still.push_back(p);
    }
  }
  std::fflush(stdout);
  std::lock_guard lock(sLock);
  sPending.insert(sPending.end(), still.begin(), still.end());
}

bool trying(const PortModInfo* mod) {
  return mod != nullptr && mod->folder != nullptr && trials().count(mod->folder) != 0;
}

void keep(const PortModInfo* mod) {
  const char* user = portSettingsUserPath();
  if (!trying(mod) || user == nullptr) {
    return;
  }
  trials().erase(mod->folder);
  std::vector<Line> lines = readList(user), left;
  for (const Line& l : lines) {
    if (!(l.session == session() && l.folder == mod->folder)) {
      left.push_back(l);
    }
  }
  writeList(user, left);
  sSaid = "Kept: it's installed for good.";
  std::printf("[modtry] kept %s\n", mod->id);
  std::fflush(stdout);
}

std::string said() { return sSaid; }
void clearSaid() { sSaid.clear(); }

} // namespace modtry
