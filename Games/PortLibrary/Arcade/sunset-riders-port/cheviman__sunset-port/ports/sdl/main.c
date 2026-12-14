/**
 *    Name:        main.c
 *    Description: the game in a window: SDL shows its screen, plays its sound, reads the controls and keeps the
 *                 pace, around the same game and board the headless runs check
 *    Version:     0.4.0
 *    Created:     08-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: ssriders [--script FILE [--fast]] [--hashes FILE] [--video-hashes FILE] [--sound-hashes FILE]
 *                    [--service] [--assets FOLDER or PACK] [--game ROMSET] [--write-pack FILE] [--eeprom FILE]
 *           ssriders --prepare --game ROMSET
 *
 *    Sunset Riders Arcade, the arcade game as it is (runtime/src/game.c and the program): this file only wraps it,
 *    as tmnt-port's window does. When each frame is done the port reads the keyboard and the game controllers into
 *    the board's inputs for the next one, closes the frame's sound and queues it, puts the frame in the window, and
 *    waits for the frame's time (the board's 59.185 a second) to pass. The console version (SSRIDERS_CONSOLE,
 *    console/) is not built yet: where it comes in is marked.
 *
 *    The game's data is its assets (game/assets.h): --assets (a folder, or a pack: ssriders.assets), or the pack
 *    beside the executable (beside the .app on macOS) or in the folder of what the game keeps (beside the executable
 *    on Windows, the user's own folder for it elsewhere: saves_folder), or the folder 'assets' beside the
 *    executable, up to three folders above it, or in the current folder. Where there is none, the first run makes
 *    the pack from the player's ROM set (first_run.c): the one --game names, else ssriders.zip, ssriders.7z or rom/
 *    beside the game or in that folder, or a set dropped on its window. A pack of another version of the game is
 *    made again. --write-pack writes the pack of the assets loaded (for the devices) and stops. --prepare makes that
 *    pack from --game's set with no window and stops (RecompLauncher's setup step: docs/package/recomplauncher.json).
 *    Started by RecompLauncher, all the game writes goes in the folder the launcher gives it (RECOMPLAUNCHER_DATA).
 *
 *    The EEPROM, the arcade's settings and high scores, is kept between sessions in ssriders.nv, in the folder of what
 *    the game keeps: read before the game starts (the factory's, from the assets, while there is none) and written
 *    once the program has left it alone for a second, at the pause and at the game's end. A --script's run neither
 *    reads nor writes it (it must be the headless's), unless --eeprom names the file it is kept in.
 *
 *    --script plays a control script (ssriders/script.h) instead of the keyboard, to its end; --fast runs it without
 *    waiting for the frames' time. --hashes, --video-hashes and --sound-hashes write for each frame the hashes kref
 *    writes, so a run in the window compares with the reference frame by frame. --service holds the test switch all
 *    along (from the start: the board then resets its EEPROM).
 *
 *    Controls (the cabinet has four players, each with a joystick, a shoot and a jump button, a coin slot and a
 *    service button, and no start buttons), the defaults of controls.ini (controls.c, in the folder of what the
 *    game keeps):
 *      arrows                         move (player 1; 2: R F D G, 3: I J K L, 4: the keypad)
 *      Z or left Ctrl                 shoot          X or left Alt     jump
 *      5, 6, 7, 8                     coins 1-4      9                 service 1
 *      F2                             the test switch (held: the test mode's menu)
 *      Escape                         quit           F11 or Alt+Enter  full screen
 *      F3                             smooth or sharp pixels
 *      F4                             integer scale: every pixel of the game's the same size
 *    Game controllers, players 1 to 4 in the order they are plugged: the pad or the left stick moves, A shoots,
 *    B jumps, Back is the coin.
 */
#include "assets_pack.h"
#include "controls.h"
#include "first_run.h"

#include "game/data.h"
#include "game/game.h"
#include "ssriders/machine.h"
#include "ssriders/program.h"
#include "ssriders/script.h"
#include "ssriders/sound_board.h"
#include "ssriders/video.h"

#ifdef SSRIDERS_CONSOLE
#include "console.h"
#endif
#ifdef SSRIDERS_TOUCH
#include "touch.h"         /* (a touch screen: player 1's controls) */
#endif

#include "port_sdl.h"           /* SDL 3; or its names over a device's own SDL 2 (sdl2_layer.h) */
#ifndef SSRIDERS_SDL2_LAYER
#include <SDL3/SDL_main.h> /* (the program's start as each platform has it: WinMain, Android's activity) */
#endif
#if defined(SDL_PLATFORM_MACOS) && defined(SSRIDERS_CONSOLE)
#include <objc/message.h>  /* (mac_full_screen: the window's NSWindow) */
#include <objc/runtime.h>
#endif

#ifdef __SWITCH__
#include <switch.h>        /* romfsInit: the game's own files, its .nsp's or .nro's */
#include <sys/stat.h>
#endif
#if !defined(_WIN32) && !defined(SSRIDERS_HANDHELD)
#include <unistd.h>        /* (isatty: a computer's log, open_log) */
#endif

#include <inttypes.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef SSRIDERS_CONSOLE
#define TITLE               "Sunset Riders Most Wanted Edition"
#define FILE_NAME           "ssriders"
#define SETTINGS_FILE       "ssriders.ini"          /* (the console's settings: console_settings_open, _save) */
#else
#define TITLE               "Sunset Riders Arcade"
#define FILE_NAME           "ssriders-arcade"
#endif
#ifdef __SWITCH__
#define SWITCH_FOLDER       "sdmc:/switch/" FILE_NAME    /* the game's folder on the SD card: its settings, its log */
#endif
#define PREF_NAME           "Sunset Riders"             /* (SDL_GetPrefPath's folder) */
#define CONTROLS_FILE       "controls.ini"              /* (each player's keys and buttons: controls.c) */
#define MAPPINGS_FILE       "gamecontrollerdb.txt"      /* more game controllers for SDL (SDL_GameControllerDB's) */
#define EEPROM_FILE         "ssriders.nv"               /* the EEPROM kept between sessions (both games') */
#define EEPROM_QUIET_FRAMES 60                          /* unchanged this long before it is written: a second */
#define LOG_RUNS            3                           /* the runs whose logs are kept: .log, .1.log, .2.log */
#define PREPARE_WRONG_SET   2                           /* --prepare's end when no pack came out of the set */
#define PREPARE_NO_SET      3                           /* --prepare's end with no --game and no pack */
#define PLAYERS             CONTROL_PLAYERS
#define WINDOW_SCALE        3
#define STICK_DEAD_ZONE     8000
#define QUEUE_FRAMES_MAX    6          /* sound queued beyond this many frames is dropped */
/* the board's refresh: 6 MHz pixels, 384 a line, 264 lines */
#define FRAME_RATE_NUMERATOR    6000000u
#define FRAME_RATE_DENOMINATOR  (384u * 264u)

#define USAGE "Usage: ssriders [--script FILE [--fast]] [--hashes FILE] [--video-hashes FILE] [--sound-hashes FILE]" \
	" [--service] [--assets FOLDER or PACK] [--game ROMSET] [--write-pack FILE] [--eeprom FILE]; ssriders --prepare" \
	" --game ROMSET"

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static SDL_AudioStream *audio;     /* the sound's stream, on the default device (open_audio) */
static SDL_Gamepad *controllers[PLAYERS];
#ifndef SSRIDERS_CONSOLE
static bool smooth;                  /* F3: the picture as SDL softens it */
static bool integer_scale;           /* F4: the picture a whole number of times its pixels */
#endif
static uint64_t next_frame;          /* performance counter value the next frame waits for */
static bool vsync_on;                /* the renderer shows each frame at the screen's refresh (apply_vsync) */
static ssriders_script *script;
#ifdef SSRIDERS_CONSOLE
static uint8_t script_players[CONTROL_PLAYERS];    /* the board's inputs as the script left them */
#endif
static uint64_t script_frames;
static bool fast;
static bool service_held;            /* --service: the test switch on all along */
#ifdef SSRIDERS_CONSOLE
static bool pause_requested;         /* Escape, a controller's Back or START: the pause (run_pause) */
static uint32_t actions_pressed;     /* the menu's actions the keys and buttons pressed since the last frame */
static bool starts_held[CONTROL_PLAYERS];    /* CONTROL_START held at the last look: only a new press counts */
#define FAST_FORWARD_SHOWN  8u       /* a frame in eight shown while the console runs fast */
#endif
static FILE *hashes;
static FILE *video_hashes;
static FILE *sound_hashes;
static const char *rom_set_option;   /* --game */
static ssriders_frame frame_drawn;   /* the frame the video drew when VBLANK started */

/* ---- the pixels: sharp, smooth ("sharp bilinear": a whole number of times with sharp pixels into 'scaled',
   then that softened the rest of the way, so only the pixels' edges blend), plain bilinear, or CRT (a
   multiplying overlay on smooth pixels, the size the picture is shown at), as tmnt-port's ---- */

#define CRT_SCANLINE_DARK  0.45    /* how much the scanlines' edges darken (their middles keep it all) */
#define CRT_MASK           0.80    /* the other two channels in a phosphor column */
#define CRT_VIGNETTE       0.18    /* how much the corners darken */

static SDL_Texture *scaled;
static int scaled_times;
static SDL_Texture *crt_overlay;
static int crt_width, crt_height;

/* For each pixel of the shown picture: its game row's scanline (bright in the middle, dark at the edges),
   the column's phosphor (red, green, blue in turn), and the vignette toward the edges */
static void make_crt_overlay(int width, int height)
{
	uint32_t *pixels;
	int pitch = 0;

	if (crt_overlay && crt_width == width && crt_height == height)
		return;
	if (crt_overlay)
		SDL_DestroyTexture(crt_overlay);
	crt_overlay = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, width, height);
	crt_width = width;
	crt_height = height;
	if (!crt_overlay || !SDL_LockTexture(crt_overlay, NULL, (void **)&pixels, &pitch))
		return;
	for (int y = 0; y < height; y++)
	{
		const double row = (y + 0.5) * SSRIDERS_VIDEO_HEIGHT / height;
		const double scan = 1.0 - CRT_SCANLINE_DARK * (1.0 - sin(3.14159265358979 * (row - floor(row))));
		const double dy = (2.0 * y / height - 1.0);

		for (int x = 0; x < width; x++)
		{
			const double dx = (2.0 * x / width - 1.0);
			const double light = scan * (1.0 - CRT_VIGNETTE * (dx * dx * dy * dy));
			const int phosphor = x % 3;
			const int red = (int)(255.0 * light * (phosphor == 0 ? 1.0 : CRT_MASK));
			const int green = (int)(255.0 * light * (phosphor == 1 ? 1.0 : CRT_MASK));
			const int blue = (int)(255.0 * light * (phosphor == 2 ? 1.0 : CRT_MASK));

			pixels[y * (pitch / 4) + x] = 0xFF000000u | (uint32_t)red << 16 | (uint32_t)green << 8 | (uint32_t)blue;
		}
	}
	SDL_UnlockTexture(crt_overlay);
	SDL_SetTextureBlendMode(crt_overlay, SDL_BLENDMODE_MOD);
}

/* The kind of pixels shown (0 sharp, 1 smooth, 2 bilinear, 3 CRT): the console's OPTIONS; the arcade's F3, sharp
   or plain bilinear (the picture as SDL scales it) */
static int pixels_kind(void)
{
#ifdef SSRIDERS_CONSOLE
	return console_settings.pixels;
#else
	return smooth ? 2 : 0;
#endif
}

static bool integer_scale_on(void)
{
#ifdef SSRIDERS_CONSOLE
	return console_settings.integer_scale;
#else
	return integer_scale;
#endif
}

/* ---- the picture ---- */

/* A frame a whole frame's time behind the game's pace (a screen a little slower than the board's 59.19 a second, or
   the machine busy) is not shown, so that it does not wait for the screen's refresh: the game, and its sound, keep
   their pace (as tmnt-port's; every frame is still drawn) */
static bool frame_behind(void)
{
	return vsync_on && SDL_GetPerformanceCounter()
		> next_frame + SDL_GetPerformanceFrequency() * FRAME_RATE_DENOMINATOR / FRAME_RATE_NUMERATOR;
}

#ifdef SDL_PLATFORM_IOS
/* ---- iOS and iPadOS ---- */

static bool ios_background;    /* the app gone to the background (ios_app_events): nothing drawn there */

/* The app's Documents folder, which the Files app shows as the app's own (Info.plist's UIFileSharingEnabled and
   LSSupportsOpeningDocumentsInPlace): the device's folder, where the player puts the ROM set, and the folder of what
   the game keeps and of its log. HOME is the app's own container on iOS. The caller frees it (SDL_free) */
static char *ios_documents(void)
{
	const char *home = getenv("HOME");
	const size_t length = (home ? strlen(home) : 0) + sizeof("/Documents/");
	char *folder = SDL_malloc(length);

	if (folder)
		snprintf(folder, length, "%s/Documents/", home ? home : "");
	return folder;
}

/* The app going to the background and coming back, as SDL sends them (an event watch: at once, before the frame's
   events are read, as iOS may give the app no more time): from SDL_EVENT_WILL_ENTER_BACKGROUND to
   SDL_EVENT_DID_ENTER_FOREGROUND nothing is drawn (present), an app's GPU work being refused there */
static bool ios_app_events(void *data, SDL_Event *event)
{
	(void)data;
	if (event->type == SDL_EVENT_WILL_ENTER_BACKGROUND)
		ios_background = true;
	else if (event->type == SDL_EVENT_DID_ENTER_FOREGROUND)
		ios_background = false;
	return true;
}

/* The width of each of the screen's sides the notch or the Dynamic Island takes in landscape (the window's safe area,
   SDL's: the larger of its left and right), in the renderer's pixels for a screen 'out_width' of them wide: the
   picture stays between them (present). 0 where none is known */
static int ios_side_inset(int out_width)
{
	SDL_Rect safe;
	int points = 0, points_high = 0;

	if (!window || !SDL_GetWindowSize(window, &points, &points_high) || points <= 0
		|| !SDL_GetWindowSafeArea(window, &safe))
		return 0;
	return (int)(SDL_max(safe.x, points - (safe.x + safe.w)) * (double)out_width / points + 0.5);
}
#endif

#ifdef SSRIDERS_CONSOLE
/* The console's picture: a row's length, and the columns shown. OPTIONS > VIDEO > WIDE (console/wide.c, the video's
   wide frame) widens it by the setting's columns a side; the menus and the screens WIDE leaves alone are centred in
   it, so the picture's size does not jump */
#ifdef SSRIDERS_VIDEO_MAX_WIDTH
#define PICTURE_STRIDE  SSRIDERS_VIDEO_MAX_WIDTH
#else
#define PICTURE_STRIDE  SSRIDERS_VIDEO_WIDTH
#endif

static int view_width(void)
{
#ifdef SSRIDERS_VIDEO_MAX_WIDTH
	static const int sides[WIDE_KINDS] = { 0, 55, 105, 35 };    /* (console/wide.c's k_sides) */

	return SSRIDERS_VIDEO_WIDTH + 2 * sides[console_wide_in_effect()];
#else
	return SSRIDERS_VIDEO_WIDTH;
#endif
}
#define SHOWN_WIDTH     view_width()
#else
#define SHOWN_WIDTH     SSRIDERS_VIDEO_WIDTH
#endif

/* The picture in the window, as large as it fits with its proportions (INTEGER SCALE: a whole number of times) */
static void present(void)
{
	const int kind = pixels_kind();
	int out_width = 0, out_height = 0;
	double scale;
	SDL_Rect frame;
	SDL_FRect to;    /* ('frame' as SDL draws with it) */

#ifdef SDL_PLATFORM_IOS
	if (ios_background)
		return;    /* (the app in the background: iOS refuses its GPU work there) */
#endif
	SDL_GetRenderOutputSize(renderer, &out_width, &out_height);
	scale = SDL_min((double)out_width / SHOWN_WIDTH, (double)out_height / SSRIDERS_VIDEO_HEIGHT);
#ifdef SDL_PLATFORM_IOS
	{
		/* (the picture between those sides: as wide as fits there) */
		const int room = out_width - 2 * ios_side_inset(out_width);

		if (room > 0)
			scale = SDL_min(scale, (double)room / SHOWN_WIDTH);
	}
#endif
	if (integer_scale_on() && scale >= 1.0)
		scale = floor(scale);
	frame.w = (int)(SHOWN_WIDTH * scale);
	frame.h = (int)(SSRIDERS_VIDEO_HEIGHT * scale);
	frame.x = (out_width - frame.w) / 2;
	frame.y = (out_height - frame.h) / 2;
#ifdef SSRIDERS_TOUCH
	touch_layout(out_width, out_height, &frame);    /* (a tall screen: the picture at the top, the controls under it) */
#endif
	SDL_RectToFRect(&frame, &to);
	SDL_SetTextureScaleMode(texture, kind == 2 ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);
	if (kind == 1 || kind == 3)
	{
		const int times = SDL_max(1, (int)scale);
		const SDL_FRect whole = { 0.0f, 0.0f, (float)(SHOWN_WIDTH * times),
			(float)(SSRIDERS_VIDEO_HEIGHT * times) };

		if (!scaled || scaled_times != times)
		{
			if (scaled)
				SDL_DestroyTexture(scaled);
			scaled = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET,
				SHOWN_WIDTH * times, SSRIDERS_VIDEO_HEIGHT * times);
			if (scaled)
			{
				SDL_SetTextureScaleMode(scaled, SDL_SCALEMODE_LINEAR);
				/* (the picture as it is: SDL 3 blends a texture with an alpha channel unless told not to) */
				SDL_SetTextureBlendMode(scaled, SDL_BLENDMODE_NONE);
			}
			scaled_times = times;
		}
		if (scaled)
		{
			SDL_SetRenderTarget(renderer, scaled);
			SDL_RenderTexture(renderer, texture, NULL, &whole);
			SDL_SetRenderTarget(renderer, NULL);
			SDL_RenderClear(renderer);
			SDL_RenderTexture(renderer, scaled, &whole, &to);
		}
		else
			SDL_RenderTexture(renderer, texture, NULL, &to);
		if (kind == 3)
		{
			make_crt_overlay(frame.w, frame.h);
			if (crt_overlay)
				SDL_RenderTexture(renderer, crt_overlay, NULL, &to);
		}
	}
	else
		SDL_RenderTexture(renderer, texture, NULL, &to);
#ifdef SSRIDERS_TOUCH
	touch_draw(renderer, out_width, out_height);
#endif
	if (!frame_behind())
		SDL_RenderPresent(renderer);
}

#ifdef SSRIDERS_CONSOLE
static void apply_settings(void);

/* ---- the CONTROLS page's keys and buttons: Kenney's Input Prompts Pixel (CC0, ports/sdl/prompts), 16 x 16 tiles,
   as OutRunners' ---- */

typedef struct
{
	int what;      /* an SDL_Scancode or an SDL_GamepadButton */
	uint8_t row, column, tiles;    /* where in the sheet, and how many tiles wide */
	uint8_t over;  /* a tile of the same row drawn over it (the rest of PlayStation's symbols), or 0 */
} prompt;

#ifndef SSRIDERS_DEVICE_CONTROLS    /* (a device's page has no keys) */
static const prompt key_prompts[] = {
	{ SDL_SCANCODE_ESCAPE, 0, 17, 1 }, { SDL_SCANCODE_F1, 0, 18, 1 }, { SDL_SCANCODE_F2, 0, 19, 1 },
	{ SDL_SCANCODE_F3, 0, 20, 1 }, { SDL_SCANCODE_F4, 0, 21, 1 }, { SDL_SCANCODE_F5, 0, 22, 1 },
	{ SDL_SCANCODE_F6, 0, 23, 1 }, { SDL_SCANCODE_F7, 0, 24, 1 }, { SDL_SCANCODE_F8, 0, 25, 1 },
	{ SDL_SCANCODE_F9, 0, 26, 1 }, { SDL_SCANCODE_F10, 0, 27, 1 }, { SDL_SCANCODE_F11, 0, 28, 1 },
	{ SDL_SCANCODE_F12, 0, 29, 1 },
	{ SDL_SCANCODE_1, 1, 17, 1 }, { SDL_SCANCODE_2, 1, 18, 1 }, { SDL_SCANCODE_3, 1, 19, 1 },
	{ SDL_SCANCODE_4, 1, 20, 1 }, { SDL_SCANCODE_5, 1, 21, 1 }, { SDL_SCANCODE_6, 1, 22, 1 },
	{ SDL_SCANCODE_7, 1, 23, 1 }, { SDL_SCANCODE_8, 1, 24, 1 }, { SDL_SCANCODE_9, 1, 25, 1 },
	{ SDL_SCANCODE_0, 1, 26, 1 }, { SDL_SCANCODE_MINUS, 1, 27, 1 }, { SDL_SCANCODE_EQUALS, 1, 29, 1 },
	{ SDL_SCANCODE_BACKSPACE, 1, 32, 2 },
	{ SDL_SCANCODE_Q, 2, 17, 1 }, { SDL_SCANCODE_W, 2, 18, 1 }, { SDL_SCANCODE_E, 2, 19, 1 },
	{ SDL_SCANCODE_R, 2, 20, 1 }, { SDL_SCANCODE_T, 2, 21, 1 }, { SDL_SCANCODE_Y, 2, 22, 1 },
	{ SDL_SCANCODE_U, 2, 23, 1 }, { SDL_SCANCODE_I, 2, 24, 1 }, { SDL_SCANCODE_O, 2, 25, 1 },
	{ SDL_SCANCODE_P, 2, 26, 1 }, { SDL_SCANCODE_LEFTBRACKET, 2, 27, 1 }, { SDL_SCANCODE_RIGHTBRACKET, 2, 28, 1 },
	{ SDL_SCANCODE_BACKSLASH, 2, 31, 1 },
	{ SDL_SCANCODE_A, 3, 18, 1 }, { SDL_SCANCODE_S, 3, 19, 1 }, { SDL_SCANCODE_D, 3, 20, 1 },
	{ SDL_SCANCODE_F, 3, 21, 1 }, { SDL_SCANCODE_G, 3, 22, 1 }, { SDL_SCANCODE_H, 3, 23, 1 },
	{ SDL_SCANCODE_J, 3, 24, 1 }, { SDL_SCANCODE_K, 3, 25, 1 }, { SDL_SCANCODE_L, 3, 26, 1 },
	{ SDL_SCANCODE_APOSTROPHE, 3, 27, 1 }, { SDL_SCANCODE_SEMICOLON, 3, 30, 1 },
	{ SDL_SCANCODE_RETURN, 3, 32, 2 }, { SDL_SCANCODE_KP_ENTER, 3, 32, 2 },
	{ SDL_SCANCODE_Z, 4, 19, 1 }, { SDL_SCANCODE_X, 4, 20, 1 }, { SDL_SCANCODE_C, 4, 21, 1 },
	{ SDL_SCANCODE_V, 4, 22, 1 }, { SDL_SCANCODE_B, 4, 23, 1 }, { SDL_SCANCODE_N, 4, 24, 1 },
	{ SDL_SCANCODE_M, 4, 25, 1 }, { SDL_SCANCODE_COMMA, 4, 26, 1 }, { SDL_SCANCODE_PERIOD, 4, 27, 1 },
	{ SDL_SCANCODE_SLASH, 4, 29, 1 },
	{ SDL_SCANCODE_UP, 4, 30, 1 }, { SDL_SCANCODE_RIGHT, 4, 31, 1 }, { SDL_SCANCODE_DOWN, 4, 32, 1 },
	{ SDL_SCANCODE_LEFT, 4, 33, 1 },
	{ SDL_SCANCODE_LALT, 5, 17, 2 }, { SDL_SCANCODE_RALT, 5, 17, 2 }, { SDL_SCANCODE_TAB, 5, 19, 2 },
	{ SDL_SCANCODE_DELETE, 5, 21, 2 }, { SDL_SCANCODE_END, 5, 23, 2 },
	{ SDL_SCANCODE_LCTRL, 6, 17, 2 }, { SDL_SCANCODE_RCTRL, 6, 17, 2 }, { SDL_SCANCODE_CAPSLOCK, 6, 19, 2 },
	{ SDL_SCANCODE_HOME, 6, 21, 2 }, { SDL_SCANCODE_PAGEUP, 6, 23, 2 }, { SDL_SCANCODE_PAGEDOWN, 6, 25, 2 },
	{ SDL_SCANCODE_SPACE, 6, 32, 2 },
	{ SDL_SCANCODE_LSHIFT, 7, 17, 2 }, { SDL_SCANCODE_RSHIFT, 7, 17, 2 }, { SDL_SCANCODE_INSERT, 7, 19, 2 },
	{ SDL_SCANCODE_PAUSE, 7, 25, 2 },
};
#endif

static const prompt button_prompts[] = {
#ifdef __SWITCH__
	/* (a Switch's letters: B at the bottom, A at the right, Y at the left and X at the top, issue 68) */
	{ SDL_GAMEPAD_BUTTON_SOUTH, 0, 5, 1 }, { SDL_GAMEPAD_BUTTON_EAST, 0, 4, 1 },
	{ SDL_GAMEPAD_BUTTON_WEST, 0, 7, 1 }, { SDL_GAMEPAD_BUTTON_NORTH, 0, 6, 1 },
#else
	{ SDL_GAMEPAD_BUTTON_SOUTH, 0, 4, 1 }, { SDL_GAMEPAD_BUTTON_EAST, 0, 5, 1 },
	{ SDL_GAMEPAD_BUTTON_WEST, 0, 6, 1 }, { SDL_GAMEPAD_BUTTON_NORTH, 0, 7, 1 },
#endif
	{ SDL_GAMEPAD_BUTTON_DPAD_UP, 1, 1, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 1, 2, 1 },
	{ SDL_GAMEPAD_BUTTON_DPAD_DOWN, 1, 3, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_LEFT, 1, 4, 1 },
	{ SDL_GAMEPAD_BUTTON_BACK, 18, 4, 1 }, { SDL_GAMEPAD_BUTTON_START, 18, 5, 1 },
	{ SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 18, 7, 1 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 18, 8, 1 },
	{ CONTROL_LEFT_TRIGGER, 18, 9, 1 }, { CONTROL_RIGHT_TRIGGER, 18, 10, 1 },
	{ SDL_GAMEPAD_BUTTON_LEFT_STICK, 12, 16, 1 }, { SDL_GAMEPAD_BUTTON_RIGHT_STICK, 14, 16, 1 },
	{ SDL_GAMEPAD_BUTTON_GUIDE, 18, 2, 1 }, { SDL_GAMEPAD_BUTTON_MISC1, 18, 6, 1 },
};

/* A DualShock's or a DualSense's own, where they differ: cross, circle, square and triangle (each its button and
   the tile with the rest of its symbol, as the sheet has them), L1, R1, L2 and R2 */
static const prompt playstation_prompts[] = {
	{ SDL_GAMEPAD_BUTTON_SOUTH, 16, 23, 1, 24 }, { SDL_GAMEPAD_BUTTON_EAST, 16, 19, 1, 20 },
	{ SDL_GAMEPAD_BUTTON_WEST, 16, 21, 1, 22 }, { SDL_GAMEPAD_BUTTON_NORTH, 16, 17, 1, 18 },
	{ SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 18, 19, 1 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 18, 20, 1 },
	{ CONTROL_LEFT_TRIGGER, 18, 17, 1 }, { CONTROL_RIGHT_TRIGGER, 18, 18, 1 },
};

#define PROMPT_SIZE  16
#define PROMPT_CLEAR 0xFFFF00FFu    /* magenta: the sheet's see-through */

static SDL_Surface *prompt_sheet;    /* input_prompts.bmp beside the executable, as ARGB */

static void load_prompts(const char *base)
{
	char path[1100];
	SDL_Surface *loaded;

	snprintf(path, sizeof(path), "%sinput_prompts.bmp", base ? base : "");
	loaded = SDL_LoadBMP(path);
	if (!loaded)
	{
		fprintf(stderr, "%s cannot be read: CONTROLS shows the names alone\n", path);
		return;
	}
	prompt_sheet = SDL_ConvertSurface(loaded, SDL_PIXELFORMAT_ARGB8888);
	SDL_DestroySurface(loaded);
}

static const prompt *find_prompt(const prompt *list, size_t count, int what)
{
	for (size_t index = 0; index < count; index++)
		if (list[index].what == what)
			return &list[index];
	return NULL;
}

/* One prompt into the picture, its top left at (x, y) (the board's x: WIDE's sides past it): its tiles, and the one
   over them where it has one */
static void draw_prompt(console_picture *picture, const prompt *icon, int x, int y)
{
	const uint32_t *sheet = (const uint32_t *)prompt_sheet->pixels;
	const int pitch = prompt_sheet->pitch / 4;

	for (int layer = 0; layer < (icon->over ? 2 : 1); layer++)
	{
		const int from = layer == 0 ? icon->column : icon->over;

		for (int row = 0; row < PROMPT_SIZE; row++)
			for (int column = 0; column < PROMPT_SIZE * (layer == 0 ? icon->tiles : 1); column++)
			{
				const uint32_t colour = sheet[(icon->row * PROMPT_SIZE + row) * pitch + from * PROMPT_SIZE + column];

				if ((colour | 0xFF000000u) == PROMPT_CLEAR || y + row < 0 || y + row >= SSRIDERS_VIDEO_HEIGHT
					|| x + column < -picture->left || x + column >= SSRIDERS_VIDEO_WIDTH + picture->right)
					continue;
				picture->pixels[(y + row) * picture->stride + picture->left + x + column] = colour & 0xFFFFFFu;
			}
	}
}

/* The player's game controller's buttons as its own: PlayStation's symbols for a DualShock or a DualSense (SDL's
   type of it), else the letters */
static bool playstation_buttons(int player)
{
	SDL_GamepadType type;

	if (player < 0 || player >= PLAYERS || !controllers[player])
		return false;
	type = SDL_GetGamepadType(controllers[player]);
	return type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5;
}

#ifndef SSRIDERS_DEVICE_CONTROLS
/* A key with no picture in the sheet (the keypad's, the rare ones): its name, cut to the room of one */
static void draw_key_name(console_picture *picture, SDL_Scancode code, int x, int y)
{
	const char *name = SDL_GetScancodeName(code);
	char text[5];

	if (strncmp(name, "Keypad ", 7) == 0)
		snprintf(text, sizeof(text), "NUM%s", name + 7);
	else
		snprintf(text, sizeof(text), "%s", name);
	console_text(picture, x, y, text);
}
#endif

/* OPTIONS > CONTROLS: the shown player's keys and buttons of each control on its line, where console_controls_place
   says (all of them: one that works and is not seen misleads) */
static void draw_controls(console_picture *picture)
{
	const int player = console_controls_player();
	const control_binding *bindings = control_bindings[player];
	const bool playstation = playstation_buttons(player);

	if (!prompt_sheet)
		return;
	for (int control = 0; control < CONTROLS; control++)
	{
		const prompt *icon, *first = NULL;
		int shown = 0, x = 0, y = 0;

		/* (the one waiting for its key shows PRESS..., the console's) */
		if (control == console_controls_waiting() || !console_controls_place(control, &x, &y))
			continue;
#ifdef SSRIDERS_DEVICE_CONTROLS
		/* (a device's page: no keys, the control's buttons from the keys' place) */
		(void)first;
#else
		for (int key = 0; key < CONTROL_KEYS && shown < 2; key++)
		{
			const SDL_Scancode code = bindings[control].keys[key];

			if (code == SDL_SCANCODE_UNKNOWN)
				continue;
			icon = find_prompt(key_prompts, SDL_arraysize(key_prompts), code);
			if (!icon)
			{
				draw_key_name(picture, code, x + (shown++ ? CONSOLE_CONTROLS_SECOND_X : 0), y + 4);
				continue;
			}
			if (first && first->row == icon->row && first->column == icon->column)
				continue;    /* (the first key's picture: Enter and the keypad's) */
			draw_prompt(picture, icon, x + (shown++ ? CONSOLE_CONTROLS_SECOND_X : 0), y);
			first = first ? first : icon;
		}
		x += CONSOLE_CONTROLS_BUTTON_X;
#endif
		shown = 0;
		for (int button = 0; button < CONTROL_BUTTONS; button++)
		{
			const int what = bindings[control].buttons[button];

			icon = playstation ? find_prompt(playstation_prompts, SDL_arraysize(playstation_prompts), what) : NULL;
			if (icon || (icon = find_prompt(button_prompts, SDL_arraysize(button_prompts), what)) != NULL)
				draw_prompt(picture, icon, x + shown++ * CONSOLE_CONTROLS_BUTTON_STEP, y);
		}
	}
}

/* OPTIONS > VIDEO > FPS: the frames shown in the last second, at the picture's top right */
static void draw_fps(console_picture *picture)
{
	static uint64_t since;
	static int frames, shown = -1;
	const uint64_t now = SDL_GetTicks();
	char text[16];

	frames++;
	if (now - since >= 1000u)
	{
		shown = frames;
		frames = 0;
		since = now;
	}
	if (!console_settings.fps || shown < 0)
		return;
	snprintf(text, sizeof(text), "%d", shown);
	console_text(picture, SSRIDERS_VIDEO_WIDTH + picture->right - 24, 4, text);
}
#endif

#ifdef SSRIDERS_CONSOLE
/* The frame drawn into 'into' (PICTURE_STRIDE a row, view_width() of it shown): WIDE's with its sides, or the
   board's, in the middle, black around it; the console's picture over those columns */
static console_picture take_frame(uint32_t *into)
{
	const int width = view_width();
	const uint32_t *from = frame_drawn.pixels;
	int stride = SSRIDERS_VIDEO_WIDTH, taken = SSRIDERS_VIDEO_WIDTH, board = 0, offset;
#ifdef SSRIDERS_VIDEO_MAX_WIDTH
	int wide_width = 0;
	const uint32_t *wide = ssriders_video_wide_frame(&wide_width);

	if (wide_width > SSRIDERS_VIDEO_WIDTH && wide_width <= width)
	{
		from = wide;
		stride = SSRIDERS_VIDEO_MAX_WIDTH;
		taken = wide_width;
		board = ssriders_video_wide_left();
	}
#endif
	offset = (width - taken) / 2;
	for (int y = 0; y < SSRIDERS_VIDEO_HEIGHT; y++)
	{
		uint32_t *row = &into[y * PICTURE_STRIDE];

		memset(row, 0, (size_t)width * sizeof(row[0]));
		memcpy(row + offset, from + y * stride, (size_t)taken * sizeof(row[0]));
	}
	return (console_picture){ into, PICTURE_STRIDE, offset + board, width - SSRIDERS_VIDEO_WIDTH - offset - board };
}
#endif

static void show_frame(void)
{
#ifdef SSRIDERS_CONSOLE
	static uint32_t pixels[PICTURE_STRIDE * SSRIDERS_VIDEO_HEIGHT];
	console_picture picture;

	apply_settings();    /* (first: the texture as wide as the picture) */
	picture = take_frame(pixels);
	console_overlay(&picture);
	draw_controls(&picture);
	draw_fps(&picture);
	SDL_UpdateTexture(texture, NULL, pixels, PICTURE_STRIDE * (int)sizeof(uint32_t));
#else
	SDL_UpdateTexture(texture, NULL, frame_drawn.pixels, SSRIDERS_VIDEO_WIDTH * (int)sizeof(uint32_t));
#endif
	present();
}

#if defined(SDL_PLATFORM_MACOS) && defined(SSRIDERS_CONSOLE)
/* macOS's own full screen (the window's green button, Control+Command+F, View > Enter Full Screen): a Space of the
   window's own, which the settings do not know. The NSWindow's styleMask has NSWindowStyleMaskFullScreen there,
   whatever SDL says (tmnt-port's, its issue 8) */
#define MAC_STYLE_FULL_SCREEN (1ul << 14)

static bool mac_full_screen(void)
{
	void *ns_window = window ? SDL_GetPointerProperty(SDL_GetWindowProperties(window),
		SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, NULL) : NULL;
	unsigned long style;

	if (!ns_window)
		return false;
	style = ((unsigned long (*)(id, SEL))objc_msgSend)((id)ns_window, sel_registerName("styleMask"));
	return (style & MAC_STYLE_FULL_SCREEN) != 0;
}

/* macOS's own full screen taken as SDL's (SDL_SetWindowFullscreen finds the window already in its Space: no change
   seen), so that SDL can take it out of it */
static void adopt_mac_full_screen(void)
{
	if (!(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) && mac_full_screen())
		SDL_SetWindowFullscreen(window, true);
}
#else
#define mac_full_screen() false
#define adopt_mac_full_screen()
#endif

static void toggle_full_screen(void)
{
	bool full;

#if defined(__SWITCH__) || defined(SSRIDERS_HANDHELD)
	return;    /* (a keyboard's F11 or Alt+Enter on a device: its screen is the window already) */
#endif
	adopt_mac_full_screen();    /* (F11 in macOS's own full screen: out of it) */
	full = !(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN);
	SDL_SetWindowFullscreen(window, full);    /* (the desktop's own mode: SDL 3's full screen with no mode chosen) */
#ifdef SSRIDERS_CONSOLE
	console_settings.full_screen = full;
	console_settings.changed = true;
#endif
}

static void toggle_smooth(void)
{
#ifdef SSRIDERS_CONSOLE
	console_settings.pixels = (console_settings.pixels + 1) % PIXELS_KINDS;
	console_settings.changed = true;
#else
	smooth = !smooth;
#endif
}

static void toggle_integer_scale(void)
{
#ifdef SSRIDERS_CONSOLE
	console_settings.integer_scale = !console_settings.integer_scale;
	console_settings.changed = true;
#else
	integer_scale = !integer_scale;
#endif
}

/* VSYNC, which the arcade game always has (not with --fast, nor on a device, whose screen is the system's) */
static void apply_vsync(void)
{
#ifndef SSRIDERS_HANDHELD
#ifdef SSRIDERS_CONSOLE
	const bool wanted = console_settings.vsync && !fast;
#else
	const bool wanted = !fast;
#endif

	if (renderer && wanted != vsync_on)
		vsync_on = SDL_SetRenderVSync(renderer, wanted ? 1 : 0) ? wanted : false;
#endif
}

#ifdef SSRIDERS_CONSOLE
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
#define TABLET_SIDE_INCHES 4.0f

/* A tablet's screen, an open Fold's among them: its short side TABLET_SIDE_INCHES or more, by Android's density (SDL's
   content scale of the display, times 160), as tmnt-port's */
static bool tablet_screen(int width, int height)
{
#ifdef SDL_PLATFORM_IOS
	(void)width;
	(void)height;
	return SDL_IsTablet();    /* (an iPad) */
#else
	const float dots = 160.0f
		* SDL_GetDisplayContentScale(window ? SDL_GetDisplayForWindow(window) : SDL_GetPrimaryDisplay());

	return dots > 0.0f && SDL_min(width, height) / dots >= TABLET_SIDE_INCHES;
#endif
}
#endif

/* The WIDE a screen of 'width' by 'height' asks for: 2:1 and wider 20:9, 16:9, 16:10 from 3:2, none below */
static int wide_for_screen(int width, int height)
{
	const int long_side = SDL_max(width, height), short_side = SDL_min(width, height);

	if (long_side >= short_side * 2)
		return WIDE_20_9;
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
	if (tablet_screen(width, height))
		return WIDE_16_9;    /* (the picture at the top, the touch controls in the room under it) */
#endif
	if (long_side * 9 >= short_side * 16)
		return WIDE_16_9;
	return long_side * 2 >= short_side * 3 ? WIDE_16_10 : WIDE_OFF;
}

/* WIDE AUTO's, chosen again where the screen's shape changes: a window out of full screen goes by its monitor, full
   screen and the devices by what they draw on. Not with a script, which plays as the headless does: it has no screen,
   and WIDE changes the play */
static void follow_screen(void)
{
	static int shape_width, shape_height;
	const SDL_DisplayMode *mode = NULL;
	int width = 0, height = 0;

	if (script)
		return;

#if !defined(__SWITCH__) && !defined(__ANDROID__) && !defined(SDL_PLATFORM_IOS) && !defined(SSRIDERS_HANDHELD)
	if (window && !(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN))
		mode = SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(window));
#endif
	if (mode)
	{
		width = mode->w;
		height = mode->h;
	}
	else if (renderer)
		SDL_GetRenderOutputSize(renderer, &width, &height);
#ifdef SDL_PLATFORM_IOS
	width -= 2 * ios_side_inset(width);    /* (WIDE by the room between the notch's sides, where the picture goes) */
#endif
	if (width <= 0 || height <= 0 || (width == shape_width && height == shape_height))
		return;
	shape_width = width;
	shape_height = height;
	console_set_screen_wide(wide_for_screen(width, height));
}

/* The window as the settings say: full screen or not, and out of it the picture times window_scale; done again only
   when they change, so a window sized by hand keeps its size otherwise */
static void apply_settings(void)
{
	static int applied_scale = -1, applied_full = -1, applied_width = -1;
	bool full_changed;
	int width;

	follow_screen();
	width = view_width();
	apply_vsync();
	if (!window)
		return;
	if (applied_width != width && renderer)
	{
		/* (WIDE chosen: the picture's texture anew, present's smoothed one after it) */
		SDL_DestroyTexture(texture);
		texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, width,
			SSRIDERS_VIDEO_HEIGHT);
		scaled_times = 0;
	}
	if (applied_scale == console_settings.window_scale && applied_full == (int)console_settings.full_screen
		&& applied_width == width)
		return;
	full_changed = applied_full != (int)console_settings.full_screen;
	applied_width = width;
	applied_scale = console_settings.window_scale;
	applied_full = (int)console_settings.full_screen;
#if defined(__SWITCH__) || defined(__ANDROID__) || defined(SDL_PLATFORM_IOS) || defined(SSRIDERS_HANDHELD)
	return;    /* (a device's screen, whole, already) */
#endif
	if (mac_full_screen() && !full_changed)
		return;    /* (macOS's own full screen: the picture fills it at any size) */
	adopt_mac_full_screen();    /* (FULL SCREEN changed there: SDL's own from here, OFF out of it) */
	SDL_SetWindowFullscreen(window, console_settings.full_screen);
	if (!console_settings.full_screen)
		SDL_SetWindowSize(window, width * console_settings.window_scale,
			SSRIDERS_VIDEO_HEIGHT * console_settings.window_scale);
}
#endif

/* ---- the sound ---- */

/* The board's two channels (the YM2151's and the K053260's, mixed: ssriders/sound_board.h) into a stream on the
   default device, which SDL converts to what the device plays; the device asked for 1024 samples at a time */
static void open_audio(void)
{
	SDL_AudioSpec spec;

	if (!SDL_InitSubSystem(SDL_INIT_AUDIO))
	{
		fprintf(stderr, "The sound cannot be opened: %s\n", SDL_GetError());
		return;
	}
	SDL_zero(spec);
	spec.format = SDL_AUDIO_S16;
	spec.channels = 2;
	spec.freq = (int)ssriders_sound_mix_rate();
	SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, "1024");
	audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
	if (audio)
		SDL_ResumeAudioStreamDevice(audio);    /* (a stream's device starts paused) */
	else
		fprintf(stderr, "The sound cannot be opened: %s\n", SDL_GetError());
}

/* the frame's samples, unless the queue is already many frames ahead (a slow start, a pause); a queue that ran
   dry gets two frames of silence first, so the next frame's late start does not starve the device again */
static void queue_sound(void)
{
	static const int16_t silence[2048];
	size_t count;
	const int16_t *samples = ssriders_sound_mix(&count);
	const size_t bytes = count * sizeof(int16_t);    /* (count: the left and right values together) */
	int queued;

	if (!audio || !count || fast)
		return;
	queued = SDL_GetAudioStreamQueued(audio);
	if (queued > (int)(QUEUE_FRAMES_MAX * bytes))
		return;
	if (queued == 0)
		for (int frames = 0; frames < 2; frames++)
			SDL_PutAudioStreamData(audio, silence, (int)(bytes < sizeof(silence) ? bytes : sizeof(silence)));
#ifdef SSRIDERS_CONSOLE
	/* (OPTIONS > VOLUME: 5 the board's own, 10 twice it, clipped) */
	if (console_settings.volume != 5)
	{
		static int16_t loud[8192];
		const size_t taken = count < sizeof(loud) / sizeof(loud[0]) ? count : sizeof(loud) / sizeof(loud[0]);

		for (size_t index = 0; index < taken; index++)
		{
			const int value = samples[index] * console_settings.volume / 5;

			loud[index] = (int16_t)(value > 32767 ? 32767 : (value < -32768 ? -32768 : value));
		}
		SDL_PutAudioStreamData(audio, loud, (int)(taken * sizeof(int16_t)));
		return;
	}
#endif
	SDL_PutAudioStreamData(audio, samples, (int)bytes);
}

/* ---- the game controllers ---- */

static bool stick(SDL_Gamepad *pad, SDL_GamepadAxis axis, int sign)
{
	return pad && SDL_GetGamepadAxis(pad, axis) * sign > STICK_DEAD_ZONE;
}

#ifdef SSRIDERS_HANDHELD_KEYS
/* Anbernic's H700 handhelds: their buttons, a joystick SDL 2.0.12 (the stock firmware's) does not know, as a game
   controller's; MENU, its button 8, leaves the game as the firmware's other games */
#define HANDHELD_MENU_BUTTON 8

static const char *const device_mappings[] = {
	"19000000010000000100000000010000,ANBERNIC-keys,a:b0,b:b1,x:b3,y:b2,leftshoulder:b4,rightshoulder:b10,"
	"lefttrigger:b5,righttrigger:b11,back:b6,start:b7,guide:b8,dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
	"leftx:a0,lefty:a1,rightx:a2,righty:a3,leftstick:b9,rightstick:b12,platform:Linux,",
};
#endif

#ifdef SSRIDERS_CONTROLLER_DB
/* SDL_GameControllerDB's mappings for this platform (ports/sdl/controllerdb, built in by CMakeLists.txt) */
extern const unsigned char ssriders_controller_db[];
extern const size_t ssriders_controller_db_size;
#endif

/* Text added at the end of a growing one (malloc's: the Anbernic's SDL 2.0.12 is linked by name only) */
static void add_text(char **text, size_t *length, const char *more, size_t count)
{
	char *grown = (char *)realloc(*text, *length + count + 1);

	if (!grown)
		return;
	memcpy(grown + *length, more, count);
	*length += count;
	grown[*length] = '\0';
	*text = grown;
}

static char *saves_folder(void);

#ifndef SSRIDERS_HANDHELD
/* gamecontrollerdb.txt, in the folder of what the game keeps or else beside the executable: the mappings of the
   game controllers SDL does not know (or knows wrong), a line each as SDL_GameControllerDB has them; its lines for
   this platform (or for none) at the end of 'text', without carriage returns */
static void add_mappings_file(char **text, size_t *length)
{
	char path[1024];
	char *saves = saves_folder();
	const char *folders[2];
	const char *platform = SDL_GetPlatform();

	folders[0] = saves;
	folders[1] = SDL_GetBasePath();    /* (SDL's own text: not freed) */
	for (int folder = 0; folder < 2; folder++)
	{
		FILE *file;
		char line[2048];
		int lines = 0;

		if (!folders[folder])
			continue;
		snprintf(path, sizeof(path), "%s" MAPPINGS_FILE, folders[folder]);
		if ((file = fopen(path, "r")) == NULL)
			continue;
		while (fgets(line, sizeof(line), file))
		{
			char *end = line + strlen(line), *field = strstr(line, "platform:");

			while (end > line && (end[-1] == '\n' || end[-1] == '\r'))
				*--end = '\0';
			if (line[0] == '\0' || line[0] == '#'
				|| (field && (strncmp(field + 9, platform, strlen(platform)) != 0 || field[9 + strlen(platform)] != ',')))
				continue;
			add_text(text, length, line, strlen(line));
			add_text(text, length, "\n", 1);
			lines++;
		}
		fclose(file);
		fprintf(stderr, "Game controllers: %s, %d mappings for %s\n", path, lines, platform);
		break;
	}
	SDL_free(saves);
}
#endif

/* The game controllers' mappings, a hint before SDL starts (SDL_HINT_GAMECONTROLLERCONFIG, which SDL reads before
   it looks for joysticks: a mapping added after SDL_Init leaves a joystick already plugged in a joystick, which the
   game does not take). SDL_GameControllerDB's for this platform built in, the Anbernic's own buttons, the
   environment's SDL_GAMECONTROLLERCONFIG (Steam's, in the games it starts), and last the player's
   gamecontrollerdb.txt, so that its lines go over the others for the same controller. The hint overrides the
   environment's, which SDL_GetHint takes over a hint of normal priority: the built-in lines and the file left out */
static void add_mappings(void)
{
	char *text = NULL;
	size_t length = 0;
	const char *environment = getenv(SDL_HINT_GAMECONTROLLERCONFIG);    /* (C's: the Anbernic's SDL by name only) */

#ifdef SSRIDERS_CONTROLLER_DB
	add_text(&text, &length, (const char *)ssriders_controller_db, ssriders_controller_db_size);
#endif
#ifdef SSRIDERS_HANDHELD_KEYS
	for (size_t mapping = 0; mapping < SDL_arraysize(device_mappings); mapping++)
	{
		add_text(&text, &length, device_mappings[mapping], strlen(device_mappings[mapping]));
		add_text(&text, &length, "\n", 1);
	}
#endif
	if (environment && environment[0])
	{
		add_text(&text, &length, environment, strlen(environment));
		add_text(&text, &length, "\n", 1);
		fprintf(stderr, "Game controllers: the environment's " SDL_HINT_GAMECONTROLLERCONFIG " too\n");
	}
#ifndef SSRIDERS_HANDHELD
	add_mappings_file(&text, &length);
#endif
	if (text)
		SDL_SetHintWithPriority(SDL_HINT_GAMECONTROLLERCONFIG, text, SDL_HINT_OVERRIDE);
	free(text);
}

/* What SDL finds of each joystick, in the log: its name, its GUID, whether it is a game controller and its mapping;
   and the first presses of keys and buttons, to tell a controller's button that comes as a key */
#define INPUT_LOG_PRESSES   48

static void log_joystick(SDL_JoystickID which)
{
	char guid_text[33];
	const SDL_GUID guid = SDL_GetJoystickGUIDForID(which);
	const char *name = SDL_GetJoystickNameForID(which);
	char *mapping;

	SDL_GUIDToString(guid, guid_text, sizeof(guid_text));
	mapping = SDL_GetGamepadMappingForGUID(guid);
	fprintf(stderr, "Joystick %d: %s, GUID %s, %s%s\n", (int)which, name ? name : "(no name)", guid_text,
		SDL_IsGamepad(which) ? "a game controller: " : "no game controller (no mapping)",
		SDL_IsGamepad(which) && mapping ? mapping : "");
	SDL_free(mapping);
}

static void log_press(const SDL_Event *event)
{
	static int presses;

	if (presses >= INPUT_LOG_PRESSES)
		return;
	if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat)
		fprintf(stderr, "Key %s (scancode %d)\n", SDL_GetKeyName(event->key.key), (int)event->key.scancode);
	else if (event->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
		fprintf(stderr, "Game controller %d: %s\n", (int)event->gbutton.which,
			SDL_GetGamepadStringForButton((SDL_GamepadButton)event->gbutton.button));
	else if (event->type == SDL_EVENT_JOYSTICK_BUTTON_DOWN)
		fprintf(stderr, "Joystick %d: button %d\n", (int)event->jbutton.which, (int)event->jbutton.button);
	else
		return;
	if (++presses == INPUT_LOG_PRESSES)
		fprintf(stderr, "(no more presses in the log)\n");
}

/* A TV's remote, which SDL takes for a game controller (the Shield's, Android TV's, Fire TV's: "... Remote"); on
   Android also one by its buttons, whatever its name: a pad, OK (A) and back (Back), but no B and no Start (the
   Chromecast with Google TV's) */
static bool is_remote(SDL_Gamepad *pad)
{
	const char *name = SDL_GetGamepadName(pad);

	for (const char *at = name ? name : ""; *at; at++)
		if (SDL_strncasecmp(at, "remote", 6) == 0)
			return true;
#ifdef __ANDROID__
	if (!SDL_GamepadHasButton(pad, SDL_GAMEPAD_BUTTON_EAST)
		&& !SDL_GamepadHasButton(pad, SDL_GAMEPAD_BUTTON_START))
		return true;
#endif
	return false;
}

#if defined(__ANDROID__) && defined(SSRIDERS_CONSOLE)
/* The game controller 'which' is a TV's remote: its Back is its player's JUMP, not the pause (read_players) */
static bool remote_back(SDL_JoystickID which)
{
	SDL_Gamepad *pad = SDL_GetGamepadFromID(which);

	return pad && is_remote(pad);
}
#else
#define remote_back(which) false
#endif

/* A game controller plugged in: the first player without one, but a game controller before a TV's remote */
static void controller_added(SDL_JoystickID which)
{
	for (int player = 0; player < PLAYERS; player++)
		if (!controllers[player])
		{
			controllers[player] = SDL_OpenGamepad(which);
			if (!controllers[player] || is_remote(controllers[player]))
				return;
			for (int before = 0; before < player; before++)
				if (is_remote(controllers[before]))
				{
					SDL_Gamepad *remote = controllers[before];

					controllers[before] = controllers[player];
					controllers[player] = remote;
					return;
				}
			return;
		}
}

#ifndef SSRIDERS_HANDHELD
/* The mouse's pointer, hidden over the game once it has stood still for two seconds; moving it shows it again */
#define POINTER_SHOWN_MS  2000u
static Uint64 pointer_moved;

static void pointer_event(const SDL_Event *event)
{
	if (event->type != SDL_EVENT_MOUSE_MOTION && event->type != SDL_EVENT_MOUSE_BUTTON_DOWN
		&& event->type != SDL_EVENT_MOUSE_WHEEL)
		return;
	pointer_moved = SDL_GetTicks();
	if (!SDL_CursorVisible())
		SDL_ShowCursor();
}

static void pointer_frame(void)
{
	if (SDL_GetTicks() - pointer_moved >= POINTER_SHOWN_MS && SDL_CursorVisible())
		SDL_HideCursor();
}
#else
#define pointer_event(event)
#define pointer_frame()
#endif

/* ---- the controls ---- */

#ifdef SSRIDERS_CONSOLE
/* The menus' actions a key stands for (the arrows, Enter, Escape or Backspace) */
static void action_key(SDL_Keycode key)
{
	switch (key)
	{
		case SDLK_UP: actions_pressed |= ACTION_BIT(ACTION_UP); break;
		case SDLK_DOWN: actions_pressed |= ACTION_BIT(ACTION_DOWN); break;
		case SDLK_LEFT: actions_pressed |= ACTION_BIT(ACTION_LEFT); break;
		case SDLK_RIGHT: actions_pressed |= ACTION_BIT(ACTION_RIGHT); break;
		case SDLK_ESCAPE: case SDLK_BACKSPACE: case SDLK_AC_BACK:
			actions_pressed |= ACTION_BIT(ACTION_BACK); break;
		case SDLK_RETURN: case SDLK_KP_ENTER: actions_pressed |= ACTION_BIT(ACTION_START); break;
		default: break;
	}
}

/* The button or trigger pressed on game controller 'which' for the control CONTROLS waits for, when it is the shown
   player's */
static void bind_button(SDL_JoystickID which, SDL_GamepadButton button)
{
	const int player = console_controls_player();

	if (player >= 0 && player < CONTROL_PLAYERS && controllers[player]
		&& SDL_GetJoystickID(SDL_GetGamepadJoystick(controllers[player])) == which)
	{
		controls_bind_button(player, console_controls_waiting(), button);
		console_controls_bound();
	}
#ifdef SSRIDERS_DEVICE_CONTROLS
	else
		console_controls_bound();    /* (another player's controller: the control as it was. A device has no Escape
		                                for it, and the shown player may have none: the page would wait for ever) */
#endif
}
#endif

static void read_events(void)
{
	SDL_Event event;

	pointer_frame();
	while (SDL_PollEvent(&event))
	{
		log_press(&event);
		pointer_event(&event);
#ifdef SSRIDERS_TOUCH
		touch_event(&event);
#endif
		switch (event.type)
		{
			case SDL_EVENT_QUIT:
				program_stop();    /* (back to main: the game runs on a task's stack) */
				return;
#ifdef SSRIDERS_HANDHELD_KEYS
			case SDL_EVENT_JOYSTICK_BUTTON_DOWN:
				if (event.jbutton.button == HANDHELD_MENU_BUTTON)
				{
					program_stop();    /* (MENU leaves the game, as the firmware's other games) */
					return;
				}
				break;
#endif
#if defined(SSRIDERS_CONSOLE) && (defined(__ANDROID__) || defined(SDL_PLATFORM_IOS))
			case SDL_EVENT_WILL_ENTER_BACKGROUND:
				if (console_can_pause() || console_lan_playing())
					pause_requested = true;    /* (the system may end the app there: a game waits, paused; a LAN game
					                              is left) */
				break;
#endif
#ifdef SSRIDERS_CONSOLE
			case SDL_EVENT_FINGER_DOWN:
				console_any_button();
				break;
#endif
			case SDL_EVENT_KEY_DOWN:
				if (event.key.repeat)
					break;
#if defined(SSRIDERS_HANDHELD_KEYS) && defined(SSRIDERS_CONSOLE)
				if (event.key.key == SDLK_VOLUMEUP || event.key.key == SDLK_VOLUMEDOWN)
				{
					/* (the handheld's volume keys: OPTIONS' VOLUME, kept) */
					console_settings.volume = SDL_clamp(console_settings.volume
						+ (event.key.key == SDLK_VOLUMEUP ? 1 : -1), 0, 10);
					console_settings.changed = true;
					break;
				}
#endif
#ifdef SSRIDERS_CONSOLE
				console_any_button();
				if (console_controls_waiting() >= 0)
				{
#ifdef SSRIDERS_DEVICE_CONTROLS
					/* CONTROLS waits for a button: a key leaves the control as it was (a device's page has no keys;
					   Android's back is one, and a touch screen's player has nothing else to leave it with) */
#else
					/* CONTROLS waits for a key: this one (Escape leaves the control as it was) */
					if (event.key.key != SDLK_ESCAPE)
						controls_bind_key(console_controls_player(), console_controls_waiting(),
							event.key.scancode);
#endif
					console_controls_bound();
					break;
				}
				if (!(event.key.mod & SDL_KMOD_ALT))    /* (Alt+Enter: the full screen alone) */
					action_key(event.key.key);
				if ((event.key.key == SDLK_ESCAPE || event.key.key == SDLK_AC_BACK)
					&& (console_can_pause() || console_lan_playing()))
					pause_requested = true;    /* (a LAN game's: out of it, console_lan_quit; Android's back too) */
#else
				if (event.key.key == SDLK_ESCAPE)
				{
					program_stop();
					return;
				}
#endif
				if (event.key.key == SDLK_F11
					|| (event.key.key == SDLK_RETURN && (event.key.mod & SDL_KMOD_ALT)))
					toggle_full_screen();
				if (event.key.key == SDLK_F3)
					toggle_smooth();
				if (event.key.key == SDLK_F4)
					toggle_integer_scale();
				break;
#ifdef SSRIDERS_CONSOLE
			case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
				console_any_button();
				if (console_controls_waiting() >= 0)
					bind_button(event.gbutton.which, (SDL_GamepadButton)event.gbutton.button);
				else if (event.gbutton.button == SDL_GAMEPAD_BUTTON_BACK
					&& (console_can_pause() || console_lan_playing()) && !console_coins_on()
					&& !remote_back(event.gbutton.which))
					pause_requested = true;    /* (COINS INSERT: Back is the coin; START pauses. A TV remote's: JUMP) */
				break;
			case SDL_EVENT_GAMEPAD_AXIS_MOTION:
				/* (one of its triggers, pressed halfway) */
				if (console_controls_waiting() < 0 || event.gaxis.value < TRIGGER_PRESSED)
					break;
				if (event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER)
					bind_button(event.gaxis.which, CONTROL_LEFT_TRIGGER);
				else if (event.gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)
					bind_button(event.gaxis.which, CONTROL_RIGHT_TRIGGER);
				break;
#endif
			case SDL_EVENT_JOYSTICK_ADDED:
				log_joystick(event.jdevice.which);
				break;
			case SDL_EVENT_GAMEPAD_ADDED:
				controller_added(event.gdevice.which);
				break;
			case SDL_EVENT_GAMEPAD_REMOVED:
				for (int player = 0; player < PLAYERS; player++)
					if (controllers[player]
						&& SDL_GetJoystickID(SDL_GetGamepadJoystick(controllers[player])) == event.gdevice.which)
					{
						SDL_CloseGamepad(controllers[player]);
						controllers[player] = NULL;
					}
				break;
			default:
				break;
		}
	}
}

#ifdef SSRIDERS_CONSOLE
/* Each player's controls as CONTROLS binds them (pressed: a set bit), and CONTROL_START newly pressed; none while
   CONTROLS waits for a key or button. A CONTROL_COIN newly pressed goes to the console (COINS INSERT) */
static void read_players(uint8_t players[CONTROL_PLAYERS], uint8_t *starts)
{
	static bool coins_held[CONTROL_PLAYERS];
	const bool waiting = console_controls_waiting() >= 0;

	*starts = 0;
	for (int player = 0; player < CONTROL_PLAYERS; player++)
	{
		SDL_Gamepad *pad = controllers[player];
		bool start = controls_holds(player, pad, CONTROL_START);
		uint8_t pressed = 0;

		pressed |= controls_holds(player, pad, CONTROL_LEFT) || stick(pad, SDL_GAMEPAD_AXIS_LEFTX, -1)
			? SSRIDERS_LEFT : 0;
		pressed |= controls_holds(player, pad, CONTROL_RIGHT) || stick(pad, SDL_GAMEPAD_AXIS_LEFTX, 1)
			? SSRIDERS_RIGHT : 0;
		pressed |= controls_holds(player, pad, CONTROL_UP) || stick(pad, SDL_GAMEPAD_AXIS_LEFTY, -1)
			? SSRIDERS_UP : 0;
		pressed |= controls_holds(player, pad, CONTROL_DOWN) || stick(pad, SDL_GAMEPAD_AXIS_LEFTY, 1)
			? SSRIDERS_DOWN : 0;
		pressed |= controls_holds(player, pad, CONTROL_SHOOT) ? SSRIDERS_BUTTON1 : 0;
		pressed |= controls_holds(player, pad, CONTROL_JUMP) ? SSRIDERS_BUTTON2 : 0;
#ifdef SSRIDERS_TOUCH
		if (player == 0)
		{
			/* (a touch screen: player 1's controls) */
			pressed |= touch_controls();
			start = start || touch_start();
		}
#endif
#ifdef __ANDROID__
		/* a TV's remote (the Chromecast with Google TV's, which has a pad, OK and back alone): its back is JUMP (the
		   menus' back, the pause's CONTINUE), and its OK, SHOOT, the START of a player out of the game */
		if (pad && is_remote(pad))
		{
			if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_BACK))
				pressed |= SSRIDERS_BUTTON2;
			if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_SOUTH) && console_can_pause()
				&& !console_start_pauses(player))
				start = true;
		}
#endif
		if (start && !starts_held[player] && !waiting)
			*starts |= (uint8_t)(1u << player);
		starts_held[player] = start;
		{
			/* (a TV remote's Back is no coin) */
			const bool coin = controls_holds(player, pad && is_remote(pad) ? NULL : pad, CONTROL_COIN);

			if (coin && !coins_held[player] && !waiting)
				console_coin(player);
			coins_held[player] = coin;
		}
		players[player] = waiting ? 0 : pressed;
	}
}
#endif

/* the controls into the board's inputs, which it reads in the next frame (active low: a cleared bit is a pressed
   button): each player's keys and game controller (controls.ini), the left stick moving besides. The console version
   takes them its own way (tmnt-port's read_controls under TMNT_CONSOLE) */
static void read_controls(void)
{
#ifdef SSRIDERS_CONSOLE
	uint8_t players[CONTROL_PLAYERS], starts;

	if (console_controls_defaults())
		controls_defaults(console_controls_player());
	read_players(players, &starts);
	for (int player = 0; player < CONTROL_PLAYERS; player++)
		if ((starts & (uint8_t)(1u << player)) && console_start_pauses(player))
		{
			starts &= (uint8_t)~(1u << player);
			pause_requested = true;    /* (START of a player in the game: the pause, as a console's) */
		}
	console_actions(console_controls_waiting() >= 0 ? 0 : actions_pressed);
	console_controls(players, starts);
	actions_pressed = 0;
#else
	const bool *keys = SDL_GetKeyboardState(NULL);
	uint8_t coins = 0xFF;

	for (int player = 0; player < PLAYERS; player++)
	{
		SDL_Gamepad *pad = controllers[player];
		uint8_t pressed = 0;

		pressed |= controls_holds(player, pad, CONTROL_LEFT) || stick(pad, SDL_GAMEPAD_AXIS_LEFTX, -1)
			? SSRIDERS_LEFT : 0;
		pressed |= controls_holds(player, pad, CONTROL_RIGHT) || stick(pad, SDL_GAMEPAD_AXIS_LEFTX, 1)
			? SSRIDERS_RIGHT : 0;
		pressed |= controls_holds(player, pad, CONTROL_UP) || stick(pad, SDL_GAMEPAD_AXIS_LEFTY, -1)
			? SSRIDERS_UP : 0;
		pressed |= controls_holds(player, pad, CONTROL_DOWN) || stick(pad, SDL_GAMEPAD_AXIS_LEFTY, 1)
			? SSRIDERS_DOWN : 0;
		pressed |= controls_holds(player, pad, CONTROL_SHOOT) ? SSRIDERS_BUTTON1 : 0;
		pressed |= controls_holds(player, pad, CONTROL_JUMP) ? SSRIDERS_BUTTON2 : 0;
#ifdef SSRIDERS_TOUCH
		if (player == 0)
			pressed |= touch_controls();
#endif
		ssriders_board.players[player] = (uint8_t)~pressed;
		/* (a TV remote's Back is no coin) */
		if (controls_holds(player, pad && is_remote(pad) ? NULL : pad, CONTROL_COIN))
			coins &= (uint8_t)~(SSRIDERS_COIN1 << player);
	}
#ifdef SSRIDERS_TOUCH
	if (touch_start())
		coins &= (uint8_t)~SSRIDERS_COIN1;    /* (the touch screen's COIN) */
#endif
	if (keys[SDL_SCANCODE_9])
		coins &= (uint8_t)~SSRIDERS_SERVICE1;
	ssriders_board.coins = coins;
	ssriders_board.test_switch = keys[SDL_SCANCODE_F2] || service_held ? 0 : 1;    /* (active low: idle 1) */
#endif
}

/* ---- the EEPROM kept ---- */

static char eeprom_path[1100];                          /* its file; empty: none (a script's run) */
static uint8_t eeprom_kept[SSRIDERS_EEPROM_SIZE];       /* what the file holds, or the factory's while there is none */
static uint8_t eeprom_seen[SSRIDERS_EEPROM_SIZE];       /* what it held at the last frame */
static int eeprom_quiet;                                /* frames left before a change is written; 0: none */
static bool eeprom_lent;                                /* a LAN game's EEPROM is on the board: none written */

/* The EEPROM of the last session into the board, after game_reset (which puts the factory's there) and before the
   program runs: from 'path', or from ssriders.nv in the folder of what the game keeps (NULL). A file of another size
   is left aside, and is written over at the next change */
static void eeprom_open(const char *path)
{
	uint8_t data[SSRIDERS_EEPROM_SIZE + 1];
	FILE *file;

	if (path)
		snprintf(eeprom_path, sizeof(eeprom_path), "%s", path);
	else
	{
		char *saves = saves_folder();

		snprintf(eeprom_path, sizeof(eeprom_path), "%s" EEPROM_FILE, saves ? saves : "");
		SDL_free(saves);
	}
	if ((file = fopen(eeprom_path, "rb")) != NULL)
	{
		if (fread(data, 1, sizeof(data), file) == SSRIDERS_EEPROM_SIZE)
		{
			memcpy(ssriders_board.eeprom.data, data, SSRIDERS_EEPROM_SIZE);
			fprintf(stderr, "EEPROM: %s\n", eeprom_path);
		}
		else
			fprintf(stderr, "EEPROM: %s is not %d bytes, the factory's taken\n", eeprom_path, SSRIDERS_EEPROM_SIZE);
		fclose(file);
	}
	else
		fprintf(stderr, "EEPROM: the factory's (no %s)\n", eeprom_path);
	memcpy(eeprom_kept, ssriders_board.eeprom.data, SSRIDERS_EEPROM_SIZE);
	memcpy(eeprom_seen, ssriders_board.eeprom.data, SSRIDERS_EEPROM_SIZE);
}

/* The EEPROM into its file, when it is not what the file holds: into a file beside it first, which then takes its
   place, so that a game ended while writing leaves one of the two whole */
static void eeprom_save(void)
{
	char next[1104];
	FILE *file;
	bool written;

	eeprom_quiet = 0;
	if (eeprom_lent || !eeprom_path[0]
		|| memcmp(eeprom_kept, ssriders_board.eeprom.data, SSRIDERS_EEPROM_SIZE) == 0)
		return;
	snprintf(next, sizeof(next), "%s.new", eeprom_path);
	file = fopen(next, "wb");
	written = file && fwrite(ssriders_board.eeprom.data, 1, SSRIDERS_EEPROM_SIZE, file) == SSRIDERS_EEPROM_SIZE;
	if (file)
		written = fclose(file) == 0 && written;
	if (written)
	{
		remove(eeprom_path);    /* (Windows's rename does not take another file's place) */
		written = rename(next, eeprom_path) == 0;
	}
	if (written)
		memcpy(eeprom_kept, ssriders_board.eeprom.data, SSRIDERS_EEPROM_SIZE);
	else
		fprintf(stderr, "EEPROM: %s cannot be written\n", eeprom_path);
}

/* Each frame: the program writes the EEPROM a cell at a time over several frames, so it is written to its file once
   it has been left alone for a second */
static void eeprom_frame(void)
{
	if (eeprom_lent)
		return;
	if (memcmp(eeprom_seen, ssriders_board.eeprom.data, SSRIDERS_EEPROM_SIZE) != 0)
	{
		memcpy(eeprom_seen, ssriders_board.eeprom.data, SSRIDERS_EEPROM_SIZE);
		eeprom_quiet = EEPROM_QUIET_FRAMES;
	}
	else if (eeprom_quiet > 0 && --eeprom_quiet == 0)
		eeprom_save();
}

#ifdef SSRIDERS_CONSOLE
static uint8_t eeprom_own[SSRIDERS_EEPROM_SIZE];        /* the device's, while a LAN game has the board's */

/* A LAN game's start, before its game_reset: the device's EEPROM written and set aside. The reset puts the factory's
   on the board, every device's alike, and nothing of it is written */
static void eeprom_lend(void)
{
	if (eeprom_lent)
		return;
	eeprom_save();    /* (a change not a second old yet) */
	memcpy(eeprom_own, ssriders_board.eeprom.data, SSRIDERS_EEPROM_SIZE);
	eeprom_lent = true;
}

/* The LAN game over: the device's own back over the board's */
static void eeprom_back(void)
{
	memcpy(ssriders_board.eeprom.data, eeprom_own, SSRIDERS_EEPROM_SIZE);
	memcpy(eeprom_seen, eeprom_own, SSRIDERS_EEPROM_SIZE);
	eeprom_quiet = 0;
	eeprom_lent = false;
}
#endif

/* ---- the frames ---- */

/* the video takes the scroll when VBLANK ends and draws the frame when it starts, before the board's events, as
   the headless game does */
static void on_vblank_end(void)
{
	ssriders_video_vblank_end();
}

static void on_vblank_start(void)
{
	ssriders_video_vblank_start(&frame_drawn);
}

static void wait_for_frame(void)
{
	const uint64_t frequency = SDL_GetPerformanceFrequency();
	const uint64_t period = frequency * FRAME_RATE_DENOMINATOR / FRAME_RATE_NUMERATOR;
	uint64_t now = SDL_GetPerformanceCounter();

	if (next_frame == 0 || now > next_frame + 4 * period)
		next_frame = now;    /* (behind by more than a few frames: the pace starts again from here) */
	next_frame += period;
	while ((now = SDL_GetPerformanceCounter()) < next_frame)
	{
		const uint64_t left_ns = (next_frame - now) * 1000000000ull / frequency;

		if (left_ns > 1000000ull)
			SDL_DelayNS(left_ns - 1000000ull);
	}
}

#ifdef SSRIDERS_CONSOLE
/* ---- the pause ---- */

/* The pause's actions from the events since the last look: the arrows, Enter, Escape or Backspace (Android's back) and
   a game controller's Back; WINDOW_CLOSED when the window was closed */
#define PAUSE_BACK  ACTION_BIT(ACTION_BACK)
#define WINDOW_CLOSED (1u << 31)

static uint32_t pause_events(void)
{
	SDL_Event event;
	uint32_t pressed = 0;

	pointer_frame();
	while (SDL_PollEvent(&event))
	{
		pointer_event(&event);
#ifdef SSRIDERS_TOUCH
		touch_event(&event);    /* (the fingers: players_pressed takes the touch controls) */
#endif
		switch (event.type)
		{
			case SDL_EVENT_QUIT:
				program_stop();
				return WINDOW_CLOSED;
			case SDL_EVENT_KEY_DOWN:
				if (event.key.repeat)
					break;
				switch (event.key.key)
				{
					case SDLK_UP: pressed |= ACTION_BIT(ACTION_UP); break;
					case SDLK_DOWN: pressed |= ACTION_BIT(ACTION_DOWN); break;
					case SDLK_RETURN: case SDLK_KP_ENTER:
						if (event.key.mod & SDL_KMOD_ALT)
							toggle_full_screen();
						else
							pressed |= ACTION_BIT(ACTION_ACCEPT);
						break;
					case SDLK_ESCAPE: case SDLK_BACKSPACE: case SDLK_AC_BACK:
						pressed |= PAUSE_BACK; break;
					case SDLK_F11: toggle_full_screen(); break;
					default: break;
				}
				break;
			case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
				if (event.gbutton.button == SDL_GAMEPAD_BUTTON_BACK && !console_coins_on())
					pressed |= PAUSE_BACK;    /* (the button that pauses, as Escape) */
				break;
			default:
				break;
		}
	}
	return pressed;
}

/* The pause's actions from every player's controls newly pressed, as the menus take them: up and down, SHOOT the line
   chosen, JUMP or START go on. 'held': what each player held at the last look */
static uint32_t players_pressed(uint8_t held[CONTROL_PLAYERS])
{
	uint8_t players[CONTROL_PLAYERS], starts;
	uint32_t pressed = 0;

	read_players(players, &starts);
	for (int player = 0; player < CONTROL_PLAYERS; player++)
	{
		const uint8_t fresh = (uint8_t)(players[player] & ~held[player]);

		pressed |= (fresh & SSRIDERS_UP) ? ACTION_BIT(ACTION_UP) : 0u;
		pressed |= (fresh & SSRIDERS_DOWN) ? ACTION_BIT(ACTION_DOWN) : 0u;
		pressed |= (fresh & SSRIDERS_BUTTON1) ? ACTION_BIT(ACTION_ACCEPT) : 0u;
		pressed |= (fresh & SSRIDERS_BUTTON2) ? PAUSE_BACK : 0u;
		held[player] = players[player];
	}
	return pressed | (starts ? PAUSE_BACK : 0u);
}

/* The game stopped, its sound too, the last picture under PAUSE: Escape, Backspace, a game controller's Back or a
   player's JUMP or START goes on, as CONTINUE does; RESTART starts the same game again (console_restart_game), QUIT
   GAME ends it, back to the menu (console_quit_game). It keeps the frames' pace (wait_for_frame), and what was held
   over it is no new press after it */
static void run_pause(void)
{
	static uint32_t frozen_pixels[PICTURE_STRIDE * SSRIDERS_VIDEO_HEIGHT];
	static uint32_t shown_pixels[PICTURE_STRIDE * SSRIDERS_VIDEO_HEIGHT];
	console_picture frozen;
	int choice = CONSOLE_PAUSE_CONTINUE;
	uint8_t players[CONTROL_PLAYERS], starts, held[CONTROL_PLAYERS];

	pause_requested = false;
	eeprom_save();    /* (a phone's system may end a paused game) */
	if (audio)
		SDL_PauseAudioStreamDevice(audio);
	read_players(held, &starts);    /* (what was held as the pause came: no new press after it) */
	frozen = take_frame(frozen_pixels);
	console_overlay(&frozen);    /* (WIDE's black columns) */
	for (;;)
	{
		uint32_t pressed = pause_events();

		pressed |= players_pressed(held);
		if (pressed & WINDOW_CLOSED)
			return;
		if (pressed & ACTION_BIT(ACTION_UP))
			choice = (choice + CONSOLE_PAUSE_ITEMS - 1) % CONSOLE_PAUSE_ITEMS;
		if (pressed & ACTION_BIT(ACTION_DOWN))
			choice = (choice + 1) % CONSOLE_PAUSE_ITEMS;
		if (pressed & ACTION_BIT(ACTION_ACCEPT))
		{
			if (choice == CONSOLE_PAUSE_RESTART)
				console_restart_game();
			else if (choice == CONSOLE_PAUSE_QUIT)
				console_quit_game();
			break;
		}
		if (pressed & PAUSE_BACK)
			break;
		{
			console_picture shown = frozen;

			memcpy(shown_pixels, frozen_pixels, sizeof(shown_pixels));
			shown.pixels = shown_pixels;
			console_pause_overlay(&shown, choice);
		}
		SDL_UpdateTexture(texture, NULL, shown_pixels, PICTURE_STRIDE * (int)sizeof(uint32_t));
		present();    /* (the line chosen, a window resized or put full screen meanwhile) */
		wait_for_frame();
	}
	read_players(players, &starts);
	console_controls_held(players);
	actions_pressed = 0;
	if (audio)
		SDL_ResumeAudioStreamDevice(audio);
	next_frame = 0;    /* (the pace from here) */
}

/* A LAN game's frame (MULTIPLAYER, console/lan.c): this device's player 1's controls and START go to the network, and
   every device's come back onto the board (console_lan_frame); till they have come, the game holds: the last picture
   again (WAITING FOR its device's name), the events read, the pace kept. Escape or Back leaves the game */
static void lan_controls(void)
{
	uint8_t players[CONTROL_PLAYERS], starts;

	read_players(players, &starts);
	actions_pressed = 0;
	while (!console_lan_frame(players[0], (starts & 1u) != 0))
	{
		read_events();
		actions_pressed = 0;
		if (pause_requested)
		{
			pause_requested = false;
			console_lan_quit();
			return;
		}
		show_frame();
		wait_for_frame();
	}
}
#endif

static void on_frame_done(void)
{
	read_events();
#ifdef SSRIDERS_CONSOLE
	if (script)
	{
		/* (a script's controls are the players': the console puts them on their slots. They are kept apart from
		   what the console put on the board over them, as the headless keeps them) */
		uint8_t players[CONTROL_PLAYERS];

		memcpy(ssriders_board.players, script_players, sizeof(script_players));
		ssriders_script_apply(script, ssriders_board.frame);
		memcpy(script_players, ssriders_board.players, sizeof(script_players));
		for (int player = 0; player < CONTROL_PLAYERS; player++)
			players[player] = (uint8_t)(~ssriders_board.players[player] & 0x3Fu);
		console_controls(players, 0);
	}
	else if (console_lan_playing())
		lan_controls();
	else
		read_controls();
	console_wide_frame();    /* (WIDE: from the next frame drawn) */
#else
	if (script)
		ssriders_script_apply(script, ssriders_board.frame);
	else
		read_controls();
#endif
	game_end_frame();
#ifdef SSRIDERS_CONSOLE
	if (eeprom_lent && !console_lan_playing())
		eeprom_back();
#endif
	eeprom_frame();
#ifdef SSRIDERS_CONSOLE
	if (console_fast_forward())
	{
		/* (the console hurrying through: a frame in eight shown, no sound) */
		static unsigned skipped;

		if (++skipped % FAST_FORWARD_SHOWN != 0u)
			return;
		next_frame = SDL_GetPerformanceCounter();    /* (the pace from here: wait_for_frame is not reached) */
		show_frame();
		return;
	}
#endif
	queue_sound();
	if (hashes)
		fprintf(hashes, "%" PRIu64 " %016" PRIx64 "\n", ssriders_board.frame, ssriders_state_hash());
	if (video_hashes)
		fprintf(video_hashes, "%" PRIu64 " %016" PRIx64 "\n", ssriders_board.frame, ssriders_video_hash(&frame_drawn));
	if (sound_hashes)
		fprintf(sound_hashes, "%" PRIu64 " %016" PRIx64 " %016" PRIx64 "\n", ssriders_board.frame,
			ssriders_sound_samples_hash(), ssriders_sound_state_hash());
	show_frame();
#ifdef SSRIDERS_CONSOLE
	if (pause_requested && console_lan_playing())
		console_lan_quit();    /* (a LAN game has no pause) */
	else if (pause_requested && console_can_pause())
		run_pause();
	pause_requested = false;
	if (console_lan_reset_wanted())
	{
		program_stop();    /* (a LAN game's start: the program again from its start, main's) */
		return;
	}
	if (console_settings.changed)
	{
		console_settings.changed = false;
		if (!console_lan_playing())    /* (a LAN game's are the host's: none saved) */
			console_settings_save();
		apply_vsync();    /* (VSYNC as the settings say, the window kept) */
	}
	if (console_quit_requested())
	{
		program_stop();    /* (the menus' EXIT: the program ends) */
		return;
	}
#endif
	if (script && script_frames && ssriders_board.frame >= script_frames)
		program_stop();
	else if (!fast)
		wait_for_frame();
}

/* ---- the start ---- */

/* The executable's folder (with its separator); the caller frees it (SDL_free) */
static char *base_folder(void)
{
	const char *base = SDL_GetBasePath();    /* (SDL's own text: a copy of it) */

	return base ? SDL_strdup(base) : NULL;
}

#if !defined(__SWITCH__) && !defined(__ANDROID__) && !defined(SDL_PLATFORM_IOS) && !defined(SSRIDERS_HANDHELD)
/* RecompLauncher's folder for what the game writes (RECOMPLAUNCHER_DATA, its {data}: recompdata in the game's folder,
   made before it starts the game), with its separator; NULL when the game is not started by it. The caller frees it
   (SDL_free) */
static char *launcher_folder(void)
{
	const char *data = SDL_getenv("RECOMPLAUNCHER_DATA");
	size_t length = data ? strlen(data) : 0;
	char *folder;

	if (length == 0 || (folder = SDL_malloc(length + 2)) == NULL)
		return NULL;
	memcpy(folder, data, length + 1);
	if (data[length - 1] != '/' && data[length - 1] != '\\')
		memcpy(folder + length, "/", 2);
	return folder;
}
#endif

/* Where the game keeps what it writes (the first run's pack, the controls): where RecompLauncher says when it starts
   the game (launcher_folder); else beside the executable on Windows, elsewhere the user's own folder for the game
   (SDL_GetPrefPath), as the executable's may not be written. The caller frees it (SDL_free) */
static char *saves_folder(void)
{
#ifdef __SWITCH__
	return SDL_strdup(SWITCH_FOLDER "/");
#elif defined(__ANDROID__)
	return SDL_GetPrefPath("", PREF_NAME);    /* (the app's own folder, its internal storage) */
#elif defined(SDL_PLATFORM_IOS)
	return ios_documents();    /* (the app's Documents, the Files app's: the player can see and keep them) */
#elif defined(SSRIDERS_HANDHELD)
	return base_folder();    /* (a handheld's: the game's folder on its card) */
#else
	char *launcher = launcher_folder();

	if (launcher)
		return launcher;
#ifdef _WIN32
	return base_folder();
#else
	return SDL_GetPrefPath("", PREF_NAME);
#endif
#endif
}

/* The log into FILE_NAME.log in 'folder' (with its separator), the last runs' moved before it to FILE_NAME.1.log and
   FILE_NAME.2.log, the older ones dropped */
static void log_into(const char *folder)
{
	char path[1100], older[1100];

	for (int run = LOG_RUNS - 1; run > 0; run--)
	{
		snprintf(older, sizeof(older), "%s" FILE_NAME ".%d.log", folder, run);
		if (run > 1)
			snprintf(path, sizeof(path), "%s" FILE_NAME ".%d.log", folder, run - 1);
		else
			snprintf(path, sizeof(path), "%s" FILE_NAME ".log", folder);
		remove(older);
		rename(path, older);
	}
	snprintf(path, sizeof(path), "%s" FILE_NAME ".log", folder);
	if (freopen(path, "w", stderr))
		setvbuf(stderr, NULL, _IONBF, 0);
}

/* The log: on Windows a game started with nowhere for its standard error to go (from Explorer, not a terminal), and on
   Linux and macOS one whose standard error is not a terminal (a launcher's, the Finder's), writes it to FILE_NAME.log
   in the folder of what the game keeps: what stopped a game reaches the player, who can send it; on the Switch, which
   has no console (and SDL no message boxes there), always, in its folder on the SD card; on Android always, in the
   app's folder on the storage; on the Anbernic, where its launcher sends it. Each keeps the last runs' too */
static void open_log(void)
{
#ifdef __SWITCH__
	mkdir("sdmc:/switch", 0777);
	mkdir(SWITCH_FOLDER, 0777);
	log_into(SWITCH_FOLDER "/");
#elif defined(__ANDROID__)
	/* (Android's standard error goes nowhere: the log in the app's folder on the storage, Android/data/<the
	   app>/files, where the player can read it) */
	if (SDL_GetAndroidExternalStoragePath())
	{
		char folder[1100];

		snprintf(folder, sizeof(folder), "%s/", SDL_GetAndroidExternalStoragePath());
		log_into(folder);
	}
#elif defined(SDL_PLATFORM_IOS)
	{
		/* (an app's standard error reaches no one: the log in its Documents, where the player puts the ROM set and the
		   Files app shows it) */
		char *documents = ios_documents();

		log_into(documents ? documents : "");
		SDL_free(documents);
	}
#elif defined(_WIN32)
	if (_fileno(stderr) < 0)
	{
		char *saves = saves_folder();

		log_into(saves ? saves : "");
		SDL_free(saves);
	}
#elif !defined(SSRIDERS_HANDHELD)
	if (!isatty(fileno(stderr)))
	{
		char *saves = saves_folder();

		log_into(saves ? saves : "");
		SDL_free(saves);
	}
#endif
}

static bool exists(const char *path)
{
	FILE *probe = fopen(path, "rb");

	if (!probe)
		return false;
	fclose(probe);
	return true;
}

static void fail(const char *message)
{
	fprintf(stderr, "%s\n", message);
#ifdef __SWITCH__
	{
		/* (the Switch's SDL has no message box: libnx's text console, before any window, till + is pressed) */
		PadState pad;

		consoleInit(NULL);
		padConfigureInput(1, HidNpadStyleSet_NpadStandard);
		padInitializeDefault(&pad);
		printf("%s\n\n%s\n\nPress + to leave.\n", TITLE, message);
		while (appletMainLoop())
		{
			padUpdate(&pad);
			if (padGetButtonsDown(&pad) & HidNpadButton_Plus)
				break;
			consoleUpdate(NULL);
		}
		consoleExit(NULL);
	}
#else
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, TITLE, message, NULL);
#endif
	exit(1);
}

#ifdef SSRIDERS_HANDHELD
/* A device's own folder, where the player puts the ROM set (or a pack) and the pack is made: the Switch's
   sdmc:/switch/ssriders/, the handheld's PORTS folder (beside the executable), Android's app folder on its storage
   (Android/data/<the app>/files/, where its log is), iOS's app's Documents. The caller frees it (SDL_free) */
static char *device_folder(void)
{
#ifdef __SWITCH__
	return SDL_strdup("sdmc:/switch/ssriders/");
#elif defined(__ANDROID__)
	const char *storage = SDL_GetAndroidExternalStoragePath();
	const size_t length = storage ? strlen(storage) + 2 : 1;
	char *folder = SDL_malloc(length);

	if (folder)
		snprintf(folder, length, "%s%s", storage ? storage : "", storage ? "/" : "");
	return folder;
#elif defined(SDL_PLATFORM_IOS)
	return ios_documents();
#else
	return base_folder();
#endif
}
#endif

#ifdef __ANDROID__
static const char no_pack_in_apk[] = "";    /* (load_apk_pack: the APK carries no pack, a release's) */

/* Android's pack, in the APK's assets: no file, so read whole through SDL's files and loaded from its bytes. NULL,
   no_pack_in_apk, or what is wrong. (The runtime has to hook the sound program's data after such a load, as its
   game_load does: ports/sdl/REPORT.md) */
static const char *load_apk_pack(void)
{
	static const game_assets_memory into[GAME_ASSETS_REGIONS] = {
		[GAME_ASSETS_SOUND] = { game_sound, NULL }, [GAME_ASSETS_TILES] = { game_tiles, NULL },
		[GAME_ASSETS_SPRITES] = { game_sprites, NULL }, [GAME_ASSETS_SAMPLES] = { game_samples, NULL },
		[GAME_ASSETS_EEPROM] = { game_eeprom, NULL } };
	SDL_IOStream *packed = SDL_IOFromFile(GAME_ASSETS_PACK_FILE, "rb");
	const Sint64 size = packed ? SDL_GetIOSize(packed) : -1;
	uint8_t *bytes = size > 0 ? malloc((size_t)size) : NULL;
	size_t got = 0;
	const char *problem;

	if (!packed)
		return no_pack_in_apk;
	while (bytes && got < (size_t)size)
	{
		/* (its bytes as the asset manager hands them: maybe fewer than asked for at a time) */
		const size_t now = SDL_ReadIO(packed, bytes + got, (size_t)size - got);

		if (now == 0)
			break;
		got += now;
	}
	SDL_CloseIO(packed);
	problem = !bytes || got != (size_t)size ? "the assets pack cannot be read"
		: game_assets_pack_load_bytes_into(bytes, got, into);
	free(bytes);
	return problem;
}
#endif

#if defined(__ANDROID__) && defined(SSRIDERS_CONSOLE)
/* The console version reads its splash with fopen (console/draw.c), which does not reach the APK's assets: the
   splash copied into a folder of its own in the app's (apart from the assets' names, so the next APK's is read
   again). That folder, with its separator, or NULL */
static const char *apk_pictures(void)
{
	static char folder[1100];
	char *own = SDL_GetPrefPath("", PREF_NAME);
	char picture[1200];
	size_t size = 0;
	void *bytes;

	if (!own)
		return NULL;
	snprintf(folder, sizeof(folder), "%spictures/", own);
	SDL_free(own);
	bytes = SDL_LoadFile("chevimanports.bmp", &size);    /* (a relative path: the APK's assets) */
	if (bytes && SDL_CreateDirectory(folder))
	{
		snprintf(picture, sizeof(picture), "%schevimanports.bmp", folder);
		SDL_SaveFile(picture, bytes, size);
	}
	SDL_free(bytes);
	return folder;
}
#endif

/* Whether the folder 'path' has the files every extraction writes now (an older, incomplete one is passed over) */
static bool assets_complete(const char *path)
{
	static const char *const needed[] = { "data/layout.txt", "tiles/tiles.txt", "sprites/sprites.txt",
		"sound_data/layout.txt", "eeprom.txt" };
	char probe[1200];

	for (size_t file = 0; file < sizeof(needed) / sizeof(needed[0]); file++)
	{
		snprintf(probe, sizeof(probe), "%s/%s", path, needed[file]);
		if (!exists(probe))
			return false;
	}
	return true;
}

/* 'assets' in 'base' (with its separator) or in a folder above it (build/bin's executable finds the repository's),
   else in the current folder: its path in 'found' */
static bool find_assets_folder(const char *base, char *found, size_t size)
{
	char folder[1024];

	snprintf(folder, sizeof(folder), "%s", base ? base : "");
	for (int up = 0; up <= 3 && folder[0]; up++)
	{
		size_t length = strlen(folder);

		snprintf(found, size, "%sassets", folder);
		if (assets_complete(found))
			return true;
		/* the folder above: drop the last name and its separator */
		if (folder[length - 1] == '/' || folder[length - 1] == '\\')
			folder[--length] = 0;
		while (length && folder[length - 1] != '/' && folder[length - 1] != '\\')
			folder[--length] = 0;
	}
	snprintf(found, size, "assets");
	return assets_complete(found);
}

/* The game's assets loaded from where 'found' says: the pack beside the executable (beside the .app on macOS) or in
   the folder of what the game keeps (a device's: its own folder, the Switch's romfs before); else the folder
   'assets' (find_assets_folder); else the first run's pack, made from the player's ROM set (first_run.c), as it is
   when a pack found cannot be loaded (another version's). '*problem': NULL, or what went wrong loading 'found'.
   false when the first run's window was closed before a ROM set came */
static bool find_assets(char *found, size_t size, const char **problem)
{
	const char *base = SDL_GetBasePath();    /* (SDL's own text: not freed) */
#ifdef SSRIDERS_HANDHELD
	char *own = device_folder();
#else
	char *own = saves_folder();
#endif
	char beside_app[1100], stale[400] = "";
	const bool in_app = app_folder(base, beside_app, sizeof(beside_app)) != 0;
	const char *places[4];
	size_t count = 0;
	bool ready = false;

	*problem = NULL;
#ifdef __SWITCH__
	places[count++] = "romfs:/";
#endif
	places[count++] = base ? base : "";
	if (in_app)
		places[count++] = beside_app;
	if (own && (!base || strcmp(base, own) != 0))
		places[count++] = own;
	for (size_t place = 0; place < count && !ready; place++)
	{
		snprintf(found, size, "%s" GAME_ASSETS_PACK_FILE, places[place]);
		if (!exists(found))
			continue;
		if ((*problem = game_load(found)) == NULL)
			ready = true;
		else
		{
			/* (another version's, or not whole: made again from the ROM set, unless a good one is further on) */
			fprintf(stderr, "%s: %s\n", found, *problem);
			snprintf(stale, sizeof(stale), "%s", *problem);
			*problem = NULL;
		}
	}
#ifdef SSRIDERS_HANDHELD
	if (!ready && find_assets_folder(own, found, size))
#else
	if (!ready && find_assets_folder(base, found, size))
#endif
	{
		*problem = game_load(found);
		ready = true;
	}
	if (!ready)
	{
		snprintf(found, size, "%s" GAME_ASSETS_PACK_FILE, own ? own : (base ? base : ""));
#ifdef SSRIDERS_HANDHELD
		{
			/* (no window to drop a set on: the set in the device's folder, or a message that says to put it there) */
			char trouble[700], message[1400];

			if (!first_run_found(rom_set_option, own, NULL, NULL, found, trouble, sizeof(trouble)))
			{
				if (trouble[0])
					fail(trouble);
				snprintf(message, sizeof(message), "No ROM set: put ssriders.zip or ssriders.7z (MAME's ssriders set, "
					"4 Players ver EAC) in "
#ifdef SDL_PLATFORM_IOS
					"this game's folder (in the Files app: On My iPhone or iPad > " TITLE ")"
#else
					"%s"
#endif
					", and start the game again. The first start takes the game's assets out of it (some seconds)."
#ifndef SDL_PLATFORM_IOS
					, own ? own : "the game's folder"
#endif
					);
				fail(message);
			}
		}
		*problem = game_load(found);
		ready = true;
#else
		if (first_run(TITLE, base, in_app ? beside_app : NULL, own, found, stale[0] ? stale : NULL, rom_set_option))
		{
			*problem = game_load(found);
			ready = true;
		}
#endif
	}
	if (ready && !*problem)
		fprintf(stderr, "Assets: %s\n", found);
	SDL_free(own);
	return ready;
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

#if !defined(__SWITCH__) && !defined(__ANDROID__) && !defined(SDL_PLATFORM_IOS) && !defined(SSRIDERS_HANDHELD)
/* --prepare --game=SET (or --game SET): RecompLauncher's setup step (recomplauncher.json's prepare). The assets pack
   made from the ROM set SET in the folder of what the game keeps (saves_folder: the launcher's {data}), with no window
   and before SDL starts, how far it is on the standard output as the launcher reads it ("progress 0.3 ..."). 0 when
   the pack is there (made, or already this version's); PREPARE_NO_SET without --game and no pack; PREPARE_WRONG_SET
   when no pack came out of SET, said in the launcher's "wrong-input game" line */
static int prepare(int argc, char **argv)
{
	const char *given = NULL;
	char *saves = saves_folder();
	char pack[1100], problem[700];

	for (int index = 1; index < argc; index++)
		if (strcmp(argv[index], "--game") == 0 && index + 1 < argc)
			given = argv[++index];
		else if (strncmp(argv[index], "--game=", 7) == 0)
			given = argv[index] + 7;
	snprintf(pack, sizeof(pack), "%s" GAME_ASSETS_PACK_FILE, saves ? saves : "");
	SDL_free(saves);
	printf("progress 0.1 Looking for the game's assets\n");
	fflush(stdout);
	if (exists(pack) && game_load(pack) == NULL)
	{
		printf("progress 1 Already built\n");
		return 0;
	}
	if (!given)
	{
		printf("--prepare takes the ROM set: --game=ssriders.zip\n");
		return PREPARE_NO_SET;
	}
	printf("progress 0.3 Taking the graphics and sounds out of the ROM set\n");
	fflush(stdout);
	if (!first_run_found(given, NULL, NULL, NULL, pack, problem, sizeof(problem)))
	{
		printf("wrong-input game %s%sPick MAME's ssriders set (4 Players ver EAC): ssriders.zip, ssriders.7z or its"
			" folder.\n", problem[0] ? problem : "No ROM set there", ". ");
		return PREPARE_WRONG_SET;
	}
	printf("progress 1 The graphics and sounds are ready\n");
	return 0;
}
#endif

int main(int argc, char **argv)
{
	char assets_path[1100];
	const char *assets = NULL;
	const char *pack_path = NULL;
	const char *script_path = NULL;
	const char *eeprom_option = NULL;    /* --eeprom: its file, a script's run too */
	const char *problem = NULL;
	bool service = false;
	bool loaded = false;
	char message[1600];

#if !defined(__SWITCH__) && !defined(__ANDROID__) && !defined(SDL_PLATFORM_IOS) && !defined(SSRIDERS_HANDHELD)
	for (int index = 1; index < argc; index++)
		if (strcmp(argv[index], "--prepare") == 0)
			return prepare(argc, argv);    /* (no window, no SDL: the assets alone) */
#endif
	for (int index = 1; index < argc; index++)
	{
		if (strcmp(argv[index], "--script") == 0 && index + 1 < argc)
			script_path = argv[++index];
		else if (strcmp(argv[index], "--fast") == 0)
			fast = true;
		else if (strcmp(argv[index], "--hashes") == 0 && index + 1 < argc)
			hashes = open_output(argv[++index]);
		else if (strcmp(argv[index], "--video-hashes") == 0 && index + 1 < argc)
			video_hashes = open_output(argv[++index]);
		else if (strcmp(argv[index], "--sound-hashes") == 0 && index + 1 < argc)
			sound_hashes = open_output(argv[++index]);
		else if (strcmp(argv[index], "--service") == 0)
			service = true;
		else if (strcmp(argv[index], "--assets") == 0 && index + 1 < argc)
			assets = argv[++index];
		else if (strcmp(argv[index], "--game") == 0 && index + 1 < argc)
			rom_set_option = argv[++index];
		else if (strncmp(argv[index], "--game=", 7) == 0)
			rom_set_option = argv[index] + 7;
		else if (strcmp(argv[index], "--write-pack") == 0 && index + 1 < argc)
			pack_path = argv[++index];
		else if (strcmp(argv[index], "--eeprom") == 0 && index + 1 < argc)
			eeprom_option = argv[++index];
		else
			fail(USAGE);
	}
#ifdef __SWITCH__
	/* (the assets pack in the game's romfs; its settings and its log on the SD card: the Switch has no console, and
	   SDL no message boxes there) */
	romfsInit();
#endif
	open_log();    /* (what the game says, its failures among them: the log, where the platform has no console) */
#ifdef __ANDROID__
	SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");    /* (back is the game's, never the end) */
	SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");          /* (fingers are the touch controls, not the mouse) */
	SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
#endif
#ifdef SDL_PLATFORM_IOS
	SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");          /* (fingers are the touch controls, not the mouse) */
	SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
	SDL_SetHint(SDL_HINT_IOS_HIDE_HOME_INDICATOR, "2");     /* (dimmed, and a first swipe from the bottom only shows it) */
	SDL_SetHint(SDL_HINT_AUDIO_CATEGORY, "playback");       /* (AVAudioSession's playback: heard with the ringer off) */
#endif
	add_mappings();
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_EVENTS))
	{
		snprintf(message, sizeof(message), "The window cannot be opened: %s", SDL_GetError());
		fail(message);
	}
	{
		int mappings = 0;

		SDL_free(SDL_GetGamepadMappings(&mappings));
		fprintf(stderr, "SDL %d.%d.%d\n", SDL_VERSIONNUM_MAJOR(SDL_GetVersion()),
			SDL_VERSIONNUM_MINOR(SDL_GetVersion()), SDL_VERSIONNUM_MICRO(SDL_GetVersion()));
		fprintf(stderr, "Game controllers: %d mappings\n", mappings);
	}
#ifdef SDL_PLATFORM_IOS
	SDL_AddEventWatch(ios_app_events, NULL);    /* (the background, as it comes: nothing drawn there) */
	SDL_DisableScreenSaver();                   /* (no dimming nor locking while a game controller plays) */
#endif
	if (!script_path)
	{
		/* (a script's controls are its own: no controls.ini read or written) */
		char *saves = saves_folder();
		char controls_path[1100];

		snprintf(controls_path, sizeof(controls_path), "%s" CONTROLS_FILE, saves ? saves : "");
		SDL_free(saves);
		controls_open(controls_path);
	}
#ifdef SSRIDERS_CONSOLE
	if (!script_path)
	{
		/* (the console's settings, before the window is made: its size and full screen come from them) */
		char *saves = saves_folder();
		char settings_path[1100];

		snprintf(settings_path, sizeof(settings_path), "%s" SETTINGS_FILE, saves ? saves : "");
		SDL_free(saves);
		console_settings_open(settings_path);
#ifdef SSRIDERS_HANDHELD
		console_settings.full_screen = true;    /* (a device's screen, whole: apply_settings never makes it a window) */
#endif
#ifdef SSRIDERS_SCREEN_WIDE
		console_settings.wide = WIDE_AUTO;    /* (a device's screen: WIDE as its shape asks, follow_screen) */
#endif
	}
#endif
#ifdef __ANDROID__
	if ((problem = load_apk_pack()) != no_pack_in_apk)
	{
		snprintf(assets_path, sizeof(assets_path), "the APK's " GAME_ASSETS_PACK_FILE);
		assets = assets_path;
		loaded = true;
	}
#endif
	if (!loaded)
	{
		if (assets)
			problem = game_load(assets);
		else
		{
			if (!find_assets(assets_path, sizeof(assets_path), &problem))
			{
				/* (the first run's window closed before a ROM set came) */
				SDL_Quit();
				return 0;
			}
			assets = assets_path;
		}
	}
	if (problem)
	{
		snprintf(message, sizeof(message), "The game's assets in %s cannot be read: %s", assets, problem);
		fail(message);
	}
	if (pack_path)
	{
		if ((problem = game_assets_pack_write(pack_path)) != NULL)
		{
			snprintf(message, sizeof(message), "%s: %s", pack_path, problem);
			fail(message);
		}
		SDL_Quit();
		return 0;
	}
	if (script_path)
	{
		char error[256];

		script = ssriders_script_load(script_path, error, sizeof(error));
		if (!script)
			fail(error);
		script_frames = ssriders_script_frames(script);
	}

#ifdef __SWITCH__
	/* (the Switch's screen, whole. OPENGL: devkitPro's SDL 3 loads EGL only for a window that asks for it) */
	window = SDL_CreateWindow(TITLE, 1280, 720, SDL_WINDOW_OPENGL);
#elif defined(SSRIDERS_HANDHELD_KEYS)
	window = SDL_CreateWindow(TITLE, 640, 480, SDL_WINDOW_FULLSCREEN);    /* (the handheld's, whole) */
#elif defined(__ANDROID__)
	/* (the phone's whole screen: full screen is SDL's immersive mode, the system's bars hidden) */
	window = SDL_CreateWindow(TITLE, 1280, 720, SDL_WINDOW_FULLSCREEN);
#elif defined(SDL_PLATFORM_IOS)
	/* (the whole screen at its own pixels, the status bar hidden (BORDERLESS)) */
	window = SDL_CreateWindow(TITLE, 1280, 720, SDL_WINDOW_FULLSCREEN | SDL_WINDOW_BORDERLESS
		| SDL_WINDOW_HIGH_PIXEL_DENSITY);
#else
#ifdef SSRIDERS_CONSOLE
	/* (the console's window: the picture as many times window_scale says, full screen put on after it is made) */
	window = SDL_CreateWindow(TITLE, view_width() * console_settings.window_scale,
		SSRIDERS_VIDEO_HEIGHT * console_settings.window_scale, SDL_WINDOW_RESIZABLE);
#else
	window = SDL_CreateWindow(TITLE, SSRIDERS_VIDEO_WIDTH * WINDOW_SCALE, SSRIDERS_VIDEO_HEIGHT * WINDOW_SCALE,
		SDL_WINDOW_RESIZABLE);
#endif
#endif
	/* (the platform's first renderer that starts, SDL's own in software the last of them: Direct3D 11 on Windows;
	   SDL_RENDER_DRIVER in the environment still chooses, and the log says which one came) */
	renderer = window ? SDL_CreateRenderer(window, NULL) : NULL;
	if (renderer)
		fprintf(stderr, "Renderer: %s\n", SDL_GetRendererName(renderer));
	texture = renderer ? SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING,
		SHOWN_WIDTH, SSRIDERS_VIDEO_HEIGHT) : NULL;
	if (!texture)
	{
		snprintf(message, sizeof(message), "The window cannot be opened: %s", SDL_GetError());
		fail(message);
	}
	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
#ifdef SSRIDERS_TOUCH
	{
#ifdef __ANDROID__
		const char *base = "";    /* (the APK's assets, which SDL's files read by a relative path) */
#else
		const char *base = SDL_GetBasePath();
#endif

		touch_open(renderer, base ? base : "");
	}
#endif
	SDL_RaiseWindow(window);    /* (the keyboard's: after the first run's window closed, another may have had it) */

	if ((problem = game_reset(service, true)) != NULL)
	{
		snprintf(message, sizeof(message), "The game does not start: %s", problem);
		fail(message);
	}
	service_held = service;
	if (!script_path || eeprom_option)
		eeprom_open(eeprom_option);    /* (game_reset put the factory's there) */
	/* the window always draws, so the video is always on, as the headless game with --video-hashes */
	ssriders_video_reset();
	program_vblank_end = on_vblank_end;
	program_vblank_start = on_vblank_start;
#ifdef SSRIDERS_CONSOLE
	{
		/* (the splash's picture, beside the executable) */
#ifdef __SWITCH__
		const char *base = "romfs:/";    /* (the .nsp's or the .nro's own files, CONTROLS' buttons with them) */
#elif defined(__ANDROID__)
		const char *base = apk_pictures();    /* (the splash out of the APK) */
#else
		const char *base = SDL_GetBasePath();
#endif

		if (!console_attach(base))
			fprintf(stderr, "%schevimanports.bmp cannot be read: the splash is left black\n", base ? base : "");
#ifdef __ANDROID__
		load_prompts("");    /* (SDL reads the APK's assets by a relative path) */
#else
		load_prompts(base);
#endif
	}
#endif
	apply_vsync();
	open_audio();
	if (script)
		ssriders_script_apply(script, 0);
#ifdef SSRIDERS_CONSOLE
	memcpy(script_players, ssriders_board.players, sizeof(script_players));
#endif
	program_frame_done = on_frame_done;
	program_run();
#ifdef SSRIDERS_CONSOLE
	while (console_lan_reset_wanted())
	{
		/* (a LAN game: the board reset, the console as at power-on with the host's settings, the program from its
		   start, on every device alike) */
		eeprom_lend();    /* (before the reset takes the board's) */
		if ((problem = game_reset(false, true)) != NULL)
		{
			snprintf(message, sizeof(message), "The game does not start: %s", problem);
			fail(message);
		}
		ssriders_video_reset();
		console_lan_begin();
		if (audio)
			SDL_ClearAudioStream(audio);
		next_frame = 0;
		pause_requested = false;
		program_run();
	}
#endif
	eeprom_save();

	if (hashes)
		fclose(hashes);
	if (video_hashes)
		fclose(video_hashes);
	if (sound_hashes)
		fclose(sound_hashes);
	ssriders_script_free(script);
	if (audio)
		SDL_DestroyAudioStream(audio);    /* (its device with it) */
	if (crt_overlay)
		SDL_DestroyTexture(crt_overlay);
	if (scaled)
		SDL_DestroyTexture(scaled);
	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
#ifdef __SWITCH__
	romfsExit();
#endif
#ifdef __ANDROID__
	exit(0);    /* (the app's process ends with the game: Android would start the next one in it, as this one left it) */
#endif
	return 0;
}
