// Harry Potter and the Order of the Phoenix: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.4 (title 45410819, media 1CA0ED5C),
// as pinned in disc-manifest.json.

#include "hpop_pch.h"

#include <sched.h>
#include <time.h>

#include <chrono>
#include <cstdint>
#include <cstring>

#include <rex/logging/log_category.h>

// The XDK Direct3D library waits for the GPU (fences, ring buffer space, the swap) in loops that
// start with sub_825B4408 and then call sub_825B4640 until the GPU has caught up. The check pauses
// with 32 db16cyc instructions, looks for a GPU hang and returns 1 to keep waiting. The pause
// translates to nothing, so the main thread spun a core at the end of every frame, in the swap
// (sub_825A7738 -> sub_8259A548). A check that says "keep waiting" yields during the first
// millisecond of a wait, so short waits end as soon as the GPU catches up, and sleeps 0.1 ms at a
// time after that.
namespace {
using Clock = std::chrono::steady_clock;
thread_local Clock::time_point g_gpu_wait_started;

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}
}  // namespace

REX_EXTERN(__imp__sub_825B4408);
REX_HOOK_RAW(sub_825B4408) {
  g_gpu_wait_started = Clock::now();
  __imp__sub_825B4408(ctx, base);
}

REX_EXTERN(__imp__sub_825B4640);
REX_HOOK_RAW(sub_825B4640) {
  __imp__sub_825B4640(ctx, base);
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

// The game queues commands for its sound mixer (RWAudioCore) in a 128 KB buffer, and the mixer thread
// empties it each time it produces sound. Nothing checks whether the buffer is full. While the last
// files of a scene load, the main thread runs the per-frame sound update sub_825DA8D8 in loops without
// a pause (in sub_822C28A0), and each update queues commands for every voice. The mixer runs in groups
// up to 22 ms apart here, and the loop fills the buffer in 8 to 13 ms. The commands then ran on into
// other memory, and the game crashed at the end of the dementor fight. An update therefore waits for
// the mixer while a quarter of the buffer is in use. One update queues far less than the rest.
constexpr uint32_t kMixerPointer = 0x828645BC;  // the mixer, which holds the queue's fill at +208
constexpr uint32_t kMixerQueueFill = 208;
constexpr uint32_t kMixerQueueBusy = 0x8000;    // of 0x20000 bytes
constexpr int kMixerWaitLimitMs = 200;          // a stopped mixer must not stop the game

REX_EXTERN(__imp__sub_825DA8D8);
REX_HOOK_RAW(sub_825DA8D8) {
  if (const uint32_t mixer = LoadWord(base, kMixerPointer)) {
    const uint32_t fill = LoadWord(base, mixer + kMixerQueueFill);
    int waited_ms = 0;
    while (waited_ms < kMixerWaitLimitMs && LoadWord(base, mixer + kMixerQueueFill) > kMixerQueueBusy) {
      const timespec pause{0, 1'000'000};
      nanosleep(&pause, nullptr);
      ++waited_ms;
    }
    static int logged = 0;
    if (waited_ms != 0 && logged < 5) {
      ++logged;
      REXLOG_INFO("Sound queue: {} KB in use, waited {} ms for the mixer", fill / 1024, waited_ms);
    }
  }
  __imp__sub_825DA8D8(ctx, base);
}
