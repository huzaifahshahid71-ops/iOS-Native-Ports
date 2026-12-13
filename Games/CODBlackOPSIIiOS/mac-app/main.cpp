// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/codbo2_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class CodBo2App : public rex::app::TitleApp {
 public:
  CodBo2App() : TitleApp("codbo2", kPPCImageConfig) {
    // CODBO2_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("CODBO2_BACKGROUND_SHADERS");
    codbo2::ConfigureShaders(background ? *background == '1' : codbo2::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(CodBo2App)
