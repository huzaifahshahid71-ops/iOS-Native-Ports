// The Practice tab's "Practice states" (port/include/port/practice_states.h): named states, one per trick, in
// folders; saved and loaded here, exported and imported as .ttydstate files. The game's side, which takes them
// between frames, is port/src/aurora/practice_states_aurora.c.
#include "port/practice_states.h"
#include "port/offscreen.h"
#include "port/practice_tools.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../file_export.h"
#include "../file_util.h"
#include "../settings_ui.h"
#include <SDL3/SDL.h>
#include <imgui.h>
#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <mutex>
#include <string>
#include <vector>

extern "C" void portSettingsToggle(void); // settings_ui.cpp: the full page opened or closed
extern "C" int portSettingsPageIsOpen(void);

namespace {

constexpr size_t kBody = 0x40 + 0x2000 + 0x4000; // the GCI before the lines (practice_states.h)
constexpr const char* kExt = ".ttydstate";

struct Entry {
  std::string folder;           // its folder's name on disk
  std::string file;             // its file's name, without .ttydstate
  std::string name, id, map, area;
  long long time = 0;
  bool portable = false, battle = false;
};

std::vector<Entry> sEntries;
std::vector<std::string> sFolders;
unsigned sListedAt = ~0u; // portPracticeStatesChanged() when listed
int sListedFrame = -100;  // the page's frame it was listed at (listed again after the page was away)
char sFolder[PORT_PSTATE_NAME] = "General";
char sName[PORT_PSTATE_NAME];
std::string sMessage;
std::string sConfirm; // the entry whose Delete was pressed once (pressed again: deleted)
Uint64 sConfirmAt;

// the file dialogs' answers (their threads)
std::mutex sFileLock;
std::string sPicked, sPickError;
int sExported; // 1 written, -1 not
std::string sExportError;
std::atomic<bool> sFilePending{false};

std::string lineOf(const std::string& text, const char* key) {
  const std::string want = std::string(key) + "=";
  for (size_t at = 0; at < text.size();) {
    const size_t end = std::min(text.find('\n', at), text.size());
    if (text.compare(at, want.size(), want) == 0) {
      return text.substr(at + want.size(), end - at - want.size());
    }
    at = end + 1;
  }
  return {};
}

// the library's lines of a state file's bytes, or "" when it isn't one of this game's
std::string linesOf(const std::vector<uint8_t>& bytes) {
  if (bytes.size() <= kBody || std::memcmp(bytes.data(), PORT_GAME_ID, 4) != 0) {
    return {};
  }
  std::string text(bytes.begin() + kBody, bytes.end());
  return text.rfind(PORT_PSTATE_MAGIC, 0) == 0 ? text : std::string();
}

std::vector<std::string> namesIn(const std::string& dir) {
  std::vector<std::string> names;
  SDL_EnumerateDirectory(
      dir.c_str(),
      [](void* user, const char*, const char* name) -> SDL_EnumerationResult {
        static_cast<std::vector<std::string>*>(user)->emplace_back(name);
        return SDL_ENUM_CONTINUE;
      },
      &names);
  std::sort(names.begin(), names.end());
  return names;
}

void list() {
  sEntries.clear();
  sFolders.clear();
  const std::string root = portPracticeStatesDir();
  for (const std::string& folder : namesIn(root)) {
    SDL_PathInfo info;
    const std::string dir = root + "/" + folder;
    if (!SDL_GetPathInfo(dir.c_str(), &info) || info.type != SDL_PATHTYPE_DIRECTORY) {
      continue;
    }
    sFolders.push_back(folder);
    for (const std::string& file : namesIn(dir)) {
      if (file.size() <= std::strlen(kExt) || file.compare(file.size() - std::strlen(kExt), std::string::npos, kExt) != 0) {
        continue;
      }
      const std::string text = linesOf(portfile::readAll(dir + "/" + file));
      if (text.empty()) {
        continue;
      }
      Entry e;
      e.folder = folder;
      e.file = file.substr(0, file.size() - std::strlen(kExt));
      e.name = lineOf(text, "name");
      if (e.name.empty()) {
        e.name = e.file;
      }
      e.id = lineOf(text, "id");
      e.map = lineOf(text, "map");
      e.area = lineOf(text, "area");
      e.time = std::atoll(lineOf(text, "time").c_str());
      e.portable = lineOf(text, "portable") == "1";
      e.battle = lineOf(text, "battle") == "1";
      sEntries.push_back(std::move(e));
    }
  }
  sListedAt = portPracticeStatesChanged();
}

std::string pathOf(const Entry& e) { return std::string(portPracticeStatesDir()) + "/" + e.folder + "/" + e.file + kExt; }

void exported(void*, const char* const* files, int) {
  if (files == nullptr || files[0] != nullptr) {
    std::lock_guard<std::mutex> lock(sFileLock);
    sExported = files != nullptr ? 1 : -1;
    sExportError = files != nullptr ? "" : SDL_GetError();
    sFilePending = true;
  }
}

void picked(void*, const char* const* files, int) {
  std::lock_guard<std::mutex> lock(sFileLock);
  if (files == nullptr) {
    char why[1024];
    portPickerError(why, sizeof(why), nullptr);
    sPickError = why;
  } else if (files[0] != nullptr) {
    sPicked = files[0];
  }
  sFilePending = true;
}

// a picked file put in the library: in the folder typed above (or its own), under its own name (" 2" ... when
// that name is taken)
void importFile(const std::string& path) {
  std::vector<uint8_t> bytes;
  if (!portfile::readPicked(path, 1u << 20, bytes)) {
    sMessage = portTr("That file couldn't be read.");
    return;
  }
  const std::string text = linesOf(bytes);
  if (text.empty()) {
    sMessage = portTr("That isn't a practice state file of this release of the game.");
    return;
  }
  std::string folder = sFolder[0] != '\0' ? sFolder : lineOf(text, "folder");
  std::string name = lineOf(text, "name");
  if (name.empty()) {
    name = "Imported";
  }
  // (the names as the game's side makes them: practice_states_aurora.c's fileName)
  auto clean = [](std::string s) {
    for (char& c : s) {
      const unsigned char u = static_cast<unsigned char>(c);
      if (!(u >= 0x80 || std::isalnum(u) || c == ' ' || c == '-' || c == '_' || c == '(' || c == ')' || c == '.')) {
        c = '_';
      }
    }
    while (!s.empty() && (s.back() == ' ' || s.back() == '.')) {
      s.pop_back();
    }
    while (!s.empty() && (s.front() == ' ' || s.front() == '.')) {
      s.erase(s.begin());
    }
    return s.empty() ? std::string("_") : s.substr(0, PORT_PSTATE_NAME - 8);
  };
  folder = clean(folder.empty() ? "General" : folder);
  const std::string dir = std::string(portPracticeStatesDir()) + "/" + folder;
  SDL_CreateDirectory(dir.c_str());
  std::string file = clean(name);
  for (int n = 2; n < 100; n++) {
    SDL_PathInfo info;
    if (!SDL_GetPathInfo((dir + "/" + file + kExt).c_str(), &info)) {
      break;
    }
    file = clean(name) + " " + std::to_string(n);
  }
  if (!portfile::writeAll(dir + "/" + file + kExt, bytes.data(), bytes.size())) {
    sMessage = portTr("The state couldn't be written in the user folder.");
    return;
  }
  char said[256];
  std::snprintf(said, sizeof(said), portTr("Imported \"%s\" into %s."), name.c_str(), folder.c_str());
  sMessage = said;
  sListedAt = ~0u;
}

void fileWork() {
  if (!sFilePending) {
    return;
  }
  std::string path, why, exportWhy;
  int exportedNow;
  {
    std::lock_guard<std::mutex> lock(sFileLock);
    path.swap(sPicked);
    why.swap(sPickError);
    exportWhy.swap(sExportError);
    exportedNow = sExported;
    sExported = 0;
    sFilePending = false;
  }
  if (!why.empty()) {
    sMessage = why;
  }
  if (exportedNow > 0) {
    sMessage = portTr("State exported.");
  } else if (exportedNow < 0) {
    sMessage = std::string(portTr("The state couldn't be exported there.")) + (exportWhy.empty() ? "" : " (" + exportWhy + ")");
  }
  if (!path.empty()) {
    importFile(path);
  }
}

std::string whenOf(long long t) {
  if (t <= 0) {
    return {};
  }
  const time_t when = static_cast<time_t>(t);
  struct tm tm {};
#if defined(_WIN32)
  localtime_s(&tm, &when);
#else
  localtime_r(&when, &tm);
#endif
  char text[32];
  std::strftime(text, sizeof(text), "%Y-%m-%d %H:%M", &tm);
  char shown[48];
  portDateShown(text, shown, sizeof(shown)); // (the language's date order)
  return shown;
}

void row(const Entry& e) {
  ImGui::PushID((e.folder + "/" + e.file).c_str());
  ImGui::TableNextRow();
  ImGui::TableNextColumn();
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted(e.name.c_str());
  ImGui::TableNextColumn();
  ImGui::TextDisabled("%s%s%s", e.area.c_str(), e.area.empty() ? "" : "  ", e.map.c_str());
  ImGui::TableNextColumn();
  const bool held = portPracticeStateHeld(e.id.c_str()) != 0;
  if (held) {
    ImGui::TextUnformatted(portTr("Exact (this run)"));
  } else if (e.portable) {
    ImGui::TextDisabled("%s", portTr("From its save"));
  } else {
    ImGui::TextDisabled("%s", portTr("Gone (battle or scene)"));
  }
  if (ImGui::IsItemHovered()) {
    ImGui::SetTooltip("%s", whenOf(e.time).c_str());
  }
  ImGui::TableNextColumn();
  ImGui::BeginDisabled(!held && !e.portable);
  if (ImGui::Button(portTrLabel("Load##pstate"))) {
    const char* why = nullptr;
    // (by the file's names: the game's side finds it again by them)
    if (portPracticeStateLoad(e.folder.c_str(), e.file.c_str(), &why)) {
      sMessage.clear();
      if (portSettingsPageIsOpen()) {
        portSettingsToggle(); // (closed, as a save state's Load closes it: the game shows the state)
      }
    } else {
      sMessage = portTr(why);
    }
  }
  ImGui::EndDisabled();
#if !defined(__ANDROID__)
  portui::sameLineOrButton(portTrLabel("Export...##pstate"));
  if (portui::button(portTrLabel("Export...##pstate"))) {
    static SDL_DialogFileFilter kFilter[] = {{nullptr, "ttydstate"}};
    kFilter[0].name = portTr("Paper Cut practice state");
    portfile::exportFile(exported, nullptr, kFilter, 1, (e.file + kExt).c_str(), portfile::readAll(pathOf(e)));
  }
#endif
  const std::string key = e.folder + "/" + e.file;
  const bool confirming = sConfirm == key && SDL_GetTicks() - sConfirmAt < 4000;
  portui::sameLineOrButton(portTrLabel(confirming ? "Delete it?##pstate" : "Delete##pstate"));
  if (ImGui::Button(portTrLabel(confirming ? "Delete it?##pstate" : "Delete##pstate"))) {
    if (confirming) {
      SDL_RemovePath(pathOf(e).c_str());
      sConfirm.clear();
      sListedAt = ~0u;
    } else {
      sConfirm = key;
      sConfirmAt = SDL_GetTicks();
    }
  }
  ImGui::PopID();
}

void section(int inGame) {
  fileWork();
  const int frame = ImGui::GetFrameCount();
  if (sListedAt != portPracticeStatesChanged() || frame - sListedFrame > 2) {
    list(); // (again when the game wrote one, or the page comes back to it)
  }
  sListedFrame = frame;
  portui::hint("A state for each trick, by name, in folders. This run keeps the newest few exactly; "
               "another run, or someone you send the file to, loads a field state from its save, "
               "with Mario where he stood. Not online or in a replay.");
  if (const char* why = portPracticeStatesRefusal()) {
    portui::hint(why);
  }
  // the folder and name for Save here (and the folder an import goes in)
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 9.f);
  ImGui::InputTextWithHint("##pstate_folder", portTr("Folder"), sFolder, sizeof(sFolder));
  ImGui::SameLine();
  if (ImGui::BeginCombo("##pstate_folders", nullptr, ImGuiComboFlags_NoPreview)) {
    for (const std::string& f : sFolders) {
      if (ImGui::Selectable(f.c_str(), f == sFolder)) {
        std::snprintf(sFolder, sizeof(sFolder), "%s", f.c_str());
      }
    }
    ImGui::EndCombo();
  }
  portui::sameLineOr(ImGui::GetFontSize() * 10.f);
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 10.f);
  ImGui::InputTextWithHint("##pstate_name", portTr("Name (the trick)"), sName, sizeof(sName));
  portui::sameLineOrButton(portTrLabel("Save here##pstate"));
  ImGui::BeginDisabled(!inGame || sName[0] == '\0');
  if (ImGui::Button(portTrLabel("Save here##pstate"))) {
    const char* why = nullptr;
    sMessage = portPracticeStateSave(sFolder, sName, &why) ? "" : portTr(why);
  }
  ImGui::EndDisabled();
#if !defined(__ANDROID__)
  if (portui::button(portTrLabel("Import a state file...##pstate"))) {
    static SDL_DialogFileFilter kFilter[] = {{nullptr, "ttydstate"}};
    kFilter[0].name = portTr("Paper Cut practice state");
    portShowOpenFileDialog(picked, nullptr, SDL_GetKeyboardFocus(), kFilter, 1, nullptr, false);
  }
#endif
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
  portui::sameLineOrButton(portTrLabel("Open the folder##pstate"));
  if (ImGui::Button(portTrLabel("Open the folder##pstate"))) {
    if (!portOpenFolder(portPracticeStatesDir())) {
      char why[1200];
      sMessage = portOpenError(why, sizeof(why), portPracticeStatesDir(), true);
    }
  }
#endif
  if (const char* status = portPracticeStateStatus()) {
    ImGui::TextUnformatted(status);
  } else if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
  if (sEntries.empty()) {
    portui::hint("No practice states yet: give one a name and Save here.");
    return;
  }
  for (const std::string& folder : sFolders) {
    if (std::none_of(sEntries.begin(), sEntries.end(), [&](const Entry& e) { return e.folder == folder; })) {
      continue;
    }
    if (!ImGui::TreeNodeEx(folder.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
      continue;
    }
    if (ImGui::BeginTable("##pstates", 4, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_RowBg)) {
      for (const Entry& e : sEntries) {
        if (e.folder == folder) {
          row(e);
        }
      }
      ImGui::EndTable();
    }
    ImGui::TreePop();
  }
}

const bool kRegistered = [] {
  portSettingsAddSection("Practice", "Named states",
                         "Named save states, one per trick, in folders: save and load them here, "
                         "or share them as files.",
                         0, section, "practice save state states library trick folder export import load named");
  return true;
}();

} // namespace
