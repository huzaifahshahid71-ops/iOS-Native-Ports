// Graphics > Remake look: Vivian's lines as in the remake (port/include/port/remake_vivian.h; GitHub #99). The
// game side is port/src/aurora/remake_vivian_aurora.c. Off by default; greyed until a remake is linked (Your games >
// Link the remake): every line comes from the player's own remake, none from Paper Cut.
#include "port/remake_vivian.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"

namespace {

// under the row: where the lines come from now (nothing before the game runs)
void status(int) {
  const char* line = nullptr;
  switch (portRemakeVivianSource()) {
  case 1:
    line = "Vivian's lines: from your remake, in the game's language.";
    break;
  case 3:
    line = "Vivian's lines: your remake lacks one of them in this language, so the disc's stay.";
    break;
  default:
    break;
  }
  if (line != nullptr) {
    portui::hint(line);
  }
}

const bool sAdded = [] {
  portSettingsDeclare(PORT_REMAKE_VIVIAN_KEY, 0, 0, 1);
  portSettingsAddToggle("Graphics", "Vivian's lines as in the remake",
                        "The lines about Vivian as the remake has them, from your own remake's text in the game's "
                        "language: the Shadow Sirens' first meeting, Goombella's Tattle, the Tattle Log, the party "
                        "menu, Twilight Town and the epilogue. The remake rewrote them to present Vivian as the "
                        "Japanese release does, as a trans woman. Needs your remake linked under Your games.",
                        0, PORT_REMAKE_VIVIAN_KEY, "vivian trans shadow sirens beldam tattle remake text lines");
  portSettingsSetBelow(PORT_REMAKE_VIVIAN_KEY, status);
  // under the one Remake look switch, shown only while a remake is linked
  portSettingsSetShown(PORT_REMAKE_VIVIAN_KEY, portRemakeVivianLinked);
  return true;
}();

} // namespace

// gameplus.cpp's portSettingWhyLocked: the row greyed until a remake is linked
extern "C" const char* portRemakeVivianWhyLocked(const int* value) {
  if (value != nullptr && value == portSettingsFind(PORT_REMAKE_VIVIAN_KEY) && !portRemakeVivianLinked()) {
    return "Needs your own remake: link it under Your games.";
  }
  return nullptr;
}
