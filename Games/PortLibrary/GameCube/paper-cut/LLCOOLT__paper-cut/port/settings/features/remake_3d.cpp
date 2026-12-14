// Remake models and Remake maps (port/include/port/remake_3d.h) and the remake look's quality: keys with no rows of
// their own since 0.6.0's one Remake look switch (remake_look.cpp: Off / On / On, lighter), which holds them at its
// value. Both read the folder linked for remake music (or the one it sits in); nothing is copied.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("remake_models_on", 1, 0, 1);
  portSettingsDeclare("remake_maps_on", 1, 0, 1);
  // the remake look's quality (port/settings/hd/remake_perf.h): 0 Auto (Balanced on phones, High elsewhere, Light on
  // low memory), 1 High, 2 Balanced, 3 Light; Remake look's On is Auto and its On, lighter is Light
  portSettingsDeclare("remake_quality", 0, 0, 3);
  return true;
}();

} // namespace
