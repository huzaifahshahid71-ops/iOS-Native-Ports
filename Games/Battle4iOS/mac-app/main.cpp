// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/bf4_init.h"
#include "hd_content.h"
#include "renderer_options.h"

class Bf4App : public rex::app::TitleApp {
 public:
  Bf4App() : TitleApp("bf4", kPPCImageConfig) {
    // BF4_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("BF4_BACKGROUND_SHADERS");
    bf4::ConfigureShaders(background ? *background == '1' : bf4::kBackgroundByDefault);
  }

 protected:
  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    bf4::InstallHdContent(title, root.Get());
    return TitleApp::OnTitleLaunch(title);
  }
};

REX_TITLE_APP(Bf4App)
