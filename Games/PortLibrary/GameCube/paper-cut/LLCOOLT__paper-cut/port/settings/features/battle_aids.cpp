// Battle aids and Who's speaking (port/include/port/battle_aids.h, port/include/port/who_speaks.h): their rows, each
// its own setting, off by default and tagged Experimental (settings_layout.cpp places them). The game's side:
// port/src/common/battle_aids_pc.c and port/src/common/who_speaks_pc.c.
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("damage_preview", 0, 0, 1);
  portSettingsAddToggle("Accessibility", "Damage preview",
                        "While you pick a target, the damage one hit of the move would do shows beside it, once its "
                        "HP shows. \"Up to\" when a missed action command or a dodge could make it less.",
                        0, "damage_preview", "damage preview target defense attack number how much hit tattle");
  portSettingsDeclare("battle_retry", 0, 0, 1);
  portSettingsAddToggle("Helpers", "Retry this battle",
                        "Tactics gets Retry: the battle starts over from its first turn, items, coins and HP as they "
                        "were. Not on a hardcore file, in a mode or online.",
                        kPlay, "battle_retry", "retry battle restart again fight boss tactics start over");
  portSettingsDeclare("calm_camera", 0, 0, 1);
  portSettingsAddToggle("Accessibility", "Calmer camera",
                        "The battle camera's swoops and zooms go half as far and glide gently, and room changes fade "
                        "instead of turning a page. For motion sickness.",
                        0, "calm_camera", "camera motion sickness zoom swoop calm gentle battle page turn");
  portSettingsDeclare("who_speaks", 0, 0, 2);
  static const char* const kWho[] = {"Off", "Names", "Names and colours"};
  portSettingsAddChoice("Accessibility", "Who's speaking",
                        "A name tag on each speech balloon says who's talking: Mario, the partner, a battle's "
                        "speaker, the story's people by name or kind. Colours: one for each.",
                        0, "who_speaks", kWho, 3, "speaker name tag who talking deaf hard of hearing colour subtitle");
  portSettingsDeclare("audience_requests", 0, 0, 1);
  portSettingsAddToggle("Adventure", "Audience requests",
                        "Now and then the crowd calls out a wish, like a Superguard or a win with no items. Grant it "
                        "for new fans, and Star Power for the harder ones.",
                        kPlay, "audience_requests", "audience crowd request wish fans star power goal challenge");
  // Status odds, Badges in battle (See them), Danger lines (port/include/port/battle_aids.h): on by default; Easier First
  // Strikes off (it changes play)
  portSettingsDeclare("status_odds", 1, 0, 1);
  portSettingsAddToggle("Accessibility", "Status odds",
                        "While you pick a target whose HP shows, a move that can make it sleep, dizzy, stop and the "
                        "like shows its chance there: sure, likely, unlikely or immune.",
                        0, "status_odds", "status chance odds sleep dizzy stop immune likely percent tattle");
  // Tactics extras (port/include/port/battle_aids.h): one switch over Tactics' added entries, on by default
  portSettingsDeclare("tactics_extras", 1, 0, 1);
  portSettingsAddToggle("Helpers", "Tactics extras",
                        "Tactics lists Paper Cut's entries: Badges, Battle log and The crowd. Off: only the game's "
                        "own entries.",
                        0, "tactics_extras", "tactics menu extras badges battle log crowd clutter entries hide");
  portSettingsDeclare("battle_badges", 1, 0, 2); // (See them by default: changing badges mid-battle is a rule change)
  static const char* const kBadges[] = {"Off", "See them", "Change them"};
  portSettingsAddChoice("Accessibility", "Badges in battle",
                        "Tactics gets Badges: the badges you're wearing and what each does. Change them: on Mario's "
                        "turn, put badges on or take them off; a change uses his turn.",
                        0, "battle_badges", kBadges, 3, "badges battle tactics wear equip change worn bp mid-battle");
  portSettingsDeclare("easy_first_strike", 0, 0, 1);
  portSettingsAddToggle("Adventure", "Easier First Strikes",
                        "Your hammer and stomps reach enemies in the field a little farther, so fast and flying ones "
                        "are easier to hit first. Enemies' own reach stays the same.",
                        kPlay, "easy_first_strike", "first strike hammer stomp field reach hit enemy easier remake");
  portSettingsDeclare("danger_lines", 1, 0, 1);
  portSettingsAddToggle("Accessibility", "Danger lines",
                        "With a badge on that works in Danger or Peril, like Power Rush or Last Stand, a bar under "
                        "the HP shows where Danger (5 HP) and Peril (1 HP) begin.",
                        0, "danger_lines", "danger peril hp bar power rush last stand close call mega rush line");
  return true;
}();

} // namespace
