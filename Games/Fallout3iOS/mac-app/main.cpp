// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/fallout3_init.h"
#include "renderer_options.h"

class Fallout3App : public rex::app::TitleApp {
 public:
  Fallout3App() : TitleApp("fallout3", kPPCImageConfig) {
    // FALLOUT3_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("FALLOUT3_BACKGROUND_SHADERS");
    fallout3::ConfigureShaders(background ? *background == '1' : fallout3::kBackgroundByDefault);
  }
};

REX_TITLE_APP(Fallout3App)
