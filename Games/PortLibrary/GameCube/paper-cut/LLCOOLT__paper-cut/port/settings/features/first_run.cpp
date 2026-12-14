// The launcher's first-run step (Settings Plan 2, G4; port/settings/launcher_first_run.h): "Before you play" on a
// new install's first start, before "How do you want to play?". Four settings that make the game readable and
// comfortable from the first screen: Menu language, Large text (the text size), Captions for sounds and Less
// flashing, each the setting itself (its key, its choices), changed with < and > or its value's button (A, Return,
// a click or a tap: the next value). Next (or the way back) goes on to the presets. And General > Set up again:
// the step and the presets once more (the launcher's button at once; the game's on the launcher's next opening).
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../launcher_first_run.h"
#include "../launcher_look.h"
#include "../settings_ui.h" // (gPortLauncherShown)

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

bool sStepDone = false; // the step answered this run (Set up again in the launcher: asked once more)
int* sAgain; // first_run_again: Set up again asked for (saved, so the game's button reaches the next launcher)

int* again() {
  if (sAgain == nullptr) {
    sAgain = portSettingsDeclare("first_run_again", 0, 0, 1);
  }
  return sAgain;
}

// the step's rows: each a setting's own row by its label on the settings page (its tab's English name and label)
struct StepRow {
  const char* label; // the row's name here (English)
  const char* page;  // the setting's label on the settings page
};
constexpr StepRow kRows[] = {
    {"Menu language", "Menu language"},
    {"Large text", "Large text"},
    {"Captions for sounds", "Captions for sounds"},
    {"Less flashing", "Less flashing"},
};
constexpr int kRowCount = static_cast<int>(sizeof(kRows) / sizeof(kRows[0]));

bool control(const char* label, PortSettingsControl* out) {
  static PortSettingsControl all[1024];
  const int n = portSettingsControls(all, 1024);
  for (int i = 0; i < n; i++) {
    if (all[i].label != nullptr && std::strcmp(all[i].label, label) == 0 && all[i].value != nullptr &&
        (all[i].kind == 0 || all[i].kind == 1)) {
      *out = all[i];
      return true;
    }
  }
  return false;
}

// the next (dir 1) or last (-1) value, past any this build can't use (the menu language's Japanese outside the JP
// release), as the Start menu steps a choice
void step(const PortSettingsControl& c, int dir) {
  const char* why = nullptr;
  const int maxOk = c.kind == 1 ? portSettingChoiceMax(c.value, &why) : -1;
  const int count = maxOk >= 0 && maxOk < c.count - 1 ? maxOk + 1 : c.count;
  if (count <= 0) {
    return;
  }
  int v = *c.value, tries = count;
  do {
    v = (v + dir + count) % count;
  } while (--tries > 0 && v != *c.value && portSettingChoiceOff(c.value, v) != nullptr);
  *c.value = v;
  portSettingsApply();
  portSettingsSave();
  std::printf("[first-run] %s: %s\n", c.label, c.choices != nullptr && v >= 0 && v < c.count ? c.choices[v] : "?");
  std::fflush(stdout);
}

const char* valueName(const PortSettingsControl& c) {
  const int v = *c.value;
  return c.choices != nullptr && v >= 0 && v < c.count ? portTr(c.choices[v]) : "?";
}

// --- General > Set up again ---

const char* sSaid = nullptr;
constexpr const char kNote[] = "The launcher asks again: the menu language, text size, captions and less flashing, "
                               "then how you want to play. Your settings stay until you change them.";

void section(int inGame) {
  if (ImGui::Button(portTrLabel("Set up again##first_run_again"))) {
    *again() = 1;
    portSettingsSave();
    std::printf("[first-run] set up again (%s)\n", inGame ? "from the game" : "the launcher");
    std::fflush(stdout);
    sSaid = inGame ? "The launcher asks again the next time it opens." : nullptr;
    if (!inGame) {
      sStepDone = false; // (the launcher's own: the step at once, then the presets)
    }
  }
  if (sSaid != nullptr) {
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portTr(sSaid));
  }
}

int rows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Set up again", kNote, nullptr, 1);
  return 1;
}

const char* act(int id, int dir) {
  if (id == 1 && dir == 0) {
    *again() = 1;
    portSettingsSave();
    std::printf("[first-run] set up again (the Start menu)\n");
    std::fflush(stdout);
    return "The launcher asks again the next time it opens.";
  }
  return nullptr;
}

const PortPauseForm kForm = {"General", "Set up again", rows, act};

const bool sAdded = [] {
  again();
  portSettingsAddSection("General", "Set up again", kNote, 0, section,
                         "set up again first run start setup language text size captions flashing presets "
                         "wizard welcome onboarding");
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace

bool portFirstRunAgain() {
  return *again() != 0;
}

void portFirstRunAgainDone() {
  if (*again() != 0) {
    *again() = 0;
    portSettingsSave();
  }
}

bool portFirstRunStepDue() {
  if (sStepDone) {
    return false;
  }
  if (const char* force = SDL_getenv("TTYD_FIRST_RUN")) {
    return std::atoi(force) != 0;
  }
  // (a test of the presets alone: their own page first, as before the step came)
  return SDL_getenv("TTYD_PRESET_PICKER_CHOOSE") == nullptr && SDL_getenv("TTYD_PRESET_PICKER_MORE") == nullptr &&
         SDL_getenv("TTYD_PRESET_PICKER_PM64") == nullptr;
}

bool portFirstRunStepDraw(float scale, bool back, float time) {
  static bool sFocus = true;
  if (sStepDone) {
    return true;
  }
  // the page's paper card (as the presets' page: launcherPanel behind a child window)
  ImVec2 size = ImGui::GetContentRegionAvail();
  size.y -= 8.f * scale;
  const ImVec2 at = ImGui::GetCursorScreenPos();
  launcherPanel(ImGui::GetWindowDrawList(), at, ImVec2(at.x + size.x, at.y + size.y), scale);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24.f * scale, 20.f * scale));
  ImGui::BeginChild("first_run", size, ImGuiChildFlags_AlwaysUseWindowPadding);
  ImGui::PopStyleVar();
  launcherHeading(portTr("Before you play"), scale);
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("Make the game easy to read and comfortable. Change these any time in Settings."));
  ImGui::PopStyleColor();
  ImGui::Dummy(ImVec2(0, 8.f * scale));
  // the rows: the name at the left, < value > at the right (under the name where a cell is narrow); two columns on
  // a wide page (a phone held sideways: all four rows and Next in view, nothing to scroll)
  const float pageW = ImGui::GetContentRegionAvail().x;
  const float x0 = ImGui::GetCursorPosX();
  const int cols = pageW >= 860.f * scale ? 2 : 1;
  const float colGap = 28.f * scale;
  const float rowW = cols == 2 ? (pageW - colGap) * 0.5f : pageW;
  const bool narrow = rowW < 420.f * scale;
  const float lineH = ImGui::GetTextLineHeight() + (cols == 2 ? 12.f : 20.f) * scale;
  const char* hint = nullptr;
  int cell = 0;
  float rowTop = ImGui::GetCursorPosY(), rowBottom = rowTop;
  for (int i = 0; i < kRowCount; i++) {
    PortSettingsControl c;
    if (!control(kRows[i].page, &c)) {
      continue; // (a build without it)
    }
    ImGui::PushID(i);
    const int col = cell % cols;
    if (col == 0 && cell > 0) {
      rowTop = rowBottom + 6.f * scale;
    }
    cell++;
    const float cx = x0 + static_cast<float>(col) * (rowW + colGap);
    const float keyW = lineH;
    const float valueW = std::min(260.f * scale, narrow ? rowW - keyW * 2.f - 16.f * scale : rowW * 0.45f);
    ImGui::SetCursorPos(ImVec2(cx, rowTop + (lineH - ImGui::GetTextLineHeight()) * 0.5f));
    ImGui::TextUnformatted(portTr(kRows[i].label));
    if (!narrow) {
      ImGui::SetCursorPos(ImVec2(cx + rowW - keyW * 2.f - valueW - 16.f * scale, rowTop));
    } else {
      ImGui::SetCursorPosX(cx);
    }
    if (i == 0 && sFocus) {
      ImGui::SetKeyboardFocusHere(); // (the first row's < for a controller and the keyboard)
    }
    if (launcherButton("<##less", ImVec2(keyW, lineH), scale)) {
      step(c, -1);
    }
    bool lit = ImGui::IsItemHovered() || ImGui::IsItemFocused();
    ImGui::SameLine(0, 8.f * scale);
    char value[96];
    std::snprintf(value, sizeof(value), "%s##value", valueName(c));
    if (launcherButton(value, ImVec2(valueW, lineH), scale)) {
      step(c, 1);
    }
    lit = lit || ImGui::IsItemHovered() || ImGui::IsItemFocused();
    ImGui::SameLine(0, 8.f * scale);
    if (launcherButton(">##more", ImVec2(keyW, lineH), scale)) {
      step(c, 1);
    }
    lit = lit || ImGui::IsItemHovered() || ImGui::IsItemFocused();
    if (lit && c.note != nullptr) {
      hint = c.note;
    }
    rowBottom = std::max(rowBottom, ImGui::GetCursorPosY()); // (the line under this row's buttons)
    ImGui::PopID();
  }
  ImGui::SetCursorPos(ImVec2(x0, rowBottom));
  sFocus = false;
  // the row's note under them (the setting's own explanation), then Next
  ImGui::Dummy(ImVec2(0, 4.f * scale));
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", hint != nullptr ? portTr(hint) : "");
  ImGui::PopStyleColor();
  const char* next = portTr("Next");
  const float nextW = ImGui::CalcTextSize(next).x + 44.f * scale;
  ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.f, ImGui::GetContentRegionAvail().x - nextW));
  bool done = launcherButton(next, ImVec2(nextW, 0), scale, LauncherButton::Primary);
  done = done || back;
  // tests: $TTYD_FIRST_RUN_NEXT=SECONDS: Next then
  static const char* sTest = SDL_getenv("TTYD_FIRST_RUN_NEXT");
  if (sTest != nullptr && time >= static_cast<float>(std::atof(sTest))) {
    done = true;
    sTest = nullptr;
  }
  ImGui::EndChild();
  if (done) {
    launcherSound(back ? LauncherSound::Back : LauncherSound::Select);
    std::printf("[first-run] next: the presets\n");
    std::fflush(stdout);
    sStepDone = true;
    sFocus = true;
  }
  return sStepDone;
}
