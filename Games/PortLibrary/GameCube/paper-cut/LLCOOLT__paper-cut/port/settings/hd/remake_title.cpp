// Remake title: the title screen's picture behind the logo as the remake's own title scene (mobj/common:
// its sky, the ground and the five candy-striped pillars swaying, animation C1), drawn through
// remake_3d.cpp's model reader and drawer (remake_fx.h's rfx3d, as the effects' models are) when Remake menus and
// windows is on; read from the player's own extracted remake folder at run time, nothing of it shipped.
//
// The pillars sway to the music as the remake's title has them: a long sway on each of the intro's accents and a
// short one on every beat of the music after it. When those moments are and how long each sway lasts are read from
// the player's own remake title script at run time (port/remake_script.h, on the script reader's thread), never
// kept in Paper Cut; with the remake's title music not playing (or the script not read yet) they sway on their own.
#include "remake_fx.h"
#include "remake_ui.h" // uiName: the script's and model's names are keys here (port/remake_names.h)
#include "port/remake_look.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <regex>
#include <string>
#include <vector>

#include <dolphin/gx.h>
#include <dolphin/mtx.h>

#include "port/music.h"              // portMusicPlaceMs: where the title's music is
#include "port/play_as_picks.h"      // the Play as pick takes Mario's place on the stage
#include "port/luigi.h"              // PORT_PLAY_AS_*
#include "port/practice.h"           // portPracticeUserDir (the model tables' cache)
#include "port/remake_fileselect.h"  // portRemakeTitleLogoFrame
#include "port/remake_icons.h"       // portRemakeUiChosen
#include "port/remake_models.h"      // the characters' models and their clips
#include "port/remake_script.h"      // the title script's moments
#include "port/remake_script_prep.h" // (its reader's thread)
#include "port/remake_toggle.h"      // portRemakeLookHeld
#include "port/save_files.h"         // portSaveFilesFurthest

namespace {

// the scene's extent at rest (model units): the sky's plane, 16:9, from the ground line up; the ground's hem hangs a
// little below 0, under the picture's bottom edge
constexpr float kHalfW = 21.408f;
constexpr float kTop = 24.084f;
// its layers lie 0.06 to 0.24 apart in depth (sky -0.24, pillars -0.06, ground 0): scaled as x and y are, they stay
// whole units apart on the 2D camera's depth (near 1, far 32768)
constexpr const char* kFile = "mobj/common/#h9beaac77c8937953";
constexpr const char* kModel = "#h9beaac77c8937953";
constexpr const char* kAnim = "C1";
constexpr const char* kScript = "script/wld/fld/evt/#h142a4553e2f101cf.bin";
// the characters' models face left at rest: one told to face right is mirrored
constexpr bool kFacesLeftFlipped = false;

// ---- the sways' moments, from the title script (written on the reader's thread, read on the game's once ready) ----
constexpr int kMaxAccents = 64;
float sAccent[kMaxAccents]; // the intro's accents, ms from its start, rising
int sAccents;
float sBeatMs;  // the music's beat after the intro (0: none)
float sLongMs;  // a long sway (the intro's), ms
float sShortMs; // a short one (each beat's), ms
std::atomic<int> sMoments{0}; // 0 not read, 1 read, -1 not there

// every number written after key in text, into out (up to max)
void numbersAfter(const char* text, const char* key, float* out, int& n, int max) {
  const size_t kl = std::strlen(key);
  for (const char* p = text != nullptr ? std::strstr(text, key) : nullptr; p != nullptr && n < max;
       p = std::strstr(p + kl, key)) {
    char* end = nullptr;
    const float v = std::strtof(p + kl, &end);
    if (end != p + kl) {
      out[n++] = v;
    }
  }
}

bool has(const char* s, const char* part) { return s != nullptr && std::strstr(s, part) != nullptr; }

// ---- the characters on the stage (read with the moments, on the reader's thread; drawn on the game's) ----
// The title script lists who stands on the stage: a record per character (its stage place, its turn, its size, the
// way it faces, its kind of entrance, its wait) under the condition the player's furthest file must meet (how far
// its story is, the partners it has had join, Luigi's stories begun), and one routine every character runs: the
// slide in, then the hops its kind makes, and one character's own title clip. All of it read at run time.
enum AtomKind { A_TRUE, A_FALSE, A_STORY, A_PARTNER, A_LUIGI, A_PHI };
struct Atom {
  AtomKind kind = A_FALSE;
  int op = 0; // 0 ==, 1 !=, 2 <, 3 <=, 4 >, 5 >=
  long value = 0;
  bool neg = false;
};
typedef std::vector<std::vector<Atom>> Cond; // an OR of ANDs
struct StageChar {
  std::string name; // its stage record's name (= its model entry's key)
  float pos[3];
  float rotZ, scale;
  bool left;
  int kind;
  float wait; // the script's frames
  Cond cond;
};
struct Hop {
  int kind;
  float frames, dx, height;
  bool clip; // the one character's own title clip starts here
};
std::vector<StageChar> sChars;
std::vector<Hop> sHops; // in the routine's order
float sSlideFrames;
std::string sStill;   // the action every character stands in
std::string sClip;    // the one character's own title clip
std::string sClipFor; // and whose
std::atomic<int> sCharsRead{0}; // 0 not read, 1 read, -1 not there

// the partners by the game's own names for them (its unit_party_<name> files), in PartyId order
const char* const kPartnerNames[] = {"",      "christine", "nokotarou", "sanders",
                                     "yoshi", "clauda",    "vivian",    "chuchurina"};

int opOf(const std::string& o) {
  return o == "==" ? 0 : o == "!=" ? 1 : o == "<" ? 2 : o == "<=" ? 3 : o == ">" ? 4 : o == ">=" ? 5 : -1;
}
bool cmpOp(long a, int op, long b) {
  switch (op) {
  case 0: return a == b;
  case 1: return a != b;
  case 2: return a < b;
  case 3: return a <= b;
  case 4: return a > b;
  case 5: return a >= b;
  default: return false;
  }
}
std::string trim(std::string t) {
  while (!t.empty() && (t.front() == ' ' || t.front() == '"')) {
    t.erase(0, 1);
  }
  while (!t.empty() && (t.back() == ' ' || t.back() == '"')) {
    t.pop_back();
  }
  return t;
}
// splits on sep outside parentheses and quotes
std::vector<std::string> splitTop(const std::string& t, const char* sep) {
  std::vector<std::string> out;
  const size_t sl = std::strlen(sep);
  int depth = 0;
  bool q = false;
  size_t from = 0;
  for (size_t i = 0; i < t.size(); i++) {
    const char c = t[i];
    if (c == '"') {
      q = !q;
    } else if (!q && c == '(') {
      depth++;
    } else if (!q && c == ')') {
      depth--;
    } else if (!q && depth == 0 && t.compare(i, sl, sep) == 0) {
      out.push_back(t.substr(from, i - from));
      from = i + sl;
      i += sl - 1;
    }
  }
  out.push_back(t.substr(from));
  return out;
}
// the whole text in one pair of parentheses
bool wrapped(const std::string& t) {
  if (t.size() < 2 || t.front() != '(' || t.back() != ')') {
    return false;
  }
  int d = 0;
  for (size_t i = 0; i + 1 < t.size(); i++) {
    d += t[i] == '(' ? 1 : t[i] == ')' ? -1 : 0;
    if (d == 0) {
      return false;
    }
  }
  return true;
}
std::string lower(std::string t) {
  for (char& c : t) {
    c = char(std::tolower(static_cast<unsigned char>(c)));
  }
  return t;
}
// one literal of a condition's text (unknown ones never hold)
Atom atomOf(std::string t) {
  Atom a;
  while (!t.empty() && t.front() == ' ') {
    t.erase(0, 1);
  }
  while (!t.empty() && t.back() == ' ') {
    t.pop_back();
  }
  if (t == "always") {
    a.kind = A_TRUE;
    return a;
  }
  if (!t.empty() && t[0] == '!') {
    a.neg = true;
    t = t.substr(1);
  }
  static const std::regex cmpRe(R"(^(.*\)|[A-Za-z_][A-Za-z0-9_]*) (==|!=|<=|>=|<|>) ([A-Za-z0-9_.\-]+)$)");
  std::smatch m;
  std::string lhs = t, op, rhs;
  if (std::regex_match(t, m, cmpRe)) {
    lhs = m[1];
    op = m[2];
    rhs = m[3];
  }
  if (lhs.rfind("phi_", 0) == 0 && !op.empty()) {
    a.kind = A_PHI;
    a.op = opOf(op);
    a.value = std::strtol(rhs.c_str(), nullptr, 10);
  } else if (lhs.find(rtex::uiName("#h8a49fde5f4377260")) != std::string::npos && !op.empty()) {
    const int i = rtScriptSeqFind(rhs.c_str());
    if (i >= 0) {
      a.kind = A_STORY;
      a.op = opOf(op);
      a.value = rtScriptSeqToGc(i);
    }
  } else if (lhs.find(rtex::uiName("#ha97bf018007ee6fe")) != std::string::npos) {
    a.kind = A_LUIGI;
    a.op = op.empty() ? 1 : opOf(op);
    a.value = op.empty() ? 0 : std::strtol(rhs.c_str(), nullptr, 10);
  } else if (const size_t j = lhs.find("GetConfigJoin"); j != std::string::npos && op.empty()) {
    const size_t at = j + std::strlen("GetConfigJoin");
    const std::string who = lower(lhs.substr(at, lhs.find('(', at) - at));
    for (int p = 1; p < 8; p++) {
      if (who == kPartnerNames[p]) {
        a.kind = A_PARTNER;
        a.value = p;
      }
    }
  }
  return a;
}
Cond condOf(const std::string& text) {
  Cond c;
  for (std::string term : splitTop(text, "||")) {
    while (!term.empty() && term.front() == ' ') {
      term.erase(0, 1);
    }
    while (!term.empty() && term.back() == ' ') {
      term.pop_back();
    }
    while (wrapped(term)) {
      term = term.substr(1, term.size() - 2);
    }
    std::vector<Atom> all;
    for (const std::string& lit : splitTop(term, "&&")) {
      all.push_back(atomOf(lit));
    }
    c.push_back(std::move(all));
  }
  return c;
}

float num(const std::string& t) { return std::strtof(trim(t).c_str(), nullptr); }

// (the reader's thread)
void readChars(RtScript* s) {
  sChars.clear();
  sHops.clear();
  sSlideFrames = 0.0f;
  sStill.clear();
  sClip.clear();
  sClipFor.clear();
  static const std::regex recRe(
      R"re(\("([^"]*)", Vec3\(([^,()]+), ([^,()]+), ([^,()]+)\), ([^,]+), ([^,]+), ([^,]+), ([^,]+), ([^,)]+)\))re");
  static const std::regex slideRe(R"(^loop_v[0-9]+ < ([0-9.]+)$)");
  // (made at each read: they hold names the player's files give)
  const std::regex hopRe(rtex::uiName(
      R"(intplGetValue\([A-Z_]+, 0, ([-0-9.]+), \(loop_v[0-9]+ \+ #h7a538f8708dbaab7\(\)\), ([0-9.]+)\)\), \(v0\.prop\.#hf5c3739a427ca9b3\(\) \+ \(math::#ha09eadeff0657497\(.*\) \* ([-0-9.]+)\)\))"));
  static const std::regex kindRe(R"(this\.prop == ([0-9]+))");
  const std::regex whoRe(rtex::uiName(R"re(#h95d8abd5b45b4274\(v0\.prop\) == "([^"]*)")re"));
  const std::string insertCall = rtex::uiName("#h68c832b5a5146dc8"), forceClip = rtex::uiName("chr::#h96408ce9c36d0c52"),
                    brotherCall = rtex::uiName("#h3faf76efd818cebb");
  std::string clipFn;
  for (int f = 0; f < rtScriptFuncCount(s); f++) {
    const RtStmt* st = nullptr;
    const int n = rtScriptFuncStmts(s, f, &st);
    bool routine = false; // the characters' routine: the one that turns them to face a way
    for (int k = 0; k < n; k++) {
      routine = routine || (st[k].action != nullptr && std::strcmp(st[k].action, "chr::Look") == 0);
    }
    for (int k = 0; k < n; k++) {
      const char* act = st[k].action != nullptr ? st[k].action : "";
      std::string args;
      for (int a = 0; a < st[k].nArgs; a++) {
        args += std::string(a ? ", " : "") + (st[k].args[a] != nullptr ? st[k].args[a] : "?");
      }
      const std::string cond = st[k].condition != nullptr ? st[k].condition : "";
      std::smatch m;
      if (std::strstr(act, insertCall.c_str()) != nullptr && std::regex_search(args, m, recRe)) {
        // a record: (name, place, turn, size, faces left, kind, wait)
        StageChar c;
        c.name = m[1];
        c.pos[0] = num(m[2]);
        c.pos[1] = num(m[3]);
        c.pos[2] = num(m[4]);
        c.rotZ = num(m[5]);
        c.scale = num(m[6]);
        c.left = num(m[7]) != 0.0f;
        c.kind = int(num(m[8]));
        c.wait = num(m[9]);
        c.cond = condOf(cond);
        sChars.push_back(std::move(c));
        continue;
      }
      if (!routine) {
        continue;
      }
      if (forceClip == act && st[k].nArgs >= 2 && sStill.empty()) {
        sStill = trim(st[k].args[1]);
      } else if (std::strcmp(act, "chr::SetPos") == 0 && std::regex_match(cond, m, slideRe)) {
        sSlideFrames = num(m[1]);
      } else if (std::strcmp(act, "chr::SetPos") == 0 && std::regex_search(args, m, hopRe)) {
        std::smatch km;
        if (std::regex_search(cond, km, kindRe)) {
          sHops.push_back(Hop{int(num(km[1])), num(m[2]), num(m[1]), num(m[3]), false});
        }
      } else if (brotherCall == act && std::regex_search(cond, m, whoRe)) {
        std::smatch km;
        if (std::regex_search(cond, km, kindRe) && st[k].nArgs > 0) {
          sClipFor = m[1];
          sHops.push_back(Hop{int(num(km[1])), 0.0f, 0.0f, 0.0f, true});
          clipFn = trim(st[k].args[0]);
        }
      }
    }
  }
  // the one character's own clip: the first its brother routine forces
  const int cf = clipFn.empty() ? -1 : rtScriptFuncFind(s, clipFn.c_str());
  if (cf >= 0) {
    const RtStmt* st = nullptr;
    const int n = rtScriptFuncStmts(s, cf, &st);
    for (int k = 0; k < n && sClip.empty(); k++) {
      if (st[k].action != nullptr && forceClip == st[k].action && st[k].nArgs >= 2) {
        sClip = trim(st[k].args[1]);
      }
    }
  }
  std::printf("[remake title] the stage's characters from the title script: %d (an entrance of %.0f frames, %d hops, "
              "a title clip %s)\n",
              int(sChars.size()), sSlideFrames, int(sHops.size()), sClip.empty() ? "not found" : "read");
  std::fflush(stdout);
  sCharsRead = sChars.empty() || sSlideFrames <= 0.0f ? -1 : 1;
}

// (the reader's thread, under its lock, after each load)
void readMoments() {
  sMoments = 0;
  sCharsRead = 0;
  const std::string script = rtex::uiName(kScript);
  if (RtScript* fs = rtScriptLoadFolded(script.c_str())) {
    readChars(fs);
    rtScriptFree(fs);
  } else {
    sCharsRead = -1;
  }
  sAccents = 0;
  sBeatMs = sLongMs = sShortMs = 0.0f;
  RtScript* s = rtScriptLoad(script.c_str());
  const std::string longFn = rtex::uiName("#h43896e69ff226a21"), shortFn = rtex::uiName("#hcaddafbe3ec4ff0f"),
                    waitCall = rtex::uiName("#hecc99ae900e0cac5"), ctrlFn = rtex::uiName("#hcece90b2545a02c6"),
                    timeAtLeast = rtex::uiName("#h98c309a496fa2344() >= "), timeOver = rtex::uiName("#h98c309a496fa2344() / ");
  if (s == nullptr) {
    sMoments = -1;
    return;
  }
  for (int f = 0; f < rtScriptFuncCount(s); f++) {
    const char* fn = rtScriptFuncQualName(s, f);
    const RtStmt* st = nullptr;
    const int n = rtScriptFuncStmts(s, f, &st);
    // the sways themselves: each one's wait before it settles again
    const bool longSway = has(fn, longFn.c_str());
    const bool shortSway = has(fn, shortFn.c_str());
    for (int k = 0; k < n; k++) {
      const char* act = st[k].action != nullptr ? st[k].action : "";
      const char* arg0 = st[k].nArgs > 0 && st[k].args[0] != nullptr ? st[k].args[0] : "";
      if ((longSway || shortSway) && waitCall == act) {
        (longSway ? sLongMs : sShortMs) = std::strtof(arg0, nullptr);
      }
      if (longSway || shortSway || !has(fn, ctrlFn.c_str())) {
        continue;
      }
      // what sets them going: the intro's accents (the music's time at or past each) and the beat after it
      if (std::strcmp(act, "run") == 0 && has(arg0, "play_anime_long")) {
        numbersAfter(st[k].condition, timeAtLeast.c_str(), sAccent, sAccents, kMaxAccents);
      }
      if (sBeatMs <= 0.0f) {
        float beat[1];
        int nb = 0;
        numbersAfter(st[k].condition, timeOver.c_str(), beat, nb, 1);
        if (nb == 1 && beat[0] > 0.0f) {
          sBeatMs = beat[0];
        }
      }
    }
  }
  rtScriptFree(s);
  std::sort(sAccent, sAccent + sAccents);
  sAccents = int(std::unique(sAccent, sAccent + sAccents) - sAccent);
  const bool ok = sLongMs > 0.0f && (sAccents > 0 || (sBeatMs > 0.0f && sShortMs > 0.0f));
  std::printf("[remake title] the pillars' sways from the title script: %s (%d accents, beat %.1f ms, sways %.0f / "
              "%.0f ms)\n",
              ok ? "read" : "not found", sAccents, sBeatMs, sLongMs, sShortMs);
  std::fflush(stdout);
  sMoments = ok ? 1 : -1;
}

// the pillars' clip frame now from the music (at rest, 0, between the moments; from the start at each), or -1 when
// the remake's title music isn't what plays or the script isn't read
// the title script asked of the reader's thread (once; the read itself once a load)
void askScript() {
  static bool asked;
  if (!asked) {
    asked = true;
    portRemakeScriptAddHook(readMoments);
  }
  portRemakeScriptPrepStart();
}

float swayFrame() {
  askScript();
  float ms = 0.0f;
  int intro = 0;
  if (sMoments != 1 || !portMusicPlaceMs("Remake: ", &ms, &intro)) {
    return -1.0f;
  }
  float since = -1.0f, len = 0.0f;
  if (intro) {
    for (int i = 0; i < sAccents && sAccent[i] <= ms; i++) {
      since = ms - sAccent[i];
    }
    len = sLongMs;
  } else if (sBeatMs > 0.0f && sShortMs > 0.0f) {
    since = std::fmod(ms, sBeatMs);
    len = sShortMs;
  }
  // (the clip at the remake's 30 a second)
  return since >= 0.0f && since < len ? since * 0.03f : 0.0f;
}

// ---- the characters, on the game's thread ----

// the player's furthest file (the remake keeps the same in its system data): $TTYD_REMAKE_TITLE_FURTHEST
// "story,partners,luigi" (partners: PartyId bits, hex) for tests
struct Furthest {
  int story = 0;
  unsigned partners = 0;
  int luigi = 0;
};
Furthest furthestNow() {
  Furthest f;
  if (const char* e = std::getenv("TTYD_REMAKE_TITLE_FURTHEST"); e != nullptr && e[0] != '\0') {
    char* end = nullptr;
    f.story = int(std::strtol(e, &end, 10));
    if (end != nullptr && *end == ',') {
      f.partners = unsigned(std::strtoul(end + 1, &end, 16));
    }
    if (end != nullptr && *end == ',') {
      f.luigi = int(std::strtol(end + 1, nullptr, 10));
    }
    return f;
  }
  portSaveFilesFurthest(&f.story, &f.partners, &f.luigi);
  return f;
}

bool holds(const Cond& c, const Furthest& f) {
  for (const auto& term : c) {
    bool all = true;
    for (const Atom& a : term) {
      bool v = false;
      switch (a.kind) {
      case A_TRUE: v = true; break;
      case A_STORY: v = cmpOp(f.story, a.op, a.value); break;
      case A_PARTNER: v = ((f.partners >> a.value) & 1u) != 0; break;
      case A_LUIGI: v = cmpOp(f.luigi, a.op, a.value); break;
      // the script's choice among its layouts (worked out where the script reader can't follow): its fallback one
      case A_PHI: v = cmpOp(-1, a.op, a.value); break;
      default: v = false; break;
      }
      if (v == a.neg) {
        all = false;
        break;
      }
    }
    if (all) {
      return true;
    }
  }
  return false;
}

// one character drawn: its model's file and clips (from the model tables)
struct Shown {
  StageChar rec; // (a copy: the reader may read the script again)
  std::string model; // "character/pera/<file>"
  std::string still; // the clip it stands in
  std::string clip;  // its own title clip ("" none)
};
std::vector<Shown> sShown;
float sShownAt = -1.0f; // the logo frame the list was made for (made again when the title comes up again)
float sShownFrom = 0.0f; // the logo frame the stage's entrances count from: when the list was made, so characters
                         // whose script was read after the title came up still slide in as the script has them

// the model entry of a stage record: its file and the clip its action `action` plays
bool modelOf(const char* key, const char* action, std::string& model, std::string& clip) {
  const RtModelEntry* e = rtModelFind("npc", key);
  if (e == nullptr || e->files == nullptr || e->dirs == nullptr) {
    return false;
  }
  const char* sp = std::strchr(e->files, ' ');
  const char* dsp = std::strchr(e->dirs, ' ');
  model = std::string(e->dirs, dsp != nullptr ? size_t(dsp - e->dirs) : std::strlen(e->dirs)) + "/" +
          std::string(e->files, sp != nullptr ? size_t(sp - e->files) : std::strlen(e->files));
  clip.clear();
  for (int i = 0; i < e->aliasCount && clip.empty(); i++) {
    const RtModelAlias* a = rtModelAliasAt(e->firstAlias + i);
    if (a != nullptr && a->face == 0 && a->from != nullptr && a->to != nullptr && std::strcmp(a->from, action) == 0) {
      clip = a->to;
    }
  }
  return true;
}

// the stage record that is a pick's character: its name holds the pick's Japanese name ("" none)
std::string recordOfPick(int pick) {
  const char* jp = pick >= 0 && pick < PORT_PLAY_AS_COUNT ? portPickName(pick, 5, 0, 1) : nullptr;
  if (jp == nullptr || jp[0] == '\0') {
    return {};
  }
  for (const StageChar& c : sChars) {
    if (c.name.find(jp) != std::string::npos) {
      return c.name;
    }
  }
  return {};
}

void makeShown() {
  sShown.clear();
  static bool loaded;
  if (!loaded) {
    loaded = true;
    rtModelsLoad(nullptr, portPracticeUserDir());
  }
  const Furthest f = furthestNow();
  // the Play as pick takes Mario's place, and Mario the pick's (a pack: nobody in Mario's place, its own model not
  // being one of the remake's)
  const int look = portPlayAsLook();
  const std::string mario = recordOfPick(PORT_PLAY_AS_MARIO);
  const std::string pick = look == PORT_PLAY_AS_MARIO ? mario : look < PORT_PLAY_AS_COUNT ? recordOfPick(look) : "";
  for (const StageChar& c : sChars) {
    if (!holds(c.cond, f)) {
      continue;
    }
    const bool isMario = !mario.empty() && c.name == mario;
    const bool isPick = !pick.empty() && c.name == pick;
    std::string who = c.name;
    if (isMario && look != PORT_PLAY_AS_MARIO) {
      who = pick;
    } else if (isPick && look != PORT_PLAY_AS_MARIO) {
      who = mario;
    }
    if (who.empty()) {
      continue;
    }
    Shown s;
    s.rec = c;
    if (!modelOf(who.c_str(), sStill.c_str(), s.model, s.still)) {
      continue;
    }
    if (c.name == sClipFor && !sClip.empty()) {
      void* m = rfx3d::charModel(s.model.c_str());
      if (m != nullptr && rfx3d::fxAnimFrames(m, sClip.c_str()) > 0.0f) {
        s.clip = sClip;
      }
    }
    std::printf("[remake title] stage: %s as %s, standing %s%s%s\n", c.name.c_str(), s.model.c_str(),
                s.still.empty() ? "(at rest)" : s.still.c_str(), s.clip.empty() ? "" : ", its own clip ", s.clip.c_str());
    sShown.push_back(std::move(s));
  }
  std::printf("[remake title] on the stage: %d of %d characters (the furthest file: story %d, partners %x, Luigi %d; "
              "Play as %d)\n",
              int(sShown.size()), int(sChars.size()), f.story, f.partners, f.luigi, look);
  std::fflush(stdout);
}

float easeOut(float t) { return t <= 0.0f ? 0.0f : t >= 1.0f ? 1.0f : t * (2.0f - t); }

// a character at `t` script frames since the stage came up: its place (stage units) and its clip and frame
void charAt(const Shown& s, float t, float halfWStage, float pos[3], const char*& anim, float& frame) {
  const StageChar& c = s.rec;
  pos[0] = c.pos[0];
  pos[1] = c.pos[1];
  pos[2] = c.pos[2];
  anim = s.still.c_str();
  frame = 0.0f;
  float k = t - c.wait;
  // the slide in, from beyond the frame's edge on its own side
  const float from = (c.pos[0] < 0.0f ? -1.0f : 1.0f) * (halfWStage + 4.0f * c.scale);
  if (k < sSlideFrames) {
    const float u = easeOut(k / sSlideFrames);
    pos[0] = from + (c.pos[0] - from) * u;
    frame = std::max(t, 0.0f);
    return;
  }
  k -= sSlideFrames;
  float clipAt = -1.0f;
  for (const Hop& h : sHops) {
    if (h.kind != c.kind) {
      continue;
    }
    if (h.clip) {
      if (!s.clip.empty()) {
        clipAt = t - k;
      }
      continue;
    }
    if (k < h.frames) {
      const float u = k / h.frames;
      pos[0] += h.dx * easeOut(u);
      pos[1] += std::sin(u * 3.14159265f) * h.height;
      break;
    }
    pos[0] += h.dx;
    k -= h.frames;
  }
  frame = t;
  if (clipAt >= 0.0f) {
    void* m = rfx3d::charModel(s.model.c_str());
    const float len = rfx3d::fxAnimFrames(m, s.clip.c_str());
    if (t - clipAt < len) {
      anim = s.clip.c_str();
      frame = t - clipAt;
    } else {
      frame = t - clipAt - len;
    }
  }
}

void drawChars(Mtx stage, float (*view)[4], float halfWStage) {
  const float logo = portRemakeTitleLogoFrame();
  if (sCharsRead != 1 || logo < 0.0f) {
    sShownAt = -1.0f;
    return;
  }
  if (sShownAt < 0.0f || logo < sShownAt) {
    makeShown();
    sShownFrom = logo;
  }
  sShownAt = logo;
  // the script's frames are the remake's 30 a second against the game's 60
  const float t = (logo - sShownFrom) * 0.5f;
  // farthest first
  std::vector<const Shown*> order;
  for (const Shown& s : sShown) {
    order.push_back(&s);
  }
  std::stable_sort(order.begin(), order.end(),
                   [](const Shown* a, const Shown* b) { return a->rec.pos[2] < b->rec.pos[2]; });
  // one model read a frame (each takes a good part of a second): the ones still to come wait their turn, off the
  // stage at first anyway
  static std::vector<std::string> ready;
  bool readOne = false;
  for (const Shown* s : order) {
    if (std::find(ready.begin(), ready.end(), s->model) == ready.end()) {
      if (readOne) {
        continue;
      }
      readOne = true;
      ready.push_back(s->model);
    }
    void* m = rfx3d::charModel(s->model.c_str());
    if (m == nullptr) {
      continue;
    }
    float pos[3];
    const char* anim = nullptr;
    float frame = 0.0f;
    charAt(*s, t, halfWStage, pos, anim, frame);
    const float len = rfx3d::fxAnimFrames(m, anim);
    if (len > 1.0f && anim != s->clip.c_str()) {
      frame = std::fmod(frame, len);
    }
    Mtx place, r;
    PSMTXTrans(place, pos[0], pos[1], pos[2]);
    PSMTXConcat(stage, place, place);
    PSMTXRotRad(r, 'z', s->rec.rotZ * 3.14159265f / 180.0f);
    PSMTXConcat(place, r, place);
    if (s->rec.left == kFacesLeftFlipped) {
      // (mirrored, as a paper character turns: its front stays the side seen)
      PSMTXScale(r, -1.0f, 1.0f, 1.0f);
      PSMTXConcat(place, r, place);
    }
    PSMTXScale(r, s->rec.scale, s->rec.scale, 1.0f);
    PSMTXConcat(place, r, place);
    // each one's drop shadow (its shapes made of a material named for a shadow) left out: the remake's own shading of
    // it is not ported, and drawn as a plain surface it lies over the characters as pale cards
    rfx3d::charDraw(m, anim, frame, place, view, "Shadow", nullptr);
  }
}

} // namespace

/* seq_title.c disp1 (the 2D camera's projection and viewport set): the remake's title scene filling the frame
 * (halfW x halfH about the middle, the 2D camera's units; covering, its sides cut on a frame narrower than 16:9)
 * at the title's frame count `frame` (the game's 60 a second); view: the 2D camera's. 1: drawn (skip the GameCube
 * picture and its widescreen sides) */
extern "C" int portRemakeTitleBgDraw(float (*view)[4], float halfW, float halfH, float frame) {
  if (!portRemakeUiChosen() || portRemakeLookHeld() || !portRemakeLookPart(PORT_RM_TITLE)) {
    return 0;
  }
  void* model = rfx3d::fxModel(rtex::uiName(kFile).c_str(), rtex::uiName(kModel).c_str()); // (cached, a missing one too)
  if (model == nullptr) {
    return 0;
  }
  const float s = std::max(halfH / (kTop * 0.5f), halfW / kHalfW);
  Mtx place;
  PSMTXScale(place, s, s, s);
  place[1][3] = -kTop * 0.5f * s;
  const float len = rfx3d::fxAnimFrames(model, kAnim);
  float f = swayFrame();
  if (f < 0.0f) {
    // the pillars' sway on its own: the remake's 30 a second against the game's 60
    f = frame * 0.5f;
    if (len > 1.0f) {
      f = std::fmod(f, len);
    }
  } else if (len > 1.0f) {
    f = std::min(f, len - 1.0f);
  }
  const char* anims[1] = {kAnim};
  const float frames[1] = {f};
  rfx3d::fxModelDraw(model, anims, frames, 1, place, view, nullptr);
  drawChars(place, view, halfW / s);
  return 1;
}

/* remake_ui.cpp, as the 2D sets are registered (the game's start, a switch or toggle): the title script's read begun
 * now, on the reader's thread, so the title's characters and the pillars' sways are ready when the title comes up
 * rather than read only once it is drawn */
extern "C" void portRemakeTitleWarm(void) {
  if (portRemakeLookPart(PORT_RM_TITLE)) {
    askScript();
  }
}
