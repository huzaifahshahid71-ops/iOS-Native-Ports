// Flip-only secrets (Games and mods > Super Paper Mario, with the Pixls' Flip to 3D):
// port/src/common/flip_secrets_pc.c, port/include/port/flip_secrets.h.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("flip_secrets", 1, 0, 1);
  portSettingsAddToggle("Games and mods", "Flip secrets",
                        "With Tippi out, 24 rooms hide a coin stash, an item or a paper scrap that only Flip to 3D "
                        "shows. Walk into one while flipped to take it; the Journal's Plaques count them.",
                        PORT_SETTING_CHANGES_PLAY, "flip_secrets",
                        "flip 3d tippi pixl secrets hidden stash scraps super paper mario explore");
  return true;
}();

} // namespace
