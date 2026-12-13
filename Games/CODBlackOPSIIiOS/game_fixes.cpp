// Call of Duty: Black Ops II: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.2 (title 415608C3, media 05C7492A),
// as pinned in disc-manifest.json.

#include "codbo2_pch.h"

#include <rex/kernel/title_runtime.h>

#include <sched.h>
#include <time.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>

// AI state machine: an actor's state (the word at 16 + 4 * depth, with the depth at +64) selects a
// 32-byte entry in its type's state table (the type at +12), and this function jumps to the entry's
// first handler. ReXGlue 0.13.1 took the jump for a switch inside the function, read five null
// targets and compiled it to a trap. Call of Duty: Ghosts has the same function and died the first
// time an actor entered a state through it. The replacement runs the same instructions and tail
// calls the handler, as the console does.
REX_HOOK_RAW(sub_822539B8) {
  ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 64);
  ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
  ctx.r8.u64 = ctx.r11.u64 + 4;
  ctx.r5.u64 = static_cast<uint32_t>(ctx.r9.u32 << 2);
  ctx.r6.u64 = static_cast<uint32_t>(ctx.r8.u32 << 2);
  ctx.r7.s64 = -2106458112 + 16212;  // the state tables, one pointer per type
  ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r3.u32);
  ctx.r10.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r7.u32);
  ctx.r9.u64 = static_cast<uint32_t>(ctx.r11.u32 << 5);
  ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
  ctx.ctr.u64 = ctx.r8.u64;
  REX_MUSTTAIL return rex::ppc::ResolveFunction(ctx.ctr.u32)(ctx, base);
}

// The XDK Direct3D library waits for the GPU (ring buffer space, fences) in loops that call
// sub_8257CCA0 with a wait record that sub_8257CBA8 set up (+0 device, +4 reason, +20 start
// timebase). It pauses with 32 db16cyc instructions, checks for a GPU hang, and returns 1 to keep
// waiting. The pause translates to nothing, so a waiting thread would spin a whole core (the same
// check as WWE 2K17's sub_82B80C30). A check that says "keep waiting" yields during the first
// millisecond of a wait, so short waits end as soon as the GPU catches up, and sleeps 0.1 ms at a
// time after that.
REX_EXTERN(__imp__sub_8257CCA0);
REX_HOOK_RAW(sub_8257CCA0) {
  using Clock = std::chrono::steady_clock;
  thread_local uint32_t wait_record = 0;
  thread_local uint32_t wait_started_tb = 0;
  thread_local Clock::time_point wait_started;
  const uint32_t record = ctx.r3.u32;
  __imp__sub_8257CCA0(ctx, base);
  if (ctx.r3.u32 == 0) {
    return;
  }
  const uint32_t started_tb = REX_LOAD_U32(record + 20);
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

// The engine's job queue wakes its worker threads by pulsing one manual-reset event for every job
// it adds (sub_8260CA28), and idle workers wait on it 1 ms at a time, looking at the queue again
// after each wait (sub_8260C1A0). On the console a pulse costs a short system call. The runtime's
// pulse sets the event, yields, sleeps 10 us and resets it, so the thread adding jobs slept once
// per job: in the first mission the main thread spent more than half its time there. This one event
// is replaced by a host condition variable. A pulse wakes the workers that are waiting and costs
// two atomic operations when none is. A worker looks at the queue's job count once more before it
// sleeps, so a job added just before is never missed.
namespace {

constexpr uint32_t kJobEvent = 0x83FA654C;       // handle of the pulsed event
constexpr uint32_t kJobsQueued = 0x8283B4E0;     // jobs waiting in all queues
constexpr uint32_t kWorkerWaitReturn = 0x8260C218;  // return address of the workers' wait

std::mutex job_mutex;
std::condition_variable job_added;
std::atomic<uint32_t> job_waiters{0};

}  // namespace

// Called after adding a job or setting an event: wakes the threads waiting below, if any.
static void WakeJobWaiters() {
  // Pairs with the fence in the waits: either this sees the waiter, or the waiter sees the job.
  std::atomic_thread_fence(std::memory_order_seq_cst);
  if (job_waiters.load(std::memory_order_relaxed) != 0) {
    { const std::lock_guard lock(job_mutex); }
    job_added.notify_all();
  }
}

template <typename Duration>
static void WaitForJob(Duration limit) {
  std::unique_lock lock(job_mutex);
  job_waiters.fetch_add(1, std::memory_order_relaxed);
  std::atomic_thread_fence(std::memory_order_seq_cst);
  const auto queued = REX_GUEST_MEMORY()->Load<rex::be_u32>(kJobsQueued);
  if (queued && static_cast<uint32_t>(*queued) == 0) {
    job_added.wait_for(lock, limit);
  }
  job_waiters.fetch_sub(1, std::memory_order_relaxed);
}

REX_EXTERN(__imp__sub_825A4C60);  // PulseEvent(handle)
REX_HOOK_RAW(sub_825A4C60) {
  if (ctx.r3.u32 == 0 || ctx.r3.u32 != REX_LOAD_U32(kJobEvent)) {
    __imp__sub_825A4C60(ctx, base);
    return;
  }
  WakeJobWaiters();
  ctx.r3.u64 = 1;
}

REX_EXTERN(__imp__sub_825A1138);  // WaitForSingleObject(handle, milliseconds)
REX_HOOK_RAW(sub_825A1138) {
  // The runtime stops a thread at its next kernel wait, so a thread asked to stop takes that one.
  const bool stopping = ctx.stop_requested && ctx.stop_requested->load(std::memory_order_acquire);
  if (stopping || static_cast<uint32_t>(ctx.lr) != kWorkerWaitReturn) {
    __imp__sub_825A1138(ctx, base);
    return;
  }
  WaitForJob(std::chrono::milliseconds(ctx.r4.u32));
  ctx.r3.u64 = 0;
}

// While the render backend waits for the next frame (an event the main thread sets) or for the GPU
// to finish the last one, sub_823B4918 tests for it, runs a job if there is one, and tests again
// without a pause, which took most of a core. Called through a midasm_hook where the test has just
// failed: with no job to run it sleeps for up to 0.1 ms, or until a job is added or an event set.
void CodBo2BackendPause() {
  WaitForJob(std::chrono::microseconds(100));
}

REX_EXTERN(__imp__sub_825A1020);  // SetEvent(handle)
REX_HOOK_RAW(sub_825A1020) {
  __imp__sub_825A1020(ctx, base);
  WakeJobWaiters();
}
