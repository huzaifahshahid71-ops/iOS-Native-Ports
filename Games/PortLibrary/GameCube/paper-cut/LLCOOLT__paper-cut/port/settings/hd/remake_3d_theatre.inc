// Remake theatre extras and the audience (read by remake_3d_stage.inc, so inside remake_3d.cpp): any remake model
// drawn where the game draws its GameCube piece by hand (a sprite quad, a textured plane, a pose with an outline
// pass), for the callers in eff_fall.c (the falling props), battle_audience.c (the crowd and what it throws) and
// battle_seq_end.c (the level-up plates), eff_fireflower_n64.c (the Fire Flower item's flower,
// Mobj_ItemFireflower_btl). The callers keep every GameCube rule (when, where, how many, colours); this file only
// loads, poses and draws. Names only: the models are read from the player's folder on device.
//
// Left the GameCube's, with the reason: the level-up's five spotlight cones (battle_stage.c batSpotDisp, moved by
// battle_seq_end.c _lvup_spot_*): their counterpart in the remake has no shape, only a spot light
// (its .light.bfres beside it), and the remake's lamps light rooms only (room_lamps.cpp
// lampsGx), so there is nothing to draw in their place; doable as battle lamps (a spot at each cone's apex along
// its axis, its alpha the dimmer) by the lighting writer. The battle item box (C1, an open clip, C2_Delete) and
// the star stone hole (a hole in the floor and its shadow; C1, an open clip, C2,
// C2_Delete): no GameCube battle piece draws a box or a hole (items are held up as icons; the Special moves'
// Crystal Star is eff_starstone, flown in above Mario by sac_*.c), so they are the remake's own staging with no
// GameCube timing to follow: not drawn.
//
// Tests: TTYD_REMAKE_THEATRE=0 leaves all of it the GameCube's; TTYD_REMAKE_THEATRE_LOG=1 logs each model's first
// draw and the animation it picked; TTYD_REMAKE_THEATRE_RATE=<r> remake frames per game frame (default 1).

#include "port/remake_theatre.h"

namespace {

struct TheatreModel {
  std::unique_ptr<Model> m;
  bool logged = false;
};
std::unordered_map<std::string, TheatreModel> sTheatreModels; // by path under the folder (kept: a few dozen)

bool theatreLog() { return envOn("TTYD_REMAKE_THEATRE_LOG"); }

bool theatreOn() {
  if (const char* e = std::getenv("TTYD_REMAKE_THEATRE"); e != nullptr && e[0] == '0') {
    return false;
  }
  return modelsOn() && !root().empty();
}

// a model under the folder with its texture sets: "<model>.M" (characters), then the shared battle sheet
Model* theatreModel(const std::string& path0) {
  const std::string path = rtNameOf(path0.c_str());
  auto it = sTheatreModels.find(path);
  if (it != sTheatreModels.end()) {
    return it->second.m.get();
  }
  const fs::path r = root();
  const fs::path tex = r / "graphics" / "textures" / "common";
  const bool character = path.rfind("character/", 0) == 0;
  std::unique_ptr<Model> m = loadModel(r / (path + ".bfres.zst"),
                                       {r / (path + ".M.bntx.zst"), tex / "default.bntx.zst"}, !character);
  if (!m) {
    RLOG("theatre: missing %s.bfres.zst (the GameCube piece is drawn instead)", path.c_str());
  } else {
    prewarm(*m); // (its textures to the decoders now, as modelFor's: not on the main thread as each shape first shows)
  }
  Model* p = m.get();
  sTheatreModels[path].m = std::move(m);
  return p;
}

const Anim* theatreAnim(Model& m, const char* anim) {
  const Anim* a = anim != nullptr && anim[0] != '\0' ? animNamed(m, anim) : nullptr;
  for (const char* n : {"C1", "#h55bbbe0e4f013c69", "Wait"}) {
    if (a == nullptr) {
      a = animNamed(m, n);
    }
  }
  if (a == nullptr && !m.anims.empty()) {
    a = &m.anims[0];
  }
  return a;
}

} // namespace

extern "C" {

int portRemake3dTheatreOn(void) { return theatreOn() ? 1 : 0; }

namespace {
float sTheatreBake = -1.0f; // the next draw's bake blend mix (portRemake3dTheatreNextBake), below 0 none
}

// (the level-up plates' fade: only over a remake battle stage, the remake rooms on; with them off the plates draw as
// the remake look always drew them. The log tells each quarter of a fade)
void portRemake3dTheatreNextBake(float mix) {
  if (!portRemake3dRoomActive()) {
    return;
  }
  sTheatreBake = mix;
  static int told = -1;
  const int q = int(std::clamp(mix, 0.0f, 1.0f) * 4.0f);
  if (q != told) {
    told = q;
    RLOG("plate bake fade: mix %.2f", double(mix));
  }
}

int portRemake3dTheatreDraw(const char* model, const char* anim, float frame, float (*matrix)[4], float (*view)[4],
                            float scale, const unsigned char* tint, int flags) {
  const float bakeMix = sTheatreBake;
  sTheatreBake = -1.0f;
  if (model == nullptr || matrix == nullptr || !theatreOn()) {
    return 0;
  }
  model = rtNameOf(model);
  Model* m = theatreModel(model);
  if (m == nullptr) {
    return 0;
  }
  if (view == nullptr) {
    return 1;
  }
  const auto t0 = std::chrono::steady_clock::now();
  const Anim* a = theatreAnim(*m, anim);
  static const float rate = [] {
    const char* e = std::getenv("TTYD_REMAKE_THEATRE_RATE");
    const float r = e != nullptr ? float(std::atof(e)) : 1.0f;
    return r > 0.0f ? r : 1.0f;
  }();
  float f = std::fmax(frame, 0.0f) * rate;
  if (a != nullptr && a->frames > 0) {
    f = (a->loop || !(flags & REMAKE_THEATRE_HOLD)) ? std::fmod(f, a->frames) : std::fmin(f, a->frames);
  }
  TheatreModel& tm = sTheatreModels[model];
  if (theatreLog() && !tm.logged) {
    tm.logged = true;
    RLOG("theatre: %s %s -> %s", model, anim != nullptr ? anim : "-", a != nullptr ? a->name.c_str() : "(bind pose)");
  }
  Pose p;
  std::vector<std::array<float, 12>> world;
  poseEval(*m, a, f, p, world);
  Mtx place, t;
  PSMTXCopy(matrix, place);
  PSMTXScale(t, (flags & REMAKE_THEATRE_MIRROR) ? -scale : scale, scale, scale);
  PSMTXConcat(place, t, place);
  DrawOpts o;
  o.paper = (flags & REMAKE_THEATRE_PAPER) != 0;
  o.lit = (flags & REMAKE_THEATRE_LIT) != 0;
  o.object = o.lit;
  o.character = o.paper; // (its own ground-shadow decal left out, as the characters')
  if (tint != nullptr) {
    o.tint = GXColor{tint[0], tint[1], tint[2], tint[3]};
  }
  if (bakeMix >= 0.0f) {
    o.bakeBlend = bakeMix;
    // (an unlit plate keeps its painted colour: read through the bake its rest went near black, the bake's sun
    // visibility about 0.2. REMAKE_GAP(12.4): the remake lights the plates in its own pass, the fade's look with it)
    o.bakeUnlit = false;
  }
  drawModel(*m, p, world, place, o, view);
  sModelAcc += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count();
  return 1;
}

float portRemake3dTheatreHeight(const char* model) {
  if (model == nullptr || root().empty()) {
    return 0.0f;
  }
  Model* m = theatreModel(model);
  return m != nullptr ? std::fmax(m->maxY - std::fmin(m->minY, 0.0f), 0.0f) : 0.0f;
}

int portRemake3dTheatreHasAnim(const char* model, const char* anim) {
  if (model == nullptr || anim == nullptr || root().empty()) {
    return 0;
  }
  Model* m = theatreModel(model);
  return m != nullptr && animNamed(*m, anim) != nullptr ? 1 : 0;
}

} // extern "C"
