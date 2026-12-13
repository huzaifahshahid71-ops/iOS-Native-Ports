// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>
#include <rex/kernel/title_runtime.h>

#include "generated/default/l4d2_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class L4d2App : public rex::app::TitleApp {
 public:
  L4d2App() : TitleApp("l4d2", kPPCImageConfig) {
    // L4D2_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("L4D2_BACKGROUND_SHADERS");
    l4d2::ConfigureShaders(background ? *background == '1' : l4d2::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(L4d2App)
