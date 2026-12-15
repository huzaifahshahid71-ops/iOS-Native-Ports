// Pixls (Games and mods > Super Paper Mario): one switch, "pixls", for Super Paper Mario's Pixls all
// together: in the field, as the partners and in battle. It stands for the three that were Labs of their own
// (spm_pixls, spm_pixl_partners, spm_pixl_party): portLabOn answers each from it (settings_layout.cpp, which also
// carries the old switches over once and keeps $TTYD_SET_<old id> working). Greyed until Super Paper Mario is linked.
// Its row and Pixl moves (inside its panel) are the Super Paper Mario page's; Your games' card and the Start menu's
// Link your games form show them too (your_games.cpp).
#include "port/settings.h"
#include "port/spm.h"

namespace {

int* sOn;

// Pixl moves and Flip to 3D (flip3d.cpp) shown while the Pixls are there: Super Paper Mario linked, the Pixls on
int pixlsThere() {
  return sOn != nullptr && *sOn != 0 && portSpmLinked() ? 1 : 0;
}

const bool sAdded = [] {
  // (no Lab on its row: the three Labs it stands for are FEATUREs, so the row never hides itself)
  sOn = portSettingsDeclare("pixls", 1, 0, 1); // (on once Super Paper Mario is linked; an off is kept)
  portSettingsAddToggle("Games and mods", "Pixls",
                        "With the Pixls in the partners' places, each Pixl has abilities of its own. Its moves are "
                        "set under Pixl moves.",
                        PORT_SETTING_CHANGES_PLAY, "pixls",
                        "super paper mario spm pixls tippi thoreau boomer slim thudley carrie fleep cudge dottie "
                        "barry dashell piccolo partners");
  // "Pixl moves": 1 each Pixl's own battle moves (pixl_<name>_pc.c), 0 TTYD: its partner's (pixl_battle_pc.c
  // pixlOwnMoves); inside the Pixls' row's panel, its values named as your_games.cpp's card names them
  portSettingsDeclare("pixl_moves", 1, 0, 1);
  static const char* const kMoves[] = {"TTYD", "Own"};
  portSettingsAddChoice("Games and mods", "Pixl moves",
                        "Own: each Pixl fights with moves of its own. TTYD: with the moves of the partner whose "
                        "place it takes.",
                        PORT_SETTING_CHANGES_PLAY, "pixl_moves", kMoves, 2,
                        "super paper mario spm pixls moves battle own ttyd partner");
  portSettingsSetShown("pixl_moves", pixlsThere);
  portSettingsSetInside("Pixl moves", "Pixls");
  return true;
}();

} // namespace

// gameplus.cpp's portSettingWhyLocked: the row greyed until Super Paper Mario is linked
extern "C" const char* portPixlsWhyLocked(const int* value) {
  if (value != nullptr && value == sOn && !portSpmLinked()) {
    return "Needs your own Super Paper Mario: link it under Your games.";
  }
  return nullptr;
}

// flip3d.cpp: its row shown while the Pixls are there (Tippi is one)
extern "C" int portPixlsThere(void) {
  return pixlsThere();
}
