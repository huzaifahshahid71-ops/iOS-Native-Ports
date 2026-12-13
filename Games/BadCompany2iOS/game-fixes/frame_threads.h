// Battlefield: Bad Company 2: the threads a frame passes through, marked for the scheduler.

#pragma once

#include <pthread.h>

#include <cstdlib>
#include <cstring>

#include <rex/logging/log_category.h>

namespace bfbc2 {

// A frame is handed from the main thread to the job threads to the renderer's command thread, so
// each waits while another works and none looks busy. The runtime starts them without a
// scheduling class, which lets iOS run them on its slow cores at a low clock. This asks, once per
// thread, for the class of work the screen is waiting on; the audio decoder's thread is included
// because it runs dry at the same time. The runtime names a thread after it has started, so call
// this from something the threads do all the time. BFBC2_THREAD_QOS=0 leaves them as they were.
inline void MarkFrameThread() {
  thread_local int checks_left = 4096;
  if (checks_left <= 0) {
    return;
  }
  --checks_left;
  char name[64] = {};
  if (pthread_getname_np(pthread_self(), name, sizeof(name)) != 0 || !name[0]) {
    return;
  }
  for (const char* wanted : {"Main XThread", "JobManager", "GPU Commands", "RwAudioCore"}) {
    if (std::strncmp(name, wanted, std::strlen(wanted)) != 0) {
      continue;
    }
    checks_left = 0;
    const char* setting = std::getenv("BFBC2_THREAD_QOS");
    if (setting && setting[0] == '0') {
      return;
    }
    const int result = pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
    REXLOG_INFO("Frame thread {}: {}", name,
                result ? std::strerror(result) : "marked user-interactive");
    return;
  }
}

}  // namespace bfbc2
