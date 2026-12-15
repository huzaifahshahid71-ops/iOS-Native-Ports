// Extras > Story extras > Excess Express mysteries (port/include/port/express_mysteries.h; ballot 2 #5).
// Off by default; not online or in a replay.
#include "port/express_mysteries.h"
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare(PORT_EXPRESS_MYSTERIES_KEY, 0, 0, 1);
  portSettingsAddToggle("Modes", "Excess Express mysteries",
                        "After chapter 6, repeat rides on the Excess Express bring new mysteries to solve "
                        "across the train's cars. Not online.",
                        PORT_SETTING_CHANGES_PLAY, PORT_EXPRESS_MYSTERIES_KEY,
                        "excess express train mysteries chapter 6 postgame detective clue rsh");
  return true;
}();

} // namespace
