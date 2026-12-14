// The randomizer's finds and seeds (port/include/port/rando_seeds.h) on the Randomizer tab: Importance colours'
// switch, and Seeds you've played (the list, Play again, Copy code), with its Start menu form.
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/rando_seeds.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../../archipelago/ttyd_rando.h"
#include "../settings_ui.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <cstdio>
#include <cstring>
#include <string>

namespace {

constexpr const char* kTab = "Randomizer";

// the seed's own text in a permalink ("PC1-<code>-<seed>")
std::string seedOf(const char* link) {
  const char* dash = std::strchr(link + (std::strncmp(link, "PC1-", 4) == 0 ? 4 : 0), '-');
  return dash != nullptr ? std::string(dash + 1) : std::string(link);
}

std::string playTime(int seconds) {
  char t[32];
  std::snprintf(t, sizeof(t), "%d:%02d", seconds / 3600, seconds / 60 % 60);
  return t;
}

// how far: "Finished", else the chapters done and the Crystal Stars (menu language)
std::string howFar(const PortRandoPlayed& p) {
  if (p.finished) {
    return portTr("Finished");
  }
  return portTrf("%d chapters done, %d Crystal Stars", p.chapters, p.stars);
}

std::string sSaid; // the last Play again's or Copy code's answer

const char* playAgain(const PortRandoPlayed& p) {
  const char* why = portRandoApplyPermalink(p.link);
  if (why != nullptr) {
    return why;
  }
  PortRandoSettings* s = portRandoSettings(portSettingsUserPath());
  s->enabled = 1;
  portRandoSaveSettings();
  return p.open ? "Its settings are in place: start a new file to play it again."
                : "Its settings are in place: it plays from the next start.";
}

void section(int) {
  if (!portLabOn("seeds_played")) {
    return;
  }
  const int n = portRandoPlayedCount();
  if (n == 0) {
    portui::hint("None yet: a save file played on a seed is kept here, with how far it got and its time.");
    return;
  }
  static int sShown = 10;
  for (int i = 0; i < n && i < sShown; i++) {
    PortRandoPlayed p;
    if (!portRandoPlayedAt(i, &p)) {
      break;
    }
    ImGui::PushID(i);
    ImGui::Separator();
    ImGui::Text("%s  %s", p.first, seedOf(p.link).c_str());
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portTr(p.open ? "Open world" : "Classic"));
    if (p.slot > 0) {
      ImGui::SameLine();
      ImGui::TextDisabled(portTr("File %d"), p.slot);
    }
    ImGui::TextWrapped(portTr("%s; played %s"), howFar(p).c_str(), playTime(p.seconds).c_str());
    if (ImGui::Button(portTrLabel("Play again"))) {
      sSaid = portTr(playAgain(p));
    }
    portui::sameLineOrButton(portTrLabel("Copy code"));
    if (ImGui::Button(portTrLabel("Copy code"))) {
      SDL_SetClipboardText(p.link);
      sSaid = portTrf("Copied: %s", p.link);
    }
    ImGui::PopID();
  }
  if (n > sShown && ImGui::Button(portTrLabel("Show more"))) {
    sShown += 10;
  }
  if (!sSaid.empty()) {
    ImGui::TextWrapped("%s", sSaid.c_str());
  }
}

// --- the Start menu's form: the newest seeds, A twice plays one again ---

constexpr int kRows = 6;

// each seed row's help: the day it was first played (no room on the row), then what A does. Kept here: a row's note
// is a pointer, read while the row is shown (in the menu language already: the help box shows it as it is)
char sNotes[kRows][320];

int rows(PortPauseRow* out, int max) {
  int count = 0;
  if (!portLabOn("seeds_played") || max < 2) {
    return 0;
  }
  // its heading over its rows (its own panel then, as the Archipelago page's: its rows on the right page)
  out[count++] = portPauseRow("Seeds you've played", nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING);
  const int n = portRandoPlayedCount();
  if (n == 0) {
    out[count++] = portPauseRow("None yet", "A save file played on a seed is kept here.", nullptr, 0, PORT_PAUSE_ROW_DIM);
    return count;
  }
  for (int i = 0; i < n && i < kRows && count < max; i++) {
    PortRandoPlayed p;
    if (!portRandoPlayedAt(i, &p)) {
      break;
    }
    std::snprintf(sNotes[i], sizeof(sNotes[i]), "%s",
                  portTrf("First played %s. Press {A} twice to put this seed's settings in place and play it again; "
                          "the Permalink row then shows its code to share.",
                          p.first));
    PortPauseRow r = portPauseRow(nullptr, sNotes[i], nullptr, 1 + i, PORT_PAUSE_ROW_CONFIRM);
    // one line: "Seed FRL4H7CVXH" and "Ch 3/8, 2:41" (the date wrapped the row onto two lines)
    std::snprintf(r.text, sizeof(r.text), portTrGame("Seed %s"), seedOf(p.link).substr(0, 24).c_str());
    if (p.finished) {
      r.valueTr = "Finished";
    } else {
      std::snprintf(r.value, sizeof(r.value), portTrGame("Ch %d/8, %s"), p.chapters, playTime(p.seconds).c_str());
    }
    out[count++] = r;
  }
  return count;
}

const char* act(int id, int dir) {
  PortRandoPlayed p;
  if (dir != 0 || id < 1 || !portRandoPlayedAt(id - 1, &p)) {
    return nullptr;
  }
  return playAgain(p);
}

const PortPauseForm kForm = {kTab, "Seeds you've played", rows, act, PORT_PAUSE_FORM_OWN};

const bool sAdded = [] {
  portSettingsDeclare("rando_importance", 1, 0, 1);
  portSettingsAddToggle(kTab, "Importance colours",
                        "A randomizer find's notice says, in words and its colour, what it means for the seed: needed "
                        "to win, useful, or filler, as Archipelago colours them.",
                        0, "rando_importance",
                        "randomizer importance progression useful filler trap colour color notice find archipelago");
  portSettingsAddSection(kTab, "Seeds you've played",
                         "Every save file played on a seed: the day, its settings, how far it got and its time.", 0,
                         section, "randomizer seeds played history permalink again share code");
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace
