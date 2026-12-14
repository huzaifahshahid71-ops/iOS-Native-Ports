// Practice > Simulated lag (port/include/port/practice_lag.h, port/src/common/practice_lag_pc.c): a battle's
// input held back 50 to 300 ms offline, to practise Superguards and action commands at an online link's timing;
// and while it holds the input back, a small note at the picture's top left saying so.
#include "port/layout.h"
#include "port/text_scale.h"
#include "port/practice_lag.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"

namespace {

// the note: the game's edged text top left, under the HUD's rows (port/ui_kit.h; posted in the game's frame)
void overlay() {
  if (!portPracticeLagActive()) {
    return;
  }
  const char* text = portTrf("Simulated lag: %d ms", portPracticeLagMs());
  // (bigger on a small screen and with Large text: the kit's read scale; narrowed to the screen's width past it)
  portUiPostText("practicelag", -portUiSafeHalfWidth() + 16.f, portUiTopClearCorner(1, 8.f * portUiReadScale()), 0.7f * portUiReadScale(), 0xFFD678FFu,
                 PORT_UI_EDGE | PORT_UI_SQUEEZE, portUiSafeHalfWidth() * 2.f - 32.f,
                 portUiGameTextMade(text)); // (made from its translated format: never looked up again)
}

struct Register {
  Register() {
    portPracticeLagMs(); // (declares practice_lag)
    static const char* const kChoices[] = {"Off", "50 ms", "100 ms", "150 ms", "200 ms", "250 ms", "300 ms"};
    portSettingsAddChoice("Practice", "Simulated lag",
                          "Delays every press in battles by this much, to practise Superguards "
                          "and action commands at online timing. Offline only.",
                          PORT_SETTING_CHANGES_PLAY, "practice_lag", kChoices, 7,
                          "lag delay latency input online ping practice superguard guard action command timing");
    portUiAddPoster(overlay);
  }
} sRegister;

} // namespace
