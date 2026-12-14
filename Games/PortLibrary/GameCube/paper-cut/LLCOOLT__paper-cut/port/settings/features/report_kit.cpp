// Make a report file (port/settings/settings_ui.h): one press that leaves one zip a tester can hand over (Discord,
// GitHub, a message), in the user folder's reports/, named papercut-report-<date>-<time>.zip:
//
//   report.txt     the version and build, the platform, system, device, graphics card and API, the disc's region and
//                  ID, the linked games (names and regions only), the mods and texture packs (names), what is in it
//   settings.txt   settings.txt as it is (every value: numbers, and the frame rate)
//   library.txt, last_disc.txt, settings_changes.txt, texture_packs.txt, mods.txt: the plain config files the game
//                  reads, when there
//   bindings/      the binding profiles and defaults (<user>/bindings/*.txt, *.ini) and Aurora's controller maps
//                  (<user>/*.controller)
//   last_crash.txt the last crash's report, when there is one
//   log.txt        the last 2000 log lines (this run's; RecompLauncher's log file's tail too when it writes one)
//
// Never a save, a save state, a snapshot or a disc: only the files named above go in. Every text is scrubbed first
// (portReportScrub: the user folder and home folder become <user folder> and <home>, the account's name <user>, online
// names, room codes' secret halves and IP addresses taken out). Then its folder opens in the file manager (a phone or
// tablet: the system's sheet to send or keep it, portfile::exportFile, as the saves' export), a one-paragraph summary
// goes on the clipboard, and a plain line says where it went. Nothing is sent anywhere; it runs only when pressed,
// only reads, and a failure is a line under the button.
//
// It is drawn first in Report a problem's section (report_problem.cpp), so it is everywhere that is: the launcher's
// About, Settings > General > Updates and help, the recovery screen after a crash, and the soft-crash window.
//
// The developer tools (dev_view.cpp) get "Load a report's settings...": a report's zip, or the settings.txt of one
// unpacked, picked; this player's settings.txt is copied to reports/settings-backup-<date>-<time>.txt first, then,
// once confirmed, the report's settings are put in place (each key set, the ones it leaves out at their defaults) and
// saved.
//
// Tests: $TTYD_REPORT_KIT_TEST=1 names the files papercut-report-test.zip and settings-backup-test.txt;
// $TTYD_REPORT_KIT_FOCUS=<frames> puts the keyboard and controller focus on the button after it was drawn that many
// times (so a script's Enter or A presses it). "[reportkit] ..." lines say what happened.
#include "port/build_id.h"
#include "port/eu_text.h"
#include "port/mods.h"
#include "port/offscreen.h"
#include "port/pm64.h"
#include "port/remake_music.h"
#include "port/settings.h"
#include "port/soft_crash.h"
#include "port/spm.h"
#include "port/sticker_star.h"
#include "port/tr.h"
#include "port/ui_click.h"
#include "port/versions.h"

#include "../file_export.h"
#include "../file_util.h"
#include "../settings_ui.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <zlib.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <exception>
#include <map>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
#define KIT_PHONE 1 // (no file manager for a folder: the system's sheet to send or keep the zip)
#endif

extern "C" const char* portLauncherLogPath(void); // portable_aurora.c: RecompLauncher's log file of this run, "" none

namespace {

constexpr size_t kLogLines = 2000;

bool testNames() {
  return SDL_getenv("TTYD_REPORT_KIT_TEST") != nullptr;
}

std::string userDir() {
  const char* user = portSettingsUserPath();
  return std::string(user != nullptr && user[0] != '\0' ? user : ".");
}

std::string reportsDir() {
  return userDir() + "/reports";
}

std::string stamp(const char* format) {
  char text[64];
  const std::time_t now = std::time(nullptr);
  const std::tm* t = std::localtime(&now);
  if (t == nullptr || std::strftime(text, sizeof(text), format, t) == 0) {
    return "now";
  }
  return text;
}

// the text's last n lines
std::string lastLines(const std::string& text, size_t n) {
  size_t at = text.size();
  if (at > 0 && text[at - 1] == '\n') {
    at--;
  }
  for (size_t k = 0; k < n; k++) {
    const size_t nl = at == 0 ? std::string::npos : text.rfind('\n', at - 1);
    if (nl == std::string::npos) {
      return text;
    }
    at = nl;
  }
  return text.substr(at + 1);
}

// a folder's own entries (not its subfolders'), by name; SDL_EnumerateDirectory reads one level
std::vector<std::string> entries(const std::string& dir) {
  std::vector<std::string> names;
  SDL_EnumerateDirectory(
      dir.c_str(),
      [](void* user, const char*, const char* name) -> SDL_EnumerationResult {
        static_cast<std::vector<std::string>*>(user)->push_back(name);
        return SDL_ENUM_CONTINUE;
      },
      &names);
  std::sort(names.begin(), names.end());
  return names;
}

bool endsWith(const std::string& s, const char* tail) {
  const size_t n = std::strlen(tail);
  return s.size() >= n && s.compare(s.size() - n, n, tail) == 0;
}

const char* platformName() {
  return SDL_GetPlatform();
}

const char* discName() {
  const char* id = PORT_GAME_ID;
  return std::strcmp(id, "G8MJ01") == 0 ? "Japan" : std::strcmp(id, "G8MP01") == 0 ? "Europe" : "US";
}

// a line's value from "Name: value" lines
std::string lineOf(const std::string& text, const char* name) {
  const size_t at = text.find(std::string(name) + ": ");
  if (at == std::string::npos) {
    return {};
  }
  const size_t from = at + std::strlen(name) + 2;
  return text.substr(from, text.find('\n', from) - from);
}

std::string linkedText() {
  std::string out;
  const int pm64 = portPm64Linked();
  out += std::string("  Paper Mario 64: ") + (pm64 != PM64_NONE ? portPm64VersionName(pm64) : "not linked") + "\n";
  if (portSpmLinked()) {
    const char* region = portSpmRegion();
    out += std::string("  Super Paper Mario: ") + (region != nullptr && region[0] != '\0' ? region : "linked") + " (" +
           (portSpmGameId() != nullptr ? portSpmGameId() : "?") + ")\n";
  } else {
    out += "  Super Paper Mario: not linked\n";
  }
  if (portSsLinked()) {
    const char* region = portSsRegion();
    out += std::string("  Sticker Star: ") + (region != nullptr && region[0] != '\0' ? region : "linked") + "\n";
  } else {
    out += "  Sticker Star: not linked\n";
  }
  const char* remake = portRemakeMusicFolder();
  out += std::string("  The Switch remake: ") + (remake != nullptr && remake[0] != '\0' ? "linked" : "not linked") +
         "\n";
  if (std::strcmp(PORT_GAME_ID, "G8ME01") == 0) {
    out += std::string("  The European disc (text fixes): ") + (portEuTextLinked() ? "there" : "not there") + "\n";
  }
  return out;
}

std::string modsText(int* onCount) {
  std::string out;
  int on = 0;
  const int count = portModsCount();
  for (int i = 0; i < count; i++) {
    const PortModInfo* m = portModsGet(i);
    if (m == nullptr) {
      continue;
    }
    const char* name = m->name != nullptr && m->name[0] != '\0' ? m->name : m->id != nullptr ? m->id : "?";
    out += std::string("  ") + name + (m->version != nullptr && m->version[0] != '\0' ? std::string(" ") + m->version : "") +
           (m->enabled ? "" : " (off)") + (m->error != nullptr ? " (can't be used)" : "") + "\n";
    on += m->enabled ? 1 : 0;
  }
  if (count == 0) {
    out += "  none\n";
  }
  // the texture packs: each folder or zip in the textures folder (names), the ones turned off said so
  const std::string off = portfile::readFile(userDir() + "/texture_packs.txt");
  std::string packs;
  for (const std::string& name : entries(userDir() + "/textures")) {
    if (name.empty() || name[0] == '.') {
      continue;
    }
    const bool isOff = off.find("off " + name + "\n") != std::string::npos ||
                       off.find("off " + name + "\r\n") != std::string::npos;
    packs += "  " + name + (isOff ? " (off)" : "") + "\n";
  }
  out += "Texture packs:\n" + (packs.empty() ? std::string("  none\n") : packs);
  if (onCount != nullptr) {
    *onCount = on;
  }
  return out;
}

struct Kit {
  std::vector<std::pair<std::string, std::string>> files; // name in the zip, contents
  std::string summary;                                    // the clipboard's paragraph
};

Kit gather(const std::string& zipName) {
  Kit kit;
  const auto addText = [&kit](const std::string& name, const std::string& raw) {
    if (!raw.empty()) {
      kit.files.emplace_back(name, portReportScrub(raw));
    }
  };
  const std::string user = userDir();
  // the config files the game reads, as they are (scrubbed)
  addText("settings.txt", portfile::readFile(user + "/settings.txt"));
  addText("library.txt", portfile::readFile(user + "/library.txt"));
  addText("last_disc.txt", portfile::readFile(user + "/last_disc.txt"));
  addText("settings_changes.txt", portfile::readFile(user + "/settings_changes.txt"));
  addText("texture_packs.txt", portfile::readFile(user + "/texture_packs.txt"));
  {
    const char* mods = portModsDir();
    addText("mods.txt", portfile::readFile((mods != nullptr && mods[0] != '\0' ? std::string(mods) : user + "/mods") +
                                           "/mods.txt"));
  }
  // the bindings: the profiles and their defaults, and Aurora's controller maps (binary: as they are)
  for (const std::string& name : entries(user + "/bindings")) {
    if (endsWith(name, ".txt") || endsWith(name, ".ini")) {
      addText("bindings/" + name, portfile::readFile(user + "/bindings/" + name));
    }
  }
  for (const std::string& name : entries(user)) {
    if (endsWith(name, ".controller")) {
      const std::string data = portfile::readFile(user + "/" + name);
      if (!data.empty() && data.size() < 256 * 1024) {
        kit.files.emplace_back("bindings/" + name, data);
      }
    }
  }
  addText("last_crash.txt", portCrashReportText()); // (already scrubbed; again is harmless)
  {
    std::string log(kLogLines * 242, '\0');
    log.resize(portCrashLogKeep(log.data(), log.size()));
    const char* file = portLauncherLogPath();
    if (file != nullptr && file[0] != '\0') {
      const std::string launcherLog = portfile::readFile(file);
      if (!launcherLog.empty()) {
        log = "--- this run's log file (RecompLauncher's), its last lines ---\n" + lastLines(launcherLog, kLogLines) +
              "\n--- the game's own log lines ---\n" + log;
      }
    }
    addText("log.txt", lastLines(log, kLogLines + 4));
  }
  // report.txt: what this is, then the system, the disc, the links and the mods
  const PortVersionInfo* self = portVersionSelf();
  const std::string system = portReportSystemText();
  int modsOn = 0;
  const std::string linked = linkedText(), mods = modsText(&modsOn);
  std::string report = "Paper Cut report file (" + zipName + ")\nMade: " + stamp("%Y-%m-%d %H:%M:%S") +
                       "\nVersion: " PORT_VERSION "\nBuild: " + portBuildVersion() + "\nThis build: " +
                       (self != nullptr ? std::string(self->name) + " (" + self->version + ")" : std::string("?")) +
                       "\nDisc: " + discName() + " (" PORT_GAME_ID ")\n\n" + system + "\nLinked games:\n" + linked +
                       "\nMods:\n" + mods + "\nIn this report:";
  for (const auto& f : kit.files) {
    report += " " + f.first;
  }
  report += "\nNo saves, save states or discs are in it; names and folder paths are taken out.\n";
  kit.files.insert(kit.files.begin(), std::make_pair(std::string("report.txt"), portReportScrub(report)));
  // the clipboard's paragraph
  std::string sys = lineOf(system, "System"), gpu = lineOf(system, "Graphics"), api = lineOf(system, "Graphics API");
  std::string links;
  for (size_t at = 0; at < linked.size();) {
    const size_t end = linked.find('\n', at);
    const std::string line = linked.substr(at, end - at);
    at = end == std::string::npos ? linked.size() : end + 1;
    if (line.find("not linked") == std::string::npos && line.find("not there") == std::string::npos) {
      const size_t from = line.find_first_not_of(' ');
      links += (links.empty() ? "" : ", ") + (from == std::string::npos ? line : line.substr(from));
    }
  }
  char summary[1024];
  std::snprintf(summary, sizeof(summary),
                "Paper Cut %s (build %s) on %s (%s), %s, %s; disc %s (%s); linked games: %s; mods on: %d. Report file: "
                "%s.",
                PORT_VERSION, portBuildVersion(), sys.empty() ? "?" : sys.c_str(), platformName(),
                gpu.empty() ? "?" : gpu.c_str(), api.empty() ? "?" : api.c_str(), discName(), PORT_GAME_ID,
                links.empty() ? "none" : links.c_str(), modsOn, zipName.c_str());
  kit.summary = portReportScrub(summary);
  return kit;
}

// --- the button ---

struct State {
  std::mutex lock;      // (a phone's sheet answers on another thread)
  std::string message;  // what happened, under the button
  std::string where;    // the place it was pressed in (the message shows there)
  std::string zipPath;  // the last one made
  std::string zipName;
  int frames = 0;
  int focusAt = -1;
  bool scrollTo = false; // (just made: the notice brought into view, under a long page's fold)
};
State sKit;

void setMessage(const std::string& text) {
  std::lock_guard<std::mutex> lock(sKit.lock);
  sKit.message = text;
}

void make(const char* where) {
  State& s = sKit;
  s.where = where;
  const std::string name =
      testNames() ? std::string("papercut-report-test.zip") : "papercut-report-" + stamp("%Y%m%d-%H%M%S") + ".zip";
  const std::string dir = reportsDir();
  SDL_CreateDirectory(dir.c_str());
  Kit kit;
  std::string data;
  try {
    kit = gather(name);
    data = portZipStored(kit.files);
  } catch (const std::exception& e) {
    char text[512];
    std::snprintf(text, sizeof(text), portTr("The report file couldn't be made: %s"), e.what());
    setMessage(text);
    std::printf("[reportkit] not made: %s\n", e.what());
    std::fflush(stdout);
    return;
  }
  const std::string path = dir + "/" + name;
  if (data.empty() || !portfile::writeAll(path, data.data(), data.size())) {
    char text[512];
    std::snprintf(text, sizeof(text), portTr("The report file couldn't be made: %s"), SDL_GetError());
    setMessage(text);
    std::printf("[reportkit] not made: %s\n", SDL_GetError());
    std::fflush(stdout);
    return;
  }
  s.zipPath = path;
  s.zipName = name;
  s.scrollTo = true;
  std::printf("[reportkit] made reports/%s (%s): %d files, %zu bytes:", name.c_str(), where, int(kit.files.size()),
              data.size());
  for (const auto& f : kit.files) {
    std::printf(" %s", f.first.c_str());
  }
  std::printf("\n");
  std::fflush(stdout);
  char text[600];
#if defined(KIT_PHONE)
  std::snprintf(text, sizeof(text), portTr("Made %s in the reports folder. Pick where to send or keep it."),
                name.c_str());
#else
  std::snprintf(text, sizeof(text), portTr("Made %s in the reports folder. Send it to whoever is helping you."),
                name.c_str());
#endif
  std::string said = text;
  // the summary on the clipboard (not in a test with no window: the tester's own clipboard is left alone)
  if (portOffscreen()) {
    std::printf("[reportkit] clipboard: not set (offscreen): %s\n", kit.summary.c_str());
  } else if (SDL_SetClipboardText(kit.summary.c_str())) {
    said += std::string(" ") + portTr("A short summary is on your clipboard too.");
    std::printf("[reportkit] clipboard: the summary copied\n");
  } else {
    std::printf("[reportkit] clipboard: not set (%s)\n", SDL_GetError());
  }
  std::fflush(stdout);
#if defined(KIT_PHONE)
  // the system's sheet: Files, Drive, a chat app...
  static const SDL_DialogFileFilter kZip[] = {{"Zip", "zip"}};
  portfile::exportFile(
      [](void*, const char* const* files, int) {
        if (files == nullptr) {
          setMessage(portTr("The zip couldn't be saved there."));
        } else if (files[0] != nullptr) {
          setMessage(portTr("Saved a copy of the zip."));
        }
      },
      nullptr, kZip, 1, name.c_str(), std::vector<uint8_t>(data.begin(), data.end()));
  std::printf("[reportkit] the share sheet asked\n");
#else
  // (not opened: the "It is here" line under the notice says where to go by hand)
  if (portOpenFolder(dir.c_str())) {
    std::printf("[reportkit] folder opened\n");
  } else {
    std::printf("[reportkit] folder not opened: %s\n", SDL_GetError());
  }
#endif
  std::fflush(stdout);
  setMessage(said);
}

} // namespace

void portReportKitSection(const char* where) {
  State& s = sKit;
  if (s.focusAt < 0) {
    const char* focus = SDL_getenv("TTYD_REPORT_KIT_FOCUS");
    s.focusAt = focus != nullptr ? std::max(1, std::atoi(focus)) : 0;
  }
  ImGui::PushID("report_kit");
  ImGui::PushID(where);
  if (s.focusAt > 0 && ++s.frames == s.focusAt) {
    ImGui::SetKeyboardFocusHere(); // (tests: a script's Enter or A then presses it)
    ImGui::SetNavCursorVisible(true); // (shown, as D-pad steps leave it: else the first press only shows it)
    std::printf("[reportkit] focus on the button (%s)\n", where);
    std::fflush(stdout);
  }
  const bool press = portui::button(portTrLabel("Make a report file##report_kit"));
  portLauncherTestItemHere("report_kit"); // (a test's click: or tap: in the launcher)
  portui::notePlaceHere("Make a report file"); // (and on the settings page)
  if (press) {
    std::printf("[reportkit] pressed (%s)\n", where);
    std::fflush(stdout);
    make(where);
  }
  std::string message;
  {
    std::lock_guard<std::mutex> lock(s.lock);
    message = s.where == where ? s.message : std::string();
  }
  if (message.empty()) {
    portui::hint("One zip of your settings, system and last log, for whoever is helping you. No saves; your name "
                 "is taken out of folder paths.");
  } else {
    ImGui::TextWrapped("%s", message.c_str());
    if (!s.zipPath.empty()) {
      char text[1400];
      std::snprintf(text, sizeof(text), portTr("It is here: %s"), s.zipPath.c_str());
      portui::hintText(text);
    }
    if (s.scrollTo) {
      s.scrollTo = false;
      ImGui::SetScrollHereY(1.0f);
    }
  }
  ImGui::PopID();
  ImGui::PopID();
  ImGui::Spacing();
}

// --- Load a report's settings (the developer tools) ---

namespace {

uint16_t le16(const uint8_t* p) {
  return uint16_t(p[0] | (p[1] << 8));
}
uint32_t le32(const uint8_t* p) {
  return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

// one file from a zip in memory (stored or deflated), by its name or a name ending in "/<name>"; false when not there
bool zipFile(const std::vector<uint8_t>& zip, const char* want, std::string& out) {
  if (zip.size() < 22) {
    return false;
  }
  size_t eocd = std::string::npos;
  for (size_t i = zip.size() - 22 + 1; i-- > 0 && zip.size() - i <= 22 + 65535;) {
    if (le32(&zip[i]) == 0x06054B50) {
      eocd = i;
      break;
    }
  }
  if (eocd == std::string::npos) {
    return false;
  }
  const uint32_t count = le16(&zip[eocd + 10]), cdOffset = le32(&zip[eocd + 16]);
  size_t at = cdOffset;
  const std::string tail = std::string("/") + want;
  for (uint32_t k = 0; k < count; k++) {
    if (at + 46 > zip.size() || le32(&zip[at]) != 0x02014B50) {
      return false;
    }
    const uint8_t* h = &zip[at];
    const uint16_t method = le16(h + 10), nameLen = le16(h + 28);
    const uint32_t compressed = le32(h + 20), size = le32(h + 24), local = le32(h + 42);
    if (at + 46 + nameLen > zip.size()) {
      return false;
    }
    const std::string name(reinterpret_cast<const char*>(h + 46), nameLen);
    at += 46 + nameLen + le16(h + 30) + le16(h + 32);
    if (name != want && !endsWith(name, tail.c_str())) {
      continue;
    }
    if (size_t(local) + 30 > zip.size() || le32(&zip[local]) != 0x04034B50 || size > 64u * 1024 * 1024) {
      return false;
    }
    const size_t data = size_t(local) + 30 + le16(&zip[local + 26]) + le16(&zip[local + 28]);
    if (data + compressed > zip.size()) {
      return false;
    }
    if (method == 0) {
      out.assign(reinterpret_cast<const char*>(&zip[data]), compressed);
      return true;
    }
    if (method != 8) {
      return false;
    }
    out.assign(size, '\0');
    if (size == 0) {
      return true;
    }
    z_stream z{};
    if (inflateInit2(&z, -MAX_WBITS) != Z_OK) {
      return false;
    }
    z.next_in = const_cast<Bytef*>(&zip[data]);
    z.avail_in = uInt(compressed);
    z.next_out = reinterpret_cast<Bytef*>(out.data());
    z.avail_out = uInt(out.size());
    const int result = inflate(&z, Z_FINISH);
    inflateEnd(&z);
    return result == Z_STREAM_END && z.total_out == size;
  }
  return false;
}

// key=value lines
std::map<std::string, std::string> keyValues(const std::string& text) {
  std::map<std::string, std::string> out;
  size_t at = 0;
  if (text.compare(0, 3, "\xEF\xBB\xBF") == 0) {
    at = 3;
  }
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
    if (eq != std::string::npos && eq > 0 && eq + 1 < line.size()) {
      out[line.substr(0, eq)] = line.substr(eq + 1);
    }
  }
  return out;
}

// a picked path's settings.txt: a report's zip, a settings.txt, or a folder with one (or with report zips: the newest)
bool readReportSettings(const std::string& picked, std::string& text, std::string& shown) {
  SDL_PathInfo info;
  if (SDL_GetPathInfo(picked.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY) {
    text = portfile::readFile(picked + "/settings.txt");
    if (!text.empty()) {
      shown = picked.substr(picked.find_last_of("/\\") + 1);
      return true;
    }
    std::string newest;
    for (const std::string& name : entries(picked)) {
      if (name.rfind("papercut-report-", 0) == 0 && endsWith(name, ".zip")) {
        newest = name; // (by name: their date and time sort)
      }
    }
    return !newest.empty() && readReportSettings(picked + "/" + newest, text, shown);
  }
  const std::vector<uint8_t> bytes = portfile::readAll(picked);
  shown = picked.substr(picked.find_last_of("/\\") + 1);
  if (bytes.size() >= 4 && le32(bytes.data()) == 0x04034B50) {
    return zipFile(bytes, "settings.txt", text) && !text.empty();
  }
  text.assign(bytes.begin(), bytes.end());
  return text.find('=') != std::string::npos;
}

struct Load {
  std::mutex lock;
  std::string picked;  // from the picker's thread
  bool pending = false;
  std::string text;    // the report's settings.txt, waiting for the confirm
  std::string shown;   // its name
  std::string message;
};
Load sLoad;

void loadPicked(const std::string& path) {
  Load& l = sLoad;
  l.text.clear();
  if (!readReportSettings(path, l.text, l.shown)) {
    l.text.clear();
    l.message = portTr("That isn't a report file: it has no settings.txt.");
    std::printf("[reportkit] load: no settings in %s\n", path.c_str());
  } else {
    l.message.clear();
    std::printf("[reportkit] load: %s read, %d settings, waiting for the confirm\n", l.shown.c_str(),
                int(keyValues(l.text).size()));
  }
  std::fflush(stdout);
}

void loadNow() {
  Load& l = sLoad;
  const std::map<std::string, std::string> wanted = keyValues(l.text);
  // theirs backed up first: nothing changes if that can't be written
  portSettingsSave();
  const std::string user = userDir();
  const std::string current = portfile::readFile(user + "/settings.txt");
  const std::string dir = reportsDir();
  SDL_CreateDirectory(dir.c_str());
  const std::string backupName =
      testNames() ? std::string("settings-backup-test.txt") : "settings-backup-" + stamp("%Y%m%d-%H%M%S") + ".txt";
  if (current.empty() || !portfile::writeAll(dir + "/" + backupName, current.data(), current.size())) {
    l.message = portTr("Your settings couldn't be backed up, so nothing was changed.");
    std::printf("[reportkit] load: backup failed (%s): nothing changed\n", SDL_GetError());
    std::fflush(stdout);
    l.text.clear();
    return;
  }
  // the ones settings.txt has now and the report leaves out: at their defaults (it leaves out what it didn't change)
  int changed = 0;
  for (const auto& [key, value] : keyValues(current)) {
    int def = 0;
    if (wanted.find(key) == wanted.end() && portSettingsDefault(key.c_str(), &def) && std::to_string(def) != value) {
      portSettingsSetKey(key.c_str(), std::to_string(def).c_str());
      changed++;
    }
  }
  for (const auto& [key, value] : wanted) {
    if (value.find_first_not_of("-0123456789") != std::string::npos && key != "framerate") {
      continue; // (every setting is a number but the frame rate's)
    }
    portSettingsSetKey(key.c_str(), value.c_str());
    changed++;
  }
  portSettingsSave(); // (and applied)
  char text[700];
  std::snprintf(text, sizeof(text),
                portTr("Put in place %d settings from %s. Yours are backed up as reports/%s. Some take effect at the "
                       "next start."),
                int(wanted.size()), l.shown.c_str(), backupName.c_str());
  l.message = text;
  std::printf("[reportkit] load: %s: %d settings put in place (%d set), backup reports/%s\n", l.shown.c_str(),
              int(wanted.size()), changed, backupName.c_str());
  std::fflush(stdout);
  l.text.clear();
}

} // namespace

void portReportKitLoadSection() {
  Load& l = sLoad;
  {
    std::string picked;
    {
      std::lock_guard<std::mutex> lock(l.lock);
      if (l.pending) {
        picked = l.picked;
        l.pending = false;
      }
    }
    if (!picked.empty()) {
      loadPicked(picked);
    }
  }
  ImGui::PushID("report_load");
  if (portui::button(portTrLabel("Load a report's settings...##report_load"))) {
    if (portUiClickValue()[0] != '\0') { // (a test's click: the file its picker would have given)
      loadPicked(portUiClickValue());
    } else {
      static const SDL_DialogFileFilter kFilters[] = {{"Report file", "zip;txt"}};
      portShowOpenFileDialog(
          [](void*, const char* const* files, int) {
            if (files != nullptr && files[0] != nullptr) {
              std::lock_guard<std::mutex> lock(sLoad.lock);
              sLoad.picked = files[0];
              sLoad.pending = true;
            }
          },
          nullptr, SDL_GetKeyboardFocus(), kFilters, 1, nullptr, false);
    }
  }
  if (l.text.empty()) {
    portui::hint("A tester's report file's settings in place of yours, to see what they see. Yours are backed up in "
                 "the reports folder first.");
  } else {
    char text[600];
    std::snprintf(text, sizeof(text), portTr("Put the settings from %s in place of yours? Yours are backed up first."),
                  l.shown.c_str());
    ImGui::TextWrapped("%s", text);
    if (portui::button(portTrLabel("Put them in##report_load_yes"))) {
      loadNow();
    }
    portui::sameLineOrButton(portTrLabel("Cancel##report_load_no"));
    if (portui::button(portTrLabel("Cancel##report_load_no"))) {
      l.text.clear();
      std::printf("[reportkit] load: cancelled\n");
      std::fflush(stdout);
    }
  }
  if (!l.message.empty()) {
    ImGui::TextWrapped("%s", l.message.c_str());
  }
  ImGui::PopID();
}
