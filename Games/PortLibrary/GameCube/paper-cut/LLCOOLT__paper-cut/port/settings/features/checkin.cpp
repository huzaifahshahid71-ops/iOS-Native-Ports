// The first hour's check-in (port/src/aurora/checkin_aurora.c): its switch, on by default.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("checkin", 1, 0, 1);
  portSettingsAddToggle("Accessibility", "Check-in",
                        "After your first hour, one question: too hard, too slow or just right. Each answer turns on "
                        "a fitting help, with Undo.",
                        0, "checkin", "check in first hour how is it going too hard too slow help easier faster");
  return true;
}();

} // namespace
