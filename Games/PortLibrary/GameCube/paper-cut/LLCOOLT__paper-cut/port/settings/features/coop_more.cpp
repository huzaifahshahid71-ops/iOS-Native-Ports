// Players 3 and 4 with full play: their two switches, both on by default (the game's side: the battle units in
// port/src/common/coop_extras_pc.c, the field moves in port/src/common/coop_abilities_pc.c; their first-time notices:
// port/include/port/tips.h). Online both are the host's session rules, so every game plays the same.
//
// - Four fighters ("four_fighters", Multiplayer > Brothers and teams): in a battle players 3 and 4 fight beside
//   Mario's side with a partner each, on their own turn. In Brothers mode player 2 is Luigi and player 3 plays
//   Mario's partner, so only player 4 fights as their own: four allies at most.
// - Moves for all ("coop_moves", Multiplayer > Brothers and teams): players 3 and 4's X runs their partner's own
//   move in the field; the ones that carry Mario (Yoshi, Vivian and the riders) trade places with the partner.
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("four_fighters", 1, 0, 1);
  portSettingsAddToggle("Multiplayer", "Four fighters",
                        "Players 3 and 4 fight beside you with their own partners, each on their own turn. In "
                        "Brothers mode player 3 plays Mario's partner. Enemies get tougher to match. Online, the "
                        "host's setting.",
                        kPlay, "four_fighters",
                        "four fighters players 3 4 third fourth extra units partners battle turn co-op coop "
                        "enemies tougher p3 p4");
  portSettingsDeclare("coop_moves", 1, 0, 1);
  portSettingsAddToggle("Multiplayer", "Moves for all",
                        "Players 3 and 4's {X} uses their partner's own move; Yoshi, Vivian and riders trade places "
                        "with the partner. Online, the host's setting.",
                        kPlay, "coop_moves",
                        "moves for all field abilities ability players 3 4 x partner companion yoshi vivian baton "
                        "trade places co-op coop p3 p4");
  return true;
}();

} // namespace
