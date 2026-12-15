// Partners at home (Extras tab, After the story): port/src/aurora/partners_home_aurora.c,
// port/include/port/partners_home.h.
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("partners_home", 0, 0, 1);
  portSettingsAddToggle("Extras", "Partners at home",
                        "After the story, the partners who aren't with you wait in places that suit them. Talk "
                        "to one to swap them in.",
                        kPlay, "partners_home",
                        "partners home after the story swap koops bobbery flurrie talk world post game");
  return true;
}();

} // namespace
