// The badge builder (port/include/port/badge_builder.h): its setting on the Enhancements tab (a rule change:
// Console-accurate locks it), and its row in the Start menu's Settings tab, which opens its page in the
// game's windows (port/src/aurora/badge_builder_aurora.c). The Badges page's X page has a row for it too.
#include "port/badge_builder.h"
#include "port/pause_forms.h"
#include "port/settings.h"

namespace {

int formRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = PortPauseRow{"Open Fuse badges", "Combine two badges into one that does both, or split one back.",
                        {}, {}, nullptr, 0, portBadgeComboSettingOn() ? 0u : (unsigned)PORT_PAUSE_ROW_DIM};
  return 1;
}

const char* formAct(int id, int dir) {
  (void)id;
  if (dir != 0) {
    return nullptr;
  }
  if (!portBadgeComboSettingOn()) {
    return "Turn on Fuse badges first.";
  }
  portPauseOpenPage(&gPortBadgeBuilder, 0);
  return nullptr;
}

// (under its setting's row, Items and badges' Badge builder: hidden with it while the Lab is off or in the simple
// view, where Enhancements otherwise showed only this row and no way to turn the builder on)
const PortPauseForm kForm = {"Enhancements", "Fuse badges", formRows, formAct, 0};

const bool sAdded = [] {
  portSettingsDeclare("badge_builder", 0, 0, 1);
  portSettingsAddToggle("Enhancements", "Fuse badges",
                        "Combine two of Mario's badges into one that does both, for coins or Star "
                        "Pieces, and split it back any time (its page: the button over the Badges page's list). "
                        "Turned off, every combined badge is split back; not online.",
                        PORT_SETTING_CHANGES_PLAY | PORT_SETTING_CHANGES_SAVES, "badge_builder",
                        "badge builder combine merge fuse two badges one split bp star pieces");
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace
