// Harry Potter and the Deathly Hallows: Part 2: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.2 (title 45410955, media 0F058029),
// as pinned in disc-manifest.json.

#include "hpdh2_pch.h"

#include <sched.h>
#include <time.h>

#include <chrono>
#include <cstdint>
#include <cstring>

#include <rex/logging/log_category.h>
#include <rex/memory/mapped_ptr.h>

namespace {

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

}  // namespace

// The XDK Direct3D library waits for the GPU (ring buffer space, fences) in loops that call
// sub_82380AD0 with a wait record that sub_823809D8 set up (+0 device, +4 reason, +20 start
// timebase). It pauses with 32 db16cyc instructions, checks for a GPU hang, and returns 1 to keep
// waiting. The pause translates to nothing, so a waiting thread would spin a whole core. A check
// that says "keep waiting" yields during the first millisecond of a wait, so short waits end as
// soon as the GPU catches up, and sleeps 0.1 ms at a time after that.
REX_EXTERN(__imp__sub_82380AD0);
REX_HOOK_RAW(sub_82380AD0) {
  using Clock = std::chrono::steady_clock;
  thread_local uint32_t wait_record = 0;
  thread_local uint32_t wait_started_tb = 0;
  thread_local Clock::time_point wait_started;
  const uint32_t record = ctx.r3.u32;
  __imp__sub_82380AD0(ctx, base);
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

// Every cutscene opened with a full-screen green flash. The movie player (.wmv through the XMV
// library) keeps a picture as three textures, Y, U and V (plane set +4, +8, +12). sub_823260E8
// creates them when a movie starts, locks them and asks the decoder for a picture through
// sub_823B2EC0 (r4: the picture's layout). The decoder has none ready the first time, and the
// player draws the planes anyway: new memory is zero here, which is green in YUV. Newly created
// planes are filled with video black before the decoder sees them.
namespace {

struct MoviePlanes {
  uint32_t set = 0;       // guest address of the plane set being updated, or 0
  uint32_t texture[3]{};  // its textures before the update
};
thread_local MoviePlanes g_movie_planes;

}  // namespace

REX_EXTERN(__imp__sub_823260E8);
REX_HOOK_RAW(sub_823260E8) {
  g_movie_planes.set = ctx.r3.u32;
  for (uint32_t i = 0; i < 3; ++i) {
    g_movie_planes.texture[i] = LoadWord(base, ctx.r3.u32 + 4 + 4 * i);
  }
  __imp__sub_823260E8(ctx, base);
  g_movie_planes.set = 0;
}

REX_EXTERN(__imp__sub_823B2EC0);
REX_HOOK_RAW(sub_823B2EC0) {
  if (const uint32_t set = g_movie_planes.set) {
    const uint32_t layout = ctx.r4.u32;  // +12 plane addresses, +24 plane sizes in bytes
    for (uint32_t i = 0; i < 3; ++i) {
      if (LoadWord(base, set + 4 + 4 * i) == g_movie_planes.texture[i]) {
        continue;
      }
      const uint32_t address = LoadWord(base, layout + 12 + 4 * i);
      const uint32_t size = LoadWord(base, layout + 24 + 4 * i);
      if (address && size <= 1920 * 1088) {
        std::memset(rex::memory::GuestPtr(base, address), i == 0 ? 16 : 128, size);
      }
    }
  }
  __imp__sub_823B2EC0(ctx, base);
}
