// Test commands for the macOS build only; the iOS app does not contain them.
//
// The retail executable still has the developers' debug commands, though nothing calls them.
// "complete" in the input script (input_script.cpp) runs ForceMissionComplete (sub_822DAB50, which
// ends the mission the mission manager at 0x8262CEB8 is running), so every level can be loaded and
// its shaders recorded without playing the story to its end.
//
// Addresses belong to default.xex 0.0.0.2 (title 45410955, media 0F058029).

#include "hpdh2_pch.h"

#include <atomic>
#include <cstdio>

namespace {
std::atomic<bool> g_complete_mission{false};
}

void RequestMissionComplete() { g_complete_mission = true; }

REX_EXTERN(sub_822DAB50);

// The game's XInputGetState wrapper, called every frame by its own thread: a safe place to run the
// command, with the caller's registers put back afterwards.
REX_EXTERN(__imp__sub_8237ACB0);
REX_HOOK_RAW(sub_8237ACB0) {
  if (g_complete_mission.exchange(false)) {
    PPCContext saved = ctx;
    ctx.r1.u64 -= 512;
    sub_822DAB50(ctx, base);
    ctx = saved;
    std::fprintf(stderr, "test command: mission completed\n");
  }
  __imp__sub_8237ACB0(ctx, base);
}
