// Prototype 2: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.16 (title 415608A7, media 74E2C6CD), as pinned in
// disc-manifest.json.

#include "prototype2_pch.h"

#include <sched.h>
#include <time.h>

#include <atomic>
#include <chrono>
#include <cstring>

#include <rex/logging/log_category.h>

namespace {

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

}  // namespace

// The XDK Direct3D library waits for the GPU (ring buffer space, fences) in loops that check the
// GPU's read pointer and then call sub_82C73C08 with a wait record that sub_82C73B10 set up
// (+0 device, +4 reason, +20 start timebase). It pauses with 32 db16cyc instructions (about
// 2,000 cycles on the console), checks for a GPU hang, and returns 1 to keep waiting. The pause
// translates to nothing, so the game's render thread spun most of a host core, movies included,
// while it waited for the renderer's command thread. A check that says "keep waiting" yields
// during the first millisecond of a wait, so short waits end as soon as the GPU catches up, and
// sleeps 0.1 ms at a time after that.
REX_EXTERN(__imp__sub_82C73C08);
REX_HOOK_RAW(sub_82C73C08) {
  using Clock = std::chrono::steady_clock;
  thread_local uint32_t wait_record = 0;
  thread_local uint32_t wait_started_tb = 0;
  thread_local Clock::time_point wait_started;
  const uint32_t record = ctx.r3.u32;
  __imp__sub_82C73C08(ctx, base);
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

// The game caps itself through the XDK Direct3D swap scheduler (sub_82C746D8, called from the
// graphics interrupt when the GPU reaches a swap). Its argument packs the presentation interval
// in bits 8-11: the vblanks from one flip to the next. The menus and some cinematics ask for 3
// (20 FPS at 60 Hz), gameplay for 2 (30 FPS). This only logs each change, so a 20 FPS frame line
// can be told apart from slowness, and runs the original.
REX_EXTERN(__imp__sub_82C746D8);
REX_HOOK_RAW(sub_82C746D8) {
  static std::atomic<uint32_t> last_interval{~0u};
  const uint32_t interval = (ctx.r3.u32 >> 8) & 0xF;
  if (last_interval.exchange(interval, std::memory_order_relaxed) != interval) {
    REXLOG_INFO("Presentation interval {} ({} FPS cap at 60 Hz)", interval,
                interval ? 60 / interval : 60);
  }
  __imp__sub_82C746D8(ctx, base);
}
