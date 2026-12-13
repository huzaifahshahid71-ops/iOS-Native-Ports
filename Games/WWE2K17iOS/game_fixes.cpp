// WWE 2K17: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.1 (title 545408BA, media 4F44F525),
// as pinned in disc-manifest.json.

#include "wwe2k17_pch.h"

#include <sched.h>
#include <time.h>

#include <chrono>
#include <cstdint>
#include <cstring>

namespace {

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

}  // namespace

// The XDK Direct3D library waits for the GPU (ring buffer space, fences) in loops that call
// sub_82B80C30 with a wait record that sub_82B80B38 set up (+0 device, +4 reason, +20 start
// timebase). It pauses with 32 db16cyc instructions (about 2,000 cycles on the console), checks
// for a GPU hang, and returns 1 to keep waiting. The pause translates to nothing, so the render
// thread spun a whole core while it waited for the renderer's command thread (the same check as
// Prototype 2's sub_82C73C08 and NFS Most Wanted's sub_825A5B20). Most of that time is the
// ring-buffer wait in sub_82B84700 pacing frames: in the menus the GPU command thread was 3%
// busy while the render thread waited about 16 ms a frame. A check that says "keep waiting"
// yields during the first millisecond of a wait, so short waits end as soon as the GPU catches
// up, and sleeps 0.1 ms at a time after that.
REX_EXTERN(__imp__sub_82B80C30);
REX_HOOK_RAW(sub_82B80C30) {
  using Clock = std::chrono::steady_clock;
  thread_local uint32_t wait_record = 0;
  thread_local uint32_t wait_started_tb = 0;
  thread_local Clock::time_point wait_started;
  const uint32_t record = ctx.r3.u32;
  __imp__sub_82B80C30(ctx, base);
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
