// Colour-blind filters and captions for sound cues (Accessibility tab).
//
// Colour-blind filter: a daltonization correction of the whole picture for
// protanopia, deuteranopia or tritanopia, at a strength; its matrix and where
// it comes from are in port/src/aurora/display_aurora.c, the pass in Aurora's
// present (port/patches/aurora/0020).
//
// Captions for sounds (port/include/port/captions.h): the sounds that tell the
// player something, as short captions low on the screen, at most two at once,
// fading, with an arrow when the sound came from out of sight to one side.
// The game calls portCaptionSfx as each sound starts (pmario_sound.c), and
// for the few cues that have no sound of their own (a hidden block, a guard,
// whose sounds are shared with others); port/src/aurora/captions_aurora.c
// works out where it was heard. The action commands' "Nice!" to "Excellent!"
// are left out: the game shows them already. Drawn as the game's own windows
// (port/ui_kit.h).
#include "port/captions.h"
#include "port/text_scale.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>

namespace {

constexpr const char* kFilters[] = {"Off", "Protanopia (red-blind)", "Deuteranopia (green-blind)",
                                    "Tritanopia (blue-blind)"};

// --- the captions ---

struct Cue {
  const char* sound; // the pssfxlist name, or a prefix of names (prefix), or the port's own cue
  bool prefix;
  const char* text;  // English, through portTr
  float seconds;
  bool offScreenOnly; // shown only when heard out of sight (a door Mario opens himself needs none)
};

// The sounds that carry something the player needs (the game's names, src/pmario_sound.c's pssfxlist)
constexpr Cue kCues[] = {
    // an enemy (or anyone but Mario and his partners) spots Mario: the "!" balloon (eff_fukidashi.c), and the "?" one
    {"SFX_EVT_NPC_BIKKURI_MARK1", false, "! Someone noticed you", 2.0f, false},
    {"SFX_EVT_NPC_QUESTION_MARK1", false, "? Someone is puzzled", 2.0f, false},
    // a hidden block hit (evt_mobj.c: its sound is a plain block's), a Star Piece bouncing out
    {"PORT_HIDDEN_BLOCK", false, "A hidden block appears", 2.5f, false},
    {"SFX_STAR_PIECE_LEAPED1", false, "A Star Piece pops out", 2.5f, false},
    // guards (battle_damage.c: their sounds are the action commands' Nice and Great)
    {"PORT_GUARD", false, "Guarded", 1.2f, false},
    {"PORT_SUPERGUARD", false, "Superguard!", 1.5f, false},
    // doors, switches and locks out of sight
    {"SFX_DOOR_OPEN", true, "A door opens", 2.5f, true},
    {"SFX_GLASS_DOOR1_OPEN1", false, "A door opens", 2.5f, true},
    {"SFX_SLIDE_DOOR1_UP", false, "A door opens", 2.5f, true},
    {"SFX_DOOR_SHUT", true, "A door closes", 2.0f, true},
    {"SFX_GLASS_DOOR1_CLOSE1", false, "A door closes", 2.0f, true},
    {"SFX_SLIDE_DOOR1_DOWN", false, "A door closes", 2.0f, true},
    {"SFX_MOBJ_SWITCH_ON1", false, "A switch clicks", 2.0f, true},
    {"SFX_MOBJ_BIKKURI_SWITCH_ON1", false, "A switch clicks", 2.0f, true},
    {"SFX_MOBJ_RIDE_SWITCH_ON", true, "A switch clicks", 2.0f, true},
    {"SFX_MOBJ_TIMER_SWITCH_HIT1", false, "A switch clicks", 2.0f, true},
    {"SFX_MOBJ_BLOCK_SWITCH1", false, "A switch clicks", 2.0f, true},
    {"SFX_MOBJ_UNLOCK1", false, "A lock opens", 2.5f, true},
};
constexpr int kCueCount = sizeof(kCues) / sizeof(kCues[0]);

int* sCaptions; // captions: on/off

struct Shown {
  int cue = -1;
  int where = PORT_CAPTION_NO_POS;
  double start = 0.0; // seconds (SDL_GetTicks); < 0: not posted yet (it starts when first posted)
};
std::mutex sMutex;
Shown sShown[2]; // [0] the older, [1] the newer

void push(int cue, int where) {
  std::lock_guard lock(sMutex);
  // the same caption again: shown afresh where it is
  for (Shown& s : sShown) {
    if (s.cue >= 0 && std::strcmp(kCues[s.cue].text, kCues[cue].text) == 0) {
      s.where = where;
      s.start = -1.0;
      return;
    }
  }
  if (sShown[0].cue < 0) {
    sShown[0] = Shown{cue, where, -1.0};
  } else {
    if (sShown[1].cue >= 0) {
      sShown[0] = sShown[1]; // at most two: the oldest goes
    }
    sShown[1] = Shown{cue, where, -1.0};
  }
}

// the captions: notices low on the screen in the game's window (port/ui_kit.h), the newer at the bottom, the
// older above it; a sound from out of sight to one side with a "<" or ">" on that side. Posted in the game's frame.
void overlay() {
  if (sCaptions == nullptr || *sCaptions == 0) {
    std::lock_guard lock(sMutex);
    sShown[0] = sShown[1] = Shown{};
    return;
  }
  Shown shown[2];
  const double now = static_cast<double>(SDL_GetTicks()) / 1000.0;
  {
    std::lock_guard lock(sMutex);
    for (Shown& s : sShown) {
      if (s.cue >= 0 && s.start < 0.0) {
        s.start = now;
      }
      if (s.cue >= 0 && now - s.start > kCues[s.cue].seconds) {
        s = Shown{};
      }
    }
    if (sShown[0].cue < 0 && sShown[1].cue >= 0) {
      sShown[0] = sShown[1];
      sShown[1] = Shown{};
    }
    shown[0] = sShown[0];
    shown[1] = sShown[1];
  }
  // (the kit stacks low notices upward in the order posted: the newer first; each caption's window named by its
  // text, so one moving up from the newer place to the older stays open)
  for (int i = 1; i >= 0; i--) {
    const Shown& s = shown[i];
    if (s.cue < 0) {
      continue;
    }
    const Cue& cue = kCues[s.cue];
    const bool left = s.where == PORT_CAPTION_OFF_LEFT, right = s.where == PORT_CAPTION_OFF_RIGHT;
    // (the cue's English to the game's form, the arrows round it: the translation looked up again as a text of its
    // own missed, and the tests' text check listed it as left in English)
    std::string text = left ? "< " : "";
    text += portUiGameText(cue.text);
    if (right) {
      text += " >";
    }
    const std::string id = std::string("caption:") + cue.text;
    portUiPostNotice(id.c_str(), PORT_UI_AT_BOTTOM, 0, text.c_str());
  }
}

const bool sAdded = [] {
  // declared here too, at start, so the page has them before the game first draws (display_aurora.c applies them)
  portSettingsDeclare("colorblind", 0, 0, 3);
  portSettingsDeclare("colorblind_strength", 100, 0, 100);
  sCaptions = portSettingsDeclare("captions", 0, 0, 1);
  portSettingsAddChoice("Accessibility", "Colour-blind filter",
                        "Shifts the colours your eyes mix up into ones you can tell apart, over the whole picture.",
                        0, "colorblind", kFilters, 4,
                        "color colour blind blindness daltonize protanopia deuteranopia tritanopia filter");
  portSettingsAddSlider("Accessibility", "Filter strength", "How far the filter moves the colours.", 0, "colorblind_strength", 0, 100, "%d%%",
                        "color colour blind filter strength daltonize");
  portSettingsAddToggle("Accessibility", "Captions for sounds",
                        "Short captions low on the screen for the sounds that tell you something: an enemy noticing "
                        "you, a hidden block, a Star Piece, a guard, a door or switch out of sight.",
                        0, "captions", "captions subtitles sounds deaf hard of hearing cues audio visual");
  portUiAddPoster(overlay);
  return true;
}();

} // namespace

extern "C" int portCaptionLookup(const char* name, int* offScreenOnly) {
  if (sCaptions == nullptr || *sCaptions == 0) {
    return -1;
  }
  for (int i = 0; i < kCueCount; i++) {
    const Cue& c = kCues[i];
    if (c.prefix ? std::strncmp(name, c.sound, std::strlen(c.sound)) == 0 : std::strcmp(name, c.sound) == 0) {
      *offScreenOnly = c.offScreenOnly ? 1 : 0;
      return i;
    }
  }
  return -1;
}

extern "C" void portCaptionPush(int entry, int where) {
  if (entry >= 0 && entry < kCueCount) {
    static const bool log = std::getenv("TTYD_CAPTION_LOG") != nullptr; // tests: each caption as it comes
    if (log) {
      std::printf("[caption] %s (where %d)\n", kCues[entry].text, where);
      std::fflush(stdout);
    }
    push(entry, where);
  }
}
