// Small comforts (port/include/port/niceties.h): their rows, each its own setting, off by default and tagged
// Experimental (settings_layout.cpp places them). The game's side: port/src/common/niceties_pc.c, and Warp home's
// key on the Journal's map, port/src/aurora/warp_map_aurora.c.
#include "port/gameplus.h"
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

// Warp home's row only while Fast travel is on (it is a part of it)
int travelShown() { return portGameplus("fast_travel") != 0; }

const bool sAdded = [] {
  portSettingsDeclare("see_enemy_hp", 0, 0, 1);
  portSettingsAddToggle("Display", "See enemy HP",
                        "Every enemy's HP shows as a Tattled one's does, before Goombella has Tattled it. Tattling "
                        "still fills the Tattle Log.",
                        kPlay, "see_enemy_hp", "enemy hp health bar gauge tattle show always see");
  portSettingsDeclare("countdown_more_time", 0, 0, 1);
  portSettingsAddToggle("Accessibility", "Longer timers",
                        "The story's countdowns, like the Great Tree's time bomb, give twice the time. They already "
                        "stop while a menu is open.",
                        kPlay, "countdown_more_time", "timer countdown time bomb more time longer slower clock");
  portSettingsDeclare("travel_home", 0, 0, 1);
  portSettingsAddToggle("Helpers", "Warp home",
                        "On the Journal's map, {Z} or its key takes Mario straight to Rogueport's plaza, when fast "
                        "travel could.",
                        kPlay, "travel_home", "warp home rogueport plaza fast travel journal map shops one press");
  portSettingsSetShown("travel_home", travelShown);
  portSettingsDeclare("music_carry_on", 0, 0, 1);
  portSettingsAddToggle("Audio", "Music carries on",
                        "Back in an area, its music picks up where it left off instead of starting over. The disc's "
                        "soundtrack only.",
                        0, "music_carry_on", "music resume continue carry on area track restart where it left off");
  portSettingsDeclare("music_map_preview", 0, 0, 1);
  portSettingsAddToggle("Audio", "Music on the map",
                        "On the Journal's map, the place you pick plays its music softly. The room's own comes back "
                        "as you leave the map.",
                        0, "music_map_preview", "music map journal preview place jukebox sting travel");
  portSettingsDeclare("volume_partner_voices", 0, 0, 100);
  portSettingsAddSlider("Audio", "Partner voices",
                        "A partner makes a sound of its own when swapped in, on a level-up and when a duo move "
                        "lands: now and then, at this volume. 0: off.",
                        0, "volume_partner_voices", 0, 100, "%d%%", "partner voice sound bark swap level up duo volume");
  return true;
}();

} // namespace
