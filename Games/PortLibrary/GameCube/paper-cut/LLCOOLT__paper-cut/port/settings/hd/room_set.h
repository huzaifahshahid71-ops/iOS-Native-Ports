// Remake maps, the room's light set (our own reader and light): the sun, sky, fog, bloom, shadow and character
// values a room's set holds in the player's own settings files, the sub-params slots laid over a set, and the channel
// light every lit remake draw takes (our tone curve, Lambert on GX). Everything is read from the player's files on
// the device at run time; the set files' 32-bit keys are file-format identifiers, their roles described here in our
// own words. Aurora only (headless: remake_3d_headless.c stubs the C entry points).
#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include <dolphin/gx.h>

namespace rset {

// one set, as the light takes it. Angles in degrees in the remake room's axes; colours linear, HDR (may pass 1)
struct Set {
  bool ok = false;
  std::string name; // the set's name (a room, a room's state set, a battle theatre or stage)
  std::string slot; // the sub-params slot laid over it ("C1".."C12"; "" none)
  // the sun: how high and its turn about up (ours when the set has none: high and to one side), its colour
  bool sunSet = false;
  float sunUp = 55.0f, sunTurn = 30.0f;
  float sunRgb[3] = {1, 1, 1};
  // the sky: its tint times its strength (skyRgb), over the diffuse cube's mean (cubeRgb; cube: read), plus a
  // constant ambient (flat: the battle theatres' even light)
  float skyRgb[3] = {1, 1, 1};
  bool cube = false;
  float cubeRgb[3] = {0, 0, 0};
  std::string cubeName; // the diffuse cube's name (its faces kept for cubeAt)
  float flat[3] = {0, 0, 0};
  float bounce = 1.0f; // the probes' (indirect light's) strength
  float shade = 0.0f;  // a lift of the probes' light some sets give (0 none; gor_01 and the battle stages 2)
  float stops = 0.0f;  // the exposure offset, in stops
  // the sun shadow: on, its own sun (else the lit one's), how dark (0..1)
  bool shadow = true, shadowOwn = false;
  float shadowUp = 0.0f, shadowTurn = 0.0f, shadowDark = 1.0f;
  // the paper characters' shadow light: on, its own direction (else the sun's), turned toward the camera to within
  // paperLimit degrees (paperFace)
  bool paper = true, paperOwn = false, paperFace = false;
  float paperUp = 60.0f, paperTurn = 30.0f, paperLimit = 60.0f;
  // fog: shown, its near and far ends (remake units), colour x strength, laid over the scene (false: added to it)
  bool fog = false;
  float fogNear = 0.0f, fogFar = 0.0f, fogRgb[3] = {0, 0, 0};
  bool fogLaid = true;
  // bloom: shown, its threshold (the scene's HDR) and strength (0..1)
  bool bloom = false;
  float bloomCut = 1.0f, bloomGain = 0.0f;
  // the vignette: shown, where it starts (a share of the half diagonal), how soft, round (else the screen's shape)
  bool vignette = false;
  float vigSize = 1.0f, vigSoft = 0.5f;
  bool vigRound = false;
  // the characters' light (their own settings file, by the room): a set read; the shares of indirect and direct
  // light, how much light changes them at all (0..1), a floor of self-light, the wrap of their lit side, an add colour
  bool chars = false;
  float chIndirect = 1.0f, chDirect = 1.0f, chLit = 1.0f, chFloor = 0.0f, chWrap = 0.5f, chAdd[3] = {0, 0, 0};
};

// the probes' light gain of the set: its bounce, lifted by its shade (ours: x (1 + shade x the tuning share))
float probeGain(const Set& s);
// the set's diffuse cube fetched at normal n (the remake room's axes, unit), turned by the room's IBL turns (degrees):
// the cube's own HDR colour there. false: no cube read for it
bool cubeAt(const Set& s, float rotH, float rotV, const float n[3], float out[3]);
// (the reflection stage) the cube `name`'s every level as stored: size x size faces, mips levels, R11G11B10 texels
// face by face (+X -X +Y -Y +Z -Z), each face's levels from the largest; false: not found in the player's files
// the IBL group's files in the game's search order: Common, the course's, the room's
std::vector<std::string> iblFiles(const std::string& set);
// an IBL slot's cube name (0 specular, 1 diffuse, 2 metal) by the environment's empty-name rules, and the name a slot
// falls back to when its name isn't found
std::string iblName(const std::string& spec, const std::string& diff, const std::string& metal, int slot);
const char* iblFallback(int slot);
bool cubeLevels(const std::string& root, const std::string& set, const std::string& name, int& size, int& mips,
                std::vector<uint32_t>& texels);
// the cube read on the worker now (rahead), kept for cubeLevels (which waits for it if still being read)
void cubeLevelsAhead(const std::string& root, const std::string& set, const std::string& name);
// while one is alive, the IBL texture files cubes are read from are kept unpacked (each cube looked up read its
// group's files again); the last one gone lets them go
struct IblHold {
  IblHold();
  ~IblHold();
  IblHold(const IblHold&) = delete;
  IblHold& operator=(const IblHold&) = delete;
};

// the set the light is on now
const Set& now();
// set `name` from the player's settings (parsed once) into now(): a name the settings hold no set for takes the
// default set's values under its own name (fallbackOn); false: none (now() unchanged)
bool read(const std::string& root, const std::string& name);
// a set load without a set of its own falls back to the default set ($TTYD_REMAKE_SETFALLBACK=0: no, as before)
bool fallbackOn();
// whether the settings hold a set `name`
bool has(const std::string& root, const std::string& name);
void clear();
// now() made again from the remake's own view of its set (room_params.h: the live block, the room's switches and
// blocks, the probes' baked sun); the read and slot calls do it themselves
void adoptNow(const std::string& root);
// now() replaced whole (a sub-params blend)
void put(const Set& s);
// the sub-params slot `slot` ("C1".."C12") of now()'s set laid over it: a value the slot has replaces the set's, one
// it lacks keeps the set's. false: no such slot (now() unchanged)
bool slot(const std::string& root, const std::string& slot);
// the first slot of now()'s set whose place is `place` ("" none)
std::string slotAt(const std::string& root, const std::string& place);

// CRC-32 (IEEE 802.3, reflected; the set files name their sets this way, and their keys: a key is the CRC-32 of its
// path in the set, so the reader in room_params.cpp names each by its role and keeps the file's number)
uint32_t crc(const char* s);

// ---- the files as they are, for room_params.cpp's reader ----
using Entries = std::vector<std::pair<uint32_t, std::string>>;
enum class Src { Room, Sub, Chara, Item };
// set `setCrc` (the CRC-32 of its name) of one of the settings files; nullptr none
const Entries* raw(const std::string& root, Src file, uint32_t setCrc);
// a sub-params key's role (the key of its first slot) and its slot (0..11); false: not a slot key
bool slotKey(const std::string& root, uint32_t key, uint32_t& first, int& slotIndex);
// a value as the files write it: a number (decimal, or a float's bits as 0x...), a list of decimals
float value(const std::string& v);
int values(const std::string& v, float* out, int max);

// ---- the channel light (ours) ----
// a light value of the scene (linear, HDR) as the channel shows it: the set's exposure offset, our tone curve (linear
// to a knee, then an exponential shoulder toward white), then the display gamma; 0..1
float shown(float hdr);
// the exposure shown() multiplies the light by first (2^(the set's stops + ours))
float exposure();
// the light's headroom (ours): with the room light pass composing the frame, the lit values go to GX at 1/h of
// their shown size (up to h, soft-shouldered) and the pass multiplies the lit pixels back by h, so a dark remake
// texture under a bright set's light reads past its own colour as the remake's HDR light does; 1: none
void setHeadroom(float h);
float headroom();
// the shown light as GX takes it (a channel's register or a vertex colour): shown(), or with headroom its HDR
// shown value over the headroom
float shownGx(float hdr);
// a lit draw's GX channel from the light it stands in: amb = shown(a), diff = shown(a + s) - shown(a), per channel,
// so N.L 0 shows a and N.L 1 shows a + s with GX's straight line between (Lambert through our tone)
void channel(const float a[3], const float s[3], GXColor& amb, GXColor& diff);
// the set's bloom threshold as the shown frame has it (bloom_aurora.c thresholds the shown frame); >= 1: only
// emissive things would reach it, so no bloom
float bloomShown();
// the environment colour a reflection that finds nothing takes: the set's sky (HDR); false without a set
bool skyColour(float out[3]);

} // namespace rset
