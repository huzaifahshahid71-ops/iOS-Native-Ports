// The Paper Cut guide (Journal tab, Notes page): a Toad in Rogueport's plaza, port/src/aurora/pc_guide_aurora.c,
// port/include/port/pc_guide.h.
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const bool sAdded = [] {
  portSettingsDeclare("pc_guide", 1, 0, 1);
  portSettingsAddToggle("Journal", "Paper Cut guide",
                        "A Toad in Rogueport's plaza tells you what's new, what's ready to try and which modes "
                        "you haven't played. He only talks when spoken to.",
                        kPlay, "pc_guide",
                        "guide toad rogueport new features things to try modes help tour");
  return true;
}();

} // namespace
