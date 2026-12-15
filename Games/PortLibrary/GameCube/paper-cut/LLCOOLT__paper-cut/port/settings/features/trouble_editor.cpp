// The Modes tab's Trouble editor: Player Troubles of your own for the Trouble Center's board in Rogueport,
// made from fixed lists only (a requester, a goal, a reward, set phrases: no free text), kept in
// <user>/troubles.txt and shared as codes, as the Challenges tab's rule sets are (challenge_editor.cpp):
//
//   PCTROUBLE1:<base64url of the Trouble's bytes and their check>
//
// The lists, the codes and the file are the game side's (port/include/port/player_trouble.h), so what the page
// writes is what the board reads. Everything works offline: a code is typed or pasted, never fetched.
#include "port/player_trouble.h"
#include "port/companion_menu.h"
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h" // (portui::sameLineOr...)

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

constexpr const char* kTab = "Modes";
constexpr int kMax = 64; // Troubles kept in the file (the board pages them, four at a time; player_trouble_pc.c LIST_MAX)

std::vector<PortTrouble> sList;
bool sRead;

void readList() {
  if (sRead) {
    return;
  }
  sRead = true;
  PortTrouble buf[kMax];
  const int n = portTroubleFileRead(buf, kMax);
  sList.assign(buf, buf + n);
  std::printf("[trouble] %d of your Troubles read\n", n);
}

bool writeList() { return portTroubleFileWrite(sList.data(), int(sList.size())) != 0; }

constexpr const char* kNotWritten = "Your Troubles couldn't be written to their file.";

PortTrouble fresh() {
  PortTrouble t{};
  t.goal = PORT_TROUBLE_DELIVER;
  t.count = 3;
  t.place = 1;
  t.reward = PORT_TROUBLE_COINS;
  t.value = 20;
  return t;
}

// a combo of a fixed list (its names in the menu language); true when the pick changed
bool listCombo(const char* label, int list, int* value) {
  const int n = portTroubleListCount(list);
  bool changed = false;
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
  if (ImGui::BeginCombo(portTrLabel(label), portTr(portTroubleListName(list, *value)))) {
    for (int i = 0; i < n; i++) {
      if (ImGui::Selectable(portTr(portTroubleListName(list, i)), i == *value)) {
        *value = i;
        changed = true;
      }
      if (i == *value) {
        ImGui::SetItemDefaultFocus();
      }
    }
    ImGui::EndCombo();
  }
  return changed;
}

std::string summary(const PortTrouble& t) {
  char goal[160], reward[96];
  portTroubleGoalText(&t, goal, sizeof(goal));
  portTroubleRewardText(&t, reward, sizeof(reward));
  return std::string(portTr(portTroubleListName(PORT_TROUBLE_LIST_REQUESTERS, t.requester))) + ": " + goal + " (" +
         reward + ")";
}

std::string codeOf(const PortTrouble& t) {
  char code[64];
  return portTroubleEncode(&t, code, int(sizeof(code))) > 0 ? code : "";
}

// --- the page ---

PortTrouble sEdit;
int sEditing = -1; // -1 not editing, kMax a new one, else the list's index
char sCode[256];
std::string sMessage;

void editor() {
  PortTrouble& t = sEdit;
  listCombo("Requester##trouble", PORT_TROUBLE_LIST_REQUESTERS, &t.requester);
  if (listCombo("Goal##trouble", PORT_TROUBLE_LIST_GOALS, &t.goal)) {
    t.target = 0;
  }
  switch (t.goal) {
  case PORT_TROUBLE_DELIVER:
    listCombo("Item##trouble", PORT_TROUBLE_LIST_ITEMS, &t.target);
    break;
  case PORT_TROUBLE_DEFEAT:
    listCombo("Enemy##trouble", PORT_TROUBLE_LIST_ENEMIES, &t.target);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
    t.count = std::clamp(t.count, 1, PORT_TROUBLE_COUNT_MAX);
    ImGui::SliderInt(portTrLabel("How many##trouble"), &t.count, 1, PORT_TROUBLE_COUNT_MAX);
    break;
  case PORT_TROUBLE_REACH:
    listCombo("Place##trouble", PORT_TROUBLE_LIST_PLACES, &t.target);
    break;
  default: {
    listCombo("Hidden item##trouble", PORT_TROUBLE_LIST_ITEMS, &t.target);
    if (listCombo("Hidden in##trouble", PORT_TROUBLE_LIST_PLACES, &t.place)) {
      t.spot = 0; // (a spot Mario stood on in another place no longer fits)
    }
    if (t.spot == 0 && portTroublePlaceHasSpot(t.place)) {
      ImGui::TextWrapped("%s", portTr("Hidden at the place's own spot."));
    } else if (t.spot != 0) {
      ImGui::TextWrapped("%s", portTrf("Hidden where Mario stood: %d, %d, %d.", t.x, t.y, t.z));
    } else {
      ImGui::TextWrapped("%s", portTr("This place has no spot of its own: stand there in a game and hide it where "
                                      "Mario stands."));
    }
    int place = -1, x = 0, y = 0, z = 0;
    const bool here = portTroubleHere(&place, &x, &y, &z) && place >= 0;
    ImGui::BeginDisabled(!here);
    if (ImGui::Button(portTrLabel("Hide it where Mario stands now##trouble"))) {
      t.place = place;
      t.spot = 1;
      t.x = x;
      t.y = y;
      t.z = z;
    }
    ImGui::EndDisabled();
    if (!here) {
      portui::hint("Stand in one of the places, in a game, to hide it there.");
    }
    if (t.spot != 0 && portTroublePlaceHasSpot(t.place)) {
      portui::sameLineOrButton(portTrLabel("Use the place's own spot##trouble"));
      if (ImGui::Button(portTrLabel("Use the place's own spot##trouble"))) {
        t.spot = 0;
      }
    }
    break;
  }
  }
  if (listCombo("Reward##trouble", PORT_TROUBLE_LIST_REWARDS, &t.reward)) {
    t.value = t.reward == PORT_TROUBLE_COINS ? 20 : 0;
  }
  if (t.reward == PORT_TROUBLE_COINS) {
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
    t.value = std::clamp(t.value, PORT_TROUBLE_COINS_MIN, PORT_TROUBLE_COINS_MAX);
    ImGui::SliderInt(portTrLabel("Coins##trouble"), &t.value, PORT_TROUBLE_COINS_MIN, PORT_TROUBLE_COINS_MAX);
  } else {
    listCombo(t.reward == PORT_TROUBLE_ITEM ? "Item##troublereward" : "Badge##troublereward",
              t.reward == PORT_TROUBLE_ITEM ? PORT_TROUBLE_LIST_ITEMS : PORT_TROUBLE_LIST_BADGES, &t.value);
  }
  listCombo("Greeting##trouble", PORT_TROUBLE_LIST_GREETINGS, &t.greet);
  listCombo("Reason##trouble", PORT_TROUBLE_LIST_REASONS, &t.reason);
  listCombo("Thanks##trouble", PORT_TROUBLE_LIST_THANKS, &t.thanks);

  PortTrouble check = t;
  const bool sound = portTroubleNormalize(&check) != 0;
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", sound ? summary(check).c_str() : portTr("Choose where it's hidden first."));
  ImGui::PopStyleColor();
  ImGui::BeginDisabled(!sound);
  if (ImGui::Button(portTrLabel("Save to your Troubles##trouble"))) {
    readList();
    if (sEditing >= 0 && sEditing < int(sList.size())) {
      sList[size_t(sEditing)] = check;
    } else if (int(sList.size()) < kMax) {
      sList.push_back(check);
    }
    const bool written = writeList();
    sEditing = -1;
    sMessage = portTr(written ? "Saved." : kNotWritten);
  }
  ImGui::EndDisabled();
  portui::sameLineOrButton(portTrLabel("Cancel##trouble"));
  if (ImGui::Button(portTrLabel("Cancel##trouble"))) {
    sEditing = -1;
  }
}

void section(int) {
  readList();
  ImGui::TextWrapped("%s", portTr("Your own Trouble Center requests, made from set lists: who asks, what for, the "
                                  "reward and their words. They're posted on the board in Rogueport as Player "
                                  "Troubles, and shared as codes."));
  const int* on = portSettingsFind("player_troubles");
  if (on != nullptr && *on == 0) {
    portui::hint("Turn on Player Troubles above to see them on the board.");
  }
  if (sEditing >= 0) {
    editor();
  } else if (int(sList.size()) < kMax) {
    if (ImGui::Button(portTrLabel("New Trouble##trouble"))) {
      sEdit = fresh();
      sEditing = kMax;
    }
  }
  ImGui::Spacing();
  int remove = -1;
  for (int i = 0; i < int(sList.size()); i++) {
    const PortTrouble& t = sList[size_t(i)];
    ImGui::PushID(i);
    ImGui::TextWrapped("%s", summary(t).c_str());
    if (ImGui::SmallButton(portTrLabel("Copy the code##trouble"))) {
      sMessage = portTr(SDL_SetClipboardText(codeOf(t).c_str()) ? "The code is copied: paste it anywhere to share it."
                                                                  : "The code couldn't be copied.");
    }
    portui::sameLineOrSmallButton(portTrLabel("Edit##trouble"));
    if (ImGui::SmallButton(portTrLabel("Edit##trouble"))) {
      sEdit = t;
      sEditing = i;
    }
    portui::sameLineOrSmallButton(portTrLabel("Remove##trouble"));
    if (ImGui::SmallButton(portTrLabel("Remove##trouble"))) {
      remove = i;
    }
    ImGui::PopID();
  }
  if (remove >= 0) {
    sList.erase(sList.begin() + remove);
    sEditing = -1;
    if (!writeList()) {
      sMessage = portTr(kNotWritten);
    }
  }
  ImGui::Spacing();
  ImGui::SetNextItemWidth(std::min(ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 18.f));
  ImGui::InputTextWithHint(portTrLabel("##troublecode"), "PCTROUBLE1:...", sCode, sizeof(sCode));
  portui::sameLineOrButton(portTrLabel("Paste##trouble"));
  if (ImGui::Button(portTrLabel("Paste##trouble"))) {
    if (char* clip = SDL_GetClipboardText()) {
      std::snprintf(sCode, sizeof(sCode), "%s", clip);
      SDL_free(clip);
    }
    if (sCode[0] == '\0') {
      sMessage = portTr("There's no text on the clipboard.");
    }
  }
  portui::sameLineOrButton(portTrLabel("Add from the code##trouble"));
  if (ImGui::Button(portTrLabel("Add from the code##trouble"))) {
    PortTrouble t{};
    if (!portTroubleDecode(sCode, &t)) {
      sMessage = portTr("That isn't a Trouble code.");
    } else if (int(sList.size()) >= kMax) {
      sMessage = portTr("Your Troubles are full: remove one first.");
    } else {
      sList.push_back(t);
      const bool written = writeList();
      if (written) {
        portTroubleTell(PORT_TROUBLE_EV_ADDED, &t); // (the Playbill: a code added, someone else's to finish)
      }
      sCode[0] = 0;
      sMessage = portTr(written ? "Added to your Troubles." : kNotWritten);
    }
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

// --- the Start menu's rows (Settings > Modes > Your Troubles): the game's windows, so the pad, the keys, the mouse
// and touch all work as the menu does. Writing one is the Trouble Center board's own (Write a request); here
// they are shared: a code copied, shown, or typed/pasted in, and taken down. ---

enum { kRowPick, kRowCopy, kRowShow, kRowAdd, kRowRemove, kRowNone };
const char* sTypedSaid; // the last typed code's answer, for the help box (English)
int sPick;
Uint64 sReadAt; // (the board writes the file too: read again now and then while the menu is up)

void readFresh() {
  if (SDL_GetTicks() - sReadAt > 1000 && sEditing < 0) {
    sRead = false;
    readList();
    sReadAt = SDL_GetTicks();
  }
}

std::string pickedCode() {
  return sPick >= 0 && sPick < int(sList.size()) ? codeOf(sList[sPick]) : std::string();
}

int formRows(PortPauseRow* out, int max) {
  int n = 0;
  if (!portLabOn("troubles") || max < 5) {
    return 0;
  }
  readFresh();
  const int count = int(sList.size());
  if (count == 0) {
    out[n++] = portPauseRow("None yet", "Write one at the Trouble Center's board in Rogueport (Write a request), or "
                                        "add a friend's from its code.",
                            nullptr, kRowNone, PORT_PAUSE_ROW_DIM);
  } else {
    sPick = (sPick % count + count) % count;
    PortPauseRow pick = portPauseRow("Trouble", "Left and right choose one of your Troubles.", nullptr, kRowPick);
    char goal[96];
    portTroubleGoalText(&sList[sPick], goal, sizeof(goal));
    char line[128];
    std::snprintf(line, sizeof(line), "%d/%d %s", sPick + 1, count, goal);
    portTextForGame(line, pick.value, sizeof(pick.value));
    out[n++] = pick;
    out[n++] = portPauseRow("Copy its code", "To share: a friend adds it from the code, here or on the settings page.",
                            nullptr, kRowCopy);
    out[n++] = portPauseRow("Show its code", "The code to read out or copy by hand.", nullptr, kRowShow);
  }
  // (the last typed code's answer stands in its help box)
  out[n++] = portPauseRow("Add from a code",
                          sTypedSaid != nullptr ? sTypedSaid : "Type or paste a PCTROUBLE1: code: its request goes on your board.",
                          nullptr, kRowAdd);
  if (count > 0) {
    out[n++] = portPauseRow("Take it down", "It leaves your board (its code still works for anyone who has it).",
                            nullptr, kRowRemove, PORT_PAUSE_ROW_CONFIRM);
  }
  return n;
}


void codeTyped(const char* text) {
  PortTrouble t{};
  readList();
  if (!portTroubleDecode(text, &t)) {
    sTypedSaid = "That isn't a Trouble code.";
  } else if (std::any_of(sList.begin(), sList.end(), [&](const PortTrouble& s) { return portTroubleEqual(&s, &t); })) {
    sTypedSaid = "That request is on your board already.";
  } else if (int(sList.size()) >= kMax) {
    sTypedSaid = "Your Troubles are full: remove one first.";
  } else {
    sList.push_back(t);
    sPick = int(sList.size()) - 1;
    const bool written = writeList();
    if (written) {
      portTroubleTell(PORT_TROUBLE_EV_ADDED, &t); // (the Playbill: a code added, someone else's to finish)
    }
    sTypedSaid = written ? "Added to your Troubles." : kNotWritten;
  }
  std::printf("[trouble] code typed: %s\n", sTypedSaid);
  std::fflush(stdout);
}

char sShown[2][PORT_PAUSE_LINE];

int shownLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  for (int i = 0; i < 2 && n < max; i++) {
    std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", sShown[i]);
  }
  return n;
}

const PortPauseInfo kShowInfo = {"Trouble code", shownLines, nullptr, nullptr, nullptr, nullptr, 0};

const char* formAct(int id, int dir) {
  if (id == kRowPick) {
    sPick += dir < 0 ? -1 : 1;
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu && id != kRowShow) {
    return "Not on the second screen: use the game's Start menu.";
  }
  switch (id) {
  case kRowCopy: {
    const std::string code = pickedCode();
    if (code.empty()) {
      return nullptr;
    }
    SDL_SetClipboardText(code.c_str());
    portTroubleTell(PORT_TROUBLE_EV_SHARED, &sList[sPick]); // (the Playbill: a request shared)
    return "The code is copied.";
  }
  case kRowShow: {
    const std::string code = pickedCode();
    // (the prefix on its own line, the rest after: the page's width)
    const size_t colon = code.find(':');
    std::snprintf(sShown[0], PORT_PAUSE_LINE, "%s", code.substr(0, colon == std::string::npos ? 0 : colon + 1).c_str());
    std::snprintf(sShown[1], PORT_PAUSE_LINE, "%s", colon != std::string::npos ? code.substr(colon + 1).c_str() : "");
    portPauseInfoOpen(&kShowInfo);
    return nullptr;
  }
  case kRowAdd:
    sTypedSaid = nullptr;
    portPauseTextOpen("Trouble code", "PCTROUBLE1:", 48,
                      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_:", codeTyped);
    return nullptr;
  case kRowNone:
    return sTypedSaid;
  case kRowRemove:
    if (sPick >= 0 && sPick < int(sList.size())) {
      sList.erase(sList.begin() + sPick);
      return writeList() ? "Taken down from your board." : kNotWritten;
    }
    return nullptr;
  default:
    return nullptr;
  }
}

// (this device's own file: online and in replays one dimmed row)
const PortPauseForm kForm = {kTab, "Your Troubles", formRows, formAct, PORT_PAUSE_FORM_OWN};

struct Register {
  Register() {
    portPauseAddForm(&kForm);
    portSettingsDeclare("player_troubles", 0, 0, 1);
    portSettingsAddToggle(kTab, "Player Troubles",
                          "Posts your own Troubles, and the ones shared with you, on Rogueport's "
                          "Trouble Center board. Not online.",
                          PORT_SETTING_CHANGES_PLAY, "player_troubles", "player trouble center requests board");
    portSettingsAddSection(kTab, "Your Troubles", nullptr, PORT_SETTING_CHANGES_PLAY, section,
                           "trouble editor player troubles requests code share make");
  }
} sRegister;

} // namespace
