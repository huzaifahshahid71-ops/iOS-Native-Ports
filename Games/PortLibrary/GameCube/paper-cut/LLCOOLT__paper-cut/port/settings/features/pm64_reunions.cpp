// Paper Mario 64 partner reunions (Games and mods tab, the Paper Mario 64 link and partners page):
// port/src/common/inn_chats_pc.c, port/include/port/inn_chats.h.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("pm64_reunions", 1, 0, 1);
  portSettingsAddToggle("Games and mods", "PM64 reunions",
                        "With your Paper Mario 64 partners along, each of them and the partner whose place they take "
                        "have a chat at the next inn Mario sleeps at, once a file.",
                        0, "pm64_reunions", "paper mario 64 pm64 partners reunion inn chat kooper bombette bow goombario");
  return true;
}();

} // namespace
