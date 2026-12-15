// Remake look (Graphics > Remake look and HD; port/include/port/remake_look.h): the remake's look in three rows
// Remake characters (key remake_look: Off / Auto / On /
// On, lighter / Custom) draws the remake's characters and enemies, their models and their own animations, and nothing
// else: items and effects (projectiles, attack effects, Paper Mario 64's and Super Paper Mario's bosses' effects
// too) stay the GameCube's unless picked in Custom (Remake characters swaps the character models only); Remake menus (remake_menus:
// Off / On / Custom) its menus, windows, icons, HUD, title screen and place names; Remake rooms (remake_rooms, the
// same levels as the characters, Experimental) its rooms: maps, battle stages, placed objects, lighting, shadows
// and cameras. Custom opens a switch for each piece, inside the row's panel. Auto picks On or On, lighter for this
// machine from its hardware, then steps down once the first remake room measures too slow (a notice once).
//
// The parts keep their old keys and readers (remake_3d.cpp, remake_icons.cpp, remake_ui.cpp, place_names_pc.c,
// remake_perf.cpp's remake_quality), held at what the rows make of them; the pieces with no key of their own before
// (enemies apart from characters, items, effects, the title screen, objects, shadows, cameras, the rooms' lighting)
// are read through portRemakeLookPart (port/src/common/remake_parts_pc.c).
#include "port/remake_look.h"
#include "port/discover.h"
#include "port/handheld.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/remake_music.h"
#include "port/settings.h"
#include "port/soft_crash.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dxgi.h>
#endif
#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

extern "C" void portRemakeIconsPanel(int inGame); // remake_icons.cpp: what was made, Prepare and Delete
extern "C" void portRemakeUiPanel(int inGame);    // remake_ui.cpp: the same for the menus and windows
extern "C" void portRemakeLookLivePanel(int inGame); // remake_toggle.cpp: the live flip, to compare the two looks
extern "C" const char* portCrashGpu(void);           // crash_pc.c: "<adapter> (<type>), <API>" once it started
extern "C" int portRemake3dRoomActive(void);         // remake_3d.cpp: a remake room or stage is up
extern "C" int portRemakeModelsOn(void);             // remake_3d.cpp
extern "C" int seqGetSeq(void);                      // seqdrv.c (2 the field)

namespace {

constexpr const char* kKey = "remake_look";    // Remake characters
constexpr const char* kMenus = "remake_menus"; // Remake menus
constexpr const char* kRooms = "remake_rooms"; // Remake rooms
constexpr const char* kCharsLabel = "Remake characters";
constexpr const char* kMenusLabel = "Remake menus";
constexpr const char* kRoomsLabel = "Remake rooms";

// the levels of Remake characters and Remake rooms (kBasic: Auto's own step for the rooms, lighting off; kAutoOff:
// remake_auto_rooms only, Auto's last step, the rooms off on this machine)
enum { kOff = 0, kAuto = 1, kOn = 2, kLighter = 3, kCustom = 4, kBasic = 5, kAutoOff = 6 };
constexpr int kMenusCustom = 2;

struct Piece {
  const char* key;
  const char* label;
  const char* note;
  const char* words;
  int* value;
  bool customOnly = false; // never part of a level's preset (Off by default): on only when picked in Custom
};

// Remake characters' Custom (PORT_RM_PEOPLE..PORT_RM_EFFECTS, in order)
Piece kCharPieces[] = {
    {"remake_c_people", "Characters", "Remake models for Mario, his partners and everyone you meet.",
     "remake characters mario partners npcs people models"},
    {"remake_c_enemies", "Enemies", "Enemies as the remake's models, in the field and in battle.",
     "remake enemies foes models battle"},
    // (items and effects: never swapped by a level, Custom only; projectiles and attack effects are effects)
    {"remake_c_items", "Items", "Items as the remake's models. Off unless picked here.",
     "remake items models coins shops", nullptr, true},
    {"remake_c_effects", "Effects", "The remake's effects: hits, fire, projectiles. Off unless picked here.",
     "remake effects particles sparkles", nullptr, true},
};
// Remake menus' Custom
enum { kMWindows, kMIcons, kMHud, kMBattle, kMTattle, kMTitle, kMPlaces, kMenuPieceCount };
Piece kMenuPieces[] = {
    {"remake_m_windows", "Menus and windows", "The remake's menus, windows and message boxes.",
     "remake menus windows boxes 2d"},
    {"remake_m_icons", "Icons", "Item and badge icons as the remake draws them.", "remake icons items badges 2d"},
    {"remake_m_hud", "HUD", "The status bar's icons as the remake draws them.", "remake hud status bar 2d"},
    {"remake_m_battle", "Battle icons", "The battle menu's icons as the remake draws them.",
     "remake battle icons menu 2d"},
    {"remake_m_tattle", "Tattle pictures", "The Tattle log's pictures as the remake draws them.",
     "remake tattle log pictures 2d"},
    {"remake_m_title", "Title screen", "The remake's title scene behind the title.", "remake title screen"},
    {"remake_m_places", "Place names", "The remake's names for places it renamed.", "remake place names banners"},
};
// Remake rooms' Custom switches (Lighting is a choice of its own, below)
enum { kRMaps, kRObjects, kRShadows, kRCameras, kRoomPieceCount };
Piece kRoomPieces[] = {
    {"remake_r_maps", "Maps", "The remake's rooms and battle stages.", "remake maps rooms stages"},
    {"remake_r_objects", "Objects", "Blocks, switches, pipes and chests as the remake's.",
     "remake objects blocks pipes switches chests"},
    {"remake_r_shadows", "Shadows", "The sun's shadows in the remake's rooms.", "remake shadows sun"},
    {"remake_r_cameras", "Cameras", "The remake's cameras in its rooms and scenes.", "remake cameras"},
};
constexpr int kCharPieceCount = int(sizeof(kCharPieces) / sizeof(kCharPieces[0]));

int* sChars;
int* sMenus;
int* sRooms;
int* sDetail;  // remake_c_detail: 0 Full, 1 Lighter (Custom's quality)
int* sLight;   // remake_r_light: 0 Full, 1 Lighter, 2 Off (Custom's lighting)
// Auto's choice for this machine: the GPU it was for (a hash of its name), and the levels (0 not yet; kOn,
// kLighter; the rooms also kBasic and kAutoOff)
int* sAutoGpu;
int* sAutoChars;
int* sAutoRooms;

// a remake linked: its folder picked (Your games), or the tests' $TTYD_REMAKE_ROOT
bool linked() {
  const char* root = std::getenv("TTYD_REMAKE_ROOT");
  return portRemakeMusicFolder()[0] != '\0' || (root != nullptr && root[0] != '\0');
}

int valueOf(const char* key, int def) {
  int v = def;
  return portSettingsExtraRaw(key, &v) ? v : def;
}

int at(const int* v, int def = 0) { return v != nullptr ? *v : def; }

// Remake rooms stashed (port/include/port/labs.h, PORT_REMAKE_ROOMS 0): no row, Off whatever is set
bool roomsStashed() {
  static const bool v = portLabStashed("remake_maps") != 0;
  return v;
}
// Remake rooms as set (Off while stashed)
int roomsSet() { return roomsStashed() ? kOff : at(sRooms); }

// a part's key the run sets itself (a test's settings.txt line or $TTYD_SET_<key>): left as set
bool ownValue(const char* key) {
  return portSettingsRunOverride(key) != nullptr || portSettingsExtraWasSet(key);
}

void hold(const char* key, int v) {
  if (portSettingsFind(key) != nullptr && !ownValue(key)) {
    portSettingsExtraHoldRun(key, v);
  }
}

// ------------------------------------------------------------------------------------------------- Auto ---

// Auto's level for a row as it is now: the one picked for this machine, else On (before the graphics started)
int autoChars() { return at(sAutoChars) == kLighter ? kLighter : kOn; }
int autoRooms() {
  const int v = at(sAutoRooms);
  return v == kLighter || v == kBasic ? v : v == kAutoOff ? kOff : kOn;
}
// the rows' levels with Auto resolved (Off, On, On lighter, Custom; the rooms also kBasic)
int charsLevel() {
  const int v = at(sChars);
  return v == kAuto ? autoChars() : v;
}
int roomsLevel() {
  const int v = roomsSet();
  return v == kAuto ? autoRooms() : v;
}

unsigned hashName(const char* s) {
  unsigned h = 2166136261u;
  for (; *s != '\0'; s++) {
    h = (h ^ static_cast<unsigned char>(*s)) * 16777619u;
  }
  h &= 0x7fffffffu;
  return h != 0 ? h : 1u;
}

// the GPU as Aurora named it ("NVIDIA GeForce RTX 3090 (DiscreteGPU), D3D12"); $TTYD_REMAKE_AUTO_GPU stands for it
// (tests: "Intel(R) UHD Graphics 620 (IntegratedGPU), D3D12")
std::string gpuName() {
  if (const char* e = std::getenv("TTYD_REMAKE_AUTO_GPU"); e != nullptr && e[0] != '\0') {
    return e;
  }
  const char* g = portCrashGpu();
  return g != nullptr ? g : "";
}

// the GPU's own video memory in MiB, 0 unknown: Windows asks DXGI for the adapter of that name (Aurora doesn't say);
// $AURORA_VRAM_CAP_MB (the tests' smaller card) caps it
unsigned videoMiB(const std::string& gpu) {
  unsigned mib = 0;
#if defined(_WIN32)
  using Create = HRESULT(WINAPI*)(REFIID, void**);
  if (HMODULE dll = LoadLibraryW(L"dxgi.dll")) {
    if (auto create = reinterpret_cast<Create>(reinterpret_cast<void*>(GetProcAddress(dll, "CreateDXGIFactory1")))) {
      IDXGIFactory1* factory = nullptr;
      if (SUCCEEDED(create(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(&factory))) && factory != nullptr) {
        IDXGIAdapter1* a = nullptr;
        for (UINT i = 0; factory->EnumAdapters1(i, &a) != DXGI_ERROR_NOT_FOUND; i++) {
          DXGI_ADAPTER_DESC1 d{};
          if (SUCCEEDED(a->GetDesc1(&d)) && (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) == 0) {
            char name[256];
            WideCharToMultiByte(CP_UTF8, 0, d.Description, -1, name, sizeof(name), nullptr, nullptr);
            if (name[0] != '\0' && gpu.rfind(name, 0) == 0) {
              mib = unsigned(d.DedicatedVideoMemory >> 20);
            }
          }
          a->Release();
          if (mib != 0) {
            break;
          }
        }
        factory->Release();
      }
    }
    FreeLibrary(dll);
  }
#else
  (void)gpu;
#endif
  if (const char* cap = std::getenv("AURORA_VRAM_CAP_MB"); cap != nullptr && cap[0] != '\0') {
    const unsigned c = unsigned(std::strtoul(cap, nullptr, 10));
    mib = mib == 0 || c < mib ? c : mib;
  }
  return mib;
}

bool phoneOrTablet() {
  if (const char* e = std::getenv("TTYD_REMAKE_PHONE"); e != nullptr && e[0] != '\0') {
    return e[0] != '0';
  }
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
  return true;
#else
  return false;
#endif
}

// Auto's levels from the hardware (the simple rules, first match wins):
//  1. a Steam Deck or a Linux handheld: characters and rooms On, lighter (a tester's Deck ran the look at a few
//     frames a second on full);
//  2. a phone or tablet: characters On (the device's own quality, Balanced), rooms On, lighter;
//  3. a software GPU (CPU), a weak PC (under 6 GB of memory or 4 threads or fewer: portLowEndPc) or the low-memory
//     graphics: both On, lighter;
//  4. video memory known and under 2 GB: both On, lighter; under 4 GB: rooms On, lighter;
//  5. an integrated GPU: characters On, rooms On, lighter (Apple's with 16 GB of memory or more: both On);
//  6. anything else (a discrete GPU): both On.
void pickFromHardware(const std::string& gpu, int* chars, int* rooms, std::string& why) {
  const unsigned vram = videoMiB(gpu);
  const int threads = SDL_GetNumLogicalCPUCores();
  const int ram = SDL_GetSystemRAM();
  char facts[160];
  std::snprintf(facts, sizeof(facts), "%u MiB video memory%s, %d threads, %d MiB memory", vram,
                vram == 0 ? " (unknown)" : "", threads, ram);
  const bool integrated = gpu.find("(IntegratedGPU)") != std::string::npos;
  const bool software = gpu.find("(CPU)") != std::string::npos;
  *chars = kOn;
  *rooms = kOn;
  if (portSteamDeck() != 0 || portHandheld() != 0) {
    *chars = *rooms = kLighter;
    why = "a Steam Deck or handheld";
  } else if (phoneOrTablet()) {
    *rooms = kLighter;
    why = "a phone or tablet";
  } else if (software || portLowEndPc() != 0 || portLowMemoryGfx() != 0) {
    *chars = *rooms = kLighter;
    why = software ? "a software GPU" : "a weak PC or little memory";
  } else if (vram != 0 && vram < 2048) {
    *chars = *rooms = kLighter;
    why = "under 2 GB of video memory";
  } else if (vram != 0 && vram < 4096) {
    *rooms = kLighter;
    why = "under 4 GB of video memory";
  } else if (integrated && !(gpu.find("Apple") != std::string::npos && ram >= 16000)) {
    *rooms = kLighter;
    why = "an integrated GPU";
  } else {
    why = integrated ? "Apple's GPU with plenty of memory" : "a discrete GPU";
  }
  why += std::string(" (") + facts + ")";
}

const char* levelName(int v) {
  return v == kOff || v == kAutoOff ? "off" : v == kOn ? "on" : v == kLighter ? "on, lighter" : v == kBasic ? "lighting off"
         : v == kCustom ? "custom" : "auto";
}

bool sAutoDone = false; // picked (or kept) this session

// the rows' Auto names, showing what it chose
const char* const kCharsNames[] = {"Off", "Auto", "On", "On, lighter", "Custom"};
const char* const kCharsAutoOn[] = {"Off", "Auto (On)", "On", "On, lighter", "Custom"};
const char* const kCharsAutoLight[] = {"Off", "Auto (lighter)", "On", "On, lighter", "Custom"};
const char* const kRoomsAutoBasic[] = {"Off", "Auto (no lighting)", "On", "On, lighter", "Custom"};
const char* const kRoomsAutoOff[] = {"Off", "Auto (off)", "On", "On, lighter", "Custom"};
void showAuto() {
  if (!sAutoDone) {
    return;
  }
  portSettingsSetChoices(kKey, autoChars() == kLighter ? kCharsAutoLight : kCharsAutoOn, 5);
  const int r = autoRooms();
  portSettingsSetChoices(kRooms, r == kOff ? kRoomsAutoOff : r == kBasic ? kRoomsAutoBasic
                                 : r == kLighter ? kCharsAutoLight : kCharsAutoOn, 5);
}

void autoPick() {
  if (sAutoDone || sAutoGpu == nullptr) {
    return;
  }
  const std::string gpu = gpuName();
  if (gpu.empty()) {
    return; // (the graphics not started yet: Auto is On meanwhile)
  }
  sAutoDone = true;
  const unsigned h = hashName(gpu.c_str());
  if (unsigned(*sAutoGpu) == h && *sAutoChars != 0 && *sAutoRooms != 0) {
    std::printf("[remake auto] kept for this machine (%s): characters %s, rooms %s\n", gpu.c_str(),
                levelName(*sAutoChars), levelName(*sAutoRooms));
  } else {
    int c = kOn, r = kOn;
    std::string why;
    pickFromHardware(gpu, &c, &r, why);
    portSettingsSetKey("remake_auto_gpu", std::to_string(h).c_str());
    portSettingsSetKey("remake_auto_chars", std::to_string(c).c_str());
    portSettingsSetKey("remake_auto_rooms", std::to_string(r).c_str());
    std::printf("[remake auto] picked for %s: characters %s, rooms %s: %s\n", gpu.c_str(), levelName(c),
                levelName(r), why.c_str());
  }
  std::fflush(stdout);
  showAuto();
}

// --- the measure: the first remake room's frames (the rooms', or the characters' on the game's rooms) ---
bool stepOn() {
  static const bool v = [] {
    if (const char* e = std::getenv("TTYD_REMAKE_AUTO_STEP"); e != nullptr && e[0] != '\0') {
      return e[0] != '0';
    }
    return std::getenv("TTYD_FAST") == nullptr; // (a test's unpaced frames say nothing of the machine)
  }();
  return v;
}

constexpr int kSettle = 120;      // frames after a room comes up before measuring (its loads, its first pipelines)
constexpr int kMeasure = 180;     // frames measured (3 s at 60)
constexpr double kTargetMs = 1000.0 / 60.0;
constexpr double kSlowShare = 1.3; // "clearly" slower: 30% over the frame (under about 46 a second)
constexpr double kSpikeMs = 250.0; // a frame this long is a load, not the machine's pace: left out

struct Measure {
  std::string room;  // the room measured last (or being measured)
  int frames = 0;    // frames seen in it
  int counted = 0;
  double sumMs = 0;
  bool done = false; // measured (one try a room)
  std::chrono::steady_clock::time_point last{};
} sMeasure;

void stepDown(double ms) {
  // the rooms first (they cost the most), On -> lighter -> lighting off -> off, a step each remake room measured slow
  // until one holds the pace; then the characters On -> lighter. (Lighting off was the last step: a Thor's gor_01 at
  // 20 a second with the rooms lighter had only one step left, and a slower phone none that keeps it smooth)
  const bool roomsAuto = roomsSet() == kAuto && portRemake3dRoomActive() != 0;
  const char* what = nullptr;
  if (roomsAuto && autoRooms() != kOff) {
    const int next = autoRooms() == kOn ? kLighter : autoRooms() == kLighter ? kBasic : kAutoOff;
    portSettingsSetKey("remake_auto_rooms", std::to_string(next).c_str());
    what = next == kLighter ? "rooms lighter" : next == kBasic ? "rooms lighting off" : "rooms off";
    portDiscoverReady(next == kLighter ? "remake_auto_rooms"
                      : next == kBasic ? "remake_auto_rooms_off" : "remake_auto_rooms_gone");
  } else if (at(sChars) == kAuto && autoChars() == kOn) {
    portSettingsSetKey("remake_auto_chars", std::to_string(kLighter).c_str());
    what = "characters lighter";
    portDiscoverReady("remake_auto_chars");
  }
  std::printf("[remake auto] %s: %.1f ms a frame (60 a second is %.1f): %s\n", sMeasure.room.c_str(), ms, kTargetMs,
              what != nullptr ? what : "nothing lighter left");
  std::fflush(stdout);
  showAuto();
}

// each presented frame (watch): measure the first frames of each remake room while Auto has a step left
void measure(bool pageOpen) {
  const auto now = std::chrono::steady_clock::now();
  const double ms = std::chrono::duration<double, std::milli>(now - sMeasure.last).count();
  sMeasure.last = now;
  const bool roomsCan = roomsSet() == kAuto && autoRooms() != kOff && portRemake3dRoomActive() != 0;
  const bool charsCan = at(sChars) == kAuto && autoChars() == kOn && portRemakeModelsOn() != 0;
  const char* map = portModGameMap();
  if (!sAutoDone || !stepOn() || (!roomsCan && !charsCan) || seqGetSeq() != 2 || map == nullptr ||
      map[0] == '\0') {
    return;
  }
  if (sMeasure.room != map) {
    sMeasure = Measure{};
    sMeasure.room = map;
    sMeasure.last = now;
    return;
  }
  if (sMeasure.done || pageOpen || ++sMeasure.frames <= kSettle) {
    return;
  }
  if (ms < kSpikeMs) {
    sMeasure.sumMs += ms;
    sMeasure.counted++;
  }
  if (sMeasure.frames < kSettle + kMeasure) {
    return;
  }
  sMeasure.done = true;
  const double avg = sMeasure.counted > 0 ? sMeasure.sumMs / sMeasure.counted : 0.0;
  if (avg > kTargetMs * kSlowShare) {
    stepDown(avg);
  } else {
    std::printf("[remake auto] %s: %.1f ms a frame: kept\n", map, avg);
    std::fflush(stdout);
  }
}

// --------------------------------------------------------------------------------------------- the parts ---

int sApplied2d = -1; // the 2D parts as last held (bits), to register the sets again when they change
int sAppliedChars = -1, sAppliedRooms = -1, sAppliedMenus = -1;
int sPrevChars = -1; // Remake characters as the last frame had it (watch)

bool on(const Piece& p) { return at(p.value, 1) != 0; }

// every part at the rows' values, and the remake's quality by the characters' (On, lighter: Light); the 2D sets
// registered again when they changed while the game runs
void holdParts(bool again) {
  const int chars = charsLevel(), rooms = roomsLevel(), menus = at(sMenus, 1);
  int parts[PORT_RM_PART_COUNT] = {};
  for (int i = 0; i < kCharPieceCount; i++) {
    parts[i] = chars == kOff ? 0 : chars == kCustom ? on(kCharPieces[i]) : kCharPieces[i].customOnly ? 0 : 1;
  }
  bool m[kMenuPieceCount];
  for (int i = 0; i < kMenuPieceCount; i++) {
    m[i] = menus != 0 && (menus != kMenusCustom || on(kMenuPieces[i]));
  }
  bool r[kRoomPieceCount];
  for (int i = 0; i < kRoomPieceCount; i++) {
    r[i] = rooms != kOff && (rooms != kCustom || on(kRoomPieces[i]));
  }
  // the lighting: Custom's choice, else by level (lighter: its light settings, no sun cascades; lighting off: the
  // room's base light). The shadows: 2 all, 1 the paper characters' only (lighter), 0 none
  const int light = rooms == kCustom ? std::min(std::max(at(sLight), 0), 2) : rooms == kLighter ? 1
                    : rooms == kBasic ? 2 : 0;
  parts[PORT_RM_TITLE] = m[kMTitle];
  parts[PORT_RM_OBJECTS] = r[kRObjects];
  parts[PORT_RM_SHADOWS] = !r[kRShadows] || light == 2 ? 0 : rooms == kCustom || light == 0 ? 2 : 1;
  parts[PORT_RM_CAMERAS] = r[kRCameras];
  // the tests' $TTYD_REMAKE_MODELS=1 / $TTYD_REMAKE_MAPS=1 (remake_3d.cpp modelsChosen, mapsChosen): the remake drawn
  // without the rows, every part of it on, as before the split (the r3d_* rows set the variable, not remake_look)
  static const auto forced = [](const char* k) {
    const char* v = std::getenv(k);
    return v != nullptr && v[0] == '1';
  };
  static const bool modelsForced = forced("TTYD_REMAKE_MODELS"),
                    mapsForced = forced("TTYD_REMAKE_MAPS") && !roomsStashed();
  if (modelsForced) {
    for (int i = 0; i < kCharPieceCount; i++) {
      parts[i] = 1;
    }
  }
  if (mapsForced) {
    parts[PORT_RM_OBJECTS] = 1;
    parts[PORT_RM_SHADOWS] = light == 2 ? 0 : 2;
    parts[PORT_RM_CAMERAS] = 1;
  }
  portRemakeLookPartsSet(parts, light);

  const bool anyChar = parts[PORT_RM_PEOPLE] || parts[PORT_RM_ENEMIES] || parts[PORT_RM_ITEMS] ||
                       parts[PORT_RM_EFFECTS];
  hold("remake_models_on", anyChar || r[kRObjects] ? 1 : 0); // (objects draw through the models' path)
  hold("remake_maps_on", r[kRMaps] ? 1 : 0);
  const bool lighter = chars == kLighter || (chars == kCustom && at(sDetail) == 1);
  hold("remake_quality", lighter ? 3 : 0); // (remake_perf.h: 0 Auto, a device's own; 3 Light)
  const bool anyIcons = m[kMIcons] || m[kMHud] || m[kMBattle] || m[kMTattle];
  hold("texture_remake_icons", anyIcons ? 1 : 0);
  hold("texture_remake_icon_set", m[kMIcons] ? 1 : 0);
  hold("texture_remake_hud", m[kMHud] ? 1 : 0);
  hold("texture_remake_battle", m[kMBattle] ? 1 : 0);
  hold("texture_remake_tattle", m[kMTattle] ? 1 : 0);
  hold("texture_remake_ui", m[kMWindows] ? 1 : 0);
  hold("remake_place_names", m[kMPlaces] ? 1 : 0);

  int bits2d = 0;
  for (int i = 0; i < kMenuPieceCount; i++) {
    bits2d |= m[i] ? 1 << i : 0;
  }
  bits2d |= anyChar ? 1 << kMenuPieceCount : 0; // (the items' 3D models stand on the icons' table)
  if (again && sApplied2d >= 0 && bits2d != sApplied2d) {
    portModsRemakeTexturesAgain();
  }
  if (again && sAppliedChars >= 0) {
    if (sAppliedChars != chars) {
      std::printf("[remake look] characters %s\n", levelName(chars));
    }
    if (sAppliedMenus != menus) {
      std::printf("[remake look] menus %s\n", menus == 0 ? "off" : menus == kMenusCustom ? "custom" : "on");
    }
    if (sAppliedRooms != rooms) {
      std::printf("[remake look] rooms %s\n", levelName(rooms));
    }
    std::fflush(stdout);
  }
  sApplied2d = bits2d;
  sAppliedChars = chars;
  sAppliedRooms = rooms;
  sAppliedMenus = menus;
  if (sPrevChars < 0) {
    sPrevChars = at(sChars);
  }
}

// a hash of every row and piece as set: the parts follow when it changes
unsigned rowsHash() {
  unsigned h = 2166136261u;
  auto add = [&h](int v) { h = (h ^ unsigned(v)) * 16777619u; };
  add(charsLevel());
  add(roomsLevel());
  add(at(sMenus, 1));
  add(at(sDetail));
  add(at(sLight));
  for (const Piece& p : kCharPieces) {
    add(at(p.value, 1));
  }
  for (const Piece& p : kMenuPieces) {
    add(at(p.value, 1));
  }
  for (const Piece& p : kRoomPieces) {
    add(at(p.value, 1));
  }
  return h;
}
unsigned sHash = 0;

// The rows' pieces are always shown; the row's level is their preset: Off, Auto, On and On, lighter
// (the menus' On) set every piece to match, and a piece changed by hand turns its row to Custom. Per row: the level
// and the pieces as last seen, to tell which of the two moved.
struct PresetSync {
  int level = -1;
  int seen[8] = {};
};
PresetSync sCharSync, sMenuSync;

void setPiece(int* value, const char* key, int v) {
  if (value != nullptr && *value != v) {
    // (the preset's own doing, not a change of the player's: saved now and not noted, so a later crash never offers
    // "Undo remake_c_*" for what the level made of them; the level's own change is the player's, and is noted)
    portSettingsChangesQuiet(1);
    portSettingsSetKey(key, v != 0 ? "1" : "0");
    portSettingsSave();
    portSettingsChangesQuiet(0);
    *value = v; // (the run's own line, if any, too: the preset's say for this run)
  }
}

void syncPreset(PresetSync& s, int* level, const char* levelKey, int custom, Piece* pieces, int n, int* detail,
                int detailWant) {
  if (level == nullptr) {
    return;
  }
  const int count = n + (detail != nullptr ? 1 : 0);
  int now[8];
  for (int i = 0; i < n; i++) {
    now[i] = at(pieces[i].value, 1);
  }
  if (detail != nullptr) {
    now[n] = *detail;
  }
  const bool pieceMoved = s.level >= 0 && *level == s.level && !std::equal(now, now + count, s.seen);
  if (pieceMoved && *level != custom) {
    portSettingsSetKey(levelKey, std::to_string(custom).c_str()); // (a piece by hand: Custom)
    *level = custom;
  } else if (*level != custom) {
    for (int i = 0; i < n; i++) {
      const int want = *level == kOff || pieces[i].customOnly ? 0 : 1;
      setPiece(pieces[i].value, pieces[i].key, want);
      now[i] = want;
    }
    if (detail != nullptr) {
      setPiece(detail, "remake_c_detail", detailWant);
      now[n] = detailWant;
    }
  }
  s.level = *level;
  std::copy(now, now + count, s.seen);
}

void syncPresets() {
  // (Detail under a level: Lighter for On, lighter and for Auto's lighter pick)
  syncPreset(sCharSync, sChars, kKey, kCustom, kCharPieces, kCharPieceCount, sDetail, charsLevel() == kLighter ? 1 : 0);
  syncPreset(sMenuSync, sMenus, kMenus, kMenusCustom, kMenuPieces, kMenuPieceCount, nullptr, 0);
}

// each presented frame: a row changed (the page, a preset, the Start menu) -> the parts follow. Rooms turned on with
// the characters off turns the characters on (Auto); the characters turned off turns the rooms off (rooms need them)
void watch(int pageOpen) {
  if (sChars == nullptr || sRooms == nullptr || sAppliedChars < 0) {
    return;
  }
  autoPick();
  if (roomsStashed() && *sRooms != kOff) {
    *sRooms = kOff; // (a preset, the online host's settings or a test's line: the rooms stay off, labs.h)
  }
  if (*sRooms != kOff && *sChars == kOff) {
    if (sPrevChars > 0) {
      portSettingsSetKey(kRooms, "0"); // (the characters just turned off)
    } else {
      portSettingsSetKey(kKey, "1"); // (rooms on: the characters too, Auto)
    }
  }
  sPrevChars = *sChars;
  syncPresets();
  const unsigned h = rowsHash();
  if (h != sHash) {
    sHash = h;
    holdParts(true);
  }
  measure(pageOpen != 0);
}

void belowChars(int inGame) { portRemakeLookLivePanel(inGame); }
void belowMenus(int inGame) {
  portRemakeIconsPanel(inGame);
  portRemakeUiPanel(inGame);
}

// (the characters' and menus' pieces: always shown, their row's level a preset of them: syncPresets)
int always() { return 1; }
int roomsCustom() { return sRooms != nullptr && *sRooms == kCustom && !roomsStashed(); }

void addPieces(Piece* pieces, int n, const char* parent, int (*shown)(), bool rows = true) {
  for (int i = 0; i < n; i++) {
    Piece& p = pieces[i];
    p.value = portSettingsDeclare(p.key, p.customOnly ? 0 : 1, 0, 1);
    if (!rows) {
      continue;
    }
    portSettingsAddToggle("Graphics", p.label, p.note, 0, p.key, p.words);
    portSettingsSetShown(p.key, shown);
    portSettingsSetInsideOnly(p.label, parent);
  }
}

const bool sAdded = [] {
  // (Auto by default: it does nothing until a remake is linked)
  sChars = portSettingsDeclare(kKey, kAuto, 0, 4);
  portSettingsAddChoice("Graphics", kCharsLabel,
                        "The remake's characters and enemies, from your own linked remake; items and effects stay "
                        "the GameCube's unless Custom picks them. Auto picks On or On, lighter for this device; Custom picks them one by one.",
                        0, kKey, kCharsNames, 5,
                        "remake look characters models mario partners npcs enemies items effects quality performance "
                        "light auto custom phone");
  portSettingsSetBelow(kKey, belowChars);
  addPieces(kCharPieces, kCharPieceCount, kCharsLabel, always);
  static const char* const kDetail[] = {"Full", "Lighter"};
  sDetail = portSettingsDeclare("remake_c_detail", 0, 0, 1);
  portSettingsAddChoice("Graphics", "Detail", "Lighter: smaller textures and less bloom, quicker on slower devices.",
                        0, "remake_c_detail", kDetail, 2, "remake detail quality textures lighter");
  portSettingsSetShown("remake_c_detail", always);
  portSettingsSetInsideOnly("Detail", kCharsLabel);

  static const char* const kMenuNames[] = {"Off", "On", "Custom"};
  sMenus = portSettingsDeclare(kMenus, 1, 0, 2);
  portSettingsAddChoice("Graphics", kMenusLabel,
                        "The remake's menus, windows, icons, HUD, title screen and place names, made on this device "
                        "from your own linked remake. Custom picks them one by one.",
                        0, kMenus, kMenuNames, 3,
                        "remake look menus windows icons 2d hud battle tattle title screen place names banners custom");
  portSettingsSetBelow(kMenus, belowMenus);
  addPieces(kMenuPieces, kMenuPieceCount, kMenusLabel, always);

  sRooms = portSettingsDeclare(kRooms, kOff, 0, 4);
  sLight = portSettingsDeclare("remake_r_light", 0, 0, 2);
  // (while stashed, labs.h PORT_REMAKE_ROOMS 0: the keys only, no rows)
  if (!roomsStashed()) {
  portSettingsAddChoice("Graphics", kRoomsLabel,
                        "The remake's rooms too: its maps, battle stages, objects, lighting and cameras. On, lighter "
                        "skips its costliest light for older PCs. Turns on Remake characters. From the next room.",
                        0, kRooms, kCharsNames, 5,
                        "remake look rooms maps stages battle objects blocks pipes lighting shadows fog camera auto "
                        "lighter custom performance");
  }
  addPieces(kRoomPieces, kRoomPieceCount, kRoomsLabel, roomsCustom, !roomsStashed());
  static const char* const kLight[] = {"Full", "Lighter", "Off"};
  if (!roomsStashed()) {
  portSettingsAddChoice("Graphics", "Lighting",
                        "Lighter skips the sun's shadow maps and cheapens the light; Off keeps the room's base light.",
                        0, "remake_r_light", kLight, 3, "remake lighting light deferred lamps performance");
  portSettingsSetShown("remake_r_light", roomsCustom);
  portSettingsSetInsideOnly("Lighting", kRoomsLabel);
  }

  // the icons' own set apart from the HUD's, battle's and Tattle's (remake_icons.cpp reads it)
  portSettingsDeclare("texture_remake_icon_set", 1, 0, 1);
  sAutoGpu = portSettingsDeclare("remake_auto_gpu", 0, 0, 0x7fffffff);
  sAutoChars = portSettingsDeclare("remake_auto_chars", 0, 0, kBasic);
  sAutoRooms = portSettingsDeclare("remake_auto_rooms", 0, 0, kAutoOff);
  portSettingsAddOverlay(watch, nullptr);
  return true;
}();

// the old numbers (0 off, 1 on, 2 on, lighter) to the new list
int fromOld(int v) { return v <= 0 ? kOff : v == 1 ? kOn : kLighter; }

} // namespace

extern "C" int portRemakeLookOn(void) {
  return charsLevel() != kOff || roomsLevel() != kOff || at(sMenus, 1) != 0;
}

extern "C" const char* portRemakeLookWhyLocked(const int* value) {
  bool piece = value != nullptr && value == sDetail;
  for (const Piece& p : kCharPieces) {
    piece = piece || (value != nullptr && value == p.value);
  }
  for (const Piece& p : kMenuPieces) {
    piece = piece || (value != nullptr && value == p.value);
  }
  if (value != nullptr && (value == sChars || value == sRooms || value == sMenus || piece) && !linked()) {
    return "Needs your own remake: link it under Your games.";
  }
  return nullptr;
}

extern "C" void portRemakeLookCarryOver(void) {
  // (the steps below up to the levels' are in the old numbers: 0 off, 1 on, 2 on, lighter)
  // a settings.txt from before 0.6.0's one switch: on when any part was on there (the models and maps on by their old
  // default, with a remake linked); the parts' own lines back to their defaults, so no mix is left
  const char* const kOldParts[] = {"remake_models_on",      "texture_remake_icons",  "texture_remake_ui",
                                   "texture_remake_hud",    "texture_remake_battle", "texture_remake_tattle",
                                   "remake_place_names",    "remake_maps_on"};
  const bool beforeOneSwitch = portSettingsUpgradeOnce("remake_look_060", portSettingsFileFound()) != 0;
  if (beforeOneSwitch) {
    if (!portSettingsExtraWasSet(kKey)) {
      bool on = linked() && (valueOf("remake_models_on", 1) != 0 || valueOf("remake_maps_on", 1) != 0);
      for (const char* k : {"texture_remake_icons", "texture_remake_ui", "remake_place_names"}) {
        on = on || (portSettingsExtraWasSet(k) && valueOf(k, 0) != 0);
      }
      // (Remake look quality's Light chosen: On, lighter; High and Balanced: On, Auto picking per device)
      const bool lighter = on && portSettingsExtraWasSet("remake_quality") && valueOf("remake_quality", 0) == 3;
      if (on || linked()) { // (not linked: left at its default, for when a remake is linked)
        portSettingsExtraSet(kKey, lighter ? "2" : on ? "1" : "0");
      }
      std::printf("[remake look] from the settings before it: %s\n", lighter ? "on, lighter" : on ? "on" : "off");
      std::fflush(stdout);
    }
    for (const char* k : kOldParts) {
      if (portSettingsRunOverride(k) == nullptr && portSettingsExtraWasSet(k)) {
        portSettingsExtraToDefault(k);
      }
    }
    if (portSettingsRunOverride("remake_quality") == nullptr && portSettingsExtraWasSet("remake_quality")) {
      portSettingsExtraToDefault("remake_quality");
    }
  }
  // the two-row split, for a settings.txt from before it: its one Remake look on -> the rooms on too, so nothing a
  // player saw changes; the one switch left at its old default, off (no line) -> off, as it was
  if (portSettingsUpgradeOnce("remake_rooms_060", portSettingsFileFound()) && !portSettingsExtraWasSet(kRooms)) {
    if (portSettingsExtraWasSet(kKey) && valueOf(kKey, 0) != 0) {
      portSettingsExtraSet(kRooms, "1");
      std::printf("[remake look] from the one switch before the split: characters and menus and rooms on\n");
    } else if (!beforeOneSwitch && !portSettingsExtraWasSet(kKey) && portSettingsRunOverride(kKey) == nullptr) {
      portSettingsExtraSet(kKey, "0");
      std::printf("[remake look] from the one switch before the split: off, kept off\n");
    }
    std::fflush(stdout);
  }
  // this split (three rows, Auto and Custom), for a settings.txt from before it: the old numbers to the new lists
  // (On stays On, On, lighter stays On, lighter: no player loses their setup); Remake menus as the old row was (it
  // was "characters and menus"): off with it off. A row at its old default (no line) takes the new default, Auto
  if (portSettingsUpgradeOnce("remake_levels_060", portSettingsFileFound())) {
    const bool lookSet = portSettingsExtraWasSet(kKey);
    const int look = valueOf(kKey, 1);
    if (lookSet) {
      portSettingsExtraSet(kKey, std::to_string(fromOld(look)).c_str());
    }
    if (lookSet && look == 0 && !portSettingsExtraWasSet(kMenus)) {
      portSettingsExtraSet(kMenus, "0");
    }
    if (portSettingsExtraWasSet(kRooms)) {
      portSettingsExtraSet(kRooms, std::to_string(fromOld(valueOf(kRooms, 0) != 0 ? 1 : 0)).c_str());
    }
    std::printf("[remake look] from the two rows before the split: characters %s, menus %s, rooms %s\n",
                levelName(at(sChars)), at(sMenus, 1) ? "on" : "off", levelName(at(sRooms)));
    std::fflush(stdout);
  }
  // the run's own values ($TTYD_SET_remake_look, _remake_rooms) in the old numbers, as the test rows were written
  // ($TTYD_REMAKE_LEVELS=new: the new ones); the old look alone also sets the menus and the rooms, as before
  const char* levels = std::getenv("TTYD_REMAKE_LEVELS");
  const bool oldNumbers = levels == nullptr || std::strcmp(levels, "new") != 0;
  if (const char* v = portSettingsRunOverride(kKey); v != nullptr && oldNumbers) {
    portSettingsExtraHoldRun(kKey, fromOld(std::atoi(v)));
    if (portSettingsRunOverride(kMenus) == nullptr && !portSettingsExtraWasSet(kMenus)) {
      portSettingsExtraHoldRun(kMenus, std::atoi(v) != 0 ? 1 : 0);
    }
    if (portSettingsRunOverride(kRooms) == nullptr && !portSettingsExtraWasSet(kRooms)) {
      portSettingsExtraHoldRun(kRooms, std::atoi(v) != 0 ? kOn : kOff);
    }
  }
  if (const char* v = portSettingsRunOverride(kRooms); v != nullptr && oldNumbers) {
    portSettingsExtraHoldRun(kRooms, fromOld(std::atoi(v) != 0 ? 1 : 0));
  }
  // the parts' old names for the rows, for this run ($TTYD_SET_remake_look and _remake_rooms win): models and icons
  // the characters (and menus), maps the rooms (and so the characters)
  if (portSettingsRunOverride(kKey) == nullptr) {
    for (const char* alias : {"TTYD_SET_remake_models", "TTYD_SET_remake_maps", "TTYD_SET_remake_icons"}) {
      const char* v = std::getenv(alias);
      if (v != nullptr && v[0] != '\0') {
        portSettingsExtraHoldRun(kKey, std::atoi(v) != 0 ? kOn : kOff);
        if (std::atoi(v) != 0) {
          break;
        }
      }
    }
  }
  if (portSettingsRunOverride(kRooms) == nullptr) {
    if (const char* v = std::getenv("TTYD_SET_remake_maps"); v != nullptr && v[0] != '\0') {
      portSettingsExtraHoldRun(kRooms, std::atoi(v) != 0 ? kOn : kOff);
    }
  }
  // Remake rooms stashed (labs.h): off whatever the file, an old upgrade above or the run said, written back Off
  if (roomsStashed()) {
    if (at(sRooms) != kOff) {
      std::printf("[remake look] Remake rooms is not in this build: off\n");
      std::fflush(stdout);
    }
    if (portSettingsFind(kRooms) != nullptr) {
      portSettingsExtraHoldRun(kRooms, kOff);
    }
    if (sRooms != nullptr) {
      *sRooms = kOff;
    }
  }
  sHash = rowsHash();
  holdParts(false);
}
