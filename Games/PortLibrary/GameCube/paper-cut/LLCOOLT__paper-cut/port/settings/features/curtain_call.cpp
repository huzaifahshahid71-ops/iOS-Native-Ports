// The curtain call and Your TTYD Wrapped on the Modes tab and in the Start menu's Settings tab
// (port/include/port/wrapped.h): play the curtain call again (once the file has seen the credits) and show
// this file's Wrapped card. Both start in the field once the menu is closed (the game side waits for it).
#include "port/wrapped.h"
#include "../settings_ui.h"
#include "port/companion_menu.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include <imgui.h>
#include <string>

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kSecondScreen = "Not on the second screen: use the game's Start menu.";
constexpr const char* kAfterMenu = "It starts once the menu is closed.";

void section(int inGame) {
  static std::string sMessage;
  ImGui::TextWrapped("%s", portTr("After the credits, the partners and the bosses step out on the battle stage and "
                                  "take a bow. Then Your TTYD Wrapped: the file's hours, battles, Superguards, "
                                  "favorite partner, most-used badge, coins, Game Overs and toughest boss, on a "
                                  "card you can save as a picture."));
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Load a save file first."));
    return;
  }
  const char* why = nullptr;
  if (ImGui::Button(portTrLabel("Replay the curtain call##curtain"))) {
    sMessage = portCurtainReplay(&why) ? portTr(kAfterMenu) : portTr(why);
  }
  portui::sameLineOrButton(portTrLabel("Show your Wrapped##wrapped"));
  if (ImGui::Button(portTrLabel("Show your Wrapped##wrapped"))) {
    sMessage = portWrappedShow(&why) ? portTr(kAfterMenu) : portTr(why);
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

int rows(PortPauseRow* out, int max) {
  if (max < 2) {
    return 0;
  }
  out[0] = portPauseRow("Replay the curtain call", kAfterMenu, nullptr, 0,
                        portCurtainOpen() ? 0u : static_cast<unsigned>(PORT_PAUSE_ROW_DIM));
  out[1] = portPauseRow("Show your Wrapped", kAfterMenu, nullptr, 1);
  return 2;
}

const char* act(int id, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return kSecondScreen;
  }
  const char* why = nullptr;
  if (id == 0) {
    return portCurtainReplay(&why) ? kAfterMenu : why;
  }
  if (id == 1) {
    return portWrappedShow(&why) ? kAfterMenu : why;
  }
  return nullptr;
}

const PortPauseForm kForm = {kTab, "Curtain call and Wrapped", rows, act};

struct Register {
  Register() {
    portSettingsAddSection(kTab, "Curtain call and Wrapped", nullptr, 0, section,
                           "curtain call bow credits wrapped stats card summary partners bosses picture");
    portPauseAddForm(&kForm);
  }
} sRegister;

} // namespace
