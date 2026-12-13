#import <Foundation/Foundation.h>

#include <cstdlib>
#include <string>
#include <vector>

#include <rex/app/title_app.h>
#include <rex/ui/ui_system.h>

#include "crysis3_init.h"
#include "game_overlay.h"
#include "game_settings.h"

#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_main.h>

namespace {

class Crysis3App final : public rex::app::TitleApp {
 public:
  Crysis3App() : TitleApp("crysis3", kPPCImageConfig) {}
};

// The direct Metal driver when the app bundles it, otherwise Vulkan on MoltenVK. Setting
// CRYSIS3_GPU=vulkan in the environment selects Vulkan either way.
void AppendGraphicsDriver(std::vector<std::string>& settings) {
  NSString* metal = [NSBundle.mainBundle.privateFrameworksPath
      stringByAppendingPathComponent:@"librexgpu-xenos-metal.dylib"];
  const char* choice = std::getenv("CRYSIS3_GPU");
  const bool vulkan = choice && std::string(choice) == "vulkan";
  if (!vulkan && [NSFileManager.defaultManager fileExistsAtPath:metal]) {
    settings.emplace_back("--gpu.driver=metal");
    return;
  }
  for (const char* setting : {
           "--gpu.driver=vulkan",
           "--gpu.xenos.allow_invalid_fetch_constants=true",
           "--gpu.xenos.readback_resolve=fast",
           "--gpu.xenos.readback_resolve_max_kb=256",
           "--gpu.vulkan.upload_guest_memory_at_submission_start=true",
           "--gpu.xenos.resolve_to_texture=true",
           "--gpu.xenos.gamma_render_target_as_unorm16=false",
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
      NSLog(@"Crysis 3 could not find the app's Documents directory.");
      return 1;
    }

    const std::string root(path);
    std::vector<std::string> settings{
        "--app.root=" + root,
        "--title.game_root=" + root + "/Crysis 3.iso",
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
    Crysis3App game;
    if (game.Init(rex::CLIArgList::Parse(settings))) {
      CrysisGameOverlay* overlay = nil;
      if (const auto window = game.GetUI().GetNativeWindow();
          window && window->type == rex::NativeWindow::Type::kUIKit) {
        UIWindow* uiWindow = (__bridge UIWindow*)window->window;
        overlay = [[CrysisGameOverlay alloc] initWithGraphics:game.GetGraphics()];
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
