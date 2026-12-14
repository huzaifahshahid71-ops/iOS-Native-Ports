// Handheld gaming PCs (port/include/port/handheld_pc.h): which one this is, its first start's settings, and
// Display > Handheld setup, which puts them back (shown only on one).
#include "port/handheld_pc.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"

#include <imgui.h>

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace {

// Each one by a word in the firmware's names (maker, model, family, version), the most particular first; its screen's
// shape (Aspect ratio's choice: 2 16:9, 3 16:10) and its text size (Text size's percent: the Steam Deck's 115 on a
// 7-inch screen, 110 on 8 inches and more).
struct Model {
  const char* maker; // (also in the names, or nullptr: any)
  const char* word;
  const char* name;
  int aspect;
  int text;
};
constexpr Model kModels[] = {
    {"ASUS", "ROG Xbox Ally X", "ROG Xbox Ally X", 2, 115}, // (7", 1920x1080)
    {"ASUS", "ROG Xbox Ally", "ROG Xbox Ally", 2, 115},
    {"ASUS", "ROG Ally X", "ROG Ally X", 2, 115},
    {"ASUS", "ROG Ally", "ROG Ally", 2, 115},
    {"LENOVO", "Legion Go S", "Legion Go S", 3, 110}, // (8", 1920x1200)
    {"LENOVO", "Legion Go", "Legion Go", 3, 110},     // (8.8", 2560x1600)
    {"Micro-Star", "Claw A1M", "MSI Claw", 2, 115},   // (7", 1920x1080)
    {"Micro-Star", "Claw", "MSI Claw", 3, 110},       // (the Claw 7 and 8 AI+: 1920x1200)
    {"AYA", "AIR", "AYANEO Air", 2, 115},             // (5.5" to 7", 1920x1080)
    {"AYA", "FLIP", "AYANEO Flip", 2, 115},
    {"AYA", "SLIDE", "AYANEO Slide", 2, 115},
    {"AYA", "AYANEO", "AYANEO", 3, 110}, // (the AYANEO 2, Kun, Geek: 1920x1200 and up)
    {"AYA", "AYA NEO", "AYANEO", 3, 110},
};

bool has(const std::string& hay, const char* word) {
  const size_t n = std::strlen(word);
  for (size_t i = 0; i + n <= hay.size(); i++) {
    size_t k = 0;
    while (k < n && std::tolower(static_cast<unsigned char>(hay[i + k])) ==
                        std::tolower(static_cast<unsigned char>(word[k]))) {
      k++;
    }
    if (k == n) {
      return true;
    }
  }
  return false;
}

// the firmware's names for this machine, in one line
std::string firmwareNames() {
  std::string out;
#ifdef _WIN32
  static const char* const kValues[] = {"SystemManufacturer", "SystemProductName", "SystemFamily", "SystemVersion",
                                        "BaseBoardManufacturer"};
  for (const char* value : kValues) {
    char text[256];
    DWORD size = sizeof(text);
    if (RegGetValueA(HKEY_LOCAL_MACHINE, "HARDWARE\\DESCRIPTION\\System\\BIOS", value, RRF_RT_REG_SZ, nullptr, text,
                     &size) == ERROR_SUCCESS) {
      out += text;
      out += ' ';
    }
  }
#elif defined(__linux__) && !defined(__ANDROID__)
  static const char* const kFiles[] = {"sys_vendor", "product_name", "product_family", "product_version",
                                       "board_vendor"};
  for (const char* file : kFiles) {
    std::ifstream in(std::string("/sys/devices/virtual/dmi/id/") + file);
    std::string line;
    if (std::getline(in, line)) {
      out += line;
      out += ' ';
    }
  }
#endif
  return out;
}

const Model* model() {
  static const Model* sModel = [] () -> const Model* {
    if (const char* test = std::getenv("TTYD_HANDHELD_PC")) {
      for (const Model& m : kModels) {
        if (std::strcmp(test, m.name) == 0) {
          return &m;
        }
      }
      return nullptr; // ("0", or a name not listed: none)
    }
    const std::string names = firmwareNames();
    for (const Model& m : kModels) {
      if ((m.maker == nullptr || has(names, m.maker)) && has(names, m.word)) {
        return &m;
      }
    }
    return nullptr;
  }();
  return sModel;
}

// put the first start's settings back (the row's A, its button)
void apply() {
  char profile[256];
  if (!portHandheldPcProfile(profile, sizeof(profile))) {
    return;
  }
  for (char* line = std::strtok(profile, "\n"); line != nullptr; line = std::strtok(nullptr, "\n")) {
    char* eq = std::strchr(line, '=');
    if (eq != nullptr) {
      *eq = '\0';
      portSettingsSetKey(line, eq + 1);
    }
  }
  portSettingsApply();
  portSettingsSave();
  std::printf("[handheld] %s: its settings put back\n", model()->name);
  std::fflush(stdout);
}

constexpr const char* kLabel = "Handheld setup";
constexpr const char* kNote = "This handheld's own settings, as on its first start: full screen in its screen's shape, "
                              "larger text, its buttons, Battery saver on battery.";
constexpr const char* kDone = "Done: this handheld's settings are on.";

int formRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Use its settings", kNote, nullptr, 0, PORT_PAUSE_ROW_CONFIRM);
  std::snprintf(out[0].value, sizeof(out[0].value), "%s", model()->name);
  return 1;
}

const char* formAct(int id, int dir) {
  if (id != 0 || dir != 0) {
    return nullptr;
  }
  apply();
  return kDone;
}

const PortPauseForm kForm = {"Display", kLabel, formRows, formAct, PORT_PAUSE_FORM_OWN};

void section(int inGame) {
  (void)inGame;
  ImGui::TextDisabled("%s", model()->name);
  ImGui::SameLine();
  if (ImGui::SmallButton(portTrLabel("Use its settings##handheld"))) {
    apply();
  }
}

const bool sAdded = [] {
  if (model() == nullptr) {
    return false; // (no row anywhere else)
  }
  portSettingsAddSection("Display", kLabel, kNote, 0, section,
                         "handheld rog ally legion go msi claw ayaneo portable screen battery buttons first start");
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace

extern "C" const char* portHandheldPcName(void) {
  const Model* m = model();
  return m != nullptr ? m->name : nullptr;
}

extern "C" int portHandheldPcProfile(char* out, int size) {
  const Model* m = model();
  if (out == nullptr || size <= 0) {
    return 0;
  }
  out[0] = '\0';
  if (m == nullptr) {
    return 0;
  }
  // (button_prompts 2: Xbox's; battery_saver 1: on battery)
  std::snprintf(out, static_cast<size_t>(size),
                "fullscreen=1\nwidescreen=1\naspect_ratio=%d\nwide_hud=1\ntext_scale=%d\nbutton_prompts=2\n"
                "battery_saver=1\n",
                m->aspect, m->text);
  return 1;
}
