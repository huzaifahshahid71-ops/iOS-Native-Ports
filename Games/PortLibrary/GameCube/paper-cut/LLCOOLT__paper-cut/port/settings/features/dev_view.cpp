// The Practice tab's developer view (port/include/port/dev_view.h): the room's collision, triggers, loading
// zones and hitboxes drawn over the field, what to draw, the room's exits and triggers listed, and noclip.
// The game's side is port/src/aurora/dev_view_aurora.c.
#include "port/dev_view.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"
#include <imgui.h>
#include <cstdio>

namespace {

int* sOn;
int* sParts;

void section(int inGame) {
  const char* why = portDevViewRefusal(0);
  if (why != nullptr) {
    ImGui::TextDisabled("%s", portTr(why));
  }
  static const struct {
    int bit;
    const char* label;
    ImU32 swatch;
  } kParts[] = {
      {PORT_DEV_VIEW_COLLISION, "Collision", IM_COL32(96, 224, 255, 255)},
      {PORT_DEV_VIEW_TRIGGERS, "Triggers", IM_COL32(64, 255, 96, 255)},
      {PORT_DEV_VIEW_EXITS, "Loading zones", IM_COL32(255, 64, 255, 255)},
      {PORT_DEV_VIEW_HITBOXES, "Hitboxes", IM_COL32(255, 96, 96, 255)},
  };
  ImGui::BeginDisabled(*sOn == 0);
  for (const auto& p : kParts) {
    bool on = (*sParts & p.bit) != 0;
    // its colour's swatch first, so the lines over the field read
    const ImVec2 at = ImGui::GetCursorScreenPos();
    const float s = ImGui::GetFrameHeight();
    ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(at.x + s * 0.25f, at.y + s * 0.25f),
                                              ImVec2(at.x + s * 0.75f, at.y + s * 0.75f), p.swatch, 2.f);
    ImGui::Dummy(ImVec2(s, s));
    ImGui::SameLine();
    if (ImGui::Checkbox(portTrLabel(p.label), &on)) {
      *sParts = on ? (*sParts | p.bit) : (*sParts & ~p.bit);
      portSettingsSave();
    }
    if (&p != &kParts[3]) {
      portui::sameLineOr(ImGui::GetFrameHeight() * 2.f + ImGui::CalcTextSize(portTr(kParts[&p - kParts + 1].label)).x +
                         ImGui::GetStyle().ItemSpacing.x * 2.f + ImGui::GetStyle().FramePadding.x * 2.f);
    }
  }
  ImGui::EndDisabled();
  portui::hint("Collision: light blue walls and floors, red hurts (spikes, lava, deep water), blue "
               "shallow water, yellow blocks and other objects, grey what Mario walks through. "
               "Hitboxes: Mario white, enemies red, other characters orange.");
  // noclip: a button of its own (no setting: it ends with the run, and is refused online and in a replay)
  const char* noclipWhy = portDevViewRefusal(1);
  ImGui::BeginDisabled(!inGame || noclipWhy != nullptr);
  if (ImGui::Button(portTrLabel(portNoclipOn() ? "Noclip: on##devview" : "Noclip: off##devview")) ||
      (inGame && noclipWhy == nullptr && portui::testPress("devview_noclip"))) {
    portNoclipSet(!portNoclipOn());
  }
  ImGui::EndDisabled();
  portui::hint("Fly through the room: the stick moves Mario, A rises, B sinks, R is faster. Counts "
               "as practice.");
  if (*sOn != 0 && inGame) {
    static char list[4096];
    if (portDevViewList(list, sizeof(list)) > 0 &&
        ImGui::TreeNodeEx(portTrLabel("This room's exits and triggers##devview"), ImGuiTreeNodeFlags_None)) {
      ImGui::TextUnformatted(list);
      ImGui::TreePop();
    }
  }
  // a tester's report file's settings put in place, to see what they see (report_kit.cpp)
  ImGui::Spacing();
  portReportKitLoadSection();
}

const bool kRegistered = [] {
  sOn = portSettingsDeclare("dev_view", 0, 0, 1);
  sParts = portSettingsDeclare("dev_view_parts", 15, 0, 15);
  portSettingsAddToggle("Practice", "Developer view",
                        "The room's collision, triggers, loading zones and hitboxes drawn over the field, through "
                        "the walls. Counts as a rule change; off online.",
                        PORT_SETTING_CHANGES_PLAY | PORT_SETTING_IN_GAME, "dev_view",
                        "developer dev view debug collision hitbox trigger loading zone exit wireframe noclip");
  portSettingsAddSection("Practice", "Developer tools", "What the developer view draws, and noclip: Mario flies "
                                                        "through the room.",
                         PORT_SETTING_IN_GAME, section,
                         "developer dev debug noclip fly explorer collision hitbox trigger loading zone");
  return true;
}();

} // namespace
