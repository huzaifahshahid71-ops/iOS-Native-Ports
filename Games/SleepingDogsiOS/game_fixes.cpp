// Sleeping Dogs: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.10 (title 53510811, media 76B40B17),
// as pinned in disc-manifest.json.

#include "sleepingdogs_pch.h"

#include <sched.h>
#include <strings.h>
#include <time.h>

#include <chrono>
#include <cstdint>
#include <cstring>

#include <rex/logging/log_category.h>

namespace {

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

}  // namespace

// The XDK Direct3D library waits for the GPU (ring buffer space, fences) in loops that call
// sub_82BB83F0 with a wait record its callers set up (+0 device, +4 reason, +20 start timebase).
// It pauses with 32 db16cyc instructions, checks for a GPU hang, and returns 1 to keep waiting.
// The pause translates to nothing, so a waiting thread would spin a whole core. A check that says
// "keep waiting" yields during the first millisecond of a wait, so short waits end as soon as the
// GPU catches up, and sleeps 0.1 ms at a time after that.
REX_EXTERN(__imp__sub_82BB83F0);
REX_HOOK_RAW(sub_82BB83F0) {
  using Clock = std::chrono::steady_clock;
  thread_local uint32_t wait_record = 0;
  thread_local uint32_t wait_started_tb = 0;
  thread_local Clock::time_point wait_started;
  const uint32_t record = ctx.r3.u32;
  __imp__sub_82BB83F0(ctx, base);
  if (ctx.r3.u32 == 0) {
    return;
  }
  const uint32_t started_tb = LoadWord(base, record + 20);
  const auto now = Clock::now();
  if (record != wait_record || started_tb != wait_started_tb) {
    wait_record = record;
    wait_started_tb = started_tb;
    wait_started = now;
  }
  if (now - wait_started < std::chrono::milliseconds(1)) {
    sched_yield();
  } else {
    const timespec pause = {0, 100000};
    nanosleep(&pause, nullptr);
  }
}

// Opens a save or add-on under a drive name: XContentCreate(user index, root name, content data,
// flags, disposition, license mask, overlapped).
//
// While signing in, the game asks where its saves are stored (sub_8250A4B8): it opens the first
// one it finds under the name "GAME", reads the device type and closes it. "GAME" is the drive the
// title itself runs from, so the name is taken. The runtime only warns that it cannot link the
// name, carries on, and on the close removes the disc's own game: link and closes every file open
// on the disc. All later disc reads failed, and the game crashed on the first data file after the
// title screen, on every launch that found a save or the options written by an earlier one.
// Refusing the name leaves the disc alone; the game then behaves as it does with no saves.
REX_EXTERN(__imp__sub_82BDA5E8);
REX_HOOK_RAW(sub_82BDA5E8) {
  constexpr uint32_t kErrorAlreadyExists = 183;
  if (ctx.r4.u32 && strcasecmp(reinterpret_cast<const char*>(base + ctx.r4.u32), "game") == 0) {
    REXLOG_INFO("XContentCreate under 'GAME' refused: the disc uses that name");
    ctx.r3.u64 = kErrorAlreadyExists;
    return;
  }
  __imp__sub_82BDA5E8(ctx, base);
}
