// Guard notes' row (port/include/port/guard_notes.h; the game's side: port/src/common/guard_notes_pc.c, shown by
// src/window/win_log.c beside a Tattle card): Accessibility > Action commands, on by default, tagged Experimental.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("guard_notes", 1, 0, 1);
  portSettingsAddToggle("Accessibility", "Guard notes",
                        "A Tattle card in the Journal lists that foe's moves you've seen: their damage, whether "
                        "they can be Superguarded, what they leave you with, and how your guards went.",
                        0, "guard_notes",
                        "guard superguard tattle log journal moves attacks study notes damage status block counter");
  return true;
}();

} // namespace
