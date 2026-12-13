// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/mortalkombat_init.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class MortalkombatApp : public rex::app::TitleApp {
 public:
  MortalkombatApp() : TitleApp("mortalkombat", kPPCImageConfig) {
    // MORTALKOMBAT_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("MORTALKOMBAT_BACKGROUND_SHADERS");
    mortalkombat::ConfigureShaders(background ? *background == '1' : mortalkombat::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(MortalkombatApp)
