// The roguelike's run profile and the rest of a run (port/include/port/rogue_meta.h, docs/ROGUELIKE.md) on the Modes
// tab and in the Start menu's Settings tab: the medals and the unlocks they buy (R7), whether a run takes them, the
// Paper Mario 64 floors (R12); over the picture the run's coins and revives, a revive's notice and the medals a run
// earned when it ends.
#include "port/rogue.h"
#include "port/rogue_meta.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/pause_forms.h"
#include "port/playbill.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <imgui.h>
#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <dolphin/vi.h>
#include <string>

extern "C" void portShotRequestIn(const char* name, int frames); // port/src/aurora/shot_aurora.c
extern "C" int portBattleRingRect(float out[4]);                 // battle_menu_disp.c: the command ring as last drawn

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kSection = "Roguelike unlocks";
constexpr const char* kPm64Floors[3] = {"Off", "Some floors", "Every floor"};

// --- the settings page ---

void unlockSection(int inGame) {
  static std::string sMessage;
  (void)inGame;
  if (portRogueTickets()) {
    ImGui::TextWrapped("%s", portTr("Runs pay the Playbill's tickets (the Box Office): spend them here on unlocks for "
                                    "the runs to come. Medals are each run's score."));
    ImGui::Text(portTr("Tickets: %d"), portPlaybillTickets());
  } else {
    ImGui::TextWrapped("%s", portTr("Each run earns medals: one a floor, three a boss and more for a win (half on Easy, "
                                    "half as many again on Hard). Spend them here on unlocks for the runs to come."));
    ImGui::Text(portTr("Medals: %d (%d earned in all)"), portRogueMedals(), portRogueMedalsEarned());
  }
  if (ImGui::BeginTable("##rogue_unlocks", 3,
                        ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerH)) {
    ImGui::TableSetupColumn(portTr("Unlock"), ImGuiTableColumnFlags_WidthStretch, 4.0f);
    ImGui::TableSetupColumn(portTr("Cost"), ImGuiTableColumnFlags_WidthStretch, 1.0f);
    ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 1.2f);
    ImGui::TableHeadersRow();
    for (int u = 0; u < ROGUE_UNLOCKS; u++) {
      const int needs = portRogueUnlockNeeds(u);
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(portTr(portRogueUnlockName(u)));
      ImGui::TextDisabled("%s", portTr(portRogueUnlockNote(u)));
      ImGui::TableNextColumn();
      ImGui::Text(portTr(portRogueTickets() ? "%d tickets" : "%d medals"), portRogueUnlockCost(u));
      ImGui::TableNextColumn();
      if (portRogueUnlockOwned(u)) {
        ImGui::TextDisabled("%s", portTr("Unlocked"));
        continue;
      }
      const bool can = (needs < 0 || portRogueUnlockOwned(needs)) && portRogueWallet() >= portRogueUnlockCost(u);
      ImGui::BeginDisabled(!can);
      const std::string label = std::string(portTr("Buy")) + "##rogue_unlock" + std::to_string(u);
      if (ImGui::Button(label.c_str())) {
        const char* why = nullptr;
        sMessage = portRogueUnlockBuy(u, &why) ? portTr("Unlocked: the next run has it.") : portTr(why);
      }
      ImGui::EndDisabled();
    }
    ImGui::EndTable();
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

// --- the Start menu's form (port/include/port/pause_forms.h) ---

constexpr int kRowMedals = 100;

int unlockRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < ROGUE_UNLOCKS + 1) {
    return 0;
  }
  PortPauseRow h = portPauseRow(nullptr, nullptr, nullptr, kRowMedals, PORT_PAUSE_ROW_HEADING);
  std::snprintf(h.text, sizeof(h.text), portTrGame(portRogueTickets() ? "Tickets: %d" : "Medals: %d"), portRogueWallet());
  out[n++] = h;
  for (int u = 0; u < ROGUE_UNLOCKS; u++) {
    const int needs = portRogueUnlockNeeds(u);
    const bool owned = portRogueUnlockOwned(u) != 0;
    const bool can = (needs < 0 || portRogueUnlockOwned(needs)) && portRogueWallet() >= portRogueUnlockCost(u);
    PortPauseRow r = portPauseRow(portRogueUnlockName(u), portRogueUnlockNote(u), owned ? "Unlocked" : nullptr, u,
                                  owned ? 0u : can ? unsigned(PORT_PAUSE_ROW_CONFIRM) : unsigned(PORT_PAUSE_ROW_DIM));
    if (!owned) {
      std::snprintf(r.value, sizeof(r.value), portTrGame(portRogueTickets() ? "%d tickets" : "%d medals"),
                    portRogueUnlockCost(u));
    }
    out[n++] = r;
  }
  return n;
}

const char* unlockAct(int id, int dir) {
  const char* why = nullptr;
  if (dir != 0 || id < 0 || id >= ROGUE_UNLOCKS) {
    return nullptr;
  }
  if (portRogueUnlockOwned(id)) {
    return "Already unlocked.";
  }
  return portRogueUnlockBuy(id, &why) ? "Unlocked: the next run has it." : why;
}

const PortPauseForm kUnlockForm = {kTab, kSection, unlockRows, unlockAct};

// --- over the picture ---

// a notice at the top in the game's window (port/ui_kit.h: as the run's result card, rogue.cpp)
void card(const char* id, const char* gameText) {
  portUiPostNotice(id, PORT_UI_AT_TOP, PORT_UI_SOUND, gameText);
}

void hud(void*) {
  if (portRogueActive()) {
    // a box of its own under the run's floor and time (rogue.cpp's; port/mode_hud.h stacks them), only when it
    // has something the game's own HUD doesn't say: the revives left, a Paper Mario 64 floor. (It began with
    // "Coins: N" in small orange: the run's coins are the pouch's, the status bar's own counter beside it.)
    const int revives = portRogueRevives();
    if (revives > 0 || portRogueFloorPm64()) {
      portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
      if (revives > 0) {
        char line[96];
        std::snprintf(line, sizeof(line), portTr("Revives: %d"), revives);
        portModeHudRow(line, PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_SMALL);
      }
      if (portRogueFloorPm64()) {
        portModeHudRow(portTr("Paper Mario 64 floor"), PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_SMALL);
      }
    }
  }
  // a revive taken: 3 seconds of the game's frames (its retraces: a fast or slowed game keeps them as long in play;
  // the wall clock's let a test's fixed-frame stills miss it). $TTYD_SHOT_REVIVED=N[,M...]: stills "revived_N" N
  // frames after the revive, whenever in the run it falls
  const u32 now = VIGetRetraceCount();
  static int sRevivedSeen = -1;
  static u32 sRevivedAt;
  static bool sRevivedOn;
  const int revived = portRogueRevived();
  if (sRevivedSeen < 0) {
    sRevivedSeen = revived;
  }
  static u32 sRevivedPending; // (the revive's frame: the notice waits for the floor's battle to show)
  if (revived != sRevivedSeen) {
    sRevivedSeen = revived;
    sRevivedPending = now | 1u;
    sRevivedOn = false;
  }
  float ring[4];
  // (the floor again comes behind the battle's curtain: under it the notice was never seen. Its 3 seconds start
  // once the command ring shows, or after 20 seconds whatever shows)
  if (sRevivedPending != 0 && (portBattleRingRect(ring) || now - sRevivedPending > 20u * 60u)) {
    sRevivedPending = 0;
    sRevivedAt = now;
    sRevivedOn = true;
    for (const char* e = std::getenv("TTYD_SHOT_REVIVED"); e != nullptr && *e != '\0';) { // ("20,90": revived_20, ...)
      char* end = nullptr;
      const long n = std::strtol(e, &end, 10);
      if (end == e) {
        break;
      }
      char name[32];
      std::snprintf(name, sizeof(name), "revived_%ld", n);
      portShotRequestIn(name, static_cast<int>(n));
      e = *end == ',' ? end + 1 : end;
    }
  }
  if (sRevivedOn && now - sRevivedAt < 3u * 60u) {
    card("rogue-revived", portUiGameFormat("Revived! The floor again (%d revives left)", portRogueRevives()));
  }
  // (the medals a run earned: the results screen's score now, rogue_end_aurora.c)
}

struct Register {
  Register() {
    portSettingsDeclare("rogue_unlocks", 1, 0, 1);
    portSettingsDeclare("rogue_pm64", 0, 0, 2);
    portSettingsDeclare("rogue_encore", 0, 0, ROGUE_ENCORES);
    portSettingsAddSection(kTab, kSection, nullptr, PORT_SETTING_CHANGES_PLAY, unlockSection,
                           "roguelike rogue run unlocks medals profile revive badges coins choice events");
    portSettingsAddToggle(kTab, "Roguelike unlocks in runs",
                          "On: a run starts with the unlocks you bought. Off: without them, as "
                          "everyone's run of the same seed.",
                          PORT_SETTING_CHANGES_PLAY, "rogue_unlocks", "roguelike unlocks medals");
    portSettingsAddChoice(kTab, "Roguelike Paper Mario 64 floors",
                          "With your Paper Mario 64 ROM linked: floors with its enemies and "
                          "music, some of them or all.",
                          PORT_SETTING_CHANGES_PLAY, "rogue_pm64", kPm64Floors, 3,
                          "roguelike paper mario 64 pm64 floors enemies music rom");
    portSettingsAddSlider(kTab, "Roguelike encore",
                          "Harder runs above the difficulty, one rule more each: 1 more tough fights, 2 tougher foes, "
                          "3 the inns heal half, 4 dearer shops, 5 stronger bosses, 6 fewer coins, 7 picks of two, "
                          "8 no partner promised, 9 foes hit harder, 10 no inn before the last boss. Win a run at "
                          "the highest open (not on Easy) to open the next. 0: none.",
                          PORT_SETTING_CHANGES_PLAY, "rogue_encore", 0, ROGUE_ENCORES, "%d",
                          "roguelike encore ascension ladder harder levels");
    portPauseAddForm(&kUnlockForm);
    portModHostAddDraw(hud, nullptr);
  }
} sRegister;

} // namespace
