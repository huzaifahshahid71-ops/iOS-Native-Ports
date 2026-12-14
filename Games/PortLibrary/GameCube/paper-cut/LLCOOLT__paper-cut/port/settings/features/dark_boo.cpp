// The Atomic Dark Boo (port/include/port/dark_boo.h): its switch, off by default, and the trip to it, the second way
// in (its first is the hall of Creepy Steeple itself). settings_layout.cpp places both in Extras > After the story;
// the game's side is port/src/common/dark_boo_pc.c.
#include "port/dark_boo.h"
#include "../settings_ui.h"
#include "port/companion_menu.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include <imgui.h>
#include <string>

namespace {

constexpr const char* kTab = "Modes";
constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;
constexpr const char* kGone = "To Creepy Steeple's hall once the menu is closed.";

std::string sMessage;

void tripSection(int inGame) {
  ImGui::TextWrapped("%s", portTr("After the story, once the Atomic Boo is beaten, the Atomic Dark Boo waits in Creepy "
                                  "Steeple's hall. This takes Mario straight there."));
  if (!inGame) {
    return;
  }
  ImGui::TextDisabled("%s", portTr(portDarkBooBeaten() ? "The Atomic Dark Boo has been beaten on this file."
                                                       : "The Atomic Dark Boo hasn't been beaten on this file yet."));
  if (ImGui::Button(portTrLabel("Go to Creepy Steeple's hall##darkbootrip"))) {
    const char* why = nullptr;
    const int ok = portDarkBooTripGo(&why);
    sMessage = ok ? portTr(kGone) : why != nullptr ? portTr(why) : "";
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

int tripRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Dark Boo trip: to Creepy Steeple",
                        "After the story, straight to the hall where the Atomic Dark Boo waits.", nullptr, 0,
                        portDarkBooTripReady() ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM);
  return 1;
}

const char* tripAct(int id, int dir) {
  if (dir != 0 || id != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  const char* why = nullptr;
  return portDarkBooTripGo(&why) ? kGone : why;
}

const PortPauseForm kTripForm = {kTab, "Dark Boo trip", tripRows, tripAct};

struct Register {
  Register() {
    portSettingsDeclare("pg_dark_boo", 0, 0, 1);
    portSettingsAddToggle(kTab, "Atomic Dark Boo",
                          "After the story, a stronger Atomic Boo made of Dark Boos waits in Creepy Steeple's hall "
                          "once the first is beaten. The first win gives a badge.",
                          kPlay, "pg_dark_boo", "atomic dark boo creepy steeple boss refight post game lucky day");
    portSettingsAddSection(kTab, "Dark Boo trip", nullptr, 0, tripSection,
                           "atomic dark boo trip creepy steeple hall go there post game");
    portPauseAddForm(&kTripForm);
  }
} sRegister;

} // namespace
