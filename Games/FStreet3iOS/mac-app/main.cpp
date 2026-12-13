// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/fstreet3_init.h"
#include "renderer_options.h"

class Fstreet3App : public rex::app::TitleApp {
 public:
  Fstreet3App() : TitleApp("fstreet3", kPPCImageConfig) {
    // FSTREET3_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("FSTREET3_BACKGROUND_SHADERS");
    fstreet3::ConfigureShaders(background ? *background == '1' : fstreet3::kBackgroundByDefault);
  }
};

REX_TITLE_APP(Fstreet3App)
