// Remake retarget (on by default, $TTYD_REMAKE_RETARGET=0 turns it off):
// our own motions, made for a GameCube model (Play as Luigi's c_luigi_pc), played on the Switch remake's model of the
// same character. The port poses the GameCube model every frame anyway; its parts' model matrices (now and at rest)
// drive the remake's bones through a part map, and its parts' drawings and visibility pick the remake's drawings
// through a drawing map. Nothing is baked or kept: the remake bones are posed afresh each draw, in memory, from the
// player's own files. The maps (remake_retarget_maps.inc) hold only our numbers and the remake's bone, material,
// clip and texture names.
//
// The core here knows no remake or game types, so Peach (PCH) and Bowser (KPA) take it as it is: a map of their own
// and nothing else. remake_3d.cpp calls it from its character draw.
#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace rtgt {

// a 3x4 row-major model matrix (the GameCube's Mtx, and remake_3d.cpp's bone worlds)
struct M34 {
  float m[3][4];
};

// a remake bone posed from a GameCube part: its turn and scale are the part's change from rest; its pivot either
// rides along with the part (anchor nullptr: glued to it) or stays where the anchor bone carries it (the remake's own
// proportions kept: an arm stays on the remake's shoulder, a hand on its arm). rz (degrees, counter-clockwise seen
// from the front) and d (GameCube units, model space) are fits by eye, 0 for none.
struct PartRow {
  const char* gc;     // the GameCube group's name
  const char* bone;   // the remake bone
  const char* anchor; // the remake bone that carries this one's pivot (posed first, wherever it sits), or nullptr
  float rz;
  float dx, dy, dz;
};

// a drawing: while the GameCube group is shown (shown 1) or hidden (0), and its first texture's bind step is gcTex
// (-1: any), the remake material shows the drawing (a texture name of the remake model's own). Later rows win.
struct DrawRow {
  const char* gc;
  int gcTex;
  int shown;
  const char* mat;
  const char* tex;
};

// a GameCube animation the retarget plays (field, battle or both), and the remake clip whose frame 0 gives what the
// part map leaves alone: the bones no row names, the drawings no draw row sets, the bones' visibility
enum MoveFlags : unsigned {
  kField = 1,
  kBattle = 2,
  kHammer = 4, // the hammer is attached (AttachRow) while its GameCube part shows
};
struct MoveRow {
  const char* gc;
  const char* base;
  unsigned flags;
};

// a separate remake model held in a hand while a GameCube part shows (Luigi's hammer: the remake's right-hand hammer model in his
// front hand, turned as the GameCube hammer plane turns). Its drawing: printf(texFmt, set * 3 + phase), set 0..2 by
// the GameCube animation's hammer rank (M_H_1..3 wooden, 4..6 Super, 7..9 Ultra), phase 1..3 by the GameCube part's
// bind step (phaseOf[step % 4]). length: its long side as a share of the character's remake height.
struct AttachRow {
  const char* gc;    // the GameCube part it stands for ("Hammer_pc")
  const char* model; // the remake model under the folder; nullptr: the GameCube part itself, drawn by the game over
                     // the remake model (portRemake3dRetargetKeepPart; Luigi's hammer, Peach's parasol)
  const char* hand;  // the remake bone it is held by
  const char* texFmt;
  int phaseOf[4];
  float length;
};

struct CharMap {
  const char* gcFile; // the GameCube model file (animdrv's name)
  const PartRow* parts;
  size_t nParts;
  const DrawRow* draws;
  size_t nDraws;
  const MoveRow* moves;
  size_t nMoves;
  const AttachRow* attach; // or nullptr
};

// on unless $TTYD_REMAKE_RETARGET=0
bool on();
// the map for a GameCube model file, or nullptr
const CharMap* charFor(const char* gcFile);
// the move row for a GameCube animation playing (in a battle or not), or nullptr: the remake draws it the usual way
const MoveRow* moveFor(const CharMap& c, const char* anim, bool battle);

// the GameCube pose handed over by the game's side (remake_3d_pc.c): n groups; each one's name, model matrix now
// (all zero: hidden now) and at rest (every group shown), and its first texture's bind step (-1: none)
struct GcPose {
  int n = 0;
  const char* const* names = nullptr;
  const float (*now)[3][4] = nullptr;
  const float (*rest)[3][4] = nullptr;
  const int* tex = nullptr;
};
int gcGroup(const GcPose& g, const char* name);
bool gcShown(const GcPose& g, int i);

// the remake skeleton: per bone its name, parent (-1 or an earlier bone), local matrix as the base clip's frame 0
// gives it, and its world at rest (bind); k is remake units to GameCube units (the row's scale). Out: every bone's
// world (model space, remake units). False: nothing mapped was found (the caller draws the usual way).
bool solve(const CharMap& c, const GcPose& g, float k, const std::vector<std::string>& names,
           const std::vector<int>& parent, const std::vector<M34>& local, const std::vector<M34>& rest,
           std::vector<M34>& world);

// the drawing per material name the draw rows give for this pose (material -> texture), applied in order
std::vector<std::pair<std::string, std::string>> drawings(const CharMap& c, const GcPose& g);

// the attached model's world (model space of the character, remake units) for this pose: its grip (the low end of its
// bind bounds' long side) where the hand bone (handNow: its world after solve; handRest: at bind) carries the GameCube
// part's place on the GameCube hand at rest (so the grip sits in the fist as ours does), turned as the GameCube part
// is from rest, its long side a.length x charHeight (remake units). bbMin/bbMax: the attached model's bind bounds.
// $TTYD_REMAKE_RETARGET_HAMMER="dx dy dz rz len" fits it by eye (remake units, degrees, share of height).
// False: the part is hidden now (not drawn).
bool attachWorld(const CharMap& c, const GcPose& g, float k, const M34& handNow, const M34& handRest,
                 float charHeight, const float* bbMin, const float* bbMax, M34& out);
// the attached model's drawing for the GameCube animation playing (empty: its own)
std::string attachDrawing(const AttachRow& a, const GcPose& g, const char* anim);

// matrices (3x4 affine)
M34 mul(const M34& a, const M34& b);
bool inverse(const M34& a, M34& out);

} // namespace rtgt
