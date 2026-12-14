// The "Modes" tab (port/include/port/modes.h): the boss rush, boss refights and
// the endless Glitz Pit, started from here or from the Start menu's Settings tab (Modes,
// port/include/port/pause_forms.h) while a file is in play; the run's time or round over
// the picture; the best ones kept in <user>/modes.txt.
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/companion_menu.h"
#include "port/layout.h"
#include "port/pause_forms.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/modes.h"
#include "port/boss_rush2.h"
#include "port/labs.h"
#include "port/statesync.h"
#include "port/overlay_place.h"
#include "port/mode_leave.h"
#include "port/pm64_foes.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/resume.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <SDL3/SDL.h>
#include <imgui.h>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>

extern "C" int portWarpSettled(void); // trace_pc.c: the $TTYD_MAP warp done (or none asked)
extern "C" int portDrawFrames(void);  // port/include/port/toggles.h: game frames since the last drawn one

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kLoadouts[PORT_LOADOUT_COUNT] = {"As you are", "Mid-game", "Late game"};

// Bests: the boss rush's time per loadout (ms), the endless Pit's round.
unsigned long long sBestRush[PORT_LOADOUT_COUNT];
unsigned long long sBestRush2[PORT_BR2_TIERS]; // the remixed bosses', per tier (from the start; keys rush2_<tier>)
int sBestRound;
bool sBestsRead;
std::string sMessage; // the last run's end
bool sLeftOnScreen;   // portModeV2Left: a boss modes 2.0 run left, its results screen up (no card for it)
// A start pressed on this page: its answer under its button, whatever mode runs (a refusal once went into
// sMessage, which shows only while that mode runs: a refused start looked like a button that did nothing)
// The Start menu's form rows (below): the page's "leave and start" asks their acts again after the leave
enum { kRowLoadout = 100, kRowStart = 101, kRowStop = 102, kRowBoss = 103, kRowFight = 104, kRowFrom = 105, kRowTier = 106,
       kRowKit = 107, kRowRest = 108, kRowTwist = 109, kRowMedals = 110, kRowPar = 111, kRowBosses = 112 };
const char* rushAct(int id, int dir);
const char* refightAct(int id, int dir);
const char* pitAct(int id, int dir);
int sRefightBoss; // the boss chosen in the Start menu (and the page's Fight, for a start after a leave)

struct Said {
  std::string text;
  bool refused = false;
  bool another = false; // refused because another mode runs: it can be left from here
  void set(int ok, const char* why, const char* begun) {
    refused = !ok;
    another = !ok && portModeAnotherRuns(why) && portModeLeaveName() != nullptr;
    text = ok ? portTr(begun) : portTr(why != nullptr ? why : "Not now.");
  }
  // under its button: why it was refused (orange), or that it begins once the page is closed; refused
  // because another mode runs, a button to leave that one and start this (as the Start menu asks)
  void show(const char* (*act)(int, int), int id, const char* name) {
    if (text.empty()) {
      return;
    }
    if (refused) {
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.6f, 0.3f, 1.0f));
      ImGui::TextWrapped("%s", text.c_str());
      ImGui::PopStyleColor();
    } else {
      ImGui::TextWrapped("%s", text.c_str());
    }
    const char* running = portModeLeaveName();
    if (const char* no = portModeLeaveAskRefusal(); no != nullptr && !refused && running != nullptr) {
      // (the leave asked from here was refused in the game's frame: an online guest)
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.6f, 0.3f, 1.0f));
      ImGui::TextWrapped("%s", portTr(no));
      ImGui::PopStyleColor();
    }
    if (refused && another && running != nullptr) {
      ImGui::PushID(name);
      if (ImGui::Button(portTrf("Leave %s and start %s", portTr(running), portTr(name)))) {
        portModeLeaveAsk(act, id, name);
        refused = another = false;
        text = portTr("It is left, and this one begins, once this page is closed.");
      }
      ImGui::PopID();
    }
  }
};
Said sRushSaid, sPitSaid, sRefightSaid;
constexpr const char* kBegins = "It begins once this page is closed.";

std::string bestsFile() { return std::string(portSettingsUserPath()) + "/modes.txt"; }

void readBests() {
  if (sBestsRead) {
    return;
  }
  sBestsRead = true;
  if (FILE* f = portFopen(bestsFile().c_str(), "r")) {
    char key[32];
    unsigned long long v;
    while (std::fscanf(f, "%31s %llu", key, &v) == 2) {
      for (int i = 0; i < PORT_LOADOUT_COUNT; i++) {
        if (std::string(key) == "rush" + std::to_string(i)) {
          sBestRush[i] = v;
        }
      }
      for (int i = 0; i < PORT_BR2_TIERS; i++) {
        if (std::string(key) == "rush2_" + std::to_string(i + 1)) {
          sBestRush2[i] = v;
        }
      }
      if (std::string(key) == "pit") {
        sBestRound = int(v);
      }
    }
    std::fclose(f);
  }
}

void writeBests() {
  if (FILE* f = portFileWriteOpen(bestsFile().c_str(), "w")) { // (to .tmp, renamed over it once whole)
    for (int i = 0; i < PORT_LOADOUT_COUNT; i++) {
      std::fprintf(f, "rush%d %llu\n", i, sBestRush[i]);
    }
    for (int i = 0; i < PORT_BR2_TIERS; i++) {
      std::fprintf(f, "rush2_%d %llu\n", i + 1, sBestRush2[i]);
    }
    std::fprintf(f, "pit %d\n", sBestRound);
    portFileWriteClose(f, bestsFile().c_str()); // (a full disk keeps the old file)
  }
}

// the boss or Pit team being fought, in the menu language (modes_aurora.c names a team in English)
std::string nextName(const char* next) {
  int team = 0, teams = 0;
  if (next == nullptr) {
    return "";
  }
  if (std::sscanf(next, "Glitz Pit team %d of %d", &team, &teams) == 2) {
    return portTrf("Glitz Pit team %d of %d", team, teams);
  }
  return portTr(next);
}

// nextName at a sentence's start: "the Shadow Queen" / "die Königin der Finsternis" begin with a capital there
std::string headName(const char* next) {
  std::string name = nextName(next);
  if (!name.empty() && name[0] >= 'a' && name[0] <= 'z') {
    name[0] = char(name[0] - 'a' + 'A');
  }
  return name;
}

std::string clock(unsigned long long ms) {
  char text[32];
  std::snprintf(text, sizeof(text), "%llu:%02llu.%01llu", ms / 60000, ms / 1000 % 60, ms / 100 % 10);
  return text;
}

// The game's text (Latin-1 on the US build, with <tags>) as UTF-8 for ImGui.
std::string plain(const char* text) {
  std::string out;
  bool tag = false;
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); p != nullptr && *p != '\0'; p++) {
    if (*p == '<') {
      tag = true;
    } else if (*p == '>') {
      tag = false;
    } else if (!tag) {
      if (*p == '\n') {
        out += ' ';
      } else if (*p < 0x80) {
        out += char(*p);
      } else if (PORT_GAME_ID[3] != 'J') {
        out += char(0xC0 | (*p >> 6));
        out += char(0x80 | (*p & 0x3F));
      }
    }
  }
  return out;
}

// --- Boss modes 2.0 (Lab boss_modes2, port/include/port/modes.h): names, records, the results -----------------

constexpr const char* kKits[PORT_KIT_COUNT] = {"Your badges", "Power", "Guard", "Flower", "Showtime"};
constexpr const char* kKitNotes[PORT_KIT_COUNT] = {
    "The badges you wear now, as far as the BP goes.",
    "Power Plus, Power Jump, Power Smash, Charge, Power Rush and Close Call, as far as the BP goes.",
    "Defend Plus, Damage Dodge, HP Plus, Feeling Fine, Last Stand and Happy Heart, as far as the BP goes.",
    "FP Plus, Flower Saver, Quake Hammer, Multibounce, Happy Flower and Fire Drive, as far as the BP goes.",
    "Super Appeal, Timing Tutor, Power Bounce, Refund, Pretty Lucky and Simplifier, as far as the BP goes.",
};
constexpr const char* kRests[PORT_REST_COUNT] = {"Half", "Full", "None"};
constexpr const char* kRestNote = "After each boss, Mario and his partners get back half their HP and FP, all of it, "
                                  "or nothing.";
constexpr const char* kTwists[4] = {"None", "No items", "Double Pain", "Both"};
constexpr const char* kTwistNote = "No items: the run starts with none. Double Pain: the badge is worn for free, every "
                                   "hit hurts twice. Both, with no rest, is Grubba's Gauntlet.";
constexpr const char* kMedalNote = "Each boss has three medals: Par (win within its par rounds), Untouched (Mario and "
                                   "his partner take no damage) and Encore (the crowd at least 3/4 full at the end).";
constexpr const char* kPitNote2 = "Grubba's ladder: the Pit's teams one after another, Rawk Hawk every 5th round and "
                                  "Macho Grubba every 10th. A broken condition is a strike and a rematch; three "
                                  "strikes and you're out. Fans are your score.";

// the page's rows for the kit, the rest and the twists (the Start menu's form has the same)
void v2Combos() {
  int kit = portModeV2Kit(), rest = portModeV2Rest(), tw = portModeV2Twists();
  bool changed = false;
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
  changed |= ImGui::Combo(portTrLabel("Badge kit"), &kit, portTrList(kKits, PORT_KIT_COUNT), PORT_KIT_COUNT);
  ImGui::TextDisabled("%s", portTr(kKitNotes[kit]));
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
  changed |= ImGui::Combo(portTrLabel("Rest between fights"), &rest, portTrList(kRests, PORT_REST_COUNT),
                          PORT_REST_COUNT);
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
  changed |= ImGui::Combo(portTrLabel("Twists"), &tw, portTrList(kTwists, 4), 4);
  ImGui::TextDisabled("%s", portTr(kTwistNote));
  ImGui::TextDisabled("%s", portTr(kMedalNote));
  if (changed) {
    portModeV2Set(kit, rest, tw);
  }
}

// the run's title by its medals (the Glitz Pit's ladder)
const char* rushTitle(int medals, int of) {
  return medals >= of && of > 0 ? "Superstar"
         : medals * 4 >= of * 3 ? "Champion"
         : medals * 2 >= of     ? "Major league"
         : medals * 4 >= of     ? "Minor league"
                                : "Rookie";
}

int medalCount(int m) { return (m & 1) + (m >> 1 & 1) + (m >> 2 & 1); }

// <user>/modes2.txt: "<key> <a> <b> <c>" (rush.<loadout>.<kit>.<rest>.<twists>: time, medals; boss.<i>: medals,
// best time, fewest rounds; split.<i>: the rush's best time for that boss's fight; pit: rounds, fans)
struct Rec {
  unsigned long long a = 0, b = 0, c = 0;
};
std::map<std::string, Rec> sRec;
bool sRecRead;

std::string recFile() { return std::string(portSettingsUserPath()) + "/modes2.txt"; }

void readRecs() {
  if (sRecRead) {
    return;
  }
  sRecRead = true;
  if (FILE* f = portFopen(recFile().c_str(), "r")) {
    char key[48];
    Rec r;
    while (std::fscanf(f, "%47s %llu %llu %llu", key, &r.a, &r.b, &r.c) == 4) {
      sRec[key] = r;
    }
    std::fclose(f);
  }
}

void writeRecs() {
  if (FILE* f = portFileWriteOpen(recFile().c_str(), "w")) { // (to .tmp, renamed over it once whole)
    for (const auto& [k, r] : sRec) {
      std::fprintf(f, "%s %llu %llu %llu\n", k.c_str(), r.a, r.b, r.c);
    }
    portFileWriteClose(f, recFile().c_str()); // (a full disk keeps the old file)
  }
}

std::string rushKey(int loadout, int kit, int rest, int twists, int remix) {
  return "rush." + std::to_string(loadout) + "." + std::to_string(kit) + "." + std::to_string(rest) + "." +
         std::to_string(twists) + (remix > 0 ? ".r" + std::to_string(remix) : "");
}

// a boss's medals won on this computer (refights and full runs alike)
int bossMedals(int boss) {
  readRecs();
  auto it = sRec.find("boss." + std::to_string(boss));
  return it != sRec.end() ? int(it->second.a) : 0;
}

// the medals' names, joined ("Par, Encore"), in the game's text
std::string medalNames(int m) {
  std::string out;
  const char* names[3] = {"Par", "Untouched", "Encore"};
  for (int i = 0; i < 3; i++) {
    if (m & (1 << i)) {
      out += (out.empty() ? "" : ", ") + std::string(portTrGame(names[i]));
    }
  }
  return out.empty() ? std::string(portTrGame("None yet")) : out;
}

// The run's end under boss modes 2.0: its records kept, its line for the result card. The fights' rows are the
// results' (portModeFightAt).
std::string v2Finish(const PortModeStatus* s) {
  readRecs();
  const int n = portModeFightCount();
  int medals = 0, bosses = 0, golds = 0;
  for (int i = 0; i < n; i++) {
    const PortModeFight* f = portModeFightAt(i);
    if (f->boss < 0) {
      continue;
    }
    bosses++;
    medals += medalCount(f->medals);
    if (portReplayPlaying() || f->result != 1) {
      continue;
    }
    Rec& b = sRec["boss." + std::to_string(f->boss)];
    b.a |= unsigned(f->medals);
    b.b = b.b == 0 || f->ms < b.b ? f->ms : b.b;
    b.c = b.c == 0 || unsigned(f->rounds) < b.c ? unsigned(f->rounds) : b.c;
    if (s->mode == PORT_MODE_BOSS_RUSH && s->remix == 0) {
      Rec& sp = sRec["split." + std::to_string(f->boss)];
      golds += sp.a != 0 && f->ms < sp.a ? 1 : 0;
      sp.a = sp.a == 0 || f->ms < sp.a ? f->ms : sp.a;
    }
  }
  std::string line;
  bool record = false;
  if (s->mode == PORT_MODE_ENDLESS_PIT) {
    const int rounds = s->step - 1;
    Rec& p = sRec["pit"];
    record = !portReplayPlaying() && (rounds > int(p.a) || (rounds == int(p.a) && unsigned(s->fans) > p.b));
    if (record) {
      p.a = unsigned(rounds);
      p.b = unsigned(s->fans);
    }
    line = portTrf(record ? "Endless Glitz Pit: %d rounds, %d fans, %d strikes: a new best!"
                          : "Endless Glitz Pit: %d rounds, %d fans, %d strikes.",
                   rounds, s->fans, s->strikes);
  } else if (s->mode == PORT_MODE_REFIGHT) {
    const PortModeFight* f = n > 0 ? portModeFightAt(n - 1) : nullptr;
    line = f == nullptr || f->result != 1
               ? portTrf("%s: left. Try again from the Boss refights page.", headName(s->next).c_str())
               : portTrf("%s: beaten again in %s, %d rounds (par %d). Medals: %s.", headName(s->next).c_str(),
                         // (the run's time, as the results' Time row: the fight's own row starts at its battle,
                         // and the line read 1:23.3 over a Time of 1:19.4, J1 11-19)
                         clock(s->ms).c_str(), f->rounds, f->par, medalNames(f->medals).c_str());
  } else {
    const int of = bosses * 3;
    const char* title = portTr(rushTitle(medals, of));
    if (s->finished == 1 && s->from <= 1 && s->step >= s->steps && !portReplayPlaying()) {
      Rec& r = sRec[rushKey(s->loadout, s->kit, s->rest, s->twists, s->remix)];
      record = r.a == 0 || s->ms < r.a;
      r.a = record ? s->ms : r.a;
      r.b = unsigned(medals) > r.b ? unsigned(medals) : r.b;
    }
    line = s->finished == 1
               ? portTrf(record ? "Boss rush done in %s: %d of %d medals, %s. A new best!"
                                : "Boss rush done in %s: %d of %d medals, %s.",
                         clock(s->ms).c_str(), medals, of, title)
               : portTrf("Boss rush over at %s (%d of %d): %d medals.", nextName(s->next).c_str(), s->step, s->steps,
                         medals);
    if (golds > 0) {
      line += " ";
      line += portTrf("%d gold splits.", golds);
    }
  }
  if (!portReplayPlaying()) {
    writeRecs();
  }
  // (the log's line opens in English whatever the menu language, so the tests read it the same in every one: the JP
  // row's "ボスラッシュ　クリア" missed its "Boss rush done", acd_tj bossmodes2_look_ja)
  const char* en = s->mode == PORT_MODE_ENDLESS_PIT ? "Endless Glitz Pit"
                   : s->mode == PORT_MODE_REFIGHT   ? "Boss refight"
                   : s->finished == 1               ? "Boss rush done"
                                                    : "Boss rush over";
  if (std::strncmp(line.c_str(), en, std::strlen(en)) == 0) {
    std::printf("[modes2] the run's end: %s\n", line.c_str());
  } else {
    std::printf("[modes2] the run's end: %s (%s)\n", en, line.c_str());
  }
  std::fflush(stdout);
  return line;
}

// the run box's second row under 2.0: the fight's par and round; the Pit's strikes and fans
std::string v2Row(const PortModeStatus* s) {
  if (s->mode == PORT_MODE_ENDLESS_PIT) {
    std::string r = portTrf("Strikes %d/%d  Fans %d", s->strikes, PORT_PIT_STRIKES, s->fans);
    if (s->title != 0) {
      r = std::string(portTr("Title match")) + "  " + r;
    }
    return r;
  }
  if (s->par <= 0) {
    return "";
  }
  return s->rounds > 0 ? portTrf("Par %d  Round %d", s->par, s->rounds) : portTrf("Par %d", s->par);
}

// Retry on the results screen: the same run again (the rush with the same loadout, kit, rest and twists; the same
// boss; the Pit from round 1)
int sRetryMode, sRetryLoadout, sRetryBoss, sRetryRemix;

int v2ResultAct(unsigned action) {
  if (action != PORT_RESULTS_RETRY) {
    return 0;
  }
  const char* why = nullptr;
  const int ok = sRetryMode == PORT_MODE_REFIGHT ? portModeRefight(sRetryBoss, sRetryLoadout, &why)
                 : sRetryRemix > 0                ? portModeStartRemix(sRetryRemix, sRetryLoadout, &why)
                                                  : portModeStart(sRetryMode, sRetryLoadout, &why);
  if (!ok) {
    std::printf("[modes2] retry refused: %s\n", why != nullptr ? why : "?");
    std::fflush(stdout);
  }
  return 1;
}

// the medals' names in the menu's language ("Par, Encore")
std::string medalNamesTr(int m) {
  std::string out;
  const char* names[3] = {"Par", "Untouched", "Encore"};
  for (int i = 0; i < 3; i++) {
    if (m & (1 << i)) {
      out += (out.empty() ? "" : ", ") + std::string(portTr(names[i]));
    }
  }
  return out;
}

// The results: the shared results screen (port/include/port/results.h), one split per fight with its rounds, par
// and medals as its note; the log has every row for the tests
void v2Results(const PortModeStatus* s, const std::string& headline) {
  const int n = portModeFightCount();
  const bool pit = s->mode == PORT_MODE_ENDLESS_PIT, refight = s->mode == PORT_MODE_REFIGHT;
  int medals = 0, bosses = 0, lastBoss = 0;
  std::string key;
  if (pit) {
    key = "bm2.pit";
  } else if (refight) {
    for (int i = 0; i < n; i++) {
      lastBoss = portModeFightAt(i)->boss;
    }
    key = "bm2.boss." + std::to_string(lastBoss);
  } else {
    key = "bm2." + rushKey(s->loadout, s->kit, s->rest, s->twists, s->remix);
  }
  const bool partial = !pit && !refight && (s->from > 1 || s->step < s->steps || s->finished != 1);
  static const char* const kRemixTitles[PORT_BR2_TIERS] = {"Boss rush (Remixed, Normal)", "Boss rush (Remixed, Hard)",
                                                           "Boss rush (Remixed, Expert)"};
  portResultsBegin(key.c_str(),
                   pit       ? "Endless Glitz Pit"
                   : refight ? "Boss refights"
                   : s->remix > 0 ? kRemixTitles[(s->remix - 1) % PORT_BR2_TIERS]
                                  : "Boss rush",
                   s->finished == 1 ? PORT_RESULTS_WON : s->finished == 3 ? PORT_RESULTS_LEFT : PORT_RESULTS_LOST,
                   portReplayPlaying() || partial ? PORT_RESULTS_NO_RECORDS : 0);
  portResultsSubtitle(headline.c_str());
  portResultsTime(s->ms, pit ? 0 : PORT_RESULTS_AUTO);
  for (int i = 0; i < n && i < 64; i++) {
    const PortModeFight* f = portModeFightAt(i);
    std::string note;
    if (f->boss >= 0) {
      bosses++;
      medals += medalCount(f->medals);
      note = portTrf("%d rounds", f->rounds);
      note += " / ";
      note += portTrf("Par %d", f->par);
      if (f->medals != 0) {
        note += "  " + medalNamesTr(f->medals);
      }
    } else {
      note = f->condition == 1 ? portTr("Condition kept")
             : f->condition == 0 ? portTr("Condition broken: a strike")
                                 : portTr("No condition");
      if (f->fans > 0) {
        note += "  ";
        note += portTrf("+%d fans", f->fans);
      }
    }
    portResultsSplit(f->name, f->ms, f->result != 2);
    portResultsSplitNote(note.c_str());
    std::printf("[modes2] results row %d: %s, %s (run %s), %d rounds%s, medals %d%s\n", i + 1, f->name,
                clock(f->ms).c_str(), clock(f->at).c_str(), f->rounds,
                f->par > 0 ? (" of par " + std::to_string(f->par)).c_str() : "", medalCount(f->medals),
                f->result == 3 ? ", a strike" : f->result == 2 ? ", lost" : "");
  }
  if (pit) {
    portResultsStatInt("Rounds won", s->step - 1, PORT_RESULTS_HIGHER);
    portResultsStatInt("Fans", s->fans, PORT_RESULTS_HIGHER);
    char strikes[16];
    std::snprintf(strikes, sizeof(strikes), "%d/%d", s->strikes, PORT_PIT_STRIKES);
    portResultsStat("Strikes", strikes);
  } else {
    portResultsStatInt("Medals", medals, PORT_RESULTS_HIGHER);
    if (!refight && bosses > 0) {
      portResultsStat("Title", rushTitle(medals, bosses * 3));
      portResultsStat("Badge kit", kKits[s->kit >= 0 && s->kit < PORT_KIT_COUNT ? s->kit : 0]);
      portResultsStat("Rest between fights", kRests[s->rest >= 0 && s->rest < PORT_REST_COUNT ? s->rest : 0]);
      portResultsStat("Twists", kTwists[s->twists & 3]);
    }
  }
  portResultsBattleStats(nullptr);
  if (s->finished == 2 && s->next != nullptr && !refight) { // (a run left, 3: no "Fell at", as the old modes')
    char where[32];
    std::snprintf(where, sizeof(where), pit ? "%d" : "%d/%d", s->step, s->steps);
    portResultsFell(where, s->next);
  }
  sRetryMode = s->mode;
  sRetryLoadout = s->loadout;
  sRetryBoss = lastBoss;
  sRetryRemix = s->remix;
  portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, v2ResultAct);
  portResultsShow(PORT_RESULTS_IN_FIELD);
  std::fflush(stdout);
}

// Each frame of play: the run's end recorded; its state over the picture.
void frame(void*) {
  static int sLastFinished;
  static unsigned sResultSerial; // counts the runs ended: each one's result card (port/mode_hud.h)
  static bool sResultsScreen;    // the last run's end is on the results screen (port/results.h): no card
  // $TTYD_MODE_TEST=rush[:loadout], pit or refight:<boss>[:loadout]: started
  // in the field, $TTYD_MODE_TEST_FRAME game frames (default 700) after the
  // $TTYD_MAP warp settled (tests). Game frames, not wall time: a loaded
  // machine's slow run once reached its input's `end` before 30 s of real time,
  // and the mode never began.
  static bool sTested;
  static int sTestFrames;
  const char* test = std::getenv("TTYD_MODE_TEST");
  if (test != nullptr && !sTested && portWarpSettled()) {
    sTestFrames += portDrawFrames();
  }
  static const int sTestAt = [] {
    const char* v = std::getenv("TTYD_MODE_TEST_FRAME");
    return v != nullptr && std::atoi(v) > 0 ? std::atoi(v) : 700;
  }();
  if (test != nullptr && !sTested && sTestFrames >= sTestAt) {
    const char* why = nullptr;
    const std::string t(test);
    // (pm64:<fight>[:loadout]: one from the Paper Mario 64 boss list; $TTYD_MODE_START_AT=<choice>: the rush's
    // "Start at")
    if (const char* at = std::getenv("TTYD_MODE_START_AT")) {
      portModeRushStartSet(std::atoi(at));
    }
    if (t.rfind("refight:", 0) == 0) {
      const size_t colon = t.find(':', 8);
      const int loadout = colon != std::string::npos ? std::atoi(t.c_str() + colon + 1) : PORT_LOADOUT_OWN;
      sTested = portModeRefight(std::atoi(t.c_str() + 8), loadout, &why) != 0;
    } else if (t.rfind("rush2:", 0) == 0) {
      // (rush2:<tier>[:loadout]: the boss rush, Remixed; $TTYD_MODE_STEP and $TTYD_MODE_LAST pick its fights)
      const size_t colon = t.find(':', 6);
      const int loadout = colon != std::string::npos ? std::atoi(t.c_str() + colon + 1) : PORT_LOADOUT_LATE;
      sTested = portModeStartRemix(std::atoi(t.c_str() + 6), loadout, &why) != 0;
    } else if (t.rfind("pm64:", 0) == 0) {
      const size_t colon = t.find(':', 5);
      const int loadout = colon != std::string::npos ? std::atoi(t.c_str() + colon + 1) : PORT_LOADOUT_OWN;
      // (pm64:<fight>:<loadout>:1: its first fight, where it has one)
      const size_t colon2 = colon != std::string::npos ? t.find(':', colon + 1) : std::string::npos;
      const int early = colon2 != std::string::npos ? std::atoi(t.c_str() + colon2 + 1) : 0;
      sTested = portModePm64FightAs(std::atoi(t.c_str() + 5), loadout, early, &why) != 0;
    } else {
      const bool rush = t.rfind("rush", 0) == 0;
      const int loadout = rush && test[4] == ':' ? std::atoi(test + 5) : PORT_LOADOUT_MID;
      sTested = portModeStart(rush ? PORT_MODE_BOSS_RUSH : PORT_MODE_ENDLESS_PIT, loadout, &why) != 0;
    }
    static const char* sLastWhy; // (tried each frame until it begins: each reason said once)
    if (!sTested && why != nullptr && why != sLastWhy) {
      std::printf("[modes] test not started: %s\n", why);
      std::fflush(stdout);
    }
    sLastWhy = why;
  }
  {
    // $TTYD_MODE_SWITCH_TEST=refight:<boss> (tests): $TTYD_MODE_SWITCH_FRAME game frames (default 600) into a running
    // mode, "leave it and start a refight" asked as the page's button asks it (port/include/port/mode_leave.h)
    static const char* sSwitch = std::getenv("TTYD_MODE_SWITCH_TEST");
    static int sSwitchFrames;
    static bool sSwitched;
    static const int sSwitchAt = [] {
      const char* v = std::getenv("TTYD_MODE_SWITCH_FRAME");
      return v != nullptr && std::atoi(v) > 0 ? std::atoi(v) : 600;
    }();
    if (sSwitch != nullptr && !sSwitched && portModeLeaveName() != nullptr &&
        std::string(sSwitch).rfind("refight:", 0) == 0 && (sSwitchFrames += portDrawFrames()) >= sSwitchAt) {
      sSwitched = true;
      sRefightBoss = std::atoi(sSwitch + 8);
      std::printf("[modes] test: leave %s and start a refight of %s\n", portModeLeaveName(),
                  portModeBossName(sRefightBoss));
      std::fflush(stdout);
      portModeLeaveAsk(refightAct, kRowFight, "Boss refights");
    }
  }
  const PortModeStatus* s = portModeStatus();
  // the endless Glitz Pit's best as its run began: autosave keeps a new best round by round (below), and the
  // end's "a new best!" is against the one before the run
  static int sRunBestRound = -1;
  if (s->mode == PORT_MODE_NONE || !s->finished) {
    sLastFinished = 0; // (a new run straight after a finished one goes from finished to running)
  }
  if (s->mode != PORT_MODE_ENDLESS_PIT) {
    sRunBestRound = -1;
  }
  if (sLeftOnScreen) {
    sLeftOnScreen = false;
    sResultsScreen = true;
  }
  if (s->mode == PORT_MODE_NONE) {
    if (!portOverlayStepAside() && !sResultsScreen) { // (the last run's card stays its 8 s)
      portModeHudResult("mode-result", sResultSerial, portUiGameText(sMessage.c_str()));
    }
    return;
  }
  readBests();
  if (s->mode == PORT_MODE_ENDLESS_PIT && !s->finished) {
    if (sRunBestRound < 0) {
      sRunBestRound = sBestRound;
    }
    // autosave on (port/src/common/autosave_pc.c): each round won kept at once when it is a new best, so a crash
    // or a closed window mid-run loses none of it
    const int won = s->step - 1;
    if (won > sBestRound && portAutosaveOn() && !portReplayPlaying()) {
      sBestRound = won;
      writeBests();
      portAutosaveMark(1);
      std::printf("[autosave] endless Glitz Pit: %d rounds kept as the best\n", won);
      std::fflush(stdout);
    }
  }
  if (s->finished && !sLastFinished) {
    sLastFinished = s->finished;
    sResultSerial++;
    // (the results screen: modes_aurora.c's for the rush, the Pit and a refight; boss modes 2.0's, every mode's, built here)
    sResultsScreen = s->v2 || s->mode == PORT_MODE_BOSS_RUSH || s->mode == PORT_MODE_ENDLESS_PIT ||
                     s->mode == PORT_MODE_REFIGHT;
    if (s->v2) {
      // boss modes 2.0: the medals, the records and the results (portResults: each fight's row)
      sMessage = v2Finish(s);
      v2Results(s, sMessage);
    } else if (s->mode == PORT_MODE_REFIGHT) {
      sMessage = s->finished == 1 ? portTrf("%s: beaten again in %s.", headName(s->next).c_str(), clock(s->ms).c_str())
                                  : portTrf("%s: left.", headName(s->next).c_str());
    } else if (s->mode == PORT_MODE_BOSS_RUSH && s->remix > 0) {
      const char* tier = portTr(portBossRush2TierName(s->remix));
      if (s->finished == 1) {
        unsigned long long& best = sBestRush2[(s->remix - 1) % PORT_BR2_TIERS];
        // (a replay's run isn't yours; a run begun part-way, or a test's cut short, isn't the whole rush)
        const bool record = !portReplayPlaying() && s->from <= 1 && s->step >= s->steps && (best == 0 || s->ms < best);
        best = record ? s->ms : best;
        sMessage = portTrf(record ? "Boss rush (Remixed, %s) done in %s: a new best!"
                                  : "Boss rush (Remixed, %s) done in %s.",
                           tier, clock(s->ms).c_str());
      } else {
        sMessage = portTrf("Boss rush (Remixed, %s) over at %s (%d of %d).", tier, nextName(s->next).c_str(), s->step,
                           s->steps);
      }
    } else if (s->mode == PORT_MODE_BOSS_RUSH) {
      if (s->finished == 1) {
        unsigned long long& best = sBestRush[s->loadout];
        // (a replay's run isn't yours; a run begun part-way, "Start at", isn't the whole rush)
        const bool record = !portReplayPlaying() && s->from <= 1 && (best == 0 || s->ms < best);
        best = record ? s->ms : best;
        sMessage = portTrf(record ? "Boss rush done in %s: a new best!" : "Boss rush done in %s.", clock(s->ms).c_str());
      } else {
        sMessage = portTrf("Boss rush over at %s (%d of %d).", nextName(s->next).c_str(), s->step, s->steps);
      }
    } else {
      const int rounds = s->step - 1;
      const bool record = !portReplayPlaying() && rounds > (sRunBestRound >= 0 ? sRunBestRound : sBestRound);
      sBestRound = record && rounds > sBestRound ? rounds : sBestRound;
      sRunBestRound = -1;
      sMessage = portTrf(record ? "Endless Glitz Pit: %d rounds won, a new best!" : "Endless Glitz Pit: %d rounds won.",
                         rounds);
    }
    if (s->mode != PORT_MODE_REFIGHT) {
      writeBests();
    }
  }
  // the run's line: what it is (left) and its clock (right). A run that has ended keeps the line with its
  // clock stopped at the result's time until its result card comes up on the field
  std::string line, time;
  {
    time = clock(s->ms);
    if (s->mode == PORT_MODE_REFIGHT) {
      line = portTrf("Refight: %s", nextName(s->next).c_str());
    } else if (s->mode == PORT_MODE_BOSS_RUSH) {
      // (one name, Original or Remixed: the phase line below says it's a remix)
      line = portTrf("Boss rush %d/%d: %s", s->step, s->steps, nextName(s->next).c_str());
    } else {
      line = portTrf("Round %d: %s", s->step, nextName(s->next).c_str());
    }
  }
  {
    // (the tests' record: hidden while a battle's speech bubble is up)
    static bool sHidden;
    const bool hide = portBattleBubbleUp() != 0;
    if (hide != sHidden) {
      sHidden = hide;
      std::printf("[modes] the run's line %s\n", hide ? "hides under a battle bubble" : "shows again");
      std::fflush(stdout);
    }
  }
  if (portOverlayStepAside()) { // (a speech bubble up: not over its words)
    return;
  }
  // The run's end: the result card every mode shows (port/mode_hud.h portModeHudResult: the kit's notice at the
  // top, opening with its sound, as the Pit of 1000's and the tower's), in place of the box. It was the box's
  // own line, silent, and at a battle's end squeezed into the room beside the Star Points
  // The run over: no box left behind, whichever way its end was shown. A run that ends with no next start (a
  // Paper Mario 64 refight from the boss list's board, back at the board) kept its clock's box up until the game
  // was quit, whatever the speedrun timer's setting (GitHub #101); the results screen or the card has the time
  static unsigned sGoneSaid = ~0u;
  const auto gone = [&](const char* how) {
    if (sGoneSaid != sResultSerial) {
      sGoneSaid = sResultSerial;
      std::printf("[modes] the run's box is gone: its run over, %s\n", how);
      std::fflush(stdout);
    }
  };
  if (s->finished && sResultsScreen) {
    gone("its results screen shown"); // (the results screen has it)
    return;
  }
  if (s->finished && portModeHudResult("mode-result", sResultSerial, portUiGameText(sMessage.c_str())) != 0) {
    return;
  }
  if (s->finished) {
    gone("its card shown");
    return;
  }
  // A box at the top right in the game's look (port/mode_hud.h): the game's frame and font, steady under the
  // status bar's rows (it used to slide with the bar, in Dear ImGui's small font). A Glitz Pit condition is its
  // second row, small and gold, as every mode's second row (the Pit of 1000's, the tower's): on the clock's row
  // it made one strip 560 wide across the top, into the middle where the battle's own bubble of the condition is
  // In a match the game shows the condition itself: its banner before turn 1 (battle_seq.c _rule_disp; the top's
  // boxes wait for it to go, mode_hud_aurora.c), kept above them all match with the Glitz Pit kindness
  // enhancement. With that off the banner's gone after its 2 seconds, and the box's second row is the only
  // reminder for the rest of the match. (Between matches the picture is held black, modes_aurora.c
  // holdBetweenFights: there was no room to show it in.)
  const int* kept = portSettingsFind("glitz_pit_kind"); // (gameplus.h's, declared at start)
  const bool cond = s->condition != nullptr && !s->finished && (kept == nullptr || *kept == 0);
  portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
  portModeHudRow(line.c_str(), PORT_MODE_HUD_INK, time.empty() ? nullptr : time.c_str(), PORT_MODE_HUD_INK,
                 PORT_MODE_HUD_NORMAL);
  if (cond) {
    portModeHudRow(plain(s->condition).c_str(), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
  }
  if (s->v2 && !s->finished) {
    // boss modes 2.0: the fight's par and round, or the Pit's strikes and fans (small and gold, every mode's
    // second row)
    const std::string row = v2Row(s);
    if (!row.empty()) {
      portModeHudRow(row.c_str(), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
    }
  }
  // The remixed bosses: the phase that began (its telegraph), as the raid shows a phase: a row of the run's box for as
  // long as it lasts (every mode's second row: small, the "what to do now" gold), and large low in the middle
  // for its first three seconds. It was a box of its own in small red.
  static const char* sTeleShown;
  static unsigned sTeleTick, sTeleUntil;
  sTeleTick++;
  const char* tele = !s->finished ? portBossRush2Telegraph() : nullptr;
  if (tele != sTeleShown) {
    sTeleShown = tele;
    sTeleUntil = sTeleTick + 180;
  }
  // (on screen once at a time: large low in the middle first, then the box's row; both at once read the line
  // twice, r62's 03_crump_phase)
  if (tele != nullptr) {
    if (sTeleTick < sTeleUntil) {
      portModeHudBox(PORT_MODE_HUD_BOTTOM, 0.0f);
      portModeHudRow(portTr(tele), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_BIG);
    } else {
      // a long line in two rows, split at the space nearest its middle: on one row it set the box's width, and at
      // 4:3 (640x480) the box was narrowed to the room beside the Star Points, its letters tiny and the box out
      // over the boss's head (r62_adfix12 lab_boss_rush2_clip). Two rows keep the small rows' own size
      const std::string all = portTr(tele);
      size_t cut = std::string::npos;
      if (all.size() > 40) {
        const size_t mid = all.size() / 2;
        for (size_t d = 0; d < mid && cut == std::string::npos; d++) {
          if (all[mid - d] == ' ') {
            cut = mid - d;
          } else if (mid + d < all.size() && all[mid + d] == ' ') {
            cut = mid + d;
          }
        }
      }
      if (cut != std::string::npos && cut > 0) {
        portModeHudRow(all.substr(0, cut).c_str(), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
        portModeHudRow(all.substr(cut + 1).c_str(), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
      } else {
        portModeHudRow(all.c_str(), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
      }
    }
  }
}

int sRushLoadout = PORT_LOADOUT_MID;   // the boss rush's loadout: the page's and the Start menu's
int sRefightLoadout = PORT_LOADOUT_OWN; // a refight's

// The boss rush's bosses: the story's (Original) or every one remixed with new phases at a tier (Remixed,
// port/include/port/boss_rush2.h: what was its own "Boss Rush 2.0" before 0.6.0). The page's and the Start
// menu's, kept in settings.txt (boss_rush_bosses: 0 Original, the default, as the boss rush always was; 1
// Remixed). The remix's old keys work underneath: lab_boss_rush2 (on for everyone; $TTYD_LABS=-boss_rush2 still
// hides it), its best times rush2_<tier> in modes.txt, its records' ".r<tier>" in modes2.txt
enum { kBossesOriginal = 0, kBossesRemixed = 1 };
constexpr const char* kBossesNames[2] = {"Original", "Remixed"};
int& rushBosses() {
  static int* sBosses = portSettingsDeclare("boss_rush_bosses", kBossesOriginal, kBossesOriginal, kBossesRemixed);
  return *sBosses;
}
int sRush2Tier = PORT_BR2_NORMAL; // the remix's tier

constexpr const char* kRushAbout = "Every boss in story order, one fight after another, timed: from Lord Crump and "
                                   "Blooper to the Shadow Queen (16 fights). Fleeing a fight starts it again.";
constexpr const char* kRush2About =
    "Every story boss remixed, one after another, timed: new phases at 40% and 75% of the damage, built from the "
    "game's own moves, statuses, enemies and stage hazards. Each phase is told before it acts.";

bool remixOffered() { return portLabOn("boss_rush2") != 0; }

// the bosses chosen, Remixed only while it's offered
bool remixChosen() { return rushBosses() == kBossesRemixed && remixOffered(); }

// a start of the boss rush as chosen: the story's bosses, or the remix at its tier
int startChosen(const char** why) {
  std::printf("[modes] start the boss rush: %s%s\n", remixChosen() ? "Remixed, " : "Original",
              remixChosen() ? portBossRush2TierName(sRush2Tier) : "");
  std::fflush(stdout);
  return remixChosen() ? portModeStartRemix(sRush2Tier, sRushLoadout, why)
                       : portModeStart(PORT_MODE_BOSS_RUSH, sRushLoadout, why);
}

// "Start at" (portModeRushStart: the Start menu's form and the Multiplayer page's Boss rush share it)
constexpr const char* kStartAtNote = "Where the rush begins: from the start, at any boss, or with Paper Mario 64's "
                                     "bosses only (from Jr. Troopa). A best time counts only from the start.";

void startAtCombo() {
  const int count = portModeRushStartCount();
  int at = portModeRushStart();
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.0f);
  if (ImGui::BeginCombo(portTrLabel("Start at"), at == 0 ? portTr("The start (Lord Crump)")
                                                         : portTr(portModeRushStartName(at)))) {
    for (int i = 0; i < count; i++) {
      ImGui::PushID(i);
      if (ImGui::Selectable(i == 0 ? portTr("The start (Lord Crump)") : portTr(portModeRushStartName(i)), i == at)) {
        portModeRushStartSet(i);
      }
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
  ImGui::TextDisabled("%s", portTr(kStartAtNote));
}

void bossRushSection(int inGame) {
  int& sLoadout = sRushLoadout;
  readBests();
  if (remixOffered()) {
    // Bosses: Original / Remixed, and the remix's tier only while Remixed is chosen
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
    ImGui::Combo(portTrLabel("Bosses##rush"), &rushBosses(), portTrList(kBossesNames, 2), 2);
  }
  const bool remix = remixChosen();
  ImGui::TextWrapped("%s", portTr(remix ? kRush2About : kRushAbout));
  if (remix) {
    const char* tiers[PORT_BR2_TIERS];
    for (int i = 0; i < PORT_BR2_TIERS; i++) {
      tiers[i] = portTr(portBossRush2TierName(i + 1));
    }
    int tier = sRush2Tier - 1;
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
    if (ImGui::Combo(portTrLabel("Difficulty##rush2"), &tier, tiers, PORT_BR2_TIERS)) {
      sRush2Tier = tier + 1;
    }
    ImGui::TextDisabled("%s", portTr(portBossRush2TierNote(sRush2Tier)));
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
  ImGui::Combo(portTrLabel("Loadout"), &sLoadout, portTrList(kLoadouts, PORT_LOADOUT_COUNT), PORT_LOADOUT_COUNT);
  ImGui::TextDisabled("%s", portTr(sLoadout == PORT_LOADOUT_OWN  ? "Mario as he is in this file."
                                   : sLoadout == PORT_LOADOUT_MID ? "Level 15: 30 HP, 25 FP, 21 BP, Super Boots and Hammer, every "
                                                                    "partner, four Star Powers, eight items."
                                                                  : "Level 30: 60 HP, 50 FP, 51 BP, Ultra Boots and Hammer, "
                                                                    "every partner upgraded, all Star Powers, eight items."));
  ImGui::TextDisabled("%s", portTr("The loadout is lent for the run: Mario is as he was after it. Your badges stay as they are."));
  if (portModeV2On()) {
    v2Combos(); // (boss modes 2.0)
  }
  startAtCombo();
  const PortModeStatus* s = portModeStatus();
  const bool online = remix && portStateSyncLinked() != 0; // (the remix stays off online, as it was)
  ImGui::BeginDisabled(!inGame || online);
  if (s->mode != PORT_MODE_BOSS_RUSH || s->finished) {
    if (ImGui::Button(portTrLabel("Start the boss rush"))) {
      const char* why = nullptr;
      sRushSaid.set(startChosen(&why), why, kBegins);
    }
  } else if (ImGui::Button(portTrLabel("Stop the boss rush"))) {
    portModeStop();
    sRushSaid = Said();
  }
  ImGui::EndDisabled();
  if (online) {
    ImGui::TextDisabled("%s", portTr("Remixed bosses are off during online play."));
  } else if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Start it while a file is in play."));
  } else if (s->mode != PORT_MODE_BOSS_RUSH || s->finished) {
    sRushSaid.show(rushAct, kRowStart, "Boss rush");
  } else {
    sRushSaid = Said(); // (begun: the run's own line now)
  }
  if (remix) {
    for (int i = 0; i < PORT_BR2_TIERS; i++) {
      if (sBestRush2[i] != 0) {
        ImGui::Text(portTr("Best (%s): %s"), portTr(portBossRush2TierName(i + 1)), clock(sBestRush2[i]).c_str());
      }
    }
  } else {
    for (int i = 0; i < PORT_LOADOUT_COUNT; i++) {
      if (sBestRush[i] != 0) {
        ImGui::Text(portTr("Best (%s): %s"), portTr(kLoadouts[i]), clock(sBestRush[i]).c_str());
      }
    }
  }
  if (!sMessage.empty() && s->mode == PORT_MODE_BOSS_RUSH) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
  if (!remix) {
    return;
  }
  // the remix's results: each boss's time in the last run (the splits), then the remixes themselves
  bool splits = false;
  for (int i = 0; i < 16; i++) {
    splits = splits || portModeRemixSplit(i) != 0;
  }
  if (s->mode == PORT_MODE_BOSS_RUSH && s->remix > 0 && splits) {
    if (ImGui::TreeNode(portTrLabel("Results##rush2"))) {
      unsigned long long before = 0;
      for (int i = 0; i < 16; i++) {
        const unsigned long long t = portModeRemixSplit(i);
        if (t != 0) {
          ImGui::Text("%s: %s (+%s)", portTr(portModeBossName(i)), clock(t).c_str(), clock(t - before).c_str());
          before = t;
        }
      }
      ImGui::TreePop();
    }
  }
  if (ImGui::TreeNode(portTrLabel("The remixes##rush2"))) {
    for (int i = 0; i < 16; i++) {
      ImGui::TextUnformatted(portTr(portModeBossName(i)));
      ImGui::Indent();
      ImGui::TextDisabled("%s", portTr(portBossRush2PhaseLine(i, 2)));
      ImGui::TextDisabled("%s", portTr(portBossRush2PhaseLine(i, 3)));
      ImGui::Unindent();
    }
    ImGui::TreePop();
  }
}

void pitSection(int inGame) {
  readBests();
  ImGui::TextWrapped("%s", portModeV2On() ? portTr(kPitNote2)
                                          : portTr("The Glitz Pit's teams one after another, each match with a random condition (the "
                                                   "Pit's own); keep it or the run ends. The enemies get stronger each round."));
  const PortModeStatus* s = portModeStatus();
  const bool open = inGame && portModePitUnlocked();
  ImGui::BeginDisabled(!open);
  if (s->mode != PORT_MODE_ENDLESS_PIT || s->finished) {
    if (ImGui::Button(portTrLabel("Start the endless Glitz Pit"))) {
      const char* why = nullptr;
      sPitSaid.set(portModeStart(PORT_MODE_ENDLESS_PIT, PORT_LOADOUT_OWN, &why), why, kBegins);
    }
  } else if (ImGui::Button(portTrLabel("Stop"))) {
    portModeStop();
    sPitSaid = Said();
  }
  ImGui::EndDisabled();
  if (inGame && !portModePitUnlocked()) {
    ImGui::TextDisabled("%s", portTr("It opens once the story's Glitz Pit is done (chapter 3)."));
  } else if (inGame && (s->mode != PORT_MODE_ENDLESS_PIT || s->finished)) {
    sPitSaid.show(pitAct, kRowStart, "Endless Glitz Pit");
  } else {
    sPitSaid = Said();
  }
  if (sBestRound > 0) {
    ImGui::Text(portTr("Best: %d rounds"), sBestRound);
  }
  if (!sMessage.empty() && s->mode == PORT_MODE_ENDLESS_PIT) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

void refightSection(int inGame) {
  int& sLoadout = sRefightLoadout;
  ImGui::TextWrapped("%s", portModeV2On()
                               ? portTr("Practice any boss you've beaten in this file's story: then back to the room you "
                                        "were in. Nothing you spend is lost, and losing just brings you back.")
                               : portTr("Any boss you've beaten in this file's story, fought again: then back to the room you were "
                                        "in. Losing is a Game Over, as in the story (save first, or turn on Retry on Game Over)."));
  if (portPm64BossesOn()) {
    ImGui::TextDisabled("%s", portTr("Paper Mario 64's bosses can be fought any time; losing to one just brings you back."));
  }
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Choose one while a file is in play."));
    return;
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
  ImGui::Combo(portTrLabel("Loadout##refight"), &sLoadout, portTrList(kLoadouts, PORT_LOADOUT_COUNT), PORT_LOADOUT_COUNT);
  const PortModeStatus* s = portModeStatus();
  const bool running = s->mode != PORT_MODE_NONE && !s->finished;
  const bool refighting = running && s->mode == PORT_MODE_REFIGHT;
  int beaten = 0;
  // (another mode running: Fight stays pressable, and asks to leave that one first)
  ImGui::BeginDisabled(refighting);
  for (int i = 0; i < portModeBossCount(); i++) {
    const bool open = portModeBossBeaten(i) != 0;
    beaten += open ? 1 : 0;
    ImGui::PushID(i);
    ImGui::BeginDisabled(!open);
    if (ImGui::Button(portTrLabel(open ? "Fight##fight" : "Not yet##fight"), ImVec2(ImGui::GetFontSize() * 5.0f, 0.0f))) {
      const char* why = nullptr;
      sRefightBoss = i; // (a start after a leave asks the Start menu's Fight: this boss)
      sRefightSaid.set(portModeRefight(i, sLoadout, &why), why, kBegins);
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (open && portModeV2On()) {
      // boss modes 2.0: the boss's par and the medals won on it
      const int m = bossMedals(i);
      ImGui::Text("%s", portModeBossName(i));
      ImGui::SameLine();
      ImGui::TextDisabled(portTr("par %d, medals %d/3"), portModeBossPar(i), medalCount(m));
    } else if (open) {
      ImGui::TextUnformatted(portModeBossName(i));
    } else {
      ImGui::TextDisabled("%s", portModeBossName(i));
    }
    ImGui::PopID();
  }
  ImGui::EndDisabled();
  if (beaten == 0) {
    ImGui::TextDisabled("%s", portTr("No boss beaten yet on this file."));
  }
  if (!refighting) {
    sRefightSaid.show(refightAct, kRowFight, "Boss refights");
  } else {
    sRefightSaid = Said(); // (begun: the run's own line now)
  }
  if (s->mode == PORT_MODE_REFIGHT && !sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

// --- the Start menu's forms (port/include/port/pause_forms.h): the same starts as the page's ---

// Online and in replays the page holds these (what changes play stays as the run began): the Start
// menu's rows are dimmed alike
constexpr const char* kHeld = "Not during online play or a replay.";

bool held() { return portReplayActive(); }

const char* const kLoadoutNotes[PORT_LOADOUT_COUNT] = {
    "Mario as he is in this file.",
    "Level 15: 30 HP, 25 FP, 21 BP, Super Boots and Hammer, every partner, four Star Powers, eight items.",
    "Level 30: 60 HP, 50 FP, 51 BP, Ultra Boots and Hammer, every partner upgraded, all Star Powers, eight items.",
};

// a loadout row: left and right (and A) change it
PortPauseRow loadoutRow(int loadout, int id) {
  return portPauseRow("Loadout", kLoadoutNotes[loadout], kLoadouts[loadout], id, held() ? PORT_PAUSE_ROW_DIM : 0);
}

void stepLoadout(int& loadout, int dir) {
  loadout = (loadout + (dir < 0 ? PORT_LOADOUT_COUNT - 1 : 1)) % PORT_LOADOUT_COUNT;
}


// the "Start at" row: left and right change it
PortPauseRow startAtRow() {
  const int at = portModeRushStart();
  PortPauseRow r = portPauseRow("Start at", kStartAtNote, nullptr, kRowFrom, held() ? PORT_PAUSE_ROW_DIM : 0);
  std::snprintf(r.value, sizeof(r.value), "%s",
                portTrGame(at == 0 ? "The start (Lord Crump)" : portModeRushStartName(at)));
  return r;
}

void stepStartAt(int dir) {
  const int count = portModeRushStartCount();
  portModeRushStartSet((portModeRushStart() + (dir < 0 ? count - 1 : 1)) % count);
}

// boss modes 2.0's choices: the kit, the rest, the twists, stepped by left and right (A: on)
void stepV2(int id, int dir) {
  int kit = portModeV2Kit(), rest = portModeV2Rest(), tw = portModeV2Twists();
  const int d = dir < 0 ? -1 : 1;
  if (id == kRowKit) {
    kit = (kit + d + PORT_KIT_COUNT) % PORT_KIT_COUNT;
  } else if (id == kRowRest) {
    rest = (rest + d + PORT_REST_COUNT) % PORT_REST_COUNT;
  } else {
    tw = (tw + d + 4) % 4;
  }
  portModeV2Set(kit, rest, tw);
}

// the three rows (the boss rush's form, Original or Remixed)
int v2Rows(PortPauseRow* out) {
  const unsigned flags = held() ? PORT_PAUSE_ROW_DIM : 0;
  const int kit = portModeV2Kit(), rest = portModeV2Rest(), tw = portModeV2Twists();
  out[0] = portPauseRow("Badge kit", kKitNotes[kit], kKits[kit], kRowKit, flags);
  out[1] = portPauseRow("Rest between fights", kRestNote, kRests[rest], kRowRest, flags);
  out[2] = portPauseRow("Twists", kTwistNote, kTwists[tw], kRowTwist, flags);
  return 3;
}

bool running(int mode) {
  const PortModeStatus* s = portModeStatus();
  return s->mode == mode && !s->finished;
}

bool anyRunning() {
  const PortModeStatus* s = portModeStatus();
  return s->mode != PORT_MODE_NONE && !s->finished;
}

// Bosses (Original / Remixed, while the remix is offered), the remix's Difficulty (only while Remixed is chosen),
// the loadout, boss modes' kit, rest and twists, "Start at", then the start (or, running, the loadout and the stop)
int rushRows(PortPauseRow* out, int max) {
  if (max < 9) {
    return 0;
  }
  readBests();
  const unsigned flags = held() ? PORT_PAUSE_ROW_DIM : 0;
  int n = 0;
  if (running(PORT_MODE_BOSS_RUSH)) {
    out[n++] = loadoutRow(sRushLoadout, kRowLoadout);
    out[n++] = portPauseRow("Stop the boss rush", "The loadout is lent for the run: Mario is as he was after it. Your "
                            "badges stay as they are.", nullptr, kRowStop, PORT_PAUSE_ROW_CONFIRM);
    return n;
  }
  const bool remix = remixChosen();
  const bool online = remix && portStateSyncLinked() != 0;
  if (remixOffered()) {
    out[n++] = portPauseRow("Bosses", remix ? kRush2About : kRushAbout, kBossesNames[remix ? 1 : 0], kRowBosses, flags);
  }
  if (remix) {
    out[n++] = portPauseRow("Difficulty", portBossRush2TierNote(sRush2Tier), portBossRush2TierName(sRush2Tier),
                            kRowTier, flags);
  }
  out[n++] = loadoutRow(sRushLoadout, kRowLoadout);
  const bool v2 = portModeV2On() != 0;
  if (v2) {
    n += v2Rows(&out[n]); // (boss modes: the badge kit, the rest and the twists after the loadout)
  }
  out[n++] = startAtRow();
  PortPauseRow r = portPauseRow("Start the boss rush",
                                online ? "Remixed bosses are off during online play."
                                : v2   ? kMedalNote
                                : remix ? kRush2About
                                        : kRushAbout,
                                nullptr, kRowStart,
                                held() || online || anyRunning() ? PORT_PAUSE_ROW_DIM : PORT_PAUSE_ROW_CONFIRM);
  // the start's value: this computer's best (only what's drawn differs between games); under boss modes the best
  // of this setup and its medals
  if (v2) {
    readRecs();
    auto it = sRec.find(rushKey(sRushLoadout, portModeV2Kit(), portModeV2Rest(), portModeV2Twists(),
                                remix ? sRush2Tier : 0));
    if (it != sRec.end() && it->second.a != 0) {
      std::snprintf(r.value, sizeof(r.value), "%s  %d/%d", clock(it->second.a).c_str(), int(it->second.b),
                    portModeBossCount() * 3);
    }
  } else if (remix ? sBestRush2[sRush2Tier - 1] != 0 : sBestRush[sRushLoadout] != 0) {
    std::snprintf(r.value, sizeof(r.value), "%s",
                  clock(remix ? sBestRush2[sRush2Tier - 1] : sBestRush[sRushLoadout]).c_str());
  }
  out[n++] = r;
  return n;
}

const char* rushAct(int id, int dir) {
  if (held() && id != kRowStop) {
    return dir == 0 ? kHeld : nullptr;
  }
  if (id == kRowBosses) {
    rushBosses() = rushBosses() == kBossesOriginal ? kBossesRemixed : kBossesOriginal; // (two: either way flips)
    std::printf("[modes] the boss rush's bosses: %s\n", kBossesNames[rushBosses()]);
    std::fflush(stdout);
    return nullptr;
  }
  if (id == kRowTier) {
    sRush2Tier = (sRush2Tier - 1 + (dir < 0 ? PORT_BR2_TIERS - 1 : 1)) % PORT_BR2_TIERS + 1;
    return nullptr;
  }
  if (id == kRowLoadout) {
    stepLoadout(sRushLoadout, dir);
    return nullptr;
  }
  if (id == kRowFrom) {
    stepStartAt(dir);
    return nullptr;
  }
  if (id == kRowKit || id == kRowRest || id == kRowTwist) {
    stepV2(id, dir == 0 ? 1 : dir);
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  if (id == kRowStop) {
    portModeStop();
    return "The boss rush is over.";
  }
  if (anyRunning()) {
    return "Not while another mode runs.";
  }
  const char* why = nullptr;
  return startChosen(&why) ? "The boss rush starts once the menu is closed." : why;
}

const PortPauseForm kRushForm = {kTab, "Boss rush", rushRows, rushAct};

int refightRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 3) {
    return 0;
  }
  const int count = portModeBossCount();
  sRefightBoss = count > 0 ? (sRefightBoss % count + count) % count : 0;
  const bool open = portModeBossBeaten(sRefightBoss) != 0;
  out[n++] = loadoutRow(sRefightLoadout, kRowLoadout);
  PortPauseRow b = portPauseRow("Boss", open ? "Left and right choose the boss." : "Beat this boss in the story first.",
                                nullptr, kRowBoss);
  std::snprintf(b.value, sizeof(b.value), "%s%s", portTrGame(portModeBossName(sRefightBoss)),
                open ? "" : portTrGame(" (not yet)"));
  out[n++] = b;
  const bool v2 = portModeV2On() && max >= 5;
  if (v2) {
    // boss modes 2.0: the boss's par and the medals won, before the fight
    const int m = bossMedals(sRefightBoss);
    PortPauseRow par = portPauseRow("Par", "Win within this many rounds for the Par medal.", nullptr, kRowPar);
    std::snprintf(par.value, sizeof(par.value), portTrGame("%d rounds"), portModeBossPar(sRefightBoss));
    out[n++] = par;
    PortPauseRow md = portPauseRow("Medals", kMedalNote, nullptr, kRowMedals);
    std::snprintf(md.value, sizeof(md.value), "%d/3  %s", medalCount(m), medalNames(m).c_str());
    out[n++] = md;
  }
  out[n++] = portPauseRow("Fight",
                          v2 ? "Practice: fought again, then back to this room. Nothing you spend is lost, and "
                               "losing just brings you back."
                             : "Fought again, then back to this room. Losing is a Game Over, as in the story.",
                          nullptr, kRowFight,
                          open && !anyRunning() && !held() ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM);
  return n;
}

const char* refightAct(int id, int dir) {
  if (held()) {
    return dir == 0 ? kHeld : nullptr;
  }
  if (id == kRowLoadout) {
    stepLoadout(sRefightLoadout, dir);
    return nullptr;
  }
  if (id == kRowBoss) {
    sRefightBoss += dir < 0 ? -1 : 1; // (wrapped by the rows)
    return nullptr;
  }
  if (id == kRowPar || id == kRowMedals) {
    return dir == 0 ? kMedalNote : nullptr; // (to read: A says what the medals are)
  }
  if (dir != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  if (anyRunning()) {
    return "Not while another mode runs.";
  }
  const char* why = nullptr;
  return portModeRefight(sRefightBoss, sRefightLoadout, &why) ? "The fight starts once the menu is closed." : why;
}

const PortPauseForm kRefightForm = {kTab, "Boss refights", refightRows, refightAct};

int pitRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  readBests();
  if (running(PORT_MODE_ENDLESS_PIT)) {
    out[0] = portPauseRow("Stop the endless Glitz Pit", "Mario stays where he is.", nullptr, kRowStop,
                          PORT_PAUSE_ROW_CONFIRM);
    return 1;
  }
  const bool open = portModePitUnlocked() != 0;
  const bool v2 = portModeV2On() != 0;
  PortPauseRow r = portPauseRow("Start the endless Glitz Pit",
                                !open ? "It opens once the story's Glitz Pit is done (chapter 3)."
                                : v2  ? kPitNote2
                                      : "The Glitz Pit's teams one after another, each match with a random condition "
                                        "(the Pit's own); keep it or the run ends. The enemies get stronger each round.",
                                nullptr, kRowStart,
                                open && !held() && !anyRunning() ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM);
  if (v2) {
    readRecs();
    auto it = sRec.find("pit");
    if (it != sRec.end() && it->second.a > 0) {
      std::snprintf(r.value, sizeof(r.value), portTrGame("Best: %d rounds, %d fans"), int(it->second.a),
                    int(it->second.b));
    }
  } else if (sBestRound > 0) {
    std::snprintf(r.value, sizeof(r.value), portTrGame("Best: %d rounds"), sBestRound);
  }
  out[0] = r;
  return 1;
}

const char* pitAct(int id, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (held() && id != kRowStop) {
    return kHeld;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  if (id == kRowStop) {
    portModeStop();
    return "The endless Glitz Pit is over.";
  }
  if (anyRunning()) {
    return "Not while another mode runs.";
  }
  const char* why = nullptr;
  return portModeStart(PORT_MODE_ENDLESS_PIT, PORT_LOADOUT_OWN, &why) ? "The first match starts once the menu is closed."
                                                                      : why;
}

const PortPauseForm kPitForm = {kTab, "Endless Glitz Pit", pitRows, pitAct};

struct Register {
  Register() {
    portPauseAddForm(&kRushForm);
    portPauseAddForm(&kRefightForm);
    portPauseAddForm(&kPitForm);
    portSettingsAddSection(kTab, "Boss rush", nullptr, PORT_SETTING_CHANGES_PLAY, bossRushSection,
                           "boss rush bosses timer speedrun loadout modes medals par badge kit rest twists remix "
                           "remixed original phases difficulty tier normal hard expert");
    portSettingsAddSection(kTab, "Boss refights", nullptr, PORT_SETTING_CHANGES_PLAY, refightSection,
                           "boss refight rematch replay fight again bosses modes practice medals par");
    portSettingsAddSection(kTab, "Endless Glitz Pit", nullptr, PORT_SETTING_CHANGES_PLAY, pitSection,
                           "glitz pit endless arena rounds conditions modes strikes fans title match");
    portModHostAddDraw(frame, nullptr);
  }
} sRegister;

} // namespace

// modes_aurora.c's stopNow: a boss modes 2.0 run left (finished 3) gets the results an ended one does (the endless
// Pit's fans, strikes and each fight's row; a left run showed the old modes' card, grad lead #9 11-19). Called
// before the status is cleared, so the frame below never sees it finished.
extern "C" void portModeV2Left(const PortModeStatus* s) {
  readBests();
  sMessage = v2Finish(s);
  v2Results(s, sMessage);
  sLeftOnScreen = true;
  std::printf("[modes2] left: the results of mode %d at step %d\n", int(s->mode), int(s->step));
  std::fflush(stdout);
}

// modes_aurora.c: a boss rush's best before the run that just ended (its results screen's comparison), 0 none
extern "C" unsigned long long portModesRushBest(int loadout, int remix) {
  readBests();
  if (remix > 0) {
    return sBestRush2[(remix - 1) % PORT_BR2_TIERS];
  }
  return loadout >= 0 && loadout < PORT_LOADOUT_COUNT ? sBestRush[loadout] : 0;
}
