// Side jobs in the world (port/include/port/side_jobs.h): their rows, each its own setting (the ones that pay or add
// people off by default, portSideJobDefault; the readings, the chapter boards and Prince Mush on) and
// tagged Experimental (settings_layout.cpp places them). The game's side: port/src/aurora/parlor_league_aurora.c,
// merluvlee_readings_aurora.c, zess_orders_aurora.c, photo_jobs_aurora.c and side_jobs_aurora.c; the chapter
// boards: port/src/aurora/board_run_aurora.c, boards.cpp and the Playbill (chapters_aurora.c).
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("parlor_league", 0, 0, 1);
  portSettingsAddToggle("Extras", "Parlor league",
                        "Medals for each Pianta Parlor game and a weekly target, read at the Parlor's ranking board. "
                        "Every medal: a plaque for the trophy room.",
                        kPlay, "parlor_league", "pianta parlor league medals weekly target tokens trophy minigame");
  portSettingsDeclare("zess_orders", 0, 0, 1);
  portSettingsAddToggle("Extras", "Zess T.'s orders",
                        "Zess T. posts a dish of the day. Bring it to her that day for coins, a rare ingredient and "
                        "a chef rank.",
                        kPlay, "zess_orders", "zess cooking order dish of the day recipe chef rank ingredient");
  portSettingsDeclare("photo_jobs", 0, 0, 1);
  portSettingsAddToggle("Extras", "Photo assignments",
                        "A reporter in Rogueport's plaza hands out photo jobs. Take the picture and he pays for it.",
                        kPlay, "photo_jobs", "photo mode reporter assignment job picture camera newspaper byline");
  portSettingsDeclare("rando_readings", 1, 0, 1);
  portSettingsAddToggle("Adventure", "Merluvlee's readings",
                        "In randomizer and Archipelago files, Merluvlee tells where a partner, hammer, boots or "
                        "curse landed, for 10 coins.",
                        kPlay, "rando_readings", "merluvlee fortune hint randomizer archipelago where item partner");
  portSettingsDeclare("chapter_boards", 1, 0, 1);
  portSettingsAddToggle("Modes", "Chapter boards",
                        "Leaderboards for each chapter played on the Stage kit, and the Playbill's row to race the "
                        "board's best ghost.",
                        0, "chapter_boards", "chapter select leaderboard ghost race speedrun board stage kit");
  // Chapter replay's clock and split pop-ups over play (play_modes.cpp; the Playbill's Replay clock row is the same
  // setting): shown unless turned off; it keeps counting, so records and the results are the same
  portSettingsDeclare("chapter_clock", 1, 0, 1);
  portSettingsAddToggle("Modes", "Replay clock",
                        "Show the clock and split times over a chapter replay. Off: it keeps counting for records.",
                        0, "chapter_clock", "chapter replay timer clock splits hide authentic playbill chapter select");
  // ballot 2's adventure extras (port/include/port/b2_adventure.h; wanted_posters_aurora.c, treasure_maps_aurora.c,
  // prince_mush_aurora.c)
  portSettingsDeclare("wanted_posters", 0, 0, 1);
  portSettingsAddToggle("Extras", "Wanted posters",
                        "After each chapter, a Toad by Rogueport's wanted posters puts up a tough enemy to hunt in a "
                        "finished chapter's room. Beat it for a bounty.",
                        kPlay, "wanted_posters", "wanted poster bounty hunt toad enemy rogueport reward");
  portSettingsDeclare("treasure_maps", 0, 0, 1);
  portSettingsAddToggle("Extras", "Treasure maps",
                        "Each week the Rogueport shop's keeper shows a map with an X. Dig there with the hammer or a "
                        "Spin Jump for a prize.",
                        kPlay, "treasure_maps", "treasure map weekly dig x shop hammer spin jump prize");
  portSettingsDeclare("prince_mush", 1, 0, 1);
  portSettingsAddToggle("Extras", "Prince Mush",
                        "After Jolene's trouble, her brother Prince Mush challenges Mario to an Exhibition Match in the "
                        "Glitz Pit. Superguard to break his stance.",
                        kPlay, "prince_mush", "prince mush glitz pit exhibition match superguard jolene remake superboss");
  return true;
}();

} // namespace
