// Phones and tablets, since 0.7.0 one app for every release (the universal APK and IPA): two sections on the
// Saves tab, for the player's data around that change.
//
// - "Backups of everything": the whole-folder backups (saves, settings, the library and the rest of Paper Cut's
//   folder, never a disc image) the app makes before its first start as the universal app, before each move from
//   an old app and before each restore. Restore puts one back at the next start (Android starts again for it;
//   iOS when the player opens the app again), after a backup of the folder as it is then, so it can be undone.
//   From the launcher only (a running game would write its files under it).
// - "Move from an older Paper Cut": the old one-version apps' data brought in. Android: Paper Cut (JP) or (EU)
//   updated to its bridge hands its files over (TtydActivity.moveStart, MoveImportActivity.java); iOS: the
//   bridge app's move file picked in the Files app (app_data_core.cpp checks it and brings it in at the next start).
// Elsewhere (desktops) nothing: the desktop package has carried every release since 0.1.0.
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"
#include <imgui.h>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#ifdef __APPLE__
#include <TargetConditionals.h>
#endif
#ifdef __ANDROID__
#include "port/android_pc.h"
#define APP_MOVE 1
#elif defined(__APPLE__) && TARGET_OS_IPHONE
#include "port/ios_pc.h"
#include "port/app_data_core.h"
#include "port/offscreen.h"
#include "port/restart.h"
#include <aurora/aurora.h>
#include <SDL3/SDL.h>
#include <mutex>
#define APP_MOVE 1
#endif

#if defined(APP_MOVE) && !defined(__ANDROID__)
// iOS: the folders (app_data_core.h). The Saves folder is the user folder; the backups sit beside it in Documents,
// so the Files app shows them too; the journal, requests and staging are hidden folders there.
static appdata::Places iosPlaces() {
  appdata::Places p;
  const char* docs = portIosDocumentsDir();
  const std::string d = docs != nullptr ? docs : ".";
  p.user = portIosSavesDir() != nullptr ? portIosSavesDir() : d + "/Saves";
  p.backups = d + "/Backups";
  p.work = d + "/.papercut-move";
  p.staging = d + "/.papercut-move-staging";
  p.region = portIosRegionFile(); // (a move from JP plays JP at the next start, as on Android)
  return p;
}

static std::string sStartNotice; // what the start's step did, for the section (once)
static bool sDiscsLeft;          // this start's move left the old app's discs behind (they can't be read here)

extern "C" int portIosMoveLeftDiscs(void) { return sDiscsLeft ? 1 : 0; }

// the start's notice, with the line about the disc in the player's language (read when shown: the language isn't
// loaded yet at the start's step)
static std::string startNotice() {
  return sStartNotice.empty() || !sDiscsLeft ? sStartNotice : sStartNotice + "\n" + portTr("Your disc stays with the old app: add it again here.");
}

static void atStartWork(void*) {
  sStartNotice = appdata::atStart(iosPlaces());
  sDiscsLeft = appdata::discsLeftBehind() > 0;
}

static int atStartPoll(char* line, int size) {
  std::string step;
  const int percent = appdata::progress(step);
  std::snprintf(line, size_t(size), "%s", step.c_str());
  return percent;
}

// Before anything reads the user folder (main_aurora.c). With work to do (the first start's backup, a restore or a
// move asked for) a screen says so while it runs on its own thread; the game goes on only once it has finished.
extern "C" void portIosAppDataAtStart(void) {
  const uint64_t t0 = SDL_GetTicks();
  if (appdata::needsWork(iosPlaces())) {
    portIosRunWithScreen(atStartWork, nullptr, atStartPoll, (iosPlaces().user + "/settings.txt").c_str());
  } else {
    atStartWork(nullptr);
  }
  if (!sStartNotice.empty()) {
    std::printf("[appdata] %s (%llu ms)\n", sStartNotice.c_str(), (unsigned long long)(SDL_GetTicks() - t0));
  }
}

static char* portIosDataBackups(void) {
  const std::string text = appdata::listBackups(iosPlaces());
  return text.empty() ? nullptr : strdup(text.c_str());
}
#endif

#ifdef APP_MOVE
namespace {

struct Backup {
  std::string name, label;
};

// "name\tlabel\n" lines
std::vector<Backup> parseBackups(const char* text) {
  std::vector<Backup> out;
  if (text == nullptr) {
    return out;
  }
  const std::string all = text;
  size_t at = 0;
  while (at < all.size()) {
    size_t nl = all.find('\n', at);
    if (nl == std::string::npos) {
      nl = all.size();
    }
    const std::string line = all.substr(at, nl - at);
    const size_t tab = line.find('\t');
    if (tab != std::string::npos) {
      out.push_back({line.substr(0, tab), line.substr(tab + 1)});
    }
    at = nl + 1;
  }
  return out;
}

std::vector<Backup> backups() {
#ifdef __ANDROID__
  char* text = portAndroidDataBackups();
#else
  char* text = portIosDataBackups();
#endif
  std::vector<Backup> out = parseBackups(text);
  std::free(text);
  return out;
}

std::string sStatus;

void backupsSection(int inGame) {
  static std::vector<Backup> sList;
  static double sListedAt = -10;
  static std::string sConfirm;
  static bool sNoticeTaken;
  if (!sNoticeTaken) { // (what the start's step did: a restore's or a move's outcome, once)
    sNoticeTaken = true;
#ifdef __ANDROID__
    char* notice = portAndroidDataNotice();
    if (notice != nullptr) {
      sStatus = notice;
      std::free(notice);
    }
#else
    sStatus = startNotice();
#endif
  }
  if (ImGui::GetTime() - sListedAt > 2.0) { // (listed every two seconds at most)
    sList = backups();
    sListedAt = ImGui::GetTime();
  }
  if (sList.empty()) {
    ImGui::TextDisabled("%s", portTr("No backups yet."));
  }
  ImGui::BeginDisabled(inGame != 0);
  for (const Backup& b : sList) {
    ImGui::PushID(b.name.c_str());
    ImGui::AlignTextToFramePadding();
    ImGui::TextWrapped("%s", b.label.c_str());
    const bool confirming = sConfirm == b.name;
    if (portui::button(portTrLabel(confirming ? "Replace my saves and settings with this backup##whole_restore"
                                              : "Restore##whole_restore"))) {
      if (!confirming) {
        sConfirm = b.name;
      } else {
        sConfirm.clear();
#ifdef __ANDROID__
        if (!portAndroidRestoreDataBackup(b.name.c_str())) {
          sStatus = portTr("The restore couldn't be started.");
        }
#else
        std::string why;
        if (appdata::requestRestore(iosPlaces(), b.name, why)) {
          portShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Paper Cut",
                                   portTr("Paper Cut closes now and puts the backup back as it starts. Open it again."),
                                   aurora_get_window());
          portEndForStarted(nullptr); // (never returns)
        }
        sStatus = portTrf("The restore couldn't be started: %s", why.c_str());
#endif
      }
    }
    ImGui::PopID();
  }
  ImGui::EndDisabled();
  if (inGame && !sList.empty()) {
    ImGui::TextDisabled("%s", portTr("Restore a backup from the launcher, before starting."));
  } else if (!sList.empty()) {
    ImGui::TextDisabled("%s", portTr("What's there now is backed up first, so a restore can be undone."));
  }
  if (!sStatus.empty()) {
    ImGui::TextWrapped("%s", sStatus.c_str());
  }
}

void moveSection(int inGame) {
#ifdef __ANDROID__
  static std::string sNotice;
  static double sAskedAt = -10;
  if (ImGui::GetTime() - sAskedAt > 2.0) {
    char* text = portAndroidMoveNotice();
    sNotice = text != nullptr ? text : "";
    std::free(text);
    sAskedAt = ImGui::GetTime();
  }
  if (sNotice.empty()) {
    ImGui::TextDisabled("%s", portTr("No older Paper Cut app is installed: nothing to move."));
    return;
  }
  size_t at = 0;
  while (at < sNotice.size()) {
    size_t nl = sNotice.find('\n', at);
    if (nl == std::string::npos) {
      nl = sNotice.size();
    }
    const std::string line = sNotice.substr(at, nl - at);
    at = nl + 1;
    if (line.size() < 6) {
      continue;
    }
    const std::string from = line.substr(0, 2);
    const int state = line[3] - '0', done = line[5] - '0';
    const char* name = from == "jp" ? "Paper Cut (JP)" : "Paper Cut (EU)";
    ImGui::PushID(from.c_str());
    if (state == 1) {
      ImGui::TextWrapped(portTr("%s is installed with its own saves. To move them here, install the release's "
                                "papercut-<version>-move-from-%s-android.apk over it (it keeps its data), then "
                                "come back here."),
                         name, from.c_str());
    } else {
      if (done) {
        ImGui::TextWrapped(portTr("%s's saves and settings were moved here. You can uninstall it once you've seen "
                                  "them here (that deletes its own copy)."),
                           name);
      }
      ImGui::BeginDisabled(inGame != 0);
      if (portui::button(portTrf(done ? "Move from %s again##move" : "Move from %s##move", name))) {
        portAndroidMoveStart(from.c_str());
      }
      ImGui::EndDisabled();
    }
    ImGui::PopID();
  }
  if (inGame) {
    ImGui::TextDisabled("%s", portTr("Move from the launcher, before starting."));
  }
#else
  // iOS: the old app (updated to its bridge) exports a move file; it's picked here, checked into staging at once,
  // and brought in at the next start (the settings in memory now would be saved over it otherwise)
  static std::mutex sLock;
  static std::string sPicked, sMoveStatus;
  static bool sAsking;
  static appdata::Staged sStaged;
  if (!sStartNotice.empty()) {
    sMoveStatus = startNotice();
    sStartNotice.clear();
  }
  std::string picked;
  {
    std::lock_guard<std::mutex> g(sLock);
    picked.swap(sPicked);
  }
  if (!picked.empty()) {
    std::string why;
    if (appdata::stageImport(iosPlaces(), picked, sStaged, why)) {
      sAsking = true;
      sMoveStatus.clear();
    } else {
      sMoveStatus = portTrf("Nothing was moved: %s. Nothing here was changed.", why.c_str());
    }
    std::remove(picked.c_str()); // (the picker's copy)
  }
  if (sAsking) {
    std::string up = sStaged.from;
    for (char& c : up) {
      c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    ImGui::TextWrapped(portTr("The move file from Paper Cut (%s) is checked: %d files."), up.c_str(), sStaged.files);
    bool useMoved = true, go = false;
    if (!sStaged.conflicts.empty()) {
      std::string names;
      for (size_t i = 0; i < sStaged.conflicts.size() && i < 8; i++) {
        names += "\n- " + sStaged.conflicts[i];
      }
      if (sStaged.conflicts.size() > 8) {
        names += portTrf("\n- and %d more", int(sStaged.conflicts.size() - 8));
      }
      ImGui::TextWrapped("%s%s", portTr("These are in both apps and differ:"), names.c_str());
      ImGui::TextWrapped("%s", portTr("Whichever you don't pick is kept in a backup, so nothing is lost."));
      if (portui::button(portTrf("Use Paper Cut (%s)'s##move_use", up.c_str()))) {
        go = true;
      }
      ImGui::SameLine();
      if (portui::button(portTrLabel("Keep this app's##move_keep"))) {
        go = true;
        useMoved = false;
      }
    } else if (portui::button(portTrLabel("Bring them in##move_go"))) {
      go = true;
    }
    ImGui::SameLine();
    if (portui::button(portTrLabel("Cancel##move_cancel"))) {
      appdata::dropStaging(iosPlaces());
      sAsking = false;
      sMoveStatus = portTr("You cancelled the move. Nothing was changed.");
    }
    if (go) {
      std::string why;
      if (appdata::requestImport(iosPlaces(), sStaged, useMoved, why)) {
        portShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Paper Cut",
                                 portTr("Paper Cut closes now and brings the saves in as it starts (a backup of "
                                        "what's here comes first). Open it again."),
                                 aurora_get_window());
        portEndForStarted(nullptr); // (never returns)
      }
      sMoveStatus = portTrf("The move couldn't be started: %s", why.c_str());
      sAsking = false;
    }
    return;
  }
  ImGui::TextWrapped("%s", portTr("Coming from Paper Cut (JP) or (EU)? Update it to its move version, open it, tap "
                                  "Export and save the file to Files. Then pick that file here."));
  ImGui::BeginDisabled(inGame != 0);
  if (portui::button(portTrLabel("Import from an older Paper Cut...##move"))) {
    static const SDL_DialogFileFilter kZip[] = {{"Paper Cut move file", "zip"}};
    portShowOpenFileDialog(
        [](void*, const char* const* files, int) {
          if (files != nullptr && files[0] != nullptr) {
            std::lock_guard<std::mutex> g(sLock);
            sPicked = files[0];
          }
        },
        nullptr, aurora_get_window(), kZip, 1, nullptr, false);
  }
  ImGui::EndDisabled();
  if (inGame) {
    ImGui::TextDisabled("%s", portTr("Import from the launcher, before starting."));
  }
  if (!sMoveStatus.empty()) {
    ImGui::TextWrapped("%s", sMoveStatus.c_str());
  }
#endif
}

const bool sAdded = [] {
  portSettingsAddSection("Saves", "Backups of everything",
                         "Copies of all your saves and settings (not the disc), made before the update to one app "
                         "for every release and before each move from another Paper Cut app.",
                         0, backupsSection, "backup restore undo move update settings whole folder");
  portSettingsAddSection("Saves", "Move from an older Paper Cut",
                         "Brings the saves and settings of the old Paper Cut (JP) or (EU) app into this one, checked "
                         "before anything changes. The old app keeps its copy.",
                         0, moveSection, "move import japan europe jp eu old app transfer");
  return true;
}();

} // namespace
#endif
