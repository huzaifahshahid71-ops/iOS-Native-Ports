// Kersti beside Mario (Games and mods > Sticker Star, shown while your own Sticker Star is linked): her switch, and
// a button that asks her (the mouse's and a touch screen's way on this page, as Ask your partner's); Ask Kersti's
// own binding's handler (Controls > Bindings).
// port/src/common/ss_kersti_pc.c, port/include/port/ss_kersti.h.
#include "port/bindings.h"
#include "port/settings.h"
#include "port/ss_kersti.h"
#include "port/sticker_star.h"
#include "port/tr.h"
#include <imgui.h>

extern "C" void portSettingsToggle(void);     // settings_ui.cpp: the page opened or closed
extern "C" int portSettingsPageIsOpen(void); // settings_ui.cpp

namespace {

int shown() { return portSsOn(); }

// under her row: ask her now (the page shut, she asks what about over the field)
void askBelow(int inGame) {
  const bool out = portSsKerstiOut() != 0;
  ImGui::BeginDisabled(!inGame || !out);
  if (ImGui::Button(portTrLabel("Ask Kersti##ss_kersti_ask"))) {
    if (portSsKerstiAsk(PORT_KERSTI_BY_PAGE) && portSettingsPageIsOpen()) {
      portSettingsToggle();
    }
  }
  ImGui::EndDisabled();
}

// Ask Kersti's own key or button (Controls > Bindings; none by default: the game's Y asks her, ss_kersti_pc.c): she
// asks what about when she's out, else the press is left to others
int askKey(int down, int repeat) {
  if (!down || repeat) {
    return 0;
  }
  return portSsKerstiAsk(PORT_KERSTI_BY_ACTION);
}

const bool sAdded = [] {
  portSsKerstiDeclare();
  portBindingsSetHandler(PORT_BIND_ASK_KERSTI, askKey);
  portSettingsAddToggle("Enhancements", "Kersti",
                        "Kersti from your own linked Sticker Star floats beside Mario. Ask her about the room, the "
                        "people and the foes here with {KERSTI}, or click or tap her.",
                        0, "ss_kersti", "kersti sticker star 3ds companion tattle hint ask room foes people");
  portSettingsSetShown("ss_kersti", shown);
  portSettingsSetBelow("ss_kersti", askBelow);
  return true;
}();

} // namespace
