/**
 *    Name:        assets_sound.c
 *    Description: the K053260's samples and the sound program's data loaded from the game's assets
 *                 (assets/sounds, assets/sound_data), by place
 *    Version:     0.2.0
 *    Created:     08-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The samples are tools/core/konami/k053260.py's format, as tools/sound_assets.py writes it, read as its read()
 *    does: sounds/samples.txt, a line a sample (NAME PLACE LENGTH KIND RATE: its NAME.wav, KIND pcm, kadpcm or raw),
 *    a sample whose bytes other files hold (NAME PLACE LENGTH KIND RATE in OWNER...: no file), and the bytes no
 *    sample plays (bytes PLACE HEX); every byte of the region is given, and two files agree where they meet.
 *
 *    The sound program's data is tools/core/data_text.py's format as tools/core/sound_data_text.py sets it for the
 *    Z80 (little endian, 2-byte refs, 4-digit places), as tools/sound_data_assets.py writes it, read as
 *    data_text.Format.read does (assets.c reads the same format for the 68000):
 *      layout.txt      a line a piece, NAME PLACE LENGTH FAMILY
 *      FAMILY.txt      its pieces as sections, [NAME]  # KIND, then their lines indented: an optional label, then
 *                      items, a type (u8, s8, u16, s16, u32) and its values (VALUE or VALUE*COUNT), or ref
 *                      NAME[+0xN] (a piece of the layout); what follows # is a comment
 *    The family music has no FAMILY.txt: its pieces come from the songs' MIDI files in music/ (music.c).
 */
#include "game/assets.h"
#include "game/data.h"
#include "music.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROBLEM_SIZE    512

static char g_problem[PROBLEM_SIZE];

static bool no_memory(void)
{
	snprintf(g_problem, sizeof(g_problem), "no memory for the sound's assets");
	return false;
}

/* A file read whole into a NUL-ended buffer ('size', if not NULL, its length without the NUL): NULL and the
   problem ("%.400s cannot be read" or "%.400s cannot be read whole", the path) when it cannot be read */
static uint8_t *read_whole(const char *path, size_t *size)
{
	uint8_t *data = NULL;
	FILE *file = fopen(path, "rb");
	long length;

	if (!file)
	{
		snprintf(g_problem, sizeof(g_problem), "%.400s cannot be read", path);
		return NULL;
	}
	if (fseek(file, 0, SEEK_END) == 0 && (length = ftell(file)) >= 0 && fseek(file, 0, SEEK_SET) == 0)
	{
		data = malloc((size_t)length + 1u);
		if (data && fread(data, 1, (size_t)length, file) != (size_t)length)
		{
			free(data);
			data = NULL;
		}
		if (data)
		{
			data[length] = 0;
			if (size)
				*size = (size_t)length;
		}
	}
	fclose(file);
	if (!data)
		snprintf(g_problem, sizeof(g_problem), "%.400s cannot be read whole", path);
	return data;
}

/* ---- the samples ---- */

/* The K053260's ADPCM steps, a nibble each, as the chip gives them: the level moves by the step a nibble gives,
   a byte that wraps */
static const int samples_steps[16] =
{
	0, 1, 2, 4, 8, 16, 32, 64, -128, -64, -32, -16, -8, -4, -2, -1
};

/* The text's next line, 'at' walking it: the '\n' ends it, a '\r' before it is dropped, NULL at the text's end */
static char *samples_line(char **at)
{
	char *line = *at, *end;

	if (!*line)
		return NULL;
	for (end = line; *end && *end != '\n'; end++)
		;
	if (*end)
	{
		*end = '\0';
		*at = end + 1;
	}
	else
		*at = end;
	if (end > line && end[-1] == '\r')
		end[-1] = '\0';
	return line;
}

/* The line's next token ('at' walking it, spaces and tabs separating them): NULL when the line has no more */
static char *samples_token(char **at)
{
	char *token;

	while (**at == ' ' || **at == '\t')
		(*at)++;
	if (!**at)
		return NULL;
	token = *at;
	while (**at && **at != ' ' && **at != '\t')
		(*at)++;
	if (**at)
	{
		**at = '\0';
		(*at)++;
	}
	return token;
}

/* 'text' as a hex number, as Python's int(text, 16) reads one: false when it is not one, or past 32 bits */
static bool samples_hex(const char *text, uint32_t *value)
{
	uint32_t result = 0;
	size_t digits = 0;

	if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
		text += 2;
	for (; *text; text++)
	{
		unsigned digit;

		if (*text >= '0' && *text <= '9')
			digit = (unsigned)(*text - '0');
		else if (*text >= 'a' && *text <= 'f')
			digit = (unsigned)(*text - 'a') + 10u;
		else if (*text >= 'A' && *text <= 'F')
			digit = (unsigned)(*text - 'A') + 10u;
		else
			return false;
		if (result > (UINT32_MAX - digit) / 16u)
			return false;
		result = result * 16u + digit;
		digits++;
	}
	*value = result;
	return digits != 0;
}

/* 'text' as a decimal number, as Python's int(text) reads one: false when it is not one, or past 32 bits */
static bool samples_decimal(const char *text, uint32_t *value)
{
	uint32_t result = 0;
	size_t digits = 0;

	for (; *text; text++)
	{
		if (*text < '0' || *text > '9' || result > (UINT32_MAX - (uint32_t)(*text - '0')) / 10u)
			return false;
		result = result * 10u + (uint32_t)(*text - '0');
		digits++;
	}
	*value = result;
	return digits != 0;
}

/* 'folder'/sounds/NAME.wav's samples as 8-bit unsigned (a 16-bit one's high byte xor 0x80), as asset_formats'
   read_wav_unsigned does: NULL and g_problem when it is missing or is no mono 8 or 16-bit PCM WAV */
static uint8_t *samples_read_wav(const char *folder, const char *name, size_t *count)
{
	char path[1024];
	uint8_t *file, *samples = NULL;
	size_t size = 0, at = 12, data_size = 0;
	const uint8_t *data = NULL;
	int bits = 0, channels = 0;
	bool ok = true;

	snprintf(path, sizeof(path), "%s/sounds/%.100s.wav", folder, name);
	if (!(file = read_whole(path, &size)))
	{
		snprintf(g_problem, sizeof(g_problem), "%.100s.wav: missing (samples.txt lists it)", name);
		return NULL;
	}
	if (size < 12 || memcmp(file, "RIFF", 4) || memcmp(file + 8, "WAVE", 4))
		ok = false;
	while (ok && at + 8 <= size)
	{
		const size_t chunk = (size_t)file[at + 4] | (size_t)file[at + 5] << 8 | (size_t)file[at + 6] << 16
			| (size_t)file[at + 7] << 24;
		const uint8_t *body = file + at + 8;
		const size_t length = chunk <= size - at - 8 ? chunk : size - at - 8;

		if (!memcmp(file + at, "fmt ", 4) && length >= 16)
		{
			if ((body[0] | body[1] << 8) != 1)
				ok = false;
			channels = body[2] | body[3] << 8;
			bits = body[14] | body[15] << 8;
		}
		else if (!memcmp(file + at, "data", 4))
		{
			data = body;
			data_size = length;
		}
		at += 8 + chunk + (chunk & 1);
	}
	if (ok && (!data || (bits != 8 && bits != 16) || channels != 1))
		ok = false;
	if (ok)
	{
		*count = bits == 8 ? data_size : data_size / 2;
		if (!(samples = malloc(*count ? *count : 1u)))
		{
			no_memory();
			ok = false;
		}
		else if (bits == 8)
			memcpy(samples, data, *count);
		else
			for (size_t index = 0; index < *count; index++)
				samples[index] = (uint8_t)(data[2 * index + 1] ^ 0x80);
	}
	free(file);
	if (!ok)
	{
		free(samples);
		snprintf(g_problem, sizeof(g_problem), "%.100s.wav: not a mono 8 or 16-bit PCM WAV", name);
		return NULL;
	}
	return samples;
}

/* The line's bytes (label, of the labels of the lines before it) into the region: the first place a line before
   it gave with another value fails with "%s and %s differ at %06X"; the bytes go in, 'given' is set and the byte's
   line (its index in 'labels') recorded. False when they do not fit or differ */
static bool samples_give(uint8_t *samples, uint8_t *given, uint16_t *line_of, uint32_t first, const uint8_t *data,
	size_t size, uint16_t line, const char *label, char *const *labels)
{
	const size_t stop = (size_t)first + size;

	if (stop > GAME_SAMPLES_SIZE)
	{
		snprintf(g_problem, sizeof(g_problem), "%s: %06X-%06X runs past the region's end", label, (unsigned)first,
			(unsigned)(stop - 1));
		return false;
	}
	for (size_t at = first; at < stop; at++)
	{
		if (given[at] && samples[at] != data[at - first])
		{
			snprintf(g_problem, sizeof(g_problem), "%s and %s differ at %06X", label, labels[line_of[at]],
				(unsigned)at);
			return false;
		}
	}
	memcpy(samples + first, data, size);
	memset(given + first, 1, size);
	for (size_t at = first; at < stop; at++)
		line_of[at] = line;
	return true;
}

/* The K053260's samples: 'folder'/sounds (samples.txt and its WAVs, tools/sound_assets.py) into 'samples'
   (GAME_SAMPLES_SIZE bytes, cleared first), 'out_given' (the same size, or NULL) 1 for each byte given: NULL when
   they are all there, g_problem otherwise */
const char *assets_samples_load(const char *folder, uint8_t *samples, uint8_t *out_given)
{
	char path[1024], *text = NULL, *cursor, *line;
	uint8_t *given = NULL;
	uint16_t *line_of = NULL;
	char **labels = NULL;
	size_t labels_count = 0, labels_capacity = 0, number = 0;
	int step_of[256];
	bool ok = true;

	memset(samples, 0, GAME_SAMPLES_SIZE);
	for (int index = 0; index < 256; index++)
		step_of[index] = -1;
	for (int nibble = 0; nibble < 16; nibble++)
		step_of[samples_steps[nibble] & 0xFF] = nibble;
	given = calloc(GAME_SAMPLES_SIZE, 1);
	line_of = calloc(GAME_SAMPLES_SIZE, sizeof(uint16_t));
	snprintf(path, sizeof(path), "%s/sounds/samples.txt", folder);
	if (!given || !line_of)
	{
		no_memory();
		ok = false;
	}
	else if (!(text = (char *)read_whole(path, NULL)))
	{
		snprintf(g_problem, sizeof(g_problem), "%.400s: missing", path);
		ok = false;
	}
	cursor = text;
	while (ok && (line = samples_line(&cursor)) != NULL)
	{
		char *token[6] = { NULL }, *at, *label = NULL;
		size_t tokens = 0, count = 0, size = 0;
		uint32_t place = 0, length = 0, rate = 0;
		uint8_t *wav = NULL, *data = NULL;
		bool bytes = false;

		number++;
		at = line;
		while (tokens < 6 && (token[tokens] = samples_token(&at)) != NULL)
			tokens++;
		if (tokens == 0 || token[0][0] == '#')
			continue;
		if (!strcmp(token[0], "bytes"))
		{
			/* bytes PLACE HEX: bytes no sample plays, PLACE hex, HEX an even number of hex digits */
			size_t digits;

			bytes = true;
			if (tokens != 3)
			{
				snprintf(g_problem, sizeof(g_problem), "samples.txt, line %zu (%s): %s", number, token[0],
					tokens < 3 ? "a token is missing" : "an extra token");
				ok = false;
				goto next_line;
			}
			if (!samples_hex(token[1], &place))
			{
				snprintf(g_problem, sizeof(g_problem), "samples.txt, line %zu (%s): the place is not a hex number",
					number, token[0]);
				ok = false;
				goto next_line;
			}
			digits = strlen(token[2]);
			if (digits % 2)
			{
				snprintf(g_problem, sizeof(g_problem),
					"samples.txt, line %zu (%s): the hex has an odd number of digits", number, token[0]);
				ok = false;
				goto next_line;
			}
			if (!(data = malloc(digits / 2 + 1)))
			{
				no_memory();
				ok = false;
				goto next_line;
			}
			for (size_t index = 0; index < digits / 2; index++)
			{
				const char pair[3] = { token[2][2 * index], token[2][2 * index + 1], '\0' };
				uint32_t value;

				if (!samples_hex(pair, &value))
				{
					snprintf(g_problem, sizeof(g_problem),
						"samples.txt, line %zu (%s): the hex is not a hex number", number, token[0]);
					ok = false;
					goto next_line;
				}
				data[index] = (uint8_t)value;
			}
			size = digits / 2;
		}
		else
		{
			/* NAME PLACE LENGTH KIND RATE: a line whose 6th token is "in" holds bytes its owners' files give,
			   so it is skipped */
			if (tokens >= 6 && !strcmp(token[5], "in"))
				continue;
			if (tokens != 5)
			{
				snprintf(g_problem, sizeof(g_problem), "samples.txt, line %zu (%s): %s", number, token[0],
					tokens < 5 ? "a token is missing" : "an extra token");
				ok = false;
				goto next_line;
			}
			if (!samples_hex(token[1], &place))
			{
				snprintf(g_problem, sizeof(g_problem), "samples.txt, line %zu (%s): the place is not a hex number",
					number, token[0]);
				ok = false;
				goto next_line;
			}
			if (!samples_decimal(token[2], &length))
			{
				snprintf(g_problem, sizeof(g_problem),
					"samples.txt, line %zu (%s): the length is not a decimal number", number, token[0]);
				ok = false;
				goto next_line;
			}
			if (!samples_decimal(token[4], &rate))
			{
				snprintf(g_problem, sizeof(g_problem),
					"samples.txt, line %zu (%s): the rate is not a decimal number", number, token[0]);
				ok = false;
				goto next_line;
			}
			if (strcmp(token[3], "pcm") && strcmp(token[3], "kadpcm") && strcmp(token[3], "raw"))
			{
				snprintf(g_problem, sizeof(g_problem),
					"samples.txt, line %zu (%s): the kind is none of pcm, kadpcm and raw", number, token[0]);
				ok = false;
				goto next_line;
			}
			if (!(wav = samples_read_wav(folder, token[0], &count)))
			{
				ok = false;
				goto next_line;
			}
			if (!strcmp(token[3], "kadpcm"))
			{
				/* the steps between the levels, two a byte, the low nibble first, a last odd nibble dropped */
				int previous = 0, low = -1;

				if (!(data = malloc(count / 2 + 1)))
				{
					no_memory();
					ok = false;
					goto next_line;
				}
				for (size_t index = 0; index < count; index++)
				{
					const int level = wav[index] ^ 0x80, step = (level - previous) & 0xFF;
					const int nibble = step_of[step];

					if (nibble < 0)
					{
						snprintf(g_problem, sizeof(g_problem),
							"samples.txt, line %zu (%.100s): level %zu: a step of %d, which no nibble gives",
							number, token[0], index, step & 0x80 ? step - 256 : step);
						ok = false;
						goto next_line;
					}
					previous = level;
					if (low < 0)
						low = nibble;
					else
					{
						data[size++] = (uint8_t)(low | nibble << 4);
						low = -1;
					}
				}
			}
			else if (!strcmp(token[3], "pcm"))
			{
				if (!(data = malloc(count + 1)))
				{
					no_memory();
					ok = false;
					goto next_line;
				}
				for (size_t index = 0; index < count; index++)
					data[size++] = (uint8_t)(wav[index] ^ 0x80);
			}
			else
			{
				data = wav;
				wav = NULL;
				size = count;
			}
			if (size != length)
			{
				snprintf(g_problem, sizeof(g_problem), "%.100s.wav: %zu bytes, samples.txt says %u", token[0],
					size, (unsigned)length);
				ok = false;
				goto next_line;
			}
		}
		/* the label the messages give the line: "bytes PLACE" or "NAME.wav" */
		{
			const size_t need = bytes ? strlen(token[1]) + 7 : strlen(token[0]) + 5;

			if (!(label = malloc(need)))
			{
				no_memory();
				ok = false;
				goto next_line;
			}
			if (bytes)
				snprintf(label, need, "bytes %s", token[1]);
			else
				snprintf(label, need, "%.100s.wav", token[0]);
		}
		if (labels_count == labels_capacity)
		{
			char **grown;
			const size_t capacity = labels_capacity ? labels_capacity * 2 : 16;

			if (!(grown = realloc(labels, capacity * sizeof(char *))))
			{
				no_memory();
				ok = false;
				goto next_line;
			}
			labels = grown;
			labels_capacity = capacity;
		}
		labels[labels_count++] = label;
		label = NULL;
		if (!samples_give(samples, given, line_of, place, data, size, (uint16_t)(labels_count - 1),
			labels[labels_count - 1], labels))
			ok = false;
	next_line:
		free(label);
		free(wav);
		free(data);
	}
	if (ok)
	{
		size_t at;

		for (at = 0; at < GAME_SAMPLES_SIZE && given[at]; at++)
			;
		if (at < GAME_SAMPLES_SIZE)
		{
			snprintf(g_problem, sizeof(g_problem), "%06X: no line of samples.txt gives this byte", (unsigned)at);
			ok = false;
		}
	}
	/* (every byte of the region is given, checked above) */
	if (out_given)
		memset(out_given, ok ? 1 : 0, GAME_SAMPLES_SIZE);
	free(text);
	free(given);
	free(line_of);
	for (size_t index = 0; index < labels_count; index++)
		free(labels[index]);
	free(labels);
	return ok ? NULL : g_problem;
}

/* ---- the sound program's data ---- */

#define LINE_SIZE       8192
#define NAME_SIZE       128
#define MAX_FAMILIES    64
#define MUSIC_FAMILY    "music"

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

/* A section as its lines are read: its bytes */
typedef struct
{
	piece *piece;
	writer bytes;
} section;

typedef struct
{
	const char *name;
	unsigned bytes;
	bool is_signed;
} item_type;

static const item_type types[] =
{
	{ "u8", 1, false }, { "s8", 1, true }, { "u16", 2, false }, { "s16", 2, true }, { "u32", 4, false }
};
#define TYPE_COUNT  (sizeof(types) / sizeof(types[0]))

static piece *g_pieces;         /* sorted by address */
static piece **g_by_name;       /* the same, sorted by name */
static size_t g_count;

/* ---- files and lines ---- */

/* A file of 'folder'/sound_data as a text: NULL and the problem when it cannot be read */
static char *read_text(const char *folder, const char *name)
{
	char path[1024];

	snprintf(path, sizeof(path), "%s/sound_data/%s", folder, name);
	return (char *)read_whole(path, NULL);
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

/* A line's next token from '*at', cut out of it: a run of anything but blanks. NULL at the end */
static char *next_token(char **at)
{
	char *token = *at;
	char *end;

	while (is_blank(*token))
		token++;
	if (!*token)
		return NULL;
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

/* NAME or NAME+0xN as the address of a piece of the layout, inside the sound program (a ref is 2 bytes): false
   and the problem when it is none */
static bool address_of(const char *text, uint32_t *address)
{
	const char *plus = strchr(text, '+');
	const size_t length = plus ? (size_t)(plus - text) : strlen(text);
	char name[NAME_SIZE];
	const piece *found;
	uint32_t offset = 0;

	if (length >= sizeof(name))
	{
		snprintf(g_problem, sizeof(g_problem), "no piece named %.100s", text);
		return false;
	}
	memcpy(name, text, length);
	name[length] = 0;
	if (plus)
	{
		/* 0xN or N, hex; past 0xFFFF it can be no place of the program */
		const char *digits = plus[1] == '0' && (plus[2] == 'x' || plus[2] == 'X') ? plus + 3 : plus + 1;

		for (const char *at = digits; *at && offset <= 0xFFFFu; at++)
			offset = hex_digit(*at) < 0 ? 0x10000u : offset * 16u + (uint32_t)hex_digit(*at);
		if (!*digits || offset > 0xFFFFu)
		{
			snprintf(g_problem, sizeof(g_problem), "bad offset in %.100s", text);
			return false;
		}
	}
	found = piece_named(name);
	if (!found)
	{
		snprintf(g_problem, sizeof(g_problem), "no piece named %.100s", name);
		return false;
	}
	if (found->address + offset >= GAME_SOUND_SIZE)
	{
		snprintf(g_problem, sizeof(g_problem), "%.100s is past the sound program's end", text);
		return false;
	}
	*address = found->address + offset;
	return true;
}

/* ---- a section's items ---- */

/* 'value' as 'bytes' bytes, the low byte first (the Z80's order) */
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
	{
		into->data[into->size++] = (uint8_t)value;
		value >>= 8;
	}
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
		unsigned long long many;

		if (*digits < '0' || *digits > '9')
			return false;
		many = strtoull(digits, &end, 10);
		/* (more than the program holds: put_value says so) */
		*count = many > GAME_SOUND_SIZE ? GAME_SOUND_SIZE + 1u : (uint32_t)many;
	}
	return *end == 0;
}

static bool put_value(writer *into, const item_type *type, bool hex, int64_t value, uint32_t count)
{
	const int64_t size = (int64_t)1 << (8u * type->bytes);
	const int64_t low = type->is_signed ? -(size / 2) : 0, high = type->is_signed ? size / 2 : size;

	if (count > GAME_SOUND_SIZE)
	{
		snprintf(g_problem, sizeof(g_problem), "a count of more bytes than the sound program holds");
		return false;
	}
	if (hex == type->is_signed || value < low || value >= high)
	{
		snprintf(g_problem, sizeof(g_problem), "a value that is not %s's", type->name);
		return false;
	}
	for (; count > 0; count--)
		if (!put(into, (uint32_t)value, type->bytes))
			return false;
	return true;
}

/* One of a section's lines: its items' bytes. False and the problem when it is not one */
static bool read_line(section *into, char *line)
{
	const item_type *type = NULL;
	char *comment = strchr(line, '#');
	char *at = line, *token;
	bool first = true;

	if (comment)
		*comment = 0;
	while ((token = next_token(&at)) != NULL)
	{
		const bool starts = first;
		const item_type *named = type_named(token);
		bool hex;
		int64_t value;
		uint32_t count;

		first = false;
		if (named)
			type = named;
		else if (strcmp(token, "ref") == 0)
		{
			uint32_t address;

			token = next_token(&at);
			if (!token)
			{
				snprintf(g_problem, sizeof(g_problem), "ref with no name");
				return false;
			}
			if (!address_of(token, &address))
				return false;
			if (!put(&into->bytes, address, 2))
				return false;
		}
		else if (parse_value(token, &hex, &value, &count))
		{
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
			/* the line's label: the Z80's data has none that changes what follows */
		}
		else
		{
			snprintf(g_problem, sizeof(g_problem), "%.100s, a word the format does not have", token);
			return false;
		}
	}
	return true;
}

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
		if (added->address > GAME_SOUND_SIZE || added->length > GAME_SOUND_SIZE - added->address)
		{
			snprintf(g_problem, sizeof(g_problem), "layout.txt: %.100s is past the sound program's end", name);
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
	const size_t length = close ? (size_t)(close - line - 1) : 0;
	char name[NAME_SIZE];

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
	return true;
}

/* The section's bytes are its piece's */
static bool end_section(section *from)
{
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

/* The families other than music read into the pieces, and every non-music piece's bytes into the sound program */
static bool read_pieces(const char *folder, uint8_t *sound, uint8_t *given)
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

		if (strcmp(family, MUSIC_FAMILY) == 0)
			continue;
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
		if (!g_pieces[index].data && strcmp(g_pieces[index].family, MUSIC_FAMILY) != 0)
		{
			snprintf(g_problem, sizeof(g_problem), "%s.txt: no section for %.100s", g_pieces[index].family,
				g_pieces[index].name);
			return false;
		}
	for (size_t index = 0; index < g_count; index++)
	{
		if (strcmp(g_pieces[index].family, MUSIC_FAMILY) == 0)
			continue;
		memcpy(sound + g_pieces[index].address, g_pieces[index].data, g_pieces[index].length);
		if (given)
			memset(given + g_pieces[index].address, 1, g_pieces[index].length);
	}
	return true;
}

/* ---- the music ---- */

/* The layout's pieces of the family music, by name and by place */
typedef struct
{
	piece **by_name;
	piece **by_place;
	size_t count;
} music_names;

static int music_place_of(void *host, const char *text, uint32_t *place)
{
	const music_names *names = host;
	const char *plus = strchr(text, '+');
	const size_t length = plus ? (size_t)(plus - text) : strlen(text);
	char base[NAME_SIZE];
	uint32_t offset = 0;
	piece key, *pointer = &key, **found;

	if (length >= sizeof(base))
		return 0;
	if (plus)
	{
		/* +0xNN */
		const char *digits = plus + 3;

		if (plus[1] != '0' || plus[2] != 'x' || !*digits)
			return 0;
		for (const char *at = digits; *at; at++)
			if (hex_digit(*at) < 0 || (offset = offset * 16u + (uint32_t)hex_digit(*at)) > 0xFFFFu)
				return 0;
	}
	memcpy(base, text, length);
	base[length] = 0;
	key.name = base;
	found = bsearch(&pointer, names->by_name, names->count, sizeof(piece *), by_name);
	if (!found || (*found)->address + offset >= MUSIC_SPACE)
		return 0;
	*place = (*found)->address + offset;
	return 1;
}

static void music_name_of(void *host, uint32_t place, char *text, size_t size)
{
	const music_names *names = host;
	size_t low = 0, high = names->count;

	while (low < high)
	{
		const size_t middle = (low + high) / 2;

		if (names->by_place[middle]->address <= place)
			low = middle + 1;
		else
			high = middle;
	}
	if (low && place < names->by_place[low - 1]->address + names->by_place[low - 1]->length)
	{
		const piece *found = names->by_place[low - 1];

		if (found->address == place)
			snprintf(text, size, "%s", found->name);
		else
			snprintf(text, size, "%s+0x%X", found->name, (unsigned)(place - found->address));
	}
	else
		snprintf(text, size, "%05X", (unsigned)place);
}

/* The music from the songs' MIDI files: every byte of the music pieces, none outside them */
static bool read_music(const char *folder, uint8_t *sound, uint8_t *out_given)
{
	const piece *steps = piece_named("octave_steps");
	music_names names = { NULL, NULL, 0 };
	music_places places;
	uint8_t *image = calloc(MUSIC_SPACE, 1), *given = calloc(MUSIC_SPACE, 1), *inside = calloc(MUSIC_SPACE, 1);
	char path[1024];
	const char *problem;
	bool ok = true;

	if (!image || !given || !inside)
		ok = no_memory();
	else if (!steps || !steps->data || steps->length != 8)
	{
		snprintf(g_problem, sizeof(g_problem), "sound_data: no file gives octave_steps");
		ok = false;
	}
	if (ok)
	{
		names.by_name = malloc((g_count + 1) * sizeof(piece *));
		names.by_place = malloc((g_count + 1) * sizeof(piece *));
		if (!names.by_name || !names.by_place)
			ok = no_memory();
	}
	if (ok)
	{
		for (size_t index = 0; index < g_count; index++)
			if (strcmp(g_pieces[index].family, MUSIC_FAMILY) == 0)
			{
				names.by_place[names.count] = &g_pieces[index];
				names.by_name[names.count++] = &g_pieces[index];
			}
		qsort(names.by_name, names.count, sizeof(piece *), by_name);
		places.place_of = music_place_of;
		places.name_of = music_name_of;
		places.host = &names;
		places.octave_steps = steps->data;
		snprintf(path, sizeof(path), "%s/sound_data/music", folder);
		if ((problem = music_read(path, &places, image, given)) != NULL)
		{
			snprintf(g_problem, sizeof(g_problem), "sound_data/music: %.400s", problem);
			ok = false;
		}
	}
	for (size_t index = 0; index < names.count && ok; index++)
	{
		const piece *each = names.by_place[index];
		uint32_t missing = 0, first = 0;

		for (uint32_t at = each->address; at < each->address + (uint32_t)each->length; at++)
		{
			inside[at] = 1;
			if (!given[at] && missing++ == 0)
				first = at;
		}
		if (missing)
		{
			char name[256];

			music_name_of(&names, first, name, sizeof(name));
			snprintf(g_problem, sizeof(g_problem), "sound data: no MIDI file gives %s (%u bytes of %s)", name,
				(unsigned)missing, each->name);
			ok = false;
		}
		else
		{
			memcpy(sound + each->address, image + each->address, each->length);
			if (out_given)
				memset(out_given + each->address, 1, each->length);
		}
	}
	for (uint32_t at = 0; at < MUSIC_SPACE && ok; at++)
		if (given[at] && !inside[at])
		{
			snprintf(g_problem, sizeof(g_problem),
				"sound data: the MIDI files give bytes outside the music, the first at %04X", (unsigned)at);
			ok = false;
		}
	free(names.by_name);
	free(names.by_place);
	free(image);
	free(given);
	free(inside);
	return ok;
}

/* ---- what the game asks of them ---- */

const char *assets_sound_load(const char *folder, uint8_t *sound, uint8_t *given)
{
	memset(sound, 0, GAME_SOUND_SIZE);
	if (given)
		memset(given, 0, GAME_SOUND_SIZE);
	forget_pieces();
	if (read_pieces(folder, sound, given) && read_music(folder, sound, given))
	{
		forget_pieces();
		return NULL;
	}
	forget_pieces();
	return g_problem;
}
