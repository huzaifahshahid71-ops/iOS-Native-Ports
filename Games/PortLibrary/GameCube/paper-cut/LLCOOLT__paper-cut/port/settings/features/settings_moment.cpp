// Settings for this moment (port/include/port/settings_moment.h): its switch. The moments and their rows:
// port/src/aurora/settings_moment_aurora.c; the Start menu's key and page: port/src/aurora/pause_settings_aurora.c.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("settings_moment", 1, 0, 1);
  portSettingsAddToggle("General", "Settings for now",
                        "In the Pianta Parlor, the Glitz Pit, the Pit, before a boss: the Start menu's Settings shows "
                        "a key first with the few settings that fit, to change right there.",
                        0, "settings_moment", "moment now context here boss parlor glitz pit retry quick suggest");
  return true;
}();

} // namespace
