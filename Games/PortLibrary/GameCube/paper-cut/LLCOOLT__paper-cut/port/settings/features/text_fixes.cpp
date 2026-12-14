// Language > Text fixes (port/include/port/text_fixes.h): the original game's English text slips the remake corrected
// (Tattle numbers, the Dark Lakitu's "pipes", Freddy's name, two e-mails, Koopie Koo's post-game line); on by default.
// With European text fixes, in Game text packs' panel. Not on the Japanese release (its text has none of them).
// Console-accurate mode puts it back off (console_accurate.cpp's kForced).

#include "port/settings.h"
#include "port/text_fixes.h"

#include <cstring>

namespace {

int notJapanese() { return std::strcmp(PORT_GAME_ID, "G8MJ01") != 0 ? 1 : 0; }

const bool sAdded = [] {
  portSettingsDeclare(PORT_TEXT_FIXES_KEY, 1, 0, 1);
  portSettingsAddToggle("Language", "Text fixes",
                        "Fixes slips in the original English text, as the remake does: Tattle numbers, the Dark "
                        "Lakitu's eggs, Freddy's name, two e-mails and Koopie Koo's post-game line.",
                        0, PORT_TEXT_FIXES_KEY,
                        "text fixes english tattle typo mistake rawk hawk spike top lakitu spiny koopa freddy "
                        "e-mail koopie original bug");
  portSettingsSetShown(PORT_TEXT_FIXES_KEY, notJapanese);
  portSettingsSetInside("Text fixes", "Game text packs"); // (beside European text fixes)
  return true;
}();

} // namespace
