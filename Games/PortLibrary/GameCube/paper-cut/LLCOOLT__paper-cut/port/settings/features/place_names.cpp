// Place names (Remake tab, Scenes and text; port/include/port/place_names.h, GitHub #84): the area name banner on
// every area entry, as the remake shows it, and the remake's names for the places it renames.
#include "port/place_names.h"
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  (void)portAreaBannerEvery(); // (declared: port/src/common/place_names_pc.c)
  (void)portRemakePlaceNames();
  portSettingsAddToggle("Enhancements", "Place name on every area entry",
                        "The area's name comes up in its banner each time you walk into an area, as in the remake, "
                        "not only the first time.",
                        0, "area_banner_every", "area name banner place location entry every time remake telop");
  // ("remake_place_names" has no row of its own since 0.6.0: it is part of the one Remake look switch,
  // remake_look.cpp, which holds it at its value)
  return true;
}();

} // namespace
