// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/tekken6_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class Tekken6App : public rex::app::TitleApp {
 public:
  Tekken6App() : TitleApp("tekken6", kPPCImageConfig) {
    // TEKKEN6_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("TEKKEN6_BACKGROUND_SHADERS");
    tekken6::ConfigureShaders(background ? *background == '1' : tekken6::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(Tekken6App)
