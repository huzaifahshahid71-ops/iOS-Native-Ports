// Sticker Star's bosses in Star Haven (port/include/port/ss_bosses.h): their row, its own setting, on by default
// and tagged Experimental (settings_layout.cpp places it in Games and mods > Sticker Star). The game's side:
// port/src/aurora/ss_bosses_aurora.c.
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("ss_bosses", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Sticker Star bosses",
                        "With your Sticker Star linked, its bosses wait in Star Haven, above the clouds, reached from "
                        "Rogueport's plaza, one more after each chapter, from Megasparkle Goomba to Bowser. Talk to one to fight; the first win "
                        "over each gives a badge.",
                        kPlay, "ss_bosses",
                        "sticker star bosses megasparkle goomba tower power pokey gooper blooper petey piranha mizzter "
                        "blizzard kamek bowser jr. bowser star haven refight fight 3ds");
  return true;
}();

} // namespace
