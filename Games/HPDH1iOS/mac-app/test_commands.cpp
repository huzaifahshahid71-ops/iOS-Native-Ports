// Test commands for the macOS build only; the iOS app does not contain them.
//
// The retail executable still has the developers' debug commands and a loader that takes a mission
// by name, though no menu reaches them. Two lines in the input script (input_script.cpp) use them,
// so that every level can be loaded and its shaders recorded without playing the story to its end:
//
//   complete         runs ForceMissionComplete (sub_82226FA0) on the mission in progress
//   mission <name>   runs Game::LoadLocationAndMission (sub_8226B338) for a mission of the story
//                    flow: sp1, tw1, apth2, kt5, mim3, enc_04, sd1a, ...
//                    Use it during play: loaded over a mission's closing cutscene, the game froze.
//
// Addresses belong to default.xex 0.0.0.4 (title 454108F9, media 17BE1865).

#include "hpdh1_pch.h"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <tuple>
#include <utility>


namespace {

constexpr uint32_t kMissionManager = 0x823E1180;  // pointer to the mission manager
constexpr uint32_t kGame = 0x823EA86C;            // pointer to the Game object

std::atomic<bool> g_complete_mission{false};
std::mutex g_mutex;
std::string g_mission;

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

// The story flow is a list of nodes (+0 next, +16 mission count, +20 mission names, +44 their
// locations, both 8 bytes apart) starting at +1252 of the mission manager and ending at +1324. The
// game empties it at times, but the names are constants of the executable, so they are kept here
// from the first time the list is seen.
std::map<std::string, std::pair<uint32_t, uint32_t>> g_missions;  // name: mission, location

void ReadStory(const uint8_t* base) {
  const uint32_t manager = LoadWord(base, kMissionManager);
  if (!manager) {
    return;
  }
  int nodes = 0;
  for (uint32_t node = LoadWord(base, manager + 1252);
       node && node != manager + 1324 && ++nodes < 200; node = LoadWord(base, node)) {
    for (uint32_t i = 0; i < LoadWord(base, node + 16) && i < 3; ++i) {
      const uint32_t mission = LoadWord(base, node + 20 + 8 * i);
      const uint32_t location = LoadWord(base, node + 44 + 8 * i);
      if (mission && location) {
        g_missions[reinterpret_cast<const char*>(base + mission)] = {mission, location};
      }
    }
  }
}

bool FindMission(const uint8_t* base, const std::string& name, uint32_t& mission, uint32_t& location) {
  ReadStory(base);
  const auto found = g_missions.find(name);
  if (found == g_missions.end()) {
    return false;
  }
  std::tie(mission, location) = found->second;
  return true;
}

}  // namespace

void RequestMissionComplete() { g_complete_mission = true; }

void RequestMission(const std::string& name) {
  std::lock_guard lock(g_mutex);
  g_mission = name;
}

REX_EXTERN(sub_82226FA0);
REX_EXTERN(sub_8226B338);

// The game's XInputGetState wrapper, called every frame by its own thread: a safe place to run the
// commands, with the caller's registers put back afterwards.
REX_EXTERN(__imp__sub_82278998);
REX_HOOK_RAW(sub_82278998) {
  if (g_missions.empty()) {
    ReadStory(base);
  }
  if (g_complete_mission.exchange(false)) {
    PPCContext saved = ctx;
    ctx.r1.u64 -= 512;
    sub_82226FA0(ctx, base);
    ctx = saved;
    std::fprintf(stderr, "test command: mission completed\n");
  }
  std::string name;
  {
    std::lock_guard lock(g_mutex);
    name.swap(g_mission);
  }
  if (uint32_t mission = 0, location = 0; !name.empty()) {
    if (FindMission(base, name, mission, location)) {
      std::fprintf(stderr, "test command: loading mission %s in %s\n", name.c_str(),
                   reinterpret_cast<const char*>(base + location));
      PPCContext saved = ctx;
      ctx.r1.u64 -= 512;
      ctx.r3.u64 = LoadWord(base, kGame);
      ctx.r4.u64 = location;
      ctx.r5.u64 = mission;
      ctx.r6.u64 = 1;
      ctx.r7.u64 = 0;
      ctx.r8.u64 = 1;
      ctx.r9.u64 = 0;
      ctx.r10.s64 = -1;
      sub_8226B338(ctx, base);
      ctx = saved;
    } else {
      std::fprintf(stderr, "test command: no mission %s\n", name.c_str());
    }
  }
  __imp__sub_82278998(ctx, base);
}
