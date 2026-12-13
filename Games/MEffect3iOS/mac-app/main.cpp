// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/masseffect3_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class MassEffect3App : public rex::app::TitleApp {
 public:
  MassEffect3App() : TitleApp("masseffect3", kPPCImageConfig) {
    // MASSEFFECT3_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("MASSEFFECT3_BACKGROUND_SHADERS");
    masseffect3::ConfigureShaders(background ? *background == '1' : masseffect3::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(MassEffect3App)
