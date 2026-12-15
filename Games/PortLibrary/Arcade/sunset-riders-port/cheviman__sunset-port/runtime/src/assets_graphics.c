/**
 *    Name:        assets_graphics.c
 *    Description: the tiles, the sprites and the factory EEPROM loaded from the game's assets (game/assets.h)
 *    Version:     0.2.0
 *    Created:     08-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The formats are the ones tools/graphics_assets.py and tools/eeprom_assets.py write:
 *      tiles/tiles.txt, sprites/sprites.txt   a line a sheet: NAME CODE CODE ..., the codes hex, '#' a comment
 *      tiles/NAME.png, sprites/NAME.png       8-bit indexed PNGs (png.h): the pen is the index & 15, a tile 8 x 8,
 *                                             a sprite cell 16 x 16
 *      eeprom.txt                             a line "u8 VALUE ...", the values hex, '#' a comment
 */
#include "game/assets.h"

#include "game/data.h"
#include "png.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char g_problem[512];

static int fail(const char *format, ...)
{
	va_list arguments;

	va_start(arguments, format);
	vsnprintf(g_problem, sizeof(g_problem), format, arguments);
	va_end(arguments);
	return 0;
}

static char *read_file(const char *path, size_t *size)
{
	FILE *file = fopen(path, "rb");
	char *data;
	long length;

	if (!file)
		return NULL;
	if (fseek(file, 0, SEEK_END) != 0 || (length = ftell(file)) < 0 || fseek(file, 0, SEEK_SET) != 0)
	{
		fclose(file);
		return NULL;
	}
	data = malloc((size_t)length + 1);
	if (data && length && fread(data, 1, (size_t)length, file) != (size_t)length)
	{
		free(data);
		data = NULL;
	}
	fclose(file);
	if (data)
	{
		data[length] = 0;
		if (size)
			*size = (size_t)length;
	}
	return data;
}

static char *read_asset(const char *folder, const char *path)
{
	char full[1024];
	char *text;

	snprintf(full, sizeof(full), "%s/%s", folder, path);
	if (!(text = read_file(full, NULL)))
		fail("no %s in the assets", path);
	return text;
}

/* The next line of a text read whole, from '*cursor', ended in place (without its '\r'); NULL at its end */
static char *next_line(char **cursor)
{
	char *line = *cursor, *end;
	size_t length;

	if (!*line)
		return NULL;
	end = strchr(line, '\n');
	if (end)
	{
		*end = 0;
		*cursor = end + 1;
	}
	else
		*cursor = line + strlen(line);
	length = strlen(line);
	if (length && line[length - 1] == '\r')
		line[length - 1] = 0;
	return line;
}

static int space_char(char c)
{
	return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
}

/* The next word of a line from '*cursor', ended in place; NULL when there is none */
static char *next_token(char **cursor)
{
	char *at = *cursor, *start;

	while (space_char(*at))
		at++;
	if (!*at)
	{
		*cursor = at;
		return NULL;
	}
	start = at;
	while (*at && !space_char(*at))
		at++;
	if (*at)
		*at++ = 0;
	*cursor = at;
	return start;
}

static int hex_number(const char *text, uint32_t *value)
{
	char *end;
	unsigned long parsed;

	if (!text || !*text)
		return 0;
	parsed = strtoul(text, &end, 16);
	if (*end)
		return 0;
	*value = (uint32_t)parsed;
	return 1;
}

/* An 8 x 8 block of pens at (left, top) of a sheet into its 32 bytes (graphics.py's _block_bytes): for row 0..7,
   for lane 0..3, out[4 * row + lane] has bit (7 - x) set to bit 'lane' of the pen at (left + x, top + row) */
static void block_bytes(const png_image *image, uint32_t left, uint32_t top, uint8_t *out)
{
	for (uint32_t row = 0; row < 8; row++)
		for (uint32_t lane = 0; lane < 4; lane++)
		{
			uint8_t value = 0;

			for (uint32_t x = 0; x < 8; x++)
			{
				const uint32_t pen = image->pixels[(size_t)(top + row) * image->width + left + x] & 15u;

				value |= (uint8_t)(((pen >> lane) & 1u) << (7 - x));
			}
			out[row * 4 + lane] = value;
		}
}

/* A sprite cell's 128 bytes at (left, top) of a sheet (graphics.py's cell_bytes): four 8 x 8 blocks, the top left
   at byte 0, the top right at 32, the bottom left at 64, the bottom right at 96 */
static void sprite_bytes(const png_image *image, uint32_t left, uint32_t top, uint8_t *out)
{
	block_bytes(image, left, top, out);
	block_bytes(image, left + 8, top, out + 32);
	block_bytes(image, left, top + 8, out + 64);
	block_bytes(image, left + 8, top + 8, out + 96);
}

/* The sheets 'sub'/'sub'.txt lists ("NAME CODE ..."): each sheet's cells into the region, 'columns' a row, their
   bytes marked in 'given' (NULL: not) */
static int read_sheets(const char *folder, const char *sub, uint8_t *region, uint8_t *given, size_t region_size,
	const char *region_name, uint32_t size, uint32_t columns, uint32_t cell_bytes)
{
	char path[1024], *text, *cursor, *line;
	const uint32_t codes = (uint32_t)(region_size / cell_bytes);
	int ok = 1;

	snprintf(path, sizeof(path), "%s/%s.txt", sub, sub);
	if (!(text = read_asset(folder, path)))
		return 0;
	cursor = text;
	while (ok && (line = next_line(&cursor)) != NULL)
	{
		char *at = line, *sheet = next_token(&at), *item;
		png_image image;
		const char *problem;
		uint32_t cell = 0;

		if (!sheet || sheet[0] == '#')
			continue;
		snprintf(path, sizeof(path), "%s/%s/%s.png", folder, sub, sheet);
		if ((problem = png_read(path, &image)) != NULL)
		{
			ok = fail("%s/%s.png %s", sub, sheet, problem);
			break;
		}
		while (ok && (item = next_token(&at)) != NULL)
		{
			uint32_t code;
			uint8_t bytes[128];
			const uint32_t left = (cell % columns) * size, top = (cell / columns) * size;

			if (!hex_number(item, &code) || code >= codes)
				ok = fail("%s/%s.txt: %s, %s is no code of the %s", sub, sub, sheet, item, region_name);
			else if (left + size > image.width || top + size > image.height)
				ok = fail("%s/%s.png is smaller than its codes", sub, sheet);
			else
			{
				if (size == 8)
					block_bytes(&image, left, top, bytes);
				else
					sprite_bytes(&image, left, top, bytes);
				memcpy(region + code * cell_bytes, bytes, cell_bytes);
				if (given)
					memset(given + code * cell_bytes, 1, cell_bytes);
			}
			cell++;
		}
		png_free(&image);
	}
	free(text);
	return ok;
}

const char *assets_graphics_load(const char *folder, uint8_t *tiles, uint8_t *sprites, uint8_t *tiles_given,
	uint8_t *sprites_given)
{
	memset(tiles, 0, GAME_TILES_SIZE);
	memset(sprites, 0, GAME_SPRITES_SIZE);
	if (tiles_given)
		memset(tiles_given, 0, GAME_TILES_SIZE);
	if (sprites_given)
		memset(sprites_given, 0, GAME_SPRITES_SIZE);
	if (!read_sheets(folder, "tiles", tiles, tiles_given, GAME_TILES_SIZE, "tiles", 8, 32, 32))
		return g_problem;
	if (!read_sheets(folder, "sprites", sprites, sprites_given, GAME_SPRITES_SIZE, "sprites", 16, 16, 128))
		return g_problem;
	return NULL;
}

const char *assets_eeprom_load(const char *folder, uint8_t *eeprom)
{
	char *text = read_asset(folder, "eeprom.txt"), *cursor = text, *line;
	uint8_t data[GAME_EEPROM_SIZE];
	size_t count = 0;
	int ok = text != NULL;

	while (ok && (line = next_line(&cursor)) != NULL)
	{
		char *comment = strchr(line, '#'), *at = line, *kind, *item;

		if (comment)
			*comment = 0;
		if (!(kind = next_token(&at)))
			continue;
		if (strcmp(kind, "u8"))
			ok = fail("eeprom.txt: a line no format reads: %s", kind);
		while (ok && (item = next_token(&at)) != NULL)
		{
			uint32_t value;

			if (count >= GAME_EEPROM_SIZE || !hex_number(item, &value) || value > 0xFFu)
				ok = fail("eeprom.txt: %s is no byte of the EEPROM's %d", item, GAME_EEPROM_SIZE);
			else
				data[count++] = (uint8_t)value;
		}
	}
	free(text);
	if (ok && count != GAME_EEPROM_SIZE)
		ok = fail("eeprom.txt gives %u bytes, the EEPROM has %d", (unsigned)count, GAME_EEPROM_SIZE);
	if (ok)
		memcpy(eeprom, data, count);
	return ok ? NULL : g_problem;
}
