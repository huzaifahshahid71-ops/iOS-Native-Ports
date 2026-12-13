#import <Foundation/Foundation.h>

#include <string>
#include <vector>

#include <rex/app/title_app.h>
#include <rex/ui/ui_system.h>

#include "mvc3_init.h"
#include "game_overlay.h"
#include "game_settings.h"

#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_main.h>

namespace {

class Mvc3App final : public rex::app::TitleApp {
 public:
  Mvc3App() : TitleApp("mvc3", kPPCImageConfig) {}
};

}  // namespace

int main(int argc, char** argv) {
  @autoreleasepool {
    NSURL* documents = [[NSFileManager defaultManager] URLsForDirectory:NSDocumentDirectory
                                                            inDomains:NSUserDomainMask].firstObject;
    const char* path = documents.fileSystemRepresentation;
    if (!path) {
      NSLog(@"Marvel vs. Capcom 3 could not find the app's Documents directory.");
      return 1;
    }

    const std::string root(path);
    std::vector<std::string> settings{
        "--app.root=" + root,
        "--title.game_root=" + root + "/Marvel vs. Capcom 3.iso",
        "--gpu.driver=vulkan",
        // Show frames whose new shaders are still compiling instead of holding the picture.
        "--gpu.vulkan.async_skip_incomplete_frames=false",
        "--gpu.anisotropic_override=-1",
        "--ui.sdl.high_pixel_density=false",
        "--apu.driver=remoteio",
        "--hid.shared_pads=true",
    };
    AppendGraphicsPreferences(settings);
    for (int i = 1; i < argc; ++i) {
      settings.emplace_back(argv[i]);
    }
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    Mvc3App game;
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
