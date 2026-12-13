// The Game of the Year Edition ships its add-ons (Catwoman Bundle Pack, Harley Quinn's Revenge, The
// Arkham Bundle, Challenge Map Pack, Batman Inc. Batsuit Skin) as five content packages on Disc 2
// (content/0000000000000000/57520802/00000002/), which a console installs before playing Disc 1.
// This port runs Disc 1, so the host installs them instead: copy package files into a "DLC" folder
// in the app root and the next launch installs each one.

#pragma once

#include <chrono>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

#include <rex/kernel/title_runtime.h>
#include <rex/logging/log_category.h>
#include <rex/xam/content_manager.h>

namespace batmanac {

// Installs every file in <app root>/DLC into the profile-independent content store, replacing an
// earlier install of the same package, and deletes each file after its install succeeds. A package
// for another title or a failed install leaves the file in place. Runs before the guest starts.
inline void InstallDlcPackages(rex::kernel::TitleRuntime& title,
                               const std::filesystem::path& app_root) {
  const std::filesystem::path folder = app_root / "DLC";
  std::error_code ec;
  if (!std::filesystem::is_directory(folder, ec)) {
    return;
  }
  std::vector<std::filesystem::path> packages;
  for (const auto& entry : std::filesystem::directory_iterator(folder, ec)) {
    if (entry.is_regular_file(ec) && entry.path().filename().string().front() != '.') {
      packages.push_back(entry.path());
    }
  }
  for (const std::filesystem::path& package : packages) {
    const auto start = std::chrono::steady_clock::now();
    rex::xam::InstallOptions options;
    options.require_running_title = true;
    options.extract = true;
    auto result = title.GetContentManager().InstallContent(package, options);
    if (!result) {
      REXLOG_ERROR("DLC install of '{}' failed: {}", package.filename().string(),
                   result.error().GetDescription());
      continue;
    }
    std::filesystem::remove(package, ec);
    REXLOG_INFO("DLC '{}' installed in {} ms", package.filename().string(),
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::steady_clock::now() - start)
                    .count());
  }
}

}  // namespace batmanac
