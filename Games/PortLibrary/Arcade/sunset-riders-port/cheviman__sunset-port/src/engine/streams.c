/**
 *    Name:        engine/streams.c
 *    Description: the command streams the objects and scenes run
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stage script command: reads a word from the script stream, uses it as an index into a table of x
   offsets, stores that value as base_offset_x of the object's second and third blocks and moves the
   stream on past the word. */
void frame_command_set_two_part_base_offsets(uint32_t object, uint32_t *p_stream_value, uint32_t *p_table_pointer, uint32_t *p_stream_pointer)
{
	uint16_t stream_value = 0;

	*p_table_pointer = two_part_base_x_offsets_ADDRESS;
	stream_value = (uint16_t)(mem_read16(*p_stream_pointer) << 1);
	OBJECT(object + 0x80u)->base_offset_x = TABLE16(two_part_base_x_offsets, (uint32_t)(int16_t)stream_value);
	OBJECT(object + 0x100u)->base_offset_x = TABLE16(two_part_base_x_offsets, (uint32_t)(int16_t)stream_value);
	fetch_x_offset_0_7 = stream_value;
	*p_stream_pointer += 2u;
	*p_stream_value = (*p_stream_value & 0xFFFF0000u) | stream_value;
}

/* Sets draw_order on the object and on the three blocks after it from a table of y limits: it takes the
   first entry whose limit is not above the object's y (the entry after the sixth when none is) and
   returns that entry's offset in the table. */
uint32_t set_draw_order_from_y(uint32_t object)
{
	uint8_t draw_order = 0;
	uint16_t count = 0, y = 0;
	uint32_t table_offset = 0;
	uint16_t rows_left = 0;

	y = OBJECT(object)->y;
	table_offset = 0u;
	count = 5u;
	fetch_x_offset_16_31 = 5u;
	do
	{
		if ((int16_t)TABLE16(y_draw_order_limit_pairs, 0x2u + (uint32_t)(int16_t)table_offset) <= (int16_t)y)
			break;
		table_offset = (uint16_t)(table_offset + 4u);
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
	draw_order = TABLE16(y_draw_order_limit_pairs, (uint32_t)(int16_t)table_offset);
	OBJECT(object)->draw_order = draw_order;
	OBJECT(object + 0x80u)->draw_order = draw_order;
	OBJECT(object + 0x100u)->draw_order = draw_order;
	OBJECT(object + 0x180u)->draw_order = draw_order;
	probe_tile_kind_0_15 = y;
	ground_distance_0_7 = table_offset;
	return table_offset;
}

/* Stage script command: clears the owner object's mirrored flag, then raises the colour_override of the
   block the script is running on by two, as frame_command_raise_colour_override does. */
void frame_command_unmirror_and_raise_colour_override(uint32_t object, uint32_t stream_data)
{
	OBJECT(object)->mirrored = 0u;
	frame_command_raise_colour_override(stream_data);
}

/* Stage script command: raises the colour_override of the block the script is running on by two. */
void frame_command_raise_colour_override(uint32_t object)
{
	OBJECT(object)->colour_override += 2u;
}

/* Stage script command: lowers the colour_override of the block the script is running on by two. */
void frame_command_lower_colour_override(uint32_t object)
{
	OBJECT(object)->colour_override -= 2u;
}

/* Object script command: sets x_speed to 896 when its current value is under 1024 and to 1152 otherwise,
   then advances script_position. */
void set_x_speed_and_advance_script(uint32_t object)
{
	uint16_t x_speed = 0;

	x_speed = 0x480u;
	if ((uint16_t)OBJECT(object)->x_speed < 0x400u)
		x_speed = 0x380u;
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->script_position++;
	probe_x_8_15 = x_speed;
}

/* Stage script command: puts the block the script is running on at the source object's x plus 20 and y
   minus 1 (sprite_x, sprite_y and y), then clears bit 6 of its flags through
   frame_command_resume_sprite_drift. */
uint32_t frame_command_attach_layer_beside_object(uint32_t target_position, uint32_t source, uint32_t destination)
{
	target_position = (target_position & ~0xFFFFu) | OBJECT(source)->x;
	target_position = (target_position & ~0xFFFFu) | (uint16_t)(target_position + 0x14u);
	OBJECT(destination)->sprite_x = target_position;
	target_position = (target_position & ~0xFFFFu) | OBJECT(source)->y;
	target_position = (target_position & ~0xFFFFu) | (uint16_t)(target_position - 1u);
	OBJECT(destination)->sprite_y = target_position;
	OBJECT(destination)->y = target_position;
	probe_x_8_15 = target_position;
	frame_command_resume_sprite_drift(destination);
	return target_position;
}

/* Returns 1 when some active object among the 32 blocks after the players is within about 40 pixels of
   the rider's box on both axes, unless the rider's next block has a nonzero step; 0 otherwise. */
uint32_t check_rider_screen_proximity(uint32_t rider)
{
	uint32_t sprite_nearby = 0;
	uint16_t object_y_distance_from_rider = 0, y_distance_from_rider = 0;
	uint32_t object = 0;

	sprite_nearby = 0u;
	if (OBJECT(rider + 0x80u)->step != 0u)
		return sprite_nearby;
	object = SPRITE_RAM + 0x2880u;
	nearby_player = SPRITE_RAM + 0x2880u;
	do
	{
		if (OBJECT(object)->flags != 0u)
		{
			y_distance_from_rider = (uint16_t)(OBJECT(object)->x - OBJECT(rider)->box_x + 0x28u);
			probe_x_8_15 = y_distance_from_rider;
			if (y_distance_from_rider < 0x50u)
			{
				object_y_distance_from_rider = (uint16_t)(OBJECT(object)->y - OBJECT(rider)->box_y + 0x28u);
				probe_x_8_15 = object_y_distance_from_rider;
				sprite_nearby = object_y_distance_from_rider < 0x50u;
				if (object_y_distance_from_rider < 0x50u)
					break;
			}
		}
		object += 0x80u;
		nearby_player = object;
		sprite_nearby = object < SPRITE_RAM + 0x3880u;
	} while (object < SPRITE_RAM + 0x3880u);
	return sprite_nearby;
}

/* Returns 1 when the rider's health is low: under 80 once its second step byte is nonzero, under 256
   before that. */
uint32_t check_rider_health_low(uint32_t rider)
{
	uint32_t carry = 0;

	if (OBJECT(rider)->sub_step != 0u)
	{
		carry = OBJECT(rider)->health < 0x50u;
		return carry;
	}
	carry = OBJECT(rider)->health < 0x100u;
	return carry;
}

/* Stage script command: when the script block's angle lies in a narrow range around the half turn it
   sets that block's draw order to a fixed front value, otherwise it copies the source object's draw
   order through frame_command_copy_draw_order_from_object. */
void frame_command_set_draw_order_by_facing(uint32_t source, uint32_t destination)
{
	if ((uint8_t)(((uint8_t)(OBJECT(destination)->angle - 0x38u) >> 4) - 3u) >= 3u)
	{
		frame_command_copy_draw_order_from_object(source, destination);
		return;
	}
	OBJECT(destination)->draw_order = 0x10u;
}

/* Stage script command: copies the source object's draw_order to the block the script is running on. */
void frame_command_copy_draw_order_from_object(uint32_t source, uint32_t destination)
{
	OBJECT(destination)->draw_order = OBJECT(source)->draw_order;
}
