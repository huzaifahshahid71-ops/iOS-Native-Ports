// More soundtracks (Audio tab, the Soundtrack page): another Paper Mario's music from the player's own files,
// port/src/common/more_music_pc.c, port/include/port/more_music.h.
#include "port/labs.h"
#include "port/settings.h"

namespace {

constexpr const char* kGames[] = {"Off", "Color Splash", "The Origami King", "Sticker Star"};

const bool sAdded = [] {
  // Sticker Star stashed (port/include/port/labs.h PORT_STICKER_STAR): its choice isn't offered, nor named
  if (portLabStashed("ss_link")) {
    portSettingsDeclare("more_music", 0, 0, 2);
    portSettingsAddChoice("Audio", "Other soundtracks",
                          "Another Paper Mario's music in place of this one's, from files you extract from your own "
                          "copy into the music folder's color_splash or origami_king folder. Its tracks.txt pairs a "
                          "track with a file; the rest pick by kind.",
                          0, "more_music", kGames, 3,
                          "color splash origami king soundtrack music bfstm bwav extracted wii u switch other games");
    return true;
  }
  portSettingsDeclare("more_music", 0, 0, 3);
  portSettingsAddChoice("Audio", "Other soundtracks",
                        "Another Paper Mario's music in place of this one's, from files you extract from your own "
                        "copy into the music folder's color_splash, origami_king or sticker_star folder. Its "
                        "tracks.txt pairs a track with a file; the rest pick by kind.",
                        0, "more_music", kGames, 4,
                        "color splash origami king sticker star soundtrack music bfstm bcstm bwav extracted wii u "
                        "3ds switch other games");
  return true;
}();

} // namespace
