// "Previously on..." (port/include/port/story_recap.h, a Lab: "recap"): how many days a save must sit
// unplayed before its recap opens as it is loaded. The recap itself is port/src/aurora/story_recap_aurora.c.
#include "port/settings.h"

#include <cstdio>
#include <cstdlib>

namespace {

// Story recap, one choice (settings merge 8): Off, or after 1, 3, 7, 14 or 30 days away. recap_on is its on/off
// (the "Previously on..." switch went: recap in kAppear), recap_days the days (any 1..30 an older file has reads as
// the nearest step until a step is picked)
const char* const kRecap[] = {"Off", "After 1 day", "After 3 days", "After 7 days", "After 14 days", "After 30 days"};
const int kDays[] = {0, 1, 3, 7, 14, 30};

const bool sAdded = [] {
  portSettingsDeclare("recap_days", 3, 1, 30);
  portSettingsDeclare("recap_on", 0, 0, 1);
  portSettingsAddChoiceOf("Interface", "Story recap",
                          "A short recap of the story so far opens as you load a save that sat unplayed this long.",
                          0, "story_recap",
                          [] {
                            const int* on = portSettingsFind("recap_on");
                            const int* days = portSettingsFind("recap_days");
                            if (on == nullptr || *on == 0) {
                              return 0;
                            }
                            const int d = days != nullptr ? *days : 3;
                            int best = 1;
                            for (int i = 1; i < 6; i++) {
                              if (std::abs(kDays[i] - d) < std::abs(kDays[best] - d)) {
                                best = i;
                              }
                            }
                            return best;
                          },
                          [](int v) {
                            if (int* on = portSettingsFind("recap_on")) {
                              *on = v > 0 ? 1 : 0;
                            }
                            if (int* days = portSettingsFind("recap_days"); days != nullptr && v > 0) {
                              *days = kDays[v];
                            }
                          },
                          kRecap, 6, "recap previously story so far break away journal days");
  return true;
}();

} // namespace

// A settings.txt from before the recap's switch went (mark recap_060) whose switch, lab_recap, was on keeps the
// recap on, once (port/include/port/story_recap.h)
extern "C" void portStoryRecapCarryOver(void) {
  if (!portSettingsUpgradeOnce("recap_060", portSettingsFileFound())) {
    return;
  }
  if (portSettingsRunOverride("recap_on") != nullptr || portSettingsExtraWasSet("recap_on")) {
    return;
  }
  int was = 0;
  if (portSettingsExtraRaw("lab_recap", &was) && was != 0) {
    portSettingsExtraSet("recap_on", "1");
  }
  std::printf("[recap] from the settings before its switch went: %s\n", was != 0 ? "on" : "off");
  std::fflush(stdout);
}
