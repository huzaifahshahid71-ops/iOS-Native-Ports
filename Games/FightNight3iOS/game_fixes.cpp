// Fight Night Round 3: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.2 (title 454107DE, media 022202E5),
// as pinned in disc-manifest.json.

#include "fightnight3_pch.h"

#include <sched.h>
#include <time.h>

#include <chrono>
#include <algorithm>
#include <cstdint>

// The XDK Direct3D library waits for the GPU (ring buffer space, fences, swaps) in loops that call
// sub_82383350 with a wait record on the stack. It checks for a GPU hang and returns 1 to keep
// waiting; the pause between checks is made of db16cyc instructions, which translate to nothing,
// so the waiting thread would hold a whole host core. A check that says "keep waiting" yields
// during the first millisecond of a wait, so short waits end as soon as the GPU catches up, and
// sleeps 0.1 ms at a time after that. A wait counts as new after a pause in the checks.
REX_EXTERN(__imp__sub_82383350);
REX_HOOK_RAW(sub_82383350) {
  using Clock = std::chrono::steady_clock;
  thread_local uint32_t wait_record = 0;
  thread_local Clock::time_point wait_started;
  thread_local Clock::time_point last_check;
  const uint32_t record = ctx.r3.u32;
  __imp__sub_82383350(ctx, base);
  if (ctx.r3.u32 == 0) {
    return;
  }
  const auto now = Clock::now();
  if (record != wait_record || now - last_check > std::chrono::milliseconds(2)) {
    wait_record = record;
    wait_started = now;
  }
  last_check = now;
  if (now - wait_started < std::chrono::milliseconds(1)) {
    sched_yield();
  } else {
    const timespec pause = {0, 100000};
    nanosleep(&pause, nullptr);
  }
}

// The audio mixer reads XMA sounds in sub_8243C828, which polls the decoder without a pause until it
// has every sample it asked for, and it expects each sound to give 512 samples for each XMA frame.
// The runtime's decoder holds back the last 320 samples of a frame until the next frame arrives, so
// the first sound on a decoder comes out one frame short. When no more data follows, the missing
// frame never comes: the mixer polls for good, holding a whole core.
//
// FightNight3XmaShort runs in that loop when a sound has fewer samples than wanted. It starts the
// decoder once more, which decodes on this thread, and if that gives nothing it adds the missing
// frame as silence. Later sounds on the same decoder carry the held samples along, so a decoder is
// short only once.
REX_EXTERN(__imp__XMAEnableContext);
REX_EXTERN(__imp__XMADisableContext);

namespace {

// The mixer's registers are locals of the generated code, so the hook gets the thread's context and
// the memory base from the enclosing function.
thread_local PPCContext* g_mixer_ctx = nullptr;
thread_local uint8_t* g_mixer_base = nullptr;

constexpr uint32_t kBlockBytes = 256;

// First word of an XMA context.
uint32_t BlockCount(uint32_t word) {
  return word >> 22 & 31;
}
uint32_t WriteOffset(uint32_t word) {
  return word >> 27;
}

}  // namespace

REX_EXTERN(__imp__sub_8243C828);
REX_HOOK_RAW(sub_8243C828) {
  g_mixer_ctx = &ctx;
  g_mixer_base = base;
  __imp__sub_8243C828(ctx, base);
}

// stream: the mixer's record of one sound channel pair. have: its decoded bytes. want: samples.
void FightNight3XmaShort(PPCRegister& stream, PPCRegister& have, PPCRegister& want) {
  uint8_t* base = g_mixer_base;
  if (want.s32 <= 0 || !base) {
    return;
  }
  const uint32_t decoder = REX_LOAD_U32(stream.u32);
  const uint32_t xma = REX_LOAD_U32(decoder);
  const uint32_t channels = REX_LOAD_U8(stream.u32 + 12);
  const uint32_t before = REX_LOAD_U32(xma);

  PPCContext call = *g_mixer_ctx;
  call.r3.u64 = xma;
  __imp__XMAEnableContext(call, base);
  // Waits for a decode that another thread may have started.
  call.r3.u64 = xma;
  call.r4.u64 = 1;
  __imp__XMADisableContext(call, base);

  const uint32_t after = REX_LOAD_U32(xma);
  const uint32_t blocks = BlockCount(after);
  if (WriteOffset(after) != WriteOffset(before) || blocks == 0) {
    return;
  }
  // The other thread may have finished between the mixer's look and this one.
  const uint32_t ring_bytes = blocks * kBlockBytes;
  const uint32_t read = REX_LOAD_U32(stream.u32 + 8);
  const uint32_t ready = (WriteOffset(after) * kBlockBytes + ring_bytes - read % ring_bytes) % ring_bytes;
  if (ready != have.u32 % ring_bytes) {
    return;
  }
  const uint32_t frame_blocks = 4 * channels;
  if (ready + frame_blocks * kBlockBytes >= ring_bytes) {
    return;
  }
  const uint32_t ring = REX_LOAD_U32(decoder + 12);
  uint32_t write = WriteOffset(after);
  for (uint32_t i = 0; i < frame_blocks; ++i) {
    for (uint32_t byte = 0; byte < kBlockBytes; byte += 4) {
      REX_STORE_U32(ring + write * kBlockBytes + byte, 0);
    }
    write = (write + 1) % blocks;
  }
  REX_STORE_U32(xma, (after & 0x07FFFFFF) | write << 27);
}

// A thread reads the pad between frames (sub_821D1740): the main loop wakes it, it sleeps 16 ms,
// reads the pad and only then lets the main loop begin the next frame. The frame's own work and the
// host's late wake-ups came on top of the 16 ms: 18.7 ms for a menu frame on the Mac (53 FPS). The
// sleep now ends 14 ms after the previous one ended, so that time is inside the 14 ms, and the
// display's refresh sets the rate again.
REX_EXTERN(__imp__sub_8251A9E8);
REX_HOOK_RAW(sub_8251A9E8) {
  if (ctx.lr != 0x821D17A8 || ctx.r3.u32 != 16) {
    __imp__sub_8251A9E8(ctx, base);
    return;
  }
  using Clock = std::chrono::steady_clock;
  constexpr int64_t kPeriodMs = 14;
  static Clock::time_point last_end;  // Only the pad thread comes here.
  const int64_t elapsed =
      std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - last_end).count();
  ctx.r3.u64 = static_cast<uint64_t>(std::clamp<int64_t>(kPeriodMs - elapsed, 1, kPeriodMs));
  __imp__sub_8251A9E8(ctx, base);
  last_end = Clock::now();
}

// The C library's acos. The game hands it dot products of unit vectors, and some of its vectors come
// out a hair longer than 1 here (0x3F3504EB, 0x3F3504FD), so a vector's product with itself is
// 1.0000001 and acos returns not-a-number. The crowd loader (sub_82224770) sorts spectators into at
// most 8 groups by the angle between facing directions: the failed comparison started a new group
// for hundreds of spectators and wrote past the end of the stack while loading an arena. Values
// this close to the limit are taken as the limit.
REX_EXTERN(__imp__sub_826F92D8);
REX_HOOK_RAW(sub_826F92D8) {
  constexpr double kRounding = 1.00001;
  if (ctx.f1.f64 > 1.0 && ctx.f1.f64 < kRounding) {
    ctx.f1.f64 = 1.0;
  } else if (ctx.f1.f64 < -1.0 && ctx.f1.f64 > -kRounding) {
    ctx.f1.f64 = -1.0;
  }
  __imp__sub_826F92D8(ctx, base);
}

// The audio output thread (sub_82445440) has two 256-sample buffers, each with a mark: 1 mixed,
// 2 handed to XAudio, 0 free again. The game hands a buffer over and then stores the 2. When XAudio
// has run dry, its callback can play the whole buffer before that store, and the 2 replaces the
// callback's 0: the thread then waits for a buffer that was already returned, sound stops, and the
// next thing that waits for a sound to end (the loading screen of a training game) never finishes.
// The mark is stored before the hand-over instead, and the game's store is skipped.
namespace {
uint8_t* g_output_base = nullptr;
}  // namespace

REX_EXTERN(__imp__sub_82445440);
REX_HOOK_RAW(sub_82445440) {
  g_output_base = base;
  __imp__sub_82445440(ctx, base);
}

void FightNight3MarkSubmitted(PPCRegister& output) {
  uint8_t* base = g_output_base;
  const uint32_t buffer = REX_LOAD_U32(output.u32 + 12444);
  REX_STORE_U32(output.u32 + 12632 + buffer * 4, 2);
}

void FightNight3SkipLateMark() {}
