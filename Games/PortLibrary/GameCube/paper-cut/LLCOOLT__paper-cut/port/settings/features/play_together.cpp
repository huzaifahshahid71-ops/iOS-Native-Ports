// Playing together, more ways (port/include/port/play_together.h): their rows, each its own setting and tagged
// Experimental (settings_layout.cpp places them). The game's side: port/src/common/buddy_pc.c (Buddy mode),
// port/src/common/relay_pc.c (Relay playthrough), port/src/common/crowd_seats_pc.c and watch_crowd.cpp (Watchers in
// the crowd), save_transfer.cpp (Send where you stopped).
#include "port/play_together.h"
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  static const char* const kBuddy[] = {"Off", "Player 2", "Players 2 to 4"};
  portSettingsDeclare("buddy_mode", 0, 0, 2);
  portSettingsAddChoice("Multiplayer", "Buddy mode",
                        "In co-op, these players are helpers: in battle their character takes no damage, guards by "
                        "itself and can't run away, so a young player can't end a fight by mistake. Online, the "
                        "host's setting.",
                        kPlay, "buddy_mode", kBuddy, 3,
                        "buddy helper child kid young easy assist co-op coop no damage guard run away family");
  // (declared as crowd_seats_pc.c does, the same default)
  portSettingsDeclare("watch_crowd", 1, 0, 1);
  portSettingsAddToggle("Multiplayer", "Watchers in the crowd",
                        "People watching your online battles share a seat in the crowd: they cheer, and twice a battle "
                        "toss a Mushroom to your side or a rock at an enemy. Online, player 1's setting.",
                        kPlay, "watch_crowd", "watch watcher spectator audience crowd cheer throw mushroom rock online");
  portSettingsDeclare("relay_play", 0, 0, 1);
  portSettingsAddToggle("Saves", "Relay playthrough",
                        "Friends play one save a chapter each, handing it on with Saves > Move to another device > Send saves to "
                        "another device. The save keeps who "
                        "played which chapter, their time and best fight: the Journal's Notes, Relay record. Your "
                        "name is your online name.",
                        0, "relay_play", "relay turns friends hand on chapter each journal who played time best fight");
  portSettingsDeclare("send_resume", 1, 0, 1);
  portSettingsAddToggle("Saves", "Send where you stopped",
                        "Send saves also sends where you stopped (quick resume), so the other device continues at "
                        "that spot. It asks before replacing where that device would continue.",
                        0, "send_resume", "quick resume continue where you left off another device phone transfer");
  return true;
}();

} // namespace
