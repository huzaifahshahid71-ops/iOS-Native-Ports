// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/sleepingdogs_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class SleepingDogsApp : public rex::app::TitleApp {
 public:
  SleepingDogsApp() : TitleApp("sleepingdogs", kPPCImageConfig) {
    // SLEEPINGDOGS_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("SLEEPINGDOGS_BACKGROUND_SHADERS");
    sleepingdogs::ConfigureShaders(background ? *background == '1' : sleepingdogs::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(SleepingDogsApp)
