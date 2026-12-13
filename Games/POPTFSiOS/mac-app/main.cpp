// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/poptfs_init.h"
#include "renderer_options.h"

class PoptfsApp : public rex::app::TitleApp {
 public:
  PoptfsApp() : TitleApp("poptfs", kPPCImageConfig) {
    // POPTFS_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("POPTFS_BACKGROUND_SHADERS");
    poptfs::ConfigureShaders(background ? *background == '1' : poptfs::kBackgroundByDefault);
  }
};

REX_TITLE_APP(PoptfsApp)
