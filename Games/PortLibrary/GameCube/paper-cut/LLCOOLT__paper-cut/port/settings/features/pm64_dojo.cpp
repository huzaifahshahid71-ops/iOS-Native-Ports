// The dojo from Paper Mario 64 in Star Haven (Games and mods tab, the Paper Mario 64 bosses and world group):
// port/src/aurora/pm64_dojo_aurora.c, port/src/aurora/pm64_bosses/dojo.c.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("pm64_dojo", 1, 0, 1);
  portSettingsAddToggle("Games and mods", "PM64 dojo",
                        "With your Paper Mario 64 ROM linked, The Master's dojo opens in Star Haven: beat Chan, Lee and "
                        "The Master's three rounds for his ranks and Diploma.",
                        0, "pm64_dojo", "paper mario 64 pm64 dojo the master chan lee diploma star haven fight");
  return true;
}();

} // namespace
