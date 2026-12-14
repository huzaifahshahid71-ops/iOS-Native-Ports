/**
 *    Name:        presentation.c
 *    Description: the console version's presentation: the game's Konami logo with stage 1's stampede running across
 *                 it, then the ChevimanPorts splash
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The logo is the attract mode's own step. Once it is whole the game's step stands still and the cattle cross it,
 *    drawn with the game's sprites: the cells, the two pieces and the stride of stage 1's stampede (as its demo draws
 *    them, 8 poses of 3 frames, 2.5 pixels a frame), their palettes copied from the program's data. They are written
 *    as bare sprites into free blocks of the sprite RAM (the object's flags 0), not as the engine's objects: the
 *    logo's step would animate those with its own (update_active_sprite_objects).
 */
#include "console_internal.h"

#define COWS            6
#define COW_BLOCK       6             /* the first of its blocks in the sprite RAM: the cow's, then its dust's */
#define COW_SPACING     56            /* pixels between one cow and the next */
#define COW_ENTRY       464           /* sprite x of a cow just past the board's right edge (128 pixels out of sight) */
#define COW_EXIT        40            /* ... and of one gone past its left edge (WIDE: its columns further at each) */
#define COW_SPEED_HALF  5             /* half pixels a frame */
#define STRIDE_FRAMES   3
#define BACK_ROW        122           /* the screen rows of the two lines of cattle */
#define FRONT_ROW       170
#define ROW_TO_Y(row)   (240 - (row)) /* a sprite's y for the screen row of its centre */
#define COW_COLOUR      0x84          /* the shadow bit and the cows' first palette; priority over the logo */
#define COW_PALETTES    4
#define PALETTE_BANK    36            /* where stage 1 puts them: 0x140000 + 32 * bank */

#define LOGO_SCENE      2u            /* the logo's step: its game_scene and ... */
#define LOGO_WHOLE      5u            /* ... the scene_subsubstep with the logo whole */
#define LOGO_MOST       600u          /* frames at most before the cattle come anyway */

#define SPLASH_FADE     20u
#define SPLASH_HOLD     120u

#define SKIPS (ACTION_BIT(ACTION_START) | ACTION_BIT(ACTION_ACCEPT) | ACTION_BIT(ACTION_BACK))

enum { PART_BEGIN, PART_LOGO, PART_STAMPEDE, PART_SPLASH };

static struct
{
	int part;
	uint32_t frame;      /* frames of this part */
	uint8_t region;      /* region_variant as the game had it */
} show;

/* The cow's stride: its first cell, its dust's size, cell and place behind it */
static const struct
{
	uint16_t cow, dust_attribute, dust;
	int16_t dust_x;
} stride[8] = {
	{ 0x1000, 0xD100, 0x1100, -40 }, { 0x1020, 0xD100, 0x1102, -40 }, { 0x1040, 0xD100, 0x1104, -48 },
	{ 0x1060, 0xD000, 0x1106, -50 }, { 0x1080, 0xD000, 0x1107, -48 }, { 0x10A0, 0xD100, 0x1108, -48 },
	{ 0x10C0, 0xD100, 0x110A, -48 }, { 0x10E0, 0xD100, 0x110C, -40 },
};

static const int bounce[8] = { 0, 1, 2, 3, 2, 1, 0, -1 };

/* One sprite of the K053245 into the block's words (+0, +4 ... +18), no object in the block */
static void write_sprite(int block, uint16_t attribute, uint16_t cell, int x, int y, uint16_t colour)
{
	const uint32_t at = SSRIDERS_SPRITE_RAM + 0x80u * (uint32_t)block;

	BOARD16(at + 0x00u) = attribute;
	BOARD16(at + 0x02u) = 0u;                  /* (the object's flags) */
	BOARD16(at + 0x04u) = cell;
	BOARD16(at + 0x08u) = (uint16_t)y;
	BOARD16(at + 0x0Cu) = (uint16_t)x;
	BOARD16(at + 0x10u) = 0x40u;               /* (full size, both ways) */
	BOARD16(at + 0x14u) = 0u;
	BOARD16(at + 0x18u) = colour;
}

static void load_cow_palettes(void)
{
	for (uint32_t at = 0u; at < COW_PALETTES * 32u; at += 4u)
		mem_write32(0x140000u + PALETTE_BANK * 32u + at, mem_read32(palettes_00e7cc_ADDRESS + at));
}

/* The cattle 't' frames after the first came in, across the board's columns and WIDE's 'side' more at each edge;
   false once the last has gone */
static bool stampede(uint32_t t, int side)
{
	bool any = false;

	load_cow_palettes();
	for (int cow = 0; cow < COWS; cow++)
	{
		const int x = (2 * (COW_ENTRY + side + cow * COW_SPACING) - COW_SPEED_HALF * (int)t) / 2;
		const int pose = (int)(t + 5u * (uint32_t)cow) / STRIDE_FRAMES % 8;
		const int y = ROW_TO_Y(cow & 1 ? FRONT_ROW : BACK_ROW) + bounce[(t + 3u * (uint32_t)cow) & 7u];
		const uint16_t colour = (uint16_t)(COW_COLOUR + cow % COW_PALETTES);
		/* (each sprite its own priority code, in the attribute's low bits) */
		const uint16_t code = (uint16_t)(4 + 2 * cow);
		const int block = COW_BLOCK + 2 * cow;

		if (x < COW_EXIT - side)
		{
			BOARD16(SSRIDERS_SPRITE_RAM + 0x80u * (uint32_t)block) = 0u;
			BOARD16(SSRIDERS_SPRITE_RAM + 0x80u * (uint32_t)(block + 1)) = 0u;
			continue;
		}
		any = true;
		write_sprite(block, (uint16_t)(0xDB00u | code), stride[pose].cow, x, y, colour);
		write_sprite(block + 1, (uint16_t)(stride[pose].dust_attribute | (code + 1u)), stride[pose].dust,
			x + stride[pose].dust_x, y + 40, colour);
	}
	return any;
}

/* The layers' priorities, their scroll and no dimming as the attract's ranking leaves them to the logo
   (set_up_ranking_screen): at power-on they are the boot's, layers A and B the other way round, and the logo is
   drawn behind black */
static void layers_before_the_logo(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(PRIORITY_5C070B, 0x26u);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	board_output &= 0xFu;
	io_write8(IO_1C0301, board_output);
	init_scroll_state(&ignored, &ignored_2);
	apply_screen_flip();
}

static void next_part(int part)
{
	show.part = part;
	show.frame = 0u;
}

void presentation_start(void)
{
	next_part(PART_BEGIN);
}

int presentation_frame(uint32_t actions)
{
	const int side = console_wide_presentation();

	if (show.part != PART_BEGIN)
		demo_sounds = 1u;    /* (the logo's jingle, whatever DEMO SOUND says: console_apply_settings puts it back) */
	if (actions & SKIPS)
	{
		if (show.part != PART_BEGIN)
			region_variant = show.region;
		return PRESENTATION_SKIPPED;
	}
	switch (show.part)
	{
	case PART_BEGIN:
		show.region = region_variant;
		region_variant = 0u;    /* (set, the attract skips the logo) */
		demo_sounds = 1u;
		layers_before_the_logo();
		console_attract_step(ATTRACT_KONAMI);
		next_part(PART_LOGO);
		return PRESENTATION_GAME;
	case PART_LOGO:
		if ((uint8_t)mode_step == ATTRACT_KONAMI && !(game_scene == LOGO_SCENE && scene_subsubstep >= LOGO_WHOLE)
			&& ++show.frame <= LOGO_MOST)
			return PRESENTATION_GAME;
		next_part(PART_STAMPEDE);
		return PRESENTATION_HOLD;
	case PART_STAMPEDE:
		if (!stampede(show.frame++, side))
			next_part(PART_SPLASH);
		return PRESENTATION_HOLD;
	default:
		if (++show.frame < 2u * SPLASH_FADE + SPLASH_HOLD)
			return PRESENTATION_HOLD;
		region_variant = show.region;
		return PRESENTATION_OVER;
	}
}

void presentation_overlay(console_picture *picture)
{
	uint32_t brightness = 256u;

	/* (the board's power-on screens before the first attract frame stay out of sight) */
	if (show.part == PART_BEGIN)
	{
		draw_fill(picture, -picture->left, 0, picture->left + SSRIDERS_VIDEO_WIDTH + picture->right,
			SSRIDERS_VIDEO_HEIGHT, 0x000000u);
		return;
	}
	if (show.part != PART_SPLASH)
		return;
	if (show.frame < SPLASH_FADE)
		brightness = 256u * show.frame / SPLASH_FADE;
	else if (show.frame > SPLASH_FADE + SPLASH_HOLD)
		brightness = 256u * (2u * SPLASH_FADE + SPLASH_HOLD - show.frame) / SPLASH_FADE;
	draw_splash(picture, (int)brightness);
}
