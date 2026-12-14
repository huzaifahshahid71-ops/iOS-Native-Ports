// Lua mods' host (port/include/port/lua_mods.h, docs/LUA_MODDING.md): one
// sandboxed Lua state per mod, its events, the host's part of its API (ttyd,
// hud, rules, require) and the console. The game's part (player, items,
// flags, map, battle) is port/src/aurora/lua_game_aurora.c's.
//
// The sandbox: base (without dofile, loadfile; load takes text only), string
// (without dump), table, math, utf8 and coroutine. No io, os, package or
// debug: no files, no network, no clock, no C modules. require reads the
// mod's own lua/ files. Each state has a memory cap; each call into it an
// instruction budget (a count hook): past it, every instruction errors, so a
// pcall can't swallow it. An error stops that mod alone.
//
// Online (a shared battle runs frame for frame): Lua's seeds are fixed (libs/lua/lua_port.h), its maths
// are the game's fdlibm, math.random is seeded from the mod's id, and the
// mods run only when every player's set hashes the same (the players' messages);
// see sessionFull(). Events come from the game frame (never the drawing), so
// every player's mods see the same calls in the same order.
#include "port/lua_mods.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/online_labs.h"
#include "port/path_link.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "evt_asm.h"

extern "C" {
#include "lauxlib.h"
#include "lua.h"
#include "lualib.h"
}
#include "lua_port_api.h"

extern "C" {
// the looks (port/include/port/costume.h, the game's side)
int portSkinCount(void);
const char* portSkinName(int i);
int portSkinOf(int party);
int portCostumeCount(void);
const char* portCostumeName(int i);
int portCostumeCurrent(void);
// second_player_pc.c: a notice over the picture (an English literal, translated)
void portCoopNotice(const char* english);
}
#include "port/tr.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <climits>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace {

constexpr size_t kMemoryCap = 32u << 20;   // bytes per mod
constexpr int kHookEvery = 1000;           // instructions between budget checks
constexpr long kCallBudget = 1000;         // checks per call: 1M instructions
constexpr long kMainBudget = 10000;        // its main.lua (and require): 10M
constexpr int kReloadEvery = 10;           // frames between hot-reload checks (Lua dev mode on)
constexpr size_t kConsoleLines = 300;

struct LuaMod {
  PortLuaModSpec spec;
  std::string hash;     // of spec (portLuaHashOf over just this one)
  lua_State* L = nullptr;
  size_t memory = 0;
  unsigned created = 0; // blocks its state made (their creation numbers)
  unsigned long matchSteps = 0; // pattern steps not charged to the budget yet
  long budget = 0;
  bool overBudget = false;
  int depth = 0;        // a call into it is running (events then skip it)
  int state = PORT_LUA_NONE;
  std::string error;
  std::set<std::string> events; // the events it has handlers for
  int keepSave = LUA_NOREF, keepLoad = LUA_NOREF; // ttyd.keep's (registry refs)
  // looks.set_skin / set_costume: per partner (1-7), "" their own look; nullopt the Wardrobe's
  std::array<std::optional<std::string>, 8> skins;
  std::optional<std::string> costume;
  std::vector<std::pair<std::string, int>> rules;
  // hot reload: its lua/ folder's newest change and file count
  SDL_Time newest = 0;
  int fileCount = 0;
  // Lua dev mode's reload in place: ttyd.on_reload's (registry refs), and what the last state's save gave
  // (kept through a version of the files that failed, until a running one's load takes it)
  int reloadSave = LUA_NOREF, reloadLoad = LUA_NOREF;
  std::string carried;
  bool haveCarried = false;
};

std::vector<std::unique_ptr<LuaMod>> sMods;
std::vector<PortLuaModSpec> sPending;
bool sHavePending;
std::mutex sPendingLock;
std::atomic<bool> sReloadAll{false};
std::atomic<bool> sDevMode{false}; // Lua dev mode (the Mods tab's setting, lua_console.cpp): hot reload in place
// the mods stopped by an error, for dev mode's panel on screen ("id<TAB>error" lines; the frame's, read by the page)
std::string sDevErrors;
std::mutex sDevErrorsLock;
// the last mod a dev-mode reload brought back running, and at which of sFrame's frames: its notice (under
// sDevErrorsLock; frames, not ticks: a fast test run's seconds are a few frames)
std::string sDevReloaded;
unsigned sDevReloadedAt;
std::string sHash;
unsigned sFrame;
int sDispatching; // events running (nested ones too)

// The HUD: drawn by the mods in the game frame, shown by the drawing.
struct HudItem {
  bool text;
  float x, y, w, h, size;
  unsigned rgba;
  bool shadow;
  std::string s;
};
std::vector<HudItem> sHudBuild, sHudShown;
std::mutex sHudLock;

// The console.
struct ConsoleLine {
  std::string text;
  bool error;
};
std::deque<ConsoleLine> sConsole;
std::string sLastError;
Uint64 sLastErrorAt;
std::mutex sConsoleLock;

void console(const std::string& text, bool error) {
  SDL_Log("lua: %s", text.c_str());
  std::lock_guard lock(sConsoleLock);
  // a long text a line each
  size_t at = 0;
  while (at <= text.size()) {
    size_t eol = text.find('\n', at);
    if (eol == std::string::npos) {
      eol = text.size();
    }
    sConsole.push_back({text.substr(at, eol - at), error});
    at = eol + 1;
  }
  while (sConsole.size() > kConsoleLines) {
    sConsole.pop_front();
  }
  if (error) {
    sLastError = text.substr(0, text.find('\n'));
    sLastErrorAt = SDL_GetTicks();
  }
}

uint64_t fnv(uint64_t h, const void* data, size_t size) {
  const auto* p = static_cast<const uint8_t*>(data);
  for (size_t i = 0; i < size; i++) {
    h = (h ^ p[i]) * 0x100000001b3ull;
  }
  return h;
}

uint64_t fnvString(uint64_t h, const std::string& s) {
  const uint32_t n = uint32_t(s.size());
  h = fnv(h, &n, sizeof(n));
  return fnv(h, s.data(), s.size());
}

LuaMod*& modOf(lua_State* L) { return *static_cast<LuaMod**>(lua_getextraspace(L)); }

// --- the online session ---

// The mods may run fully: not online, or online with every player's set the same as this side's.
bool sessionFull() {
  if (portStateSyncLinked()) {
    // each in their own game: every player's PLAYER messages carry their set's hash (a shared
    // battle runs frame for frame, so they must decide alike)
    return portStateSyncLuaSame() != 0;
  }
  return true;
}

bool sFull = true; // sessionFull(), as of this frame's start
bool sOnline;      // a session runs (no hot reload, no Reload)

bool runs(const LuaMod& m) { return m.L != nullptr && (sFull || m.spec.hudOnline); }

// --- calling into a state ---

void countHook(lua_State* L, lua_Debug*);

[[noreturn]] void pastBudget(lua_State* L, LuaMod* m) {
  if (!m->overBudget) {
    m->overBudget = true;
    // from now every instruction errors (here and on the main thread), so a
    // pcall can't catch it and go on
    lua_sethook(L, countHook, LUA_MASKCOUNT, 1);
    if (L != m->L) {
      lua_sethook(m->L, countHook, LUA_MASKCOUNT, 1);
    }
  }
  luaL_error(L, "took too long (past its limit of instructions for one call)");
  std::abort(); // (luaL_error doesn't return)
}

void countHook(lua_State* L, lua_Debug*) {
  LuaMod* m = modOf(L);
  if (!m->overBudget && --m->budget > 0) {
    return;
  }
  pastBudget(L, m);
}

// Pattern matching's steps (libs/lua/lua_port_match.c: it runs in C, outside
// the count hook), an instruction each, from the same budget.
void matchHook(lua_State* L, unsigned long steps) {
  LuaMod* m = modOf(L);
  m->matchSteps += steps;
  m->budget -= long(m->matchSteps / kHookEvery);
  m->matchSteps %= kHookEvery;
  if (m->overBudget || m->budget <= 0) {
    pastBudget(L, m);
  }
}

int traceback(lua_State* L) {
  const char* msg = lua_tostring(L, 1);
  if (msg == nullptr) {
    msg = luaL_typename(L, 1);
    msg = lua_pushfstring(L, "(an error object: %s)", msg);
  }
  luaL_traceback(L, L, msg, 1);
  return 1;
}

void partyForget(LuaMod& m); // (the party modes, below)

void closeMod(LuaMod& m) {
  partyForget(m); // (its party modes go with it: a run of one ended for everyone)
  if (m.L != nullptr) {
    lua_close(m.L);
    m.L = nullptr;
  }
  m.events.clear();
  m.rules.clear();
  m.keepSave = m.keepLoad = LUA_NOREF;
  m.reloadSave = m.reloadLoad = LUA_NOREF;
  m.skins = {};
  m.costume.reset();
}

void fail(LuaMod& m, const std::string& why) {
  m.state = PORT_LUA_FAILED;
  m.error = why.substr(0, why.find('\n'));
  console(m.spec.id + " stopped: " + why, true);
  closeMod(m);
}

// The function and its nargs arguments on the stack: called with the budget,
// nresults left on the stack (true), or the mod stopped (false, stack as before).
bool call(LuaMod& m, int nargs, int nresults, long budget = kCallBudget) {
  lua_State* L = m.L;
  const int base = lua_gettop(L) - nargs;
  lua_pushcfunction(L, traceback);
  lua_insert(L, base);
  m.budget = budget;
  m.matchSteps = 0;
  m.overBudget = false;
  lua_sethook(L, countHook, LUA_MASKCOUNT, kHookEvery);
  m.depth++;
  sDispatching++;
  const int r = lua_pcall(L, nargs, nresults, base);
  sDispatching--;
  m.depth--;
  if (r != LUA_OK) {
    std::string why = r == LUA_ERRMEM ? "ran out of memory (past its " + std::to_string(kMemoryCap >> 20) + " MB)"
                                      : (lua_tostring(L, -1) != nullptr ? lua_tostring(L, -1) : "an error");
    lua_settop(L, base - 1);
    fail(m, why);
    return false;
  }
  lua_remove(L, base);
  return true;
}

// The function on the top called, its arguments pushed by push (their count)
// inside the protected call: pushing a string or a table can run out of
// memory, which outside a protected call would end the game (Lua's panic).
// after (if any) then sees the results, still protected, and none are kept.
struct Job {
  int (*push)(lua_State* L, void* user);
  void (*after)(lua_State* L, void* user);
  void* user;
  int nresults;
};

int trampoline(lua_State* L) {
  Job* j = static_cast<Job*>(lua_touserdata(L, 1));
  const int n = j->push != nullptr ? j->push(L, j->user) : 0;
  lua_call(L, n, j->nresults);
  if (j->after != nullptr) {
    j->after(L, j->user);
    return 0;
  }
  return j->nresults;
}

bool callWith(LuaMod& m, Job& job) {
  lua_State* L = m.L;
  lua_pushcfunction(L, trampoline); // (a light C function: nothing to allocate)
  lua_insert(L, -2);
  lua_pushlightuserdata(L, &job);
  lua_insert(L, -2);
  return call(m, 2, job.after != nullptr ? 0 : job.nresults);
}

// --- the sandbox ---

void* alloc(void* ud, void* ptr, size_t osize, size_t nsize) {
  auto* m = static_cast<LuaMod*>(ud);
  if (ptr == nullptr) {
    osize = 0;
  }
  if (nsize == 0) {
    lua_port_free(ptr);
    m->memory -= osize;
    return nullptr;
  }
  if (nsize > osize && m->memory - osize + nsize > kMemoryCap) {
    return nullptr;
  }
  // (numbered: tables, functions and coroutines hash by it, libs/lua/lua_port.h)
  void* p = lua_port_realloc(ptr, nsize, &m->created);
  if (p != nullptr) {
    m->memory = m->memory - osize + nsize;
  }
  return p;
}

// --- the same text on every computer ---
// Lua writes a table, function or coroutine as its address ("table:
// 0000021C..."), which differs on each computer: a mod that used it as a
// key, or printed it into its state, would split online games. Here it is
// the value's creation number instead (libs/lua/lua_port_api.h), in tostring,
// print, string.format's %s and %p, and the HUD.

bool addressed(int type) {
  return type == LUA_TTABLE || type == LUA_TFUNCTION || type == LUA_TTHREAD || type == LUA_TUSERDATA ||
         type == LUA_TLIGHTUSERDATA;
}

// "0x0000002a" (or "builtin": a light C function, which has none)
void pushId(lua_State* L, int idx) {
  const unsigned id = lua_port_objid(L, idx);
  if (id == 0) {
    lua_pushliteral(L, "builtin");
    return;
  }
  char text[16];
  std::snprintf(text, sizeof(text), "0x%08x", id);
  lua_pushstring(L, text);
}

// luaL_tolstring, but by creation number: the string pushed, and returned
const char* toText(lua_State* L, int idx, size_t* len) {
  idx = lua_absindex(L, idx);
  if (!addressed(lua_type(L, idx))) {
    return luaL_tolstring(L, idx, len);
  }
  if (luaL_getmetafield(L, idx, "__tostring") != LUA_TNIL) {
    lua_pop(L, 1);
    return luaL_tolstring(L, idx, len); // (the mod's own)
  }
  // "<kind>: <id>" put together on Lua's stack (no C++ string a Lua error could skip)
  const int named = luaL_getmetafield(L, idx, "__name"); // (pushes nothing when none)
  if (named != LUA_TSTRING) {
    if (named != LUA_TNIL) {
      lua_pop(L, 1);
    }
    lua_pushstring(L, luaL_typename(L, idx));
  }
  lua_pushliteral(L, ": ");
  pushId(L, idx);
  lua_concat(L, 3);
  return lua_tolstring(L, -1, len);
}

int luaToString(lua_State* L) {
  luaL_checkany(L, 1);
  toText(L, 1, nullptr);
  return 1;
}

// string.format: %s of a table (...) and %p of anything given as its number
// first (here, so the strings are gone before Lua's own format may raise an
// error: errors skip C++ destructors), then Lua's own format
void prepareFormat(lua_State* L) {
  size_t fl;
  const char* fmt = luaL_checklstring(L, 1, &fl);
  const int top = lua_gettop(L);
  luaL_Buffer out; // (on Lua's stack: a __tostring that raises an error leaks nothing)
  luaL_buffinit(L, &out);
  bool changed = false;
  int arg = 1;
  for (size_t i = 0; i < fl; i++) {
    luaL_addchar(&out, fmt[i]);
    if (fmt[i] != '%') {
      continue;
    }
    if (i + 1 < fl && fmt[i + 1] == '%') {
      luaL_addchar(&out, '%');
      i++;
      continue;
    }
    size_t j = i + 1;
    while (j < fl && fmt[j] != '\0' && std::strchr("-+ #0123456789.", fmt[j]) != nullptr) {
      j++;
    }
    if (j >= fl) {
      break; // (Lua's own error)
    }
    luaL_addlstring(&out, fmt + i + 1, j - i - 1);
    char c = fmt[j];
    if (++arg <= top) {
      const int type = lua_type(L, arg);
      if (c == 's' && addressed(type)) {
        toText(L, arg, nullptr);
        lua_replace(L, arg);
        changed = true;
      } else if (c == 'p' && (addressed(type) || type == LUA_TSTRING)) {
        pushId(L, arg);
        lua_replace(L, arg);
        c = 's'; // (the flags %p takes, '-' and a width, are %s's too)
        changed = true;
      }
    }
    luaL_addchar(&out, c);
    i = j;
  }
  luaL_pushresult(&out);
  if (changed) {
    lua_replace(L, 1);
  } else {
    lua_pop(L, 1);
  }
}

int luaFormat(lua_State* L) {
  prepareFormat(L);
  const int top = lua_gettop(L);
  lua_pushvalue(L, lua_upvalueindex(1));
  lua_insert(L, 1);
  lua_call(L, top, 1);
  return 1;
}

int luaPrint(lua_State* L) {
  // the line built on Lua's stack (a __tostring may raise an error, which
  // would skip a C++ string's destructor), then copied once complete. Joined
  // as it goes, so the stack stays a few slots deep whatever the count: a C
  // function has only LUA_MINSTACK (20) free slots, and a push past them
  // writes past the stack's end (print(table.unpack(t)) with thousands).
  const int n = lua_gettop(L);
  luaL_checkstack(L, 8, "print");
  lua_pushliteral(L, "");
  for (int i = 1; i <= n; i++) {
    if (i > 1) {
      lua_pushliteral(L, "\t");
    }
    toText(L, i, nullptr);
    lua_concat(L, i > 1 ? 3 : 2);
  }
  size_t len;
  const char* s = lua_tolstring(L, -1, &len);
  console("[" + modOf(L)->spec.id + "] " + std::string(s, len), false);
  return 0;
}

// load(chunk, name, mode, env): text only
int luaLoad(lua_State* L) {
  if (lua_gettop(L) < 3) {
    lua_settop(L, 3);
  }
  lua_pushliteral(L, "t");
  lua_replace(L, 3);
  lua_pushvalue(L, lua_upvalueindex(1));
  lua_insert(L, 1);
  lua_call(L, lua_gettop(L) - 1, LUA_MULTRET);
  return lua_gettop(L);
}

// math.randomseed(): without a seed, the mod's own (the same everywhere)
int luaRandomSeed(lua_State* L) {
  if (lua_gettop(L) == 0) {
    lua_pushinteger(L, lua_Integer(fnvString(0xcbf29ce484222325ull, modOf(L)->spec.id) & 0x7fffffffffffull));
  }
  lua_pushvalue(L, lua_upvalueindex(1));
  lua_insert(L, 1);
  lua_call(L, lua_gettop(L) - 1, LUA_MULTRET);
  return lua_gettop(L);
}

char kLoadedKey, kHandlersKey;

// require "a.b": the mod's lua/a/b.lua, run once
// No C++ string lives across a call that can raise a Lua error (which would
// skip its destructor): the name stays Lua's, the path's string is gone
// before any error is raised.
int luaRequire(lua_State* L) {
  size_t nameLen;
  const char* name = luaL_checklstring(L, 1, &nameLen);
  bool ok = nameLen > 0 && name[0] != '.' && name[nameLen - 1] != '.' && std::strstr(name, "..") == nullptr &&
            std::strlen(name) == nameLen;
  for (size_t i = 0; i < nameLen; i++) {
    const char c = name[i];
    ok &= (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' ||
          c == '.';
  }
  if (!ok) {
    return luaL_error(L, "require: \"%s\" isn't a module name (letters, digits, _ and -, parts split by .)", name);
  }
  lua_rawgetp(L, LUA_REGISTRYINDEX, &kLoadedKey);
  lua_getfield(L, -1, name);
  if (!lua_isnil(L, -1)) {
    return 1;
  }
  lua_pop(L, 1);
  // the path built on Lua's stack first (pushing can raise a memory error,
  // which would skip a C++ string's destructor); the C++ copy only for the
  // lookup and the load, neither of which raises
  luaL_gsub(L, name, ".", "/");
  const char* path = lua_pushfstring(L, "lua/%s.lua", lua_tostring(L, -1));
  lua_remove(L, -2);
  const char* chunk = lua_pushfstring(L, "@%s", path);
  int status = LUA_OK;
  bool found = false;
  {
    const LuaMod* m = modOf(L);
    const auto it = m->spec.files.find(std::string(path));
    found = it != m->spec.files.end();
    if (found) {
      // (lua_load runs protected: it returns its error, never raises it)
      status = luaL_loadbufferx(L, it->second.data(), it->second.size(), chunk, "t");
    }
  }
  if (!found) {
    return luaL_error(L, "require: the mod has no %s", path);
  }
  // (the path and the chunk name under the loaded chunk or its error)
  lua_insert(L, -3);
  lua_pop(L, 2);
  if (status != LUA_OK) {
    return lua_error(L);
  }
  lua_pushstring(L, name);
  lua_call(L, 1, 1);
  if (lua_isnil(L, -1)) {
    lua_pop(L, 1);
    lua_pushboolean(L, 1);
  }
  lua_pushvalue(L, -1);
  lua_setfield(L, -3, name);
  return 1;
}

// --- ttyd: events, options, constants ---

int luaOn(lua_State* L) {
  const char* event = luaL_checkstring(L, 1);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  lua_rawgetp(L, LUA_REGISTRYINDEX, &kHandlersKey);
  if (lua_getfield(L, -1, event) != LUA_TTABLE) {
    lua_pop(L, 1);
    lua_newtable(L);
    lua_pushvalue(L, -1);
    lua_setfield(L, -3, event);
  }
  lua_pushvalue(L, 2);
  lua_rawseti(L, -2, lua_Integer(lua_rawlen(L, -2) + 1));
  modOf(L)->events.insert(event);
  return 0;
}

int luaOff(lua_State* L) {
  const char* event = luaL_checkstring(L, 1);
  lua_settop(L, 2); // (without a function, index 2 is nil: not the table pushed below)
  lua_rawgetp(L, LUA_REGISTRYINDEX, &kHandlersKey);
  if (lua_getfield(L, -1, event) != LUA_TTABLE) {
    return 0;
  }
  const lua_Integer n = lua_Integer(lua_rawlen(L, -1));
  lua_newtable(L);
  lua_Integer kept = 0;
  for (lua_Integer i = 1; i <= n; i++) {
    lua_rawgeti(L, -2, i);
    if (lua_isnoneornil(L, 2) || lua_rawequal(L, -1, 2)) {
      lua_pop(L, 1); // (without a function: every one goes)
    } else {
      lua_rawseti(L, -2, ++kept);
    }
  }
  if (kept == 0) {
    lua_pop(L, 1);
    lua_pushnil(L);
    modOf(L)->events.erase(event);
  }
  lua_setfield(L, -3, event); // (the handlers table, under the old list)
  return 0;
}

int luaOption(lua_State* L) {
  const char* key = luaL_checkstring(L, 1);
  const int fallback = int(luaL_optinteger(L, 2, 0));
  const LuaMod* m = modOf(L);
  if (sOnline || portReplayActive()) {
    // online and in replays, the values the run's set was made with (its hash, which the
    // others' match): an option changed on the Mods tab meanwhile changes one game only
    const std::string& all = m->spec.options;
    const std::string want = std::string(key) + "=";
    for (size_t at = 0; at < all.size();) {
      const size_t end = std::min(all.find('\n', at), all.size());
      if (all.compare(at, want.size(), want) == 0) {
        lua_pushinteger(L, std::strtol(all.c_str() + at + want.size(), nullptr, 10));
        return 1;
      }
      at = end + 1;
    }
    lua_pushinteger(L, fallback);
    return 1;
  }
  lua_pushinteger(L, portModsOptionInt(m->spec.id.c_str(), key, fallback));
  return 1;
}

int luaConst(lua_State* L) {
  long long value;
  if (port_evt::constantValue(luaL_checkstring(L, 1), value)) {
    lua_pushinteger(L, lua_Integer(value));
  } else {
    lua_pushnil(L);
  }
  return 1;
}

int luaMessage(lua_State* L) {
  const char* tag = luaL_checkstring(L, 1);
  const char* text = luaL_optstring(L, 2, nullptr);
  if (portLuaWritesAllowed() && !portModsSetModMessage(tag, text)) {
    return luaL_error(L, "ttyd.message: refused (a text over 64 KB, over 16 MB of texts kept, or too many tags)");
  }
  return 0;
}

int luaFrame(lua_State* L) {
  lua_pushinteger(L, sFrame);
  return 1;
}

int luaOnline(lua_State* L) {
  lua_pushboolean(L, sOnline);
  return 1;
}

int luaCanChange(lua_State* L) {
  lua_pushboolean(L, portLuaWritesAllowed());
  return 1;
}

// --- save states and rewind: ttyd.keep(save, load) ---

// ttyd.keep(save, load): save() returns what to keep with a save state (or
// rewind's), load(value, kind) gets it back when that state is loaded;
// ttyd.keep(nil) stops
int luaKeep(lua_State* L) {
  LuaMod* m = modOf(L);
  luaL_unref(L, LUA_REGISTRYINDEX, m->keepSave);
  luaL_unref(L, LUA_REGISTRYINDEX, m->keepLoad);
  m->keepSave = m->keepLoad = LUA_NOREF;
  if (lua_isnoneornil(L, 1)) {
    return 0;
  }
  luaL_checktype(L, 1, LUA_TFUNCTION);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  lua_pushvalue(L, 1);
  m->keepSave = luaL_ref(L, LUA_REGISTRYINDEX);
  lua_pushvalue(L, 2);
  m->keepLoad = luaL_ref(L, LUA_REGISTRYINDEX);
  return 0;
}

// ttyd.on_reload(save, load): Lua dev mode's hot reload in place. save() runs in the old state just before
// it closes and returns what to carry over (as ttyd.keep's: nil, booleans, numbers, strings, tables of
// them); load(value, "reload") runs in the new state once its main.lua has run. ttyd.on_reload(nil) stops.
int luaOnReload(lua_State* L) {
  LuaMod* m = modOf(L);
  luaL_unref(L, LUA_REGISTRYINDEX, m->reloadSave);
  luaL_unref(L, LUA_REGISTRYINDEX, m->reloadLoad);
  m->reloadSave = m->reloadLoad = LUA_NOREF;
  if (lua_isnoneornil(L, 1)) {
    return 0;
  }
  luaL_checktype(L, 1, LUA_TFUNCTION);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  lua_pushvalue(L, 1);
  m->reloadSave = luaL_ref(L, LUA_REGISTRYINDEX);
  lua_pushvalue(L, 2);
  m->reloadLoad = luaL_ref(L, LUA_REGISTRYINDEX);
  return 0;
}

int luaDevMode(lua_State* L) {
  lua_pushboolean(L, sDevMode.load() ? 1 : 0);
  return 1;
}

constexpr size_t kKeepCap = 1u << 20;     // bytes one mod may keep with a state
constexpr size_t kSnapBytes = 16u << 20;  // every state's kept values together
constexpr size_t kSnapCount = 4096;
constexpr int kKeepDepth = 32;

// A value as bytes: nil, booleans, numbers, strings and tables of them.
bool pack(lua_State* L, int idx, std::string& out, int depth, std::set<const void*>& seen, std::string& why) {
  idx = lua_absindex(L, idx);
  if (out.size() > kKeepCap) {
    why = "more than " + std::to_string(kKeepCap >> 20) + " MB";
    return false;
  }
  switch (lua_type(L, idx)) {
  case LUA_TNIL:
    out += 'n';
    return true;
  case LUA_TBOOLEAN:
    out += lua_toboolean(L, idx) ? 't' : 'f';
    return true;
  case LUA_TNUMBER:
    if (lua_isinteger(L, idx)) {
      const lua_Integer v = lua_tointeger(L, idx);
      out += 'i';
      out.append(reinterpret_cast<const char*>(&v), sizeof(v));
    } else {
      const lua_Number v = lua_tonumber(L, idx);
      out += 'd';
      out.append(reinterpret_cast<const char*>(&v), sizeof(v));
    }
    return true;
  case LUA_TSTRING: {
    size_t len;
    const char* s = lua_tolstring(L, idx, &len);
    const uint32_t n = uint32_t(len);
    out += 's';
    out.append(reinterpret_cast<const char*>(&n), sizeof(n));
    out.append(s, len);
    return true;
  }
  case LUA_TTABLE: {
    const void* p = lua_topointer(L, idx);
    if (depth >= kKeepDepth || !seen.insert(p).second) {
      why = depth >= kKeepDepth ? "tables more than " + std::to_string(kKeepDepth) + " deep" : "a table inside itself";
      return false;
    }
    if (!lua_checkstack(L, 3)) {
      why = "too deep";
      return false;
    }
    out += 'T';
    lua_pushnil(L);
    while (lua_next(L, idx) != 0) {
      if (!pack(L, -2, out, depth + 1, seen, why) || !pack(L, -1, out, depth + 1, seen, why)) {
        lua_pop(L, 2);
        return false;
      }
      lua_pop(L, 1);
    }
    out += 'e';
    seen.erase(p);
    return true;
  }
  default:
    why = std::string("a ") + luaL_typename(L, idx) + " (only nil, booleans, numbers, strings and tables keep)";
    return false;
  }
}

// back: the value pushed (true), or nothing (false: the bytes are cut short)
bool unpack(lua_State* L, const std::string& in, size_t& at, int depth) {
  if (at >= in.size() || depth > kKeepDepth || !lua_checkstack(L, 3)) {
    return false;
  }
  const char tag = in[at++];
  switch (tag) {
  case 'n':
    lua_pushnil(L);
    return true;
  case 't':
  case 'f':
    lua_pushboolean(L, tag == 't');
    return true;
  case 'i':
  case 'd': {
    if (at + 8 > in.size()) {
      return false;
    }
    if (tag == 'i') {
      lua_Integer v;
      std::memcpy(&v, in.data() + at, sizeof(v));
      lua_pushinteger(L, v);
    } else {
      lua_Number v;
      std::memcpy(&v, in.data() + at, sizeof(v));
      lua_pushnumber(L, v);
    }
    at += 8;
    return true;
  }
  case 's': {
    uint32_t n;
    if (in.size() - at < 4) {
      return false;
    }
    std::memcpy(&n, in.data() + at, sizeof(n));
    at += 4;
    if (n > in.size() - at) {
      return false;
    }
    lua_pushlstring(L, in.data() + at, n);
    at += n;
    return true;
  }
  case 'T':
    lua_newtable(L);
    while (at < in.size() && in[at] != 'e') {
      if (!unpack(L, in, at, depth + 1)) {
        lua_pop(L, 1);
        return false;
      }
      if (!unpack(L, in, at, depth + 1)) {
        lua_pop(L, 2);
        return false;
      }
      if (lua_isnil(L, -2)) {
        lua_pop(L, 2); // (can't be: nil keys don't pack)
      } else {
        lua_rawset(L, -3);
      }
    }
    if (at >= in.size()) {
      lua_pop(L, 1);
      return false;
    }
    at++;
    return true;
  default:
    return false;
  }
}

// load(value, kind)'s arguments (a Job's push): the value made again (nil
// when there's none, or it's cut short), and the kind
struct LoadArgs {
  const std::string* value;
  const char* kind;
};

int pushLoadArgs(lua_State* L, void* user) {
  const LoadArgs* a = static_cast<const LoadArgs*>(user);
  size_t at = 0;
  if (a->value->empty() || !unpack(L, *a->value, at, 0)) {
    lua_pushnil(L);
  }
  lua_pushstring(L, a->kind);
  return 2;
}

// The kept values: per state's number, every mod's (id, hash, value) in turn.
constexpr int kSnapPins = 16; // the save-state slots
struct Snap {
  std::string data;
  uint64_t used = 0; // (for dropping the oldest)
};
std::map<unsigned, Snap> sSnaps;
size_t sSnapTotal;
unsigned sSnapNext, sSnapLast;
uint64_t sSnapClock;
unsigned sSnapPins[kSnapPins];
unsigned sSnapPending;
int sSnapPendingKind = -1;

void appendString(std::string& out, const std::string& s) {
  const uint32_t n = uint32_t(s.size());
  out.append(reinterpret_cast<const char*>(&n), sizeof(n));
  out += s;
}

bool readString(const std::string& in, size_t& at, std::string& s) {
  uint32_t n;
  if (in.size() - at < 4) {
    return false;
  }
  std::memcpy(&n, in.data() + at, 4);
  at += 4;
  if (n > in.size() - at) {
    return false;
  }
  s.assign(in.data() + at, n);
  at += n;
  return true;
}

bool pinned(unsigned id) {
  return std::find(std::begin(sSnapPins), std::end(sSnapPins), id) != std::end(sSnapPins);
}

void dropOldSnaps() {
  while (sSnapTotal > kSnapBytes || sSnaps.size() > kSnapCount) {
    auto oldest = sSnaps.end();
    for (auto it = sSnaps.begin(); it != sSnaps.end(); ++it) {
      if (!pinned(it->first) && (oldest == sSnaps.end() || it->second.used < oldest->second.used)) {
        oldest = it;
      }
    }
    if (oldest == sSnaps.end()) {
      return; // (every one held by a slot)
    }
    sSnapTotal -= oldest->second.data.size();
    sSnaps.erase(oldest);
  }
}

// At the frame's start: a loaded state's values back to the mods, then "state_load".
void applySnap() {
  if (sSnapPendingKind < 0) {
    return;
  }
  const int kind = sSnapPendingKind;
  const auto found = sSnaps.find(sSnapPending);
  sSnapPendingKind = -1;
  const std::string data = found != sSnaps.end() ? found->second.data : std::string();
  if (found != sSnaps.end()) {
    found->second.used = ++sSnapClock;
  }
  const char* kindName = kind == PORT_LUA_STATE_REWIND ? "rewind" : "state";
  for (auto& mp : sMods) {
    LuaMod& m = *mp;
    if (m.L == nullptr || m.keepLoad == LUA_NOREF || m.depth > 0) {
      continue;
    }
    std::string value;
    for (size_t at = 0; at < data.size();) {
      std::string id, hash, v;
      if (!readString(data, at, id) || !readString(data, at, hash) || !readString(data, at, v)) {
        break;
      }
      if (id == m.spec.id && hash == m.hash) {
        value = std::move(v);
        break;
      }
    }
    lua_rawgeti(m.L, LUA_REGISTRYINDEX, m.keepLoad);
    LoadArgs args{&value, kindName};
    Job job{pushLoadArgs, nullptr, &args, 0};
    callWith(m, job);
  }
  portLuaEvent("state_load", "s", kindName);
}

// --- hud ---

unsigned color(lua_State* L, int index, unsigned fallback) {
  return lua_isnoneornil(L, index) ? fallback : unsigned(luaL_checkinteger(L, index) & 0xFFFFFFFF);
}

int luaHudText(lua_State* L) {
  // every argument read before the item (its string) lives: a Lua error skips C++ destructors
  const float x = float(luaL_checknumber(L, 1));
  const float y = float(luaL_checknumber(L, 2));
  const float size = float(luaL_optnumber(L, 4, 18));
  const unsigned rgba = color(L, 5, 0xFFFFFFFF);
  const bool shadow = lua_isnoneornil(L, 6) || lua_toboolean(L, 6);
  size_t len;
  const char* s = toText(L, 3, &len); // (pushed: stays on the stack until the return)
  HudItem h{};
  h.text = true;
  h.x = x;
  h.y = y;
  h.s.assign(s, std::min<size_t>(len, 512));
  h.size = size;
  h.rgba = rgba;
  h.shadow = shadow;
  if (sHudBuild.size() < 2048) {
    sHudBuild.push_back(std::move(h));
  }
  return 0;
}

int luaHudRect(lua_State* L) {
  HudItem h{};
  h.x = float(luaL_checknumber(L, 1));
  h.y = float(luaL_checknumber(L, 2));
  h.w = float(luaL_checknumber(L, 3));
  h.h = float(luaL_checknumber(L, 4));
  h.rgba = color(L, 5, 0x000000A0);
  if (sHudBuild.size() < 2048) {
    sHudBuild.push_back(std::move(h));
  }
  return 0;
}

// --- rules: the challenge rules (port/src/common/challenge_pc.c) ---

int luaRuleSet(lua_State* L) {
  // (the arguments checked before any C++ string lives: a Lua error skips its destructor)
  const char* keyText = luaL_checkstring(L, 1);
  const bool set = !lua_isnoneornil(L, 2);
  const int value = !set ? 0 : lua_isboolean(L, 2) ? lua_toboolean(L, 2) : int(luaL_checkinteger(L, 2));
  const std::string key = keyText;
  auto& rules = modOf(L)->rules;
  rules.erase(std::remove_if(rules.begin(), rules.end(), [&](const auto& r) { return r.first == key; }), rules.end());
  if (set) {
    rules.emplace_back(key, value);
  }
  return 0;
}

int luaRuleGet(lua_State* L) {
  int value;
  if (portLuaRule(luaL_checkstring(L, 1), &value)) {
    lua_pushinteger(L, value);
  } else {
    lua_pushnil(L);
  }
  return 1;
}

// --- looks: partner skins and Mario's costume (docs/COSTUMES.md) ---
// How things look only, each player's own: any mod may choose, online too.
// The choice is the first running mod's, over the Wardrobe's, while it runs
// (resolved each frame into sSkinChoice / sCostumeChoice for the drawing).

std::atomic<int> sSkinChoice[8] = {-2, -2, -2, -2, -2, -2, -2, -2};
std::atomic<int> sCostumeChoice{-1};

void resolveLooks();

int partyArg(lua_State* L, int index) {
  const lua_Integer p = luaL_checkinteger(L, index);
  luaL_argcheck(L, p >= 1 && p <= 7, index, "a partner: 1 (Goombella) to 7 (Ms. Mowz)");
  return int(p);
}

int namesList(lua_State* L, int count, const char* (*name)(int)) {
  lua_createtable(L, count, 0);
  for (int i = 0; i < count; i++) {
    lua_pushstring(L, name(i));
    lua_rawseti(L, -2, i + 1);
  }
  return 1;
}

// Skins are the user folder's own and off in replays (skin_pc.c):
// there, none to list or choose, so a mod sees the same on every computer.
bool skinsShared() { return !portReplayActive(); }

int luaLooksSkins(lua_State* L) { return namesList(L, skinsShared() ? portSkinCount() : 0, portSkinName); }

int luaLooksSkin(lua_State* L) {
  const int skin = portSkinOf(partyArg(L, 1));
  if (skin >= 0) {
    lua_pushstring(L, portSkinName(skin));
  } else {
    lua_pushnil(L);
  }
  return 1;
}

// looks.set_skin(partner, name | false | nil): that skin, their own look,
// or the Wardrobe's again; false when there's no skin of that name
int luaLooksSetSkin(lua_State* L) {
  LuaMod* m = modOf(L);
  const int party = partyArg(L, 1);
  if (lua_isnoneornil(L, 2)) {
    m->skins[size_t(party)].reset();
  } else if (lua_isboolean(L, 2) && !lua_toboolean(L, 2)) {
    m->skins[size_t(party)] = std::string();
  } else {
    const char* name = luaL_checkstring(L, 2);
    int found = -1;
    for (int i = 0; skinsShared() && i < portSkinCount() && found < 0; i++) {
      found = std::strcmp(portSkinName(i), name) == 0 ? i : -1;
    }
    if (found < 0) {
      lua_pushboolean(L, 0);
      return 1;
    }
    m->skins[size_t(party)] = std::string(name);
  }
  resolveLooks();
  lua_pushboolean(L, 1);
  return 1;
}

int luaLooksCostumes(lua_State* L) { return namesList(L, portCostumeCount(), portCostumeName); }

int luaLooksCostume(lua_State* L) {
  const int c = portCostumeCurrent();
  if (c > 0) {
    lua_pushstring(L, portCostumeName(c - 1));
  } else {
    lua_pushnil(L);
  }
  return 1;
}

// looks.set_costume(name | false | nil): that costume, none, or the Wardrobe's again
int luaLooksSetCostume(lua_State* L) {
  LuaMod* m = modOf(L);
  if (lua_isnoneornil(L, 1)) {
    m->costume.reset();
  } else if (lua_isboolean(L, 1) && !lua_toboolean(L, 1)) {
    m->costume = std::string();
  } else {
    const char* name = luaL_checkstring(L, 1);
    int found = -1;
    for (int i = 0; i < portCostumeCount() && found < 0; i++) {
      found = std::strcmp(portCostumeName(i), name) == 0 ? i : -1;
    }
    if (found < 0) {
      lua_pushboolean(L, 0);
      return 1;
    }
    m->costume = std::string(name);
  }
  resolveLooks();
  lua_pushboolean(L, 1);
  return 1;
}

void resolveLooks() {
  for (int party = 1; party <= 7; party++) {
    int choice = -2;
    for (const auto& m : sMods) {
      if (m->L == nullptr || !m->skins[size_t(party)]) {
        continue;
      }
      const std::string& name = *m->skins[size_t(party)];
      choice = -1;
      for (int i = 0; i < portSkinCount() && !name.empty(); i++) {
        if (name == portSkinName(i)) {
          choice = i;
          break;
        }
      }
      break;
    }
    sSkinChoice[party] = choice;
  }
  int costume = -1;
  for (const auto& m : sMods) {
    if (m->L == nullptr || !m->costume) {
      continue;
    }
    costume = 0;
    for (int i = 0; i < portCostumeCount() && !m->costume->empty(); i++) {
      if (*m->costume == portCostumeName(i)) {
        costume = i + 1;
        break;
      }
    }
    break;
  }
  sCostumeChoice = costume;
}

// --- party modes online (lua_mods.h, docs/LUA_MODDING.md "Party modes online") ---
// A mod's party.mode{...} registers a room mode. The host's game runs it: start(players) gives its first state,
// frame(state, reports, seconds) each frame (a table it returns is the new state: sent to every player when it
// changed, at most every kStateEvery frames), party.finish(results) ends it. Every player's game sends the host
// its report() every report_every frames (kReportEvery unless the mode says; a guest's sent when it changed, or
// every kReportAgain frames) and draws hud(state, me) each frame. The words go through statesync
// (M_LUA: the host's to the guests, a guest's to the host): [u8 kind][u32 session][...]. The guard: the host asks
// only while every player's Lua mods hash the same (portStateSyncLuaSame), and plays with those whose games say
// they have the mode (PK_IN): an older game says nothing, and is left out.

constexpr unsigned kStateEvery = 6;
constexpr unsigned kReportEvery = 15; // (4 a second: a party mode's words ride the room's batches)
constexpr unsigned kReportAgain = 120;
constexpr unsigned kAskFrames = 120; // the host waits this long for the players' answers
constexpr size_t kStateMax = 4000;   // (M_LUA's 4 KB, its head out)
constexpr size_t kReportMax = 512;
constexpr int kResultRows = 8;
constexpr size_t kResultText = 47;
constexpr Uint64 kCardMs = 10000;

enum : uint8_t { PK_OFFER = 1, PK_IN, PK_START, PK_STATE, PK_REPORT, PK_END };

struct PartyMode {
  LuaMod* mod;
  std::string id, name, rules;
  int players = 2;
  bool apart = false;
  unsigned reportEvery = kReportEvery;
  int start = LUA_NOREF, frame = LUA_NOREF, report = LUA_NOREF, hud = LUA_NOREF;
};
std::vector<PartyMode> sModes;

struct PartyRun {
  int phase = PORT_LUA_PARTY_OFF;
  bool host = false;
  uint32_t session = 0;
  LuaMod* mod = nullptr; // the mode's mod: its state holds the mode's functions and the state
  std::string modeId, name;
  bool apart = false;
  unsigned joined = 0; // the players in it (bit p)
  unsigned asked = 0;  // (the host) the players asked (bit p)
  unsigned askFrame = 0, sentFrame = 0, startFrame = 0;
  Uint64 startMs = 0;
  int state = LUA_NOREF;              // the newest state (the mode's mod's registry)
  std::string sent;                   // (the host) the state as last sent
  std::string reported;               // (a guest) its report as last sent
  unsigned reportedFrame = 0;
  std::map<int, std::string> reports; // (the host) each player's last report, packed
  bool finished = false;              // (the host) party.finish was called
  std::string results;                // its rows, as the end's bytes
} sRun;

struct ResultRow {
  int player;
  long long score;
  std::string text;
};
struct Results {
  unsigned serial = 0;
  std::string title;
  bool stopped = false;
  std::vector<ResultRow> rows;
  Uint64 at = 0;
} sResults;

std::mutex sPartyLock;
std::deque<std::pair<int, std::string>> sPartyIn; // words heard, taken at the frame's end

PartyMode* modeFor(const LuaMod* mod, const std::string& id) {
  for (auto& pm : sModes) {
    if (pm.mod == mod && pm.id == id) {
      return &pm;
    }
  }
  return nullptr;
}

PartyMode* runningMode() { return sRun.phase == PORT_LUA_PARTY_OFF ? nullptr : modeFor(sRun.mod, sRun.modeId); }

void partyLog(const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  std::printf("[luaparty] ");
  std::vprintf(fmt, ap);
  std::printf("\n");
  std::fflush(stdout);
  va_end(ap);
}

void sendWord(int to, uint8_t kind, const std::string& rest) {
  std::string m(5, '\0');
  m[0] = char(kind);
  std::memcpy(&m[1], &sRun.session, 4);
  m += rest;
  portStateSyncLuaSend(to, m.data(), m.size());
}

void unrefState() {
  if (sRun.mod != nullptr && sRun.mod->L != nullptr && sRun.state != LUA_NOREF) {
    luaL_unref(sRun.mod->L, LUA_REGISTRYINDEX, sRun.state);
  }
  sRun.state = LUA_NOREF;
}

// rows' bytes: [u8 n] then each [u8 player][i64 score][u8 length][text]
std::vector<ResultRow> readRows(const std::string& b) {
  std::vector<ResultRow> rows;
  size_t at = 1;
  const int n = b.empty() ? 0 : std::min<int>(uint8_t(b[0]), kResultRows);
  for (int i = 0; i < n && at + 10 <= b.size(); i++) {
    ResultRow r;
    r.player = uint8_t(b[at]);
    std::memcpy(&r.score, b.data() + at + 1, 8);
    const size_t len = std::min<size_t>(uint8_t(b[at + 9]), kResultText);
    at += 10;
    if (at + len > b.size() || r.player < 1 || r.player > SS_PLAYERS) {
      break;
    }
    // (printable only: the card's line, never markup or a line break)
    for (size_t k = 0; k < len; k++) {
      const unsigned char c = uint8_t(b[at + k]);
      r.text += c < 0x20 || c == 0x7F ? ' ' : char(c);
    }
    at += len;
    rows.push_back(std::move(r));
  }
  return rows;
}

// the run over here: its results (the card), its state let go
void endRun(bool stopped, const std::string& rows) {
  sResults.serial++;
  sResults.title = sRun.name;
  sResults.stopped = stopped;
  sResults.rows = stopped ? std::vector<ResultRow>() : readRows(rows);
  sResults.at = SDL_GetTicks();
  partyLog("%s %s: %d rows", sRun.modeId.c_str(), stopped ? "stopped" : "over", int(sResults.rows.size()));
  unrefState();
  sRun = PartyRun();
}

// the host: the run ended for everyone (stopped: no results)
void hostEnd(bool stopped) {
  const std::string rows = stopped ? std::string(1, '\0') : sRun.results;
  sendWord(SS_ALL, PK_END, std::string(1, char(stopped ? 1 : 0)) + rows);
  endRun(stopped, rows);
}

// a mod going away: its modes with it (a run of one of them ended: stopped, everyone told by the host)
void partyForget(LuaMod& m) {
  if (sRun.phase != PORT_LUA_PARTY_OFF && sRun.mod == &m) {
    sRun.state = LUA_NOREF; // (its state is closing: the ref goes with it)
    if (sRun.host) {
      hostEnd(true);
    } else {
      endRun(true, "");
    }
  }
  sModes.erase(std::remove_if(sModes.begin(), sModes.end(), [&](const PartyMode& pm) { return pm.mod == &m; }),
               sModes.end());
}

// --- calling the mode's functions ---

// the function ref'd called with push's arguments; nresults left on the stack (true), else nothing (false)
bool callRef(LuaMod& m, int ref, int (*push)(lua_State*, void*), void* user, int nresults,
             void (*after)(lua_State*, void*) = nullptr) {
  if (m.L == nullptr || ref == LUA_NOREF || m.depth > 0) {
    return false;
  }
  lua_rawgeti(m.L, LUA_REGISTRYINDEX, ref);
  Job job{push, after, user, nresults};
  return callWith(m, job);
}

int pushNothing(lua_State*, void*) { return 0; }

// a packed value made again on the stack (nil when it's cut short)
void pushPacked(lua_State* L, const std::string& b) {
  size_t at = 0;
  if (b.empty() || !unpack(L, b, at, 0)) {
    lua_pushnil(L);
  }
}

void pushState(lua_State* L) {
  if (sRun.state != LUA_NOREF) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, sRun.state);
  } else {
    lua_newtable(L);
  }
}

int pushPlayers(lua_State* L, void*) {
  lua_newtable(L);
  int n = 0;
  for (int p = 1; p <= SS_PLAYERS; p++) {
    if (sRun.joined & (1u << p)) {
      lua_pushinteger(L, p);
      lua_rawseti(L, -2, ++n);
    }
  }
  return 1;
}

int pushFrameArgs(lua_State* L, void*) {
  luaL_checkstack(L, 8, "the mode's frame");
  pushState(L);
  lua_newtable(L);
  for (const auto& [p, b] : sRun.reports) {
    pushPacked(L, b);
    lua_rawseti(L, -2, p);
  }
  lua_pushnumber(L, double(SDL_GetTicks() - sRun.startMs) / 1000.0);
  return 3;
}

int pushHudArgs(lua_State* L, void*) {
  pushState(L);
  lua_pushinteger(L, std::max(1, portStateSyncMe()));
  return 2;
}

// a table returned: the run's new state (the start's and each frame's); kept in the registry, protected
void takeState(lua_State* L, void*) {
  if (!lua_istable(L, -1)) {
    return;
  }
  lua_pushvalue(L, -1);
  const int ref = luaL_ref(L, LUA_REGISTRYINDEX);
  if (sRun.state != LUA_NOREF) {
    luaL_unref(L, LUA_REGISTRYINDEX, sRun.state);
  }
  sRun.state = ref;
}

// the state the host sent, made again here (a light C function on the stack, its bytes the argument)
int storeState(lua_State* L) {
  const auto* b = static_cast<const std::string*>(lua_touserdata(L, 1));
  pushPacked(L, *b);
  if (!lua_istable(L, -1)) {
    lua_pop(L, 1);
    lua_newtable(L);
  }
  const int ref = luaL_ref(L, LUA_REGISTRYINDEX);
  if (sRun.state != LUA_NOREF) {
    luaL_unref(L, LUA_REGISTRYINDEX, sRun.state);
  }
  sRun.state = ref;
  return 0;
}

int pushLight(lua_State* L, void* user) {
  lua_pushlightuserdata(L, user);
  return 1;
}

// a value on the top packed (popped): false when it can't be, or is too large
bool packTop(LuaMod& m, std::string& out, size_t max) {
  std::set<const void*> seen;
  std::string why;
  out.clear();
  const bool ok = pack(m.L, -1, out, 0, seen, why) && out.size() <= max;
  lua_pop(m.L, 1);
  if (!ok) {
    console(m.spec.id + ": a party mode's state or report can't be sent (" +
                (why.empty() ? "more than " + std::to_string(max) + " bytes" : why) + ")",
            true);
  }
  return ok;
}

// --- party.* (the mods' side) ---

int luaPartyMode(lua_State* L) {
  luaL_checktype(L, 1, LUA_TTABLE);
  LuaMod* m = modOf(L);
  lua_getfield(L, 1, "id");
  const char* id = luaL_checkstring(L, -1);
  bool ok = std::strlen(id) >= 1 && std::strlen(id) <= 24;
  for (const char* c = id; *c != '\0'; c++) {
    ok &= (*c >= 'a' && *c <= 'z') || (*c >= '0' && *c <= '9') || *c == '_' || *c == '-';
  }
  luaL_argcheck(L, ok, 1, "id: 1 to 24 of a-z, 0-9, _ and -");
  lua_getfield(L, 1, "name");
  const char* name = luaL_optstring(L, -1, id);
  lua_getfield(L, 1, "rules");
  const char* rules = luaL_optstring(L, -1, "");
  lua_getfield(L, 1, "players");
  const lua_Integer players = luaL_optinteger(L, -1, 2);
  luaL_argcheck(L, players >= 2 && players <= SS_PLAYERS, 1, "players: 2 to 4");
  lua_getfield(L, 1, "apart");
  const bool apart = lua_toboolean(L, -1);
  lua_getfield(L, 1, "report_every");
  const lua_Integer reportEvery = luaL_optinteger(L, -1, kReportEvery);
  luaL_argcheck(L, reportEvery >= 6 && reportEvery <= 600, 1, "report_every: 6 to 600 frames");
  const char* fields[] = {"start", "frame", "report", "hud"};
  for (const char* f : fields) {
    lua_getfield(L, 1, f);
    luaL_argcheck(L, lua_isnil(L, -1) || lua_isfunction(L, -1), 1,
                  lua_pushfstring(L, "%s: a function (or nothing)", f));
    lua_pop(L, 1);
  }
  lua_getfield(L, 1, "frame");
  luaL_argcheck(L, lua_isfunction(L, -1), 1, "frame: the host's function, each frame");
  lua_pop(L, 1);
  // (everything checked: now the mode, its old self of that id let go)
  PartyMode pm;
  pm.mod = m;
  pm.id = id;
  pm.name = std::string(name).substr(0, 40);
  pm.rules = std::string(rules).substr(0, 240);
  pm.players = int(players);
  pm.apart = apart;
  pm.reportEvery = unsigned(reportEvery);
  int* refs[] = {&pm.start, &pm.frame, &pm.report, &pm.hud};
  for (int i = 0; i < 4; i++) {
    lua_getfield(L, 1, fields[i]);
    if (lua_isfunction(L, -1)) {
      *refs[i] = luaL_ref(L, LUA_REGISTRYINDEX);
    } else {
      lua_pop(L, 1);
    }
  }
  if (PartyMode* old = modeFor(m, pm.id)) {
    for (int ref : {old->start, old->frame, old->report, old->hud}) {
      luaL_unref(L, LUA_REGISTRYINDEX, ref);
    }
    *old = std::move(pm);
  } else {
    sModes.push_back(std::move(pm));
  }
  lua_pushboolean(L, 1);
  return 1;
}

// party.finish{{player = 1, score = 30, text = "..."}, ...}: the host's run of this mod's mode ends, best first
int luaPartyFinish(lua_State* L) {
  luaL_checktype(L, 1, LUA_TTABLE);
  if (!sRun.host || sRun.phase != PORT_LUA_PARTY_ON || sRun.mod != modOf(L) || sRun.finished) {
    lua_pushboolean(L, 0);
    return 1;
  }
  std::string rows(1, '\0');
  int n = 0;
  const lua_Integer count = lua_Integer(lua_rawlen(L, 1));
  for (lua_Integer i = 1; i <= count && n < kResultRows; i++) {
    if (lua_rawgeti(L, 1, i) != LUA_TTABLE) {
      lua_pop(L, 1);
      continue;
    }
    lua_getfield(L, -1, "player");
    const lua_Integer player = lua_isinteger(L, -1) ? lua_tointeger(L, -1) : 0;
    lua_getfield(L, -2, "score");
    const lua_Number score = lua_isnumber(L, -1) ? lua_tonumber(L, -1) : 0;
    lua_getfield(L, -3, "text");
    size_t len = 0;
    const char* text = lua_type(L, -1) == LUA_TSTRING ? lua_tolstring(L, -1, &len) : "";
    if (player >= 1 && player <= SS_PLAYERS) {
      // (clamped as every computer converts alike: a NaN as 0)
      const long long s = score != score ? 0 : score <= -9.0e18 ? -9000000000000000000LL
                                           : score >= 9.0e18    ? 9000000000000000000LL
                                                                : (long long)score;
      len = std::min(len, kResultText);
      rows += char(player);
      rows.append(reinterpret_cast<const char*>(&s), 8);
      rows += char(len);
      rows.append(text, len);
      n++;
    }
    lua_pop(L, 4);
  }
  rows[0] = char(n);
  sRun.results = std::move(rows);
  sRun.finished = true;
  lua_pushboolean(L, 1);
  return 1;
}

int luaPartyPlayers(lua_State* L) { return pushPlayers(L, nullptr); }

int luaPartyMe(lua_State* L) {
  lua_pushinteger(L, std::max(1, portStateSyncMe()));
  return 1;
}

int luaPartyHost(lua_State* L) {
  lua_pushboolean(L, sRun.phase != PORT_LUA_PARTY_OFF ? sRun.host : portStateSyncPartyRole() != 2);
  return 1;
}

int luaPartyName(lua_State* L) {
  const lua_Integer p = luaL_checkinteger(L, 1);
  char name[64] = "";
  if (p >= 1 && p <= SS_PLAYERS) {
    portStateSyncPlayerNameShown(int(p), name, sizeof(name));
  }
  if (name[0] == '\0') {
    lua_pushfstring(L, "%s %d", portTr("Player"), int(p));
  } else {
    lua_pushstring(L, name);
  }
  return 1;
}

int luaPartyRunning(lua_State* L) {
  if (sRun.phase == PORT_LUA_PARTY_ON && sRun.mod == modOf(L)) {
    lua_pushstring(L, sRun.modeId.c_str());
  } else {
    lua_pushnil(L);
  }
  return 1;
}

int luaPartySeconds(lua_State* L) {
  lua_pushnumber(L, sRun.phase == PORT_LUA_PARTY_ON ? double(SDL_GetTicks() - sRun.startMs) / 1000.0 : 0.0);
  return 1;
}

// --- the run, each frame (portLuaFrameEnd, before the HUD) ---

void startRun(PartyMode& pm, bool host, uint32_t session) {
  sRun = PartyRun();
  sRun.host = host;
  sRun.session = session;
  sRun.mod = pm.mod;
  sRun.modeId = pm.id;
  sRun.name = pm.name;
  sRun.apart = pm.apart;
}

// the host: everyone asked has answered (or the wait's over): it begins, or not
void hostBegin() {
  PartyMode* pm = runningMode();
  int count = 0;
  for (int p = 1; p <= SS_PLAYERS; p++) {
    count += (sRun.joined >> p) & 1;
  }
  if (pm == nullptr || count < pm->players) {
    partyLog("%s not started: %d of the %d players it takes have it", sRun.modeId.c_str(), count,
             pm != nullptr ? pm->players : 0);
    portCoopNotice("Not enough players have this mode: every player needs the same Lua mods.");
    unrefState();
    sRun = PartyRun();
    return;
  }
  sRun.phase = PORT_LUA_PARTY_ON;
  sRun.startMs = SDL_GetTicks();
  sRun.startFrame = sFrame;
  callRef(*pm->mod, pm->start, pushPlayers, nullptr, 1, takeState);
  if (sRun.phase == PORT_LUA_PARTY_OFF) {
    return; // (its mod stopped in start: partyForget ended it)
  }
  std::string players(1, char(count));
  for (int p = 1; p <= SS_PLAYERS; p++) {
    if (sRun.joined & (1u << p)) {
      players += char(p);
    }
  }
  sendWord(SS_ALL, PK_START, players);
  partyLog("%s started with %d players", sRun.modeId.c_str(), count);
}

// a word heard (the frame's end, in the order they came)
void heard(int from, const std::string& w) {
  if (w.size() < 5) {
    return;
  }
  const uint8_t kind = uint8_t(w[0]);
  uint32_t session;
  std::memcpy(&session, w.data() + 1, 4);
  const std::string rest = w.substr(5);
  if (from != 1 && kind != PK_IN && kind != PK_REPORT) {
    return; /* (a guest's words are its answer and its reports; the rest are the host's) */
  }
  if (kind == PK_OFFER) {
    // the host asks: [u8 length][the mod's id][u8 length][the mode's id]
    if (rest.size() < 2 || size_t(uint8_t(rest[0])) + 2 > rest.size()) {
      return;
    }
    const std::string modId = rest.substr(1, uint8_t(rest[0]));
    const size_t at = 1 + modId.size();
    const std::string modeId = rest.substr(at + 1, std::min<size_t>(uint8_t(rest[at]), rest.size() - at - 1));
    PartyMode* pm = nullptr;
    for (auto& x : sModes) {
      if (x.id == modeId && x.mod->spec.id == modId && runs(*x.mod)) {
        pm = &x;
      }
    }
    const bool labOn = portOnlineLabOr("lua_party", "a host's Lua party mode");
    if (!labOn || pm == nullptr || !sFull || (sRun.phase != PORT_LUA_PARTY_OFF && sRun.session != session)) {
      partyLog("the host asks for %s: not here (%s)", modeId.c_str(),
               !labOn            ? "the Lab is off"
               : pm == nullptr ? "no running mod has it"
               : !sFull        ? "the Lua mods differ"
                               : "another runs");
      return;
    }
    if (sRun.phase != PORT_LUA_PARTY_OFF) {
      endRun(true, ""); // (the host's new ask: the old one's over)
    }
    startRun(*pm, false, session);
    sRun.phase = PORT_LUA_PARTY_ASKING;
    sendWord(1, PK_IN, "");
    partyLog("the host asks for %s: in", modeId.c_str());
    return;
  }
  if (session != sRun.session || sRun.phase == PORT_LUA_PARTY_OFF) {
    return;
  }
  if (sRun.host) {
    if (kind == PK_IN && sRun.phase == PORT_LUA_PARTY_ASKING && (sRun.asked & (1u << from))) {
      sRun.joined |= 1u << from;
      partyLog("player %d is in", from);
    } else if (kind == PK_REPORT && sRun.phase == PORT_LUA_PARTY_ON && (sRun.joined & (1u << from)) &&
               rest.size() <= kReportMax) {
      sRun.reports[from] = rest;
    }
    return;
  }
  if (kind == PK_START && sRun.phase == PORT_LUA_PARTY_ASKING && !rest.empty()) {
    unsigned joined = 0;
    for (size_t i = 1; i < rest.size() && i <= size_t(uint8_t(rest[0])); i++) {
      const int p = uint8_t(rest[i]);
      joined |= p >= 1 && p <= SS_PLAYERS ? 1u << p : 0;
    }
    if (!(joined & (1u << portStateSyncMe()))) {
      partyLog("%s started without this player", sRun.modeId.c_str());
      sRun = PartyRun();
      return;
    }
    sRun.joined = joined;
    sRun.phase = PORT_LUA_PARTY_ON;
    sRun.startMs = SDL_GetTicks();
    sRun.startFrame = sFrame;
    partyLog("%s started by the host", sRun.modeId.c_str());
    portCoopNotice("The host started a party mode from a Lua mod.");
  } else if (kind == PK_STATE && sRun.phase == PORT_LUA_PARTY_ON && sRun.mod != nullptr && sRun.mod->L != nullptr &&
             sRun.mod->depth == 0) {
    lua_pushcfunction(sRun.mod->L, storeState);
    Job job{pushLight, nullptr, const_cast<std::string*>(&rest), 0};
    callWith(*sRun.mod, job);
  } else if (kind == PK_END && !rest.empty()) {
    endRun(rest[0] != 0, rest.substr(1));
  }
}

void partyTestStart() {
  // tests: $TTYD_LUA_PARTY_START=<mode id>@<frame>: the host starts it at that frame (once)
  static bool sDone;
  const char* spec = std::getenv("TTYD_LUA_PARTY_START");
  if (sDone || spec == nullptr || portStateSyncPartyRole() != 1) {
    return;
  }
  const char* at = std::strchr(spec, '@');
  if (at == nullptr || sFrame < unsigned(std::strtoul(at + 1, nullptr, 10))) {
    return;
  }
  sDone = true;
  const char* why = nullptr;
  if (!portLuaPartyStartId(std::string(spec, size_t(at - spec)).c_str(), &why)) {
    partyLog("test start refused: %s", why);
  }
}

void partyStep() {
  std::deque<std::pair<int, std::string>> in;
  {
    std::lock_guard lock(sPartyLock);
    in.swap(sPartyIn);
  }
  for (const auto& [from, w] : in) {
    heard(from, w);
  }
  partyTestStart();
  if (sRun.phase == PORT_LUA_PARTY_OFF) {
    return;
  }
  if (!portStateSyncLinked()) {
    partyLog("%s: the room is gone", sRun.modeId.c_str());
    endRun(true, "");
    return;
  }
  PartyMode* pm = runningMode();
  if (pm == nullptr || !runs(*pm->mod)) {
    if (sRun.host) {
      hostEnd(true);
    } else {
      endRun(true, "");
    }
    return;
  }
  if (sRun.host && sRun.phase == PORT_LUA_PARTY_ASKING) {
    if ((sRun.joined & sRun.asked) == sRun.asked || sFrame - sRun.askFrame >= kAskFrames) {
      hostBegin();
    }
    return;
  }
  if (sRun.phase != PORT_LUA_PARTY_ON) {
    return;
  }
  // each player's report (the host's own kept here, a guest's sent)
  if ((sFrame - sRun.startFrame) % pm->reportEvery == 0 && pm->report != LUA_NOREF &&
      callRef(*pm->mod, pm->report, pushNothing, nullptr, 1)) {
    std::string b;
    if (packTop(*pm->mod, b, kReportMax)) {
      if (sRun.host) {
        sRun.reports[std::max(1, portStateSyncMe())] = std::move(b);
      } else if (b != sRun.reported || sFrame - sRun.reportedFrame >= kReportAgain) {
        sendWord(1, PK_REPORT, b);
        sRun.reported = std::move(b);
        sRun.reportedFrame = sFrame;
      }
    }
  }
  if (!sRun.host || runningMode() == nullptr) {
    return;
  }
  // the host: players gone from the room are out; the mode's frame; its state to everyone when it changed
  for (int p = 2; p <= SS_PLAYERS; p++) {
    if ((sRun.joined & (1u << p)) && !portStateSyncPlayerInRoom(p)) {
      sRun.joined &= ~(1u << p);
      sRun.reports.erase(p);
      partyLog("player %d left %s", p, sRun.modeId.c_str());
    }
  }
  if ((sRun.joined & ~2u) == 0) {
    partyLog("%s: everyone else left", sRun.modeId.c_str());
    hostEnd(true);
    return;
  }
  pm = runningMode();
  if (pm == nullptr || !callRef(*pm->mod, pm->frame, pushFrameArgs, nullptr, 1, takeState) ||
      sRun.phase != PORT_LUA_PARTY_ON) {
    return;
  }
  if (sRun.finished) {
    hostEnd(false);
    return;
  }
  if (sFrame - sRun.sentFrame >= kStateEvery && sRun.state != LUA_NOREF) {
    lua_rawgeti(pm->mod->L, LUA_REGISTRYINDEX, sRun.state);
    std::string b;
    if (packTop(*pm->mod, b, kStateMax) && b != sRun.sent) {
      sendWord(SS_ALL, PK_STATE, b);
      sRun.sent = std::move(b);
      sRun.sentFrame = sFrame;
    }
  }
}

// the mode's HUD, then the results card a while after a run ended (in the HUD's list, drawn as the mods')
void partyHud() {
  if (sRun.phase == PORT_LUA_PARTY_ON) {
    if (PartyMode* pm = runningMode(); pm != nullptr && pm->hud != LUA_NOREF) {
      callRef(*pm->mod, pm->hud, pushHudArgs, nullptr, 0);
    }
  }
  if (sResults.serial == 0 || SDL_GetTicks() - sResults.at > kCardMs) {
    return;
  }
  const float x = 170.0f, w = 300.0f, top = 110.0f;
  const int rows = int(sResults.rows.size());
  HudItem box{};
  box.x = x;
  box.y = top;
  box.w = w;
  box.h = 62.0f + 22.0f * float(rows);
  box.rgba = 0x101828E0u;
  sHudBuild.push_back(box);
  auto line = [](float lx, float ly, float size, unsigned rgba, std::string s) {
    HudItem t{};
    t.text = true;
    t.x = lx;
    t.y = ly;
    t.size = size;
    t.rgba = rgba;
    t.shadow = true;
    t.s = std::move(s);
    sHudBuild.push_back(std::move(t));
  };
  line(x + 12.0f, top + 8.0f, 18.0f, 0xFFE080FFu, sResults.title);
  line(x + 12.0f, top + 32.0f, 14.0f, 0xFFFFFFFFu,
       portTr(sResults.stopped ? "Stopped: no results." : "Results"));
  for (int i = 0; i < rows; i++) {
    const ResultRow& r = sResults.rows[size_t(i)];
    char name[64] = "", head[96];
    portStateSyncPlayerNameShown(r.player, name, sizeof(name));
    std::snprintf(head, sizeof(head), "%d. %s", i + 1, name[0] != '\0' ? name : "?");
    const float y = top + 56.0f + 22.0f * float(i);
    line(x + 16.0f, y, 15.0f, 0xFFFFFFFFu, head);
    line(x + 170.0f, y, 15.0f, 0xA0E0FFFFu,
         std::to_string(r.score) + (r.text.empty() ? std::string() : "  " + r.text));
  }
}

void setFuncs(lua_State* L, const char* table, const luaL_Reg* funcs) {
  lua_newtable(L);
  luaL_setfuncs(L, funcs, 0);
  lua_setglobal(L, table);
}

// A new state for m: the sandbox, the API, then its main.lua.
void openMod(LuaMod& m) {
  m.memory = 0;
  m.created = 0;
  m.keepSave = m.keepLoad = LUA_NOREF;
  m.reloadSave = m.reloadLoad = LUA_NOREF;
  m.events.clear();
  m.rules.clear();
  m.error.clear();
  lua_State* L = lua_newstate(alloc, &m);
  if (L == nullptr) {
    fail(m, "its Lua state can't be made");
    return;
  }
  m.L = L;
  modOf(L) = &m;
  const luaL_Reg libs[] = {{LUA_GNAME, luaopen_base},          {LUA_COLIBNAME, luaopen_coroutine},
                           {LUA_TABLIBNAME, luaopen_table},    {LUA_STRLIBNAME, luaopen_string},
                           {LUA_MATHLIBNAME, luaopen_math},    {LUA_UTF8LIBNAME, luaopen_utf8}};
  for (const luaL_Reg& lib : libs) {
    luaL_requiref(L, lib.name, lib.func, 1);
    lua_pop(L, 1);
  }
  // no files: dofile, loadfile; no bytecode: string.dump, load's "b"
  lua_pushnil(L);
  lua_setglobal(L, "dofile");
  lua_pushnil(L);
  lua_setglobal(L, "loadfile");
  lua_getglobal(L, "string");
  lua_pushnil(L);
  lua_setfield(L, -2, "dump");
  // find, match, gmatch, gsub with a step budget; format by creation number
  lua_port_openmatch(L, matchHook);
  lua_getfield(L, -1, "format");
  lua_pushcclosure(L, luaFormat, 1);
  lua_setfield(L, -2, "format");
  lua_pop(L, 1);
  lua_pushcfunction(L, luaToString);
  lua_setglobal(L, "tostring");
  lua_getglobal(L, "load");
  lua_pushcclosure(L, luaLoad, 1);
  lua_setglobal(L, "load");
  lua_pushcfunction(L, luaPrint);
  lua_setglobal(L, "print");
  lua_pushcfunction(L, luaRequire);
  lua_setglobal(L, "require");
  lua_getglobal(L, "math");
  lua_getfield(L, -1, "randomseed");
  lua_pushcclosure(L, luaRandomSeed, 1);
  lua_pushvalue(L, -1);
  lua_setfield(L, -3, "randomseed");
  lua_call(L, 0, 0); // seeded from its id
  lua_pop(L, 1);
  lua_newtable(L);
  lua_rawsetp(L, LUA_REGISTRYINDEX, &kLoadedKey);
  lua_newtable(L);
  lua_rawsetp(L, LUA_REGISTRYINDEX, &kHandlersKey);

  const luaL_Reg ttyd[] = {{"on", luaOn},           {"off", luaOff},     {"log", luaPrint},
                           {"option", luaOption},   {"const", luaConst}, {"message", luaMessage},
                           {"frame", luaFrame},     {"online", luaOnline}, {"can_change", luaCanChange},
                           {"keep", luaKeep},       {"on_reload", luaOnReload},
                           {"dev_mode", luaDevMode}, {nullptr, nullptr}};
  lua_newtable(L);
  luaL_setfuncs(L, ttyd, 0);
  lua_pushstring(L, PORT_GAME_ID);
  lua_setfield(L, -2, "game");
  lua_pushstring(L, m.spec.id.c_str());
  lua_setfield(L, -2, "mod_id");
  lua_pushinteger(L, 1);
  lua_setfield(L, -2, "api");
  lua_setglobal(L, "ttyd");
  const luaL_Reg hud[] = {{"text", luaHudText}, {"rect", luaHudRect}, {nullptr, nullptr}};
  setFuncs(L, "hud", hud);
  lua_getglobal(L, "hud");
  lua_pushinteger(L, 640);
  lua_setfield(L, -2, "width");
  lua_pushinteger(L, 480);
  lua_setfield(L, -2, "height");
  lua_pop(L, 1);
  const luaL_Reg rules[] = {{"set", luaRuleSet}, {"get", luaRuleGet}, {nullptr, nullptr}};
  setFuncs(L, "rules", rules);
  const luaL_Reg looks[] = {{"skins", luaLooksSkins},       {"skin", luaLooksSkin},
                            {"set_skin", luaLooksSetSkin}, {"costumes", luaLooksCostumes},
                            {"costume", luaLooksCostume},  {"set_costume", luaLooksSetCostume},
                            {nullptr, nullptr}};
  setFuncs(L, "looks", looks);
  const luaL_Reg party[] = {{"mode", luaPartyMode},       {"finish", luaPartyFinish}, {"players", luaPartyPlayers},
                            {"me", luaPartyMe},           {"host", luaPartyHost},     {"name", luaPartyName},
                            {"running", luaPartyRunning}, {"seconds", luaPartySeconds}, {nullptr, nullptr}};
  setFuncs(L, "party", party);
  portLuaGameOpen(L); // player, items, flags, map, battle

  const auto main = m.spec.files.find("lua/main.lua");
  if (main == m.spec.files.end()) {
    fail(m, "has no lua/main.lua");
    return;
  }
  if (luaL_loadbufferx(L, main->second.data(), main->second.size(), "@lua/main.lua", "t") != LUA_OK) {
    fail(m, lua_tostring(L, -1) != nullptr ? lua_tostring(L, -1) : "lua/main.lua can't be read");
    return;
  }
  m.state = PORT_LUA_RUNNING;
  if (call(m, 0, 0, kMainBudget)) {
    console(m.spec.id + ": running", false);
  }
}

// One mod's: its id, files (in path order), its online kind and the option
// values its code reads (each player's own, so they count too).
std::string modHash(const PortLuaModSpec& spec) {
  uint64_t h = fnvString(0xcbf29ce484222325ull, spec.id);
  for (const auto& [path, data] : spec.files) {
    h = fnvString(fnvString(h, path), data);
  }
  h = fnvString(h, spec.options);
  h ^= spec.hudOnline ? 1u : 0u;
  char text[24];
  std::snprintf(text, sizeof(text), "%016llx", (unsigned long long)h);
  return text;
}

// Hot reload: a folder mod's lua/ files, and their newest change.
void scanFolder(const std::string& root, const std::string& rel, std::map<std::string, std::string>* files,
                SDL_Time& newest, int& count) {
  std::vector<std::string> names;
  const std::string dir = root + "/" + rel;
  SDL_EnumerateDirectory(
      dir.c_str(),
      [](void* user, const char*, const char* fname) -> SDL_EnumerationResult {
        static_cast<std::vector<std::string>*>(user)->emplace_back(fname);
        return SDL_ENUM_CONTINUE;
      },
      &names);
  for (const std::string& name : names) {
    const std::string relPath = rel + "/" + name;
    SDL_PathInfo info;
    const std::string full = root + "/" + relPath;
    if (portPathIsLink(full.c_str()) || !SDL_GetPathInfo(full.c_str(), &info)) {
      continue; // (a link isn't followed: a loop would recurse until the stack ran out)
    }
    if (info.type == SDL_PATHTYPE_DIRECTORY) {
      scanFolder(root, relPath, files, newest, count);
    } else if (info.type == SDL_PATHTYPE_FILE && relPath.size() > 4 &&
               relPath.compare(relPath.size() - 4, 4, ".lua") == 0) {
      newest = std::max(newest, info.modify_time);
      count++;
      if (files != nullptr) {
        size_t size = 0;
        if (void* data = SDL_LoadFile((root + "/" + relPath).c_str(), &size)) {
          (*files)[relPath].assign(static_cast<const char*>(data), size);
          SDL_free(data);
        }
      }
    }
  }
}

void recomputeHash() {
  std::vector<PortLuaModSpec> specs;
  for (const auto& m : sMods) {
    specs.push_back(m->spec);
  }
  sHash = portLuaHashOf(specs);
}

// Lua dev mode's reload in place: the old state's ttyd.on_reload save() (if it set one and still runs) kept
// as bytes, the state closed and made again from the new files, then the new state's load(value, "reload")
// with it. A version that fails (a syntax error, an error in main.lua) leaves the value kept for the next
// one that runs: the mod's state lives through its broken edits.
void reloadInPlace(LuaMod& m) {
  if (m.L != nullptr && m.reloadSave != LUA_NOREF && m.depth == 0) {
    lua_rawgeti(m.L, LUA_REGISTRYINDEX, m.reloadSave);
    if (call(m, 0, 1)) {
      std::string value, why;
      std::set<const void*> seen;
      if (pack(m.L, -1, value, 0, seen, why)) {
        m.carried = std::move(value);
        m.haveCarried = true;
      } else {
        console(m.spec.id + ": what its ttyd.on_reload returned can't be carried over: " + why, true);
      }
      lua_pop(m.L, 1);
    }
  }
  closeMod(m);
  m.state = PORT_LUA_NONE;
  openMod(m);
  if (m.L == nullptr || m.state != PORT_LUA_RUNNING) {
    return; // (failed: its message is on screen; the value waits for the fixed files)
  }
  {
    std::lock_guard lock(sDevErrorsLock);
    sDevReloaded = m.spec.id;
    sDevReloadedAt = sFrame;
  }
  if (m.haveCarried && m.reloadLoad != LUA_NOREF) {
    lua_rawgeti(m.L, LUA_REGISTRYINDEX, m.reloadLoad);
    LoadArgs args{&m.carried, "reload"};
    Job job{pushLoadArgs, nullptr, &args, 0};
    if (callWith(m, job)) {
      console(m.spec.id + ": reloaded, its state carried over", false);
    }
  }
  m.carried.clear();
  m.haveCarried = false;
}

void hotReload() {
  bool changed = false;
  for (auto& m : sMods) {
    if (m->spec.folder.empty()) {
      continue;
    }
    SDL_Time newest = 0;
    int count = 0;
    scanFolder(m->spec.folder, "lua", nullptr, newest, count);
    if (newest == m->newest && count == m->fileCount) {
      continue;
    }
    m->newest = newest;
    m->fileCount = count;
    std::map<std::string, std::string> files;
    scanFolder(m->spec.folder, "lua", &files, newest, count);
    if (files == m->spec.files) {
      continue; // touched, not changed
    }
    console(m->spec.id + ": its files changed, starting it again", false);
    m->spec.files = std::move(files);
    m->hash = modHash(m->spec);
    reloadInPlace(*m);
    changed = true;
  }
  if (changed) {
    recomputeHash();
  }
}

// $TTYD_LUA_DEV_SWAP=<frame>:<file>[,<frame>:<file>...] (tests: lua_dev_reload): at that frame, every
// folder mod with lua/<file> has it copied over its lua/main.lua, as an edit in a text editor would be
// (dev mode then reloads it).
void devSwapTest() {
  static std::vector<std::pair<unsigned, std::string>> sSwaps;
  static bool sRead;
  if (!sRead) {
    sRead = true;
    if (const char* v = SDL_getenv("TTYD_LUA_DEV_SWAP")) {
      const std::string all = v;
      for (size_t at = 0; at < all.size();) {
        const size_t end = std::min(all.find(',', at), all.size());
        const std::string pair = all.substr(at, end - at);
        const size_t colon = pair.find(':');
        if (colon != std::string::npos) {
          sSwaps.emplace_back(unsigned(std::strtoul(pair.c_str(), nullptr, 10)), pair.substr(colon + 1));
        }
        at = end + 1;
      }
    }
  }
  for (const auto& [frame, file] : sSwaps) {
    if (frame != sFrame) {
      continue;
    }
    for (const auto& m : sMods) {
      if (m->spec.folder.empty()) {
        continue;
      }
      size_t size = 0;
      void* data = SDL_LoadFile((m->spec.folder + "/lua/" + file).c_str(), &size);
      if (data == nullptr) {
        continue;
      }
      const std::string main = m->spec.folder + "/lua/main.lua";
      if (SDL_IOStream* out = SDL_IOFromFile(main.c_str(), "wb")) {
        SDL_WriteIO(out, data, size);
        SDL_CloseIO(out);
        SDL_Log("lua: test: %s's lua/%s copied over its main.lua", m->spec.id.c_str(), file.c_str());
      }
      SDL_free(data);
    }
  }
}

// Dev mode's panel: every mod stopped by an error, with its message, as "id<TAB>error" lines (the page
// draws them, lua_console.cpp)
void refreshDevErrors() {
  std::string text;
  if (sDevMode) {
    for (const auto& m : sMods) {
      if (m->state == PORT_LUA_FAILED) {
        text += m->spec.id + "\t" + m->error + "\n";
      }
    }
  }
  std::lock_guard lock(sDevErrorsLock);
  sDevErrors.swap(text);
}

// The pending set in place: unchanged mods keep their state.
void swapIn(std::vector<PortLuaModSpec> specs) {
  std::vector<std::unique_ptr<LuaMod>> old = std::move(sMods);
  sMods.clear();
  for (auto& spec : specs) {
    const std::string hash = modHash(spec);
    auto same = std::find_if(old.begin(), old.end(), [&](const auto& m) {
      return m != nullptr && m->spec.id == spec.id && m->hash == hash && m->state == PORT_LUA_RUNNING;
    });
    if (same != old.end()) {
      sMods.push_back(std::move(*same));
      continue;
    }
    auto m = std::make_unique<LuaMod>();
    m->spec = std::move(spec);
    m->hash = hash;
    if (!m->spec.folder.empty()) {
      scanFolder(m->spec.folder, "lua", nullptr, m->newest, m->fileCount);
    }
    sMods.push_back(std::move(m));
  }
  for (auto& m : old) {
    if (m != nullptr) {
      closeMod(*m);
    }
  }
  // (the new ones start in order, after every old one closed)
  for (auto& m : sMods) {
    if (m->L == nullptr && m->state == PORT_LUA_NONE) {
      openMod(*m);
    }
  }
  recomputeHash();
}

void pushArgs(lua_State* L, const char* fmt, va_list ap) {
  for (const char* f = fmt; f != nullptr && *f != '\0'; f++) {
    switch (*f) {
    case 'i':
    case 'u':
      lua_pushinteger(L, va_arg(ap, int));
      break;
    case 'n':
      lua_pushnumber(L, va_arg(ap, double));
      break;
    case 'b':
      lua_pushboolean(L, va_arg(ap, int));
      break;
    case 's': {
      const char* s = va_arg(ap, const char*);
      if (s != nullptr) {
        lua_pushstring(L, s);
      } else {
        lua_pushnil(L);
      }
      break;
    }
    default:
      lua_pushnil(L);
      break;
    }
  }
}

// An event's arguments (a Job's push): fmt's, then the filter's number.
struct Args {
  const char* fmt;
  va_list* ap;
  int* filter;
  int nargs;
};

int pushEventArgs(lua_State* L, void* user) {
  const Args* a = static_cast<const Args*>(user);
  luaL_checkstack(L, a->nargs + 2, "the event's arguments");
  pushArgs(L, a->fmt, *a->ap);
  if (a->filter != nullptr) {
    lua_pushinteger(L, *a->filter);
  }
  return a->nargs;
}

// portLuaFilterTable's: the event's arguments, then the table (and a copy of
// it under the function, for tableAfter)
struct TableArgs {
  Args args;
  PortLuaTablePush push;
  PortLuaTableRead read;
  void* user;
};

int pushTableArgs(lua_State* L, void* user) {
  TableArgs* t = static_cast<TableArgs*>(user);
  luaL_checkstack(L, t->args.nargs + 4, "the event's arguments");
  t->push(L, t->user);
  luaL_checktype(L, -1, LUA_TTABLE);
  lua_insert(L, 2); // (under the function: the trampoline's 1 is the job)
  pushArgs(L, t->args.fmt, *t->args.ap);
  lua_pushvalue(L, 2);
  return t->args.nargs + 1;
}

void tableAfter(lua_State* L, void* user) {
  const TableArgs* t = static_cast<const TableArgs*>(user);
  if (sFull && t->read != nullptr) {
    t->read(L, lua_istable(L, -1) ? lua_gettop(L) : 2, t->user);
  }
}

// Every running mod's handlers of event; filter: the value after the
// arguments, replaced by each handler's number; table (portLuaFilterTable):
// a table after them instead, read back after each.
void dispatch(const char* event, const char* fmt, va_list ap, int* filter, TableArgs* table = nullptr) {
  const int nargs = int(fmt != nullptr ? std::strlen(fmt) : 0) + (filter != nullptr ? 1 : 0);
  for (size_t i = 0; i < sMods.size(); i++) {
    LuaMod& m = *sMods[i];
    if (!runs(m) || m.depth > 0 || m.events.count(event) == 0) {
      continue;
    }
    lua_State* L = m.L;
    lua_rawgetp(L, LUA_REGISTRYINDEX, &kHandlersKey);
    if (lua_getfield(L, -1, event) != LUA_TTABLE) {
      lua_pop(L, 2);
      continue;
    }
    lua_remove(L, -2);
    const lua_Integer n = lua_Integer(lua_rawlen(L, -1));
    for (lua_Integer h = 1; h <= n && m.L != nullptr; h++) {
      if (lua_rawgeti(L, -1, h) != LUA_TFUNCTION) {
        lua_pop(L, 1);
        continue;
      }
      va_list copy; // (a local: its address is a va_list* everywhere)
      va_copy(copy, ap);
      Args args{fmt, &copy, filter, nargs};
      Job job{pushEventArgs, nullptr, &args, 1};
      if (table != nullptr) {
        table->args = args;
        job = Job{pushTableArgs, tableAfter, table, 1};
      }
      const bool ok = callWith(m, job);
      va_end(copy);
      if (!ok) {
        break; // stopped (its state is gone)
      }
      if (table != nullptr) {
        continue; // (tableAfter took the result)
      }
      if (filter != nullptr && sFull && lua_isnumber(L, -1)) {
        // clamped to an int, as every computer converts alike (a cast of one out of
        // range, math.huge or a NaN, differs between x86 and ARM: online's lockstep)
        if (lua_isinteger(L, -1)) {
          const lua_Integer v = lua_tointeger(L, -1);
          *filter = int(std::clamp<lua_Integer>(v, INT_MIN, INT_MAX));
        } else {
          const lua_Number v = lua_tonumber(L, -1);
          if (v == v) { // (a NaN: the value as it was)
            *filter = v <= double(INT_MIN) ? INT_MIN : v >= double(INT_MAX) ? INT_MAX : int(v);
          }
        }
      }
      lua_pop(L, 1);
    }
    if (m.L != nullptr) {
      lua_pop(L, 1);
    }
  }
}

// The console's Reload, the game's frame: a fresh set of the same mods.
void reloadAll() {
  for (auto& m : sMods) {
    m->carried.clear(); // (Reload starts each mod afresh, dev mode's carried state too)
    m->haveCarried = false;
    if (!m->spec.folder.empty()) {
      std::map<std::string, std::string> files;
      SDL_Time newest = 0;
      int count = 0;
      scanFolder(m->spec.folder, "lua", &files, newest, count);
      m->spec.files = std::move(files);
      m->newest = newest;
      m->fileCount = count;
      m->hash = modHash(m->spec);
    }
    closeMod(*m);
    m->state = PORT_LUA_NONE;
  }
  for (auto& m : sMods) {
    openMod(*m);
  }
  recomputeHash();
  console("every Lua mod started again", false);
}

void drawHud(void*) {
  std::lock_guard lock(sHudLock);
  for (const HudItem& h : sHudShown) {
    if (h.text) {
      if (h.shadow) {
        portModHostDrawText(h.x + 1.5f, h.y + 1.5f, h.size, 0x00000000u | ((h.rgba & 0xFF) * 3 / 4), h.s.c_str());
      }
      portModHostDrawText(h.x, h.y, h.size, h.rgba, h.s.c_str());
    } else {
      portModHostDrawRect(h.x, h.y, h.w, h.h, h.rgba);
    }
  }
}

struct Register {
  Register() { portModHostAddDraw(drawHud, nullptr); }
} sRegister;

} // namespace

void portLuaSetMods(std::vector<PortLuaModSpec> mods) {
  std::lock_guard lock(sPendingLock);
  sHash = portLuaHashOf(mods); // (what the hello carries from now)
  sPending = std::move(mods);
  sHavePending = true;
}

std::string portLuaHashOf(const std::vector<PortLuaModSpec>& mods) {
  if (mods.empty()) {
    return {};
  }
  uint64_t h = 0xcbf29ce484222325ull;
  for (const auto& spec : mods) {
    h = fnvString(h, modHash(spec));
  }
  char text[24];
  std::snprintf(text, sizeof(text), "%016llx", (unsigned long long)h);
  return text;
}

extern "C" {

int portLuaActive(void) { return !sMods.empty() || sHavePending; }

void portLuaFrame(void) {
  sFrame++;
  {
    // Lua dev mode: the Mods tab's setting (lua_console.cpp), off by default
    static int* sDevSetting = portSettingsDeclare("lua_dev", 0, 0, 1);
    const bool dev = *sDevSetting != 0 && portLabOn("lua_dev");
    if (sDevMode.exchange(dev) != dev) {
      console(dev ? "Lua dev mode on: a folder mod reloads in place when its Lua files change"
                  : "Lua dev mode off",
              false);
    }
  }
  sOnline = portStateSyncLinked();
  sFull = sessionFull();
  // Online and in a replay, the set the run started with stays: a mod turned on or off,
  // moved or reloaded from the Mods tab meanwhile (one player's alone, or not in the
  // recording) waits until the run is over. The first frame's is the start's own.
  static bool sFirstFrame = true;
  const bool locked = (sOnline || portReplayActive()) && !sFirstFrame;
  sFirstFrame = false;
  {
    std::vector<PortLuaModSpec> pending;
    bool have = false;
    {
      std::lock_guard lock(sPendingLock);
      if (sHavePending && !locked) {
        pending = std::move(sPending);
        sPending.clear();
        sHavePending = false;
        have = true;
      }
    }
    if (have) {
      swapIn(std::move(pending));
    }
  }
  if (!locked && !sOnline) {
    devSwapTest();
    if (sReloadAll.exchange(false)) {
      reloadAll();
    } else if (sDevMode && sFrame % kReloadEvery == 0) {
      hotReload(); // (Lua dev mode only: the folders aren't looked at otherwise)
    }
  } else {
    sReloadAll = false;
  }
  refreshDevErrors();
  sHudBuild.clear();
  applySnap(); // (a state loaded at the last frame's end)
  resolveLooks(); // (mods started, stopped or gone)
  if (!portLuaActive()) {
    // the last Lua mod turned off or removed: no frame end swaps the HUD any more (lua_game_aurora.c's framePost
    // runs only while one is active), so what it drew last would stay on screen
    std::lock_guard lock(sHudLock);
    sHudShown.clear();
  }
}

unsigned portLuaSnapTake(void) {
  std::string data;
  for (auto& mp : sMods) {
    LuaMod& m = *mp;
    if (!runs(m) || m.keepSave == LUA_NOREF || m.depth > 0) {
      continue;
    }
    lua_rawgeti(m.L, LUA_REGISTRYINDEX, m.keepSave);
    if (!call(m, 0, 1)) {
      continue; // (stopped)
    }
    std::string value, why;
    std::set<const void*> seen;
    if (!pack(m.L, -1, value, 0, seen, why)) {
      console(m.spec.id + ": what its ttyd.keep returned can't be kept with the state: " + why, true);
      value.clear();
    }
    lua_pop(m.L, 1);
    if (!value.empty()) {
      appendString(data, m.spec.id);
      appendString(data, m.hash);
      appendString(data, value);
    }
  }
  if (data.empty()) {
    return 0;
  }
  const auto last = sSnaps.find(sSnapLast);
  if (last != sSnaps.end() && last->second.data == data) {
    last->second.used = ++sSnapClock; // (unchanged since the last state: most of rewind's)
    return sSnapLast;
  }
  if (++sSnapNext == 0) {
    sSnapNext = 1;
  }
  sSnapTotal += data.size();
  sSnaps[sSnapNext] = Snap{std::move(data), ++sSnapClock};
  sSnapLast = sSnapNext;
  dropOldSnaps();
  return sSnapLast;
}

void portLuaSnapPut(unsigned id, int kind) {
  if (sMods.empty()) {
    return;
  }
  sSnapPending = id;
  sSnapPendingKind = kind;
}

void portLuaSnapPin(int slot, unsigned id) {
  if (slot >= 0 && slot < kSnapPins) {
    sSnapPins[slot] = id;
    dropOldSnaps();
  }
}

void portLuaFrameEnd(void) {
  partyStep(); // (a party mode's words, frame and reports: before the HUD, so it draws this frame's state)
  portLuaEvent("hud", "");
  partyHud();
  std::lock_guard lock(sHudLock);
  sHudShown.swap(sHudBuild);
}

void portLuaEvent(const char* event, const char* fmt, ...) {
  if (sMods.empty()) {
    return;
  }
  va_list ap;
  va_start(ap, fmt);
  dispatch(event, fmt, ap, nullptr);
  va_end(ap);
}

int portLuaFilterInt(const char* event, int value, const char* fmt, ...) {
  if (sMods.empty()) {
    return value;
  }
  va_list ap;
  va_start(ap, fmt);
  dispatch(event, fmt, ap, &value);
  va_end(ap);
  return value;
}

void portLuaFilterTable(const char* event, PortLuaTablePush push, PortLuaTableRead read, void* user, const char* fmt,
                        ...) {
  if (sMods.empty() || push == nullptr) {
    return;
  }
  TableArgs table{{}, push, read, user};
  va_list ap;
  va_start(ap, fmt);
  dispatch(event, fmt, ap, nullptr, &table);
  va_end(ap);
}

const char* portLuaUnitKindName(int kind) { return port_evt::unitKindName(kind); }

int portLuaSkinChoice(int party) { return party >= 1 && party <= 7 ? sSkinChoice[party].load() : -2; }

int portLuaCostumeChoice(void) { return sCostumeChoice.load(); }

int portLuaListening(const char* event) {
  for (const auto& m : sMods) {
    if (runs(*m) && m->events.count(event) != 0) {
      return 1;
    }
  }
  return 0;
}

int portLuaWritesAllowed(void) { return sFull ? 1 : 0; }

int portLuaRule(const char* key, int* value) {
  if (!sFull) {
    return 0;
  }
  for (const auto& m : sMods) {
    if (m->L == nullptr) {
      continue;
    }
    for (const auto& [k, v] : m->rules) {
      if (k == key) {
        *value = v;
        return 1; // the first mod's
      }
    }
  }
  return 0;
}

int portLuaModState(const char* modId, const char** error) {
  *error = nullptr;
  for (const auto& m : sMods) {
    if (m->spec.id != modId) {
      continue;
    }
    if (m->state == PORT_LUA_FAILED) {
      *error = m->error.c_str();
      return PORT_LUA_FAILED;
    }
    if (m->L != nullptr && !sFull) {
      return m->spec.hudOnline ? PORT_LUA_HUD_ONLY : PORT_LUA_PAUSED;
    }
    return m->L != nullptr ? PORT_LUA_RUNNING : PORT_LUA_NONE;
  }
  return PORT_LUA_NONE;
}

int portLuaConsoleCount(void) {
  std::lock_guard lock(sConsoleLock);
  return int(sConsole.size());
}

const char* portLuaConsoleLine(int i, int* error) {
  static std::string line;
  std::lock_guard lock(sConsoleLock);
  if (i < 0 || i >= int(sConsole.size())) {
    return nullptr;
  }
  line = sConsole[size_t(i)].text;
  if (error != nullptr) {
    *error = sConsole[size_t(i)].error ? 1 : 0;
  }
  return line.c_str();
}

void portLuaConsoleClear(void) {
  std::lock_guard lock(sConsoleLock);
  sConsole.clear();
}

const char* portLuaLastError(unsigned long long* ticks) {
  static std::string copy;
  std::lock_guard lock(sConsoleLock);
  if (sLastError.empty()) {
    return nullptr;
  }
  copy = sLastError;
  *ticks = sLastErrorAt;
  return copy.c_str();
}

void portLuaReloadAll(void) { sReloadAll = true; }

int portLuaDevMode(void) { return sDevMode ? 1 : 0; }

int portLuaDevErrors(char* out, int size) {
  std::lock_guard lock(sDevErrorsLock);
  if (out != nullptr && size > 0) {
    std::snprintf(out, size_t(size), "%s", sDevErrors.c_str());
  }
  return int(std::count(sDevErrors.begin(), sDevErrors.end(), '\n'));
}

const char* portLuaDevReloaded(unsigned* framesAgo) {
  static std::string copy;
  std::lock_guard lock(sDevErrorsLock);
  if (sDevReloaded.empty()) {
    return nullptr;
  }
  copy = sDevReloaded;
  *framesAgo = sFrame - sDevReloadedAt;
  return copy.c_str();
}

const char* portLuaHash(void) {
  static std::string copy;
  std::lock_guard lock(sPendingLock);
  copy = sHash;
  return copy.c_str();
}

void portLuaDraw(void) { drawHud(nullptr); }

// --- party modes online ---

// (a Lab: none offered while it is off, port/include/port/labs.h)
int portLuaPartyCount(void) { return portLabOn("lua_party") ? int(sModes.size()) : 0; }

const char* portLuaPartyName(int i) { return i >= 0 && i < int(sModes.size()) ? sModes[size_t(i)].name.c_str() : ""; }

const char* portLuaPartyRules(int i) {
  return i >= 0 && i < int(sModes.size()) ? sModes[size_t(i)].rules.c_str() : "";
}

int portLuaPartyPlayers(int i) { return i >= 0 && i < int(sModes.size()) ? sModes[size_t(i)].players : 2; }

int portLuaPartyStart(int i, const char** why) {
  *why = nullptr;
  if (!portOnlineLabOr("lua_party", "a Lua party mode's start")) { // (every way in: the page, $TTYD_LUA_PARTY_START)
    *why = "Party modes from Lua mods are in Labs: switch them on there first.";
    return 0;
  }
  if (portStateSyncPartyRole() != 1) {
    *why = portStateSyncPartyRole() == 2 ? "The host starts party modes: you go straight in."
                                         : "Party modes are played online: host a room first.";
    return 0;
  }
  if (sRun.phase != PORT_LUA_PARTY_OFF) {
    *why = "A party mode is running: stop it first.";
    return 0;
  }
  if (!sFull || !portStateSyncLuaSame()) {
    *why = "Every player needs the same Lua mods, with the same options: the room's differ.";
    return 0;
  }
  if (i < 0 || i >= int(sModes.size()) || !runs(*sModes[size_t(i)].mod)) {
    *why = "That mode isn't there any more.";
    return 0;
  }
  PartyMode& pm = sModes[size_t(i)];
  unsigned asked = 0;
  int count = 1;
  for (int p = 2; p <= SS_PLAYERS; p++) {
    if (portStateSyncPlayerInRoom(p)) {
      asked |= 1u << p;
      count++;
    }
  }
  if (count < pm.players) {
    *why = "This mode takes more players than the room has.";
    return 0;
  }
  uint32_t session = 0;
  if (!ssNetRandom(&session, sizeof(session)) || session == 0) {
    session = uint32_t(SDL_GetTicks()) * 2654435761u | 1u;
  }
  startRun(pm, true, session);
  sRun.phase = PORT_LUA_PARTY_ASKING;
  sRun.asked = asked;
  sRun.joined = 1u << 1;
  sRun.askFrame = sFrame;
  std::string rest;
  rest += char(std::min<size_t>(pm.mod->spec.id.size(), 255));
  rest += pm.mod->spec.id.substr(0, 255);
  rest += char(pm.id.size());
  rest += pm.id;
  sendWord(SS_ALL, PK_OFFER, rest);
  partyLog("%s asked of everyone (%d in the room)", pm.id.c_str(), count);
  return 1;
}

int portLuaPartyStartId(const char* id, const char** why) {
  for (size_t i = 0; i < sModes.size(); i++) {
    if (sModes[i].id == id) {
      return portLuaPartyStart(int(i), why);
    }
  }
  *why = "No running mod has that mode.";
  return 0;
}

int portLuaPartyStop(const char** why) {
  *why = nullptr;
  if (sRun.phase == PORT_LUA_PARTY_OFF) {
    *why = "No party mode is running.";
    return 0;
  }
  if (!sRun.host) {
    *why = "The host stops party modes.";
    return 0;
  }
  partyLog("%s stopped by the host", sRun.modeId.c_str());
  hostEnd(true);
  return 1;
}

int portLuaPartyNow(const char** name, int* index) {
  if (name != nullptr) {
    *name = sRun.phase != PORT_LUA_PARTY_OFF ? sRun.name.c_str() : nullptr;
  }
  if (index != nullptr) {
    *index = -1;
    for (size_t i = 0; sRun.phase != PORT_LUA_PARTY_OFF && i < sModes.size(); i++) {
      if (sModes[i].mod == sRun.mod && sModes[i].id == sRun.modeId) {
        *index = int(i);
      }
    }
  }
  return sRun.phase;
}

int portLuaPartyHolds(void) { return sRun.phase == PORT_LUA_PARTY_ON && sRun.apart ? 1 : 0; }

void portLuaPartyRel(int from, const unsigned char* p, size_t n) {
  if (!portLabOn("lua_party")) {
    return; // (a Lab off: a host's offer goes unheard, as by a game before it)
  }
  std::lock_guard lock(sPartyLock);
  if (sPartyIn.size() < 256) { // (a game with no Lua mods running never takes them: never more than this)
    sPartyIn.emplace_back(from, std::string(reinterpret_cast<const char*>(p), n));
  }
}

unsigned portLuaPartyResults(const char** title, int* stopped, int* rows) {
  *title = sResults.title.c_str();
  *stopped = sResults.stopped ? 1 : 0;
  *rows = int(sResults.rows.size());
  return sResults.serial;
}

int portLuaPartyResultRow(int i, int* player, long long* score, const char** text) {
  if (i < 0 || i >= int(sResults.rows.size())) {
    return 0;
  }
  const ResultRow& r = sResults.rows[size_t(i)];
  *player = r.player;
  *score = r.score;
  *text = r.text.c_str();
  return 1;
}

} // extern "C"
