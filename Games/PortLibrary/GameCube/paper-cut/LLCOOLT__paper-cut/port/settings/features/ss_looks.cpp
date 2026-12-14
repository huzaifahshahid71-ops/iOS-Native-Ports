// Sticker Star looks (port/include/port/ss_looks.h): its row, its own setting, off by default and tagged Experimental
// (settings_layout.cpp places it in Games and mods > Sticker Star). The game's side: port/src/common/ss_looks_pc.c.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("ss_looks", 0, 0, 1);
  portSettingsAddToggle("Enhancements", "Sticker Star looks",
                        "With your Paper Mario: Sticker Star linked, foes it has a cousin for are drawn with its models and "
                        "moves. Only how they look; a foe or a move it has no match for stays as the Thousand-Year Door "
                        "draws it.",
                        0, "ss_looks",
                        "sticker star looks foes enemies models goomba koopa boo bob-omb hammer bro magikoopa fuzzy "
                        "swooper piranha plant chain chomp lakitu spiny style look");
  return true;
}();

} // namespace
