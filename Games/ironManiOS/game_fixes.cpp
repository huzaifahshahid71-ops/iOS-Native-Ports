// Iron Man: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.1 (title 534507F2, media 3A8D6F4B),
// as pinned in disc-manifest.json.

#include "ironman_pch.h"

#include <pthread.h>
#include <sched.h>
#include <time.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <thread>

#include <rex/logging/log_category.h>
#include <rex/settings_registry.h>

namespace {
using Clock = std::chrono::steady_clock;

int64_t NowMs() {
  return Clock::now().time_since_epoch() / std::chrono::milliseconds(1);
}

// The runtime stops a thread at its next kernel wait, so a thread asked to stop must not linger here.
bool Stopping(const PPCContext& ctx) {
  return ctx.stop_requested && ctx.stop_requested->load(std::memory_order_acquire);
}
}  // namespace

static void MarkFrameThread(const char* what);

// The XDK Direct3D library waits for the GPU (ring buffer space, fences, the swap) in loops that
// call sub_82321138 until the GPU has caught up. The check pauses with db16cyc instructions, which
// translate to nothing, looks for a GPU hang and returns 1 to keep waiting, so the waiting thread
// would spin a host core. A check that says "keep waiting" yields during the first millisecond of a
// wait, so short waits end as soon as the GPU catches up, and sleeps 0.1 ms at a time after that.
// The loops have no common start: a check that comes well after the last one starts a new wait.
REX_EXTERN(__imp__sub_82321138);
REX_HOOK_RAW(sub_82321138) {
  thread_local Clock::time_point started, last_check;
  const auto now = Clock::now();
  if (now - last_check > std::chrono::microseconds(50)) {
    started = now;
  }
  __imp__sub_82321138(ctx, base);
  if (ctx.r3.u32 != 0) {
    if (now - started < std::chrono::milliseconds(1)) {
      sched_yield();
    } else {
      const timespec pause = {0, 100000};
      nanosleep(&pause, nullptr);
    }
  }
  last_check = Clock::now();
}

// The game advances by a fixed step per picture, so a lower rate from outside plays in slow motion.
// It has a mode of its own for 30 FPS, though: started with "30fps" on its command line, it takes
// steps of 1/30 s and keeps each picture up for two refreshes. sub_822F05C8(option, command line)
// looks an option up; the app's Frame Rate setting answers for this one. Half the pictures
// keep a phone cooler, so it holds its speed in a long session.
REX_EXTERN(__imp__sub_822F05C8);
REX_HOOK_RAW(sub_822F05C8) {
  constexpr uint32_t kOption30Fps = 0x820B51CC;
  const bool asked = ctx.r3.u32 == kOption30Fps;
  __imp__sub_822F05C8(ctx, base);
  if (asked) {
    const auto limit = rex::GetSettingsRegistry().Find("gpu.frame_limit");
    if (limit && (*limit)->GetText() == "30") {
      ctx.r3.u64 = 1;
    }
    REXLOG_INFO("Pacing: the game runs in {} FPS mode", ctx.r3.u32 ? 30 : 60);
  }
}

// Direct3D's swap scheduler, called from the graphics interrupt when a picture is ready. Bits 8-11
// of its argument are the display refreshes a picture stays up for (1: 60 FPS, 2: 30 FPS). Logs
// each change, so a frame rate in the log can be read next to the cap that was active.
REX_EXTERN(__imp__sub_82326280);
REX_HOOK_RAW(sub_82326280) {
  MarkFrameThread("graphics commands");
  static std::atomic<uint32_t> last{~0u};
  const uint32_t interval = ctx.r3.u32 >> 8 & 0xF;
  if (last.exchange(interval, std::memory_order_relaxed) != interval) {
    REXLOG_INFO("Pacing: the game asks for {} refreshes per picture", interval);
  }
  __imp__sub_82326280(ctx, base);
}

// Direct3D's Swap. One log line for every 300 pictures: how far apart they came, in milliseconds.
REX_EXTERN(__imp__sub_82326948);
REX_HOOK_RAW(sub_82326948) {
  static Clock::time_point last;
  static std::array<uint32_t, 6> count = {};
  static uint32_t pictures = 0;
  const auto now = Clock::now();
  const double ms = std::chrono::duration<double, std::milli>(now - last).count();
  last = now;
  ++count[ms < 15 ? 0 : ms < 19 ? 1 : ms < 31 ? 2 : ms < 36 ? 3 : ms < 51 ? 4 : 5];
  if (++pictures % 300 == 0) {
    REXLOG_INFO("Pacing: ms between pictures: under 15 {}, 15-19 {}, 19-31 {}, 31-36 {}, 36-51 {}, "
                "over 51 {}", count[0], count[1], count[2], count[3], count[4], count[5]);
    count.fill(0);
  }
  __imp__sub_82326948(ctx, base);
}

// XInputGetState(user, state). Every read asks the app's UI thread for news of the controllers and
// waits for it. A player without a controller is asked again only twice a second.
REX_EXTERN(__imp__sub_82357F98);
REX_HOOK_RAW(sub_82357F98) {
  constexpr uint32_t kNotConnected = 1167;
  static std::array<std::atomic<int64_t>, 4> ask_again{};
  const uint32_t user = ctx.r3.u32;
  const int64_t now = NowMs();
  if (user < 4 && now < ask_again[user].load(std::memory_order_relaxed)) {
    ctx.r3.u64 = kNotConnected;
    return;
  }
  __imp__sub_82357F98(ctx, base);
  if (user < 4) {
    ask_again[user].store(ctx.r3.u32 == kNotConnected ? now + 500 : 0, std::memory_order_relaxed);
  }
}

// FMOD mixes into a ring of four 256-sample blocks that XAudio plays in a loop, and its mixer thread
// polls the play position to see which blocks have been played. XAudio moves that position by one
// block per request for sound, which the console makes every 5.33 ms. A host device that takes 1024
// samples at a time makes four requests at once: the position goes once around the ring between two
// looks, the mixer sees no movement, and every sound runs too slowly. Requests are therefore spaced
// out here: 5 ms apart, at most one of them early, which is still faster than the host takes them.
// IRONMAN_AUDIO_PACING=0 in the environment turns it off, for comparison.
REX_EXTERN(__imp__sub_82335470);
REX_HOOK_RAW(sub_82335470) {
  MarkFrameThread("sound output");
  static const bool enabled = [] {
    const char* given = std::getenv("IRONMAN_AUDIO_PACING");
    return !given || *given != '0';
  }();
  if (enabled) {
    constexpr auto kSpacing = std::chrono::microseconds(5000);
    static Clock::time_point due;  // one client, so one thread
    const auto now = Clock::now();
    due = std::max(due + kSpacing, now - kSpacing);
    if (due > now && !Stopping(ctx)) {
      std::this_thread::sleep_until(due);
    }
  }
  __imp__sub_82335470(ctx, base);
}

// The renderer's shadow pass works with two fixed stores and checks the size of neither, so a scene
// with enough objects in it ended the game.
//
// 1. Its lists of objects take their nodes from one pool of 1,024. Every object that casts a shadow
//    holds a node, and each list of the ones in range takes as many again. An empty pool hands out a
//    null node. The pool is made when the renderer starts (count in r4, its name in r5); it gets
//    8,192 nodes of 12 bytes here.
REX_EXTERN(__imp__sub_82271DD8);
REX_HOOK_RAW(sub_82271DD8) {
  constexpr uint32_t kShadowNodes = 0x820ACB78, kNodes = 8192;
  if (ctx.r4.u32 == 1024 && ctx.r5.u32 == kShadowNodes) {
    ctx.r4.u64 = kNodes;
    REXLOG_INFO("Renderer: shadow list pool made with {} nodes", kNodes);
  }
  __imp__sub_82271DD8(ctx, base);
}

// 2. It then sorts the objects in range into groups. There is a place for 256 groups, and their
//    number is stored right behind the last place: group 257 overwrote the number, and the sort that
//    follows ran off into other memory. Called before a group is added (see the manifest); true
//    leaves the object out, as the game does when it has no group record left.
static std::atomic<uint8_t*> g_guest_memory{nullptr};

REX_EXTERN(__imp__sub_82257550);
REX_HOOK_RAW(sub_82257550) {
  g_guest_memory.store(base, std::memory_order_relaxed);
  // One line each time the pool's use has grown by a quarter of its original size.
  static std::atomic<uint32_t> logged{0};
  const uint32_t used = REX_LOAD_U32(REX_LOAD_U32(ctx.r3.u32 + 2684) + 12);
  if (used >= logged.load(std::memory_order_relaxed) + 256) {
    logged.store(used, std::memory_order_relaxed);
    REXLOG_INFO("Renderer: {} shadow list nodes in use", used);
  }
  __imp__sub_82257550(ctx, base);
}

bool IronManGroupListFull(PPCRegister& renderer) {
  constexpr uint32_t kPlaces = 256;
  uint8_t* base = g_guest_memory.load(std::memory_order_relaxed);
  if (REX_LOAD_U32(renderer.u32 + 2492) < kPlaces) {
    return false;
  }
  static std::atomic<uint32_t> left_out{0};
  const uint32_t count = left_out.fetch_add(1, std::memory_order_relaxed) + 1;
  if ((count & (count - 1)) == 0) {
    REXLOG_INFO("Renderer: shadow group list full, {} objects left out so far", count);
  }
  return true;
}

// The threads a picture and its sound pass through, marked for the scheduler. The runtime starts
// them without a class, so once the phone is warm iOS treats them like any background work: they
// wait for a core behind other programs, and pictures and sound come late. This asks for the class
// of work the user is waiting on. IRONMAN_THREAD_QOS=0 in the environment leaves them as they were.
static void MarkFrameThread(const char* what) {
  thread_local bool marked = false;
  if (marked) {
    return;
  }
  marked = true;
  const char* setting = std::getenv("IRONMAN_THREAD_QOS");
  if (setting && *setting == '0') {
    return;
  }
  const int result = pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
  REXLOG_INFO("Frame thread '{}': {}", what, result ? "refused" : "marked user-interactive");
}

// The main loop, the render thread and the threads FMOD makes.
REX_EXTERN(__imp__sub_822EDB20);
REX_HOOK_RAW(sub_822EDB20) {
  MarkFrameThread("main");
  __imp__sub_822EDB20(ctx, base);
}

REX_EXTERN(__imp__sub_822EE3D0);
REX_HOOK_RAW(sub_822EE3D0) {
  MarkFrameThread("render");
  __imp__sub_822EE3D0(ctx, base);
}

REX_EXTERN(__imp__sub_8242A480);
REX_HOOK_RAW(sub_8242A480) {
  MarkFrameThread("sound");
  __imp__sub_8242A480(ctx, base);
}

// Queues an event for a script object (queue, object, event). The storage code drops its reference
// to the object that asked for a save once that object is gone, for example when the mission is left
// while the save is being written, and then queues "saved" for a null object. False means not
// queued, as the game returns when its queue is closed.
REX_EXTERN(__imp__sub_8227B998);
REX_HOOK_RAW(sub_8227B998) {
  if (ctx.r4.u32 == 0) {
    REXLOG_INFO("Scripts: event {:08X} had no object to go to, dropped", REX_LOAD_U32(ctx.r5.u32));
    ctx.r3.u64 = 0;
    return;
  }
  __imp__sub_8227B998(ctx, base);
}
