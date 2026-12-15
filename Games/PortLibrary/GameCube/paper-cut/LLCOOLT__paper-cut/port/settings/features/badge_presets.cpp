// Badge presets (Enhancements > Items and badges > Badges, first row): one choice
// for how many new badges the game has, over the badge settings that change play. Original: the game's badges
// only; New badges: the badge folder's set, combining (its Lab on) and Rowf's Paper Mario badges (a ROM linked);
// New and balanced: the same with Balanced badges on. Any other mix shows as Custom. The badge maker's designs are
// the player's own work: no preset touches them. A Start menu row (A, left or right: the next one) and the full
// page's section (a button each).
//
// Tests: the row logs "[badges] preset <name>: N settings" when it applies one.
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/pm64.h"
#include "port/settings.h"
#include "port/tr.h"

extern "C" {
#include "port/toggles.h"
}

#include <imgui.h>

#include <cstdio>
#include <initializer_list>

namespace {

constexpr const char* kTab = "Enhancements";
constexpr const char* kLabel = "Badge presets";
constexpr const char kNote[] =
    "One choice for the badges. Original: the game's own only. New badges: the badge folder's set in Rogueport's "
    "plaza, combining badges and, with your Paper Mario ROM, Rowf's. New and balanced: the same, with Balanced "
    "badges. Each one is also below; your badge maker designs are never changed.";
constexpr const char kLocked[] = "Console-accurate mode is on: these stay as on the console until it is off.";

enum { kOriginal, kNew, kBalanced, kCount };
const char* const kNames[kCount] = {"Original", "New badges", "New and balanced"};

struct Key {
  const char* key;
  const char* lab; // the key counts only while this Lab is on (nullptr: always)
  bool rom;        // the key counts only with a Paper Mario ROM linked
  int value[kCount];
};
const Key kKeys[] = {
    {"pc_badges", nullptr, false, {0, 1, 1}},
    {"badge_builder", "badge_builder", false, {0, 1, 1}},
    {"pm64_badges", nullptr, true, {0, 1, 1}},
    {"balanced_badges", nullptr, false, {0, 0, 1}},
};

// the key matters now (its Lab on, its ROM linked)
bool counts(const Key& k) {
  return (k.lab == nullptr || portLabOn(k.lab) != 0) && (!k.rom || portPm64Linked() != PM64_NONE);
}

bool sCustom; // Custom picked on the page: the parts shown, whatever they match (until a preset is picked)

// the preset the settings match now, or -1 (Custom)
int current() {
  for (int p = 0; p < kCount; p++) {
    bool all = true;
    for (const Key& k : kKeys) {
      const int* at = portSettingsFind(k.key);
      if (counts(k) && at != nullptr && *at != k.value[p]) {
        all = false;
      }
    }
    if (all) {
      return p;
    }
  }
  return -1;
}

// every key at the preset's value (Original turns them all off, those not counted now too: a Lab switched on
// later, or a ROM linked later, then finds them off as the player chose)
void apply(int p) {
  sCustom = false;
  int n = 0;
  for (const Key& k : kKeys) {
    int* at = portSettingsFind(k.key);
    if (at != nullptr && (counts(k) || k.value[p] == 0)) {
      *at = k.value[p];
      n++;
    }
  }
  portSettingsApply();
  portSettingsSave();
  std::printf("[badges] preset %s: %d settings\n", kNames[p], n);
  std::fflush(stdout);
}

// --- the full page's section: a button each, the one in place marked

void section(int) {
  const int now = current();
  ImGui::BeginDisabled(portConsoleAccurate() != 0);
  for (int p = 0; p < kCount; p++) {
    if (p > 0) {
      ImGui::SameLine();
    }
    char label[96];
    std::snprintf(label, sizeof(label), "%s%s##badge_preset_%d", p == now ? "> " : "", portTr(kNames[p]), p);
    if (ImGui::Button(label)) {
      apply(p);
    }
  }
  {
    // Custom: each part shown in this panel (settings merge 12), as they are
    ImGui::SameLine();
    char label[96];
    std::snprintf(label, sizeof(label), "%s%s##badge_preset_custom", now < 0 || sCustom ? "> " : "",
                  portTr("Custom"));
    if (ImGui::Button(label)) {
      sCustom = true;
    }
  }
  ImGui::EndDisabled();
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::Text("%s: %s", portTr("Now"), portTr(now >= 0 ? kNames[now] : "Custom"));
  ImGui::TextWrapped("%s", portTr(portConsoleAccurate() != 0 ? kLocked : kNote));
  ImGui::PopStyleColor();
}

// --- the Start menu's row: the preset in place (or Custom); A or right the next one, left the one before

int rows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  const int now = current();
  out[0] = portPauseRow(kLabel, kNote, now >= 0 ? kNames[now] : "Custom", 0,
                        portConsoleAccurate() != 0 ? (unsigned)PORT_PAUSE_ROW_DIM : 0u);
  return 1;
}

const char* act(int, int dir) {
  if (portConsoleAccurate() != 0) {
    return kLocked;
  }
  const int now = current();
  // (from Custom: right or A goes to Original's next, New badges; left to Original)
  const int from = now >= 0 ? now : kOriginal;
  const int step = dir < 0 ? -1 : 1;
  apply(now < 0 && dir < 0 ? kOriginal : (from + step + kCount) % kCount);
  return nullptr;
}

const PortPauseForm kForm = {kTab, kLabel, rows, act};

// a part's row: on the full page only under Custom (the settings matching no preset, or Custom picked); the Start
// menu's own rows stay
int partShown() { return current() < 0 || sCustom ? 1 : 0; }

const bool sAdded = [] {
  portSettingsAddSection(kTab, kLabel, nullptr, PORT_SETTING_CHANGES_PLAY, section,
                         "badge presets preset original new balanced badges folder rowf combine builder one choice");
  portPauseAddForm(&kForm);
  // the badge folder's stall: on, no switch (badge_stall in kAppear); its own on/off here (badge_builder_aurora.c's
  // portBadgeStallLab)
  portSettingsDeclare("badge_stall_on", 1, 0, 1);
  portSettingsAddToggle(kTab, "The badge folder's stall",
                        "Badges are folded two into one at the badge folder's stall in Rogueport's plaza; the Start "
                        "menu says where each new badge came from.",
                        PORT_SETTING_CHANGES_PLAY, "badge_stall_on", "badge folder stall combine fold rowf plaza");
  for (const char* part : {"Paper Cut badge set", "Balanced badges", "Fuse badges", "The badge folder's stall",
                           "Where new badges come from"}) {
    portSettingsSetInside(part, kLabel);
  }
  for (const char* key : {"pc_badges", "balanced_badges", "badge_builder", "badge_stall_on"}) {
    portSettingsSetShown(key, partShown);
  }
  return true;
}();

} // namespace

// A settings.txt from before the stall had no switch (mark badge_stall_060) whose switch, lab_badge_stall, was off
// (its default then) keeps combining at the Badges page only, once: the stall's row off
extern "C" void portBadgeStallCarryOver(void) {
  if (!portSettingsUpgradeOnce("badge_stall_060", portSettingsFileFound())) {
    return;
  }
  if (portSettingsRunOverride("badge_stall_on") != nullptr || portSettingsExtraWasSet("badge_stall_on")) {
    return;
  }
  int stall = 0;
  if (!portSettingsExtraRaw("lab_badge_stall", &stall)) {
    stall = 0;
  }
  if (stall == 0) {
    portSettingsExtraSet("badge_stall_on", "0");
  }
  std::printf("[badges] from the settings before the stall's switch went: the stall %s\n", stall == 0 ? "off" : "on");
  std::fflush(stdout);
}
