// Sticker Star's Things as battle items (port/include/port/ss_things.h): their row, its own setting, on by default
// and tagged Experimental (settings_layout.cpp places it in Games and mods > Sticker Star). The game's side:
// port/src/common/ss_things_pc.c (the items, their attacks), port/src/aurora/ss_things_aurora.c (the collector).
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("ss_things", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Sticker Star Things",
                        "With your Sticker Star linked, a Toad in Star Haven sells its Things, one of each: rare battle "
                        "items, each one big attack played by the Thing itself. More come with each chapter.",
                        kPlay, "ss_things",
                        "sticker star things thing fan scissors bowling ball baseball bat trumpet lightbulb sponge "
                        "lighter battery shaved ice pocket watch star haven toad shop item attack");
  return true;
}();

} // namespace
