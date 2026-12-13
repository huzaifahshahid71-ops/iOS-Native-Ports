// Host replacements for guest functions that waste power on a phone.

#include <time.h>

#include "crysis3_pch.h"

REX_EXTERN(__imp__sub_836C57A0);

// The render thread calls this in a tight loop at the end of each frame until the GPU command
// buffer is empty. The console spends that wait spinning. Here a busy answer sleeps briefly so the
// wait does not hold a performance core at full load and heat the phone.
extern "C" REX_FUNC(sub_836C57A0) {
  const u32 status = ctx.r4.u32;
  __imp__sub_836C57A0(ctx, base);
  if (REX_LOAD_U32(status + 8) != 0) {
    const timespec idle = {0, 100000};
    nanosleep(&idle, nullptr);
  }
}

#import <UIKit/UIKit.h>

#include <atomic>

// The runtime's GPU code looks this flag up by name and stops submitting while it is set. iOS
// rejects GPU work from an app that is not in the foreground, and the Vulkan device is lost.
extern "C" __attribute__((used, visibility("default"))) std::atomic<int> rex_host_gpu_paused{0};

__attribute__((constructor)) static void ObserveAppActivity() {
  NSNotificationCenter* center = NSNotificationCenter.defaultCenter;
  [center addObserverForName:UIApplicationWillResignActiveNotification object:nil queue:nil
                  usingBlock:^(NSNotification*) { rex_host_gpu_paused.store(1); }];
  [center addObserverForName:UIApplicationDidBecomeActiveNotification object:nil queue:nil
                  usingBlock:^(NSNotification*) { rex_host_gpu_paused.store(0); }];
}
