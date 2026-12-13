// HP - DH1: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.4 (title 454108F9, media 17BE1865),
// as pinned in disc-manifest.json.

#include "hpdh1_pch.h"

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
// sub_8227E838 with a wait record that sub_8227E740 set up (+0 device, +4 reason, +20 start
// timebase). It pauses with 32 db16cyc instructions, checks for a GPU hang, and returns 1 to keep
// waiting. The pause translates to nothing, so the waiting thread would spin a whole core (the
// same check as WWE 2K17's sub_82B80C30). A check that says "keep waiting" yields during the first
// millisecond of a wait, so short waits end as soon as the GPU catches up, and sleeps 0.1 ms at a
// time after that.
REX_EXTERN(__imp__sub_8227E838);
REX_HOOK_RAW(sub_8227E838) {
  using Clock = std::chrono::steady_clock;
  thread_local uint32_t wait_record = 0;
  thread_local uint32_t wait_started_tb = 0;
  thread_local Clock::time_point wait_started;
  const uint32_t record = ctx.r3.u32;
  __imp__sub_8227E838(ctx, base);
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
