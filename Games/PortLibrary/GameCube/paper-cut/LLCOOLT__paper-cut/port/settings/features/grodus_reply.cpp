// Language > Grodus's reply (port/include/port/grodus_reply.h): the original game's English choice before the Grodus
// fight gets the other option's reply; on (the default), each choice gets its own. With European text fixes, in Game
// text packs' panel. Not on the Japanese release (its text and replies agree). Console-accurate mode puts it back off
// (console_accurate.cpp's kForced: the two replies take different times).

#include "port/grodus_reply.h"
#include "port/settings.h"

#include <cstring>

namespace {

int notJapanese() { return std::strcmp(PORT_GAME_ID, "G8MJ01") != 0 ? 1 : 0; }

const bool sAdded = [] {
  portSettingsDeclare(PORT_GRODUS_REPLY_KEY, 1, 0, 1);
  portSettingsAddToggle("Language", "Grodus's reply",
                        "Before the Grodus fight, Attack! and Don't attack. each get their own reply. The original "
                        "English game gives each one the other's.",
                        0, PORT_GRODUS_REPLY_KEY, "grodus reply attack choice swapped fix chapter 8 original bug");
  portSettingsSetShown(PORT_GRODUS_REPLY_KEY, notJapanese);
  portSettingsSetInside("Grodus's reply", "Game text packs"); // (beside European text fixes)
  return true;
}();

} // namespace
