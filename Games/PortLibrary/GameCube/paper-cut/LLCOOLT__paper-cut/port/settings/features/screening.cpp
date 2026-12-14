// The screening room on the Modes tab and in the Start menu's Settings tab (port/include/port/screening.h): what it
// is, how much of the programme this device has watched, and a visit (the room opens once the menu is closed).
#include "port/screening.h"
#include "../settings_ui.h"
#include "port/companion_menu.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include <imgui.h>
#include <cstdio>
#include <string>

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kAfterMenu = "The room opens once the menu is closed.";
constexpr const char* kWatched = "Scenes watched here: %d of %d.";

void section(int inGame) {
  static std::string sMessage;
  ImGui::TextWrapped("%s", portTr("A room off the trophy room under Rogueport: any scene you've already seen, played "
                                  "again on a paper stage, with a card for each chapter. Your own story is put back "
                                  "afterwards. Talk to the projectionist there; a Toad in the trophy room shows you "
                                  "in, and so does the Journal's map (Special places). Hold {Z} to leave a scene "
                                  "early."));
  ImGui::TextDisabled("%s", portTrf(kWatched, portScreeningWatchedCount(), portScreeningCount()));
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Load a save file to visit it."));
    return;
  }
  if (portScreeningRoomHere()) {
    ImGui::TextDisabled("%s", portTr("Mario is in the screening room."));
  } else if (ImGui::Button(portTrLabel("Visit the screening room##screening"))) {
    const char* why = nullptr;
    sMessage = portScreeningRoomVisit(&why) ? portTr(kAfterMenu) : portTr(why);
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

int rows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Visit the screening room", kAfterMenu, nullptr, 0,
                        portScreeningRoomHere() ? PORT_PAUSE_ROW_DIM : PORT_PAUSE_ROW_CONFIRM);
  return 1;
}

const char* act(int id, int dir) {
  if (dir != 0 || id != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  const char* why = nullptr;
  return portScreeningRoomVisit(&why) ? kAfterMenu : why;
}

const PortPauseForm kForm = {kTab, "Screening room", rows, act};

struct Register {
  Register() {
    portSettingsAddSection(kTab, "Screening room", "Watch any scene you've seen again, then back to your own story.",
                           0, section, "screening room cinema scenes cutscenes rewatch replay story chapters theatre");
    portPauseAddForm(&kForm);
  }
} sRegister;

} // namespace
