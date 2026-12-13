// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/nfsmw_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class NfsmwApp : public rex::app::TitleApp {
 public:
  NfsmwApp() : TitleApp("nfsmw", kPPCImageConfig) {
    // NFSMW_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("NFSMW_BACKGROUND_SHADERS");
    nfsmw::ConfigureShaders(background ? *background == '1' : nfsmw::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(NfsmwApp)
