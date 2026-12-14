// Remake maps, battle stages (included by remake_3d.cpp after its remake-maps namespace, before the rooms' C entry
// points, which hand a battle to these).
//
// How the remake builds a battle stage (from the layouts of the player's files): the theatre is one model per rank,
// map/battle/bti_01..04.bfres (hall, side curtains, ceiling lights, props), plus separate theatre pieces placed by
// data/battle/dispos/bti/data_BattleDispos.elf (its "stages" bti_01..04: the stage floor, the audience seats, the
// speakers, the lighting frame, the valance and back drapes, the rope; the nozzles and the front curtain too). The
// set for each battle is separate models too, mobj/battle/Mobj_<area><Piece>_btl.bfres, placed by the same table
// of the area (data/battle/dispos/<area>/...: per stage, records "A1_BE_<piece>_000" = layer, side, piece; a place
// in GameCube units; the model; its states C1 and its moves ...). Models are in GameCube map-file
// units (a tenth of the world's: the theatre's floor edge sits at z 10 in both), so each is drawn at its place
// scaled 10.
//
// Here: the remake's theatre and theatre pieces stand in for the GameCube's bti_0N (the parts the battle's scripts
// use stay the GameCube's: nozzles, the iron frame, the escape wall, the spotlight), and the
// remake's set pieces for the GameCube stage objects remake_3d_stage_pair.h pairs them with (on the device, from
// the player's dispos tables and the GameCube side in remake_3d_stages.inc), following those
// objects (falling, tilting, fading, hiding) through their map objects' matrices. GameCube objects no piece takes
// stay drawn. Collision, units and scripts are untouched.
//
// Tests: TTYD_REMAKE_STAGE_LOG=1 logs the stage, each piece and its model; TTYD_REMAKE_STAGE_ONLY=theatre|set
// draws one half; TTYD_REMAKE_STAGE_REMAKEPOS=1 draws kAt pieces at the remake's places instead.

#include "remake_3d_stage.h"
#include "remake_3d_stage_pair.h"
#include "port/remake_elf.h"

namespace {

// ------------------------------------------------------------------------------------------ the GameCube side ---

enum StagePieceMode { kAt = rstage::kPairAt, kWith = rstage::kPairWith, kNear = rstage::kPairNear };
// every GameCube stage (areas sorted, then <area>_btlstage_data's order), its objects' layers and places and the
// groups fought on it; the remake's stage and pieces for each are paired on the device (stagePairs)
const std::vector<rstage::GcStage>& gcStages() {
  static const std::vector<rstage::GcStage> v = [] {
    std::vector<rstage::GcStage> s;
#define REMAKE_STAGE_GC(area, index, dir, sig, groups) s.push_back({area, index, dir, sig, groups, {}});
#define REMAKE_STAGE_OBJ(name, layer, x, z) s.back().objs.push_back({name, layer, x, z});
#include "../../src/common/remake_3d_stages.inc"
    return s;
  }();
  return v;
}

// the theatre's GameCube parts the battle's scripts use (battle_stage_object.c, sac_deka.c) that the remake has no
// piece for: still drawn. The iron frame (iron_frame, if_body, if_wire: the truss that falls over the stage once)
// and the escape wall (escape_wall, slid in at x -175 for no-escape fights): no theatre model by name, place or
// states (StgBGCoverA has no states; StgIlluminationA, the lighting tower, stands at x 210 and never falls; bti's
// tables place neither). Not the stage floor (stg_b_yuka): it is the stage's whole top, which StgFloorA stands in
// for, and kept drawn it lay in the same plane as the remake's floor and fought it for depth: the floor flashed
// between the two pictures whenever the battle's camera moved (tester, 11-24, Hooktail Castle). sac_deka's ripple
// hides it from the normal draw itself (flag 0x400001) and photographs it in the capture pass, which draws the
// GameCube's parts anyway (mapdrv.c sRemakeKururingPass), so its ripple is unchanged.
const char* const kStageKeep[] = {"iron_frame", "if_body", "if_wire", "escape_wall", nullptr};
// ... and the ones it has (packet B1): the nozzles (the remake's two, nozzle_l NozzleB and nozzle_r NozzleA in
// bti's table, at the floor's front edge; the GameCube has a third in the middle: NozzleA again) and the level-up
// spotlight (Mobj_StgLvUpSpotLightSelect, the cone that swings between the blocks: a guess, its rest pose unseen;
// only with $TTYD_REMAKE_LVUP_STAGE=0, else the remake's three fixed select lamps stand for it: lvupStageOn).
// Each is drawn at its GameCube object's matrix, so the scripts' turns, lowering and hiding carry over; the jets
// stay the effects' (effNozleEntry rows). $TTYD_REMAKE_STAGE_GCNOZZLE=1 keeps the GameCube's (the old way, A/B).
// While a nozzle fires (battle_stage_object.c _nozzle_work_effect, its 90 frames) it plays the remake's C1_Jet
// (portRemake3dStagePieceClip): only that clip, since the GameCube's matrix already turns it to aim (the remake's
// own fall, jet and get-up clips would turn it a second time). The seats (Mobj_StgSeatA-D, theatre
// pieces) play their pop-up clip when a newcomer takes the GameCube audience place nearest one (portRemake3dStageSeatPop
// from remake_audience_pc.c; the opening house, there in the first 60 frames, sits without it; seats rest up in
// C1 throughout, as now: which seats the remake keeps down, C6, for an empty place is not known). Tests:
// $TTYD_REMAKE_SEATPOP_OFF=1, _SETTLE (frames, 60), _REACH (units from the place to a seat, 60).
struct TheatreDevice {
  const char* gc;    // the GameCube stage object
  const char* model; // the remake piece (mobj/battle)
};
const TheatreDevice kTheatreDevices[] = {{"nozzle_l", "#h756b2913f3e1382b"},
                                         {"nozzle_c", "#h26582ce475ad7402"},
                                         {"nozzle_r", "#h26582ce475ad7402"},
                                         {"spotlight", "#h93c89b30bee368e2"},
                                         {nullptr, nullptr}};
bool theatreDevicesGc() { return envOn("TTYD_REMAKE_STAGE_GCNOZZLE"); }

// ------------------------------------------------------------------------------------------- the remake side ---

// a dispos table, read from the player's files through port/remake_elf.h (nothing while their remake version is
// unsupported), else from the folder root() found (a $TTYD_REMAKE_ROOT test folder)
struct Elf : rstage::StageElf {
  bool read(const std::string& rel) {
    size_t n = 0;
    if (void* b = rtRemakeReadFile(rel.c_str(), &n); b != nullptr) {
      d.assign(static_cast<const uint8_t*>(b), static_cast<const uint8_t*>(b) + n);
      std::free(b);
    } else if (root().empty() || !rtex::readFile((fs::path(root()) / rel).string(), d)) {
      return false;
    }
    return parse();
  }
};
std::string disposRel(const std::string& area) { return "data/battle/dispos/" + area + "/data_BattleDispos.elf.zst"; }

// one record of a dispos table: a theatre or set piece
struct StageRec {
  std::string name, model;
  uint32_t kind = 0;
  float pos[3]{};
  float rotY = 0; // degrees (the word at 52; set on the theatre's speakers only: a guess that it is y)
};

using rstage::kRecSize;
using rstage::kStageSize;

// the records of the remake's stage `stage` in dispos area `area` (false: no such table or stage)
bool readDispos(const std::string& area, const std::string& stage, std::vector<StageRec>& out) {
  Elf e;
  if (!e.read(disposRel(area))) {
    RLOG("stage: %s unreadable", disposRel(area).c_str());
    return false;
  }
  const Elf::Sym* tbl = e.symEnding("btlstage_tblE");
  const Elf::Sym* objs = e.symEnding("btlobject_dataE");
  if (tbl == nullptr || objs == nullptr || tbl->sec >= e.secs.size() || objs->sec >= e.secs.size()) {
    return false;
  }
  for (uint64_t r = 0; r + kStageSize <= tbl->size; r += kStageSize) {
    const uint64_t o = tbl->value + r;
    std::string nm;
    if (!e.ptr(tbl->sec, o, &nm, nullptr) || nm != stage) {
      continue;
    }
    const uint32_t cnt = e.at<uint32_t>(e.secs[tbl->sec].off + o + 40);
    uint64_t first = 0;
    if (!e.ptr(tbl->sec, o + 48, nullptr, &first) || first < objs->value) {
      return cnt == 0;
    }
    const uint64_t base = (first - objs->value) / kRecSize;
    const uint64_t secOff = e.secs[objs->sec].off;
    for (uint64_t k = base; k < base + cnt && (k + 1) * kRecSize <= objs->size; k++) {
      const uint64_t ro = objs->value + k * kRecSize;
      StageRec rec;
      e.ptr(objs->sec, ro, &rec.name, nullptr);
      e.ptr(objs->sec, ro + 16, &rec.model, nullptr);
      rec.kind = e.at<uint32_t>(secOff + ro + 12);
      for (int c = 0; c < 3; c++) {
        rec.pos[c] = e.at<float>(secOff + ro + 32 + uint64_t(c) * 4);
      }
      rec.rotY = e.at<float>(secOff + ro + 52);
      out.push_back(rec);
    }
    return true;
  }
  RLOG("stage: %s has no stage %s", disposRel(area).c_str(), stage.c_str());
  return false;
}

// ------------------------------------------------------------------------------------------------ the stage ---

struct StagePiece {
  StageRec rec;
  Model* model = nullptr;
  int anchor = -1; // into sStageAnchors (-1: still)
  int mode = kWith;
  // a clip the game starts on it (portRemake3dStagePieceClip, portRemake3dStageSeatPop): "" its rest C1
  std::string clip;
  float clipFrame = 0;   // game frames into it
  bool clipStep = false; // aged by portRemake3dStageStep and dropped once over (else its caller sets each frame)
  bool hold = false;     // the clip plays once and holds its last frame (not dropped, not looped)
  bool hidden = false;   // its hide flag: not drawn (the level-up's curtain and lamps until it shows them)
  int lvSelect = -1;     // one of the level-up's three select lamps (0 HP, 1 FP, 2 BP), else -1
  int lvScene = 0;       // ...its clip: 0 C1 (dark), 1 C1_ON_C2, 2 C2 (lit), 3 C2_OFF_C1
  // a set piece standing for TWO or more GameCube objects (eki stg3's gear piece: its first leaf sikake_01, its second
  // sikake_02): its Sync_<n> bones (n >= 2) and the untaken stage object each moves and hides with (stageExtras)
  std::vector<std::pair<int, int>> extra; // (bone, anchor; -1 none found)
  std::vector<int> extraCands;            // anchors of the stage objects no piece took (the candidates)
  bool extraDone = false;
};
struct StageAnchor {
  std::string name;
  float now[3][4]{};
  float rest[3][4]{};
  int seen = 0; // updates since the stage began (the rest is taken on the third: the first update places them)
  bool shown = false;
  uint8_t alpha = 0xFF;
};

bool sInBattleStage = false;           // a battle is on: the field room steps aside
std::unique_ptr<Model> sTheatre;       // map/battle/bti_0N
std::string sTheatreName;
Pose sTheatrePose;
std::vector<std::array<float, 12>> sTheatreWorld;
std::vector<StagePiece> sTheatrePieces; // the theatre's own pieces (floor, seats, speakers ...)
std::vector<StagePiece> sSetPieces;     // the battle's set
std::vector<StageAnchor> sStageAnchors;
std::vector<std::string> sStageKeep;    // GameCube stage objects no piece takes (still drawn)
std::unordered_map<std::string, std::unique_ptr<Model>> sStageModels; // by model name and variant
int sStageRank = 0;
unsigned sStageTick = 0; // game frames since the stage began (portRemake3dStageStep)
int sStageLvup = 0;      // the level-up's last step on this stage (portRemake3dStageLevelUp), 0 none

// The level-up on the remake's stage (the battle's level-up steps, portRemake3dStageLevelUp): the back curtain
// (record curtain_b, Mobj_StgCurtainB_btl) waits hidden; as the level-up's curtain comes down it shows and plays its
// close clip, and as the blocks come up its open clip, each once and held at its end; then the three select lamps
// (#h93c89b30bee368e2, which the remake keeps 1000 below the stage until used) stand at x -11, 0, 11.5,
// y 8, z 0 in the theatre's units and play their C1 once (their light: room_lamps.cpp). The lighting rig (record
// lighting, Mobj_StgIllumination*_btl) is never touched by it: from the battle's open it plays its still clip, C1
// (the stage scripts put every lighting piece there as the battle opens).
// $TTYD_REMAKE_LVUP_STAGE=0: none of it (the curtain left out, the select lamp drawn at the GameCube's spotlight, the
// old way); $TTYD_REMAKE_RIG_STILL=0: the rig held at frame 0 of its stopped, lights-off clip instead (as before;
// with $TTYD_REMAKE_RIG_REST=0 too, at its C1's first frame). REMAKE_GAP(12.4): the piece's stay delay before the
// still clip (the battle set's lighting delay) is not read: it plays from the open.
// REMAKE_GAP(12.4): the GameCube's level-up side curtains (its curtain fade, drawn as the theatre's side drape:
// remake_3d_chars_theatre.inc) still close and open with it; whether the remake keeps them beside its back curtain
// is not read. When the curtain and lamps go away again is not read either: both stay as their last clip left them
// until the battle ends. As a block is picked the lamps play C1_ON_C2 / C2_OFF_C1 (portRemake3dStageStep).
// REMAKE_GAP(12.4): what moves the rig later (the stage scripts' open / open light / move / shake clips) is in
// script data not read: it stays on its still clip all battle.
bool lvupStageOn() {
  static const bool on = !envOff("TTYD_REMAKE_LVUP_STAGE");
  return on;
}
constexpr const char* kLvSelectModel = "#h93c89b30bee368e2"; // (its model)
constexpr const char* kLvSelectRec[3] = {"#hd5755f7ef0df0d07", "#hd5454b7ef0b5c749", "#hd553637ef0c22d6d"};
constexpr float kLvSelectAt[3] = {-11.0f, 0.0f, 11.5f}, kLvSelectY = 8.0f, kLvSelectZ = 0.0f;
constexpr const char* kLvCurtainClose = "#h1835ed4e86acf13f", *kLvCurtainOpen = "#h778db757654f6c08";
constexpr const char* kRigRec = "#hbdb1db35f64f56c9", *kRigRest = "#h831838a93a4b5555"; // (record, rest clip)

// remake frames per game frame for the pieces' clips (as the theatre extras': $TTYD_REMAKE_THEATRE_RATE, 1)
float stageClipRate() {
  static const float rate = [] {
    const char* e = std::getenv("TTYD_REMAKE_THEATRE_RATE");
    const float r = e != nullptr ? float(std::atof(e)) : 1.0f;
    return r > 0.0f ? r : 1.0f;
  }();
  return rate;
}

bool stageLog() { return envOn("TTYD_REMAKE_STAGE_LOG"); }

// the colour word a dispos model name carries, in lower case ("<name>_Yellow_btl": "yellow"; "" none)
std::string stageColourWord(const std::string& name) {
  static const char* const kWords[] = {"Blue", "Red", "Yellow", "Green", "#h4c94355d299c42c6", "Purple", nullptr};
  std::string stem = name;
  if (stem.size() > 4 && stem.compare(stem.size() - 4, 4, "_btl") == 0) {
    stem.resize(stem.size() - 4);
  }
  std::string found;
  for (size_t a = 0; a <= stem.size();) {
    const size_t b = std::min(stem.find('_', a), stem.size());
    const std::string word = stem.substr(a, b - a);
    for (const char* const* c = kWords; *c != nullptr; c++) {
      if (a > 0 && rtNameEq(*c, word.c_str())) {
        found = word; // (the last colour word wins)
      }
    }
    a = b + 1;
  }
  for (char& ch : found) {
    ch = char(ch >= 'A' && ch <= 'Z' ? ch - 'A' + 'a' : ch);
  }
  return found;
}

// a dispos model name to its file and colour: "<name>_Blue_btl" is "<name>_btl" with its
// blue albedo texture, "<name>3_3_btl" is "<name>_btl" (guesses: other variant words,
// "_L", "_Right", "3_3", "A1", are dropped)
Model* stageModel(const std::string& name, const std::string& area) {
  auto it = sStageModels.find(name);
  if (it != sStageModels.end()) {
    return it->second.get();
  }
  const fs::path dir = fs::path(root()) / "mobj" / "battle";
  std::string stem = name, colour;
  if (stem.size() > 4 && stem.compare(stem.size() - 4, 4, "_btl") == 0) {
    stem.resize(stem.size() - 4);
  }
  static const char* const kColours[] = {"Blue", "Red", "Yellow", "Green", "#h4c94355d299c42c6", "Purple", nullptr};
  std::error_code ec;
  std::string found;
  for (std::string s = stem; !s.empty();) {
    for (std::string t = s; !t.empty();) {
      if (rtex::exists((dir / (t + "_btl.bfres.zst")).string())) {
        found = t;
        break;
      }
      if (t.back() < '0' || t.back() > '9') {
        break;
      }
      t.pop_back(); // "douRockB3" -> "douRockB"
    }
    if (!found.empty()) {
      break;
    }
    const size_t u = s.rfind('_');
    if (u == std::string::npos || u < 5) {
      break;
    }
    const std::string word = s.substr(u + 1);
    for (const char* const* c = kColours; *c != nullptr; c++) {
      if (rtNameEq(*c, word.c_str())) {
        colour = word;
      }
    }
    s.resize(u);
  }
  std::unique_ptr<Model> m;
  if (!found.empty()) {
    const fs::path tex = fs::path(root()) / "graphics" / "textures" / "common";
    m = loadModel(dir / (found + "_btl.bfres.zst"), {tex / (area + ".bntx.zst"), tex / "default.bntx.zst"}, true);
  }
  if (m && !colour.empty()) {
    const std::string want = "Main_Albedo_" + colour;
    if (texture(*m, want) != nullptr) {
      for (auto& mt : m->mats) {
        for (auto& t : mt.tex) {
          if (t.rfind("Main_Albedo_", 0) == 0) {
            t = want;
          }
        }
      }
    } else if (stageLog()) {
      RLOG("stage: %s: no %s texture (its default colour)", name.c_str(), want.c_str());
    }
  }
  if (stageLog() || !m) {
    RLOG("stage: model %s -> %s%s%s", name.c_str(), found.empty() ? "(none)" : (found + "_btl").c_str(),
         colour.empty() ? "" : ", colour ", colour.c_str());
  }
  Model* p = m.get();
  sStageModels[name] = std::move(m);
  return p;
}

int stageAnchor(const char* name) {
  if (name == nullptr || name[0] == '\0') {
    return -1;
  }
  for (size_t i = 0; i < sStageAnchors.size(); i++) {
    if (sStageAnchors[i].name == name) {
      return int(i);
    }
  }
  StageAnchor a;
  a.name = name;
  sStageAnchors.push_back(a);
  return int(sStageAnchors.size() - 1);
}

void stageClear() {
  if (!sStageModels.empty()) {
    AuroraGXSync();
  }
  sTheatrePieces.clear();
  sSetPieces.clear();
  sStageAnchors.clear();
  sStageKeep.clear();
  sStageModels.clear();
  sStageTick = 0;
  sStageLvup = 0;
  sStageAxes = false; // (the next stageDraw's)
}

// the theatre for Mario's rank, its pieces (all but the nozzles, kept the GameCube's; the level-up's back curtain and
// select lamps hidden until it shows them)
void stageTheatre(int rank) {
  char name[8];
  std::snprintf(name, sizeof(name), "bti_%02d", std::clamp(rank, 0, 3) + 1);
  if (sTheatreName != name) {
    if (sTheatre) {
      AuroraGXSync();
    }
    sTheatreName = name;
    const fs::path tex = fs::path(root()) / "graphics" / "textures" / "common";
    sTheatre = loadModel(fs::path(root()) / "map" / "battle" / (std::string(name) + ".bfres.zst"),
                         {tex / "default.bntx.zst"}, true);
    if (sTheatre) {
      poseEval(*sTheatre, nullptr, 0, sTheatrePose, sTheatreWorld);
    }
  }
  std::vector<StageRec> recs;
  readDispos("bti", name, recs);
  const bool lvup = lvupStageOn();
  static const bool rigRest = !envOff("TTYD_REMAKE_RIG_REST"), rigStill = !envOff("TTYD_REMAKE_RIG_STILL");
  for (const StageRec& r : recs) {
    // (the nozzles: below, at the GameCube's. The opening curtain is the GameCube's curtain fade, OFF_d_maku, which
    // the remake keeps as its own ui/cmn/OFF_d_maku_* models: rows in remake_3d_chars_theatre.inc. The back curtain,
    // curtain_b, is the level-up's: hidden until it closes. The select lamps parked below: placed below instead)
    const bool nozzle = r.kind == 0x11, backCurtain = r.name == "curtain_b";
    const bool lvSelect = lvup && rtNameEq(kLvSelectModel, r.model.c_str());
    if (nozzle || (backCurtain && !lvup) || lvSelect || r.model.empty()) {
      continue;
    }
    // the first theatre (rank 0, bti_01) has no lighting rig: the remake places one from the second on (A, B, C on
    // bti_02..04). bti_01's table still holds a rig record (IlluminationA at x 210, z 84), and drawn there its
    // strings of bulbs hung across the backdrop, over the hei_01 level-up's blocks (11-30).
    // $TTYD_REMAKE_RIG_SET0=1: drawn there (as before)
    static const bool rigSet0 = envOn("TTYD_REMAKE_RIG_SET0");
    if (rank <= 0 && !rigSet0 && rtNameEq(kRigRec, r.name.c_str())) {
      if (stageLog()) {
        RLOG("stage: %s's rig record %s left out (the first theatre has none)", name, r.model.c_str());
      }
      continue;
    }
    StagePiece pc;
    pc.rec = r;
    pc.model = stageModel(r.model, "default");
    if (pc.model == nullptr) {
      continue;
    }
    pc.hidden = backCurtain;
    if (rigStill && rtNameEq(kRigRec, r.name.c_str()) && animNamed(*pc.model, "C1") != nullptr) {
      pc.clip = "C1"; // (its still clip, looped while it loops)
      pc.clipStep = true;
    } else if (rigRest && rtNameEq(kRigRec, r.name.c_str()) && animNamed(*pc.model, kRigRest) != nullptr) {
      pc.clip = rtNameOf(kRigRest); // (held at its frame 0: never aged)
      pc.hold = true;
    } else if (!rigRest && rtNameEq(kRigRec, r.name.c_str()) && animNamed(*pc.model, "C1") != nullptr) {
      pc.clip = "C1"; // (its still clip, aged by the stage's steps: looped if it loops, else held at its end)
      pc.clipStep = true;
      pc.hold = !animNamed(*pc.model, "C1")->loop;
    }
    sTheatrePieces.push_back(pc);
  }
  if (lvup) {
    for (int k = 0; k < 3; k++) {
      StagePiece pc;
      pc.rec.name = rtNameOf(kLvSelectRec[k]);
      pc.rec.model = rtNameOf(kLvSelectModel);
      pc.rec.pos[0] = kLvSelectAt[k] * 10.0f, pc.rec.pos[1] = kLvSelectY * 10.0f, pc.rec.pos[2] = kLvSelectZ * 10.0f;
      pc.model = stageModel(pc.rec.model, "default");
      pc.hidden = true;
      pc.lvSelect = k;
      if (pc.model != nullptr) {
        sTheatrePieces.push_back(pc);
      }
    }
  }
  const bool gcDevices = theatreDevicesGc();
  for (const TheatreDevice* d = kTheatreDevices; d->gc != nullptr; d++) {
    StagePiece pc;
    if (lvup && std::strcmp(d->gc, "spotlight") == 0) {
      continue; // (the select lamps above stand for it: the GameCube's swinging spotlight is left out)
    }
    if (!gcDevices) {
      pc.rec.name = d->gc;
      pc.rec.model = rtNameOf(d->model);
      pc.mode = kAt;
      pc.anchor = stageAnchor(d->gc);
      pc.model = stageModel(pc.rec.model, "default");
    }
    if (pc.model != nullptr) {
      sTheatrePieces.push_back(pc);
    } else {
      sStageKeep.emplace_back(d->gc); // (no remake model, or the A/B: the GameCube's stays drawn)
    }
  }
  if (gcDevices) {
    sStageKeep.emplace_back("nozzle");
  }
}

void stageKeepUntaken(const char* sig, const std::vector<std::string>& taken);

// one area's GameCube stages (gcStages' order) with the remake's stage and pieces for each, paired from the
// player's dispos table on first use (rstage::pairArea; nothing when the area has none)
const std::vector<rstage::PairStage>& stagePairs(const std::string& area) {
  static std::unordered_map<std::string, std::vector<rstage::PairStage>> sPairs;
  auto it = sPairs.find(area);
  if (it != sPairs.end()) {
    return it->second;
  }
  std::vector<const rstage::GcStage*> gc;
  for (const rstage::GcStage& s : gcStages()) {
    if (area == s.area) {
      gc.push_back(&s);
    }
  }
  std::vector<rstage::PairStage> got(gc.size());
  Elf e;
  rstage::Dispos d;
  if (!gc.empty() && e.read(disposRel(area)) && rstage::readDisposTable(e, d)) {
    got = rstage::pairArea(gc, d);
  }
  return sPairs[area] = std::move(got);
}

// $TTYD_REMAKE_STAGE_DUMP=<file>: every area's pairing, in tools/port/gen_remake_stages.py --pairs' form (to compare)
void stageDump() {
  static bool done = false;
  const char* path = std::getenv("TTYD_REMAKE_STAGE_DUMP");
  if (done || path == nullptr || path[0] == '\0') {
    return;
  }
  done = true;
  std::string text;
  int nStage = 0, nPiece = 0;
  const auto& all = gcStages();
  for (size_t i = 0; i < all.size();) {
    std::vector<const rstage::GcStage*> gc;
    size_t j = i;
    while (j < all.size() && std::strcmp(all[j].area, all[i].area) == 0) {
      gc.push_back(&all[j++]);
    }
    rstage::dumpArea(text, gc, stagePairs(all[i].area), nStage, nPiece);
    i = j;
  }
  if (std::FILE* f = std::fopen(path, "wb"); f != nullptr) {
    std::fwrite(text.data(), 1, text.size(), f);
    std::fclose(f);
  }
  RLOG("stage: dumped %d stages, %d pieces to %s", nStage, nPiece, path);
}

// the battle's set: the remake stage the GameCube one is paired with (this area's stage first)
void stageSet(const char* area, const char* sig) {
  stageDump();
  const rstage::GcStage* pick = nullptr;
  const rstage::PairStage* pair = nullptr;
  for (const rstage::GcStage& s : gcStages()) {
    if (std::strcmp(s.sig, sig) != 0) {
      continue;
    }
    const auto& areaPairs = stagePairs(s.area); // (all of an area's stages are there: index is its place)
    if (size_t(s.index) >= areaPairs.size() || !areaPairs[size_t(s.index)].ok) {
      continue;
    }
    const rstage::PairStage& p = areaPairs[size_t(s.index)];
    if (pick == nullptr || (area != nullptr && std::strcmp(s.area, area) == 0)) {
      pick = &s;
      pair = &p;
    }
  }
  if (pick == nullptr) {
    RLOG("stage: no remake stage for %s (area %s): the GameCube's set", sig, area != nullptr ? area : "?");
    stageKeepUntaken(sig, {});
    return;
  }
  const char* rArea = pick->area; // (the remake's dispos area is the GameCube's)
  const char* rStage = pair->rStage.c_str();
  stageLook(true, sStageRank, rArea, rStage); // the stage's own light set (bti_0N_<stage>) where there is one
  std::vector<StageRec> recs;
  if (!readDispos(rArea, rStage, recs)) {
    stageKeepUntaken(sig, {});
    return;
  }
  RLOG("stage: %s[%d] as the remake's %s %s (%zu records)", pick->area, pick->index, rArea, RK(rStage), recs.size());
  std::vector<std::string> taken;
  for (const rstage::PairPiece& r : pair->pieces) {
    const StageRec* rec = nullptr;
    for (const StageRec& x : recs) {
      if (x.name == r.rec) {
        rec = &x;
      }
    }
    if (rec == nullptr || rec->model.empty()) {
      RLOG("stage: %s %s: no record %s", rArea, RK(rStage), RK(r.rec));
      continue;
    }
    StagePiece pc;
    pc.rec = *rec;
    pc.mode = r.mode;
    pc.anchor = stageAnchor(r.anchor.c_str());
    pc.model = stageModel(rec->model, rArea);
    if (pc.model == nullptr) {
      continue; // its GameCube object stays drawn
    }
    if (r.mode != kNear && !r.anchor.empty()) {
      taken.emplace_back(r.anchor);
    }
    if (stageLog()) {
      RLOG("stage: piece %s (%s) at %.0f %.0f %.0f, %s %s", rec->name.c_str(), rec->model.c_str(), rec->pos[0],
           rec->pos[1], rec->pos[2], r.mode == kAt ? "at" : r.mode == kWith ? "in place of" : "near",
           r.anchor.c_str());
    }
    sSetPieces.push_back(pc);
  }
  // the GameCube stage objects no piece took stay drawn
  stageKeepUntaken(sig, taken);
  // a kAt piece with second and later leaf bones: each may stand for another of the stage's objects (the remake's
  // battle set pieces carry two GameCube objects as two leaves: eki stg3's gears = sikake_01+02 and 03+04; the second drew
  // GameCube beside the remake's). The candidates are the untaken objects; stageExtras picks by place once the
  // anchors have rest matrices. $TTYD_REMAKE_STAGE_SYNC2=0: off (one anchor a piece, as before)
  static const bool sync2Off = envOff("TTYD_REMAKE_STAGE_SYNC2");
  if (!sync2Off) {
    const std::vector<std::string> untaken = sStageKeep;
    for (StagePiece& pc : sSetPieces) {
      if (pc.mode != kAt || pc.anchor < 0) {
        continue;
      }
      for (size_t b = 0; b < pc.model->bones.size(); b++) {
        const std::string& bn = pc.model->bones[b].name;
        if (bn.rfind("Sync_", 0) == 0 && std::atoi(bn.c_str() + 5) >= 2) {
          pc.extra.emplace_back(int(b), -1);
        }
      }
      if (pc.extra.empty()) {
        continue;
      }
      for (const std::string& u : untaken) {
        bool known = false; // (the theatre's devices and kept parts aren't set objects)
        for (const char* const* k = kStageKeep; *k != nullptr && !known; k++) {
          known = u == *k;
        }
        if (!known && u != "nozzle") {
          pc.extraCands.push_back(stageAnchor(u.c_str()));
        }
      }
    }
  }
}

// once a stage's anchors have their rest: each Sync_<n> bone of a piece takes the nearest untaken stage object (its
// origin within 0.6 of the piece's longest side, at least 30 units, of the bone's), which then isn't drawn
void stageExtras() {
  for (StagePiece& pc : sSetPieces) {
    if (pc.extraDone || pc.extra.empty()) {
      continue;
    }
    const StageAnchor& a = sStageAnchors[size_t(pc.anchor)];
    bool ready = a.seen >= 3;
    for (int c : pc.extraCands) {
      ready = ready && sStageAnchors[size_t(c)].seen >= 3;
    }
    if (!ready) {
      continue;
    }
    pc.extraDone = true;
    Pose pose;
    std::vector<std::array<float, 12>> world;
    poseEval(*pc.model, animNamed(*pc.model, "C1"), 0, pose, world);
    Mtx place, t;
    std::memcpy(place, a.rest, sizeof(Mtx));
    PSMTXRotRad(t, 'y', pc.rec.rotY * 3.14159265f / 180.0f);
    PSMTXConcat(place, t, place);
    const float longest = std::max({pc.model->bbMax[0] - pc.model->bbMin[0], pc.model->bbMax[1] - pc.model->bbMin[1],
                                    pc.model->bbMax[2] - pc.model->bbMin[2]}) *
                          10.0f;
    const float reach = std::max(30.0f, 0.6f * longest);
    for (auto& [bone, anchor] : pc.extra) {
      if (size_t(bone) >= world.size()) {
        continue;
      }
      const auto& w = world[size_t(bone)];
      Vec p{w[3], w[7], w[11]}, q;
      PSMTXMultVec(place, &p, &q);
      float best = reach;
      for (int c : pc.extraCands) {
        const StageAnchor& ca = sStageAnchors[size_t(c)];
        bool used = false;
        for (const StagePiece& o : sSetPieces) {
          for (const auto& e : o.extra) {
            used = used || e.second == c;
          }
        }
        const float dx = ca.rest[0][3] - q.x, dy = ca.rest[1][3] - q.y, dz = ca.rest[2][3] - q.z;
        const float d = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (!used && d < best) {
          best = d;
          anchor = c;
        }
      }
      if (anchor >= 0) {
        const std::string& name = sStageAnchors[size_t(anchor)].name;
        sStageKeep.erase(std::remove(sStageKeep.begin(), sStageKeep.end(), name), sStageKeep.end());
        RLOG("stage: piece %s %s moves with %s (%.0f from it)", pc.rec.name.c_str(),
             pc.model->bones[size_t(bone)].name.c_str(), name.c_str(), best);
      } else {
        RLOG("stage: piece %s %s: no untaken stage object within %.0f (still with %s)", pc.rec.name.c_str(),
             pc.model->bones[size_t(bone)].name.c_str(), reach, a.name.c_str());
      }
    }
  }
}

void stageDrawPiece(const StagePiece& pc, Mtx view, int pass) {
  Mtx place, t;
  GXColor tint{0xFF, 0xFF, 0xFF, 0xFF};
  if (pc.hidden) {
    return;
  }
  const StageAnchor* a = pc.anchor >= 0 ? &sStageAnchors[size_t(pc.anchor)] : nullptr;
  if (a != nullptr) {
    if (!a->shown || a->seen < 3 || a->alpha == 0) {
      return; // hidden (fallen, faded out), or not placed yet
    }
    tint.a = a->alpha;
  }
  static const bool remakePos = envOn("TTYD_REMAKE_STAGE_REMAKEPOS");
  if (a != nullptr && pc.mode == kAt && !remakePos) {
    // where the GameCube object is, as it moves (its matrix holds the map's 10)
    std::memcpy(place, a->now, sizeof(Mtx));
  } else {
    // at the remake's place, scaled to the world, moved as the GameCube object moved since it came to rest
    PSMTXTrans(place, pc.rec.pos[0], pc.rec.pos[1], pc.rec.pos[2]);
    PSMTXScale(t, 10.0f, 10.0f, 10.0f);
    PSMTXConcat(place, t, place);
    if (a != nullptr) {
      Mtx inv, d;
      if (PSMTXInverse(const_cast<float(*)[4]>(a->rest), inv) != 0) {
        PSMTXConcat(const_cast<float(*)[4]>(a->now), inv, d);
        PSMTXConcat(d, place, place);
      }
    }
  }
  PSMTXRotRad(t, 'y', pc.rec.rotY * 3.14159265f / 180.0f);
  PSMTXConcat(place, t, place);
  static Pose pose;
  static std::vector<std::array<float, 12>> world;
  const Anim* rest = animNamed(*pc.model, "C1"); // an object's resting state (else its bind pose)
  const Anim* play = pc.clip.empty() ? nullptr : animNamed(*pc.model, pc.clip.c_str());
  if (play != nullptr) {
    // the clip the game started (a nozzle's jet, a seat popping up): looped if it loops, else held at its end
    float f = std::fmax(pc.clipFrame, 0.0f) * stageClipRate();
    if (play->frames > 0) {
      f = play->loop && !pc.hold ? std::fmod(f, play->frames) : std::fmin(f, play->frames);
    }
    poseEval(*pc.model, play, f, pose, world);
  } else {
    poseEval(*pc.model, rest, 0, pose, world);
  }
  if (pc.rec.kind == 0x17) {
    // the stage floor holds every rank's: this rank's only
    char keep[16];
    std::snprintf(keep, sizeof(keep), "Floor_bti_%02d", sStageRank + 1);
    for (size_t b = 0; b < pc.model->bones.size(); b++) {
      const std::string& bn = pc.model->bones[b].name;
      if (bn.rfind("Floor_bti_", 0) == 0 && bn != keep) {
        pose.vis[b] = false;
      }
    }
  }
  // the Sync_<n> bones with an object of their own (stageExtras): moved by its motion since rest instead of the
  // piece's anchor's (in the model's space: place^-1 . d2 . d1^-1 . place), hidden while it is
  if (a != nullptr && !pc.extra.empty()) {
    Mtx inv1, d1, d2, inv2, placeInv, m;
    if (PSMTXInverse(const_cast<float(*)[4]>(a->rest), inv1) != 0 && PSMTXInverse(place, placeInv) != 0) {
      PSMTXConcat(const_cast<float(*)[4]>(a->now), inv1, d1);
      Mtx d1Inv;
      PSMTXInverse(d1, d1Inv);
      const size_t nb = pc.model->bones.size();
      for (const auto& [bone, anchor] : pc.extra) {
        if (anchor < 0 || size_t(bone) >= nb) {
          continue;
        }
        const StageAnchor& a2 = sStageAnchors[size_t(anchor)];
        const bool hide = !a2.shown || a2.seen < 3 || a2.alpha == 0;
        if (!hide) {
          if (PSMTXInverse(const_cast<float(*)[4]>(a2.rest), inv2) == 0) {
            continue;
          }
          PSMTXConcat(const_cast<float(*)[4]>(a2.now), inv2, d2);
          PSMTXConcat(d2, d1Inv, m);
          PSMTXConcat(m, place, m);
          PSMTXConcat(placeInv, m, m);
        }
        for (size_t b = 0; b < nb && b < world.size(); b++) {
          // (its nearest Sync with an object of its own above it, or itself, must be this bone)
          int owner = -1;
          for (int up = int(b); up >= 0 && owner < 0; up = pc.model->bones[size_t(up)].parent) {
            for (const auto& e : pc.extra) {
              if (e.first == up && e.second >= 0) {
                owner = up;
              }
            }
          }
          if (owner != bone) {
            continue;
          }
          if (hide) {
            pose.vis[b] = false;
            continue;
          }
          Mtx bw;
          std::memcpy(bw, world[b].data(), sizeof(Mtx));
          PSMTXConcat(m, bw, bw);
          std::memcpy(world[b].data(), bw, sizeof(Mtx));
        }
      }
    }
  }
  DrawOpts o;
  o.lit = true;
  o.cull = true;
  o.tint = tint;
  o.blendPass = pass;
  // the theatre's drapes (Mobj_StgCurtain*_btl: the valance over the stage's front and the back drapes) cast no
  // live sun shadow: the remake paints their shade (their own shadow picture, which the theatre bti_0N
  // carries too, on its no-sun-shadow front). Cast, the valance laid the stage set's sun (turned to the
  // audience's side) over the whole stage, and Mario, his partner and Hooktail's head drew in deep shade
  // (rf_remix_v2 01_fight). $TTYD_REMAKE_DRAPECAST=1: they cast (the old way)
  static const bool drapeCast = envOn("TTYD_REMAKE_DRAPECAST");
  o.noCast = !drapeCast && pc.model->file.find("StgCurtain") != std::string::npos;
  // the colour its record names ("_Yellow") as the draw's variant: a colour-pattern model
  // (its blue, red and yellow albedos) picks its albedo by the variant in shapeTexName, which without
  // one took the list's first, so hei's red and yellow forts and debris (stg3_x, stg4_x) all drew blue
  const std::string colour = stageColourWord(pc.rec.model);
  const bool setVariant = !colour.empty() && sDrawVariant.empty();
  if (setVariant) {
    sDrawVariant = "_" + colour;
  }
  drawModel(*pc.model, pose, world, place, o, view);
  if (setVariant) {
    sDrawVariant.clear();
  }
}

void stageDraw(Mtx view) {
  const auto t0 = std::chrono::steady_clock::now();
  portRemakeStageAnchorsUpdate(); // the GameCube objects' matrices, shown or not, colour (remake_3d_stage_pc.c)
  // the stage's units are the theatre's: the world scaled 10 (place below), so the world / 10 into them. The deferred
  // path takes them always (roomAxesOk); the GX path's probe lookups only with the stage's probes (sToRemakeOk)
  // (none while the battle's maps load and the GameCube's stage stands in: no theatre yet)
  // (battleLightOn off: the stage's units only with its probes, as before the pass took battles)
  sStageAxes = battleLightOn() && bool(sTheatre);
  if (sStageAxes || sStageGi) {
    PSMTXScale(sToRemake, 0.1f, 0.1f, 0.1f);
  }
  if (sStageGi) {
    sToRemakeOk = true;
  }
  const char* only = std::getenv("TTYD_REMAKE_STAGE_ONLY");
  const bool theatre = only == nullptr || std::strcmp(only, "theatre") == 0;
  const bool set = only == nullptr || std::strcmp(only, "set") == 0;
  if (set) {
    stageExtras();
  }
  // every model's opaque shapes, then every model's blended ones (DrawOpts::blendPass): the theatre's pieces come
  // before the set, so the set's backdrop drew over the string lights' bulbs, which write no depth
  for (int pass = 1; pass <= 2; pass++) {
    if (theatre && sTheatre) {
      // the hall in the theatre's own light (sTheatreLook), the stage's back for the set after
      const bool own = sTheatreLook.ok;
      const Light keep = sLight;
      const rset::Set stage = sLook;
      if (own) {
        // ours: the stage's light plus a share of the theatre's even ambient (all of it burned the hall white)
        static const float share = [] {
          const char* e = std::getenv("TTYD_REMAKE_THEATREAMB");
          return e != nullptr && e[0] != '\0' ? std::strtof(e, nullptr) : 0.1f;
        }();
        rset::Set hall = stage;
        for (int k = 0; k < 3; k++) {
          hall.flat[k] += share * sTheatreLook.flat[k];
        }
        rset::put(hall);
        lookLight(0.0f);
        std::memcpy(sLight.dir, keep.dir, sizeof(keep.dir)); // (the stage's sun as turned: stageLook)
      }
      Mtx place;
      PSMTXScale(place, 10.0f, 10.0f, 10.0f);
      DrawOpts o;
      o.lit = !envOn("TTYD_REMAKE_UNLIT");
      o.cull = true;
      o.blendPass = pass;
      drawModel(*sTheatre, sTheatrePose, sTheatreWorld, place, o, view);
      // the audience's seats (Mobj_StgSeat*) face away from the stage's lights and drew near black (the approved
      // stills too): ours, a dim fill from the hall, darker than the stage ($TTYD_REMAKE_SEATFILL: its share of
      // the theatre's even light, else of a white one; 0 none)
      static const float seatFill = [] {
        const char* e = std::getenv("TTYD_REMAKE_SEATFILL");
        return e != nullptr && e[0] != '\0' ? std::strtof(e, nullptr) : 0.25f;
      }();
      bool seatLit = false;
      for (const StagePiece& pc : sTheatrePieces) {
        const bool seat = pc.rec.model.find(rtNameOf("#hdb6543d296738586")) != std::string::npos;
        if (seat != seatLit && seatFill > 0.0f) {
          rset::Set fill = sLook;
          for (int k = 0; k < 3; k++) {
            const float even = own ? sTheatreLook.flat[k] : 1.0f;
            fill.flat[k] += (seat ? seatFill : -seatFill) * (even > 0.0f ? even : 1.0f);
          }
          rset::put(fill);
          const Light was = sLight;
          lookLight(0.0f);
          std::memcpy(sLight.dir, was.dir, sizeof(was.dir));
          seatLit = seat;
        }
        stageDrawPiece(pc, view, pass);
      }
      if (seatLit) {
        rset::Set back = sLook;
        for (int k = 0; k < 3; k++) {
          const float even = own ? sTheatreLook.flat[k] : 1.0f;
          back.flat[k] -= seatFill * (even > 0.0f ? even : 1.0f);
        }
        rset::put(back);
        lookLight(0.0f);
      }
      if (!own && seatLit) {
        rset::put(stage);
        sLight = keep;
      }
      if (own) {
        rset::put(stage);
        sLight = keep;
      }
    }
    if (set) {
      for (const StagePiece& pc : sSetPieces) {
        stageDrawPiece(pc, view, pass);
      }
    }
  }
  sMapAcc += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count();
}

// a GameCube part's name: 0 still drawn, 1 the remake's stage stands in for it. The battle's map is two files,
// the theatre and the set, read as one: a part is left out only when it and every part it hangs from answer 1, so
// the kept names (the scripts' theatre parts, the stage objects no piece took) keep everything under them. With no
// remake theatre (not in the folder) the GameCube's stage is drawn whole.
int stageSkip(const char* name) {
  if (!sTheatre) {
    return 0;
  }
  if (const char* e = std::getenv("TTYD_REMAKE_MAP_BOTH"); e != nullptr && e[0] == '1') {
    return 0;
  }
  for (const char* const* k = kStageKeep; *k != nullptr; k++) {
    if (std::strcmp(*k, name) == 0) {
      return 0;
    }
  }
  for (const std::string& k : sStageKeep) {
    if (k == name) {
      return 0;
    }
  }
  return 1;
}

// the stage's GameCube objects ("<map>:<name>,<name>..."), each kept unless `taken` has it
void stageKeepUntaken(const char* sig, const std::vector<std::string>& taken) {
  const char* names = std::strchr(sig, ':');
  for (const char* n = names != nullptr ? names + 1 : ""; *n != '\0';) {
    const char* e = std::strchr(n, ',');
    const std::string one = e != nullptr ? std::string(n, size_t(e - n)) : std::string(n);
    if (!one.empty() && std::find(taken.begin(), taken.end(), one) == taken.end()) {
      sStageKeep.push_back(one);
    }
    n = e != nullptr ? e + 1 : "";
  }
}

} // namespace

extern "C" {

void portRemake3dStageSet(const char* area, const char* sig, int rank) {
  stageClear();
  sInBattleStage = sig != nullptr;
  sStageRank = rank;
  stageLook(sInBattleStage, rank); // the theatre's light set in a battle, the room's again after
  if (!sInBattleStage || sig[0] == '\0' || !mapsChosen() || root().empty()) { // (chosen: see mapsChosen)
    // (sig "": the battle's maps are loading and its stage isn't known yet: the GameCube's meanwhile)
    if (sTheatre) {
      AuroraGXSync();
    }
    sTheatre.reset();
    sTheatreName.clear();
    return;
  }
  stageTheatre(rank);
  stageSet(area, sig);
}

int portRemake3dStageAnchors(void) { return int(sStageAnchors.size()); }

const char* portRemake3dStageAnchorName(int i) {
  return i >= 0 && size_t(i) < sStageAnchors.size() ? sStageAnchors[size_t(i)].name.c_str() : "";
}

void portRemake3dStageAnchor(int i, float (*mtx)[4], int shown, int alpha) {
  if (i < 0 || size_t(i) >= sStageAnchors.size()) {
    return;
  }
  StageAnchor& a = sStageAnchors[size_t(i)];
  a.shown = shown != 0 && mtx != nullptr;
  a.alpha = uint8_t(std::clamp(alpha, 0, 255));
  if (mtx == nullptr) {
    return;
  }
  std::memcpy(a.now, mtx, sizeof(a.now));
  if (a.seen < 3 && ++a.seen == 3) {
    std::memcpy(a.rest, mtx, sizeof(a.rest));
  }
}

void portRemake3dStagePieceClip(const char* gc, const char* clip, float frame) {
  if (gc == nullptr) {
    return;
  }
  clip = rtNameOf(clip);
  for (StagePiece& pc : sTheatrePieces) {
    if (pc.model == nullptr || pc.rec.name != gc) {
      continue;
    }
    if (clip == nullptr || clip[0] == '\0' || animNamed(*pc.model, clip) == nullptr) {
      pc.clip.clear(); // (back to its rest; a clip the model hasn't: the rest too)
      continue;
    }
    if (stageLog() && pc.clip != clip) {
      RLOG("stage: %s plays %s", gc, clip);
    }
    pc.clip = clip;
    pc.clipFrame = frame;
    pc.clipStep = false;
  }
}

void portRemake3dStageStep(void) {
  sStageTick++;
  for (StagePiece& pc : sTheatrePieces) {
    if (!pc.clipStep || pc.clip.empty() || pc.model == nullptr) {
      continue;
    }
    pc.clipFrame += 1.0f;
    const Anim* a = animNamed(*pc.model, pc.clip.c_str());
    if (a != nullptr && pc.hold && pc.clipFrame * stageClipRate() > a->frames) {
      pc.clipStep = false; // over: held at its end (the level-up's curtain and lamps)
    } else if (a == nullptr || (!a->loop && pc.clipFrame * stageClipRate() > a->frames)) {
      pc.clip.clear(); // over: back to its rest (C1, which a pop-up ends on)
      pc.clipStep = false;
    }
  }
  // the select lamps' clips as a block is picked (their light does the same, room_lamps.cpp): the picked one
  // C1_ON_C2 then C2 (lit), one left C2_OFF_C1 then C1. $TTYD_REMAKE_LVSELECT_CLIPS=0: C1 throughout
  static const bool selClips = !envOff("TTYD_REMAKE_LVSELECT_CLIPS");
  int sel = -1;
  if (!selClips || sStageLvup < 2 || portLvupLampState(&sel) == 0) {
    return;
  }
  for (StagePiece& pc : sTheatrePieces) {
    if (pc.lvSelect < 0 || pc.hidden || pc.model == nullptr) {
      continue;
    }
    const bool on = pc.lvSelect == sel, over = !pc.clipStep;
    const char* next = nullptr;
    int scene = pc.lvScene;
    if (on && (scene == 0 || scene == 3)) {
      next = "C1_ON_C2", scene = 1;
    } else if (!on && (scene == 1 || scene == 2)) {
      next = "C2_OFF_C1", scene = 3;
    } else if (scene == 1 && over) {
      next = "C2", scene = 2;
    } else if (scene == 3 && over) {
      next = "C1", scene = 0;
    }
    if (next == nullptr) {
      continue;
    }
    pc.lvScene = scene;
    if (animNamed(*pc.model, next) != nullptr) {
      pc.clip = next;
      pc.clipFrame = 0;
      pc.clipStep = true;
      pc.hold = true;
    }
  }
}

void portRemake3dStageLevelUp(int phase) {
  if (!lvupStageOn() || phase <= sStageLvup) {
    return;
  }
  sStageLvup = phase;
  auto play = [](StagePiece& pc, const char* clip) {
    if (pc.model == nullptr || animNamed(*pc.model, clip) == nullptr) {
      return false; // (a clip the model hasn't: left as it is)
    }
    pc.clip = rtNameOf(clip);
    pc.clipFrame = 0;
    pc.clipStep = true;
    pc.hold = true;
    pc.hidden = false;
    if (stageLog()) {
      RLOG("stage: level-up %s plays %s", pc.rec.name.c_str(), pc.clip.c_str());
    }
    return true;
  };
  for (StagePiece& pc : sTheatrePieces) {
    if (pc.rec.name == "curtain_b" && (phase == 1 || phase == 2)) {
      play(pc, phase == 1 ? kLvCurtainClose : kLvCurtainOpen);
    } else if (pc.lvSelect >= 0 && phase == 2 && !play(pc, "C1")) {
      pc.hidden = false; // (no C1 of its own: shown at its rest)
    }
  }
}

int portRemake3dStageLvupCurtain(void) {
  if (!sInBattleStage || !sTheatre || !lvupStageOn()) {
    return 0;
  }
  for (const StagePiece& pc : sTheatrePieces) {
    if (pc.model != nullptr && pc.rec.name == "curtain_b") {
      return 1;
    }
  }
  return 0;
}

void portRemake3dStageSeatPop(float x, float z) {
  // the opening house sits down before the curtain rises: only those who come in after pop their seat
  auto num = [](const char* k, float def) {
    const char* e = std::getenv(k);
    return e != nullptr && e[0] != '\0' ? float(std::atof(e)) : def;
  };
  static const unsigned settle = unsigned(std::max(0.0f, num("TTYD_REMAKE_SEATPOP_SETTLE", 60.0f)));
  static const float reach = num("TTYD_REMAKE_SEATPOP_REACH", 60.0f);
  if (envOn("TTYD_REMAKE_SEATPOP_OFF") || sStageTick < settle) {
    return;
  }
  StagePiece* best = nullptr;
  float bestD = reach * reach;
  for (StagePiece& pc : sTheatrePieces) {
    if (pc.model == nullptr || pc.rec.model.find(rtNameOf("#hdb6543d296738586")) == std::string::npos) {
      continue;
    }
    const float dx = pc.rec.pos[0] - x, dz = pc.rec.pos[2] - z, d = dx * dx + dz * dz;
    if (d <= bestD) {
      bestD = d;
      best = &pc;
    }
  }
  if (best == nullptr || !best->clip.empty() || animNamed(*best->model, "#hb2fc307322e2cf86") == nullptr) {
    return; // no seat by that place, or it is already popping
  }
  if (stageLog()) {
    RLOG("stage: seat %s (%s) pops up for a newcomer at %.0f %.0f", best->rec.name.c_str(), best->rec.model.c_str(),
         x, z);
  }
  best->clip = rtNameOf("#hb2fc307322e2cf86");
  best->clipFrame = 0;
  best->clipStep = true;
}

} // extern "C"

// the theatre's other remake pieces drawn where the game draws its own by hand (falling props, the audience, the
// level-up plates)
#include "remake_3d_theatre.inc"
