// Remake look, live (Experimental; port/include/port/remake_toggle.h, the game's side port/src/common/
// remake_toggle_pc.c): which remake parts are chosen, the 2D sets registered again after a flip, the "Remake look"
// binding (Controls > Bindings, none by default) and the Graphics tab's row with its button. The Start menu's
// Settings front page has its button too (port/src/aurora/pause_settings_aurora.c).
#include "port/bindings.h"
#include "port/mods.h"
#include "port/remake_3d.h"
#include "port/remake_icons.h"
#include "port/remake_music.h"
#include "port/remake_toggle.h"
#include "port/settings.h"
#include "port/toggles.h"
#include "port/tr.h"
#include "../settings_ui.h"

#include <imgui.h>

namespace {

int parts() {
  int p = portRemakeLookParts(); // (1 models, 2 maps: with a remake folder linked)
  if (portRemakeIconsChosen() || portRemakeUiChosen()) {
    p |= 4;
  }
  if (portRemakeMusicOn()) {
    p |= 8;
  }
  return p;
}

void applied(int held) {
  (void)held;
  if (portRemakeIconsChosen() || portRemakeUiChosen()) {
    portModsRemakeTexturesAgain(); // (the 3D parts, effects and music read the held state themselves)
  }
}

int onBinding(int down, int repeat) {
  if (!down || repeat) {
    return 0;
  }
  return portRemakeLookRequest();
}

void section(int inGame) {
  const bool available = portRemakeLookAvailable() != 0;
  ImGui::BeginDisabled(!inGame || !available);
  if (ImGui::Button(portTrLabel(portRemakeLookHeld() ? "Show the remake look##remakelook"
                                                      : "Show the GameCube look##remakelook")) ||
      (inGame && available && portui::testPress("remake_look"))) {
    portRemakeLookRequest();
  }
  ImGui::EndDisabled();
  if (portConsoleAccurate()) {
    portui::hint("Console-accurate mode is on: the GameCube's look and sound, no remake.");
  } else if (!available) {
    portui::hint("Turn on Remake look first, with the folder you extracted from your own copy of the "
                 "remake.");
  } else if (!inGame) {
    portui::hint("While you play.");
  }
}

const bool sAdded = [] {
  static const PortRemakeLookHooks kHooks = {parts, applied};
  portRemakeLookSetHooks(&kHooks);
  portBindingsSetHandler(PORT_BIND_REMAKE_LOOK, onBinding);
  // (no row of its own since 0.6.0's proposal 15: its button is under the Remake look row, remake_look.cpp, and on a
  // key or button, Controls > Bindings: Remake look, and the Start menu's Settings front page)
  return true;
}();

} // namespace

// the Remake look row's panel (remake_look.cpp): the live flip's button
extern "C" void portRemakeLookLivePanel(int inGame) {
  section(inGame);
}
