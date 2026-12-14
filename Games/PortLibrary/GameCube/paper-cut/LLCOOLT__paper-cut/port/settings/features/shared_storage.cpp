// Shared storage's setting (port/include/port/shared_storage.h): one item storage for every save file of this
// release, off by default. The game side is port/src/common/shared_storage_pc.c.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("shared_storage", 0, 0, 1);
  portSettingsAddToggle("Enhancements", "Shared storage",
                        "Gives every save file one item storage: what one file stores, another "
                        "can take out. Changes saves; not online or in replays.",
                        PORT_SETTING_CHANGES_PLAY | PORT_SETTING_CHANGES_SAVES, "shared_storage",
                        "shared storage item box all files every file save chest stored");
  return true;
}();

} // namespace
