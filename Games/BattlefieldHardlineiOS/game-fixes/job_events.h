// Battlefield Hardline: how the game's job workers sleep and wake.
//
// The job system wakes its five workers about 11,500 times a second to run about 7,600 short jobs.
// Through the runtime each wake and each wait goes through the handle table, a mutex and two
// condition variables. That costs little on a Mac, but on a phone it kept the cores busy enough
// to heat it up and lower its clock.
//
// Each worker sleeps on an event of its own that nothing else waits on, so one word and the
// system's wait-on-address call are enough. The handles stay real: after a timeout the runtime's
// own wait still runs once, which also lets the runtime stop the thread.

#pragma once

#include <os/os_sync_wait_on_address.h>

#include <array>
#include <atomic>

namespace bfh {

struct JobEvent {
  std::atomic<u32> handle{0};
  std::atomic<u32> signalled{0};
  std::atomic<u32> sleeping{0};
};

class JobEvents {
 public:
  using Event = JobEvent;

  // Takes over the event of a worker that has just started. Extra workers keep the runtime's path.
  static void Register(u32 handle) {
    for (Event& event : events_) {
      u32 none = 0;
      if (event.handle.compare_exchange_strong(none, handle) || none == handle) {
        return;
      }
    }
  }

  static Event* Find(u32 handle) {
    for (Event& event : events_) {
      const u32 known = event.handle.load(std::memory_order_relaxed);
      if (known == handle) {
        return handle != 0 ? &event : nullptr;
      }
      if (known == 0) {
        return nullptr;
      }
    }
    return nullptr;
  }

  static void Set(Event& event) {
    if (event.signalled.exchange(1) == 0 && event.sleeping.load() != 0) {
      os_sync_wake_by_address_any(&event.signalled, sizeof(u32), OS_SYNC_WAKE_BY_ADDRESS_NONE);
    }
  }

  static void Reset(Event& event) { event.signalled.store(0); }

  // Returns true when the event was signalled, and takes the signal (the events are auto-reset).
  static bool Wait(Event& event, u32 milliseconds) {
    if (event.signalled.exchange(0) != 0) {
      return true;
    }
    event.sleeping.store(1);
    if (event.signalled.load() == 0) {
      os_sync_wait_on_address_with_timeout(&event.signalled, 0, sizeof(u32),
                                           OS_SYNC_WAIT_ON_ADDRESS_NONE, OS_CLOCK_MACH_ABSOLUTE_TIME,
                                           u64(milliseconds) * 1000000);
    }
    event.sleeping.store(0);
    return event.signalled.exchange(0) != 0;
  }

 private:
  static inline std::array<Event, 8> events_;
};

}  // namespace bfh
