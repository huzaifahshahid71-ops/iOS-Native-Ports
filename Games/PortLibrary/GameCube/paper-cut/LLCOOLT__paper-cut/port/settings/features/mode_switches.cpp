// Modes shown (Modes tab, last): one row that opens a checklist of every mode, grouped
// as the Modes tab is (port/include/port/labs.h's PortModeInfo; settings_layout.cpp's kModes). Each tick is the mode's
// own on/off, as the 31 "Show <mode>" rows were (same keys: mode_on_<id>, or the Lab switch it shares): on by default
// (Remix and Curtain call keep their Labs' switches, off until turned on). Off, the mode leaves the Modes tab, the Start
// menu's Modes hub and its host's choices in the world (world_entrances_aurora.c); its progress stays. Not a rule of
// play (Console-accurate mode leaves them be); online, the host's go (mode_on_, port/include/port/online_local.h).
// The full page: a section with the checklist; the Start menu: the Modes tab's Shown page, a form.
// 0.6.0: the list is grouped as the Modes tab's strip is (Party, Battles, Runs, Story, Daily: mode_pages.cpp's
// table), and the same switch is set where a mode is met: "Hide this mode" on its own page and "Hide..." at its
// host in the world (portModeShownSet below: one setter for all three).
#include "../settings_ui.h"
#include "port/labs.h"
#include "port/modes_hub.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"

#include <imgui.h>

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

constexpr const char* kLabel = "Modes shown";
constexpr const char* kNote = "Which modes the Modes tab lists, each with its place in the world. A mode left out keeps "
                              "what you've done in it.";
// the Modes tab's strip pages, in its order (mode_pages.cpp); a mode on none (Remix and the editors: their rows
// are in Settings) goes last, under kElsewhere
const char* const kGroups[] = {"Party", "Battles", "Runs", "Story", "Daily"};
constexpr const char* kElsewhere = "In Settings";

const char* groupOf(const PortModeInfo* m) {
  return portModeStripPage(m->id);
}

// every mode by its group, in the tab's order: a group's heading (mode -1) before its modes
struct Line {
  const char* group;
  int mode;
};
std::vector<Line> lines() {
  std::vector<Line> out;
  std::vector<bool> placed(size_t(portModeCount()), false);
  auto add = [&](const char* group, const char* heading) {
    bool headed = false;
    for (int i = 0; i < portModeCount(); i++) {
      const PortModeInfo* m = portModeAt(i);
      if (m == nullptr || placed[size_t(i)]) {
        continue;
      }
      const char* g = groupOf(m);
      if (group != nullptr && (g == nullptr || std::strcmp(g, group) != 0)) {
        continue;
      }
      if (!headed) {
        out.push_back({heading, -1});
        headed = true;
      }
      placed[size_t(i)] = true;
      out.push_back({heading, i});
    }
  };
  for (const char* g : kGroups) {
    add(g, g);
  }
  add(nullptr, kElsewhere); // (the rest)
  return out;
}

int value(const PortModeInfo* m) {
  const int* v = portSettingsFind(m->key);
  return v != nullptr ? *v : 0;
}

// host: the world host that asked (portModeShownSet), or nullptr
void set(const PortModeInfo* m, int on, const char* host = nullptr) {
  if (int* v = portSettingsFind(m->key)) {
    *v = on;
    std::printf("[modes shown] %s: %s\n", m->label, on ? "on" : "off");
    if (host != nullptr) {
      std::printf("[s3] modes: host %s %s %s\n", host, on ? "shows" : "hides", m->id);
    } else {
      std::printf("[s3] modes: %s %s\n", on ? "show" : "hide", m->id);
    }
    std::fflush(stdout);
    portSettingsApply();
    portSettingsSave();
  }
}

// the full page: the checklist, a tick each, under its group's name
void checklist(int inGame) {
  (void)inGame;
  for (const Line& l : lines()) {
    if (l.mode < 0) {
      portui::dottedHeading(portTr(l.group));
      continue;
    }
    const PortModeInfo* m = portModeAt(l.mode);
    bool on = value(m) != 0;
    const std::string id = std::string(portTr(m->label)) + "##modes_shown_" + m->id;
    if (ImGui::Checkbox(id.c_str(), &on)) {
      set(m, on ? 1 : 0);
    }
  }
}

// the Start menu: a heading per group, a row per mode (On / Off; A, left or right flips it)
int rows(PortPauseRow* out, int max) {
  int n = 0;
  for (const Line& l : lines()) {
    if (n >= max) {
      break;
    }
    if (l.mode < 0) {
      out[n] = portPauseRow(l.group, nullptr, nullptr, 1000 + n, PORT_PAUSE_ROW_HEADING);
      n++;
      continue;
    }
    const PortModeInfo* m = portModeAt(l.mode);
    out[n++] = portPauseRow(m->label, kNote, value(m) != 0 ? "On" : "Off", l.mode + 1);
  }
  return n;
}

const char* act(int id, int dir) {
  (void)dir;
  const PortModeInfo* m = id >= 1 && id <= portModeCount() ? portModeAt(id - 1) : nullptr;
  if (m != nullptr) {
    set(m, value(m) != 0 ? 0 : 1);
  }
  return nullptr;
}

const PortPauseForm kForm = {"Modes", kLabel, rows, act, 0};

struct Register {
  Register() {
    std::string keywords = "mode modes on off hide show shown list world host checklist";
    for (int i = 0; i < portModeCount(); i++) {
      if (const PortModeInfo* m = portModeAt(i)) {
        portSettingsDeclare(m->key, m->own ? 1 : 0, 0, 1);
        keywords += std::string(" ") + m->label;
      }
    }
    static std::string sKeywords;
    sKeywords = keywords;
    portSettingsAddSection("Modes", kLabel, kNote, 0, checklist, sKeywords.c_str());
    portPauseAddForm(&kForm);
  }
} sRegister;

} // namespace

extern "C" int portModeShownSet(const char* id, int on, const char* host) {
  for (int i = 0; id != nullptr && i < portModeCount(); i++) {
    const PortModeInfo* m = portModeAt(i);
    if (m != nullptr && std::strcmp(m->id, id) == 0) {
      if (portSettingsFind(m->key) == nullptr) {
        return 0;
      }
      set(m, on != 0 ? 1 : 0, host);
      return 1;
    }
  }
  return 0;
}
