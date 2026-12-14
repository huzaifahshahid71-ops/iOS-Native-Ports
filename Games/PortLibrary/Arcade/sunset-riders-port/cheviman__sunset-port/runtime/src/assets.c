/**
 *    Name:        assets.c
 *    Description: the 68000 program's data loaded from the game's assets (assets/data), by name and by address
 *    Version:     0.2.0
 *    Created:     30-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The format is tools/core/data_text.py's, as tools/data_assets.py writes it (big endian, 4-byte refs, the
 *    K053251's xBGR_555 colours, the game's characters), read as data_text.Format.read does:
 *      layout.txt      a line a piece, NAME PLACE LENGTH FAMILY
 *      FAMILY.txt      its pieces as sections, [NAME]  # KIND, then their lines indented: an optional label, then
 *                      items, a type (u8, s8, u16, s16, u32, rgb) and its values (VALUE or VALUE*COUNT), text "..."
 *                      or ref NAME[+0xN]; what follows # is a comment
 *    A ref names a piece, or a place in the code, whose name ends in its address (func_001EF2, loc_008476,
 *    frame_command_set_animation_flags): the assets have no list of the code's names. When symbols.txt gives one a name with
 *    no address, data_assets.py has to write one.
 *
 *    The kinds whose lines say what their bytes give rather than the bytes are packed as tools/data_shapes.py's
 *    PACKERS do: a tile map's cells by the game's packer's rule (pack_tile_map), and an area's map or its chunks,
 *    rows along the scroll, into chunks of 8 by 8 entries (map_bytes).
 */
#include "game/assets.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROBLEM_SIZE    512
#define LINE_SIZE       8192
#define NAME_SIZE       128
#define MAX_FAMILIES    64
#define TILE_MAP_HEAD   6       /* the destination (4 bytes), the columns and the rows (0: 256) */

typedef struct
{
	char *name;
	char *family;
	uint32_t address;
	size_t length;              /* as the layout says */
	uint8_t *data;              /* NULL until its section is read */
} piece;

typedef struct
{
	uint8_t *data;
	size_t size, capacity;
} writer;

/* A section as its lines are read: its bytes, and what the packers ask of its lines */
typedef struct
{
	piece *piece;
	char kind[64];
	writer bytes;
	size_t rows;                /* the lines labelled row */
	size_t across;              /* the first one's values */
	unsigned entry;             /* the bytes of each of them */
	bool uneven;                /* another has other values, or of another type */
	bool overrun;               /* a line is only that word (tile_map_lines) */
} section;

typedef struct
{
	const char *name;
	unsigned bytes;
	bool is_signed;
} item_type;

static const item_type types[] =
{
	{ "u8", 1, false }, { "s8", 1, true }, { "u16", 2, false }, { "s16", 2, true }, { "u32", 4, false },
	{ "rgb", 2, false }
};
#define TYPE_COUNT  (sizeof(types) / sizeof(types[0]))
#define TYPE_RGB    (&types[TYPE_COUNT - 1])

static char g_problem[PROBLEM_SIZE];
static piece *g_pieces;         /* sorted by address */
static piece **g_by_name;       /* the same, sorted by name */
static size_t g_count;

static bool no_memory(void)
{
	snprintf(g_problem, sizeof(g_problem), "no memory for the program's data");
	return false;
}

/* ---- files and lines ---- */

/* A file of 'folder'/data as a text: NULL and the problem when it cannot be read */
static char *read_text(const char *folder, const char *name)
{
	char path[1024];
	char *text = NULL;
	FILE *file;
	long length;

	snprintf(path, sizeof(path), "%s/data/%s", folder, name);
	file = fopen(path, "rb");
	if (!file)
	{
		snprintf(g_problem, sizeof(g_problem), "%.400s cannot be read", path);
		return NULL;
	}
	if (fseek(file, 0, SEEK_END) == 0 && (length = ftell(file)) >= 0 && fseek(file, 0, SEEK_SET) == 0)
	{
		text = malloc((size_t)length + 1u);
		if (text && fread(text, 1, (size_t)length, file) != (size_t)length)
		{
			free(text);
			text = NULL;
		}
		if (text)
			text[length] = 0;
	}
	fclose(file);
	if (!text)
		snprintf(g_problem, sizeof(g_problem), "%.400s cannot be read whole", path);
	return text;
}

/* The next line of 'text' from '*at' into 'line', without its end; false at the end of the text. 'fits' says
   whether the whole line is there */
static bool next_line(const char **at, char *line, size_t size, bool *fits)
{
	size_t length = 0;

	*fits = true;
	if (!**at)
		return false;
	for (; **at && **at != '\n'; (*at)++)
	{
		if (**at == '\r')
			continue;
		if (length + 1u < size)
			line[length++] = **at;
		else
			*fits = false;
	}
	if (**at == '\n')
		(*at)++;
	line[length] = 0;
	return true;
}

static bool is_blank(char character)
{
	return character == ' ' || character == '\t';
}

static int hex_digit(char character)
{
	if (character >= '0' && character <= '9')
		return character - '0';
	if (character >= 'A' && character <= 'F')
		return character - 'A' + 10;
	if (character >= 'a' && character <= 'f')
		return character - 'a' + 10;
	return -1;
}

/* A line's next token from '*at', cut out of it: what is between two quotes (its place, with the quotes gone, and
   'quoted' set), or a run of anything but blanks. NULL at the end, and for a text with no end ('quoted' set) */
static char *next_token(char **at, bool *quoted)
{
	char *token = *at;
	char *end;

	*quoted = false;
	while (is_blank(*token))
		token++;
	if (!*token)
		return NULL;
	if (*token == '"')
	{
		/* (a quote inside a text is \x22) */
		*quoted = true;
		end = strchr(++token, '"');
		if (!end)
			return NULL;
	}
	else
		for (end = token; *end && !is_blank(*end);)
			end++;
	*at = *end ? end + 1 : end;
	*end = 0;
	return token;
}

/* ---- names ---- */

static int by_address(const void *first, const void *second)
{
	const uint32_t a = ((const piece *)first)->address, b = ((const piece *)second)->address;

	return a < b ? -1 : a > b;
}

static int by_name(const void *first, const void *second)
{
	return strcmp((*(piece *const *)first)->name, (*(piece *const *)second)->name);
}

static piece *piece_named(const char *name)
{
	size_t low = 0, high = g_count;

	while (low < high)
	{
		const size_t middle = low + (high - low) / 2u;
		const int order = strcmp(g_by_name[middle]->name, name);

		if (order == 0)
			return g_by_name[middle];
		if (order < 0)
			low = middle + 1u;
		else
			high = middle;
	}
	return NULL;
}

/* The piece an address is in, read or not; NULL for none. The last one found is looked at first: what reads the
   data reads it in order */
static const piece *piece_at(uint32_t address)
{
	static size_t last;
	size_t low = 0, high = g_count;

	if (last < g_count && address - g_pieces[last].address < g_pieces[last].length)
		return &g_pieces[last];
	while (low < high)
	{
		const size_t middle = low + (high - low) / 2u;

		if (g_pieces[middle].address <= address)
			low = middle + 1u;
		else
			high = middle;
	}
	if (low == 0 || address - g_pieces[low - 1u].address >= g_pieces[low - 1u].length)
		return NULL;
	last = low - 1u;
	return &g_pieces[last];
}

/* A place in the code by its name's end, _XXXXXX: no piece is there */
static bool code_address(const char *name, uint32_t *address)
{
	const char *digits = strrchr(name, '_');
	uint32_t value = 0;

	if (!digits || strlen(++digits) != 6u)
		return false;
	for (; *digits; digits++)
	{
		const int digit = hex_digit(*digits);

		if (digit < 0)
			return false;
		value = value << 4 | (uint32_t)digit;
	}
	if (piece_at(value))
		return false;
	*address = value;
	return true;
}

/* NAME or NAME+0xN as an address */
static bool address_of(const char *text, uint32_t *address)
{
	const char *plus = strchr(text, '+');
	const size_t length = plus ? (size_t)(plus - text) : strlen(text);
	char name[NAME_SIZE], *end = NULL;
	const piece *found;
	uint32_t offset = 0;

	if (length >= sizeof(name))
		return false;
	memcpy(name, text, length);
	name[length] = 0;
	if (plus)
	{
		offset = (uint32_t)strtoul(plus + 1, &end, 16);
		if (end == plus + 1 || *end)
			return false;
	}
	found = piece_named(name);
	if (found)
		*address = found->address;
	else if (!code_address(name, address))
		return false;
	*address += offset;
	return true;
}

/* ---- a section's items ---- */

static bool put(writer *into, uint32_t value, unsigned bytes)
{
	if (into->size + bytes > into->capacity)
	{
		const size_t capacity = (into->capacity + bytes) * 2u + 256u;
		uint8_t *data = realloc(into->data, capacity);

		if (!data)
			return no_memory();
		into->data = data;
		into->capacity = capacity;
	}
	while (bytes-- > 0)
		into->data[into->size++] = (uint8_t)(value >> (8u * bytes));
	return true;
}

static const item_type *type_named(const char *name)
{
	for (size_t index = 0; index < TYPE_COUNT; index++)
		if (strcmp(types[index].name, name) == 0)
			return &types[index];
	return NULL;
}

/* A number, 0x hex or decimal, and *COUNT for a run of it (data_text's VALUE) */
static bool parse_value(const char *token, bool *hex, int64_t *value, uint32_t *count)
{
	char *end;

	*hex = token[0] == '0' && (token[1] == 'x' || token[1] == 'X');
	*count = 1;
	if (*hex ? hex_digit(token[2]) < 0
			: !((token[0] >= '0' && token[0] <= '9') || (token[0] == '-' && token[1] >= '0' && token[1] <= '9')))
		return false;
	*value = strtoll(token, &end, *hex ? 16 : 10);
	if (*end == '*')
	{
		const char *digits = end + 1;

		if (*digits < '0' || *digits > '9')
			return false;
		*count = (uint32_t)strtoul(digits, &end, 10);
	}
	return *end == 0;
}

/* An rgb value's colour word (data_text's colour_word): each 8-bit part to the nearest of 5 bits, red lowest */
static uint32_t colour_word(uint32_t rgb)
{
	uint32_t word = 0;

	for (unsigned part = 0; part < 3u; part++)
	{
		const uint32_t eight = rgb >> (8u * (2u - part)) & 0xFFu;

		word |= (eight * 31u + 127u) / 255u << (5u * part);
	}
	return word;
}

static bool put_value(writer *into, const item_type *type, bool hex, int64_t value, uint32_t count)
{
	const int64_t size = type == TYPE_RGB ? (int64_t)1 << 24 : (int64_t)1 << (8u * type->bytes);
	const int64_t low = type->is_signed ? -(size / 2) : 0, high = type->is_signed ? size / 2 : size;

	if (hex == type->is_signed || value < low || value >= high)
	{
		snprintf(g_problem, sizeof(g_problem), "a value that is not %s's", type->name);
		return false;
	}
	for (; count > 0; count--)
		if (!put(into, type == TYPE_RGB ? colour_word((uint32_t)value) : (uint32_t)value, type->bytes))
			return false;
	return true;
}

/* A text's characters, a byte each: \xNN any byte, a space the game's own (40), any other its ASCII
   (tools/data_assets.py's CHARACTERS) */
static bool put_text(writer *into, const char *text)
{
	for (; *text; text++)
	{
		uint32_t byte = (uint8_t)*text;

		if (*text == '\\')
		{
			const int high = text[1] == 'x' ? hex_digit(text[2]) : -1, low = high < 0 ? -1 : hex_digit(text[3]);

			if (low < 0)
			{
				snprintf(g_problem, sizeof(g_problem), "a \\ in a text that is no \\xNN");
				return false;
			}
			byte = (uint32_t)(high << 4 | low);
			text += 3;
		}
		else if (*text == ' ')
			byte = 0x40u;
		else if (byte <= 0x20u || byte >= 0x7Fu || *text == '@')
		{
			snprintf(g_problem, sizeof(g_problem), "a character the texts do not have (\\xNN gives any byte)");
			return false;
		}
		if (!put(into, byte, 1))
			return false;
	}
	return true;
}

/* What a row of a section says to the packers: how many values it has, and of what type */
static void note_row(section *into, const item_type *type, size_t values)
{
	const unsigned entry = type ? type->bytes : 0u;

	if (into->rows++ == 0)
	{
		into->across = values;
		into->entry = entry;
	}
	else if (into->across != values || into->entry != entry)
		into->uneven = true;
}

/* One of a section's lines: its items' bytes. False and the problem when it is not one (data_text's read_lines) */
static bool read_line(section *into, char *line)
{
	const item_type *type = NULL;
	char *comment = strchr(line, '#');    /* (a # in a text is \x23) */
	char *at = line, *token;
	bool quoted, first = true, row = false;
	size_t values = 0;

	if (comment)
		*comment = 0;
	while ((token = next_token(&at, &quoted)) != NULL)
	{
		const bool starts = first;
		const item_type *named = quoted ? NULL : type_named(token);
		bool hex;
		int64_t value;
		uint32_t count;

		first = false;
		if (quoted)
		{
			snprintf(g_problem, sizeof(g_problem), "a text with no 'text' before it");
			return false;
		}
		if (named)
			type = named;
		else if (strcmp(token, "text") == 0)
		{
			token = next_token(&at, &quoted);
			if (!token || !quoted)
			{
				snprintf(g_problem, sizeof(g_problem), "text with no \"...\" after it");
				return false;
			}
			if (!put_text(&into->bytes, token))
				return false;
		}
		else if (strcmp(token, "ref") == 0)
		{
			uint32_t address;

			token = next_token(&at, &quoted);
			if (!token || quoted || !address_of(token, &address))
			{
				snprintf(g_problem, sizeof(g_problem), "no piece, nor a place in the code, named %.100s",
					token && !quoted ? token : "");
				return false;
			}
			if (!put(&into->bytes, address, 4))
				return false;
		}
		else if (parse_value(token, &hex, &value, &count))
		{
			values++;
			if (!type)
			{
				snprintf(g_problem, sizeof(g_problem), "%.100s with no type before it", token);
				return false;
			}
			if (!put_value(&into->bytes, type, hex, value, count))
				return false;
		}
		else if (starts)
		{
			/* the line's label */
			row = strcmp(token, "row") == 0;
			if (strcmp(token, "overrun") == 0)
				into->overrun = true;
		}
		else
		{
			snprintf(g_problem, sizeof(g_problem), "%.100s, a word the format does not have", token);
			return false;
		}
	}
	if (quoted)
	{
		snprintf(g_problem, sizeof(g_problem), "a text with no end");
		return false;
	}
	if (row)
		note_row(into, type, values);
	return true;
}

/* ---- the packers (tools/data_shapes.py) ---- */

/* Where an area's map stores its entry at 'row' along the scroll and 'place' across it (map_index) */
static size_t map_index(size_t row, size_t place, size_t across)
{
	return (row / 8u * (across / 8u) + place / 8u) * 64u + place % 8u * 8u + row % 8u;
}

/* The stored bytes of an area's map from its rows' (map_bytes); one with no rows is written as its bytes */
static bool pack_map(section *map)
{
	const size_t size = map->entry, across = map->across;
	uint8_t *out;

	if (!map->rows)
		return true;
	if (map->uneven || (size != 1u && size != 2u) || !across || across % 8u || map->rows % 8u
		|| map->bytes.size != map->rows * across * size)
	{
		snprintf(g_problem, sizeof(g_problem), "%u rows of %u entries, which are no chunks of 8 by 8",
			(unsigned)map->rows, (unsigned)across);
		return false;
	}
	out = malloc(map->bytes.size);
	if (!out)
		return no_memory();
	for (size_t number = 0; number < map->rows * across; number++)
		memcpy(out + map_index(number / across, number % across, across) * size, map->bytes.data + number * size, size);
	free(map->bytes.data);
	map->bytes.data = out;
	map->bytes.capacity = map->bytes.size;
	return true;
}

enum
{
	RUN_EQUAL,          /* equal cells */
	RUN_COUNTING,       /* cells counting up under its high byte */
	RUN_UNDER,          /* cells under its high byte */
	RUN_LOWS,           /* cells whose low bytes count up, whatever their high bytes */
	RUN_KINDS
};

static uint32_t cell_at(const uint8_t *cells, size_t at)
{
	return (uint32_t)cells[2u * at] << 8 | cells[2u * at + 1u];
}

/* Whether the cell 'step' after 'word' goes on with its run; a count does not go from FF to 00 */
static bool run_goes_on(int kind, uint32_t word, uint32_t other, size_t step)
{
	switch (kind)
	{
	case RUN_EQUAL: return other == word;
	case RUN_COUNTING: return other >> 8 == word >> 8 && (other & 0xFFu) == (word & 0xFFu) + step;
	case RUN_UNDER: return other >> 8 == word >> 8;
	default: return (other & 0xFFu) == (word & 0xFFu) + step;
	}
}

/* How long each run that starts at a cell is (tile_map_runs) */
static void tile_map_runs(const uint8_t *cells, size_t total, size_t at, size_t runs[RUN_KINDS])
{
	const uint32_t word = cell_at(cells, at);

	for (int kind = 0; kind < RUN_KINDS; kind++)
	{
		size_t step = 1;

		while (at + step < total && run_goes_on(kind, word, cell_at(cells, at + step), step))
			step++;
		runs[kind] = step;
	}
}

static size_t at_most_255(size_t count)
{
	return count < 255u ? count : 255u;
}

/* A tile map's cells as the game's packer packs them (pack_tile_map), after its head */
static bool pack_cells(writer *out, const uint8_t *cells, size_t total, bool overrun)
{
	size_t at = 0;

	while (at < total)
	{
		const uint32_t word = cell_at(cells, at), high = word >> 8, low = word & 0xFFu;
		size_t runs[RUN_KINDS], next[RUN_KINDS], count;
		bool ok;

		tile_map_runs(cells, total, at, runs);
		if (runs[RUN_EQUAL] >= 2u)
		{
			count = at_most_255(runs[RUN_EQUAL]);
			ok = put(out, 1, 1) && put(out, (uint32_t)count, 1) && put(out, word, 2);
		}
		else if (runs[RUN_COUNTING] >= 2u)
		{
			count = at_most_255(runs[RUN_COUNTING]);
			ok = put(out, 4, 1) && put(out, high, 1) && put(out, 5, 1) && put(out, low, 1)
				&& put(out, (uint32_t)count, 1);
		}
		else if (runs[RUN_UNDER] >= 2u)
		{
			for (count = 1; at + count < total && cell_at(cells, at + count) >> 8 == high; count++)
			{
				tile_map_runs(cells, total, at + count, next);
				if (next[RUN_EQUAL] >= 3u || next[RUN_LOWS] >= 3u)
					break;
			}
			if (count > 255u)
			{
				snprintf(g_problem, sizeof(g_problem), "%u cells under one high byte, more than a command holds",
					(unsigned)count);
				return false;
			}
			ok = put(out, 4, 1) && put(out, high, 1) && put(out, 2, 1) && put(out, (uint32_t)count, 1);
			for (size_t step = 0; ok && step < count; step++)
				ok = put(out, cell_at(cells, at + step) & 0xFFu, 1);
		}
		else
		{
			for (count = 1; at + count < total; count++)
			{
				tile_map_runs(cells, total, at + count, next);
				if (next[RUN_EQUAL] != 1u || next[RUN_COUNTING] != 1u || next[RUN_UNDER] != 1u)
					break;
			}
			ok = put(out, 3, 1) && put(out, (uint32_t)(count + (overrun && at + count == total ? 1u : 0u)) & 0xFFu, 1);
			for (size_t step = 0; ok && step < count; step++)
				ok = put(out, cell_at(cells, at + step), 2);
		}
		if (!ok)
			return false;
		at += count;
	}
	return true;
}

/* A tile map's bytes from its head and cells (tile_map_bytes); one with no rows is written as its bytes */
static bool pack_tile_map(section *map)
{
	const uint8_t *data = map->bytes.data;
	writer out = { NULL, 0, 0 };
	size_t total;
	bool ok;

	if (!map->rows)
		return true;
	total = map->bytes.size < TILE_MAP_HEAD ? 0 : (size_t)(data[4] ? data[4] : 256) * (size_t)(data[5] ? data[5] : 256);
	if (!total || map->bytes.size != TILE_MAP_HEAD + 2u * total)
	{
		snprintf(g_problem, sizeof(g_problem), "%u bytes, want the head and %u cells", (unsigned)map->bytes.size,
			(unsigned)total);
		return false;
	}
	ok = true;
	for (size_t at = 0; ok && at < TILE_MAP_HEAD; at++)
		ok = put(&out, data[at], 1);
	if (!ok || !pack_cells(&out, data + TILE_MAP_HEAD, total, map->overrun))
	{
		free(out.data);
		return false;
	}
	free(map->bytes.data);
	map->bytes = out;
	return true;
}

/* ---- the files ---- */

static char *copy_text(const char *text)
{
	char *copy = malloc(strlen(text) + 1u);

	if (copy)
		strcpy(copy, text);
	return copy;
}

/* layout.txt into the pieces, sorted by address and by name; none twice, none over another */
static bool read_layout(const char *text)
{
	char line[LINE_SIZE];
	const char *at = text;
	size_t capacity = 0;
	bool fits;

	while (next_line(&at, line, sizeof(line), &fits))
	{
		char name[NAME_SIZE], place[16], length[16], family[NAME_SIZE], rest[2];
		char *place_end, *length_end;
		piece *added;

		if (!line[0] || line[0] == '#')
			continue;
		if (!fits || sscanf(line, "%127s %15s %15s %127s %1s", name, place, length, family, rest) != 4)
		{
			snprintf(g_problem, sizeof(g_problem), "layout.txt: '%.100s' is not NAME PLACE LENGTH FAMILY", line);
			return false;
		}
		if (g_count == capacity)
		{
			piece *more = realloc(g_pieces, (capacity = capacity * 2u + 1024u) * sizeof(*more));

			if (!more)
				return no_memory();
			g_pieces = more;
		}
		added = &g_pieces[g_count];
		memset(added, 0, sizeof(*added));
		added->address = (uint32_t)strtoul(place, &place_end, 16);
		added->length = (size_t)strtoul(length, &length_end, 10);
		if (*place_end || *length_end)
		{
			snprintf(g_problem, sizeof(g_problem), "layout.txt: the place or the length of %.100s", name);
			return false;
		}
		added->name = copy_text(name);
		added->family = copy_text(family);
		if (!added->name || !added->family)
			return no_memory();
		g_count++;
	}
	if (!g_count)
	{
		snprintf(g_problem, sizeof(g_problem), "layout.txt: no pieces");
		return false;
	}
	qsort(g_pieces, g_count, sizeof(*g_pieces), by_address);
	g_by_name = malloc(g_count * sizeof(*g_by_name));
	if (!g_by_name)
		return no_memory();
	for (size_t index = 0; index < g_count; index++)
		g_by_name[index] = &g_pieces[index];
	qsort(g_by_name, g_count, sizeof(*g_by_name), by_name);
	for (size_t index = 1; index < g_count; index++)
	{
		const piece *before = &g_pieces[index - 1u];

		if (strcmp(g_by_name[index - 1u]->name, g_by_name[index]->name) == 0)
		{
			snprintf(g_problem, sizeof(g_problem), "layout.txt: %.100s twice", g_by_name[index]->name);
			return false;
		}
		if (g_pieces[index].address - before->address < before->length)
		{
			snprintf(g_problem, sizeof(g_problem), "layout.txt: %.100s and %.100s share bytes", before->name,
				g_pieces[index].name);
			return false;
		}
	}
	return true;
}

/* [NAME]  # KIND: the section starts */
static bool start_section(section *into, const char *line, const char *family)
{
	const char *close = strchr(line, ']');
	const char *kind = close ? strchr(close, '#') : NULL;
	const size_t length = close ? (size_t)(close - line - 1) : 0;
	char name[NAME_SIZE];
	size_t end;

	if (!close || length >= sizeof(name))
	{
		snprintf(g_problem, sizeof(g_problem), "%s.txt: the section %.100s", family, line);
		return false;
	}
	memcpy(name, line + 1, length);
	name[length] = 0;
	memset(into, 0, sizeof(*into));
	into->piece = piece_named(name);
	if (!into->piece || strcmp(into->piece->family, family) != 0 || into->piece->data)
	{
		snprintf(g_problem, sizeof(g_problem), into->piece && into->piece->data ? "%s.txt: [%s] twice"
			: "%s.txt: [%s], which layout.txt does not have there", family, name);
		return false;
	}
	for (kind = kind ? kind + 1 : ""; is_blank(*kind);)
		kind++;
	snprintf(into->kind, sizeof(into->kind), "%.63s", kind);
	for (end = strlen(into->kind); end > 0 && is_blank(into->kind[end - 1u]);)
		into->kind[--end] = 0;
	return true;
}

/* The section's bytes, packed if its kind's are, are its piece's */
static bool end_section(section *from)
{
	bool ok = true;

	if (strcmp(from->kind, "tile map") == 0)
		ok = pack_tile_map(from);
	else if (strcmp(from->kind, "map") == 0 || strcmp(from->kind, "map chunks") == 0)
		ok = pack_map(from);
	if (!ok)
		return false;
	if (from->bytes.size != from->piece->length || !from->bytes.size)
	{
		snprintf(g_problem, sizeof(g_problem), "%u bytes, the layout says %u", (unsigned)from->bytes.size,
			(unsigned)from->piece->length);
		return false;
	}
	from->piece->data = from->bytes.data;
	memset(&from->bytes, 0, sizeof(from->bytes));
	return true;
}

/* The problem found, with where it is before it */
static void say_where(const char *family, const section *where, size_t line)
{
	char problem[PROBLEM_SIZE];

	snprintf(problem, sizeof(problem), "%s", g_problem);
	if (line)
		snprintf(g_problem, sizeof(g_problem), "%s.txt [%.100s], line %u: %.300s", family, where->piece->name,
			(unsigned)line, problem);
	else
		snprintf(g_problem, sizeof(g_problem), "%s.txt [%.100s]: %.300s", family, where->piece->name, problem);
}

/* A FAMILY.txt: each section's bytes into its piece */
static bool read_family(const char *family, const char *text)
{
	static char line[LINE_SIZE];
	const char *at = text;
	section current;
	size_t number = 0;
	bool fits, more;

	memset(&current, 0, sizeof(current));
	do
	{
		more = next_line(&at, line, sizeof(line), &fits);
		if (!more || line[0] == '[')
		{
			if (current.piece && !end_section(&current))
			{
				say_where(family, &current, 0);
				free(current.bytes.data);
				return false;
			}
			if (more && !start_section(&current, line, family))
				return false;
			number = 0;
		}
		else if (current.piece && line[0] == ' ' && line[1] == ' ')
		{
			number++;
			if (!fits)
				snprintf(g_problem, sizeof(g_problem), "a line longer than %d characters", LINE_SIZE - 1);
			if (!fits || !read_line(&current, line))
			{
				say_where(family, &current, number);
				free(current.bytes.data);
				return false;
			}
		}
	} while (more);
	return true;
}

static void forget_pieces(void)
{
	for (size_t index = 0; index < g_count; index++)
	{
		free(g_pieces[index].name);
		free(g_pieces[index].family);
		free(g_pieces[index].data);
	}
	free(g_pieces);
	free(g_by_name);
	g_pieces = NULL;
	g_by_name = NULL;
	g_count = 0;
}

static bool read_pieces(const char *folder)
{
	const char *families[MAX_FAMILIES];
	size_t family_count = 0;
	char *text = read_text(folder, "layout.txt");
	bool ok = text && read_layout(text);

	free(text);
	if (!ok)
		return false;
	for (size_t index = 0; index < g_count; index++)
	{
		const char *family = g_pieces[index].family;
		char file[NAME_SIZE + 8];
		size_t seen = 0;

		while (seen < family_count && strcmp(families[seen], family) != 0)
			seen++;
		if (seen < family_count)
			continue;
		if (family_count == MAX_FAMILIES)
		{
			snprintf(g_problem, sizeof(g_problem), "layout.txt: more than %d families", MAX_FAMILIES);
			return false;
		}
		families[family_count++] = family;
		snprintf(file, sizeof(file), "%s.txt", family);
		text = read_text(folder, file);
		ok = text && read_family(family, text);
		free(text);
		if (!ok)
			return false;
	}
	for (size_t index = 0; index < g_count; index++)
		if (!g_pieces[index].data)
		{
			snprintf(g_problem, sizeof(g_problem), "%s.txt: no section for %.100s", g_pieces[index].family,
				g_pieces[index].name);
			return false;
		}
	return true;
}

/* ---- what the game asks of them ---- */

const char *assets_load(const char *folder)
{
	forget_pieces();
	if (read_pieces(folder))
		return NULL;
	forget_pieces();
	return g_problem;
}

const uint8_t *assets_piece(size_t index, uint32_t *address, size_t *length)
{
	if (index >= g_count)
		return NULL;
	*address = g_pieces[index].address;
	*length = g_pieces[index].length;
	return g_pieces[index].data;
}

size_t assets_folder_pieces(void)
{
	return g_count;
}

void assets_forget(void)
{
	forget_pieces();
}

size_t assets_compare(const uint8_t *image, size_t size, uint32_t *first, const char **name, size_t *given)
{
	size_t differ = 0;

	*given = 0;
	for (size_t index = 0; index < g_count; index++)
		for (size_t at = 0; at < g_pieces[index].length; at++)
		{
			const size_t address = g_pieces[index].address + at;

			(*given)++;
			if (address < size && image[address] == g_pieces[index].data[at])
				continue;
			if (differ++ == 0)
			{
				*first = (uint32_t)address;
				*name = g_pieces[index].name;
			}
		}
	return differ;
}
