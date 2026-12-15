// The remake look's pipe-link fade (port/include/port/room_offscreen.h): what the remake's off-screen scene and its
// drop shadow are for one pipe fade, from the GameCube fade driver's own start (its timing kept). The pipe sheet's
// capture entry replaces the room's drop-shadow keys whole, so no room value is read here: the light comes from its
// azimuth 170 and altitude 4, the light view is the off-screen camera's own frustum moved k = cameraOffset +
// 540 / tan(fovy / 2) up the light to look at the origin (perspective, the stored depth non-linear), the blur weights
// are I exp(-(B i)^2) normalised, the receivers' block holds the fade range, the scene-offset switch and the shadow
// colour. Every formula is port/include/port/remake_offs_math.h's.
#include "port/room_offscreen.h"

#include "port/room_deferred.h"

#include <SDL3/SDL_log.h>

#include <cstdlib>

namespace roff {

Frame pipeFrame(int dir, bool out) {
  using namespace roffm;
  Frame f;
  if (dir < 0 || dir > 3) {
    return f;
  }
  f.dir = dir;
  f.out = out;
  f.side = sheetSide(dir);
  f.params = pipeParams();
  const CaptureParams& c = f.params;
  // the light, its view (the fit branch: the off-screen camera's fovy and aspect, the params' near and far)
  f.light = lightDir(c.azimuth, c.altitude);
  f.k = fitDistance(kOffFovy, c.cameraOffset);
  f.eye = fitEye(f.light, f.k);
  f.dropVP = dropViewProj(f.light, kOffFovy, kOffAspect, c.cameraOffset, c.near_, c.far_);
  f.row62[0] = c.darkness;
  f.row62[1] = c.amount;
  // the receivers' block: the fade range and switch, then the scene offset (the sheet's clip offset over the 1920 x
  // 1080 screen: none for the pipe sheet), then the shadow colour
  f.recv[0][0] = c.fadeStart;
  f.recv[0][1] = c.fadeEnd;
  f.recv[0][2] = c.useDistanceFade ? 1.0f : 0.0f;
  f.recv[0][3] = c.maxDarknessCorrection;
  f.recv[1][2] = c.useSceneShadowOffset ? 1.0f : 0.0f;
  for (int i = 0; i < 3; i++) {
    f.recv[2][i] = c.shadowColor[i];
  }
  // the blur: its weights and the two passes' steps (pass 1 reads the half-size pass 0 with useHalfBlur)
  f.viewSize = dropViewSize(c.resolutionLevel);
  f.blurN = blurWeights(c.blurSamples, c.blurGain, c.blurBias, f.blurW);
  f.step0[0] = 1.0f / float(f.viewSize);
  f.step1[1] = 1.0f / float(f.viewSize);
  f.scale0 = 1.0f;
  f.scale1 = c.useHalfBlur ? 0.5f : 1.0f;
  // the off-screen camera: eye (0, 0, 540 / tan 20) at the origin, up +Y, the pipe's near and far
  f.offVP = mul(perspectiveRH01(kOffFovy, kOffAspect, kPipeCamNear, kPipeCamFar),
                lookAtRH(v3(0, 0, offCameraZ()), v3(0, 0, 0), v3(0, 1, 0)));
  f.ok = true;
  return f;
}

} // namespace roff

extern "C" void portRemakeOffsPipe(int dir, int out) {
  if (!rdef::on()) {
    return;
  }
  const roff::Frame f = roff::pipeFrame(dir, out != 0);
  static const bool log = [] {
    const char* e = std::getenv("TTYD_REMAKE_OFFS_LOG");
    return e != nullptr && e[0] != '\0' && e[0] != '0';
  }();
  if (!f.ok || !log) {
    return;
  }
  const roffm::DropTap o = roffm::dropTap(f.dropVP, roffm::v3(0, 0, 0));
  SDL_Log("remake offs: pipe %d %s (sheet side %c): D (%.4f %.4f %.4f) k %.2f E (%.1f %.1f %.1f) origin depth %.4f, "
          "view %d, blur %d (%.4f %.4f %.4f %.4f), Dk %.2f a %.2f",
          f.dir, f.out ? "out" : "in", f.side, double(f.light.x), double(f.light.y), double(f.light.z), double(f.k),
          double(f.eye.x), double(f.eye.y), double(f.eye.z), double(o.z), f.viewSize, f.blurN, double(f.blurW[0]),
          double(f.blurW[1]), double(f.blurW[2]), double(f.blurW[3]), double(f.row62[0]), double(f.row62[1]));
}
