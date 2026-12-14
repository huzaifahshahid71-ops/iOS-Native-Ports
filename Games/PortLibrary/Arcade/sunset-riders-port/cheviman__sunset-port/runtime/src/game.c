/**
 *    Name:        game.c
 *    Description: the game as the ports run it: the board with the assets in place of the ROM set, and the
 *                 decompiled program on it
 *    Version:     0.3.0
 *    Created:     30-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/game.h"

#include "game/assets.h"
#include "game/data.h"
#include "ssriders/machine.h"
#include "ssriders/program.h"
#include "ssriders/sound_board.h"

#include <string.h>

static bool g_sound;
static uint8_t g_sound_given[GAME_SOUND_SIZE];    /* the bytes of the sound program the assets give: its data */

/* The sound program's data byte at a place, where the assets give one (NULL in its code: the program stops) */
static const uint8_t *sound_data(uint32_t place)
{
	return place < GAME_SOUND_SIZE && g_sound_given[place] ? &game_sound[place] : NULL;
}

/* The sound program's data marked from the spans the last load gave (a folder's, a pack's or a ROM set's, whoever asked
   for it: a device loads its pack's bytes itself, game_assets_pack_load_bytes_into), and the sound board reading it */
static void use_sound_data(void)
{
	const game_assets_span *spans;
	const size_t count = game_assets_loaded_spans(GAME_ASSETS_SOUND, &spans);

	if (!count)
		return;    /* (no assets loaded: game_sound is read as it is) */
	memset(g_sound_given, 0, sizeof(g_sound_given));
	for (size_t index = 0; index < count; index++)
		memset(g_sound_given + spans[index].place, 1, spans[index].length);
	ssriders_sound_data = sound_data;
}

/* Where the game loads its assets into; the program's data is kept as its pieces only (assets_data_at) */
static const game_assets_memory g_into[GAME_ASSETS_REGIONS] = {
	{ NULL, NULL }, { game_sound, NULL }, { game_tiles, NULL }, { game_sprites, NULL },
	{ game_samples, NULL }, { game_eeprom, NULL } };

const char *game_load(const char *assets)
{
	return game_assets_is_pack(assets) ? game_assets_pack_load_into(assets, g_into)
		: game_assets_load_into(assets, g_into);
}

const char *game_load_rom_set(const char *source)
{
	return game_assets_rom_set_load_into(source, g_into);
}

const char *game_reset(bool service, bool sound)
{
	const char *problem;

	ssriders_reset();
	use_sound_data();
	if (service)
		ssriders_board.test_switch = 0;
	g_sound = sound;
	if (sound)
	{
		if ((problem = ssriders_sound_init()) != NULL)
			return problem;
		ssriders_sound_attach();
	}
	return program_reset();
}

void game_end_frame(void)
{
	if (g_sound)
		ssriders_sound_end_frame(ssriders_board.cycles);
}
