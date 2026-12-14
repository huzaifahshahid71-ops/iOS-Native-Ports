// Quick states (port/include/port/quick_states.h): its switch on Tools > Practice states, and the two bindings
// that save to and load the quick slot used last (none bound by default: Controls > Bindings). The Start menu's keys
// and their page are the game's side, port/src/aurora/quick_states_aurora.c.
#include "port/bindings.h"
#include "port/quick_states.h"
#include "port/settings.h"

namespace {

int* sOn;

// (the setting off: the binding is nobody's, its key or button left to whatever else has it)
int quickSave(int, int repeat) {
  if (sOn == nullptr || *sOn == 0) {
    return 0;
  }
  if (!repeat) {
    portQuickStateNow(portQuickStateLast(), 0);
  }
  return 1;
}

int quickLoad(int, int repeat) {
  if (sOn == nullptr || *sOn == 0) {
    return 0;
  }
  if (!repeat) {
    portQuickStateNow(portQuickStateLast(), 1);
  }
  return 1;
}

const bool sAdded = [] {
  sOn = portSettingsDeclare("quick_states", 0, 0, 1);
  portSettingsAddToggle("Practice", "Quick states",
                        "Save state and Load state on the Start menu's Settings page, with three quick slots for "
                        "this run. A load counts as practice: no achievements or autosave until you load a file.",
                        0, "quick_states",
                        "quick save load state states slot slots start menu pause savestate practice");
  portBindingsSetHandler(PORT_BIND_QUICK_SAVE, quickSave);
  portBindingsSetHandler(PORT_BIND_QUICK_LOAD, quickLoad);
  return true;
}();

} // namespace
