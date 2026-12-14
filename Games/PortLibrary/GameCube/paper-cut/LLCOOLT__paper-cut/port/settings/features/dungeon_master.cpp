// Dungeon master (a party game: the Multiplayer page's Party; port/include/port/dungeon_master.h,
// docs/DUNGEON_MASTER.md): another player plays the enemies' side in the story's
// battles, picking each enemy's move and target from its own and holding its
// wind-up. The player who does: 2, 3 or 4 (online, the guest is player 2).
#include "port/settings.h"

namespace {

const char* kChoices[] = {"Off", "Player 2", "Player 3", "Player 4"};

const bool sAdded = [] {
  portSettingsDeclare("dungeon_master", 0, 0, 3);
  // Its one place: Modes > Party games, on the full page and the Start menu's Modes hub alike (before, a hidden
  // row under Multiplayer > Co-op and a Start-menu-only link on the hub: listed twice in the layout, missing from
  // the full page's Modes tab). The Multiplayer page's Party is the other way in: its Dungeon master pick sets
  // this key for its boss rush and puts it back after (together_aurora.c); online's settings exchange still
  // carries it. (The help is the hub link's words, so its translations stay.)
  portSettingsAddChoice("Modes", "Dungeon master",
                        "Another player plays the enemies in the story's battles: on each enemy's turn they pick one "
                        "of its own moves and its target, and can hold its wind-up before the strike. Mario's side "
                        "plays as ever. Needs that player's controller; online, the guest is player 2.",
                        PORT_SETTING_CHANGES_PLAY, "dungeon_master", kChoices, 4,
                        "dungeon master dm enemies enemy side player 2 versus control the enemies multiplayer party");
  return true;
}();

} // namespace
