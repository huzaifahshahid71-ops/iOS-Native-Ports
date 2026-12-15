// iOS entry point of the game. The launcher (launcher_platform_ios.mm) runs in
// the same app: when the player starts the game it writes settings.env, puts
// those settings in the environment, closes its window and loads this library
// (FreeRidersGame.dylib), whose static initialization reads them, as Android's
// GameActivity reads them in a fresh process. The game runs from the app's
// Documents folder (the launcher's directory):
//   game/image, game/assets   the installed game (as the launcher installs it)
//   save/                     saves (SFR_SAVE_DIRECTORY)
//   game.log                  the runtime's trace output (rewritten each start)
// The shader pack is the one inside the app (SFR_SHADER_PACK).
#include <cstdio>
#include <cstdlib>
#include <SDL.h>

int sfr_game_main(int argc, char** argv);

extern "C" __attribute__((visibility("default"))) int sfr_ios_game_entry(int argc, char** argv) {
    if (!std::freopen("game.log", "w", stderr)) std::fputs("cannot write game.log\n", stdout);
    std::setvbuf(stderr, nullptr, _IOLBF, 1 << 16);  // whole lines, so a crash keeps the trace
    // The launcher leaves SDL running, including its UI sound device. iOS
    // cannot open the game output while that device still owns the backend.
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_CATEGORY, "playback", SDL_HINT_OVERRIDE);
    const int code = sfr_game_main(argc, argv);
    std::fflush(stderr);
    return code;
}
