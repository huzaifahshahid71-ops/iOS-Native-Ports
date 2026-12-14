// Remake maps and models: the remake's material animations and its water's look (remake_material.cpp), as
// remake_3d.cpp's drawer calls them. Names and numbers only; every value is read from the player's files.
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

#include <dolphin/gx.h>

namespace rmat {

struct Mats; // one model's material parameters and material animations

// a BFRES's first model's materials (in file order, as the drawer numbers them) and its material animations
// (FMAA: shader parameters texsrt0, emission and opacity); nullptr when it has nothing to play
std::shared_ptr<Mats> load(const uint8_t* raw, size_t size, const std::string& file);

// before a model's shapes: the animation its pose plays (nullptr: none) at that frame, the room's idle clock in
// remake frames (30 a second), the remake room's name (its per-room material sets), how many TEV stages the
// drawer set up (its own, plus its post-colour stage), that post colour, and the room's light as a direction
// towards it in view space
void begin(const Mats* m, const char* anim, float frame, float idleFrame, const char* room, int baseStages,
           GXColor post, const float lightView[3]);
// before one shape: its material, its index (normals cached by it), its model-view matrix, its normals (bone
// space, xyz each; nullptr none) and whether its material blends. Sets up the texture matrix and the extra TEV
// stages the material needs, or puts back the drawer's plain setup
void shape(const Mats* m, int mat, int shapeIndex, const float (*mv)[4], const float* nrm, size_t nrmCount,
           bool trans);
// the emission the last shape() drew with (0: none): the room light's glow marks it (port/include/port/room_light.h)
float lastEmission();
bool lastEmissionSet(); // (the last shape's material has the emission parameter)
// the last shape's emission as animated, its two values raw: x (0..10) and y (0..1). The emissive pattern program
// (remake_matclass.h exEmitSlot) glows by its pattern's alpha x x and paints the pattern's colour in by its alpha x y
void lastEmissionXY(float& x, float& y);
// the colour texture's UV transform the last shape() set (texsrt0, rows of a 2x4: u' = row 0 . (u, v, 0, 1)); false
// when it set none (identity). The deferred G-buffer reads it (port/include/port/room_deferred.h)
bool lastSrt(float out[2][4]);
// after the model: the drawer's plain setup back
void end();
// before shape(): the stages and texture coordinates in front of this one's (the drawer's, plus the material
// system's baked map, remake_matclass.cpp); begin() resets the stages to its baseStages
void baseStages(int stages, int texGens);
// the TEV stages and texture coordinates set for the shape just set up (shape()): stages after them are free
void current(int& stages, int& texGens);
// what one of the model's material animations leaves its see-through at, at a frame (held at its end): the least
// opacity over the materials the clip moves, from their base; 1 when it moves none. frames: the clip's length (0 none)
float opacityAt(const Mats* m, const char* anim, float frame, float* frames);
// one material's opacity at the end of the clip `anim` (a name or its key): 1 when the clip doesn't move it, -1 when
// the model has no such clip
float matOpacityAt(const Mats* m, const char* anim, int mat);

// the room's water: the GameCube's parts or the remake's placements (per room; $TTYD_REMAKE_WATER=gc|remake
// overrides). keepGc: a GameCube part the room keeps is still drawn (0: left out, the remake's water stands for
// it). claimRemake: a remake placement the room claims stays left out (0: drawn after all)
bool keepGc(const char* room, const char* part);
bool claimRemake(const char* room, const char* record);
// dropRemake: where the GameCube's water wins (gc), a remake water placement (its model's name: the tropical sea and
// wave models, ...) is left out even when no GameCube part claims it, so the two seas don't both draw
bool dropRemake(const char* room, const char* model);
// the names that are water: a GameCube part ("mizu", "umi" ... as a word) and a remake placement or model
bool isGcWater(const char* part);
bool isRemakeWater(const char* name);

} // namespace rmat
