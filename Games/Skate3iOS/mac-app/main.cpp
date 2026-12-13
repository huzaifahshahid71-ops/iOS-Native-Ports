// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/skate3_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class Skate3App : public rex::app::TitleApp {
 public:
  Skate3App() : TitleApp("skate3", kPPCImageConfig) {
    // SKATE3_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("SKATE3_BACKGROUND_SHADERS");
    skate3::ConfigureShaders(background ? *background == '1' : skate3::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(Skate3App)
