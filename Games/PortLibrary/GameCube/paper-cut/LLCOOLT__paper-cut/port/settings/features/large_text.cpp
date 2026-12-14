// Large text (Accessibility, "large_text"; port/include/port/large_text.h): the letters 125 to 200 % of their
// size, and the text rewrapped and paged so it still fits. Display only. Its row here; the work is elsewhere:
//   the scale                port/src/common/large_text_pc.c (portLargeTextScale, and the rewrapping)
//   Paper Cut's pages        port/settings/launcher_style.cpp (launcherStyleInit: the letters' scale; the
//                            fonts loaded bigger when it is on at the start)
//   the Start menu           src/window/win_root.c (winMsgDisp: the help box), port/src/aurora/
//                            pause_settings_aurora.c (the Settings tab's rows and notes)
//   the message windows      src/driver/msgdrv.c (msgWindow_Entry, msgWindow_Add, msgWindow_Disp)
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("large_text", 0, 0, 4);
  // Message size (display.cpp's text_scale, 100-150 %: the message windows) and Large text one choice
  // (merged): Text size drives large_text, which grows the message windows too as far as they fit; picking one
  // puts Message size back at 100 % so the two never stack. It reads the larger of the two, as an older file had it
  portSettingsDeclare("text_scale", 100, 100, 150);
  static const char* const kSize[] = {"100%", "125%", "150%", "175%", "200%"};
  portSettingsAddChoiceOf("Accessibility", "Text size",
                          "Text bigger on Paper Cut's pages, in the Start menu and in the game's message windows (which "
                          "grow only as far as they fit: about 145% in widescreen). The game's own lists and signs "
                          "keep their size.",
                          0, "text_size",
                          [] {
                            const int* large = portSettingsFind("large_text");
                            const int* scale = portSettingsFind("text_scale");
                            const int a = large != nullptr ? *large : 0;
                            const int b = scale != nullptr ? (*scale - 100 + 12) / 25 : 0;
                            const int v = a > b ? a : b;
                            return v < 0 ? 0 : v > 4 ? 4 : v;
                          },
                          [](int v) {
                            if (int* large = portSettingsFind("large_text")) {
                              *large = v;
                            }
                            if (int* scale = portSettingsFind("text_scale")) {
                              *scale = 100;
                            }
                          },
                          kSize, 5,
                          "text size large big bigger font message window zoom magnify scale low vision readable "
                          "accessibility");
  static const char* const kChoices[] = {"Off", "125%", "150%", "175%", "200%"};
  return true;
}();

} // namespace
