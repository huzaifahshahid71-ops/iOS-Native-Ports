// Autosave at room changes (port/src/common/autosave_pc.c): the setting
// on the Gameplay tab, and a small "Saved" mark in the corner for a moment
// after each autosave (or "Autosave failed" when the card couldn't be written).
#include "port/settings.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>

extern "C" {
#include "port/resume.h"
}

namespace {

constexpr const char* kChoices[] = {"Off", "Every room", "At a room change, every 2 minutes",
                                    "At a room change, every 5 minutes", "At a room change, every 10 minutes"};

// the mark: the game's edged text in the bottom-right corner (port/ui_kit.h), posted in the game's frame
void drawMark() {
  const unsigned long long at = gPortAutosaveAt;
  if (at == 0) {
    return;
  }
  const Uint64 age = SDL_GetTicks() - at;
  constexpr Uint64 kShow = 1500, kFade = 400;
  if (age >= kShow + kFade) {
    return;
  }
  const float kScale = 0.7f * portUiReadScale(), kPad = 16.f; // (bigger on a small screen, with Large text: ui_kit.h)
  portUiPostText("autosave", portUiSafeHalfWidth() - kPad, portUiSafeBottom() + kPad + 24.f * kScale, kScale,
                 gPortAutosaveFailed ? PORT_UI_RED : PORT_UI_WHITE, PORT_UI_EDGE | PORT_UI_RIGHT | PORT_UI_ENGLISH, 0.f,
                 gPortAutosaveFailed ? "Autosave failed" : "Saved");
}

struct AutosaveSettings {
  AutosaveSettings() {
    portSettingsDeclare("autosave", PORT_AUTOSAVE_DEFAULT, 0, 4);
    portSettingsAddChoice("Gameplay", "Autosave",
                          "Saves to the file you're playing at each room change and each floor of the Pit of 100 "
                          "Trials, as a Save Block would, so a crash loses little. The Paper Tower, the Pit in co-op "
                          "and the endless Glitz Pit keep their deepest floor or most rounds instead. Not in a "
                          "mode's own fights, as an online guest, in a replay or after practice tools changed the "
                          "game.",
                          PORT_SETTING_CHANGES_SAVES, "autosave", kChoices, 5,
                          "auto save room door map memory card save block pit floor tower");
    portUiAddPoster(drawMark);
  }
} sAutosave;

} // namespace
