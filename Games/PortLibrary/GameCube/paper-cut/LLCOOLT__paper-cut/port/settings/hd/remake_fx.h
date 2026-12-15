// Remake effects: the C++ half (remake_fx.cpp) as the game's C half (port/src/common/remake_fx_pc.c) calls it; no
// game types cross.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* start the table's sets for entry function `func` / `type` (inBattle: the effect's field or battle tag; area: the
 * map's name, "las_29": a row matches its three-letter prefix or, more specific, the whole room) at x, y, z, keyed by `effect`. 0: nothing drawn; 1: drawn, the GameCube draw can go;
 * 2: drawn in part (a model row or a missing set), keep the GameCube draw. Sets an earlier call made for the
 * same effect (an inner entry function's) stop when this one draws */
int portRemakeFxSpawn(const char* func, int type, int inBattle, const char* area, float x, float y, float z,
                      float scale, const void* effect);
/* the number an effect shows (the damage star's damage, the recovery heart's amount): its models' digits */
void portRemakeFxNumber(const void* effect, int number);
/* the effect moved: its sets follow */
void portRemakeFxMove(const void* effect, float x, float y, float z);
/* the effect's nth live set (in its table rows' order) stands at x, y, z from now on, the effect's moves no longer
 * carrying it (the stage's dry ice: its left and right sets at the left and right nozzles) */
void portRemakeFxPlace(const void* effect, int nth, float x, float y, float z);
/* the effect's own pose this frame (a PROP row's model: the Crystal Star): its yaw in degrees and alpha (0..1);
 * showModel 0: the model isn't drawn (the GameCube draws in its place); inWorld 0: the effect draws in another
 * camera (a menu's), so none of its sets draw */
void portRemakeFxPose(const void* effect, float yawDeg, float alpha, int showModel, int inWorld);
/* a PROP row's animation, picked by its effect each frame (the stage's falling props: C1 falling, C1_Hit_C2 landed,
 * C2_Delete going): a new name starts it from its first frame; `then` (or null) follows a one-time one when it
 * ends; pin 1: the model stays where it is now (its animation moves it from there) */
void portRemakeFxPropAnim(const void* effect, const char* anim, const char* then, int pin);
/* a BACKDROP row's camera (the effect's own: itemget's work->camera) and alpha (0..1) this frame */
void portRemakeFxBackdrop(const void* effect, int cam, float alpha);
/* the camera set `id` draws in (4, CAMERA_3D, unless a backdrop's effect named another) */
int portRemakeFxCamOf(unsigned id);
/* the drawing camera's projection scale (its projection's [0][0] and [1][1]), before portRemakeFxDraw */
void portRemakeFxProj(float sx, float sy);
/* the effect's particle sets turned as a whole about their origin (emitters, particles out, velocities): mirrored in
 * z first when mirrorZ, then yawDeg about y as PSMTXRotRad 'y' turns. Absolute: a later call replaces the turn.
 * Model and prop rows are left alone (portRemakeFxPose), as are a room record's own set and stage-wide sets */
void portRemakeFxTurn(const void* effect, float yawDeg, int mirrorZ);
/* the same for an aimed GameCube effect (fx writer): `frame` (row-major 3x3, orthonormal, a mirror allowed) is
 * the turn the GameCube effect draws its own local space at, and gcAxis its forward in that space (1 +x, -1 -x,
 * 2 +y, -2 -y, 3 +z, -3 -z; 0 none). Each set's authored axis (remake_fx.cpp kSetAxis) is first brought onto
 * gcAxis. Absolute: a later call replaces the turn */
void portRemakeFxTurnTo(const void* effect, const float frame[9], int gcAxis);
/* the effect is gone: its sets stop emitting and end when their particles do */
void portRemakeFxStop(const void* effect);
/* one GameCube frame: the sets of this mode (field or battle; the other mode's wait, as its effects do) step; up to
 * `max` live sets written as ids and their centres (xyz each) */
int portRemakeFxTick(const char* area, int inBattle, unsigned* ids, float* centres, int max);
/* the game's half (remake_fx_pc.c): the picture drawn so far this frame as a GX texture (a GXTexObj written to
 * texObj) and the frustum that maps a view-space place into it (s, t after the divide); 0: none */
int portRemakeFxScreen(void* texObj, float (*frustum)[4]);
/* draw set `id` seen by view (CAMERA_3D's) */
void portRemakeFxDraw(unsigned id, float (*view)[4]);
/* the room's ambient effects (rfx3d::roomFx: the remake's room effect records no GameCube effect claims) run this
 * frame: on = the remake effects are on in a field room ($TTYD_REMAKE_FX_AMBIENT=0 turns them off in the game's half) */
void portRemakeFxAmbient(int on);
/* the game's half (remake_fx_pc.c): whether the room's record `name` of set `set` draws now (the story gates the
 * remake's own scripts stand for; 1 draw, 0 not) */
int portRemakeFxAmbientGate(const char* name, const char* set);

#ifdef __cplusplus
}

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

// remake_3d.cpp's BFRES reader and model drawing, for the effects
namespace rfx3d {

// one primitive of an effect file's G3PR BFRES (model `index`): its shapes merged, the rest pose applied
struct Mesh {
  std::vector<float> pos, uv, nrm; // xyz, uv, xyz per vertex
  std::vector<uint8_t> clr;        // rgba per vertex (empty: white)
  std::vector<uint32_t> idx;       // triangles
};
bool mesh(const uint8_t* bfres, size_t size, int index, Mesh& out);

// an effect model (CMN.bfres's EffAm_*) by its file under the folder (without .bfres.zst) and its name; null: missing
void* fxModel(const char* path, const char* name);
// the model's rest-pose y range (its bounding box); false: none
bool fxModelYRange(void* model, float* lo, float* hi);
// an animation's length in frames; -1: none of that name
float fxAnimFrames(void* model, const char* anim);
// the animation loops (its own flag); false: none of that name, or it plays once
bool fxAnimLoops(void* model, const char* anim);
// the model on `place` (model to world) seen by `view`: anims[0] poses it (skeletal and visibility), the rest
// overlay their visibility (the digits), each at its frame; rgba: a tint or null; variant: a placed record's
// variant ("_party": the colour pattern's party colour, as a room's placed Mobj_SubspaceBG_Party draws) or null
void fxModelDraw(void* model, const char* const* anims, const float* frames, int n, float (*place)[4],
                 float (*view)[4], const unsigned char* rgba, const char* variant = nullptr);

// a character's model ("character/pera/MAR") with its own texture set; null: missing. Fetch it each use
void* charModel(const char* path);
// it on `place` seen by `view`, posed by its clip `anim` (null: rest) at `frame`, drawn as a character's paper parts;
// the shapes whose material's name holds shadowPrefix (null: none apart) drawn first, tinted `shadow` (rgba; null:
// left out)
void charDraw(void* model, const char* anim, float frame, float (*place)[4], float (*view)[4],
              const char* shadowPrefix = nullptr, const unsigned char* shadow = nullptr);

// the remake's own placement of the room's effects (its room effect file in data/map/<room>/: las_02's 18 candle flames, the
// lightshafts, leaks and butterflies): a set name, its place in GameCube world units (through the room's fit) and its
// size (1 = the set as authored; las_02 and las_06 draw their sconce flames at 2.4). Empty: no remake room, or none
struct RoomFx {
  std::string set;
  std::string name; // the record's own name (the set's when it has none)
  float pos[3];
  float scale;
  float rot[3]; // the record's turn (degrees, x y z) in the room model
  float yaw;    // the room's turn about y (degrees, its fit): the record turns by this, then by rot
  std::string group; // the record's +0x48: the house it is inside, a layer, or ""
  // on a placed object's joint (the record's +0x40 object, +0x38 joint): pos is that joint's place in the world and
  // turn its turn there (row-major, scale taken out); the record's own rot turns it further. The object drawn
  // somewhere else carries pos along (remake_3d.cpp fxAttachPlace)
  bool onJoint = false;
  float turn[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
};
const std::vector<RoomFx>& roomFx();
// whether roomFx()[i] shows now: a house's inside effect (its group a house of the room) only while Mario is in
// that house or at its door, as the remake shows a house's inside; every other one always
bool roomFxShown(size_t i);
// counts the changes of roomFx() (a new room's list)
unsigned roomFxGen();
// the effect models fxModel found missing are looked for again (the names arrived: remake_3d.cpp namesRetry)
void fxModelsForgetMissing();
// the effect models fxModel holds (kept for the run, every room's): how many and their bytes (the memory tally)
void fxModelsBytes(size_t& count, size_t& bytes);

// (tests: the parity dump) the live particle sets' emitters as read and drawn: one JSON object per emitter, comma
// separated (file, set, emitter, its draw path, whether drawn, blended, the render state bytes as taken, the colour
// scale, where each texture's alpha comes from, the quad pivot)
std::string dumpEmitters();

} // namespace rfx3d
#endif
