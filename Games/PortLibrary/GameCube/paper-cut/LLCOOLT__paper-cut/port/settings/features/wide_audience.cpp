// A wider audience's row (port/include/port/wide_audience.h; the game's side: port/src/common/wide_audience_pc.c,
// drawn by src/battle/battle_audience.c): Graphics > Paper and 3D, on by default, tagged Experimental.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("wide_audience", 1, 0, 1);
  portSettingsAddToggle("Graphics", "Wide audience",
                        "On a battle picture wider than 16:9 (Bars where a scene ends off), the audience's rows go on "
                        "beside the theatre, with more of the same fans. Only how it looks: Star Power and the "
                        "crowd's count are unchanged.",
                        0, "wide_audience",
                        "audience crowd fans seats widescreen wings stands battle wide 16:9 ultrawide theatre");
  return true;
}();

} // namespace
