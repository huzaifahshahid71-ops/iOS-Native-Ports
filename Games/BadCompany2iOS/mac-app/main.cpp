// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/bfbc2_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class Bfbc2App : public rex::app::TitleApp {
 public:
  Bfbc2App() : TitleApp("bfbc2", kPPCImageConfig) {
    // BFBC2_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("BFBC2_BACKGROUND_SHADERS");
    bfbc2::ConfigureShaders(background ? *background == '1' : bfbc2::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(Bfbc2App)
