// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/crysis2_init.h"
#include "renderer_options.h"

class Crysis2App : public rex::app::TitleApp {
 public:
  Crysis2App() : TitleApp("crysis2", kPPCImageConfig) {
    // CRYSIS2_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("CRYSIS2_BACKGROUND_SHADERS");
    crysis2::ConfigureShaders(background ? *background == '1' : crysis2::kBackgroundByDefault);
  }
};

REX_TITLE_APP(Crysis2App)
