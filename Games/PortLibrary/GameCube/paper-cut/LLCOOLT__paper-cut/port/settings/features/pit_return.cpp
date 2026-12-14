// Back to your Pit floor (Extras tab, After the story page): port/src/aurora/pit_return_aurora.c,
// port/include/port/pit_return.h.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("pit_return", 0, 0, 1);
  portSettingsAddToggle("Extras", "Back to your Pit floor",
                        "Leave the Pit of 100 Trials by a rest floor's pipe, and your next visit can go straight "
                        "down to that floor.",
                        0, "pit_return", "pit of 100 trials floor rest pipe continue resume keep return");
  return true;
}();

} // namespace
