// Battle notes (port/include/port/battle_notes.h): Stylish cue, Audience notes and Fight preview's rows, each its
// own setting, tagged Experimental (settings_layout.cpp places them; Battle log's row is battle_log.cpp's). The
// game's side: port/src/common/stylish_cue_pc.c, crowd_notes_pc.c, fight_preview_pc.c.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("stylish_cue", 1, 0, 1);
  portSettingsAddToggle("Accessibility", "Stylish cue",
                        "In any battle, a star grows over Mario or the partner and blinks while a press of {A} would "
                        "make the move Stylish, for more Star Power from the crowd.",
                        0, "stylish_cue", "stylish timing star cue hint audience press when window action command");
  portSettingsDeclare("audience_notes", 1, 0, 1);
  portSettingsAddToggle("Accessibility", "Audience notes",
                        "Point at someone in the crowd, or pick The crowd in Tactics, to read what that kind does: "
                        "who throws items, who heckles, who sings the fans to sleep.",
                        0, "audience_notes", "audience crowd fans tattle what does throw boo shy guy bob-omb tactics");
  portSettingsDeclare("fight_preview", 1, 0, 1);
  portSettingsAddToggle("Accessibility", "Fight preview",
                        "Near a foe whose kind is in the Tattle Log, a small card over it names the group its fight "
                        "brings.",
                        0, "fight_preview", "fight preview enemy group encounter tattle field what foes how many");
  return true;
}();

} // namespace
