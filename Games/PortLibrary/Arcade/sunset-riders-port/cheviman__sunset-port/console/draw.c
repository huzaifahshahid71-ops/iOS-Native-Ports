/**
 *    Name:        draw.c
 *    Description: the console's own picture over the frame the video drew: the menu's letters (the game's own) with
 *                 their shadow, the ChevimanPorts splash, shaded and filled rectangles
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The letters are the game's own two fonts, drawn from the tiles it loaded in its texts' palettes (nothing of
 *    the ROM is in the executable), with a shadow a pixel down and to the right; "@cheviman" goes in small letters
 *    of the console's own. The splash is chevimanports.bmp, drawn centred on the board's 288x224 over black.
 */
#include "console_internal.h"
#include "game/data.h"        /* game_tiles */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SPLASH_FILE     "chevimanports.bmp"
#define SHADOW          0x000000u
#define BITMAP_HEADER   54          /* BITMAPFILEHEADER and BITMAPINFOHEADER */

#define WIDTH           SSRIDERS_VIDEO_WIDTH
#define HEIGHT          SSRIDERS_VIDEO_HEIGHT

/* ---- the picture's pixels ---- */

/* The picture's pixel at the board's x, y (WIDE's sides at x less than 0 and past WIDTH - 1) */
#define PIXEL(picture, x, y)     ((picture)->pixels[(y) * (picture)->stride + (picture)->left + (x)])
#define PICTURE_FIRST(picture)   (-(picture)->left)
#define PICTURE_END(picture)     (WIDTH + (picture)->right)

/* ---- the splash's BMP ---- */

static uint32_t read_le(const uint8_t *bytes, int count)
{
	uint32_t value = 0u;

	for (int index = count - 1; index >= 0; index--)
		value = value << 8 | bytes[index];
	return value;
}

/* folder's 'name', an uncompressed 24 or 32-bit BMP no larger than most_width x most_height, as 0x00RRGGBB, its top
   row first; NULL when it is not there or is something else */
static uint32_t *read_bmp(const char *folder, const char *name, int most_width, int most_height, int *width,
	int *height)
{
	char path[1100];
	uint8_t header[BITMAP_HEADER];
	uint8_t *row = NULL;
	uint32_t *pixels = NULL;
	uint32_t offset;
	int bytes, stride;
	bool bottom_up, whole = false;
	FILE *input;

	snprintf(path, sizeof(path), "%s%s", folder ? folder : "", name);
	if ((input = fopen(path, "rb")) == NULL)
		return NULL;
	if (fread(header, 1, sizeof(header), input) != sizeof(header) || header[0] != 'B' || header[1] != 'M')
		goto done;
	offset = read_le(&header[10], 4);
	*width = (int)read_le(&header[18], 4);
	*height = (int)(int32_t)read_le(&header[22], 4);
	bytes = (int)read_le(&header[28], 2) / 8;
	bottom_up = *height > 0;
	*height = abs(*height);
	if ((bytes != 3 && bytes != 4) || read_le(&header[30], 4) != 0u || *width <= 0 || *width > most_width
		|| *height <= 0 || *height > most_height || fseek(input, (long)offset, SEEK_SET) != 0)
		goto done;
	stride = (*width * bytes + 3) & ~3;
	row = malloc((size_t)stride);
	pixels = malloc((size_t)*width * (size_t)*height * sizeof(*pixels));
	if (!row || !pixels)
		goto done;
	for (int line = 0; line < *height; line++)
	{
		const int y = bottom_up ? *height - 1 - line : line;

		if (fread(row, 1, (size_t)stride, input) != (size_t)stride)
			goto done;
		for (int x = 0; x < *width; x++)
			pixels[y * *width + x] = read_le(&row[x * bytes], 3);
	}
	whole = true;
done:
	fclose(input);
	free(row);
	if (!whole)
	{
		free(pixels);
		return NULL;
	}
	return pixels;
}

/* ---- the letters ---- */

/* The game's own two fonts, their pixels from the tiles it loaded (game_tiles):
     small   the fixed layer's character set, 8 x 8: a character's tile is it less 30h, as the game's texts write
             them (digits 00-09, A-Z 11-2A; ',' '-' '.' '?' '!' are the texts' ';' '<' '=' '>' '?', 0B-0F; the
             apostrophe 2B). ':', '<' and '>' it has not: the console's own, in its manner (tmnt-port's)
     big     font_0091b0, 16 x 16, for the headings: a table of the program from '0' on, 8 bytes a letter, its tiles
             top left, bottom left, top right, bottom right as they go into the tile RAM, an attribute byte (bits 0-1:
             the code's bits 8-9; the character bank is 0) and the code's low byte (draw_big_font_glyph)
   Their pens: 1 to 7 the face, 8 its edge. Neither has lower case */
#define SMALL_ADVANCE   8
#define BIG_ADVANCE     16
#define OWN_COLON       0x10000     /* (no tile: own_glyphs) */
#define OWN_LESS        0x10001
#define OWN_GREATER     0x10002
#define EDGE_PEN        8
#define APOSTROPHE      0x2B
#define QUESTION        0x0E        /* '?', for a character the font has not (a key's name in CONTROLS) */

/* One colour's shades by pen, in 256ths: 8 its edge, 1 to 7 its face from light to dark */
static const int pen_shades[16] = { 0, 288, 272, 252, 228, 200, 176, 152, 48, 228, 228, 228, 228, 228, 228, 228 };

/* ':', '<' and '>' in the font's manner: '1' the face, 'B' its edge */
static const char *const own_glyphs[3][8] = {
	{ "........", "..11....", "..11B...", "...BB...", "..11....", "..11B...", "...BB...", "........" },
	{ "....11..", "...11BB.", "..11BB..", ".11BB...", "..11....", "...11...", "....11..", ".....BB." },
	{ ".11.....", "..11....", "...11...", "....11..", "...11BB.", "..11BB..", ".11BB...", "..BB...." },
};

/* A colour of the palette RAM (xBGR 555), as the video turns it into the frame's */
static uint32_t palette_colour(int entry)
{
	const uint16_t raw = (uint16_t)(ssriders_board.palette[entry * 2] << 8 | ssriders_board.palette[entry * 2 + 1]);
	uint32_t colour = 0u;

	for (int part = 0; part < 3; part++)
	{
		const uint32_t value = (raw >> (part * 5)) & 0x1Fu;

		colour |= (value << 3 | value >> 2) << (16 - part * 8);
	}
	return colour;
}

static uint32_t shaded(uint32_t colour, int shade)
{
	uint32_t result = 0u;

	for (int part = 16; part >= 0; part -= 8)
	{
		const uint32_t value = ((colour >> part) & 0xFFu) * (uint32_t)shade >> 8;

		result |= (value > 0xFFu ? 0xFFu : value) << part;
	}
	return result;
}

/* A letter's pen in its ink: a palette's pen, or one colour shaded */
static uint32_t ink_pen(uint32_t ink, int pen)
{
	if (ink & INK_PALETTE)
	{
		const int bank = (int)(ink & 0x7Fu);

		/* (a palette not loaded, or faded to black: white) */
		if (palette_colour(bank * 16 + 1) != 0u)
			return palette_colour(bank * 16 + pen);
		return shaded(0xFFFFFFu, pen_shades[pen]);
	}
	return shaded(ink, pen_shades[pen]);
}

/* A tile's pen, from the character ROM as the video reads it (four planes a row, bit 7 leftmost) */
static int tile_pen(unsigned code, int x, int y)
{
	const uint8_t *row = &game_tiles[(size_t)code * 32u + (size_t)y * 4u];
	int pen = 0;

	for (int plane = 0; plane < 4; plane++)
		pen |= ((row[plane] >> (7 - x)) & 1) << plane;
	return pen;
}

/* 8 x 8 pixels at x, y: a tile of the fixed layer's, or one of own_glyphs; pen 0 left clear; in 'ink', or all black
   (a letter's shadow) */
static void draw_cell(console_picture *picture, int x, int y, unsigned code, uint32_t ink, bool shadow)
{
	for (int row = 0; row < 8; row++)
		for (int column = 0; column < 8; column++)
		{
			int pen;

			if (code >= OWN_COLON)
			{
				const char own = own_glyphs[code - OWN_COLON][row][column];

				pen = own == '1' ? 2 : own == 'B' ? EDGE_PEN : 0;
			}
			else
				pen = tile_pen(code, column, row);
			if (pen)
				draw_fill(picture, x + column, y + row, 1, 1, shadow ? SHADOW : ink_pen(ink, pen));
		}
}

/* The small font's tile of a character; -1 for a space */
static int small_code(char c)
{
	if (c >= 'a' && c <= 'z')
		c = (char)(c - 'a' + 'A');
	if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z'))
		return c - '0';
	switch (c)
	{
	case ' ':
		return -1;
	case ',':
		return 0x0B;
	case '-':
		return 0x0C;
	case '.':
		return 0x0D;
	case '!':
		return 0x0F;
	case '\'':
		return APOSTROPHE;
	case ':':
		return OWN_COLON;
	case '<':
		return OWN_LESS;
	case '>':
		return OWN_GREATER;
	default:
		return QUESTION;
	}
}

/* A heading's letter (capitals and digits; the others left blank) */
static void draw_big_letter(console_picture *picture, int x, int y, char c, uint32_t ink, bool shadow)
{
	uint32_t entry;

	if (c >= 'a' && c <= 'z')
		c = (char)(c - 'a' + 'A');
	if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z')))
		return;
	entry = font_0091b0_ADDRESS + (uint32_t)(c - '0') * 8u;
	for (int tile = 0; tile < 4; tile++)
	{
		const uint32_t at = entry + (uint32_t)tile * 2u;
		const unsigned code = (mem_read8(at) & 3u) << 8 | mem_read8(at + 1u);

		draw_cell(picture, x + tile / 2 * 8, y + tile % 2 * 8, code, ink, shadow);
	}
}

int draw_text_width(const char *text, int size)
{
	return (int)strlen(text) * (size > 1 ? BIG_ADVANCE : SMALL_ADVANCE);
}

static void letters(console_picture *picture, int x, int y, bool big, uint32_t ink, bool shadow, const char *text)
{
	for (; *text; text++, x += big ? BIG_ADVANCE : SMALL_ADVANCE)
	{
		if (big)
			draw_big_letter(picture, x, y, *text, ink, shadow);
		else if (small_code(*text) >= 0)
			draw_cell(picture, x, y, (unsigned)small_code(*text), ink, shadow);
	}
}

void draw_text(console_picture *picture, int x, int y, int size, uint32_t ink, const char *text)
{
	letters(picture, x + 1, y + 1, size > 1, ink, true, text);
	letters(picture, x, y, size > 1, ink, false, text);
}

void draw_text_centred(console_picture *picture, int y, int size, uint32_t ink, const char *text)
{
	const int visible = PICTURE_END(picture) - PICTURE_FIRST(picture);

	draw_text(picture, PICTURE_FIRST(picture) + (visible - draw_text_width(text, size)) / 2, y, size, ink, text);
}

/* ---- the signature's small letters ---- */

/* A small font of the console's own, 5 pixels high, for "@cheviman" and the version under the title (tmnt-port's and
   simpsons-port's): the letters they need, '#' lit; a shadow under them */
static const struct
{
	char character;
	const char *rows[5];
} small_letters[] = {
	{ '@', { ".###.", "#.#.#", "#.###", "#....", ".###." } },
	{ 'c', { "...", ".##", "#..", "#..", ".##" } },
	{ 'h', { "#..", "#..", "##.", "#.#", "#.#" } },
	{ 'e', { "...", ".#.", "###", "#..", ".##" } },
	{ 'v', { "...", "#.#", "#.#", "#.#", ".#." } },
	{ 'i', { "#", ".", "#", "#", "#" } },
	{ 'm', { ".....", "##.#.", "#.#.#", "#.#.#", "#.#.#" } },
	{ 'a', { "...", ".##", "#.#", "#.#", ".##" } },
	{ 'n', { "...", "##.", "#.#", "#.#", "#.#" } },
	/* (the version after it: V0.1.0, and a testing build's -TEST and number) */
	{ 'V', { "#.#", "#.#", "#.#", "#.#", ".#." } },
	{ 'T', { "###", ".#.", ".#.", ".#.", ".#." } },
	{ 'E', { "###", "#..", "##.", "#..", "###" } },
	{ 'S', { ".##", "#..", ".#.", "..#", "##." } },
	{ '0', { ".#.", "#.#", "#.#", "#.#", ".#." } },
	{ '1', { ".#", "##", ".#", ".#", ".#" } },
	{ '2', { "##.", "..#", ".#.", "#..", "###" } },
	{ '3', { "##.", "..#", ".#.", "..#", "##." } },
	{ '4', { "#.#", "#.#", "###", "..#", "..#" } },
	{ '5', { "###", "#..", "##.", "..#", "##." } },
	{ '6', { ".##", "#..", "##.", "#.#", ".#." } },
	{ '7', { "###", "..#", ".#.", ".#.", ".#." } },
	{ '8', { ".#.", "#.#", ".#.", "#.#", ".#." } },
	{ '9', { ".#.", "#.#", ".##", "..#", "##." } },
	{ '.', { ".", ".", ".", ".", "#" } },
	{ '-', { "..", "..", "##", "..", ".." } },
};

static int small_letter(char character)
{
	for (int index = 0; index < (int)(sizeof(small_letters) / sizeof(small_letters[0])); index++)
		if (small_letters[index].character == character)
			return index;
	return -1;
}

static int small_letters_width(const char *text)
{
	int width = 0;

	for (; *text; text++)
	{
		const int index = small_letter(*text);

		width += (index < 0 ? 2 : (int)strlen(small_letters[index].rows[0])) + 1;
	}
	return width > 0 ? width - 1 : 0;
}

void draw_small_letters_centred(console_picture *picture, int y, uint32_t colour, const char *text)
{
	const int visible = PICTURE_END(picture) - PICTURE_FIRST(picture);
	int x = PICTURE_FIRST(picture) + (visible - small_letters_width(text)) / 2;

	for (; *text; text++)
	{
		const int index = small_letter(*text);
		int width;

		if (index < 0)
		{
			x += 3;
			continue;
		}
		width = (int)strlen(small_letters[index].rows[0]);
		for (int pass = 0; pass < 2; pass++)
			for (int row = 0; row < 5; row++)
				for (int column = 0; column < width; column++)
					if (small_letters[index].rows[row][column] == '#')
						draw_fill(picture, x + column + (pass ? 0 : 1), y + row + (pass ? 0 : 1), 1, 1,
							pass ? colour : SHADOW);
		x += width + 1;
	}
}

/* ---- rectangles ---- */

static uint32_t dimmed(uint32_t colour, int keep)
{
	const uint32_t red = ((colour >> 16) & 0xFFu) * (uint32_t)keep >> 8;
	const uint32_t green = ((colour >> 8) & 0xFFu) * (uint32_t)keep >> 8;
	const uint32_t blue = (colour & 0xFFu) * (uint32_t)keep >> 8;

	return red << 16 | green << 8 | blue;
}

void draw_shade(console_picture *picture, int x, int y, int width, int height, int keep)
{
	const int first = x < PICTURE_FIRST(picture) ? PICTURE_FIRST(picture) : x;
	const int end = x + width > PICTURE_END(picture) ? PICTURE_END(picture) : x + width;

	for (int row = y < 0 ? 0 : y; row < y + height && row < HEIGHT; row++)
		for (int column = first; column < end; column++)
			PIXEL(picture, column, row) = dimmed(PIXEL(picture, column, row), keep);
}

void draw_fill(console_picture *picture, int x, int y, int width, int height, uint32_t colour)
{
	const int first = x < PICTURE_FIRST(picture) ? PICTURE_FIRST(picture) : x;
	const int end = x + width > PICTURE_END(picture) ? PICTURE_END(picture) : x + width;

	for (int row = y < 0 ? 0 : y; row < y + height && row < HEIGHT; row++)
		for (int column = first; column < end; column++)
			PIXEL(picture, column, row) = colour;
}

/* ---- chevimanports.bmp ---- */

static struct
{
	uint32_t *pixels;
	int width, height;
} splash;

bool draw_load_splash(const char *folder)
{
	free(splash.pixels);
	splash.pixels = read_bmp(folder, SPLASH_FILE, WIDTH, HEIGHT, &splash.width, &splash.height);
	return splash.pixels != NULL;
}

/* The splash at half its size (Sebas, 10-12-2026: whole, it took the screen), each of its pixels the four under it
   averaged */
void draw_splash(console_picture *picture, int brightness)
{
	const int width = splash.width / 2, height = splash.height / 2;

	draw_fill(picture, PICTURE_FIRST(picture), 0, PICTURE_END(picture) - PICTURE_FIRST(picture), HEIGHT, 0x000000u);
	if (!splash.pixels)
		return;
	for (int y = 0; y < height; y++)
		for (int x = 0; x < width; x++)
		{
			const uint32_t *from = &splash.pixels[2 * y * splash.width + 2 * x];
			const uint32_t four[4] = { from[0], from[1], from[splash.width], from[splash.width + 1] };
			uint32_t red = 0, green = 0, blue = 0;

			for (int pixel = 0; pixel < 4; pixel++)
			{
				red += (four[pixel] >> 16) & 0xFFu;
				green += (four[pixel] >> 8) & 0xFFu;
				blue += four[pixel] & 0xFFu;
			}
			PIXEL(picture, (WIDTH - width) / 2 + x, (HEIGHT - height) / 2 + y) =
				dimmed((red / 4u) << 16 | (green / 4u) << 8 | blue / 4u, brightness);
		}
}
