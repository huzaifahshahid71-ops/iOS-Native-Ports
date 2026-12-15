// Remake maps, the room's lamps (our own): the point and spot lights of a room's lamp file in the player's own files
// (one or more scenes, read with a BFRES reader of our own from the public format), played at the game's frame
// clock, placed in the GameCube's world, the strongest few loaded into GX's lights with a stable choice, and soft
// per-pixel pools for the room's surfaces (remake_3d.cpp poolStages). Aurora only.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include <dolphin/gx.h>
#include <dolphin/mtx.h>

namespace rlamp {

// a room's placed object (a data_Mobj record: its name, its place in the remake room, its turn about up), for the
// lamps that belong to placed objects
struct Host {
  std::string record;
  float pos[3];
  float rotY;
};

// the room's lamps: <root>/map/field/<room> + the lamp file's suffix; "" none. The scene: scene0 by its exact name
// (the one the room's script switches to), else the one named for the room's light state ("..._<state>"), else the
// file's first. $TTYD_REMAKE_LAMPSCENE=<name or index> picks one for tests; $TTYD_REMAKE_LAMPSOFF=1: none
void load(const std::string& root, const std::string& room, const std::string& state = std::string(),
          const std::string& scene0 = std::string());
// the same room's lamps for another light state read now (a house's, while the room loads) and kept, so its load is
// a copy when Mario walks in; the live lamps unchanged ($TTYD_REMAKE_LAMPCACHE=0: none kept)
void prefetch(const std::string& root, const std::string& room, const std::string& state,
              const std::string& scene0 = std::string());
// how many times the lamp file has been read and parsed (load and prefetch, not the kept ones), for the perf log
unsigned fileReads();
// before the room draws: the scene's curves at `frame` (30 a second), then the lamps into the GameCube's world by the
// room's place (remake room -> world) and scale k. fixed: the room's place without a followed part's motion, for the
// lamps of the file's own table (they never move); null: place
void place(const Mtx place, float k, float frame, const float (*fixed)[4] = nullptr);
// lamps hung on bones of the room's model (a bone named the lamp's prefix + its name): find(name) gives the bone's
// index (-1 none), at(index, out) its matrix in the room model now (3x4, row-major), false none; the lamps follow
// their bones each frame by it. Returns how many were bound
int bindBones(const std::function<int(const std::string&)>& find, const std::function<bool(int, float[12])>& at);
// lamps of placed objects ("<object><the prefix><light>"): each takes its place across from the nearest record of
// its object. Returns how many were bound
int bindHosts(const std::vector<Host>& hosts);
// a placed object's own lamps (Q32 2.1, source A: its model's sibling lamp file, a lamp on each of its "Lct_<name>"
// bones), called each frame the object draws: model its model's path without ".bfres.zst" under the root; find a
// bone's index by name; at(index, out) that bone in the GameCube's world now (3x4, row-major). An object not drawn
// this frame lights nothing (a hidden model hides its lamps). subOff: its lamps' sub-multiplier 0 this frame (a
// house's own lamps while Mario is outside: the door's "<door>_C2" scene, which the house's lamp file lacks, sets each
// of its lamps to the passed 0). Returns how many of its lamps are on its bones
int objectLamps(const std::string& record, const std::string& model, const std::function<int(const std::string&)>& find,
                const std::function<bool(int, float[12])>& at, bool subOff = false);
// a lit draw's setup: the chosen lamps into GX_LIGHT1.., in view space; returns their mask (0: none)
uint32_t toGx(const Mtx view);
// the mask toGx last loaded
uint32_t mask();
// the lamps per pixel in the room light pass (room_light.cpp): passNext(on) says whether this frame's pass lit
// them, so the next frame's draws leave them out of GX and the surfaces' pools (the characters keep theirs);
// inPass(): this frame's draws do. $TTYD_REMAKE_LAMPPASS=0: never, the lamps through GX as before
void passNext(bool on);
bool inPass();
// the lamps for the pass, at most max, those nearest the eye (their reach's near side) first: each 16 floats as
// PortRoomLight.lamp lays them, in view space (view: world -> view). Returns how many
int passLamps(const Mtx view, float (*out)[16], int max);
// held(): the stable choice is on ($TTYD_REMAKE_LAMPHOLD=0 off); any(): the room has lamps (or the battle's
// level-up spot is up), so a lit draw's channel takes spot attenuation all room long and its pipeline holds
bool held();
bool any();
// any() or a light state of this room read so far (a house's, read ahead) has lamps: what the draws' lamp-dependent
// pipeline state (spot attenuation, the pools' stages) holds to, so walking into a lit house doesn't give every shape a
// new pipeline ($TTYD_REMAKE_LAMPHOLD=0 drops the hold with held())
bool anyHeld();
// the lamps whose reach touches a world box, strongest at the box first, at most max: place, reach (where its light
// is down to a tenth), colour x brightness, and a score (that brightness at the box)
// front: 1, or 0 for a lamp whose diffuse is off (its colour lights only the back term). chars: for a character
// (lamps whose channel flag says they don't light characters left out)
struct Pool {
  float p[3], end, rgb[3], score, front;
};
int pools(const float lo[3], const float hi[3], Pool* out, int max, bool chars = false);

// the lamps effects make (an emitter's light: a point or spot at the emitter or on each particle, remake_fx.cpp),
// handed in each frame in the GameCube's world, the whole list (it replaces the last): they join the room's lamps for
// the choice and the pools, keeping their place in the choice by name. Radii in GameCube units; cones full angles
// (degrees); dir the beam's way
struct FxLamp {
  std::string name;
  bool spot = false;
  float pos[3] = {}, dir[3] = {0, -1, 0}, rgb[3] = {1, 1, 1};
  float intensity = 1.0f, inner = 1.0f, outer = 5.0f, coneIn = 20.0f, coneOut = 40.0f;
};
void effectLamps(const std::vector<FxLamp>& lamps);

// (tests: the parity dump, $TTYD_REMAKE_PARITY_DUMP) every lamp in the list as this frame placed it: its name and
// kind, where it came from, its place (the GameCube's world), its colour (0..1), the parts of its brightness (the
// list's intensity, the animated intensity, the probes' lamp scale it took: 1 none) and the linear light they make
// before the channel's display step (colour x that), its radii (remake units) and cones (full angles), its flags
struct DumpLamp {
  std::string name;
  bool spot = false, fx = false, bone = false, table = false, host = false;
  float pos[3] = {}, dir[3] = {}, rgb[3] = {};
  float intensity = 0.0f, anim = 0.0f, scale = 1.0f, linear = 0.0f;
  float inner = 0.0f, outer = 0.0f, coneIn = 0.0f, coneOut = 0.0f, wrap = 1.0f, spec = 1.0f;
  bool shadow = false, noDiffuse = false, channel = false, back = true, darkFlame = false, lit = false;
  bool cookie = false;     // a cookie lamp (points), its near cut as the list's entry 5 holds it
  float cookieNear = 0.0f;
};
void dumpLamps(std::vector<DumpLamp>& out);

} // namespace rlamp
