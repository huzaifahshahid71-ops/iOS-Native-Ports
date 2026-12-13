// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/hpdh2_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class Hpdh2App : public rex::app::TitleApp {
 public:
  Hpdh2App() : TitleApp("hpdh2", kPPCImageConfig) {
    // HPDH2_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("HPDH2_BACKGROUND_SHADERS");
    hpdh2::ConfigureShaders(background ? *background == '1' : hpdh2::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(Hpdh2App)
