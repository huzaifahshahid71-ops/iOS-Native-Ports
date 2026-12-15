// The Tattle heads-up (Helpers tab, Saving and collecting): port/src/aurora/heads_up_aurora.c,
// port/include/port/heads_up.h.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("missable_headsup", 1, 0, 1);
  portSettingsAddToggle("Helpers", "Tattle heads-up",
                        "A card says so when a fight's foe may never be met again and isn't in the Tattle Log "
                        "yet. It never names the foe.",
                        0, "missable_headsup",
                        "tattle log missable miss warning heads up boss one time 100% completion");
  return true;
}();

} // namespace
