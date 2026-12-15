/**
 *    Name:        rom_set.c
 *    Description: the player's ROM set into the board's memory (game/data.h), from a .zip or a folder
 *    Version:     0.1.0
 *    Created:     22-11-2026
 *    Modified:    22-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Each of the set's 11 files is known by its CRC32: in a .zip by its own, whatever its name (stored or
 *    deflated: inflate.c); in a folder by MAME's name, or in the folder's ssriders.zip. The regions are laid out
 *    after ROM_START( ssriders ) and init_ssriders in MAME's src/mame/konami/tmnt.cpp (BSD-3-Clause). The reference
 *    runs the original code, so it reads the set when it starts, as MAME does.
 */
#include "game/extract.h"

#include "game/data.h"
#include "inflate.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ZIP_END             0x06054B50u    /* the end of the central directory */
#define ZIP_ENTRY           0x02014B50u    /* a central directory entry */
#define ZIP_LOCAL           0x04034B50u    /* a local header */
#define ZIP_STORED          0
#define ZIP_DEFLATED        8
#define ZIP_COMMENT_MOST    0xFFFFu
#define SET_ZIP             "ssriders.zip"    /* MAME's name for the set's .zip */

typedef struct
{
	const char *name;
	uint32_t crc, size;
} rom_file;

enum
{
	PROG_EVEN_0, PROG_ODD_0, PROG_EVEN_1, PROG_ODD_1, SOUND, TILES_1, TILES_2, SPRITES_1, SPRITES_2, PCM, EEPROM, FILES
};

static const rom_file files[FILES] = {
	{ "064eac02.8e", 0x5a5425f4u, 0x040000u },
	{ "064eac03.8g", 0x093c00fbu, 0x040000u },
	{ "064eab04.10e", 0xef2315bdu, 0x020000u },
	{ "064eab05.10g", 0x51d6fbc4u, 0x020000u },
	{ "064e01.2f", 0x44b9bc52u, 0x010000u },
	{ "064e12.16k", 0xe2bdc619u, 0x080000u },
	{ "064e11.12k", 0x2d8ca8b0u, 0x080000u },
	{ "064e09.7l", 0x4160c372u, 0x100000u },
	{ "064e07.3l", 0x64dd673cu, 0x100000u },
	{ "064e06.1d", 0x59810df9u, 0x100000u },
	{ "ssriders_eac.nv", 0xf6d641a7u, 0x000080u },
};

static uint32_t crc32_of(const uint8_t *data, uint32_t size)
{
	static uint32_t table[256];
	uint32_t crc = 0xFFFFFFFFu, index;
	int bit;

	if (table[1] == 0u)
		for (index = 0; index < 256u; index++)
		{
			table[index] = index;
			for (bit = 0; bit < 8; bit++)
				table[index] = (table[index] >> 1) ^ (0xEDB88320u & (0u - (table[index] & 1u)));
		}
	for (index = 0; index < size; index++)
		crc = (crc >> 8) ^ table[(crc ^ data[index]) & 0xFFu];
	return ~crc;
}

static uint32_t little16(const uint8_t *bytes)
{
	return (uint32_t)bytes[0] | (uint32_t)bytes[1] << 8;
}

static uint32_t little32(const uint8_t *bytes)
{
	return little16(bytes) | little16(bytes + 2) << 16;
}

/* A whole file into memory (the caller frees it), or NULL */
static uint8_t *read_whole(const char *path, size_t *size)
{
	FILE *input = fopen(path, "rb");
	uint8_t *data = NULL;
	long length;

	if (!input)
		return NULL;
	if (fseek(input, 0, SEEK_END) == 0 && (length = ftell(input)) > 0 && fseek(input, 0, SEEK_SET) == 0
		&& (data = malloc((size_t)length)) != NULL && fread(data, 1, (size_t)length, input) != (size_t)length)
	{
		free(data);
		data = NULL;
	}
	fclose(input);
	if (data)
		*size = (size_t)length;
	return data;
}

/* The set's files in the .zip 'zip' ('size' bytes) into 'chips', by their CRC32: 0 when it is no .zip */
static int read_zip(const uint8_t *zip, size_t size, uint8_t **chips)
{
	size_t end, entry, local;
	uint32_t entries, index;
	int file;

	if (size < 22)
		return 0;
	for (end = size - 22;; end--)
	{
		if (little32(zip + end) == ZIP_END)
			break;
		if (end == 0 || size - end > 22 + ZIP_COMMENT_MOST)
			return 0;
	}
	entries = little16(zip + end + 10);
	entry = little32(zip + end + 16);
	for (index = 0; index < entries; index++)
	{
		uint32_t method, crc, packed, unpacked;

		if (entry > size || size - entry < 46 || little32(zip + entry) != ZIP_ENTRY)
			return 0;
		method = little16(zip + entry + 10);
		crc = little32(zip + entry + 16);
		packed = little32(zip + entry + 20);
		unpacked = little32(zip + entry + 24);
		local = little32(zip + entry + 42);
		entry += 46 + little16(zip + entry + 28) + little16(zip + entry + 30) + little16(zip + entry + 32);
		for (file = 0; file < FILES; file++)
			if (!chips[file] && files[file].crc == crc && files[file].size == unpacked)
				break;
		if (file == FILES || local > size || size - local < 30 || little32(zip + local) != ZIP_LOCAL)
			continue;
		local += 30 + little16(zip + local + 26) + little16(zip + local + 28);
		if (local > size || packed > size - local || (method == ZIP_STORED && packed != unpacked)
			|| !(chips[file] = malloc(unpacked)))
			continue;    /* (what the entry says does not fit the file) */
		if ((method == ZIP_STORED ? (memcpy(chips[file], zip + local, unpacked), 1)
				: method == ZIP_DEFLATED && inflate_raw(zip + local, packed, chips[file], unpacked))
			&& crc32_of(chips[file], unpacked) == crc)
			continue;
		free(chips[file]);
		chips[file] = NULL;
	}
	return 1;
}

/* The set's files in the folder 'folder' into 'chips', by their MAME names and their CRC32 */
static void read_folder(const char *folder, uint8_t **chips)
{
	char path[1024];
	int file;

	for (file = 0; file < FILES; file++)
	{
		size_t size = 0;

		snprintf(path, sizeof(path), "%s/%s", folder, files[file].name);
		chips[file] = read_whole(path, &size);
		if (chips[file] && (size != files[file].size || crc32_of(chips[file], files[file].size) != files[file].crc))
		{
			free(chips[file]);
			chips[file] = NULL;
		}
	}
}

/* ROM_LOAD16_BYTE: even bytes from one chip, odd bytes from the other */
static void interleave16(uint8_t *out, const uint8_t *even, const uint8_t *odd, uint32_t size)
{
	uint32_t index;

	for (index = 0; index < size; index++)
	{
		out[index * 2u] = even[index];
		out[index * 2u + 1u] = odd[index];
	}
}

/* ROM_LOAD32_WORD: every 4-byte group takes a 16-bit word of each chip, the first chip's first */
static void interleave32(uint8_t *out, const uint8_t *first, const uint8_t *second, uint32_t size)
{
	uint32_t word;

	for (word = 0; word < size / 2u; word++)
	{
		out[word * 4u] = first[word * 2u];
		out[word * 4u + 1u] = first[word * 2u + 1u];
		out[word * 4u + 2u] = second[word * 2u];
		out[word * 4u + 3u] = second[word * 2u + 1u];
	}
}

const char *game_rom_set_load(const char *source)
{
	static char problem[96];
	uint8_t *chips[FILES] = { NULL };
	size_t size = 0;
	uint8_t *whole = read_whole(source, &size);
	int file;

	if (whole)
	{
		const int zip = read_zip(whole, size, chips);

		free(whole);
		if (!zip)
			return "not a .zip";
	}
	else
	{
		char zip_path[1024];

		read_folder(source, chips);
		/* (a folder that holds the set's .zip, as MAME keeps it) */
		snprintf(zip_path, sizeof(zip_path), "%s/" SET_ZIP, source);
		if ((whole = read_whole(zip_path, &size)) != NULL)
		{
			read_zip(whole, size, chips);
			free(whole);
		}
	}
	problem[0] = '\0';
	for (file = 0; file < FILES && !problem[0]; file++)
		if (!chips[file])
			snprintf(problem, sizeof(problem), "no %s (or not this version of it)", files[file].name);
	if (!problem[0])
	{
		interleave16(game_program, chips[PROG_EVEN_0], chips[PROG_ODD_0], 0x40000u);
		interleave16(game_program + 0x80000u, chips[PROG_EVEN_1], chips[PROG_ODD_1], 0x20000u);
		memcpy(game_sound, chips[SOUND], GAME_SOUND_SIZE);
		interleave32(game_tiles, chips[TILES_1], chips[TILES_2], 0x80000u);
		interleave32(game_sprites, chips[SPRITES_1], chips[SPRITES_2], 0x100000u);
		memcpy(game_samples, chips[PCM], GAME_SAMPLES_SIZE);
		memcpy(game_eeprom, chips[EEPROM], GAME_EEPROM_SIZE);
	}
	for (file = 0; file < FILES; file++)
		free(chips[file]);
	return problem[0] ? problem : NULL;
}