// The code-mod host (port/include/port/mod_host.h): hook slots, the API a
// mod gets and its services, and loading mods' libraries.
//
// Two APIs. The stable one (tools/mod_sdk/include/papercut_mod_api.h, API 2
// and up; docs/MOD_SDK.md): function tables and events, no game structs, so
// one library runs on every game version and every later release. Its game
// side (the state it reads and writes, the hooks behind some events) is
// port/src/aurora/mod_sdk_game_aurora.c. The old one (ttyd_mod.h, API 1:
// built against the game's own headers, a library per version) still loads
// in this release, with a deprecation note, and goes in the next.
//
// Versions: a stable-API mod exports papercut_mod_api_version, the API it
// needs. A game with that API or a newer one (down to kOldestApi) runs it; a
// mod that needs a newer API than the game's is refused with a plain message.
// The tables only grow, each starting with its size, so a mod built for API N
// runs on N+1 unchanged.
//
// Hooks: each hookable game function (port/mods/hooks.spec) dispatches
// through portHookSlots (port/include/port/hook_slot.h). The host's own
// hooks come first (frames on marioStMain, shops on evt_shop_setup, battles
// on Btl_UnitSetup), then the mods' in their order. A mod's code can't be
// unloaded: turning one off or on takes effect at the next start.
#include "port/file_pc.h"
#include "port/hook_slot.h"
#include "port/registry_full.h"
#include "port/hook_list.h"
#include "port/layout.h"
#include "port/lua_mods.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/tr.h"
#include "../archipelago/ttyd_ap.h"
#include "evt_asm.h"
#include "papercut_mod_api.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <array>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <memory>
#include <utility>
#include <string>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

// The oldest stable API this game still runs (a mod needing less is refused:
// it would miss what it expects). Raise it only when a release drops one, and
// say so in the release notes.
constexpr uint32_t kOldestApi = 2;
// The old API's number (ttyd_mod.h): loaded, with a note, until the next release.
constexpr int kOldApi = 1;
// The old API's headers' layout (ttyd_mod.h's TTYD_MOD_API_VERSION, which its TTYD_MOD_ENTRY exports as
// ttyd_mod_api_version): a library built against other headers (0.6.0's had none: 1) reads the game's structs at the
// wrong offsets, so it is refused before any of its code runs, its name in the notice
constexpr int kOldLayout = 2;
extern "C" void portSaveStateNoticeMade(const char* shown, const char* english); // (port/savestate.h: game types)
static std::string sRefusedEnglish; // the mods refused so (their ids), told once in the game
static int sRefusedWait = 0;        // (frames into the game before the notice: past the start's own)

// The old mod API as the game provides it: ttyd_mod.h's struct, declared here
// without the game's headers (the same layout: every member a pointer or int).
struct ModApi {
  int version;
  const char* gameId;
  const char* modId;
  const char* dataDir;
  void (*log)(const char* fmt, ...);
  int (*hookPre)(int slot, void* fn);
  int (*hookPost)(int slot, void* fn);
  int (*hookReplace)(int slot, void* fn);
  void* (*original)(int slot);
  void (*onFrame)(void (*fn)(void*), void* user);
  void (*onFrameEnd)(void (*fn)(void*), void* user);
  void (*onDraw)(void (*fn)(void*), void* user);
  void (*drawText)(float x, float y, float size, unsigned int rgba, const char* text);
  void (*drawRect)(float x, float y, float w, float h, unsigned int rgba);
  void (*setMessage)(const char* tag, const char* text);
  void (*onArea)(void (*fn)(void*, const char*, int), void* user);
  void (*onShop)(void (*fn)(void*, const char*, void*, int), void* user);
  void (*onBattleStart)(void (*fn)(void*, void*), void* user);
  int (*optionInt)(const char* key, int fallback);
  void* (*find)(const char* name);
};

using ModInit = int (*)(const ModApi*);
using PcModInit = int (*)(const PcModHost*);
using PcModVersion = uint32_t (*)(void);

#define PORT_HOOK_FILE(file) extern "C" void portHookInit_##file(void);
PORT_HOOK_FILES
#undef PORT_HOOK_FILE

extern "C" {
PortHookSlot portHookSlots[PORT_HOOK_COUNT];
}

// Mods built into the game (TTYD_BUILTIN_MODS): port/src/aurora/builtin_mods_gen.c.
// One of init (the old API) or pcInit and pcVersion (the stable one) is set.
extern "C" {
struct PortBuiltinMod {
  const char* id;
  ModInit init;
  const char* json;
  PcModInit pcInit;
  PcModVersion pcVersion;
};
extern const PortBuiltinMod portBuiltinMods[];
extern const int portBuiltinModCount;
}

namespace {

template <typename Fn>
struct Callback {
  Fn fn;
  void* user;
};

struct Running {
  std::string id;
  std::string dataDir;
  int index = 0;
  int api = 0;     // kOldApi, or the stable API it was built for
  ModApi oldApi{}; // (the old API's)
  PcModHost host{};
  bool failed = false; // its init failed: what it registered was taken out, and it can't add more
};

std::vector<std::unique_ptr<Running>> sRunning;
std::vector<Callback<void (*)(void*)>> sFrame, sFrameEnd, sDraw;
std::vector<Callback<void (*)(void*, const char*, int)>> sArea;
std::vector<Callback<void (*)(void*, const char*, void*, int)>> sShop;
std::vector<Callback<void (*)(void*, void*)>> sBattle;
std::vector<int> sReplacedBy(PORT_HOOK_COUNT, -1);
PortLayout sLayout;
bool sLayoutValid;

// The stable API's mods' event tables (each a copy, the game's own size, the
// tail past the mod's left NULL), in the mods' order.
struct Events {
  int mod;
  PcModEvents ev;
};
std::vector<Events> sEvents;
bool sWantMaps, sWantMessages, sWantDraw;
std::string sMap; // the room the map events last told of

// log and optionInt need their mod also when called from a hook, where no
// callback scope says which: each running mod gets its own pair, bound to
// its index (up to kMaxCode mods with code).
constexpr int kMaxCode = 32;

template <int N>
void logAt(const char* fmt, ...) {
  char text[1024];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(text, sizeof(text), fmt, ap);
  va_end(ap);
  SDL_Log("[%s] %s", N < int(sRunning.size()) ? sRunning[N]->id.c_str() : "mod", text);
}

template <int N>
int optionAt(const char* key, int fallback) {
  return N < int(sRunning.size()) && key != nullptr ? portModsOptionInt(sRunning[N]->id.c_str(), key, fallback)
                                                     : fallback;
}

template <int... N>
constexpr auto logTable(std::integer_sequence<int, N...>) {
  return std::array<void (*)(const char*, ...), sizeof...(N)>{logAt<N>...};
}
template <int... N>
constexpr auto optionTable(std::integer_sequence<int, N...>) {
  return std::array<int (*)(const char*, int), sizeof...(N)>{optionAt<N>...};
}
constexpr auto kLog = logTable(std::make_integer_sequence<int, kMaxCode>{});
constexpr auto kOption = optionTable(std::make_integer_sequence<int, kMaxCode>{});

int addHook(int kind, int slot, void* fn) {
  if (slot < 0 || slot >= PORT_HOOK_COUNT || fn == nullptr) {
    return -1;
  }
  PortHookSlot& s = portHookSlots[slot];
  if (s.body == nullptr) {
    SDL_Log("mods: hook slot %d is no longer used (its function left the list)", slot);
    return -1;
  }
  if (kind == 0 || kind == 1) {
    int& count = kind == 0 ? s.preCount : s.postCount;
    if (count >= PORT_HOOK_MAX) {
      // (said out loud: a feature whose hook is dropped here silently never runs; 0.5.0's
      // marioStMain after-hooks once passed the old 16, and the title menu's, versus' and the
      // story tests' frame hooks were lost)
      SDL_Log("mods: hook slot %d is full (%d %s-hooks): one more is not added", slot, PORT_HOOK_MAX,
              kind == 0 ? "before" : "after");
      return -1;
    }
    (kind == 0 ? s.pre : s.post)[count++] = fn;
  } else {
    if (s.replace != nullptr) {
      return -1; // a mod earlier in the order replaced it
    }
    s.replace = fn;
  }
  s.active = 1;
  return 0;
}

// Which mod took which slot (the mod manager's hooks and conflicts): each
// running mod gets its own hook functions, bound to its index, as log does.
struct HookUse {
  int mod, slot, kind;
  void* fn;
};
std::vector<HookUse> sHookUses;
const char* sSlotNames[PORT_HOOK_COUNT];

int slotOf(const char* name) {
  if (name == nullptr) {
    return -1;
  }
  for (int i = 0; i < PORT_HOOK_COUNT; i++) {
    if (sSlotNames[i] != nullptr && strcmp(sSlotNames[i], name) == 0) {
      return i;
    }
  }
  return -1;
}

int useHook(int mod, int kind, int slot, void* fn) {
  if (mod < int(sRunning.size()) && sRunning[size_t(mod)]->failed) {
    return -1; // (a mod whose init failed: nothing of it runs)
  }
  const int r = addHook(kind, slot, fn);
  if (r != 0 && kind == 2 && slot >= 0 && slot < PORT_HOOK_COUNT) {
    SDL_Log("mods: hook slot %d is already replaced by another mod", slot);
  }
  if (r == 0) {
    sHookUses.push_back({mod, slot, kind, fn});
  }
  return r;
}

template <int N>
int hookPreAt(int slot, void* fn) {
  return useHook(N, 0, slot, fn);
}
template <int N>
int hookPostAt(int slot, void* fn) {
  return useHook(N, 1, slot, fn);
}
template <int N>
int hookReplaceAt(int slot, void* fn) {
  return useHook(N, 2, slot, fn);
}
template <int... N>
constexpr auto hookTable(std::integer_sequence<int, N...>) {
  using Fn = int (*)(int, void*);
  return std::array<std::array<Fn, 3>, sizeof...(N)>{std::array<Fn, 3>{hookPreAt<N>, hookPostAt<N>, hookReplaceAt<N>}...};
}
constexpr auto kHook = hookTable(std::make_integer_sequence<int, kMaxCode>{});
void* apiOriginal(int slot) { return slot >= 0 && slot < PORT_HOOK_COUNT ? portHookSlots[slot].body : nullptr; }

void apiOnFrame(void (*fn)(void*), void* user) { sFrame.push_back({fn, user}); }
void apiOnFrameEnd(void (*fn)(void*), void* user) { sFrameEnd.push_back({fn, user}); }
void apiOnDraw(void (*fn)(void*), void* user) { sDraw.push_back({fn, user}); }
void apiOnArea(void (*fn)(void*, const char*, int), void* user) { sArea.push_back({fn, user}); }
void apiOnShop(void (*fn)(void*, const char*, void*, int), void* user) { sShop.push_back({fn, user}); }
void apiOnBattle(void (*fn)(void*, void*), void* user) { sBattle.push_back({fn, user}); }

// Game coordinates (640x480) to the window's, over the picture.
ImVec2 toScreen(float x, float y) {
  if (!sLayoutValid) {
    return ImVec2(x, y);
  }
  return ImVec2(sLayout.picX + x * sLayout.picW / 640.0f, sLayout.picY + y * sLayout.picH / 480.0f);
}

ImU32 color(unsigned int rgba) {
  return IM_COL32((rgba >> 24) & 0xFF, (rgba >> 16) & 0xFF, (rgba >> 8) & 0xFF, rgba & 0xFF);
}

} // namespace

// the game's look for mods' drawing, set by port/settings/features/game_look.cpp once it can draw it (the font
// and frame are read from the disc): mods' text and boxes as the game's, not Dear ImGui's debug font and square
// boxes (UI style sweep, u12_s4)
extern "C" int (*gPortModGameText)(void* dl, float x, float y, float px, unsigned int rgba, const char* text);
extern "C" int (*gPortModGameBox)(void* dl, float x0, float y0, float x1, float y1, unsigned int rgba, float curve);

namespace {

void apiDrawText(float x, float y, float size, unsigned int rgba, const char* text) {
  if (text == nullptr || ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  const float scale = sLayoutValid ? sLayout.picH / 480.0f : 1.0f;
  const ImVec2 at = toScreen(x, y);
  if (gPortModGameText != nullptr &&
      gPortModGameText(ImGui::GetBackgroundDrawList(), at.x, at.y, size * scale, rgba, text)) {
    return;
  }
  ImGui::GetBackgroundDrawList()->AddText(ImGui::GetFont(), size * scale, at, color(rgba), text);
}

void apiDrawRect(float x, float y, float w, float h, unsigned int rgba) {
  if (ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  const float scale = sLayoutValid ? sLayout.picH / 480.0f : 1.0f;
  const ImVec2 a = toScreen(x, y), b = toScreen(x + w, y + h);
  if (gPortModGameBox != nullptr && gPortModGameBox(ImGui::GetBackgroundDrawList(), a.x, a.y, b.x, b.y, rgba,
                                                    (std::min)(10.0f * scale, (std::min)(b.x - a.x, b.y - a.y) * 0.5f))) {
    return;
  }
  ImGui::GetBackgroundDrawList()->AddRectFilled(a, b, color(rgba), 6.0f * scale);
}

void apiSetMessage(const char* tag, const char* text) { portModsSetModMessage(tag, text); } // (a mod's: the budget)

void* apiFind(const char* name) {
  if (name == nullptr) {
    return nullptr;
  }
#ifdef _WIN32
  // the game executable's exports (CMakeLists.txt: every game symbol)
  return reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(nullptr), name));
#else
  return dlsym(RTLD_DEFAULT, name);
#endif
}

template <typename List, typename... Args>
void fire(List& list, Args... args) {
  for (auto& c : list) {
    c.fn(c.user, args...);
  }
}

// --- the stable API (papercut_mod_api.h) ---

Running* self(const PcModHost* host) { return host != nullptr ? static_cast<Running*>(host->reserved) : nullptr; }

void pcLog(const PcModHost* host, const char* fmt, ...) {
  char text[1024];
  if (fmt == nullptr) {
    return;
  }
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(text, sizeof(text), fmt, ap);
  va_end(ap);
  const Running* r = self(host);
  SDL_Log("[%s] %s", r != nullptr ? r->id.c_str() : "mod", text);
}

void installMessageHook();

int pcSetEvents(const PcModHost* host, const PcModEvents* events) {
  Running* r = self(host);
  if (r == nullptr || r->failed || events == nullptr || events->size < offsetof(PcModEvents, user) ||
      events->size > 65536) {
    return -1;
  }
  Events e{r->index, PcModEvents{}};
  std::memcpy(&e.ev, events, std::min<size_t>(events->size, sizeof(PcModEvents)));
  e.ev.size = sizeof(PcModEvents);
  sWantMaps = sWantMaps || e.ev.mapLoad != nullptr || e.ev.mapUnload != nullptr;
  sWantDraw = sWantDraw || e.ev.renderOverlay != nullptr;
  if (e.ev.messageLookup != nullptr && !sWantMessages) {
    sWantMessages = true;
    installMessageHook(); // (msgSearch is called often: its hook only once a mod asks)
  }
  sEvents.push_back(e);
  return 0;
}

int pcSetMessage(const PcModHost* host, const char* tag, const char* text) {
  return self(host) != nullptr && tag != nullptr ? portModsSetModMessage(tag, text) : 0;
}

void pcDrawText(const PcModHost*, float x, float y, float size, uint32_t rgba, const char* text) {
  apiDrawText(x, y, size, rgba, text);
}
void pcDrawRect(const PcModHost*, float x, float y, float w, float h, uint32_t rgba) {
  apiDrawRect(x, y, w, h, rgba);
}

int pcReady(const PcModHost*) { return portModGameReady(); }
int pcStat(const PcModHost*, int stat) { return portModGameStat(stat); }
int pcSetStat(const PcModHost*, int stat, int value) { return portModGameSetStat(stat, value); }

// A name of the game's headers' constants ("ITEM_MUSHROOM"), with its prefix checked, in [lo, hi), or -1.
int constantIn(const char* name, const char* prefix, long long lo, long long hi) {
  long long v = 0;
  if (name == nullptr || strncmp(name, prefix, strlen(prefix)) != 0 || !port_evt::constantValue(name, v) ||
      v < lo || v >= hi) {
    return -1;
  }
  return int(v);
}

int pcItemId(const PcModHost*, const char* name) { return constantIn(name, "ITEM_", 1, 0x10000); }
int pcItemCount(const PcModHost*, int item) { return portModGameItemCount(item); }
int pcItemGive(const PcModHost*, int item) { return portModGameItemGive(item); }
int pcItemTake(const PcModHost*, int item) { return portModGameItemTake(item); }
int pcStory(const PcModHost*) { return portModGameWord(0); }
int pcSetStory(const PcModHost*, int value) { return portModGameSetWord(0, value); }
int pcFlagId(const PcModHost*, const char* name) { return constantIn(name, "GSWF_", 0, 8192); }
int pcFlag(const PcModHost*, int id) { return portModGameFlag(id); }
int pcSetFlag(const PcModHost*, int id, int on) { return portModGameSetFlag(id, on); }
int pcWordId(const PcModHost*, const char* name) { return constantIn(name, "GSW_", 0, 2048); }
int pcWord(const PcModHost*, int id) { return portModGameWord(id); }
int pcSetWord(const PcModHost*, int id, int value) { return portModGameSetWord(id, value); }
int pcPosition(const PcModHost*, float xyz[3]) { return portModGamePosition(xyz); }
int pcSetPosition(const PcModHost*, float x, float y, float z) { return portModGameSetPosition(x, y, z); }
const char* pcMap(const PcModHost*) { return portModGameMap(); }
const char* pcArea(const PcModHost*) { return portModGameArea(); }
int pcInBattle(const PcModHost*) { return portModGameInBattle(); }

int pcAddBool(const PcModHost* host, const char* key, const char* label, int fallback) {
  const Running* r = self(host);
  return r != nullptr ? portModsAddCodeOption(r->id.c_str(), key, label, PORT_MOD_OPTION_BOOL, 0, 1, fallback != 0,
                                              nullptr, 0)
                      : -1;
}
int pcAddInt(const PcModHost* host, const char* key, const char* label, int min, int max, int fallback) {
  const Running* r = self(host);
  return r != nullptr ? portModsAddCodeOption(r->id.c_str(), key, label, PORT_MOD_OPTION_INT, min, max, fallback,
                                              nullptr, 0)
                      : -1;
}
int pcAddChoice(const PcModHost* host, const char* key, const char* label, const char* const* choices, int count,
                int fallback) {
  const Running* r = self(host);
  return r != nullptr ? portModsAddCodeOption(r->id.c_str(), key, label, PORT_MOD_OPTION_CHOICE, 0, 0, fallback,
                                              choices, count)
                      : -1;
}
int pcGet(const PcModHost* host, const char* key, int fallback) {
  const Running* r = self(host);
  return r != nullptr && key != nullptr ? portModsOptionInt(r->id.c_str(), key, fallback) : fallback;
}

void* pcFind(const PcModHost*, const char* name) { return apiFind(name); }
int pcHook(const PcModHost* host, int kind, const char* function, void* fn) {
  const Running* r = self(host);
  const int slot = slotOf(function);
  if (r == nullptr || slot < 0) {
    if (r != nullptr) {
      SDL_Log("[%s] no hook on %s: not a hookable function", r->id.c_str(), function != nullptr ? function : "(null)");
    }
    return -1;
  }
  return useHook(r->index, kind, slot, fn);
}
int pcHookPre(const PcModHost* host, const char* function, void* fn) { return pcHook(host, 0, function, fn); }
int pcHookPost(const PcModHost* host, const char* function, void* fn) { return pcHook(host, 1, function, fn); }
int pcHookReplace(const PcModHost* host, const char* function, void* fn) { return pcHook(host, 2, function, fn); }
void* pcOriginal(const PcModHost*, const char* function) { return apiOriginal(slotOf(function)); }

// The tables, in the header's order (they only grow: new ones at the end).
const PcModCoreApi kCore = {sizeof(PcModCoreApi), pcLog, pcSetEvents, pcSetMessage};
const PcModDrawApi kDraw = {sizeof(PcModDrawApi), pcDrawText, pcDrawRect};
const PcModGameApi kGame = {sizeof(PcModGameApi), pcReady,   pcStat,     pcSetStat, pcItemId,   pcItemCount,
                            pcItemGive,           pcItemTake, pcStory,   pcSetStory, pcFlagId,  pcFlag,
                            pcSetFlag,            pcWordId,  pcWord,     pcSetWord, pcPosition, pcSetPosition,
                            pcMap,                pcArea,    pcInBattle};
const PcModSettingsApi kSettings = {sizeof(PcModSettingsApi), pcAddBool, pcAddInt, pcAddChoice, pcGet};
const PcModAdvancedApi kAdvanced = {sizeof(PcModAdvancedApi), pcFind, pcHookPre, pcHookPost, pcHookReplace,
                                    pcOriginal};

// The stable API's events, to each mod's table in the mods' order.
template <typename Fn, typename... Args>
void fireEvents(Fn PcModEvents::*field, Args... args) {
  for (const Events& e : sEvents) {
    if (e.ev.*field != nullptr) {
      (e.ev.*field)(e.ev.user, args...);
    }
  }
}

// msgSearch(tag)'s post hook (const char* msgSearch(const char*)): the first
// mod with a text for the tag gives it, in the game's encoding.
void messagePost(const char** result, const char* tag) {
  if (tag == nullptr) {
    return;
  }
  for (const Events& e : sEvents) {
    if (e.ev.messageLookup != nullptr) {
      if (const char* text = e.ev.messageLookup(e.ev.user, tag); text != nullptr) {
        *result = portModsGameText(text);
        return;
      }
    }
  }
}

void installMessageHook() {
  const int slot = slotOf("msgSearch");
  if (slot < 0 || addHook(1, slot, reinterpret_cast<void*>(messagePost)) != 0) {
    SDL_Log("mods: the message lookup event can't be hooked");
  }
}

// The room changed (each game frame): the map events.
void mapEvents() {
  const char* now = portModGameMap();
  const std::string map(now, strnlen(now, 16));
  if (map == sMap) {
    return;
  }
  if (!sMap.empty()) {
    fireEvents(&PcModEvents::mapUnload, sMap.c_str());
  }
  sMap = map;
  if (!sMap.empty()) {
    fireEvents(&PcModEvents::mapLoad, sMap.c_str());
  }
}

// The host's hooks on marioStMain (void(void): pre is int(void), post
// void(void)): the mods' frame callbacks.
#ifdef PORT_HOOK_PROFILE
// A build with -DPORT_HOOK_PROFILE=1 (tools/port/gen_hooks.py): each slot's
// calls per frame, to $TTYD_HOOK_PROFILE every 600 frames, the most first.
void profileFrame() {
  static unsigned frames;
  const char* path = getenv("TTYD_HOOK_PROFILE");
  if (path == nullptr || ++frames % 600 != 0) {
    return;
  }
  std::vector<std::pair<unsigned, int>> counts;
  for (int i = 0; i < PORT_HOOK_COUNT; i++) {
    if (portHookSlots[i].calls != 0) {
      counts.push_back({portHookSlots[i].calls, i});
    }
  }
  std::sort(counts.rbegin(), counts.rend());
  if (FILE* f = portFopen(path, "w")) {
    fprintf(f, "# calls per frame over %u frames\n", frames);
    for (const auto& [calls, slot] : counts) {
      fprintf(f, "%10.2f %s\n", double(calls) / frames, sSlotNames[slot] != nullptr ? sSlotNames[slot] : "?");
    }
    fclose(f);
  }
}
#endif

int framePreHook() {
#ifdef PORT_HOOK_PROFILE
  profileFrame();
#endif
  if (!sRefusedEnglish.empty() && ++sRefusedWait == 300) { // (about 5 seconds in: past the start's own notices)
    const std::string english =
        "Code mods not started, built for another Paper Cut: " + sRefusedEnglish + ". The Mods tab says more.";
    const char* shown = portTrf("Code mods not started, built for another Paper Cut: %s. The Mods tab says more.",
                                sRefusedEnglish.c_str());
    portSaveStateNoticeMade(shown, english.c_str());
    sRefusedEnglish.clear();
  }
  portApFrame(); // an Archipelago session's sync
  fire(sFrame);
  if (!sEvents.empty()) {
    if (sWantMaps) {
      mapEvents();
    }
    fireEvents(&PcModEvents::frame);
  }
  return 0;
}
void framePost() {
  fire(sFrameEnd);
  fireEvents(&PcModEvents::frameEnd);
}

// The host's own drawing (a function-local list: features add theirs from
// their static initializers, before this file's statics may exist).
std::vector<Callback<void (*)(void*)>>& hostDraw() {
  static std::vector<Callback<void (*)(void*)>> list;
  return list;
}

// How much was registered before a mod's init, to take its part out again
// if the init fails (its hooks in sHookUses from there, the callbacks past
// these sizes: init runs on the main thread, so they are all its own).
struct Registered {
  size_t hooks, frame, frameEnd, draw, area, shop, battle, events;
};

Registered registered() {
  return {sHookUses.size(), sFrame.size(), sFrameEnd.size(), sDraw.size(), sArea.size(), sShop.size(),
          sBattle.size(),   sEvents.size()};
}

void removeHook(const HookUse& u) {
  PortHookSlot& s = portHookSlots[u.slot];
  if (u.kind == 0 || u.kind == 1) {
    int& count = u.kind == 0 ? s.preCount : s.postCount;
    void** list = u.kind == 0 ? s.pre : s.post;
    for (int i = count - 1; i >= 0; i--) {
      if (list[i] == u.fn) {
        std::memmove(&list[i], &list[i + 1], sizeof(list[0]) * size_t(count - i - 1));
        list[--count] = nullptr;
        break;
      }
    }
  } else if (s.replace == u.fn) {
    s.replace = nullptr;
  }
  s.active = s.preCount > 0 || s.postCount > 0 || s.replace != nullptr;
}

void rollBack(const Registered& at, int mod) {
  for (size_t i = sHookUses.size(); i > at.hooks; i--) {
    if (sHookUses[i - 1].mod == mod) {
      removeHook(sHookUses[i - 1]);
    }
  }
  sHookUses.resize(at.hooks);
  sFrame.resize(at.frame);
  sFrameEnd.resize(at.frameEnd);
  sDraw.resize(at.draw);
  sArea.resize(at.area);
  sShop.resize(at.shop);
  sBattle.resize(at.battle);
  sEvents.resize(at.events);
}

// A mod's code started: the old API (init) or the stable one (pcInit, built
// for API pcApi), already checked.
Running* start(const char* modId, const char* dataDir, ModInit init, PcModInit pcInit, uint32_t pcApi,
               std::string& why) {
  if (sRunning.size() >= kMaxCode) {
    why = "is past the most mods with code at once (" + std::to_string(kMaxCode) + ")";
    return nullptr;
  }
  auto r = std::make_unique<Running>();
  r->id = modId;
  r->dataDir = dataDir;
  r->index = int(sRunning.size());
  SDL_CreateDirectory(dataDir);
  if (pcInit != nullptr) {
    r->api = int(pcApi);
    PcModHost& h = r->host;
    h.size = sizeof(PcModHost);
    h.apiVersion = PCMOD_API_VERSION;
    h.gameId = PORT_GAME_ID;
    h.modId = r->id.c_str();
    h.dataDir = r->dataDir.c_str();
    h.core = &kCore;
    h.draw = &kDraw;
    h.game = &kGame;
    h.settings = &kSettings;
    h.advanced = &kAdvanced;
    h.reserved = r.get();
  } else {
    r->api = kOldApi;
    ModApi& a = r->oldApi;
    a.version = kOldLayout;
    a.gameId = PORT_GAME_ID;
    a.modId = r->id.c_str();
    a.dataDir = r->dataDir.c_str();
    a.log = kLog[sRunning.size()];
    a.hookPre = kHook[sRunning.size()][0];
    a.hookPost = kHook[sRunning.size()][1];
    a.hookReplace = kHook[sRunning.size()][2];
    a.original = apiOriginal;
    a.onFrame = apiOnFrame;
    a.onFrameEnd = apiOnFrameEnd;
    a.onDraw = apiOnDraw;
    a.drawText = apiDrawText;
    a.drawRect = apiDrawRect;
    a.setMessage = apiSetMessage;
    a.onArea = apiOnArea;
    a.onShop = apiOnShop;
    a.onBattleStart = apiOnBattle;
    a.optionInt = kOption[sRunning.size()];
    a.find = apiFind;
  }
  Running* raw = r.get();
  sRunning.push_back(std::move(r));
  const Registered before = registered();
  const int result = pcInit != nullptr ? pcInit(&raw->host) : init(&raw->oldApi);
  if (result != 0) {
    // what the half-started mod registered goes again: its hooks would run
    // (and hold a replace slot) though the Mods tab says it isn't running
    raw->failed = true;
    rollBack(before, int(sRunning.size()) - 1);
    why = "its code failed to start (" + std::to_string(result) + ")";
    return nullptr;
  }
  SDL_Log("mods: %s: code running (mod API %d)", modId, raw->api);
  if (raw->api == kOldApi) {
    SDL_Log("mods: %s: built for the old code-mod API (ttyd_mod.h). It runs in this release and stops loading in "
            "the next: rebuild it with the mod SDK (docs/MOD_SDK.md)",
            modId);
  }
  return raw;
}

// A stable-API mod's API, checked against the game's: "" if it may run, else why not.
std::string apiRefusal(uint32_t wanted) {
  if (wanted > PCMOD_API_VERSION) {
    return "needs a newer Paper Cut: it was built for mod API " + std::to_string(wanted) + ", and this Paper Cut has " +
           std::to_string(PCMOD_API_VERSION) + ". Update Paper Cut, or get a build of the mod made for this one";
  }
  if (wanted < kOldestApi) {
    return "was built for mod API " + std::to_string(wanted) + ", which this Paper Cut no longer runs (it runs " +
           std::to_string(kOldestApi) + " to " + std::to_string(PCMOD_API_VERSION) +
           "). Get a newer build of the mod";
  }
  return {};
}

} // namespace

extern "C" {

void portModHostInit(void) {
#define PORT_HOOK_FILE(file) portHookInit_##file();
  PORT_HOOK_FILES
#undef PORT_HOOK_FILE
#define PORT_HOOK(index, name) const int kSlot_##name = index;
  PORT_HOOK_LIST
#undef PORT_HOOK
#define PORT_HOOK(index, name) sSlotNames[index] = #name;
  PORT_HOOK_LIST
#undef PORT_HOOK
  addHook(0, kSlot_marioStMain, reinterpret_cast<void*>(framePreHook));
  addHook(1, kSlot_marioStMain, reinterpret_cast<void*>(framePost));
  portModGameInit();
}

void portModHostAddHook(int kind, int slot, void* fn) {
  // Paper Cut's own features: a hook that doesn't fit is a feature silently off (the frame slot once held
  // more than PORT_HOOK_MAX: the last ones added, the test hooks among them, never ran), so say it loudly
  if (addHook(kind, slot, fn) != 0) {
    std::fprintf(stderr, "[hooks] FULL: Paper Cut's own hook (kind %d) on slot %d not added (PORT_HOOK_MAX %d)\n",
                 kind, slot, PORT_HOOK_MAX);
    portRegistryFull("a hook slot's Paper Cut hooks (PORT_HOOK_MAX)", PORT_HOOK_MAX);
  }
}

const char* portModHostHookUse(int i, const char** slotName, int* kind) {
  if (i < 0 || i >= int(sHookUses.size())) {
    return nullptr;
  }
  const HookUse& u = sHookUses[size_t(i)];
  *slotName = sSlotNames[u.slot] != nullptr ? sSlotNames[u.slot] : "?";
  *kind = u.kind;
  return u.mod < int(sRunning.size()) ? sRunning[size_t(u.mod)]->id.c_str() : "?";
}

const char* portModHostLoadLibrary(const char* modId, const char* libPath, const char* dataDir) {
  static std::string why;
  SDL_SharedObject* lib = SDL_LoadObject(libPath);
  if (lib == nullptr) {
    why = std::string("its code can't be loaded: ") + SDL_GetError();
    return why.c_str();
  }
  // the stable API first (papercut_mod_api.h's PCMOD_ENTRY), then the old one
  const auto pcInit = reinterpret_cast<PcModInit>(SDL_LoadFunction(lib, "papercut_mod_init"));
  const auto pcVersion = reinterpret_cast<PcModVersion>(SDL_LoadFunction(lib, "papercut_mod_api_version"));
  const auto init = reinterpret_cast<ModInit>(SDL_LoadFunction(lib, "ttyd_mod_init"));
  why.clear();
  if (pcInit != nullptr || pcVersion != nullptr) {
    if (pcInit == nullptr || pcVersion == nullptr) {
      why = "its library has only half of PCMOD_ENTRY (papercut_mod_init and papercut_mod_api_version)";
      return why.c_str();
    }
    const uint32_t wanted = pcVersion();
    why = apiRefusal(wanted);
    if (!why.empty()) {
      return why.c_str(); // (the library stays loaded: harmless, and unloading code that ran nothing gains little)
    }
    return start(modId, dataDir, nullptr, pcInit, wanted, why) != nullptr ? nullptr : why.c_str();
  }
  if (init == nullptr) {
    why = "its library has no entry point (the mod SDK's PCMOD_ENTRY)";
    return why.c_str();
  }
  // the old API: only a library built against this release's headers (nothing of it runs otherwise: no crash)
  const auto layoutOf = reinterpret_cast<int (*)(void)>(SDL_LoadFunction(lib, "ttyd_mod_api_version"));
  const int layout = layoutOf != nullptr ? layoutOf() : 1;
  if (layout != kOldLayout) {
    why = std::string(modId) + " was built for " +
          (layout < kOldLayout ? "an older Paper Cut (0.6.0 or before)" : "a newer Paper Cut") +
          " and reads the game's data where it no longer is, so it wasn't started. Its maker can rebuild it with the "
          "mod SDK, which keeps working across releases";
    SDL_Log("mods: %s: refused, built against ttyd_mod.h API %d (this game's: %d)", modId, layout, kOldLayout);
    sRefusedEnglish += (sRefusedEnglish.empty() ? "" : ", ") + std::string(modId);
    sRefusedWait = 0;
    return why.c_str();
  }
  return start(modId, dataDir, init, nullptr, 0, why) != nullptr ? nullptr : why.c_str();
}

int portModHostHasBuiltin(const char* modId) {
  for (int i = 0; i < portBuiltinModCount; i++) {
    if (strcmp(portBuiltinMods[i].id, modId) == 0) {
      return 1;
    }
  }
  return 0;
}

const char* portModHostBuiltinId(int index) {
  return index >= 0 && index < portBuiltinModCount ? portBuiltinMods[index].id : nullptr;
}

const char* portModHostBuiltinJson(int index) {
  return index >= 0 && index < portBuiltinModCount ? portBuiltinMods[index].json : nullptr;
}

const char* portModHostStartBuiltin(const char* modId, const char* dataDir) {
  static std::string why;
  for (int i = 0; i < portBuiltinModCount; i++) {
    const PortBuiltinMod& b = portBuiltinMods[i];
    if (strcmp(b.id, modId) == 0) {
      why.clear();
      uint32_t wanted = 0;
      if (b.pcInit != nullptr) {
        wanted = b.pcVersion();
        why = apiRefusal(wanted);
        if (!why.empty()) {
          return why.c_str();
        }
      }
      return start(modId, dataDir, b.init, b.pcInit, wanted, why) != nullptr ? nullptr : why.c_str();
    }
  }
  return "is not built into this game";
}

int portModHostApiOf(const char* modId) {
  for (const auto& r : sRunning) {
    if (!r->failed && modId != nullptr && r->id == modId) {
      return r->api;
    }
  }
  return 0;
}

void portModHostAddDraw(void (*fn)(void*), void* user) { hostDraw().push_back({fn, user}); }

void portModHostDrawText(float x, float y, float size, unsigned int rgba, const char* text) {
  apiDrawText(x, y, size, rgba, text);
}

void portModHostDrawRect(float x, float y, float w, float h, unsigned int rgba) { apiDrawRect(x, y, w, h, rgba); }

void portModsDraw(void) {
  if (sDraw.empty() && hostDraw().empty() && !sWantDraw) {
    return;
  }
  sLayoutValid = portLayoutGet(&sLayout) != 0;
  fire(hostDraw());
  fire(sDraw);
  fireEvents(&PcModEvents::renderOverlay);
}

void portModsAreaEvent(const char* area, int entered) {
  if (entered) {
    portApAreaLinked(area); // an Archipelago seed's items, before the mods see the area
  }
  fire(sArea, area, entered);
  fireEvents(&PcModEvents::area, area, entered);
  portLuaEvent(entered ? "area_enter" : "area_leave", "s", area); // Lua mods (port/include/port/lua_mods.h)
}

void portModsShopEvent(const char* map, void* items, int count) {
  fire(sShop, map, items, count);
  if (sEvents.empty() || items == nullptr) {
    return;
  }
  // the stable API's goods: a copy of the game's, written back after each mod
  PcModShopItem goods[16];
  const int n = std::clamp(count, 0, 16);
  for (const Events& e : sEvents) {
    if (e.ev.shop == nullptr) {
      continue;
    }
    for (int i = 0; i < n; i++) {
      portModGameShopGet(items, i, &goods[i].item, &goods[i].price);
    }
    e.ev.shop(e.ev.user, map, goods, n);
    for (int i = 0; i < n; i++) {
      portModGameShopSet(items, i, goods[i].item, goods[i].price < 0 ? 0 : goods[i].price);
    }
  }
}

void portModsBattleEvent(void* battleWork) {
  fire(sBattle, battleWork);
  fireEvents(&PcModEvents::battleStart);
}

void portModsBattleEndEvent(void) { fireEvents(&PcModEvents::battleEnd); }

int portModsDamageEvent(int damage, int attackerSide, int targetSide) {
  for (const Events& e : sEvents) {
    if (e.ev.damage != nullptr) {
      damage = e.ev.damage(e.ev.user, damage, attackerSide, targetSide);
    }
  }
  return damage;
}

void portModsItemEvent(int item) { fireEvents(&PcModEvents::itemGet, item); }

} // extern "C"
