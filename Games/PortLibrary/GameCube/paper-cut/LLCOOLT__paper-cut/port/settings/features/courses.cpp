// Time trials (port/include/port/courses.h): the Start menu's rows (Modes > Time trials: the game's windows, so the
// pad, the keys, the mouse and touch all work as the menu does), the modes' box over the game (port/mode_hud.h:
// the course, its clock, each checkpoint against the ghost), the result card, and the full settings page's section
// (a tool: it points at the Start menu).
#include "port/companion_menu.h"
#include "port/courses.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/overlay_place.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "../settings_ui.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <cstdio>
#include <cstdlib>
#include <string>

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kSection = "Time trials";
constexpr const char* kLab = "ghost_races";

int sPick;                              // the course on the Course row
int sGhost = PORT_COURSE_GHOST_BEST;    // the ghost row's

bool fiftyHz() {
  const int* v = portSettingsFind("pal_50hz");
  return PORT_GAME_ID[3] == 'P' && v != nullptr && *v != 0;
}

// game frames as m:ss.cc
std::string clock(unsigned frames) {
  const unsigned fps = fiftyHz() ? 50 : 60;
  const unsigned long long cs = (unsigned long long)frames * 100 / fps;
  char text[32];
  std::snprintf(text, sizeof(text), "%llu:%02llu.%02llu", cs / 6000, cs / 100 % 60, cs % 100);
  return text;
}

// a time against the ghost's: "+1.25" / "-0.50" seconds
std::string delta(int frames) {
  const double s = frames / (fiftyHz() ? 50.0 : 60.0);
  char text[32];
  std::snprintf(text, sizeof(text), "%+.2f", s);
  return text;
}

const char* ghostName(int ghost) {
  return ghost == PORT_COURSE_GHOST_LAST ? "Your last run" : ghost == PORT_COURSE_GHOST_NONE ? "No ghost" : "Your best";
}

bool on() { return portLabOn(kLab) != 0; }

// --- the Start menu's rows ---

enum { kRowCourse, kRowBest, kRowGhost, kRowStart, kRowAgain, kRowLeave, kRowNow };

int rows(PortPauseRow* out, int max) {
  int n = 0;
  if (!on() || max < 4) {
    return 0;
  }
  const int count = portCourseCount();
  const int active = portCourseActive();
  if (active >= 0) {
    PortPauseRow now = portPauseRow("Course", nullptr, nullptr, kRowNow, PORT_PAUSE_ROW_DIM);
    std::snprintf(now.value, sizeof(now.value), "%.63s", portTrGame(portCourseName(active)));
    out[n++] = now;
    out[n++] = portPauseRow("Try again", "Back to the course's start at once; the clock starts on your first step.",
                            nullptr, kRowAgain);
    out[n++] = portPauseRow("Leave the trial", "The game goes back to just as it was before the trial.", nullptr,
                            kRowLeave, PORT_PAUSE_ROW_CONFIRM);
    return n;
  }
  sPick = count > 0 ? (sPick % count + count) % count : 0;
  const bool open = portCourseOpen(sPick) != 0;
  PortPauseRow course = portPauseRow("Course",
                                     "Left and right choose the course: a run through the game's own rooms, each "
                                     "room on the way a checkpoint.",
                                     nullptr, kRowCourse);
  std::snprintf(course.value, sizeof(course.value), "%.63s", portTrGame(portCourseName(sPick)));
  out[n++] = course;
  PortPauseRow best = portPauseRow("Best", "Medals from the course's par: Star Piece, Shine Sprite, and a Crystal Star "
                                           "for par or better.",
                                   nullptr, kRowBest, PORT_PAUSE_ROW_DIM);
  if (const unsigned b = portCourseBest(sPick); b != 0) {
    std::snprintf(best.value, sizeof(best.value), "%s  %.40s", clock(b).c_str(),
                  portTrGame(portMedalName(portCourseBestMedal(sPick))));
  } else {
    std::snprintf(best.value, sizeof(best.value), "%s %s", portTrGame("Par"), clock(portCourseParFrames(sPick)).c_str());
  }
  out[n++] = best;
  out[n++] = portPauseRow("Ghost", "Left and right: race your best run, your last one, or no ghost.",
                          ghostName(sGhost), kRowGhost);
  out[n++] = portPauseRow("Start the trial",
                          open ? "The game as it is now is kept: leaving the trial puts it back exactly."
                               : "This course opens later in the story.",
                          nullptr, kRowStart, open ? 0 : PORT_PAUSE_ROW_DIM);
  return n;
}

const char* act(int id, int dir) {
  const char* why = nullptr;
  if (gPortCompanionMenu && id != kRowCourse && id != kRowGhost) {
    return "Not on the second screen: use the game's Start menu.";
  }
  switch (id) {
  case kRowCourse:
    sPick += dir < 0 ? -1 : 1; // (A steps on as right does)
    return nullptr;
  case kRowGhost:
    sGhost = (sGhost + (dir < 0 ? PORT_COURSE_GHOSTS - 1 : 1)) % PORT_COURSE_GHOSTS;
    if (sGhost != PORT_COURSE_GHOST_NONE && !portCourseHasGhost(sPick, sGhost)) {
      return "No such run of this course yet: the course is run without a ghost.";
    }
    return nullptr;
  case kRowStart:
    if (dir != 0) {
      return nullptr;
    }
    if (!portCourseStart(sPick, sGhost, &why)) {
      return why;
    }
    return "The trial is set up: close the menu and go!";
  case kRowAgain:
    if (dir != 0) {
      return nullptr;
    }
    return portCourseRestart(&why) ? "Back to the start: close the menu and go!" : why;
  case kRowLeave:
    if (dir != 0) {
      return nullptr;
    }
    return portCourseLeave(&why) ? "The trial is over: the game is back as it was." : why;
  default:
    return nullptr;
  }
}

// (save states are this device's own: online and in replays one dimmed row)
const PortPauseForm kForm = {kTab, kSection, rows, act, PORT_PAUSE_FORM_OWN};

// --- over the game: the modes' box, the result ---

void hud(void*) {
  const int course = portCourseActive();
  // (a finish shows on the shared results screen: courses_aurora.c showResult)
  if (course < 0 || portOverlayStepAside()) {
    return;
  }
  const int state = portCourseState();
  portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
  portModeHudRow(portTr(portCourseName(course)), PORT_MODE_HUD_TITLE,
                 state == PORT_COURSE_RUNNING || state == PORT_COURSE_FINISHED ? clock(portCourseFrames()).c_str()
                                                                               : nullptr,
                 PORT_MODE_HUD_BLUE, PORT_MODE_HUD_NORMAL);
  if (state == PORT_COURSE_STARTING || state == PORT_COURSE_RESTARTING || state == PORT_COURSE_LEAVING) {
    portModeHudRow(portTr("One moment..."), PORT_MODE_HUD_DIM, nullptr, 0, PORT_MODE_HUD_SMALL);
    return;
  }
  if (state == PORT_COURSE_READY) {
    portModeHudRow(portTr("Go when you're ready: the clock starts on your first step."), PORT_MODE_HUD_GOLD, nullptr, 0,
                   PORT_MODE_HUD_SMALL);
    return;
  }
  int index = 0, count = 0, d = 0, hasDelta = 0;
  static unsigned sSeen;
  static Uint64 sFreshUntil;
  const unsigned cp = portCourseCheckpoint(&index, &count, &d, &hasDelta);
  if (cp != sSeen) {
    sSeen = cp;
    sFreshUntil = SDL_GetTicks() + 4000;
  }
  const bool fresh = SDL_GetTicks() < sFreshUntil;
  char line[96];
  std::snprintf(line, sizeof(line), portTr("Checkpoint %d of %d"), index, count);
  portModeHudRow(line, fresh ? PORT_MODE_HUD_INK : PORT_MODE_HUD_DIM,
                 hasDelta && index > 0 ? delta(d).c_str() : nullptr,
                 !fresh ? PORT_MODE_HUD_DIM : d <= 0 ? PORT_MODE_HUD_GOOD : PORT_MODE_HUD_BAD, PORT_MODE_HUD_SMALL);
  if (portCourseOffRoute()) {
    portModeHudRow(portTr("Off the course: find the way back."), PORT_MODE_HUD_BAD, nullptr, 0, PORT_MODE_HUD_SMALL);
  }
  if (state == PORT_COURSE_FINISHED) {
    portModeHudRow(portTr("Try again or leave: Start menu, Modes, Time trials."), PORT_MODE_HUD_GOLD, nullptr, 0,
                   PORT_MODE_HUD_SMALL);
  }
}

// --- the full settings page (a tool) ---

void section(int inGame) {
  (void)inGame;
  ImGui::TextWrapped("%s", portTr("Short courses through the game's own rooms, raced against a paper ghost of your best "
                                  "run. Start one from the Start menu: Settings, Modes, Time trials."));
  for (int i = 0; i < portCourseCount(); i++) {
    const unsigned b = portCourseBest(i);
    if (b != 0) {
      ImGui::BulletText("%s: %s (%s)", portTr(portCourseName(i)), clock(b).c_str(),
                        portTr(portMedalName(portCourseBestMedal(i))));
    } else {
      ImGui::BulletText("%s: %s", portTr(portCourseName(i)), portTr("not run yet"));
    }
  }
}

struct Register {
  Register() {
    portSettingsAddSection(kTab, kSection, nullptr, 0, section,
                           "time trial trials course courses ghost medal par checkpoint race speedrun");
    portPauseAddForm(&kForm);
    portModHostAddDraw(hud, nullptr);
  }
} sRegister;

} // namespace
