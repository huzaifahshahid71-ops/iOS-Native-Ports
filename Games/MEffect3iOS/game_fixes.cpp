// Mass Effect 3: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.14 (title 4541095D). Disc 1 (media 445C882A) and
// Disc 2 (media 3FCD7B99) carry the same executable under different encryption keys; both
// translate to identical code, so one build runs either disc.

#include "masseffect3_pch.h"

#include <rex/filesystem/file_system.h>
#include <rex/filesystem/mount.h>
#include <rex/kernel/title_paths.h>
#include <rex/kernel/title_runtime.h>
#include <rex/logging/log_category.h>

#include <sched.h>
#include <time.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <mutex>
#include <string>
#include <system_error>

// Disc swap. The campaign spans two discs. When a mission needs the other disc, sub_82CFB700
// creates an event, calls the game's wrapper sub_831313F0(disc, event, strings), which calls
// XamSwapDisc, and then waits on the event for as long as it takes. A console's XAM shows its
// "insert disc" screen and signals the event once that disc is in the drive. ReXGlue's
// XamSwapDisc is a stub that returns success and never signals it, so the game would wait for
// good.
//
// The port keeps both disc images next to each other: "<name>.iso" (Disc 1) and
// "<name> Disc 2.iso". The app starts from the one given as title.game_root (Disc 1 on the
// phone). The first request for the other disc mounts its image as a second device; each request
// then points game: and d: at the requested disc and signals the event, as XAM would with that
// disc inserted. The first disc stays mounted, so files the game still holds open on it keep
// working. A request for a disc whose image is missing is left pending, as on a console with no
// disc in the drive, and logged.
namespace {

constexpr std::string_view kOtherDevice = "\\Device\\MassEffect3OtherDisc";
constexpr std::string_view kDisc2Suffix = " Disc 2";

std::mutex g_disc_mutex;
u32 g_root_disc = 0;     // the disc given as title.game_root; 0 until the first request
u32 g_current_disc = 0;  // the disc game: points at
std::string g_root_device;  // the standard game partition, read from the game: link
std::filesystem::path g_other_image;

// Reads which disc the starting image is from its file name and where the other one is.
bool FindDiscs(rex::kernel::TitleRuntime& runtime) {
  const auto link = runtime.GetFileSystem().FindLink("game:");
  if (!link) {
    REXLOG_ERROR("Disc swap: game: is not linked");
    return false;
  }
  g_root_device = *link;
  const std::filesystem::path root = runtime.GetTitlePaths().game_root.Get();
  const std::string stem = root.stem().string();
  const std::string extension = root.extension().string();
  if (stem.ends_with(kDisc2Suffix)) {
    g_root_disc = 2;
    g_other_image =
        root.parent_path() / (stem.substr(0, stem.size() - kDisc2Suffix.size()) + extension);
  } else {
    g_root_disc = 1;
    g_other_image = root.parent_path() / (stem + std::string(kDisc2Suffix) + extension);
  }
  g_current_disc = g_root_disc;
  REXLOG_INFO("Disc swap: started from Disc {}; Disc {} is '{}'", g_root_disc, 3 - g_root_disc,
              g_other_image.string());
  return true;
}

// Points game: and d: at the device holding the requested disc. Returns false when that disc's
// image is not available.
bool InsertDisc(u32 disc) {
  rex::kernel::TitleRuntime* runtime = REX_RUNTIME();
  if (!runtime || (disc != 1 && disc != 2)) {
    return false;
  }
  rex::filesystem::IFileSystem& files = runtime->GetFileSystem();
  std::lock_guard lock(g_disc_mutex);
  if (!g_root_disc && !FindDiscs(*runtime)) {
    return false;
  }
  if (disc == g_current_disc) {
    return true;
  }
  std::string device = g_root_device;
  if (disc != g_root_disc) {
    const bool mounted = std::ranges::any_of(
        files.GetMounts(), [](const auto& mount) { return mount.path == kOtherDevice; });
    if (!mounted) {
      std::error_code ec;
      if (!std::filesystem::is_regular_file(g_other_image, ec)) {
        REXLOG_ERROR("Disc swap: Disc {} is not available; copy it to '{}'", disc,
                     g_other_image.string());
        return false;
      }
      if (auto result = files.Mount({std::string(kOtherDevice),
                                     rex::filesystem::ProviderType::kDiscImage,
                                     g_other_image,
                                     rex::filesystem::MountFlags::kNone,
                                     {}});
          !result) {
        REXLOG_ERROR("Disc swap: cannot mount '{}': {}", g_other_image.string(),
                     result.error().message);
        return false;
      }
      REXLOG_INFO("Disc swap: mounted '{}'", g_other_image.string());
    }
    device = std::string(kOtherDevice);
  }
  for (const char* link : {"game:", "d:"}) {
    (void)files.Unlink(link);
    if (auto result = files.Link(link, device); !result) {
      REXLOG_ERROR("Disc swap: cannot link {} to {}: {}", link, device, result.error().message);
      return false;
    }
  }
  REXLOG_INFO("Disc swap: Disc {} is now in the drive ({})", disc, device);
  g_current_disc = disc;
  return true;
}

}  // namespace

REX_EXTERN(__imp__NtSetEvent);
REX_EXTERN(__imp__sub_831313F0);
REX_HOOK_RAW(sub_831313F0) {
  const u32 disc = ctx.r3.u32 & 0xFF;
  const u32 event = ctx.r4.u32;
  __imp__sub_831313F0(ctx, base);
  const u32 result = ctx.r3.u32;
  const bool inserted = result == 0 && InsertDisc(disc);
  REXLOG_INFO("XamSwapDisc({}) returned {}; {}", disc, result,
              inserted ? "signalled" : "left pending");
  if (inserted && event != 0) {
    const PPCContext saved = ctx;
    ctx.r3.u64 = event;
    ctx.r4.u64 = 0;  // no previous-state output
    __imp__NtSetEvent(ctx, base);
    ctx = saved;
  }
}

// The XDK Direct3D library waits for the GPU (ring buffer space, fences) in loops that call
// sub_82E6B5F8 with a wait record the caller set up (+0 device, +4 reason, +20 start timebase).
// It pauses with 32 db16cyc instructions, checks for a GPU hang, and returns 1 to keep waiting.
// The pause translates to nothing, so the rendering thread spun a whole core while it waited for
// the renderer's command thread (the same check as WWE 2K17's sub_82B80C30 and Prototype 2's
// sub_82C73C08). A check that says "keep waiting" yields during the first millisecond of a wait,
// so short waits end as soon as the GPU catches up, and sleeps 0.1 ms at a time after that.
REX_EXTERN(__imp__sub_82E6B5F8);
REX_HOOK_RAW(sub_82E6B5F8) {
  using Clock = std::chrono::steady_clock;
  thread_local u32 wait_record = 0;
  thread_local u32 wait_started_tb = 0;
  thread_local Clock::time_point wait_started;
  const u32 record = ctx.r3.u32;
  __imp__sub_82E6B5F8(ctx, base);
  if (ctx.r3.u32 == 0) {
    return;
  }
  const u32 started_tb = REX_LOAD_U32(record + 20);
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

// Unreal Engine 3 culls with occlusion queries, and the rendering thread waits for each answer in
// sub_82B68808: call the Direct3D GetData (sub_82E6C440), pause for eight db16cyc, repeat. The
// answers arrive late in the frame, so without the pause the thread held 99% of a core even at
// the title screen. The manifest calls this in place of the pause: it yields during the first
// millisecond of a wait, then sleeps 0.1 ms per check. A call more than a millisecond after the
// last one belongs to a new wait.
void MassEffect3QueryPollPause() {
  using Clock = std::chrono::steady_clock;
  thread_local Clock::time_point wait_started;
  thread_local Clock::time_point last_pause;
  const auto now = Clock::now();
  if (now - last_pause > std::chrono::milliseconds(1)) {
    wait_started = now;
  }
  if (now - wait_started < std::chrono::milliseconds(1)) {
    sched_yield();
  } else {
    const timespec pause = {0, 100000};
    nanosleep(&pause, nullptr);
  }
  last_pause = Clock::now();
}
