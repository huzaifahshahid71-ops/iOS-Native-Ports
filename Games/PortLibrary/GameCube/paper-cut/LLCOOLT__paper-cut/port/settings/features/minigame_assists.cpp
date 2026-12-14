// Minigame assists (port/include/port/minigame_assist.h; the game's side: port/src/common/minigame_assist_pc.c and
// speed_aurora.c): their rows, each its own choice, off by default and tagged Experimental (settings_layout.cpp
// places them, Accessibility > Ways to play, after Game speed).
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

// Game speed's own choices (slow_speed.cpp): their translations are those
const char* kChoices[] = {"100% (off)", "90%", "80%", "70%", "60%", "50%"};

const bool sAdded = [] {
  portSettingsDeclare("minigame_parlor_speed", 0, 0, 5);
  portSettingsAddChoice("Accessibility", "Pianta Parlor speed",
                        "The Pianta Parlor's four games play slower, their clocks too, for more time to react. Not "
                        "online or in the modes.",
                        kPlay, "minigame_parlor_speed", kChoices, 6,
                        "minigame pianta parlor plane boat tube paper game slower speed assist motor time");
  portSettingsDeclare("minigame_dance_speed", 0, 0, 5);
  portSettingsAddChoice("Accessibility", "Peach's dance speed",
                        "Peach's dance with TEC's hologram plays slower, for more time for each button. Not online.",
                        kPlay, "minigame_dance_speed", kChoices, 6,
                        "minigame peach dance tec hologram buttons slower speed assist motor time");
  portSettingsDeclare("minigame_bowser_speed", 0, 0, 5);
  portSettingsAddChoice("Accessibility", "Bowser's stages speed",
                        "Bowser's side-scrolling stages play slower, for more time to jump. Not online or in the "
                        "modes.",
                        kPlay, "minigame_bowser_speed", kChoices, 6,
                        "minigame bowser stage side scrolling platform slower speed assist motor time");
  return true;
}();

} // namespace
