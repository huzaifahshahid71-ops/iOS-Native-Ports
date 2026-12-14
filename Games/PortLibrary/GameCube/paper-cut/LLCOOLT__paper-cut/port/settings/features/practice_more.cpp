// More Practice powers (port/include/port/practice_more.h): a badge given
// and worn at once, in battle too (GitHub #13); the partners' HP, max HP and
// rank (#3); a warp to any room, searchable, with a safe spawn (#4), on the
// Practice tab; or on the warp map, a Start menu page in the game's windows
// (port/include/port/warp_map.h): the Practice tab's List / Map choice.
#include "port/practice_more.h"
#include "../settings_ui.h"
#include "port/warp_map.h"
#include "port/practice_tools.h"
#include "port/members.h"
#include "port/pm64.h"
#include "port/spm.h"
#include "port/superluigi.h"
#include "port/settings.h"
#include "port/tr.h"
#include <imgui.h>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

extern "C" void portSettingsToggle(void); // settings_ui.cpp: the full page opened or closed
extern "C" int portSettingsPageIsOpen(void);

namespace {

constexpr unsigned kInGame = PORT_SETTING_IN_GAME;

// #13: any badge (the enemies' and bosses' too), given and worn now
void badgeSection(int) {
  if (const char* why = portPracticeEditRefusal()) { // online, a replay: no edits (port/include/port/practice_tools.h)
    ImGui::TextDisabled("%s", portTr(why));
    return;
  }
  static int sBadge = -1;
  static const char* sMessage = "";
  char name[96];
  const int first = portPracticeItemFirst(1), end = portPracticeItemEnd(1);
  if (sBadge < first || sBadge >= end || !portPracticeItemListed(sBadge)) {
    sBadge = first;
    while (sBadge < end - 1 && !portPracticeItemListed(sBadge)) {
      sBadge++; // (the table's unused "Invalid Item" entries are left out, as in Items)
    }
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
  if (ImGui::BeginCombo("##badge", portPracticeItemName(sBadge, name, sizeof(name)))) {
    for (int id = first; id < end; id++) {
      if (!portPracticeItemListed(id)) {
        continue;
      }
      ImGui::PushID(id);
      if (ImGui::Selectable(portPracticeItemName(id, name, sizeof(name)), id == sBadge)) {
        sBadge = id;
      }
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
  portui::sameLineOrButton(portTrLabel("Give and wear"));
  if (ImGui::Button(portTrLabel("Give and wear"))) {
    sMessage = portPracticeGiveBadgeWorn(sBadge) ? "Worn now." : "No room";
  }
  if (sMessage[0] != '\0') {
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portTr(sMessage));
  }
  ImGui::TextDisabled("%s", portTr("In a battle it counts at once. Items: the Items section's Give works in battle too."));
}

// #3: each partner in the party; each game's partners on its own tab (playtest, 2026-12-05): TTYD | PM64 | SPM, a
// game's tab only while it is linked, as the Start menu's Party tab (src/window/win_party.c), and no strip with
// only TTYD's. The Paper Mario 64 partners and the Pixls (port/members.h) keep HP and rank of their own and their
// joining; their max HP is their rank's (shown, greyed). One not joined yet has Join.
// Luigi's partners (port/include/port/superluigi.h, members 29..34) have a tab of their own while their setting is
// on, as the Party tab's "Luigi's partners" page: each keeps joined, HP and rank of his own. Join sets the joined bit
// only: no scene plays (as on the PM64 tab)
enum { kPartyTtyd, kPartyPm64, kPartySpm, kPartyLuigi, kPartyTabs };

// a member's row: its name (shown: another's, e.g. Luigi's partner on his host's place), HP, max HP and rank (a TTYD
// partner not in the party: none). True: drawn
bool memberRow(int m, bool joinable, const char* shown = nullptr) {
  static const char* const kFields[PORT_PARTY_FIELDS] = {"HP", "Max HP", "Rank"};
  const bool joined = portPracticeMember(m, PORT_PARTY_HP) >= 0;
  if (!joined && !joinable) {
    return false;
  }
  ImGui::PushID(m);
  char name[64];
  ImGui::TextUnformatted(shown != nullptr ? shown
                         : m <= 7         ? portPracticePartyName(m, name, sizeof(name))
                                          : portMemberName(m));
  if (!joined) {
    ImGui::SameLine(ImGui::GetFontSize() * 7.f);
    if (ImGui::Button(portTrLabel("Join"))) {
      portPracticeMemberJoin(m);
    }
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portTr("Not joined"));
    ImGui::PopID();
    return true;
  }
  for (int f = 0; f < PORT_PARTY_FIELDS; f++) {
    int v = portPracticeMember(m, f);
    ImGui::SameLine(ImGui::GetFontSize() * (7.f + f * 8.f));
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * (f == PORT_PARTY_RANK ? 5.5f : 4.5f)); // ("Normal" whole)
    ImGui::PushID(f);
    if (f == PORT_PARTY_RANK) {
      static const char* const kRanks[] = {"Normal", "Super", "Ultra"};
      const char* names[3] = {portTr(kRanks[0]), portTr(kRanks[1]), portTr(kRanks[2])};
      if (ImGui::Combo(portTr(kFields[f]), &v, names, 3)) {
        portPracticeSetMember(m, f, v);
      }
    } else if (f == PORT_PARTY_MAX_HP && !portPracticeMemberMaxHpSettable(m)) {
      ImGui::BeginDisabled(); // (the rank's: shown, as the Party tab shows it)
      ImGui::InputInt(portTr(kFields[f]), &v, 0, 0, ImGuiInputTextFlags_ReadOnly);
      ImGui::EndDisabled();
    } else if (ImGui::InputInt(portTr(kFields[f]), &v, 0, 0, ImGuiInputTextFlags_EnterReturnsTrue) ||
               ImGui::IsItemDeactivatedAfterEdit()) {
      portPracticeSetMember(m, f, v);
    }
    ImGui::PopID();
  }
  ImGui::PopID();
  return true;
}

void partyTab(int tab) {
  bool any = false;
  if (tab == kPartyTtyd) {
    // (the partners themselves, always: no Luigi's partner's name in his host's place)
    for (int p = 1; p <= 7; p++) {
      char name[64];
      const int was = portMemberOwnLooks(1); // (her name, not the worn one's: msgdrv.c)
      portPracticePartyName(p, name, sizeof(name));
      portMemberOwnLooks(was);
      any |= memberRow(p, false, name);
    }
    if (!any) {
      ImGui::TextDisabled("%s", portTr("No partner has joined yet."));
    }
    return;
  }
  if (tab == kPartyLuigi) {
    for (int m = PORT_MEMBER_LUIGI_FIRST; m < PORT_MEMBER_COUNT; m++) {
      memberRow(m, true);
    }
    ImGui::TextDisabled("%s", portTr("Max HP follows the rank. Join brings in one who hasn't joined."));
    (void)any;
    return;
  }
  const int first = tab == kPartyPm64 ? PORT_MEMBER_PM64_FIRST : PORT_MEMBER_PIXL_FIRST;
  const int end = tab == kPartyPm64 ? PORT_MEMBER_PIXL_FIRST : PORT_MEMBER_LUIGI_FIRST;
  for (int m = first; m < end; m++) {
    memberRow(m, true);
  }
  if (tab == kPartyPm64 ? !portPm64PartnersActive() : !portSpmPixlPartyOn()) {
    ImGui::TextDisabled("%s", portTr("Their partners are off now: what is set here waits in the file."));
  }
  ImGui::TextDisabled("%s", portTr("Max HP follows the rank. Join brings in one who hasn't joined."));
}

void partySection(int) {
  if (const char* why = portPracticeEditRefusal()) { // online, a replay: no edits (port/include/port/practice_tools.h)
    ImGui::TextDisabled("%s", portTr(why));
    return;
  }
  static const char* const kTabNames[kPartyTabs] = {"TTYD", "PM64", "SPM", "Luigi"};
  const bool shown[kPartyTabs] = {true, portPm64Linked() != PM64_NONE, portSpmLinked() != 0,
                                  portLuigiPartnersSetting() > 0};
  // (the tabs shown, said when they change: a test reads them)
  static int sShownLogged = -1;
  const int shownBits = (shown[1] ? 2 : 0) | (shown[2] ? 4 : 0) | (shown[3] ? 8 : 0) | 1;
  if (shownBits != sShownLogged) {
    sShownLogged = shownBits;
    std::printf("[practice] party tabs: %s%s%s%s%s\n", "TTYD", shown[1] ? " PM64" : "", shown[2] ? " SPM" : "",
                shown[3] ? " Luigi" : "", shownBits == 1 ? " (no strip: no other game linked)" : "");
    std::fflush(stdout);
  }
  static int sTab = kPartyTtyd;
  if (!shown[sTab]) {
    sTab = kPartyTtyd;
  }
  if (shownBits == 1) {
    partyTab(kPartyTtyd);
    return;
  }
  const int asked = portPracticePartyTabTake(); // (a test's: practice partytab)
  if (!ImGui::BeginTabBar("##partygames")) {
    return;
  }
  for (int t = 0; t < kPartyTabs; t++) {
    if (!shown[t]) {
      continue;
    }
    const ImGuiTabItemFlags flags = asked == t ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
    if (ImGui::BeginTabItem(portTrLabel(kTabNames[t]), nullptr, flags)) {
      if (sTab != t) {
        sTab = t;
        std::printf("[practice] party tab: %s\n", kTabNames[t]);
        std::fflush(stdout);
      }
      partyTab(t);
      ImGui::EndTabItem();
    }
  }
  ImGui::EndTabBar();
}

// #4: the warp map, in the Start menu: the full page closes and the menu opens on it
void warpMapChoice() {
  ImGui::TextWrapped("%s", portTr("Every room on the Journal's map of the world: pick an area, then a room, then "
                                  "a way in. It opens in the Start menu, in the game's own windows."));
  const char* why = portWarpMapRefusal();
  ImGui::BeginDisabled(why != nullptr);
  if (ImGui::Button(portTrLabel("Open the warp map"))) {
    portWarpMapRequest();
    if (portSettingsPageIsOpen()) {
      portSettingsToggle(); // (closed: the menu opens on the map, or the Start menu under it shows it)
    }
  }
  ImGui::EndDisabled();
  if (why != nullptr) {
    ImGui::TextDisabled("%s", portTr(why));
  }
}

// #4: every room, found by its name, its area's or its id; or the map
void warpSection(int) {
  static int sMode; // 0 the list, 1 the map
  if (ImGui::RadioButton(portTrLabel("List##warpmode"), sMode == 0)) {
    sMode = 0;
  }
  ImGui::SameLine();
  if (ImGui::RadioButton(portTrLabel("Map##warpmode"), sMode == 1)) {
    sMode = 1;
  }
  if (sMode == 1) {
    warpMapChoice();
    return;
  }
  static char sFilter[48];
  static int sRoom = -1;
  static int sEntrance; // 0: the safe spawn
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
  ImGui::InputTextWithHint("##find", portTr("Search: area or room id"), sFilter, sizeof(sFilter));
  // the rooms the search finds, found again only when the search or the rooms' names change, and only those in the
  // list's view drawn (playtest2, "typing in the search lags the game": this list walked every room each frame)
  static std::string sFor;
  static std::vector<int> sFound;
  const std::string key = std::string(sFilter) + '\x1F' + std::to_string(portRoomWarpCount()) + '\x1F' +
                          (portRoomWarpCount() > 0 ? portRoomWarpArea(0) : "");
  if (key != sFor) {
    sFor = key;
    sFound.clear();
    std::string f(sFilter);
    std::transform(f.begin(), f.end(), f.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    for (int i = 0; i < portRoomWarpCount(); i++) {
      std::string low = std::string(portRoomWarpMap(i)) + "  " + portRoomWarpArea(i);
      std::transform(low.begin(), low.end(), low.begin(), [](unsigned char c) { return (char)std::tolower(c); });
      if (f.empty() || low.find(f) != std::string::npos) {
        sFound.push_back(i);
      }
    }
  }
  if (ImGui::BeginChild("##rooms", ImVec2(0.f, ImGui::GetFontSize() * 9.f), ImGuiChildFlags_Borders)) {
    ImGuiListClipper clip;
    clip.Begin(static_cast<int>(sFound.size()));
    while (clip.Step()) {
      for (int n = clip.DisplayStart; n < clip.DisplayEnd; n++) {
        const int i = sFound[n];
        char label[128];
        std::snprintf(label, sizeof(label), "%s  %s", portRoomWarpMap(i), portRoomWarpArea(i));
        ImGui::PushID(i);
        if (ImGui::Selectable(label, i == sRoom)) {
          sRoom = i;
          sEntrance = 0;
        }
        ImGui::PopID();
      }
    }
  }
  ImGui::EndChild();
  if (sRoom < 0 || sRoom >= portRoomWarpCount()) {
    ImGui::TextDisabled("%s", portTr("Pick a room."));
    return;
  }
  const char* entrances[32];
  const int n = portRoomWarpEntrances(portRoomWarpMap(sRoom), entrances, 32);
  const char* names[33];
  names[0] = portTr("Safe spawn (the room's start)");
  for (int i = 0; i < n; i++) {
    names[i + 1] = entrances[i];
  }
  if (sEntrance > n) {
    sEntrance = 0;
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
  ImGui::Combo("##entrance", &sEntrance, names, n + 1);
  portui::sameLineOrButton(portTrLabel("Warp"));
  if (ImGui::Button(portTrLabel("Warp"))) {
    portRoomWarpRequest(portRoomWarpMap(sRoom), sEntrance > 0 ? entrances[sEntrance - 1] : nullptr);
  }
  // why a warp can't go now, one reason (a mode's by name; in the field, online, a replay each its own line), shown
  // before Warp is pressed too: "Only in the field, and not online or in a replay." for all of them, or nothing,
  // read as "warp not working" (GitHub #79, #94)
  if (const char* why = portRoomWarpRefusal(); why != nullptr) {
    ImGui::TextDisabled("%s", portPracticeRefusalShown(why));
  }
  ImGui::TextDisabled("%s", portTr("A warp counts as practice: no achievements until a file is loaded."));
}

struct Register {
  Register() {
    portSettingsAddSection("Practice", "Battle badges", "Any badge, the bosses' too, given and worn at once.",
                           kInGame, badgeSection, "badge give wear battle boss enemy cheat practice");
    portSettingsAddSection("Practice", "Party",
                           "Each partner's HP, max HP and rank: each linked game's partners on its own tab.", kInGame,
                           partySection,
                           "partner party hp max rank edit cheat practice pm64 paper mario 64 spm pixl pixls join");
    portSettingsAddSection("Practice", "Warp to a room", nullptr, kInGame, warpSection,
                           "warp map room teleport any area practice travel");
  }
} sRegister;

} // namespace
