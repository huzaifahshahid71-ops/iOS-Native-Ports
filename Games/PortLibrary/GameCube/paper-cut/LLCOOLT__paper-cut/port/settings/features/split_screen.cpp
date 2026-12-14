// Multiplayer > Split screen (port/include/port/split_screen.h; the game's side in
// port/src/common/coop_camera_pc.c, the picture's in port/src/aurora/split_aurora.c; docs/PLAYERS.md):
// co-op on one screen splits in two while the players are too far apart for one picture. Off by default;
// off online. It changes play a little (players 2 to 4 aren't held at the picture's edge), so it is a rule:
// console-accurate mode keeps it off, and replays carry it with their settings.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("split_screen", 0, 0, 1);
  portSettingsAddToggle("Multiplayer", "Split screen",
                        "Splits the screen in two when co-op players on one screen walk far "
                        "apart, and joins it again as they meet. Off online.",
                        PORT_SETTING_CHANGES_PLAY, "split_screen",
                        "split screen splitscreen two views co-op coop multiplayer camera players apart couch");
  return true;
}();

} // namespace
