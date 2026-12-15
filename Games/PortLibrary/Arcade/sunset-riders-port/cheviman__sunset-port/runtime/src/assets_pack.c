/**
 *    Name:        assets_pack.c
 *    Description: the game's assets loaded whole: from their folder, from the pack (ssriders.assets) or from the
 *                 player's ROM set through the layout, and the pack written; over the shared module
 *                 (tools/core/runtime/assets/apack.h)
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program's data is kept as its pieces (assets_data_at), whatever loaded it; the other regions go where the
 *    caller says. The folder's loaders (assets.c, assets_graphics.c, assets_sound.c) write each region as they read
 *    and mark what they wrote, which the load takes as its spans. The ROM set's load reads the set (game/extract.h)
 *    into game/data.h's regions and takes from them only the layout's spans (ssriders_assets_check compares the
 *    folder's pack and the ROM set's byte for byte).
 */
#include "game/assets.h"

#include "assets_internal.h"
#include "assets_layout.h"
#include "game/data.h"
#include "game/extract.h"
#include "game/support.h"
/* (the two programs' supports name some of their macros alike: none of them is used here) */
#undef AS8
#undef AS16
#undef AT8
#undef AT16
#undef BOARD_ORIGINAL
#undef CONSOLE_ORIGINAL
#undef IN_PAGE
#undef TABLE8
#undef TABLE16
#undef unreachable
#include "sound/support.h"

#include <stdlib.h>
#include <string.h>

#define PACK_MAGIC  "SRAP"

apack_load game_assets_state;

static const apack_region REGIONS[GAME_ASSETS_REGIONS] = {
	{ "program", GAME_PROGRAM_SIZE, APACK_PIECES, "the 68000 program's data: its pieces, by their addresses" },
	{ "sound", GAME_SOUND_SIZE, APACK_MEMORY,
		"the Z80 program's data and music: the stretches the sound data gives" },
	{ "tiles", GAME_TILES_SIZE, APACK_MEMORY, "the K052109's tiles: the stretches the sheets give" },
	{ "sprites", GAME_SPRITES_SIZE, APACK_MEMORY, "the K053245's sprites: the stretches the sheets give" },
	{ "samples", GAME_SAMPLES_SIZE, APACK_MEMORY, "the K053260's samples: the stretches the samples give" },
	{ "eeprom", GAME_EEPROM_SIZE, APACK_MEMORY, "the ER5911 as the board leaves the factory" } };

/* The version's part the layout does not have: the names and places of the tables both programs' C reads by name (the
   decompiler's registries, src/table.c and src/sound/tables.c) */
static uint32_t tables_version(uint32_t hash)
{
	for (size_t index = 0; index < game_table_count; index++)
		hash = apack_hash32(apack_hash(hash, game_tables[index].name, strlen(game_tables[index].name) + 1),
			game_tables[index].address);
	for (size_t index = 0; index < sound_table_count; index++)
		hash = apack_hash32(apack_hash(hash, sound_tables[index].name, strlen(sound_tables[index].name) + 1),
			sound_tables[index].address);
	return hash;
}

const apack_game game_assets_game = { PACK_MAGIC, GAME_ASSETS_REGIONS, REGIONS, assets_layout, tables_version,
	"ssriders_assets_check" };

size_t game_assets_size(game_assets_region region)
{
	return region < GAME_ASSETS_REGIONS ? REGIONS[region].size : 0;
}

const char *game_assets_name(game_assets_region region)
{
	return region < GAME_ASSETS_REGIONS ? REGIONS[region].name : "";
}

/* The folder's loaders into 'into', their bytes marked in 'given', and the program's pieces given */
static const char *read_folder(const char *folder, const game_assets_memory *into, uint8_t *const *given)
{
	const char *problem;
	const uint8_t *data;
	uint32_t address;
	size_t length;

	if ((problem = assets_load(folder)) != NULL)
		return problem;
	for (size_t index = 0; (data = assets_piece(index, &address, &length)) != NULL; index++)
		if (!apack_give(&game_assets_state, GAME_ASSETS_PROGRAM, address, data, length))
			return apack_problem(&game_assets_state);
	if ((problem = assets_graphics_load(folder, into[GAME_ASSETS_TILES].memory, into[GAME_ASSETS_SPRITES].memory,
			given[GAME_ASSETS_TILES], given[GAME_ASSETS_SPRITES])) != NULL
		|| (problem = assets_samples_load(folder, into[GAME_ASSETS_SAMPLES].memory,
			given[GAME_ASSETS_SAMPLES])) != NULL
		|| (problem = assets_sound_load(folder, into[GAME_ASSETS_SOUND].memory, given[GAME_ASSETS_SOUND])) != NULL
		|| (problem = assets_eeprom_load(folder, into[GAME_ASSETS_EEPROM].memory)) != NULL)
		return problem;
	/* (the EEPROM's file gives all of it) */
	memset(given[GAME_ASSETS_EEPROM], 1, REGIONS[GAME_ASSETS_EEPROM].size);
	for (int region = 0; region < GAME_ASSETS_REGIONS; region++)
		if (region != GAME_ASSETS_PROGRAM
			&& !apack_give_marked(&game_assets_state, region, into[region].memory, given[region]))
			return apack_problem(&game_assets_state);
	return apack_end(&game_assets_state);
}

const char *game_assets_load_into(const char *folder, const game_assets_memory into[GAME_ASSETS_REGIONS])
{
	uint8_t *given[GAME_ASSETS_REGIONS] = { NULL };
	const char *problem = apack_begin(&game_assets_state, &game_assets_game, into);

	for (int region = 0; !problem && region < GAME_ASSETS_REGIONS; region++)
		if (region != GAME_ASSETS_PROGRAM && !(given[region] = calloc(REGIONS[region].size, 1)))
			problem = "no memory to load the assets";
	if (!problem)
		problem = read_folder(folder, into, given);
	/* (the load has the pieces now, or no load has) */
	assets_forget();
	for (int region = 0; region < GAME_ASSETS_REGIONS; region++)
		free(given[region]);
	return problem;
}

size_t game_assets_loaded_spans(game_assets_region region, const game_assets_span **spans)
{
	return apack_loaded_spans(&game_assets_state, region, spans);
}

const uint8_t *assets_data_at(uint32_t address)
{
	return apack_piece_at(&game_assets_state, GAME_ASSETS_PROGRAM, address & 0xFFFFFFu, NULL);
}

size_t assets_count(void)
{
	const apack_span *spans;

	return apack_loaded_spans(&game_assets_state, GAME_ASSETS_PROGRAM, &spans);
}

/* ---- the pack and the ROM set ---- */

uint32_t game_assets_version(void)
{
	return apack_version(&game_assets_game);
}

const char *game_assets_pack_write(const char *path)
{
	return apack_pack_write(&game_assets_state, path);
}

int game_assets_is_pack(const char *path)
{
	return apack_is_pack(&game_assets_game, path);
}

const char *game_assets_pack_load_into(const char *path, const game_assets_memory into[GAME_ASSETS_REGIONS])
{
	return apack_pack_load(&game_assets_state, &game_assets_game, path, into);
}

const char *game_assets_pack_load_bytes_into(const uint8_t *bytes, size_t size,
	const game_assets_memory into[GAME_ASSETS_REGIONS])
{
	return apack_pack_load_bytes(&game_assets_state, &game_assets_game, bytes, size, into);
}

const char *game_assets_rom_set_load_into(const char *source, const game_assets_memory into[GAME_ASSETS_REGIONS])
{
	static uint8_t *const rom[GAME_ASSETS_REGIONS] = {
		game_program, game_sound, game_tiles, game_sprites, game_samples, game_eeprom };
	const char *problem = game_rom_set_load(source);

	if (!problem)
		problem = apack_rom_load(&game_assets_state, &game_assets_game, rom, into);
	/* (the program's image: the load keeps its data as the pieces, and the rest of the ROM is no one's) */
	memset(game_program, 0, GAME_PROGRAM_SIZE);
	return problem;
}
