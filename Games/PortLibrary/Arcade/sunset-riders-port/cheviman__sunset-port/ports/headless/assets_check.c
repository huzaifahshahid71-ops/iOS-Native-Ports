/**
 *    Name:        assets_check.c
 *    Description: the assets pack's check (ssriders_assets_check): the pack of the assets folder and the pack of the
 *                 player's ROM set (through the assets' layout) the same, byte for byte; and the layout's writer.
 *                 The program is the shared module's (tools/core/runtime/assets/apack_tool.h)
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: ssriders_assets_check [--assets FOLDER] [--rom ROM_SET] [--out FOLDER]
 *           ssriders_assets_check --write-layout [--assets FOLDER] [FILE]
 *    The folder (--assets, assets/ by default: what the tools write from the player's ROM set), the ROM set (--rom,
 *    rom/ssriders.zip by default) and the packs' folder (--out, build/ by default). --write-layout writes
 *    runtime/src/assets_layout.c (or FILE). A development tool: the game's executables do not carry it.
 */
#include "apack_tool.h"
#include "assets_internal.h"
#include "game/assets.h"
#include "game/data.h"

static const char LAYOUT_HEADER[] =
	"/**\n"
	" *    Name:        assets_layout.c\n"
	" *    Description: the assets' layout: where the bytes the assets give are, region by region; places and lengths\n"
	" *                 only, no byte of the ROM\n"
	" *    Version:     0.1.0\n"
	" *    Created:     10-12-2026\n"
	" *    Modified:    @TODAY@\n"
	" *    Author:      Sebastian Toyos\n"
	" *\n"
	" *    license:BSD-3-Clause\n"
	" *    Written by ssriders_assets_check --write-layout (ports/headless/assets_check.c) from the assets folder the\n"
	" *    tools write, as runtime/src/assets_pack.c loads it (game_assets_loaded_spans): the given stretches of the\n"
	" *    sound data, the tiles, the sprites, the samples and the EEPROM, and the pieces of the program's data by\n"
	" *    their addresses. The assets pack holds these spans, its version is theirs with the tables the C reads by\n"
	" *    name, and the ROM set's load takes their bytes from the player's set. Write it again when what the assets\n"
	" *    give changes (the tools, symbols.txt, sound_symbols.txt): ssriders_assets_check says when the folder's\n"
	" *    layout is not this one. It is written only when its spans change.\n"
	" */\n";

static const apack_layout_file LAYOUT = { LAYOUT_HEADER, "assets_layout.h", "assets_layout[GAME_ASSETS_REGIONS]" };

int main(int argc, char **argv)
{
	/* the memories the game loads into (runtime/src/game.c's), the sound data's bytes marked as the game marks
	   them; the program's data is kept as its pieces */
	static uint8_t sound_given[GAME_SOUND_SIZE];
	const apack_memory into[GAME_ASSETS_REGIONS] = {
		{ NULL, NULL }, { game_sound, sound_given }, { game_tiles, NULL }, { game_sprites, NULL },
		{ game_samples, NULL }, { game_eeprom, NULL } };
	const apack_check check = { &game_assets_game, &game_assets_state, into, &LAYOUT, "runtime/src/assets_layout.c",
		"assets", "rom/ssriders.zip", "build", game_assets_load_into, game_assets_rom_set_load_into };

	return apack_check_main(argc, argv, &check);
}
