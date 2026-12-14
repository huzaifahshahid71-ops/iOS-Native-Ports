// Exact numbers in descriptions and Badge totals (port/include/port/badge_numbers.h): their rows, each its own
// setting, on by default and tagged Experimental (settings_layout.cpp places them). The game's side:
// port/src/common/badge_numbers_pc.c (msgdrv.c msgSearch, battle_menu_disp.c's help window, win_badge.c's tabs).
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("exact_numbers", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Exact numbers",
                        "Item and badge descriptions gain their numbers: damage, targets, turns, Attack +1 and "
                        "whether it stacks. In menus, shops and battle, with Balanced badges and the remake's rules "
                        "as they are set.",
                        0, "exact_numbers",
                        "exact numbers description item badge damage stats wiki attack defense stacks help");
  portSettingsDeclare("badge_totals", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Badge totals",
                        "The Badges page's help sums what the worn badges add: Attack +2, Max HP +10, and what "
                        "they add in Danger or Peril.",
                        0, "badge_totals", "badge totals sum worn equipped attack defense hp danger peril notepad");
  portSettingsSetInside("Badge totals", "Badge loadouts"); // (in Badge loadouts' panel: Partners and badges holds 8)
  return true;
}();

} // namespace
