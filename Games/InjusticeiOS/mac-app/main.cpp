// Windowed macOS host for the same translated code, for testing without a phone.

#include <rex/app/title_app.h>

#include "generated/default/injustice_init.h"

class InjusticeApp : public rex::app::TitleApp {
 public:
  InjusticeApp() : TitleApp("injustice", kPPCImageConfig) {}
};

REX_TITLE_APP(InjusticeApp)
