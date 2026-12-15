// Try changes (port/include/port/try_changes.h): its switch, on by default (its card and its timing are
// port/src/aurora/try_changes_aurora.c's).
#include "port/try_changes.h"
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("try_changes", 1, 0, 1);
  portSettingsAddToggle("Display", "Try changes",
                        "After you change how the game looks or sounds, a few seconds of play, then Keep or Undo.",
                        0, "try_changes", "try preview test keep undo revert change look sound before");
  return true;
}();

} // namespace
