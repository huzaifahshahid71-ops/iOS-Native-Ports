// Language > European text fixes (port/include/port/eu_text.h): a US game shows Nintendo's own English corrections
// from the European release, read from the player's own European disc. On by default; greyed until a European disc
// is in the library; only on the US release (the European one has them, the Japanese one isn't in English).

#include "port/eu_text.h"
#include "port/settings.h"

#include <cstring>

namespace {

int usRelease() { return std::strcmp(PORT_GAME_ID, "G8ME01") == 0 ? 1 : 0; }

const bool sAdded = [] {
  portSettingsDeclare(PORT_EU_TEXT_KEY, 1, 0, 1);
  portSettingsAddToggle("Language", "European text fixes",
                        "Uses the European release's English corrections, read from your own European disc: "
                        "Koopie Koo's post-game line, Tattle numbers, Ice Candy and a few text slips.",
                        0, PORT_EU_TEXT_KEY, "european pal eu english text fixes corrections tattle koopie");
  portSettingsSetShown(PORT_EU_TEXT_KEY, usRelease);
  portSettingsSetInside("European text fixes", "Game text packs"); // (with the game's text, in its panel: 8 rows a page)
  return true;
}();

} // namespace

extern "C" const char* portEuTextWhyLocked(const int* value) {
  if (value != nullptr && value == portSettingsFind(PORT_EU_TEXT_KEY) && !portEuTextLinked()) {
    return "Needs your own European disc: add it in Your games.";
  }
  return nullptr;
}
