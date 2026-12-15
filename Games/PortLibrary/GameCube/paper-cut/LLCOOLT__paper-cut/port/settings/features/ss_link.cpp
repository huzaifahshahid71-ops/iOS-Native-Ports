// Link your Paper Mario: Sticker Star (Experimental, "ss_link"; port/include/port/sticker_star.h): the player's own
// decrypted .3ds/.cci/.cia, or the RomFS folder they extracted, picked with the system's dialogs or found in the user
// folder and Downloads. An encrypted file is refused with a message saying so: Paper Cut never decrypts anything and
// never asks for keys. Its card and Start menu rows are on Games and mods > Sticker Star (your_games.cpp: Link Sticker Star), through the
// doors at the end of this file.
#include "../settings_ui.h"
#include "port/labs.h"
#include "port/link_wait.h"
#include "port/offscreen.h"
#include "port/settings.h"
#include "port/sticker_star.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/your_games.h"
#ifdef __ANDROID__
#include "port/android_pc.h"
#endif

#include <SDL3/SDL.h>

#include <atomic>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace {

std::mutex& sLock = *new std::mutex;
std::string& sPicked = *new std::string; // a picker's answer (sLock), linked on the game's thread
std::string& sPickError = *new std::string;
std::atomic<bool> sPending{false};
std::atomic<bool> sPicking{false};
bool sAndroidPicking = false;
std::string& sOutcome = *new std::string; // the last outcome in English (portTr'd where shown)
int sLastCode = -1;                       // the last try's PORT_SS_* outcome, -1 none yet
std::string& sLastPath = *new std::string;
int sNoticeFrames = 0;

void SDLCALL picked(void*, const char* const* files, int) {
  std::lock_guard<std::mutex> lock(sLock);
  if (files == nullptr) {
    char why[1024];
    portPickerError(why, sizeof(why), nullptr);
    sPickError = why;
    sPending = true;
  } else if (files[0] != nullptr) {
    sPicked = files[0];
    sPending = true;
  }
  sPicking = false;
}

// a link: read behind the link's stage (port/include/port/link_wait.h), the window drawing all along (a
// folder Android's picker gave is listed whole first); what it did, set back on the frame's thread
struct LinkJob {
  std::string path;
  int code = -1;
  char why[512] = "";
};

void linkWork(void* user) {
  LinkJob& j = *static_cast<LinkJob*>(user);
  j.code = portSsLinkPath(j.path.c_str(), j.why, sizeof(j.why));
}

void linkDone(void* user, int) {
  LinkJob* j = static_cast<LinkJob*>(user);
  const int r = j->code;
  const std::string& path = j->path;
  sLastCode = r;
  sLastPath = path;
  sOutcome = j->why;
  if (r == PORT_SS_LINKED) {
    sNoticeFrames = 165;
    std::printf("[ss] linked from the menu: %s\n", path.c_str());
    std::fflush(stdout);
  }
  delete j;
}

void linkNow(const std::string& path) {
  portLinkLater("Linking Sticker Star", linkWork, linkDone, new LinkJob{path}, 0);
}

void work() {
#ifdef __ANDROID__
  if (sAndroidPicking) {
    char tree[1024];
    const int state = portAndroidPickedTree(tree, sizeof(tree));
    if (state != 0) {
      sAndroidPicking = false;
      if (state == 1) {
        linkNow(tree);
      }
    }
  }
#endif
  if (!sPending) {
    return;
  }
  std::string path, error;
  {
    std::lock_guard<std::mutex> lock(sLock);
    path.swap(sPicked);
    error.swap(sPickError);
    sPending = false;
  }
  if (!error.empty()) {
    sOutcome = error;
  } else if (!path.empty()) {
    linkNow(path);
  }
}

// tests: $TTYD_SS_PICK answers either picker as the player would (a path)
bool testPick() {
  const char* want = SDL_getenv("TTYD_SS_PICK");
  if (want == nullptr || want[0] == '\0') {
    return false;
  }
  std::printf("[ss] picker (TTYD_SS_PICK): %s\n", want);
  std::fflush(stdout);
  std::lock_guard<std::mutex> lock(sLock);
  sPicked = want;
  sPending = true;
  return true;
}

void pickFolder() {
  if (testPick()) {
    return;
  }
  if (!portOffscreen() && sPicking.exchange(true)) {
    return;
  }
#ifdef __ANDROID__
  sPicking = false;
  sAndroidPicking = portAndroidPickTree() != 0;
  if (!sAndroidPicking) {
    sOutcome = "Couldn't open the folder picker.";
  }
#else
  portShowOpenFolderDialog(picked, nullptr, SDL_GetKeyboardFocus(), nullptr, false);
#endif
}

void pickFile() {
  static SDL_DialogFileFilter kFilters[] = {{nullptr, "3ds;cci;cia"}, {nullptr, "*"}};
  kFilters[0].name = portTr("Decrypted 3DS game (.3ds, .cci, .cia)");
  kFilters[1].name = portTr("All files");
  if (testPick()) {
    return;
  }
  if (!portOffscreen() && sPicking.exchange(true)) {
    return;
  }
  portShowOpenFileDialog(picked, nullptr, SDL_GetKeyboardFocus(), kFilters, 2, nullptr, false);
}

// what's ready to link without a dialog: <user>/sticker_star_romfs (a folder), .3ds/.cci/.cia files in the user
// folder and Downloads that are Sticker Star (each looked at once: portSsIsCandidate). $TTYD_SS_FIND_IN (tests): the
// folders looked in instead (';'-separated).
std::vector<std::string>& sFound = *new std::vector<std::string>;
std::map<std::string, bool>& sChecked = *new std::map<std::string, bool>;
Uint64 sFoundAt = 0;

bool isSs(const std::string& path) {
  auto it = sChecked.find(path);
  if (it == sChecked.end()) {
    it = sChecked.emplace(path, portSsIsCandidate(path.c_str()) != 0).first;
  }
  return it->second;
}

void lookFor() {
  if (sFoundAt != 0 && SDL_GetTicks() - sFoundAt < 3000) {
    return;
  }
  sFoundAt = SDL_GetTicks();
  sFound.clear();
  std::vector<std::string> dirs;
  if (const char* env = SDL_getenv("TTYD_SS_FIND_IN")) {
    std::string list = env;
    for (size_t at = 0; at <= list.size();) {
      const size_t end = list.find(';', at);
      const std::string one = list.substr(at, end == std::string::npos ? std::string::npos : end - at);
      if (!one.empty()) {
        dirs.push_back(one);
      }
      if (end == std::string::npos) {
        break;
      }
      at = end + 1;
    }
  } else {
    dirs.push_back(portSettingsUserPath());
    if (const char* d = SDL_GetUserFolder(SDL_FOLDER_DOWNLOADS)) {
      dirs.push_back(d);
    }
  }
  for (const std::string& dir : dirs) {
    SDL_PathInfo info;
    const std::string folder = dir + "/sticker_star_romfs";
    if (SDL_GetPathInfo(folder.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY && isSs(folder)) {
      sFound.push_back(folder);
    }
    int n = 0;
    char** files = SDL_GlobDirectory(dir.c_str(), "*.*", SDL_GLOB_CASEINSENSITIVE, &n);
    for (int i = 0; files != nullptr && i < n && sFound.size() < 4; i++) {
      const std::string name = files[i];
      const std::string ext = name.size() > 4 ? name.substr(name.size() - 4) : "";
      const std::string path = dir + "/" + name;
      if ((SDL_strcasecmp(ext.c_str(), ".3ds") == 0 || SDL_strcasecmp(ext.c_str(), ".cci") == 0 ||
           SDL_strcasecmp(ext.c_str(), ".cia") == 0) &&
          isSs(path)) {
        sFound.push_back(path);
      }
    }
    SDL_free(files);
  }
}

void setMusic(int on) {
  if (int* k = portSettingsFind("ss_music")) {
    *k = on;
  }
  if (on != 0) { // (one soundtrack at a time, as music.cpp's Soundtrack row sets them)
    for (const char* key : {"pm64_music", "remake_music", "spm_music", "music_shuffle", "music_shuffle_custom"}) {
      if (int* k = portSettingsFind(key)) {
        *k = 0;
      }
    }
    if (int* k = portSettingsFind("custom_music")) {
      *k = 1;
    }
  }
  portSettingsApply();
  portSettingsSave();
}

// a link just made: said for a few seconds at the very top (as spm_link.cpp's)
void linkedNotice() {
  if (sNoticeFrames <= 0 || !portSsLinked()) {
    sNoticeFrames = 0;
    return;
  }
  sNoticeFrames--;
  portUiPostNoticeY("sslinked", 204.0f, PORT_UI_SOUND | PORT_UI_ENGLISH, "Sticker Star linked.");
}

const bool kRegistered = [] {
  portSettingsDeclare("ss_music", 0, 0, 1);
  portUiAddPoster(linkedNotice);
  return true;
}();

} // namespace

// Link Sticker Star (your_games.cpp): this link's pickers, what was found and the last try, for that page
extern "C" void portSsLinkPickFolder(void) {
  pickFolder();
}

extern "C" void portSsLinkPickFile(void) {
  pickFile();
}

extern "C" void portSsLinkWork(void) {
  work();
}

extern "C" const char* portSsLinkOutcome(void) {
  return sOutcome.c_str();
}

extern "C" int portSsLinkLastCode(const char** path) {
  if (path != nullptr) {
    *path = sLastPath.c_str();
  }
  return sLastCode;
}

extern "C" const char* portSsLinkFound(int i) {
  lookFor();
  return i >= 0 && i < int(sFound.size()) ? sFound[size_t(i)].c_str() : nullptr;
}

extern "C" void portSsLinkNow(const char* path) {
  if (path != nullptr && path[0] != '\0' && !(portSsLinked() && std::strcmp(path, portSsSource()) == 0)) {
    linkNow(path);
  }
}

extern "C" void portSsLinkUnlinkNow(void) {
  portSsUnlink();
  sOutcome = "Unlinked.";
  sLastCode = -1;
}

extern "C" void portSsLinkSetMusic(int on) {
  setMusic(on);
}
