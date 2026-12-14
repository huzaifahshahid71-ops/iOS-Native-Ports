// The remake look's model level of detail (port/include/port/remake_lod_math.h) against the remake's rule and its
// starts 100, 160, 200. Included by remake_deferred_test.cpp after its check helpers (near, yes); test_lod() is called
// from its main().
#include "port/remake_lod_math.h"

static void test_lod() {
  // the first start the distance is under (strictly), else the count
  yes("lod 99 -> 0", rlod::pick(99.0f * 99.0f, 4) == 0);
  yes("lod 100 -> 1 (strict)", rlod::pick(100.0f * 100.0f, 4) == 1);
  yes("lod 159 -> 1", rlod::pick(159.0f * 159.0f, 4) == 1);
  yes("lod 160 -> 2", rlod::pick(160.0f * 160.0f, 4) == 2);
  yes("lod 199 -> 2", rlod::pick(199.0f * 199.0f, 4) == 2);
  yes("lod 200 -> 3", rlod::pick(200.0f * 200.0f, 4) == 3);
  // clamped to the model's count minus 1
  yes("lod 250, 2 levels -> 1", rlod::pick(250.0f * 250.0f, 2) == 1);
  yes("lod 170, 2 levels -> 1", rlod::pick(170.0f * 170.0f, 2) == 1);
  yes("lod 250, 1 level -> 0", rlod::pick(250.0f * 250.0f, 1) == 0);
  yes("lod 250, 3 levels -> 2", rlod::pick(250.0f * 250.0f, 3) == 2);
  // distances in remake units: GameCube units over the scale
  const float eye[3] = {0.0f, 0.0f, 0.0f}, t[3] = {300.0f, 400.0f, 0.0f};
  near("lod dist2 scale 5", rlod::dist2(eye, t, 5.0f), 100.0 * 100.0, 1e-2);
  near("lod dist2 scale 0 as 1", rlod::dist2(eye, t, 0.0f), 500.0 * 500.0, 1e-1);
  yes("lod 500 GC at scale 5 -> 1", rlod::pick(rlod::dist2(eye, t, 5.0f), 4) == 1);
}
