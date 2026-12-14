// Luigi's partners (Blooey, Jerry, Torque, Hayzee, Screamy and Patty) in the main game (port/include/port/superluigi.h): one switch, off by default (a pack of the presets) and tagged Experimental (settings_layout.cpp), and
// inside its panel "from the start" (every friend joins with his host, without the scene), as the Pixls' and the
// Paper Mario 64 partners' one choice. The old Off / Selectable / Luigi & his partners values are aliased at load
// (port/include/port/luigi_setting.h).
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  // (declared with the other Adventure settings: gameplus_pc.c, off by default; the one sub-row here)
  portSettingsAddToggle("Adventure", "Luigi's partners",
                        "Luigi's partners from his stories (Blooey, Jerry, Torque, Hayzee, Screamy and Patty) join you "
                        "in the main game. Find each in Rogueport and talk to him. They have their own Party tab and "
                        "Partner wheel set, and each one does the field job of the partner whose place he takes.",
                        kPlay, "luigi_partners",
                        "luigi partners friends blooey jerry torque hayzee screamy patty super luigi swap rogueport");
  portSettingsDeclare("luigi_met_all", 0, 0, 1);
  portSettingsAddToggle("Adventure", "Luigi's partners from the start",
                        "All of Luigi's partners join with their Thousand-Year Door partners, without talking to "
                        "them first. One who has joined stays.",
                        kPlay, "luigi_met_all", "luigi partners friends from the start all join met");
  portSettingsSetInside("Luigi's partners from the start", "Luigi's partners"); // (inside its panel: 8 rows a page)
  return true;
}();

} // namespace
