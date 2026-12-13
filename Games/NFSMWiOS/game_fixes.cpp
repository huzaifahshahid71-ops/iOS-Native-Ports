// NFS Most Wanted: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.1 (title 454107D9), as pinned in disc-manifest.json.

#include "nfsmw_pch.h"

#include <sched.h>
#include <time.h>

#include <atomic>

// The XDK Direct3D library waits for ring-buffer space in sub_82597498: it loops while the GPU's
// read pointer has not passed the space it needs, calling sub_825A5B20 each time. That check
// reads the time, gives up on a GPU hang after 2,000 ticks, and returns 1 to keep waiting; on the
// console the loop was paced by the GPU itself, but here nothing in it gives up the core, so the
// game's main thread (which also builds the frame's GPU commands) spun a whole host core while it
// waited for the renderer's command thread. Yielding after each check that says "keep waiting"
// lets the other threads run, as in Prototype 2's sub_82C73C08.
REX_EXTERN(__imp__sub_825A5B20);
REX_HOOK_RAW(sub_825A5B20) {
  __imp__sub_825A5B20(ctx, base);
  if (ctx.r3.u32 != 0) {
    sched_yield();
  }
}

// Two of the game's threads hand each frame back and forth through a flag at 0x82A2CF40, and both
// wait for it by calling Sleep(0) (sub_8262D790) in a loop: sub_82441B60 waits while the flag is
// 0 (return address 0x82441BBC), and sub_82441DB0, at the end of each frame, waits while it is 1
// (return address 0x82441E4C). Sleep(0) becomes a yield on the host, so whichever thread was
// waiting held 90-96% of a core. In those two loops the zero-length sleep becomes a 0.1 ms sleep;
// every other Sleep call runs as the game wrote it.
REX_EXTERN(__imp__sub_8262D790);
REX_HOOK_RAW(sub_8262D790) {
  if ((ctx.lr == 0x82441BBC || ctx.lr == 0x82441E4C) && ctx.r3.u32 == 0) {
    const timespec pause = {0, 100000};
    nanosleep(&pause, nullptr);
    return;
  }
  __imp__sub_8262D790(ctx, base);
}

// Memory ordering for the render command queue at 0x828F9650 (see the midasm hooks in
// nfsmw_manifest.toml): a record must be visible before the cursor and count that publish it.
void NfsmwQueuePublishFence(PPCRegister& /*queue*/) {
  std::atomic_thread_fence(std::memory_order_release);
}

void NfsmwQueueReadFence(PPCRegister& /*record*/) {
  std::atomic_thread_fence(std::memory_order_acquire);
}
