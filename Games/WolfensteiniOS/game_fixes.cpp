// Wolfenstein: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.1 (title 415607DE), as pinned in disc-manifest.json.

#include "wolfenstein_pch.h"

#include <sched.h>
#include <time.h>

#include <array>
#include <chrono>

#include <rex/logging/log_category.h>

// The XDK Direct3D library waits for the GPU (ring buffer space, fences, the swap) in loops that
// start with sub_824D6438 and then call sub_824D6548 until the GPU has caught up. The check looks
// for a GPU hang and returns 1 to keep waiting, and the loops pause with db16cyc instructions,
// which translate to nothing, so the waiting thread would spin a host core. A check that says
// "keep waiting" yields during the first millisecond of a wait, so short waits end as soon as the
// GPU catches up, and sleeps 0.1 ms at a time after that.
namespace {
using Clock = std::chrono::steady_clock;
thread_local Clock::time_point g_gpu_wait_started;
}  // namespace

REX_EXTERN(__imp__sub_824D6438);
REX_HOOK_RAW(sub_824D6438) {
  g_gpu_wait_started = Clock::now();
  __imp__sub_824D6438(ctx, base);
}

REX_EXTERN(__imp__sub_824D6548);
REX_HOOK_RAW(sub_824D6548) {
  __imp__sub_824D6548(ctx, base);
  if (ctx.r3.u32 == 0) {
    return;
  }
  if (Clock::now() - g_gpu_wait_started < std::chrono::milliseconds(1)) {
    sched_yield();
  } else {
    const timespec pause = {0, 100000};
    nanosleep(&pause, nullptr);
  }
}

// D3DDevice_Swap, on the main thread: logs how evenly the game hands its pictures over, one line
// for every 300. At its 30 FPS cap an even pace is 33 ms.
REX_EXTERN(__imp__sub_824E3F00);
REX_HOOK_RAW(sub_824E3F00) {
  using namespace std::chrono_literals;
  static Clock::time_point previous;
  static std::array<u32, 4> gaps = {};
  static u32 pictures = 0;
  const Clock::time_point now = Clock::now();
  const auto gap = now - previous;
  ++gaps[gap < 25ms ? 0 : gap < 31ms ? 1 : gap < 36ms ? 2 : 3];
  previous = now;
  if (++pictures % 300 == 0) {
    REXLOG_INFO("Pacing: pictures after under 25 ms {}, 25 to 31 ms {}, 31 to 36 ms {}, more {}",
                gaps[0], gaps[1], gaps[2], gaps[3]);
    gaps.fill(0);
  }
  __imp__sub_824E3F00(ctx, base);
}
