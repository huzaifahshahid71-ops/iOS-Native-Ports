// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/bf3_init.h"
#include "hd_content.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class Bf3App : public rex::app::TitleApp {
 public:
  Bf3App() : TitleApp("bf3", kPPCImageConfig) {
    // BF3_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("BF3_BACKGROUND_SHADERS");
    bf3::ConfigureShaders(background ? *background == '1' : bf3::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    bf3::InstallHdContent(title, root.Get());
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(Bf3App)
