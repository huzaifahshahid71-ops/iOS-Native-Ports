// Precompiled header for the translated game code: the generated header plus a real lock behind
// the interrupt-disable macros.
#pragma once

#include RIVALS_GENERATED_PCH

#include <os/lock.h>

// The game guards its lock-free job lists by disabling interrupts around each PowerPC load-reserve
// and store-conditional pair. The translation turns the pair into a compare-and-swap, which cannot
// tell that a list head was removed and put back in between. Holding one lock for the length of
// each interrupt-disabled section restores the exclusion the console provided.
namespace rivals {
inline os_unfair_lock interrupt_lock = OS_UNFAIR_LOCK_INIT;
inline thread_local bool interrupts_disabled = false;

inline void DisableInterrupts() {
  if (!interrupts_disabled) {
    os_unfair_lock_lock(&interrupt_lock);
    interrupts_disabled = true;
  }
}

inline void RestoreInterrupts() {
  if (interrupts_disabled) {
    interrupts_disabled = false;
    os_unfair_lock_unlock(&interrupt_lock);
  }
}
}  // namespace rivals

#undef REX_ENTER_GLOBAL_LOCK
#define REX_ENTER_GLOBAL_LOCK() \
  (ctx.msr &= ~static_cast<u32>(0x8000), ::rivals::DisableInterrupts())
#undef REX_LEAVE_GLOBAL_LOCK
#define REX_LEAVE_GLOBAL_LOCK() ::rivals::RestoreInterrupts()
