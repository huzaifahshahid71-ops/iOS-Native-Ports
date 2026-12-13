// Test commands for the macOS build only; the iOS app does not contain them.
//
// The game's menus, missions and loading are Lua 5.1 scripts, and the retail executable still has
// the Lua compiler. A line "console lua <code>" or "console file <path>" in the input script
// (input_script.cpp) runs a chunk in the game's script machine, between two frames of its main
// loop, and prints what the chunk returns. That opens missions without playing up to them, so that
// more of the game can be loaded and its shaders recorded.
//
// Addresses belong to default.xex 0.0.0.1 (title 534507F2, media 3A8D6F4B).

#include "ironman_pch.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>

namespace {
constexpr uint32_t kScriptMachine = 0x82927B28;  // +4: lua_State (+8: top of the stack)
std::mutex g_mutex;
std::string g_code;
std::atomic<bool> g_has_code{false};

// The game's malloc and free, and "run this text as a chunk" (machine, state, name, text, length).
REX_EXTERN(sub_826068B8);
REX_EXTERN(sub_82606858);
REX_EXTERN(sub_821122F0);

void RunChunk(PPCContext& ctx, uint8_t* base, const std::string& code) {
  const uint32_t state = REX_LOAD_U32(kScriptMachine + 4);
  if (!state) {
    std::fprintf(stderr, "lua: no script machine yet\n");
    return;
  }
  // Errors come back as text instead of reaching the game's own handler, which drops them.
  const std::string text = "local f,e=loadstring([=====[" + code +
                           "]=====]) if not f then return e end "
                           "local ok,r=pcall(f) return (ok and '' or 'ERROR ')..tostring(r)";
  const PPCContext saved = ctx;
  ctx.r1.u64 -= 256;
  ctx.r3.u64 = text.size() + 16;
  sub_826068B8(ctx, base);
  const uint32_t buffer = ctx.r3.u32;
  if (buffer) {
    std::memcpy(base + buffer, "=test", 6);
    std::memcpy(base + buffer + 8, text.c_str(), text.size() + 1);
    const uint32_t top = REX_LOAD_U32(state + 8) - REX_LOAD_U32(state + 32);
    ctx.r3.u64 = kScriptMachine;
    ctx.r4.u64 = state;
    ctx.r5.u64 = buffer;
    ctx.r6.u64 = buffer + 8;
    ctx.r7.u64 = text.size();
    ctx.r8.u64 = 1;
    sub_821122F0(ctx, base);
    if (ctx.r3.u32 & 0xFF) {
      const uint32_t value = REX_LOAD_U32(state + 8) - 8;
      const bool is_string = REX_LOAD_U32(value + 4) == 4;
      std::fprintf(stderr, "lua: %s\n", is_string
          ? reinterpret_cast<const char*>(base + REX_LOAD_U32(value) + 16) : "(no text)");
    } else {
      std::fprintf(stderr, "lua: the chunk did not run\n");
    }
    REX_STORE_U32(state + 8, REX_LOAD_U32(state + 32) + top);
    ctx.r3.u64 = buffer;
    sub_82606858(ctx, base);
  }
  ctx = saved;
}
}  // namespace

void RequestConsoleCommand(const std::string& command) {
  std::istringstream words(command);
  std::string name, rest;
  words >> name;
  std::getline(words >> std::ws, rest);
  if (name == "file") {
    std::ifstream in(rest);
    std::stringstream text;
    text << in.rdbuf();
    rest = text.str();
  } else if (name != "lua") {
    std::fprintf(stderr, "test commands: no command '%s'\n", name.c_str());
    return;
  }
  std::lock_guard lock(g_mutex);
  g_code = rest;
  g_has_code.store(true);
}

// The script machine's garbage collection step, once per pass of the main loop.
REX_EXTERN(__imp__sub_82112138);
REX_HOOK_RAW(sub_82112138) {
  if (g_has_code.exchange(false)) {
    std::string code;
    {
      std::lock_guard lock(g_mutex);
      code = g_code;
    }
    RunChunk(ctx, base, code);
  }
  __imp__sub_82112138(ctx, base);
}
