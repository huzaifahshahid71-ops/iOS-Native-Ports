// The Box Office (Lab "playbill"; port/include/port/playbill.h): the Start menu's Settings tab, Modes > Every day.
// Tickets to spend, the title worn, what to play next, this week's bill, every mode's rank and goals (the
// Playbill: a page each), and the counter: titles, gifts for the loaded save file, and what the modes add.
// All of it in the game's windows (pause forms: controller, keyboard, mouse and touch alike). The full settings
// page's section only says where it is. A notice at the top tells each payout as it comes (draw-only).
#include "port/playbill.h"
#include "port/community_goal.h"
#include "port/companion_menu.h"
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/view.h"
#include <imgui.h>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>

extern "C" int portPlaybillQuietTick(void); // (playbill_aurora.c)
extern "C" int portPlaybillMenuUp(void);    // (playbill_aurora.c: the Start menu is up)
extern "C" void portPlaybillStoryFrame(void); // (playbill_aurora.c: the adventure's chapter goals)
#if __has_include("port/results.h")
#include "port/results.h" // (the shared results screen pulls the pays: portResultsRewardSource)
#endif
#ifdef PORT_RESULTS_REWARD_SOURCE
#define PLAYBILL_RESULTS 1
#endif

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kSection = "Box Office";
constexpr const char* kSecondScreen = "Not on the second screen: use the game's Start menu.";

enum { kRowTitle = 1, kRowNext = 2, kRowWeek = 100, kRowMode = 200, kRowUnlock = 400, kRowGoal = 900 };

// --- the full settings page: where it is ---

void section(int) {
  ImGui::TextWrapped("%s", portTr("Every mode pays tickets for its goals, its ranks and this week's bill. Spend them "
                                  "at the Box Office in the Start menu: Settings, Modes, Daily."));
  ImGui::Text(portTr("Tickets: %d (%d earned in all)"), portPlaybillTickets(), portPlaybillTicketsEarned());
  ImGui::Text(portTr("The Playbill: %d%% complete"), portPlaybillPercent());
}

// --- a mode's page of the Playbill ---

int sPageMode;

int pageLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  auto line = [&](const std::string& text) {
    if (n < max) {
      std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", text.c_str());
    }
  };
  const char* id = portPlaybillModeId(sPageMode);
  char text[PORT_PAUSE_LINE];
  line(portTrGame(portPlaybillModeName(sPageMode))); // (whose page: the title says only "The Playbill")
  line(portTrGame(portPlaybillModePurpose(sPageMode)));
  const int rank = portPlaybillRankOf(id);
  std::snprintf(text, sizeof(text), portTrGame("Rank: %s (%d of 5)"),
                rank > 0 ? portTrGame(portPlaybillRankName(rank)) : portTrGame("none yet"), rank);
  line(text);
  if (rank < 5) {
    std::snprintf(text, sizeof(text), portTrGame("Next: %s"), portTrGame(portPlaybillRankName(rank + 1)));
    line(std::string("  ") + text);
  } else {
    std::snprintf(text, sizeof(text), portTrGame("Title earned: %s Superstar"), portTrGame(portPlaybillModeName(sPageMode)));
    line(std::string("  ") + text);
  }
  line("");
  std::snprintf(text, sizeof(text), portTrGame("Goals: %d of %d"), portPlaybillGoalsMet(id),
                portPlaybillGoalCount(id));
  line(text);
  for (int i = 0; i < portPlaybillGoalCount(id); i++) {
    const bool met = portPlaybillGoalMet(id, portPlaybillGoalKey(id, i)) != 0;
    std::snprintf(text, sizeof(text), "  %s %s  (%d)", met ? "*" : "-", portTrGame(portPlaybillGoalName(id, i)),
                  portPlaybillGoalTickets(id, i));
    line(text);
  }
  return n;
}

const char* pageHelp() { return "Each goal pays its tickets once. * met, - still to do."; }

const PortPauseInfo kPage = {"The Playbill", pageLines, nullptr, pageHelp, nullptr, nullptr, 0};

// --- the titles owned, in order: none, the Box Office's, then each mode's Superstar ---

int titlesOwned(std::string* out, int max) {
  int n = 0;
  if (n < max) {
    out[n++] = "";
  }
  for (int i = 0; i < portUnlockCount() && n < max; i++) {
    if (portUnlockKind(i) == PB_UNLOCK_TITLE && portUnlockOwned(portUnlockId(i))) {
      out[n++] = portUnlockId(i);
    }
  }
  for (int m = 0; m < portPlaybillModeCount() && n < max; m++) {
    std::string id = std::string("rank.") + portPlaybillModeId(m);
    if (portUnlockOwned(id.c_str())) {
      out[n++] = id;
    }
  }
  return n;
}

PortPauseRow heading(const char* text) {
  PortPauseRow h = portPauseRow(nullptr, nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING);
  std::snprintf(h.text, sizeof(h.text), "%s", text);
  return h;
}

int formRows(PortPauseRow* out, int max) {
  int n = 0;
  char text[64];
  auto add = [&](const PortPauseRow& r) {
    if (n < max) {
      out[n++] = r;
    }
  };
  std::snprintf(text, sizeof(text), portTrGame("Tickets: %d"), portPlaybillTickets());
  add(heading(text));

  PortPauseRow t = portPauseRow("Your title", "Left and right choose a title you own: it shows here and on "
                                "the results.", nullptr, kRowTitle);
  const char* worn = portPlaybillTitleName(portTrGame);
  std::snprintf(t.value, sizeof(t.value), "%s", worn[0] != '\0' ? worn : portTrGame("None"));
  add(t);

  const char *why = nullptr, *goal = nullptr;
  const int next = portPlaybillNext(&why, &goal);
  if (next >= 0) {
    PortPauseRow r = portPauseRow("Next up", nullptr, nullptr, kRowNext);
    std::snprintf(r.value, sizeof(r.value), "%s", portTrGame(portPlaybillModeName(next)));
    r.note = why; // (English, with its goal: the help box says it after A)
    add(r);
  }

  int acts[PB_WEEK_ACTS], played[PB_WEEK_ACTS];
  portPlaybillWeek(acts, played);
  std::snprintf(text, sizeof(text), portTrGame("This week's bill: +%d each, +%d for all three"),
                portPlaybillWeekBonus(), portPlaybillWeekFullHouse());
  add(heading(text));
  for (int i = 0; i < PB_WEEK_ACTS; i++) {
    PortPauseRow r = portPauseRow(portPlaybillModeName(acts[i]), "Finish one run, match or climb of it this week.",
                                  played[i] ? "Done" : "Not yet", kRowWeek + i);
    add(r);
  }
  // the weekend goal's board (community_goal.h: Experimental, opt-in; its own rows)
  n += portGoalBoxRows(out + n, max - n, kRowGoal);

  std::snprintf(text, sizeof(text), portTrGame("The Playbill: %d%% complete"), portPlaybillPercent());
  add(heading(text));
  for (int m = 0; m < portPlaybillModeCount(); m++) {
    const char* id = portPlaybillModeId(m);
    const int rank = portPlaybillRankOf(id);
    if (!portPlaybillModeOpen(m) && rank == 0 && portPlaybillGoalsMet(id) == 0) {
      continue; // (a mode switched off, or its Lab, and nothing earned in it: not offered; earned ranks stay listed)
    }
    PortPauseRow r = portPauseRow(portPlaybillModeName(m), portPlaybillModePurpose(m), nullptr, kRowMode + m);
    std::snprintf(r.value, sizeof(r.value), "%s  %d/%d",
                  rank > 0 ? portTrGame(portPlaybillRankName(rank)) : "-", portPlaybillGoalsMet(id),
                  portPlaybillGoalCount(id));
    add(r);
  }

  add(heading(portTrGame("At the counter")));
  for (int i = 0; i < portUnlockCount(); i++) {
    if (!portUnlockShown(i) || portUnlockCost(i) <= 0) {
      continue;
    }
    const char* id = portUnlockId(i);
    const bool owned = portUnlockOwned(id) != 0;
    const bool gift = portUnlockKind(i) == PB_UNLOCK_GIFT;
    unsigned flags = 0;
    PortPauseRow r = portPauseRow(portUnlockName(i), portUnlockNote(i), nullptr, kRowUnlock + i);
    if (const char* game = portUnlockGameName(i)) { // (an item: the game's own name for it)
      r.label = nullptr;
      std::snprintf(r.text, sizeof(r.text), "%s", game);
    }
    if (!owned) {
      std::snprintf(r.value, sizeof(r.value), portTrGame("%d tickets"), portUnlockCost(i));
      flags = portPlaybillTickets() >= portUnlockCost(i) ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM;
    } else if (gift) {
      const bool claimed = portUnlockClaimed(id) != 0;
      r.valueTr = claimed ? "In this file" : "Claim";
      flags = claimed ? PORT_PAUSE_ROW_DIM : PORT_PAUSE_ROW_CONFIRM;
    } else {
      r.valueTr = "Owned";
      flags = PORT_PAUSE_ROW_DIM;
    }
    r.flags = flags;
    add(r);
  }
  return n;
}

const char* stepTitle(int dir) {
  std::string owned[64];
  const int count = titlesOwned(owned, 64);
  const std::string now = portPlaybillTitle();
  int at = 0;
  for (int i = 0; i < count; i++) {
    if (owned[i] == now) {
      at = i;
    }
  }
  if (count <= 1) {
    return "No titles yet: buy one at the counter, or reach a mode's fifth rank.";
  }
  at = (at + (dir < 0 ? count - 1 : 1)) % count;
  portPlaybillWear(owned[at].c_str());
  std::printf("[playbill] title worn: '%s'\n", owned[at].c_str());
  std::fflush(stdout);
  return nullptr;
}

const char* formAct(int id, int dir) {
  if (id == kRowTitle) {
    return stepTitle(dir == 0 ? 1 : dir);
  }
  if (id >= kRowGoal && id < kRowGoal + PORT_GOAL_BOX_ROWS) {
    return portGoalBoxAct(id - kRowGoal, dir); // (community_goal.h)
  }
  if (dir != 0) {
    return nullptr;
  }
  if (id == kRowNext) {
    const char *why = nullptr, *goal = nullptr;
    const int next = portPlaybillNext(&why, &goal);
    if (next < 0) {
      return "Everything is done: well played!";
    }
    sPageMode = next;
    std::printf("[playbill] next up: %s (%s %s)\n", portPlaybillModeId(next), why, goal);
    std::fflush(stdout);
    portPauseInfoOpen(&kPage);
    return nullptr;
  }
  if (id >= kRowWeek && id < kRowWeek + PB_WEEK_ACTS) {
    int acts[PB_WEEK_ACTS], played[PB_WEEK_ACTS];
    portPlaybillWeek(acts, played);
    sPageMode = acts[id - kRowWeek];
    portPauseInfoOpen(&kPage);
    return nullptr;
  }
  if (id >= kRowMode && id < kRowMode + portPlaybillModeCount()) {
    sPageMode = id - kRowMode;
    std::printf("[playbill] page: %s\n", portPlaybillModeId(sPageMode));
    std::fflush(stdout);
    portPauseInfoOpen(&kPage);
    return nullptr;
  }
  if (id >= kRowUnlock && id < kRowUnlock + portUnlockCount()) {
    if (gPortCompanionMenu) {
      return kSecondScreen;
    }
    const int i = id - kRowUnlock;
    const char* uid = portUnlockId(i);
    const char* why = nullptr;
    if (!portUnlockOwned(uid)) {
      return portUnlockBuy(uid, &why) ? "Bought!" : why;
    }
    if (portUnlockKind(i) == PB_UNLOCK_GIFT) {
      return portUnlockClaim(uid, &why) ? "It's in this file now." : why;
    }
    return "You have it already.";
  }
  return nullptr;
}

const PortPauseForm kForm = {kTab, kSection, formRows, formAct, PORT_PAUSE_FORM_OWN};

// --- the notice: each payout told at the top for 3 s (none while the results screen shows them) ---

// the last pay the notice took (told, or left to the results screen)
std::atomic<unsigned> sSeen{0};

void watch(int) {
  static unsigned sShowing;
  static int sLeft;
  static char sText[160];
  if (!portLabOn("playbill")) {
    return;
  }
  portPlaybillStoryFrame();
  const int quiet = portPlaybillQuietTick();
  if (portPlaybillMenuUp() || portViewEditorActive()) {
    // (the notice waits for the Start menu to close: at the top it would cover the tabs; and for the map editor's,
    // whose panel drew over it: "ckets: A room made", J1 r60_mapedit)
    return;
  }
  if (sLeft <= 0) {
    PortPlaybillPay p[1];
    if (portPlaybillSerial() != sSeen && portPlaybillPaysSince(sSeen, p, 1) == 1) {
      sSeen = p[0].serial;
      if (quiet > 0) {
        return; // (the results screen tells it)
      }
      portPlaybillPayText(&p[0], portTrGame, sText, sizeof(sText));
      sShowing = sSeen;
      sLeft = 180;
    }
  }
  if (sLeft > 0) {
    sLeft--;
    portUiPostNotice("playbill-pay", PORT_UI_AT_TOP, PORT_UI_SOUND, sText);
  }
  (void)sShowing;
}

#ifdef PLAYBILL_RESULTS
// the results screen's mark at its portResultsBegin: the pays the notice hasn't told yet. A mode that pays as its
// run ends, a moment before its results begin (or in the same frame), still gets its Rewards rows that way.
unsigned resultsMark() {
  return sSeen.load();
}

// the results screen's Rewards rows: the pays since its mark, said there (and not again by the notice)
void resultsPull(unsigned since) {
  PortPlaybillPay p[12];
  const int n = portPlaybillPaysSince(since, p, 12);
  for (int i = 0; i < n; i++) {
    char line[160];
    // (the game's encoding as the notice's: portTr's UTF-8 lost every kanji the JP font lacks to '?')
    portResultsRewardMade(-1, portPlaybillPayText(&p[i], portTrGame, line, sizeof(line)));
  }
  if (n > 0) {
    portPlaybillQuiet(600);
  }
}
#endif

struct Register {
  Register() {
    portPlaybillHooks(); // (Your Troubles' events, the title worn online: common code's hooks)
#ifdef PLAYBILL_RESULTS
    portResultsRewardSource(resultsMark, resultsPull);
#endif
    portSettingsAddSection(kTab, kSection, nullptr, PORT_SETTING_CHANGES_SAVES, section,
                           "box office tickets playbill rewards goals ranks titles gifts shop unlocks week bill next");
    portPauseAddForm(&kForm);
    portSettingsAddOverlay(watch, nullptr);
  }
} sRegister;

} // namespace
