// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/apf2k8_init.h"
#include "renderer_options.h"

class Apf2k8App : public rex::app::TitleApp {
 public:
  Apf2k8App() : TitleApp("apf2k8", kPPCImageConfig) {
    // APF2K8_BACKGROUND_SHADERS=1 or 0 stands for the switch in the iOS app's settings.
    const char* background = std::getenv("APF2K8_BACKGROUND_SHADERS");
    apf2k8::ConfigureShaders(background ? *background == '1' : apf2k8::kBackgroundByDefault);
  }
};

REX_TITLE_APP(Apf2k8App)
