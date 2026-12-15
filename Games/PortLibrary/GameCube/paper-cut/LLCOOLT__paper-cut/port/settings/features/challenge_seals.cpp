// Challenge seals (Adventure tab, Challenges page: inside Rule sets): port/src/aurora/seals_aurora.c, port/include/port/seals.h.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("challenge_seals", 1, 0, 1);
  portSettingsAddToggle("Adventure", "Challenge seals",
                        "A chapter, a boss or the story finished with a challenge rule on from the start stamps a seal "
                        "on the file and a plaque.",
                        0, "challenge_seals", "challenge seal record plaque achievement one-hit hardcore no items");
  // (in Rule sets' panel, the rules the seals are earned with: Adventure > Challenges held 9, at most 8 a page)
  portSettingsSetInside("Challenge seals", "Rule sets");
  return true;
}();

} // namespace
