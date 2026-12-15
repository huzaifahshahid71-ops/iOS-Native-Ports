// Each mode's own page (0.6.0: the Start menu's Modes tab, a strip of six pages, each mode one row that opens its
// page; port/include/port/modes_hub.h). One table for every mode: the strip page it is on, its row there and what
// it needs to start. From it come the three rows every mode's page ends with, after its own start buttons and
// options:
//   Needs           what the mode needs before it can start (its own start's standing checks), or nothing
//   Also at         its host in the world (port/src/aurora/world_entrances_aurora.c's table), when one offers it
//   Hide this mode  the mode's own on/off turned off: the key the Modes shown checklist sets (mode_switches.cpp)
// The rows are a form's rows (port/include/port/pause_forms.h), so the pad's A, a key, a click and a tap reach
// them as they reach any form row; the page's builder (port/src/aurora/pause_settings_aurora.c) asks for them by
// the page's row (portModePageRows) and gives them this file's form (portModePageForm).
#include "port/labs.h"
#include "port/modes_hub.h"
#include "port/pause_forms.h"
#include "port/raid.h"
#include "port/world_entrances.h"

#include <cstdio>
#include <cstring>

namespace {

// what a mode needs: the value on the row's right, and the help box's sentence (each start's own standing check,
// in its own file: a story point, a finished file, players; never what only holds for a moment, as "not indoors")
enum NeedKind {
  kNone,
  kTwoPlayers, // (dungeon_master.cpp: the enemies' side is another player's)
  kRaid,       // (raid_aurora.c: two players or more, unless Raid boss 2.0 is on)
  kDeck,       // (cards_aurora.c: five enemies tattled make a deck)
  kPit,        // (pit_coop_aurora.c's portPitCoopUnlocked: the Pit found, or chapter 2 done)
  kBoss,       // (modes_aurora.c's portModeBossBeaten: each boss once it is beaten in the story)
  kGlitz,      // (modes_aurora.c's portModePitUnlocked: the story's Glitz Pit done)
  kTeam,       // (exhibition_aurora.c: a team ranked below Mario)
  kFinished,   // (chapters_aurora.c's portChapterSelectUnlocked, postgame.h's portTowerUnlocked)
  kCredits,    // (curtain_call_aurora.c's portCurtainOpen)
  kGhost,      // (replay.cpp: a replay with a ghost to race)
  kNeedCount
};
struct Need {
  const char* value;
  const char* note;
};
const Need kNeeds[kNeedCount] = {
    {"nothing", "It needs nothing: it can start on any file."},
    {"2 players", "It needs a second player: another controller here, or a guest online."},
    {"2 players or more", "It needs two players or more: online, a second controller, or Brothers mode's Luigi."},
    {"5 enemies tattled", "It needs a deck: Tattle at least five enemies first."},
    {"The Pit found", "It opens once this file has found the Pit of 100 Trials, or after chapter 2."},
    {"A boss beaten", "Each boss can be fought again once this file has beaten it in the story."},
    {"Chapter 3 done", "It opens once the story's Glitz Pit is done (chapter 3)."},
    {"A team beaten", "It needs a Glitz Pit team ranked below Mario: beat one in the story's Glitz Pit first."},
    {"A finished file", "It opens once this file has finished the game."},
    {"A finished file", "It opens once this file has seen the credits."},
    {"A ghost to race", "It needs a replay with a ghost: record one, or watch a leaderboard run to its end."},
};

// Every row of the strip's five pages of modes, in the strip's order (the sixth page, Shown, holds the checklist
// and Modes in the world). id: the mode's (settings_layout.cpp's kModes), or nullptr for a row with a page but no
// switch on the Modes shown list. inside: the mode has no row of its own; it is on this row's page.
struct Page {
  const char* page;
  const char* row;
  const char* id;
  NeedKind need;
  bool inside;
};
const Page kPages[] = {
    {"Party", "Versus battle", "versus", kNone, false},
    {"Party", "Glitz Pit Showdown", "versus", kNone, false}, // (a night of Versus bouts: Versus battle's switch)
    {"Party", "Raid boss", "raid", kRaid, false},
    {"Party", "Quiz party", "quiz", kNone, false},
    {"Party", "Bingo", "bingo", kNone, false},
    {"Party", "Tattle cards", "cards", kDeck, false},
    {"Party", "Pit of 100 Trials in co-op", "pit_coop", kPit, false},
    {"Party", "Dungeon master", "dungeon_master", kTwoPlayers, false},
    {"Battles", "Boss rush", "boss_rush", kNone, false},
    {"Battles", "Boss refights", "refights", kBoss, false},
    {"Battles", "Endless Glitz Pit", "endless_pit", kGlitz, false},
    {"Battles", "Glitz Pit career", "career", kNone, false},
    {"Battles", "Exhibition matches", "exhibitions", kTeam, false},
    {"Battles", "Battle puzzles", "puzzles", kNone, false},
    {"Battles", "Action-command dojo", "dojo", kNone, false},
    {"Battles", "Pit of 1000", "pit1000", kPit, false},
    {"Runs", "Roguelike", "rogue", kNone, false},
    {"Runs", "The Paper Tower", "paper_tower", kFinished, false},
    {"Runs", "Ghost races", "ghost_races", kGhost, false},
    {"Runs", "Time trials", "time_trials", kNone, false},
    {"Runs", "Leaderboards", "leaderboards", kNone, false},
    {"Story", "Chapter select", "chapters", kFinished, false},
    {"Story", "Trophy room", "trophy_room", kNone, false},
    {"Story", "Curtain call and Wrapped", "curtain_call", kCredits, false},
    {"Story", "Your Troubles", "troubles", kNone, false},
    {"Daily", "Box Office", "box_office", kNone, false},
    {"Daily", "This week", "this_week", kNone, false},
    {"Daily", "This week", "daily_seed", kNone, true},
    {"Daily", "Daily shop specials", nullptr, kNone, false},
};
constexpr int kPageCount = static_cast<int>(sizeof(kPages) / sizeof(kPages[0]));

constexpr const char* kAlsoNote = "Its host in the world offers it too, while Modes in the world is on.";
constexpr const char* kHideNote = "Takes this mode off the Modes tab, and away from its host in the world. What you've "
                                  "done in it is kept. Modes > Shown turns it back on.";
constexpr const char* kHidden = "Hidden. Turn it back on in Modes > Shown.";

// a row's id: its line of kPages and which of the three rows it is
enum RowKind { kRowNeeds, kRowAlso, kRowHide, kRowKinds };
constexpr int kIdBase = 0x5300;
int rowId(int page, RowKind kind) {
  return kIdBase + page * kRowKinds + kind;
}

int pageOfRow(const char* row) {
  for (int i = 0; row != nullptr && i < kPageCount; i++) {
    if (!kPages[i].inside && std::strcmp(kPages[i].row, row) == 0) {
      return i;
    }
  }
  return -1;
}

int pageOfId(const char* id) {
  for (int i = 0; id != nullptr && i < kPageCount; i++) {
    if (kPages[i].id != nullptr && std::strcmp(kPages[i].id, id) == 0) {
      return i;
    }
  }
  return -1;
}

const Need& needOf(const Page& p) {
  if (p.need == kRaid && portRaidV2On()) {
    return kNeeds[kNone]; // (Raid boss 2.0: a raid of one is allowed)
  }
  return kNeeds[p.need];
}

bool sClose; // (Hide this mode was chosen: portModePageTakeClose)

// the form itself has no rows of its own on any page: a mode's page asks for its rows by name (portModePageRows)
int noRows(PortPauseRow* out, int max) {
  (void)out;
  (void)max;
  return 0;
}

const char* act(int id, int dir) {
  const int at = id - kIdBase;
  if (dir != 0 || at < 0 || at >= kPageCount * kRowKinds) {
    return nullptr;
  }
  const Page& p = kPages[at / kRowKinds];
  switch (at % kRowKinds) {
  case kRowNeeds: return needOf(p).note;
  case kRowAlso: return kAlsoNote;
  default:
    if (p.id == nullptr || !portModeShownSet(p.id, 0, nullptr)) {
      return nullptr;
    }
    sClose = true;
    return kHidden;
  }
}

// (its section is no row of the layout: nothing is drawn for the form by itself)
const PortPauseForm kForm = {"Modes", "About this mode", noRows, act, 0};

struct Register {
  Register() { portPauseAddForm(&kForm); }
} sRegister;

} // namespace

extern "C" const char* portModeStripPage(const char* id) {
  const int i = pageOfId(id);
  return i >= 0 ? kPages[i].page : nullptr;
}

extern "C" const char* portModeStripRow(const char* id) {
  const int i = pageOfId(id);
  return i >= 0 ? kPages[i].row : nullptr;
}

extern "C" const char* portModeIdOfRow(const char* row) {
  const int i = pageOfRow(row);
  return i >= 0 ? kPages[i].id : nullptr;
}

extern "C" int portModePageRows(const char* row, PortPauseRow* out, int max) {
  const int i = pageOfRow(row);
  int n = 0;
  if (i < 0 || out == nullptr) {
    return 0;
  }
  const Page& p = kPages[i];
  const char* at = p.id != nullptr ? portWorldEntranceHostOf(p.id) : nullptr;
  static int sShown = -1; // (the page last asked for: said once as it opens)
  if (sShown != i) {
    sShown = i;
    std::printf("[s3] modes: page %s (needs: %s; also at: %s)\n", p.row, needOf(p).value, at != nullptr ? at : "-");
    std::fflush(stdout);
  }
  if (n < max) {
    const Need& need = needOf(p);
    out[n++] = portPauseRow("Needs", need.note, need.value, rowId(i, kRowNeeds));
  }
  if (n < max && p.id != nullptr) {
    if (at != nullptr) {
      out[n++] = portPauseRow("Also at", kAlsoNote, at, rowId(i, kRowAlso));
    }
  }
  if (n < max && p.id != nullptr && portModeOn(p.id)) {
    out[n++] = portPauseRow("Hide this mode", kHideNote, nullptr, rowId(i, kRowHide));
  }
  return n;
}

extern "C" const PortPauseForm* portModePageForm(void) {
  return &kForm;
}

extern "C" int portModePageTakeClose(void) {
  const bool was = sClose;
  sClose = false;
  return was ? 1 : 0;
}
