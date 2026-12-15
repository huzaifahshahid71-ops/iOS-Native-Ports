// The launcher: the screen before the game, when no disc was given on the
// command line (port/src/aurora/disc_aurora.c). It keeps a library of the
// player's disc images (library.txt in the user folder), names each one's
// version (port/include/port/versions.h), and plays the chosen one: in this
// executable if it is this build's version, else by starting the executable
// of its version beside this one (ttyd-<short>, which then skips the
// launcher). A phone's app (since 0.7.0 one app for every version, the
// universal APK and IPA) carries every version's game as a library of its own
// and loads one per process: another version's disc starts the app again on
// that version's library (Android: at once; iOS: the app closes and the player
// opens it again). A single-version phone build shows the others' discs as not
// playable here. The settings' tabs (settings_ui.cpp) are here too, for what
// applies at start.
#include "port/achievements.h"
#include "port/art_recipe.h"
#include "port/aurora_pc.h"
#include "port/display.h"
#include "port/gpu_driver.h" // (PORT_GPU_DRIVERS: the About tab's notice)
#include "port/hd_textures.h"
#include "port/labs.h"
#include "port/remake_elf.h"
#include "port/remake_music.h"
#include "port/spm.h"
#include "port/your_games.h"
#include "port/pad_keyboard.h"
#include "port/online.h"
#include "port/online_ice.h"
#include "port/online_menu.h"
#include "port/pm64.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/sticker_star.h"
#include "port/together.h"
#include "port/save_convert.h"
#include "port/save_files.h"
#include "port/cardsave_pc.h"
#include "port/save_transfer.h"
#include "port/tr.h"
#include "port/versions.h"
#include "port/labs.h"
#include "port/spm.h"
#include "port/remake_music.h"
#include "port/your_games.h"
#include "settings_ui.h"
#include "../archipelago/ttyd_ap.h" // portApLauncherFrame
#include "mod_browse.h"
#include "mod_manager.h" // modmgr::install (a modded disc made a mod: Make it a mod)
#include "enhancement_presets.h"
#include "port/update_check.h"
#include "port/resume.h"
#include "port/restart.h"
#include "port/launcher_back.h"
#include "port/mem_guard.h"
#include "port/remake_icons.h" // (portRemakeArtFrame)
#include "port/flight.h"
#include "launcher_stage.h"
#include "launcher_style.h"
#include "launcher_brand.h"
#include "launcher_look.h"
#include "launcher_pixls.h"
#include "launcher_popup.h"
#include "launcher_shot.h"
#include "launcher_onboard.h"
#include "launcher_first_run.h"

#include <SDL3/SDL.h>
#include "file_util.h"
#include <aurora/aurora.h>
#include <imgui.h>
#include <imgui_internal.h> // FocusItem
#include "port/menu_buttons.h"
#include "port/offscreen.h" // portOpenUrl (the About page's Discord)
extern "C" void portBindingsLauncherFrame(void); // features/bindings.cpp
extern "C" void portWatchdogFrame(void);         // crash_pc.c (port/platform.h, C only)
extern "C" int portBindingsAsking(void);        // (the same: a key or button asked for)

#include <algorithm>
#include <cctype>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <mutex>
#include <string>
#include <vector>

#ifdef __APPLE__
#include <TargetConditionals.h>
#endif
#if defined(__APPLE__) && TARGET_OS_IPHONE
#define LAUNCHER_ONE_VERSION 1 // an app can't start another program: one game library per process
#include "port/ios_pc.h" // the Documents folder, remembered paths
#endif
#ifdef __ANDROID__
#define LAUNCHER_ONE_VERSION 1 // one game library per process (port/android/universal)
#include "port/android_pc.h"
#endif
#include "port/gpu_start.h"

extern "C" int portOnlinePeekInvite(char* out, size_t size); // invite.cpp
extern "C" int portOnlineTakeInvite(char* out, size_t size);
// the mod manager (port/settings/features/mods_manager.cpp): its tab, and what goes over the launcher
// (files dragged in, safe mode's offer); true: show the Mods tab
void portModManagerLauncherTab(float scale, bool stacked);
// the player's translations (port/settings/features/translations.cpp)
void portTranslationsLauncherDraw(float scale);
void portTranslationsLauncherDrawParts(float scale, int parts, float choiceW); // (1 the choice, 2 the rest)
bool portTranslationsLauncherBusy(); // (a patch being added: its progress, its name)
bool portTranslationsTakePicked(const char* path);
std::string portTranslationsCredits();
bool portModManagerLauncherFront(float scale);
bool portModManagerLauncherBack(); // the Mods tab's back: a question it asks taken back first (true: it was)
extern "C" void portSettingsShowTab(const char* tab); // settings_ui.cpp: the Settings tab's page shown next
extern "C" int portSettingsLauncherBack(void); // (the same: the Settings tab's back, a search cleared first)
extern "C" int portConsoleAccurateLockedValue(unsigned flags, const int* value); // console_accurate.cpp

namespace {

struct Disc {
  std::string path;
  std::string name; // the file's name, as the list shows it
  const PortVersionInfo* version = nullptr; // nullptr: unreadable or not the game
  bool exists = true;
  // its banner (the picture a GameCube's menu shows for it), read from the disc when it's probed
  std::vector<unsigned char> bannerPixels; // 96x32 RGBA8, until its picture is made
  bool hasBanner = false;
  // its picture, 3:1 as the banner but large (pictureOf), made at its first draw; each texture half the size
  // of the one before, down to the banner's, so a small row draws one near its own size
  struct Level {
    ImTextureID tex{};
    int w = 0, h = 0;
  };
  std::vector<Level> picture;
  bool pictureTried = false;
  // its code files (main.dol, rel/*.rel) against its release's (codeCheck): -1 not checked yet, -2 can't tell,
  // else how many differ (a modded disc: its code changes don't all run in Paper Cut)
  int codeDiffer = -1;
  int codeFiles = 0;
};

std::string sUserDir; // the user folder (the art cache the disc pictures are made into)

struct Launcher {
  std::string libraryFile;
  std::string lastFile;
  std::vector<Disc> discs;
  int selected = -1;
  std::string status;  // the last problem, shown under the list
  std::string result;  // set when a disc of this version is chosen
  bool pad = false;        // a controller in use: its buttons shown, the focus outline kept up
  bool focusList = true;   // put the focus on the selected disc (or the Add button) this frame
  int tab = 0;             // the tab shown (Play, Settings, Mods, About: kTab*)
  int wantTab = -1;        // a tab asked for with the shoulder buttons
  std::string userPath;    // the user folder (the game look's art cache)
  float pm64H = 0.f;       // the Paper Mario 64 entry's height last frame (the disc list leaves it room)
  bool pm64Focus = false;  // a ROM just linked from the entry: the focus to its Settings button
  // the Play tab's footlights (drawFootlights)
  float barH = 0.f;        // the bar's content height last frame
  float langH = 0.f;       // the language card's content height last frame (the spotlight leaves it room)
  float discButtonsH = 0.f; // the disc wing's buttons' height last frame (the list leaves them room)
  bool discWingTop = false; // a disc just added: the disc wing back at its top (its list in sight)
  bool discWingSmall = false; // the disc wing short of room (a small window): its heading small, Your games' alike
  int wantSection = -1;    // a section's first item focused this frame (kSection*: LT/RT, F6, X, Ctrl+L)
  int section = 0;         // the section the focus was last in
  int modAsk = -1;         // the modded disc whose notice card is up (Make it a mod, Play anyway, Back), or -1
  int modAskThen = 0;      // what Play anyway does then (kModThen*)
};

enum { kModThenBar, kModThenPlay, kModThenContinue }; // Play anyway: the bar's play button's, Play, Continue

// the Play tab's parts, in the order LT/RT (F6 on a keyboard) step through them
enum { kSectionBar, kSectionDiscs, kSectionOffer, kSectionGames, kSectionLanguage, kSectionCount }; // (kSectionOffer: the co-op offer, only while it is up)

enum { kTabPlay, kTabSettings, kTabMods, kTabAbout, kTabCount }; // (no Multiplayer tab: the game's own page)
enum PadButton { kConfirm, kBack, kTop, kStart, kShoulders, kTriggers, kLeftFace }; // (a controller's buttons, padGlyph)

// The controller in use, for its buttons' names and the confirm button:
// Nintendo controllers confirm with A on the right (east), the others with the
// bottom button (south).
SDL_GamepadType padType() {
  // $TTYD_LAUNCHER_PAD (tests, screenshots): xbox, ps or switch, as if that controller were in use
  static const char* test = SDL_getenv("TTYD_LAUNCHER_PAD");
  if (test != nullptr) {
    return std::strcmp(test, "ps") == 0       ? SDL_GAMEPAD_TYPE_PS5
           : std::strcmp(test, "switch") == 0 ? SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO
                                              : SDL_GAMEPAD_TYPE_XBOXONE;
  }
  // the controller in hand (the last one pressed: menu_buttons.cpp)
  const unsigned id = portMenuPadId();
  return id != 0 ? SDL_GetGamepadTypeForID(static_cast<SDL_JoystickID>(id)) : SDL_GAMEPAD_TYPE_STANDARD;
}

bool nintendoPad(SDL_GamepadType type) {
  return type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO || type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT ||
         type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT || type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR;
}

bool playstationPad(SDL_GamepadType type) {
  return type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5;
}

// A controller's button pressed: controller mode; the mouse moved or clicked:
// pointer mode. Keyboard keys leave it as it is. A press (a tap, a click) that ends controller mode does so only
// the frame after it is let go: pointer mode changes the page's layout (the controller's prompts under it go, every
// page grows into their room), and changed under the finger the press's release missed what it pressed
void updateInputMode(Launcher& l) {
  ImGuiIO& io = ImGui::GetIO();
  static bool sPointerDue = false; // (pointer mode, once the press that asked for it is over)
  for (int k = ImGuiKey_GamepadStart; k <= ImGuiKey_GamepadRStickDown; k++) {
    if (ImGui::IsKeyPressed(static_cast<ImGuiKey>(k), false)) {
      l.pad = true;
      sPointerDue = false;
      break;
    }
  }
  bool released = false;
  for (int b = 0; b < ImGuiMouseButton_COUNT; b++) {
    released = released || ImGui::IsMouseReleased(b);
  }
  if (l.pad && (io.MouseDelta.x != 0.f || io.MouseDelta.y != 0.f || ImGui::IsAnyMouseDown())) {
    sPointerDue = true;
  }
  if (sPointerDue && !ImGui::IsAnyMouseDown() && !released) {
    l.pad = false;
    sPointerDue = false;
    static const bool sTell = SDL_getenv("TTYD_LAUNCHER_INPUT") != nullptr;
    if (sTell) {
      std::printf("[launcher] pointer mode\n"); // (tests)
      std::fflush(stdout);
    }
  }
  if (l.pad) {
    ImGui::SetNavCursorVisible(true);
  }
}

std::string fileName(const std::string& path) {
  const size_t slash = path.find_last_of("/\\");
  return slash == std::string::npos ? path : path.substr(slash + 1);
}

std::string readFile(const std::string& path) {
  size_t size = 0;
  void* data = SDL_LoadFile(path.c_str(), &size);
  if (data == nullptr) {
    return {};
  }
  std::string text(static_cast<const char*>(data), size);
  SDL_free(data);
  return text;
}

// A disc's path as library.txt and last_disc.txt keep it, and back (file_util.h: iOS's container moves)
std::string storedPath(const std::string& path) { return portfile::storePath(path); }
std::string resolvedPath(const std::string& stored) { return portfile::resolvePath(stored); }

void writeFile(const std::string& path, const std::string& text) {
  if (!portfile::writeAll(path, text.data(), text.size())) {
    std::fprintf(stderr, "launcher: could not write %s: %s\n", path.c_str(), SDL_GetError());
  }
}

void probe(Disc& d) {
  SDL_PathInfo info;
#ifdef __ANDROID__
  // the file picker's content:// URI: no path stat() can see, and often no file name in it
  if (PORT_ANDROID_IS_CONTENT_URI(d.path.c_str())) {
    char name[512];
    d.exists = portAndroidContentInfo(d.path.c_str(), name, sizeof(name), nullptr) != 0;
    d.name = d.exists && name[0] != '\0' ? std::string(name) : fileName(d.path);
  } else
#endif
  {
    d.exists = SDL_GetPathInfo(d.path.c_str(), &info) && info.type == SDL_PATHTYPE_FILE;
    d.name = fileName(d.path);
  }
  d.version = nullptr;
  d.codeDiffer = -1; // (checked again when it is chosen: codeCheck)
  d.hasBanner = false;
  d.picture.clear(); // (made again at its next draw: launcherTexture gives back the same textures)
  d.pictureTried = false;
  if (d.exists) {
    int has = 0;
    d.bannerPixels.assign(96 * 32 * 4, 0);
    d.version = portAuroraProbeDiscBanner(d.path.c_str(), d.bannerPixels.data(), &has);
    d.hasBanner = has != 0;
    if (!d.hasBanner) {
      d.bannerPixels.clear();
    }
  }
}

// An RGBA8 picture halved (each texel the mean of four, weighted by their alpha)
std::vector<unsigned char> halve(const std::vector<unsigned char>& px, int w, int h) {
  const int hw = w / 2, hh = h / 2;
  std::vector<unsigned char> out(static_cast<size_t>(hw) * hh * 4);
  for (int y = 0; y < hh; y++) {
    for (int x = 0; x < hw; x++) {
      unsigned sum[4] = {0, 0, 0, 0};
      for (int k = 0; k < 4; k++) {
        const unsigned char* p = &px[(static_cast<size_t>(y * 2 + (k >> 1)) * w + x * 2 + (k & 1)) * 4];
        for (int c = 0; c < 3; c++) {
          sum[c] += p[c] * p[3];
        }
        sum[3] += p[3];
      }
      unsigned char* o = &out[(static_cast<size_t>(y) * hw + x) * 4];
      for (int c = 0; c < 3; c++) {
        o[c] = static_cast<unsigned char>(sum[3] != 0 ? (sum[c] + sum[3] / 2) / sum[3] : 0);
      }
      o[3] = static_cast<unsigned char>((sum[3] + 2) / 4);
    }
  }
  return out;
}

// A disc's picture: on a release's disc, the large one launcher_disc.recipe makes from its title screen (the key
// art and the logo, 840x280) into the art cache; else (a demo, $TTYD_ART=off, a disc it can't be made from) its
// banner taken up 4x with the game's texture filter (upscale_aurora.c), not stretched from 96x32 as it was
void makePicture(Disc& d) {
  d.pictureTried = true;
  std::vector<unsigned char> px;
  int w = 0, h = 0;
  const char* source = nullptr;
  if (d.version != nullptr && d.version->ported && !sUserDir.empty() &&
      portArtMakeFolder(sUserDir.c_str(), d.path.c_str(), "art/launcher_disc/") > 0) {
    const std::string file = sUserDir + "/art_cache/" + d.version->id + "/art/launcher_disc/title_" + d.version->id + ".png";
    if (SDL_Surface* s = SDL_LoadPNG(file.c_str()); s != nullptr) {
      if (SDL_Surface* rgba = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32); rgba != nullptr) {
        if (rgba->w >= 96 && rgba->h >= 32) {
          w = rgba->w;
          h = rgba->h;
          px.resize(static_cast<size_t>(w) * h * 4);
          for (int y = 0; y < h; y++) {
            std::memcpy(&px[static_cast<size_t>(y) * w * 4], static_cast<const unsigned char*>(rgba->pixels) + y * rgba->pitch,
                        static_cast<size_t>(w) * 4);
          }
          source = "the title's art";
        }
        SDL_DestroySurface(rgba);
      }
      SDL_DestroySurface(s);
    }
  }
  if (px.empty() && d.hasBanner && d.bannerPixels.size() == 96 * 32 * 4) {
    w = 96 * 4;
    h = 32 * 4;
    px.resize(static_cast<size_t>(w) * h * 4);
    portUpscaleRgba(d.bannerPixels.data(), 96, 32, 4, px.data());
    source = "the banner upscaled";
  }
  d.bannerPixels.clear();
  d.bannerPixels.shrink_to_fit();
  const char* id = d.version != nullptr ? d.version->version : "?";
  if (px.empty()) {
    std::printf("[launcher] disc picture %s: none (no banner)\n", id);
    return;
  }
  std::printf("[launcher] disc picture %s: %s %dx%d (the banner is 96x32)\n", id, source, w, h);
  std::fflush(stdout);
  for (;;) {
    d.picture.push_back({launcherTexture(w, h, px.data()), w, h});
    if (w / 2 < 96 || h / 2 < 32) {
      break;
    }
    px = halve(px, w, h);
    w /= 2;
    h /= 2;
  }
}

// A disc's picture for drawing drawnW wide (in pixels): the smallest that is no narrower, made at its first draw
ImTextureID pictureOf(Disc& d, float drawnW) {
  if (!d.pictureTried) {
    makePicture(d);
  }
  if (d.picture.empty()) {
    return ImTextureID{};
  }
  const Disc::Level* best = &d.picture.front();
  for (const Disc::Level& lv : d.picture) {
    if (static_cast<float>(lv.w) >= drawnW) {
      best = &lv;
    }
  }
  return best->tex;
}

// a version's region for its tag: JP, US or EU
const char* regionOf(const PortVersionInfo* v) {
  if (v == nullptr) {
    return "?";
  }
  return v->version[3] == 'J' ? "JP" : v->version[3] == 'P' ? "EU" : "US";
}

// The game look's art from disc i (made from it now if it isn't in the art cache yet)
void lookArt(Launcher& l, int i) {
  if (i >= 0 && i < static_cast<int>(l.discs.size()) && l.discs[i].version != nullptr) {
    launcherLookArt(l.userPath.c_str(), l.discs[i].version->id, l.discs[i].path.c_str());
  }
}

void save(const Launcher& l) {
  std::string text;
  for (const Disc& d : l.discs) {
    text += storedPath(d.path) + "\n";
  }
  writeFile(l.libraryFile, text);
}

// index of path in the library, adding it (probed) if it's new
int add(Launcher& l, const std::string& path) {
  for (size_t i = 0; i < l.discs.size(); i++) {
    if (l.discs[i].path == path) {
      return static_cast<int>(i);
    }
  }
  Disc d;
  d.path = path;
  probe(d);
  l.discs.push_back(d);
  save(l);
  return static_cast<int>(l.discs.size()) - 1;
}

// ---- Modded discs: a disc image whose code files (main.dol, rel/*.rel) aren't its release's ----
// Paper Cut runs its own build of the game's code, never the disc's, so a modded disc's code changes (Hero Mode's
// battles, items, scripts) don't run: only its other files (text, art, music, maps) show, over the original
// gameplay. Said once a disc (a card: Make it a mod, Play anyway, Back), when it is added or first played, Skip the launcher on
// or off; and always under its picture. What was found, and whether it was answered, is kept in disc_code.txt in the user folder: one line a
// disc image, "size<TAB>modified<TAB>differ<TAB>files<TAB>answered<TAB>path" (the path as library.txt keeps it).
struct DiscCodeLine {
  uint64_t size = 0;
  int64_t modified = 0;
  int differ = 0, files = 0;
  bool answered = false;
  std::string path;
};

std::string discCodeFile(const Launcher& l) { return l.userPath + "/disc_code.txt"; }

std::vector<DiscCodeLine> readDiscCode(const Launcher& l) {
  std::vector<DiscCodeLine> out;
  const std::string text = readFile(discCodeFile(l));
  size_t at = 0;
  while (at < text.size()) {
    const size_t end = std::min(text.find('\n', at), text.size());
    std::string line = text.substr(at, end - at);
    at = end + 1;
    while (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    std::vector<std::string> f;
    size_t s = 0;
    for (int k = 0; k < 5; k++) {
      const size_t tab = line.find('\t', s);
      if (tab == std::string::npos) {
        break;
      }
      f.push_back(line.substr(s, tab - s));
      s = tab + 1;
    }
    if (f.size() != 5 || s >= line.size()) {
      continue;
    }
    DiscCodeLine c;
    c.size = std::strtoull(f[0].c_str(), nullptr, 10);
    c.modified = std::strtoll(f[1].c_str(), nullptr, 10);
    c.differ = std::atoi(f[2].c_str());
    c.files = std::atoi(f[3].c_str());
    c.answered = f[4] == "1";
    c.path = line.substr(s);
    out.push_back(c);
  }
  return out;
}

void writeDiscCode(const Launcher& l, const std::vector<DiscCodeLine>& lines) {
  std::string text;
  for (const DiscCodeLine& c : lines) {
    text += std::to_string(c.size) + "\t" + std::to_string(c.modified) + "\t" + std::to_string(c.differ) + "\t" +
            std::to_string(c.files) + "\t" + (c.answered ? "1" : "0") + "\t" + c.path + "\n";
  }
  writeFile(discCodeFile(l), text);
}

// the file's size and modified time (0 where they can't be seen: an Android content URI)
void discStat(const Disc& d, uint64_t& size, int64_t& modified) {
  size = 0;
  modified = 0;
  portfile::pickedInfo(d.path, &size); // (a content:// URI's size too: file_util.h)
  SDL_PathInfo info;
  if (SDL_GetPathInfo(d.path.c_str(), &info)) { // not a picked path: the modified time only
    modified = static_cast<int64_t>(info.modify_time);
  }
}

// Disc i's code files checked against its release's (once: then from disc_code.txt while the file is unchanged)
void codeCheck(Launcher& l, int i) {
  if (i < 0 || i >= static_cast<int>(l.discs.size())) {
    return;
  }
  Disc& d = l.discs[i];
  if (d.codeDiffer != -1) {
    return;
  }
  if (!d.exists || d.version == nullptr) {
    d.codeDiffer = -2;
    return;
  }
  uint64_t size = 0;
  int64_t modified = 0;
  discStat(d, size, modified);
  const std::string key = storedPath(d.path);
  std::vector<DiscCodeLine> lines = readDiscCode(l);
  for (const DiscCodeLine& c : lines) {
    if (c.path == key && c.size == size && c.modified == modified) {
      d.codeDiffer = c.differ;
      d.codeFiles = c.files;
      return;
    }
  }
  PortDiscCode code;
  if (!portAuroraDiscCode(d.path.c_str(), &code)) {
    d.codeDiffer = -2;
    std::printf("[launcher] disc code %s: can't tell (not read, or not a known release)\n", d.name.c_str());
    std::fflush(stdout);
    return;
  }
  d.codeDiffer = code.differ;
  d.codeFiles = code.files;
  std::printf("[launcher] disc code %s (%s): %d of %d code files differ from the release's (main.dol %s, %d "
              "RELs)%s\n",
              d.name.c_str(), code.id, code.differ, code.files, code.dol ? "differs" : "the same", code.rels,
              code.differ > 0 ? ": a modded disc, its code changes don't run in Paper Cut" : "");
  std::fflush(stdout);
  bool answered = false;
  lines.erase(std::remove_if(lines.begin(), lines.end(),
                             [&](const DiscCodeLine& c) {
                               answered = answered || (c.path == key && c.answered && c.differ == code.differ);
                               return c.path == key;
                             }),
              lines.end());
  DiscCodeLine c;
  c.size = size;
  c.modified = modified;
  c.differ = code.differ;
  c.files = code.files;
  c.answered = answered && code.differ > 0;
  c.path = key;
  lines.push_back(c);
  writeDiscCode(l, lines);
}

// disc i's notice answered (Make it a mod, Play anyway): never asked again while the file is unchanged
bool modAnswered(const Launcher& l, int i) {
  const std::string key = storedPath(l.discs[i].path);
  for (const DiscCodeLine& c : readDiscCode(l)) {
    if (c.path == key && c.answered) {
      return true;
    }
  }
  return false;
}
void modAnswer(Launcher& l, int i) {
  const std::string key = storedPath(l.discs[i].path);
  std::vector<DiscCodeLine> lines = readDiscCode(l);
  for (DiscCodeLine& c : lines) {
    if (c.path == key) {
      c.answered = true;
    }
  }
  writeDiscCode(l, lines);
  l.modAsk = -1;
}

// a modded disc's note (under its picture, in its details): "" for any other
std::string modNote(const Disc& d) {
  if (d.codeDiffer <= 0) {
    return {};
  }
  return portTr("This disc is modded. Its text, art, music and maps play, but its code changes don't run.");
}

// Before disc i plays (then: what Play anyway does after): a modded disc's notice not answered yet takes the bar
// instead, and true
bool modNoticeDue(Launcher& l, int i, int then) {
  codeCheck(l, i);
  if (l.discs[i].codeDiffer <= 0 || modAnswered(l, i)) {
    return false;
  }
  if (l.modAsk != i) {
    std::printf("[launcher] modded disc notice: %s (%d code files differ)\n", l.discs[i].name.c_str(),
                l.discs[i].codeDiffer);
    std::fflush(stdout);
  }
  l.modAsk = i;
  l.modAskThen = then;
  l.wantSection = kSectionBar; // (a controller's focus on its first button)
  return true;
}

// A disc image picked (or opened): in the list, chosen, its art made for the game look; a modded one's notice
void addDisc(Launcher& l, const char* path) {
  l.selected = add(l, path);
  l.status.clear();
  l.focusList = true;
  l.discWingTop = true;
  lookArt(l, l.selected);
  launcherSound(LauncherSound::Select);
  modNoticeDue(l, l.selected, kModThenBar);
}

// A file or folder picked or dropped with Add a game (or a test's): known by what is in it
// (portYourGamesAdd, your_games.cpp): a disc of the game goes in the list; Super Paper Mario, a Paper Mario 64 ROM
// and the remake's folder are linked by their own links' code; anything else is said not to be one of them (the
// Play tab says how it went). A translation patch (by its name, as before) is added under the language.
void takePicked(Launcher& l, const char* path) {
  if (portTranslationsTakePicked(path)) { // a translation patch: added under the language (translations.cpp)
    l.status.clear();
    portYourGamesAddClear();
    launcherSound(LauncherSound::Select);
    return;
  }
  const int kind = portYourGamesAdd(path);
  l.status.clear();
  if (kind == PORT_GAME_TTYD) {
    addDisc(l, path);
    return;
  }
  if (kind == PORT_GAME_PM64) {
    l.pm64Focus = l.pad;
  }
  launcherSound(kind != PORT_GAME_NONE ? LauncherSound::Select : LauncherSound::Back);
}

// Files and folders dropped on the launcher's window that are one of the four games (or look like a game's
// image or ROM, to say it isn't one), taken from the event before the mod manager's (which would install it)
// and added at the next frame; a mod, a save, a translation patch or an invite link go on to theirs
std::vector<std::string>& sDropped = *new std::vector<std::string>;
bool gameLikeName(const char* path) {
  const char* dot = std::strrchr(path, '.');
  return dot != nullptr && dot[1] != '\0' &&
         SDL_strcasestr(".iso.gcm.ciso.gcz.rvz.wia.wbfs.nfs.tgc.z64.n64.v64.", (std::string(dot) + ".").c_str()) != nullptr;
}
int dropEvent(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  if (!gPortLauncherShown || e->type != SDL_EVENT_DROP_FILE || e->drop.data == nullptr ||
      SDL_strncasecmp(e->drop.data, "papercut:", 9) == 0) {
    return 0;
  }
  PortGameFound f;
  if (portYourGamesIdentify(e->drop.data, &f) == PORT_GAME_NONE && !f.n64 &&
      !gameLikeName(e->drop.data)) {
    return 0;
  }
  sDropped.push_back(e->drop.data);
  return 1;
}
[[maybe_unused]] const bool sDropRegistered = [] {
  portSettingsAddEventFirst(dropEvent);
  return true;
}();

// Add a game's folder: Super Paper Mario as Dolphin extracted it, or the remake's files (the picker's answer comes
// on its thread: taken at the next frame)
std::mutex& sFolderLock = *new std::mutex;
std::string& sFolderPicked = *new std::string;
void SDLCALL folderPicked(void*, const char* const* files, int) {
  if (files != nullptr && files[0] != nullptr) {
    std::lock_guard<std::mutex> lock(sFolderLock);
    sFolderPicked = files[0];
  }
}
#ifdef __ANDROID__
bool sAddTreePicking = false; // (Android: the folder picker's answer, a content:// tree, taken at the next frames)
#endif
void pickAddFolder() {
#ifdef __ANDROID__
  sAddTreePicking = portAndroidPickTree() != 0; // (SDL has no folder dialog there: Android's own picker)
#else
  portShowOpenFolderDialog(folderPicked, nullptr, SDL_GetKeyboardFocus(), nullptr, false);
#endif
}

} // namespace
extern "C" int portFlowsPadAttach(int n, const char* kind);    // flows_devices.cpp: a test's virtual controller
extern "C" int portFlowsPadSet(int n, const char* keys, int down); // (its buttons pushed and let go)
namespace {

// tests ($TTYD_LAUNCHER_INPUT's click: and tap:): the last item's rectangle (or a place), by a name of its own
std::vector<std::pair<std::string, ImRect>>& sTestItems = *new std::vector<std::pair<std::string, ImRect>>;
void testRect(const char* name, const ImRect& rect) {
  static const bool sOn = SDL_getenv("TTYD_LAUNCHER_INPUT") != nullptr;
  if (!sOn) {
    return;
  }
  for (auto& it : sTestItems) {
    if (it.first == name) {
      it.second = rect;
      return;
    }
  }
  sTestItems.emplace_back(name, rect);
}
void testItem(const char* name) {
  testRect(name, ImRect(ImGui::GetItemRectMin(), ImGui::GetItemRectMax()));
}
} // namespace
void portLauncherTestItemHere(const char* name) { testItem(name); } // (settings_ui.h: a feature's button in a card)
namespace {

// Each frame: what was dropped or picked as a folder, added
void takeDropped(Launcher& l) {
  std::string folder;
#ifdef __ANDROID__
  if (sAddTreePicking) {
    char tree[1024];
    const int state = portAndroidPickedTree(tree, sizeof(tree));
    if (state != 0) {
      sAddTreePicking = false;
      if (state == 1) {
        takePicked(l, tree);
      }
    }
  }
#endif
  {
    std::lock_guard<std::mutex> lock(sFolderLock);
    folder.swap(sFolderPicked);
  }
  if (!folder.empty()) {
    takePicked(l, folder.c_str());
  }
  std::vector<std::string> dropped;
  dropped.swap(sDropped);
  for (const std::string& path : dropped) {
    takePicked(l, path.c_str());
  }
}

#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
// Desktops: the discs folder in the user folder. Its disc images are listed (at start, and at Add where no
// file dialog can be used: Steam Deck's game mode, a Linux without one).
#define LAUNCHER_DISCS_FOLDER 1

// a disc image's name (by its extension: .iso, .rvz...)
bool discName(const std::string& path) {
  const size_t dot = path.find_last_of('.');
  return dot != std::string::npos && dot + 1 < path.size() &&
         SDL_strcasestr(".iso.gcm.ciso.gcz.rvz.wia.wbfs.nfs.tgc.", ("." + path.substr(dot + 1) + ".").c_str()) != nullptr;
}

std::string discsFolder(const Launcher& l) { return l.userPath + "/discs"; }

// the discs folder's disc images not in the list yet, added (probed); the last one's index, or -1
int addFromFolder(Launcher& l) {
  const std::string dir = discsFolder(l);
  int count = 0, last = -1;
  char** names = SDL_GlobDirectory(dir.c_str(), nullptr, 0, &count);
  for (int i = 0; names != nullptr && i < count; i++) {
    const std::string path = dir + "/" + names[i];
    bool known = false;
    for (const Disc& d : l.discs) {
      known = known || d.path == path;
    }
    if (!known && discName(path) && portSpmIsCandidate(path.c_str()) == 0) { // (Super Paper Mario: Your games links it)
      last = add(l, path);
    }
  }
  SDL_free(names);
  return last;
}

// Steam Deck's game mode (Steam's own screen, gamescope): a file dialog opened from there is out of a
// controller's reach. $TTYD_LAUNCHER_NO_DIALOG=1 (tests): as there.
bool deckGameMode() {
  static const bool sOn = [] {
    if (SDL_getenv("TTYD_LAUNCHER_NO_DIALOG") != nullptr) {
      return true;
    }
#if defined(__linux__)
    const char* ui = SDL_getenv("SteamGamepadUI");
    const char* desktop = SDL_getenv("XDG_CURRENT_DESKTOP");
    return (ui != nullptr && std::atoi(ui) != 0) || (desktop != nullptr && SDL_strcasecmp(desktop, "gamescope") == 0);
#else
    return false;
#endif
  }();
  return sOn;
}
#endif

// Add: the system's file dialog. A controller's press in Steam Deck's game mode, or a system with no dialog
// (SDL says why): the discs folder instead, looked in again; nothing new there, l.status says where it is.
void pickAdd(Launcher& l, bool fromPad) {
#ifdef LAUNCHER_DISCS_FOLDER
  const std::string dir = discsFolder(l);
  if (fromPad && deckGameMode()) {
    const int at = addFromFolder(l);
    if (at >= 0) {
      addDisc(l, l.discs[at].path.c_str());
    } else {
      SDL_CreateDirectory(dir.c_str());
      l.status = portTrf("Put the disc image in this folder, then press Add again: %s", dir.c_str());
    }
    return;
  }
#else
  (void)fromPad;
#endif
  char path[4096];
  if (portAuroraPickDisc(path, sizeof(path))) {
    takePicked(l, path); // (a Paper Mario 64 ROM: linked)
    return;
  }
  const std::string why = portAuroraPickError();
  if (why.empty()) {
    return; // (cancelled)
  }
#ifdef LAUNCHER_DISCS_FOLDER
  const int at = addFromFolder(l);
  if (at >= 0) {
    addDisc(l, l.discs[at].path.c_str());
    return;
  }
  SDL_CreateDirectory(dir.c_str());
  l.status = portTrf("The file picker didn't open (%s). Put the disc image in this folder, then press Add again: %s",
                     why.c_str(), dir.c_str());
#else
  l.status = portTrf("The file picker didn't open (%s).", why.c_str());
#endif
}

void load(Launcher& l, const char* userPath) {
  const std::string dir = userPath != nullptr ? userPath : ".";
  l.libraryFile = dir + "/library.txt";
  l.lastFile = dir + "/last_disc.txt";
  std::string text = readFile(l.libraryFile);
  if (text.empty()) {
    text = readFile(dir + "/disc.txt"); // the one disc 0.1 remembered
  }
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find('\n', at);
    if (end == std::string::npos) {
      end = text.size();
    }
    std::string line = text.substr(at, end - at);
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
      line.pop_back();
    }
    if (!line.empty()) {
      Disc d;
      d.path = resolvedPath(line); // (iOS: under today's container)
      bool known = false;          // (iOS: an old path and a new one can resolve to the same file)
      for (const Disc& k : l.discs) {
        known = known || k.path == d.path;
      }
      if (!known) {
        l.discs.push_back(d);
      }
    }
    at = end + 1;
  }
#if defined(__APPLE__) && TARGET_OS_IPHONE
  // iOS: the disc images in this app's folder (the Files app) are listed too, and left out of backups
  if (const char* docs = portIosDocumentsDir()) {
    int count = 0;
    char** names = SDL_GlobDirectory(docs, nullptr, 0, &count);
    for (int i = 0; names != nullptr && i < count; i++) {
      const std::string path = std::string(docs) + "/" + names[i];
      const std::string ext = path.substr(path.find_last_of('.') + 1);
      if (ext != path && SDL_strcasestr(".iso.gcm.ciso.gcz.rvz.wia.wbfs.nfs.tgc.", ("." + ext + ".").c_str())) {
        portIosExcludeFromBackup(path.c_str());
        bool known = false;
        for (const Disc& d : l.discs) {
          known = known || d.path == path;
        }
        if (!known) {
          Disc d;
          d.path = path;
          l.discs.push_back(d);
        }
      }
    }
    SDL_free(names);
  }
#endif
  for (Disc& d : l.discs) {
    probe(d);
  }
  // a Super Paper Mario disc (linked from Your games, or just sitting in the iOS Files folder beside the game's)
  // isn't one of this game's discs: left out of the list (it showed as an unknown disc image, playtest2 11-24)
  const size_t before = l.discs.size();
  l.discs.erase(std::remove_if(l.discs.begin(), l.discs.end(),
                               [](const Disc& d) {
                                 return d.exists && d.version == nullptr && portSpmIsCandidate(d.path.c_str()) != 0;
                               }),
                l.discs.end());
  if (l.discs.size() != before) {
    save(l);
  }
#ifdef LAUNCHER_DISCS_FOLDER
  addFromFolder(l); // (disc images put in the discs folder since the last start)
#endif
  const std::string last = resolvedPath(readFile(l.lastFile));
  for (size_t i = 0; i < l.discs.size(); i++) {
    if (l.discs[i].path == last) {
      l.selected = static_cast<int>(i);
    }
  }
  if (l.selected < 0 && !l.discs.empty()) {
    l.selected = 0;
  }
#if defined(__APPLE__) && TARGET_OS_IPHONE
  if (portIosMoveLeftDiscs()) { // (a move from an old app just now: its discs stayed in its own folder)
    l.status = portTr("Your disc stays with the old app: add it again here.");
  }
#endif
}

// The executable of version v beside this one, or "" if there is none.
std::string executableOf(const PortVersionInfo* v) {
  const char* base = SDL_GetBasePath();
  std::string dir = base != nullptr ? base : "";
  // a macOS app bundle: SDL's base path is Contents/Resources, the executables are in Contents/MacOS
  const std::string resources = "Contents/Resources/";
  if (dir.size() >= resources.size() && dir.compare(dir.size() - resources.size(), resources.size(), resources) == 0) {
    dir = dir.substr(0, dir.size() - resources.size()) + "Contents/MacOS/";
  }
#ifdef _WIN32
  const std::string exe = dir + "ttyd-" + v->shortName + ".exe";
#else
  const std::string exe = dir + "ttyd-" + v->shortName;
#endif
  SDL_PathInfo info;
  return SDL_GetPathInfo(exe.c_str(), &info) && info.type == SDL_PATHTYPE_FILE ? exe : std::string();
}

// A phone's app, which loads one version's game per process (LAUNCHER_ONE_VERSION): 'a' Android, 'i' iOS; 0 a
// desktop, which starts another version's build. $TTYD_LAUNCHER_PHONE=android or ios (tests, screenshots): a desktop
// build says what that phone's app would.
char phoneApp() {
#if defined(__ANDROID__)
  return 'a';
#elif defined(LAUNCHER_ONE_VERSION)
  return 'i';
#else
  static const char* test = SDL_getenv("TTYD_LAUNCHER_PHONE");
  return test == nullptr ? 0 : (test[0] == 'i' || test[0] == 'I') ? 'i' : 'a';
#endif
}

// A phone's app carries version v's game library (the universal app: every version's; a single-version build:
// its own only), asked once per version (JNI on Android)
bool phoneHasVersion(const PortVersionInfo* v) {
  if (v == nullptr) {
    return false;
  }
  if (v == portVersionSelf()) {
    return true;
  }
#if defined(__ANDROID__) || defined(LAUNCHER_ONE_VERSION)
  static std::vector<std::pair<const PortVersionInfo*, bool>> sKnown;
  for (const auto& k : sKnown) {
    if (k.first == v) {
      return k.second;
    }
  }
#ifdef __ANDROID__
  const bool has = portAndroidHasVersion(v->shortName) != 0;
#else
  const bool has = portIosHasVersion(v->shortName) != 0;
#endif
  sKnown.emplace_back(v, has);
  return has;
#else
  return false;
#endif
}

// What Play does with disc d; "" if it can, else why not.
std::string playProblem(const Disc& d) {
  const PortVersionInfo* self = portVersionSelf();
  if (!d.exists) {
#ifdef __ANDROID__
    if (PORT_ANDROID_IS_CONTENT_URI(d.path.c_str())) {
      return portTr("The file can't be read any more: it was moved or deleted, or Android took back Paper Cut's access to "
                    "it. Add it again.");
    }
#endif
    return portTr("The file isn't there any more.");
  }
  if (d.version == nullptr) {
    return portTr("This isn't a disc image of Paper Mario: The Thousand-Year Door that can be read.");
  }
  if (d.version == self) {
    return {};
  }
  if (!d.version->ported) {
    return portTrf("This is %s, which the port doesn't play.", portTr(d.version->name));
  }
  if (phoneApp()) {
    // the universal app (every version's library in it) plays it, by starting again on its library; a
    // single-version build (tests, an older catalog copy) plays its own only: the release's app plays all
    if (phoneHasVersion(d.version)) {
      return {};
    }
    std::string why = portTrf("This disc is %s, and this app plays %s only.", portTr(d.version->name),
                              portTr(self->name));
    why += "\n\n";
    why += portTr("Paper Cut from github.com/LLCOOLT/paper-cut/releases plays every release in one app.");
    return why;
  }
  if (executableOf(d.version).empty()) {
    return portTrf("This is %s, and its build (ttyd-%s) isn't beside this one.", portTr(d.version->name),
                   d.version->shortName);
  }
  return {};
}

// A phone's app: disc d played on its version's game library, loaded by the app started again (one library a
// process), with the disc and this process's TTYD_* environment (a Continue's save warp, the Multiplayer page),
// as a desktop build's start of another version's executable gives them. Android starts again at once; iOS can't
// start itself, so the app closes, its next start on that library, and the player opens it again. False when it
// couldn't (l.status says why); else it doesn't return.
bool startOnPhone(Launcher& l, const Disc& d) {
  portSettingsSave(); // (the library and the last disc are written already)
  const char* args[] = {d.path.c_str()};
  std::printf("[launcher] %s: the app starts again on that version's game library (libmain_%s)\n", d.version->id,
              d.version->shortName);
  std::fflush(stdout);
  portMarkHandedOver(); // (first: the next run may start before this one ends)
#ifdef __ANDROID__
  if (!portAndroidStartVersion(d.version->shortName, args, 1)) {
    l.status = portTr("Paper Cut couldn't start again for this disc. Close it and open it again.");
    return false;
  }
#elif defined(__APPLE__) && TARGET_OS_IPHONE
  if (!portIosStartVersion(d.version->shortName, args, 1)) {
    l.status = portTr("Paper Cut couldn't switch to this disc's release. Close it and open it again.");
    return false;
  }
  portShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Paper Cut",
                           portTrf("Paper Cut closes now to switch to %s. Open it again to play.",
                                   portTr(d.version->name)),
                           aurora_get_window());
#else
  (void)args; // (desktop: phoneApp() is false, so this is never reached)
  return false;
#endif
  portEndForStarted(nullptr); // (the relauncher, or the player, starts it again; never returns)
  return true;
}

// Plays disc i: here, or by starting its version's executable (which exits this one). False when it
// doesn't (l.status says why).
bool play(Launcher& l, int i) {
  const Disc& d = l.discs[i];
  const std::string problem = playProblem(d);
  if (!problem.empty()) {
    l.status = problem;
    return false;
  }
  if (modNoticeDue(l, i, kModThenPlay)) {
    return false; // (a modded disc: its notice first, once)
  }
  writeFile(l.lastFile, storedPath(d.path));
  if (d.version == portVersionSelf()) {
    l.result = d.path;
    return true;
  }
  if (phoneApp()) {
    return startOnPhone(l, d);
  }
  const std::string exe = executableOf(d.version);
  const char* args[] = {exe.c_str(), d.path.c_str(), nullptr};
  SDL_Process* process = SDL_CreateProcess(args, false);
  if (process == nullptr) {
    l.status = portTrf("Could not start %s: %s", fileName(exe).c_str(), SDL_GetError());
    return false;
  }
  // it runs on; this one ends at once: the library and settings are saved, and
  // Aurora's shutdown (its GPU and audio threads) can hang here before a game ever ran
  portEndForStarted(process);
  return true;
}

// The memory card's four files for this build's release (port/include/port/save_files.h): which hold a
// save, the first free one, and a save's own .gci for the start's warp (warp_pc.c loads its first file).
struct CardFiles {
  PortSaveInfo info[4] = {};
  bool any = false;
  int firstFree = -1;
  std::string gci;
};

CardFiles readCard() {
  CardFiles c;
  char name[64];
  portSaveFileName(PORT_GAME_ID[3], name, sizeof(name));
  c.gci = readFile(portSavesCardDir(PORT_GAME_ID[3]) + "/" + name);
  for (int i = 0; i < 4; i++) {
    const size_t at = 0x40 + PORT_CARD_META_SIZE + static_cast<size_t>(i) * PORT_CARD_SLOT_SIZE;
    if (c.gci.size() >= at + PORT_CARD_SLOT_SIZE &&
        portSaveImageInfo(reinterpret_cast<const uint8_t*>(c.gci.data() + at), &c.info[i])) {
      c.any = true;
    } else if (c.firstFree < 0) {
      c.firstFree = i;
    }
  }
  return c;
}

// the card as read at most every two seconds (the launcher draws every frame)
const CardFiles& cardNow() {
  static CardFiles sCard;
  static Uint64 sAt;
  if (sAt == 0 || SDL_GetTicks() - sAt > 2000) {
    sCard = readCard();
    sAt = SDL_GetTicks();
  }
  return sCard;
}

// "Start in Rogueport" (the setting: 0 off, 1 offer, 2 always)
int rogueportMode() {
  const int* v = portSettingsFind("rogueport_start");
  return v != nullptr ? *v : 0;
}

// A new file's choice of start: 1 Rogueport, 0 the beginning, -1 not yet; the setting's (off: the beginning,
// no question; always: Rogueport).
int newFileChoice(float scale) {
  const int mode = rogueportMode();
  if (mode == 2) {
    return 1;
  }
  if (mode == 0) {
    return 0;
  }
  if (launcherButton(portTrLabel("From the beginning##nf_b"), ImVec2(0, 0), scale, LauncherButton::Primary)) {
    return 0;
  }
  ImGui::SameLine();
  if (launcherButton(portTrLabel("Start in Rogueport##nf_r"), ImVec2(0, 0), scale)) {
    return 1;
  }
  // what Rogueport's start gives (gameplus_pc.c's quickStartApply)
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", launcherRogueportNote());
  ImGui::PopStyleColor();
  return -1;
}

std::string saveLabel(int i, const PortSaveInfo& s) {
  char text[160];
  // (a file made with no name entry, as the launcher's New adventure makes it, has none: Mario's, not "File 1: , ")
  std::snprintf(text, sizeof(text), portTr("File %d: %s, chapter %d, level %d"), i + 1, s.name[0] ? s.name : "Mario",
                s.chapter, s.level);
  return text;
}

// Quick resume's save for a disc's version (port/src/aurora/resume_aurora.c):
// its path, when there's one, and when it was written
std::string resumeFile(const Disc& d, SDL_Time* when = nullptr) {
  if (d.version == nullptr) {
    return {};
  }
  char path[1024];
  portResumePath(path, sizeof(path), d.version->id, 0);
  SDL_PathInfo info;
  if (!SDL_GetPathInfo(path, &info) || info.type != SDL_PATHTYPE_FILE) {
    return {};
  }
  if (when != nullptr) {
    *when = info.modify_time;
  }
  return path;
}

// Plays disc i from quick resume's save, as the save file it came from: the
// save warp at start ($TTYD_LOAD_SAVE, warp_pc.c), here or in the version's
// executable started (which takes this one's environment)
// (from, fromSlot: another save to start from instead, a crash-safe snapshot: port/include/port/soft_crash.h)
void continueGame(Launcher& l, int i, const std::string& from = {}, int fromSlot = 3) {
  const std::string path = from.empty() ? resumeFile(l.discs[i]) : from;
  char sidecar[1024];
  portResumePath(sidecar, sizeof(sidecar), l.discs[i].version->id, 1);
  std::string slot = from.empty() ? readFile(sidecar) : std::to_string(fromSlot);
  slot = slot.empty() || slot[0] < '0' || slot[0] > '3' ? "3" : slot.substr(0, 1);
  // (a disc that can't be played asks for nothing: no warp waits for a later Play)
  const std::string problem = playProblem(l.discs[i]);
  if (!problem.empty()) {
    l.status = problem;
    return;
  }
  if (modNoticeDue(l, i, kModThenContinue)) {
    return; // (a modded disc: its notice first, once; no warp waits meanwhile)
  }
  const bool self = l.discs[i].version == portVersionSelf();
  if (self) {
    portWarpRequestResume(path.c_str(), slot[0] - '0'); // here: straight to the warp
  } else {
    // another version's executable: through its environment (SDL_CreateProcess passes SDL's)
    SDL_SetEnvironmentVariable(SDL_GetEnvironment(), "TTYD_LOAD_SAVE", path.c_str(), true);
    SDL_SetEnvironmentVariable(SDL_GetEnvironment(), "TTYD_LOAD_SAVE_SLOT", slot.c_str(), true);
  }
  if (!play(l, i) && !self) {
    // not started: a later plain Play of another version from here would start on this save
    SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), "TTYD_LOAD_SAVE");
    SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), "TTYD_LOAD_SAVE_SLOT");
    std::printf("[launcher] Continue: %s not started, its save warp taken back\n",
                l.discs[i].version->id);
    std::fflush(stdout);
  }
}

// a controller's button for the page under the cards (What's new, the multiplayer help): none while one is up,
// or while a pop-up is open (safe mode's question, the recovery screen: Start mustn't play behind them)
ImGuiKey sTestKey = ImGuiKey_None; // tests ($TTYD_LAUNCHER_INPUT): a controller's button pressed this frame
bool pageKey(ImGuiKey key) {
  return !launcherOverlayShowing() && !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup) &&
         (ImGui::IsKeyPressed(key, false) || sTestKey == key);
}

// The way back on the launcher's pages: a controller's back button and the keyboard's Escape (both come as
// Escape: menu_buttons.cpp; Android's back too: settings_ui.cpp) or the mouse's back button. Once a frame:
// the first part of the page to ask has it (a question before its page, a page before its tab). None while
// a pop-up, a text field or a binding had it last frame (Escape closed those before this frame's drawing),
// or a card is over the stage (it takes its own).
bool sBackBusy;  // at the last frame's end: a pop-up open, or an item (a text field) in use
bool sBackTaken; // this frame's back taken already
bool takeBack() {
  if (sBackTaken || sBackBusy || launcherOverlayShowing() || portBindingsAsking() ||
      !(ImGui::IsKeyPressed(ImGuiKey_Escape, false) || ImGui::IsMouseClicked(3))) { // (3: the mouse's back)
    return false;
  }
  sBackTaken = true;
  return true;
}

bool touchScreen() {
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
  return true;
#else
  // $TTYD_LAUNCHER_TOUCH (tests, screenshots): sized as on a phone or tablet
  static const bool test = SDL_getenv("TTYD_LAUNCHER_TOUCH") != nullptr;
  return test;
#endif
}

// A page's paper window filling size (0: the rest of the row or column), as a child window with the
// window drawn behind it (launcherPanel). Pair with ImGui::EndChild().
// padY: its padding above and below (a strip, the footlights' bar: less)
void beginCard(const char* id, ImVec2 size, float scale, float padY = 20.f, ImGuiWindowFlags flags = 0,
               float shadow = 8.f) {
  const ImVec2 avail = ImGui::GetContentRegionAvail();
  if (size.x <= 0) {
    size.x = avail.x;
  }
  if (size.y <= 0) {
    size.y = avail.y - shadow * scale; // room for the window's shadow
  }
  const ImVec2 at = ImGui::GetCursorScreenPos();
  launcherPanel(ImGui::GetWindowDrawList(), at, ImVec2(at.x + size.x, at.y + size.y), scale);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24.f * scale, padY * scale));
  ImGui::BeginChild(id, size, ImGuiChildFlags_AlwaysUseWindowPadding, flags);
  ImGui::PopStyleVar();
}

// A part of a page (the Play tab's: its discs, games, language and bar), on the page's paper: no window of its own
// drawn, padX and padY inside it. Pair with ImGui::EndChild().
void beginPart(const char* id, ImVec2 size, float scale, float padX, float padY, ImGuiWindowFlags flags = 0) {
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(padX * scale, padY * scale));
  ImGui::BeginChild(id, size, ImGuiChildFlags_AlwaysUseWindowPadding, flags | ImGuiWindowFlags_NoBackground);
  ImGui::PopStyleVar();
}

// A dotted rule on the page's paper between two of its parts, from a to b (across or down)
void pageRule(ImDrawList* dl, ImVec2 a, ImVec2 b, float scale) {
  const float len = std::sqrt((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y));
  const float step = 9.f * scale, dot = 4.5f * scale;
  const ImVec2 d(len > 0.f ? (b.x - a.x) / len : 0.f, len > 0.f ? (b.y - a.y) / len : 0.f);
  for (float t = 0.f; t < len; t += step) {
    const float e = std::min(t + dot, len);
    dl->AddLine(ImVec2(a.x + d.x * t, a.y + d.y * t), ImVec2(a.x + d.x * e, a.y + d.y * e), IM_COL32(86, 66, 52, 110),
                std::max(1.f, 1.6f * scale));
  }
}

// text shortened with "..." to fit width (UTF-8 kept whole)
std::string fit(const std::string& text, float width) {
  if (ImGui::CalcTextSize(text.c_str()).x <= width) {
    return text;
  }
  std::string s = text;
  while (!s.empty() && ImGui::CalcTextSize((s + "...").c_str()).x > width) {
    // (a whole character: its continuation bytes, then its first)
    while (!s.empty() && (static_cast<unsigned char>(s.back()) & 0xC0) == 0x80) {
      s.pop_back();
    }
    if (!s.empty()) {
      s.pop_back();
    }
  }
  return s + "...";
}

// A launcherButton that opens another page, panel or window (a picker, a file dialog): a label ending in "..." is
// drawn without the dots and with a right chevron at the button's right end, in the button's ink (both looks). The
// button's id, and so its hit area's place, stay the label's; two spaces make room for the chevron.
bool launcherOpenButton(const char* label, ImVec2 size, float scale, LauncherButton kind = LauncherButton::Normal) {
  const char* idPart = std::strstr(label, "##");
  const size_t shownLen = idPart != nullptr ? static_cast<size_t>(idPart - label) : std::strlen(label);
  size_t dots = 0;
  if (shownLen >= 3 && std::strstr(label, "###") == nullptr &&
      (std::strncmp(label + shownLen - 3, "...", 3) == 0 || std::strncmp(label + shownLen - 3, "\xE2\x80\xA6", 3) == 0)) {
    dots = 3;
  }
  if (dots == 0) {
    return launcherButton(label, size, scale, kind);
  }
  std::string shown(label, shownLen - dots);
  while (!shown.empty() && shown.back() == ' ') {
    shown.pop_back();
  }
  shown += "  ##";
  shown += idPart != nullptr ? idPart + 2 : label;
  const bool pressed = launcherButton(shown.c_str(), size, scale, kind);
  const bool disabled = (GImGui->CurrentItemFlags & ImGuiItemFlags_Disabled) != 0;
  const ImVec2 a = ImGui::GetItemRectMin();
  const ImVec2 b = ImGui::GetItemRectMax();
  const bool held = ImGui::IsItemActive() && ImGui::IsMouseDown(ImGuiMouseButton_Left);
  const float dy = held ? 2.f * scale : 0.f; // (the button sinks a little while held)
  const float h = std::max(3.f * scale, (b.y - a.y) * 0.17f);
  const float cx = b.x - 12.f * scale - h * 0.5f;
  const float cy = (a.y + b.y) * 0.5f + dy;
  ImU32 col = kind == LauncherButton::Primary ? IM_COL32(255, 250, 240, 255) : IM_COL32(86, 40, 30, 255);
  if (disabled) {
    col = (col & 0x00FFFFFFu) | (0x80u << 24);
  }
  const ImVec2 pts[3] = {ImVec2(cx - h * 0.5f, cy - h), ImVec2(cx + h * 0.5f, cy), ImVec2(cx - h * 0.5f, cy + h)};
  ImGui::GetWindowDrawList()->AddPolyline(pts, 3, col, ImDrawFlags_None, std::max(1.8f, 2.4f * scale));
  return pressed;
}

// muted text, wrapped
void note(const char* text) {
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", text);
  ImGui::PopStyleColor();
}

// a disc's banner (or a blank card where it has none) from at, w wide (its shape 3:1), framed
void drawBanner(ImDrawList* dl, Disc& d, ImVec2 at, float w, float scale) {
  const float h = w / 3.f;
  const float line = std::max(1.5f, 2.f * scale);
  dl->AddRectFilled(ImVec2(at.x + 2.f * scale, at.y + 3.f * scale), ImVec2(at.x + w + 2.f * scale, at.y + h + 3.f * scale),
                    IM_COL32(20, 10, 30, 80), 3.f * scale);
  dl->AddRectFilled(ImVec2(at.x - line, at.y - line), ImVec2(at.x + w + line, at.y + h + line),
                    IM_COL32(86, 66, 52, 255), 3.f * scale);
  if (const ImTextureID tex = pictureOf(d, w * ImGui::GetIO().DisplayFramebufferScale.x); tex != ImTextureID{}) {
    dl->AddImage(tex, at, ImVec2(at.x + w, at.y + h));
  } else {
    // no banner: a blank card with the disc's mark
    dl->AddRectFilled(at, ImVec2(at.x + w, at.y + h), IM_COL32(236, 222, 196, 255));
    const ImVec2 c(at.x + w * 0.5f, at.y + h * 0.5f);
    dl->AddCircle(c, h * 0.36f, IM_COL32(190, 160, 120, 255), 0, line);
    dl->AddCircleFilled(c, h * 0.08f, IM_COL32(190, 160, 120, 255));
  }
}

// One of Your games' lines (gameLine): its name and state at the left, its buttons at the right (under them where
// it's narrow): the main one, then What it adds; which were pressed
struct LinePress {
  bool main = false, more = false;
  ImVec2 mainMin, mainMax; // (the main button's place: Link...'s choice opens at it, linkChoice)
};
int sLinkChoiceFrame = -10; // the last frame a line's Link... choice was open (the controller's prompts: Choose, Back)
bool sFocusLineMain = false; // the next line's main button focused (the footlights' games section asked for)
bool sLineFocused = false;   // a line's button had the focus this frame
bool sLineCompact = false;   // the lines one row each (the footlights' games part)
bool sLinePhone = false;     // (and on a phone held sideways: Paper Mario 64's note left to its Settings page)

// What it adds' pop-up (gameInfo) just closed: the (i) (or What it adds) that opened it gets the focus back, the next
// frame or two (its id after "##": pm64_more); the controller's cursor shown if one opened it
std::string sFocusInfo;
int sFocusInfoFrame = -10;
bool sGameInfoPad = false;
void infoFocusBack(const char* moreId) {
  const char* hash = std::strstr(moreId, "##");
  if (sFocusInfo.empty() || hash == nullptr || sFocusInfo != hash + 2) {
    return;
  }
  if (ImGui::GetFrameCount() - sFocusInfoFrame <= 2) {
    ImGui::FocusItem();
    ImGui::SetNavCursorVisible(sGameInfoPad);
    std::printf("[launcher] your games: focus back on %s\n", hash + 2); // (tests)
    std::fflush(stdout);
  }
  sFocusInfo.clear();
}

// Your games' lines laid out alike (the state under one name and beside another, the (i) and the main
// buttons at a different place on each line): what every line of one list wants, gathered as they draw (cur) and
// used from the list's last drawing (last): the widest main button, the widest buttons, and whether any line's state
// needs its own row. drawPm64 starts a list (lineListStart); the stage's and the right wing's lists apart
struct LineList {
  float mainW = 0.f, buttonsW = 0.f;
  bool under = false;
};
LineList sLineCur[2], sLineLast[2];
int sLineSet = 0;
void lineListStart(int set) {
  sLineSet = set;
  sLineLast[set] = sLineCur[set];
  sLineCur[set] = LineList();
}

// A compact line's state mark: a green disc with a tick (linked) or a grey ring with a dash (not), a line's height
void stateMark(ImDrawList* dl, ImVec2 c, float r, bool linked, float scale) {
  const float t = std::max(1.5f, 2.2f * scale);
  if (linked) {
    dl->AddCircleFilled(c, r, IM_COL32(56, 128, 64, 255));
    dl->AddLine(ImVec2(c.x - r * 0.45f, c.y + r * 0.02f), ImVec2(c.x - r * 0.1f, c.y + r * 0.38f), IM_COL32_WHITE, t);
    dl->AddLine(ImVec2(c.x - r * 0.1f, c.y + r * 0.38f), ImVec2(c.x + r * 0.5f, c.y - r * 0.35f), IM_COL32_WHITE, t);
  } else {
    dl->AddCircle(c, r - t * 0.5f, IM_COL32(150, 136, 120, 255), 0, t);
    dl->AddLine(ImVec2(c.x - r * 0.4f, c.y), ImVec2(c.x + r * 0.4f, c.y), IM_COL32(150, 136, 120, 255), t);
  }
}

// A compact line (sLineCompact): the mark, the name (its state in a tooltip), a small round i for What it adds and
// the main button, all on one row
LinePress gameLineCompact(ImDrawList* dl, float scale, float left, float width, const char* name, const char* state,
                          bool linked, const char* mainId, const char* moreId) {
  LinePress p;
  width -= 8.f * scale; // (the buttons' torn edges and shadows clear of the window's frame)
  const float frameH = ImGui::GetFrameHeight() * (sLinePhone ? 0.86f : 1.f); // (a phone: a little lower, three lines fit)
  const float rowTop = ImGui::GetCursorScreenPos().y;
  const float r = ImGui::GetTextLineHeight() * 0.42f;
  stateMark(dl, ImVec2(left + r, rowTop + frameH * 0.5f), r, linked, scale);
  // (every line's main button as wide as the widest of the list's, so the (i)s and the buttons stand in columns)
  const float ownMainW = ImGui::CalcTextSize(mainId, ImGui::FindRenderedTextEnd(mainId)).x + 34.f * scale;
  const float mainW = std::max(ownMainW, sLineLast[sLineSet].mainW);
  sLineCur[sLineSet].mainW = std::max(sLineCur[sLineSet].mainW, ownMainW);
  const float infoW = frameH * 0.8f;
  const float nameX = left + r * 2.f + 8.f * scale;
  const float nameRoom = left + width - mainW - infoW - 14.f * scale - nameX;
  // its state beside its name where every line's fits beside its own, else under it on every line (the line's two
  // text lines fit its button's height); a phone held sideways: the mark alone says it (and the name's tooltip)
  const float lineH = ImGui::GetTextLineHeight();
  const bool ownBeside = ImGui::CalcTextSize(name).x + 10.f * scale + ImGui::CalcTextSize(state).x <= nameRoom;
  sLineCur[sLineSet].under = sLineCur[sLineSet].under || !ownBeside;
  const bool beside = ownBeside && !sLineLast[sLineSet].under;
  const bool under = !beside && !sLinePhone && lineH * 2.f <= frameH + 4.f * scale;
  ImGui::SetCursorScreenPos(ImVec2(nameX, under ? rowTop + (frameH - lineH * 2.f) * 0.5f : rowTop + (frameH - lineH) * 0.5f));
  // a name a little too long for its room (Super Paper Mario on a phone): its letters a little narrower before it is
  // cut short
  const float nameNatW = ImGui::CalcTextSize(name).x;
  const float room = std::max(nameRoom, 20.f * scale);
  if (nameNatW > room && nameNatW * 0.8f <= room) {
    const float fs = ImGui::GetFontSize() * (room / nameNatW);
    const ImVec2 at = ImGui::GetCursorScreenPos();
    dl->AddText(ImGui::GetFont(), fs, ImVec2(at.x, at.y + (lineH - fs) * 0.5f), ImGui::GetColorU32(ImGuiCol_Text), name);
    ImGui::Dummy(ImVec2(room, lineH));
  } else {
    ImGui::TextUnformatted(fit(name, room).c_str());
  }
  if (ImGui::IsItemHovered()) {
    ImGui::SetTooltip("%s: %s", name, state);
  }
  if (beside || under) {
    if (beside) {
      ImGui::SameLine(0, 10.f * scale);
    } else {
      ImGui::SetCursorScreenPos(ImVec2(nameX, ImGui::GetItemRectMax().y));
    }
    const std::string shown = fit(state, std::max(nameRoom, 20.f * scale));
    if (linked) {
      ImGui::TextColored(ImVec4(0.22f, 0.50f, 0.25f, 1.f), "%s", shown.c_str());
    } else {
      ImGui::TextDisabled("%s", shown.c_str());
    }
  }
  // the i: What it adds (a round paper button)
  if (moreId != nullptr) {
    ImGui::SetCursorScreenPos(ImVec2(left + width - mainW - infoW - 8.f * scale, rowTop + (frameH - infoW) * 0.5f));
    ImGui::PushID(moreId);
    p.more = ImGui::InvisibleButton("##info", ImVec2(infoW, infoW), ImGuiButtonFlags_EnableNav);
    launcherClipCheck("info");
    ImGui::PopID();
    if (const char* hash = std::strstr(moreId, "##")) {
      testItem(hash + 2);
    }
    infoFocusBack(moreId);
    const bool lit = ImGui::IsItemHovered() || ImGui::IsItemFocused();
    if (ImGui::IsItemFocused()) {
      sLineFocused = true;
    }
    const ImVec2 c((ImGui::GetItemRectMin().x + ImGui::GetItemRectMax().x) * 0.5f,
                   (ImGui::GetItemRectMin().y + ImGui::GetItemRectMax().y) * 0.5f);
    dl->AddCircleFilled(c, infoW * 0.5f, lit ? IM_COL32(254, 228, 160, 255) : IM_COL32(250, 242, 222, 255));
    dl->AddCircle(c, infoW * 0.5f, IM_COL32(86, 66, 52, 255), 0, std::max(1.5f, 2.f * scale));
    ImFont* f = gLauncherFonts.heading;
    const float fs = infoW * 0.62f;
    const ImVec2 ts = f->CalcTextSizeA(fs, FLT_MAX, 0.f, "i");
    dl->AddText(f, fs, ImVec2(c.x - ts.x * 0.5f, c.y - ts.y * 0.5f), kInk, "i");
    if (lit) {
      launcherPoint(ImGui::GetItemRectMin(), ImGui::GetItemRectMax());
      if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", portTr("What it adds"));
      }
    }
  }
  ImGui::SetCursorScreenPos(ImVec2(left + width - mainW, rowTop));
  p.main = launcherOpenButton(mainId, ImVec2(mainW, frameH), scale);
  p.mainMin = ImGui::GetItemRectMin(), p.mainMax = ImGui::GetItemRectMax();
  if (const char* hash = std::strstr(mainId, "##")) {
    testItem(hash + 2);
  }
  if (sFocusLineMain) {
    ImGui::FocusItem();
    ImGui::SetNavCursorVisible(true);
    sFocusLineMain = false;
  }
  if (ImGui::IsItemFocused()) {
    sLineFocused = true;
  }
  return p;
}

// Your games as a grid of cards (the footlights' wing: every game in sight, no scroll): two
// columns (one where a card would be too narrow for its button), as many rows as the games shown (four at most:
// Paper Mario 64, Super Paper Mario, Sticker Star, the remake, two rows). Each card what its line showed: the mark, the
// name, its state, the (i) for What it adds and the main button. drawPm64 lays the grid out (cardGridStart) and each
// gameLine draws the next card in its cell; what a line had under it (its notes, an Unlink) goes under the grid, in
// the order of the cards. The cards share the wing's height (at most a little taller than their
// content); a phone held sideways too short for both rows with the states drops the states (the mark says it, the
// name's tooltip too)
struct GamesGrid {
  bool on = false;
  int n = 0, cols = 2, rows = 1, i = 0;
  float left = 0.f, top = 0.f, fullW = 0.f, cardW = 0.f, cardH = 0.f, gap = 0.f, pad = 0.f, mainW = 0.f;
  float frameH = 0.f, infoW = 0.f; // (the cards' buttons: the main one's height, the (i)'s)
  float afterTop = 0.f, afterH = 0.f; // what the lines had under them (their notes): a part of its own under the
                                      // grid, scrolled by itself, so the cards never scroll out of sight
  bool afterOpen = false;
  float afterStart = -1.f, afterMeasured = 0.f; // (its cursor when first opened this frame, and how far it went)
  int nameLines = 1; // the names' lines (every card alike): 2 where a name won't fit one, even a little narrower
  bool showState = true;
  // the card's layout, the roomiest whose rows fit: whole (the name, on two lines where it needs them, and its
  // state; the (i) and the button along the foot); compact (a short wing, a small window: the name on one line, no
  // state, all a little closer); tight (a phone held sideways: the (i) and one button with the
  // mark and the game's name on it, which does what the line's main button did)
  enum Mode { kWhole, kCompact, kTight } mode = kWhole;
  bool stretch = true; // (a phone held upright: the page scrolls, its cards their own height)
};
GamesGrid sGrid;
// how much narrower a card's name may be drawn to stay on one line (a phone held sideways: a little more, so its
// cards keep their state line in its short wing)
float cardNarrow() { return sLinePhone ? 0.78f : 0.85f; }
// a card's name and state a little smaller on a phone held sideways (its buttons keep a finger's size)
float cardTextScale() { return sLinePhone ? 0.88f : 1.f; }
float sGridAfterH = 0.f;   // what was under the grid last frame (the lines' notes)
float sGridNaturalH = 0.f; // the grid's own height, its cards unstretched (the upright page's room for it)
bool sGridInView = false;  // the grid all in view last frame (its part then never scrolls: no scrollbar beside it)
bool sCardLit[8] = {};     // a card's button hovered or focused last frame (its paper lit)

// The grid laid out from the cursor, width wide, for these names (the games shown, in order)
void cardGridStart(float scale, float width, const std::vector<const char*>& names, bool pickAgain) {
  GamesGrid& g = sGrid;
  const bool stretch = g.stretch;
  g = GamesGrid();
  g.stretch = stretch;
  g.on = true;
  g.n = static_cast<int>(names.size());
  g.left = ImGui::GetCursorScreenPos().x;
  g.top = ImGui::GetCursorScreenPos().y;
  g.fullW = width;
  width -= 6.f * scale; // (the cards' torn edges and the buttons' shadows clear of the window's frame)
  const float lineH = ImGui::GetTextLineHeight() * cardTextScale();
  const float r = lineH * 0.42f;
  // (a phone held upright: its page scrolls and its part is as tall as the grid wants, so any height fits)
  const float roomAll = g.stretch ? ImGui::GetContentRegionAvail().y - 2.f * scale : FLT_MAX;
  // (the narrowest card that still holds its button's words: else one column)
  float mainNeed = 0.f;
  for (const char* id : {"Change", "Link", pickAgain ? "Pick again" : "Link"}) {
    // (an open button's words without their dots, its chevron and its paper round them)
    mainNeed = std::max(mainNeed, ImGui::CalcTextSize(portTr(id)).x + 34.f * scale);
  }
  float need = 0.f;
  for (const GamesGrid::Mode mode : {GamesGrid::kWhole, GamesGrid::kCompact, GamesGrid::kTight}) {
    g.mode = mode;
    const bool whole = mode == GamesGrid::kWhole;
    g.pad = (whole ? (sLinePhone ? 4.f : 7.f) : 4.f) * scale;
    g.gap = (whole ? (sLinePhone ? 4.f : 7.f) : 4.f) * scale;
    g.frameH = ImGui::GetFrameHeight() * (whole ? (sLinePhone ? 0.86f : 0.92f) : mode == GamesGrid::kCompact ? 0.8f : 0.86f);
    g.infoW = g.frameH * 0.8f;
    const float minCardW = g.pad * 2.f + g.infoW + 4.f * scale + (whole ? mainNeed : std::max(mainNeed, 60.f * scale));
    g.cols = g.n >= 2 && (width - g.gap) * 0.5f >= minCardW ? 2 : 1;
    g.rows = (g.n + g.cols - 1) / g.cols;
    g.cardW = (width - g.gap * static_cast<float>(g.cols - 1)) / static_cast<float>(g.cols);
    g.mainW = g.cardW - g.pad * 2.f - g.infoW - 4.f * scale;
    g.nameLines = 1;
    if (whole) {
      const float nameRoom = g.cardW - g.pad * 2.f - r * 2.f - 6.f * scale;
      for (const char* name : names) {
        if (ImGui::CalcTextSize(name).x * cardTextScale() * cardNarrow() > nameRoom) {
          g.nameLines = 2;
        }
      }
    }
    const float rows = static_cast<float>(g.rows);
    // (whole cards leave what is under the grid its room, two lines of it at least; smaller ones fit by themselves,
    // what is under them scrolled in its own part)
    const float afterNeed = sGridAfterH > 0.f ? g.gap + std::min(sGridAfterH, lineH * 2.f + 4.f * scale) : 0.f;
    auto fits = [&](float h) { return h * rows + g.gap * (rows - 1.f) + (whole ? afterNeed : 0.f) <= roomAll; };
    if (whole) {
      const float under = (sLinePhone ? 2.f : 5.f) * scale; // (the name and state over the foot's buttons)
      const float withState = g.pad * 2.f + lineH * static_cast<float>(g.nameLines + 1) + under + g.frameH;
      const float without = g.pad * 2.f + lineH * static_cast<float>(g.nameLines) + under + g.frameH;
      g.showState = fits(withState) || !fits(without);
      need = g.showState ? withState : without;
      if (fits(need) || g.n < 2) {
        break;
      }
    } else {
      g.showState = false;
      need = mode == GamesGrid::kCompact ? g.pad * 2.f + lineH + 2.f * scale + g.frameH : g.pad * 2.f + g.frameH;
      if (fits(need) || mode == GamesGrid::kTight) {
        break;
      }
    }
  }
  const float rows = static_cast<float>(g.rows);
  g.cardH = need;
  sGridNaturalH = g.cardH * rows + g.gap * (rows - 1.f);
  if (g.stretch && g.mode != GamesGrid::kTight && sGridAfterH <= 0.f) {
    // (nothing under the grid: the wing's height shared, the cards a little taller, never lanky)
    g.cardH = std::max(g.cardH, std::min((roomAll - g.gap * (rows - 1.f)) / rows,
                                         g.cardH * (g.mode == GamesGrid::kWhole ? 1.4f : 1.3f)));
  }
  const float gridH = g.cardH * rows + g.gap * (rows - 1.f);
  // (nothing under the grid: no gap after it either, so a grid stretched to the wing's height ends inside it)
  const bool under = sGridAfterH > 0.f;
  g.afterTop = g.top + gridH + (under ? g.gap : 0.f);
  // (what is under the grid: the rest of the wing, at least two lines of it when there is something)
  const float rest = g.top + ImGui::GetContentRegionAvail().y - g.afterTop;
  g.afterH = under ? std::max(rest, lineH * 2.f + 4.f * scale) : std::max(rest, 1.f);
  sGridInView = g.stretch && !under && gridH <= ImGui::GetContentRegionAvail().y + 0.5f;
  if (ImGui::GetFrameCount() > 30) {
    // (tests: the grid's layout, and whether it is all in sight without a scroll, logged when they change, once the
    // launcher's first frames have laid it out)
    static std::string sSaid;
    char said[200];
    std::snprintf(said, sizeof(said), "%d cards, %d columns, %d rows, card %.0fx%.0f, %s%s", g.n, g.cols, g.rows,
                  g.cardW, g.cardH, gridH <= ImGui::GetContentRegionAvail().y + 0.5f ? "all in view" : "scrolls",
                  g.mode == GamesGrid::kTight     ? ", tight"
                  : g.mode == GamesGrid::kCompact ? ", compact"
                  : g.showState                   ? ""
                                                  : ", states in the marks");
    if (sSaid != said) {
      sSaid = said;
      std::printf("[launcher] your games grid: %s\n", said);
      std::fflush(stdout);
    }
  }
}

// Under the grid: its own part opened (a card's notes and sheet go there), or closed again
void cardGridAfter(bool open) {
  GamesGrid& g = sGrid;
  if (g.afterOpen) {
    g.afterMeasured = std::max(g.afterMeasured, ImGui::GetCursorPosY() - g.afterStart); // (what it holds, as it closes)
    ImGui::EndChild();
    g.afterOpen = false;
  }
  if (open) {
    ImGui::SetCursorScreenPos(ImVec2(g.left, g.afterTop));
    ImGui::BeginChild("yg_after", ImVec2(g.fullW, g.afterH), ImGuiChildFlags_None);
    g.afterOpen = true;
    if (g.afterStart < 0.f) {
      g.afterStart = ImGui::GetCursorPosY();
    }
  }
}

// The grid done: what was under it measured for the next frame, the cursor under all of it
void cardGridEnd() {
  GamesGrid& g = sGrid;
  if (!g.on) {
    return;
  }
  cardGridAfter(false);
  sGridAfterH = g.afterMeasured;
  ImGui::SetCursorScreenPos(ImVec2(g.left, g.afterTop + g.afterH));
  ImGui::Dummy(ImVec2(0, 0)); // (the wing's content reaches the foot of what is under the grid)
  g.on = false;
}

// One card of the grid, in the next cell: its paper (green-tinted once linked), the mark and the name, its state
// under the name, and along its foot the (i) (What it adds) and the main button
LinePress gameCard(ImDrawList* dl, float scale, const char* name, const char* state, bool linked, const char* mainId,
                   const char* moreId, bool sparkle) {
  GamesGrid& g = sGrid;
  LinePress p;
  cardGridAfter(false); // (the last card's notes and sheet went under the grid)
  dl = ImGui::GetWindowDrawList();
  const int i = g.i++;
  const int col = i % g.cols, row = i / g.cols;
  const ImVec2 a(g.left + static_cast<float>(col) * (g.cardW + g.gap), g.top + static_cast<float>(row) * (g.cardH + g.gap));
  const ImVec2 b(a.x + g.cardW, a.y + g.cardH);
  const bool lit = i < 8 && sCardLit[i];
  const bool whole = g.mode == GamesGrid::kWhole, tight = g.mode == GamesGrid::kTight;
  const float frameH = g.frameH;
  const float infoW = g.infoW;
  const float textScale = cardTextScale();
  const float lineH = ImGui::GetTextLineHeight() * textScale;
  const float r = lineH * 0.42f;
  // the paper
  launcherStrip(dl, a, b, scale, linked ? IM_COL32(214, 240, 206, 255) : IM_COL32(255, 250, 238, 255));
  dl->AddRect(a, b, lit ? IM_COL32(190, 140, 40, 230) : IM_COL32(86, 66, 52, 110), 4.f * scale, 0,
              lit ? std::max(1.5f, 2.2f * scale) : std::max(1.f, 1.2f * scale));
  // a name in room wide from x, y: whole, a little narrower, on two lines where the card has them, else cut short
  auto drawName = [&](float x, float y, float room, int lines, float minNarrow) {
    const float natW = ImGui::CalcTextSize(name).x;
    ImGui::SetCursorScreenPos(ImVec2(x, y));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertU32ToFloat4(kInk));
    if (natW <= room) {
      ImGui::TextUnformatted(name);
    } else if (natW * minNarrow <= room) {
      const float fs = ImGui::GetFontSize() * (room / natW);
      dl->AddText(ImGui::GetFont(), fs, ImVec2(x, y + (lineH - fs) * 0.5f), ImGui::GetColorU32(ImGuiCol_Text), name);
      ImGui::Dummy(ImVec2(room, lineH));
    } else if (lines == 2) {
      ImGui::PushTextWrapPos(x + room - ImGui::GetWindowPos().x); // (the wrap is in the window's coordinates)
      ImGui::TextUnformatted(name);
      ImGui::PopTextWrapPos();
    } else {
      ImGui::TextUnformatted(fit(name, room).c_str());
    }
    ImGui::PopStyleColor();
  };
  if (!tight) {
    // the mark and the name (its state in a tooltip), on the card's first line(s); its state under them
    ImGui::SetWindowFontScale(textScale);
    const float nameX = a.x + g.pad + r * 2.f + 6.f * scale;
    const float textRight = b.x - g.pad;
    const float nameRoom = textRight - nameX - (sparkle ? 16.f * scale : 0.f);
    const float namesH = lineH * static_cast<float>(g.nameLines);
    const float headH = whole ? namesH + (g.showState ? lineH : 0.f) : lineH;
    // (the name and state centred over the foot)
    const float headTop = a.y + std::max(g.pad, (g.cardH - g.pad - frameH - headH) * 0.5f);
    const float topY = headTop + (headH - namesH - (g.showState ? lineH : 0.f)) * 0.5f;
    const float natW = ImGui::CalcTextSize(name).x;
    const int ownLines =
        natW * cardNarrow() > nameRoom && g.nameLines >= 2 && ImGui::CalcTextSize(name, nullptr, false, nameRoom).y <= lineH * 2.f + 1.f
            ? 2
            : 1;
    stateMark(dl, ImVec2(a.x + g.pad + r, topY + namesH * 0.5f), r, linked, scale);
    if (sparkle) {
      launcherSparkle(dl, ImVec2(textRight - 8.f * scale, topY + lineH * 0.5f), 5.f * scale, kGold);
    }
    drawName(nameX, topY + (namesH - lineH * static_cast<float>(ownLines)) * 0.5f, nameRoom, ownLines,
             whole ? cardNarrow() : 0.75f);
    if (ImGui::IsItemHovered()) {
      ImGui::SetTooltip("%s: %s", name, state);
    }
    if (g.showState) {
      ImGui::SetCursorScreenPos(ImVec2(nameX, topY + namesH));
      const std::string shown = fit(state, textRight - nameX);
      if (linked) {
        ImGui::TextColored(ImVec4(0.22f, 0.50f, 0.25f, 1.f), "%s", shown.c_str());
      } else {
        ImGui::TextDisabled("%s", shown.c_str());
      }
      if (ImGui::IsItemHovered() && shown != state) {
        ImGui::SetTooltip("%s: %s", name, state);
      }
    }
    ImGui::SetWindowFontScale(1.f);
  }
  // along its foot the i (What it adds, a round paper button) and the main button (tight: the card's one button, its
  // mark and name on it)
  const float footY = b.y - g.pad - frameH;
  bool cardLit = false;
  auto focusLog = [&](const char* what) {
    // (tests: the card reached, and by what: a controller's or the keyboard's focus, the pointer's hover)
    static std::string sLast;
    char said[160];
    std::snprintf(said, sizeof(said), "card %d (row %d, column %d) %s %s: %s", i + 1, row + 1, col + 1, what,
                  ImGui::IsItemFocused() ? "focused" : "hovered", name);
    if (sLast != said) {
      sLast = said;
      std::printf("[launcher] your games %s\n", said);
      std::fflush(stdout);
    }
  };
  if (moreId != nullptr) {
    ImGui::SetCursorScreenPos(ImVec2(a.x + g.pad, footY + (frameH - infoW) * 0.5f));
    ImGui::PushID(moreId);
    p.more = ImGui::InvisibleButton("##info", ImVec2(infoW, infoW), ImGuiButtonFlags_EnableNav);
    launcherClipCheck("info");
    ImGui::PopID();
    if (const char* hash = std::strstr(moreId, "##")) {
      testItem(hash + 2);
    }
    infoFocusBack(moreId);
    const bool on = ImGui::IsItemHovered() || (ImGui::IsItemFocused() && ImGui::GetIO().NavVisible);
    if (ImGui::IsItemFocused()) {
      sLineFocused = true;
    }
    if (on) {
      cardLit = true;
      focusLog("What it adds");
    }
    const ImVec2 c((ImGui::GetItemRectMin().x + ImGui::GetItemRectMax().x) * 0.5f,
                   (ImGui::GetItemRectMin().y + ImGui::GetItemRectMax().y) * 0.5f);
    dl->AddCircleFilled(c, infoW * 0.5f, on ? IM_COL32(254, 228, 160, 255) : IM_COL32(250, 242, 222, 255));
    dl->AddCircle(c, infoW * 0.5f, IM_COL32(86, 66, 52, 255), 0, std::max(1.5f, 2.f * scale));
    ImFont* f = gLauncherFonts.heading;
    const float fs = infoW * 0.62f;
    const ImVec2 ts = f->CalcTextSizeA(fs, FLT_MAX, 0.f, "i");
    dl->AddText(f, fs, ImVec2(c.x - ts.x * 0.5f, c.y - ts.y * 0.5f), kInk, "i");
    if (on) {
      launcherPoint(ImGui::GetItemRectMin(), ImGui::GetItemRectMax());
      if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", portTr("What it adds"));
      }
    }
  }
  const float mainX = a.x + g.pad + (moreId != nullptr ? infoW + 4.f * scale : 0.f);
  ImGui::SetCursorScreenPos(ImVec2(mainX, footY));
  const ImVec2 mainSize(b.x - g.pad - mainX, frameH);
  if (tight) {
    // the one button: its words the game's name (its mark at its left), its id the main button's (what it does: in
    // its tooltip)
    const char* hash = std::strstr(mainId, "##");
    p.main = launcherButton(hash != nullptr ? hash : mainId, mainSize, scale);
    p.mainMin = ImGui::GetItemRectMin(), p.mainMax = ImGui::GetItemRectMax();
    const ImVec2 bmin = ImGui::GetItemRectMin(), bmax = ImGui::GetItemRectMax();
    const float cy = (bmin.y + bmax.y) * 0.5f;
    const float markR = lineH * 0.38f;
    stateMark(dl, ImVec2(bmin.x + 8.f * scale + markR, cy), markR, linked, scale);
    const float nx = bmin.x + 14.f * scale + markR * 2.f;
    const float room = bmax.x - 8.f * scale - nx;
    const float natW = ImGui::CalcTextSize(name).x;
    ImFont* font = ImGui::GetFont();
    const float full = ImGui::GetFontSize();
    if (natW * 0.75f <= room) {
      // one line, a little narrower where it must be
      const float fs = natW > room ? full * (room / natW) : full;
      dl->AddText(font, fs, ImVec2(nx, cy - fs * 0.5f), kInk, name);
    } else {
      // two smaller lines, broken at the last space that lets the first fit (each cut short only if still too long)
      const float fs = std::min(full * 0.78f, (bmax.y - bmin.y - 4.f * scale) * 0.5f);
      const std::string all(name);
      size_t cut = std::string::npos;
      for (size_t sp = all.find(' '); sp != std::string::npos; sp = all.find(' ', sp + 1)) {
        if (font->CalcTextSizeA(fs, FLT_MAX, 0.f, all.substr(0, sp).c_str()).x <= room) {
          cut = sp;
        }
      }
      const float k = full / fs; // (fit() measures at the page's size)
      const std::string l1 = cut != std::string::npos ? all.substr(0, cut) : fit(all, room * k);
      const std::string l2 = cut != std::string::npos ? fit(all.substr(cut + 1), room * k) : std::string();
      if (l2.empty()) {
        dl->AddText(font, fs, ImVec2(nx, cy - fs * 0.5f), kInk, l1.c_str());
      } else {
        dl->AddText(font, fs, ImVec2(nx, cy - fs), kInk, l1.c_str());
        dl->AddText(font, fs, ImVec2(nx, cy), kInk, l2.c_str());
      }
    }
    if (ImGui::IsItemHovered()) {
      const char* end = hash != nullptr ? hash : mainId + std::strlen(mainId);
      ImGui::SetTooltip("%s: %s (%.*s)", name, state, static_cast<int>(end - mainId), mainId);
    }
  } else {
    p.main = launcherOpenButton(mainId, mainSize, scale);
    p.mainMin = ImGui::GetItemRectMin(), p.mainMax = ImGui::GetItemRectMax();
  }
  if (const char* hash = std::strstr(mainId, "##")) {
    testItem(hash + 2);
  }
  if (sFocusLineMain) {
    ImGui::FocusItem(); // (the footlights' games section asked for: the first card's button)
    ImGui::SetNavCursorVisible(true);
    sFocusLineMain = false;
  }
  if (ImGui::IsItemFocused()) {
    sLineFocused = true;
  }
  if (ImGui::IsItemHovered() || (ImGui::IsItemFocused() && ImGui::GetIO().NavVisible)) {
    cardLit = true;
    focusLog("main button");
  }
  if (i < 8) {
    sCardLit[i] = cardLit || ImGui::IsMouseHoveringRect(a, b);
  }
  cardGridAfter(true); // (the line's notes and sheet: under the grid)
  return p;
}

LinePress gameLine(ImDrawList* dl, float scale, float left, float width, const char* name, const char* state,
                   bool linked, const char* mainId, const char* moreId, bool sparkle) {
  if (sGrid.on) {
    return gameCard(dl, scale, name, state, linked, mainId, moreId, sparkle);
  }
  if (sLineCompact) {
    return gameLineCompact(dl, scale, left, width, name, state, linked, mainId, moreId);
  }
  auto buttonW = [&](const char* id) {
    return ImGui::CalcTextSize(id, ImGui::FindRenderedTextEnd(id)).x + 44.f * scale;
  };
  const float gap = 10.f * scale;
  // (every line's buttons the same widths, the widest of the list's, and every line on one row or every line on
  // two: one layout for all, the main buttons and What it adds in columns)
  const float ownMainW = buttonW(mainId);
  const float mainW = std::max(ownMainW, sLineLast[sLineSet].mainW);
  sLineCur[sLineSet].mainW = std::max(sLineCur[sLineSet].mainW, ownMainW);
  const float ownMoreW = moreId != nullptr ? buttonW(moreId) : 0.f;
  const float moreW = std::max(ownMoreW, sLineLast[sLineSet].buttonsW);
  sLineCur[sLineSet].buttonsW = std::max(sLineCur[sLineSet].buttonsW, ownMoreW);
  const float buttonsW = mainW + (moreId != nullptr ? gap + moreW : 0.f);
  const float nameW = ImGui::CalcTextSize(name).x + (state[0] ? 12.f * scale + ImGui::CalcTextSize(state).x : 0.f) +
                      (sparkle ? 20.f * scale : 0.f);
  const bool ownOneRow = nameW + 16.f * scale + buttonsW <= width;
  sLineCur[sLineSet].under = sLineCur[sLineSet].under || !ownOneRow;
  const bool oneRow = ownOneRow && !sLineLast[sLineSet].under;
  const float rowTop = ImGui::GetCursorScreenPos().y;
  const float frameH = ImGui::GetFrameHeight();
  const float textY = oneRow ? rowTop + (frameH - ImGui::GetTextLineHeight()) * 0.5f : rowTop;
  float x = left;
  if (sparkle) {
    launcherSparkle(dl, ImVec2(x + 6.f * scale, textY + ImGui::GetTextLineHeight() * 0.5f), 5.f * scale, kGold);
    x += 20.f * scale;
  }
  ImGui::SetCursorScreenPos(ImVec2(x, textY));
  ImGui::TextUnformatted(name);
  if (state[0]) {
    ImGui::SameLine(0, 12.f * scale);
    if (linked) {
      ImGui::TextColored(ImVec4(0.22f, 0.50f, 0.25f, 1.f), "%s", state);
    } else {
      ImGui::TextDisabled("%s", state);
    }
  }
  ImGui::SetCursorScreenPos(oneRow ? ImVec2(left + width - buttonsW, rowTop)
                                   : ImVec2(left, ImGui::GetItemRectMax().y + 6.f * scale));
  LinePress p;
  p.main = launcherOpenButton(mainId, ImVec2(mainW, 0), scale);
  p.mainMin = ImGui::GetItemRectMin(), p.mainMax = ImGui::GetItemRectMax();
  if (const char* hash = std::strstr(mainId, "##")) {
    testItem(hash + 2);
  }
  if (sFocusLineMain) {
    ImGui::FocusItem(); // (the footlights' games section asked for: its first line's button)
    ImGui::SetNavCursorVisible(true);
    sFocusLineMain = false;
  }
  if (ImGui::IsItemFocused()) {
    sLineFocused = true;
  }
  if (moreId != nullptr) {
    ImGui::SameLine(0, gap);
    p.more = launcherButton(moreId, ImVec2(moreW, 0), scale);
    if (const char* hash = std::strstr(moreId, "##")) {
      testItem(hash + 2);
    }
    infoFocusBack(moreId);
    if (ImGui::IsItemFocused()) {
      sLineFocused = true;
    }
  }
  return p;
}

// $TTYD_LAUNCHER_YG_SHOW (tests, screenshots): Your games scrolled to the top of the view it is in, from here (a
// phone held upright has it below the fold: its still showed the disc card alone)
void ygShow() {
  static const bool sShow = SDL_getenv("TTYD_LAUNCHER_YG_SHOW") != nullptr;
  if (!sShow) {
    return;
  }
  ImGui::SetScrollFromPosY(ImGui::GetCursorScreenPos().y - ImGui::GetWindowPos().y, 0.f);
  static bool sSaid = false;
  if (!sSaid) {
    sSaid = true;
    std::printf("[launcher] your games scrolled into view\n");
    std::fflush(stdout);
  }
}

// What a game adds (a card's (i), a line's What it adds): a pop-up over the page in the launcher's own look (as Quit
// Paper Cut?), the page behind it dimmed and left where it was, the game's name heading what body() draws, buttons()
// along its foot beside Close. Its room is the stage inside the screen's safe area, over the controller's prompts
// (sPopupMin, sPopupMax: the launcher's frame sets them); its words scroll inside it where they are taller than that (a phone). Touch, mouse, keyboard and
// controller alike: the (i) opens it (a tap, a click, Enter or A; sGameInfoOpen) and the focus goes into it, on
// Close; Close, B, Escape, the mouse's back or a press outside it closes it, and the focus goes back to the (i)
// (infoFocusBack). The right stick and Page Up/Down scroll its words. One at a time, by a fixed id (the same from a
// card, a line or the page under the discs); true once it is closed. (tests: items yg_info_close and yg_info_outside,
// a place on the dimmed page outside it)
const ImGuiID kGameInfoId = ImHashStr("yg_info");
bool sGameInfoOpen = false;  // opened at its next drawing
int sGameInfoFrame = -10;    // the last frame it was open (the controller's prompts: Choose, Close)
ImVec2 sPopupMin, sPopupMax; // its room this frame
template <typename Body, typename Buttons>
bool gameInfo(const char* title, float scale, bool pad, Body body, Buttons buttons) {
  static int sFocusFirst = 0; // (frames left to put the focus on Close: its first frames lay the rows out)
  bool justOpened = false;
  if (sGameInfoOpen) {
    sGameInfoOpen = false;
    ImGui::OpenPopupEx(kGameInfoId);
    sFocusFirst = 3;
    justOpened = true;
    sGameInfoPad = pad;
  }
  if (!ImGui::IsPopupOpen(kGameInfoId, ImGuiPopupFlags_None)) {
    return true;
  }
  // its room, a margin inside it; as wide as reads well, never wider than the room
  const ImVec2 screen = ImGui::GetIO().DisplaySize;
  const bool roomSet = sPopupMax.x > sPopupMin.x && sPopupMax.y > sPopupMin.y;
  const float margin = 10.f * scale;
  const ImVec2 lo((roomSet ? sPopupMin.x : 0.f) + margin, (roomSet ? sPopupMin.y : 0.f) + margin);
  const ImVec2 hi((roomSet ? sPopupMax.x : screen.x) - margin, (roomSet ? sPopupMax.y : screen.y) - margin);
  const float w = std::max(160.f * scale, std::min(hi.x - lo.x, 560.f * scale));
  const float maxH = std::max(120.f * scale, hi.y - lo.y);
  const ImVec2 padding(std::min(22.f * scale, w * 0.05f), (maxH < 320.f * scale ? 10.f : 16.f) * scale);
  ImGui::SetNextWindowPos(ImVec2((lo.x + hi.x) * 0.5f, (lo.y + hi.y) * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSizeConstraints(ImVec2(w, 0.f), ImVec2(w, maxH));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, padding);
  const bool shown = ImGui::BeginPopupEx(kGameInfoId, ImGuiWindowFlags_Modal | ImGuiWindowFlags_NoMove |
                                                          ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoTitleBar |
                                                          ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize |
                                                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
  ImGui::PopStyleVar();
  if (!shown) {
    return false;
  }
  sGameInfoFrame = ImGui::GetFrameCount();
  ImGuiWindow* win = ImGui::GetCurrentWindow();
  launcherHeading(title, scale);
  // the words: as tall as they are, up to the room left over the Close row (its height as last drawn); past that
  // they scroll, the pop-up itself never
  static float sTailH = 0.f;
  const float tailH = sTailH > 0.f ? sTailH : ImGui::GetTextLineHeight() + 16.f * scale + ImGui::GetStyle().ItemSpacing.y * 3.f;
  const float used = ImGui::GetCursorScreenPos().y - win->Pos.y;
  const float bodyMax = std::max(ImGui::GetTextLineHeight() * 2.f, maxH - used - tailH - padding.y - 1.f);
  ImGui::SetNextWindowSizeConstraints(ImVec2(0.f, 0.f), ImVec2(FLT_MAX, bodyMax));
  ImGui::BeginChild("##yg_info_body", ImVec2(0.f, 0.f),
                    ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_NavFlattened);
  body();
  if (ImGui::GetScrollMaxY() > 0.f) {
    // (a controller's right stick, the keyboard's Page Up and Page Down: the words scrolled, as the wheel and a finger)
    const float stick = ImGui::GetKeyData(ImGuiKey_GamepadRStickDown)->AnalogValue -
                        ImGui::GetKeyData(ImGuiKey_GamepadRStickUp)->AnalogValue;
    float dy = std::fabs(stick) > 0.2f ? stick * ImGui::GetTextLineHeight() * 18.f * ImGui::GetIO().DeltaTime : 0.f;
    if (ImGui::IsKeyPressed(ImGuiKey_PageDown)) {
      dy += ImGui::GetWindowHeight() * 0.8f;
    } else if (ImGui::IsKeyPressed(ImGuiKey_PageUp)) {
      dy -= ImGui::GetWindowHeight() * 0.8f;
    }
    if (dy != 0.f) {
      ImGui::SetScrollY(std::clamp(ImGui::GetScrollY() + dy, 0.f, ImGui::GetScrollMaxY()));
    }
  }
  ImGui::EndChild();
  const float tailTop = ImGui::GetCursorScreenPos().y;
  ImGui::Spacing();
  // the bottom row, always in sight: the game's buttons from the left (on more lines where they don't all fit),
  // Close at the right of their last line, level with it, or under it at the right where that line has no room
  // (with a controller, the prompts under the stage say B closes it too: drawPrompts)
  const char* closeLabel = portTrLabel("Close##yg_info_close");
  static float sCloseW = 0.f, sCloseH = 0.f; // (its size as last drawn)
  const float closeW =
      sCloseW > 0.f ? sCloseW : ImGui::CalcTextSize(closeLabel, ImGui::FindRenderedTextEnd(closeLabel)).x + 44.f * scale;
  const float closeH = sCloseH > 0.f ? sCloseH : ImGui::GetFrameHeight();
  const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
  buttons();
  const ImVec2 lastMin = ImGui::GetItemRectMin(), last = ImGui::GetItemRectMax(); // (the last button's)
  if (last.x + 10.f * scale + closeW <= right) {
    // (its foot level with the line's; a taller Close never reaching above the line, over the words or the line
    // before)
    ImGui::SetCursorScreenPos(ImVec2(right - closeW, std::max(lastMin.y, last.y - closeH)));
  } else {
    ImGui::SetCursorScreenPos(ImVec2(right - closeW, ImGui::GetCursorScreenPos().y));
  }
  const bool close = launcherButton(closeLabel, ImVec2(0, 0), scale, LauncherButton::Primary);
  testItem("yg_info_close");
  ImGui::SetItemDefaultFocus(); // (where the focus goes as it opens: Close)
  sCloseW = ImGui::GetItemRectSize().x;
  sCloseH = ImGui::GetItemRectSize().y;
  ImGui::SetCursorScreenPos(ImVec2(ImGui::GetCursorScreenPos().x, std::max(ImGui::GetCursorScreenPos().y, last.y)));
  ImGui::Dummy(ImVec2(0.f, 4.f * scale)); // (the buttons' torn edges and shadows inside it, never cut off)
  sTailH = ImGui::GetCursorScreenPos().y - tailTop;
  if (sFocusFirst > 0) {
    ImGui::FocusItem(); // (a controller's and the keyboard's focus starts on Close)
    ImGui::SetNavCursorVisible(pad);
    sFocusFirst--;
  }
  // (not on the frame it opened: that press opened it)
  const bool inside = ImGui::IsMouseHoveringRect(win->Pos, ImVec2(win->Pos.x + win->Size.x, win->Pos.y + win->Size.y), false);
  const bool outside = !justOpened && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !inside;
  const bool back = !justOpened && (ImGui::IsKeyPressed(ImGuiKey_Escape, false) || ImGui::IsMouseClicked(3));
  testRect("yg_info_outside", ImRect(ImVec2(0.f, 0.f), win->Pos)); // (above and left of it: the dimmed page)
  if (close || outside || back) {
    ImGui::CloseCurrentPopup();
  }
  ImGui::EndPopup();
  return !ImGui::IsPopupOpen(kGameInfoId, ImGuiPopupFlags_None);
}

// Link... (or Change...) of a game that takes a file or a folder (Super Paper Mario, Sticker Star): a small choice
// right at its button, a pop-up over the page (never under the cards), kept on screen: the file (its kinds named)
// or the folder. Every platform alike: Android's file picker can't pick a folder, so the button can't open one
// picker for both. Touch, mouse, keyboard and controller: the focus starts on the file; A, Enter, a click or a tap
// chooses; B, Escape, the mouse's back or a press outside closes it (drawPrompts: Choose and Back). Logged as the
// lines' presses are. id: the line's ("spm_link": its pop-up "###spm_link_ask", items spm_link_file, _folder).
enum class LinkChoice { None, File, Folder };
LinkChoice linkChoice(const char* id, const char* game, bool linked, const LinePress& p, const char* fileKinds,
                      const char* folderLabel, bool pad, float scale) {
  static std::string sOpen; // (the line whose choice is open)
  static bool sFocusFirst = false;
  static ImVec2 sSize; // (its size last frame: placed by it)
  const char* verb = linked ? "Change..." : "Link...";
  char popup[64];
  std::snprintf(popup, sizeof(popup), "###%s_ask", id);
  if (p.main) {
    ImGui::OpenPopup(popup);
    sOpen = id;
    sFocusFirst = true;
    sSize = ImVec2(0, 0);
    std::printf("[launcher] %s: %s (a file or a folder)\n", game, verb);
    std::fflush(stdout);
    launcherSound(LauncherSound::Turn);
  }
  if (!ImGui::IsPopupOpen(popup)) {
    if (sOpen == id) {
      sOpen.clear(); // (closed without a choice: B, Escape, a press outside)
      std::printf("[launcher] %s: %s closed\n", game, verb);
      std::fflush(stdout);
      launcherSound(LauncherSound::Back);
    }
    return LinkChoice::None;
  }
  sLinkChoiceFrame = ImGui::GetFrameCount();
  char fileId[64], folderId[64];
  std::snprintf(fileId, sizeof(fileId), "%s_file", id);
  std::snprintf(folderId, sizeof(folderId), "%s_folder", id);
  const std::string file = std::string(portTrf("A file (%s)...", fileKinds)) + "###" + fileId;
  const std::string folder = std::string(portTr(folderLabel)) + "###" + folderId;
  // its place: under the button where it fits, else over it; inside the screen's edges either way
  const float inner = 10.f * scale, margin = 8.f * scale, gap = 4.f * scale;
  const auto labelW = [&](const std::string& s) {
    return ImGui::CalcTextSize(s.c_str(), ImGui::FindRenderedTextEnd(s.c_str())).x + 44.f * scale;
  };
  const float buttonW = std::max({labelW(file), labelW(folder), p.mainMax.x - p.mainMin.x});
  const ImVec2 want(std::max(sSize.x, buttonW + 2.f * inner),
                    std::max(sSize.y, 2.f * ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.y + 2.f * inner));
  const ImVec2 screen = ImGui::GetIO().DisplaySize;
  float x = p.mainMin.x, y = p.mainMax.y + gap;
  if (y + want.y > screen.y - margin) {
    y = p.mainMin.y - gap - want.y;
  }
  x = std::max(margin, std::min(x, screen.x - margin - want.x));
  y = std::max(margin, std::min(y, screen.y - margin - want.y));
  ImGui::SetNextWindowPos(ImVec2(x, y), ImGuiCond_Always);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(inner, inner));
  const bool shown = ImGui::BeginPopup(popup, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                                                  ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize);
  ImGui::PopStyleVar();
  if (!shown) {
    return LinkChoice::None;
  }
  ImGui::BringWindowToDisplayFront(ImGui::GetCurrentWindow()); // (over the cards and their sheets, always)
  const bool pickFile = launcherOpenButton(file.c_str(), ImVec2(buttonW, 0), scale);
  testItem(fileId);
  if (sFocusFirst) {
    ImGui::FocusItem(); // (a controller's and the keyboard's focus starts here)
    ImGui::SetNavCursorVisible(pad);
    sFocusFirst = false;
  }
  const bool pickFolder = launcherOpenButton(folder.c_str(), ImVec2(buttonW, 0), scale);
  testItem(folderId);
  const bool back = ImGui::IsKeyPressed(ImGuiKey_Escape, false) || ImGui::IsMouseClicked(3);
  sSize = ImGui::GetWindowSize();
  if (pickFile || pickFolder || back) {
    ImGui::CloseCurrentPopup();
  }
  ImGui::EndPopup();
  if (pickFile || pickFolder) {
    sOpen.clear();
    std::printf("[launcher] %s: %s (%s picker)\n", game, verb, pickFile ? "file" : "folder");
    std::fflush(stdout);
    return pickFile ? LinkChoice::File : LinkChoice::Folder;
  }
  return LinkChoice::None;
}

// Your games, under the discs: the same games, words and links as the Settings page's Your games
// (port/settings/features/your_games.cpp), through each link's own pickers (nothing is linked here by itself): a
// line each for Paper Mario 64 (docs/ROM_LINK.md, pm64_link.cpp), Super Paper Mario (spm_link.cpp), Sticker Star
// (ss_link.cpp; PORT_STICKER_STAR) and the remake's folder (music.cpp), the last three where the Settings page shows
// them (their switches). Each line: its name and
// state, Link... (its picker; Paper Mario 64: Link <file> for a ROM found in the user folder or Downloads, so a
// controller alone does it) or Change... once linked, and What it adds, which opens what linking unlocks in a pop-up
// over the page (gameInfo; Paper Mario 64's with Settings and, while nothing is linked, Don't show again, which takes its sparkle away).
// Turn on all Paper Mario 64 content?, once a ROM is linked, is a card over the stage (launcher_onboard.h). Its
// height into l.pm64H for the list above. wing: the footlights' right wing (drawGamesWing), its own heading above and
// the language in the left wing: the lines alone. Super Paper Mario, Sticker Star and the remake show once linked too
// (Add a game links them whatever their Labs).
void drawPm64(Launcher& l, float scale, bool wing = false) {
  const float top = ImGui::GetCursorScreenPos().y;
  const char* said = portPm64LinkPoll(); // (a ROM picked or dropped is linked here)
  const int v = portPm64Linked();
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const float left = ImGui::GetCursorScreenPos().x;
  const float width = ImGui::GetContentRegionAvail().x;
  const bool spmShown = portLabOn("spm_link") || portSpmLinked();
#if PORT_STICKER_STAR
  const bool ssShown = portLabOn("ss_link") || portSsLinked();
#else
  const bool ssShown = false; // (stashed, port/include/port/labs.h: no line)
#endif
  const bool remakeShown = portLabOn("remake_music") || portRemakeMusicFolder()[0] != '\0' ||
                           portRemakeFolderNotFound()[0] != '\0';
  // the game whose What it adds is open, a pop-up over the page (gameInfo; 0 Paper Mario 64, 1 Super Paper Mario, 2
  // the remake, 3 Sticker Star; -1 none); $TTYD_LAUNCHER_YG_MORE (tests, screenshots): that one open at the start
  static int sMore = [] {
    const char* e = SDL_getenv("TTYD_LAUNCHER_YG_MORE");
    const int game = e != nullptr ? std::atoi(e) : -1;
    sGameInfoOpen = game >= 0;
    return game;
  }();
  lineListStart(wing ? 1 : 0);
  if (!wing) {
    ImGui::Dummy(ImVec2(0, 4.f * scale));
    const float lineY = ImGui::GetCursorScreenPos().y;
    dl->AddLine(ImVec2(left, lineY), ImVec2(left + width, lineY), IM_COL32(86, 66, 52, 90), std::max(1.f, 1.5f * scale));
    ygShow(); // (tests: Your games under the discs, scrolled to)
    ImGui::Dummy(ImVec2(0, 6.f * scale));
    ImGui::TextUnformatted(portTr("Your games"));
    ImGui::Dummy(ImVec2(0, 2.f * scale));
  }
  const float gap = 10.f * scale;
  auto buttonW = [&](const char* id) {
    return ImGui::CalcTextSize(id, ImGui::FindRenderedTextEnd(id)).x + 44.f * scale;
  };
  // a button beside the last where it fits in the part it is in (What it adds' pop-up), else under it
  auto beside = [&](const char* id) {
    if (ImGui::GetItemRectMax().x + gap + buttonW(id) <= ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x) {
      ImGui::SameLine(0, gap);
    }
  };
  static const char* const kMoreIds[4] = {"pm64_more", "spm_more", "remake_more", "ss_more"};
  static char sMoreIds[4][128];
  auto moreId = [&](int game, const char* id) {
    std::snprintf(sMoreIds[game], sizeof(sMoreIds[game]), "%s##%s", portTr("What it adds"), id);
    return sMoreIds[game];
  };
  auto openInfo = [&](int game) {
    sMore = game;
    sGameInfoOpen = true;
    std::printf("[launcher] your games: What it adds %d opened\n", game); // (tests)
    std::fflush(stdout);
    launcherSound(LauncherSound::Turn);
  };
  // game's What it adds, while it is the one open; once closed (Close, B, a press outside, Settings), the focus back
  // on its (i)
  auto info = [&](int game, const char* title, auto body, auto buttons) {
    if (sMore != game || !gameInfo(title, scale, l.pad, body, buttons)) {
      return;
    }
    sMore = -1;
    sFocusInfo = kMoreIds[game];
    sFocusInfoFrame = ImGui::GetFrameCount();
    std::printf("[launcher] your games: What it adds %d closed\n", game); // (tests)
    std::fflush(stdout);
    launcherSound(LauncherSound::Back);
  };
  if (wing) {
    // the wing: Your games as a grid of cards (cardGridStart), every game in sight
    std::vector<const char*> names = {portTr("Paper Mario 64")};
    if (spmShown) {
      names.push_back(portTr("Super Paper Mario"));
    }
    if (ssShown) {
      names.push_back(portTr("Sticker Star"));
    }
    if (remakeShown) {
      names.push_back(portTr("The remake"));
    }
    cardGridStart(scale, width, names,
                  remakeShown && portRemakeMusicFolder()[0] == 0 && portRemakeFolderNotFound()[0] != 0);
  }
  // (in What it adds' pop-up: it closes as the Settings tab opens)
  auto settingsButton = [&](const char* id, const char* tab) {
    if (launcherButton(portTrLabel(id), ImVec2(0, 0), scale)) {
      ImGui::CloseCurrentPopup();
      portSettingsShowTab(tab);
      l.wantTab = kTabSettings;
      launcherSound(LauncherSound::Select);
    }
  };

  {
    // (tests: each game's line and its state, logged when they change)
    static std::string sLogged;
    char lines[200];
    std::snprintf(lines, sizeof(lines), "Paper Mario 64 %s, Super Paper Mario %s, Sticker Star %s, the remake %s",
                  v != PM64_NONE ? "linked" : "not linked",
                  !spmShown ? "hidden" : portSpmLinked() ? "linked" : "not linked",
                  !ssShown ? "hidden" : portSsLinked() ? "linked" : "not linked",
                  !remakeShown                      ? "hidden"
                  : portRemakeMusicFolder()[0]      ? "linked"
                  : portRemakeFolderNotFound()[0]   ? "not found"
                                                    : "not linked");
    if (sLogged != lines) {
      sLogged = lines;
      std::printf("[launcher] your games: %s\n", lines);
      std::fflush(stdout);
    }
  }

  // ---- Paper Mario 64 ----
  {
    const bool card = v == PM64_NONE && launcherPm64CardWanted(); // (its sparkle, until Don't show again)
    const char* found = v == PM64_NONE ? portPm64LinkFound(0) : nullptr;
    std::string mainId;
    bool foundPlain = false; // (the file found too long a name for its button: plain Link)
    if (v != PM64_NONE) {
      mainId = portTrLabel("Change...##pm64_pick");
    } else if (found != nullptr) {
      // the file found named on its button where the whole name fits (the line kept to one row); else plain Link, the
      // name in the line's state (a label is never cut off mid-word)
      char label[300];
      std::snprintf(label, sizeof(label), portTr("Link %s"), fileName(found).c_str());
      const bool named = sGrid.on ? ImGui::CalcTextSize(label).x + 34.f * scale <= sGrid.mainW // (a card: its button's room)
                                  : ImGui::CalcTextSize(label).x <= std::max(70.f * scale, width * 0.2f) + ImGui::CalcTextSize(portTr("Link %s")).x;
      foundPlain = !named;
      mainId = std::string(named ? label : portTr("Link")) + "##pm64_found";
    } else {
      mainId = portTrLabel("Link...##pm64_pick");
    }
    char state[128];
    if (v != PM64_NONE) {
      std::snprintf(state, sizeof(state), portTr("Linked (%s)"), portTr(portPm64VersionName(v)));
    } else if (foundPlain) {
      std::snprintf(state, sizeof(state), portTr("Found %s"), fileName(found).c_str()); // (its button plain Link)
    } else {
      std::snprintf(state, sizeof(state), "%s", portTr("Not linked"));
    }
    const LinePress p = gameLine(dl, scale, left, width, portTr("Paper Mario 64"), state, v != PM64_NONE,
                                 mainId.c_str(), moreId(0, "pm64_more"), card);
    if (p.main) {
      if (found != nullptr) {
        portPm64LinkQueue(found);
        launcherSound(LauncherSound::Select);
      } else {
        portPm64LinkPick();
      }
      l.pm64Focus = l.pad;
    }
    if (p.more) {
      openInfo(0);
    }
    if (l.pm64Focus && v != PM64_NONE) {
      l.pm64Focus = false; // (the Link button it was on is Change... now, in the same place)
    }
    {
      info(0, portTr("Paper Mario 64"), [&] {
        launcherPm64CardBody(scale, false, false);
      }, [&] { // (the bottom row's buttons, Close at their right)
        // Settings > Games and mods > Paper Mario 64
        settingsButton("Settings##pm64_settings", "Games and mods/Paper Mario 64");
        if (card) {
          const char* hide = portTrLabel("Don't show again##pm64_card_hide");
          beside(hide);
          if (launcherButton(hide, ImVec2(0, 0), scale)) {
            launcherPm64CardHide();
            ImGui::CloseCurrentPopup();
          }
        }
      });
    }
  }

  // Paper Mario 64's: how the last try went (once linked, the row's Linked says it); linked with the partners off:
  // where to turn them on (under its own line; a phone held sideways: the Settings page says it, the lines keep
  // their room)
  {
    std::string text = v == PM64_NONE ? said : "";
    const int* partners = portSettingsFind("pm64_partners");
    // (only where the part has room for it: a controller's buttons under the page take some)
    if (!sLinePhone && ImGui::GetWindowHeight() > 300.f * scale && !portPresetPm64AskPending() && v != PM64_NONE &&
        (partners == nullptr || *partners == 0)) {
      text += text.empty() ? "" : " ";
      text += portTr("Turn on Paper Mario 64 partners in Settings to meet them.");
    }
    if (!text.empty()) {
      note(text.c_str());
    }
  }

  // ---- Super Paper Mario ----
  if (spmShown) {
    portSpmLinkWork(); // (its pickers' answers taken, as the Settings page does each frame it shows)
    if (!sGrid.on) {
      ImGui::Dummy(ImVec2(0, (sLineCompact ? 0.f : 4.f) * scale));
    }
    const bool linked = portSpmLinked() != 0;
    char state[128];
    if (linked) {
      std::snprintf(state, sizeof(state), portTr("Linked (%s)"),
                    portTr(portSpmRegion()[0] != '\0' ? portSpmRegion() : "release unknown"));
    } else {
      std::snprintf(state, sizeof(state), "%s", portTr("Not linked"));
    }
    const LinePress p =
        gameLine(dl, scale, left, width, portTr("Super Paper Mario"), state, linked,
                 portTrLabel(linked ? "Change...##spm_pick" : "Link...##spm_pick"), moreId(1, "spm_more"), false);
    // Link...: its two forms at the button, linkChoice (an RVZ or WIA file, or the folder Dolphin extracted), on
    // every platform. It once opened the file picker alone, and Android's can't pick a folder; before that,
    // Android's opened What it adds, which an already open sheet (under the cards, out of sight on a handheld) left
    // doing nothing.
    switch (linkChoice("spm_link", "Super Paper Mario", linked, p, ".rvz, .wia", "An extracted folder...", l.pad,
                       scale)) {
    case LinkChoice::File:
      portSpmLinkPickFile();
      break;
    case LinkChoice::Folder:
      portSpmLinkPickFolder();
      break;
    case LinkChoice::None:
      break;
    }
    if (p.more) {
      openInfo(1);
    }
    if (const char* outcome = portSpmLinkOutcome(); outcome[0] != '\0' && !linked) {
      note(portTr(outcome));
    }
    {
      info(1, portTr("Super Paper Mario"), [&] {
        ImGui::TextWrapped("%s", portTr("Mario, Luigi, Peach, Bowser and Mr. L: choose one in Play as"));
        ImGui::TextWrapped("%s", portTr("With the Pixls in the partners' places, each Pixl uses that partner's field "
                                        "abilities and moves."));
        note(portTr("Your own Super Paper Mario: a folder you extracted from your own disc with Dolphin, or an RVZ "
                    "or WIA file of it. It's read on this device only; nothing from it is copied, uploaded or shared. "
                    "A plain .iso or .wbfs file can't be used: its game data is encrypted."));
      }, [&] { // (the bottom row's buttons, Close at their right)
        if (launcherOpenButton(portTrLabel("Choose a folder...##spm_folder"), ImVec2(0, 0), scale)) {
          portSpmLinkPickFolder();
        }
        {
          // (the file's picker here too, beside the folder's, as Link... on the line)
          const char* file = portTrLabel("Choose an RVZ or WIA file...##spm_file");
          beside(file);
          if (launcherOpenButton(file, ImVec2(0, 0), scale)) {
            portSpmLinkPickFile();
          }
        }
        if (linked) {
          // (as Sticker Star's line: Unlink here too)
          const char* un = portTrLabel("Unlink##spm_unlink");
          beside(un);
          if (launcherButton(un, ImVec2(0, 0), scale)) {
            std::printf("[launcher] Super Paper Mario: Unlink\n");
            std::fflush(stdout);
            portSpmLinkUnlinkNow();
            launcherSound(LauncherSound::Back);
          }
        }
        // (as Paper Mario 64's line: Settings, on the game's own page, Games and mods > Super Paper Mario)
        const char* yg = portTrLabel("Settings##spm_settings");
        beside(yg);
        settingsButton("Settings##spm_settings", "Games and mods/Super Paper Mario");
      });
    }
  }

  // ---- Sticker Star (as Super Paper Mario's line: Link...'s choice of a file or a folder on the line, both pickers,
  // Unlink and Settings in What it adds; a pick that can't be used, an encrypted or damaged file, said under it) ----
#if PORT_STICKER_STAR
  if (ssShown) {
    portSsLinkWork(); // (its pickers' answers taken, as the Settings page does each frame it shows)
    if (!sGrid.on) {
      ImGui::Dummy(ImVec2(0, (sLineCompact ? 0.f : 4.f) * scale));
    }
    const bool linked = portSsLinked() != 0;
    char state[128];
    if (linked) {
      std::snprintf(state, sizeof(state), portTr("Linked (%s)"),
                    portTr(portSsRegion()[0] != '\0' ? portSsRegion() : "release unknown"));
    } else {
      std::snprintf(state, sizeof(state), "%s", portTr("Not linked"));
    }
    const LinePress p =
        gameLine(dl, scale, left, width, portTr("Sticker Star"), state, linked,
                 portTrLabel(linked ? "Change...##ss_pick" : "Link...##ss_pick"), moreId(3, "ss_more"), false);
    // (as Super Paper Mario's: its two forms at the button, a decrypted .3ds, .cci or .cia file or its RomFS folder)
    switch (linkChoice("ss_link", "Sticker Star", linked, p, ".3ds, .cci, .cia", "A RomFS folder...", l.pad, scale)) {
    case LinkChoice::File:
      portSsLinkPickFile();
      break;
    case LinkChoice::Folder:
      portSsLinkPickFolder();
      break;
    case LinkChoice::None:
      break;
    }
    if (p.more) {
      openInfo(3);
    }
    if (const char* outcome = portSsLinkOutcome(); outcome[0] != '\0' && !linked) {
      note(portTr(outcome));
    }
    {
      info(3, portTr("Sticker Star"), [&] {
        ImGui::TextWrapped("%s", portTr("Kersti beside Mario, its bosses and Things in Star Haven, its foes' looks "
                                        "and its music"));
        note(portTr("Your own Paper Mario: Sticker Star: a decrypted .3ds, .cci or .cia file made from your own "
                    "game, or the RomFS folder you extracted from it. It's read on this device only; nothing from it "
                    "is copied, uploaded or shared. An encrypted file can't be used, and Paper Cut never asks for "
                    "keys."));
      }, [&] { // (the bottom row's buttons, Close at their right)
        if (launcherOpenButton(portTrLabel("Choose a RomFS folder...##ss_folder"), ImVec2(0, 0), scale)) {
          portSsLinkPickFolder();
        }
        {
          // (the file's picker here too, beside the folder's, as Link... on the line)
          const char* file = portTrLabel("Choose a .3ds or .cia file...##ss_file");
          beside(file);
          if (launcherOpenButton(file, ImVec2(0, 0), scale)) {
            portSsLinkPickFile();
          }
        }
        if (linked) {
          const char* un = portTrLabel("Unlink##ss_unlink");
          beside(un);
          if (launcherButton(un, ImVec2(0, 0), scale)) {
            std::printf("[launcher] Sticker Star: Unlink\n");
            std::fflush(stdout);
            portSsLinkUnlinkNow();
            launcherSound(LauncherSound::Back);
          }
        }
        // (as the others: Settings, on the game's own page, Games and mods > Sticker Star)
        const char* yg = portTrLabel("Settings##ss_settings");
        beside(yg);
        settingsButton("Settings##ss_settings", "Games and mods/Sticker Star");
      });
    }
  }
#endif

  // ---- the remake ----
  {
    // tests: $TTYD_REMAKE_PICK with no folder linked: its picker pressed once by itself, as Your games' page does
    // (your_games.cpp autoPickRemake; music.cpp answers it, taken below)
    static bool sAutoPicked = false;
    if (!sAutoPicked && SDL_getenv("TTYD_REMAKE_PICK") != nullptr && portRemakeMusicFolder()[0] == '\0') {
      sAutoPicked = true;
      portRemakeLinkPick();
    }
  }
  if (remakeShown) {
    portRemakeLinkTake(0); // (its picker's answer taken, as the Settings page does)
    if (!sGrid.on) {
      ImGui::Dummy(ImVec2(0, (sLineCompact ? 0.f : 4.f) * scale));
    }
    const bool linked = portRemakeMusicFolder()[0] != '\0';
    // (a folder kept from before that can't be used now: never read, shown as not found, Pick again or Unlink)
    const bool notFound = !linked && portRemakeFolderNotFound()[0] != '\0';
    const char* state = portTr(linked ? "Linked" : notFound ? "Not found" : "Not linked");
    const LinePress p = gameLine(dl, scale, left, width, portTr("The remake"), state, linked,
                                 portTrLabel(linked     ? "Change...##remake_pick"
                                             : notFound ? "Pick again...##remake_pick"
                                                        : "Link...##remake_pick"),
                                 moreId(2, "remake_more"), false);
    if (p.main) {
      portRemakeLinkPick();
    }
    if (p.more) {
      openInfo(2);
    }
    if (const char* error = portRemakeLinkPickError(); error[0] != '\0') {
      note(error);
    }
    {
      // what's wrong with the folder, under its row: a folder linked but unreadable (on a phone: its access lost),
      // with no music, or of another release said "Linked" and nothing more, and its music silently didn't play
      PortRemakeCheck c;
      portRemakeMusicCheck(&c);
      if (c.state == PORT_REMAKE_UNREADABLE || c.state == PORT_REMAKE_UNSUPPORTED ||
          (linked && c.state != PORT_REMAKE_OK && c.state != PORT_REMAKE_NO_FOLDER)) {
        const char* status = portRemakeLinkStatus();
        note(portTr(status));
        {
          static std::string sToldStatus; // (tests: the note under the row, logged when it changes)
          if (sToldStatus != status) {
            sToldStatus = status;
            std::printf("[launcher] the remake folder's note: %s\n", status);
            std::fflush(stdout);
          }
        }
        // a folder that can't be used (not found, nothing of the remake's in it): unlinked here too, so
        // the player never needs the Settings page (or a working start) to be rid of it
        const bool useless = notFound || c.state == PORT_REMAKE_UNREADABLE ||
                             (c.state == PORT_REMAKE_NO_MUSIC && rtRemakeVersion() == RT_REMAKE_NONE);
        if (useless) {
          if (launcherButton(portTrLabel("Unlink##remake_unlink"), ImVec2(0, 0), scale)) {
            std::printf("[launcher] the remake folder: Unlink\n");
            portRemakeMusicSetFolder(nullptr);
            launcherSound(LauncherSound::Back);
          }
        }
      }
    }
    {
      info(2, portTr("The remake"), [&] {
        ImGui::TextWrapped("%s", portTr("The remake's rules need nothing linked. Its look, icons and music need your "
                                        "remake folder."));
        note(portTr("The folder you extracted from your own copy of the remake. It must be your own copy, extracted "
                    "by you."));
        note(portTr("Paper Cut only reads the files there, on this device: nothing is decrypted, copied, shared or "
                    "downloaded, and packed game files are never opened."));
      }, [&] { // (the bottom row's buttons, Close at their right)
        settingsButton("Settings##remake_settings", "Games and mods/Remake"); // (the game's own page, as the others)
      });
    }
  }

  cardGridEnd();

  // the player's translations (docs/TRANSLATIONS.md): the choice, Add a translation patch..., its progress (the
  // footlights: under the discs, drawLanguage)
  if (!wing) {
    ImGui::Dummy(ImVec2(0, 4.f * scale));
    const float y = ImGui::GetCursorScreenPos().y;
    dl->AddLine(ImVec2(left, y), ImVec2(left + width, y), IM_COL32(86, 66, 52, 90), std::max(1.f, 1.5f * scale));
    ImGui::Dummy(ImVec2(0, 6.f * scale));
    portTranslationsLauncherDraw(scale);
  }
  l.pm64H = ImGui::GetCursorScreenPos().y - top;
}

// stacked (a narrow stage): under the details, in the rest of the space;
// else the left of the row
void drawLibrary(Launcher& l, float scale, bool stacked) {
  const PortVersionInfo* self = portVersionSelf();
  const ImVec2 avail = ImGui::GetContentRegionAvail();
  const ImVec2 size = stacked ? ImVec2(0, 0) : ImVec2(std::max(300.f * scale, avail.x * 0.44f), 0);
  beginCard("library", size, scale);
  launcherHeading(portTr("Your discs"), scale);
  ImGui::Spacing();
  if (l.discs.empty()) {
    ImGui::TextWrapped("%s", portTr("None yet. Add the disc image of your copy of the game (.iso, .rvz, .gcm...)."));
    ImGui::Spacing();
  }
  // the list scrolls between the heading and the buttons
  const float buttonsH = ImGui::GetFrameHeight() + 26.f * scale + l.pm64H; // (and the Paper Mario 64 entry)
  const bool listed = !l.discs.empty();
  if (listed) {
    ImGui::BeginChild("discs", ImVec2(0, std::max(ImGui::GetTextLineHeight() * 3.f,
                                                  ImGui::GetContentRegionAvail().y - buttonsH)));
  }
  const float rowH = ImGui::GetTextLineHeightWithSpacing() * 2.f + 8.f * scale;
  for (size_t i = 0; i < l.discs.size(); i++) {
    Disc& d = l.discs[i];
    const char* label = d.version != nullptr ? portTr(d.version->label) : (d.exists ? portTr("Not the game") : portTr("Missing"));
    ImGui::PushID(static_cast<int>(i));
    // (a phone's app plays its own version only: another's disc greyed, its details say which app plays it)
    const bool playable = d.version == self ||
                          (d.version != nullptr && d.version->ported && (!phoneApp() || phoneHasVersion(d.version)));
    const bool chosen = launcherRow("##disc", l.selected == static_cast<int>(i), rowH, scale);
    if (l.focusList && l.selected == static_cast<int>(i)) {
      ImGui::FocusItem(); // not SetKeyboardFocusHere, which would also press it
      l.focusList = false;
    }
    const ImVec2 rowMin = ImGui::GetItemRectMin(), rowMax = ImGui::GetItemRectMax();
    if (chosen) {
      if (l.selected != static_cast<int>(i)) {
        lookArt(l, static_cast<int>(i));
      }
      l.selected = static_cast<int>(i);
      l.status.clear();
      // a double click, or the controller's confirm button, plays it
      if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) || l.pad) {
        play(l, l.selected);
      }
    }
    if (l.pad && ImGui::IsItemFocused() && l.selected != static_cast<int>(i)) {
      l.selected = static_cast<int>(i); // with a controller the disc under the focus is the chosen one
      l.status.clear();
    }
    // the banner, the region's tag on its corner, then the version and the file's name
    ImDrawList* dl = ImGui::GetWindowDrawList();
    // (at most two fifths of the row: the names keep their room on a phone)
    const float bannerW = std::min((rowMax.y - rowMin.y - 10.f * scale) * 3.f,
                                   (rowMax.x - ImGui::GetCursorScreenPos().x) * 0.4f);
    const float bannerTop = rowMin.y + (rowMax.y - rowMin.y - bannerW / 3.f) * 0.5f;
    const ImVec2 bannerAt(ImGui::GetCursorScreenPos().x, bannerTop);
    drawBanner(dl, d, bannerAt, bannerW, scale);
    // the region's tag beside the picture, level with its bottom (over it, it hid the logo's last word)
    float tagW = 0.f;
    if (d.version != nullptr) {
      tagW = launcherRegionTag(dl, ImVec2(bannerAt.x + bannerW + 8.f * scale, bannerAt.y + bannerW / 3.f - 18.f * scale),
                               regionOf(d.version), 18.f * scale) +
             8.f * scale;
    }
    ImGui::SetCursorScreenPos(ImVec2(bannerAt.x + bannerW + tagW + 16.f * scale,
                                     (rowMin.y + rowMax.y) * 0.5f - ImGui::GetTextLineHeightWithSpacing() +
                                         ImGui::GetStyle().ItemSpacing.y * 0.5f));
    ImGui::BeginGroup();
    if (playable) {
      ImGui::TextUnformatted(label);
    } else {
      ImGui::TextDisabled("%s", label);
    }
    ImGui::TextDisabled("%s", fit(d.name, rowMax.x - ImGui::GetCursorScreenPos().x - 6.f * scale).c_str());
    ImGui::EndGroup();
    ImGui::SetCursorScreenPos(ImVec2(rowMin.x, rowMax.y));
    ImGui::Dummy(ImVec2(0, 2.f * scale));
    ImGui::PopID();
  }
  if (listed) {
    ImGui::EndChild();
  }
  ImGui::Spacing();
  const bool addPressed =
      launcherOpenButton(l.discs.empty() ? portTr("Add a disc image...") : portTr("Add another..."), ImVec2(0, 0), scale,
                     l.discs.empty() ? LauncherButton::Primary : LauncherButton::Normal);
  if (l.discs.empty()) {
    launcherPoint(ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), true); // the glove: start here
  }
  if (l.focusList && l.selected < 0) {
    ImGui::FocusItem();
    l.focusList = false;
  }
  if (addPressed || (l.pad && pageKey(ImGuiKey_GamepadFaceUp))) {
    pickAdd(l, !addPressed || l.pad); // (a controller's: not the dialog in Steam Deck's game mode)
  }
  if (l.selected >= 0) {
    // beside Add, or under it where the window is narrow
    const float removeW = ImGui::CalcTextSize(portTr("Remove from list")).x + 52.f * scale;
    const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
    if (right - ImGui::GetItemRectMax().x - 14.f * scale > removeW) {
      ImGui::SameLine(0, 14.f * scale);
    } else {
      ImGui::Dummy(ImVec2(0, 2.f * scale));
    }
    if (launcherButton(portTrLabel("Remove from list"), ImVec2(0, 0), scale)) {
      l.discs.erase(l.discs.begin() + l.selected);
      l.selected = std::min(l.selected, static_cast<int>(l.discs.size()) - 1);
      save(l);
      launcherSound(LauncherSound::Back);
    }
  }
  if (const char* added = portYourGamesAddMessage(nullptr); added[0] != '\0') {
    note(added); // (what Add found: your_games.cpp)
  }
  drawPm64(l, scale);
  ImGui::EndChild();
}

// The guest's co-op save copy (port/include/port/together.h): a co-op guest's copy of the host's adventure
// not taken yet, offered before the game (the game's file menu offers it too). A free file takes it at once;
// a file in use only after a second press (its save stays in Save files). Not now: the next launch asks
// again; Don't ask again: let go. Without a memory card yet, only the game's file menu offers it.
bool sCoopFocusWanted = false; // LT/RT stepped to the offer: its first file takes the focus
bool sCoopFocused = false;    // one of its buttons has the focus this frame
// tests: the last item as a test item, and (the controller's focus) a line when it takes the focus, with whether it
// is wholly in sight in its window
void coopItem(const char* name) {
  testItem(name);
  sCoopFocused = sCoopFocused || ImGui::IsItemFocused();
  static const bool sOn = SDL_getenv("TTYD_LAUNCHER_INPUT") != nullptr;
  static std::string sLast;
  if (sOn && ImGui::IsItemFocused() && sLast != name) {
    sLast = name;
    const ImRect r(ImGui::GetItemRectMin(), ImGui::GetItemRectMax());
    const ImGuiWindow* w = ImGui::GetCurrentWindow();
    const bool inSight = r.Min.y >= w->InnerClipRect.Min.y - 1.f && r.Max.y <= w->InnerClipRect.Max.y + 1.f;
    std::printf("[launcher] co-op offer focus: %s %s\n", name, inSight ? "in sight" : "OUT OF SIGHT");
    std::fflush(stdout);
  }
}
bool sSidewaysPhone = false; // a phone held sideways: the desktop's Play page at a smaller scale (draw), its middle centred
bool sUpright = false; // the stacked page is drawing its disc card: the offer takes the room the picture would
int sStickTest = 0;
float sCoopScrollY = 0.f, sCoopScrollMax = 0.f; // (the middle's scroll, for the tests' scroll? line)

float sCoopH = 0.f; // the co-op offer's height as last drawn (0: not offered): the middle makes room for it

void drawCoopCopy(float buttonWidth, float indent, float scale) {
  sCoopH = 0.f;
  static Uint64 sAt;
  static bool sPending;
  static std::vector<unsigned char> sImage(PORT_CARD_SLOT_SIZE);
  static char sHost[96];
  static int sConfirm = -1;
  static std::string sDone;
  if (!sDone.empty()) {
    ImGui::Spacing();
    ImGui::TextWrapped("%s", sDone.c_str());
  }
  if (portCoopCopyLaterAsked()) {
    return;
  }
  if (sAt == 0 || SDL_GetTicks() - sAt > 2000) {
    sAt = SDL_GetTicks();
    sPending = portCoopCopyPending(sHost, sizeof(sHost), sImage.data()) != 0;
  }
  const CardFiles& card = cardNow();
  if (!sPending || card.gci.empty()) {
    return;
  }
  char text[256];
  const float offerTop = ImGui::GetCursorScreenPos().y;
  struct OfferHeight { // (its height, kept on every way out of the function)
    float top;
    ~OfferHeight() { sCoopH = ImGui::GetCursorScreenPos().y - top; }
  } offerHeight{offerTop};
  ImGui::Spacing();
  ImGui::Spacing();
  std::snprintf(text, sizeof(text), portTr("Keep your co-op save with %s?"), sHost);
  launcherHeading(text, scale);
  testItem("coop_head");
  note(portTr("Your adventure together, as the host's game last kept it: put it into one of your files to play on "
              "alone."));
  for (int i = 0; i < 4; i++) {
    std::string label;
    if (!card.info[i].valid) {
      std::snprintf(text, sizeof(text), portTr("File %d: empty"), i + 1);
      label = text;
    } else if (sConfirm == i) {
      std::snprintf(text, sizeof(text), portTr("Replace File %d: press again"), i + 1);
      label = text;
    } else {
      label = saveLabel(i, card.info[i]);
    }
    label += "##coopcopy" + std::to_string(i);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indent);
    if (i == 0 && sCoopFocusWanted) {
      ImGui::SetKeyboardFocusHere(); // (LT/RT came to the offer: its first file)
      sCoopFocusWanted = false;
    }
    const bool picked = launcherButton(label.c_str(), ImVec2(buttonWidth - indent, 0), scale,
                                       !card.info[i].valid ? LauncherButton::Primary : LauncherButton::Normal);
    coopItem(("coop_file" + std::to_string(i)).c_str());
    if (picked) {
      std::printf("[launcher] co-op offer: File %d chosen\n", i + 1);
      std::fflush(stdout);
      if (card.info[i].valid && sConfirm != i) {
        sConfirm = i; // (never over a save without asking)
        continue;
      }
      char why[192];
      sConfirm = -1;
      if (portSaveFilesPutImage(sImage.data(), i, why, sizeof(why))) {
        portAchievementsCoopCopyKept(i); // (its achievements go with it)
        portCoopCopyDone();
        sPending = false;
        std::snprintf(text, sizeof(text), portTr("Kept in File %d."), i + 1);
        sDone = text;
        sAt = SDL_GetTicks();
      } else {
        sDone = portTr(why);
      }
    }
  }
  ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indent);
  const bool later = launcherButton(portTrLabel("Not now##coopcopy"), ImVec2(0, 0), scale);
  coopItem("coop_later");
  if (later) {
    std::printf("[launcher] co-op offer: Not now chosen\n");
    std::fflush(stdout);
    portCoopCopyLater();
    sConfirm = -1;
  }
  {
    // (side by side only where both fit the offer's width; else the second under the first)
    auto w = [&](const char* t) { return ImGui::CalcTextSize(t, ImGui::FindRenderedTextEnd(t)).x + 52.f * scale; };
    if (ImGui::GetItemRectMax().x + ImGui::GetStyle().ItemSpacing.x + w(portTrLabel("Don't ask again##coopcopy")) <=
        ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x) {
      ImGui::SameLine();
    } else {
      ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indent);
    }
  }
  const bool never = launcherButton(portTrLabel("Don't ask again##coopcopy"), ImVec2(0, 0), scale);
  coopItem("coop_never");
  if (never) {
    std::printf("[launcher] co-op offer: Don't ask again chosen\n");
    std::fflush(stdout);
    portCoopCopyDone();
    sPending = false;
    sConfirm = -1;
  }
}

// An invite link (port/include/port/together.h): online play is the game's Multiplayer page's alone (hosting a
// room, joining by code or by address, the room list, invites, the room's settings); the launcher only starts
// the game on that page. Disc i: this build's, with the Multiplayer page asked for (portTitleOpenMultiplayer);
// another version's, its build ($TTYD_OPEN_MULTIPLAYER, and an invite link's room in $TTYD_ONLINE_INVITE).
// An invite's room is offered on the page ("Join the invite's room"), never joined by itself.
bool startOnMultiplayer(Launcher& l, int i) {
  const Disc& d = l.discs[i];
  std::printf("[launcher] an invite: the game starts on its Multiplayer page\n");
  std::fflush(stdout);
  if (d.version == portVersionSelf()) {
    portTitleOpenMultiplayer();
    return play(l, i);
  }
  SDL_Environment* env = SDL_GetEnvironment();
  SDL_SetEnvironmentVariable(env, "TTYD_OPEN_MULTIPLAYER", "1", true);
  char invite[16];
  const bool setInvite = portOnlinePeekInvite(invite, sizeof(invite)) != 0;
  if (setInvite) {
    SDL_SetEnvironmentVariable(env, "TTYD_ONLINE_INVITE", invite, true);
  }
  if (play(l, i)) {
    return true;
  }
  // not started: a later Play of another version from here mustn't open on the page, or offer this room
  SDL_UnsetEnvironmentVariable(env, "TTYD_OPEN_MULTIPLAYER");
  if (setInvite) {
    SDL_UnsetEnvironmentVariable(env, "TTYD_ONLINE_INVITE");
  }
  return false;
}

// An invite link (invite.cpp) while the launcher is up: the chosen disc starts on the Multiplayer page, its
// room offered there. No disc that plays yet: the Play tab says so, and once one plays it starts there.
void inviteFrame(Launcher& l) {
  static std::string sDone;
  char invite[16];
  if (!portOnlinePeekInvite(invite, sizeof(invite)) || sDone == invite || portCrashReportPending()) {
    return;
  }
  if (l.selected < 0 || l.selected >= static_cast<int>(l.discs.size()) || !playProblem(l.discs[l.selected]).empty()) {
    return;
  }
  sDone = invite;
  std::printf("[launcher] an invite link: room %.4s-%s\n", invite, invite + 4);
  std::fflush(stdout);
  startOnMultiplayer(l, l.selected);
}

// A modded disc's notice: a card over the stage (the page under it keeps its layout: a phone held sideways has
// no room in it): its words, Make it a mod (the whole-disc route: its changed files a mod over the player's own
// disc, that disc chosen in its place, the Mods tab shows how it went), Play anyway (then plays as asked) and Back
// (asked again at the next Play), a line under them saying what each does. Touch, mouse, keyboard and controller
// alike: the focus starts on Play anyway; B, Escape and the mouse's back are Back. Drawn each frame of the Play
// tab; nothing while it isn't asked.
void drawModAsk(Launcher& l, float scale) {
  if (l.modAsk < 0 || l.modAsk != l.selected || l.modAsk >= static_cast<int>(l.discs.size())) {
    l.modAsk = -1; // (another disc chosen: asked again at its next Play)
    if (ImGui::IsPopupOpen("###mod_ask") && ImGui::BeginPopupModal("###mod_ask")) {
      ImGui::CloseCurrentPopup(); // (its card, open still: closed with it)
      ImGui::EndPopup();
    }
    return;
  }
  const int i = l.modAsk;
  static bool sOpened = false;
  const ImVec2 screen = ImGui::GetIO().DisplaySize;
  if (!ImGui::IsPopupOpen("###mod_ask")) {
    ImGui::OpenPopup("###mod_ask");
    sOpened = true;
  }
  ImGui::SetNextWindowPos(ImVec2(screen.x * 0.5f, screen.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSize(ImVec2(std::min(screen.x - 32.f * scale, 640.f * scale), 0));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24.f * scale, 20.f * scale));
  if (!ImGui::BeginPopupModal("###mod_ask", nullptr,
                              ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoTitleBar)) {
    ImGui::PopStyleVar();
    return;
  }
  ImGui::TextWrapped("%s", modNote(l.discs[i]).c_str());
  ImGui::Spacing();
  ImGui::Spacing();
  const char* makeLabel = portTrLabel("Make it a mod");
  const char* playLabel = portTrLabel("Play anyway");
  const char* backLabel = portTrLabel("Back##mod_ask");
  const auto widthOf = [&](const char* label) {
    return ImGui::CalcTextSize(label, ImGui::FindRenderedTextEnd(label)).x + 52.f * scale;
  };
  const float gap = 12.f * scale;
  const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
  const bool make = launcherButton(makeLabel, ImVec2(0, 0), scale);
  testItem("mod_make");
  if (ImGui::GetItemRectMax().x + gap + widthOf(playLabel) <= right) {
    ImGui::SameLine(0, gap);
  }
  const bool anyway = launcherButton(playLabel, ImVec2(0, 0), scale, LauncherButton::Primary);
  testItem("mod_play");
  if (sOpened) {
    ImGui::FocusItem(); // (a controller's and the keyboard's focus starts here)
    ImGui::SetNavCursorVisible(l.pad);
    sOpened = false;
  }
  if (ImGui::GetItemRectMax().x + gap + widthOf(backLabel) <= right) {
    ImGui::SameLine(0, gap);
  }
  const bool back = launcherButton(backLabel, ImVec2(0, 0), scale) || ImGui::IsKeyPressed(ImGuiKey_Escape, false) ||
                    ImGui::IsMouseClicked(3);
  testItem("mod_back");
  ImGui::Spacing();
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("Make it a mod: keeps its files and brings in its data changes (enemy stats, items, "
                                  "shops, scripts) and the code tweaks Paper Cut knows; what can't apply is listed on "
                                  "the mod's card. Play anyway: plays this disc's files, not its code changes."));
  ImGui::PopStyleColor();
  if (make || anyway || back) {
    ImGui::CloseCurrentPopup();
  }
  ImGui::EndPopup();
  ImGui::PopStyleVar();
  Disc& d = l.discs[i];
  if (make) {
    std::printf("[launcher] modded disc: Make it a mod: %s\n", d.name.c_str());
    std::fflush(stdout);
    modAnswer(l, i);
    modmgr::install(d.path); // (mods_install.cpp: compared with the player's own disc of its release)
    // the player's own disc of the same release, unmodded, chosen in its place where the list has one
    for (size_t k = 0; k < l.discs.size(); k++) {
      if (static_cast<int>(k) != i && l.discs[k].version == d.version && l.discs[k].exists) {
        codeCheck(l, static_cast<int>(k));
        if (l.discs[k].codeDiffer == 0) {
          l.selected = static_cast<int>(k);
          lookArt(l, l.selected);
          std::printf("[launcher] modded disc: your own disc chosen in its place: %s\n", l.discs[k].name.c_str());
          std::fflush(stdout);
          break;
        }
      }
    }
    l.wantTab = kTabMods; // (its progress and what came of it)
    launcherSound(LauncherSound::Select);
    return;
  }
  if (anyway) {
    std::printf("[launcher] modded disc: Play anyway: %s\n", d.name.c_str());
    std::fflush(stdout);
    const int then = l.modAskThen;
    modAnswer(l, i);
    launcherSound(LauncherSound::Select);
    if (then == kModThenContinue || (then == kModThenBar && !resumeFile(d).empty())) {
      continueGame(l, i);
    } else {
      play(l, i);
    }
    return;
  }
  if (back) {
    std::printf("[launcher] modded disc: Back\n");
    std::fflush(stdout);
    l.modAsk = -1;
    launcherSound(LauncherSound::Back);
  }
}

bool sNewAsk = SDL_getenv("TTYD_LAUNCHER_NEW") != nullptr; // the Play card's New adventure (no save yet): where
                                                           // does it start? ($TTYD_LAUNCHER_NEW: asked at once)

// size: the card's (0: the rest of the row or column)
void drawDetails(Launcher& l, float scale, ImVec2 size = ImVec2(0, 0), float time = 0.f) {
  beginCard("details", size, scale);
  if (l.selected < 0 || l.selected >= static_cast<int>(l.discs.size())) {
    launcherHeading(portTr("Welcome!"), scale);
    ImGui::Spacing();
    ImGui::TextWrapped("%s", portTr("Add the disc image of your copy of the game to play. The list remembers it, and each "
                       "version (Japanese, US, European) plays with its own build of the port."));
    char invite[16];
    if (portOnlinePeekInvite(invite, sizeof(invite))) {
      ImGui::Spacing();
      ImGui::TextWrapped("%s", portTr("An invite link came: once your disc is added, the game opens on its "
                                      "Multiplayer page, the room offered there."));
    }
    if (!l.status.empty()) {
      ImGui::Spacing();
      ImGui::TextWrapped("%s", l.status.c_str()); // (Add's: no file dialog, the discs folder instead)
    }
    ImGui::EndChild();
    return;
  }
  Disc& d = l.discs[l.selected];
  // the disc's banner, large, its region's tag on the corner
  if (d.version != nullptr) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    // (a quarter of the window's height at most: Play stays in sight on a phone)
    // (smaller in a short window, a phone held sideways: Play stays in sight)
    const bool shortCard = ImGui::GetWindowHeight() < 440.f * scale;
    const float w = std::min({ImGui::GetContentRegionAvail().x, 288.f * scale,
                              ImGui::GetWindowHeight() * (shortCard ? 0.45f : 0.75f)});
    const ImVec2 at = ImGui::GetCursorScreenPos();
    drawBanner(dl, d, at, w, scale);
    // the region's tag beside the picture, level with its bottom; under its right corner where there's no room
    // beside it (a phone: the picture as wide as the card). (Over the picture, it hid the logo's last word.)
    const float tagH = 26.f * scale;
    float below = 0.f;
    if (ImGui::GetContentRegionAvail().x - w >= 70.f * scale) {
      launcherRegionTag(dl, ImVec2(at.x + w + 10.f * scale, at.y + w / 3.f - tagH), regionOf(d.version), tagH);
    } else {
      // (its width as launcherRegionTag works it out: the lettering at two thirds of its height, and room round it)
      const float tagW =
          gLauncherFonts.heading->CalcTextSizeA(tagH * 0.66f, FLT_MAX, 0.f, regionOf(d.version)).x + tagH * 0.6f;
      launcherRegionTag(dl, ImVec2(at.x + w - tagW, at.y + w / 3.f + 6.f * scale), regionOf(d.version), tagH);
      below = tagH + 6.f * scale;
    }
    ImGui::Dummy(ImVec2(w, w / 3.f + below + 10.f * scale));
    std::string name = portTr(d.version->name);
    if (std::islower(static_cast<unsigned char>(name[0]))) {
      name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    }
    launcherHeading(name.c_str(), scale);
    ImGui::TextDisabled(portTr("Disc ID %s"), d.version->id);
  } else {
    launcherHeading(d.exists ? portTr("Unknown disc image") : portTr("Missing file"), scale);
  }
  ImGui::Spacing();
  if (ImGui::GetWindowHeight() >= 440.f * scale) { // (a short window: the file's path only in the list)
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    // (Android's content:// URI says nothing to the player: the file's name instead)
    ImGui::TextWrapped("%s", d.name != fileName(d.path) ? d.name.c_str() : d.path.c_str());
    ImGui::PopStyleColor();
    ImGui::Spacing();
  }
  ImGui::Spacing();
  const std::string problem = playProblem(d);
  codeCheck(l, l.selected);
  if (const std::string modded = modNote(d); !modded.empty()) {
    ImGui::TextWrapped("%s", modded.c_str()); // (a modded disc: what of it runs)
    ImGui::Spacing();
  }
  ImGui::BeginDisabled(!problem.empty());
  SDL_Time resumed = 0;
  const bool canContinue = problem.empty() && !resumeFile(d, &resumed).empty();
  const float buttonWidth = std::min(ImGui::GetContentRegionAvail().x - 8.f * scale, 300.f * scale);
  // the glove's room at the buttons' left
  const float indent = 34.f * scale;
  ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indent);
  if (canContinue) {
    // quick resume's save: Continue first (Start too), the title below it
    if (launcherButton(portTrLabel("Continue"), ImVec2(buttonWidth - indent, 0), scale, LauncherButton::Primary) ||
        pageKey(ImGuiKey_GamepadStart)) {
      continueGame(l, l.selected);
    }
    SDL_DateTime t;
    if (SDL_TimeToDateTime(resumed, &t, true)) {
      ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indent);
      ImGui::TextDisabled(portTr("Where you left off, %04d-%02d-%02d %02d:%02d"), t.year, t.month, t.day, t.hour, t.minute);
    }
    ImGui::Spacing();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indent);
    if (launcherButton(portTrLabel("Start from the title"), ImVec2(buttonWidth - indent, 0), scale)) {
      play(l, l.selected);
    }
  } else if (problem.empty() && d.version == portVersionSelf() && !cardNow().any && cardNow().firstFree >= 0) {
    // no save yet: a new adventure straight away (its file the card's first, no file menu), or the title
    bool& sAsk = sNewAsk;
    if (!sAsk) {
      if (launcherButton(portTrLabel("New adventure"), ImVec2(buttonWidth - indent, 0), scale, LauncherButton::Primary) ||
          pageKey(ImGuiKey_GamepadStart)) {
        sAsk = rogueportMode() == 1;
        if (!sAsk) {
          portBootRequestNew(cardNow().firstFree, rogueportMode() == 2);
          play(l, l.selected);
        }
      }
    } else {
      const int pick = newFileChoice(scale);
      if (pick >= 0) {
        sAsk = false;
        portBootRequestNew(cardNow().firstFree, pick);
        play(l, l.selected);
      }
      // the question taken back: its Back, or the way back (B, Escape, Android's back)
      ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indent);
      if (sAsk && (launcherButton(portTrLabel("Back##new_ask"), ImVec2(0, 0), scale) || takeBack())) {
        sAsk = false;
        launcherSound(LauncherSound::Back);
      }
    }
    ImGui::Spacing();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indent);
    if (launcherButton(portTrLabel("Start from the title"), ImVec2(buttonWidth - indent, 0), scale)) {
      play(l, l.selected);
    }
  } else {
    // (a phone's app starts no other build: its Play only, held back, with the reason under it)
    const char* label = d.version != nullptr && d.version != portVersionSelf() && !phoneApp()
                            ? portTrLabel("Play (starts its build)")
                            : portTrLabel("Play");
    if (launcherButton(label, ImVec2(buttonWidth - indent, 0), scale, LauncherButton::Primary) ||
        (problem.empty() && pageKey(ImGuiKey_GamepadStart))) {
      play(l, l.selected);
    }
  }
  ImGui::EndDisabled();
  if (!problem.empty()) {
    ImGui::Spacing();
    ImGui::TextWrapped("%s", problem.c_str());
  }
  if (!l.status.empty() && l.status != problem) {
    ImGui::Spacing();
    ImGui::TextWrapped("%s", l.status.c_str());
  }
  if (problem.empty() && d.version == portVersionSelf()) {
    drawCoopCopy(buttonWidth, indent, scale); // (a co-op guest's copy of the host's save, offered)
  }
  ImGui::Spacing();
  ImGui::Spacing();
  PortSettings* s = portSettings();
  bool skip = s->launcherSkip != 0;
  const bool skipChanged = ImGui::Checkbox(portTrLabel("Skip to this disc next time"), &skip);
  launcherClipCheck("skip_disc");
  if (skipChanged) {
    s->launcherSkip = skip ? 1 : 0;
    portSettingsSave();
  }
  note(portTr("To see this screen again: Settings > General in the game."));
  ImGui::EndChild();
}

// ---- The Play tab as footlights (layout C, in the launcher's own look) ----
// The stage in three parts, as a real one: the discs in the left wing (with the language under them), the linked
// games in the right wing, the chosen disc under a spotlight in the middle, and Continue / New adventure / Start
// from the title always in the bar along the footlights. A controller starts on the bar's first button; LT/RT
// (F6, Shift+F6 on a keyboard) step through the bar, the discs, the games and the language; X (Ctrl+L) goes to
// the language and Y (Ctrl+O) adds a game. A phone held sideways gets the same, the wings narrower.

// this frame's section asked for: focus its first item (once), and remember the section the focus is in
bool sectionFocus(Launcher& l, int section) {
  if (ImGui::IsItemFocused()) {
    l.section = section;
  }
  if (l.wantSection == section) {
    ImGui::FocusItem();
    ImGui::SetNavCursorVisible(true);
    l.wantSection = -1;
    return true;
  }
  return false;
}

// the setting with this English label on General > Language (Menu language, Text language), as a combo of its
// choices (those this build can't use left out, as the first start's step does); false if there's none here
// (focus: the footlights' language section, its first item: focused when asked for). (By its page: a control's
// tab is the tab it is placed on now, General; the old Language tab's name matched nothing since the 13 tabs,
// and the footlights lost their language.)
bool settingCombo(const char* label, const char* id, float width, Launcher* focus = nullptr) {
  static PortSettingsPageRow all[256];
  static int n = -1;
  if (n < 0) {
    n = portSettingsPageRows("General", all, 256);
  }
  const PortSettingsControl* c = nullptr;
  for (int i = 0; i < n && c == nullptr; i++) {
    if (all[i].c.label != nullptr && all[i].group != nullptr && std::strcmp(all[i].group, "Language") == 0 &&
        std::strcmp(all[i].c.label, label) == 0 && all[i].c.kind == 1 && all[i].c.value != nullptr) {
      c = &all[i].c;
    }
  }
  if (c == nullptr || c->count < 2) {
    return false;
  }
  const char* why = nullptr;
  const int maxOk = portSettingChoiceMax(c->value, &why);
  const int count = maxOk >= 0 && maxOk < c->count - 1 ? maxOk + 1 : c->count;
  if (count < 2) {
    return false;
  }
  const int v = *c->value;
  // its name and the combo on one line (the caller's SameLine puts the next beside it)
  ImGui::BeginGroup();
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted(portTr(label));
  ImGui::SameLine(0, 8.f * ImGui::GetFontSize() / 16.f);
  ImGui::SetNextItemWidth(width);
  const std::string comboId = std::string("##") + id;
  const bool open = ImGui::BeginCombo(comboId.c_str(), v >= 0 && v < c->count ? portTr(c->choices[v]) : "?");
  if (!open) {
    launcherClipCheck(id); // (open: the last item is the list's)
  }
  if (focus != nullptr) {
    sectionFocus(*focus, kSectionLanguage); // (the combo itself, not its group)
  }
  if (open) {
    for (int i = 0; i < count; i++) {
      if (portSettingChoiceOff(c->value, i) != nullptr) {
        continue;
      }
      if (ImGui::Selectable(portTr(c->choices[i]), i == v)) {
        *c->value = i;
        portSettingsApply();
        portSettingsSave();
        launcherSound(LauncherSound::Select);
        std::printf("[launcher] %s: %s\n", label, c->choices[i]);
        std::fflush(stdout);
      }
    }
    ImGui::EndCombo();
  }
  testItem(id);
  ImGui::EndGroup();
  return true;
}


// The language, the Play page's row over the bar, always in sight: the game's text language (where this build reads
// another release's text; the menus follow it) and the player's translation side by side (each under
// the last where they don't fit), then Add a translation patch... (and a patch's progress) beside them, except on a
// short stage (a phone held sideways: Add a game... takes a patch too)
void drawSetupLine(float scale);    // (the setup page's, below)
float setupLineWidth(float scale);

void drawLanguage(Launcher& l, float scale, ImVec2 size, bool shortStage) {
  // (sized to the row each frame: nothing to scroll, no scrollbar beside it)
  beginPart("language", size, scale, 6.f, 4.f, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
  const float top = ImGui::GetCursorScreenPos().y;
  const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
  const float comboW = std::clamp(ImGui::GetContentRegionAvail().x * 0.13f, (shortStage ? 100.f : 110.f) * scale, 190.f * scale);
  const float gap = (shortStage ? 14.f : 26.f) * scale;
  auto besideFits = [&](float w) {
    if (ImGui::GetItemRectMax().x + gap + w <= right) {
      ImGui::SameLine(0, gap);
    }
  };
  auto groupW = [&](const char* label) { return ImGui::CalcTextSize(portTr(label)).x + 8.f * scale + comboW; };
  ImGui::PushID("language");
  // (the menus' language isn't here since 0.7.0: its Auto follows the text language, and a language picked for the
  // menus stays theirs, Settings > General > Language)
  bool textShown = false;
  if (std::strcmp(PORT_GAME_ID, "G8MJ01") != 0) { // (the JP build reads no other release's text)
    textShown = settingCombo("Text language", "text_language", comboW, &l);
    besideFits(groupW("Translation") + 2.f * scale);
  }
  // the translation's choice (the section's first item where there is no text language: the JP build)
  const ImGuiID translationId = ImGui::GetID("##translation_choice");
  if (!textShown && l.wantSection == kSectionLanguage) {
    ImGui::SetKeyboardFocusHere();
    ImGui::SetNavCursorVisible(true);
    l.wantSection = -1;
  }
  ImGui::BeginGroup();
  ImGui::AlignTextToFramePadding();
  portTranslationsLauncherDrawParts(scale, 1, comboW);
  ImGui::EndGroup();
  if (ImGui::GetFocusID() == translationId) {
    l.section = kSectionLanguage;
  }
  // Add a translation patch... where it fits beside the rest of the row, the Setup line too (else not here, as on a
  // phone: Add a game... takes a patch, Settings has its own); a patch being added shows anyway
  const float addW = ImGui::CalcTextSize(portTr("Add a translation patch...")).x + 52.f * scale;
  const bool addFits = ImGui::GetItemRectMax().x + gap + addW + gap + setupLineWidth(scale) <= right;
  if ((!shortStage && addFits) || portTranslationsLauncherBusy()) {
    besideFits(addW);
    ImGui::BeginGroup();
    portTranslationsLauncherDrawParts(scale, 2, 0.f); // (Add, Delete; what it is, a patch's progress)
    ImGui::EndGroup();
  }
  ImGui::PopID();
  // the setup in place and Change (the setup page): at the row's right where it fits, else under the language
  {
    const float w = setupLineWidth(scale);
    if (ImGui::GetItemRectMax().x + gap + w <= right) {
      ImGui::SameLine(right - ImGui::GetWindowPos().x - w);
    }
    drawSetupLine(scale);
  }
  // (its tallest item, not only the last: the row's line ends at the cursor's next line, less the spacing)
  l.langH = std::max(ImGui::GetItemRectMax().y, ImGui::GetCursorScreenPos().y - ImGui::GetStyle().ItemSpacing.y) - top;
  if (ImGui::GetFrameCount() > 30) {
    // (tests: the row on one line or more, logged as it changes, once the launcher's first frames have laid it out)
    static int sSaidLines = 0;
    const int lines = l.langH > ImGui::GetFrameHeight() * 1.5f ? 2 : 1;
    if (lines != sSaidLines) {
      sSaidLines = lines;
      std::printf("[launcher] language row: %s\n", lines == 1 ? "one line" : "two lines");
      std::fflush(stdout);
    }
  }
  ImGui::EndChild();
}

// A wing's heading: on its strip, or (a phone held sideways) its words alone in the heading's ink, a line's height
void wingHeading(const char* text, float scale, bool shortStage) {
  if (!shortStage || launcherStageShort()) {
    // (a phone held sideways too: the heading on its strip as on a desktop, its letters a little smaller, a little
    // space over it)
    const bool phone = shortStage;
    if (phone) {
      ImGui::Dummy(ImVec2(0, 1.f * scale));
      ImGui::SetWindowFontScale(0.82f);
    }
    launcherHeading(text, scale);
    if (phone) {
      ImGui::SetWindowFontScale(1.f);
    }
    return;
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertU32ToFloat4(kInk));
  ImGui::PushFont(gLauncherFonts.heading);
  ImGui::SetWindowFontScale(0.8f);
  ImGui::PushTextWrapPos(0.f);
  ImGui::TextUnformatted(text);
  ImGui::PopTextWrapPos();
  ImGui::SetWindowFontScale(1.f);
  ImGui::PopFont();
  ImGui::PopStyleColor();
}

// The left wing: the discs (a picture, the release, its ID), Add a game..., Remove
// (shortStage: a phone held sideways: the whole wing scrolls, the list and its buttons together)
void drawDiscWing(Launcher& l, float scale, ImVec2 size, bool shortStage) {
  const PortVersionInfo* self = portVersionSelf();
  // A wing too short for its heading, a disc's two lines and the buttons under them (a small window, 1280x720): its
  // heading and rows one line each, as on a short stage, so all of it is in sight
  const ImGuiStyle& style = ImGui::GetStyle();
  const float buttonsH = l.discButtonsH > 0.f ? l.discButtonsH : ImGui::GetFrameHeight() * 3.f;
  const float headingH = gLauncherFonts.heading->FontSize * ImGui::GetIO().FontGlobalScale + 12.f * scale + style.ItemSpacing.y * 2.f;
  const float fullRowH = ImGui::GetTextLineHeightWithSpacing() * 2.f + 10.f * scale + style.ItemSpacing.y;
  // (the buttons at their full size, from the wing's size alone: what they are drawn at never changes it)
  auto buttonW = [&](const char* label) {
    return ImGui::CalcTextSize(label, ImGui::FindRenderedTextEnd(label)).x + 52.f * scale;
  };
  int buttonRows = l.discs.empty() ? 1 : 2; // (Add a game...; Remove from list)
  if (buttonW(portTrLabel("Add a game...##add_game")) + 10.f * scale + buttonW(portTrLabel("A folder...##add_folder")) >
      size.x - 12.f * scale) {
    buttonRows++; // (A folder... under Add a game...)
  }
  const float buttonsFullH =
      static_cast<float>(buttonRows) * (ImGui::GetTextLineHeight() + 16.f * scale + style.ItemSpacing.y) + style.ItemSpacing.y;
  const bool tight = shortStage || size.y < 8.f * scale + headingH + fullRowH + buttonsFullH;
  const bool small = tight && !shortStage; // (and there: its buttons a little lower, no gap over them)
  l.discWingSmall = small;
  // (its list scrolls, the buttons keep their row; where even so it can't all be in sight, the whole wing scrolls,
  // its scrollbar shown: a finger drags it on a touch screen)
  // (a touch screen: a thin one, there to show there is more; a finger drags the wing)
  ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, touchScreen() ? 5.f * scale : ImGui::GetStyle().ScrollbarSize);
  beginPart("disc_wing", size, scale, 6.f, 4.f);
  ImGui::PopStyleVar();
  ImGui::SetScrollX(0.f); // (only ever up and down: a focused item's nav never slides the wing sideways)
  if (l.discWingTop) {
    ImGui::SetScrollY(0.f);
    l.discWingTop = false;
  }
  wingHeading(portTr("Your discs"), scale, tight);
  if (!shortStage) { // (a phone held sideways: the list right under its heading, the buttons all in sight)
    ImGui::Spacing();
  }
  if (l.discs.empty()) {
    note(portTr("None yet. Add the disc image of your copy of the game."));
  }
  // (a phone held sideways, a short wing: one line, its release; the picture says the rest)
  const float rowH = ImGui::GetTextLineHeightWithSpacing() * (tight ? 1.f : 2.f) + 8.f * scale;
  const float listRoom = ImGui::GetContentRegionAvail().y - buttonsH;
  const bool listChild = !l.discs.empty() && !shortStage && listRoom >= rowH + 2.f * scale + style.ItemSpacing.y;
  if (listChild) {
    ImGui::BeginChild("discs", ImVec2(0, listRoom));
  }
  for (size_t i = 0; i < l.discs.size(); i++) {
    Disc& d = l.discs[i];
    const char* label = d.version != nullptr ? portTr(d.version->label) : (d.exists ? portTr("Not the game") : portTr("Missing"));
    ImGui::PushID(static_cast<int>(i));
    const bool playable = d.version == self || (d.version != nullptr && d.version->ported);
    const bool chosen = launcherRow("##disc", l.selected == static_cast<int>(i), rowH, scale);
    testItem(("disc" + std::to_string(i)).c_str());
    if (l.selected == static_cast<int>(i)) {
      sectionFocus(l, kSectionDiscs);
    } else if (ImGui::IsItemFocused()) {
      l.section = kSectionDiscs;
    }
    const ImVec2 rowMin = ImGui::GetItemRectMin(), rowMax = ImGui::GetItemRectMax();
    if (chosen) {
      if (l.selected != static_cast<int>(i)) {
        lookArt(l, static_cast<int>(i));
      }
      l.selected = static_cast<int>(i);
      l.status.clear();
      portYourGamesAddClear();
      std::printf("[launcher] disc chosen: %d\n", static_cast<int>(i));
      std::fflush(stdout);
      if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
        play(l, l.selected); // (a double click plays it)
      } else if (l.pad || ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_Space, false)) {
        l.wantSection = kSectionBar; // (a controller's confirm, Enter: on to its play button, one more press plays)
      }
    }
    if (l.pad && ImGui::IsItemFocused() && l.selected != static_cast<int>(i)) {
      l.selected = static_cast<int>(i); // with a controller the disc under the focus is the chosen one
      l.status.clear();
    }
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const float bannerW = std::min((rowMax.y - rowMin.y - 10.f * scale) * 3.f, (rowMax.x - ImGui::GetCursorScreenPos().x) * (tight ? 0.36f : 0.45f));
    const float bannerTop = rowMin.y + (rowMax.y - rowMin.y - bannerW / 3.f) * 0.5f;
    const ImVec2 bannerAt(ImGui::GetCursorScreenPos().x, bannerTop);
    drawBanner(dl, d, bannerAt, bannerW, scale);
    const float textX = bannerAt.x + bannerW + (tight ? 8.f : 14.f) * scale;
    ImGui::SetCursorScreenPos(ImVec2(textX, tight ? (rowMin.y + rowMax.y - ImGui::GetTextLineHeight()) * 0.5f
                                                       : (rowMin.y + rowMax.y) * 0.5f -
                                                             ImGui::GetTextLineHeightWithSpacing() +
                                                             ImGui::GetStyle().ItemSpacing.y * 0.5f));
    ImGui::BeginGroup();
    const float textW = rowMax.x - textX - 6.f * scale;
    if (playable) {
      ImGui::TextUnformatted(fit(label, textW).c_str());
    } else {
      ImGui::TextDisabled("%s", fit(label, textW).c_str());
    }
    if (!tight) {
      const std::string second = d.version != nullptr ? std::string(d.version->id) : d.name;
      ImGui::TextDisabled("%s", fit(second, textW).c_str());
    }
    ImGui::EndGroup();
    ImGui::SetCursorScreenPos(ImVec2(rowMin.x, rowMax.y));
    ImGui::Dummy(ImVec2(0, (shortStage ? 0.f : 2.f) * scale));
    ImGui::PopID();
  }
  if (listChild) {
    ImGui::EndChild();
  }
  const float buttonsTop = ImGui::GetCursorScreenPos().y;
  // (a short wing, a phone held sideways too: the buttons a little lower and closer, all of them in sight; never
  // lower than a frame, a finger's size)
  const bool low = tight;
  if (!low) {
    ImGui::Spacing();
  }
  const ImVec2 buttonSize(0, low ? std::max(ImGui::GetFrameHeight(), ImGui::GetTextLineHeight() + 10.f * scale) : 0.f);
  if (low) {
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(style.ItemSpacing.x, (shortStage ? 3.f : 5.f) * scale)); // (their rows closer)
  }
  // Add a game... (a file of any of the four; a folder beside it where a folder can be picked)
  // (no disc yet: the red button, in the headings' letters, where it fits the wing's width)
  const char* addLabel = portTrLabel("Add a game...##add_game");
  bool addPrimary = l.discs.empty() && !small;
  if (addPrimary) {
    ImGui::PushFont(gLauncherFonts.heading);
    addPrimary = ImGui::CalcTextSize(addLabel, ImGui::FindRenderedTextEnd(addLabel)).x + 44.f * scale <=
                 ImGui::GetContentRegionAvail().x;
    ImGui::PopFont();
  }
  const bool addPressed = launcherOpenButton(addLabel, buttonSize, scale,
                                         addPrimary ? LauncherButton::Primary : LauncherButton::Normal);
  testItem("add_game");
#ifndef __ANDROID__
  if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal) && !touchScreen()) {
    ImGui::SetTooltip("%s", portTr("Or drop a game's file or folder on this window."));
  }
#endif
  if (l.discs.empty()) {
    sectionFocus(l, kSectionDiscs);
    launcherPoint(ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), true); // the glove: start here
  } else if (ImGui::IsItemFocused()) {
    l.section = kSectionDiscs;
  }
  const bool addKey = pageKey(ImGuiKey_GamepadFaceUp) || (ImGui::GetIO().KeyCtrl && pageKey(ImGuiKey_O));
  if (addPressed || addKey) {
    portYourGamesAddClear();
    pickAdd(l, !addPressed || l.pad); // (a controller's: not the dialog in Steam Deck's game mode)
  }
  const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
  {
    // (Android too: its own folder picker, pickAddFolder)
    const char* folderLabel = portTrLabel("A folder...##add_folder");
    const float folderW = ImGui::CalcTextSize(folderLabel, ImGui::FindRenderedTextEnd(folderLabel)).x + 46.f * scale; // (its button: the label and 44 round it)
    if (right - ImGui::GetItemRectMax().x - 10.f * scale >= folderW) {
      ImGui::SameLine(0, 10.f * scale);
    }
    const bool folderPressed = launcherOpenButton(folderLabel, buttonSize, scale);
    testItem("add_folder");
    if (folderPressed) {
      portYourGamesAddClear();
      pickAddFolder();
    }
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
      ImGui::SetTooltip("%s", portTr("Super Paper Mario as Dolphin extracted it, or the remake's files"));
    }
  }
  if (l.selected >= 0) {
    const char* removeLabel = portTrLabel("Remove from list");
    const float removeW = ImGui::CalcTextSize(removeLabel, ImGui::FindRenderedTextEnd(removeLabel)).x + 46.f * scale;
    if (right - ImGui::GetItemRectMax().x - 10.f * scale >= removeW) {
      ImGui::SameLine(0, 10.f * scale);
    }
    if (launcherButton(removeLabel, buttonSize, scale)) {
      l.discs.erase(l.discs.begin() + l.selected);
      l.selected = std::min(l.selected, static_cast<int>(l.discs.size()) - 1);
      save(l);
      launcherSound(LauncherSound::Back);
    }
  }
  if (low) {
    ImGui::PopStyleVar();
  }
  l.discButtonsH = ImGui::GetCursorScreenPos().y - buttonsTop + 4.f * scale;
  ImGui::EndChild();
}

// The right wing: the player's other games, Your games' lines (drawPm64's, wing: the same lines, links and words as
// the portrait layout's and the Settings page's; each linked by its own link's code)
void drawGamesWing(Launcher& l, float scale, ImVec2 size, bool shortStage, bool stretch = true) {
  ygShow(); // (tests: the stacked page, a phone held upright, scrolled to this part)
  beginPart("games_wing", size, scale, 6.f, 4.f);
  wingHeading(portTr("Your games"), scale, shortStage || l.discWingSmall); // (as Your discs' heading)
  // (a phone held sideways: a thin scrollbar, there only to show there is more; a finger drags the lines)
  ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, shortStage ? 5.f * scale : ImGui::GetStyle().ScrollbarSize);
  // (the grid all in view, what is under it in a part of its own: nothing here to scroll, no scrollbar beside it)
  const bool inView = sGridInView;
  ImGui::BeginChild("games", ImVec2(0, 0), ImGuiChildFlags_None,
                    inView ? ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse : 0);
  ImGui::PopStyleVar();
  if (inView && ImGui::GetScrollY() != 0.f) {
    ImGui::SetScrollY(0.f);
  }
  if (l.wantSection == kSectionGames) {
    sFocusLineMain = true;
    l.wantSection = -1;
  }
  sLineFocused = false;
  sLineCompact = true;
  sLinePhone = shortStage;
  {
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(ImGui::GetStyle().ItemSpacing.x, (shortStage ? 3.f : 4.f) * scale));
  }
  sGrid.stretch = stretch;
  drawPm64(l, scale, true);
  {
    ImGui::PopStyleVar();
  }
  sLineCompact = false;
  sLinePhone = false;
  if (sLineFocused) {
    l.section = kSectionGames;
  }
  ImGui::EndChild();
  ImGui::EndChild();
}

// A soft spotlight on the stage: a cone of warm light from above onto c, w wide at its foot
void spotlight(ImDrawList* dl, ImVec2 top, ImVec2 c, float w, float h) {
  // the beam: rings of faint light, widest and faintest first
  for (int i = 0; i < 10; i++) {
    const float k = 1.f - static_cast<float>(i) / 10.f;
    dl->AddEllipseFilled(c, ImVec2(w * 0.5f * k, h * 0.5f * k), IM_COL32(246, 196, 69, 9)); // (the stage's gold)
  }
  (void)top; // (on the page's paper: the glow alone, no beam from above)
}

// A paper note on the stage under the picture (what Add a game found, why a disc can't play), centred, w wide;
// working: still at it (a Paper Mario 64 ROM being read), a small spinner before the text
void stageNote(const char* text, float w, float scale, bool good, bool working = false) {
  if (text == nullptr || text[0] == '\0') {
    return;
  }
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const float pad = 12.f * scale;
  const float spin = working ? 22.f * scale : 0.f; // (the spinner's room)
  w = std::min(w, ImGui::GetContentRegionAvail().x); // (never past its part's edge)
  const float inner = w - pad * 2.f - spin;
  const ImVec2 ts = ImGui::CalcTextSize(text, nullptr, false, inner);
  const float boxW = std::min(w, ts.x + pad * 2.f + spin);
  const float x = ImGui::GetCursorScreenPos().x + (ImGui::GetContentRegionAvail().x - boxW) * 0.5f;
  const ImVec2 a(x, ImGui::GetCursorScreenPos().y), b(x + boxW, a.y + ts.y + pad * 1.4f);
  launcherStrip(dl, a, b, scale, good ? IM_COL32(214, 240, 206, 255) : IM_COL32(255, 236, 196, 255));
  if (working) {
    // a ring of dots, the gold one going round (the link's stage's spinner, small)
    const ImVec2 c(a.x + pad + 7.f * scale, (a.y + b.y) * 0.5f);
    const int lit = static_cast<int>(ImGui::GetTime() * 10.0) % 8;
    for (int i = 0; i < 8; i++) {
      const float t = 6.2831853f * static_cast<float>(i) / 8.f - 1.5707963f;
      const int behind = (lit - i + 8) % 8;
      dl->AddCircleFilled(ImVec2(c.x + std::cos(t) * 7.f * scale, c.y + std::sin(t) * 7.f * scale), 1.8f * scale,
                          behind == 0 ? kGold : behind < 3 ? IM_COL32(214, 160, 60, 255) : IM_COL32(190, 170, 140, 255));
    }
  }
  ImGui::SetCursorScreenPos(ImVec2(a.x + pad + spin, a.y + pad * 0.7f));
  ImGui::PushTextWrapPos(a.x + pad + spin + inner - ImGui::GetWindowPos().x); // (the wrap is in the window's own coordinates)
  ImGui::TextUnformatted(text);
  ImGui::PopTextWrapPos();
  ImGui::SetCursorScreenPos(ImVec2(ImGui::GetWindowPos().x + ImGui::GetStyle().WindowPadding.x, b.y + 6.f * scale));
}

// The middle of the stage: the chosen disc's picture under the spotlight, its name plate, and what was said
void drawSpotlight(Launcher& l, float scale, ImVec2 size, float time, bool shortStage) {
  (void)time;
  ImVec2 at = ImGui::GetCursorScreenPos();
  // (the co-op offer under the plate takes room: the picture gives way, and what still doesn't fit scrolls)
  const bool offered = sCoopH > 0.f;
  ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, offered ? 5.f * scale : ImGui::GetStyle().ScrollbarSize);
  ImGui::BeginChild("spotlight", size, offered ? ImGuiChildFlags_NavFlattened : ImGuiChildFlags_None,
                    ImGuiWindowFlags_NoBackground | (offered ? 0 : ImGuiWindowFlags_NoScrollbar));
  ImGui::PopStyleVar();
  at.y -= ImGui::GetScrollY(); // (the places below are absolute: they go with the scroll)
  // the picture, its plate and the notes under it (the co-op offer too) as one group, centred in the middle's height;
  // the picture as large as leaves the rest its room. From last frame's: the group's height, and what of it isn't the
  // picture (the plate's and notes' real heights: their text wraps)
  static float sSpotUsed = 0.f, sSpotRest = -1.f;
  const float centre = !sUpright && sSpotUsed > 0.f ? std::max(0.f, (size.y - sSpotUsed) * 0.5f) : 0.f;
  ImDrawList* dl = ImGui::GetWindowDrawList();
  int addState = -1;
  const char* added = portYourGamesAddMessage(&addState);
  const bool have = l.selected >= 0 && l.selected < static_cast<int>(l.discs.size());
  const std::string problem = have ? playProblem(l.discs[l.selected]) : std::string();
  if (have) {
    codeCheck(l, l.selected); // (once a disc: then from disc_code.txt)
  }
  // a modded disc: what of it runs, under its picture; what Add found isn't
  // said beside it (its note says more)
  const bool modDisc = have && !modNote(l.discs[l.selected]).empty();
  const std::string modded = modDisc && !shortStage ? modNote(l.discs[l.selected]) : std::string(); // (a phone held
  // sideways: no room in the middle; its notice card said it)
  // the notes under the plate: their room first (the picture takes what is left)
  float notesH = 0.f;
  const float noteW = size.x * 0.96f;
  if (shortStage || modDisc) {
    added = ""; // (a phone held sideways: a toast over the foot of the middle, below)
  }
  for (const char* t : {added, problem.c_str(), l.status != problem ? l.status.c_str() : "", modded.c_str()}) {
    if (t[0] != '\0') {
      const float spin = t == added && addState == 2 ? 22.f * scale : 0.f; // (stageNote's spinner)
      notesH += ImGui::CalcTextSize(t, nullptr, false, noteW - 24.f * scale - spin).y + 22.f * scale;
    }
  }
  if (offered) {
    notesH += sCoopH + 16.f * scale;
  }
  const float plateH = ImGui::GetTextLineHeight() * (shortStage ? 1.4f : 2.6f) + 22.f * scale;
  // (the picture gives way first: the plate and the notes keep their room)
  const float rest = sSpotRest >= 0.f ? sSpotRest : plateH + notesH + 30.f * scale;
  float picW = std::min(size.x * 0.92f, (size.y - rest - 2.f * scale) * 3.f);
  // (with the offer up and no room for a picture worth the name, neither it nor the plate: the offer first)
  const bool hidePic = offered && (picW < 150.f * scale || sUpright);
  picW = hidePic ? 0.f : std::max(picW, 90.f * scale);
  const float picH = picW / 3.f;
  const float picX = at.x + (size.x - picW) * 0.5f, picY = at.y + 8.f * scale + centre;
  if (!hidePic) {
    spotlight(dl, ImVec2(at.x + size.x * 0.5f, at.y - 60.f * scale), ImVec2(at.x + size.x * 0.5f, picY + picH * 0.9f),
              std::min(size.x * 1.15f, picW * 1.6f), picH * 1.5f);
  }
  if (hidePic) {
    // (no picture: the notes and the offer from the top)
  } else if (have) {
    Disc& d = l.discs[l.selected];
    drawBanner(dl, d, ImVec2(picX, picY), picW, scale);
    if (d.version != nullptr) {
      launcherRegionTag(dl, ImVec2(picX + picW - 22.f * scale, picY + picH - 18.f * scale), regionOf(d.version), 30.f * scale);
    }
  } else {
    // no disc yet: the empty frame, waiting for one
    const float line = std::max(1.5f, 2.f * scale);
    dl->AddRectFilled(ImVec2(picX, picY), ImVec2(picX + picW, picY + picH), IM_COL32(236, 222, 196, 70), 6.f * scale);
    for (float x = picX; x < picX + picW; x += 18.f * scale) { // a dashed edge
      dl->AddLine(ImVec2(x, picY), ImVec2(std::min(x + 9.f * scale, picX + picW), picY), IM_COL32(255, 247, 228, 180), line);
      dl->AddLine(ImVec2(x, picY + picH), ImVec2(std::min(x + 9.f * scale, picX + picW), picY + picH),
                  IM_COL32(255, 247, 228, 180), line);
    }
  }
  ImGui::SetCursorScreenPos(ImVec2(at.x, hidePic ? picY : picY + picH + 14.f * scale));
  // the plate: the release's name and its disc ID (or a welcome)
  if (!hidePic) {
    std::string title, sub;
    if (!have) {
      title = portTr("Welcome!");
      sub = portTr("Add the disc image of your copy of the game to play.");
    } else if (l.discs[l.selected].version != nullptr) {
      const Disc& d = l.discs[l.selected];
      title = portTr(d.version->name);
      if (!title.empty() && std::islower(static_cast<unsigned char>(title[0]))) {
        title[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(title[0])));
      }
      sub = portTrf("Disc ID %s", d.version->id);
      if (shortStage) {
        title += "  ";
        title += d.version->id; // (one line: the plate keeps the picture its room)
        sub.clear();
      }
    } else {
      title = l.discs[l.selected].exists ? portTr("Unknown disc image") : portTr("Missing file");
      sub = l.discs[l.selected].name;
    }
    ImFont* head = gLauncherFonts.heading;
    float hs = head->FontSize * ImGui::GetIO().FontGlobalScale;
    {
      // (a narrow middle, a phone held sideways: the name a little smaller, never cut off at its sides)
      const float full = head->CalcTextSizeA(hs, FLT_MAX, 0.f, title.c_str()).x;
      if (full > size.x - 8.f * scale && full > 0.f) {
        hs *= std::max(0.7f, (size.x - 8.f * scale) / full);
      }
    }
    const float tw = std::max(head->CalcTextSizeA(hs, FLT_MAX, 0.f, title.c_str()).x,
                              std::min(ImGui::CalcTextSize(sub.c_str()).x, size.x * 0.9f));
    const float w = std::min(size.x, tw + 48.f * scale);
    const float subH = sub.empty() ? -6.f * scale : ImGui::CalcTextSize(sub.c_str(), nullptr, false, w - 40.f * scale).y;
    const ImVec2 a(at.x + (size.x - w) * 0.5f, ImGui::GetCursorScreenPos().y);
    const ImVec2 b(a.x + w, a.y + hs * 1.15f + subH + 20.f * scale);
    dl->AddText(head, hs, ImVec2(a.x + (w - head->CalcTextSizeA(hs, FLT_MAX, 0.f, title.c_str()).x) * 0.5f, a.y + 8.f * scale),
                kInk, title.c_str());
    ImGui::SetCursorScreenPos(ImVec2(a.x + 20.f * scale, a.y + 10.f * scale + hs * 1.15f));
    ImGui::PushTextWrapPos(b.x - 20.f * scale - ImGui::GetWindowPos().x);
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    const float subW = ImGui::CalcTextSize(sub.c_str(), nullptr, false, w - 40.f * scale).x;
    ImGui::SetCursorScreenPos(ImVec2(a.x + (w - subW) * 0.5f, ImGui::GetCursorScreenPos().y));
    ImGui::TextUnformatted(sub.c_str());
    ImGui::PopStyleColor();
    ImGui::PopTextWrapPos();
    ImGui::SetCursorScreenPos(ImVec2(at.x, b.y + 12.f * scale));
  }
  stageNote(added, noteW, scale, addState == 1, addState == 2);
  stageNote(problem.c_str(), noteW, scale, false);
  if (l.status != problem) {
    stageNote(l.status.c_str(), noteW, scale, false);
  }
  stageNote(modded.c_str(), noteW, scale, false);
  if (have && problem.empty() && l.discs[l.selected].version == portVersionSelf()) {
    const float bw = std::min(size.x * 0.8f, 420.f * scale);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (size.x - bw) * 0.5f);
    ImGui::BeginGroup();
    if (l.wantSection == kSectionOffer && offered) {
      sCoopFocusWanted = true;
      l.wantSection = -1;
    }
    sCoopFocused = false;
    drawCoopCopy(bw, 0.f, scale); // (a co-op guest's copy of the host's save, offered)
    if (sCoopFocused) {
      l.section = kSectionOffer;
    }
    ImGui::EndGroup();
    ImGui::Dummy(ImVec2(0, 6.f * scale));
  }
  sSpotUsed = ImGui::GetCursorScreenPos().y - at.y - centre;
  sSpotRest = sSpotUsed - picH;
  if (offered) {
    // what doesn't fit scrolls: the wheel, a finger or the mouse dragging it, a controller's right stick, Page Up and
    // Page Down (a focused button scrolls into view itself)
    sCoopScrollY = ImGui::GetScrollY();
    sCoopScrollMax = ImGui::GetScrollMaxY();
    if (ImGui::GetScrollMaxY() > 0.f) {
      float stick = ImGui::GetKeyData(ImGuiKey_GamepadRStickDown)->AnalogValue -
                    ImGui::GetKeyData(ImGuiKey_GamepadRStickUp)->AnalogValue;
      if (sStickTest != 0) { // (tests: the stick held, in frames)
        stick += sStickTest > 0 ? 1.f : -1.f;
        sStickTest += sStickTest > 0 ? -1 : 1;
      }
      float dy = std::fabs(stick) > 0.2f ? stick * ImGui::GetTextLineHeight() * 18.f * ImGui::GetIO().DeltaTime : 0.f;
      // (a finger or the mouse down in the panel drags it, wherever it moves to; the pad's page keys move the focus,
      // which scrolls it into view)
      static bool sArmed = false;
      if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        const ImGuiID activeId = ImGui::GetActiveID();
        sArmed = ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) &&
                 (activeId == 0 || activeId == ImGui::GetCurrentWindow()->MoveId);
      } else if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
        sArmed = false;
      }
      if (sArmed && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 8.f * scale)) {
        dy -= ImGui::GetIO().MouseDelta.y;
      }
      if (dy != 0.f) {
        ImGui::SetScrollY(std::clamp(ImGui::GetScrollY() + dy, 0.f, ImGui::GetScrollMaxY()));
      }
    }
  }
  if (shortStage) {
    // a phone held sideways: what Add a game found, as a toast over the top of the middle (the picture, not the
    // plate's name under it) for about eight seconds (counted in frames: a test's clock is its frames), whole and
    // wrapped
    static std::string sShown;
    static int sShownAt = 0;
    const char* said = modDisc ? "" : portYourGamesAddMessage(&addState); // (a modded disc: its own note instead)
    if (sShown != said) {
      sShown = said;
      sShownAt = ImGui::GetFrameCount();
    }
    if (!sShown.empty() && ImGui::GetFrameCount() - sShownAt < 480) {
      const float h = ImGui::CalcTextSize(sShown.c_str(), nullptr, false, noteW - 24.f * scale).y + 17.f * scale;
      ImGui::SetCursorScreenPos(ImVec2(at.x + ImGui::GetStyle().WindowPadding.x, std::max(at.y + 2.f * scale, picY + picH - h)));
      stageNote(sShown.c_str(), noteW, scale, addState == 1, addState == 2);
    }
  }
  ImGui::EndChild();
}

// The bar along the footlights: the disc's one play button, large (Continue, New adventure or Play), where it left
// off, Start from the title, and Skip to this disc next time. New adventure's question (where it starts) takes the
// bar while it is asked.
void drawPlayBar(Launcher& l, float scale, ImVec2 size, bool shortStage) {
  beginPart("play_bar", size, scale, 6.f, 4.f, ImGuiWindowFlags_NoScrollbar);
  const float barTop = ImGui::GetCursorScreenPos().y;
  const float rightEdge = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
  const bool have = l.selected >= 0 && l.selected < static_cast<int>(l.discs.size());
  const std::string problem = have ? playProblem(l.discs[l.selected]) : portTr("Add a game first.");
  SDL_Time resumed = 0;
  const bool canContinue = have && problem.empty() && !resumeFile(l.discs[l.selected], &resumed).empty();
  const bool canNew = have && problem.empty() && !canContinue && l.discs[l.selected].version == portVersionSelf() &&
                      !cardNow().any && cardNow().firstFree >= 0;
  ImFont* head = gLauncherFonts.heading;
  const float bigH = shortStage ? ImGui::GetFrameHeight() * 1.05f
                                : std::max(ImGui::GetFrameHeight() * 1.45f, head->FontSize * ImGui::GetIO().FontGlobalScale * 1.5f);
  // (a narrow page, a phone held upright: the play button across it, the rest under it)
  const bool narrowBar = size.x < 560.f * scale;
  const float bigW = narrowBar ? size.x - 16.f * scale : std::min(size.x * (shortStage ? 0.3f : 0.32f), 320.f * scale);
  // the right's two, measured first: where-it-left-off's words beside the play button only where all fit on one row
  const char* titleLabel = portTrLabel("Start from the title");
  const char* skipLabel = portTr("Skip next time");
  const float titleW = ImGui::CalcTextSize(titleLabel, ImGui::FindRenderedTextEnd(titleLabel)).x + 52.f * scale;
  const float skipW = ImGui::GetFrameHeight() + ImGui::GetStyle().ItemInnerSpacing.x + ImGui::CalcTextSize(skipLabel).x;
  const float rowStart = ImGui::GetCursorScreenPos().x;
  const float savedW = std::max(ImGui::CalcTextSize(portTr("Your adventure, as you left it")).x,
                                ImGui::CalcTextSize(portTr("Where you left off, %04d-%02d-%02d %02d:%02d")).x);
  const bool saveWords = !shortStage && !narrowBar && rowStart + bigW + 16.f * scale + savedW + 24.f * scale + titleW + 20.f * scale +
                                               skipW <= rightEdge;
  const float y0 = ImGui::GetCursorPosY();
  if (sNewAsk && canNew) {
    // where does the new adventure start? (the setting: offered)
    const int pick = newFileChoice(scale);
    sectionFocus(l, kSectionBar);
    if (pick >= 0) {
      sNewAsk = false;
      portBootRequestNew(cardNow().firstFree, pick);
      play(l, l.selected);
    }
    if (sNewAsk && (launcherButton(portTrLabel("Back##new_ask"), ImVec2(0, 0), scale) || takeBack())) {
      sNewAsk = false;
      launcherSound(LauncherSound::Back);
    }
    l.barH = ImGui::GetCursorScreenPos().y - barTop;
    ImGui::EndChild();
    return;
  }
  ImGui::BeginDisabled(!problem.empty());
  const char* bigLabel = canContinue ? portTrLabel("Continue")
                         : canNew    ? portTrLabel("New adventure")
                         : have && l.discs[l.selected].version != nullptr && l.discs[l.selected].version != portVersionSelf() &&
                                   !phoneApp() // (a phone's app starts no other build)
                             ? portTrLabel("Play (starts its build)")
                             : portTrLabel("Play");
  ImGui::PushFont(head);
  const bool big = launcherButton(bigLabel, ImVec2(bigW, bigH), scale, LauncherButton::Primary);
  ImGui::PopFont();
  testItem("play");
  sectionFocus(l, kSectionBar);
  const bool start = problem.empty() && pageKey(ImGuiKey_GamepadStart);
  if (big || start) {
    if (canContinue) {
      continueGame(l, l.selected);
    } else if (canNew) {
      sNewAsk = rogueportMode() == 1;
      if (!sNewAsk) {
        portBootRequestNew(cardNow().firstFree, rogueportMode() == 2);
        play(l, l.selected);
      }
    } else if (have) {
      play(l, l.selected);
    }
  }
  ImGui::EndDisabled();
  // where it left off, beside it
  if (saveWords) {
  ImGui::SameLine(0, 16.f * scale);
  ImGui::BeginGroup();
  ImGui::SetCursorPosY(y0 + (bigH - ImGui::GetTextLineHeightWithSpacing() * 2.f) * 0.5f);
  if (canContinue) {
    SDL_DateTime t;
    ImGui::TextUnformatted(portTr("Your adventure, as you left it"));
    if (SDL_TimeToDateTime(resumed, &t, true)) {
      ImGui::TextDisabled(portTr("Where you left off, %04d-%02d-%02d %02d:%02d"), t.year, t.month, t.day, t.hour, t.minute);
    }
  } else if (canNew) {
    ImGui::TextUnformatted(portTr("No save yet"));
    ImGui::TextDisabled("%s", portTr("A new file, straight into the story"));
  } else if (!problem.empty()) {
    ImGui::TextDisabled("%s", fit(problem, std::max(80.f * scale, size.x * 0.3f)).c_str());
  }
  ImGui::EndGroup();
  }
  // at the right: Start from the title, then Skip
  PortSettings* s = portSettings();
  const bool oneRow = ImGui::GetItemRectMax().x + 24.f * scale + titleW + 20.f * scale + skipW <= rightEdge;
  if (oneRow) {
    ImGui::SameLine(rightEdge - ImGui::GetWindowPos().x - titleW - 20.f * scale - skipW);
    ImGui::SetCursorPosY(y0 + (bigH - ImGui::GetFrameHeight()) * 0.5f);
  }
  ImGui::BeginDisabled(!problem.empty() || !(canContinue || canNew));
  if (launcherButton(titleLabel, ImVec2(titleW, 0), scale)) {
    play(l, l.selected);
  }
  testItem("title");
  if (ImGui::IsItemFocused()) {
    l.section = kSectionBar;
  }
  ImGui::EndDisabled();
  if (ImGui::GetItemRectMax().x + 20.f * scale + skipW <= rightEdge) { // (else under it: a narrow page)
    ImGui::SameLine(0, 20.f * scale);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + (ImGui::GetItemRectSize().y - ImGui::GetFrameHeight()) * 0.5f);
  }
  bool skip = s->launcherSkip != 0;
  const bool skipChanged = ImGui::Checkbox((std::string(skipLabel) + "###skip_next").c_str(), &skip);
  launcherClipCheck("skip_next");
  if (skipChanged) {
    s->launcherSkip = skip ? 1 : 0;
    portSettingsSave();
    std::printf("[launcher] skip next time: %d\n", s->launcherSkip);
    std::fflush(stdout);
  }
  testItem("skip");
  if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal) || (ImGui::IsItemFocused() && l.pad)) {
    ImGui::SetTooltip("%s", portTr("Skip to this disc next time. To see this screen again: Settings > General in the "
                                   "game."));
  }
  if (ImGui::IsItemFocused()) {
    l.section = kSectionBar;
  }
  l.barH = oneRow ? bigH : std::max(bigH, ImGui::GetCursorScreenPos().y - barTop - ImGui::GetStyle().ItemSpacing.y);
  ImGui::EndChild();
}

// The Play page on a phone held upright (a narrow stage): the same page, its parts stacked: the disc and the bar,
// then the discs, the games and the language, dotted rules between them; the page scrolls
void drawFootlightsUpright(Launcher& l, float scale, float time) {
  beginCard("play_page", ImVec2(0, 0), scale, 12.f);
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const float w = ImGui::GetContentRegionAvail().x;
  const float gap = 16.f * scale;
  const float frameH = ImGui::GetFrameHeight();
  float spotH = sCoopH > 0.f ? 10.f * scale : w / 3.f + ImGui::GetTextLineHeight() * 2.6f + 40.f * scale; // (an offer up: no picture)
  {
    // (and its notes under it: what Add a game found, why a disc can't play)
    const bool have = l.selected >= 0 && l.selected < static_cast<int>(l.discs.size());
    const std::string problem = have ? playProblem(l.discs[l.selected]) : std::string();
    const std::string modded = have ? modNote(l.discs[l.selected]) : std::string();
    for (const char* t : {portYourGamesAddMessage(nullptr), problem.c_str(), l.status != problem ? l.status.c_str() : "",
                          modded.c_str()}) {
      if (t[0] != '\0') {
        spotH += ImGui::CalcTextSize(t, nullptr, false, w - 40.f * scale).y + 26.f * scale;
      }
    }
  }
  if (sCoopH > 0.f) {
    spotH += sCoopH + 16.f * scale; // (the co-op offer under them)
  }
  const float barH = std::max(l.barH, frameH * 1.45f) + 8.f * scale;
  const float rowH = ImGui::GetTextLineHeightWithSpacing() * 2.f + 10.f * scale;
  const float discsH = 52.f * scale + rowH * std::clamp(static_cast<float>(l.discs.size()), 1.f, 3.f) +
                       (l.discButtonsH > 0.f ? l.discButtonsH : frameH * 3.f) + 12.f * scale;
  // (Your games' cards at their own height, two rows of them before they are first drawn)
  // (and what is under them, a note or an open What it adds, up to a few lines: it scrolls in its own part)
  const float gamesH = ImGui::GetTextLineHeight() * 2.f + 20.f * scale +
                       (sGridNaturalH > 0.f ? sGridNaturalH + 10.f * scale
                                            : (frameH + ImGui::GetTextLineHeight() * 2.f + 30.f * scale) * 2.f) +
                       (sGridAfterH > 0.f ? std::min(sGridAfterH, ImGui::GetTextLineHeight() * 8.f) + 10.f * scale : 0.f);
  const float langH = std::max(l.langH, frameH) + 8.f * scale;
  float y = ImGui::GetCursorScreenPos().y;
  const float x = ImGui::GetCursorScreenPos().x;
  auto rule = [&]() {
    pageRule(dl, ImVec2(x, y + gap * 0.5f), ImVec2(x + w, y + gap * 0.5f), scale);
    y += gap;
  };
  ImGui::SetCursorScreenPos(ImVec2(x, y));
  sUpright = true;
  drawSpotlight(l, scale, ImVec2(w, spotH), time, false);
  sUpright = false;
  y += spotH;
  ImGui::SetCursorScreenPos(ImVec2(x, y));
  drawPlayBar(l, scale, ImVec2(w, barH), false);
  y += barH;
  rule();
  ImGui::SetCursorScreenPos(ImVec2(x, y));
  drawDiscWing(l, scale, ImVec2(w, discsH), false);
  y += discsH;
  rule();
  ImGui::SetCursorScreenPos(ImVec2(x, y));
  drawGamesWing(l, scale, ImVec2(w, gamesH), false, false);
  y += gamesH;
  rule();
  ImGui::SetCursorScreenPos(ImVec2(x, y));
  drawLanguage(l, scale, ImVec2(w, langH), false);
  y += langH;
  ImGui::SetCursorScreenPos(ImVec2(x, y));
  ImGui::Dummy(ImVec2(w, 4.f * scale)); // (the page's scroll reaches its last row)
  ImGui::EndChild();
}

// The Play tab, wide: the two wings and the middle over the bar, in the page's room (at, size)
void drawFootlights(Launcher& l, float scale, float time, bool shortStage) {
  // One paper page, as the Settings, Mods and About tabs have, the tabs on its top edge: the discs at its left and
  // Your games at its right, the chosen disc in the middle, dotted rules between them; the language and the bar its
  // bottom rows
  // (its paper the same rectangle as the other tabs': only the padding inside it is the page's own)
  beginCard("play_page", ImVec2(0, 0), scale, shortStage ? 7.f : 16.f);
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const ImVec2 avail = ImGui::GetContentRegionAvail();
  const ImVec2 origin = ImGui::GetCursorScreenPos();
  // (a short stage, a phone held sideways: the rows closer, the wings get the height)
  const float gap = (shortStage ? 8.f : 18.f) * scale; // (a rule in the middle of each)
  const float rowPad = (shortStage ? 4.f : 8.f) * scale;
  const float barH = std::max(l.barH, ImGui::GetFrameHeight() * (shortStage ? 1.05f : 1.45f)) + rowPad;
  const float langH = std::max(l.langH, ImGui::GetFrameHeight()) + rowPad;
  const float stageH = avail.y - barH - langH - gap * 2.f;
  float leftW = std::clamp(avail.x * (shortStage ? 0.2f : 0.25f), (shortStage ? 150.f : 240.f) * scale, 380.f * scale);
  if (!l.discs.empty()) {
    // (wide enough for Remove from list, and for Add a game... and A folder... side by side, as drawDiscWing measures
    // them, where the middle can spare it: a button cut off at the side, or a row of buttons more under the discs,
    // otherwise)
    auto buttonW = [&](const char* label) {
      return ImGui::CalcTextSize(label, ImGui::FindRenderedTextEnd(label)).x + 52.f * scale;
    };
    float need = buttonW(portTrLabel("Remove from list"));
#if !defined(__ANDROID__) // (Android: A folder... goes under Add a game... where the wing has no room for both)
    if (!shortStage) { // (a phone held sideways: the middle keeps its width for the release's name)
      need = std::max(need, buttonW(portTrLabel("Add a game...##add_game")) +
                                buttonW(portTrLabel("A folder...##add_folder")) + 10.f * scale);
    }
#endif
    need += 2.f * 6.f * scale + 4.f * scale; // (the wing's padding)
    leftW = std::max(leftW, std::min(need, avail.x * (shortStage ? 0.26f : 0.3f)));
  }
  // (Your games' two columns of cards: a third of the page, more of a narrow one; the middle gives it)
  float rightW = std::clamp(avail.x * (shortStage ? 0.42f : avail.x < 1000.f * scale ? 0.4f : 0.36f),
                                  (shortStage ? 250.f : 270.f) * scale, (shortStage ? 420.f : 540.f) * scale);
  float midW = avail.x - leftW - rightW - gap * 2.f;
  {
    // (the middle never a sliver: the right gives way first, then the left, down to their least)
    // (a phone held sideways: less, so the discs' buttons keep their whole width; the picture gives way)
    const float midMin = (shortStage ? 240.f : 300.f) * scale;
    if (midW < midMin) {
      const float takeR = std::min(midMin - midW, rightW - (shortStage ? 250.f : 270.f) * scale);
      rightW -= std::max(0.f, takeR);
      midW += std::max(0.f, takeR);
    }
    if (midW < midMin) {
      const float takeL = std::min(midMin - midW, leftW - (shortStage ? 150.f : 240.f) * scale);
      leftW -= std::max(0.f, takeL);
      midW += std::max(0.f, takeL);
    }
  }
  drawDiscWing(l, scale, ImVec2(leftW, stageH), shortStage);
  ImGui::SetCursorScreenPos(ImVec2(origin.x + leftW + gap, origin.y));
  drawSpotlight(l, scale, ImVec2(midW, stageH), time, shortStage);
  ImGui::SetCursorScreenPos(ImVec2(origin.x + leftW + gap + midW + gap, origin.y));
  drawGamesWing(l, scale, ImVec2(rightW, stageH), shortStage);
  ImGui::SetCursorScreenPos(ImVec2(origin.x, origin.y + stageH + gap));
  drawLanguage(l, scale, ImVec2(avail.x, langH), shortStage);
  ImGui::SetCursorScreenPos(ImVec2(origin.x, origin.y + stageH + gap + langH + gap));
  drawPlayBar(l, scale, ImVec2(avail.x, barH), shortStage);
  // the rules: down between the three, across over the language and over the bar
  const float x1 = origin.x + leftW + gap * 0.5f, x2 = origin.x + leftW + gap + midW + gap * 0.5f;
  pageRule(dl, ImVec2(x1, origin.y + 4.f * scale), ImVec2(x1, origin.y + stageH - 4.f * scale), scale);
  pageRule(dl, ImVec2(x2, origin.y + 4.f * scale), ImVec2(x2, origin.y + stageH - 4.f * scale), scale);
  const float y1 = origin.y + stageH + gap * 0.5f, y2 = origin.y + stageH + gap + langH + gap * 0.5f;
  pageRule(dl, ImVec2(origin.x, y1), ImVec2(origin.x + avail.x, y1), scale);
  pageRule(dl, ImVec2(origin.x, y2), ImVec2(origin.x + avail.x, y2), scale);
  ImGui::EndChild();
  // (tests: the layout once, and the section the focus is in as it changes)
  static bool sSaid = false;
  if (!sSaid) {
    sSaid = true;
    std::printf("[launcher] footlights: %.0fx%.0f, discs %.0f, middle %.0f, games %.0f, bar %.0f\n", avail.x, avail.y,
                leftW, midW, rightW, barH);
    std::fflush(stdout);
  }
  static int sSection = -1;
  if (l.section != sSection) {
    sSection = l.section;
    static const char* const kNames[kSectionCount] = {"the bar", "the discs", "the co-op offer", "the games", "the language"};
    std::printf("[launcher] footlights section: %s\n", kNames[l.section]);
    std::fflush(stdout);
  }
}

void drawAbout(Launcher& l, float scale) {
  (void)l;
  const PortVersionInfo* self = portVersionSelf();
  beginCard("about", ImVec2(0, 0), scale);
  launcherHeading(portTr("About"), scale);
  ImGui::Spacing();
  ImGui::TextWrapped("%s", portTr("Paper Cut plays Paper Mario: The Thousand-Year Door as a native program, built from the "
                     "game's C decompilation, with no emulator. You need your own copy of the game: a disc image "
                     "of the Japanese, US or European release."));
  ImGui::Spacing();
  // the app's icon beside its version
  if (const ImTextureID icon = launcherBrandIconTexture(); icon != ImTextureID{}) {
    const float side = 64.f * scale;
    const ImVec2 at = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddImage(icon, at, ImVec2(at.x + side, at.y + side));
    ImGui::Dummy(ImVec2(side, side));
    ImGui::SameLine(0.f, 14.f * scale);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + (side - ImGui::GetTextLineHeightWithSpacing() * 2.f) * 0.5f);
  }
  ImGui::BeginGroup();
  ImGui::TextWrapped(portTr("Paper Cut %s"), PORT_VERSION);
  ImGui::TextWrapped(portTr("This build: %s (%s)"), portTr(self->name), self->version); // (a phone held upright: two lines)
  ImGui::EndGroup();
  portUpdateDrawNotice(); // a newer release, when the update check found one
  ImGui::Spacing();
  if (launcherButton(portTrLabel("What's new##about_news"), ImVec2(0, 0), scale)) {
    launcherNewsOpen(); // the card the first launch after an update shows (launcher_onboard.h)
  }
  testItem("about_news"); // (tests: tap:about_news)
  {
    // (beside What's new where it fits; under it on a phone held upright)
    const char* help = portTrLabel("How multiplayer works##about_help");
    const float helpW = ImGui::CalcTextSize(help, ImGui::FindRenderedTextEnd(help)).x + 44.f * scale;
    if (ImGui::GetItemRectMax().x + 12.f * scale + helpW <= ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x) {
      ImGui::SameLine(0, 12.f * scale);
    }
  }
  if (launcherButton(portTrLabel("How multiplayer works##about_help"), ImVec2(0, 0), scale)) {
    launcherHelpOpen();
  }
  testItem("about_help"); // (tests: tap:about_help)
  {
    // the Paper Cut Discord, in the browser (a link it couldn't open: shown, to go there by hand)
    static const char kDiscord[] = "https://discord.gg/qkSQuRPzcQ";
    static std::string sDiscordSaid;
    ImGui::Spacing();
    if (launcherButton(portTrLabel("The Paper Cut Discord##about_discord"), ImVec2(0, 0), scale)) {
      char why[600];
      sDiscordSaid = portOpenUrl(kDiscord) ? std::string() : std::string(portOpenError(why, sizeof(why), kDiscord, false));
    }
    note(sDiscordSaid.empty() ? portTr("Help, players for online games and ideas: discord.gg/qkSQuRPzcQ. Bugs still "
                                       "go to GitHub issues.")
                              : sDiscordSaid.c_str());
  }
  // the player's translations' credits, as their authors ask (docs/TRANSLATIONS.md)
  if (const std::string credits = portTranslationsCredits(); !credits.empty()) {
    ImGui::Spacing();
    ImGui::TextUnformatted(portTr("Your translations"));
    note(credits.c_str());
  }
  // a bug report's zip, its contents shown first, then GitHub's page (port/settings/features/report_problem.cpp)
  ImGui::Spacing();
  portReportProblemSection("about");
#if !(defined(__APPLE__) && TARGET_OS_IPHONE)
  // Quit: the app closed, as its window's close does (a controller alone, Steam Deck's game mode, has no other)
  ImGui::Spacing();
  if (launcherButton(portTrLabel("Quit##about_quit"), ImVec2(0, 0), scale)) {
    std::printf("[launcher] Quit\n");
    std::fflush(stdout);
    portSettingsSave();
    SDL_Event quit;
    SDL_zero(quit);
    quit.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&quit); // (Aurora's exit: portAuroraBeginFrame ends the program)
  }
#endif
  ImGui::Spacing();
  launcherHeading(portTr("Licences"), scale);
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("Paper Cut is under the MIT licence. It is built with: Aurora (MIT), SDL 3 (zlib), Dawn "
                     "(BSD 3-Clause), nod (MIT), Dear ImGui (MIT), FreeType (FreeType License), libpng (libpng "
                     "License), zlib (zlib), Zstandard (BSD 3-Clause), xxHash (BSD 2-Clause), {fmt} (MIT), Abseil "
                     "(Apache 2.0), Tracy (BSD 3-Clause), SQLite (public domain), MusyX (MIT), SGI's GLU "
                     "tessellator (SGI Free Software License B 2.0), and the Fredoka typeface (SIL Open Font "
                     "License 1.1)."));
  ImGui::TextWrapped("%s", portTr("Your music is read with stb_vorbis (public domain), dr_mp3 and dr_flac (public "
                                  "domain or MIT No Attribution)."));
  ImGui::TextWrapped("%s", portTr("The Archipelago randomizer's data comes from the TTYD apworld, ArchipelagoTTYD, by "
                                  "jamesbrq (MIT)."));
  ImGui::TextWrapped("%s", portTr("Controller mappings are from SDL_GameControllerDB, by its contributors (zlib)."));
  ImGui::TextWrapped("%s", portTr("The Paper Mario 64 partners' animations and some of their faces in the TTYD "
                                  "look are community-made art, used with the artists' permission."));
  ImGui::TextWrapped("%s", portTr("Readable text's typeface is Atkinson Hyperlegible, by the Braille Institute of "
                                  "America (SIL Open Font License 1.1)."));
  ImGui::TextWrapped("%s", portTr("The menus' letters in Russian, Polish, Korean, Chinese and other languages are Noto "
                                  "Sans, by the Noto Project Authors, and Noto Sans CJK, by Adobe (SIL Open Font License "
                                  "1.1)."));
  ImGui::TextWrapped("%s", portTr("HD textures use the weights of Real-ESRGAN's realesr-animevideov3 network, by Xintao "
                                  "Wang (BSD 3-Clause), and a scaler written from MMPX by Morgan McGuire and Mara Gagiu "
                                  "(MIT)."));
  if (portIceAvailable()) {
    ImGui::TextWrapped("%s", portTr("Online play's direct connection uses libjuice (Mozilla Public License 2.0, "
                                    "unchanged; its source: github.com/paullouisageneau/libjuice)."));
  }
#if !defined(__EMSCRIPTEN__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
  ImGui::TextWrapped("%s", portTr("Achievements reach RecompLauncher through the Recomp Achievements library, by "
                                  "Ripalda (Recomp Achievements License 1.0), with cJSON and rcheevos (MIT)."));
#endif
#if PORT_GPU_DRIVERS
  // (BSD 2-Clause: the notice, the conditions and the disclaimer go with the binary; the licence's own words, not
  // translated)
  ImGui::TextWrapped("%s", portTr("A GPU driver of your own is loaded with libadrenotools and liblinkernsbypass, "
                                  "Copyright (c) 2021, Billy Laws (BSD 2-Clause)."));
  if (ImGui::TreeNode(portTrLabel("Their licence##adrenotools_licence"))) {
    ImGui::TextWrapped(
        "BSD 2-Clause License\n\nCopyright (c) 2021, Billy Laws\n\nRedistribution and use in source and binary forms, "
        "with or without modification, are permitted provided that the following conditions are met:\n\n1. "
        "Redistributions of source code must retain the above copyright notice, this list of conditions and the "
        "following disclaimer.\n\n2. Redistributions in binary form must reproduce the above copyright notice, this "
        "list of conditions and the following disclaimer in the documentation and/or other materials provided with "
        "the distribution.\n\nTHIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS \"AS IS\" AND ANY "
        "EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND "
        "FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE "
        "LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT "
        "LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS "
        "INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT "
        "(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF "
        "THE POSSIBILITY OF SUCH DAMAGE.");
    ImGui::TreePop();
  }
#endif
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
  ImGui::TextWrapped("%s", portTr("The licence texts are in THIRD_PARTY.txt of Paper Cut's desktop packages and in its "
                     "source (docs/THIRD_PARTY.md)."));
#else
  ImGui::TextWrapped("%s", portTr("The licence texts are in THIRD_PARTY.txt and OFL.txt beside Paper Cut."));
#endif
  ImGui::PopStyleColor();
  ImGui::EndChild();
}

// One button's glyph with its top left at `at`, in the controller's own
// markings; returns its width (dl nullptr: only measured).
float padGlyph(ImDrawList* dl, PadButton b, SDL_GamepadType type, ImVec2 at, float h) {
  const float r = h * 0.5f;
  const ImVec2 c(at.x + r, at.y + r);
  ImFont* font = gLauncherFonts.heading;
  const float size = h * 0.72f;
  auto letter = [&](const char* text, ImU32 bg) {
    if (dl == nullptr) {
      return h;
    }
    dl->AddCircleFilled(c, r, bg);
    const ImVec2 sz = font->CalcTextSizeA(size, FLT_MAX, 0.f, text);
    dl->AddText(font, size, ImVec2(c.x - sz.x * 0.5f, c.y - sz.y * 0.5f), IM_COL32(255, 255, 255, 255), text);
    return h;
  };
  auto pill = [&](const char* text) {
    const ImVec2 sz = font->CalcTextSizeA(size * 0.8f, FLT_MAX, 0.f, text);
    const float w = std::max(h * 1.3f, sz.x + h * 0.6f);
    if (dl == nullptr) {
      return w;
    }
    dl->AddRectFilled(at, ImVec2(at.x + w, at.y + h), IM_COL32(255, 247, 228, 255), r);
    dl->AddText(font, size * 0.8f, ImVec2(at.x + (w - sz.x) * 0.5f, c.y - sz.y * 0.5f), kInk, text);
    return w;
  };
  if (b == kShoulders || b == kTriggers) {
    const bool n = nintendoPad(type), p = playstationPad(type);
    const char* left = b == kShoulders ? (n ? "L" : p ? "L1" : "LB") : (n ? "ZL" : p ? "L2" : "LT");
    const char* right = b == kShoulders ? (n ? "R" : p ? "R1" : "RB") : (n ? "ZR" : p ? "R2" : "RT");
    const float w = pill(left) + h * 0.2f;
    at.x += w;
    return w + pill(right);
  }
  if (b == kStart) {
    return pill(nintendoPad(type) ? "+" : playstationPad(type) ? "Options" : "Menu");
  }
  // confirm and back: the controller's own (its labels; a GameCube's A and B; the swap setting)
  // ($TTYD_LAUNCHER_PAD with none plugged in: the kind's, Nintendo's A on the right)
  SDL_GamepadButton button = b == kLeftFace ? SDL_GAMEPAD_BUTTON_WEST : SDL_GAMEPAD_BUTTON_NORTH;
  if (b == kConfirm || b == kBack) {
    const bool confirm = (b == kConfirm) != (portMenuPadId() == 0 && portMenuSwapped() != 0);
    if (portMenuPadId() != 0) {
      button = static_cast<SDL_GamepadButton>(portMenuRoleButton(b == kConfirm ? PORT_MENU_CONFIRM : PORT_MENU_BACK, 0));
    } else {
      button = (confirm == nintendoPad(type)) ? SDL_GAMEPAD_BUTTON_EAST : SDL_GAMEPAD_BUTTON_SOUTH;
    }
  }
  if (dl == nullptr) {
    return h; // measuring
  }
  const ImU32 dark = IM_COL32(52, 40, 34, 255);
  const float k = r * 0.45f;
  switch (SDL_GetGamepadButtonLabelForType(type, button)) {
  case SDL_GAMEPAD_BUTTON_LABEL_A:
    return letter("A", IM_COL32(84, 170, 72, 255));
  case SDL_GAMEPAD_BUTTON_LABEL_B:
    return letter("B", IM_COL32(214, 64, 56, 255));
  case SDL_GAMEPAD_BUTTON_LABEL_X:
    return letter("X", IM_COL32(60, 118, 214, 255));
  case SDL_GAMEPAD_BUTTON_LABEL_Y:
    return letter("Y", IM_COL32(226, 176, 34, 255));
  case SDL_GAMEPAD_BUTTON_LABEL_CROSS:
    dl->AddCircleFilled(c, r, dark);
    dl->AddLine(ImVec2(c.x - k, c.y - k), ImVec2(c.x + k, c.y + k), IM_COL32(124, 166, 232, 255), h * 0.1f);
    dl->AddLine(ImVec2(c.x + k, c.y - k), ImVec2(c.x - k, c.y + k), IM_COL32(124, 166, 232, 255), h * 0.1f);
    return h;
  case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE:
    dl->AddCircleFilled(c, r, dark);
    dl->AddCircle(c, k, IM_COL32(232, 96, 100, 255), 0, h * 0.1f);
    return h;
  case SDL_GAMEPAD_BUTTON_LABEL_SQUARE:
    dl->AddCircleFilled(c, r, dark);
    dl->AddRect(ImVec2(c.x - k * 0.85f, c.y - k * 0.85f), ImVec2(c.x + k * 0.85f, c.y + k * 0.85f),
                IM_COL32(222, 130, 196, 255), 0.f, 0, h * 0.1f);
    return h;
  case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE:
    dl->AddCircleFilled(c, r, dark);
    dl->AddTriangle(ImVec2(c.x, c.y - k), ImVec2(c.x + k, c.y + k * 0.75f), ImVec2(c.x - k, c.y + k * 0.75f),
                    IM_COL32(96, 200, 160, 255), h * 0.1f);
    return h;
  default:
    return letter(b == kConfirm ? "A" : b == kBack ? "B" : b == kLeftFace ? "X" : "Y", dark);
  }
}

// The launcher's Quit on its home screen (the Quit beside the tabs, or B, Escape, Android's back or the mouse's back on
// the Play tab with nothing open there): "Quit Paper Cut?" Yes / No, No chosen first. Not on iOS (Apple's apps don't
// close themselves). Yes: the settings saved, then the app ends as its window's close does (Android: the activity
// finishes, quit_aurora.c). The About page's Quit stays.
#if defined(__APPLE__) && TARGET_OS_IPHONE
constexpr bool kHomeQuit = false;
#else
constexpr bool kHomeQuit = true;
#endif
bool sQuitAsk = false;       // the question asked (opened at the next drawQuitAsk)
int sQuitAskFrame = -10;     // the last frame it was open (the controller's prompts: Choose, No)

void launcherQuitNow(const char* how) {
  std::printf("[launcher] Quit (%s)\n", how);
  std::fflush(stdout);
  portSettingsSave();
  SDL_Event quit;
  SDL_zero(quit);
  quit.type = SDL_EVENT_QUIT;
  SDL_PushEvent(&quit); // (Aurora's exit: portAuroraBeginFrame ends the program)
}

// Drawn each frame inside the launcher's window; nothing while it isn't asked. Touch, mouse, keyboard and controller
// alike: the focus starts on No; B, Escape, Android's back and the mouse's back are No.
void drawQuitAsk(float scale, bool pad) {
  static bool sOpened = false;
  if (sQuitAsk && !ImGui::IsPopupOpen("###quit_ask")) {
    ImGui::OpenPopup("###quit_ask");
    sOpened = true;
    std::printf("[launcher] Quit Paper Cut? asked\n");
    std::fflush(stdout);
  }
  sQuitAsk = false;
  if (!ImGui::IsPopupOpen("###quit_ask")) {
    return;
  }
  const ImVec2 screen = ImGui::GetIO().DisplaySize;
  ImGui::SetNextWindowPos(ImVec2(screen.x * 0.5f, screen.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSize(ImVec2(std::min(screen.x - 32.f * scale, 460.f * scale), 0));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24.f * scale, 20.f * scale));
  if (!ImGui::BeginPopupModal("###quit_ask", nullptr,
                              ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoTitleBar)) {
    ImGui::PopStyleVar();
    return;
  }
  sQuitAskFrame = ImGui::GetFrameCount();
  launcherHeading(portTr("Quit Paper Cut?"), scale);
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("Paper Cut closes. Your settings are kept."));
  ImGui::PopStyleColor();
  ImGui::Spacing();
  ImGui::Spacing();
  const bool yes = launcherButton(portTrLabel("Yes##quit_yes"), ImVec2(0, 0), scale);
  testItem("quit_yes");
  ImGui::SameLine(0, 12.f * scale);
  const bool no = launcherButton(portTrLabel("No##quit_no"), ImVec2(0, 0), scale, LauncherButton::Primary);
  testItem("quit_no");
  const bool justOpened = sOpened;
  if (sOpened) {
    ImGui::FocusItem(); // (a controller's and the keyboard's focus starts on No)
    ImGui::SetNavCursorVisible(pad);
    sOpened = false;
  }
  // the way back is No (not on the frame it opened: that press asked the question)
  const bool back = !justOpened && (ImGui::IsKeyPressed(ImGuiKey_Escape, false) || ImGui::IsMouseClicked(3));
  if (yes || no || back) {
    ImGui::CloseCurrentPopup();
  }
  ImGui::EndPopup();
  ImGui::PopStyleVar();
  if (yes) {
    launcherSound(LauncherSound::Select);
    launcherQuitNow("home");
  } else if (no || back) {
    std::printf("[launcher] Quit Paper Cut? No\n");
    std::fflush(stdout);
    launcherSound(LauncherSound::Back);
  }
}

// The controller's buttons for this screen, along the bottom of the stage.
bool sPromptsOnFloor = false; // (this frame's prompts on the floor below the stage: a phone held sideways)
bool sSetupPageShown = false; // (this frame's page is the setup page: its own prompts)
void drawPrompts(const Launcher& l, ImVec2 stageMin, ImVec2 stageMax, float scale, bool footlightsShown) {
  struct Prompt {
    PadButton button;
    const char* text;
  };
  std::vector<Prompt> prompts;
  if (portBindingsAsking()) {
    // a binding being asked for (Settings, Bindings): the answer, and the way out with a controller
    prompts.push_back({kStart, portTr("Hold: leave it as it is")});
  } else if (sSetupPageShown) {
    // the setup page: its cards, its quick picks and Start
    prompts.push_back({kConfirm, portTr("Choose")});
    prompts.push_back({kBack, portPresetPickerDue() || portFirstRunAgain() ? portTr("Skip") : portTr("Back")});
    prompts.push_back({kTop, portTr("Quick picks")});
    prompts.push_back({kStart, portTr("Start")});
  } else if (sQuitAskFrame >= ImGui::GetFrameCount() - 1) {
    prompts.push_back({kConfirm, portTr("Choose")}); // (Quit Paper Cut?: its No)
    prompts.push_back({kBack, portTr("No")});
  } else if (sGameInfoFrame >= ImGui::GetFrameCount() - 1) {
    prompts.push_back({kConfirm, portTr("Choose")}); // (a Your games card's What it adds: Close)
    prompts.push_back({kBack, portTr("Close")});
  } else if (sLinkChoiceFrame >= ImGui::GetFrameCount() - 1) {
    prompts.push_back({kConfirm, portTr("Choose")}); // (a Your games line's Link... choice: its way back)
    prompts.push_back({kBack, portTr("Back")});
  } else if (l.tab == 0 && sNewAsk) {
    prompts.push_back({kConfirm, portTr("Choose")}); // (a question on the Play card: its way back)
    prompts.push_back({kBack, portTr("Back")});
  } else if (l.tab == 0 && footlightsShown) {
    prompts.push_back({kConfirm, portTr("Choose")});
    if (!l.discs.empty()) {
      prompts.push_back({kStart, portTr("Play")});
    }
    if (kHomeQuit) {
      prompts.push_back({kBack, portTr("Quit")}); // (B on the home screen: Quit Paper Cut?, drawQuitAsk)
    }
    prompts.push_back({kTop, portTr("Add a game")});
    prompts.push_back({kLeftFace, portTr("Language")});
    prompts.push_back({kTriggers, portTr("Sections")});
  } else if (l.tab == 0) {
    if (!l.discs.empty()) {
      prompts.push_back({kConfirm, portTr("Play")});
    }
    if (kHomeQuit) {
      prompts.push_back({kBack, portTr("Quit")});
    }
    prompts.push_back({kTop, portTr("Add a disc")});
  } else {
    prompts.push_back({kConfirm, portTr("Choose")});
    prompts.push_back({kBack, portTr("Back")});
  }
  if (sSetupPageShown) {
    // (no tabs nor sections under the setup page)
  } else if (l.tab == kTabSettings && !portBindingsAsking()) { // Settings
    prompts.push_back({kTriggers, portTr("Sections")});
  } else if (l.tab == kTabMods && modbrowse::takesTriggers()) { // Mods > Browse: its list a page at a time
    prompts.push_back({kTriggers, portTr("Page")});
  }
  if (!portBindingsAsking() && !sSetupPageShown) {
    prompts.push_back({kShoulders, portTr("Tabs")});
  }
  const SDL_GamepadType type = padType();
  ImDrawList* dl = ImGui::GetForegroundDrawList();
  ImFont* font = gLauncherFonts.body;
  float h = 26.f * scale;
  float textSize = font->FontSize * ImGui::GetIO().FontGlobalScale;
  float gap = 8.f * scale, between = 26.f * scale;
  const auto rowWidth = [&]() {
    float w = 0.f;
    for (const Prompt& p : prompts) {
      w += padGlyph(nullptr, p.button, type, ImVec2(0.f, 0.f), h) + gap +
           font->CalcTextSizeA(textSize, FLT_MAX, 0.f, p.text).x + between;
    }
    return w - between;
  };
  // the row fits the stage (a phone held upright, a long translation): made
  // smaller, down to two thirds, then the last prompts left out
  const float avail = stageMax.x - stageMin.x;
  float width = rowWidth();
  if (width > avail && width > 0.f) {
    const float fit = std::max(2.f / 3.f, avail / width);
    h *= fit;
    textSize *= fit;
    gap *= fit;
    between *= fit;
    width = rowWidth();
    while (width > avail && prompts.size() > 1) {
      prompts.pop_back();
      width = rowWidth();
    }
  }
  ImVec2 at((stageMin.x + stageMax.x - width) * 0.5f, stageMax.y - h);
  if (sPromptsOnFloor) {
    // (on the floor, over the footlights' glow: a dark band behind them, so they read)
    dl->AddRectFilled(ImVec2(at.x - h * 0.6f, at.y - h * 0.2f), ImVec2(at.x + width + h * 0.6f, at.y + h * 1.2f),
                      IM_COL32(24, 14, 34, 190), h * 0.7f);
  }
  for (const Prompt& p : prompts) {
    at.x += padGlyph(dl, p.button, type, at, h) + gap;
    const ImVec2 sz = font->CalcTextSizeA(textSize, FLT_MAX, 0.f, p.text);
    dl->AddText(font, textSize, ImVec2(at.x, at.y + (h - sz.y) * 0.5f), IM_COL32(255, 247, 228, 255), p.text);
    at.x += sz.x + between;
  }
}

// $TTYD_LAUNCHER_TAB (tests, screenshots): the tab of that name at start, or "NAME@SECONDS" then
int startTab(float time) {
  static const char* want = SDL_getenv("TTYD_LAUNCHER_TAB");
  static const char* const kNames[kTabCount] = {"Play", "Settings", "Mods", "About"};
  if (want == nullptr) {
    return -1;
  }
  const char* at = std::strchr(want, '@');
  if (at != nullptr && time < static_cast<float>(std::atof(at + 1))) {
    return -1;
  }
  const size_t n = at != nullptr ? static_cast<size_t>(at - want) : std::strlen(want);
  // ("Online", the Multiplayer tab before online play moved into the game: Play)
  int found = n == 6 && std::strncmp(want, "Online", 6) == 0 ? kTabPlay : -1;
  for (int i = 0; i < kTabCount; i++) {
    if (std::strlen(kNames[i]) == n && std::strncmp(want, kNames[i], n) == 0) {
      found = i;
    }
  }
  want = nullptr;
  return found;
}

// $TTYD_LAUNCHER_ADD="SECONDS:PATH" (tests, screenshots): that disc image added then, as if picked
// (a Paper Mario 64 ROM: linked, as Add links one)
// (several: "SECONDS:PATH|SECONDS:PATH", each in turn: a disc and the linked games)
// $TTYD_LAUNCHER_DROP="SECONDS:PATH" (tests): that file or folder dropped on the window then (an SDL drop event, as
// the system sends one: dropEvent takes a game's, else the mod manager has it)
const char* sTestAdd = SDL_getenv("TTYD_LAUNCHER_ADD"); // (until all are added)
void testAdd(Launcher& l, float time) {
  static const char* sDrop = SDL_getenv("TTYD_LAUNCHER_DROP");
  if (sDrop != nullptr && std::strchr(sDrop, ':') != nullptr && time >= static_cast<float>(std::atof(sDrop))) {
    static std::string sPath; // (the event's data must outlive the event queue)
    sPath = std::strchr(sDrop, ':') + 1;
    SDL_Event e;
    SDL_zero(e);
    e.type = SDL_EVENT_DROP_FILE;
    e.drop.data = sPath.c_str();
    SDL_PushEvent(&e);
    std::printf("[launcher] TTYD_LAUNCHER_DROP: %s dropped\n", sPath.c_str());
    std::fflush(stdout);
    sDrop = nullptr;
  }
  const char*& add = sTestAdd;
  if (add == nullptr) {
    return;
  }
  const char* colon = std::strchr(add, ':');
  if (colon != nullptr && time >= static_cast<float>(std::atof(add))) {
    const char* bar = std::strchr(colon + 1, '|');
    const std::string path = bar != nullptr ? std::string(colon + 1, bar) : std::string(colon + 1);
    add = bar != nullptr ? bar + 1 : nullptr;
    takePicked(l, path.c_str());
  }
}

// $TTYD_LAUNCHER_INPUT="SECONDS:WHAT,..." (tests): each press at its time, as a player's: pad_a pad_b pad_x pad_y
// pad_lt pad_rt pad_lb pad_rb pad_start pad_up pad_down pad_left pad_right (a controller), f6 shift_f6 tab enter ctrl_l ctrl_o
// (the keyboard; left right up down the arrows), click:NAME (the mouse) or tap:NAME (a touch) on an item testItem named,
// hover:NAME (the mouse moved there, not pressed), vpad_BUTTON (a virtual controller's button: vpad_dright...),
// shot:NAME (a capture)
void testInput(float time) {
  static const char* sAt = SDL_getenv("TTYD_LAUNCHER_INPUT");
  static int sRelease = -1; // a key pressed last frame, let go this one
  static bool sMouseUp = false;
  static int sPadButton = -1; // pad_a's button, down last frame, let go this one
  static float sDragLeft = 0.f;
  static ImVec2 sDragPos;
  static std::string sVpadRelease; // the virtual controller's button pushed last frame, let go this one
  ImGuiIO& io = ImGui::GetIO();
  sTestKey = ImGuiKey_None; // (a controller's button: pressed for one frame, as pageKey sees it)
  if (!sVpadRelease.empty()) {
    portFlowsPadSet(1, sVpadRelease.c_str(), 0);
    sVpadRelease.clear();
  }
  if (sRelease >= 0) {
    io.AddKeyEvent(static_cast<ImGuiKey>(sRelease), false);
    io.AddKeyEvent(ImGuiMod_Ctrl, false);
    io.AddKeyEvent(ImGuiMod_Shift, false);
    sRelease = -1;
  }
  if (sMouseUp) {
    io.AddMouseButtonEvent(0, false);
    sMouseUp = false;
  }
  if (sDragLeft != 0.f) { // a drag under way: 16 pixels a frame, let go at its end
    const float step = std::clamp(sDragLeft, -16.f, 16.f);
    sDragPos.y += step;
    sDragLeft -= step;
    io.AddMousePosEvent(sDragPos.x, sDragPos.y);
    if (sDragLeft == 0.f) {
      sMouseUp = true;
    }
  }
  if (sPadButton >= 0) {
    SDL_Event e; // (pad_a's button let go)
    SDL_zero(e);
    e.type = SDL_EVENT_GAMEPAD_BUTTON_UP;
    e.gbutton.button = static_cast<Uint8>(sPadButton);
    e.gbutton.timestamp = SDL_GetTicksNS();
    SDL_PushEvent(&e);
    sPadButton = -1;
  }
  if (sAt == nullptr || *sAt == '\0' || time < static_cast<float>(std::atof(sAt))) {
    return;
  }
  const char* colon = std::strchr(sAt, ':');
  const char* end = colon != nullptr ? std::strchr(colon + 1, ',') : nullptr;
  const std::string what = colon == nullptr ? "" : end != nullptr ? std::string(colon + 1, end) : std::string(colon + 1);
  sAt = end != nullptr ? end + 1 : nullptr;
  struct Key {
    const char* name;
    ImGuiKey key;
    bool ctrl, shift;
  };
  static const Key kKeys[] = {
      {"pad_a", ImGuiKey_GamepadFaceDown, false, false},  {"pad_b", ImGuiKey_GamepadFaceRight, false, false},
      {"pad_x", ImGuiKey_GamepadFaceLeft, false, false},  {"pad_y", ImGuiKey_GamepadFaceUp, false, false},
      {"pad_lt", ImGuiKey_GamepadL2, false, false},       {"pad_rt", ImGuiKey_GamepadR2, false, false},
      {"pad_start", ImGuiKey_GamepadStart, false, false}, {"pad_up", ImGuiKey_GamepadDpadUp, false, false},
      {"pad_down", ImGuiKey_GamepadDpadDown, false, false}, {"pad_left", ImGuiKey_GamepadDpadLeft, false, false},
      {"pad_right", ImGuiKey_GamepadDpadRight, false, false}, {"f6", ImGuiKey_F6, false, false},
      {"shift_f6", ImGuiKey_F6, false, true},             {"tab", ImGuiKey_Tab, false, false},
      {"enter", ImGuiKey_Enter, false, false},            {"ctrl_l", ImGuiKey_L, true, false},
      {"ctrl_o", ImGuiKey_O, true, false},                {"pad_lb", ImGuiKey_GamepadL1, false, false},
      {"pad_rb", ImGuiKey_GamepadR1, false, false},       {"up", ImGuiKey_UpArrow, false, false},
      {"down", ImGuiKey_DownArrow, false, false},         {"left", ImGuiKey_LeftArrow, false, false},
      {"right", ImGuiKey_RightArrow, false, false},       {"escape", ImGuiKey_Escape, false, false},
      {"space", ImGuiKey_Space, false, false},            {"pagedown", ImGuiKey_PageDown, false, false},
      {"pageup", ImGuiKey_PageUp, false, false},
  };
  for (const Key& k : kKeys) {
    if (what == k.name) {
      if (k.ctrl) {
        io.AddKeyEvent(ImGuiMod_Ctrl, true);
      }
      if (k.shift) {
        io.AddKeyEvent(ImGuiMod_Shift, true);
      }
      // (no controller attached, as on a test machine: Dear ImGui's controller navigation is off, so the D-pad's moves
      // come as the arrows it moves the same as)
      ImGuiKey key = k.key;
      if ((io.BackendFlags & ImGuiBackendFlags_HasGamepad) == 0) {
        key = key == ImGuiKey_GamepadDpadUp      ? ImGuiKey_UpArrow
              : key == ImGuiKey_GamepadDpadDown  ? ImGuiKey_DownArrow
              : key == ImGuiKey_GamepadDpadLeft  ? ImGuiKey_LeftArrow
              : key == ImGuiKey_GamepadDpadRight ? ImGuiKey_RightArrow
                                                 : key;
      }
      io.AddKeyEvent(key, true);
      sRelease = key;
      if (what.rfind("pad_", 0) == 0) {
        sTestKey = k.key; // (the controllers' keys are fed from the pads each frame: menu_buttons.cpp)
      }
      if (what == "pad_a") {
        // a controller's confirm as the system sends it (its button down, then up a frame later): through
        // menu_buttons.cpp's portMenuUiEvent, it presses the focused item, as a player's A does
        sPadButton = portMenuRoleButton(PORT_MENU_CONFIRM, 0);
        SDL_Event e;
        SDL_zero(e);
        e.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN;
        e.gbutton.button = static_cast<Uint8>(sPadButton);
        e.gbutton.down = true;
        e.gbutton.timestamp = SDL_GetTicksNS();
        SDL_PushEvent(&e);
      }
      std::printf("[launcher] test input: %s\n", what.c_str());
      std::fflush(stdout);
      return;
    }
  }
  if (what == "scroll?") { // the co-op offer's panel: how far it is scrolled
    std::printf("[launcher] co-op offer scroll: %s (%.0f of %.0f)\n", sCoopScrollY > 1.f ? "scrolled" : "at top",
                sCoopScrollY, sCoopScrollMax);
    std::fflush(stdout);
    return;
  }
  if (what.rfind("rstick:", 0) == 0) { // rstick:N: the right stick held down (N frames; up when less than 0)
    sStickTest = std::atoi(what.c_str() + 7);
    std::printf("[launcher] test input: %s\n", what.c_str());
    std::fflush(stdout);
    return;
  }
  if (what.rfind("drag:", 0) == 0) { // drag:NAME:DY: a finger down on an item, moved DY pixels, then let go
    const size_t c2 = what.find(':', 5);
    const std::string name = what.substr(5, c2 == std::string::npos ? std::string::npos : c2 - 5);
    for (const auto& it : sTestItems) {
      if (it.first == name && c2 != std::string::npos) {
        const ImVec2 c = it.second.GetCenter();
        io.AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
        io.AddMousePosEvent(c.x, c.y);
        io.AddMouseButtonEvent(0, true);
        sDragPos = c;
        sDragLeft = static_cast<float>(std::atof(what.c_str() + c2 + 1));
        std::printf("[launcher] test input: %s\n", what.c_str());
        std::fflush(stdout);
        return;
      }
    }
    std::printf("[launcher] test input: %s: no such item\n", what.c_str());
    std::fflush(stdout);
    return;
  }
  if (what.rfind("wheel:", 0) == 0) { // wheel:N: N notches down (up when less than 0) at the middle of the window;
                                      // wheel:N@F: at F of its height (0.45: over a phone's setup steps)
    const float notches = static_cast<float>(std::atof(what.c_str() + 6));
    const size_t at = what.find('@');
    const float fy = at != std::string::npos ? static_cast<float>(std::atof(what.c_str() + at + 1)) : 0.6f;
    io.AddMousePosEvent(io.DisplaySize.x * 0.4f, io.DisplaySize.y * fy);
    io.AddMouseWheelEvent(0.f, -notches);
    std::printf("[launcher] test input: wheel %.0f\n", notches);
    std::fflush(stdout);
    return;
  }
  if (what.rfind("click:", 0) == 0 || what.rfind("tap:", 0) == 0) {
    const bool tap = what[0] == 't';
    const std::string name = what.substr(tap ? 4 : 6);
    for (const auto& it : sTestItems) {
      if (it.first == name) {
        const ImVec2 c = it.second.GetCenter();
        io.AddMouseSourceEvent(tap ? ImGuiMouseSource_TouchScreen : ImGuiMouseSource_Mouse);
        io.AddMousePosEvent(c.x, c.y);
        io.AddMouseButtonEvent(0, true);
        sMouseUp = true;
        std::printf("[launcher] test input: %s %s at %.0f,%.0f\n", tap ? "tap" : "click", name.c_str(), c.x, c.y);
        std::fflush(stdout);
        return;
      }
    }
    std::printf("[launcher] test input: %s: no such item\n", what.c_str());
    std::fflush(stdout);
    return;
  }
  if (what.rfind("vpad_", 0) == 0) {
    // a test's virtual controller (flows_devices.cpp; plugged in at the first, or by vpad_attach): its button
    // (flows' names: dup ddown dleft dright a b ...) pushed, let go the next frame, as a player's D-pad moves the
    // page's cursor through Dear ImGui's own controller navigation
    static bool sAttached = false;
    if (!sAttached) {
      sAttached = portFlowsPadAttach(1, "xbox") != 0;
    }
    const std::string button = what.substr(5);
    if (button != "attach" && sAttached && portFlowsPadSet(1, button.c_str(), 1) != 0) {
      sVpadRelease = button;
    }
    std::printf("[launcher] test input: %s%s\n", what.c_str(), sAttached ? "" : ": no virtual controller");
    std::fflush(stdout);
    return;
  }
  if (what.rfind("hover:", 0) == 0) {
    // the mouse moved over an item, not pressed (its hover: the glove, a card's paper lit)
    const std::string name = what.substr(6);
    for (const auto& it : sTestItems) {
      if (it.first == name) {
        const ImVec2 c = it.second.GetCenter();
        io.AddMouseSourceEvent(ImGuiMouseSource_Mouse);
        io.AddMousePosEvent(c.x, c.y);
        std::printf("[launcher] test input: hover %s at %.0f,%.0f\n", name.c_str(), c.x, c.y);
        std::fflush(stdout);
        return;
      }
    }
    std::printf("[launcher] test input: %s: no such item\n", what.c_str());
    std::fflush(stdout);
    return;
  }
  if (what.rfind("shot:", 0) == 0) {
    launcherShotNamed(what.c_str() + 5);
    return;
  }
  std::printf("[launcher] test input: %s: unknown\n", what.c_str());
  std::fflush(stdout);
}

} // namespace

// tests that drive the launcher ($TTYD_PADBIND_TEST): $TTYD_LAUNCHER_ADD's disc not added yet (adding it shows Play)
extern "C" int portLauncherTestAddPending(void) { return sTestAdd != nullptr; }

namespace {

// ---- The setup page: "Set up your adventure" (a new install's first start, General's Set up again, the Play tab's
// Setup line, Settings' Presets row), in place of the tabs. Three steps on one page:
// 1. Base (pick one), 2. Rules (pick one), 3. Packs (tick any; Tick all (Paper Cut) first), the quick picks over them
// (one press fills in all three), and Your setup beside them (under them on a narrow page): the base, the rules, the
// packs ticked and one plain sentence of what the Start menu will have, with Start and Skip: play Classic+ (Back,
// when the page was opened again: nothing changed). The steps scroll where they don't fit (a phone); Your setup and its
// buttons stay in sight.
//
// Every card is a button: a controller's stick or D-pad and the keyboard's arrows move between them, A or Enter picks,
// Y goes to the quick picks, Start (the controller's) starts; the mouse clicks and a finger taps (and drags the steps
// to scroll). B, Escape or Android's back: Skip on a first start, Back otherwise.
// Tests: $TTYD_PRESET_PICKER_CHOOSE="SECONDS:NAME" answers then (a quick pick's name, a setup as $TTYD_SETUP_USE
// takes it, "skip"; "base:N", "rules:N", "pack:N" and "quick:N" press that card instead, the page left up);
// $TTYD_SETUP_FOCUS=quick|start puts the focus there at the start (stills of the focus). Every card is a test item
// (quick0..4, base0..1, rules0..3, all, pack0..8; setup_start, setup_skip) for $TTYD_LAUNCHER_INPUT's click: and tap:.

namespace setuppage {

PortSetup sPick;          // the page's setup (each pick in place at once, 0.7.0: a quick pick whole, the rest by
                          // what differs: portSetupPick)
bool sQuickPicked = false; // this frame's pick was a quick pick (its whole setup in place)
bool sFilled = false;     // sPick read from the settings (on opening)
bool sFocus = true;       // the focus put on the chosen base (on opening)
bool sFocusQuick = false; // Y: the focus to the first quick pick
bool sFocusStart = false; // ($TTYD_SETUP_FOCUS=start)
int sCustom = 0;          // how many settings differ from the setup read on opening (0: it was one)
bool sCardHere = false;   // the last card was submitted (a window's first frames skip items: the last item is then
                          // the steps' own window, and focusing it left the keyboard nowhere, every card seen focused)

constexpr ImU32 kCardInk = IM_COL32(59, 36, 22, 255);
constexpr ImU32 kCardSoft = IM_COL32(110, 84, 62, 255);
constexpr ImU32 kCardGrey = IM_COL32(150, 136, 120, 255);
constexpr ImU32 kCardLine = IM_COL32(86, 40, 30, 255);

enum class Mark { None, Radio, Check };

// One card: its name (heading font, nameSize) and its line under it (body font, lineSize, wrapped), a radio or a box
// at its left; on: chosen (warm gold, a thicker line); can: not grey. Returns true when pressed (can or not: the
// caller says why not).
bool card(const char* id, const char* name, const char* line, ImVec2 size, bool on, bool can, Mark mark, float scale,
          float nameSize, float lineSize) {
  ImGui::PushID(id);
  const ImGuiID self = ImGui::GetID("##card");
  const bool pressed = ImGui::InvisibleButton("##card", size, ImGuiButtonFlags_EnableNav);
  sCardHere = ImGui::GetItemID() == self;
  const bool lit = sCardHere && (ImGui::IsItemHovered() || ImGui::IsItemFocused());
  ImGui::PopID();
  if (!sCardHere) {
    return false;
  }
  testItem(id); // (tests: click:<id>, tap:<id>)
  if (ImGui::IsItemFocused()) {
    static std::string sSaid;
    if (sSaid != id) { // (tests: where the focus is)
      sSaid = id;
      std::printf("[setup] focus: %s\n", id);
      std::fflush(stdout);
    }
  }
  const ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
  if (lit) {
    launcherPoint(a, b);
  }
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const float r = 10.f * scale, w = (on ? 3.2f : 2.f) * scale;
  dl->AddRectFilled(ImVec2(a.x + 2.f * scale, a.y + 4.f * scale), ImVec2(b.x + 2.f * scale, b.y + 4.f * scale),
                    IM_COL32(20, 10, 30, on ? 80 : 45), r);
  dl->AddRectFilled(ImVec2(a.x - w, a.y - w), ImVec2(b.x + w, b.y + w), can ? kCardLine : kCardGrey, r + w);
  const ImU32 fill = !can ? IM_COL32(226, 218, 204, 255)
                     : on ? (lit ? IM_COL32(255, 206, 112, 255) : IM_COL32(255, 214, 128, 255))
                     : lit ? IM_COL32(254, 236, 186, 255)
                           : IM_COL32(250, 242, 222, 255);
  dl->AddRectFilled(a, b, fill, r);
  dl->AddLine(ImVec2(a.x + r, a.y + 2.5f * scale), ImVec2(b.x - r, a.y + 2.5f * scale), IM_COL32(255, 255, 255, 150),
              1.5f * scale);
  const float pad = 10.f * scale;
  float x = a.x + pad;
  if (mark != Mark::None) {
    const float m = std::min(nameSize * 0.95f, 22.f * scale);
    const ImVec2 c(x + m * 0.5f, a.y + pad + nameSize * 0.55f);
    if (mark == Mark::Radio) {
      dl->AddCircleFilled(c, m * 0.5f, can ? kCardLine : kCardGrey);
      dl->AddCircleFilled(c, m * 0.5f - 2.f * scale, IM_COL32(255, 251, 239, 255));
      if (on) {
        dl->AddCircleFilled(c, m * 0.25f, kCardLine);
      }
    } else {
      const ImVec2 bmin(c.x - m * 0.5f, c.y - m * 0.5f), bmax(c.x + m * 0.5f, c.y + m * 0.5f);
      dl->AddRectFilled(bmin, bmax, can ? kCardLine : kCardGrey, 4.f * scale);
      dl->AddRectFilled(ImVec2(bmin.x + 2.f * scale, bmin.y + 2.f * scale), ImVec2(bmax.x - 2.f * scale, bmax.y - 2.f * scale),
                        on ? kCardLine : IM_COL32(255, 251, 239, 255), 3.f * scale);
      if (on) { // (a tick)
        const ImVec2 pts[3] = {ImVec2(bmin.x + m * 0.24f, c.y + m * 0.02f), ImVec2(c.x - m * 0.06f, bmax.y - m * 0.26f),
                               ImVec2(bmax.x - m * 0.2f, bmin.y + m * 0.26f)};
        dl->AddPolyline(pts, 3, IM_COL32(255, 247, 228, 255), ImDrawFlags_None, std::max(1.5f, 2.6f * scale));
      }
    }
    x += m + 8.f * scale;
  }
  ImFont* head = gLauncherFonts.heading;
  ImFont* body = gLauncherFonts.body;
  const float textW = b.x - pad - x;
  dl->PushClipRect(a, b, true);
  dl->AddText(head, nameSize, ImVec2(x, a.y + pad), can ? kCardInk : kCardGrey, name, nullptr, textW);
  if (line != nullptr && line[0] != '\0') {
    const float nameH = head->CalcTextSizeA(nameSize, FLT_MAX, textW, name).y;
    dl->AddText(body, lineSize, ImVec2(x, a.y + pad + nameH + 2.f * scale), can ? kCardSoft : kCardGrey, line, nullptr,
                textW);
  }
  dl->PopClipRect();
  return pressed;
}

// a card's height for its text at width w
float cardH(const char* name, const char* line, float w, bool mark, float scale, float nameSize, float lineSize) {
  const float pad = 10.f * scale;
  const float textW = w - pad * 2.f - (mark ? std::min(nameSize * 0.95f, 22.f * scale) + 8.f * scale : 0.f);
  float h = gLauncherFonts.heading->CalcTextSizeA(nameSize, FLT_MAX, textW, name).y;
  if (line != nullptr && line[0] != '\0') {
    h += 2.f * scale + gLauncherFonts.body->CalcTextSizeA(lineSize, FLT_MAX, textW, line).y;
  }
  return h + pad * 2.f;
}

// a step's heading: its name, and "pick one" / "tick any" after it in the soft ink
void stepHeading(const char* name, const char* how, float scale) {
  ImFont* head = gLauncherFonts.heading;
  const float hs = head->FontSize * ImGui::GetIO().FontGlobalScale * 0.82f;
  const ImVec2 at = ImGui::GetCursorScreenPos();
  ImDrawList* dl = ImGui::GetWindowDrawList();
  dl->AddText(head, hs, at, kCardInk, name);
  const float w = head->CalcTextSizeA(hs, FLT_MAX, 0.f, name).x;
  const float bs = ImGui::GetFontSize() * 0.85f;
  dl->AddText(gLauncherFonts.body, bs, ImVec2(at.x + w + 10.f * scale, at.y + (hs - bs) * 0.6f), kCardSoft, how);
  ImGui::Dummy(ImVec2(w, hs + 6.f * scale));
}

// cards of one step in rows of cols across width w, each row as tall as its tallest
template <typename Draw>
void grid(int n, int cols, float w, float gap, float scale, const std::function<float(int, float)>& height, Draw draw) {
  const float cw = (w - gap * float(cols - 1)) / float(cols);
  const ImVec2 origin = ImGui::GetCursorScreenPos();
  float y = origin.y;
  for (int row = 0; row * cols < n; row++) {
    float h = 0.f;
    for (int c = 0; c < cols && row * cols + c < n; c++) {
      h = std::max(h, height(row * cols + c, cw));
    }
    for (int c = 0; c < cols && row * cols + c < n; c++) {
      ImGui::SetCursorScreenPos(ImVec2(origin.x + c * (cw + gap), y));
      draw(row * cols + c, ImVec2(cw, h));
    }
    y += h + gap;
  }
  ImGui::SetCursorScreenPos(ImVec2(origin.x, y - gap + 4.f * scale));
  ImGui::Dummy(ImVec2(w, 2.f * scale));
  (void)scale;
}

// the steps (and the quick picks over them), w wide; true when a quick pick or a card changed sPick
void steps(float w, float scale, bool narrow) {
  const float bodySize = ImGui::GetFontSize();
  const float nameSize = gLauncherFonts.heading->FontSize * ImGui::GetIO().FontGlobalScale * (narrow ? 0.72f : 0.8f);
  const float lineSize = bodySize * 0.84f;
  const float gap = (narrow ? 8.f : 12.f) * scale;
  const unsigned here = [] {
    unsigned m = 0;
    for (int p = 0; p < PORT_SETUP_PACKS; p++) {
      m |= portSetupPackAvailable(p) ? 1u << p : 0u;
    }
    return m;
  }();
  // the quick picks: small cards in a row (two rows where they don't fit)
  {
    stepHeading(portTr("Quick picks"), portTr("one press fills in all three"), scale);
    const int now = portSetupQuickOf(&sPick);
    const float pillH = nameSize * 1.25f + 14.f * scale;
    float widest = 0.f;
    for (int q = 0; q < PORT_SETUP_QUICK; q++) {
      widest = std::max(widest, gLauncherFonts.heading->CalcTextSizeA(nameSize * 0.9f, FLT_MAX, 0.f,
                                                                       portTr(portSetupQuickName(q))).x);
    }
    int cols = PORT_SETUP_QUICK;
    while (cols > 1 && (w - gap * float(cols - 1)) / float(cols) < widest + 24.f * scale) {
      cols--;
    }
    grid(PORT_SETUP_QUICK, cols, w, gap, scale, [&](int, float) { return pillH; }, [&](int q, ImVec2 size) {
      char id[16];
      std::snprintf(id, sizeof(id), "quick%d", q);
      if (card(id, portTr(portSetupQuickName(q)), nullptr, size, now == q, true, Mark::None, scale, nameSize * 0.9f,
               lineSize)) {
        sPick = portSetupQuick(q);
        sQuickPicked = true;
        launcherSound(LauncherSound::Select);
        std::printf("[setup] page: quick pick %s\n", portSetupQuickName(q));
        std::fflush(stdout);
      }
      if (q == 0 && sFocusQuick && sCardHere) {
        ImGui::FocusItem();
        sFocusQuick = false;
      }
    });
  }
  ImGui::Dummy(ImVec2(0, 2.f * scale));
  // 1. Base
  stepHeading(portTr("1. Base"), portTr("pick one"), scale);
  grid(PORT_SETUP_BASES, 2, w, gap, scale,
       [&](int b, float cw) {
         return cardH(portTr(portSetupBaseName(b)), portTr(portSetupBaseLine(b)), cw, true, scale, nameSize, lineSize);
       },
       [&](int b, ImVec2 size) {
         char id[16];
         std::snprintf(id, sizeof(id), "base%d", b);
         std::string name = portTr(portSetupBaseName(b));
         if (b == PORT_SETUP_CLASSIC_PLUS) {
           name += std::string("  (") + portTr("Default") + ")";
         }
         if (card(id, name.c_str(), portTr(portSetupBaseLine(b)), size, sPick.base == b, true, Mark::Radio, scale,
                  nameSize, lineSize)) {
           sPick.base = b;
           launcherSound(LauncherSound::Select);
         }
         if (sFocus && sCardHere && b == sPick.base) {
           // the base in place, for the keyboard and a controller; without FocusItem's scroll, which would hide the quick
           // picks over it on a phone held upright
           ImGui::SetFocusID(ImGui::GetItemID(), ImGui::GetCurrentWindow());
           sFocus = false;
         }
       });
  ImGui::Dummy(ImVec2(0, 2.f * scale));
  // 2. Rules
  stepHeading(portTr("2. Rules"), portTr("pick one"), scale);
  grid(PORT_SETUP_RULES, w >= 640.f * scale ? 4 : 2, w, gap, scale,
       [&](int r, float cw) {
         return cardH(portTr(portSetupRulesName(r)), portTr(portSetupRulesLine(r)), cw, true, scale, nameSize, lineSize);
       },
       [&](int r, ImVec2 size) {
         char id[16];
         std::snprintf(id, sizeof(id), "rules%d", r);
         if (card(id, portTr(portSetupRulesName(r)), portTr(portSetupRulesLine(r)), size, sPick.rules == r, true,
                  Mark::Radio, scale, nameSize, lineSize)) {
           sPick.rules = r;
           launcherSound(LauncherSound::Select);
         }
       });
  ImGui::Dummy(ImVec2(0, 2.f * scale));
  // 3. Packs: Tick all first, then a card each
  stepHeading(portTr("3. Packs"), portTr("tick any"), scale);
  {
    const unsigned all = portSetupTickAll();
    const bool every = all != 0 && (sPick.packs & all) == all;
    const char* name = portTr("Tick all (Paper Cut)");
    const char* line = portTr("Every pack of things to play. Accessible and the Speedrun timer are yours to tick.");
    const ImVec2 size(w, cardH(name, line, w, true, scale, nameSize, lineSize));
    if (card("all", name, line, size, every, all != 0, Mark::Check, scale, nameSize, lineSize) && all != 0) {
      sPick.packs = every ? (sPick.packs & ~all) : (sPick.packs | all);
      launcherSound(LauncherSound::Select);
      std::printf("[setup] page: tick all %s\n", every ? "off" : "on");
      std::fflush(stdout);
    }
    ImGui::Dummy(ImVec2(0, gap - ImGui::GetStyle().ItemSpacing.y));
  }
  const int packCols = w >= 700.f * scale ? 3 : w >= 380.f * scale ? 2 : 1;
  grid(PORT_SETUP_PACKS, packCols, w, gap, scale,
       [&](int slot, float cw) {
         const int p = portSetupPackAt(slot);
         return cardH(portTr(portSetupPackName(p)), portTr(portSetupPackLine(p)), cw, true, scale, nameSize * 0.9f,
                      lineSize * 0.95f);
       },
       [&](int slot, ImVec2 size) {
         const int p = portSetupPackAt(slot);
         char id[16];
         std::snprintf(id, sizeof(id), "pack%d", p);
         const bool can = (here & (1u << p)) != 0;
         if (card(id, portTr(portSetupPackName(p)), portTr(portSetupPackLine(p)), size, can && (sPick.packs & (1u << p)) != 0,
                  can, Mark::Check, scale, nameSize * 0.9f, lineSize * 0.95f)) {
           if (can) {
             sPick.packs ^= 1u << p;
             launcherSound(LauncherSound::Select);
             std::printf("[setup] page: %s %s\n", portSetupPackName(p), (sPick.packs & (1u << p)) != 0 ? "on" : "off");
           } else {
             launcherSound(LauncherSound::Back);
             std::printf("[setup] page: %s: %s\n", portSetupPackName(p), portSetupPackLine(p));
           }
           std::fflush(stdout);
         }
       });
}

// Your setup: the base, the rules, the packs and the sentence (w wide, from the cursor); its height
void summary(float w, float scale, bool compact) {
  ImDrawList* dl = ImGui::GetWindowDrawList();
  ImFont* head = gLauncherFonts.heading;
  ImFont* body = gLauncherFonts.body;
  const float bs = ImGui::GetFontSize();
  const float hs = head->FontSize * ImGui::GetIO().FontGlobalScale * 0.82f;
  ImVec2 at = ImGui::GetCursorScreenPos();
  const float x0 = at.x;
  if (!compact) {
    dl->AddText(head, hs, at, kCardInk, portTr("Your setup"));
    at.y += hs * 1.25f;
  }
  // Base and Rules (one line each; compact: one line for both)
  auto pair = [&](const char* label, const char* value) {
    dl->AddText(body, bs, at, kCardSoft, label);
    const float lw = body->CalcTextSizeA(bs, FLT_MAX, 0.f, label).x + 8.f * scale;
    dl->AddText(head, bs * 1.05f, ImVec2(at.x + lw, at.y - bs * 0.05f), kCardInk, value);
    return lw + head->CalcTextSizeA(bs * 1.05f, FLT_MAX, 0.f, value).x;
  };
  const float baseW = pair(portTr("Base"), portTr(portSetupBaseName(sPick.base)));
  if (compact) {
    at.x += baseW + 18.f * scale;
  } else {
    at.y += bs * 1.35f;
  }
  pair(portTr("Rules"), portTr(portSetupRulesName(sPick.rules)));
  at.x = x0;
  at.y += bs * 1.45f;
  // the packs ticked, as small chips (none: one line)
  if (!compact) {
    dl->AddText(body, bs * 0.9f, at, kCardSoft, portTr("Packs"));
    at.y += bs * 1.25f;
  }
  float cx = at.x;
  int shown = 0;
  const float chip = bs * 0.86f, chipH = chip * 1.5f;
  for (int slot = 0; slot < PORT_SETUP_PACKS; slot++) {
    const int p = portSetupPackAt(slot);
    if (!portSetupPackAvailable(p) || (sPick.packs & (1u << p)) == 0) {
      continue;
    }
    const char* name = portTr(portSetupPackName(p));
    const float cw = body->CalcTextSizeA(chip, FLT_MAX, 0.f, name).x + 16.f * scale;
    if (cx + cw > x0 + w && cx > x0) {
      cx = x0;
      at.y += chipH + 5.f * scale;
    }
    dl->AddRectFilled(ImVec2(cx, at.y), ImVec2(cx + cw, at.y + chipH), IM_COL32(240, 214, 160, 255), chipH * 0.5f);
    dl->AddRect(ImVec2(cx, at.y), ImVec2(cx + cw, at.y + chipH), kCardLine, chipH * 0.5f, 0, 1.2f * scale);
    dl->AddText(body, chip, ImVec2(cx + 8.f * scale, at.y + (chipH - chip) * 0.5f), kCardInk, name);
    cx += cw + 6.f * scale;
    shown++;
  }
  if (shown == 0) {
    dl->AddText(body, bs * 0.9f, at, kCardSoft, portTr("None: the game as it was."));
    at.y += bs * 1.3f;
  } else {
    at.y += chipH + 8.f * scale;
  }
  // the sentence (and Custom: what was there on opening isn't a setup)
  std::string sentence = portTr(portSetupTabsLine(&sPick));
  if (sCustom > 0) {
    char custom[160];
    std::snprintf(custom, sizeof(custom), portTr("Your settings now are Custom (%d differ from this)."), sCustom);
    sentence = std::string(custom) + " " + sentence;
  }
  const float ls = bs * 0.88f;
  dl->AddText(body, ls, at, IM_COL32(86, 66, 52, 255), sentence.c_str(), nullptr, w);
  at.y += body->CalcTextSizeA(ls, FLT_MAX, w, sentence.c_str()).y + 6.f * scale;
  ImGui::SetCursorScreenPos(ImVec2(x0, ImGui::GetCursorScreenPos().y));
  ImGui::Dummy(ImVec2(w, at.y - ImGui::GetCursorScreenPos().y));
}

} // namespace setuppage

// The setup page itself (headingDone: its heading drawn already, beside the wordmark: a short stage)
void drawPresetPicker(Launcher& l, float time, float scale, bool headingDone) {
  using namespace setuppage;
  const bool again = !portPresetPickerDue() && !portFirstRunAgain(); // (opened again: Back, not Skip)
  if (!sFilled) {
    sCustom = portSetupNow(&sPick);
    if (!again) { // (a first start: the default chosen, Classic+)
      sPick = portSetupDefault();
      sCustom = 0;
    }
    sFilled = true;
    sFocus = true;
    portSetupMark(PORT_SETUP_PAGE_LAUNCHER); // (Undo: the settings as the page opened)
    static const char* sFocusAt = SDL_getenv("TTYD_SETUP_FOCUS");
    if (sFocusAt != nullptr) {
      sFocusQuick = std::strcmp(sFocusAt, "quick") == 0;
      sFocusStart = std::strcmp(sFocusAt, "start") == 0;
      if (sFocusQuick || sFocusStart) {
        sFocus = false;
      }
    }
    char text[160];
    portSetupSummary(&sPick, text, sizeof(text), 0);
    std::printf("[setup] page shown (%s): %s%s\n", again ? "again" : "first start", sCustom > 0 ? "Custom, nearest " : "",
                text);
    std::fflush(stdout);
  }
  if (again) {
    PortSetup nearest{};
    sCustom = portSetupNow(&nearest); // (what is in place now: each pick applies at once)
  }
  const PortSetup before = sPick; // (a pick this frame: in place below, from this)
  sQuickPicked = false;
  beginCard("preset_picker", ImVec2(0, 0), scale, 14.f);
  ImFont* body = gLauncherFonts.body;
  const float bodySize = body->FontSize * ImGui::GetIO().FontGlobalScale;
  const char* intro = portTr("Pick a base, rules and any packs. You can change all of this later in Settings.");
  if (!headingDone) {
    launcherHeading(portTr("Set up your adventure"), scale);
    note(intro);
  }
  const ImVec2 avail = ImGui::GetContentRegionAvail();
  const float gap = 14.f * scale;
  const bool shortPage = avail.y < bodySize * 18.f; // (a phone held sideways)
  // (4:3 too, and a phone held sideways: the steps beside Your setup, its buttons always in sight)
  const bool wide = avail.x >= 700.f * scale || (shortPage && avail.x >= 520.f * scale);
  // the buttons' labels
  // (opened again: each pick is in place already, so Done just closes; Undo puts back the settings as the page opened)
  const char* startLabel = again ? portTrLabel("Done##setup_start") : portTrLabel("Start##setup_start");
  const char* skipLabel = again ? portTrLabel("Back##setup_back") : portTrLabel("Skip: play Classic+##setup_skip");
  const char* undoLabel = portTrLabel("Undo##setup_undo");
  const bool canUndo = portSetupChanged(PORT_SETUP_PAGE_LAUNCHER) > 0;
  bool start = false, skip = false, undo = false;
  if (wide) {
    // the steps at the left (they scroll), Your setup at the right with its buttons at its foot
    const float sideW = std::clamp(avail.x * 0.27f, std::min(250.f * scale, avail.x * 0.36f), 340.f * scale);
    const float mainW = avail.x - sideW - gap;
    ImGui::BeginChild("setup_steps", ImVec2(mainW, avail.y), ImGuiChildFlags_NavFlattened,
                      ImGuiWindowFlags_NoBackground);
    steps(ImGui::GetContentRegionAvail().x - 6.f * scale, scale, false);
    ImGui::EndChild();
    ImGui::SameLine(0.f, gap);
    const ImVec2 sideAt = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(sideAt, ImVec2(sideAt.x + sideW, sideAt.y + avail.y), IM_COL32(244, 230, 200, 255), 14.f * scale);
    dl->AddRect(sideAt, ImVec2(sideAt.x + sideW, sideAt.y + avail.y), kCardLine, 14.f * scale, 0, 2.f * scale);
    ImGui::BeginChild("setup_side", ImVec2(sideW, avail.y), ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AlwaysUseWindowPadding,
                      ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar);
    const float innerW = ImGui::GetContentRegionAvail().x;
    // the buttons at the foot, always in sight; Your setup over them (it scrolls where it is taller than its room)
    const float buttonH = ImGui::GetFrameHeight() * 1.35f;
    // Undo and Skip (Back) side by side under Start where both labels fit; else one over the other (Skip: play
    // Classic+ is long, and longer in other languages)
    const float spacing = ImGui::GetStyle().ItemSpacing.x;
    const float undoText = ImGui::CalcTextSize(undoLabel, ImGui::FindRenderedTextEnd(undoLabel)).x;
    const float skipText = ImGui::CalcTextSize(skipLabel, ImGui::FindRenderedTextEnd(skipLabel)).x;
    const float room = innerW - spacing - undoText - skipText - 88.f * scale; // (each button's padding: 22 a side)
    const bool besideSkip = room >= 0.f;
    const float buttonsH = buttonH * (besideSkip ? 1.8f : 2.6f) +
                           ImGui::GetStyle().ItemSpacing.y * (besideSkip ? 2.f : 3.f) + 6.f * scale;
    const float footY = ImGui::GetWindowPos().y + ImGui::GetWindowHeight() - ImGui::GetStyle().WindowPadding.y - buttonsH;
    ImGui::BeginChild("setup_summary", ImVec2(innerW, std::max(40.f * scale, footY - ImGui::GetCursorScreenPos().y)),
                      ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground);
    summary(ImGui::GetContentRegionAvail().x, scale, false);
    ImGui::EndChild();
    ImGui::SetCursorScreenPos(ImVec2(ImGui::GetCursorScreenPos().x, footY + 4.f * scale));
    ImGui::PushFont(gLauncherFonts.heading);
    start = launcherButton(startLabel, ImVec2(innerW, buttonH), scale, LauncherButton::Primary);
    ImGui::PopFont();
    if (sFocusStart) {
      ImGui::FocusItem();
      sFocusStart = false;
    }
    testItem("setup_start");
    const float undoW = besideSkip ? undoText + 44.f * scale + room * 0.5f : innerW;
    if (besideSkip) {
      ImGui::BeginDisabled(!canUndo);
      undo = launcherButton(undoLabel, ImVec2(undoW, buttonH * 0.8f), scale);
      ImGui::EndDisabled();
      testItem("setup_undo");
      ImGui::SameLine();
      skip = launcherButton(skipLabel, ImVec2(innerW - undoW - spacing, buttonH * 0.8f), scale);
      testItem("setup_skip");
    } else {
      skip = launcherButton(skipLabel, ImVec2(innerW, buttonH * 0.8f), scale);
      testItem("setup_skip");
      ImGui::BeginDisabled(!canUndo);
      undo = launcherButton(undoLabel, ImVec2(innerW, buttonH * 0.8f), scale);
      ImGui::EndDisabled();
      testItem("setup_undo");
    }
    ImGui::EndChild();
  } else {
    // a narrow page (a phone held upright) or a short one: the steps scroll; Your setup (one line on a short page) and
    // the buttons under them, always in sight
    const float buttonH = ImGui::GetFrameHeight() * (shortPage ? 1.1f : 1.3f);
    const float rowW = avail.x - 6.f * scale; // (the buttons' ragged edges inside the page)
    const float skipW = ImGui::CalcTextSize(skipLabel, ImGui::FindRenderedTextEnd(skipLabel)).x + 52.f * scale;
    const float undoW = ImGui::CalcTextSize(undoLabel, ImGui::FindRenderedTextEnd(undoLabel)).x + 44.f * scale;
    // Start, Undo and Skip (Back) in one row where they fit; else Undo in a row of its own under Start and Skip (a
    // phone held upright: Skip: play Classic+ was cut off)
    const bool oneRow = rowW - skipW - undoW - gap * 2.f >= rowW * 0.3f;
    const float undoRowH = oneRow ? 0.f : buttonH * 0.8f + ImGui::GetStyle().ItemSpacing.y;
    const float summaryH = shortPage ? bodySize * 3.6f : bodySize * 7.5f;
    const float stepsH = std::max(bodySize * 6.f, avail.y - summaryH - buttonH - undoRowH - gap * 2.f);
    ImGui::BeginChild("setup_steps", ImVec2(avail.x, stepsH), ImGuiChildFlags_NavFlattened,
                      ImGuiWindowFlags_NoBackground);
    steps(ImGui::GetContentRegionAvail().x - 6.f * scale, scale, true);
    ImGui::EndChild();
    pageRule(ImGui::GetWindowDrawList(), ImVec2(ImGui::GetCursorScreenPos().x, ImGui::GetCursorScreenPos().y + 2.f * scale),
             ImVec2(ImGui::GetCursorScreenPos().x + avail.x, ImGui::GetCursorScreenPos().y + 2.f * scale), scale);
    ImGui::Dummy(ImVec2(0, 4.f * scale));
    ImGui::BeginChild("setup_side", ImVec2(avail.x, ImGui::GetContentRegionAvail().y), ImGuiChildFlags_NavFlattened,
                      ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar);
    summary(avail.x, scale, true);
    const float startW = oneRow ? std::max(rowW - skipW - undoW - gap * 2.f, rowW * 0.3f)
                                : std::max(rowW - skipW - gap, rowW * 0.4f);
    const float footY = ImGui::GetWindowPos().y + ImGui::GetWindowHeight() - buttonH - undoRowH - 2.f * scale;
    if (ImGui::GetCursorScreenPos().y < footY) {
      ImGui::SetCursorScreenPos(ImVec2(ImGui::GetCursorScreenPos().x, footY));
    }
    ImGui::PushFont(gLauncherFonts.heading);
    start = launcherButton(startLabel, ImVec2(startW, buttonH), scale, LauncherButton::Primary);
    ImGui::PopFont();
    if (sFocusStart) {
      ImGui::FocusItem();
      sFocusStart = false;
    }
    testItem("setup_start");
    if (oneRow) {
      ImGui::SameLine(0.f, gap);
      ImGui::BeginDisabled(!canUndo);
      undo = launcherButton(undoLabel, ImVec2(undoW, buttonH), scale);
      ImGui::EndDisabled();
      testItem("setup_undo");
      ImGui::SameLine(0.f, gap);
      skip = launcherButton(skipLabel, ImVec2(std::max(rowW - startW - undoW - gap * 2.f, 40.f * scale), buttonH), scale);
      testItem("setup_skip");
    } else {
      ImGui::SameLine(0.f, gap);
      skip = launcherButton(skipLabel, ImVec2(rowW - startW - gap, buttonH), scale);
      testItem("setup_skip");
      ImGui::BeginDisabled(!canUndo);
      undo = launcherButton(undoLabel, ImVec2(rowW, buttonH * 0.8f), scale);
      ImGui::EndDisabled();
      testItem("setup_undo");
    }
    ImGui::EndChild();
  }
  // a controller's Y: the quick picks; its Start: Start
  if (pageKey(ImGuiKey_GamepadFaceUp)) {
    sFocusQuick = true;
    launcherSound(LauncherSound::Move);
  }
  start = start || pageKey(ImGuiKey_GamepadStart);
  // the way back (B, Escape, Android's back): Skip on a first start, Back when opened again
  if (!start && !skip && takeBack()) {
    skip = true;
    launcherSound(LauncherSound::Back);
  }
  // tests: an answer, or a card pressed, at a time
  static const char* sTest = SDL_getenv("TTYD_PRESET_PICKER_CHOOSE");
  if (sTest != nullptr) {
    const char* colon = std::strchr(sTest, ':');
    if (colon != nullptr && time >= static_cast<float>(std::atof(sTest))) {
      const char* what = colon + 1;
      PortSetup s{};
      int n = 0;
      if (std::strcmp(what, "skip") == 0 || std::strcmp(what, "later") == 0) {
        skip = true;
      } else if (std::sscanf(what, "base:%d", &n) == 1) {
        sPick.base = n;
      } else if (std::sscanf(what, "rules:%d", &n) == 1) {
        sPick.rules = n;
      } else if (std::sscanf(what, "pack:%d", &n) == 1) {
        sPick.packs ^= portSetupPackAvailable(n) ? 1u << n : 0u;
      } else if (std::sscanf(what, "quick:%d", &n) == 1) {
        sPick = portSetupQuick(n);
        sQuickPicked = true;
      } else if (std::strcmp(what, "undo") == 0) {
        undo = true;
      } else if (portSetupFromName(what, &s)) {
        sPick = s;
        start = true;
      } else {
        std::printf("[setup] $TTYD_PRESET_PICKER_CHOOSE: no such setup: %s\n", what);
      }
      sTest = nullptr;
    }
  }
  ImGui::EndChild();
  // a pick: in place at once (a quick pick its whole setup; the rest only what differs from the page's setup before)
  // (a first start's Start puts it in place below; a test's named setup, with Start, whole)
  if (!(start && !again) &&
      (sQuickPicked || before.base != sPick.base || before.rules != sPick.rules || before.packs != sPick.packs)) {
    const char* why = sQuickPicked || start ? portSetupUse(&sPick) : portSetupPick(&before, &sPick);
    if (why != nullptr) {
      std::printf("[setup] page: not in place: %s\n", why);
      std::fflush(stdout);
    }
  }
  if (undo && canUndo && !start && !skip) {
    portSetupUndo(PORT_SETUP_PAGE_LAUNCHER);
    if (again) {
      (void)portSetupNow(&sPick);
    } else {
      sPick = portSetupDefault(); // (a first start's page opened on it)
    }
    launcherSound(LauncherSound::Back);
    std::printf("[setup] page: Undo\n");
    std::fflush(stdout);
  }
  if (start || skip) {
    const PortSetup chosen = skip && !again ? portSetupDefault() : sPick;
    char text[160];
    portSetupSummary(&chosen, text, sizeof(text), 0);
    if (again) {
      // (each pick is in place already: Done and Back both keep it)
      std::printf("[setup] page %s: %s (%d settings changed here)\n", start ? "done" : "closed", text,
                  portSetupChanged(PORT_SETUP_PAGE_LAUNCHER));
    } else {
      const char* why = portSetupUse(&chosen);
      const int quick = portSetupQuickOf(&chosen);
      std::printf("[presets] first run: %s\n", skip ? "skip" : quick >= 0 ? portSetupQuickName(quick) : text);
      std::printf("[setup] page %s: %s%s%s\n", skip ? "skipped" : "started", text, why != nullptr ? ": " : "",
                  why != nullptr ? why : "");
    }
    std::fflush(stdout);
    if (!again) {
      portPresetPickerDone();
      portFirstRunAgainDone(); // (General's Set up again: answered)
    }
    portSetupPageClosed();
    sFilled = false;
    l.focusList = true;
  }
}

// The Play tab's Setup line (in the language row): the setup in place, or Custom, and Change (its page)
void drawSetupLine(float scale) {
  PortSetup now{};
  const int differ = portSetupNow(&now);
  char text[200];
  if (differ == 0) {
    portSetupSummary(&now, text, sizeof(text), 1);
  } else {
    std::snprintf(text, sizeof(text), "%s", portTr("Custom"));
  }
  ImGui::BeginGroup();
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted(portTr("Setup:"));
  ImGui::SameLine(0.f, 6.f * scale);
  ImGui::AlignTextToFramePadding();
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertU32ToFloat4(setuppage::kCardInk));
  ImGui::TextUnformatted(text);
  ImGui::PopStyleColor();
  ImGui::SameLine(0.f, 10.f * scale);
  if (launcherOpenButton(portTrLabel("Change...##setup_change"), ImVec2(0, 0), scale)) {
    portSetupPageRequest();
  }
  testItem("setup_change");
  ImGui::EndGroup();
}

// the Setup line's width (to place it in the language row)
float setupLineWidth(float scale) {
  PortSetup now{};
  const int differ = portSetupNow(&now);
  char text[200];
  if (differ == 0) {
    portSetupSummary(&now, text, sizeof(text), 1);
  } else {
    std::snprintf(text, sizeof(text), "%s", portTr("Custom"));
  }
  const char* change = portTrLabel("Change...##setup_change");
  return ImGui::CalcTextSize(portTr("Setup:")).x + 6.f * scale + ImGui::CalcTextSize(text).x + 10.f * scale +
         ImGui::CalcTextSize(change, ImGui::FindRenderedTextEnd(change)).x + 52.f * scale;
}

void draw(Launcher& l, float time) {
  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
  portMenuUiFrame(); // every controller, each with its own confirm and back (menu_buttons.cpp)
  portBindingsLauncherFrame(); // (tests: $TTYD_PADBIND_TEST)
  portHdLauncherFrame();       // HD textures being prepared (features/hd_textures.cpp)
  launcherClipCheckFrame(time); // (tests: $TTYD_LAUNCHER_CLIPCHECK)
  sBackTaken = false; // (this frame's way back: takeBack)
  // touch sizes (a phone, a tablet); the footlights on a phone held sideways a little smaller, so the stage's three
  // parts and the bar share its height (their targets still a finger's size)
  const bool sideways = io.DisplaySize.x > io.DisplaySize.y * 1.6f; // (by its shape alone: points or pixels alike)
  // one scale for every tab (never by the tab: the wordmark, the tabs and the page's paper stay put as the tabs turn)
  float scale = launcherUiScale(!touchScreen() ? 1.f : sideways ? 1.3f : 1.6f);
  // a phone held sideways: the desktop's pages with their own styles, scaled down until the Play page fits the short
  // stage under the tabs (kSidewaysUnits of the scale in the screen's height); Settings, Mods and About the same
  constexpr float kSidewaysUnits = 600.f;
  if (touchScreen() && sideways) {
    scale = std::min(scale, io.DisplaySize.y / kSidewaysUnits);
  }
  sSidewaysPhone = touchScreen() && sideways && l.tab == kTabPlay; // (the Play page's middle centred)
  launcherStyleInit(scale); // this frame's, at the window's size
  ImVec2 stageMin, stageMax;
  launcherPopupStage(time, scale);                     // the pop-up launcher: skipped by any press
  launcherBackdrop(time, scale, &stageMin, &stageMax, true); // its layers popping up in turn
  testAdd(l, time);
  testInput(time);
  takeDropped(l); // games dropped on the window, a folder picked with Add a game (portYourGamesAdd)
  inviteFrame(l); // an invite link: the chosen disc starts on the Multiplayer page
  (void)portPm64LinkPoll(); // a Paper Mario 64 ROM dropped on the window: linked (on any tab)
  if (launcherLookGameWanted()) {
    lookArt(l, l.selected); // (the look chosen on the Settings tab just now: once per disc)
  }

  // A short stage (a phone held sideways, a small window): the wordmark goes
  // to the tab row's left, without its ribbon, so the cards keep the height. A narrow one (a phone held upright): the Play tab's cards stack.
  const float stageW = stageMax.x - stageMin.x;
  // (also a stage far taller than wide at a desktop's scale: an upright window or tablet, where the wide page would
  // leave most of its height empty)
  // (a phone held sideways keeps the wide page: at its scale (its short side / 440) the stage is ~700 to 800 wide, under
  // a desktop window's 860, so only a stage too narrow even for the phone's narrow wings stacks)
  const float narrowAt = touchScreen() && sideways ? 640.f : 860.f;
  const bool stacked = stageW < narrowAt * scale || stageMax.y - stageMin.y > stageW * 1.6f;
  // the Play tab on a wide stage: the footlights (drawFootlights), the wordmark at the tabs' left so the stage keeps
  // the height for the picture, the wings and the bar
  // the setup page in place of the tabs: a new install's first start, General's Set up again, or asked for (the Play
  // tab's Setup line, Settings' Presets row)
  const bool setupPage = portPresetPickerDue() || portFirstRunAgain() || portSetupPageRequested();
  sSetupPageShown = setupPage && !portFirstRunStepDue();
  const bool footlights = l.tab == kTabPlay && !setupPage; // (upright too: stacked)
  const bool shortStage = stageMax.y - stageMin.y < 560.f * scale || launcherStageShort(); // (a phone held sideways, a small window)
  const bool compact = shortStage;

  // Paper Cut's title over the stage (launcher_brand.cpp), unfolding as the pop-up opens
  ImDrawList* bg = ImGui::GetBackgroundDrawList();
  const int titleMark = launcherPopupMark(bg);
  float tabIndent = 0.f;
  // (the footlights on a short stage: the wordmark a little smaller, the stage's parts keep the height)
  const float titleRoom = (stageMax.y - stageMin.y) * (shortStage ? 0.62f : 1.f);
  const float titleBottom = launcherBrandTitle(bg, (stageMin.x + stageMax.x) * 0.5f, stageMin.x, stageMin.y, stageW,
                                               titleRoom, scale, time, compact, &tabIndent);
  launcherPopupFold(bg, titleMark, titleBottom, time);
  // compact: the tabs beside the wordmark, along its foot
  const float tabRow = gLauncherFonts.heading->FontSize * io.FontGlobalScale + 24.f * scale;
  const float y = compact ? std::max(stageMin.y, titleBottom - tabRow) : titleBottom;

  // a controller: the shoulder buttons step through the tabs (Ctrl+Page Up/Down on a keyboard), and
  // its buttons are named along the bottom
  updateInputMode(l);
  const bool ctrl = io.KeyCtrl;
  if (launcherOverlayShowing() || ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup) || setupPage) {
    // (a card over the stage, launcher_onboard.h, or a question, or the setup page: the tabs stay as they are under it)
  } else if (pageKey(ImGuiKey_GamepadL1) || (ctrl && ImGui::IsKeyPressed(ImGuiKey_PageUp, false))) {
    l.wantTab = (l.tab + kTabCount - 1) % kTabCount;
  } else if (pageKey(ImGuiKey_GamepadR1) || (ctrl && ImGui::IsKeyPressed(ImGuiKey_PageDown, false))) {
    l.wantTab = (l.tab + 1) % kTabCount;
  }
  if (const int t = startTab(time); t >= 0) {
    l.wantTab = t;
  }
  // the footlights' sections: LT/RT (F6, Shift+F6) step through the bar, the discs, the games and the language;
  // X (Ctrl+L) goes to the language. The page opens on the bar's play button (or Add a game..., no disc yet).
  if (footlights && l.wantTab < 0 && !launcherOverlayShowing() && !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup)) {
    const bool f6 = ImGui::IsKeyPressed(ImGuiKey_F6, false);
    if (pageKey(ImGuiKey_GamepadR2) || (f6 && !io.KeyShift)) {
      l.wantSection = (l.section + 1) % kSectionCount;
      if (l.wantSection == kSectionOffer && sCoopH <= 0.f) {
        l.wantSection = (l.wantSection + 1) % kSectionCount; // (no offer up: on past it)
      }
    } else if (pageKey(ImGuiKey_GamepadL2) || (f6 && io.KeyShift)) {
      l.wantSection = (l.section + kSectionCount - 1) % kSectionCount;
      if (l.wantSection == kSectionOffer && sCoopH <= 0.f) {
        l.wantSection = (l.wantSection + kSectionCount - 1) % kSectionCount;
      }
    } else if (pageKey(ImGuiKey_GamepadFaceLeft) || (ctrl && pageKey(ImGuiKey_L))) {
      l.wantSection = kSectionLanguage;
    }
    if (l.wantSection >= 0) {
      launcherSound(LauncherSound::Move);
    }
    if (l.focusList) {
      const bool playable = l.selected >= 0 && l.selected < static_cast<int>(l.discs.size()) &&
                            playProblem(l.discs[l.selected]).empty();
      l.wantSection = playable ? kSectionBar : kSectionDiscs;
      l.focusList = false;
    }
  }
  // a controller's buttons under the page, every tab alike; a short stage (a phone held sideways): on the floor below
  // the stage, so the page keeps its height
  const float floorH = io.DisplaySize.y - stageMax.y;
  const bool onFloor = shortStage && floorH >= 30.f * scale;
  const float promptsHeight = l.pad && !onFloor ? 40.f * scale : 0.f;
  sPromptsOnFloor = onFloor;
  sPopupMin = stageMin; // (What it adds' pop-up: in the stage, over the prompts)
  sPopupMax = ImVec2(stageMax.x, stageMax.y - promptsHeight);
  if (l.pad) {
    drawPrompts(l, stageMin,
                onFloor ? ImVec2(stageMax.x, stageMax.y + std::min(floorH - 4.f * scale, 44.f * scale)) : stageMax, scale,
                footlights);
  }

  // the tabs and the page below the title
  ImGui::SetNextWindowPos(ImVec2(stageMin.x, y + launcherPopupRise(stageMax.y - y, time)), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(stageMax.x - stageMin.x, stageMax.y - y - promptsHeight), ImGuiCond_Always);
  // (a short stage: the tabs right under the valance, the page right under them: it gets the height)
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,
                      ImVec2(ImGui::GetStyle().WindowPadding.x, compact ? 3.f * scale : ImGui::GetStyle().WindowPadding.y));
  ImGui::Begin("launcher", nullptr,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                   ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoBackground);
  ImGui::PopStyleVar();
  ImGui::PushFont(gLauncherFonts.body);
  if (setupPage) {
    // a new install's first start (or General's Set up again): Before you play (the language, text size,
    // captions and less flashing: launcher_first_run.h), then the setup page, in place of the tabs (asked for again:
    // the setup page alone)
    if (portFirstRunStepDue() && !portSetupPageRequested()) {
      if (titleBottom > y) {
        ImGui::Dummy(ImVec2(0, titleBottom - y));
      }
      portFirstRunStepDraw(scale, takeBack(), time);
      ImGui::PopFont();
      ImGui::End();
      launcherCursorFrame(time, scale);
      launcherPopupFront(time, scale);
      return;
    }
    // the setup page (a short stage: below the wordmark; its heading and intro where the tabs would sit beside it, so
    // the cards keep the height)
    bool headingDone = false;
    float used = 0.f;
    if (compact && tabIndent > 0.f && titleBottom > y) {
      const float top = ImGui::GetCursorScreenPos().y;
      ImGui::SetCursorPosX(ImGui::GetCursorPosX() + tabIndent);
      const ImVec2 at = ImGui::GetCursorScreenPos();
      const char* heading = portTr("Set up your adventure");
      launcherHeading(heading, scale);
      used = ImGui::GetCursorScreenPos().y - top;
      // the intro beside it, in the stage's cream, where it fits
      ImFont* head = gLauncherFonts.heading;
      const float headW = head->CalcTextSizeA(head->FontSize * io.FontGlobalScale, FLT_MAX, 0.f, heading).x + 48.f * scale;
      const char* intro = portTr("Pick a base, rules and any packs. You can change all of this later in Settings.");
      const ImVec2 introSize = ImGui::CalcTextSize(intro);
      if (at.x + headW + introSize.x <= stageMax.x - 8.f * scale) {
        ImGui::GetWindowDrawList()->AddText(ImVec2(at.x + headW, at.y + (used - introSize.y) * 0.5f - 2.f * scale),
                                            IM_COL32(255, 247, 228, 255), intro);
      }
      headingDone = true;
    }
    if (titleBottom > y + used) {
      ImGui::Dummy(ImVec2(0, titleBottom - y - used));
    }
    drawPresetPicker(l, time, scale, headingDone);
    ImGui::PopFont();
    ImGui::End();
    launcherCursorFrame(time, scale);
    launcherPopupFront(time, scale);
    return;
  }
  if (tabIndent > 0.f) {
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + tabIndent);
  }
  // the Start menu's tabs, in its colours
  const LauncherTab tabs[kTabCount] = {
      {portTr("Play"), LauncherTabColour::Red},
      {portTr("Settings"), LauncherTabColour::Orange},
      {portTr("Mods"), LauncherTabColour::Green},
      {portTr("About"), LauncherTabColour::Blue},
  };
  static const bool sTabTrace = SDL_getenv("TTYD_PADBIND_TEST") != nullptr;
  const int tabBefore = l.tab;
  if (sTabTrace && l.wantTab >= 0 && l.wantTab != l.tab) {
    std::printf("[padbind] launcher tab asked for: %d (L1 %d, R1 %d)\n", l.wantTab,
                int(ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false)), int(ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false)));
    std::fflush(stdout);
  }
  if (l.wantTab >= 0) {
    l.tab = l.wantTab;
    l.wantTab = -1;
    if (l.tab == 0) {
      l.focusList = true;
    }
  }
  // Quit at the tab row's right end (drawQuitAsk asks first), on every tab; on the Play tab with a controller, B's
  // glyph before it (B there is Quit)
  const char* quitLabel = portTrLabel("Quit##home_quit");
  const bool quitGlyph = l.pad && l.tab == kTabPlay;
  const float quitGlyphH = ImGui::GetTextLineHeight();
  const float quitW = kHomeQuit ? ImGui::CalcTextSize(quitLabel, ImGui::FindRenderedTextEnd(quitLabel)).x + 44.f * scale +
                                      (l.pad ? quitGlyphH + 6.f * scale : 0.f) // (its room on every tab alike)
                                : 0.f;
  const float rowRight = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
  ImVec4 tabRects[kTabCount];
  l.tab = launcherTabs(tabs, kTabCount, l.tab, scale, kHomeQuit ? quitW + 12.f * scale : 0.f, tabRects);
  {
    static const char* const kTabItems[kTabCount] = {"tab_play", "tab_settings", "tab_mods", "tab_about"};
    for (int i = 0; i < kTabCount; i++) { // (tests: tap:tab_about...)
      testRect(kTabItems[i], ImRect(tabRects[i].x, tabRects[i].y, tabRects[i].z, tabRects[i].w));
    }
  }
  const float tabsBottom = ImGui::GetItemRectMax().y; // (the last tab's foot: a short stage's page right under it)
  if (kHomeQuit) {
    const ImVec2 tabMin = ImGui::GetItemRectMin(), tabMax = ImGui::GetItemRectMax(); // (the last tab's)
    const float buttonH = ImGui::GetTextLineHeight() + 16.f * scale;
    ImGui::SameLine(0, 0);
    ImVec2 at(rowRight - quitW - 4.f * scale, tabMin.y + std::max(0.f, (tabMax.y - tabMin.y - buttonH) * 0.5f));
    if (!quitGlyph && l.pad) {
      at.x += quitGlyphH + 6.f * scale; // (the glyph's room kept: the tab row the same width on every tab)
    }
    if (quitGlyph) {
      padGlyph(ImGui::GetWindowDrawList(), kBack, padType(), ImVec2(at.x, at.y + (buttonH - quitGlyphH) * 0.5f),
               quitGlyphH);
      at.x += quitGlyphH + 6.f * scale;
    }
    ImGui::SetCursorScreenPos(at);
    if (launcherButton(quitLabel, ImVec2(0, 0), scale)) {
      sQuitAsk = true;
      launcherSound(LauncherSound::Select);
    }
    testItem("home_quit");
  }
  if (sTabTrace && l.tab != tabBefore) {
    std::printf("[padbind] launcher tab now %d (nav %08x, window %s)\n", l.tab, ImGui::GetCurrentContext()->NavId,
                ImGui::GetCurrentContext()->NavWindow != nullptr ? ImGui::GetCurrentContext()->NavWindow->Name : "-");
    std::fflush(stdout);
  }
  if (compact) {
    ImGui::SetCursorScreenPos(ImVec2(ImGui::GetWindowPos().x + ImGui::GetStyle().WindowPadding.x, tabsBottom + 4.f * scale));
  } else {
    ImGui::Dummy(ImVec2(0, 2.f * scale));
  }
  const ImVec2 pageMin = ImGui::GetCursorScreenPos();
  const ImVec2 pageMax(pageMin.x + ImGui::GetContentRegionAvail().x, pageMin.y + ImGui::GetContentRegionAvail().y);
  // (the tab a tap on the tab row turned to just now: this frame's page is already that tab's, all of it)
  const bool playPage = l.tab == kTabPlay && !setupPage;
  sSidewaysPhone = touchScreen() && sideways && l.tab == kTabPlay;
  gLauncherPanelCapture = true; // (the page's first paper window: its rectangle, for the frame log below)
  gLauncherPanelRect = ImVec4(0, 0, 0, 0);
  switch (l.tab) {
  case 0:
    if (playPage) {
      if (stacked) {
        drawFootlightsUpright(l, scale, time); // (a phone held upright: the same page, its parts stacked)
      } else {
        // (a phone held sideways: the desktop's page, the same styles, at the smaller scale draw gave it)
        drawFootlights(l, scale, time, shortStage && !sSidewaysPhone);
      }
    } else if (stacked) {
      // a narrow stage (a phone held upright): Play first, the discs (set up once) under it
      drawDetails(l, scale, ImVec2(0, ImGui::GetContentRegionAvail().y * 0.5f), time);
      ImGui::Dummy(ImVec2(0, 4.f * scale));
      drawLibrary(l, scale, true);
    } else {
      drawLibrary(l, scale, false);
      ImGui::SameLine(0, 18.f * scale);
      drawDetails(l, scale, ImVec2(0, 0), time);
    }
    drawModAsk(l, scale); // (a modded disc's notice, while it is asked: a card over the stage)
    break;
  case kTabSettings:
    beginCard("settings", ImVec2(0, 0), scale, compact ? 10.f : 20.f); // (a short stage: the rows get the height)
    portSettingsTabs(false);
    ImGui::EndChild();
    break;
  case kTabMods:
    portModManagerLauncherTab(scale, stacked); // the mod manager (mods_manager.cpp)
    break;
  default:
    drawAbout(l, scale);
    break;
  }
  // the way back on a tab (B, Escape, Android's back, the mouse's back): what the page has open first (the
  // Settings tab's search, the Mods tab's Remove: sure?), else back to Play
  if (l.tab != kTabPlay && takeBack()) {
    const bool page = l.tab == kTabSettings ? portSettingsLauncherBack() != 0
                      : l.tab == kTabMods   ? portModManagerLauncherBack()
                                            : false;
    if (!page) {
      l.wantTab = kTabPlay;
    }
    launcherSound(LauncherSound::Back);
  }
  // the way back on the home screen (the Play tab, nothing open on it): Quit Paper Cut? (not on iOS)
  if (kHomeQuit && l.tab == kTabPlay && l.wantTab < 0 && takeBack()) {
    sQuitAsk = true;
    launcherSound(LauncherSound::Back);
  }
  if (kHomeQuit) {
    drawQuitAsk(scale, l.pad);
  }
  gLauncherPanelCapture = false;
  // $TTYD_LAUNCHER_FRAME_LOG (tests): the shared frame (the scale, the wordmark's foot, the tab row, the page's paper)
  // as it changes: every tab draws the same one, only the paper's contents differ
  static const bool sFrameLog = SDL_getenv("TTYD_LAUNCHER_FRAME_LOG") != nullptr;
  if (sFrameLog) {
    char line[320];
    const ImVec4& p = gLauncherPanelRect;
    std::snprintf(line, sizeof(line),
                  "scale=%.3f title=%.0f tabs=%.0f,%.0f,%.0f,%.0f tab_h=%.0f panel=%.0f,%.0f,%.0f,%.0f", scale,
                  titleBottom, tabRects[0].x, tabRects[0].y, tabRects[kTabCount - 1].z, tabRects[kTabCount - 1].w,
                  tabRects[0].w - tabRects[0].y, p.x, p.y, p.z, p.w);
    static std::string sLast;
    static int sLastTab = -1;
    if (sLast != line || sLastTab != l.tab) {
      sLast = line;
      sLastTab = l.tab;
      std::printf("[launcher] frame: tab=%s %s\n", tabs[l.tab].label, line);
      std::fflush(stdout);
    }
  }
  launcherPixlsPageBottom(ImGui::GetCurrentWindow()->DC.CursorMaxPos.y); // (the Pixls keep below the page's cards)
  ImGui::PopFont();
  ImGui::End();
  if (portModManagerLauncherFront(scale)) {
    l.wantTab = kTabMods; // mods dropped on the window: the Mods tab shows them come in
  }
  launcherPageTurn(l.tab, pageMin, ImVec2(pageMax.x, pageMax.y - 8.f * scale), scale, time);
  {
    // What's new, the multiplayer help (launcher_onboard.h): over the stage, under the controller's buttons
    ImGui::PushFont(gLauncherFonts.body);
    const int go = launcherOverlayDraw(scale, stageMin, ImVec2(stageMax.x, stageMax.y - promptsHeight),
                                       time > 2.2f); // (the pop-up opening over: a key skips it, not a card)
    ImGui::PopFont();
    if (go >= 0) {
      l.wantTab = go;
    }
  }
  launcherCursorFrame(time, scale); // the glove, at what is chosen
  launcherPopupFront(time, scale);  // the pop-up launcher: the curtains parting, the cast
}

// The next start after a crash (crash_report.cpp, settings_ui.h): the recovery screen over the launcher,
// once. Its Continue is the Play card's, for the disc of the version that crashed (quick resume's save
// as the save file it came from); none without that disc in the library or its save.
void drawRecovery(Launcher& l) {
  static bool sLooked;
  static int sDisc = -1;
  static PortRecoveryResume sResume;
  if (!portCrashReportPending() || (!sLooked && sTestAdd != nullptr)) {
    return; // (tests: $TTYD_LAUNCHER_ADD's disc in the library first)
  }
  if (!sLooked) {
    sLooked = true;
    const std::string crashed = portCrashReportGameId();
    for (size_t i = 0; i < l.discs.size(); i++) {
      const Disc& d = l.discs[i];
      const bool same = d.version != nullptr && (crashed.empty() ? int(i) == l.selected : crashed == d.version->id);
      if (!same || !playProblem(d).empty()) {
        continue;
      }
      // quick resume's save, or a crash-safe snapshot (port/include/port/soft_crash.h)
      PortRecoveryResume r = portRecoveryResume(d.version->id);
      if (r.have || !r.snaps.empty()) {
        sDisc = int(i);
        sResume = r;
        break;
      }
    }
  }
  const float scale = launcherUiScale(touchScreen() ? 1.6f : 1.f);
  ImGui::PushFont(gLauncherFonts.body);
  const int pick = portRecoveryDraw(sResume, scale, true);
  ImGui::PopFont();
  if (pick != 0) {
    portCrashReportDismiss(); // (once: the game's own over its title doesn't come back with it)
  }
  if (pick == 1 && sDisc >= 0 && sDisc < int(l.discs.size())) {
    l.selected = sDisc;
    continueGame(l, sDisc);
  } else if (pick >= 3 && pick - 3 < int(sResume.snaps.size()) && sDisc >= 0 && sDisc < int(l.discs.size())) {
    const PortRecoverySnap& snap = sResume.snaps[size_t(pick - 3)];
    l.selected = sDisc;
    continueGame(l, sDisc, snap.path, snap.slot);
  }
}

// After a run that stopped on screen (no crash report): the undo question and the crash-safe snapshots, in the
// Safe graphics offer where it shows, else in a window of their own (soft_crash.cpp); a snapshot picked there
// plays its version's disc from it
void drawSoftCrash(Launcher& l, float scale) {
  if (!portFlightOfferShows()) {
    ImGui::PushFont(gLauncherFonts.body);
    portSoftCrashWindowDraw(scale, nullptr, true);
    ImGui::PopFont();
  }
  std::string gameId, path;
  int slot = 3;
  if (!portSoftCrashTakeContinue(&gameId, &path, &slot)) {
    return;
  }
  for (size_t i = 0; i < l.discs.size(); i++) {
    const Disc& d = l.discs[i];
    if (d.version != nullptr && gameId == d.version->id && playProblem(d).empty()) {
      l.selected = int(i);
      continueGame(l, int(i), path, slot);
      return;
    }
  }
  std::printf("[crashsafe] no disc of %s to continue on\n", gameId.c_str());
  std::fflush(stdout);
}

std::string sPreselect; // a disc given at start, shown chosen (portLauncherPreselect)

} // namespace

extern "C" void portLauncherPreselect(const char* path) {
  sPreselect = path != nullptr ? path : "";
  // (a relative path, as a catalog app may pass: whole, as the library keeps it for later starts)
  const bool whole = sPreselect.empty() || sPreselect[0] == '/' || sPreselect[0] == '\\' ||
                     (sPreselect.size() > 1 && sPreselect[1] == ':') || sPreselect.find("://") != std::string::npos;
  if (!whole) {
    if (char* cwd = SDL_GetCurrentDirectory()) {
      sPreselect = std::string(cwd) + sPreselect; // (SDL's ends in a separator)
      SDL_free(cwd);
    }
  }
}

// A disc given at start with "Skip the launcher" on (disc_aurora.c): 1 when it is a modded disc whose notice wasn't
// answered yet, so the launcher shows first, that disc chosen and its notice asked (once: then straight in again)
extern "C" int portLauncherModNoticeDue(const char* path, const char* userPath) {
  Launcher l;
  l.userPath = userPath != nullptr ? userPath : ".";
  Disc d;
  d.path = path;
  probe(d);
  l.discs.push_back(d);
  codeCheck(l, 0);
  return l.discs[0].codeDiffer > 0 && !modAnswered(l, 0) ? 1 : 0;
}

// A disc given at start with "Skip the launcher" on that is another version's (disc_aurora.c, under
// RecompLauncher, and on a phone: a start's disc of another version): that version's build started with it, as the launcher's Play does, and this one ends; 0 when
// it isn't another version's, or its build can't be started (the start goes on as before: the box, the launcher)
extern "C" int portLauncherStartOtherVersion(const char* path) {
  Disc d;
  d.path = path != nullptr ? path : "";
  probe(d);
  if (d.version == nullptr || d.version == portVersionSelf() || !playProblem(d).empty()) {
    return 0;
  }
  if (phoneApp()) {
    // a phone's universal app: started again on that version's library, with the disc (or 0: the launcher)
    Launcher l;
    return startOnPhone(l, d) ? 1 : 0;
  }
  const std::string exe = executableOf(d.version);
  const char* args[] = {exe.c_str(), d.path.c_str(), nullptr};
  SDL_Process* process = SDL_CreateProcess(args, false);
  if (process == nullptr) {
    std::printf("[launcher] the disc given is %s, and %s didn't start: %s\n", d.version->id, fileName(exe).c_str(),
                SDL_GetError());
    std::fflush(stdout);
    return 0;
  }
  std::printf("[launcher] the disc given is %s: %s started with it\n", d.version->id, fileName(exe).c_str());
  std::fflush(stdout);
  portEndForStarted(process); // (never returns)
  return 1;
}

// --prepare with a disc of another version (disc_aurora.c): that version's build runs its own --prepare on it, no
// window, and this one ends with its status; 0 when it isn't another version's, or its build can't be started
extern "C" int portLauncherPrepareOtherVersion(const char* path) {
  Disc d;
  d.path = path != nullptr ? path : "";
  probe(d);
  if (d.version == nullptr || d.version == portVersionSelf() || !playProblem(d).empty()) {
    return 0;
  }
  const std::string exe = executableOf(d.version);
  const char* args[] = {exe.c_str(), "--prepare", "--game", d.path.c_str(), nullptr};
  SDL_Process* process = SDL_CreateProcess(args, false);
  if (process == nullptr) {
    std::printf("[prepare] the disc given is %s, and %s didn't start: %s\n", d.version->id, fileName(exe).c_str(),
                SDL_GetError());
    std::fflush(stdout);
    return 0;
  }
  int code = 1;
  SDL_WaitProcess(process, true, &code);
  SDL_DestroyProcess(process);
  std::printf("[prepare] the disc given is %s: %s prepared it (%d)\n", d.version->id, fileName(exe).c_str(), code);
  std::fflush(stdout);
  std::_Exit(code);
}

extern "C" int portLauncherRun(const char* userPath, const char* finder, char* path, size_t size) {
  Launcher l;
  l.userPath = userPath != nullptr ? userPath : ".";
  sUserDir = l.userPath;
  while (sUserDir.size() > 1 && (sUserDir.back() == '/' || sUserDir.back() == '\\')) {
    sUserDir.pop_back();
  }
  load(l, userPath);
  const bool preselected = !sPreselect.empty();
  if (preselected) {
    // a disc given at start with "Skip the launcher" turned off (disc_aurora.c): in the list, chosen, Play's
    l.selected = add(l, sPreselect);
    l.focusList = true;
    std::printf("[launcher] shown, the disc given chosen: %s\n",
                l.discs[l.selected].version != nullptr ? l.discs[l.selected].version->id : "?");
    std::fflush(stdout);
    sPreselect.clear();
    modNoticeDue(l, l.selected, kModThenBar); // (a modded disc: its notice, once, even with Skip the launcher on)
  }
  lookArt(l, l.selected); // the game look's art, when it's asked for (launcher_look.h)
  {
    // the pop-up launcher's cast: from the art cache of the last disc chosen (else the first known)
    const char* id = nullptr;
    if (l.selected >= 0 && l.discs[l.selected].version != nullptr) {
      id = l.discs[l.selected].version->id;
    }
    for (size_t i = 0; id == nullptr && i < l.discs.size(); i++) {
      if (l.discs[i].version != nullptr) {
        id = l.discs[i].version->id;
      }
    }
    launcherPopupStart(userPath != nullptr ? userPath : ".", id);
  }
  if (finder != nullptr && finder[0] != '\0') {
    // macOS: a disc image opened with the app in Finder plays straight away
    l.selected = add(l, finder);
    play(l, l.selected);
  } else if (!preselected && portSettings()->launcherSkip && SDL_getenv("TTYD_LAUNCHER_TAB") == nullptr && l.selected >= 0 &&
             l.discs[l.selected].path == resolvedPath(readFile(l.lastFile)) && !portCrashReportPending() &&
             !portFlightOfferShows() && !portLauncherBackForced()) {
    // (after a crash, the launcher all the same: its recovery screen first; after a run a phone's system ended on
    // screen (low memory, not responding, the driver: no crash report), its notice, which only the launcher
    // shows: skipped, such a run went unsaid, playtest 11-23; and when the player went Back to
    // the launcher from the game: port/include/port/launcher_back.h)
    std::printf("[launcher] skipped (Skip the launcher): the last disc played, %s\n",
                l.discs[l.selected].version != nullptr ? l.discs[l.selected].version->id : "?");
    std::fflush(stdout);
    play(l, l.selected);
  }
  if (portLauncherBackForced()) {
    std::printf("[launcher] shown: Back to the launcher\n");
    std::fflush(stdout);
  }
  gPortLauncherShown = true; // touches drive the launcher (settings_ui.cpp)
  // a controller plugged in: its buttons shown from the start
  // (and started from RecompLauncher's Big Picture, $RECOMPLAUNCHER_MODE=bigpicture: a controller's look and focus)
  const char* rlMode = SDL_getenv("RECOMPLAUNCHER_MODE");
  l.pad = SDL_HasGamepad() || SDL_getenv("TTYD_LAUNCHER_PAD") != nullptr ||
          (rlMode != nullptr && std::strcmp(rlMode, "bigpicture") == 0);
  const Uint64 start = SDL_GetTicks();
  // tests' captures: a clock of 60 frames a second, so each capture shows the moment asked for
  const bool shots = launcherShotActive();
  // $TTYD_FPS_LOG=1: the launcher's frames as the game's (display_aurora.c): a line a second, the frame's work (its
  // drawing, before the present) and the time between frames, so testpass frame_budget reads the launcher's pages too
  static const bool sFpsLog = [] {
    const char* v = SDL_getenv("TTYD_FPS_LOG");
    return v != nullptr && v[0] != '\0' && v[0] != '0';
  }();
  Uint64 fpsFrom = SDL_GetTicksNS(), fpsLast = 0;
  unsigned fpsFrames = 0, fpsTotal = 0;
  double fpsSum = 0, fpsWorst = 0, fpsWork = 0, fpsWorkWorst = 0;
  {
    // the Paper Mario 64 link looked at before the first frame: the index is read here, and a ROM given by
    // $TTYD_PM64_ROM (tests) is linked here, so the first frame's work is the launcher's own
    const Uint64 t0 = SDL_GetTicksNS();
    const int linked = portPm64Linked();
    std::printf("[launcher] Paper Mario 64 link looked at before the first frame: %s (%.1f ms)\n",
                linked != PM64_NONE ? "linked" : "not linked", double(SDL_GetTicksNS() - t0) / 1e6);
    std::fflush(stdout);
  }
  double earlyWorst = 0; // the slowest of the first frames' work (a stall on the main thread shows here)
  int earlyWorstAt = 0;
  for (Uint64 frame = 0; l.result.empty(); frame++) {
    const float time = shots ? static_cast<float>(frame) / 60.f : static_cast<float>(SDL_GetTicks() - start) / 1000.f;
    portAuroraBeginFrame(); // exits the program if the window is closed
    const Uint64 workFrom = SDL_GetTicksNS();
    draw(l, time);
    drawRecovery(l); // after a crash: once, over it
    if (!portCrashReportPending()) {
      // after a run that stopped on screen (a phone's GPU reset): Safe graphics, the other API, the record
      ImGui::PushFont(gLauncherFonts.body);
      portFlightOfferDraw(launcherUiScale(touchScreen() ? 1.6f : 1.f));
      ImGui::PopFont();
      drawSoftCrash(l, launcherUiScale(touchScreen() ? 1.6f : 1.f)); // (the undo question, the snapshots)
    }
    portFlightFrame(-1.f, 0.f); // the flight record's seconds (port/include/port/flight.h)
    portMemGuardFrame(); // phones: the memory watched, its notes (port/include/port/mem_guard.h)
    portRemakeArtFrame(); // the remake's 2D art made by itself, here too (remake_art_auto.cpp)
    portApLauncherFrame(); // an Archipelago Connect from the Archipelago tab: its joining (no game frames here)
    // (the next frame's way back isn't the page's while a pop-up or a text field has it: takeBack)
    sBackBusy = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup) || ImGui::IsAnyItemActive();
    portPadKeyboardDraw(); // a controller's on-screen keyboard over a text field being typed in (pad_keyboard.cpp)
    launcherStyleEnd();
    const Uint64 workTo = SDL_GetTicksNS();
    aurora_end_frame();
    if (frame < 60) {
      const double work = double(workTo - workFrom) / 1e6;
      if (frame == 0) {
        std::printf("[launcher] first frame: %.1f ms of work\n", work);
        std::fflush(stdout);
      }
      if (work > earlyWorst) {
        earlyWorst = work;
        earlyWorstAt = static_cast<int>(frame);
      }
      if (frame == 59) {
        std::printf("[launcher] first 60 frames: slowest %.1f ms of work (frame %d)\n", earlyWorst, earlyWorstAt);
        std::fflush(stdout);
      }
    }
    if (sFpsLog) {
      const Uint64 now = SDL_GetTicksNS();
      const double work = double(workTo - workFrom) / 1e6, interval = fpsLast != 0 ? double(now - fpsLast) / 1e6 : 0;
      fpsLast = now;
      fpsFrames++;
      fpsTotal++;
      fpsSum += interval;
      fpsWork += work;
      fpsWorst = std::max(fpsWorst, interval);
      fpsWorkWorst = std::max(fpsWorkWorst, work);
      if (now - fpsFrom >= 1000000000ull) {
        std::printf("[fps] present %u: %.1f fps, %.2f ms mean, %.2f ms slowest, work %.2f ms mean, %.2f ms slowest "
                    "(launcher)\n",
                    fpsTotal, fpsFrames * 1e9 / double(now - fpsFrom), fpsSum / fpsFrames, fpsWorst,
                    fpsWork / fpsFrames, fpsWorkWorst);
        std::fflush(stdout);
        fpsFrom = now;
        fpsFrames = 0;
        fpsSum = fpsWorst = fpsWork = fpsWorkWorst = 0;
      }
    }
    portGpuStartFrame(); // the first frame drawn: the graphics API started (port/include/port/gpu_start.h)
    launcherShotFrame(time); // tests: captures
    portWatchdogFrame(); // a frame drawn ($TTYD_WATCHDOG: a launcher left open is no hang)
    // $TTYD_LAUNCHER_PLAY_AT=<seconds> (tests): Play on the disc chosen then, as its button does
    static const char* sPlayAt = SDL_getenv("TTYD_LAUNCHER_PLAY_AT");
    if (sPlayAt != nullptr && time >= static_cast<float>(std::atof(sPlayAt)) && l.selected >= 0 &&
        l.selected < static_cast<int>(l.discs.size()) && l.result.empty()) {
      std::printf("[launcher] TTYD_LAUNCHER_PLAY_AT: Play\n");
      std::fflush(stdout);
      if (!play(l, l.selected)) {
        sPlayAt = nullptr; // (said why in l.status: not again every frame)
      }
    }
  }
  gPortLauncherShown = false;
  launcherSoundEnd();
  portUiReleaseInput(); // the game gets the keyboard and controller from here
  std::snprintf(path, size, "%s", l.result.c_str());
  return 1;
}
