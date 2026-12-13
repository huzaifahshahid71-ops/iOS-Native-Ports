// Marvel: Ultimate Alliance: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.3 (title 415607DA, media 5A20A6D4),
// as pinned in disc-manifest.json.

#include "marvelultimate_pch.h"

#include <sched.h>
#include <time.h>

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <thread>

#include <rex/logging/log_category.h>

namespace {
using Clock = std::chrono::steady_clock;
thread_local Clock::time_point g_gpu_wait_started;

int64_t NowMs() {
  return Clock::now().time_since_epoch() / std::chrono::milliseconds(1);
}

// When the main loop last held a frame back to 1/30 s (MarvelUltimateFrameWait).
std::atomic<int64_t> g_paced_at{-1000};
}  // namespace

// The XDK Direct3D library waits for the GPU (ring buffer space, fences, the swap) in loops that
// start with sub_824844C0 and then call sub_82484670 until the GPU has caught up. The check pauses
// with db16cyc instructions, which translate to nothing, looks for a GPU hang and returns 1 to keep
// waiting, so the waiting thread would spin a host core. A check that says "keep waiting" yields
// during the first millisecond of a wait, so short waits end as soon as the GPU catches up, and
// sleeps 0.1 ms at a time after that.
REX_EXTERN(__imp__sub_824844C0);
REX_HOOK_RAW(sub_824844C0) {
  g_gpu_wait_started = Clock::now();
  __imp__sub_824844C0(ctx, base);
}

REX_EXTERN(__imp__sub_82484670);
REX_HOOK_RAW(sub_82484670) {
  __imp__sub_82484670(ctx, base);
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

// Calls function r4 of a table of 12-byte entries at 0x820C8870, with the function at +8. Code
// generation took the jump for a switch inside the function and found no cases.
REX_HOOK_RAW(sub_82839360) {
  constexpr uint32_t kTable = 0x820C8870;
  ctx.ctr.u64 = REX_LOAD_U32(kTable + ctx.r4.u32 * 12 + 8);
  REX_MUSTTAIL return rex::ppc::ResolveFunction(ctx.ctr.u32)(ctx, base);
}

// The sound streaming thread (sub_823BE558) reads requests from a ring of 64. When the ring is
// empty it resets its "new request" event and waits for it. Two things go wrong here:
//
// - It resets the event by storing 0 in the event's own signal state (sub_8282DE78), as the Xbox
//   kernel allows. ReXGlue keeps a host event for that address and does not see the store, so the
//   event stays signalled after the first request. The hook resets the host event as well.
// - After the wait it takes the next slot without looking at the ring again. A producer adds a
//   request and then signals, so a thread that was quick to finish that request is woken once more
//   with nothing to do. The manifest sends it back to the top of the loop, where it looks again.
//
// Without these it read a stream from an unused slot (address 0x104) while the first level loaded.
REX_EXTERN(__imp__KeResetEvent);
REX_EXTERN(__imp__sub_8282DE78);
REX_HOOK_RAW(sub_8282DE78) {
  const uint32_t event = ctx.r3.u32;
  __imp__sub_8282DE78(ctx, base);
  if (ctx.lr == 0x823BE5A4) {
    const PPCContext saved = ctx;
    ctx.r3.u64 = event;
    __imp__KeResetEvent(ctx, base);
    ctx = saved;
  }
}

void MarvelUltimateStreamWoke() {}

// The main loop (sub_82121BD8) limits the frame rate by reading the clock until enough time has
// passed since the last frame began: 1/31 s in play, less in the menus and movies. That holds a
// whole core, and 31 pictures a second on a 60 Hz display show about one picture a second for half
// as long as the others.
//
// The manifest calls MarvelUltimateFrameWait at the top of those loops with the time passed and the
// limit. It sleeps until the frame is due; the game's own check then passes. A limit of 1/31 s
// becomes 1/30 s, and each such frame is due exactly 1/30 s after the one before it, so a late
// wake-up does not add up. MARVELULTIMATE_FRAME_PACING=0 in the environment keeps the old loops.
void MarvelUltimateFrameWait(PPCRegister& elapsed, PPCRegister& limit) {
  static const bool enabled = [] {
    const char* given = std::getenv("MARVELULTIMATE_FRAME_PACING");
    return !given || *given != '0';
  }();
  const double remaining = limit.f64 - elapsed.f64;
  if (!enabled || !(remaining > 0) || remaining > 0.1) {
    return;
  }
  using std::chrono::duration_cast;
  using Seconds = std::chrono::duration<double>;
  static Clock::time_point last_due;  // Only the main thread comes here.
  const auto now = Clock::now();
  auto due = now + duration_cast<Clock::duration>(Seconds(remaining));
  if (limit.f64 > 0.0315 && limit.f64 < 0.0333) {
    g_paced_at.store(NowMs(), std::memory_order_relaxed);
    constexpr double kFrame = 1.0 / 30;
    const auto even = last_due + duration_cast<Clock::duration>(Seconds(kFrame));
    const double off = Seconds(even - due).count();
    if (off > -0.004 && off < 0.003) {
      due = even;
    } else if (now - last_due > std::chrono::milliseconds(4)) {
      due += duration_cast<Clock::duration>(Seconds(kFrame - limit.f64));
    }
  }
  // The loop comes back at once when the game's clock is a hair behind this one.
  if (now - last_due > std::chrono::milliseconds(4)) {
    last_due = due;
  }
  // The system ends a sleep late by a share of its length, so the last part is slept in short steps.
  for (;;) {
    const auto left = due - Clock::now();
    if (left <= std::chrono::microseconds(50)) {
      break;
    }
    std::this_thread::sleep_for(left * 2 / 3);
  }
}

// Direct3D's swap scheduler, called from the graphics interrupt when a picture is ready. It picks
// the refresh that shows it: at least (argument bits 8-11) refreshes after the last one. The game
// asks for one, so a 1/30 s frame that is ready close to a refresh is shown for one, two or three of
// them from one picture to the next. While the main loop holds frames to 1/30 s, ask for two.
REX_EXTERN(__imp__sub_82497D00);
REX_HOOK_RAW(sub_82497D00) {
  if ((ctx.r3.u32 >> 8 & 0xF) == 1 && NowMs() - g_paced_at.load(std::memory_order_relaxed) < 100) {
    ctx.r3.u64 = (ctx.r3.u32 & ~0xF00u) | 0x200;
  }
  __imp__sub_82497D00(ctx, base);
}

// XInputGetState(user, state). Every read asks the app's UI thread for news of the controllers and
// waits for it, and the game reads all four players every frame. A player without a controller is
// asked again only twice a second.
REX_EXTERN(__imp__sub_82480338);
REX_HOOK_RAW(sub_82480338) {
  constexpr uint32_t kNotConnected = 1167;
  static std::array<std::atomic<int64_t>, 4> ask_again{};
  const uint32_t user = ctx.r3.u32;
  const int64_t now = NowMs();
  if (user < 4 && now < ask_again[user].load(std::memory_order_relaxed)) {
    ctx.r3.u64 = kNotConnected;
    return;
  }
  __imp__sub_82480338(ctx, base);
  if (user < 4) {
    ask_again[user].store(ctx.r3.u32 == kNotConnected ? now + 500 : 0, std::memory_order_relaxed);
  }
}

// Direct3D's Swap. One log line for every 300 pictures: how far apart they came, in milliseconds.
REX_EXTERN(__imp__sub_82498340);
REX_HOOK_RAW(sub_82498340) {
  static Clock::time_point last;
  static std::array<uint32_t, 6> count = {};
  static uint32_t pictures = 0;
  const auto now = Clock::now();
  const double ms = std::chrono::duration<double, std::milli>(now - last).count();
  last = now;
  ++count[ms < 15 ? 0 : ms < 19 ? 1 : ms < 31 ? 2 : ms < 36 ? 3 : ms < 51 ? 4 : 5];
  if (++pictures % 300 == 0) {
    REXLOG_INFO("Pacing: ms between pictures: under 15 {}, 15-19 {}, 19-31 {}, 31-36 {}, 36-51 {}, "
                "over 51 {}", count[0], count[1], count[2], count[3], count[4], count[5]);
    count.fill(0);
  }
  __imp__sub_82498340(ctx, base);
}
