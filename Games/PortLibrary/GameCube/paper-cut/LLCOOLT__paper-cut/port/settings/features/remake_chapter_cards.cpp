// Chapter cards in the remake's style (Graphics tab, the Remake look and HD page; shown with the remake linked):
// port/src/common/remake_chapter_card_pc.c, port/include/port/remake_chapter_card.h.
#include "port/remake_music.h"
#include "port/settings.h"

#include <cstdlib>

namespace {

// a remake linked: its folder picked (Your games), or the tests' $TTYD_REMAKE_ROOT
int linked() {
  const char* root = std::getenv("TTYD_REMAKE_ROOT");
  return portRemakeMusicFolder()[0] != '\0' || (root != nullptr && root[0] != '\0');
}

const bool sAdded = [] {
  portSettingsDeclare("remake_chapter_cards", 1, 0, 1);
  portSettingsAddToggle("Graphics", "Chapter cards",
                        "With the remake's menus on, a chapter's title card hangs down from the top on its cord as "
                        "the remake's do, moving as your copy of the remake says.",
                        0, "remake_chapter_cards", "remake chapter card title interlude banner cord");
  portSettingsSetShown("remake_chapter_cards", linked);
  return true;
}();

} // namespace
