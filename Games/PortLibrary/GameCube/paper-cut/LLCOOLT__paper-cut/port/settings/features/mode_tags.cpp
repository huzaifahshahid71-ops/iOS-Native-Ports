// Mode tags (port/include/port/mode_tags.h; Settings Plan 2, G3): what a mode needs before it can be played, from
// what the game already knows (the file's story, the Paper Mario 64 link) and a few lists of the modes' names for
// what no flag says (a second player, a new file). The Start menu draws them on a mode's row on the Modes hub's pages
// (pause_settings_aurora.c) and says them in the help box; the full page writes them after the mode's name.
// (D part 2's requirement badges were the first try: these keep its lists, as words, not markers.)
#include "port/mode_tags.h"
#include "port/playmodes.h"
#include "port/pm64.h"
#include "port/tr.h"

#include <cstdio>
#include <cstring>
#include <iterator>

namespace {

bool in(const char* mode, const char* const* list, size_t n) {
  for (size_t i = 0; mode != nullptr && i < n; i++) {
    if (std::strcmp(mode, list[i]) == 0) {
      return true;
    }
  }
  return false;
}

// two players or more, on one screen or online (a mode one player can play alone too, as the raid, the quiz or
// bingo, has none)
const char* const kTwo[] = {"Versus battle", "Dungeon master", "Pit of 100 Trials in co-op"};
// open once the file has finished the story (saved after the credits: portChapterSelectUnlocked, the world's
// hosts' STORY_CLEARED)
const char* const kAfter[] = {"Chapter select", "The Paper Tower", "Exhibition matches", "Trophy room",
                              "Curtain call and Wrapped"};
// played on a new file (the next new file is made with it)
const char* const kNewFile[] = {"Hardcore", "Daily seed"};
// needs the player's own Paper Mario 64 (port/include/port/pm64.h)
const char* const kPm64[] = {"Paper Mario 64 bosses"};

struct Tag {
  const char* word;     // the tag on the row
  const char* sentence; // the help box's line
};
enum { kTagTwo, kTagAfter, kTagPm64, kTagNewFile, kTagCount };
const Tag kTags[kTagCount] = {
    {"2+ players", "For two players or more."},
    {"after the story", "Opens once this file has finished the story."},
    {"your Paper Mario 64", "Needs your own Paper Mario 64: link it on the Your games page."},
    {"new file", "Plays on a new file: start one from the title."},
};

} // namespace

extern "C" int portModeTags(const char* mode, char* out, int size, int sentence, int game) {
  if (out == nullptr || size <= 0) {
    return 0;
  }
  out[0] = '\0';
  if (mode == nullptr) {
    return 0;
  }
  bool on[kTagCount] = {};
  on[kTagTwo] = in(mode, kTwo, std::size(kTwo));
  on[kTagAfter] = in(mode, kAfter, std::size(kAfter)) && !portChapterSelectUnlocked();
  on[kTagPm64] = in(mode, kPm64, std::size(kPm64)) && !portPm64Linked();
  on[kTagNewFile] = in(mode, kNewFile, std::size(kNewFile));
  int n = 0;
  size_t len = 0;
  for (int t = 0; t < kTagCount; t++) {
    if (!on[t]) {
      continue;
    }
    const char* text = sentence ? kTags[t].sentence : kTags[t].word;
    text = game ? portTrGame(text) : portTr(text);
    const int wrote = std::snprintf(out + len, static_cast<size_t>(size) - len, "%s%s",
                                    n > 0 ? (sentence ? " " : " / ") : "", text);
    if (wrote < 0 || len + static_cast<size_t>(wrote) >= static_cast<size_t>(size)) {
      break;
    }
    len += static_cast<size_t>(wrote);
    n++;
  }
  return n;
}
