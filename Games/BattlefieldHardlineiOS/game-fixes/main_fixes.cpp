// Hooks compiled into the BF.Main.xex module library (Disc 2, version 0.0.0.3; see
// disc-manifest.json).

#include "bfh_main_pch.h"

#include <os/lock.h>

#include <array>

#include <rex/logging/log_category.h>

#include "frame_threads.h"
#include "guest_events.h"
#include "job_events.h"
#include "waits.h"

BFH_GUEST_EVENT_HOOKS(sub_89578420, sub_8957C348)
BFH_D3D_WAIT_HOOK(sub_89542818)

// Direct3D's graphics interrupt callback, which runs on the renderer's command thread.
REX_EXTERN(__imp__sub_8953ECD8);
REX_HOOK_RAW(sub_8953ECD8) {
  bfh::MarkFrameThread();
  __imp__sub_8953ECD8(ctx, base);
}

// Mixes one block on the audio decoder's thread, which runs no jobs.
REX_EXTERN(__imp__sub_89831130);
REX_HOOK_RAW(sub_89831130) {
  bfh::MarkFrameThread();
  __imp__sub_89831130(ctx, base);
}

// The job pools keep an untagged free-list head updated with lwarx/stwcx. On the host the
// reservation becomes a compare of the loaded value, so a pop can succeed on a head that was popped
// and pushed back in between, and a node is lost. Push (sub_88385D10) and pop (sub_88386048) hold
// a mutex per pool. Battlefield 4 and NFS Rivals have the same two functions.
namespace {

// Held for a few instructions at a time, so waiting threads spin briefly instead of sleeping.
class JobPoolLock {
 public:
  explicit JobPoolLock(u32 pool) : lock_(locks_[(pool >> 7) % locks_.size()]) {
    os_unfair_lock_lock_with_flags(&lock_, OS_UNFAIR_LOCK_FLAG_ADAPTIVE_SPIN);
  }
  ~JobPoolLock() { os_unfair_lock_unlock(&lock_); }

 private:
  static inline std::array<os_unfair_lock, 64> locks_{};
  os_unfair_lock& lock_;
};

}  // namespace

REX_EXTERN(__imp__sub_88385D10);
REX_HOOK_RAW(sub_88385D10) {
  bfh::MarkFrameThread();  // every thread that runs jobs returns their nodes here
  const JobPoolLock lock(ctx.r3.u32);
  __imp__sub_88385D10(ctx, base);
}

REX_EXTERN(__imp__sub_88386048);
REX_HOOK_RAW(sub_88386048) {
  const JobPoolLock lock(ctx.r3.u32);
  __imp__sub_88386048(ctx, base);
}

// The workers' own events (job_events.h). The manifest's mid-function hook passes the handle a
// worker has just created; r26 is 0 for the permanent workers. The game's three wrappers take the
// handle in r3: set, wait (timeout in r4, 0x102 for a timeout) and reset.
void BfhJobWorkerEvent(PPCRegister& handle, PPCRegister& run_time) {
  if (run_time.u32 == 0) {
    bfh::JobEvents::Register(handle.u32);
  }
}

REX_EXTERN(__imp__sub_88370000);
REX_HOOK_RAW(sub_88370000) {
  if (auto* event = bfh::JobEvents::Find(ctx.r3.u32)) {
    bfh::JobEvents::Set(*event);
    ctx.r3.u64 = 1;
    return;
  }
  __imp__sub_88370000(ctx, base);
}

REX_EXTERN(__imp__sub_883B8FE8);
REX_HOOK_RAW(sub_883B8FE8) {
  if (auto* event = bfh::JobEvents::Find(ctx.r3.u32); event && ctx.r4.u32 != 0xFFFFFFFF) {
    if (bfh::JobEvents::Wait(*event, ctx.r4.u32)) {
      ctx.r3.u64 = 0;
      return;
    }
    ctx.r4.u64 = 0;
  }
  __imp__sub_883B8FE8(ctx, base);
}

REX_EXTERN(__imp__sub_883B8FB0);
REX_HOOK_RAW(sub_883B8FB0) {
  if (auto* event = bfh::JobEvents::Find(ctx.r3.u32)) {
    bfh::JobEvents::Reset(*event);
    ctx.r3.u64 = 1;
    return;
  }
  __imp__sub_883B8FB0(ctx, base);
}

// Called from the manifest's mid-function hooks. A job completion node whose callback another
// worker has already run and cleared holds a null function pointer. Skip the call and the storage
// return for such a node instead of calling guest address 0.
bool BfhIsNullGuestAddress(PPCRegister& address) {
  return address.u32 == 0;
}

// Called from the manifest's mid-function hook in the "wait for these jobs" loop, each time the
// waiting thread has found no job to run itself. r30 counts down from 100; the game pauses with
// db16cyc, which translates to nothing, and after that gives up its time slice, which returns at
// once here. The main thread spent most of a core searching empty queues. Keep the first tries
// quick, then sleep 50 us between them, and later 200 us. At 0 the game's own yield still runs after
// each sleep, which is where the runtime can stop the thread.
void BfhJobWaitIdle(PPCRegister& tries_left) {
  constexpr u32 kQuickUntil = 84;
  constexpr u32 kShortUntil = 74;
  if (tries_left.u32 > kQuickUntil) {
    return;
  }
  const timespec pause = {0, tries_left.u32 > kShortUntil ? 50000 : 200000};
  nanosleep(&pause, nullptr);
}

// Table dispatch: calls the handler in a table of 12-byte entries, indexed by r4, as a tail call.
// The code generator took the jump for a switch inside this function and left it without targets.
REX_HOOK_RAW(sub_898B02A0) {
  constexpr u32 kTable = 0x8829C178 + 8;  // lis r11,-30678; addi r11,r11,-16008; addi r11,r11,8
  ctx.r10.s64 = ctx.r4.s64 * 12;
  ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + kTable);
  ctx.ctr.u64 = ctx.r11.u64;
  REX_MUSTTAIL return rex::ppc::ResolveFunction(ctx.ctr.u32)(ctx, base);
}

// Disc swap. When content is on the other disc, the game asks XAM for it: sub_895A8580 calls
// XamSwapDisc(disc, event, overlapped), the caller polls the event each frame, and once it is
// signalled records the requested disc as the one in the drive. A console's XAM signals it when
// that disc is in the drive. ReXGlue's XamSwapDisc is a stub that never does.
//
// This port runs from Disc 2 (single player), so a request for Disc 2 is answered at once, as XAM
// would answer with Disc 2 in the drive. A request for Disc 1 (multiplayer) is left pending.
namespace {
constexpr u32 kMountedDisc = 2;
}  // namespace

REX_EXTERN(__imp__NtSetEvent);
REX_EXTERN(__imp__sub_895A8580);
REX_HOOK_RAW(sub_895A8580) {
  const u32 disc = ctx.r3.u32 & 0xFF;
  const u32 event = ctx.r4.u32;
  __imp__sub_895A8580(ctx, base);
  REXLOG_INFO("XamSwapDisc({}) returned {}; {}", disc, ctx.r3.u32,
              disc == kMountedDisc ? "the disc is in the drive" : "left pending");
  if (disc == kMountedDisc && ctx.r3.u32 == 0 && event != 0) {
    const PPCContext saved = ctx;
    ctx.r3.u64 = event;
    ctx.r4.u64 = 0;  // no previous-state output
    __imp__NtSetEvent(ctx, base);
    ctx = saved;
  }
}

// The movie player sets up its pictures. Given two, one is on screen while the other waits to be
// shown, so a new one is decoded only once per game frame: below 30 FPS the picture falls behind the
// sound and stays behind for the rest of the movie. Its own code skips late pictures, but needs more
// than one waiting to do so. Five let it catch up by several pictures per frame.
REX_EXTERN(__imp__sub_892EB5C0);
REX_HOOK_RAW(sub_892EB5C0) {
  constexpr u32 kPictureCount = 768;
  constexpr u32 kPictures = 5;
  const u32 movie = ctx.r3.u32;
  if (REX_LOAD_U32(movie + kPictureCount) < kPictures) {
    REX_STORE_U32(movie + kPictureCount, kPictures);
  }
  __imp__sub_892EB5C0(ctx, base);
}
