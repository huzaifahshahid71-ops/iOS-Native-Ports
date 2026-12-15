// sst_rematch - ReXGlue Recompiled Project (iOS)
//
// SEGA Superstars Tennis (Xbox 360) on the iOS port of ReXGlue, from
// m1ndcrap/Sega-Superstars-Tennis-ReMatch. This class adds what iOS needs:
// paths inside the app container, the disc image picker, and the settings that
// suit an iPhone GPU through MoltenVK (from the Simpsons, NFSMW and MC360 ports
// of this SDK).

#pragma once

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/rex_app.h>
#if REX_PLATFORM_IOS
#include "iso_import.h"
#include <rex/chrono/clock.h>
#include <rex/audio/audio_system.h>
#include <rex/ui/windowed_app_context_sdl.h>
#endif

#include "test_harness.h"

#include <chrono>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>

#if REX_PLATFORM_MAC
#include <CoreFoundation/CoreFoundation.h>
#include <rex/cvar_defaults.h>
#include <rex/filesystem/devices/disc_image_device.h>

#include <algorithm>
#include <string>
#include <utility>
#include <vector>
#endif

class SstRematchApp : public rex::ReXApp {
 public:
  using rex::ReXApp::ReXApp;

  static std::unique_ptr<rex::ui::WindowedApp> Create(rex::ui::WindowedAppContext& ctx) {
    return std::unique_ptr<SstRematchApp>(new SstRematchApp(ctx, "sst_rematch", PPCImageConfig));
  }

 protected:
#if REX_PLATFORM_MAC && !REX_PLATFORM_IOS
  // macOS: the same port running natively, used to test the iPhone build's
  // code paths (Metal through MoltenVK, arm64, 16 KB pages) on a Mac. The game
  // folder comes from --game_data_root as on desktop.
  void OnConfigurePaths(rex::PathConfig& paths) override {
    SetDefaults();
    shots_dir_ = paths.user_data_root / "shots";
  }

  void OnPostSetup() override {
    SetGuestFrameStats([this] { return SampleFrame(); });
    StartTestHarness();
  }

  void OnShutdown() override { shots_.Stop(); }
#endif

#if REX_PLATFORM_IOS
  std::optional<rex::PathConfig> OnFinalizePaths(
      const rex::PathConfig& defaults, std::function<void(rex::PathConfig)> resume) override {
    std::error_code ec;
    if (std::filesystem::is_regular_file(defaults.game_data_root, ec) ||
        std::filesystem::is_regular_file(defaults.game_data_root / "default.xex", ec)) return defaults;
    SstImportISO([defaults, resume = std::move(resume)](std::filesystem::path image) mutable {
      auto paths = defaults;
      paths.game_data_root = std::move(image);
      resume(std::move(paths));
    });
    return std::nullopt;
  }

  // iOS starts the app with no arguments and its bundle is read-only, so
  // everything lives in <container>/Documents, which the Files app shows
  // (UIFileSharingEnabled + LSSupportsOpeningDocumentsInPlace):
  //
  //   Documents/game/          the extracted disc (default.xex, RESOURCE.PAC, resource/)
  //   Documents/userdata/      saves and the profile
  //   Documents/cache/         shader cache
  //   Documents/sst_rematch.toml  settings, editable from Files
  //
  // Defaults go through SetDefaultByName: it ranks below the config file and,
  // unlike SetFlagByName, reaches cvars owned by the GPU plugin, which only
  // registers after this hook runs.
  void OnConfigurePaths(rex::PathConfig& paths) override {
    const auto docs = Documents();
    std::error_code ec;
    if (paths.game_data_root.empty()) {
      paths.game_data_root = docs / "game";
    }
    paths.user_data_root = docs / "userdata";
    paths.cache_root = docs / "cache";
    paths.config_path = docs / "sst_rematch.toml";
    for (const auto& dir : {paths.game_data_root, paths.user_data_root, paths.cache_root}) {
      std::filesystem::create_directories(dir, ec);
    }
    RunCleanupRequest(docs, paths.game_data_root);
    WriteDefaultConfig(paths.config_path);
    SetDefaults();
    shots_dir_ = paths.user_data_root / "shots";
    // Files app import: prefer an explicitly named image over extracted data.
    for (const auto& image : {docs / "game.iso", docs / "game.xiso", docs / "game" / "game.iso"}) {
      if (std::filesystem::is_regular_file(image, ec)) {
        paths.game_data_root = image;
        break;
      }
    }
    REXLOG_INFO("iOS paths: game={} config={}", paths.game_data_root.string(),
                paths.config_path.string());
  }

  void OnPostSetup() override {
    static_cast<rex::ui::SDLWindowedAppContext&>(app_context()).SetLifecycleCallback(
        [this](bool backgrounded) {
          if (backgrounded) {
            static_cast<rex::audio::AudioSystem*>(runtime()->audio_system())->SetBackgrounded(true);
            rex::chrono::Clock::SetPaused(true);
            runtime()->graphics_system()->SetBackgrounded(true);
            REXLOG_INFO("iOS: gameplay suspended; session retained");
            rex::FlushLogging();
          } else {
            rex::chrono::Clock::SetPaused(false);
            static_cast<rex::audio::AudioSystem*>(runtime()->audio_system())->SetBackgrounded(false);
            runtime()->graphics_system()->SetBackgrounded(false);
            has_last_frame_ = false;
            REXLOG_INFO("iOS: gameplay resumed in the existing session");
          }
        });
    // "Guest: N FPS" in the F3 overlay; the SDK only shows it once an app
    // provides frame timing.
    SetGuestFrameStats([this] { return SampleFrame(); });
    StartTestHarness();
  }

  void OnShutdown() override {
    static_cast<rex::ui::SDLWindowedAppContext&>(app_context()).SetLifecycleCallback({});
    shots_.Stop();
  }
#endif

 private:
#if REX_PLATFORM_IOS
  static std::filesystem::path Documents() {
    const char* home = std::getenv("HOME");
    return std::filesystem::path(home && home[0] ? home : ".") / "Documents";
  }

  // Documents/cleanup.txt: game data paths to delete, one per line, relative to
  // Documents/game (for example "resource/Movie"). Without USB the phone's
  // files can only be added from a computer, not removed, so a computer places
  // this list and the next launch applies it, once. Nothing outside the game
  // folder can be named.
  static void RunCleanupRequest(const std::filesystem::path& docs,
                                const std::filesystem::path& game_root) {
    const auto request = docs / "cleanup.txt";
    std::error_code ec;
    if (!std::filesystem::exists(request, ec)) {
      return;
    }
    std::ifstream in(request);
    std::string line;
    while (std::getline(in, line)) {
      while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
        line.pop_back();
      }
      const std::filesystem::path relative(line);
      if (line.empty() || line[0] == '#' || relative.is_absolute() ||
          std::any_of(relative.begin(), relative.end(),
                      [](const std::filesystem::path& part) { return part == ".."; })) {
        continue;
      }
      const auto target = game_root / relative;
      const auto removed = std::filesystem::remove_all(target, ec);
      REXLOG_INFO("cleanup.txt: removed {} ({} entries){}", target.string(),
                  ec ? 0 : removed, ec ? " - " + ec.message() : "");
    }
    in.close();
    std::filesystem::remove(request, ec);
  }

#endif

#if REX_PLATFORM_MAC
#if REX_PLATFORM_IOS
  static void WriteDefaultConfig(const std::filesystem::path& path) {
    if (std::filesystem::exists(path)) {
      return;
    }
    std::ofstream out(path);
    if (!out) {
      return;
    }
    out << "# SEGA Superstars Tennis settings. Edit in the Files app; takes effect on relaunch.\n"
           "gpu_plugin = \"xenos\"\n"
           "\n"
           "# The game renders 16:9 and the panel is wider.\n"
           "#   false -> stretch to fill, true -> keep the aspect with side bars\n"
           "present_letterbox = false\n"
           "\n"
           "# On-screen gamepad: \"auto\" shows it while no controller is connected,\n"
           "# \"on\" always, \"off\" never. touch_controls_opacity (0.1 to 1.0) dims it.\n"
           "touch_controls = \"auto\"\n";
  }

#endif

  // The disc has English, French, German, Spanish and Italian text and speech:
  // default the console language to the device's own when it is one of them.
  // user_language in sst_rematch.toml still overrides it.
  static void SetLanguageDefault() {
    // Xbox 360 XC_LANGUAGE_* values.
    static const std::pair<const char*, int> kLanguages[] = {
        {"en", 1}, {"de", 3}, {"fr", 4}, {"es", 5}, {"it", 6},
    };
    CFArrayRef preferred = CFLocaleCopyPreferredLanguages();
    if (!preferred) {
      return;
    }
    for (CFIndex i = 0; i < CFArrayGetCount(preferred); ++i) {
      char code[16] = {};
      auto language = static_cast<CFStringRef>(CFArrayGetValueAtIndex(preferred, i));
      if (!CFStringGetCString(language, code, sizeof(code), kCFStringEncodingUTF8)) {
        continue;
      }
      const std::string two(code, std::min<size_t>(2, std::strlen(code)));
      const auto match = std::find_if(std::begin(kLanguages), std::end(kLanguages),
                                      [&](const auto& entry) { return two == entry.first; });
      if (match != std::end(kLanguages)) {
        rex::cvar::SetDefaultByName("user_language", std::to_string(match->second));
        REXLOG_INFO("Game language: {} (user_language {})", match->first, match->second);
        break;
      }
    }
    CFRelease(preferred);
  }

  static void SetDefaults() {
    using rex::cvar::SetDefaultByName;
    // The Xenos GPU emulation; empty would disable graphics entirely.
    SetDefaultByName("gpu_plugin", "xenos");
    SetDefaultByName("vulkan_log_debug_messages", "false");
    SetDefaultByName("present_letterbox", "false");
    // The game asks for the profile on the controller's own port and, with
    // only slot 0 signed in, refuses to save ("not signed into a gamer
    // profile"). Upstream aliases every slot to the one local profile.
    SetDefaultByName("signin_all_user_slots", "true");

    // MoltenVK has no fragment-input coverage mask, and emulating the EDRAM in
    // the pixel shader is slow on this GPU: host render targets let the
    // hardware do coverage and blending.
    SetDefaultByName("fsi_sample_mask_from_sample_id", "true");
    SetDefaultByName("render_target_path_vulkan", "fbo");

    // Performance defaults proven on the MC360 and NFSMW ports of this SDK.
    //
    // Marking every uploaded page stale each frame re-copied all of guest
    // memory the GPU reads, every frame.
    SetDefaultByName("clear_memory_page_state", "false");
    // One queue submission per frame, not one per command buffer end.
    SetDefaultByName("vulkan_submit_on_primary_buffer_end", "false");
    // FIFO only: vsync-locked, evenly paced frames.
    SetDefaultByName("vulkan_allow_present_mode_immediate", "false");
    SetDefaultByName("vulkan_allow_present_mode_mailbox", "false");
    SetDefaultByName("vulkan_allow_present_mode_fifo_relaxed", "false");
    SetDefaultByName("framerate_limit", "60");
#if REX_PLATFORM_IOS
    SetDefaultByName("guest_vblank_rate", "60");
    SetDefaultByName("clock_no_scaling", "false");
#endif
    // Clear rectangles drawn with Direct3D's unbounded 8192 scissor: find their
    // real extent by running the vertex shader on the CPU, as Xenia does.
    SetDefaultByName("execute_unclipped_draw_vs_on_cpu", "true");
    // Apple's tile-based GPU loads and stores the whole render area of every
    // render pass: upload rewritten guest pages between passes, and size the
    // passes to what their draws write.
    SetDefaultByName("vulkan_batch_dirty_uploads", "true");
    SetDefaultByName("vulkan_tight_render_area", "true");
    // Unified memory: write CPU-modified pages straight into the GPU's buffer
    // when no queued work reads them, and move the rest to the start of the
    // submission instead of a copy that ends the render pass (36 -> 25 pass
    // ends per frame in the first level; both from the NFSMW port).
    SetDefaultByName("vulkan_shared_memory_direct_upload", "true");
    SetDefaultByName("vulkan_defer_cpu_uploads", "true");
    // Room for scheduling hiccups on a busy or warm phone.
    SetDefaultByName("audio_maxqframes", "16");
    // A CPU write to memory the GPU reads invalidates only its own 16 KB page,
    // not the surrounding 1 MB: the game's heap mixes CPU data with static
    // vertex buffers and textures, and the widening re-uploaded ~550 MB/s and
    // re-decoded every texture each frame (51 -> 60 FPS on an M1, uploads
    // 550 -> 85 MB/s, the write faults cost ~3% of the game thread).
    SetDefaultByName("shared_memory_invalidation_widen_kb", "16");
    // The game clears through 4x MSAA views of its single-sampled targets;
    // sharing one host target between both views removes the copy on every
    // switch (10 -> 2 full-screen EDRAM transfers per frame in the first level).
    SetDefaultByName("vulkan_msaa_as_single_sample", "true");
    // The game's shaders export vertex data to memory 30-50 times a frame in a
    // match, for the GPU's own later draws. Reading each export back for the
    // CPU waited for the GPU every time: 79% of the GPU thread, 12-14 FPS on an
    // iPhone 14 Pro Max; without it 28-31 FPS, with the same picture.
    SetDefaultByName("readback_memexport", "false");
#if REX_PLATFORM_IOS
    // iOS pulls 1024 samples per audio request; call the game's mixer once per
    // 256-sample frame as the console does instead of four times back to back
    // (choppy audio in the NFSMW port).
    SetDefaultByName("audio_pace_callbacks", "true");
#endif
    SetLanguageDefault();
  }

  rex::ui::FrameStats SampleFrame() {
    using Clock = std::chrono::steady_clock;
    const auto now = Clock::now();
    const double dt_ms = std::chrono::duration<double, std::milli>(now - last_frame_).count();
    // Skip the first interval and any absurd one: after the overlay reopens,
    // "previous" covers the whole time it was closed.
    const bool valid = has_last_frame_ && dt_ms > 0.0 && dt_ms < 1000.0;
    last_frame_ = now;
    has_last_frame_ = true;
    if (valid) {
      smoothed_ms_ = smoothed_ms_ <= 0.0 ? dt_ms : smoothed_ms_ * 0.9 + dt_ms * 0.1;
      stats_.frame_time_ms = smoothed_ms_;
      stats_.fps = smoothed_ms_ > 0.0 ? 1000.0 / smoothed_ms_ : 0.0;
      stats_.frame_count = ++frame_count_;
    }
    return stats_;
  }

  // Scripted gamepad and screenshots for unattended testing (test_harness.h).
  void StartTestHarness() {
    sst::AutoplayInputDriver::InstallFromEnvironment(runtime()->input_system());
    if (auto* graphics = runtime()->graphics_system()) {
      shots_.StartFromEnvironment(graphics->presenter(), shots_dir_);
    }
  }

  sst::ShotTaker shots_;
  std::filesystem::path shots_dir_;
  rex::ui::FrameStats stats_{};
  std::chrono::steady_clock::time_point last_frame_{};
  double smoothed_ms_ = 0.0;
  uint64_t frame_count_ = 0;
  bool has_last_frame_ = false;
#endif
};
