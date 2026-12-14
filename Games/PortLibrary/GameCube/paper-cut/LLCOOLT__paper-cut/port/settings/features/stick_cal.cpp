// Stick calibration (a Lab, "stick_cal": port/include/port/stick_cal.h; the numbers and the pad's
// correction are port/src/common/stick_cal_pc.c, the guided page port/src/aurora/pause_stickcal_aurora.c).
//  - Which controller is in which port (its SDL GUID and name), for the correction: asked by the pad's
//    read twice a second; none while the Lab is off, so nothing is corrected.
//  - Controls, "Stick calibration" on the settings page: each player's controller with its state, the
//    GameCube controller preset, the inner dead zone and outer range, and Reset.
//  - The Start menu's Controls page (its Labs page while it is a Lab): "Calibrate sticks...", which opens the
//    guided page in the game's windows (that page has the same preset, numbers and Reset).
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/stick_cal.h"
#include "port/tr.h"
#include "../button_glyphs.h"

#include <SDL3/SDL.h>
#include <dolphin/pad.h>
#include <imgui.h>

#include <cstdio>
#include <cstring>
#include <string>

extern "C" {
extern const PortPausePage gPortPauseStickCal; // pause_stickcal_aurora.c
}

namespace {

// the controller in a port: its GUID as text and its name in the game's encoding
int resolve(int port, char* guid, char* name) {
  if (!portLabOn("stick_cal") || port < 0 || port >= PAD_CHANMAX) {
    return 0;
  }
  const s32 index = PADGetIndexForPort(static_cast<u32>(port));
  SDL_Gamepad* pad = index >= 0 ? PADGetSDLGamepadForIndex(static_cast<u32>(index)) : nullptr;
  SDL_Joystick* joy = pad != nullptr ? SDL_GetGamepadJoystick(pad) : nullptr;
  if (joy == nullptr) {
    return 0;
  }
  SDL_GUIDToString(SDL_GetJoystickGUID(joy), guid, 33);
  std::snprintf(name, 64, "%s", controllerNameGame(static_cast<unsigned>(index)).c_str());
  return std::strlen(guid) == 32;
}

const char* stateName(const PortStickCal* c) {
  if (c == nullptr || !c->on) {
    return "Off";
  }
  return c->source == PORT_STICKCAL_MEASURED ? "Measured" : c->source == PORT_STICKCAL_GAMECUBE ? "GameCube" : "By hand";
}

// the record of a port's controller as the page changes it
PortStickCal recordOf(const char* guid) {
  PortStickCal c{};
  std::snprintf(c.guid, sizeof(c.guid), "%s", guid);
  if (const PortStickCal* have = portStickCalFind(guid)) {
    c = *have;
  } else {
    portStickCalClear(&c);
  }
  return c;
}

// a number's bar while it is dragged: kept (and saved) once it is let go
PortStickCal sEdited;
bool sEditing;

void section(int inGame) {
  static const char* const kPlayers[] = {"Player 1", "Player 2", "Player 3", "Player 4"};
  int shown = 0;
  for (int port = 0; port < PAD_CHANMAX; port++) {
    char guid[33] = "", name[64] = "";
    if (!resolve(port, guid, name)) {
      continue;
    }
    shown++;
    ImGui::PushID(port);
    const PortStickCal* have = portStickCalFind(guid);
    const s32 index = PADGetIndexForPort(static_cast<u32>(port));
    ImGui::AlignTextToFramePadding();
    ImGui::Text("%s: %s (%s)", portTr(kPlayers[port]), controllerName(static_cast<unsigned>(index)).c_str(),
                portTr(stateName(have)));
    ImGui::Indent();
    if (ImGui::Button(portTrLabel("GameCube controller preset##gc"))) {
      PortStickCal c = recordOf(guid);
      portStickCalPreset(&c);
      portStickCalPut(&c);
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(have == nullptr);
    if (ImGui::Button(portTrLabel("Reset##reset"))) {
      portStickCalRemove(guid);
      have = nullptr;
    }
    ImGui::EndDisabled();
    PortStickCal c = recordOf(guid);
    auto slider = [&](const char* label, int* v, int lo, int hi) {
      int p = *v;
      ImGui::SetNextItemWidth(ImGui::GetFontSize() * 10.f);
      if (ImGui::SliderInt(portTrLabel(label), &p, lo, hi, "%d%%")) {
        *v = p;
        c.on = 1;
        if (c.source == PORT_STICKCAL_NONE) {
          c.source = PORT_STICKCAL_MANUAL;
        }
        sEdited = c;
        sEditing = true;
      }
      if (ImGui::IsItemDeactivatedAfterEdit() && sEditing) {
        portStickCalPut(&sEdited); // (kept once the bar is let go)
        sEditing = false;
      }
    };
    if (sEditing && std::strcmp(sEdited.guid, guid) == 0) {
      c = sEdited; // (the bar being dragged shows its own number)
    }
    slider("Inner dead zone##inner", &c.inner, 0, 40);
    ImGui::SameLine();
    slider("Outer range##outer", &c.outer, 50, 100);
    ImGui::Unindent();
    ImGui::PopID();
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  if (shown == 0) {
    ImGui::TextWrapped("%s", portTr("No controller is connected."));
  }
  // (where the Start menu has the row: Controls)
  ImGui::TextWrapped(
      "%s", portTr(inGame ? "To measure a controller's sticks step by step, open the Start menu: Settings, "
                            "Controls, Calibrate sticks..."
                          : "To measure a controller's sticks step by step, start the game and open the "
                            "Start menu: Settings, Controls, Calibrate sticks..."));
  ImGui::PopStyleColor();
}

// --- the Start menu's row ---

int formRows(PortPauseRow* out, int max) {
  if (max <= 0) {
    return 0;
  }
  out[0] = portPauseRow("Calibrate sticks...",
                        "Measure a controller's sticks so a full push is a full push in every direction: for worn "
                        "sticks, and GameCube controllers that can't make Mario run every way.",
                        nullptr, 1);
  return 1;
}

const char* formAct(int id, int dir) {
  if (id != 1 || dir != 0) {
    return nullptr;
  }
  portPauseOpenPage(&gPortPauseStickCal, 0);
  return nullptr;
}

const PortPauseForm kForm = {"Controls", "Stick calibration", formRows, formAct, PORT_PAUSE_FORM_OWN};

const bool sAdded = [] {
  portStickCalSetResolver(resolve);
  portSettingsAddSection("Controls", "Stick calibration",
                         "For a stick that doesn't reach full speed in every direction (a worn stick, a GameCube "
                         "controller through an adapter) or that rests off centre: each controller's sticks measured "
                         "and stretched to the game's full range.",
                         0, section,
                         "stick calibration calibrate analog range gate octagon gamecube adapter run walk dead zone "
                         "deadzone drift worn centre center outer inner");
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace
