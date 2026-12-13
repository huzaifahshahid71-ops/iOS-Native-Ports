// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/fh2_init.h"
#include "renderer_options.h"

class HorizonApp : public rex::app::TitleApp {
 public:
  HorizonApp() : TitleApp("fh2", kPPCImageConfig) {
    // FH2_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("FH2_BACKGROUND_SHADERS");
    fh2::ConfigureShaders(background ? *background == '1' : fh2::kBackgroundByDefault);
  }
};

REX_TITLE_APP(HorizonApp)
