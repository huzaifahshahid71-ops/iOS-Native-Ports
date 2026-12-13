// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/wwe2k17_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class Wwe2k17App : public rex::app::TitleApp {
 public:
  Wwe2k17App() : TitleApp("wwe2k17", kPPCImageConfig) {
    // WWE2K17_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("WWE2K17_BACKGROUND_SHADERS");
    wwe2k17::ConfigureShaders(background ? *background == '1' : wwe2k17::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(Wwe2k17App)
