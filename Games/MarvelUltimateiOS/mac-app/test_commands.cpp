// Test commands for the macOS build only; the iOS app does not contain them.
//
// The retail executable still has the developers' command console, though no key opens it. A line
// "console <command>" in the input script (input_script.cpp) runs one command there, so that every
// zone can be loaded and its shaders recorded without playing the story to its end:
//
//   console loadmap act2/murder/murder1 0 0     load a zone, keeping the team
//   console runscript reviveTeam()              any call of the game's script language
//
// Addresses belong to default.xex 0.0.0.3 (title 415607DA, media 5A20A6D4).

#include "marvelultimate_pch.h"

#include <cstdio>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <utility>

namespace {
std::mutex g_mutex;
std::deque<std::string> g_commands;
}  // namespace

void RequestConsoleCommand(const std::string& command) {
  std::lock_guard lock(g_mutex);
  g_commands.push_back(command);
}

REX_EXTERN(sub_82359770);  // returns the console

// Called once a frame by the main loop, between frames: a safe place to run a command, with the
// caller's registers put back afterwards.
REX_EXTERN(__imp__sub_82356230);
REX_HOOK_RAW(sub_82356230) {
  std::string command;
  {
    std::lock_guard lock(g_mutex);
    if (!g_commands.empty()) {
      command = std::move(g_commands.front());
      g_commands.pop_front();
    }
  }
  if (!command.empty() && command.size() < 127) {
    std::fprintf(stderr, "test command: %s\n", command.c_str());
    PPCContext saved = ctx;
    ctx.r1.u64 -= 1024;
    const uint32_t text = ctx.r1.u32 + 512;
    std::memcpy(base + text, command.c_str(), command.size() + 1);
    sub_82359770(ctx, base);
    ctx.r4.u64 = text;
    // Entry 7 of the console's function table queues a line; the game's own loadMap uses it.
    const uint32_t run = REX_LOAD_U32(REX_LOAD_U32(ctx.r3.u32) + 28);
    ctx.ctr.u64 = run;
    rex::ppc::ResolveFunction(run)(ctx, base);
    ctx = saved;
  }
  __imp__sub_82356230(ctx, base);
}
