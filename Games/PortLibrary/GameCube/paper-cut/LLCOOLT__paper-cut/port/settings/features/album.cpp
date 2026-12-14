// Album (Journal tab, Progress page): port/src/aurora/album_aurora.c, port/include/port/album.h.
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("album", 1, 0, 1);
  portSettingsAddToggle("Journal", "Album",
                        "The Journal's Progress book gets an Album tab: every badge, item and key item, with a "
                        "hint for the ones still out there.",
                        kPlay, "album",
                        "album badge item key item collection hint missing journal progress list");
  return true;
}();

} // namespace
