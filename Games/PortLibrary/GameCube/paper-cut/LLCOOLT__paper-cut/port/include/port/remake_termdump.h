/* (tests) The remake look's term dump (port/settings/features/room_light_termdump.cpp): one frame's per-pixel
 * lighting inputs and the room light pass's own per-term values, written as raw float32 files plus a JSON header,
 * for tools/port/remake_termcheck.py. Nothing is drawn differently unless it is on.
 *
 *  $TTYD_REMAKE_TERMDUMP=<folder>        on: the dump goes there
 *  $TTYD_REMAKE_TERMDUMP_AT=<frames>     the frame to dump, counted from the room's first lit frame (240)
 *  $TTYD_REMAKE_TERMDUMP_ISO=<mode>      what the remake room's lit shapes draw this run (one mode a run):
 *      full    as always (the default)
 *      albedo  their picture alone (no light, no baked map)
 *      bake    their baked map's texel as stored (red, green, blue; (1, 1, 0) where a shape has none)
 *      giraw   their light alone (no picture, no baked map), with only the probes' light in it
 *      iblraw  the same with only the sky's (the diffuse IBL's) light
 *      sunraw  the same with only the sun (the channel's light 0)
 *      gi, ibl, sun, lamp   drawn as always (picture and baked map), with only that light in the channel
 *  In the raw and single-light modes a lit shape with no per-vertex light of its own (objects, skinned and
 *  vertex-coloured shapes) draws black, so the tool can leave those pixels out. */
#ifndef PORT_REMAKE_TERMDUMP_H
#define PORT_REMAKE_TERMDUMP_H

#include <dolphin/gx.h>

#ifdef __cplusplus
#include <cstdint>

struct PortRoomLight;

namespace rtd {

enum Iso : int { kFull = 0, kAlbedo, kBake, kGiRaw, kIblRaw, kSunRaw, kGi, kIbl, kSun, kLamp };

// the run's mode ($TTYD_REMAKE_TERMDUMP_ISO; kFull when the dump is off)
int iso();
// (remake_3d.cpp, a lit shape's draw, its stages set) the mode's own stages in their place; true when it changed
// them (the drawer then restores its own for the next shape). giVtx: the shape has its per-vertex light
bool isoStages(bool lit, bool hasBake, bool giVtx);
// (giVtxBuild) a vertex's probes' light, its sky term and its extra (a metal's) zeroed as the mode wants
void isoVertex(float probe[3], float sky[3], float add[3]);
// (gxChannel) the lit channel's ambient colour and its lights (GX_LIGHT0 the sun, the rest the lamps)
GXColor isoAmbient(GXColor amb);
uint32_t isoLights(uint32_t mask);

// (remake_3d.cpp, the room light's inputs filled, every frame) the frame's constants; on the dump frame they are
// written and the pass is asked for its per-pixel values. view: the camera (world to view, 3x4 rows);
// toRoom: world to the remake room's axes (3x4 rows), or null; shownLut: rset::shownGx at kLutN light levels
constexpr int kLutN = 256;
float lutLevel(int i); // the light level of LUT entry i (0 .. 64, log-spaced)
void frame(const PortRoomLight& in, const float view[12], const float* toRoom, const char* room,
           unsigned roomFrame, float headroom, float probeGain, const float* shownLut);

} // namespace rtd
#endif

#endif
