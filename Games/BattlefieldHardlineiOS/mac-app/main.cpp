// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/bfh_init.h"
#include "hd_content.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class BfhApp : public rex::app::TitleApp {
 public:
  BfhApp() : TitleApp("bfh", kPPCImageConfig) {
    // BFH_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("BFH_BACKGROUND_SHADERS");
    bfh::ConfigureShaders(background ? *background == '1' : bfh::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    bfh::InstallHdContent(title, root.Get());
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(BfhApp)
