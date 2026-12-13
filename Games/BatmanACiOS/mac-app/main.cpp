// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/batmanac_init.h"
#include "dlc_content.h"
#include "renderer_options.h"

void StartInputScript();  // input_script.cpp

class BatmanacApp : public rex::app::TitleApp {
 public:
  BatmanacApp() : TitleApp("batmanac", kPPCImageConfig) {
    // BATMANAC_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("BATMANAC_BACKGROUND_SHADERS");
    batmanac::ConfigureShaders(background ? *background == '1' : batmanac::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    batmanac::InstallDlcPackages(title, root.Get());
    StartInputScript();
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(BatmanacApp)
