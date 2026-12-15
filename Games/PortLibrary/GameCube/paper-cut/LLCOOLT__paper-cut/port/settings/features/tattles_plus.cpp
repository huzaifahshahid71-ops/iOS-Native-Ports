// The Tattle Log's Paper Cut page (port/include/port/tattles_plus.h, the Lab "tattles_plus"): every foe Paper Cut
// adds with a Tattle of its own, each its own entry once Goombella has tattled it; a foe of a Lab's feature only
// while that Lab is on.
#include "port/settings.h"
#include "port/tattles_plus.h"
#include "port/tr.h"

#include <imgui.h>
#include <cstdio>

namespace {

void logSection(int) {
  const int n = portTattlesPlusLogCount();
  int shown = 0, tattled = 0;
  for (int i = 0; i < n; i++) {
    if (portTattlesPlusLogShown(i)) {
      shown++;
      tattled += portTattlesPlusLogTattled(i);
    }
  }
  ImGui::TextWrapped("%s", portTr("Paper Cut's own foes, each its own entry once Goombella has tattled it in battle."));
  ImGui::Text(portTr("%d of %d tattled"), tattled, shown);
  for (int i = 0; i < n; i++) {
    if (!portTattlesPlusLogShown(i)) {
      continue;
    }
    ImGui::PushID(i);
    if (!portTattlesPlusLogTattled(i)) {
      ImGui::TextDisabled("%s", "???");
    } else {
      char name[96];
      if (portTattlesPlusLogRaid(i)) {
        char boss[64]; // (copied: the next portTr may reuse its buffer)
        std::snprintf(boss, sizeof(boss), "%s", portTr(portTattlesPlusLogName(i)));
        std::snprintf(name, sizeof(name), portTr("%s (raid)"), boss);
      } else {
        std::snprintf(name, sizeof(name), "%s", portTr(portTattlesPlusLogName(i)));
      }
      if (ImGui::TreeNode(name)) {
        static char tattle[1600];
        ImGui::TextWrapped("%s", portTattlesPlusLogTattle(i, 0, tattle, sizeof(tattle)));
        ImGui::TreePop();
      }
    }
    ImGui::PopID();
  }
}

struct TattlesPlusSettings {
  TattlesPlusSettings() {
    portSettingsAddSection("Enhancements", "Tattle Log: Paper Cut", nullptr, 0, logSection,
                           "tattle log goombella paper cut raid boss rush remix golden talon nighttail");
  }
} sTattlesPlus;

} // namespace
