// Find games on your network (port/include/port/lan_find.h, port/src/common/lan_find_pc.c): the setting
// online_lan_show, each player's own, off by default. The rooms found are listed on the Online page's join page
// (port/src/aurora/pause_online_aurora.c), where the same choice is a row too.
#include "port/lan_find.h"
#include "port/settings.h"

namespace {

#ifndef __EMSCRIPTEN__ // (the browser build has no UDP: no such choice there)
struct LanSettings {
  LanSettings() {
    portSettingsAddToggle("Multiplayer", "Show my room on this network",
                          "Lists the rooms you host on other Paper Cut games on your home "
                          "network, to join without a code. Only your network hears it, never the "
                          "internet.",
                          0, "online_lan_show", "lan local network wifi find rooms list nearby join without code");
  }
} sLan;
#endif

} // namespace
