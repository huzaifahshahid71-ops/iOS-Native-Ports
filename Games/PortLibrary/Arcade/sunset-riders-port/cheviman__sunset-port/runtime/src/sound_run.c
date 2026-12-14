/**
 *    Name:        sound_run.c
 *    Description: a development tool: the game's own sound board alone, on the commands kref wrote, into a WAV
 *                 and a frame's hashes
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    ssriders_sound_run [--rom FOLDER] [--frames N] [--commands FILE] [--command FRAME HEX]... [--hashes FILE]
 *                       [--wav FILE]
 *
 *    Runs the decompiled sound program on its board (runtime/src/sound_cpu.c, sound_board.c) with no 68000: the
 *    ROM set from --rom (rom/ by default) gives the program's data and the samples, and the commands come from
 *    --commands (kref --sound-commands' file: "FRAME COMMAND" lines, the command in hexadecimal) and from each
 *    --command. A command goes in where its frame starts: the board catches up, the 68000's port 0 takes the
 *    byte (5C0601, the Z80's FA00) and the Z80's IRQ goes up (5C0604). kref gives it somewhere inside that
 *    frame, and its Z80 runs cycle by cycle, not on the timing model: the samples here do not compare with
 *    kref's hashes, the sound does by ear (kref --sound-wav).
 *
 *    It prints the Z80's answers after the first frame (the reset's self test: 80 at FA02 when the program's sum
 *    and the RAM are good), and at the end the frames, the Z80's cycles, the samples and the last answers.
 *    --hashes writes "FRAME SAMPLES RAM" a frame, as kref --sound-hashes does; --wav the stereo mix.
 */
#include "ssriders/sound_board.h"

#include "game/extract.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
	uint64_t frame;
	size_t order;               /* as it was given */
	uint8_t command;
} command;

static command *g_commands;
static size_t g_command_count, g_command_capacity;

static void add_command(uint64_t frame, unsigned value)
{
	if (g_command_count == g_command_capacity)
	{
		g_command_capacity = g_command_capacity * 2 + 256;
		g_commands = (command *)realloc(g_commands, g_command_capacity * sizeof(command));
		if (!g_commands)
		{
			fprintf(stderr, "No memory for the commands\n");
			exit(1);
		}
	}
	g_commands[g_command_count].frame = frame;
	g_commands[g_command_count].order = g_command_count;
	g_commands[g_command_count++].command = (uint8_t)value;
}

/* by frame, the ones of a frame in the order they were given */
static int by_frame(const void *a, const void *b)
{
	const command *first = (const command *)a, *second = (const command *)b;

	if (first->frame != second->frame)
		return first->frame < second->frame ? -1 : 1;
	return first->order < second->order ? -1 : first->order > second->order;
}

static bool read_commands(const char *path)
{
	char line[128];
	FILE *file = fopen(path, "r");

	if (!file)
		return false;
	while (fgets(line, sizeof(line), file))
	{
		uint64_t frame;
		unsigned value;

		if (line[0] != '#' && sscanf(line, "%" SCNu64 " %x", &frame, &value) == 2)
			add_command(frame, value);
	}
	fclose(file);
	return true;
}

static void put16(FILE *file, unsigned value)
{
	fputc((int)(value & 0xFFu), file);
	fputc((int)(value >> 8 & 0xFFu), file);
}

static void put32(FILE *file, uint32_t value)
{
	put16(file, value & 0xFFFFu);
	put16(file, value >> 16);
}

/* 16-bit stereo PCM */
static bool write_wav(const char *path, const int16_t *mix, size_t count, uint32_t rate)
{
	const uint32_t bytes = (uint32_t)(count * 2u);
	FILE *file = fopen(path, "wb");

	if (!file)
		return false;
	fputs("RIFF", file);
	put32(file, 36u + bytes);
	fputs("WAVEfmt ", file);
	put32(file, 16u);
	put16(file, 1u);
	put16(file, 2u);
	put32(file, rate);
	put32(file, rate * 4u);
	put16(file, 4u);
	put16(file, 16u);
	fputs("data", file);
	put32(file, bytes);
	for (size_t index = 0; index < count; index++)
		put16(file, (uint16_t)mix[index]);
	return fclose(file) == 0;
}

int main(int argc, char **argv)
{
	static const char usage[] = "ssriders_sound_run [--rom FOLDER] [--frames N] [--commands FILE]"
		" [--command FRAME HEX]... [--hashes FILE] [--wav FILE]\n";
	const char *rom = "rom", *hashes_path = NULL, *wav_path = NULL, *problem;
	uint64_t frames = 600, samples = 0;
	int16_t *mix = NULL;
	size_t mix_count = 0, mix_capacity = 0, next = 0;
	FILE *hashes = NULL;

	for (int index = 1; index < argc; index++)
	{
		const bool has_value = index + 1 < argc;

		if (!strcmp(argv[index], "--rom") && has_value)
			rom = argv[++index];
		else if (!strcmp(argv[index], "--frames") && has_value)
			frames = strtoull(argv[++index], NULL, 10);
		else if (!strcmp(argv[index], "--commands") && has_value)
		{
			if (!read_commands(argv[++index]))
			{
				fprintf(stderr, "The commands in %s do not open\n", argv[index]);
				return 1;
			}
		}
		else if (!strcmp(argv[index], "--command") && index + 2 < argc)
		{
			const uint64_t frame = strtoull(argv[index + 1], NULL, 10);

			add_command(frame, (unsigned)strtoul(argv[index + 2], NULL, 16));
			index += 2;
		}
		else if (!strcmp(argv[index], "--hashes") && has_value)
			hashes_path = argv[++index];
		else if (!strcmp(argv[index], "--wav") && has_value)
			wav_path = argv[++index];
		else
		{
			fputs(usage, stderr);
			return 1;
		}
	}
	if (g_command_count)
		qsort(g_commands, g_command_count, sizeof(command), by_frame);

	if ((problem = game_rom_set_load(rom)) != NULL)
	{
		fprintf(stderr, "The ROM set in %s does not load: %s\n", rom, problem);
		return 1;
	}
	ssriders_reset();
	if ((problem = ssriders_sound_init()) != NULL)
	{
		fprintf(stderr, "The sound board does not start: %s\n", problem);
		return 1;
	}
	ssriders_sound_attach();
	if (hashes_path && (hashes = fopen(hashes_path, "w")) == NULL)
	{
		fprintf(stderr, "%s does not open\n", hashes_path);
		return 1;
	}

	for (uint64_t frame = 0; frame < frames; frame++)
	{
		const uint64_t start = frame * SSRIDERS_FRAME_CYCLES, end = start + SSRIDERS_FRAME_CYCLES;
		const int16_t *frame_mix;
		size_t count;

		ssriders_board.cycles = start;
		ssriders_board.frame = frame;
		while (next < g_command_count && g_commands[next].frame <= frame)
		{
			/* as the 68000 does it: the port, then the IRQ, the sound board at the present before each */
			ssriders_sound_run(start);
			ssriders_board.sound_ports[0] = g_commands[next++].command;
			ssriders_sound_irq();
		}
		ssriders_board.cycles = end;
		ssriders_sound_end_frame(end);
		if (frame == 0)
			printf("after the first frame: answers %02X %02X, Z80 cycles %" PRIu64 "\n",
				ssriders_sound.answers[0], ssriders_sound.answers[1], ssriders_sound_z80_cycles());
		if (hashes)
			fprintf(hashes, "%" PRIu64 " %016" PRIx64 " %016" PRIx64 "\n", frame, ssriders_sound_samples_hash(),
				ssriders_sound_state_hash());
		frame_mix = ssriders_sound_mix(&count);
		samples += count / 2;
		if (wav_path)
		{
			if (mix_count + count > mix_capacity)
			{
				mix_capacity = (mix_count + count) * 2 + 65536;
				mix = (int16_t *)realloc(mix, mix_capacity * sizeof(int16_t));
				if (!mix)
				{
					fprintf(stderr, "No memory for the mix\n");
					return 1;
				}
			}
			memcpy(mix + mix_count, frame_mix, count * sizeof(int16_t));
			mix_count += count;
		}
	}
	if (hashes)
		fclose(hashes);
	if (wav_path && !write_wav(wav_path, mix, mix_count, ssriders_sound_mix_rate()))
	{
		fprintf(stderr, "%s does not write\n", wav_path);
		return 1;
	}
	printf("%" PRIu64 " frames, %zu commands, Z80 cycles %" PRIu64 ", %" PRIu64 " samples at %u Hz, answers %02X %02X\n",
		frames, next, ssriders_sound_z80_cycles(), samples, (unsigned)ssriders_sound_mix_rate(),
		ssriders_sound.answers[0], ssriders_sound.answers[1]);
	return 0;
}
