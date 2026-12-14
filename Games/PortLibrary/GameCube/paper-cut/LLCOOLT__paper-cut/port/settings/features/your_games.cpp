// Your games (Experimental "your_games"; Games and mods > Your games; port/include/port/your_games.h,
// docs/YOUR_GAMES.md): one page for linking the player's own other games, a card each: Paper Mario 64 (their ROM),
// Super Paper Mario (their disc, as Dolphin extracted or converted it) and the Switch remake (the folder they
// extracted from their own copy). Each card says what is linked and what was found, what the link unlocks with
// each feature's state now, the pickers (each link's own: pm64_link.cpp, spm_link.cpp, music.cpp, remake_icons.cpp,
// remake_ui.cpp; nothing here picks or links by itself), and help for the picks that can't be used: a plain .iso or
// .wbfs (encrypted: converted to RVZ with Dolphin first, never decrypted here) and a remake folder that isn't the
// right one (said from the folders and files the features look for). Read on this device only.
//
// The full page and the launcher's Settings tab draw the section; the Start menu has the same as a form in the game's
// own menu (the states, the pickers, what was found, the switches), so a controller alone links a game.
#include "port/eu_text.h" // portEuTextLinked (a US game: the European disc's English corrections)
#include "port/aurora_pc.h" // portAuroraProbeDiscBanner (Add a game: a disc of the game, as the launcher reads it)
#include "port/hd_prepare.h"
#include "port/labs.h"
#include "port/link_wait.h"
#include "port/pause_forms.h"
#include "port/pm64.h"
#include "port/pm64_rom_id.h"
#include "port/remake_icons.h"
#include "port/remake_music.h"
#include "port/remake_elf.h"
#include "port/settings.h"
#include "port/settings_search.h"
#include "port/spm.h"
#include "port/sticker_star.h"
#include "port/tr.h"
#include "port/versions.h"
#include "port/wii_disc.h"
#include "port/your_games.h"
#include "../enhancement_presets.h"
#include "../settings_ui.h" // gPortLauncherShown
#ifdef __ANDROID__
#include "port/android_pc.h" // a folder picked with Android's picker: its files listed
#endif

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

extern "C" void portSettingsOpenAt(const char* tab); // settings_ui.cpp: the page open on a tab
extern "C" void portSettingsShowTab(const char* tab); // settings_ui.cpp: the launcher's Settings tab on a tab

namespace {

constexpr const char* kPage = "Your games";       // the page (settings_layout.cpp)
constexpr const char* kSection = "Link your games"; // its section, and the Start menu's form for it

// --- small helpers ---

int value(const char* key) {
  const int* v = portSettingsFind(key);
  return v != nullptr ? *v : 0;
}

// why a setting can't change now (English), or NULL
const char* lockedWhy(const char* key) {
  const int* v = portSettingsFind(key);
  return v != nullptr ? portSettingWhyLocked(v) : nullptr;
}

void setValue(const char* key, int v) {
  if (int* p = portSettingsFind(key)) {
    *p = v;
    std::printf("[your games] %s = %d\n", key, v);
    std::fflush(stdout);
  }
}

void applied() {
  portSettingsApply();
  portSettingsSave();
}

// Paper Mario 64's soundtrack on (1) or off: one soundtrack at a time, as music.cpp's Soundtrack row sets them
void setPm64Music(int on) {
  setValue("pm64_music", on);
  if (on != 0) {
    setValue("remake_music", 0);
    setValue("spm_music", 0);
    setValue("ss_music", 0);
    setValue("music_shuffle", 0);
    setValue("music_shuffle_custom", 0);
    setValue("custom_music", 1);
  }
  applied();
}

std::string trimmed(std::string s) {
  while (s.size() > 1 && (s.back() == '/' || s.back() == '\\')) {
    s.pop_back();
  }
  return s;
}

std::string parentOf(const std::string& path) {
  const std::string p = trimmed(path);
  const size_t cut = p.find_last_of("/\\");
  return cut == std::string::npos || cut == 0 ? std::string() : p.substr(0, cut);
}

std::string nameOf(const std::string& path) {
  const std::string p = trimmed(path);
  const size_t cut = p.find_last_of("/\\");
  return cut == std::string::npos ? p : p.substr(cut + 1);
}

// (a folder picked on Android is looked at as the remake's readers see it: remake_music.h's PORT_REMAKE_TREE_ROOT)
bool isDir(const std::string& path) {
  if (portRemakeIsTreePath(path.c_str())) {
    return portRemakeTreeStat(path.c_str()) == 2;
  }
  SDL_PathInfo info;
  return !path.empty() && SDL_GetPathInfo(path.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY;
}

bool isFile(const std::string& path) {
  if (portRemakeIsTreePath(path.c_str())) {
    return portRemakeTreeStat(path.c_str()) == 1;
  }
  SDL_PathInfo info;
  return !path.empty() && SDL_GetPathInfo(path.c_str(), &info) && info.type == SDL_PATHTYPE_FILE;
}

bool contentUri(const char* path) {
  return std::strncmp(path, "content://", 10) == 0;
}

// the folders Paper Cut looks in for a game left ready to link (the user folder, Downloads; spm_link.cpp's and
// pm64_link.cpp's lookFor): $TTYD_SPM_FIND_IN (tests) in their place, as Super Paper Mario's list has it
std::vector<std::string> lookedIn() {
  std::vector<std::string> dirs;
  if (const char* env = SDL_getenv("TTYD_SPM_FIND_IN")) {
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
    return dirs;
  }
  dirs.push_back(portSettingsUserPath());
  if (const char* d = SDL_GetUserFolder(SDL_FOLDER_DOWNLOADS)) {
    dirs.push_back(trimmed(d));
  }
  return dirs;
}

// --- plain Super Paper Mario disc images left beside the RVZ/WIA files looked for: said, never opened past the
// disc header's game ID (a plain .iso's first bytes, a .wbfs's at 0x200; that header isn't encrypted)

std::vector<std::string> sPlain;
Uint64 sPlainAt = 0;

bool plainSpm(const std::string& path, bool wbfs) {
  SDL_IOStream* io = SDL_IOFromFile(path.c_str(), "rb");
  if (io == nullptr) {
    return false;
  }
  char id[6] = {};
  const bool ok = SDL_SeekIO(io, wbfs ? 0x200 : 0, SDL_IO_SEEK_SET) >= 0 && SDL_ReadIO(io, id, sizeof(id)) == sizeof(id);
  SDL_CloseIO(io);
  return ok && std::memcmp(id, "R8P", 3) == 0;
}

void lookForPlain() {
  if (sPlainAt != 0 && SDL_GetTicks() - sPlainAt < 3000) {
    return;
  }
  sPlainAt = SDL_GetTicks();
  sPlain.clear();
  for (const std::string& dir : lookedIn()) {
    int n = 0;
    char** files = SDL_GlobDirectory(dir.c_str(), "*.*", SDL_GLOB_CASEINSENSITIVE, &n);
    for (int i = 0; files != nullptr && i < n && sPlain.size() < 4; i++) {
      const std::string name = files[i];
      const bool iso = name.size() > 4 && SDL_strcasecmp(name.c_str() + name.size() - 4, ".iso") == 0;
      const bool wbfs = name.size() > 5 && SDL_strcasecmp(name.c_str() + name.size() - 5, ".wbfs") == 0;
      if ((iso || wbfs) && plainSpm(dir + "/" + name, wbfs)) {
        sPlain.push_back(dir + "/" + name);
      }
    }
    SDL_free(files);
  }
}

// --- what the remake's folder has: the folders and files its features look for (music.cpp: music files under the
// folder; remake_3d.cpp: character/pera or map/field in it, a folder above it or their romfs; remake_icons.cpp,
// remake_ui.cpp: ui/icon and ui/cmn files, found the same way, up to three folders above), to say plainly what is
// wrong with a folder that isn't the right one

struct RemakeLook {
  std::string folder = "\x01"; // the folder looked at
  bool content = false;        // a content:// tree (Android): only the file checks, no folders
  bool sound = false, ui = false, character = false, map = false;
  bool pera = false, field = false; // the 3D features' folders
  bool program = false;             // the game's program files (exefs, main.npdm) in the folder picked
  bool someGame = false;            // any of the game's other romfs folders (msg, script, data, ...)
  bool above = false;               // they were found in a folder above the one picked (a subfolder was picked)
};
RemakeLook sLook;

void lookAtRemake(bool again) {
  const char* folder = portRemakeMusicFolder();
  if (!again && sLook.folder == folder) {
    return;
  }
  sLook = RemakeLook{};
  sLook.folder = folder;
  if (folder[0] == '\0') {
    return;
  }
  // a folder picked with Android's picker (content://): its folders as the remake's 3D readers see them, the tree as
  // a folder (remake_music.h's PORT_REMAKE_TREE_ROOT); only when it can't be listed, the file checks alone
  const bool tree = contentUri(folder);
  sLook.content = tree && portRemakeTreeStat(PORT_REMAKE_TREE_ROOT) != 2;
  if (sLook.content) {
    return;
  }
  // the folder picked, its romfs, and up to three folders above (a subfolder such as sound picked for the music; a
  // picked tree has nothing above it to read)
  int best = -1;
  std::string base;
  std::string p = tree ? std::string(PORT_REMAKE_TREE_ROOT) : trimmed(folder);
  for (int up = 0; up <= (tree ? 0 : 3) && !p.empty(); up++, p = parentOf(p)) {
    for (const std::string& at : {p, p + "/romfs"}) {
      const int hits = int(isDir(at + "/sound")) + int(isDir(at + "/ui")) + int(isDir(at + "/character")) +
                       int(isDir(at + "/map"));
      if (hits > best) {
        best = hits;
        base = at;
        sLook.above = up > 0 && hits > 0;
      }
    }
  }
  sLook.sound = isDir(base + "/sound");
  sLook.ui = isDir(base + "/ui");
  sLook.character = isDir(base + "/character");
  sLook.map = isDir(base + "/map");
  sLook.pera = isDir(base + "/character/pera");
  sLook.field = isDir(base + "/map/field");
  for (const char* other : {"msg", "script", "data", "effect", "font", "item", "mobj", "graphics"}) {
    sLook.someGame = sLook.someGame || isDir(base + "/" + other);
  }
  const std::string f = tree ? std::string(PORT_REMAKE_TREE_ROOT) : trimmed(folder);
  sLook.program = isDir(f + "/exefs") || isFile(f + "/main.npdm") || isFile(f + "/exefs/main.npdm");
  std::printf("[your games] remake folder %s: sound %d, ui %d, character %d (pera %d), map %d (field %d), "
              "program files %d, other game folders %d (in %s)\n",
              folder, sLook.sound, sLook.ui, sLook.character, sLook.pera, sLook.map, sLook.field, sLook.program,
              sLook.someGame, base.c_str());
  std::fflush(stdout);
}

constexpr char kRightFolder[] = "The right folder has sound, ui, character and map in it.";
constexpr char kAllThere[] = "Everything is there: sound, ui, character and map.";
constexpr char kProgram[] =
    "This is the game's program folder (exefs), not its files. Pick the romfs folder: the one with sound, ui, "
    "character and map in it.";
constexpr char kUpdate[] =
    "This looks like the game's update folder: it has only some of the game's files. Pick the folder extracted from "
    "the full game: the one with sound, ui, character and map in it.";
constexpr char kNoSound[] = "No sound folder found, so there's no music.";
constexpr char kInside[] =
    "This is a folder inside the remake's files. Pick the folder above it: the one with sound, ui, character and "
    "map in it.";
constexpr char kMissing[] = "Not found here: %s.";
constexpr char kNothing[] =
    "None of the remake's folders are here. Pick the folder you extracted from your own copy: the one with sound, "
    "ui, character and map in it.";

// what is wrong with the folder (English, for portTr; one %s: missing, for kMissing), NULL when nothing is or none
// is picked; also says whether the right folder's line should follow
const char* remakeDiagnosis(std::string& missing, bool& addRight) {
  PortRemakeCheck c;
  portRemakeMusicCheck(&c);
  missing.clear();
  addRight = false;
  if (c.state == PORT_REMAKE_NO_FOLDER) {
    return nullptr;
  }
  if (rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) { // (another release: nothing of it is loaded, port/remake_elf.h)
    return rtRemakeVersionMessage();
  }
  if (c.state == PORT_REMAKE_UNREADABLE || (c.state == PORT_REMAKE_PACKED && !sLook.ui && !sLook.character)) {
    return portRemakeLinkStatus();
  }
  const bool music = c.files > 0; // (the music is read under the folder picked only, as music.cpp walks it)
  const bool icons = portRemakeIconsPrepState(nullptr, nullptr) != PORT_REMAKE_PREP_NO_FILES;
  const bool windows = portRemakeUiPrepState(nullptr, nullptr) != PORT_REMAKE_PREP_NO_FILES;
  if (sLook.content) { // (only the files can be checked in a picked tree)
    if (!music && !icons && !windows) {
      return kNothing;
    }
    if (!music) {
      addRight = true;
      return kNoSound;
    }
    return nullptr;
  }
  const bool ui = sLook.ui || icons || windows;
  if (music && ui && sLook.character && sLook.map) {
    return kAllThere;
  }
  if (!music && sLook.above) {
    return kInside;
  }
  if (!music && !ui && !sLook.character && !sLook.map) {
    return sLook.program ? kProgram : kNothing;
  }
  if (!music && !sLook.character && (ui || sLook.map || sLook.someGame)) {
    return kUpdate;
  }
  addRight = true;
  if (!music) {
    return kNoSound;
  }
  const bool has[] = {ui, sLook.character, sLook.map};
  const char* const names[] = {"ui", "character", "map"};
  for (int i = 0; i < 3; i++) {
    if (!has[i]) {
      missing += (missing.empty() ? "" : ", ");
      missing += names[i];
    }
  }
  return kMissing;
}

// --- the settings page's section (Dear ImGui) ---

enum Mark { kMarkOn, kMarkOff, kMarkAct, kMarkMissing };

// a mark drawn, a font's height square: on (a tick), off (a dash), something to do (!) or missing (a cross); each
// its own shape as well as its own colour
void mark(Mark m) {
  const float s = ImGui::GetFontSize();
  const ImVec2 a = ImGui::GetCursorScreenPos();
  ImGui::Dummy(ImVec2(s, s));
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const ImVec2 c(a.x + s * 0.5f, a.y + s * 0.5f);
  const float r = s * 0.42f, t = std::max(1.5f, s * 0.11f);
  const ImU32 white = IM_COL32(255, 255, 255, 255);
  switch (m) {
  case kMarkOn:
    dl->AddCircleFilled(c, r, IM_COL32(56, 150, 82, 255));
    dl->AddLine(ImVec2(c.x - r * 0.5f, c.y), ImVec2(c.x - r * 0.12f, c.y + r * 0.42f), white, t);
    dl->AddLine(ImVec2(c.x - r * 0.12f, c.y + r * 0.42f), ImVec2(c.x + r * 0.55f, c.y - r * 0.4f), white, t);
    break;
  case kMarkOff: {
    const ImU32 grey = ImGui::GetColorU32(ImGuiCol_TextDisabled);
    dl->AddCircle(c, r, grey, 0, t * 0.8f);
    dl->AddLine(ImVec2(c.x - r * 0.45f, c.y), ImVec2(c.x + r * 0.45f, c.y), grey, t);
    break;
  }
  case kMarkAct:
    dl->AddCircleFilled(c, r, IM_COL32(214, 140, 28, 255));
    dl->AddLine(ImVec2(c.x, c.y - r * 0.55f), ImVec2(c.x, c.y + r * 0.15f), white, t);
    dl->AddCircleFilled(ImVec2(c.x, c.y + r * 0.48f), t * 0.6f, white);
    break;
  case kMarkMissing: {
    const ImU32 red = IM_COL32(196, 64, 56, 255);
    dl->AddCircle(c, r, red, 0, t * 0.8f);
    dl->AddLine(ImVec2(c.x - r * 0.4f, c.y - r * 0.4f), ImVec2(c.x + r * 0.4f, c.y + r * 0.4f), red, t);
    dl->AddLine(ImVec2(c.x + r * 0.4f, c.y - r * 0.4f), ImVec2(c.x - r * 0.4f, c.y + r * 0.4f), red, t);
    break;
  }
  }
}

void muted(const char* text) {
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", text);
  ImGui::PopStyleColor();
}

float buttonWidth(const char* label) {
  return ImGui::CalcTextSize(label, nullptr, true).x + ImGui::GetStyle().FramePadding.x * 2.f;
}

// buttons in a row, each beside the last while it fits, else under it (a phone's narrow page)
struct Buttons {
  float avail = ImGui::GetContentRegionAvail().x;
  float used = 0.f;
  bool any = false;
  bool button(const char* label, bool enabled = true) {
    const float w = buttonWidth(label);
    const float gap = ImGui::GetStyle().ItemSpacing.x;
    if (any && used + gap + w <= avail) {
      ImGui::SameLine();
      used += gap + w;
    } else {
      used = w;
    }
    any = true;
    ImGui::BeginDisabled(!enabled);
    const bool pressed = portui::button(label);
    ImGui::EndDisabled();
    return pressed && enabled;
  }
};

// Go there (Settings Plan 2, G5): the page shows that one setting (its English label), as its search finds it
void goThere(const char* label) {
  std::printf("[your games] go there: %s\n", label);
  std::fflush(stdout);
  portSettingsShowSearch(label);
}

// one thing a game unlocks: its mark, its name, its state now, and a button (English, or NULL) when it can be
// changed here; true when that was pressed. go: the setting's own row (its English label), for a Go there button
// after it (the checklist: where the thing is turned on and set)
bool unlockRow(const char* id, Mark m, const char* label, const std::string& state, const char* action,
               bool enabled = true, const char* go = nullptr) {
  { // (tests: each row's line as it changes, "[your games] row Remake menus: Not in this folder")
    static std::map<std::string, std::string> sSaid;
    std::string& said = sSaid[id];
    if (said != state) {
      said = state;
      std::printf("[your games] row %s: %s\n", label, state.c_str());
      std::fflush(stdout);
    }
  }
  ImGui::PushID(id);
  mark(m);
  ImGui::SameLine();
  ImGui::BeginGroup();
  ImGui::TextWrapped("%s", portTr(label));
  bool pressed = false;
  const float avail = ImGui::GetContentRegionAvail().x;
  const char* button = action != nullptr ? portTrLabel(action) : nullptr;
  const char* goLabel = go != nullptr ? portTrLabel("Go there##yg_go") : nullptr;
  const float gap = ImGui::GetStyle().ItemSpacing.x;
  const float buttonsW = (button != nullptr ? buttonWidth(button) : 0.f) +
                         (goLabel != nullptr ? buttonWidth(goLabel) + (button != nullptr ? gap : 0.f) : 0.f);
  if (!state.empty()) {
    const float stateW = ImGui::CalcTextSize(state.c_str()).x;
    if (buttonsW > 0.f && stateW + gap + buttonsW <= avail) {
      ImGui::AlignTextToFramePadding();
      ImGui::TextDisabled("%s", state.c_str());
      ImGui::SameLine();
    } else {
      muted(state.c_str());
    }
  }
  if (button != nullptr) {
    ImGui::BeginDisabled(!enabled);
    pressed = ImGui::SmallButton(button) && enabled;
    ImGui::EndDisabled();
  }
  if (goLabel != nullptr) {
    if (button != nullptr) {
      ImGui::SameLine();
    }
    if (ImGui::SmallButton(goLabel)) {
      goThere(go);
    }
  }
  ImGui::EndGroup();
  ImGui::PopID();
  return pressed;
}

// a switch's row: on or off now, with Turn on / Turn off (not while it's locked: why, instead); set(on) changes it
template <typename Set>
void switchRow(const char* id, const char* label, bool linked, bool on, const char* lockKey, Set set,
               const std::string& onText = std::string()) {
  if (!linked) {
    unlockRow(id, kMarkOff, label, portTr("Needs the game linked"), nullptr, true, label);
    return;
  }
  const char* why = lockKey != nullptr ? lockedWhy(lockKey) : nullptr;
  std::string state = on ? (onText.empty() ? std::string(portTr("On")) : onText) : std::string(portTr("Off"));
  if (why != nullptr) {
    state += std::string(" (") + portTr(why) + ")";
  }
  if (unlockRow(id, on ? kMarkOn : kMarkOff, label, state, on ? "Turn off" : "Turn on", why == nullptr, label)) {
    set(!on);
  }
}

// a card: a heading, then what is drawn until cardEnd, with a frame round it
ImVec2 sCardTop;
void cardBegin(const char* title) {
  ImGui::Spacing();
  sCardTop = ImGui::GetCursorScreenPos();
  const float pad = ImGui::GetFontSize() * 0.5f;
  ImGui::Dummy(ImVec2(0, pad * 0.5f));
  ImGui::Indent(pad);
  ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - pad);
  portui::dottedHeading(portTr(title)); // (dotted, as the Play page's rules)
}

void cardEnd() {
  const float pad = ImGui::GetFontSize() * 0.5f;
  ImGui::PopTextWrapPos();
  ImGui::Unindent(pad);
  ImGui::Dummy(ImVec2(0, pad * 0.5f));
  const ImVec2 end = ImGui::GetCursorScreenPos();
  const float right = sCardTop.x + ImGui::GetContentRegionAvail().x;
  ImGui::GetWindowDrawList()->AddRect(sCardTop, ImVec2(right, end.y), ImGui::GetColorU32(ImGuiCol_Border),
                                      ImGui::GetStyle().FrameRounding + pad * 0.5f, 0, 1.5f);
  ImGui::Spacing();
}

void subheading(const char* english) {
  ImGui::Spacing();
  ImGui::TextUnformatted(portTr(english));
}

// the places Paper Cut looks in by itself (the paths, each on its own line)
void lookedInList(const char* english, const std::vector<std::string>& dirs) {
  muted(portTr(english));
  ImGui::Indent();
  for (const std::string& d : dirs) {
    muted(d.c_str());
  }
  ImGui::Unindent();
}

// --- Paper Mario 64 ---

struct Pm64Switch {
  const char* label; // its own row's label elsewhere (translated already)
  const char* key;
};
constexpr Pm64Switch kPm64Switches[] = {
    {"Paper Mario 64 partners", "pm64_partners"},
    {"Paper Mario 64 enemies in the story", "pm64_story_enemies"},
    {"Paper Mario 64 bosses", "pm64_bosses"},
    {"Paper Mario 64 badges", "pm64_badges"},
    {"Tayce T.'s recipes", "pm64_recipes"},
    {"Paper Mario sound effects", "pm64_sfx"},
    {"Paper Mario 64 Star Spirits", "pm64_star_spirits"},
    {"Star Spirit moves", "pm64_spirit_moves"}, // (pm64_media.cpp; port/pm64_spirits.h)
    {"Star Beam", "pm64_star_beam"},            // (pm64_media.cpp; port/pm64_spirits.h)
    // (no Spin Dash: no ROM needed since 0.6.0, its row is Adventure's)
};
constexpr char kPm64About[] = "Your own Paper Mario ROM (US, Japan, Europe or iQue), read on this device only into a "
                              "cache in the user folder; the ROM itself isn't kept.";

// The pickers on this page: in the game (the launcher's Play page has them, with Add a game: the launcher's Settings tab
// keeps what each game unlocks and its switches, and says where to link)
bool pickersHere() {
  return !gPortLauncherShown;
}

void pm64Card() {
  cardBegin("Paper Mario 64");
  portui::testPress("yg_pm64_card"); // (tests: $TTYD_SETTINGS_PRESS=yg_pm64_card:<many> brings the card into view)
  const char* message = portPm64LinkMessage();
  const int v = portPm64Linked();
  const bool linked = v != PM64_NONE;
  mark(linked ? kMarkOn : kMarkOff);
  ImGui::SameLine();
  if (linked) {
    ImGui::TextWrapped(portTr("Linked: Paper Mario (%s)."), portTr(portPm64VersionName(v)));
  } else {
    ImGui::TextWrapped("%s", portTr("Not linked."));
  }
  if (message[0] != '\0') {
    ImGui::TextWrapped("%s", message);
  }
  Buttons row;
  if (pickersHere() &&
      row.button(portTrLabel(linked ? "Link another ROM...##yg_pm64_pick" : "Choose your Paper Mario ROM...##yg_pm64_pick"))) {
    portPm64LinkPick();
  }
  if (linked && row.button(portTrLabel("Unlink##yg_pm64_unlink"))) {
    portPm64LinkUnlinkNow();
  }
  // the ROMs found ready to link (the Start menu's form lists the same)
  for (int i = 0; const char* path = pickersHere() ? portPm64LinkFound(i) : nullptr; i++) {
    ImGui::PushID(i);
    if (ImGui::SmallButton(portTrLabel("Link##yg_pm64_found"))) {
      portPm64LinkQueue(path);
    }
    ImGui::SameLine();
    ImGui::TextWrapped("%s", nameOf(path).c_str());
    ImGui::PopID();
  }
  if (portPresetPm64AskPending()) {
    ImGui::Spacing();
    mark(kMarkAct);
    ImGui::SameLine();
    ImGui::TextWrapped("%s", portTr(kPresetPm64Ask));
    muted(portTr(kPresetPm64AskNote));
    Buttons ask;
    if (ask.button(portTrLabel("Yes##yg_pm64_ask_yes"))) {
      portPresetPm64Answer(true);
    }
    if (ask.button(portTrLabel("No##yg_pm64_ask_no"))) {
      portPresetPm64Answer(false);
    }
  }
  subheading("What it unlocks");
  const int music = value("pm64_music");
  switchRow("pm64_music", "Paper Mario 64 music", linked, music != 0, "pm64_music",
            [](bool on) { setPm64Music(on ? 1 : 0); });
  for (const Pm64Switch& s : kPm64Switches) {
    switchRow(s.key, s.label, linked, value(s.key) != 0, s.key, [&s](bool on) {
      setValue(s.key, on ? 1 : 0);
      applied();
    });
  }
  if (linked && !portPresetPm64AskPending()) {
    Buttons all;
    if (all.button(portTrLabel("Turn them all on##yg_pm64_all"))) {
      portPresetPm64Answer(true); // (the Everything Paper Mario 64 switch: enhancement_presets.cpp)
    }
  }
  if (pickersHere()) {
    subheading("Where Paper Cut looks");
    std::vector<std::string> dirs = {portSettingsUserPath(), std::string(portSettingsUserPath()) + "/pm64"};
    if (const char* d = SDL_GetUserFolder(SDL_FOLDER_DOWNLOADS)) {
      dirs.push_back(trimmed(d));
    }
    lookedInList("Put the ROM (.z64, .n64 or .v64) in one of these, and it's listed above to link:", dirs);
  }
  muted(portTr(kPm64About));
  cardEnd();
}

// --- Super Paper Mario ---

// Tippi's Flip to 3D: its row's help (the full page's and the Start menu form's)
constexpr char kFlipNote[] = "With Tippi out, hold {X} to see the room from its side, "
                             "as in Super Paper Mario.";
// the Pixls' battle moves (pixl_moves): its values and its row's help (the full page's and the Start menu form's)
constexpr char kPixlMovesOwn[] = "Own";
constexpr char kPixlMovesTtyd[] = "TTYD";
constexpr char kPixlMovesNote[] = "Own: each Pixl fights with moves of its own. TTYD: with the moves of the "
                                  "partner whose place it takes.";
// (where the Pixls are: the card's lines and the Start menu form's Pixls row's help)
constexpr char kPixlsWithYou[] = "Pixls: %d with you (each can take a partner's place). Party tab > Pixls.";
constexpr char kPixlsJoin[] = "A Pixl joins after its partner, once the partner's lesson is done.";
// (won from their bosses, the default: spm_bosses.cpp's Pixls join, port/include/port/spm.h)
constexpr char kPixlsJoinBoss[] = "A Pixl joins once its partner has and you beat its boss in Star Haven.";
const char* pixlsJoin() {
  return portTr(portSpmPixlJoinByBoss() ? kPixlsJoinBoss : kPixlsJoin);
}
// (Tippi, Tiptron, Goombella: the disc's and the game's own names: "Tiptron never appears")
constexpr char kPixlsTwins[] = "%s and %s both come with %s: switch between them on the Party tab.";

// the Pixls' lines with a save in play (with >= 0): the count, who joins with whom, Tippi's and Tiptron's place;
// UTF-8 in the menu language
std::string pixlsLines(int with) {
  char tippi[64], tiptron[64], host[64], twins[300];
  portTextFromGame(portSpmPixlName(1), tippi, sizeof(tippi));
  portTextFromGame(portSpmPixlName(PORT_SPM_PIXLS), tiptron, sizeof(tiptron));
  portTextFromGame(portSpmPartnerName(portSpmPixlHost(1)), host, sizeof(host));
  std::snprintf(twins, sizeof(twins), "%s", portTrf(kPixlsTwins, tippi, tiptron, host));
  return std::string(portTrf(kPixlsWithYou, with)) + " " + pixlsJoin() + " " + twins;
}

constexpr char kSpmAbout[] =
    "Your own Super Paper Mario: a folder you extracted from your own disc with Dolphin, or an RVZ or WIA file of "
    "it. It's read on this device only; nothing from it is copied, uploaded or shared. A plain .iso or .wbfs file "
    "can't be used: its game data is encrypted.";
constexpr char kPlainHelp[] = "That's a plain disc image (.iso or .wbfs): its game data is encrypted, and Paper Cut "
                              "never decrypts. Convert it with Dolphin first, then pick the new file:";
constexpr char kPlainStep1[] = "1. In Dolphin's game list, right-click Super Paper Mario and choose Convert File...";
constexpr char kPlainStep2[] = "2. Set Format to RVZ and press Convert.";
constexpr char kPlainStep3[] = "3. Here, press Choose an RVZ or WIA file... and pick the .rvz file.";
constexpr char kNotWiiHelp[] =
    "Pick the folder Dolphin extracted (it has files and sys in it), or an RVZ or WIA file.";

void plainHelp() {
  mark(kMarkAct);
  ImGui::SameLine();
  ImGui::TextWrapped("%s", portTr(kPlainHelp));
  ImGui::Indent();
  ImGui::TextWrapped("%s", portTr(kPlainStep1));
  ImGui::TextWrapped("%s", portTr(kPlainStep2));
  ImGui::TextWrapped("%s", portTr(kPlainStep3));
  ImGui::Unindent();
}

[[maybe_unused]] const char* pixlName(int i) { // (the Pixls' picks, once shown here again)
  return i > 0 ? portSpmPixlName(i) : "";
}

void spmCard() {
  cardBegin("Super Paper Mario");
  portSpmLinkWork();
  lookForPlain();
  const bool linked = portSpmLinked() != 0;
  mark(linked ? kMarkOn : kMarkOff);
  ImGui::SameLine();
  if (linked) {
    ImGui::TextWrapped(portTr("Linked: Super Paper Mario (%s, %s)."),
                       portTr(portSpmRegion()[0] != '\0' ? portSpmRegion() : "release unknown"),
                       portTr(portSpmKindName()));
    ImGui::TextDisabled(portTr("%d music tracks, %d models"), portSpmTrackCount(), portSpmModelCount());
  } else {
    ImGui::TextWrapped("%s", portTr("Not linked."));
  }
  // the last try, and help with it
  const char* tried = nullptr;
  const int code = portSpmLinkLastCode(&tried);
  const char* outcome = portSpmLinkOutcome();
  if (outcome[0] != '\0' && code != PORT_SPM_LINKED) {
    mark(code < 0 ? kMarkOff : kMarkMissing);
    ImGui::SameLine();
    ImGui::TextWrapped("%s", portTr(outcome));
    if (tried != nullptr && tried[0] != '\0') {
      muted(nameOf(tried).c_str());
    }
  }
  if (code == WII_DISC_ENCRYPTED) {
    plainHelp();
  } else if (code == WII_DISC_NOT_WII) {
    muted(portTr(kNotWiiHelp));
  }
  Buttons row;
  if (pickersHere() && row.button(portTrLabel("Choose a folder...##yg_spm_folder"))) {
    portSpmLinkPickFolder();
  }
  if (pickersHere() && row.button(portTrLabel("Choose an RVZ or WIA file...##yg_spm_file"))) {
    portSpmLinkPickFile();
  }
  if (linked && row.button(portTrLabel("Unlink##yg_spm_unlink"))) {
    portSpmLinkUnlinkNow();
  }
  for (int i = 0; const char* path = pickersHere() ? portSpmLinkFound(i) : nullptr; i++) {
    if (linked && std::strcmp(path, portSpmSource()) == 0) {
      continue; // (the one linked)
    }
    ImGui::PushID(i);
    if (ImGui::SmallButton(portTrLabel("Link##yg_spm_found"))) {
      portSpmLinkNow(path);
    }
    ImGui::SameLine();
    ImGui::TextWrapped("%s", nameOf(path).c_str());
    ImGui::PopID();
  }
  // a plain image found where Paper Cut looks: why it isn't offered, and what to do (unless just said above)
  if (pickersHere() && !sPlain.empty() && !linked) {
    for (const std::string& p : sPlain) {
      mark(kMarkMissing);
      ImGui::SameLine();
      ImGui::TextWrapped(portTr("Found %s: a plain disc image, which can't be used as it is."), nameOf(p).c_str());
    }
    if (code != WII_DISC_ENCRYPTED) {
      plainHelp();
    }
  }
  subheading("What it unlocks");
  switchRow("spm_music", "Super Paper Mario music", linked, value("spm_music") != 0, "spm_music",
            [](bool on) { portSpmLinkSetMusic(on ? 1 : 0); });
  // the Pixls, one switch for all of them (pixls.cpp): in the field, as the partners, in battle
  switchRow("pixls", "Pixls", linked, value("pixls") != 0, "pixls", [](bool on) {
    setValue("pixls", on ? 1 : 0);
    applied();
  });
  muted(portTr("With the Pixls in the partners' places, each Pixl has abilities of its own. Its moves are set under Pixl moves."));
  if (linked && value("pixls") != 0) {
    // (where they are: "How do I get Pixl partners?"; the count with a save in play)
    if (const int with = portSpmPixlsWithYou(); with >= 0) {
      muted(pixlsLines(with).c_str());
    } else {
      muted(pixlsJoin());
    }
    // Tippi's Flip to 3D (flip3d.cpp; Experimental)
    switchRow("flip_3d", "Flip to 3D", linked, value("flip_3d") != 0, nullptr, [](bool on) {
      setValue("flip_3d", on ? 1 : 0);
      applied();
    }, portExperimental("flip_3d") ? std::string(portTr("On")) + " (" + portTr(PORT_EXPERIMENTAL_WORD) + ")"
                                   : std::string());
    muted(portTr(kFlipNote));
    // the Pixls' battle moves: their own (pixl_<name>_pc.c) or their partner's TTYD ones (pixls.cpp)
    {
      const bool own = value("pixl_moves") != 0;
      if (unlockRow("pixl_moves", kMarkOn, "Pixl moves", portTr(own ? kPixlMovesOwn : kPixlMovesTtyd),
                    own ? "Use TTYD moves" : "Use their own moves")) {
        setValue("pixl_moves", own ? 0 : 1);
        applied();
      }
      muted(portTr(kPixlMovesNote));
    }
  }
  if (pickersHere()) {
    subheading("Where Paper Cut looks");
    lookedInList("An RVZ or WIA file, or a folder named spm_disc, in one of these is listed above to link:", lookedIn());
  }
  muted(portTr(kSpmAbout));
  cardEnd();
}

// --- Paper Mario: Sticker Star (ss_link.cpp; Experimental) ---

constexpr char kSsAbout[] =
    "Your own Paper Mario: Sticker Star: a decrypted .3ds, .cci or .cia file made from your own game, or the RomFS "
    "folder you extracted from it. It's read on this device only; nothing from it is copied, uploaded or shared. An "
    "encrypted file can't be used, and Paper Cut never asks for keys.";
constexpr char kSsFileNote[] = "Pick the decrypted .3ds, .cci or .cia file made from your own game.";
constexpr char kSsFolderNote[] = "Pick the RomFS folder you extracted from your own game.";
constexpr char kSsFoundNote[] = "Your Sticker Star, found on this device. Choose it to link it.";

// pickers: its file and folder pickers and the files found to link (Link Sticker Star, its own page: always, the
// launcher's Settings tab too, as Link Paper Mario 64's and Link Super Paper Mario's pages; on Your games where that
// page has the others', pickersHere)
void ssCard(bool pickers) {
  std::string title = portTr("Paper Mario: Sticker Star");
  if (portExperimental("ss_link")) {
    title += std::string(" (") + portTr(PORT_EXPERIMENTAL_WORD) + ")";
  }
  cardBegin(title.c_str());
  portSsLinkWork();
  const bool linked = portSsLinked() != 0;
  mark(linked ? kMarkOn : kMarkOff);
  ImGui::SameLine();
  if (linked) {
    ImGui::TextWrapped(portTr("Linked: Sticker Star (%s, %s)."),
                       portTr(portSsRegion()[0] != '\0' ? portSsRegion() : "release unknown"),
                       portTr(portSsKindName()));
    ImGui::TextDisabled(portTr("%d music tracks"), portSsTrackCount());
  } else {
    ImGui::TextWrapped("%s", portTr("Not linked."));
  }
  const char* tried = nullptr;
  const int code = portSsLinkLastCode(&tried);
  const char* outcome = portSsLinkOutcome();
  if (outcome[0] != '\0' && code != PORT_SS_LINKED) {
    mark(code < 0 ? kMarkOff : kMarkMissing);
    ImGui::SameLine();
    ImGui::TextWrapped("%s", portTr(outcome));
    if (tried != nullptr && tried[0] != '\0') {
      muted(nameOf(tried).c_str());
    }
  }
  Buttons row;
  if (pickers && row.button(portTrLabel("Choose a .3ds or .cia file...##yg_ss_file"))) {
    portSsLinkPickFile();
  }
  if (pickers && row.button(portTrLabel("Choose a RomFS folder...##yg_ss_folder"))) {
    portSsLinkPickFolder();
  }
  if (linked && row.button(portTrLabel("Unlink##yg_ss_unlink"))) {
    portSsLinkUnlinkNow();
  }
  for (int i = 0; const char* path = pickers ? portSsLinkFound(i) : nullptr; i++) {
    if (linked && std::strcmp(path, portSsSource()) == 0) {
      continue; // (the one linked)
    }
    ImGui::PushID(1000 + i);
    if (ImGui::SmallButton(portTrLabel("Link##yg_ss_found"))) {
      portSsLinkNow(path);
    }
    ImGui::SameLine();
    ImGui::TextWrapped("%s", nameOf(path).c_str());
    ImGui::PopID();
  }
  subheading("What it unlocks");
  switchRow("ss_music", "Sticker Star music", linked, value("ss_music") != 0, "ss_music",
            [](bool on) { portSsLinkSetMusic(on ? 1 : 0); });
  if (pickers) {
    subheading("Where Paper Cut looks");
    lookedInList("A .3ds, .cci or .cia file, or a folder named sticker_star_romfs, in one of these is listed above "
                 "to link:",
                 lookedIn());
  }
  muted(portTr(kSsAbout));
  cardEnd();
}

// --- the Switch remake ---

constexpr char kRemakeAbout[] =
    "The folder you extracted from your own copy of the remake. It must be your own copy, extracted by "
    "you.";
constexpr char kRemakePrivacy[] = "Paper Cut only reads the files there, on this device: nothing is decrypted, "
                                  "copied, shared or downloaded, and packed game files are never opened.";

// tests: $TTYD_REMAKE_PICK with no folder linked yet: the picker pressed once by itself (music.cpp answers it), from
// the page or the Start menu's form, whichever shows first
void autoPickRemake() {
  static bool sAutoPicked = false;
  if (!sAutoPicked && SDL_getenv("TTYD_REMAKE_PICK") != nullptr && portRemakeMusicFolder()[0] == '\0') {
    sAutoPicked = true;
    portRemakeLinkPick();
  }
}

// whether the linked folder has what Remake menus is made from: its ui folder, or the files of either 2D set
// (remake_icons.cpp, remake_ui.cpp: found the same way the sets find them, a picked Android tree too). Not the 3D
// folders (character/pera, map/field): those are Remake characters' and Remake rooms'
bool menusFound(int icons, int ui) {
  return sLook.ui || icons != PORT_REMAKE_PREP_NO_FILES || ui != PORT_REMAKE_PREP_NO_FILES;
}

// Remake menus' row: its switch, and while its 2D art (icons, menus and windows: one part since the 0.6.0 merge) is
// made by itself (remake_art_auto.cpp) how far along that is; a run that stopped says why
void menusRow(bool picked) {
  constexpr const char* kLabel = "Remake menus";
  int iconsDone = 0, iconsTotal = 0, uiDone = 0, uiTotal = 0;
  const int icons = portRemakeIconsPrepState(&iconsDone, &iconsTotal);
  const int ui = portRemakeUiPrepState(&uiDone, &uiTotal);
  static int sSaid = -1; // (tests: the two sets' states, PORT_REMAKE_PREP_*, as they change)
  if (sSaid != icons * 16 + ui) {
    sSaid = icons * 16 + ui;
    std::printf("[your games] remake menus' sets: icons %d, menus and windows %d (ui folder %d)\n", icons, ui,
                int(sLook.ui));
    std::fflush(stdout);
  }
  if (!picked) {
    unlockRow("remake_menus", kMarkOff, kLabel, portTr("Needs the game linked"), nullptr, true, kLabel);
    return;
  }
  if (!menusFound(icons, ui)) {
    unlockRow("remake_menus", kMarkMissing, kLabel, portTr("Not in this folder"), nullptr, true, kLabel);
    return;
  }
  const bool on = value("remake_menus") != 0;
  std::string onText = portTr("On");
  char buf[400];
  const auto busy = [](int s) { return s == PORT_REMAKE_PREP_RUNNING || s == PORT_REMAKE_PREP_NOT_MADE; };
  if (busy(icons) || busy(ui)) {
    const int done = (icons == PORT_REMAKE_PREP_RUNNING ? iconsDone : icons == PORT_REMAKE_PREP_READY ? iconsTotal : 0) +
                     (ui == PORT_REMAKE_PREP_RUNNING ? uiDone : ui == PORT_REMAKE_PREP_READY ? uiTotal : 0);
    std::snprintf(buf, sizeof(buf), portTr("Getting the remake's art ready: %d%%"),
                  done * 100 / std::max(1, iconsTotal + uiTotal));
    onText += std::string(" - ") + buf;
  } else if (icons == PORT_REMAKE_PREP_FAILED || ui == PORT_REMAKE_PREP_FAILED) {
    if (ui == PORT_REMAKE_PREP_FAILED) {
      portRemakeUiPrepNote(buf, sizeof(buf));
    } else {
      portRemakeIconsPrepNote(buf, sizeof(buf));
    }
    onText += std::string(" - ") + buf;
  }
  switchRow("remake_menus", kLabel, true, on, "remake_menus", [](bool v) {
    setValue("remake_menus", v ? 1 : 0);
    applied();
  }, onText);
  // (no Prepare: the sets make themselves, remake_art_auto.cpp, and show once made, the game playing meanwhile)
  if (on && (busy(icons) || busy(ui))) {
    muted(portTr("Made by itself on this device from your folder and your own disc; play on meanwhile."));
  }
}

// HD textures (Settings Plan 2, G5): not the remake's, made from this game's own disc; on the remake's checklist
// so the three "sharper looks" are side by side: its state, and "Prepare (about N min)" in the launcher
void hdRow(bool inGame) {
  if (!portLabOn("hd_textures")) {
    return;
  }
  int made = 0, total = 0, left = -1;
  const int state = portHdPrepareState(&made, &total, &left);
  char buf[200];
  const char* action = nullptr;
  Mark m = kMarkOff;
  switch (state) {
  case PORT_HD_PREP_READY:
    std::snprintf(buf, sizeof(buf), portTr("Ready: %d textures."), made);
    m = kMarkOn;
    break;
  case PORT_HD_PREP_RUNNING:
    if (left >= 0) {
      std::snprintf(buf, sizeof(buf), portTr("Preparing: %d of %d, about %d min left"), made, total, left);
    } else {
      std::snprintf(buf, sizeof(buf), portTr("Preparing: %d of %d"), made, total);
    }
    m = kMarkAct;
    break;
  case PORT_HD_PREP_NOT_MADE:
    std::snprintf(buf, sizeof(buf), "%s", portTr("Needs only your disc"));
    m = kMarkAct;
    {
      // (in the game too: each texture shows as soon as it is made, hd_textures.cpp)
      static char sPrepare[120];
      std::snprintf(sPrepare, sizeof(sPrepare), portTr("Prepare (about %d min)"), portHdPrepareEstimate());
      action = sPrepare; // (already in the menu language: portTrLabel finds no line for it and keeps it)
    }
    (void)inGame;
    break;
  default:
    std::snprintf(buf, sizeof(buf), "%s", portTr("Off - needs only your disc"));
    break;
  }
  if (unlockRow("hd_textures", m, "HD textures", buf, action, true, "HD textures")) {
    portHdPrepareStart();
  }
}

void remakeCard(bool inGame) {
  cardBegin("The remake");
  autoPickRemake();
  portRemakeLinkTake(0);
  lookAtRemake(false);
  PortRemakeCheck c;
  portRemakeMusicCheck(&c);
  const char* folder = portRemakeMusicFolder();
  std::string missing;
  bool addRight = false;
  const char* diagnosis = remakeDiagnosis(missing, addRight);
  const bool picked = folder[0] != '\0';
  mark(!picked ? kMarkOff : diagnosis == kAllThere || diagnosis == nullptr ? kMarkOn : kMarkAct);
  ImGui::SameLine();
  if (picked) {
    ImGui::TextWrapped(portTr("Folder: %s"), folder);
  } else {
    ImGui::TextWrapped("%s", portTr("Not linked."));
  }
  if (diagnosis != nullptr) {
    if (diagnosis == kMissing) {
      ImGui::TextWrapped(portTr(kMissing), missing.c_str());
    } else {
      ImGui::TextWrapped("%s", portTr(diagnosis));
    }
    if (addRight) {
      muted(portTr(kRightFolder));
    }
  }
  if (const char* error = portRemakeLinkPickError(); error[0] != '\0') {
    ImGui::TextWrapped("%s", error);
  }
  Buttons row;
  if (pickersHere() &&
      row.button(portTrLabel(picked ? "Pick another folder...##yg_remake_pick" : "Pick the remake's folder...##yg_remake_pick"))) {
    portRemakeLinkPick();
  }
  if (picked && row.button(portTrLabel("Look again##yg_remake_look"))) {
    portRemakeMusicLookAgainLater([](void*, int) { lookAtRemake(true); }); // (its stage while a large folder is read)
  }
  if (picked && row.button(portTrLabel("Forget the folder##yg_remake_forget"))) {
    portRemakeMusicSetFolder(nullptr);
  }
  subheading("What it unlocks");
  // (Settings Plan 2, G5: a checklist, each with Go there; which "remake" needs what: the rules need nothing, the
  // look, icons and music need the folder, HD textures need only this game's own disc)
  muted(portTr("The remake's rules need nothing linked. Its look, icons and music need your remake folder."));
  {
    int total = 0;
    const int on = portRemakeRulesOn(&total);
    char buf[120];
    std::snprintf(buf, sizeof(buf), portTr("Needs nothing - %d of %d on"), on, total);
    unlockRow("remake_rules", on > 0 ? kMarkOn : kMarkOff, "Remake rules", buf, nullptr, true,
              "Remake rules"); // (the Remake page's one choice, remake_rules_merge.cpp)
  }
  // the music
  if (c.playable > 0 && c.state == PORT_REMAKE_OK) {
    char buf[200];
    std::snprintf(buf, sizeof(buf), portTr("%d music files, %d of the game's tracks matched"), c.playable, c.matched);
    const bool on = portRemakeLinkMusicUse() != 0;
    std::string state = std::string(portTr(on ? "On" : "Off")) + " - " + buf;
    if (unlockRow("remake_music", on ? kMarkOn : kMarkOff, "Remake music", state, on ? "Turn off" : "Turn on",
                  lockedWhy("remake_music") == nullptr, "Remake music")) {
      portRemakeLinkSetMusicUse(on ? 0 : 1);
    }
  } else {
    unlockRow("remake_music", picked ? kMarkMissing : kMarkOff, "Remake music",
              picked ? portTr(portRemakeLinkStatus()) : portTr("Needs the game linked"), nullptr, true,
              "Remake music");
  }
  // the remake look in three (remake_look.cpp): its characters and enemies; its menus and 2D art; its rooms. On here
  // is Auto for the characters and the rooms (Graphics has their other levels and Custom); the 3D parts read
  // character/pera and map/field, from the next room; the menus their ui files (menusRow)
  static const char* const kIds[] = {"remake_look", "remake_menus", "remake_rooms"};
  static const char* const kLabels[] = {"Remake characters", "Remake menus", "Remake rooms"};
  static const char* const kLabs[] = {"remake_models", "remake_icons", "remake_maps"};
  for (int part = 0; part < 3; part++) {
    const char* id = kIds[part];
    const char* label = kLabels[part];
    if (!portLabOn(kLabs[part])) {
      continue;
    }
    if (part == 1) {
      menusRow(picked);
    } else if (!picked) {
      unlockRow(id, kMarkOff, label, portTr("Needs the game linked"), nullptr, true, label);
    } else if ((!sLook.pera && !sLook.field) || sLook.content) {
      unlockRow(id, kMarkMissing, label, portTr("Not in this folder"), nullptr, true, label);
    } else if (part == 0) {
      switchRow(id, label, true, value("remake_look") != 0, "remake_look", [](bool on) {
        setValue("remake_look", on ? 1 : 0); // (1: Auto)
        applied();
      });
    } else {
      switchRow(id, label, true, value("remake_rooms") != 0, "remake_rooms", [](bool on) {
        setValue("remake_rooms", on ? 1 : 0); // (1: Auto)
        applied();
      });
    }
  }
  hdRow(inGame);
  if (pickersHere()) {
    subheading("Where Paper Cut looks");
    lookedInList("With no folder picked, Paper Cut uses this one when it's there:",
                 {std::string(portSettingsUserPath()) + "/remake_music"});
  }
  muted(portTr(kRemakeAbout));
  muted(portTr(kRemakePrivacy));
  cardEnd();
}

void section(int inGame) {
  ImGui::TextWrapped("%s", portTr("Link your own copies of other Paper Mario games to bring their partners, music "
                                  "and looks into this one. Each is read on this device only; nothing from it is "
                                  "uploaded or shared."));
  // tests: $TTYD_SPM_PICK: the file picker pressed once by itself (spm_link.cpp answers it)
  static bool sAutoSpm = false;
  if (!sAutoSpm && SDL_getenv("TTYD_SPM_PICK") != nullptr) {
    sAutoSpm = true;
    portSpmLinkPickFile();
  }
  pm64Card();
  if (portLabOn("spm_link")) {
    spmCard();
  }
  if (portLabOn("ss_link")) {
    ssCard(pickersHere());
  }
  if (portLabOn("remake_music")) {
    remakeCard(inGame != 0);
  }
  // a US game: the European disc's English corrections (European text fixes, eu_text.cpp)
  if (std::strcmp(PORT_GAME_ID, "G8ME01") == 0) {
    muted(portEuTextLinked()
              ? portTr("Your European disc is in your games: its English corrections are under Language > "
                       "European text fixes.")
              : portTr("Have the European release? Add your own European disc here to use its English corrections "
                       "(European text fixes, under Language)."));
  }
}

// --- the Start menu's form (the game's own menu and font) ---

enum {
  kRowPm64Heading = 1, kRowPm64State, kRowPm64Pick, kRowPm64Unlink, kRowPm64Music,
  kRowSpmHeading = 20, kRowSpmState, kRowSpmOutcome, kRowSpmFolder, kRowSpmFile, kRowSpmUnlink, kRowSpmMusic,
  kRowSpmPixl, kRowSpmPixlBattle, kRowSpmParty, kRowSpmFlip, kRowSpmPixlMoves,
  kRowRemakeHeading = 40, kRowRemakeState, kRowRemakeFound, kRowRemakePick, kRowRemakeLook, kRowRemakeMusic,
  kRowRemakeModels, kRowRemakeMaps, kRowRemake2d, kRowRemakeRules, kRowHd, kRowRemakeMenus,
  kRowPm64Switch = 60,  // + kPm64Switches' index
  kRowPm64Found = 100, // + i
  kRowSpmFound = 120,  // + i
  kRowSsHeading = 140, kRowSsState, kRowSsOutcome, kRowSsFile, kRowSsFolder, kRowSsMusic, kRowSsUnlink,
  kRowSsFound = 160, // + i
};

constexpr char kSwitchNote[] = "Turns it on or off. It needs that game linked.";
constexpr char kNeedsLink[] = "Link that game first: its own rows are above.";
constexpr char kRulesNote[] =
    "The remake's rules need nothing linked: they are on the Remake rules page. {A}: go there.";
constexpr char kHdNote[] = "HD textures are made from this game's own disc, not the remake's: prepared in the "
                           "launcher. {A}: go to them in Graphics.";
constexpr char k2dNote[] =
    "The remake's icons, menus and windows are made by themselves from your folder, on this device, while you play. "
    "They show once they are ready.";

// the game's font: plain ASCII only (a < would start a tag; UTF-8 shows as other letters)
void gameText(const std::string& in, char* out, size_t size) {
  portTextForGame(in.c_str(), out, size);
}

// text portTrGame made (the game's encoding already: Latin-1, or the JP release's Shift-JIS) as it is; gameText
// read it as UTF-8 and dropped de/fr accents ("Verkn?pft", "Li? (?tats-Unis)": J2 #4)
void gameTextAsIs(const std::string& in, char* out, size_t size) {
  std::snprintf(out, size, "%s", in.c_str());
}

int formRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 40) {
    return 0;
  }
  // Paper Mario 64
  portPm64LinkPoll();
  const int v = portPm64Linked();
  const bool pm64 = v != PM64_NONE;
  out[n++] = portPauseRow("Paper Mario 64", nullptr, nullptr, kRowPm64Heading, PORT_PAUSE_ROW_HEADING);
  out[n] = portPauseRow("Your Paper Mario ROM", kPm64About, pm64 ? nullptr : "Not linked", kRowPm64State);
  if (pm64) {
    std::snprintf(out[n].value, sizeof(out[n].value), "Paper Mario (%s)", portTrGame(portPm64VersionName(v)));
  }
  n++;
  out[n++] = portPauseRow(pm64 ? "Link another ROM..." : "Choose your Paper Mario ROM...",
                          "Opens the system's file picker. Or put the ROM in Paper Cut's user folder or in "
                          "Downloads: it's listed below, to link with {A}.",
                          nullptr, kRowPm64Pick);
  for (int i = 0; i < 4; i++) {
    const char* path = portPm64LinkFound(i);
    if (path == nullptr) {
      break;
    }
    PortPauseRow r = portPauseRow(nullptr, "A ROM file found in the user folder or Downloads: {A} links it.", "Link",
                                  kRowPm64Found + i);
    gameText(nameOf(path), r.text, sizeof(r.text));
    out[n++] = r;
  }
  out[n++] = portPauseRow("Paper Mario 64 music", kSwitchNote, value("pm64_music") != 0 ? "On" : "Off",
                          kRowPm64Music, pm64 ? 0u : unsigned(PORT_PAUSE_ROW_DIM));
  for (int i = 0; i < int(sizeof(kPm64Switches) / sizeof(kPm64Switches[0])); i++) {
    out[n++] = portPauseRow(kPm64Switches[i].label, kSwitchNote, value(kPm64Switches[i].key) != 0 ? "On" : "Off",
                            kRowPm64Switch + i, pm64 ? 0u : unsigned(PORT_PAUSE_ROW_DIM));
  }
  if (pm64) {
    out[n++] = portPauseRow("Unlink", "Deletes the cache made from the ROM; the Paper Mario 64 settings wait until "
                                      "a ROM is linked again.",
                            nullptr, kRowPm64Unlink, PORT_PAUSE_ROW_CONFIRM);
  }
  // Super Paper Mario
  if (portLabOn("spm_link") && n < max - 15) {
    portSpmLinkWork();
    const bool spm = portSpmLinked() != 0;
    out[n++] = portPauseRow("Super Paper Mario", nullptr, nullptr, kRowSpmHeading, PORT_PAUSE_ROW_HEADING);
    out[n] = portPauseRow("Your Super Paper Mario", kSpmAbout, spm ? nullptr : "Not linked", kRowSpmState);
    if (spm) {
      std::string s = portTrGame("Linked");
      if (portSpmRegion()[0] != '\0') {
        s += std::string(" (") + portTrGame(portSpmRegion()) + ")";
      }
      gameTextAsIs(s, out[n].value, sizeof(out[n].value));
    }
    n++;
    const int code = portSpmLinkLastCode(nullptr);
    if (portSpmLinkOutcome()[0] != '\0' && code != PORT_SPM_LINKED) {
      // (the refusal; its row's help box: the Dolphin steps for a plain image)
      PortPauseRow r = portPauseRow(nullptr,
                                    code == WII_DISC_ENCRYPTED ? kPlainHelp : code == WII_DISC_NOT_WII ? kNotWiiHelp
                                                                                                     : nullptr,
                                    nullptr, kRowSpmOutcome);
      gameTextAsIs(portTrGame(portSpmLinkOutcome()), r.text, sizeof(r.text));
      out[n++] = r;
    }
    out[n++] = portPauseRow("Choose a folder...", "Pick the folder Dolphin extracted from your disc.", nullptr,
                            kRowSpmFolder);
    out[n++] = portPauseRow("Choose an RVZ or WIA file...", "Pick an RVZ or WIA file of your disc.", nullptr,
                            kRowSpmFile);
    for (int i = 0; i < 4; i++) {
      const char* path = portSpmLinkFound(i);
      if (path == nullptr) {
        break;
      }
      if (spm && std::strcmp(path, portSpmSource()) == 0) {
        continue;
      }
      PortPauseRow r = portPauseRow("Link", "Your Super Paper Mario, found on this device. Choose it to link it.",
                                    nullptr, kRowSpmFound + i);
      gameText(nameOf(path), r.value, sizeof(r.value));
      out[n++] = r;
    }
    const unsigned dim = spm ? 0u : unsigned(PORT_PAUSE_ROW_DIM);
    out[n++] = portPauseRow("Super Paper Mario music", kSwitchNote, value("spm_music") != 0 ? "On" : "Off",
                            kRowSpmMusic, dim);
    // (the Pixls: one switch for all of them, pixls.cpp)
    {
      // (on, with a save in play: how many are with the player and where to switch)
      static char sPixlsNote[400];
      const int with = spm && value("pixls") != 0 ? portSpmPixlsWithYou() : -1;
      if (with >= 0) {
        std::snprintf(sPixlsNote, sizeof(sPixlsNote), "%s", pixlsLines(with).c_str());
      }
      out[n++] = portPauseRow("Pixls", with >= 0 ? sPixlsNote : kSwitchNote, value("pixls") != 0 ? "On" : "Off",
                              kRowSpmParty, dim | (with >= 0 ? unsigned(PORT_PAUSE_ROW_NOTE_MADE) : 0u));
      if (spm && value("pixls") != 0) {
        out[n++] = portPauseRow("Flip to 3D", kFlipNote, value("flip_3d") != 0 ? "On" : "Off", kRowSpmFlip,
                             portExperimental("flip_3d") ? PORT_PAUSE_ROW_EXPERIMENTAL : 0u);
        out[n++] = portPauseRow("Pixl moves", kPixlMovesNote,
                                value("pixl_moves") != 0 ? kPixlMovesOwn : kPixlMovesTtyd, kRowSpmPixlMoves);
      }
    }
    if (spm) {
      out[n++] = portPauseRow("Unlink", "Paper Cut stops reading it. Nothing in it changes.", nullptr, kRowSpmUnlink,
                              PORT_PAUSE_ROW_CONFIRM);
    }
  }
  // the Switch remake
  if (portLabOn("remake_music") && n < max - 10) {
    autoPickRemake();
    portRemakeLinkTake(1);
    lookAtRemake(false);
    const char* folder = portRemakeMusicFolder();
    const bool picked = folder[0] != '\0';
    out[n++] = portPauseRow("The remake", nullptr, nullptr, kRowRemakeHeading, PORT_PAUSE_ROW_HEADING);
    PortPauseRow where = portPauseRow("Your remake folder", kRemakeAbout, picked ? nullptr : "Not linked",
                                      kRowRemakeState);
    if (picked) {
      const std::string name = nameOf(folder);
      gameText(name.size() > 28 ? "..." + name.substr(name.size() - 25) : name, where.value, sizeof(where.value));
    }
    out[n++] = where;
    std::string missing;
    bool addRight = false;
    const char* diagnosis = remakeDiagnosis(missing, addRight);
    if (diagnosis != nullptr) {
      PortPauseRow r = portPauseRow("What was found", diagnosis == kMissing || addRight ? kRightFolder : diagnosis,
                                    diagnosis == kAllThere ? "All of it" : "Not the right folder", kRowRemakeFound,
                                    diagnosis == kAllThere ? 0u : unsigned(PORT_PAUSE_ROW_DIM));
      out[n++] = r;
    }
    out[n++] = portPauseRow(picked ? "Pick another folder..." : "Pick the remake's folder...", kRemakeAbout, nullptr,
                            kRowRemakePick);
    {
      // (Settings Plan 2, G5: the checklist's first line: the rules need nothing; {A} goes to them)
      int total = 0;
      const int on = portRemakeRulesOn(&total);
      PortPauseRow r = portPauseRow("Remake rules", kRulesNote, nullptr, kRowRemakeRules);
      std::snprintf(r.value, sizeof(r.value), "%d/%d", on, total);
      out[n++] = r;
    }
    if (picked) {
      out[n++] = portPauseRow("Look again", "Looks at the folder again, for files added since.", nullptr,
                              kRowRemakeLook);
    }
    PortRemakeCheck c;
    portRemakeMusicCheck(&c);
    const bool music = c.state == PORT_REMAKE_OK;
    out[n++] = portPauseRow("Remake music", kSwitchNote, portRemakeLinkMusicUse() != 0 ? "On" : "Off",
                            kRowRemakeMusic, music ? 0u : unsigned(PORT_PAUSE_ROW_DIM));
    // (the remake look in three: remake_look.cpp; On here is Auto for the characters and the rooms)
    out[n++] = portPauseRow("Remake characters", kSwitchNote, value("remake_look") != 0 ? "On" : "Off",
                            kRowRemakeModels, sLook.pera || sLook.field ? 0u : unsigned(PORT_PAUSE_ROW_DIM));
    out[n++] = portPauseRow("Remake menus", kSwitchNote, value("remake_menus") != 0 ? "On" : "Off",
                            kRowRemakeMenus,
                            menusFound(portRemakeIconsPrepState(nullptr, nullptr),
                                       portRemakeUiPrepState(nullptr, nullptr))
                                ? 0u
                                : unsigned(PORT_PAUSE_ROW_DIM));
    if (portLabOn("remake_maps")) {
      out[n++] = portPauseRow("Remake rooms", kSwitchNote, value("remake_rooms") != 0 ? "On" : "Off", kRowRemakeMaps,
                              sLook.pera || sLook.field ? 0u : unsigned(PORT_PAUSE_ROW_DIM));
    }
    if (portLabOn("remake_icons")) {
      const int icons = portRemakeIconsPrepState(nullptr, nullptr);
      const int ui = portRemakeUiPrepState(nullptr, nullptr);
      const bool ready = icons == PORT_REMAKE_PREP_READY && ui == PORT_REMAKE_PREP_READY;
      const bool none = icons == PORT_REMAKE_PREP_NO_FILES && ui == PORT_REMAKE_PREP_NO_FILES;
      out[n++] = portPauseRow("Remake 2D art", k2dNote,
                              !picked ? "Not linked" : ready ? "Ready" : none ? "Not in this folder" : "Getting ready",
                              kRowRemake2d, ready ? 0u : unsigned(PORT_PAUSE_ROW_DIM));
    }
  }
  // HD textures (G5): this game's own disc, beside the remake's looks; {A} goes to them
  if (portLabOn("hd_textures") && n < max - 1) {
    const int hd = portHdPrepareState(nullptr, nullptr, nullptr);
    out[n++] = portPauseRow("HD textures", kHdNote,
                            hd == PORT_HD_PREP_READY     ? "Ready"
                            : hd == PORT_HD_PREP_RUNNING ? "Preparing"
                            : hd == PORT_HD_PREP_OFF     ? "Off"
                                                         : "Needs Prepare",
                            kRowHd);
  }
  return n;
}

const char* formAct(int id, int dir) {
  const bool pm64 = portPm64Linked() != PM64_NONE;
  const bool spm = portSpmLinked() != 0;
  // the switches (left, right or A)
  if (id == kRowPm64Music ||
      (id >= kRowPm64Switch && id < kRowPm64Switch + int(sizeof(kPm64Switches) / sizeof(kPm64Switches[0])))) {
    if (!pm64) {
      return kNeedsLink;
    }
    const char* key = id == kRowPm64Music ? "pm64_music" : kPm64Switches[id - kRowPm64Switch].key;
    if (const char* why = lockedWhy(key)) {
      return why;
    }
    if (id == kRowPm64Music) {
      setPm64Music(value(key) != 0 ? 0 : 1);
    } else {
      setValue(key, value(key) != 0 ? 0 : 1);
      applied();
    }
    return nullptr;
  }
  if (id == kRowSsMusic) {
    if (portSsLinked() == 0) {
      return kNeedsLink;
    }
    if (const char* why = lockedWhy("ss_music")) {
      return why;
    }
    portSsLinkSetMusic(value("ss_music") != 0 ? 0 : 1);
    std::printf("[ss] Sticker Star music: %s (the Start menu)\n", value("ss_music") != 0 ? "on" : "off");
    std::fflush(stdout);
    return nullptr;
  }
  if (id == kRowSpmFlip) {
    setValue("flip_3d", value("flip_3d") != 0 ? 0 : 1);
    applied();
    return nullptr;
  }
  if (id == kRowSpmPixlMoves) { // (two values: left, right or A each switch them)
    setValue("pixl_moves", value("pixl_moves") != 0 ? 0 : 1);
    applied();
    return nullptr;
  }
  if (id == kRowSpmMusic || id == kRowSpmParty) {
    if (!spm) {
      return kNeedsLink;
    }
    if (id == kRowSpmMusic) {
      portSpmLinkSetMusic(value("spm_music") != 0 ? 0 : 1);
      std::printf("[spm] Super Paper Mario music: %s (the Start menu)\n", value("spm_music") != 0 ? "on" : "off");
      std::fflush(stdout);
      return nullptr;
    }
    if (const char* why = lockedWhy("pixls")) { // (the Pixls' one switch, pixls.cpp)
      return why;
    }
    setValue("pixls", value("pixls") != 0 ? 0 : 1);
    applied();
    return nullptr;
  }
  if (id == kRowRemakeMusic || id == kRowRemakeModels || id == kRowRemakeMaps || id == kRowRemakeMenus) {
    if (id == kRowRemakeMusic) {
      PortRemakeCheck c;
      portRemakeMusicCheck(&c);
      if (c.state != PORT_REMAKE_OK) {
        return portRemakeLinkStatus();
      }
      portRemakeLinkSetMusicUse(portRemakeLinkMusicUse() != 0 ? 0 : 1);
      return nullptr;
    }
    if (!sLook.pera && !sLook.field) {
      return "Not in this folder: the right folder has sound, ui, character and map in it.";
    }
    // (remake_look.cpp keeps the characters and the rooms in step; 1 is Auto for those two)
    const char* key = id == kRowRemakeMaps ? "remake_rooms" : id == kRowRemakeMenus ? "remake_menus" : "remake_look";
    setValue(key, value(key) != 0 ? 0 : 1);
    applied();
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  switch (id) {
  case kRowPm64Pick:
    portPm64LinkPick();
    return nullptr;
  case kRowPm64Unlink:
    portPm64LinkUnlinkNow();
    return nullptr;
  case kRowSpmFolder:
    portSpmLinkPickFolder();
    return nullptr;
  case kRowSpmFile:
    portSpmLinkPickFile();
    return nullptr;
  case kRowSpmUnlink:
    portSpmLinkUnlinkNow();
    return nullptr;
  case kRowSsFile:
    portSsLinkPickFile();
    return nullptr;
  case kRowSsFolder:
    portSsLinkPickFolder();
    return nullptr;
  case kRowSsUnlink:
    portSsLinkUnlinkNow();
    return nullptr;
  case kRowSpmOutcome: {
    const int code = portSpmLinkLastCode(nullptr);
    return code == WII_DISC_ENCRYPTED ? kPlainStep1 : nullptr;
  }
  case kRowRemakePick:
    portRemakeLinkPick();
    return portRemakeLinkPickError()[0] != '\0' ? "Couldn't open the folder picker." : nullptr;
  case kRowRemakeLook:
    portRemakeMusicLookAgainLater([](void*, int) { lookAtRemake(true); }); // (its stage while a large folder is read)
    return nullptr;
  case kRowRemake2d:
    return k2dNote;
  case kRowRemakeRules:
    portPauseSettingsGoTo("Remake", "Remake rules");
    return nullptr;
  case kRowHd:
    portPauseSettingsGoTo("Graphics", "HD textures");
    return nullptr;
  default:
    break;
  }
  if (id >= kRowPm64Found && id < kRowPm64Found + 4) {
    if (const char* path = portPm64LinkFound(id - kRowPm64Found)) {
      portPm64LinkQueue(path);
    }
  } else if (id >= kRowSpmFound && id < kRowSpmFound + 4) {
    if (const char* path = portSpmLinkFound(id - kRowSpmFound)) {
      portSpmLinkNow(path);
    }
  } else if (id >= kRowSsFound && id < kRowSsFound + 4) {
    if (const char* path = portSsLinkFound(id - kRowSsFound)) {
      portSsLinkNow(path);
    }
  }
  return nullptr;
}

// --- Paper Mario: Sticker Star's link (Experimental; ss_link.cpp's doors): a page of its own, Games and mods >
// Sticker Star, beside its features' switches. The card on the settings page, the rows in the Start menu. ---

void ssSection(int) {
  ssCard(true);
}

int ssFormRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 12) {
    return 0;
  }
  portSsLinkWork();
  const bool ss = portSsLinked() != 0;
  out[n] = portPauseRow("Your Sticker Star", kSsAbout, ss ? nullptr : "Not linked", kRowSsState);
  if (ss) {
    std::string s = portTrGame("Linked");
    if (portSsRegion()[0] != '\0') {
      s += std::string(" (") + portTrGame(portSsRegion()) + ")";
    }
    gameTextAsIs(s, out[n].value, sizeof(out[n].value));
  }
  n++;
  if (portSsLinkOutcome()[0] != '\0' && portSsLinkLastCode(nullptr) != PORT_SS_LINKED) {
    PortPauseRow r = portPauseRow(nullptr, nullptr, nullptr, kRowSsOutcome);
    gameTextAsIs(portTrGame(portSsLinkOutcome()), r.text, sizeof(r.text));
    out[n++] = r;
  }
  out[n++] = portPauseRow("Choose a .3ds or .cia file...", kSsFileNote, nullptr, kRowSsFile);
  out[n++] = portPauseRow("Choose a RomFS folder...", kSsFolderNote, nullptr, kRowSsFolder);
  for (int i = 0; i < 4; i++) {
    const char* path = portSsLinkFound(i);
    if (path == nullptr) {
      break;
    }
    if (ss && std::strcmp(path, portSsSource()) == 0) {
      continue;
    }
    PortPauseRow r = portPauseRow("Link", kSsFoundNote, nullptr, kRowSsFound + i);
    gameText(nameOf(path), r.value, sizeof(r.value));
    out[n++] = r;
  }
  out[n++] = portPauseRow("Sticker Star music", kSwitchNote, value("ss_music") != 0 ? "On" : "Off", kRowSsMusic,
                          ss ? 0u : unsigned(PORT_PAUSE_ROW_DIM));
  if (ss) {
    out[n++] = portPauseRow("Unlink", "Paper Cut stops reading it. Nothing in it changes.", nullptr, kRowSsUnlink,
                            PORT_PAUSE_ROW_CONFIRM);
  }
  return n;
}

const PortPauseForm kForm = {"Enhancements", kSection, formRows, formAct, PORT_PAUSE_FORM_OWN};
// (its rows act as the page's: formAct knows their ids)
const PortPauseForm kSsForm = {"Enhancements", "Link Sticker Star", ssFormRows, formAct, PORT_PAUSE_FORM_OWN};

const bool kRegistered = [] {
  portSettingsAddSection("Enhancements", kSection,
                         "Your own Paper Mario ROM, Super Paper Mario and the remake's folder: link them here, see "
                         "what each one unlocks, and get help when a pick can't be used.",
                         0, section,
                         "your games link paper mario 64 pm64 rom n64 super paper mario spm wii dolphin rvz wia iso "
                         "wbfs switch remake folder romfs extracted music partners pixls");
  portPauseAddForm(&kForm);
  portSettingsAddSection("Enhancements", "Link Sticker Star", kSsAbout, 0, ssSection,
                         "sticker star 3ds cia cci romfs decrypted link music soundtrack kersti");
  portPauseAddForm(&kSsForm);
  return true;
}();

} // namespace

extern "C" void portYourGamesOpen(void) {
  if (gPortLauncherShown) {
    portSettingsShowTab(kPage);
  } else {
    portSettingsOpenAt(kPage);
  }
}

extern "C" void portYourGamesSectionLead(const char* section) {
  if (!pickersHere() && std::strcmp(section, kSection) == 0) {
    muted(portTr("Link or change your games on the Play page."));
  }
}

extern "C" void portYourGamesPointer(const char* id) {
  if (!portLabOn("your_games")) {
    return;
  }
  ImGui::Spacing();
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("Your games has all your linked games on one page, with what each one unlocks."));
  ImGui::PopStyleColor();
  const std::string label = std::string(portTr("Open Your games")) + "##yg_open_" + id;
  if (ImGui::SmallButton(label.c_str())) {
    portYourGamesOpen();
  }
}

// --- Add a game (port/include/port/your_games.h): one door for all four, each known by what is in it ---

namespace {

// the first bytes of a file (a content:// URI too: SDL opens those); false if it can't be read
bool readHead(const char* path, unsigned char* out, size_t n, size_t* got) {
  SDL_IOStream* io = SDL_IOFromFile(path, "rb");
  if (io == nullptr) {
    return false;
  }
  *got = SDL_ReadIO(io, out, n);
  SDL_CloseIO(io);
  return true;
}

unsigned be32At(const unsigned char* p) {
  return unsigned(p[0]) << 24 | unsigned(p[1]) << 16 | unsigned(p[2]) << 8 | unsigned(p[3]);
}

// the remake's folders (lookAtRemake's: sound, ui, character, map) in path or its romfs: the most found, whether one
// of the two only the remake has (ui, character) is among them, and whether it is the remake's own layout: all four,
// and in them what its features read (the paper characters, character/pera, or the icons, ui/icon/icon.bntx.zst, and
// the rooms, map/field), so a mod that copies a few of its folder names isn't taken for it
int remakeFolders(const std::string& path, bool* own, bool* whole) {
  int best = 0;
  *own = false;
  *whole = false;
  for (const std::string& at : {path, path + "/romfs"}) {
    const bool ui = isDir(at + "/ui"), character = isDir(at + "/character");
    const int hits = int(isDir(at + "/sound")) + int(ui) + int(character) + int(isDir(at + "/map"));
    if (hits > best) {
      best = hits;
      *own = ui || character;
      *whole = hits == 4 && (isDir(at + "/character/pera") || isFile(at + "/ui/icon/icon.bntx.zst")) &&
               isDir(at + "/map/field");
    }
  }
  return best;
}

#ifdef __ANDROID__
// a folder picked with Android's own picker (a content:// tree: no path, nothing above it): what remakeFolders finds
// in a folder, from the tree's listing (each file's path under it); spm: a Super Paper Mario file's name in it (a
// Dolphin folder's sys/boot.bin or rel/relF.bin), so the remake's large tree is listed once, never opened as a disc
int remakeTreeFolders(const char* tree, bool* own, bool* whole, bool* spm) {
  *own = false;
  *whole = false;
  *spm = false;
  char* list = portAndroidListTree(tree);
  if (list == nullptr) {
    return 0;
  }
  char* kept = strdup(list); // (the remake's: handed to its link, so the tree isn't listed twice)
  enum { kSound, kUi, kCharacter, kMap, kPera, kIcon, kField, kChecks };
  static const char* const kUnder[kChecks] = {"sound/", "ui/", "character/", "map/", "character/pera/",
                                              "ui/icon/icon.bntx.zst", "map/field/"};
  bool has[2][kChecks] = {};
  for (char* line = list; *line != '\0';) {
    char* nl = std::strchr(line, '\n');
    if (nl != nullptr) {
      *nl = '\0';
    }
    const char* rel = std::strchr(line, '\t');
    rel = rel != nullptr ? std::strchr(rel + 1, '\t') : nullptr; // (the third column: its path under the tree)
    if (rel != nullptr) {
      rel++;
      *spm = *spm || std::strcmp(rel, "sys/boot.bin") == 0 || std::strcmp(rel, "rel/relF.bin") == 0 ||
             std::strstr(rel, "/sys/boot.bin") != nullptr || std::strstr(rel, "/rel/relF.bin") != nullptr;
      for (int root = 0; root < 2; root++) {
        const char* at = rel;
        if (root == 1) {
          if (std::strncmp(rel, "romfs/", 6) != 0) {
            continue;
          }
          at = rel + 6;
        }
        for (int k = 0; k < kChecks; k++) {
          has[root][k] = has[root][k] || std::strncmp(at, kUnder[k], std::strlen(kUnder[k])) == 0;
        }
      }
    }
    if (nl == nullptr) {
      break;
    }
    line = nl + 1;
  }
  std::free(list);
  int best = 0;
  for (const bool* h : has) {
    const int hits = int(h[kSound]) + int(h[kUi]) + int(h[kCharacter]) + int(h[kMap]);
    if (hits > best) {
      best = hits;
      *own = h[kUi] || h[kCharacter];
      *whole = hits == 4 && (h[kPera] || h[kIcon]) && h[kField];
    }
  }
  if (*whole && !*spm) {
    portRemakeTreeAdopt(tree, kept);
  } else {
    std::free(kept);
  }
  return best;
}
#endif

const char* spmRegionOf(const char* id) {
  switch (id[3]) {
  case 'E':
    return "US";
  case 'P':
    return "Europe";
  case 'J':
    return "Japan";
  case 'K':
    return "Korea";
  default:
    return "";
  }
}

std::string sAddSaid;  // the last Add's sentence, translated
int sAddState = -1;    // 1 done, 0 not, 2 working; -1 none
bool sAddPm64 = false; // a Paper Mario 64 ROM being read and linked (said once it's done)
int sAddPm64Version = 0;
unsigned sAddPm64Generation = 0; // (the link's count before: a refusal leaves it, so an older link isn't taken for this)

void say(const char* text, int state) {
  sAddSaid = text;
  sAddState = state;
  std::printf("[add a game] said: %s\n", text);
  std::fflush(stdout);
}

} // namespace

extern "C" int portYourGamesIdentify(const char* path, PortGameFound* out) {
  PortGameFound none{};
  if (out == nullptr) {
    out = &none;
  }
  *out = PortGameFound{};
  if (path == nullptr || path[0] == '\0') {
    return PORT_GAME_NONE;
  }
  const std::string p = trimmed(path);
#ifdef __ANDROID__
  if (contentUri(path) && std::strstr(path, "/tree/") != nullptr) {
    // a folder picked with Android's picker (the launcher's A folder...): as a folder below, from its listing
    bool own = false;
    bool whole = false;
    bool spm = false;
    const int hits = remakeTreeFolders(path, &own, &whole, &spm);
    if (spm && portSpmIsCandidate(path)) {
      out->kind = PORT_GAME_SPM;
    } else if (whole) {
      out->kind = PORT_GAME_REMAKE;
    } else if (hits >= 1 && own) {
      out->partial = 1;
    }
    return out->kind;
  }
#endif
  if (isDir(p)) {
    // a folder: Super Paper Mario as Dolphin extracted it (its sys/boot.bin's ID, else a file every release has),
    // else the remake's extracted files
    if (portSpmIsCandidate(p.c_str())) {
      out->kind = PORT_GAME_SPM;
      return out->kind;
    }
    bool own = false;
    bool whole = false;
    const int hits = remakeFolders(p, &own, &whole);
    if (whole) {
      out->kind = PORT_GAME_REMAKE;
    } else if (hits >= 1 && own) {
      out->partial = 1;
    }
    return out->kind;
  }
  unsigned char head[0x220] = {};
  size_t got = 0;
  if (!readHead(path, head, sizeof(head), &got) || got < 0x40) {
    return PORT_GAME_NONE;
  }
  // an N64 ROM in any byte order: its header's game code (NMQ: Paper Mario), put in the big-endian order first
  if (const int order = portPm64RomOrder(head); order != PM64_ORDER_NONE) {
    unsigned char h[0x40];
    std::memcpy(h, head, sizeof(h));
    for (size_t i = 0; order != PM64_ORDER_Z64 && i + 3 < sizeof(h); i += 4) {
      if (order == PM64_ORDER_V64) {
        std::swap(h[i], h[i + 1]);
        std::swap(h[i + 2], h[i + 3]);
      } else {
        std::swap(h[i], h[i + 3]);
        std::swap(h[i + 1], h[i + 2]);
      }
    }
    out->n64 = 1;
    out->pm64 = portPm64RomHeaderVersion(h, sizeof(h));
    if (out->pm64 != PM64_NONE) {
      out->kind = PORT_GAME_PM64;
      std::snprintf(out->id, sizeof(out->id), "%.4s", reinterpret_cast<const char*>(h + 0x3B));
    }
    return out->kind;
  }
  // a GameCube disc of the game (any image the disc list reads: .iso, .gcm, .ciso, .gcz, .rvz...), probed as the
  // launcher probes its discs
  if (const PortVersionInfo* v = portAuroraProbeDiscBanner(path, nullptr, nullptr)) {
    out->kind = PORT_GAME_TTYD;
    out->ttyd = v;
    std::snprintf(out->id, sizeof(out->id), "%.6s", v->id);
    return out->kind;
  }
  if (be32At(head + 0x1C) == 0xC2339F3Du && std::memcmp(head, "G8M", 3) == 0) {
    out->kind = PORT_GAME_TTYD; // (a release this build doesn't know: the list says so)
    std::snprintf(out->id, sizeof(out->id), "%.6s", reinterpret_cast<const char*>(head));
    return out->kind;
  }
  // a Wii disc: a plain image's header (not encrypted: its ID only, the rest never read), a .wbfs's at 0x200
  const bool wbfs = std::memcmp(head, "WBFS", 4) == 0;
  const unsigned char* disc = wbfs ? head + 0x200 : head;
  if ((wbfs || be32At(head + 0x18) == 0x5D1C9EA3u) && std::memcmp(disc, "R8P", 3) == 0) {
    out->kind = PORT_GAME_SPM;
    out->plain = 1;
    std::snprintf(out->id, sizeof(out->id), "%.6s", reinterpret_cast<const char*>(disc));
    return out->kind;
  }
  // an RVZ or WIA file (Dolphin's, its partition decrypted already): opened by the link's own reader for its ID
  if ((std::memcmp(head, "RVZ\x01", 4) == 0 || std::memcmp(head, "WIA\x01", 4) == 0) && portSpmIsCandidate(path)) {
    out->kind = PORT_GAME_SPM;
    return out->kind;
  }
  return PORT_GAME_NONE;
}

namespace {

// An Add whose reading takes a while (a folder: Android's picker lists all of a tree; Super Paper Mario's link, the
// remake's files): behind the link's stage (port/include/port/link_wait.h), at the next frame, the window drawing
// all along. Its sentence once it's done.
struct AddJob {
  std::string path;
  int kind = PORT_GAME_NONE;
  PortGameFound found{};
  bool looked = false; // identified already (a file); else the folder is looked at in the work
  bool same = false;   // Super Paper Mario: the one linked already
  bool cancelled = false;
};

// what was found, logged and said (a Paper Mario 64 ROM: its reading queued, said once it's done)
void announce(const AddJob& j) {
  const char* path = j.path.c_str();
  const PortGameFound& f = j.found;
  const int kind = j.kind;
  std::printf("[add a game] %s: %s%s%s\n", path,
              kind == PORT_GAME_TTYD     ? "Paper Mario: The Thousand-Year Door"
              : kind == PORT_GAME_SPM    ? (f.plain ? "Super Paper Mario (a plain image)" : "Super Paper Mario")
              : kind == PORT_GAME_PM64   ? "Paper Mario 64"
              : kind == PORT_GAME_REMAKE ? "the remake's folder"
              : f.partial                ? "part of the remake's files"
              : f.n64                    ? "an N64 ROM, not Paper Mario 64"
                                         : "not one of the games",
              f.id[0] ? " " : "", f.id);
  std::fflush(stdout);
  sAddPm64 = false;
  switch (kind) {
  case PORT_GAME_TTYD:
    if (f.ttyd != nullptr) {
      say(portTrf("Found Paper Mario: The Thousand-Year Door (%s). It's in your discs.", portTr(f.ttyd->label)), 1);
    } else {
      say(portTrf("Found Paper Mario: The Thousand-Year Door (%s), a release Paper Cut doesn't know.", f.id), 0);
    }
    break;
  case PORT_GAME_SPM: {
    if (f.plain) {
      say(portTrf("Found Super Paper Mario (%s) as a plain disc image (.iso or .wbfs): its game data is encrypted, "
                  "and Paper Cut never decrypts. In Dolphin, right-click it, choose Convert File..., set Format to "
                  "RVZ, then add the .rvz file.",
                  portTr(spmRegionOf(f.id))),
          0);
      break;
    }
    if (portSpmLinked() && (j.same || portSpmLinkLastCode(nullptr) == PORT_SPM_LINKED)) {
      say(portTrf("Found Super Paper Mario (%s). Linked.",
                  portTr(portSpmRegion()[0] != '\0' ? portSpmRegion() : "release unknown")),
          1);
    } else {
      say(portTrf("Found Super Paper Mario, but it didn't link: %s", portTr(portSpmLinkOutcome())), 0);
    }
    break;
  }
  case PORT_GAME_PM64:
    portPm64LinkQueue(path); // (read on a thread: portYourGamesAddMessage says how it went)
    sAddPm64 = true;
    sAddPm64Version = f.pm64;
    sAddPm64Generation = portPm64Generation();
    sAddSaid = portTr("Reading the Paper Mario 64 ROM...");
    sAddState = 2;
    break;
  case PORT_GAME_REMAKE:
    say(portTr("Found the remake's files. Linked."), 1);
    break;
  default:
    if (f.partial) {
      say(portTr("Found some of the remake's files, but not the folder they're all in. Add the folder with sound, ui, "
                 "character and map in it."),
          0);
    } else if (f.n64) {
      say(portTr("That's an N64 ROM, but not Paper Mario 64. Only an unmodified Paper Mario ROM links."), 0);
    } else {
      say(portTr("This isn't one of the games Paper Cut can use. Add a disc image of Paper Mario: The Thousand-Year "
                 "Door, Super Paper Mario (RVZ, WIA or a folder Dolphin extracted), a Paper Mario 64 ROM, or the "
                 "folder extracted from the remake."),
          0);
    }
    break;
  }
}

// the link's thread: the folder looked at (its listing: Cancel stops it), then linked by its own link's code
void addWork(void* user) {
  AddJob& j = *static_cast<AddJob*>(user);
  if (!j.looked) {
    j.kind = portYourGamesIdentify(j.path.c_str(), &j.found);
    if (portLinkCancelled()) {
      j.cancelled = true;
      return;
    }
  }
  portLinkSetCancellable(0); // (a link half made is never left: from here it finishes)
  if (j.kind == PORT_GAME_SPM && !j.found.plain) {
    portLinkSetWhat("Linking Super Paper Mario");
    j.same = portSpmLinked() && trimmed(j.path) == trimmed(portSpmSource());
    if (!j.same) {
      portSpmLinkNow(j.path.c_str());
    }
  } else if (j.kind == PORT_GAME_REMAKE) {
    portLinkSetWhat("Linking the remake's files");
    portRemakeMusicSetFolder(trimmed(j.path).c_str()); // (the one folder every remake feature reads: music.cpp)
  }
}

// back on the frame's thread: what it was, said
void addDone(void* user, int) {
  AddJob* j = static_cast<AddJob*>(user);
  if (j->cancelled) {
    std::printf("[add a game] %s: cancelled while it was looked at\n", j->path.c_str());
    std::fflush(stdout);
    say(portTr("Cancelled. Nothing was linked."), 0);
  } else {
    announce(*j);
  }
  delete j;
}

} // namespace

extern "C" int portYourGamesAdd(const char* path) {
  AddJob* j = new AddJob;
  j->path = path != nullptr ? path : "";
  const std::string p = trimmed(j->path);
  const bool folder = (contentUri(path) && std::strstr(path, "/tree/") != nullptr) || (!p.empty() && isDir(p));
  if (!folder) {
    // a file: known from its first bytes at once; only linking Super Paper Mario takes a while
    j->kind = portYourGamesIdentify(path, &j->found);
    j->looked = true;
    if (!((j->kind == PORT_GAME_SPM && !j->found.plain) || j->kind == PORT_GAME_REMAKE)) {
      announce(*j);
      const int kind = j->kind;
      delete j;
      return kind;
    }
  }
  sAddPm64 = false;
  say(portTr(folder ? "Looking at the folder..." : "Linking Super Paper Mario..."), 2);
  const int kind = folder ? PORT_GAME_PENDING : j->kind;
  portLinkLater(folder ? "Looking at the folder" : "Linking Super Paper Mario", addWork, addDone, j, folder ? 1 : 0);
  return kind;
}

extern "C" const char* portYourGamesAddMessage(int* state) {
  if (sAddPm64) {
    (void)portPm64LinkPoll();
    if (!portPm64LinkBusy()) {
      sAddPm64 = false;
      const int v = portPm64Linked();
      if (v != PM64_NONE && portPm64Generation() != sAddPm64Generation) { // (linked by this Add, not before it)
        say(portTrf("Found Paper Mario 64 (%s). Linked.", portTr(portPm64VersionName(v))), 1);
      } else {
        const std::string why = portPm64LinkMessage(); // (portTrf's buffer is reused below)
        say(portTrf("Found Paper Mario 64 (%s), but it didn't link: %s", portTr(portPm64VersionName(sAddPm64Version)),
                    why.c_str()),
            0);
      }
    }
  }
  if (state != nullptr) {
    *state = sAddState;
  }
  return sAddSaid.c_str();
}

extern "C" void portYourGamesAddClear(void) {
  if (!sAddPm64) {
    sAddSaid.clear();
    sAddState = -1;
  }
}
