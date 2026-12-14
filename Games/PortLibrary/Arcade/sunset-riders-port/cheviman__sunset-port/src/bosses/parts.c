/**
 *    Name:        bosses/parts.c
 *    Description: the bosses' parts, sprites and shots
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Spawns a boss part by loading its data from a table and setting its initial sprite, position, and
   behaviour fields. */
uint32_t spawn_boss_part(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	data_pointer = part_records_0275f8_ADDRESS;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animation = 0x33u;
	OBJECT(object)->y = 0xA0u;
	OBJECT(object)->sprite_mirror = 3u;
	OBJECT(object)->x_speed = -0x200;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Decrements the boss part's frame counter and sets its movement direction and speed when the counter
   reaches one. */
void update_boss_part_timer(uint32_t object)
{
	uint8_t counter = 0;
	uint16_t x_speed = 0;
	uint8_t delay_byte = 0;

	grow_object_scale(object);
	delay_byte = OBJECT(object)->delay_byte;
	OBJECT(object)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(object)->state++;
	OBJECT(object)->y_speed = 0x200;
	x_speed = 0x200u;
	counter = 2u;
	probe_y_0_15 = 2u;
	if ((uint8_t)OBJECT(object)->countdown != 0u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		counter = 0u;
		probe_y_0_15 = 0u;
	}
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->counter = counter;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((OBJECT(object)->x & 0xFFFFu) << 16u);
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF0000u) | (OBJECT(object)->y & 0xFFFFu);
}

/* Runs the boss part's current phase; when the featured object is in state 5 it sets board output and
   EEPROM latch bits and clears the enemy slot table, otherwise it grows the part's scale. */
void update_boss_part_phase(uint32_t boss_part, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint32_t featured_object_ref = 0;

	run_boss_part_phase(boss_part, p_x_position, p_y_position, p_x_speed);
	if (featured_object != 0u)
	{
		featured_object_ref = featured_object;
		nearby_player = featured_object_ref;
		if (OBJECT(featured_object_ref)->state == 5u)
		{
			board_output |= 0x70u;
			io_write8(IO_1C0301, board_output);
			eeprom_port_latch |= 0x10u;
			io_write8(IO_1C0201, eeprom_port_latch);
			clear_enemy_slot_table(boss_part);
			return;
		}
	}
	grow_object_scale(boss_part);
}

/* Grows the object's scale by 2 up to 0x28 and sets bit 0 of its animation_flags. */
void grow_object_scale(uint32_t object)
{
	if (OBJECT(object)->scale < 0x28u)
	{
		OBJECT(object)->scale += 2u;
		OBJECT(object)->animation_flags |= 1u;
	}
}

/* Dispatches the boss part's current phase: reset on speed limit, move down, check if it reached the
   player, or move up. */
void run_boss_part_phase(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	switch ((OBJECT(object)->counter & 3u) << 2)
	{
	case 0:
		stop_boss_part_at_floor(object);
		break;
	case 4:
		move_boss_part_down(object, p_x_position, p_y_position, p_x_speed);
		break;
	case 8:
		stop_boss_part_at_floor_mirrored(object);
		break;
	case 12:
		move_boss_part_up(object, p_x_position, p_y_position, p_x_speed);
		break;
	}
}

/* When the object's y reaches 0xAC, stops it by clearing its speeds and accelerations, sets its angle to
   0x29 and advances the counter. */
void stop_boss_part_at_floor(uint32_t object)
{
	if (OBJECT(object)->y >= 0xACu)
	{
		OBJECT(object)->angle = 0x29u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->counter++;
	}
}

/* Moves the boss part downward along a direction vector and resets its speed when it reaches the bottom
   of its path. */
void move_boss_part_down(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint8_t angle = 0;
	uint16_t speed = 0;
	uint32_t ignored = 0, y_component = 0;

	OBJECT(object)->angle -= 4u;
	if (OBJECT(object)->angle < 0x57u && OBJECT(object)->angle >= 0x4Eu)
		OBJECT(object)->angle = 0x57u;
	angle = OBJECT(object)->angle;
	speed = 0x1800u;
	compute_direction_vector(angle, speed, p_x_speed, &y_component, &ignored);
	*p_x_position = (uint16_t)((uint16_t)(OBJECT(object)->link >> 16u) - 0x20u);
	*p_y_position = (uint16_t)OBJECT(object)->link;
	*p_x_speed = (uint32_t)(int16_t)*p_x_speed << 8;
	*p_x_position = ((*p_x_position << 16) | (*p_x_position >> 16)) + *p_x_speed;
	*p_y_position = ((*p_y_position << 16) | (*p_y_position >> 16)) + ((uint32_t)(int16_t)y_component << 8);
	OBJECT(object)->x_fixed = *p_x_position;
	OBJECT(object)->y_fixed = *p_y_position;
	if (OBJECT(object)->angle == 0x57u)
	{
		OBJECT(object)->counter++;
		OBJECT(object)->x_fraction = 0u;
		OBJECT(object)->y_fraction = 0u;
		OBJECT(object)->y_speed = 0x200;
		OBJECT(object)->x_speed = 0x200;
	}
	probe_tile_kind_0_15 = *p_x_position;
	ground_distance_0_7 = *p_y_position;
	fetch_x_offset_0_7 = *p_x_speed;
	fetch_x_offset_16_31 = *p_x_speed;
}

/* When the enemy's y reaches 0xAC, stops it by clearing its speeds and accelerations, sets its angle to
   0xD7 and advances the counter. */
void stop_boss_part_at_floor_mirrored(uint32_t enemy)
{
	if (OBJECT(enemy)->y >= 0xACu)
	{
		OBJECT(enemy)->angle = 0xD7u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
		OBJECT(enemy)->counter++;
	}
}

/* Moves the boss part upward along a direction vector and resets its speed when it reaches the top of
   its path. */
void move_boss_part_up(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint8_t angle = 0;
	uint16_t speed = 0;
	uint32_t ignored = 0, y_component = 0;

	OBJECT(object)->angle += 4u;
	if (OBJECT(object)->angle >= 0xA9u && OBJECT(object)->angle < 0xB2u)
		OBJECT(object)->angle = 0xA9u;
	angle = OBJECT(object)->angle;
	speed = 0x1800u;
	compute_direction_vector(angle, speed, p_x_speed, &y_component, &ignored);
	*p_x_position = (uint16_t)((uint16_t)(OBJECT(object)->link >> 16u) + 0x20u);
	*p_y_position = (uint16_t)OBJECT(object)->link;
	*p_x_speed = (uint32_t)(int16_t)*p_x_speed << 8;
	*p_x_position = ((*p_x_position << 16) | (*p_x_position >> 16)) + *p_x_speed;
	*p_y_position = ((*p_y_position << 16) | (*p_y_position >> 16)) + ((uint32_t)(int16_t)y_component << 8);
	OBJECT(object)->x_fixed = *p_x_position;
	OBJECT(object)->y_fixed = *p_y_position;
	if (OBJECT(object)->angle == 0xA9u)
	{
		OBJECT(object)->counter = 0u;
		OBJECT(object)->x_fraction = 0u;
		OBJECT(object)->y_fraction = 0u;
		OBJECT(object)->y_speed = 0x200;
		OBJECT(object)->x_speed = -0x200;
	}
	probe_tile_kind_0_15 = *p_x_position;
	ground_distance_0_7 = *p_y_position;
	fetch_x_offset_0_7 = *p_x_speed;
	fetch_x_offset_16_31 = *p_x_speed;
}

/* Handles the boss part's state, either spawning a simple boss part or advancing the spawn timer. */
uint32_t handle_boss_part_state(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return spawn_boss_part_simple(object);
	case 4:
		grow_boss_part_or_clear_slots(object);
		return return_value;
	}
	unreachable();
}

/* Spawns a boss part by loading its data from a table and setting its basic sprite and behaviour fields
   without position overrides. */
uint32_t spawn_boss_part_simple(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	data_pointer = part_records_0275f8_ADDRESS;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animation = 0x33u;
	OBJECT(object)->sprite_mirror = 3u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Grows the object's scale by 2 per frame up to 0x20 and sets bit 0 of its animation_flags; when the
   featured object is in state 5 it clears the enemy slot table instead. */
void grow_boss_part_or_clear_slots(uint32_t object)
{
	uint32_t featured_object_ref = 0;

	if (featured_object == 0u)
	{
		if (OBJECT(object)->scale < 0x20u)
		{
			OBJECT(object)->scale += 2u;
			OBJECT(object)->animation_flags |= 1u;
		}
		return;
	}
	featured_object_ref = featured_object;
	nearby_player = featured_object_ref;
	if (OBJECT(featured_object_ref)->state == 5u)
	{
		clear_enemy_slot_table(object);
		return;
	}
	if (OBJECT(object)->scale < 0x20u)
	{
		OBJECT(object)->scale += 2u;
		OBJECT(object)->animation_flags |= 1u;
	}
}

/* Loops over all player shot projectiles, updating each one's sprite, position, size and scroll offset,
   removing off-screen or expired ones. */
void update_player_shots(uint32_t count, uint32_t priority_flags, uint32_t sprite_index, uint32_t sprite_flags, uint32_t base_y, uint32_t final_y, uint32_t unused)
{
	uint32_t carry = 0;
	uint16_t x = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0;
	uint32_t stack = 0;
	uint8_t wait = 0;
	uint16_t part_index = 0;

	object = SPRITE_RAM + 0x2880u;
	count = (count & ~0xFFFFu) | 0x1Fu;
	do
	{
		if (OBJECT(object)->flags != 0u)
		{
			stack = count;
			if (OBJECT(object)->part_animation != 5u)
			{
				if ((uint8_t)(OBJECT(object)->status >> 8u) != 0u)
				{
					update_single_projectile_position(object, &ignored, &base_y, &ignored_2, &final_y);
					wait = OBJECT(object)->wait;
					priority_flags = (priority_flags & ~0xFFu) | wait;
					if (wait == 0u)
						priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
					priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
					probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
					OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
				}
				else
				{
					dispatch_player_shot(count, &priority_flags, &sprite_index, &sprite_flags, &base_y, &final_y, &object, &unused);
					if (OBJECT(object)->flags != 0u)
					{
						load_next_player_sprite_frame(object, &sprite_index, &sprite_flags);
						OBJECT(object)->sprite_offset_x = OBJECT(object)->base_offset_x;
						OBJECT(object)->sprite_offset_y = OBJECT(object)->base_offset_y;
						scale_object_size(object);
						apply_scroll_movement_to_object(final_y, object);
						final_y = update_entity_scroll_position(object);
						x = OBJECT(object)->x;
						if ((uint16_t)OBJECT(object)->x_speed == 0u || X_BETWEEN(x, PAST_LEFT(0x10), PAST_RIGHT(0)))
						{
							if ((uint16_t)OBJECT(object)->y_speed == 0u)
							{
								update_single_projectile_position(object, &ignored, &base_y, &ignored_2, &final_y);
								wait = OBJECT(object)->wait;
								priority_flags = (priority_flags & ~0xFFu) | wait;
								if (wait == 0u)
									priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
								priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
								probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
								OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
							}
							else if (OBJECT(object)->y_speed < 0)
							{
								if (OBJECT(object)->y < 0x10u)
									clear_object_records(object, &ignored, &priority_flags, &carry);
								else
								{
									update_single_projectile_position(object, &ignored, &base_y, &ignored_2, &final_y);
									wait = OBJECT(object)->wait;
									priority_flags = (priority_flags & ~0xFFu) | wait;
									if (wait == 0u)
										priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
									priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
									probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
									OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
								}
							}
							else if (OBJECT(object)->y >= 0xF0u)
								clear_object_records(object, &ignored, &priority_flags, &carry);
							else
							{
								update_single_projectile_position(object, &ignored, &base_y, &ignored_2, &final_y);
								wait = OBJECT(object)->wait;
								priority_flags = (priority_flags & ~0xFFu) | wait;
								if (wait == 0u)
									priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
								priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
								probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
								OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
							}
						}
						else
							clear_object_records(object, &ignored, &priority_flags, &carry);
					}
				}
			}
			else
			{
				update_timed_player_shot(object, &ignored, &base_y, &ignored_2, &final_y, &ignored_3, &carry);
				if (carry)
				{
					OBJECT(object)->sprite_control = 0u;
					OBJECT(object)->flags = 0u;
					OBJECT(object)->contact_mask = 0u;
					OBJECT(object)->rest_y = 0u;
					OBJECT(object)->draw_order = 0u;
					OBJECT(object)->frame_extra = 0u;
					OBJECT(object)->part_animation = 0u;
				}
				else
				{
					wait = OBJECT(object)->wait;
					priority_flags = (priority_flags & ~0xFFu) | wait;
					if (wait == 0u)
						priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
					priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
					probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
					OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
				}
			}
			count = stack;
		}
		object += 0x80u;
		part_index = count - 1u;
		count = (count & ~0xFFFFu) | part_index;
	} while (part_index != 0xFFFFu);
}

/* Clears as many 128-byte object records as the object's parts field says, decrementing the
   remaining-parts byte of the source object for each, and reports through carry when that count was
   zero. */
void clear_object_records(uint32_t object, uint32_t *p_pointer, uint32_t *p_count, uint32_t *p_no_parts_left)
{
	uint32_t object_2 = 0, source_object = 0;
	uint8_t source_parts_remaining = 0;
	uint16_t records_left = 0;

	object_2 = object;
	*p_count = OBJECT(object)->parts;
	*p_count = (uint8_t)(*p_count - 1u);
	do
	{
		OBJECT(object_2)->sprite_control = 0u;
		OBJECT(object_2)->flags = 0u;
		OBJECT(object_2)->contact_mask = 0u;
		OBJECT(object_2)->rest_y = 0u;
		OBJECT(object_2)->draw_order = 0u;
		OBJECT(object_2)->frame_extra = 0u;
		OBJECT(object_2)->status &= 0xFFu;
		source_object = OBJECT(object)->source;
		*p_no_parts_left = 0u;
		*p_pointer = source_object;
		probe_x_8_15 = *p_pointer;
		if (source_object != 0u)
		{
			source_parts_remaining = OBJECT(source_object)->animation_flags;
			*p_no_parts_left = source_parts_remaining == 0u;
			OBJECT(source_object)->animation_flags = source_parts_remaining - 1u;
		}
		records_left = *p_count - 1u;
		*p_count = records_left;
		object_2 += 0x80u;
	} while (records_left != 0xFFFFu);
	script_arguments = object_2;
	probe_y_0_15 = *p_count & 0xFFu;
}

/* Returns whether bit 0 of the object's byte at offset 0x60 is clear. */
uint32_t check_object_bit_clear(uint32_t object)
{
	uint32_t zero = 0;

	zero = (OBJECT(object)->combat & 1u) == 0u;
	return zero;
}

/* Decrements the player's sprite timer and, when it reaches zero, loads the next sprite command data to
   update the player's attributes and position. */
void load_next_player_sprite_frame(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t frame = 0;
	uint8_t frame_time = 0;

	frame_time = OBJECT(player)->frame_time;
	OBJECT(player)->frame_time = frame_time - 1u;
	if (frame_time != 1u)
	{
		OBJECT(player)->script_end = 0u;
		return;
	}
	frame = OBJECT(player)->frame;
	load_player_sprite_data(player, frame, p_sprite_index, p_sprite_flags);
}

/* Reads a sprite command stream from the source data to configure the player's attributes, speed, and
   position, returning the new sprite index and flags. */
void load_player_sprite_data(uint32_t player_object, uint32_t sprite_data_source, uint32_t *p_updated_sprite_index, uint32_t *p_sprite_flags)
{
	uint8_t command_flags = 0, frame_time = 0, sprite_flag_bits = 0, sprite_flag_byte = 0;
	uint16_t base_offset_y = 0;
	uint32_t command_stream_cursor = 0, sprite_data = 0;

	for (;;)
	{
		sprite_flag_bits = mem_read8(sprite_data_source);
		sprite_data_source++;
		frame_time = mem_read8(sprite_data_source);
		sprite_data_source++;
		if (sprite_flag_bits == 0xFFu)
		{
			OBJECT(player_object)->script_end = 0xFFu;
			probe_y_0_15 = frame_time;
			return;
		}
		if (sprite_flag_bits != 0x80u)
			break;
		sprite_data_source = mem_read32(sprite_data_source);
	}
	OBJECT(player_object)->frame_time = frame_time;
	sprite_data = player_object;
	command_stream_cursor = sprite_data_source;
	command_flags = mem_read8(command_stream_cursor);
	sprite_flag_byte = command_flags;
	OBJECT(player_object)->sprite_flags = (OBJECT(player_object)->sprite_flags & ~0xFu & (command_flags >> 2) & 0x30u) | (sprite_flag_byte & 0xFu) | (sprite_flag_byte & 0x30u);
	*p_sprite_flags = 0u;
	command_stream_cursor++;
	set_sprite_attributes(player_object, sprite_data, p_updated_sprite_index, p_sprite_flags, &command_stream_cursor);
	OBJECT(player_object)->base_offset_x = (int8_t)mem_read8(command_stream_cursor);
	command_stream_cursor++;
	base_offset_y = (uint16_t)(int8_t)mem_read8(command_stream_cursor);
	OBJECT(player_object)->base_offset_y = base_offset_y;
	OBJECT(player_object)->frame = command_stream_cursor + 1u;
	OBJECT(player_object)->script_end = 0u;
	probe_x_8_15 = base_offset_y;
	probe_y_0_15 = frame_time;
}

/* Looks up a scale factor from the object's byte at offset 0xF and writes it to the object's size fields
   at offsets 0x10 and 0x14. */
uint32_t scale_object_size(uint32_t object)
{
	uint32_t scale_table_address = 0;

	scale_table_address = scale_table_ADDRESS;
	OBJECT(object)->sprite_zoom_y = scale_table[OBJECT(object)->scale];
	OBJECT(object)->sprite_zoom_x = OBJECT(object)->sprite_zoom_y;
	return scale_table_address;
}

/* Reads the projectile's type byte and dispatches it to the appropriate per-type update routine through
   the jump table. */
void dispatch_player_shot(uint32_t count, uint32_t *p_priority_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_projectile, uint32_t *p_unused)
{
	uint32_t ignored_4 = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	count = (count & ~0xFFu) | OBJECT(*p_projectile)->state;
	action_table = code_table_058bce_ADDRESS;
	run_object_action_dispatch(action_table, &count, p_priority_flags, p_sprite_index, p_sprite_flags, p_base_y, &ignored, p_final_y, p_projectile, &ignored_2, p_unused, &ignored_3, &ignored_4);
}

/* Updates the player's sprite state and movement each frame, loading sprite data, refreshing the scroll
   line, and computing the movement vector. */
void update_player_shot_sprite_and_movement(uint32_t *p_scroll_offset, uint32_t *p_sprite_flags, uint32_t *p_updated_sprite_index, uint32_t *p_updated_speed, uint32_t *p_updated_x_velocity, uint32_t *p_updated_y_velocity, uint32_t *p_player_object, uint32_t *p_data_pointer, uint32_t *p_tile_pattern_table, uint32_t *p_vector_table, uint32_t *p_not_finished)
{
	uint32_t no_object_found = 0;
	uint8_t direction_index = 0;
	uint16_t box_width = 0, box_width_2 = 0, scroll_offset_step = 0, side_offset = 0;
	uint32_t angle_lookup = 0, angle_stream_record = 0, angle_streams_base = 0, box_x = 0, box_y = 0, d0 = 0, part_pose_offset = 0, part_pose_record = 0, second_sprite_flags = 0, source_object = 0, source_object_2 = 0, sprite_data_source = 0, sprite_stream_cursor = 0, sprite_stream_pointer = 0, sprite_stream_table = 0, status_bits = 0, stream = 0, table_entry_pointer = 0, y_offset = 0;
	uint32_t stack = 0, saved_sprite_stream_pointer = 0;
	uint8_t script_end_state = 0;

	table_entry_pointer = OBJECT(*p_player_object)->source;
	sprite_stream_table = table_entry_pointer;
	script_arguments = sprite_stream_table;
	if ((OBJECT(table_entry_pointer)->status & 0x200u) != 0u)
	{
		find_next_object_in_memory(p_updated_x_velocity, &table_entry_pointer, &no_object_found);
		if (no_object_found == 0u)
		{
			OBJECT(*p_player_object)->flags &= 0x7Fu;
			*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(sprite_stream_table)->x;
			side_offset = 8u;
			if ((OBJECT(sprite_stream_table)->health & 0x10u) != 0u)
				side_offset = (uint16_t)(0u - side_offset);
			*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset + side_offset);
			box_width = 8u;
			if (OBJECT(*p_player_object)->sprite_code != 0u)
			{
				*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(table_entry_pointer)->sprite_x;
				*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset + (uint16_t)(OBJECT(*p_player_object)->link >> 16u));
				box_width = 8u;
				OBJECT(*p_player_object)->flags |= 0x80u;
			}
			OBJECT(*p_player_object)->box_width = box_width;
			OBJECT(*p_player_object)->x = *p_scroll_offset;
			*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(sprite_stream_table)->y;
			scroll_offset_step = 0x10u;
			probe_y_0_15 = 0x10u;
			box_width_2 = 8u;
			second_probe_x_0_15 = 8u;
			if ((OBJECT(sprite_stream_table)->move_flags & 1u) != 0u)
			{
				scroll_offset_step = 0xEu;
				probe_y_0_15 = 0xEu;
				box_width_2 = 4u;
				second_probe_x_0_15 = 4u;
			}
			*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset + scroll_offset_step);
			probe_x_8_15 = *p_scroll_offset;
			if (OBJECT(*p_player_object)->sprite_code != 0u)
			{
				*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(table_entry_pointer)->sprite_y;
				*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset + (uint16_t)OBJECT(*p_player_object)->link);
				probe_x_8_15 = *p_scroll_offset;
				box_width_2 = 8u;
				second_probe_x_0_15 = box_width_2;
			}
			OBJECT(*p_player_object)->y = *p_scroll_offset;
			OBJECT(*p_player_object)->box_width = box_width_2;
		}
	}
	refresh_scroll_object_line(*p_player_object, p_sprite_flags, p_updated_sprite_index, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_tile_pattern_table, p_vector_table);
	if (OBJECT(*p_player_object)->combat == 0u)
	{
		OBJECT(*p_player_object)->state++;
		sprite_data_source = scroll_sprite_terrain_stream_ADDRESS;
		load_player_sprite_data(*p_player_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
		*p_not_finished = reset_object_counters(*p_player_object);
		return;
	}
	script_end_state = OBJECT(*p_player_object)->script_end;
	*p_not_finished = script_end_state < 0xFFu;
	if (script_end_state == 0xFFu)
	{
		if (OBJECT(*p_player_object)->state != 4u)
		{
			source_object = OBJECT(*p_player_object)->source;
			angle_streams_base = player_shot_angle_sprite_streams_ADDRESS;
			if ((OBJECT(source_object)->target_angle & 1u) != 0u)
				angle_streams_base = player_shot_angle_sprite_streams_alternate_ADDRESS;
			angle_lookup = (((OBJECT(*p_player_object)->angle | (probe_x_8_15 & 0xFF00u)) >> 4) & 0xFu) * 6u;
			angle_stream_record = angle_streams_base + angle_lookup;
			*p_scroll_offset = ANGLE_SPRITE_STREAM(angle_stream_record)->sprite_flags;
			probe_x_8_15 = *p_scroll_offset;
			stream = ANGLE_SPRITE_STREAM(angle_stream_record)->stream;
			OBJECT(*p_player_object)->sprite_flags &= 0xCFu;
			OBJECT(*p_player_object)->sprite_flags |= *p_scroll_offset;
			load_player_sprite_data(*p_player_object, stream, p_sprite_flags, p_updated_sprite_index);
			OBJECT(*p_player_object)->box_width = 2u;
			OBJECT(*p_player_object)->box_height = 2u;
			script_arguments = angle_streams_base;
			update_player_shot_movement_vector(*p_player_object, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_vector_table, p_not_finished);
			return;
		}
		part_pose_offset = (((OBJECT(*p_player_object)->angle | (probe_x_8_15 & 0xFF00u)) >> 5) & 7u) * 0xAu;
		part_pose_record = player_shot_part_poses_ADDRESS + part_pose_offset;
		*p_scroll_offset = PLAYER_SHOT_PART_POSE(part_pose_record)->sprite_flags;
		stack = part_pose_record + 1u;
		sprite_stream_pointer = sprite_stream_0677ca_ADDRESS;
		if ((mem_read8(OBJECT(*p_player_object)->source + 0x27u) & 1u) != 0u)
			sprite_stream_pointer = player_shot_looping_alternate_stream_ADDRESS;
		saved_sprite_stream_pointer = sprite_stream_pointer;
		OBJECT(*p_player_object)->sprite_flags &= 0xCFu;
		OBJECT(*p_player_object)->sprite_flags |= *p_scroll_offset;
		OBJECT(*p_player_object)->scale = 0x10u;
		load_player_sprite_data(*p_player_object, sprite_stream_pointer, p_sprite_flags, p_updated_sprite_index);
		sprite_stream_cursor = saved_sprite_stream_pointer;
		*p_data_pointer = stack;
		second_sprite_flags = PLAYER_SHOT_PART_POSE(*p_data_pointer - 0x1u)->second_sprite_flags;
		OBJECT(*p_player_object + 0x80u)->sprite_flags &= 0xCFu;
		OBJECT(*p_player_object + 0x80u)->sprite_flags |= second_sprite_flags;
		source_object_2 = OBJECT(*p_player_object)->source;
		(*p_data_pointer)++;
		if (OBJECT(*p_player_object)->move_flags == 0u)
		{
			OBJECT(source_object_2 + 0x80u)->speed = OBJECT(*p_player_object)->x;
			OBJECT(source_object_2 + 0x80u)->x_speed = OBJECT(*p_player_object)->y;
		}
		else
		{
			OBJECT(*p_player_object)->x = OBJECT(source_object_2 + 0x80u)->speed;
			OBJECT(*p_player_object)->y = OBJECT(source_object_2 + 0x80u)->x_speed;
		}
		if ((OBJECT(source_object_2)->target_angle & 2u) != 0u)
		{
			status_bits = OBJECT(source_object_2)->status;
			if ((status_bits & 0x10u) == 0u)
			{
				status_bits = status_bits & 9u;
				if (status_bits != 9u)
				{
					d0 = OBJECT(*p_player_object)->angle;
					d0 = d0 >> 5;
					direction_index = d0;
					second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | direction_index;
					d0 = (uint16_t)(d0 << 2);
					*p_data_pointer = player_shot_part_nudges_ADDRESS + d0;
					d0 = (uint16_t)PLAYER_SHOT_PART_NUDGE(*p_data_pointer)->x_offset;
					*p_data_pointer += 2u;
					if ((direction_index == 0u || direction_index == 4u) && (OBJECT(source_object_2)->health & 0x10u) != 0u)
						d0 = (uint16_t)(0u - d0);
					OBJECT(*p_player_object)->x += d0;
					y_offset = (uint16_t)PLAYER_SHOT_PART_NUDGE(*p_data_pointer - 0x2u)->y_offset;
					OBJECT(*p_player_object)->y += y_offset;
				}
			}
		}
		OBJECT(*p_player_object + 0x80u)->x = OBJECT(*p_player_object)->x;
		OBJECT(*p_player_object + 0x80u)->y = OBJECT(*p_player_object)->y;
		if ((OBJECT(source_object_2)->target_angle & 2u) != 0u)
		{
			d0 = OBJECT(source_object_2)->status;
			if ((d0 & 0x10u) == 0u)
			{
				d0 = d0 & 9u;
				if (d0 != 9u)
				{
					d0 = OBJECT(*p_player_object)->angle;
					d0 = d0 >> 5;
					second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | d0;
					d0 = (uint16_t)(d0 << 4);
					d0 = (uint16_t)(d0 + ((OBJECT(*p_player_object)->move_flags & 3u) << 2));
					*p_data_pointer = player_shot_part_spreads_ADDRESS + d0;
				}
			}
		}
		box_x = DATA16(*p_data_pointer);
		OBJECT(*p_player_object)->x += box_x;
		box_x = (uint16_t)(box_x << 4);
		OBJECT(*p_player_object)->box_x = box_x;
		*p_data_pointer += 2u;
		box_y = DATA16(*p_data_pointer);
		OBJECT(*p_player_object)->y += box_y;
		box_y = (uint16_t)(box_y << 4);
		OBJECT(*p_player_object)->box_y = box_y;
		*p_data_pointer += 2u;
		box_x = DATA16(*p_data_pointer);
		OBJECT(*p_player_object + 0x80u)->x += box_x;
		box_x = (uint16_t)(box_x << 4);
		OBJECT(*p_player_object + 0x80u)->box_x = box_x;
		*p_data_pointer += 2u;
		*p_scroll_offset = DATA16(*p_data_pointer);
		OBJECT(*p_player_object + 0x80u)->y += *p_scroll_offset;
		*p_scroll_offset = (uint16_t)(*p_scroll_offset << 4);
		probe_x_8_15 = *p_scroll_offset;
		OBJECT(*p_player_object + 0x80u)->box_y = *p_scroll_offset;
		OBJECT(*p_player_object)->timer = 1u;
		OBJECT(*p_player_object)->box_width = 2u;
		OBJECT(*p_player_object)->box_height = 2u;
		*p_data_pointer += 2u;
		stack = sprite_stream_cursor;
		update_player_shot_movement_vector(*p_player_object, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_vector_table, p_not_finished);
		sprite_data_source = stack;
		OBJECT(*p_player_object + 0x80u)->sprite_flags = OBJECT(*p_player_object)->sprite_flags;
		stack = *p_player_object;
		*p_player_object += 0x80u;
		OBJECT(*p_player_object)->scale = 0x10u;
		load_player_sprite_data(*p_player_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
		*p_player_object = stack;
		OBJECT(*p_player_object + 0x80u)->x_speed = OBJECT(*p_player_object)->x_speed;
		OBJECT(*p_player_object + 0x80u)->y_speed = OBJECT(*p_player_object)->y_speed;
		OBJECT(*p_player_object + 0x80u)->box_width = 2u;
		OBJECT(*p_player_object + 0x80u)->box_height = 2u;
		OBJECT(*p_player_object + 0x80u)->state = 5u;
		OBJECT(*p_player_object + 0x80u)->timer = 1u;
		OBJECT(*p_player_object + 0x80u)->flags |= 0x80u;
		OBJECT(*p_player_object + 0x80u)->combat = OBJECT(*p_player_object)->combat;
		OBJECT(*p_player_object)->parts = 1u;
		OBJECT(*p_player_object + 0x80u)->status &= 0xFFu;
		OBJECT(*p_player_object + 0x80u)->parts = 1u;
		OBJECT(*p_player_object + 0x80u)->sprite_code = OBJECT(*p_player_object)->sprite_code;
		*p_not_finished = 0u;
		OBJECT(*p_player_object + 0x80u)->colour = OBJECT(*p_player_object)->colour;
		script_arguments = source_object_2;
	}
}

/* Computes the player's movement vector from its direction and speed, updates its velocity fields, and
   increments the movement timer. */
void update_player_shot_movement_vector(uint32_t player_object, uint32_t *p_updated_speed, uint32_t *p_x_velocity, uint32_t *p_y_velocity, uint32_t *p_vector_table, uint32_t *p_timer_wrapped)
{
	uint8_t angle = 0;
	uint16_t updated_speed = 0;
	uint8_t state = 0;

	angle = OBJECT(player_object)->angle;
	updated_speed = OBJECT(player_object)->action_time;
	ground_distance_0_7 = updated_speed;
	updated_speed = (updated_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	compute_direction_vector(angle, updated_speed, p_x_velocity, p_y_velocity, p_vector_table);
	fetch_x_offset_0_7 = *p_x_velocity;
	fetch_x_offset_16_31 = *p_x_velocity;
	*p_x_velocity = (*p_x_velocity & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	OBJECT(player_object)->x_speed = *p_x_velocity;
	OBJECT(player_object)->y_speed = *p_y_velocity;
	state = OBJECT(player_object)->state;
	*p_timer_wrapped = (uint8_t)(state + 1u) < state;
	OBJECT(player_object)->state = state + 1u;
	*p_updated_speed = (*p_updated_speed & 0xFFFF0000u) | updated_speed;
}

/* Spawns a player shot, choosing the animation table by the player's state flags and optionally spawning
   a split shot. */
void spawn_player_projectile_by_state(uint32_t player, uint32_t spawn_offset, uint32_t *p_speed_x, uint32_t *p_wave_state, uint32_t *p_speed_y, uint32_t *p_count, uint32_t *p_projectile, uint32_t *p_carry)
{
	uint8_t direction = 0;
	uint16_t status_bits = 0;
	uint32_t animation_table = 0, sprite_data_source = 0;

	sprite_data_source = player_projectile_stream_table_ADDRESS;
	if ((OBJECT(player)->move_flags & 0x10u) != 0u)
	{
		animation_table = player_offset_table_067fc6_ADDRESS;
		*p_speed_x = 0u;
		direction = 0u;
		spawn_player_projectile_child(*p_speed_x, direction, player, sprite_data_source, animation_table, p_wave_state, p_speed_y, p_count, p_projectile);
	}
	else
	{
		animation_table = player_offset_table_067aa6_ADDRESS;
		if ((OBJECT(player)->target_angle & 2u) == 0u)
		{
			*p_speed_x = 0u;
			direction = 0u;
			spawn_player_projectile_child(*p_speed_x, direction, player, sprite_data_source, animation_table, p_wave_state, p_speed_y, p_count, p_projectile);
		}
		else
		{
			animation_table = player_offset_table_067d36_ADDRESS;
			*p_speed_x = 0u;
			direction = 0u;
			spawn_player_projectile_child(*p_speed_x, direction, player, sprite_data_source, animation_table, p_wave_state, p_speed_y, p_count, p_projectile);
			status_bits = OBJECT(player)->status & 9u;
			probe_x_8_15 = status_bits;
			if (status_bits != 9u)
			{
				direction = 2u;
				spawn_player_shot_with_direction(direction, player, spawn_offset, p_speed_x, p_wave_state, p_speed_y, p_count, p_projectile);
			}
		}
	}
	*p_carry = 0u;
}

/* Spawns a shot from the player with an x speed of 0x10 whose sign follows the player's facing (zero
   while start_ride_state is 2), and for player kinds below 2 resets the new shot's flags, state, timer
   and combat fields. */
void spawn_player_shot_with_direction(uint8_t direction, uint32_t player, uint32_t spawn_offset, uint32_t *p_speed_x, uint32_t *p_wave_state, uint32_t *p_speed_y, uint32_t *p_count, uint32_t *p_projectile)
{
	uint8_t animations = 0;
	uint32_t animation_table = 0, sprite_data_source = 0;

	*p_projectile = spawn_offset;
	sprite_data_source = player_shot_stream_table_ADDRESS;
	animation_table = player_shot_offset_tables_ADDRESS;
	animations = (uint8_t)(OBJECT(player + 0x80u)->animations >> 24u);
	*p_speed_x = 0x10u;
	if (animations < 0x90u)
		*p_speed_x = (uint8_t)(0u - *p_speed_x);
	if ((animations == 0u || animations == 0x80u) && (OBJECT(player)->health & 0x10u) != 0u)
		*p_speed_x = (uint8_t)(0u - *p_speed_x);
	if (OBJECT(player)->start_ride_state == 2u)
	{
		sprite_data_source = player_projectile_stream_table_ADDRESS;
		*p_speed_x = 0u;
	}
	spawn_player_projectile_child(*p_speed_x, direction, player, sprite_data_source, animation_table, p_wave_state, p_speed_y, p_count, p_projectile);
	if (OBJECT(player)->kind < 2u)
	{
		OBJECT(*p_projectile)->flags = 1u;
		OBJECT(*p_projectile)->state += 3u;
		OBJECT(*p_projectile)->timer = 2u;
		OBJECT(*p_projectile)->combat = 0u;
	}
}

/* Spawns a shot from the player, loading its sprite data and setting up the shot's position, velocity
   and animation fields, including the split child case. */
void spawn_player_projectile_child(uint8_t speed_x, uint8_t direction, uint32_t player, uint32_t sprite_data_source, uint32_t animation_table, uint32_t *p_x_position, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile)
{
	uint8_t animations = 0, sprite_extra_flags = 0;
	uint16_t action_time = 0, animation_frame_index = 0, sprite_x = 0, x_position = 0, y = 0;
	uint32_t animation_entry = 0, ignored = 0, object = 0, object_2 = 0, object_3 = 0, player_object = 0;
	uint32_t stack = 0;

	if (OBJECT(player)->start_ride_state == 2u)
		*p_projectile -= 0x80u;
	OBJECT(*p_projectile)->combat = 0x80u;
	OBJECT(*p_projectile)->move_flags = direction;
	animations = (uint8_t)(OBJECT(player + 0x80u)->animations >> 24u);
	OBJECT(*p_projectile)->angle = speed_x + animations;
	sprite_data_source = mem_read32(sprite_data_source + (((animations >> 3) + 2u) & 0x1Cu));
	stack = player;
	player_object = *p_projectile;
	load_player_sprite_data(player_object, sprite_data_source, &ignored, p_sprite_flags);
	object_2 = stack;
	OBJECT(object_2)->sprite_offset_x = OBJECT(object_2)->base_offset_x;
	OBJECT(object_2)->sprite_offset_y = OBJECT(object_2)->base_offset_y;
	find_next_object_in_io(object_2, p_count, &object_3);
	tile_ram_cursor = object_3;
	object_3 = LINKED(object_3, tile_ram_cursor & 0xFFFFu);
	sprite_x = OBJECT(object_3)->sprite_x;
	y = OBJECT(object_3)->sprite_y;
	animation_frame_index = (uint8_t)(OBJECT(object_2 + 0x80u)->animations >> 24u);
	animation_frame_index = animation_frame_index >> 3;
	animation_frame_index = (uint8_t)(animation_frame_index + 2u) >> 2;
	OBJECT(*p_projectile)->direction = animation_frame_index;
	if ((OBJECT(object_2)->move_flags & 1u) != 0u)
	{
		animation_frame_index -= 2u;
		if (animation_frame_index < 5u)
			animation_frame_index += 8u;
	}
	animation_frame_index = animation_frame_index * 6u;
	if ((OBJECT(object_2)->move_flags & 8u) != 0u)
		animation_table += 0x148u;
	animation_entry = mem_read32(animation_table + (int16_t)((uint32_t)(int8_t)OBJECT(object_2)->kind << 2));
	x_position = mem_read16(animation_entry + (int16_t)animation_frame_index);
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | mem_read16(animation_entry + 2u + (int16_t)animation_frame_index);
	sprite_extra_flags = mem_read8(animation_entry + 4u + (int16_t)animation_frame_index);
	if (((uint8_t)(OBJECT(object_2 + 0x80u)->animations >> 24u) == 0u || (uint8_t)(OBJECT(object_2 + 0x80u)->animations >> 24u) == 0x80u) && (OBJECT(object_2)->health & 0x10u) != 0u)
	{
		x_position = (uint16_t)(0u - x_position);
		sprite_extra_flags ^= 0x10u;
	}
	OBJECT(*p_projectile)->link = (OBJECT(*p_projectile)->link & 0xFFFFu) | ((x_position & 0xFFFFu) << 16u);
	OBJECT(*p_projectile)->link = (OBJECT(*p_projectile)->link & 0xFFFF0000u) | (*p_sprite_flags & 0xFFFFu);
	y += *p_sprite_flags;
	OBJECT(*p_projectile)->x = sprite_x + x_position;
	OBJECT(*p_projectile)->x_fraction = 0u;
	OBJECT(*p_projectile)->y = y;
	OBJECT(*p_projectile)->y_fraction = 0u;
	OBJECT(*p_projectile)->sprite_flags |= sprite_extra_flags;
	OBJECT(*p_projectile)->state = 0u;
	OBJECT(*p_projectile)->flags = 0x81u;
	OBJECT(*p_projectile)->table &= 0xFFFFu;
	OBJECT(*p_projectile)->table = (OBJECT(*p_projectile)->table & 0xFFFF0000u) | 0xFFFCu;
	OBJECT(*p_projectile)->source = object_2;
	OBJECT(*p_projectile)->scale = 0x20u;
	OBJECT(*p_projectile)->sprite_zoom_y = 0x40u;
	OBJECT(*p_projectile)->sprite_zoom_x = 0x40u;
	OBJECT(*p_projectile)->x_speed = 0;
	OBJECT(*p_projectile)->y_speed = 0;
	OBJECT(*p_projectile)->attack = 1u;
	OBJECT(*p_projectile)->draw_order = 0x40u;
	if ((OBJECT(object_2)->move_flags & 8u) == 0u)
		OBJECT(*p_projectile)->flags |= 0x10u;
	action_time = 0x600u;
	if ((OBJECT(object_2)->target_angle & 1u) != 0u)
		action_time = 0x7C0u;
	OBJECT(*p_projectile)->action_time = action_time;
	OBJECT(*p_projectile)->box_width = 8u;
	OBJECT(*p_projectile)->box_height = 8u;
	OBJECT(*p_projectile)->colour_priority = 1u;
	if (OBJECT(object_2)->start_ride_state == 2u)
	{
		OBJECT(*p_projectile)->kind = 2u;
		OBJECT(*p_projectile)->parts = 2u;
		OBJECT(object_2)->animation_flags += 2u;
		OBJECT(*p_projectile)->state += 4u;
		object = *p_projectile + 0x80u;
		OBJECT(object)->move_flags = OBJECT(*p_projectile)->move_flags;
		OBJECT(object)->move_flags++;
		OBJECT(object)->state = 0u;
		OBJECT(object)->flags = OBJECT(*p_projectile)->flags;
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object)->scale = 0x20u;
		OBJECT(object)->sprite_zoom_y = 0x40u;
		OBJECT(object)->sprite_zoom_x = 0x40u;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->attack = 1u;
		OBJECT(object)->draw_order = 0x40u;
		OBJECT(object)->box_width = 8u;
		OBJECT(object)->box_height = 8u;
		OBJECT(object)->colour_priority = 1u;
		OBJECT(object)->status = (OBJECT(object)->status & 0xFFu) | 0x100u;
		OBJECT(object)->kind = 2u;
		OBJECT(object)->parts = 0u;
		OBJECT(object)->sprite_offset_x = 0;
		OBJECT(object)->sprite_offset_y = 0;
		OBJECT(object)->angle = OBJECT(*p_projectile)->angle;
		OBJECT(object)->source = object_2;
		script_arguments = animation_entry;
		probe_x_8_15 = action_time;
		probe_y_0_15 = y & 0xFFu;
		second_probe_x_0_15 = sprite_extra_flags;
		probe_tile_number_8_15 = x_position;
		probe_tile_kind_0_15 = *p_sprite_flags;
	}
	else
	{
		OBJECT(*p_projectile)->parts = 1u;
		OBJECT(object_2)->animation_flags++;
		script_arguments = animation_entry;
		probe_x_8_15 = action_time;
		probe_y_0_15 = y & 0xFFu;
		second_probe_x_0_15 = sprite_extra_flags;
		probe_tile_number_8_15 = x_position;
		probe_tile_kind_0_15 = *p_sprite_flags;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
}

/* Sets bit 0x80 in the object's terrain_flags and, when its sprite_code is non-zero, fetches its scroll
   line with speed and clears its combat field if terrain_flags bits 0x30 are set. */
void refresh_scroll_object_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	OBJECT(scroll_object)->terrain_flags |= 0x80u;
	if (OBJECT(scroll_object)->sprite_code != 0u)
	{
		fetch_scroll_line_with_speed(scroll_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
		if ((OBJECT(scroll_object)->terrain_flags & 0x30u) != 0u)
			OBJECT(scroll_object)->combat = 0u;
	}
}

/* Picks the object record that goes with a player part: when the status word masks to 1 it steps to the
   next 0x80-byte record if the kind byte is 1, otherwise it scans up to six records for one whose byte
   at offset 0x74 is non-zero, flagging when none is found. */
void find_next_object_in_memory(uint32_t *p_count, uint32_t *p_object_record, uint32_t *p_no_object_found)
{
	uint8_t entry_type = 0, slot_active = 0;
	uint16_t slots_remaining = 0;

	*p_count = (*p_count & ~0xFFFFu) | OBJECT(*p_object_record)->status;
	*p_count = *p_count & ~0xFFF6u;
	fetch_x_offset_0_7 = *p_count;
	if ((uint16_t)*p_count == 1u)
	{
		entry_type = OBJECT(*p_object_record)->kind;
		*p_no_object_found = (uint8_t)(entry_type - 1u) == 0u;
		if (entry_type != 1u)
		{
			return;
		}
		*p_no_object_found = 0u;
		*p_object_record += 0x80u;
		return;
	}
	*p_count = 5u;
	fetch_x_offset_0_7 = 5u;
	fetch_x_offset_16_31 = 5u;
	do
	{
		slot_active = OBJECT(*p_object_record)->action_time_byte;
		*p_no_object_found = slot_active == 0u;
		if (slot_active != 0u)
		{
			return;
		}
		slots_remaining = *p_count - 1u;
		*p_count = slots_remaining;
		fetch_x_offset_0_7 = *p_count;
		*p_object_record += 0x80u;
	} while (slots_remaining != 0xFFFFu);
	*p_no_object_found = 1u;
	fetch_x_offset_0_7 = 0u;
}

/* Same selection as find_next_object_in_memory but through the OBJECT accessors: when the status masks
   to 1 it steps to the next record if kind is 1, otherwise it scans up to six records for a non-zero
   action_time_byte and falls back to the original object when none is found. */
void find_next_object_in_io(uint32_t object, uint32_t *p_count, uint32_t *p_object_record)
{
	uint16_t scan_count = 0;

	*p_object_record = object;
	*p_count = (*p_count & ~0xFFFFu) | OBJECT(object)->status;
	*p_count = *p_count & ~0xFFF6u;
	fetch_x_offset_0_7 = *p_count;
	if ((uint16_t)*p_count == 1u)
	{
		if (OBJECT(object)->kind == 1u)
			*p_object_record += 0x80u;
		return;
	}
	*p_count = 5u;
	fetch_x_offset_0_7 = 5u;
	fetch_x_offset_16_31 = 5u;
	while (OBJECT(*p_object_record)->action_time_byte == 0u)
	{
		scan_count = *p_count - 1u;
		*p_count = scan_count;
		fetch_x_offset_0_7 = *p_count;
		*p_object_record += 0x80u;
		if (scan_count == 0xFFFFu)
		{
			*p_object_record = object;
			break;
		}
	}
}

/* Returns 1 when the object's animation_flags count (plus one when target_angle bit 2 is set) is at
   least its script_end, otherwise 0. */
uint32_t check_object_below_threshold(uint32_t object)
{
	uint32_t not_below_threshold = 0;
	uint8_t frame_byte_count = 0;

	frame_byte_count = OBJECT(object)->animation_flags;
	if ((OBJECT(object)->target_angle & 2u) != 0u)
		frame_byte_count++;
	not_below_threshold = frame_byte_count < OBJECT(object)->script_end;
	not_below_threshold = not_below_threshold == 0u;
	return not_below_threshold;
}

/* Scans the object slots from the object's frame pointer for free slots (byte at offset 2 is zero): one,
   or two in a row when start_ride_state is not 1, plus a further free slot after them when target_angle
   bit 2 is set; sets carry when the slots are taken or the search runs out. */
void check_sprite_row_collisions(uint32_t object, uint32_t *p_scan_pointer, uint32_t *p_row_pointer, uint32_t *p_carry)
{
	uint16_t count = 0;
	uint8_t scan_count = 0, scan_count_minus_one = 0;
	uint16_t row_count_minus_one = 0, row_count = 0;

	*p_row_pointer = OBJECT(object)->frame;
	count = 7u;
	if (OBJECT(object)->start_ride_state != 1u)
		count = 6u;
	for (;;)
	{
		if (mem_read8(*p_row_pointer + 2u) == 0u)
		{
			if (OBJECT(object)->start_ride_state != 1u)
			{
				*p_row_pointer += 0x80u;
				if (mem_read8(*p_row_pointer + 2u) != 0u)
				{
					*p_carry = 1u;
					break;
				}
			}
			if ((OBJECT(object)->target_angle & 2u) != 0u)
			{
				*p_scan_pointer = *p_row_pointer + 0x80u;
				scan_count = count - 1u;
				count = (count & ~0xFFu) | scan_count;
				if ((int8_t)scan_count < 0)
				{
					*p_carry = 1u;
					break;
				}
				if (OBJECT(object)->start_ride_state != 1u)
				{
					scan_count_minus_one = count - 1u;
					count = (count & ~0xFFu) | scan_count_minus_one;
					if ((int8_t)scan_count_minus_one < 0)
					{
						*p_carry = 1u;
						break;
					}
				}
				for (;;)
				{
					if (mem_read8(*p_scan_pointer + 2u) == 0u)
					{
						if (OBJECT(object)->start_ride_state == 1u)
						{
							*p_carry = 0u;
							break;
						}
						*p_scan_pointer += 0x80u;
						if (mem_read8(*p_scan_pointer + 2u) == 0u)
						{
							*p_carry = 0u;
							break;
						}
						*p_carry = 1u;
						break;
					}
					*p_scan_pointer += 0x80u;
					row_count_minus_one = count - 1u;
					count = row_count_minus_one;
					if (row_count_minus_one == 0xFFFFu)
					{
						*p_carry = 1u;
						break;
					}
				}
				break;
			}
			*p_carry = 0u;
			break;
		}
		*p_row_pointer += 0x80u;
		row_count = count - 1u;
		count = row_count;
		if (row_count == 0xFFFFu)
		{
			*p_carry = 1u;
			break;
		}
	}
}

/* Unused: when the object's target_angle bit 0 is set and its byte at offset 0xFD is zero, walks the
   object slots from the pointer at offset 0x1C counting free ones (byte at offset 2 is zero), and
   returns nothing. */
void boss_part_scan_sprite_rows_for_collision(uint32_t object)
{
	uint8_t row_count = 0;
	uint16_t count = 0;
	uint32_t sprite_data_cursor = 0;
	uint8_t row_count_minus_one = 0;
	uint16_t scan_count = 0;

	if ((OBJECT(object)->target_angle & 1u) == 0u || (uint8_t)OBJECT(object + 0x80u)->y_speed != 0u)
		return;
	sprite_data_cursor = OBJECT(object)->frame;
	count = 7u;
	row_count = 3u;
	if ((OBJECT(object)->target_angle & 2u) != 0u)
		row_count += 3u;
	do
	{
		if (mem_read8(sprite_data_cursor + 2u) == 0u)
		{
			sprite_data_cursor += 0x80u;
			row_count_minus_one = row_count;
			row_count = (uint8_t)(row_count_minus_one - 1u);
			if (row_count_minus_one == 1u)
				return;
		}
		scan_count = count - 1u;
		count = scan_count;
	} while (scan_count != 0xFFFFu);
}

/* While the object's state is 0 and its y_speed is negative, fetches the scroll layer line and, when the
   layer value is 3 or terrain_flags bit 0x40 is set, adds its speed to y, advances its state, clears its
   velocities, loads its sprite stream and plays a sound. */
void handle_scroll_layer_transition(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t tile_position = *p_tile_position;
	uint16_t y_offset_delta = 0;
	uint32_t sprite_data_source = 0;

	if (OBJECT(scroll_object)->state == 0u && OBJECT(scroll_object)->y_speed < 0)
	{
		fetch_scroll_layer_line(scroll_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, &tile_position, p_tile_data_table, p_tile_pattern_table);
		*p_scroll_flags = *p_scroll_flags & ~0xF8u;
		if ((uint8_t)*p_scroll_flags == 3u || (OBJECT(scroll_object)->terrain_flags & 0x40u) != 0u)
		{
			y_offset_delta = OBJECT(scroll_object)->speed;
			probe_x_8_15 = y_offset_delta;
			OBJECT(scroll_object)->y += y_offset_delta;
			OBJECT(scroll_object)->state++;
			clear_object_velocities(scroll_object);
			sprite_data_source = sprite_stream_0675ae_ADDRESS;
			load_player_sprite_data(scroll_object, sprite_data_source, p_scroll_flags, p_map_base);
			tile_position = 0x3Bu;
			*p_tile_pattern_table = queue_or_play_sound(tile_position, *p_tile_pattern_table);
		}
	}
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
}

/* Clears the player's x_acceleration once its x_speed is non-negative, and while its state is 0 and y
   reaches start_health, snaps y to start_health, advances the state, zeroes y_speed and loads the next
   sprite stream. */
void advance_player_sprite_phase(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint16_t start_health = 0;
	uint32_t sprite_data_source = 0;

	if (OBJECT(player)->x_speed >= 0)
		OBJECT(player)->x_acceleration = 0;
	if (OBJECT(player)->state != 0u)
		return;
	start_health = OBJECT(player)->start_health;
	probe_x_8_15 = start_health;
	if (start_health < OBJECT(player)->y)
		return;
	OBJECT(player)->y = start_health;
	OBJECT(player)->state++;
	OBJECT(player)->y_speed = 0;
	sprite_data_source = sprite_stream_0677a8_ADDRESS;
	load_player_sprite_data(player, sprite_data_source, p_sprite_index, p_sprite_flags);
}

/* Per-tick update of a wave object: runs the scroll layer transition, loads the next sprite frame,
   copies its base offsets and updates its screen position; sets carry (remove) when its flags are 0 or
   its script reaches the end marker. */
void update_wave_object_state(uint32_t wave_object, uint32_t *p_screen_x, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	if (OBJECT(wave_object)->flags != 0u)
	{
		handle_scroll_layer_transition(wave_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
		load_next_player_sprite_frame(wave_object, p_scroll_flags, p_map_base);
		if (OBJECT(wave_object)->script_end != 0xFFu)
		{
			OBJECT(wave_object)->sprite_offset_x = OBJECT(wave_object)->base_offset_x;
			OBJECT(wave_object)->sprite_offset_y = OBJECT(wave_object)->base_offset_y;
			update_player_projectile_screen_pos(wave_object, p_screen_x, p_tile_index, p_tile_line, p_tile_position, p_carry);
			return;
		}
	}
	*p_carry = 1u;
}

/* Advances the player shot's sprite phase and loads the next frame, copies the sprite position, and
   updates the shot's screen position, flagging removal when the sprite data is exhausted. */
void update_player_shot_sprite(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_wave_state, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_projectile_gone)
{
	if (OBJECT(projectile)->flags != 0u)
	{
		advance_player_sprite_phase(projectile, p_wave_state, p_sprite_flags);
		load_next_player_sprite_frame(projectile, p_wave_state, p_sprite_flags);
		if (OBJECT(projectile)->script_end != 0xFFu)
		{
			OBJECT(projectile)->sprite_offset_x = OBJECT(projectile)->base_offset_x;
			OBJECT(projectile)->sprite_offset_y = OBJECT(projectile)->base_offset_y;
			update_player_projectile_screen_pos(projectile, p_scroll_x, p_base_y, p_base_x, p_final_y, p_projectile_gone);
			return;
		}
	}
	*p_projectile_gone = 1u;
}

/* Counts down the projectile's fuse and, when it is still active, computes the sprite position, copies
   it, and updates the screen position, flagging removal when the fuse expires. */
void update_timed_player_shot(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_sprite_position, uint32_t *p_carry)
{
	uint32_t dest = 0, source = 0;
	uint16_t scroll_offset = 0;

	if (OBJECT(projectile)->flags != 0u)
	{
		scroll_offset = OBJECT(projectile)->scroll_offset;
		OBJECT(projectile)->scroll_offset = scroll_offset - 1u;
		if (scroll_offset != 1u)
		{
			source = OBJECT(projectile)->source;
			script_arguments = projectile;
			dest = script_arguments;
			*p_sprite_position = compute_sprite_position(source, dest);
			OBJECT(projectile)->sprite_offset_x = OBJECT(projectile)->base_offset_x;
			OBJECT(projectile)->sprite_offset_y = OBJECT(projectile)->base_offset_y;
			update_player_projectile_screen_pos(projectile, p_scroll_x, p_base_y, p_base_x, p_final_y, p_carry);
			return;
		}
	}
	*p_carry = 1u;
}

/* Loads the next player shot sprite frame and updates the shot's screen position, flagging removal when
   the sprite data reaches its end marker. */
void update_player_shot_sprite_child(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_wave_state, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_carry)
{
	if (OBJECT(projectile)->flags != 0u)
	{
		load_next_player_sprite_frame(projectile, p_wave_state, p_sprite_flags);
		if (OBJECT(projectile)->script_end != 0xFFu)
		{
			OBJECT(projectile)->sprite_offset_x = OBJECT(projectile)->base_offset_x;
			OBJECT(projectile)->sprite_offset_y = OBJECT(projectile)->base_offset_y;
			update_player_projectile_screen_pos(projectile, p_scroll_x, p_base_y, p_base_x, p_final_y, p_carry);
			return;
		}
	}
	*p_carry = 1u;
}

/* Updates an attached part: spawns player shots when its source object's frame changes, loads the next
   sprite frame, places the part at the source object's position minus its stored offsets and updates its
   screen position; reports it inactive when its flags are 0. */
void update_player_projectile_position(uint32_t player, uint32_t *p_projectile_count, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_projectile, uint32_t *p_player_inactive)
{
	uint32_t source_object = 0;

	if (OBJECT(player)->flags == 0u)
		*p_player_inactive = 1u;
	else
	{
		spawn_player_projectile_on_frame_change(player, p_tile_value, p_sprite_flags, p_base_x, p_final_y, p_projectile);
		load_next_player_sprite_frame(player, p_tile_value, p_sprite_flags);
		source_object = OBJECT(player)->source;
		OBJECT(player)->x = OBJECT(source_object)->x - (uint16_t)(OBJECT(player)->link >> 16u);
		OBJECT(player)->y = OBJECT(source_object)->y - (uint16_t)OBJECT(player)->link;
		OBJECT(player)->sprite_offset_x = OBJECT(player)->base_offset_x;
		OBJECT(player)->sprite_offset_y = OBJECT(player)->base_offset_y;
		update_single_projectile_position(player, p_projectile_count, p_base_y, p_base_x, p_final_y);
		*p_player_inactive = 0u;
	}
}

/* Checks whether the player's frame has changed and, if so, spawns a shot of type A or B depending on
   the player state. */
void spawn_player_projectile_on_frame_change(uint32_t player, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint8_t frame_low_nibble = 0;
	uint32_t ignored = 0, object = 0, source_object = 0, source_object_2 = 0;

	source_object = OBJECT(player)->source;
	frame_low_nibble = (uint8_t)OBJECT(source_object)->terrain_flags & 0xFu;
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | frame_low_nibble;
	if (frame_low_nibble != (OBJECT(source_object + 0x80u)->box_offset_y & 0xFu))
	{
		object = player;
		source_object_2 = OBJECT(player)->source;
		if (OBJECT(object)->part_animation == 6u)
			spawn_player_shot_type_a(source_object_2, p_tile_value, p_sprite_flags, &ignored, p_screen_y, p_offset, p_projectile);
		else
			spawn_player_shot_type_b(source_object_2, p_tile_value, p_sprite_flags, &ignored, p_screen_y, p_offset, p_projectile);
	}
}

/* Advances the player shot's spawn state and sprite frame, copies the player position, and updates the
   shot's screen position. */
void update_player_projectile(uint32_t player, uint32_t *p_screen_x, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_scale_value, uint32_t *p_carry)
{
	if (OBJECT(player)->flags != 0u)
	{
		update_player_spawn_state(player, p_sprite_index, p_sprite_flags, p_scale_value);
		load_next_player_sprite_frame(player, p_sprite_index, p_sprite_flags);
		OBJECT(player)->sprite_offset_x = OBJECT(player)->base_offset_x;
		OBJECT(player)->sprite_offset_y = OBJECT(player)->base_offset_y;
		update_player_projectile_screen_pos(player, p_screen_x, p_base_y, p_base_x, p_final_y, p_carry);
		return;
	}
	*p_carry = 1u;
}

/* Runs the player spawn sequence by counter: at 1 loads its sprite stream, sets scale 8 and a delay of
   0x20; at 2 grows the scale and moves y until the delay ends, then sets a delay of 0x10 and counter 3;
   at 3 counts the delay down and then clears its part_animation, flags and contact_mask. */
void update_player_spawn_state(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_scale_value)
{
	uint32_t sprite_data_source = 0;
	uint8_t delay_byte = 0, delay_byte_2 = 0;
	uint32_t player_vertical_offset = 0;

	if (OBJECT(player)->counter == 0u)
		return;
	if (OBJECT(player)->counter == 1u)
	{
		sprite_data_source = sprite_stream_0678ec_ADDRESS;
		load_player_sprite_data(player, sprite_data_source, p_sprite_index, p_sprite_flags);
		OBJECT(player)->scale = 8u;
		*p_scale_value = scale_object_size(player);
		OBJECT(player)->delay_byte = 0x20u;
		OBJECT(player)->draw_order = 0x40u;
		OBJECT(player)->counter++;
		return;
	}
	if (OBJECT(player)->counter == 3u)
	{
		delay_byte = OBJECT(player)->delay_byte;
		OBJECT(player)->delay_byte = delay_byte - 1u;
		if (delay_byte != 1u)
			return;
		OBJECT(player)->part_animation = 0u;
		OBJECT(player)->flags = 0u;
		OBJECT(player)->contact_mask = 0u;
		return;
	}
	player_vertical_offset = OBJECT(player)->y_fixed + half_fraction_value_ADDRESS;
	OBJECT(player)->y_fraction = player_vertical_offset;
	OBJECT(player)->y = player_vertical_offset >> 16;
	OBJECT(player)->scale++;
	*p_scale_value = scale_object_size(player);
	delay_byte_2 = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte_2 - 1u;
	if (delay_byte_2 != 1u)
	{
		return;
	}
	OBJECT(player)->delay_byte = 0x10u;
	OBJECT(player)->counter++;
}

/* Loads the next player sprite frame and, until its script ends, sets the sprite offsets to the base
   offsets times 0x40 divided by the sprite zoom, then updates its screen position; flags removal when
   its flags are 0 or the script ends. */
void update_scaled_player_shot(uint32_t player, uint32_t *p_screen_x, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_done)
{
	uint16_t sprite_zoom_x = 0, sprite_zoom_y = 0;
	uint32_t sprite_offset_x = 0;

	if (OBJECT(player)->flags != 0u)
	{
		load_next_player_sprite_frame(player, p_sprite_index, p_sprite_flags);
		if (OBJECT(player)->script_end != 0xFFu)
		{
			sprite_offset_x = (int16_t)OBJECT(player)->base_offset_x * 0x40u;
			sprite_zoom_x = OBJECT(player)->sprite_zoom_x;
			sprite_offset_x = sprite_zoom_x == 0u ? sprite_offset_x : m68k_divs(sprite_offset_x, sprite_zoom_x);
			if (sprite_zoom_x == 0u)
				halt_forever();
			OBJECT(player)->sprite_offset_x = sprite_offset_x;
			*p_screen_x = (int16_t)OBJECT(player)->base_offset_y * 0x40u;
			sprite_zoom_y = OBJECT(player)->sprite_zoom_y;
			*p_screen_x = sprite_zoom_y == 0u ? *p_screen_x : m68k_divs(*p_screen_x, sprite_zoom_y);
			if (sprite_zoom_y == 0u)
				halt_forever();
			OBJECT(player)->sprite_offset_y = *p_screen_x;
			probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (sprite_zoom_y & 0xFFu);
			update_player_projectile_screen_pos(player, p_screen_x, p_base_y, p_base_x, p_final_y, p_done);
			return;
		}
	}
	*p_done = 1u;
}

/* Applies the group speed offset and entity scroll position to the object, then flags it off screen when
   its x is outside the visible width or its y outside the visible height (parts with part_animation 5
   are never culled); otherwise refreshes the single projectile position. */
void update_player_projectile_screen_pos(uint32_t projectile, uint32_t *p_x_position, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_off_screen)
{
	uint32_t final_y = 0;

	apply_scroll_movement_to_object(final_y, projectile);
	*p_final_y = update_entity_scroll_position(projectile);
	if (OBJECT(projectile)->part_animation == 5u)
	{
		update_single_projectile_position(projectile, p_x_position, p_base_y, p_base_x, p_final_y);
		*p_off_screen = 0u;
	}
	else
	{
		*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(projectile)->x;
		*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)(*p_x_position - PAST_LEFT(0x10));
		if ((uint16_t)*p_x_position >= SCREEN_SPAN(0x10, 0))
		{
			*p_off_screen = 1u;
			probe_x_8_15 = *p_x_position;
		}
		else
		{
			*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(projectile)->y;
			*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)(*p_x_position - 0x10u);
			if ((uint16_t)*p_x_position >= 0xE0u)
			{
				*p_off_screen = 1u;
				probe_x_8_15 = *p_x_position;
			}
			else
			{
				update_single_projectile_position(projectile, p_x_position, p_base_y, p_base_x, p_final_y);
				*p_off_screen = 0u;
			}
		}
	}
}

/* Takes a free slot in the group, loads the horse sprite stream, places it near the group's position
   with an upward and leftward initial speed and a ground height in start_health, and reports when no
   slot is free. */
void spawn_player_horse(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object, uint32_t *p_no_free_slot)
{
	uint16_t start_health = 0, x = 0, y = 0;
	uint32_t ignored = 0, object = 0, player_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_player_part_slot(group, &ignored, p_spawned_object, p_no_free_slot);
	if (*p_no_free_slot == 0u)
	{
		clear_object_block(*p_spawned_object);
		stack = group;
		sprite_data_source = player_horse_stream_ADDRESS;
		player_object = *p_spawned_object;
		load_player_sprite_data(player_object, sprite_data_source, p_sprite_index, p_sprite_flags);
		object = stack;
		x = OBJECT(object)->x;
		y = OBJECT(object)->y;
		start_health = (uint16_t)(y - 0x1Cu);
		OBJECT(*p_spawned_object)->start_health = start_health;
		OBJECT(*p_spawned_object)->x = x - 8u;
		OBJECT(*p_spawned_object)->y = y + 0xEu;
		OBJECT(*p_spawned_object)->flags = 0x91u;
		OBJECT(*p_spawned_object)->sprite_zoom_y = 0x40u;
		OBJECT(*p_spawned_object)->sprite_zoom_x = 0x40u;
		OBJECT(*p_spawned_object)->part_animation = 7u;
		OBJECT(*p_spawned_object)->parts = 1u;
		OBJECT(*p_spawned_object)->draw_order = 8u;
		OBJECT(*p_spawned_object)->x_speed = -0x100;
		OBJECT(*p_spawned_object)->x_acceleration = 0x10;
		OBJECT(*p_spawned_object)->y_speed = -0x600;
		*p_no_free_slot = 0u;
		second_probe_x_0_15 = start_health & 0xFFu;
	}
	else
		*p_no_free_slot = 1u;
}

/* Spawns a player rider sprite from its stream, positions it relative to the group object, and sets its
   animation and size. */
void spawn_player_rider(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t no_free_slot = 0;
	uint16_t y = 0;
	uint32_t ignored = 0, object_2 = 0, player_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_player_part_slot(group, &ignored, p_spawned_object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(*p_spawned_object);
		stack = group;
		sprite_data_source = sprite_stream_0678ce_ADDRESS;
		player_object = *p_spawned_object;
		load_player_sprite_data(player_object, sprite_data_source, p_sprite_index, p_sprite_flags);
		object_2 = stack;
		y = OBJECT(object_2)->y;
		OBJECT(*p_spawned_object)->x = OBJECT(object_2)->x;
		OBJECT(*p_spawned_object)->y = y - 0x16u;
		OBJECT(*p_spawned_object)->flags = 0x91u;
		OBJECT(*p_spawned_object)->sprite_zoom_y = 0x40u;
		OBJECT(*p_spawned_object)->sprite_zoom_x = 0x40u;
		OBJECT(*p_spawned_object)->part_animation = 9u;
		OBJECT(*p_spawned_object)->parts = 1u;
		OBJECT(*p_spawned_object)->draw_order = OBJECT(object_2)->draw_order;
	}
}

/* Spawns a second player rider sprite variant from its stream, positions it relative to the group
   object, and sets its animation and size. */
void spawn_player_rider_variant(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t no_free_slot = 0;
	uint16_t y = 0;
	uint32_t ignored = 0, object_2 = 0, player_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_player_part_slot(group, &ignored, p_spawned_object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(*p_spawned_object);
		stack = group;
		sprite_data_source = sprite_stream_0678d8_ADDRESS;
		player_object = *p_spawned_object;
		load_player_sprite_data(player_object, sprite_data_source, p_sprite_index, p_sprite_flags);
		object_2 = stack;
		y = OBJECT(object_2)->y;
		OBJECT(*p_spawned_object)->x = OBJECT(object_2)->x;
		OBJECT(*p_spawned_object)->y = y - 0x16u;
		OBJECT(*p_spawned_object)->flags = 0x91u;
		OBJECT(*p_spawned_object)->sprite_zoom_y = 0x40u;
		OBJECT(*p_spawned_object)->sprite_zoom_x = 0x40u;
		OBJECT(*p_spawned_object)->part_animation = 9u;
		OBJECT(*p_spawned_object)->parts = 1u;
		OBJECT(*p_spawned_object)->draw_order = OBJECT(object_2)->draw_order;
	}
}

/* Spawns a third player rider sprite variant from its stream, positions it relative to the group object,
   and sets its animation and size. */
void spawn_player_rider_third(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t no_free_slot = 0;
	uint16_t y = 0;
	uint32_t ignored = 0, object_2 = 0, player_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_player_part_slot(group, &ignored, p_spawned_object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(*p_spawned_object);
		stack = group;
		sprite_data_source = sprite_stream_0678e2_ADDRESS;
		player_object = *p_spawned_object;
		load_player_sprite_data(player_object, sprite_data_source, p_sprite_index, p_sprite_flags);
		object_2 = stack;
		y = OBJECT(object_2)->y;
		OBJECT(*p_spawned_object)->x = OBJECT(object_2)->x;
		OBJECT(*p_spawned_object)->y = y - 0x16u;
		OBJECT(*p_spawned_object)->flags = 0x91u;
		OBJECT(*p_spawned_object)->sprite_zoom_y = 0x40u;
		OBJECT(*p_spawned_object)->sprite_zoom_x = 0x40u;
		OBJECT(*p_spawned_object)->part_animation = 0xAu;
		OBJECT(*p_spawned_object)->parts = 1u;
		OBJECT(*p_spawned_object)->draw_order = OBJECT(object_2)->draw_order;
	}
}

/* Looks at the part in the group's slot at offset 0x280: an active part with part_animation 9 is cleared
   (part_animation, flags and contact_mask zeroed), an active part with part_animation 10 gets its
   counter set to 1. */
void clear_or_flag_group_slot(uint32_t group)
{
	uint16_t count = 0;
	uint32_t object = 0;
	uint16_t slot_count_remaining = 0;

	count = 2u;
	for (;;)
	{
		object = group + 0x280u;
		if (OBJECT(object)->part_animation == 9u)
		{
			if (OBJECT(object)->flags == 0u)
				return;
			OBJECT(object)->part_animation = 0u;
			OBJECT(object)->flags = 0u;
			OBJECT(object)->contact_mask = 0u;
			return;
		}
		if (OBJECT(object)->part_animation == 0xAu)
			break;
		slot_count_remaining = count - 1u;
		count = slot_count_remaining;
		if (slot_count_remaining == 0xFFFFu)
			return;
	}
	if (OBJECT(object)->flags == 0u)
		return;
	OBJECT(object)->counter = 1u;
}

/* Checks a group slot's state byte; if state 5, clears the slot and exits, otherwise carries the sub-5
   comparison result. */
void check_group_slot_state(uint32_t group, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t object = 0;
	uint8_t part_animation = 0;
	uint16_t slot_count_remaining = 0;

	*p_count = 2u;
	do
	{
		object = group + 0x280u;
		part_animation = OBJECT(object)->part_animation;
		*p_carry = part_animation < 5u;
		if (part_animation == 5u)
		{
			*p_carry = 0u;
			if (OBJECT(object)->flags != 0u)
			{
				OBJECT(object)->part_animation = 0u;
				*p_carry = 0u;
				OBJECT(object)->flags = 0u;
				OBJECT(object)->contact_mask = 0u;
			}
			probe_x_8_15 = *p_count;
			return;
		}
		slot_count_remaining = *p_count - 1u;
		*p_count = slot_count_remaining;
	} while (slot_count_remaining != 0xFFFFu);
	probe_x_8_15 = *p_count;
}

/* Checks the player's variant flag to pick a projectile or sprite group, finds a free slot, and spawns a
   player variant sprite into it. */
void spawn_player_attack_variant(uint32_t player_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_slot_count)
{
	uint32_t carry = 0;
	uint32_t free_block_object = 0, free_slot = 0;

	if ((OBJECT(player_object)->move_flags & 8u) != 0u)
	{
		find_free_block_in_run(player_object, p_slot_count, &free_block_object, &carry);
		if (carry == 0u)
			spawn_player_variant_sprite(player_object, free_block_object, p_sprite_index, p_sprite_flags);
	}
	else
	{
		find_free_player_part_slot(player_object, p_slot_count, &free_slot, &carry);
		if (carry == 0u)
			spawn_player_variant_sprite(player_object, free_slot, p_sprite_index, p_sprite_flags);
	}
}

/* Spawns a player variant sprite selected by two 2-bit fields from the source, computes its position,
   and sets its animation and size. */
void spawn_player_variant_sprite(uint32_t source_object, uint32_t target_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t dest = 0, player_object = 0, source = 0, source_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	clear_object_block(target_object);
	stack = source_object;
	sprite_data_source = sprite_stream_table_0673a4[((uint8_t)OBJECT(source_object + 0x80u)->y_acceleration & 3u) * 4u + (OBJECT(source_object)->kind & 3u)];
	player_object = target_object;
	load_player_sprite_data(player_object, sprite_data_source, p_sprite_index, p_sprite_flags);
	source_2 = stack;
	source = source_2;
	script_arguments = target_object;
	dest = script_arguments;
	compute_sprite_position(source, dest);
	OBJECT(target_object)->flags = 0x91u;
	OBJECT(target_object)->scale = 0x20u;
	OBJECT(target_object)->sprite_zoom_y = 0x40u;
	OBJECT(target_object)->sprite_zoom_x = 0x40u;
	OBJECT(target_object)->part_animation = 5u;
	OBJECT(target_object)->parts = 1u;
	OBJECT(target_object)->draw_order = 0x40u;
	OBJECT(target_object)->scroll_offset = 0x78u;
	OBJECT(target_object)->source = source_2;
	OBJECT(target_object)->contact_mask &= 0x7Fu;
}
