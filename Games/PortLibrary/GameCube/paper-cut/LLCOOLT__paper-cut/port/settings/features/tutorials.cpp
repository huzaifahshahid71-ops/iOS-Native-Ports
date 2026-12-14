// Skip the tutorials (port/include/port/tutorials.h; the game's side: port/src/common/tutorials_pc.c and the
// lessons' scripts): its row, off by default and tagged Experimental (settings_layout.cpp places it, Helpers > Skip
// and rewind).
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("skip_tutorials", 0, 0, 1);
  portSettingsAddToggle("Helpers", "Skip the tutorials",
                        "For a second run: Goombella's first-battle lessons and the lessons for new partners, curses, "
                        "boots and hammers are left out. Every ability is still given. Not online.",
                        PORT_SETTING_CHANGES_PLAY, "skip_tutorials",
                        "skip tutorial lesson lecture teach second run partner curse boots hammer goombella");
  return true;
}();

} // namespace
