// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/prototype2_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class Prototype2App : public rex::app::TitleApp {
 public:
  Prototype2App() : TitleApp("prototype2", kPPCImageConfig) {
    // PROTOTYPE2_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("PROTOTYPE2_BACKGROUND_SHADERS");
    prototype2::ConfigureShaders(background ? *background == '1' : prototype2::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(Prototype2App)
