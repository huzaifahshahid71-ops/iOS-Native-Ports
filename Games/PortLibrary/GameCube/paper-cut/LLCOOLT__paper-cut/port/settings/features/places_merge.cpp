// Settings merge 9 (places to visit): More Special places and After-the-story touches, each one switch over the
// rows it replaces (Hide Toadsworth stays its own). Each key stays as saved: the switch reads on when
// any of them is on, and sets them all. The keys are read by their own files (special_places_pc.c, postgame_extra.cpp,
// express_dusk.cpp); the Special places ones and the Moon cannon's are declared here too, with the defaults
// special_places_pc.c gives them (the places on, as they act only with fast travel; the Moon cannon off, as its
// After-the-story siblings), so the rows read and set them before the game first asks.
#include "port/settings.h"

#include <cstddef> // (size_t: no other header brings it on Linux)

namespace {

const char* const kOnOff[] = {"Off", "On"};

const char* const kSpecial[] = {"special_bowser", "special_more", "special_peach", "mario_bunk"};
const char* const kAfter[] = {"moon_cannon", "pg_rawk_hawk", "pg_express_dusk"};

template <size_t N> int anyOn(const char* const (&keys)[N]) {
  for (const char* k : keys) {
    const int* v = portSettingsFind(k);
    if (v != nullptr && *v != 0) {
      return 1;
    }
  }
  return 0;
}
template <size_t N> void setAll(const char* const (&keys)[N], int value) {
  for (const char* k : keys) {
    if (int* v = portSettingsFind(k)) {
      *v = value;
    }
  }
}

const bool sAdded = [] {
  // (special_places_pc.c: labOn, portEvtBunkOn, portEvtMoonCannonOn)
  portSettingsDeclare("special_bowser", 1, 0, 1);
  portSettingsDeclare("special_more", 1, 0, 1);
  portSettingsDeclare("special_peach", 1, 0, 1);
  portSettingsDeclare("mario_bunk", 1, 0, 1);
  portSettingsDeclare("moon_cannon", 0, 0, 1);
  portSettingsAddChoiceOf("Enhancements", "More Special places",
                          "With fast travel on, the Journal's map's Special places also lists Bowser's places, Peach's "
                          "rooms in the X-Naut Fortress and more (the stations, the ship, the scenes), each once the "
                          "story has shown it; at Mario's house, A at the bunk bed rests on the top bunk, as at an "
                          "inn. A visit changes nothing: the file comes back as it was.",
                          PORT_SETTING_CHANGES_PLAY, "special_places_more", [] { return anyOn(kSpecial); },
                          [](int v) { setAll(kSpecial, v); }, kOnOff, 2,
                          "special places bowser peach fortress more places riverside station ship train scenes "
                          "mario house bed bunk rest");
  portSettingsAddChoiceOf("Modes", "After-the-story touches",
                          "Small changes to the world after the story: Fahr Outpost's cannon flies to the Moon "
                          "again, Rawk Hawk trains in the Glitz Pit's locker room after chapter 3, and after chapter "
                          "6 a ride on the Excess Express starts at dusk. The story stays as it was.",
                          PORT_SETTING_CHANGES_PLAY, "after_story_touches", [] { return anyOn(kAfter); },
                          [](int v) { setAll(kAfter, v); }, kOnOff, 2,
                          "post game after ending moon cannon fahr rawk hawk locker room glitz excess express dusk "
                          "train");
  return true;
}();

} // namespace
