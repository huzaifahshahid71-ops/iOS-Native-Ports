// Field studies (Extras tab, After the story): Professor Frankly's fights for the Tattle Log,
// port/src/aurora/field_study_aurora.c, port/include/port/field_study.h.
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("field_study", 0, 0, 1);
  portSettingsAddToggle("Extras", "Field studies",
                        "After the story, Professor Frankly sets up fights with the foes your Tattle Log is "
                        "missing. A full log earns his thesis.",
                        kPlay, "field_study",
                        "frankly field study tattle log missing enemies fight thesis badge after the story");
  return true;
}();

} // namespace
