#pragma once
// The remake look's pipe-link fade (port/settings/features/room_offscreen.cpp): the off-screen scene's drop shadow
// as the remake sets it up for a pipe. The GameCube's fade driver keeps its timing and its own sheet (the screen
// capture on OFF_d_dokan_*); this side works out, per pipe fade, what the remake's off-screen scene and drop shadow
// use: the pipe sheet's capture parameters (which always replace the room's), the light, the light view (a
// perspective view k units up the light, looking at the origin), the blur weights and steps, and the receivers'
// constants. Behind the deferred path; $TTYD_REMAKE_OFFS_LOG=1 logs them once per pipe fade. The formulas are
// port/include/port/remake_offs_math.h's.
#ifdef __cplusplus
#include "port/remake_offs_math.h"

namespace roff {

struct Frame {
  bool ok = false;
  int dir = 0;      // 0 up, 1 down, 2 left, 3 right
  bool out = true;  // closing (the screen captured), else opening
  char side = 'D';  // the remake sheet's side letter (the opposite of dir)
  roffm::CaptureParams params;
  roffm::V3 light;  // the drop light's travel (renderer row 61.xyz; 61.w the lighting blend rate)
  roffm::V3 eye;    // the light view's eye, k up the light
  float k = 0;      // its distance from the origin
  roffm::M4 dropVP; // renderer rows 49-52
  float row62[2]{}; // (darkness, amount)
  float recv[3][4]{}; // the receivers' block: (fadeStart, fadeEnd, useDistanceFade, maxCorr); (tx, ty,
                      // useSceneShadowOffset, 0); (shadowColor, 0)
  int viewSize = 720;
  int blurN = 0;
  float blurW[12]{};
  float step0[2]{}, step1[2]{}; // the blur's texel steps: pass 0 (1/w, 0), pass 1 (0, 1/h)
  float scale0 = 1, scale1 = 0.5f; // pass 1's half-size read with useHalfBlur
  roffm::M4 offVP;  // the off-screen camera (perspective 40, 16:9, the pipe's near 300 and far 5000)
};

// the frame for a pipe fade: dir 0 up, 1 down, 2 left, 3 right; out: closing (the GameCube's A_1), else opening
Frame pipeFrame(int dir, bool out);

} // namespace roff
extern "C" {
#endif

/* (game thread, fadedrv: a pipe fade starting; dir 0 up, 1 down, 2 left, 3 right; out 1 closing) the remake's
 * off-screen scene set up for it; nothing with the deferred path off */
void portRemakeOffsPipe(int dir, int out);

#ifdef __cplusplus
}
#endif
