// Remake rooms: work read ahead off the game thread (a room's houses' light states: their probe sets and reflection
// cubes, read and decoded while the room is up, not lengthening its load). One worker thread, started on first use and
// never joined (detached, leaked on purpose: it may outlive the game's statics at exit, as the texture decoders do);
// jobs run in the order given. A job touches only its own data and the caches it fills under their own locks.
#pragma once

#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <thread>

namespace rahead {

struct Pool {
  std::mutex mu;
  std::condition_variable cv;
  std::deque<std::function<void()>> q;
  bool started = false;
};

inline Pool& pool() {
  static Pool* const p = new Pool; // (leaked on purpose: see above)
  return *p;
}

// run job on the worker (in order, after the ones already given)
inline void run(std::function<void()> job) {
  Pool& p = pool();
  {
    std::lock_guard<std::mutex> lk(p.mu);
    if (!p.started) {
      p.started = true;
      std::thread([&p] {
        for (;;) {
          std::function<void()> j;
          {
            std::unique_lock<std::mutex> lk(p.mu);
            p.cv.wait(lk, [&p] { return !p.q.empty(); });
            j = std::move(p.q.front());
            p.q.pop_front();
          }
          j();
        }
      }).detach();
    }
    p.q.push_back(std::move(job));
  }
  p.cv.notify_one();
}

} // namespace rahead
