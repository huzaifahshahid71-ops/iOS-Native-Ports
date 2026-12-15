// Spin waits that were free on the console and are not on a phone.
//
// The Xbox 360 gave each game thread a hardware thread of its own, so a thread
// waiting for another could poll in a tight loop of db16cyc (a 16-cycle delay
// hint) at no cost. Recompiled, db16cyc does nothing and the loops spin host
// cores at full power: in a match the game's main thread spent 80% of its time
// waiting for the GPU this way and two audio threads ~80% of a core each at a
// barrier. On an iPhone that heats the phone into throttling and takes the two
// performance cores from the game and GPU threads. Each poll now sleeps
// briefly instead; the condition is still seen within a fraction of a
// millisecond. spin_wait_sleep = false restores the console's busy waits.

#include <chrono>
#include <thread>

#include <rex/cvar.h>
#include <rex/ppc.h>

REXCVAR_DEFINE_BOOL(spin_wait_sleep, true, "Game",
                    "Sleep briefly in the game's busy-wait loops (waits for the GPU, the audio "
                    "threads' barrier) instead of spinning a core; applies on the next launch");

namespace {

bool SleepEnabled() {
  static const bool enabled = REXCVAR_GET(spin_wait_sleep);
  return enabled;
}

}  // namespace

// Direct3D's check whether the GPU has caught up (sub_8230DFE8), which its
// callers (sub_823109E0) repeat until it has. Its own wait is 32 db16cyc.
extern "C" void __imp__sub_8230DFE8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" REX_FUNC(sub_8230DFE8) {
  if (SleepEnabled()) {
    std::this_thread::sleep_for(std::chrono::microseconds(50));
  }
  __imp__sub_8230DFE8(ctx, base);
}

// Before each poll of the audio threads' barrier word (config/hooks.toml).
void SstBarrierPollHook() {
  if (SleepEnabled()) {
    std::this_thread::sleep_for(std::chrono::microseconds(20));
  }
}
