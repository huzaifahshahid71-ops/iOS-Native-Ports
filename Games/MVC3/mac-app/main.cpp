// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/mvc3_init.h"

class Mvc3App : public rex::app::TitleApp {
 public:
  Mvc3App() : TitleApp("mvc3", kPPCImageConfig) {}
};

REX_TITLE_APP(Mvc3App)
