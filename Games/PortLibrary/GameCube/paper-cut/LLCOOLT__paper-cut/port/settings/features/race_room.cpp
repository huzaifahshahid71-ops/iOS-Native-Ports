// Race rooms (port/include/port/race_room.h, docs/STATE_SYNC.md "Race rooms"): the Multiplayer page's section,
// the Start menu's rows (port/include/port/pause_forms.h: the controller, a tap, the mouse or the keyboard,
// the code typed on the game's own keyboard page), and the strip over the game: each runner's chapter and last
// split. Runners each play their own game; nothing but those is shared.
#include "port/companion_menu.h"
#include "port/courses.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/online.h"
#include "port/online_menu.h"
#include "port/overlay_place.h"
#include "port/pause_forms.h"
#include "port/playbill.h"
#include "port/race_room.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "../settings_ui.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <cstring>
#include <string>

using portui::hint;

namespace {

constexpr const char* kTab = "Multiplayer";
constexpr const char* kSection = "Race room";

char sCode[16] = "";       // the code typed to join (the page's)
const char* sSaid;         // the last refusal (English): shown under the buttons, the Start menu's help

bool fiftyHz() {
  const int* v = portSettingsFind("pal_50hz");
  return PORT_GAME_ID[3] == 'P' && v != nullptr && *v != 0;
}

// a race clock: game frames as h:mm:ss.cc (m:ss.cc under an hour)
std::string clock(unsigned frames) {
  const unsigned fps = fiftyHz() ? 50 : 60;
  const unsigned long long cs = (unsigned long long)frames * 100 / fps;
  char text[32];
  if (cs >= 360000) {
    std::snprintf(text, sizeof(text), "%llu:%02llu:%02llu.%02llu", cs / 360000, cs / 6000 % 60, cs / 100 % 60, cs % 100);
  } else {
    std::snprintf(text, sizeof(text), "%llu:%02llu.%02llu", cs / 6000, cs / 100 % 60, cs % 100);
  }
  return text;
}

// where a runner is in the story (game: the Start menu's text, else the page's)
std::string chapterText(const PortRaceRunner& r, bool game) {
  const auto tr = [game](const char* en) { return game ? portTrGame(en) : portTr(en); };
  char text[64];
  if (r.finished) {
    return tr("Finished");
  }
  if (r.chapter == PORT_RACE_CHAPTER_NONE) {
    return tr("Not in a file");
  }
  if (r.chapter == 0) {
    return tr("Prologue");
  }
  if (r.chapter >= 9) {
    return tr("Epilogue");
  }
  std::snprintf(text, sizeof(text), tr("Chapter %d"), r.chapter);
  return text;
}

// a runner's last split and its time on the race clock
std::string splitText(const PortRaceRunner& r, bool game) {
  const auto tr = [game](const char* en) { return game ? portTrGame(en) : portTr(en); };
  char what[64], text[128];
  switch (r.splitKind) {
  case PORT_RACE_SPLIT_CHAPTER:
    std::snprintf(what, sizeof(what), tr("Chapter %d"), r.splitArg);
    break;
  case PORT_RACE_SPLIT_END:
    std::snprintf(what, sizeof(what), "%s", portRaceCourse() >= 0 ? tr("Finished") : tr("The end"));
    break;
  case PORT_RACE_SPLIT_COURSE:
    std::snprintf(what, sizeof(what), tr("Checkpoint %d"), r.splitArg);
    break;
  case PORT_RACE_SPLIT_TIMER:
    std::snprintf(what, sizeof(what), "%s", r.split);
    break;
  case PORT_RACE_SPLIT_TEST:
    std::snprintf(what, sizeof(what), "%s", "Test");
    break;
  default:
    return tr("No split yet");
  }
  std::snprintf(text, sizeof(text), tr("%s at %s"), what, clock(r.frames).c_str());
  return text;
}

// a runner's name with the Playbill's title they wear, as this game names it (none: an older game's, or none worn)
std::string withTitle(const char* name, const PortRaceRunner& r, bool game) {
  const char* title = r.title[0] != 0 ? portPlaybillTitleNameOf(r.title, game ? portTrGame : portTr) : "";
  return title[0] != 0 ? std::string(name) + ", " + title : std::string(name);
}

// this player's name: the Online tab's "Your name"
const char* ownName() {
  const char* name = portOnlineMenuName();
  return name != nullptr && name[0] != '\0' ? name : "Runner";
}

void host() {
  const char* why = nullptr;
  sSaid = portRaceHost(ownName(), &why) ? nullptr : why;
}

void join(const char* code) {
  const char* why = nullptr;
  sSaid = portRaceJoin(code, ownName(), &why) ? nullptr : why;
}

void start() {
  const char* why = nullptr;
  sSaid = portRaceStart(&why) ? nullptr : why;
}

bool inRoom() { return portRaceState() == PORT_RACE_CONNECTING || portRaceState() == PORT_RACE_IN; }

// --- the Multiplayer page's section ---

void section(int inGame) {
  (void)inGame;
  if (!inRoom()) {
    ImGui::TextWrapped("%s", portTr("Race friends with each of you in your own game: the room only shows everyone's "
                                    "chapter and last split, nothing else of anyone's game. The host starts the race; "
                                    "a split is each new chapter, the end, or your practice timer's splits."));
    if (portRaceState() == PORT_RACE_ENDED && portRaceStatus()[0] != '\0') {
      ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.4f, 1.0f), "%s", portTr(portRaceStatus()));
    }
    ImGui::BeginDisabled(portStateSyncOn());
    if (ImGui::Button(portTrLabel("Host a race room##race"))) {
      host();
    }
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 8.f);
    ImGui::InputTextWithHint("##race_code", "K7P2-QX9M", sCode, sizeof(sCode),
                             ImGuiInputTextFlags_CharsUppercase | ImGuiInputTextFlags_CharsNoBlank);
    portui::sameLineOrButton(portTrLabel("Paste##race"));
    if (ImGui::Button(portTrLabel("Paste##race"))) {
      char got[16];
      if (portOnlineMenuPaste(got, int(sizeof(got)))) {
        std::snprintf(sCode, sizeof(sCode), "%s", got);
      }
    }
    portui::sameLineOrButton(portTrLabel("Join a race room##race"));
    if (ImGui::Button(portTrLabel("Join a race room##race"))) {
      join(sCode);
    }
    ImGui::EndDisabled();
    if (portStateSyncOn()) {
      hint("Not during online play: leave its room first.");
    }
    if (sSaid != nullptr) {
      hint(sSaid);
    }
    {
      char line[160];
      std::snprintf(line, sizeof(line), portTr("Your name in the room: %s (Online, Your name)."), ownName());
      hint(line);
    }
    return;
  }
  ImGui::Text(portTr("Race room %s"), portRaceCode());
  portui::sameLineOrButton(portTrLabel("Copy code##race"));
  if (ImGui::Button(portTrLabel("Copy code##race"))) {
    SDL_SetClipboardText(portRaceCode());
  }
  hint(portRaceStatus());
  if (portRaceIsHost()) {
    if (ImGui::Button(portRaceRunning() ? portTrLabel("Start the race again##race") : portTrLabel("Start the race##race"))) {
      start();
    }
    ImGui::SameLine();
  }
  if (ImGui::Button(portTrLabel("Leave the race room##race"))) {
    portRaceLeave();
    sSaid = nullptr;
  }
  if (portRaceIsHost()) {
    hint("Start the race starts every runner's clock at once; again, every clock goes back to 0.");
  }
  if (sSaid != nullptr) {
    hint(sSaid);
  }
  if (portRaceRunning()) {
    ImGui::Text(portTr("Your race clock: %s"), clock(portRaceFrames()).c_str());
  } else {
    hint("Waiting for the host to start the race.");
  }
  PortRaceRunner list[PORT_RACE_RUNNERS];
  const int n = portRaceRunners(list, PORT_RACE_RUNNERS);
  if (ImGui::BeginTable("##race_board", 3, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
    for (int i = 0; i < n; i++) {
      const PortRaceRunner& r = list[i];
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      const std::string name = withTitle(r.name, r, false);
      if (r.me) {
        ImGui::Text(portTr("%s (you)"), name.c_str());
      } else if (!r.here) {
        ImGui::TextDisabled(portTr("%s (left)"), name.c_str());
      } else {
        ImGui::TextUnformatted(name.c_str());
      }
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(chapterText(r, false).c_str());
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(splitText(r, false).c_str());
    }
    ImGui::EndTable();
  }
}

// --- the strip over the game: each runner's chapter and last split (top left, under the HUD's rows) ---

void strip(void*) {
  if (!inRoom()) {
    return;
  }
  PortRaceRunner list[PORT_RACE_RUNNERS];
  const int n = portRaceRunners(list, PORT_RACE_RUNNERS);
  char head[96];
  if (portRaceRunning()) {
    std::snprintf(head, sizeof(head), portTr("Race %s"), clock(portRaceFrames()).c_str());
  } else {
    std::snprintf(head, sizeof(head), "%s", portTr(portRaceState() == PORT_RACE_IN ? "Race room: waiting for the start"
                                                                                  : "Race room: connecting..."));
  }
  // the modes' box at the left (port/mode_hud.h: the game's window and font), each runner a row: the name, and
  // the chapter and last split right-aligned
  portModeHudBox(PORT_MODE_HUD_LEFT, 0.0f);
  portModeHudRow(head, PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_NORMAL);
  for (int i = 0; i < n; i++) {
    const PortRaceRunner& r = list[i];
    const int tone = !r.here ? PORT_MODE_HUD_DIM
                     : r.finished ? PORT_MODE_HUD_GOOD
                     : r.me      ? PORT_MODE_HUD_BLUE
                                 : PORT_MODE_HUD_INK;
    const std::string right = chapterText(r, false) + "  " + splitText(r, false);
    portModeHudRow(withTitle(r.name, r, false).c_str(), tone, right.c_str(), tone, PORT_MODE_HUD_SMALL);
  }
}

// --- the Start menu's rows (Settings > Multiplayer) ---

// text for the game's font: Latin-1 (the US and EU releases), ASCII on the JP one ('?' for the rest)
std::string gameText(const std::string& utf8) {
  std::string out;
  for (size_t i = 0; i < utf8.size(); i++) {
    const unsigned char c = static_cast<unsigned char>(utf8[i]);
    if (c < 0x80) {
      out += c == '<' ? '(' : c == '>' ? ')' : char(c);
    } else if (PORT_GAME_ID[3] != 'J' && (c == 0xC2 || c == 0xC3) && i + 1 < utf8.size()) {
      out += char(((c & 0x03) << 6) | (static_cast<unsigned char>(utf8[++i]) & 0x3F));
    } else if ((c & 0xC0) == 0xC0) {
      out += '?';
    }
  }
  return out;
}

int boardLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  PortRaceRunner list[PORT_RACE_RUNNERS];
  const int count = portRaceRunners(list, PORT_RACE_RUNNERS);
  if (max < 2) {
    return 0;
  }
  if (portRaceRunning()) {
    std::snprintf(out[n++], PORT_PAUSE_LINE, portTrGame("Race %s"), clock(portRaceFrames()).c_str());
  } else {
    std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", portTrGame("Waiting for the host to start the race."));
  }
  for (int i = 0; i < count && n + 1 < max; i++) {
    const PortRaceRunner& r = list[i];
    std::snprintf(out[n++], PORT_PAUSE_LINE, r.me ? portTrGame("%s (you)") : r.here ? "%s" : portTrGame("%s (left)"),
                  withTitle(gameText(r.name).c_str(), r, true).c_str());
    std::snprintf(out[n++], PORT_PAUSE_LINE, "   %s, %s", chapterText(r, true).c_str(), splitText(r, true).c_str());
  }
  return n;
}

const PortPauseInfo kBoardInfo = {"Race room", boardLines, nullptr, nullptr, nullptr, nullptr, 0};

enum { kRowHost, kRowJoin, kRowSaid, kRowCode, kRowStart, kRowBoard, kRowLeave, kRowCourse };

void typed(const char* text) {
  std::snprintf(sCode, sizeof(sCode), "%s", text);
  join(text);
}

int formRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 4) {
    return 0;
  }
  if (!inRoom()) {
    const unsigned flags = portStateSyncOn() ? PORT_PAUSE_ROW_DIM : 0;
    out[n++] = portPauseRow("Host a race room",
                            "A room of your own on the relay, its code to share. Each runner plays their own game; "
                            "the room shows everyone's chapter and last split.",
                            nullptr, kRowHost, flags | (flags ? 0 : PORT_PAUSE_ROW_CONFIRM));
    out[n++] = portPauseRow("Join a race room", "Type the room's code (K7P2-QX9M).", nullptr, kRowJoin, flags);
    const char* said = sSaid != nullptr ? sSaid
                       : portRaceState() == PORT_RACE_ENDED && portRaceStatus()[0] != '\0' ? portRaceStatus()
                                                                                         : nullptr;
    if (said != nullptr) {
      PortPauseRow r = portPauseRow(nullptr, said, nullptr, kRowSaid, PORT_PAUSE_ROW_DIM);
      std::snprintf(r.text, sizeof(r.text), "%.63s", portTrGame(said));
      out[n++] = r;
    }
    return n;
  }
  PortPauseRow code = portPauseRow("Room code", "{A} copies it, to share.", nullptr, kRowCode);
  std::snprintf(code.value, sizeof(code.value), "%s", portRaceCode());
  out[n++] = code;
  if (portRaceIsHost()) {
    // what the race is: the story (each runner's own game, as before) or a time trial everyone runs
    PortPauseRow what = portPauseRow("Race", "Left and right: the story, or a time trial's course (every runner's "
                                             "game starts it; each checkpoint is a split).",
                                     nullptr, kRowCourse);
    const int course = portRaceCourse();
    std::snprintf(what.value, sizeof(what.value), "%.63s",
                  portTrGame(course >= 0 ? portCourseName(course) : "The story"));
    out[n++] = what;
    out[n++] = portPauseRow(portRaceRunning() ? "Start the race again" : "Start the race",
                            "Every runner's race clock starts at once; again, every clock goes back to 0.", nullptr,
                            kRowStart, PORT_PAUSE_ROW_CONFIRM);
  }
  PortPauseRow board = portPauseRow("See the race board", "Each runner's chapter and last split.", nullptr, kRowBoard);
  if (portRaceRunning()) {
    std::snprintf(board.value, sizeof(board.value), "%s", clock(portRaceFrames()).c_str());
  }
  out[n++] = board;
  out[n++] = portPauseRow("Leave the race room", "You go on playing alone.", nullptr, kRowLeave, PORT_PAUSE_ROW_CONFIRM);
  return n;
}

const char* formAct(int id, int dir) {
  if (id == kRowCourse) {
    if (gPortCompanionMenu) {
      return "Not on the second screen: use the game's Start menu.";
    }
    // -1 the story, then the courses (A steps on as right does)
    const int count = portCourseCount();
    int course = portRaceCourse() + (dir < 0 ? -1 : 1);
    course = course < -1 ? count - 1 : course >= count ? -1 : course;
    portRaceSetCourse(course);
    return course >= 0 ? "Start the race: every runner's game starts this course." : nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu && id != kRowBoard) {
    return "Not on the second screen: use the game's Start menu.";
  }
  switch (id) {
  case kRowHost:
    host();
    return sSaid != nullptr ? sSaid : "Race room made: share its code.";
  case kRowJoin:
    if (portStateSyncOn()) {
      return "Not during online play: leave its room first.";
    }
    portPauseTextOpen("Race room code", sCode, 9, PORT_ONLINE_CODE_CHARS "-", typed);
    return nullptr;
  case kRowSaid:
    return sSaid != nullptr ? sSaid : portRaceStatus();
  case kRowCode:
    SDL_SetClipboardText(portRaceCode());
    return "The room's code is copied.";
  case kRowStart:
    start();
    return sSaid != nullptr ? sSaid : "The race starts!";
  case kRowBoard:
    portPauseInfoOpen(&kBoardInfo);
    return nullptr;
  case kRowLeave:
    portRaceLeave();
    sSaid = nullptr;
    return "You left the race room.";
  default:
    return nullptr;
  }
}

// (this device's own: one dimmed row during a replay)
const PortPauseForm kForm = {kTab, kSection, formRows, formAct, PORT_PAUSE_FORM_OWN};

struct Register {
  Register() {
    portSettingsAddSection(kTab, kSection, nullptr, 0, section,
                           "race room races runners splits chapter versus speedrun online friends board");
    portPauseAddForm(&kForm);
    portModHostAddDraw(strip, nullptr);
  }
} sRegister;

} // namespace
