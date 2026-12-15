// Accessibility's assists added in 0.6.0: their rows on the settings page (the work is elsewhere).
//   Story mode          port/src/common/rules_pc.c (portStoryMode, the fights won at once),
//                       port/src/aurora/story_mode_aurora.c (the battles that play themselves)
//   Tap instead of      port/src/common/assist_pc.c (the held actions), gameplus2.cpp (the walk-speed boost)
//   holding
//   Hold to spin        port/src/common/assist_pc.c (the stick turned for Tube Mode and the spin hammer)
//   Shape cues          port/src/common/ac_cue_pc.c (a gauge in its zone), port/settings/settings_ui.cpp
//                       (acCuePost: the cue's shapes, in the game's pictures)
// Readable text is readable_font.cpp's.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("story_mode", 0, 0, 2);
  portSettingsDeclare("hold_toggle", 0, 0, 1);
  portSettingsDeclare("shape_cues", 0, 0, 1);
  static const char* const kStory[] = {"Off", "Battles play themselves", "Fights won at once, the rest play themselves"};
  portSettingsAddChoice("Accessibility", "Battles that play themselves",
                        "Battles can play themselves, or ordinary fights are won at once, so you "
                        "can follow the story. Not online, in the Pit or in the challenges.",
                        PORT_SETTING_CHANGES_PLAY, "story_mode", kStory, 3,
                        "story mode easy auto battle automatic skip battles win accessibility narrative");
  portSettingsAddToggle("Accessibility", "Tap instead of holding",
                        "A tap starts what you would hold a button for (Koops's shell, the spin "
                        "hammer, held action commands) and another tap ends it. Holding still "
                        "works.",
                        0, "hold_toggle",
                        "hold toggle tap latch sticky held button one handed accessibility koops flurrie yoshi run");
  portSettingsAddToggle("Accessibility", "Shape cues",
                        "Cues differ by shape as well as colour: a shield for a guard, and a star "
                        "when to press.",
                        0, "shape_cues", "colour blind color blind shape cue action command guard gauge zone");
  // (GitHub #129: the stick-spin moves without spinning; port/src/common/assist_pc.c, the binding in bindings.cpp)
  portSettingsDeclare("spin_hold", 1, 0, 1);
  portSettingsAddToggle("Accessibility", "Hold to spin",
                        "Hold {B} with the Super Hammer, or {R} in Paper Mode with Tube Mode, and let go of the "
                        "stick: after a second it spins for you. {SPIN} spins it while held.",
                        0, "spin_hold",
                        "spin stick rotate turn circle tube mode super hammer ultra spring jump handheld one handed "
                        "accessibility");
  return true;
}();

} // namespace
