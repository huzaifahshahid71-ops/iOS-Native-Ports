// Battlefield: Bad Company: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.8 (title 454107F9, media 75F7BA6A),
// as pinned in disc-manifest.json.

#include "bfbc_pch.h"

#include <sched.h>
#include <time.h>

#include <chrono>
#include <cstdint>
#include <cstring>

namespace {

using Clock = std::chrono::steady_clock;

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

// One turn of a loop that has been waiting since `started`: yield during the first millisecond, so
// a short wait ends as soon as it can, and sleep 0.1 ms at a time after that.
void WaitTurn(Clock::time_point started, Clock::time_point now) {
  if (now - started < std::chrono::milliseconds(1)) {
    sched_yield();
  } else {
    const timespec pause = {0, 100000};
    nanosleep(&pause, nullptr);
  }
}

}  // namespace

// The XDK Direct3D library waits for the GPU (ring buffer space, fences) in loops that call
// sub_8216DFF8 with a wait record (+0 device, +4 reason, +20 start timebase). It pauses with 32
// db16cyc instructions, checks for a GPU hang, and returns 1 to keep waiting. The pause translates
// to nothing, so the render job spun a whole core while the ring buffer paced its frames. The same
// check as WWE 2K17's sub_82B80C30.
REX_EXTERN(__imp__sub_8216DFF8);
REX_HOOK_RAW(sub_8216DFF8) {
  thread_local uint32_t wait_record = 0;
  thread_local uint32_t wait_started_tb = 0;
  thread_local Clock::time_point wait_started;
  const uint32_t record = ctx.r3.u32;
  __imp__sub_8216DFF8(ctx, base);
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
  WaitTurn(wait_started, now);
}

// Frostbite's "run one job" call. A thread that waits for a job to finish calls it in a loop (19
// call sites; the main thread waits for the previous frame's render job in sub_823761B0), so it
// helps with queued jobs meanwhile. It returns 1 after running a job and 0 when there was none,
// and the loop then asks again at once: the main thread spun a core for as long as the render job
// waited for the GPU. A call that found no job takes a wait turn. Calls from the same place count
// as one wait until a job runs or 2 ms pass without a call.
REX_EXTERN(__imp__sub_826A58D0);
REX_HOOK_RAW(sub_826A58D0) {
  thread_local uint32_t wait_caller = 0;
  thread_local uint32_t wait_stack = 0;
  thread_local Clock::time_point wait_started;
  thread_local Clock::time_point last_call;
  const auto caller = static_cast<uint32_t>(ctx.lr);
  const uint32_t stack = ctx.r1.u32;
  __imp__sub_826A58D0(ctx, base);
  if (ctx.r3.u32 & 0xFF) {
    wait_caller = 0;
    return;
  }
  const auto now = Clock::now();
  if (caller != wait_caller || stack != wait_stack ||
      now - last_call > std::chrono::milliseconds(2)) {
    wait_caller = caller;
    wait_stack = stack;
    wait_started = now;
  }
  WaitTurn(wait_started, now);
  last_call = Clock::now();
}
