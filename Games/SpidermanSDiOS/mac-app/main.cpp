// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/spidermansd_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class SpidermansdApp : public rex::app::TitleApp {
 public:
  SpidermansdApp() : TitleApp("spidermansd", kPPCImageConfig) {
    // SPIDERMANSD_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("SPIDERMANSD_BACKGROUND_SHADERS");
    spidermansd::ConfigureShaders(background ? *background == '1' : spidermansd::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(SpidermansdApp)
