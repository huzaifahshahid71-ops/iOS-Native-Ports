// Max Payne 3: game-specific host code.
//
// Every address belongs to default.xex 0.0.0.6 (title 5454086B). Disc 1 (media 1DFE6863) and
// Disc 2 (media 1FE2BB66) carry the same executable under different encryption keys; both
// translate to identical code, so one build runs either disc.

#include "maxpayne3_pch.h"

#include <rex/filesystem/file_system.h>
#include <rex/filesystem/mount.h>
#include <rex/kernel/title_paths.h>
#include <rex/kernel/title_runtime.h>
#include <rex/logging/log_category.h>

#include <time.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <mutex>
#include <string>
#include <system_error>

// Disc swap. The campaign spans two discs. When a chapter needs the other disc, sub_82305738
// creates an event, calls the game's wrapper sub_82FC6848(disc, event, strings), which calls
// XamSwapDisc, and then waits on the event with no timeout. A console's XAM shows its "insert
// disc" screen and signals the event once that disc is in the drive. ReXGlue's XamSwapDisc is a
// stub that returns success and never signals it, so the game would wait for good.
//
// The port keeps both disc images next to each other: "<name>.iso" (Disc 1) and
// "<name> Disc 2.iso". The app starts from the one given as title.game_root (Disc 1 on the
// phone). The first request for the other disc mounts its image as a second device; each request
// then points game: and d: at the requested disc and signals the event, as XAM would with that
// disc inserted. The first disc stays mounted, so files the game still holds open on it keep
// working. A request for a disc whose image is missing is left pending, as on a console with no
// disc in the drive, and logged.
namespace {

constexpr std::string_view kOtherDevice = "\\Device\\MaxPayne3OtherDisc";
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
REX_EXTERN(__imp__sub_82FC6848);
REX_HOOK_RAW(sub_82FC6848) {
  const u32 disc = ctx.r3.u32 & 0xFF;
  const u32 event = ctx.r4.u32;
  __imp__sub_82FC6848(ctx, base);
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

namespace {

// Display refreshes from one picture to the next: 2 is 30 FPS at 60 Hz. MAXPAYNE3_FRAME_INTERVAL=0
// in the environment leaves the game's own pacing.
u32 FrameInterval() {
  static const u32 interval = [] {
    const char* text = std::getenv("MAXPAYNE3_FRAME_INTERVAL");
    return static_cast<u32>(text ? std::clamp(std::atoi(text), 0, 4) : 2);
  }();
  return interval;
}

}  // namespace

// The game asks Direct3D for two refreshes a picture, but its own swap callback then replaces the
// refresh Direct3D chose with the next one available. The game then ran at 33 FPS, with about one
// picture in five up for one refresh and the rest for two, which jerks. This keeps the callback's
// choice for late pictures and holds early ones for the interval.
// r3 is the swap record: +12 the refresh of the picture before, +20 the refresh for this one.
REX_EXTERN(__imp__sub_82D9F090);
REX_HOOK_RAW(sub_82D9F090) {
  const u32 record = ctx.r3.u32;
  __imp__sub_82D9F090(ctx, base);
  const u32 previous = REX_LOAD_U32(record + 12);
  const u32 earliest = previous + FrameInterval();
  if (static_cast<i32>(REX_LOAD_U32(record + 20) - earliest) < 0) {
    REX_STORE_U32(record + 20, earliest);
  }
  // One log line for every 300 pictures: how many refreshes each stayed on the screen.
  static std::array<u32, 6> held = {};
  static u32 pictures = 0;
  ++held[std::min<u32>(REX_LOAD_U32(record + 20) - previous, 5)];
  if (++pictures % 300 == 0) {
    REXLOG_INFO("Pacing: refreshes per picture: one {}, two {}, three {}, four {}, more {}", held[1],
                held[2], held[3], held[4], held[5]);
    held.fill(0);
  }
}

// Presents a frame, on the render thread. The game drops the picture if the one before is not on
// the screen yet, so with the interval above it waits for that first; the thread sleeps. The
// device holds the number of pictures shown at +16976; the game counts its own at 0x837D5DC4.
REX_EXTERN(__imp__sub_82D9F108);
REX_HOOK_RAW(sub_82D9F108) {
  if (FrameInterval() != 0) {
    using Clock = std::chrono::steady_clock;
    const u32 device = REX_LOAD_U32(0x837D5BD4);
    // The limit is for a display that has stopped (the app in the background).
    const auto limit = Clock::now() + std::chrono::milliseconds(250);
    while (static_cast<i32>(REX_LOAD_U32(0x837D5DC4) - REX_LOAD_U32(device + 16976)) >= 1 &&
           Clock::now() < limit) {
      const timespec pause = {0, 250000};
      nanosleep(&pause, nullptr);
    }
  }
  __imp__sub_82D9F108(ctx, base);
}
