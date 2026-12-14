/**
 *    Name:        music.c
 *    Description: the songs' Standard MIDI Files back into the sound program's music (the way back of
 *                 tools/sound_music.py)
 *    Version:     0.1.0
 *    Created:     08-12-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    It reads the Standard MIDI Files music.txt lists, a song a file, and gives the sound program's music bytes
 *    back: the song table's entries, each song header's and every track's, byte for byte. It follows
 *    tools/sound_music.py's rebuild, unplay and Channel (a channel keeps the driver's record and its place, and
 *    a command's bytes go where the driver reads them) and tools/core/midi.py's parse, driver_tracks and
 *    Rebuilt (a byte two places give differently is an error).
 */
#include "music.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SONG_TABLE      0x5735u     /* sound_data_walk.SONG_TABLE */
#define SONG_COUNT      25          /* sound_data_walk.SONG_COUNT */
#define FIRST_SONG      0x80        /* the command of the song table's first entry */
#define START_DIVIDER   0x16        /* 0BC8: a song starts with every 22nd pass skipped (F681, F682) */
#define KEY_OFFSET      11          /* a note's key: its index + 11 */
#define DRUM_BASE       34          /* a PCM drum N's key: 35 on */
#define TAG             0x7D        /* the non-commercial manufacturer id of the driver's meta events */
#define SONG_TRACKS     12          /* a song's channels at most (SONG_LAYOUT) */
#define NAME_SIZE       128
#define WHERE_SIZE      256

enum { STEP_NONE, STEP_NOTE, STEP_REST, STEP_HELD, STEP_CUT };
#define NO_TICK         (-1)

/* sound_data_walk.SONG_LAYOUT: a layout byte -> (FM channels, PCM channels) */
static const uint8_t SONG_LAYOUT[4][2] = {{6, 2}, {7, 3}, {8, 3}, {8, 4}};

static char g_problem[512];

static int fail(const char *format, ...)
{
	va_list arguments;

	va_start(arguments, format);
	vsnprintf(g_problem, sizeof(g_problem), format, arguments);
	va_end(arguments);
	return 0;
}

/* the message already in g_problem, with one or two prefixes before it (unplay's and rebuild's wraps) */
static int wrap(const char *first, const char *second)
{
	char inner[512];

	snprintf(inner, sizeof(inner), "%s", g_problem);
	if (second)
		return fail("%s: %s: %s", first, second, inner);
	return fail("%s: %s", first, inner);
}

/* A growable list: on a realloc failure (or a size past size_t) NULL comes back and the old block is left as it
   was (the caller frees it on its own failure path) */
static void *grow(void *list, size_t *capacity, size_t needed, size_t unit)
{
	void *grown;
	size_t wanted;

	if (needed <= *capacity)
		return list;
	if (!unit || needed > (SIZE_MAX / unit - 16) / 2)
		return NULL;
	wanted = needed * 2 + 16;
	grown = realloc(list, wanted * unit);
	if (!grown)
		return NULL;
	*capacity = wanted;
	return grown;
}

static uint32_t word(const uint8_t *data, uint32_t at)
{
	return data[at] | (uint32_t)data[at + 1] << 8;
}

/* ---- the driver's model (sound_music.py's Channel) ---- */

/* the music's variables: transpose F680, divider F681, F682 */
typedef struct
{
	uint32_t transpose, divider, divider_count;
} music_state;

/* A music channel's record, as the song's start (0D36 FM, 0DBA PCM) leaves it, and the driver's reading of its
   track: 'pcm' 0 for an FM channel (12B0, commands 1C05), 1 for a PCM one (40EB, commands 4C33) */
typedef struct
{
	int pcm;
	int hardware;
	uint32_t place;             /* the next byte the channel reads */
	int active;
	uint32_t period, period_count;
	uint32_t length;            /* +38 (PCM +44): E0's or E2's L */
	int unit_set;               /* 0: the unit is not set yet (the Python's None) */
	uint32_t unit, saved_unit;  /* +3D (PCM +64), +39 (PCM +45) */
	uint32_t flags, grace;      /* +02, +50 (PCM +66) */
	uint32_t octave;            /* +16 (PCM +18: in drum mode the drum kit) */
	int octave_set;
	int unset_octave;           /* a note played before the track set its octave */
	uint32_t transpose;         /* +17 (PCM +19): EC */
	uint32_t slots[2];          /* FA, FB: a loop's start, 0 none */
	uint32_t counts[2];         /* their turns so far */
	uint32_t repeat;            /* +37 (PCM +41): FE's count */
	uint32_t repeat_first, repeat_second;
	uint32_t voice;             /* FM: E0's or E3's voice; PCM: E0's sample (not read on the way back) */
	const uint8_t *octave_steps;
} channel;

static int drums(const channel *ch)
{
	return ch->pcm && (ch->flags & 0x02);
}

/* A note's index into its pitch table (the octave, the transposition and the music's added to N) */
static uint32_t index_of(channel *ch, uint32_t nibble, const music_state *music)
{
	if (!ch->octave_set)
		ch->unset_octave = 1;
	return (nibble + ch->octave + ch->transpose + music->transpose) & 0xFF;
}

/* A note's key: -1 for a rest (the Python's None), -2 when its index is past the pitch table (the Python's
   MusicError, which nibble_of swallows), else the key */
static int key_of(channel *ch, uint32_t nibble, const music_state *music)
{
	uint32_t index;

	if (!nibble)
		return -1;
	if (drums(ch))
		return DRUM_BASE + (int)nibble;
	index = index_of(ch, nibble, music);
	if (ch->pcm ? (index < 1 || index > 96) : (index < 2 || index > 97))
		return -2;
	return (int)index + KEY_OFFSET;
}

/* the pitch nibble that gives 'key' (1-15), -1 when none does */
static int nibble_of(channel *ch, int key, const music_state *music)
{
	for (uint32_t nibble = 1; nibble < 16; nibble++)
		if (key_of(ch, nibble, music) == key)
			return (int)nibble;
	return -1;
}

static void describe(const channel *ch, const music_state *music, char *text, size_t size)
{
	if (drums(ch))
		snprintf(text, size, "drum kit %u", ch->octave);
	else
		snprintf(text, size, "octave %u, transpositions %u and %u", ch->octave, ch->transpose, music->transpose);
}

/* The ticks the step 'data' counts (65536 for a 0, as the counter's wrap); the grace note's flags move on as
   the driver's do (12C7-1344 FM, 40F4-413E PCM) */
static int counted(channel *ch, const uint8_t *data, uint32_t size, uint32_t *ticks)
{
	const uint32_t ties = size - 1;
	uint32_t value = data[size - 1] & 0x0F;
	uint32_t grace;

	if (!value)
		value = 0x10;
	value = (value + 0x10 * ties) & 0xFF;
	if (!ch->unit_set)
		return fail("a step before the track sets its unit (E0 or E2)");
	if (ch->flags & 0x20)
	{
		ch->flags = (ch->flags & ~0x20u) | 0x40;
		grace = ch->pcm ? (3 * value) & 0xFF : 3 * (data[size - 1] & 0x0F);
		ch->grace = grace;
		*ticks = grace ? grace : 0x10000;
		return 1;
	}
	*ticks = (value ? value : 0x100) * ch->unit;
	if (ch->flags & 0x40)
	{
		ch->flags &= ~0x40u;
		*ticks = (*ticks - ch->grace) & 0xFFFF;
	}
	if (!*ticks)
		*ticks = 0x10000;
	return 1;
}

/* The way back of elapse: the ticks a step of 'ticks' counts, the period's skips left out; its last tick has to
   count (the counter reaches 0 on it) */
static int count_ticks(channel *ch, int64_t ticks, uint32_t *counted_ticks)
{
	uint32_t counted = 0;

	if (!ch->period)
	{
		*counted_ticks = (uint32_t)ticks;
		return 1;
	}
	for (int64_t tick = 0; tick < ticks; tick++)
	{
		ch->period_count = (ch->period_count - 1) & 0xFF;
		if (ch->period_count == 0)
		{
			ch->period_count = ch->period;
			if (tick == ticks - 1)
				return fail("a step of %lld ticks ends on one the period skips", (long long)ticks);
			continue;
		}
		counted++;
	}
	*counted_ticks = counted;
	return 1;
}

/* sound_data_walk.FORMATS: the length a fixed table gives a command, 0 for the ones it has not */
static uint32_t fixed_length(int pcm, uint8_t command)
{
	if (command < 0xD0)
		return 1;
	if (pcm)
	{
		switch (command)
		{
		case 0xD8: case 0xDA: case 0xDB: case 0xDC:
			return 2;
		case 0xD9: case 0xDD: case 0xDE: case 0xDF:
			return 1;
		case 0xE1: case 0xE2: case 0xE3: case 0xE4:
			return 2;
		case 0xE6: case 0xE8: case 0xE9: case 0xEA:
			return 1;
		case 0xE7: case 0xEB: case 0xEC: case 0xED:
			return 2;
		case 0xEF:
			return 3;
		case 0xF0: case 0xF1: case 0xF2: case 0xF3: case 0xF4: case 0xF5: case 0xF6: case 0xF7: case 0xF8:
		case 0xFE:
			return 1;
		default:
			return 0;
		}
	}
	switch (command)
	{
	case 0xD8: case 0xDA: case 0xDB:
		return 2;
	case 0xDC:
		return 3;
	case 0xDD: case 0xDE: case 0xDF:
		return 1;
	case 0xE1: case 0xE2: case 0xE3: case 0xE4: case 0xE6: case 0xEA: case 0xEB: case 0xEC: case 0xED:
		return 2;
	case 0xEF:
		return 3;
	case 0xF0: case 0xF1: case 0xF2: case 0xF3: case 0xF4: case 0xF5: case 0xF6: case 0xF7: case 0xF8:
	case 0xFE:
		return 1;
	default:
		return 0;
	}
}

/* the commands whose length the next byte gives (FM_MUSIC_VAR, PCM_VAR), 0 for the others */
static int variable_length(int pcm, uint8_t command, uint8_t argument, uint32_t *length)
{
	if (!pcm)
	{
		if (command == 0xE0)
			*length = argument ? 5 : 7;
		else if (command == 0xE5)
			*length = argument ? 3 : 2;
		else if (command == 0xE9)
			*length = argument ? 6 : 2;
		else
			return 0;
		return 1;
	}
	if (command == 0xE0)
		*length = (argument & 0xF0) ? 3 : 5;
	else if (command == 0xE5)
		*length = argument ? 3 : 2;
	else
		return 0;
	return 1;
}

/* The bytes the driver reads for the command 'data' starts (D0-FF but D9; its first bytes at least, the next one
   too for FE): FA/FB 1 when they open a loop, 2 when they close it; FE 2 when its count makes it take the FE
   after it too */
static int command_length(const channel *ch, const uint8_t *data, uint32_t size, uint32_t *length)
{
	const uint8_t command = data[0];

	if (command == 0xFE)
	{
		const uint32_t repeat = (ch->repeat + 1) & 0xFF;

		*length = (repeat != 1 && (repeat & 1) && size > 1 && data[1] == 0xFE) ? 2 : 1;
		return 1;
	}
	if (variable_length(ch->pcm, command, size > 1 ? data[1] : 0, length))
	{
		if (size < 2)
			return fail("%02X with no byte after it", command);
		return 1;
	}
	if (command == 0xF9 || command == 0xFC || command == 0xFD)
	{
		*length = 3;
		return 1;
	}
	if (command == 0xFA || command == 0xFB)
	{
		*length = ch->slots[command == 0xFB] ? 2 : 1;
		return 1;
	}
	if (command == 0xFF || (command >= 0xD0 && command <= 0xD7))
	{
		*length = 1;
		return 1;
	}
	if (command == 0xEE)
		return fail("EE (a loop with a pitch sweep) in a song: no song has one, the model has not");
	*length = fixed_length(ch->pcm, command);
	if (!*length)
		return fail("%02X hangs the driver (E7/E8 go back to the same byte)", command);
	return 1;
}

/* The command 'data' (its bytes, from 'at'): what it does to the record and to the music's variables; where the
   track goes on (-1: it ends). B is 0 in every handler (1C6A, 4C27) */
static int execute(channel *ch, uint32_t at, const uint8_t *data, uint32_t size, int64_t *following,
	music_state *music)
{
	const uint8_t command = data[0];
	const uint8_t nibble = command & 0x0F;

	*following = (int64_t)at + size;
	if (command == 0xFF)
	{
		ch->active = 0;
		*following = -1;
		return 1;
	}
	if (command == 0xF9)
	{
		*following = word(data, 1);
		return 1;
	}
	if (command == 0xFA || command == 0xFB)
	{
		const int slot = command == 0xFB;

		if (size == 1)                          /* opens: the body is the next byte on, no turn yet */
		{
			ch->slots[slot] = at;
			ch->counts[slot] = 0;
			*following = (int64_t)at + 1;
			return 1;
		}
		ch->counts[slot] = (ch->counts[slot] + 1) & 0xFF;
		if (ch->counts[slot] == data[1])
		{
			ch->slots[slot] = 0;
			*following = (int64_t)at + 2;
			return 1;
		}
		*following = (int64_t)ch->slots[slot] + 1;
		return 1;
	}
	if (command == 0xFE)
	{
		ch->repeat = (ch->repeat + 1) & 0xFF;
		if (ch->repeat == 1)
		{
			ch->repeat_first = at;
			*following = (int64_t)at + 1;
			return 1;
		}
		if (!(ch->repeat & 1))
		{
			*following = ch->repeat == 2 ? (int64_t)at + 1 : (int64_t)ch->repeat_second;
			return 1;
		}
		if (size == 2)                          /* FE FE: the count to FF */
			ch->repeat = 0xFF;
		ch->repeat_second = at + size;
		*following = (int64_t)ch->repeat_first + 1;
		return 1;
	}
	if (command == 0xFC || command == 0xFD)
		return fail("%04X: %02X (a call) in a song: no song has one, the model has not", at, command);
	if (command == 0xDD)                        /* the unit L or 3 L */
	{
		ch->unit = (ch->unit_set && ch->unit == ch->length) ? (ch->length * 3) & 0xFF : ch->length;
		ch->unit_set = 1;
	}
	else if (command == 0xDE)
		ch->flags |= 0x20;
	else if (command == 0xDF)                   /* the unit halved, and back */
	{
		if (ch->saved_unit)
		{
			ch->unit = ch->saved_unit;
			ch->period_count = 0;
			ch->period = 0;
			ch->saved_unit = 0;
		}
		else
		{
			ch->saved_unit = ch->unit;
			if (ch->unit & 1)
			{
				ch->period = ch->unit;
				ch->period_count = (ch->unit - 1) & 0xFF;
			}
			ch->unit >>= 1;
		}
	}
	else if (command == 0xE2)
	{
		ch->length = data[1];
		ch->unit = (data[1] * 3) & 0xFF;
		ch->unit_set = 1;
	}
	else if (command == 0xEC)
	{
		uint32_t value = ch->octave_steps[(data[1] >> 4) & 3] + (data[1] & 0x0F);

		if (data[1] & 0x80)
			value = (uint32_t)(0 - (int32_t)value) & 0xFF;
		if (data[1] & 0x40)
			music->transpose = value;
		else
			ch->transpose = value;
	}
	else if (!ch->pcm)
	{
		if (command == 0xE0)
		{
			const uint8_t *rest = data + 1;

			if (rest[0] == 0)
			{
				music->divider = rest[1];
				music->divider_count = rest[1];
				rest += 2;
			}
			ch->length = rest[0];
			ch->unit = (rest[0] * 3) & 0xFF;
			ch->unit_set = 1;
			ch->voice = rest[1];
		}
		else if (command == 0xE1)
			ch->flags = data[1];
		else if (command == 0xE3)
			ch->voice = data[1];
		else if (command == 0xE6)
		{
			music->divider = (music->divider + data[1]) & 0xFF;
			music->divider_count = music->divider;
		}
		else if (command >= 0xF0 && command <= 0xF7)
		{
			ch->octave = ch->octave_steps[nibble & 7];
			ch->octave_set = 1;
		}
	}
	else
	{
		if (command == 0xE0)
		{
			if (data[1] & 0xF0)                 /* drum mode: kit (x >> 4) - 1 */
			{
				ch->octave = ((data[1] >> 4) - 1) & 0xFF;
				ch->octave_set = 1;
				ch->length = data[1] & 0x0F;
				ch->flags |= 0x02;
			}
			else                                /* an instrument: the flags cleared, its sample */
			{
				ch->flags = 0;
				ch->length = data[1];
				ch->voice = data[2];
			}
			ch->unit = (ch->length * 3) & 0xFF;
			ch->unit_set = 1;
		}
		else if (command == 0xE1)
		{
			if (data[1])
			{
				ch->octave = (data[1] - 1) & 0xFF;
				ch->octave_set = 1;
				ch->flags |= 0x02;
			}
		}
		else if (command == 0xE3)
			ch->voice = data[1];
		else if (command >= 0xF0 && command <= 0xF6)
		{
			ch->octave = drums(ch) ? (nibble - 1) & 0xFF : (12 * nibble) & 0xFF;
			ch->octave_set = 1;
		}
	}
	return 1;
}

/* The way back of a step: its bytes from its kind ('note', 'rest' or 'held'), the ticks it counts, its key (-1
   for a rest) and, for a tie, the bytes 'H' gives (D9s, then a byte, whose high nibble the key gives); the grace
   note's flags move on as counted() moves them. The bytes come back in a buffer the caller owns (malloc'd) */
static int step_data(channel *ch, int kind, uint32_t counted_ticks, int key, const uint8_t *held,
	uint32_t held_size, const music_state *music, uint8_t **data, uint32_t *size)
{
	uint8_t simple[16];
	uint8_t *held_candidate = NULL;
	uint8_t *candidates[16];
	uint32_t candidate_size[16];
	uint32_t candidate_count, nibble = 0, flags, grace, found_count = 0, found_index = 0;

	if (key >= 0)
	{
		const int found = nibble_of(ch, key, music);

		if (found < 0)
		{
			char text[NAME_SIZE];

			describe(ch, music, text, sizeof(text));
			return fail("no pitch nibble gives the key %d (%s)", key, text);
		}
		nibble = (uint32_t)found;
	}
	if (kind == STEP_HELD)
	{
		if (held_size < 2)
			return fail("a tie's bytes ('H') are D9s and then a byte");
		for (uint32_t at = 0; at + 1 < held_size; at++)
			if (held[at] != 0xD9)
				return fail("a tie's bytes ('H') are D9s and then a byte");
		held_candidate = malloc(held_size);
		if (!held_candidate)
			return fail("no memory for the music");
		memcpy(held_candidate, held, held_size);
		held_candidate[held_size - 1] = (uint8_t)((nibble << 4) | (held[held_size - 1] & 0x0F));
		candidates[0] = held_candidate;
		candidate_size[0] = held_size;
		candidate_count = 1;
	}
	else
	{
		for (uint32_t low = 0; low < 16; low++)
		{
			simple[low] = (uint8_t)((nibble << 4) | low);
			candidates[low] = &simple[low];
			candidate_size[low] = 1;
		}
		candidate_count = 16;
	}
	flags = ch->flags;
	grace = ch->grace;
	for (uint32_t index = 0; index < candidate_count; index++)
	{
		uint32_t ticks;

		if (!counted(ch, candidates[index], candidate_size[index], &ticks))
		{
			free(held_candidate);
			return 0;
		}
		if (ticks == counted_ticks)
		{
			found_count++;
			found_index = index;
		}
		ch->flags = flags;
		ch->grace = grace;
	}
	if (found_count != 1)
	{
		free(held_candidate);
		return fail("%s of this channel's makes a step count %u ticks (unit %u)",
			found_count ? "more than one length" : "no length", counted_ticks, ch->unit);
	}
	*size = candidate_size[found_index];
	*data = malloc(*size);
	if (!*data)
	{
		free(held_candidate);
		return fail("no memory for the music");
	}
	memcpy(*data, candidates[found_index], *size);
	free(held_candidate);
	{
		uint32_t ticks;

		if (!counted(ch, *data, *size, &ticks))
			return 0;
	}
	return 1;
}

/* ---- the Standard MIDI Files (tools/core/midi.py's parse) ---- */

enum { EVENT_ON, EVENT_OFF, EVENT_META };

typedef struct
{
	int64_t tick;
	size_t order;               /* its place in the track */
	uint8_t kind, type, key;    /* type: a meta event's */
	const uint8_t *data;
	uint32_t size;
} event;

typedef struct
{
	event *list;
	size_t count, capacity;
} events;

static int add_event(events *track, int64_t tick, uint8_t kind, uint8_t type, uint8_t key, const uint8_t *data,
	uint32_t size)
{
	event *added, *grown;

	grown = grow(track->list, &track->capacity, track->count + 1, sizeof(event));
	if (!grown)
		return fail("no memory for a MIDI file's events");
	track->list = grown;
	added = &track->list[track->count];
	added->order = track->count++;
	added->tick = tick;
	added->kind = kind;
	added->type = type;
	added->key = key;
	added->data = data;
	added->size = size;
	return 1;
}

/* a variable-length quantity (4 bytes at most) */
static int read_number(const uint8_t *body, size_t size, size_t *place, uint32_t *value, const char *where,
	size_t track)
{
	*value = 0;
	for (int bytes = 0; bytes < 4; bytes++)
	{
		if (*place >= size)
			return fail("%s: track %zu ends inside an event", where, track);
		*value = *value << 7 | (body[*place] & 0x7Fu);
		if (!(body[(*place)++] & 0x80))
			return 1;
	}
	return fail("%s: track %zu: a variable-length quantity of more than 4 bytes", where, track);
}

/* A Standard MIDI File's tracks: Note Ons, Note Offs and meta events (the rest left out) */
static int parse(const uint8_t *data, size_t size, const char *where, uint32_t *division, events **tracks,
	size_t *track_count)
{
	size_t at, capacity = 0;

	*tracks = NULL;
	*track_count = 0;
	if (size < 14 || memcmp(data, "MThd", 4))
		return fail("%s is no Standard MIDI File", where);
	*division = (uint32_t)data[12] << 8 | data[13];
	if ((*division & 0x8000) || !*division)
		return fail("%s: its time is no ticks a quarter note", where);
	at = (size_t)data[4] << 24 | (size_t)data[5] << 16 | (size_t)data[6] << 8 | data[7];
	at = at > size - 8 ? size : 8 + at;     /* a header past the file's end leaves no chunk, as the Python's slice */
	while (size - at >= 8)
	{
		const uint8_t *chunk = data + at;
		size_t length = (size_t)chunk[4] << 24 | (size_t)chunk[5] << 16 | (size_t)chunk[6] << 8 | chunk[7];
		const uint8_t *body = chunk + 8;
		size_t place = 0;
		int64_t tick = 0;
		int status = -1;
		events *track, *grown;

		if (length > size - at - 8)
			length = size - at - 8;
		at += 8 + length;
		if (memcmp(chunk, "MTrk", 4))
			continue;
		grown = grow(*tracks, &capacity, *track_count + 1, sizeof(events));
		if (!grown)
			return fail("no memory for a MIDI file's tracks");
		*tracks = grown;
		track = &(*tracks)[(*track_count)++];
		memset(track, 0, sizeof(*track));
		while (place < length)
		{
			uint32_t delta, count;
			uint8_t byte;

			if (!read_number(body, length, &place, &delta, where, *track_count))
				return 0;
			tick += delta;
			if (place >= length)
				return fail("%s: track %zu ends inside an event", where, *track_count);
			byte = body[place];
			if (byte == 0xFF)
			{
				uint8_t type;

				if (place + 1 >= length)
					return fail("%s: track %zu ends inside an event", where, *track_count);
				type = body[place + 1];
				place += 2;
				if (!read_number(body, length, &place, &count, where, *track_count))
					return 0;
				if (type == 0x2F)
					break;
				if (count > length - place)
					count = (uint32_t)(length - place);
				if (!add_event(track, tick, EVENT_META, type, 0, body + place, count))
					return 0;
				place += count;
				continue;
			}
			if (byte == 0xF0 || byte == 0xF7)
			{
				place++;
				if (!read_number(body, length, &place, &count, where, *track_count))
					return 0;
				place += count < length - place ? count : length - place;  /* past the track: it ends there */
				continue;
			}
			if (byte & 0x80)
			{
				if (byte > 0xF0)
					return fail("%s: track %zu, tick %lld: a status byte %02X", where, *track_count,
						(long long)tick, byte);
				status = byte;
				place++;
			}
			else if (status < 0)
				return fail("%s: track %zu, tick %lld: data with no status before it", where, *track_count,
					(long long)tick);
			count = (status & 0xE0) == 0xC0 ? 1 : 2;
			if (place + count > length)
				return fail("%s: track %zu ends inside an event", where, *track_count);
			if ((status & 0xF0) == 0x90 && body[place + 1])
			{
				if (!add_event(track, tick, EVENT_ON, 0, body[place], NULL, 0))
					return 0;
			}
			else if ((status & 0xF0) == 0x80 || (status & 0xF0) == 0x90)
			{
				if (!add_event(track, tick, EVENT_OFF, 0, body[place], NULL, 0))
					return 0;
			}
			place += count;
		}
	}
	return 1;
}

/* ---- a song's channels (tools/core/midi.py's driver_tracks) ---- */

typedef struct
{
	int64_t tick;
	size_t first, count;        /* its commands in the track's */
	int step, key;              /* key -1: none (yet) */
	const uint8_t *held;
	uint32_t held_size;
	int64_t released;           /* its Note Off's tick, NO_TICK */
} step_read;

typedef struct
{
	const uint8_t *data;
	uint32_t size;
	uint32_t target;            /* an F9's place, once rebuild resolved its name */
} command;

typedef struct
{
	char *start;                /* the 'S' event's name, malloc'd */
	char where[WHERE_SIZE];
	command *commands;
	size_t command_count, command_capacity;
	step_read *reads;
	size_t read_count, read_capacity;
} driver_track;

typedef struct
{
	const uint8_t *data;        /* a 'U' event's: its place's name, a 0 byte, the bytes */
	uint32_t size;
	char where[WHERE_SIZE];
} unshown_bytes;

typedef struct
{
	char *header;               /* 'N': the song header's place, malloc'd */
	char header_where[WHERE_SIZE];
	int has_header;
	const uint8_t *header_commands;     /* the commands that play it, after the 0 byte */
	uint32_t header_commands_size;
	unshown_bytes *unshown;
	size_t unshown_count, unshown_capacity;
	driver_track *tracks;
	size_t track_count, track_capacity;
} song;

static void free_song(song *each)
{
	for (size_t index = 0; index < each->track_count; index++)
	{
		free(each->tracks[index].start);
		free(each->tracks[index].commands);
		free(each->tracks[index].reads);
	}
	free(each->tracks);
	free(each->unshown);
	free(each->header);
	memset(each, 0, sizeof(*each));
}

/* the events of a track by tick, the Note Offs first, then in the track's order (a stable sort) */
static int by_tick(const void *first, const void *second)
{
	const event *a = first, *b = second;
	const int a_off = a->kind == EVENT_OFF, b_off = b->kind == EVENT_OFF;

	if (a->tick != b->tick)
		return a->tick < b->tick ? -1 : 1;
	if (a_off != b_off)
		return a_off ? -1 : 1;
	return a->order < b->order ? -1 : a->order > b->order;
}

/* a 0-terminated copy of 'size' bytes, malloc'd; NULL when there is no memory */
static char *text_of(const uint8_t *data, uint32_t size)
{
	char *text = malloc((size_t)size + 1);

	if (!text)
		return NULL;
	memcpy(text, data, size);
	text[size] = 0;
	return text;
}

/* A track's driver's events into a song's channel (when it has an 'S'), and its 'N' and 'U' events */
static int read_track(song *into, events *track, const char *file, size_t index)
{
	driver_track found;
	size_t open = 0;            /* the read whose note is on, 1 on (0: none) */
	int open_key = -1, ended = 0, has_start = 0;

	memset(&found, 0, sizeof(found));
	snprintf(found.where, sizeof(found.where), "%s, track %zu", file, index + 1);
	qsort(track->list, track->count, sizeof(event), by_tick);
	for (size_t ordered = 0; ordered < track->count; ordered++)
	{
		const event *each = &track->list[ordered];
		const uint8_t *data = NULL;
		uint32_t size = 0;
		char tag = 0;
		step_read *read;

		if (each->kind == EVENT_OFF)
		{
			if (open && open_key == each->key)
			{
				found.reads[open - 1].released = each->tick;
				open = 0;
			}
			continue;
		}
		if (each->kind == EVENT_META)
		{
			const uint8_t *zero;

			if (each->type != 0x7F || each->size < 2 || each->data[0] != TAG)
				continue;
			tag = (char)each->data[1];
			data = each->data + 2;
			size = each->size - 2;
			if (tag == 'N')
			{
				char *header;

				if (!(zero = memchr(data, 0, size)))
				{
					fail("%s, tick %lld: an 'N' event with no place", found.where, (long long)each->tick);
					goto failed;
				}
				header = text_of(data, (uint32_t)(zero - data));
				if (!header)
				{
					fail("no memory for the music");
					goto failed;
				}
				free(into->header);
				into->header = header;
				snprintf(into->header_where, sizeof(into->header_where), "%s, tick %lld", found.where,
					(long long)each->tick);
				into->header_commands = zero + 1;
				into->header_commands_size = size - (uint32_t)(zero - data) - 1;
				into->has_header = 1;
				continue;
			}
			if (tag == 'U')
			{
				unshown_bytes *added, *grown;

				if (!memchr(data, 0, size))
				{
					fail("%s, tick %lld: a 'U' event with no place", found.where, (long long)each->tick);
					goto failed;
				}
				grown = grow(into->unshown, &into->unshown_capacity, into->unshown_count + 1,
					sizeof(unshown_bytes));
				if (!grown)
				{
					fail("no memory for the music");
					goto failed;
				}
				into->unshown = grown;
				added = &into->unshown[into->unshown_count++];
				added->data = data;
				added->size = size;
				snprintf(added->where, sizeof(added->where), "%s, tick %lld", found.where, (long long)each->tick);
				continue;
			}
			if (tag == 'S')
			{
				char *start = text_of(data, size);

				if (!start)
				{
					fail("no memory for the music");
					goto failed;
				}
				free(found.start);
				found.start = start;
				has_start = 1;
				continue;
			}
			if (tag != 'C' && tag != 'R' && tag != 'H' && tag != 'Z')
				continue;
		}
		if (!has_start)
		{
			fail("%s, tick %lld: the driver's events come before its start ('S')", found.where,
				(long long)each->tick);
			goto failed;
		}
		if (ended)
		{
			fail("%s, tick %lld: an event after the channel's end", found.where, (long long)each->tick);
			goto failed;
		}
		if (!found.read_count || found.reads[found.read_count - 1].tick != each->tick)
		{
			step_read *grown;

			if (found.read_count && found.reads[found.read_count - 1].step == STEP_NONE)
			{
				fail("%s, tick %lld: commands with no step after them", found.where,
					(long long)found.reads[found.read_count - 1].tick);
				goto failed;
			}
			grown = grow(found.reads, &found.read_capacity, found.read_count + 1, sizeof(step_read));
			if (!grown)
			{
				fail("no memory for the music");
				goto failed;
			}
			found.reads = grown;
			memset(&found.reads[found.read_count], 0, sizeof(step_read));
			found.reads[found.read_count].tick = each->tick;
			found.reads[found.read_count].first = found.command_count;
			found.reads[found.read_count].key = -1;
			found.reads[found.read_count].released = NO_TICK;
			found.read_count++;
		}
		read = &found.reads[found.read_count - 1];
		if (each->kind == EVENT_ON)
		{
			if (read->step != STEP_NONE && !(read->step == STEP_HELD && read->key < 0))
			{
				fail("%s, tick %lld: a second step at a tick", found.where, (long long)each->tick);
				goto failed;
			}
			if (open)
			{
				fail("%s, tick %lld: a note starts before the one at tick %lld ends", found.where,
					(long long)each->tick, (long long)found.reads[open - 1].tick);
				goto failed;
			}
			if (read->step == STEP_NONE)
				read->step = STEP_NOTE;
			read->key = each->key;
			open = found.read_count;
			open_key = each->key;
			continue;
		}
		if (read->step != STEP_NONE)
		{
			fail("%s, tick %lld: an event after the tick's step", found.where, (long long)each->tick);
			goto failed;
		}
		if (tag == 'C')
		{
			command *grown;

			if (!size)
			{
				fail("%s, tick %lld: a command with no bytes", found.where, (long long)each->tick);
				goto failed;
			}
			grown = grow(found.commands, &found.command_capacity, found.command_count + 1, sizeof(command));
			if (!grown)
			{
				fail("no memory for the music");
				goto failed;
			}
			found.commands = grown;
			found.commands[found.command_count].data = data;
			found.commands[found.command_count].size = size;
			found.commands[found.command_count].target = 0;
			found.command_count++;
			read->count++;
			ended = data[0] == 0xFF;
		}
		else if (tag == 'R')
			read->step = STEP_REST;
		else if (tag == 'H')
		{
			read->step = STEP_HELD;
			read->held = data;
			read->held_size = size;
		}
		else
		{
			read->step = STEP_CUT;
			ended = 1;
		}
	}
	if (!has_start)
	{
		free(found.start);
		free(found.commands);
		free(found.reads);
		return 1;
	}
	if (found.read_count && found.reads[found.read_count - 1].step == STEP_NONE && !ended)
	{
		fail("%s, tick %lld: commands with no step after them", found.where,
			(long long)found.reads[found.read_count - 1].tick);
		goto failed;
	}
	{
		driver_track *grown = grow(into->tracks, &into->track_capacity, into->track_count + 1,
			sizeof(driver_track));

		if (!grown)
		{
			fail("no memory for the music");
			goto failed;
		}
		into->tracks = grown;
	}
	into->tracks[into->track_count++] = found;
	return 1;
failed:
	free(found.start);
	free(found.commands);
	free(found.reads);
	return 0;
}

/* ---- the bytes (tools/core/midi.py's Rebuilt) ---- */

typedef struct
{
	const music_places *places;
	uint8_t *image, *given;
	uint32_t *source;           /* the 'wheres' entry a byte came from first, +1 */
	char **wheres;              /* what every put said of itself, for the ones that conflict */
	size_t where_count, where_capacity;
} music_bytes;

static int put(music_bytes *into, uint32_t place, const uint8_t *data, uint32_t size, const char *where)
{
	uint32_t entry = 0;         /* the 'wheres' entry this put's new bytes share, +1 */

	for (uint32_t offset = 0; offset < size; offset++)
	{
		const uint32_t at = place + offset;

		if (at >= MUSIC_SPACE)
			return fail("%s: the place %04X is past the sound region", where, (unsigned)at);
		if (into->source[at] && into->image[at] != data[offset])
		{
			char name[NAME_SIZE];

			into->places->name_of(into->places->host, at, name, sizeof(name));
			return fail("%s: the byte at %s comes back as %02X, and as %02X from %s", where, name, data[offset],
				into->image[at], into->wheres[into->source[at] - 1]);
		}
		if (!into->source[at])
		{
			if (!entry)
			{
				const size_t length = strlen(where) + 1;
				char *copy = malloc(length);
				char **grown;

				if (!copy)
					return fail("no memory for the music");
				memcpy(copy, where, length);
				grown = grow(into->wheres, &into->where_capacity, into->where_count + 1, sizeof(*into->wheres));
				if (!grown)
				{
					free(copy);
					return fail("no memory for the music");
				}
				into->wheres = grown;
				into->wheres[into->where_count++] = copy;
				entry = (uint32_t)into->where_count;
			}
			into->source[at] = entry;
			into->image[at] = data[offset];
			into->given[at] = 1;
		}
	}
	return 1;
}

static int place_of(const music_places *places, const char *name, uint32_t *place, const char *where)
{
	if (!places->place_of(places->host, name, place))
		return fail("%s: no place is named %s", where, name);
	return 1;
}

/* ---- unplay: the channels' reads, by tick, into the bytes ---- */

/* the order unplay runs the reads in: by tick, then channel, then index */
typedef struct
{
	int64_t tick;
	int number;
	size_t index;
} read_order;

static int by_read(const void *first, const void *second)
{
	const read_order *a = first, *b = second;

	if (a->tick != b->tick)
		return a->tick < b->tick ? -1 : 1;
	if (a->number != b->number)
		return a->number < b->number ? -1 : 1;
	return a->index < b->index ? -1 : a->index > b->index;
}

/* one entry of unplay's output: a place, the bytes there, the channel and the tick */
typedef struct
{
	uint32_t place;
	uint8_t *bytes;
	uint32_t size;
	int number;
	int64_t tick;
} played;

typedef struct
{
	played *list;
	size_t count, capacity;
} played_list;

/* takes the bytes' ownership: on a failure it frees them and fails */
static int add_played(played_list *into, uint32_t place, uint8_t *bytes, uint32_t size, int number, int64_t tick)
{
	played *grown = grow(into->list, &into->capacity, into->count + 1, sizeof(played));

	if (!grown)
	{
		free(bytes);
		return fail("no memory for the music");
	}
	into->list = grown;
	into->list[into->count].place = place;
	into->list[into->count].bytes = bytes;
	into->list[into->count].size = size;
	into->list[into->count].number = number;
	into->list[into->count].tick = tick;
	into->count++;
	return 1;
}

static void free_played(played_list *list)
{
	for (size_t index = 0; index < list->count; index++)
		free(list->list[index].bytes);
	free(list->list);
	memset(list, 0, sizeof(*list));
}

/* One channel's read: its commands and then its step, into the played list at the channel's place */
static int put_read(played_list *into, channel *ch, const driver_track *track, size_t index, size_t number,
	music_state *music, const char *file)
{
	const step_read *read = &track->reads[index];
	char channel_here[WHERE_SIZE];
	int64_t following;

	snprintf(channel_here, sizeof(channel_here), "%s channel %d, tick %lld", ch->pcm ? "pcm" : "fm", ch->hardware,
		(long long)read->tick);
	if (!ch->active)
		return fail("%s: %s: a read after the channel's end", file, channel_here);
	for (size_t each = 0; each < read->count; each++)
	{
		const command *item = &track->commands[read->first + each];
		uint8_t address[3];
		const uint8_t *bytes;
		uint32_t length, expected;
		uint8_t *copy;

		if (!item->size || item->data[0] < 0xD0 || item->data[0] == 0xD9)
		{
			char *text = malloc(2 * (size_t)item->size + 1);
			size_t at = 0;

			if (!text)
				return fail("no memory for the music");
			for (uint32_t byte = 0; byte < item->size; byte++)
				at += (size_t)snprintf(text + at, 2 * (size_t)item->size + 1 - at, "%02X", item->data[byte]);
			text[at] = 0;
			fail("%s: %s: %s is no command", file, channel_here, at ? text : "nothing");
			free(text);
			return 0;
		}
		if (item->data[0] == 0xF9)
		{
			address[0] = 0xF9;
			address[1] = (uint8_t)item->target;
			address[2] = (uint8_t)(item->target >> 8);
			bytes = address;
			length = 3;
		}
		else
		{
			bytes = item->data;
			length = item->size;
		}
		if (!command_length(ch, bytes, length, &expected))
			return wrap(file, channel_here);
		if (expected != length)
			return fail("%s: %s: the command %02X has %u bytes; the driver reads %u here", file, channel_here,
				item->data[0], (unsigned)length, (unsigned)expected);
		copy = malloc(length);
		if (!copy)
			return fail("no memory for the music");
		memcpy(copy, bytes, length);
		if (!add_played(into, ch->place, copy, length, (int)number, read->tick))
			return 0;
		if (!execute(ch, ch->place, bytes, length, &following, music))
			return wrap(file, channel_here);
		if (following < 0)
			break;
		ch->place = (uint32_t)following;
	}
	if (!ch->active)
	{
		if (read->step != STEP_NONE)
			return fail("%s: %s: a step after the channel's FF", file, channel_here);
		return 1;
	}
	if (read->step == STEP_NONE)
		return fail("%s: %s: commands with no step after them", file, channel_here);
	if (read->step == STEP_CUT)
	{
		ch->active = 0;
		return 1;
	}
	if (index + 1 >= track->read_count)
		return fail("%s: %s: no step after it says how long it is", file, channel_here);
	{
		const int64_t ticks = track->reads[index + 1].tick - read->tick;
		uint32_t counted_ticks;
		uint8_t *data;
		uint32_t size;

		if (!count_ticks(ch, ticks, &counted_ticks))
			return wrap(file, channel_here);
		if (!step_data(ch, read->step, counted_ticks, read->key, read->held, read->held_size, music, &data,
			&size))
			return wrap(file, channel_here);
		if (!add_played(into, ch->place, data, size, (int)number, read->tick))
			return 0;
		ch->place += size;
	}
	return 1;
}

/* A song's channels, from their tracks, read by tick together (sound_music.py's unplay): the played list comes
   back; on a failure it is freed and nothing is put */
static int unplay(played_list *out, const driver_track *tracks, size_t track_count, const uint32_t *starts,
	const char *file, size_t fm_count, const uint8_t *octave_steps, music_state *music)
{
	channel channels[SONG_TRACKS];
	read_order *order = NULL;
	size_t order_count = 0, order_capacity = 0;
	int ok = 1;

	memset(channels, 0, sizeof(channels));
	for (size_t index = 0; index < track_count; index++)
	{
		channels[index].pcm = index >= fm_count;
		channels[index].hardware = (int)(channels[index].pcm ? index - fm_count : index);
		channels[index].place = starts[index];
		channels[index].active = 1;
		channels[index].octave_steps = octave_steps;
		for (size_t read = 0; read < tracks[index].read_count; read++)
		{
			read_order *grown = grow(order, &order_capacity, order_count + 1, sizeof(read_order));

			if (!grown)
			{
				free(order);
				free_played(out);
				return fail("no memory for the music");
			}
			order = grown;
			order[order_count].tick = tracks[index].reads[read].tick;
			order[order_count].number = (int)index;
			order[order_count].index = read;
			order_count++;
		}
	}
	qsort(order, order_count, sizeof(read_order), by_read);
	for (size_t each = 0; each < order_count && ok; each++)
	{
		const size_t number = (size_t)order[each].number;

		ok = put_read(out, &channels[number], &tracks[number], order[each].index, number, music, file);
	}
	free(order);
	if (!ok)
	{
		free_played(out);
		return 0;
	}
	return 1;
}

/* ---- the songs ---- */

static uint8_t *read_whole(const char *path, size_t *size)
{
	FILE *file = fopen(path, "rb");
	uint8_t *data;
	long length = 0;

	if (!file)
		return NULL;
	if (fseek(file, 0, SEEK_END) != 0 || (length = ftell(file)) < 0 || fseek(file, 0, SEEK_SET) != 0)
	{
		fclose(file);
		return NULL;
	}
	data = malloc(length > 0 ? (size_t)length + 1 : 1u);
	if (data && length > 0 && fread(data, 1, (size_t)length, file) != (size_t)length)
	{
		free(data);
		data = NULL;
	}
	fclose(file);
	if (data)
		data[length > 0 ? length : 0] = 0;
	*size = length > 0 ? (size_t)length : 0;
	return data;
}

/* the file's ticks a quarter note for a song: 12 x L, L the length of the first E0 or E2 in the first track's
   reads, 96 when there is none */
static uint32_t song_division(const driver_track *track)
{
	for (size_t index = 0; index < track->read_count; index++)
	{
		const step_read *read = &track->reads[index];

		for (size_t each = 0; each < read->count; each++)
		{
			const command *item = &track->commands[read->first + each];

			if (!item->size)
				continue;
			if (item->data[0] == 0xE2 && item->size > 1)    /* a short E2 fails later, at its length */
				return 12u * item->data[1];
			if (item->data[0] == 0xE0)
			{
				if (item->size > 1 && item->data[1] != 0)
					return 12u * item->data[1];
				if (item->size > 3)
					return 12u * item->data[3];
			}
		}
	}
	return 96;
}

/* A file's song into the bytes: the header, the song table, the channels, the bytes no track shows */
static int rebuild(music_bytes *into, const uint8_t *data, size_t size, const char *file)
{
	const music_places *places = into->places;
	uint32_t division, header, starts[SONG_TRACKS];
	events *tracks = NULL;
	size_t track_count = 0, total, layout, fm_count;
	music_state music;
	song found;
	played_list played_bytes;
	int ok = 0;

	memset(&found, 0, sizeof(found));
	memset(&played_bytes, 0, sizeof(played_bytes));
	memset(starts, 0, sizeof(starts));
	music.transpose = 0;
	music.divider = START_DIVIDER;
	music.divider_count = START_DIVIDER;
	if (!parse(data, size, file, &division, &tracks, &track_count))
		goto done;
	for (size_t index = 0; index < track_count; index++)
		if (!read_track(&found, &tracks[index], file, index))
			goto done;
	if (!found.has_header)
	{
		fail("%s: no 'N' event says its song header", file);
		goto done;
	}
	total = found.track_count;
	for (layout = 0; layout < 4; layout++)
		if ((size_t)SONG_LAYOUT[layout][0] + SONG_LAYOUT[layout][1] == total)
			break;
	if (layout == 4)
	{
		fail("%s: %zu tracks with a start ('S'); no layout has that many", file, total);
		goto done;
	}
	fm_count = SONG_LAYOUT[layout][0];
	/* each track's start place */
	for (size_t index = 0; index < total; index++)
	{
		char start_where[WHERE_SIZE + 32];

		snprintf(start_where, sizeof(start_where), "%s, its start", found.tracks[index].where);
		if (!place_of(places, found.tracks[index].start, &starts[index], start_where))
			goto done;
	}
	/* each track in turn: its ticks, its F9 commands, its Note Offs (the Python's second loop over found) */
	{
		const uint32_t song_div = song_division(&found.tracks[0]);

		for (size_t index = 0; index < total; index++)
		{
			driver_track *track = &found.tracks[index];

			for (size_t read = 0; read < track->read_count; read++)
			{
				int64_t *ticks[2] = {&track->reads[read].tick, &track->reads[read].released};

				for (int slot = 0; slot < 2; slot++)
				{
					if (*ticks[slot] == NO_TICK)
						continue;
					if (*ticks[slot] * (int64_t)song_div % division)
					{
						fail("%s: the tick %lld is no whole driver's tick", track->where,
							(long long)*ticks[slot]);
						goto done;
					}
					*ticks[slot] = *ticks[slot] * (int64_t)song_div / division;
				}
			}
			for (size_t read = 0; read < track->read_count; read++)
			{
				step_read *each = &track->reads[read];

				for (size_t item = 0; item < each->count; item++)
				{
					command *cdata = &track->commands[each->first + item];
					char *name, f9_where[WHERE_SIZE + 32];

					if (!cdata->size || cdata->data[0] != 0xF9)
						continue;
					name = text_of(cdata->data + 1, cdata->size - 1);
					if (!name)
					{
						fail("no memory for the music");
						goto done;
					}
					snprintf(f9_where, sizeof(f9_where), "%s, tick %lld", track->where,
						(long long)each->tick);
					if (!place_of(places, name, &cdata->target, f9_where))
					{
						free(name);
						goto done;
					}
					free(name);
				}
			}
			for (size_t read = 0; read < track->read_count; read++)
			{
				const step_read *each = &track->reads[read];
				const int64_t next = read + 1 < track->read_count ? track->reads[read + 1].tick : NO_TICK;

				if ((each->step != STEP_NOTE && each->step != STEP_HELD) || each->key < 0)
					continue;
				if (each->released == NO_TICK)
				{
					fail("%s, tick %lld: the note has no Note Off", track->where, (long long)each->tick);
					goto done;
				}
				if (next != NO_TICK && each->released != next)
				{
					fail("%s, tick %lld: the note ends at tick %lld; the channel's next read is at %lld",
						track->where, (long long)each->tick, (long long)each->released, (long long)next);
					goto done;
				}
			}
		}
	}
	/* the header: the layout byte and the channels' starts */
	if (!place_of(places, found.header, &header, found.header_where))
		goto done;
	{
		uint8_t entry[1 + 2 * SONG_TRACKS];
		uint32_t length = 1;
		char where[WHERE_SIZE + 16];

		entry[0] = (uint8_t)layout;
		for (size_t index = 0; index < total; index++)
		{
			entry[length++] = (uint8_t)starts[index];
			entry[length++] = (uint8_t)(starts[index] >> 8);
		}
		snprintf(where, sizeof(where), "%s's header", file);
		if (!put(into, header, entry, length, where))
			goto done;
	}
	/* the song table */
	for (size_t index = 0; index < found.header_commands_size; index++)
	{
		const uint8_t command = found.header_commands[index];
		uint8_t entry[2];
		char where[WHERE_SIZE + 16];

		if (command < FIRST_SONG || command >= FIRST_SONG + SONG_COUNT)
		{
			fail("%s: the 'N' event's %02X is no song command", found.header_where, command);
			goto done;
		}
		entry[0] = (uint8_t)header;
		entry[1] = (uint8_t)(header >> 8);
		snprintf(where, sizeof(where), "%s's 'N'", file);
		if (!put(into, SONG_TABLE + 2u * (command - FIRST_SONG), entry, 2, where))
			goto done;
	}
	/* the tracks through unplay */
	if (!unplay(&played_bytes, found.tracks, total, starts, file, fm_count, places->octave_steps, &music))
		goto done;
	for (size_t index = 0; index < played_bytes.count; index++)
	{
		const played *each = &played_bytes.list[index];
		const int pcm = (size_t)each->number >= fm_count;
		char where[WHERE_SIZE + 64];

		snprintf(where, sizeof(where), "%s, %s channel %d, tick %lld", file, pcm ? "K053260" : "YM2151",
			(int)(pcm ? (size_t)each->number - fm_count : (size_t)each->number) + 1, (long long)each->tick);
		if (!put(into, each->place, each->bytes, each->size, where))
			goto done;
	}
	free_played(&played_bytes);
	/* the bytes no track shows */
	for (size_t index = 0; index < found.unshown_count; index++)
	{
		const unshown_bytes *each = &found.unshown[index];
		const uint8_t *zero = memchr(each->data, 0, each->size);
		const uint32_t name_size = (uint32_t)(zero - each->data);
		char *name = text_of(each->data, name_size);
		uint32_t place;

		if (!name)
		{
			fail("no memory for the music");
			goto done;
		}
		if (!place_of(places, name, &place, each->where))
		{
			free(name);
			goto done;
		}
		free(name);
		if (!put(into, place, zero + 1, each->size - name_size - 1, each->where))
			goto done;
	}
	ok = 1;
done:
	free_song(&found);
	free_played(&played_bytes);
	for (size_t index = 0; index < track_count; index++)
		free(tracks[index].list);
	free(tracks);
	return ok;
}

/* a file music.txt lists: its name (NAME.mid) and its bytes */
typedef struct
{
	char name[NAME_SIZE + 8];
	uint8_t *data;
	size_t size;
} music_file;

const char *music_read(const char *folder, const music_places *places, uint8_t *image, uint8_t *given)
{
	char path[1024];
	music_file *files = NULL;
	size_t file_count = 0, file_capacity = 0;
	uint8_t *listing;
	size_t size;
	music_bytes into;
	int ok = 1;

	g_problem[0] = 0;
	snprintf(path, sizeof(path), "%s/music.txt", folder);
	if (!(listing = read_whole(path, &size)))
	{
		fail("no music.txt in %s", folder);
		return g_problem;
	}
	{
		char *at = (char *)listing;

		while (*at && ok)
		{
			char *line = at, *end = strchr(at, '\n'), *word;
			size_t length;

			at = end ? end + 1 : at + strlen(at);
			if (end)
				*end = 0;
			if (line[0] == '#')
				continue;
			word = line + strspn(line, " \t\r\f\v");
			length = strcspn(word, " \t\r\f\v");
			if (!length)
				continue;
			if (length >= NAME_SIZE)
			{
				ok = fail("music.txt: a name too long");
				break;
			}
			{
				char name[NAME_SIZE], file[NAME_SIZE + 8];
				uint8_t *data;
				size_t file_size;
				music_file *grown;

				memcpy(name, word, length);
				name[length] = 0;
				snprintf(file, sizeof(file), "%s.mid", name);
				snprintf(path, sizeof(path), "%s/%s", folder, file);
				if (!(data = read_whole(path, &file_size)))
				{
					ok = fail("music.txt names %s, and there is no %s", name, file);
					break;
				}
				grown = grow(files, &file_capacity, file_count + 1, sizeof(music_file));
				if (!grown)
				{
					free(data);
					ok = fail("no memory for the music");
					break;
				}
				files = grown;
				snprintf(files[file_count].name, sizeof(files[file_count].name), "%s", file);
				files[file_count].data = data;
				files[file_count].size = file_size;
				file_count++;
			}
		}
	}
	free(listing);
	memset(&into, 0, sizeof(into));
	into.places = places;
	into.image = image;
	into.given = given;
	if (ok && !(into.source = calloc(MUSIC_SPACE, sizeof(*into.source))))
		ok = fail("no memory for the music");
	for (size_t index = 0; index < file_count && ok; index++)
		ok = rebuild(&into, files[index].data, files[index].size, files[index].name);
	for (size_t index = 0; index < into.where_count; index++)
		free(into.wheres[index]);
	free(into.wheres);
	free(into.source);
	for (size_t index = 0; index < file_count; index++)
		free(files[index].data);
	free(files);
	return ok ? NULL : g_problem;
}
