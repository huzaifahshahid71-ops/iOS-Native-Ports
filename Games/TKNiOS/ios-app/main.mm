#import "background_shaders.h"
#import <Foundation/Foundation.h>

#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

#include <rex/app/title_app.h>
#include <rex/apu/audio_system.h>
#include <rex/logging/log_category.h>
#include <rex/ui/ui_system.h>

#include "tekken6_init.h"
#include "game_overlay.h"
#include "game_settings.h"
#include "../renderer_options.h"
#include "shader_prebuild.h"

#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_main.h>

namespace {

class Tekken6App final : public rex::app::TitleApp {
 public:
  Tekken6App() : TitleApp("tekken6", kPPCImageConfig) {
    tekken6::ConfigureShaders(background_shaders::Enabled(tekken6::kBackgroundByDefault));
  }
};

// The direct Metal driver when the app bundles it, otherwise Vulkan on MoltenVK. Setting
// TEKKEN6_GPU=vulkan in the environment selects Vulkan either way.
void AppendGraphicsDriver(std::vector<std::string>& settings) {
  NSString* metal = [NSBundle.mainBundle.privateFrameworksPath
      stringByAppendingPathComponent:@"librexgpu-xenos-metal.dylib"];
  const char* choice = std::getenv("TEKKEN6_GPU");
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
      NSLog(@"Tekken 6 could not find the app's Documents directory.");
      return 1;
    }

    const std::string root(path);
    std::vector<std::string> settings{
        "--app.root=" + root,
        "--title.game_root=" + root + "/Tekken 6.iso",
        "--ui.sdl.high_pixel_density=false",
        "--apu.driver=remoteio",
        "--hid.shared_pads=true",
        // System dialogs (the save-data prompt at the first start) answer with their default button;
        // the runtime's own dialog window cannot be worked by touch.
        "--kernel.headless=true",
    };
    AppendGraphicsDriver(settings);
    AppendGraphicsPreferences(settings);
    for (int i = 1; i < argc; ++i) {
      settings.emplace_back(argv[i]);
    }
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    SeedShaderStore();
    Tekken6App game;
    if (game.Init(rex::CLIArgList::Parse(settings))) {
      GameOverlay* overlay = nil;
      UIView* shaderScreen = nil;
      if (const auto window = game.GetUI().GetNativeWindow();
          window && window->type == rex::NativeWindow::Type::kUIKit) {
        UIWindow* uiWindow = (__bridge UIWindow*)window->window;
        overlay = [[GameOverlay alloc] initWithGraphics:game.GetGraphics()];
        overlay.frame = uiWindow.bounds;
        [uiWindow addSubview:overlay];
        // Every shader the store holds is built inside LaunchTitle, before the game runs.
        shaderScreen = BeginShaderPrebuild(uiWindow);
      }
      const bool launched = static_cast<bool>(game.LaunchTitle());
      EndShaderPrebuild(shaderScreen);
      if (launched) {
        auto audioReport = std::chrono::steady_clock::now();
        uint64_t audioUnderruns = 0;
        while (game.RunFrame()) {
          @autoreleasepool {
            [overlay refresh];
          }
          // Every 5 s, log mix periods in which a game audio stream had nothing queued.
          if (const auto now = std::chrono::steady_clock::now();
              now - audioReport >= std::chrono::seconds(5)) {
            const rex::apu::AudioStats stats = game.GetAudio().GetStats();
            if (stats.underruns != audioUnderruns) {
              REXLOG_INFO("Audio: {} empty stream periods in the last 5 s; {} streams, {} frames "
                          "queued, latency {} us",
                          stats.underruns - audioUnderruns, stats.open_streams,
                          stats.queued_frames, stats.latency_us);
              audioUnderruns = stats.underruns;
            }
            audioReport = now;
          }
        }
      }
      [overlay disconnect];
    }
    return game.Shutdown();
  }
}
