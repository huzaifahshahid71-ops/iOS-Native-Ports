// Try a badge before you buy (Enhancements tab; port/include/port/badge_try.h, port/src/common/badge_try_pc.c):
// "Try it first" at the Lovely Howz of Badges and Dazzle's: one practice fight with the badge on, nothing kept.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("badge_try", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Try badges first",
                        "At the Howz of Badges and Dazzle's, Try it first: one practice fight with the badge on, "
                        "against a dummy. Nothing of it is kept. Not online.",
                        PORT_SETTING_CHANGES_PLAY, "badge_try",
                        "try badge before buy shop howz dazzle star piece practice fight dummy test preview");
  return true;
}();

} // namespace
