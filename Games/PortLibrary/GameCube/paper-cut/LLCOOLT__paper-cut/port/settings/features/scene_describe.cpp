// Scene descriptions (port/include/port/scene_describe.h): its row, off by default and tagged Experimental
// (settings_layout.cpp places it). The scenes: port/src/aurora/scene_describe_aurora.c; their saying between the
// lines: speech.cpp's portSpeechDescribe.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("scene_describe", 0, 0, 1);
  portSettingsAddToggle("Accessibility", "Scene descriptions",
                        "With Read text aloud on, the voice also says what happens on screen in the story's scenes, "
                        "between their lines of text.",
                        0, "scene_describe",
                        "scene descriptions audio description describe narrate cutscene blind read aloud story");
  return true;
}();

} // namespace
