#import "background_shaders.h"
#import <Foundation/Foundation.h>

#include <atomic>
#include <cstdlib>
#include <string>
#include <vector>

#include <rex/app/title_app.h>
#include <rex/gpu/graphics_system.h>
#include <rex/ui/ui_system.h>

#include "fh2_init.h"
#include "fh2_touch_bridge.h"
#include "game_settings.h"
#include "../renderer_options.h"

#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_main.h>

extern "C" std::atomic<float> rex_fps_guest;

namespace {

class HorizonApp final : public rex::app::TitleApp {
 public:
  HorizonApp() : TitleApp("fh2", kPPCImageConfig) {
    fh2::ConfigureShaders(background_shaders::Enabled(fh2::kBackgroundByDefault));
  }
};

// The direct Metal driver when the app bundles it, otherwise Vulkan on MoltenVK. Setting
// FH2_GPU=vulkan in the environment selects Vulkan either way.
void AppendGraphicsDriver(std::vector<std::string>& settings) {
  NSString* metal = [NSBundle.mainBundle.privateFrameworksPath
      stringByAppendingPathComponent:@"librexgpu-xenos-metal.dylib"];
  const char* choice = std::getenv("FH2_GPU");
  const bool vulkan = choice && std::string(choice) == "vulkan";
  if (!vulkan && [NSFileManager.defaultManager fileExistsAtPath:metal]) {
    settings.emplace_back("--gpu.driver=metal");
    return;
  }
  for (const char* setting : {
           "--gpu.driver=vulkan",
           "--gpu.vulkan.async_skip_incomplete_frames=false",
           "--gpu.anisotropic_override=-1",
       }) {
    settings.emplace_back(setting);
  }
}

}  // namespace

int main(int argc, char** argv) {
  @autoreleasepool {
    NSURL* documents = [[NSFileManager defaultManager] URLsForDirectory:NSDocumentDirectory
                                                            inDomains:NSUserDomainMask].firstObject;
    const char* path = documents.fileSystemRepresentation;
    if (!path) {
      NSLog(@"Forza Horizon 2 could not find the app's Documents directory.");
      return 1;
    }

    const std::string root(path);
    std::vector<std::string> settings{
        "--app.root=" + root,
        "--title.game_root=" + root + "/Forza Horizon 2.iso",
        "--ui.sdl.high_pixel_density=false",
        "--apu.driver=remoteio",
        "--hid.shared_pads=true",
    };
    AppendGraphicsDriver(settings);
    AppendGraphicsPreferences(settings);
    for (int i = 1; i < argc; ++i) {
      settings.emplace_back(argv[i]);
    }
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    HorizonApp game;
    if (game.Init(rex::CLIArgList::Parse(settings))) {
      fh2_touch_install();
      if (game.LaunchTitle()) {
        while (game.RunFrame()) {
          rex_fps_guest.store(float(game.GetGraphics().GetFrameStats().fps), std::memory_order_relaxed);
        }
      }
    }
    return game.Shutdown();
  }
}
