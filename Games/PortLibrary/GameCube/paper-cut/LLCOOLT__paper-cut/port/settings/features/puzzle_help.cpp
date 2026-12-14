// Idea ballot 2's helps for stuck and younger players (Accessibility > Ways to play): Puzzle help, on by default
// (port/include/port/puzzle_help.h), and Where a partner can help, off by default (port/include/port/partner_spots.h).
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("puzzle_help", 1, 0, 1);
  portSettingsDeclare("partner_spots", 0, 0, 1);
  portSettingsAddToggle("Accessibility", "Puzzle help",
                        "After a few tries at a room's puzzle, your partner offers a hint, then a bigger one, and "
                        "last to solve it for you. The Partner hint key asks at once. Not online.",
                        PORT_SETTING_CHANGES_PLAY, "puzzle_help",
                        "puzzle help hint stuck solve riddle switches floor partner kids young");
  portSettingsAddToggle("Accessibility", "Partner spots",
                        "A faint partner face floats over spots where a partner you have can help: a Koops switch, a "
                        "Yoshi gap, a Flurrie wall, a Bobbery crack.",
                        0, "partner_spots",
                        "partner spots where help ability koops yoshi flurrie bobbery vivian icon hint kids returning");
  return true;
}();

} // namespace
