// The Downloads pickup (port/settings/mod_browse.h), computers only: the player's Downloads folder looked at every
// two seconds while Paper Cut runs and its "Watch the Downloads folder" switch is on. Something new there that the
// installer recognises (modmgr::recognise, the mod installer's own check: read only, nothing copied or unpacked) once it
// has stopped changing (a download finished) is offered: a notice over the game, a banner on the Mods page, rows
// in the Start menu's Mods. Install is modmgr::install: a copy, so the file in Downloads stays where it is; Paper
// Cut never moves or deletes it. Installed or put aside, it isn't offered again (mods_pickup_seen.txt in the user
// folder: its name and time). What was there more than 15 minutes before the start is left alone.
#include "../mod_browse.h"
#include "../launcher_look.h"
#include "../launcher_style.h"
#include "../mod_manager.h"
#include "../mods_try.h"
#include "../settings_ui.h" // gPortLauncherShown
#include "../file_util.h"

#include "port/detach.h"
#include "port/pause_forms.h"
#include "port/practice_tools.h" // portPracticeInGame
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_click.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_internal.h> // (GImGui: a disabled button takes no test click)

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <exception>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <vector>

extern "C" void portSettingsOpenAt(const char* tab); // settings_ui.cpp: the page open on a tab

namespace modbrowse {
void showBrowse(); // mods_browse.cpp: the Mods tab opens on Browse
}

namespace {

constexpr int64_t kOlderIgnored = 15 * 60; // seconds before the start: there already, not offered
constexpr Uint32 kEveryMs = 2000;
// $TTYD_PICKUP_EVERY_MS (tests): Downloads looked at this often. A launcher capture runs on a 60-frames-a-second
// clock, not the wall's, so it can be made before a folder's second steady look at 2 s apart
Uint32 everyMs() {
  static const Uint32 sEvery = [] {
    const char* v = SDL_getenv("TTYD_PICKUP_EVERY_MS");
    const int ms = v != nullptr ? std::atoi(v) : 0;
    return ms >= 50 ? static_cast<Uint32>(ms) : kEveryMs;
  }();
  return sEvery;
}

struct Item {
  modbrowse::Offer offer;
  std::string key; // its name and time, as mods_pickup_seen.txt keeps it
  Uint64 at = 0;   // SDL ticks when it was offered
};

std::mutex sLock;
std::vector<Item> sItems;       // offers, oldest first (sLock)
std::set<std::string> sHandled; // installed or put aside (sLock)
bool sHandledRead = false;      // (sLock)
std::atomic<bool> sWanted{false}, sRunning{false};
std::atomic<int> sOffered{0}; // moves on with each new offer (the notice)

std::string userDir() { return portSettingsUserPath() != nullptr ? portSettingsUserPath() : "."; }
std::string seenPath() { return userDir() + "/mods_pickup_seen.txt"; }

std::string lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
  return s;
}

bool endsWith(const std::string& s, const char* suffix) {
  const std::string l = lower(s);
  const size_t n = std::strlen(suffix);
  return l.size() >= n && l.compare(l.size() - n, n, suffix) == 0;
}

std::string stem(const std::string& name) {
  const size_t dot = name.rfind('.');
  return dot == std::string::npos || dot == 0 ? name : name.substr(0, dot);
}

void readHandled() { // (sLock held)
  if (sHandledRead) {
    return;
  }
  sHandledRead = true;
  size_t size = 0;
  char* data = static_cast<char*>(SDL_LoadFile(seenPath().c_str(), &size));
  if (data == nullptr) {
    return;
  }
  const std::string text(data, size);
  SDL_free(data);
  for (size_t at = 0; at < text.size();) {
    size_t eol = text.find('\n', at);
    eol = eol == std::string::npos ? text.size() : eol;
    if (eol > at) {
      sHandled.insert(text.substr(at, eol - at));
    }
    at = eol + 1;
  }
}

void handled(const std::string& key) { // (sLock held)
  readHandled();
  if (!sHandled.insert(key).second) {
    return;
  }
  std::string text;
  for (const std::string& k : sHandled) {
    text += k + "\n";
  }
  portfile::writeAll(seenPath(), text); // (whole or not at all: a full disk keeps the old list)
}

const char* kindWords(unsigned kind) {
  switch (kind) {
  case modmgr::kRecognisedMod: return "a mod";
  case modmgr::kRecognisedLangPack: return "a language pack";
  case modmgr::kRecognisedModFolder: return "a folder of mods";
  case modmgr::kRecognisedTexturePack: return "a texture pack";
  case modmgr::kRecognisedTexture: return "a texture";
  case modmgr::kRecognisedLua: return "a Lua mod";
  case modmgr::kRecognisedDiscFiles: return "a mod made for Dolphin";
  case modmgr::kRecognisedRiivolution: return "a Riivolution mod";
  case modmgr::kRecognisedCharPack: return "a character pack";
  default: return "a mod";
  }
}

// what a browser leaves while it downloads (and the finished file's name with these after it)
bool partial(const std::string& name) {
  static const char* const kTemp[] = {".crdownload", ".part", ".partial", ".download", ".opdownload", ".tmp", ".!ut"};
  for (const char* t : kTemp) {
    if (endsWith(name, t)) {
      return true;
    }
  }
  return name.empty() || name[0] == '.' || lower(name).rfind("unconfirmed ", 0) == 0;
}

// what the installer could take (recognise says what it is): a folder, a zip, .7z or .rar, a .lua, a texture.
// Never a disc image, a disc patch or a cheat file: Downloads holds too many of those that aren't the player's mods.
bool candidate(const std::string& name, bool dir) {
  if (dir) {
    return true;
  }
  const std::string l = lower(name);
  return endsWith(l, ".zip") || endsWith(l, ".ttydmod") || endsWith(l, ".lua") || endsWith(l, ".7z") ||
         endsWith(l, ".rar") || (l.rfind("tex1_", 0) == 0 && (endsWith(l, ".png") || endsWith(l, ".dds")));
}

struct Watch {
  int64_t size = -1, mtime = 0;
  int stable = 0;
  bool done = false;
};

void scan(const std::string& dir, std::map<std::string, Watch>& seen, int64_t startedAt, bool first) {
  std::vector<std::string> names;
  SDL_EnumerateDirectory(
      dir.c_str(),
      [](void* user, const char*, const char* name) -> SDL_EnumerationResult {
        static_cast<std::vector<std::string>*>(user)->emplace_back(name);
        return SDL_ENUM_CONTINUE;
      },
      &names);
  const std::set<std::string> here(names.begin(), names.end());
  const int64_t nowSec = int64_t(std::time(nullptr));
  for (const std::string& name : names) {
    if (partial(name) || here.count(name + ".part") != 0 || here.count(name + ".crdownload") != 0) {
      continue;
    }
    const std::string path = dir + "/" + name;
    SDL_PathInfo info; // (not a picked path: the Downloads folder's own entry)
    if (!SDL_GetPathInfo(path.c_str(), &info)) {
      continue;
    }
    const bool isDir = info.type == SDL_PATHTYPE_DIRECTORY;
    if (!candidate(name, isDir) || (!isDir && info.type != SDL_PATHTYPE_FILE)) {
      continue;
    }
    const int64_t mtime = int64_t(info.modify_time / SDL_NS_PER_SECOND);
    const int64_t size = isDir ? 0 : int64_t(info.size);
    Watch& w = seen[name];
    if (first && mtime < startedAt - kOlderIgnored) {
      w = {size, mtime, 0, true}; // (there long before: the player's old downloads)
      continue;
    }
    if (w.size != size || w.mtime != mtime) {
      w = {size, mtime, 0, false}; // new, or still changing
      continue;
    }
    if (w.done || ++w.stable < (isDir ? 2 : 1) || nowSec - mtime < 2 || (!isDir && size == 0)) {
      continue;
    }
    w.done = true;
    const std::string key = name + "\t" + std::to_string(mtime);
    {
      std::lock_guard lock(sLock);
      readHandled();
      const bool onOffer = std::any_of(sItems.begin(), sItems.end(), [&](const Item& i) { return i.offer.path == path; });
      if (sHandled.count(key) != 0 || onOffer) {
        continue; // (installed or put aside; or on offer already, its time changed meanwhile)
      }
    }
    Item item;
    item.key = key;
    item.offer.path = path;
    {
      modmgr::Recognised r;
      try {
        r = modmgr::recognise(path); // (a .7z or .rar too: read in place, nothing unpacked)
      } catch (const std::exception& e) {
        // (a damaged or junk download read here on the watcher's thread: never the end of the game; put aside)
        r = modmgr::Recognised{};
        r.ok = false;
        r.why = std::string("couldn't be read: ") + e.what();
      }
      if (!r.ok) {
        std::printf("[pickup] %s: not offered (%s)\n", name.c_str(), r.why.c_str());
        continue;
      }
      const std::string title = modbrowse::openedTitle({stem(name), r.name});
      item.offer.name = !title.empty() ? title : !r.name.empty() ? r.name : stem(name);
      // (an archive holding one mod comes back as a folder of mods: to the player it is a mod)
      item.offer.kind = (endsWith(name, ".7z") || endsWith(name, ".rar")) && r.kind == modmgr::kRecognisedModFolder
                            ? "a mod"
                            : kindWords(r.kind);
      item.offer.fromBrowser = !title.empty();
    }
    std::printf("[pickup] offered %s: %s (%s)%s%s [%lld]\n", name.c_str(), item.offer.name.c_str(),
                item.offer.kind.c_str(), item.offer.fromBrowser ? ", opened with Get" : "",
                item.offer.canInstall ? "" : ", can't be installed as it is", (long long)mtime);
    std::fflush(stdout);
    item.at = SDL_GetTicks();
    std::lock_guard lock(sLock);
    sItems.push_back(std::move(item));
    sOffered++;
  }
  // gone from Downloads (the player moved or deleted it): no longer offered
  std::lock_guard lock(sLock);
  sItems.erase(std::remove_if(sItems.begin(), sItems.end(),
                              [&](const Item& i) { return !SDL_GetPathInfo(i.offer.path.c_str(), nullptr); }),
               sItems.end());
}

void watcher(std::string dir) {
  std::printf("[pickup] watching %s\n", dir.c_str());
  std::fflush(stdout);
  static const int64_t sStartedAt = int64_t(std::time(nullptr)); // (the program's start: once, however often it restarts)
  std::map<std::string, Watch> seen;
  bool first = true;
  while (sWanted) {
    scan(dir, seen, sStartedAt, first);
    first = false;
    for (Uint32 waited = 0; waited < everyMs() && sWanted; waited += 50) {
      SDL_Delay(50);
    }
  }
  std::printf("[pickup] stopped watching\n");
  std::fflush(stdout);
  sRunning = false;
}

const int* watchSetting() {
  static const int* sValue = portSettingsDeclare("mods_watch_downloads", 1, 0, 1);
  return sValue;
}

bool sInLauncher = false;
float sScale = 1.f;

bool button(const char* label, bool primary = false) {
  bool clicked;
  if (sInLauncher) {
    clicked = launcherButton(label, ImVec2(0, 0), sScale, primary ? LauncherButton::Primary : LauncherButton::Normal);
  } else {
    clicked = primary ? launcherRedButton(label) : ImGui::Button(label);
  }
  return clicked || ((GImGui->CurrentItemFlags & ImGuiItemFlags_Disabled) == 0 && portUiClickTake(label));
}

// the in-game notice: a new offer's, for 8 seconds of play (480 game frames: the same in a test's fast frames; the
// Start menu's Mods has its row meanwhile)
std::string sNoticeText;
int sNoticeFrames = 0;

void poster() {
  static int sSeen = 0;
  if (gPortLauncherShown || !modbrowse::available() || !portPracticeInGame()) {
    return; // (an offer made on the title screen or at the file select waits for play: seen, not missed)
  }
  if (sOffered.load() != sSeen) {
    sSeen = sOffered.load();
    std::lock_guard lock(sLock);
    if (!sItems.empty()) {
      const modbrowse::Offer& o = sItems.back().offer;
      const std::string title = portUiGameText(o.canInstall ? "New mod in Downloads" : "Mod in Downloads");
      const std::string name = portUiGameTextMade(o.name.c_str());
      const std::string body = portUiGameFormat(o.canInstall ? "Install %s? It's in the Start menu's Mods."
                                                             : "%s: unpack it, and Paper Cut offers the folder.",
                                                name.c_str());
      sNoticeText = title + "\n" + body;
      sNoticeFrames = 480;
      std::printf("[pickup] notice: %s\n", o.name.c_str());
      std::fflush(stdout);
    }
  }
  if (sNoticeFrames > 0) {
    sNoticeFrames--;
    portUiPostNotice("modpickup", PORT_UI_AT_TOP, PORT_UI_TITLED | PORT_UI_SOUND, sNoticeText.c_str());
  }
}

void overlayFrame(int) {
  modbrowse::pickupTick();
  if (!gPortLauncherShown && modbrowse::available()) {
    modmgr::poll(); // (an install from the Start menu's row: the mods read again without the page open)
  }
}

// the Downloads folder, looked up once (Windows asks the shell)
const std::string& downloads() {
  static const std::string sDir = modbrowse_os::downloadsDir();
  return sDir;
}

int computer() { return downloads().empty() ? 0 : 1; }

struct Register {
  Register() {
    portSettingsDeclare("mods_watch_downloads", 1, 0, 1);
    portSettingsAddToggle("Mods", "Watch the Downloads folder",
                          "While Paper Cut runs, a mod, texture pack or language pack that arrives in your Downloads "
                          "folder is offered for installing (a copy: the file stays where it is). Nothing is "
                          "downloaded by Paper Cut.",
                          0, "mods_watch_downloads", "mods downloads folder watch install pickup browse gamebanana");
    portSettingsSetShown("mods_watch_downloads", computer);
    portSettingsAddOverlay(overlayFrame, nullptr);
    portUiAddPoster(poster);
  }
} sRegister;

} // namespace

namespace modbrowse {

std::vector<Offer> offers() {
  std::lock_guard lock(sLock);
  std::vector<Offer> out;
  for (const Item& i : sItems) {
    out.push_back(i.offer);
  }
  return out;
}

void installOffer(const std::string& path) {
  std::lock_guard lock(sLock);
  for (auto it = sItems.begin(); it != sItems.end(); ++it) {
    if (it->offer.path == path) {
      if (it->offer.canInstall) {
        std::printf("[pickup] install %s\n", it->offer.name.c_str());
        std::fflush(stdout);
        modmgr::install(path); // (a copy: the one in Downloads stays)
      }
      handled(it->key);
      sItems.erase(it);
      return;
    }
  }
}

void dismissOffer(const std::string& path) {
  std::lock_guard lock(sLock);
  for (auto it = sItems.begin(); it != sItems.end(); ++it) {
    if (it->offer.path == path) {
      std::printf("[pickup] not now: %s\n", it->offer.name.c_str());
      std::fflush(stdout);
      handled(it->key);
      sItems.erase(it);
      return;
    }
  }
}

void pickupTick() {
  const bool want = available() && *watchSetting() != 0 && !downloads().empty();
  sWanted = want;
  if (want && !sRunning.exchange(true)) {
    portDetach(watcher, downloads());
  }
  if (!want) {
    std::lock_guard lock(sLock);
    sItems.clear();
  }
}

void pickupBanner(bool inLauncher, float scale) {
  sInLauncher = inLauncher;
  sScale = scale;
  const std::vector<Offer> list = offers();
  int n = 0;
  for (const Offer& o : list) {
    if (n == 3) {
      break;
    }
    ImGui::PushID(n);
    char text[600];
    std::snprintf(text, sizeof(text), portTr("In your Downloads: %s (%s)."), o.name.c_str(), portTr(o.kind.c_str()));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.18f, 0.40f, 0.70f, 1.0f));
    ImGui::TextWrapped("%s", text);
    ImGui::PopStyleColor();
    if (o.fromBrowser) {
      ImGui::SameLine();
      ImGui::TextDisabled("%s", portTr("(you opened its page with Get)"));
    }
    if (o.canInstall) {
      std::snprintf(text, sizeof(text), "%s##pickup%d", portTrf("Install %s?", o.name.c_str()), n);
      if (button(text, true)) {
        installOffer(o.path);
        ImGui::PopID();
        n++;
        continue; // (gone: its Not now isn't drawn, so no other press lands on it this frame)
      }
      ImGui::SameLine();
      if (modtry::available()) {
        // (mods_try.h: installed for this session only; then put aside, as Install puts it)
        std::snprintf(text, sizeof(text), "%s##pickuptry%d", portTr("Try it"), n);
        if (button(text)) {
          if (modtry::tryPath(o.path)) {
            dismissOffer(o.path);
          }
          ImGui::PopID();
          n++;
          continue;
        }
        ImGui::SameLine();
      }
    } else {
      ImGui::TextWrapped("%s", portTr("Paper Cut can't open a .rar file: unpack it in Downloads, and the folder is "
                                      "offered."));
    }
    std::snprintf(text, sizeof(text), "%s##pickupno%d", portTr("Not now"), n);
    if (button(text)) {
      dismissOffer(o.path);
      ImGui::PopID();
      n++;
      continue;
    }
    ImGui::PopID();
    n++;
  }
  if (std::any_of(list.begin(), list.end(), [](const Offer& o) { return o.canInstall; })) {
    ImGui::TextDisabled("%s", portTr("Install copies it: the file in Downloads stays where it is."));
  }
  if (n > 0) {
    ImGui::Separator();
  }
}

int formRows(PortPauseRow* out, int max, int base) {
  int n = 0;
  if (!available()) {
    return 0;
  }
  const std::vector<Offer> list = offers();
  for (int i = 0; i < int(list.size()) && i < 3 && n < max - 1; i++) {
    const Offer& o = list[size_t(i)];
    PortPauseRow r = portPauseRow(nullptr,
                                  o.canInstall ? "In your Downloads folder: {A} installs a copy of it; the file stays where "
                                                 "it is."
                                               : "Paper Cut can't open a .rar file: unpack it in Downloads, and the folder "
                                                 "is offered.",
                                  nullptr, base + i, o.canInstall ? 0 : PORT_PAUSE_ROW_DIM);
    const std::string name = portUiGameTextMade(o.name.c_str());
    SDL_strlcpy(r.text, portUiGameFormat(o.canInstall ? "Install %s" : "%s (unpack it first)", name.c_str()),
                sizeof(r.text));
    out[n++] = r;
  }
  if (n < max) {
    out[n++] = portPauseRow("Browse mods...",
                            "Paper Cut's full page on Mods > Browse: mods for this game on GameBanana, listed. Get opens "
                            "a mod's page in your web browser; you download it there yourself.",
                            nullptr, base + 50);
  }
  return n;
}

const char* formAct(int id, int dir, int base, bool* isOurs) {
  *isOurs = id >= base && id <= base + 50;
  if (!*isOurs || dir != 0) {
    return nullptr;
  }
  if (id == base + 50) {
    showBrowse();
    portSettingsOpenAt("Mods");
    return nullptr;
  }
  const std::vector<Offer> list = offers();
  const int i = id - base;
  if (i < 0 || i >= int(list.size())) {
    return nullptr;
  }
  if (!list[size_t(i)].canInstall) {
    return "Paper Cut can't open a .rar file: unpack it in Downloads, and the folder is offered.";
  }
  installOffer(list[size_t(i)].path);
  return "Installing a copy: the Mod manager shows it once it's in.";
}

} // namespace modbrowse
