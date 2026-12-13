#import "background_shaders.h"
#import <Foundation/Foundation.h>

#include <cstdlib>
#include <string>
#include <vector>

#include <rex/app/title_app.h>
#include <rex/ui/ui_system.h>

#include "apf2k8_init.h"
#include "game_overlay.h"
#include "game_settings.h"
#include "../renderer_options.h"

#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_main.h>

namespace {

class Apf2k8App final : public rex::app::TitleApp {
 public:
  Apf2k8App() : TitleApp("apf2k8", kPPCImageConfig) {
    apf2k8::ConfigureShaders(background_shaders::Enabled(apf2k8::kBackgroundByDefault));
  }
};

// The direct Metal driver when the app bundles it, otherwise Vulkan on MoltenVK. Setting
// APF2K8_GPU=vulkan in the environment selects Vulkan either way.
void AppendGraphicsDriver(std::vector<std::string>& settings) {
  NSString* metal = [NSBundle.mainBundle.privateFrameworksPath
      stringByAppendingPathComponent:@"librexgpu-xenos-metal.dylib"];
  const char* choice = std::getenv("APF2K8_GPU");
  const bool vulkan = choice && std::string(choice) == "vulkan";
  if (!vulkan && [NSFileManager.defaultManager fileExistsAtPath:metal]) {
    settings.emplace_back("--gpu.driver=metal");
    // The renderer reads vertex data straight from guest memory by default (zero copy), so the
    // GPU reads it when it executes, after the game has been told the draw is done. The game then
    // refills its dynamic vertex buffers early: score bar text and player shadows flicker.
    // Copying the pages the game changed at submission keeps each draw's data. Kept if the
    // launch environment already sets REX_METAL_OPTIONS.
    setenv("REX_METAL_OPTIONS", "--shared_memory_zero_copy=false", 0);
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
      NSLog(@"All-Pro Football 2K8 could not find the app's Documents directory.");
      return 1;
    }

    const std::string root(path);
    std::vector<std::string> settings{
        "--app.root=" + root,
        "--title.game_root=" + root + "/All-Pro Football 2K8.iso",
        "--ui.sdl.high_pixel_density=false",
        "--apu.driver=remoteio",
        "--hid.shared_pads=true",
        // The game keeps a 418 MiB heap from the start. With that, the runtime's default 480 MiB
        // title memory cap (512 is not enough either) refuses the next thread's stack and the
        // game reads through the null thread handle. 0 removes the cap.
        "--runtime.title_memory_mb=0",
    };
    AppendGraphicsDriver(settings);
    AppendGraphicsPreferences(settings);
    for (int i = 1; i < argc; ++i) {
      settings.emplace_back(argv[i]);
    }
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    Apf2k8App game;
    if (game.Init(rex::CLIArgList::Parse(settings))) {
      GameOverlay* overlay = nil;
      if (const auto window = game.GetUI().GetNativeWindow();
          window && window->type == rex::NativeWindow::Type::kUIKit) {
        UIWindow* uiWindow = (__bridge UIWindow*)window->window;
        overlay = [[GameOverlay alloc] initWithGraphics:game.GetGraphics()];
        overlay.frame = uiWindow.bounds;
        [uiWindow addSubview:overlay];
      }
      if (game.LaunchTitle()) {
        while (game.RunFrame()) {
          @autoreleasepool {
            [overlay refresh];
          }
        }
      }
      [overlay disconnect];
    }
    return game.Shutdown();
  }
}
