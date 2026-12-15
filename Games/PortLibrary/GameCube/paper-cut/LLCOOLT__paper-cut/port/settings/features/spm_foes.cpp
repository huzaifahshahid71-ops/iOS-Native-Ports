// Super Paper Mario's enemies in the modes (port/include/port/spm_foes.h): its row, its own setting, on by default and
// tagged Experimental (settings_layout.cpp places it in Games and mods > Super Paper Mario, after the bosses). The game's
// side: port/src/common/spm_foes_pc.c and port/src/aurora/spm_foes_aurora.c.
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("spm_foes", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Super Paper Mario foes",
                        "With your Super Paper Mario linked, its enemies join half of the modes' fights: the Pits, "
                        "Master Quest, the boss rush, the Paper Tower, the raid and the roguelike. Its Goombas and "
                        "Koopas fight as ours do; its own, a Squiglet or a Cherbil, with the moves of one of ours.",
                        kPlay, "spm_foes",
                        "super paper mario spm enemies foes modes pit master quest roguelike tower squiglet cherbil "
                        "sproing-oing tileoid ninjoe skellobit tippi tattle");
  return true;
}();

} // namespace
