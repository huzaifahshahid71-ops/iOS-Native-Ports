// Finding features (port/include/port/discover.h): Things to try, a page of the Start menu's Settings tab
// (General) and the same list on the full page and the launcher's Settings tab, and the ready notices' own switch.
// Each feature ready and not yet used is a row: its name (the row it opens on, already translated), its line in the
// help box, and A (a click or a tap) is Show me: the Start menu goes to that row (portPauseSettingsGoTo). The ones
// not ready yet follow, dimmed, the help box saying what each needs.
#include "port/button_markup.h"
#include "port/discover.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/settings_search.h"
#include "port/tr.h"

#include <imgui.h>

#include <cstdio>
#include <cstring>
#include <vector>

namespace {

constexpr const char* kNote = "Paper Cut's features you haven't tried yet, each with where it is. A row's A goes there.";
constexpr const char* kNoticeNote =
    "When a feature becomes ready (a game linked, a story point), one line at the top of the picture says where it is.";

constexpr int kAgain = 1000; // the "Show these again" row's id

// the order shown: ready and new, ready and looked at, then not ready yet (every entry not used: as many as the
// registry has, 90 and more, so no fixed array; a fixed 64 overran the stack once more were left unused)
// the row's name as shown: a "Panel/Row" label's Row
const char* shownLabel(const PortDiscoverInfo* f) {
  const char* slash = std::strchr(f->label, '/');
  return slash != nullptr ? slash + 1 : f->label;
}

std::vector<int> order() {
  std::vector<int> out;
  out.reserve(static_cast<size_t>(portDiscoverCount()));
  for (int pass = 0; pass < 3; pass++) {
    for (int i = 0; i < portDiscoverCount(); i++) {
      if (portDiscoverIsUsed(i)) {
        continue;
      }
      const int ready = portDiscoverIsReady(i), looked = portDiscoverIsLooked(i);
      if ((pass == 0 && ready && !looked) || (pass == 1 && ready && looked) || (pass == 2 && !ready)) {
        // one row a place: two features shown by the same row's name (a linked Paper Mario 64 and its Super Blocks,
        // both "Everything Paper Mario 64") listed it twice; the later one shows once the first is tried
        const char* name = shownLabel(portDiscoverAt(i));
        bool dup = false;
        for (const int j : out) {
          dup = dup || std::strcmp(shownLabel(portDiscoverAt(j)), name) == 0;
        }
        if (!dup) {
          out.push_back(i);
        }
      }
    }
  }
  return out;
}

int formRows(PortPauseRow* out, int max) {
  const std::vector<int> idx = order();
  const int n = static_cast<int>(idx.size());
  int count = 0;
  for (int k = 0; k < n && count < max - 1; k++) {
    const PortDiscoverInfo* f = portDiscoverAt(idx[k]);
    const int ready = portDiscoverIsReady(idx[k]);
    out[count++] = portPauseRow(shownLabel(f), ready || f->needs == nullptr ? f->line : f->needs,
                                ready ? (portDiscoverIsLooked(idx[k]) ? "Seen" : "New") : "Not yet", idx[k],
                                ready ? 0u : (unsigned)PORT_PAUSE_ROW_DIM);
  }
  if (count < max) {
    out[count++] = portPauseRow("Show these again", "Every feature shows here and in its notice again.", nullptr,
                                kAgain, PORT_PAUSE_ROW_CONFIRM);
  }
  return count;
}

const char* formAct(int id, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (id == kAgain) {
    portDiscoverReset();
    return "Every feature shows here and in its notice again.";
  }
  const PortDiscoverInfo* f = portDiscoverAt(id);
  if (f == nullptr) {
    return nullptr;
  }
  if (!portDiscoverIsReady(id)) {
    return f->needs; // (its row says what it waits for)
  }
  std::printf("[discover] show me %s: %s on %s\n", f->id, f->label, f->tab);
  std::fflush(stdout);
  portDiscoverLooked(f->id);
  portPauseSettingsGoTo(f->tab, f->label);
  return nullptr;
}

// (its rows are this device's own, discover.txt: online and in replays the Start menu shows one dimmed row instead)
const PortPauseForm kForm = {"General", "Things to try", formRows, formAct, PORT_PAUSE_FORM_OWN};

// the full page's and the launcher's copy: the same rows, Show me finding the row by its label
void section(int inGame) {
  (void)inGame;
  const std::vector<int> idx = order();
  const int n = static_cast<int>(idx.size());
  for (int k = 0; k < n; k++) {
    const PortDiscoverInfo* f = portDiscoverAt(idx[k]);
    const int ready = portDiscoverIsReady(idx[k]);
    ImGui::PushID(idx[k]);
    if (ready) {
      ImGui::TextWrapped("%s", portButtonsUi(portTr(f->line))); // ({Z}, {SWAP}: the page's own button icons)
      if (ImGui::SmallButton(portTr("Show me"))) {
        std::printf("[discover] show me %s on the page: %s\n", f->id, f->label);
        std::fflush(stdout);
        portDiscoverLooked(f->id);
        portSettingsShowSearch(shownLabel(f));
      }
    } else {
      ImGui::TextDisabled("%s", portTr(shownLabel(f)));
      ImGui::SameLine();
      ImGui::TextDisabled("%s", portTr(f->needs != nullptr ? f->needs : f->line));
    }
    ImGui::PopID();
  }
  if (ImGui::SmallButton(portTr("Show these again"))) {
    portDiscoverReset();
  }
}

const bool sAdded = [] {
  portSettingsDeclare("discover_notices", 1, 0, 1);
  portSettingsAddToggle("General", "Feature notices", kNoticeNote, 0, "discover_notices",
                        "feature notice ready new linked unlocked tip hint discover");
  portSettingsAddSection("General", "Things to try", kNote, 0, section,
                         "things to try features new unused discover show me where find help");
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace

// the settings side's own checks (polled about every second, port/src/common/discover_pc.c): none yet beyond the
// registry's own; a feature here can call portDiscoverReady from its own state
extern "C" void portDiscoverPoll(void) {
}
