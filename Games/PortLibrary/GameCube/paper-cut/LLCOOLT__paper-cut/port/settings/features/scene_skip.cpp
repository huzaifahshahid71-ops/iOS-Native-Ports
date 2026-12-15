// Skip any scene and Hold B through text (port/include/port/scene_skip.h): their rows
// on the Gameplay tab, beside Text speed, and the ring drawn over the game while
// START is held in a scene (it fills) and while the scene is skipped (it turns).
#include "port/button_markup.h"
#include "port/text_scale.h"
#include "port/scene_skip.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cmath>

namespace {

constexpr float kPi = 3.14159265f;

// the ring at the bottom right, in the game's look (port/ui_kit.h; 2D units, y up): a small game window with
// the words (the {START} and {B} button pictures) and a ring of dots that fills while START is held, or turns
// while the scene is skipped
void drawRing(int pageOpen) {
  float fill = 0.f;
  const int state = portSceneSkipRing(&fill);
  if (state == 0 || pageOpen) {
    return;
  }
  int lit0 = 0, lit = 0; // the dots lit: lit of them from lit0, round from the top
  constexpr int kDots = 16;
  const char* text;
  if (state == 3) {
    // the first skippable scene's hint (once per install): the empty ring and its words for 300 frames, a
    // sweep round the ring now and then to say "hold"
    const float frames = fill;
    if (frames > 290.f) {
      return; // (closes as the game's windows do)
    }
    const float sweep = std::fmod(frames, 90.f) / 45.f;
    lit = sweep < 1.f ? static_cast<int>(sweep * kDots) : 0;
    text = portUiGameText("Hold {START} to skip, {B} to stop"); // (Automatic has no hint: it skips by itself)
  } else if (state == 1) {
    lit = static_cast<int>(std::clamp(fill, 0.f, 1.f) * kDots + 0.5f);
    text = portUiGameText("Hold {START} to skip, {B} to stop");
  } else {
    lit0 = static_cast<int>(SDL_GetTicks() % 1000 * kDots / 1000);
    lit = 5;
    text = portUiGameText("Skipping... {B} to stop"); // (B stops a skip under way: scene_skip_pc.c)
  }
  constexpr float kScale = 0.62f, kR = 11.f, kDot = 5.f;
  const float tw = portUiMeasure(text, kScale);
  const float h = 36.f, w = tw + 2.f * kR + 46.f;
  // (above a cutscene's black bar, not across its edge: the pill straddled the picture's foot)
  const float right = portUiSafeHalfWidth() - 14.f,
              bottom = std::max(portUiSafeBottom() + 16.f, portUiLetterboxFoot() + 8.f);
  const float x = right - w, top = bottom + h;
  portUiPostWindow("sceneskip", x, top, w, h, PORT_UI_WHITE);
  portUiPostText("sceneskip", x + 14.f, top - (h - 24.f * kScale) * 0.5f + 1.f, kScale, PORT_UI_INK, PORT_UI_LEFT,
                 0.f, text);
  const float cx = right - 14.f - kR, cy = bottom + h * 0.5f;
  for (int i = 0; i < kDots; i++) {
    const float a = kPi * 0.5f - 2.f * kPi * float(i) / float(kDots); // (from the top, clockwise)
    const bool on = (i - lit0 + kDots) % kDots < lit;
    portUiPostFlat("sceneskip", cx + std::cos(a) * kR - kDot * 0.5f, cy + std::sin(a) * kR + kDot * 0.5f, kDot, kDot,
                   on ? PORT_UI_TAB : 0xD0D0D0FFu, kDot * 0.5f);
  }
}

struct SceneSkipSettings {
  SceneSkipSettings() {
    // 0 off, 1 Hold Start, 2 Automatic (the switch's on of old is Hold Start: saved settings mean the same)
    portSettingsDeclare("skip_any_scene", 1, 0, 2); // (Hold Start acts only while Start is held in a scene)
    portSettingsDeclare("text_hold_skip", 0, 0, 1);
    static constexpr const char* kSkipChoices[] = {"Off", "Hold Start", "Automatic"};
    portSettingsAddChoice("Gameplay", "Skip any scene",
                          "For every scene; Skip scenes below does the long repeated ones (fanfares, cooking, trips). "
                          "Hold Start: during a scene, hold {START} until the ring fills to jump to its end. "
                          "Automatic: skips every scene that can be skipped, as soon as it starts. Whatever a scene "
                          "gives or changes still happens; it stops at choices and battles, and {B} stops it. Not "
                          "online.",
                          0, "skip_any_scene", kSkipChoices, 3,
                          "skip cutscene scene hold start auto automatic any fast story speedrun tas");
    portSettingsAddToggle("Gameplay", "Fly through text",
                          "Hold {B} in a conversation to race through its pages, up to the next choice; a tap of {B} "
                          "works as usual.",
                          0, "text_hold_skip", "text dialogue message skip hold b fast conversation");
    portSettingsAddOverlay(drawRing, nullptr);
  }
} sSceneSkip;

} // namespace
