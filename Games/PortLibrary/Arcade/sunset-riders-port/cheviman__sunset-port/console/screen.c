/**
 *    Name:        screen.c
 *    Description: the menu's screen: the attract's title, or (menu_screen in ssriders.ini, to choose with Sebas) the
 *                 WANTED poster or a stage's scenery of the attract's first demo, held
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The two demo pictures are the game's own, played by its attract's demo step with its recorded inputs, behind a
 *    black screen until the one wanted is whole, and then held as the title is: the attract's step no longer runs.
 */
#include "console_internal.h"

#define DEMO_POSTER_SCENE    2u      /* the demo's game_scene of the WANTED poster, ... */
#define DEMO_POSTER_STEP     1u      /* ... its screen set up, ... */
#define DEMO_POSTER_SUBSTEP  4u      /* ... and held on a countdown: */
#define DEMO_POSTER_SHOWN    0xA0u   /* ... faded in with this left of it */
#define DEMO_PLAY_SCENE      4u      /* ... of the stage */
#define SCENERY_FRAMES       180     /* the stage's frames before it is held: the riders in */
#define FIXED_LAYER_BYTES    0x1000u /* the fixed layer's cells (the tile RAM's first page): the demo's boxes and */
#define FIXED_BLANK          0x10u   /* GAME OVER, blanked with its blank cell's code (clear_tile_ram's) */
#define HEADING_Y            40
#define SCENERY_KEEP         150     /* of 256: the scenery behind the letters */
#define POSTER_KEEP          88      /* ... and the poster behind the menu's lines */
#define LINES_X              72      /* the shade behind them */
#define LINES_WIDTH          (SSRIDERS_VIDEO_WIDTH - 2 * LINES_X)

static bool in_demo(void)
{
	return (uint8_t)mode_step == ATTRACT_DEMO;
}

static uint32_t poster_left(void)
{
	return ((uint32_t)substep_timer << 8) | scene_subsubstep;
}

static bool poster_waiting(void)
{
	return game_scene == DEMO_POSTER_SCENE && scene_step == DEMO_POSTER_STEP && scene_substep == DEMO_POSTER_SUBSTEP;
}

/* Whether the menu's picture is whole: it is held from here */
static bool screen_still(void)
{
	if (!in_demo())
		return console_title_still();
	if (console_settings.menu_screen == MENU_SCREEN_POSTER)
		return poster_waiting() && poster_left() <= DEMO_POSTER_SHOWN;
	return game_scene == DEMO_PLAY_SCENE && console.screen_frames >= SCENERY_FRAMES;
}

bool screen_demo_building(void)
{
	return in_demo() && !screen_still();
}

void screen_open(void)
{
	console_show_title();
	console.song_asked = false;    /* (the menus' song again, over what played) */
	console.screen_frames = 0;
	if (console_settings.menu_screen != MENU_SCREEN_TITLE)
	{
		demo_number = 0u;    /* (the first demo's: stage 1) */
		console_attract_step(ATTRACT_DEMO);
	}
}

void screen_leave(void)
{
	if (in_demo())
		console_show_title();    /* (the demo's players and stage gone) */
}

bool screen_frame(void)
{
	if (in_demo() && console_settings.menu_screen == MENU_SCREEN_SCENERY)
	{
		if (poster_waiting() && poster_left() > 1u)
		{
			substep_timer = 0u;    /* (its poster is not the picture wanted: on to the stage) */
			scene_subsubstep = 1u;
		}
		else if (game_scene == DEMO_PLAY_SCENE)
		{
			if (console.screen_frames < SCENERY_FRAMES)
				console.screen_frames++;
			else
				for (uint32_t at = 0u; at < FIXED_LAYER_BYTES; at++)
					io_write8(TILE_RAM + at, (at & 1u) ? FIXED_BLANK : 0u);
		}
	}
	return !screen_still();
}

void screen_overlay(console_picture *picture, int lines_top, int lines_height)
{
	const int width = SSRIDERS_VIDEO_WIDTH + picture->left + picture->right;

	if (!in_demo())
		return;
	if (screen_demo_building())
	{
		draw_fill(picture, -picture->left, 0, width, SSRIDERS_VIDEO_HEIGHT, 0x000000u);
		return;
	}
	if (console_settings.menu_screen == MENU_SCREEN_SCENERY)
	{
		draw_shade(picture, -picture->left, 0, width, SSRIDERS_VIDEO_HEIGHT, SCENERY_KEEP);
		if (console.page == PAGE_MENU)
			draw_text_centred(picture, HEADING_Y, 2, INK_HEADING, "SUNSET RIDERS");
	}
	else if (console.page == PAGE_MENU)
		draw_shade(picture, LINES_X, lines_top, LINES_WIDTH, lines_height, POSTER_KEEP);
}
