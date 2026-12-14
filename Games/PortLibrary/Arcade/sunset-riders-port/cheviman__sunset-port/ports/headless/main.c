/**
 *    Name:        main.c
 *    Description: runs the game with no screen or sound, with the controls a script drives, and writes hashes of
 *                 every frame in the formats tools/core/konami/reference/kref writes
 *    Version:     0.4.0
 *    Created:     30-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: ssriders_game_headless [--frames N] [--hashes FILE] [--sound-hashes FILE] [--script FILE] [--service]
 *                                  [--assets FOLDER|PACK] [--dump FRAME ... --dump-dir DIR]
 *                                  [--video-hashes FILE] [--video-dump FRAME ... --video-dir DIR]
 *           ssriders_game_headless --write-pack FILE [--assets FOLDER|PACK | --rom-set ROM_SET]
 *           ssriders_game_headless --assets-check [--assets FOLDER] [--rom FOLDER]
 *    The game runs on its assets alone (game/assets.h): --assets (their folder or their pack, ssriders.assets), else
 *    the environment's SSRIDERS_ASSETS (so tools/check_scenarios.py runs the scenarios on a pack), else the folder
 *    'assets': the program's data
 *    (tools/data_assets.py), the tiles and sprites (tools/graphics_assets.py), the samples (tools/sound_assets.py),
 *    the sound program's data and music (tools/sound_data_assets.py) and the EEPROM's first contents
 *    (tools/eeprom_assets.py). --rom-set loads them from the player's ROM set instead (a .zip or a folder), through
 *    the assets' layout; else it reads no ROM.
 *
 *    --write-pack writes the pack of what it loaded and stops.
 *
 *    --assets-check reads the ROM set (--rom, or the folder 'rom') and compares every byte the assets give with
 *    it, region by region, says what differs and runs nothing.
 *
 *    The board runs with frame timing (ssriders/frame.h), as a kref built with it does by default; the script is
 *    applied when each VBLANK starts, and the hashes are kref's ("FRAME HASH": ssriders_state_hash; with
 *    --sound-hashes, "FRAME SAMPLES RAM", the sound board's), so the two compare line by line. The sound board only
 *    runs with --sound-hashes, as kref's only does with its sound options, with which the Z80's answers are its
 *    own: --hashes compares with a kref that has them too, or with one that has none when this has none.
 *
 *    --dump writes the board's memories at the end of those frames into --dump-dir's folder as kref --dump does
 *    (FRAME_work_ram.bin, in the order of the addresses, and the palette, the tile RAM and the sprite RAM), to
 *    compare them. --service holds the test switch.
 *
 *    --video-hashes and --video-dump draw every frame with the game's video (ssriders/video.h) when its VBLANK
 *    starts: "FRAME HASH" of each frame's pixels, a line as kref --video-hashes writes them (the same FNV-1a over
 *    red, green and blue), and those frames as BMP (DIR/frame_N.bmp, 288 x 224, as kref --video-dump writes them),
 *    to look at a picture that differs. tools/check_scenarios.py --video compares the two hash files.
 */
#include "game/assets.h"
#include "game/data.h"
#include "game/extract.h"
#include "game/game.h"
#include "ssriders/machine.h"
#include "ssriders/program.h"
#include "ssriders/script.h"
#include "ssriders/sound_board.h"
#include "ssriders/video.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define USAGE "Usage: ssriders_game_headless [--frames N] [--hashes FILE] [--sound-hashes FILE] [--script FILE]" \
	" [--service] [--assets FOLDER|PACK] [--dump FRAME ... --dump-dir DIR] [--video-hashes FILE]" \
	" [--video-dump FRAME ... --video-dir DIR]\n       ssriders_game_headless --write-pack FILE" \
	" [--assets FOLDER|PACK | --rom-set ROM_SET]\n       ssriders_game_headless --assets-check [--assets FOLDER]" \
	" [--rom FOLDER]\n"
#define DUMPS_MAX 64

static uint64_t frames_wanted = 600;
static FILE *hashes;
static FILE *sound_hashes;
static ssriders_script *script;
static uint64_t dumps[DUMPS_MAX];
static int dump_count;
static const char *dump_dir = ".";
static FILE *video_hashes;
static uint64_t video_dumps[DUMPS_MAX];
static int video_dump_count;
static const char *video_dir = ".";
static ssriders_frame frame_drawn;

/* The board's memories into dump_dir, a file each, as kref --dump writes them */
static void dump_memories(void)
{
	uint8_t work_ram[SSRIDERS_WORK_RAM_SIZE];
	const struct { const char *name; const void *data; size_t size; } memories[] = {
		{ "work_ram", work_ram, sizeof(work_ram) },
		{ "palette", ssriders_board.palette, sizeof(ssriders_board.palette) },
		{ "tile_ram", ssriders_board.tile_ram, sizeof(ssriders_board.tile_ram) },
		{ "sprite_ram", ssriders_board.sprite_ram, sizeof(ssriders_board.sprite_ram) },
	};

	for (uint32_t offset = 0; offset < SSRIDERS_WORK_RAM_SIZE; offset++)
		work_ram[offset] = *ssriders_work_ram_byte(SSRIDERS_WORK_RAM + offset);
	for (size_t index = 0; index < sizeof(memories) / sizeof(memories[0]); index++)
	{
		char path[1024];
		FILE *file;

		snprintf(path, sizeof(path), "%s/%" PRIu64 "_%s.bin", dump_dir, ssriders_board.frame, memories[index].name);
		file = fopen(path, "wb");
		if (!file)
		{
			fprintf(stderr, "%s: cannot be written\n", path);
			exit(1);
		}
		fwrite(memories[index].data, 1, memories[index].size, file);
		fclose(file);
	}
}

/* The frame drawn as a 24-bit BMP into video_dir, as kref --video-dump writes it (its rows from the bottom) */
static void write_bmp(void)
{
	enum { ROW = (SSRIDERS_VIDEO_WIDTH * 3 + 3) & ~3, SIZE = 54 + ROW * SSRIDERS_VIDEO_HEIGHT };
	static uint8_t file_data[SIZE];
	char path[1024];
	FILE *file;

	memset(file_data, 0, sizeof(file_data));
	for (int byte = 0; byte < 4; byte++)
	{
		file_data[2 + byte] = (uint8_t)((uint32_t)SIZE >> (8 * byte));
		file_data[10 + byte] = (uint8_t)(54u >> (8 * byte));
		file_data[14 + byte] = (uint8_t)(40u >> (8 * byte));
		file_data[18 + byte] = (uint8_t)((uint32_t)SSRIDERS_VIDEO_WIDTH >> (8 * byte));
		file_data[22 + byte] = (uint8_t)((uint32_t)SSRIDERS_VIDEO_HEIGHT >> (8 * byte));
	}
	file_data[0] = 'B';
	file_data[1] = 'M';
	file_data[26] = 1;
	file_data[28] = 24;
	for (int y = 0; y < SSRIDERS_VIDEO_HEIGHT; y++)
		for (int x = 0; x < SSRIDERS_VIDEO_WIDTH; x++)
		{
			const uint32_t pixel = frame_drawn.pixels[y * SSRIDERS_VIDEO_WIDTH + x];
			uint8_t *out = &file_data[54 + (size_t)(SSRIDERS_VIDEO_HEIGHT - 1 - y) * ROW + (size_t)x * 3];

			out[0] = (uint8_t)pixel;
			out[1] = (uint8_t)(pixel >> 8);
			out[2] = (uint8_t)(pixel >> 16);
		}
	snprintf(path, sizeof(path), "%s/frame_%" PRIu64 ".bmp", video_dir, ssriders_board.frame);
	file = fopen(path, "wb");
	if (!file)
	{
		fprintf(stderr, "%s: cannot be written\n", path);
		exit(1);
	}
	fwrite(file_data, 1, sizeof(file_data), file);
	fclose(file);
}

/* The video takes the scroll when VBLANK ends and draws the frame when it starts, before the board's events, as
   kref's reference does */
static void on_vblank_end(void)
{
	ssriders_video_vblank_end();
}

static void on_vblank_start(void)
{
	ssriders_video_vblank_start(&frame_drawn);
}

static void on_frame_done(void)
{
	/* the controls change when the VBLANK starts, then the frame's state is taken */
	if (script)
		ssriders_script_apply(script, ssriders_board.frame);
	game_end_frame();
	if (hashes)
		fprintf(hashes, "%" PRIu64 " %016" PRIx64 "\n", ssriders_board.frame, ssriders_state_hash());
	if (sound_hashes)
		fprintf(sound_hashes, "%" PRIu64 " %016" PRIx64 " %016" PRIx64 "\n", ssriders_board.frame,
			ssriders_sound_samples_hash(), ssriders_sound_state_hash());
	if (video_hashes)
		fprintf(video_hashes, "%" PRIu64 " %016" PRIx64 "\n", ssriders_board.frame, ssriders_video_hash(&frame_drawn));
	for (int index = 0; index < video_dump_count; index++)
		if (video_dumps[index] == ssriders_board.frame)
		{
			write_bmp();
			break;
		}
	for (int index = 0; index < dump_count; index++)
		if (dumps[index] == ssriders_board.frame)
		{
			dump_memories();
			break;
		}
	if (ssriders_board.frame >= frames_wanted)
		program_stop();
}

static FILE *open_output(const char *path)
{
	FILE *file = fopen(path, "w");

	if (!file)
	{
		fprintf(stderr, "%s: cannot be written\n", path);
		exit(1);
	}
	return file;
}

/* A region the assets give against the ROM set's ('given' NULL: every byte): how many bytes differ, said */
static size_t compare_region(const char *what, const uint8_t *assets, const uint8_t *rom, const uint8_t *given,
	size_t size)
{
	size_t count = 0, differ = 0, first = 0;

	for (size_t at = 0; at < size; at++)
	{
		if (given && !given[at])
			continue;
		count++;
		if (assets[at] != rom[at] && differ++ == 0)
			first = at;
	}
	printf("%s: %u bytes, %u differ from the ROM set's", what, (unsigned)count, (unsigned)differ);
	if (differ)
		printf(" (the first at %06X)", (unsigned)first);
	printf("\n");
	return differ;
}

/* Every byte the assets give against the ROM set's, region by region (the ROM set in game/data.h's regions) */
static int check_assets(const char *folder)
{
	static uint8_t tiles[GAME_TILES_SIZE], sprites[GAME_SPRITES_SIZE], samples[GAME_SAMPLES_SIZE];
	static uint8_t sound[GAME_SOUND_SIZE], sound_given[GAME_SOUND_SIZE], eeprom[GAME_EEPROM_SIZE];
	uint32_t first = 0;
	const char *name = "", *problem;
	size_t given = 0, differ;

	if ((problem = assets_load(folder)) != NULL
		|| (problem = assets_graphics_load(folder, tiles, sprites, NULL, NULL)) != NULL
		|| (problem = assets_samples_load(folder, samples, NULL)) != NULL
		|| (problem = assets_sound_load(folder, sound, sound_given)) != NULL
		|| (problem = assets_eeprom_load(folder, eeprom)) != NULL)
	{
		fprintf(stderr, "The game's assets in %s cannot be read: %s\n", folder, problem);
		return 1;
	}
	differ = assets_compare(game_program, GAME_PROGRAM_SIZE, &first, &name, &given);
	printf("the program's data: %u pieces, %u bytes, %u differ from the ROM set's", (unsigned)assets_folder_pieces(),
		(unsigned)given, (unsigned)differ);
	if (differ)
		printf(" (the first at %06X, in %s)", (unsigned)first, name);
	printf("\n");
	differ += compare_region("the sound program's data", sound, game_sound, sound_given, GAME_SOUND_SIZE);
	differ += compare_region("the tiles", tiles, game_tiles, NULL, GAME_TILES_SIZE);
	differ += compare_region("the sprites", sprites, game_sprites, NULL, GAME_SPRITES_SIZE);
	differ += compare_region("the samples", samples, game_samples, NULL, GAME_SAMPLES_SIZE);
	differ += compare_region("the EEPROM", eeprom, game_eeprom, NULL, GAME_EEPROM_SIZE);
	return differ ? 1 : 0;
}

int main(int argc, char **argv)
{
	const char *hashes_path = NULL, *sound_hashes_path = NULL, *script_path = NULL, *video_hashes_path = NULL;
	const char *assets = getenv("SSRIDERS_ASSETS"), *rom = "rom", *rom_set = NULL, *pack = NULL, *problem;
	bool frames_given = false, service = false, assets_check = false;

	if (!assets || !*assets)
		assets = "assets";
	for (int index = 1; index < argc; index++)
	{
		if (strcmp(argv[index], "--frames") == 0 && index + 1 < argc)
		{
			frames_wanted = strtoull(argv[++index], NULL, 10);
			frames_given = true;
		}
		else if (strcmp(argv[index], "--hashes") == 0 && index + 1 < argc)
			hashes_path = argv[++index];
		else if (strcmp(argv[index], "--sound-hashes") == 0 && index + 1 < argc)
			sound_hashes_path = argv[++index];
		else if (strcmp(argv[index], "--script") == 0 && index + 1 < argc)
			script_path = argv[++index];
		else if (strcmp(argv[index], "--assets") == 0 && index + 1 < argc)
			assets = argv[++index];
		else if (strcmp(argv[index], "--rom") == 0 && index + 1 < argc)
			rom = argv[++index];
		else if (strcmp(argv[index], "--rom-set") == 0 && index + 1 < argc)
			rom_set = argv[++index];
		else if (strcmp(argv[index], "--write-pack") == 0 && index + 1 < argc)
			pack = argv[++index];
		else if (strcmp(argv[index], "--service") == 0)
			service = true;
		else if (strcmp(argv[index], "--assets-check") == 0)
			assets_check = true;
		else if (strcmp(argv[index], "--dump") == 0 && index + 1 < argc)
			while (index + 1 < argc && argv[index + 1][0] != '-' && dump_count < DUMPS_MAX)
				dumps[dump_count++] = strtoull(argv[++index], NULL, 10);
		else if (strcmp(argv[index], "--dump-dir") == 0 && index + 1 < argc)
			dump_dir = argv[++index];
		else if (strcmp(argv[index], "--video-hashes") == 0 && index + 1 < argc)
			video_hashes_path = argv[++index];
		else if (strcmp(argv[index], "--video-dump") == 0 && index + 1 < argc)
			while (index + 1 < argc && argv[index + 1][0] != '-' && video_dump_count < DUMPS_MAX)
				video_dumps[video_dump_count++] = strtoull(argv[++index], NULL, 10);
		else if (strcmp(argv[index], "--video-dir") == 0 && index + 1 < argc)
			video_dir = argv[++index];
		else
		{
			fprintf(stderr, USAGE);
			return 1;
		}
	}
	if (assets_check)
	{
		if ((problem = game_rom_set_load(rom)) != NULL)
		{
			fprintf(stderr, "The ROM set in %s cannot be read: %s\n", rom, problem);
			return 1;
		}
		return check_assets(assets);
	}
	if ((problem = rom_set ? game_load_rom_set(rom_set) : game_load(assets)) != NULL)
	{
		fprintf(stderr, rom_set ? "The ROM set %s cannot be read: %s\n" : "The game's assets in %s cannot be read: %s\n",
			rom_set ? rom_set : assets, problem);
		return 1;
	}
	if (pack)
	{
		if ((problem = game_assets_pack_write(pack)) != NULL)
		{
			fprintf(stderr, "%s: %s\n", pack, problem);
			return 1;
		}
		printf("%s: the assets pack written (version %08X)\n", pack, (unsigned)game_assets_version());
		return 0;
	}
	if ((problem = game_reset(service, sound_hashes_path != NULL)) != NULL)
	{
		fprintf(stderr, "The game does not start: %s\n", problem);
		return 1;
	}
	if (script_path)
	{
		char error[256];

		script = ssriders_script_load(script_path, error, sizeof(error));
		if (!script)
		{
			fprintf(stderr, "%s\n", error);
			return 1;
		}
		if (!frames_given && ssriders_script_frames(script))
			frames_wanted = ssriders_script_frames(script);
		ssriders_script_apply(script, 0);
	}
	if (hashes_path)
		hashes = open_output(hashes_path);
	if (sound_hashes_path)
		sound_hashes = open_output(sound_hashes_path);
	if (video_hashes_path)
		video_hashes = open_output(video_hashes_path);
	if (video_hashes || video_dump_count)
	{
		/* (every frame is drawn, as kref --video-hashes draws them: what the K052109 keeps of a tile is what it read
		   when it last drew it) */
		ssriders_video_reset();
		program_vblank_end = on_vblank_end;
		program_vblank_start = on_vblank_start;
	}

	program_frame_done = on_frame_done;
	program_run();

	if (hashes)
		fclose(hashes);
	if (sound_hashes)
		fclose(sound_hashes);
	if (video_hashes)
		fclose(video_hashes);
	if (script)
		ssriders_script_free(script);
	printf("frames:            %" PRIu64 "\n", program_frames());
	printf("interrupts taken:  %u\n", (unsigned)program_interrupts());
	printf("started again:     %u\n", (unsigned)program_restarts());
	printf("sound commands:    %u\n", (unsigned)ssriders_board.sound_irqs);
	printf("watchdog resets:   %u\n", (unsigned)ssriders_board.watchdog_resets);
	printf("unmapped reads:    %u\n", (unsigned)ssriders_board.unmapped);
	printf("unknown 053990:    %u\n", (unsigned)ssriders_board.protection_unknown);
	return 0;
}
