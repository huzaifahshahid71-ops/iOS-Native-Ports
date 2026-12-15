// Leave the room from the settings page (General): the Start menu's Online page has Leave, but the Start
// menu can't open everywhere (a shared battle, a scene), and the page always can; the same leave as the
// Online page's (portStateSyncLeave).
#include "port/online_social.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "../settings_ui.h"

#include <cstdio>
#include <imgui.h>

namespace {

void section(int inGame) {
  (void)inGame;
  // (out of the room the moment it's left: the phase said "failed" while the leave's note was up, the code and an
  // active Leave still shown for a quarter of a second, then the rows jumped)
  if (!portStateSyncOn() || portStateSyncPhase() == PORT_SYNC_OFF) {
    portui::hint("Not in a room.");
    return;
  }
  // its description with the button it is about (the row's own note stood alone under "Not in a room.")
  portui::hint("Leave the room you play in online, from anywhere (the Start menu's Online page has it too).");
  const char* code = portStateSyncCode();
  if (code != nullptr && code[0] != '\0') {
    char shown[16];
    portStreamerCode(code, shown, sizeof(shown)); // (0.6.0's streamer mode: dots)
    ImGui::TextUnformatted(portTrf("Room %s", shown));
  }
  if (portui::button(portTrLabel("Leave the room##settings_leave")) || portui::testPress("settings_leave")) {
    std::printf("[online] Leave the room from Settings, General\n");
    std::fflush(stdout);
    portStateSyncLeave();
  }
}

const bool sAdded = [] {
  portSettingsAddSection("General", "Online room", nullptr, PORT_SETTING_IN_GAME, section, "online room leave quit disconnect multiplayer host join");
  return true;
}();

} // namespace
