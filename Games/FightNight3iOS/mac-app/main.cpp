// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/fightnight3_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class FightNight3App : public rex::app::TitleApp {
 public:
  FightNight3App() : TitleApp("fightnight3", kPPCImageConfig) {
    // FIGHTNIGHT3_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("FIGHTNIGHT3_BACKGROUND_SHADERS");
    fightnight3::ConfigureShaders(background ? *background == '1' : fightnight3::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(FightNight3App)
