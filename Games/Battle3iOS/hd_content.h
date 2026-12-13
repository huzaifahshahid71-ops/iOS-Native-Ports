// Battlefield 3's "HD Content" package is installed on a console from Disc 1
// (content/0000000000000000/45410950/00000002/4541095000000000) and used with Disc 2's campaign;
// the game looks for its files on the DLC00000001: drive before the disc. This port runs Disc 2's
// code, so the package is installed by the host instead (as for Battlefield 4, which refused to
// start without it): copy the package file into the app root under its own name and the next
// launch installs it. Running without the package was not tried.

#pragma once

#include <chrono>
#include <filesystem>
#include <string>
#include <system_error>

#include <rex/kernel/title_runtime.h>
#include <rex/logging/log_category.h>
#include <rex/path_settings.h>
#include <rex/xam/content_manager.h>

namespace bf3 {

inline constexpr const char* kHdContentPackage = "4541095000000000";

// Installs <app root>/4541095000000000 into the profile-independent content store whenever that
// file is present, replacing an earlier install, then deletes the copied file. Copying the package
// in again is how an install is repaired. A failed install leaves the earlier one and the file in
// place. Runs before the guest starts.
inline void InstallHdContent(rex::kernel::TitleRuntime& title,
                             const std::filesystem::path& app_root) {
  const std::filesystem::path installed = REX_PATHS().user_root.Get() / "0000000000000000" /
                                          "45410950" / "00000002" / kHdContentPackage;
  const std::filesystem::path source = app_root / kHdContentPackage;
  std::error_code ec;
  if (!std::filesystem::is_regular_file(source, ec)) {
    if (!std::filesystem::is_directory(installed, ec)) {
      REXLOG_WARN("HD content is not installed and '{}' is missing; the game may ask for it",
                  source.string());
    }
    return;
  }
  REXLOG_INFO("Installing HD content from '{}'", source.string());
  const auto start = std::chrono::steady_clock::now();
  rex::xam::InstallOptions options;
  options.require_running_title = false;
  options.extract = true;
  auto result = title.GetContentManager().InstallContent(source, options);
  if (!result) {
    REXLOG_ERROR("HD content install failed: {}", result.error().GetDescription());
    return;
  }
  std::filesystem::remove(source, ec);
  REXLOG_INFO("HD content installed to '{}' in {} ms", installed.string(),
              std::chrono::duration_cast<std::chrono::milliseconds>(
                  std::chrono::steady_clock::now() - start)
                  .count());
}

}  // namespace bf3
