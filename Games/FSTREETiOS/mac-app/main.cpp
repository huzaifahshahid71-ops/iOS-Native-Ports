// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/fifastreet_init.h"
#include "renderer_options.h"

class FifastreetApp : public rex::app::TitleApp {
 public:
  FifastreetApp() : TitleApp("fifastreet", kPPCImageConfig) {
    // FIFASTREET_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("FIFASTREET_BACKGROUND_SHADERS");
    fifastreet::ConfigureShaders(background ? *background == '1' : fifastreet::kBackgroundByDefault);
  }
};

REX_TITLE_APP(FifastreetApp)
