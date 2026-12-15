// The Challenges tab: presets that set the difficulty, the action-command
// assists, Retry on Game Over and the challenge rules
// (port/src/common/challenge_pc.c) together with one click, then the rules
// one by one. The tab shows which preset the settings match now, or Custom.
// Then the run rules (port/include/port/run_rules.h): Partner permadeath, with
// its first-partner and fresh-seed rules under it, and More rules (no level-ups,
// one partner only, no badges), each with its Start menu form.
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"

#include <imgui.h>

#include <cstdio>
#include <cstring>
#include <string>

extern "C" {
#include "port/gameplus.h"
#include "port/run_rules.h"
}

namespace {

constexpr const char* kTab = "Challenges";
constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

struct Value {
  const char* key;
  int value;
};

struct Preset {
  const char* name;
  const char* about;
  Value values[14];
};
// (and the run rules, off in every preset: a preset is a whole rule set)
#define RUN_RULES_OFF                                                                                             \
  {"challenge_no_levels", 0}, {"challenge_one_partner", 0}, {"challenge_no_badges", 0}, {"challenge_permadeath", 0}

// every preset sets every key below, so they don't mix
const Preset kPresets[] = {
    {"Original",
     "The game as it was made: no challenge rules, the original difficulty, no assists.",
     {{"difficulty", 0},
      {"ac_attack_assist", 0},
      {"ac_guard_assist", 0},
      {"gameover_retry", 0},
      {"challenge_ohko", 0},
      {"challenge_guard", 0},
      {"challenge_commands", 0},
      {"challenge_no_battle_items", 0},
      RUN_RULES_OFF}},
    {"Hard",
     "Enemies have half again their HP and hit half again as hard.",
     {{"difficulty", 2},
      {"ac_attack_assist", 0},
      {"ac_guard_assist", 0},
      {"gameover_retry", 0},
      {"challenge_ohko", 0},
      {"challenge_guard", 0},
      {"challenge_commands", 0},
      {"challenge_no_battle_items", 0},
      RUN_RULES_OFF}},
    {"Expert",
     "Enemies have double HP and hit twice as hard, attack commands are as with two Unsimplifiers, and there's no "
     "retry at a Game Over.",
     {{"difficulty", 3},
      {"difficulty_enemy_hp", 200},
      {"difficulty_enemy_attack", 200},
      {"ac_attack_assist", 0},
      {"ac_guard_assist", 0},
      {"gameover_retry", 0},
      {"challenge_ohko", 0},
      {"challenge_guard", 0},
      {"challenge_commands", 1},
      {"challenge_no_battle_items", 0},
      RUN_RULES_OFF}},
    {"Glass cannon",
     "Enemies have half their HP, but hit three times as hard.",
     {{"difficulty", 3},
      {"difficulty_enemy_hp", 50},
      {"difficulty_enemy_attack", 300},
      {"ac_attack_assist", 0},
      {"ac_guard_assist", 0},
      {"gameover_retry", 0},
      {"challenge_ohko", 0},
      {"challenge_guard", 0},
      {"challenge_commands", 0},
      {"challenge_no_battle_items", 0},
      RUN_RULES_OFF}},
    {"Superguards only",
     "A Guard does nothing: only a Superguard stops a hit. Items can't be used in battle.",
     {{"difficulty", 0},
      {"ac_attack_assist", 0},
      {"ac_guard_assist", 0},
      {"gameover_retry", 0},
      {"challenge_ohko", 0},
      {"challenge_guard", 1},
      {"challenge_commands", 0},
      {"challenge_no_battle_items", 1},
      RUN_RULES_OFF}},
    {"One hit",
     "Any hit that does damage knocks Mario or the partner out. Superguard, dodge, or win first. Retry on Game Over "
     "is on, as a mercy.",
     {{"difficulty", 0},
      {"ac_attack_assist", 0},
      {"ac_guard_assist", 0},
      {"gameover_retry", 1},
      {"challenge_ohko", 1},
      {"challenge_guard", 0},
      {"challenge_commands", 0},
      {"challenge_no_battle_items", 0},
      RUN_RULES_OFF}},
};

int* find(const char* key) {
  portGameplusDeclare();
  portChallengeDeclare();
  return portSettingsFind(key);
}

bool matches(const Preset& p) {
  for (const Value& v : p.values) {
    if (v.key == nullptr) {
      break;
    }
    const int* at = find(v.key);
    if (at == nullptr || *at != v.value) {
      return false;
    }
  }
  return true;
}

void apply(const Preset& p) {
  for (const Value& v : p.values) {
    if (v.key == nullptr) {
      break;
    }
    if (int* at = find(v.key)) {
      *at = v.value;
    }
  }
  portSettingsSave();
}

void presetsSection(int) {
  const Preset* current = nullptr;
  for (const Preset& p : kPresets) {
    if (matches(p)) {
      current = &p;
      break;
    }
  }
  ImGui::Text(portTr("Now: %s"), portTr(current != nullptr ? current->name : "Custom"));
  ImGui::Spacing();
  const float width = ImGui::GetFontSize() * 9.f;
  for (const Preset& p : kPresets) {
    ImGui::PushID(p.name);
    const bool on = &p == current;
    if (on) {
      ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    }
    if (ImGui::Button(portTrLabel(p.name), ImVec2(width, 0))) {
      apply(p);
    }
    if (on) {
      ImGui::PopStyleColor();
    }
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", portTr(p.about));
    ImGui::PopStyleColor();
    ImGui::PopID();
  }
  ImGui::Spacing();
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("A preset sets the Accessibility tab's difficulty and assists, Retry on Game Over and the rules "
                     "below. Change any of them after: the preset shows as Custom. They apply from the next "
                     "battle."));
  ImGui::PopStyleColor();
}

// --- the run rules (port/include/port/run_rules.h) ---

int* key(const char* k) {
  portChallengeDeclare();
  return portSettingsFind(k);
}

bool check(const char* label, const char* k) {
  int* v = key(k);
  if (v == nullptr) {
    return false;
  }
  bool b = *v != 0;
  if (ImGui::Checkbox(portTrLabel(label), &b)) {
    *v = b ? 1 : 0;
    portSettingsSave();
    return true;
  }
  return false;
}

const char* const kPartnerName[8] = {nullptr, "Goombella", "Koops", "Bobbery", "Yoshi", "Flurrie", "Vivian", "Ms. Mowz"};

// the partners of mask, by name in the menu language, ", " between
std::string partnersText(int mask) {
  std::string out;
  for (int i = 1; i <= 7; i++) {
    if (mask & (1 << i)) {
      out += (out.empty() ? "" : ", ") + std::string(portTr(kPartnerName[i]));
    }
  }
  return out;
}

void permadeathBelow(int inGame) {
  const int* on = key("challenge_permadeath");
  if (on == nullptr || *on == 0) {
    return;
  }
  ImGui::Indent();
  check("First partner of each chapter only", "challenge_first_partner");
  portui::hint("A partner who joins in a chapter that already gave you one is benched: never in battle.");
  check("A fresh seed for each new file", "challenge_fresh_seed");
  portui::hint("With the randomizer on: each new file takes the seed, and a new one is drawn for the next, so no "
               "seed is played twice.");
  if (inGame) {
    const int gone = portRunRulesGone(), benched = portRunRulesBenched();
    ImGui::TextWrapped(portTr("Gone on this file: %s"), gone != 0 ? partnersText(gone).c_str() : portTr("nobody yet"));
    if (benched != 0) {
      ImGui::TextWrapped(portTr("Benched: %s"), partnersText(benched).c_str());
    }
  }
  ImGui::Unindent();
}

void moreRulesSection(int inGame) {
  check("No level-ups", "challenge_no_levels");
  portui::hint("Battles give no Star Points, so Mario stays at his level.");
  check("One partner only", "challenge_one_partner");
  portui::hint("Only the file's first partner fights. With another out, Mario fights alone.");
  check("No badges", "challenge_no_badges");
  portui::hint("No badge can be worn; any worn come off.");
  if (inGame && portRunRulesOne() != 0) {
    ImGui::TextWrapped(portTr("This file's one partner: %s"), portTr(kPartnerName[portRunRulesOne()]));
  }
  portui::hint("Each rule held from a chapter's start earns a challenge seal. They apply from the next battle.");
}

// the Start menu: the same, as forms (port/include/port/pause_forms.h)
enum { kFirst = 1, kFresh, kNoLevels, kOnePartner, kNoBadges, kGone };

const char* onOff(const char* k) {
  const int* v = key(k);
  return v != nullptr && *v != 0 ? "On" : "Off";
}

int permadeathRows(PortPauseRow* out, int max) {
  int n = 0;
  const int* on = key("challenge_permadeath");
  if (on == nullptr || *on == 0 || max < 3) {
    return 0;
  }
  out[n++] = portPauseRow("First partner of each chapter only",
                          "A partner who joins in a chapter that already gave you one is benched: never in battle.",
                          onOff("challenge_first_partner"), kFirst);
  out[n++] = portPauseRow("A fresh seed for each new file",
                          "With the randomizer on: each new file takes the seed, and a new one is drawn for the next.",
                          onOff("challenge_fresh_seed"), kFresh);
  {
    PortPauseRow r = portPauseRow("Gone on this file", "Partners knocked out under Partner permadeath.", nullptr, kGone,
                                  PORT_PAUSE_ROW_DIM);
    const int gone = portRunRulesGone();
    int count = 0;
    for (int i = 1; i <= 7; i++) count += (gone >> i) & 1;
    std::snprintf(r.value, sizeof(r.value), "%d", count);
    out[n++] = r;
  }
  return n;
}

const char* flip(const char* k) {
  if (int* v = key(k)) {
    *v = *v != 0 ? 0 : 1;
    portSettingsSave();
  }
  return "They apply from the next battle.";
}

const char* permadeathAct(int id, int) {
  switch (id) {
  case kFirst: return flip("challenge_first_partner");
  case kFresh: return flip("challenge_fresh_seed");
  default: return nullptr;
  }
}

int moreRows(PortPauseRow* out, int max) {
  if (max < 3) {
    return 0;
  }
  out[0] = portPauseRow("No level-ups", "Battles give no Star Points, so Mario stays at his level.",
                        onOff("challenge_no_levels"), kNoLevels);
  out[1] = portPauseRow("One partner only", "Only the file's first partner fights. With another out, Mario fights alone.",
                        onOff("challenge_one_partner"), kOnePartner);
  out[2] = portPauseRow("No badges", "No badge can be worn; any worn come off.", onOff("challenge_no_badges"),
                        kNoBadges);
  return 3;
}

const char* moreAct(int id, int) {
  switch (id) {
  case kNoLevels: return flip("challenge_no_levels");
  case kOnePartner: return flip("challenge_one_partner");
  case kNoBadges: return flip("challenge_no_badges");
  default: return nullptr;
  }
}

const PortPauseForm kPermadeathForm = {kTab, "Partner permadeath", permadeathRows, permadeathAct, 0};
const PortPauseForm kMoreForm = {kTab, "More rules", moreRows, moreAct, 0};

struct ChallengeSettings {
  ChallengeSettings() {
    portChallengeDeclare();
    portSettingsAddSection(kTab, "Rule sets", nullptr, 0, presetsSection,
                           "challenge preset hard expert glass cannon one hit ko superguard difficulty");
    portSettingsAddToggle(kTab, "One-hit KO", "Any damaging enemy hit knocks Mario or the partner out.", kPlay,
                          "challenge_ohko", "challenge ohko one hit death");
    static const char* const kGuard[] = {"Allowed", "Superguards only", "No guarding at all"};
    portSettingsAddChoice(kTab, "Guarding", "Allow every guard, only Superguards, or no guarding at all.", kPlay,
                          "challenge_guard", kGuard, 3,
                          "challenge guard superguard defend");
    static const char* const kCommands[] = {"Original", "Harder (as 2 Unsimplifiers)", "Hardest (as 3)"};
    portSettingsAddChoice(kTab, "Attack commands", "Narrower timing for Mario's and partners' attack commands.",
                          kPlay, "challenge_commands", kCommands, 3, "challenge action command timing unsimplifier");
    portSettingsAddToggle(kTab, "No items in battle", "The Items command can't be chosen in battle.", kPlay,
                          "challenge_no_battle_items", "challenge items battle");
    portSettingsAddToggle(kTab, "Partner permadeath",
                          "A partner knocked out in battle is gone for the file: a goodbye card, and no more battles. "
                          "Story scenes and puzzles still find them.",
                          kPlay, "challenge_permadeath",
                          "challenge permadeath nuzlocke partner knocked out gone first partner fresh seed");
    portSettingsSetBelow("challenge_permadeath", permadeathBelow);
    portSettingsAddSection(kTab, "More rules",
                           "No level-ups, one partner only, no badges: the classic runs, kept honest.", kPlay,
                           moreRulesSection,
                           "challenge no level ups star points one partner only no badges low level run");
    portPauseAddForm(&kPermadeathForm);
    portPauseAddForm(&kMoreForm);
  }
} sChallenges;

} // namespace
