// Ballot 2's Trouble and Journal helpers: their rows, each its own setting (Several Troubles off by default, as it
// changes play; the notes on) and tagged Experimental
// (settings_layout.cpp places them). Several Troubles and Troubles on the map: port/include/port/troubles_more.h
// (port/src/common/troubles_more_pc.c); the Clue notebook: port/include/port/clue_notebook.h.
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("troubles_more", 0, 0, 1);
  portSettingsAddToggle("Extras", "Several Troubles",
                        "The Trouble Center lets you hold up to three Troubles at once. Off: one at a time, as the "
                        "game; Troubles you already hold stay until they're done.",
                        kPlay, "troubles_more", "trouble center board several three more jobs requests at once");
  portSettingsDeclare("trouble_notes", 1, 0, 1);
  portSettingsAddToggle("Extras", "Troubles on the map",
                        "Each Trouble you hold puts a note on the Journal's map where the one who asked is. The "
                        "board shows in green the Troubles you can get to now.",
                        0, "trouble_notes", "trouble notes map journal where client place reach board green");
  portSettingsDeclare("clue_notebook", 1, 0, 1);
  portSettingsAddToggle("Journal", "Clue notebook",
                        "The Journal's Notes keep each puzzle clue once you've read it: Merlon's omen, the "
                        "train's statements, the Fortress's code and the Riddle Tower's plates.",
                        0, "clue_notebook", "clue notebook puzzle password riddle hint notes journal");
  return true;
}();

} // namespace
