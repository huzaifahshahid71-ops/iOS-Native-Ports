// King Kong: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.1 (title 555307D3), as pinned in disc-manifest.json.

#include "kingkong_pch.h"

#include <sched.h>
#include <time.h>

#include <chrono>

// The XDK Direct3D library waits for the GPU (ring buffer space, fences, the swap) in loops that
// start with sub_82121620 and then call sub_82121640 until the GPU has caught up. The check looks
// for a GPU hang and returns 1 to keep waiting, and the loops pause with db16cyc instructions,
// which translate to nothing, so the waiting thread would spin a host core. A check that says
// "keep waiting" yields during the first millisecond of a wait, so short waits end as soon as the
// GPU catches up, and sleeps 0.1 ms at a time after that.
namespace {
using Clock = std::chrono::steady_clock;
thread_local Clock::time_point g_gpu_wait_started;
}  // namespace

REX_EXTERN(__imp__sub_82121620);
REX_HOOK_RAW(sub_82121620) {
  g_gpu_wait_started = Clock::now();
  __imp__sub_82121620(ctx, base);
}

REX_EXTERN(__imp__sub_82121640);
REX_HOOK_RAW(sub_82121640) {
  __imp__sub_82121640(ctx, base);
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
