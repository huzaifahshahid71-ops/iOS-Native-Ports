// Badge loadout codes (port/include/port/loadout_codes.h): the setting, and a code's way out: copied to the
// clipboard, and with Codes as pictures on (code_cards.h), shown as a card with a QR code on a page of the Start
// menu. The codec and the rows are the Badges page's loadouts page's (port/src/aurora/loadout_codes_aurora.c,
// badge_loadouts_aurora.c).
#include "port/settings.h"
#include "port/labs.h"
#include "port/loadout_codes.h"
#include "../code_cards.h"

#include <SDL3/SDL.h>

#include <cstdio>
#include <string>

namespace {

const bool sAdded = [] {
  portSettingsDeclare("loadout_codes", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Loadout codes",
                        "On the Badges page's loadouts: share a loadout as a code (or a picture) and load a friend's "
                        "code into one. Badges Mario doesn't have yet are listed.",
                        0, "loadout_codes", "badge loadout code share copy paste qr picture friend build");
  portSettingsSetInside("Loadout codes", "Badge loadouts"); // (in Badge loadouts' panel: Partners and badges holds 8)
  return true;
}();

} // namespace

extern "C" int portLoadoutCodesOn(void) {
  const int* on = portSettingsFind("loadout_codes");
  return on == nullptr || *on != 0;
}

extern "C" int portLoadoutCodeShare(const char* code) {
  SDL_SetClipboardText(code);
  std::printf("[loadout code] copied: %s\n", code);
  std::fflush(stdout);
  if (portLabOn("code_pictures") == 0) {
    return 0;
  }
  codecard::openPage("Badge loadout code", code);
  return 1;
}
