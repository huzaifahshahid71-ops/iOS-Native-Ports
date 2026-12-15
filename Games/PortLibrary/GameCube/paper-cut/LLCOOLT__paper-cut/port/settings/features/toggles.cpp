// Small options' controls (port/include/port/toggles.h): level sync and Smarter enemies (port/smart_foes.h) on
// the Gameplay tab, the fun toggles and chaos mode on the Modes tab, page-turn
// transitions on Display, battery saver on Graphics; and chaos mode's notice
// over the picture (the game's window and font, port/ui_kit.h).
#include "port/overlay_place.h"
#include "port/text_scale.h"
#include "port/settings.h"
#include "port/toggles.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <cstdio>

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

// chaos mode: the effect just started, a notice at the top of the screen (port/ui_kit.h; posted in the game's frame)
void chaosNotice() {
  int ms = 0;
  const char* name = portChaosEffect(&ms);
  if (name == nullptr) {
    return;
  }
  char text[128];
  std::snprintf(text, sizeof(text), "%s %s", portTr("Chaos:"), portTr(name));
  portUiPostNotice("chaos", PORT_UI_AT_TOP, 0, portUiGameTextMade(text)); // (made of translations: never looked up again)
}

const bool sAdded = [] {
  // level sync
  portSettingsDeclare("level_sync", 0, 0, 2);
  static const char* const kLevelSync[] = {"Off", "Post-game and New Game+", "Always"};
  portSettingsAddChoice("Gameplay", "Enemies match your level",
                        "Enemies weaker than Mario are raised to his level: more HP, harder hits, and at least 3 Star "
                        "Points each (4 in a group of 5), as a fight at his level pays. Post-game and New Game+: only "
                        "after the credits or when Mario is far ahead of the chapter. Off in Console-accurate mode.",
                        kPlay, "level_sync", kLevelSync, 3,
                        "level sync scaling enemies scale post-game new game plus ng+ difficulty");

  // Smarter enemies (port/smart_foes.h): a difficulty option, off by default; found through Things to try
  portSettingsDeclare("smart_foes", 0, 0, 1);
  portSettingsAddToggle("Gameplay", "Smarter enemies",
                        "Enemies choose better: they go for the weaker of Mario and his partner, heal when they're "
                        "low and save their best move for when it counts. Their HP and attack stay the same. Off in "
                        "Console-accurate mode.",
                        kPlay, "smart_foes", "smarter enemies ai foes target heal tactics difficulty hard");

  // the fun toggles
  portFunDeclare();
  portSettingsAddToggle("Modes", "Big heads", "Everyone's head drawn nearly twice as big.", 0, "fun_big_heads",
                        "fun silly big heads bobblehead");
  portSettingsAddToggle("Modes", "Cool Mode", "Sunglasses on everyone: Mario, his friends, every enemy and boss.", 0,
                        "fun_cool", "fun silly cool mode sunglasses shades glasses");
  portSettingsAddToggle("Modes", "Moon gravity", "Mario jumps and walks as on the Moon, everywhere.", kPlay,
                        "fun_moon_gravity", "fun silly moon gravity low float jump");
  portSettingsAddToggle("Modes", "Spinning paper", "Everyone turns round and round.", 0, "fun_spin",
                        "fun silly spin turn rotate");

  // chaos mode
  portSettingsDeclare("chaos_mode", 0, 0, 1);
  portSettingsAddToggle("Modes", "Chaos mode",
                        "Every 30 seconds something happens: giant or tiny Mario, flipped controls, the camera "
                        "upside down, coin rain, a Bob-omb, and in battle the crowd's tricks. Online, the same for "
                        "everyone (the host's setting).",
                        kPlay, "chaos_mode", "chaos random effect crowd control silly fun");
  portUiAddPoster(chaosNotice);

  // page-turn transitions
  portSettingsDeclare("page_turn", 0, 0, 3);
  static const char* const kPages[] = {"Fade (original)", "Pop-up book page", "Page turned over", "Folded paper"};
  portSettingsAddChoice("Display", "Room transitions",
                        "Doors, pipes and room changes turn the old room away like a page, with the game's own "
                        "page animations, instead of fading to black. Accessibility > Calmer camera makes them fades.",
                        kPlay, "page_turn", kPages, 4, "page turn transition fade door pipe book fold paper wipe");

  // battery saver
  portSettingsDeclare("battery_saver", 0, 0, 2);
  static const char* const kBattery[] = {"Off", "On battery", "Always"};
  portSettingsAddChoice("Graphics", "Battery saver",
                        "Saves battery: 30 frames a second at half resolution, while the game keeps its full speed. "
                        "Not while playing online.",
                        0, "battery_saver", kBattery, 3, "battery saver power laptop steam deck phone 30 fps");

  // keep game speed when the GPU falls behind (vi_aurora.c)
  portSettingsDeclare("keep_game_speed", 1, 0, 1);
  portSettingsAddToggle("Graphics", "Keep game speed when graphics lag",
                        "When the graphics card can't keep up, the game keeps its real speed and only the picture "
                        "gets less smooth. Off: the whole game slows down instead. Console-accurate mode always "
                        "slows down.",
                        0, "keep_game_speed", "keep game speed slow gpu frame skip catch up lag performance fps");
  return true;
}();

} // namespace
