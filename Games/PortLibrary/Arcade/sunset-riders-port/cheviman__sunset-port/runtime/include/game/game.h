/**
 *    Name:        game.h
 *    Description: the game as the ports run it: the board with the assets in place of the ROM set, and the
 *                 decompiled program on it
 *    Version:     0.3.0
 *    Created:     30-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The ports (ports/headless) load the assets, reset the game and run it (ssriders/program.h); the program calls
 *    their program_frame_done after each frame's VBLANK events, where they apply the controls and take the frame's
 *    hashes. Everything the board's ROMs held comes from the assets (game/assets.h): the program's data, and
 *    game/data.h's other regions (the sound program's data, the samples, the tiles and sprites, which the test
 *    mode's MASK ROM CHECK reads too, the EEPROM's first contents); the program's code is the C, the 68000's and the
 *    Z80's. The picture is ssriders/video.h's.
 */
#ifndef GAME_GAME_H
#define GAME_GAME_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Loads the assets from 'assets', their folder or their pack (ssriders.assets, as game_assets_is_pack tells): the
   program's data and game/data.h's regions. NULL, or what failed (a pack of another version of the game is refused) */
const char *game_load(const char *assets);

/* Loads the same from the player's ROM set at 'source' (a .zip or a folder of its files), through this build's layout:
   only what the assets give (the first run's, which then writes the pack: game_assets_pack_write). NULL, or what
   failed */
const char *game_load_rom_set(const char *source);

/* The board after its reset with the program's data from the assets, the program at its reset; the test switch held
   if 'service'. With 'sound', its sound board at power on (ssriders/sound_board.h); without it the board's answers
   stand in for the Z80's (runtime/src/machine.c), as in a kref with none of its sound options: the two compare only
   when both have it or neither does. The sound program's data is the last load's, however it was asked for (game_load,
   game_load_rom_set or game_assets_*_load_into). NULL, or what failed */
const char *game_reset(bool service, bool sound);

/* Closes the frame's sound, which the ports call when the frame is done (after their controls) */
void game_end_frame(void);

#ifdef __cplusplus
}
#endif

#endif
