/**
 *    Name:        console_main.c
 *    Description: runs the console build of Sunset Riders with no screen or sound, with the controls a script and an
 *                 actions file drive, and writes hashes of every frame in the formats kref writes
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: ssriders_console_game_headless [--frames N] [--hashes FILE] [--sound-hashes FILE] [--script FILE]
 *                                          [--actions FILE] [--settings FILE] [--arcade-start] [--service]
 *                                          [--assets FOLDER] [--dump FRAME ... --dump-dir DIR]
 *                                          [--wide off|16:9|20:9|16:10] [--wide-check]
 *                                          [--video-hashes FILE] [--video-dump FRAME ... --video-dir DIR]
 *                                          [--lan-name NAME] [--lan-hashes FILE] [--real-time]
 *    The game runs on its assets alone (game/assets.h), --assets or the folder 'assets': the program's data, the
 *    tiles and sprites, the samples, the sound program's data and music and the EEPROM's first contents; it reads no
 *    ROM.
 *
 *    The board runs with frame timing (ssriders/frame.h), as a kref built with it does by default; the script is
 *    applied when each VBLANK starts, and the hashes are kref's ("FRAME HASH": ssriders_state_hash; with
 *    --sound-hashes, "FRAME SAMPLES RAM", the sound board's), so the two compare line by line. The sound board runs
 *    as the window's does: the menus read its RAM (whether their song plays), so without it a script through them
 *    would not play as the window does. With --arcade-start, the arcade's run, only with --sound-hashes, as kref's
 *    does only with its sound options.
 *
 *    --dump writes the board's memories at the end of those frames into --dump-dir's folder as kref --dump does
 *    (FRAME_work_ram.bin, in the order of the addresses, and the palette, the tile RAM and the sprite RAM), to
 *    compare them. --service holds the test switch.
 *
 *    --video-hashes and --video-dump draw every frame with the game's video (ssriders/video.h) when its VBLANK
 *    starts: the console's own picture over the frame it drew, "FRAME HASH" of its pixels, a line as kref
 *    --video-hashes writes them, and those frames as BMP (DIR/frame_N.bmp, as kref --video-dump writes them), to
 *    look at a picture that differs.
 *
 *    --actions FILE gives the console's menus' actions and the players' START, a line each: the frame, then up, down,
 *    left, right, accept, back, start, pause, quit, restart, coin or ignored, and for the players' ones the player
 *    (1-4, 1 when none). '#' starts a comment. The script's board inputs are taken as each player's pressed bits and
 *    handed to console_controls; its coin inputs are ignored, as the console keeps the coin switches open.
 *
 *    --settings FILE reads the console's settings before it is attached; they are written back at the end of each
 *    frame the console marked them changed.
 *
 *    MULTIPLAYER's checks (console/lan.c), two to four of these on one computer: --actions drives its pages (--lan-name
 *    gives NAME), --real-time runs 60 frames a second, as the network's rooms and waits count in frames, and
 *    --lan-hashes writes each LAN game frame's state hash, "FRAME HASH" with the game's own frame numbers, the same on
 *    every device. The run's frame numbers (--frames, --actions, --dump, --video-dump) go on across a LAN game's board
 *    reset. In a LAN game the actions and the script's controls are this device's player's, whatever the player given,
 *    and 'quit' leaves the game.
 */
#include "game/assets.h"
#include "game/game.h"
#include "ssriders/machine.h"
#include "ssriders/program.h"
#include "ssriders/script.h"
#include "ssriders/sound_board.h"
#include "ssriders/video.h"
#include "console.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>    /* Sleep: --real-time */
#else
#include <time.h>
#endif

#define USAGE "Usage: ssriders_console_game_headless [--frames N] [--hashes FILE] [--sound-hashes FILE]" \
	" [--script FILE] [--actions FILE] [--settings FILE] [--arcade-start] [--service] [--assets FOLDER]" \
	" [--dump FRAME ... --dump-dir DIR] [--video-hashes FILE] [--wide off|16:9|20:9|16:10] [--wide-check]" \
	" [--video-dump FRAME ... --video-dir DIR] [--lan-name NAME] [--lan-hashes FILE] [--real-time]\n"
#define DUMPS_MAX 64
#define HELD_MOST 3600    /* frames a LAN game may hold for the others before the run gives up: a minute */
#define MAX_ACTIONS 4096

/* the actions file's own, beside the menus' (console.h's ACTION_* are the menus') */
#define ACTION_PAUSE    (1u << 29)
#define ACTION_QUIT     (1u << 30)
#define ACTION_RESTART  (1u << 31)
#define ACTION_COIN     (1u << 28)
#define ACTION_IGNORED  (1u << 27)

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
static bool paused;
static int pause_choice;
static uint8_t held[CONSOLE_PLAYERS];
static uint8_t script_players[CONSOLE_PLAYERS];    /* the board's inputs as the script left them */
static bool wide_check;    /* --wide-check: each frame, WIDE's sides against their map */
static int wide_setting = -1;    /* --wide: WIDE_*, over the settings file's */
static uint64_t frames_before;    /* the run's frames before a LAN game's board reset */
static FILE *lan_hashes;          /* --lan-hashes */
static bool lan_given;            /* a LAN frame's controls on the board: its hash after the frame */
static bool real_time;            /* --real-time */

/* The run's frame: the board's, with those before a LAN game's board reset */
static uint64_t run_frame(void)
{
	return frames_before + ssriders_board.frame;
}

static uint64_t milliseconds(void)
{
#ifdef _WIN32
	return GetTickCount64();
#else
	struct timespec now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return (uint64_t)now.tv_sec * 1000u + (uint64_t)now.tv_nsec / 1000000u;
#endif
}

/* Each call waits for its sixtieth of a second (--real-time, and a LAN game's hold) */
static void keep_pace(void)
{
	static uint64_t next_frame;    /* (in 60ths of a millisecond, the frames' own) */
	const uint64_t now = milliseconds() * 60u;

	next_frame += 1000u;
	if (now > next_frame + 15000u)
		next_frame = now;    /* (far behind: start over) */
	if (next_frame > now)
	{
		const uint64_t wait = (next_frame - now) / 60u;

#ifdef _WIN32
		Sleep((DWORD)wait);
#else
		const struct timespec rest = { (time_t)(wait / 1000u), (long)(wait % 1000u) * 1000000L };

		nanosleep(&rest, NULL);
#endif
	}
}

static struct
{
	uint64_t frame;
	uint32_t action;
	int player;
	bool own;    /* (a player given: that player's stick and buttons, not the menus' keys) */
} actions[MAX_ACTIONS];
static size_t action_count;

static const char *load_actions(const char *path)
{
	static const char *const names[ACTIONS] = { "up", "down", "left", "right", "accept", "back", "start" };
	char line[256], name[32];
	unsigned long long frame;
	int player;
	FILE *input = fopen(path, "r");

	if (!input)
		return "The actions file cannot be read.";
	while (fgets(line, sizeof(line), input) && action_count < MAX_ACTIONS)
	{
		int action, read;

		if (line[0] == '#' || (read = sscanf(line, "%llu %31s %d", &frame, name, &player)) < 2)
			continue;
		actions[action_count].frame = frame;
		if (strcmp(name, "pause") == 0)
			actions[action_count].action = ACTION_PAUSE;
		else if (strcmp(name, "quit") == 0)
			actions[action_count].action = ACTION_QUIT;
		else if (strcmp(name, "restart") == 0)
			actions[action_count].action = ACTION_RESTART;
		else if (strcmp(name, "coin") == 0)
			actions[action_count].action = ACTION_COIN;
		else if (strcmp(name, "ignored") == 0)
			actions[action_count].action = ACTION_IGNORED;
		else
		{
			for (action = 0; action < ACTIONS && strcmp(name, names[action]) != 0; action++)
				;
			if (action == ACTIONS)
			{
				fclose(input);
				return "An action is not one of up, down, left, right, accept, back, start, pause,"
				       " quit, restart, coin, ignored.";
			}
			actions[action_count].action = ACTION_BIT(action);
		}
		actions[action_count].player = (read == 3 && player >= 1 && player <= CONSOLE_PLAYERS) ? player - 1 : 0;
		actions[action_count].own = (read == 3);
		action_count++;
	}
	fclose(input);
	return NULL;
}

/* The board's players as pressed bits, the --actions of this frame merged into them, and the menus' actions of it
   apart: the console puts them on the board for the next frame (its coin switches always open, so the script's coins
   and the actions' coins do nothing here but console_coin) */
static void console_inputs(void)
{
	uint8_t starts = 0;
	uint32_t menu_actions = 0;

	for (int player = 0; player < CONSOLE_PLAYERS; player++)
		held[player] = (uint8_t)(~ssriders_board.players[player] & 0x3Fu);
	for (size_t index = 0; index < action_count; index++)
	{
		if (actions[index].frame != run_frame())
			continue;
		if (actions[index].action == ACTION_PAUSE)
		{
			if (console_start_pauses(actions[index].player))
			{
				paused = true;
				pause_choice = CONSOLE_PAUSE_CONTINUE;
			}
			continue;
		}
		if (actions[index].action == ACTION_COIN)
		{
			console_coin(actions[index].player);
			continue;
		}
		if (actions[index].action == ACTION_QUIT || actions[index].action == ACTION_RESTART)
		{
			if (console_can_pause())
			{
				if (actions[index].action == ACTION_QUIT)
					console_quit_game();
				else
					console_restart_game();
			}
			paused = false;
			continue;
		}
		if (actions[index].action == ACTION_IGNORED)
			continue;
		if (actions[index].action == ACTION_BIT(ACTION_START))
		{
			starts |= (uint8_t)(1u << actions[index].player);
			if (actions[index].own)
				continue;    /* (that player's START: the console takes it as his) */
		}
		else if (actions[index].own)
		{
			/* (the player's own stick and buttons, pressed for this frame) */
			static const uint8_t controls[ACTIONS] = {
				SSRIDERS_UP, SSRIDERS_DOWN, SSRIDERS_LEFT, SSRIDERS_RIGHT,
				SSRIDERS_BUTTON1, SSRIDERS_BUTTON2, 0
			};

			for (int action = 0; action < ACTIONS; action++)
				if (actions[index].action == ACTION_BIT(action))
					held[actions[index].player] |= controls[action];
			continue;
		}
		menu_actions |= actions[index].action;
	}
	console_actions(menu_actions);
	console_controls(held, starts);
}

/* The pause: its picture over the frames, the line moving with up and down and accept picking it. A run cannot hold
   the game (the window's pause does), so it goes on underneath with nothing pressed; what was held over the pause is
   no new press after it (console_controls_held) */
static void pause_inputs(void)
{
	uint32_t menu_actions = 0;

	for (int player = 0; player < CONSOLE_PLAYERS; player++)
		ssriders_board.players[player] = 0xFF;
	for (size_t index = 0; index < action_count; index++)
	{
		if (actions[index].frame != run_frame())
			continue;
		if (actions[index].action == ACTION_BIT(ACTION_UP))
		{
			if (pause_choice > 0)
				pause_choice--;
			continue;
		}
		if (actions[index].action == ACTION_BIT(ACTION_DOWN))
		{
			if (pause_choice < CONSOLE_PAUSE_ITEMS - 1)
				pause_choice++;
			continue;
		}
		if (actions[index].action == ACTION_BIT(ACTION_ACCEPT))
		{
			if (pause_choice == CONSOLE_PAUSE_RESTART)
				console_restart_game();
			else if (pause_choice == CONSOLE_PAUSE_QUIT)
				console_quit_game();
			else
				console_controls_held(held);
			paused = false;
			continue;
		}
		if (actions[index].action == ACTION_QUIT)
		{
			console_quit_game();
			paused = false;
			continue;
		}
		if (actions[index].action == ACTION_RESTART)
		{
			console_restart_game();
			paused = false;
			continue;
		}
		menu_actions |= actions[index].action;
	}
	if (menu_actions)
		console_actions(menu_actions);
}

/* A LAN game's frame: this device's player's controls (the script's player 1 and this frame's actions) and START go to
   the network, and every device's come back onto the board (console_lan_frame); till they have come, the game holds,
   at its frames' pace */
static void lan_inputs(void)
{
	static const uint8_t controls[ACTIONS] = {
		SSRIDERS_UP, SSRIDERS_DOWN, SSRIDERS_LEFT, SSRIDERS_RIGHT, SSRIDERS_BUTTON1, SSRIDERS_BUTTON2, 0
	};
	uint8_t own = (uint8_t)(~ssriders_board.players[0] & 0x3Fu);
	bool start = false;

	for (size_t index = 0; index < action_count; index++)
	{
		if (actions[index].frame != run_frame())
			continue;
		if (actions[index].action == ACTION_QUIT)
		{
			console_lan_quit();
			return;
		}
		if (actions[index].action == ACTION_BIT(ACTION_START))
			start = true;
		for (int action = 0; action < ACTIONS; action++)
			if (actions[index].action == ACTION_BIT(action))
				own |= controls[action];
	}
	for (int held_frames = 0; !console_lan_frame(own, start); held_frames++)
	{
		if (held_frames >= HELD_MOST)
		{
			fprintf(stderr, "The LAN game held for a minute at frame %" PRIu64 "\n", run_frame());
			exit(1);
		}
		keep_pace();
	}
}

/* The console's own picture over the frame the video drew */
static void console_draw(void)
{
	console_picture picture = { frame_drawn.pixels, SSRIDERS_VIDEO_WIDTH, 0, 0 };

	console_overlay(&picture);
	if (paused)
		console_pause_overlay(&picture, pause_choice);
}

/* The board's memories into dump_dir, a file each, as kref --dump writes them */
static void dump_memories(void)
{
	uint8_t work_ram[SSRIDERS_WORK_RAM_SIZE];
	const struct
	{
		const char *name;
		const void *data;
		size_t size;
	} memories[] = {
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

		snprintf(path, sizeof(path), "%s/%" PRIu64 "_%s.bin", dump_dir, run_frame(), memories[index].name);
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

/* The picture shown as a 24-bit BMP into video_dir, as kref --video-dump writes it (its rows from the bottom): the
   board's frame, or WIDE's wider one with the console's own picture over it */
static void write_bmp(void)
{
	const uint32_t *pixels = frame_drawn.pixels;
	int width = SSRIDERS_VIDEO_WIDTH, stride = SSRIDERS_VIDEO_WIDTH;
	uint8_t header[54] = { 'B', 'M' };
	char path[1024];
	FILE *file;

#ifdef SSRIDERS_VIDEO_MAX_WIDTH    /* (the video's WIDE: ssriders/video.h) */
	static uint32_t wide_pixels[SSRIDERS_VIDEO_MAX_WIDTH * SSRIDERS_VIDEO_HEIGHT];
	int wide_width;
	const uint32_t *wide = ssriders_video_wide_frame(&wide_width);

	if (wide_width > SSRIDERS_VIDEO_WIDTH)
	{
		const int left = ssriders_video_wide_left();
		console_picture picture = { wide_pixels, SSRIDERS_VIDEO_MAX_WIDTH, left,
			wide_width - SSRIDERS_VIDEO_WIDTH - left };

		for (int y = 0; y < SSRIDERS_VIDEO_HEIGHT; y++)
			memcpy(&wide_pixels[y * SSRIDERS_VIDEO_MAX_WIDTH], &wide[y * SSRIDERS_VIDEO_MAX_WIDTH],
				(size_t)wide_width * sizeof(wide_pixels[0]));
		console_overlay(&picture);
		if (paused)
			console_pause_overlay(&picture, pause_choice);
		pixels = wide_pixels;
		width = wide_width;
		stride = SSRIDERS_VIDEO_MAX_WIDTH;
	}
#endif
	{
		const uint32_t row = (uint32_t)(width * 3 + 3) & ~3u;

		for (int byte = 0; byte < 4; byte++)
		{
			header[2 + byte] = (uint8_t)((54u + row * SSRIDERS_VIDEO_HEIGHT) >> (8 * byte));
			header[10 + byte] = (uint8_t)(54u >> (8 * byte));
			header[14 + byte] = (uint8_t)(40u >> (8 * byte));
			header[18 + byte] = (uint8_t)((uint32_t)width >> (8 * byte));
			header[22 + byte] = (uint8_t)((uint32_t)SSRIDERS_VIDEO_HEIGHT >> (8 * byte));
		}
		header[26] = 1;
		header[28] = 24;
		snprintf(path, sizeof(path), "%s/frame_%" PRIu64 ".bmp", video_dir, run_frame());
		file = fopen(path, "wb");
		if (!file)
		{
			fprintf(stderr, "%s: cannot be written\n", path);
			exit(1);
		}
		fwrite(header, 1, sizeof(header), file);
		for (int y = SSRIDERS_VIDEO_HEIGHT - 1; y >= 0; y--)
		{
			for (int x = 0; x < width; x++)
			{
				const uint32_t pixel = pixels[y * stride + x];

				fputc((int)(pixel & 0xFFu), file);
				fputc((int)((pixel >> 8) & 0xFFu), file);
				fputc((int)((pixel >> 16) & 0xFFu), file);
			}
			for (uint32_t pad = (uint32_t)width * 3u; pad < row; pad++)
				fputc(0, file);
		}
		fclose(file);
	}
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
	/* (a LAN game's hash: the state after the frame run with the network's controls) */
	if (lan_given && lan_hashes)
	{
		fprintf(lan_hashes, "%" PRIu32 " %016" PRIx64 "\n", console_lan_frame_number(), ssriders_state_hash());
		fflush(lan_hashes);
	}
	lan_given = false;
	/* the controls change when the VBLANK starts, then the frame's state is taken */
	/* (the script's controls are kept apart from what the console put on the board over them) */
	memcpy(ssriders_board.players, script_players, sizeof(script_players));
	if (script)
		ssriders_script_apply(script, run_frame());
	memcpy(script_players, ssriders_board.players, sizeof(script_players));
	if (console_lan_playing())
	{
		lan_inputs();
		lan_given = console_lan_playing();
	}
	else if (paused)
		pause_inputs();
	else
		console_inputs();
	console_wide_frame();    /* (WIDE: from the next frame drawn) */
	if (wide_check)
	{
		char text[512];

		if (console_wide_check(text, sizeof(text)))
			printf("frame %" PRIu64 ": WIDE's sides not their map's: %s\n", run_frame(), text);
		if (console_wide_spawn_check(text, sizeof(text)))
			printf("frame %" PRIu64 ": put in in WIDE's sides' sight: %s\n", run_frame(), text);
		if (console_wide_gone_check(text, sizeof(text)))
			printf("frame %" PRIu64 ": gone in sight: %s\n", run_frame(), text);
	}
	game_end_frame();
	if (hashes)
		fprintf(hashes, "%" PRIu64 " %016" PRIx64 "\n", run_frame(), ssriders_state_hash());
	if (sound_hashes)
		fprintf(sound_hashes, "%" PRIu64 " %016" PRIx64 " %016" PRIx64 "\n", run_frame(),
			ssriders_sound_samples_hash(), ssriders_sound_state_hash());
	if (video_hashes || video_dump_count)
	{
		console_draw();
		if (video_hashes)
			fprintf(video_hashes, "%" PRIu64 " %016" PRIx64 "\n", run_frame(), ssriders_video_hash(&frame_drawn));
	}
	for (int index = 0; index < video_dump_count; index++)
		if (video_dumps[index] == run_frame())
		{
			write_bmp();
			break;
		}
	for (int index = 0; index < dump_count; index++)
		if (dumps[index] == run_frame())
		{
			dump_memories();
			break;
		}
	if (console_settings.changed)
	{
		if (!console_lan_playing())    /* (a LAN game's are the host's: none saved) */
			console_settings_save();
		console_settings.changed = false;
	}
	if (console_lan_reset_wanted() || console_quit_requested() || run_frame() >= frames_wanted)
		program_stop();
	else if (real_time)
		keep_pace();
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

int main(int argc, char **argv)
{
	const char *hashes_path = NULL, *sound_hashes_path = NULL, *script_path = NULL, *video_hashes_path = NULL;
	const char *lan_hashes_path = NULL, *lan_name = NULL;
	const char *assets = "assets", *problem;
	bool frames_given = false, service = false;
	bool menus = true;    /* (--arcade-start: none) */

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
		else if (strcmp(argv[index], "--service") == 0)
			service = true;
		else if (strcmp(argv[index], "--arcade-start") == 0)
		{
			console_arcade_test();
			menus = false;
		}
		else if (strcmp(argv[index], "--settings") == 0 && index + 1 < argc)
			console_settings_open(argv[++index]);
		else if (strcmp(argv[index], "--wide") == 0 && index + 1 < argc)
		{
			const char *name = argv[++index];    /* (OPTIONS > VIDEO > WIDE, as ssriders.ini names it) */

			for (wide_setting = 0; wide_setting < WIDE_KINDS && strcmp(name, console_wide_names[wide_setting]) != 0;)
				wide_setting++;
			if (wide_setting == WIDE_KINDS)
			{
				fprintf(stderr, USAGE);
				return 1;
			}
		}
		else if (strcmp(argv[index], "--wide-check") == 0)
			wide_check = true;
		else if (strcmp(argv[index], "--actions") == 0 && index + 1 < argc)
		{
			const char *load_problem = load_actions(argv[++index]);

			if (load_problem)
			{
				fprintf(stderr, "%s\n", load_problem);
				return 1;
			}
		}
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
		else if (strcmp(argv[index], "--lan-name") == 0 && index + 1 < argc)
			lan_name = argv[++index];
		else if (strcmp(argv[index], "--lan-hashes") == 0 && index + 1 < argc)
			lan_hashes_path = argv[++index];
		else if (strcmp(argv[index], "--real-time") == 0)
			real_time = true;
		else
		{
			fprintf(stderr, USAGE);
			return 1;
		}
	}
	if ((problem = game_load(assets)) != NULL)
	{
		fprintf(stderr, "The game's assets in %s cannot be read: %s\n", assets, problem);
		return 1;
	}
	if ((problem = game_reset(service, menus || sound_hashes_path != NULL)) != NULL)
	{
		fprintf(stderr, "The game does not start: %s\n", problem);
		return 1;
	}
	{
		/* (the console's letters and its splash, in the folder of the executable) */
		char folder[1024];
		const char *slash = strrchr(argv[0], '/'), *backslash = strrchr(argv[0], '\\');
		const char *last = slash > backslash ? slash : backslash;

		snprintf(folder, sizeof(folder), "%.*s", last ? (int)(last - argv[0] + 1) : 0, argv[0]);
		if (!console_attach(folder))
			fprintf(stderr, "%s: chevimanports.bmp is missing beside the executable\n", folder);
	}
	if (wide_setting >= 0)
		console_settings.wide = wide_setting;
	if (lan_name)
		snprintf(console_settings.name, sizeof(console_settings.name), "%s", lan_name);
	if (lan_hashes_path)
		lan_hashes = open_output(lan_hashes_path);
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
	memcpy(script_players, ssriders_board.players, sizeof(script_players));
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
	while (console_lan_reset_wanted() && !console_quit_requested() && run_frame() < frames_wanted)
	{
		/* (MULTIPLAYER's game: the board reset, the console as at power-on with the host's settings, the program from
		   its start, on every device alike) */
		frames_before += ssriders_board.frame;
		if ((problem = game_reset(false, menus || sound_hashes_path != NULL)) != NULL)
		{
			fprintf(stderr, "The game does not start: %s\n", problem);
			return 1;
		}
		if (video_hashes || video_dump_count)
			ssriders_video_reset();
		console_lan_begin();
		program_run();
	}

	if (lan_hashes)
		fclose(lan_hashes);
	if (hashes)
		fclose(hashes);
	if (sound_hashes)
		fclose(sound_hashes);
	if (video_hashes)
		fclose(video_hashes);
	if (script)
		ssriders_script_free(script);
	{
		char text[256];

		console_describe(text, sizeof(text));
		printf("the console stands at: %s\n", text);
	}
	printf("frames:            %" PRIu64 "\n", frames_before + program_frames());
	printf("interrupts taken:  %u\n", (unsigned)program_interrupts());
	printf("started again:     %u\n", (unsigned)program_restarts());
	printf("sound commands:    %u\n", (unsigned)ssriders_board.sound_irqs);
	printf("watchdog resets:   %u\n", (unsigned)ssriders_board.watchdog_resets);
	printf("unmapped reads:    %u\n", (unsigned)ssriders_board.unmapped);
	printf("unknown 053990:    %u\n", (unsigned)ssriders_board.protection_unknown);
	return 0;
}
