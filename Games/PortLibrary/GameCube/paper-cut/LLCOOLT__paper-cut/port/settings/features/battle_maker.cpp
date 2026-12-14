// Modes > Battle maker (port/include/port/battle_maker.h): battles of your own, made of a place's stage, up to
// five of its enemies (the game's, or your versions from the Enemy maker), Mario's set-up and a goal; played as
// battle puzzles are; shared as codes (PCBATTLE1:...) once their maker has won them. Kept in <user>/battles.txt,
// a code a line.
#include "port/battle_maker.h"
#include "port/battlex.h"
#include "port/enemy_variant.h"
#include "port/labs.h"
#include "port/practice_tools.h"
#include "port/settings.h"
#include "port/tr.h"

#include "../file_util.h"
#include "../settings_ui.h" // (portui::)

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

constexpr const char* kTab = "Modes";
constexpr int kListMax = 64;
constexpr int kFirstBattleItem = 0x80; // ITEM_THUNDER_BOLT (mario_pouch.h): the coins, hearts and Star Pieces before it aren't held

const char* const kTiers[] = {"Prologue (level 1)",      "Chapter 1 (level 5)",     "Chapters 2 and 3 (level 10)",
                              "Chapters 4 and 5 (level 15)", "Chapters 6 and 7 (level 22)", "Chapter 8 (level 30)"};
const char* const kPartners[8] = {"Mario alone", "Goombella", "Koops",  "Bobbery",
                                  "Yoshi",       "Flurrie",   "Vivian", "Ms. Mowz"};

const char* goalName(int goal) {
  switch (goal) {
  case PORT_PUZZLE_GOAL_WIN: return "Win";
  case PORT_PUZZLE_GOAL_SURVIVE: return "Hold out for the turns";
  case PORT_PUZZLE_GOAL_PARTNER: return "Win, the partner never down";
  case PORT_PUZZLE_GOAL_STATUS: return "Win by statuses only";
  case PORT_PUZZLE_GOAL_ITEMS: return "Win with items only";
  case PORT_PUZZLE_GOAL_NO_AC: return "Win with no action commands";
  default: return "";
  }
}

const struct {
  unsigned bit;
  const char* name;
} kRules[] = {{PORT_PUZZLE_NO_ITEMS, "No items"},   {PORT_PUZZLE_NO_DAMAGE, "No damage taken"},
              {PORT_PUZZLE_NO_JUMP, "No Jump"},     {PORT_PUZZLE_NO_HAMMER, "No Hammer"},
              {PORT_PUZZLE_NO_SPECIAL, "No Star Power"}};

std::vector<PortMadeBattle> sList;
bool sRead;
int sEdit = -1; // the battle edited (its place in the list), -2 a new one
PortMadeBattle sDraft;
int sPlayed = -1; // the list's battle being played (its win lets it be shared)
std::string sPlayedCode; // its code when it started (a win counts only while the list's one is still that battle)
unsigned sResultSeen;
char sCode[PORT_MADE_CODE_MAX];
std::string sMessage;

std::string listPath() { return std::string(portSettingsUserPath()) + "/battles.txt"; }

std::string codeOf(const PortMadeBattle& b) {
  static char buf[PORT_MADE_CODE_MAX];
  return portMadeEncode(&b, buf, sizeof(buf)) > 0 ? std::string(buf) : std::string();
}

void readList() {
  if (sRead) {
    return;
  }
  sRead = true;
  size_t size = 0;
  char* text = static_cast<char*>(SDL_LoadFile(listPath().c_str(), &size));
  if (text == nullptr) {
    return;
  }
  std::string all(text, size);
  SDL_free(text);
  size_t at = 0;
  while (at < all.size() && int(sList.size()) < kListMax) {
    size_t end = all.find('\n', at);
    if (end == std::string::npos) {
      end = all.size();
    }
    const std::string line = all.substr(at, end - at);
    PortMadeBattle b;
    const char* why = "";
    if (!line.empty() && line[0] != '#' && portMadeDecode(line.c_str(), &b, &why)) {
      sList.push_back(b);
    }
    at = end + 1;
  }
}

void writeList() {
  std::string text = "# Paper Cut: your battles (Start menu > Modes > Battles > Battle maker), a code a line\n";
  for (const PortMadeBattle& b : sList) {
    text += codeOf(b) + "\n";
  }
  portfile::writeAll(listPath(), text.data(), text.size());
}

// the Enemy maker's versions (<user>/enemies.txt): offered for a foe of their kind
std::vector<PortEnemyVariant> myVersions() {
  std::vector<PortEnemyVariant> out;
  size_t size = 0;
  char* text = static_cast<char*>(SDL_LoadFile((std::string(portSettingsUserPath()) + "/enemies.txt").c_str(), &size));
  if (text == nullptr) {
    return out;
  }
  std::string all(text, size);
  SDL_free(text);
  size_t at = 0;
  while (at < all.size()) {
    size_t end = all.find('\n', at);
    if (end == std::string::npos) {
      end = all.size();
    }
    PortEnemyVariant v;
    if (portEnemyVariantParse(all.substr(at, end - at).c_str(), &v) && v.pm64 == 0) {
      out.push_back(v);
    }
    at = end + 1;
  }
  return out;
}

std::string foeName(int kind) {
  char buf[64];
  return portMadeFoeName(kind, buf, sizeof(buf));
}

std::string foeShown(const PortMadeBattle& b, int k) {
  if (b.hasVariant[k] && b.variants[k].name[0] != 0) {
    return std::string(b.variants[k].name) + " (" + foeName(b.foes[k]) + ")";
  }
  return b.hasVariant[k] ? foeName(b.foes[k]) + " " + portTr("(your version)") : foeName(b.foes[k]);
}

std::string summary(const PortMadeBattle& b) {
  std::string foes;
  for (int k = 0; k < b.foeCount; k++) {
    foes += (k > 0 ? ", " : "") + foeShown(b, k);
  }
  char buf[512];
  std::snprintf(buf, sizeof(buf), portTr("%s: %s. %s in %d turns."), portTr(portMadeAreaName(b.area)), foes.c_str(),
                portTr(goalName(b.goal)), b.maxTurns);
  return buf;
}

// the stage's own foes, as its label
std::string stageLabel(int area, int entry) {
  int list[64];
  const int n = portMadeStages(area, list, 64);
  int at = 0;
  for (; at < n && at < 64 && list[at] != entry; at++) {
  }
  char buf[64];
  std::snprintf(buf, sizeof(buf), portTr("Stage %d"), at + 1);
  return buf;
}

void play(const PortMadeBattle& b, int listed) {
  const char* why = "";
  if (portMadeStart(&b, &why)) {
    sPlayed = listed;
    sPlayedCode = codeOf(b);
    sResultSeen = portMadeLastResult(nullptr, nullptr);
    sMessage = portTr("The battle begins once the menu is closed.");
  } else {
    sMessage = portTr(why);
  }
}

// a made battle won: the list's one can be shared now
void pollResult() {
  int won = 0, turns = 0;
  const unsigned n = portMadeLastResult(&won, &turns);
  if (n == sResultSeen) {
    return;
  }
  sResultSeen = n;
  // (sPlayed is kept: the results screen's Retry plays the same battle, and its win counts too, but only while the
  // list's entry is still that battle: not edited, removed or moved since)
  if (won && sPlayed >= 0 && sPlayed < int(sList.size()) && !sList[size_t(sPlayed)].won &&
      !sPlayedCode.empty() && codeOf(sList[size_t(sPlayed)]) == sPlayedCode) {
    sList[size_t(sPlayed)].won = 1;
    writeList();
    sMessage = portTr("Won: its code can be shared now.");
  }
}

bool itemCombo(const char* id, int* value, int kind) {
  char name[96];
  bool changed = false;
  const std::string shown = *value != 0 ? portPracticeItemName(*value, name, sizeof(name)) : portTr("None");
  ImGui::SetNextItemWidth(std::min(ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 14.f));
  if (ImGui::BeginCombo(id, shown.c_str())) {
    if (ImGui::Selectable(portTrLabel("None##none"), *value == 0)) {
      *value = 0;
      changed = true;
    }
    for (int i = portPracticeItemFirst(kind); i < portPracticeItemEnd(kind); i++) {
      if (!portPracticeItemListed(i) || (kind == 0 && i < kFirstBattleItem)) {
        continue;
      }
      ImGui::PushID(i);
      if (ImGui::Selectable(portPracticeItemName(i, name, sizeof(name)), *value == i)) {
        *value = i;
        changed = true;
      }
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
  return changed;
}

void editor() {
  PortMadeBattle& b = sDraft;
  const float wide = std::min(ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 16.f);
  ImGui::SetNextItemWidth(wide);
  ImGui::InputText(portTrLabel("Name##bm"), b.name, sizeof(b.name));
  // the place
  ImGui::SetNextItemWidth(wide);
  if (ImGui::BeginCombo(portTrLabel("Place##bm"), portTr(portMadeAreaName(b.area)))) {
    for (int a = 0; a < portMadeAreaCount(); a++) {
      int first = 0;
      if (portMadeStages(a, &first, 1) == 0) {
        continue; // (no ordinary battles there)
      }
      ImGui::PushID(a);
      if (ImGui::Selectable(portTr(portMadeAreaName(a)), a == b.area) && a != b.area) {
        b.area = a;
        b.stage = first;
        b.foeCount = 0; // (the old place's foes aren't met here: its first stage's own)
        int kinds[64];
        const int n = portMadeFoeKinds(a, kinds, 64);
        b.foes[b.foeCount++] = n > 0 ? kinds[0] : 1;
        std::memset(b.hasVariant, 0, sizeof(b.hasVariant));
      }
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
  // the stage
  {
    int stages[64];
    const int n = std::min(64, portMadeStages(b.area, stages, 64));
    ImGui::SetNextItemWidth(wide);
    if (ImGui::BeginCombo(portTrLabel("Stage##bm"), stageLabel(b.area, b.stage).c_str())) {
      for (int i = 0; i < n; i++) {
        ImGui::PushID(i);
        if (ImGui::Selectable(stageLabel(b.area, stages[i]).c_str(), stages[i] == b.stage)) {
          b.stage = stages[i];
        }
        ImGui::PopID();
      }
      ImGui::EndCombo();
    }
  }
  // the foes
  ImGui::TextUnformatted(portTr("Enemies"));
  {
    int kinds[64];
    const int n = std::min(64, portMadeFoeKinds(b.area, kinds, 64));
    const std::vector<PortEnemyVariant> mine = myVersions();
    int remove = -1;
    for (int k = 0; k < b.foeCount; k++) {
      ImGui::PushID(100 + k);
      ImGui::SetNextItemWidth(wide);
      if (ImGui::BeginCombo("##foe", foeShown(b, k).c_str())) {
        for (int i = 0; i < n; i++) {
          ImGui::PushID(i);
          if (ImGui::Selectable(foeName(kinds[i]).c_str(), !b.hasVariant[k] && b.foes[k] == kinds[i])) {
            b.foes[k] = kinds[i];
            b.hasVariant[k] = 0;
          }
          for (size_t v = 0; v < mine.size(); v++) {
            if (mine[v].baseKind != kinds[i]) {
              continue;
            }
            ImGui::PushID(int(1000 + v));
            const std::string label = (mine[v].name[0] != 0 ? std::string(mine[v].name) : foeName(kinds[i])) + " " +
                                      portTr("(your version)");
            if (ImGui::Selectable(label.c_str(), b.hasVariant[k] && b.variants[k].baseKind == kinds[i])) {
              b.foes[k] = kinds[i];
              b.hasVariant[k] = 1;
              b.variants[k] = mine[v];
            }
            ImGui::PopID();
          }
          ImGui::PopID();
        }
        ImGui::EndCombo();
      }
      if (b.foeCount > 1) {
        portui::sameLineOrSmallButton(portTrLabel("Remove##foe"));
        if (ImGui::SmallButton(portTrLabel("Remove##foe"))) {
          remove = k;
        }
      }
      ImGui::PopID();
    }
    if (remove >= 0) {
      for (int k = remove; k + 1 < b.foeCount; k++) {
        b.foes[k] = b.foes[k + 1];
        b.hasVariant[k] = b.hasVariant[k + 1];
        b.variants[k] = b.variants[k + 1];
      }
      b.foeCount--;
    }
    ImGui::BeginDisabled(b.foeCount >= PORT_MADE_FOES || n == 0);
    if (ImGui::Button(portTrLabel("Add an enemy##bm"))) {
      b.foes[b.foeCount] = b.foeCount > 0 ? b.foes[b.foeCount - 1] : kinds[0];
      b.hasVariant[b.foeCount] = b.foeCount > 0 ? b.hasVariant[b.foeCount - 1] : 0;
      b.variants[b.foeCount] = b.foeCount > 0 ? b.variants[b.foeCount - 1] : PortEnemyVariant{};
      b.foeCount++;
    }
    ImGui::EndDisabled();
  }
  // Mario
  ImGui::SetNextItemWidth(wide);
  if (ImGui::BeginCombo(portTrLabel("Mario's level##bm"), portTr(kTiers[b.tier]))) {
    for (int t = 0; t < 6; t++) {
      if (ImGui::Selectable(portTr(kTiers[t]), t == b.tier)) {
        b.tier = t;
      }
    }
    ImGui::EndCombo();
  }
  ImGui::SetNextItemWidth(wide);
  if (ImGui::BeginCombo(portTrLabel("Partner##bm"), portTr(kPartners[b.partner]))) {
    for (int p = 0; p < 8; p++) {
      if (ImGui::Selectable(portTr(kPartners[p]), p == b.partner)) {
        b.partner = p;
      }
    }
    ImGui::EndCombo();
  }
  ImGui::TextUnformatted(portTr("Badges"));
  for (int i = 0; i < PORT_MADE_BADGES; i++) {
    ImGui::PushID(200 + i);
    itemCombo("##badge", &b.badges[i], 1);
    ImGui::PopID();
  }
  ImGui::TextUnformatted(portTr("Items"));
  for (int i = 0; i < PORT_MADE_ITEMS; i++) {
    ImGui::PushID(300 + i);
    itemCombo("##item", &b.items[i], 0);
    ImGui::PopID();
  }
  // the goal
  {
    int goals[16];
    const int n = portMadeGoals(goals, 16);
    ImGui::SetNextItemWidth(wide);
    if (ImGui::BeginCombo(portTrLabel("Goal##bm"), portTr(goalName(b.goal)))) {
      for (int i = 0; i < n; i++) {
        if (ImGui::Selectable(portTr(goalName(goals[i])), goals[i] == b.goal)) {
          b.goal = goals[i];
        }
      }
      ImGui::EndCombo();
    }
  }
  ImGui::SetNextItemWidth(wide);
  ImGui::SliderInt(portTrLabel("Turns##bm"), &b.maxTurns, 1, PORT_MADE_TURNS_MAX);
  for (const auto& r : kRules) {
    bool on = (b.rules & r.bit) != 0;
    if (ImGui::Checkbox(portTrLabel(r.name), &on)) {
      b.rules = on ? b.rules | r.bit : b.rules & ~r.bit;
    }
  }
  const char* why = portMadeCheck(&b);
  if (why != nullptr) {
    ImGui::TextWrapped("%s", portTr(why));
  }
}

// the editor's buttons: kept, kept and played, or left as it was
void editorButtons() {
  const char* why = portMadeCheck(&sDraft);
  bool keep = false, go = false;
  ImGui::BeginDisabled(why != nullptr);
  keep = ImGui::Button(portTrLabel("Save##bmsave"));
  portui::sameLineOrButton(portTrLabel("Save and play##bmsave"));
  go = ImGui::Button(portTrLabel("Save and play##bmsave"));
  ImGui::EndDisabled();
  portui::sameLineOrButton(portTrLabel("Cancel##bmsave"));
  const bool cancel = ImGui::Button(portTrLabel("Cancel##bmsave"));
  if (keep || go) {
    sDraft.won = 0; // (changed: proven again by winning it)
    int at = sEdit;
    if (at >= 0 && at < int(sList.size())) {
      sList[size_t(at)] = sDraft;
    } else if (int(sList.size()) < kListMax) {
      sList.push_back(sDraft);
      at = int(sList.size()) - 1;
    } else {
      sMessage = portTr("Sixty-four is the most: remove one first.");
      return;
    }
    writeList();
    sEdit = -1;
    sMessage = portTr("Saved.");
    if (go) {
      play(sList[size_t(at)], at);
    }
  } else if (cancel) {
    sEdit = -1;
  }
}

void section(int inGame) {
  (void)inGame;
  readList();
  pollResult();
  ImGui::TextWrapped("%s", portTr("Make a battle of your own: a place's stage, up to five of its enemies (the "
                                  "game's or your versions from the Enemy maker), Mario's level, partner, badges and "
                                  "items, and a goal. It plays as battle puzzles do: nothing won is kept. Win it "
                                  "once and its code can be shared."));
  if (sEdit != -1) {
    editor();
    editorButtons();
  } else {
    ImGui::BeginDisabled(int(sList.size()) >= kListMax);
    if (ImGui::Button(portTrLabel("New battle##bm"))) {
      portMadeInit(&sDraft);
      sEdit = -2;
    }
    ImGui::EndDisabled();
    int remove = -1;
    for (int i = 0; i < int(sList.size()); i++) {
      const PortMadeBattle& b = sList[size_t(i)];
      ImGui::PushID(i);
      ImGui::Text("%s", b.name);
      ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
      ImGui::TextWrapped("%s", summary(b).c_str());
      ImGui::PopStyleColor();
      if (ImGui::SmallButton(portTrLabel("Play##bm"))) {
        play(b, i);
      }
      portui::sameLineOrSmallButton(portTrLabel("Edit##bm"));
      if (ImGui::SmallButton(portTrLabel("Edit##bm"))) {
        sDraft = b;
        sEdit = i;
      }
      portui::sameLineOrSmallButton(portTrLabel("Copy the code##bm"));
      ImGui::BeginDisabled(!b.won);
      if (ImGui::SmallButton(portTrLabel("Copy the code##bm"))) {
        SDL_SetClipboardText(codeOf(b).c_str());
        sMessage = portTr("The code is copied: paste it anywhere to share it.");
      }
      ImGui::EndDisabled();
      portui::sameLineOrSmallButton(portTrLabel("Remove##bm"));
      if (ImGui::SmallButton(portTrLabel("Remove##bm"))) {
        remove = i;
      }
      if (!b.won) {
        ImGui::TextDisabled("%s", portTr("Win it once to share it."));
      }
      ImGui::PopID();
    }
    if (remove >= 0) {
      sList.erase(sList.begin() + remove);
      writeList();
    }
    ImGui::Spacing();
    ImGui::SetNextItemWidth(std::min(ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 18.f));
    ImGui::InputTextWithHint("##bmcode", "PCBATTLE1:...", sCode, sizeof(sCode));
    portui::sameLineOrButton(portTrLabel("Paste##bm"));
    if (ImGui::Button(portTrLabel("Paste##bm"))) {
      if (char* clip = SDL_GetClipboardText()) {
        std::snprintf(sCode, sizeof(sCode), "%s", clip);
        SDL_free(clip);
      }
    }
    portui::sameLineOrButton(portTrLabel("Add from the code##bm"));
    if (ImGui::Button(portTrLabel("Add from the code##bm"))) {
      PortMadeBattle b;
      const char* why = "";
      if (!portMadeDecode(sCode, &b, &why)) {
        sMessage = portTr(why);
      } else if (int(sList.size()) >= kListMax) {
        sMessage = portTr("Sixty-four is the most: remove one first.");
      } else {
        sList.push_back(b);
        writeList();
        sCode[0] = 0;
        sMessage = portTr("Added.");
      }
    }
  }
  if (portPuzzleActive(nullptr, nullptr, nullptr) == portPuzzleMadeIndex() &&
      ImGui::Button(portTrLabel("Give up##bm"))) {
    portPuzzleGiveUp();
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

const bool sAdded = [] {
  portSettingsAddSection(kTab, "Battle maker",
                         "Make a battle of your own from a place's stage and enemies, Mario's set-up and a goal; "
                         "share it as a code once you have won it.",
                         PORT_SETTING_CHANGES_PLAY, section,
                         "battle maker make custom battle code share enemies stage goal puzzle create");
  return true;
}();

} // namespace

// Your creations as a mod (creations.cpp): battles joined into battles.txt, the list read again
void portBattleMakerReload();
void portBattleMakerReload() {
  sRead = false;
  sList.clear();
}
