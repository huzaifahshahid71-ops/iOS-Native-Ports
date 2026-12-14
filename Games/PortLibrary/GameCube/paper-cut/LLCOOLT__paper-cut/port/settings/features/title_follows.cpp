// The title follows your file (Extras tab, Just for fun page): port/src/aurora/title_cast_aurora.c,
// port/include/port/title_cast.h.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("title_follows", 1, 0, 1);
  portSettingsAddToggle("Extras", "Title follows your file",
                        "The title screen's sky and cast follow your last saved file: the Shadow Sirens before "
                        "chapter 1, partners as they join, the Crystal Stars after the ending.",
                        0, "title_follows", "title screen cast partners sky chapter file");
  // Dress-up (0.7.0's setups: the Explorer pack's, off in Classic and Classic+): the Start menu's own keys to them, the
  // Mario tab's Play as and Wardrobe and the Party tab's Looks (src/window/win_mario.c, win_party.c). Off: the game's
  // pages as they were; Play as and the Wardrobe are still in Settings.
  portSettingsDeclare("dress_up", 1, 0, 1);
  portSettingsAddToggle("Extras", "Dress-up",
                        "The Start menu's Play as and Wardrobe keys on the Mario tab, and Looks on the Party tab. Off: "
                        "the game's own pages; both stay in Settings.",
                        0, "dress_up", "dress up play as wardrobe looks colours costume start menu keys");
  // the Journal's own books (0.7.0's setups: the Explorer pack's, off in Classic and Classic+): Progress, Notes and
  // Photos after the game's five (src/window/win_log.c)
  portSettingsDeclare("journal_books", 1, 0, 1);
  portSettingsAddToggle("Extras", "Journal's own books",
                        "Progress, Notes and Photos in the Journal, after the game's five books. Off: the game's own.",
                        0, "journal_books", "journal books progress notes photos records scrapbook jukebox");
  return true;
}();

} // namespace
