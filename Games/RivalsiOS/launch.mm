#include <TargetConditionals.h>
#import <Foundation/Foundation.h>

#include <rex/app/title_app.h>
#include <rex/filesystem/file_system.h>
#include <rex/kernel/title_runtime.h>
#include <rex/logging/log_category.h>
#include <rex/xam/content_manager.h>

#include "nfs_rivals_init.h"
#include "renderer_options.h"

#if TARGET_OS_IOS
#import <Foundation/Foundation.h>

#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_main.h>
#include <rex/ui/ui_system.h>

#import "ios/background_shaders.h"
#include "ios/game_overlay.h"
#include "ios/game_settings.h"
#endif

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <span>
#include <string>
#include <string_view>
#include <unistd.h>
#include <vector>

namespace {

// Selects the direct Metal renderer when the app carries it, and Vulkan through MoltenVK when it
// does not. RIVALS_GPU=vulkan forces Vulkan.
void AppendGraphicsDriver(std::vector<std::string>& settings) {
#if TARGET_OS_IOS
  NSString* libraries = NSBundle.mainBundle.privateFrameworksPath;
#else
  NSString* libraries = NSBundle.mainBundle.executablePath.stringByDeletingLastPathComponent;
#endif
  NSString* metal = [libraries stringByAppendingPathComponent:@"librexgpu-xenos-metal.dylib"];
  const char* forced = std::getenv("RIVALS_GPU");
  if ([NSFileManager.defaultManager fileExistsAtPath:metal] &&
      !(forced && std::string_view(forced) == "vulkan")) {
    settings.emplace_back("--gpu.driver=metal");
    return;
  }
  // The front end polls GPU-written memory before it can finish loading.
  settings.insert(settings.end(),
                  {"--gpu.driver=vulkan", "--gpu.vulkan.readback_memexport=true",
                   "--gpu.xenos.readback_memexport_fast=false",
                   // Show frames whose new shaders are still compiling instead of holding the
                   // picture.
                   "--gpu.vulkan.async_skip_incomplete_frames=false"});
}

constexpr u32 kRivalsTitleId = 0x454109C6;
constexpr std::string_view kHdPackageName = "454109C600000000";
constexpr std::string_view kHdPackagePath =
    R"(game:\content\0000000000000000\454109C6\00000002\454109C600000000)";
constexpr u64 kHdPackageSize = 1587830784;

rex::Result<void> InstallHdContent(rex::kernel::TitleRuntime& title) {
  auto& content = title.GetContentManager();
  const auto installed = content.ListInstalledPackages(kRivalsTitleId);
  if (std::ranges::any_of(installed, [](const rex::xam::InstalledPackage& package) {
        return package.data.GetFileName() == kHdPackageName &&
               package.info.content_type == rex::kernel::XContentType::kMarketplaceContent;
      })) {
    return rex::Ok();
  }

  auto source = title.GetFileSystem().Open(kHdPackagePath, {.require_file = true});
  if (!source) {
    return rex::Err(source.error());
  }
  if (source->file->GetInfo().size != kHdPackageSize) {
    return rex::Err(rex::ErrorCategory::kValidation, "The Rivals HD-content package has an unexpected size");
  }

  std::error_code error;
  auto temporary = std::filesystem::temp_directory_path(error);
  if (error) {
    return rex::Err(rex::ErrorCategory::kIO, "Cannot locate temporary storage for Rivals HD content");
  }
  auto pattern = (temporary / "nfs-rivals-hd.XXXXXX").string();
  if (!mkdtemp(pattern.data())) {
    return rex::Err(rex::ErrorCategory::kIO, "Cannot create temporary storage for Rivals HD content");
  }
  const std::filesystem::path staging(pattern);
  const rex::ScopeGuard cleanup([&] { std::filesystem::remove_all(staging, error); });
  const auto packagePath = staging / kHdPackageName;

  REXLOG_INFO("Installing Rivals HD content from the game disc");
  std::ofstream output(packagePath, std::ios::binary);
  std::vector<u8> buffer(2 * 1024 * 1024);
  for (u64 offset = 0; offset < kHdPackageSize;) {
    const size_t length = std::min<u64>(buffer.size(), kHdPackageSize - offset);
    const auto read = source->file->Read(std::span(buffer).first(length), offset);
    if (!read) {
      return rex::Err(read.error());
    }
    if (*read != length) {
      return rex::Err(rex::ErrorCategory::kIO, "The Rivals HD-content package ended early");
    }
    if (!output.write(reinterpret_cast<const char*>(buffer.data()), length)) {
      return rex::Err(rex::ErrorCategory::kIO, "Cannot stage the Rivals HD-content package");
    }
    offset += length;
  }
  output.close();
  if (!output) {
    return rex::Err(rex::ErrorCategory::kIO, "Cannot finish staging the Rivals HD-content package");
  }

  const auto info = content.InspectPackage(packagePath);
  if (!info) {
    return rex::Err(info.error());
  }
  if (info->title_id != kRivalsTitleId ||
      info->content_type != rex::kernel::XContentType::kMarketplaceContent) {
    return rex::Err(rex::ErrorCategory::kValidation, "The disc package is not Rivals HD content");
  }
  if (const auto result = content.InstallContent(packagePath); !result) {
    return rex::Err(result.error());
  }
  REXLOG_INFO("Installed Rivals HD content");
  return rex::Ok();
}

class RivalsApp final : public rex::app::TitleApp {
 public:
  RivalsApp() : TitleApp("nfs_rivals", kPPCImageConfig) {
#if TARGET_OS_IOS
    rivals::ConfigureShaders(background_shaders::Enabled(rivals::kBackgroundByDefault));
#else
    // RIVALS_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("RIVALS_BACKGROUND_SHADERS");
    rivals::ConfigureShaders(background ? *background == '1' : rivals::kBackgroundByDefault);
#endif
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    return InstallHdContent(title);
  }

#if !TARGET_OS_IOS
  rex::AppSysRequirements GetRequirements() const override {
    auto needs = TitleApp::GetRequirements();
    needs.ui = std::getenv("RIVALS_WINDOW") != nullptr;
    return needs;
  }
#endif
};

int RunRivals(int argc, char** argv) {
  std::vector<std::string> settings;
#if TARGET_OS_IOS
  NSURL* documents = [NSFileManager.defaultManager URLsForDirectory:NSDocumentDirectory
                                                          inDomains:NSUserDomainMask].firstObject;
  const char* path = documents.fileSystemRepresentation;
  if (!path) {
    NSLog(@"Unable to locate the Rivals Documents directory.");
    return 1;
  }
  const std::string root(path);
  settings = {"--app.root=" + root, "--title.game_root=" + root + "/NFS Rivals.iso",
              "--hid.shared_pads=true", "--apu.driver=remoteio",
              "--ui.sdl.high_pixel_density=false", "--runtime.writable_code_segments=true"};
  AppendGraphicsDriver(settings);
  AppendGraphicsPreferences(settings);
  SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
#else
  if (std::getenv("RIVALS_WINDOW")) {
    settings = {"--ui.fullscreen=false", "--hid.mnk_mode=true",
                "--runtime.writable_code_segments=true"};
    AppendGraphicsDriver(settings);
  } else {
    settings = {"--gpu.driver=null", "--ui.driver=none", "--kernel.headless"};
  }
#endif

  for (int i = 1; i < argc; ++i) {
    settings.emplace_back(argv[i]);
  }
  RivalsApp app;
  if (!app.Init(rex::CLIArgList::Parse(settings))) {
    return app.Shutdown();
  }
#if TARGET_OS_IOS
  RivalsGameOverlay* overlay = nil;
  if (const auto window = app.GetUI().GetNativeWindow();
      window && window->type == rex::NativeWindow::Type::kUIKit) {
    UIWindow* uiWindow = (__bridge UIWindow*)window->window;
    overlay = [[RivalsGameOverlay alloc] initWithGraphics:app.GetGraphics()];
    overlay.frame = uiWindow.bounds;
    [uiWindow addSubview:overlay];
  }
  if (app.LaunchTitle()) {
    while (app.RunFrame()) {
      @autoreleasepool {
        [overlay refresh];
      }
    }
  }
  [overlay disconnect];
#else
  if (app.LaunchTitle()) {
    app.Run();
  }
#endif
  return app.Shutdown();
}

}  // namespace

int main(int argc, char** argv) {
#if TARGET_OS_IOS
  @autoreleasepool {
    return RunRivals(argc, argv);
  }
#else
  return RunRivals(argc, argv);
#endif
}
