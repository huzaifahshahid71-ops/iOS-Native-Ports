// Modes > Your levels (port/include/port/levels.h, docs/MAP_EDITOR.md "Levels"): the levels made with the level
// editor and the ones shared with you, played, edited, shared as codes (or files, for a big one) and imported;
// "How to make a level"; and, over the game while one is played, its timer (the goal's marker, the timer's keys
// and the results card are the game's: levels_aurora.c).
//
// Everything is local: a code is typed, pasted or a file dropped on the window, never fetched, and a level is
// never played with other players online. Levels never touch the file (the levels' hold, levels_aurora.c).
//
// While a level is played: F4, a controller's Back held, or the timer's Restart start it again at once; the Start
// menu's Leave the level (or the results' Leave) ends it.
#include "port/levels.h"
#include "port/file_write.h"
#include "port/text_scale.h"
#include "port/labs.h"
#include "port/map_edits.h"
#include "port/menu_buttons.h"
#include "port/mode_hud.h"
#include "port/settings.h"
#include "port/tr.h"

#include "../code_cards.h"
#include "../file_util.h"
#include "../settings_ui.h" // (portui::)

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

extern "C" void portShotRequest(const char* name); // port/platform.h (the look scenario's stills)

extern "C" void portSettingsToggle(void); // port/settings/settings_ui.cpp (a controller's Back: the page)

namespace {

constexpr const char* kTab = "Modes";

const char* const kGoals[PORT_LEVEL_GOAL_COUNT] = {"Free play",     "Reach the goal",    "Collect %d coins",
                                                   "Collect %d items", "Beat every enemy", "Last %d seconds"};

struct Entry {
  std::string id;
  PortLevel level;
  bool ok = false;
  std::string why;
};

std::vector<Entry> sList;
bool sRead;
char sCode[4096];
std::string sMessage;
int sConfirmRemove = -1;

void readList() {
  sList.clear();
  for (const std::string& id : portLevelList()) {
    Entry e;
    e.id = id;
    e.ok = portLevelLoad(id, e.level, e.why);
    sList.push_back(std::move(e));
  }
  sRead = true;
}

// (tenths, as the results screen and its best: the timer had hundredths, 0:00.13 against the card's 0:02.1)
std::string timeText(unsigned frames) {
  const unsigned ds = frames * 10u / 60u;
  char b[32];
  std::snprintf(b, sizeof(b), "%u:%02u.%u", ds / 600u, ds / 10u % 60u, ds % 10u);
  return b;
}

std::string goalText(const PortLevel& l) {
  const int g = std::clamp(l.goal, 0, PORT_LEVEL_GOAL_COUNT - 1);
  std::string s = portTrf(kGoals[g], g == PORT_LEVEL_GOAL_SURVIVE ? l.timeLimit : l.goalCount);
  if (l.timeLimit > 0 && g != PORT_LEVEL_GOAL_SURVIVE) {
    s += std::string(", ") + portTrf("in %d seconds", l.timeLimit);
  }
  return s;
}

// a level's best time ("" none), from <user>/levels/best.txt
std::string bestOf(const std::string& id) {
  const std::string text = portfile::readFile(portLevelsDir() + "/best.txt");
  unsigned best = 0;
  size_t at = 0;
  while (at < text.size()) {
    const size_t end = text.find('\n', at);
    const std::string line = text.substr(at, end == std::string::npos ? std::string::npos : end - at);
    char key[64];
    unsigned frames = 0;
    if (std::sscanf(line.c_str(), "%63s %u", key, &frames) == 2 && id == key) {
      best = frames;
    }
    at = end == std::string::npos ? text.size() : end + 1;
  }
  return best > 0 ? timeText(best) : std::string();
}

// the levels added from a code or a file (someone else's), a line each in <user>/levels/added.txt: finished, one
// pays the Playbill's "Someone's level played" (portLevelPlayAdded)
bool wasAdded(const std::string& id) {
  const std::string text = portfile::readFile(portLevelsDir() + "/added.txt");
  size_t at = 0;
  while (at < text.size()) {
    const size_t end = text.find('\n', at);
    if (text.compare(at, end == std::string::npos ? std::string::npos : end - at, id) == 0) {
      return true;
    }
    at = end == std::string::npos ? text.size() : end + 1;
  }
  return false;
}

void addedFromCode(const std::string& id) {
  const std::string path = portLevelsDir() + "/added.txt";
  const std::string text = portfile::readFile(path) + id + "\n";
  if (FILE* f = portFileWriteOpen(path.c_str(), "w")) {
    std::fwrite(text.data(), 1, text.size(), f);
    portFileWriteClose(f, path.c_str());
  }
}

// a code (or a .pclevel file's path) into your levels: true and the message, or false and why
bool importText(std::string text, std::string& message) {
  // (a file's path: dropped on the window, or typed)
  while (!text.empty() && (text.back() == '\n' || text.back() == '\r' || text.back() == ' ' || text.back() == '"')) {
    text.pop_back();
  }
  while (!text.empty() && (text.front() == ' ' || text.front() == '"')) {
    text.erase(text.begin());
  }
  if (text.find("PCLEVEL") == std::string::npos && text.size() > 8 &&
      text.compare(text.size() - 8, 8, ".pclevel") == 0) {
    uint64_t size = 0;
    if (!portfile::pickedInfo(text, &size) || size > 256 * 1024) {
      message = portTr("That file couldn't be read, or it is too big to be a level.");
      return false;
    }
    text = portfile::readFile(text);
  }
  PortLevel level;
  std::string why;
  if (!portLevelDecode(text, level, why)) {
    message = portTr(why.c_str());
    std::printf("[levels] import refused: %s\n", why.c_str());
    std::fflush(stdout);
    return false;
  }
  why = portLevelPlayCheck(level);
  if (!why.empty()) {
    message = portTr(why.c_str());
    std::printf("[levels] import refused: %s\n", why.c_str());
    std::fflush(stdout);
    return false;
  }
  const std::string id = portLevelNewId(level.name);
  if (!portLevelSave(id, level)) {
    message = portTr("The level couldn't be written to its file.");
    return false;
  }
  addedFromCode(id);
  message = portTrf("Added to your levels: %s", level.name.c_str());
  std::printf("[levels] imported as %s (%d rooms)\n", id.c_str(), int(level.rooms.size()));
  std::fflush(stdout);
  sRead = false;
  return true;
}

void play(const Entry& e, bool fromEditor) {
  const char* why = portLevelRefusal();
  if (why != nullptr) {
    sMessage = portTr(why);
    return;
  }
  portLevelPlayEditable(fromEditor ? 1 : 0); // (its results card offers Edit)
  portLevelPlayAdded(!fromEditor && wasAdded(e.id) ? 1 : 0);
  portLevelPush(e.level);
  const PortLevelRules rules = portLevelRulesOf(e.level, e.id);
  portLevelPlayBegin(&rules);
}

// a new level in the room Mario is in: its start at his feet, the story's step the file's
void newLevel() {
  const char* why = portLevelRefusal();
  float p[3];
  if (why != nullptr || !portMapEditsMario(p) || portMapEditsRoomName()[0] == '\0') {
    sMessage = portTr(why != nullptr ? why : "Start it in the field, with a file loaded.");
    return;
  }
  PortLevel l;
  l.name = portTr("My level");
  l.story = portLevelStoryNow();
  l.goal = PORT_LEVEL_GOAL_REACH;
  PortMapThing start;
  portMapThingInit(&start, PORT_MT_START);
  std::copy(p, p + 3, start.pos);
  l.rooms.emplace_back(portMapEditsRoomName(), std::vector<PortMapThing>{start});
  const std::string id = portLevelNewId(l.name);
  portLevelSave(id, l);
  sRead = false;
  portLevelEditorOpen(l, id, false);
  std::printf("[levels] a new level, %s, in %s\n", id.c_str(), portMapEditsRoomName());
  std::fflush(stdout);
}

void section(int inGame) {
  if (!sRead) {
    readList();
  }
  ImGui::TextWrapped("%s", portTr("Build rooms and challenges of your own from the game's rooms, objects, enemies and "
                                  "items, play them for the best time, and share them as codes. A level never "
                                  "touches your save: everything is put back when it ends."));
  const char* refusal = inGame ? portLevelRefusal() : "Start it in the field, with a file loaded.";
  const bool busy = portLevelHeld() || portLevelEditorOn();
  ImGui::BeginDisabled(refusal != nullptr || busy);
  if (ImGui::Button(portTrLabel("New level here##levels"))) {
    newLevel();
  }
  ImGui::EndDisabled();
  if (refusal != nullptr && !busy) {
    portui::hint(refusal);
  }
  if (portLevelPlaying()) {
    portui::sameLineOrButton(portTrLabel("Leave the level##levels"));
    if (ImGui::Button(portTrLabel("Leave the level##levels"))) {
      portLevelLeave();
    }
  }
  ImGui::Spacing();
  if (sList.empty()) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled)); // (wrapped)
    ImGui::TextWrapped("%s", portTr("No levels yet: make one, or add one from a code below."));
    ImGui::PopStyleColor();
  }
  int remove = -1;
  for (int i = 0; i < int(sList.size()); i++) {
    const Entry& e = sList[size_t(i)];
    ImGui::PushID(i);
    if (!e.ok) {
      ImGui::TextDisabled("%s: %s", e.id.c_str(), portTr(e.why.c_str()));
    } else {
      const std::string best = bestOf(e.id);
      ImGui::TextWrapped("%s  (%s%s%s)", e.level.name.empty() ? e.id.c_str() : e.level.name.c_str(),
                         goalText(e.level).c_str(), best.empty() ? "" : ", ",
                         best.empty() ? "" : portTrf("best %s", best.c_str()));
      ImGui::BeginDisabled(refusal != nullptr || busy || !portLevelPlayCheck(e.level).empty());
      if (ImGui::SmallButton(portTrLabel("Play##levels"))) {
        play(e, false);
      }
      ImGui::EndDisabled();
      portui::sameLineOrSmallButton(portTrLabel("Edit##levels"));
      ImGui::BeginDisabled(refusal != nullptr || busy);
      if (ImGui::SmallButton(portTrLabel("Edit##levels"))) {
        portLevelEditorOpen(e.level, e.id, true);
      }
      ImGui::EndDisabled();
      portui::sameLineOrSmallButton(portTrLabel("Share##levels"));
      if (ImGui::SmallButton(portTrLabel("Share##levels"))) {
        const std::string code = portLevelEncode(e.level);
        if (code.empty()) {
          sMessage = portTr("The level can't be a code yet: see what it lacks above");
        } else if (code.size() > PORT_LEVEL_CODE_MAX) {
          sMessage = portTrf("Too big for a code: share its file, levels/%s.pclevel in your user folder", e.id.c_str());
        } else {
          sMessage = portTr(SDL_SetClipboardText(code.c_str()) ? "The code is copied: paste it anywhere to share it."
                                                               : "The code couldn't be copied.");
        }
      }
      // (the code on a card with a QR code, code_cards.h; made when pressed: one too big says so there)
      portui::sameLineOrSmallButton(portTrLabel("Show as a picture"));
      codecard::button(("level_" + e.id).c_str(), [&e] { return portLevelEncode(e.level); }, true);
    }
    portui::sameLineOrSmallButton(portTrLabel("Remove##levels"));
    if (sConfirmRemove == i) {
      if (ImGui::SmallButton(portTrLabel("Remove: are you sure?##levels"))) {
        remove = i;
      }
    } else if (ImGui::SmallButton(portTrLabel("Remove##levels"))) {
      sConfirmRemove = i;
    }
    ImGui::PopID();
  }
  if (remove >= 0) {
    portLevelRemove(sList[size_t(remove)].id);
    sConfirmRemove = -1;
    sRead = false;
  }
  ImGui::Spacing();
  ImGui::SetNextItemWidth(std::min(ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 18.f));
  ImGui::InputTextWithHint(portTrLabel("##levelcode"), portTr("A level's code, or its .pclevel file"), sCode,
                           sizeof(sCode));
  portui::sameLineOrButton(portTrLabel("Paste##levels"));
  if (ImGui::Button(portTrLabel("Paste##levels"))) {
    if (char* clip = SDL_GetClipboardText()) {
      std::snprintf(sCode, sizeof(sCode), "%s", clip);
      SDL_free(clip);
    }
    if (sCode[0] == '\0') {
      sMessage = portTr("There's no text on the clipboard.");
    }
  }
  portui::sameLineOrButton(portTrLabel("Add the level##levels"));
  if (ImGui::Button(portTrLabel("Add the level##levels"))) {
    if (importText(sCode, sMessage)) {
      sCode[0] = '\0';
    }
  }
  portui::hint("A file can also be dropped on the window.");
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
  if (ImGui::CollapsingHeader(portTrLabel("How to make a level##levels"))) {
    portLevelTutorialDraw();
  }
}

// --- over the game while a level is played: the timer, the goal, the results ---

// the line in the modes' box at the top middle (port/mode_hud.h: the game's window and font). The rest of what a
// play shows is the game's: the goal's marker, the timer's Start again and Leave keys and the results card are
// levels_aurora.c's (port/ui_kit.h), with a controller, the keyboard, the mouse and touch alike
void hud(const PortLevelStatus& s) {
  // (two spaces apart and tenths: three and hundredths made a box wide enough to cover gor_01's shop signs)
  std::string line = std::string(s.rules.name) + "  " + timeText(s.frames);
  if (s.rules.timeLimit > 0) {
    const unsigned limit = unsigned(s.rules.timeLimit) * 60u;
    line += "  " + std::string(portTrf("%s left", timeText(limit > s.frames ? limit - s.frames : 0).c_str()));
  }
  if (s.target > 0) {
    line += "  " + std::to_string(s.progress) + "/" + std::to_string(s.target);
  }
  portModeHudBox(PORT_MODE_HUD_CENTRE, 0.f);
  portModeHudRow(line.c_str(), PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_NORMAL);
}

void testStep();

void tick(int pageOpen) {
  testStep();
  PortLevelStatus s;
  portLevelStatusGet(&s);
  if (!s.playing || pageOpen) {
    return;
  }
  if (s.result == PORT_LEVEL_RUNNING && s.started) {
    hud(s);
  }
}

constexpr Uint64 kHoldMs = 450;
Uint64 sBackAt;

// while a level is played: F4 and Back held start it again (a Back pressed alone is the page's, as ever); a
// .pclevel file dropped on the window is added to your levels
int event(const void* ev) {
  const SDL_Event* e = static_cast<const SDL_Event*>(ev);
  if (!portLabOn("levels")) { // (a Lab switched off: port/include/port/labs.h)
    return 0;
  }
  if (e->type == SDL_EVENT_DROP_FILE && e->drop.data != nullptr) {
    const std::string path = e->drop.data;
    if (path.size() > 8 && path.compare(path.size() - 8, 8, ".pclevel") == 0) {
      importText(path, sMessage);
      return 1;
    }
    return 0;
  }
  if (!portLevelPlaying()) {
    return 0;
  }
  PortLevelStatus s;
  portLevelStatusGet(&s);
  if (!s.playing || s.result != PORT_LEVEL_RUNNING) {
    return 0;
  }
  if (e->type == SDL_EVENT_KEY_DOWN && e->key.scancode == SDL_SCANCODE_F4 && !e->key.repeat) {
    portLevelPlayRestart();
    return 1;
  }
  if ((e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN || e->type == SDL_EVENT_GAMEPAD_BUTTON_UP) &&
      e->gbutton.button == SDL_GAMEPAD_BUTTON_BACK) {
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
      sBackAt = SDL_GetTicks();
    } else if (sBackAt != 0) {
      const bool held = SDL_GetTicks() - sBackAt >= kHoldMs;
      sBackAt = 0;
      if (held) {
        portLevelPlayRestart();
      } else {
        portSettingsToggle(); // (a press alone: the page, as Back always opens it)
      }
    }
    return 1;
  }
  return 0;
}

// $TTYD_LEVEL_FUZZ=N: N damaged and random codes, once; $TTYD_LEVEL_TEST: a level made, saved, shared, added from
// its code, played and won, bad codes refused, and left, each step logged "[level test] ..."
int sTestFrame = -1;
std::string sImported;

void testStep() {
  static bool sFuzzed;
  if (!sFuzzed) {
    sFuzzed = true;
    if (const char* n = SDL_getenv("TTYD_LEVEL_FUZZ")) {
      portLevelFuzz(std::clamp(std::atoi(n), 1, 100000));
    }
  }
  static const bool on = SDL_getenv("TTYD_LEVEL_TEST") != nullptr;
  if (!on) {
    return;
  }
  if (sTestFrame < 0) {
    if (portMapEditsRoomName()[0] == '\0' || portLevelRefusal() != nullptr) {
      return;
    }
    sTestFrame = 0;
  }
  const int f = ++sTestFrame;
  // $TTYD_LEVEL_TEST_SHOTS: the look scenario's stills (ui_style_levels): the editor, the timer, the results
  static const bool shots = SDL_getenv("TTYD_LEVEL_TEST_SHOTS") != nullptr;
  if (shots) {
    // (played from the editor, not closed: the hold's end back to the file's room is the plain test's)
    static int sSinceResult = -1, sSinceStart = -1;
    PortLevelStatus st;
    portLevelStatusGet(&st);
    if (f == 110 || f == 128 || f == 145) {
      portShotRequest(f == 110 ? "level_editor" : f == 128 ? "level_editor_coins" : "level_help");
    } else if (f == 112 || f == 147) {
      // the panel and the help scroll (their last lines below the controls strip's top at 4:3 and in German, r62):
      // a still of each at its foot too
      portLevelEditorTest("scroll end");
    } else if (f == 115 || f == 151) {
      portShotRequest(f == 115 ? "level_editor_end" : "level_help_end");
    } else if (f == 117 || f == 153) {
      portLevelEditorTest("scroll top");
    } else if (f == 135 || f == 155) {
      portLevelEditorTest(f == 135 ? "help" : "help off");
    } else if (f == 170) {
      portLevelEditorTest("play");
      sTestFrame = 401; // (on to the result's watch)
      return;
    }
    if (sSinceStart < 0 && st.playing && st.started && st.result == PORT_LEVEL_RUNNING) {
      sSinceStart = 0;
    } else if (sSinceStart >= 0 && ++sSinceStart == 8) {
      portShotRequest("level_timer");
    }
    if (sSinceResult < 0 && st.playing && st.result != PORT_LEVEL_RUNNING) {
      sSinceResult = 0;
    } else if (sSinceResult >= 0 && ++sSinceResult == 30) {
      portShotRequest("level_results");
    }
  }
  if (f == 30 && std::strcmp(portMapEditsRoomName(), "gor_01") == 0) {
    // the plaza's front, clear of the gallows: the map's own entry had Mario under the noose, its loop round his
    // head in every still and back there after Leave (review). The start goes 100 on (-70 0 160), the coins at
    // -10 and 20: the scenarios walk_to 30 160
    const float front[3] = {-170.f, 0.f, 160.f};
    portMapEditsPutMario(front, 0.f);
    std::printf("[level test] Mario to the plaza's front (-170 0 160)\n");
    std::fflush(stdout);
  } else if (f == 60) {
    newLevel(); // (as New level here)
  } else if (f == 120) {
    portLevelEditorTest("coins");
  } else if (f == 130) {
    portLevelEditorTest("save");
  } else if (f == 150) {
    const std::string id = portLevelEditorId();
    PortLevel saved;
    std::string why;
    const bool read = portLevelLoad(id, saved, why);
    const std::string code = read ? portLevelEncode(saved) : std::string();
    std::printf("[level test] saved %s: %s, %d rooms; its code %d chars\n", id.c_str(), read ? "read back" : why.c_str(),
                int(saved.rooms.size()), int(code.size()));
    std::fflush(stdout);
    std::string message;
    if (importText(code, message)) {
      sImported = portLevelList().front(); // (the newest)
    }
    std::printf("[level test] added from its code: %s (%s)\n", sImported.c_str(), message.c_str());
    // bad codes, each refused with its message
    const std::string cut = code.substr(0, code.size() / 2);
    std::string flipped = code;
    flipped[flipped.size() - 5] = flipped[flipped.size() - 5] == 'A' ? 'B' : 'A';
    const char* const bad[] = {"hello", "PCLEVEL1:", "PCLEVEL9:AAAA", "PCLEVEL1:!!!!"};
    for (const std::string& b : {cut, flipped, std::string(bad[0]), std::string(bad[1]), std::string(bad[2]),
                                 std::string(bad[3])}) {
      std::string m;
      const bool took = importText(b, m);
      std::printf("[level test] bad code %s: %s\n", took ? "TAKEN" : "refused", m.c_str());
    }
    std::fflush(stdout);
  } else if (f == 170) {
    portLevelEditorTest("close");
  } else if (f >= 200 && f < 400) {
    // played as soon as the editor is shut and its hold over, Mario back (a fixed 230 frames left the clip idle
    // ~3 s after the editor closed, r62)
    if (!portLevelHeld() && !portLevelEditorOn()) {
      sTestFrame = 399;
    }
  } else if (f == 400) {
    readList();
    for (const Entry& e : sList) {
      if (e.id == sImported && e.ok) {
        std::printf("[level test] playing %s\n", e.id.c_str());
        std::fflush(stdout);
        play(e, false);
      }
    }
  } else if (f > 400 && f < 1400) {
    PortLevelStatus s;
    portLevelStatusGet(&s);
    static bool sSaid;
    if (s.playing && s.result != PORT_LEVEL_RUNNING && !sSaid) {
      sSaid = true;
      std::printf("[level test] result %d in %u frames, best %u\n", s.result, s.frames, s.best);
      std::fflush(stdout);
      sTestFrame = 1400; // (on to the leave)
    }
  } else if (f == 1460) {
    // ($TTYD_LEVEL_TEST_KEYS: the results card is the scenario's, played by its own presses, clicks and taps)
    static const bool keys = SDL_getenv("TTYD_LEVEL_TEST_KEYS") != nullptr;
    if (keys) {
      std::printf("[level test] the results card is the player's\n");
      std::fflush(stdout);
      sTestFrame = 1600; // (no leave, nothing more)
    } else {
      portLevelLeave();
    }
  } else if (f == 1600) {
    std::printf("[level test] left: held %d, playing %d\n", portLevelHeld(), portLevelPlaying());
    std::fflush(stdout);
  }
}

struct Register {
  Register() {
    portSettingsAddSection(kTab, "Your levels", nullptr, PORT_SETTING_CHANGES_PLAY, section,
                           "level editor your levels make build share code import challenge course play");
    portSettingsAddOverlay(tick, nullptr);
    portSettingsAddEventFirst(event);
  }
} sRegister;

} // namespace

void portLevelTutorialDraw() {
  static const char* const kSteps[] = {
      "1. Stand where the level should start and choose New level here: the level editor opens, its start at "
      "Mario's feet.",
      "2. Choose what to place (Y on a controller) and click or tap the room (A: the picture's middle). The ghost "
      "shows where it goes; it lands on the floor. R turns it, G the grid.",
      "3. Coins, items, blocks, springs, pipes, doors, signs, characters and enemies are the game's own. An enemy "
      "fights one of the room's own battles: choose it in the panel.",
      "4. This room's music and light are in the panel; Hide a part, Show collision and Move an object change the "
      "room's own.",
      "5. Set the goal: reach the goal spot, collect coins or items, beat every enemy, or last out a timer.",
      "6. Test from here (T, or Back held) puts Mario at the point and starts again at once; Tab or Back goes back "
      "to editing. A pipe or door to another room adds that room (8 at most).",
      "7. Undo and redo with Ctrl+Z and Ctrl+Y (LB with B and Y), copy and paste with Ctrl+C and Ctrl+V (LB with X "
      "and A). Start on a controller opens the panel.",
      "8. Save, then Play from the start for the best time, and Share to copy its code. A big level is shared as "
      "its file.",
  };
  for (const char* s : kSteps) {
    ImGui::TextWrapped("%s", portTr(s));
  }
}
