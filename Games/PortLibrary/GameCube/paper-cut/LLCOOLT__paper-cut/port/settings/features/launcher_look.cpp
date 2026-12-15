// The launcher's sounds (port/settings/launcher_look.cpp): on the General tab, beside the pop-up launcher. (Its look
// is the game's on every size, no longer a choice: launcherLookGameWanted.)
#include "port/settings.h"

namespace {

const bool kRegistered = [] {
  portSettingsDeclare("launcher_sounds", 1, 0, 1);
  portSettingsAddToggle("General", "Launcher sounds",
                        "Soft paper sounds in the launcher as the glove moves, a choice is made and a page turns.", 0,
                        "launcher_sounds", "launcher sound click page turn");
  return true;
}();

} // namespace
