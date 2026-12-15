// A Paper Mario save (Enhancements, beside "Link Paper Mario 64"; port/include/port/pm64_save.h,
// docs/ROM_LINK.md): the player points Paper Cut at an emulator's save file of their own Paper Mario,
// picked with the system's file dialog or chosen from the save files found in the user folder and Downloads
// (A checks one: a controller alone does it). It is read once on this device for Paper Mario's save block;
// only "found" is kept, never the file, its contents or its path. Found, it unlocks the "Star Rod Veteran"
// achievement (its plaque in the trophy room). The Start menu has the same as a form.
#include "port/pause_forms.h"
#include "../settings_ui.h"
#include "port/pm64_save.h"
#include "port/offscreen.h"
#include "port/settings.h"
#include "port/tr.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#ifdef __APPLE__
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#include "port/ios_pc.h" // portIosPickedDone
#endif
#endif

#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace {

// (left allocated at exit: the dialog's thread may answer as the program quits)
std::mutex& sLock = *new std::mutex;
std::string& sPicked = *new std::string; // the dialog's answer (sLock)
std::string& sPickError = *new std::string;
std::atomic<bool> sPending{false};
std::atomic<bool> sPicking{false};
// the last try's outcome in English (a constant: the Start menu translates it in the game's font), and the
// page's text of it
const char* sOutcome = nullptr;
std::string sMessage;

constexpr char kFound[] = "A Paper Mario save: found. The Star Rod Veteran achievement is yours (with achievements "
                          "on, once a file is loaded).";
constexpr char kNotSave[] = "That file has no Paper Mario save in it. Choose your emulator's save for Paper Mario "
                            "(a .fla or .srm file).";
constexpr char kUnreadable[] = "That file couldn't be read, or is too big to be a save.";
constexpr char kForgotten[] = "Forgotten: point to your save again any time.";
constexpr char kPickFailed[] = "Couldn't open the file picker.";

void picked(void*, const char* const* files, int) {
  std::lock_guard<std::mutex> lock(sLock);
  if (files == nullptr) { // (an error, not a cancel)
    char why[1024];
    portPickerError(why, sizeof(why), portSettingsUserPath());
    sPickError = why;
    sPending = true;
  } else if (files[0] != nullptr) {
    sPicked = files[0];
    sPending = true;
  }
  sPicking = false;
}

// the file read through SDL (Android's content:// files too), checked, let go: nothing of it kept
void check(const std::string& path) {
  SDL_IOStream* io = SDL_IOFromFile(path.c_str(), "rb");
  const Sint64 size = io != nullptr ? SDL_GetIOSize(io) : -1;
  int found = -1;
  if (io != nullptr && size > 0 && size <= PM64_SAVE_FILE_MAX) {
    std::vector<unsigned char> data(static_cast<size_t>(size));
    size_t got = 0;
    while (got < data.size()) {
      const size_t step = SDL_ReadIO(io, data.data() + got, data.size() - got);
      if (step == 0) {
        break;
      }
      got += step;
    }
    if (got == data.size()) {
      found = portPm64SaveCheck(data.data(), data.size());
    }
  }
  if (io != nullptr) {
    SDL_CloseIO(io);
  }
#if defined(__APPLE__) && TARGET_OS_IPHONE
  portIosPickedDone(path.c_str()); // (the picker's copy in tmp/: read, so gone)
#endif
  sOutcome = found > 0 ? kFound : found == 0 ? kNotSave : kUnreadable;
  sMessage = portTr(sOutcome);
}

void work() {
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
    sMessage = error;
    sOutcome = kPickFailed;
  }
  if (!path.empty()) {
    check(path);
  }
}

void queue(const std::string& path) {
  std::lock_guard<std::mutex> lock(sLock);
  sPicked = path;
  sPending = true;
}

void pick() {
  static SDL_DialogFileFilter kFilters[] = {{nullptr, "fla;srm;flash;sav"}, {nullptr, "*"}};
  kFilters[0].name = portTr("Nintendo 64 save");
  kFilters[1].name = portTr("All files");
  if (!portOffscreen() && sPicking.exchange(true)) {
    return; // (one is out: its answer comes)
  }
  portShowOpenFileDialog(picked, nullptr, SDL_GetKeyboardFocus(), kFilters, 2, nullptr, false);
}

const char* forget() {
  portPm64SaveForget();
  sOutcome = kForgotten;
  sMessage = portTr(kForgotten);
  return kForgotten;
}

// save files in the user folder, its pm64 folder and Downloads (looked for again every few seconds): a
// Paper Mario save is a FlashRAM file (.fla, .flash; RetroArch's .srm holds every kind)
std::vector<std::string> sFiles;
Uint64 sFilesAt;

void lookFor() {
  if (sFilesAt != 0 && SDL_GetTicks() - sFilesAt < 3000) {
    return;
  }
  sFilesAt = SDL_GetTicks();
  sFiles.clear();
  std::vector<std::string> dirs = {portSettingsUserPath(), std::string(portSettingsUserPath()) + "/pm64"};
  if (const char* d = SDL_GetUserFolder(SDL_FOLDER_DOWNLOADS)) {
    dirs.push_back(d);
  }
  for (const std::string& dir : dirs) {
    for (const char* pattern : {"*.fla", "*.flash", "*.srm"}) {
      int n = 0;
      char** files = SDL_GlobDirectory(dir.c_str(), pattern, SDL_GLOB_CASEINSENSITIVE, &n);
      for (int i = 0; files != nullptr && i < n && sFiles.size() < 8; i++) {
        sFiles.push_back(dir + "/" + files[i]);
      }
      SDL_free(files);
    }
  }
}

// a file's name as the game's font can draw it: plain ASCII only (anything else a ?)
std::string plainName(const std::string& path) {
  const size_t slash = path.find_last_of("/\\");
  std::string name;
  for (const char c : path.substr(slash == std::string::npos ? 0 : slash + 1)) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (u >= 0x80 && u < 0xC0) {
      continue;
    }
    name += u < 0x20 || u >= 0x7F || c == '<' || c == '>' ? '?' : c;
  }
  return name;
}

void section(int inGame) {
  (void)inGame;
  work();
  lookFor();
  const bool found = portPm64SaveFound() != 0;
  ImGui::TextWrapped("%s", portTr(found ? "A Paper Mario save: found." : "A Paper Mario save: not found yet."));
  if (portui::button(portTrLabel("Choose your Paper Mario save...##pm64_save_pick"))) {
    pick();
  }
  if (found) {
    portui::sameLineOrButton(portTrLabel("Forget##pm64_save_forget"));
    if (ImGui::Button(portTrLabel("Forget##pm64_save_forget"))) {
      forget();
    }
  }
  for (size_t i = 0; i < sFiles.size(); i++) {
    char label[400];
    std::snprintf(label, sizeof(label), "%s: %s##pm64_save_found%d", portTr("Check"), sFiles[i].c_str(), int(i));
    if (ImGui::Button(label)) {
      check(sFiles[i]);
    }
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

// --- The Start menu's form ---

enum { kRowState = 1, kRowPick, kRowForget, kRowFile = 100 };
constexpr char kStateNote[] = "An emulator's save file of your own Paper Mario, read once on this device: only that "
                              "one was found is kept, never the file. It unlocks the Star Rod Veteran achievement, "
                              "whose plaque shows in the trophy room.";
constexpr char kPickNote[] = "Opens the system's file picker. Or put the save (.fla or .srm) in Paper Cut's user "
                             "folder or in Downloads: it's listed below, to check with {A}.";
constexpr char kFileNote[] = "A save file found in the user folder or Downloads: {A} checks it.";
constexpr char kForgetNote[] = "Paper Cut no longer counts a Paper Mario save as found here.";

int formRows(PortPauseRow* out, int max) {
  work();
  lookFor();
  const bool found = portPm64SaveFound() != 0;
  int n = 0;
  if (max < 4) {
    return 0;
  }
  // (the last check's outcome is said in the help box, its note, not as a row of its own: a sentence as a row's
  // label was squeezed to about 5 px in the list, r55's pm64_save clip)
  out[n++] = portPauseRow("Your Paper Mario save", sOutcome != nullptr ? sOutcome : kStateNote,
                          found ? "Found" : "Not found yet", kRowState);
  out[n++] = portPauseRow("Choose your Paper Mario save...", kPickNote, nullptr, kRowPick);
  for (size_t i = 0; i < sFiles.size() && n < max - 1; i++) {
    PortPauseRow r = portPauseRow(nullptr, kFileNote, "Check", kRowFile + int(i));
    std::snprintf(r.text, sizeof(r.text), "%s", plainName(sFiles[i]).c_str());
    out[n++] = r;
  }
  if (found && n < max) {
    out[n++] = portPauseRow("Forget", kForgetNote, nullptr, kRowForget, PORT_PAUSE_ROW_CONFIRM);
  }
  return n;
}

const char* formAct(int id, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (id == kRowPick) {
    pick();
    return nullptr;
  }
  if (id == kRowForget) {
    return forget();
  }
  if (id >= kRowFile && id < kRowFile + int(sFiles.size())) {
    check(sFiles[size_t(id - kRowFile)]);
    return sOutcome;
  }
  return nullptr;
}

// online and in replays: this device's own files (a dimmed row there)
const PortPauseForm kForm = {"Enhancements", "A Paper Mario save", formRows, formAct, PORT_PAUSE_FORM_OWN};

struct Pm64SaveSettings {
  Pm64SaveSettings() {
    portSettingsAddSection("Enhancements", "A Paper Mario save",
                           "Point Paper Cut at your own Paper Mario 64 emulator save (.fla or "
                           ".srm) to earn the Star Rod Veteran plaque. Read once on this device: "
                           "only that a save was found is kept.",
                           0, section, "paper mario 64 pm64 n64 save emulator fla srm achievement plaque trophy");
    portPauseAddForm(&kForm);
  }
} sPm64Save;

} // namespace
