// Test commands for the macOS build only; the iOS app does not contain them.
//
// Lines in the input script (input_script.cpp) reach them, so that every level can be loaded and
// its shaders recorded without playing the story to its end:
//
//   level <index> [checkpoint]  from the menus, loads a level the way the level select does
//                          (sub_88585D18 in gamelogic.dll): 1 to 11 the levels, 12 the last one,
//                          13 the tutorial; with a checkpoint, the level starts there, as
//                          Continue does (sub_8827E098)
//   checkpoint <number>    in a level: takes that checkpoint (numbers only go up, as in play) and
//                          starts again from it
//   poke <address> <word>  writes a big-endian word to guest memory (both in hexadecimal)
//
// Addresses belong to gamelogic.dll and default.xex 0.0.0.1 (title 41560881, media 06AAF6AB).

#include "spidermansd_pch.h"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <utility>
#include <vector>

namespace {

constexpr uint32_t kObjectTable = 0x886EA71C;   // pointer to the engine's object functions
constexpr uint32_t kMessageTable = 0x886EA730;  // pointer to the engine's message functions
constexpr uint32_t kCurrentLevel = 0x886DB18C;
constexpr uint32_t kLastLevel = 0x886F832C;
constexpr uint32_t kSavedLevel = 0x886DB190;
constexpr uint32_t kSavedCheckpoint = 0x886DB194;  // 255: none
constexpr uint32_t kLevelToZone = 0x88584C08;   // level index -> the level's main zone
constexpr uint32_t kSavedSection = 0x886F8410;
constexpr uint32_t kRunningLevel = 0x886DB25C;  // handle of the level object
constexpr uint32_t kRespawn = 0x8826B380;       // (0, 0): starts again at the last checkpoint
constexpr uint32_t kScratch = 64;               // free bytes above the stack frame we make

std::atomic<int> g_level{-1};
std::atomic<int> g_checkpoint{255};
std::atomic<int> g_take_checkpoint{-1};
std::mutex g_mutex;
std::vector<std::pair<uint32_t, uint32_t>> g_pokes;

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

void StoreWord(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, sizeof(value));
}

void CallGuest(uint32_t address, PPCContext& ctx, uint8_t* base) {
  rex::ppc::ResolveFunction(address)(ctx, base);
}

void LoadLevel(PPCContext& ctx, uint8_t* base, uint32_t level) {
  ctx.r3.u64 = level;
  CallGuest(kLevelToZone, ctx, base);
  const uint32_t zone = ctx.r3.u32;
  StoreWord(base, kCurrentLevel, level);
  StoreWord(base, kLastLevel, level);
  StoreWord(base, kSavedLevel, level);
  StoreWord(base, kSavedCheckpoint, static_cast<uint32_t>(g_checkpoint.load()));
  ctx.r3.u64 = 257;
  ctx.r4.u64 = 0x664A81D3;
  CallGuest(LoadWord(base, LoadWord(base, kObjectTable) + 204), ctx, base);
  const uint32_t receiver = ctx.r3.u32;
  StoreWord(base, ctx.r1.u32 + kScratch, zone);
  ctx.r4.u64 = 0;
  ctx.r5.u64 = 0x71CC1D51;  // "load this zone"
  ctx.r6.u64 = ctx.r1.u32 + kScratch;
  ctx.r7.u64 = 4;
  ctx.r8.u64 = 0;
  CallGuest(LoadWord(base, LoadWord(base, kMessageTable) + 40), ctx, base);
  std::fprintf(stderr, "test command: level %u, zone %u, receiver %08X\n", level, zone, receiver);
}

// Sends a message with a one-word parameter to an object right away.
void Send(PPCContext& ctx, uint8_t* base, uint32_t object, uint32_t message, uint32_t word) {
  StoreWord(base, ctx.r1.u32 + kScratch, word);
  ctx.r3.u64 = object;
  ctx.r4.u64 = 0;
  ctx.r5.u64 = message;
  ctx.r6.u64 = ctx.r1.u32 + kScratch;
  CallGuest(LoadWord(base, LoadWord(base, kMessageTable)), ctx, base);
}

void TakeCheckpoint(PPCContext& ctx, uint8_t* base, uint32_t number) {
  Send(ctx, base, LoadWord(base, kRunningLevel), 0x089DEC2E, number);  // "take this checkpoint"
  std::fprintf(stderr, "test command: checkpoint %u asked, %u taken, section %d\n", number,
               LoadWord(base, kSavedCheckpoint), LoadWord(base, kSavedSection));
  if (LoadWord(base, kSavedCheckpoint) != number) {
    return;
  }
  ctx.r3.u64 = 0;
  ctx.r4.u64 = 0;
  CallGuest(kRespawn, ctx, base);
}

}  // namespace

void RequestCheckpoint(int number) { g_take_checkpoint = number; }

void RequestLevel(int level, int checkpoint) {
  g_checkpoint = checkpoint;
  g_level = level;
}

void RequestPoke(uint32_t address, uint32_t word) {
  std::lock_guard lock(g_mutex);
  g_pokes.emplace_back(address, word);
}

// The game's XInputGetState wrapper, called every frame by the game's own main loop: a safe place
// to run the commands, with the caller's registers put back afterwards.
REX_EXTERN(__imp__sub_8221FC38);
REX_HOOK_RAW(sub_8221FC38) {
  {
    std::lock_guard lock(g_mutex);
    for (const auto& [address, word] : g_pokes) {
      std::fprintf(stderr, "test command: %08X was %08X, now %08X\n", address,
                   LoadWord(base, address), word);
      StoreWord(base, address, word);
    }
    g_pokes.clear();
  }
  if (const int level = g_level.exchange(-1); level >= 0) {
    const PPCContext saved = ctx;
    ctx.r1.u64 -= 512;
    LoadLevel(ctx, base, static_cast<uint32_t>(level));
    ctx = saved;
  }
  if (const int number = g_take_checkpoint.exchange(-1); number >= 0) {
    const PPCContext saved = ctx;
    ctx.r1.u64 -= 512;
    TakeCheckpoint(ctx, base, static_cast<uint32_t>(number));
    ctx = saved;
  }
  __imp__sub_8221FC38(ctx, base);
}
