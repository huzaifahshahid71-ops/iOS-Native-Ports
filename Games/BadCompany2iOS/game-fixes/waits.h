// Battlefield: Bad Company 2: waits that spin a core.

#pragma once

#include <sched.h>
#include <time.h>

#include <chrono>

namespace bfbc2 {

using WaitClock = std::chrono::steady_clock;

// Tracks one loop that polls on one thread. Turn() yields during the first millisecond of a wait,
// so a short one ends as soon as it can, and sleeps 0.1 ms at a time after that. A wait is a run
// of calls with the same key less than 2 ms apart.
struct PollingWait {
  u64 key = 0;
  WaitClock::time_point started;
  WaitClock::time_point last_turn;

  void Turn(u64 new_key) {
    const auto now = WaitClock::now();
    if (new_key != key || now - last_turn > std::chrono::milliseconds(2)) {
      key = new_key;
      started = now;
    }
    if (now - started < std::chrono::milliseconds(1)) {
      sched_yield();
    } else {
      const timespec pause = {0, 100000};
      nanosleep(&pause, nullptr);
    }
    last_turn = WaitClock::now();
  }
};

}  // namespace bfbc2

// The XDK Direct3D library waits for the GPU (ring buffer space, fences) in loops that call this
// check with a wait record in r3. It pauses with 32 db16cyc instructions, tests for a GPU hang and
// returns 1 to keep waiting. The pause translates to nothing, so the waiting thread spins.
#define BFBC2_D3D_WAIT_HOOK(kWaitCheck)             \
  REX_EXTERN(__imp__##kWaitCheck);                  \
  REX_HOOK_RAW(kWaitCheck) {                        \
    thread_local bfbc2::PollingWait wait;           \
    const u32 record = ctx.r3.u32;                  \
    __imp__##kWaitCheck(ctx, base);                 \
    if (ctx.r3.u32 != 0) {                          \
      wait.Turn(record);                            \
    }                                               \
  }
